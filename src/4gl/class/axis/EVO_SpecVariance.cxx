//
//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_SpecVariance.cxx
// Created: May 04, 1995
// Description:
//

#include <EVO_SpecVariance.hxx>
#include "EVO_Parameter.hxx"
#include <RunTimeData.hxx>
#include <Axis.hxx>

EVO_SpecVariance::
EVO_SpecVariance(const char* tag, BaseSymbol* parent)
  : EVO_Variance(EVO_Variance::SPEC, tag, parent),
    StartContext(),
    StopContext(),
    ReferenceParameter(),
    Start(*parent, GetTag(), StartName()),
    Stop(*parent, GetTag(), StopName()),
    ReferenceStep(*parent, __FILE__,__LINE__),
    StartRatio(*parent, GetTag(), GetSharedString("StartRatio")),
    StopRatio(*parent, GetTag(), GetSharedString("StopRatio")),
    RatioData()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    StartRatio.FixType(EXPR_REAL);
    StopRatio.FixType(EXPR_REAL);

    ReferenceStep.SetOutputExpr();
    ReferenceStep.JamType(EXPR_INTEGER);
    ReferenceStep.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                               | SYSTEM_DEFAULTED_VALUE));

}

EVO_SpecVariance::
EVO_SpecVariance(const EVO_SpecVariance& other, BaseSymbol* parent)
  : EVO_Variance(other, parent),
    StartContext(other.StartContext),
    StopContext(other.StopContext),
    ReferenceParameter(other.ReferenceParameter),
    Start(other.Start, *parent, GetTag(), StartName()),
    Stop(other.Stop, *parent, GetTag(), StopName()),
    ReferenceStep(other.ReferenceStep, *parent, __FILE__,__LINE__),
    StartRatio(other.StartRatio, *parent, GetTag(), GetSharedString("StartRatio")),
    StopRatio(other.StopRatio, *parent, GetTag(), GetSharedString("StopRatio")),
    RatioData()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    if (!StartContext.IsNull())
        StartContext->AddAncestor(parent);
    if (!StopContext.IsNull())
        StopContext->AddAncestor(parent);
}


void EVO_SpecVariance::
SetStartContext(EVO_ExprContext* context)
{
    if (!StartContext.IsNull())
    {
        StartContext->DelAncestor(GetParent());
        StartContext.SetNull();  
    }
    if (context != NULL)
    {
        context->AddAncestor(GetParent());
        StartContext = *context; 
    }
    Notify();
}

void EVO_SpecVariance::
SetStopContext(EVO_ExprContext* context)
{
    if (!StopContext.IsNull())
    {
        StopContext->DelAncestor(GetParent());
        StopContext.SetNull();  
    }
    if (context != NULL)
    {
        context->AddAncestor(GetParent());
        StopContext = *context; 
    }
    Notify();
}

EVO_ExprContext* EVO_SpecVariance::
GetStartContext()
{
    return StartContext.dref();
}

EVO_ExprContext* EVO_SpecVariance::
GetStopContext()
{
    return StopContext.dref();
}

void EVO_SpecVariance::
SetReferenceParameter(EVO_Parameter* param)
{
    AddVariable(param);
}

const EVO_Parameter* EVO_SpecVariance::
GetReferenceParameter() const
{
    return ReferenceParameter.dref();
}

#if PHASE_EXEC_LIB
boolean EVO_SpecVariance::
v_Setup()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    boolean rval = FALSE; 

    if (ReferenceParameter.IsNull())
        return rval;

    // There are XXX situations to consider:
    // 1. The start and stop context yield the same values for the reference
    //    parameter. In this case, the ratio is always zero (i.e. the value for
    //    all parameters in the spec sheet will always be the value in the start
    //    context). Note that this includes the case where both the start and
    //    stop contexts are not defined.
    //
    // 2. One or the other of the start context or stop context is not
    //    defined. In this case, the unspecified context is inferred from the
    //    setup at the active flow node. Rule 1 still applies.
    //
    // 3. If either the reference start value or the reference stop value are
    //    not supplied, the value from the current context is used. 
    //    
    EVO_Spec* parent = ReferenceParameter->GetParentSpec();
    int num    = parent->NumberOfParameters();
    int* start_mask = new int[num];
    int* stop_mask = new int[num];
    
    // Set up the stop context. If the context is null, then make sure the
    // context is the active flow node's context.
    if (!StopContext.IsNull())
        StopContext->Execute();
    else
    {
        EVO_FlowNode* fnode = ev_RunTime.GetEVOFlowNode();
        EV_ASSERT0(fnode != NULL, "Can't execute variance from a NULL flow node");
        (void)fnode->ExecSpec();
        BaseSymbol* exec_obj = fnode->GetExecuteObj();
        if ((exec_obj != NULL) && EVT_OBJ_IS_TEST(exec_obj))
        {
            EVO_Test* test_obj = (EVO_Test*)exec_obj; // downcast
            test_obj->ExecMasks();
        }
    }
    double stop_param_ref = ReferenceParameter->GetExpr(EVO_Parameter::ISELECTED)->GetValue();
    // Now grab the current masked value for each of the parameters in parent
    int ii = 0;
    for (ii = 0; ii < num; ii++)
    {
        EVO_Parameter* param = parent->GetParameter(ii);
        if (param != NULL)
        {
            stop_mask[ii] = param->GetMaskIndex(); 
        }
        else
            stop_mask[ii] = -1; 
    }
    
    // Set up the start context. If the context is null, then make sure the
    // context is the active flow node's context.
    if (!StartContext.IsNull())
        StartContext->Execute();
    else
    {
        EVO_FlowNode* fnode = ev_RunTime.GetEVOFlowNode();
        EV_ASSERT0(fnode != NULL, "Can't execute variance from a NULL flow node");
        (void)fnode->ExecSpec();
        BaseSymbol* exec_obj = fnode->GetExecuteObj();
        if ((exec_obj != NULL) && EVT_OBJ_IS_TEST(exec_obj))
        {
            EVO_Test* test_obj = (EVO_Test*)exec_obj; // downcast
            test_obj->ExecMasks();
        }
    }
    double start_param_ref = ReferenceParameter->GetExpr(EVO_Parameter::ISELECTED)->GetValue(); 

    // Now grab the current masked value for each of the parameters in parent
    for (ii = 0; ii < num; ii++)
    {
        EVO_Parameter* param = parent->GetParameter(ii);
        if (param != NULL)
        {
            start_mask[ii] = param->GetMaskIndex(); 
        }
        else
            start_mask[ii] = -1; 
    }

    if ((start_param_ref != TR_NO_FLOAT)
        && (stop_param_ref != TR_NO_FLOAT))
        // It only makes sense to do this if the reference parameter is defined
        // in each context.
    {
        double start_ratio = 0.0;
        double stop_ratio  = 0.0; 
        if ((stop_param_ref - start_param_ref) != 0)
        {
            double divisor   = stop_param_ref - start_param_ref;
            double ref_start = Start.GetValue();
            if (ref_start == TR_NO_FLOAT)
                ref_start = start_param_ref; 
            start_ratio   = ((ref_start - start_param_ref) / divisor);
            
            double ref_stop = Stop.GetValue();
            if (ref_stop == TR_NO_FLOAT)
                ref_stop = stop_param_ref; 
            stop_ratio   = ((ref_stop - start_param_ref) / divisor);

            // Now build the function.
            StartRatio.Jam(start_ratio);
            StopRatio.Jam(stop_ratio);
            rval =  BuildFunction(StartRatio.GetName(),
                                  StopRatio.GetName(),
                                  NULL,
                                  GetParent()->GetNumberOfStepsName(),
                                  NULL);
            // Set the spec to be in variance mode.
            if (rval)
            {
                char ref_step[256];
                char unit[32];
                const ExprType &refParamType = ReferenceParameter->GetParameterType();
                sprintf(unit, "%s",
                        EV_NS(ReferenceParameter->GetParameterType().PrintUnit()));
                
                sprintf(ref_step,
                        "%s%s+(#*((%s%s-%s%s)/%s))",
                        EV_NS(feng(refParamType.ConvertValueToExternal(ref_start))),
                        EV_NS(unit),
                        EV_NS(feng(refParamType.ConvertValueToExternal(ref_stop))),
                        EV_NS(unit),
                        EV_NS(feng(refParamType.ConvertValueToExternal(ref_start))),
                        EV_NS(unit),
                        EV_NS(GetParent()->GetNumberOfStepsName()));

                ReferenceParameter->GetParentSpec()->GetExpr(EVO_Spec::MODE)->Jam(EVO_Spec::VARIANCE);
                ReferenceStep.Change(ref_step);
            }
        }            
    }
    
    if (rval == TRUE)
    {
        for (ii = 0; ii < num; ii++)
        {
            EVO_Parameter* param = parent->GetParameter(ii);
            if (param != NULL)
            {
                param->SetupVOut(start_mask[ii], stop_mask[ii]);
            }
        }
    }
    
    delete [] start_mask;
    delete [] stop_mask;
    return rval;
}

boolean EVO_SpecVariance::
v_Execute(int step)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    JamStep(step);

    ReferenceParameter->GetParentSpec()->GetExpr(EVO_Spec::RATIO)->Jam(GetFunctionValue());
    return TRUE;
}

boolean EVO_SpecVariance::
v_Cleanup()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    boolean rval = FALSE; 
    if (!ReferenceParameter.IsNull())
    {
        rval             = TRUE; 
        EVO_Spec* parent = ReferenceParameter->GetParentSpec(); 
        parent->GetExpr(EVO_Spec::MODE)->Jam(EVO_Spec::NORMAL);
        parent->GetExpr(EVO_Spec::RATIO)->Jam(1.0);
        
        int num = parent->NumberOfParameters();
        for (int ii = 0; ii < num; ii++)
        {
            EVO_Parameter* pp = parent->GetParameter(ii); 
            if (pp != NULL)
            {
                pp->GetExpr(EVO_Parameter::VOUT)->Change(".ParamType");
            }
        }
    }
    return rval;
}

boolean EVO_SpecVariance::
v_Reduce(EV_Mcl& mcl)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    boolean rval = SetupPinFilter(mcl);
    if (rval)
    {
        EVO_Spec* spec = ReferenceParameter->GetParentSpec();
        spec->GetExpr(EVO_Spec::RATIO)->MarkForReduce();
        mcl.Reduce(REDUCE_MARK);
        spec->GetExpr(EVO_Spec::RATIO)->UnmarkForReduce();
    }
    return rval;
}

void EVO_SpecVariance::
v_SaveState()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    RatioData = ReferenceParameter->GetParentSpec()->GetExpr(EVO_Spec::RATIO)->SaveState(BASE_SHARED_SHMINFO);
}

void EVO_SpecVariance::
v_RestoreState()
{
    if (!RatioData.IsNull())
    {
        tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
        
        ReferenceParameter->GetParentSpec()->GetExpr(EVO_Spec::RATIO)->RestoreState(RatioData);
        RatioData.SetNull(); 
    }
}
#endif

const char* EVO_SpecVariance::
v_GetStart(ev_ExprDisplayMode mode) const
{
    return Start.DisplayCell(mode);
}

const char* EVO_SpecVariance::
v_GetStop(ev_ExprDisplayMode mode) const
{
    return Stop.DisplayCell(mode);
}

const char* EVO_SpecVariance::
v_GetStep(int step, ev_ExprDisplayMode mode)
{
    ReferenceStep.Jam(step);
    return ReferenceStep.DisplayCell(mode);
}

const Expr* EVO_SpecVariance::
v_GetStartExpr() const
{
    return &Start;
}

const Expr* EVO_SpecVariance::
v_GetStopExpr() const
{
    return &Stop;
}

boolean EVO_SpecVariance::
v_ChangeStart(const char* value)
{
    return Start.Change(value);
}

boolean EVO_SpecVariance::
v_ChangeStop(const char* value)
{
    return Stop.Change(value);
}


boolean EVO_SpecVariance::
v_AddVariable(EVO_Parameter* param, int)
{
    if (!ReferenceParameter.IsNull())
    {
        ReferenceParameter->DelAncestor(GetParent());
        ReferenceParameter.SetNull();  
    }
    if (param != NULL)
    {
        param->AddAncestor(GetParent());
        ReferenceParameter = *param;
    }
    return TRUE;
}

boolean EVO_SpecVariance::
v_AddVariableNamed(const char* name, int)
{
    return AddVariable((EVO_Parameter*)TR_FindSymbol(name, EV_PARAM));
}

const char* EVO_SpecVariance::
v_GetVariableName(int) const
{
    const char* rval = NULL;
    if (!ReferenceParameter.IsNull())
        rval = ReferenceParameter->GetName();
    return rval;
}

const EVO_Parameter* EVO_SpecVariance::
v_GetVariable(int) const
{
    return ReferenceParameter.dref();
}

void EVO_SpecVariance::
v_DelVariable(int)
{
    AddVariable(NULL);
}

int EVO_SpecVariance::
v_GetNumVariables() const
{
    return (ReferenceParameter.IsNull() ? 0 : 1);
}

double EVO_SpecVariance::
v_GetValue(int site) const
{
    return (ReferenceParameter.IsNull()
            ? TR_NO_FLOAT
            : ReferenceParameter->GetValue(EVO_Parameter::SELECTED), GetRealSite(site));
}

void EVO_SpecVariance::
v_DebugDump(FILE* file, int indent) const
{
    EVO_Variance::v_DebugDump(file, indent);

    fprintf(file, "%sSpecVariance:\n",EV_NS(Indent(indent)));
    fprintf(file, "%sStartContext       = %s\n",
            EV_NS(Indent(indent)), EV_NS(StartContext->Id()));
    fprintf(file, "%sStopContext        = %s\n",
            EV_NS(Indent(indent)), EV_NS(StopContext->Id()));
    fprintf(file, "%sReferenceParameter = %s\n",
            EV_NS(Indent(indent)), EV_NS(ReferenceParameter->Id()));

    fprintf(file, "%sStart     = %s\n",
            EV_NS(Indent(indent)), EV_NS(Start.Id()));
    fprintf(file, "%sStop      = %s\n",
            EV_NS(Indent(indent)), EV_NS(Stop.Id()));
}

EVO_SpecVariance* EVO_SpecVariance::
v_CastToSpecVariance()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    return this;
}

EVO_SpecVariance::
~EVO_SpecVariance()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    if (!StartContext.IsNull())
    {
        StartContext->DelAncestor(GetParent());
        StartContext.SetNull(); 
    }
    if (!StopContext.IsNull())
    {
        StopContext->DelAncestor(GetParent());
        StopContext.SetNull(); 
    }
    if (!ReferenceParameter.IsNull())
    {
        ReferenceParameter->DelAncestor(GetParent());
        ReferenceParameter.SetNull(); 
    }
}
