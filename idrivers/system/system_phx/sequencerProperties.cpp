///////////////////////////////////////////////////////
// SEQuencer properties for SYSTEM driver on Phoenix
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include <UnisonDriver.h>
#include "sequencerProperties.h"
#include "system_phx.h"
#include "UTLSyncReference.h"
#include "UTL_CosmosExceptions.h"

#include "GOemTester.h" // for SEQUENCER_TIMER:SEQ_TIMER_2

using namespace std;
using namespace LTXC;


namespace {
    // Sequencer
    double const SEQ_TIMEOUT_MIN = 500e-9;
    double const SEQ_TIMEOUT_MAX = 10000.0;
    double const SEQ_REC_TIMEOUT_MAX = 0.524287;
    double const SEQ_TIMEOUT_DEF = 120.0;

    double const SEQ_QUEUED_DELAY_MIN = 500e-9;
    double const SEQ_QUEUED_DELAY_MAX = 10000.0;

    bool IsSeqRecording()
    {
	return UTL_DataSeqManager::getInstance().IsSeqRecording();
    }
}

//=============================================================================
SYSTEM_PR_SEQ_TIMEOUT_PHX::SYSTEM_PR_SEQ_TIMEOUT_PHX() :
  UTL_PROPERTY_FLOAT_S(SYSTEM_PR_SEQ_TIMEOUT, 
  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITH_CONCURRENT_CACHE),
  SEQ_TIMEOUT_DEF)
{
}

//=============================================================================
void SYSTEM_PR_SEQ_TIMEOUT_PHX::GetConstraints(double &min, double &max) const {
    min = SEQ_TIMEOUT_MIN;
    max = SEQ_TIMEOUT_MAX;

    if(IsSeqRecording()) { 
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
	    "Sequencer timeout can only be set while sequence is not recording.", 
	    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

//=============================================================================
bool SYSTEM_PR_SEQ_DELAY_SETUP_PHX::Validate(UTL_GENERIC_STRUCT const &value) const
{
    bool status = true;
    SYSTEM_SEQ_DELAY_SETUP_STRUCT const &val(static_cast<SYSTEM_SEQ_DELAY_SETUP_STRUCT const &>(value));
    switch (val.Task) {
    case SYSTEM_SEQ_QUEUE_DELAY_TASK:
	// SEQ.QueueDelay(DelayName, Time) - Only valid during the sequence recording
	if (!IsSeqRecording()) {
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
			    "Sequencer delays can only be queued during sequence recording.", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    status = false;
	}
	if (val.Time < SEQ_QUEUED_DELAY_MIN || val.Time > SEQ_QUEUED_DELAY_MAX) {
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			    "Sequencer delay value out of range",
			    UTL_VOID, NO_SITES,
			    "Delay", val.Time,
			    "Min", FloatS(SEQ_QUEUED_DELAY_MIN),
			    "Max", FloatS(SEQ_QUEUED_DELAY_MAX),
			    __FILE__, __LINE__);
	    status = false;
	}
	break;

    case SYSTEM_SEQ_WAIT_QUEUED_DELAY_TASK:
	// SEQ.Wait(st.DelayName)  - Only valid during the sequence recording
	if (!IsSeqRecording()) {
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
			    "Sequencer delays can only be queued during sequence recording.", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    status = false;
	}
	break;

    case SYSTEM_SEQ_WAIT_DELAY_TASK: 
	// SEQ.Wait(st.Time)       - Only valid during the sequence recording
	if (!IsSeqRecording()) {
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
			    "Sequencer delays can only be queued during sequence recording.", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    status = false;
	}
	if (val.Time < SEQ_QUEUED_DELAY_MIN || val.Time > SEQ_QUEUED_DELAY_MAX) {
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			    "Sequencer delay value out of range",
			    UTL_VOID, NO_SITES,
			    "Delay", val.Time,
			    "Min", FloatS(SEQ_QUEUED_DELAY_MIN),
			    "Max", FloatS(SEQ_QUEUED_DELAY_MAX),
			    __FILE__, __LINE__);
	    status = false;
	}
	break;

    default:
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
			"Unsupported API (SYSTEM_PHX/SEQ_DELAY)", UTL_VOID, NO_SITES,
			"Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
	status = false;
	break;
    }
    return status;
}

//=============================================================================
void SYSTEM_PR_SEQ_DELAY_SETUP_PHX::Write(UTL_GENERIC_STRUCT const &value)
{
    SYSTEM_SEQ_DELAY_SETUP_STRUCT const &val(static_cast<SYSTEM_SEQ_DELAY_SETUP_STRUCT const &>(value));
    double delay(static_cast<double>(val.Time));
    // val.DelayName is intentionally ignored. 
    switch (val.Task) {
    case SYSTEM_SEQ_QUEUE_DELAY_TASK:
	UTL_DataSeqManager::getInstance().StartSequenceTimer((unsigned int)SEQ_TIMER_2, delay);
	break;

    case SYSTEM_SEQ_WAIT_QUEUED_DELAY_TASK:
	UTL_DataSeqManager::getInstance().WaitForSequenceTimer((unsigned int)SEQ_TIMER_2);
	break;
	
    case SYSTEM_SEQ_WAIT_DELAY_TASK:
	UTL_DataSeqManager::getInstance().SequenceWait(delay);
	break;

    default:
	break; // should never reach here thanks to Validate
    }
    return;
}

//=============================================================================
bool SYSTEM_PR_SEQ_SETUP_PHX::Validate(UTL_GENERIC_STRUCT const &value) const
{
    bool status = true;
  
    SYSTEM_SEQ_SETUP_STRUCT const &val(static_cast<SYSTEM_SEQ_SETUP_STRUCT const &>(value));
    switch (val.Task) {
    case  SYSTEM_SEQ_BEGIN_RECORDING_TASK:
	if (IsSeqRecording()) {
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
			    "Attempt to start a sequence recording while a sequence is already being recorded.", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    status = false;
	}
	break;
      
    case SYSTEM_SEQ_END_RECORDING_TASK:
	if (!IsSeqRecording()) {
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
			    "Attempt to finish sequence recording while the sequence is not being recorded.", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    status = false;
	}
	break;
      
    case SYSTEM_SEQ_DELETE_TASK:
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
			"Deletion of a single bus sequence is not supported at this time. Use SEQ.DeleteAll() instead.", 
			NO_SITES, UTL_VOID, __FILE__, __LINE__);
	status = false;
	break;

    case SYSTEM_SEQ_DELETE_ALL_TASK:
	if (IsSeqRecording()) {
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
			    "Attempt to delete a sequence during sequence recording.", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    status = false;
	}
	break;
      
    case SYSTEM_SEQ_START_TASK:
	if (IsSeqRecording()) {
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
			    "Attempt to start a sequence during sequence recording.", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    status = false;
	}
	if (storedStateMap.find(val.Name) == storedStateMap.end()) {
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
			    "Attempt to start a sequence that doesn't exist.", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    status = false;
	}
	break;
      
    case SYSTEM_SEQ_STOP_TASK:
	if (IsSeqRecording()) {
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
			    "Attempt to stop a sequence during sequence recording.", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    status = false;
	}
	break;

    default:
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
			"Unsupported API (SYSTEM_PHX/SEQ_SETUP)", UTL_VOID, NO_SITES,
			"Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
	status = false;
	break;
    }
    return status;
}

//=============================================================================
void SYSTEM_PR_SEQ_SETUP_PHX::Write(UTL_GENERIC_STRUCT const &value)
{
    SYSTEM_SEQ_SETUP_STRUCT const &val(static_cast<SYSTEM_SEQ_SETUP_STRUCT const &>(value));
    switch (val.Task) {
    case  SYSTEM_SEQ_BEGIN_RECORDING_TASK: {

	// NOTE:
	// If it already exists, the pre-existing sequence is removed first.
	// We do not have to check whether the sequence is already defined or not here.

	// NOTE: 
	// /vobs/idrivers/system/apps/SYSTEM.h states:
	// SEQ.SetTimeout "This statement can't be executed while a sequence is being recorded"
	// so it is passed in here instead of WaitForExternalTrigger.

	FloatS timeout;
	propMgr->GetProperty(SYSTEM_PR_SEQ_TIMEOUT, timeout);

        int storedStateID = UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->CreateStoredState(UTL_STORED_STATE_GLOBAL, val.Name);
        UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->OpenStoredState(storedStateID);
        storedStateMap[val.Name]=storedStateID;

        UTL_DataSeqManager::getInstance().StartSequenceRecording(val.Name, timeout);
	break;
    }
    case SYSTEM_SEQ_END_RECORDING_TASK:
	UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->CloseStoredState();
	UTL_DataSeqManager::getInstance().EndSequenceRecording();
	break;

    case SYSTEM_SEQ_DELETE_ALL_TASK:
	for (map<StringS, int>::reverse_iterator iter = storedStateMap.rbegin(); iter != storedStateMap.rend(); ++iter) {
	    UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->DeleteStoredState(iter->second);
	}
	UTL_DataSeqManager::getInstance().ClearSequencer();
	storedStateMap.clear();
	break;

    case SYSTEM_SEQ_START_TASK:
	if (UTL_DataSeqManager::getInstance().StartSequence(val.Name)) {
	    UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->ExecuteCacheUpdates(storedStateMap[val.Name]);
	}
	else {
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
			    "specified sequence does not exist",
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}
	break;

    case SYSTEM_SEQ_STOP_TASK:
	UTL_DataSeqManager::getInstance().AbortSequence();
	UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED);
	// TODO: A dirty flag should be set for the cache at this point
	break;

    default:
	break; // should never reach here thanks to Validate
    } // end switch (val.Task)

    return;
}

//=============================================================================
void SYSTEM_PR_SEQ_WAIT_PHX::Read(BoolS &value)
{
    unsigned int status = 0;
  
    if (IsSeqRecording()) {
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
			"Wait for sequencer syntax is not valid during sequence recording.",
			NO_SITES, UTL_VOID, __FILE__, __LINE__);
	return;
    }
    else {
	FloatS timeout;
	propMgr->GetProperty(SYSTEM_PR_SEQ_TIMEOUT, timeout);
	status = UTL_DataSeqManager::getInstance().WaitForSequencer(timeout);
    }

    switch (status) {
    case 1L:            // STI_SUCCESFUL
	UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED);
	value = false;
	break;
    case 0xfffffff7:    // STI_SEQ_TIMEOUT
    case 0xffffffff:    // STI_WAIT_BUSY
    default:
	value = true;
	break;
    }
}

//=============================================================================
bool SYSTEM_PR_SEQ_TRIGGER_SETUP_PHX::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
    SYSTEM_SEQ_TRIGGER_SETUP_STRUCT const &val(static_cast<SYSTEM_SEQ_TRIGGER_SETUP_STRUCT const &>(value));
    bool isValid = false;

    if (SYSTEM_SEQ_WAIT_TRIGGER_TASK == val.Task) {

	if (!IsSeqRecording()) {
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
			    "Sequencer wait for trigger statement is valid only during sequence recording.", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}
	else {
            isValid = true;
	    for (utl_IPinMLIter pinItr(pins.Begin()); isValid && !pinItr.End(); ++pinItr) {
		int const hwType((*pinItr).GetHardwareType());
		isValid = (SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGIn() == hwType);
	    }

	    if (!isValid)
		UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin",
				*propMgr->GetCurrentPins(), NO_SITES,
				"Property", GetName(),
				__FILE__, __LINE__);

            FloatS timeout;
            propMgr->GetProperty(SYSTEM_PR_SEQ_TIMEOUT, timeout);

            if(timeout > SEQ_REC_TIMEOUT_MAX) {
                isValid = false;
                std::stringstream msg;
                msg << "Timeout "
                    << timeout
                    << " seconds is greater than the maximum allowed for WaitForTrigger() ("
                    << SEQ_REC_TIMEOUT_MAX
                    << ") while a sequencer is recording."
                    << std::endl;
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                                 msg.str().c_str(), 
                                 NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
	}
    }
    else  {
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
			"Unsupported API (SYSTEM_PHX/SEQ_TRIGGER)", UTL_VOID, NO_SITES,
			"Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    }

    return isValid;
}

//=============================================================================
void SYSTEM_PR_SEQ_TRIGGER_SETUP_PHX::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
    SYSTEM_SEQ_TRIGGER_SETUP_STRUCT const &val(static_cast<SYSTEM_SEQ_TRIGGER_SETUP_STRUCT const &>(value));
    
    if (SYSTEM_SEQ_WAIT_TRIGGER_TASK == val.Task) {

	// Note: /vobs/idrivers/system/apps/SYSTEM.h states:
	// SEQ.SetTimeout "This statement can't be executed while a sequence is being recorded"
	// So it is passed to StartSequenceRecording(val.Name, timeout) 
	// and not to waitForTrigger.

	// Delegate to PhxSyncReferenceMgr who will call dataSeqManager.
	SysSyncReference *const syncRef(SysSyncReferenceMgr::Instance()->GetSyncReference(-1)); // return current active phxsyncref
        if (!syncRef) {
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
			    "SysSyncReferenceMgr GetSyncReference failed.", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        else {
            // warning: utl_IPinML::Remove used when necessary only since it's slow and corrupts iterated data value
            // Must be used here to avoid multiple event waits.
	utl_IPinMLIter pinItr;
            for (pinItr = pins.Begin(utl_IPinML::Remove); !pinItr.End(); ++pinItr) {
	    std::string const resName = (const char *)(*pinItr).GetResourceName();
	    try {
		syncRef->waitForTrigger(resName); // pass the elemental unique pin name
	    }
	    UTL_COSMOS_HANDLE_EXCEPTIONS(*pinItr, GetName())
            }
	}
    }
    // else should never reach here thanks to Validate

    return;
}

//=============================================================================
void SYSTEM_PR_SEQ_NAMES_PHX::Read( StringS1D &Value )
{
    std::vector<std::string> seqNames;
    UTL_DataSeqManager::getInstance().getSequenceNames(seqNames);
    Value.Resize(seqNames.size());
    int idx = 0;
    map<std::string, int>::const_iterator iter;
    for (std::vector<std::string>::iterator itr(seqNames.begin()), etr(seqNames.end()); itr != etr; ++itr )
	Value[idx++] = static_cast<StringS>(itr->c_str());
	    
    // printf("=============================== seq names =================================\n");
    // Value.Print();
};

#if 0
//=============================================================================
void SYSTEM_PR_SEQ_MEM_SIZE_PHX::Read( UnsignedS &Value )
{
    // FIXME
};
#endif

