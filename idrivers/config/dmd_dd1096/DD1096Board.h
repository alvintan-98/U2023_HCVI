#ifndef _DIAMOND_DD1096_MODULE_H
#define _DIAMOND_DD1096_MODULE_H
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Diamond DD1096 Board as a TesterBus::InstrumentModule
 *   This represent the physical structure of the Diamond board
 *    which is then use in the Diamond and Phoenix system, 
 *    via the associate "Instrument" object.
 *
*/

#include <map>
#include <set>

#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "instrument_generic/pci/PciDevice.h"
#include "utl_support/UTLDMDGlobals.h"


// Define a map that contains one entry for each PE type on the board.  The
// 'first' of each std::pair is the PE type value, and the 'second' is a
// bitmask representing the channels that have that type.  Example:
//     0x600    0-47
//     0x670    48-95
typedef std::map<unsigned int, LTXC::Cosmos::BitMask> mapOfBitmasks;
typedef mapOfBitmasks::const_iterator mapOfBitmasksItr;

namespace LTXC
{
    namespace Diamond {

		class DD1096Board : public Core::InstrumentModule {
			// The FPGAs that can be programed for software release updates.
			Core::JTagFpga _IC_Fpga;
			Core::JTagFpga _MC_1_Fpga;
			Core::JTagFpga _MC_2_Fpga;

			Core::RegisterBus &_myBus;
			const Core::InstrumentId &_brdId;
			Core::IdEeprom           *_idEp;
			Core::PciDevice          &_pci;

			short _mMeg; // 16 / 32 or 64 meg version info.

			mapOfBitmasks  peTypeMap;

		public:
			DD1096Board(const Core::InstrumentInfo&, Core::RegisterBus&, Core::PciDevice&, Core::IdEeprom *id=0);
			~DD1096Board();

			const Core::InstrumentId &getId() const { return _brdId; }
			Core::IdEeprom *findIdEeprom()          { return _idEp; }
			bool validId(Core::HWContext &hwc)      { return _idEp != 0; }

			short             is16_32_64Meg() const { return _mMeg; }

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			// One time call after configFinalize to instantiate legacy drivers.
			void instantiateDrivers(Core::InstrumentTypeInfo&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;

			void constructJtagChain(Core::JTagPort &chain);

			void createSpecialGroups();

			// Display extra Config information from within the parent
			//  display context.  This is important for Xml printing of 
			//  sub element data all within the parent Instrument/Module section.
			void displayExtra(Core::HWContext& context, std::ostream &str, 
									  Core::ConfigDisplay::Flags flgs, const std::string &offsIn) const;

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
			DD1096Board(const DD1096Board&);
			DD1096Board &operator=(const DD1096Board&);
		};
	}
}
#endif // _DIAMOND_DD1096_MODULE_H
