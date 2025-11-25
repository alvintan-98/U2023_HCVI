#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// common helpers for config idrivers for WDSP

#include "testerbus/resource/ResourceItem.h"

namespace LTXC {
  namespace Core {
    class Resource; // forward
  }
  namespace WDSP_DIG {
    // ---------------------------------------------------------------------------
    // class WDSPConfigSupport - ConfigSupport helper services
    // ---------------------------------------------------------------------------
    class WDSPConfigSupport {
    public:
      // ---------------------------------------------------------------------------
      // Support function to return the 1st channel resource item for the given rsrcItem
      // e.g., Input            Output
      //       ---------        -------
      //       DIG_1_A/B        DIG_1_A
      //       DIG_2_A/B        DIG_2_A
      //       DIG_3_A/B        DIG_3_A
      //       DIG_4_A/B        DIG_4_A
      // ---------------------------------------------------------------------------
      static Core::ResourceItem const &getDigChannelFirstRsrcItem(Core::ResourceItem const &rsrcItem);

      // ---------------------------------------------------------------------------
      // Support function to return the relative DSP channel id (AWG and DIG together)
      // e.g., Input            Output
      //       ---------        -------
      //       DIG_1_A/B        1
      //       DIG_2_A/B        2
      //       DIG_3_A/B        3
      //       DIG_4_A/B        4
      //       AWG_1_I          1
      //       AWG_1_Q          2
      //       AWG_2_I          3
      //       AWG_2_Q          4
      // ---------------------------------------------------------------------------
      static int getDspRelChannelId(const Core::ResourceItem& rsrcItem);

      // ---------------------------------------------------------------------------
      // Support function to return the relative DSP channel id from instrRelativeId (AWG and DIG together)
      // e.g., Input      Output
      //       -----     --------
      //         0           1   DIG_1_A
      //         1           1   DIG_1_B
      //         2           2   DIG_2_A
      //         3           2   DIG_2_B
      //         4           3   DIG_3_A
      //         5           3   DIG_3_B
      //         6           4   DIG_4_A
      //         7           4   DIG_4_B

      //         4 TODO      1   AWG_1_I
      //         5 TODO      2   AWG_1_Q
      // ---------------------------------------------------------------------------
      static int getDspRelChannelId(const int instrRelId);

      // ---------------------------------------------------------------------------
      // For UT debug only
      static bool IsForceHwRead;
      static std::vector<bool> IsCrossSegmentStatus;

      // ---------------------------------------------------------------------------
      // Support function to return the adc resource string name, regbus string, and relative DSP channel id from instrRelativeId 
      // e.g., Input Output(Ch)    AdcRsrc         AdcRegBus        
      //       ----- --------    -----------      -----------    
      //         0      1      Slotxx.DIGADC_1     AD9689Seg1
      //         1      1      Slotxx.DIGADC_1     AD9689Seg1
      //         2      2      Slotxx.DIGADC_2     AD9689Seg1
      //         3      2      Slotxx.DIGADC_2     AD9689Seg1
      //         4      3      Slotxx.DIGADC_3     AD9689Seg2
      //         5      3      Slotxx.DIGADC_3     AD9689Seg2
      //         6      4      Slotxx.DIGADC_4     AD9689Seg2
      //         7      4      Slotxx.DIGADC_4     AD9689Seg2
      // ---------------------------------------------------------------------------
      static int getAdcRsrcStrFromRelId(const int instrRelId, const int slotId, std::string &adcRsrc, std::string &adcRegBus);
      static int getDfaRsrcStrFromRelId(const int instrRelId, const int slotId, std::string &dfaRsrc, std::string &dfaRegBus);
      // ---------------------------------------------------------------------------

      Core::Resource getAdcRsrcStrFromRelId(const Core::Resource groupRsrc, const int slotId, int &chan, std::string &adcRegBus);
    }; // class WDSPConfigSupport
  }

}
