#ifndef PI_HPP
#define PI_HPP

#include<cmath>
#include<atomic>

namespace pi{
	long double calc_pi(size_t iter,std::atomic<bool>& stop){
		long double pi{};
		for(size_t i=0;i<iter;++i){
			if(stop)
				return pi;
			pi+=4*std::pow((long double)-1,i)/(2*i+1);
		}
		return pi;
	}
}

#endif
