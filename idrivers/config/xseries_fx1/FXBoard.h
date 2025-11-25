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
 *  XSeries FX Board as a TesterBus::InstrumentModule
 *   This represent the physical structure of the XSeries board
 *    which is then use in the XSeries and Phoenix system, 
 *    via the associate "Instrument" object.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagEepFpga.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "SoftwareJTAG.h"

namespace LTXC
{
    namespace Xseries {

		class FXBoard : public Core::InstrumentModule {
		        // The FPGAs that can be programed for software release updates.
			Core::JTagEepFpga _BI_Fpga;
			Core::JTagEepFpga _REG_Fpga;

			Core::RegisterBus &_myBus;
			const Core::InstrumentId &_brdId;
			Core::IdEeprom           *_idEp;

			bool _fac;

		public:
			FXBoard(const Core::InstrumentInfo&, Core::RegisterBus&, Core::IdEeprom *id=0);
			~FXBoard();

			const Core::InstrumentId &getId() const { return _brdId; }
			Core::IdEeprom *findIdEeprom()          { return _idEp; }
			bool validId(Core::HWContext &hwc)      { return _idEp != 0; }

			bool isFac() const { return _fac; }

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			// One time call after configFinalize to instantiate legacy drivers.
			void instantiateDrivers(Core::InstrumentTypeInfo&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;
			void constructJtagChain(Core::JTagPort&);
			
			void finalizeConstruction();
			void validateJTag(Core::HWContext&);
			void displayExtra(Core::HWContext&, std::ostream &str, Core::ConfigDisplay::Flags, const std::string&) const;
			
		private:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);

			// For system validation checks.
			void proValidateState(Core::HWContext&, Core::InstrumentConfig::SystemState);
			void proStoreStateValues(Core::HWContext&, Core::InstrumentConfig::SystemState);
			
			Cosmos::Mutex _serialMutex;
			Core::JTagMaster _jtagMaster; //Instr JTag controller
			SoftwareJTAG  _jtagPort;

			// Disallow copies of any kind.
			FXBoard(const FXBoard&);
			FXBoard &operator=(const FXBoard&);
		};
	}
}
