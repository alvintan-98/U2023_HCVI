// ***************************************************************************** 
// phx_digital_sync.cpp
// This is the physical driver for the SyncRef syntax of the Phoenix digital. 
// ***************************************************************************** 

#include "UnisonDriver.h"
#include "phx_digital.h"
#include <dev/UTLDigitalSupport.h>
#include "dev/UTLSyncReferenceSupport.h" // for UTLSyncReferenceSupport

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ***************************************************************************** 
// Properties classes
// ***************************************************************************** 

class PHX_SB_EXEC : public UTL_PROPERTY_STRUCT
{
public:
    PHX_SB_EXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_SB_EXEC, 
                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE))
    {}

    void Read(UTL_GENERIC_STRUCT & value);
    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT & value) const;
};

void PHX_SB_EXEC::Read(UTL_GENERIC_STRUCT&)
{
    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                    "Attempt made to perform unsupported GetFlagSyncRef(Flag) function.");
}

void PHX_SB_EXEC::Write(const UTL_GENERIC_STRUCT & value)
{
    pMan->WriteProperty(DIGITAL_PR_DT_SB_EXEC, value);
}

bool PHX_SB_EXEC::Validate(const UTL_GENERIC_STRUCT & value) const
{
    UTL_DigitalSyncRefStruct* pValue((UTL_DigitalSyncRefStruct*) &value);
    bool status = true;

    switch(pValue->Task) {

        // Validate the tasks that are common to all supported digital types
        case SBTask_ConSyncRefs:               // ConnectSyncRefs(Burst),ConnectSyncRefs(Pattern)
        {
            if (pValue->BurstLoaderID < 0) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                "Invalid BurstLoaderId passed to ConnectSyncRefs().");
                status = false;
            }
            break;
        }
        case SBTask_DisconnectAll:              // DisconnectSyncRefs()
            // nothing to validate
            break;
        case SBTask_DiscSyncRef:                // DisconnectSyncRef(SyncRef)
        {
            if (!UTLSyncReferenceSupport::IsValidSyncName(pValue->SyncRef, UTLSyncReferenceSupport::PinSyncType)) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Invalid SyncRef passed to DisconnectSyncRef().");
                status = false;
            }
            break;
        }
        // These tasks are validated by the digital type
        case SBTask_ConPinRefTrg:               // ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TrigMode)
            break;

        //
        // Items below are for features which are not supported by any supported digital types
        //

        case SBTask_ConPinRefClk:               // ConnectSyncRefClock(SyncRef, Pin, CmpPath, EdgeType)
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                "Attempt made to perform unsupported ConnectSyncRefClock(SyncRef, Pin, CmpPath, EdgeType) function.");
            status = false;
            break;
        case SBTask_ConSyncFlag:                // ConnectFlag(Flag, SyncRef)
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                            "Attempt made to perform unsupported ConnectFlag(Flag, SyncRef) function.");
            status = false;
            break;
        case SBTask_ClearLatch:                 // ClearSyncRefTriggerLatch(SyncRef)
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                            "Attempt made to perform unsupported ClearSyncRefTriggerLatch(SyncRef) function.");
            status = false;
            break;
        case SBTask_DiscSyncFlag:               // DisconnectFlag(Flag)
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                            "Attempt made to perform unsupported DisconnectFlag(Flag) function.");
            status = false;
            break;
        case SBTask_GetFlagSyncRef:             // GetFlagSyncRef(Flag)
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                            "Attempt made to perform unsupported GetFlagSyncRef(Flag) function.");
            status = false;
            break;
        default:
            UTL_ReportError(UTL_ERR_INTERNAL, 
                            "SYSTEM ERROR: Attempt made to perform \"Sync Ref\" with invalid Task Number.");
            status = false;
            break;
    }
    // run Digital Type Validation
    status &= pMan->ValidateProperty(DIGITAL_PR_DT_SB_EXEC, value);

    if(!status)
        pValue->SetStatus(SB_STATE_STATUS_ERROR_STATE);
    return status;
}

// ***************************************************************************** 

void DIGITAL_PHX_DRIVER::InitializeSync()
{
    pMan = GetPropertyManager();

    RegisterProperty (new PHX_SB_EXEC ());
}
