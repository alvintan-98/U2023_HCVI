// ***************************************************************************** 
// DMD_StoredState.cpp
// ***************************************************************************** 

#include "UnisonDriver.h"
#include "DMD_TimingStoredState.h"
#include <vector>
#include "DMD_StoredState.h"
#include "UTL_ModelSupport.h"
#include "CInstrumentManager.h"

#include "Profiler/Region_Timer.hxx"

// ***************************************************************************************
//     DMD_StoredStateMgr class
// ***************************************************************************************

DMD_StoredStateMgr * DMD_StoredStateMgr::_instance = 0;    // static singleton pointer

DMD_StoredStateMgr::DMD_StoredStateMgr() : _availCnt(0), _currentStoredState(0)
{
}

DMD_StoredStateMgr::~DMD_StoredStateMgr()
{
    unsigned int size = _storedStates.size();
    for (unsigned int i = 0; i < size; i++) {
        delete _storedStates[i];    // may be zero, but delete ignores zero
    }
}

// get pointer to singleton
DMD_StoredStateMgr * DMD_StoredStateMgr::getInstance()
{
    if (_instance == NULL) {
        _instance = new DMD_StoredStateMgr();
    }
    return _instance;
}

unsigned int DMD_StoredStateMgr::createStoredState(bool useHardwareStoredStates)
{
    Region_Timer rt( "DMD_StoredStateMgr::createStoredState", __FILE__, __LINE__, 0 );
    unsigned int size = _storedStates.size();

    // look for an available Id (deleted StoredState)
    if (_availCnt > 0) {
        for (unsigned int i = 0; i < size; i++) {
            if (_storedStates[i] == 0) {
                _storedStates[i] = new DMD_StoredState(useHardwareStoredStates);
                _availCnt--;
                // printf("SSMgr: create %d\n", i + 1);
                return i + 1;   // externally, storedStateIds are 1-based
            }
        }
    }

    _storedStates.push_back(new DMD_StoredState(useHardwareStoredStates));
    // printf("SSMgr: create %d\n", size + 1);
    return size + 1;            // externally, storedStateIds are 1-based
}

bool DMD_StoredStateMgr::deleteStoredState(unsigned int storedStateId)
{
    // printf("SSMgr: delete %d\n", storedStateId);
    if (--storedStateId < _storedStates.size()) {       // externally, storedStateIds are 1-based
        DMD_StoredState *ss = _storedStates[storedStateId];
        if (ss) {
            if (ss == _currentStoredState)
                _currentStoredState = 0;
            delete ss;
            _storedStates[storedStateId] = 0;
            _availCnt++;
        }
    }
    return true;
}

bool DMD_StoredStateMgr::openStoredState(unsigned int storedStateId)
{
    Region_Timer rt( "DMD_StoredStateMgr::openStoredState", __FILE__, __LINE__, 0 );
    // printf("SSMgr: open %d\n", storedStateId);
    if (--storedStateId < _storedStates.size()) {   // externally, storedStateIds are 1-based
        DMD_StoredState *ss = _storedStates[storedStateId];
        if (ss) {
            bool status = closeCurrentStoredState();
            if (status && ss->openRecording()) {
                DMD_Param_mcl_exec::Instance()->setCurrentStoredState(ss);
                _currentStoredState = ss;
                return true;
            }
            return false;
        }
    }
    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_StoredStateMgr: attempt to open an invalid stored state",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
}

bool DMD_StoredStateMgr::closeCurrentStoredState()
{
    Region_Timer rt( "DMD_StoredStateMgr::closeStoredState", __FILE__, __LINE__, 0 );
    // printf("SSMgr: close\n");
    if (_currentStoredState != 0) {
        bool status = _currentStoredState->closeRecording();
        DMD_Param_mcl_exec::Instance()->setCurrentStoredState(0);
        _currentStoredState = 0;
        return status;
    }
    return true;        // nothing to do
}

bool DMD_StoredStateMgr::executeStoredState(unsigned int storedStateId) const
{
    Region_Timer rt( "DMD_StoredStateMgr::executeStoredState", __FILE__, __LINE__, 0 );
    // printf("SSMgr: execute %d\n", storedStateId);
    if (--storedStateId < _storedStates.size()) {   // externally, storedStateIds are 1-based
        DMD_StoredState *ss = _storedStates[storedStateId];
        if (ss) {
            return ss->execute();
        }
    }
    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_StoredStateMgr: attempt to execute an invalid stored state",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
}

int DMD_StoredStateMgr::getNumStoredStateRecords(unsigned int storedStateId) const
{
    if (--storedStateId < _storedStates.size()) {       // externally, storedStateIds are 1-based
        DMD_StoredState *ss = _storedStates[storedStateId];
        if (ss) {
            return ss->getNumRecords();
        }
    }
    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_StoredStateMgr: attempt to access an invalid stored state",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return -1;
}

FloatM DMD_StoredStateMgr::getStoredStateRecordValue(unsigned int storedStateId, unsigned int recordIdx) const
{
    FloatM result(-1);
    if (--storedStateId < _storedStates.size()) {       // externally, storedStateIds are 1-based
        DMD_StoredState *ss = _storedStates[storedStateId];
        if (ss) {
            result = ss->getRecordValue(recordIdx);
        }
    }
    else {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_StoredStateMgr: attempt to access an invalid stored state",
            NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return result;
}


bool DMD_StoredStateMgr::debugDumpStoredState(FILE* fp, unsigned int storedStateId)
{
    if (--storedStateId < _storedStates.size()) {       // externally, storedStateIds are 1-based
        DMD_StoredState *ss = _storedStates[storedStateId];
        if (ss) {
            return ss->debugDump(fp);
        }
    }
    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_StoredStateMgr: attempt to access an invalid stored state",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
}

// ***************************************************************************************
//     DMD_StoredState class
// ***************************************************************************************

DMD_StoredState::DMD_StoredState(bool useHardwareStoredStates) :
    _valid(false), _open(false), _timingStoredState(0), _useHardwareStoredStates(useHardwareStoredStates), _initLsbRatio(true), _dmdLsbRatio(1.0)
{
}

DMD_StoredState::~DMD_StoredState()
{
    delete _timingStoredState;    // may be zero, but delete ignores zero
}

bool DMD_StoredState::openRecording()
{
    if (!_open) {
        _valid = false;
        _open = true;
        _callList.clear();
        if (_timingStoredState)
            return _timingStoredState->openRecording();
        return true;
    }

    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_StoredState: attempt to multiply open a stored state",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
}

bool DMD_StoredState::closeRecording()
{
    if (_open) {
        _valid = true;
        _open = false;
        if (_timingStoredState)
            return _timingStoredState->closeRecording();
        return true;
    }

    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_StoredState: attempt to close an unopened stored state",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
}

bool DMD_StoredState::addRecord(DMD_PARAM_FUNC_TYPE funcPtr, void *instrument, PARAMS_ENUM param,
                                const utl_IPinML &pins, const FloatM &value, int modifier, int hwType)
{
    if (_open) {

        if (_initLsbRatio && (param >= DIG_TG1 && param <= DIG_PERIOD)) {
            // once for each ss
            _initLsbRatio = false;
            _dmdLsbRatio = UTLTestProgSupport::GetActivePeriodRatio();
        }
        
        // If requested, use a hardware stored state for timing.  Otherwise, queue up a playback record.
        // Non-timing always queues a playback record.
        if (param >= DIG_TG1 && param <= DIG_TG4 && _useHardwareStoredStates) {
            if (!_timingStoredState) {
                // create timingStoredState on first access
                _timingStoredState = new DMD_TimingStoredState();
                if (!_timingStoredState->openRecording())
                    return false;
            }
            // printf("SS: mark timeset, param = %d, modifier = %d, value = %g\n", param, modifier, (float) value[SITE_1]);
            _timingStoredState->markTimeSetUsed(modifier);
            return true;
        }
        else {

            CallRecord record;
            record.funcPtr = funcPtr;
            record.instrument = instrument;
            record.param = param;
            record.pins = pins;
            record.value.LoadedSitesAssign(value);
            record.modifier = modifier;
            record.hwType = hwType;

            // printf("SS: queue record, param = %d, modifier = %d, value = %g\n", param, modifier, (float) value[SITE_1]);
            _callList.push_back(record);
            return true;
        }
    }

    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_StoredState: attempt to add a record to a closed stored state",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
}

bool DMD_StoredState::execute() const
{
    try {
        if (_valid) {
            // apply hardware-bseed timing stored state if one was created
            if (_timingStoredState) {
                // printf("SS restore: restore all edge timing\n");
                if (!_timingStoredState->restore())
                    return false;
            }
    
            // Step 1: First restore the Master LSB, before executing period and marker record callbacks
            if (_initLsbRatio == false) {
                CSCInstrumentType *instrPtr = CSCInstrumentManager::getIMInstance()->getInstrumentTypePtr(csc::keInstrumentType_DPin96);
                if (instrPtr != NULL) {
                    // notify dmd instruments
                    instrPtr->setActivePeriodRatio(_dmdLsbRatio);
                }
            }
            // Step 2: replay the call list, which may contain timing setup if hardware stored states were not used
            for (CallList::const_iterator itr = _callList.begin(); itr != _callList.end(); itr++) {
                // printf("SS restore: param = %d, modifier = %d, value = %g\n", itr->param, itr->modifier, (float) itr->value[SITE_1]);
                if (itr->funcPtr && itr->instrument) {
                    itr->funcPtr(itr->instrument, itr->pins, itr->value, itr->modifier, itr->hwType);
                }
            }
    
            return true;
        }

        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_StoredState: attempt to execute an invalid stored state",
            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }
    catch (CSCFatalException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (CSCErrorException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (CSCException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (std::exception &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return false;
}

bool DMD_StoredState::debugDump(FILE *fp) const
{
    static char params[44][30] = { 
           "DIG_VIL",
           "DIG_VIH",
           "DIG_VOL",
           "DIG_VOH",
           "DIG_IOL",
           "DIG_IOH",
           "DIG_VREF",
           "DIG_RLV",
           "DIG_CLAMP_HI",
           "DIG_CLAMP_LO",
           "DIG_DELAY",
           "VI_POWER_SEQ_VCC",
           "VI_POWER_SEQ_STEP_VALUE",
           "VI_POWER_SEQ_STEP_DELAY",
           "VI_POWER_SEQ_TRIGGER",
           "VI_POWER_SEQ_DUMMY_TRIGGER",
           "VI_POWER_VCC",
           "VI_DCREF_FORCE_V",
           "VI_DCREF_FORCE_I",
           "VI_DCREF_FORCE_RANGE",
           "VI_DCREF_MEAS_RANGE",
           "VI_DCREF_CLAMP_HI",
           "VI_DCREF_CLAMP_LO",
           "VI_PT_COMP",
           "VI_PT_TIME_CONST",
           "VI_PT_GAIN",
           "VI_PT_RESERVED",
           "VI_DCTEST_CLEAR_CACHE",
           "VI_DCTEST_FORCE_V",
           "VI_DCTEST_FORCE_I",
           "VI_DCTEST_FORCE_RANGE",
           "VI_DCTEST_MEASURE_RANGE_V",
           "VI_DCTEST_MEASURE_RANGE_I",
           "VI_DCTEST_CLAMP_HI",
           "VI_DCTEST_CLAMP_LO",
           "VI_DCTEST_LIMIT_HI",
           "VI_DCTEST_LIMIT_LO",
           "DIG_TG1",
           "DIG_TG2",
           "DIG_TG3",
           "DIG_TG4",
           "DIG_PERIOD"
    };

    if (_valid) {
        int size = _callList.size();
        fprintf(fp, "Number of Records = %d\n", size);
        for (int i = 0; i < size; i++) {
            char modStr[10] = {0};
            if (38 <= _callList[i].param && _callList[i].param <= 42) {
                snprintf(modStr, sizeof(modStr), "TS%d", _callList[i].modifier - 256);
            }
            fprintf(fp, "  Record %3d: param = %26s (%2d), modifier = %5s (%3d)\n", i,
                    params[_callList[i].param], _callList[i].param, modStr, _callList[i].modifier);
            fprintf(fp, "              num pins = %3d, value = %g\n",
                    _callList[i].pins.GetNumPins(), (double) _callList[i].value[SITE_1]);
        }
        return true;
    }
    return false;
}

FloatM DMD_StoredState::getRecordValue(unsigned int recordIdx) const
{
    FloatM value((_valid && recordIdx < _callList.size()) ? _callList[recordIdx].value : FloatM(-1.0));
    return value;
}


