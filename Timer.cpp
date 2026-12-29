#include "Timer.h" 

using namespace std::chrono;

void Timer::start() {
        tstart = std::chrono::system_clock::now();
}
void Timer::stop() {
        tend = std::chrono::system_clock::now();
	clocked+=elapsed();
}

long long Timer::total() {
	return clocked;
}

long long Timer::elapsed() {
	time_point<system_clock> tmp;
	if (tend==time_point<std::chrono::system_clock>::min()) {
        	tmp = std::chrono::system_clock::now();
	} else {
		tmp=tend;
	}
	std::chrono::microseconds duration = std::chrono::duration_cast<std::chrono::microseconds>(tmp - tstart);
	long long us=duration.count();
	return us;
}

std::string Timer::toHMSString() {
	long long us=elapsed();
	long long s=us/1000000;
	int h=s/3600;
	s=s-h*3600;
	int m=s/60;
	s=s-m*60;
	char buffer[32];
	snprintf(buffer,32,"%02d:%02d:%02d",(int) h,(int) m,(int) s);
	return std::string(buffer);
	
}

std::string Timer::toUSString() {
	char buffer[32];
	snprintf(buffer,32,"%lldus",elapsed());
	return std::string(buffer);
}

unsigned long long Timer::seconds() {
	return elapsed()/1000000;
}

unsigned long long Timer::toSeconds(long long us) {
	return us/1000000;
}

Timer::Timer() {
};

Timer::Timer(long long t) {
	started=true;
	tend=std::chrono::system_clock::now();
	tstart=tend-std::chrono::microseconds(t);

}

Timer::Timer(int h,int m,int s) {
	started=true;
	long long t=(long long) (h*3600)+(long long) (m*60)+(long long)(s);
	t=t*1000000;
	tend=std::chrono::system_clock::now();
	tstart=tend-std::chrono::microseconds(t);
}

	

void Timer::reset() {
	tstart = std::chrono::system_clock::now();
	tend=time_point<std::chrono::system_clock>::min();
	clocked=0;
}
