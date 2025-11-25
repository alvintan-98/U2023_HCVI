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
 * Cosmos::BusyMonitor.
 *   A pure-virtual thread based monitor of the BusyTracking CAP mechanism.
 *
 *    Provides a simple monitoring service that runs in a separate thread
 *    for the lifetime on the BusyMonitor object. 
 *
 *    It periodically polls the CapSession manager for any known busy information.
 *
 *    The pure virtual reportActivity method is called when:
 *      Session busy activity exists.
 *      Busy activity as terminated.
 *      ** For periodic checks with no activity, only the first 
 *          non-active detect will trigger a reportActivity call.
 *
*/
//-----------------------------------------------------------------------------

#include "cap/area/CapArea.h"
#include "cosmlib/thread_support/BasicThread.h"

namespace LTXC
{
	namespace Cosmos {

		class BusyMonitor {

			class TMonitor : public BasicThread {
				MutexCondition _quitMonitor;
				BusyMonitor *_parent; // Set to null when we are to quit.
				int  _pollMs; // mSec wait time.
				CapArea::Pointer _busyCap;
				bool _wasBusy; // prior status.

				void Exec();

			public:
				TMonitor(BusyMonitor&, const std::string&, double);
				~TMonitor();
				void startMon();
				void disconnect();

			private: // Disallow copies of any kind at base-class level.
				TMonitor(const TMonitor&);
				TMonitor &operator=(const TMonitor&);
			};
			TMonitor *_tMon;

			// Our data is only used by the thread when we are still connected.
			typedef std::pair<CapArea::Pointer, std::string> BusyStatus;
			typedef std::map<std::string, BusyStatus> ServerStatus;
			ServerStatus _priorStatus;

		public:
			BusyMonitor(const std::string &name, double pollPeriod=1/*in seconds*/);
			~BusyMonitor();

			virtual void startup();  // Triggers startup  of monitor thread after all initialized.
			virtual void shutdown(); // Triggers shutdown of monitor thread.

			bool isRunning() const { return _tMon->isRunning(); }

			// Pass thru the exceptions request to the monitor.
			bool                        hasException() const { return _tMon->hasException(); }
			BaseException          *getBaseException() const { return _tMon->getBaseException(); }
			const std::string &getStdExceptionString() const { return _tMon->getStdExceptionString(); }
			bool                 hasUnknownException() const { return _tMon->hasUnknownException(); }

			//----------------------------------------------------
			// Methods that run in thread.
			virtual void reportStatus(const ConstArrayOfString &servers);
			virtual void reportStatus(const std::string &summary, bool changed, CapArea::Pointer) =0;
			//-----------------------------------------------------

		private: // Disallow copies of any kind at base-class level.
			BusyMonitor(const BusyMonitor&);
			BusyMonitor &operator=(const BusyMonitor&);
		};
	}
}

//-----------------------------------------------------------------------------
