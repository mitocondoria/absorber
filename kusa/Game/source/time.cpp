#include "time.h"
Time& Time::instance() {
	static Time time;
	return time;
}