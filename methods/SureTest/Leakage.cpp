// *************************************************************************************
//  Module      : Leakage.cpp
//  Description : Leakage TestIP definition
// *************************************************************************************

//
// Name            variableName    Local/BaseClass Type           I/O  Description
// --------------- --------------- --------------- -------------- ---- ------------------------
// Tag             tags            Base ?          String         I    Unique tag name of execute row
// Enable          enables         Base SureTest   Bool           I    Enable/Disable control of execute row
// Debug           ?               ?               ?              ?    Debug column for debug break pointing
// Pins            Pins            Local           Pin Expression I    The power supply pins to be measured.
// MeasureRange    MeasureRange    Local           Expression     I    Optional argument. Provides the measurement range to be used on the corresponding instrument. In case this field is omitted, the measure range will be determined by the min / max limits of the limit structure.
// Delay           MeasureDelay    Local           Expression     I    Optional argument. Provides the user delay forced after completion of the instrument setup, before making the measurement. If omitted, no delay will be asserted.
// Value           values          Base SureTest   Expression     O    The resultant measurement value.
// Limit Structure LimitStructure  Local           LimitStruct    I    Optional argument. It provides the following: 1) the test limits for the "Result" output argument, 2) in case the MeasureRange field is omitted, it will provide the measure range of the instrument based on the min / max limits of the limit structure.
// Result          results         Base SureTest   TMResultM      O    Result of the test when limit structure is used; otherwise, the result output will be set to TM_NOTEST.
// Comments        comments        Base SureTest   String         I    User comments
//
// *************************************************************************************

// Open items:
//     2. Header should say "MeasureRange" or "Measure Range" or something else?
//     3. Isn't "MeasureRange" require instrument knowledge? Is that name in DUT perspective?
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
    bool use_vi_api(false);
}

namespace UTL
{
    namespace SureTest
    {
        // ---------------------------------------------------------------------------

        class Leakage : public SureTestFamily
        {
        public:
            Leakage();
            virtual ~Leakage() { /* Intentionally left blank */ }

            TM_RETURN Execute(const BoolS& /* isShmoo */) override;
            TM_RETURN ExecuteRow(const IntS& rowNo, const BoolS& isShmoo) override;
            BoolM     ParamCheck() override;
            BoolM     Initialize() override;
            StringS   DisplayValue(const IntS& rowNo, const StringS &parameter) const override;
            void      Debug(const IntS &rowNo, const BoolS &executeRow) override;

        protected:
            // A required PinML expression that specifies the pins to be tested for the leakage measurement.
            ArrayOfPinML                     Pins;
            // An optional single site String expression for the preset Pattern or PatternBurst to execute prior to measurement.
            ArrayOfStringS                   PresetPattern;
            // A required forcing voltage value to be applied to the pin under leakage measurement.
            ArrayOfFloatS                    ForceVoltage;
            // A required forcing current limit value (clamp) to be applied to the pin under leakage measurement.
            ArrayOfFloatS                    MaxAllowedCurrent;
            // A single site integer expression for the number of measurements to average.
            ArrayOfIntS                      NumAverages;
            // Optional argument. Provides the measurement range to be used on the corresponding instrument. In case this field is omitted, the measure range will be determined by the min / max limits of the limit structure.
            ArrayOfFloatS                    MeasureRange;
            // An Optional argument. Provides the user delay forced after completion of the instrument setup, before making the leakage measurement. In case this field is omitted, no delay will be asserted.
            ArrayOfFloatS                    MeasureDelay;
            // Array of optional limit structures which defines the test number, limits, datalog text and fail bin for the pass/fail result of measurement.
            ArrayOfObjectS                   LimitStructure;

        private:
            // class variables and internal methods
            bool run_time_characterization;
            bool isSimulator;
            std::vector<int> numPins;

            TMResultM DoExecute(ArrayOfBasicVar& measurement);
            TMResultM DoExecuteRow(ArrayOfBasicVar& lValueArray, int rowNo, bool isShmoo);

            int maxNumPins;
            int numExecuteRows;
            PatternSetup pattern_setup;
            std::vector<bool> rowLimitStructValid;
            std::vector<bool> rowPresetPatternValid;
            std::vector<bool> rowMeasureDelayValid;
            std::vector<FloatS> rowMeasureRangeCache;
            std::vector<FloatS> rowClampMaxCache;
            std::vector<FloatS> rowClampMinCache;
            FloatM1D rowSimValue;
            std::vector<VI_CONNECT_SEQUENCE> rowConnectSequence;

            static std::set<std::string> SupportedInstruments;
            static std::set<std::string> SupportedDigitalInstruments;
            static std::set<std::string> SupportedViInstruments;
            static bool debugLeakageSureTest;

            int lastExecutedRowNo;
        };

        // ---------------------------------------------------------------------------

        // If you change the namespace on a local copy of this method
        // make sure you change the name inside TMEXECUTIVE_CLASS() below to match.
        SURETEST_CLASS(UTL::SureTest::Leakage);

        bool Leakage::debugLeakageSureTest(false);

        std::set<std::string> Leakage::SupportedInstruments {"gx1_digital", "pd3x_digital", "dps1", "dps16", "hdvi", "vi1", "vis16"};
        std::set<std::string> Leakage::SupportedDigitalInstruments {"gx1_digital", "pd3x_digital"};
        std::set<std::string> Leakage::SupportedViInstruments {"dps1", "dps16","hdvi", "vi1", "vis16"};

        // ---------------------------------------------------------------------------

        BoolM Leakage::Initialize()
        {
            if (Leakage::debugLeakageSureTest) std::cout << "Leakage::Initialize() called" << std::endl;

            isSimulator = (! RunTime.ConnectedToTester());
            numExecuteRows = enables.GetSize();
            if (Leakage::debugLeakageSureTest) std::cout << "    enables.GetSize()=" << numExecuteRows << std::endl;
            numPins.resize(numExecuteRows, 0);

            // Resize the output parameter arrays and internal variables
            rowLimitStructValid.resize(numExecuteRows, false);
            rowPresetPatternValid.resize(numExecuteRows, false);
            rowMeasureDelayValid.resize(numExecuteRows, false);
            rowMeasureRangeCache.resize(numExecuteRows, UTL_VOID);
            rowClampMaxCache.resize(numExecuteRows, UTL_VOID);
            rowClampMinCache.resize(numExecuteRows, UTL_VOID);
            rowConnectSequence.resize(numExecuteRows, VI_MAKE_BEFORE_BREAK); // defaults to make break break connection sequence
            rowSimValue.Resize(numExecuteRows, 0.0, SV_CONTENT_LOSE);
            lastExecutedRowNo = -1;

            maxNumPins = 0;
            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                // Cache rowLimitStructValid
                rowLimitStructValid[rowNo] = LimitStructure[rowNo].Valid();
                rowPresetPatternValid[rowNo] = (PresetPattern[rowNo].Length() > 0);
                rowMeasureDelayValid[rowNo] = (MeasureDelay[rowNo].Valid());
                if (Leakage::debugLeakageSureTest) std::cout << "    rowLimitStructValid[" << rowNo << "] = " << rowLimitStructValid[rowNo] << ", rowPresetPatternValid[" << rowNo << "] = " << rowPresetPatternValid[rowNo] << ", rowMeasureDelayValid[" << rowNo << "] = " << rowMeasureDelayValid[rowNo] << std::endl;
                // Cache numPins
                if (Pins[rowNo].ValidGroup()) {
                    int rowNumPins = Pins[rowNo].GetNumPins();
                    numPins[rowNo] = rowNumPins;
                    if (maxNumPins < rowNumPins) {
                        maxNumPins = rowNumPins;
                    }

                    if (!SureTestHelpers::CheckSupportedInstruments(Pins[rowNo],SupportedDigitalInstruments)) {
                        rowConnectSequence[rowNo] = VI_NO_BREAK;
                    }
                }
                else {
                    numPins[rowNo] = 0;
                }
                if (Leakage::debugLeakageSureTest) std::cout << "    numPins[" << rowNo << "] = " << numPins[rowNo] << ", rowConnectSequence[" << rowNo << "] = " << rowConnectSequence[rowNo] << std::endl;
                // Identify the measure range to use
                // if MeasureRange is given, always use it, else compute it from the LimitStruct
                LimitStruct rowLimitStruct = (rowLimitStructValid[rowNo]) ? LimitStruct(LimitStructure[rowNo]) : UTL_VOID;
                rowMeasureRangeCache[rowNo] = SureTestHelpers::ChooseMeasureRange(Pins[rowNo], VI_MEASURE_I, MeasureRange[rowNo], FloatS(UTL_VOID), rowLimitStruct);
                if (Leakage::debugLeakageSureTest) std::cout << "    rowMeasureRangeCache[" << rowNo << "] = " << rowMeasureRangeCache[rowNo] << std::endl;
                SureTestHelpers::ChooseClampRange(Pins[rowNo], VIForceTypeS(VI_FORCE_V), MeasureRange[rowNo], MaxAllowedCurrent[rowNo], rowLimitStruct, rowClampMaxCache[rowNo], rowClampMinCache[rowNo]);
                if (Leakage::debugLeakageSureTest) std::cout << "    rowClampMaxCache[" << rowNo << "] = " << rowClampMaxCache[rowNo] << ", rowClampMinCache[" << rowNo << "] = " << rowClampMinCache[rowNo] << std::endl;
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
                if (Leakage::debugLeakageSureTest) std::cout << "    rowSimValue[" << rowNo << "] = " << rowSimValue[rowNo] << std::endl;
            }
            return true;
        }

        // ---------------------------------------------------------------------------

        TMResultM Leakage::DoExecute(ArrayOfBasicVar &lValueArray)
        {
            static std::vector<std::string> profileComment;
            if (Leakage::debugLeakageSureTest) std::cout << "Leakage::DoExecute() called" << std::endl;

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

            return  TM_NOTEST;
        }

        // ---------------------------------------------------------------------------

        TMResultM Leakage::DoExecuteRow(ArrayOfBasicVar &lValueArray, int rowNo, bool run_time_characterization)
        {
            if (Leakage::debugLeakageSureTest) std::cout << "Leakage::DoExecut::DoExecuteRow() called." <<" RowNo = "<< rowNo <<std::endl;
            TMResultM row_result  = TM_NOTEST;
            // static UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();

            // Actual execution needs coding here
            // Step 0: Create/initialize the return value
            const PinML &rowPins(Pins[rowNo]);
            const int rowNumPins = numPins[rowNo];
            FloatM1D lValue(rowNumPins, std::numeric_limits<double>::quiet_NaN());

            // Step 1: Run PresetPattern (if provided)
            if (rowPresetPatternValid[rowNo]) {
                DIGITAL.ExecutePattern(PresetPattern[rowNo]);
            }

            // Step 2: Identify the measure range to use (from cache, filled during Initialize())
            FloatS rowClampMax = rowClampMaxCache[rowNo];
            FloatS rowClampMin = rowClampMinCache[rowNo];
            FloatS rowMIRangeS = rowMeasureRangeCache[rowNo];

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

            if (use_vi_api) {
                if (Leakage::debugLeakageSureTest) std::cout << "Leakage: Using VI API" << std::endl;

                // Step 3: Connect the which are not already connected
                if (rowConnectSequence[rowNo] == VI_MAKE_BEFORE_BREAK) {
                    // Connect the PPMU:
                    // TODO: Need to skip the connection of pins which are already connected
                    // TODO: What mode to use for connection (Local or Remote)
                    VI.Connect(rowPins, VIConnectPathM1D(rowNumPins, VI_TO_DUT), VIConnectModeM1D(rowNumPins, VI_MODE_LOCAL));
                    // TODO: Need to confirm, whether we wait for VI connect settling time, before disconnecting DIGITAL?
                    // // Wait for the queued delays
                    // DelayMan->WaitForSystem();
                    // Disconnect the digital:
                    DIGITAL.Disconnect(rowPins, DIGITAL_DCL_TO_DUT, false);
                }

                // Step 3a: Setup force side
                // Syntax: BoolM1D VI.Force (const PinML& Pins, const VIForceTypeS& ForceType, const FloatM1D& ForceValue, const FloatM1D& ForceRange, const FloatM1D& clamp);
                VI.Force(rowPins, VI_FORCE_V, ForceVoltage[rowNo], ForceVoltage[rowNo], rowClampMax);

                // Step 3b: Setup measure side
                FloatM1D rowMIRangeM1D(rowNumPins, (double) rowMIRangeS);
                UnsignedM1D rowAverageCountM1D(rowNumPins, 1);
                UnsignedM1D rowSamplesCountM1D(rowNumPins, (unsigned) (NumAverages[rowNo]));
                VI.SetMeasureIRange(rowPins, rowMIRangeM1D);
                VI.SetSamplesAverageCount(rowPins, rowAverageCountM1D);
                VI.SetMeasureSamples(rowPins, rowSamplesCountM1D);

                // Step 3c: Optionally assert user defined measure delay, before making measurement.
                if (rowMeasureDelayValid[rowNo]) {
                    TIME.Wait(MeasureDelay[rowNo]);
                }

                // Step 4a: Perform the measurement
                FloatM1D simValueM1D(UTL_VOID);
                if (isSimulator) {
                    simValueM1D = FloatM1D(rowNumPins, rowSimValue[rowNo]);
                }
                VI.MeasureIAverage(rowPins, lValue, simValueM1D);
                lValue.SetUnits("A");

                // Step 4.2: Send the results to output Values
                if (Leakage::debugLeakageSureTest) std::cout << ".... lValue: " << lValue << std::endl;
                lValueArray[rowNo] = lValue;
                if (!run_time_characterization) {
                    SetRowValue(rowNo, lValue);
                }

                // Step 5: Perform the Datalog/Result processing
                if (rowLimitStructValid[rowNo]) {
                    LimitStruct rowLimitStruct(LimitStructure[rowNo]);
                    // Datalog/Result processing
                    row_result = (rowLimitStruct.GetIncrement() == INC_BY_LIMITSTRUCT) ? DLOG.ArrayLS(rowPins, lValue, rowLimitStruct, !run_time_characterization) : DLOG.ValueLS(rowPins, lValue, rowLimitStruct, !run_time_characterization);
                    if (!run_time_characterization) {
                        SetRowResult(rowNo, row_result);
                    }
                }

                // Step 6: Disconnect the pins, which were connected earlier (TODO: Need to skip the disconnection of pins which were already connected)
                if (rowConnectSequence[rowNo] == VI_MAKE_BEFORE_BREAK) {
                    // Connect the digital:
                    DIGITAL.Connect(rowPins, DIGITAL_DCL_TO_DUT);
                    // TODO: Need to confirm, whether we wait for DIGITAL connect settling time, before disconnecting VI?
                    // // Wait for the queued delays
                    // DelayMan->WaitForSystem();
                    // disconnect the PPMU:
                    VI.Disconnect(rowPins);
                }
            }
            else {
                if (Leakage::debugLeakageSureTest) std::cout << "Leakage: Using setup/measure DCTest API" << std::endl;

                // Step 3: Setup for measurement
                if (rowLimitStructValid[rowNo]) {
                    LimitStruct rowLimitStruct(LimitStructure[rowNo]);
                    DCTEST.Setup(rowPins, VIForceTypeS(VI_FORCE_V), FloatM(ForceVoltage[rowNo]), FloatM(ForceVoltage[rowNo]), VIMeasureTypeS(VI_MEASURE_I), FloatM(rowMIRangeS), FloatM(rowClampMax), FloatM(rowClampMin), rowLimitStruct.GetHighLimit().GetFloatM().GetScalarValue(), rowLimitStruct.GetHighLimit().GetFloatM().GetScalarValue());
                }
                else {
                    DCTEST.Setup(rowPins, VIForceTypeS(VI_FORCE_V), FloatM(ForceVoltage[rowNo]), FloatM(ForceVoltage[rowNo]), VIMeasureTypeS(VI_MEASURE_I), FloatM(rowMIRangeS), FloatM(rowClampMax), FloatM(rowClampMin));
                }

                // Step 4: Perform the measurement
                DCTEST.Measure(rowPins, MeasureMethodS(MEASURE_PARALLEL), OptimizationMethodS(OPTIMIZE_FOR_SPEED), VIConnectSequenceS(rowConnectSequence[rowNo]), MeasureDelay[rowNo], UTL_VOID, UnsignedM((unsigned) NumAverages[rowNo]), lValue, rowSimValue[rowNo]);

                // Step 4.2: Send the results to output Values
                if (Leakage::debugLeakageSureTest) std::cout << ".... lValue: " << lValue << std::endl;
                lValueArray[rowNo] = lValue;
                if (!run_time_characterization) {
                    SetRowValue(rowNo, lValue);
                }

                // Step 5: Perform the Datalog/Result processing
                if (rowLimitStructValid[rowNo]) {
                    LimitStruct rowLimitStruct(LimitStructure[rowNo]);
                    // Datalog/Result processing
                    row_result = (rowLimitStruct.GetIncrement() == INC_BY_LIMITSTRUCT) ? DLOG.ArrayLS(rowPins, lValue, rowLimitStruct, !run_time_characterization) : DLOG.ValueLS(rowPins, lValue, rowLimitStruct, !run_time_characterization);
                    if (!run_time_characterization) {
                        SetRowResult(rowNo, row_result);
                    }
                }
            }

            if (IsDebugTraceEnabled()) {
                int tabWidth = 4;
                FloatS zeroTime(0);
                zeroTime.SetUnits("s");
                rowClampMin.SetUnits("A");
                rowClampMax.SetUnits("A");
                rowMIRangeS.SetUnits("A");
                std::ostringstream s;
                s << std::left << SureTestHelpers::GetTag(rowNo, "Pins") + ": ";
                s << "Executing on Pins: " << "\"" << SureTestHelpers::GetParameter(rowNo, "Pins") << "\"" << ", Comment: " << (comments[rowNo] == UTL_VOID ? StringS("") : comments[rowNo]) << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using PresetPattern: " << (rowPresetPatternValid[rowNo] ? PresetPattern[rowNo] : StringS("none")) << " (" << SureTestHelpers::GetParameter(rowNo, "PresetPattern") << ")" << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using ForceVoltage: " << ForceVoltage[rowNo] << " (" << SureTestHelpers::GetParameter(rowNo, "ForceVoltage") << ")" << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using Clamps: " << "min = " << rowClampMin << ", max = " << rowClampMax << " (MaxAllowedCurrent: " << SureTestHelpers::GetParameter(rowNo, "MaxAllowedCurrent") << ")" << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using NumAverages: " << NumAverages[rowNo] << " (" << SureTestHelpers::GetParameter(rowNo, "NumAverages") << ")" << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using MeasureRange: " << rowMIRangeS << " (" << SureTestHelpers::GetParameter(rowNo, "MeasureRange") << ")" << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using Delay: " << (MeasureDelay[rowNo] == UTL_VOID ? zeroTime : MeasureDelay[rowNo]) << " (" << SureTestHelpers::GetParameter(rowNo, "Delay") << ")" << std::endl;
                WriteDebugTrace(s.str());
            }

            lastExecutedRowNo = rowNo;
            // AfterBefore execution of any row, call breakpoint
            if (!run_time_characterization) {
                Breakpoint(rowNo);
            }

            return row_result;
        }

        // ---------------------------------------------------------------------------

        void Leakage::Debug(const IntS &rowNo, const BoolS &executeRow)
        {
            StringS footNote = "";
            if (executeRow) {
                DoExecuteRow(values, rowNo, false);
               footNote = "Display of additional debug information is not yet supported";
            }

            if (rowNo != lastExecutedRowNo) {
                Figure("Leakage", "Basic Data").reset().html("Debug information can be displayed only for the most recently executed row");
            }

            if (rowNo == lastExecutedRowNo) {
                SureTestHelpers::DisplayBasicData(Pins[rowNo], rowNo, "Leakage", "Basic Data", footNote, { "ConnectMode", "GateState", "ForceValue", "ForceRange", "ClampMin", "ClampMax", "MeasureRange", "MeasureDelay", "NumAverages", "MeasuredValue" }, MeasureDelay[rowNo], static_cast<const FloatM1D&>(values[rowNo]));
            }
            FlushDataAnalysisTool();
        }

        // ---------------------------------------------------------------------------

        TM_RETURN Leakage::Execute(const BoolS& /* isShmoo */)
        {
            if (Leakage::debugLeakageSureTest) std::cout << "Leakage::Execute() called" << std::endl;
            TMResultM test_result = TM_NOTEST;

            if (RunTime.ResetPressed()) {
                return TM_HAS_RESULT;
            }

            // Step 0: Get pattern setup again in case it was deleted/changed since ParamCheck/Initialize ran last time
            pattern_setup = RunTime.GetActivePatternSetup();

            // Step 1: Reset the output parameters at start of execute
            results.Resize(numExecuteRows, TM_NOTEST, SV_CONTENT_LOSE);
            values.Resize(numExecuteRows, UTL_VOID, SV_CONTENT_LOSE);

            // RunTime.Breakpoint("AfterSetup", (StringS) FormatBreakpointMessage(RunTime.GetActiveTest().GetName(), "AfterSetup", "Leakage", "", UTL_VOID));

            // Step 2: Do actual execution of SureTest
            run_time_characterization = false;
            test_result = DoExecute(values);

            return TM_HAS_RESULT;
        }

        // ---------------------------------------------------------------------------

        TM_RETURN Leakage::ExecuteRow(const IntS& rowNo, const BoolS& isShmoo)
        {
            DoExecuteRow(values, rowNo, isShmoo);
            return TM_HAS_RESULT;
        }

        // ---------------------------------------------------------------------------

        BoolM Leakage::ParamCheck()
        {
            if (Leakage::debugLeakageSureTest) std::cout << "Leakage::ParamCheck() called" << std::endl;
            lastExecutedRowNo = -1;
            StringS error_message;

            isSimulator = (! RunTime.ConnectedToTester());

            // Validate that atleast a single execute row is present (irrespective of its enable state)
            numExecuteRows = enables.GetSize();
            if (numExecuteRows == 0) {
                error_message = "Leakage: No valid execution rows found.";
                ERR.ReportError(ERR_INVALID_SETUP, error_message, enables, NO_SITES, UTL_VOID);
                return false;
            } // if (numExecuteRows == 0)

            bool check_pattern_setup_valid = true, pattern_setup_valid = true;
            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                // For enable rows validate MeasureRange && LimitStruct given, the MeasureRange outside the limits
                if (IsRowEnabled(rowNo)) {
                    // Validate Pins parameter
                    if (Pins.Valid()) {
                        if (Pins[rowNo].Valid() && (Pins[rowNo].GetNumPins() > 0)) {
                            if (!SureTestHelpers::CheckSupportedInstruments(Pins[rowNo], SupportedInstruments)) {
                                IO.Print(error_message, "Leakage: Unsupported instrument Pins usage detected for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedInstruments));
                                ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                                return false;
                            }
                            else {
                                bool hasDigitalPinType = SureTestHelpers::CheckSupportedInstruments(Pins[rowNo], SupportedDigitalInstruments);
                                bool hasVIPinType      = SureTestHelpers::CheckSupportedInstruments(Pins[rowNo], SupportedViInstruments);
                                if (!hasDigitalPinType && !hasVIPinType) {
                                    IO.Print(error_message, "Leakage: Mix of DIGITAL_PIN type and VI_PIN type detected for Pins of Execute row: %d. All pins must be of the same type.", IntS(rowNo));
                                    ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                                    return false;
                                }
                            }
                        }
                        else {
                            IO.Print(error_message, "Leakage: Pins required for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedInstruments));
                            ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                            return false;
                        }
                    }

                    // Validate PresetPattern parameter (if given)
                    if (PresetPattern.Valid()) {
                        if (PresetPattern[rowNo].Valid()) {
                            // One time check to validate PatternSetup (if any PresetPattern is defined)
                            if (check_pattern_setup_valid) {
                                check_pattern_setup_valid = false;
                                // Make sure there's a valid PatternSetup
                                pattern_setup = RunTime.GetActivePatternSetup();
                                if (!pattern_setup.Valid()) {
                                    pattern_setup_valid = false;
                                    IO.Print(error_message, "Leakage: PatternSetup is not valid. To execute PresetPattern for Execute row: %d, a valid PatternSetup object is required.", IntS(rowNo));
                                    ERR.ReportError(ERR_INVALID_OBJECT, error_message, PresetPattern, rowNo, NO_SITES, UTL_VOID);
                                    return false;
                                }
                            }
                            if (pattern_setup_valid) {
                                // call driver to do checks on pattern
                                DIGITAL.ExecutePattern(PresetPattern[rowNo]);
                            }
                        }
                    }

                    // Validate ForceVoltage parameter
                    if (ForceVoltage.Valid()) {
                        if (!ForceVoltage[rowNo].Valid()) {
                            IO.Print(error_message, "Leakage: Invalid ForceVoltage detected for Execute row: %d. ForceVoltage of type Volts (V) is required.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ForceVoltage, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        else if (ForceVoltage[rowNo].GetUnits() != "V") {
                            IO.Print(error_message, "Leakage: Invalid ForceVoltage type detected for Execute row: %d. ForceVoltage must be of type Volts (V).", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ForceVoltage, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                    }

                    // Validate MaxAllowedCurrent parameter
                    if (MaxAllowedCurrent.Valid()) {
                        if (!MaxAllowedCurrent[rowNo].Valid()) {
                            IO.Print(error_message, "Leakage: Invalid MaxAllowedCurrent detected for Execute row: %d. MaxAllowedCurrent of type Ampere (A) is required.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MaxAllowedCurrent, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        else if (MaxAllowedCurrent[rowNo].GetUnits() != "A") {
                            IO.Print(error_message, "Leakage: Invalid MaxAllowedCurrent type detected for Execute row: %d. MaxAllowedCurrent must be of type Ampere (A).", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MaxAllowedCurrent, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                    }

                    // Validate NumAverages parameter
                    if (NumAverages.Valid()) {
                        if ((NumAverages[rowNo] == UTL_VOID) || (NumAverages[rowNo] < 1)) {
                            IO.Print(error_message, "Leakage: NumAverages is not specified or is empty for Execute row: %d. A valid NumAverages (>= 1) is required.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, NumAverages, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        // Check for parameter/validation error by physical driver
                        VI.SetMeasureSamples(Pins[rowNo], (unsigned)NumAverages[rowNo]);
                    }

                    // Validate MeasureRange parameter (if given)
                    if (MeasureRange.Valid()) {
                        if (MeasureRange[rowNo] != UTL_VOID) {
                            if (MeasureRange[rowNo].GetUnits() != "A") {
                                IO.Print(error_message, "Leakage: Invalid MeasureRange type detected for Execute row: %d. MeasureRange must be of type Ampere (A).", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureRange, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            // Check for parameter/validation error by physical driver
                            VI.SetMeasureIRange(Pins[rowNo], MeasureRange[rowNo]);
                        }
                    }

                    // Validate Measure Delay parameter (if given)
                    if (MeasureDelay.Valid()) {
                        if (MeasureDelay[rowNo] != UTL_VOID) {
                            if (MeasureDelay[rowNo].GetUnits() != "s") {
                                IO.Print(error_message, "Leakage: Invalid Delay type detected for Execute row: %d. Delay must be of type Seconds (s).", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureDelay, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            if (MeasureDelay[rowNo] < 0) {
                                IO.Print(error_message, "Leakage: Invalid Delay detected for Execute row: %d. A valid Delay (>= 0s) is required.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureDelay, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            // Check for parameter/validation error by physical driver
                            // TIME.Wait(MeasureDelay[rowNo]);
                        }
                    }

                    // Validate LimitStruct (if given)
                    if (LimitStructure.Valid()) {
                        if (LimitStructure[rowNo] != UTL_VOID) {
                            LimitStruct limitStruct(LimitStructure[rowNo]);
                            if (!limitStruct.Valid()) {
                                IO.Print(error_message, "Leakage: Invalid LimitStruture detected for Execute row: %d.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LimitStructure, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            if (!SureTestHelpers::CheckUnits(limitStruct.GetUnits(), "A")) {
                                IO.Print(error_message, "Leakage: Units in LimitStruture must be of type \"A\". Execute row: %d.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LimitStructure, rowNo, NO_SITES, UTL_VOID);
                                return false;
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
        StringS Leakage::DisplayValue(const IntS& rowNo, const StringS &parameter) const
        {
           if (Leakage::debugLeakageSureTest) std::cout << "DisplayValue called for " << parameter << ", ActiveSites: " << ActiveSites << std::endl;


           if (parameter == "Value") {
               const BasicVar & value = const_cast<const ArrayOfBasicVar&>(values)[rowNo];
               return SureTestHelpers::CreateValueDisplay(Pins[rowNo],(value == UTL_VOID) ? static_cast<FloatM1D const&>(UTL_VOID) : static_cast<FloatM1D const&>(value));
           }
           if (parameter == "Result") {
               return SureTestHelpers::CreateValueDisplay(const_cast<ArrayOfEnumM<UTL::TM_RESULT> const&>(results)[rowNo]);
           }
           // return empty if no specific display required
           return StringS();
        }

        // ---------------------------------------------------------------------------

        Leakage::Leakage() :
            run_time_characterization(false), isSimulator(false), numPins(), maxNumPins(0), numExecuteRows(0), pattern_setup(),
            Pins(), PresetPattern(), ForceVoltage(), MaxAllowedCurrent(), MeasureDelay(), MeasureRange(), LimitStructure(), lastExecutedRowNo(-1)
        {
            Leakage::debugLeakageSureTest = (getenv("DEBUG_SURE_TEST_LEAKAGE") != NULL);
            use_vi_api = (getenv("DEBUG_SURE_TEST_LEAKAGE_USE_VI_API") != NULL);
            if (Leakage::debugLeakageSureTest) {
                std::cout << ">>>>>>>>>>>>>>>>> Leakage::Leakage() called <<<<<<<<<<<<" << std::endl;
                if (use_vi_api) std::cout << "    Leakage: Using VI APIs" << std::endl;
                else std::cout << "    Leakage: Using DCTest APIs" << std::endl;
            }

            // Inherited parameters, "tooltip", "description" update (as required)
            SetParameterAttribute("Value", "description", "Value - The return value of the measurement of the floating-point type (with units set to 'A') for the executed row; otherwise set to UTL_VOID.");

            StringS text_field;

            AddInputParameter(Pins, "Pins");
            text_field = "Pins to be tested for the leakage measurement";
            SetParameterAttribute("Pins", "tooltip", text_field);
            text_field = "Pins - A required PinML expression that specifies the list of pins to be tested for the leakage measurement.";
            SetParameterAttribute("Pins", "description", text_field);

            AddInputParameter(PresetPattern, "PresetPattern");
            text_field = "Preset Pattern or PatternBurst to run prior to the leakage measurement";
            SetParameterAttribute("PresetPattern", "tooltip", text_field);
            text_field = "PresetPattern - An optional field of single site string expression specifying the preset Pattern or PatternBurst to be executed prior to the leakage measurement.";
            SetParameterAttribute("PresetPattern", "description", text_field);
            SetParameterAttribute("PresetPattern","use-finders","Pattern, PatternBurst" );

            AddInputParameter(ForceVoltage, "ForceVoltage");
            text_field = "Forced voltage to be applied to pins under test";
            SetParameterAttribute("ForceVoltage", "tooltip", text_field);
            text_field = "ForceVoltage - A required floating point expression of type Volts that specifies the forcing magnitude for the pins under test.";
            SetParameterAttribute("ForceVoltage", "description", text_field);

            AddInputParameter(MaxAllowedCurrent, "MaxAllowedCurrent");
            text_field = "Maximum allowed current limit for the pins under test";
            SetParameterAttribute("MaxAllowedCurrent", "tooltip", text_field);
            text_field = "MaxAllowedCurrent - A required floating point expression of type Ampere that specifies the maximum allowed current limit (clamp) to set for the pins under test.";
            SetParameterAttribute("MaxAllowedCurrent", "description", text_field);

            AddInputParameter(NumAverages, "NumAverages", "1");
            text_field = "Number of measurements to average";
            SetParameterAttribute("NumAverages", "tooltip", text_field);
            text_field = "NumAverages - A single site integer expression for the number of measurements to average.";
            SetParameterAttribute("NumAverages", "description", text_field);

            AddInputParameter(MeasureRange, "MeasureRange");
            text_field = "Measurement range to use for making the measurement";
            SetParameterAttribute("MeasureRange", "tooltip", text_field);
            text_field = "MeasureRange - Optional argument. Provides the measurement range to be used on the corresponding instrument. In case this field is omitted, the measure range will be determined by the min/max limits of the limit structure.";
            SetParameterAttribute("MeasureRange", "description", text_field);

            AddInputParameter(MeasureDelay, "Delay");
            text_field = "Delay applied before the measurement (in seconds)";
            SetParameterAttribute("Delay", "tooltip", text_field);
            text_field = "Delay - An optional floating point expression of type seconds that specifies the user delay to be applied between completion of the force condition and when the measurement is made.";
            SetParameterAttribute("Delay", "description", text_field);

            AddInputParameter(LimitStructure, "LimitStructure");
            SetParameterAttribute("LimitStructure", "restrict-type", "LimitStruct");
            text_field = "LimitStructure - Optional limit structure that defines the measurement test limits";
            SetParameterAttribute("LimitStructure", "tooltip", text_field);
            text_field = "LimitStructure - An optional limit structure which defines the test number, limits, datalog text and fail bin for the pass/fail result of the leakage measurement.";
            SetParameterAttribute("LimitStructure", "description", text_field);

            // initialize class variables
            // run_time_characterization = false;
            // isSimulator = false;
            // numPins.clear();
            // maxNumPins = 0;
            // numExecuteRows = 0;
            SetRowValueType(ArrayOfFloatM1D());
        }
        // ---------------------------------------------------------------------------

    }  // namespace SureTest
}  // namespace UTL
