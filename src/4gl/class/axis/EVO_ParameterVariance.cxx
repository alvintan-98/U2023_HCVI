//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_ParameterVariance.cxx
// Created: May 04, 1995
// Description:
// 

#include <EVO_ParameterVariance.hxx>
#include <Axis.hxx>
#include <TestProg.hxx>
#include <stdexcept>

EVO_ParameterVariance::
EVO_ParameterVariance(const char* tag,
                      BaseSymbol* parent)
   : EVO_Variance(EVO_Variance::PARAMETER, tag, parent),
     Param(BASE_SHARED_SHMINFO),
     NumParams(0),
     ParamType(EXPR_ANY),
     Start(*parent, GetTag(), StartName()),
     Stop(*parent, GetTag(), StopName()),
     Increment(*parent, GetTag(), IncrementName()),
     SaveData(BASE_SHARED_SHMINFO),
     Calculated(START | STOP | INCREMENT)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
}

EVO_ParameterVariance::
EVO_ParameterVariance(const EVO_ParameterVariance& other,
                      BaseSymbol* parent, const char *tag)
   : EVO_Variance(other, parent, tag),
     Param(other.Param, BASE_SHARED_SHMINFO),
     NumParams(other.NumParams),
     ParamType(other.ParamType),
     Start(other.Start, *parent, GetTag(), StartName()),
     Stop(other.Stop, *parent, GetTag(), StopName()),
     Increment(other.Increment, *parent, GetTag(), IncrementName()),
     SaveData(BASE_SHARED_SHMINFO),
     Calculated(other.Calculated)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   for (int ii = 0; ii < NumParams; ii++)
   {
      Param[ii]->AddAncestor(parent); 
   }
   BuildCalculated();    //update the parameter (Calculated) during cloning
}

EVO_Parameter* EVO_ParameterVariance::
GetParameter(int which) const
{
        EVO_Parameter* rval = NULL;
        if ((which >= 0)
            && (which < NumParams))
        {
            rval = Param[which].dref();
        }
        return rval;
}

// change the parameter at the specified index to param. This is used by
// Axis::SetAncChange method.
void EVO_ParameterVariance::
ChangeParameter(EVO_Parameter* param, int which)
{
  if ((which >= 0) && (which < NumParams))
    {
       Param[which] = *param;
       GetParent() -> IncTransactionCount();
    }
}

boolean EVO_ParameterVariance::
AddParameter(EVO_Parameter* parameter)
{
   return AddVariable(parameter);
}

void EVO_ParameterVariance::
DelParameter(EVO_Parameter* parameter)
{
   DelVariable(FindParameterIndex(parameter));
}

int EVO_ParameterVariance::
FindParameterIndex(EVO_Parameter* param) const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   int size = Param.LargestDefined() + 1; 
   for (int ii = 0; ii < size; ii++)
   {
      if (Param[ii].dref() == param)
         return ii;
   }
   return -1;
}

void EVO_ParameterVariance::
//#if PHASE_EV_LIB
BuildCalculated(unsigned int new_calc, boolean build_function)
//#else
//   BuildCalculated(unsigned int new_calc, boolean)
//#endif
{
   boolean rval = TRUE;

   if (new_calc != 0)
      Calculated = new_calc;
   else
   {
      unsigned int old_calc = Calculated; 
      Calculated            = START | STOP | INCREMENT;
      if (Start.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
         Calculated &= ~START;
      if (Stop.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
         Calculated &= ~STOP;
      if (Increment.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
         Calculated &= ~INCREMENT;
      if (Calculated == 0)
         Calculated = old_calc; 
   }

   // first NULL out the possibly calculated expressions.
   if (Calculated & START)
      Start.Change(NULL);
   if (Calculated & STOP)
      Stop.Change(NULL);
   if (Calculated & INCREMENT)
      Increment.Change(NULL);

//#if PHASE_EV_LIB
   // Now build the calculated functions. Note that we only need to do this at
   // UI time. If an axis is being set up at Ev_exec time, then we don't need
   // to take the time to build up an expression that is strictly for user
   // interface consumption.

   char buf[1024] = ""; // size is arbitrary
   if (build_function == TRUE)
   {
      if (Calculated == START)
         // start = stop - numsteps*increment
      {
         sprintf(buf, "%s-(%s*%s)",
                 EV_NS(Stop.GetName()),
                 EV_NS(GetParent()->GetNumberOfStepsName()),
                 EV_NS(Increment.GetName()));
         rval = Start.Change(buf);
      }
      else if (Calculated == STOP)
         // stop = start + numstesp*increment;
      {
         sprintf(buf, "%s+(%s*%s)",
                 EV_NS(Start.GetName()),
                 EV_NS(GetParent()->GetNumberOfStepsName()),
                 EV_NS(Increment.GetName()));
         rval = Stop.Change(buf);
      }
      else if (Calculated == INCREMENT)
         // increment = (stop-start)/numsteps;
      {
         sprintf(buf, "(%s-%s)/(max(1,%s))",
                 EV_NS(Stop.GetName()),
                 EV_NS(Start.GetName()),
                 EV_NS(GetParent()->GetNumberOfStepsName()));
         rval = Increment.Change(buf);
      }
   }
//#endif

   if (rval)
   {
      const char* start_name = NULL;
      const char* stop_name  = NULL;
      const char* inc_name   = NULL;
      if (Calculated != START)
         start_name = Start.GetName();
      if (Calculated != STOP)
         stop_name = Stop.GetName();
      if (Calculated != INCREMENT)
         inc_name            = Increment.GetName(); 
      const char* steps_name = GetParent()->GetNumberOfStepsName();
      rval                   = BuildFunction(start_name,
                                             stop_name,
                                             inc_name,
                                             steps_name,
                                             NULL);
      // Now do some type checking
      for (int ii = 0; rval && (ii < NumParams); ii++)
      {
         rval = boolean(rval
                        && (Param[ii]->GetParameterType()
                            == GetFunctionType()));
      }
   }

   (void)SetExecutable(rval);
}

void EVO_ParameterVariance::
SetupParamType(const ExprType& etype)
{
   if (ParamType != etype)
   {
      ParamType = etype;
      Start.FixType(etype);
      Stop.FixType(etype);
      Increment.FixType(etype);
   }
}

boolean EVO_ParameterVariance::
v_ChangeStart(const char* start)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   boolean rval = FALSE;
   if (start == NULL || strcmp(start, "") == 0)
   {
      BuildCalculated(Calculated | START);
      if (Calculated == (START | STOP | INCREMENT))
         SetupParamType(EXPR_ANY);
      rval = TRUE;
   }
   else if (Calculated != START)
   {
      rval = Start.Change(start);
      if (rval
          && (Calculated == (START | STOP | INCREMENT)))
      {
         SetupParamType(Start.GetExprType());
      }
      BuildCalculated(Calculated & ~START, rval);
   }
   return rval;
}

boolean EVO_ParameterVariance::
v_ChangeStop(const char* stop)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   boolean rval = FALSE;
   if (stop == NULL || strcmp(stop, "") == 0)
   {
      BuildCalculated(Calculated | STOP);
      if (Calculated == (START | STOP | INCREMENT))
         SetupParamType(EXPR_ANY);
      rval = TRUE;
   }
   else if (Calculated != STOP)
   {
      rval = Stop.Change(stop);
      if (rval
          && (Calculated == (START | STOP | INCREMENT)))
      {
         SetupParamType(Stop.GetExprType());
      }
      BuildCalculated(Calculated & ~STOP, rval);
   }
   return rval;
}

boolean EVO_ParameterVariance::
v_ChangeIncrement(const char* inc)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   boolean rval = FALSE;
   if (inc == NULL || strcmp(inc, "") == 0)
   {
      BuildCalculated(Calculated | INCREMENT);
      if (Calculated == (START | STOP | INCREMENT))
         SetupParamType(EXPR_ANY);
      rval = TRUE;
   }
   else if (Calculated != INCREMENT)
   {
      rval = Increment.Change(inc);
      if (rval
          && (Calculated == (START | STOP | INCREMENT)))
      {
         SetupParamType(Increment.GetExprType());
      }
      BuildCalculated(Calculated & ~INCREMENT, rval);
   }
   return rval;
}

const char* EVO_ParameterVariance::
v_GetStart(ev_ExprDisplayMode mode) const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   const char* rval = Start.DisplayCell(mode);
   if ((Calculated == START)
       && ((rval == NULL)
           || (*rval == '\0')))
   {
      EVO_ParameterVariance* this_ptr = (EVO_ParameterVariance*)this;
      this_ptr->BuildCalculated(Calculated);
      rval = Start.DisplayCell(mode);
   }
   return rval;
}

const char* EVO_ParameterVariance::
v_GetStop(ev_ExprDisplayMode mode) const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   const char* rval = Stop.DisplayCell(mode);
   if ((Calculated == STOP)
       && ((rval == NULL)
           || (*rval == '\0')))
   {
      EVO_ParameterVariance* this_ptr = (EVO_ParameterVariance*)this;
      this_ptr->BuildCalculated(Calculated);
      rval = Stop.DisplayCell(mode);
   }
   return rval;
}

const char* EVO_ParameterVariance::
v_GetIncrement(ev_ExprDisplayMode mode) const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   const char* rval = Increment.DisplayCell(mode);
   if ((Calculated == INCREMENT)
       && ((rval == NULL)
           || (*rval == '\0')))
   {
      EVO_ParameterVariance* this_ptr = (EVO_ParameterVariance*)this;
      this_ptr->BuildCalculated(Calculated);
      rval = Increment.DisplayCell(mode);
   }
   return rval;
}

const Expr* EVO_ParameterVariance::
v_GetStartExpr() const
{
   return &Start;
}

const Expr* EVO_ParameterVariance::
v_GetStopExpr() const
{
   return &Stop;
}

const Expr* EVO_ParameterVariance::
v_GetIncrementExpr() const
{
   return &Increment;
}

boolean EVO_ParameterVariance::
v_AddVariable(EVO_Parameter* parameter, int index)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   boolean rval = TRUE;
   if (index == -1)
   {
      index = FindParameterIndex(parameter);
      // if index == -1, then find out if the parameter is already on the
      // list. if so then abort, otherwise, add parameter onto the end of the
      // list. 
      if (index == -1)
         // if index is still -1 at this point, then the passed in parameter
         // is not yet on the list, 
      {
         index = NumParams;
      }
      else
         return TRUE; // it's already in there. 
   }
   if (!Param[index].IsNull())
   {
      Param[index]->DelAncestor(GetParent());
      Param[index].SetNull(); 
   }
   if (parameter != NULL)
   {
      Param[index] = *parameter;
      parameter->AddAncestor(GetParent());
   }
   Param.Compress();
   NumParams = Param.LargestDefined() + 1;
   if (NumParams == 1)
   {
      ParamType = Param[0]->GetParameterType();
      Start.FixType(ParamType);
      Stop.FixType(ParamType);
   }
   else if (NumParams == 0)
   {
      ParamType = EXPR_ANY;
      Start.FixType(ParamType);
      Stop.FixType(ParamType);
   }
   GetParent()->SetChange(EVO_Status::ChangedSubObj);
   GetParent() -> IncTransactionCount();
   return rval;
}

boolean EVO_ParameterVariance::
v_AddVariableNamed(const char* name, int where)
{
   return AddVariable((EVO_Parameter*)TR_FindSymbol(name, EV_PARAM), where);
}

const char* EVO_ParameterVariance::
v_GetVariableName(int which) const
{
   const char* rval     = NULL; 
   EVO_Parameter* param = GetParameter(which);
   if (param != NULL)
      rval = param->GetName();
   return rval;
}

const EVO_Parameter* EVO_ParameterVariance::
v_GetVariable(int which) const
{
   return GetParameter(which);
}

void EVO_ParameterVariance::
v_DelVariable(int index)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   v_AddVariable(NULL, index);
}

bool EVO_ParameterVariance::
v_SetVariableName(int index, const char * name)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   auto param = (EVO_Parameter*)TR_FindSymbol(name, EV_PARAM);
   if (!param)
      throw std::runtime_error("Parameter not found");

   if (index == -1 || index >= NumParams)
      throw std::runtime_error("Invalid index");

   return v_AddVariable(param, index);
}

bool EVO_ParameterVariance::
v_InsertVariableName(int index, const char * name)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   auto param = (EVO_Parameter*)TR_FindSymbol(name, EV_PARAM);
   if (!param)
      throw std::runtime_error("Parameter not found");

   if (index == -1 || index > NumParams)
      index = NumParams;
   else if (index < NumParams)
      Param.Skootch(index);

   return v_AddVariable(param, index) == TRUE;
}

int EVO_ParameterVariance::
v_GetNumVariables() const
{
   return NumParams;
}

#if PHASE_EXEC_LIB
boolean EVO_ParameterVariance::
v_Setup()
{
   if (IsExecutable() == FALSE)
      // Try to set up again just in case there's not really a problem.
   {
      BuildCalculated();
   }
   return IsExecutable();
}

boolean EVO_ParameterVariance::
v_Execute(int step)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   // no need to test if true: EVO_Variance::Execute checks the Executable flag
   JamStep(step);
   const Expr & expr = GetFunctionExpr();

   TR_DEBUG1(AXIS, BIT_0, FALSE, "\tExecuting step %d",
             step);
   for (int ii = 0; ii < NumParams; ii++)
   {
      Expr* ee = Param[ii]->GetMaskedExpr();
      if (ee != NULL)
         ee->Jam(expr, EV_CURTP -> GetActiveSites());
   }
   return TRUE;
}

boolean EVO_ParameterVariance::
v_Execute(Expr const & step)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   // no need to test if true: EVO_Variance::Execute checks the Executable flag
   JamStep(step);
   const Expr & expr = GetFunctionExpr();

   for (int ii = 0; ii < NumParams; ii++)
   {
      Expr* ee = Param[ii]->GetMaskedExpr();
      if (ee != NULL)
         ee->Jam(expr, EV_CURTP -> GetActiveSites());
   }
   return TRUE;
}

boolean EVO_ParameterVariance::
v_Reduce(EV_Mcl& mcl)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   boolean rval = SetupPinFilter(mcl);
   if (rval)
   {
      int ii = 0;
      for (ii = 0; ii < NumParams; ii++)
      {
         Expr* ee = Param[ii]->GetMaskedExpr();
         if (ee != NULL)
            ee->MarkForReduce();
      }
      mcl.Reduce(REDUCE_MARK);
      for (ii = 0; ii < NumParams; ii++)
      {
         Expr* ee = Param[ii]->GetMaskedExpr();
         if (ee != NULL)
            ee->UnmarkForReduce();
      }
   }
   return rval;
}

void EVO_ParameterVariance::
v_SaveState()
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   if (SaveData.LargestDefined() < 0)
   {
      for (int ii = 0; ii < NumParams; ii++)
      {
         Expr* ee     = Param[ii]->GetMaskedExpr();
         if (ee != NULL)
            SaveData[ii] = ee->SaveState(BASE_SHARED_SHMINFO);
         else
         {
            EV_WARNING4(FALSE,
                        "Parameter %s from spec %s, subcategory %s of "
                        "category %s doesn't have an expression to vary!",
                        Param[ii]->GetFullName(),
                        Param[ii]->GetParentSpec()->GetFullName(),
                        EVO_Parameter::GetParamExprTag(EVO_Parameter::GetSubcategory(Param[ii]->GetMaskIndex())),
                        (char*)Param[ii]->GetCategoryName(EVO_Parameter::GetCategory(Param[ii]->GetMaskIndex()))
               );
            SaveData[ii].SetNull(); 
         }
      }
   }
}

void EVO_ParameterVariance::
v_RestoreState()
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   for (int ii = 0; ii < NumParams; ii++)
   {
      if (!SaveData[ii].IsNull())
      {
         Expr* ee = Param[ii]->GetMaskedExpr();
         EV_ASSERT0(ee != NULL, "ee should never be NULL!!!");
         ee->RestoreState(SaveData[ii]);
      }
   }
   SaveData.Zap();
}

#endif

const ExprType& EVO_ParameterVariance::
v_GetVariantType() const
{
   return ParamType;
}

void EVO_ParameterVariance::
v_DebugDump(FILE* file, int indent) const
{
   EVO_Variance::v_DebugDump(file, indent);
   fprintf(file, "%sCalculated    = %08x\n", EV_NS(Indent(indent+1)), Calculated);
   fprintf(file, "%sStart         = %s\n", EV_NS(Indent(indent+1)), EV_NS(Start.Id()));
   fprintf(file, "%sStop          = %s\n", EV_NS(Indent(indent+1)), EV_NS(Stop.Id()));
   fprintf(file, "%sIncrement     = %s\n", EV_NS(Indent(indent+1)), EV_NS(Increment.Id()));

   fprintf(file, "%sParams: ", EV_NS(Indent(indent+1)));
   for (int ii = 0; ii < NumParams; ii++)
      fprintf(file, "%s ", EV_NS(Param[ii]->GetFullName()));
   fprintf(file, "\n");
}


EVO_ParameterVariance* EVO_ParameterVariance::
v_CastToParameterVariance()
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   return this;
}

EVO_ParameterVariance::
~EVO_ParameterVariance()
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   BaseSymbol* parent = GetParent();
   for (int ii = 0; ii < NumParams; ii++)
   {
      Param[ii]->DelAncestor(GetParent());
   }
}


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:


