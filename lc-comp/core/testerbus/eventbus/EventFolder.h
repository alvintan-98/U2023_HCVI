#ifndef _CORE_TESTERBUS_EVENTFOLDER_H_
#define _CORE_TESTERBUS_EVENTFOLDER_H_
/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  EventFolder: Contains a set of EventMessages used to control activity 
 *    on the system.  It provides an encapsulation to help system management
 *    providing:
 *      relationship scoping, used to assist Hw allocation / routing.
 *      execution lifetime (register / release)
 *      test activity reporting (EventTimeMark list).
 *
 *    Regarding threadSafety, the eventFolder has two areas:
 *      Access to test results, including adding of EventConsumers
 *       is thread-safe, and is accessable by any thread.
 *
 *      As for the setup and execution 
 *    
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "cosmlib/thread_support/AsyncFifo.h"
#include "EventMessage.h"

namespace LTXC 
{
	namespace Core {

		class EventFolder : public TesterBus::TesterItf {
		public:
			EventFolder(const std::string &n="");
			~EventFolder();			

			int getUid() const;
			pthread_t getThreadId() const;
			bool isRegistered() const;
			const std::string &getName() const;
            unsigned int getRegistrationCount() const;

			// Execution control
			void registerFolder(HWContext&);
			void releaseFolder(HWContext&);
			void clearHistory(HWContext&); // Clears recorded timeMarks.

            // Assure History TimeMarks are all collected for current HW condition.
            void syncronizeHistory(HWContext&) const; 

			//------------------------------------------------------			
			void setWaitForTimeout(double);
			double getWaitForTimeout() const;

			// EventMessage management.
			typedef std::vector <EventMessage*> MessageList;
			// Get message list for reference
			const MessageList &getMessages() const { return _messages; }

			// Create / add Event in the folder.
			EventMessage &createMessage(const Cosmos::PooledString&);
			void deleteMessage(EventMessage *evMsg);
			void deleteAllMessages();
			void markUpdated(); 	// For child messages to trigger rebuild updates.

			// AllocateEvents, having the referenced instruments 
			//  add the EventMessage::Action objects to our events.
			void allocateEvents();

			//--------------------------------------------
			// Get Message by id or name.  Exception if not in folder.
			EventMessage &getMessage(unsigned int eventUid) const;
			EventMessage &getMessage(const Cosmos::PooledString&) const;
			// Find returns null if not in folder.
			EventMessage *findMessage(const Cosmos::PooledString &name) const;

			//--------------------------------------------
			void setName(const std::string&);
			int  setDebugLevel(int val);
			void displayConfig(std::ostream&) const;
			void displayEvents(std::ostream&) const;

			//------------------------------------------------------
			//------------------------------------------------------
			// Result access: Thread-safe interfaces.
			int recordEvent(const EventTimeMark &tMark); // Used by Hw processing thread.

			// Access to EventTimeMark List cannot be direct, it must be Mutex-locked.
			int getNumMarks() const;
			EventTimeMark getMark(int index) const;
			const EventTimeMark &getRefTime() const;

			//--------------------------------------------
			// Event Consumer is some object interested to be 
			//  informed when a eventTimeMark is recieved.
			class EventConsumer {
				mutable Cosmos::AtomicCounter _refCount;
			protected: 
				virtual ~EventConsumer() {}	// Only deletable by destroy method.
			public:
				int getRefCount()  const { return _refCount.get(); }
				void incRefCount() const { _refCount.inc(); }
				void destroy()     const { if (_refCount.dec()) delete this; }
				EventConsumer() {}
				virtual void init() =0;   // Folder cleared for re-execute.
				virtual void notify() =0; // TimeMark was added to folder.
			private:
				EventConsumer(const EventConsumer&);
				EventConsumer &operator=(const EventConsumer&);
			};
			// Consumer update does not effect event state so is a 
			//  const <mutable> property of an event folder.
			void addEventConsumer(EventConsumer&) const;
			void removeEventConsumer(EventConsumer&) const;
			//--------------------------------------------

			//---------------------------------------------------
			// Basis Event Consumer with simple wakeup interface.
			class WaitForEvent : public EventConsumer {
				Cosmos::MutexCondition _muWaiter;
				const EventFolder &_par;
				bool _occurred;
			protected:
				virtual ~WaitForEvent(); // Only deletable by baseclass destroy.
			public:
				WaitForEvent(const EventFolder&);
				virtual bool waitForActivity(Cosmos::MicroSecDelay&); // Delay is timeout limit.
				virtual void init();   // Folder cleared for re-execute.
				virtual void notify(); // TimeMark was added to folder.
			private:
				WaitForEvent(const WaitForEvent&);
				WaitForEvent &operator=(const WaitForEvent&);
			};
			//---------------------------------------------------

		private:
			const int _uid;
			std::string  _name;	// Name of folder, used for debug Datalogging.
            
			MessageList _messages;
			typedef std::map<Cosmos::PooledString, EventMessage*> NameTable;
			NameTable _nameTbl;

			unsigned int _updateCount; // Inc'd on any structural change.
			unsigned int _buildCount; // Set in validateSetup.
			unsigned int _regCount; // Folder registration counter. Used in debugging.

			double       _waitForTimeout;
			TesterBus::ThreadInfo *_currTInfo;  // Only valid when registered. 

			// NOTE:: The EventFolder is owned by the given Thread/HWContext, 
			//  so in general does not need to be MutexLocked.  
			//  However, the markList and consumerList are accessed by both the 
			//   eventHandler and owner Thread/HWContext, so must be locked locally.
			mutable Cosmos::Mutex _markMutex;
			typedef std::vector <EventTimeMark> MarkList;
			MarkList _markList;
			EventTimeMark _refTime; // Ref time for folder start. Set with clearHistory.

			// List of "consumers" interested in being informed when an event is received
			typedef Cosmos::ManagedObjectSet<EventConsumer> ConsumerList;
			mutable ConsumerList _consumers;

		private: // Disallow copying of any type.
			EventFolder (const EventFolder&);
			EventFolder &operator=(const EventFolder&);
		};
	}
}
#endif // _CORE_TESTERBUS_EVENTFOLDER_H_
