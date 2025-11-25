#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include <string>
#include <vector>
#include <limits>
#include <memory>
namespace LTXC {
    namespace ExtItf {
        class BusInstanceController;
        typedef std::vector<std::string> InstanceNames;
        typedef std::vector<std::shared_ptr<BusInstanceController>> BusInstanceTable;
        struct configItem;
        /** Implemented as part of each distinct communication driver for ExternalBus.
         *  Is responsible for instantiating the correct number of
         *  BusInstanceControllers for the given interface type based on the
         *  available hardware.
        */
        class BusTypeController {
        protected:
            /** Must be implemented by all derived classes so they can be created by the SiloFactory. */
            BusTypeController(const std::string busTypeName) : _busType(busTypeName), _numInstances(0) , _instanceNames() {}
        public:
            virtual ~BusTypeController();
            /** Access to the single empty BusTypeController. */
            static BusTypeController &nullBusType();
            /** Must find and create the correct number of BusInstanceControllers for this type of interface. */
            virtual bool probe() = 0;
            /** Provides a table of all the BusInstanceControllers created by probe
                calls probe first if it hasn't already been done. */
            virtual void findInstances(BusInstanceTable &busInstances) = 0;
            /** Returns a designator unique to this bus type. */
            const std::string getName() const { return _busType; };
            /** Returns names of all already created BusInstanceControllers. */
            virtual const InstanceNames getNames() const = 0;
            /** Can be used to specify minimum allowed addresses based on the protocol. */
            virtual const int minAddress() const { return 0; }
            /** Can be used to specify maximum allowed addresses based on the protocol. */
            virtual const int maxAddress() const { return std::numeric_limits<int>::max(); }
            /** Verifies the passed-in address is valid for this interface type. */
            virtual bool isValidAddress(const int) const { return true; }
        protected:
            /** Keeps track of how many BusInstanceControllers have been created. */
            int _numInstances;
            /** All BusInstanceControllers created by this BusTypeController. */
            BusInstanceTable _busInstances;
            /** Name unique to this interface type. */
            const std::string _busType;
            /** Collection of names of all already created BusInstances. */
            InstanceNames _instanceNames;
        private:
            /** BusTypeController cannot be copy-constructed. */
            BusTypeController(const BusTypeController&) = delete;
            /** BusTypeController has no assignment operator. */
            BusTypeController &operator=(const BusTypeController&) = delete;
        };
    }
}
