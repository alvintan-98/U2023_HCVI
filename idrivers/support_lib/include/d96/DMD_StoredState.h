#ifndef DMD_STORED_STATE_H
#define DMD_STORED_STATE_H

// ***************************************************************************** 
// DMD_StoredState.h
// ***************************************************************************** 

#include <vector>
#include "DMD_ModelSupport.h"

#define NUM_TIME_FORMAT_SETS           256

// This class implements a timing stored state for Diamond.  Use of the class involves opening
// a recording session, calling markTimeSetUsed() or markFormatSetUsed() as needed to record
// resource usage, and finally closing a recording session.  The act of closing the recording
// initiates a hardware save of the marked timeset/format set locations into DCM memory.  The
// class stores the address and size of the timing stored state image in DCM memory.  Calling
// the restore() function initiates a hardware transfer from DCM memory back to the timeset
// or format set memory locations.

class DMD_TimingStoredState;

class DMD_StoredState {

    public:
        DMD_StoredState(bool useHardwareStoredStates);
        ~DMD_StoredState();

        bool openRecording();
        bool closeRecording();

        // add a record to a recording
        bool addRecord(DMD_PARAM_FUNC_TYPE funcPtr, void *instrument, UTL::PARAMS_ENUM param,
                       const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);

        // execute (replay) a recording
        bool execute() const;

        bool debugDump(FILE* fp) const;

        // get the number of setup records
        int getNumRecords() const { return _callList.size(); }

        // get the setup value of a specific record in a recording
        UTL::FloatM getRecordValue(unsigned int recordIdx) const;

        // set the setup value of a specific record in a recording
        bool setRecordValue(unsigned int recordIdx, const UTL::FloatM& value);

    private:
        // no default constructor
        DMD_StoredState();

        // no copies allowed
        DMD_StoredState(const DMD_StoredState &);
        DMD_StoredState & operator=(const DMD_StoredState &);

        typedef struct {
            DMD_PARAM_FUNC_TYPE funcPtr;
            void*               instrument;
            UTL::PARAMS_ENUM    param;
            utl_IPinML          pins;
            UTL::FloatM         value;
            int                 modifier;
            int                 hwType;
        } CallRecord;
        typedef std::vector<CallRecord> CallList;

        bool                    _valid;
        bool                    _open;
        CallList                _callList;
        DMD_TimingStoredState*  _timingStoredState;
        bool                    _useHardwareStoredStates;
        bool                    _initLsbRatio;
        long double             _dmdLsbRatio;
};

//
// This class implements a manager for StoredStates.
//

class DMD_StoredStateMgr {
    public:
        ~DMD_StoredStateMgr();

        // returns singleton instance
        static DMD_StoredStateMgr * getInstance(); 

        unsigned int createStoredState(bool useHardwareStoredStates);
        bool deleteStoredState(unsigned int storedStateId);

        // open close stored state recording
        bool openStoredState(unsigned int storedStateId);
        bool closeCurrentStoredState();

        // execute (replay) stored state
        bool executeStoredState(unsigned int storedStateId) const;

        // get the number of records
        int getNumStoredStateRecords(unsigned int storedStateId) const;

        // get the hardware setup value for a given record
        UTL::FloatM getStoredStateRecordValue(unsigned int storedStateId, unsigned int recordIdx) const;

        bool debugDumpStoredState(FILE* fp, unsigned int storedStateId);

    private:
        // singleton
        DMD_StoredStateMgr();

        // no copies allowed
        DMD_StoredStateMgr(const DMD_StoredStateMgr &);
        DMD_StoredStateMgr & operator=(const DMD_StoredStateMgr &);

        typedef std::vector<DMD_StoredState *> DMD_StoredStateArray;

        int                  _availCnt;
        DMD_StoredStateArray _storedStates;
        DMD_StoredState*     _currentStoredState;

        static DMD_StoredStateMgr * _instance;
};

#endif // DMD_STORED_STATE_H
