// *************************************************************************************
//  Module      : VoltageMeasureDiff.cpp
//  Description : VoltageMeasureDiff TestIP definition
// *************************************************************************************

//
// Name            variableName    Local/BaseClass Type           I/O  Description
// --------------- --------------- --------------- -------------- ---- ------------------------
// Tag             tags            Base ?          String         I    Unique tag name of execute row
// Enable          enables         Base SureTest   Bool           I    Enable/Disable control of execute row
// Debug           ?               ?               ?              ?    Debug column for debug break pointing
// Pins            Pins            Local           Pin Expression I    The pins to be measured.
// ReferencePins   ReferencePins   Local           Pin Expression I    The pins measure is relative to
// NumAverages     NumAverages     Local           Expression     I    A single site integer expression for the number of measurements to average
// MeasureRange    MeasureRange    Local           Expression     I    Optional argument. Provides the measurement range to be used on the corresponding instrument. In case this field is omitted, the measure range will be determined by the min / max limits of the limit structure. 
// Delay           Delay           Local           Expression     I    Optional argument. Provides the user delay forced after completion of the instrument setup, before making the measurement. If omitted, no delay will be asserted.
// Value           values          Base SureTest   Expression     O    The resultant measurement value.
// Limit Structure LimitStructure  Local           LimitStruct    I    Optional argument. It provides the following: 1) the test limits for the "Result" output argument, 2) in case the MeasureRange field is omitted, it will provide the measure range of the instrument based on the min / max limits of the limit structure.
// Result          results         Base SureTest   TMResultM      O    Result of the test when limit structure is used; otherwise, the result output will be set to TM_NOTEST.
// Comments        comments        Base SureTest   String         I    User comments
//
// *************************************************************************************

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

        class VoltageMeasureDiff : public SureTestFamily
        {
        public:
            VoltageMeasureDiff();
            virtual ~VoltageMeasureDiff() { /* Intentionally left blank */ }

            TM_RETURN Execute(const BoolS& isShmoo) override;
            TM_RETURN ExecuteRow(const IntS& rowNo, const BoolS& isShmoo) override;
            BoolM     ParamCheck() override;
            BoolM     Initialize() override;
            StringS   DisplayValue(const IntS& rowNo, const StringS &parameter) const override;
            void      Debug(const IntS& rowNo, const BoolS&  executeRow) override;

        protected:
            // A required PinML expression that specifies the power supply pins to be measured.
            ArrayOfPinML                     Pins;
            // A required PinML expression that specifies the power supply pins to be measured.
            ArrayOfPinML                     ReferencePins;
            // A single site integer expression for the number of measurements to average.
            ArrayOfIntS                      NumAverages;
            // Required argument. Provides the measurement range to be used on the corresponding instrument.
            // In the initial release this is required because although the difference between the two sets of pins being measured may be small, with corresponding small limits, the absolute voltage on the pins may be large, so the range cannot be inferred from the test limits.
            ArrayOfFloatS                    MeasureRange;
            // Optional argument. Provides the user delay forced after completion of the instrument setup, before making the measurement.
            // In case this field is omitted, no delay will be asserted.
            ArrayOfFloatS                    Delay;
            // Array of optional limit structures which defines the test number, limits, datalog text and fail bin for the pass/fail result of measurement.
            ArrayOfObjectS                   LimitStructure;

        private:
            // class variables and internal methods
            bool run_time_characterization;
            bool isSimulator;
            std::vector<int> numPins;
            std::vector<int> numRefPins;

            TMResultM DoExecute(ArrayOfBasicVar& measurement);
            TMResultM DoExecuteRow(ArrayOfBasicVar& lValueArray, int rowNo, bool isShmoo);

            int maxNumPins;
            int numExecuteRows;
            std::vector<bool> rowLimitStructValid;
            std::vector<bool> rowMeasureDelayValid;
            std::vector<FloatS> rowMeasureRangeCache;
            FloatM1D rowSimValue;

            static std::set<std::string> SupportedInstruments;
            static bool debugVoltageMeasureDiffSureTest;
            
            FloatM1D measValues;
            FloatM1D refValues;

            int lastExecutedRowNo;
        };

        // ---------------------------------------------------------------------------

        // If you change the namespace on a local copy of this method
        // make sure you change the name inside TMEXECUTIVE_CLASS() below to match.
        SURETEST_CLASS(UTL::SureTest::VoltageMeasureDiff);

        bool VoltageMeasureDiff::debugVoltageMeasureDiffSureTest(false);

        std::set<std::string> VoltageMeasureDiff::SupportedInstruments { "gx1_digital", "dps1", "dps16", "gx1_ppmu", "hdvi", "pd3x", "vi1", "vis16" };

        // ---------------------------------------------------------------------------

        BoolM VoltageMeasureDiff::Initialize()
        {
            if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << "VoltageMeasureDiff::Initialize() called" << std::endl;

            isSimulator = (! RunTime.ConnectedToTester());
            numExecuteRows = enables.GetSize();
            if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << "    enables.GetSize()=" << numExecuteRows << std::endl;
            numPins.resize(numExecuteRows, 0);
            numRefPins.resize(numExecuteRows, 0);

            // Resize the output parameter arrays and internal variables
            rowLimitStructValid.resize(numExecuteRows, false);
            rowMeasureDelayValid.resize(numExecuteRows, false);
            rowMeasureRangeCache.resize(numExecuteRows, UTL_VOID);
            rowSimValue.Resize(numExecuteRows, 0.0, SV_CONTENT_LOSE);
            lastExecutedRowNo  = -1;

            maxNumPins = 0;
            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                // Cache rowLimitStructValid
                rowLimitStructValid[rowNo] = LimitStructure[rowNo].Valid();
                if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << "    rowLimitStructValid[" << rowNo << "] = " << rowLimitStructValid[rowNo] << std::endl;
                rowMeasureDelayValid[rowNo] = Delay[rowNo].Valid();
                if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << "    rowMeasureDelayValid[" << rowNo << "] = " << rowMeasureDelayValid[rowNo] << std::endl;
                // Cache numPins
                if (Pins[rowNo].ValidGroup()) {
                    int rowNumPins = Pins[rowNo].GetNumPins();
                    numPins[rowNo] = rowNumPins;
                    if (maxNumPins < rowNumPins) {
                        maxNumPins = rowNumPins;
                    }
                }
                else {
                    numPins[rowNo] = 0;
                }
                if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << "    numPins[" << rowNo << "] = " << numPins[rowNo] << std::endl;
                if (ReferencePins[rowNo].ValidGroup()) {
                    int rowNumRefPins = ReferencePins[rowNo].GetNumPins();
                    numRefPins[rowNo] = rowNumRefPins;
                }
                else {
                    numRefPins[rowNo] = 0;
                }
                if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << "    numRefPins[" << rowNo << "] = " << numRefPins[rowNo] << std::endl;

                // Identify the measure range to use
                // MeasureRange is mandatory, hence always use it, no need for compute it from the LimitStruct
                // LimitStruct rowLimitStruct = (rowLimitStructValid[rowNo]) ? LimitStruct(LimitStructure[rowNo]) : UTL_VOID;
                rowMeasureRangeCache[rowNo] = SureTestHelpers::ChooseMeasureRange(Pins[rowNo], VI_MEASURE_V, MeasureRange[rowNo], FloatS(UTL_VOID), UTL_VOID);
                if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << "    rowMeasureRangeCache[" << rowNo << "] = " << rowMeasureRangeCache[rowNo] << std::endl;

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
                if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << "    rowSimValue[" << rowNo << "] = " << rowSimValue[rowNo] << std::endl;
            }
            return true;
        }
    
        // ---------------------------------------------------------------------------

        TMResultM VoltageMeasureDiff::DoExecute(ArrayOfBasicVar &lValueArray)
        {
            static std::vector<std::string> profileComment;
            if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << "VoltageMeasureDiff::DoExecute() called" << std::endl;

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

        // ---------------------------------------------------------------------------

        TMResultM VoltageMeasureDiff::DoExecuteRow(ArrayOfBasicVar &lValueArray, int rowNo, bool run_time_characterization)
        {
            if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << "VoltageMeasureDiff::DoExecuteRow() called." << " RowNo = " << rowNo << std::endl;

            // Step 1: Create/initialize the return value
            const PinML &MeasPins(Pins[rowNo]);
            const PinML &RefPins(ReferencePins[rowNo]);
            const int rowNumMeasPins = numPins[rowNo];
            const int rowNumRefPins = numRefPins[rowNo];

            measValues.Resize(rowNumMeasPins, 0, SV_CONTENT_LOSE);
            refValues.Resize(rowNumRefPins, 0, SV_CONTENT_LOSE);

            // Step 3: Identify the measure range to use
            FloatS measureRange = rowMeasureRangeCache[rowNo];

            // Step 4: Setup VM mode connection for disconnected pins
            SureTestHelpers::AutoConnectToVM(RefPins, measureRange);
            SureTestHelpers::AutoConnectToVM(MeasPins, measureRange);

            // Step 5: Perform the setup for measure voltage
            VI.SetMeasureVRange(MeasPins, UnsignedM1D(rowNumMeasPins, measureRange));
            VI.SetMeasureVRange(RefPins, UnsignedM1D(rowNumRefPins, measureRange));
            VI.SetSamplesAverageCount(MeasPins, UnsignedM1D(rowNumMeasPins, 1));
            VI.SetSamplesAverageCount(RefPins, UnsignedM1D(rowNumRefPins, 1));
            VI.SetMeasureSamples(MeasPins, UnsignedM1D(rowNumMeasPins, (unsigned) (NumAverages[rowNo])));
            VI.SetMeasureSamples(RefPins, UnsignedM1D(rowNumRefPins, (unsigned) (NumAverages[rowNo])));

            // Step 6: Optionally assert user defined measure delay, before making measurement.
            if (Delay[rowNo] != UTL_VOID) {
                TIME.Wait(Delay[rowNo]);
            }

            // Step 7: Perform the measurement
            VI.MeasureVAverage(MeasPins, measValues, FloatM1D(rowNumMeasPins, rowSimValue[rowNo]));
            VI.MeasureVAverage(RefPins, refValues, FloatM1D(rowNumRefPins, 0));
            
            // Step 8: Disconnect the VM mode pins
            SureTestHelpers::AutoDisconnectFomVM(MeasPins);
            SureTestHelpers::AutoDisconnectFomVM(RefPins);

            // Step 9: Compute the differential measurement
            FloatM1D lValue;
            if (rowNumRefPins == 1) lValue = measValues - refValues[0];
            else lValue = measValues - refValues;
            lValue.SetUnits("V");

            // Step 10: Send the results to output Values
            lValueArray[rowNo] = lValue;
            // Send the results to output Values
            if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << ".... lValue: " << lValue << std::endl;
            if (!run_time_characterization) {
                SetRowValue(rowNo, lValue);
            }

            // Step 11: Perform the Datalog/Result processing
            TMResultM row_result = TM_NOTEST;
            if (rowLimitStructValid[rowNo]) {
                // Get the limit structure
                LimitStruct rowLimitStruct(LimitStructure[rowNo]);
                // Datalog/Result processing
                row_result = (rowLimitStruct.GetIncrement() == INC_BY_LIMITSTRUCT) ? DLOG.ArrayLS(MeasPins, lValue, rowLimitStruct, !run_time_characterization) : DLOG.ValueLS(MeasPins, lValue, rowLimitStruct, !run_time_characterization);
                if (!run_time_characterization) {
                    SetRowResult(rowNo, row_result);
                }
            }

            if (IsDebugTraceEnabled()) {
                int tabWidth = 4;
                FloatS zeroTime(0);
                zeroTime.SetUnits("s");
                measureRange.SetUnits("V");
                std::ostringstream s;
                s << std::left << SureTestHelpers::GetTag(rowNo, "Pins") + ": ";
                s << "Executing on Pins: " << "\"" << SureTestHelpers::GetParameter(rowNo, "Pins") << "\"" << ", Comment: " << (comments[rowNo] == UTL_VOID ? StringS("") : comments[rowNo]) << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using NumAverages: " << NumAverages[rowNo] << " (" << SureTestHelpers::GetParameter(rowNo, "NumAverages") << ")" << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using MeasureRange: " << measureRange <<" (" << SureTestHelpers::GetParameter(rowNo, "MeasureRange") << ")" << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using Delay: " << (Delay[rowNo] == UTL_VOID ? zeroTime : Delay[rowNo]) << " (" << SureTestHelpers::GetParameter(rowNo, "Delay") << ")" << std::endl;
                WriteDebugTrace(s.str());
            }

            lastExecutedRowNo = rowNo;
            // After execution of any row, call breakpoint
            if (!run_time_characterization) {
                Breakpoint(rowNo);
            }

            return row_result;
        }

        // ---------------------------------------------------------------------------

        void VoltageMeasureDiff::Debug(const IntS &rowNo, const BoolS &executeRow)
        {
            // Pending, TODO : Need to include both Pins and ReferencePins
            StringS footNote = "";
            if (executeRow) {
                DoExecuteRow(values, rowNo, false);
                for (int pinNo = 0; pinNo < Pins[rowNo].GetNumPins(); ++pinNo) {
                    PinM pin = Pins[rowNo][pinNo];
                    footNote = StringS("Sampled Measured Value Plot is not supported for pins ") + "\"" + SureTestHelpers::GetParameter(rowNo, "Pins") + "\"";
                }
            }
//           else footNote = "To display Sampled Measured Value Plot use \"Debug and Execute Row\"";

            if (rowNo != lastExecutedRowNo) {
                Figure("VoltageMeasureDiff", "Basic Data").reset().html("Debug information can be displayed only for the most recently executed row");
                Figure("VoltageMeasureDiff", "Sampled Measured Value Plot").reset();
            }

            if (rowNo == lastExecutedRowNo) {
                SureTestHelpers::DisplayBasicData(Pins[rowNo], ReferencePins[rowNo], rowNo, "VoltageMeasureDiff", "Basic Data", footNote, { "ConnectMode", "GateState", "ForceValue", "ForceRange", "ClampMin", "ClampMax", "MeasureRange", "MeasureDelay", "NumAverages", "MeasuredValue" }, Delay[rowNo], measValues, refValues);
            }

            if (executeRow) {
                SureTestHelpers::DisplaySamplesPlot(Pins[rowNo], rowNo, "VoltageMeasureDiff", "Sampled Measured Value Plot", VI_MEASURE_V, MeasureRange[rowNo], NumAverages[rowNo], Delay[rowNo], static_cast<const FloatM1D&>(values[rowNo]), LimitStruct(LimitStructure[rowNo]));
            }
            else {
                Figure("VoltageMeasureDiff", "Sampled Measured Value Plot").reset();
            }

            FlushDataAnalysisTool();
        }

        // ---------------------------------------------------------------------------

        TM_RETURN VoltageMeasureDiff::Execute(const BoolS& /* isShmoo */)
        {
            if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << "VoltageMeasureDiff::Execute() called" << std::endl;
            TMResultM test_result = TM_NOTEST;

            if (RunTime.ResetPressed()) {
                return TM_HAS_RESULT;
            }

            // Step 1: Reset the output parameters at start of execute
            results.Resize(numExecuteRows, TM_NOTEST, SV_CONTENT_LOSE);
            values.Resize(numExecuteRows, UTL_VOID, SV_CONTENT_LOSE);

            // RunTime.Breakpoint("AfterSetup", (StringS) FormatBreakpointMessage(RunTime.GetActiveTest().GetName(), "AfterSetup", "VoltageMeasureDiff", "", UTL_VOID));

            // Step 2: Do actual execution of SureTest
            run_time_characterization = false;
            test_result = DoExecute(values);

            return TM_HAS_RESULT;
        }

        // ---------------------------------------------------------------------------

        TM_RETURN VoltageMeasureDiff::ExecuteRow(const IntS& rowNo, const BoolS& isShmoo)
        {
            DoExecuteRow(values, rowNo, isShmoo);
            return TM_HAS_RESULT;
        }

        // ---------------------------------------------------------------------------

        BoolM VoltageMeasureDiff::ParamCheck()
        {
            if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << "VoltageMeasureDiff::ParamCheck() called" << std::endl;
            lastExecutedRowNo = -1;
            StringS error_message;

            isSimulator = (! RunTime.ConnectedToTester());
            // Validate that atleast a single execute row is present (irrespective of its enable state)
            numExecuteRows = enables.GetSize();
            if (numExecuteRows == 0) {
                error_message = "VoltageMeasureDiff: No valid execution rows found.";
                ERR.ReportError(ERR_INVALID_SETUP, error_message, enables, NO_SITES, UTL_VOID);
                return false;
            } // if (numExecuteRows == 0)

            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                // For enable rows validate MeasureRange && LimitStruct given, the MeasureRange outside the limits
                if (IsRowEnabled(rowNo)) {
                    // Validate Pins parameter
                    if (Pins.Valid()) {
                        if (Pins[rowNo].Valid() && (Pins[rowNo].GetNumPins() > 0)) {
                            if (!SureTestHelpers::CheckSupportedInstruments(Pins[rowNo], SupportedInstruments)) {
                                IO.Print(error_message, "VoltageMeasureDiff: Unsupported instrument Pins usage detected for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedInstruments));
                                ERR.ReportError(ERR_INVALID_PIN, error_message, Pins,rowNo, NO_SITES, Pins[rowNo]);
                                return false;
                            }
                        }
                        else {
                            IO.Print(error_message, "VoltageMeasureDiff: Pins required for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedInstruments));
                            ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                            return false;
                        }
                    }

                    if (ReferencePins.Valid()) {
                        if (ReferencePins[rowNo].Valid() && (ReferencePins[rowNo].GetNumPins() > 0)) {
                            if (!SureTestHelpers::CheckSupportedInstruments(ReferencePins[rowNo], SupportedInstruments)) {
                                IO.Print(error_message, "VoltageMeasureDiff: Unsupported instrument ReferencePins usage detected for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedInstruments));
                                ERR.ReportError(ERR_INVALID_PIN, error_message, ReferencePins,rowNo, NO_SITES, ReferencePins[rowNo]);
                                return false;
                            }
                        }
                        else {
                            IO.Print(error_message, "VoltageMeasureDiff: ReferencePins required for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedInstruments));
                            ERR.ReportError(ERR_INVALID_PIN, error_message, ReferencePins, rowNo, NO_SITES, ReferencePins[rowNo]);
                            return false;
                        }
                    }

                    if (ReferencePins[rowNo].GetNumPins() > 1)
                    {
                        if (Pins[rowNo].GetNumPins() != ReferencePins[rowNo].GetNumPins())
                        {
                            IO.Print(error_message, "VoltageMeasureDiff: RefernecePin(s) must be either a single pin or number of pins must match the number of Pins", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PIN, error_message, ReferencePins, rowNo, NO_SITES, ReferencePins[rowNo]);
                            return false;
                        }
                    }

                    // Validate NumAverages parameter
                    if (NumAverages.Valid()) {
                        if ((NumAverages[rowNo] == UTL_VOID) || (NumAverages[rowNo] < 1)) {
                            IO.Print(error_message, "VoltageMeasureDiff: NumAverages is not specified or is empty for Execute row: %d. A valid NumAverages (>= 1) is required.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, NumAverages, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        // Check for parameter/validation error by physical driver
                        VI.SetMeasureSamples(Pins[rowNo], (unsigned)NumAverages[rowNo]);
                        VI.SetMeasureSamples(ReferencePins[rowNo], (unsigned)NumAverages[rowNo]);
                    }

                    // Validate MeasureRange parameter (if given)
                    if (MeasureRange.Valid()) {
                        if (MeasureRange[rowNo] == UTL_VOID) {
                            IO.Print(error_message, "VoltageMeasureDiff: Valid MeasureRange is required for measurement. Missing or Invalid MeasureRange detected for Execute row: %d.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureRange, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        if (MeasureRange[rowNo].GetUnits() != "V") {
                            IO.Print(error_message, "VoltageMeasureDiff: Invalid MeasureRange type detected for Execute row: %d. MeasureRange must be of type Voltage (V).", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureRange, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        // Check for parameter/validation error by physical driver
                        VI.SetMeasureVRange(Pins[rowNo], MeasureRange[rowNo]);
                        VI.SetMeasureVRange(ReferencePins[rowNo], MeasureRange[rowNo]);
                    }

                    // Validate Measure Delay parameter (if given)
                    if (Delay.Valid()) {
                        if (Delay[rowNo] != UTL_VOID) {
                            if (Delay[rowNo].GetUnits() != "s") {
                                IO.Print(error_message, "VoltageMeasureDiff: Invalid Delay type detected for Execute row: %d. Delay must be of type Seconds (s).", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Delay, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            if (Delay[rowNo] < 0) {
                                IO.Print(error_message, "VoltageMeasureDiff: Invalid Delay detected for Execute row: %d. A valid Delay (>= 0s) is required.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Delay, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }
                    }

                    // Validate LimitStruct (if given)
                    if (LimitStructure.Valid()) {
                        if (LimitStructure[rowNo] != UTL_VOID) {
                            LimitStruct limitStruct(LimitStructure[rowNo]);
                            if (!limitStruct.Valid()) {
                                IO.Print(error_message, "VoltageMeasureDiff: Invalid LimitStruture detected for Execute row: %d.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LimitStructure, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            if (!SureTestHelpers::CheckUnits(limitStruct.GetUnits(), "V")) {
                                IO.Print(error_message, "VoltageMeasureDiff: Units in LimitStruture must be of type \"V\". Execute row: %d.", IntS(rowNo));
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
        StringS VoltageMeasureDiff::DisplayValue(const IntS& rowNo, const StringS &parameter) const
        {
            if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << "DisplayValue called for " << parameter << ", ActiveSites: " << ActiveSites << std::endl;

            if (parameter == "Value") {
                const BasicVar & value = const_cast<const ArrayOfBasicVar&>(values)[rowNo];
                return SureTestHelpers::CreateValueDisplay(Pins[rowNo],(value == UTL_VOID) ? static_cast<FloatM1D const&>(UTL_VOID) : static_cast<FloatM1D const&>(value));
            }
            if (parameter == "Result") {
                return SureTestHelpers::CreateValueDisplay(const_cast<ArrayOfEnumM<UTL::TM_RESULT> const&>(results)[rowNo]);
            }

            return StringS(); // return empty if no specific display required
        }

        // ---------------------------------------------------------------------------

        VoltageMeasureDiff::VoltageMeasureDiff() :
            run_time_characterization(false), isSimulator(false), numExecuteRows(0), lastExecutedRowNo(-1)
        {
            VoltageMeasureDiff::debugVoltageMeasureDiffSureTest = (getenv("DEBUG_SURE_TEST_VOLTAGE_MEASURE_DIFF") != NULL);
            if (VoltageMeasureDiff::debugVoltageMeasureDiffSureTest) std::cout << ">>>>>>>>>>>>>>>>> VoltageMeasureDiff::VoltageMeasureDiff() called <<<<<<<<<<<<" << std::endl;

            // Inherited parameters, "tooltip", "description" update (as required)
            SetParameterAttribute("Value", "description", "Value - The resultant measurement value of floating-point type (with units as 'A') for the executed row; otherwise set to UTL_VOID.");

            StringS text_field;

            AddInputParameter(Pins, "Pins");
            text_field = "The pins the voltage to be measured";
            SetParameterAttribute("Pins", "tooltip", text_field);
            text_field = "Pins - A required PinML expression that specifies the pins voltage to be measured.";
            SetParameterAttribute("Pins", "description", text_field);

            AddInputParameter(ReferencePins, "ReferencePins");
            text_field = "The pins the voltage to be relative to";
            SetParameterAttribute("ReferencePins", "tooltip", text_field);
            text_field = "ReferencPins - A required PinML expression that specifies reference pins the voltage to be relative to.";
            SetParameterAttribute("Pins", "description", text_field);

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

            AddInputParameter(Delay, "Delay");
            text_field = "Delay applied before the measurement (in seconds)";
            SetParameterAttribute("Delay", "tooltip", text_field);
            text_field = "Delay - An optional floating point expression of type seconds that specifies the user delay forced after the test setup and preset but before the measurement is performed. If omitted, only the default driver delay will be asserted.";
            SetParameterAttribute("Delay", "description", text_field);

            AddInputParameter(LimitStructure, "LimitStructure");
            SetParameterAttribute("LimitStructure", "restrict-type", "LimitStruct");
            text_field = "LimitStructure - Optional limit structure that defines the measurement test limits";
            SetParameterAttribute("LimitStructure", "tooltip", text_field);
            text_field = "LimitStructure - An optional limit structure which defines the test number, limits, datalog text and fail bin ";
            text_field += "for the pass/fail result of the MeasureType timing measurement.";
            SetParameterAttribute("LimitStructure", "description", text_field);

            SetRowValueType(ArrayOfFloatM1D());
        }

    }  // namespace SureTest
}  // namespace UTL
