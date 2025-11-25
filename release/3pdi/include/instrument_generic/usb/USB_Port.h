/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    

/*
Acknowledgments: Initial development by W.Fritzsche
*/

#pragma once

#include <string>
#include <vector>

namespace LTXC
{
	namespace Core {

		class InstrumentInfo;
		class USB_Device;
		class USB_DevInfo;

        //--------------------------------------------------------
        //--------------------------------------------------------
        class USB_Port {
        public:
            typedef std::vector<USB_Device*> DeviceList;
            typedef std::vector<const USB_DevInfo*> DevInfoList;
            //---------------------------------------------------
            class HostControl {
                const std::string _name;
                const Core::InstrumentInfo *_instrInfo;
            protected: // Only instanciable by subclass implementers.
                HostControl(const std::string &name, const Core::InstrumentInfo *iInfo=0);
                void attachDevice(USB_Device&);
                void clearPorts();
                enum { Max_Port_ID = 16 };
            public:
                virtual ~HostControl();

                static HostControl &getNullHost();

                const std::string &getName() const { return _name;  }
                USB_Port &getPortByName(const std::string &) const; // Returns null port if id is not valid.

                void updateInstrInfo(const Core::InstrumentInfo&);
                const InstrumentInfo &getInstrInfo() const;
                bool                  hasInstrInfo() const;

                virtual void scanForDevices() = 0; // Force implementation by subclass.
                virtual void registerDevice(USB_Device &expectedDev)= 0;

                virtual int             getNumPorts() const { return 0; }
                virtual USB_Port &getPortByIndex(int) const { return getNullPort(); }

                virtual DevInfoList getAttachedDevs(int portId) const;

            private: // Disallow copies of any kind.
                HostControl(const HostControl&);
                HostControl &operator=(const HostControl&);
            };
            //---------------------------------------------------
            USB_Port(HostControl &p, int id, const std::string &name=""); // Self registers to host on creation.
            virtual ~USB_Port();

            static USB_Port &getNullPort();

            int                   getId() const { return _id; }
            const std::string  &getName() const { return _name; }
            HostControl        &getHost() const { return _parent; }
            bool                isEmpty() const { return _devList.empty(); }

            // Config based USB_Devices
            const DeviceList getDevices() const { return _devList; }

            // Complete list of attached devices, can be somewhat dynamic based on user plugin/removal.
            DevInfoList attachedDevices() const; // Devices on this port.

        private:
            const std::string _name; // A self created name is provided by default.
            int _id;
            HostControl &_parent;
            DeviceList   _devList;

            // Disallow copies of any kind
            USB_Port(const USB_Port&);
            USB_Port &operator=(const USB_Port&);
        };
            
        //--------------------------------------------------------
	}
}
