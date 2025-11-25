// *************************************************************************************
//  Module      : PatternBurst.cpp
//  Description : PatternBurst TestIP definition
// *************************************************************************************

//
// Name            variableName    Local/BaseClass Type           I/O  Description
// --------------- --------------- --------------- -------------- ---- ------------------------
// Tag             tags            TMExecutiveBase String         I    Unique tag name of execute row
// Enable          enables         TMExecutiveBase Bool           I    Enable/Disable control of execute row
// Debug           ?               ?               ?              ?    Debug column for debug break pointing
// Pins            Pins            Local           Pin Expression I    The power supply pins to be measured.
// BurstName       BurstName       Local           Expression     I    A single site String expression for the Pattern/PatternBurst to execute
// Value           values          TMExecutiveBase Expression     O    The resultant measurement value.
// Limit Structure LimitStructure  Local           LimitStruct    I    Optional argument. It provides the following: 1) the test limits for the "Result" output argument, 2) in case the MeasureRange field is omitted, it will provide the measure range of the instrument based on the min / max limits of the limit structure.
// Result          results         TMExecutiveBase TMResultM      O    Result of the test when limit structure is used; otherwise, the result output will be set to TM_NOTEST.
// Comments        comments        TMExecutiveBase String         I    User comments
//
// *************************************************************************************

#include <Unison.h>
#include "SureTestFamily.h"
#include "SureTestSupport.h"
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <string.h>
#include "SureTestPlotter.h"

namespace UTL
{
    namespace SureTest
    {
        class PatternBurst : public SureTestFamily
        {
        public:
            PatternBurst();
            virtual ~PatternBurst() { /* Intentionally left blank */ }

            TM_RETURN Execute(const BoolS& /* isShmoo */) override;
            TM_RETURN ExecuteRow(const IntS& rowNo, const BoolS& isShmoo) override;
            BoolM     ParamCheck() override;
            BoolM     Initialize() override;
            StringS   DisplayValue(const IntS& rowNo, const StringS &parameter) const override;
            void      Debug(const IntS &rowNo, const BoolS &executeRow) override;
        protected:
            /**
               A required PinML expression that specifies the power supply pins to be measured.
            */
            ArrayOfPinML                     Pins;

            /**
               A single site String expression for the Pattern or PatternBurst to execute.
            */
            ArrayOfStringS                   BurstName;

            /**
               Array of optional limit structures which defines the test number, limits, datalog text and fail bin for the pass/fail result of measurement.
            */
            ArrayOfObjectS                   LimitStructure;

        private:
            // class variables and internal methods
            bool run_time_characterization;

            TMResultM DoExecute(ArrayOfBasicVar& measurement);
            TMResultM DoExecuteRow(ArrayOfBasicVar& lValueArray, int rowNo, bool isShmoo);
        
            int numExecuteRows;
            PatternSetup pattern_setup;

            std::vector<bool> rowLimitStructValid;
            EnumM1D<TM_RESULT> rowSimValue;

            static std::set<std::string> SupportedDigitalInstruments;
            static bool debugPatternBurstSureTest;
            int lastExecutedRowNo;
        };

        // ---------------------------------------------------------------------------

        // If you change the namespace on a local copy of this method
        // make sure you change the name inside TMEXECUTIVE_CLASS() below to match.
        SURETEST_CLASS(UTL::SureTest::PatternBurst);

        bool PatternBurst::debugPatternBurstSureTest(false);

        std::set<std::string> PatternBurst::SupportedDigitalInstruments {"gx1_digital", "pd3x_digital"};

        // ---------------------------------------------------------------------------

        BoolM PatternBurst::Initialize()
        {
            bool initialize_status = true;
            if (PatternBurst::debugPatternBurstSureTest) std::cout << "PatternBurst::Initialize() called" << std::endl;

            numExecuteRows = enables.GetSize();
            if (PatternBurst::debugPatternBurstSureTest) std::cout << "    enables.GetSize()=" << numExecuteRows << std::endl;

            // Resize the output parameter arrays and internal variables
            rowLimitStructValid.resize(numExecuteRows,false);
            rowSimValue.Resize(numExecuteRows,TM_PASS,SV_CONTENT_LOSE);
            lastExecutedRowNo = -1;

            if (PatternBurst::debugPatternBurstSureTest) std::cout << "    enables.GetSize()=" << numExecuteRows << std::endl;

            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                // Cache rowLimitStructValid
                rowLimitStructValid[rowNo] = LimitStructure[rowNo].Valid();
                if (PatternBurst::debugPatternBurstSureTest) std::cout << "    rowLimitStructValid[" << rowNo << "] = " << rowLimitStructValid[rowNo] << std::endl;
                // Cache rowSimValue from supplied limit structure
                // If it's a TM_RESULT use it
                if (rowLimitStructValid[rowNo]) {
                    LimitStruct lim(LimitStructure[rowNo]);
                    BasicVar sim_val = lim.GetSimulateValue();
                    if (sim_val.GetType() == SV_ENUM) {
                        TMResultM sim_value = sim_val.GetEnumM();
                        if (sim_value.Valid()) {
                            rowSimValue.SetValue(rowNo,sim_value);
                        }
                    }
                }
                if (PatternBurst::debugPatternBurstSureTest) std::cout << "    rowSimValue[" << rowNo << "] = " << rowSimValue[rowNo] << std::endl;

                //         // For enabled rows, add breakpoint support
                //         if (IsRowEnabled(rowNo)) {
                //             // Breakpoint(rowNo);
                //         }
                //         else {
                //             // Pending, TODO, Question: For disabled rows, how do we remove breakpoint support
                //         }
            }
            return initialize_status;
        }

        // ---------------------------------------------------------------------------

        TMResultM PatternBurst::DoExecute(ArrayOfBasicVar &lValueArray)
        {
            static std::vector<std::string> profileComment;
            if (PatternBurst::debugPatternBurstSureTest) std::cout << "PatternBurst::PatternBurst::DoExecute() called" << std::endl;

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

        TMResultM PatternBurst::DoExecuteRow(ArrayOfBasicVar &lValueArray, int rowNo, bool run_time_characterization)
        {
            if (PatternBurst::debugPatternBurstSureTest) std::cout << "PatternBurst::PatternBurst::DoExecute::DoExecuteRow() called." <<" RowNo = "<< rowNo <<std::endl;

            // Step 1: Set up the execution
            pattern_setup.SetActivePins(Pins[rowNo]);

            // Step 2: Execute the pattern in the row
            TMResultM local_result = DIGITAL.TestPattern(BurstName[rowNo], true, rowSimValue[rowNo]);

            if (PatternBurst::debugPatternBurstSureTest) std::cout << ".... local_result: " << local_result << std::endl;

            // Step 3: Send the results to output Values
            lValueArray[rowNo] = local_result;

            if (!run_time_characterization) {
                SetRowValue(rowNo, local_result);
            }

            // Step 4: Perform the Datalog/Result processing
            TMResultM row_result = TM_NOTEST;
            if (rowLimitStructValid[rowNo]) {
                LimitStruct rowLimitStruct(LimitStructure[rowNo]);
                row_result = DLOG.FunctionalLS(local_result, rowLimitStruct);
                if (!run_time_characterization) {
                    SetRowResult(rowNo, row_result);
                }
            }

            if (IsDebugTraceEnabled()) {
                int tabWidth = 4;
                std::ostringstream s;
                s << std::left << SureTestHelpers::GetTag(rowNo, "Pins") + ": ";
                s << "Executing on Pins: " << "\"" << SureTestHelpers::GetParameter(rowNo, "Pins") << "\"" << ", Comment: " << (comments[rowNo] == UTL_VOID ? StringS("") : comments[rowNo]) << std::endl;
                s << std::setw(tabWidth) << ' ' << "Executing Burst: " << BurstName[rowNo] << " (" << SureTestHelpers::GetParameter(rowNo, "BurstName") << ")" << std::endl;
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

        void PatternBurst::Debug(const IntS &rowNo, const BoolS &executeRow)
        {
            StringS footNote = "";
            if (executeRow) {
                DoExecuteRow(values, rowNo, false);
                footNote = "Display of additional debug information is not yet supported";
            }

            if (executeRow) {
                DoExecuteRow(values, rowNo, false);
            }

            if (rowNo != lastExecutedRowNo) {
                Figure("PatternBurst", "Pattern Per Pin Data").reset();
                Figure("PatternBurst", "Pattern Data").reset().html("Debug information can be displayed only for the most recently executed row");
            }

            if (rowNo == lastExecutedRowNo) {
                SureTestHelpers::DisplayPatternData(Pins[rowNo], rowNo, "PatternBurst", "Pattern Data",footNote, BurstName[rowNo]);
                SureTestHelpers::DisplayPatternPerPinData(Pins[rowNo], rowNo, "PatternBurst", "Basic Data", BurstName[rowNo]);
            }

            FlushDataAnalysisTool();
        }

        // ---------------------------------------------------------------------------

        TM_RETURN PatternBurst::Execute(const BoolS& /* isShmoo */)
        {
            if (PatternBurst::debugPatternBurstSureTest) std::cout << "PatternBurst::Execute() called" << std::endl;
            TMResultM test_result = TM_NOTEST;

            if (RunTime.ResetPressed()) {
                return TM_HAS_RESULT;
            }

            // Step 0: Get pattern setup again in case it was deleted/changed since ParamCheck/Initialize ran last time
            pattern_setup = RunTime.GetActivePatternSetup();

            // Step 1: Reset the output parameters at start of execute
            results.Resize(numExecuteRows, TM_NOTEST, SV_CONTENT_LOSE);
            values.Resize(numExecuteRows, EnumM<TM_RESULT>(TM_NOTEST), SV_CONTENT_LOSE);

            // Step 2: Do actual execution of SureTest
            run_time_characterization = false;
            test_result = DoExecute(values);

            // Step 3: Restore active pins
            if (pattern_setup.Valid()) {
                pattern_setup.SetActivePins(UTL_VOID);
            }

            return TM_HAS_RESULT;
        }

        // ---------------------------------------------------------------------------

        TM_RETURN PatternBurst::ExecuteRow(const IntS& rowNo, const BoolS& isShmoo)
        {
            DoExecuteRow(values, rowNo, isShmoo);
            return TM_HAS_RESULT;
        }

        // ---------------------------------------------------------------------------

        BoolM PatternBurst::ParamCheck()
        {
            if (PatternBurst::debugPatternBurstSureTest) std::cout << "PatternBurst::ParamCheck() called" << std::endl;
            lastExecutedRowNo = -1;
            StringS error_message;

            // Validate that atleast a single execute row is present (irrespective of its enable state)
            numExecuteRows = enables.GetSize();
            if (numExecuteRows == 0) {
                error_message = "PatternBurst: No valid execution rows found.";
                ERR.ReportError(ERR_INVALID_SETUP, error_message, enables, NO_SITES, UTL_VOID);
                return false;
            }

            bool limit_used = false;
            // first, see if any rows are enabled
            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                // Check parameters for enable rows
                if (IsRowEnabled(rowNo)) {
                    if (LimitStructure[rowNo].Valid()) {
                        limit_used = true;
                    }
                }
            }

            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                // Check parameters for enable rows in left to right order
                if (IsRowEnabled(rowNo)) {
                    // Validate Pins parameter, concept says they are required
                    if ((!Pins[rowNo].Valid()) || (Pins[rowNo].GetNumPins() == 0)) {
                        IO.Print(error_message, "PatternBurst: Pins required for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedDigitalInstruments));
                        ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                        return false;
                    } else {
                        if (Pins[rowNo].Valid() && (Pins[rowNo].GetNumPins() > 0)) {
                            if (!SureTestHelpers::CheckSupportedInstruments(Pins[rowNo], SupportedDigitalInstruments)) {
                                IO.Print(error_message, "PatternBurst: Unsupported instrument Pins usage detected for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedDigitalInstruments));
                                ERR.ReportError(ERR_INVALID_PIN, error_message, Pins,rowNo, NO_SITES, Pins[rowNo]);
                                return false;
                            }
                        }
                    }
                    // Make sure there's a valid PatternSetup
                    pattern_setup = RunTime.GetActivePatternSetup();
                    if (!pattern_setup.Valid()) {
                        error_message = "PatternBurst: PatternSetup is not valid. A valid PatternSetup object is required.";
                        ERR.ReportError(ERR_INVALID_OBJECT, error_message, BurstName, NO_SITES, UTL_VOID);
                        return false;
                    } else {
                        // Validate Pattern/PatternBurst
                        if (!BurstName[rowNo].Valid() || (BurstName[rowNo].Length() == 0)) {
                            IO.Print(error_message, "PatternBurst: Missing Pattern/PatternBurst detected for Execute row: %d. A valid pattern is required.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, BurstName, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        } else {
                            pattern_setup.SetActivePins(Pins[rowNo]);
                            // call driver to do checks on pattern
                            TMResultM validate_result = DIGITAL.TestPattern(BurstName[rowNo], false, TM_PASS);
                            // If error happens in TestPattern no status is returned, execution just stops
                            // The next code never executes, but it's left here for if the behaviour changes
                            // in the future.
                            if (validate_result != TM_PASS) {
                                IO.Print(error_message, "PatternBurst: Problem in Pattern/PatternBurst detected for Execute row: %d. See previous error(s) for details.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, BurstName, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            pattern_setup.SetActivePins(UTL_VOID);
                        }
                    }
                    // Validate optional LimitStruct if provided
                    if (LimitStructure[rowNo].Valid()) {
                        LimitStruct limitStruct = LimitStruct(LimitStructure[rowNo]);
                        if (!limitStruct.Valid()) {
                            IO.Print(error_message, "PatternBurst: Invalid LimitStructure detected for Execute row: %d.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PIN, error_message, LimitStructure, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                    }
                }
            }

            return true;
        }

        // ---------------------------------------------------------------------------

        // WARNING: Don't put a breakpoint in this routine
        // If you do, it will lock up the system and you will need to restart_tester.
        StringS PatternBurst::DisplayValue(const IntS& rowNo, const StringS &parameter) const
        {
            if (PatternBurst::debugPatternBurstSureTest) std::cout << "DisplayValue called for " << parameter << ", ActiveSites: " << ActiveSites << std::endl;


            if (parameter == "Value") {
                const BasicVar & value = const_cast<const ArrayOfBasicVar&>(values)[rowNo];
                return SureTestHelpers::CreateValueDisplay((const TMResultM &) value, "Value");
            }
            if (parameter == "Result") {
                return SureTestHelpers::CreateValueDisplay(const_cast<ArrayOfEnumM<UTL::TM_RESULT> const&>(results)[rowNo]);
            }
            // return empty if no specific display required
            return StringS();
        }

        // ---------------------------------------------------------------------------

        PatternBurst::PatternBurst() :
            run_time_characterization(false), numExecuteRows(0), pattern_setup(RunTime.GetActivePatternSetup()), lastExecutedRowNo(-1)
        {
            PatternBurst::debugPatternBurstSureTest = (getenv("DEBUG_SURE_TEST_PATTERN_BURST") != NULL);
            if (PatternBurst::debugPatternBurstSureTest) std::cout << ">>>>>>>>>>>>>>>>> PatternBurst::PatternBurst() called <<<<<<<<<<<<" << std::endl;

            // Inherited parameters, "tooltip", "description" update (as required)
            SetParameterAttribute("Value", "description", "Value - The pattern burst result of type TM_RESULT for the executed row; otherwise set to TM_NOTEST.");

            StringS text_field;

            AddInputParameter(Pins, "Pins");
            text_field = "The digital pins to be tested";
            SetParameterAttribute("Pins", "tooltip", text_field);
            text_field = "Pins - An required PinML expression that specifies the digital pins to be tested.";
            SetParameterAttribute("Pins", "description", text_field);

            AddInputParameter(BurstName, "BurstName");
            text_field = "Pattern/BurstName to run";
            SetParameterAttribute("BurstName", "tooltip", text_field);
            text_field = "BurstName - Required argument. Provides the Pattern or BurstName to run.";
            SetParameterAttribute("BurstName", "description", text_field);
            SetParameterAttribute("BurstName","use-finders","Pattern, PatternBurst" );

            AddInputParameter(LimitStructure, "LimitStructure");
            SetParameterAttribute("LimitStructure", "restrict-type", "LimitStruct");
            text_field = "LimitStructure - Optional limit structure that defines the measurement test limits";
            SetParameterAttribute("LimitStructure", "tooltip", text_field);
            text_field = "LimitStructure - An optional limit structure which defines the test number, limits, datalog text and fail bin ";
            text_field += "for the pass/fail result of the Pattern/PatternBurst execution.";
            SetParameterAttribute("LimitStructure", "description", text_field);

            SetRowValueType(ArrayOfEnumM<TM_RESULT>());
        }
    }
}

