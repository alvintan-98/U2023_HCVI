#ifndef _DIAMOND_HDVI_INSTRUMENT_H_
#define _DIAMOND_HDVI_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Implementation of Diamond HDVIInstrument
 *
*/
#include "config/infrastructures/DmdInfrastruc/databus/DmdRegisterBus.h"
#include "instrument_generic/generic/Instrument.h"
#include "HDVIBIModule.h"
#include "core/testerbus/hwaccess/RegisterBus.h"
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "cosmos/cosmlib/array/ArrayDefinitions.h"
#include "cosmos/cosmlib/thread_support/Mutex.h"
#include "cosmos/cosmlib/string_util/PooledString.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"
#include "HDVIBoard.h"

namespace LTXC
{
	namespace Diamond {

		class HDVIInstrument : public Core::Instrument {
		public:
			HDVIInstrument(const Core::InstrumentId&, Core::PciDevice&);
			~HDVIInstrument();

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
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			void hwProbe(Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

		private:
			DmdRegisterBus::RegStarter _regAccess;
			Core::JTagFpga _BIFpga;
			Core::JTagFpga _ICFpga;
			HDVIBIModule _myBus;
			HDVIBoard _board;

			// Disallow copies of any kind.
			HDVIInstrument(const HDVIInstrument&);
			HDVIInstrument &operator=(const HDVIInstrument&);
		};
	}
}
#endif // _DIAMOND_HDVI_INSTRUMENT_H_
