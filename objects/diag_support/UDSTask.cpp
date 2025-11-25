/*************************************************************************\
* (c) Copyright 2010-2017 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "UDSTask.h"
#include "include/UDIAGS_ControlLayer.h"
#include "include/user/UnisonVars.h"
#include "include/dev/PinSupport.h"
#include "UDIAGS_ControlLayer.h"
#include "TestProg.hxx"
#include "dev/UTLDriverManager.h"
#include "UTL_UDSTaskDescription.h"
#include "utl_PinML.h"
#include "cosmos/cosmlib/bitmask/BitMask.h"
#include "cosmos/cosmlib/thread_support/AtomicCounter.h"
#include "UTL_ModelInterface.h"
using namespace UDS;
using namespace UTL;


    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // The UDSTask class will supply a set of methods to provide the Task initialization with the mechanisms to obtain 
    // the value of the Task parameters based off the name of the parameter. The API will expect a default value which 
    // is returned when the parameter is not found or the variable type does not match.
    template <class T> bool
    GetTaskParameterTemplate(            // will return true if found
                                 const StringS &TaskName, // Internal name of the task
                                 const StringS &Name,     // parameter name
                                 T &Value)                // returned value
    {
        bool rval = false;

        UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
        UTL_UDSGlobalTaskList *globalTaskList = controlLayer->GetGlobalTaskList();
        if (globalTaskList)
        {
            UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(TaskName);
            if (task)
                rval = (task->GetTaskParameter<T> (Name, Value));
        }
        return rval;
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // The UDSTask class will supply a set of methods to establish and read parameters that the end user will program.
    // The SMC+ GUI will supply the editor for the parameters. Establishing the parameters has to be done as part of 
    // the Initialize method in order for the parameters to be available to the end user before execution. The software 
    // will call the Update method upon any change by the user. The Task can read the parameters in the Update method 
    // and transfer them to local members or read the parameters upon execution (which may have some overhead time). 
    // The read API will expect a default value which is returned when the parameter is not found or the variable 
    // type does not match.

    template <class T> bool
    GetTaskLimitsTemplate(             // will return true if found
                               const StringS &TaskName,    // Internal name of the task
                               const StringS &Name,        // Limit Name
                               T &Condition,        // Condition value
                               T &Expected,         // Expected value
                               T &LoLimit,          // Low limit value
                               T &HiLimit)          // High limit value
    {
        bool rval = false;
        UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
        UTL_UDSGlobalTaskList *globalTaskList = controlLayer->GetGlobalTaskList();

        if (globalTaskList)
        {
            UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(TaskName);
            if (task)
                rval = task->GetTaskLimits<T> (Name, Expected, LoLimit, HiLimit, Condition);
        }
        return rval;
    }


    template <class T> bool
    GetCharParameterTemplate(              // will return true if found
                                   const StringS &TaskName,    // Internal name of the task
                                   const StringS &Name,        // parameter name
                                   T &Value)                   // returned value
    {
        bool rval = false;
        UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
        UTL_UDSGlobalTaskList *globalTaskList = controlLayer->GetGlobalTaskList();
        if (globalTaskList)
        {
            UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(TaskName);
            if (task)
            {
                rval = task->GetTaskCharacterization<T> (Name, Value);
            }
        }
        return rval;
    }

    // Return true if the named char param has data type "pending" (subject to
    // change).
    bool
    GetCharParamPending(              // will return true if flag is set
                                   const StringS &TaskName,    // Internal name of the task
                                   const StringS &Name)        // parameter name
    {
        bool rval = false;
        UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
        UTL_UDSGlobalTaskList *globalTaskList = controlLayer->GetGlobalTaskList();
        if (globalTaskList) {
            UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(TaskName);
            if (task) {
                UTL_UDSTaskCharacterization *param = task->GetTaskCharacterizationByName(Name);
                if (param) {
                    rval = param->getPending();
                }
                else {
                    // cout << __func__ << " Warning:  no match found for task name " <<
                    // TaskName<< " param name " << Name <<endl;
                }
            }
        }
        return rval;
    }

    // Set or clear the data type "pending" flag for the named char param.
    void
    SetCharParamPending(              // will return true if flag is set
                                   const StringS &TaskName,    // Internal name of the task
                                   const StringS &Name,        // parameter name
                                   const bool    val)          // set/clear the pending flag
    {
        bool rval = false;
        UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
        UTL_UDSGlobalTaskList *globalTaskList = controlLayer->GetGlobalTaskList();
        if (globalTaskList) {
            UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(TaskName);
            if (task) {
                UTL_UDSTaskCharacterization *param = task->GetTaskCharacterizationByName(Name);
                param->setPending(val);
            }
            else {
                    // cout << __func__ << " Warning:  no match found for task name " <<
                    // TaskName<< " param name " << Name <<endl;
            }
        }
    }

    template <class T> bool
    SetCharParameter(              // will return true if found
                                   const StringS &TaskName,    // Internal name of the task
                                   const StringS &Name,        // parameter name
                                   T Value)                   // value to store
    {
        bool rval = false;
        UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
        UTL_UDSGlobalTaskList *globalTaskList = controlLayer->GetGlobalTaskList();
        if (globalTaskList)
        {
            UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(TaskName);
            if (task)
            {
                const char *description;
                rval = task->SetTaskCharacterization<T> (Name, Value);
            }
        }
        return rval;
    }


    // This overload sets the char param to a new value and changes the data
    // type, too.  The bool arg serves to distinguish it from the other overload.
    template <class T> bool
    SetCharParameter(              // will return true if found
                                   const StringS &TaskName,    // Internal name of the task
                                   const StringS &Name,        // parameter name
                                   T Value,
                                   bool /*changeDataType*/)
    {
        bool rval = false;
        UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
        UTL_UDSGlobalTaskList *globalTaskList = controlLayer->GetGlobalTaskList();
        if (globalTaskList)
        {
            UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(TaskName);
            if (task)
            {
                const char *description;
                rval = task->SetTaskCharacterization<T> (Name, Value, true);
            }
        }
        return rval;
    }

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The UDSTask class will supply a set of methods to establish and read parameters that the end user will program. 
// The SMC+ GUI will supply the editor for the parameters. Establishing the parameters has to be done as part of 
// the Initialize method in order for the parameters to be available to the end user before execution. The software 
// will call the Update method upon any change by the user. The Task can read the parameters in the Update method 
// and transfer them to local members or read the parameters upon execution (which may have some overhead time). 
// The read API will expect a default value which is returned when the parameter is not found or the variable type 
// does not match.

bool
AddCharParameterTemplate(
                const StringS &TaskName,    // Internal name of the task
                const StringS &Name,        // name of parameter
                const StringS &Desc,        // description of parameter
                BasicVar Default)          // what a clear in GUI will use
{
    bool rval = false;
    if (Default == UTL_VOID)
    {
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "AddCharParameter Error: Default value unspecified.");
        return false;
    }
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = controlLayer->GetGlobalTaskList();
    if (globalTaskList)
    {
        UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(TaskName);
        if (task)
        {
            switch (Default.GetType())
            {
            case SV_INT: 
                rval = task->AddTaskCharacterization<int> (Name, Default.GetIntS(), Desc);
                break;
            case SV_UINT:
                rval = task->AddTaskCharacterization<unsigned int> (Name, Default.GetUnsignedS(), Desc);
                break;
            case SV_FLOAT:
                rval = task->AddTaskCharacterization<double> (Name, Default.GetFloatS(), Desc);
                break;
            case SV_BOOL:
                rval = task->AddTaskCharacterization<bool> (Name, Default.GetBoolS(), Desc);
                break;
            case SV_STRING:
                rval = task->AddTaskCharacterization<const char *> (Name, Default.GetStringS(), Desc);
                break;
            default:
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "AddCharParameter Error: Default value has an illegal type");
                break;
            }

        }
    }
    return rval;
}




UDSTask *UDSTask::currentTask = NULL;  // init static variable

UDSTask::UDSTask() : InternalName(""), ExternalName(""), taskStatus(DIAGSTATUS_NO_STATUS), STDFName("")
{
}

UTL::IntS  UDSTask::GetNumTaskParams ()                                      // number of parameters available for this task
{
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = (controlLayer) ? controlLayer->GetGlobalTaskList() : NULL;
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    UTL::IntS rval = (task) ? task->GetNumberOfTaskParams() : -1;

    return rval;
}

UTL::StringS UDSTask::GetTaskParamName (UTL::IntS index)                       // name of task parameter
{
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = (controlLayer) ? controlLayer->GetGlobalTaskList() : NULL;
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    UTL_UDSTaskParameter *param = (task) ? task->GetTaskParameterByIndex(index) : NULL;
    UTL::StringS rval = (param) ? param->GetParameterName() : "";
    return rval;
}

UTL::SV_TYPE UDSTask::GetTaskParamType (UTL::IntS index) // type of task parameter
{
    UTL::SV_TYPE type = SV_TYPE_NONE;
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = (controlLayer) ? controlLayer->GetGlobalTaskList() : NULL;
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    UTL_UDSTaskParameter *param = (task) ? task->GetTaskParameterByIndex(index) : NULL;
    DataType int_type = (param) ? param->GetDataType() : TYPE_NOTYPE;
    switch (int_type)
    {
    case TYPE_INT:       type = SV_INT; break;
    case TYPE_UINT:      type = SV_UINT; break;
    case TYPE_STRING:    type = SV_STRING; break;
    case TYPE_FLOAT:     type = SV_FLOAT; break; // is this legal?
    case TYPE_DOUBLE:    type = SV_FLOAT; break;
    case TYPE_BOOL:      type = SV_BOOL; break;
    default:             type = SV_TYPE_NONE;
    }
    return (type);
}

bool UDSTask::GetTaskParamType (const UTL::StringS &Name, UTL::SV_TYPE &type) 
{
    type = SV_TYPE_NONE;
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = (controlLayer) ? controlLayer->GetGlobalTaskList() : NULL;
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    int index = -1;
    if (task && task->foundParameterSet((const char *)Name, index))
        type = GetTaskParamType (index);
    return (type != SV_TYPE_NONE);
}
                                                                        
bool UDSTask::GetTaskParameter( // will return true if found
                                const StringS &Name,        // parameter name
                                IntS &Value,            // returned value
                                const IntS &Default) const      // default value
{
    int value = Default;
    bool rval = GetTaskParameterTemplate<int> (InternalName, Name, value);
    Value = value;
    return rval;
}

bool UDSTask::GetTaskParameter( // will return true if found
                                const StringS &Name,        // parameter name
                                UnsignedS &Value,       // returned value
                                const UnsignedS &Default) const   // default value
{
    unsigned int value = Default;
    bool rval = GetTaskParameterTemplate<unsigned int> (InternalName, Name, value);
    Value = value;
    return rval;
}

bool UDSTask::GetTaskParameter( // will return true if found
                                const StringS &Name,        // parameter name
                                FloatS &Value,          // returned value
                                const FloatS &Default) const     // default value
{
    double value = Default;
    bool rval = GetTaskParameterTemplate<double> (InternalName, Name, value);
    Value = value;
    return rval;
}

bool UDSTask::GetTaskParameter( // will return true if found
                                const StringS &Name,        // parameter name
                                StringS &Value,         // returned value
                                const StringS &Default) const    // default value
{
    const char *value = Default;
    bool rval = GetTaskParameterTemplate<const char *> (InternalName, Name, value);
    Value = value;
    return rval;
}

bool UDSTask::GetTaskParameter( // will return true if found
                                const StringS &Name,      // parameter name
                                BoolS &Value,           // returned value
                                const BoolS &Default) const      // default value
{
    bool value = Default;
    bool rval = GetTaskParameterTemplate<bool> (InternalName, Name, value);
    Value = value;
    return rval;
}

UTL::IntS  UDSTask::GetNumTaskLimits ()                                      // number of limits available for this task
{
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = (controlLayer) ? controlLayer->GetGlobalTaskList() : NULL;
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    UTL::IntS rval = (task) ? task->GetNumberOfTaskLimits() : -1;

    return rval;
}

UTL::StringS UDSTask::GetTaskLimitName (UTL::IntS index)                       // name of task parameter
{
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = (controlLayer) ? controlLayer->GetGlobalTaskList() : NULL;
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    UTL_UDSTaskLimits *param = (task) ? task->GetTaskLimitsByIndex(index) : NULL;
    UTL::StringS rval = (param) ? param->GetLimitName() : "";
    return rval;
}

UTL::SV_TYPE UDSTask::GetTaskLimitType (UTL::IntS index) // type of task parameter
{
    UTL::SV_TYPE type = SV_TYPE_NONE;
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = (controlLayer) ? controlLayer->GetGlobalTaskList() : NULL;
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    UTL_UDSTaskLimits *param = (task) ? task->GetTaskLimitsByIndex(index) : NULL;
    DataType int_type = (param) ? param->GetDataType() : TYPE_NOTYPE;
    switch (int_type)
    {
    case TYPE_INT:       type = SV_INT; break;
    case TYPE_UINT:      type = SV_UINT; break;
    case TYPE_STRING:    type = SV_STRING; break;
    case TYPE_FLOAT:     type = SV_FLOAT; break; // is this legal?
    case TYPE_DOUBLE:    type = SV_FLOAT; break;
    case TYPE_BOOL:      type = SV_BOOL; break;
    default:             type = SV_TYPE_NONE;
    }
    return (type);
}

bool UDSTask::GetTaskLimitType (const UTL::StringS &Name, UTL::SV_TYPE &type) 
{
    type = SV_TYPE_NONE;
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = (controlLayer) ? controlLayer->GetGlobalTaskList() : NULL;
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    int index = -1;
    if (task && task->foundLimitSet((const char *)Name, index))
        type = GetTaskLimitType (index);
    return (type != SV_TYPE_NONE);
}
 
bool UDSTask::GetTaskLimits(             // will return true if found
    const StringS &Name,        // Limit Name
    IntS &Expected,         // Expected value
    IntS &LoLimit,          // Low limit value
    IntS &HiLimit,          // High limit value
    const IntS &ExDef,      // Expect default value
    const IntS &LoDef,      // Low default value
    const IntS &HiDef) const    // High default value
{
    int value = ExDef, lolimit = LoDef, hilimit = HiDef, cond = 0;
    bool rval = GetTaskLimitsTemplate<int> (InternalName, Name, cond, value, lolimit, hilimit);
    Expected = value;
    LoLimit = lolimit;
    HiLimit = hilimit;
    return rval;
}

bool UDSTask::GetTaskLimits(             // will return true if found
    const StringS &Name,        // Limit Name
    UnsignedS &Expected,         // Expected value
    UnsignedS &LoLimit,          // Low limit value
    UnsignedS &HiLimit,          // High limit value
    const UnsignedS &ExDef,      // Expect default value
    const UnsignedS &LoDef,      // Low default value
    const UnsignedS &HiDef) const     // High default value
{
    unsigned int value = ExDef, lolimit = LoDef, hilimit = HiDef, cond = 0;
    bool rval = GetTaskLimitsTemplate<unsigned int> (InternalName, Name, cond, value, lolimit, hilimit);
    Expected = value;
    LoLimit = lolimit;
    HiLimit = hilimit;
    return rval;
}

bool UDSTask::GetTaskLimits(             // will return true if found
    const StringS &Name,        // Limit Name
    FloatS &Expected,         // Expected value
    FloatS &LoLimit,          // Low limit value
    FloatS &HiLimit,          // High limit value
    const FloatS &ExDef,      // Expect default value
    const FloatS &LoDef,      // Low default value
    const FloatS &HiDef) const     // High default value
{
    double value = ExDef, lolimit = LoDef, hilimit = HiDef, cond = 0.0;
    bool rval = GetTaskLimitsTemplate<double> (InternalName, Name, cond, value, lolimit, hilimit);
    Expected = value;
    LoLimit = lolimit;
    HiLimit = hilimit;
    return rval;
}

bool UDSTask::GetTaskLimits(             // will return true if found
    const StringS &Name,        // Limit Name
    StringS &Expected,         // Expected value
    StringS &LoLimit,          // Low limit value
    StringS &HiLimit,          // High limit value
    const StringS &ExDef,      // Expect default value
    const StringS &LoDef,      // Low default value
    const StringS &HiDef) const     // High default value
{
    const char *value= ExDef , *lolimit = LoDef, *hilimit = HiDef, *cond = "0";
    bool rval = GetTaskLimitsTemplate<const char *> (InternalName, Name, cond, value, lolimit, hilimit);
    Expected = value;
    LoLimit = lolimit;
    HiLimit = hilimit;
    return rval;
}


bool UDSTask::GetTaskLimits(             // will return true if found
    const StringS &Name,        // Limit Name
    IntS &Condition,        // Condition value
    IntS &Expected,         // Expected value
    IntS &LoLimit,          // Low limit value
    IntS &HiLimit,          // High limit value
    const IntS &CondDef,    // Condition Default value
    const IntS &ExDef,      // Expect default value
    const IntS &LoDef,      // Low default value
    const IntS &HiDef) const    // High default value
{
    int value = ExDef, lolimit = LoDef, hilimit = HiDef, cond = CondDef;
    bool rval = GetTaskLimitsTemplate<int> (InternalName, Name, cond, value, lolimit, hilimit);
    Expected = value;
    LoLimit = lolimit;
    HiLimit = hilimit;
    Condition = cond;
    return rval;
}

bool UDSTask::GetTaskLimits(             // will return true if found
    const StringS &Name,        // Limit Name
    UnsignedS &Condition,        // Condition value
    UnsignedS &Expected,         // Expected value
    UnsignedS &LoLimit,          // Low limit value
    UnsignedS &HiLimit,          // High limit value
    const UnsignedS &CondDef,    // Condition Default value
    const UnsignedS &ExDef,      // Expect default value
    const UnsignedS &LoDef,      // Low default value
    const UnsignedS &HiDef) const     // High default value
{
    unsigned int value = ExDef, lolimit = LoDef, hilimit = HiDef, cond = CondDef;
    bool rval = GetTaskLimitsTemplate<unsigned int> (InternalName, Name, cond, value, lolimit, hilimit);
    Expected = value;
    LoLimit = lolimit;
    HiLimit = hilimit;
    Condition = cond;
    return rval;
}

bool UDSTask::GetTaskLimits(             // will return true if found
    const StringS &Name,        // Limit Name
    FloatS &Condition,        // condition value
    FloatS &Expected,         // Expected value
    FloatS &LoLimit,          // Low limit value
    FloatS &HiLimit,          // High limit value
    const FloatS &CondDef,    // condition default value
    const FloatS &ExDef,      // Expect default value
    const FloatS &LoDef,      // Low default value
    const FloatS &HiDef) const     // High default value
{
    double value = ExDef, lolimit = LoDef, hilimit = HiDef, cond = CondDef;
    bool rval = GetTaskLimitsTemplate<double> (InternalName, Name, cond, value, lolimit, hilimit);
    Expected = value;
    LoLimit = lolimit;
    HiLimit = hilimit;
    Condition = cond;
    return rval;
}

bool UDSTask::GetTaskLimits(             // will return true if found
    const StringS &Name,        // Limit Name
    StringS &Condition,        // condition value
    StringS &Expected,         // Expected value
    StringS &LoLimit,          // Low limit value
    StringS &HiLimit,          // High limit value
    const StringS &CondDef,    // condition default value
    const StringS &ExDef,      // Expect default value
    const StringS &LoDef,      // Low default value
    const StringS &HiDef) const     // High default value
{
    const char *value= ExDef , *lolimit = LoDef, *hilimit = HiDef, *cond = CondDef;
    bool rval = GetTaskLimitsTemplate<const char *> (InternalName, Name, cond, value, lolimit, hilimit);
    Expected = value;
    LoLimit = lolimit;
    HiLimit = hilimit;
    Condition = cond;
    return rval;
}

UTL::IntS  UDSTask::GetNumCharParams ()                                      // number of parameters available for this task
{
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = (controlLayer) ? controlLayer->GetGlobalTaskList() : NULL;
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    UTL::IntS rval = (task) ? task->GetNumberOfTaskChars() : -1;

    return rval;
}

UTL::StringS UDSTask::GetCharParamName (UTL::IntS index)                       // name of task parameter
{
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = (controlLayer) ? controlLayer->GetGlobalTaskList() : NULL;
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    UTL_UDSTaskCharacterization *param = (task) ? task->GetTaskCharacterizationByIndex(index) : NULL;
    UTL::StringS rval = (param) ? param->GetCharName() : "";
    return rval;
}

UTL::SV_TYPE UDSTask::GetCharParamType (UTL::IntS index) const // type of task parameter
{
    UTL::SV_TYPE type = SV_TYPE_NONE;
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = (controlLayer) ? controlLayer->GetGlobalTaskList() : NULL;
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    UTL_UDSTaskCharacterization *param = (task) ? task->GetTaskCharacterizationByIndex(index) : NULL;
    DataType int_type = (param) ? param->GetDataType() : TYPE_NOTYPE;
    switch (int_type)
    {
    case TYPE_INT:       type = SV_INT; break;
    case TYPE_UINT:      type = SV_UINT; break;
    case TYPE_STRING:    type = SV_STRING; break;
    case TYPE_FLOAT:     type = SV_FLOAT; break; // is this legal?
    case TYPE_DOUBLE:    type = SV_FLOAT; break;
    case TYPE_BOOL:      type = SV_BOOL; break;
    default:             type = SV_TYPE_NONE;
    }
    return (type);
}

bool UDSTask::GetCharParamType (const UTL::StringS &Name, UTL::SV_TYPE &type) const
{
    type = SV_TYPE_NONE;
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = (controlLayer) ? controlLayer->GetGlobalTaskList() : NULL;
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    int index = -1;
    if (task && task->foundCharSet((const char *)Name, index))
        type = GetCharParamType (index);
    return (type != SV_TYPE_NONE);
}
                                                                        

bool UDSTask::AddCharParameter(
    const StringS &Name,        // name of parameter
    const StringS &Desc,        // description of parameter
    const BasicVar &Default) const   // what a clear in GUI will use
{
    // Do not add the same char param twice.  This will ignore a second
    // attempt to add a char param with the same name.  This bug (a hole in
    // error checking) has existed since SMC+ was introduced, and has been
    // fixed now because char params are now allowed in the setup.xml

    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    UTL_UDSGlobalTaskList *globalTaskList = (controlLayer) ? controlLayer->GetGlobalTaskList() : NULL;
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    int index = -1;
    if (task && task->foundCharSet((const char *)Name, index)) {
        if (index >= 0) {
            // Exception to the above comment: if the previous description string is null (as
            // would be the case when loading from a saved setup list), then we will update the
            // description here (but not the value).
            char *prevDescrip = 0;
            if (task->GetTaskCharDescription(Name, prevDescrip)) {
                if (!prevDescrip || (!strcmp(prevDescrip, ""))) {
                    return task->SetTaskCharDescription(Name, Desc);
                }
            }
            return false;
        }
    }

    return AddCharParameterTemplate (InternalName, Name, Desc, Default);
}

bool UDSTask::GetCharParameter(              // will return true if found
    const StringS &Name,        // parameter name
    IntS &Value) const     // returned value
{
    int value;
    if (GetCharParamPending(InternalName, Name)) {
        // If this char param was marked as "data type pending", then the
        // pending value is represented as a string.  Convert string to integer (the
        // type expected by the caller) and clear the flag.  If any step in
        // the process fails, return status = false, do not throw an
        // exception.
        try {
            const char *sval = 0;
            bool rrval = GetCharParameterTemplate<const char *> (InternalName, Name, sval);
            errno = 0;
            int ival = strtol(sval, 0/*endptr*/, 10/*base*/);
            if (errno != 0)
                return false;
            SetCharParameter(InternalName, Name, ival, true);
        }
        catch (...) {
          // cout << "Convert char param failed, " << __FILE__ <<" "<< __LINE__<<endl;
          return false;
        }
    }
    bool rval = GetCharParameterTemplate<int> (InternalName, Name, value);
    Value = value;
    return rval;
}

bool UDSTask::GetCharParameter(              // will return true if found
    const StringS &Name,        // parameter name
    UnsignedS &Value) const     // returned value
{
    unsigned int value;

    if (GetCharParamPending(InternalName, Name)) {
        // See comments for GetCharParameter(StringS, IntS).
        try {
            const char *sval = 0;
            bool rrval = GetCharParameterTemplate<const char *> (InternalName, Name, sval);
            // errno is a per-thread global, this code is thread-safe.
            errno = 0;
            unsigned long uval = strtoul(sval, 0/*endptr*/, 10/*base*/);
            if (errno != 0)
                return false;
            SetCharParameter(InternalName, Name, static_cast<unsigned>(uval), true);
        }
        catch (...) {
          // cout << "Convert char param failed, " << __FILE__ <<" "<< __LINE__<<endl;
          return false;
        }
    }

    bool rval = GetCharParameterTemplate<unsigned int> (InternalName, Name, value);
    Value = value;
    return rval;
}

bool UDSTask::GetCharParameter(              // will return true if found
    const StringS &Name,        // parameter name
    FloatS &Value) const     // returned value
{
    double value;

    if (GetCharParamPending(InternalName, Name)) {
        // See comments for GetCharParameter(StringS, IntS).
        try {
            const char *sval = 0;
            bool rrval = GetCharParameterTemplate<const char *> (InternalName, Name, sval);
            errno = 0;
            double dval = strtod(sval, 0/*endptr*/);
            if (errno != 0)
                return false;
            SetCharParameter(InternalName, Name, static_cast<double>(dval), true);
        }
        catch (...) {
          // cout << "Convert char param failed, " << __FILE__ <<" "<< __LINE__<<endl;
          return false;
        }
    }

    bool rval = GetCharParameterTemplate<double> (InternalName, Name, value);
    Value = value;
    return rval;
}

bool UDSTask::GetCharParameter(              // will return true if found
    const StringS &Name,        // parameter name
    BoolS &Value) const     // returned value
{
    bool value;

    if (GetCharParamPending(InternalName, Name)) {
        // See comments for GetCharParameter(StringS, IntS).
        try {
            const char *sval = 0;
            bool rrval = GetCharParameterTemplate<const char *> (InternalName, Name, sval);
            bool bval = false;
            if (strncasecmp(sval, "true", 4) == 0)
                bval = true;
            SetCharParameter(InternalName, Name, static_cast<bool>(bval), true);
        }
        catch (...) {
          // cout << "Convert char param failed, " << __FILE__ <<" "<< __LINE__<<endl;
          return false;
        }
    }

    bool rval = GetCharParameterTemplate<bool> (InternalName, Name, value);
    Value = value;
    return rval;
}

bool UDSTask::GetCharParameter(              // will return true if found
    const StringS &Name,        // parameter name
    StringS &Value) const     // returned value
{
    const char *value;

    if (GetCharParamPending(InternalName, Name)) {
        // See comments for GetCharParameter(StringS, IntS).
        // In addition, no type conversion is needed here, because the data
        // type is already a string.  Just clear the pending flag.
        try {
            const char *sval = 0;
            bool rrval = GetCharParameterTemplate<const char *> (InternalName, Name, sval);
            SetCharParamPending(InternalName, Name, false);
        }
        catch (...) {
          // cout << "Convert char param failed, " << __FILE__ <<" "<< __LINE__<<endl;
          return false;
        }
    }

    bool rval = GetCharParameterTemplate<const char *> (InternalName, Name, value);

	// If the char parameter does not exit, the variable value will not be assigned. 
	// The variable value could be any address at this time. If the variable value 
	// contains the address is a system reserved address, it may cause the dereference 
	// exception during the time to execute "Value = value;" statement.
	if (!rval)
	{
		Value = "";
	}
	else
	{
    	Value = value;
	}

    return rval;
}

DiagRoles UDSTask::GetUserRole()           // user role being used
{
    DiagRoles rval = ROLE_UNDEFINED;
    UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
    if (global)
        rval = global->GetUserRole();
    return rval;
}


bool UDSTask::GetFactoryMode()          // OpVar FactoryMode is on/off
{
    bool rval = false;
    UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
    if (global)
        rval = global->GetFactoryMode();
    return rval;
}


UDS::DlogLevel UDSTask::GetDlogLevel()       // Datalog collection
{
    UDS::DlogLevel rval = DLOG_OFF;
    UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
    if (global)
        rval = global->GetDlogLevel();
    return rval;
}

bool UDSTask::GetBinaryDlog()            // Dlog to STDF
{
    bool rval = false;
    UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
    if (global)
        rval = global->GetBinaryDlog();
    return rval;
}

bool UDSTask::GetHaltOnFail()            // halt execution on fail
{
    bool rval = false;
    UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
    if (global)
        rval = global->GetHaltOnFail();
    return rval;
}

bool UDSTask::GetBreakOnFail()          // break on fail enable
{
    bool rval = false;
    UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
    if (global)
        rval = global->GetBreakOnFail();
    return rval;
}

bool UDSTask::GetBreakOnTask()          // break on task enable?
{
    bool rval = true;
    const UDSTask *curTask = UDSTask::GetCurrentTask();
    if (curTask) {
        const char *intName = curTask->GetInternalName();
        UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
        UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(intName) : NULL;
        // Per Lew, if it is call from SMC+ then it will be get from current task, else return true
        if (task && (tr_sp->GetSmcPid() > -1)) 
            rval = task->IsBreakpointEnable();
    }
    return rval;
}

UTL::StringS UDSTask::GetBreakOnTestID()      // break on TestID number
{
    UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
    UTL::StringS rval = (global) ? global->GetBreakOnTestID() : "";
    return rval;
}


bool UDSTask::GetBreakEnable()         // breakEnable on/off
{
    bool rval = false;
    UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
    if (global)
        rval = global->GetBreakEnable();
    return rval;
}


double UDSTask::GetBreakOnPercentLimits() // break when measurement value is > the percentage value
{
    double rval = 0.0;
    UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
    if (global)
        rval = global->GetBreakOnPercentLimits();
    return rval;
}


unsigned UDSTask::GetLoopCount()          // running loop count
{
    unsigned rval = TR_NO_INT;
    UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
    if (global)
        rval = global->GetLoopCount();
    return rval;
}



// utility function use to trim blanks at the beginning and end of a HWType string
void TrimString(std::string& str)
{
    std::string::size_type pos = str.find_last_not_of(' ');
    if(pos != std::string::npos) {
        str.erase(pos + 1);
        pos = str.find_first_not_of(' ');
        if(pos != std::string::npos) str.erase(0, pos);
    } else 
        str.erase(str.begin(), str.end());
}

utl_HWAttr UDSTask::GetTaskHWAttr() const
{
    utl_HWAttr rval;
    UTL_DRIVER_MANAGER *pDM = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    if (globalTaskList && pDM)
    {
        UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(GetInternalName());
        if (task)
        {
            utl_HWAttr filter;
            int hardware_type = -1;
            std::string delimiters = ",";
            std::string hwtypeStr = task->GetHardwareTypeStr();
            std::string::size_type lastPos = hwtypeStr.find_first_not_of(delimiters, 0); // skip delimiters at beginning.
            std::string::size_type pos = hwtypeStr.find_first_of(delimiters, lastPos); // find first "non-delimiter".

            while (std::string::npos != pos || std::string::npos != lastPos)
            {
                std::string hwtypeToken = hwtypeStr.substr(lastPos, pos - lastPos);
                TrimString(hwtypeToken);
                hardware_type = pDM->GetHardwareType(hwtypeToken.c_str()); 
                lastPos = hwtypeStr.find_first_not_of(delimiters, pos);// skip delimiters.  Note the "not_of"   
                pos = hwtypeStr.find_first_of(delimiters, lastPos);// find next "non-delimiter"

                if (hardware_type != -1)
                {
                    rval += hardware_type;
                }
                else {
                }
            }
        }
        else
        {
            char buff[10];
            sprintf (buff, "%s", EV_NS((const char *)GetInternalName()));
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "UDSTask::GetTaskHWAttr() critical error. Task not found:", (const PinML)UTL_VOID, NO_SITES, "Task Name", (StringS)buff, __FILE__, __LINE__);
        }
    }
    return rval;
}

// Similar to GetTaskHWAttr, but returns the hardwarwe type mask for the
// associated hardware type, that is, for <AssociatedHwType> in the XML.
utl_HWAttr UDSTask::GetTaskAssociatedHWAttr() const
{
    utl_HWAttr rval;
    UTL_DRIVER_MANAGER *pDM = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    if (globalTaskList && pDM)
    {
        UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(GetInternalName());
        if (task)
        {
            utl_HWAttr filter;
            int assoc_hardware_type = -1;
            std::string delimiters = ",";
            std::string assocHwtypeStr = task->GetAssociatedHwTypeStr();
            std::string::size_type lastPos = assocHwtypeStr.find_first_not_of(delimiters, 0); // skip delimiters at beginning.
            std::string::size_type pos = assocHwtypeStr.find_first_of(delimiters, lastPos); // find first "non-delimiter".

            while (std::string::npos != pos || std::string::npos != lastPos)
            {
                std::string assocHwTypeToken = assocHwtypeStr.substr(lastPos, pos - lastPos);
                TrimString(assocHwTypeToken);
                assoc_hardware_type = pDM->GetHardwareType(assocHwTypeToken.c_str()); 
                lastPos = assocHwtypeStr.find_first_not_of(delimiters, pos);// skip delimiters.  Note the "not_of"   
                pos = assocHwtypeStr.find_first_of(delimiters, lastPos);// find next "non-delimiter"
                if (assoc_hardware_type != -1)
                {
                    rval += assoc_hardware_type;
                }
                else
                {
                    char buff[80];
                    sprintf (buff, "%s", EV_NS(assocHwTypeToken.c_str()));
                    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "UDSTask::GetTaskAssociatedHWAttr() critical error. Hardware type not recognized:", (const PinML)UTL_VOID, NO_SITES, "hardware type", (StringS)buff, __FILE__, __LINE__);
                }
            }
        }
        else
        {
            char buff[10];
            sprintf (buff, "%s", EV_NS((const char *)GetInternalName()));
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "UDSTask::GetTaskAssociatedHWAttr() critical error. Task not found:", (const PinML)UTL_VOID, NO_SITES, "Task Name", (StringS)buff, __FILE__, __LINE__);
        }
    }
    return rval;
}


const UTL::StringS UDSTask::GetAttributes() const    // attributes of task
{
    UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    UTL::StringS rval = (task) ? task->GetAttributes() : "";
    return rval;
}

// Return the hardware type name(s) from the global task list.
// If multiple hardware types apply, this will return a comma-separated list.
const UTL::StringS UDSTask::GetHardwareTypeNames() const
{
    UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    UTL::StringS rval = (task) ? task->GetHardwareTypeStr() : "";
    return rval;
}

// Return the associated hardware type name(s) from the global task list.
// If multiple hardware types apply, this will return a comma-separated list.
const UTL::StringS UDSTask::GetAssociatedHwTypeNames() const
{
    UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    UTL::StringS rval = (task) ? task->GetAssociatedHwTypeStr() : "";
    return rval;
}

// This method in the UDSTask base class will route the request for init,
// execute, or cleanup to the appropriate Unison physical driver.
void UDSTask::DcvDispatch(UTL_DISPATCH_ACTION action,
       const UTL::StringS        taskName,
       const UTL::StringS        libName,
       const utl_IPinML&         iPins,
       const UTL::StringS        hardwareType)
{
    int retval = UTL_Execute3rdPartyDiag(action, libName, taskName, hardwareType, iPins);
    // Set status in the global task list.
    if (action == UTL_DCV_TASK_EXECUTE)
      SetStatus(static_cast<UDS::DiagStatus>(retval));
}


const utl_IPinML UDSTask::GetInventoryPins() // Get all pins in inventory
{
    utl_IPinML rval;
    PinML allPins("ALL_PINS");
    if (allPins.ValidGroup())
        rval = UTL_GetInternalPinML(allPins);
    return rval;
}

const utl_IPinML UDSTask::GetTaskInventoryPins() // Get all pins that match the Hardware Type Attribute in Task Description 
{
    utl_IPinML rval = GetInventoryPins();
    if (currentTask)
        rval.SetFilter (currentTask->GetTaskHWAttr());
    return rval;
}

// Configuration Access
const utl_IPinML UDSTask::GetConfiguredPins()    // Get all configured pins
{
    utl_IPinML rval;       
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    PinML configured_pins = controlLayer->GetConfiguredPins();
    if (configured_pins.ValidGroup())
        rval = UTL_GetInternalPinML(configured_pins);
    return rval;
}

// Get all pins that match the Hardware Type Attribute in Task Description
const utl_IPinML UDSTask::GetTaskConfiguredPins()
{
  return GetTaskFilteredPins();
}

// This can be set by environment variable or set it manually in the debugger.
static int DEBUG_PRINT = 0;

// Return a group that has ONLY pins that match the Hardware Type Attribute
// in Task Description.  This is done by iterating through the filtered pin
// list, and creating a new (unfiltered) pin list that has only the desired
// pins.
const utl_IPinML UDSTask::GetTaskFilteredPins()
{
  static char *env = getenv("LTXC_DEBUG_TASK_FILTERED_PINS");
  if (env) {
    DEBUG_PRINT = 1;
    if (*env) {
      DEBUG_PRINT = atoi(env);
    }
  }

  if (DEBUG_PRINT) {
    const UDSTask *curTask = UDSTask::GetCurrentTask();
    UTL::StringS intName;
    if (curTask) {
      intName = curTask->GetInternalName();
    }
    std::cout << "UDSTask::GetTaskFilteredPins(" << intName << ")" << std::endl;
  }

  utl_IPinML allConfiguredPins = GetConfiguredPins();

  static PinML UDS_TaskPins;

  if (currentTask)
  {
    allConfiguredPins.SetFilter(currentTask->GetTaskHWAttr());

    utl_IPinMLIter pinIter ;
    UDS_TaskPins = ""; //reset the pinml
    // Iterate through all pins in the "configured" list.  This will
    // apply the pin filter(s), and result in a new pin list containing
    // only the desired pins (and no filter).
    for (pinIter = allConfiguredPins.Begin(); !pinIter.End(); pinIter++)
    {
      EV_Pgid pgid((*pinIter).GetPgid());
      const PinML pinml = UTL_GetPinMLFromPgid(pgid);
      if (DEBUG_PRINT) {
        std::cout << " " << pinml.GetName();
      }
      UDS_TaskPins += pinml;
    }
  }
  if (DEBUG_PRINT) std::cout << std::endl << std::endl;
  
  return(UTL_GetInternalPinML(UDS_TaskPins));
}


void UDSTask::SetStatus (DiagStatus status)
{
    taskStatus = status;
    UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    UTL_UDSTaskDesc* task = (globalTaskList) ? globalTaskList->GetTaskDesc(InternalName) : NULL;
    if (task)
        task->SetDiagStatus(status);
}
