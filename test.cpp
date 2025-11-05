#include"channel.hpp"
#include<thread>
#include<vector>
#include<iostream>
#include<random>
//#include<semaphore>

int main(){
	std::vector<std::thread> threads;
	chnl::channel<int,1000> ch;
	std::vector<std::string> s;
	//std::counting_semaphore<1000> smph{std::thread::hardware_concurrency()};

	std::mt19937 gen(42);
	std::uniform_int_distribution<> rand_number(0, 9);
	for(int i=0;i<1000;++i){
		std::string tmp;
		for(int j=0;j<1000;++j)
			tmp.push_back(rand_number(gen)+'0');
		s.push_back(std::move(tmp));
	}

	for(int r=0;r<1000;++r){
		for(const auto& i:s)
			threads.emplace_back([&i,&ch/*,&smph*/]{
				//smph.acquire();
				int res{};
				for(const auto& c:i)
					res+=c-'0';
				auto sx=ch.new_sender();
				sx.send(res);
				//smph.release();
			});
		int sum{};
		for(auto i:s){
			auto rx=ch.new_receiver();
			auto v=rx.receive();
			if(v)
				sum+=v.value();
			else
				v.error().error();
		}
		//std::cout<<sum<<std::endl;
		for(auto& t:threads)
			t.join();
		threads.clear();
	}
	ch.close();

	return 0;
}
