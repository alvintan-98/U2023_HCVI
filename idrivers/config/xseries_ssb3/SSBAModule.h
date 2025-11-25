#pragma once
/*************************************************************************\
* (c) Copyright 2017-2017 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 * This represents the SSBA module on the SB3 XSeries interface board.
 *   The SB3 FPGA implements a register consist SSBA to the legacy system version.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"

namespace LTXC {
    namespace Xseries {

		class SsbaModule : public Core::InstrumentModule {
			Core::RegisterBus &_myBus;
		public:
			SsbaModule(const Core::InstrumentInfo&, Core::RegisterBus&);
			~SsbaModule();

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;
		private:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);

			// Disallow copies of any kind.
			SsbaModule(const SsbaModule&);
			SsbaModule &operator=(const SsbaModule&);
		};
    }
}
