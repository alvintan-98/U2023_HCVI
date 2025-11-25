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
This file contains a loopTimer object used in test-case timing of system methods.
 Typical usage:

   // Declare timer objects:
   LoopTimer  timerA("Name");  
   LoopTimer  timerB("Name");  
   int numIterations(100);

   // Do tests, with no IO activity going on.
   while (timerA.loop(numIterations)) doTestA();
   while (timerB.loopTag(numIterations)) doTestA();

   // After all tests are done, print test results.
   std::cout<<timerA<<std::endl;
   std::cout<<timerB<<std::endl;
*/
/*
Acknowledgments: Copied from XTOS system SW and made dependent on CpuTickTimer.
*/

#include <string>
#include <ostream>
#include "CpuTickTime.h"

namespace LTXC
{
	namespace Cosmos {

		class LoopTimer	{

			typedef CpuTickTime TimeVal;

			// Name of tagTimer
			std::string   _name;
			double        _testLimit;
			int           _startCount;
			int           _currentCount;

			// Start time for current loop time
			TimeVal _start;
			TimeVal _prev;

			// Min, Max, and Total duration of tagged time
			TimeVal _min;
			TimeVal _max;
			TimeVal _total;

		public:
			virtual ~LoopTimer();

			LoopTimer();
			LoopTimer(const std::string &name, double perLoopTestLimit = 0.0);

			LoopTimer(const LoopTimer&);
			LoopTimer &operator=(const LoopTimer&);

			// Rename a loop timer, resets to a clean state.
			LoopTimer &operator=(const std::string &name);

			// Update / establish test limit.
			LoopTimer &operator=(double perLoopTestLimit);

			// If test limit given and timerLoop has run, returns true / false 
			//  of testlimit check versus average test loop measurement.
			//  Otherwise always returns false.  IE. noTest == passed (false).
			//  This is a failflag, to allow multiples to be Or'd together making 
			//  an overall test flag.
			bool failed() const;

			//--------------------------------------------------
			// Loop operators take the numIterations and
			//  If not in a loop,
			//     use the value to initialize the loopCount. Return true.
			//  If in loop, decrement loopCount, when complete return false.
            //       following call will re-initialize looping.
			//
			// Basic loop control, meas loop start to end time.
			bool loop(int numIterations);

			// Loop control, with min/max accumulation of each iteration.
			bool loopTag(int numIterations);
			//--------------------------------------------------
			// External looping control, start to stop time measured / accumulated. Init clears for start.
			void startTag(bool init=false);
			void stopTag();
			//--------------------------------------------------
			double totalDuration() const { return _total.time(); }
			double itemDuration() const { return !_startCount ? 0 : (_total.time() / _startCount); }

			std::ostream &print(std::ostream &str) const;
		};

		//-----------------------------------------------------------------------------
		/**
		 * Print LoopTimer into a stream operator as:  <Name>: 502.00ms / 1000 = 23.452, (min/max: 21.132us / 24.123us)
		 */
		inline std::ostream &operator<<(std::ostream &str, const LoopTimer &rhs) {
			return rhs.print(str); }
		//-----------------------------------------------------------------------------
	}
}

