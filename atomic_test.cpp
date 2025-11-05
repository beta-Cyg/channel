#include<thread>
#include<vector>
#include<iostream>
#include<atomic>
#include<random>

int main(){
	std::vector<std::thread> threads;
	std::vector<std::string> s;

	std::mt19937 gen(42);
	std::uniform_int_distribution<> rand_number(0, 9);
	for(int i=0;i<1000;++i){
		std::string tmp;
		for(int j=0;j<1000;++j)
			tmp.push_back(rand_number(gen)+'0');
		s.push_back(std::move(tmp));
	}

	for(int r=0;r<1000;++r){
		std::atomic<int> sum;
		for(const auto& i:s)
			threads.emplace_back([&i,&sum]{
				int res{};
				for(const auto& c:i)
					res+=c-'0';
				sum+=res;
			});
		for(auto& t:threads)
			t.join();
		threads.clear();
	}
	//std::cout<<sum<<std::endl;

	return 0;
}
