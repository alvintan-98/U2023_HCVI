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
// 
// This object represents the Thor Pogo interposer module which is located on the RF-DI loadboard.
//  This is a DMDx compatible loadboard, accessed on PAX systems via the Pamola interface.
//  This object provides the IdEeprom access to the interposer module.
//  - This is not accessable via Xseries native interfaces
//  - All access is controlled via this module.
//  ** To adhere future structure needs this module obeys DMDx system Eeprom requirements.

#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/i2c/I2cEepromT1.h"

namespace LTXC
{
    namespace RFDirectDock {

        class RfInterceptor : public Core::InstrumentModule {
        public:
            RfInterceptor(Core::InstrumentInfo&, const std::string &name, Core::I2C_Bus& id);
            ~RfInterceptor();
            
            const Core::InstrumentId &getId() const { return _modId; }
            Core::IdEeprom *findIdEeprom() { return &_idEp; }
            bool validId(Core::HWContext&) { return true; }
            
            bool isAlive(Core::HWContext&, std::ostream *str=0) const;
            Core::Eeprom *findEeprom(const std::string&, std::string*);

            void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
            void hwProbe(Core::HWContext &hwc);
 
            RfInterceptor(const RfInterceptor&)=delete; // No copies
            RfInterceptor &operator=(const RfInterceptor&)=delete; // No assignment

        private:
            Core::I2C_EepromT1 _eep; // T1 24C64 eeprom or similar.  CANNOT BE a T0 eeprom.
            Core::IdEeprom     _idEp;
            Core::InstrumentId _modId;
            int _actualEeSize; // This is a DMDx type LBrd with user-access to eeprom data.  Assure 2byte eeprom is used, else issue config error.
            Core::I2C_Bus& _pogoI2c;
        };
    } // end namespace RFDirectDock
} // end namespace LTXC 

