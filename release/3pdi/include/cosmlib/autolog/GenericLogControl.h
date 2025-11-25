#pragma once
/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
// 
// GenericLogControl: Provides a lightweight access point to the Cosmos log interface
//   Allows applications with 3pdi access to control / mark logging points for debug.
// 
#include <ostream>
#include <string>

namespace LTXC
{
	namespace Cosmos {

		class GenericLogControl {
        public:
            static bool autoLogIsActivated();
            static bool autoLogIsEnabled(int emsk);
            static void autoLogEnable(int emsk);
            static void autoLogDisable(int emsk);
            static void autoLogMark(const std::string&);

            static bool timeLogIsEnabled();
            static void timeLogEnable(bool doClear=true); // default clears prior activity on activation.
            static void timeLogDisable();
            static void timeLogDumpActivity(std::ostream&);
            GenericLogControl() = delete;
            GenericLogControl(const GenericLogControl&) = delete;
		};
	}
}
