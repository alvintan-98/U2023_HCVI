/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

#ifndef RUNTIMEDATA_HXX
#endif
#include <sys/utsname.h>
#include <array>
#include "unit_test/LtxUtso.h"
#include "utl_PinML.h"

#include "vi/at1x/at1xHelper.h"

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

using namespace PHX_AT1x;
using namespace SEG1;
using namespace CHEZ;
#include <support_lib/at1x/include/at1xUnitTestDebug.h>


#define RAILS_POSITIVE_POLARITY  0
#define RAILS_NEGATIVE_POLARITY  1

using namespace UTL;
extern UTL_PROPERTY_MANAGER* viPropertyManager;

namespace
{
//------------------------------------------------------------------------------
#define DUMP2(pins,var) \
    do \
    { \
        if (verboseLevel() >=2) \
        {\
            dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #var); \
            dump(pins, var);\
        }\
    } while (0)

////////////////////////////////////////////////////////////////////////////////
// Not standard. Coefficients of polynomial 'p' are in inverse order.
double polyval(vector<double> p, double x)
{
    double result = 0;
    double xn = 1;
    for (int n = 0; n < p.size(); n++)
    {
        result += p[n] * xn;
        xn *= x;
    }
    return result;
}


////////////////////////////////////////////////////////////////////////////////
//
double calculateCurrent(int channel, double voltage)
{
    double current = 0;
    switch (channel)
    {
        case 0:
            current = polyval(vector<double> ( { 0, 1. / 3900.0, 0, 0 }), voltage);
            //current = polyval(vector<double>( { -2.54e-05, 0.000255, 2.16e-07, -1.06e-07 }), voltage);
            break;
        case 1:
             current = polyval(vector<double> ( { 0, 1. / 8200.0, 0, 0 }), voltage);
            //current = polyval(vector<double>( { -2.49e-05, 0.000121, -1.12e-08, -4.54e-09 }), voltage);
            break;
        case 2:
            current = polyval(vector<double> ( { 0, 1. / 3900.0, 0, 0 }), voltage);
            //current = polyval(vector<double>( { -2.54e-05, 0.000255, 2.16e-07, -1.06e-07 }), voltage);
            break;
        case 3:
            current = polyval(vector<double> ( { 0, 1. / 8200.0, 0, 0 }), voltage);
            //current = polyval(vector<double>( { -2.49e-05, 0.000121, -1.12e-08, -4.54e-09 }), voltage);
            break;
        case 4:
            current = polyval(vector<double> ( { 0, 1. / 12000.0, 0, 0 }), voltage);
            //current = polyval(vector<double>( {  -2.6e-05,      8.24e-05,      1.66e-09,     -2.34e-09}), voltage);
            break;
        case 5:
            current = polyval(vector<double> ( { 0, 1. / 15000.0, 0, 0 }), voltage);
            break;
        case 6:
            current = polyval(vector<double> ( { 0, 1. / 12000.0, 0, 0 }), voltage);
            //current = polyval(vector<double>( {  -2.6e-05,      8.24e-05,      1.66e-09,     -2.34e-09}), voltage);
            break;
        case 7:
            current = polyval(vector<double> ( { 0, 1. / 15000.0, 0, 0 }), voltage);
            break;
        case 8:
            current = voltage / 27000.0; //zen
            break;
        case 9:
            current = voltage / 24000.0; //zen
            break;
        case 10:
            current = voltage / 27000.0; //zen
            break;
        case 11:
            current = voltage / 24000.0; //zen
            break;
        case 12:
            current = voltage / 10000.0; //zen
            break;
        case 13:
            current = voltage / 7500.0; //zen
            break;
        case 14:
            current = voltage / 10000.0; //zen
            break;
        case 15:
            current = voltage / 7500.0; //zen
            break;
        case 32:
            current = polyval(vector<double> ( { 0, 1. / 8200.0, 0, 0 }), voltage);
            //current = polyval(vector<double>( { -2.49e-05, 0.000121, -1.12e-08, -4.54e-09 }), voltage);
            break;
        case 36:
            current = polyval(vector<double> ( { 0, 1. / 15000.0, 0, 0 }), voltage);
            break;
        case 40:
            current = voltage / 24000.0; //zen
            break;
        case 44:
            current = voltage / 7500.0; //zen
            break;
        default:
            break;
    }

    return current;
}

////////////////////////////////////////////////////////////////////////////////
//
FloatM1D calculateAverage(PinML pins, double force)
{
    int numPins = pins.GetNumPins();
    FloatM1D average(numPins, 0);

    for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            int channel = UTL_GetInternalPinML(pins).GetPinRec(siteNo, pinNo).GetBoardChannel();
            average[siteNo][pinNo] = calculateCurrent(channel, force);

        }
    }
    return average;
}

FloatM1D calculateAverageError(PinML pins, const FloatM1D& average)
{
    int numPins = pins.GetNumPins();
    FloatM1D averageError(numPins, 0);

    for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            averageError[siteNo][pinNo] = fabs(average[siteNo][pinNo]) * 0.03 + 100e-6;
        }
    }
    return averageError;
}

////////////////////////////////////////////////////////////////////////////////
//
FloatM2D calculateSamples(PinML pins, int numSamples, double force)
{
    int numPins = pins.GetNumPins();
    FloatM2D samples(numPins, numSamples, 0);

    for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            int channel = UTL_GetInternalPinML(pins).GetPinRec(siteNo, pinNo).GetBoardChannel();
            for (int sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                samples[siteNo][pinNo][sampleNo] = calculateCurrent(channel, force);
            }

        }
    }

    return samples;
}


FloatM2D calculateSamplesError(PinML pins, const FloatM2D &samples)
{
    int numPins = pins.GetNumPins();
    int numSamples = samples.GetSize(1);
    FloatM2D samplesError(numPins, numSamples, 0);

    for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (int sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                samplesError[siteNo][pinNo][sampleNo] = fabs(samples[siteNo][pinNo][sampleNo]) * 0.03 + 100e-6;
            }
        }
    }

    return samplesError;
}

}

////////////////////////////////////////////////////////////////////////////////
//
struct ResultSim
{
    ////////////////////////////////////////////////////////////////////////////
    //
    struct Wavelet
    {
        Wavelet() :
                ForceV(0), ILimit(1.0), StartCycle(0), NumCycles(0),  StartSample(0), NumSamples(0), PeakDetect(false)
        {
        }
        double ForceV;
        double ILimit;
        uint32_t StartCycle;
        uint32_t NumCycles;
        vector<int>  CycleOfSample;
        uint32_t StartSample;
        uint32_t NumSamples;
        bool PeakDetect;
    };

    ////////////////////////////////////////////////////////////////////////////
    //
    VILeakageResultStruct mLeakage;   // Breakdown results  expectValue
    UnsignedM1D mCount;                   // ReadSamplesCount expectValue
    FloatM1D mAverage;                    // ReadAverageCount expectValue
    FloatM1D mAverageError;
    FloatM2D mSamples;                    // ReadSamples expectValue
    FloatM2D mSamplesError;               // ReadSamples expectValue
    uint32_t mSamplesArraySize;           // Size of 'results' array which passed to ReadSamples if it is already lager than actual number of samples in sequence

    UnsignedM1D mWaveformCount;           // ReadWaveformCount expectValue
    FloatM2D mWaveform;                   // ReadWaveform expectValue
    FloatM2D mWaveformError;
    uint32_t mWaveformArraySize;          // Size of 'results' array which passed to ReadWaveform if it is already lager than actual number of cycles in sequence

private:
    map<StringS, StringS> mSequenceNames;
    map<StringS, vector<Wavelet> > mSequenceWavelets;
    map<StringS, uint32_t> mNumSequenceSamples;
    map<StringS, uint32_t> mNumSequenceCycles;
public:
    ////////////////////////////////////////////////////////////////////////////
    //
    ResultSim():
        mSamplesArraySize(0), mWaveformArraySize(0)
    {
    }

    ResultSim(StringS seq, PinML pins, uint32_t readMeasureSamplesArraySize = 0, uint32_t readMeasureWaveformArraySize = 0):
        mSamplesArraySize(readMeasureSamplesArraySize), mWaveformArraySize(readMeasureWaveformArraySize)
    {
        insert(seq, pins);
        calculateResults(pins);
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    void clear()
    {
        mSequenceNames.clear();
        mSequenceWavelets.clear();
        mNumSequenceSamples.clear();
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    void insert(StringS seq, PinML pins)
    {
        int numPins = pins.GetNumPins();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            mSequenceNames[pins[pinNo].GetName()] = seq;
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    void erase(PinML pins)
    {
        int numPins = pins.GetNumPins();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            mSequenceNames.erase(pins[pinNo].GetName());
        }
    }


    ////////////////////////////////////////////////////////////////////////////
    //
    void calculateResults(PinML pins)
    {
        set<StringS> uniqueSequenceNames;
        int numPins = pins.GetNumPins();
        uint32_t maxSamplesArraySize = 0;
        uint32_t maxWaveformArraySize = 0;

        for (map<StringS, StringS>::iterator it =  mSequenceNames.begin(); it !=  mSequenceNames.end() ; ++it)
        {
            StringS sequenceName = it->second;
            uniqueSequenceNames.insert(sequenceName);
        }

        ////////////////////////////////////////////////////////////////////////
        //
        for (set<StringS>::iterator it = uniqueSequenceNames.begin(); it != uniqueSequenceNames.end(); ++it)
        {
            StringS sequenceName = *it;
            int timeCredit = 0;
            vector<Wavelet> &sequence = mSequenceWavelets[sequenceName];
            uint32_t numWavelets = VI.GetWaveletCount(sequenceName);

            sequence.clear();
            sequence.resize(numWavelets);

            uint32_t startCycle = 0;
            uint32_t startSample = 0;
            uint32_t numSequenceSamples = 0;
            uint32_t numSequenceCycles  = 0 ;

            for (int waveletNo = 0; waveletNo < numWavelets; waveletNo++)
            {
                VILeakageWavelet wavelet;
                VI.GetWaveletSettings(sequenceName, waveletNo, wavelet);
                double numWaveletCyclesFloat = (wavelet.StepTime + 10e-6) / 20e-6;
                uint32_t numWaveletCycles = max((uint32_t) floor(numWaveletCyclesFloat + timeCredit), (uint32_t) wavelet.NumSamples);

                timeCredit += numWaveletCyclesFloat - numWaveletCycles;

                int numCyclesPerSample = 0;
                if (wavelet.NumSamples)
                    numCyclesPerSample =numWaveletCycles / wavelet.NumSamples;

                int holdOffCycles =   numWaveletCycles - numCyclesPerSample* wavelet.NumSamples;

                for(int sampleNo = 0; sampleNo < wavelet.NumSamples ; sampleNo++)
                {
                    sequence[waveletNo].CycleOfSample.push_back(holdOffCycles + numCyclesPerSample * sampleNo);
                }

                numSequenceSamples += wavelet.NumSamples;
                sequence[waveletNo].ForceV = wavelet.ForceV;



                if (wavelet.ILimit == UTL_VOID || wavelet.ILimit == 0) sequence[waveletNo].ILimit = 999;
                else sequence[waveletNo].ILimit = wavelet.ILimit;

                sequence[waveletNo].StartCycle = startCycle;
                sequence[waveletNo].NumCycles = numWaveletCycles;
                sequence[waveletNo].StartSample = startSample;
                sequence[waveletNo].NumSamples = wavelet.NumSamples;
                sequence[waveletNo].PeakDetect = wavelet.PeakDetect;

                startSample += sequence[waveletNo].NumSamples;
                startCycle += sequence[waveletNo].NumCycles;
                numSequenceCycles += sequence[waveletNo].NumCycles;
            }
            maxSamplesArraySize = max(maxSamplesArraySize, numSequenceSamples);
            maxWaveformArraySize= max(maxWaveformArraySize, numSequenceCycles);
            mNumSequenceSamples[sequenceName] = numSequenceSamples;
            mNumSequenceCycles[sequenceName] = numSequenceCycles;
        }

        ////////////////////////////////////////////////////////////////////////
        //
        maxSamplesArraySize = max(maxSamplesArraySize, mSamplesArraySize);
        maxWaveformArraySize= max(maxWaveformArraySize, mWaveformArraySize);

        FloatM1D invalidMeasureValue = VI.GetInvalidMeasureValue(pins);

        mLeakage.TestResult.Resize(numPins, TM_PASS);
        mLeakage.LeakageCurrent = invalidMeasureValue;
        mLeakage.ForcedVoltage = invalidMeasureValue;
        mLeakage.LeakageTime = invalidMeasureValue;
        mLeakage.PeakCurrent = invalidMeasureValue;
        mLeakage.PeakCurrentVoltage = invalidMeasureValue;
        mLeakage.PeakCurrentTime = invalidMeasureValue;

        mCount.Resize(numPins, 0);
        mAverage.Resize(numPins, 0);
        mAverageError.Resize(numPins, 0);
        mSamples.Resize(numPins, maxSamplesArraySize);
        mSamplesError.Resize(numPins, maxSamplesArraySize);
        mWaveformCount.Resize(numPins, 0);
        mWaveform.Resize(numPins, maxWaveformArraySize);
        mWaveformError.Resize(numPins, maxWaveformArraySize);

        for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                int channel = UTL_GetInternalPinML(pins).GetPinRec(siteNo, pinNo).GetBoardChannel();
                StringS pinName = UTL_GetInternalPinML(pins).GetPinRec(siteNo, pinNo).GetPinName();
                StringS sequenceName = mSequenceNames[pinName];
                if (sequenceName==UTL_VOID)
                    sequenceName=="";


                vector<Wavelet> &sequence = mSequenceWavelets[sequenceName];
                uint32_t numSequenceSamples = mNumSequenceSamples[sequenceName];
                uint32_t numSequenceCycles  = mNumSequenceCycles[sequenceName];
                uint32_t numWavelets = 0;
                if (sequenceName!="")
                    numWavelets = VI.GetWaveletCount(sequenceName);

                mCount[siteNo][pinNo] = numSequenceSamples;
                for (int sampleNo = 0; sampleNo < maxSamplesArraySize; sampleNo++)
                {
                    mSamples[siteNo][pinNo][sampleNo] = invalidMeasureValue[siteNo][pinNo];
                }

                mWaveformCount[siteNo][pinNo] = numSequenceCycles;
                for (int sampleNo = 0; sampleNo < maxWaveformArraySize; sampleNo++)
                {
                    mWaveform[siteNo][pinNo][sampleNo] = invalidMeasureValue[siteNo][pinNo];
                }

                if (numWavelets)
                    mAverage[siteNo][pinNo] = 0;
                 else
                    mAverage[siteNo][pinNo] = invalidMeasureValue[siteNo][pinNo];

                //double prevVoltage = 0;
                for (int waveletNo = 0; waveletNo < numWavelets; waveletNo++)
                {
                    double voltage = sequence[waveletNo].ForceV;
                    double current = calculateCurrent(channel, voltage);
                    double cycleTime = sequence[waveletNo].StartCycle * 20e-6;
                    bool peakDetect = sequence[waveletNo].PeakDetect;

                    for (int sampleNo = sequence[waveletNo].StartSample; sampleNo < sequence[waveletNo].StartSample + sequence[waveletNo].NumSamples; sampleNo++)
                    {
                        mSamples[siteNo][pinNo][sampleNo] = current;
                        mSamplesError[siteNo][pinNo][sampleNo] = fabs(current)*0.03 + 100e-6;
                        if (sequence[waveletNo].CycleOfSample[sampleNo - sequence[waveletNo].StartSample] <5 )
                            mSamplesError[siteNo][pinNo][sampleNo] = 5e-3;
                        mAverage[siteNo][pinNo] += current;
                    }

                    for (int sampleNo = sequence[waveletNo].StartCycle; sampleNo < sequence[waveletNo].StartCycle + sequence[waveletNo].NumCycles; sampleNo++)
                    {
                        int relSampleNo = sampleNo - sequence[waveletNo].StartCycle;
                        mWaveform[siteNo][pinNo][sampleNo] = current;
                        if (relSampleNo<5) mWaveformError[siteNo][pinNo][sampleNo] = 5e-3;
                        else mWaveformError[siteNo][pinNo][sampleNo] = fabs(current)*0.03 + 100e-6;
                    }

                    if (mLeakage.TestResult[siteNo][pinNo] == TM_PASS)
                    {
                        if (fabs(current) > fabs(sequence[waveletNo].ILimit))
                        {
                            mLeakage.TestResult[siteNo][pinNo] = TM_FAIL;
                            mLeakage.LeakageCurrent[siteNo][pinNo] = fabs(current)*0.03 + 100e-6;
                            mLeakage.ForcedVoltage[siteNo][pinNo] = voltage;
                            mLeakage.LeakageTime[siteNo][pinNo] = cycleTime;
                        }
                    }

                    if (peakDetect)
                    {
                        if (mLeakage.PeakCurrent[siteNo][pinNo] != mLeakage.PeakCurrent[siteNo][pinNo] || mLeakage.PeakCurrent[siteNo][pinNo] == invalidMeasureValue[siteNo][pinNo]
                            || fabs(mLeakage.PeakCurrent[siteNo][pinNo]) < fabs(current))
                        {
                            mLeakage.PeakCurrentVoltage[siteNo][pinNo] = voltage;
                            mLeakage.PeakCurrent[siteNo][pinNo] = current;
                            mLeakage.PeakCurrentTime[siteNo][pinNo] = cycleTime;
                        }
                    }
                    //prevVoltage = voltage;
                }
                if (numWavelets) {
                    mAverage[siteNo][pinNo] /= numSequenceSamples;
                    mAverageError[siteNo][pinNo] = fabs(mAverage[siteNo][pinNo])*0.03 + 100e-6;
                }
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    void displaySequence(PinML pins)
    {
        if (verboseLevel() >= 3)
        {
            set<StringS> sequenceNames;

            int numPins = pins.GetNumPins();
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                sequenceNames.insert(mSequenceNames[pins[pinNo].GetName()]);
            }

            for (set<StringS>::iterator it = sequenceNames.begin(); it != sequenceNames.end(); ++it)
            {
                StringS sequenceName = *it;
                vector<Wavelet> &sequence = mSequenceWavelets[sequenceName];
                uint32_t &numSequenceSamples = mNumSequenceSamples[sequenceName];

                dprintf("Sequence: \"%s\"\n", (const char*) sequenceName);
                dprintf("%4s %12s %12s %12s %12s %12s %12s %12s\n", "No", "ForceV", "ILimit", "StartCycle", "NumCycles", "StartSample", "NumSamples", "PeakDetect");
                dprintf("%4s %12s %12s %12s %12s %12s %12s %12s\n", "--", "------", "------", "----------", "---------", "-----------", "----------", "----------");

                int numWavelets = sequence.size();
                for (int waveletNo = 0; waveletNo < numWavelets; waveletNo++)
                {
                    dprintf("%4d %12.4e %12.4e %12d %12d %12d %12d %12d\n",
                            waveletNo,
                            sequence[waveletNo].ForceV,
                            sequence[waveletNo].ILimit,
                            sequence[waveletNo].StartCycle,
                            sequence[waveletNo].NumCycles,
                            sequence[waveletNo].StartSample,
                            sequence[waveletNo].NumSamples,
                            sequence[waveletNo].PeakDetect);
                }
                dprintf("\n");
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    void displayResults(PinML pins)
    {
        if (verboseLevel() > 4)
        {
            DUMP2(pins, mCount);
            DUMP2(pins, mSamples);

            DUMP2(pins, mWaveformCount);
            DUMP2(pins, mWaveform);

            DUMP2(pins, mLeakage.TestResult);
            DUMP2(pins, mLeakage.LeakageTime);
            DUMP2(pins, mLeakage.ForcedVoltage);
            DUMP2(pins, mLeakage.LeakageCurrent);

            DUMP2(pins, mLeakage.PeakCurrentTime);
            DUMP2(pins, mLeakage.PeakCurrentVoltage);
            DUMP2(pins, mLeakage.PeakCurrent);
        }
    }
};



////////////////////////////////////////////////////////////////////////////////
// dump breakdown results
void dump(PinML pins, VILeakageResultStruct results)
{

    dprintf("%-12s%-15s%6s %16s %16s %16s %16s %16s %16s %16s\n", "pin", "resource", "site", "TestResult", "LeakageTime",   "ForcedVoltage",    "LeakageCurrent",   "PeakCurrentTime", "PeakCurrentVoltage", "PeakCurrent");
    dprintf("%-12s%-15s%6s %16s %16s %16s %16s %16s %16s %16s\n", "---", "--------", "----", "----------", "-------------", "----------------", "----------------", "---------------", "------------------", "-----------");
    int numPins = pins.GetNumPins();

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();
        std::array resultNames { "TM_PASS", "TM_FAIL", "TM_NOTEST", "TM_PARAM_FAIL", "TM_REPAIRABLE", "TM_TIMEOUT" };
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            dprintf("%-12s%-15s%6d %16s %16.4e %16.4e %16.4e %16.4e %16.4e %16.4e\n",
                    (const char*) pins[pinNo].GetName(),
                    resourceName(pins[pinNo], siteNo).c_str(),
                    siteNo,
                    resultNames[results.TestResult[siteNo][pinNo]],
                    results.LeakageTime[siteNo][pinNo],
                    results.ForcedVoltage[siteNo][pinNo],
                    results.LeakageCurrent[siteNo][pinNo],
                    results.PeakCurrentTime[siteNo][pinNo],
                    results.PeakCurrentVoltage[siteNo][pinNo],
                    results.PeakCurrent[siteNo][pinNo]
            );
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkBreakdownResults(PinML pins, VILeakageResultStruct expected, VILeakageResultStruct results)
{
    bool  pass = true;
    VERBOSE(pass &= checkEqual(pins, expected.TestResult, results.TestResult));
    VERBOSE(pass &= checkClose(pins, expected.ForcedVoltage, results.ForcedVoltage, 100e-3));
    if (boolVar("CheckLeakageCurrent"))
    {
        VERBOSE(pass &= checkClose(pins, expected.LeakageCurrent, results.LeakageCurrent, 1e-3));
    }
    VERBOSE(pass &= checkClose(pins, expected.LeakageTime, results.LeakageTime, 5*20e-6));

    VERBOSE(pass &= checkClose(pins, expected.PeakCurrentVoltage, results.PeakCurrentVoltage, 10e-3));
    VERBOSE(pass &= checkClose(pins, expected.PeakCurrent, results.PeakCurrent, 1e-3));
    if (boolVar("CheckPeakCurrentTime"))
    {
        VERBOSE(pass &= checkClose(pins, expected.PeakCurrentTime, results.PeakCurrentTime, 5*20e-3));
    }
    return pass;
}


////////////////////////////////////////////////////////////////////////////////
// The test  tests nothing. Instead, it selects appropriate adapter board, checks if appropriate load board installed, and prints some useful information
// Depending on auto selection of adapter board and loadboad presence some of test may be skipped
TEST(Init)
{
    static int loopNo = 1;

    dprintf("###################### Loop %3d ################################\n", loopNo);

    if (loopNo == 1)
    {
        time_t tm = time(NULL);
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);

        printf("\n");
        printf("Date          = %s", asctime(localtime(&tm)));
        printf("Build         = %s\n", getenv("TARGET_NAME"));
        printf("System        = %s %s\n", uts.sysname, uts.release);
        printf("Host          = %s\n", hostName);
        printf("User          = %s\n", userName);

        StringS adapterBoardName = TestProg.GetActiveAdapterboard().GetName();
        PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << endl;

        cout << "Adapter Board = \"" << adapterBoardName << "\"" << endl;
        displayPins(adapterBoardPins);
        cout << endl;

        const char* falseTrue[] = { "false", "true" };
        printf("Verbose Level  = %d\n", (int) verboseLevel());
        printf("Simulator      = %s\n", falseTrue[isSim()]);
        printf("\n");

    }
 
    loopNo++;
}


////////////////////////////////////////////////////////////////////////////////
//   Description of test                          |   Pass/Fail criteria using
//|x|Test CPU and Trigger starting of sequence    | Executed on all pins
//|x|Test starting of sequence on sub-set of pins | Executed only on sub-set of pins
//|x|Test sequence switching from +ve to -ve rail | Correct result, auto rail switching
//|x|Test starting of sequence one site at a time | Read count once and should be the same as run allsites
TEST(StartSequence)
{

    PrintTestName( );
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    PinML pins = "PG_SLMS_TEST";
    StringS syncRefName("SyncRef1");
    PinML trigOut = "TrigOut1";
    StringS seq1("seq1");
    StringS seq2("seq2");
    StringS seq3("seq3");
    StringS seq4("seq4");
    StringS seq5("seq5");
    int numPins = pins.GetNumPins();
    SITE firstActiveSite = ActiveSites.Begin().GetValue();

    VI.Initialize(pins); TIME.WaitForAllDelays();

    VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));

    ////////////////////////////////////////////////////////////////////////////
    //Define seq1 with 10 samples measurements with +ve            | 10 samples
    //Define seq2 with 100 samples measurements with -ve           | 100 samples
    //Define seq3 with 110 samples/360 wfsamples measurement with combination of +ve and -ve  where 0.0 transition is just one wavelet
    //Define seq4 with 200 samples/450 wfsamples measurement with combination of +-ve and +ve where 0.0 transition scatter multuple wavelets

    if (1)
    {
        VERBOSE(VI.SetTimeout(0.5));
        VERBOSE(VI.DeleteAllSequences());
        VERBOSE(VI.SetInvalidMeasureValue(pins, NAN));

        VERBOSE(VI.DefineSequence(seq1, pins));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(0.0, 2 * 20e-6, UTL_VOID, true, 2)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(1.0, 3 * 20e-6, UTL_VOID, true, 3)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(2.0, 4 * 20e-6, UTL_VOID, true, 4)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, true, 1)));
        VERBOSE(VI.EndSequence(seq1));

        VERBOSE(VI.DefineSequence(seq2, pins));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet( 0.0, 20 * 20e-6, UTL_VOID, true, 20)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet(-1.0, 30 * 20e-6, UTL_VOID, true, 30)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet(-2.0, 40 * 20e-6, UTL_VOID, true, 40)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet(-1.0, 10 * 20e-6, UTL_VOID, true, 10)));
        VERBOSE(VI.EndSequence(seq2));
        
        VERBOSE(VI.DefineSequence(seq3, pins));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(0.0, 2 * 20e-6, UTL_VOID, true, 2)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(1.0, 3 * 20e-6, UTL_VOID, true, 3)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(2.0, 4 * 20e-6, UTL_VOID, true, 4)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, true, 1)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(0.0, 250 * 20e-6, UTL_VOID, true, 0)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(-1.0, 20 * 20e-6, UTL_VOID, true, 20)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(-2.0, 30 * 20e-6, UTL_VOID, true, 30)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(-3.0, 40 * 20e-6, UTL_VOID, true, 40)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(-1.0, 10 * 20e-6, UTL_VOID, true, 10)));
        VERBOSE(VI.EndSequence(seq3));
        
        VERBOSE(VI.DefineSequence(seq4, pins));
        VERBOSE(VI.AddWavelet(seq4, VILeakageWavelet(-1.0, 20 * 20e-6, UTL_VOID, true, 20)));
        VERBOSE(VI.AddWavelet(seq4, VILeakageWavelet(-2.0, 30 * 20e-6, UTL_VOID, true, 30)));
        VERBOSE(VI.AddWavelet(seq4, VILeakageWavelet(-3.0, 40 * 20e-6, UTL_VOID, true, 40)));
        VERBOSE(VI.AddWavelet(seq4, VILeakageWavelet(-1.0, 10 * 20e-6, UTL_VOID, true, 10)));        
        VERBOSE(VI.AddWavelet(seq4, VILeakageWavelet(0.0, 100 * 20e-6, UTL_VOID, true, 0)));
        VERBOSE(VI.AddWavelet(seq4, VILeakageWavelet(0.0, 50  * 20e-6, UTL_VOID, true, 0)));
        VERBOSE(VI.AddWavelet(seq4, VILeakageWavelet(0.0, 100 * 20e-6, UTL_VOID, true, 0)));
        VERBOSE(VI.AddWavelet(seq4, VILeakageWavelet(1.0, 20 * 20e-6, UTL_VOID, true, 20)));
        VERBOSE(VI.AddWavelet(seq4, VILeakageWavelet(2.0, 30 * 20e-6, UTL_VOID, true, 30)));
        VERBOSE(VI.AddWavelet(seq4, VILeakageWavelet(3.0, 40 * 20e-6, UTL_VOID, true, 40)));
        VERBOSE(VI.AddWavelet(seq4, VILeakageWavelet(1.0, 10 * 20e-6, UTL_VOID, true, 10)));        
        VERBOSE(VI.EndSequence(seq4));

        VERBOSE(VI.DefineSequence(seq5, pins));
        VERBOSE(VI.AddWavelet(seq5, VILeakageWavelet(0.0, 5e-3, UTL_VOID, true, 100))); 
        VERBOSE(VI.AddWavelet(seq5, VILeakageWavelet(-1.0, 20 * 20e-6, UTL_VOID, true, 20))); 
        VERBOSE(VI.AddWavelet(seq5, VILeakageWavelet(-2.0, 10 * 20e-6, UTL_VOID, true, 10)));
        VERBOSE(VI.AddWavelet(seq5, VILeakageWavelet(0.0, 20 * 20e-6, UTL_VOID, true, 20)));          
        VERBOSE(VI.EndSequence(seq5));
     }

     ////////////////////////////////////////////////////////////////////////
     // StartSequence in CPU mode
     if (1)
     {
        ResultSim sim(seq1, pins);

        dprintf("    Execute sequence in CPU mode with 10 measurements on all pins defined in sequence\n");
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.StartSequence(seq1, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        UnsignedM1D cntResultsM1D;
        sim.mCount = 10;
        VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));

        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 10;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));

        // Verify after run sequence forceV is 1V
        VERBOSE_CHECK(checkClose(pins, 1.0, VI.GetForceV (pins), 1e-9));
        UnsignedM1D forceSet = regRead(pins, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        double forceFinal = AT1x_HELPER::decodeADC(forceSet[firstActiveSite][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        if (!isSim()) VERBOSE_CHECK(checkClose(pins, 1.0, forceFinal, 100e-3));

        BREAKPOINT("AfterTest", 1);
    }
    ////////////////////////////////////////////////////////////////////////
    // StartSequence in trigger mode
    if (1)
    {
        ResultSim sim(seq1, pins);
        dprintf("    Execute sequence in trigger mode with 10 measurements on all pins defined in sequence\n");

        // Connect the trigger
        SYS.ConnectSyncRef(trigOut, syncRefName);
        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, syncRefName);
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.StartSequence(seq1, pins));

        // Generate the trigger
        SYS.GenerateTrigger(trigOut);
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        UnsignedM1D cntResultsM1D;
        sim.mCount = 10;
        VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));

        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 10;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));

        // Verify after run sequence forceV is 1.0V
        VERBOSE_CHECK(checkClose(pins, 1.0, VI.GetForceV (pins), 1e-9));
        UnsignedM1D forceSet = regRead(pins, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        double forceFinal = AT1x_HELPER::decodeADC(forceSet[firstActiveSite][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        if (!isSim()) VERBOSE_CHECK(checkClose(pins, 1.0, forceFinal, 100e-3));

        BREAKPOINT("AfterTest", 1);

        // Disconnect the trigger
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
        SYS.DisconnectSyncRef(trigOut);
    }
    VERBOSE(VI.Disconnect (pins));

    ////////////////////////////////////////////////////////////////////////
    // StartSequence with just one pin at a time then do a ReadMeasureCount and
    // Expect count will be 10 for all pins
    if (1)
    {
        ResultSim sim(seq1, pins);
        dprintf("    Execute sequence with 10 measurements on one pin at time\n");

        for (int i = 0; i < numPins; ++i) {
            dprintf("    Execute sequence on pin by pin \n"); // %s\n", pins[i].GetName());
            VERBOSE(VI.Connect (pins[i], VI_TO_DUT, VI_MODE_LOCAL));
            VERBOSE(VI.ForceV(pins[i], 0.0));
            VERBOSE(VI.StartSequence(seq1, pins[i]));
            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
            VERBOSE(VI.Disconnect (pins[i]));
        }

        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
        UnsignedM1D cntResultsM1D;
        sim.mCount = 10;
        VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));

        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 10;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));

        BREAKPOINT("AfterTest", 1);
    }

    ////////////////////////////////////////////////////////////////////////
    // StartSequence with one site at a time for pins defined in the sequence
    // Then read count for all sites and
    // Expected count will be 10 for each single sites
    if (1)
    {
        ResultSim sim(seq1, pins);
        Sites savedSites = ActiveSites;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            RunTime.SetActiveSites(*siteItr);

            VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));

            dprintf("    Execute sequence on SITE_%d\n", (int)(*siteItr));
            VERBOSE(VI.ForceV(pins, 0.0));
            VERBOSE(VI.StartSequence(seq1, pins));
            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

            VERBOSE(VI.Disconnect (pins));
        }
        RunTime.SetActiveSites(savedSites);

        UnsignedM1D cntResultsM1D;
        sim.mCount = 10;
        VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));

        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 10;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));

        BREAKPOINT("AfterTest", 1);
    }

    ////////////////////////////////////////////////////////////////////////
    // StartSequence with +ve then switch to another sequence with -ve then back to +ve
    // Verify count for seq1 = 10, seq2 = 100
    {
        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        UnsignedM1D cntResultsM1D, wfCntResultsM1D, forceSet;
        double forceFinal;
      
        // startSequence with +ve
        ResultSim sim1(seq1, pins);

        dprintf("    Execute sequence with force voltage +ve\n");
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.StartSequence(seq1, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        sim1.mCount = 10;
        VI.ReadMeasureCount(pins, cntResultsM1D, sim1.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim1.mCount, cntResultsM1D));

        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim1.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim1.mWaveformCount, wfCntResultsM1D));

        // Verify after run sequence forceV is 1V
        VERBOSE_CHECK(checkClose(pins, 1.0, VI.GetForceV (pins), 1e-9));
        forceSet = regRead(pins, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        forceFinal = AT1x_HELPER::decodeADC(forceSet[firstActiveSite][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        if (!isSim()) VERBOSE_CHECK(checkClose(pins, 1.0, forceFinal, 100e-3));

        // then swith to sequence with -ve
        ResultSim sim2(seq2, pins);
        sim2.calculateResults(pins);
        sim2.displayResults(pins);

        // Put forceV to 0 to change to negative rail
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));

        dprintf("    Execute sequence with force volatge -ve\n");
        VERBOSE(VI.StartSequence(seq2, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        VI.ReadMeasureCount(pins, cntResultsM1D, sim2.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim2.mCount, cntResultsM1D));

        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim2.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim2.mWaveformCount, wfCntResultsM1D));

        FloatS floatDataSampleRate = isSim() ? 20e-6: 0;
        FloatM2D waveforms(numPins, 100);
        VI.ReadMeasureWaveform(pins, floatDataSampleRate, waveforms, sim2.mWaveform);
        VERBOSE_CHECK(checkClose(pins, 20e-6, floatDataSampleRate, 1e-12));
        VERBOSE_CHECK(checkClose(pins, sim2.mWaveform, waveforms, sim2.mWaveformError));

        // Read the Average of measurements
        FloatM1D averages(numPins);
        VI.ReadMeasureAverage(pins, averages, sim2.mAverage);
        VERBOSE_CHECK(checkClose(pins, sim2.mAverage, averages, sim2.mAverageError));

        // Verify after run sequence forceV is -1.0V
        VERBOSE_CHECK(checkClose(pins, -1.0, VI.GetForceV (pins), 1e-9));
        forceSet = regRead(pins, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        forceFinal = AT1x_HELPER::decodeADC(forceSet[firstActiveSite][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        if (!isSim()) VERBOSE_CHECK(checkClose(pins, -1.0, forceFinal, 100e-3));

        // Put forceV to 0 to change to +ve rail
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, 100.0, 0.0, VI_RAILS_POSITIVE));
            
        dprintf("    Execute sequence with force voltage +ve \n");
        VERBOSE(VI.StartSequence(seq1, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        VI.ReadMeasureCount(pins, cntResultsM1D, sim1.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim1.mCount, cntResultsM1D));

        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim1.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim1.mWaveformCount, wfCntResultsM1D));

        // Verify after run sequence forceV is 1V
        VERBOSE_CHECK(checkClose(pins, 1.0, VI.GetForceV (pins), 1e-9));
        forceSet = regRead(pins, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        forceFinal = AT1x_HELPER::decodeADC(forceSet[firstActiveSite][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        if (!isSim()) VERBOSE_CHECK(checkClose(pins, 1.0, forceFinal, 100e-3));
        BREAKPOINT("AfterTest", 1);

        VERBOSE(VI.Disconnect (pins));
    }
    ////////////////////////////////////////////////////////////////////////
    // StartSequence with combination of +ve and -ve
    // Verify count for seq3 = 110/360, seq4 = 200/450
    {
        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        // startSequence with zero force transition is in one wavelet
        ResultSim sim1(seq3, pins);

        dprintf("    Execute sequence with combination force voltage going from +ve to -ve\n");
        VERBOSE(VI.StartSequence(seq3, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        UnsignedM1D cntResultsM1D;
        sim1.mCount = 110;
        VI.ReadMeasureCount(pins, cntResultsM1D, sim1.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim1.mCount, cntResultsM1D));

        UnsignedM1D wfCntResultsM1D;
        sim1.mWaveformCount = 360;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim1.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim1.mWaveformCount, wfCntResultsM1D));

        // Verify after run sequence forceV is -1V
        VERBOSE_CHECK(checkClose(pins, -1.0, VI.GetForceV (pins), 1e-9));
        UnsignedM1D forceSet = regRead(pins, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        double forceFinal = AT1x_HELPER::decodeADC(forceSet[firstActiveSite][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        if (!isSim()) VERBOSE_CHECK(checkClose(pins, -1.0, forceFinal, 100e-3));

        // Put forceV to 0 to change to negative rail
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));

        // then swith to sequence with -ve and +ve with zero force transtion is scatter in multipke wavelet
        ResultSim sim2(seq4, pins);
        dprintf("    Execute sequence with combination force volatge going from -ve to +ve\n");
        VERBOSE(VI.StartSequence(seq4, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
        
        sim2.mCount = 200;
        VI.ReadMeasureCount(pins, cntResultsM1D, sim2.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim2.mCount, cntResultsM1D));

        sim2.mWaveformCount = 450;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim2.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim2.mWaveformCount, wfCntResultsM1D));

        // Verify after run sequence forceV is 1.0V
        VERBOSE_CHECK(checkClose(pins, 1.0, VI.GetForceV (pins), 1e-9));
        forceSet = regRead(pins, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        forceFinal = AT1x_HELPER::decodeADC(forceSet[firstActiveSite][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        if (!isSim()) VERBOSE_CHECK(checkClose(pins, 1.0, forceFinal, 100e-3));
        BREAKPOINT("AfterTest", 1);

        ////////////////////////////////////////////////////////////////////////
        // start seq5 with first wavelet of 2nd sequence is zero with enough steptime to change rail, so 
        // rail so no need to call SetRailsV prior to startSequence 5
        // Dont need to change rail as 1st zero wavelet of seq5 has enough steptime for
        // rail change transition            

        ResultSim sim5(seq5, pins);
        dprintf("    Execute sequence with first wavelet forceV is 0V with enough stepTime to change rails from +ve to -ve\n");
        VERBOSE(VI.StartSequence(seq5, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
        BREAKPOINT("AfterTest", 1);
        
        sim5.mCount = 150;
        VI.ReadMeasureCount(pins, cntResultsM1D, sim5.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim5.mCount, cntResultsM1D));

        sim5.mWaveformCount = 300;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim5.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim5.mWaveformCount, wfCntResultsM1D));

        // Verify after run sequence forceV is 0.0V
        VERBOSE_CHECK(checkClose(pins, 0.0, VI.GetForceV (pins), 1e-9));
        forceSet = regRead(pins, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        forceFinal = AT1x_HELPER::decodeADC(forceSet[firstActiveSite][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        if (!isSim()) VERBOSE_CHECK(checkClose(pins, 0.0, forceFinal, 100e-3));
        BREAKPOINT("AfterTest", 1);

        VERBOSE(VI.Disconnect (pins));
    }
    // ForceV to 0.0 to change rails
    VERBOSE(VI.ForceV(pins, 0.0));
    VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));
    
    
}


////////////////////////////////////////////////////////////////////////////////
//   Description of test                           |   Pass/Fail criteria using
//|x|Start a long sequence, execute StopSequence() |   Wait(), ReadMeasureCount()
//|x|StopSequence on pins already stopped          |   No-action
TEST(StopSequence)
{
    PrintTestName( );
    PinML pins = "PG_SLMS_TEST";
    PinM pin1  = "P00";
    StringS seq1("seq1");
    StringS seq2("seq2");
    int numPins = pins.GetNumPins();

    VI.Initialize(pins); TIME.WaitForAllDelays();
    VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
    ////////////////////////////////////////////////////////////////////////////
    // Define large sequence
    if (1)
    {
        VERBOSE(VI.SetTimeout(0.5));
        VERBOSE(VI.DeleteAllSequences());
        VERBOSE(VI.SetInvalidMeasureValue(pins, NAN));

        VERBOSE(VI.DefineSequence(seq1, pins));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(10, 1024 * 20e-6, UTL_VOID, false, 1024)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(20, 2048 * 20e-6, UTL_VOID, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(10, 1024 * 20e-6, UTL_VOID, false, 0)));
        VERBOSE(VI.EndSequence(seq1));

        ResultSim sim(seq1, pins);
        // Start sequence on allpins and stop on allpins
        {
            dprintf("    Execute large sequence for all pins and stop all pins\n");
            VERBOSE(VI.ForceV(pins, 0.0));
            VERBOSE(VI.StartSequence(seq1, pins));
            VERBOSE(VI.StopSequence(pins));
            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

            // Samples
            UnsignedM1D measureCnt(pins.GetNumPins(),4096);
            VI.ReadMeasureCount(pins, measureCnt, sim.mCount);
            CHECK(measureCnt <= sim.mCount);

            // Waveforms
            UnsignedM1D waveformCnt;
            VI.ReadMeasureWaveformCount(pins, waveformCnt, sim.mWaveformCount);
            CHECK(waveformCnt <= sim.mWaveformCount);

            BREAKPOINT("AfterTest", 1);
        }

        // Start sequence on all pins and stop on subpins, expect all pins will stop as they are in the same segment
        {
            dprintf("    Execute large sequence for all pins and stop only pin1\n");
            VERBOSE(VI.ForceV(pins, 0.0));
            VERBOSE(VI.StartSequence(seq1, pins));
            VERBOSE(VI.StopSequence(pin1));

            // Samples
            UnsignedM1D measureCnt(pins.GetNumPins(),4096);
            VI.ReadMeasureCount(pins, measureCnt, sim.mCount);
            CHECK(measureCnt <= sim.mCount);

            // Waveforms
            UnsignedM1D waveformCnt;
            VI.ReadMeasureWaveformCount(pins, waveformCnt, sim.mWaveformCount);
            CHECK(waveformCnt <= sim.mWaveformCount);

            BREAKPOINT("AfterTest", 1);
        }
    }
    VERBOSE(VI.Disconnect (pins));
}

////////////////////////////////////////////////////////////////////////////////
//   Description of test                                         | Pass/Fail criteria using
//|x|Execute sequence with 10 measurements                       | 10 samples
//|x|Execute sequence with 100 measurements                      | 100 samples
//|x|Execute small sequence (resulting in 100 waveform count)    | 100 count
//|x|Execute larger sequence (resulting in 1000 waveform count)  | 1000 count
//|x|Start sequences on one pin at a time, single reading result | Valid counts across pins
//|x|Start sequences on one site at a time, single reading result| Valid counts across sites
//|x|Passing in pre-size larger buffer                           | Fills INVALID value in excess array
//| |Back to back call (without re-execution)                    | Expect same results
TEST(SlmsMeasureTest)
{
    PrintTestName( );
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    PinML pins = "PG_SLMS_TEST";
    PinM pin1  = "P00";

    StringS syncRefName("SyncRef1");
    PinML trigOut = "TrigOut1";
    StringS seq1("seq1");
    StringS seq2("seq2");
    StringS seq3("seq3");
    int numPins = pins.GetNumPins();
    SITE firstActiveSite = ActiveSites.Begin().GetValue();

    ////////////////////////////////////////////////////////////////////////////
    //Define seq1 with 10 samples (100 wf samples) measurements with +ve   | 10/100 samples
    //Define seq2 with 100 samples (1100 wf samples) measurements with -ve | 100/1100 samples
    //Define seq3 with 110 samples/360 wfsamples measurement with combination of +ve and -ve  where 0.0 transition is just one wavelet
    if (1)
    {
        VERBOSE(VI.SetTimeout(0.5));
        VERBOSE(VI.DeleteAllSequences());
        VERBOSE(VI.SetInvalidMeasureValue(pins, NAN));

        VERBOSE(VI.DefineSequence(seq1, pins));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 0.1,  2 * 20e-6, 5e-3, true, 2)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 1.0, 10 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0, 10 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0,  3 * 20e-6, 5e-3, true, 3)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 3.0, 25 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 4.0,  4 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 4.0,  4 * 20e-6, 5e-3, true, 4)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 3.0, 40 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0,  1 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0,  1 * 20e-6, 5e-3, true, 1)));
        VERBOSE(VI.EndSequence(seq1));

        VERBOSE(VI.DefineSequence(seq2, pins));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet( 0.0,  20 * 20e-6, UTL_VOID, true, 20)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet( 1.0, 200 * 20e-6, 5e-3, true, 0)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet( 2.0,  30 * 20e-6, 5e-3, true, 30)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet( 3.0, 300 * 20e-6, UTL_VOID, false, 0)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet( 4.0, 100 * 20e-6, 5e-3, true, 0)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet( 5.0,  40 * 20e-6, 5e-3, true, 40)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet( 5.0, 100 * 20e-6, UTL_VOID, true, 0)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet( 4.0, 200 * 20e-6, 5e-3, true, 0)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet( 3.0,  50 * 20e-6, UTL_VOID, true, 0)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet( 2.0,  10 * 20e-6, UTL_VOID, true, 10)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet( 5.0,  50 * 20e-6, UTL_VOID, true, 0)));
        VERBOSE(VI.EndSequence(seq2));

        VERBOSE(VI.DefineSequence(seq3, pins));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(0.0, 2 * 20e-6, UTL_VOID, true, 2)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(1.0, 3 * 20e-6, UTL_VOID, true, 3)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(2.0, 4 * 20e-6, UTL_VOID, true, 4)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, true, 1)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(0.0, 250 * 20e-6, UTL_VOID, true, 0)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(-1.0, 20 * 20e-6, UTL_VOID, true, 20)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(-2.0, 30 * 20e-6, UTL_VOID, true, 30)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(-3.0, 40 * 20e-6, UTL_VOID, true, 40)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(-1.0, 10 * 20e-6, UTL_VOID, true, 10)));
        VERBOSE(VI.EndSequence(seq3));
    }

    VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));

    ////////////////////////////////////////////////////////////////////////////
    // StartSequence in CPU mode: Read samples and counts from both sample and history memory
    // Also read the average of the measurement too
    if (1)
    {
        dprintf("    Execute sequence with 10 samples (100 waveform samples). Measure current based on FV for the sample\n");
        ResultSim sim(seq1, pins);
        sim.calculateResults(pins);
        sim.displayResults(pins);

        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.StartSequence(seq1, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        // Read sample count and sample measurements
        UnsignedM1D resultsM1D;
        VI.ReadMeasureCount(pins, resultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, resultsM1D));

        FloatM2D samples(numPins, 10);
        VI.ReadMeasureSamples(pins, samples, sim.mSamples);
        VERBOSE_CHECK(checkClose(pins, sim.mSamples, samples, sim.mSamplesError));

        // Read waveform count and waveform sample measurements
        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 100;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));

        FloatS floatDataSampleRate;
        FloatM2D waveforms(numPins, 100);
        VI.ReadMeasureWaveform(pins, floatDataSampleRate, waveforms, sim.mWaveform);
        VERBOSE_CHECK(checkClose(pins, sim.mWaveform, waveforms, sim.mWaveformError));

        // Read the Average of measurements
        FloatM1D averages(numPins);
        VI.ReadMeasureAverage(pins, averages, sim.mAverage);
        VERBOSE_CHECK(checkClose(pins, sim.mAverage, averages, sim.mAverageError));

        BREAKPOINT("AfterTest", 1);
    }

    ////////////////////////////////////////////////////////////////////////////
    // StartSequence in trigger mode
    if (1)
    {
        dprintf("    Execute sequence with 100 samples (1100 waveform samples). Measure current based on FV for the sample\n");
        ResultSim sim(seq2, pins);
        sim.calculateResults(pins);
        sim.displayResults(pins);

        // Connect the trigger
        SYS.ConnectSyncRef(trigOut, syncRefName);
        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, syncRefName);
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.StartSequence(seq2, pins));

        // Generate the trigger
        SYS.GenerateTrigger(trigOut);
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        // Read samples count and samples
        UnsignedM1D cntResultsM1D;
        sim.mCount = 100;
        VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));

        FloatM2D samples(numPins, 100);
        VI.ReadMeasureSamples(pins, samples, sim.mSamples);
        VERBOSE_CHECK(checkClose(pins, sim.mSamples, samples,  sim.mSamplesError));

        // Read waveform count and waveform samples
        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 1100;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));

        FloatS floatDataSampleRate;
        FloatM2D waveforms(numPins, 1100);
        VI.ReadMeasureWaveform(pins, floatDataSampleRate, waveforms, sim.mWaveform);
        VERBOSE_CHECK(checkClose(pins, sim.mWaveform, waveforms, sim.mWaveformError));

        // Read the Average of measurements
        FloatM1D averages(numPins);
        VI.ReadMeasureAverage(pins, averages, sim.mAverage);
        VERBOSE_CHECK(checkClose(pins, sim.mAverage, averages, sim.mAverageError));

        // Disconnect the trigger
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
        SYS.DisconnectSyncRef(trigOut);

        BREAKPOINT("AfterTest", 1);
    }

    VERBOSE(VI.Disconnect (pins));

    ////////////////////////////////////////////////////////////////////////////////////////////////////
    // StartSequence with just one pin at a time then do a read count, samples and waveform samples and
    // Expect count will be 10 samples/ 100 waveforms for allpins
    if (1)
    {
        dprintf("    Execute sequence with 10 measurements samples / 100 waveform measurements samples on one pin at time\n");
        ResultSim sim(seq1, pins);
        sim.calculateResults(pins);
        sim.displayResults(pins);
        for (int i = 0; i < numPins; ++i) {
            dprintf("    Execute sequence on pin by pin \n"); // %s\n", pins[i].GetName());
            VERBOSE(VI.Connect (pins[i], VI_TO_DUT, VI_MODE_LOCAL));
            VERBOSE(VI.ForceV(pins[i], 0));
            VERBOSE(VI.StartSequence(seq1, pins[i]));
            VERBOSE_CHECK(checkEqual(pins[i], false, VI.Wait(pins[i])));
            VERBOSE(VI.Disconnect (pins[i]));
        }

        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        // Read sample count and sample measurements
        UnsignedM1D resultsM1D;
        VI.ReadMeasureCount(pins, resultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, resultsM1D));

        FloatM2D samples(numPins, 10);
        VI.ReadMeasureSamples(pins, samples, sim.mSamples);
        VERBOSE_CHECK(checkClose(pins, sim.mSamples, samples,sim.mSamplesError));

        // Read waveform count and waveform sample measurements
        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 100;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));

        FloatS floatDataSampleRate;
        FloatM2D waveforms(numPins, 100);
        VI.ReadMeasureWaveform(pins, floatDataSampleRate, waveforms, sim.mWaveform);
        VERBOSE_CHECK(checkClose(pins, sim.mWaveform, waveforms, sim.mWaveformError));

        // Read the Average of measurements
        FloatM1D averages(numPins);
        VI.ReadMeasureAverage(pins, averages, sim.mAverage);
        VERBOSE_CHECK(checkClose(pins, sim.mAverage, averages, sim.mAverageError));

        BREAKPOINT("AfterTest", 1);
    }

    ////////////////////////////////////////////////////////////////////////
    // StartSequence with one site at a time for pins defined in the sequence
    // Then read count for all sites and
    // Expected count will be 100 samples / 1100 waveforms samples for each single sites
    if (1)
    {
        dprintf("    Execute sequence with 100 samples (1100 waveform samples). Measure current based on FV for the sample\n");
        ResultSim sim(seq2, pins);
        sim.calculateResults(pins);
        sim.displayResults(pins);
        Sites savedSites = ActiveSites;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            dprintf("    Execute sequence on SITE_%d\n", (int)(*siteItr));
            RunTime.SetActiveSites(*siteItr);
            VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
            VERBOSE(VI.ForceV(pins, 0));
            VERBOSE(VI.StartSequence(seq2, pins));
            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
            VERBOSE(VI.Disconnect (pins));
        }
        RunTime.SetActiveSites(savedSites);

        // Read samples count and samples
        UnsignedM1D cntResultsM1D;
        sim.mCount = 100;
        VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));

        FloatM2D samples(numPins, 100);
        VI.ReadMeasureSamples(pins, samples, sim.mSamples);
        VERBOSE_CHECK(checkClose(pins, sim.mSamples, samples, sim.mSamplesError));

        // Read waveform count and waveform samples
        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 1100;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));

        FloatS floatDataSampleRate;
        FloatM2D waveforms(numPins, 1100);
        VI.ReadMeasureWaveform(pins, floatDataSampleRate, waveforms, sim.mWaveform);
        VERBOSE_CHECK(checkClose(pins, sim.mWaveform, waveforms,  sim.mWaveformError));

        // Read the Average of measurements
        FloatM1D averages(numPins);
        VI.ReadMeasureAverage(pins, averages, sim.mAverage);
        VERBOSE_CHECK(checkClose(pins, sim.mAverage, averages, sim.mAverageError));

        BREAKPOINT("AfterTest", 1);
    }

    // Connect the pins, as we disconnected them above in PerPin and PerSite testing
    VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));

    ////////////////////////////////////////////////////////////////////////////////////////////////////
    //StartSequence then passing in pre-size larger buffer the read back will Fills INVALID value in
    //excess array
    if (1)
    {
        dprintf("    Execute sequence with presize larger than 10 samples (100 waveform samples). Measure current based on FV for the sample\n");
        ResultSim sim(seq1, pins, 20, 120);
        sim.calculateResults(pins);
        sim.displayResults(pins);

        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.StartSequence(seq1, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        //// Verify forceV = 2.0 after startSequence is done
        VERBOSE_CHECK(checkClose(pins, 2.0, VI.GetForceV (pins), 1e-9));
        UnsignedM1D forceSet = regRead(pins, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        double forceFinal = AT1x_HELPER::decodeADC(forceSet[firstActiveSite][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        if (!isSim()) VERBOSE_CHECK(checkClose(pins, 2.0, forceFinal, 100e-3));

        // Read sample count and sample measurements
        UnsignedM1D resultsM1D;
        VI.ReadMeasureCount(pins, resultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, resultsM1D));

        FloatM2D samples(numPins, 20);
        VI.ReadMeasureSamples(pins, samples, sim.mSamples);
        VERBOSE_CHECK(checkClose(pins, sim.mSamples, samples, sim.mSamplesError));

        // Read waveform count and waveform sample measurements
        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 100;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));

        FloatS floatDataSampleRate;
        FloatM2D waveforms(numPins, 120);
        VI.ReadMeasureWaveform(pins, floatDataSampleRate, waveforms, sim.mWaveform);
        VERBOSE_CHECK(checkClose(pins, sim.mWaveform, waveforms, sim.mWaveformError));

        // Read the Average of measurements
        FloatM1D averages(numPins);
        VI.ReadMeasureAverage(pins, averages, sim.mAverage);
        VERBOSE_CHECK(checkClose(pins, sim.mAverage, averages, sim.mAverageError));

        BREAKPOINT("AfterTest", 1);

    }
    ////////////////////////////////////////////////////////////////////////////
    // StartSequence in CPU mode for vombination: Read samples and counts from both sample and history memory
    // Also read the average of the measurement too
    if (1)
    {
        dprintf("    Execute sequence with 110 samples (360 waveform samples). Measure current based on FV for the sample\n");
        ResultSim sim(seq3, pins, 110, 360);
        sim.calculateResults(pins);
        sim.displayResults(pins);

        VERBOSE(VI.StartSequence(seq3, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        UnsignedM1D cntResultsM1D;
        sim.mCount = 110;
        VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));

        FloatM2D samples(numPins, 110);
        VI.ReadMeasureSamples(pins, samples, sim.mSamples);
        VERBOSE_CHECK(checkClose(pins, sim.mSamples, samples, sim.mSamplesError));

        // Read waveform count and waveform sample measurements
        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 360;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));

        FloatS floatDataSampleRate;
        FloatM2D waveforms(numPins, 360);
        VI.ReadMeasureWaveform(pins, floatDataSampleRate, waveforms, sim.mWaveform);
        VERBOSE_CHECK(checkClose(pins, sim.mWaveform, waveforms, sim.mWaveformError));

        // Read the Average of measurements
        FloatM1D averages(numPins);
        VI.ReadMeasureAverage(pins, averages, sim.mAverage);
        VERBOSE_CHECK(checkClose(pins, sim.mAverage, averages, sim.mAverageError));

        // Verify after run sequence forceV is -1V
        VERBOSE_CHECK(checkClose(pins, -1.0, VI.GetForceV (pins), 1e-9));
        UnsignedM1D forceSet = regRead(pins, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        double forceFinal = AT1x_HELPER::decodeADC(forceSet[firstActiveSite][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        if (!isSim()) VERBOSE_CHECK(checkClose(pins, -1.0, forceFinal, 100e-3));        
    }   
    
    // ForceV to 0.0 to change rails
    VERBOSE(VI.ForceV(pins, 0.0));
    VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));
    


    VERBOSE(VI.Disconnect (pins));
}


////////////////////////////////////////////////////////////////////////////////
//   Description of test                                 | Pass/Fail criteria using
//|x| Execute sequence with no breakdown                 | Result: PASS, Breakdown: INVALID
//|x| Execute sequence with no peak-current              | Peak current: INVALID
//|x| Execute sequence with single pin / site breakdown  | Result: PASS/FAIL, Breakdown: INVALID/Valid
//|x| Execute sequence with all pins breakdown           | Result: FAIL, Breakdown: Valid
//|x| Execute sequence with early peak-current           | Peak current: Valid, Time: Early, Voltage: Valid
//|x| Execute sequence with late peak-current            | Peak current: Valid, Time: Late, Voltage: Valid
//| | Back to back call (without re-execution)           | Expect same results
TEST(ReadLeakageResults)
{
    PrintTestName( );

    PinML pins  = "PG_SLMS_TEST";
    PinML pin1  = "P00_SLMS";
    StringS seq = "seq1";
    int numPins = pins.GetNumPins();

    VERBOSE(VI.SetTimeout(2.0));
    VI.Initialize(pins); TIME.WaitForAllDelays();
    VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));

    ////////////////////////////////////////////////////////////////////////////
    //Execute sequence with no breakdown                 | Result: PASS, Breakdown: INVALID
    //Execute sequence with no peak-current              | Peak current: INVALID
    if (1)
    {
        VERBOSE(VI.DeleteAllSequences());
        VERBOSE(VI.SetInvalidMeasureValue(pins, NAN));

        ////////////////////////////////////////////////////////////////////////
        //
        VERBOSE(VI.DefineSequence(seq, pins));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0, 10 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.EndSequence(seq));

        ResultSim sim(seq, pins);

        dprintf("    Execute sequence with no breakdown\n");
        dprintf("    Execute sequence with no peak-current\n");
        DUMP2(pins, sim.mLeakage);
        VERBOSE(VI.ForceV(pins, 0));
        VERBOSE(VI.StartSequence(seq, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        VILeakageResultStruct results;
        sim.mLeakage.PeakCurrent = VI.GetInvalidMeasureValue(pins);
        sim.mLeakage.TestResult  = TMResultM1D(numPins, TM_PASS);
        VI.ReadLeakageResults(pins, results, sim.mLeakage);

        VERBOSE_CHECK(checkBreakdownResults(pins, sim.mLeakage, results));

        BREAKPOINT("AfterTest", 1);
    }

    ////////////////////////////////////////////////////////////////////////////
    //Execute sequence with single pin / site breakdown   | Result: PASS/FAIL, Breakdown: INVALID/Valid
    VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
    if (1)
    {
        VERBOSE(VI.DeleteAllSequences());
        VERBOSE(VI.SetInvalidMeasureValue(pins, NAN));

        ////////////////////////////////////////////////////////////////////////
        VERBOSE(VI.DefineSequence(seq, pins));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0, 10 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(3.0, 10 * 20e-6, 0.0007, false, 0)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0, 10 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.EndSequence(seq));
        ////////////////////////////////////////////////////////////////////////

        ResultSim sim(seq, pins);
        dprintf("    Execute sequence with single pin / site breakdown \n");
        DUMP(pins, sim.mLeakage);
        VERBOSE(VI.ForceV(pins, 0));
        VERBOSE(VI.StartSequence(seq, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        VIConnectPathM1D connectState(pins.GetNumPins(), VI_TO_DUT);
        VILeakageResultStruct results;

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE siteNo = *siteItr;
            if ( ((siteNo % 5) == 1) || ((siteNo % 5) == 3) )
            {
                sim.mLeakage.TestResult[siteNo][0] = TM_FAIL;    // fail at 730uA, and 754uA respectively
                sim.mLeakage.LeakageTime[siteNo][0] = 2e-4;
                sim.mLeakage.LeakageCurrent[siteNo][0] = 1.22e-4;
                sim.mLeakage.ForcedVoltage[siteNo][0] = 3.0;
                connectState[siteNo][0] = VI_DISCONNECTED;
            }
        }
        VI.ReadLeakageResults(pins, results, sim.mLeakage);

        VERBOSE_CHECK(checkBreakdownResults(pins, sim.mLeakage, results));
        if (!isSim())
            VERBOSE_CHECK(checkEqual(pins, connectState, VI.GetConnectPath(pins)));
        BREAKPOINT("AfterTest", 1);
    }

    ////////////////////////////////////////////////////////////////////////////
    //  Execute sequence with all pins breakdown           | Result: FAIL, Breakdown: Valid
    VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
    if (1)
    {
        VERBOSE(VI.SetInvalidMeasureValue(pins, NAN));

        ////////////////////////////////////////////////////////////////////////
        VERBOSE(VI.DefineSequence(seq, pins));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0, 10 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(5, 10 * 20e-6, 1e-4, false, 0)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(5, 10 * 20e-6, 1e-4, false, 0)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(5, 10 * 20e-6, 1e-4, false, 0)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(5, 10 * 20e-6, 1e-4, false, 0)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(5, 10 * 20e-6, 1e-4, false, 0)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(5, 10 * 20e-6, 1e-4, false, 0)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(5, 10 * 20e-6, 1e-4, false, 0)));
        VERBOSE(VI.EndSequence(seq));
        ////////////////////////////////////////////////////////////////////////

        ResultSim sim(seq, pins);

        dprintf("    Execute sequence with all pins breakdown\n");
        DUMP2(pins, sim.mLeakage);
        VERBOSE(VI.ForceV(pins, 0));
        VERBOSE(VI.StartSequence(seq, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        VILeakageResultStruct results;
        VI.ReadLeakageResults(pins, results, sim.mLeakage);

        sim.mLeakage.TestResult = TMResultM1D(numPins, TM_FAIL);
        sim.mLeakage.LeakageTime = FloatM1D(numPins, 2e-4);
        sim.mLeakage.ForcedVoltage = FloatM1D(numPins, 5.0);
        sim.mLeakage.PeakCurrent = VI.GetInvalidMeasureValue(pins);

        VERBOSE_CHECK(checkBreakdownResults(pins, sim.mLeakage, results));
        if (!isSim())
        {
            // all sites had broken down so they are disconnected
            VIConnectPathM1D connectState(pins.GetNumPins(), VI_DISCONNECTED);
            VERBOSE_CHECK(checkEqual(pins, connectState, VI.GetConnectPath(pins)));
        }
        BREAKPOINT("AfterTest", 1);
    }

    ////////////////////////////////////////////////////////////////////////////
    //| | Execute sequence with early peak-current           | Peak current: Valid, Time: Early, Voltage: Valid
    VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
    if (1)
    {
        VERBOSE(VI.SetInvalidMeasureValue(pins, NAN));

        ////////////////////////////////////////////////////////////////////////
        VERBOSE(VI.DefineSequence(seq, pins));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0, 10 * 20e-6, UTL_VOID, true, 1)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(1.5, 10 * 20e-6, UTL_VOID, true, 1)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(2, 10 * 20e-6, UTL_VOID, true, 2)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(3, 10 * 20e-6, UTL_VOID, true, 4)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(4, 10 * 20e-6, UTL_VOID, false, 5)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(1.7, 10 * 20e-6, UTL_VOID, false, 5)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(1.7, 10 * 20e-6, UTL_VOID, true, 2)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0, 10 * 20e-6, UTL_VOID, true, 1)));
        VERBOSE(VI.EndSequence(seq));
        ////////////////////////////////////////////////////////////////////////

        ResultSim sim(seq, pins);

        dprintf("    Execute sequence with early peak-current\n");
        DUMP2(pins, sim.mLeakage);
        VERBOSE(VI.ForceV(pins, 0));
        VERBOSE(VI.StartSequence(seq, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        VILeakageResultStruct results;
        VI.ReadLeakageResults(pins, results, sim.mLeakage);

        sim.mLeakage.PeakCurrentTime = FloatM1D(numPins, 6e-4);
        sim.mLeakage.PeakCurrentVoltage = FloatM1D(numPins, 3.0);

        VERBOSE_CHECK(checkBreakdownResults(pins, sim.mLeakage, results));

        BREAKPOINT("AfterTest", 1);
    }

    ////////////////////////////////////////////////////////////////////////////
    ///| | Execute sequence with late peak-current            | Peak current: Valid, Time: Late, Voltage: Valid
    VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
    if (1)
    {
        VERBOSE(VI.SetInvalidMeasureValue(pins, NAN));
        ////////////////////////////////////////////////////////////////////////
        VERBOSE(VI.DefineSequence(seq, pins));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0, 10 * 20e-6, UTL_VOID, true, 1)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(1, 10 * 20e-6, UTL_VOID, true, 1)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(2, 10 * 20e-6, UTL_VOID, true, 2)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(3, 10 * 20e-6, UTL_VOID, true, 4)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(4, 10 * 20e-6, UTL_VOID, true, 5)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(1.1, 10 * 20e-6, UTL_VOID, false, 2)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(1.1, 10 * 20e-6, UTL_VOID, true, 2)));
        VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0, 10 * 20e-6, UTL_VOID, true, 1)));
        VERBOSE(VI.EndSequence(seq));
        ////////////////////////////////////////////////////////////////////////

        ResultSim sim(seq, pins);

        dprintf("    Execute sequence with late peak-current\n");
        DUMP2(pins, sim.mLeakage);
        VERBOSE(VI.ForceV(pins, 0));
        VERBOSE(VI.StartSequence(seq, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        VILeakageResultStruct results;
        VI.ReadLeakageResults(pins, results, sim.mLeakage);

        sim.mLeakage.PeakCurrentTime = FloatM1D(numPins, 8e-4);
        sim.mLeakage.PeakCurrentVoltage = FloatM1D(numPins, 4.0);

        VERBOSE_CHECK(checkBreakdownResults(pins, sim.mLeakage, results));

        BREAKPOINT("AfterTest", 1);
    }
    VERBOSE(VI.Disconnect (pins));
}

////////////////////////////////////////////////////////////////////////////////
//    Description of test                      | Pass/Fail criteria using
//|X| Wait on completed sequence               | Timeout: False
//|X| Wait on sequence not causing the timeout | Timeout: False
//|X| Wait on sequence causing the timeout     | Timeout: True
TEST(Wait)
{
    PrintTestName( );

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    PinML pins = "PG_SLMS_TEST";
    PinML trigOut = "TrigOut1";
    StringS seq = "seq1";

    VI.Initialize(pins); TIME.WaitForAllDelays();
    VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));

    VERBOSE(VI.SetTimeout(0.5));
    VERBOSE(VI.DeleteAllSequences());


    VERBOSE(VI.DefineSequence(seq, pins));
    VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0, 4096 * 20e-6, 5e-6, false, 0)));
    VERBOSE(VI.EndSequence(seq));

    ////////////////////////////////////////////////////////////////////////////
    //1) triggering on start - no timeout
    dprintf("    Wait on sequence not causing the timeout\n");
    VERBOSE(VI.StartSequence(seq, pins));
    VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

    dprintf("    Wait on completed sequence\n");
    VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

    ////////////////////////////////////////////////////////////////////////////
    //2) triggering on syncref without generating trigger  - timeout
    dprintf("    Wait on sequence causing the timeout\n");
    VERBOSE(SYS.ConnectSyncRef(trigOut, "SyncRef1"));
    VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
    VERBOSE(VI.StartSequence(seq, pins));
    VERBOSE_CHECK(checkEqual(pins, !isSim(), VI.Wait(pins)));
    // expecting false on simulator, true on tester =>  using !isSim() as argument

    ////////////////////////////////////////////////////////////////////////////
    //3) same as 1). triggering on start - no timeout
    dprintf("    Wait on sequence not causing the timeout\n");
    VERBOSE(VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START));
    VERBOSE(VI.StartSequence(seq, pins));
    VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

    ////////////////////////////////////////////////////////////////////////////
    //4) same as 2). triggering on syncref without generating trigger  - timeout
    dprintf("    Wait on sequence causing the timeout\n");
    VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
    VERBOSE(VI.StartSequence(seq, pins));
    VERBOSE_CHECK(checkEqual(pins, !isSim(), VI.Wait(pins)));
    // expecting false on simulator, true on tester =>  using !isSim() as argument

    ////////////////////////////////////////////////////////////////////////////
    //5) triggering on syncref with generating trigger  - no timeout
    dprintf("    Wait on sequence not causing the timeout\n");
    VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
    VERBOSE(VI.StartSequence(seq, pins));
    VERBOSE(SYS.GenerateTrigger(trigOut));
    VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

    ////////////////////////////////////////////////////////////////////////////
    // Cleanup
    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
    SYS.DisconnectSyncRef(trigOut);

    VERBOSE(VI.Disconnect (pins));
}

////////////////////////////////////////////////////////////////////////////////
//    Description of test                      | Pass/Fail criteria using
//|X| Wait on sequence causing the timeout     | Timeout: True
TEST(Timeout)
{
    PrintTestName( );

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    PinML pins = "PG_SLMS_TEST";
    PinML trigOut = "TrigOut1";
    StringS seq = "seq1";

    VI.Initialize(pins); TIME.WaitForAllDelays();
    VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));

    VERBOSE(VI.DeleteAllSequences());
    VERBOSE(VI.DefineSequence(seq, pins));
    VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0, 4096 * 20e-6, 5e-6, false, 0)));
    VERBOSE(VI.EndSequence(seq));

    VERBOSE(SYS.ConnectSyncRef(trigOut, "SyncRef1"));
    VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));

    ////////////////////////////////////////////////////////////////////////////
    //1) triggering on syncref without generating trigger  - timeout
    dprintf("    Wait on sequence causing the timeout\n");
    for (double expectedTimeout = 0.1; expectedTimeout <= 0.41; expectedTimeout += 0.1)
    {
        VERBOSE(VI.SetTimeout(expectedTimeout));
        VERBOSE_CHECK(checkClose(expectedTimeout, VI.GetTimeout(), 1e-9));
        TIME.StartTimer();
        VERBOSE(VI.StartSequence(seq, pins));
        VERBOSE_CHECK(checkEqual(pins, !isSim(), VI.Wait(pins)));
        if (isSim()) TIME.Wait(expectedTimeout);
        //VERBOSE_CHECK(expectedTimeout < TIME.StopTimer());
        double stopTimer = (double)(TIME.StopTimer());
        CHECK(expectedTimeout - stopTimer <= 0.01);
    }

    ////////////////////////////////////////////////////////////////////////////
    // Cleanup
    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
    SYS.DisconnectSyncRef(trigOut);

    VERBOSE(VI.Disconnect (pins));
}

////////////////////////////////////////////////////////////////////////////////
// Single shot measurement tests, using force voltage measure current methodology
//
TEST(ForceVMeasureI)
{
    PrintTestName( );
    PinML pins = "PG_SLMS_TEST";
    int numPins = pins.GetNumPins();

    Sites savedSites = ActiveSites;
    VI.InitializeMeasure( pins );

    VERBOSE_CHECK(checkClose(pins, 20e-6, VI.GetMeasureDelay(pins), 1e-16));
    VERBOSE_CHECK(checkEqual(MEASURE_PARALLEL, VI.GetMeasureMethod()));
    VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins)));
    VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_I, VI.GetMeasureType(pins)));
    VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins)));
    VERBOSE_CHECK(checkEqual(pins, 1, VI.GetSamplesAverageCount(pins)));
    VERBOSE_CHECK(checkClose(pins, UTL_FAIL_VALUE, VI.GetInvalidMeasureValue( pins ), 1.0e-6 ));

    VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
    VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));

    int numSamples = 10; // 100;
    VERBOSE(VI.SetMeasureSamples(pins,numSamples));
    VERBOSE(VI.SetMeasureDelay(pins, 20e-6));
    // ForceV to 0.0 to change rails
    VERBOSE(VI.ForceV(pins, 0.0)); 
    VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));
       
    // Exercise single shot MeasureIAverage() and MeasureISamples() API
    dprintf("    Looping force voltage from -5V to 0V, measure current for 100 samples\n");
    for (double force = -5.0; force <= 0; force += 1.0)
    {
        //dprintf("force = %f\n", force);
        FloatM1D average;
        FloatM2D samples;
        FloatM1D simAverage= calculateAverage(pins, force);
        FloatM2D simSamples= calculateSamples(pins,  numSamples, force);
        FloatM1D averageError = calculateAverageError(pins, simAverage);
        FloatM2D samplesError = calculateSamplesError(pins, simSamples);
        dprintf("    Looping force voltage = %fV\n", force);
        VERBOSE(VI.ForceV(pins, force));
        TIME.Wait(50e-6); // Wait for FV to settle
        
        VERBOSE(VI.MeasureIAverage(pins, average, simAverage));
        VERBOSE_CHECK(checkClose(pins, simAverage,average, averageError));
        VERBOSE(VI.MeasureISamples(pins, samples, simSamples));
        VERBOSE_CHECK(checkClose(pins, simSamples,samples, samplesError));
        BREAKPOINT("AfterTest", 1);
    }

    numSamples = 30; // 1024;
    VERBOSE(VI.SetMeasureSamples(pins,numSamples));
    // ForceV to 0.0 to change rails
    VERBOSE(VI.ForceV(pins, 0.0));
    VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));
        
    // Exercise single shot StartMeasure(), ReadMeasureAverage() and ReadMeasureSamples API
    dprintf("    Looping force voltage from 0 to 5V, measure current for 1024 samples\n");
    for (double force = 0.0; force <= 5.0; force += 1.0)
    {
        FloatM1D average;
        FloatM2D samples;
        FloatM1D simAverage = calculateAverage(pins, force);
        FloatM2D simSamples = calculateSamples(pins, numSamples, force);
        FloatM1D averageError = calculateAverageError(pins, simAverage);
        FloatM2D samplesError = calculateSamplesError(pins, simSamples);
        dprintf("    Looping force voltage = %fV\n", force);
        VERBOSE(VI.Force(pins, VI_FORCE_V, force, 100, 12));
        
        VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES ));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
        
        VERBOSE(VI.ReadMeasureAverage(pins, average, simAverage));
        VERBOSE(VI.ReadMeasureSamples(pins, samples, simSamples));
        VERBOSE_CHECK(checkClose(pins, simSamples,samples, samplesError));
        VERBOSE_CHECK(checkClose(pins, simAverage,average, averageError));
        BREAKPOINT("AfterTest", 1);
    }
    // Check forceV without measure to see if BDMS_BUSY is busy if regresssion
    dprintf("    Looping VI.ForceV changing rails\n");
    for (int i = 0; i < 10; i++)
    {
        //dprintf("    Looping force voltage = 0V\n");        
        VERBOSE(VI.ForceV(pins, 0.0));  
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));
        //dprintf("    Looping force voltage = 5V\n");    
        VERBOSE(VI.ForceV(pins, 5.0));
        //dprintf("    Looping force voltage = 0V\n");
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));
        //dprintf("    Looping force voltage = -5V\n");
        VERBOSE(VI.ForceV(pins, -5.0));
    }

    VERBOSE(VI.Force(pins, VI_FORCE_V, 0, 100, 12));
    VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));
    VERBOSE(VI.Disconnect(pins));
}

////////////////////////////////////////////////////////////////////////////////
// test discharge path connection
//
TEST(DischargeMode)
{
    PrintTestName();

    PinML pins = "PG_VI_DISCHARGE";
    PinML digPins = "PG_BE_DISCHARGE";
    int numPins = digPins.GetNumPins();

    dprintf("    Discharge path connect test\n");
    if (digPins.GetBasicTypes() == PINTYPE_DIGITAL_PIN)
    {
        VERBOSE(DIGITAL.Disconnect(digPins, DIGITAL_DCL_TO_DUT));
    }

    VERBOSE(VI.Initialize(digPins));
    VERBOSE(VI.Connect(digPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_DISCHARGE));

    FloatM1D V(numPins, 5.0);
    FloatM1D R(numPins, 1e6);
    FloatM1D Iexp = V / R;
    FloatM1D Imeas;

    VERBOSE(VI.SetMeasureIRange(digPins, Iexp));
    VERBOSE(VI.ForceV(digPins, V));
    VERBOSE(VI.SetMeasureSamples(digPins, 1000));
    VERBOSE(VI.MeasureIAverage(digPins, Imeas, Iexp));
    FloatM1D averageError = calculateAverageError(digPins, Iexp);
    VERBOSE_CHECK(checkClose(digPins, Iexp, Imeas, averageError));
    BREAKPOINT("AfterTest", 1);

    dprintf("    Discharge path disconnect test\n");
    FloatM1D IDiscMeas;
    VERBOSE(VI.Disconnect(pins));
    VERBOSE(VI.MeasureIAverage(digPins, IDiscMeas, 0.0));
    CHECK(IDiscMeas < Imeas);
    VERBOSE_CHECK(checkClose(digPins, 0.0, IDiscMeas, 5e-7));
    BREAKPOINT("AfterTest", 1);

    VERBOSE(VI.Disconnect(digPins));
}

////////////////////////////////////////////////////////////////////////////////
// Perform transitions detect tests
//
TEST(TransientDetect)
{
    PrintTestName( );

    PinML pins = "PG_SLMS_TD";
    int numPins = pins.GetNumPins();

    Sites savedSites = ActiveSites;

    VI.Initialize(pins); TIME.WaitForAllDelays();
    VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));

    ////////////////////////////////////////////////////////////////////////////
    // positive voltage
    {
        double force = 4.0;
        double forceHi = 8.0;
        double forceLo = 0.0;
        double hiLimit = 6.0;
        double loLimit = 2.0;

        dprintf("    Transient Detect test on force 4.0V, hiLimit = 6.0V, loLimit = 2.0V, and moving forceHi = 8.0V, forceLo = 0.0V \n");
        // Disable the Alarms and set the FV to 4V
        VERBOSE(VI.DisableTransientDetect(pins));
        VERBOSE(VI.ForceV(pins, force));
        TIME.Wait(50e-6); // Wait for FV to settle

        // Check alarm are not set (Try1)
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Set the TD HIGH 6V, Enabled (by default), No alarm expected
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, hiLimit, loLimit));
        TIME.Wait(50e-6); // Wait for DAC to settle
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Create the ALARM condition by changing FV to 8V (beyond the TD HIGH of 6V)
        VERBOSE(VI.ForceV(pins, forceHi));
        TIME.Wait(50e-6); // Wait for FV to settle
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared

        VERBOSE(VI.DisableTransientDetect(pins));
        TIME.Wait(50e-6); // Wait to ensure alarm is not getting set because its been disabled
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Back to default, no transient detect enable, there should be no alarm
        VERBOSE(VI.ForceV(pins, force));
        TIME.Wait(50e-6); // Wait for FV to settle
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Re-enabled TD (HIGH @ 6V), No alarm expected
        VERBOSE(VI.EnableTransientDetect(pins));
        if (RunTime.BreakpointActive("AfterEnableTD"))
            RunTime.Breakpoint("AfterEnableTD",
                    StringS("After EnableTransientDetect()\n"));

        TIME.Wait(50e-6);
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Set TD LOW at 2V limit
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, hiLimit, loLimit));
        TIME.Wait(50e-6);
        if (RunTime.BreakpointActive("AfterEnableTD"))
            RunTime.Breakpoint("AfterEnableTD",
                    StringS("After SetTransientLimits(TRIP_LOW::2V on Force 4V)\n"));
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Create the ALARM condition by changing FV to 0V (beyond the TD LOW of 2V)
        VERBOSE(VI.ForceV(pins, forceLo));
        TIME.Wait(50e-6); // Wait for FV to settle
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        VERBOSE(VI.DisableTransientDetect(pins));
        TIME.Wait(50e-6); // Wait for another try to ensure alarm is not getting set because its been disabled
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Back to default forceV to 4V, no transient detect enable, there should be no alarm
        VERBOSE(VI.ForceV(pins, force));
        TIME.Wait(50e-6); // Wait for FV to settle
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Set the TD LOW 2V, Enabled (by default), No alarm expected
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, hiLimit, loLimit));
        TIME.Wait(50e-6);
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        if (RunTime.BreakpointActive("AfterEnableTD"))
            RunTime.Breakpoint("AfterEnableTD",
                    StringS("After EnableTransientDetect() TD_Low::2V at force 4V\n"));

        // Create the ALARM condition by changing FV to 0V (beyond the TD LOW of 2V)
        VERBOSE(VI.ForceV(pins, forceLo));
        TIME.Wait(50e-6); // Wait for FV to settle
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared

        VERBOSE(VI.DisableTransientDetect(pins));
        TIME.Wait(50e-6); // Wait for TD system disabled
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Back to default forceV = 4V, no transient detect enable, there should be no alarm
        VERBOSE(VI.ForceV(pins, force));
        TIME.Wait(50e-6); // Wait for force to settle
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        if (RunTime.BreakpointActive("AfterEnableTD"))
            RunTime.Breakpoint("AfterEnableTD",
                    StringS("After ForceV() TD_Low::2V at force 4V\n"));
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Create the alarm condition, by set the TD LOW 6V, Enabled (by default)
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, hiLimit, hiLimit));
        TIME.Wait(50e-6); // wait TD DAC to set
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));

        // Create the alarm condition, by set the TD HIGH (2V) lower that forceV (4V), Enabled (by default)
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, loLimit, loLimit));
        TIME.Wait(50e-6); // TODO: Ask Howard how much time it takes for TD DAC to set
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        VERBOSE(VI.DisableTransientDetect(pins));
        TIME.Wait(50e-6); // Wait for another try to ensure alarm is not getting set because its been disabled
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
    }

    // ForceV to 0.0 to change rails
    // cout<<__FILE__ << ":" << __LINE__ << ": ForceV = 0V " << endl;        
    VERBOSE(VI.ForceV(pins, 0.0));
    VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));
    
    ////////////////////////////////////////////////////////////////////////////
    // negative voltage
    {
        double force = -2.0;
        double forceHi = 2.0;
        double forceLo = -6.0;
        double hiLimit = 0.0;
        double loLimit = -4.0;

        dprintf("    Transient Detect test on force -2.0V, hiLimit = 0.0V, loLimit = -4.0V, and moving forceHi = 2.0V, forceLo = -6.0V \n");
        // Disable the Alarms and set the FV to -2V
        VERBOSE(VI.DisableTransientDetect(pins));
        VERBOSE(VI.ForceV(pins, force));
        TIME.Wait(50e-6); // Wait for FV to settle

        // Check alarm are not set (Try1)
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Set the TD HIGH 0V, Enabled (by default), No alarm expected
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, hiLimit, loLimit));
        TIME.Wait(50e-6); // TODO: Ask Howard how much time it takes for TD DAC to set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // ForceV to 0.0 to change rails
        //cout<<__FILE__ << ":" << __LINE__ << ": ForceV = 0V " << endl;        
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));


        // Create the ALARM condition by changing FV to 2V (beyond the TD HIGH of 0V)
        VERBOSE(VI.ForceV(pins, forceHi));
        TIME.Wait(50e-6); // Wait for FV to settle
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared

        VERBOSE(VI.DisableTransientDetect(pins));
        TIME.Wait(50e-6); // Wait for another try to ensure alarm is not getting set because its been disabled
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // ForceV to 0.0 to change rails
        //cout<<__FILE__ << ":" << __LINE__ << ": ForceV = 0V " << endl;        
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));

        // Back to default force -2V, no transient detect enable, there should be no alarm
        VERBOSE(VI.ForceV(pins, force));
        TIME.Wait(50e-6); // Wait for FV to settle
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Re-enabled TD (HIGH @ 0V), No alarm expected
        VERBOSE(VI.EnableTransientDetect(pins));
        TIME.Wait(50e-6);
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        if (RunTime.BreakpointActive("AfterEnableTD"))
            RunTime.Breakpoint("AfterEnableTD",
                    StringS("After EnableTransientDetect()\n"));

        // Set the TD LOW -4V, Enabled (by default), No alarm expected
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, hiLimit, loLimit));
        TIME.Wait(50e-6); // TODO: Ask Howard how much time it takes for TD DAC to set
        if (RunTime.BreakpointActive("AfterEnableTD"))
            RunTime.Breakpoint("AfterEnableTD",
                    StringS("After SetTransientLimits(TRIP_LOW::-4V on Force -2V)\n"));

        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Create the ALARM condition by changing FV to -6V (beyond the TD LOW of -4V)
        VERBOSE(VI.ForceV(pins, forceLo));
        TIME.Wait(50e-6); // Wait for FV to settle
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared

        VERBOSE(VI.DisableTransientDetect(pins));
        TIME.Wait(50e-6); // Wait for another try to ensure alarm is not getting set because its been disabled
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Back to default forceV = -2V, no transient detect enable, there should be no alarm
        VERBOSE(VI.ForceV(pins, force));
        TIME.Wait(50e-6); // Wait for FV to settle
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        if (RunTime.BreakpointActive("AfterEnableTD"))
            RunTime.Breakpoint("AfterEnableTD",
                    StringS("After ForceV() TD Low::-4V at force -2V\n"));

        // Set the TD LOW -4V, Enabled (by default), No alarm expected
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, hiLimit, loLimit));
        TIME.Wait(50e-6);
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        if (RunTime.BreakpointActive("AfterEnableTD"))
            RunTime.Breakpoint("AfterEnableTD",
                    StringS("After EnableTransientDetect() TD_Low::-4V at force -2V\n"));

        // Create the ALARM condition by changing FV to -6V (beyond the TD LOW of -4V)
        VERBOSE(VI.ForceV(pins, forceLo));
        TIME.Wait(50e-6); // Wait for FV to settle
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared

        VERBOSE(VI.DisableTransientDetect(pins));
        TIME.Wait(50e-6); // Wait for TD system disabled
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Back to default forceV = -2V, no transient detect enable, there should be no alarm
        VERBOSE(VI.ForceV(pins, force));
        TIME.Wait(50e-6); // Wait for force to settle
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        if (RunTime.BreakpointActive("AfterEnableTD"))
            RunTime.Breakpoint("AfterEnableTD",
                    StringS("After ForceV() TD_Low::-4V at force -2V\n"));
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Create the alarm condition, by set the TD LOW 0V, Enabled (by default)
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, hiLimit, hiLimit));
        TIME.Wait(50e-6); // TODO: Ask Howard how much time it takes for TD DAC to set
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared

        // Create the alarm condition, by set the TD HIGH (-4V) lower that forceV (0V), Enabled (by default)
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, loLimit, loLimit));
        TIME.Wait(50e-6); // TODO: Ask Howard how much time it takes for TD DAC to set
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        VERBOSE(VI.DisableTransientDetect(pins));
        TIME.Wait(50e-6); // Wait for another try to ensure alarm is not getting set because its been disabled
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
    }


    ////////////////////////////////////////////////////////////////////////////
    // close to 0V voltage
    {
        double force = 0.0;
        double forceHi = 1.5;
        double forceLo = -1.5;
        double hiLimit = 1.0;
        double loLimit = -1.0;

        // ForceV to 0.0 to change rails
        //cout<<__FILE__ << ":" << __LINE__ << ": ForceV = 0V " << endl;        
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));

        dprintf("    Transient Detect test on force 0.0V, hiLimit = 1.0V, loLimit = -1.0V, and moving forceHi = 1.5V, forceLo = -1.5V\n");
        // Disable the Alarms and set the FV to 0V
        VERBOSE(VI.DisableTransientDetect(pins));
        VERBOSE(VI.ForceV(pins, force));
        TIME.Wait(50e-6); // Wait for FV to settle

        // Check alarm are not set (Try1)
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Set the TD HIGH 1.0V, Enabled (by default), No alarm expected
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, hiLimit, loLimit));
        TIME.Wait(50e-6); // Wait for DAC to settle
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Create the ALARM condition by changing FV to 1.5V (beyond the TD HIGH of 1.0V)
        VERBOSE(VI.ForceV(pins, forceHi));
        TIME.Wait(50e-6); // Wait for FV to settle
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared

        VERBOSE(VI.DisableTransientDetect(pins));
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Back to default, no transient detect enable, there should be no alarm
        VERBOSE(VI.ForceV(pins, force));
        TIME.Wait(50e-6); // Wait for FV to settle
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Re-enabled TD (HIGH @ 1.0V), No alarm expected
        VERBOSE(VI.EnableTransientDetect(pins));
        TIME.Wait(50e-6);
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Set the TD LOW -1V, Enabled (by default), No alarm expected
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, hiLimit, loLimit));
        TIME.Wait(50e-6);
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        if (RunTime.BreakpointActive("AfterEnableTD"))
            RunTime.Breakpoint("AfterEnableTD",
                    StringS("After SetTransientLimits(TRIP_LOW::2V on Force 4V)\n"));

        // ForceV to 0.0 to change rails
        //cout<<__FILE__ << ":" << __LINE__ << ": ForceV = 0V " << endl;        
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));

        // Create the ALARM condition by changing FV to -1.5V (beyond the TD LOW of -1V)
        VERBOSE(VI.ForceV(pins, forceLo));
        TIME.Wait(50e-6); // Wait for FV to settle
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared

        VERBOSE(VI.DisableTransientDetect(pins));
        TIME.Wait(50e-6); // Wait for another try to ensure alarm is not getting set because its been disabled
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Back to default forceV to 0V, no transient detect enable, there should be no alarm
        VERBOSE(VI.ForceV(pins, force));
        TIME.Wait(50e-6); // Wait for FV to settle
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // Set the TD LOW -1V, Enabled (by default), No alarm expected
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, hiLimit, loLimit));
        TIME.Wait(50e-6);
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        if (RunTime.BreakpointActive("AfterEnableTD"))
            RunTime.Breakpoint("AfterEnableTD",
                    StringS("After EnableTransientDetect() TD_Low::2V at force 4V\n"));

        // Create the ALARM condition by changing FV to -1.5V (beyond the TD LOW of -1V)
        VERBOSE(VI.ForceV(pins, forceLo));
        TIME.Wait(50e-6); // Wait for FV to settle
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared

        VERBOSE(VI.DisableTransientDetect(pins));
        TIME.Wait(50e-6); // Wait for TD system disabled
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        // ForceV to 0.0 to change rails
        //cout<<__FILE__ << ":" << __LINE__ << ": ForceV = 0V " << endl;        
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));

        // Back to default forceV = 0V, no transient detect enable, there should be no alarm
        VERBOSE(VI.ForceV(pins, force));
        TIME.Wait(50e-6); // Wait for force to settle
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        if (RunTime.BreakpointActive("AfterEnableTD"))
            RunTime.Breakpoint("AfterEnableTD",
                    StringS("After ForceV() TD_Low::-1V at force 0V\n"));

        // Create the alarm condition, by set the TD LOW 1V, Enabled (by default)
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, hiLimit, hiLimit));
        TIME.Wait(50e-6); // wait TD DAC to set
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_LOWLIMIT, VI.ReadAlarms(pins)));

        // Create the alarm condition, by set the TD HIGH (-1V) lower that forceV (0V), Enabled (by default)
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, loLimit, loLimit));
        TIME.Wait(50e-6); // TODO: Ask Howard how much time it takes for TD DAC to set
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(pins, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(pins)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        VERBOSE(VI.DisableTransientDetect(pins));
        TIME.Wait(50e-6); // Wait for another try to ensure alarm is not getting set because its been disabled
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
    }

    VERBOSE(VI.DisableTransientDetect(pins));
    VERBOSE(VI.Disconnect(pins));
    RunTime.SetActiveSites(savedSites);
}
///////////////////////////////////////////////////////////////////////////////////
// Perform single shot test follow by sequence execution to make sure no regression
// happend
TEST(SingleShotThenSequence)
{
    PrintTestName( );
    PinML pins = "PG_SLMS_TEST";
    StringS seq1("seq1");
    int numPins = pins.GetNumPins();
    int allSubSystems = 0x5555;

    ////////////////////////////////////////////////////////////////////////////////
    // Perform single shot measurement
    dprintf("    Execute single shot measurements of 150 samples\n");
    {
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));

        int numSamples = 150;
        double force = -4.0;
        VERBOSE(VI.SetMeasureSamples(pins,numSamples));
        VERBOSE(VI.SetMeasureDelay(pins, 20e-6));
        // ForceV to 0.0 to change rails
        //cout<<__FILE__ << ":" << __LINE__ << ": ForceV = 0V " << endl;        
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));

        BREAKPOINT("AfterTest", 1);
        {
            FloatM1D average;
            FloatM2D samples;
            FloatM1D simAverage= calculateAverage(pins, force);
            FloatM2D simSamples= calculateSamples(pins,  numSamples, force);
            FloatM1D averageError = calculateAverageError(pins, simAverage);
            FloatM2D samplesError = calculateSamplesError(pins, simSamples);
            VERBOSE(VI.ForceV(pins, force));
            TIME.Wait(50e-6); // Wait for FV to settle
            VERBOSE(VI.MeasureIAverage(pins, average, simAverage));
            VERBOSE_CHECK(checkClose(pins, simAverage,average, averageError));
            VERBOSE(VI.MeasureISamples(pins, samples, simSamples));
            VERBOSE_CHECK(checkClose(pins, simSamples,samples, samplesError));
            BREAKPOINT("AfterTest", 1);
        }
        VERBOSE(VI.Force(pins, VI_FORCE_V, 0, 100, 12));
        VERBOSE(VI.Disconnect(pins));
    }

    ////////////////////////////////////////////////////////////////////////////
    //Define seq1 with 10 samples (100 wf samples) measurements with +ve   | 10/100 samples
    if (1)
    {
        VERBOSE(VI.SetTimeout(0.5));
        VERBOSE(VI.DeleteAllSequences());
        VERBOSE(VI.SetInvalidMeasureValue(pins, NAN));

        VERBOSE(VI.DefineSequence(seq1, pins));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 0.1,  2 * 20e-6, 5e-3, true, 2)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 1.0, 10 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0, 10 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0,  3 * 20e-6, 5e-3, true, 3)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 3.0, 25 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 4.0,  4 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 4.0,  4 * 20e-6, 5e-3, true, 4)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 3.0, 40 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0,  1 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0,  1 * 20e-6, 5e-3, true, 1)));
        VERBOSE(VI.EndSequence(seq1));
    }
    ////////////////////////////////////////////////////////////////////////////////////////////////////
    // StartSequence in cpu mode, Expect count will be 10 samples/ 100 waveforms for allpins
    dprintf("    Execute sequence with 10 measurements samples / 100 waveform measurements samples\n");
    if (1)
    {
        BREAKPOINT("AfterTest", 1);
        ResultSim sim(seq1, pins);
        sim.calculateResults(pins);
        sim.displayResults(pins);

        VERBOSE(VI.Initialize(pins));
        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.StartSequence(seq1, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
        VERBOSE(VI.Disconnect (pins));

        // Read sample count and sample measurements
        UnsignedM1D resultsM1D;
        VI.ReadMeasureCount(pins, resultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, resultsM1D));

        FloatM2D samples(numPins, 10);
        VI.ReadMeasureSamples(pins, samples, sim.mSamples);
        VERBOSE_CHECK(checkClose(pins, sim.mSamples, samples,sim.mSamplesError));

        // Read waveform count and waveform sample measurements
        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 100;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));

        FloatS floatDataSampleRate;
        FloatM2D waveforms(numPins, 100);
        VI.ReadMeasureWaveform(pins, floatDataSampleRate, waveforms, sim.mWaveform);
        VERBOSE_CHECK(checkClose(pins, sim.mWaveform, waveforms, sim.mWaveformError));

        // Read the Average of measurements
        FloatM1D averages(numPins);
        VI.ReadMeasureAverage(pins, averages, sim.mAverage);
        VERBOSE_CHECK(checkClose(pins, sim.mAverage, averages, sim.mAverageError));
    }
}

///////////////////////////////////////////////////////////////////////////////
// Perform sequence execution test follow by a single shot measurement to make sure
// no regression happend
//
TEST(SequenceThenSingleShot)
{
    PrintTestName( );
    PinML pins = "PG_SLMS_TEST";
    StringS seq1("seq1");
    int numPins = pins.GetNumPins();
    int allSubSystems = 0x5555;

    ////////////////////////////////////////////////////////////////////////////
    //Define seq1 with 50 samples (140 wf samples) measurements with +ve   | 50/140 samples
    dprintf("    Execute sequence with 50 measurements samples / 140 waveform measurements samples\n");
    if (1)
    {
        VERBOSE(VI.SetTimeout(0.5));
        VERBOSE(VI.DeleteAllSequences());
        VERBOSE(VI.SetInvalidMeasureValue(pins, NAN));

        VERBOSE(VI.DefineSequence(seq1, pins));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 0.1, 12 * 20e-6, 5e-3, true, 12)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 1.0, 10 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0, 10 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0, 13 * 20e-6, 5e-3, true, 13)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 3.0, 25 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 4.0,  4 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 4.0, 14 * 20e-6, 5e-3, true, 14)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 3.0, 40 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0,  1 * 20e-6, 5e-3, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0, 11 * 20e-6, 5e-3, true, 11)));
        VERBOSE(VI.EndSequence(seq1));
    }
    ////////////////////////////////////////////////////////////////////////////////////////////////////
    // StartSequence in cpu mode, Expect count will be 10 samples/ 100 waveforms for allpins
    if (1)
    {
        ResultSim sim(seq1, pins);
        sim.calculateResults(pins);
        sim.displayResults(pins);

        VERBOSE(VI.Initialize(pins));
        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.StartSequence(seq1, pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
        VERBOSE(VI.Disconnect (pins));

        // Read sample count and sample measurements
        UnsignedM1D resultsM1D;
        VI.ReadMeasureCount(pins, resultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, resultsM1D));

        FloatM2D samples(numPins, 50);
        VI.ReadMeasureSamples(pins, samples, sim.mSamples);
        VERBOSE_CHECK(checkClose(pins, sim.mSamples, samples,sim.mSamplesError));

        // Read waveform count and waveform sample measurements
        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 140;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));

        FloatS floatDataSampleRate;
        FloatM2D waveforms(numPins, 140);
        VI.ReadMeasureWaveform(pins, floatDataSampleRate, waveforms, sim.mWaveform);
        VERBOSE_CHECK(checkClose(pins, sim.mWaveform, waveforms, sim.mWaveformError));

        // Read the Average of measurements
        FloatM1D averages(numPins);
        VI.ReadMeasureAverage(pins, averages, sim.mAverage);
        VERBOSE_CHECK(checkClose(pins, sim.mAverage, averages, sim.mAverageError));

        BREAKPOINT("AfterTest", 1);
    }

    ////////////////////////////////////////////////////////////////////////////////
    // Perform single shot measurement
    dprintf("    Execute single shot measurements of 80 samples\n");
    {
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
        // ForceV to 0.0 to change rails
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));

        int numSamples = 80;
        double force = -4.0;
        VERBOSE(VI.SetMeasureSamples(pins,numSamples));
        VERBOSE(VI.SetMeasureDelay(pins, 20e-6));

        BREAKPOINT("AfterTest", 1);
        {
            FloatM1D average;
            FloatM2D samples;
            FloatM1D simAverage= calculateAverage(pins, force);
            FloatM2D simSamples= calculateSamples(pins,  numSamples, force);
            FloatM1D averageError = calculateAverageError(pins, simAverage);
            FloatM2D samplesError = calculateSamplesError(pins, simSamples);
            VERBOSE(VI.ForceV(pins, force));
            TIME.Wait(50e-6); // Wait for FV to settle
            VERBOSE(VI.MeasureIAverage(pins, average, simAverage));
            VERBOSE_CHECK(checkClose(pins, simAverage,average, averageError));
            VERBOSE(VI.MeasureISamples(pins, samples, simSamples));
            VERBOSE_CHECK(checkClose(pins, simSamples,samples, samplesError));
            BREAKPOINT("AfterTest", 1);
        }
        VERBOSE(VI.Force(pins, VI_FORCE_V, 0, 100, 12));
        VERBOSE(VI.Disconnect(pins));
    }    
}


////////////////////////////////////////////////////////////////////////////////
//    Description of test
// 1. Perform single shot measurement with or without trigger delay setup
// 2. Perform sequence measuremnt with or without trigger delay setup
// For each check if timeout does happened as well as if the measurement is done 
// by checking the number of sample count
TEST(TriggerMeasureDelayTest)
{
    PrintTestName( );

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    PinML pins = "PG_SLMS_TEST";
    int numPins = pins.GetNumPins();

    PinML trigOut = "TrigOut1";
    StringS seq1 = "seq1";
    FloatS timeout = 0.025;
    ////////////////////////////////////////////////////////////////////////////
    // Single shot test with measure trigger delay test
    dprintf("    Execute single shot measurements with measure trigger delay test\n");
    {
        int numSamples = 1024;
        double force = 5.0;
        UnsignedM1D cntResultsM1D;

        // ForceV to 0.0 to change rails
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));
        VERBOSE(VI.Force(pins, VI_FORCE_V, force, 100, 12));
        VERBOSE(VI.Initialize(pins));
        VERBOSE(VI.SetTimeout(timeout));
        VERBOSE(VI.SetMeasureSamples(pins,numSamples));
        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));

        // Exercise single shot StartMeasure(), ReadMeasureCount() without trigger delay
        {
            VERBOSE(SYS.ConnectSyncRef(trigOut, "SyncRef1"));
            VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
            VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES ));
            VERBOSE(SYS.GenerateTrigger(trigOut));

            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
            UnsignedM1D simVal(pins.GetNumPins(), numSamples);
            VI.ReadMeasureCount(pins, cntResultsM1D, simVal);
            VERBOSE_CHECK(checkEqual(pins, simVal, cntResultsM1D));
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 0);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0);

            ////////////////////////////////////////////////////////////////////////////
            // Cleanup
            VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
            SYS.DisconnectSyncRef(trigOut);
        }

        // Exercise single shot StartMeasure(), ReadMeasureCount() with trigger delay but CPU mode
        // so no need to setup trigger measure delay
        {
            VERBOSE(VI.SetMeasureTriggerDelay(pins, 40e-9));        
            VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES ));

            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
            UnsignedM1D simVal(pins.GetNumPins(), numSamples);
            VI.ReadMeasureCount(pins, cntResultsM1D, simVal);
            VERBOSE_CHECK(checkEqual(pins, simVal, cntResultsM1D));
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 0);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0);
        }

        // Exercise single shot StartMeasure(), ReadMeasureCount() with 40ns trigger delay 
        {
            VERBOSE(VI.SetMeasureTriggerDelay(pins, 40e-9));
            VERBOSE(SYS.ConnectSyncRef(trigOut, "SyncRef1"));
            VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
            VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES ));
            VERBOSE(SYS.GenerateTrigger(trigOut));

            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
            UnsignedM1D simVal(pins.GetNumPins(), numSamples);
            VI.ReadMeasureCount(pins, cntResultsM1D, simVal);
            VERBOSE_CHECK(checkEqual(pins, simVal, cntResultsM1D));
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 0);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 2);  // 40e-9/20e-9 = 2

            ////////////////////////////////////////////////////////////////////////////
            // Cleanup
            VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
            SYS.DisconnectSyncRef(trigOut);
        }

        // Exercise single shot StartMeasure(), ReadMeasureCount() with large trigger delay causing time out and less sample to collect
        {
            VERBOSE(VI.SetMeasureTriggerDelay(pins, 0.02));
            VERBOSE(SYS.ConnectSyncRef(trigOut, "SyncRef1"));
            VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
            TIME.StartTimer();
            VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES ));
            VERBOSE(SYS.GenerateTrigger(trigOut));

            VERBOSE_CHECK(checkEqual(pins, true, VI.Wait(pins)));
            double stopTimer = (double)(TIME.StopTimer());
            CHECK(timeout - stopTimer <= 0.01);
            UnsignedM1D simVal(pins.GetNumPins(), numSamples);
            VI.ReadMeasureCount(pins, cntResultsM1D, simVal);
            CHECK(simVal > cntResultsM1D);
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 0);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0xF4240);  // 0.02/20e-9 = 1000000

            ////////////////////////////////////////////////////////////////////////////
            // Cleanup
            VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
            SYS.DisconnectSyncRef(trigOut);
        }

        // Exercise single shot StartMeasure(), ReadMeasureCount() without trigger delay
        {
            VERBOSE(VI.SetMeasureTriggerDelay(pins, FloatS(UTL_VOID)));  // reset
            VERBOSE(SYS.ConnectSyncRef(trigOut, "SyncRef1"));
            VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
            VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES ));
            VERBOSE(SYS.GenerateTrigger(trigOut));

            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
            UnsignedM1D simVal(pins.GetNumPins(), numSamples);
            VI.ReadMeasureCount(pins, cntResultsM1D, simVal);
            VERBOSE_CHECK(checkEqual(pins, simVal, cntResultsM1D));
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 0);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0);

            ////////////////////////////////////////////////////////////////////////////
            // Cleanup
            VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
            SYS.DisconnectSyncRef(trigOut);
        }
        VERBOSE(VI.Disconnect (pins));
    }

    /////////////////////////////////////////////////////////////////////////////
    // Sequence Test with measure trigger delay
    dprintf("    Execute sequence measurement with measure trigger delay test\n");
    {
        VERBOSE(VI.Initialize(pins));
        VERBOSE(VI.SetTimeout(timeout));
        VERBOSE(VI.DeleteAllSequences());

        VERBOSE(VI.DefineSequence(seq1, pins));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 0.0,  20 * 20e-6, UTL_VOID, true, 20)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 1.0, 200 * 20e-6, 5e-3, true, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0,  30 * 20e-6, 5e-3, true, 30)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 3.0, 300 * 20e-6, UTL_VOID, false, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 4.0, 100 * 20e-6, 5e-3, true, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 5.0,  40 * 20e-6, 5e-3, true, 40)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 5.0, 100 * 20e-6, UTL_VOID, true, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 4.0, 200 * 20e-6, 5e-3, true, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 3.0,  50 * 20e-6, UTL_VOID, true, 0)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 2.0,  10 * 20e-6, UTL_VOID, true, 10)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet( 5.0,  50 * 20e-6, UTL_VOID, true, 0)));
        VERBOSE(VI.EndSequence(seq1));

        ResultSim sim(seq1, pins);
        sim.calculateResults(pins);
        sim.mCount = 100;
        sim.mWaveformCount = 1100;
        UnsignedM1D wfCntResultsM1D;
        UnsignedM1D cntResultsM1D;

        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.ForceV(pins, 0.0));

        // trigger start on seq1 but no trigger time delay
        {
            ////////////////////////////////////////////////////////////////////////////
            VERBOSE(SYS.ConnectSyncRef(trigOut, "SyncRef1"));
            VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
            VERBOSE(VI.StartSequence(seq1, pins));
            VERBOSE(SYS.GenerateTrigger(trigOut));
            
            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
            VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
            VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));
            VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
            VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 0);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0);

            BREAKPOINT("AfterMeasureTriggerDelayTest", 1);
            ////////////////////////////////////////////////////////////////////////////
            // Cleanup
            VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
            SYS.DisconnectSyncRef(trigOut);
        }

        // cpu start on seq1, with trigger time delay, does not effect anything, DLY value still 0
        {
            ////////////////////////////////////////////////////////////////////////////
            // ForceV to 0.0 to change rails
            VERBOSE(VI.SetMeasureTriggerDelay(pins, 40e-9));
            VERBOSE(VI.StartSequence(seq1, pins));

            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
            VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
            VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));
            VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
            VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 0);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0);

            BREAKPOINT("AfterMeasureTriggerDelayTest", 1);
            ////////////////////////////////////////////////////////////////////////////
            // Cleanup
            VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
            SYS.DisconnectSyncRef(trigOut);
        }

        // Exercise single shot StartMeasure(), ReadMeasureCount() with 40ns trigger delay 
        {
            VERBOSE(VI.SetMeasureTriggerDelay(pins, 40e-9));
            VERBOSE(SYS.ConnectSyncRef(trigOut, "SyncRef1"));
            VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
            VERBOSE(VI.StartSequence(seq1, pins));
            VERBOSE(SYS.GenerateTrigger(trigOut));

            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
            VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
            VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));
            VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
            VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 0);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 2);  // 40e-9/20e-9 = 2

            BREAKPOINT("AfterMeasureTriggerDelayTest", 1);
            ////////////////////////////////////////////////////////////////////////////
            // Cleanup
            VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
            SYS.DisconnectSyncRef(trigOut);
        }

        // trigger start on seq1, with large trigger time delay, causing timeout, and only part of waveform collected
        {
            ////////////////////////////////////////////////////////////////////////////
            // ForceV to 0.0 to change rails
            VERBOSE(VI.SetMeasureTriggerDelay(pins, 0.02));
            VERBOSE(SYS.ConnectSyncRef(trigOut, "SyncRef1"));
            VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
            TIME.StartTimer();
            VERBOSE(VI.StartSequence(seq1, pins));
            VERBOSE(SYS.GenerateTrigger(trigOut));
            
            VERBOSE_CHECK(checkEqual(pins, true, VI.Wait(pins)));
            double stopTimer = (double)(TIME.StopTimer());
            CHECK(timeout - stopTimer <= 0.01);
            VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
            CHECK(sim.mCount > cntResultsM1D);
            VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
            CHECK(sim.mWaveformCount > wfCntResultsM1D);
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 0);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0xF4240);  // 0.02/20e-9 = 1000000

            BREAKPOINT("AfterMeasureTriggerDelayTest", 1);
            ////////////////////////////////////////////////////////////////////////////
            // Cleanup
            VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
            SYS.DisconnectSyncRef(trigOut);
        }

        // again trigger start on seq1 but no trigger time delay
        {
            ////////////////////////////////////////////////////////////////////////////
            VERBOSE(VI.SetMeasureTriggerDelay(pins, FloatS(UTL_VOID))); // reset
            VERBOSE(SYS.ConnectSyncRef(trigOut, "SyncRef1"));
            VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
            VERBOSE(VI.StartSequence(seq1, pins));
            VERBOSE(SYS.GenerateTrigger(trigOut));

            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
            VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
            VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));
            VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
            VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 0);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0); 

            BREAKPOINT("AfterMeasureTriggerDelayTest", 1);
            ///////////////////////////////////////////////////////////////////////////
            // Cleanup
            VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
            SYS.DisconnectSyncRef(trigOut);
        }
    }
    VERBOSE(VI.Disconnect (pins));
}
////////////////////////////////////////////////////////////////////////////////
//
#if 0
TEST(Miscellaneous)
{
    PrintTestName( );
}
#endif

//////////////////////////////////////////////////////////////////////
//
TEST(viAT1xTestDebug)
{
    if (isGcov())
    {
        PrintTestName( );

        if (isSim() && isGcov())
        {
            PinM pin1("P00");
            PinML pins = "PG_SLMS_TEST";

            isNan(0);
            stringVar("stringVar");
            boolVar("boolVar");
            intVar("intVar");

            isSim();
            isGcov();
            verboseLevel();
            isTester();
            isEUT();
            isHUT();
            isLearnMode();

            displayPins(pins);
            resourceName(pin1, ActiveSites.Begin().GetValue());

            checkEqual(pins, BoolM1D(pins.GetNumPins(), true), BoolM1D(pins.GetNumPins(), true));
            checkEqual(pins, 1, BoolM1D(pins.GetNumPins(), true));
            checkEqual(pin1, 1, BoolM(true));

            checkEqual(pins, UnsignedM1D(pins.GetNumPins(), 1), UnsignedM1D(pins.GetNumPins(), 1));
            checkEqual(pins, 1, UnsignedM1D(pins.GetNumPins(), 1));
            checkEqual(pins, 1, UnsignedM(1));

            checkEqual(pins, IntM1D(pins.GetNumPins(), 1), IntM1D(pins.GetNumPins(), 1));
            checkEqual(pins, 1, IntM1D(pins.GetNumPins(), 1));

            checkEqual(pins, IntM1D(pins.GetNumPins(), 1), IntM1D(pins.GetNumPins(), 1));
            checkEqual(pins, 1, IntM1D(pins.GetNumPins(), 1));
            checkEqual(pins, 1, IntM(1));

            checkClose(pins, FloatM1D(pins.GetNumPins(), 1.2345), FloatM1D(pins.GetNumPins(), 1.2345), FloatM1D(pins.GetNumPins(), 0.001));
            checkClose(pins, FloatM1D(pins.GetNumPins(), 1.2345), FloatM1D(pins.GetNumPins(), 1.2345), (double) 0.001);
            checkClose(pin1, FloatM(1.2345), FloatM(1.2345), (double) 0.001);
            checkClose(pins, (double) 1.2345, FloatM1D(pins.GetNumPins(), 1.2345), (double) 0.001);
            checkClose(pins, (double) 1.2345, FloatM(1.2345), (double) 0.001);
            checkClose(pin1, (double) 1.2345, FloatM(1.2345), (double) 0.001);

            checkClose(pins, FloatM2D(pins.GetNumPins(), 1, 2.3456), FloatM2D(pins.GetNumPins(), 1, 2.3456), FloatM2D(pins.GetNumPins(), 1, 0.001));
            checkClose(pins, FloatM1D(pins.GetNumPins(), 2.3456), FloatM2D(pins.GetNumPins(), 1, 2.3456), FloatM1D(pins.GetNumPins(), 0.001));
            checkClose(pins, FloatM2D(pins.GetNumPins(), 1, 2.3456), FloatM2D(pins.GetNumPins(), 1, 2.3456), (double) 0.001);
            checkClose(pins, (double) 2.3456, FloatM2D(pins.GetNumPins(), 1, 2.3456), (double) 0.001);

            checkRegister(pins, "BD_CSR", BD_CSR, 0xF0000000, 0, UnsignedM1D(pins.GetNumPins(), 0));
            checkRegister(pins, "BD_CSR", BD_CSR, 0xF0000000, 0, 0);
            regRead(pins, BD_CMD_STRT_ADR, BD_CMD_STRT_ADR_ADR, BD_CMD_STRT_ADR_ADR_OFFSET);
            regWrite(pins, BD_CMD_STRT_ADR, BD_CMD_STRT_ADR_ADR, BD_CMD_STRT_ADR_ADR_OFFSET, UnsignedM1D(pins.GetNumPins(), 0));
            regWrite(pins, BD_CMD_STRT_ADR, BD_CMD_STRT_ADR_ADR, BD_CMD_STRT_ADR_ADR_OFFSET, 0);

            checkEqual(pins, TMResultM1D(pins.GetNumPins(), TM_PASS), TMResultM1D(pins.GetNumPins(), TM_PASS));
            checkEqual(pins, TM_PASS, TMResultM1D(pins.GetNumPins(), TM_PASS));
            dump(pins, TMResultM1D(pins.GetNumPins(), TM_PASS));
            dump(pins, FloatM2D(pins.GetNumPins(), 1, 3.4567));
            dump(pins, FloatM1D(pins.GetNumPins(), 3.4567));
            dump(pins, IntM1D(pins.GetNumPins(), 0));
            dump(pins, UnsignedM1D(pins.GetNumPins(), 0));

            checkClose(FloatM(1.2345), FloatM(1.2345), FloatM(0.001));
            checkClose(double(1.2345), FloatM(1.2345), double(0.001));
            checkClose(double(1.2345), FloatS(1.2345), double(0.001));

            checkEqual(UnsignedM(0), UnsignedM(0));
            checkEqual((int) 0, UnsignedM(0));

            checkEqual(pins, VIForceTypeM1D(pins.GetNumPins(), VI_FORCE_V), VIForceTypeM1D(pins.GetNumPins(), VI_FORCE_V));
            checkEqual(pins, VI_FORCE_V, VIForceTypeM1D(pins.GetNumPins(), VI_FORCE_V));

            checkEqual(pins, VIConnectPathM1D(pins.GetNumPins(), VI_TO_DUT), VIConnectPathM1D(pins.GetNumPins(), VI_TO_DUT));
            checkEqual(pins, VI_TO_DUT, VIConnectPathM1D(pins.GetNumPins(), VI_TO_DUT));
            checkEqual(pin1, VI_TO_DUT, VIConnectPathM(VI_TO_DUT));

            checkEqual(pins, VISwitchModeM1D(pins.GetNumPins(), VI_SWITCH_AUTO), VISwitchModeM1D(pins.GetNumPins(), VI_SWITCH_AUTO));
            checkEqual(pins, VI_SWITCH_AUTO, VISwitchModeM1D(pins.GetNumPins(), VI_SWITCH_AUTO));
            checkEqual(pin1, VI_SWITCH_AUTO, VISwitchModeM(VI_SWITCH_AUTO));

            checkEqual(pins, VIGateStateM1D(pins.GetNumPins(), VI_GATE_ON), VIGateStateM1D(pins.GetNumPins(), VI_GATE_ON));
            checkEqual(pins, VI_GATE_ON, VIGateStateM1D(pins.GetNumPins(), VI_GATE_ON));
            checkEqual(pin1, VI_GATE_ON, VIGateStateM(VI_GATE_ON));

            checkEqual(pins, VIConnectModeM1D(pins.GetNumPins(), VI_MODE_LOCAL), VIConnectModeM1D(pins.GetNumPins(), VI_MODE_LOCAL));
            checkEqual(pins, VI_MODE_LOCAL, VIConnectModeM1D(pins.GetNumPins(), VI_MODE_LOCAL));
            checkEqual(pin1, VI_MODE_LOCAL, VIConnectModeM(VI_MODE_LOCAL));

            checkEqual(pins, VIConfigModeM1D(pins.GetNumPins(), VI_CONFIG_PULSED), VIConfigModeM1D(pins.GetNumPins(), VI_CONFIG_PULSED));
            checkEqual(pins, VI_CONFIG_PULSED, VIConfigModeM1D(pins.GetNumPins(), VI_CONFIG_PULSED));

            checkEqual(pins, VIAccuracyM1D(pins.GetNumPins(), VI_ACCURACY_HIGH), VIAccuracyM1D(pins.GetNumPins(), VI_ACCURACY_HIGH));
            checkEqual(pins, VI_ACCURACY_HIGH, VIAccuracyM1D(pins.GetNumPins(), VI_ACCURACY_HIGH));
            checkEqual(pin1, VI_ACCURACY_HIGH, VIAccuracyM(VI_ACCURACY_HIGH));

            checkEqual(pins, VIGateModeM1D(pins.GetNumPins(), VI_GATE_AUTO_OFF), VIGateModeM1D(pins.GetNumPins(), VI_GATE_AUTO_OFF));
            checkEqual(pins, VI_GATE_AUTO_OFF, VIGateModeM1D(pins.GetNumPins(), VI_GATE_AUTO_OFF));

            checkEqual(pins, ConnectStateM1D(pins.GetNumPins(), CONNECT_OFF), ConnectStateM1D(pins.GetNumPins(), CONNECT_OFF));
            checkEqual(pins, CONNECT_OFF, ConnectStateM1D(pins.GetNumPins(), CONNECT_OFF));

            checkEqual(pins, VICompensationTypeM1D(pins.GetNumPins(), VI_COMP_MIN_RISE_TIME), VICompensationTypeM1D(pins.GetNumPins(), VI_COMP_MIN_RISE_TIME));
            checkEqual(pins, VI_COMP_MIN_RISE_TIME, VICompensationTypeM1D(pins.GetNumPins(), VI_COMP_MIN_RISE_TIME));

            checkEqual(pins, VIFilterTypeM1D(pins.GetNumPins(), VI_FILTER_BYPASS), VIFilterTypeM1D(pins.GetNumPins(), VI_FILTER_BYPASS));
            checkEqual(pins, VI_FILTER_BYPASS, VIFilterTypeM1D(pins.GetNumPins(), VI_FILTER_BYPASS));
            checkEqual(pin1, VI_FILTER_BYPASS, VIFilterTypeM(VI_FILTER_BYPASS));

            checkEqual(MeasureMethodS(MEASURE_PARALLEL), MeasureMethodS(MEASURE_PARALLEL));
            checkEqual(MEASURE_PARALLEL, MeasureMethodS(MEASURE_PARALLEL));

            set<string> expectedSet = { "seq1" };
            checkEqual(expectedSet, StringS1D(1, "seq1"));
        }
    }
}

TEST(BusSequence)
{
    PrintTestName( );
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    PinML pins  = "PG_SLMS_TEST";
    PinML tdPin = "PG_SLMS_TD";

    StringS syncRefName("SyncRef1");
    PinML trigOut = "TrigOut1";
    StringS seq1("seq1");
    StringS seq2("seq2");
    StringS seq3("seq3");
    int numPins = pins.GetNumPins();
    int allSubSystems = 0x5555;

    ////////////////////////////////////////////////////////////////////////////
    //Define seq1 with 10 samples measurements with +ve            | 10 samples
    //Define seq2 with 100 samples measurements with -ve           | 100 samples
    //Define seq3 with 4k samples measurement
    {
        VERBOSE(VI.SetTimeout(0.5));
        VERBOSE(VI.Initialize(pins));
        VERBOSE(VI.DeleteAllSequences());
        VERBOSE(VI.SetInvalidMeasureValue(pins, NAN));

        VERBOSE(VI.DefineSequence(seq1, pins));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(0,   2 * 20e-6, 5e-3, true, 2)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(1.0, 3 * 20e-6, 5e-3, true, 3)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(2.0, 4 * 20e-6, 5e-3, true, 4)));
        VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(1.0, 1 * 20e-6, 5e-3, true, 1)));
        VERBOSE(VI.EndSequence(seq1));

        VERBOSE(VI.DefineSequence(seq2, pins));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet(0,    20 * 20e-6, UTL_VOID, true, 20)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet(-1.0, 30 * 20e-6, UTL_VOID, true, 30)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet(-2.0, 40 * 20e-6, UTL_VOID, true, 40)));
        VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet(-1.0, 10 * 20e-6, UTL_VOID, true, 10)));
        VERBOSE(VI.EndSequence(seq2));

        VERBOSE(VI.DefineSequence(seq3, pins));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(10, 1024 * 20e-6, UTL_VOID, false, 1024)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(20, 2048 * 20e-6, UTL_VOID, false, 0)));
        VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(10, 1024 * 20e-6, UTL_VOID, false, 0)));
        VERBOSE(VI.EndSequence(seq3));

    }

    ////////////////////////////////////////////////////////////////////////////
    // Test the following DIGITAL APIs to ensure they do not produce a run time fault as they are supported in Sequences
    ////////////////////////////////////////////////////////////////////////////
    // Connect
    dprintf("    Data Sequence for Connect/Disconnect\n");
    VI.Disconnect(pins);
    {
        SEQ.BeginRecording ("ConnectRec");
        {
            // Connect
            VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        }
        SEQ.EndRecording();
         // Verify they are still disconnect
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, 0);

        SEQ.Start("ConnectRec");
        CHECK_EQUAL(false, SEQ.Wait());
        // Verify pins are Connected
        if (!isSim()) VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        if (!isSim()) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);

        SEQ.BeginRecording ("DisconnectRec");
        {
            // Disconnect
            VERBOSE(VI.Disconnect (pins));
        }
        SEQ.EndRecording();
        // Verify pins are Connected
        if (!isSim()) VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        if (!isSim()) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);

        SEQ.Start("DisconnectRec");
        CHECK_EQUAL(false, SEQ.Wait());
        // Verify pins are disconnected
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        if (!isSim()) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }
    // ForceV to 0.0 to change rails
    VERBOSE(VI.ForceV(pins, 0.0));
    VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));

    VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.ForceV(pins, -3.0));
    VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
    VERBOSE_CHECK(checkClose(pins, -3.0, VI.GetForceV(pins), 1e-9));

    if (!isSim()) {
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
        CHECK_REGISTER(pins, BD_CSR, BD_CSR_DPOL, BD_CSR_DPOL_OFFSET, RAILS_NEGATIVE_POLARITY);
    }

    dprintf("    Data Sequence for StartSequence/StopSequence in trigger mode\n");
    {
        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        SEQ.BeginRecording("TriggerStartRec");
        {
            // Connect the trigger
            SYS.ConnectSyncRef(trigOut, syncRefName);
            VI.SetMeasureTriggerDelay(pins, 40e-9);
            VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, syncRefName);
            // Put forceV to 0 to change to +ve rail
            VERBOSE(VI.ForceV(pins, 0.0));
            VERBOSE(VI.SetRailsV(pins, 100.0, 0.0, VI_RAILS_POSITIVE));

            VERBOSE(VI.StartSequence(seq1, pins));

            // Generate the trigger
            SYS.GenerateTrigger(trigOut);
        }
        SEQ.EndRecording();
        if (!isSim()) {
            CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
            CHECK_REGISTER(pins, BD_CSR, BD_CSR_DPOL, BD_CSR_DPOL_OFFSET, RAILS_NEGATIVE_POLARITY);
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 0);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0);
        }

        SEQ.Start("TriggerStartRec");
        CHECK_EQUAL(false, SEQ.Wait());
        if (!isSim()) {
            CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
            CHECK_REGISTER(pins, BD_CSR, BD_CSR_DPOL, BD_CSR_DPOL_OFFSET, RAILS_POSITIVE_POLARITY);
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 0);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 2);  // 40e-9/20e-9 = 2
        }
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        ResultSim sim(seq1, pins);
        UnsignedM1D cntResultsM1D;
        sim.mCount = 10;
        VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));
        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 10;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));
        BREAKPOINT("AfterTest", 1);

        SEQ.BeginRecording("TriggerStopRec");
        {
            // Disconnect the trigger
            VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
            SYS.DisconnectSyncRef(trigOut);
            VI.Disconnect(pins);
        }
        SEQ.EndRecording();
        // still connect
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START)));

        SEQ.Start("TriggerStopRec");
        CHECK_EQUAL(false, SEQ.Wait());
        // must be disconnected by now
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START)));

        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        SEQ.BeginRecording("RecordStartStopSeq");
        {
            VERBOSE(VI.StartSequence(seq3, pins));
            VERBOSE(VI.StopSequence(pins));
        }
        SEQ.EndRecording();
        BREAKPOINT("AfterTest", 1);

        // Not running the sequence seq3 yet, the result still of seq1: 10 samples
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));
        VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));

        SEQ.Start("RecordStartStopSeq");
        CHECK_EQUAL(false, SEQ.Wait());
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
        BREAKPOINT("AfterTest", 1);

        ResultSim sim3(seq3, pins);
        UnsignedM1D measureCnt(pins.GetNumPins(), 4096);
        VI.ReadMeasureCount(pins, measureCnt, sim3.mCount);
        CHECK(measureCnt <= sim3.mCount);
        UnsignedM1D wfCount;
        VI.ReadMeasureWaveformCount(pins, wfCount, sim3.mWaveformCount);
        CHECK(wfCount <= sim3.mWaveformCount);
        VERBOSE(VI.Disconnect(pins));
        BREAKPOINT("AfterTest", 1);
    }

    dprintf("    Data Sequence for StartSequence of a positive polarity in cpu mode\n");
    {
        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        if (!isSim()) {
            CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
            CHECK_REGISTER(pins, BD_CSR, BD_CSR_DPOL, BD_CSR_DPOL_OFFSET, RAILS_POSITIVE_POLARITY);
        }

        SEQ.BeginRecording("CpuStartRec");
        {
            // Put forceV to 0 to change to +ve rail
            VERBOSE(VI.ForceV(pins, 0.0));
            VERBOSE(VI.SetRailsV(pins, 0.0, -100.0));
        
            VERBOSE(VI.StartSequence(seq2, pins));
        }
        SEQ.EndRecording();

        if (!isSim()) {
            CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
            CHECK_REGISTER(pins, BD_CSR, BD_CSR_DPOL, BD_CSR_DPOL_OFFSET, RAILS_POSITIVE_POLARITY);
        }

        SEQ.Start("CpuStartRec");
        CHECK_EQUAL(false, SEQ.Wait());
        if (!isSim()) {
            CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
            CHECK_REGISTER(pins, BD_CSR, BD_CSR_DPOL, BD_CSR_DPOL_OFFSET, RAILS_NEGATIVE_POLARITY);
        }

        BREAKPOINT("AfterTest", 1);
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        ResultSim sim(seq2, pins);
        UnsignedM1D cntResultsM1D;
        sim.mCount = 100;
        VI.ReadMeasureCount(pins, cntResultsM1D, sim.mCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mCount, cntResultsM1D));

        UnsignedM1D wfCntResultsM1D;
        sim.mWaveformCount = 100;
        VI.ReadMeasureWaveformCount(pins, wfCntResultsM1D, sim.mWaveformCount);
        VERBOSE_CHECK(checkEqual(pins, sim.mWaveformCount, wfCntResultsM1D));
        VERBOSE(VI.Disconnect(pins));
        BREAKPOINT("AfterTest", 1);

    }

    VERBOSE(VI.DeleteAllSequences());
    BREAKPOINT("AfterTest", 1);

    ////////////////////////////////////////////////////////////////////////////
    // Data Sequence for Force, ForceV, StartMeasure, SetMeasureSamples
    dprintf("    Data Sequence for Force, ForceV, StartMeasure, SetMeasureSamples\n");
    {
        double numSamples = 5;
        VERBOSE(VI.SetMeasureSamples(pins,numSamples));
        VERBOSE(VI.SetMeasureDelay(pins, 20e-6));
        BREAKPOINT("AfterTest", 1);

        double preForce = -5.0;
        FloatM1D average;
        FloatM2D samples;
        FloatM1D simAverage= calculateAverage(pins, preForce);
        FloatM2D simSamples= calculateSamples(pins,  numSamples, preForce);
        FloatM1D averageError = calculateAverageError(pins, simAverage);
        FloatM2D samplesError = calculateSamplesError(pins, simSamples);

        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.SetMeasureSamples(pins,numSamples));
        VERBOSE(VI.SetMeasureDelay(pins, 35e-6));
        VERBOSE(VI.ForceV(pins, preForce));
        TIME.Wait(100e-6); // Wait for FV to settle
        BREAKPOINT("AfterTest", 1);

        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
        VERBOSE_CHECK(checkClose(pins, preForce, VI.GetForceV(pins), 1e-9));
        VERBOSE(VI.MeasureIAverage(pins, average, simAverage));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
        VERBOSE_CHECK(checkClose(pins, simAverage,average, averageError));
        VERBOSE(VI.MeasureISamples(pins, samples, simSamples));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
        VERBOSE_CHECK(checkClose(pins, simSamples,samples, samplesError));
        VERBOSE(VI.SetTimeout(0.5));
        BREAKPOINT("AfterTest", 1);
        
       
        // Change force
        double postForce = 4.0;
        SEQ.BeginRecording("RecordForceV");
        {
            // ForceV to 0.0 to change rails
            VERBOSE(VI.ForceV(pins, 0.0));
            VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));
         
            for (int fv = 0; fv < 5; fv++)
            {
                VERBOSE(VI.ForceV(pins, fv));
                VERBOSE(VI.Wait(pins));
                SEQ.Wait(100e-3);
            }
        }
        SEQ.EndRecording();
        BREAKPOINT("AfterTest", 1);

        // Not run the sequence yet, should be -5V, all measurements should be the same
        VERBOSE_CHECK(checkClose(pins, preForce, VI.GetForceV(pins), 1e-9));
        VERBOSE(VI.MeasureIAverage(pins, average, simAverage));
        VERBOSE_CHECK(checkClose(pins, simAverage,average, averageError));
        VERBOSE(VI.MeasureISamples(pins, samples, simSamples));
        VERBOSE_CHECK(checkClose(pins, simSamples,samples, samplesError));
        if (!isSim()) {
            CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
            CHECK_REGISTER(pins, BD_CSR, BD_CSR_DPOL, BD_CSR_DPOL_OFFSET, RAILS_NEGATIVE_POLARITY);
        }

        SEQ.Start("RecordForceV");
        CHECK_EQUAL(false, SEQ.Wait());
        TIME.Wait(50e-6); // Wait for FV to settle
        BREAKPOINT("AfterTest", 1);

        // just execute the sequence, should be postForce = 4V, measurement should be new postMeasurement
        FloatM1D postSimAverage= calculateAverage(pins, postForce);
        FloatM2D postSimSamples= calculateSamples(pins,  numSamples, postForce);
        FloatM1D postAverageError = calculateAverageError(pins, postSimAverage);
        FloatM2D postSamplesError = calculateSamplesError(pins, postSimSamples);
        VERBOSE_CHECK(checkClose(pins, postForce, VI.GetForceV(pins), 1e-9));

        VERBOSE(VI.MeasureIAverage(pins, average, postSimAverage));
        VERBOSE_CHECK(checkClose(pins, postSimAverage,average, postAverageError));
        VERBOSE(VI.MeasureISamples(pins, samples, postSimSamples));
        VERBOSE_CHECK(checkClose(pins, postSimSamples,samples, postSamplesError));
        if (!isSim()) {
            CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
            CHECK_REGISTER(pins, BD_CSR, BD_CSR_DPOL, BD_CSR_DPOL_OFFSET, RAILS_POSITIVE_POLARITY);
        }

        int newPostForce = -3.0;
        SEQ.BeginRecording("RecordSetupMeasure");
        {
            VERBOSE(VI.SetMeasureSamples(pins,numSamples));
            // ForceV to 0.0 to change rails
            VERBOSE(VI.ForceV(pins, 0.0));
            VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));
             
            VERBOSE(VI.Force(pins, VI_FORCE_V, newPostForce, 100, 12));
            VERBOSE(VI.Wait(pins));
        }
        SEQ.EndRecording();

        // just record not execute yet the sequence, should be postForce = 4V, measurement should be still postMeasurement
        VERBOSE_CHECK(checkClose(pins, postForce, VI.GetForceV(pins), 1e-9));
        VERBOSE(VI.MeasureIAverage(pins, average, postSimAverage));
        VERBOSE_CHECK(checkClose(pins, postSimAverage,average, postAverageError));
        VERBOSE(VI.MeasureISamples(pins, samples, postSimSamples));
        VERBOSE_CHECK(checkClose(pins, postSimSamples,samples, postSamplesError));
        if (!isSim()) {
            CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
            CHECK_REGISTER(pins, BD_CSR, BD_CSR_DPOL, BD_CSR_DPOL_OFFSET, RAILS_POSITIVE_POLARITY);
        }

        SEQ.Start("RecordSetupMeasure");
        CHECK_EQUAL(false, SEQ.Wait());
        VERBOSE_CHECK(checkClose(pins, newPostForce, VI.GetForceV(pins), 1e-9));
        if (!isSim()) {
            CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
            CHECK_REGISTER(pins, BD_CSR, BD_CSR_DPOL, BD_CSR_DPOL_OFFSET, RAILS_NEGATIVE_POLARITY);
        }

        SEQ.BeginRecording("RecMeasure");
            VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES ));
        SEQ.EndRecording();

        SEQ.Start("RecMeasure");
        CHECK_EQUAL(false, SEQ.Wait());
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

        // just execute, new values should be reflected
        FloatM1D newPostSimAverage= calculateAverage(pins, newPostForce);
        FloatM2D newPostSimSamples= calculateSamples(pins,  numSamples, newPostForce);
        FloatM1D newPostAverageError = calculateAverageError(pins, newPostSimAverage);
        FloatM2D newPostSamplesError = calculateSamplesError(pins, newPostSimSamples);
        VERBOSE(VI.ReadMeasureAverage(pins, average, newPostSimAverage));
        VERBOSE(VI.ReadMeasureSamples(pins, samples, newPostSimSamples));
        VERBOSE_CHECK(checkClose(pins, newPostSimSamples, samples, newPostSamplesError));
        VERBOSE_CHECK(checkClose(pins, newPostSimAverage, average, newPostAverageError));
        VERBOSE_CHECK(checkClose(pins, newPostForce, VI.GetForceV(pins), 1e-9));
        if (!isSim()) {
            CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
            CHECK_REGISTER(pins, BD_CSR, BD_CSR_DPOL, BD_CSR_DPOL_OFFSET, RAILS_NEGATIVE_POLARITY);
        }
        // ForceV to 0.0 to change rails
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));
        VERBOSE(VI.Disconnect(pins));
    }

    ////////////////////////////////////////////////////////////////////////////
    // data sequence for Transient Detect
    dprintf("    Data Sequence for Transient Detect\n");
    {
        double force = 4.0;
        double forceHi = 8.0;
        double forceLo = 0.0;
        double hiLimit = 6.0;
        double loLimit = 2.0;

        VERBOSE(VI.Connect (tdPin, VI_TO_DUT, VI_MODE_LOCAL));
        // Disable the Alarms and set the FV to 4V
        VERBOSE(VI.DisableTransientDetect(tdPin));
        VERBOSE(VI.ForceV(tdPin, force));
        TIME.Wait(50e-6); // Wait for FV to settle

        // Check alarm are not set (Try1)
        VERBOSE_CHECK(checkEqual(tdPin, 0, VI.ReadAlarms(tdPin)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set
        VERBOSE_CHECK(checkEqual(tdPin, 0, VI.ReadAlarms(tdPin)));

        SEQ.BeginRecording("RecordTransientDetect");
        {
            // Set the TD HIGH 6V, Enabled (by default), No alarm expected
            VERBOSE(VI.SetTransientLimits(tdPin, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, hiLimit, loLimit));
        }
        SEQ.EndRecording();

        // Create the ALARM condition by changing FV to 8V (beyond the TD HIGH of 6V)
        VERBOSE(VI.ForceV(tdPin, forceHi));
        TIME.Wait(50e-6); // Wait for FV to settle

        // Check alarm, NONE since TD is disable
        VERBOSE_CHECK(checkEqual(tdPin, 0, VI.ReadAlarms(tdPin)));
        // Check alarm are not set (Try2)
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is set
        VERBOSE_CHECK(checkEqual(tdPin, 0, VI.ReadAlarms(tdPin)));

        // execute the data sequence
        SEQ.Start("RecordTransientDetect");
        CHECK_EQUAL(false, SEQ.Wait());
        TIME.Wait(50e-6); // Wait for setup settle

        if (!isSim())  VERBOSE_CHECK(checkEqual(tdPin, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(tdPin, VI_ALARM_NONE)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared
        if (!isSim())  VERBOSE_CHECK(checkEqual(tdPin, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(tdPin)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(tdPin, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(tdPin)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared

        SEQ.BeginRecording("RecordDisableTransientDetect");
        {
            VERBOSE(VI.DisableTransientDetect(tdPin));
        }
        SEQ.EndRecording();

        // Not disable yet, alarm still on high
        if (!isSim())  VERBOSE_CHECK(checkEqual(tdPin, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(tdPin)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared

        SEQ.Start("RecordDisableTransientDetect");
        CHECK_EQUAL(false, SEQ.Wait());

        // Alarm should be off now as it already disable
        VERBOSE_CHECK(checkEqual(tdPin, 0, VI.ReadAlarms(tdPin)));

        SEQ.BeginRecording("RecordEnableTransientDetect");
        {
            VERBOSE(VI.EnableTransientDetect(tdPin));
        }
        SEQ.EndRecording();

        // Alarm should be off now as it is still disable
        VERBOSE_CHECK(checkEqual(tdPin, 0, VI.ReadAlarms(tdPin)));

        SEQ.Start("RecordEnableTransientDetect");
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        CHECK_EQUAL(false, SEQ.Wait());
        
        // Alarm is hi again
        if (!isSim())  VERBOSE_CHECK(checkEqual(tdPin, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(tdPin)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting set again
        if (!isSim())  VERBOSE_CHECK(checkEqual(tdPin, VI_ALARM_TRANSIENT_HIGHLIMIT, VI.ReadAlarms(tdPin)));
        TIME.Wait(50e-6); // Wait for another try of see if whether alarm is getting is not getting cleared

        VERBOSE(VI.DisableTransientDetect(tdPin));
        TIME.Wait(50e-6); // Wait for another try to ensure alarm is not getting set because its been disabled
        VERBOSE_CHECK(checkEqual(tdPin, 0, VI.ReadAlarms(tdPin)));

        // Back to default forceV to 0V, no transient detect enable, there should be no alarm
        VERBOSE(VI.ForceV(tdPin, force));
        TIME.Wait(50e-6); // Wait for FV to settle
        VERBOSE_CHECK(checkEqual(tdPin, 0, VI.ReadAlarms(tdPin)));
    }
    SEQ.DeleteAll();
    VERBOSE(VI.Force(pins, VI_FORCE_V, 0, 100, 12));
    VERBOSE(VI.Disconnect(pins));

}

//////////////////////////////////////////////////////////////////////
//
#if 0
TEST(Scratch)
{
    PrintTestName( );
    PinML pins = "PG_SLMS_TEST";
    int numPins = pins.GetNumPins();

    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    VI.Initialize(pins); TIME.WaitForAllDelays();
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

    for (int i = 0; i < 101; i++)
    {
        VI.ForceV(pins, FloatM(3.0 * ((i % 2) * 2 - 1)));
    }

    VI.Disconnect(pins);
    RunTime.SetActiveSites(savedSites);
}
#endif
