#pragma once
#include <iostream>
#include <string>
#include <functional>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <map>
#include <ctime>
#include <sys/timerfd.h>
#include <cerrno>
#include "Epoll.h"

class TcpServer {
 public:
   TcpServer(int port);
   ~TcpServer();
   
   void start();
   
   using MessageCallback = std::function<void(int,const std::string&)>;
   void setMessageCallback(MessageCallback cb);
  
   using TimerCallback = std::function<void()>;
   void setTimerCallback(TimerCallback cb);
   
   using CloseCallback = std::function<void(int)>;
   void setCloseCallback(CloseCallback cb);
   
    bool sendData(int fd, const std::string& msg);
	void kickFd(int fd);
  private:
    void handleTimer();
	void closeClient(int fd);
	
	
   int port_;
   int server_fd_;
   int timer_fd_;
   Epoll ep_;
   
   MessageCallback onMessage_;
   TimerCallback onTimer_;
   CloseCallback onClose_;
   
   std::map<int,time_t> last_active_time_;//心跳机制的map
   std::map<int,std::string> recv_buf_;
 
 };
 
