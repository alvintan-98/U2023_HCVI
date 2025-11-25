// *****************************************************************************
// DMD_TimingStoredState.cpp
// *****************************************************************************

#include "UnisonDriver.h"
#include "DMD_TimingStoredState.h"
#include <vector>
#include "DMD_DigCaptMemMgr.h"
#include "DMD_WFCSupport.h"
#include "CInstrumentManager.h"

#include "Profiler/Region_Timer.hxx"

DMD_TimingStoredState::DMD_TimingStoredState() :
    _valid(false), _open(false), _captAddr(-1), _captSize(-1), _memSize(-1), _vmcNumber(0)
{
    // printf("TSS: construct 0x%x\n", this);
}

DMD_TimingStoredState::~DMD_TimingStoredState()
{
    // printf("TSS: destruct 0x%x\n", this);
    if (_captAddr >= 0)
        DMD_DigCaptMemMgr::getInstance()->deallocate(_captAddr);
}

bool DMD_TimingStoredState::openRecording()
{
    // printf("TSS: open 0x%x\n", this);
    if (!_open) {
        _valid = false;
        _open = true;
        memset(_timeSetUsed, 0, sizeof(_timeSetUsed));
        memset(_formatSetUsed, 0, sizeof(_formatSetUsed));
        return true;
    }

    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_TimingStoredState: attempt to multiply open a timing stored state",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
}

bool DMD_TimingStoredState::markTimeSetUsed(unsigned int timeSetNum)
{
  if (_open && timeSetNum < NUM_TIME_FORMAT_SETS) {
        _timeSetUsed[timeSetNum] = true;
        return true;
  }
  else if (_open) { // unique ids are used for marker sets
    const UTLMarkerFixedSet &ms = DMD_WFCMarkerManager::Instance()->GetMarkers(timeSetNum);
    int num_ms(0);
    int *list = ms.GetList(num_ms);
    if (list == NULL) {
      return false; // nothing to do
    }
    for (int msIdx = 0; msIdx < num_ms; ++msIdx) {
      int tsIndex = list[msIdx];
      if (tsIndex < NUM_TIME_FORMAT_SETS) {
	// mark timeset used
	_timeSetUsed[tsIndex] = true;
      }
      else {
	return false; // out of range
      }
    }
    return true;
  } // recording
  return false;
}

bool DMD_TimingStoredState::markFormatSetUsed(unsigned int formatSetNum)
{
    if (_open && formatSetNum < NUM_TIME_FORMAT_SETS) {
        _formatSetUsed[formatSetNum] = true;
        return true;
    }
    return false;
}

bool DMD_TimingStoredState::closeRecording()
{
    Region_Timer rt( "DMD_TimingStoredState::closeRecording", __FILE__, __LINE__, 0 );
    if (_open) {
        _open = false;

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        DMD_DigCaptMemMgr* captMemMgr = DMD_DigCaptMemMgr::getInstance();

        std::vector<csc::UINT32> timeSets;
        std::vector<csc::UINT32> formatSets;

        // Compute the amount of DCM memory required to hold the timing stored state, as follows.
        //
        // During a store operation, the hardware always stores data for all 96 pins on an instrument, but does
        // so only for the user-specified timeset/format set indeces.  So the amount of memory consumed is a
        // function of which format and timeset values are to be captured.  The hardware loops through channel
        // index 0..47 (inner loop) and time/format set index 0..255 (outer loop).  For each channel index and set
        // index, it stores the timeset and format data for an Omni0/Omni1 pair (pins 0,48; 1,49; 2,50; etc) into
        // either one or three DCM vectors.  If only format data is to be captured at a given timeset/format index,
        // a single DCM vector is consumed per channel index (Omni pair).  If timeset data (with or without format data)
        // is to be captured, three DCM vectors are required per channel index.  So for each time/format index
        // (outer loop), either 48 DCM vectors (format set only) or 144 DCM vectors (time set with or without
        // format set) is consumed.
        int neededSize = 0;
        const int channelsPerOmni = 48;
        for (int i = 0; i < NUM_TIME_FORMAT_SETS; i++) {
            int vecsUsedPerChannel = 0;
            if (_formatSetUsed[i]) {
                formatSets.push_back(i);
                vecsUsedPerChannel = 1;
            }
            if (_timeSetUsed[i]) {
                timeSets.push_back(i);
                vecsUsedPerChannel = 3;
            }
            neededSize += vecsUsedPerChannel * channelsPerOmni;
        }
        // add one for the empty trailing termination vector
        neededSize++;

        // If DCM memory is already allocated, re-use it if the required size for this capture does not
        // exceed the already allocated size, otherwise, free it.  Then allocate a new chunk, if needed.
        if (_captAddr >= 0 && neededSize > _memSize) {
            if (!captMemMgr->deallocate(_captAddr))
                return false;
            _captAddr = -1;
        }
        if (_captAddr < 0) {
            _captAddr = captMemMgr->allocate(neededSize);
            if (_captAddr < 0)
                return false;
            _memSize = neededSize;
        }
        _captSize = neededSize;

        try {
            // load selected timeSets and formatSets into the hardware bitmaps and perform the state capture
            int numRecords, numHeaders;
	    instrMgr->flush_now_capture_store_cache(); //flush the last DCM
            instrMgr->setTimingStoredStateTsetBitmap(timeSets);
            instrMgr->setTimingStoredStateFsetBitmap(formatSets);
            instrMgr->saveTimingStoredState(_captAddr, _vmcNumber);
            if (instrMgr->getNumTimingStoredStateRecordsTransferred(numRecords, numHeaders)) {
                if (numRecords == _captSize || numRecords < 0) { // if numRecords < 0, we're running in simulation
                    _valid = true;
                    // printf("TSS: close 0x%x, addr = %d, size = %d, formats = %d, timesets = %d\n",
                    // this, _captAddr, _captSize, formatSets.size(), timeSets.size());
                    return true;
                }
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_TimingStoredState: captured stored state size is wrong",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }
            else {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_TimingStoredState: save of stored state failed",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }
        }
        catch (CSCFatalException &e) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        catch (CSCErrorException &e) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        catch (CSCException &e) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        catch (std::exception &e) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }

    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_TimingStoredState: attempt to close an unopened timing stored state",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
}

bool DMD_TimingStoredState::restore() const
{
    Region_Timer rt( "DMD_TimingStoredState::restore", __FILE__, __LINE__, 0 );
    // printf("TSS: restore 0x%x, addr = %d, size = %d\n", this, _captAddr, _captSize);
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

    if (_valid) {
        try {
            int numRecords, numHeaders;
            instrMgr->restoreTimingStoredState(_captAddr, _vmcNumber);
            if (instrMgr->getNumTimingStoredStateRecordsTransferred(numRecords, numHeaders)) {
                if (numRecords == _captSize || numRecords < 0) { // if numRecords < 0, we're running in simulation
                    return true;
                }
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_TimingStoredState: restored stored state size is wrong",
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }
            else {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DMD_TimingStoredState: restore of stored state failed",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }
        }
        catch (CSCFatalException &e) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        catch (CSCErrorException &e) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        catch (CSCException &e) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        catch (std::exception &e) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }

    UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
        "DMD_TimingStoredState: attempt to restore an invalid timing stored state", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
}
