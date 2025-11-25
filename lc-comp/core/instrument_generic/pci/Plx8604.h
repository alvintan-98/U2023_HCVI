/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  PCI device for Plx 8604 PCIe switch.
 * 
*/

#pragma once

#include "PlxSwitch.h"

namespace LTXC
{
	namespace Core {

		class Plx8604 : public PlxSwitch {
		public:
			Plx8604(PciDevice *pci=0);
			virtual ~Plx8604();

			const std::string &typeName() const;

			// Gpio Mutex is for external usage to lock interface when 
			//  performing multiple GPIO transactions to generate waveshapes.
			//  This it to help assure consistent waveforms are generated.
			//  For single transaction write/read locking is not required.
			Cosmos::Mutex &getGpioMutex() { return _eepGpioMutex; } // From PlxSwitch.
			void setGPIOCtl(HWContext&, unsigned int mask, bool outMode);
			void writeGPIO(HWContext&, unsigned int mask, unsigned int data);
			unsigned int readGPIO(HWContext&, unsigned int mask);

			static const JTagDevice::DevControl &getJTagDevControl();

		private: // Disallow copying of any type.
			Plx8604(const Plx8604&);
			Plx8604 &operator=(const Plx8604&);
		};
	}
}
