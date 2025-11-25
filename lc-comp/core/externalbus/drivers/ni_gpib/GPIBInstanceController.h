#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief GPIBInstanceController implementation
    @ingroup ExternalBus */
#include "externalbus/BusInstanceController.h"
#include "externalbus/ExternalInstrument.h"
#include "GPIBDataAccess.h"
#include "GPIBBusAccess.h"
#include <memory>
namespace LTXC {
    namespace ExtItf {
        struct configItem;
        class GPIBBusTypeController;
        class ExternalInstrument;
        class InstrumentIdQuery;
        /** Represents one NI-GPIB card. Created by GPIBBusTypeController.*/
        class GPIBInstanceController : public BusInstanceController {
        public:
            /** Constructs a GPIBInstanceController which manages one NI GPIB card.
             *   - instanceName is GPIB#, like GPIB0.
             *   - devName is GPIB.
             *   - boardID is the NI board handle.
             *   - boardIndex is the index of the GPIB card itself (likely 0). */
            GPIBInstanceController( GPIBBusTypeController &busType
                                     , const std::string &instanceName
                                     , const std::string devName
                                     , const int boardID
                                     , const int boardIndex);
            virtual ~GPIBInstanceController() {};
            /** Determines if there is a device on this card that is listening
             *  at the address in busInfo's busId field. If there is a device 
             *  that responds to the query of extId with the expected response a 
             *  new instrument is created. Otherwise a reference to the null 
             *  instrument is returned.
             */
            ExternalInstrument &findInstr(const BusInfo &busInfo, const InstrumentIdQuery &extId);
            /** Returns this card's NI handle. */
            const int getBoardID() const { return _boardID; }

        private:
            /** NI specified board number. */
            const int _boardID;
            /** Board index in system (likely 0 or 1 on a two card system). */
            const int _boardIndex;
            typedef std::vector<int> Addresses;
            /** Addresses devices have been found on that are in use by instruments. */
            Addresses _usedAddresses;
            typedef std::vector<std::unique_ptr<GPIBBusAccess>> BusAccessUniquePtrs;
            BusAccessUniquePtrs _busAccesses;
            typedef std::vector<std::unique_ptr<GPIBDataAccess>> DataAccessUniquePtrs;
            DataAccessUniquePtrs _dataAccesses;
            typedef std::vector<std::unique_ptr<ExternalInstrument>> ExtInstrumentUniquePtrs;
            ExtInstrumentUniquePtrs _instruments;
            /** GPIBInstanceController has no assignment operator */
            GPIBInstanceController& operator=(const GPIBInstanceController &) = delete;
            /** GPIBInstanceController has no copy constructor. */
            GPIBInstanceController (const GPIBInstanceController &) = delete;
        };
    }
}
