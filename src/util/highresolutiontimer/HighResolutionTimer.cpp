#if defined(__APPLE__)
// TARGET_OS_* are only defined once TargetConditionals.h is in scope. An
// undefined macro evaluates to 0, so without this BOTH the iOS and the macOS
// branch below compile to nothing -- a link error, not a compile error.
#include <TargetConditionals.h>
#endif
#include "util/highresolutiontimer/HighResolutionTimer.h"
#include "Common/precompiled.h"

#if TARGET_OS_IOS
#include <mach/mach_time.h>
#endif

HighResolutionTimer HighResolutionTimer::now()
{
#if BOOST_OS_WINDOWS
	LARGE_INTEGER pc;
	QueryPerformanceCounter(&pc);
	return HighResolutionTimer(pc.QuadPart);
#elif BOOST_OS_LINUX
    timespec pc;
    clock_gettime(CLOCK_MONOTONIC_RAW, &pc);
    uint64 nsec = (uint64)pc.tv_sec * (uint64)1000000000 + (uint64)pc.tv_nsec;
    return HighResolutionTimer(nsec);
#elif TARGET_OS_OSX
	return HighResolutionTimer(clock_gettime_nsec_np(CLOCK_MONOTONIC_RAW));
#elif TARGET_OS_IOS
	struct mach_timebase_info info;
	mach_timebase_info(&info);
	uint64 mach_time = mach_absolute_time();
	return HighResolutionTimer((mach_time * info.numer) / info.denom);
#elif BOOST_OS_BSD
    timespec pc;
    clock_gettime(CLOCK_MONOTONIC, &pc);
    uint64 nsec = (uint64)pc.tv_sec * (uint64)1000000000 + (uint64)pc.tv_nsec;
    return HighResolutionTimer(nsec);
#endif
}

HRTick HighResolutionTimer::getFrequency()
{
	return m_freq;
}

uint64 HighResolutionTimer::m_freq = []() -> uint64 {
#if BOOST_OS_WINDOWS
	LARGE_INTEGER freq;
	QueryPerformanceFrequency(&freq);
	return (uint64)(freq.QuadPart);
#elif TARGET_OS_OSX
	return 1000000000;
#elif TARGET_OS_IOS
	return 1000000000;
#elif BOOST_OS_BSD
	timespec pc;
	clock_getres(CLOCK_MONOTONIC, &pc);
	return (uint64)1000000000 / (uint64)pc.tv_nsec;
#else
    timespec pc;
    clock_getres(CLOCK_MONOTONIC_RAW, &pc);
    return (uint64)1000000000 / (uint64)pc.tv_nsec;
#endif
}();
