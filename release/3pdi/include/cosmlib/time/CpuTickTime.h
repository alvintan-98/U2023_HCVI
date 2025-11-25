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

