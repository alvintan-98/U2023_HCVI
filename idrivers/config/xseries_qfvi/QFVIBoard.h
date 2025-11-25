#pragma once

/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  XSeries QFVI Board as a TesterBus::InstrumentModule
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

		class QFVIBoard : public Core::InstrumentModule {
		protected:
		        // The FPGAs that can be programed for software release updates.
			Core::JTagFpga _BI_Fpga;
	        Core::CpldFpga _cpld1;
	        Core::CpldFpga _cpld2;
	        Core::CpldFpga _cpld3;
	        Core::CpldFpga _cpld4;

			Core::RegisterBus &_myBus;

		public:
			QFVIBoard(const Core::InstrumentInfo&, Core::RegisterBus&);
			~QFVIBoard();

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			// One time call after configFinalize to instantiate legacy drivers.
			void instantiateDrivers(Core::InstrumentTypeInfo&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;
		protected:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);

		private:
			// Disallow copies of any kind.
			QFVIBoard(const QFVIBoard&);
			QFVIBoard &operator=(const QFVIBoard&);
		};
	}
}
