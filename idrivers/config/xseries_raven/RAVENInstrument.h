#pragma once
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Implementation of X-Series RAVENInstrument
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "RAVEN_ModuleSupport.h"

namespace LTXC
{
	namespace Xseries 
	{
        class RAVENInstrument : public Core::Instrument {
        public:
            RAVENInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
            ~RAVENInstrument();

            static void identifyUnisonIDrivers();
            const std::string &getInstallDir() const;
            const std::string &getFactoryName() const;
            int getResourceSpaceSize() const;
            void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

            bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

            void initialize(Core::HWContext&);
            void fullReset (Core::HWContext&);
            void fastReset (Core::HWContext&);

            RAVENInstrument(const RAVENInstrument&) = delete; // Disallow copies of any kind.
            RAVENInstrument &operator=(const RAVENInstrument&) = delete;

        protected:
            // Instrument one-time configuration per-type:
            void instantiateDrivers();
            void hwProbe(Core::HWContext&);
            void createSpecialGroups();
            void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
            void selfInit(Core::HWContext&);

        private:
            BusSM               _myBus;
            RAVEN_ModuleSupport _board;
			class MSBHelper : public RF_ModuleSupportBoard::ConfigHelper {
			public:
				MSBHelper(RF_ModuleSupportBoard&);
				~MSBHelper();
				void checkPower(Core::HWContext&);
				unsigned int readFpgaRev(Core::HWContext&);
				void addTestRegisters(Core::TestSupport::RegisterSet&);
			};
			MSBHelper _msbHelper;
		};
	}
}
