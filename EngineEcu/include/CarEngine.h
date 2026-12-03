#pragma once
#include <random>
#include <string>

class CarEngine
{
   public:
      CarEngine();
      int speed()const{return speed_;}
	  int temp()const{return temp_;}
	  
	  std::string formatSpeedMsg() const;
      std::string formatTempMsg() const;
	  
	  void update();
	  
	  
	  
   private:
      int speed_;
	  int temp_;
       std::mt19937 rng_;

};
