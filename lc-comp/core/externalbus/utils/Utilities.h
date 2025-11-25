#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/* generic helper utilities that are applicable across different interfaces */
#include <string>

namespace LTXC {
    namespace ExtItf {
        namespace utilities {
            std::string getTimeStamp();
            std::string getUserName();
        }
    }
}
