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
 *  Implementation of X-Series HMM_Instrument
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "instrument_generic/generic/Instrument.h"

namespace LTXC
{
	namespace Xseries {

		class HMM_Instrument : public Core::Instrument {
		public:
			HMM_Instrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~HMM_Instrument();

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

			HMM_Instrument(const HMM_Instrument&) = delete; // Disallow copies of any kind.
			HMM_Instrument &operator=(const HMM_Instrument&) = delete;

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
			BusSM _myBus;  // This maintains id at eep[0-255] to maintain consistency with any release.
			class HMM_Msb : public RF_ModuleSupportBoardV2 {
				Core::InstrumentId _msbId; // HMM maintains 2 id's, FRU and MSB. This is the MSB piece
				Core::IdEeprom    &_idEep; // This is idEeprom from the BusSM, pointing to the MSB idSpace(0-255).
			public:
				HMM_Msb(const Core::InstrumentInfo&, Core::RegisterBus&, Core::IdEeprom&);
				~HMM_Msb();
				const Core::InstrumentId &getId() const { return _msbId; }
				Core::IdEeprom *findIdEeprom() { return &_idEep; }
				HMM_Msb(const HMM_Msb&) = delete; // Nocopies.
				HMM_Msb &operator=(const HMM_Msb&) = delete; // Nocopies.
			};

			HMM_Msb _board;
			class FRU_IdEeprom : public XseriesIdTranslator {
			public:
				FRU_IdEeprom(Core::Eeprom *eeprom, Core::InstrumentId const &simParentId);
				~FRU_IdEeprom();
				bool updateInstrId(Core::HWContext&);
				FRU_IdEeprom(const FRU_IdEeprom&) = delete;
				FRU_IdEeprom &operator=(const FRU_IdEeprom&) = delete;
			};

			FRU_IdEeprom _fruIdEeprom; // This as fru id at eeprom[256-511]
			class MSBConfigHelper : public RF_ModuleSupportBoard::ConfigHelper {
			public:
				MSBConfigHelper(RF_ModuleSupportBoard&);
				~MSBConfigHelper();
				void checkPower(Core::HWContext&);
				unsigned int readFpgaRev(Core::HWContext&);
				void addTestRegisters(Core::TestSupport::RegisterSet&);
				unsigned int readAdc(Core::HWContext&, int moduleId, int monitorId);
				double readMonitor(Core::HWContext &hwc, int moduleId, int monitorId);
				void selfReset(Core::HWContext&);
			};
			MSBConfigHelper _msbHelper;
		};
	}
}
