#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief BusAccess base class
    @ingroup ExternalBus */
#include <string>
#include <iostream>
#include "BusConfigList.h"
#include "SemaphoreHelper.h"
namespace LTXC {
    namespace ExtItf {
        class BusInstanceController;
        /**    Used to configure a physical interface for the ExternalInstrument associated with this BusAccess.
               Also verifies a passed-in configuration is valid before attempting to write it to hardware.
               New type drivers must implement their own derived BusAccess.
        */
        class BusAccess {
        public:
            virtual ~BusAccess() {}
            /** Modifies the underlying BusInstance's config cache. 
                Should be a list accessed by getBusConfigList() and modified for the current equipment and/or interface */
            virtual void setBusConfig(const BusConfigList&);
            /** Modifies a specific configuration option in the BusInstance's cache */
            virtual void updateConfigItem(const configItem&) {}
            /** Returns this BusAccess's configuration cache, which can then be modified and subsequently set using setBusConfig() */
            virtual BusConfigList getBusConfigList() const { return _configCache; }
            /** Non-const version of getBusConfigList() const. */
            BusConfigList getBusConfigList() { return _configCache; }
            /** Uses the derived BusAccess's class writeConfig() to update h/w.
                Also sends updated cache info to the underlying BusInstance. */
            virtual bool updateHwConfig(bool force = false, bool verify = true);
            /** Returns the type of the current BusInstance. */
            const std::string &getType() const;
            /** Optionally implemented by derived classes.
                Meant to explicitly complete all pending read and write operations on the bus. */
            virtual void drain() const;
            /** Optionally implemented by derived classes.
                Meant to get current status of the bus.
                This could indicate the success of the last operation performed */
            virtual unsigned int threadStatus() const;
            /** Returns a reference to the single unused BusAccess when an empty BusAccess is required */
            static BusAccess &getNullBusAccess();
            /** Optionally implemented by derived classes.
                If implemented this will return an object to be kept on the stack for the duration of a bus operation.
                For example, if a device is being queried and thread-safe locking of the interface is required this could
                be used to ensure no other instrument tries to use the same interface until both the write and read operations
                have completed and the SemaphoreHelper has gone out of scope.
                If no other implementation is provided by the bus type driver an empty object is returned.        
            */
            virtual SemaphoreHelper getSemaphoreHelper() { return SemaphoreHelper::getNullSemaphoreHelper(); }
        protected:
            /** Constructor that must be implemented by type drivers.
                Ties this BusAccess to the passed-in BusInstance.
                A BusAccess should be created for each detected instance of a given interface */
            BusAccess(BusInstanceController &busInstance, BusConfigList config = BusConfigList());
            /** Returns a reference to the BusInstanceController that owns this BusAccess */
            BusInstanceController &getBusInstance() { return _busInstance; }
            /** Contains the configuration list for this BusAccess.
                Could be different from the configuration last written to the hardware.
                This configuration will be written to the hardware before any operation is performed using this BusAccess.
            */
            BusConfigList _configCache;
        private:
            /** Reference to the BusInstanceController that created this BusAccess */
            BusInstanceController &_busInstance;
            /** For debug purposes only.
                A type-specific driver can implement this to display configuration options relevant to it's interface type.
            */
            virtual void displayConfig(bool sort, BusConfigList configList, std::ostream &outStr = std::cout) {}
            /** Must be implemented by each type-specific driver.
                This will write the passed in configuration option to the underlying hardware
            */
            virtual bool writeConfig(const configItem &, bool verify = true) = 0;
            /** Must be implemented by type-specific drivers.
                Should verify the passed in setting is relevant to the derived BusAccess interface.
                Must also verify the passed in value is appropriate for that setting.
            */
            virtual bool isValid(const BusConfigList &) = 0;
            /** Compares this BusAccess's configuration to the passed in configuration */
            virtual bool checkConfig(const BusConfigList &otherConf);
            /** BusAccess has no assignment operator. */
            BusAccess& operator=(const BusAccess &) = delete;
            /** BusAccess has no copy constructor. */
            BusAccess (const BusAccess&) = delete;
        };
    }
}
