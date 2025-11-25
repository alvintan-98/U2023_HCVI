/*************************************************************************\
* (c) Copyright 2020-2020, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit tests all the functionality of the HMM driver.
// The test should work with both RF32 and RedDragon underneath HMM.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.

#include "RunTimeData.hxx"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"

// TODO items:
// -----------
// - Tolerance (delta error for level checking) is currently set to 1 dBm on WDSP and 5 dBm on DIGHB.
// - ToleranceOverride operator variable must be enabled for Tolerance to be used. Otherwise the tolerances
//   above will be used. 
// - Operator variable EnableCalibrationChecks is currently defaulted to FALSE. If turned on, this enables the
//   ReadTimeDomain/ReadFrequencyDomain API's with RF_DATA_CALIBRATED option.
//   As explained in info copied from API Help doc for ReadTimeDomain, RF_DATA_CALIBRATED requires FIR filter.
//   Since FIR filter is not yet implemented for WDSP, this is not supported yet
//
//   When RF_DATA_CALIBRATED calibrated data is selected, the system calibrates the amplitude of the time domain 
//   signal by applying an FIR filter to the data. The FIR filter has a settling time dependent on the length of 
//   the filter. The software uses the last M points of the signal to pre-load the filter, so that when the first 
//   data point is shifted through, the output is already in steady state with no filter delay, for signals which 
//   are periodic.

using namespace UTL;
using namespace LTXC;

namespace {
    bool autoCalLoadboardOpened(false);
    bool HUTDebug(false);
    bool enableCalChecks(true);
    double error(3.5);
    bool isWDSP(false); //So we can distinguish between RF32/DigHB and RedDragon/WDSP

    bool boolVar(const char* name, bool result = true)
    {
        OpVar opVar = OpVar::Find(name);
        if (opVar.Valid()) {
            const Expression expr = opVar.GetContent();
            if (expr.GetType() == SV_BOOL) {
                result = bool(expr.GetBoolValue()[*ActiveSites.Begin()]);
            }
        }
        return result;
    }

    int32_t intVar(const char* name, int result = 0)
    {
        OpVar opVar = OpVar::Find(name);
        if (opVar.Valid()) {
            const Expression expr = opVar.GetContent();
            if (expr.GetType() == SV_INT) {
                result = int32_t(expr.GetIntValue()[*ActiveSites.Begin()]);
            }
        }
        return result;
    }

    double floatVar(const char* name, double result = 0)
    {
        OpVar opVar = OpVar::Find(name);
        if (opVar.Valid()) {
            const Expression expr = opVar.GetContent();
            if (expr.GetType() == SV_FLOAT) {
                result = double(expr.GetFloatValue()[*ActiveSites.Begin()]);
            }
        }
        return result;
    }

    int32_t verboseLevel()
    {
        static char *tmp = getenv("VERBOSE");
        int32_t verboseLevel = intVar("Verbose");

        if (tmp)
            verboseLevel = max(verboseLevel, (int32_t) strtol(tmp, 0, 10));

        return verboseLevel;
    }

    bool TestHeader(std::string testName)
    {
        std::cout << "================================================================" << std::endl;

        if (boolVar(testName.c_str(), true)) {
            std::ostringstream stm;
            stm << "TEST(" << testName << ") begin";
            std::cout << stm.str() << std::endl;
        }
        else {
            std::cout << "TEST(" << testName << ") skipping... The test is disabled." << std::endl;
            return false;
        }
        return true;
    }

    void subTestHeader(std::string const &str, int level = 2) {
        if (verboseLevel() >= level) {
            static char const padding[] = "----";
            std::string pad(padding);
            for (int idx(2); idx < level; ++idx)
              pad += padding;
            std::ostringstream stm;
            stm << "  " << pad << " " << str << " " << pad;
            std::cout << stm.str() << std::endl;
        }
    }
} // end namespace

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Test_SetupHUT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_SetupHUT)
{
    if (!TestHeader("Test_SetupHUT"))
        return;
    SetUnitTestCheckAdvisory(true);

    // set up info from operator variables
    HUTDebug = getenv("HMM_HUT_DEBUG") || boolVar("ShowDebugInfo");
    enableCalChecks = boolVar("EnableCalibrationChecks", true);

    if (HUTDebug)
        std::cout << "ShowDebugInfo is TRUE." << std::endl;
    std::cout << "Calibration checks are turned " << (enableCalChecks ? "ON." : "OFF.") << std::endl;

    // open loadboard
    RFAutoCalStatusS openStatus(RF.OpenAutoCalLoadBoard(false));
    CHECK_EQUAL(openStatus, RF_AUTOCAL_OK);
    if (openStatus == RF_AUTOCAL_OK) {
        autoCalLoadboardOpened = true;
        StringS serialNum(RF.GetAutoCalLoadBoardSerial());
        std::ostringstream stm;
        stm << "HMM Autocal Loadboard successfully opened. Loadboard Serial Number: " << serialNum;
        subTestHeader(stm.str().c_str(), 3);
    }
    else {
        autoCalLoadboardOpened = false;
        std::cout << "---------------------------------------------------------------------" << std::endl
                  << "HMM Autocal Loadboard not found. Loadboard is required to run HMM HUT" << std::endl
                  << "---------------------------------------------------------------------" << std::endl;
    }

    //Set isWDSP
    // Check if configuration has WDSP or DigHB
    static int dig_slots[] = { 10, 11, 12, 13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53,
                               77, 78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117 };
    BoolS slot_valid;
    BoardInfoStruct bd; 
    for (int ii = 0; ii < sizeof(dig_slots)/sizeof(dig_slots[0]); ii++) {
            bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, dig_slots[ii], slot_valid);
            if (slot_valid == true && (bd.PartName == "WDSP" || bd.PartName == "WDSP_DIG" || bd.PartName == "WDSPDIG"))
            { 
                isWDSP = true;
                break;
            }
    }


    bool forceToleranceOverride = boolVar("ToleranceOverride", false);

    if (forceToleranceOverride)
        error = floatVar("Tolerance", 5.0);
    else
    {
        if (isWDSP) error = 1.5;
        else error = 5.0;
    }

    std::cout << "ToleranceOverride is: " << (forceToleranceOverride ? "true" : "false") << std::endl;
    std::cout << "Delta error is set to " << error << " dBm." << std::endl;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureHarmonic
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct MeasureHarmonicTestStruct {
    double level;
    double frequency;
    unsigned harmonic;
    double band;
    unsigned int avgs;
    std::string title;
};

TEST(Test_SetMeasureHarmonic)
{
    if (!TestHeader("Test_SetMeasureHarmonic"))
        return;
    if (autoCalLoadboardOpened == false) {
        std::cout << "Test_SetMeasureHarmonic cannot be run without autocal loadboard. Skipping test." << std::endl;
        return;
    }

    RF.SetAutoCalLoadBoardExternalSourceOn();

    bool isMeasureExtended(false);

    std::vector<PinML> msrPins = { "hmm1", "hmm3", "hmm5", "hmm7", "hmm1+hmm3", "hmm5+hmm7", "hmm1+hmm3+hmm5+hmm7" };
    for (auto msrPin : msrPins) {
        std::ostringstream stm0;
        stm0 << "Testing Measure pin " << msrPin;
        subTestHeader(stm0.str().c_str(), 2);

        vector<MeasureHarmonicTestStruct> tests = {
	     //     level     freq  harm  band  avgs        title
            {   10.0,      2e9,   2,  1e3,  16,  "---   10dBm 2.0GHz 2nd Harmonic uses RF ------------------------------------------"},
            {   10.0,      3e9,   2,  1e3,  16,  "---   10dBm 3.0GHz 2nd Harmonic uses RF ------------------------------------------"},
            {   10.0,  8.2e9/2,   2,  1e3,  16,  "---   10dBm 4.1GHz 2nd Harmonic uses RF ------------------------------------------"},
            {  -10.0,  8.5e9/2,   2,  1e3,  16,  "---  -10dBm 4.3GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0,  9.0e9/2,   2,  1e3,  16,  "---  -10dBm 4.5GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0,  9.5e9/2,   2,  1e3,  16,  "---  -10dBm 4.8GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 10.0e9/2,   2,  1e3,  16,  "---  -10dBm 5.0GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 10.5e9/2,   2,  1e3,  16,  "---  -10dBm 5.3GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 11.0e9/2,   2,  1e3,  16,  "---  -10dBm 5.5GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 11.5e9/2,   2,  1e3,  16,  "---  -10dBm 5.8GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 12.0e9/2,   2,  1e3,  16,  "---  -10dBm 6.0GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 12.5e9/2,   2,  1e3,  16,  "---  -10dBm 6.3GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 13.0e9/2,   2,  1e3,  16,  "---  -10dBm 6.5GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 13.5e9/2,   2,  1e3,  16,  "---  -10dBm 6.8GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 14.0e9/2,   2,  1e3,  16,  "---  -10dBm 7.0GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 14.5e9/2,   2,  1e3,  16,  "---  -10dBm 7.3GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 15.0e9/2,   2,  1e3,  16,  "---  -10dBm 7.5GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 15.5e9/2,   2,  1e3,  16,  "---  -10dBm 7.8GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 16.0e9/2,   2,  1e3,  16,  "---  -10dBm 8.0GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 16.5e9/2,   2,  1e3,  16,  "---  -10dBm 8.3GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 17.0e9/2,   2,  1e3,  16,  "---  -10dBm 8.5GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 17.5e9/2,   2,  1e3,  16,  "---  -10dBm 8.8GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 18.0e9/2,   2,  1e3,  16,  "---  -10dBm 9.0GHz 2nd Harmonic uses HMM -----------------------------------------"},
            {  -10.0,  8.5e9/3,   3,  1e3,  16,  "---  -10dBm 2.8GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0,  9.0e9/3,   3,  1e3,  16,  "---  -10dBm 3.0GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0,  9.5e9/3,   3,  1e3,  16,  "---  -10dBm 3.2GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 10.0e9/3,   3,  1e3,  16,  "---  -10dBm 3.3GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 10.5e9/3,   3,  1e3,  16,  "---  -10dBm 3.5GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 11.0e9/3,   3,  1e3,  16,  "---  -10dBm 3.7GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 11.5e9/3,   3,  1e3,  16,  "---  -10dBm 3.8GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 12.0e9/3,   3,  1e3,  16,  "---  -10dBm 4.0GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 12.5e9/3,   3,  1e3,  16,  "---  -10dBm 4.2GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 13.0e9/3,   3,  1e3,  16,  "---  -10dBm 4.3GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 13.5e9/3,   3,  1e3,  16,  "---  -10dBm 4.5GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 14.0e9/3,   3,  1e3,  16,  "---  -10dBm 4.7GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 14.5e9/3,   3,  1e3,  16,  "---  -10dBm 4.8GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 15.0e9/3,   3,  1e3,  16,  "---  -10dBm 5.0GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 15.5e9/3,   3,  1e3,  16,  "---  -10dBm 5.2GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 16.0e9/3,   3,  1e3,  16,  "---  -10dBm 5.3GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 16.5e9/3,   3,  1e3,  16,  "---  -10dBm 5.5GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 17.0e9/3,   3,  1e3,  16,  "---  -10dBm 5.7GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 17.5e9/3,   3,  1e3,  16,  "---  -10dBm 5.8GHz 3rd Harmonic uses HMM -----------------------------------------"},
            {  -10.0, 18.0e9/3,   3,  1e3,  16,  "---  -10dBm 6.0GHz 3rd Harmonic uses HMM -----------------------------------------"},
        };

        for (int ii(0); ii < tests.size(); ++ii) {
            const double level(tests[ii].level), freq(tests[ii].frequency), band(tests[ii].band);
            const unsigned harm(tests[ii].harmonic), averages(tests[ii].avgs);
            subTestHeader(tests[ii].title, 3);
            
            FloatM1D freqs(msrPin.GetNumPins(), freq);
            FloatM1D bands(msrPin.GetNumPins(), band);
            FloatM1D harmFreqs(msrPin.GetNumPins(), freq*harm);
            FloatM1D levels(msrPin.GetNumPins(), level);

            if (freq * harm < 8.5e9) {
                isMeasureExtended = false;
                RF.DefineSetup("setMeasureHarmonicSetup", msrPin, RF_MEASURE);
            }
            else {
                isMeasureExtended = true;
                RF.DefineSetup("setMeasureHarmonicSetup", msrPin, RF_MEASURE_EXTENDED);
            }
            RF.ResolveSetup("setMeasureHarmonicSetup");

            RF.SetAutoCalLoadBoardExternalSource(level, freq*harm);

            // get loadboard calfactor
            FloatM2D calFacts;
            RF.ReadAutoCalLoadBoardFactors(msrPin, RF_AUTOCAL_EXTERNAL_SOURCE, harmFreqs, calFacts, UTL_VOID);
            FloatM1D targetLevel(msrPin.GetNumPins());
            for (int i = 0; i < msrPin.GetNumPins(); i++)
                targetLevel.SetValue(i, level + (MATH.Log(calFacts[SITE_1][i][2]*calFacts[SITE_1][i][2] + calFacts[SITE_1][i][3]*calFacts[SITE_1][i][3] + 1e-21) * 10.0));

            RF.SetMeasureHarmonic(msrPin, targetLevel, freqs, harm, bands, averages);
            RF.Prepare();
            RF.StartMeasure(msrPin);

            BoolM1D timeout = RF.Wait(msrPin);
            CHECK_EQUAL(BoolM(false), timeout);
            if (!(timeout.AnyEqual(true))) {
                // read power
                subTestHeader("RF.ReadPower", 4);
                FloatM1D powerData;
                RF.ReadPower(msrPin, powerData, UTL_VOID);
                if (HUTDebug)
                    std::cout << "Data from ReadPower: " << powerData << std::endl;

                // read time domain
                subTestHeader("RF.ReadTimeDomain", 4);
                FloatM2D dataRaw, dataCal;
                RF.ReadTimeDomain(msrPin, RF_DATA_RAW, dataRaw, UTL_VOID);
                if (HUTDebug)
                    std::cout << "Data from ReadTimeDomain (Raw): " << dataRaw << std::endl;

                // read frequency domain
                subTestHeader("RF.ReadFrequencyDomain", 4);
                FloatM2D dataFft, dataPfft, dataLogDbm, dataLogDbc, dataCalFft, dataCalPfft, dataCalLogDbm, dataCalLogDbc;
                RF.ReadFrequencyDomain(msrPin, RF_FFT, RF_DATA_RAW, dataFft, UTL_VOID);
                RF.ReadFrequencyDomain(msrPin, RF_POWER_FFT, RF_DATA_RAW, dataPfft, UTL_VOID);
                RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_RAW, dataLogDbm, UTL_VOID);
                RF.ReadFrequencyDomain(msrPin, RF_LOG_DBC, RF_DATA_RAW, dataLogDbc, UTL_VOID);
                if (HUTDebug) {
                    std::cout << "Data from ReadFrequencyDomain (Raw) RF_FFT: " << dataFft << std::endl;
                    std::cout << "                              RF_POWER_FFT: " << dataPfft << std::endl;
                    std::cout << "                                RF_LOG_DBM: " << dataLogDbm << std::endl;
                    std::cout << "                                RF_LOG_DBC: " << dataLogDbc << std::endl;
                }

                if (enableCalChecks) {
                    RF.ReadTimeDomain(msrPin, RF_DATA_CALIBRATED, dataCal, UTL_VOID);
                    RF.ReadFrequencyDomain(msrPin, RF_FFT, RF_DATA_CALIBRATED, dataCalFft, UTL_VOID);
                    RF.ReadFrequencyDomain(msrPin, RF_POWER_FFT, RF_DATA_CALIBRATED, dataCalPfft, UTL_VOID);
                    RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_CALIBRATED, dataCalLogDbm, UTL_VOID);
                    RF.ReadFrequencyDomain(msrPin, RF_LOG_DBC, RF_DATA_CALIBRATED, dataCalLogDbc, UTL_VOID);
                    if (HUTDebug) {
                        std::cout << "Data from ReadTimeDomain (Cal): " << dataCal << std::endl;
                        std::cout << "Data from ReadFrequencyDomain (Cal) RF_FFT: " << dataCalFft << std::endl;
                        std::cout << "                              RF_POWER_FFT: " << dataCalPfft << std::endl;
                        std::cout << "                                RF_LOG_DBM: " << dataCalLogDbm << std::endl;
                        std::cout << "                                RF_LOG_DBC: " << dataCalLogDbc << std::endl;
                    }
                }
                
                int pinCount = 0;
                for (PinMLIter pItr(msrPin.Begin()); !pItr.End(); ++pItr) {
                    PinM pin(*pItr);

                    // get bin #
                    const int bin(RF.GetMeasureBin(pin)[SITE_1]);
    
                    // get calfactors
                    FloatM readCalFacts; 
                    RF.ReadCalFactorsRF(pin, readCalFacts);
                    double rfCal = readCalFacts[SITE_1];
                    double rfGain = RF.GetMeasureRFGain(pin)[SITE_1];
                    double ifGain = RF.GetMeasureIFGain(pin)[SITE_1];
                    if (HUTDebug)
                        std::cout << "rfCal = " << rfCal << ", rfGain = " << rfGain << ", ifGain = " << ifGain << std::endl;
                    CHECK_CLOSE(rfCal, -(rfGain + ifGain), 1e-3);
    
                    // check ReadPower
                    CHECK_CLOSE(targetLevel[pinCount], powerData[SITE_1][pinCount], error);
    
                    // check ReadTimeDomain
                    FloatS fftDataRaw = MATH.PowerFFT(dataRaw[SITE_1][pinCount])[bin];
                    FloatS complexData = MATH.ComplexPowerFFT(dataRaw[SITE_1][pinCount])[bin];
    
                    double calcPower = MATH.Log(10.0 * fftDataRaw + 1e-21) * 10.0 - rfGain - ifGain;
                    double calcPowerComplex = MATH.Log(10.0 * complexData + 1e-21) * 10.0 - rfGain - ifGain;
                    if (isWDSP) {
                        CHECK_CLOSE(targetLevel[pinCount], isMeasureExtended ? calcPower : calcPowerComplex, error);
                    }
                    else {
                        CHECK_CLOSE(targetLevel[pinCount], calcPower, error);
                    }
    
                    // check ReadFrequencyDomain
                    CHECK_CLOSE(targetLevel[pinCount], MATH.Log(FloatS(10.0 * (dataFft[SITE_1][pinCount][bin*2]*dataFft[SITE_1][pinCount][bin*2] + dataFft[SITE_1][pinCount][bin*2+1]*dataFft[SITE_1][pinCount][bin*2+1]) + 1e-21)) * 10.0- rfGain - ifGain, error);
                    CHECK_CLOSE(targetLevel[pinCount], MATH.Log(FloatS(10.0 * dataPfft[SITE_1][pinCount][bin] + 1e-21)) * 10.0 - rfGain - ifGain, error);
                    CHECK_CLOSE(targetLevel[pinCount], dataLogDbm[SITE_1][pinCount][bin] - rfGain - ifGain, error);
                    // MK spr188628: at 8.5GHz HMM attenuates tone of interest below DC component when using RF_MEASURE_EXTENDED path
                    if (freq * harm != 8.5e9 || !isMeasureExtended) CHECK_CLOSE(0.0, dataLogDbc[SITE_1][pinCount][bin], 0.0);
    
                    if (enableCalChecks) {
                        // check ReadTimeDomain
                        FloatS fftDataCal = isMeasureExtended ?  MATH.PowerFFT(dataCal[SITE_1][pinCount])[bin] : MATH.ComplexPowerFFT(dataCal[SITE_1][pinCount])[bin]; 
                        CHECK_CLOSE(targetLevel[pinCount], MATH.Log(10.0 * fftDataCal + 1e-21) * 10.0, error);
    
                        // check ReadFrequencyDomain
                        CHECK_CLOSE(targetLevel[pinCount], MATH.Log(FloatS(10.0 * (dataCalFft[SITE_1][pinCount][bin*2]*dataCalFft[SITE_1][pinCount][bin*2] + dataCalFft[SITE_1][pinCount][bin*2+1]*dataCalFft[SITE_1][pinCount][bin*2+1]) + 1e-21)) * 10.0, error);
                        CHECK_CLOSE(targetLevel[pinCount], MATH.Log(FloatS(10.0 * dataCalPfft[SITE_1][pinCount][bin] + 1e-21)) * 10.0, error);
                        CHECK_CLOSE(targetLevel[pinCount], dataCalLogDbm[SITE_1][pinCount][bin], error);
                        // MK spr188628: at 8.5GHz HMM attenuates tone of interest below DC component when using RF_MEASURE_EXTENDED path
                        if (freq * harm != 8.5e9 || !isMeasureExtended) CHECK_CLOSE(0.0, dataCalLogDbc[SITE_1][pinCount][bin], 0.0);
                    }                    
                    pinCount++;
                }
            }
        } // end test loop
        RF.DeleteSetup("setMeasureHarmonicSetup");
    } // end pin loop
    RF.SetAutoCalLoadBoardExternalSourceOff();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureUser
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct MeasureUserTestStruct {
    double level;
    double frequency;
    int harm;
    double offset[2];
    RF_FILTER_TYPE filt;
    double filtFreq;
    RF_PERFORMANCE perf;
    RF_SYNC_MODE sync;
    int complex;
    std::string title;
};

TEST(Test_SetMeasureUser)
{
    if (!TestHeader("Test_SetMeasureUser"))
        return;
    if (autoCalLoadboardOpened == false) {
        std::cout << "Test_SetMeasureHarmonic cannot be run without autocal loadboard. Skipping test." << std::endl;
        return;
    }

    RF.SetAutoCalLoadBoardExternalSourceOn();

    std::vector<PinML> msrPins = { "hmm1", "hmm3", "hmm5", "hmm7", "hmm1+hmm3", "hmm5+hmm7", "hmm1+hmm3+hmm5+hmm7" };
    for (auto msrPin : msrPins) {
        std::ostringstream stm0;
        stm0 << "Testing Measure pin " << msrPin;
        subTestHeader(stm0.str().c_str(), 2);
        RF.DefineSetup("setMeasureUserSetup", msrPin, RF_MEASURE_EXTENDED);
        RF.ResolveSetup("setMeasureUserSetup");
        RF.SelectSetup("setMeasureUserSetup");

        vector<MeasureUserTestStruct> tests = {
        //    level     freq  harm  offset                filter                filt  perf                           sync                       complex  title
            {   0.0,   5.0e9, 3,    { 1.101e6, 1.125e6 }, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  0,       "-----   0dBm 5.0GHz 2nd Harm, ------------ 50MHz LP Filter ---------------------------------"},
            {  -5.0,   5.0e9, 3,    { 1.101e6, 1.125e6 }, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  0,       "-----  -5dBm 5.0GHz 2nd Harm, ------------ 50MHz LP Filter ---------------------------------"},
            { -10.0,   5.0e9, 3,    { 1.101e6, 1.125e6 }, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  0,       "----- -10dBm 5.0GHz 2nd Harm, ------------ 50MHz LP Filter ---------------------------------"},
            {   0.0,   5.5e9, 3,    { 1.101e6, 1.125e6 }, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  0,       "-----   0dBm 5.5GHz 2nd Harm, --------------------------------------------------------------"},
            {  -5.0,   5.5e9, 3,    { 1.101e6, 1.125e6 }, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  0,       "-----  -5dBm 5.5GHz 2nd Harm, --------------------------------------------------------------"},
            { -10.0,   5.5e9, 3,    { 1.101e6, 1.125e6 }, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  0,       "----- -10dBm 5.5GHz 2nd Harm, --------------------------------------------------------------"},
            { -10.0,   4.0e9, 3,    { 1.101e6, 1.125e6 }, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  0,       "------------ 4.0GHz 3rd Harm, 1.200MHz IF, -------------------------------------------------"},
            { -10.0,   4.0e9, 3,    { 1.101e6, 1.125e6 }, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  0,       "----------------------------- 1.101MHz IF, 50MHz LP Filter ---------------------------------"},
            { -10.0,   4.0e9, 3,    { 1.101e6, 1.125e6 }, RF_FILTER_LOW_PASS,  201e6, RF_PERFORMANCE_HIGH_SNR,       RF_SYNC_MODE_SYNCHRONOUS,  0,       "------------------------------------------ 201MHz LP Filter, High SNR ----------------------"},
            { -10.0,   4.0e9, 3,    { 1.101e6, 1.125e6 }, RF_FILTER_LOW_PASS,  201e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS, 0,       "-----------------------------------------------------------, High Linearity, Asynchronous --"},/*
            { -10.0,  4.45e9, 2,    {    40e6,    40e6 }, RF_FILTER_LOW_PASS,  200e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  1,       "-DDC- -10dbm 4.45 GHz 2nd Harm -------------------------------------------------------------"},
            { -10.0,  4.45e9, 3,    {    40e6,    40e6 }, RF_FILTER_LOW_PASS,  200e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  1,       "------------ 4.45 GHz 3rd Harm -------------------------------------------------------------"},
            { -10.0,  4.70e9, 2,    {    40e6,    40e6 }, RF_FILTER_LOW_PASS,  200e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  1,       "------------ 4.70 GHz 2nd Harm -------------------------------------------------------------"},
            { -10.0,  4.70e9, 3,    {    40e6,    40e6 }, RF_FILTER_LOW_PASS,  200e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  1,       "------------ 4.70 GHz 3rd Harm -------------------------------------------------------------"},
            { -10.0,  4.95e9, 2,    {    40e6,    40e6 }, RF_FILTER_LOW_PASS,  200e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  1,       "------------ 4.95 GHz 2nd Harm -------------------------------------------------------------"},
            { -10.0,  4.95e9, 3,    {    40e6,    40e6 }, RF_FILTER_LOW_PASS,  200e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  1,       "------------ 4.95 GHz 3rd Harm -------------------------------------------------------------"},*/
        };

        for (int ii(0); ii < tests.size(); ++ii) {
            const double level(tests[ii].level), freq(tests[ii].frequency), offset(tests[ii].offset[isWDSP ? 1 : 0]), filtFreq(tests[ii].filtFreq);
            const unsigned harm(tests[ii].harm);
            subTestHeader(tests[ii].title, 3);

            FloatM1D freqs(msrPin.GetNumPins(), freq);
            FloatM1D harmFreqs(msrPin.GetNumPins(), freq*harm);
            FloatM1D levels(msrPin.GetNumPins(), level);
            FloatM1D offsets(msrPin.GetNumPins(), offset);
            FloatM1D filtFreqs(msrPin.GetNumPins(), filtFreq);
            FloatM1D diplFreqs(msrPin.GetNumPins(), 400e6);

            RF.SetAutoCalLoadBoardExternalSource(level, freq*harm);

            // get loadboard calfactor
            FloatM2D calFacts;
            RF.ReadAutoCalLoadBoardFactors(msrPin, RF_AUTOCAL_EXTERNAL_SOURCE, harmFreqs, calFacts, UTL_VOID);
            FloatM1D targetLevel(msrPin.GetNumPins());
            for (int i = 0; i < msrPin.GetNumPins(); i++)
                targetLevel.SetValue(i, level + (MATH.Log(calFacts[SITE_1][i][2]*calFacts[SITE_1][i][2] + calFacts[SITE_1][i][3]*calFacts[SITE_1][i][3] + 1e-21) * 10.0));

            const bool isAsync(tests[ii].sync == RF_SYNC_MODE_ASYNCHRONOUS); // taken from Reddragon HUT

            FloatM1D adjustedTargetLevel = isAsync ? targetLevel - 1.76 : targetLevel;

            const double sampleRate(tests[ii].complex ? 11.52e6 : isWDSP ? 12e6 : 4.096e6), numberSamples(tests[ii].complex ? 57600 : isWDSP ? 12000 : 4096);
            if (tests[ii].complex) {
                RF.SetMeasureUser(msrPin, RF_REFLECTED, targetLevel, freqs, offsets, tests[ii].filt, filtFreqs, diplFreqs, tests[ii].perf, tests[ii].sync, harm);
                RF.SetDigitizer(msrPin, (FloatS)sampleRate, UnsignedS(numberSamples), (DSPFilterTypeS)DSP_FILTER_LOW_PASS, (FloatS)900.0e6, RF_HIGH_PRECISION, UnsignedS(1), RF_AVERAGE_UTP, UnsignedS(1), FloatM(offset), RF_LO_FREQUENCY, FloatM(offset));
            }
            else {
                RF.SetMeasureUser(msrPin, RF_REFLECTED, targetLevel, freqs, offsets, tests[ii].filt, filtFreqs, UTL_VOID, tests[ii].perf, tests[ii].sync, harm);
                RF.SetDigitizer(msrPin, sampleRate, numberSamples, 1);
            }

            RF.Prepare();
            RF.StartMeasure(msrPin);

            BoolM1D timeout = RF.Wait(msrPin);
            CHECK_EQUAL(BoolM(false), timeout);
            if (!(timeout.AnyEqual(true))) {
                // read power
                subTestHeader("RF.ReadPower", 4);
                FloatM1D powerData;
                RF.ReadPower(msrPin, powerData, UTL_VOID);
                if (HUTDebug)
                    std::cout << "Data from ReadPower: " << powerData << std::endl;

                // read power user
                subTestHeader("RF.ReadPowerUser", 4);
                FloatM1D powerUserData;
                RF.ReadPowerUser(msrPin, offset, powerUserData, UTL_VOID);
                if (HUTDebug)
                    std::cout << "Data from ReadPowerUser: " << powerUserData << " for: " << offset << std::endl;

                // read time domain
                subTestHeader("RF.ReadTimeDomain", 4);
                FloatM2D dataRaw, dataCal;
                FloatM1D simDataRaw(4096, 100.2), simDataCal(4096, 1.0);
                RF.ReadTimeDomain(msrPin, RF_DATA_RAW, dataRaw, simDataRaw);
                if (HUTDebug)
                    std::cout << "Data from ReadTimeDomain (Raw): " << dataRaw << std::endl;

                // read frequency domain
                subTestHeader("RF.ReadFrequencyDomain", 4);
                FloatM2D dataFft, dataPfft, dataLogDbm, dataLogDbc, dataCalFft, dataCalPfft, dataCalLogDbm, dataCalLogDbc;
                RF.ReadFrequencyDomain(msrPin, RF_FFT, RF_DATA_RAW, dataFft, UTL_VOID);
                RF.ReadFrequencyDomain(msrPin, RF_POWER_FFT, RF_DATA_RAW, dataPfft, UTL_VOID);
                RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_RAW, dataLogDbm, UTL_VOID);
                RF.ReadFrequencyDomain(msrPin, RF_LOG_DBC, RF_DATA_RAW, dataLogDbc, UTL_VOID);
                if (HUTDebug) {
                    std::cout << "Data from ReadFrequencyDomain (Raw) RF_FFT: " << dataFft << std::endl;
                    std::cout << "                              RF_POWER_FFT: " << dataPfft << std::endl;
                    std::cout << "                                RF_LOG_DBM: " << dataLogDbm << std::endl;
                    std::cout << "                                RF_LOG_DBC: " << dataLogDbc << std::endl;
                }

                if (enableCalChecks) {
                    RF.ReadTimeDomain(msrPin, RF_DATA_CALIBRATED, dataCal, simDataCal);
                    RF.ReadFrequencyDomain(msrPin, RF_FFT, RF_DATA_CALIBRATED, dataCalFft, UTL_VOID);
                    RF.ReadFrequencyDomain(msrPin, RF_POWER_FFT, RF_DATA_CALIBRATED, dataCalPfft, UTL_VOID);
                    RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_CALIBRATED, dataCalLogDbm, UTL_VOID);
                    RF.ReadFrequencyDomain(msrPin, RF_LOG_DBC, RF_DATA_CALIBRATED, dataCalLogDbc, UTL_VOID);
                    if (HUTDebug) {
                        std::cout << "Data from ReadTimeDomain (Cal): " << dataCal << std::endl;
                        std::cout << "Data from ReadFrequencyDomain (Cal) RF_FFT: " << dataCalFft << std::endl;
                        std::cout << "                              RF_POWER_FFT: " << dataCalPfft << std::endl;
                        std::cout << "                                RF_LOG_DBM: " << dataCalLogDbm << std::endl;
                        std::cout << "                                RF_LOG_DBC: " << dataCalLogDbc << std::endl;
                    }
                }

                int pinCount = 0;
                for (PinMLIter pItr(msrPin.Begin()); !pItr.End(); ++pItr) {
                    PinM pin(*pItr);

                    // get bin #
                    const int bin(RF.GetMeasureBin(pin)[SITE_1]);
    
                    // get calfactors
                    FloatM readCalFacts; 
                    RF.ReadCalFactorsRF(pin, readCalFacts);
                    double rfCal = readCalFacts[SITE_1];
                    double rfGain = RF.GetMeasureRFGain(pin)[SITE_1];
                    double ifGain = RF.GetMeasureIFGain(pin)[SITE_1];
                    if (HUTDebug)
                        std::cout << "rfCal = " << rfCal << ", rfGain = " << rfGain << ", ifGain = " << ifGain << std::endl;
                    CHECK_CLOSE(rfCal, -(rfGain + ifGain), 1e-3);
    
                    // check ReadPower
                    CHECK_CLOSE(targetLevel[pinCount], powerData[SITE_1][pinCount], error);
    
                    // check ReadPowerUser
                    CHECK_CLOSE(adjustedTargetLevel[pinCount], powerUserData[SITE_1][pinCount], error);
    
                    // check ReadTimeDomain
                    FloatS fftDataRaw = MATH.PowerFFT(dataRaw[SITE_1][pinCount])[bin];
                    CHECK_CLOSE(targetLevel[pinCount], MATH.Log(10.0 * fftDataRaw + 1e-21) * 10.0 - rfGain - ifGain, error);
    
                    // check ReadFrequencyDomain
                    CHECK_CLOSE(adjustedTargetLevel[pinCount], MATH.Log(FloatS(10.0 * (dataFft[SITE_1][pinCount][bin*2]*dataFft[SITE_1][pinCount][bin*2] + dataFft[SITE_1][pinCount][bin*2+1]*dataFft[SITE_1][pinCount][bin*2+1]) + 1e-21)) * 10.0- rfGain - ifGain, error);
                    CHECK_CLOSE(adjustedTargetLevel[pinCount], MATH.Log(FloatS(10.0 * dataPfft[SITE_1][pinCount][bin] + 1e-21)) * 10.0 - rfGain - ifGain, error);
                    CHECK_CLOSE(adjustedTargetLevel[pinCount], dataLogDbm[SITE_1][pinCount][bin] - rfGain - ifGain, error);
                    CHECK_CLOSE(0.0, dataLogDbc[SITE_1][pinCount][bin], 0.0);
    
                    if (enableCalChecks) {
                        // check ReadTimeDomain
                        FloatS fftDataCal = MATH.PowerFFT(dataCal[SITE_1][pinCount])[bin];
                        CHECK_CLOSE(targetLevel[pinCount], MATH.Log(10.0 * fftDataCal + 1e-21) * 10.0, error);
    
                        // check ReadFrequencyDomain
                        CHECK_CLOSE(adjustedTargetLevel[pinCount], MATH.Log(FloatS(10.0 * (dataCalFft[SITE_1][pinCount][bin*2]*dataCalFft[SITE_1][pinCount][bin*2] + dataCalFft[SITE_1][pinCount][bin*2+1]*dataCalFft[SITE_1][pinCount][bin*2+1]) + 1e-21)) * 10.0, error);
                        CHECK_CLOSE(adjustedTargetLevel[pinCount], MATH.Log(FloatS(10.0 * dataCalPfft[SITE_1][pinCount][bin] + 1e-21)) * 10.0, error);
                        CHECK_CLOSE(adjustedTargetLevel[pinCount], dataCalLogDbm[SITE_1][pinCount][bin], error);
                        CHECK_CLOSE(0.0, dataCalLogDbc[SITE_1][pinCount][bin], 0.0);
                    }
                    pinCount++;
                }
            }
        } // end test loop
        RF.DeleteSetup("setMeasureUserSetup");
    } // end pin loop
    RF.SetAutoCalLoadBoardExternalSourceOff();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Envelope Power
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct EnvelopePowerTestStruct {
    double sampleRate;
    int samples;
    std::string title;
};

TEST(Test_EnvelopePower)
{
    if (!TestHeader("Test_EnvelopePower"))
        return;
    if (autoCalLoadboardOpened == false) {
        std::cout << "Test_EnvelopePower cannot be run without autocal loadboard. Skipping test." << std::endl;
        return;
    }

    RF.SetAutoCalLoadBoardExternalSourceOn();

    std::vector<PinML> msrPins = { "hmm1", "hmm3", "hmm5", "hmm7", "hmm1+hmm3", "hmm5+hmm7", "hmm1+hmm3+hmm5+hmm7" };
    for (auto msrPin : msrPins) {
        std::ostringstream stm0;
        stm0 << "Testing Measure pin " << msrPin;
        subTestHeader(stm0.str().c_str(), 2);
        RF.DefineSetup("envelopePowerSetup", msrPin, RF_MEASURE_EXTENDED);
        RF.ResolveSetup("envelopePowerSetup");

        vector<EnvelopePowerTestStruct> testsRf32 = {
            {   4.09600e6,  4096,   "----- 4.096MHz 4096 samples ---------------------------------------"},
            {   8.19200e6,  8192,   "----- 8.192MHz 8192 samples ---------------------------------------"},
            {  12.00000e6,  12000,  "----- 12MHz 12k samples -------------------------------------------"},
            {  16.38400e6,  16384,  "----- 16.384MHz 16384 samples -------------------------------------"},
            {  32.76800e6,  32768,  "----- 32.768MHz 32768 samples -------------------------------------"},
            {  50.00000e6,  50000,  "----- 50MHz 50k samples -------------------------------------------"},
            {  60.00000e6,  60000,  "----- 60MHz 60k samples -------------------------------------------"},
            {  65.53600e6,  65536,  "----- 65.536MHz 65536 samples -------------------------------------"},
            { 105.00000e6,  105000, "----- 105MHz 105k samples -----------------------------------------"},
            { 125.00000e6,  125000, "----- 125MHz 125k samples -----------------------------------------"},
            { 196.60800e6,  65536,  "----- 196.608MHz 65536 samples-------------------------------------"},
            { 250.00000e6,  250000, "----- 250MHz 250k samples------------------------------------------"},
        };

        vector<EnvelopePowerTestStruct> testsRedd = {
            {   4.09600e6,  4096, "----- 4.096MHz 4096 samples ---------------------------------------"},
            {   8.19200e6,  8192, "----- 8.192MHz 8192 samples ---------------------------------------"},
            {  12.00000e6,  12000, "----- 12MHz 12k samples -------------------------------------------"},
            {  16.38400e6,  16384, "----- 16.384MHz 16384 samples -------------------------------------"},
            {  32.76800e6,  32768, "----- 32.768MHz 32768 samples -------------------------------------"},
            {  40.96000e6,  40960, "----- 40.96MHz 40.96k samples -------------------------------------"},
            {  60.00000e6,  60000, "----- 60MHz 60k samples -------------------------------------------"},
            {  65.53600e6,  65536, "----- 65.536MHz 65536 samples -------------------------------------"},
            {  81.92000e6,  81920, "----- 81.92MHz 81.92k samples -------------------------------------"},
            { 128.00000e6,  128000, "----- 128MHz 128k samples -----------------------------------------"},
            { 196.60800e6,  65536, "----- 196.608MHz 65536 samples-------------------------------------"},
            { 248.96000e6,  248960, "----- 248.96MHz 248.96k samples------------------------------------"},
            { 327.68000e6,  65536, "----- 327.680MHz 65536 samples-------------------------------------"},            
        };
        
        const double offsetRf32(1.101e6), offsetRedd(1.125e6);
        vector<EnvelopePowerTestStruct> tests(isWDSP ? testsRedd : testsRf32);
        const double offset(isWDSP ? offsetRedd : offsetRf32), level(10.0), freq(5.0e9);
        const unsigned harm(3);

        FloatM1D freqs(msrPin.GetNumPins(), freq);
        FloatM1D offsets(msrPin.GetNumPins(), offset);
        FloatM1D filtFreqs(msrPin.GetNumPins(), 50e6);

        for (int ii(0); ii < tests.size(); ++ii) {
            const double sampleRate(tests[ii].sampleRate);
            const int samples(tests[ii].samples);
            subTestHeader(tests[ii].title, 3);

            FloatM1D harmFreqs(msrPin.GetNumPins(), freq*harm);

            RF.SetAutoCalLoadBoardExternalSource(level, freq*harm);

            // get loadboard calfactor
            FloatM2D calFacts;
            RF.ReadAutoCalLoadBoardFactors(msrPin, RF_AUTOCAL_EXTERNAL_SOURCE, harmFreqs, calFacts, UTL_VOID);
            FloatM1D targetLevel(msrPin.GetNumPins());
            for (int i = 0; i < msrPin.GetNumPins(); i++)
                targetLevel.SetValue(i, level + (MATH.Log(FloatS(calFacts[SITE_1][i][2]*calFacts[SITE_1][i][2] + calFacts[SITE_1][i][3]*calFacts[SITE_1][i][3] + 1e-21)) * 10.0));

            RF.SetMeasureUser(msrPin, RF_REFLECTED, targetLevel, freqs, offsets, RF_FILTER_LOW_PASS, filtFreqs, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);
            RF.SetDigitizer(msrPin, sampleRate, samples, 16);

            RF.Prepare();
            RF.StartMeasure(msrPin);

            BoolM1D timeout = RF.Wait(msrPin);
            CHECK_EQUAL(BoolM(false), timeout);
            if (!(timeout.AnyEqual(true))) {
                // read power
                subTestHeader("RF.ReadPower", 4);
                FloatM1D powerData;
                RF.ReadPower(msrPin, powerData, UTL_VOID);
                if (HUTDebug)
                    std::cout << "Data from ReadPower: " << powerData << std::endl;

                // read power user
                subTestHeader("RF.ReadPowerUser", 4);
                FloatM1D powerUserData;
                RF.ReadPowerUser(msrPin, offset, powerUserData, UTL_VOID);
                if (HUTDebug)
                    std::cout << "Data from ReadPowerUser: " << powerUserData << " for: " << offset << std::endl;

                // read envelope power
                subTestHeader("RF.ReadEnvelopePower", 4);
                FloatM1D envPowerData;
                RF.ReadEnvelopePower(msrPin, envPowerData, UTL_VOID);
                if (HUTDebug)
                    std::cout << "Data from ReadEnvelopePower: " << envPowerData << std::endl;

                // read time domain
                subTestHeader("RF.ReadTimeDomain", 4);
                FloatM2D dataRaw, dataCal;
                FloatM1D simDataRaw(4096, 100.2), simDataCal(4096, 1.0);
                RF.ReadTimeDomain(msrPin, RF_DATA_RAW, dataRaw, simDataRaw);
                if (HUTDebug)
                    std::cout << "Data from ReadTimeDomain (Raw): " << dataRaw << std::endl;

                // read frequency domain
                subTestHeader("RF.ReadFrequencyDomain", 4);
                FloatM2D dataFft, dataPfft, dataLogDbm, dataLogDbc, dataCalFft, dataCalPfft, dataCalLogDbm, dataCalLogDbc;
                RF.ReadFrequencyDomain(msrPin, RF_FFT, RF_DATA_RAW, dataFft, UTL_VOID);
                RF.ReadFrequencyDomain(msrPin, RF_POWER_FFT, RF_DATA_RAW, dataPfft, UTL_VOID);
                RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_RAW, dataLogDbm, UTL_VOID);
                RF.ReadFrequencyDomain(msrPin, RF_LOG_DBC, RF_DATA_RAW, dataLogDbc, UTL_VOID);
                if (HUTDebug) {
                    std::cout << "Data from ReadFrequencyDomain (Raw) RF_FFT: " << dataFft << std::endl;
                    std::cout << "                              RF_POWER_FFT: " << dataPfft << std::endl;
                    std::cout << "                                RF_LOG_DBM: " << dataLogDbm << std::endl;
                    std::cout << "                                RF_LOG_DBC: " << dataLogDbc << std::endl;
                }

                if (enableCalChecks) {
                    RF.ReadTimeDomain(msrPin, RF_DATA_CALIBRATED, dataCal, simDataCal);
                    RF.ReadFrequencyDomain(msrPin, RF_FFT, RF_DATA_CALIBRATED, dataCalFft, UTL_VOID);
                    RF.ReadFrequencyDomain(msrPin, RF_POWER_FFT, RF_DATA_CALIBRATED, dataCalPfft, UTL_VOID);
                    RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_CALIBRATED, dataCalLogDbm, UTL_VOID);
                    RF.ReadFrequencyDomain(msrPin, RF_LOG_DBC, RF_DATA_CALIBRATED, dataCalLogDbc, UTL_VOID);
                    if (HUTDebug) {
                        std::cout << "Data from ReadTimeDomain (Cal): " << dataCal << std::endl;
                        std::cout << "Data from ReadFrequencyDomain (Cal) RF_FFT: " << dataCalFft << std::endl;
                        std::cout << "                              RF_POWER_FFT: " << dataCalPfft << std::endl;
                        std::cout << "                                RF_LOG_DBM: " << dataCalLogDbm << std::endl;
                        std::cout << "                                RF_LOG_DBC: " << dataCalLogDbc << std::endl;
                    }
                }

                int pinCount = 0;
                for (PinMLIter pItr(msrPin.Begin()); !pItr.End(); ++pItr) {
                    PinM pin(*pItr);
    
                    // get bin #
                    const int bin(RF.GetMeasureBin(pin)[SITE_1]);
    
                    // get calfactors
                    FloatM readCalFacts; 
                    RF.ReadCalFactorsRF(pin, readCalFacts);
                    double rfCal = readCalFacts[SITE_1];
                    double rfGain = RF.GetMeasureRFGain(pin)[SITE_1];
                    double ifGain = RF.GetMeasureIFGain(pin)[SITE_1];
                    if (HUTDebug)
                        std::cout << "rfCal = " << rfCal << ", rfGain = " << rfGain << ", ifGain = " << ifGain << std::endl;
                    CHECK_CLOSE(rfCal, -(rfGain + ifGain), 1e-3);
    
                    // check ReadPower
                    CHECK_CLOSE(targetLevel[pinCount], powerData[SITE_1][pinCount], error);
    
                    // check ReadPowerUser
                    CHECK_CLOSE(targetLevel[pinCount], powerUserData[SITE_1][pinCount], error);
    
                    // check ReadEnvelopePower
                    CHECK_CLOSE(targetLevel[pinCount], envPowerData[SITE_1][pinCount], error);
    
                    // check ReadTimeDomain
                    FloatS fftDataRaw = MATH.PowerFFT(dataRaw[SITE_1][pinCount])[bin];
                    CHECK_CLOSE(targetLevel, MATH.Log(10.0 * fftDataRaw + 1e-21) * 10.0 - rfGain - ifGain, error);
    
                    // check ReadFrequencyDomain
                    CHECK_CLOSE(targetLevel[pinCount], MATH.Log(FloatS(10.0 * (dataFft[SITE_1][pinCount][bin*2]*dataFft[SITE_1][pinCount][bin*2] + dataFft[SITE_1][pinCount][bin*2+1]*dataFft[SITE_1][pinCount][bin*2+1]) + 1e-21)) * 10.0- rfGain - ifGain, error);
                    CHECK_CLOSE(targetLevel[pinCount], MATH.Log(FloatS(10.0 * dataPfft[SITE_1][pinCount][bin] + 1e-21)) * 10.0 - rfGain - ifGain, error);
                    CHECK_CLOSE(targetLevel[pinCount], dataLogDbm[SITE_1][pinCount][bin] - rfGain - ifGain, error);
                    CHECK_CLOSE(0.0, dataLogDbc[SITE_1][pinCount][bin], 0.0);
    
                    if (enableCalChecks) {
                        // check ReadTimeDomain
                        FloatS fftDataCal = MATH.PowerFFT(dataCal[SITE_1][pinCount])[bin];
                        CHECK_CLOSE(targetLevel[pinCount], MATH.Log(10.0 * fftDataCal + 1e-21) * 10.0, error);
    
                        // check ReadFrequencyDomain
                        CHECK_CLOSE(targetLevel[pinCount], MATH.Log(FloatS(10.0 * (dataCalFft[SITE_1][pinCount][bin*2]*dataCalFft[SITE_1][pinCount][bin*2] + dataCalFft[SITE_1][pinCount][bin*2+1]*dataCalFft[SITE_1][pinCount][bin*2+1]) + 1e-21)) * 10.0, error);
                        CHECK_CLOSE(targetLevel[pinCount], MATH.Log(FloatS(10.0 * dataCalPfft[SITE_1][pinCount][bin] + 1e-21)) * 10.0, error);
                        CHECK_CLOSE(targetLevel[pinCount], dataCalLogDbm[SITE_1][pinCount][bin], error);
                        CHECK_CLOSE(0.0, dataCalLogDbc[SITE_1][pinCount][bin], 0.0);
                    }
                    pinCount++;
                }
            }
        } // end test loop
        RF.DeleteSetup("envelopePowerSetup");
    } // end pin loop
    RF.SetAutoCalLoadBoardExternalSourceOff();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read IF Calfactors
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_ReadIFCalfactors)
{
    if (!TestHeader("Test_ReadIFCalfactors"))
        return;
    PinM msrPin("hmm3");
    double level = -10.0; //works for both RF_MEASURE_EXTENDED and RF_MEASURE
    FloatM1D result;

    //Test RF.ReadIFCalfactors with 11e9 to test HMM
    double freqMeasExtended = 5.5e9;
    double harmMeasExtended = 2.0;
    RF.DefineSetup("calfactorSetupMeasExtended", msrPin, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("calfactorSetupMeasExtended");
    RF.SelectSetup("calfactorSetupMeasExtended");

    // get loadboard calfactor
    FloatM1D calFactsMeasExtended;
    RF.ReadAutoCalLoadBoardFactors(msrPin, RF_AUTOCAL_EXTERNAL_SOURCE, FloatM(freqMeasExtended*harmMeasExtended), calFactsMeasExtended, UTL_VOID);

    const double targetLevelMeasExtended = level + (MATH.Log(FloatS(calFactsMeasExtended[SITE_1][2]*calFactsMeasExtended[SITE_1][2] + calFactsMeasExtended[SITE_1][3]*calFactsMeasExtended[SITE_1][3] + 1e-21)) * 10.0);
    RF.SetMeasureHarmonic(msrPin, targetLevelMeasExtended, freqMeasExtended, harmMeasExtended, 1e3, 16);
    RF.Prepare();
    RF.StartMeasure(msrPin);
    RF.ReadCalFactorsIF(msrPin, result);

    //Test RF.ReadIFCalfactors with 4e9 to test transfer to underlying RF
    double freq(2e9);
    double harm(2.0);
    RF.DefineSetup("calfactorSetupNormalMeasure", msrPin, RF_MEASURE);
    RF.ResolveSetup("calfactorSetupNormalMeasure");
    RF.SelectSetup("calfactorSetupNormalMeasure");

    //get loadboard calfactor
    FloatM1D calFacts;
    RF.ReadAutoCalLoadBoardFactors(msrPin, RF_AUTOCAL_EXTERNAL_SOURCE, FloatM(freq*harm), calFacts, UTL_VOID);
    const double targetLevel = level + (MATH.Log(FloatS(calFacts[SITE_1][2]*calFacts[SITE_1][2] + calFacts[SITE_1][3]*calFacts[SITE_1][3] + 1e-21)) * 10.0);
    RF.SetMeasureHarmonic(msrPin, targetLevel, freq, harm, 1e3, 16);
    RF.Prepare();
    RF.StartMeasure(msrPin);
    RF.ReadCalFactorsIF(msrPin, result);

    RF.DeleteSetup("calfactorSetupMeasExtended");
    RF.DeleteSetup("calfactorSetupNormalMeasure");
}
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Clean up
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_CleanUp)
{
    if (!TestHeader("Test_CleanUp"))
        return;

    if (autoCalLoadboardOpened) {
        RF.CloseAutoCalLoadBoard(false);
        autoCalLoadboardOpened = false;
    }
}

