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
//  This represents the Thor Motherboard.
//

#include "config/infrastructures/XseriesInfrastruc/databus/XseriesIdTranslator.h"
#include "config/infrastructures/XseriesInfrastruc/pamola_dock/RFDI_PogoBoard.h"
#include "instrument_generic/fpga/CpldFpga.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "HPRF_DI_DutBus.h"
#include "HPRF_DI_I2cBus.h"

namespace LTXC {
    namespace HPRF_DI {

        class HPRF_DI_BusSM: public Core::InstrumentBusSM
        {
            class ShadowI2cBus : public Core::I2C_Bus {
                Core::I2C_Bus *_i2c;
            public:
                ShadowI2cBus(const std::string&);
                virtual ~ShadowI2cBus();

                void establishBus(Core::I2C_Bus &); // Must occur prior to first valid usage.

                Cosmos::Mutex &getMutex() { return _i2c->getMutex(); }
                void init (Core::HWContext &hwc, Speed s);
                void disable(Core::HWContext &hwc);
                bool hasError(Core::HWContext &hwc, std::string *s);
                bool hasCollision(Core::HWContext &hwc);
                bool write(Core::HWContext &hwc, const unsigned char dat[], int sz, bool isb, bool isa);
                bool read (Core::HWContext &hwc, unsigned char dat[], int sz, bool isb, bool isa);
                bool blockWrite(Core::HWContext &hwc, const unsigned char wcmd[], int wSize, const unsigned char data[], int dSize);
                bool blockRead(Core::HWContext &hwc, const unsigned char wcmd[], int wSize, const unsigned char rcmd[], int rSize, unsigned char data[], int dSize);

                ShadowI2cBus(const ShadowI2cBus&) = delete;            // No copies
                ShadowI2cBus &operator=(const ShadowI2cBus&) = delete; // No assignment
            };

            class ConfigHelper : public RFDirectDock::PogoBoard::ConfigHelper {
                HPRF_DI_BusSM &_parent;
            public:
                ConfigHelper(HPRF_DI_BusSM &);
                virtual ~ConfigHelper();
                
                virtual bool isDutBusLockedOut();
                virtual bool dutBusPowerEnable(Core::HWContext&);
                
                virtual const Core::InstrumentInfo         &getInstrInfo();
                virtual CommonSys::LoadBoard::HwInterface &getTestheadIf();
                
                virtual Core::I2C_Bus         &pogoBrdI2c();
                virtual Core::I2C_Bus          &lbrdIdI2c();
                virtual Core::I2C_Bus        &lbrdUserI2c();
                virtual Core::I2C_Bus &lbrdInterceptorI2c(int);
                
                virtual Core::RegisterBus     &lbrdDutBus();
                virtual Core::RegisterBus     &pogoBrdBus();
                
                ConfigHelper(const ConfigHelper&) = delete; // No copies
                ConfigHelper &operator=(const ConfigHelper&) = delete; // No assignment
            };

            //----------------------------------------------------------------------
            CommonSys::LoadBoard::HwInterface *_testheadIf; // The HW interface we are connected to.
            Core::RegisterBus *_oviS2Bus; // Ovi Bus from slot2 used to control DutBus routing.
            Core::EventLink _eLink;    // Empty event link, Trigger support comes from the AWG/DIG.
            ConfigHelper *_cfgHelper; // Helper for the RFDirectDock interface.

            // Construction based buss's to allow instantation prior to bus availablity
            ShadowI2cBus                 _shadowIdI2c;

            Core::I2C_EepromT0           _brdIdEep;     // Our instrument eeprom with our Id.
            Xseries::XseriesIdTranslator _idTranslator; // Our Id is in Xseries format.
            Core::CpldFpga  _mainCpld; // This has the register interface to control the Thor Bus / I2c routine.

            // Base DutBuss's. These cannot be given to others they will not SIM_TRACE.
            //   The registered interface needs to be given to others.
            //   HPRF_DI_BusSM is responsible to make this happen.
            HPRF_DI::DutBus   _lbrdBus;     // internal DutBus given to userLoadboard.
            HPRF_DI::DutBus   _cbitBus;     // internal cBit DutBus, controls 128 cBits.
            HPRF_DI::DutBus   _mainBus;     // internal DutBus to the MainCpld
            HPRF_DI::DutBus   _encBus1;     // internal Thor Enclosure1 DutBus.
            HPRF_DI::DutBus   _encBus2;     // internal Thor Enclosure2 DutBus.
            HPRF_DI::DutBus   _encBus3;     // internal Thor Enclosure3 DutBus.
            HPRF_DI::DutBus   _encBus4;     // internal Thor Enclosure4 DutBus.
            HPRF_DI::DutBus   _encBus5;     // internal Thor Enclosure5 DutBus.
            HPRF_DI::DutBus   _encBus6;     // internal Thor Enclosure6 DutBus.
            HPRF_DI::DutBus   _encBus7;     // internal Thor Enclosure7 DutBus.
            HPRF_DI::DutBus   _encBus8;     // internal Thor Enclosure8 DutBus.
            HPRF_DI::BCastBus _encBCastBus; // internal Broadcast Bus: Register 0x10 is Enclosure select.

            Core::RegisterBus &_regLbrdBus;     // Registered version of _lbrdBus
            Core::RegisterBus &_regCbitBus;     // Registered version of _cbitBus
            Core::RegisterBus &_regMainBus;     // Registered version of _mainBus
            Core::RegisterBus &_regEncBus1;     // Registered version of _encBus1
            Core::RegisterBus &_regEncBus2;     // Registered version of _encBus2
            Core::RegisterBus &_regEncBus3;     // Registered version of _encBus3
            Core::RegisterBus &_regEncBus4;     // Registered version of _encBus4
            Core::RegisterBus &_regEncBus5;     // Registered version of _encBus5
            Core::RegisterBus &_regEncBus6;     // Registered version of _encBus6
            Core::RegisterBus &_regEncBus7;     // Registered version of _encBus7
            Core::RegisterBus &_regEncBus8;     // Registered version of _encBus8
            Core::RegisterBus &_regEncBCastBus; // Registered version of _encBCastBus

            // I2c buss's
            HPRF_DI::I2cBus   _lbrdIdI2c;  // Id  I2c given to userLoadboard
            HPRF_DI::I2cBus   _lbrdI2c;    // UserI2c given to userLoadboard
            HPRF_DI::I2cBus   _pogoBrdId;  // I2c Bus for reading the ID of the pogo board
            HPRF_DI::I2cBus   _pogoI2cBus1;  // Pogo Board 1 I2cBus.
            HPRF_DI::I2cBus   _pogoI2cBus2;  // Pogo Board 2 I2cBus.
            HPRF_DI::I2cBus   _pogoI2cBus3;  // Pogo Board 3 I2cBus.
            HPRF_DI::I2cBus   _pogoI2cBus4;  // Pogo Board 4 I2cBus.
            HPRF_DI::I2cBus   _pogoI2cBus5;  // Pogo Board 5 I2cBus.
            HPRF_DI::I2cBus   _pogoI2cBus6;  // Pogo Board 6 I2cBus.
            HPRF_DI::I2cBus   _pogoI2cBus7;  // Pogo Board 7 I2cBus.
            HPRF_DI::I2cBus   _pogoI2cBus8;  // Pogo Board 8 I2cBus.
            HPRF_DI::I2cBus   _encI2cBus1;   // Thor Enclosure1 I2cBus.
            HPRF_DI::I2cBus   _encI2cBus2;   // Thor Enclosure2 I2cBus.
            HPRF_DI::I2cBus   _encI2cBus3;   // Thor Enclosure3 I2cBus.
            HPRF_DI::I2cBus   _encI2cBus4;   // Thor Enclosure4 I2cBus.
            HPRF_DI::I2cBus   _encI2cBus5;   // Thor Enclosure5 I2cBus.
            HPRF_DI::I2cBus   _encI2cBus6;   // Thor Enclosure6 I2cBus.
            HPRF_DI::I2cBus   _encI2cBus7;   // Thor Enclosure7 I2cBus.
            HPRF_DI::I2cBus   _encI2cBus8;   // Thor Enclosure8 I2cBus.

        public:
            HPRF_DI_BusSM(const Core::InstrumentInfo &iInfo);
            ~HPRF_DI_BusSM();

            bool needsTestheadIf() const { return !_testheadIf; }
            void setTestheadIf(CommonSys::LoadBoard::HwInterface&);

            enum { EncBus1 = 0x01, EncBus2 =0x02, EncBus3 =0x03, EncBus4 =0x04,
                   EncBus5 = 0x05, EncBus6 =0x06, EncBus7 =0x07, EncBus8 =0x08,
                   PogoI2c1= 0x11, PogoI2c2=0x12, PogoI2c3=0x13, PogoI2c4=0x14,
                   PogoI2c5= 0x15, PogoI2c6=0x16, PogoI2c7=0x17, PogoI2c8=0x18,
                   PogoBus = 0x10, MainBus =0x20, UserBus =0x30, UserId  =0x50, EncBCastBus=0x40 };
            Core::RegisterBus &getHPRF_DI_Bus(int);
            Core::I2C_Bus     &getHPRF_DI_I2c(int);
            CommonSys::LoadBoard::HwInterface &getTestheadIf() const;
            RFDirectDock::PogoBoard::ConfigHelper &getConfigHelper() const;
            void doLbrdPowerInit(Core::HWContext&);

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

            // Thor does not have SW loadable Fpgas / Cplds.  Set for no checking.
            Core::Fpga::MatchType getFpgaMatchType(const Core::Fpga *f=0) const { return Core::Fpga::MatchDflt; }

            // Null interfaces.
            Core::RegisterBus       &getAssignedRegBus(int);
            Core::InstrumentHistory &instrHistory();
            Core::Eeprom            &calDataStore();

            HPRF_DI_BusSM(const HPRF_DI_BusSM&) = delete; // No copies
            HPRF_DI_BusSM &operator=(const HPRF_DI_BusSM&) = delete; // No assignment
        };
    } // namespace HPRF_DI
} // namespace LTXC
