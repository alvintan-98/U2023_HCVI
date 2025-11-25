#ifndef _DIAMOND_DPS16_BOARD_H
#define _DIAMOND_DPS16_BOARD_H
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Diamond DPS16 Board as a TesterBus::InstrumentModule
 *   This represent the physical structure of the Diamond board
 *    which is then use in the Diamond and Phoenix system, 
 *    via the associate "Instrument" object.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "instrument_generic/pci/PciDevice.h"

namespace LTXC
{
    namespace Diamond {

		class DPS16Board : public Core::InstrumentModule {
			// The FPGAs that can be programmed for software release updates.
			Core::JTagFpga &_IC_Fpga;

			Core::RegisterBus &_myBus;
			const Core::InstrumentId &_brdId;
			Core::IdEeprom           *_idEp;
			Core::PciDevice          &_pci;

		public:
			DPS16Board(const Core::InstrumentInfo&, Core::RegisterBus&, Core::JTagFpga &IC_Fpga, Core::PciDevice&, Core::IdEeprom *id=0);
			~DPS16Board();

			const Core::InstrumentId &getId() const { return _brdId; }
			Core::IdEeprom *findIdEeprom()          { return _idEp; }
			bool validId(Core::HWContext &hwc)      { return _idEp != 0; }

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			// One time call after configFinalize to instantiate legacy drivers.
			void instantiateDrivers(Core::InstrumentTypeInfo&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;

			void constructJtagChain(Core::JTagPort &chain);

		private:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);

			// For system validation checks.
			void proValidateState(Core::HWContext&, Core::InstrumentConfig::SystemState);
			void proStoreStateValues(Core::HWContext&, Core::InstrumentConfig::SystemState);

			// Private routines to read/write IC through the sequencer
			int readIC(Core::Register &, unsigned int) const;
			int writeIC(Core::Register &, unsigned int, unsigned int ICData) const;

			// Disallow copies of any kind.
			DPS16Board(const DPS16Board&);
			DPS16Board &operator=(const DPS16Board&);
		};
	}
}
#endif // _DIAMOND_DPS16_BOARD_H
