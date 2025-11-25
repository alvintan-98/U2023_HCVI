#ifndef _DIAMOND_DD1096_INSTRUMENT_H_
#define _DIAMOND_DD1096_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Implementation of Diamond DD1096Instrument
 *
 */
#include "instrument_generic/generic/Instrument.h"
#include "DD1096BIModule.h"
#include "core/testerbus/hwaccess/RegisterBus.h"
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "cosmos/cosmlib/array/ArrayDefinitions.h"
#include "cosmos/cosmlib/thread_support/Mutex.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"
#include "DD1096Board.h"
#include "DD1096JTag.h"
#include "DPinBlockRegBus.h"

namespace LTXC
{
	namespace Diamond {

		class DmdDigInstrument : public Core::Instrument {
		public:
			DmdDigInstrument(const Core::InstrumentId&, Core::PciDevice&);
			~DmdDigInstrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;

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

			void displayExtra(Core::HWContext&, std::ostream&, Core::ConfigDisplay::Flags, const std::string&) const;

		private:
			DPinBlockRegBus::RegStarter _regAccess;
			Core::JTagEepFpga _BIFpga;
			DD1096BIModule _myBus;
			DD1096_JTag _myJTag;
			DD1096Board _board;

			// Disallow copies of any kind.
			DmdDigInstrument(const DmdDigInstrument&);
			DmdDigInstrument &operator=(const DmdDigInstrument&);
		};

		//--------------------------------------------------------------------------
		// Separate class type to assure proper TesterBus Instrument Type handling.
		class DD1096m64Instrument : public DmdDigInstrument {
		public:
			DD1096m64Instrument(const Core::InstrumentId&, Core::PciDevice&);
			~DD1096m64Instrument();
			const std::string &getFactoryName() const;
		private: // Disallow copies of any kind.
			DD1096m64Instrument(const DD1096m64Instrument&);
			DD1096m64Instrument &operator=(const DD1096m64Instrument&);
		};

		class DD1096m32Instrument : public DmdDigInstrument {
		public:
			DD1096m32Instrument(const Core::InstrumentId&, Core::PciDevice&);
			~DD1096m32Instrument();
			const std::string &getFactoryName() const;
		private: // Disallow copies of any kind.
			DD1096m32Instrument(const DD1096m32Instrument&);
			DD1096m32Instrument &operator=(const DD1096m32Instrument&);
		};

	}
}
#endif // _DIAMOND_DD1096_INSTRUMENT_H_

