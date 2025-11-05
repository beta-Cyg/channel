#include"channel.hpp"
#include<thread>
#include<chrono>
#include<iostream>

using namespace std::literals;

chnl::channel<std::string,5> ch;

int main(){
	auto rx=ch.new_receiver();
	std::cout<<rx.receive_for(800ms).value_or("Fuck you!")<<std::endl;

	return 0;
}
