#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/* Represents one serial instance (simulates one RS232 or one USB port) */
#include "externalbus/BusInstanceController.h"
#include "RS232DataAccess.h"
#include <memory>
namespace LTXC {
    namespace ExtItf {
        struct configItem;
        class RS232BusTypeController;
        class ExternalInstrument;
        class InstrumentIdQuery;
        class RS232InstanceController : public BusInstanceController {
        private: // all must be set in constructor
            const int _fileDes;
        public:
            RS232InstanceController( RS232BusTypeController &busType
                                   , const std::string &instanceName
                                   , const std::string &devName
                                   , const int fileDescriptor);
            virtual ~RS232InstanceController();
            ExternalInstrument &findInstr(const BusInfo &busInfo, const InstrumentIdQuery &extId);
            const int getFileDes() const { return _fileDes; }

        private:
            bool _inUse;
            typedef std::vector<std::unique_ptr<RS232BusAccess>> BusAccessTable;
            BusAccessTable _busAccesses;
            typedef std::vector<std::unique_ptr<RS232DataAccess>> DataAccessTable;
            DataAccessTable _dataAccesses;
            typedef std::vector<std::unique_ptr<ExternalInstrument>> InstrumentTable;
            InstrumentTable _instruments;
            // no copies allowed
            RS232InstanceController& operator=(const RS232InstanceController &) = delete;
            RS232InstanceController (const RS232InstanceController &) = delete;
        };
    }
}
