#pragma once
/*************************************************************************\
 * * (c) Copyright 2016-2017 Ltx-Credence Inc, unpublished work.             *
 * *   This computer program includes Confidential, Proprietary Information  *
 * *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 * *   reproduction is prohibited unless authorized in writing by an officer *
 * *   of Ltx-Credence.  All Rights Reserved.                                *
 * \*************************************************************************/
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "CPI3.h"
#include "SSBAModule.h"
#include "config/infrastructures/PhxInfrastruc/independent/ICpiFrontEnd.h"

namespace LTXC
{
    namespace Xseries {
	// This is a StepBus3 instrument that contains :
	// an ICpiFrontEnd(SB3FrontEnd) Module,
	// 	consisting of the Plx6804 and Eeprom
	// a CPI3 Module,
	// 	which represents the SB3 FPGA back-plane interface
	// a SSBAModule,  a module within the SB3 FPGA
	// a SB3CModule,  a module within the SB3 FPGA // Handled by its own instrument.
	// 	which is the cable interface
        class SSB3Instrument : public Core::Instrument {
        public:
            SSB3Instrument(const Core::InstrumentId& id, Core::RegisterBus& slotOneBigBus, Core::RegisterBus*&);
            ~SSB3Instrument();
            static void identifyUnisonIDrivers();
            const std::string &getInstallDir() const;
            const std::string &getFactoryName() const;
            int getResourceSpaceSize() const;
            void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);
            bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

            // Instrument runtime init/reset.
            void initialize(Core::HWContext&);
            void fullReset (Core::HWContext&);
            void fastReset (Core::HWContext&);

        protected:
            // Instrument one-time configuration per-type:
            void instantiateDrivers();
            // Instrument one-time configuration per-slot:
            //  hwProbe,     find modules and create resources
            //  configFinal, post FPGA loading cleanup
            void hwProbe(Core::HWContext&);
			void createSpecialGroups();
            void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

        private:
            Phoenix::ICpiFrontEnd _pciFrontEnd;
            CPI3        _myBus;
			SsbaModule  _sbaModule;
            //SB3CModule  _sbcModule; // SSBC is handled by its own instrument.

            SSB3Instrument(const SSB3Instrument&);
            SSB3Instrument &operator=(const SSB3Instrument&);
        };
    }
}
