#include "SureTestFamily.h"
#include "BaseObjSupport.h"
#include "UTL_UTest.h"
#include "TestProg.hxx"
#include "WriteDebugLog.h"
#include <set>

#include <UTLErrorHandlerSA.hxx>

using namespace std;
using namespace UTL;
using namespace stgcore;

namespace {
    // Number of the builtin parameters that should follow the user
    // parameters.
    const int num_trailing_builtins = 3;

    // Structured variable type names
    const char* svTypeNames[SV_MAX_TYPE] = {
        "<<none>>", // SV_TYPE_NONE
        "Int",      // SV_INT
        "Unsigned", // SV_UINT
        "Float",    // SV_FLOAT
        "Bool",     // SV_BOOL
        "String",   // SV_STRING
        "Pin",      // SV_PIN
        "Object",   // SV_OBJECT
        "Enum",     // SV_ENUM
        "ArrayOf",  // SV_ARRAY_OF
    };

    // Structured variable configuration names
    const char* svConfigNames[SV_MAX_CONFIG] = {
        "<<none>>", // SV_CONFIG_NONE
        "S",        // SV_SCALAR_S
        "M",        // SV_SCALAR_M
        "S1D",      // SV_ARRAY_S1D
        "M1D",      // SV_ARRAY_M1D
        "S2D",      // SV_ARRAY_S2D
        "M2D",      // SV_ARRAY_M2D
        "S3D",      // SV_ARRAY_S3D
        "M3D",      // SV_ARRAY_M3D
        "SL",       // SV_LIST_S
        "ML",       // SV_LIST_M
    };
}

SureTestFamily::SureTestFamily()
    : rowValueVar()
    , rowValueType(SV_TYPE_NONE)
    , rowValueConfig(SV_CONFIG_NONE)
    , rowValueTypeName("")
    , enables(0, BoolS(false))
    , values(0, BasicVar())
    , results(0, TM_NOTEST)
    , comments(0, StringS(""))
    , debugRow(-1)
    , debugMethod(false)
    , isShmoo(false)
{
    AddGlobalBreakpoint("AfterPreset");
    AddGlobalBreakpoint("AfterSetup");
    AddGlobalBreakpoint("AfterTest");
    // These parameters get added first. Later we will
    // insert the user parameters before the Value param
    TMFamily::AddInputParameter(enables, "Enable", "TRUE");
    SetParameterAttribute("Enable", "tooltip", "Enable execution of this row");
    SetParameterAttribute("Enable", "description", "Enable - Set to TRUE to execute this row. A disabled row does not contribute to the result of the SureTest. The default value for this parameter is TRUE.");
    SetParameterAttribute("Enable", "parameter-group", "Execute");
    TMFamily::AddOutputParameter(values, "Value");
    SetParameterAttribute("Value", "tooltip", "The resultant measurement value");
    // NOTE: Had to comment the follow "Value", "description" out from base class, so derived SureTest can define it. Without that it does not allow to redefine it (although documented such in TMFamily.h).
    // SetParameterAttribute("Value", "description", "Value - The resultant measurement value for row executed; otherwise, the value output will be set to UTL_VOID.");
    SetParameterAttribute("Value", "parameter-group", "Execute");
    TMFamily::AddOutputParameter(results, "Result");
    SetParameterAttribute("Result", "tooltip", "Result of the test for this row");
    SetParameterAttribute("Result", "description", "Result - Result of the test when limit structure is used for this row; otherwise, the result output will be set to TM_NOTEST.");
    SetParameterAttribute("Result", "parameter-group", "Execute");
    TMFamily::AddInputParameter(comments, "Comments");
    SetParameterAttribute("Comments", "tooltip", "Comment field");
    SetParameterAttribute("Comments", "description", "Comments - Optional comment field for test program documentation purposes.");
    SetParameterAttribute("Comments", "parameter-group", "Execute");
}

// Updated versions of AddInputParameter and AddOutputParameter
// have these changes:
// - Enforce restriction: all params must be ArrayOf
// - Automatically add params to a group called: Execute
void SureTestFamily::AddInputParameter(BasicVar& param, const StringS& name)
{
    AddInputParameter(param, name, "");
}

void SureTestFamily::AddInputParameter(BasicVar& param, const StringS& name,
                                 const StringS& defaultVal)
{
    // Check type is ArrayOf
    if (param.GetType() != SV_ARRAY_OF)
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                        "SureTest parameters can only be ArrayOf.");
        return;
    }
    // Special case for LimitStructure, it goes in between Value and Result. 
    // All other user parameters go in before Value
    bool isLimitStructure = (name == "LimitStructure");
    int insertPosition = isLimitStructure ? GetParameterIndex("Result") : GetParameterIndex("Value");
    TMFamily::InsertInputParameter(insertPosition, param, name, defaultVal);
    SetParameterAttribute(name, "parameter-group", "Execute");
    if (isLimitStructure)
        SetParameterAttribute(name, "restrict-type", "LimitStruct");
}

void SureTestFamily::AddInputParameter(UTL::Object&   param,
                                 const StringS& name)
{
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                    "SureTest parameters can only be ArrayOf.");
}

void SureTestFamily::AddInputParameter(UTL::Object&   param,
                                 const StringS& name, const StringS& defaultVal)
{
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                    "SureTest parameters can only be ArrayOf.");
}

void SureTestFamily::AddOutputParameter(BasicVar& param, const StringS& name)
{
    // Check type is ArrayOf
    if (param.GetType() != SV_ARRAY_OF)
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                        "SureTest parameters can only be ArrayOf.");
        return;
    }

    int insertPosition = GetParameterIndex("Value");
    TMFamily::InsertOutputParameter(insertPosition, param, name);
    SetParameterAttribute(name, "parameter-group", "Execute");
}

void SureTestFamily::AddOutputParameter(UTL::Object& param, const StringS& name)
{
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                    "SureTest parameters can only be ArrayOf.");
}

// Updated version of SetParameterAttribute prevents user from changing
// the parameter group.
void SureTestFamily::SetParameterAttribute(const StringS& paramName,
                                     const StringS& attrName, const StringS& attrValue)
{
    if ((attrName == "parameter-group") && (attrValue != "Execute"))
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                        "SureTest parameters can only be assigned to the Execute group.");
        return;
    }

    TMFamily::SetParameterAttribute(paramName, attrName, attrValue);
}

BasicVar SureTestFamily::GetRowValue(int rowIndex) const
{
    // TODO: Figure out if returning a copy is a performance issue.
    if ((rowIndex >= 0) && (rowIndex < enables.GetSize()))
    {
        return values[rowIndex];
    }

    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                    "GetRowValue: Row index out of range.");
    return UTL_VOID;
}

IntS SureTestFamily::GetRowCount() const
{
    return enables.GetSize();
}

// Set the measured value for a row.
void SureTestFamily::SetRowValue(int rowIndex, const BasicVar& val)
{
    std::string errorString = "";

    // Check for matching config and type.
    if (((rowValueConfig != SV_CONFIG_NONE) && (rowValueType != SV_TYPE_NONE))
        && ((val.GetConfig() != rowValueConfig) || (val.GetType() != rowValueType)))
    {
        // SetRowValue was previously called and this value is of the wrong
        // SV type.
        std::string typeName = std::string(svTypeNames[val.GetType()])
                               + ((val.GetType() == SV_ARRAY_OF) ? svTypeNames[val.GetArrayType()] : "")
                               + svConfigNames[val.GetConfig()];
        if (typeName == "<<none>><<none>>")
        {
            typeName = "<<none>>";
        }

        errorString = std::string("SetRowValue: Value of type '") + typeName
                      + "' does not match expected type of '" + rowValueTypeName + "'.";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorString.c_str());
        return;
    }

    if ((rowIndex >= 0) && (rowIndex < enables.GetSize()))
    {
        values[rowIndex] = val;
        return;
    }

    // If we got this far, the index is out of range.
    std::string tagString = std::string("Index ") + std::to_string(rowIndex);
    errorString           = std::string("SetRowValue: ") + tagString + ": No such index.";
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorString.c_str());
}

// Pass in a BasicVar of the type to be used for the value. Must be
// the ArrayOf type.
// This will be used to type check the SetValue function and TestTool can
// display this value in a tooltip, so the user knows the type of the output.
void SureTestFamily::SetRowValueType(const UTL::BasicVar& valType)
{
    // Error if valType is not ArrayOf
    if (valType.GetType() != SV_ARRAY_OF)
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                        "SetRowValueType: SureTest parameters can only be ArrayOf.");
        return;
    }

    if ((valType.GetArrayType() == SV_TYPE_NONE)
        || (valType.GetArrayConfig() == SV_CONFIG_NONE))
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                        "SetRowValueType: Please use an initialized type.");
        return;
    }

    rowValueVar      = valType;
    rowValueType     = valType.GetArrayType();
    rowValueConfig   = valType.GetArrayConfig();
    rowValueTypeName = std::string(svTypeNames[rowValueType])
                       + svConfigNames[rowValueConfig];
}


// Set the result for a row.
void SureTestFamily::SetRowResult(int                          rowIndex,
                                  const EnumM<UTL::TM_RESULT>& result,
                                  bool updateTestblockResult)
{
    if ((rowIndex >= 0) && (rowIndex < enables.GetSize()))
    {
        results[rowIndex] = result;

        if (updateTestblockResult && result != UTL_VOID)
        {
            // Update the TestBlock result
            auto        cumulativeResult     = GetResult();
            auto        saveCumulativeResult = cumulativeResult;
            if (cumulativeResult == UTL_VOID)
            {
                cumulativeResult = result;
            }
            else
            {
                int         nsites               = 0;
                const SITE* sites                = utl_Sites::GetActiveSites(nsites);
                for (int si = 0; si < nsites; ++si)
                {
                    if (cumulativeResult[sites[si]] == UTL::TM_NOTEST)
                        cumulativeResult[sites[si]] = result[sites[si]];
                    else if (result[sites[si]] == UTL::TM_FAIL)
                        cumulativeResult[sites[si]] = UTL::TM_FAIL;
                }
            }
            if (saveCumulativeResult != cumulativeResult)
                SetResult(cumulativeResult);
        }
        return;
    }

    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                    "SetRowResult: Index out of range.");
}

EnumM<UTL::TM_RESULT> SureTestFamily::GetRowResult(int rowIndex) const
{
    if ((rowIndex >= 0) && (rowIndex < enables.GetSize()))
    {
        return results[rowIndex];
    }

    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                    "GetRowResult: Row index out of range.");
    return UTL_VOID;
}

// This should be called before the test designated by rowTag is executed.
// This breakpoint specific to TestIP style debugging and single stepping. It
// will not show up in the Unison Breakpoint API.
void SureTestFamily::Breakpoint(int rowIndex) const
{
    if ((rowIndex < 0) || (rowIndex >= enables.GetSize()))
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Breakpoint: Row not found.");
        return;
    }

    UUT_Block::BreakIfEnabled(rowIndex);
}


// Return true if the designated rowTag has an active breakpoint or if step mode
// is active. It is not necessary to call this before calling the Breakpoint API.
// Breakpoint() will check whether the breakpoint is active.
// This API is provided in case the code needs to execute tests differently when
// breakpoints are enabled.
bool SureTestFamily::IsBreakpointActive(int rowIndex) const
{
    if ((rowIndex >= 0) && (rowIndex < enables.GetSize()))
    {
        return UUT_Block::IsBreakpointEnabled(rowIndex);
    }

    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                    "IsBreakpointActive: Row index out of range.");
    return false;
}

bool SureTestFamily::IsRowEnabled(int rowIndex) const
{
    if ((rowIndex >= 0) && (rowIndex < enables.GetSize()))
    {
        return enables[rowIndex];
    }

    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                    "IsRowEnabled: Row index out of range.");
    return false;
}

bool SureTestFamily::IsDebugTraceEnabled() const
{
    return EV_CURTP->GetDebugLogEnable();
}


// Write a message to the program trace log. This message will be
// output as part of the program trace on the DEBUG I/O stream.
void SureTestFamily::WriteDebugTrace(const std::string& message) const
{
    if (!IsDebugTraceEnabled())
        return;

    if (DebugLog::WriteDebugLog(message, DebugLog::IndentionLevel::Indent2) == false)
        UTL_ReportWarning("Failed to write to Debug IO Stream");
}

void SureTestFamily::FlushDataAnalysisTool() const
{
    EV_CURTP->Notify (EV_TP_NT_SHOW_STATE,EV_TP_BREAK,0);
}

// This API can be called from the TM_PARAMETER_CHANGE action to check the
// parameters in the base class.
UTL::BoolM SureTestFamily::CheckCommonParameters()
{
    int numRows = enables.GetSize();

    // Resize output arrays to match number of rows
    values.Resize(numRows, UTL_VOID, SV_CONTENT_KEEP);
    results.Resize(numRows, TM_NOTEST, SV_CONTENT_KEEP);
    return UTL::BoolM(true);
}

TM_RETURN SureTestFamily::DoAction(TM_ACTION action)
{
    switch (action)
    {
    case TM_EXECUTE:
    {
        int debugRow = GetDebugRow();
        if (debugRow >= 0)
        {
            if (debugMethod)
            {
                Debug(debugRow, true);
                return UTL::TM_NO_RETURN;
            }
            else
                return ExecuteRow(debugRow, GetIsShmoo());
        }
        else
            return Execute(UTL::BoolS(GetIsShmoo()));
    }
    case TM_EXECUTE_PHASE1:
    {
        return Execute(IntS(1));
    }
    case TM_EXECUTE_PHASE3:
    {
        return Execute(IntS(3));
    }
    case TM_EXECUTE_PHASE5:
    {
        return Execute(IntS(5));
    }
    case TM_EXECUTE_PHASE7:
    {
        return Execute(IntS(7));
    }
    case TM_EXECUTE_PHASE9:
    {
        return Execute(IntS(9));
    }
    case TM_EXECUTE_PHASE11:
    {
        return Execute(IntS(11));
    }
    case TM_EXECUTE_PHASE13:
    {
        return Execute(IntS(13));
    }
    case TM_EXECUTE_PHASE15:
    {
        return Execute(IntS(15));
    }
    case TM_EXECUTE_PHASE17:
    {
        return Execute(IntS(17));
    }
    case TM_EXECUTE_PHASE19:
    {
        return Execute(IntS(19));
    }
    case TM_PARAMETER_CHANGE:
    {
        CheckCommonParameters();
        SetValue(ParamCheck());
        return TM_HAS_VALUE;
    }
    case TM_INITIALIZE:
    {
        SetValue(Initialize());
        return TM_HAS_VALUE;
    }
    default:
    {
        SetValue(BoolM(false));
        return TM_HAS_VALUE;
    }
    }
}
// ******************************
// family class virtual functions
// ******************************

TM_RETURN SureTestFamily::Execute(IntS Phase)
{
    StringS error_message;

    if (Phase != 0)
    {
        error_message = "Virtual function Execute(IntS Phase) called.\n";
        error_message += "No phases defined in this method.\n";
        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Phase, NO_SITES, UTL_VOID);
    }
    return (Execute(UTL::BoolS(false)));
}

BoolS SureTestFamily::CheckReturnType(const FunctionCall& func, const VarTypeS expected_type, const VarConfigS expected_config, const StringS expected_name) const
{
    if ((expected_type != UTL_VOID) && (func.GetReturnType() != expected_type))
        return false;
    if ((expected_config != UTL_VOID) && (func.GetReturnConfig() != expected_config))
        return false;
    if (expected_name.Length() && (func.GetReturnTypeName() != expected_name))
        return false;
    return true;
}

StringS SureTestFamily::FormatBreakpointMessage(const StringS& TestName, const StringS& EventName, const StringS& MethodMessage,
                                          const StringS& ExtraMessage, const TMResultM& result_break)
{
    StringS finalMessage = "  " + TestName + " " + MethodMessage + ": After " + ExtraMessage;
    StringS eventString  = " test ";
    IntS    Zero         = 0;

    if (EventName.Find("OnFail") == Zero)
        eventString = " fail ";
    else if (EventName.Find("AfterSetup") == Zero)
        eventString = " setup ";
    else if (EventName.Find("AfterPreset") == Zero)
        eventString = " preset ";

    finalMessage = finalMessage + eventString;

    if (result_break != UTL_VOID)
    {
        //finalMessage = finalMessage+result_break;
        // SPR 132780
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            finalMessage = finalMessage + "Site" + (IntS)siteItr.GetValue() + ":" + result_break[*siteItr] + " ";
    }

    // For next line and extra information for test methods themselves.
    finalMessage = finalMessage + "\n" + "   ";

    return finalMessage;
}


void SureTestFamily::SetDebugRow(int row)
{
    debugRow = row;
}

int SureTestFamily::GetDebugRow() const
{
    return debugRow;
}

void SureTestFamily::ClearDebugRow()
{
    debugRow = -1;
}

void SureTestFamily::SetDebugMethod(bool enable)
{
    debugMethod = enable;
}

void SureTestFamily::SetIsShmoo(bool enable)
{
    isShmoo = enable;
}

bool SureTestFamily::GetIsShmoo() const
{
    return isShmoo;
}
