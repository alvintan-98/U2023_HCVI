/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DataAccess.h"
#include "BusAccess.h"
#include "BusInstanceController.h"
#include "utils/Utilities.h"
#include <cstdlib>

using namespace LTXC::ExtItf;
const std::string DataAccess::NullReadReturn = "DEADBAD1";
/** @cond */
namespace {
    class NullDataAccess : public DataAccess {
    public:
        NullDataAccess() : DataAccess( BusInstanceController::getNullBusInstance()
                                     , BusAccess::getNullBusAccess()) {}
        const std::string read(const SemaphoreHelper&) const { return DataAccess::NullReadReturn; }
        bool write(const std::string&, const SemaphoreHelper&) { return false; }
        unsigned int getError() { return -1; }
        int poll(char pollRdWrType, bool, const SemaphoreHelper&) { return -1; }
        void setTraceFileName(const std::string&) {};
        void enableTrace(bool) {};
    };
    NullDataAccess nullDataAccess;
}
/** @endcond */
DataAccess::DataAccess( BusInstanceController &busInstance, BusAccess &busAccess)
                      : _busInstance(busInstance)
                      , _busAccess(busAccess)
                      , _logEnabled(false)
                      , _validLogFile(false)
                      , _logFile() {

    const char* envDebugFile(getenv("EXTERNAL_BUS_DEBUG"));
    if (envDebugFile != NULL) {
        setTraceFileName(envDebugFile);
        enableTrace(true);
    }

}

DataAccess::~DataAccess() {}

DataAccess &DataAccess::getNullDataAccess() {
    return nullDataAccess;
}

void DataAccess::setTraceFileName(const std::string& fileName) {
    Cosmos::Mutex::Lock lock(_busInstance.getMutex());
    _logEnabled = false;
    _validLogFile = false;
    if (_logFile.is_open()) _logFile.close();
    if (_logFile.open(fileName.c_str(), std::ios_base::out) != NULL) _validLogFile = true;

}

void DataAccess::enableTrace(bool enable) {
    Cosmos::Mutex::Lock lock(_busInstance.getMutex());
    if (enable && _validLogFile) {
        _logEnabled = true;
        const std::string &instanceName(_busInstance.getInstanceName());
        log(true, __FUNCTION__, instanceName, "true");

    }
    else {
        if (_logEnabled && _validLogFile) {
            const std::string &instanceName(_busInstance.getInstanceName());
            log(true, __FUNCTION__, instanceName, "false");
            _logFile.pubsync();
        }
        _logEnabled = false;
    }
}

void DataAccess::log(  bool success // of action, not whether we have a valid instance or not
                    , const std::string &type // operation
                    , const std::string &instance // will be empty if invalid instance
                    , const std::string &paramOne
                    , const std::string &paramTwo
                    , const std::string &result) const {

    std::string timeStr(utilities::getTimeStamp());
    std::string modifiedParamTwo(paramTwo);
    if (!paramTwo.empty())
        modifiedParamTwo.insert(0, ", ");
    if (instance.empty()) {
        std::ostream errorMessage(&_logFile);
        errorMessage << "ERROR: " << type << "(" << paramOne << modifiedParamTwo <<  ") attempted with invalid instrument" << std::endl;
    } else {
        std::ostream information(&_logFile);
        information <<timeStr<<":"<<instance << ":" << type << "(" << paramOne << modifiedParamTwo << ") was: " << (success ? "successful" : "unsuccessful");
        if (!result.empty()) information << "\n\tresult:" << result;
        information << std::endl;
    }
}
