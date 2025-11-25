/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CpuTickTime.h" // Assure can build standalone
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "Rdtsc.h"  // 32_to_64_porting
#include <iostream>
#include <thread>
#include <fstream>

using namespace LTXC;
using Cosmos::ProcCpuInfo;
using Cosmos::CpuTickTime;


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

const ProcCpuInfo &ProcCpuInfo::reference()
{
	static ProcCpuInfo cpuInfo;

	return cpuInfo;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

namespace {
	// Recommended mechanism to time something with rdtsc from Intel:
	// https://www.intel.com/content/www/us/en/embedded/training/ia-32-ia-64-benchmark-code-execution-paper.html
	unsigned long rdtscp_start()
	{
		unsigned long var;
		unsigned int hi, lo;

		__asm volatile ("cpuid\n\t"
			"rdtsc\n\t" : "=a" (lo), "=d" (hi)
			:: "%rbx", "%rcx");

		var = ((unsigned long)hi << 32) | lo;
		return (var);
	}

	unsigned long rdtscp_end()
	{
		unsigned long var;
		unsigned int hi, lo;

		__asm volatile ("rdtscp\n\t"
			"mov %%edx, %1\n\t"
			"mov %%eax, %0\n\t"
			"cpuid\n\t"  : "=r" (lo), "=r" (hi)
			:: "%rax", "%rbx", "%rcx", "%rdx");

		var = ((unsigned long)hi << 32) | lo;
		return (var);
	}

	uint64_t to_ns(const timespec &ts)
	{
		return ts.tv_sec * 1e9 + ts.tv_nsec;
	}
}

ProcCpuInfo::ProcCpuInfo():
	_tickRate(),
	_numProc(std::thread::hardware_concurrency())
{
	// If the tsc freq module is available, use it as it exposes the kernel calibrated ticks per ns value
	std::ifstream strm("/sys/devices/system/cpu/cpu0/tsc_freq_khz");
	if (strm)
	{
		strm >> _tickRate;
		_tickRate *= 1000; // khz to hz
	}
	else
	{
		struct timespec clock_start, clock_end;
		auto tsc1 = rdtscp_start();
		clock_gettime(CLOCK_MONOTONIC_RAW, &clock_start);
		auto tsc2 = rdtscp_end();
		auto tsc_start = (tsc1 + tsc2) / 2;

		struct timespec spec {0, 50000000}; // Time 50ms for calibration
		clock_nanosleep(CLOCK_REALTIME, 0, &spec, NULL);

		tsc1 = rdtscp_start();
		clock_gettime(CLOCK_MONOTONIC_RAW, &clock_end);
		tsc2 = rdtscp_end();
		auto tsc_end = (tsc1 + tsc2) / 2;

		auto elapsed_ticks = tsc_end - tsc_start;
		auto elapsed_ns = to_ns(clock_end) - to_ns(clock_start);
		_tickRate = static_cast<double>(elapsed_ticks) / elapsed_ns * 1e9;
	}
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

ProcCpuInfo::~ProcCpuInfo()
{
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

double ProcCpuInfo::ClockRate() const
{
	return _tickRate;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

int ProcCpuInfo::NumProcessors() const
{
	return _numProc;
}


namespace LTXC { namespace Cosmos {
// Print CpuProcInfo into a stream operator
std::ostream &operator<<(std::ostream &str, const ProcCpuInfo &rhs)
{
	str<<"CpuPerformance: NumProc= "<<rhs._numProc
	   <<", Speed= "<<FrequencyValue(rhs._tickRate)<<" ("<<SecondsValue(1.0/rhs._tickRate)<<" )";
	return str;
}
}}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
double CpuTickTime::getTickRate()
{
	return ProcCpuInfo::reference().ClockRate();
}

CpuTickTime::RawTickVal CpuTickTime::readCpuClockCount()
{
	return rdtscLtxc();  // 32_to_64_porting
}

double CpuTickTime::rawTime() const
{
	double val((double)_val);
	val /= getTickRate();
	return val;
}

double CpuTickTime::time() const
{
	double val((double)_val);
	val /= getTickRate();
	return val;
}

double CpuTickTime::time(const CpuTickTime &ref) const
{
	double val((double)_val);
	val /= getTickRate();
	val -= ref.rawTime();
	return val;
}

CpuTickTime::RawTickVal CpuTickTime::count() const
{ 
	return _val;
}

CpuTickTime::RawTickVal CpuTickTime::count(const CpuTickTime &ref) const
{
	return _val - ref.rawCount();
}

//-----------------------------------------------------------------------
