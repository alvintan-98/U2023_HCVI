#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief ExternalBusInterface class
    @ingroup ExternalBus */
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>

#include "BusInstrumentInfo.h"

namespace LTXC {
    /** ExtItf is for communicating with external devices like multi-meters.
        It can be extended to support different communication interfaces.
    */
    namespace ExtItf {
        class BusInfo;
        class BusInstanceController;
        class ExternalInstrument;
        class BusTypeController;
        class InstrumentIdQuery;
        class BusInstrumentInfo;
        typedef std::vector<std::shared_ptr<BusInstanceController>> BusInstanceTable;
        typedef std::unordered_map<const BusInstrumentInfo, const ExternalInstrument *> ExternalInstrumentTable;
        typedef std::vector<std::string> ControllerNames;
        typedef std::vector<std::string> InstanceNames;
        typedef std::vector<std::string> TypeNames;
        /** ExternalBusInfterface maintains tables of installed instruments, interfaces, etc.
            probe loads all drivers in the ExternalBus plugin path and has each driver create
            one InstanceController per physical adapter.
            This is a singleton class; each process can only load plugins from one directory. */
        class ExternalBusInterface {
        private:
            typedef std::vector<std::unique_ptr<BusTypeController>> BusControllerTable;
            /** Instantiates the singleton.
                Tries to look in the specified path (or the default one if path is empty) for all plugins. */
            void initialize(const std::string & path = "");
            /** ExternalBusInterface can only be constructed by initialize. */
            ExternalBusInterface(const std::string & path = "");
            /** Collection of all bus type controller plugins found at initialization time. */
            BusControllerTable& getControllerTable();
            
        public:
            /** Returns singleton, performing initialization if it hasn't happened already */
            static ExternalBusInterface& getInstance(const std::string & path = "");
            /** Looks for a bus instance controller of the specified type that can find the instrument
                with the given busId that responds appropriately to the InstrumentIdQuery. */
            const ExternalInstrument &probeInstr(const BusInfo busInfo, const InstrumentIdQuery &extId);
            /** Looks for and returns the BusTypeController of the given type */
            const BusTypeController &getController(const std::string &type);
            /** Returns a collection of the names of all BusTypeController plugins.
                If showOnlyAvailable is true only the bus types that have found
                one or more instance controllers are returned. */
            const ControllerNames &getControllerNames(bool showOnlyAvailable = false);
            ~ExternalBusInterface();
        private:
            /** Collection of all BusTypeController plugins found. */
            BusControllerTable _controllerTypeTable;
            /** Collection of all BusInstanceControllers created by all loaded BusTypeControllers. */
            BusInstanceTable _instanceTable;
            /** Collection of all ExternalInstruments already created. */
            ExternalInstrumentTable _detectedInstruments;
            /** Collection of the names of all BusTypeController plugins. */
            ControllerNames _controllerTypeNames;
            /** Collection of the names of all BusTypeController plugins
                that have found one or more instances of their type. */
            ControllerNames _availableControllerTypeNames;
            /** ExternalBusInterface has no assignment operator. */            
            ExternalBusInterface& operator=(ExternalBusInterface const&) = delete;
            /** ExternalBusInterface cannot be copy-constructed. */
            ExternalBusInterface (ExternalBusInterface const&) = delete;
        };
    }
}
