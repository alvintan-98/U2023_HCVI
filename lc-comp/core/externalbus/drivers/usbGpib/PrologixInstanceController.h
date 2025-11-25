#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief PrologixInstanceController implementation
    @ingroup ExternalBus */

#include "externalbus/BusInstanceController.h"
#include "PrologixDataAccess.h"
#include <pthread.h>
#include <memory>
namespace LTXC {
    namespace ExtItf {
        struct configItem;
        class PrologixBusTypeController;
        class InstrumentIdQuery;
        /** Represents one prologix adapter (USB-to-GPIB for example).
            Could have multiple GPIB devices connected. */
        class PrologixInstanceController : public BusInstanceController {
        public:
            /** Constructs a PrologixInstanceController.
                This is associated with a single Prologix adapter. */
            PrologixInstanceController( PrologixBusTypeController &busType
                                     , const std::string &instanceName
                                     , const std::string &devName
                                     , int fileDes
                                     , const std::string &fullName);
            virtual ~PrologixInstanceController();
            /** Looks for a GPIB instrument attached to this adapter that responds to the
                query of extId with it's expected response.
                If a device is found a PrologixBusAccess and PrologixDataAccess are created
                for a new ExternalInstrument. One instance controller can be used by
                multiple GPIB devices on the same Prologix adapter. */
            ExternalInstrument &findInstr(const BusInfo &busInfo, const InstrumentIdQuery &extId);
            /** Returns the file descriptor for the corresponding adapter. */
            int getFileDes() { return _fileDes; }
            /** Returns the semaphore for this particular Prologix adapter.
                Only one device can be used on the same adapter at the same time. */
            Semaphore &getSemaphore() { return *_sem; };
            /** Returns a unique ID number for one PrologixBusAccess. */
            static int getNumber();
        private:
            /** File descriptor for this Prologix adapter. */
            int _fileDes;
            /** Semaphore for this particular adapter. */
            Semaphore *_sem;
            /** Name unique to this adapter's /dev entry in the filesystem for construction
                of a Semaphore. */
            const std::string _semaphoreName;
            typedef std::vector<std::unique_ptr<PrologixBusAccess>> BusAccesses;
            BusAccesses _busAccesses;
            typedef std::vector<std::unique_ptr<PrologixDataAccess>> DataAccesses;
            DataAccesses _dataAccesses;
            typedef std::vector<std::unique_ptr<ExternalInstrument>> Instruments;
            Instruments _instruments;
            /** PrologixInstanceController cannot be assigned. */
            PrologixInstanceController& operator=(const PrologixInstanceController &) = delete;
            /** PrologixInstanceController cannot be copy constructed. */
            PrologixInstanceController (const PrologixInstanceController &) = delete;
        };
    }
}
