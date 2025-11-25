#ifdef LEGACY_ASCII
//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney
// Module: aio_variance.cxx
// Created: Sep 20, 1995
// Description:
//
// HISTORY:
//   07-16-97  RST  Adding Region Timer.
//   06-02-98  PDS  Added support to Load the Algorithm column value for expr variance.(Saving
//                  was already present.) - LTXsj20918

// #include "CodedString.hxx"


#include <EVO_ParameterVariance.hxx>
#include <EVO_SpecVariance.hxx>
#include <EVO_RelativeVariance.hxx>
#include <EVO_AbsoluteVariance.hxx>
#include <EVO_ExprVariance.hxx>
#include "include/Axis.hxx"


#include <aio.hxx>
#include <aio.tab.h>

boolean EVA_Variance::
    Load(EVO_Axis* axis)
{


    CodedString buf;
    boolean     rval = TRUE;
    if (axis != NULL)
    {
        // to convert parameter variance to expresion variance
        EVO_Variance* var = axis->AllocVariance(VType == EVO_Variance::PARAMETER
                                                    ? EVO_Variance::EXPRESSION
                                                    : VType);
        EV_ASSERT0(var != NULL, "Bad variance allocations");

        if (PinGroup != NULL)
        {
            var->SetPinFilter(PinGroup->GetString());
        }

        if (Start != NULL)
        {
            Expr* start = (Expr*)var->GetStartExpr();
            if (start != NULL)
                var->ChangeStart(Start->GetString());
            else
            {
                EV_AIO_ERR_1("Start expr not valid on variance type %s",
                             var->GetTypeStr());
                rval = FALSE;
            }
        }

        if (Stop != NULL)
        {
            Expr* stop = (Expr*)var->GetStopExpr();
            if (stop != NULL)
                var->ChangeStop(Stop->GetString());
            else
            {
                EV_AIO_ERR_1("Stop expr not valid on variance type %s",
                             var->GetTypeStr());
                rval = FALSE;
            }
        }

        if (Increment != NULL)
        {
            Expr* increment = (Expr*)var->GetIncrementExpr();
            if (increment != NULL)
                var->ChangeIncrement(Increment->GetString());
            else
            {
                EV_AIO_ERR_1("Increment expr not valid on variance type %s",
                             var->GetTypeStr());
                rval = FALSE;
            }
        }

        // Added the following code to support loading the value of the Algorithm column.
        // The loading code was missing, but the saving code was in place. Result was,
        // if the user saved the .eva with Algorithm column as non-empty, the .eva could not
        // be loaded back, as the syntax to load was missing.
        // LTXsj20918.
        if (Function != NULL)
        {
            // Downcast Variance to Expr Variance..
            EVO_ExprVariance* expvar = var->CastToExprVariance();
            if (expvar != NULL)
            {
                Expr* function = (Expr*)expvar->GetAlgorithmExpr();
                if (function != NULL)
                {
                    expvar->ChangeAlgorithm(Function->GetString());
                    rval = TRUE;
                }
            }
            else
            {
                EV_AIO_ERR_1("Function expr not valid on variance type %s",
                             var->GetTypeStr());
                rval = FALSE;
            }
        }
        // End of addition for LTXsj20918

        switch (VType)
        {
        case EVO_Variance::PARAMETER:
        {
            // convert to expression variance
            EVO_ExprVariance* evar = var->CastToExprVariance();
            EV_ASSERT0(evar != NULL, "Cant make a evar");
            for (int ii = 0; ii <= ParamRef.get_last(); ii++)
                if (ParamRef[ii])
                {
                    ParamRef[ii]->SetOperationFlag();
                    EVO_Parameter* param = (EVO_Parameter*)ParamRef[ii]->GetObjAndLoad();
                    if (param != NULL)
                    {
                        rval = evar->ChangeSendTo(ii, ParamRef[ii]->GetObjName()) && rval;
                    }
                    else
                    {
                        EV_AIO_ERR_1("Cant find parameter %s to load for variance",
                                     ParamRef[ii]->GetObjName());
                        rval = FALSE;
                    }
                }
        }
        break;
        case EVO_Variance::SPEC:
        {
            EVO_SpecVariance* svar = var->CastToSpecVariance();
            EV_ASSERT0(svar != NULL, "Cant make a svar");
            if (ParamRef[0])
            {
                ParamRef[0]->SetOperationFlag();
                EVO_Parameter* param = (EVO_Parameter*)ParamRef[0]->GetObjAndLoad();
                if (param != NULL)
                {
                    svar->SetReferenceParameter(param);
                }
                else
                {
                    EV_AIO_ERR_1("Cant find parameter %s to load for variance",
                                 ParamRef[0]->GetObjName());
                    rval = FALSE;
                }
            }
            if (StartContext.IsValid())
            {
                StartContext.SetOperationFlag();
                EVO_ExprContext* context = (EVO_ExprContext*)StartContext.GetObjAndLoad();
                if (context != NULL)
                {
                    svar->SetStartContext(context);
                }
                else
                {
                    EV_AIO_ERR_1("Cant find expr context %s to load for variance",
                                 StartContext.GetObjName());
                    rval = FALSE;
                }
            }
            if (StopContext.IsValid())
            {
                StopContext.SetOperationFlag();
                EVO_ExprContext* context = (EVO_ExprContext*)StopContext.GetObjAndLoad();
                if (context != NULL)
                {
                    svar->SetStopContext(context);
                }
                else
                {
                    EV_AIO_ERR_1("Cant find expr context %s to load for variance",
                                 StopContext.GetObjName());
                    rval = FALSE;
                }
            }
        }
        break;
        case EVO_Variance::EXPRESSION:
        {
            EVO_ExprVariance* evar = var->CastToExprVariance();
            EV_ASSERT0(evar != NULL, "Cant make a evar");
            for (int ii = 0; ii <= SendTo.get_last(); ii++)
            {
                // old logic of "rval = rval &&" prevented subsequent
                // SendTos from loading once one had problems
                // 2003-09-04, jhj
                rval = evar->ChangeSendTo(ii, buf.GetDecodeString(SendTo[ii]))
                       && rval;
            }
        }
        break;
        case EVO_Variance::RELATIVE:
        {
            EVO_RelativeVariance* rvar = var->CastToRelativeVariance();
            EV_ASSERT0(rvar != NULL, "Cant make a rvar");
            if (ParamRef[0])
            {
                ParamRef[0]->SetOperationFlag();
                EVO_Parameter* param = (EVO_Parameter*)ParamRef[0]->GetObjAndLoad();
                if (param != NULL)
                {
                    rvar->SetParameter(param);
                }
                else
                {
                    EV_AIO_ERR_1("Cant find parameter %s to load for variance",
                                 ParamRef[0]->GetObjName());
                    rval = FALSE;
                }
            }
            for (int ii = 0; ii <= Filter.get_last(); ii++)
                if (Filter[ii])
                {
                    Filter[ii]->CPgid.SetOperationFlag();
                    BaseSymbol* patgroup = Filter[ii]->CPgid.GetObjAndLoad();
                    if (patgroup != NULL)
                    {
                        rvar->InsertFilter(ii, EV_WFTNameId(Filter[ii]->WFTName,
                                                            EV_Cpgid(patgroup->GetName(),
                                                                     BASE_SHMINFO)));
                    }
                    else
                    {
                        EV_AIO_ERR_1("Pattern Group %s not found",
                                     Filter[ii]->CPgid.GetObjName());
                    }
                }
            rvar->SetDirection(Direction);
        }
        break;
        case EVO_Variance::ABSOLUTE:
        {
            // not implemented yet.
        }
        break;
        default:
            break;
        }
    }
    return rval;

    return true;
}


void EVO_ParameterVariance::
    v_Save(FILE* file, int indent)
{

    EVResource KeyWord(EV_KEYWORD);

    fprintf(file, "%s%s {\n", EV_NS(Indent(indent)),
            EV_NS(MAKE_KEYWORD(EVA_PARAMETER_VARIANCE)));

    indent++;

    if (NumParams > 0)
    {
        fprintf(file, "%s%s ", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(EV_PARAM)));
        for (int ii = 0; ii < NumParams; ii++)
        {
            if (ii != 0)
                fprintf(file, ", ");
            fprintf(file, "%s", EV_NS(Param[ii]->GetName()));
        }
        fprintf(file, ";\n");
    }
    if ((Start.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
        && (Calculated != START))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_START)));
        Start.Save(file, indent);
    }
    if ((Stop.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
        && (Calculated != STOP))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_STOP)));
        Stop.Save(file, indent);
    }
    if ((Increment.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
        && (Calculated != INCREMENT))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_INC)));
        Increment.Save(file, indent);
    }
    Expr* pin_filter = GetPinFilterExpr();
    if (!pin_filter->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(EV_PIN_GROUP)));
        pin_filter->Save(file, indent);
    }
    indent--;
    fprintf(file, "%s}\n", EV_NS(Indent(indent)));
}

void EVO_SpecVariance::
    v_Save(FILE* file, int indent)
{

    EVResource KeyWord(EV_KEYWORD);

    fprintf(file, "%s%s {\n", EV_NS(Indent(indent)),
            EV_NS(MAKE_KEYWORD(EVA_SPEC_VARIANCE)));


    indent++;
    if (!StartContext.IsNull())
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_START)));
        BaseSymbol* context = StartContext.dref();
        if (context->GetName() != NULL)
            fprintf(file, "%s;\n", EV_NS(context->GetName()));
        else
            context->Save(file, indent + 2);
    }
    if (!StopContext.IsNull())
    {
        fprintf(file, "%s%s = ",
                EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_STOP)));
        BaseSymbol* context = StopContext.dref();
        if (context->GetName() != NULL)
            fprintf(file, "%s;\n", EV_NS(context->GetName()));
        else
            context->Save(file, indent + 2);
    }
    if (!ReferenceParameter.IsNull())
    {
        fprintf(file, "%s%s %s;\n",
                EV_NS(Indent(indent)),
                EV_NS(ev_GetAsciiTypeStr(EV_PARAM)),
                EV_NS(ReferenceParameter->GetName()));
    }

    if (!Start.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_START)));
        Start.Save(file, indent);
    }
    if (!Stop.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_STOP)));
        Stop.Save(file, indent);
    }
    Expr* pin_filter = GetPinFilterExpr();
    if (!pin_filter->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(EV_PIN_GROUP)));
        pin_filter->Save(file, indent);
    }

    indent--;
    fprintf(file, "%s}\n", EV_NS(Indent(indent)));
}

void EVO_RelativeVariance::
    v_Save(FILE* file, int indent)
{

    EVResource KeyWord(EV_KEYWORD);

    fprintf(file, "%s%s {\n", EV_NS(Indent(indent)),
            EV_NS(MAKE_KEYWORD(EVA_RELATIVE_VARIANCE)));

    indent++;

    Expr* pin_filter = GetPinFilterExpr();
    if (!pin_filter->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(EV_PIN_GROUP)));
        pin_filter->Save(file, indent);
    }

    if (!Parameter.IsNull())
    {
        fprintf(file, "%s%s %s;\n",
                EV_NS(Indent(indent)),
                EV_NS(ev_GetAsciiTypeStr(EV_PARAM)),
                EV_NS(Parameter->GetFullName()));
    }

    if (!Start.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_START)));
        Start.Save(file, indent);
    }
    if (!Stop.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_STOP)));
        Stop.Save(file, indent);
    }

    int num_filters = Filter.LargestDefined() + 1;
    for (int ii = 0; ii < num_filters; ii++)
    {
        const EV_WFTNameId& filter = Filter[ii];
        if (filter.Valid())
        {
            EV_Cpgid cpgid = filter.GetCpgid();
            fprintf(file, "%s%s %s,%s;\n",
                    EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_WF_FILTER)),
                    EV_NS(filter.GetName()),
                    EV_NS(cpgid.GetName()));
        }
    }

    if (Direction == EVO_PatSetup::Drive)
    {
        fprintf(file, "%s%s = Drive;\n",
                EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_DIRECTION)));
    }
    else if (Direction == EVO_PatSetup::Compare)
    {
        fprintf(file, "%s%s = Compare;\n",
                EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_DIRECTION)));
    }

    indent--;
    fprintf(file, "%s}\n", EV_NS(Indent(indent)));
}

void EVO_AbsoluteVariance::
    v_Save(FILE* file, int indent)
{

    EVResource KeyWord(EV_KEYWORD);

    fprintf(file, "%s%s {\n", EV_NS(Indent(indent)),
            EV_NS(MAKE_KEYWORD(EVA_ABSOLUTE_VARIANCE)));


    Expr* pin_filter = GetPinFilterExpr();
    if (!pin_filter->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(EV_PIN_GROUP)));
        pin_filter->Save(file, indent);
    }

    fprintf(file, "%s}\n", EV_NS(Indent(indent)));
}

void EVO_ExprVariance::
    v_Save(FILE* file, int indent)
{

    CodedString buf;
    EVResource  KeyWord(EV_KEYWORD);

    fprintf(file, "%s%s {\n", EV_NS(Indent(indent)),
            EV_NS(MAKE_KEYWORD(EVA_EXPR_VARIANCE)));

    indent++;

    Expr* pin_filter = GetPinFilterExpr();
    if (!pin_filter->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(EV_PIN_GROUP)));
        pin_filter->Save(file, indent);
    }

    if ((Start.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
        && (Calculated != (START | FUNCTION)))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_START)));
        Start.Save(file, indent);
    }
    if ((Stop.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
        && (Calculated != (STOP | FUNCTION)))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_STOP)));
        Stop.Save(file, indent);
    }
    if ((Increment.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
        && (Calculated != (INCREMENT | FUNCTION)))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_INC)));
        Increment.Save(file, indent);
    }
    if ((Function.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
        && ((Calculated & FUNCTION) == 0))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_FUNCTION)));
        Function.Save(file, indent);
    }

    if (NumSendTos > 0)
    {
        fprintf(file, "%s%s \"%s\"",
                EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_SEND_TO)),
                EV_NS(GetVariableName(0)));
    }

    for (int send_to = 1; send_to < NumSendTos; send_to++)
        fprintf(file, ", \"%s\"", EV_NS(buf.GetEncodeString(GetVariableName(send_to))));

    if (NumSendTos > 0)
        fprintf(file, ";\n");

    indent--;
    fprintf(file, "%s}\n", EV_NS(Indent(indent)));
}


#endif