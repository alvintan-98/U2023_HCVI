#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief GPIBBusAccess implementation
    @ingroup ExternalBus */
#include <string>
#include <vector>
#include <iostream>
#include "externalbus/BusAccess.h"
#include "gpib_wrapper.h"
namespace LTXC {
    namespace ExtItf {
        class GPIBInstanceController;
        /** Used to manage NI-specific GPIB settings like timeout, address, EOI, etc. */
        class GPIBBusAccess : public BusAccess {
        public:
            /** Constructs a GPIBBusAccess tied to the NI-GPIB board represented by busInstance.
                Also takes the GPIB address (1-30) the board level index and the device level index. */
            GPIBBusAccess(GPIBInstanceController &busInstance, const int addr = 22, const int boardIndex = 0, const int devHandle = 0);
            ~GPIBBusAccess();
            /** Sets the configuraton cache's address value to the passed-in address. */
            bool setGPIBAddress(const int);
            /** Does an IFC on the board itself. */
            void clearBoard() const;
            /** Brings the board online if online is true or off-line if false. */
            void setOnline(bool online) const;
            /** Performs a device level clear (as opposed to board-level). */
            void deviceClear() { ibclr(_devHandle); };
            /** Returns the current status. */
            unsigned int threadStatus() const;
            /** Does an interface clear on the board. */
            unsigned int interfaceClear() const;
            /** Sets local mode. */
            unsigned int setLocal() const { return ibloc(_boardID); };
            /** Converts the passed in double value (in ms)
             *  to the closest NI timeout value greater than or equal to it. */
            static int msToNiTimeIndex(double);
            /** Sets (if true) remote mode, disables if false. */
            void remoteEnable(bool);
            /** Returns bit flag for setting indicating
             *  7 or 8-bit EOS comparison mode. */
            static const unsigned int getEOScmpBit() { return GPIB_BIN; }
            /** Returns bit flag for setting that determines if reads
             * are terminated when they encounter the EOS character. */
            static const unsigned int getEOSrdBit() { return REOS; }
            /** Returns bit flag for setting that determines if the
             * EOI line will be asserted at the end of writes. */
            static const unsigned int getEOSwrtBit() { return XEOS; }
        private:
            /** Writes a single configuration setting.
             * If verify is true the setting will be read back to ensure
             * it was successfully set. */
            bool writeConfig(const configItem &, bool verify = true);
            /** Uses isValidItem() to determine if every setting in the
             * BusConfigList passed in is valid.
             * If any setting is invalid this returns false. */
            bool isValid(const BusConfigList &);
            /** Verifies a single config item has a value that is
             *  within the acceptable range for that specific setting. */
            bool isValidItem(const configItem &);
            /** Descriptor for the entire GPIB board. */
            int _boardID;
            /** Descriptor for the single device this BusAccess manages. */
            const int _devHandle;
            /** GPIBBusAccess has no assignment operator. */
            GPIBBusAccess& operator=(const GPIBBusAccess &) = delete;
            /** GPIBBusAccess cannot be copy constructed. */
            GPIBBusAccess (const GPIBBusAccess&) = delete;
        };
    }
}
