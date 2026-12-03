#include "thread_pool_test.h"

 ThreadPool::ThreadPool(int numThreads):stop(false)
{
     for(int i = 0; i < numThreads; ++i)
    {
        workers.emplace_back([this]() {
             while(true)
           {
               std::function<void()> task;
          {             
                 std::unique_lock<std::mutex>lock(mtx);
            cv.wait(lock, [this] {
                  return stop || !tasks.empty();
           });
       
        if(stop && tasks.empty()) {
            return; 
          }

         
             task = tasks.front();
             tasks.pop();
         }
       
          if(task) {
               task();
              }
            }
       });
    }
 }

ThreadPool::~ThreadPool(){
   {
       std::unique_lock<std::mutex>lock(mtx);
       stop = true;   
}
       cv.notify_all();

      for(std::thread &worker : workers) {
          if(worker.joinable()) {
             worker.join();
}
}
}


void ThreadPool::submit(std::function<void()> task) {
   {
     std::unique_lock<std::mutex> lock(mtx);
     if(stop)  return;
     tasks.push(task);
      }
    cv.notify_one();
}
