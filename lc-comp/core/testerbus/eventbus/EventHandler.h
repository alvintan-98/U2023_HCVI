#ifndef _CORE_TESTERBUS_EVENTHANDLER_H_
#define _CORE_TESTERBUS_EVENTHANDLER_H_
/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Event handler interface:
 *   Access to the EventHandler is protected, 
 *    it is only available to TesterItf sub-classes.
 *    
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "EventLink.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus {

			class EventHandler {
			public:
				EventHandler();
				virtual ~EventHandler();
				//------------------------------------------------------------------
				// Describe the Event capabilities for each instrument containing an EventLink.
				typedef std::pair<const InstrumentInfo*, const EventLink::CapabilitySet*> InstrCapability;
				typedef std::vector<InstrCapability> SystemCapabilities;
				virtual const SystemCapabilities &getSystemCapabilities() const =0;
				//------------------------------------------------------------------
				virtual void initHw(HWContext&) =0;
				//------------------------------------------------------------------
				virtual EventMessage *createMessage(EventFolder&, const Cosmos::PooledString&) =0;
				virtual void allocateEvents(EventFolder&) =0;
				//------------------------------------------------------------------
				virtual void displayEvents(std::ostream&) {}
				virtual void displayErrors(std::ostream&) {}
				virtual void displayConfig(std::ostream&) {}
				//---------------------------------------------------------
				virtual void registerEvents (HWContext&, EventFolder&) =0;
				virtual void clearHistory   (HWContext&, EventFolder&) =0;
				virtual void generateEvent  (HWContext&, EventMessage&) =0;
				virtual void syncronizeState(HWContext&) {} // Syncronize SW state to HW state.
				virtual bool hasEventOccured(HWContext&, const EventMessage&, bool readClear) { return false; }
				virtual void releaseEvents  (HWContext&, EventFolder&) =0;
				//---------------------------------------------------------
				virtual void setCurrentTime(EventTimeMark&) =0;
				//------------------------------------------------------------------
				virtual void iThreadTraceEvent(const EventTimeMark&) {}
				virtual void iThreadTraceError(const EventTimeMark&) {}
				//------------------------------------------------------------------
			private: // Disallow copying of any type.
				EventHandler (const EventHandler&);
				EventHandler &operator=(const EventHandler&);
			};
		}
	}
}
#endif // _CORE_TESTERBUS_EVENTHANDLER_H_
