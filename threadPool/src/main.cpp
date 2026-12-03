#include "thread_pool_test.h"

int main(){
  
    ThreadPool pool(3);
    
   for(int i = 0; i < 10; ++i) {
      pool.submit([i](){
          std::cout << "任务 " << i << " 正在被线程: " << std::this_thread::get_id() << "执行"
               << std::endl;
           std::this_thread::sleep_for(std::chrono::milliseconds(500));
          });
       }
      std::this_thread::sleep_for(std::chrono::seconds(2));
      return 0;
} 
