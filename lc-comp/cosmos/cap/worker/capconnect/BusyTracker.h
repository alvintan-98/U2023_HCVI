/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    

#pragma once

/*! @file
 *  *** Not part of 3rd party interface:
 *  
 * CapImpl::BusyTracker.
 *   System level BusyTracker mechanism in the CapConnection area.
 *
 *   Provides a simple busy/activity tracking mechanism for a process.
 *   Mechanism maintains a list of registered BusyTracker activities.
 *   Includes a Cap wrapper so the busy activity can be made visible globally.
 *   
 *   BusyTracking is expected for any long duration activity that the user
 *   should be informed is occuring, as in FPGA / Flash programming.
 *
 *    Instantiation of a BusyTracker object will auto register the object.
 *    When the BusyTracker is destroyed, the activity is de-registered.
 *    The BusyTracker is intended to instantiated on a per-thread / stack-context basis.
 *
 *   When a process initiates & terminates Busy activity, the CapSession leader is informed.
 *   If this is the first activation of the BusyTracking mechanism, this will trigger
 *   a Cap::RootNavigator request to find the session leader (if there is one).
 *
*/
//-----------------------------------------------------------------------------

#include "cosmlib/string_util/PooledString.h"
#include "cosmlib/thread_support/Mutex.h"
#include "cosmlib/time/CpuTickTime.h"

namespace LTXC
{
	namespace Cosmos {

		class BusyTracker {
		public:
			BusyTracker(const PooledString&, int numSteps, double expDur=-1);
			~BusyTracker();

			void reportProgress(int stepNum, const PooledString &n= PooledString::nullStr(),
								int percentCmp=-1, double adjDuration=0);
			class Data {
			public:
				CpuTickTime  _execTime; // Contains exec time when completed.  Inits with start time.
				PooledString _trackerName;
				double       _expectedDur;
				int          _numSteps;
				pthread_t    _threadId;
				PooledString _stepName;
				int          _currStep;
				int          _actCount; // Simple count value to show activity.

				Data();
				Data(const PooledString&, int, double);
				Data(const Data&);
				Data &operator=(const Data&);
				~Data();
			};
			void extractData(Data&);

			typedef std::vector<Data> DataTable;
			static int getBusyActivity(Data &summary,  // Returns num busy activities.
									   Data *maxDuration  = 0,
									   Data *maxRemaining = 0,
									   Data *maxOverage   = 0,
									   DataTable *detail  = 0,
									   DataTable *completed = 0);
			static bool getBusySummary(std::string &val);
			static void shutdown(); // Called at process shutdown time.

		private:
			Mutex _dMu;
			Data  _data;

			// Disallow copies of any kind at base-class level.
			BusyTracker(const BusyTracker&);
			BusyTracker &operator=(const BusyTracker&);
		};
	}
}

//-----------------------------------------------------------------------------
