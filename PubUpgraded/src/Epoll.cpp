
//Epoll.cpp
#include "Epoll.h"
#include <cstring>
Epoll::Epoll(){
    epfd_ = epoll_create(10);
	if(epfd_ == -1) {
	     perror("epoll_create failed");
		 exit(1);
      }
	}

Epoll::~Epoll() {
      if(epfd_ > 0) {
	    close(epfd_);
	}
}

void Epoll::addFd(int fd, uint32_t events){
       struct epoll_event ev;
	    memset(&ev, 0, sizeof(ev));
		ev.events = events;
		ev.data.fd = fd;
      if(epoll_ctl(epfd_,EPOLL_CTL_ADD, fd, &ev) == -1){
	         perror("epoll_ctl ADD failed");
			 }
	 }
	 
void Epoll::delFd(int fd){
       epoll_ctl(epfd_,EPOLL_CTL_DEL, fd ,NULL);
	   }
	
int Epoll::waitEvents(struct epoll_event* events, int maxEvents, int timeout){
     return epoll_wait(epfd_,events, maxEvents, timeout);
}	 
