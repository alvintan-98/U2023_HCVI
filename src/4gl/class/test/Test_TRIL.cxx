/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

        Module: Test_TRIL.cxx - Stage2 portion of implementation of
			Test object.

        Created: Don Organ  August 27, 1993 - Split out from Test.cxx as
			a part of the staged build.

	I don't believe this stuff fundementally belongs in Stage2, but
	because of the present implementation, I did not feel comfortable
	doing the work to reduce this into Stage1 at this time. (DVO 8/27/93)

   History:
      04-07-97  RST  Added AutoProfiler.

 ***************************************************************************/

#include <Levels.hxx>
#include <RunTimeData.hxx>
#include <PinState.hxx>
#include <Log.hxx>
#include <MemoryBitMap.hxx>
#include "UNO_Margin.h"
#include "UNO_DeviceSetup.h"

#include <Profiler/Region_Timer.hxx>
#ifndef EVO_CTEST_HXX
#include <EVO_CTest.hxx>
#endif

#ifndef EVO_SYNCREFERENCE_HXX
#endif

BaseSymbol* EVO_Test::CreateObject (const char *name, ev_type type)
{
   if( name == NULL ) return NULL;
    BaseSymbol *obj = NULL;
    char *non_const_name = (char *)name;

    switch (type)
    {
      case EV_MASK :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_Mask(non_const_name);
        break;

      case EV_LEVELS :
        obj = new(BASE_SYMBOL_SHMINFO) Levels(non_const_name);
        break;
      case EV_PAT_SETUP :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_PatSetup(name);
        break;
      case EV_PIN_STATE :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_PinState(name);
        break;
      case EV_SYNC_REFERENCE :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_SyncReference(name);
        break;

      case EV_AXIS :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_Axis(name);
        break;
      case EV_CALIBRATION :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_Calibration(name);
        break;
      case EV_ETEST :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_ETest(non_const_name);
        break;
      case EV_CTEST :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_CTest(non_const_name);
        break;
      case EV_LOADBOARD :
        obj = new(BASE_SYMBOL_SHMINFO) Loadboard(non_const_name);
        break;
      case EV_LOG :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_Log(non_const_name);
        break;
      case EV_MARGIN :
        obj = new(BASE_SYMBOL_SHMINFO) UNO_Margin(name);
        break;
      case EV_MEMORY_BITMAP :
        obj = new(BASE_SYMBOL_SHMINFO) EV_BitMapContainer(non_const_name);
        break;
      case EV_PIN :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_Pin(name);
        break;
      case EV_PIN_GROUP :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_PinGroup(non_const_name);
        break;
      case EV_PIN_TYPE :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_PinType(non_const_name);
        break;
      case EV_PLOT :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_Plot(non_const_name);
        break;
      case EV_SPEC :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_Spec(name);
        break;
      case EV_TRIGGER :
        obj = new(BASE_SYMBOL_SHMINFO) EVO_Trigger(non_const_name);
        break;

      default :
        EV_ASSERT1 (0, "EVO_Test::CreateObject: Unhandled object type %s",
                    ev_GetTypeStr(type));
        break;
    }

    return obj;
}

BaseSymbol* EVO_Test::CloneObject (BaseSymbol *obj)
{
    BaseSymbol *clone = NULL;

    switch (obj->GetType())
    {
      case EV_MASK :
        clone = new(BASE_SYMBOL_SHMINFO) EVO_Mask(*(EVO_Mask *)obj);
        break;

      case EV_LEVELS :
        clone = new(BASE_SYMBOL_SHMINFO) Levels(*(Levels *)obj);
        break;
      case EV_PAT_SETUP :
        clone = new(BASE_SYMBOL_SHMINFO) EVO_PatSetup(*(EVO_PatSetup *)obj);
        break;
      case EV_PIN_STATE :
        clone = new(BASE_SYMBOL_SHMINFO) EVO_PinState(*(EVO_PinState *)obj);
        break;
      case EV_SYNC_REFERENCE :
        clone = new(BASE_SYMBOL_SHMINFO) EVO_SyncReference(*(EVO_SyncReference *)obj);
        break;

      case EV_MARGIN :
        clone = new(BASE_SYMBOL_SHMINFO) UNO_Margin(*(UNO_Margin *)obj);
        break;

      default :
        EV_ASSERT1 (0, "EVO_Test::CloneObject: Unhandled object type %s",
                    ev_GetTypeStr(obj->GetType()));
        break;
    }

    return clone;
}

void EVO_Test::DeleteObject (BaseSymbol *obj)
{
    if (obj)
    {
        obj->DelAncestor (this); // delete ancestry first to prevent unnecessary notifications
        // can't destruct anonymous objects because it causes
        // cloning and resyncing problems

    }
}

void EVO_Test::
CloneSetupObjects (evt_object_type otype)
{
    BasePtrArray *array = GetObjectArray(otype);
    int size = array->GetSize();

    if (otype == EVT_MASK)
    {
        for (int ii = 0; ii < size; ii++) {
            if (!(*array)[ii].IsNull()) { /* found an anonymous one */
                BaseSymbol *orig = (*array)[ii].dref();
                if (orig->GetName() == NULL) {
                    EV_ASSERT1(orig->GetType() == EV_MASK, "Illegal mask type %s",
                               ev_GetTypeStr(orig->GetType()));
                    BaseSymbol *bb = CloneObject (orig);
                    EV_ASSERT0(bb != NULL, "Bad sub obj found in copy constructor");
                    orig->DelAncestor(this);
                    (*array)[ii] = *bb;
                    SetupAncestors(bb,otype);
                }
            }
        }
    }
    else
    {
        for (int ii = 0; ii < size; ii++) {
            if (!(*array)[ii].IsNull()) { /* found an anonymous one */
                // diana, spr126345
                // if we don't have to clone this, then the copy of the list that was
                // done in the constructor already put us in the setup objects ancestor 
                // list so don't want to do it again
                bool addAncestor = false;

                BaseSymbol *orig = (*array)[ii].dref();
                if (orig->GetName() == NULL) {
                    BaseSymbol *bb = NULL;
                    switch(orig->GetType()) {
                      case EV_LEVELS:
                      case EV_MICRO_FLOW:
                      case EV_PIN_STATE:  // 3-7-95 VG
                      case EV_PAT_SETUP:
                      case EV_SYNC_REFERENCE:
                        bb = CloneObject (orig);
                        break;
                    }
                    EV_ASSERT0(bb != NULL, "Bad sub obj found in copy constructor");
                    orig->DelAncestor(this);
                    (*array)[ii] = *bb;
                    addAncestor = true;
                }
                orig = (*array)[ii].dref();
                SetupAncestors(orig,otype,addAncestor);
            }
        }
    }
}

void EVO_Test::
SetupAncestors(BaseSymbol *bb, evt_object_type otype, bool needsAddAncestor)
{
    if (bb != NULL) {
        // diana, spr126345
        // When the CloneSetupObjects is called, the test object has already been
        // added to the ancestor list of anything that did not need to be cloned
	if (needsAddAncestor) bb->AddAncestor(this);

	if (otype == EVT_ON_ENTRY) {
	    switch(bb->GetType()) {
	      case EV_LEVELS:
		((Levels *)bb)->GetMcl().AddParent(EntryMcl);
		break;
	      case EV_PAT_SETUP:
		if (EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS)
		    ((EVO_PatSetup *)bb)->GetMcl().AddParent(EntryMcl);	/* Normally executed via PatSetup */
		SetTestStatus (EVT_SegmentOutofDate);
		break;
	      case EV_PIN_STATE:
		((EVO_PinState *)bb)->GetMcl().AddParent(EntryMcl);
		break;
	      case EV_SYNC_REFERENCE:
		break;
	      default:
		EntryMcl.SetNeedsEval();
		break;
	    }
	}
	else if (otype == EVT_ON_EXIT) {
	    switch(bb->GetType()) {
	      case EV_LEVELS:
		((Levels *)bb)->GetMcl().AddParent(ExitMcl);
		break;
	      case EV_PAT_SETUP:
		if (EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS)
		    ((EVO_PatSetup *)bb)->GetMcl().AddParent(ExitMcl);	/* Normally executed via PSeq */
		// Exit PatSetup doesnot mark EVT_SegmentOutofDate
		break;
	      case EV_PIN_STATE:
		((EVO_PinState *)bb)->GetMcl().AddParent(ExitMcl);
		break;
	      case EV_SYNC_REFERENCE:
		break;
	      default:
		ExitMcl.SetNeedsEval();
		break;
	    }
	}
	else if (otype == EVT_MASK) {
	    // New Mask object is set. Mark both Entry/Exit MCL for re-evaluation
	    EntryMcl.SetNeedsEval();
	    ExitMcl.SetNeedsEval();
	}
    }
}

void EVO_Test::
DeleteAncestors(BaseSymbol *bb, evt_object_type otype)
{
    if (bb != NULL) {
	if (otype == EVT_ON_ENTRY) {
	    switch(bb->GetType()) {
	      case EV_LEVELS:
		((Levels *)bb)->GetMcl().DelParent(EntryMcl);
		break;
	      case EV_MICRO_FLOW:
			// not do anything for EV_MICRO_FLOW
		break;
	      case EV_PIN_STATE: // if shelly can do nothing, then so can I 3-7-95 VG
		((EVO_PinState *)bb)->GetMcl().DelParent(EntryMcl);
		break;
	      case EV_PAT_SETUP:
		if (EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS)
		    (( EVO_PatSetup *)bb)->GetMcl().DelParent(EntryMcl);
		SetTestStatus (EVT_SegmentOutofDate);
		break;
	      case EV_SYNC_REFERENCE:
			// not do anything for EV_SYNC_REFERENCE
		break;
	      default:
		break;
	    }
	}
	else if (otype == EVT_ON_EXIT) {
	    switch(bb->GetType()) {
	      case EV_LEVELS:
		((Levels *)bb)->GetMcl().DelParent(ExitMcl);
		break;
	      case EV_MICRO_FLOW:
			// not do anything for EV_MICRO_FLOW
		break;
	      case EV_PIN_STATE: // if shelly can do nothing, then so can I 3-7-95 VG
		((EVO_PinState *)bb)->GetMcl().DelParent(ExitMcl);
		break;
	      case EV_PAT_SETUP:
		if (EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS)
		    (( EVO_PatSetup *)bb)->GetMcl().DelParent(ExitMcl);
		break;
	      case EV_SYNC_REFERENCE:
			// not do anything for EV_SYNC_REFERENCE
		break;
	      default:
		break;
	    }
	}
	else if (otype == EVT_MASK) {
	    // Removed existing Mask object. Mark both Entry/Exit MCL for re-evaluation
	    EntryMcl.SetNeedsEval();
	    ExitMcl.SetNeedsEval();
	}

	// DeleteObject (bb);
	bb -> DelAncestor (this); 
    }
}

boolean EVO_Test::
PutSetupObject (evt_object_type otype, const char *name, ev_type type, int where)
{
    SetVPtr ();
    return PutSetupObject__vtl (otype, name, type, where);
}

//yux: add support for cadence routines
boolean EVO_Test::
PutSetupObject__vtl ( evt_object_type otype, const char *name, ev_type type, int where)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    // diana, spr 114520
    // replace type checking with call to new IsValidSetupObjectType()
    // in process replaced very nasty ASSERTs -- just return if name is null (the user
    // can't do anything about that) and add tr_error_handler call for invalid types.
    if (name == NULL) return FALSE;

    if ( !IsValidSetupObjectType(otype, type) )
    {
        const char* type_str = getEVTObjectTypeStr( otype );
        EV_String str;
        str.sprintf( "In %s '%s', '%s' of type '%s'  is not supported in %s Objects section.\n", 
                     ev_GetTypeStr( GetType() ), GetDisplayName(),
                     name, ev_GetTypeStr( type ), type_str );
        tr_error_handler( ERR_EVERROR, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,
                          __FILE__, __LINE__, str.getSafeString() );
        return FALSE;
    }
    if (CheckForDigitalObject (otype, type, name, where) == FALSE)
	return FALSE;
    
    BaseSymbol *bb = TR_FindSymbol(name, type);
    if (bb == NULL)
    {
	switch(type)
        {
          case EV_MASK:
            tr_assert(otype == EVT_MASK);
	  case EV_LEVELS:
	  case EV_PAT_SETUP:
	  case EV_PIN_STATE:  // 3-7-95 VG
	  case EV_MICRO_FLOW:
	  case EV_SYNC_REFERENCE:
            bb =  CreateObject (name, type);
	    break;
          default:
	    tr_assert(0);
	    break;
	}
    }
    if (bb == NULL) return FALSE;

    return PutSetupObj(otype, where, bb, true);
}

bool EVO_Test::PutSetupObj(evt_object_type otype, int where, BaseSymbol *bb, bool makeLocal)
{
    BasePtrArray *array	= GetObjectArray(otype, makeLocal);
    tr_assert(array != NULL);

    bool ret = PutSetupObjectInList(otype, bb, where, *array);
    
    NotifyChange(SETUP_OBJ_CHANGED); // notify tool

    // propagate to inheritsFromMe
    int num = NumInheritsFromMe();
    for (int idx = 0; idx < num; ++idx) {
        EVO_Test *test = GetInheritsFromMe(idx);
        if (test && !test->IsLocal(otype))
            test->PutSetupObj(otype, where, bb, false);
    }

    EV_CURTP->UpdateDerivedPrivacy();
    return ret;
}


boolean EVO_Test::
PutSetupObjectInList( evt_object_type otype, BaseSymbol *object, int where, BasePtrArray &list, bool notify)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
	
    if (object == NULL) return FALSE;

    BaseSymbol *temp = list[where].dref();
    if (temp != object)
    {
	int num_setups = list.LargestDefined() +1;
	boolean reorder_mcls = (where < (num_setups - 1)) ? TRUE : FALSE;
	if (reorder_mcls == TRUE) {
	    // delete the ancestor list for all the setup objects starting at index "where".
	    int ii = 0;
	    for (ii = where; ii < num_setups; ii++) {
		temp =  list[ii].dref();
		if (temp != NULL) {
		    DeleteAncestors(temp, otype);	
		}
	    }
	    
	    list[where] = *object;
	    
	    // recreate the ancestor list for all the setup objects starting at index "where"
	    for (ii = where; ii < num_setups; ii++) {
		temp =  list[ii].dref();
		if (temp != NULL) {
		    SetupAncestors(temp, otype);	
		}
	    }
	}
	else {
	    DeleteAncestors(temp, otype);
	    list[where] = *object;
	    SetupAncestors(object,otype);
	}
	if (object->GetType() == EV_LEVELS) {
	    EnsurePSeqMclIsAfterLevelsMcl (otype, list);
	}
        if (object->GetType() == EV_PAT_SETUP)
        {
            EV_CURTP->SetChangeFlags(EVG_PWT_CHANGE); // flag PWT system dirty
            SetAncChange(this, EVO_Status::ChangedCalSetup);
        }

        if ((temp  &&  temp->GetType() == EV_MASK) || object->GetType() == EV_MASK)
          NotifyCTestsOfChange(MASK_CHANGED);
        else if (notify && otype == EVT_ON_ENTRY) {
            if (temp) { // remove old
                switch (temp->GetType()) {
                  case EV_PAT_SETUP: NotifyCTestsOfChange(PSETUP_CHANGED, 0, temp); break;
                  default: break;
                }
            }

            switch (object->GetType()) { // add new
              case EV_PAT_SETUP: NotifyCTestsOfChange(PSETUP_CHANGED, 1, object); break;
              default: break;
            }
        }

	// Notify parent ConcurrentTest object of Entry/Exit object changes
	if (otype == EVT_ON_ENTRY) {
	    NotifyCTestsOfChange (ENTRY_OBJECTS_CHANGED);
	}
	else if (otype == EVT_ON_EXIT) {
	    NotifyCTestsOfChange (EXIT_OBJECTS_CHANGED);
	}
    }
    return TRUE;
}


void EVO_Test::
EnsurePSeqMclIsAfterLevelsMcl (evt_object_type otype, BasePtrArray &list)
{
    int FirstPSeqObjectIndex = -1;
    int num_setups = list.LargestDefined() + 1;
    for (int ii = 0; ii < num_setups; ii++) {
	BaseSymbol *temp = list[ii].dref();
	if (temp != NULL) {
	    if (temp->GetType() == EV_LEVELS) {
		if ((FirstPSeqObjectIndex != -1) && (ii > FirstPSeqObjectIndex)) {
		    // Remove the PSeq object from the list
		    temp = list[FirstPSeqObjectIndex].dref();
		    if (temp != NULL) {
			DeleteAncestors (temp, otype);
		    }
		    // Add the PSeq object at the end of the list (by default adds to end of list)
		    SetupAncestors (temp, otype);
		    break;	// out of for (int ii = 0; ...)
		}
	    }
	}
    }
}



/* ********************************************************************** */

void EVO_Test::
ReportEntryObjects (bool reportSyncTable)
{
    SetVPtr ();
    ReportEntryObjects__vtl (reportSyncTable);
}

/* ********************************************************************** */

void EVO_Test::
ReportEntryObjects__vtl (bool reportSyncTable)
{
#ifdef PHASE_EXEC_LIB
    if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
	int num_setups = GetNumOfSetupObjects(EVT_ON_ENTRY);
	for (int ii = 0; ii < num_setups; ii++)
	{
	    BaseSymbol *bb = GetSetupObject(EVT_ON_ENTRY,ii);
	    if (bb != NULL)
	    {
		switch(bb->GetType())
		{
		  case EV_PAT_SETUP:
		      ((EVO_PatSetup *)bb)->RegisterPatSetup();
		      break;
		  case EV_SYNC_REFERENCE:
		      if (reportSyncTable)
		          ev_RunTime.RegisterSyncRef ((EVO_SyncReference *)bb);
		      break;
		  default:
		    break;
		}
	    }
	}
    }
#endif
}

/* ********************************************************************** */

#ifdef PHASE_EXEC_LIB
void EVO_Test::
UnreportEntryObjects (bool unreportSyncTable)
{
    if (tr_sp->reset_flag == EVs_RUN_MODE) {
	int num_setups = GetNumOfSetupObjects (EVT_ON_ENTRY);
	for (int ii = 0; ii < num_setups; ii++) {
	    BaseSymbol *bb = GetSetupObject (EVT_ON_ENTRY, ii);
	    if (bb != NULL) {
		switch (bb -> GetType ()) {
		    case EV_PAT_SETUP:
			ev_RunTime.UnregisterPatSetup ((EVO_PatSetup *)bb);
			break;
		    case EV_SYNC_REFERENCE:
			if (unreportSyncTable)
			    ev_RunTime.UnregisterSyncRef ((EVO_SyncReference *)bb);
			break;
		    default:
			break;
		} // switch (bb -> GetType ())
	    } // if (bb != NULL)
	} // for (int ii = 0; ...)
    } // if (tr_sp->reset_flag == EVs_RUN_MODE)
}
#endif

/* ********************************************************************** */

void EVO_Test::
ReadyEntryObjects (boolean section)
{
    SetVPtr ();
    ReadyEntryObjects__vtl (section);
}

/* ********************************************************************** */

void EVO_Test::
ReadyEntryObjects__vtl (boolean section)
{
#if !defined(PHASE_EXEC_LIB)
    //section;
#else

    Region_Timer rt( "EVO_Test::ReadyEntryObjects__vtl", __FILE__, __LINE__, this );
    if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	// Step 0 : Ensure current test context is set and enabled
	if (section == FALSE) {
	    SetTestSegmentContext ();
	}
	else {
	    EnableTestSegmentContext ();
	}
	}
	int num_setups = GetNumOfSetupObjects(EVT_ON_ENTRY);
	BaseSymbol *bb = NULL; 
	for (int ii = 0; ii < num_setups; ii++)
	{
	    bb = GetSetupObject(EVT_ON_ENTRY,ii);
	    if (bb != NULL)
	    {
		switch(bb->GetType())
		{
		    case EV_PAT_SETUP:
			((EVO_PatSetup *)bb)->LoadTiming();
			break;
		    default:
			break;
		}
	    }
	}
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	if (section == FALSE) {
	    ReleaseTestSegmentContext ();
	}
	}
    }
#endif
}

/* ********************************************************************** */

boolean EVO_Test::
NeedReadyEntryObjects ()
{
    SetVPtr ();
    return NeedReadyEntryObjects__vtl ();
}

/* ********************************************************************** */

boolean EVO_Test::
NeedReadyEntryObjects__vtl ()
{
   boolean need_update = FALSE;
#ifdef PHASE_EXEC_LIB

   Region_Timer rt( "EVO_Test::NeedReadyEntryObjects__vtl", __FILE__, __LINE__, this );
   if (tr_sp->reset_flag == EVs_RUN_MODE)
   {
       extern void BasicSoftReset();
       int num_setups = GetNumOfSetupObjects(EVT_ON_ENTRY);
       BaseSymbol *bb = NULL; 
       for (int ii = 0; ii < num_setups; ii++)
       {
	   bb = GetSetupObject(EVT_ON_ENTRY,ii);
	   if (bb != NULL)
           {
	       boolean setup_needs_update;
	       switch(bb->GetType())
	       {
	           case EV_PAT_SETUP:
		       setup_needs_update = ((EVO_PatSetup *)bb)->NeedLoadTiming();
		       if (setup_needs_update)
			   need_update = TRUE;
		       break;
	           default:
		       break;
	       }
	   }
       }
   }
#endif
   return need_update;
}

/* ********************************************************************** */
/* ********************************************************************** */

void EVO_Test::
RestoreEntryObjects ()
{
    SetVPtr ();
    RestoreEntryObjects__vtl ();
}

/* ********************************************************************** */

void EVO_Test::
RestoreEntryObjects__vtl ()
{
#ifdef PHASE_EXEC_LIB
    Region_Timer rt( "EVO_Test::ReadyEntryObjects__vtl", __FILE__, __LINE__, this );
    if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
	int num_setups = GetNumOfSetupObjects(EVT_ON_ENTRY);
	BaseSymbol *bb = NULL; 
	for (int ii = 0; ii < num_setups; ii++)
	{
	    bb = GetSetupObject(EVT_ON_ENTRY,ii);
	    if (bb != NULL)
	    {
		switch(bb->GetType())
		{
		    case EV_PAT_SETUP:
			((EVO_PatSetup *)bb)->ExecutePatSetupMCL(false, true);
			break;
		}
	    }
	}
    }
#endif
}

boolean EVO_Test::
IsTimingSetupDirty ()
{
    SetVPtr ();
    return IsTimingSetupDirty__vtl ();
}

/* ********************************************************************** */

boolean EVO_Test::
IsTimingSetupDirty__vtl ()
{
   boolean need_update = FALSE;

   int num_setups = GetNumOfSetupObjects(EVT_ON_ENTRY);
   BaseSymbol *bb = NULL; 
   for (int ii = 0; ii < num_setups; ii++) {
       bb = GetSetupObject(EVT_ON_ENTRY,ii);
       if (bb != NULL) {
	   boolean setup_needs_update;
	   switch(bb->GetType()) {
	       case EV_PAT_SETUP:
		   setup_needs_update = ((EVO_PatSetup *)bb)->IsTimingSetupDirty();
		   if (setup_needs_update)
		       need_update = TRUE;
		   break;
	       default:
		   break;
	   }
       }
   }
   return need_update;
}

/* ********************************************************************** */

void EVO_Test::
ExecEntryObjects (boolean section, boolean skip_digital_base)
{
    SetVPtr ();
    ExecEntryObjects__vtl (section, skip_digital_base);
}

/* ********************************************************************** */

void EVO_Test::
ExecEntryObjects__vtl (boolean section, boolean /* skip_digital_base */)
{
#if !defined(PHASE_EXEC_LIB)
  //section;
#else
    Region_Timer rt( "EVO_Test::ExecEntryObjects", __FILE__, __LINE__, this );
    if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	if (section == FALSE) {
	    SetTestSegmentContext ();
	}
	else {
	    EnableTestSegmentContext ();
	}
	}
	int num_setups = GetNumOfSetupObjects(EVT_ON_ENTRY);
	boolean status = ev_True;
	BaseSymbol *bb = NULL; 
	for (int ii = 0; ii < num_setups; ii++) {
	    bb = GetSetupObject(EVT_ON_ENTRY,ii);
	    if (bb != NULL) {
		switch(bb->GetType()) {
		  // Any other object types should go here if they need to
		  // be executed 
		  case EV_MICRO_FLOW:
                  case EV_FUNCTION_CALL:
		      // To prevent execution of object when flow walking is done on POST_ON_LOAD; LTXun19575
		      if ( evm_BaseTestMethod::current_stage != evm_BaseTestMethod::EVt_POST_ON_LOAD )
			  status = bb->Execute();
		      break;

		  case EV_SYNC_REFERENCE:
                    // diana, SPR136780, sync refs should always execute, even during POST_ON_LOAD
                    status = bb->Execute();
                    break;

          case EV_DEVICE_SETUP:
                status = bb->Execute();
                break;

		  default:
		    break;
		}
	    }
	    if (status == ev_False)
		break;
	}
	if (status == ev_False)
	{
	    EV_WARNING2(status,
			"Entry object %s %s was unable to execute properly,\n"
			"Halting execution and resetting the device",
			ev_GetTypeStr(bb->GetType()), EV_NS(bb->GetName()));
	    extern void BasicSoftReset();
	    BasicSoftReset();
	}
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	if (section == FALSE) {
	    ReleaseTestSegmentContext ();
	}
	}
    }
#endif
}

/* ********************************************************************** */

void EVO_Test::
ExecExitObjects (boolean section, boolean skip_digital_base)
{
    SetVPtr ();
    ExecExitObjects__vtl (section, skip_digital_base);
}

/* ********************************************************************** */

void EVO_Test::
ExecExitObjects__vtl (boolean section, boolean /* skip_digital_base */)
{
#if !defined(PHASE_EXEC_LIB)
  //section;
#else
    Region_Timer rt( "EVO_Test::ExecExitObjects", __FILE__, __LINE__, this );
    if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	if (section == FALSE) {
	    SetTestSegmentContext ();
	}
	else {
	    EnableTestSegmentContext ();
	}
	}
	int num_setups = GetNumOfSetupObjects(EVT_ON_EXIT);
	boolean status = ev_True;
	BaseSymbol *bb = NULL; 
	for (int ii = 0; ii < num_setups; ii++)
	{
	    bb = GetSetupObject(EVT_ON_EXIT,ii);
	    if (bb != NULL)
	    {
	      switch (bb->GetType())
		{
		  // Any other object types should go here if they need to
		  // be executed 
		case EV_MICRO_FLOW:
                case EV_FUNCTION_CALL:
		    // To prevent execution of object when flow walking is done on POST_ON_LOAD; LTXun19575
		    if ( evm_BaseTestMethod::current_stage != evm_BaseTestMethod::EVt_POST_ON_LOAD )
			status = bb->Execute();
		    break;

                case EV_SYNC_REFERENCE:
                  // diana, SPR136780, sync refs should always execute, even during POST_ON_LOAD
                  status = bb->Execute();
                  break;

		case EV_DEVICE_SETUP:
		  bb->Execute();
		  break;

		default:
		  break;
		}
	    }
	    if (status == ev_False)
		break;
	}
	if (status == ev_False)
	{
	    EV_WARNING2(status,
			"Exit object %s %s was unable to execute properly,\n"
			"Halting execution and resetting the device",
			ev_GetTypeStr(bb->GetType()), EV_NS(bb->GetName()));
	    extern void BasicSoftReset();
	    BasicSoftReset();
	}
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	if (section == FALSE) {
	    ReleaseTestSegmentContext ();
	}
	}
    }
#endif
}

/* ********************************************************************** */

boolean EVO_Test::
SetupEntryObjects (evTestSetupContext context)
{
    SetVPtr ();
    return SetupEntryObjects__vtl (context);
}

/* ********************************************************************** */

boolean EVO_Test::
SetupEntryObjects__vtl (evTestSetupContext context)
{
  boolean rval = TRUE;

#if !defined(PHASE_EXEC_LIB)
  //context;
#else
  Region_Timer rt( "EVO_Test::SetupEntryObjects__vtl", __FILE__, __LINE__, this );

  boolean section = (context & EVT_SETUP_SECTION_VALID) ? TRUE : FALSE;
  boolean skip_digital_base = (context & EVT_SETUP_SKIP_DIGITAL_BASE) ? TRUE : FALSE;
  boolean execute_digital_base_only = (context & EVT_SETUP_EXECUTE_DIGITAL_BASE_ONLY) ? TRUE : FALSE;
  bool onlyIfDirty = (context & EVT_SETUP_ONLY_IF_DIRTY) ? TRUE : FALSE;
  if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	if (section == FALSE) {
	    SetTestSegmentContext ();
	}
	else {
	    EnableTestSegmentContext ();
	}
	}
      int num_setups = GetNumOfSetupObjects(EVT_ON_ENTRY);
      BaseSymbol *bb = NULL; 
      for (int ii = 0; ii < num_setups; ii++)
	{
	  bb = GetSetupObject(EVT_ON_ENTRY,ii);
	  if (bb != NULL)
	    {
              // process object only if dirty
              if (onlyIfDirty && bb->GetLStatus().IsHWOutOfDate() == FALSE)
                  continue;

	      ev_type bb_type = bb->GetType();
	      if ((execute_digital_base_only == TRUE) &&
		  (bb_type != EV_PAT_SETUP))
	        {
		  // When execute_digital_base_only is set, skip all the non digital base objects
		  continue;
		}
	      switch(bb_type)
		{
		  // Any other object types should go here if they need to
		  // be setup 
		case EV_PAT_SETUP:
		  if (skip_digital_base == TRUE) {
		    break;
		  }
		  if (bb->Execute() == FALSE)
                      rval = FALSE;
		  break;
	       	case EV_PIN_STATE:
		  if (bb->Execute() == FALSE)
                      rval = FALSE;
		  break;
		case EV_LEVELS:
                  if (((Levels *)bb)->ExecPrep() == FALSE)
                      rval = FALSE;
		  break;
	       	case EV_SYNC_REFERENCE:
		  if (bb -> ExecPrep () == FALSE)
                      rval = FALSE;
		  break;
		case EV_NULL_SYMBOL:
		  tr_error_handler(ERR_EVERROR, TEST_TOOL, ERR_TR, "TESTTOOL_INVALID_SETUP_OBJECT", 0, __FILE__, __LINE__, "Entry", EV_NS(bb->GetName()), EV_NS(GetDisplayName()));
                      rval = FALSE;
		  break;
		default:
		  break;
		}
	    }
	}
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	if (section == FALSE) {
	    ReleaseTestSegmentContext ();
	}
	}
    }
#endif
    return rval;
}

/* ********************************************************************** */

void EVO_Test::
SetupExitObjects (boolean section, boolean skip_digital_base)
{
    SetVPtr ();
    SetupExitObjects__vtl (section, skip_digital_base);
}

/* ********************************************************************** */

void EVO_Test::
SetupExitObjects__vtl (boolean section, boolean skip_digital_base)
{
#if !defined(PHASE_EXEC_LIB)
  //section; skip_digital_base;
#else
  if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
      if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
      if (section == FALSE) {
	SetTestSegmentContext ();
      }
      else {
	EnableTestSegmentContext ();
      }
      }
      int num_setups = GetNumOfSetupObjects(EVT_ON_EXIT);
      BaseSymbol *bb = NULL; 
      for (int ii = 0; ii < num_setups; ii++)
	{
	  bb = GetSetupObject(EVT_ON_EXIT,ii);
	  if (bb != NULL)
	    {
	      switch(bb->GetType())
		{
		  // Any other object types should go here if they need to
		  // be setup 
		case EV_PAT_SETUP:
		  if (skip_digital_base == TRUE) {
		    break;
		  }
		case EV_PIN_STATE:
		  bb->Execute();
		  break;
		case EV_LEVELS:
                  (void) ((Levels *)bb)->ExecPrep();
		  break;
		case EV_SYNC_REFERENCE:
		  bb -> ExecPrep ();
		  break;
		case EV_NULL_SYMBOL:
		  tr_error_handler(ERR_EVERROR, TEST_TOOL,ERR_TR, "TESTTOOL_INVALID_SETUP_OBJECT", 0, __FILE__, __LINE__, "Exit", EV_NS(bb->GetName()), EV_NS(GetDisplayName()));
                  break;
		default:
		  break;
		}
	    }
	}
      if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
      if (section == FALSE) {
	ReleaseTestSegmentContext ();
      }
      }
    }
#endif
}


#ifdef PHASE_EXEC_LIB


extern boolean evtc_is_resetting;


#endif




