#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief SerialBusAccess implementation
    @ingroup ExternalBus */
#include <string>
#include <vector>
#include <iostream>
#include "termios.h"
#include "externalbus/BusAccess.h"
namespace LTXC {
    namespace ExtItf {
        class SerialInstanceController;
        /* Used to configure communication with a serial (RS232) or USB device. */
        class SerialBusAccess : public BusAccess {
        private:
            /** System-allocated file descriptor number. */
            int _fileDes;
            /** Termination string added to each write. Used by DataAccess. */
            std::string m_termination;
            /** Cache of old terminal settings to be restored when this object is deleted. */
            struct termios m_initialSettings;
            /** Timeout value for reads (in ms). Used by DataAccess. */
            int64_t m_timeout;
        public:
            /** Constructs an object to manage the settings of a serial port. */
            SerialBusAccess(SerialInstanceController &busInstance, const int fileDescriptor);
            ~SerialBusAccess();
            /** Returns once all pending data writes have completed. */ 
            void drain() const;
            /** Removes all pending reads and/or writes depending on the input flags for this serial device. */
            int flush(const int flags) const;
            /** Returns the cached write termination string for this serial device. */
            const std::string getTermination() const { return m_termination; }
            /** Returns the serial device to what they were before being changed by this BusAccess. */
            void restore();
            /** Returns the cached timeout value (in ms) for this serial device. */
            const int64_t getTimeout() const { return m_timeout; }
        private:
            /** Stores the initial serial settings for this device and then sets defaults. */
            void saveTerminalSettings();
            /** Writes the setting for the given configItem to the specified setting. */
            bool writeConfig(const configItem &, bool verify = true);
            /** Uses isValidItem() on each configuration setting in the passed-in BusConfigList
                to determine if all settings are valid. */
            bool isValid(const BusConfigList &);
            /** Determines if the passed in configItem represents a valid value for the corresponding setting. */
            bool isValidItem(const configItem &);
            /** SerialBusAccess has no assignment operator. */
            SerialBusAccess& operator=(const SerialBusAccess &) = delete;
            /** SerialBusAccess has no copy constructor. */
            SerialBusAccess (const SerialBusAccess&) = delete;
        };
    }
}
