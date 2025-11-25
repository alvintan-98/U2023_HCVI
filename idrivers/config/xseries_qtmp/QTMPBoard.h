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
 *  XSeries QTMP Board as a TesterBus::InstrumentModule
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

		class QTMPBoard : public Core::InstrumentModule {
		        // The FPGAs that can be programed for software release updates.
			Core::JTagFpga _BI_Fpga;

			Core::RegisterBus &_myBus;

			bool _isQtmu;

		public:
			QTMPBoard(const Core::InstrumentInfo&, Core::RegisterBus&);
			~QTMPBoard();

			bool isQtmu() const { return _isQtmu; }

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			// One time call after configFinalize to instantiate legacy drivers.
			void instantiateDrivers(Core::InstrumentTypeInfo&);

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
			QTMPBoard(const QTMPBoard&);
			QTMPBoard &operator=(const QTMPBoard&);
		};
	}
}
