#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *  XSeries SSBA Board as a TesterBus::InstrumentModule
 *   This represent the physical structure of the XSeries board
 *    which is then use in the XSeries and Phoenix system, 
 *    via the associate "Instrument" object.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagFpga.h"

namespace LTXC {
namespace Xseries {

		class SSBABoard : public Core::InstrumentModule {
			// The FPGAs that can be programed for software release updates.
      // TODO fill in
      Core::JTagFpga _BI_Fpga;
			//Core::JTagFpga _IC_Fpga;

			Core::RegisterBus &_bigBus;

		public:
			// Loadboard-control registers for the SSBA (slot 1,33,65,97) from 924-0033-00
			enum {
				SSBA_BD_CSR      = 0x08,   // Register. aka SBA_CONTROL_STATUS
				POWER_FAULT      = 0x0200, // bits inside the register
				DUT_SITE_OFF     = 0x0100,
				DUTPOWER_ENABLE  = 0x0080
			};

		public:
			SSBABoard(const Core::InstrumentInfo&, Core::RegisterBus&);
			~SSBABoard();

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;
            
			// One time call after configFinalize to instantiate legacy drivers.
			void instantiateDrivers(Core::InstrumentTypeInfo&);
			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;
			void constructJtagChains(Core::JTagPort &chain1, Core::JTagPort &chain2);
		private:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);

			// For system validation checks.
			void proValidateState(Core::HWContext&, Core::InstrumentConfig::SystemState);
			void proStoreStateValues(Core::HWContext&, Core::InstrumentConfig::SystemState);

			// Disallow copies of any kind.
			SSBABoard(const SSBABoard&);
			SSBABoard &operator=(const SSBABoard&);
		};

} // end namespace Xseries
} // end namespace LTXC
