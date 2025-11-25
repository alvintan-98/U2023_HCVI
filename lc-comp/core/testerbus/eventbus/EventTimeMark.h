#ifndef _CORE_TESTERBUS_EVENTTIMEMARK_H_
#define _CORE_TESTERBUS_EVENTTIMEMARK_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Event Time Mark:
 *   A time mark indicating when an event occured. 
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include <iostream>

namespace LTXC
{
	namespace Core {
		class EventMessage;
		class EventHandler;

		class EventTimeMark {
			friend std::ostream &operator<<(std::ostream &str, EventTimeMark const &rhs);
		public:
			enum mtype { Init, Sys, Clr };
			EventTimeMark(enum mtype mt=Init);
			EventTimeMark(EventTimeMark const &rhs);
			EventTimeMark(double markTime);
			EventTimeMark(double markTime, const EventMessage&, bool isCpu=false);
			~EventTimeMark();

			EventTimeMark &operator=(EventTimeMark const &rhs);

			bool operator<(EventTimeMark const &rhs) const;

			pthread_t    getThreadId() const;
			unsigned int getEventUid() const; // Event UID.
			bool      isCpuGenerated() const; // Cpu gen flag encoded in EventId field.
            bool       isSysTimeMark() const; // A system TimeMark.
            bool       isClrTimeMark() const; // A clear TimeMark.
			double getTime(const EventTimeMark *ref=0) const;

			void setTime(double);
			void updateMark(const EventMessage&, bool isCpu=false);

		private:
			friend class EventHandler;	// EventHandler can access/modify internal data.

			enum { EventIdMask=0x3fffffff, EventIsCpu=0x80000000, SysTimeMark=0x40000000, ClrTimeMark=0x40000001 };
			unsigned int _eventUid;
			pthread_t    _threadId;
			double       _markTime;
		};
	}
}
#endif // _CORE_TESTERBUS_EVENTTIMEMARK_H_
