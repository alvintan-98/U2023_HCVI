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

/*!
 * @file
 * @brief System time delay object supporting delayItem collections.
 * @ingroup CosmLib
 *
 * @class LTXC::Cosmos::MicroSecDelay
 * @brief Delay timer class of micro-second resolution
 *
 * This class provides the ability to time a delay in the background.
 * It keeps track of the delay permitting the caller to continue.
 *
 * @par Example1
 * @code
 * LTXC::Cosmos::MicroSecDelay delay(1000);	// 1ms
 * do_something();
 * if (!delay.isDone())
 *   do_something_else();
 * @endcode
 *
 * @par Example2
 * @code
 * LTXC::Cosmos::MicroSecDelay::wait(100);	// wait for 100us
 * @endcode
 *
 * @par Example3
 * @code
 * LTXC::Cosmos::MicroSecDelay delay;
 * do_xxx();
 * delay |= 500;
 * do_yyy();
 * delay |= 200;
 * delay.wait();	// wait for max of all the ORed delays
 * @endcode
 *
 * @note
 * On our systems we can only ever guarantee minimum delays.  If that are
 * actions that need fix time control they need to be run from the system
 * data_sequencer, under hardware control.
 *
 * @par How to handle waiting for wait-for-Busys and Delays-loops
 *
 * Our system is defined to be a multi-threading system, providing 
 * support for parallel site execution in separate threads.
 *
 * To support this we have implemented a special Cosmos::MicroSecDelay 
 * class, for handling the generic time-out and delay capabilities we need 
 * through-out our system. The following documentation will explain it's 
 * proper usage to some extent.
 *
 * In addition to this, we will also be adding sync Interrupt support behind 
 * the ITA.trigger area interface for execEngine.waitFor("MySyncName");
 *
 * The Cosmos::MicroSecDelay class is located in the cosmos/lib/time 
 * directory. This class is to be used for all delay's and Busy time-outs 
 * needed by the instrument drivers.
 *
 * This class uses the system sched_yield and system sleep calls to provide 
 * multi-threading capababilites for parallel-test. This is CRUTIAL to our 
 * system performance. 
 *
 * For isDone, if the delay is still active, sched_yield() is called to release 
 * the thread, allowing the next executable thread to run. If no other threads 
 * are available to run, the yield() will return immediately.
 *
 * For wait, if the delay is still active, Sleep(ms) is called with the 
 * milli-second part of the remaining delay, releasing the thread from the 
 * active thread list for Xms. If there is no milli-second part, it loops on 
 * sched_yield() releasing the thread until the delay is complete.
 *
 * This usage of the OS in the delay routine allows use to run in a 
 * multi-threading mode across multiple sites, transparently to the 
 * actual runtime system code. In fact, this is the only place in the 
 * system Architecture that we need to provide this capability.
 *
 * A key item here, is that a sched_yield() takes 0 time (approx 500ns actually) 
 * if no other threads are ready to run, so the overhead is virtualy non-existent 
 * in a single site application. However, in a multi-site application, it will 
 * allow the next site to get the CPU and do the needed processing.
 *
 * For this to work this to work properly though, all system code use must 
 * use this class properly.
 * 
 * The microSecDelay timer class uses the timer/CpuTickTimer which runs at the 
 * PC clock speed with minimal overhead.
 * 
 * The class uses overloading of the assignment operator (=) and the or 
 * operator (|).
 * @par
 * @code
 * {
 *    MicroSecDelay myTimer;
 *    myTimer = 10;  // Starts / reset timer for a 10us delay.
 *    myTimer |= 10; // Sets timer to a 10us delay if this is larger than the current timer value.
 * 
 *    myTimer |= yourTimer;  // Sets myTimer to larger of current value or yourTimer value.
 * 
 *    myTimer.wait()  // This will wait for the described delay to complete.
 * 
 *    myTimer.isDone();  // Returns True if the timer is done.
 * }
 * @endcode
 * 
 * For Busy loops, they MUST always be time-out protected, using this delay 
 * class. This will allow other threads access to the Hardware / Cpu while 
 * this thread is waiting for some activity.  Example:
 * @par
 * @code
 *   {
 *      MicroSecDelay myTimeOut;
 *      ~~~
 *      myTimeOut = 200;  // 200us time out.
 *      while ((Busy()) && (!myTimeOut.isDone()));
 * 
 *      if (Busy()) {  // Always Recheck busy state after loop.
 * 
 *        throw "Error, System is still busy after timeout";
 *      }
 *      ~~~~
 *   }
 * @endcode
 * @{
 * @ingroup CosmLib
 */
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <vector>
#include <ostream>
#include "cosmlib/thread_support/AtomicCounter.h"
#include "cosmlib/managed_object/ManagedObjectContainers.h"
#include <sys/time.h> // GCC 4.3 requires this to see timeval

namespace LTXC
{
	namespace Cosmos {
		class MicroSecDelay {
			typedef unsigned long long RawTimeVal;

		public:
			//----------------------------------------------------
			//----------------------------------------------------
			/*! @brief Pure virtual object used to register arbitrary delay items to the MicroSecDelay.  
			 *
			 *  These objects are used when exact time values are 
			 *  not know for an item to be waited on.  In this case a delayItem 
			 *  can be created and attached to the MicroSecDelay object.  Due to
			 *  the nature of the MicroSecDelay object and it's usage, several
			 *  MicroSecDelay objects (same thread) may end up referencing the 
			 *  same delayItem.  To assist with this, the isDone method and 
			 *  _expired value work together to manage this. The developer simply
			 *  needs to provide a resolveDelay method to determine when the Hw 
			 *  is done, and a canMerge method to identify if another DelayItem
			 *  can be merged together.
			 */
			class DelayItem {
				mutable AtomicCounter _refCount;
				// Absolute end time when the delayItem will be completed.
				//  Used when delay item has been resolved to a time value.
				RawTimeVal _expired;

			protected:
				/*! @brief This is called to resolve the remaining delay. 
				 *
				 * If called with okToSuspend == True, suspend for the event
				 * (via interrupt) if possible handling proper abort checking.
				 * If suspension is not possible simply return with: 
				 * @verbatim
				 *  Return: 0= hwDelay still active with no time expiration.
				 *         -1= delay is done with no extra time needed.
				 *   +usDelay= time remaining in microSeconds (us).
				 * @endverbatim
				 */
				virtual int resolveDelay(bool okToSuspend) = 0;
				
				/*! When MicroSecDelay's are accumulated, the delayItems are
				 *  also accumulated.  To help assure there are not un-needed
				 *   delayItems, they are checked to see if they can be merged.
				 *  If the called dlyItem can merge the inDly, it returns True
				 *  and the inDly will not be added to the list.
				 */
				virtual bool canMerge(DelayItem *inDly) = 0;

				//! Only sub-classing objects can instanciate.
				DelayItem(): _expired(0) {
				};
				//! Only deletable by self destroy method.
				virtual ~DelayItem() {
				};

			public:
				//! Managed object interface.
				void incRefCount() { _refCount.inc(); }
				void destroy()     { if (_refCount.dec()) delete this; }
				signed int getRefCount() const { return _refCount.get(); }

				//! Is our delay done, wait for interupt if supported when okToSuspend.
				bool isDone(MicroSecDelay &caller, bool okToSuspend);
				//! Merge with another DelayItem if possible.  Calls canMerge pure virtual.
				bool merge(DelayItem *inDly);

			private: // Disallow copies of any kind.
				DelayItem(const DelayItem&);
				DelayItem &operator=(const DelayItem&);
			};
			typedef	ManagedObjectPointer<DelayItem> DelayItemPtr;

			//! @cond DoNotProcess
			//----------------------------------------------------
			//----------------------------------------------------
			// Subclass delay driver, used where the system has HwSupport for
			//  an iterupt driven delay wait method. 
			// If registered, this object is used to
			//  perform the delay instead of sleep(x) with a busy loop around it.
			//  It is intended that the Hw can perform a better handling of small
			//  delays without burning Cpu time.
			// NOTE: MicroSecDelay still double checks delay using CPU perfcounter.
			class DelayDriver {
			protected:				// Only sub-classing objects can instanciate.
				DelayDriver() {
				};
				virtual ~DelayDriver() {
				};

				friend class MicroSecDelay;
				// MicroSecDelay is only object with access to the doDelay method.
				virtual void doDelay(unsigned int usDelay) = 0;

			public:
				// No public methods at all.

			private: // Disallow copies of any kind.
				DelayDriver(const DelayDriver&);
				DelayDriver &operator=(const DelayDriver&);
			};
			//----------------------------------------------------
			// Startup initialization of singleton internal info.
			static void registerDelayDriver(DelayDriver *);
			static void initialize();
			//----------------------------------------------------
			//----------------------------------------------------
			//! @endcond

			MicroSecDelay();
			virtual ~MicroSecDelay();

			MicroSecDelay(const MicroSecDelay&);
			virtual MicroSecDelay &operator=(const MicroSecDelay&);
			virtual MicroSecDelay &operator|=(const MicroSecDelay&);
			MicroSecDelay operator|(const MicroSecDelay &rhs) {
				return MicroSecDelay(*this) |= rhs; }

			MicroSecDelay(unsigned int useconds);
			virtual MicroSecDelay &operator=(unsigned int useconds);
			virtual MicroSecDelay &operator|=(unsigned int useconds);
			MicroSecDelay operator|(unsigned int useconds) {
				return MicroSecDelay(*this) |= useconds; }

			MicroSecDelay(DelayItemPtr);
			virtual MicroSecDelay &operator=(DelayItemPtr);
			virtual MicroSecDelay &operator|=(DelayItemPtr);
			MicroSecDelay operator|(DelayItemPtr item) {
				return MicroSecDelay(*this) |= item; }

			virtual bool isDone();
			virtual void wait();
			virtual void clear();
			virtual unsigned int remaining() const;

			//! Extract the remaining time in a timeval structure, defined in both windows & linux.
			//  Returns false if nothing remains.
			bool extract(struct timeval *remaining) const;

			//! Extract the remaining time in a linux timespec structure.
			//  Returns false if nothing remains.
			bool extract(struct timespec *remaining) const;

			static void wait(unsigned int wdly);
			static void wait(DelayItemPtr);

            // Debug helper, display state of delay. If wait, each item is waited on in assend/desend order.
            static void displayState(std::ostream&, MicroSecDelay&, bool doWait=false, bool desend=false);
            
		protected:
			typedef ManagedObjectVector<DelayItem> DlyItemList;

			void doDelay(unsigned int usDelay);
			bool itemNeeded(DelayItemPtr item);
			void checkForExpand(unsigned int needed);

			DlyItemList      _dlyList;
			const DlyItemList &getDlyItemList(const MicroSecDelay &rhs) { return rhs._dlyList; }
			
			//! End counter when the delay is to be completed
			RawTimeVal   _end;
		};

		const MicroSecDelay operator|(unsigned int lhs, const MicroSecDelay &rhs);
	}
}
//! @}
