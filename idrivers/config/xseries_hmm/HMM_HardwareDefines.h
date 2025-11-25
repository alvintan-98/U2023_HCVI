#pragma once
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

namespace LTXC {
    namespace Xseries {
        class HMM_HARDWARE_DEFINES {
        public:
            //static const int instanceToPort(const int instance) { return (instance / 2) + 8; }
            // following are for indexing into the HMM port module (1-4) whether it is channel (A,B)
            static const int instanceToHwModIdx(const int instance) { return (instance / 2) + 1; }
            static const int instanceToHwModChan(const int instance) { return (instance % 2) + 1; }
            HMM_HARDWARE_DEFINES() = delete;
            HMM_HARDWARE_DEFINES(const HMM_HARDWARE_DEFINES&) = delete;
        };
    }
}
