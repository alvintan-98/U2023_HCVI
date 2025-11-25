#pragma once
/****************************************************************************\
* (c) Copyright 2014-2014, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 *  PD1 Board HW management Module.
 *   This objects primary responsibility is to provide a health status and
 *   assist the FPGA load process by defining the FPGA and associated JTagDevice.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "testerbus/hwaccess/HwStatus.h"

namespace LTXC {
    namespace Phoenix {
        class PD1Board : public Core::InstrumentModule {
            Core::JTagFpga     _pDig;
            Core::RegisterBus &_myBus;
            std::string        _errString;

            // registered mirrored status used in checkStatus interface.
            Core::HwStatus::ItemPtr iClockStatus;
            Core::HwStatus::ItemPtr iMeasBusy;
            Core::HwStatus::ItemPtr iDacBusy;
            Core::HwStatus::ItemPtr iSwitchBusy;
            Core::HwStatus::ItemPtr iAdcCfgBusy;
            Core::HwStatus::ItemPtr iAdcTrainBusy;

        public:
            PD1Board(const Core::InstrumentInfo&, Core::RegisterBus&, Core::JTagPort&, const char *);
            ~PD1Board();
            bool isAlive(Core::HWContext &, std::ostream *str = 0) const;
            bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

            // Databus integrity check support (BusSmash items).
            void addTestRegisters(Core::TestSupport::RegisterSet &) const;
            void addTestHydrants(Core::TestSupport::HydrantSet &) const;
            void displayExtra(Core::HWContext&, std::ostream&, Core::ConfigDisplay::Flags, const std::string&) const;
        private:
            // One time call after FPGA loading to finalize the config.
            void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
            // Initialize / reset our hw.
            void selfInit(Core::HWContext &);
            void selfReset(Core::HWContext &);
            // training ADC
            void trainingADC(Core::HWContext &);
            void restartADC(Core::HWContext &);
            // Disallow copies of any kind.
            PD1Board(const PD1Board&) = delete;
            PD1Board &operator=(const PD1Board&) = delete;
        };
    }
}
