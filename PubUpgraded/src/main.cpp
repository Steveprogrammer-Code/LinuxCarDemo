#include <iostream>
#include <map>
#include <set>
#include <functional>
#include <random>
#include <algorithm>
#include <cctype>

#include "TcpServer.h"
#include "../../threadPool/include/thread_pool_test.h"

ThreadPool pool(4);

std::map<std::string, std::set<int>> subscribers;

static std::string toLower(const std::string& s)
{
   std::string out;
   out.reserve(s.size());
   for(unsigned char c : s){
       out.push_back(static_cast<char>(std::tolower(c)));
}
return out ;
}
//这个函数是去掉空格，还有换行符这种符号的
static std::string trim(const std::string& s)
{
   size_t a = s.find_first_not_of(" \t\r\n");
   if(a == std::string::npos) return "";
   size_t b = s.find_last_not_of(" \t\r\n");
   return s.substr(a, b - a + 1);
}


int main(){
   TcpServer server(8000);
    //这个函数就是来确定是普通任务还是订阅任务
   server.setMessageCallback([&](int fd, const std::string& msg)
   { 
   auto colon = msg.find(':');
   if(colon == std::string::npos) {
       //找不到冒号，当做普通消息处理
	   pool.submit([msg,fd]{
	     std::cout << "[工作线程] 正在处理客户端[" << fd << "]的数据:" << msg << std::endl;
	   });
	   return;
		 }
	
	std::string cmd = trim(msg.substr(0, colon));//命令
    std::string rest = msg.substr(colon + 1);	//剩下的所有的串	
    std::string lower_cmd = toLower(cmd);  
   //订阅消息
    if(lower_cmd == "sub"){
	    std::string key = toLower(trim(rest));
		subscribers[key].insert(fd);
		std::cout << "[中间件] 客户端["<< fd <<"]订阅了主题: " << key << std::endl;
		return;
   }
   //发布消息
     if(lower_cmd == "pub"){
	      auto colon2 = rest.find(':');
		  if(colon2 == std::string::npos){
		    pool.submit([msg, fd]{
			 std::cout << "[工作线程] 正在处理客户端[" << fd << "]的数据:" << msg 
			 << std::endl;
			});
			return;
		  }
		  std::string topic   = trim(rest.substr(0, colon2));  // 发布主题
            std::string payload  = rest.substr(colon2 + 1);       // 报文内容

            // 剥掉报文尾部的 \r、\n
            while (!payload.empty() && (payload.back() == '\r' || payload.back() == '\n')) {
                payload.pop_back();
            }
            // 剥掉报文开头的空格
            while (!payload.empty() && payload.front() == ' ') {
                payload.erase(payload.begin());
            }

            std::string key = toLower(topic);
            auto it = subscribers.find(key);
            if (it == subscribers.end()) {
                return;  // 该主题没人订阅，忽略
            }

            std::cout << "[中间件]主题[" << key << "]收到发布: " << payload << std::endl;

            // 转发给该主题的所有订阅者，跳过发布者自己
            for (int subFd : it->second) {
                if (subFd == fd) continue;
                server.sendData(subFd, payload + "\n");
            }
            return;
        }
    //普通消息
	 pool.submit([msg, fd]{
	        std::cout << "[工作线程] 正在处理客户端[" << fd << "]的数据" << msg <<std::endl;
			
	 }); 
});
		  
	 //设置定时器回调函数
     server.setTimerCallback([&](){});  
	

	  server.setCloseCallback([&](int fd){
     for(auto it = subscribers.begin(); it != subscribers.end();)
     {
         it->second.erase(fd);
         if(it->second.empty()){
             it = subscribers.erase(it);
         }
         else{
             ++it;
         }
     }
     std::cout << "[中间件]fd =" << fd << "已经从订阅表清除"<< std::endl;
 }); 

   server.start();
  
   return 0;
}
