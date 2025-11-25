#pragma once
/****************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 *
 */

#include "PRISMCPIqModule.h"
#include "PRISMModule.h"
#include "PRISMCPLD.h"
#include "core/instrument_generic/generic/Instrument.h"

namespace LTXC {
    namespace PHX_PRISM {
        class PRISMInstrument : public Core::Instrument
        {
        public:
            PRISMInstrument(const Core::InstrumentId&, Phoenix::InstrumentPciFabric&);
            ~PRISMInstrument();

            static void identifyUnisonIDrivers();
            const std::string &getInstallDir() const;
            const std::string &getFactoryName() const;

            int getResourceSpaceSize() const;
            void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);
            bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

            // Instrument runtime init/reset.
            void initialize(Core::HWContext&);
            void fullReset (Core::HWContext&);

            // Return true if the instrument is 2-ch iMVP
            bool isTwoChannels() const;

        protected:
            // Instrument one-time configuration per-type:
            void instantiateDrivers();

            // find modules and create resources
            void hwProbe(Core::HWContext&);

            // create special ResourceGroups for the instrument
            void createSpecialGroups();

            // post FPGA loading cleanup
            void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

            // Initialize any top-level instrument SW items.
            // Associated modules should take care of the hardware.
            void selfInit(Core::HWContext &);

        private:
            // DataBus-SystemMonitor HW module
            PRISMCPIqModule _myBus;
            PRISMModuleSection _section1;
            PRISMModuleSection _section2;
            PRISMModuleSection _section3;
            PRISMModuleSection _section4;
            bool isRev00;
            PRISMCPLD  _cpld;

            // Disallow copies of any kind
            PRISMInstrument(const PRISMInstrument&) = delete;
            PRISMInstrument &operator=(const PRISMInstrument&) = delete;
        };
    }
}
