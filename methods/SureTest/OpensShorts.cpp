// *************************************************************************************
//  Module      : OpensShorts.cpp
//  Description : OpensShorts TestIP definition
// *************************************************************************************

//
// Name             variableName        Local/BaseClass Type            I/O     Description
// ---------------  ---------------     --------------- --------------  ----    ------------------------
// Tag              tags                Base ?          String          I       Unique tag name of execute row
// Enable           enables             Base SureTest   Bool            I       Enable/Disable control of execute row
// Debug            ?                   ?               ?               ?       Debug column for debug break pointing
// Pins             Pins                Local           Pin Expression  I       The power supply pins to be measured.
// MeasurementType  MeasurementType     Local           Enum            I       Go/NoGo or Parametric variants
// MeasureMethod    MeasureMethod       Local           Enum            I       Serial/Parallel for Parametric variants.
// ForceValue       ForceValue          Local           Expression      I       Force current or voltage for Parametric variants.  Ignored on Go/NoGo rows.
// MaxAllowed       MaxAllowed          Local           Expression      I       Clamp voltage or current for Parametric variants.  Ignored on Go/NoGo rows.
// MeasureRange     MeasureRange        Local           Expression      I    Optional argument. Provides the measurement range to be used on the corresponding instrument. In case this field is omitted, the measure range will be determined by the min / max limits of the limit structure.
// Delay            Delay               Local           Expression      I       Optional argument. Provides the user delay forced after completion of the instrument setup, before making the measurement. If omitted, no delay will be asserted, ignored on Go/NoGo rows
// Pattern          BurstName           Local           String          I       Pattern/PatternBurst to execute on Go/NoGo rows.  Ignored on Parametric variants.
// Value            values              Base SureTest   Expression      O       The resultant measurement value.
// Limit Structure  LimitStructure      Local           LimitStruct     I       Optional argument. It provides the following: 1) the test limits for the "Result" output argument, 2) measure range of the instrument based on the min / max limits of the limit structure.
// Result           results             Base SureTest   TMResultM       O       Result of the test when limit structure is used; otherwise, the result output will be set to TM_NOTEST.
// Comments         comments            Base SureTest   String          I       User comments
//
// *************************************************************************************

// Open items:
//     4. Header should say "LimitStructure" or "Limit Structure" or something else?
//     5. How is Debug column managed? Should one call void Breakpoint(int rowIndex); to register which row to display breakpoint on?
//     6. Which all rows should show the break point?
//     7. Names from base class TMExecutiveBase, should be changed. Suggested the following names:
//        tags -> Tag
//        enables -> Enable
//        ? (debug) -> Debug
//        Pins (no-change)
//        MeasureRange (no-change)
//        Delay (no-change)
//        values -> Value
//        limitStructure -> LimitStructure
//        results -> Result
//        comments -> Comments
//

#include <Unison.h>
#include "SureTestFamily.h"
#include "SureTestSupport.h"
#include <cmath>        // For isnan() usage
#include <limits>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <string.h>
#include "SureTestPlotter.h"

namespace
{
    const double GUARD_BAND_MULTIPLIER(1.2);
}

namespace UTL
{
    namespace SureTest
    {
        // ---------------------------------------------------------------------------

        class OpensShorts : public SureTestFamily
        {
        public:
            enum CONTINUITY_TYPE {
                GO_NOGO,            ///< Use pattern plus comparator/load settings to perform the test
                PARAMETRIC,         ///< Use PPMU or VI instrument to perform the test
                PARAMETRIC_ON_FAIL  ///< Use PPMU or VI intrument to repeat the test if a pin has failed in a previous GO_NOGO row
            };
            OpensShorts();
            virtual ~OpensShorts() { /* Intentionally left blank */ }

            TM_RETURN Execute(const BoolS& /* isShmoo */) override;
            TM_RETURN ExecuteRow(const IntS& rowNo, const BoolS& isShmoo) override;
            BoolM     ParamCheck() override;
            BoolM     Initialize() override;
            StringS   DisplayValue(const IntS& rowNo, const StringS &parameter) const override;
            void      Debug(const IntS &rowNo, const BoolS &executeRow) override;
        protected:
            /// A required PinML expression that specifies the pins to be tested for the continuity measurement.
            ArrayOfPinML                    Pins;
            /// A required enumeration choosing the measurement type
            ArrayOfEnumS<CONTINUITY_TYPE>   MeasurementType;
            /// A required enumeration choosing the measurement method for PARAMETRIC or PARAMETRIC_ON_FAIL rows.  Ignored on GO_NOGO rows.
            ArrayOfEnumS<MEASURE_METHOD>    MeasureMethod;
            /// A required forcing voltage or current value to be applied to the pin under continuity measurement.  Units are required.
            ArrayOfFloatS                   ForceValue;
            /// A required forcing current or voltage limit value (clamp) to be applied to the pin under measurement.
            ArrayOfFloatS                   MaxAllowed;
            // Optional argument. Provides the measurement range to be used on the corresponding instrument. In case this field is omitted, the measure range will be determined by the min / max limits of the limit structure.
            ArrayOfFloatS                   MeasureRange;
            /// An optional user delay forced after completion of the instrument setup, before making the continuity measurement. In case this field is omitted, no delay will be asserted.  Ignored on GO_NOGO rows.
            ArrayOfFloatS                   Delay;
            /// An optional single site String expression for the Pattern or PatternBurst to be executed in GO_NOGO rows to perform the test.  Ignored on PARAMETRIC or PARAMETRIC_ON_FAIL rows.
            ArrayOfStringS                  BurstName;
            /// An optional limit structure which defines the test number, limits, datalog text and fail bin for the pass/fail result of measurement.
            ArrayOfObjectS                  LimitStructure;

        private:

            // class variables and internal methods
            bool run_time_characterization;
            bool isSimulator;

            TMResultM DoExecute(ArrayOfBasicVar& measurement);
            TMResultM DoExecuteRow(ArrayOfBasicVar& lValueArray, int rowNo, bool isShmoo);

            int numExecuteRows;
            PatternSetup pattern_setup;
            std::vector<bool> rowLimitStructValid;
            std::vector<bool> rowBurstNameValid;
            std::vector<bool> rowDelayValid;
            std::vector<VI_FORCE_TYPE> rowForceType;
            std::vector<VI_MEASURE_TYPE> rowMeasureType;
            std::vector<PINTYPE_TYPE> rowPinType;
            std::vector<FloatS> rowMeasureRangeCache;
            std::vector<FloatS> rowClampMaxCache;
            std::vector<FloatS> rowClampMinCache;
            std::vector<std::vector<int>> checkRowsIfOnFail;
            FloatM1D rowSimValue;

            static PintypeTypeS1D SupportedVIPinTypes;
            static std::set<std::string> SupportedGoNoGoInstruments;
            static std::set<std::string> SupportedViInstruments;
            static std::set<std::string> SupportedParametricInstruments;

            static bool debugOpensShortsSureTest;

            int lastExecutedRowNo;
        };

        // ---------------------------------------------------------------------------

        // If you change the namespace on a local copy of this method
        // make sure you change the name inside TMEXECUTIVE_CLASS() below to match.
        SURETEST_CLASS(UTL::SureTest::OpensShorts);

        bool OpensShorts::debugOpensShortsSureTest(false);

        const PINTYPE_TYPE continuity_supported_vi_pin_types[] = { PINTYPE_VI_PIN, PINTYPE_NULL_PIN };
        PintypeTypeS1D OpensShorts::SupportedVIPinTypes(continuity_supported_vi_pin_types);
        std::set<std::string> OpensShorts::SupportedGoNoGoInstruments {"gx1_digital", "pd3x_digital"};
        std::set<std::string> OpensShorts::SupportedViInstruments {"dps1", "dps16",  "gx1_ppmu", "hdvi", "pd3x", "vi1", "vis16"};
        std::set<std::string> OpensShorts::SupportedParametricInstruments {"gx1_digital", "dps1", "dps16",  "gx1_ppmu", "hdvi", "pd3x", "vi1", "vis16"};

        // ---------------------------------------------------------------------------

        BoolM OpensShorts::Initialize()
        {
            if (OpensShorts::debugOpensShortsSureTest) std::cout << "OpensShorts::Initialize() called" << std::endl;

            isSimulator = (! RunTime.ConnectedToTester());
            numExecuteRows = enables.GetSize();
            if (OpensShorts::debugOpensShortsSureTest) std::cout << "    enables.GetSize()=" << numExecuteRows << std::endl;

            // Resize the output parameter arrays and internal variables
            rowLimitStructValid.resize(numExecuteRows, false);
            rowBurstNameValid.resize(numExecuteRows, false);
            rowForceType.resize(numExecuteRows, VI_FORCE_I); // continuity is usually a force I measurement
            rowMeasureType.resize(numExecuteRows, VI_MEASURE_V); // continuity is usually a force I measurement
            rowPinType.resize(numExecuteRows, PINTYPE_DIGITAL_PIN); // continuity is usually on digital pins
            rowMeasureRangeCache.resize(numExecuteRows, UTL_VOID);
            rowClampMaxCache.resize(numExecuteRows, UTL_VOID);
            rowClampMinCache.resize(numExecuteRows, UTL_VOID);
            rowDelayValid.resize(numExecuteRows, false);
            rowSimValue.Resize(numExecuteRows, 0.0, SV_CONTENT_LOSE);
            checkRowsIfOnFail.resize(numExecuteRows,std::vector<int>());
            lastExecutedRowNo = -1;

            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                // build caches for all enabled rows
                // Cache rowLimitStructValid
                if (!enables[rowNo]) {
                    continue;
                }
                rowLimitStructValid[rowNo] = LimitStructure[rowNo].Valid();
                rowBurstNameValid[rowNo] = (BurstName[rowNo].Length() > 0);
                rowDelayValid[rowNo] = (Delay[rowNo].Valid());
                if (OpensShorts::debugOpensShortsSureTest) std::cout << "    rowLimitStructValid[" << rowNo << "] = " << rowLimitStructValid[rowNo] << ", rowBurstNameValid[" << rowNo << "] = " << rowBurstNameValid[rowNo] << ", rowDelayValid[" << rowNo << "] = " << rowDelayValid[rowNo] << std::endl;

                // figure out measure range on parametric rows
                // if MeasureRange given use it
                // if limit struct given use first of:
                // - max(abs(high limit),abs(low limit)) * guard band if both given
                // - max(abs(high limit) or abs(low limit) as provided,abs(max allowed))
                // - abs(max_allowed) if nothing else given

                if ((MeasurementType[rowNo] == PARAMETRIC) || (MeasurementType[rowNo] == PARAMETRIC_ON_FAIL)) {
                    // get force and measure types from parameter units
                    rowForceType[rowNo] = (ForceValue[rowNo].GetUnits() == "A") ? VI_FORCE_I : VI_FORCE_V;
                    rowMeasureType[rowNo] = (ForceValue[rowNo].GetUnits() == "V") ? VI_MEASURE_I : VI_MEASURE_V;

                    // is this a "digital" or "VI" row?
                    rowPinType[rowNo] = Pins[rowNo].VerifyBasicTypes(OpensShorts::SupportedVIPinTypes) ? PINTYPE_VI_PIN : PINTYPE_DIGITAL_PIN;

                    // call the measure range helper
                    LimitStruct rowLimitStruct = (LimitStructure[rowNo].Valid()) ? LimitStruct(LimitStructure[rowNo]) : UTL_VOID;
                    rowMeasureRangeCache[rowNo] = SureTestHelpers::ChooseMeasureRange(Pins[rowNo], rowMeasureType[rowNo], MeasureRange[rowNo], MaxAllowed[rowNo], rowLimitStruct);
                    if (OpensShorts::debugOpensShortsSureTest) std::cout << "    rowMeasureRangeCache[" << rowNo << "] = " << rowMeasureRangeCache[rowNo] << std::endl;

                    // call the clamp helper
                    SureTestHelpers::ChooseClampRange(Pins[rowNo], rowForceType[rowNo], MeasureRange[rowNo], MaxAllowed[rowNo], rowLimitStruct, rowClampMaxCache[rowNo], rowClampMinCache[rowNo]);
                    if (OpensShorts::debugOpensShortsSureTest) std::cout << "    Pins " << Pins[rowNo] << " MaxAllowed " << MaxAllowed[rowNo] << " clamps max " << rowClampMaxCache[rowNo] << " min " << rowClampMinCache[rowNo] << std::endl;

                    if (MeasurementType[rowNo] == PARAMETRIC_ON_FAIL) {
                        for (int prev_row = 0; prev_row < rowNo; ++prev_row) {
                            if (MeasurementType[prev_row] == GO_NOGO) {
                                bool check_pins = Pins[rowNo].HasIntersection(Pins[prev_row]);
                                if (check_pins) {
                                    checkRowsIfOnFail[rowNo].push_back(prev_row);
                                }
                            }
                        }
                    }
                }

                // Cache rowSimValue from supplied limit structure
                if ((isSimulator) && (rowLimitStructValid[rowNo])) {
                    LimitStruct rowLimitStruct(LimitStructure[rowNo]);
                    BasicVar row_sim_value = rowLimitStruct.GetSimulateValue();
                    if (row_sim_value.GetType() == SV_FLOAT) {
                        FloatM sim_value = row_sim_value.GetFloatM();
                        if (sim_value.Valid()) {
                            rowSimValue.SetValue(rowNo, sim_value);
                        }
                    }
                }
                if (OpensShorts::debugOpensShortsSureTest) std::cout << "    rowSimValue[" << rowNo << "] = " << rowSimValue[rowNo] << std::endl;
            }
            return true;
        }

        TMResultM OpensShorts::DoExecute(ArrayOfBasicVar &lValueArray)
        {
            static std::vector<std::string> profileComment;
            if (OpensShorts::debugOpensShortsSureTest) std::cout << "OpensShorts::DoExecute() called" << std::endl;

            // Actual execution needs coding here
            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                if (rowNo >= profileComment.size()) {
                    std::ostringstream s;
                    s << "Execute row " << rowNo;
                    profileComment.push_back(s.str());
                }
                if (IsRowEnabled(rowNo)) {
                    Profiler pf(profileComment[rowNo].c_str());
                    ProfilerDisableContext pdc;    // disable profiling of the scope of this object

                    DoExecuteRow(lValueArray, rowNo, run_time_characterization);
                }
            }
            return TM_NOTEST;
        }


        TMResultM OpensShorts::DoExecuteRow(ArrayOfBasicVar &lValueArray, int rowNo, bool run_time_characterization)
        {
            if (OpensShorts::debugOpensShortsSureTest) std::cout << "OpensShorts::DoExecuteRow() called." << " RowNo = " << rowNo << std::endl;

            TMResultM row_result(TM_NOTEST);
            LimitStruct rowLimitStruct = rowLimitStructValid[rowNo] ? LimitStruct(LimitStructure[rowNo]) : UTL_VOID;

            if (MeasurementType[rowNo] == GO_NOGO) {
                if (OpensShorts::debugOpensShortsSureTest) std::cout << "    Go/NoGo execution" << std::endl;
                // Set active pins
                pattern_setup.SetActivePins(Pins[rowNo]);
                TMResultM pattern_result(TM_NOTEST);
                // Initialize values of this row to TM_NOTEST
                lValueArray[rowNo] = pattern_result;
                // run given pattern
                pattern_result = DIGITAL.TestPattern(BurstName[rowNo], BoolS(rowLimitStructValid[rowNo]), TM_PASS);
                // why do we need to do this?
                lValueArray[rowNo] = pattern_result;
                // always set raw result into row value
                SetRowValue(rowNo, pattern_result);
                // datalog and set row_result if limit structure valid
                if (rowLimitStructValid[rowNo]) {
                    row_result = DLOG.FunctionalLS(pattern_result, rowLimitStruct);
                }

                if (IsDebugTraceEnabled()) {
                    int tabWidth = 4;
                    std::ostringstream s;
                    s << std::left << SureTestHelpers::GetTag(rowNo, "Pins") + ": ";
                    s << "Executing on Pins: " << "\"" << SureTestHelpers::GetParameter(rowNo, "Pins") << " with MeasurementType: " << (strstr((const char*) MeasurementType[rowNo].GetText(), "::") + 2) << ", Comment: " << (comments[rowNo] == UTL_VOID ? StringS("") : comments[rowNo]) << std::endl;
                    s << std::setw(tabWidth) << ' ' << "Executing Burst: " << BurstName[rowNo] << " (" << SureTestHelpers::GetParameter(rowNo, "BurstName") << ")" << std::endl;
                    WriteDebugTrace(s.str());
                }
            }
            else {
                // always do the DCTEST if PARAMETRIC type
                bool do_parametric = (MeasurementType[rowNo] == PARAMETRIC);
                if (MeasurementType[rowNo] == PARAMETRIC_ON_FAIL) {
                    // did any rows above us fail?
                    // currently doing all sites if any fail
                    // is this what we actually want?
                    for (std::vector<int>::iterator r = checkRowsIfOnFail[rowNo].begin(); r != checkRowsIfOnFail[rowNo].end(); ++r) {
                        if (results[*r] != TM_PASS) {
                            do_parametric |= true;
                            // as soon as there is a fail we're done, we need to do the parametric test
                            break;
                        }
                    }
                }
                if (do_parametric) {
                    if (OpensShorts::debugOpensShortsSureTest) std::cout << "    Parametric measurement" << std::endl;
                    // Step 0: Create/initialize the return value
                    const PinML &rowPins(Pins[rowNo]);
                    const int rowNumPins = rowPins.GetNumPins();
                    // create local value filled with quiet_NaN()
                    FloatM1D lValue(rowNumPins,std::numeric_limits<double>::quiet_NaN());

                    // Step 2b: Identify the measure range to use
                    //          if MeasureRange is given, always use it, else compute it from the LimitStruct
                    FloatS rowClampMax = rowClampMaxCache[rowNo];
                    FloatS rowClampMin = rowClampMinCache[rowNo];
                    FloatS rowMeasureRange = rowMeasureRangeCache[rowNo];

                    // Step 3: Setup the instrument for measurement
                    //         High-level algorithm (from Ian, Henk, 10/07/2022)
                    // If digital pin:
                    //     If DCL connected
                    //         Apply PPMU in FV mode with clamps
                    //         Measure current
                    //         Remove  PPMU and restore DCL
                    //     If DCL disconnected
                    //         Apply PPMU in FV mode with clamps
                    //         Measure current
                    //         Remove  PPMU
                    // If VI instrument, or a Digital PPMU already connected:
                    //     If already in FV state
                    //         Apply new force value with new clamps
                    //         Measure current
                    //         Restore previous force value and previous clamps
                    //     If in FI mode
                    //         Switch to FV and apply force voltage and clamps
                    //         Measure current
                    //         Switch back to FI and reapply current and previous voltage clamps
                    //     If in Voltmeter mode or disconnected
                    //         Switch to FV and apply force voltage and clamps
                    //         Measure current
                    //         Restore previous mode

                    // Step 3: Setup for measurement
                    DCTEST.Setup(rowPins, rowForceType[rowNo], FloatM(ForceValue[rowNo]), FloatM(ForceValue[rowNo]), rowMeasureType[rowNo], rowMeasureRange, rowClampMax, rowClampMin);

                    // Step 4: Perform the measurement
                    if (SureTestHelpers::CheckSupportedInstruments(Pins[rowNo], SupportedGoNoGoInstruments)) {
                        // digital pins, so use make before break
                        DCTEST.Measure(rowPins, MeasureMethod[rowNo], OptimizationMethodS(OPTIMIZE_FOR_SPEED), VIConnectSequenceS(VI_MAKE_BEFORE_BREAK), Delay[rowNo], UTL_VOID, UnsignedM((unsigned) 1), lValue, rowSimValue[rowNo]);
                    }
                    else {
                        // VI pins, so I'd like to make sure we connect in case the user didn't, but we will rely on DeviceSetup for now
                        DCTEST.Measure(rowPins, MeasureMethod[rowNo], OptimizationMethodS(OPTIMIZE_FOR_SPEED), VIConnectSequenceS(VI_NO_BREAK), Delay[rowNo], UTL_VOID, UnsignedM((unsigned) 1), lValue, rowSimValue[rowNo]);
                    }
                    // Step 4.2: Send the results to output Values
                    // why do we need to do this?
                    lValueArray[rowNo] = lValue;
                    if (!run_time_characterization) {
                        SetRowValue(rowNo, lValue);
                    }
                    if (rowLimitStructValid[rowNo]) {
                        // Datalog/Result processing
                        row_result = (rowLimitStruct.GetIncrement() == INC_BY_LIMITSTRUCT) ? DLOG.ArrayLS(rowPins, lValue, rowLimitStruct, !run_time_characterization) : DLOG.ValueLS(rowPins, lValue, rowLimitStruct, !run_time_characterization);
                    }

                    if (IsDebugTraceEnabled()) {
                        int tabWidth = 4;
                        FloatS zeroTime(0);
                        zeroTime.SetUnits("s");
                        if (ForceValue[rowNo].GetUnits() == "V") {
                            rowMeasureRange.SetUnits("A");
                            rowClampMin.SetUnits("A");
                            rowClampMax.SetUnits("A");
                        }
                        else if (ForceValue[rowNo].GetUnits() == "A") {
                            rowMeasureRange.SetUnits("V");
                            rowClampMin.SetUnits("V");
                            rowClampMax.SetUnits("V");
                        }
                        std::ostringstream s;
                        s << std::left << SureTestHelpers::GetTag(rowNo, "Pins") + ": ";
                        s << "Executing on Pins: " << "\"" << SureTestHelpers::GetParameter(rowNo, "Pins") << "\""
                          << " with MeasurementType: " << (strstr((const char*) MeasurementType[rowNo].GetText(), "::") + 2) << ", Comment: " << (comments[rowNo] == UTL_VOID ? StringS("") : comments[rowNo]) << std::endl;
                        s << std::setw(tabWidth) << ' ' << "Using ForceValue: " << ForceValue[rowNo] << " (" << SureTestHelpers::GetParameter(rowNo, "ForceValue") << ")" << std::endl;
                        s << std::setw(tabWidth) << ' ' << "Using Clamps: " << "min = " << rowClampMin << ", max = " << rowClampMax << " (MaxAllowed: " << SureTestHelpers::GetParameter(rowNo, "MaxAllowed") << ")" << std::endl;
                        s << std::setw(tabWidth) << ' ' << "Using MeasureRange: " << rowMeasureRange << " (" << SureTestHelpers::GetParameter(rowNo, "MeasureRange") << ")" << std::endl;
                        s << std::setw(tabWidth) << ' ' << "Using Delay: " << (Delay[rowNo] == UTL_VOID ? zeroTime : Delay[rowNo]) << " (" << SureTestHelpers::GetParameter(rowNo, "Delay") << ")" << std::endl;
                        WriteDebugTrace(s.str());
                    }
                }
            }
            // Step 5: Perform the Datalog/Result processing
            if (OpensShorts::debugOpensShortsSureTest) std::cout << "    row_result [" << rowNo << "] = " << row_result << std::endl;

            if (!run_time_characterization) {
                SetRowResult(rowNo, row_result);
            }

            lastExecutedRowNo = rowNo;
            // After execution of any row, call breakpoint
            if (!run_time_characterization) {
                Breakpoint(rowNo);
            }

            return row_result;
        }

        // ---------------------------------------------------------------------------

        void OpensShorts::Debug(const IntS &rowNo, const BoolS &executeRow)
        {
            StringS footNote = "";
            if (executeRow) {
                DoExecuteRow(values, rowNo, false);
                footNote = "Display of additional debug information is not yet supported";
            }

            if (rowNo != lastExecutedRowNo) {
                Figure("OpensShorts", "Basic Data").reset().html("Debug information can be displayed only for the most recently executed row");
                Figure("OpensShorts", "Pattern Per Pin Data").reset();
                Figure("OpensShorts", "Pattern Data").reset();
            }

            if (rowNo == lastExecutedRowNo) {
                if ((MeasurementType[rowNo] == PARAMETRIC) || (MeasurementType[rowNo] == PARAMETRIC_ON_FAIL)) {
                    Figure("OpensShorts", "Pattern Per Pin Data").reset();
                    Figure("OpensShorts", "Pattern Data").reset();
                    SureTestHelpers::DisplayBasicData(Pins[rowNo], rowNo, "OpensShorts", "Basic Data", footNote, { "MeasureMethod", "ForceType", "ConnectMode", "GateState", "ForceValue", "ForceRange", "ClampMin", "ClampMax", "MeasureRange", "MeasureDelay", "NumAverages", "MeasuredValue" }, Delay[rowNo], static_cast<const FloatM1D&>(values[rowNo]));
                }
                else if (MeasurementType[rowNo] == GO_NOGO) {
                    Figure("OpensShorts", "Basic Data").reset();
                    SureTestHelpers::DisplayPatternData(Pins[rowNo], rowNo, "OpensShorts", "Pattern Data", footNote, BurstName[rowNo]);
                    SureTestHelpers::DisplayPatternPerPinData(Pins[rowNo], rowNo, "OpensShorts", "Pattern Per Pin Data", BurstName[rowNo]);
                }
            }

            FlushDataAnalysisTool();
        }

        // ---------------------------------------------------------------------------

        TM_RETURN OpensShorts::Execute(const BoolS& /* isShmoo */)
        {
            if (OpensShorts::debugOpensShortsSureTest) std::cout << "OpensShorts::Execute() called" << std::endl;
            TMResultM test_result = TM_NOTEST;

            if (RunTime.ResetPressed()) {

                return TM_HAS_RESULT;
            }

            // Step 0: Get pattern setup again in case it was deleted/changed since ParamCheck/Initialize ran last time
            pattern_setup = RunTime.GetActivePatternSetup();

            // Step 1: Reset the output parameters at start of execute
            results.Resize(numExecuteRows, TM_NOTEST, SV_CONTENT_LOSE);
            // Defer initialization of the row values as they can be FloatM1D or TMResultM
            values.Resize(numExecuteRows, UTL_VOID, SV_CONTENT_LOSE);

            // RunTime.Breakpoint("AfterSetup", (StringS) FormatBreakpointMessage(RunTime.GetActiveTest().GetName(), "AfterSetup", "OpensShorts", "", UTL_VOID));

            // Step 2: Do actual execution of SureTest
            run_time_characterization = false;
            test_result = DoExecute(values);

            return TM_HAS_RESULT;
        }

        // ---------------------------------------------------------------------------

        TM_RETURN OpensShorts::ExecuteRow(const IntS& rowNo, const BoolS& isShmoo)
        {
            DoExecuteRow(values, rowNo, isShmoo);
            return TM_HAS_RESULT;
        }


        // ---------------------------------------------------------------------------

        BoolM OpensShorts::ParamCheck()
        {
            if (OpensShorts::debugOpensShortsSureTest) std::cout << "OpensShorts::ParamCheck() called" << std::endl;
            lastExecutedRowNo = -1;
            StringS error_message;

            isSimulator = (! RunTime.ConnectedToTester());

            // Validate that atleast a single execute row is present (irrespective of its enable state)
            numExecuteRows = enables.GetSize();
            if (numExecuteRows == 0) {
                error_message = "OpensShorts: No valid execution rows found.";
                ERR.ReportError(ERR_INVALID_SETUP, error_message, enables, NO_SITES, UTL_VOID);
                return false;
            } // if (numExecuteRows == 0)

            bool check_pattern_setup_valid = true, pattern_setup_valid = true;
            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                // For enable rows validate MeasureRange && LimitStruct given, the MeasureRange outside the limits
                if (IsRowEnabled(rowNo)) {
                    // Validate Pins parameter
                    if (Pins.Valid()) {
                        if (Pins[rowNo].Valid()) {
                            if (MeasurementType[rowNo] == GO_NOGO) {
                                if (Pins[rowNo].Valid() && (Pins[rowNo].GetNumPins() > 0)) {
                                    if (!SureTestHelpers::CheckSupportedInstruments(Pins[rowNo], SupportedGoNoGoInstruments)){
                                        IO.Print(error_message, "OpensShorts: Unsupported instrument Pins usage detected for Go/NoGo Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedGoNoGoInstruments));
                                        ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                                        return false;
                                    }
                                }
                            } else { // ((MeasurementType[rowNo] == PARAMETRIC) || (MeasurementType[rowNo] == PARAMETRIC_ON_FAIL))
                                if (!SureTestHelpers::CheckSupportedInstruments(Pins[rowNo], SupportedGoNoGoInstruments) && !SureTestHelpers::CheckSupportedInstruments(Pins[rowNo], SupportedViInstruments)) {
                                    IO.Print(error_message, "OpensShorts: Unsupported instrument Pins usage detected for Parametric Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedParametricInstruments));
                                    ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                                    return false;
                                } else if (!SureTestHelpers::CheckSupportedInstruments(Pins[rowNo], SupportedParametricInstruments)) {
                                    // check that all pins are the same type
                                    IO.Print(error_message, "OpensShorts: All pins in Parametric Execute row: %d. Pin type must be all be DIGITAL_PIN, or all be VI_PIN (or NULL_PIN).", IntS(rowNo));
                                    ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                                    return false;
                                }
                            }
                            if (MeasurementType[rowNo] == PARAMETRIC_ON_FAIL) {
                                // if this is a parametric on fail row look at the pins in all prior Go/NoGo rows to see which rows to check for fails
                                // make sure there is at least one intersection
                                bool intersection_found(false);
                                for (int prev_row = 0; prev_row < rowNo; ++prev_row) {
                                    if (MeasurementType[prev_row] == GO_NOGO) {
                                        bool check_pins = Pins[rowNo].HasIntersection(Pins[prev_row]);
                                        if (check_pins) {
                                            intersection_found = true;
                                        }
                                    }
                                }
                                if (!intersection_found) {
                                    ERR.ReportError(ERR_INVALID_SETUP,"Rows using PARAMETRIC_ON_FAIL must have common pins with at least one preceding GO_NOGO row.",Pins,rowNo,NO_SITES,UTL_VOID);
                                    return false;
                                }
                            }
                        } else {
                            IO.Print(error_message, "OpensShorts: Valid Pins required for Execute row: %d.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                            return false;
                        }
                    }

                    if (MeasurementType.Valid()) {
                        if (MeasurementType[rowNo] == GO_NOGO) {
                            // Validate BurstName parameter on Go/NoGo rows only
                            if (BurstName[rowNo].Valid()) {
                                // One time check to validate PatternSetup (if any BurstName is defined)
                                if (check_pattern_setup_valid) {
                                    check_pattern_setup_valid = false;
                                    // Make sure there's a valid PatternSetup
                                    pattern_setup = RunTime.GetActivePatternSetup();
                                    if (!pattern_setup.Valid()) {
                                        pattern_setup_valid = false;
                                        IO.Print(error_message, "OpensShorts: PatternSetup is not valid. To execute BurstName for Execute row: %d, a valid PatternSetup object is required.", IntS(rowNo));
                                        ERR.ReportError(ERR_INVALID_OBJECT, error_message, BurstName, rowNo, NO_SITES, UTL_VOID);
                                        return false;
                                    }
                                }
                                if (pattern_setup_valid) {
                                    // call driver to do checks on pattern
                                    DIGITAL.ExecutePattern(BurstName[rowNo]);
                                }
                            } else {
                                IO.Print(error_message, "OpensShorts: Invalid Pattern/PatternBurst detected for Execute row: %d. BurstName must be provided on rows using GO_NOGO measurements.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, BurstName, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        } else if ((MeasurementType[rowNo] == PARAMETRIC) || (MeasurementType[rowNo] == PARAMETRIC_ON_FAIL)) {
                            // Validate ForceValue/MaxAllowed/MeasureDelay parameters on Parametric rows only
                            if (!ForceValue[rowNo].Valid()) {
                                IO.Print(error_message, "OpensShorts: Invalid ForceValue detected for Execute row: %d. ForceValue of type Volt (V) or Ampere (A) is required.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ForceValue, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }  else if ((ForceValue[rowNo].GetUnits() != "V") && (ForceValue[rowNo].GetUnits() != "A")) {
                                IO.Print(error_message, "OpensShorts: Invalid ForceValue type detected for Execute row: %d. ForceValue must be of type Volt (V) or Ampere (A).", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ForceValue, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }

                            // use this to check max allowed is the opposite unit to force value
                            bool force_is_v(ForceValue[rowNo].GetUnits() == "V");

                            // Validate MaxAllowed parameter
                            if (MaxAllowed.Valid()) {
                                if (!MaxAllowed[rowNo].Valid()) {
                                    IO.Print(error_message, "OpensShorts: Invalid MaxAllowed detected for Execute row: %d. MaxAllowed is required.", IntS(rowNo));
                                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MaxAllowed, rowNo, NO_SITES, UTL_VOID);
                                    return false;
                                } else {
                                    if ((MaxAllowed[rowNo].GetUnits() != "V") && (MaxAllowed[rowNo].GetUnits() != "A")) {
                                       IO.Print(error_message, "OpensShorts: Invalid MaxAllowed type detected for Execute row: %d. MaxAllowed must be of type Volt (V) or Ampere (A).", IntS(rowNo));
                                        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MaxAllowed, rowNo, NO_SITES, UTL_VOID);
                                        return false;
                                    }
                                    if ((MaxAllowed[rowNo].GetUnits() != "A") && force_is_v) {
                                        IO.Print(error_message, "OpensShorts: Invalid MaxAllowed type detected for Execute row: %d. MaxAllowed must be of type Ampere (A) if ForceValue is type Volt (V).", IntS(rowNo));
                                        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MaxAllowed, rowNo, NO_SITES, UTL_VOID);
                                        return false;
                                    }
                                    if ((MaxAllowed[rowNo].GetUnits() != "V") && !force_is_v) {
                                        IO.Print(error_message, "OpensShorts: Invalid MaxAllowed type detected for Execute row: %d. MaxAllowed must be of type Volt (V) if ForceValue is type Ampere (A).", IntS(rowNo));
                                        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MaxAllowed, rowNo, NO_SITES, UTL_VOID);
                                        return false;
                                    }
                                }
                            }

                            // Validate MeasureRange parameter (if given)
                            if (MeasureRange.Valid()) {
                                if (MeasureRange[rowNo] != UTL_VOID) {
                                    if (ForceValue[rowNo].GetUnits() == "V") {
                                        if (MeasureRange[rowNo].GetUnits() != "A") {
                                            IO.Print(error_message, "OpensShorts: Invalid MeasureRange type detected for Execute row: %d. MeasureRange must be of type Ampere (A) if ForceValue is of type Volt (V).", IntS(rowNo));
                                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureRange, rowNo, NO_SITES,    UTL_VOID);
                                            return false;
                                        }
                                    }
                                    if (ForceValue[rowNo].GetUnits() == "A") {
                                        if (MeasureRange[rowNo].GetUnits() != "V") {
                                            IO.Print(error_message, "OpensShorts: Invalid MeasureRange type detected for Execute row: %d. MeasureRange must be of type Volt (V) if ForceValue is of type Ampere (A).", IntS(rowNo));
                                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureRange, rowNo, NO_SITES,    UTL_VOID);
                                            return false;
                                        }
                                    }
                                    // Check for parameter/validation error by physical driver
                                    if (MeasureRange[rowNo].GetUnits() == "A") VI.SetMeasureIRange(Pins[rowNo], MeasureRange[rowNo]);
                                    else if (MeasureRange[rowNo].GetUnits() == "V") VI.SetMeasureVRange(Pins[rowNo], MeasureRange[rowNo]);
                                }
                            }

                            // Validate Measure Delay parameter (if given)
                            if (Delay.Valid()) {
                                if (Delay[rowNo].Valid()) {
                                    if (Delay[rowNo].GetUnits() != "s") {
                                        IO.Print(error_message, "OpensShorts: Invalid Delay type detected for Execute row: %d. Delay must be of type Seconds (s).", IntS(rowNo));
                                        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Delay, rowNo, NO_SITES, UTL_VOID);
                                        return false;
                                    }
                                    if (Delay[rowNo] < 0) {
                                        IO.Print(error_message, "OpensShorts: Invalid Delay detected for Execute row: %d. A valid Delay (>= 0s) is required.", IntS(rowNo));
                                        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Delay, rowNo, NO_SITES, UTL_VOID);
                                        return false;
                                    }
                                    // Check for parameter/validation error by physical driver
                                    // TIME.Wait(Delay[rowNo]);
                                }
                            }
                        } else {
                            IO.Print(error_message, "OpensShorts: Invalid measurement type detected for Execute row: %d. MeasurementType must be of type CONTINUITY_TYPE.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasurementType, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                    }

                    // Validate LimitStruct (if given)
                    if (LimitStructure.Valid()) {
                        if (LimitStructure[rowNo] != UTL_VOID) {
                            LimitStruct limitStruct(LimitStructure[rowNo]);
                            if (!limitStruct.Valid()) {
                                IO.Print(error_message, "OpensShorts: Invalid LimitStruture detected for Execute row: %d.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LimitStructure, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            if ((MeasurementType[rowNo] == PARAMETRIC) || (MeasurementType[rowNo] == PARAMETRIC_ON_FAIL)) {
                                if (ForceValue[rowNo].GetUnits() == "V") {
                                    if (!SureTestHelpers::CheckUnits(limitStruct.GetUnits(), "A")) {
                                        IO.Print(error_message, "OpensShorts: Units in LimitStruture must be of type \"A\". Execute row: %d.", IntS(rowNo));
                                        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LimitStructure, rowNo, NO_SITES, UTL_VOID);
                                        return false;
                                    }
                                }
                                if (ForceValue[rowNo].GetUnits() == "A") {
                                    if (!SureTestHelpers::CheckUnits(limitStruct.GetUnits(), "V")) {
                                        IO.Print(error_message, "OpensShorts: Units in LimitStruture must be of type \"V\". Execute row: %d.", IntS(rowNo));
                                        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LimitStructure, rowNo, NO_SITES, UTL_VOID);
                                        return false;
                                    }
                                }
                            }
                        }
                    }
                } // if (IsRowEnabled(rowNo))
            } // for (int rowNo = 0; ...)

            return true;
        }

        // ---------------------------------------------------------------------------

        // WARNING: Don't put a breakpoint in this routine
        // If you do, it will lock up the system and you will need to restart_tester.
        StringS OpensShorts::DisplayValue(const IntS& rowNo, const StringS &parameter) const
        {
            if (OpensShorts::debugOpensShortsSureTest) std::cout << "DisplayValue called for " << parameter << ", ActiveSites: " << ActiveSites << std::endl;


            if (parameter == "Value") {
                const BasicVar & value = const_cast<const ArrayOfBasicVar&>(values)[rowNo];

                if ((MeasurementType[rowNo] == PARAMETRIC) || (MeasurementType[rowNo] == PARAMETRIC_ON_FAIL)) {
                    return SureTestHelpers::CreateValueDisplay(Pins[rowNo],(value == UTL_VOID) ? static_cast<FloatM1D const&>(UTL_VOID) : static_cast<FloatM1D const&>(value));

                }

                else if (MeasurementType[rowNo] == GO_NOGO) {
                    return SureTestHelpers::CreateValueDisplay(((value == UTL_VOID) ? static_cast<TMResultM const&>(UTL_VOID) : static_cast<TMResultM const&>(value)),"Value");
                }
            }
            if (parameter == "Result") {
                return SureTestHelpers::CreateValueDisplay(const_cast<ArrayOfEnumM<UTL::TM_RESULT> const&>(results)[rowNo]);
            }
            // return empty if no specific display required
            return StringS();
        }

        // ---------------------------------------------------------------------------

        OpensShorts::OpensShorts() :
            run_time_characterization(false), isSimulator(false), numExecuteRows(0), pattern_setup(),
            Pins(), BurstName(), ForceValue(), MaxAllowed(), MeasureRange(), Delay(), LimitStructure(), lastExecutedRowNo(-1)
        {
            OpensShorts::debugOpensShortsSureTest = (getenv("DEBUG_SURE_TEST_OPENS_SHORTS") != NULL);
            if (OpensShorts::debugOpensShortsSureTest) std::cout << ">>>>>>>>>>>>>>>>> OpensShorts::OpensShorts() called <<<<<<<<<<<<" << std::endl;

            // Inherited parameters, "tooltip", "description" update (as required)
            SetParameterAttribute("Value", "description", "Value - The return value of the measurement TM_ResultM for a GoNoGo measurement type or a floating-point type (with units as either 'V' or 'A') for the executed row; otherwise set to UTL_VOID.");

            StringS text_field;

            AddInputParameter(Pins, "Pins");
            text_field = "Pins to be tested for the continuity measurement";
            SetParameterAttribute("Pins", "tooltip", text_field);
            text_field = "Pins - A required PinML expression that specifies the list of pins to be tested for the continuity measurement.";
            SetParameterAttribute("Pins", "description", text_field);

            AddInputParameter(MeasurementType, "MeasurementType", "CONTINUITY_TYPE:GO_NOGO");
            text_field = "Selects Go/NoGo or Parametric measurement";
            SetParameterAttribute("MeasurementType", "tooltip", text_field);
            text_field = "MeasurementType - CONTINUITY_TYPE expression selects test execution type.<br>";
            text_field += "Available types are:";
            text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Method</b></td></tr>";
            text_field += "<tr><td>GO_NOGO</td><td>Performs test using given pattern</td></tr>";
            text_field += "<tr><td>PARAMETRIC</td><td>Performs tests using PPMU and/or VI instruments</td></tr>";
            text_field += "<tr><td>PARAMETRIC_ON_FAIL</td><td>Performs tests using PPMU and/or VI instruments if any of the given pins have failed a prior GO_NOGO row</td></tr></table>";
            text_field += "The default value for this parameter is GO_NOGO.";
            SetParameterAttribute("MeasurementType", "description", text_field);

            AddInputParameter(MeasureMethod, "MeasureMethod", "MEASURE_METHOD:MEASURE_SERIAL");
            text_field = "Selects parallel or serial test sequencing";
            SetParameterAttribute("MeasureMethod", "tooltip", text_field);
            text_field = "MeasureMethod - MEASURE_METHOD_ENUM expression selects test sequencing methodology.<br>";
            text_field += "Available methods are:";
            text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Method</b></td></tr>";
            text_field += "<tr><td>MEASURE_PARALLEL</td><td>Performs tests in parallel if supported by the instrument</td></tr>";
            text_field += "<tr><td>MEASURE_SERIAL</td><td>Performs tests serially</td></tr></table>";
            text_field += "The default value for this parameter is MEASURE_SERIAL.";
            SetParameterAttribute("MeasureMethod", "description", text_field);

            AddInputParameter(ForceValue, "ForceValue");
            text_field = "Forced voltage or current to be applied to pins under test";
            SetParameterAttribute("ForceValue", "tooltip", text_field);
            text_field = "ForceValue - A floating point expression of type Volt or Ampere that specifies the forcing magnitude for the pins under test.  Required on Parametric rows.";
            SetParameterAttribute("ForceValue", "description", text_field);

            AddInputParameter(MaxAllowed, "MaxAllowed");
            text_field = "Maximum allowed current or voltage limit for the pins under test";
            SetParameterAttribute("MaxAllowed", "tooltip", text_field);
            text_field = "MaxAllowed - A floating point expression of type Ampere or Volt Ampere that specifies the maximum allowed current or voltage limit (clamp) to set for the pins under test.<br>";
            text_field += "<ul><li>If MaxAllowed is negative:</li>";
            text_field += "<ul><li>the minimum clamp is set to the MaxAllowed value</li>";
            text_field += "<li>the maximum clamp is set to the lower of:</li>";
            text_field += "<ul><li>the absolute value of MaxAllowed</li>";
            text_field += "<li>the upper constraint of the maximum clamp of the instruments behind the Pins for the row</li></ul></ul>";
            text_field += "<li>If MaxAllowed is positive:</li>";
            text_field += "<ul><li>the maximum clamp is set to the MaxAllowed value</li>";
            text_field += "<li>the minimum clamp is set to the higher of:</li>";
            text_field += "<ul><li>MaxAllowed * -1</li>";
            text_field += "<li>the lower constraint of the mimimum clamp of the instruments behind the Pins for the row</li></ul></ul></ul>";
            SetParameterAttribute("MaxAllowed", "description", text_field);

            AddInputParameter(MeasureRange, "MeasureRange");
            text_field = "Measurement range to use for making the measurement";
            SetParameterAttribute("MeasureRange", "tooltip", text_field);
            text_field = "MeasureRange - Optional argument. Provides the measurement range to be used on the corresponding instrument. In case this field is omitted, the measure range will be determined by the min/max limits of the limit structure.  ";
            text_field += "If the ForceValue is in Volts, the MeasureRange must be in A, and vice-versa.";
            SetParameterAttribute("MeasureRange", "description", text_field);

            AddInputParameter(Delay, "Delay");
            text_field = "Delay applied before the measurement (in seconds) on Parametric rows";
            SetParameterAttribute("Delay", "tooltip", text_field);
            text_field = "Delay - An optional floating point expression of type seconds that specifies the user delay to be applied between completion of the force condition and when the measurement is made on Parametric rows.  Ignored on Go/NoGo rows.";
            SetParameterAttribute("Delay", "description", text_field);

            AddInputParameter(BurstName, "BurstName");
            text_field = "Pattern/BurstName to run for Go/NoGo test";
            SetParameterAttribute("BurstName", "tooltip", text_field);
            text_field = "BurstName - Optional argument. Provides the Pattern or BurstName to run on Go/NoGo rows.  Ignored on Parametric";
            SetParameterAttribute("BurstName", "description", text_field);
            SetParameterAttribute("BurstName","use-finders","Pattern, PatternBurst" );

            AddInputParameter(LimitStructure, "LimitStructure");
            SetParameterAttribute("LimitStructure", "restrict-type", "LimitStruct");
            text_field = "LimitStructure - Optional limit structure that defines the measurement test limits";
            SetParameterAttribute("LimitStructure", "tooltip", text_field);
            text_field = "LimitStructure - An optional limit structure which defines the test number, limits, datalog text and fail bin for the pass/fail result of the continuity measurement.";
            SetParameterAttribute("LimitStructure", "description", text_field);

            // initialize class variables
            // run_time_characterization = false;
            // isSimulator = false;
            // numPins.clear();
            // maxNumPins = 0;
            // numExecuteRows = 0;
            // SetRowValueType(ArrayOfBasicVar());
        }
    }  // namespace SureTest
}  // namespace UTL
