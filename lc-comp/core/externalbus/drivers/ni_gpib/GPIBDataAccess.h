#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief GPIBDataAccess implementation
    @ingroup ExternalBus */
#include "externalbus/DataAccess.h"
#include <string>
#include "gpib_wrapper.h"
namespace LTXC {
    namespace ExtItf {
        class GPIBInstanceController;
        class GPIBBusAccess;
        /** Object used to read from and write to a GPIB connected device. */
        class GPIBDataAccess : public DataAccess {
        public:
            /** Creates a DataAccess object for use with the device associated with
             *  busInstance and busAccess with device number devHandle. */
            GPIBDataAccess(GPIBInstanceController &busInstance, GPIBBusAccess &busAccess, const int devHandle);
            virtual ~GPIBDataAccess();
            /** Reads from the current device handle using ibrd
             *  after locking the mutex owned by the busAccess
             *  and updating the hardware configuration. */
            const std::string read(const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper()) const;
            /** Writes data to the current device handle using ibwrt
             *  after locking the mutex owned by the busAccess
             *  and updating the hardware configuration. */
            bool write(const std::string& data, const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper());
            /** Locks the mutex and updates the hardware configuration.
             *   - If pollType is 'r' performs an ibwait on RQS.
             *   - If pollType is 'w' performs an ibwait on SRQI.
             *   - If timeout is true also waits on TIMO.
             *   - If pollType is 'd' or the RQS or SRQI bit is set in ibsta
             *     an ibrsp is performed and the result is returned.
             *     Otherwise 0 is returned.
             */
            int poll(char pollType, bool timeout = false, const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper());
            /** Does nothing. This is not supported at this time. */
            void trigger() const;
            /** Returns the last cached iberr for this object.
             *  Every call clears this so it will only 
             *  report an error if the last DataAccess operation
             *  had an error. Also clears the cached error.
             */
            unsigned int getError();
            /** Similar to getError(), except it returns the ibcnt value for the last DataAccess operation.
             *  This will be 0 if the last operation failed.
             */
            unsigned int getCount() const { return _lastCount; }
            /** Returns true if status has the error bit set; false otherwise. */
            static bool isError(const unsigned int status) { return (status & GPIB_ERR) == GPIB_ERR; }
            /** Returns true if status has the END bit set; false otherwise. */
            static unsigned int isEnd(const unsigned int status) { return (status & END); }
            /** Returns true if status has the complete bit set; false otherwise. */
            static unsigned int isCmpl(const unsigned int status) { return (status & CMPL); }
        private:
            /** Used by read(). This performs the ibrd calls and fills in result 
             *  with the response. Returns true if the read was successful;
             *  otherwise returns false.
             */
            bool devRead(std::string & result) const;
            /** Used by serialPoll(). Returns 0 or the result of ibrsp.
             *  See serialPoll() for details.
             */
            int serialPoll(const char type, bool timeout);
            /** Number for the GPIB board (not the device-specific handle). */
            int _boardID;
            /** Device-specific handle used for ibrd, ibwrt, and ibrsp. */
            const int _devHandle;
            /** Cached error value returned and subsequently cleared by getError(). */
            mutable unsigned int _lastError;
            /** Cached count value returned by getCount(). */
            mutable unsigned int _lastCount;
            /** GPIBDataAccess has no assignment operator. */
            GPIBDataAccess& operator=(const GPIBDataAccess &) = delete;
            /** GPIBDataAccess has no copy constructor. */
            GPIBDataAccess (const GPIBDataAccess &) = delete;
        };
    }
}
