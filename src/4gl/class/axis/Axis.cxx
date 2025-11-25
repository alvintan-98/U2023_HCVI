//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: Axis.cxx
// Created: May 04, 1995
// Description:
// History:
//    04-07-97  RST  Added AutoProfiler.
//

#include <Plot.hxx>
#include <TimeStamp.hxx>
#include <TestProg.hxx>
#include <RunTimeData.hxx>
#include <EVO_ParameterVariance.hxx>

#include <Profiler/Region_Timer.hxx>
#include "EventsAPI.h"

#include <stdexcept>

extern int ev_i_am_object_mgr;

const SharedString* EVO_Axis::
GetSharedString(const char*string)
{
    return EV_CURTP->GetSharedStringTable().Submit (EV_AXIS, string);
}

EVO_Axis::
EVO_Axis (const char *name)
  : BaseSymbol (EV_AXIS, name),
    Title(),
    NumberOfSteps(this, GetSharedString("NumberOfSteps")),
    ErrorShown(FALSE),
    NumVariances(0),
    NumVarianceAllocs(0),
    Variance(BASE_SYMBOL_SHMINFO),
    PostProcessExpr(),
    PostProcessExprValid(FALSE),
    CurrentStep(-1),
    HaveSavedState(false)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
    (void)ChangeNumberOfSteps(20);

    EV_CURTP->UpdateDerivedPrivacy();
    TR_DEBUG2 (AXIS, BIT_21, FALSE,
	       "EXIT  EVO_Axis::EVO_Axis(name=%s),this=%s",
	       name, Id ());
};

EVO_Axis::
EVO_Axis (const EVO_Axis &other)
  : BaseSymbol(other),
    Title ((char *)other.Title, BASE_SHARED_SHMINFO),
    NumberOfSteps(other.NumberOfSteps,
                  this,
                  GetSharedString("NumberOfSteps")),
    ErrorShown(FALSE),
    NumVariances(other.NumVariances),
    NumVarianceAllocs(other.NumVarianceAllocs),
    Variance(other.Variance, this, BASE_SYMBOL_SHMINFO),
    PostProcessExpr(),
    PostProcessExprValid(FALSE),
    CurrentStep(-1),
    HaveSavedState(false)
{
    TR_DEBUG2 (AXIS, BIT_22, FALSE,
	       "EXIT  EVO_Axis::EVO_Axis(axis=%s),this=%s",
	       other.Id (), Id ());
    if (!other.PostProcessExpr.IsNull())
      SetPostProcessExpr(other.PostProcessExpr->GetString());
}

EVO_Axis::
~EVO_Axis ()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    int num = NumVariances;
    for (int ii = 0; ii < NumVariances; ii++)
    {
	Variance[ii]->Destruct();
	Variance[ii].SetNull(); 
    }

    if (!PostProcessExpr.IsNull())
    {
      delete PostProcessExpr.dref();
      PostProcessExpr.SetNull();
      PostProcessExprValid = FALSE;
    }
    
    TR_DEBUG1 (AXIS, BIT_23, FALSE,
	       "EXIT  EVO_Axis::~EVO_Axis(),this=%s",
	       Id ());
}

void EVO_Axis::
SetTitle(const char *title)
{
    Title.strcpy(title, BASE_SYMBOL_SHMINFO);
    // Notify UIPC tools of change
    LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data);
    // Notify legacy tools of change
    WNQueue SetupNotify(__FILE__, __LINE__);
    QueueEvent();
}

const char* EVO_Axis::
GetPostProcessExpr(ev_ExprDisplayMode mode) const
{
      return (PostProcessExpr.IsNull()) ? "" : PostProcessExpr->DisplayCell(mode);
}

boolean EVO_Axis::
ChangeNumberOfSteps(const char* num)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    // Set the number of steps
    boolean rval = NumberOfSteps.Change(num);
    IncTransactionCount();

    // Clear any past status of error suppression and call the error
    // checking for the range, thisis only done to get the error message
    // in all cases
    ErrorShown = FALSE;
    IsValidSteps();

    int size = NumAncestors ();
    for (int ii = 0; ii < size; ii++)
    {
	BaseStatusObj *bb = GetAncestor (ii);
	if ((bb != NULL) && (bb -> GetType () == EV_PLOT))
	    ((EVO_Plot *) bb) -> SetupMaxPoint();
    }
    return rval;
}

boolean EVO_Axis::
ChangeNumberOfSteps(int num)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    char buf[256];
    sprintf(buf,"%d",num);
    return ChangeNumberOfSteps(buf);
}

int EVO_Axis::
GetNumberOfSteps () const
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    if (IsValidSteps())
	return NumberOfSteps.GetIntValue();
    else
	return 1;
}

boolean EVO_Axis::
IsValidSteps() const
{
    int  val = NumberOfSteps.GetIntValue();
    const char* num = NumberOfSteps.GetString();
    EVO_Axis *non_const_this = (EVO_Axis *) this;
    if( !(ev_i_am_object_mgr) || val != TR_NO_INT)
    {
	if( val < 0 || val > MAX_ALLOWED_STEPS)
	{
	    if( !ErrorShown ) {
		non_const_this->ErrorShown = TRUE;

		EV_String str;
		if( val < 0 )
		{
		    str.sprintf( "Axis %s , Value of steps %s (%d) should be greater than zero\n"
				 "Number of steps has been set to 1.\n",EV_NS(GetName()),  num, val );
		    tr_error_handler( ERR_CONTINUE, PLOT_DATA_TOOL, ERR_TR, "ERROR_1_STR",
				      0, __FILE__, __LINE__, str.getSafeString() );
		    return FALSE;
		}
		else if(val == TR_NO_INT ) {
            // SPR 103331: fixed Solaris crash because compiler isn't
            // "loose" with NULL strings.
            // - Aaron 060807
		    str.sprintf( "Axis %s , Value of steps %s could not be resolved \n"
				 "Number of steps has been set to 1.\n",EV_NS(GetName()), (num ? num : "0"));
		    tr_error_handler( ERR_CONTINUE, PLOT_DATA_TOOL, ERR_TR, "ERROR_1_STR",
				      0, __FILE__, __LINE__, str.getSafeString() );
		    return FALSE;
		}
		else if(val > MAX_ALLOWED_STEPS){
		    str.sprintf( "Axis %s , Value of steps %s (%d) exceeded 16000 \n"
				 " Number of steps has been set to 1. \n ",EV_NS(GetName()), num, val );
		    tr_error_handler( ERR_CONTINUE, PLOT_DATA_TOOL, ERR_TR, "ERROR_1_STR",
				      0, __FILE__, __LINE__, str.getSafeString() );
		    return FALSE;
		}
	    }
	}
    }
    if (ErrorShown == TRUE) //USER HAS NOT RESET THE EXPR YET
	return FALSE;

    return TRUE;
}


EVO_Variance* EVO_Axis::
GetVariance(int which) const
{
    EVO_Variance* rval = NULL;
    if ((which >= 0)
     && (which < NumVariances))
    {
        rval = Variance[which].dref();
    }
    return rval;
}

EVO_Variance* EVO_Axis::
AllocVariance(EVO_Variance::VarianceType type, int which)
{
    if (which == -1)
    {
        which = NumVariances; 
    }
    
    char tag[256];
    BuildTag(tag);
    Variance.Skootch(which);
    EVO_Variance* rval = EVO_Variance::NewVariance(type, tag, this, BASE_SYMBOL_SHMINFO); 
    Variance[which]    = *rval;
    Variance.Compress();
    IncTransactionCount();
    NumVariances = Variance.LargestDefined() + 1;
    
    // Notify UIPC tools of change
    // As UIPC has no Variance object, this is a data change, not a children change
    LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data);

    return rval;
}

void EVO_Axis::BuildTag(char *tag)
{
    sprintf(tag, "V%d", NumVarianceAllocs++);
}

void EVO_Axis::
DeleteVariance (int which)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    if ((which < NumVariances)
     && (which >= 0))
    {
        Variance[which]->Destruct(); // virtual destructor call.
        Variance[which].SetNull(); 
        Variance.Compress();
    	IncTransactionCount();
        NumVariances = Variance.LargestDefined() + 1;
        // Notify UIPC tools of change
        // As UIPC has no Variance object, this is a data change, not a children change
        LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data);
    }
    TR_DEBUG2 (AXIS, BIT_25, FALSE,
	       "EXIT  EVO_Axis::DeleteVariance(which=%d),this=%s",
	       which, Id ());
}

void EVO_Axis::
InsertVariance(int which, EVO_Variance* variance)
{
   if (which >= 0)
   {
      Variance.Skootch(which);
      if (variance != NULL)
         Variance[which] = *variance;
      NumVariances = Variance.LargestDefined() + 1;
      IncTransactionCount();
      // Notify UIPC tools of change
      // As UIPC has no Variance object, this is a data change, not a children change
      LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data);
   }
}


boolean EVO_Axis::
SetPostProcessExpr(const char *exprStr)
{
  // An empty or null string means to clear the expression
  boolean stringIsEmpty = TRUE;
  if (exprStr != NULL && *exprStr != '\0')
    for (const char* c = exprStr; *c != '\0' && stringIsEmpty; c++)
      if (*c != ' ' && *c != '\t' && *c != '\n')
	stringIsEmpty = FALSE;

  // If the string is empty, then delete the current expression if we have one.
  if (stringIsEmpty) {
    if (!PostProcessExpr.IsNull()) {
      delete PostProcessExpr.dref();
      PostProcessExpr.SetNull();
      PostProcessExprValid = FALSE;
    }
    return TRUE;
  }
  
  if (PostProcessExpr.IsNull()) {
    PostProcessExpr = new(BASE_SYMBOL_SHMINFO) Expr(this, GetSharedString("PostProcessExpr"));

    // We want this expression to always evaluate otherwise it is of no value
    // in this context. On the other hand if it is not already inherently volatile,
    // then forcing evaluation will be like a no-op. But maybe there is some case
    // I'm not thinking of where the expr would not know it is volatile. So to
    // be on the safe side just go ahead and set this.
    PostProcessExpr->SetStatusFlag(VOLATILE_EXPR);
  }
  PostProcessExprValid = PostProcessExpr->Change(exprStr);

  return PostProcessExprValid;
}


void EVO_Axis::
DebugDump__vtl (FILE * file, unsigned int indent, const char*)
const
{
    fprintf (file, "%sAxis %s:\n", EV_NS(Indent (indent)), EV_NS(GetFullName ()));
    fprintf (file, "%sTitle: \"%s\"\n", EV_NS(Indent (indent + 1)), EV_NS((char *) Title));
    fprintf (file, "%sNumberOfSteps = %s\n",
	     EV_NS(Indent (indent + 1)), EV_NS(NumberOfSteps.Id()));
    fprintf (file, "%sPostProcessExpr = %s\n",
	     EV_NS(Indent (indent + 1)),
	     (PostProcessExpr.IsNull()) ? "NULL" : EV_NS(PostProcessExpr->Id()));
    for (int ii = 0; ii < NumVariances; ii++)
    {
        fprintf(file, "%sVariance[%d]:\n", EV_NS(Indent(indent+1)), ii);
	Variance[ii]->DebugDump (file, indent + 2);
    }
}

#if PHASE_EXEC_LIB
boolean EVO_Axis::
Execute (int step, int which_variance)
{
   Region_Timer rt( "EVO_Axis::Execute", __FILE__, __LINE__, this );
    TIMESTAMP_SECTION ("EVO_Axis::Execute()");
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    TIMESTAMP ("CheckSem()");

    // LTXun20396 - This is so post process expression user functions can find out 
    // what step is being executed for logging, etc.
    CurrentStep = step;
    
    boolean rval  = FALSE;
    if (which_variance == -1)
        // A -1 indicates to execute them all
    {
	for (int ii = 0; ii < NumVariances; ii++)
	{
	    if (!(rval = Variance[ii]->Execute (step)))
	    {
		char errbuf[256];
		sprintf (errbuf,
			 "Axis %s, Variance %d has inconsistency, cannot continue execution",
			 EV_NS(GetName ()), ii);
		tr_error_handler (CONTINUE, AXIS, TR,
				  "ERROR_1_STR", 0, __FILE__,
				  __LINE__, errbuf);
		break;
	    }
	    TIMESTAMP ("GetVariancePtr()->Execute()");
	}
    }
    else
    {
	rval = Variance[which_variance]->Execute (step);
	TIMESTAMP ("GetVariancePtr()->Execute()");
	EV_WARNING2 (rval,
		     "Axis %s, Variance %d has inconsistency, cannot continue execution",
		     GetName (), which_variance);
    }
    TR_DEBUG4 (AXIS, BIT_27, FALSE,
	       "EXIT  EVO_Axis::Execute(step=%d,which_variance=%d)=%s, this=%s",
	       step, which_variance, BooleanName (rval), Id ());
    return rval;
}

boolean EVO_Axis::
Execute (Expr const & step, int which_variance)
{
    Region_Timer rt( "EVO_Axis::Execute", __FILE__, __LINE__, this );
    TIMESTAMP_SECTION ("EVO_Axis::Execute()");
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    TIMESTAMP ("CheckSem()");

    // LTXun20396 - This is so post process expression user functions can find out 
    // what step is being executed for logging, etc.
    CurrentStep = -1;

    boolean rval  = FALSE;
    // A -1 indicates to execute them all
    if (which_variance == -1)
    {
    for (int ii = 0; ii < NumVariances; ii++)
    {
        if (!(rval = Variance[ii]->Execute (step)))
        {
            char errbuf[256];
            sprintf (errbuf,
               "Axis %s, Variance %d has inconsistency, cannot continue execution",
               EV_NS(GetName ()), ii);
            tr_error_handler (CONTINUE, AXIS, TR,
              "ERROR_1_STR", 0, __FILE__,
              __LINE__, errbuf);
            break;
        }
        TIMESTAMP ("GetVariancePtr()->Execute()");
    }
    }
    else
    {
    rval = Variance[which_variance]->Execute (step);
    TIMESTAMP ("GetVariancePtr()->Execute()");
    EV_WARNING2 (rval,
       "Axis %s, Variance %d has inconsistency, cannot continue execution",
       GetName (), which_variance);
    }
    TR_DEBUG3 (AXIS, BIT_27, FALSE,
        "EXIT  EVO_Axis::Execute(step=expr,which_variance=%d)=%s, this=%s",
        which_variance, BooleanName (rval), Id ());
    return rval;
}

boolean EVO_Axis::
Reduce (EV_Mcl & mcl)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    boolean rval = TRUE;
    for (int ff = 0; rval && (ff < NumVariances); ff++)
    {
	rval = Variance[ff]->Reduce(mcl);
    }
    TR_DEBUG3 (AXIS, BIT_28, FALSE,
	       "EXIT  EVO_Axis::Reduce(mcl=%s)=%d,this=%s",
	       mcl.Id (), rval, Id ());
    return rval;
}

void EVO_Axis::
Setup(bool setupInternal)
{
    for (int ii = 0; ii < NumVariances; ii++)
    {
        Variance[ii]->Setup(setupInternal);
    }

    // LTXun20396 - if we have this expression then if it NeedsParse, change it so
    // it will reparse and set the valid flag based on the parse status.
    // This is being done so that the callers of EvaluatePostProcessExpr(), who
    // will be calling it after the execution of each axis step, can avoid calling
    // it if it is not valid, and hence avoid multiple errors
    Expr *PostExpr = PostProcessExpr.dref ();
    if (PostExpr != NULL) {
	if (PostExpr->NeedsParse()) {
	    const char *estr = PostProcessExpr->GetString();
	    char buff1[8192];
	    if (estr != NULL)
	    	strcpy (buff1, estr);
      	    PostProcessExprValid = PostProcessExpr->Change((estr != NULL) ? buff1 : "");
	}
    	// This is so the evaluation of the PostProcessExpr can get access to this axis
    	// to get logging info etc.
    	ev_RunTime.RegisterAxis(this);
    	ev_RunTime.SetCharEvent(EVS_CHAR_SETUP_EVENT);
    	EvaluatePostProcessExpr();
    	ev_RunTime.SetCharEvent(EVS_CHAR_EXECUTION);
    }
}


void EVO_Axis::
EvaluatePostProcessExpr()
{
  if (!PostProcessExpr.IsNull()) {
    ev_RunTime.SetActiveAxis (this);
    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
    for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next())
    	PostProcessExpr->GetValue(site);
  }
}


void EVO_Axis::
Cleanup()
{
    // Reset all the stuff we set up for the new post porcess expr users
    // The variance object is actually registered by each separate Axis user,
    // e.g. Search, Plot, etc. We unregister here for convenience.
    Expr *PostExpr = PostProcessExpr.dref ();
    if (PostExpr != NULL) {
    	ev_RunTime.SetCharEvent(EVS_CHAR_RESTORE_EVENT);
    	EvaluatePostProcessExpr();
    	ev_RunTime.SetCharEvent(EVS_CHAR_EXECUTION);
    	ev_RunTime.UnregisterAxis(this);
    }
    ev_RunTime.UnregisterAxis(this);
    CurrentStep = -1;

    for (int ii = 0; ii < NumVariances; ii++)
    {
        Variance[ii]->Cleanup();
    }
}

void EVO_Axis::
SaveState()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    for (int ff = 0; ff < NumVariances; ff++)
	Variance[ff]->SaveState();

    HaveSavedState = true;
}

bool EVO_Axis::
RestoreState()
{
    if (!HaveSavedState) return false;

    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    for (int ff = 0; ff < NumVariances; ff++)
	Variance[ff]->RestoreState();

    HaveSavedState = false;
    return true;
}

double EVO_Axis::GetStartValue(int which_var, int site)
{
    if (which_var < NumVariances)
        return Variance[which_var]->GetStartValue(site);
    else
        return TR_NO_FLOAT;
}

double EVO_Axis::GetStopValue(int which_var, int site)
{
    if (which_var < NumVariances)
        return Variance[which_var]->GetStopValue(site);
    else
        return TR_NO_FLOAT;
}

const char * EVO_Axis::GetVarianceUnit(int which_var)
{
    if (which_var < NumVariances)
        return Variance[which_var]->GetVarianceUnit();
    else
        return "";
}
 
double EVO_Axis::GetValue(int which_var, int site)
{
    if (which_var < NumVariances)
        return Variance[which_var]->GetValue(site);
    else
        return TR_NO_FLOAT;
}

#endif



#if AXIS_TM_COMPAT

Expr* EVO_Axis::
GetStartPtr(int which_var)
{
    if (which_var < NumVariances)
        return (Expr*)(Variance[which_var]->GetStartExpr());
    else
        return NULL;
}

Expr* EVO_Axis::
GetStopPtr(int which_var)
{
    if (which_var < NumVariances)
        return (Expr*)(Variance[which_var]->GetStopExpr());
    else
        return NULL;
}


int EVO_Axis::
GetNumSendTos(int which_var) const
{
    if (which_var < NumVariances)
        return Variance[which_var]->GetNumVariables();
    else
        return 0;
}

const char* EVO_Axis::
GetSendTo(int which_var, int variable) const
{
    if (which_var < NumVariances)
        return Variance[which_var]->GetVariableName(variable);
    else
        return NULL;
}

boolean EVO_Axis::
ChangeFilter(int var, const char* filter)
{
    if (var < NumVariances)
        return Variance[var]->SetPinFilter(filter);
    else
        return FALSE;
}

EV_Pgid EVO_Axis::
GetFilterPgid (int var) const
{
    if (var < NumVariances)
        return Variance[var]->GetPinFilterPgid();
    else
        return EV_Pgid::NIL;
}


#endif

void EVO_Axis::SaveFilter(int which)
{
  if (which < NumVariances)
    Variance[which]->SavePinFilter();
}

boolean EVO_Axis::RestoreFilter(int which)
{
  if (which < NumVariances)
    return Variance[which]->RestorePinFilter();
  else
    return FALSE;
}


void EVO_Axis::HardReset__vtl()
{
  for (int ii = 0; ii < NumVariances; ii++)
    Variance[ii]->RestorePinFilter();
}

boolean EVO_Axis::
ReadyToExecute__vtl() const
{
  boolean ret = (NumVariances > 0) ? TRUE : FALSE;
  for (int ii = 0; ii < NumVariances; ii++)
    if (Variance[ii]->IsExecutable() == FALSE)
      ret = FALSE;
  return ret;
}

// PURPOSE: Set Child object pointer to NULL as it was being deleted.
// RECEIVE: BaseStatusObj * childobj - the child object being deleted.
//          const EVO_Status &status - status of the ancestor object in EVO_Status.
//          EVO_StatusData* data - data of the ancesor object in EVO_StatusData.
void EVO_Axis::
SetAncChange__vtl(BaseStatusObj * childobj, 
		  const EVO_Status &status,
		  EVO_StatusData* the_data)
{
    TR_DEBUG1(AXIS,BIT_1,FALSE, "ENTER Axis::SetAncChange__vtl(), this = %s", Id());
    
    if(( status.IsChangeBitSet( EVO_Status::DeletedSubObj )) ||
       ( status.IsChangeBitSet( EVO_Status::ChangedSubObj )))
    {
      // When doing a destruct (not overlay), the_obj is the
      // object being deleted.  However, for overlay, the_obj
      // is a_NullSymbol replacing old object.
      const BaseSymbol* oldobj = ( const BaseSymbol* )childobj;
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

      if(atype == EV_PARAM && newobj != NULL)
         for (int vindex = 0; vindex < NumVariances; vindex++)
         {  // check each variance to see if it uses this parameter 
            found = FALSE;
            EVO_ParameterVariance* parameter_variance = Variance[vindex]->CastToParameterVariance();
            if (parameter_variance != NULL)
            {
               int num_parameters = parameter_variance->NumParameters();
               for( int pindex = 0; !found && pindex < num_parameters; pindex++ )
               {
                  EVO_Parameter* param = parameter_variance->GetParameter(pindex);
                  if (param == oldobj)
                        parameter_variance->ChangeParameter((EVO_Parameter*)newobj, pindex);
               }
	      
            }
         }
      else if(( atype == EV_PARAM ) && !newobj ) // parameter is being deleted
         for( int vindex = 0; vindex < NumVariances; vindex++ )
         {  // check each variance to see if it uses this parameter 
            EVO_ParameterVariance* parameter_variance =
               Variance[vindex]->CastToParameterVariance();
            if( parameter_variance != NULL )
               parameter_variance->DelParameter( (EVO_Parameter*)oldobj );
         }
      
    } // end if status.IsChangeBitSet
    TR_DEBUG0(AXIS, BIT_1, FALSE,   "EXIT EVO_Axis::SetAncChange__vtl()");
}

