#pragma once
//-----------------------------------------------------------------------------------------------------
// WDSPHMCSupport.h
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
 *   WDSP/D HMC Support Module
*/

//-----------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------
#include "testerbus/hwaccess/HWContext.h"
#include "WDSPSupport.h"

// Support routines for programming the HMC7043
// See the tab "tasks" in the following spreadheet for more information:
// http://pdeng.ltx.com/projects/swordfish/phase3-design/HW-Analog./HMC7043wdsp.xlsx

namespace LTXC {
  namespace WDSP_DIG {
    // ---------------------------------------------------------------------------
    // class WDSPHmcSupport - HMC7043 helper services
    // ---------------------------------------------------------------------------
    class WDSPHMCSupport {
      public:
        WDSPHMCSupport() {};
        static WDSPHMCSupport &reference();
        bool Init(Core::HWContext& hwc) const;
        #ifdef UNUSED_CODE
        bool Reseed(Core::HWContext& hwc) const;
        #endif // UNUSED_CODE
        bool EnableTimer(Core::HWContext& hwc) const;
        bool SendSysrefPulse(Core::HWContext& hwc) const;
        bool ChangeDivRatios(Core::HWContext& hwc, uint16_t fpgaClkDiv, uint16_t sysrefClkDiv) const;        
        #ifdef UNUSED_CODE
        bool UpdateFpgaClkDivRatio(Core::HWContext& hwc, uint16_t fpgaClkDivRatio) const;
        bool UpdateSysrefDivRatio(Core::HWContext& hwc, uint16_t sysrefDivRatio) const;
        #endif // UNUSED_CODE
        bool GetHmcIncorrectInitialHwRegStates(Core::HWContext &hwc, WDSPSupport::IncorrectClockHwStates &hmcHwState) const;        
        bool GetFpgaClkDivRatio(Core::HWContext& hwc, uint16_t& fpgaClkDivRatio) const;

        std::pair<unsigned int, unsigned int> getSysrefDly(const unsigned int) const;
        void setSysrefDly(const unsigned int, const std::pair<unsigned int, unsigned int> &);

      private:
        typedef std::map <unsigned int, std::pair<unsigned int, unsigned int>> sysrefDly;
        sysrefDly sysrefMap;
        // Disallow copies of any kind.
        WDSPHMCSupport(WDSPHMCSupport const &)=delete;
        WDSPHMCSupport &operator=(WDSPHMCSupport const &)=delete;
    };
  }
}

