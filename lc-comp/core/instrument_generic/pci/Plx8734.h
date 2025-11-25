/*************************************************************************\    
* (c) Copyright 2016-2016 Xcerra Corp, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Xcerra.  All use, disclosure, and/or         *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Xcerra.  All Rights Reserved.                                      *
\*************************************************************************/    
/*! @file
 *
 *  PCI device for Plx 8734 PCIe switch.
 * 
*/

#pragma once

#include "PlxSwitch.h"

namespace LTXC
{
	namespace Core {

		class Plx8734 : public PlxSwitch {
		public:
			Plx8734(PciDevice *pci=0);
			virtual ~Plx8734();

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

		protected:
			virtual void _determineConfig();

		private: // Disallow copying of any type.
			Plx8734(const Plx8734&);
			Plx8734 &operator=(const Plx8734&);
		};
	}
}
