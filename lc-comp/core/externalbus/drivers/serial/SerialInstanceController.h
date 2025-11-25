#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief SerialInstanceController implementation
    @ingroup ExternalBus */
#include "externalbus/BusInstanceController.h"
#include "externalbus/ExternalInstrument.h"
#include "SerialDataAccess.h"
#include "SerialBusAccess.h"
#include <memory>
namespace LTXC {
    namespace ExtItf {
        struct configItem;
        class SerialBusTypeController;
        class SerialBusAccess;
        class SerialDataAccess;
        class ExternalInstrument;
        class InstrumentIdQuery;
        /** Represents one serial instance (one RS232 or one USB port for example) */
        class SerialInstanceController : public BusInstanceController {
        private:
            /** OS provided file descriptor number for this serial device. */
            const int _fileDes;
        public:
            /** Constructs a SerialInstanceController.
                  - busType is the single SerialBusTypeController.
                  - instanceName is used by ExternalBus to identify
                    this instance.
                  - devName is based on the file system naming convention.
                  - fileDescriptor is the OS provided file descriptor for this serial device. */
            SerialInstanceController( SerialBusTypeController &busType
                                   , const std::string &instanceName
                                   , const std::string &devName
                                   , const int fileDescriptor);
            virtual ~SerialInstanceController() {};
            /** Looks for a device connected to this serial port that responds to the query of
                extId with it's expected response. If one is found an ExternalInstrument is created;
                otherwise a reference to the null ExternalInstrument is returned. */
            ExternalInstrument &findInstr(const BusInfo &busInfo, const InstrumentIdQuery &extId);
            /** Returns the OS provided file descriptor for this serial port. */
            const int getFileDes() const { return _fileDes; }
        private:
            /** Tries to query and identify a serial device. Sends HP meter specific commands
                necessary to clear the meter and bring up it's communications. Returns a valid
                ExternalInstrument if a serial device responded correctly to the InstrumentIdQuery;
                returns a refernce to the null ExternalInstrument otherwise. */
            ExternalInstrument &resetAndQueryMeters(SerialBusAccess &busAccess, SerialDataAccess &dataAccess, const InstrumentIdQuery &extId, bool isRs232);
            /** Constructs and returns a unique name based on the passed in string and \ref _fileDes. */
            const std::string getName(const std::string &) const;
            typedef std::vector<std::unique_ptr<SerialBusAccess>> BusAccesses;
            BusAccesses _busAccesses;
            typedef std::vector<std::unique_ptr<SerialDataAccess>> DataAccesses;
            DataAccesses _dataAccesses;
            typedef std::vector<std::unique_ptr<ExternalInstrument>> Instruments;
            Instruments _instruments;
            /** SerialInstanceController does not have an assignment operator. */
            SerialInstanceController& operator=(const SerialInstanceController &) = delete;
            /** SerialInstanceController does not have a copy constructor. */
            SerialInstanceController (const SerialInstanceController &) = delete;
        };
    }
}
