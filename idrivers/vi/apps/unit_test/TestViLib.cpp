//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestViLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// This is a copy of TestOviPerformance, just a place holder.
// Should probably put stuff like VI driver interoperabilty tests here.
// 
// 2008-06-06 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "unit_test/LtxUtso.h"
#include "unit_test/UnitTestDebug.h"
#include "UnisonDriver.h"

#undef PrintTestName // use local newer one taking in bool
#define PrintTestName(doNotSkipFlag) \
    LTXC::UT_DEBUG::PrologueEpilogue prologueEpilogue(__FILE__, __LINE__, __CLASS_NAME__, doNotSkipFlag); \
    if (!prologueEpilogue.mEnabled) return;

using namespace LTXC::UT_DEBUG;

//#define DEBUG_FOCUSCALIBRATION

namespace {
    /* verbose levels:
       0 - test names
       1 - fail + all of above
       2 - subtest names + all of above
       3 - subtest3 names + cout objects + all of above
       4 - all calls + P/F + all of above
       5 - expected vs actual + all of above
    */

    // false = skip test      true = run test
    bool DEF_TEST_OPTION(true);
    bool IsTestDefaultPostLoad(DEF_TEST_OPTION);
    bool IsTestNegative(DEF_TEST_OPTION);
    bool IsTestSetMeasureIRangeInFIMode(DEF_TEST_OPTION);
    bool IsTestReadMeasureGangedMixedMeasureTypes(DEF_TEST_OPTION);
    bool IsTestFocusCalibration(DEF_TEST_OPTION);

    PinM const dmmPin("dmmPin1");
    StringS const StandardCal("StandardCal");
#ifdef DEBUG_FOCUSCALIBRATION
    UTL_CALIBRATION_MANAGER const &calMgr(*UTL_CALIBRATION_MANAGER::GetVIInstance());
#endif
} // namespace

//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------

TEST(DefaultPostLoad)
{
    PrintTestName(IsTestDefaultPostLoad);

    subTestHeader("Focus Calibration");

    VERBOSE_CHECK(checkEqual(StandardCal, VI.GetActiveCalibration()));
    VERBOSE_CHECK(checkEqual(StringS1D(), VI.GetCalibrationNames()));
}

TEST(Negative)
{
    PrintTestName(IsTestNegative);
    StringS const stringSvoid(UTL_VOID);
    StringS const stringSempty;
    PinM const pinMvoid(UTL_VOID);
    PinM const pinMempty;

    subTestHeader("Focus Calibration");
    StringS const calCxt("CalContextValid");
    NEGATIVE(VI.DefineCalibration(stringSvoid, pinMvoid)); // invalid CalibrationContext void
    NEGATIVE(VI.DefineCalibration(stringSempty, pinMvoid)); // invalid CalibrationContext empty
    NEGATIVE(VI.DefineCalibration(StandardCal, dmmPin)); // invalid CalibrationContext reserved StandardCal
    NEGATIVE(VI.DefineCalibration(calCxt, pinMvoid)); // invalid DMMPin void
    NEGATIVE(VI.DefineCalibration(calCxt, pinMempty)); // invalid DMMPin empty
    //NEGATIVE(VI.DefineCalibration(calCxt, nonDmmPin)); // invalid DMMPin empty
    {
        StringS const calCxt("CalContextRedefined");
        VERBOSE(VI.DefineCalibration(calCxt, dmmPin));
        NEGATIVE(VI.DefineCalibration(calCxt, dmmPin)); // invalid CalibrationContext already defined
        VERBOSE(VI.DeleteCalibration(calCxt)); // silent?
    }

    NEGATIVE(VI.SetActiveCalibration(stringSvoid)); // CalibrationContext not found
    NEGATIVE(VI.SetActiveCalibration(stringSempty)); // CalibrationContext not found

    NEGATIVE(VI.EndCalibration(StandardCal)); // StandardCal is reserved
    NEGATIVE(VI.SetActiveCalibration(StandardCal)); // call SetStandardCalibration instead
    NEGATIVE(VI.DeleteCalibration(StandardCal)); // StandardCal cannot be deleted
    NEGATIVE(VI.GetCalibrationDMMPin(StandardCal)); // CalibrationContext not found
    NEGATIVE(VI.GetCalibrationRowCount(StandardCal)); // CalibrationContext not found
    VICalibrationRow calRow;
    NEGATIVE(VI.GetCalibrationRow(StandardCal, 0, calRow)); // CalibrationContext not found

    StringS const undefinedCalCxt("UndefinedCalCxt");
    NEGATIVE(VI.SetActiveCalibration(undefinedCalCxt)); // CalibrationContext not found
    NEGATIVE(VI.GetCalibrationDMMPin(undefinedCalCxt)); // CalibrationContext not found
    NEGATIVE(VI.GetCalibrationRowCount(undefinedCalCxt)); // CalibrationContext not found
    NEGATIVE(VI.GetCalibrationRow(undefinedCalCxt, 0, calRow)); // CalibrationContext not found

    VERBOSE(VI.DefineCalibration(calCxt, dmmPin));
    PinML pin1("pinb1c12");
    VERBOSE(VI.AddCalibrationRow(calCxt, pin1, VI_CALIBRATION_MODE_MV, 0.99, 1.01));
    NEGATIVE(VI.GetCalibrationRow(calCxt, 1, calRow)); // invalid row index
#ifdef DEBUG_FOCUSCALIBRATION
    std::cout<<"AddCalibrationRow "<<calMgr<<std::endl;
#endif
    NEGATIVE(VI.EndCalibration(calCxt)); // Property not found for ovi
    NEGATIVE(VI.SetActiveCalibration(calCxt)); // CalibrationContext not been fully defined
    NEGATIVE(VI.DeleteCalibration(calCxt)); // Property not found for ovi
}

TEST(Noop)
{
    PrintTestName(IsTestNegative);

    StringS const undefinedCalCxt("UndefinedCalCxt");
    VERBOSE(VI.EndCalibration(undefinedCalCxt)); // silently return

    StringS const calCxt("CalContextValid");
    VERBOSE(VI.DefineCalibration(calCxt, dmmPin));
    VERBOSE(VI.EndCalibration(calCxt)); // silently return
    VERBOSE(VI.DeleteCalibration(calCxt));

    VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(StandardCal))); // silently return
    VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(undefinedCalCxt))); // silently return

    VERBOSE(VI.SetStandardCalibration()); // silently return, already in StandarddCal
    VERBOSE_CHECK(checkEqual(StandardCal, VI.GetActiveCalibration()));
}

TEST(SetMeasureIRangeInFIMode)
{
    PrintTestName(IsTestSetMeasureIRangeInFIMode);
    UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
    bool extendedValidationMode = UTLDriverManager->IsExtendedValidation();

    PinML pins("pinsb12c12");
    PinML pinb1c12("pinb1c12");
    FloatM IForce(0.010);
    double IRange(0.1);

    UTLDriverManager->SetExtendedValidation(true);

    // One pin is in ForceI mode, Report error
    VI.ForceI(pinb1c12, IForce);
    VI.SetMeasureIRange(pinb1c12, IRange);

    // All pins are in ForceI mode, Report error
    VI.ForceI(pins, IForce);
    VI.SetMeasureIRange(pins, IRange);

    // No pins in ForceI mode, no error
    VI.ForceV(pins, 1.0);
    VI.SetMeasureIRange(pins, IRange);

    // All pins are in ForceI mode, Extended Validation is disabled, no error.
    UTLDriverManager->SetExtendedValidation(false);
    VI.ForceI(pins, IForce);
    VI.SetMeasureIRange(pins, IRange);

    UTLDriverManager->SetExtendedValidation(extendedValidationMode);
}

TEST(ReadMeasureGangedMixedMeasureTypes)
{
    PrintTestName(IsTestReadMeasureGangedMixedMeasureTypes);

    PinML fx1Pins   ("fx1pin0 + fx1pin1 + fx1pin2");
    PinML fx2Pins ("fx2pin0 + fx2pin1 + fx2pin2");

    FloatM measG;
    FloatM1D Result;
    
    // mixed measure types 
    VI.Initialize( fx1Pins );
    VI.Connect(fx1Pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.StartMeasure (fx1Pins , VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(fx1Pins, Result, (FloatM1D) UTL_VOID);
    VI.Disconnect(fx1Pins);
    
    VI.Initialize( fx2Pins );
    VI.Connect(fx2Pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.StartMeasure (fx2Pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(fx2Pins, Result, (FloatM1D) UTL_VOID);
    VI.Disconnect(fx2Pins);
    
    VI.ReadMeasureGanged(fx1Pins + fx2Pins, measG, UTL_VOID);

    // mixed measure types
    VI.Initialize( fx1Pins );
    VI.Connect(fx1Pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.StartMeasure ("fx1pin0 + fx1pin1" , VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.StartMeasure ("fx1pin2" , VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(fx1Pins, Result, (FloatM1D) UTL_VOID);
    VI.Disconnect(fx1Pins);

    VI.ReadMeasureGanged(fx1Pins, measG, UTL_VOID);

    // mixed measure types
    VI.Initialize( fx1Pins );
    VI.Connect(fx1Pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.StartMeasure ("fx1pin0 + fx1pin1" , VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.StartMeasure ("fx1pin2" , VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(fx1Pins, Result, (FloatM1D) UTL_VOID);
    VI.Disconnect(fx1Pins);

    VI.Initialize( fx2Pins );
    VI.Connect(fx2Pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.StartMeasure (fx2Pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(fx2Pins, Result, (FloatM1D) UTL_VOID);
    VI.Disconnect(fx2Pins);
    
    VI.ReadMeasureGanged(fx1Pins + fx2Pins, measG, UTL_VOID);

    // no error
    VI.Initialize( fx1Pins );
    VI.Connect(fx1Pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.StartMeasure (fx1Pins , VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(fx1Pins, Result, (FloatM1D) UTL_VOID);
    VI.Disconnect(fx1Pins);
    
    VI.Initialize( fx2Pins );
    VI.Connect(fx2Pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.StartMeasure (fx2Pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(fx2Pins, Result, (FloatM1D) UTL_VOID);
    VI.Disconnect(fx2Pins);

    VI.ReadMeasureGanged(fx1Pins + fx2Pins, measG, UTL_VOID);
}

TEST(FocusCalibration)
{
    PrintTestName(IsTestFocusCalibration);

    PinML pins("pinsb12c12");
    PinML pin1("pinb1c12");
    PinML pin2("pinb2c12");
    PinML pin3("pinb1c34");
    PinML pin4("pinb12c1");
    PinML pin5("pinb12c2");
    const PinM dmmPin("dmmPin1");

    PinML const &testPin(pin1);
    PinML const &refPin(pin2);
    StringS const MVD_1V("MVD_1V");
    StringS const FVMV_1V("FVMV_1V");
    StringS1D contextNames(2);

    subTestHeader("DefineCalibration");
    VERBOSE(VI.DefineCalibration(MVD_1V, dmmPin));
    VERBOSE(VI.DefineCalibration(FVMV_1V, dmmPin));
    VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(MVD_1V))); // VI.IsCalibrationValid can return true only after a physical driver is involved to verify the calibration context definition
    VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(FVMV_1V))); // VI.IsCalibrationValid can return true only after a physical driver is involved to verify the calibration context definition
#ifdef DEBUG_FOCUSCALIBRATION
    std::cout<<"DefineCalibration "<<calMgr<<std::endl;
#endif

    subTestHeader("AddCalibrationRow");
    VERBOSE(VI.AddCalibrationRow(MVD_1V, pin1, pin2, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
#ifdef DEBUG_FOCUSCALIBRATION
    std::cout<<"AddCalibrationRow "<<calMgr<<std::endl;
#endif
    VICalibrationRow calRowExp;
    calRowExp.Pins     = pin2;
    calRowExp.RefPins  = pin1;
    calRowExp.Mode     = VI_CALIBRATION_MODE_MVD;
    calRowExp.ValueMin = 0.99;
    calRowExp.ValueMax = 1.01;
    //calRowExp.TriggerOnLotChange          = True;
    //calRowExp.TriggerOnThermalDrift       = 5.0;
    //calRowExp.TriggerOnExpirationDuration = 3600; // in seconds
    //calRowExp.TriggerOnDeviation          = 0.5;
    //calRowExp.TriggerOnCallCount          = 10;
    VERBOSE(VI.AddCalibrationRow(MVD_1V, calRowExp.Pins, calRowExp.RefPins, calRowExp.Mode, calRowExp.ValueMin, calRowExp.ValueMax));
    VERBOSE(VI.AddCalibrationRow(MVD_1V, pin1, VI_CALIBRATION_MODE_FV, 0.99, 1.01));

    VERBOSE(VI.AddCalibrationRow(FVMV_1V, pin3, VI_CALIBRATION_MODE_FV, 0.98, 1.02));
    VERBOSE(VI.AddCalibrationRow(FVMV_1V, pin3, VI_CALIBRATION_MODE_MV, 0.98, 1.02));
#ifdef DEBUG_FOCUSCALIBRATION
    std::cout<<"AddCalibrationRow "<<calMgr<<std::endl;
#endif

    // EndCalibration and SetActiveCalibration cannot be tested here because they require a vi instrument supporting focus calibration
    // Thus it's tested in viVi100DmmEUT

    VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(MVD_1V))); // VI.IsCalibrationValid can return true only after a physical driver is involved to verify the calibration context definition
    VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(FVMV_1V))); // VI.IsCalibrationValid can return true only after a physical driver is involved to verify the calibration context definition
    VERBOSE_CHECK(checkEqual(StandardCal, VI.GetActiveCalibration()));
    VERBOSE(contextNames[1] = MVD_1V);
    VERBOSE(contextNames[0] = FVMV_1V);
    VERBOSE_CHECK(checkEqual(contextNames, VI.GetCalibrationNames()));

    VERBOSE_CHECK(checkEqual(dmmPin, VI.GetCalibrationDMMPin(MVD_1V)));
    VERBOSE_CHECK(checkEqual(3, VI.GetCalibrationRowCount(MVD_1V)));

    VERBOSE_CHECK(checkEqual(dmmPin, VI.GetCalibrationDMMPin(FVMV_1V)));
    VERBOSE_CHECK(checkEqual(2, VI.GetCalibrationRowCount(FVMV_1V)));

    VICalibrationRow calRow0;
    VERBOSE(VI.GetCalibrationRow(MVD_1V, 0, calRow0));
    VERBOSE_CHECK(checkEqual(pin1, calRow0.Pins));
    VERBOSE_CHECK(checkEqual(pin2, calRow0.RefPins));
    VERBOSE_CHECK(checkEqual(VI_CALIBRATION_MODE_MVD, calRow0.Mode));
    VERBOSE_CHECK(checkClose(0.99, calRow0.ValueMin, 0.0));
    VERBOSE_CHECK(checkClose(1.01, calRow0.ValueMax, 0.0));

    VICalibrationRow calRow1;
    VERBOSE(VI.GetCalibrationRow(MVD_1V, 1, calRow1));
    VERBOSE_CHECK(checkEqual(pin2, calRow1.Pins));
    VERBOSE_CHECK(checkEqual(pin1, calRow1.RefPins));
    VERBOSE_CHECK(checkEqual(VI_CALIBRATION_MODE_MVD, calRow1.Mode));
    VERBOSE_CHECK(checkClose(0.99, calRow1.ValueMin, 0.0));
    VERBOSE_CHECK(checkClose(1.01, calRow1.ValueMax, 0.0));

    VICalibrationRow calRow2;
    VERBOSE(VI.GetCalibrationRow(MVD_1V, 2, calRow2));
    VERBOSE_CHECK(checkEqual(pin1, calRow2.Pins));
    VERBOSE_CHECK(checkEqual(UTL_VOID, calRow2.RefPins));
    VERBOSE_CHECK(checkEqual(VI_CALIBRATION_MODE_FV, calRow2.Mode));
    VERBOSE_CHECK(checkClose(0.99, calRow2.ValueMin, 0.0));
    VERBOSE_CHECK(checkClose(1.01, calRow2.ValueMax, 0.0));

    VERBOSE(VI.GetCalibrationRow(FVMV_1V, 0, calRow0));
    VERBOSE_CHECK(checkEqual(pin3, calRow0.Pins));
    VERBOSE_CHECK(checkEqual(UTL_VOID, calRow0.RefPins));
    VERBOSE_CHECK(checkEqual(VI_CALIBRATION_MODE_FV, calRow0.Mode));
    VERBOSE_CHECK(checkClose(0.98, calRow0.ValueMin, 0.0));
    VERBOSE_CHECK(checkClose(1.02, calRow0.ValueMax, 0.0));

    VERBOSE(VI.GetCalibrationRow(FVMV_1V, 1, calRow1));
    VERBOSE_CHECK(checkEqual(pin3, calRow1.Pins));
    VERBOSE_CHECK(checkEqual(UTL_VOID, calRow1.RefPins));
    VERBOSE_CHECK(checkEqual(VI_CALIBRATION_MODE_MV, calRow1.Mode));
    VERBOSE_CHECK(checkClose(0.98, calRow1.ValueMin, 0.0));
    VERBOSE_CHECK(checkClose(1.02, calRow1.ValueMax, 0.0));

    // must call VI.DeleteCalibration() to clear manager that still happens even if we get error
    VERBOSE(VI.DeleteCalibration(MVD_1V)); // Silently return if CalibrationContext was not defined.
    VERBOSE(VI.DeleteCalibration(FVMV_1V)); // Silently return if CalibrationContext was not defined.
#ifdef DEBUG_FOCUSCALIBRATION
    std::cout<<"DeleteCalibration "<<calMgr<<std::endl;
#endif
    VERBOSE_CHECK(checkEqual(StandardCal, VI.GetActiveCalibration()));
}
