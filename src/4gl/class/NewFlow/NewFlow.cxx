//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Fannie Ho
// Module: NewFlow.cxx
// Created: Oct 17, 1994
// Description: This file contains member functions of class ev_FlowTimers,
//              ev_SpecPair and EVO_Flow.
// History:
//   04-07-97  RST  Added AutoProfiler.
//

#include <TestProg.hxx>

#include <Profiler/Region_Timer.hxx>
#include <RunTimeData.hxx>
#include <UTL_ModelInterface.h>
#include "UTL_FunctionCall.h"
#include "EventsAPI.h"
#include "encryption/EncryptionInterface.h"

const char* FLOW_LOOP_EXPR	      = "Loop"; 
const char* FLOW_CUMULATIVE_TIME_EXPR = "CumulativeTime";
const char* FLOW_LASTEXEC_TIME_EXPR   = "LastExecTime";
const char* FLOW_ENABLE_TIMERS_EXPR   = "EnableTimers";
const char* FLOW_CATNUM_EXPR	      = "CatNum"; 

extern VIntArray *evH_PatternIdArray;	// Found in globals.cxx


inline
const SharedString* 
EVO_Flow::GetSharedString(const char* string)
{
    return EV_CURTP->GetSharedStringTable().Submit(EV_NEW_FLOW, string);
}
inline
const SharedString* 
ev_FlowTimers::GetSharedString(const char* string)
{
   return EV_CURTP->GetSharedStringTable().Submit(EV_NEW_FLOW, string);
}
inline
const SharedString* 
ev_SpecPair::GetSharedString(const char* string)
{
    return EV_CURTP->GetSharedStringTable().Submit(EV_NEW_FLOW, string);
}

void EVO_Flow::SetProgramConfig (const UTL_FunctionCall *programConfig)
{
    // Notify UIPC clients of children change
    LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

    if (!ProgramConfig.IsNull())
       ProgramConfig.dref()->DelAncestor(this);

        
    if (programConfig) {
       ProgramConfig = *programConfig;
       ProgramConfig->AddAncestor(this);
    }
    else
       ProgramConfig.SetNull();
}

const UTL_FunctionCall *EVO_Flow::GetProgramConfig()
{
    return ProgramConfig.dref();
}

/*************************************************************************
              class ev_FlowTimers
 *************************************************************************/

ev_FlowTimers::
ev_FlowTimers(BaseSymbol* parent) :
  BaseSharedObject(),
  Parent(*parent),
  EnableTimers(*parent, GetSharedString(FLOW_ENABLE_TIMERS_EXPR)),
  LastExecTimer(),
  LastExecTime(*parent, GetSharedString(FLOW_LASTEXEC_TIME_EXPR)),
  CumulativeTimer(),
  CumulativeTime(*parent, GetSharedString(FLOW_CUMULATIVE_TIME_EXPR))
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_ASSERT0(parent != NULL,
	       "ev_FlowTimers::ev_FlowTimers: parent = NULL");
    TR_DEBUG2(NEW_FLOW, BIT_20, FALSE,
	      "ENTER ev_FlowTimers::ev_FlowTimers(parent = %s): this = %s",
	      parent->Id(), Id());
    
    EnableTimers.FixType(EXPR_BOOLEAN);
    EnableTimers.Change("TRUE");

    LastExecTime.JamType("S");
    LastExecTime.SetOutputExpr();
    LastExecTime.Change("#");
    LastExecTime.Jam(0.0);
    LastExecTime.SetStatusFlag(FIXED_LIMITED_PERSISTANCE);
    LastExecTime.SetPersistance(PERSIST_DEVICE);

    CumulativeTime.JamType("S");
    CumulativeTime.SetOutputExpr();
    CumulativeTime.Change("#");
    CumulativeTime.Jam(0.0);

    TR_DEBUG0(NEW_FLOW, BIT_20, FALSE,
	      "EXIT ev_FlowTimers::ev_FlowTimers(parent)");
}

ev_FlowTimers::
ev_FlowTimers(BaseSymbol* parent, const SharedString *s1) :
  BaseSharedObject(),
  Parent(*parent),
  EnableTimers(*parent, s1, GetSharedString(FLOW_ENABLE_TIMERS_EXPR)),
  LastExecTimer(),
  LastExecTime(*parent, s1, GetSharedString(FLOW_LASTEXEC_TIME_EXPR)),
  CumulativeTimer(),
  CumulativeTime(*parent, s1, GetSharedString(FLOW_CUMULATIVE_TIME_EXPR))
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_ASSERT0(parent != NULL,
	       "ev_FlowTimers::ev_FlowTimers: parent = NULL");
    EV_ASSERT0(s1 != NULL,
	       "ev_FlowTimers::ev_FlowTimers: s1 = NULL");
    TR_DEBUG3(NEW_FLOW, BIT_20, FALSE,
	      "ENTER ev_FlowTimers::ev_FlowTimers(parent = %s, s1 = %s): this = %s",
	      parent->Id(), s1->Id(), Id());

    EnableTimers.FixType(EXPR_BOOLEAN);
    EnableTimers.Change("TRUE");

    LastExecTime.JamType("S");
    LastExecTime.SetOutputExpr();
    LastExecTime.Change("#");
    LastExecTime.Jam(0.0);
    LastExecTime.SetStatusFlag(FIXED_LIMITED_PERSISTANCE);
    LastExecTime.SetPersistance(PERSIST_DEVICE);

    CumulativeTime.JamType("S");
    CumulativeTime.SetOutputExpr();
    CumulativeTime.Change("#");
    CumulativeTime.Jam(0.0);

    TR_DEBUG0(NEW_FLOW, BIT_20, FALSE,
	      "EXIT ev_FlowTimers::ev_FlowTimers(parent, s1)");
}

ev_FlowTimers::
~ev_FlowTimers()
{
    TR_DEBUG1(NEW_FLOW, BIT_20, FALSE,
	      "ev_FlowTimers::~ev_FlowTimers(): this = %s",
	      Id());    
}

void ev_FlowTimers::
SetEnableTimers(boolean yes_no)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);    
    TR_DEBUG2(NEW_FLOW, BIT_22, FALSE,
	      "ev_FlowTimers::SetEnableTimers(yes_no = %s): this = %s",
	      BooleanName(yes_no), Id());

    EnableTimers.Change(BooleanName(yes_no));
}
    
boolean ev_FlowTimers::
GetEnableTimers() const
{
    boolean rval = boolean(EnableTimers.GetValue());
    
    TR_DEBUG2(NEW_FLOW, BIT_22, FALSE,
	      "ev_FlowTimers::GetEnableTimers(): returning %s, this = %s",
	      BooleanName(rval), Id());
    
    return rval;
}

const Expr* ev_FlowTimers::
GetEnableTimersExpr() const
{
    TR_DEBUG2(NEW_FLOW, BIT_22, FALSE,
	      "ev_FlowTimers::GetEnableTimersExpr(): returning %s, this = %s",
	      EnableTimers.Id(), Id());
    
    return &EnableTimers;
}

Expr* ev_FlowTimers::
GetLastExecTimeExpr()
{
    TR_DEBUG2(NEW_FLOW, BIT_23, FALSE,
	      "ev_FlowTimers::GetLastExecTimeExpr(): returning %s, this = %s",
	      LastExecTime.Id(), Id());
	      
    return &LastExecTime;
}

Expr* ev_FlowTimers::
GetCumulativeTimeExpr()
{
    TR_DEBUG2(NEW_FLOW, BIT_24, FALSE,
	      "ev_FlowTimers::GetCumulativeTimeExpr(): returning %s, this = %s",
	      CumulativeTime.Id(), Id());
    
    return &CumulativeTime;
}

void ev_FlowTimers::
ResetCumulativeTimer()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG1(NEW_FLOW, BIT_24, FALSE,
	      "ev_FlowTimers::ResetCumulativeTimer(): this = %s",
	      Id());

    CumulativeTime.Jam(0.0);
    CumulativeTimer.set(0.0);
}    

void ev_FlowTimers::
ResetTimers()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG1(NEW_FLOW,BIT_25,FALSE,
	      "ev_FlowTimers::ResetTimers(): this = %s",
	      Id());

    ResetCumulativeTimer();
    LastExecTime.Jam(0.0);
}

const eVt_timestamp& ev_FlowTimers::
StartTimers(const eVt_timestamp& time_stamp)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG1(NEW_FLOW, BIT_26, FALSE,
	      "ev_FlowTimers::StartTimers(): this = %s",
	      Id());

    LastExecTimer.synchro_start(time_stamp, 0.0);
    CumulativeTimer.synchro_start(time_stamp);

    return time_stamp;
}

eVt_timestamp ev_FlowTimers::
StopTimers()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG1(NEW_FLOW, BIT_26, FALSE,
	      "ev_FlowTimers::StopTimers(): this = %s",
	      Id());

    eVt_timestamp time_stamp = 
	LastExecTimer.synchro_stop(CumulativeTimer.synchro_stop());
    
    LastExecTime.Jam(LastExecTimer.read());
    CumulativeTime.Jam(CumulativeTimer.read());

    return time_stamp;
}

void ev_FlowTimers::
DebugDump(FILE* file, unsigned int indent) const
{
	fprintf(file, "%sev_FlowTimer: %s\n", EV_NS(Indent(indent)), EV_NS(Id()));

	BaseSymbol* parent = Parent.dref(); 
	fprintf(file, "%sParent = %s\n",
		EV_NS(Indent(indent+1)), EV_NS(parent->Id()));

	fprintf(file, "%sEnableTimers = %s\n",
		EV_NS(Indent(indent+1)), EV_NS(EnableTimers.Id()));

	ev_FlowTimers* tmp = (ev_FlowTimers* )this; 
				      // Need to do an explicit cast on this to
				      // avoid 3.0 complie error when calling
				      // eV_timer::text (not a const function).
	fprintf(file, "%sLastExecTimer = %s (%s)\n",
		EV_NS(Indent(indent+1)), EV_NS(tmp->LastExecTimer.text()), EV_NS(LastExecTime.Id()));

	fprintf(file, "%sCumulativeTimer = %s (%s)\n",
		EV_NS(Indent(indent+1)), EV_NS(tmp->CumulativeTimer.text()), EV_NS(CumulativeTime.Id()));
}




/*************************************************************************
              class ev_SpecPair
 *************************************************************************/

ev_SpecPairArray::
ev_SpecPairArray(const ev_SpecPairArray& array, BaseSymbol* parent,
		 const ev_ShmDebugInfo &debugInfo) :
  ev_SpecPairSimpleArray(debugInfo)
{
    for (int i = array.LargestDefined(); i >= 0; i--)
    {
	if (!array[i].IsNull())
	    (*this)[i] = *new(debugInfo) ev_SpecPair(*array[i].dref(), parent);
    }
}

void ev_SpecPairArray::
AddSpecPair(EVO_Spec* spec, const char* cat, BaseSymbol* parent)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_ASSERT2(spec != NULL && parent != NULL,
	       "ev_SpecPairArray::AddSpecPair: "
	       "both spec %08x and parent %08x can't be NULL",
	       spec, parent);
    TR_DEBUG4(NEW_FLOW, BIT_15, FALSE,
	      "ENTER ev_SpecPairArray::AddSpecPair"
	      "(spec = %s, cat = %s, parent = %s): this = %s",
	      spec->Id(), cat, parent->Id(), Id());
    
    int i = 0;
    for (i = 0; i <= LargestDefined(); i++)
    {
	ev_SpecPair* spec_pair = (*this)[i].dref();
	if ((spec_pair != NULL) && (spec_pair->GetSpecSheet() == spec))
	{
	    delete spec_pair;
	    (*this)[i].SetNull();
	    break;
	}
    }
    
    ev_SpecPair* spec_pair = new(GetDebugInfo()) ev_SpecPair(parent, spec, cat);
    (*this)[i] = *spec_pair;

    TR_DEBUG3(FLOW_NODE, BIT_15, FALSE,
	      "EXIT ev_SpecPairArray ::AddSpecPair(): "
	      "spec pair = %s put into array index = %d, this = %s",
	      spec_pair->Id(), i, Id());
}

void ev_SpecPairArray::
DeleteSpecPair(EVO_Spec* spec)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_ASSERT0(spec != NULL,
	       "ev_SpecPairArray::DeleteSpecPair(): spec = NULL");

    TR_DEBUG2(FLOW_NODE, BIT_15, FALSE,
	      "ev_SpecPairArray::DeleteSpecPair(spec = %s): this = %s",
	      spec->Id(), Id());
    
    for (int i = 0; i <= LargestDefined(); i++)
    {
	ev_SpecPair* spec_pair = (*this)[i].dref();
	if ((spec_pair != NULL) && (spec_pair->GetSpecSheet() == spec))
	{
	    TR_DEBUG2(FLOW_NODE, BIT_15, FALSE,
		      "\tDelete spec pair %s at array index %d",
		      spec_pair->Id(), i);
	    delete spec_pair;
	    (*this)[i].SetNull();
	}
    }
}

int ev_SpecPairArray::
ExecSpec(ExprStatusType &spec_cat_expr_status)
{
   Region_Timer rt( "ev_SpecPairArray::ExecSpec", __FILE__, __LINE__, 0 );
    
    int spec_sheet_count = 0;
    spec_cat_expr_status = (ExprStatusType)0;
    for (int i = 0; i <= LargestDefined(); i++)
    {
	ev_SpecPair* spec_pair = (*this)[i].dref();
	if (spec_pair != NULL)
	{
	    EVO_Spec* spec = spec_pair->GetSpecSheet();
	    if ((spec != NULL) && (spec->GetType() == EV_SPEC))
	    {
		Expr* cat_expr = spec_pair->GetCatNumExpr();
		ExprStatusType cat_expr_status = ((cat_expr != NULL) ? cat_expr -> GetStatusFlag() : JAMMED);
		spec->SetActiveCategory(spec_pair->GetCatNum(), cat_expr_status);
		spec_sheet_count++;
                spec_cat_expr_status = (ExprStatusType)(spec_cat_expr_status | cat_expr_status);
	    }
	    else if ((spec != NULL) && (spec->GetType() != EV_SPEC))
	    {
	      // diana, spr 80275 EVA_FlowNode::Load allows the spec in its spec
	      // pairs to be forward references. If that forward reference was never
	      // resolved then we have an EV_NULL_SYMBOL sitting here. Mark Deome
	      // says that during development it is ok to refer to objects that
	      // haven't been created yet, but we should give the user an advisory
	      // if they try to execute with an unresolved spec.
	      tr_error_handler(ADVISORY, NEW_FLOW, TR, "ERROR_3_STR", 0,
	      		       __FILE__, __LINE__,
			       "FlowNode cannot set category in Spec named: ",
			       spec->GetName(), "This Spec does not exist!!");
	    }
	}
    }
   
    return spec_sheet_count;
}

int ev_SpecPairArray::
GetCatNum(EVO_Spec* spec) const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_ASSERT0(spec != NULL,
	       "ev_SpecPairArray::GetCatNum(): spec = NULL");

    TR_DEBUG2(FLOW_NODE, BIT_16, FALSE,
	      "ENTER ev_SpecPairArray::GetCatNum(spec = %s): this = %s",
	      spec->Id(), Id());    

    int cat_num = -1;
    for (int i = 0; i <= LargestDefined(); i++)
    {
	ev_SpecPair* spec_pair = (*this)[i].dref();
	if ((spec_pair != NULL) && (spec_pair->GetSpecSheet() == spec))
	{
	    cat_num = spec_pair->GetCatNum();
	    break;
	}
    }

    TR_DEBUG2(FLOW_NODE, BIT_16, FALSE,
	      "EXIT ev_SpecPairArray::GetCatNum(spec): returning %d, this = %s",
	      cat_num, Id());
    return cat_num;
}

Expr* ev_SpecPairArray::
GetCatNumExpr(EVO_Spec* spec)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_ASSERT0(spec != NULL,
	       "ev_SpecPairArray::GetCatNumExpr(): spec = NULL");
    TR_DEBUG2(FLOW_NODE, BIT_16, FALSE,
	      "ENTER ev_SpecPairArray::GetCatNumExpr(spec = %s): this = %s",
	      spec->Id(), Id());    

    Expr* cat_expr = NULL;
    for (int i = 0; i <= LargestDefined(); i++)
    {
	ev_SpecPair* spec_pair = (*this)[i].dref();
	if ((spec_pair != NULL) && (spec_pair->GetSpecSheet() == spec))
	{
	    cat_expr = spec_pair->GetCatNumExpr();
            break;
        }
    }

    TR_DEBUG2(FLOW_NODE, BIT_16, FALSE,
	      "EXIT ev_SpecPairArray::GetCatNumExpr(): returning %s, this = %08x",
	      cat_expr, Id());

    return cat_expr;
}
   


int ev_SpecPairArray::GetNumPairs() 
{ 
  return LargestDefined() + 1; 
}


EVO_Spec* ev_SpecPairArray::GetSpec(int which) 
{ 
  if (which < 0  ||  which > GetNumPairs())
    return NULL;

  ev_SpecPair* spec_pair = (*this)[which].dref();
  if (spec_pair != NULL)
    return spec_pair->GetSpecSheet();

  return NULL;
}


int ev_SpecPairArray::GetCatNum(int which) 
{ 
  if (which < 0  ||  which > GetNumPairs()) 
    return -1;

  ev_SpecPair* spec_pair = (*this)[which].dref();
  if (spec_pair != NULL)
    return spec_pair->GetCatNum();

  return -1;
}


Expr* ev_SpecPairArray::GetCatNumExpr(int which)
{
  if (which < 0  ||  which > GetNumPairs())
    return NULL;

  ev_SpecPair* spec_pair = (*this)[which].dref();
  if (spec_pair != NULL)
    return spec_pair->GetCatNumExpr();
  
  return NULL;
}


ev_SpecPair::
ev_SpecPair(BaseSymbol* parent, EVO_Spec* spec, const char* catnum) :
  BaseSharedObject(),
  Parent(*parent),
  SpecSheet(*spec),
  CatNumExpr(*parent, GetSharedString(FLOW_CATNUM_EXPR))
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_ASSERT2(parent != NULL && spec != NULL,
	       "ev_SpecPair::ev_SpecPair: "
	       "both parent %s and spec %s can't be NULL",
	       parent, spec);
    EV_ASSERT2(parent->GetType() == EV_NEW_FLOW
	       || EVO_SharedFlowNode::IsSharedFlowNodeType(parent->GetType()),
	       "ev_SpecPair::ev_SpecPair: Illegal type %s for "
	       "parent %s,only EV_NEW_FLOW or EV_SHARED_FLOWNODE "
	       "can be the parent type of a ev_SpecPair",
	       ev_GetTypeStr(parent->GetType()), parent->Id());
    TR_DEBUG4(NEW_FLOW, BIT_10, FALSE,
	      "ENTER SpecPair::SpecPair"
	      "(parent = %s, spec = %s, catnum = %s): this = %s",
	      parent->Id(), spec->Id(), catnum, Id());

    CatNumExpr.FixType(EXPR_INTEGER);
    if (catnum != NULL)
	CatNumExpr.Change(catnum);

    SpecSheet->AddAncestor(parent);

    TR_DEBUG0(NEW_FLOW, BIT_10, FALSE,
	      "EXIT SpecPair::SpecPair()");
}

ev_SpecPair::
ev_SpecPair(const ev_SpecPair &pair, BaseSymbol* parent)
  : BaseSharedObject(),
    Parent(*parent),
    SpecSheet(pair.SpecSheet),
    CatNumExpr(pair.CatNumExpr, *parent, GetSharedString(FLOW_CATNUM_EXPR))
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);    
    EV_ASSERT0(parent != NULL,
	       "ev_SpecPair::ev_SpecPair: parent = NULL");
    EV_ASSERT2(parent->GetType() == EV_NEW_FLOW
	       || EVO_SharedFlowNode::IsSharedFlowNodeType(parent->GetType()),
	       "ev_SpecPair::ev_SpecPair: "
	       "Illegal type %s for parent %s, only EV_NEW_FLOW or "
	       "EV_SHARED_FLOWNODE can be the parent type of a ev_SpecPair",
	       ev_GetTypeStr(parent->GetType()), parent->Id());
    TR_DEBUG3(NEW_FLOW, BIT_10, FALSE,
	      "ENTER ev_SpecPair::ev_SpecPair"
	      "(pair = %s, parent = %s): this = %s",
	      pair.Id(), parent->Id(), Id());
    
    SpecSheet.dref()->AddAncestor(parent);
    
    TR_DEBUG0(NEW_FLOW, BIT_10, FALSE,
	      "EXIT ev_SpecPair::ev_SpecPair()");
}

ev_SpecPair::
~ev_SpecPair ()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG1(NEW_FLOW, BIT_10, FALSE,
	      "ENTER ev_SpecPair::~ev_SpecPair(): this = %s",
	      Id());

	CatNumExpr.Change("");
    
    SpecSheet->DelAncestor(Parent.dref());

    TR_DEBUG0(NEW_FLOW, BIT_10, FALSE,
	      "EXIT ev_SpecPair::~ev_SpecPair()");
}

EVO_Spec* ev_SpecPair::
GetSpecSheet()
{
    EVO_Spec* spec = SpecSheet.dref();

    TR_DEBUG2(NEW_FLOW, BIT_11, FALSE,
	      "ev_SpecPair::GetSpecSheet(): returning %s, this = %s",
	      spec->Id(), Id());

    return spec;
}

int ev_SpecPair::
GetCatNum() const
{
    int rval = -1;

    // diana, spr74960
    // If the FlowNode category selection expression is MultiValued, and site 1 is
    // not active, then this code was broken because it was always getting the value
    // for site 1 by default, and that would return the previous value if site 1 was
    // not active (because expr the transaction count didn't think that site needed eval)
    if (CatNumExpr.IsStatusFlagSet(MULTI_VALUED)) {
      // We do not actually support per-site category selection, so this can be 
      // MultiValued only if the value for all the sites is the same (it can end up
      // MultiValued as a side effect of referenceing another expression such as a
      // parameter with a measured value, which is promoted to MultiValued by default)
      ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
      ev_SiteNumber site = Iter.Start();

      if (!Iter.Done())   // diana, spr111301, make sure there's at least one active site
        rval = CatNumExpr.GetIntValue(site);

      boolean diffVals = FALSE;
      for (site = Iter.Next(); !Iter.Done(); site = Iter.Next()) {
	int val = CatNumExpr.GetIntValue(site);
	if (rval != val)
	  diffVals = TRUE;
      }

      if (diffVals)
	tr_error_handler(EVERROR, NEW_FLOW, TR, "ERROR_7_STR", 0, __FILE__, __LINE__,
			 "Category Selection expression:\n", CatNumExpr.GetString(),
			 "\nin TestGroup ", Parent->GetDisplayName(),
			 "is MultiValued and does not have the same value",
			 "across all sites. This is not supported. ",
			 "The value of the first active site is being used.");
    }
    else
      rval = CatNumExpr.GetIntValue();
    
    TR_DEBUG2(NEW_FLOW, BIT_12, FALSE,
	      "ev_SpecPair::GetCatNum(): returning %d, this = %s",
	      rval, Id());

    return rval;
}

Expr* ev_SpecPair::
GetCatNumExpr()
{
    TR_DEBUG2(NEW_FLOW, BIT_12, FALSE,
	      "ev_SpecPair::GetCatNumExpr(): returning %s, this = %s",
	      CatNumExpr.Id(), Id());

    return &CatNumExpr;
}

void ev_SpecPair::
DebugDump(FILE* file, unsigned int indent) const
{
	fprintf(file, "%sev_SpecPair: %s\n",
		EV_NS(Indent(indent)), EV_NS(Id()));

	BaseSymbol* bs = Parent.dref(); 
	if (bs != NULL)
	    fprintf(file, "%sParent = %s\n",
		    EV_NS(Indent(indent+1)), EV_NS(bs->Id()));

	EVO_Spec* spec = SpecSheet.dref(); 
	if (spec != NULL)
	    fprintf(file, "%sSpecSheet = %s\n",
		    EV_NS(Indent(indent+1)), EV_NS(spec->Id()));

	fprintf(file, "%sCatNumExpr = %s\n",
		EV_NS(Indent(indent+1)), EV_NS(CatNumExpr.Id()));
}



	
/*************************************************************************
              class EVO_Flow
 *************************************************************************/
bool EVO_Flow::UseCombinedBins = false;

EVO_Flow::
EVO_Flow(const char* name)
  : BaseSymbol(EV_NEW_FLOW, name),
    EntryPoint(BASE_SYMBOL_SHMINFO, 1, EVOF_LAST_EVENT),
    MaskPtr(),
    ProductionBin(BASE_SYMBOL_SHMINFO),
    ILQABin(BASE_SYMBOL_SHMINFO),
    CombinedBin(BASE_SYMBOL_SHMINFO),
    BinWithNullHardware(BASE_SYMBOL_SHMINFO),
    LoopExpr(*this, GetSharedString(FLOW_LOOP_EXPR)),
    NotifyOnTest(FALSE),
    RunNumber(0),
    FlowTimer(this),
    ValidUsage(FALSE)
{
    TR_DEBUG2(NEW_FLOW, BIT_0, FALSE,
	      "EVO_Flow::EVO_Flow(name = %s): this = %s",
	      name, Id());
    LoopExpr.FixType(EXPR_BOOLEAN);
    
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
}

EVO_Flow::
EVO_Flow(const EVO_Flow& flow)
  : BaseSymbol(flow),
    EntryPoint(flow.EntryPoint, BASE_SYMBOL_SHMINFO),
    MaskPtr(),
    ProductionBin(BASE_SYMBOL_SHMINFO, flow.ProductionBin, this),
    ILQABin(BASE_SYMBOL_SHMINFO, flow.ILQABin, this),
    CombinedBin(BASE_SYMBOL_SHMINFO),
    BinWithNullHardware(BASE_SYMBOL_SHMINFO, flow.BinWithNullHardware, this),
    LoopExpr(flow.LoopExpr, *this, GetSharedString(FLOW_LOOP_EXPR)),
    NotifyOnTest(flow.NotifyOnTest),
    RunNumber(0),
    FlowTimer(this),
    ValidUsage(FALSE)
{
    TR_DEBUG2(NEW_FLOW, BIT_0, FALSE,
	      "EVO_Flow::EVO_Flow(flow = %s): this = %s",
	      flow.Id(), Id());

    if (!flow.MaskPtr.IsNull())
    {
	MaskPtr	= *(flow.MaskPtr.dref());
	MaskPtr.dref()->AddAncestor(this);
    }

    SetProgramConfig(flow.ProgramConfig.dref());

    // 89815 AE 112107 begin
    // Links to ancestors weren't being copied in the cloned subflows.
    // 
    EVO_Flow *oldFlow = (EVO_Flow *)&flow;
    for (int ii = 0; ii < MAX_FLOW_ENTRY_POINT; ++ii) {
       EVO_SubFlow *oldSubFlow = oldFlow->GetEntryPoint(evo_flow_entry_point(ii));
       if (oldSubFlow) {
          int nAncestors = oldSubFlow->NumAncestors();
          for (int jj = 0; jj < nAncestors; ++jj) {
             EVO_SubFlow *newSubFlow = this->GetEntryPoint(evo_flow_entry_point(jj));
             if (newSubFlow) {
                newSubFlow->AddAncestor(this);
             }
          }
       }
    }
    // 
    // 89815 AE 112107 end
}

EVO_Flow::
~EVO_Flow()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG1(NEW_FLOW, BIT_0, FALSE,
	      "ENTER EVO_Flow::~EVO_Flow(): this = %s",
	      Id());

    int i = 0;
    for (i = 0; i <= EntryPoint.LargestDefined(); i++)
    {
	EVO_SubFlow* subflow = EntryPoint[i].dref(); 
	if (subflow != NULL)
	{
	    subflow->DelAncestor(this);
	    EntryPoint.Zap(i);
	}
    }
    EntryPoint.Compress();

    if (!MaskPtr.IsNull())
    {
	MaskPtr.dref()->DelAncestor(this);
	MaskPtr.SetNull();
    }

    for (i = 1; i <= ILQABin.LargestDefined(); i++)
    {
        if (!ILQABin[i].IsNull())
        {
            ILQABin[i]->DelAncestor(this);
            ILQABin.Zap(i);
        }
    }
    for (i = 1; i <= ProductionBin.LargestDefined(); i++)
    {
        if (!ProductionBin[i].IsNull())
        {
            ProductionBin[i]->DelAncestor(this);
            ProductionBin.Zap(i);
        }
    }
    ProductionBin.Compress();
    ILQABin.Compress();

    for (i = 1; i <= BinWithNullHardware.LargestDefined(); i++)
    {
	if (!BinWithNullHardware[i].IsNull())
	{
           BinWithNullHardware[i]->DelAncestor(this);
           BinWithNullHardware.Zap(i);
	}
    }
    BinWithNullHardware.Compress();

    if (current_test_program->GetActiveNewFlow() == this)
      current_test_program->ClearActiveNewFlow();
    if (current_test_program->GetDefaultNewFlow() == this)
      current_test_program->ClearDefaultNewFlow();

    if (!ProgramConfig.IsNull()) {
	ProgramConfig.dref()->DelAncestor(this);
	ProgramConfig.SetNull();
    }

    TR_DEBUG0(NEW_FLOW, BIT_0, FALSE,
	      "EXIT EVO_Flow::~EVO_Flow()");
}

void EVO_Flow::
PutEntryPoint(EVO_SubFlow* subflow_ptr, evo_flow_entry_point entry)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_ASSERT1(entry >= EVOF_ON_START && entry <= EVOF_LAST_EVENT,
	       "EVO_Flow::PutEntryPoint: Invalid entry %d",
	       entry);
    TR_DEBUG3(NEW_FLOW, BIT_1, FALSE,
	      "ENTER EVO_Flow::PutEntryPoint(subflow_ptr = %08x, entry = %d): "
	      "this = %s",
	      subflow_ptr, entry, Id());

    // Notify UIPC clients of children change
    LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

    if (!EntryPoint[entry].IsNull())
	EntryPoint[entry]->DelAncestor(this);

    if (subflow_ptr != NULL)
    {
	EntryPoint[entry] = *subflow_ptr;
	subflow_ptr->AddAncestor(this);
    }
    else
	EntryPoint[entry].SetNull();
    
    TR_DEBUG0(NEW_FLOW, BIT_1, FALSE,
	      "EXIT EVO_Flow::PutEntryPoint(subflow_ptr, entry)");
}

EVO_SubFlow* EVO_Flow::
GetEntryPoint(evo_flow_entry_point entry)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_ASSERT1(entry >= EVOF_ON_START && entry <= EVOF_LAST_EVENT,
	       "EVO_Flow::GetEntryPoint: Invalid entry = %d",
	       entry);

    EVO_SubFlow* rval = EntryPoint[entry].dref();

    TR_DEBUG3(NEW_FLOW, BIT_1, FALSE,
	      "EVO_FLOW::GetEntryPoint(entry = %d): returning %s, this = %s",
	      entry, rval->Id(), Id());

    return rval;
}

void EVO_Flow::
PutMask(EVO_Mask* mask)
{
    TR_DEBUG2(NEW_FLOW, BIT_2, FALSE,
	      "EVO_Flow::PutMask(mask = %s): this = %s",
	      ( mask ? mask->Id() : "" ), Id());

    DeleteMask();
    
    if( mask )
    {
       MaskPtr = *mask;
       mask->AddAncestor(this);

    }
}

void EVO_Flow::
DeleteMask()
{
    TR_DEBUG1(NEW_FLOW, BIT_2, FALSE,
	      "EVO_Flow::DeleteMask(): this = %s",
	      Id());
    
    if (MaskPtr.dref() != NULL)
    {
       MaskPtr.dref()->DelAncestor(this);
       MaskPtr.SetNull();
    }

}

const EVO_Mask* EVO_Flow::
GetMask() const
{
    EVO_Mask* mask = (EVO_Mask *)MaskPtr.dref();
    
    TR_DEBUG2(NEW_FLOW, BIT_2, FALSE,
	      "EVO_Flow::GetMask(): returning %s, this = %s",
	      mask->Id(), Id());
    
    return mask;
}

// added "PHASE" 5-19-95 VG
#if PHASE_EXEC_LIB 

void EVO_Flow::
ExecMask()
{
   Region_Timer rt( "EVO_Flow::ExecMask", __FILE__, __LINE__, this );
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    int count = 0;

    EVO_Mask* mask = (EVO_Mask *)MaskPtr.dref();
    if (mask != NULL)
	mask->Execute();

    TR_DEBUG2(NEW_FLOW, BIT_2, FALSE,
	      "EVO_Flow::ExecMask(): mask = %08x, this = %s",
	      mask, Id());
}
#endif

Expr* EVO_Flow::
GetLoopExpr()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG2(NEW_FLOW, BIT_3, FALSE,
	      "EVO_Flow::GetLoopExpr(): returning %s, this = %s",
	      LoopExpr.Id(), Id());
    
    return &LoopExpr;
}

void EVO_Flow::
SetNotifyOnTest(boolean notify)
{
    TR_DEBUG2(NEW_FLOW, BIT_4, FALSE,
	      "EVO_Flow::SetNotifyOnTest(notify = %s): this = %s",
	      BooleanName(notify), Id());
    
    NotifyOnTest = notify;
}

boolean EVO_Flow::GetNotifyOnTest() const
{
    return NotifyOnTest;
}

void EVO_Flow::
PutBin(EVO_Bin* bin, int site)
{
    EV_ASSERT1(site > 0,
	       "EVO_Flow::PutBin: site = %d, has to be > 0",
	       site);
    TR_DEBUG2(NEW_FLOW, BIT_5, FALSE,
	      "EVO_Flow::PutBin(bin = %s): this = %s",
	      bin->Id(), Id());

    if (!Bin()[site].IsNull()) 
        Bin()[site]->DelAncestor(this);

    if (bin != NULL)
    {
        Bin()[site] = *bin;
        CombinedBin[site] = *bin;
        bin->AddAncestor(this);
    }
    else
    {
        Bin()[site].SetNull();
        CombinedBin[site].SetNull();
    }
}

EVO_Bin* EVO_Flow::
GetBin(int site) const
{
    EV_ASSERT1(site > 0,
	       "EVO_Flow::GetBin: site = %d, has to be > 0",
	       site);

    EVO_Bin* bin = (EVO_Bin *)Bin()[site].dref();
    
    TR_DEBUG3(NEW_FLOW, BIT_5, FALSE,
	      "EVO_Flow::GetBin(site = %d): returning %s, this = %s",
	      site, bin->Id(), Id());

    return bin;
}

const EVO_Bin* EVO_Flow::GetBinWithNullHardware( int site ) const
{
   EV_ASSERT1( site > 0,
               "EVO_Flow::GetBinWithNullHardware: site = %d, has to be > 0",
               site );

   EVO_Bin* bin = (EVO_Bin*)BinWithNullHardware[site].dref();
    
   TR_DEBUG3( NEW_FLOW, BIT_5, FALSE,
              "EVO_Flow::GetBinWithNullHardware(site = %d): "
              "returning %s, this = %s", site, bin->Id(), Id() );
   return bin;
}

void EVO_Flow::PutBinWithNullHardware( EVO_Bin* bin, int site )
{
   EV_ASSERT1( site > 0, "EVO_Flow::PutBin: site = %d, has to be > 0", site );
   TR_DEBUG2( NEW_FLOW, BIT_5, FALSE,
              "EVO_Flow::PutBinWithNullHardware(bin = %s): this = %s",
	      bin->Id(), Id() );

   if( !BinWithNullHardware[site].IsNull() )
      BinWithNullHardware[site]->DelAncestor( this );

   if( bin != NULL )
   {
      BinWithNullHardware[site] = *bin;
      bin->AddAncestor( this );
   }
   else
      BinWithNullHardware[site].SetNull();
}

void EVO_Flow::
IncRunNumber()
{
  // SPR144623, 3/2013, diana
  // Added a global run number (note this really acts like a transaction count)
  // and when the SubFlow is run it now syncs its run number to the global one.
  RunNumber = EV_CURTP->GetRunNumber();

    TR_DEBUG2(NEW_FLOW, BIT_6, FALSE,
	      "EVO_Flow::IncRunNumber(): after increment = %d, this = %s",
	      RunNumber, Id());
}

int EVO_Flow::
GetRunNumber() const
{
    TR_DEBUG2(NEW_FLOW, BIT_6, FALSE,
	      "EVO_Flow::IncRunNumber(): returning %d, this = %s",
	      RunNumber, Id());
    
    return RunNumber;
}

ev_FlowTimers* EVO_Flow::
GetFlowTimer()
{
    TR_DEBUG1(NEW_FLOW, BIT_7, FALSE,
	      "EVO_Flow::GetFlowTimer(): this = %s",
	      Id());

    return &FlowTimer;
}
    
Expr* EVO_Flow::
GetLastExecTimeExpr()
{
    TR_DEBUG1(NEW_FLOW, BIT_7, FALSE,
	      "EVO_Flow::GetLastExecTimeExpr(): this = %s",
	      Id());
    
    return FlowTimer.GetLastExecTimeExpr();
}

Expr* EVO_Flow::
GetCumulativeTimeExpr()
{
    TR_DEBUG1(NEW_FLOW, BIT_7, FALSE,
	      "EVO_Flow::GetCumulativeTimeExpr(): this = %s",
	      Id());
    
    return FlowTimer.GetCumulativeTimeExpr();
}

namespace
{
    struct RestoreQAContext
    {
        RestoreQAContext()
            : WasQARunning(IsILQARunning)
        {}
        ~RestoreQAContext()
        {
            IsILQARunning = WasQARunning;
        }
        bool WasQARunning;
    };
}

bool EVO_Flow::
ChangeBin(const EVO_Bin * oldBin, EVO_Bin * newBin)
{
    RestoreQAContext qaContext;

    // A bin might be set in both the production or QA set at the same time, so search both
    // Change for Production bin set
    IsILQARunning = false;
    bool found = false;
    for( int jj = 1; jj <= ProductionBin.LargestDefined(); jj++ )
    {
        if( ProductionBin[jj].dref() == oldBin )
        {
            PutBin(newBin, jj );
            TR_DEBUG1(NEW_FLOW,BIT_1,FALSE,
            "EVO_Flow::SetAncChange__vtl() - Reset Bin Object at pos=%d", jj);
            found = true;
        }
    }

    // Change for ILQA bin set
    IsILQARunning = true;
    for( int jj = 1; jj <= ILQABin.LargestDefined(); jj++ )
    {
        if( ILQABin[jj].dref() == oldBin )
        {
            PutBin(newBin, jj );
            TR_DEBUG1(NEW_FLOW,BIT_1,FALSE,
            "EVO_Flow::SetAncChange__vtl() - Reset Bin Object at pos=%d", jj);
            found = true;
        }
    }

    // Searching both will also cover the CombinedBin set as well.


    // Change BinWithNullHardware set
    for( int jj = 1; jj <= BinWithNullHardware.LargestDefined(); ++jj )
    {
        if( BinWithNullHardware[jj].dref() == oldBin )
        {
            PutBinWithNullHardware(newBin, jj );
            TR_DEBUG1(NEW_FLOW,BIT_1,FALSE,
            "EVO_Flow::SetAncChange__vtl() - Reset Bin Object at pos=%d", jj);
            found = true;
        }
    }

    return found;
}


// PURPOSE: Set Child object pointer to NULL as it was being deleted.
// RECEIVE: BaseStatusObj * childobj - the child object being deleted.
//          const EVO_Status &status - status of the ancestor object in EVO_Status.
//          EVO_StatusData* data - data of the ancesor object in EVO_StatusData.
void EVO_Flow::
SetAncChange__vtl(BaseStatusObj * childobj, const EVO_Status &status,
                  EVO_StatusData* the_data)
{
    TR_DEBUG1(NEW_FLOW,BIT_1,FALSE,
	      "ENTER EVO_Flow::SetAncChange__vtl(), this = %s",
	      Id());
    
    if(( status.IsChangeBitSet( EVO_Status::DeletedSubObj )) ||
       ( status.IsChangeBitSet( EVO_Status::ChangedSubObj )))
    {
      // When doing a destruct (not overlay), the_obj is the
      // object being deleted.  However, for overlay, the_obj
      // is a_NullSymbol replacing old object.
      const BaseSymbol* oldobj = static_cast<const BaseSymbol*>(childobj);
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

      if( !found && ( atype == EV_SUBFLOW ))
         for( int ii = 0; !found && ( ii <= EntryPoint.LargestDefined() ); ii++ )
            if( EntryPoint[ii].dref() == oldobj )
            {
               PutEntryPoint(( EVO_SubFlow* )newobj,( evo_flow_entry_point )ii );
               found = TRUE;
            }

      if( !found && ( atype == EV_MASK ) && ( !MaskPtr.IsNull() ) &&
          ( MaskPtr.dref() == oldobj ))
      {
         PutMask(( EVO_Mask* )newobj );
         found = TRUE;
      }

      if( !found && ( atype == EV_BIN ))
      {
         found = ChangeBin(
            static_cast<const EVO_Bin*>(oldobj),
            // This shouldn't need a const_cast, but would require significant refactoring
            // to correct.
            const_cast<EVO_Bin*>(static_cast<const EVO_Bin*>(newobj))
         );
      }

      if( !found && atype == EV_FUNCTION_CALL && ProgramConfig.dref() == oldobj)
      {
         if (newobj)
            ProgramConfig = *(UTL_FunctionCall *)newobj;
         else
            ProgramConfig.SetNull();
         found = TRUE;
      }

      if (found)
         // Notify UIPC clients of children change
         LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

    } // end if status.IsChangeBitSet

    if (status.IsChangeBitSet(EVO_Status::RenameSubObj))
    {
        TR_DEBUG0(NEW_FLOW, BIT_1, FALSE,
        "In NEW_FLOW::SetAncChange__vtl(): Sending Notify Event");
        WN.Notify(BaseStatusObjPtr(childobj), EV_RENAME);

        // TODO shunter - the UIPC cache should be updated later to handle
        // subobject renames for objects not being monitored (such as the 
        // subflows in a flow, setup objects in a testgroup, etc)
        // For now, we'll send a refresh.
        LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);
    }

    TR_DEBUG0(NEW_FLOW, BIT_1, FALSE,
	      "EXIT NEW_FLOW::SetAncChange__vtl()");
}

void EVO_Flow::
DebugDump__vtl(FILE* file, unsigned int indent, const char*) const
{
	BaseSymbol::DebugDump__vtl(file, indent);
	fprintf(file, "%sDebugDump: %s\n",
		EV_NS(Indent(indent)), EV_NS(Id()));

	int i = 0;
	for (i = 0; i <= EntryPoint.LargestDefined(); i++)
	{
	    EVO_SubFlow* subflow = EntryPoint[i].dref();
	    if (subflow != NULL)
	    {
		EVResource evr(EV_FLOW);
		fprintf(file, "%sEntryPoint[%d:%s] = %s\n",
			EV_NS(Indent(indent+1)), i, EV_NS(evr.GetResourceLabel(i)),
			EV_NS(subflow->Id()));
	    }
	}

	BaseSymbol* mask = MaskPtr.dref(); 
	if (mask != NULL)
	    fprintf(file, "%sMaskPtr = %s\n",
		    EV_NS(Indent(indent+1)), EV_NS(mask->Id()));

    for (i = 1; i <= ProductionBin.LargestDefined(); i++)
    {
        BaseSymbol* bin = ProductionBin[i].dref(); 
        if (bin != NULL)
        fprintf(file, "%sBin[%d] = %s\n",
            EV_NS(Indent(indent+1)), i, EV_NS(bin->Id()));
    }
    for (i = 1; i <= ILQABin.LargestDefined(); i++)
    {
        BaseSymbol* bin = ILQABin[i].dref(); 
        if (bin != NULL)
        fprintf(file, "%sILQABin[%d] = %s\n",
            EV_NS(Indent(indent+1)), i, EV_NS(bin->Id()));
    }
	for (i = 1; i <= BinWithNullHardware.LargestDefined(); i++)
	{
	    BaseSymbol* bin = BinWithNullHardware[i].dref(); 
	    if (bin != NULL)
		fprintf(file, "%sBin[%d] = %s\n",
			EV_NS(Indent(indent+1)), i, EV_NS(bin->Id()));
	}

	fprintf(file, "%sLoopExpr = %s\n",
			EV_NS(Indent(indent+1)), EV_NS(LoopExpr.Id()));

	fprintf(file, "%sRunNumber = %d\n",
		EV_NS(Indent(indent+1)), RunNumber);

	fprintf(file, "%sFlowTimer:\n",
		EV_NS(Indent(indent+1)));
	FlowTimer.DebugDump(file, indent+2);
    
	fprintf(file, "%sEnd of EVO_Flow %s DebugDump\n",
		EV_NS(Indent(indent)), EV_NS(Id()));
}



/* *************************************************************************** */

class ConvertToAutobaseTransport : public ev_ObjectDataTransport {
public:
    EVX_CONVERT_USER_MODE convert_user_mode;
    int result;

    ConvertToAutobaseTransport (const EVO_Flow *flow = NULL) :
	ev_ObjectDataTransport (EV_NEW_FLOW, flow, CA_ConvertToAutobase) { };
    ~ConvertToAutobaseTransport () { };
};

/* *************************************************************************** */

void EVO_Flow::
#ifdef PHASE_EXEC_LIB
CustomAction__vtl(ev_ObjectDataTransport &obdt)
#else
CustomAction__vtl(ev_ObjectDataTransport &)
#endif
{
#ifdef PHASE_EXEC_LIB
    switch( obdt.GetAction() ) {
	case CA_ProgramVaidate: {
        ProgramValidateTransport &tdata = (ProgramValidateTransport&) obdt;
        // Register tdata as virtual pointer in RunTimeData object
        ev_RunTime.RegisterTransportObject(&tdata);
        // Save the current TestProgram status
        EV_TESTPROGSTATE SaveState = EV_CURTP -> GetState ();
        // Notify the start of Validation process
        EV_CURTP -> NotifyState (EV_TP_VALIDATING);

        // basically what the std::cout below says
        if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
            std::cout << "Validate Flow is only accessible in a non protected program or a protected program in remote debug." << std::endl;
        else
        {
            // Unconditional FlowWalk to make sure it does all necessary initialization
            Walk(EVg_GENERATE_WAVEFORM);

            // Keep track of patterns that went thru Validate
            VIntArray PatternIdArray (-1, 50);
            (void) PatternIdArray[50];
            evH_PatternIdArray = &PatternIdArray;

            // Call Program Validation
            tdata.result = ProgramValidate(&tdata);
        }

        // Restore back the current TestProgram status
        if (EV_CURTP -> GetState () != SaveState)
        EV_CURTP -> NotifyState (SaveState);
        // Clear tdata as virtual pointer from RunTimeData object
        ev_RunTime.RegisterTransportObject(NULL);
        // Send notification to the flowTool and testTool that Validation process is over
        EV_CURTP->GlobalUpdate(EV_GLOBAL_REFRESH, EV_END_ACTIONS + 1);
	    // clear global
	    evH_PatternIdArray = NULL;
	}
	break;
        case CA_GetCompileInfo: { 
	    GetCompileInfoTransport &tdata = (GetCompileInfoTransport&) obdt;

	    // Register tdata as virtual pointer in RunTimeData object
	    ev_RunTime.RegisterTransportObject(&tdata);
	    // Save the current TestProgram status
            EV_TESTPROGSTATE SaveState = EV_CURTP -> GetState ();
	    // Notify the start of Validation process
	    EV_CURTP -> NotifyState (EV_TP_VALIDATING);

        // basically what the std::cout below says
        if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
            std::cout << "Resource Report is only accessible in a non protected program or a protected program in remote debug." << std::endl;
        else
        {
            // Unconditional FlowWalk to make sure it does all necessary initialization
            Walk(EVg_GENERATE_WAVEFORM);

            // Keep track of patterns that went thru this process
            VIntArray PatternIdArray (-1, 50);
            (void) PatternIdArray[50];
                // not sure if this evH_PatternIdArray stuff (next instruction) is really necessary here
                // this code was copied from the "CA_ProgramVaidate" case above
            evH_PatternIdArray = &PatternIdArray;

            tdata.result = GetCompileInfo(&tdata);
        }

	    // Restore back the current TestProgram status
	    if (EV_CURTP -> GetState () != SaveState)
		EV_CURTP -> NotifyState (SaveState);
	    // Clear tdata as virtual pointer from RunTimeData object
	    ev_RunTime.RegisterTransportObject(NULL);
	    // Send notification to the flowTool and testTool that Validation process is over
	    EV_CURTP->GlobalUpdate(EV_GLOBAL_REFRESH, EV_END_ACTIONS + 1);

	    // clear global
	    evH_PatternIdArray = NULL;
	}
	break;
	case CA_ConvertToAutobase: {
	    ConvertToAutobaseTransport &tdata = (ConvertToAutobaseTransport &) obdt;
	    // Register tdata as virtual pointer in RunTimeData object
	    ev_RunTime.RegisterTransportObject (&tdata);
	    // Save the current TestProgram status
	    EV_TESTPROGSTATE SaveState = EV_CURTP -> GetState ();
	    // Call ConvertToAutobase
	    tdata.result = ConvertToAutobase (tdata.convert_user_mode);
	    if (EV_CURTP -> GetState () != SaveState)
		EV_CURTP -> NotifyState (SaveState);
	    // Clear tdata as virtual pointer from RunTimeData object
	    ev_RunTime.RegisterTransportObject (NULL);
	}
	break;
	default:
	    EV_ASSERT1 (FALSE, "Transport of unknown action ID %d.", obdt.GetAction());
	    break;
    }
#endif
}

boolean EVO_Flow::
ValidLicenseUsage() const
{
    return ValidUsage;
}

// ---------------------------------------------------------------------------
boolean EVO_Flow::
ProgramValidate(ProgramValidateTransport *trans_obj)
{
#if defined(PHASE_EXEC_LIB)
    // Validate the same channel assignment in Adapterboard
    EVC_ProgramValidation validate = trans_obj->validate;
    EVC_HeaderType header_type = trans_obj->header_type;
    if (validate & EVC_PKG_SAMEPIN_ASSIGN) {
        Loadboard *ALB = (Loadboard *)EV_CURTP -> GetActiveLoadboard();
	if (ALB)
            ALB->ReportDupTCAssignment(header_type);
    }
    // Temporary storage for the return value
    boolean return_val = FALSE;
    // Save the current FlowNode context
    EVO_FlowNode* curr_flow = EV_CURTP->GetActiveEVOFlowNode();
    Walk(EVg_PROGRAM_VALIDATION);
    // Restore the FlowNode context
    EV_CURTP->SetActiveEVOFlowNode(curr_flow);
    if (trans_obj->abort == TRUE) {
	return_val = FALSE;
    } else {
	return_val = trans_obj->result;
    }
    return return_val;
#elif defined(PHASE_EV_LIB)
    // Temporary storage for the return value
    boolean return_val = FALSE;
    // Clear out all semaphores so that Ghost can get them for the other side
    //   (when it passes out of scope, it will re-allocate all the semaphores it had)
    SharedMemory::reverse_lock reverseShmMutex;
    if (trans_obj->ExecuteSync() == FALSE) {
	return_val = FALSE;
    } else {
	return_val = trans_obj->result;
    }
    return return_val;
#endif
}

boolean EVO_Flow::
GetCompileInfo(GetCompileInfoTransport *trans_obj)
{
#if defined(PHASE_EXEC_LIB)
        // Temporary storage for the return value
        boolean return_val = FALSE;
        // Save the current FlowNode context
        EVO_FlowNode* curr_flow = EV_CURTP->GetActiveEVOFlowNode();
        // Bring the PWT system up to date
        EVO_Flow::UpdatePWT ();

        if (curr_flow != NULL)
          curr_flow -> SetProgramValidateHeaderDisplayed(FALSE);
        Walk(EVg_TESTER_RESOURCE_REPORT);

        const char* onStartSubFlowName(NULL);
        EVO_Flow *activeNewFlow = (EVO_Flow *) EV_CURTP -> GetActiveNewFlow ();
        if(activeNewFlow != NULL) {
            EVO_SubFlow* onStartSubFlow = activeNewFlow-> GetEntryPoint((evo_flow_entry_point)(EVOF_ON_START));
            if(onStartSubFlow != NULL) { 
                onStartSubFlowName = onStartSubFlow->GetName();
            }
        }
        UTL_SyncReference_PatternTriggerReport(UTL::StringS(onStartSubFlowName));

        // Restore the FlowNode context
        EV_CURTP->SetActiveEVOFlowNode(curr_flow);
	return_val = trans_obj->result;
        return return_val;
#elif defined(PHASE_EV_LIB)
	// Temporary storage for the return value
	boolean return_val = FALSE;
	
	// Save the current FlowNode context
	EVO_FlowNode* curr_flow = EV_CURTP->GetActiveEVOFlowNode();

	// Send the request and get the return value
	if( trans_obj->ExecuteSync() == FALSE ) {
	    return_val = FALSE;
	} else {
	    return_val = trans_obj->result;
	}

	// Restore the FlowNode context
	EV_CURTP->SetActiveEVOFlowNode(curr_flow);

	return return_val;
#endif
}

int EVO_Flow::
ConvertToAutobaseInterface (EVX_FLOW_WALK_MODE flow_walk_mode, EVX_CONVERT_USER_MODE convert_user_mode)
{
    int ret_value = 0;
    if (flow_walk_mode == EVX_TEST_PROGRAM_SCOPE) {

    }
    else {
	EVO_Flow *flow = (EVO_Flow *) EV_CURTP -> GetActiveNewFlow ();
	if (flow != NULL) {
	    ret_value = flow -> ConvertToAutobase (convert_user_mode);
	}
    }
    return (ret_value);
}

int EVO_Flow::
ConvertToAutobase (EVX_CONVERT_USER_MODE convert_user_mode)
{
    int ret_value = 0;
#if defined(PHASE_EXEC_LIB)
    // Save the current FlowNode context
    EVO_FlowNode *curr_flow = EV_CURTP->GetActiveEVOFlowNode();
    // Setup generic flow walk to convert to AutoBaser period for all active PSeq objects
    EV_CURTP -> GenericWalkSetup (ev_GWS_ConvertToAutobase, EV_PAT_SEQ);
    // Setup generic flow flags for executing Specs and Masks, as well as process unique PSeq objects.
    EV_CURTP -> SetGenericWalkExecuteFlags ((ev_GenericWalkExecute) (ev_GWE_ExecSpecs | ev_GWE_ExecMasks | ev_GWE_ProcessUniq));
    // Before initiating walk, do the global setup and result
    EVO_Flow::ConvertUserMode = convert_user_mode;
    EVO_Flow::NumPSeqConvertedToAutobase = 0;	// Reset it to zero before the FlowWalk
    // Do the actual generic flow walk to convert to AutoBAse for all PSeq objects in current active flow
    Walk (EVg_GENERIC_WALK);
    // Restore the FlowNode context
    EV_CURTP->SetActiveEVOFlowNode(curr_flow);
    ret_value = EVO_Flow::NumPSeqConvertedToAutobase;
    EVO_Flow::NumPSeqConvertedToAutobase = 0;	// Reset it back to zero
#elif defined(PHASE_EV_LIB)
    // Clear out all semaphores so that Ghost can get them for the other side
    //   (when it passes out of scope, it will re-allocate all the semaphores it had)
    SharedMemory::reverse_lock reverseShmMutex;
    ConvertToAutobaseTransport *trans_obj = new(BASE_SHMINFO) ConvertToAutobaseTransport (this);
    if (trans_obj != NULL) {
	trans_obj -> convert_user_mode = convert_user_mode;
	trans_obj -> result = 0;
	if (trans_obj -> ExecuteSync () == TRUE) {
	    ret_value = trans_obj -> result;
	}
	delete trans_obj;
    }
#endif
    return (ret_value);
}

void EV_FlowBranchStack::Pop(int& state, ev_SiteInfo& sites)
{
	EV_ASSERT0(!Empty(), "Flow branch stack is empty, illegal Pop()");
	state = Stack[Top].State;
	sites = Stack[Top].Sites;
	Top--;
}


void EV_FlowBranchStack::Push(int state, const ev_SiteInfo& sites)
{
 	EV_ASSERT0(!Full(), "Flow branch stack is full, illegal Push()");
	Top++;
	Stack[Top].State = state;
	Stack[Top].Sites = sites;
}

