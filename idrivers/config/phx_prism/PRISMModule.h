#pragma once
/****************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/

/*! @file
 *
 *  PRISMModule HW management Module.
 *   This objects primary responsibility is to provide a health status and
 *   assist the FPGA load process by defining the FPGA and associated JTagDevice.
 *   It implements:
 *     <constructor> -> instantiate / register FPGA / JTag device(s)
 *                      matching HW topology.
 *                      register status poll items for alarm / busy check support.
 *
 *     isAlive()             -> Fpga is data access is working
 *     checkAndClearStatus() -> Display any latched (and clear) data path
 *                              / alarm conditions (temp/power) warnings.
 *     configFinalize() -> runs after FPGA load and saves FPGA HW Rev info.
 *
 *     selfInit() / selfReset() ->
 *       Reset == Clear any possible lockup conditions
 *                WITHOUT persistent DataLoss.
 *                IE. DO not clear pattern memories.
 *       Init == RESET + Persistent memory initialization.
 *               Reload CalData from file / eeprom as needed.
 *
 *   There are many other methods provided by the base class:
 *     InstrumentConfig -> InstrumentModule which can be overriden
 *                         when further specializations are needed.
 *
*/

#include "core/instrument_generic/fpga/JTagFpga.h"
#include "core/instrument_generic/generic/InstrumentModule.h"
#include "core/testerbus/hwaccess/HwStatus.h"

namespace LTXC {
    namespace PHX_PRISM {
        class PRISMModuleSection: public Core::InstrumentModule {
            Core::JTagFpga     _myFpga;
            Core::RegisterBus &_myBus;

            // registered mirrored status used in checkStatus interface.
             Core::HwStatus::ItemPtr iSrcBusy;
             Core::HwStatus::ItemPtr iSrcSeqBusy;
             Core::HwStatus::ItemPtr iSrcSeqErr;
             Core::HwStatus::ItemPtr iConnectBusy;
             Core::HwStatus::ItemPtr iSrcAsfUnfOvf;
             Core::HwStatus::ItemPtr iCalUnfOvf;
             Core::HwStatus::ItemPtr iDigVcmBusy;
             Core::HwStatus::ItemPtr iSrcVcmBusy;
             Core::HwStatus::ItemPtr iDigOverflow;
             Core::HwStatus::ItemPtr iDigBusy;
             Core::HwStatus::ItemPtr iDigDdsBusy;
             Core::HwStatus::ItemPtr iClockBusy;
             Core::HwStatus::ItemPtr iDdrBusy;

        public:
            PRISMModuleSection(const Core::InstrumentInfo &, Core::RegisterBus &);
            ~PRISMModuleSection();

            void finalizeConstruction(Core::JTagDevice *jtagDevicePtr);
            bool validId(Core::HWContext &) { return true; }
            bool isAlive(Core::HWContext &, std::ostream *str = 0) const;

            bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

            // Databus integrity check support (BusSmash items).
            void addTestRegisters(Core::TestSupport::RegisterSet &) const;
            void addTestHydrants(Core::TestSupport::HydrantSet &) const;

        private:
            // One time call after FPGA loading to finalize the config.
            void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
            // Initialize / reset our hw.
            void selfInit(Core::HWContext &);
            void selfReset(Core::HWContext &);

            // Disallow copies of any kind.
            PRISMModuleSection(PRISMModuleSection const &) = delete;
            PRISMModuleSection &operator=(PRISMModuleSection const &) = delete;
        };
    }
}
