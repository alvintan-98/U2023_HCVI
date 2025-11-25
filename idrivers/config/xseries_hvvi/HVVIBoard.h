#pragma	once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  XSeries HVVI Board as a TesterBus::InstrumentModule
 *   This represent the physical structure of the XSeries board
 *    which is then use in the XSeries and Phoenix system, 
 *    via the associate "Instrument" object.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "instrument_generic/fpga/CpldFpga.h"

namespace LTXC
{
    namespace Xseries {

		class HVVIBoard : public Core::InstrumentModule {
			// The FPGAs that can be programed for software release updates.
			Core::JTagFpga _BI_Fpga;
	        Core::CpldFpga _adcCpld; // Only visible via JTag chain.

			Core::RegisterBus &_myBus;

		public:
			HVVIBoard(const Core::InstrumentInfo&, Core::RegisterBus&);
			~HVVIBoard();

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			// One time call after configFinalize to instantiate legacy drivers.
			void instantiateDrivers(Core::InstrumentTypeInfo&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;

			void updateJtag(Core::JTagDevice &biDev, Core::JTagDevice *adcDev);

		private:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);

			// Disallow copies of any kind.
			HVVIBoard(const HVVIBoard&);
			HVVIBoard &operator=(const HVVIBoard&);
		};
	}
}
