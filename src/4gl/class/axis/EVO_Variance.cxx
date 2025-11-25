//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_Variance.cxx
// Created: May 04, 1995
// Description:
//

#include <TestProg.hxx>
#include <Axis.hxx>

void EVO_Variance::
Notify()
{
    EVO_Axis *axis = GetParent();
    if (axis != NULL) {
    	axis->Notify(EV_AXIS);
	axis->IncTransactionCount();
    }
}

const SharedString* EVO_Variance::
GetSharedString(const char*string)
{
    return EV_CURTP->GetSharedStringTable().Submit (EV_AXIS, string);
}

const SharedString* EVO_Variance::
StartName()
{
    return GetSharedString("Start");
}

const SharedString* EVO_Variance::
StopName()
{
    return GetSharedString("Stop");
}

const SharedString* EVO_Variance::
IncrementName()
{
    return GetSharedString("Increment");
}

const SharedString* EVO_Variance::
FunctionName()
{
    return GetSharedString("Function");
}

const SharedString* EVO_Variance::
PinFilterName()
{
    return GetSharedString("PinFilter");
}


EVO_VarianceArray::
EVO_VarianceArray(const EVO_VarianceArray& other, BaseSymbol* parent,
		  const ev_ShmDebugInfo &debugInfo)
  : EVO_VarianceSimpleArray(debugInfo)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    int num = other.LargestDefined() + 1;
    for (int ii = 0; ii < num; ii++)
    {
        (*this)[ii] = *EVO_Variance::NewVariance(other[ii].dref(), parent, debugInfo);
    }
}

EVO_Variance::
EVO_Variance(VarianceType type, const char* tag, BaseSymbol* parent)
  : BaseSharedObject(),
    Parent(*parent),
    Tag(tag, BASE_SHARED_SHMINFO),
    Type(type),
    Function(*parent, &Tag, FunctionName()),
    PinFilter(parent, &Tag, PinFilterName()),
    SavedPinFilterExpr(),
    Executable(FALSE),
    PinFilterCached(FALSE)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    Function.SetOutputExpr();
    Function.JamType(EXPR_INTEGER);
    Function.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                        | SYSTEM_DEFAULTED_VALUE));

    PinFilter.FixType(EXPR_PIN);
    PinFilter.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                         | SYSTEM_DEFAULTED_VALUE));
}

EVO_Variance::
EVO_Variance(const EVO_Variance& other, BaseSymbol* parent)
  : BaseSharedObject(),
    Parent(*parent),
    Tag(other.Tag),
    Type(other.Type),
    Function(other.Function, *parent, &Tag, EVO_Axis::GetSharedString("Function")),
    PinFilter(other.PinFilter, parent, &Tag, EVO_Axis::GetSharedString("Filter")),
    SavedPinFilterExpr(other.SavedPinFilterExpr, BASE_SHARED_SHMINFO),
    Executable(FALSE),
    PinFilterCached(FALSE)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
}

EVO_Variance::
EVO_Variance(const EVO_Variance& other, BaseSymbol* parent, const char *tag)
  : BaseSharedObject(),
    Parent(*parent),
    Tag(tag, BASE_SHARED_SHMINFO),
    Type(other.Type),
    Function(other.Function, *parent, &Tag, EVO_Axis::GetSharedString("Function")),
    PinFilter(other.PinFilter, parent, &Tag, EVO_Axis::GetSharedString("Filter")),
    SavedPinFilterExpr(other.SavedPinFilterExpr, BASE_SHARED_SHMINFO),
    Executable(FALSE),
    PinFilterCached(FALSE)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
}

EVO_Variance::
~EVO_Variance()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
}


const char* EVO_Variance::
GetFunction() const  // hacked 5-19-95 VG
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    return Function.DisplayCell();
}

const char* EVO_Variance::
GetFunction(ev_ExprDisplayMode mode) const
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    return Function.DisplayCell(mode);
}

boolean EVO_Variance::
BuildFunction(const char* start_name,
              const char* stop_name,
              const char* inc_name,
              const char* steps_name,
              const char* function)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    Executable = FALSE; 

    if (function != NULL)
        Executable = Function.Change(function);
    else
    {
        if (steps_name == NULL)
            return Executable;
        
        int count = ((start_name == NULL)
                     + (stop_name == NULL)
                     + (inc_name == NULL));
                    
        std::string funct;
        if (count == 1)
            // This means that two of "start, stop and increment" are valid values,
            // so find out which one isn't and build the function accordingly.
        {
            if (start_name == NULL)
            {
                funct = std::string("(") + EV_NS(stop_name)
                      + ")-#*("          + EV_NS(inc_name)
                      + ")";
            }
            else if (stop_name == NULL)
            {
                funct = std::string("(") + EV_NS(start_name)
                      + ")+#*("          + EV_NS(inc_name)
                      + ")";
            }
            else if (inc_name == NULL)
            {
                funct = std::string("(") + EV_NS(start_name)
                      + ")+#*(("         + EV_NS(stop_name)
                      + "-"         + EV_NS(start_name)
                      + ")/(max(1," + EV_NS(steps_name)
                      + ")))";
            }
        }
        else if (count == 2)
        {
            if (start_name != NULL)
            {
                funct = EV_NS(start_name);
            }
            if (stop_name != NULL)
            {
                funct = EV_NS(stop_name);
            }
        }
        Executable = Function.Change(funct.c_str());
    }
    return Executable;
}

const char* EVO_Variance::
GetNumberOfSteps(ev_ExprDisplayMode mode) const
{
    return GetParent()->GetNumberOfSteps(mode);
}

const Expr* EVO_Variance::
GetNumberOfStepsExpr() const
{
    return GetParent()->GetNumberOfStepsExpr();
}

boolean EVO_Variance::
v_Setup()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    return TRUE;
}

bool EVO_Variance::v_Setup(bool setupInternal)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    return v_Setup();
}

boolean EVO_Variance::
v_Execute(int)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    return FALSE;
}

boolean EVO_Variance::
v_Execute(Expr const &)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    return FALSE;
}

boolean EVO_Variance::
v_Cleanup()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    return TRUE;
}

boolean EVO_Variance::
v_Reduce(EV_Mcl&)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    return FALSE;
}

void EVO_Variance::
v_SaveState()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

}

void EVO_Variance::
v_RestoreState()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

}

EVO_ParameterVariance* EVO_Variance::
v_CastToParameterVariance()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    return NULL;
}

EVO_ExprVariance* EVO_Variance::
v_CastToExprVariance()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    return NULL;
}

EVO_SpecVariance* EVO_Variance::
v_CastToSpecVariance()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    return NULL;
}

EVO_RelativeVariance* EVO_Variance::
v_CastToRelativeVariance()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    return NULL;
}

const char* EVO_Variance::
v_GetStart(ev_ExprDisplayMode) const
{
    return NULL;
}

const char* EVO_Variance::
v_GetStop(ev_ExprDisplayMode) const
{
    return NULL;
}

const char* EVO_Variance::
v_GetIncrement(ev_ExprDisplayMode) const
{
    return NULL;
}

const Expr* EVO_Variance::
v_GetStartExpr() const
{
    return NULL;
}

const Expr* EVO_Variance::
v_GetStopExpr() const
{
    return NULL;
}

const Expr* EVO_Variance::
v_GetIncrementExpr() const
{
    return NULL;
}

double EVO_Variance::
v_GetStartValue(int site)
{
  double val = TR_NO_FLOAT;
  const Expr *startExpr = GetStartExpr();
  if (startExpr)
    val = startExpr->GetValue(GetRealSite(site));
    
  return val;
}
  
double EVO_Variance::
v_GetStopValue(int site)
{
  double val = TR_NO_FLOAT;
  const Expr *stopExpr = GetStopExpr();
  if (stopExpr)
    val = stopExpr->GetValue(GetRealSite(site));
    
  return val;
}
  
const char *EVO_Variance::
v_GetVarianceUnit()
{
  const char *unit = NULL;
  
  // The units of the start, stop and increment expressions should all be the same
  // so pick one arbitrarily to get the units from.
  const Expr *startExpr = GetStartExpr();
  if (startExpr)
    unit = startExpr->GetUnit();
  
  return unit;
}

const char* EVO_Variance::
v_GetStep(int which, ev_ExprDisplayMode mode)
{
    const char* rval = NULL;
    if (Executable
        && (which >= 0))
    {
        Function.Jam(which);
        rval = Function.DisplayCell(mode);
    }
    return rval;
}


boolean EVO_Variance::
v_ChangeStart(const char*)
{
    return FALSE;
}

boolean EVO_Variance::
v_ChangeStop(const char*)
{
    return FALSE;
}

boolean EVO_Variance::
v_ChangeIncrement(const char*)
{
    return FALSE;
}

boolean EVO_Variance::
v_AddVariable(EVO_Parameter*, int)
{
    return FALSE;
}

boolean EVO_Variance::
v_AddVariableNamed(const char*, int)
{
    return FALSE;
}

const char* EVO_Variance::
v_GetVariableName(int) const
{
    return NULL;
}

const EVO_Parameter* EVO_Variance::
v_GetVariable(int) const
{
    return NULL;
}

void EVO_Variance::
v_DelVariable(int)
{
}

bool EVO_Variance::
v_SetVariableName(int, const char *)
{
   return false;
}

bool EVO_Variance::
v_InsertVariableName(int, const char *)
{
   return false;
}

int EVO_Variance::
v_GetNumVariables() const
{
    return 0;
}

int EVO_Variance::
GetRealSite(int site)
{
    if (ValidSite(site))
	return site;
    ev_SiteInfo &AS = EV_CURTP -> GetActiveSites();
    if (AS.NumberOfSites() < 2)
	return AS.GetMaxSite ();
    ev_SiteIterator Iter(AS);
    return Iter.Start();
}

double EVO_Variance::
v_GetValue(int site) const
{
    return Function.GetValue(GetRealSite(site));
}

const ExprType& EVO_Variance::
v_GetVariantType() const
{
    return ExprType::NIL;
}

void EVO_Variance::
v_DebugDump(FILE* file, int indent) const
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    fprintf(file, "%sTag           = %s\n", EV_NS(Indent(indent)), EV_NS((char*)Tag));
    fprintf(file, "%sType          = %d\n", EV_NS(Indent(indent)), Type);
    fprintf(file, "%sFunction      = %s\n", EV_NS(Indent(indent)), EV_NS(Function.Id()));
    fprintf(file, "%sExecutable    = %s\n", EV_NS(Indent(indent)), EV_NS(BooleanName(Executable)));
    fprintf(file, "%sPinFilter     = %s\n", EV_NS(Indent(indent)), EV_NS(PinFilter.Id()));
}

#if defined(PHASE_EXEC_LIB)
boolean EVO_Variance::
Execute(int step_num)
{
    boolean rval = TRUE;
    if (Executable)
    {
        SetVptr();
        rval = v_Execute(step_num);
    }
    return rval;
}
boolean EVO_Variance::
Execute(Expr const & step_expr)
{
    boolean rval = TRUE;
    if (Executable)
    {
        SetVptr();
        rval = v_Execute(step_expr);
    }
    return rval;
}
#endif

boolean EVO_Variance::
SetupPinFilter(EV_Mcl& mcl) const
{
    boolean rval        = TRUE;
    const EV_Pgid& pgid = PinFilter.GetPgid();
    if (pgid.Valid ())
    {
        EVO_Variance* this_ptr = (EVO_Variance*)this;
        // cast away the constness. This is only necessary because the
        // AddRPinFilter function takes a pointer, not a const pointer as an
        // argument (which it should).
	rval = mcl.AddRPinFilter (&(this_ptr->PinFilter));
    }
    return rval;
}

bool EVO_Variance::JamStep(int step_num)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    if (Executable)
    {
        EV_ASSERT1(step_num >= 0,
                   "Illegal step_num %d, must be >= 0",
                   step_num);
        Function.Jam(step_num);
        return true;
    }
    return false;
}

bool EVO_Variance::JamStep(Expr const & step_expr)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    if (Executable)
    {
        Function.Jam(step_expr, EV_CURTP->GetActiveSites());
        return true;
    }
    return false;
}

double EVO_Variance::GetFunctionValue(int site) const
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    return Function.GetValue(GetRealSite(ev_AllSites));
}

const Expr & EVO_Variance::GetFunctionExpr() const
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    return Function;
}

void EVO_Variance::SavePinFilter()
{
  tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
  TR_DEBUG1 (AXIS, BIT_5, FALSE, "ENTER  EVO_Variance::SavePinFilter(),this=%s", Id ());
  const char *exprStr = PinFilter.GetString();
  if (exprStr)
    SavedPinFilterExpr.strcpy(exprStr, BASE_SHARED_SHMINFO);
  else 
  {
     if(( char* )SavedPinFilterExpr ) SavedPinFilterExpr.free();
  }
  PinFilterCached = TRUE;
  TR_DEBUG1 (AXIS, BIT_5, FALSE, "ENTER  EVO_Variance::SavePinFilter(),this=%s", Id ());
}

boolean EVO_Variance::RestorePinFilter()
{
  tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
  boolean status = FALSE;
  TR_DEBUG1 (AXIS, BIT_5, FALSE, "ENTER  EVO_Variance::RestorePinFilter(),this=%s", Id ());
  if (PinFilterCached) {
    const char *exprStr = SavedPinFilterExpr.dref();
    TR_DEBUG1 (AXIS, BIT_5, FALSE, "	Restoring Pin Filter to : %s", EV_NS (exprStr));
    if (exprStr) {
      status = SetPinFilter(exprStr);

      // once we've used it -- clear it
      SavedPinFilterExpr.free();
    }
    else
      status = SetPinFilter(sm_chrptr());

    PinFilterCached = FALSE;
  }
  TR_DEBUG1 (AXIS, BIT_5, FALSE, "EXIT  EVO_Variance::RestorePinFilter(),this=%s", Id ());
  return status;
}

