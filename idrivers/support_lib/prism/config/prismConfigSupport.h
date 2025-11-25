#pragma once
/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// common helpers for config idrivers for PHX_PRISM

#include "testerbus/resource/ResourceItem.h"

namespace LTXC {
    namespace PHX_PRISM {
        // ---------------------------------------------------------------------------
        // class PrismConfigSupport - ConfigSupport helper services
        // ---------------------------------------------------------------------------
        class PrismConfigSupport {
        public:
            // ---------------------------------------------------------------------------
            // Support function to return the 1st channel resource item for the given rsrcItem
            // e.g., Input                                      Output
            //       -----------------------------------        --------
            //       AWG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP
            //       AWG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_2_AP
            //       ...                                        ...
            //       AWG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_8_AP
            //       DIG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_1_AP
            //       DIG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_2_AP
            //       ...                                        ...
            //       DIG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_8_AP
            // ---------------------------------------------------------------------------
            static const Core::ResourceItem& getChannelFirstRsrcItem(const Core::ResourceItem& rsrcItem);

            // ---------------------------------------------------------------------------
            // Support function to return the 1st segment channel resource item for the given rsrcItem
            // e.g., Input                                      Output
            //       -----------------------------------        --------
            //       AWG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
            //       AWG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
            //       AWG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_3_AP (Seg2)
            //       ...                                        ...
            //       AWG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_7_AP (Seg4)
            //       DIG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
            //       DIG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
            //       DIG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_3_AP (Seg2)
            //       ...                                        ...
            //       DIG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_7_AP (Seg4)
            // ---------------------------------------------------------------------------
            static const Core::ResourceItem& getSegmentFirstRsrcItem(const Core::ResourceItem& rsrcItem);

            // ---------------------------------------------------------------------------
            // Support function to return the 1st slot resource item for the given rsrcItem
            // e.g., Input                                      Output
            //       -----------------------------------        --------
            //       AWG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
            //       AWG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
            //       AWG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
            //       ...                                        ...
            //       AWG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
            //       DIG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
            //       DIG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
            //       DIG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
            //       ...                                        ...
            //       DIG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
            // ---------------------------------------------------------------------------
            static const Core::ResourceItem& getSlotFirstRsrcItem(const Core::ResourceItem& rsrcItem);

            // ---------------------------------------------------------------------------
            // Support function to return the corresponding resource item from the other channel of the segment for the given rsrcItem
            // e.g., Input                                      Output
            //       -----------------------------------        -----------------------------------
            //       AWG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg1)
            //       AWG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg1)
            //       AWG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_4_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg2)
            //       ...                                        ...
            //       AWG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_7_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg4)
            //       DIG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg1)
            //       DIG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg1)
            //       DIG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_4_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg2)
            //       ...                                        ...
            //       DIG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_7_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg4)
            // ---------------------------------------------------------------------------
            static const Core::ResourceItem& getPairChannelRsrcItem(const Core::ResourceItem& rsrcItem);

            // ---------------------------------------------------------------------------
            // Support function to return the relative DSP channel id (AWG and DIG together)
            // e.g., Input                                      Output
            //       -----------------------------------        --------
            //       AWG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        0
            //       AWG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        1
            //       AWG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        2
            //       ...                                        ...
            //       AWG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        7
            //       DIG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        0
            //       DIG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        1
            //       DIG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        2
            //       ...                                        ...
            //       DIG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        7
            // ---------------------------------------------------------------------------
            static int getDspRelChannelId(const Core::ResourceItem& rsrcItem);

            // ---------------------------------------------------------------------------
            // Support function to return the relative DSP channel id from instrRelativeId (AWG and DIG together)
            // e.g., Input                                      Output
            //       -----------------------------------        --------
            //       0/1/2/3/8/9/10/11                          0
            //       4/5/6/7/12/13/14/15                        1
            //       16/17/18/19/24/25/26/27                    2
            //       20/21/22/23/28/29/30/31                    3
            //       32/33/34/35/40/41/42/43                    4
            //       36/37/38/39/44/45/46/47                    5
            //       48/49/50/51/56/57/58/59                    6
            //       52/53/54/55/60/61/62/63                    7
            // ---------------------------------------------------------------------------
            static int getDspRelChannelId(const int instrRelId);
        }; // class PrismConfigSupport
    }
}
