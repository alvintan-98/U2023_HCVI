/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
This file contains: The CpuTickTimer and /Proc/cpuinfo access objects

  The CPU Tick timer is an interface object to the CPU Clock Counter which
  runs at the CPU clock speed and is accessed with a single 64bit register read.
  It is available on all X86 based Cpu's since the 386 (circa 1993).
  The wrapper also supports delta and boolean check operations between tick objects.

  The /Proc/cpu_info helper object is included, as this information is needed
  inorder to determine the speed of the CPU clock which runs the timer.

  NOTE: While it is bad practice and should not be done, a multi-processor system 
   could have 2 different speed of CPU's installed.  This will be flagged by 
   ProcCpuInfo class at process startup and the fastest clock speed will be used.

   This will have the effect of making delay on the slower processor LONGER.
   Time measurements on the Slower processor will show as faster.
   The KEY is delays are LONGER so any wait will be assured to be done 
    which is the more critical item to be handled correctly.

  @warning contains non-portable assembler source ** compiler specific handling needed.
*/
/*
Acknowledgments: Created to emulate the Windows PerformanceCounter which is based on this CPU clock.
*/

#include <string>

namespace LTXC
{
	namespace Cosmos {

		class ProcCpuInfo {
			friend std::ostream &operator<<(std::ostream &str, const ProcCpuInfo&);

			double _tickRate;	// Ticks per second.
			int _numProc;		// Number of processors.

		public:
			static const ProcCpuInfo &reference(); // Access to singleton instance.

			double ClockRate() const;
			int NumProcessors() const;
		
		private:
			ProcCpuInfo();
			~ProcCpuInfo();

			// Disallow copies of any kind.
			ProcCpuInfo(const ProcCpuInfo&);
			ProcCpuInfo &operator=(const ProcCpuInfo&);
		};

		//-----------------------------------------------------------------------
		class CpuTickTime {
		public:
			typedef uint64_t RawTickVal;  // 32_to_64_porting

		private:
			RawTickVal _val;

			double rawTime() const;
			RawTickVal rawCount() const { return _val; }

		public:
			~CpuTickTime() {};

			CpuTickTime(int val=-1): _val((val<0)?readCpuClockCount():val) {}
			CpuTickTime(const CpuTickTime &rhs): _val(rhs._val) {}

			CpuTickTime &operator=(const CpuTickTime &rhs) {
				if (this != &rhs) {
					_val = rhs._val;
				}
				return *this;
			}
			CpuTickTime operator+=(const CpuTickTime &rhs) {
				_val += rhs.count();
				return *this;
			}
			CpuTickTime operator-=(const CpuTickTime &rhs) {
				_val -= rhs.count();
				return *this;
			}

			CpuTickTime &operator=(RawTickVal val) {
				_val = val;
				return *this; 
			}

			bool operator<(const  CpuTickTime &rhs) const { return _val <  rhs._val; }
			bool operator>(const  CpuTickTime &rhs) const { return _val >  rhs._val; }
			bool operator<=(const CpuTickTime &rhs) const { return _val <= rhs._val; }
			bool operator>=(const CpuTickTime &rhs) const { return _val >= rhs._val; }
			bool operator==(const CpuTickTime &rhs) const { return _val == rhs._val; }
			bool operator!=(const CpuTickTime &rhs) const { return _val != rhs._val; }

			static double getTickRate();
			static RawTickVal readCpuClockCount();

			void tag() { 
				_val = readCpuClockCount(); }

			double time() const; // Time with respect to instantiation reference.
			RawTickVal count() const;

			double time(const CpuTickTime &ref) const; // Delta time / count.
			RawTickVal count(const CpuTickTime &ref) const;
		};
	}
}

