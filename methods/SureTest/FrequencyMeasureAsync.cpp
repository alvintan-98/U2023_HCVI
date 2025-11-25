// *************************************************************************************
//  Module      : FrequencyMeasureAsync.cpp
//  Description : FrequencyMeasureAsync TestIP definition
// *************************************************************************************

//
// Name            variableName    Local/BaseClass Type           I/O  Description
// --------------- --------------- --------------- -------------- ---- ------------------------
// Tag             tags            Base ?          String         I    Unique tag name of execute row
// Enable          enables         Base SureTest   Bool           I    Enable/Disable control of execute row
// Pins            Pins            Local           Pin Expression I    The pins to be measured.
// BurstName       BurstName       Local           Expression     I    Optional Argument.  A Pattern or PatternBurst that will be started if present.
// NumSamples      NumSamples      Local           Expression     I    A single site integer expression for the number of measurements to average
// ExpectedValue   ExpectedValue   Local           Expression     I    Optional argument. If given it will be used to determine the expected frequency
// Handshake       Handshake       Local           Enum           I    NONE/CPU_FLAG. If CPU_FLAG the executive will wait for the CPU flag to be set before the user delay and the measurement.
// Delay           Delay           Local           Expression     I    Optional argument. Provides the user delay forced after completion of the instrument setup, before making the measurement. If omitted, no delay will be asserted.
// Value           values          Base SureTest   Expression     O    The resultant measurement value.
// Limit Structure LimitStructure  Local           LimitStruct    I    Optional argument. It provides the following: 1) the test limits for the "Result" output argument, 2) in case the ExpectedValue field is omitted, it will provide the measure range of the instrument based on the min / max limits of the limit structure.
// Result          results         Base SureTest   TMResultM      O    Result of the test when limit structure is used; otherwise, the result output will be set to TM_NOTEST.
// Comments        comments        Base SureTest   String         I    User comments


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
#include "dev/UTLSureTestSupport.h"

namespace UTL
{
    namespace SureTest
    {
        // ---------------------------------------------------------------------------

        class FrequencyMeasureAsync : public SureTestFamily
        {
        public:
            
            enum HANDSHAKE
            {
                CPU_FLAG, NONE
            };
            
            FrequencyMeasureAsync();
            virtual ~FrequencyMeasureAsync() { /* Intentionally left blank */ }

            TM_RETURN Execute(const BoolS& /* isShmoo */) override;
            TM_RETURN ExecuteRow(const IntS& rowNo, const BoolS& isShmoo) override;
            BoolM     ParamCheck() override;
            BoolM     Initialize() override;
            StringS   DisplayValue(const IntS& rowNo, const StringS &parameter) const override;
            void      Debug(const IntS& rowNo, const BoolS&  executeRow) override;

        protected:
            
            ArrayOfPinML            Pins;            // A pin expression that contains the list of pins to be tested. 
            ArrayOfStringS          BurstName;       // Optional Argument.  A Pattern or PatternBurst that will be started if present.
            ArrayOfUnsignedS        NumSamples;      // A single site integer expression for the number of measurements to average 
            ArrayOfFloatS           ExpectedValue;   // Optional argument. If given it will be used to determine the expected frequency. In case this field is omitted, the expected frequency will be determined by the min / max limits of the limit structure.
            ArrayOfEnumS<HANDSHAKE> Handshake;       // If CPU_FLAG the executive will wait for the CPU flag to be set before the user delay and the measurement. 
            ArrayOfFloatS           Delay;           // Optional delay to be applied before the measurement is made
            ArrayOfObjectS          LimitStructure;  // Optional argument. It provides the following: 
                                                     // 1) the test limits for the “Result” output argument, 
                                                     // 2) in case the ExpectedValue field is omitted, it will provide the expected frequency of the measurement based on the min / max limits of the limit structure. 

        private:
            // class variables and internal methods
            bool run_time_characterization;
            bool isSimulator;

            TMResultM DoExecute(ArrayOfBasicVar& measurement);
            TMResultM DoExecuteRow(ArrayOfBasicVar& lValueArray, int rowNo, bool isShmoo);

            int numExecuteRows;
            std::vector<bool> rowLimitStructValid;
            FloatM1D simValues;
            FloatM1D expectedValues;

            static std::set<std::string> SupportedInstruments;
            static bool debugFrequencyMeasureAsyncSureTest;

            int lastExecutedRowNo;
        };

        // ---------------------------------------------------------------------------

        // If you change the namespace on a local copy of this method
        // make sure you change the name inside TMEXECUTIVE_CLASS() below to match.
        SURETEST_CLASS(UTL::SureTest::FrequencyMeasureAsync);

        bool FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest(false);

        std::set<std::string> FrequencyMeasureAsync::SupportedInstruments {"gx1_digital", "pd3x_digital"};

        // ---------------------------------------------------------------------------

        BoolM FrequencyMeasureAsync::Initialize()
        {
            if (FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest) std::cout << "FrequencyMeasureAsync::Initialize() called" << std::endl;

            isSimulator = (! RunTime.ConnectedToTester());
            numExecuteRows = enables.GetSize();
            if (FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest) std::cout << "    enables.GetSize()=" << numExecuteRows << std::endl;

            // Resize the output parameter arrays and internal variables
            rowLimitStructValid.resize(numExecuteRows, false);
            simValues.Resize(numExecuteRows, 0.0, SV_CONTENT_LOSE);
            expectedValues.Resize(numExecuteRows, 0.0, SV_CONTENT_LOSE);
            lastExecutedRowNo = -1;

            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                // Cache rowLimitStructValid
                rowLimitStructValid[rowNo] = LimitStructure[rowNo].Valid();
                if (FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest) std::cout << "    rowLimitStructValid[" << rowNo << "] = " << rowLimitStructValid[rowNo] << std::endl;
                if (FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest) std::cout << "    numPins[" << rowNo << "] = " << Pins[rowNo].GetNumPins() << std::endl;
                if (rowLimitStructValid[rowNo]) {
                    LimitStruct limitStruct(LimitStructure[rowNo]);
                    if (isSimulator) {
                        // Cache simValues from supplied limit structure
                        BasicVar simValue = limitStruct.GetSimulateValue();
                        if (simValue.Valid())
                        {
                            if (simValue.GetType() == SV_FLOAT) {
                                simValues.SetValue(rowNo, simValue.GetFloatM());
                            }
                        }
                        if (FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest) std::cout << "    simValues[" << rowNo << "] = " << simValues[rowNo] << std::endl;
                    }
                    if (ExpectedValue[rowNo] == UTL_VOID) {
                        BasicVar expectedValue = limitStruct.GetHighLimit();
                        if (expectedValue.Valid())
                        {
                            if (expectedValue.GetType() == SV_FLOAT) {
                                expectedValues.SetValue(rowNo, expectedValue.GetFloatM() * 1.2);
                            }
                        }
                    }
                }
                if (ExpectedValue[rowNo] != UTL_VOID) {
                    expectedValues.SetValue(rowNo, ExpectedValue[rowNo]);
                }
                if (FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest) std::cout << "    expectedValues[" << rowNo << "] = " << expectedValues[rowNo] << std::endl;
            }
            return true;
        }
    
        // ---------------------------------------------------------------------------

        TMResultM FrequencyMeasureAsync::DoExecute(ArrayOfBasicVar &lValueArray)
        {
            static std::vector<std::string> profileComment;
            if (FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest) std::cout << "FrequencyMeasureAsync::FrequencyMeasureAsync::DoExecute() called" << std::endl;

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

        TMResultM FrequencyMeasureAsync::DoExecuteRow(ArrayOfBasicVar &lValueArray, int rowNo, bool run_time_characterization)
        {
            if (FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest) std::cout << "FrequencyMeasureAsync::FrequencyMeasureAsync::DoExecuteRow() called." << " RowNo = " << rowNo << std::endl;

            // Step 0: Create/initialize the return value
            const PinML &MeasPins(Pins[rowNo]);
            const int numMeasPins = MeasPins.GetNumPins();
            FloatM1D measValues(numMeasPins);

            // Step 1: If BurstName gives, abort any existing pattern
            if (BurstName[rowNo] != UTL_VOID) DIGITAL.AbortPattern();
            
            // Step 2: Make the TMU connection for MeasPins            
            SureTestHelpers::TmuConnect(MeasPins);
            
            // Step 3: If BurstName give, start it using StartPattern()
            if (BurstName[rowNo] != UTL_VOID) DIGITAL.StartPattern(BurstName[rowNo]);
            // Step 4: Wait for the supplied handshake
            bool flag_cpu_timeout = false;
            if (Handshake[rowNo] == HANDSHAKE::CPU_FLAG) {
                BoolM TimeoutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
                if (TimeoutStatus != false) {
                    flag_cpu_timeout = true;
                    measValues = UTL_VOID;
                    if (!run_time_characterization) {
                        SetRowResult(rowNo, TM_TIMEOUT);
                    }
                }
            }
            if (!flag_cpu_timeout) {
                // Step 4: Wait for user supplied delay, if any
                if (Delay[rowNo] != UTL_VOID) TIME.Wait(Delay[rowNo]);
            
                // Step 5: Perform the measurement
                TMU.MeasureFrequencyByCount(MeasPins, NumSamples[rowNo], expectedValues[rowNo], measValues, simValues[rowNo]);
            
                // Step 6: If pattern burst was started by executive, abort the pattern
                if (BurstName[rowNo] != UTL_VOID) DIGITAL.AbortPattern();
            }

            // Step 7: Make the TMU connection for MeasPins            
            SureTestHelpers::TmuDisconnect(MeasPins);
            
            FloatM1D& lValue = measValues;
            if (!flag_cpu_timeout) lValue.SetUnits("Hz");
            if (FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest) std::cout << ".... lValue: " << lValue << std::endl;
            lValueArray[rowNo] = lValue;
            if (!run_time_characterization) {
                SetRowValue(rowNo, lValue);
            }

            TMResultM row_result = (!flag_cpu_timeout) ? TM_NOTEST : TM_TIMEOUT;
            // Perform the Datalog/Result processing
            if ((rowLimitStructValid[rowNo]) && (!flag_cpu_timeout)) {
                // Get the limit structure
                LimitStruct rowLimitStruct(LimitStructure[rowNo]);
                row_result = (rowLimitStruct.GetIncrement() == INC_BY_LIMITSTRUCT) ? DLOG.ArrayLS(MeasPins, lValue, rowLimitStruct, !run_time_characterization) : DLOG.ValueLS(MeasPins, lValue, rowLimitStruct, !run_time_characterization);
                if (!run_time_characterization) {
                    SetRowResult(rowNo, row_result);
                }
            }

            if (IsDebugTraceEnabled()) {
                int tabWidth = 4;
                FloatS zeroTime(0);
                zeroTime.SetUnits("s");
                std::ostringstream s;
                s << std::left << SureTestHelpers::GetTag(rowNo, "Pins") + ": ";
                s << "Executing on Pins: " << "\"" << SureTestHelpers::GetParameter(rowNo, "Pins") << "\"" << ", Comment: " << (comments[rowNo] == UTL_VOID ? StringS("") : comments[rowNo]) << std::endl;
                if (BurstName[rowNo].Length()) {
                    s << std::setw(tabWidth) << ' ' << "Executing Burst: " << BurstName[rowNo] << " (" << SureTestHelpers::GetParameter(rowNo, "BurstName") << ")" << std::endl;
                }
                s << std::setw(tabWidth) << ' ' << "Using NumSamples: " << NumSamples[rowNo] << " (" << SureTestHelpers::GetParameter(rowNo, "NumSamples") << ")" << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using ExpectedValue: " << expectedValues[rowNo] <<" (" << SureTestHelpers::GetParameter(rowNo, "ExpectedValue") << ")" << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using Handshake: " << ((Handshake[rowNo] == HANDSHAKE::CPU_FLAG) ? "CPU_FLAG" : "NONE") << " (" << SureTestHelpers::GetParameter(rowNo, "Handshake") << ((flag_cpu_timeout) ? " - Timeout detected" : "") << ")" << std::endl;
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

        void FrequencyMeasureAsync::Debug(const IntS &rowNo, const BoolS &executeRow)
        {
            StringS footNote = "";
            if (executeRow) {
                DoExecuteRow(values, rowNo, false);
            }

            if (rowNo != lastExecutedRowNo) {
                Figure("FrequencyMeasureAsync", "Basic Data").reset().html("Debug information can be displayed only for the most recently executed row");
            }

            if (rowNo == lastExecutedRowNo) {
                SureTestHelpers::DisplayBasicTmuData(Pins[rowNo], rowNo, "FrequencyMeasureAsync", "Basic Data", footNote, { "NumSamples", "MeasureDelay", "GateTime", "Resolution", "PulseCount", "MeasuredValue" }, NumSamples[rowNo], Delay[rowNo], static_cast<const FloatM1D&>(values[rowNo]));
            }
            FlushDataAnalysisTool();
        }

        // ---------------------------------------------------------------------------

        TM_RETURN FrequencyMeasureAsync::Execute(const BoolS& /* isShmoo */)
        {
            if (FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest) std::cout << "FrequencyMeasureAsync::Execute() called" << std::endl;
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

        TM_RETURN FrequencyMeasureAsync::ExecuteRow(const IntS& rowNo, const BoolS& isShmoo)
        {
            DoExecuteRow(values, rowNo, isShmoo);
            return TM_HAS_RESULT;
        }

        // ---------------------------------------------------------------------------

        BoolM FrequencyMeasureAsync::ParamCheck()
        {
            if (FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest) std::cout << "FrequencyMeasureAsync::ParamCheck() called" << std::endl;
            lastExecutedRowNo = -1;
            StringS error_message;
            
            isSimulator = (!RunTime.ConnectedToTester());
            // Validate that atleast a single execute row is present (irrespective of its enable state)
            numExecuteRows = enables.GetSize();
            if (numExecuteRows == 0) {
                error_message = "FrequencyMeasureAsync: No valid execution rows found.";
                ERR.ReportError(ERR_INVALID_SETUP, error_message, enables, NO_SITES, UTL_VOID);
                return false;
            }    // if (numExecuteRows == 0)
            
            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                // For enable rows validate ExpectedValue && LimitStruct given, the ExpectedValue outside the limits
                if (IsRowEnabled(rowNo)) {
                    // Validate Pins parameter
                    if (Pins.Valid()) {
                        if (Pins[rowNo].Valid() && (Pins[rowNo].GetNumPins() > 0)) {
                            if (!SureTestHelpers::CheckSupportedInstruments(Pins[rowNo], SupportedInstruments)) {
                                IO.Print(error_message, "FrequencyMeasureAsync: Unsupported instrument Pins usage detected for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedInstruments));
                                ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                                return false;
                            }
                        }
                        else {
                            IO.Print(error_message, "FrequencyMeasureAsync: Pins required for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedInstruments));
                            ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                            return false;
                        }
                    }
                    
                    if (BurstName.Valid() and BurstName[rowNo].Valid() and BurstName[rowNo].Length() != 0) {
                        // Make sure there's a valid PatternSetup
                        auto pattern_setup = RunTime.GetActivePatternSetup();
                        if (!pattern_setup.Valid()) {
                            error_message = "FrequencyMeasureAsync: PatternSetup is not valid. A valid PatternSetup object is required.";
                            ERR.ReportError(ERR_INVALID_OBJECT, error_message, BurstName, NO_SITES, UTL_VOID);
                            return false;
                        }
                        TMResultM validate_result = DIGITAL.TestPattern(BurstName[rowNo], false, TM_PASS);
                        // If error happens in TestPattern no status is returned, execution just stops
                        // The next code never executes, but it's left here for if the behaviour changes
                        // in the future.
                        if (validate_result != TM_PASS) {
                            IO.Print(error_message, "FrequencyMeasureAsync: Problem in Pattern/PatternBurst detected for Execute row: %d.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, BurstName, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                    }
                    
                    // Validate NumSamples parameter
                    if (NumSamples.Valid()) {
                        if ((NumSamples[rowNo] == UTL_VOID) || (NumSamples[rowNo] < 1)) {
                            IO.Print(error_message, "FrequencyMeasureAsync: NumSamples is not specified or is empty for Execute row: %d. A valid NumSamples (>= 1) is required.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, NumSamples, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                    }
                    
                    // Validate ExpectedValue parameter (if given)
                    if (ExpectedValue.Valid()) {
                        if (ExpectedValue[rowNo] != UTL_VOID) {
                            if (ExpectedValue[rowNo].GetUnits() != "Hz") {
                                IO.Print(error_message, "FrequencyMeasureAsync: Invalid ExpectedValue type detected for Execute row: %d. ExpectedValue must be of type Frequency (Hz).", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ExpectedValue, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }
                        else {
                            if (LimitStructure.Valid()) {
                                if (LimitStructure[rowNo] != UTL_VOID) {
                                    LimitStruct limitStruct(LimitStructure[rowNo]);
                                    BasicVar expectedValue = limitStruct.GetHighLimit();
                                    //expectedValue.GetUnits() - check that it is Hz or none;
                                    if (!expectedValue.Valid()) {
                                        IO.Print(error_message, "FrequencyMeasureAsync: Unable to compute ExpectedValue for Execute row: %d. Either user defined ExpectedValue parameter be given Or Max limit defined in the supplied limit structure for its computation.", IntS(rowNo));
                                        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ExpectedValue, rowNo, NO_SITES, UTL_VOID);
                                        return false;
                                    }
                                }
                            }
                        }
                    }
                    
                    if (Handshake.Valid() and Handshake[rowNo] == HANDSHAKE::CPU_FLAG) {
                        if ((BurstName.Valid()) and (BurstName[rowNo].Valid()) and (BurstName[rowNo].Length() != 0) and (!UTLSureTestSupport::ContainsCpuMicroInstruction(BurstName[rowNo]))) {
                            IO.Print(error_message, "FrequencyMeasureAsync: Valid PatternBurst that contains LOOP_CPU or RPT_CPU micro instruction is required to perform CPU_FLAG handshake.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, BurstName, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                    }
                    
                    // Validate Measure Delay parameter (if given)
                    if (Delay.Valid()) {
                        if (Delay[rowNo] != UTL_VOID) {
                            if (Delay[rowNo].GetUnits() != "s") {
                                IO.Print(error_message, "FrequencyMeasureAsync: Invalid Delay type detected for Execute row: %d. Delay must be of type Seconds (s).", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Delay, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            if (Delay[rowNo] < 0) {
                                IO.Print(error_message, "FrequencyMeasureAsync: Invalid Delay detected for Execute row: %d. A valid Delay (>= 0s) is required.", IntS(rowNo));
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
                                IO.Print(error_message, "FrequencyMeasureAsync: Invalid LimitStruture detected for Execute row: %d.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LimitStructure, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            if (!SureTestHelpers::CheckUnits(limitStruct.GetUnits(), "Hz")) {
                                IO.Print(error_message, "FrequencyMeasureAsync: Units in LimitStruture must be of type \"Hz\". Execute row: %d.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LimitStructure, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }
                    }
                }    // if (IsRowEnabled(rowNo))
            }    // for (int rowNo = 0; ...)
            
            return true;
        }

        // ---------------------------------------------------------------------------

        // WARNING: Don't put a breakpoint in this routine
        // If you do, it will lock up the system and you will need to restart_tester.
        StringS FrequencyMeasureAsync::DisplayValue(const IntS& rowNo, const StringS &parameter) const
        {
            if (FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest) std::cout << "DisplayValue called for " << parameter << ", ActiveSites: " << ActiveSites << std::endl;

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

        FrequencyMeasureAsync::FrequencyMeasureAsync() :
            run_time_characterization(false), isSimulator(false), numExecuteRows(0), lastExecutedRowNo(-1)
        {
            FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest = (getenv("DEBUG_SURE_TEST_STATIC_IDD") != NULL);
            if (FrequencyMeasureAsync::debugFrequencyMeasureAsyncSureTest) std::cout << ">>>>>>>>>>>>>>>>> FrequencyMeasureAsync::FrequencyMeasureAsync() called <<<<<<<<<<<<" << std::endl;

            // Inherited parameters, "tooltip", "description" update (as required)
            SetParameterAttribute("Value", "description", "Value - The resultant measurement value of floating-point type (with units as 'Hz') for the executed row; otherwise set to UTL_VOID.");

            StringS text_field;
            
            AddInputParameter(Pins, "Pins");
            text_field = "The pins the frequency to be measured";
            SetParameterAttribute("Pins", "tooltip", text_field);
            text_field = "Pins - A required PinML expression that specifies the pins to be measured.";
            SetParameterAttribute("Pins", "description", text_field);
            
            AddInputParameter(BurstName, "BurstName");
            text_field = "Pattern/BurstName to run";
            SetParameterAttribute("BurstName", "tooltip", text_field);
            text_field = "BurstName - Optional argument. A Pattern or PatternBurst that will be started if present.";
            SetParameterAttribute("BurstName", "description", text_field);
            SetParameterAttribute("BurstName", "use-finders", "Pattern, PatternBurst" );

            AddInputParameter(NumSamples, "NumSamples", "10");
            text_field = "Number of measurements to average";
            SetParameterAttribute("NumSamples", "tooltip", text_field);
            text_field = "NumSamples - A single site integer expression for the number of measurements to average.";
            SetParameterAttribute("NumSamples", "description", text_field);

            AddInputParameter(ExpectedValue, "ExpectedValue");
            text_field = "Expected value of a period or a frequency";
            SetParameterAttribute("ExpectedValue", "tooltip", text_field);
            text_field = "ExpectedValue - Optional argument. If given it will be used to determine the expected frequency. In case this field is omitted, the expected frequency will be determined by the min / max limits of the limit structure.";
            SetParameterAttribute("ExpectedValue", "description", text_field);
            
            AddInputParameter(Handshake, "Handshake", "HANDSHAKE:NONE");
            text_field = "Handshake NONE or CPU_FLAG";
            SetParameterAttribute("Handshake", "tooltip", text_field);
            text_field = "Handshake - A Handshake expression, identifying action to be taken before the user delay and the measurements.<br>";
            text_field += "Available types are:";
            text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Handshake</b></td></tr>";
            text_field += "<tr><td>NONE</td><td>No handshake required.</td></tr>";
            text_field += "<tr><td>CPU_FLAG</td><td>Waits for the Pattern CPU_FLAG to be set before the user delay and the measurement.</td></tr></table>";
            text_field += "The default value for this parameter is NONE.";
            SetParameterAttribute("Handshake", "description", text_field);

            AddInputParameter(Delay, "Delay");
            text_field = "Delay applied before the measurement (in seconds)";
            SetParameterAttribute("Delay", "tooltip", text_field);
            text_field = "Delay - An optional user delay to be applied before the measurement is made.";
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
