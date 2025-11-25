#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/* Represents one NI-GPIB card (simulated). */
#include "externalbus/BusInstanceController.h"
#include <memory>
namespace LTXC {
    namespace ExtItf {
        struct configItem;
        class GPIBBusTypeController;
        class ExternalInstrument;
        class InstrumentIdQuery;
        class GPIBDataAccess;
        class GPIBBusAccess;
        class GPIBInstanceController : public BusInstanceController {
        private: // all must be set in constructor
            const int _boardID;
        public:
            GPIBInstanceController( GPIBBusTypeController &busType
                                     , const std::string instanceName
                                     , const std::string devName
                                     , const int boardID);
            virtual ~GPIBInstanceController();
            ExternalInstrument &findInstr(const BusInfo &busInfo, const InstrumentIdQuery &extId);
            const int getBoardID() const { return _boardID; }

        private:
            bool _inUse;
            typedef std::vector<std::unique_ptr<GPIBBusAccess>> BusAccessTable;
            BusAccessTable _busAccesses;
            typedef std::vector<std::unique_ptr<GPIBDataAccess>> DataAccessTable;
            DataAccessTable _dataAccesses;
            typedef std::vector<std::unique_ptr<ExternalInstrument>> InstrumentTable;
            InstrumentTable _instruments;
            // no copies allowed
            GPIBInstanceController& operator=(const GPIBInstanceController &) = delete;
            GPIBInstanceController (const GPIBInstanceController &) = delete;
        };
    }
}
