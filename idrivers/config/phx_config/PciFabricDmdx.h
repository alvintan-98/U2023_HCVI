#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "config/infrastructures/PhxInfrastruc/configurator/PciFabric.h"
#include "config/infrastructures/PhxInfrastruc/configurator/CpiDevTree.h"
#include "core/instrument_generic/pci/Plx8664.h"
#include "core/instrument_generic/spi/SpiEeprom.h"
#include "phoenixItf_ioctl.h" // Needed here so params end up in proper namespace.
#include "Thc8112LoadPort.h"

/*****************************************************************************
 * PciFabric module of the THCtl instrument.
 *  This is the PCI Fabric of the test head, modularized in a single object
 *****************************************************************************/

namespace LTXC
{
	namespace Phoenix {
		class ImaEventFabric;

		class PciFabricDmdx : public PciFabric {
			//  The THCTL hard-logic fabric.
			Core::Plx8664 _imaSwitch; // Cpu entry / IMA
			Core::Plx8664 _upSwitch;  // Slots 10-19 + THCtl
			Core::Plx8664 _loSwitch;  // Slots  0-9
			Core::Plx8112 _spiBridge; // 8112 used for THCtl CPIn spi programming.
			//------------------------------------------------------
			// Configuration HW eeproms for the Plx devices
			Thc8112LoadPort::SpiBus _spiCfgBus; // Spi access to 8112 config eeprom.
			Core::Plx8664::CfgEeprom _imaCfgEep;
			Core::Plx8664::CfgEeprom _upCfgEep;
			Core::Plx8664::CfgEeprom _loCfgEep;
			Core::SPI_Eeprom _spiCfgEep;
			//------------------------------------------------------
			// CPI loadports for the THCtl and Slots.
			Thc8112LoadPort _thctlLoadPort;

		public:
			PciFabricDmdx();

			virtual ClaimType claimFabric(ClaimablePciDevice&);
			virtual bool claimDevice(ClaimablePciDevice&); // Returns false if device is unclaimed.

            PciFabric::ConfigSpaceAccess locateConfigSpace(ClaimablePciDevice&); // Returns empty struct if not found.

			virtual bool validFabric(); // Return true if the switch fabric is valid.
			virtual bool displayFabricError(std::ostream&,bool); // Returns true if any Phoenix defined switch was claimed.
			virtual bool registerToParent(Core::Instrument*); // Returns true if properly registers to parent THCTL.
			// Our main system interactive usage methods.
			virtual bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
			virtual void displayConfig(std::ostream&, Core::ConfigDisplay::Flags flags = Core::ConfigDisplay::Normal, 
							   const std::string &offs = "") const;

            unsigned           getFabricInstrSlot() { return getThctlInstrSlot(); }
            const std::string &getFabricInstrName() { return getThctlInstrName(); }

			// Sim mode stuffers.
            static void stuffSimSystemInfo(const CpiDevTree::SimIDTable &simTbl, const Cosmos::BitMask& imaMap);
            static unsigned getThctlInstrSlot();
            static const std::string &getThctlInstrName();

			PciFabricDmdx(const PciFabricDmdx&) = delete; // No copies
			PciFabricDmdx &operator=(const PciFabricDmdx&) = delete; // No assignment
		};
	}
}
