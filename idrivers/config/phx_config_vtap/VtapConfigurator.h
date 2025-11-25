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
 *  Phoenix VTAP system Configurator as a TesterBus::InstrConfigurator object.
 *    Similar to the standard PhxConfigurator, but processes an 8734 switch base fabric
 *    found in the small footprint VTAP tester
 *    The Configurator as two main responsibilities.
 *      1. Identify available Phoenix::PCI devices and 
 *          instantiate the associated Phoenix Instruments.
 *       + For un-initialized (non-programmed Id's) assist in 
 *          identifying and providing default configuration.
 *
 *      2. Assists in system level Pci management / oversight.
 *       + this includes IMA Sima / Mima corrodination 
 *          between multiple system modules.
 *
 *    For the Phoenix system the physical PCI hardware is 
 *     contained on the VBP instrument in a PciFabric module.
 *
 *     The PciFabric module provided to the VBP from the 
 *     PciConfigurator, allowing the PciConfigurator the ability
 *     directly create and manage the PciFabric with minimal impact
 *     on the standard instrument capabilities of the THCTL itself.
 *
 *   For the initial configuration, processing procedes as:
 *     TesterBus::BusManager::busDetect()
 *       if first call:
 *         load all configurator .DLL/.SO libaries
 *         for each configurator, see if in SIM mode.
 *           if ANY Configurator is REAL, system is in REAL mode.
 *
 *         for each configurator, 
 *           probe to see if active / available (in system Mode(sim/real))
 *           + check for any PCI detected CPIn/CPUd/CPIx instrument.
 *
 *         for active/available configurators, 
 *           configurate available instrument in sim/real mode.
 *
 *         for active/available configurators, 
 *           perform any non-InstrumentTable related bus initialization needed 
 *
 *         for active/available configurators, 
 *           report any non-InstrumentTable related communication errors.
*/
#include "config/infrastructures/PhxInfrastruc/configurator/BaseConfigurator.h"
#include "PciFabricVTAP.h"

namespace LTXC
{
	namespace Phoenix {
		class VtapConfigurator : public BaseConfigurator {
		public:
		    VtapConfigurator();  // A singleton object, throws exception if created otherwise.
		    ~VtapConfigurator();

		    const Core::TesterBus::UserSystemTranslator &getUserSystemTranslator() const;
			void stuffSimSystemInfo(const CpiDevTree::SimIDTable&, const Cosmos::BitMask&);
			bool hasSimFabric(const CpiDevTree::SimIDTable&, const Cosmos::BitMask&);
			bool hasFabricDevice(const ClaimablePciDevice::PciMap&);
		    PciFabric *newFabric();

		private: //< Disallowed copies of any type.
		    VtapConfigurator(const VtapConfigurator&);
		    VtapConfigurator &operator=(const VtapConfigurator&);
		};
	}
}
