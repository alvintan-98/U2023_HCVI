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
#include "core/instrument_generic/pci/Plx8734.h"
#include "phoenixItf_ioctl.h" // Needed here so params end up in proper namespace.

/*****************************************************************************
 * PciFabric module of the 5Slot VTAP backplane.
 *  This is the PCI Fabric of the test head, modularized in a single object
 *****************************************************************************/

namespace LTXC
{
	namespace Phoenix {
		class ImaEventFabric;

		class PciFabricVTAP : public PciFabric {
			//  The THCTL hard-logic fabric.
			Core::Plx8734 _imaSwitch; // Cpu entry / IMA / Slots
			//------------------------------------------------------
			// Configuration HW eeproms for the Plx devices
			Core::Plx8734::CfgEeprom _imaCfgEep;

		public:
			//----------------------------------------------------
			// GPIO loadport used by the Plx switch to load the FPGA code flash.
			class GpioLoadPort : public Phoenix::CpiFpga::LoadPort {
				Core::SPI_Bus &_spiBus;
				Core::Plx8734 &_p8734;
			public:
				GpioLoadPort(Core::Plx8734&, Core::SPI_Bus&);
				~GpioLoadPort();
				Core::SPI_Bus &getSpiBus() { return _spiBus; }
				void triggerLoad(Core::HWContext&);
			private: // Disallow copies of any kind.
				GpioLoadPort(const GpioLoadPort&);
				GpioLoadPort &operator=(const GpioLoadPort&);
			};
		private:
			//----------------------------------------------------
			// 8734 bit-bang SPI interface.
			class P8734_Spi : public Core::SPI_Bus {
				Core::Plx8734 &_p8734;
				Cosmos::Mutex &_mutex;
				int _speed;		 // CurrentSpeed.
				int _mode;		 // CurrentMode.
			public:
				P8734_Spi(Core::Plx8734&, Cosmos::Mutex&);
				~P8734_Spi();

				Cosmos::Mutex &getMutex() { return _mutex; }

				void init (Core::HWContext&, int, SpiMode);
				void disable(Core::HWContext&);
				bool hasError(Core::HWContext&, std::string *s=0);
				void write(Core::HWContext&, const unsigned char data[], int, bool);
				void read (Core::HWContext&, unsigned char data[], int, bool);

			private: // Disallow copies of any kind.
				P8734_Spi(const P8734_Spi&);
				P8734_Spi &operator=(const P8734_Spi&);
			};
			//---------------------------------------------------------
			Cosmos::Mutex _mutex;
			P8734_Spi                    _bitBangSpi;
			GpioLoadPort                 _cpiLoadPort;
		public:
			PciFabricVTAP();
			//			~PciFabricVTAP();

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

			PciFabricVTAP(const PciFabricVTAP&) = delete; // No copies
			PciFabricVTAP &operator=(const PciFabricVTAP&) = delete; // No assignment
		};
	}
}
