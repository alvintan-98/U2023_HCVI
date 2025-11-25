// Module: SureTestFamilyTest.cpp

#include <dlfcn.h>

#include <unit_test/LtxSutMacros.h>
#include <UTL_MidData.h>
#include <UTL_BaseMid.h>
#include "SureTestFamily.h"
#include "ExternalVarSupport.h"

using namespace std;
using namespace UTL;

std::map<std::string, UTL::BasicVar>& GetSureTestDebugCache()
{
    static std::map<std::string, UTL::BasicVar> SureTestDebugCache;
    return SureTestDebugCache;
}

StringS FormatBreakpointMessage(
    const StringS TestName,
    const StringS EventName,
    const StringS MethodMessage,
    const StringS ExtraMessage,
    const TMResultM result_break
) {
    StringS finalMessage = "  " + TestName + " " + MethodMessage
        + ": After " + ExtraMessage;
    StringS eventString = " test ";
    IntS Zero = 0;
  
    if (EventName.Find("OnFail") == Zero)
    {
        eventString = " fail ";
    }
    else if (EventName.Find("AfterSetup") == Zero)
    {
        eventString = " setup ";
    }
    else if (EventName.Find("AfterPreset") == Zero)
    {
        eventString = " preset ";
    }

    finalMessage = finalMessage+eventString;
  
    if (result_break != UTL_VOID)
    {
        //finalMessage = finalMessage+result_break;
        // SPR 132780
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            finalMessage = finalMessage + "Site" + (IntS)siteItr.GetValue()
                + ":" + result_break[*siteItr] + " ";
        }
    }

    // For next line and extra information for test methods themselves.
    finalMessage = finalMessage + "\n" + "   ";

    return finalMessage;
}

class MySureTestMethod : public SureTestFamily
{
public:
    MySureTestMethod(); 
    virtual ~MySureTestMethod() {}

    UTL::ArrayOfPinML pins;
    UTL::ArrayOfIntS numAverages;
    UTL::ArrayOfObjectS limitStructure;
    std::map<std::string, std::string> debugValuesMap;

    virtual BoolM     ParamCheck() override;
    virtual BoolM     Initialize() override;
    virtual TM_RETURN Execute(const BoolS& /* isShmoo */) override;
    virtual TM_RETURN ExecuteRow(const IntS& RowIndex, const BoolS& IsShmoo) override;
    virtual void      Debug(const IntS& rowIndex, const BoolS& executeRow) override;
    virtual UTL::StringS DisplayValue(const IntS& rowIndex, const StringS& parameter) const override;
};


MySureTestMethod::MySureTestMethod()
    : pins(0)
    , numAverages(0)
    , limitStructure()
{
    AddInputParameter(pins, "Pins");
    AddInputParameter(numAverages, "NumAverages");
    AddInputParameter(limitStructure, "LimitStructure");
    SetRowValueType(ArrayOfFloatM());
    
    // register breakpoints
    AddLocalBreakpoint("AfterSetup");
    AddLocalBreakpoint("AfterTest");
    AddLocalBreakpoint("OnFail");
    AddGlobalBreakpoint("A");
}

TM_RETURN MySureTestMethod::Execute(const BoolS& /* isShmoo */)
{
    StringS breakpointMessage
        = FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),
        "AfterSetup", "MySureTestMethod", "", UTL_VOID);
    RunTime.Breakpoint("AfterSetup", breakpointMessage);
    cout << "TM_EXECUTE" << endl;
    breakpointMessage
        = FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),
        "AfterTest", "MySureTestMethod", "", UTL_VOID);
    RunTime.Breakpoint("AfterTest", breakpointMessage);
    SetRowResult(0, UTL::TM_PASS);
    // different results on different sites for row 1
    EnumM<UTL::TM_RESULT> Row1Result(TM_PASS);
    Row1Result[SITE_1] = UTL::TM_FAIL;
    SetRowResult(1, Row1Result);
    SetRowValue(0, FloatM(1.0));
    SetRowValue(1, FloatM(1.5));
    breakpointMessage
        = FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),
        "OnFail", "MySureTestMethod", "", UTL_VOID);
    RunTime.Breakpoint("OnFail", breakpointMessage);
    breakpointMessage
        = FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),
        "A", "MySureTestMethod", "", UTL_VOID);
    RunTime.Breakpoint("A", breakpointMessage);
    return TM_HAS_VALUE_AND_RESULT;
}

TM_RETURN MySureTestMethod::ExecuteRow(const IntS& RowIndex, const BoolS& IsShmoo)
{
    for (int i = 0; i < GetRowCount(); ++i)
        SetRowResult(i, UTL::TM_NOTEST);

    SetRowResult(RowIndex, UTL::TM_PASS);
    GetSureTestDebugCache()["RowIndex"] = RowIndex;
    GetSureTestDebugCache()["IsShmoo"] = IsShmoo;

    return TM_HAS_RESULT;
}

BoolM MySureTestMethod::ParamCheck()
{
    cout << __PRETTY_FUNCTION__ << endl;
    return CheckCommonParameters(); 
}

BoolM MySureTestMethod::Initialize()
{
    cout << __PRETTY_FUNCTION__ << endl;
    return true;
}

void MySureTestMethod::Debug(const IntS& RowIndex, const BoolS& ExecuteRow)
{
    GetSureTestDebugCache()["RowIndex"] = RowIndex;
    GetSureTestDebugCache()["ExecuteRow"] = ExecuteRow;
}

UTL::StringS MySureTestMethod::DisplayValue(const IntS& rowIndex, const StringS& parameter) const
{
    if (parameter == "NumAverages")
    {
        cout << numAverages[rowIndex] << endl;
        return numAverages[rowIndex].GetText();
    }
    else
        return UTL::StringS();
}

template <typename T>
bool extendArray(SureTestFamily &sureTest, int paramIndex, T paramArray)
{
    int paramArraySize = paramArray.GetSize();
    paramArray.Resize(paramArraySize + 1);
    sureTest.SetParameterValue(paramIndex, paramArray);

    return true;
}

bool addParameterRowScalarS(SureTestFamily &sureTest, int paramIndex, BasicVar &parameter)
{
    bool returnValue = true;
    SV_TYPE type = parameter.GetArrayType();

    if (type == SV_PIN)
    {
        // Special case.
        ArrayOfPinML paramArray = parameter.GetArrayOfPinML();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_INT)
    {
        ArrayOfIntS paramArray = parameter.GetArrayOfIntS();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_UINT)
    {
        ArrayOfUnsignedS paramArray = parameter.GetArrayOfUnsignedS();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_FLOAT)
    {
        ArrayOfFloatS paramArray = parameter.GetArrayOfFloatS();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_BOOL)
    {
        ArrayOfBoolS paramArray = parameter.GetArrayOfBoolS();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_STRING)
    {
        ArrayOfStringS paramArray = parameter.GetArrayOfStringS();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_OBJECT)
    {
        ArrayOfObjectS paramArray = parameter.GetArrayOfObjectS();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_ENUM)
    {
        ArrayOfBasicEnumS paramArray = parameter.GetArrayOfEnumS();
        int paramArraySize = paramArray.GetSize();
        paramArray.Resize(*UTL_SV_Helpers::GetEnumType(paramArray), paramArraySize + 1);
        sureTest.SetParameterValue(paramIndex, paramArray);
    }

    return returnValue;
}

bool addParameterRowScalarM(SureTestFamily &sureTest, int paramIndex, BasicVar &parameter)
{
    bool returnValue = true;
    SV_TYPE type = parameter.GetArrayType();

    if (type == SV_PIN)
    {
        // Special case.
        ArrayOfPinML paramArray = parameter.GetArrayOfPinML();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_INT)
    {
        ArrayOfIntM paramArray = parameter.GetArrayOfIntM();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_UINT)
    {
        ArrayOfUnsignedM paramArray = parameter.GetArrayOfUnsignedM();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_FLOAT)
    {
        ArrayOfFloatM paramArray = parameter.GetArrayOfFloatM();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_BOOL)
    {
        ArrayOfBoolM paramArray = parameter.GetArrayOfBoolM();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_STRING)
    {
        ArrayOfStringM paramArray = parameter.GetArrayOfStringM();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_OBJECT)
    {
        ArrayOfObjectM paramArray = parameter.GetArrayOfObjectM();
        returnValue = extendArray(sureTest, paramIndex, paramArray);
    }
    else if (type == SV_ENUM)
    {
        ArrayOfBasicEnumM paramArray = parameter.GetArrayOfEnumM();
        int paramArraySize = paramArray.GetSize();
        paramArray.Resize(*UTL_SV_Helpers::GetEnumType(paramArray), paramArraySize + 1);
        sureTest.SetParameterValue(paramIndex, paramArray);
    }

    return returnValue;
}

bool addRow(SureTestFamily &sureTest, const char *tag, bool enable,
   std::string comment
) {
    //// FIXME:  Come back to the tag parameter once we figure out how to
    //// manage them properly.
    (void) tag;

    bool returnValue = true;
    int numParameters = sureTest.GetNumParameters();

    for (int paramIndex = 0; paramIndex < numParameters; ++paramIndex)
    {
        BasicVar parameter = sureTest.GetParameterValue(paramIndex);
        SV_CONFIG config = parameter.GetArrayConfig();

        ArrayOfBasicVar paramArray = parameter.GetArrayOfBasicVar();
        int paramArraySize = paramArray.GetSize();

        if (config == SV_CONFIG_NONE)
        {
            // Special case:  ArrayOfBasicVar.
            returnValue &= extendArray(sureTest, paramIndex, paramArray);
        }
        else if (config == SV_SCALAR_S)
        {
            returnValue &= addParameterRowScalarS(sureTest, paramIndex, parameter);
        }
        else if (config == SV_SCALAR_M)
        {
            returnValue &= addParameterRowScalarM(sureTest, paramIndex, parameter);
        }
        else if (config == SV_LIST_M)
        {
            // Special case:  ArrayOfPinML.
            // This really isn't right.  A list can really be a list of anything.
            // I'm cheating for now since we don't need to handle all the cases
            // here in the unit test.
            ArrayOfPinML paramArray = parameter.GetArrayOfPinML();
            returnValue &= extendArray(sureTest, paramIndex, paramArray);
        }
        else
        {
            std::cerr << "Found unhandled config " << config
                << " for parameter " << sureTest.GetParameterName(paramIndex)
                << std::endl;
            returnValue = false;
        }
        paramArray = parameter.GetArrayOfBasicVar();

        if (sureTest.GetParameterName(paramIndex) == "Enable")
        {
            ArrayOfBoolS enablesArray
                = sureTest.GetParameterValue(paramIndex).GetArrayOfBoolS();
            if (enablesArray.GetSize() != (paramArraySize + 1))
            {
                std::cerr << "ERROR: Attempted to set size of enablesArray to "
                    << (paramArraySize + 1) << ", but it reports "
                    << enablesArray.GetSize() << std::endl;
                returnValue = false;
            }
            enablesArray[paramArraySize] = enable;
            sureTest.SetParameterValue(paramIndex, enablesArray);
        }
        else if (sureTest.GetParameterName(paramIndex) == "Comments")
        {
            ArrayOfStringS commentsArray
                = sureTest.GetParameterValue(paramIndex).GetArrayOfStringS();
            if (commentsArray.GetSize() != (paramArraySize + 1))
            {
                std::cerr << "ERROR: Attempted to set size of commentsArray to "
                    << (paramArraySize + 1) << ", but it reports "
                    << commentsArray.GetSize() << std::endl;
                returnValue = false;
            }
            commentsArray[paramArraySize] = comment.c_str();
            sureTest.SetParameterValue(paramIndex, commentsArray);
        }
    }

    return returnValue;
}

TEST(BasicSureTestFamilyTest)
{
    MySureTestMethod myTestMethod;

    // Initially, there are no rows.  Everything should validate.
    std::cout << "===== Expecting 0 error(s) =====" << std::endl;
    UTL::TM_RETURN tmReturn = myTestMethod.DoAction(TM_INITIALIZE);
    CHECK(tmReturn == TM_HAS_VALUE);
    CHECK(myTestMethod.GetValue() == BoolM(true));
    tmReturn = myTestMethod.DoAction(TM_PARAMETER_CHANGE);
    CHECK(tmReturn == TM_HAS_VALUE);
    CHECK(myTestMethod.GetValue() == BoolM(true));

    // Try to execute.  This should fail miserably since our rows aren't setup
    // yet.
    std::cout << "===== Expecting 6 error(s) =====" << std::endl;
    tmReturn = myTestMethod.DoAction(TM_EXECUTE);
    CHECK(tmReturn == TM_HAS_VALUE_AND_RESULT);
    CHECK(myTestMethod.GetValue() == BoolM(true));

    // Test method's initial parameters (empty) are valid.  Add rows and
    // continue to verify.
    std::cout << "===== Expecting 0 error(s) =====" << std::endl;
    CHECK(addRow(myTestMethod, /*tag=*/ "", /*enable=*/ false, /*comment=*/ ""));
    tmReturn = myTestMethod.DoAction(TM_PARAMETER_CHANGE);
    CHECK(tmReturn == TM_HAS_VALUE);
    CHECK(myTestMethod.GetValue() == BoolM(true));

    //// FIXME:  Come back to this when we figure out how to manage tags properly.
    //// We don't allow duplicate row tags.  Add a second row with the same tag
    //// (empty) and verify that parameter validation fails.
    //// std::cout << "===== Expecting 1 error(s) =====" << std::endl;
    //// CHECK(addRow(myTestMethod, /*tag=*/ "", /*enable=*/ false, /*comment=*/ ""));
    //// tmReturn = myTestMethod.DoAction(TM_PARAMETER_CHANGE);
    //// CHECK(tmReturn == TM_HAS_VALUE);
    //// CHECK(myTestMethod.GetValue() == BoolM(true));

    // Try to execute again now that 2 rows are added.
    std::cout << "===== Expecting 0 error(s) =====" << std::endl;
    CHECK(addRow(myTestMethod, /*tag=*/ "ER1", /*enable=*/ false, /*comment=*/ ""));
    CHECK(addRow(myTestMethod, /*tag=*/ "ER2", /*enable=*/ false, /*comment=*/ ""));
    // testgroup result is initialized to NOTEST
    CHECK_EQUAL(UTL::TM_NOTEST, myTestMethod.GetResult());
    tmReturn = myTestMethod.DoAction(TM_EXECUTE);
    CHECK(tmReturn == TM_HAS_VALUE_AND_RESULT);
    CHECK(myTestMethod.GetValue() == BoolM(true));
    CHECK_EQUAL(UTL::TM_PASS, myTestMethod.GetRowResult(0));
    EnumM<UTL::TM_RESULT> expectedRow1Result(TM_PASS);
    expectedRow1Result[SITE_1] = UTL::TM_FAIL;
    CHECK_EQUAL(expectedRow1Result, myTestMethod.GetRowResult(1));
    // check the overall result which is the accumulation of row 0 and 1
    // in this case it happens to be the same as row 1
    CHECK_EQUAL(expectedRow1Result, myTestMethod.GetResult());
    CHECK_EQUAL(FloatM(1.0), myTestMethod.GetRowValue(0));
    CHECK_EQUAL(FloatM(1.5), myTestMethod.GetRowValue(1));
}

TEST(ExecuteRowTest)
{
    MySureTestMethod myTestMethod;
    addRow(myTestMethod, "ER1", true, "Row1");
    addRow(myTestMethod, "ER2", true, "Row2");
    addRow(myTestMethod, "ER3", true, "Row3");

    myTestMethod.SetDebugRow(1);
    myTestMethod.SetIsShmoo(true);
    GetSureTestDebugCache().clear();
    myTestMethod.DoAction(TM_EXECUTE);
    CHECK_EQUAL(UTL::TM_NOTEST, myTestMethod.GetRowResult(0));
    CHECK_EQUAL(UTL::TM_PASS, myTestMethod.GetRowResult(1));
    CHECK_EQUAL(1, GetSureTestDebugCache()["RowIndex"].GetIntS());
    CHECK_EQUAL(true, GetSureTestDebugCache()["IsShmoo"].GetBoolS());

    myTestMethod.ClearDebugRow();
}

TEST(NegativeSureTestFamilyTest)
{
    MySureTestMethod myTestMethod;

    ArrayOfFloatM myGoodValue = ArrayOfFloatM();
    FloatM myBadValue = FloatM();
    UTL::Object myBadObject = UTL::Object();

    // We should only be allowed to set ArrayOf* types for the value type.
    std::cout << "===== Expecting 1 error(s) =====" << std::endl;
    myTestMethod.SetRowValueType(myBadValue);

    // We should only be allowed to set ArrayOf* types for parameters.
    std::cout << "===== Expecting 4 error(s) =====" << std::endl;
    myTestMethod.AddInputParameter(myBadValue, "MyBadValue");
    myTestMethod.AddInputParameter(myBadObject, "MyBadObject");
    myTestMethod.AddOutputParameter(myBadValue, "MyBadValue");
    myTestMethod.AddOutputParameter(myBadObject, "MyBadObject");

    // We should not be allowed to set a parameter group other than "Execute".
    std::cout << "===== Expecting 1 error(s) =====" << std::endl;
    myTestMethod.AddInputParameter(myGoodValue, "MyGoodValue");
    myTestMethod.SetParameterAttribute("MyGoodValue", "parameter-group", "BadGroup");

    // There are no rows, so all Set/Get functions should fail.
    std::cout << "===== Expecting 4 error(s) =====" << std::endl;
    const BasicVar value = myTestMethod.GetRowValue(0);
    const EnumM<UTL::TM_RESULT> result = myTestMethod.GetRowResult(0);
    myTestMethod.SetRowValue(0, value);
    myTestMethod.SetRowResult(0, result);

    // Add a row and try to set our values again.  This should still fail due
    // to incorrect config and type.
    std::cout << "===== Expecting 2 error(s) =====" << std::endl;
    CHECK(addRow(myTestMethod, /*tag=*/ "tag", /*enable=*/ false, /*comment=*/ ""));
    myTestMethod.SetRowValue(0, value);
    myTestMethod.SetRowResult(0, result);
}

TEST(InstallTable)
{
    CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}

TEST(TMExecutiveBaseMid)
{
    UTL_TMFamily *myMethod
        = (UTL_TMFamily*) TR_FindSymbol("InstalledSureTestMid", EV_MID_TM_FAMILY);
    CHECK(myMethod != NULL);

    int numParameters = myMethod->GetNumParameters();
    CHECK_EQUAL(7, numParameters);
  
    CHECK_EQUAL("Enable", myMethod->GetParamName(0));
    CHECK_EQUAL(SV_ARRAY_OF, myMethod->GetParamSVType(0));
    CHECK_EQUAL(SV_CONFIG_NONE, myMethod->GetParamSVConfig(0));
    CHECK_EQUAL(SV_BOOL, myMethod->GetParamSVArrOfType(0));
    CHECK_EQUAL(SV_SCALAR_S, myMethod->GetParamSVArrOfConfig(0));
    CHECK_EQUAL(UTL_MidData::INPUT, myMethod->GetParamDirection(0));

    CHECK_EQUAL("Pins", myMethod->GetParamName(1));
    CHECK_EQUAL(SV_ARRAY_OF, myMethod->GetParamSVType(1));
    CHECK_EQUAL(SV_CONFIG_NONE, myMethod->GetParamSVConfig(1));
    CHECK_EQUAL(SV_PIN, myMethod->GetParamSVArrOfType(1));
    CHECK_EQUAL(SV_LIST_M, myMethod->GetParamSVArrOfConfig(1));
    CHECK_EQUAL(UTL_MidData::INPUT, myMethod->GetParamDirection(1));

    CHECK_EQUAL("NumAverages", myMethod->GetParamName(2));
    CHECK_EQUAL(SV_ARRAY_OF, myMethod->GetParamSVType(2));
    CHECK_EQUAL(SV_CONFIG_NONE, myMethod->GetParamSVConfig(2));
    CHECK_EQUAL(SV_INT, myMethod->GetParamSVArrOfType(2));
    CHECK_EQUAL(SV_SCALAR_S, myMethod->GetParamSVArrOfConfig(2));
    CHECK_EQUAL(UTL_MidData::INPUT, myMethod->GetParamDirection(2));

    CHECK_EQUAL("Value", myMethod->GetParamName(3));
    CHECK_EQUAL(SV_ARRAY_OF, myMethod->GetParamSVType(3));
    CHECK_EQUAL(SV_CONFIG_NONE, myMethod->GetParamSVConfig(3));
    CHECK_EQUAL(SV_TYPE_NONE, myMethod->GetParamSVArrOfType(3));
    CHECK_EQUAL(SV_CONFIG_NONE, myMethod->GetParamSVArrOfConfig(3));
    CHECK_EQUAL(UTL_MidData::OUTPUT, myMethod->GetParamDirection(3));

    CHECK_EQUAL("LimitStructure", myMethod->GetParamName(4));
    CHECK_EQUAL(SV_ARRAY_OF, myMethod->GetParamSVType(4));
    CHECK_EQUAL(SV_CONFIG_NONE, myMethod->GetParamSVConfig(4));
    CHECK_EQUAL(SV_OBJECT, myMethod->GetParamSVArrOfType(4));
    CHECK_EQUAL(SV_SCALAR_S, myMethod->GetParamSVArrOfConfig(4));
    CHECK_EQUAL(UTL_MidData::INPUT, myMethod->GetParamDirection(4));

    CHECK_EQUAL("Result", myMethod->GetParamName(5));
    CHECK_EQUAL(SV_ARRAY_OF, myMethod->GetParamSVType(5));
    CHECK_EQUAL(SV_CONFIG_NONE, myMethod->GetParamSVConfig(5));
    CHECK_EQUAL(SV_ENUM, myMethod->GetParamSVArrOfType(5));
    CHECK_EQUAL(SV_SCALAR_M, myMethod->GetParamSVArrOfConfig(5));
    CHECK_EQUAL(UTL_MidData::OUTPUT, myMethod->GetParamDirection(5));

    CHECK_EQUAL("Comments", myMethod->GetParamName(6));
    CHECK_EQUAL(SV_ARRAY_OF, myMethod->GetParamSVType(6));
    CHECK_EQUAL(SV_CONFIG_NONE, myMethod->GetParamSVConfig(6));
    CHECK_EQUAL(SV_STRING, myMethod->GetParamSVArrOfType(6));
    CHECK_EQUAL(SV_SCALAR_S, myMethod->GetParamSVArrOfConfig(6));
    CHECK_EQUAL(UTL_MidData::INPUT, myMethod->GetParamDirection(6));

    CHECK_EQUAL(2, myMethod->GetNumParamGroups());

    CHECK_EQUAL("Parameters", myMethod->GetParamGroupName(0));
    CHECK_EQUAL(0, myMethod->GetNumParamsInGroup(0));

    CHECK_EQUAL("Execute", myMethod->GetParamGroupName(1));
    CHECK_EQUAL(7, myMethod->GetNumParamsInGroup(1));
}

bool LoadMyUnso()
{
    const char *sourceFile = "./libMidTestSource.un.so";

    bool dlstat = true;

    if (access(sourceFile, F_OK) == 0) {
        void *dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
        if (dlOpenPtr1 == NULL) {
            std::cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
                << dlerror() << std::endl;
            dlstat = false;
        }
    }
    else {
        std::cout << "FAILED: access(sourceFile, F_OK)" << std::endl;
        dlstat = false;
    }

    return dlstat;
}

SIMPLE_RUN_ALL_WITH_SETUP(LoadMyUnso)

