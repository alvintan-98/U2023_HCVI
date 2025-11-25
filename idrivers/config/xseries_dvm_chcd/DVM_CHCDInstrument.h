
#pragma	once

/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Implementation of X-Series DVM_CHCDInstrument
 *
 */
#include "infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "DVM_CHCDBoard.h"

namespace LTXC
{
	namespace Xseries {

		class DVM_CHCDInstrument : public Core::Instrument {
		public:
			DVM_CHCDInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~DVM_CHCDInstrument();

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
			BusSM      _myBus;
			DVM_CHCDBoard _board;

			// Disallow copies of any kind.
			DVM_CHCDInstrument(const DVM_CHCDInstrument&);
			DVM_CHCDInstrument &operator=(const DVM_CHCDInstrument&);
		};
	}
}


