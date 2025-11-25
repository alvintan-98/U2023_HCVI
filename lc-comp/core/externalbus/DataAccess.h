#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief DataAccess
    @ingroup ExternalBus */
#include <string>
#include <fstream>
#include "SemaphoreHelper.h"
namespace LTXC {
    namespace ExtItf {
        class BusInstanceController;
        class BusAccess;
        /** Object used to perform transactions with an external instrument.
            An interface (or instrument) could be used by multiple threads.
            To verify configuration settings are correct the BusAccess object
            (protected by the BusLock) must be used. The recommended implementation
            for DataAccess methods in derived classes is:
                -# lock mutex
                -# update configuration
                -# perform interface specific I/O as desired
        */
        class DataAccess {
        public:
            /** Constructs a DataAccess created by busInstance that corresponds to the
                interface managed by busAccess. */
            DataAccess( BusInstanceController &busInstance, BusAccess &busAccess);
            virtual ~DataAccess();
            /** Performs a read from the corresponding device using the type specific interface driver. */
            virtual const std::string read(const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper()) const = 0;
            /** Performs a write to the corresponding device using the type specific interface driver. */
            virtual bool write(const std::string&, const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper()) = 0;
            /** Provides interface-dependent error number from last operation. */
            virtual unsigned int getError() = 0;
            /** Performs an interface-dependent poll of the current instrument. */
            virtual int poll(char pollType, bool timeout = false, const SemaphoreHelper &semHelper = SemaphoreHelper::getNullSemaphoreHelper()) = 0;
            /** Given a valid filename this allows a subsequent enableTrace() call to enable logging interface traffic to the specified file. */
            void setTraceFileName(const std::string&);
            /** Enables (if true passed in) or disables the logging of interface traffic.
                Transactions will only be recorded if setTraceFileName() has already been called with a valid filename. */
            void enableTrace(bool);
            /** Returns a reference to the single empty DataAccess. */
            static DataAccess &getNullDataAccess();
            /** Read result returned from null DataAccess. */
            static const std::string NullReadReturn;
        protected:
            /** Returns a reference to the associated BusInstanceController. */
            const BusInstanceController &getBusInstance() const { return _busInstance; }
            /** Returns a reference to the associated BusAccess. */
            BusAccess &getBusAccess() { return _busAccess; }
            /** const version of getBusAccess(). */
            const BusAccess &getBusAccess() const { return _busAccess; }
            /** Can be used to log any transaction to the user-specified logfile (if logging is enabled). */
            void log(bool success, const std::string &type, const std::string &instance, const std::string &paramOne = "", const std::string &paramTwo = "", const std::string &result = "") const;
            /** Indicates a valid file name has been specified and logging has been enabled. */
            bool _logEnabled;
            /** Indicates the user passed in a valid filename to setTraceFileName(). */
            bool _validLogFile;
            /** File to log transactions to. */
            mutable std::filebuf _logFile;
        private:
            /** Reference to the associated BusInstanceController. */
            BusInstanceController &_busInstance;
            /** Reference to the associated BusAccess. */
            BusAccess &_busAccess;
            /** DataAccess has no assignment operator. */
            DataAccess& operator=(const DataAccess &) = delete;
            /** DataAccess has no copy constructor. */
            DataAccess (const DataAccess &) = delete;                        
        };
    }
}
