#ifndef _PHOENIX_SAMPLE_INSTR_BOARDHW_H_
#define _PHOENIX_SAMPLE_INSTR_BOARDHW_H_
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  SampleBoard HW management Module.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "testerbus/hwaccess/HwStatus.h"

namespace LTXC {
	namespace Phoenix {
		namespace SampleInstr {

			class BoardHW : public Core::InstrumentModule {
				Core::JTagFpga     _myFpga;
				Core::RegisterBus &_myBus;

				// registered mirrored status used in checkStatus interface.
				Core::HwStatus::ItemPtr _iStatusErr;

			public:
				BoardHW(const Core::InstrumentInfo&, Core::RegisterBus&, Core::JTagPort&);
				~BoardHW();


				bool isAlive(Core::HWContext &, std::ostream *str=0) const;

				bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

				// Databus integrity check support (BusSmash items).
				void addTestRegisters(Core::TestSupport::RegisterSet &) const;
				void addTestHydrants(Core::TestSupport::HydrantSet &) const;

			private:
				// One time call after FPGA loading to finalize the config.
				void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
				// Initialize / reset our hw.
				void selfInit(Core::HWContext&);
				void selfReset(Core::HWContext&);

				// For system validation checks.
				void proValidateState(Core::HWContext &, Core::InstrumentConfig::SystemState);
				void proStoreStateValues(Core::HWContext &, Core::InstrumentConfig::SystemState);

				// Disallow copies of any kind.
				BoardHW(const BoardHW&);
				BoardHW &operator=(const BoardHW&);
			};
		}
	}
}
#endif //_PHOENIX_SAMPLE_INSTR_BOARDHW_H_
