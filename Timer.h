#pragma once

#include <stdlib.h>
#include <chrono>
#include <string>

class Timer {

    std::chrono::time_point<std::chrono::system_clock> tstart;
    std::chrono::time_point<std::chrono::system_clock> tend=std::chrono::time_point<std::chrono::system_clock>::min();
    bool started = false;
    char buffer[64];
   long long clocked=0;
	
  
public:
	Timer();
	Timer(long long);
	Timer(int h,int m,int s);
	void start();
	void stop();
	long long elapsed();
	std::string toHMSString();
	std::string toUSString();
	unsigned long long seconds();
	static unsigned long long toSeconds(long long us);
	void reset();
	long long total();


    operator std::string() {
        snprintf(buffer,64, "%lld", elapsed());
        return std::string(buffer);
    }

    operator long long() {
	return elapsed();
	}

    operator char* () {
        if (!started) snprintf(buffer, 64, "no duration");
        else {
            snprintf(buffer, 64, "%lld", elapsed());
        }
        return buffer;
    }

    bool operator >(Timer &t) {
	return elapsed()>t.elapsed();
	}


    bool operator <(Timer &t) {
	return elapsed()<t.elapsed();
	}

	void dump() {
		printf("%lld\n",elapsed());
	}

};
