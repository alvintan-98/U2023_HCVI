#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "UnisonDriver.h"

namespace LTXC {
    namespace PHX_PRISM {

        class DIGPRISM_GDT_Instrument: public DSP_GDT_Instrument
        {
        public:
            DIGPRISM_GDT_Instrument(int hw_type) : DSP_GDT_Instrument(hw_type) {}

            void InitializeSpecific();
            void GetProperties(const PinML& Pins);
            void ApplyProperties(const PinM& Pin);
            void CheckProperties(const PinM& Pin);

        private:
            void SetEditable(int prop_id, const PinML& pins, const BoolM& state);
            void SetEditable(int prop_id, int pinIdx, int siteNum, bool state);
            void GetConnectionProperties(const PinML& Pins);
            void GetWaveformProperties(const PinML& Pins);
            void GetSequenceTable(const PinML &Pins);
            enum DIGPRISM_GDT_PANEL { DIGPRISM_GDT_PANEL_MAIN, DIGPRISM_GDT_PANEL_SECONDARY };
        };
    }
}
