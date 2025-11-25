//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_RelativeVariance.cxx
// Created: Sep 14, 1995
// Description:
//

#include <EVO_RelativeVariance.hxx>
#include <Axis.hxx>

EVO_RelativeVariance::
EVO_RelativeVariance(const char* tag, BaseSymbol* parent)
  : EVO_Variance(EVO_Variance::RELATIVE, tag, parent),
    Parameter(),
    Start(*parent, GetTag(), StartName()),
    Stop(*parent, GetTag(), StopName()),
    ParameterStep(*parent, __FILE__,__LINE__),
    StartRatio(*parent, GetTag(), GetSharedString("StartRatio")),
    StopRatio(*parent, GetTag(), GetSharedString("StopRatio")),
    Filter(BASE_SHARED_SHMINFO),
    Direction(EVO_PatSetup::BiDirect)
{
    StartRatio.FixType(EXPR_REAL);
    StopRatio.FixType(EXPR_REAL);

    ParameterStep.SetOutputExpr();
    ParameterStep.JamType(EXPR_INTEGER);
    ParameterStep.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                               | SYSTEM_DEFAULTED_VALUE));

}

EVO_RelativeVariance::
EVO_RelativeVariance(const EVO_RelativeVariance& other, BaseSymbol* parent)
  : EVO_Variance(other, parent),
    Parameter(other.Parameter),
    Start(other.Start, *parent, GetTag(), StartName()),
    Stop(other.Stop, *parent, GetTag(), StopName()),
    ParameterStep(other.ParameterStep, *parent, __FILE__,__LINE__),
    StartRatio(other.StartRatio, *parent, GetTag(), GetSharedString("StartRatio")),
    StopRatio(other.StopRatio, *parent, GetTag(), GetSharedString("StopRatio")),
    Filter(other.Filter, BASE_SHARED_SHMINFO),
    Direction(other.Direction)
{
    if (!Parameter.IsNull())
        Parameter->AddAncestor(parent);
}

void EVO_RelativeVariance::
SetParameter(EVO_Parameter* parameter)
{
    AddVariable(parameter);
}

EVO_Parameter* EVO_RelativeVariance::
GetParameter()
{
    return Parameter.dref();
}

void EVO_RelativeVariance::
InsertFilter(int which, EV_WFTNameId filter)
{
    Filter.Skootch(which);
    Filter[which] = filter;
    Notify();
}

const EV_WFTNameId& EVO_RelativeVariance::
GetFilter(int which) const
{
    return Filter[which];
}

void EVO_RelativeVariance::
DeleteFilter(int which)
{
    Filter[which].Zap();
    Filter.Squeeze(which);
    Notify();
}

void EVO_RelativeVariance::
SetDirection(EVO_PatSetup::PinDirection dir)
{
    Direction = dir;
    Notify();
}

EVO_PatSetup::PinDirection EVO_RelativeVariance::
GetDirection() const
{
    return Direction;
}

#if PHASE_EXEC_LIB

boolean EVO_RelativeVariance::
v_Setup()
{
    boolean rval = FALSE; 
    if (!Parameter.IsNull())
    {
        double context_value = Parameter->GetExpr(EVO_Parameter::ISELECTED)->GetValue();

        if ((context_value != 0.0)
            && (context_value != TR_NO_FLOAT)
            && (context_value != BAD_FLOAT_NUMBER))
        {
            double ref_start = Start.GetValue();
            if (ref_start == TR_NO_FLOAT)
                ref_start = context_value;
            
            double ref_stop = Stop.GetValue();
            if (ref_stop == TR_NO_FLOAT)
                ref_stop = context_value; 

            double start_ratio = ref_start / context_value;
            double stop_ratio  = ref_stop / context_value;
            
            StartRatio.Jam(start_ratio);
            StopRatio.Jam(stop_ratio);
            rval = BuildFunction(StartRatio.GetName(),
                                 StopRatio.GetName(),
                                 NULL,
                                 GetParent()->GetNumberOfStepsName(),
                                 NULL);
            if (rval)
            {
                char param_step[256];
                char unit[64];
                const ExprType &paramType = Parameter->GetParameterType();
                sprintf(unit, "%s",
                        EV_NS(Parameter->GetParameterType().PrintUnit()));
                sprintf(param_step,
                        "%s%s+(#*((%s%s-%s%s)/%s))",
                        EV_NS(feng(paramType.ConvertValueToExternal(ref_start))),
                        EV_NS(unit),
                        EV_NS(feng(paramType.ConvertValueToExternal(ref_stop))),
                        EV_NS(unit),
                        EV_NS(feng(paramType.ConvertValueToExternal(ref_start))),
                        EV_NS(unit),
                        EV_NS(GetParent()->GetNumberOfStepsName()));
                ParameterStep.Change(param_step);
                Parameter->GetParentSpec()->GetExpr(EVO_Spec::MODE)->Jam(EVO_Spec::VARIANCE);
            }
        }
        else
        {
            EV_WARNING1(FALSE,
                        "Reference parameter %s has illegal value of 0.0",
                        Parameter->GetFullName());
        }
    }
    return rval;
}

boolean EVO_RelativeVariance::
v_Execute(int step)
{
    boolean rval = FALSE; 
    if (!Parameter.IsNull())
    {
        JamStep(step);
        Parameter->GetParentSpec()->GetExpr(EVO_Spec::RATIO)->Jam(GetFunctionValue());
        rval = TRUE; 
    }
    return rval;
}

boolean EVO_RelativeVariance::
v_Reduce(EV_Mcl& mcl)
{
    boolean rval = TRUE;
//    if (!Parameter.IsNull())
//    {
//        rval = SetupPinFilter(mcl);
//        if (rval)
//        {
//            mcl.AddRExprNonVariable();
//            EV_Pgid fpgid  = GetPinFilterPgid();
//            if (!fpgid.Valid())
//                fpgid = EV_Pgid::NIL;
//
//            EVO_Spec* spec = Parameter->GetParentSpec();
//            spec->GetExpr(EVO_Spec::RATIO)->MarkReducible();
////             EVO_PSeq* pseq = ev_RunTime.GetPSeq(0);
////             if (pseq != NULL)
////                 pseq->MarkForReduce (Filter, fpgid, Direction);
//
//            mcl.Reduce(REDUCE_MARK);
//
//            spec->GetExpr(EVO_Spec::RATIO)->UnmarkForReduce ();
//            mcl.RemoveRExprNonVariable();
//            rval = TRUE;
//        }
//    }
    return rval;
}

void EVO_RelativeVariance::
v_SaveState()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    if (!Parameter.IsNull())
        RatioData = Parameter->GetParentSpec()->GetExpr(EVO_Spec::RATIO)->SaveState(BASE_SHARED_SHMINFO);
}

void EVO_RelativeVariance::
v_RestoreState()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    if (!RatioData.IsNull())
    {
        Parameter->GetParentSpec()->GetExpr(EVO_Spec::RATIO)->RestoreState(RatioData);
        RatioData.SetNull(); 
    }
}

#endif

void EVO_RelativeVariance::
v_DebugDump(FILE* file, int indent) const
{
    EVO_Variance::v_DebugDump(file, indent);

    fprintf(file, "%sParameter = %s\n", EV_NS(Indent(indent)), EV_NS(Parameter->Id()));
    fprintf(file, "%sStart = %s\n", EV_NS(Indent(indent)), EV_NS(Start.Id()));
    fprintf(file, "%sStop = %s\n", EV_NS(Indent(indent)), EV_NS(Stop.Id()));

    int num = Filter.LargestDefined() + 1;
    fprintf(file, "%sFilter =", EV_NS(Indent(indent)));
    for (int ii = 0; ii < num; ii++)
    {
        fprintf(file," %s", EV_NS(Filter[ii].GetName()));
    }
    fprintf(file, "\n");

    fprintf(file, "%sDirection = %d\n",
            EV_NS(Indent(indent)), Direction);
}

EVO_RelativeVariance* EVO_RelativeVariance::
v_CastToRelativeVariance()
{
    return this;
}

const char* EVO_RelativeVariance::
v_GetStart(ev_ExprDisplayMode mode) const
{
    return Start.DisplayCell(mode);
}

const char* EVO_RelativeVariance::
v_GetStop(ev_ExprDisplayMode mode) const
{
    return Stop.DisplayCell(mode);
}

const char* EVO_RelativeVariance::
v_GetStep(int step, ev_ExprDisplayMode mode)
{
    ParameterStep.Jam(step);
    return ParameterStep.DisplayCell(mode);
}

const Expr* EVO_RelativeVariance::
v_GetStartExpr() const
{
    return &Start;
}

const Expr* EVO_RelativeVariance::
v_GetStopExpr() const
{
    return &Stop;
}

boolean EVO_RelativeVariance::
v_ChangeStart(const char* start)
{
    return Start.Change(start);
}

boolean EVO_RelativeVariance::
v_ChangeStop(const char* stop)
{
    return Stop.Change(stop);
}

boolean EVO_RelativeVariance::
v_AddVariable(EVO_Parameter* parameter, int)
{
    if (!Parameter.IsNull())
    {
        Parameter->DelAncestor(GetParent());
        Parameter.SetNull();  
    }
    if (parameter != NULL)
    {
        parameter->AddAncestor(GetParent());
        Parameter = *parameter; 
    }
    return TRUE;
}

boolean EVO_RelativeVariance::
v_AddVariableNamed(const char* name, int)
{
    return AddVariable((EVO_Parameter*)TR_FindSymbol(name, EV_PARAM));
}

const char* EVO_RelativeVariance::
v_GetVariableName(int) const
{
    const char* rval = NULL;
    if (!Parameter.IsNull())
        rval = Parameter->GetName();
    return rval;
}

const EVO_Parameter* EVO_RelativeVariance::
v_GetVariable(int) const
{
    return Parameter.dref();
}

void EVO_RelativeVariance::
v_DelVariable(int)
{
    AddVariable(NULL);
}

int EVO_RelativeVariance::
v_GetNumVariables() const
{
    return (Parameter.IsNull() ? 0 : 1);
}

double EVO_RelativeVariance::
v_GetValue(int site) const
{
    return (Parameter.IsNull()
            ? TR_NO_FLOAT
            : Parameter->GetValue(EVO_Parameter::SELECTED), GetRealSite(site));
}

EVO_RelativeVariance::
~EVO_RelativeVariance()
{
    if (!Parameter.IsNull())
    {
        Parameter->DelAncestor(GetParent());
        Parameter.SetNull(); 
    }
}

