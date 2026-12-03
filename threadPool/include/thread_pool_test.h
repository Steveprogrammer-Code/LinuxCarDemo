#pragma once
#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <string>
#include <queue>



class ThreadPool {
     public:
           ThreadPool(int numThreads);
           ~ThreadPool();


           void submit(std::function<void()> task);

     private:
          std::vector<std::thread> workers;
          std::queue<std::function<void()>> tasks;
          std::mutex mtx;
          std::condition_variable cv;
          bool stop;
};
