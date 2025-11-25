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

#include "instrument_generic/generic/InstrumentModule.h"
#include "config/infrastructures/XseriesInfrastruc/loadboard/LBEepSec.h"
#include "config/infrastructures/XseriesInfrastruc/databus/XseriesIdTranslator.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "instrument_generic/fpga/CpldFpga.h"

namespace LTXC
{
    namespace TIB {

        class TibRfEnc : public Core::InstrumentModule {
        public:
            TibRfEnc(Core::InstrumentInfo&, const std::string &name, Core::I2C_Bus& id, Core::RegisterBus&);
            ~TibRfEnc();

            const Core::InstrumentId &getId() const { return _modId; }
            Core::IdEeprom *findIdEeprom() { return &_idEp; }
            bool validId(Core::HWContext&) { return true; }
            
            bool isAlive(Core::HWContext&, std::ostream *str=0) const;
            Core::Eeprom *findEeprom(const std::string&, std::string*);

            void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
            void hwProbe(Core::HWContext &hwc);
            void selfInit(Core::HWContext &hwc);
 
            TibRfEnc(const TibRfEnc&)=delete; // No copies
            TibRfEnc &operator=(const TibRfEnc&)=delete; // No assignment

        private:
            Core::I2C_EepromT0 _eep;
            Xseries::XseriesIdTranslator _idEp; // Our Id is in Xseries format.
            Core::InstrumentId _modId;
            
            Core::I2C_Bus&     _encI2c;
            Core::RegisterBus& _regBus;
            Core::CpldFpga     _encCpld;
            
        }; // end class TibRfEnc
    } // end namespace TIB
} // end namespace LTXC 

