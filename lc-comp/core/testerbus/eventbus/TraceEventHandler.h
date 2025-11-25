#ifndef _CORE_TESTERBUS_TRACEVENTHANDLER_H_
#define _CORE_TESTERBUS_TRACEVENTHANDLER_H_
/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  TesterBus Event tracer, used to perform event tracing when enabled.
 *   The tracer implements all the virtual methods of the baseClass, 
 *   logging information to the Cosmos::AutoLog when each method is called
 *   and then passes the information on to the implementing EventHandler.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "EventHandler.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus {
			class BusManager;

			class EventTracer : public EventHandler {
			protected:
				// The TesterBus::BusManager can create the SyncTracer object.
				friend class BusManager;
				//---------------------------------------------------------
				// Private use only, initializes critical sections 
				EventTracer(EventHandler &hdlr);
				~EventTracer();
				//---------------------------------------------------------
				const SystemCapabilities &getSystemCapabilities() const;
				//---------------------------------------------------------
				void initHw(HWContext&);
				//------------------------------------------------------------------
				EventMessage *createMessage(EventFolder&, const Cosmos::PooledString&);
				void allocateEvents(EventFolder&);
				//------------------------------------------------------------------
				void displayEvents(std::ostream &str);
				void displayErrors(std::ostream &str);
				void displayConfig(std::ostream &str);
				//---------------------------------------------------------
				void registerEvents (HWContext&, EventFolder&);
				void clearHistory   (HWContext&, EventFolder&);
				void generateEvent  (HWContext&, EventMessage &eMsg);
				bool hasEventOccured(HWContext&, const EventMessage &eMsg, bool readClear);
				void releaseEvents  (HWContext&, EventFolder&);
				//---------------------------------------------------------
				void setCurrentTime(EventTimeMark &tMark);
				//------------------------------------------------------------------
				void iThreadTraceEvent(const EventTimeMark&);
				void iThreadTraceError(const EventTimeMark&);
				//------------------------------------------------------------------
			private:
				//---------------------------------------------------------
				EventHandler &_handler; // The real implementer.

				//---------------------------------------------------------
				// Disallow copying of any type.
				EventTracer (const EventTracer &); // Disallow.
				EventTracer &operator = (const EventTracer &); // Disallow.
			};
		}
	}
}

#endif // _CORE_TESTERBUS_TRACEVENTHANDLER_H_
