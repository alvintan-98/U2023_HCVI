#ifndef _CORE_TESTERBUS_HWSTATUS_H_
#define _CORE_TESTERBUS_HWSTATUS_H_
/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  General Status class to the system hardware
 *
 *   Provides visibility to context/register Status and Delay transactions.
 *   This allows these to be handled specially by the TesterBus::Register
 *   objects which can be specialized to utilize the hardware capabilities.
 *   It also facilitates usage in DataSequencer capture/replay mechanism.
 *
 *   Two base-class objects are provided:
 *     StatusTag:: provides a data-flow tag and status wait mechanism.
 *       builds on Cosmos::MicroSecDelay for usability in context waits.
 *
 *     StatusItem:: identifies a register bit to check for status.
 *
 *   They operate on the level of a single registerBus.  
 *   For dataSequencer usage, the dataSequencer must corrodinate 
 *   across the participating RegisterBus's.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "cosmlib/time/MicroSecDelay.h"
#include <string>

namespace LTXC
{
	namespace Core {
		class RegisterBus;
		class ResourceId;

		class HwStatus {
		public:

			// *******************************************************************
			typedef enum { Busy, Error, Info } BitType;
			class Item { // Const object from baseClass visbility.
				mutable Cosmos::AtomicCounter _refCount;
				const std::string _name;
				const BitType _type;
			protected: // Only creatable by sub-class implementations.
				Item(const std::string &n, BitType t=Busy);
				virtual ~Item(); // Only deletable by baseclass destroy method.

			public:
				void incRefCount() const { _refCount.inc(); }
				void destroy()     const { if (_refCount.dec()) delete this; }

				const std::string     &getName() const { return _name; }
				BitType                getType() const { return _type; }
				int                    isClear() const { return !isSet(); }

				virtual bool isSet() const =0;
				virtual bool operator==(const Item&) const =0;
				bool operator!=(const Item &rhs) const { return !(*this == rhs); }

				virtual Item &wrappedSelf() { return *this; }

			private: // Disallow copies of any kind.
				Item(const Item&);
				Item &operator=(const Item&);
			};
			typedef Cosmos::ManagedObjectPointer<Item> ItemPtr;

			// *******************************************************************
			typedef enum { IsClear=0x0, IsSet=0x1, _Occured= 0x2, _TimedOut=0x4 } Condition;
			class Event {
			public:
				Event(ItemPtr, Condition);
				Event(const Event&);
				~Event();

				Event &operator=(const Event&);

				void clearOccurance(); // Captures current state for edge events.
				bool hasTransitioned(); // Returns true ONCE after cleared, when transition is detected.
				// Caller can force a timeOut condition.
				bool hasOccured(bool forceTimeOut); // Once captured, stays set until cleared.
				bool hasTimedOut() const;

				Condition getCondition() const;
				ItemPtr        getItem() const;
				std::string    getName() const;

				bool operator==(const Event&) const;
				bool operator!=(const Event &rhs) const { return !(*this == rhs); }

			private:
				ItemPtr _ref;
				int     _cond;
			};
			typedef std::vector<Event> EventTbl;
			static Event getNullEvent(Condition c=IsSet);

			// *******************************************************************
			class Tag : public Cosmos::MicroSecDelay::DelayItem {
			protected:
				unsigned int _usDly; // Initial delay value.
				int _usMaxTOut; // Largest timeout of any event.
				Cosmos::MicroSecDelay _tout;

				EventTbl _evTbl;

				void accumTimeOut(int usTimeout);
				Event *firstActiveEvent();

				Tag(unsigned int usDly); // Only creatable by sub-class implementations.
				virtual ~Tag(); // Only deletable by baseclass destroy method.
			public:
				virtual unsigned int tagId() const { return 0; }

				// Moved to public space so can be called via tracerTag.
				virtual bool canMerge(Cosmos::MicroSecDelay::DelayItem*) =0;
				virtual int resolveDelay(bool okToSuspend) =0;

				// Timeout handled across all events.  
				//  <=0 is unlimited, -1 forces unlimited for all.
				//  Longest TimeOut (exc 0) is applied to all events.
				virtual void append(const Event&, int usTimeout);
				virtual bool isDone();

				// Initial delay and EventTable access used with re-play operations.
				virtual unsigned int initialDelay() const { return _usDly; }
				virtual const EventTbl  getEvents() const { return _evTbl; }
				virtual int            maxTimeOut() const { return _usMaxTOut; }

				void append(const Event &e, unsigned int usTimeout) {
					append(e, ((int)usTimeout)); } // Auto convert unsigned to int

				// Disallow auto conversion of float to int.
				// Auto convert does not account for value in 1us LSB.
				void append(const Event&, double usTimeout) = delete;

				virtual Tag &wrappedSelf() { return *this; }
				bool hasTimedOut();

			private: // Disallow copies of any kind.
				Tag(const Tag&);
				Tag &operator=(const Tag&);
			};
			typedef Cosmos::ManagedObjectPointer<Tag> TagPtr;

		private:
			// For now there is no HwStatus top-level existence.
			HwStatus(); // It is only a forced usage namespace.

			// Disallow copies of any kind.
			HwStatus(const HwStatus&);
			HwStatus &operator=(const HwStatus&);
		};

		//------------------------------------------------------------------
		//------------------------------------------------------------------
		// Generic HwStatus::Item for basic status register support.
		//  Allows standalone interigation of the HwStatus.
		class HwRegisterStatus : public HwStatus::Item {
			const ResourceId *_rId; // Captured ResourceId.
			RegisterBus &_rBus; // RegisterBus, (from RsrcItem if given)
			unsigned int _func;	// Func # to read, including captured offset.
			unsigned int _mask; // Bits of interest.
			unsigned int _xor;	// Xor to apply to result.
			bool         _nz;	// TestFor Non-Zero result, or Zero result.

		protected:
			virtual ~HwRegisterStatus(); // Only deletable by baseclass destroy method.

		public:
			typedef Cosmos::ManagedObjectPointer<HwRegisterStatus> Pointer;

			HwRegisterStatus(RegisterBus&, unsigned int func, unsigned int mask, 
							 unsigned int xorr=0, bool nz=true, const std::string &n="", 
							 HwStatus::BitType t=HwStatus::Busy);
			HwRegisterStatus(const ResourceId&, unsigned int func, unsigned int mask, 
							 unsigned int xorr=0, bool nz=true, const std::string &n="", 
							 HwStatus::BitType t=HwStatus::Busy);

			// Allow subclasses to extend for specialized HW capabilities.
			virtual bool isSet() const; // ((RegData ^ xor) & mask) [ !=0 (nz) OR ==0 (!nz) ]
			virtual bool operator==(const Item&) const;

			const ResourceId &getResourceId() const;
			RegisterBus &getRegisterBus() const;
			unsigned int getFunc() const { return _func; }
			unsigned int getMask() const { return _mask; }
			unsigned int  getXor() const { return _xor; }
			bool        getNZero() const { return _nz; }

		private: // Disallow copies of any kind.
			HwRegisterStatus(const HwRegisterStatus&);
			HwRegisterStatus &operator=(const HwRegisterStatus&);
		};

		//------------------------------------------------------------------
		// Provides a simple Delay tag, for attachment to a hwDelay.
		class BasicDelayTag : public HwStatus::Tag {
			Cosmos::MicroSecDelay _timer; // remaining dly.
            const unsigned _id;
		protected:
			virtual ~BasicDelayTag(); // Only deletable by baseclass destroy method.
		public:
			BasicDelayTag(unsigned int usDly);
            unsigned int tagId() const { return _id; }
			bool canMerge(Cosmos::MicroSecDelay::DelayItem*);
			int resolveDelay(bool); // returns remaining delay or -1 if done.
		private: // Disallow copies of any kind.
			BasicDelayTag(const BasicDelayTag&);
			BasicDelayTag &operator=(const BasicDelayTag&);
		};

		//------------------------------------------------------------------
		// Provides a simple accumulation tag
		class BasicAccumTag : public Core::HwStatus::Tag {
		    std::vector<Core::HwStatus::TagPtr> _tags; 
		public:
		    BasicAccumTag(unsigned int usTimeout): Tag(0)  { accumTimeOut(usTimeout); }
			~BasicAccumTag() {}
			bool canMerge(Cosmos::MicroSecDelay::DelayItem*) { return false; }
			int resolveDelay(bool okToSuspend);
			void accum(const Core::HwStatus::TagPtr &tag);
		private: // Disallow copies of any kind.
			BasicAccumTag(const BasicAccumTag&);
			BasicAccumTag &operator=(const BasicAccumTag&);
		};
		//------------------------------------------------------------------
	}
}
#endif // _CORE_TESTERBUS_HWSTATUS_H_
