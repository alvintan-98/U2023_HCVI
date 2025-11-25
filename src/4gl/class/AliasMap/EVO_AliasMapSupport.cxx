#include <EVO_AliasMap.hxx>

#if !defined(STAND_ALONE)
#include <TestProg.hxx>
#else
#endif

#if defined (PHASE_EXEC_LIB)
#include <UTL_ModelInterface.h>
#endif

// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

class ODT_AliasMapTransport : public ev_ObjectDataTransport {
public:
    bool Result;
    int AliasMapId;
    int AliasGroupIndex;

    ODT_AliasMapTransport (BaseSymbol *symbol = NULL) :
        ev_ObjectDataTransport (EV_ALIAS_MAP, symbol, CA_CheckAliasGroupAvailability),
        Result(false),
        AliasMapId(-1),
        AliasGroupIndex(-1)
    {
        // Intentionally left blank
    };
    ~ODT_AliasMapTransport()
    {
        // Intentionally left blank
    };
};

//-----------------------------------------------------------------------------
// General custom function to handle cross library calls.
//-----------------------------------------------------------------------------
void UNO_AliasMap::CustomAction__vtl(ev_ObjectDataTransport &obdt)
{
#if defined (PHASE_EXEC_LIB)
    switch (obdt.GetAction()) {
        case CA_CheckAliasGroupAvailability: {
            ODT_AliasMapTransport &amtdata = (ODT_AliasMapTransport&) obdt;
            amtdata.Result = UpdateAliasGroupAvailablity(amtdata.AliasGroupIndex);
        }
        break;
        default: {
            EV_ASSERT2(FALSE, "Transport of unknown action ID %d called on AliasMap object \"%s\".", obdt.GetAction(), EV_NS(GetName()));
            break;
        }
    }
#endif
}

// ---------------------------------------------------------------------------

#endif // of #if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Update the AliasGroup availability for currently installed digital types
//-----------------------------------------------------------------------------
bool UNO_AliasMap::UpdateAliasGroupAvailablity(int group_index)
{
#if defined (PHASE_EXEC_LIB)
    if (group_index < GetNumberOfGroups()) {
        // Call AliasGroupAvailability checking
        std::string GroupAvilableString;
        UTL_AliasGroupAvailabilityCheck(this->GetId(), group_index, GroupAvilableString);
        SetGroupAvailability(group_index, GroupAvilableString.c_str());
        return (true);
    }
    return (false);
#elif defined (PHASE_EV_LIB)
    // Temporary storage for the return value
    bool return_val = false;

    // Setup transport object and stuff the data to be sent
    ODT_AliasMapTransport *trans_obj = new(BASE_SYMBOL_SHMINFO)ODT_AliasMapTransport(this);
    trans_obj->AliasMapId = this->GetId();
    trans_obj->AliasGroupIndex = group_index;

    // Save the current FlowNode context
    EVO_FlowNode* curr_flow = EV_CURTP->GetActiveEVOFlowNode();

    // Send the request and get the return value
    if (trans_obj->ExecuteSync() == TRUE) {
        return_val = trans_obj->Result;
    }

    // Restore the FlowNode context
    EV_CURTP->SetActiveEVOFlowNode(curr_flow);

    // Delete the object and return the returned value
    delete trans_obj;
    return (return_val);
#else
    return (false);
#endif
}

// ---------------------------------------------------------------------------
