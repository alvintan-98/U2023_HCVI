#pragma once
//-----------------------------------------------------------------------------------------------------
// WDSPJESDSupport.h
//-----------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *   WDSP/D JESD Support Module
*/

//-----------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------
#include "testerbus/hwaccess/HWContext.h"
#include "WDSPSupport.h"

// Support routines for the FPGA Jesd

namespace LTXC {
  namespace WDSP_DIG {
    // ---------------------------------------------------------------------------
    // class WDSPJESDSupport - JESD helper services
    // ---------------------------------------------------------------------------
    class WDSPJESDSupport {
      public:
        WDSPJESDSupport() {};
        static const WDSPJESDSupport &reference();
        bool Init(Core::HWContext& hwc) const;

        // Following 2 methods allow access to a hydrant in the Sailboat FPGA that
        // allows access to the Internal Jesd IP
        bool WriteToInternalJesd(Core::HWContext& hwc, unsigned int addr, unsigned int data) const;
        // The following method would be invoked for a single resource indicated via the hwc content. 
        // The caller is responsible for looping over desired resources.
        bool ReadFromInternalJesd(Core::HWContext& hwc, unsigned int addr, unsigned int& val) const;

        // Following 2 methods allow access to a hydrant in the Sailboat FPGA
        // that allows access to the Jesd Rx PHY IP
        bool WriteToPhyJesd(Core::HWContext& hwc, unsigned int addr, unsigned int data) const;
        // The following method would be invoked for a single segment indicated via the hwc content. 
        // The caller is responsible for looping over desired resources.
        bool ReadFromPhyJesd(Core::HWContext& hwc, unsigned int addr, unsigned int& val) const;

        // read-modify-write from QPLL and PLL registers in GTHE4_COMMON/GTHE4_CHANNEL register space 
        // (Table C-1 in UG576 and Table C-2 in UG576), using DRP mailbox access
        bool ReadModifyWriteToPhyJesd(Core::HWContext& hwc, unsigned phyAddr, unsigned commonAddr,
                                   unsigned readAddr, unsigned writeAddr, unsigned dataAndVal, unsigned dataOrVal) const;

        // Power up and down PLL circuits
        bool PowerUpDownPllCircuits(Core::HWContext& hwc) const; 

        // Set default PLL parameters (QPLL 1 selected). To be called in JESD Init()
        bool SetDefaultPllParams(Core::HWContext& hwc) const;

        // Change PLL parameters for QPLL1, QPLL0, or CPLL(not used)
        bool ChangePllParams(Core::HWContext& hwc, wdspPllSelect pllSel, uint32_t d) const;

        // Sync the JESD interface across the FPGA, ADC, and HMC
        bool SyncJesd(Core::HWContext& hwc) const;
        
        #ifdef UNUSED_CODE
        // Same as Sync Jesd, except only sysref timer is enabled rather than
        // reseeding the dividers
        bool ResyncJesd(Core::HWContext& hwc) const;

        // Sysref timer needs to already be enabled and needs to remain
        // enabled. Only to be used in sysref cal.
        bool QuickSyncJesd(Core::HWContext& hwc) const;
        #endif // UNUSED_CODE

        // Required call after changing converter rate
        bool UpdateJesdSettings(Core::HWContext& hwc, const Clk_Subsystem_Info& csi) const;

        // The following method would be invoked for a single segment indicated via the hwc content. 
        // The caller is responsible for looping over desired segments.
        // The following conditions imply a successful link status:
        // syncAchieved is true
        // sysrefCaptured is true
        // linkErrorStatus is 0
        // debugStatus is equal to the number of 0xE for the number of lanes
        bool GetFpgaJesdLinkStatus(Core::HWContext &hwc, bool& syncAchieved, bool& sysrefCaptured, uint32_t& linkErrorStatus, uint32_t& debugStatus) const;

        // Validate the Sailboat JESD registers are at the correct init state
        // If any registers are not at the appropriate state, the jesdHwState
        // vector will be filled with the failing registers.
        // If the jesdHwState vector is returned empty, it means all the Jesd
        // registers are at the init condition
        bool GetJesdIncorrectInitialHwRegStates(Core::HWContext &hwc, WDSPSupport::IncorrectClockHwStates &jesdHwState) const;

      private:
        // Disallow copies of any kind.
        WDSPJESDSupport(WDSPJESDSupport const &)=delete;
        WDSPJESDSupport &operator=(WDSPJESDSupport const &)=delete;
    };
  }
}
