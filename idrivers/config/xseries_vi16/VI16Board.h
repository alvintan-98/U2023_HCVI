#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  XSeries VI16 Board as a TesterBus::InstrumentModule
 *   This represent the physical structure of the XSeries board
 *    which is then use in the XSeries and Phoenix system, 
 *    via the associate "Instrument" object.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagFpga.h"

namespace LTXC
{
    namespace Xseries {

		class VI16Board : public Core::InstrumentModule {
		        // The FPGAs that can be programed for software release updates.
			Core::JTagFpga _BI_Fpga;

			Core::RegisterBus &_myBus;

			bool _isVi16b;

		public:
			VI16Board(const Core::InstrumentInfo&, Core::RegisterBus&);
			~VI16Board();

			bool isVi16b() const { return _isVi16b; }

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			// One time call after configFinalize to instantiate legacy drivers.
			void instantiateDrivers(Core::InstrumentTypeInfo&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;
			void constructJtagChain(Core::JTagPort&);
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
			VI16Board(const VI16Board&);
			VI16Board &operator=(const VI16Board&);
		};
	}
}
