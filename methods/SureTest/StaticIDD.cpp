// *************************************************************************************
//  Module      : StaticIDD.cpp
//  Description : StaticIDD TestIP definition
// *************************************************************************************

//
// Name            variableName    Local/BaseClass Type           I/O  Description
// --------------- --------------- --------------- -------------- ---- ------------------------
// Tag             tags            Base ?          String         I    Unique tag name of execute row
// Enable          enables         Base SureTest   Bool           I    Enable/Disable control of execute row
// Debug           ?               ?               ?              ?    Debug column for debug break pointing
// Pins            Pins            Local           Pin Expression I    The power supply pins to be measured.
// NumAverages     NumAverages     Local           Expression     I    A single site integer expression for the number of measurements to average
// MeasureRange    MeasureRange    Local           Expression     I    Optional argument. Provides the measurement range to be used on the corresponding instrument. In case this field is omitted, the measure range will be determined by the min / max limits of the limit structure. 
// Delay           MeasureDelays   Local           Expression     I    Optional argument. Provides the user delay forced after completion of the instrument setup, before making the measurement. If omitted, no delay will be asserted.
// Value           values          Base SureTest   Expression     O    The resultant measurement value.
// Limit Structure LimitStructure  Local           LimitStruct    I    Optional argument. It provides the following: 1) the test limits for the "Result" output argument, 2) in case the MeasureRange field is omitted, it will provide the measure range of the instrument based on the min / max limits of the limit structure.
// Result          results         Base SureTest   TMResultM      O    Result of the test when limit structure is used; otherwise, the result output will be set to TM_NOTEST.
// Comments        comments        Base SureTest   String         I    User comments
//
// *************************************************************************************

// Open items:
//     1. Header should say "NumAverages" or "Num Averages" or "Number of averages" or "Number Of Averages" or something else?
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
//        NumAverages (no-change)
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

        class StaticIDD : public SureTestFamily
        {
        public:
            StaticIDD();
            virtual ~StaticIDD() { /* Intentionally left blank */ }

            TM_RETURN Execute(const BoolS& /* isShmoo */) override;
            TM_RETURN ExecuteRow(const IntS& rowNo, const BoolS& isShmoo) override;
            BoolM     ParamCheck() override;
            BoolM     Initialize() override;
            StringS   DisplayValue(const IntS& rowNo, const StringS &parameter) const override;
            void      Debug(const IntS& rowNo, const BoolS&  executeRow) override;

        protected:
            /**
               A required PinML expression that specifies the power supply pins to be measured.
            */
            ArrayOfPinML                     Pins;

            /**
               A single site integer expression for the number of measurements to average.
            */
            ArrayOfIntS                      NumAverages;

            /**
               Optional argument. Provides the measurement range to be used on the corresponding instrument.
               In case this field is omitted, the measure range will be determined by the min / max limits of the limit structure.
            */
            ArrayOfFloatS                    MeasureRange;

            /**
               Optional argument. Provides the user delay forced after completion of the instrument setup, before making the measurement.
               In case this field is omitted, no delay will be asserted.
            */
            ArrayOfFloatS                    MeasureDelays;

            /**
               Array of optional limit structures which defines the test number, limits, datalog text and fail bin for the pass/fail result of measurement.
            */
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
            std::vector<bool> rowLimitStructValid;
            std::vector<FloatS> rowMeasureRangeCache;
            FloatM1D rowSimValue;

            static bool debugStaticIddSureTest;

            static std::set<std::string> SupportedInstruments;

            int lastExecutedRowNo;
        };

        // ---------------------------------------------------------------------------

        // If you change the namespace on a local copy of this method
        // make sure you change the name inside TMEXECUTIVE_CLASS() below to match.
        SURETEST_CLASS(UTL::SureTest::StaticIDD);

        bool StaticIDD::debugStaticIddSureTest(false);

        std::set<std::string> StaticIDD::SupportedInstruments { "gx1_digital", "dps1", "dps16", "gx1_ppmu", "hdvi", "pd3x", "vi1", "vis16" };

        // ---------------------------------------------------------------------------

        BoolM StaticIDD::Initialize()
        {
            if (StaticIDD::debugStaticIddSureTest) std::cout << "StaticIDD::Initialize() called" << std::endl;

            isSimulator = (! RunTime.ConnectedToTester());
            numExecuteRows = enables.GetSize();
            if (StaticIDD::debugStaticIddSureTest) std::cout << "    enables.GetSize()=" << numExecuteRows << std::endl;
            numPins.resize(numExecuteRows, 0);

            // Resize the output parameter arrays and internal variables
            rowLimitStructValid.resize(numExecuteRows, false);
            rowMeasureRangeCache.resize(numExecuteRows, UTL_VOID);
            rowSimValue.Resize(numExecuteRows, 0.0, SV_CONTENT_LOSE);
            lastExecutedRowNo  = -1;

            maxNumPins = 0;
            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                // Cache rowLimitStructValid
                rowLimitStructValid[rowNo] = LimitStructure[rowNo].Valid();
                if (StaticIDD::debugStaticIddSureTest) std::cout << "    rowLimitStructValid[" << rowNo << "] = " << rowLimitStructValid[rowNo] << std::endl;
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
                if (StaticIDD::debugStaticIddSureTest) std::cout << "    numPins[" << rowNo << "] = " << numPins[rowNo] << std::endl;
                // Identify the measure range to use
                // if MeasureRange is given, always use it, else compute it from the LimitStruct
                LimitStruct rowLimitStruct = (rowLimitStructValid[rowNo]) ? LimitStruct(LimitStructure[rowNo]) : UTL_VOID;
                rowMeasureRangeCache[rowNo] = SureTestHelpers::ChooseMeasureRange(Pins[rowNo], VI_MEASURE_I, MeasureRange[rowNo], FloatS(UTL_VOID), rowLimitStruct);
                if (StaticIDD::debugStaticIddSureTest) std::cout << "    rowMeasureRangeCache[" << rowNo << "] = " << rowMeasureRangeCache[rowNo] << std::endl;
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
                if (StaticIDD::debugStaticIddSureTest) std::cout << "    rowSimValue[" << rowNo << "] = " << rowSimValue[rowNo] << std::endl;
            }
            return true;
        }
    
        // ---------------------------------------------------------------------------

        TMResultM StaticIDD::DoExecute(ArrayOfBasicVar &lValueArray)
        {
            static std::vector<std::string> profileComment;
            if (StaticIDD::debugStaticIddSureTest) std::cout << "StaticIDD::StaticIDD::DoExecute() called" << std::endl;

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

        TMResultM StaticIDD::DoExecuteRow(ArrayOfBasicVar &lValueArray, int rowNo, bool run_time_characterization)
        {
            if (StaticIDD::debugStaticIddSureTest) std::cout << "StaticIDD::StaticIDD::DoExecuteRow() called." <<" RowNo = "<< rowNo <<std::endl;

            // Step 1: Create/initialize the return value
            const PinML &rowPins(Pins[rowNo]);
            const int rowNumPins = numPins[rowNo];
            FloatM1D lValue(rowNumPins, std::numeric_limits<double>::quiet_NaN());

            // Step 2: Identify the measure range to use (from cache, filled during Initialize())
            FloatS rowMIRangeS = rowMeasureRangeCache[rowNo];

            // Step 3: Setup the measurement
            FloatM1D rowMIRangeM1D(rowNumPins, (double) rowMIRangeS);
            UnsignedM1D rowAverageCountM1D(rowNumPins, 1);
            UnsignedM1D rowSamplesCountM1D(rowNumPins, (unsigned) (NumAverages[rowNo]));
            VI.SetMeasureIRange(rowPins, rowMIRangeM1D);
            VI.SetSamplesAverageCount(rowPins, rowAverageCountM1D);
            VI.SetMeasureSamples(rowPins, rowSamplesCountM1D);

            // Step 3.2: Optionally assert user defined measure delay, before making measurement.
            FloatS &rowMeasureDelayS(MeasureDelays[rowNo]);
            if (rowMeasureDelayS != UTL_VOID) {
                TIME.Wait(rowMeasureDelayS);
            }

            // Step 4: Perform the measurement
            FloatM1D simValueM1D(UTL_VOID);
            if (isSimulator) {
                simValueM1D = FloatM1D(rowNumPins, rowSimValue[rowNo]);
            }
            VI.MeasureIAverage(rowPins, lValue, simValueM1D);
            lValue.SetUnits("A");

            // Step 4.2: Send the results to output Values
            if (StaticIDD::debugStaticIddSureTest) std::cout << ".... lValue: " << lValue << std::endl;
            lValueArray[rowNo] = lValue;
            if (!run_time_characterization) {
                SetRowValue(rowNo, lValue);
            }

            TMResultM row_result = TM_NOTEST;
            // Step 5: Perform the Datalog/Result processing
            if (rowLimitStructValid[rowNo]) {
                // Get the limit structure
                LimitStruct rowLimitStruct(LimitStructure[rowNo]);
                // Datalog/Result processing
                row_result = (rowLimitStruct.GetIncrement() == INC_BY_LIMITSTRUCT) ? DLOG.ArrayLS(rowPins, lValue, rowLimitStruct, !run_time_characterization) : DLOG.ValueLS(rowPins, lValue, rowLimitStruct, !run_time_characterization);
                if (!run_time_characterization) {
                    SetRowResult(rowNo, row_result);
                }
            }

            if (IsDebugTraceEnabled()) {
                int tabWidth = 4;
                FloatS zeroTime(0);
                zeroTime.SetUnits("s");
                rowMIRangeS.SetUnits("A");
                std::ostringstream s;
                s << std::left << SureTestHelpers::GetTag(rowNo, "Pins") + ": ";
                s << "Executing on Pins: " << "\"" << SureTestHelpers::GetParameter(rowNo, "Pins") << "\"" << ", Comment: " << (comments[rowNo] == UTL_VOID ? StringS("") : comments[rowNo]) << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using NumAverages: " << NumAverages[rowNo] << " (" << SureTestHelpers::GetParameter(rowNo, "NumAverages") << ")" << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using MeasureRange: " << rowMIRangeS << " (" << SureTestHelpers::GetParameter(rowNo, "MeasureRange") << ")" << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using Delay: " << (MeasureDelays[rowNo] == UTL_VOID ? zeroTime : MeasureDelays[rowNo]) << " (" << SureTestHelpers::GetParameter(rowNo, "Delay") << ")" << std::endl;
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

        void StaticIDD::Debug(const IntS &rowNo, const BoolS &executeRow)
        {
            StringS footNote = "";
            if (executeRow) {
                DoExecuteRow(values, rowNo, false);
                for (int pinNo = 0; pinNo < Pins[rowNo].GetNumPins(); ++pinNo) {
                    PinM pin = Pins[rowNo][pinNo];
                    if (strstr((const char*) pin.GetChannelName(*ActiveSites.Begin()), "DP_") != nullptr) {
                        footNote = StringS("Sampled Measured Value Plot is not supported for pins ") + "\"" + SureTestHelpers::GetParameter(rowNo, "Pins") + "\"";
                        break;
                    }
                }
            }
            else footNote = "To display Sampled Measured Value Plot use \"Debug and Execute Row\"";

            if (rowNo != lastExecutedRowNo) {
                Figure("StaticIDD", "Basic Data").reset().html("Debug information can be displayed only for the most recently executed row");
                Figure("StaticIDD", "Sampled Measured Value Plot").reset();
            }

            if (rowNo == lastExecutedRowNo) {
                SureTestHelpers::DisplayBasicData(Pins[rowNo], rowNo, "StaticIDD", "Basic Data", footNote, { "ConnectMode", "GateState", "ForceValue", "ForceRange", "ClampMin", "ClampMax", "MeasureRange", "MeasureDelay", "NumAverages", "MeasuredValue" }, MeasureDelays[rowNo], static_cast<const FloatM1D&>(values[rowNo]));
            }

            if (executeRow) {
                SureTestHelpers::DisplaySamplesPlot(Pins[rowNo], rowNo, "StaticIDD", "Sampled Measured Value Plot", VI_MEASURE_I, MeasureRange[rowNo], NumAverages[rowNo], MeasureDelays[rowNo], static_cast<const FloatM1D&>(values[rowNo]), LimitStruct(LimitStructure[rowNo]));
            }
            else {
                Figure("StaticIDD", "Sampled Measured Value Plot").reset();
            }

            FlushDataAnalysisTool();
        }

        // ---------------------------------------------------------------------------

        TM_RETURN StaticIDD::Execute(const BoolS& /* isShmoo */)
        {
            if (StaticIDD::debugStaticIddSureTest) std::cout << "StaticIDD::Execute() called" << std::endl;
            TMResultM test_result = TM_NOTEST;

            if (RunTime.ResetPressed()) {
                return TM_HAS_RESULT;
            }

            // Step 1: Reset the output parameters at start of execute
            results.Resize(numExecuteRows, TM_NOTEST, SV_CONTENT_LOSE);
            values.Resize(numExecuteRows, UTL_VOID, SV_CONTENT_LOSE);
            
            // Step 2: Do actual execution of SureTest
            run_time_characterization = false;
            test_result = DoExecute(values);

            return TM_HAS_RESULT;
        }

        // ---------------------------------------------------------------------------

        TM_RETURN StaticIDD::ExecuteRow(const IntS& rowNo, const BoolS& isShmoo)
        {
            DoExecuteRow(values, rowNo, isShmoo);
            return TM_HAS_RESULT;
        }


        // ---------------------------------------------------------------------------

        BoolM StaticIDD::ParamCheck()
        {
            if (StaticIDD::debugStaticIddSureTest) std::cout << "StaticIDD::ParamCheck() called" << std::endl;
            lastExecutedRowNo = -1;
            StringS error_message;

            isSimulator = (! RunTime.ConnectedToTester());
            // Validate that atleast a single execute row is present (irrespective of its enable state)
            numExecuteRows = enables.GetSize();
            if (numExecuteRows == 0) {
                error_message = "StaticIDD: No valid execution rows found.";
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
                                IO.Print(error_message, "StaticIDD: Unsupported instrument Pins usage detected for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedInstruments));
                                ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                                return false;
                            }
                        }
                        else {
                            IO.Print(error_message, "StaticIDD: Pins required for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedInstruments));
                            ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                            return false;
                        }
                    }

                    // Validate NumAverages parameter
                    if (NumAverages.Valid()) {
                        if ((NumAverages[rowNo] == UTL_VOID) || (NumAverages[rowNo] < 1)) {
                            IO.Print(error_message, "StaticIDD: NumAverages is not specified or is empty for Execute row: %d. A valid NumAverages (>= 1) is required.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, NumAverages, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                    }

                    // Validate MeasureRange parameter (if given)
                    if (MeasureRange.Valid()) {
                        if (MeasureRange[rowNo] != UTL_VOID) {
                            if (MeasureRange[rowNo].GetUnits() != "A") {
                                IO.Print(error_message, "StaticIDD: Invalid MeasureRange type detected for Execute row: %d. MeasureRange must be of type Ampere (A).", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureRange, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            // Check for parameter/validation error by physical driver
                            VI.SetMeasureIRange(Pins[rowNo], MeasureRange[rowNo]);
                        }
                    }

                    // Validate Measure Delay parameter (if given)
                    if (MeasureDelays.Valid()) {
                        if (MeasureDelays[rowNo] != UTL_VOID) {
                            if (MeasureDelays[rowNo].GetUnits() != "s") {
                                IO.Print(error_message, "StaticIDD: Invalid Delay type detected for Execute row: %d. Delay must be of type Seconds (s).", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureDelays, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            if (MeasureDelays[rowNo] < 0) {
                                IO.Print(error_message, "StaticIDD: Invalid Delay detected for Execute row: %d. A valid Delay (>= 0s) is required.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureDelays, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }
                    }

                    // Validate LimitStruct (if given)
                    if (LimitStructure.Valid()) {
                        if (LimitStructure[rowNo] != UTL_VOID) {
                            LimitStruct limitStruct(LimitStructure[rowNo]);
                            if (!limitStruct.Valid()) {
                                IO.Print(error_message, "StaticIDD: Invalid LimitStruture detected for Execute row: %d.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LimitStructure, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            if (!SureTestHelpers::CheckUnits(limitStruct.GetUnits(), "A")) {
                                IO.Print(error_message, "StaticIDD: Units in LimitStruture must be of type \"A\". Execute row: %d.", IntS(rowNo));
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
        StringS StaticIDD::DisplayValue(const IntS& rowNo, const StringS &parameter) const
        {
            if (StaticIDD::debugStaticIddSureTest) std::cout << "DisplayValue called for " << parameter << ", ActiveSites: " << ActiveSites << std::endl;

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

        StaticIDD::StaticIDD() :
            run_time_characterization(false), isSimulator(false), numPins(), maxNumPins(0), numExecuteRows(0), lastExecutedRowNo(-1)
        {
            StaticIDD::debugStaticIddSureTest = (getenv("DEBUG_SURE_TEST_STATIC_IDD") != NULL);
            if (StaticIDD::debugStaticIddSureTest) std::cout << ">>>>>>>>>>>>>>>>> StaticIDD::StaticIDD() called <<<<<<<<<<<<" << std::endl;

            // Inherited parameters, "tooltip", "description" update (as required)
            SetParameterAttribute("Value", "description", "Value - The resultant measurement value of floating-point type (with units as 'A') for the executed row; otherwise set to UTL_VOID.");

            StringS text_field;

            AddInputParameter(Pins, "Pins");
            text_field = "The power supply pins to be measured";
            SetParameterAttribute("Pins", "tooltip", text_field);
            text_field = "Pins - A required PinML expression that specifies the power supply pins to be measured.";
            SetParameterAttribute("Pins", "description", text_field);
            // SetParameterAttribute("Pins", "parameter-group", "Execute"); // Note: Not needed, since AddInputParameter adds it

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

            AddInputParameter(MeasureDelays, "Delay");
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
