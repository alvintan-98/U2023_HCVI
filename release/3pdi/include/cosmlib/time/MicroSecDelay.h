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

			class DelayItem {
				mutable AtomicCounter _refCount;
				// Absolute end time when the delayItem will be completed.
				//  Used when delay item has been resolved to a time value.
				RawTimeVal _expired;

			protected:

				virtual int resolveDelay(bool okToSuspend) = 0;
				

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
