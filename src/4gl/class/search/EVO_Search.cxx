// Copyright (C) LTX 1991-2002.  All rights reserved.
// Module: EVO_Search.cxx
// Created: Mark Deome 1/13/92
// Purpose: This file has the class functions for the EVO_Search object.
// History:
//     Bala  6-16-92  Added additional methods. Support for Exec Tools.
//     VG    7- 1-92  Added additional constructor initialization, corrected search types.

#include <EVO_Search.hxx>
#include <math.h>

EVO_Search::
EVO_Search(const char *name, EVO_Axis * axis) : BaseSymbol (name, EV_SEARCH),
    Axis(),
    Mcl(),
    search_type(EVS_LINEAR_SEARCH),
    restore(TRUE),
    error_status(EVS_NO_ERRORS),
    base_obj_ptr(),
    search_dir(0),
    state(EVS_NO_STATUS),
    ResultValue(),
    LastPassValue(),
    LastFailValue(),
    Result(),
    present_step(float(0.0)),
    max_stages(0)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    TR_DEBUG4(SEARCH_SUPPORT, BIT_0, FALSE, "Entering EVO_Search::EVO_Search(%s, %X) - this = %X %s", name, axis, this, to_cmd_line());
    last_state[FALSE] = last_state[TRUE] = 0.0;
    ChangeAxis(axis);
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
    TR_DEBUG0(SEARCH_SUPPORT, BIT_0, FALSE, "Exiting  EVO_Search::EVO_Search()");
}

EVO_Search::
EVO_Search(EVO_Axis* axis) : BaseSymbol (EV_SEARCH),
    Axis(),
    Mcl(),
    search_type(EVS_LINEAR_SEARCH),
    restore(TRUE),
    error_status(EVS_NO_ERRORS),
    base_obj_ptr(),
    search_dir(0),
    state(EVS_NO_STATUS),
    ResultValue(),
    LastPassValue(),
    LastFailValue(),
    Result(),
    present_step(float(0.0)),
    max_stages(0)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    TR_DEBUG3 (SEARCH_SUPPORT, BIT_0, FALSE, "Entering EVO_Search::EVO_Search(%X) - this = %X %s", axis, this, to_cmd_line());
    last_state[FALSE] = last_state[TRUE] = 0.0;
    ChangeAxis(axis);
    TR_DEBUG0 (SEARCH_SUPPORT, BIT_0, FALSE, "Exiting  EVO_Search::EVO_Search()");
}

// *****************************************************************************
EVO_Search::
~EVO_Search() {

    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    TR_DEBUG2(SEARCH_SUPPORT, BIT_0, FALSE, "Entering EVO_Search::~EVO_Search() - this = %X %s", this, to_cmd_line());
    ChangeAxis(NULL);
    BaseSymbol* pb = base_obj_ptr.dref();
    if (pb != NULL)
        pb->DelAncestor(this);
    state = EVS_NO_STATUS;          // present state of object
    TR_DEBUG0(SEARCH_SUPPORT, BIT_0, FALSE, "Exiting  EVO_Search::~EVO_Search()");
}

// *****************************************************************************
void EVO_Search::
ChangeAxis(EVO_Axis * axis)
{

    TR_DEBUG3(SEARCH_SUPPORT, BIT_0, FALSE, "Entering EVO_Search::ChangeAxis(%X) - this = %X %s", axis, this, to_cmd_line());
    state = EVS_NO_STATUS;  // present state of object
    EVO_Axis* old_axis = Axis.dref(); 
    if (axis == NULL)
        Axis.SetNull(); 
    else {
        Axis = *axis;
        axis -> AddAncestor(this);
        SetSearchState(EVS_AXIS_INFO);
    }
    if (old_axis != NULL)
        old_axis->DelAncestor(this);
    state = SearchState_E(state | EVS_NEEDS_PCHECK);
    TR_DEBUG0(SEARCH_SUPPORT, BIT_0, FALSE, "Exiting  EVO_Search::ChangeAxis()");
}

// *****************************************************************************
const char *EVO_Search::
SearchStatus(evS_search_errors status) const
{

    switch (status) {
        case EVS_NO_ERRORS:                   return("No Search errors");
        case EVS_NO_TRANSITION_FAIL:          return("SEARCH ERROR - No FAIL transition found");
        case EVS_NO_TRANSITION_PASS:          return("SEARCH ERROR - No PASS transition found");
        case EVS_NO_FAIL_TO_PASS_TRANSITION:  return("SEARCH ERROR - No FAIL to PASS transition found");
        case EVS_NO_PASS_TO_FAIL_TRANSITION:  return("SEARCH ERROR - No PASS to FAIL transition found");
        case EVS_MULTI_TRIP:                  return("SEARCH ERROR - Multiple transitions found");
        case EVS_BAD_DATA:                    return("SEARCH ERROR - Bad setup data");
        case EVS_NOT_AT_TEST:                 return("SEARCH ERROR - Valid Test object not found");
        case EVS_NO_MCL_CELLS:                return("SEARCH ERROR - Empty or missing entry objects in test");
        case EVS_NO_AXIS_DEFINED:             return("SEARCH ERROR - Incomplete or bad Axis object");
        case EVS_BAD_SEARCH_METHOD:           return("SEARCH ERROR - Unknown search method");
        case EVS_OUT_OF_AXIS_RANGE:           return("SEARCH ERROR - Out of defined range");
        case EVS_USER_ABORT:                  return("SEARCH aborted at user's request");
        case EVS_NO_LAST_TEST:                return("SEARCH ERROR - Invalid last test for PASS/ FAIL transitions");
        default:                              return("SEARCH ERROR - Unknown error");
    }
}

// *****************************************************************************
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
// When double reset and Ev_exec dies, ActiveAxis pointer is left dangling.
// This will search all EVO_Search objects and reset ActiveAxis pointer to
// point to the correct place in the heap after the Ev_exec got started.
void EVO_Search::active_axis_search_n_replace()
{
   int num = TR_GetNumOfNames( EV_SEARCH, NULL, NULL, TRUE );
   EVO_Search** object_list = new EVO_Search*[num];
   num = EV_GetObjectPtrList( (BaseSymbol**)object_list, num, EV_SEARCH, NULL, TRUE );
   
   for( int ii = 0; ii < num; ii++ )
   {
      EVO_Search* search_ptr = object_list[ii];
      if( search_ptr )
	 search_ptr->active_axis_replace();
   }
   if( object_list ) delete[] object_list;
}
#endif

void EVO_Search::
DebugDump__vtl(FILE * file, unsigned int indent, const char*) const
{

    TR_DEBUG2(SEARCH_SUPPORT, BIT_0, FALSE, "Entering EVO_Search::DebugDump() - this = %X %s", this, to_cmd_line());
    fprintf(file, "%s%s\n", EV_NS(Indent(indent)), EV_NS(Id()));
    EVO_Axis* active_axis = Axis.dref();
    if (active_axis != NULL) {
        active_axis -> DebugDump (file, indent+1, NULL);
        fprintf(file, "%sAxis = %s, step count = %d, present step = %d, min_result = %d\n", EV_NS(Indent (indent + 1)), EV_NS(active_axis->Id()), (int)step_count.GetValue(1), (int)present_step.GetValue(1), (int)min_state.GetValue(1));
        fprintf(file, "%sLast Pass step = %d, Last Fail step = %d\n", EV_NS(Indent (indent + 1)), (int)last_state[TRUE].GetValue(1), (int)last_state[FALSE].GetValue(1));
        Mcl.DebugDump(file, indent+1);
    }
    fprintf(file, "%sRestore Flag = %d\n", EV_NS(Indent(indent)), restore);
   fprintf (file, "%sSearch state = %d\n", EV_NS(Indent (indent)), state);

   TR_DEBUG0 (SEARCH_SUPPORT, BIT_0, FALSE,
              "Exiting  EVO_Search::DebugDump()");
}

void EVO_Search::
SetAncChange__vtl(BaseStatusObj* the_obj, const EVO_Status& status, EVO_StatusData*   the_data)
{

    if (status.IsChangeBitSet(EVO_Status::ChangedExpr))
        state = EVO_Search::SearchState_E(state | EVS_NEEDS_PCHECK);
    else if ((status.IsChangeBitSet(EVO_Status::DeletedSubObj)) ||
             (status.IsChangeBitSet(EVO_Status::ChangedSubObj))) {
        // When doing a destruct (not overlay), the_obj is the
        // object being deleted.  However, for overlay, the_obj
        // is a_NullSymbol replacing old object.
        const BaseSymbol* oldobj = (const BaseSymbol*)the_obj;
        const BaseSymbol* newobj = NULL;
        if (the_data && (the_data->GetType() == EVO_StatusData::SubObjChange)) {
            EVO_SubObjChangeData* data = (EVO_SubObjChangeData*)the_data;
            oldobj = data->GetOldSymbol();
            newobj = data->GetNewSymbol();
        }
        boolean found = FALSE;
        ev_type atype = (oldobj ? oldobj->GetType() : EV_NOTHING);
        if (atype == EV_NULL_SYMBOL)
            atype = ((EVO_NullSymbol*)oldobj)->GetOldType();
        if (!found && atype == EV_AXIS && oldobj == Axis.dref()) {
            ChangeAxis((EVO_Axis*)newobj);
            ActiveAxis = (EVO_Axis*)newobj;
            found = TRUE;
        }
        if (status.IsChangeBitSet(EVO_Status::ChangedSubObj)) {
            state = EVO_Search::SearchState_E(state | EVS_NEEDS_PCHECK);
            Mcl.UnReduce();
        }
    }
}
