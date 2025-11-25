#include "SureTestFamily.h"
#include "UnisonInclude.h"
#include "UTLErrorHandler.hxx"

using namespace std;

static double _lastFunctionCallReturnValue = 0.0;

double getLastFunctionCallReturnValue(void) {
    return _lastFunctionCallReturnValue;
}

FloatS functionCall(FloatS myFloat, IntS myInt)
{
    FloatS returnValue = myFloat * myInt;

    _lastFunctionCallReturnValue = static_cast<double>(returnValue);

    return returnValue;
}


// This is identical to the SureTest method defined in TMExecutiveBaseTest.cpp.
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
    virtual UTL::TM_RETURN Execute(const BoolS& /* isShmoo */) override;

};

SURETEST_CLASS(MySureTestMethod);

MySureTestMethod::MySureTestMethod()
    : pins(0)
    , numAverages(0)
{
    AddInputParameter(pins, "Pins");
    AddInputParameter(numAverages, "NumAverages");
    SetRowValueType(ArrayOfFloatM());
    
    // register breakpoints
    AddLocalBreakpoint("AfterSetup");
    AddLocalBreakpoint("AfterTest");
    AddLocalBreakpoint("OnFail");
    AddGlobalBreakpoint("A");
}

UTL::TM_RETURN MySureTestMethod::Execute(const BoolS& /* isShmoo */)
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
    SetRowResult(1, UTL::TM_FAIL);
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

    return TM_NO_RETURN;
}



