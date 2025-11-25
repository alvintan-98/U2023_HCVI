#pragma once
/*************************************************************************\
* (c) Copyright 2022-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "testerbus/hwstate/HwStateItem.h"
#include "testerbus/hwaccess/HWContext.h"
// IDriver::HwState : Contains the instrumentDriver HwState for a section of the system.
//  HwState must be subclassed by the associate InstrumentIDriver for each area it supports.
//   HwState created in the IDriver::CacheData.validate / setup methods.

namespace UTL 
{
    class TestStatusList;
    namespace IDriver {
        class HwState : public LTXC::Core::TesterBus::HwStateItem { // A Cosmos::ManagedObject
        protected:
            virtual ~HwState(); // Only deletable via destroy method.
            HwState(const LTXC::Cosmos::KeyNameToken &t, LTXC::Core::TesterBus::HwDesiredState *parent, bool isSiteAware);
        public:
            // *************************************************
            // ***** Required method for all HwStateItems subClasses:
            //  static const Cosmos::KeyNameToken &getLookupKey() =0;
            // *************************************************

            // Used to display full HwState.  Display initiated from ita Debug.HwState.XX common area.
            // Sub classes need sub-class to implement display methods.  Base implementation just 
            //  displays the one-line 'stdout<<*this' information provided by the print mechanism.
            virtual void display(std::ostream&, bool fullDetails=true, const std::string &offs="") const;

            // All implementations must provide the Resources that are associated with this HwState
            //  REM: The resource has all sites.  The actual load to HW will process with the current siteMask.
            virtual const LTXC::Core::Resource &getResource() = 0;

            virtual void setup     (LTXC::Core::HWContext&) = 0;    // All implementations must provide setup method.
            virtual void finalSetup(LTXC::Core::HWContext&) = 0;    // All implementations must provide finalSetup method.
            virtual void getTestStatus(LTXC::Core::HWContext&, UTL::TestStatusList&) = 0;    // All implementations must provide setup method.
            virtual void release   (LTXC::Core::HWContext&) = 0;    // All implementations must provide setup method.

            HwState(const HwState&) = delete; // No copies.
            HwState &operator=(const HwState&) = delete; // No assignment.
        };
    }
}
