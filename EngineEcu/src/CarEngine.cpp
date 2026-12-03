#include "CarEngine.h"
CarEngine::CarEngine(){
       speed_ = 0;
	   temp_ = 0;

       std::random_device rd;
	   rng_.seed(rd());
	   
}

void CarEngine::update(){
       std::uniform_int_distribution<int>dist(1,100);
	   speed_ = dist(rng_);
	   temp_ = dist(rng_);
}

std::string CarEngine::formatSpeedMsg()const{
        std::string speed_str = "PUB: Speed: " +std::to_string(speed_) + " km/h\n";
		return speed_str;
}
std::string CarEngine::formatTempMsg()const{
        std::string temp_str = "PUB: Temp: " +std::to_string(temp_) + " C\n";
		return temp_str;
}
