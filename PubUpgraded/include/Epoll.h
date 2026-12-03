#pragma once
#include <sys/epoll.h>
#include <vector>
#include <iostream>
#include <unistd.h>

class Epoll {
 public:
        Epoll();
	   ~Epoll();
	   void addFd(int fd, uint32_t events);
	   void delFd(int fd);
	   
	   int waitEvents(struct epoll_event* events, int maxEvents, int timeout = -1);
	   
 private:
       int epfd_;
	   }
;	   
	
