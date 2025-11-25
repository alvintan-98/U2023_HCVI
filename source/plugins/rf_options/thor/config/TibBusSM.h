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
//  This represents the Tib bus owner
// 

#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include "config/infrastructures/XseriesInfrastruc/loadboard/LBEepSec.h"
#include "config/infrastructures/XseriesInfrastruc/databus/XseriesIdTranslator.h"
#include "instrument_generic/fpga/CpldFpga.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "TibDutBus.h"
#include "TibI2cBus.h"

namespace LTXC {
    namespace TIB {

        class TibBusSM: public Core::InstrumentBusSM    {
        public:
            enum TibType {
                TIB1,
                TIB2
            };

        private:
            CommonSys::LoadBoard::HwInterface &_testheadIf; // The HW interface we are connected to.
            Core::RegisterBus *_oviS2Bus; // Ovi Bus from slot2 used to control DutBus routing. (For TIB1, TIB2 support)
            Core::RegisterBus *_oviS3Bus; // Ovi Bus from slot3 used to control DutBus routing. (For TIB2       support)
            Core::EventLink _eLink;    // Empty event link, Trigger support comes from the AWG/DIG.
            Core::I2C_EepromT0           _brdIdEep;     // Our instrument eeprom with our Id.
            Xseries::XseriesIdTranslator _idTranslator; // Our Id is in Xseries format.
            Xseries::LBEepScratchSec     _scratchData;
            Xseries::LBEepUserSec        _userData;

            // Base DutBuss's. These cannot be given to others they will not SIM_TRACE.
            //   The registered interface needs to be given to others. 
            //   TibBusSM is responsible to make this happen.
            TibDutBus   _encBus1;     // Tib Enclosure1 DutBus.
            TibDutBus   _encBus2;     // Tib Enclosure2 DutBus.
            TibDutBus   _encBus3;     // Tib Enclosure3 DutBus.
            TibDutBus   _encBus4;     // Tib Enclosure4 DutBus.
            TibDutBus   _encBus5;     // Tib Enclosure5 DutBus.
            TibDutBus   _encBus6;     // Tib Enclosure6 DutBus.
            TibDutBus   _encBus7;     // Tib Enclosure7 DutBus.
            TibDutBus   _encBus8;     // Tib Enclosure8 DutBus.
            TibBCastBus _encBCastBus;    // Broadcast Bus: Register 0x10 is Enclosure select.

            Core::RegisterBus &_thorBus1; // Registered version of _encBus1
            Core::RegisterBus &_thorBus2; // Registered version of _encBus2
            Core::RegisterBus &_thorBus3; // Registered version of _encBus3
            Core::RegisterBus &_thorBus4; // Registered version of _encBus4
            Core::RegisterBus &_thorBus5; // Registered version of _encBus5
            Core::RegisterBus &_thorBus6; // Registered version of _encBus6
            Core::RegisterBus &_thorBus7; // Registered version of _encBus7
            Core::RegisterBus &_thorBus8; // Registered version of _encBus8
            Core::RegisterBus &_thorBCast;// Registered version of _encBCastBus

            // I2c buss's
            TibI2cBus   _thorI2c1;   // Tib Enclosure1 I2cBus.
            TibI2cBus   _thorI2c2;   // Tib Enclosure2 I2cBus.
            TibI2cBus   _thorI2c3;   // Tib Enclosure3 I2cBus.
            TibI2cBus   _thorI2c4;   // Tib Enclosure4 I2cBus.
            TibI2cBus   _thorI2c5;   // Tib Enclosure5 I2cBus.
            TibI2cBus   _thorI2c6;   // Tib Enclosure6 I2cBus.
            TibI2cBus   _thorI2c7;   // Tib Enclosure7 I2cBus.
            TibI2cBus   _thorI2c8;   // Tib Enclosure8 I2cBus.

            TibType _tibType;

        public:
            TibBusSM(const Core::InstrumentInfo &iInfo, CommonSys::LoadBoard::HwInterface&, const TibType tibType);
            ~TibBusSM();
            
            enum { EncBus1 = 0x01, EncBus2 =0x02, EncBus3 =0x03, EncBus4 =0x04,   
                   EncBus5 = 0x05, EncBus6 =0x06, EncBus7 =0x07, EncBus8 =0x08, 
                   MainBus = 0x20, EncBCastBus=0x40 };

            Core::RegisterBus &getTibBus(int);
            Core::I2C_Bus     &getTibI2c(int);
            CommonSys::LoadBoard::HwInterface &getTestheadIf() { return _testheadIf; }
            Core::Eeprom &getUserData() { return _userData; }

            Core::IdEeprom   &idEeprom()   { return _idTranslator; }
            Core::IdEeprom *findIdEeprom() { return &_idTranslator; }
            Core::EventLink  &getEventLink() { return _eLink; }

            Core::Eeprom *findEeprom(const std::string&, std::string *fillList=0);
            bool validId(Core::HWContext&);
            bool isAlive(Core::HWContext&, std::ostream *str=0) const;
            bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
            void busInit();
            void initBus(Cosmos::BitMask const &rMsk);
            void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
            void selfInit(Core::HWContext&);
            
            // Tib does not have SW loadable Fpgas / Cplds.  Set for no checking.
            Core::Fpga::MatchType getFpgaMatchType(const Core::Fpga *f=0) const { return Core::Fpga::MatchDflt; }

            // Null interfaces.
            Core::RegisterBus       &getAssignedRegBus(int);
            Core::InstrumentHistory &instrHistory();
            Core::Eeprom            &calDataStore();

            TibBusSM(const TibBusSM&) = delete; // No copies
            TibBusSM &operator=(const TibBusSM&) = delete; // No assignment
        };
    }
}


