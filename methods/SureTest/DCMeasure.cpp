// *************************************************************************************
//  Module      : DCMeasure.cpp
//  Description : DCMeasure TestIP definition
// *************************************************************************************

//
// Name            variableName    Local/BaseClass Type           I/O  Description
// --------------- --------------- --------------- -------------- ---- ------------------------
// Tag             tags            Base ?          String         I    Unique tag name of execute row
// Enable          enables         Base SureTest   Bool           I    Enable/Disable control of execute row
// Debug           ?               ?               ?              ?    Debug column for debug break pointing
// Pins            Pins            Local           Pin Expression I    The power supply pins to be measured.
// Method          Method          Local           Enum           I    MV or MI variants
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
    bool use_vi_api(false);
}

namespace UTL
{
    namespace SureTest
    {
        // ---------------------------------------------------------------------------

        class DCMeasure : public SureTestFamily
        {
        public:
            enum ST_DCMethod {
                MV,         // Measure voltage
                MI         // Measure current
            };
            DCMeasure();
            virtual ~DCMeasure() { /* Intentionally left blank */ }

            TM_RETURN Execute(const BoolS& isShmoo) override;
            TM_RETURN ExecuteRow(const IntS& rowNo, const BoolS& isShmoo) override;
            BoolM     ParamCheck() override;
            BoolM     Initialize() override;
            StringS   DisplayValue(const IntS& rowNo, const StringS &parameter) const override;
            void      Debug(const IntS &rowNo, const BoolS &executeRow) override;

        protected:
            // A required PinML expression that specifies the list of pins to be tested.
            ArrayOfPinML                     Pins;
            // A required enumeration choosing the measurement method to be used.
            ArrayOfEnumS<ST_DCMethod>        Method;
            // A single site integer expression for the number of measurements to average.
            ArrayOfIntS                      NumAverages;
            // Optional argument. Provides the measurement range to be used on the corresponding instrument.
            // In case this field is omitted, the measure range will be determined by the min / max limits of the limit structure.
            ArrayOfFloatS                    MeasureRange;
            // Optional argument. Provides the user delay forced after completion of the instrument setup, before making the measurement.
            // In case this field is omitted, no delay will be asserted.
            ArrayOfFloatS                    Delay;
            // Optional argument. Provides the test limits for the Result, and in case MeasureRange field is omitted, it will provide the
            // measure range of the instrument based on the min/max limits of the limit structure.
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
            std::vector<bool> rowMeasureDelayValid;
            std::vector<FloatS> rowMeasureRangeCache;
            std::vector<ST_DCMethod> rowMeasureMethod;
            FloatM1D rowSimValue;

            static PintypeTypeS1D SupportedDigitalPinTypes;
            static PintypeTypeS1D SupportedVIPinTypes;
            static std::set<std::string> SupportedInstruments;

            static bool debugDCMeasureSureTest;

            int lastExecutedRowNo;
        };

        // ---------------------------------------------------------------------------

        // If you change the namespace on a local copy of this method
        // make sure you change the name inside TMEXECUTIVE_CLASS() below to match.
        SURETEST_CLASS(UTL::SureTest::DCMeasure);

        bool DCMeasure::debugDCMeasureSureTest(false);

        const PINTYPE_TYPE dc_measure_supported_digital_pin_types[] = { PINTYPE_DIGITAL_PIN, PINTYPE_NULL_PIN };
        PintypeTypeS1D DCMeasure::SupportedDigitalPinTypes(dc_measure_supported_digital_pin_types);
        const PINTYPE_TYPE dc_measure_supported_vi_pin_types[] = { PINTYPE_VI_PIN, PINTYPE_NULL_PIN };
        PintypeTypeS1D DCMeasure::SupportedVIPinTypes(dc_measure_supported_vi_pin_types);
        std::set<std::string> DCMeasure::SupportedInstruments { "gx1_digital", "dps1", "dps16", "gx1_ppmu", "hdvi", "pd3x", "vi1", "vis16" };

        // ---------------------------------------------------------------------------

        BoolM DCMeasure::Initialize()
        {
            if (DCMeasure::debugDCMeasureSureTest) std::cout << "DCMeasure::Initialize() called" << std::endl;

            isSimulator = (! RunTime.ConnectedToTester());
            numExecuteRows = enables.GetSize();
            if (DCMeasure::debugDCMeasureSureTest) std::cout << "    enables.GetSize()=" << numExecuteRows << std::endl;
            numPins.resize(numExecuteRows, 0);

            // Resize the output parameter arrays and internal variables
            rowLimitStructValid.resize(numExecuteRows, false);
            rowMeasureDelayValid.resize(numExecuteRows, false);
            rowMeasureRangeCache.resize(numExecuteRows, UTL_VOID);
            rowMeasureMethod.resize(numExecuteRows, MV);
            rowSimValue.Resize(numExecuteRows, 0.0, SV_CONTENT_LOSE);
            lastExecutedRowNo = -1;

            maxNumPins = 0;
            for (int rowNo = 0; rowNo < numExecuteRows; ++rowNo) {
                // Cache rowLimitStructValid
                rowLimitStructValid[rowNo] = LimitStructure[rowNo].Valid();
   
                //Cache Method
                if ((Method[rowNo].Valid()) && (Method[rowNo] != UTL_VOID)) {
                    if (Method[rowNo] == MV)
                        rowMeasureMethod[rowNo] = MV;
                    else if (Method[rowNo] == MI) 
                        rowMeasureMethod[rowNo] = MI;
                }

                rowMeasureDelayValid[rowNo] = Delay[rowNo].Valid();
                if (DCMeasure::debugDCMeasureSureTest) std::cout << "    rowLimitStructValid[" << rowNo << "] = " << rowLimitStructValid[rowNo] << std::endl;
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
                if (DCMeasure::debugDCMeasureSureTest) std::cout << "    numPins[" << rowNo << "] = " << numPins[rowNo] << std::endl;

                // Identify the measure range to use
                // if MeasureRange is given, always use it, else compute it from the LimitStruct
                LimitStruct rowLimitStruct = (rowLimitStructValid[rowNo]) ? LimitStruct(LimitStructure[rowNo]) : UTL_VOID;
                rowMeasureRangeCache[rowNo] = SureTestHelpers::ChooseMeasureRange(Pins[rowNo], (VIMeasureTypeS)((rowMeasureMethod[rowNo] == MV) ? VI_MEASURE_V: VI_MEASURE_I), MeasureRange[rowNo], FloatS(UTL_VOID), rowLimitStruct);
                if (DCMeasure::debugDCMeasureSureTest) std::cout << "    rowMeasureRangeCache[" << rowNo << "] = " << rowMeasureRangeCache[rowNo] << std::endl;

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
                if (DCMeasure::debugDCMeasureSureTest) std::cout << "    rowSimValue[" << rowNo << "] = " << rowSimValue[rowNo] << std::endl;
            }
            return true;
        }

        // ---------------------------------------------------------------------------

        TMResultM DCMeasure::DoExecute(ArrayOfBasicVar &lValueArray)
        {
            static std::vector<std::string> profileComment;

            if (DCMeasure::debugDCMeasureSureTest) std::cout << "DCMeasure::DoExecute() called" << std::endl;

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

        TMResultM DCMeasure::DoExecuteRow(ArrayOfBasicVar &lValueArray, int rowNo, bool run_time_characterization)
        {
            if (DCMeasure::debugDCMeasureSureTest) std::cout << "DCMeasure::DoExecuteRow() called." << " RowNo = " << rowNo << std::endl;

            // Step 1: Create/initialize the return value and units
            const PinML &rowPins(Pins[rowNo]);
            const int rowNumPins = numPins[rowNo];
            FloatM1D lValue(rowNumPins, std::numeric_limits<double>::quiet_NaN());

            // Step 2: Identify the measure range to use (from cache, filled during Initialize())
            FloatS rowMRangeS = rowMeasureRangeCache[rowNo];
            FloatM1D rowMRangeM1D(rowNumPins, (double) rowMRangeS);
             
            if (use_vi_api) {
                if (DCMeasure::debugDCMeasureSureTest) std::cout << "DCMeasure: Using VI API" << std::endl;

                UnsignedM1D rowAverageCountM1D(rowNumPins, 1);
                UnsignedM1D rowSamplesCountM1D(rowNumPins, (unsigned) (NumAverages[rowNo]));
                if (rowMeasureMethod[rowNo] == MI) {
                    if (VI.GetConnectPath(rowPins).AnyEqual(VI_DISCONNECTED))
                    {
                        StringS error_message;
                        IO.Print(error_message, "DCMeasure: All pins must be connected prior to measurement of current. Execute row: %d.", IntS(rowNo));
                        ERR.ReportError(ERR_INVALID_CONTEXT, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                        return TM_FAIL;
                    }

                    // Step 3: Perform the setup for measure current
                    VI.SetMeasureIRange(rowPins, rowMRangeM1D);
                    VI.SetSamplesAverageCount(rowPins, rowAverageCountM1D);
                    VI.SetMeasureSamples(rowPins, rowSamplesCountM1D);
                    if (rowMeasureDelayValid[rowNo]) {
                        TIME.Wait(Delay[rowNo]);
                    }
                    // Step 4: Perform the MI measurement
                    FloatM1D simValueM1D(UTL_VOID);
                    if (isSimulator) {
                        simValueM1D = FloatM1D(rowNumPins, rowSimValue[rowNo]);
                    }
                    VI.MeasureIAverage(rowPins, lValue, simValueM1D);
                    lValue.SetUnits("A");
                }
                else if (rowMeasureMethod[rowNo] == MV) {
                    
                    SureTestHelpers::AutoConnectToVM(rowPins,rowMRangeS);
                    // Step 3: Perform the setup for measure voltage
                    VI.SetMeasureVRange(rowPins, rowMRangeM1D);
                    VI.SetSamplesAverageCount(rowPins, rowAverageCountM1D);
                    VI.SetMeasureSamples(rowPins, rowSamplesCountM1D);
                    if (rowMeasureDelayValid[rowNo]) {
                        TIME.Wait(Delay[rowNo]);
                    }
                    // Step 4: Perform the MV measurement
                    FloatM1D simValueM1D(UTL_VOID);
                    if (isSimulator) {
                        simValueM1D = FloatM1D(rowNumPins, rowSimValue[rowNo]);
                    }
                    VI.MeasureVAverage(rowPins, lValue, simValueM1D);
                    lValue.SetUnits("V");
                }
            }
            else {
                if (DCMeasure::debugDCMeasureSureTest) std::cout << "DCMeasure: Using DCTest API" << std::endl;
                // Step 3: Perform the setup
                // No setup as there's no force voltage( How will DCTEST know Measure Type and Range?)

                // Step 4: Perform the measurement
                DCTEST.Measure(rowPins, MeasureMethodS(MEASURE_PARALLEL), OptimizationMethodS(OPTIMIZE_FOR_SPEED), VIConnectSequenceS(VI_NO_BREAK), Delay[rowNo], UTL_VOID, UnsignedM((unsigned) NumAverages[rowNo]), lValue, rowSimValue[rowNo]);
            }

            if (rowMeasureMethod[rowNo] == MV) SureTestHelpers::AutoDisconnectFomVM(rowPins);
            // Step 6: Send the results to output Values
            if (DCMeasure::debugDCMeasureSureTest) std::cout << ".... lValue: " << lValue << std::endl;
            lValueArray[rowNo] = lValue;
            if (!run_time_characterization) {
                SetRowValue(rowNo, lValue);
            }

            // Step 7: Perform the Datalog/Result processing
            TMResultM row_result= TM_NOTEST;
            if (rowLimitStructValid[rowNo]) {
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
                if (Method[rowNo] == MV) rowMRangeS.SetUnits("V");
                else if (Method[rowNo] == MI) rowMRangeS.SetUnits("A");
                std::ostringstream s;
                s << std::left << SureTestHelpers::GetTag(rowNo, "Pins") + ": ";
                s << "Executing on Pins: " << "\"" << SureTestHelpers::GetParameter(rowNo, "Pins") << "\"" << " with Method: " << (rowMeasureMethod[rowNo] == MV ? "MV" : "MI") << ", Comment: " << (comments[rowNo] == UTL_VOID ? StringS("") : comments[rowNo]) << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using NumAverages: " << NumAverages[rowNo] << " (" << SureTestHelpers::GetParameter(rowNo, "NumAverages") << ")" << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using MeasureRange: " << rowMRangeS << " (" << SureTestHelpers::GetParameter(rowNo, "MeasureRange") << ")" << std::endl;
                s << std::setw(tabWidth) << ' ' << "Using Delay: " << (Delay[rowNo] == UTL_VOID ? zeroTime : Delay[rowNo]) << " (" << SureTestHelpers::GetParameter(rowNo, "Delay") << ")" << std::endl;
                WriteDebugTrace(s.str());
            }

            lastExecutedRowNo = rowNo;
            // After execution of any row, call breakpoint
            if (!run_time_characterization)  {
                Breakpoint(rowNo);
            }

            return row_result;
        }

        // ---------------------------------------------------------------------------

        void DCMeasure::Debug(const IntS &rowNo, const BoolS &executeRow)
        {
            StringS footNote = "";
            if (executeRow) {
                DoExecuteRow(values, rowNo, false);
               footNote = "Display of additional debug information is not yet supported";
            }

            if (rowNo != lastExecutedRowNo) {
                Figure("DCMeasure", "Basic Data").reset().html("Debug information can be displayed only for the most recently executed row");
            }

            if (rowNo == lastExecutedRowNo) {
                SureTestHelpers::DisplayBasicData(Pins[rowNo], rowNo, "DCMeasure", "Basic Data", footNote, { "ForceType", "ConnectMode", "GateState", "ForceValue", "ForceRange", "ClampMin", "ClampMax", "MeasureRange", "MeasureDelay", "NumAverages", "MeasuredValue" }, Delay[rowNo], static_cast<const FloatM1D&>(values[rowNo]));
            }
            FlushDataAnalysisTool();
        }

        // ---------------------------------------------------------------------------

        TM_RETURN DCMeasure::Execute(const BoolS& /* isShmoo */)
        {
            if (DCMeasure::debugDCMeasureSureTest) std::cout << "DCMeasure::Execute() called" << std::endl;
            TMResultM test_result = TM_NOTEST;

            if (RunTime.ResetPressed()) {
                return TM_HAS_RESULT;
            }

            // Step 1: Reset the output parameters at start of execute
            results.Resize(numExecuteRows, TM_NOTEST, SV_CONTENT_LOSE);
            values.Resize(numExecuteRows, UTL_VOID, SV_CONTENT_LOSE);

            // RunTime.Breakpoint("AfterSetup", (StringS) FormatBreakpointMessage(RunTime.GetActiveTest().GetName(), "AfterSetup", "DCMeasure", "", UTL_VOID));

            // Step 2: Do actual execution of SureTest
            run_time_characterization = false;
            test_result = DoExecute(values);

            return TM_HAS_RESULT;
        }

        // ---------------------------------------------------------------------------

        TM_RETURN DCMeasure::ExecuteRow(const IntS& rowNo, const BoolS& isShmoo)
        {
            DoExecuteRow(values, rowNo, isShmoo);
            return TM_HAS_RESULT;
        }

        // ---------------------------------------------------------------------------

        BoolM DCMeasure::ParamCheck()
        {
            if (DCMeasure::debugDCMeasureSureTest) std::cout << "DCMeasure::ParamCheck() called" << std::endl;
            lastExecutedRowNo = -1;
            StringS error_message;

            isSimulator = (! RunTime.ConnectedToTester());
            // Validate that atleast a single execute row is present (irrespective of its enable state)
            numExecuteRows = enables.GetSize();
            if (numExecuteRows == 0) {
                error_message = "DCMeasure: No valid execution rows found.";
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
                                IO.Print(error_message, "DCMeasure: Unsupported instrument Pins usage detected for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedInstruments));
                                ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                                return false;
                            }
                            else {
                                bool hasDigitalPinType = Pins[rowNo].VerifyBasicTypes(SupportedDigitalPinTypes);
                                bool hasVIPinType      = Pins[rowNo].VerifyBasicTypes(SupportedVIPinTypes);
                                if ((!hasDigitalPinType) && (!hasVIPinType)) {
                                    IO.Print(error_message, "DCMeasure: Mix of DIGITAL_PIN type and VI_PIN type detected for Pins of Execute row: %d. All pins must be of the same type.", IntS(rowNo));
                                    ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                                    return false;
                                }
                            }
                        }
                        else {
                            IO.Print(error_message, "DCMeasure: Pins required for Execute row: %d. Supported instruments: %s.", IntS(rowNo), SureTestHelpers::SupportedInstrumentsToStringS(SupportedInstruments));
                            ERR.ReportError(ERR_INVALID_PIN, error_message, Pins, rowNo, NO_SITES, Pins[rowNo]);
                            return false;
                        }
                    }
                    // Validate Method parameter
                    if (Method.Valid()) {
                        if (Method[rowNo] == UTL_VOID) {
                            IO.Print(error_message, "DCMeasure: Method is not specified or is empty for Execute row: %d. A valid Method of ST_DCMethod type is required.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Method, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                    }
                    // Validate NumAverages parameter
                    if (NumAverages.Valid()) {
                        if ((NumAverages[rowNo] == UTL_VOID) || (NumAverages[rowNo] < 1)) {
                            IO.Print(error_message, "DCMeasure: NumAverages is not specified or is empty for Execute row: %d. A valid NumAverages (>= 1) is required.", IntS(rowNo));
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, NumAverages, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        // Check for parameter/validation error by physical driver
                        VI.SetMeasureSamples(Pins[rowNo], (unsigned)NumAverages[rowNo]);
                    }

                    // Validate MeasureRange parameter (if given)
                    if (MeasureRange.Valid()) {
                        if (MeasureRange[rowNo] != UTL_VOID) {
                            if ((Method[rowNo] == MV) && (MeasureRange[rowNo].GetUnits() != "V")) {
                                IO.Print(error_message, "DCMeasure: Invalid MeasureRange type detected for Execute row: %d. MeasureRange must be of type Volt(V) for Method MV.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureRange, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            else if ((Method[rowNo] == MI) && (MeasureRange[rowNo].GetUnits() != "A")) {
                                IO.Print(error_message, "DCMeasure: Invalid MeasureRange type detected for Execute row: %d. MeasureRange must be of type Ampere(A) for Method MI.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureRange, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            // Check for parameter/validation error by physical driver
                            if (Method[rowNo] == MV) VI.SetMeasureVRange(Pins[rowNo], MeasureRange[rowNo]);
                            else if (Method[rowNo] == MI) VI.SetMeasureIRange(Pins[rowNo], MeasureRange[rowNo]);
                        }
                    }

                    // Validate Measure Delay parameter (if given)
                    if (Delay.Valid()) {
                        if (Delay[rowNo] != UTL_VOID) {
                            if (Delay[rowNo].GetUnits() != "s") {
                                IO.Print(error_message, "DCMeasure: Invalid Delay type detected for Execute row: %d. Delay must be of type Seconds (s).", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Delay, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            if (Delay[rowNo] < 0) {
                                IO.Print(error_message, "DCMeasure: Invalid Delay detected for Execute row: %d. A valid Delay (>= 0s) is required.", IntS(rowNo));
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
                                IO.Print(error_message, "DCMeasure: Invalid LimitStruture detected for Execute row: %d.", IntS(rowNo));
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LimitStructure, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                            if (Method[rowNo] == MI) {
                                if (!SureTestHelpers::CheckUnits(limitStruct.GetUnits(), "A")) {
                                    IO.Print(error_message, "DCMeasure: Units in LimitStruture must be of type \"A\". Execute row: %d.", IntS(rowNo));
                                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LimitStructure, rowNo, NO_SITES, UTL_VOID);
                                    return false;
                                }
                            }
                            if (Method[rowNo] == MV) {
                                if (!SureTestHelpers::CheckUnits(limitStruct.GetUnits(), "V")) {
                                    IO.Print(error_message, "DCMeasure: Units in LimitStruture must be of type \"V\". Execute row: %d.", IntS(rowNo));
                                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LimitStructure, rowNo, NO_SITES, UTL_VOID);
                                    return false;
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
        StringS DCMeasure::DisplayValue(const IntS& rowNo, const StringS &parameter) const
        {
            if (DCMeasure::debugDCMeasureSureTest) std::cout << "DisplayValue called for " << parameter << ", ActiveSites: " << ActiveSites << std::endl;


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

        DCMeasure::DCMeasure() :
            run_time_characterization(false), isSimulator(false), numPins(), maxNumPins(0), numExecuteRows(0),  lastExecutedRowNo(-1)
        {
            DCMeasure::debugDCMeasureSureTest = (getenv("DEBUG_SURE_TEST_DC_MEASURE") != NULL);
            use_vi_api = true; // use environment variable if DCTEST API is approved to be used           
            if (DCMeasure::debugDCMeasureSureTest) {
                std::cout << ">>>>>>>>>>>>>>>>> DCMeasure::DCMeasure() called <<<<<<<<<<<<" << std::endl;    
                if (use_vi_api) std::cout << "    DCMeasure: Using VI APIs" << std::endl;
                else std::cout << "    DCMeasure: Using DCTest APIs" << std::endl;
            }

            // Inherited parameters, "tooltip", "description" update (as required)
            SetParameterAttribute("Value", "description", "Value - The return value of the measurement using a floating-point type (with units set to 'A' for MI and 'V' for MV measurements) for the executed row; otherwise set to UTL_VOID.");

            StringS text_field;

            AddInputParameter(Pins, "Pins");
            text_field = "The power supply pins to be measured";
            SetParameterAttribute("Pins", "tooltip", text_field);
            text_field = "Pins - A required PinML expression that specifies the list of pins to be measured.";
            SetParameterAttribute("Pins", "description", text_field);

            AddInputParameter(Method, "Method", "ST_DCMethod:MV");
            text_field = "Selects MV or MI measurement";
            SetParameterAttribute("Method", "tooltip", text_field);
            text_field = "Method - ST_DCMethod expression selects test execution type.<br>";
            text_field += "Available types are:";
            text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Method</b></td></tr>";
            text_field += "<tr><td>MV</td><td>Measure voltage at the device pin</td></tr>";
            text_field += "<tr><td>MI</td><td>Measure current at the device pin</td></tr></table>";
            text_field += "The default value for this parameter is MV.";
            SetParameterAttribute("Method", "description", text_field);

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

        // ---------------------------------------------------------------------------

    }  // namespace SureTest
}  // namespace UTL
