#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  THCTL_Instrument THC_Module
 *    The config object for the THC control fpga on the THCTL.
 *     This FPGA is responsible to control the IMA-Module 
 *     power and monitor the system tempature status.
 *
 *    THC fpga as an embedded config EEprom handled transparently.
 *
*/
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"

namespace LTXC
{
	namespace Phoenix {
		class ThcModule : public Core::InstrumentModule {

			Core::RegisterBus &_myBus;
			// ToDo: May not be necessary in VTAP.registered mirrored status used in checkStatus interface.
			Core::HwStatus::ItemPtr _iStatusErr;

		public:
			ThcModule(Core::InstrumentInfo&, Core::RegisterBus&);
			~ThcModule();

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;

			void displayConfig(Core::HWContext&, std::ostream&, 
							   Core::ConfigDisplay::Flags flags = Core::ConfigDisplay::Normal, 
							   const std::string &offs = "") const;

		private:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			// Disallow copies of any kind.
			ThcModule(const ThcModule&);
			ThcModule &operator=(const ThcModule&);
		};
	}
}
