/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  PCI device for Plx 9656 PCI to local-bus bridge.
 * 
*/

#pragma once

#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/jtag/JTagDevice.h"
#include "PlxRegisterBus.h"

namespace LTXC
{
	namespace Core {

		class Plx9656 {
			friend std::ostream &operator<<(std::ostream&, const Plx9656&);
		public:
			//--------------------------------------
			class CfgEeprom : public HwEeprom {
			protected:
				Plx9656 &_parent;

				virtual void _setAndWait(Core::PciDevice::ConfigSpace&, unsigned int, bool);

				virtual int eRead (HWContext&, int addr, unsigned char data[], int size);
				virtual int eWrite(HWContext&, int addr, const unsigned char data[], int size, bool,bool);

			public:
				CfgEeprom(const InstrumentInfo&, int size, Plx9656&);
				virtual ~CfgEeprom();

				virtual bool hasError(HWContext&, std::string *s=0);

			private: // Disallow copies of any kind.
				CfgEeprom(const CfgEeprom&);
				CfgEeprom &operator=(const CfgEeprom&);
			};

			//--------------------------------------
			Plx9656(PciDevice *pci=0);
			virtual ~Plx9656();

			void updateDevice(PciDevice &p) { _pci = &p; }
			bool hasDevice() const   { return _pci != 0; }

			const std::string &getName() const;

			PciDevice &getPci() const;
			RegisterBus &getRegisterBus(bool lclBus); // regSpace: 0= 9656 internals, 1= localBus

			static const JTagDevice::DevControl &getJTagDevControl();

			virtual PciDevice::ErrorMask hasError(std::string *msg=0, bool clear=false) const;
			virtual void displayConfig(std::ostream&, bool detail=false, const std::string &offs="") const;

		private:
			Cosmos::Mutex _eepMutex;
			PciDevice *_pci;
			PlxRegisterBus *_plBus;
			PlxRegisterBus *_piBus;
			RegisterBus *_intBus; // Possibly shadowed bus.
			RegisterBus *_lclBus; // Possibly shadowed bus.

			// Disallow copying of any type.
			Plx9656(const Plx9656&);
			Plx9656 &operator=(const Plx9656&);
		};
	}
}
