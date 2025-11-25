
//
// Copyright (C) LTX Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: DiagBridgeTestMethod.cpp
// Created: March 24, 2010
// Description:
//
#include "DiagBridgeTestMethod.h"
#include <UDIAGS_ControlLayer.h>
#include <sstream>

using namespace UDS;
using namespace UTL;

////////////////////////////////////////////////////////////////////////////////////
//
//     class  DiagBridgeTM
//
TMFAMILY_CLASS(DiagBridgeTM)

DiagBridgeTM::DiagBridgeTM()
{
    AddInputParameter(taskName, "TaskName");
    AddInputParameter(configuredPins, "TaskPinlist", "ALL_PINS");
    SetParameterAttribute ("TaskName", "tooltip", "Name must match task name in XML file");
    SetParameterAttribute ("TaskPinlist", "tooltip", "Pins on which to run the test");
}

DiagBridgeTM::~DiagBridgeTM()
{
    for (std::vector<BasicVar *>::iterator paramPointersIter = paramPointers.begin(); paramPointersIter != paramPointers.end(); paramPointersIter++)
        if (*paramPointersIter)
            delete *paramPointersIter;
}

TM_RETURN DiagBridgeTM::DoAction(TM_ACTION action)
{
    TM_RETURN actionReturn = TM_NO_RETURN;

    switch (action)
    {
    case TM_PREPARE_ON_DEMAND:
    case TM_PREPARE_ON_LOAD:
    case TM_INITIALIZE:
        actionReturn = TM_HAS_VALUE;
        SetValue(Initialize());
        break;
    case TM_EXECUTE:
        actionReturn = TM_HAS_RESULT;
        SetResult(Execute());
        break;
    case TM_PARAMETER_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(ParamCheck());
        break;
    case TM_RTV_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;
    }
    return actionReturn;
}

const BoolM DiagBridgeTM::Initialize()
{
    BoolM rval(false);
    bool firstTimeInit = NeedsInitialized();
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    int taskIndex = controlLayer->GetTaskIdFromName(taskName);
    if (taskIndex >= 0)
    {
        if (controlLayer->Initialize(taskIndex))
            rval = (controlLayer->GetTaskStatus(taskIndex) != UDS::DIAGSTATUS_ERROR);
            UpdateCharParameters(taskIndex);
    }
    else
    {
        std::ostringstream errmsg;
        errmsg << "DiagBridgeTM::Initialize() Error: taskName " << taskName << " was not found.";
        StringS error_message = errmsg.str().c_str();
        ERR.ReportError(ERR_GENERIC_CRITICAL, error_message, UTL_VOID, ACTIVE_SITES, UTL_VOID);
    }
    return rval;
}

const EnumM<TM_RESULT> DiagBridgeTM::Execute()
{
    // need to return a TMResultS but use int for now
    EnumM<TM_RESULT> rval(TM_NOTEST);
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    int taskIndex = controlLayer->GetTaskIdFromName(taskName);
    if (taskIndex >= 0)
    {
        UpdateCharParameters(taskIndex);
        controlLayer->SetConfiguredPins(configuredPins);
        if (controlLayer->ExecuteTask(taskIndex))   // execute the test
        {
            int status = controlLayer->GetTaskStatus(taskIndex); // get the result
            switch (status)
            {
            case UDS::DIAGSTATUS_NO_STATUS:     rval = TM_NOTEST; break;
            case UDS::DIAGSTATUS_PASS:          rval = TM_PASS; break;
            case UDS::DIAGSTATUS_FAIL:          rval = TM_FAIL; break;
            case UDS::DIAGSTATUS_DONE:          rval = TM_PASS; break;
            case UDS::DIAGSTATUS_RESET:         rval = TM_NOTEST; break;
            case UDS::DIAGSTATUS_INCOMPLETE:    rval = TM_NOTEST; break;
            case UDS::DIAGSTATUS_ERROR:         rval = TM_NOTEST; break;
            case UDS::DIAGSTATUS_NEEDS_RECAL:   rval = TM_NOTEST; break;
            }
        }
    }
    return rval;
}


const BoolM DiagBridgeTM::ParamCheck()
{
    BoolM rval(false);
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    int taskIndex = controlLayer->GetTaskIdFromName(taskName);
    if (taskIndex >= 0)
    {
        controlLayer->SetConfiguredPins(configuredPins);
        if (!NeedsInitialized()) // only call update if the initialization has been done
        {
            //
            // copy characterization parameters
            int  numParam = GetNumParameters();
            for (int ii = 2; ii < numParam; ii++) // first 2 params are internalname and pinlist
                controlLayer->SetCharParameter (taskIndex, GetParameterName(ii), GetParameterValue(ii));

            if (controlLayer->Update(taskIndex))
                rval = (controlLayer->GetTaskStatus(taskIndex) != UDS::DIAGSTATUS_ERROR);
        }
        else
            rval = true;
    }
    return rval;
}


void DiagBridgeTM::HandleError() const
{
}

static void DBTM_replace_periods(std::string &str)
{
    int len = str.size();
    for (int ii = 0; ii < len; ii++)
        if (str[ii] == '.')
            str[ii] = '_';
}

void DiagBridgeTM::UpdateCharParameters(int taskIndex)
{
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    int  numParam = controlLayer->GetNumCharParameter(taskIndex);
    for (int ii = 0; ii < numParam; ii++)
    {
        StringS paramName, desc;
        BasicVar defaultValue;
        if (controlLayer->GetCharParameter(taskIndex, ii, paramName, defaultValue, desc))
        {
            std::string real_name = (const char *)taskName;
            real_name += "_";
            real_name += (const char *)paramName;
            DBTM_replace_periods(real_name);
            std::set<std::string>::iterator opvarIt = opvarName.find(real_name);
            if (opvarIt == opvarName.end()) 		// creation will transfer default value to OpVar so updating parameter is not needed.
                CreateCharParam(real_name, defaultValue, desc);
            else
            {
                UTL::OpVar opvar(real_name.c_str());
                UTL::Expression expr = opvar.GetContent();
                BasicVar basic = expr.GetValue();
                switch (basic.GetType())
                {
                    case SV_STRING:                      // StringS
                        controlLayer->SetCharParameter((const char *)taskName, (const char *)paramName, (const char *)expr.GetInputString());
                        break;
                    case SV_BOOL:                        // BoolS
                        controlLayer->SetCharParameter((const char *)taskName, (const char *)paramName, bool(expr.GetBoolValue().GetScalarValue()));
                        break;
                    case SV_INT:                         // IntS
                        controlLayer->SetCharParameter((const char *)taskName, (const char *)paramName, int(expr.GetIntValue().GetScalarValue()));
                        if (defaultValue.GetType() == UTL::SV_FLOAT)
                            controlLayer->SetCharParameter((const char *)taskName, (const char *)paramName, double(expr.GetIntValue().GetScalarValue()));
                        else if (defaultValue.GetType() == UTL::SV_UINT)
                            controlLayer->SetCharParameter((const char *)taskName, (const char *)paramName, (unsigned int)(expr.GetIntValue().GetScalarValue()));
                        else
                            controlLayer->SetCharParameter((const char *)taskName, (const char *)paramName, int(expr.GetIntValue().GetScalarValue()));
                        break;
                    case SV_UINT:                        // UnsignedS
                        if (defaultValue.GetType() == UTL::SV_FLOAT)
                            controlLayer->SetCharParameter((const char *)taskName, (const char *)paramName, double(expr.GetIntValue().GetScalarValue()));
                        else if (defaultValue.GetType() == UTL::SV_INT)
                            controlLayer->SetCharParameter((const char *)taskName, (const char *)paramName, int(expr.GetIntValue().GetScalarValue()));
                        else
                            controlLayer->SetCharParameter((const char *)taskName, (const char *)paramName, (unsigned int)(expr.GetIntValue().GetScalarValue()));
                        break;
                    case SV_FLOAT:                       // FloatS
                        if (defaultValue.GetType() == UTL::SV_INT)
                            controlLayer->SetCharParameter((const char *)taskName, (const char *)paramName, int(expr.GetFloatValue().GetScalarValue()));
                        else if (defaultValue.GetType() == UTL::SV_UINT)
                            controlLayer->SetCharParameter((const char *)taskName, (const char *)paramName, (unsigned int)(expr.GetFloatValue().GetScalarValue()));
                        else
                            controlLayer->SetCharParameter((const char *)taskName, (const char *)paramName, expr.GetFloatValue().GetScalarValue());
                        break;
                }
            }
        }
    }
}

void DiagBridgeTM::CreateCharParam(const std::string &rname, const UTL::BasicVar &defValue, const UTL::StringS &desc)
{
    UTL::OpVar opvar = UTL::OpVar::Find(rname.c_str());
    if (opvar == UTL::UTL_VOID)
    {
        opvar = UTL::OpVar::Create(rname.c_str());
        std::ostringstream defaultStream;
        switch (defValue.GetType())
        {
            case SV_STRING:                      // StringS
                defaultStream << "'" << defValue << "'";
                break;
            case SV_BOOL:                        // BoolS
                defaultStream << ((defValue.GetBoolS().GetScalarValue()) ? "TRUE" : "FALSE");
                break;
            case SV_INT:                         // IntS
                defaultStream << "int(" << defValue << ")";
                break;
            case SV_UINT:                        // UnsignedS
                defaultStream << "int(" << defValue << ")";
                break;
            case SV_FLOAT:                       // FloatS
                defaultStream << defValue;
                break;
        }
        opvar.SetContent(StringS(defaultStream.str().c_str()));
    }
    opvarName.insert(rname);			// record availability in OpVars
}
