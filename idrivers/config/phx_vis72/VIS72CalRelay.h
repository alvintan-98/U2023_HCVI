/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#pragma once

#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/spi/SpiBus.h"

namespace LTXC
{
    namespace PHX_VIS72
    {
        /* This class mimics an I2C Eeprom object. Instead of controllign an I2C device, it controls an SPI device.
         * The reason for this is that Eeprom object can be accessed through Unison by the other drivers. 
         * For SPI devices there is no such mechanism.
         * On the HAWK instrument the MAX7301 SPI shift register is controlled through the CPIn.
         */
        class VIS72CalRelay: public LTXC::Core::HwEeprom
        {
        public:
            VIS72CalRelay(const LTXC::Core::InstrumentInfo &iInfo, const std::string &name, LTXC::Core::SPI_Bus &spibus, LTXC::Core::RegisterBus &cpinbus);

            void reset(LTXC::Core::HWContext &hwc);
            int write(LTXC::Core::HWContext& hwc, int addr, const unsigned char data[], int size,
                      bool preClear=true, bool byPage=false);
        protected:
            virtual int eRead  (LTXC::Core::HWContext &hwc, int addr, unsigned char data[], int size){ return 0; }
            virtual int eWrite (LTXC::Core::HWContext &hwc, int addr, const unsigned char data[], int size, bool preClear, bool byPage)
            { return write(hwc, addr, data, size, preClear, byPage); }

        private:
            void setSPIRelay(LTXC::Core::HWContext &hwc, int _relay, int _close);
            void setCPINRelay(LTXC::Core::HWContext &hwc, int _relay, int _close);
            
            LTXC::Core::SPI_Bus&     _SPI_CalRelay; // spi access to cal relays
            LTXC::Core::RegisterBus& _CPIN_Bus;     // register bus to access CPIN cal relays

            // Disallow copies of any kind.
            VIS72CalRelay(const VIS72CalRelay&);
            VIS72CalRelay &operator=(const VIS72CalRelay&);
        };
    }
}
