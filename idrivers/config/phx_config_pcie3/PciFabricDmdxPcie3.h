#pragma once
/*************************************************************************\
* (c) Copyright 2020-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "config/infrastructures/PhxInfrastruc/configurator/PciFabric.h"
#include "config/infrastructures/PhxInfrastruc/configurator/CpiDevTree.h"
#include "core/instrument_generic/pci/PlxSwitch.h"
#include "core/instrument_generic/spi/SpiFlashX25.h"
#include "phoenixItf_ioctl.h" // Needed here so params end up in proper namespace.

/*****************************************************************************
 * PciFabric module of the THCtl instrument.
 *  This is the PCI Fabric of the test head, modularized in a single object
 *****************************************************************************/

namespace LTXC
{
    namespace Core {
        class PEX88096 : public PlxSwitch {
        public:
            /* Implement this if we get code that can read/write the config EEPROM through the PEX88096 switch. Otherwise we use a sideband method on GPIO pports
               class CfgEeprom : public HwEeprom {
               PlxSwitch &_parent;

               void _init(Register&);
               unsigned int _cmdWait(Register&);
               unsigned int _waitReady(Register&);
				
               protected:
               virtual int eRead (HWContext&, int addr, unsigned char data[], int size);
               virtual int eWrite(HWContext&, int addr, const unsigned char data[], int size, bool,bool);

               public:
               CfgEeprom(const InstrumentInfo&, int size, PlxSwitch&);
               virtual ~CfgEeprom();

               bool hasError(HWContext&, std::string *s=0);

               // Disallow copies of any kind.
               CfgEeprom(const CfgEeprom&) = delete;
               CfgEeprom &operator=(const CfgEeprom&) = delete;
               };
            */
            int getCfgSpaceOffset(PciDevice &pci) const; // >= 0 is offset in RegBus to Pci CfgSpace for device.
            void getActivePorts(PortDataTable &active, PortSpeeds &speeds) const;
            PciDevice::ErrorMask hasError(std::string *msg, PortDataTable *pStat, bool clear) const;
            PEX88096(PciDevice *pci=0);
            virtual ~PEX88096();

            const std::string &typeName() const;
            // int findConnectedPort(Phoenix::ClaimablePciDevice &pci); // <0 indicates not directly connected.
            // Gpio Mutex is for external usage to lock interface when 
            //  performing multiple GPIO transactions to generate waveshapes.
            //  This it to help assure consistent waveforms are generated.
            //  For single transaction write/read locking is not required.
            Cosmos::Mutex &getGpioMutex() { return _eepGpioMutex; } // From PlxSwitch.
            void setGPIOCtl(HWContext&, Cosmos::ulong64 mask, bool outMode);
            void writeGPIO(HWContext&, Cosmos::ulong64 mask, Cosmos::ulong64 data);
            Cosmos::ulong64 readGPIO(HWContext&, Cosmos::ulong64 mask);

            static const JTagDevice::DevControl &getJTagDevControl();

            PEX88096(const PEX88096&) = delete; // No copies
            PEX88096 &operator=(const PEX88096&) = delete; // No assignment

        protected:
            virtual void _determineConfig();
        };
    }

	namespace Phoenix {
		class ImaEventFabric;

		class PciFabricDmdxPcie3 : public PciFabric {
			
			//  The THCTL hard-logic fabric.
			Core::PEX88096 _imaSwitch; // Cpu entry / IMA
			Core::PEX88096 _upSwitch;  // Slots 10-13,0,1 + THCtl CPIn
			Core::PEX88096 _midSwitch;  // Slots 2-9
			Core::PEX88096 _loSwitch;  // Slots  14-19

		public:
			//----------------------------------------------------
			// GPIO loadport used by the Plx switch to load the FPGA code flash.
			class GpioLoadPort : public Phoenix::CpiFpga::LoadPort {
				Core::SPI_Bus &_spiBus;
				Core::PEX88096 &_p88096;
			public:
				GpioLoadPort(Core::PEX88096&, Core::SPI_Bus&);
				~GpioLoadPort();
				Core::SPI_Bus &getSpiBus() { return _spiBus; }
				void triggerLoad(Core::HWContext&);
			private: // Disallow copies of any kind.
				GpioLoadPort(const GpioLoadPort&);
				GpioLoadPort &operator=(const GpioLoadPort&);
			};
		private:
			//----------------------------------------------------
			// 88096 bit-bang GPIO SPI interface.
			class P88096_GpioSpi : public Core::SPI_Bus {
				Core::PEX88096 &_p88096;
				Cosmos::Mutex &_mutex;
                const int *_ctrls;
			public:
				P88096_GpioSpi(Core::PEX88096&, Cosmos::Mutex&);
				~P88096_GpioSpi();

				Cosmos::Mutex &getMutex() { return _mutex; }

				void init (Core::HWContext&, int, SpiMode);
				void disable(Core::HWContext&);
				bool hasError(Core::HWContext&, std::string *s=0);
				void write(Core::HWContext&, const unsigned char data[], int, bool);
				void read (Core::HWContext&, unsigned char data[], int, bool);

			private: // Disallow copies of any kind.
				P88096_GpioSpi(const P88096_GpioSpi&);
				P88096_GpioSpi &operator=(const P88096_GpioSpi&);
			};

			// 88096 inband SPI interface.
			class P88096_Spi : public Core::SPI_Bus {
				Core::PEX88096 &_p88096;
				Cosmos::Mutex &_mutex;

			public:
				P88096_Spi(Core::PEX88096&, Cosmos::Mutex&);
				~P88096_Spi();

				Cosmos::Mutex &getMutex() { return _mutex; }

				void init (Core::HWContext&, int, SpiMode);
				void disable(Core::HWContext&);
				bool hasError(Core::HWContext&, std::string *s=0);
				void waitForSpi(Core::Register&);
				void write(Core::HWContext&, const unsigned char data[], int, bool);
				void read (Core::HWContext&, unsigned char data[], int, bool);

			private: // Disallow copies of any kind.
				P88096_Spi(const P88096_Spi&);
				P88096_Spi &operator=(const P88096_Spi&);
			};
            //---------------------------------------------------------
            Cosmos::Mutex _mutex;
			P88096_GpioSpi            _cpiCodeSpi; // For CPI code flash
			GpioLoadPort                _cpiLoadPort;
			P88096_Spi                   _plxCfgSpi; // For switch config EEPROM
			//------------------------------------------------------
			// Configuration HW eeproms for the Plx device
            Core::SPI_FlashX25 _imaCfgEep;

		public:
			PciFabricDmdxPcie3();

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

			PciFabricDmdxPcie3(const PciFabricDmdxPcie3&) = delete; // No copies
			PciFabricDmdxPcie3 &operator=(const PciFabricDmdxPcie3&) = delete; // No assignment
		};
	}
}
