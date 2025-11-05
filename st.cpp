#include"pi.hpp"
#include<cstdlib>
#include<vector>
#include<thread>
#include<chrono>
#include<atomic>
using namespace std::literals;

std::vector<std::thread> threads;

std::atomic<bool> stop{false};

int main(int argc,char **argv){
	int thr{std::atoi(argv[1])},timeout{std::atoi(argv[2])};
	for(size_t i=0;i<thr;++i)
		threads.emplace_back(pi::calc_pi,-1,std::ref(stop));
	std::this_thread::sleep_for(std::chrono::seconds(timeout));
	stop=true;
	for(auto& t:threads)
		t.join();

	return 0;
}
