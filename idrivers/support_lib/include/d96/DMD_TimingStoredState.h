#ifndef DMD_TIMING_STORED_STATE_H
#define DMD_TIMING_STORED_STATE_H

// ***************************************************************************** 
// DMD_TimingStoredState.h
// ***************************************************************************** 


#define NUM_TIME_FORMAT_SETS           256

// This class implements a timing stored state for Diamond.  Use of the class involves opening
// a recording session, calling markTimeSetUsed() or markFormatSetUsed() as needed to record
// resource usage, and finally closing a recording session.  The act of closing the recording
// initiates a hardware save of the marked timeset/format set locations into DCM memory.  The
// class stores the address and size of the timing stored state image in DCM memory.  Calling
// the restore() function initiates a hardware transfer from DCM memory back to the timeset
// or format set memory locations.

class DMD_TimingStoredState {

    public:
        DMD_TimingStoredState();
        ~DMD_TimingStoredState();

        // prepare for recording time sets and format sets used
        bool openRecording();

        // record a time set as used
        bool markTimeSetUsed(unsigned int timeSetNum);

        // record a format set as used
        bool markFormatSetUsed(unsigned int formatSetNum);

        // close the recording session; create the stored state in DCM memory
        bool closeRecording();

        // restore hardware stored state
        bool restore() const;

        // get assigned DCM capture address
        unsigned int getCaptAddr() const { return _captAddr; }

        // get computed DCM capture size (num vectors)
        unsigned int getCaptSize() const { return _captSize; }

        bool isValid() const { return _valid; }
	void invalidate() { _valid = false; }
        
    private:
        // no copies allowed
        DMD_TimingStoredState(const DMD_TimingStoredState &);
        DMD_TimingStoredState & operator=(const DMD_TimingStoredState &);

        bool _valid;
        bool _open;
        bool _timeSetUsed[NUM_TIME_FORMAT_SETS];
        bool _formatSetUsed[NUM_TIME_FORMAT_SETS];

        int _captAddr;             // assigned DCM capture address
        int _captSize;             // computed DCM segment size
        int _memSize;              // size of allocated capture memory
        unsigned int _vmcNumber;   // VMC number used for DCM capture
};

#endif // DMD_TIMING_STORED_STATE_H
