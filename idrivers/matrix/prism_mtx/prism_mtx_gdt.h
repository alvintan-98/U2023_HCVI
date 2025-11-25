#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "support_lib/prism/idriver/prismGdtSupport.h"

namespace LTXC {
    namespace PHX_PRISM {

        class PRISM_MTX_GDT_Instrument: public MATRIX_GDT_Instrument
        {
        public:

            PRISM_MTX_GDT_Instrument(UTL_PROPERTY_MANAGER const *propMgr, bool isAwg, int hwTypeDsp, int hwTypeAlt, int hwTypeVcm, int hwTypeVcmAlt);
            void InitializeSpecific();

        protected:
            void GetProperties(PinML const &pins);  // Updates the GDT properties from the hardware.
            void ApplyProperties(PinM const &pin);  // Updates the hardware from the GDT properties.

        private:
            UTL_PROPERTY_MANAGER const *propMgr;
            const bool IsAwg;
            const int HwTypeAlt;
            const int HwTypeVcm;
            const int HwTypeVcmAlt;
            PrismGdtSupport *gdtSupport;
        };
    }
}
