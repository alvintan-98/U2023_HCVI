/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Implementation for a linux PCIe based HostController,
 * 
 *   Implements the scanForDevice interface utilizing 
 *    the linux - usb.h usb_get_busses
 *
*/
/*
Acknowledgments: Initial development by W.Fritzsche
*/

#pragma once

#include "instrument_generic/pci/PciDevice.h"
#include "USB_Device.h"

namespace LTXC
{
	namespace Core {

        //--------------------------------------------------------
        class USB_PciHost : public USB_Port::HostControl {
			friend std::ostream &operator<<(std::ostream&, const USB_PciHost&);
        public:
			typedef PciDevice::ErrorMask ErrorMask;

            USB_PciHost(const std::string &name, int numPorts, 
                        const std::vector<std::string> &portNames, PciDevice *dev=0);
            USB_PciHost(const std::string &name, int numPorts, 
                        PciDevice *dev=0, const char *portNames=0);
            ~USB_PciHost();

			virtual void updatePci(PciDevice &p);

            PciDevice &getPci() const;

            // We are alive if our supplied USB Root hubs are located.
            virtual bool isAlive() const { return !_rootHubs.empty(); }
			virtual ErrorMask hasError(std::string *msg=0) const;
			virtual ErrorMask hasError(std::string *msg=0, bool clear=false);

            virtual void scanForDevices();
            virtual void registerDevice(USB_Device&);

            int getNumPorts() const { return _portTbl.size(); }
            USB_Port &getPortByIndex(int) const;

            typedef std::vector<USB_DevInfo> UsbDevList;
            const UsbDevList &getRootHubs()     const { return _rootHubs; }
            const UsbDevList &getAttachedDevs() const { return _attachedDevs; }
            USB_Port::DevInfoList getAttachedDevs(int portId) const;

            typedef std::vector<USB_Device*> ExpectDevs;
            const ExpectDevs &expectedDevices() const { return _expectedDevs; }

			virtual void displayConfig(std::ostream&, bool detailed, std::string offs = "") const;

        private:
            // Construction info.
            std::vector<USB_Port*> _portTbl;
            ExpectDevs _expectedDevs; // Devices expect to be attached.

            // Our PCI device.  When this is set we can scan for our attached devices.
            Core::PciDevice *_pci;

            // Info extracted from /proc/bus/usb/device and /usr/include/usb.h:usb_get_busses()
            UsbDevList _rootHubs; // RootHubs this host provides.
            UsbDevList _attachedDevs;

	    libusb_context *_usbContext; // Use local context to avod issues with other code
            // Disallow copies of any kind.
            USB_PciHost(const USB_PciHost&);
            USB_PciHost &operator=(const USB_PciHost&);
        };
	}
}
