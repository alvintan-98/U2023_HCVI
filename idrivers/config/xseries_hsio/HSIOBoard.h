#ifndef _XSERIES_HSIO_BOARD_H
#define _XSERIES_HSIO_BOARD_H
/*************************************************************************\
* (c) Copyright 2011 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  XSeries HSIO Board as a TesterBus::InstrumentModule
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

		class HSIOBoard : public Core::InstrumentModule {
			// The FPGAs that can be programed for software release updates.
		        Core::JTagFpga _BI_Fpga;
			Core::JTagFpga _SD_1_Fpga;
			Core::JTagFpga _SD_2_Fpga;

			Core::RegisterBus &_bigBus;
			Core::RegisterBus &_hugeBus;
			const Core::InstrumentId &_brdId;
			Core::IdEeprom           *_idEp;

		public:
			HSIOBoard(const Core::InstrumentInfo&, Core::RegisterBus &big, Core::RegisterBus &huge, Core::IdEeprom *id=0);
			~HSIOBoard();

			const Core::InstrumentId &getId() const { return _brdId; }
			Core::IdEeprom *findIdEeprom()          { return _idEp; }
			bool validId(Core::HWContext &hwc)      { return _idEp != 0; }

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			// One time call after configFinalize to instantiate legacy drivers.
			void instantiateDrivers();

			// Use to initialize default setup (e.g., LOLBDLY) for the board based on system type (for DMDx, systemType = 0)
			void initDefaultBoardSetup(Core::HWContext &hwc, int systemType);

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
			HSIOBoard(const HSIOBoard&);
			HSIOBoard &operator=(const HSIOBoard&);
		};
	}
}
#endif // _XSERIES_HSIO_BOARD_H
