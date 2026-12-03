#include "CarEngine.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <thread>
#include <arpa/inet.h>
#include <chrono>
#include <string>
#include <iostream>

int connectToServer(const std::string& address_,int port_)
{
   int client_fd = socket(AF_INET,SOCK_STREAM, 0);
	
	if(client_fd == -1) {
        perror("socket failed");
         return -1;		
	}
	struct sockaddr_in server_addr;
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_port = htons(port_);
	server_addr.sin_family = AF_INET;
	
	if(inet_pton(AF_INET, address_.c_str(),&server_addr.sin_addr) <= 0){
	 perror("Invalid address");
	 close(client_fd);
	 return -1;
	 }
	 std::cout << "正在连接到" << address_ << "," <<port_<<"端口！" << std::endl;
	 if(connect(client_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1){
	 perror("connect failed");
	 close(client_fd);
	 return -1;
	 }
	 std::cout << "成功连接" << std::endl;
	 return client_fd;
}

int main(){

    int fd  = connectToServer("127.0.0.1" , 8000);
	if(fd < 0) return 1;
    CarEngine engine;
	 while(true){
	   engine.update();
	   std::string speedMsg = engine.formatSpeedMsg();
	   std::string tempMsg = engine.formatTempMsg();
	   
	   if(send(fd,speedMsg.c_str(),speedMsg.length(),0) < 0){
	      perror("send speed failed");
		  break;
	   }
	   if(send(fd, tempMsg.c_str(), tempMsg.length(), 0) < 0) {
            perror("send temp failed");
            break;
        }
	  std::this_thread::sleep_for(std::chrono::seconds(1));
}
      close(fd);
	  return 0;
}
