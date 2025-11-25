/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Generic USB Device interface 
 * 
 *  This is the generic USB Device object.
 *   This is a simple reference object to systemOs interface for a USB device.
 *   It provides a basic interface for the common linux:/usr/include/usb.h info,
 *   which includes the reference to the linux driver path for device control.
 *
*/
/*
Acknowledgments: Initial development by W.Fritzsche
*/

#pragma once

#include "testerbus/instrument/InstrumentId.h"
#include <string>
#include "USB_Port.h"
#include <map>

#include <libusb-1.0/libusb.h> // linux USB info and driver interfaces.

namespace LTXC
{
	namespace Core {

        //--------------------------------------------------------
        class USB_DevInfo {
			friend std::ostream &operator<<(std::ostream&, const USB_DevInfo&);
        public:
            typedef int UsbID;
            // ID format = USB-Bus#[16bits]:Port#[8Bits]:Device#[8bits]

            USB_DevInfo(libusb_device*, const libusb_device_descriptor&);
            USB_DevInfo(libusb_device*);
            USB_DevInfo();
            ~USB_DevInfo();
            USB_DevInfo(const USB_DevInfo&);
            USB_DevInfo &operator=(const USB_DevInfo&);

            typedef std::vector<USB_DevInfo> UsbDevTable;
            // Builds new table on each call since it can change dynamically.
            //  Default returns all devices detected on system.  IE. "lsusb"
            static UsbDevTable findDevices(int vendorId=0, int prodId=0);

            static int calcUsbId(int bus, int port, int dev) {
                return (((bus &0xffff) << 16) |
                        ((port&0x00ff) << 8)  |
                        ((dev &0x00ff)));
            }
                        
            void init(int newId);
            void   setLinuxInfo(libusb_device *d); // Bumps the RefCount on the libusb_device.
            void appendProcInfo(const std::string &s) { _procInfo += s; }
            Core::InstrumentId &accessId() { return _devId; }

            bool empty() const { return _procInfo.empty(); }
            unsigned int                 usbId() const { return _usbId; }
            unsigned int               usbBusN() const { return (_usbId >> 16) & 0xffff; }
            unsigned int              usbPortN() const { return (_usbId >>  8) & 0xff; }
            unsigned int               usbDevN() const { return  _usbId        & 0xff; }
            unsigned int               usbType() const;
            const Core::InstrumentId    &devId() const { return _devId; }
            const std::string        &procInfo() const { return _procInfo; }
            libusb_device           *linuxInfo() const; // RefCount on the libusb_device needs to be managed.

			unsigned int           getVendorId() const;
            unsigned int           getDeviceId() const;
            const struct libusb_device_descriptor &descriptor() const;
            void setLinuxInfo(libusb_device *d, const libusb_device_descriptor&); // Bumps the RefCount on the libusb_device.

        private:
            UsbID              _usbId;    // Bus:Port:Dev id extracted from procInfo;
            std::string        _procInfo; // Info from /proc/bus/usb/device
            Core::InstrumentId _devId;    // extracted from procInfo
            libusb_device *_linuxInfo;    // RefCount managed for the life of this object.
            struct libusb_device_descriptor _devInfo;
        };

        //--------------------------------------------------------
		class USB_Device {
        public:
            USB_Device(const std::string &name, USB_Port &expectedPort);
            virtual ~USB_Device();

            static USB_Device &getNullDevice();

            virtual bool isValid() const { return !_devInfo.empty(); }

            virtual const std::string         &getName() const { return _name; }
            virtual USB_Port            &getParentPort() const { return *_port; }
            virtual USB_DevInfo::UsbID        getUsbId() const { return _devInfo.usbId(); }
            virtual const Core::InstrumentId &getDevId() const { return _devInfo.devId(); }
            virtual const USB_DevInfo      &getDevInfo() const { return _devInfo; }

            virtual bool detectDevInfo(USB_Port::HostControl&, const USB_DevInfo&) {
                return false;  // Specialization needed to detect info from devInfo.
            }

        private:
            const std::string _name;
            USB_Port         *_port; // Never 0, either valid or null Port.
            USB_DevInfo    _devInfo; // Linux device info.

            // Disallow copies of any kind
            USB_Device(const USB_Device&);
            USB_Device &operator=(const USB_Device&);
        };
	}
}
