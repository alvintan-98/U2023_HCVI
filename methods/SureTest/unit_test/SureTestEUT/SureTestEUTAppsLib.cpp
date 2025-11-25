#include <Unison.h>
#include <sstream>

// ---------------------------------------------------------------------------

TMResultM DisplayActiveSites()
{
    TMResultM local_result = TM_PASS;
    StringS myTestName = RunTime.GetActiveTest().GetName();
    StringS myTestBlockName = RunTime.GetActiveTestBlockName();
    std::stringstream debugInfo;
    debugInfo << "Test context: " << myTestName << "." << myTestBlockName << ", ActiveSites: " << ActiveSites << std::endl;

    int count = 0;
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter, ++count) {
        debugInfo << "    [" << count << "] = " << *siteIter << std::endl;
    }
    DLOG.DebugText(debugInfo.str().c_str());
    return(local_result);
}

// ---------------------------------------------------------------------------

TMResultM SetVIMeasureIRange(const PinML& Pins, const FloatS& IRange)
{
    StringS myTestName = RunTime.GetActiveTest().GetName();
    StringS myTestBlockName = RunTime.GetActiveTestBlockName();
    std::stringstream debugInfo;
    debugInfo << "Test context: " << myTestName << "." << myTestBlockName << ", SetVIMeasureIRange(Pins: " << Pins << ", IRange: " << IRange << ")" << std::endl;
    DLOG.DebugText(debugInfo.str().c_str());
    VI.SetMeasureIRange(Pins, IRange);
    return(TM_PASS);
}

// ---------------------------------------------------------------------------

TMResultM CheckVIMeasureIRange(const PinML& Pins, const FloatS& ExpectedIRange)
{
    StringS myTestName = RunTime.GetActiveTest().GetName();
    StringS myTestBlockName = RunTime.GetActiveTestBlockName();
    FloatM1D MIRange = VI.GetMeasureIRange(Pins);
    FloatM1D ExpMILoLimit(Pins.GetNumPins(), (double)ExpectedIRange * 0.95);
    FloatM1D ExpMIHiLimit(Pins.GetNumPins(), (double)ExpectedIRange * 1.05);
    std::stringstream debugInfo;
    debugInfo << "Test context: " << myTestName << "." << myTestBlockName << ", CheckVIMeasureIRange(Pins: " << Pins << ", ExpectedIRange: " << ExpectedIRange << ")" << std::endl;
    debugInfo << "    VI.GetMeasureIRange(): " << MIRange << std::endl;
    DLOG.DebugText(debugInfo.str().c_str());
    TMResultM result = DLOG.Value(Pins, MIRange, ExpMILoLimit, ExpMIHiLimit);

    return(result);
}

// ---------------------------------------------------------------------------

TMResultM CheckVIMeasureVRange(const PinML& Pins, const FloatS& ExpectedVRange)
{
    StringS myTestName = RunTime.GetActiveTest().GetName();
    StringS myTestBlockName = RunTime.GetActiveTestBlockName();
    FloatM1D MVRange = VI.GetMeasureVRange(Pins);
    FloatM1D ExpMVLoLimit(Pins.GetNumPins(), (double)ExpectedVRange * 0.95);
    FloatM1D ExpMVHiLimit(Pins.GetNumPins(), (double)ExpectedVRange * 1.05);

    std::stringstream debugInfo;
    debugInfo << "Test context: " << myTestName << "." << myTestBlockName << ", CheckVIMeasureIRange(Pins: " << Pins << ", ExpectedIRange: " << ExpectedVRange << ")" << std::endl;
    debugInfo << "    VI.GetMeasureVRange(): " << MVRange << std::endl;
    DLOG.DebugText(debugInfo.str().c_str());
    TMResultM result = DLOG.Value(Pins, MVRange, ExpMVLoLimit, ExpMVHiLimit);

    return(result);
}// ---------------------------------------------------------------------------

TMResultM VIGetTimeout()
{
    TMResultM local_result = TM_PASS;
    StringS myTestName = RunTime.GetActiveTest().GetName();
    StringS myTestBlockName = RunTime.GetActiveTestBlockName();
    FloatS timeout = VI.GetTimeout();
    std::stringstream debugInfo;
    debugInfo << "Test context: " << myTestName << "." << myTestBlockName << ", VI.GetTimeout(): " << timeout << std::endl;
    DLOG.DebugText(debugInfo.str().c_str());
    return(local_result);
}

// ---------------------------------------------------------------------------

void TMUConnect(const PinML& Pins)
{
    TMU.Connect(Pins, TMU_DIGITAL_TO_DUT);
}

// ---------------------------------------------------------------------------

void TMUDisconnect(const PinML& Pins)
{
    TMU.Disconnect(Pins);
}

// ---------------------------------------------------------------------------

void VIConnect(const PinML& Pins, VIConnectModeS mode)
{
    VI.Connect(Pins, VI_TO_DUT, mode);
}

// ---------------------------------------------------------------------------
void VIDisconnect(const PinML& Pins)
{
    VI.Disconnect(Pins);
}

// ---------------------------------------------------------------------------

TMResultM CheckResultProcessing(const PinML &Pins1, const FloatM1D &Value1, LimitStruct Limit1,
                                const PinML &Pins2, const FloatM1D &Value2, LimitStruct Limit2,
                                const PinML &Pins3, const FloatM1D &Value3, LimitStruct Limit3)
{
    TMResultM test_result = TM_PASS;
    StringS myTestName = RunTime.GetActiveTest().GetName();
    StringS myTestBlockName = RunTime.GetActiveTestBlockName();

    TMResultM result1 = Pins1.Valid() ? DLOG.ValueLS(Pins1, Value1, Limit1) : DLOG.ValueLS(Value1, Limit1);
    test_result = DLOG.AccumulateResults(test_result, result1);

    TMResultM result2 = Pins2.Valid() ? DLOG.ValueLS(Pins2, Value2, Limit2) : DLOG.ValueLS(Value2, Limit2);
    test_result = DLOG.AccumulateResults(test_result, result2);

    TMResultM result3 = Pins3.Valid() ? DLOG.ValueLS(Pins3, Value3, Limit3) : DLOG.ValueLS(Value3, Limit3);
    test_result = DLOG.AccumulateResults(test_result, result3);

    std::stringstream debugInfo;
    debugInfo << "Test context: " << myTestName << "." << myTestBlockName << std::endl
              << "    result1: " << result1 << std::endl
              << "    result2: " << result2 << std::endl
              << "    result3: " << result3 << std::endl
              << "    test_result (1+2+3): " << test_result << std::endl;
    DLOG.DebugText(debugInfo.str().c_str());

    return (test_result);
}

// ---------------------------------------------------------------------------
