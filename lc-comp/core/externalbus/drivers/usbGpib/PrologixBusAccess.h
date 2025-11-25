#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
 *  @brief PrologixBusAccess implementation
 *  @ingroup ExternalBus */
#include <string>
#include <vector>
#include <iostream>
#include <ostream>
#include "externalbus/BusAccess.h"
namespace LTXC {
    namespace ExtItf {
        class PrologixInstanceController;
        /* Object used to configure a GPIB device connected to a Prologix USB-GPIB adapter. */
        class PrologixBusAccess : public BusAccess {
        public:
            /** Creates a PrologixBusAccess for the given busInstance with unique ID number. */
            PrologixBusAccess(PrologixInstanceController &busInstance, int number);
            ~PrologixBusAccess();
            /** Does a serial read of the adapter, returning the data read. Will wait at least
                timeout_ms ms for data to be available. */
            std::string readSerial(const int timeout_ms = 100) const;
            /** Writes data to ther adpater.
                Returns true if the write operation did not produce an error. */
            bool writeSerial(const std::string & data) const;
            /** Sets the cached address to addr. 
                Returns true if the address is valid and was set, false otherwise. */
            bool setGPIBAddress(const int addr);
            /** Returns the cached GPIB address. */
            const int getGPIBAddress() const;
            /** Ensures any pending writes are sent to the adapter. */
            void drain() const;
            /** Asserts the IFC signal and makes the adapter the Controller-In-Charge (CIC). */
            void interfaceClear() const;
            /** Reverts the adapter and the serial settings back to the state they were in
                when this BusAccess was constructed. */
            void reset();
            /** Returns true if this device is set to be readdressed on each operation. */
            const bool getReaddr() const { return m_readdr; }
            /** Returns the minimum amount of time (in ms) to wait for a response to a serial poll. */
            const int getSpollTmo() const { return m_spoll_tmo; }
            /** Performs an IFC if fullClear is true, otherwise sends an SDC to the associated device. */
            void deviceClear(bool fullClear);
            /** Returns the cached termination string for writes. */
            const std::string &getTermString() const { return m_termString; }
            /** Returns the unique ID specific to the associated PrologixInstanceController. */
            int getUniqueId() { return _number; }
            /** Outputs diagnostic information for debugging purposes only to ostr. */
            void configDump(std::ostream& ostr);
            /** Returns the timeout value (in ms) for regular reads. */
            int getReadTmo() const;
            /** Returns a SemaphoreHelper object to be held by the client
                code in the case of multiple reads and writes. */
            SemaphoreHelper getSemaphoreHelper();
        private:
            struct cachedPrologixSettings {
                std::string robotIdString;
                std::string oldPad;
                std::string oldEosVal;
                std::string myReadUntilVal;
                uint32_t spoll_to_ms; // read timeout 100ms to get srq bit.
                std::string oldAuto;
                std::string oldEoiVal;
                std::string oldEOTEnable;
                std::string oldEOTChar;
                std::string oldMode;
                std::string oldReadTmo;
                std::string oldReadUntilVal;
                bool pollOnQuery;
            };
            cachedPrologixSettings _cachedPrologixSettings;
            /** Used by readSerial() to perform the underlying serial read given the timeout value tmo (in ms). */
            std::string readSerialPort(const int tmo = 100) const;
            /** Writes the passed in configItem to the hardware or to this objects cache, depending on the setting. */
            bool writeConfig(const configItem & config, bool verify = true);
            /** Returns true if all configItems in configList are valid (determined by isValidItem()) and false otherwise. */
            bool isValid(const BusConfigList & configList);
            /** Returns true if the  passed in configItem is valid for the given setting. */
            bool isValidItem(const configItem &);
            /** Caches the terminal settings of the bus before it is changed by this object. */
            void saveTerminalSettings();
            /** Saves the current Prologix settings and terminal settings. */
            void saveCurrentSettings();
            /** Caches the current Prologix settings. */
            void cacheAdapterSettings();
            /** Restores the Prologix settings cached by cacheAdapterSettings. */
            void restorePrologixSettings();
            /** File desciptor for this Prologix adapter. */
            int _fileDes;
            /** If set the GPIB device will explicitly be re-addressed before each operation. */
            bool m_readdr;
            /** Time to wait for data from a serial poll (in ms). */
            int m_spoll_tmo;
            /** Termination string to append to all writes. */
            std::string m_termString;
            /** Time to wait for data to be read for the second and subsequent
                reads of a readSerialPort() call. */
            int m_continueReadTmo;
            /** ID unique to the corresponding PrologixInstanceController. */
            int _number;
            /** PrologixBusAccess cannot be assigned. */
            PrologixBusAccess& operator=(const PrologixBusAccess &) = delete;
            /** PrologixBusAccess cannot be copy constructed. */
            PrologixBusAccess (const PrologixBusAccess&) = delete;
        };
    }
}
