#pragma once
/*************************************************************************\
* (c) Copyright 2021-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
// 
//  HwBackground - Identifies system drivers that operate threading objects 
//    that run in the background that can have impact on an active testProgram.
//    This is required on X-series but is available for all systems.
//      The DataSequencer on X-Series capture register writes at the HW level.
//      This will capture background activity in addition to the planned capture data.
//      Upon re-execution of the sequence, any background cpu access during this this will
//      corrupt the playback sequence.
//    DMDx: is immune to this both for capture and playback.
//
//    Reporter: Pure virtual for background implementers to subclass.
//       Auto registers upon instantiation to the manager object.
//---------------------------------------------------------------------
//
#include "cosmlib/time/MicroSecDelay.h"

namespace LTXC {

    namespace CommonSys {
        //**************************************************
        // HW Background reporter:  
        //  Used to determine if HwBackground activity is possible, active, and wait-for. 
        class HwBackground {
        public:
            class Reporter {
            protected:
                Reporter(); // Auto registers to the HwBackground internal table.
                virtual ~Reporter(); // Auto de-registers from the internal table.
            public:
                virtual bool backgroundActive() = 0; // True if some background activity is running/pending.
                virtual bool waitFor(LTXC::Cosmos::MicroSecDelay &timeOut) =0; // Wait for activity. return false upon TimeOut. 
                
                Reporter(const Reporter&) = delete; // No copies
                Reporter &operator=(const Reporter&) = delete; // No assignment
            };

            static bool WaitForActivity(LTXC::Cosmos::MicroSecDelay &timeOut); // Returns false if TimeOut.
            static bool ActivityIsBusy();     // Returns true if any Reporter is active.
            static bool ActivityIsPossible(); // Returns true if any registered Reporters exist.

            HwBackground() = delete;
            HwBackground(const HwBackground&) = delete;
            HwBackground &operator=(const HwBackground&) = delete;
        };
        //**************************************************
    }
}
