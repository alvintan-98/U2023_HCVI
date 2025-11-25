#include <memory>
#include <stdio.h>
// #include "CodedString.hxx"
#include "include/Axis.hxx"
#include <EVO_ParameterVariance.hxx>
#include <EVO_ExprVariance.hxx>
// #include "include/object_load.hxx"
// #include "aio.hxx"
// #include "aio.tab.h"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/Axis.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetAxis function (which takes a Axis BaseSymbol object as input and
// outputs a ProgramData::Axis object) with the central dispatcher.
std::shared_ptr<ProgramData::Axis> GetAxis(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerAxis(EV_AXIS, GetAxis);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::Axis& programDataAxis)
{
    if (object->GetType() != EV_AXIS)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_Axis* axis = static_cast<EVO_Axis*>(object);

    if (axis == nullptr || axis->IsLoaded())
        return;

    axis->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataAxis, axis);

    if (programDataAxis.title)
        axis->SetTitle(programDataAxis.title->c_str());

    if (programDataAxis.numSteps && programDataAxis.numSteps->inputString)
        axis->ChangeNumberOfSteps(programDataAxis.numSteps->inputString->c_str());

    int index = 0;
    for (auto&& variance : programDataAxis.variances)
    {
        if (!variance)
            continue;

        axis->InsertVariance(index);
        EVO_Variance*     var    = axis->AllocVariance(EVO_Variance::VarianceType::EXPRESSION, index);
        EVO_ExprVariance* expvar = var->CastToExprVariance();

        if (variance->pinGroup && variance->pinGroup->inputString)
            expvar->SetPinFilter(variance->pinGroup->inputString->c_str());

        if (variance->start && variance->start->inputString)
            expvar->ChangeStart(variance->start->inputString->c_str());

        if (variance->stop && variance->stop->inputString)
            expvar->ChangeStop(variance->stop->inputString->c_str());

        if (variance->increment && variance->increment->inputString)
            expvar->ChangeIncrement(variance->increment->inputString->c_str());

        if (variance->function && variance->function->inputString)
            expvar->ChangeAlgorithm(variance->function->inputString->c_str());

        int sToIndex = 0;
        for (auto&& sTo : variance->sendTos)
            var->InsertVariableName(sToIndex++, sTo->c_str());

        index++;
    }
}

ProgramData::Axis_Variance GetAxisVariance(EVO_ExprVariance* variance)
{
    ProgramData::Axis_Variance rval;

    // variable that compared against an enum to know if value has automatically created
    const unsigned int Calculated = variance->GetCalculated();
    // for shorthand, set variable for possible automated ExprVariance member values
    EVO_ExprVariance::EVarCalculated START     = EVO_ExprVariance::EVarCalculated::START;
    EVO_ExprVariance::EVarCalculated STOP      = EVO_ExprVariance::EVarCalculated::STOP;
    EVO_ExprVariance::EVarCalculated INCREMENT = EVO_ExprVariance::EVarCalculated::INCREMENT;
    EVO_ExprVariance::EVarCalculated FUNCTION  = EVO_ExprVariance::EVarCalculated::FUNCTION;

    const Expr* pinGroupExpr = variance->GetPinFilterExpr();
    if (pinGroupExpr && pinGroupExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
        rval.pinGroup = GetExpression(pinGroupExpr);

    const Expr* startExpr = variance->GetStartExpr();
    if (startExpr && (startExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE && (Calculated != (START | FUNCTION))))
        rval.start = GetExpression(startExpr);

    const Expr* stopExpr = variance->GetStopExpr();
    if (stopExpr && (stopExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE && (Calculated != (STOP | FUNCTION))))
        rval.stop = GetExpression(stopExpr);

    const Expr* incrementExpr = variance->GetIncrementExpr();
    if (incrementExpr && (incrementExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE) && (Calculated != (INCREMENT | FUNCTION)))
        rval.increment = GetExpression(incrementExpr);

    const Expr* funcExpr = &variance->GetFunctionExpr();
    if (funcExpr && (funcExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE && ((Calculated & FUNCTION) == 0)))
        rval.function = GetExpression(funcExpr);

    int numSendTos = variance->GetNumVariables();
    for (int ii = 0; ii < numSendTos; ++ii)
        rval.sendTos.push_back(variance->GetVariableName(ii));

    return rval;
}

std::shared_ptr<ProgramData::Axis> GetAxis(const BaseSymbol* object)
{
    tr_check_shm_sem_c                 CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::Axis> rval = std::shared_ptr<ProgramData::Axis>(new ProgramData::Axis());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_AXIS)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    // Add custom code here
    const EVO_Axis* axis = static_cast<const EVO_Axis*>(object);

    const char* title = const_cast<EVO_Axis*>(axis)->GetTitle();
    if (title && title[0])
        rval->title = title;

    const Expr* numSteps = const_cast<EVO_Axis*>(axis)->GetNumberOfStepsExpr();
    if (numSteps != nullptr && (numSteps->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE) && (numSteps->GetIntValue() != TR_NO_INT))
        rval->numSteps = GetExpression(numSteps);

    int numVariances = const_cast<EVO_Axis*>(axis)->GetNumVariances();
    for (int ii = 0; ii < numVariances; ++ii)
    {
        EVO_Variance* var = const_cast<EVO_Axis*>(axis)->GetVariance(ii);
        // Only Expression Variances are supported
        ProgramData::Axis_Variance variance = GetAxisVariance(var->CastToExprVariance());

        rval->variances.push_back(variance);
    }

    return rval;
}

#ifdef LEGACY_ASCII

boolean EVA_Axis::
Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);
    TR_DEBUG0(EV_OBJLOAD, BIT_12, FALSE, "ENTER EVA_Axis::Load()");
    if (GetShmAddr() != NULL)
	return TRUE;
    
    EVO_Axis* axis = NULL;
    if (GetName() != NULL)
    {
        EVO_Axis* an_obj = (EVO_Axis*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

       boolean request = FALSE;
       boolean overlay = FALSE;
       InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
       {
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVO_Axis(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
       } // if request overlay and do overlay

        if (iov)
            delete iov;
       an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
       an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
       axis = an_obj;
    } // if there is name
    else
    {
        TR_DEBUG0(EV_OBJLOAD, BIT_13, FALSE, "\tMaking new EVO_Axis");
        axis = new (BASE_SHMINFO) EVO_Axis();
        TR_DEBUG1(EV_OBJLOAD, BIT_13, FALSE, "\tNew name is %s", GetName());
    }
    
    tr_assert(axis != NULL);
    SetShmAddr(axis);
    
    if (GetAioPath() != NULL)
        axis->PutAioPathName(GetAioPath());
    if (GetAioFile() != NULL)
        axis->PutAioFileName(GetAioFile());

    if (GetFlavorFilter() != NULL)
        axis->PutFlavorFilter(GetFlavorFilter());
    
    axis->SetUserPrivacy(GetPrivacy());
    
    CodedString	buf;
    if (GetComment() != NULL)
    {
        TR_DEBUG1(EV_OBJLOAD, BIT_13, FALSE, "\tPuting in comment %s", GetComment());
        axis->PutComment(buf.GetDecodeString(GetComment()));
    }

    if (Title != NULL)
	axis->SetTitle(buf.GetDecodeString(Title));

    if (NumSteps >= 0)
	axis->ChangeNumberOfSteps(NumSteps);
    else if (NumStepsExpr != NULL)
        axis->ChangeNumberOfSteps(NumStepsExpr->GetString());

    for (int vv = 0; vv <= Variance.get_last(); vv++)
    {
        if (Variance[vv])
            Variance[vv]->Load(axis);
    }


    return TRUE;
}


void EVO_Axis::
    Save__vtl(FILE* parent_file_ptr, int indent)
{
    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);
    EVResource KeyWord(EV_KEYWORD);
    
    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
    /* first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
      return;

    /* second, save the specific object's fields */

    fprintf(obj_file_ptr, "%s%s %s {\n", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS((name_str != NULL ? name_str : "")));
    if (GetFlavorFilter() != NULL)
    {
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)),
                 EV_NS(GetFlavorFilter()));
    }

    CodedString	buf;
    if (GetComment() != NULL)
    {
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                EV_NS(buf.GetEncodeString(GetComment())));
    }
    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent (indent+1)), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

    const char* title = Title;
    if ((title != NULL) && (*title != '\0'))
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_TITLE)),
		EV_NS(buf.GetEncodeString(Title)));
    if ((NumberOfSteps.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
        && (NumberOfSteps.GetIntValue() != TR_NO_INT))
    {
        fprintf(obj_file_ptr, "%s%s = ", 
                EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_NUM_STEPS)));
        NumberOfSteps.Save(obj_file_ptr, indent + 1);
    }

    for (int vv = 0; vv < NumVariances; vv++)
        Variance[vv]->Save(obj_file_ptr, indent + 1);

    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}
#endif