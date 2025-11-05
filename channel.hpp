#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include<utility>
#include<expected>
#include<concepts>
#include<array>
#include<mutex>
#include<condition_variable>
#include<chrono>
#include<stdexcept>
#include<optional>

namespace chnl{
	class channel_error{
	private:
		std::string what_str;
	public:
		channel_error()noexcept{}

		constexpr channel_error(const std::string& _ws)noexcept:what_str{_ws}{}

		void error()const{
			throw std::runtime_error{what_str};
		}

		operator const char*()const noexcept{
			return what_str.c_str();
		}

		operator std::string()const noexcept{
			return what_str;
		}

		bool operator==(const channel_error& ex)const noexcept{
			return what_str==ex.what_str;
		}
	};

	inline static const channel_error
		channel_empty{"channel empty"},
		channel_timeout{"channel timeout"},
		channel_closed{"channel closed"},
		channel_lock_failed{"channel lock failed"};

	template<std::move_constructible T,size_t L>
	requires (L!=0)
	class channel{
	public:
		using value_type=T;
	private:
		struct message_queue{
			std::array<T,L> data;
			size_t h,t;//head, tail
			std::mutex mtx;
			std::condition_variable cv;
			size_t _size;
			bool closed;

			message_queue():h{0},t{0},_size{0},closed{false}{}

			template<std::convertible_to<value_type> _T>
			std::optional<channel_error> push(_T&& val){
				if(closed)
					return channel_closed;
				std::unique_lock lock(mtx);
				if(_size==L)
					cv.wait(lock,[this]{return _size!=L or closed;});
				if(closed)
					return channel_closed;
				if(_size==0)
					data.at(t)=std::forward<_T>(val);
				else
					data.at(t=(t+1)%L)=std::forward<_T>(val);
				++_size;
				lock.unlock();
				cv.notify_all();
				return {};
			}

			std::expected<value_type,channel_error> get(){
				if(closed)
					return std::unexpected{channel_closed};
				std::unique_lock lock(mtx);
				if(_size==0)
					cv.wait(lock,[this]{return _size!=0 or closed;});
				if(closed)
					return std::unexpected{channel_closed};
				value_type tmp{std::move(data.at(h))};
				if(_size!=1)
					h=(h+1)%L;
				--_size;
				lock.unlock();
				cv.notify_all();
				return std::move(tmp);
			}

			std::expected<value_type,channel_error> try_get(){
				if(closed)
					return std::unexpected{channel_closed};
				if(_size==0)
					return std::unexpected{channel_empty};
				std::unique_lock lock(mtx);
				if(not lock.try_lock())
					return std::unexpected{channel_lock_failed};
				value_type tmp{std::move(data.at(h))};
				if(_size!=1)
					h=(h+1)%L;
				--_size;
				lock.unlock();
				cv.notify_all();
				return std::move(tmp);
			}

			template<typename Rep,typename Period>
			std::expected<value_type,channel_error> get_for(const std::chrono::duration<Rep,Period>& timeout){
				if(closed)
					return std::unexpected{channel_closed};
				std::unique_lock lock(mtx);
				if(_size==0)
					if(not cv.wait_for(lock,timeout,[this]{return _size!=0 or closed;}))
						return std::unexpected{channel_timeout};
				if(closed)
					return std::unexpected{channel_closed};
				value_type tmp{std::move(data.at(h))};
				if(_size!=1)
					h=(h+1)%L;
				--_size;
				lock.unlock();
				cv.notify_all();
				return std::move(tmp);
			}
		}msg_que;
	public:
		class sender{
		private:
			message_queue& q;
		public:
			sender(message_queue& _q):q{_q}{}

			template<std::convertible_to<value_type> _T>
			std::optional<channel_error> send(_T&& val){
				return q.push(std::forward<_T>(val));
			}

			void close(){
				if(not q.closed)q.closed=true;
				q.cv.notify_all();
			}
		};

		class receiver{
		private:
			message_queue& q;
		public:
			receiver(message_queue& _q):q{_q}{}

			std::expected<value_type,channel_error> receive(){
				return q.get();
			}

			std::expected<value_type,channel_error> try_receive(){
				return q.try_get();
			}

			template<typename Rep,typename Period>
			std::expected<value_type,channel_error> receive_for(const std::chrono::duration<Rep,Period>& timeout){
				return q.get_for(timeout);
			}

			void close(){
				if(not q.closed)q.closed=true;
				q.cv.notify_all();
			}
		};

		sender new_sender(){return sender(msg_que);}

		receiver new_receiver(){return receiver(msg_que);}

		void close(){
			if(not msg_que.closed)msg_que.closed=true;
			msg_que.cv.notify_all();
		}

		~channel(){
			close();
		}
	};
}

#endif
