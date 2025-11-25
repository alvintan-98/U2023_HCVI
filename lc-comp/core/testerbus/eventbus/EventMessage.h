#ifndef _CORE_TESTERBUS_EVENTMESSAGE_H_
#define _CORE_TESTERBUS_EVENTMESSAGE_H_
/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  EventMessage:
 *    An EventMessage represents a hw construct used to corrodinate activites 
 *    amoung a selected set of instruments on the TesterBus.  
 *    The eventMessage is a held in a parent EventFolder which defines the
 *    site / instrument list used to scope the included HW.
 *    The message comes in two parts:
 *     1. User event definitions (requests) for Generator & Actors.
 *         The resource is captured with site-specific (if any) knowledge.
 *     2. Instrument derived Generator & Actor actions to fufill the request.
 *
 *    The system supports a finite set of messages that must be allocated,
 *     along with proper mapping and setup on the individual instruments.
 *
 *     EventMessage->getHwId represents the system level id assigned to the event.
 *     EventMessage::Action->getHwId represents the assigned id for the action.
 *      for the typical Hw implementation, the mapping objects connect the
 *       system ID to the instrument-threadable action ID.
 *
 *    Actions are destroyed & rebuilt as the Message is built / rebuilt.
 *    Events are constant in that they exist as long as the message exists.
 *     To replace / exchange events, the message must be destroyed 
 *      and rebuilt with new versions of the required events.
 *    
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/ResourceCache.h"
#include "EventTimeMark.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus {
			class EventHandler;
		}
		class EventFolder;

        // Event exception types.
        //   EventAllocationError exception as an extension to the Cosmos::RuntimeError
        //     Detail needs to include MsgName=Value, MsgUid-xxx
        typedef Cosmos::AllocationError EventAllocationError;
        //     Action Detail needs to include Event[#uid]:<MsgName>, type <type>, [Act|Gen](Name), Slot=#
        typedef Cosmos::AllocationL2Error ActionAllocationError ;
        COSMOS_DEFINE_EXCEPTION(NoAvailableEvents,     ActionAllocationError);
        COSMOS_DEFINE_EXCEPTION(EventAlreadyAllocated, ActionAllocationError);

		class EventMessage : TesterBus::TesterItf {
			friend std::ostream &operator<<(std::ostream&, const EventMessage&);
		public:
			//------------------------------------------------------------------
			class Intent { // Represents the requested user intent.
				friend std::ostream &operator<<(std::ostream&, const Intent&);
			public:		  //  Data comes from user so PooledStrings are used.
				typedef std::set<Cosmos::PooledString, Cosmos::PooledString::CaselessCompare> AttributeSet;
				typedef std::map<Cosmos::PooledString, AttributeSet, Cosmos::PooledString::CaselessCompare> AttributeMap;
				Intent(const Cosmos::PooledString&, const Core::Resource&, const AttributeMap&);
				Intent(const Cosmos::PooledString&, const Core::Resource&, const std::string&);
				~Intent();
				const Cosmos::PooledString    &getName() const { return _name; }
				const AttributeMap      &getAttributes() const { return _atts; }
				const Core::ResourceCache &getResource() const { return _rsrc;  }
				bool operator<(const Intent &rhs) const { return Cosmos::PooledString::caselessCompare(getName().cString(), rhs.getName().cString()); }
                void printAttributes(std::ostream&) const;
			private:
				const Cosmos::PooledString _name;
				const Core::ResourceCache  _rsrc;
				const AttributeMap         _atts;

				// Disallow copies of any kind.
				Intent(const Intent&);
				Intent &operator=(const Intent&);
			};
			typedef std::vector<const Intent*> IntentList;
			//------------------------------------------------------------------
			//------------------------------------------------------------------
			class Action { // The resultant instrument-threadable actions.
				const Intent     &_intent;
				Core::ResourceCache _rsrc;
			public:
				Action(const Intent&, const Resource&);
				virtual ~Action();

				const EventMessage::Intent  &getIntent() const { return _intent; }
				const Core::ResourceCache &getResource() const { return _rsrc; }

				// Let subclass provide polymorphic EventMessage access method.
				virtual const EventMessage &getMessage() const =0;
				virtual int getHwId() const =0; // Hw ID from last registration.

				//-------------------------------------------------
				// Allocation mapping process.  
				//  Performed in succession.  All actions instantiate, all configure, all validate.
				virtual void configure() {} // Configure / compute any needed info.
				virtual bool validate(std::ostream&) { return false; } // Validate allocation.
				//-------------------------------------------------
				// HW execution
				virtual void    setup(HWContext&) =0; // Setup HW for execution: folder->register()
				virtual void    setupFinalize(HWContext&) {} // 2nd pass setup after all actions are setup
				virtual void   re_arm(HWContext&) =0; // (Re)arm for execution:  folder->clearHistory()
				virtual void  release(HWContext&) =0; // Release HW setup:       folder->release()

				//--------------------------------------------------------
				// Special needs CPU supported events, provides mechanism
				//  for CPU detection / generation / setup of an event.
				// * Supports 1 action per re-arm / execution loop.
				//---- Cpu generate/action: (CPU is generator) 
				virtual bool needsCpuAction() const { return false; }
				virtual void doCpuPreAction(HWContext&) { } // All pre's done before any posts.
				virtual void doCpuPostAction(HWContext&) { }
				//---- Cpu detection: (CPU is actor)
				virtual bool needsCpuPoll() const { return false; }
				virtual HwStatus::Event getCpuStatus() { return HwStatus::getNullEvent(); }
				//--------------------------------------------------------
				virtual void describeMapping(std::ostream&) const =0; // S18(E7=sA+pStr)
				virtual void displayDetail(std::ostream&, const std::string &offs="") const {};

			private: // Disallow copies of any kind.
				Action(const Action&);
				Action &operator=(const Action&);
			};
			typedef std::vector<Action*> ActionList;
			//------------------------------------------------------------------

			const EventFolder        &getFolder() const { return _parent; }
			const Cosmos::PooledString &getName() const { return _name; }

			unsigned int      getUid() const { return _uid; }
			pthread_t    getThreadId() const; // 0 == nonActive.
			bool isActive() const;
			virtual int getHwId() const =0; // Hw ID from last registration.

			//------------------------------------------------------------------
			// Construction interfaces.  ** Takes ownership of passed in objects.
			//  Changes here require folder allocation.
			void addIntent(const Intent*, bool isActor);
			virtual void addAction(Action*, bool isActor);
			void clearIntent();	// Also clears actions.
			void replaceIntent(const Intent* oldIntent, const Intent* newIntent);

			virtual void clearForRebuild();
			virtual void configureActions();
			virtual bool validateActions(std::ostream &errDetail);

			//------------------------------------------------------------------
			// Registration update interfaces.
			//  Changes here require registration to take effect.
			void setRecordMode(bool onFlg);

			// Depend on another message for generation.
			//  Can be a different folder.  Does not affect allocation.
			//  Can only depend on one message at a time.
			//  If supported by HW, can translate across message types.
			//  At registration time the depended event MUST BE registered.
			virtual bool isDependValid() const =0; // Checks that event is still registered.
			virtual void dependOn(const EventMessage&) =0; 
			virtual bool isDependent() const { return false; } // Checks if we depend on another message.
			virtual const EventMessage &getDependsOn() const =0;
			virtual void clearDependOn() =0;

			//------------------------------------------------------------------
			// Execution interfaces, with HW access.
			void generateEvent(Core::HWContext&);
			bool hasOccured(HWContext&) const;
			void clearHistory(HWContext&);
			//  without HW access.
			bool isRecorded() const;
			virtual bool hasOccured() const;
			virtual int recordEvent(double);
			virtual void clearHistory();
			virtual EventTimeMark lastOccurance() const;
			virtual int lastOccuranceIndex() const;
			virtual bool isCpuGenerated() const;

			// Query interfaces.
			const IntentList     &getActionIntent() const { return _actionIntent; }
			const IntentList &getGenerationIntent() const { return _generationIntent; }
			const ActionList     &getActorActions() const { return _actorActions; }
			const ActionList &getGeneratorActions() const { return _generatorActions; }

			void displayConfig(std::ostream&, const std::string &offs="") const;
            // This function is only implemented for XSeries
            virtual bool GetEventLineUsage( bool& systemLine, int& generatorCageMask, int& actorCageMask) { return false; }

			virtual std::string typeInfo() const; // Remote support needs CapAccess to the internal info.
			virtual void displayActs(std::ostream&, const std::string&) const {}
			virtual void displayGens(std::ostream&, const std::string&) const {}
		protected:
			virtual void print(std::ostream &str) const;

			//---------------------------------------------------------
			friend class EventFolder; // The Folder should be the only thing to destroy
			virtual ~EventMessage(); //  a EventMessage when the folder is deleted.
			//---------------------------------------------------------
			// Only Sub-classed objects can create an EventMessage.
			EventMessage(EventFolder&, const Cosmos::PooledString&);

			//---------------------------------------------------------
			EventFolder &_parent;

			const unsigned int         _uid;
			const Cosmos::PooledString _name;
			
			bool _toBeRecorded;
			int _lastOccurance; // parent.getMark(index) of last occurance.
			EventTimeMark _clearTimeMark;

			IntentList _generationIntent;
			IntentList _actionIntent;

			// Runtime section.
			ActionList _generatorActions;
			ActionList _actorActions;

			//-------------------------------------------------
			// Action type recording how event was used by CPU.  
			//  Info used by timeMark print routine for logging debug timeMark info.
			enum { NormEv, LocalInst, CpuGen, CpuWait } _actionType;

		private: // Disallow copies of any kind.
			EventMessage(const EventMessage&);
			EventMessage &operator=(const EventMessage&);
		};
	}
}
#endif // _CORE_TESTERBUS_EVENTMESSAGE_H_
