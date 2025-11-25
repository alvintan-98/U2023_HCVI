#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
 *  @brief PrologixDataAccess implementation
 *  @ingroup ExternalBus */
#include "externalbus/DataAccess.h"
#include <string>
#include <iostream>
#include <fstream>
namespace LTXC {
    namespace ExtItf {
        class PrologixInstanceController;
        class PrologixBusAccess;
        /** Object used to read from and write to a GPIB device connected via a Prologix adapter. */
        class PrologixDataAccess : public DataAccess {
        public:
            /** Constructs a PrologixDataAccess for the corresponding busInstance and busAccess. */
            PrologixDataAccess(PrologixInstanceController &busInstance, PrologixBusAccess &busAccess);
            /** Uses PrologixBusAccess's readSerial(). Returns the data read in a string.
                Can be passed in a SemaphoreHelper object that is held by the
                calling code for multiple reads or writes. */
            const std::string read(const SemaphoreHelper & semHelper = SemaphoreHelper::getNullSemaphoreHelper()) const;
            /** Uses PrologixBusAccess's writeSerial to send data to the device attached to the Prologix adapter.
                Can be passed in a SemaphoreHelper object that is held by the
                calling code for multiple reads or writes. */
            bool write(const std::string&, const SemaphoreHelper & semHelper = SemaphoreHelper::getNullSemaphoreHelper());
            /** Uses serialPoll() to perform a serial poll of the type specified by pollType.
                See serialPoll() for a description of the different pollType and timeout options.
                Can be passed in a SemaphoreHelper object that is held by the
                calling code for multiple reads or writes. */
            int poll(char pollType, bool timeout = false, const SemaphoreHelper & semHelper = SemaphoreHelper::getNullSemaphoreHelper());
            /** Returns the cached last encountered error and then clears the cached last error. */
            unsigned int getError() { unsigned int oldError(_lastError); _lastError = 0; return oldError; }
            /** Sends a trigger to the GPIB device. */
            void trigger() const;
        private:
            /** Performs a serial poll on the GPIB device.
                Based on type, different types of serial polls will be used:
                    - If waitForSRQ is true and type is 'r' execution will wait until the SRQ bit is set. 
                    - If type is 'd' or waitForSRQ is false execution will not wait on the SRQ bit being set. */
            int serialPoll(char type, bool waitForSRQ, const PrologixBusAccess &busAccess);
            /** Re-addresses the device. */
            void readdr() const;
            /** File descriptor for the adapter serial device. */
            int _fileDes;
            /** Cached last error. */
            unsigned int _lastError;
            /** Name of the corresponding PrologixInstanceController. */
            std::string _name;
            /** PrologixDataAccess cannot be assigned. */
            PrologixDataAccess& operator=(const PrologixDataAccess &) = delete;
            /** PrologixDataAccess cannot be copy constructed. */
            PrologixDataAccess (const PrologixDataAccess &) = delete;                        
        };
    }
}
