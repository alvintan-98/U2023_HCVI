/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1991. All rights reserved.
 
        Module:  SuspendState.cxx
        TASKDIR: 4gl/class/pinstate
 
        Purpose: Class definition for the suspend state object used during 
                 Multi-Site suspend.
 
        Example:
 
        Performance:
 
        Bugs:
 
        Limitations & Side effects:
 
        Coding and Maintenance Information:
 
        History:
 
 ***************************************************************************/

#include <SuspendState.hxx>
#include <PinState.hxx>
#include <Levels.hxx>
#include <contextStack.hxx>


/* ************************************************************************* */

EVO_SuspendState::
EVO_SuspendState (const char *name) :  
		BaseSymbol (EV_SUSPEND, name),
		ss_up_to_date (FALSE),
		num_setup_objs (0),
		setup_objs (BASE_SYMBOL_SHMINFO, 4, 0)
{
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
}

/* ************************************************************************* */

EVO_SuspendState::
EVO_SuspendState (const EVO_SuspendState &other) :  
		BaseSymbol (other),
		ss_up_to_date (other.ss_up_to_date),
		num_setup_objs (0),
		setup_objs (other.setup_objs, BASE_SYMBOL_SHMINFO)
{
}

/* ************************************************************************* */

EVO_SuspendState::
~EVO_SuspendState ()
{
	setup_objs.Zap (); //just zap the 1d array, the set up objects are not 
			   //deleted, since they might still be in use elsewhere
}

/* ************************************************************************* */

boolean EVO_SuspendState::
AddSetupObj (int index, BaseSymbol *setup_obj)
{
	if (setup_obj == NULL)
		return FALSE;

	switch (setup_obj -> GetType ()) {
	case EV_FUNCTION_CALL:
			setup_objs[index] = setup_obj;
			break;
		case EV_PIN_STATE:
			setup_objs[index] = setup_obj;
			ss_up_to_date = FALSE;
			mcl.AddChild (((EVO_PinState *)setup_obj) -> GetMcl ());
			break;
		case EV_LEVELS:
			setup_objs[index] = setup_obj;
			ss_up_to_date = FALSE;
			mcl.AddChild (((Levels *)setup_obj) -> GetMcl ());
			break;
           case EV_NULL_SYMBOL:
              setup_objs[index] = setup_obj;
              break;
		default:
			return FALSE;
	}

        setup_obj->AddAncestor(this);
	return TRUE;
}

/* ************************************************************************* */

boolean EVO_SuspendState::
RemoveSetupObj (int index)
{
	BaseSymbol *setup_obj = setup_objs[index].dref();
	switch (setup_obj -> GetType ()) {
		case EV_PIN_STATE:
			ss_up_to_date = FALSE;
			mcl.DelChild (((EVO_PinState *)setup_obj) -> GetMcl ());
			break;
		case EV_LEVELS:
			ss_up_to_date = FALSE;
			mcl.DelChild (((Levels *)setup_obj) -> GetMcl ());
			break;
		default:
			break;
	}
	setup_objs.Zap (index);
        setup_obj->DelAncestor(this);
	return TRUE;
}

/* ************************************************************************* */

BaseSymbol *EVO_SuspendState::
GetSetupObj (int index) const
{
	if (index > setup_objs.LargestDefined ())
		return NULL;

	return  setup_objs[index].dref ();
}

/* ************************************************************************* */

int EVO_SuspendState::
NumSetupObj () const
{
	return (setup_objs.LargestDefined () + 1);
}

/* ************************************************************************* */

int EVO_SuspendState::
SqueezeSuspendObjs (int index)
{
	if (!setup_objs[index].IsNull())
		RemoveSetupObj (index);

	setup_objs.Squeeze (index);
	return setup_objs.LargestDefined () + 1;
}

/* ************************************************************************* */

boolean EVO_SuspendState::
PutSetupObject (BaseSymbol *object, int index)
{
	tr_check_shm_sem_c CheckSem (__FILE__,__LINE__);
       
	if (object == NULL)
		return FALSE;

	ev_type type = object->GetType();
 
	EV_ASSERT4 (((type == EV_LEVELS) || (type == EV_PIN_STATE) || (type == EV_FUNCTION_CALL) || (type == EV_NULL_SYMBOL)),
		"Unsupported object type %s (%d) passed to EVO_SuspendState::PutSetupObject () [%s . %d]",
		ev_GetTypeStr (type), type, __FILE__, __LINE__);
 
	BaseSymbol *temp = GetSetupObj (index);
	if (temp != NULL) {
		RemoveSetupObj (index);
	}
 
	AddSetupObj (index, object);
	return TRUE;
}

/* ************************************************************************* */

void EVO_SuspendState::
DebugDump__vtl(FILE *file, unsigned int indent, const char*   /* selector */) const
{
	BaseSymbol *base = NULL;
	(void) fprintf (file, "%sSuspendState Objects:\n", EV_NS(Indent (indent+1)));
	int size = setup_objs.LargestDefined ();
	for (int ii = 0; ii <= size; ii++) {
		base =  setup_objs[ii].dref ();
		if (base != NULL)
			(void) fprintf (file, "%sEntry[%d] = %s\n", EV_NS(Indent (indent + 2)), ii, EV_NS(base -> Id ()));
	}
}

//------------------------------------------------------------------------------
// PURPOSE: If the_obj is being removed/overlay, need to modifythe member data
void EVO_SuspendState::SetAncChange__vtl( BaseStatusObj*    the_obj,
                                          const EVO_Status& the_status,
                                          EVO_StatusData*   the_data  )
{
   if(( the_status.IsChangeBitSet( EVO_Status::DeletedSubObj )) ||
      ( the_status.IsChangeBitSet( EVO_Status::ChangedSubObj )))
   {
      // When doing a destruct (not overlay), the_obj is the
      // object being deleted.  However, for overlay, the_obj
      // is a_NullSymbol replacing old object.
      const BaseSymbol* oldobj = ( const BaseSymbol* )the_obj;
      const BaseSymbol* newobj = NULL;
      if( the_data && ( the_data->GetType() == EVO_StatusData::SubObjChange ))
      {
         EVO_SubObjChangeData* data = ( EVO_SubObjChangeData* )the_data;
         oldobj = data->GetOldSymbol();
         newobj = data->GetNewSymbol();
      }

      boolean found = FALSE;
      ev_type atype = ( oldobj ? oldobj->GetType() : EV_NOTHING );
      if( atype == EV_NULL_SYMBOL )
         atype = (( EVO_NullSymbol* )oldobj )->GetOldType();

      if( !found )
         for( int ii = NumSetupObj() - 1; ii >= 0; ii-- )
            if( setup_objs[ii].dref() == oldobj )
            {
               found = TRUE;
               RemoveSetupObj( ii );
               if( newobj ) AddSetupObj( ii,( BaseSymbol* )newobj );
            }
   } // if overlay or remove
} // EVO_SuspendState::SetAncChange__vtl */

/* ************************************************************************* */

#if PHASE_EXEC_LIB

boolean EVO_SuspendState::
Execute__vtl ()
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

	TR_DEBUG1 (FLOW_SUPPORT, BIT_13, 0, "EVO_SuspendState::Execute__vtl(), name = %s", GetFullName());

	BaseSymbol *setup_obj = NULL;
	int num_objs = setup_objs.LargestDefined () + 1;
	for (int ii = 0; ii < num_objs; ii++) {
		setup_obj =  setup_objs[ii].dref ();
		if (setup_obj != NULL)
			TR_DEBUG1 (FLOW_SUPPORT, BIT_13, 0, "EVO_SuspendState::Execute__vtl(), executing pin state object = %s", setup_obj -> GetFullName ());
			if (!setup_obj -> Execute ())
				return FALSE;
	}

	return TRUE;
}

#endif

/* ************************************************************************* */
