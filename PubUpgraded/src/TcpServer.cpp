#include "TcpServer.h"

TcpServer::TcpServer(int port) : port_(port){
     server_fd_= socket(AF_INET, SOCK_STREAM, 0);
	 if(server_fd_ == -1) {
		perror("socket failed");
		exit(1);
	  }
	  int opt = 1;
	  setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
	  struct sockaddr_in server_addr;
	  memset(&server_addr, 0, sizeof(server_addr));
	  server_addr.sin_family = AF_INET;
	  server_addr.sin_port = htons(port_);
	  server_addr.sin_addr.s_addr = INADDR_ANY;
	  
	  if(bind(server_fd_, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
	  {
	     perror("bind failed");
		 close(server_fd_);
		 exit(1);
	  }
	 
	  if(listen(server_fd_, 5) == -1){
          perror("listen failed"); 
          close (server_fd_);
          exit(1);
	  }
	  std::cout << "服务器已启动，正在监听" << port_ <<"端口.." << std::endl;
      
	  timer_fd_ = timerfd_create(CLOCK_MONOTONIC, 0);
	  struct itimerspec its;
	  its.it_value.tv_sec = 2;
	  its.it_value.tv_nsec = 0;
	  its.it_interval.tv_sec = 2;
	  its.it_interval.tv_nsec = 0;
	  
      timerfd_settime(timer_fd_, 0, &its, NULL);
	  
	  ep_.addFd(server_fd_, EPOLLIN); // 必须大写 D
      ep_.addFd(timer_fd_ ,EPOLLIN);  
}

TcpServer::~TcpServer(){
   if(server_fd_ > 0) close(server_fd_);
   if(timer_fd_ > 0) close(timer_fd_);
}

void TcpServer::setMessageCallback(MessageCallback cb) {
    onMessage_ = cb;
}

void TcpServer::setTimerCallback(TimerCallback cb) {
    onTimer_ = cb;
}

void TcpServer::setCloseCallback(CloseCallback cb){
     onClose_ = cb;
}
   
bool TcpServer::sendData(int fd, const std::string& msg){
	    ssize_t n = send(fd, msg.c_str(), msg.length(), 0);
		if(n <= 0) return false;
		last_active_time_[fd] = time(nullptr);
		return true;
	}
	
void TcpServer::handleTimer() {
      uint64_t expirations;
	  read(timer_fd_, &expirations, sizeof(expirations));
	  
	  time_t now = time(nullptr);
	  for(auto it = last_active_time_.begin(); it != last_active_time_.end(); ){
	     int client_fd = it->first;
		 if(now - it->second > 5){
		    std::cout << "[定时器]客户端[" <<client_fd <<"]超时，踢出"<< std::endl ;
			closeClient(client_fd);
			it = last_active_time_.erase(it);
		 }
          else{
		     ++it;
		  }
}
}
	
void TcpServer::closeClient(int fd) {
    ep_.delFd(fd);
    close(fd);
	recv_buf_.erase(fd);
    if(onClose_) onClose_(fd);
}

void TcpServer::start(){
    struct epoll_event events[10];
	
	while(true){
	   int n = ep_.waitEvents(events, 10, -1);
	   
	   for(int i = 0; i < n ; i++) {
	        int current_fd = events[i].data.fd;
            
            // 必须通过 current_fd 来判断是不是 server_fd_
			if (current_fd == server_fd_) { 
			   int client_fd = accept(server_fd_, NULL, NULL);
               if (client_fd > 0) {
			      std::cout << "[Server] 新客户接入！ fd = " << client_fd << std::endl;
				  ep_.addFd(client_fd, EPOLLIN); 
				  last_active_time_[client_fd] = time(nullptr);
               }
			}
			else if(current_fd == timer_fd_){
			    handleTimer();
				if(onTimer_) onTimer_();
			}
			else {
                char buffer[1024] = {0};
				ssize_t bytes = recv(current_fd, buffer, sizeof(buffer) - 1 , 0);
				
				if(bytes > 0) {
                    recv_buf_[current_fd].append(buffer,bytes);
				
//修了一个bug，就是当对面发的消息一个换行符都没有，解析不了，但又一直发，占用内存，直接踢了
				const size_t MAX_BUF_SIZE = 8192;
				if(recv_buf_[current_fd].size() > MAX_BUF_SIZE){
                    std::cout << "[Server]客户端[" << current_fd << "]缓冲区超限，踢出" << std::endl;
					closeClient(current_fd);
					last_active_time_.erase(current_fd);
					continue;
					}
			//一直到这里
					last_active_time_[current_fd] = time(nullptr);
					
					std::string& buf = recv_buf_[current_fd];
					size_t pos;
					while((pos = buf.find('\n')) != std::string::npos)
					   {
					     std::string line = buf.substr(0, pos);
						 buf.erase(0, pos + 1);
						 
						 if(!line.empty() && line.back() == '\r') line.pop_back();
						 if(line.empty()) continue;
						 
						 if(onMessage_) onMessage_(current_fd,line);
					   
					   }
					if(buf.empty()) recv_buf_.erase(current_fd);
					
					} else if(bytes == 0) {
                    std::cout << "[Server] 客户端断开: " << current_fd << std::endl;
					closeClient(current_fd);
					last_active_time_.erase(current_fd);
			    }
				else if(bytes < 0){
				//这里改动的是断开是信号打断，那就继续，其他情况就踢了
				     if(errno == EINTR) continue;
				    std::cout << "[Server]客户端异常断开:" << current_fd  << std::endl;
	          	     closeClient(current_fd);
					 last_active_time_.erase(current_fd);
				}
	        }
        }
    }
}

 void TcpServer::kickFd(int fd){
     closeClient(fd);
 
 }
