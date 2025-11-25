// ***************************************************************************** 
// dmd_digital_sync.cpp
// This is the physical driver for the SyncRef syntax of the dmd digital. 
// ***************************************************************************** 

#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "dmd_digital.h"
#include <dev/UTLDigitalSupport.h>
#include "dev/UTLSyncReferenceSupport.h" // for UTLSyncReferenceSupport

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ***************************************************************************** 
// Properties classes
// ***************************************************************************** 

class DMD_SB_EXEC : public UTL_PROPERTY_STRUCT
{
public:
    DMD_SB_EXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_SB_EXEC, 
                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS | 
                                                    UTL_PROPERTY_WITHOUT_CACHE))
    {}

    void Read(UTL_GENERIC_STRUCT & value);
    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT & value) const;
};

void DMD_SB_EXEC::Read(UTL_GENERIC_STRUCT&)
{
    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                    "Attempt made to perform unsupported GetFlagSyncRef(Flag) function.");
}

void DMD_SB_EXEC::Write(const UTL_GENERIC_STRUCT & value)
{
    pMan->WriteProperty(DIGITAL_PR_DT_SB_EXEC, value);
}

bool DMD_SB_EXEC::Validate(const UTL_GENERIC_STRUCT & value) const
{
    UTL_DigitalSyncRefStruct* pValue((UTL_DigitalSyncRefStruct*) &value);
    bool status = true;
    IntM1D syncLines(1);

    switch(pValue->Task) {

        case SBTask_ConPinRefTrg:               // ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TrigMode)
        {
            if (!UTL_GetSyncRefSourceLine(pValue->SyncRef, pValue->Pin, syncLines)) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Invalid SyncRef or Pin passed to ConnectSyncRefTrigger().");
                status = false;
            }
            if (pValue->CmpPath != DIGITAL_CMP_VOH) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                "Only a CmpPath of DIGITAL_CMP_VOH is allowed on ConnectSyncRefTrigger().");
                status = false;
            }
            if (pValue->TriggerMode != DIGITAL_TRIGGER_PULSE) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                "Only a TriggerMode of DIGITAL_TRIGGER_PULSE is allowed on ConnectSyncRefTrigger().");
                status = false;
            }
            break;
        }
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

        //
        // Items below are for features which are not supported by Diamond hardware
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
    if(!status)
        pValue->SetStatus(SB_STATE_STATUS_ERROR_STATE);
    return status;
}

// ***************************************************************************** 

void DIGITAL_DMD_DRIVER::InitializeSync()
{
    pMan = GetPropertyManager();

    RegisterProperty (new DMD_SB_EXEC ());
}
