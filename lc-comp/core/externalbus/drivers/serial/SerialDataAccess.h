#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief SerialDataAccess implementation
    @ingroup ExternalBus */
#include "externalbus/DataAccess.h"
#include <string>
#include <vector>
namespace LTXC {
    namespace ExtItf {
        class SerialInstanceController;
        class SerialBusAccess;
        /** Used to read from or write to an individual RS232 or USB connected device. */
        class SerialDataAccess : public DataAccess {
        public:
            /** Constructs a SerialDataAccess corresponding to the serial port represented by busInstance
             *  whose settings are managed by managed by busAccess.
             */
            SerialDataAccess(SerialInstanceController &busInstance, SerialBusAccess &busAccess);
            /** Returns data read from a serial device using read(int32_t). */
            const std::string read(const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper()) const;
            /** Uses serial reads to get data from a device waiting at
             *  most timeout milliseconds for data to be available.
             */
            std::string read(int32_t timeout);
            /** Writes data to this serial device. */
            bool write(const std::string& data, const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper());
            /** Returns 0 if there was nothing to read and a non-zero value if there was. */
            int poll(char pollType, bool timeout = false, const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper());
            /** Returns the last-cached error and then clears the cached error. */
            unsigned int getError() { unsigned int oldError(_lastError); _lastError = 0; return oldError; }
        private:
            /** Writes data to the underlying serial device.
                Returns the number of bytes succesfully written. */
            size_t doWrite(const std::string data);
            /** Attempts to read from the underlying serial device within the passed-in timeout value (in ms).
                Returns true if data was successfully read and put in buffer, and false otherwise. */
            bool devRead(std::string & buffer, const int32_t timeout) const;
            /** Uses doWrite to write buffer to the underlying serial device.
                Returns true if the number of bytes written is the same as the
                number of bytes in buffer and false otherwise. */
            /** File descriptor for this serial device. */
            int _fileDes;
            /** Cached error value from the last operation.
                Cleared by getError(). */
            mutable unsigned int _lastError;
            /** SerialDataAccess has no assignment operator. */
            SerialDataAccess& operator=(const SerialDataAccess &) = delete;
            /** SerialDataAccess has no copy constructor. */
            SerialDataAccess (const SerialDataAccess &) = delete;
        };
    }
}
