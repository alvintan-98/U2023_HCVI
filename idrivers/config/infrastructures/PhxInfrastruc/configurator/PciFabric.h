#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentPciFabric.h"
#include "ThcSlotLoadPort.h"

/*****************************************************************************
 * PciFabric module of the THCtl instrument.
 *  This is the PCI Fabric of the test head, modularized in a single object
 *****************************************************************************/

namespace LTXC
{
	namespace Phoenix {
		class ImaEventFabric;

		class PciFabric : public Core::InstrumentModule {
			const int _createId; // Our creation UID.
            bool _isMasterIma;
			int _bucketId; // Our assigned Id.
			//------------------------------------------------------
			// Generic interfaces registered to the system for debug/configuration access.
			std::vector<Core::Eeprom*>   _eepSecTbl; // Our defined eeprom sections.
			//------------------------------------------------------
            
			InstrumentPciFabric *_thctlFabric; // Maintained as pointer for const'ness of self.
            std::map<int, std::pair<InstrumentPciFabric*,ThcSlotLoadPort*> > _slotFabric;

		protected:
			enum { Init=0,        ErrorInFabric=1, 
				   ValidFabric=2, ErrorNoThctl=3, 
				   ValidThctl=4,
				   SetupComplete=6, CompleteWithErrs=7
			} _fabricState;
			//  Then the instrumentFabric, including the THCTL.
			Core::SPI_Bus *_slotSpiPort; // SPI port to program CPI in slots
			//---------------------------------------------------------------
			// The fabric of the TestHead visible through our CPU connection.
			//  Our linked module.
			PciFabric *_linkedIma;
			const char *_fStateName() const;
			//------------------------------------------------------			
			ImaEventFabric *_imaEvents;

            void setLoadPort(unsigned, ThcSlotLoadPort*);
			InstrumentPciFabric &getThctlFabric() const;

		public:
			PciFabric(const Cosmos::BitMask &imaSlots);
			~PciFabric();

			enum { IMA_BucketSlotSize = 32 };
            virtual unsigned           getFabricInstrSlot() =0;
            virtual const std::string &getFabricInstrName() =0;

			int imaId() const            { return _bucketId < 0 ? _createId : _bucketId; }
			bool isMasterIma() const     { return _isMasterIma; }
			PciFabric *linkedIma() const { return _linkedIma; } 

			const std::string &getVRev() const; // Returns kernel rev.
			Core::SPI_Bus &getSlotSpi()  const { return *_slotSpiPort; }; // SPI port to program CPI in slots

			bool isValid() const; // Returns true if the fabric has been properly configured with a THCTL

			Cosmos::BitMask getDetectedSlots(bool incThc=false) const; // Returns ima relative slotList with PCI devices on the IMA slots.
			Cosmos::BitMask getUnusedSlots(bool incThc=false) const;   // Returns allSupportedSlots - detectedSlots.
			InstrumentPciFabric &getSlotFabric(unsigned int slotId) const; // Returns slot Fabric object.
			ImaEventFabric &getEventFabric() const; // Available on a valid PciFabric.

			Cosmos::BitMask getSystemSlots(bool incThc=false) const; // Returns system slotList with PCI devices on the IMA slots.

			// PciConfigurator interfaces
			//   Returns type of claim made.
			typedef enum { NotClaimed, Claimed, FreeImaSwitch } ClaimType;
			virtual ClaimType claimFabric(ClaimablePciDevice&) = 0;
			virtual bool claimDevice(ClaimablePciDevice&) = 0; // Returns false if device is unclaimed.

			virtual bool validFabric() = 0; // Return true if the switch fabric is valid.
			virtual bool displayFabricError(std::ostream&,bool) = 0; // Returns true if any Phoenix defined switch was claimed.
			virtual bool registerToParent(Core::Instrument*) = 0; // Returns true if properly registers to parent THCTL.

			void setBucketId(int id, bool isMasterIma);
			void clearLinkedIMA();
			void setEventFabric(ImaEventFabric&); // THCTL registers the ImaEventFabric.

			// Finalizes the fabric setup with all instruments, displaying any errors encountered
			bool finalizeFabric(); // Returns true if an error was present.

			// Standard module config/init/reset methods.
			virtual void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			virtual void selfInit(Core::HWContext&);
			virtual void selfReset(Core::HWContext&);

			// Standard module validation methods.
			virtual void proValidateState(Core::HWContext&, Core::InstrumentConfig::SystemState);
			virtual void proStoreStateValues(Core::HWContext&, Core::InstrumentConfig::SystemState);

			// Our main system interactive usage methods.
			virtual bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) = 0;
			virtual void displayConfig(std::ostream&, Core::ConfigDisplay::Flags flags = Core::ConfigDisplay::Normal, 
                                       const std::string &offs = "") const = 0;
			void displayConfig(Core::HWContext&, std::ostream &str, Core::ConfigDisplay::Flags flgs, 
                               const std::string &offs) const { displayConfig(str, flgs, offs); }

			static unsigned int getKernelRev();

            struct ConfigSpaceAccess { 
                Core::RegisterBus *rBus;
                unsigned           offs; // Offset to baseConfig info: 0x00=devId/vendorId, 0x10=Bar0Addr
                unsigned         mcOffs; // Offset to multiCast capability space. 0 if not available.
            ConfigSpaceAccess(Core::RegisterBus *b=0, unsigned x=0, unsigned y=0): rBus(b), offs(x), mcOffs(y) {}
            };
			virtual ConfigSpaceAccess locateConfigSpace(ClaimablePciDevice&) =0; // Returns empty struct if not found.

			PciFabric(const PciFabric&) = delete; // No copies
			PciFabric &operator=(const PciFabric&) = delete; // No assignment
		};
	}
}
