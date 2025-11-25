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

#include "RFDI_LoadBoard.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
#include "instrument_generic/fpga/CpldFpga.h"
#include "instrument_generic/i2c/I2cEepromT0.h"

namespace LTXC {
    namespace RFDirectDock {

        class PogoBoard : public Core::InstrumentModule 
        {
        public:
            class ConfigHelper {
            public:
                ConfigHelper() {}
                virtual ~ConfigHelper() {}
                
                virtual bool isDutBusLockedOut() = 0;
                virtual bool dutBusPowerEnable(Core::HWContext&) = 0;
                
                virtual const Core::InstrumentInfo         &getInstrInfo() = 0;
                virtual CommonSys::LoadBoard::HwInterface &getTestheadIf() = 0;
                
                virtual Core::I2C_Bus         &pogoBrdI2c() = 0;
                virtual Core::I2C_Bus          &lbrdIdI2c() = 0;
                virtual Core::I2C_Bus        &lbrdUserI2c() = 0;
                virtual Core::I2C_Bus &lbrdInterceptorI2c(int) = 0;
                
                virtual Core::RegisterBus     &lbrdDutBus() = 0;
                virtual Core::RegisterBus     &pogoBrdBus() = 0;
                
                ConfigHelper(const ConfigHelper&) = delete; // No copies
                ConfigHelper &operator=(const ConfigHelper&) = delete; // No assignment
            };

        private:
            //--------------------------------------------------------------------------
            // LbrdIf represents the loadboard pogo interface that the pogo board provides for the user
            class LbrdIf : public RFDirectDock::LoadBoard::HwInterface {
                Core::Instrument *_handler;
                ConfigHelper &_cfgHelper;

             public:
                LbrdIf(ConfigHelper&);
                ~LbrdIf();
                
                void setHandler(CommonSys::LoadBoardHandler &h) { _handler = &h; }

                const Core::InstrumentInfo &getProvider() const { return _cfgHelper.getInstrInfo(); }
                const Core::InstrumentInfo &getParent() const   { return _cfgHelper.getTestheadIf().getParent(); }
                Core::Instrument          &getHandler()         { return *_handler; }

                bool isLbrdPresent(Core::HWContext &hwc);
                bool isHvAuthorized(Core::HWContext &hwc);
                bool lbrdPowerEnable(Core::HWContext &hwc, int msk);

                // Pass thru to the BackplaneLbrdInterface.
                bool isLbrdPowerOk(Core::HWContext &hwc)      { return _cfgHelper.getTestheadIf().isLbrdPowerOk(hwc); }
                bool isLbrdPowerEnable(Core::HWContext &hwc)  { return _cfgHelper.getTestheadIf().isLbrdPowerEnable(hwc); }
                bool isDutSiteEnableOn(Core::HWContext &hwc)  { return _cfgHelper.getTestheadIf().isDutSiteEnableOn(hwc); }
                bool isCalBusBusy(Core::HWContext &hwc)       { return _cfgHelper.getTestheadIf().isCalBusBusy(hwc); }
                int  lbrdPowerAvailable() const               { return _cfgHelper.getTestheadIf().lbrdPowerAvailable(); }
                bool lbrdPowerCheck (Core::HWContext &hwc, int msk) { return _cfgHelper.getTestheadIf().lbrdPowerCheck(hwc, msk); }
                
                // Cbit control to the 128 on the Pogo-CBitCpld
                void cBitControl(Core::HWContext&, const Cosmos::BitMask&, const Cosmos::BitMask&);
                void cBitStatus (Core::HWContext&, const Cosmos::BitMask&, Cosmos::BitMask&);

                Core::I2C_Bus &idI2c()      { return _cfgHelper.lbrdIdI2c(); }
                Core::I2C_Bus &i2cBus()     { return _cfgHelper.lbrdUserI2c();   }
                Core::SPI_Bus &spiBus()     { return _cfgHelper.getTestheadIf().spiBus(); }
                Core::RegisterBus &regBus() { return _cfgHelper.lbrdDutBus(); }

                Core::I2C_Bus     &getI2c   (int id) { return _cfgHelper.lbrdInterceptorI2c(id); }
                Core::SPI_Bus     &getSpiBus(int id) { return _cfgHelper.getTestheadIf().spiBus(); }
                Core::RegisterBus &getRegBus(int id) { return _cfgHelper.lbrdDutBus(); }

                LbrdIf(const LbrdIf &)=delete; // No copies
                LbrdIf &operator=(const LbrdIf &)=delete; // No assignment
            }; // end class LbrdIf

        public:
            PogoBoard(Core::InstrumentInfo&, ConfigHelper&);
            ~PogoBoard();

            const Core::InstrumentId &getId() const { return _modId; }
            Core::IdEeprom *findIdEeprom()          { return &_idEp; }
            bool validId(Core::HWContext&)          { return true; }
            
            RFDirectDock::LoadBoard::HwInterface &getHwInterface() { return _lbrdHwIf; }
            void setHandler(CommonSys::LoadBoardHandler &h) { return _lbrdHwIf.setHandler(h); }

            bool isAlive(Core::HWContext&, std::ostream *str=0) const;
            Core::Eeprom *findEeprom(const std::string&, std::string*);

            void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
            void hwProbe(Core::HWContext&);
            void selfInit(Core::HWContext&);

            PogoBoard(const PogoBoard&)=delete; // No copies
            PogoBoard &operator=(const PogoBoard&)=delete; // No assignment

        private:
            Core::I2C_EepromT0 _eep;
            Core::IdEeprom     _idEp;
            Core::InstrumentId _modId;

            Core::CpldFpga     _cbitCpld; // Cpld on Pogo Board that drives cBits.
            Core::RegisterBus &_cbitBus;

            LbrdIf _lbrdHwIf;

        }; // end class PogoBoard
    } // end namespace RFDirectDock
} // end namespace LTXC 
