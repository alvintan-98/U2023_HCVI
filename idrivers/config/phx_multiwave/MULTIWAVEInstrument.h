#pragma once
/*************************************************************************\
* (c) Copyright 2010-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix implementation of Diamond MULTIWAVE FRU
 *
 */
#include "config/dmd_multiwave/MULTIWAVEBIModule.h"
#include "config/dmd_multiwave/MULTIWAVEBoard.h"
#include "config/infrastructures/PhxAdaptDInfra/AdapterCPId.h"
#include "config/infrastructures/PhxAdaptDInfra/DmdRegisterDirector.h"
#include "config/infrastructures/PhxAdaptDInfra/BIFpga.h"
#include "instrument_generic/generic/Instrument.h"

namespace LTXC {
	namespace Phoenix {

		class MULTIWAVEInstrument : public Core::Instrument {
		public:
			MULTIWAVEInstrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~MULTIWAVEInstrument();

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
			void selfInit (Core::HWContext&);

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

		private:
			DmdRegisterDirector *_baseBus;
			Core::RegisterBus &_mwDmdBus;
			AdapterCPId             _myBus;
			Phoenix::BIFpga         _BIFpga;
			Diamond::MULTIWAVEBIModule _BI;
			Core::InstrumentId      _brdId;
			Diamond::MULTIWAVEBoard _board;

			// Disallow copies of any kind.
			MULTIWAVEInstrument(MULTIWAVEInstrument const&) = delete;
			MULTIWAVEInstrument &operator=(MULTIWAVEInstrument const&) = delete;
		};
	}
}

