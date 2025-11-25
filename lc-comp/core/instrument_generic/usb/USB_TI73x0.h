/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Implementation for the TI PCIe to USB HostController,
 *   Specialized to provide the TI Configuation eeprom object 
 * 
*/
/*
Acknowledgments: Initial development by W.Fritzsche
*/

#pragma once

#include "cosmlib/thread_support/Mutex.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "USB_PciHost.h"

namespace LTXC
{
	namespace Core {

        //--------------------------------------------------------
        class TI_USBHost : public USB_PciHost {
            Cosmos::Mutex _eepMutex;
        public:
			//--------------------------------------
			class CfgEeprom : public HwEeprom {
                TI_USBHost &_parent;

				unsigned int _cmdWait(PciDevice::ConfigSpace&);
				unsigned int _waitReady(PciDevice::ConfigSpace&);
				
			protected:
				virtual int eRead (HWContext&, int addr, unsigned char data[], int size);
				virtual int eWrite(HWContext&, int addr, const unsigned char data[], int size, bool,bool);

			public:
				CfgEeprom(const InstrumentInfo&, int size, TI_USBHost&);
				virtual ~CfgEeprom();

				bool hasError(HWContext&, std::string *s=0);

			private: // Disallow copies of any kind.
				CfgEeprom(const CfgEeprom&);
				CfgEeprom &operator=(const CfgEeprom&);
			};

			//--------------------------------------
            TI_USBHost(const std::string &name, int numPorts, 
                       const std::vector<std::string> &portNames, PciDevice *dev=0);
            TI_USBHost(const std::string &name, int numPorts, 
                       PciDevice *dev=0, const char *portNames=0);
            ~TI_USBHost();

        private: // Disallow copies of any kind.
            TI_USBHost(const TI_USBHost&);
            TI_USBHost &operator=(const TI_USBHost&);
        };
	}
}
