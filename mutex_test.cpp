#include<thread>
#include<vector>
#include<iostream>
#include<mutex>
#include<random>

int main(){
	std::vector<std::thread> threads;
	std::vector<std::string> s;
	std::mutex mtx;

	std::mt19937 gen(42);
	std::uniform_int_distribution<> rand_number(0, 9);
	for(int i=0;i<1000;++i){
		std::string tmp;
		for(int j=0;j<1000;++j)
			tmp.push_back(rand_number(gen)+'0');
		s.push_back(std::move(tmp));
	}

	for(int r=0;r<1000;++r){
		int sum;
		for(const auto& i:s)
			threads.emplace_back([&i,&sum,&mtx]{
				int res{};
				for(const auto& c:i)
					res+=c-'0';
				std::lock_guard lg(mtx);
				sum+=res;
			});
		for(auto& t:threads)
			t.join();
		threads.clear();
	}

	return 0;
}
