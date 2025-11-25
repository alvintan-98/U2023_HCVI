#ifndef _PHOENIX_INSTRUMENT_PCI_FABRIC_H_
#define _PHOENIX_INSTRUMENT_PCI_FABRIC_H_
/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Phoenix::InstrumentPciFabric 
 *   The InstrumentPciFabric encapsulates the PCI devices that make up a 
 *   Phoenix instrument containing a CPI device living in an IMA module.
 *
 *   The object is used to help the system configuration identification 
 *   process and carry nessesary data to the instrument itself.
 *
 *   The fabric contains 3 PCI device references.
 *     The CpiDevice (represented by the InstrumentPciFabric itself).
 *     The SlotInterfaceDevice.
 *     The InstrumentDevice.
 *
 *   For CPIn and CPIx instruments the slot and instrument devices refer to the CpiDevice.
 *   For CPId there are unique devices for each interface.
 * 
*/
#include "CpiFpga.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/pci/PciDevice.h"
#include "InstrumentPciFabric.h"
namespace LTXC
{
	namespace Phoenix {
		class CpiEventLink;
		class PciFabric;
		class ClaimablePciDevice;

		class InstrumentPciFabric {
			friend std::ostream &operator<<(std::ostream&, const InstrumentPciFabric&);
		public:
			InstrumentPciFabric(ClaimablePciDevice *pci=0, CpiFpga::LoadPort *ld=0);
			virtual ~InstrumentPciFabric();

			void finalizeConstruction(PciFabric&,int imaSlot);

			int getImaId()   const;
			int getImaSlot() const;
			bool isMasterIma() const;
			std::string getIndexName() const;
            
            // SharedPCI is where the slot PCIe interface shared with other devices.
            // A PCI bridge / switch buffers / splits the slot interface to multiple devices.
            //  A DAdapter and Tuxedo are two styles of this interface.
            //  The NightHawk/HummingBird can be though to be part of this also.
			enum InterfaceType { Empty, Generic, NativeCPI, XAdapter, DAdapter, TuxedoIfc, SharedPCI, DxVvtmc };
			InterfaceType getInterfaceType() const { return _interfaceType; }
			const char *cpiFpgaName() const;
			const char *typeName() const;
			bool isValid() const;
			bool hasClaims() const; // Something was detected, possibly not valid.

			// Runtime interfaces return noop / null info if not applicable.
			virtual Core::PciDevice &getCpiDevice() const;
			Core::PciDevice &getSlotDevice() const;

			Core::PciDevice &getDmdDevice() const;
			Core::PciDevice &getOtherDevice(int idx=0) const;
			int numOtherDevs() const;
			bool hasDmdInstr() const;

			CpiFpga::LoadPort &getCpiLoadPort() const;

			// Access to kernel/configurator assigned mirrored status data.
			Cosmos::ulong64 *getMirroredAddr(unsigned int segId) const;
			bool reloadPwrOnState(Core::HWContext&); // Refresh the HW register info.

			// Interfaces to assist the Configuration process.
			//   Instrument is given PCI enumeration info 
			//    for devices located at the given slot#.
			bool claimDevice(ClaimablePciDevice&, bool onSlot, bool isVtap=false);
			void clearClaims(); // Clear claims but remember detected type.
			void setLoadPort(CpiFpga::LoadPort&);
			void establishInterfaceType(InterfaceType); // In simMode, creates dummy devices.
			void finalizeConfig(const Core::InstrumentInfo&);
			void releaseConfig(); // Incase of bad instrument instantiation.
			bool validateConfig(std::string *msg) const;

			virtual Core::PciDevice::ErrorMask hasError(std::string *msg=0, bool clear=false) const;
			virtual void displayConfig(std::ostream&, bool detail=false, const std::string &offs="") const;

			// Adapter validity checker, returning adapted board Id.
			//  Located here so can properly report the failing slot 
			//  information prior to full adapter instantiation.
			Core::IdEeprom *initAdapterIdEeprom(Core::InstrumentModule&, Core::InstrumentId&,
												const Core::InstrumentId &reqId) const;

			// Instrument Event registration to the ImaFabric
			void registerEventLink(CpiEventLink&);
			// Fabric only exists on instruments registering there interface.
			CpiEventLink *findEventLink() const;
			const Core::InstrumentInfo *findInstrInfo() const { return _instrInfo; }

		private:
			enum InterfaceType _interfaceType;
			const Core::InstrumentInfo *_instrInfo; // Reference to associated instrument.
			ClaimablePciDevice *_cpiDev;  // Devices this object OWNS.
			ClaimablePciDevice *_slotDev;
			ClaimablePciDevice *_dmdDev;
            std::vector<ClaimablePciDevice*> _otherDevs;

			// Reference back to our parent in an IMA environment.
			CpiFpga::LoadPort *_loadPort;
			PciFabric *_parent;
			int _imaSlot;

			CpiEventLink *_slotEvent;

			std::vector<ClaimablePciDevice*> _simDevs; // Used to eliminate leakage.

			// Disallow copying of any type.
			InstrumentPciFabric(const InstrumentPciFabric&);
			InstrumentPciFabric &operator=(const InstrumentPciFabric&);
		};
	}
}

#endif //_PHOENIX_INSTRUMENT_PCI_FABRIC_H_
