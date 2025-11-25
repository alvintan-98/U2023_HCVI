/*************************************************************************\    
* (c) Copyright 2009-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  PCI device for Plx 8664 PCIe switch.
 * 
*/

#pragma once

#include "PlxSwitch.h"

namespace LTXC
{
	namespace Core {

		class Plx8664 : public PlxSwitch {
		public:
			Plx8664(PciDevice *pci=0);
			virtual ~Plx8664();

			const std::string &typeName() const;

			// Gpio Mutex is for external usage to lock interface when 
			//  performing multiple GPIO transactions to generate waveshapes.
			//  This it to help assure consistent waveforms are generated.
			//  For single transaction write/read locking is not required.
			Cosmos::Mutex &getGpioMutex() { return _eepGpioMutex; } // From PlxSwitch.
			void setGPIOCtl(HWContext&, Cosmos::ulong64 mask, bool outMode);
			void writeGPIO(HWContext&, Cosmos::ulong64 mask, Cosmos::ulong64 data);
			Cosmos::ulong64 readGPIO(HWContext&, Cosmos::ulong64 mask);

			static const JTagDevice::DevControl &getJTagDevControl();

		private: // Disallow copying of any type.
			Plx8664(const Plx8664&);
			Plx8664 &operator=(const Plx8664&);
		};
	}
}
