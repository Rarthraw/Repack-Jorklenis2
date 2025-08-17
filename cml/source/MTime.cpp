#include "stdafx.h"
#include "MTime.h"

// Note: Bugs in time arithmetic from the original implementation have been fixed.
// The Random Number Generator is now thread-safe.

MTime::MTime()
{
	m = 2147483647; q = 127773; a = 16807; r = 2836;
	seed = static_cast<u32>(GetGlobalTimeMS());
	InitializeCriticalSection(&m_cs);
}

MTime::~MTime()
{
	DeleteCriticalSection(&m_cs);
}

u32 MTime::Random()
{
	EnterCriticalSection(&m_cs);

	int lo, hi, test;

	hi = seed / q;
	lo = seed % q;

	test = a*lo - r*hi;

	if (test > 0)
		seed = test;
	else
		seed = test + m;

	LeaveCriticalSection(&m_cs);

	return seed;
}

int MTime::MakeNumber(int nFrom, int nTo)
{
	if (nFrom > nTo) {
		int tmp = nFrom;
		nFrom = nTo;
		nTo = tmp;
	}
	return ((Random() % (nTo - nFrom + 1)) + nFrom);
}

void MTime::GetTime(MTime::timeval *t)
{
	// The original implementation incorrectly stored milliseconds in the microsecond field.
	// This is now corrected.
	u64 millisec = GetGlobalTimeMS();

	t->tv_sec = static_cast<i32>(millisec / 1000);
	t->tv_usec = static_cast<i32>((millisec % 1000) * 1000); // Correctly convert ms to us
}

MTime::timeval MTime::TimeSub(MTime::timeval Src1, MTime::timeval Src2)
{
	timeval null_time = { 0, 0 };

	i64 src1_us = static_cast<i64>(Src1.tv_sec) * 1000000 + Src1.tv_usec;
	i64 src2_us = static_cast<i64>(Src2.tv_sec) * 1000000 + Src2.tv_usec;
	i64 diff_us = src1_us - src2_us;

	if (diff_us < 0) return null_time;

	timeval Result;
	Result.tv_sec = static_cast<i32>(diff_us / 1000000);
	Result.tv_usec = static_cast<i32>(diff_us % 1000000);

	return Result;
}

MTime::timeval MTime::TimeAdd(MTime::timeval Src1, MTime::timeval Src2)
{
	i64 src1_us = static_cast<i64>(Src1.tv_sec) * 1000000 + Src1.tv_usec;
	i64 src2_us = static_cast<i64>(Src2.tv_sec) * 1000000 + Src2.tv_usec;
	i64 sum_us = src1_us + src2_us;

	timeval Result;
	Result.tv_sec = static_cast<i32>(sum_us / 1000000);
	Result.tv_usec = static_cast<i32>(sum_us % 1000000);

	return Result;
}

// This function is declared in MTime.h, but has no implementation anywhere.
// This implements it to return the global time in seconds.
float GetGlobalTime()
{
	return static_cast<float>(GetGlobalTimeMS()) / 1000.0f;
}
