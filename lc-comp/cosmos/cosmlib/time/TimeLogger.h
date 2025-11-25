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

/*! @file
This file contains: The TimeLogger access objects

  The TimeLogger collects cpu runtime in a static storage object.  
  It is intended to be a light-weight collection object that can be compiled 
  into an application.  

  @warning contains non-portable assembler source ** compiler specific handling needed.
*/

#include "CpuTickTime.h"
#include "cosmlib/string_util/PooledString.h"
#include "cosmlib/thread_support/Mutex.h"

namespace LTXC
{
	namespace Cosmos {

		//-----------------------------------------------------------------------
		class TimeLogger {
            struct LogData {
                double  _time;
                int     _count;
                std::map<unsigned, int> _idCounts;
            LogData(): _time(0), _count(0) {}
            };
            typedef std::map<PooledString, LogData> LogTable;

            PooledString            _name;
            unsigned                _id;
            CpuTickTime::RawTickVal _startTag;

            class Manager {
                Mutex    _mu;
                LogTable _logTable;
                bool     _isActive;
                Manager();
                ~Manager();
            public:
                static Manager &get();
                bool isEnabled() const { return _isActive; }
                void setState(bool, bool);
                void doAccum(const PooledString&, unsigned, double);
                void dumpActivity(std::ostream&);
                Manager(const Manager&) = delete; // No copies.
                Manager &operator=(const Manager&) = delete; // No assignment.
            };

		public:
            TimeLogger(const Cosmos::PooledString&, unsigned id=0);
			~TimeLogger(); // Time is collected upon destruction.

            static bool isEnabled();
            static void enable(bool doClear=true); // default clears prior activity on activation.
            static void disable();
            static void dumpActivity(std::ostream&);

            TimeLogger(const TimeLogger&) = delete;  // no copies.
            TimeLogger &operator=(const TimeLogger&) = delete;  // no assignment.
		};
	}
}

