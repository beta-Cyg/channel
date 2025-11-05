#include<mutex>
#include<condition_variable>
#include<thread>
#include<vector>
#include<iostream>
#include<atomic>
#include<random>
#include<queue>
#include<functional>
#include<list>

class thread_pool{
private:
	std::queue<std::function<void()>> task_queue;
	std::list<std::thread> threads;
	size_t max_task_count;
	std::mutex mtx;
	std::condition_variable cv;
	bool stop;
public:
	thread_pool(size_t _max_task_count = std::thread::hardware_concurrency())
	:max_task_count{_max_task_count},stop{false}{
		for(size_t i=0;i<_max_task_count;++i){
			threads.emplace_back([this]{
				while(true){
					std::function<void()> task;
					{
					std::unique_lock lock(mtx);
					cv.wait(lock,[this]{return stop or not task_queue.empty();});
					if(stop and task_queue.empty()){
						break;
					}
					task=std::move(task_queue.front());
					task_queue.pop();
					}
					try{
						task();
					}
					catch(std::exception& e){
						std::cerr<<e.what()<<std::endl;
						return;
					}
				}
			});
		}
	}

	void close(){
		{
		std::lock_guard lg(mtx);
		stop=true;
		}
		while(not task_queue.empty())cv.notify_all();
		for(auto& t:threads)
			t.join();
	}

	~thread_pool(){
		if(not stop)
			close();
	}

	void post(std::function<void()> task){
		{
		std::unique_lock lock(mtx);
		task_queue.push(std::move(task));
		}
		cv.notify_one();
	}
};

int main(){
	thread_pool pool;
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
			pool.post([&i,&sum]{
				int res{};
				for(const auto& c:i)
					res+=c-'0';
				sum+=res;
			});
	}
	pool.close();
	//std::cout<<sum<<std::endl;

	return 0;
}
