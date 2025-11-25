#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief BusInstanceController
    @ingroup ExternalBus */

#include <string>
#include "cosmlib/thread_support/Mutex.h"
#include "BusConfigList.h"
namespace LTXC {
    namespace ExtItf {
        class BusTypeController;
        class ExternalInstrument;
        struct BusInfo;
        class InstrumentIdQuery;
        /** A BusInstanceController represents one physical interface.
            This could be a GPIB card (with any number of GPIB devices connected)
            or a Prologix USB-GPIB adapter for example.
        */
        class BusInstanceController {
        public:
            virtual ~BusInstanceController() {};
            /** Returns a reference to the one empty BusInstanceController. */
            static BusInstanceController &getNullBusInstance();
            /** Looks for an instrument matching busInfo that responds
                appropriately to extId.
                Must be implemented by alll BusInstanceController derived classes. */
            virtual ExternalInstrument &findInstr(const BusInfo &busInfo, const InstrumentIdQuery &extId) = 0;
            /** Used by the BusAccess to update the BusInstanceController's cached configuration
                after an update to the hardware. */
            void setConfigList(const BusConfigList&);
            /** Returns a copy of the configuration most recently written to the hardware. */
            BusConfigList getConfigList() const { return _lastWrittenConfig; }
            /** Access to the BusTypeController that created this BusInstanceController. */
            const BusTypeController &getBusType() const { return _busTypeController; }
            /** Returns a type-specific instance designator, like "gpib0" for the first NI-GPIB card. */
            const std::string &getDevName() const { return _devNameCopy; }
            /** Returns a designator unique to this BusInstanceController
                named based on the bus type name and instance number.
            */
            const std::string &getInstanceName() const { return _instanceName; }
            /** Returns mutex to be locked for cross-thread exclusive access to this BusInstance. */
            Cosmos::Mutex& getMutex() { return _mutex; }
            /** A const version of getMutex(). */
            const Cosmos::Mutex& getMutex() const { return _mutex; }
            /** Indicates if this BusInstance is already in use by a previously constructed ExternalInstrument. */
            bool isClaimed() const { return _isClaimed; }
        protected:
            /** Constructor that must be implemented by all BusInstanceController types */
            BusInstanceController( BusTypeController &busType, const std::string instanceName, const std::string devName);
            /** Type-specific instance designator */
            std::string _devNameCopy;
            /** Instance designator, like TYPE_NAME_0. */
            const std::string _instanceName;
            /** Methods emit diagnostic information to the console if this is set. */
            bool _debug;
            /** Indicates if an ExternalInstrument is actually using this BusInstance. */
            bool _inUse;
        private:
            /** Type-specific controller that created this BusInstanceController. */
            BusTypeController &_busTypeController;
            /** Configuration last written to the underlying physical interface. */
            BusConfigList _lastWrittenConfig;
            /** Mutex for cross-thread exclusive access. */
            Cosmos::Mutex _mutex;
            /** Is this BusInstance already used by an ExternalInstrument? */
            bool _isClaimed;
            /** BusInstanceController has no assignment operator. */
            BusInstanceController& operator=(const BusInstanceController &) = delete;
            /** BusInstanceController has no copy constructor. */
            BusInstanceController (const BusInstanceController &) = delete;
        };
    }
}
