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
 *  Implementation of X-Series RF32_BRICKInstrument
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "RF32_ModuleSupport.h"

namespace LTXC
{
	namespace Xseries {

		class RF32_BRICKInstrument : public Core::Instrument {
		public:
			RF32_BRICKInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~RF32_BRICKInstrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;
			int getResourceSpaceSize() const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			// Instrument runtime init/reset.
			void powerOnReset(Core::HWContext&);
			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);
			void fastReset (Core::HWContext&);

			RF32_BRICKInstrument(const RF32_BRICKInstrument&) = delete; // Disallow copies of any kind.
			RF32_BRICKInstrument &operator=(const RF32_BRICKInstrument&) = delete;

		protected:
			// Instrument one-time configuration per-type:
			void instantiateDrivers();

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			void hwProbe(Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
            void selfInit(Core::HWContext&);

		private:
			BusSM      _myBus;
			RF32_ModuleSupport _board;
			class MSBConfigHelper : public RF_ModuleSupportBoard::ConfigHelper {
			public:
				MSBConfigHelper(RF_ModuleSupportBoard&);
				~MSBConfigHelper();
                void checkPower(Core::HWContext&);
				unsigned int readFpgaRev(Core::HWContext&);
				void addTestRegisters(Core::TestSupport::RegisterSet&);
			};
			MSBConfigHelper       _msbHelper;
		};
	}
}

