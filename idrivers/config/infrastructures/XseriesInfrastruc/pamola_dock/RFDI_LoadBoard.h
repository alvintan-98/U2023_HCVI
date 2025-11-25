#pragma once
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
/*! @file
 *
 *  Base class for RFDockInterface LoadBoards
 *  LoadBoards (or classes derived from LoadBoard)
 *  may come and go during the life of a program.
 * 
*/
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LBEepSec.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/i2c/I2cEepromT1.h"
#include "RFDI_Interceptor.h"

namespace LTXC {
    namespace RFDirectDock {

        class LoadBoard : public CommonSys::LoadBoard {
        public:
            class HwInterface : public CommonSys::LoadBoard::HwInterface {
            public:
                HwInterface() {}
                virtual ~HwInterface() {}
                
                enum {
                    RFI2c1 = 0x10, // Access Interceptor# I2c bus.
                    RFI2c2 = 0x11,
                    RFI2c3 = 0x12,
                    RFI2c4 = 0x13,
                    RFI2c5 = 0x14,
                    RFI2c6 = 0x15,
                    RFI2c7 = 0x16,
                    RFI2c8 = 0x17,
                };

                virtual Core::I2C_Bus     &getI2c   (int id) =0;
                virtual Core::SPI_Bus     &getSpiBus(int id) =0;
                virtual Core::RegisterBus &getRegBus(int id) =0;

                HwInterface(const HwInterface&) = delete; // No copies
                HwInterface &operator=(const HwInterface&) = delete; // No assignment
            };

            LoadBoard(const Core::InstrumentId&, HwInterface&, int stackPos, int eeSize);
            virtual ~LoadBoard();

            const std::string &getFactoryName() const;
            HwInterface &getHwInterface();
            Core::Eeprom &getUserData();

            void hwProbe(Core::HWContext &hwc);
            void initialize(Core::HWContext &hwc);
            void fullReset(Core::HWContext&);
            void print(std::ostream &str) const;

            const Core::InstrumentInfo &getInstrInfo() const;
            const Core::InstrumentId &getId() const;
            Core::Instrument &getInstrument();

            LoadBoard(const LoadBoard&)            = delete; // No copies
            LoadBoard &operator=(const LoadBoard&) = delete; // No assignment

            //---------------------------------------------------------------------
        private:
            // RfBusSM main job is to managed the LBEeprom and flag errors.
            class RFDiBusSM : public Core::InstrumentBusSM {
                HwInterface &_hwIf;
                int _eepAddr; // Position -1, & 0 to 7.  -1=on i2cBus, 0-7= on idI2c.
                int _eeSize;
                Core::I2C_EepromT1       _eep;
                Core::IdEeprom           _idEp;
                CommonSys::LBEepUserSec  _userData;
                CommonSys::LBEepCalSec   _calData;
                Core::InstrumentHistory *_history;

                Core::EventLink _eLink; // Dummy eventLink (required for all BusSM objects.
            public:
                RFDiBusSM(const Core::InstrumentInfo&, HwInterface&, int eeAddr, int eeSize);
                ~RFDiBusSM();

                HwInterface   &getHwInterface() { return _hwIf; }
                Core::IdEeprom   &getIdEeprom() { return _idEp; }
                Core::Eeprom     &getUserData() { return _userData; }
                Core::Eeprom      &getCalData() { return _calData; }
                Core::InstrumentHistory &getHistory() { return *_history; }
                Core::EventLink &getEventLink() { return _eLink; }

                Core::Eeprom *findEeprom(const std::string&, std::string *nameList=0);

                bool isAlive(Core::HWContext&, std::ostream *s=0) const;
                void hwProbe(Core::HWContext&);
                void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
                bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
                void print(std::ostream &str) const;

                Core::RegisterBus &getAssignedRegBus(int);
                void busInit () {}

                RFDiBusSM(const RFDiBusSM&)            = delete; // No copies
                RFDiBusSM &operator=(const RFDiBusSM&) = delete; // No assignment
            };

            //-------------------------------------------------------
            RFDiBusSM     _rfBus;
            RfInterceptor _intercept1; // Interceptor module connects the RF signals to the Loadboard.
            RfInterceptor _intercept2;
            RfInterceptor _intercept3;
            RfInterceptor _intercept4;
            RfInterceptor _intercept5;
            RfInterceptor _intercept6;
            RfInterceptor _intercept7;
            RfInterceptor _intercept8;
        };
    }
}
