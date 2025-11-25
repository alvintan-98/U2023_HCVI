/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  PCI device for Plx 8112 PCIe to PCI bridge.
 * 
*/

#pragma once

#include "instrument_generic/jtag/JTagDevice.h"
#include "instrument_generic/spi/SpiBus.h"
#include "PlxRegisterBus.h"

namespace LTXC
{
	namespace Core {

		class Plx8112 {
			friend std::ostream &operator<<(std::ostream&, const Plx8112&);
		public:
			//--------------------------------------
			class Spi : public SPI_Bus {
				Cosmos::Mutex _mutex;
				Plx8112      *_parent;

				unsigned int _waitReady(Register&);

			public:
				Spi();
				virtual ~Spi();

				Cosmos::Mutex &getMutex() { return _mutex; }
				virtual void init (HWContext&, int, SpiMode);
				virtual void disable (HWContext&);
				bool hasError(HWContext&, std::string *s=0);
				void write(HWContext&, const unsigned char data[], int, bool);
				void read (HWContext&, unsigned char data[], int, bool);

				void setParent(Plx8112&);
				Plx8112 &getParent() const;

			private: // Disallow copies of any kind.
				Spi(const Spi&);
				Spi &operator=(const Spi&);
			};
			//--------------------------------------
			Plx8112(PciDevice *pci=0);
			virtual ~Plx8112();

			void updateDevice(PciDevice &p) { _pci = &p; }
			bool hasDevice() const { return _pci != 0; }

			const std::string &getName() const;

			PciDevice &getPci() const;
			RegisterBus &getRegisterBus(); // Possibly shadowed bus.
			SPI_Bus   &getSpiBus();

			void writeGPIO(HWContext&, unsigned int mask, unsigned int bits);
			unsigned int readGPIO(HWContext&, unsigned int mask);

			static const JTagDevice::DevControl &getJTagDevControl();

			unsigned int setBusTimeout(HWContext&);
			void clrBusTimeout(HWContext&, unsigned int);

			virtual PciDevice::ErrorMask hasError(std::string *msg=0, bool clear=false) const;
			virtual void displayConfig(std::ostream&, bool detail=false, const std::string &offs="") const;

		private:
			PciDevice *_pci;
			Spi _spi;
			PlxRegisterBus *_plxBus; // Possibly shadowed bus.
			RegisterBus *_regBus; // Possibly shadowed bus.

			// Disallow copying of any type.
			Plx8112(const Plx8112&);
			Plx8112 &operator=(const Plx8112&);
		};
	}
}
