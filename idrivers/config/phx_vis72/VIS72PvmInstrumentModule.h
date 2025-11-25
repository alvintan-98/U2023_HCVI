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
/*! @file
 *
 *   PVM Module this module contain an IdEeprom for the Identification 
 *      of the module. The module contains 2 temperature sensors on
 *      th i2c bus.
 * 
 *    This module presence is determined by the validId method,
 *    which used the I2c device detect method.
 */
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/i2c/I2cEepromT1.h"
#include "instrument_generic/i2c/I2cTempLM75.h"

//lint -esym(1704, SALLAND::PHX_VIS72::VIS72PvmInstrumentModule::VIS72PvmInstrumentModule)
//lint -e{1712}

namespace LTXC
{
    namespace PHX_VIS72
    {
        class VIS72PvmInstrumentModule : public Core::InstrumentModule
        {
            public:
                VIS72PvmInstrumentModule(const Core::InstrumentInfo&, Core::I2C_Bus&, int);
                ~VIS72PvmInstrumentModule();

                virtual bool isAlive(Core::HWContext&, std::ostream *str=NULL) const;

                virtual const Core::InstrumentId &getId() const { return _modId; }
                virtual Core::IdEeprom *findIdEeprom() { return &_idEp; }
                virtual bool validId(Core::HWContext&);

                virtual Core::Eeprom *findEeprom(const std::string&, std::string*);

            protected:
                virtual void hwProbe(Core::HWContext&);
                virtual void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

            private:
                //lint -e(1725)
                Core::I2C_EepromT1 _eep; // Our ID sitting directly on parent Bus, dev0.
                Core::IdEeprom     _idEp;
                Core::I2C_Bus     &_iBus; // Our parent Bus.
                Core::InstrumentId _modId;

                Core::I2C_LM75TempSensor _tempSensor0;
                Core::I2C_LM75TempSensor _tempSensor1;

                // Disallow copies of any kind.
                VIS72PvmInstrumentModule(const VIS72PvmInstrumentModule&);
                VIS72PvmInstrumentModule &operator=(const VIS72PvmInstrumentModule&);
        };
    }
}
