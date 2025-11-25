#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*  This computer program includes Confidential, Proprietary Information   *
*  and is a trade secret of Credence.  All use, disclosure, and/or        *
*  reproduction is prohibited unless authorized in writing by an officer  *
*  of Ltx-Credence.  All Rights Reserved.                                 *
* \***********************************************************************/
/* finds RS232 connected devices and create a SerialInstanceController for each */
#include <libusb-1.0/libusb.h>
#include "externalbus/BusTypeController.h"
#include <map>
#include <memory>
namespace LTXC {
    namespace ExtItf {
        class SerialInstanceController;
        /** Used to look for and create SerialInstanceControllers
            for each attached serial device. */
        class SerialBusTypeController : public BusTypeController {
        public:
            /** Uses probe() to look for serial devices. */
            SerialBusTypeController();
            virtual ~SerialBusTypeController();
            /** Fills in busInstances with all
                SerialInstanceControllers found by probe(). */
            void findInstances(BusInstanceTable &busInstances);
            /** Uses findAllPorts to look for USB and serial attached devices. */
            bool probe();
            typedef std::vector<std::string> TypeNames;
            /** Returns a list of all supported interface types. */
            const TypeNames getNames() const;
            /** Returns lowest possible file descriptor number for validation purposes. */
            const int minAddress() const;
            /** Returns the highes allowed file descriptor for validation purposes. */
            const int maxAddress() const;
            /** Returns true if address is within the range of minAddress() and maxAddress(). */
            bool isValidAddress(const int address) const;
        private:
            /** probe() only needs to run once so this must be checked before calling probe().
                Also, this must be set once probing is done. */
            bool _probeDone;
            std::vector<int> _usedFileDescriptors;
	    libusb_context *_usbContext; // Use local context to avod issues with other code

            /** Calls findAllSerialPorts() and findAllUSBTmcSerialPorts
                and fills in the passed-in vectors with all found devices. */
            void findAllPorts(std::vector<int> &, std::vector<int> &);
            /** Looks for RS232 devices and fills in fileDescriptors with their file descriptors. */
            void findAllSerialPorts(std::vector<int> &fileDescriptors);
            /** Looks for USB devices and fills in fileDescriptors with their file descriptors. */
            void findAllUSBTmcSerialPorts(std::vector<int> &fileDescriptors);
            /** Creates a SerialInstanceController for the device with the given fileDescriptor. */
            void addCard(const int fileDescriptor, const std::string& type);
            /**  Mapping of all instance names to their SerialInstanceControllers. */
            typedef std::map<std::string, std::shared_ptr<SerialInstanceController>> InstanceTable;
            InstanceTable _instanceTable;
        
            /** SerialBusTypeController cannot be copy constructed. */
            SerialBusTypeController(const SerialBusTypeController&) = delete;
            /** SerialBusTypeController has no assignment operator. */
            SerialBusTypeController &operator=(const SerialBusTypeController&) = delete;
        };
    }
}
