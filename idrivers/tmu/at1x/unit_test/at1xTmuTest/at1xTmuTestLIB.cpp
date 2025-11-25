//-----------------------------------------------------------------------------
// This unit tests all the functionality of the AT1x tmu driver.
//-----------------------------------------------------------------------------
#include <math.h>
#include <sys/utsname.h>

#include <RunTimeData.hxx>
#include <Unison.h>
#include <UTLDigitalSupport.h>
#include "include/user/UnisonVars.h"
#include "include/dev/PinSupport.h"
#include "include/user/UnisonInclude.h"
#include <TestProg.hxx>
#include <PatSetup.hxx>
#include <EVO_SyncReference.hxx>
#include <unit_test/LtxUtso.h>

#include <testerbus/manager/TesterBusIf.h>
#include <testerbus/manager/ThreadInfo.h>
#include <testerbus/hwaccess/HWContext.h>
#include <testerbus/resource/ResourceManager.h>
#include <testerbus/resource/ResourceItem.h>
#include <testerbus/resource/SitelessHwResource.h>
#include <XDB/Phoenix/derived/registers/PHX_AT1x.h>

#include <support_lib/at1x/include/at1xUnitTestDebug.h>

#if 0  //1 for formatting purposes
#undef VERBOSE_CHECK_CLOSE
#define VERBOSE_CHECK_CLOSE
#undef VERBOSE_CHECK
#define VERBOSE_CHECK
#endif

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

#define CHECK_MEASURE_AVERAGE   boolVar("CHECK_MEASURE_AVERAGE")
#define CHECK_MEASURE_SAMPLES   boolVar("CHECK_MEASURE_SAMPLES")
#define CHECK_RISE_TIME         boolVar("CHECK_RISE_TIME")
#define CHECK_FALL_TIME         boolVar("CHECK_FALL_TIME")
#define CHECK_PULSE_WIDTH       boolVar("CHECK_PULSE_WIDTH")
#define CHECK_DUTY_CYCLE        boolVar("CHECK_DUTY_CYCLE")
#define CHECK_DELAY             boolVar("CHECK_DELAY")
#define CHECK_PROP_DELAY        ( boolVar("CHECK_DELAY") and isSim())
#define CHECK_WAVEFORM_SAMPLES  boolVar("CHECK_WAVEFORM_SAMPLES")
#define CHECK_TREF_SAMPLES      boolVar("CHECK_TREF_SAMPLES")
#define CHECK_SEARCH_RESULTS    boolVar("CHECK_SEARCH_RESULTS")
#define DO_SELF_CALIBRATION     boolVar("DO_SELF_CALIBRATION")

namespace
{
#undef  PrintTestName
#define PrintTestName(var); \
    PrologueEpilogue prologueEpilogue(__FILE__, __LINE__, __CLASS_NAME__, var); \
    if (!prologueEpilogue.mEnabled) return;

#define  decodeADC(reg_value, mask, offset, adc_lsb) (((signed int) ((uint32_t)reg_value * ((0x100000000LL >> offset) / ((mask >> offset) + 1))) / ((0x100000000LL >> offset) / ((mask >> offset) + 1)) >> offset) * adc_lsb)

bool loadBoardTest = false;
bool connectivityTest = true;  // The test that detects connectivity issues is optional, so assume that it passes

UnsignedM2D offset;            // saved WF_VCAL_OFFSET
UnsignedM2D gain;              // saved WF_VCAL_GAIN

double maxError = 0.35;  //35% (GX drives pins not the same way as DPIN does). For DPIN 20% is good. 10% may work as well.

UnsignedM2D vector2UnsignedM2D(PinML pins, vector<int> samples);

////////////////////////////////////////////////////////////////////////////////
// Calculates per pin average of FloatM2D variable.
FloatM1D avg(PinML pins, FloatM2D samples)
{
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = samples.GetSize(1);
    FloatM1D result(numPins, 0);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        SITE siteNo = *siteItr;
        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            double sum = 0;
            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                sum += samples[siteNo][pinNo][sampleNo];
            }

            result[siteNo][pinNo] = sum / numSamples;
        }
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
// Loads Waveform (vector<double> samples) into WF_SAMP_MEM.
void loadWaveform(PinML pins, vector<double> samples, int numPeriods = 1)
{
    uint32_t numSamples = samples.size();
    uint32_t numPins = pins.GetNumPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    vector<uint32_t> waveformSamples;

    waveformSamples.resize(numSamples);

    for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
    {
        waveformSamples[sampleNo] = (((uint32_t) round(samples[sampleNo] / WF_SAMP_MEM_VAL_LSB)) << WF_SAMP_MEM_VAL_OFFSET) & WF_SAMP_MEM_VAL;
    }

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        SITE siteNo = *siteItr;

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& srec = ipins.GetPinRec(siteNo, pinNo);
            ArrayOfInt dmaBuffer((int*) waveformSamples.data(), numSamples, false);
            if (srec.Valid())
            {
                reg.setRegisterBus(srec.GetTesterBusResourceItem().getRegisterBus());
                reg.write(WF_SAMP_MEM_P, 0);
                reg.setResource(srec.GetTesterBusResourceItem());
                for (int periodNo = 0; periodNo < numPeriods; periodNo++)
                {
                    reg.dmaWrite(WF_SAMP_MEM, dmaBuffer);
                }
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Kinda "replica" of firmware post process engine. On simulator,
// it calculates and loads into memory results. On tester, depending on CHECK_SEARCH_RESULTS variable,
// it verifies real search results against calculated ones.
bool calculateAndCheckSearchResults(PinML pins)
{
    bool result = true;
    if (isSim() | CHECK_SEARCH_RESULTS)
    {
        uint32_t numPins = pins.GetNumPins();
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE siteNo = *siteItr;

            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
                const utl_PinSRec& srec = ipins.GetPinRec(siteNo, pinNo);

                // retrieving parameters used in waveform post processing
                reg.setResource(srec.GetTesterBusResourceItem());
                uint32_t numSamplesToPostProcess = (reg.read(WF_POST_PROC_SAMP_SZ) & WF_POST_PROC_SAMP_SZ_VAL) >> WF_POST_PROC_SAMP_SZ_VAL_OFFSET;
                uint32_t numSamplesToDetect = (reg.read(WF_LEVEL_DETECT_SAMP_SZ) & WF_LEVEL_DETECT_SAMP_SZ_VAL) >> WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET;
                uint32_t numSamplesToSkip = (reg.read(WF_SAMP_SKIP_SZ) & WF_SAMP_SKIP_SZ_VAL) >> WF_SAMP_SKIP_SZ_VAL_OFFSET;
                uint32_t eqSampling = (reg.read(WF_CSR) & WF_CSR_EQ_TIME_SAMPLING) >> WF_CSR_EQ_TIME_SAMPLING_OFFSET;
                uint32_t numSamples = (reg.read(WF_SAMP_SZ) & WF_SAMP_SZ_VAL) >> WF_SAMP_SZ_VAL_OFFSET;
                uint32_t isEnabled  =  (reg.read(WF_PINS) & WF_PINS_ENABLE) >> WF_PINS_ENABLE_OFFSET;

                if (!isEnabled)  continue;

                if (eqSampling) numSamples *= 20;

                // retrieving captured/loaded waveform
                vector<int> waveformSamples(numSamples, 0);
                ArrayOfInt dmaBuffer((int*) waveformSamples.data(), waveformSamples.size(), false);
                reg.setRegisterBus(srec.GetTesterBusResourceItem().getRegisterBus());
                reg.write(WF_SAMP_MEM_P, 0);
                reg.setResource(srec.GetTesterBusResourceItem());
                reg.dmaRead(WF_SAMP_MEM, dmaBuffer);

                vector<int> calculatedSearchResults(192, 0);

                int32_t rawLevel = 0;
                reg.setResource(srec.GetTesterBusResourceItem());

                for (int levelNo = 0; levelNo < 6; levelNo++)
                {
                    // retrieving parameters used in waveform post processing
                    switch (levelNo)
                    {
                        case 0:
                            rawLevel = (reg.read(WF_RISE_LEVEL_LOW) & WF_RISE_LEVEL_LOW_VAL) >> WF_RISE_LEVEL_LOW_VAL_OFFSET;
                            break;
                        case 1:
                            rawLevel = (reg.read(WF_RISE_LEVEL_MID) & WF_RISE_LEVEL_MID_VAL) >> WF_RISE_LEVEL_MID_VAL_OFFSET;
                            break;
                        case 2:
                            rawLevel = (reg.read(WF_RISE_LEVEL_HIGH) & WF_RISE_LEVEL_HIGH_VAL) >> WF_RISE_LEVEL_HIGH_VAL_OFFSET;
                            break;

                        case 3:
                            rawLevel = (reg.read(WF_FALL_LEVEL_LOW) & WF_FALL_LEVEL_LOW_VAL) >> WF_FALL_LEVEL_LOW_VAL_OFFSET;
                            break;
                        case 4:
                            rawLevel = (reg.read(WF_FALL_LEVEL_MID) & WF_FALL_LEVEL_MID_VAL) >> WF_FALL_LEVEL_MID_VAL_OFFSET;
                            break;
                        case 5:
                            rawLevel = (reg.read(WF_FALL_LEVEL_HIGH) & WF_FALL_LEVEL_HIGH_VAL) >> WF_FALL_LEVEL_HIGH_VAL_OFFSET;
                            break;
                    }

                    int32_t level = rawLevel << 17 >> 17;  // Extension of sign bit

                    ///////////////////////////////////////////////////////////
                    // post processing
                    uint32_t stateNo = 0;
                    uint32_t levelAfter = 0;
                    uint32_t levelBefore = 0;
                    uint32_t edgeNo = 0;

                    for (uint32_t sampleNo = 0; sampleNo < numSamplesToPostProcess; sampleNo++)
                    {
                        int sample = (int) waveformSamples[sampleNo % numSamples] << 17 >> 17;  // Extension of sign bit

                        if (stateNo < numSamplesToDetect)
                        {
                            if (levelNo < 3)  // all levels on rising edge
                            {
                                if (sample < level)
                                {
                                    stateNo++;
                                    levelBefore = waveformSamples[sampleNo % numSamples];
                                }
                            }
                            else  // all levels on falling edge
                            {
                                if (sample > level)
                                {
                                    stateNo++;
                                    levelBefore = waveformSamples[sampleNo % numSamples];
                                }
                            }
                        }
                        else
                        {
                            if (levelNo < 3)  // all levels on rising edge
                            {
                                if (sample >= level)
                                {
                                    levelAfter = waveformSamples[sampleNo % numSamples];
                                    calculatedSearchResults[levelNo * 32 + edgeNo * 2 + 0] = (eqSampling << 24) | (numSamplesToSkip << 16) | 0x8000 | sampleNo;
                                    calculatedSearchResults[levelNo * 32 + edgeNo * 2 + 1] = (levelAfter << 16) | levelBefore;
                                    edgeNo += 1;
                                    stateNo = 0;
                                }
                                else
                                {
                                    levelBefore = waveformSamples[sampleNo % numSamples];
                                }
                            }
                            else  // all levels on falling edge
                            {
                                if (sample <= level)
                                {
                                    levelAfter = waveformSamples[sampleNo % numSamples];
                                    calculatedSearchResults[levelNo * 32 + edgeNo * 2 + 0] = (eqSampling << 24) | (numSamplesToSkip << 16) | 0x8000 | sampleNo;
                                    calculatedSearchResults[levelNo * 32 + edgeNo * 2 + 1] = (levelAfter << 16) | levelBefore;
                                    edgeNo += 1;
                                    stateNo = 0;
                                }
                                else
                                {
                                    levelBefore = waveformSamples[sampleNo % numSamples];
                                }
                            }
                        }
                    }
                }

                ///////////////////////////////////////////////////////////////
                if (isSim())  // Loading search results into fpga (happens only on simulator)
                {
                    ArrayOfInt dmaBuffer((int*) calculatedSearchResults.data(), calculatedSearchResults.size(), false);
                    reg.setRegisterBus(srec.GetTesterBusResourceItem().getRegisterBus());
                    reg.write(WF_POST_PROC_SRCH_RES_P, 0);
                    reg.setResource(srec.GetTesterBusResourceItem());
                    reg.dmaWrite(WF_POST_PROC_SRCH_RES, dmaBuffer);
                }

                else if (CHECK_SEARCH_RESULTS)   // Verifying search results (happens only on tester)
                {
                    vector<int> actualSearchResults(192, 0);
                    ArrayOfInt dmaBuffer((int*) actualSearchResults.data(), actualSearchResults.size(), false);
                    reg.setRegisterBus(srec.GetTesterBusResourceItem().getRegisterBus());
                    reg.write(WF_POST_PROC_SRCH_RES_P, 0);
                    reg.setResource(srec.GetTesterBusResourceItem());
                    reg.dmaRead(WF_POST_PROC_SRCH_RES, dmaBuffer);

                    result &= checkEqual(pins, vector2UnsignedM2D(pins, calculatedSearchResults), vector2UnsignedM2D(pins, actualSearchResults));
                }
            }
        }
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
// Generates Triangular Waveform (vector<double>)
vector<double> triangularWaveform(double minValue, double maxValue, uint32_t numSamples, int phase = 0)
{
    vector<double> samples;
    double incValue = (maxValue - minValue) / numSamples * 2;

    samples.resize(numSamples);
    for (uint32_t sampleNo = 0; sampleNo < numSamples / 2; sampleNo++)
    {
        samples[(sampleNo + phase) % numSamples] = minValue + incValue * sampleNo;
    }

    for (uint32_t sampleNo = numSamples / 2; sampleNo < numSamples; sampleNo++)
    {
        samples[(sampleNo + phase) % numSamples] = maxValue - incValue * (sampleNo - numSamples / 2);
    }

    return samples;
}

////////////////////////////////////////////////////////////////////////////////
// converts vector<double> to FloatM2D
FloatM2D vector2M2D(PinML pins, vector<double> samples)
{
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = samples.size();
    FloatM2D result(numPins, numSamples);

    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
    {
        SITE siteNo = *siteItr;
        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                result[siteNo][pinNo][sampleNo] = samples[sampleNo];
            }

        }
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
// converts vector<double> to FloatM2D
FloatM2D vector2M2D(PinML pins, vector<int> samples)
{
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = samples.size();
    FloatM2D result(numPins, numSamples);

    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
    {
        SITE siteNo = *siteItr;
        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                result[siteNo][pinNo][sampleNo] = samples[sampleNo];
            }

        }
    }
    return result;
}
////////////////////////////////////////////////////////////////////////////////
// converts vector<int> to UnsignedM2D
UnsignedM2D vector2UnsignedM2D(PinML pins, vector<int> samples)
{
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = samples.size();
    UnsignedM2D result(numPins, numSamples);

    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
    {
        SITE siteNo = *siteItr;
        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                result[siteNo][pinNo][sampleNo] = samples[sampleNo];
            }

        }
    }
    return result;
}
#if 0 //for future enhancements
////////////////////////////////////////////////////////////////////////////////
// loads riseTime and fallTime values into WF_TREF_L2H_RESULT and WF_TREF_H2L_RESULT registers
void loadTrefResults(utl_IPinML pins, FloatM1D riseTime, FloatM1D fallTime, FloatM1D rate)
{
    uint32_t numPins = pins.GetNumPins();
    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        SITE siteNo = *siteItr;

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& srec = pins.GetPinRec(siteNo, pinNo);
            if (srec.Valid())
            {
                reg.setResource(srec.GetTesterBusResourceItem());
                ////////////////////////////////////////////////////////////////
                // Tref rise time WF_TREF_L2H_RESULT
                {
                    uint32_t regVal = WF_TREF_L2H_RESULT_VALID_WE | WF_TREF_L2H_RESULT_VAL_WE | WF_TREF_L2H_RESULT_EQ_TIME_SAMPLING_WE;

                    if (!isNan(riseTime[siteNo][pinNo]))
                    {
                        regVal |= WF_TREF_L2H_RESULT_VALID;
                    }
                    if (rate[siteNo][pinNo] < 2e-9)
                    {
                        regVal |= WF_TREF_L2H_RESULT_EQ_TIME_SAMPLING;
                        regVal |= ((uint32_t) round(riseTime[siteNo][pinNo] / 1e-9) << WF_TREF_L2H_RESULT_VAL_OFFSET) & WF_TREF_L2H_RESULT_VAL;
                    }
                    else
                    {
                        regVal |= ((uint32_t) round(riseTime[siteNo][pinNo] / 20e-9) << WF_TREF_L2H_RESULT_VAL_OFFSET) & WF_TREF_L2H_RESULT_VAL;
                    }

                    reg.write(WF_TREF_L2H_RESULT, regVal);
                }

                ////////////////////////////////////////////////////////////////
                // Tref fall time WF_TREF_H2L_RESULT
                {
                    uint32_t regVal = WF_TREF_L2H_RESULT_VALID_WE | WF_TREF_L2H_RESULT_VAL_WE | WF_TREF_L2H_RESULT_EQ_TIME_SAMPLING_WE;

                    if (!isNan(fallTime[siteNo][pinNo]))
                    {
                        regVal |= WF_TREF_L2H_RESULT_VALID;
                    }
                    if (rate[siteNo][pinNo] < 2e-9)
                    {
                        regVal |= WF_TREF_L2H_RESULT_EQ_TIME_SAMPLING;
                        regVal |= ((uint32_t) round(riseTime[siteNo][pinNo] / 1e-9) << WF_TREF_L2H_RESULT_VAL_OFFSET) & WF_TREF_L2H_RESULT_VAL;
                    }
                    else
                    {
                        regVal |= ((uint32_t) round(riseTime[siteNo][pinNo] / 20e-9) << WF_TREF_L2H_RESULT_VAL_OFFSET) & WF_TREF_L2H_RESULT_VAL;
                    }
                    reg.write(WF_TREF_H2L_RESULT, regVal);
                }
            }
        }
    }
}

void loadTrefResults(PinML pins, FloatM1D riseTime, FloatM1D fallTime, FloatM1D rate)
{
    loadTrefResults(UTL_GetInternalPinML(pins), riseTime, fallTime, rate);
}


////////////////////////////////////////////////////////////////////////////////
void loadTrefResults(PinML pins, double riseTime, double fallTime, double rate)
{
    uint32_t numPins = pins.GetNumPins();
    loadTrefResults(pins, FloatM1D(numPins, riseTime), FloatM1D(numPins, fallTime), FloatM1D(numPins, rate));
}
#endif
////////////////////////////////////////////////////////////////////////////////
// loads Tref Waveform
void loadTrefWaveform(utl_IPinML pins, vector<int> x, double rate)
{

    ////////////////////////////////////////////////////////////////////////////
    uint32_t numSamples = x.size();
    vector<int> samples;

    int mode = int(round(rate / 1e-9)) / 20;
    int numWords = 0;
    switch (mode)
    {
        case 0:
            numWords = numSamples / 140;
            samples.resize(10 * numWords);
            for (int sweepNo = 0; sweepNo < 10; sweepNo++)
            {
                for (int wordNo = 0; wordNo < numWords; wordNo++)
                {
                    int temp = 0;
                    for (int bitNo = 0; bitNo < 14; bitNo++)
                    {
                        temp |= x[(10 * (bitNo + wordNo * 14) + 7 * sweepNo) % (140 * numWords)] << bitNo;
                    }
                    samples[sweepNo * numWords + wordNo] = temp;
                }
            }
            break;

        case 1:
            samples.resize(numSamples / 14);
            fill(samples.begin(), samples.end(), 0);
            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                samples[sampleNo / 14] |= x[sampleNo] << (sampleNo % 14);
            }
            break;

        default:
            samples.resize(numSamples);
            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                samples[sampleNo] = x[sampleNo] * 0x3FFF;
            }
    }

    ////////////////////////////////////////////////////////////////////////////
    uint32_t numPins = pins.GetNumPins();
    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    set<pair<int, int> > keys;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        SITE siteNo = *siteItr;

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& srec = pins.GetPinRec(siteNo, pinNo);

            pair<int, int> key(srec.GetBoardSlot(), srec.GetBoardChannel() / 8);

            if (keys.find(key) == keys.end())
            {
                keys.insert(key);
                int bank = ((srec.GetBoardChannel() / 8 % 2) << WF_TREF_SAMP_MEM_P_BANK_SELECT_OFFSET) & WF_TREF_SAMP_MEM_P_BANK_SELECT;

                if (srec.Valid())
                {
                    reg.setRegisterBus(srec.GetTesterBusResourceItem().getRegisterBus());
                    reg.write(WF_TREF_SAMP_MEM_P, WF_TREF_SAMP_MEM_P_ADR_WE | WF_TREF_SAMP_MEM_P_BANK_SELECT_WE | bank);
                    reg.setResource(srec.GetTesterBusResourceItem());
                    ArrayOfInt dmaBuffer((int*) samples.data(), samples.size(), false);
                    reg.dmaWrite(WF_TREF_SAMP_MEM, dmaBuffer);
                }
            }
        }
    }
}

void loadReferenceWaveform(PinML pins, vector<int> samples, double rate)
{
    loadTrefWaveform(UTL_GetInternalPinML(pins), samples, rate);
}

////////////////////////////////////////////////////////////////////////////////
//
vector<int> prbs16(uint32_t numSamples, uint32_t seed = 1)
{
    vector<int> x;
    if (!seed) seed = 1;
    while (numSamples--)
    {
        seed = (seed >> 1) ^ ((-(seed & 1)) & 0xB400);
        x.push_back(seed & 1);
    }
    return x;
}

////////////////////////////////////////////////////////////////////////////////
//
void writeGain(PinML pinML, UnsignedM2D value)
{
    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    Register &reg = LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister();

    uint32_t numPins = pinML.GetNumPins();

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        SITE siteNo = siteIter.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);

            if (pinSrec.Valid())
            {
                reg.setResource(pinSrec.GetTesterBusResourceItem());
                reg.write(WF_VCAL_GAIN_P, 0);
                for (int i = 0; i < 8; i++)
                {
                    reg.write(WF_VCAL_GAIN, WF_VCAL_GAIN_VAL_WE | ((value[siteNo][pinNo][i] << WF_VCAL_GAIN_VAL_OFFSET) & WF_VCAL_GAIN_VAL));
                }
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void writeGain(PinML pinML, UnsignedM1D value)
{
    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    Register &reg = LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister();

    uint32_t numPins = pinML.GetNumPins();

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        SITE siteNo = siteIter.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);

            if (pinSrec.Valid())
            {
                reg.setResource(pinSrec.GetTesterBusResourceItem());
                reg.write(WF_VCAL_GAIN_P, 0);
                for (int i = 0; i < 8; i++)
                {
                    reg.write(WF_VCAL_GAIN, WF_VCAL_GAIN_VAL_WE | ((value[siteNo][pinNo] << WF_VCAL_GAIN_VAL_OFFSET) & WF_VCAL_GAIN_VAL));
                }
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
UnsignedM2D readGain(PinML pinML)
{
    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    Register &reg = LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister();

    uint32_t numPins = pinML.GetNumPins();
    UnsignedM2D value(numPins, 8, 0);

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        SITE siteNo = siteIter.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);

            if (pinSrec.Valid())
            {
                reg.setResource(pinSrec.GetTesterBusResourceItem());
                reg.write(WF_VCAL_GAIN_P, 0);
                for (int i = 0; i < 8; i++)
                {
                    value[siteNo][pinNo][i] = (reg.read(WF_VCAL_GAIN) & WF_VCAL_GAIN_VAL) >> WF_VCAL_GAIN_VAL_OFFSET;
                }
            }
        }
    }
    return value;
}

////////////////////////////////////////////////////////////////////////////////
//
void writeOffset(PinML pinML, UnsignedM2D value)
{
    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    Register &reg = LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister();

    uint32_t numPins = pinML.GetNumPins();

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        SITE siteNo = siteIter.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);

            if (pinSrec.Valid())
            {
                reg.setResource(pinSrec.GetTesterBusResourceItem());
                reg.write(WF_VCAL_OFFSET_P, 0);
                for (int i = 0; i < 8; i++)
                {
                    reg.write(WF_VCAL_OFFSET, WF_VCAL_OFFSET_VAL_WE | ((value[siteNo][pinNo][i] << WF_VCAL_OFFSET_VAL_OFFSET) & WF_VCAL_OFFSET_VAL));
                }
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void writeOffset(PinML pinML, UnsignedM1D value)
{
    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    Register &reg = LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister();

    uint32_t numPins = pinML.GetNumPins();

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        SITE siteNo = siteIter.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);

            if (pinSrec.Valid())
            {
                reg.setResource(pinSrec.GetTesterBusResourceItem());
                reg.write(WF_VCAL_OFFSET_P, 0);
                for (int i = 0; i < 8; i++)
                {
                    reg.write(WF_VCAL_OFFSET, WF_VCAL_OFFSET_VAL_WE | ((value[siteNo][pinNo] << WF_VCAL_OFFSET_VAL_OFFSET) & WF_VCAL_OFFSET_VAL));
                }
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
UnsignedM2D readOffset(PinML pinML)
{
    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    Register &reg = LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister();

    uint32_t numPins = pinML.GetNumPins();
    UnsignedM2D value(numPins, 8, 0);

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        SITE siteNo = siteIter.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);

            if (pinSrec.Valid())
            {
                reg.setResource(pinSrec.GetTesterBusResourceItem());
                reg.write(WF_VCAL_OFFSET_P, 0);
                for (int i = 0; i < 8; i++)
                {
                    value[siteNo][pinNo][i] = (reg.read(WF_VCAL_OFFSET) & WF_VCAL_OFFSET_VAL) >> WF_VCAL_OFFSET_VAL_OFFSET;
                }
            }
        }
    }
    return value;
}

}

////////////////////////////////////////////////////////////////////////////////
// The test  tests nothing. Instead, it selects appropriate adapter board, checks if appropriate load board installed, and prints some useful information
// Depending on auto selection of adapter board and loadboad presence some of test may be skipped
TEST(Init)
{
    static int loopNo = 1;

    dprintf("###################### Loop %3d ################################\n", loopNo);

    if (strcmp("AT1x_DIGITAL_VI", (const char*) TestProg.GetActiveAdapterboard().GetName()) == 0) loadBoardTest = true;
    else loadBoardTest = false;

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

        BoardInfoStruct boardInfoStruct = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
        printf("Mounted load board : %04d-%02d %02d %2s %-30s\n", (int) boardInfoStruct.Prefix, (int) boardInfoStruct.PartNumber, (int) boardInfoStruct.Variation, (const char*) boardInfoStruct.Revision, "");  //(const char*) boardInfoStruct.PartName);

        if (!loadBoardTest)
        {
            dprintf("Required DIGITAL board (DPIN or GX1) is not installed in slot %d. Some tests will be skipped.\n", intVar("Slot"));
            cout << flush;
        }

        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");

        PinML pins = "PXX_WFMS";
        CHECK_EQUAL(TM_PASS, DIGITAL.CalibrateFixture(pins, "at1xTmuTest", false));
    }

    connectivityTest = true;

    if (isTester())
    {
#if 0
        if (boardInfoStruct.Prefix != 979 || boardInfoStruct.PartNumber != 1706)
        {
            isLoadBoardMounted = false;
            dprintf("Required load board 974-296 is not mounted\n");
        }

        if (!isLoadBoardMounted)
        {
            CHECK(isLoadBoardMounted);
            cout << flush;
        }
#endif
    }

    loopNo++;
}

////////////////////////////////////////////////////////////////////////////////
//
struct MeasurementsTestParams
{
//      Triangular waveform
//                  ____ Vmax
//        /\      /\ ___ Voh as a fraction of magnitude ( Vmax-Vmin )
//       /  \    /  \ ___ Vmid as a fraction of magnitude ( Vmax-Vmin )
//      /    \  /    \ ___ Vol as a fraction of magnitude ( Vmax-Vmin )
//     /      \/      \  ____ Vmin
//          |       |  samples generated an loaded
//           <----->   numSamples
//     <---> phase

    int line;        // Test id; line of source code , where the parameters are defined.
    uint32_t numSamples;  // Number of samples in waveform
    int numPeriods;  // Number of periods
    double rate;     // Sampling rate 1ns .. 19ns in 1ns increments or 20ns to ... in 20ns increments
    int phase;       // Phase on waveform in samples 0< phase < numSamples;
    double Vmin;     // Min voltage of waveform. <Vmax
    double Vmax;     // Max voltage of waveform. >Vmin
    double Vol;      // Vol, fraction of magnitude ( Vmax-Vmin ) 0 .. 1.0; values  > 1.0 effectively mean above Vmax, <0 - below Vmin
    double Vmid;     // Vmid,  fraction of magnitude ( Vmax-Vmin ) 0 ..1.0; values  > 1.0 effectively mean above Vmax, <0 - below Vmin
    double Voh;      // Voh, fraction of magnitude ( Vmax-Vmin ) 0 .. 1.0;  values  > 1.0 effectively mean above Vmax, <0 - below Vmin
    double error;
    TMU_WAVEFORM_TYPE waveformType;
};

////////////////////////////////////////////////////////////////////////////////
//   The test  does not require digital instrument or adapter board installed, or other than WFMS components to be functional...
//   If tests does not pass the tmu driver, firmware WFMS post processing, firmware WFMS capture engine, or WFMS  memory access is broken.
//   There is no point running the rest of tests.

//  API's rested                                   | Description
//-------------------------------------------------+-----------------------------------------------------------------------------
//|x|TMU.ReadMeasureWaveformCount                  | Executed on all pins, verifies results
//|x|TMU.ReadMeasureRiseTimeAverage                | Executed on all pins, with all valid edges and comparators, verifies results
//|x|TMU.ReadMeasureFallTimeAverage                | Executed on all pins, with all valid edges and comparators, verifies results
//|x|TMU.ReadMeasureDelayAverage                   | Executed on all pins, with all valid edges and comparators, verifies results
//|x|TMU.ReadMeasureDutyCycleAverage               | Executed on all pins, with all valid edges and comparators, verifies results
//|x|TMU.ReadMeasurePulseWidthAverage              | Executed on all pins, with all valid edges and comparators, verifies results
//|x|TMU.ReadMeasureRiseTimeSamples                | Executed on all pins, with all valid edges and comparators, verifies results
//|x|TMU.ReadMeasureFallTimeSamples                | Executed on all pins, with all valid edges and comparators, verifies results
//|x|TMU.ReadMeasureDelaySamples                   | Executed on all pins, with all valid edges and comparators, verifies results
//|x|TMU.ReadMeasureDutyCycleSamples               | Executed on all pins, with all valid edges and comparators, verifies results
//|x|TMU.ReadMeasurePulseWidtSamples               | Executed on all pins, with all valid edges and comparators, verifies results
TEST(ReadMeasureTest)
{
    // does not require loadboard mounted (does not depend on anything : true)
    PrintTestName(true);

    PinML pins = "P00";

    uint32_t numPins = pins.GetNumPins();
    vector<MeasurementsTestParams> params = {
            //    The test signal is generated by software, it doesn't change from run to run, thus all checks (error column) are very tight.
            //    line  samples     np        rate    phase      Vmin      Vmax      Vol     Vmid      Voh      error
            { __LINE__,/**/2000,/* */1, /**/20.0e-9,/*   */0,/* */+0.0,/* */10.0,/**/0.10,/**/0.50,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_REPETITIVE },
            { __LINE__,/* */400,/* */1, /**/20.0e-9,/*   */0,/* */+0.0,/* */10.0,/**/-0.1,/**/0.50,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_REPETITIVE },
            { __LINE__,/* */400,/* */2, /**/20.0e-9,/*   */0,/* */+0.0,/* */10.0,/**/-0.1,/**/-0.1,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_REPETITIVE },
            { __LINE__,/* */400,/* */2, /**/20.0e-9,/*   */0,/* */+0.0,/* */10.0,/**/0.10,/**/0.10,/**/0.10,/**/2.0e-9, TMU_WAVEFORM_REPETITIVE },
            { __LINE__,/* */400,/* */3, /**/20.0e-9,/*   */0,/* */+0.0,/* */10.0,/**/0.10,/**/0.50,/**/1.10,/**/2.0e-9, TMU_WAVEFORM_REPETITIVE },
            { __LINE__,/* */400,/**/11, /**/20.0e-9,/*   */0,/* */+0.0,/* */10.0,/**/0.10,/**/0.50,/**/1.10,/**/2.0e-9, TMU_WAVEFORM_REPETITIVE },
            { __LINE__,/**/2000,/* */2, /**/20.0e-9,/* */107,/* */+0.0,/* */10.0,/**/0.10,/**/0.50,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_REPETITIVE },
            { __LINE__,/**/2000,/* */3, /**/20.0e-9,/**/1505,/* */+0.0,/* */10.0,/**/0.10,/**/0.50,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_REPETITIVE },
            { __LINE__,/**/1000,/* */1, /* */1.0e-9,/*   */0,/* */-5.0,/* */+5.0,/**/0.10,/**/0.50,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_REPETITIVE },
            { __LINE__,/**/1000,/* */1, /* */1.0e-9,/*   */0,/**/-28.0,/**/+28.0,/**/0.10,/**/0.50,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_REPETITIVE },
            { __LINE__,/* */300,/* */1, /* */1.0e-9,/*   */0,/**/-12.0,/**/+25.0,/**/0.20,/**/0.30,/**/0.80,/**/2.0e-9, TMU_WAVEFORM_REPETITIVE },

            { __LINE__,/**/2000,/* */2, /**/20.0e-9,/*   */0,/* */+0.0,/* */10.0,/**/0.10,/**/0.50,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_SINGLE_SHOT },
            { __LINE__,/**/1500,/* */5, /**/20.0e-9,/*   */0,/* */+0.0,/* */10.0,/**/0.10,/**/0.50,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_SINGLE_SHOT },
            { __LINE__,/* */400,/* */2, /**/20.0e-9,/*   */0,/* */+0.0,/* */10.0,/**/-0.1,/**/0.50,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_SINGLE_SHOT },
            { __LINE__,/* */400,/* */2, /**/20.0e-9,/*   */0,/* */+0.0,/* */10.0,/**/-0.1,/**/-0.1,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_SINGLE_SHOT },
            { __LINE__,/* */400,/* */2, /**/20.0e-9,/*   */0,/* */+0.0,/* */10.0,/**/0.10,/**/0.50,/**/1.10,/**/2.0e-9, TMU_WAVEFORM_SINGLE_SHOT },
            { __LINE__,/**/2000,/* */2, /**/20.0e-9,/* */505,/* */+0.0,/* */10.0,/**/0.10,/**/0.50,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_SINGLE_SHOT },
            { __LINE__,/**/2000,/* */2, /**/20.0e-9,/**/1505,/* */+0.0,/* */10.0,/**/0.10,/**/0.50,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_SINGLE_SHOT },
            { __LINE__,/**/2000,/* */2, /**/20.0e-9,/* */100,/* */+0.0,/* */10.0,/**/0.30,/**/0.50,/**/0.70,/**/2.0e-9, TMU_WAVEFORM_SINGLE_SHOT },
            { __LINE__,/**/4000,/* */2, /**/20.0e-7,/*   */0,/* */+0.0,/* */10.0,/**/0.30,/**/0.30,/**/0.30,/**/2.0e-7, TMU_WAVEFORM_SINGLE_SHOT },
            { __LINE__,/**/4000,/* */2, /**/20.0e-7,/*   */0,/* */+0.0,/* */10.0,/**/-0.1,/**/0.30,/**/0.30,/**/2.0e-7, TMU_WAVEFORM_SINGLE_SHOT },
    };

    for (vector<MeasurementsTestParams>::iterator it = params.begin(); it != params.end(); ++it)
    {
        MeasurementsTestParams params = *it;

        ////////////////////////////////////////////////////////////////////////
        // Calculate expected results
        uint32_t numSamples = params.numSamples;
        int numPeriods = params.numPeriods;
        int phase = params.phase;
        double rate = params.rate;
        double Vmin = params.Vmin;
        double Vmax = params.Vmax;
        // Converts fractional  params.Vox to absolute value of Vox
        double Vol = (Vmax - Vmin) * params.Vol + Vmin;
        double Vmid = (Vmax - Vmin) * params.Vmid + Vmin;
        double Voh = (Vmax - Vmin) * params.Voh + Vmin;

        // Calculates period
        double period = numSamples * rate;

        // Calculates time of crossing  Vol, Vmid, and Voh for  triangular waveform on rise and fall edges.
        double Trl = ((Vol - Vmin) / (Vmax - Vmin)) * period / 2 + phase * rate;     // Time of crossing Vol on rising edge
        double Trm = ((Vmid - Vmin) / (Vmax - Vmin)) * period / 2 + phase * rate;    // Time of crossing Vmid on rising edge
        double Trh = ((Voh - Vmin) / (Vmax - Vmin)) * period / 2 + phase * rate;     // Time of crossing Voh on rising edge

        double Tfl = period - Trl + 2 * phase * rate;                                // Time of crossing Vol on falling edge. Uses symmetry with Trl in calculation.
        double Tfm = period - Trm + 2 * phase * rate;                                // Time of crossing Vmid on falling edge. Uses symmetry with Trm in calculation.
        double Tfh = period - Trh + 2 * phase * rate;                                // Time of crossing Voh on falling edge. Uses symmetry with Trh in calculation.

        // Invalidates specific results for levels above Vmax and below Vmin. Firmware Post Processing algorithm won't find those.
        if (params.Vol > 1.0 || params.Vol < 0) Trl = Tfl = NAN;
        if (params.Vmid > 1.0 || params.Vmid < 0) Trm = Tfm = NAN;
        if (params.Voh > 1.0 || params.Voh < 0) Trh = Tfh = NAN;

        //////////////////////////////////////////////////////////////
        double mTrl = Trl;   // mTxy are Txy values as they look within the capture window (i.e. period ).
        double mTrm = Trm;   // if Txy >= period mTxy will be Txy - period
        double mTrh = Trh;   //
        double mTfl = Tfl;   //
        double mTfm = Tfm;   //
        double mTfh = Tfh;   //

        if (mTrl >= period) mTrl -= period;
        if (mTrm >= period) mTrm -= period;
        if (mTrh >= period) mTrh -= period;

        if (mTfl >= period) mTfl -= period;
        if (mTfm >= period) mTfm -= period;
        if (mTfh >= period) mTfh -= period;

        // prints test parameters and expected results
        dprintf("   Test %4d.  period = %9.3e; numPeriods = %2d; rate = %9.3e; phase = %9.3e; | Trl = %9.3e, Trm = %9.3e, Trh = %9.3e, Tfh = %9.3e, Tfm = %9.3e, Tfl = %9.3e\n", params.line, period, numPeriods, rate, phase * rate, Trl, Trm, Trh, Tfh, Tfm, Tfl);

        ////////////////////////////////////////////////////////////////////////
        // Loads waveform, makes measure, verifies results
        {
            TMU.Initialize(pins);
            TMU.SetInvalidMeasureValue(pins, NAN);
            TMULevelStruct zeros(numPins, 0.0, 0.0, 0.0);
            TMU.Connect(pins, TMU_DIRECT_TO_DUT);
            TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, zeros, zeros, numSamples * rate * numPeriods, rate, params.waveformType);
            TMU.Start(pins);
            TMU.Wait(pins);

            TMULevelStruct levels(numPins, Voh, Vmid, Vol);
            vector<double> waveform = triangularWaveform(Vmin, Vmax, numSamples, phase);
            loadWaveform(pins, waveform, numPeriods);

            // Changing levels and force post processing. There is a slight difference between doing that on simulator or tester.
            {
                // enable following line only if POST_PROCESS_ALL_PINS defined as 1 in AT1x tmu driver. It would allow checking driver with such setting:
                //   the regWrite will clear participating pins set by TMU.Start(pins), and
                //   the ReadMeasureXXX operation will set new participating pins passed via "Pins" argument ("pins" parameter)
                // regWrite(pins, WF_PINS, 0xFFFFFFFF, 0, WF_PINS_ENABLE_WE);

                FloatM1D results;
                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, levels, levels, numSamples * rate * numPeriods, rate, params.waveformType, max(1, numPeriods - 1));
                TMU.ReadMeasureRiseTimeAverage(pins, TMU_CMP_LOW, TMU_CMP_MID, results, UTL_VOID);
                // repeat setup on simulator to restore driver state machine before running calculateAndCheckSearchResults(pins).
                //   on simulator the calculateAndCheckSearchResults(pins) will emulated formware post process engine and update post process results memory, instead
                //   on tester, if CHECK_SEARCH_RESULTS op var is set,  it will verify post process results memory against emulated, otherwise will do nothing. The default setting - do nothing.
                if (isSim()) TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, levels, levels, numSamples * rate * numPeriods, rate, params.waveformType, max(1, numPeriods - 1));
				VERBOSE_CHECK(calculateAndCheckSearchResults(pins));
            }
            

            if (CHECK_MEASURE_AVERAGE)  // TMU.ReadMeasure...Average
            {
                FloatM1D results;
                FloatM1D expect(numPins, 0);

                // Rise Time - 3 cases.
                if (CHECK_RISE_TIME)
                {
                    expect = FloatM1D(numPins, Trm - Trl);
                    VERBOSE(TMU.ReadMeasureRiseTimeAverage(pins, TMU_CMP_LOW, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trh - Trl);
                    VERBOSE(TMU.ReadMeasureRiseTimeAverage(pins, TMU_CMP_LOW, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trh - Trm);
                    VERBOSE(TMU.ReadMeasureRiseTimeAverage(pins, TMU_CMP_MID, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);
                }

                // Fall time - 3 cases.
                if (CHECK_FALL_TIME)
                {
                    expect = FloatM1D(numPins, Tfm - Tfh);
                    VERBOSE(TMU.ReadMeasureFallTimeAverage(pins, TMU_CMP_HIGH, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfl - Tfh);
                    VERBOSE(TMU.ReadMeasureFallTimeAverage(pins, TMU_CMP_HIGH, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfl - Tfm);
                    VERBOSE(TMU.ReadMeasureFallTimeAverage(pins, TMU_CMP_MID, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);
                }

                // Delay between 2 points - 36 cases (2 edges * 3 comparators * 2 edges * 3 comparators).
                if (CHECK_DELAY)
                {

                    expect = FloatM1D(numPins, mTrl - mTrl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrm - mTrl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrh - mTrl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfl - mTrl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfm - mTrl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfh - mTrl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, mTrl - mTrm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrm - mTrm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrh - mTrm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfl - mTrm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfm - mTrm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfh - mTrm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, mTrl - mTrh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrm - mTrh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrh - mTrh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfl - mTrh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfm - mTrh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfh - mTrh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, mTrl - mTfl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrm - mTfl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrh - mTfl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfl - mTfl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfm - mTfl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfh - mTfl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, mTrl - mTfm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrm - mTfm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrh - mTfm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfl - mTfm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfm - mTfm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfh - mTfm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, mTrl - mTfh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrm - mTfh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrh - mTfh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfl - mTfh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfm - mTfh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfh - mTfh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);
                }

                // Delay form capture start (start comparator = TMU_CMP_REF_PIN_MASK) - 6 cases.
                if (CHECK_DELAY)
                {
                    expect = FloatM1D(numPins, mTrl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfl);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfm);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfh);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                }

                // Delay from ref pin (start comparator = TMU_CMP_REF_PIN) -  6 cases.
                if (CHECK_PROP_DELAY)
                {
                    double mTref = NAN;  // There is no input on reference pin, so Tref time will be NAN.

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, mTrl - mTref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, UTL_VOID, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrm - mTref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, UTL_VOID, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTrh - mTref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, UTL_VOID, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfl - mTref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, UTL_VOID, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfm - mTref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, UTL_VOID, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, mTfh - mTref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(pins, UTL_VOID, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);
                }

                // Duty Cycle - 36 cases.
                if (CHECK_DUTY_CYCLE)
                {
                    expect = FloatM1D(numPins, Trl - Trl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trm - Trl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trh - Trl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfl - Trl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfm - Trl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfh - Trl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, Trl - Trm + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trm - Trm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trh - Trm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfl - Trm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfm - Trm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfh - Trm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, Trl - Trh + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trm - Trh + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trh - Trh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfl - Trh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfm - Trh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfh - Trh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, Trl - Tfl + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trm - Tfl + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trh - Tfl + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfl - Tfl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfm - Tfl + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfh - Tfl + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, Trl - Tfm + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trm - Tfm + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trh - Tfm + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfl - Tfm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfm - Tfm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfh - Tfm + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, Trl - Tfh + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trm - Tfh + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trh - Tfh + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfl - Tfh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfm - Tfh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfh - Tfh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                    BREAKPOINT("GDT", 1);
                }

                // Pulse Width - 18 cases.
                if (CHECK_PULSE_WIDTH)
                {
                    expect = FloatM1D(numPins, Tfl - Trl);
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfm - Trl);
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfh - Trl);
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, Tfl - Trm);
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfm - Trm);
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfh - Trm);
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, Tfl - Trh);
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfm - Trh);
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Tfh - Trh);
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, Trl - Tfl) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trm - Tfl) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trh - Tfl) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, Trl - Tfm) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trm - Tfm) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trh - Tfm) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM1D(numPins, Trl - Tfh) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trm - Tfh) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);

                    expect = FloatM1D(numPins, Trh - Tfh) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                    BREAKPOINT("GDT", 1);
                }
            }

            if (CHECK_MEASURE_SAMPLES)  // TMU.ReadMeasure...Samples
            {
                uint32_t numSamples = max(1, numPeriods - 1);

                FloatM2D results(numPins, numSamples, NAN);
                FloatM2D expect(numPins, numSamples, NAN);

                // Rise Time - 3 cases.
                if (CHECK_RISE_TIME)
                {
                    expect = FloatM2D(numPins, numSamples, Trm - Trl);
                    VERBOSE(TMU.ReadMeasureRiseTimeSamples(pins, TMU_CMP_LOW, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Trh - Trl);
                    VERBOSE(TMU.ReadMeasureRiseTimeSamples(pins, TMU_CMP_LOW, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Trh - Trm);
                    VERBOSE(TMU.ReadMeasureRiseTimeSamples(pins, TMU_CMP_MID, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                }

                // Fall time - 3 cases.
                if (CHECK_FALL_TIME)
                {
                    expect = FloatM2D(numPins, numSamples, Tfm - Tfh);
                    VERBOSE(TMU.ReadMeasureFallTimeSamples(pins, TMU_CMP_HIGH, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Tfl - Tfh);
                    VERBOSE(TMU.ReadMeasureFallTimeSamples(pins, TMU_CMP_HIGH, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Tfl - Tfm);
                    VERBOSE(TMU.ReadMeasureFallTimeSamples(pins, TMU_CMP_MID, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                }

                // Delay between 2 points - 36 cases (2 edges * 3 comparators * 2 edges * 3 comparators).
                if (CHECK_DELAY)
                {
                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, mTrl - mTrl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrm - mTrl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrh - mTrl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfl - mTrl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfm - mTrl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfh - mTrl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, mTrl - mTrm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrm - mTrm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrh - mTrm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfl - mTrm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfm - mTrm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfh - mTrm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, mTrl - mTrh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrm - mTrh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrh - mTrh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfl - mTrh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfm - mTrh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfh - mTrh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, mTrl - mTfl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrm - mTfl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrh - mTfl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfl - mTfl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfm - mTfl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfh - mTfl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, mTrl - mTfm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrm - mTfm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrh - mTfm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfl - mTfm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfm - mTfm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfh - mTfm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, mTrl - mTfh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrm - mTfh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrh - mTfh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfl - mTfh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfm - mTfh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfh - mTfh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                }

                // Delay form capture start (start comparator = TMU_CMP_REF_PIN_MASK) - 6 cases.
                if (CHECK_DELAY)
                {
                    uint32_t numSamples = 1;
                    FloatM2D results(numPins, numSamples, NAN);

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, mTrl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfl);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfm);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfh);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                }

                // Delay from ref pin (start comparator = TMU_CMP_REF_PIN) -  6 cases.
                if (CHECK_PROP_DELAY)
                {
                    uint32_t numSamples = 1;
                    FloatM2D results(numPins, numSamples, NAN);

                    double mTref = NAN;  // There is no input on reference pin, so Tref time will be NAN.
                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, mTrl - mTref);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, UTL_VOID, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrm - mTref);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, UTL_VOID, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTrh - mTref);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, UTL_VOID, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfl - mTref);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, UTL_VOID, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfm - mTref);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, UTL_VOID, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, mTfh - mTref);
                    VERBOSE(TMU.ReadMeasureDelaySamples(pins, UTL_VOID, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                }

                // Duty Cycle - 36 cases.
                if (CHECK_DUTY_CYCLE)
                {
                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, Trl - Trl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Trm - Trl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Trh - Trl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfl - Trl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfm - Trl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfh - Trl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, Trl - Trm + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Trm - Trm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Trh - Trm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfl - Trm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfm - Trm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfh - Trm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, Trl - Trh + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Trm - Trh + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Trh - Trh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfl - Trh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfm - Trh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfh - Trh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, Trl - Tfl + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Trm - Tfl + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Trh - Tfl + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfl - Tfl) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfm - Tfl + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfh - Tfl + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, Trl - Tfm + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Trm - Tfm + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Trh - Tfm + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfl - Tfm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfm - Tfm) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfh - Tfm + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, Trl - Tfh + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Trm - Tfh + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Trh - Tfh + period) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfl - Tfh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfm - Tfh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));

                    expect = FloatM2D(numPins, numSamples, Tfh - Tfh) / period * 100;
                    VERBOSE(TMU.ReadMeasureDutyCycleSamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, 1e-2));
                }

                // Pulse Width - 18 cases.
                //if (waveformType == TMU_WAVEFORM_REPETITIVE) // The following measurements are valid for  TMU_WAVEFORM_REPETITIVE waveform type, but may work not correctly for TMU_WAVEFORM_SINGLE_SHOT
                if (CHECK_PULSE_WIDTH)
                {
                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, Tfl - Trl);
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Tfm - Trl);
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Tfh - Trl);
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, Tfl - Trm);
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Tfm - Trm);
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Tfh - Trm);
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, Tfl - Trh);
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Tfm - Trh);
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Tfh - Trh);
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, Trl - Tfl) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Trm - Tfl) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Trh - Tfl) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, Trl - Tfm) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Trm - Tfm) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Trh - Tfm) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    ////////////////////////////////////////////////////////////
                    expect = FloatM2D(numPins, numSamples, Trl - Tfh) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Trm - Tfh) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_MID, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));

                    expect = FloatM2D(numPins, numSamples, Trh - Tfh) + period;
                    VERBOSE(TMU.ReadMeasurePulseWidthSamples(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, results, UTL_VOID));
                    VERBOSE_CHECK(checkClose(pins, expect, results, params.error));
                }
            }
            BREAKPOINT("AfterTest", 1);
        }
    }

    TMU.Disconnect(pins);
}

////////////////////////////////////////////////////////////////////////////////
//   Description of test                           | Pass/Fail criteria using
//|x|TMU.ReadReferenceWaveform                     | Executed on all pins, verifies results
//|x|TMU.ReadReferenceWaveformCount                | Executed on all pins, verifies results
//|x|TMU.ReadMeasureWaveform                       | Executed on all pins, verifies results
//|x|TMU.ReadMeasureWaveformCount                  | Executed on all pins, verifies results
TEST(ReadWaveformTest)
{
    PrintTestName(true);

    if (CHECK_TREF_SAMPLES)
    {
        PinML pins = "PXX_WFMS";
        uint32_t numPins = pins.GetNumPins();

        vector<MeasurementsTestParams> params = {
                //    line  numSamples       rate
                { __LINE__, /* */2000,/**/1, /**/20.0e-9 },
                { __LINE__, /* */4000,/**/1, /**/40.0e-9 },
                { __LINE__, /* */1000,/**/1, /* */1.0e-9 },
        };

        TMU.Connect(pins, TMU_DIRECT_TO_DUT);

        for (vector<MeasurementsTestParams>::iterator it = params.begin(); it != params.end(); ++it)
        {
            MeasurementsTestParams params = *it;
            TMU_WAVEFORM_TYPE waveformType = TMU_WAVEFORM_REPETITIVE;
            uint32_t numSamples = params.numSamples;
            double rate = params.rate;

            TMU.Initialize(pins);
            TMU.SetInvalidMeasureValue(pins, NAN);
            TMU.Connect(pins, TMU_DIRECT_TO_DUT);

            TMULevelStruct zeros(numPins, 0.0, 0.0, 0.0);
            TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, zeros, zeros, numSamples * rate, rate, waveformType);

            TMU.Start(pins);
            TMU.Wait(pins);

            if (rate <= 1e-9) numSamples *= 7;
            else if (rate <= 20e-9) numSamples *= 14;

            UnsignedM1D numSamplesM1D;
            TMU.ReadReferenceWaveformCount(pins, numSamplesM1D, UnsignedM1D(numPins, numSamples));
            VERBOSE_CHECK(checkEqual(pins, numSamples, numSamplesM1D));

            vector<int> referenceWaveform = prbs16(numSamples, numSamples);  // generates PRBS-16 sequence as reference waveform reference
            loadReferenceWaveform(pins, referenceWaveform, rate);           // loads  reference waveform into FOGA memory

            FloatS rateS;
            FloatM2D actualWaveform;
            FloatM2D exepectedWaveform = vector2M2D(pins, referenceWaveform);  // converts vector<int> type of reference waveform to FloatM2D type. Same for all pins.
            VERBOSE(TMU.ReadReferenceWaveform(pins, rateS, actualWaveform, exepectedWaveform));
            VERBOSE_CHECK(checkClose(pins, exepectedWaveform, actualWaveform, 1e-9));
        }

        TMU.Disconnect(pins);
    }

    if (CHECK_WAVEFORM_SAMPLES)
    {
        PinML pins = "PXX_WFMS";

        uint32_t numPins = pins.GetNumPins();
        vector<MeasurementsTestParams> params = {
                //    line  samples         rate    phase      Vmin      Vmax      Vol     Vmid      Voh     error
                { __LINE__,/**/2000,/**/1, /**/20.0e-9,/*   */0,/* */+0.0,/* */10.0,/**/0.10,/**/0.50,/**/0.70,/**/2.0e-9 },
                { __LINE__,/* */500,/**/1, /**/20.0e-9,/**/1500,/* */+0.0,/* */10.0,/**/0.10,/**/0.50,/**/0.70,/**/2.0e-9 },
                { __LINE__,/**/1000,/**/1, /* */1.0e-9,/*   */0,/* */-5.0,/* */+5.0,/**/0.10,/**/0.50,/**/0.70,/**/2.0e-9 },
        };

        for (vector<MeasurementsTestParams>::iterator it = params.begin(); it != params.end(); ++it)
        {
            MeasurementsTestParams params = *it;

            ////////////////////////////////////////////////////////////////////////
            // Calculate expected results
            uint32_t numSamples = params.numSamples;
            int phase = params.phase;
            double rate = params.rate;
            double Vmin = params.Vmin;
            double Vmax = params.Vmax;
            // Converts fractional  params.Vox to absolute value of Vox
            double Vol = (Vmax - Vmin) * params.Vol + Vmin;
            double Vmid = (Vmax - Vmin) * params.Vmid + Vmin;
            double Voh = (Vmax - Vmin) * params.Voh + Vmin;

            ////////////////////////////////////////////////////////////////////////
            // Loads waveform, makes measure, verifies results
            {
                TMU.Initialize(pins);
                TMU.SetInvalidMeasureValue(pins, NAN);
                TMU.Connect(pins, TMU_DIRECT_TO_DUT);
                TMULevelStruct zeros(numPins, 0.0, 0.0, 0.0);

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, zeros, zeros, numSamples * rate, rate, TMU_WAVEFORM_REPETITIVE);
                TMU.Start(pins);
                TMU.Wait(pins);

                TMULevelStruct levels(numPins, Voh, Vmid, Vol);
                vector<double> waveform = triangularWaveform(Vmin, Vmax, numSamples, phase);
                loadWaveform(pins, waveform);

                if (1)  // Checks TMU.ReadMeasureWaveform API
                {
                    FloatM2D expectedSamples = vector2M2D(pins, waveform);
                    FloatM2D actualSamples;
                    FloatS rate;
                    VERBOSE(TMU.ReadMeasureWaveform(pins, rate, actualSamples, expectedSamples));
                    VERBOSE_CHECK(checkClose(pins, expectedSamples, actualSamples, 10e-3));
                }
            }

        }
    }
}
////////////////////////////////////////////////////////////////////////////////
//   Description of test                           | Pass/Fail criteria using
//|x|TMU.Initialize                                | Executed on subset of pins, verifies results
//|x|TMU.Wait                                      | Executed on subset of pins, verifies results
//|x|TMU.Timeout                                   | Executed on subset of pins, verifies results
//|x|TMU.ReadStatus                                | Executed on subset of pins, verifies results
TEST (MiscellaneousTest)
{
    // requires digital loadboard mounted
    PrintTestName(loadBoardTest);

    UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");
    CHECK(setupObjects.Valid());
    PinML trigOut = "TrigOut1";

    ////////////////////////////////////////////////////////////////////////////
    // Initialize Test. The TMU.Initialize should drop busy bit by aborting the last operation.
    {
        PinML pins = "PXX_WFMS";
        uint32_t numPins = pins.GetNumPins();
        UnsignedM1D samplesM1D;
        double timeout = 0.5;
        TMU.Initialize(pins);
        TMU.Connect(pins, TMU_DIRECT_TO_DUT);

        VERBOSE(TMU.SetTimeout(timeout));
        VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
        VERBOSE_CHECK(checkEqual(pins, TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pins)));
        VERBOSE_CHECK(StringS1D(numPins, "SyncRef1") == TMU.GetTriggerSyncRef(pins));
        VERBOSE(TMU.SetupWaveformMeasure(pins, TMU_MEASURE_DIFF, TMULevelStruct(numPins, -1.000, -2.000, -3.000), TMULevelStruct(numPins, -4.000, -5.000, -6.000), 20e-9 * 1234, 20e-9, TMU_WAVEFORM_SINGLE_SHOT, 1));
        VERBOSE(TMU.Start(pins));

        if (!isSim())
        {
            TMUStatusM1D tmuStatus;
            VERBOSE_CHECK(checkEqual(pins, true, TMU.Wait(pins)));
            TMU.ReadStatus(pins, tmuStatus, (TMUStatusM) UTL_VOID);
            VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_BUSY, tmuStatus));
            TMU.Initialize(pins);
            TMU.ReadStatus(pins, tmuStatus, (TMUStatusM) UTL_VOID);
            VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_IDLE, tmuStatus));
        }
        TMU.Disconnect(pins);
    }

    ////////////////////////////////////////////////////////////////////////////
    // TimeOut and Wait Test. Arming TMU without triggering.
    {
        PinML pins = "PXX_WFMS";
        uint32_t numPins = pins.GetNumPins();
        UnsignedM1D samplesM1D;
        double timeout = 0.4;
        TMU.Initialize(pins);
        TMU.Connect(pins, TMU_DIRECT_TO_DUT);

        VERBOSE(TMU.SetTimeout(timeout + 0.01));

        for (int i = 0; i < 2; i++)  // twice is on purpose - to check that subsequent TMU.Start does abort previous operation and starts new.
        {
            VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
            VERBOSE_CHECK(checkEqual(pins, TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pins)));
            VERBOSE_CHECK(StringS1D(numPins, "SyncRef1") == TMU.GetTriggerSyncRef(pins));
            VERBOSE(TMU.SetupWaveformMeasure(pins, TMU_MEASURE_DIFF, TMULevelStruct(numPins, -1.000, -2.000, -3.000), TMULevelStruct(numPins, -4.000, -5.000, -6.000), 20e-9 * 1234, 20e-9, TMU_WAVEFORM_SINGLE_SHOT, 1));
            TIME.StartTimer();
            VERBOSE(TMU.Start(pins));

            if (!isSim())
            {
                TMUStatusM1D tmuStatus;
                TMU.ReadStatus(pins, tmuStatus, (TMUStatusM) UTL_VOID);
                VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_BUSY, tmuStatus));
                VERBOSE_CHECK(checkEqual(pins, true, TMU.Wait(pins)));
                VERBOSE_CHECK(timeout <= TIME.StopTimer());
                VERBOSE(TMU.ReadMeasureWaveformCount(pins, samplesM1D, (UnsignedM1D ) UTL_VOID));
                VERBOSE_CHECK(checkEqual(pins, (uint32_t ) 0, samplesM1D));
                CHECK_REGISTER(pins, WF_SAMP_CNT, WF_SAMP_CNT_VAL, WF_SAMP_CNT_VAL_OFFSET, 0);

                FloatS rate;
                FloatM2D samples;
                //This call should not generate error message
                VERBOSE(TMU.ReadMeasureWaveform(pins, rate, samples, UTL_VOID));

            }

            BREAKPOINT("AfterTest", 1);
        }
        TMU.Disconnect(pins);
    }

    ////////////////////////////////////////////////////////////////////////////
    // Trigger Test. Arming and triggering TMU.
    {
        PinML pins = "PXX_WFMS";
        uint32_t numPins = pins.GetNumPins();
        UnsignedM1D samplesM1D;
        double timeout = 0.5;

        TMU.Initialize(pins);
        TMU.Connect(pins, TMU_DIRECT_TO_DUT);
        SYS.ConnectSyncRef(trigOut, "SyncRef1");

        VERBOSE(TMU.SetTimeout(timeout));
        VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
        VERBOSE_CHECK(checkEqual(pins, TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pins)));
        VERBOSE_CHECK(StringS1D(numPins, "SyncRef1") == TMU.GetTriggerSyncRef(pins));
        VERBOSE(TMU.SetupWaveformMeasure(pins, TMU_MEASURE_DIFF, TMULevelStruct(numPins, -1.000, -2.000, -3.000), TMULevelStruct(numPins, -4.000, -5.000, -6.000), 20e-9 * 1234, 20e-9, TMU_WAVEFORM_SINGLE_SHOT, 1));
        VERBOSE(TMU.Start(pins));
        VERBOSE(SYS.GenerateTrigger(trigOut));

        if (!isSim())
        {
            TMUStatusM1D tmuStatus;
            VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));
            TMU.ReadStatus(pins, tmuStatus, (TMUStatusM) UTL_VOID);
            VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_IDLE, tmuStatus));
            VERBOSE(TMU.ReadMeasureWaveformCount(pins, samplesM1D, (UnsignedM1D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pins, (uint32_t ) 1234, samplesM1D));
            CHECK_REGISTER(pins, WF_SAMP_CNT, WF_SAMP_CNT_VAL, WF_SAMP_CNT_VAL_OFFSET, 1234);
        }

        BREAKPOINT("AfterTest", 1);
        SYS.DisconnectSyncRef(trigOut);
        TMU.Disconnect(pins);
    }
}

////////////////////////////////////////////////////////////////////////////////
//   The test requires  digital instrument and appropriate adapter board installed.
//   The test checks that tmu detects signal from digital card.
//   If tests does not pass, its likely that load board is not installed or pins have no good connections.
//   There is no point in running the rest of tests.
//   Optionally, depending on SelfCalibration operator variable, performs calibration WFMS ADC  to used in test digital instrument levels.
//   The calibration reduces variations in captured waveforms.

////////////////////////////////////////////////////////////////////////////////
//   Description of test                           | Pass/Fail criteria using
//|x|TMU.ReadMeasureWaveform                       | Executed on all pins, verifies results
TEST(ConnectivityTest)
{
    // test execution does not depend on presence of load board (result of loadBoardTest)
    PrintTestName(loadBoardTest);

    PinML pins = "PXX_WFMS";
    PinML dpins = "BXX_WFMS";

    uint32_t numPins = pins.GetNumPins();

    // Optional calibration

    if (DO_SELF_CALIBRATION)
    {
        offset = readOffset(pins);
        gain = readGain(pins);

        writeOffset(pins, UnsignedM1D(pins.GetNumPins(), 0x0000));
        writeGain(pins, UnsignedM1D(pins.GetNumPins(), 0x2000));
    }

    DIGITAL.Connect(dpins, DIGITAL_DCL_TO_DUT);

    UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");

    FloatM1D a0(numPins, 0.0);
    FloatM1D a1(numPins, 1.0);

    double delay = 1e-2;
    double Vih = 4.0;
    double Vil = 0;

    DIGITAL.SetVil(dpins, Vil);
    DIGITAL.SetVih(dpins, Vih);

    ////////////////////////////////////////////////////////////////////////////
    //
    IntM1D connectedToDigital(numPins, 0);

    {
        uint32_t numSamples = 1024;
        FloatS rate;
        FloatM2D samples;
        double calMargin = 2.0;

        TMU.Initialize(pins);
        TMU.Connect(pins, TMU_DIRECT_TO_DUT);
        TMULevelStruct levels(numPins, 0, 0, 0);
        TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, levels, levels, numSamples * 20e-9, 20e-9, TMU_WAVEFORM_REPETITIVE);

        ////////////////////////////////////////////////////////////////////////
        //
        DIGITAL.SetDriveState(dpins, DIGITAL_DRV_STATE_LOW);
        TIME.Wait(delay);
        TMU.Start(pins);
        TMU.Wait(pins);
        VERBOSE(TMU.ReadMeasureWaveform(pins, rate, samples, FloatM2D(numPins, numSamples, Vil)));
        FloatM1D mVil = avg(pins, samples);
        VERBOSE_CHECK(checkClose(pins, Vil, mVil, calMargin));
        BREAKPOINT("AfterTest", 1);

        ////////////////////////////////////////////////////////////////////////
        //
        DIGITAL.SetDriveState(dpins, DIGITAL_DRV_STATE_HIGH);
        TIME.Wait(delay);
        TMU.Start(pins);
        TMU.Wait(pins);
        VERBOSE(TMU.ReadMeasureWaveform(pins, rate, samples, FloatM2D(numPins, numSamples, Vih)));
        FloatM1D mVih = avg(pins, samples);
        VERBOSE_CHECK(checkClose(pins, Vih, mVih, calMargin));

        // rough check of connectivity
        {
            Sites savedSites = ActiveSites;
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE siteNo = *siteItr;
                RunTime.SetActiveSites(siteNo);
                for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (mVil[siteNo][pinNo] < Vil + calMargin && mVil[siteNo][pinNo] > Vil - calMargin && mVih[siteNo][pinNo] < Vih + calMargin && mVih[siteNo][pinNo] > Vih - calMargin)
                    {
                        connectedToDigital[siteNo][pinNo] = 1;
                    }
                }
            }

            RunTime.SetActiveSites(savedSites);
            if (connectedToDigital.AnyEqual(0))
            {
                dprintf("Some pins do not have connection with DIGITAL instrument, or required load board is not installed.\n");
                VERBOSE_CHECK(checkEqual(pins, 1, connectedToDigital));
                connectivityTest = false;
            }
        }

        if (connectedToDigital.AllNotEqual(0))
        {
            a1 = (Vih - Vil) / (mVih - mVil);
            a0 = ((mVih - a1 * Vih) + (mVil - a1 * Vil)) / 2;
        }

        BREAKPOINT("AfterTest", 1);

        // Optional calibration
        if (DO_SELF_CALIBRATION && connectedToDigital.AllNotEqual(0))
        {
            writeGain(pins, a1 / WF_VCAL_GAIN_VAL_LSB);

            ////////////////////////////////////////////////////////////////////////
            //
            DIGITAL.SetDriveState(dpins, DIGITAL_DRV_STATE_LOW);
            TIME.Wait(delay);
            TMU.Start(pins);
            TMU.Wait(pins);
            TMU.ReadMeasureWaveform(pins, rate, samples, FloatM2D(numPins, numSamples, Vil));
            FloatM1D mVil = avg(pins, samples);
            a0 = Vil - avg(pins, samples);

            writeOffset(pins, a0 / WF_VCAL_OFFSET_VAL_LSB);
            BREAKPOINT("AfterTest", 1);
        }

        // Optional check after calibration
        if (DO_SELF_CALIBRATION && connectedToDigital.AllNotEqual(0))
        {
            uint32_t numSamples = 1024;
            FloatS rate;
            FloatM2D samples;

            TMU.Initialize(pins);
            TMU.Connect(pins, TMU_DIRECT_TO_DUT);
            TMULevelStruct levels(numPins, 0, 0, 0);
            TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, levels, levels, numSamples * 20e-9, 20e-9, TMU_WAVEFORM_REPETITIVE);

            DIGITAL.SetDriveState(dpins, DIGITAL_DRV_STATE_LOW);
            TIME.Wait(delay);
            TMU.Start(pins);
            TMU.Wait(pins);
            VERBOSE(TMU.ReadMeasureWaveform(pins, rate, samples, FloatM2D(numPins, numSamples, Vil)));
            VERBOSE_CHECK(checkClose(pins, Vil, avg(pins, samples), 0.1));
            BREAKPOINT("AfterTest", 1);

            DIGITAL.SetDriveState(dpins, DIGITAL_DRV_STATE_HIGH);
            TIME.Wait(delay);
            TMU.Start(pins);
            TMU.Wait(pins);
            VERBOSE(TMU.ReadMeasureWaveform(pins, rate, samples, FloatM2D(numPins, numSamples, Vih)));
            //            VERBOSE_CHECK(checkClose( pins, Vih, samples, 0.1));
            VERBOSE_CHECK(checkClose(pins, Vih, avg(pins, samples), 0.1));
            BREAKPOINT("AfterTest", 1);
        }

        TMU.Disconnect(pins);
        DIGITAL.Disconnect(dpins, DIGITAL_DCL_TO_DUT);
    }
}

////////////////////////////////////////////////////////////////////////////////
//   Description of test                           |   Pass/Fail criteria using
//|x|Test with various resolution and periods      |
//|x|Test Measure TMU using TRIGGER on SYNCREF     | Executed on all pins, verify results

struct ComplexPropDelayTestParams
{
    int lineNo;                      // line number parameters are defined
    PinML measurePins;               // measuring pins
    const char* burstName;           // pattern/burst
    TMU_WAVEFORM_TYPE waveformType;  // TMU_WAVEFORM_REPETITIVE/TMU_WAVEFORM_SINDLE_SHOT
    TMU_MEASURE_MODE measureMode;    // TMU_MEASURE_SE/TMU_MEASURE_DIFFERENTIAL
    const double duration;           // capture duration
    const double rate;               // capture rate
    const double Voh;                // Voh
    const double Vmid;               // Vmid
    const double Vol;                // Vol
    const double Trl;                // expected rising Vol time
    const double Trm;                // expected rising Vmid time
    const double Trh;                // expected rising Voh time
    const double Tfh;                // expected falling Voh time
    const double Tfm;                // expected falling Vmid time
    const double Tfl;                // expected falling Vol time
    const double Trref;              // expected Tref rising edge time
    const double Tfref;              // expected Tref falling edge  time
};

TEST(ComplexPropDelayTest)
{

    PrintTestName(loadBoardTest && connectivityTest);

    const double invalidMeasure = 9999.0;
    PinML digitalPins = "BXX_WFMS+B_TREF";
    PinML pins = "PXX_WFMS";

    int numPins = pins.GetNumPins();

    //////////////////////////////////////////////////////////////////////
    if (1)
    {
        vector<ComplexPropDelayTestParams> params = {  //
//                                                    burstName,                                                         duration,       rate,                          Trl,         Trm,          Trh,          Tfh,         Tfm,            Tfl,       Trref,         Tfref }
                    { __LINE__, "P02_WFMS", "LINBurst_50DC_Per50us", /* */TMU_WAVEFORM_REPETITIVE, /*  */TMU_MEASURE_SE, /*  */50e-6, /**/100e-9, 4.0, 2.5, 1.0, /**/2.961e-5, /**/3.120e-5, /**/3.429e-5, /**/4.609e-6, /**/6.196e-6, /**/9.288e-6, /**/28.89e-6, /**/3.891e-6 },
                    { __LINE__, "P02_WFMS", "LINBurst_50DC_Per50us", /* */TMU_WAVEFORM_REPETITIVE, /*  */TMU_MEASURE_SE, /*  */50e-6, /* */20e-9, 4.0, 2.5, 1.0, /**/2.961e-5, /**/3.120e-5, /**/3.429e-5, /**/4.609e-6, /**/6.196e-6, /**/9.288e-6, /**/28.89e-6, /**/3.891e-6 },
                };

        ////////////////////////////////////////////////////////////////////////
        // Connect the DUT Pins to the WFMS sub-system
        DIGITAL.Connect(digitalPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(digitalPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(pins, TMU_DIRECT_TO_DUT);
        TMU.Initialize(pins);
        TMU.SetInvalidMeasureValue(pins, invalidMeasure);

        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        for (vector<ComplexPropDelayTestParams>::iterator it = params.begin(); it != params.end(); ++it)
        {
            ComplexPropDelayTestParams params = *it;
            ////////////////////////////////////////////////////////////////////
            // Setup  measure
            TMULevelStruct levels(numPins, params.Voh, params.Vmid, params.Vol);
            TMU.SetupWaveformMeasure(pins, params.measureMode, levels, levels, params.duration, params.rate, params.waveformType);

            ////////////////////////////////////////////////////////////////////
            /// Start Pattern Burst
            StringS burstName(params.burstName);
            dprintf("   Test %4d. Pattern burst \'%s\'\n", params.lineNo, (const char *) burstName);
            DLOG.DebugText("");

            ////////////////////////////////////////////////////////////////////
            /// Start TMU & Pattern
            DIGITAL.ConnectSyncRefs(burstName);
            VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "PatSyncRef"));
            TMU.Start(pins);
            DIGITAL.StartPattern(burstName);

            VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));
            DIGITAL.DisconnectSyncRefs();

            ////////////////////////////////////////////////////////////////////
            // Checking results
            PinML measurePins = params.measurePins;
            int numMeasurePins = measurePins.GetNumPins();

            // Rising Start Edge. 6 cases.
            {
                // Trl time average
                {
                    FloatM1D results;
                    FloatM1D expect(numMeasurePins, params.Trl - params.Trref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, results, expect));
                    VERBOSE_CHECK_CLOSE(measurePins, expect, results, expect * maxError, "PropDelay");
                }

                // Trm time average
                {
                    FloatM1D results;
                    FloatM1D expect(numMeasurePins, params.Trm - params.Trref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, results, expect));
                    VERBOSE_CHECK_CLOSE(measurePins, expect, results, expect * maxError, "PropDelay");
                }

                // Trh time average
                {
                    FloatM1D results;
                    FloatM1D expect(numMeasurePins, params.Trh - params.Trref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_INPUT, results, expect));
                    VERBOSE_CHECK_CLOSE(measurePins, expect, results, expect * maxError, "PropDelay");
                }

                // Tfh time average
                {
                    FloatM1D results;
                    FloatM1D expect(numMeasurePins, params.Tfh - params.Trref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_INPUT, results, expect));
                    VERBOSE_CHECK_CLOSE(measurePins, expect, results, expect * maxError, "PropDelay");
                }

                // Tfm time average
                {
                    FloatM1D results;
                    FloatM1D expect(numMeasurePins, params.Tfm - params.Trref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, results, expect));
                    VERBOSE_CHECK_CLOSE(measurePins, expect, results, expect * maxError, "PropDelay");
                }

                // Tfm time average
                {
                    FloatM1D results;
                    FloatM1D expect(numMeasurePins, params.Tfl - params.Trref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, results, expect));
                    VERBOSE_CHECK_CLOSE(measurePins, expect, results, expect * maxError, "PropDelay");
                }

            }

            // Falling Start Edge. 6 cases.
            {

                // Trl time average
                if (1)
                {
                    FloatM1D results;
                    FloatM1D expect(numMeasurePins, params.Trl - params.Tfref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, results, expect));
                    VERBOSE_CHECK_CLOSE(measurePins, expect, results, expect * maxError, "PropDelay");
                }

                // Trm time average
                {
                    FloatM1D results;
                    FloatM1D expect(numMeasurePins, params.Trm - params.Tfref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, results, expect));
                    VERBOSE_CHECK_CLOSE(measurePins, expect, results, expect * maxError, "PropDelay");
                }

                // Trh time average
                {
                    FloatM1D results;
                    FloatM1D expect(numMeasurePins, params.Trh - params.Tfref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_INPUT, results, expect));
                    VERBOSE_CHECK_CLOSE(measurePins, expect, results, expect * maxError, "PropDelay");
                }

                // Tfh time average
                {
                    FloatM1D results;
                    FloatM1D expect(numMeasurePins, params.Tfh - params.Tfref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_INPUT, results, expect));
                    VERBOSE_CHECK_CLOSE(measurePins, expect, results, expect * maxError, "PropDelay");
                }

                // Tfm time average
                {
                    FloatM1D results;
                    FloatM1D expect(numMeasurePins, params.Tfm - params.Tfref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, results, expect));
                    VERBOSE_CHECK_CLOSE(measurePins, expect, results, expect * maxError, "PropDelay");
                }

                // Tfl time average
                {
                    FloatM1D results;
                    FloatM1D expect(numMeasurePins, params.Tfl - params.Tfref);
                    VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, results, expect));
                    VERBOSE_CHECK_CLOSE(measurePins, expect, results, expect * maxError, "PropDelay");
                }
            }

            // fixture delay
            {
                FloatM1D iiResults;  // delay direction (i)nput to (i)nput
                FloatM1D ioResults;  // delay direction (i)nput to (o)utput
                FloatM1D expect(numMeasurePins, +1.1e-09 + 15e-9);

                for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    SITE siteNo = *siteItr;
                    if ((siteNo % 5) == 2) expect[siteNo][0] = +1.1e-09 + 20e-9;  // + fixture length
                }

                VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_INPUT, iiResults, FloatM1D(numMeasurePins, 0)));
                BREAKPOINT("GDT", 1);
                VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_OUTPUT, ioResults, FloatM1D(numMeasurePins, 0)));
                BREAKPOINT("GDT", 1);
                if (!isSim())
                {
                    VERBOSE_CHECK_CLOSE(measurePins, expect, (iiResults - ioResults) / 2, expect * maxError, "Fixture Delay");
                }

                VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_INPUT, iiResults, FloatM1D(numMeasurePins, 0)));
                BREAKPOINT("GDT", 1);
                VERBOSE(TMU.ReadMeasureDelayAverage(measurePins, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_OUTPUT, ioResults, FloatM1D(numMeasurePins, 0)));
                BREAKPOINT("GDT", 1);
                if (!isSim()) {
                    VERBOSE_CHECK_CLOSE(measurePins, expect, (iiResults - ioResults) / 2, expect * maxError, "Fixture Delay");
                }
            }

            DIGITAL.AbortPattern();
            BREAKPOINT("AfterTest", 1);
        }

        ////////////////////////////////////////////////////////////////////////
        /// Disconnect
        TMU.Disconnect(pins);
        DIGITAL.Disconnect(digitalPins, DIGITAL_DCL_TO_DUT);
    }
}

///////////////////////////////////////////////////////////////////////////////
//   Description of test                           |   Pass/Fail criteria using
//|x|Test starting of TMU using TRIGGER_IMMEDIATE  | Executed on all pins, verify results
//|x|Test starting of TMU using TRIGGER on SYSNREF | Executed on all pins, verify results
TEST(SimpleLINTest)
{
    PrintTestName(loadBoardTest && connectivityTest);

    const double period = 1e-4;   // 100us period
    const double resolution = 1e-6;   // 1us resolution
    const double invalidMeasure = 9999.0;
    PinML digitalPins = "BXX_WFMS+B_TREF";
    PinML pins = "P02_WFMS+P03_WFMS";

    int numPins = pins.GetNumPins();

////////////////////////////////////////////////////////////////////////////////
    if (1)
    {
        TMU.SetInvalidMeasureValue(pins, invalidMeasure);
        TMU.Initialize(pins);

        ///////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(digitalPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(digitalPins, DIGITAL_DRV_STATE_LOW);
        TMU.Connect(pins, TMU_DIRECT_TO_DUT);
        TMU.SetInvalidMeasureValue(pins, NAN);

        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        StringS burstName("LINBurst_50DC_Per100us");
        DLOG.DebugText("");

        ////////////////////////////////////////////////////////////////////////
        ///Setup
        TMULevelStruct LINSELevels(numPins, 3.5, 2.5, 1.5);
        TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, LINSELevels, LINSELevels, period, resolution, TMU_WAVEFORM_REPETITIVE);

        ////////////////////////////////////////////////////////////////////////
        /// Start TMU & Pattern
        DIGITAL.ConnectSyncRefs(burstName);
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "PatSyncRef");
        TMU.Start(pins);
        DIGITAL.StartPattern(burstName);

        VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));
        DIGITAL.DisconnectSyncRefs();

        // waveform count
        {
            UnsignedM1D results;
            UnsignedM1D expect(numPins, 100);

            VERBOSE(TMU.ReadMeasureWaveformCount(pins, results, expect));
            VERBOSE_CHECK(checkEqual(pins, expect, results));
        }

        // waveform sample rate
        {
            FloatS sampleRate;
            FloatM2D results;

            VERBOSE(TMU.ReadMeasureWaveform(pins, sampleRate, results, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pins, 1e-6, sampleRate, 10e-9, "Sample Rate");
        }

        // rise time average
        {
            FloatM1D results;
            FloatM1D expect(numPins, 2.8e-6);

            VERBOSE(TMU.ReadMeasureRiseTimeAverage(pins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect));
            VERBOSE_CHECK_CLOSE(pins, expect, results, results * maxError, "Rise Time");
        }

        // fall time average
        {
            FloatM1D results;
            FloatM1D expect(numPins, 2.8e-6);

            VERBOSE(TMU.ReadMeasureFallTimeAverage(pins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
            VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Fall Time");
        }

        // duty cycle average
        {
            FloatM1D results;
            FloatM1D expect(numPins, 50);

            VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, expect));
            VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Duty Cycle");
        }

        // pulse width average
        {
            FloatM1D results;
            FloatM1D expect(numPins, 5e-5);

            VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
            VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Pulse Width");
        }

        DIGITAL.AbortPattern();
        BREAKPOINT("AfterTest", 1);

        ////////////////////////////////////////////////////////////////////////
        /// Disconnect
        TMU.Disconnect(pins);
        DIGITAL.Disconnect(digitalPins, DIGITAL_DCL_TO_DUT);

    }
}

////////////////////////////////////////////////////////////////////////////////
//   Description of test                           |   Pass/Fail criteria using
//|x|Test Measure TMU using CPU start one site at  | Executed on all pins, verify results
//   a time
////////////////////////////////////////////////////////////////////////////////
TEST(SerializeLINTest)
{
    PrintTestName(loadBoardTest && connectivityTest);
    
    const double period = 1e-4;   // 100us period
    const double resolution = 1e-6;   // 1us resolution
    const double invalidMeasure = 9999.0;
    PinML digitalPins = "BXX_WFMS+B_TREF";
    PinML pins = "P02_WFMS+P03_WFMS";

    int numPins = pins.GetNumPins();

////////////////////////////////////////////////////////////////////////////////
    if (1)
    {
        TMU.SetInvalidMeasureValue(pins, invalidMeasure);
        TMU.Initialize(pins);

        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        StringS burstName("LINBurst_50DC_Per100us");
        DLOG.DebugText("");

        Sites savedSites = ActiveSites;

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            RunTime.SetActiveSites(*siteItr);

            ////////////////////////////////////////////////////////////////////
            DIGITAL.Connect(digitalPins, DIGITAL_DCL_TO_DUT);
            DIGITAL.SetDriveState(digitalPins, DIGITAL_DRV_STATE_LOW);

            VERBOSE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));

            ////////////////////////////////////////////////////////////////////
            ///Setup
            VERBOSE(TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct (numPins, 3.5, 2.5, 1.5), TMULevelStruct (numPins, 3.5, 2.5, 1.5), period, resolution, TMU_WAVEFORM_REPETITIVE));

            ////////////////////////////////////////////////////////////////////
            /// Start TMU & Pattern
            DIGITAL.ConnectSyncRefs(burstName);
            VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "PatSyncRef"));
            VERBOSE(TMU.Start(pins));
            VERBOSE(DIGITAL.StartPattern(burstName));

            VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));
            DIGITAL.DisconnectSyncRefs();
            DIGITAL.AbortPattern();

            ////////////////////////////////////////////////////////////////////
            /// Disconnect
            TMU.Disconnect(pins);
            DIGITAL.Disconnect(digitalPins, DIGITAL_DCL_TO_DUT);
        }

        RunTime.SetActiveSites(savedSites);

        // waveform count
        {
            UnsignedM1D results;
            UnsignedM1D expect(numPins, 100);

            VERBOSE(TMU.ReadMeasureWaveformCount(pins, results, expect));
            VERBOSE_CHECK(checkEqual(pins, expect, results));
        }

        // waveform sample rate
        {
            FloatS sampleRate;
            FloatM2D results;

            VERBOSE(TMU.ReadMeasureWaveform(pins, sampleRate, results, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pins, 1e-6, sampleRate, 10e-9, "Sample Rate");
        }

        // rise time average
        {
            FloatM1D results;
            FloatM1D expect(numPins, 2.8e-6);

            VERBOSE(TMU.ReadMeasureRiseTimeAverage(pins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect));
            VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Rise Time");
        }

        // fall time average
        {
            FloatM1D results;
            FloatM1D expect(numPins, 2.8e-6);

            VERBOSE(TMU.ReadMeasureFallTimeAverage(pins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
            VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Fall Time");
        }

        // duty cycle average
        {
            FloatM1D results;
            FloatM1D expect(numPins, 50);

            VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, expect));
            VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Duty Cycle");
        }

        // pulse width average
        {
            FloatM1D results;
            FloatM1D expect(numPins,  5e-5);

            VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
            VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Pulse Width");
        }

        BREAKPOINT("AfterTest", 1);
    }
}

////////////////////////////////////////////////////////////////////////////////
//   Description of test                           |   Pass/Fail criteria using
//|x|Test with various resolution and periods      | 
//|x|Test Measure TMU using TRIGGER_IMMEDIATE      | Executed on all pins, verify results
//|x|Test Measure TMU using TRIGGER on SYNCREF     | Executed on all pins, verify results 
TEST(ComplexSingleEndedLINTest)
{
    PrintTestName(loadBoardTest && connectivityTest);

    const double invalidMeasure = 9999.0;
    PinML digitalPins = "BXX_WFMS+B_TREF";
    PinML pins = "P02_WFMS+P03_WFMS";

    int numPins = pins.GetNumPins();

////////////////////////////////////////////////////////////////////////////////
    if (1)
    {
        struct PinExpect
        {
            const double expRT;     // expected rise time
            const double expFT;     // expected fall time
            const double expDC;     // expected duty cycle
            const double expPW;     // expected pulse width
        };
        struct TestStruct
        {
            int lineNo;           // line number parameters are defined
            const char* burstName;  // pattern/burst
            const double capPer;    // waveform period
            const int numPer;    // num waveform periods
            const double capRes;    // capture resolution
            const uint32_t expCnt;  // expected sample count
            const double expSR;         // expected sample rate
            const PinExpect expLIN;     // expect data for LIN pins
        } TestData[] = {  //
//                                        burstName,     capPer,  numPer,     capRes,   expCnt,      expSR, {      expRT,      expFT,    expDC,      expPW }
//                          -----------------------,    -------,  ------,    -------,   ------,    -------, {      -----,      -----,    -----,      ----- }
                { __LINE__, "LINBurst_50DC_Per50us", /*  */50e-6, /* */4, /**/100e-9, /* */500, /**/100e-9, { /**/4.5e-6, /**/4.55e-6, /**/40, /**/2.5e-5 } },
                { __LINE__, "LINBurst_50DC_Per100us", /**/100e-6, /* */2, /**/100e-9, /**/1000, /**/100e-9, { /**/4.5e-6, /**/4.55e-6, /**/45, /**/5.0e-5 } },
                { __LINE__, "LINBurst_50DC_Per150us", /**/150e-6, /* */3, /**/100e-9, /**/1500, /**/100e-9, { /**/4.5e-6, /**/4.55e-6, /**/47, /**/7.5e-5 } },
                { __LINE__, "LINBurst_50DC_Per200us", /**/200e-6, /* */1, /**/100e-9, /**/2000, /**/100e-9, { /**/4.5e-6, /**/4.55e-6, /**/48, /**/1.0e-4 } },
                { __LINE__, "LINBurst_50DC_Per400us", /**/400e-6, /* */1, /**/100e-9, /**/4000, /**/100e-9, { /**/4.5e-6, /**/4.55e-6, /**/49, /**/2.0e-4 } },
                //            // Tests with extended period using X alias
                { __LINE__, "LINBurst_ExtTime_2_0", /*  */100e-6, /* */6, /**/100e-9, /**/1000, /**/100e-9, { /**/2.6e-5, /**/2.60e-5, /**/24, /**/5.0e-5 } },
                { __LINE__, "LINBurst_ExtTime_3_0", /*  */150e-6, /* */4, /**/100e-9, /**/1500, /**/100e-9, { /**/5.1e-5, /**/5.00e-5, /**/16, /**/7.5e-5 } },
                //            // Tests with non multiple of 20ns capRes (non 100ns resolution)
                { __LINE__, "LINBurst_50DC_Per50us", /*  */50e-6, /* */9, /* */90e-9, /* */625, /* */80e-9, { /**/4.6e-6, /**/4.55e-6, /**/41, /**/2.5e-5 } },
                { __LINE__, "LINBurst_50DC_Per50us", /*  */50e-6, /* */1, /**/125e-9, /* */417, /**/120e-9, { /**/4.6e-6, /**/4.55e-6, /**/41, /**/2.5e-5 } },
                { __LINE__, "LINBurst_50DC_Per50us", /*  */50e-6, /* */5, /* */40e-9, /**/1250, /* */40e-9, { /**/4.6e-6, /**/4.55e-6, /**/41, /**/2.5e-5 } },
        };

        int numTests = sizeof(TestData) / sizeof(TestData[0]);

        ////////////////////////////////////////////////////////////////////////
        // Connect the DUT Pins to the WFMS sub-system

        DIGITAL.Connect(digitalPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(digitalPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(pins, TMU_DIRECT_TO_DUT);
        TMU.Initialize(pins);
        TMU.SetInvalidMeasureValue(pins, invalidMeasure);

        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        for (int testNo = 0; testNo < numTests; ++testNo)
        {
            ////////////////////////////////////////////////////////////////////
            // Setup Measure
            VERBOSE(TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 4.0, 2.5, 1.0), TMULevelStruct(numPins, 4.0, 2.5, 1.0), TestData[testNo].capPer * TestData[testNo].numPer, TestData[testNo].capRes, TMU_WAVEFORM_REPETITIVE, TestData[testNo].numPer));

            ////////////////////////////////////////////////////////////////////
            //
            StringS burstName(TestData[testNo].burstName);
            dprintf("   Test %4d. Pattern burst \'%s\'\n", TestData[testNo].lineNo, (const char *) burstName);
            DLOG.DebugText("");

            ////////////////////////////////////////////////////////////////////
            /// Setup TMU, start TMU and pattern
            DIGITAL.ConnectSyncRefs(burstName);
            VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "PatSyncRef"));
            VERBOSE(TMU.Start(pins));
            VERBOSE(DIGITAL.StartPattern(burstName));

            VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));
            DIGITAL.DisconnectSyncRefs();

            // waveform count
            {
                UnsignedM1D results;
                UnsignedM1D expect(numPins, TestData[testNo].expCnt * TestData[testNo].numPer);

                VERBOSE(TMU.ReadMeasureWaveformCount(pins, results, expect));
                VERBOSE_CHECK(checkEqual(pins, expect, results));
            }

            // waveform sample rate
            {
                FloatS sampleRate;
                FloatM2D results;

                VERBOSE(TMU.ReadMeasureWaveform(pins, sampleRate, results, UTL_VOID));
                VERBOSE_CHECK_CLOSE(pins, TestData[testNo].expSR, sampleRate, 10e-9, "Sample Rate");
            }

            // rise time average
            {
                FloatM1D results;
                FloatM1D expect(numPins, TestData[testNo].expLIN.expRT);

                VERBOSE(TMU.ReadMeasureRiseTimeAverage(pins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect));
                VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Rise time");
            }

            // fall time average
            {
                FloatM1D results;
                FloatM1D expect(numPins, TestData[testNo].expLIN.expFT);

                VERBOSE(TMU.ReadMeasureFallTimeAverage(pins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Fall Time");
            }

            // duty cycle average
            {
                FloatM1D results;
                FloatM1D expect(numPins, TestData[testNo].expLIN.expDC);

                VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, expect));
                VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Duty Cycle");
            }

            // pulse width average
            {
                FloatM1D results;
                FloatM1D expect(numPins, TestData[testNo].expLIN.expPW);

                VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Pulse Width");
            }

            DIGITAL.AbortPattern();
            BREAKPOINT("AfterTest", 1);
        }

        ////////////////////////////////////////////////////////////////////////
        /// Disconnect
        TMU.Disconnect(pins);
        DIGITAL.Disconnect(digitalPins, DIGITAL_DCL_TO_DUT);
    }

}

////////////////////////////////////////////////////////////////////////////////
//   Description of test                           |   Pass/Fail criteria using
//| |Test starting of TMU using TRIGGER_IMMEDIATE  | Executed on all pins, verify results
//|x|Test starting of TMU using TRIGGER on SYSNREF | Executed on all pins, verify results
TEST(SimpleCANTest)
{
    PrintTestName(loadBoardTest && connectivityTest);

    PinML digitalPins = "BXX_WFMS+B_TREF";
    PinML evenPins = "P00_WFMS";
    PinML oddPins = "P01_WFMS";
    PinML pins = evenPins + oddPins;

    int numPins = pins.GetNumPins();
    int numEvenPins = evenPins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    if (1)
    {
        TMU.Initialize(pins);
        TMU.SetInvalidMeasureValue(pins, 9999.0);

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(digitalPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(digitalPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(pins, TMU_DIRECT_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        StringS burstName("CANBurst_50DC_Per1us");

        ////////////////////////////////////////////////////////////////////////
        // Captures signal and takes measurements
        {
            DLOG.DebugText("");

            VERBOSE(TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 4.0, 2.5, 1.0), TMULevelStruct(numPins, 4.0, 2.5, 1.0), 1000e-9, 20e-9, TMU_WAVEFORM_REPETITIVE));

            ////////////////////////////////////////////////////////////////////
            /// Start TMU and  pattern
            DIGITAL.ConnectSyncRefs(burstName);
            TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "PatSyncRef");
            TMU.Start(pins);
            DIGITAL.StartPattern(burstName);
            VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));
            DIGITAL.DisconnectSyncRefs();

            // waveform count
            {
                UnsignedM1D results;
                UnsignedM1D expect(numPins, 1000e-9 / 20e-9);

                VERBOSE(TMU.ReadMeasureWaveformCount(pins, results, expect));
                VERBOSE_CHECK(checkEqual(pins, expect, results));
            }

            // waveform sample rate
            {
                FloatS sampleRate;
                FloatM2D results;

                VERBOSE(TMU.ReadMeasureWaveform(pins, sampleRate, results, UTL_VOID));
                VERBOSE_CHECK_CLOSE(pins, 2e-8, sampleRate, 10e-9, "Sample Rate");
            }

            //  rise time average
            {
                FloatM1D results;
                FloatM1D expect(numPins, 1.1e-7);

                VERBOSE(TMU.ReadMeasureRiseTimeAverage(pins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect));
                VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Rise Time");
            }

            //fall time  average
            {
                FloatM1D results;
                FloatM1D expect(numPins, 1.1e-7);

                VERBOSE(TMU.ReadMeasureFallTimeAverage(pins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Fall Time");
            }

            // duty cycle average
            {
                FloatM1D results;
                FloatM1D expect(numPins, 50);

                VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Duty Cycle");
            }

            // pulse width average
            {
                FloatM1D results;
                FloatM1D expect(numPins, 5e-7);

                VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Pulse Width");
            }
        }
        DIGITAL.AbortPattern();
        BREAKPOINT("AfterTest", 1);

        ////////////////////////////////////////////////////////////////////////
        // Changes setup and takes measurements without recapturing test signal.
        {
            DLOG.DebugText("");

            VERBOSE(TMU.SetupWaveformMeasure(evenPins, TMU_MEASURE_DIFF, TMULevelStruct(numEvenPins, +4.0, 1.0, -3.0), TMULevelStruct(numEvenPins, +4.0, 1.0, -3.0), 1000e-9, 20e-9, TMU_WAVEFORM_REPETITIVE));

            // rise time average
            {
                FloatM1D results;
                FloatM1D expect(numEvenPins, 1.80e-7);

                VERBOSE(TMU.ReadMeasureRiseTimeAverage(evenPins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect));
                VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Rise Time");
            }

            // fall time average
            {
                FloatM1D results;
                FloatM1D expect(numEvenPins, 1.25e-7);

                VERBOSE(TMU.ReadMeasureFallTimeAverage(evenPins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Fall Time");
            }

            // duty cycle average
            {
                FloatM1D results;
                FloatM1D expect(numEvenPins, 50);

                VERBOSE(TMU.ReadMeasureDutyCycleAverage(evenPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Duty Cycle");
            }

            // pulse width average
            {
                FloatM1D results;
                FloatM1D expect(numEvenPins, 4.5e-7);

                VERBOSE(TMU.ReadMeasurePulseWidthAverage(evenPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Pulse Width");
            }
        }

        BREAKPOINT("AfterTest", 1);

        ////////////////////////////////////////////////////////////////////////
        /// Disconnect
        TMU.Disconnect(pins);
        DIGITAL.Disconnect(digitalPins, DIGITAL_DCL_TO_DUT);
    }
}

////////////////////////////////////////////////////////////////////////////////
//   Description of test                           |   Pass/Fail criteria using
//|x|Test Measure TMU using CPU start one site at  | Executed on all pins, verify results
//   a time
////////////////////////////////////////////////////////////////////////////////
TEST(SerializeCANTest)
{
    PrintTestName(loadBoardTest && connectivityTest);

    const double period = 1000e-9;          // 1000 ns period
    const double resolution = 20e-9;            // 20 ns resolution
    const double invalidMeasure = 9999.0;
    PinML digitalPins = "BXX_WFMS+B_TREF";
    PinML evenPins = "P00_WFMS";
    PinML oddPins = "P01_WFMS";
    PinML pins = evenPins + oddPins;

    int numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////////
    if (1)
    {

        TMU.SetInvalidMeasureValue(pins, invalidMeasure);
        TMU.Initialize(pins);

        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        StringS burstName("CANBurst_50DC_Per1us");
        DLOG.DebugText("");

        ////////////////////////////////////////////////////////////////////////
        //
        Sites savedSites = ActiveSites;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            RunTime.SetActiveSites(*siteItr);

            ////////////////////////////////////////////////////////////////
            DIGITAL.Connect(digitalPins, DIGITAL_DCL_TO_DUT);
            DIGITAL.SetDriveState(digitalPins, DIGITAL_DRV_STATE_LOW);

            TMU.Connect(pins, TMU_DIRECT_TO_DUT);
            DIGITAL.SetDriveState(digitalPins, DIGITAL_DRV_STATE_LOW);

            ////////////////////////////////////////////////////////////////
            // Setup  measure
            TMULevelStruct levels(numPins, 4.0, 2.5, 1.0);
            TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, levels, levels, period, resolution, TMU_WAVEFORM_REPETITIVE);

            ////////////////////////////////////////////////////////////////
            // Start TMU  & Pattern
            DIGITAL.ConnectSyncRefs(burstName);
            TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "PatSyncRef");

            TMU.Start(pins);
            DIGITAL.StartPattern(burstName);

            VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));
            DIGITAL.DisconnectSyncRefs();
            DIGITAL.AbortPattern();

            ////////////////////////////////////////////////////////////////////////
            /// Disconnect
            TMU.Disconnect(pins);
            DIGITAL.Disconnect(digitalPins, DIGITAL_DCL_TO_DUT);
        }

        RunTime.SetActiveSites(savedSites);

        //
        {
            UnsignedM1D results;
            UnsignedM1D expect(numPins, period / resolution);

            VERBOSE(TMU.ReadMeasureWaveformCount(pins, results, expect));
            VERBOSE_CHECK(checkEqual(pins, expect, results));
        }

        //
        {
            FloatS sampleRate;
            FloatM2D results;

            VERBOSE(TMU.ReadMeasureWaveform(pins, sampleRate, results, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pins, 2e-8, sampleRate, 10e-9, "Sample Rate");
        }

        // rise time average
        {
            FloatM1D results;
            FloatM1D expect(numPins, 1.1e-7);

            VERBOSE(TMU.ReadMeasureRiseTimeAverage(pins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect));
            VERBOSE_CHECK_CLOSE(pins, expect, results, results * maxError, "Rise Time");
        }

        // fall time average
        {
            FloatM1D results;
            FloatM1D expect(numPins, 1.1e-7);

            VERBOSE(TMU.ReadMeasureFallTimeAverage(pins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
            VERBOSE_CHECK_CLOSE(pins, expect, expect, results * maxError, "Rise Time");
        }

        // duty cycle average
        {
            FloatM1D results;
            FloatM1D expect(numPins, 50);

            VERBOSE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, expect));
            VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Duty Cycle");
        }

        // pulse width average
        {
            FloatM1D results;
            FloatM1D expect(numPins, 5e-7);

            VERBOSE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
            VERBOSE_CHECK_CLOSE(pins, expect, results, expect * maxError, "Pulse Width");
        }

        BREAKPOINT("AfterTest", 1);
    }

}

////////////////////////////////////////////////////////////////////////////////
//   Description of test                           |   Pass/Fail criteria using
//|x|Test starting of TMU using TRIGGER_IMMEDIATE  | Executed on all pins, verify results
//|x|Test starting of TMU using TRIGGER on SYSNREF | Executed on all pins, verify results
TEST(ComplexSingleEndedCANTest)
{
    PrintTestName(loadBoardTest && connectivityTest);

    const double invalidMeasure = 9999.0;

    PinML digitalPins = "BXX_WFMS+B_TREF";
    PinML evenPins = "P00_WFMS";
    PinML oddPins = "P01_WFMS";
    PinML pins = evenPins + oddPins;

    int numPins = pins.GetNumPins();
    int numEvenPins = evenPins.GetNumPins();
    int numOddPins = oddPins.GetNumPins();

////////////////////////////////////////////////////////////////////////////////
    if (1)
    {
        struct PinExpect
        {
            const double expRT;     // expect rise time
            const double expFT;     // expect fall time
            const double expDC;     // expect duty cycle
            const double expPW;     // expect pulse width
        };
        struct TestStruct
        {
            int lineNo;           // line number parameters are defined
            const char* burstName;  // pattern/burst
            const double capPer;    // capture duration
            const double capRes;    // capture resolution
            const uint32_t expCnt;    // expect sample count
            const double expSR;     // expect sample rate
            const PinExpect evenPins;   // expect data for CANH pins
            const PinExpect oddPins;   // expect data for CANL pins
        } TestData[] = {  //
//                                                                                               { ----------------------- CanH ---------------- }, { ----------------------- CanL ------------------ }
//                                       burstName,      capPer,    capRes,   expCnt,     expSR, {       expRT,       expFT,    expDC,     expPW }, {       expRT,       expFT,    expDC,       expPW }
//                          ----------------------,     -------,   -------,   ------,   -------, {       -----,       -----,    -----,     ----- }, {       -----,       -----,    -----,       ----- }
                { __LINE__, "CANBurst_50DC_Per1us", /**/1000e-9, /**/20e-9, /*  */50, /**/20e-9, { /**/1.15e-7, /**/1.15e-7, /**/38, /**/5.00e-7 }, { /**/1.15e-7, /**/1.15e-7, /**/38, /**/5.00e-7 } },
                { __LINE__, "CANBurst_50DC_Per2us", /**/2000e-9, /**/20e-9, /* */100, /**/20e-9, { /**/1.15e-7, /**/1.15e-7, /**/44, /**/1.00e-6 }, { /**/1.15e-7, /**/1.15e-7, /**/44, /**/1.00e-6 } },
                { __LINE__, "CANBurst_50DC_Per3us", /**/3000e-9, /**/20e-9, /* */150, /**/20e-9, { /**/1.15e-7, /**/1.15e-7, /**/47, /**/1.50e-6 }, { /**/1.15e-7, /**/1.15e-7, /**/47, /**/1.50e-6 } },
                { __LINE__, "CANBurst_50DC_Per4us", /**/4000e-9, /**/20e-9, /* */200, /**/20e-9, { /**/1.15e-7, /**/1.15e-7, /**/48, /**/2.00e-6 }, { /**/1.15e-7, /**/1.15e-7, /**/48, /**/2.00e-6 } },
                { __LINE__, "CANBurst_50DC_Per8us", /**/8000e-9, /**/20e-9, /* */400, /**/20e-9, { /**/1.15e-7, /**/1.15e-7, /**/48, /**/4.00e-6 }, { /**/1.15e-7, /**/1.15e-7, /**/48, /**/4.00e-6 } },
                { __LINE__, "CANBurst_40DC_Per1us", /**/1000e-9, /**/20e-9, /*  */50, /**/20e-9, { /**/1.15e-7, /**/1.15e-7, /**/28, /**/4.00e-7 }, { /**/1.15e-7, /**/1.15e-7, /**/48, /**/6.00e-7 } },
                { __LINE__, "CANBurst_60DC_Per1us", /**/1000e-9, /**/20e-9, /*  */50, /**/20e-9, { /**/1.15e-7, /**/1.15e-7, /**/48, /**/5.80e-7 }, { /**/1.15e-7, /**/1.15e-7, /**/28, /**/3.70e-7 } },
                //            // Tests with extended period using X alias
                { __LINE__, "CANBurst_ExtTime_2_0", /**/2000e-9, /**/20e-9, /* */100, /**/20e-9, { /**/5.40e-7, /**/5.30e-7, /**/23, /**/1.00e-6 }, { /**/5.40e-7, /**/5.30e-7, /**/23, /**/1.00e-6 } },
                { __LINE__, "CANBurst_ExtTime_3_0", /**/3000e-9, /**/20e-9, /* */150, /**/20e-9, { /**/1.00e-6, /**/1.00e-6, /**/15, /**/1.55e-6 }, { /**/1.00e-6, /**/1.00e-6, /**/15, /**/1.55e-6 } },
                //            // Tests with non multiple of 20ns capRes
                { __LINE__, "CANBurst_50DC_Per1us", /**/1000e-9, /**/30e-9, /*  */50, /**/20e-9, { /**/1.15e-7, /**/1.15e-7, /**/39, /**/4.70e-7 }, { /**/1.15e-7, /**/1.15e-7, /**/39, /**/4.70e-7 } },
                { __LINE__, "CANBurst_50DC_Per1us", /**/1000e-9, /**/40e-9, /*  */25, /**/40e-9, { /**/1.15e-7, /**/1.15e-7, /**/39, /**/4.70e-7 }, { /**/1.15e-7, /**/1.15e-7, /**/39, /**/4.70e-7 } },
                { __LINE__, "CANBurst_50DC_Per1us", /**/1000e-9, /**/10e-9, /**/1000, /* */1e-9, { /**/1.15e-7, /**/1.15e-7, /**/39, /**/4.70e-7 }, { /**/1.15e-7, /**/1.15e-7, /**/39, /**/4.70e-7 } },
        };
        int numTests = sizeof(TestData) / sizeof(TestData[0]);

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(digitalPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(digitalPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(pins, TMU_DIRECT_TO_DUT);
        TMU.Initialize(pins);
        TMU.SetInvalidMeasureValue(pins, invalidMeasure);

        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        for (int testNo = 0; testNo < numTests; ++testNo)
        {
            ////////////////////////////////////////////////////////////////
            // Setup  measure
            TMULevelStruct CANH_SELevels(evenPins.GetNumPins(), +4.0, +2.5, +1.0);
            TMULevelStruct CANL_SELevels(oddPins.GetNumPins(), +4.0, +2.5, +1.0);

            TMU.SetupWaveformMeasure(evenPins, TMU_MEASURE_SE, CANH_SELevels, CANH_SELevels, TestData[testNo].capPer, TestData[testNo].capRes, TMU_WAVEFORM_REPETITIVE);
            TMU.SetupWaveformMeasure(oddPins, TMU_MEASURE_SE, CANL_SELevels, CANL_SELevels, TestData[testNo].capPer, TestData[testNo].capRes, TMU_WAVEFORM_REPETITIVE);

            ////////////////////////////////////////////////////////////////
            /// Start Pattern Burst
            StringS burstName(TestData[testNo].burstName);
            dprintf("   Test %4d. Pattern burst \'%s\'\n", TestData[testNo].lineNo, (const char *) burstName);
            DLOG.DebugText("");

            ////////////////////////////////////////////////////////////////
            /// Start TMU & Pattern
            DIGITAL.StartPattern(burstName);
            TMU.Start(pins);
            TMU.Wait(pins);

            // waveform count
            {
                UnsignedM1D results;
                UnsignedM1D expect(numPins, TestData[testNo].expCnt);

                VERBOSE(TMU.ReadMeasureWaveformCount(pins, results, expect));
                VERBOSE_CHECK(checkEqual(pins, expect, results));
            }

            //  waveform sample rate
            {
                FloatS sampleRate;
                FloatM2D results;

                VERBOSE(TMU.ReadMeasureWaveform(pins, sampleRate, results, UTL_VOID));
                VERBOSE_CHECK_CLOSE(pins, TestData[testNo].expSR, sampleRate, 1e-12, "Sample Rate");
            }

            // rise time average
            {
                FloatM1D results;
                FloatM1D expect(numEvenPins, TestData[testNo].evenPins.expRT);

                VERBOSE(TMU.ReadMeasureRiseTimeAverage(evenPins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect));
                VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Rise Time");
            }

            // fall time average
            {
                FloatM1D results;
                FloatM1D expect(numEvenPins, TestData[testNo].evenPins.expFT);

                VERBOSE(TMU.ReadMeasureFallTimeAverage(evenPins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Fall Time");
            }

            // duty cycle average
            {
                FloatM1D results;
                FloatM1D expect(numEvenPins, TestData[testNo].evenPins.expDC);

                VERBOSE(TMU.ReadMeasureDutyCycleAverage(evenPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, expect));
                VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Duty Cycle");
            }

            // pulse width average
            {
                FloatM1D results;
                FloatM1D expect(numEvenPins, TestData[testNo].evenPins.expPW);

                VERBOSE(TMU.ReadMeasurePulseWidthAverage(evenPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Pulse Width");
            }

            // rise time average
            {
                FloatM1D results;
                FloatM1D expect(numOddPins, TestData[testNo].evenPins.expRT);

                VERBOSE(TMU.ReadMeasureRiseTimeAverage(oddPins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect));
                VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Rise Time");
            }

            // fall time average
            {
                FloatM1D results;
                FloatM1D expect(numOddPins, TestData[testNo].oddPins.expFT);

                VERBOSE(TMU.ReadMeasureFallTimeAverage(oddPins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Fall Time");
            }

            // duty cycle average
            {
                FloatM1D results;
                FloatM1D expect(numOddPins, TestData[testNo].oddPins.expDC);

                VERBOSE(TMU.ReadMeasureDutyCycleAverage(oddPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, expect));
                VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Duty Cycle");
            }

            // pulse width average
            {
                FloatM1D results;
                FloatM1D expect(numOddPins, TestData[testNo].oddPins.expPW);

                VERBOSE(TMU.ReadMeasurePulseWidthAverage(oddPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK(checkClose(oddPins, expect, results, expect * maxError));
            }

            DIGITAL.AbortPattern();

            BREAKPOINT("AfterTest", 1);
        }

        ////////////////////////////////////////////////////////////////////////
        /// Disconnect
        TMU.Disconnect(pins);
        DIGITAL.Disconnect(digitalPins, DIGITAL_DCL_TO_DUT);

    }
}

////////////////////////////////////////////////////////////////////////////////
//   Description of test                           |   Pass/Fail criteria using
//|x|Test starting of TMU using TRIGGER_IMMEDIATE  | Executed on all pins, verify results
//| |Test starting of TMU using TRIGGER on SYSNREF | Executed on all pins, verify results
TEST(ComplexDifferentialCANTest)
{
    PrintTestName(loadBoardTest && connectivityTest);

    const double invalidMeasure = 9999.0;

    PinML digitalPins = "BXX_WFMS+B_TREF";
    PinML evenPins = "P00_WFMS";
    PinML oddPins = "P01_WFMS";
    PinML pins = evenPins + oddPins;

    int numPins = pins.GetNumPins();
    int numEvenPins = evenPins.GetNumPins();
    int numOddPins = oddPins.GetNumPins();

////////////////////////////////////////////////////////////////////////////////
    if (1)
    {
        struct PinExpect
        {
            const double expRT;     // expected rise time
            const double expFT;     // expected fall time
            const double expDC;     // expected duty cycle
            const double expPW;     // expected pulse width
        };
        struct TestStruct
        {
            int lineNo;           // line number parameters are defined
            const char* burstName;  // pattern/burst
            const double capPer;    // capture duration
            const int numPer;    // num waveform periods
            const double capRes;    // capture resolution
            const uint32_t expCnt;    // expected sample count
            const double expSR;     // expected sample rate
            const PinExpect evenPins;   // expect data for CANH pins
            const PinExpect oddPins;   // expect data for CANL pins
        };

        TestStruct TestData[] = {  //
//                                                                                                       | ------------------------ CanH ----------------- |  | --------------------- CanL -------------------- |
//                                       burstName       capPer  numPer     capRes    expCnt      expSR  |      expRT         expFT     expDC        expPW |  |       expRT        expFT     expDC        expPW |
                { __LINE__, "CANBurst_50DC_Per1us", /**/1000e-9, /* */1, /**/20e-9, /*  */50, /**/20e-9, { /* */1.80e-7, /**/1.25e-7, /* */50, /* */4.5e-7 }, { /**/1.25e-7, /* */1.8e-7, /*  */50, /* */5.5e-7 } },
                { __LINE__, "CANBurst_50DC_Per2us", /**/2000e-9, /* */2, /**/20e-9, /* */100, /**/20e-9, { /* */1.80e-7, /**/1.25e-7, /* */50, /*  */10e-7 }, { /**/1.25e-7, /* */1.8e-7, /*  */50, /*  */10e-7 } },
                { __LINE__, "CANBurst_50DC_Per3us", /**/3000e-9, /* */3, /**/20e-9, /* */150, /**/20e-9, { /* */1.80e-7, /**/1.25e-7, /* */50, /*  */15e-7 }, { /**/1.25e-7, /* */1.8e-7, /*  */50, /*  */15e-7 } },
                { __LINE__, "CANBurst_50DC_Per4us", /**/4000e-9, /* */4, /**/20e-9, /* */200, /**/20e-9, { /* */1.80e-7, /**/1.25e-7, /* */50, /*  */20e-7 }, { /**/1.25e-7, /* */1.8e-7, /*  */50, /*  */20e-7 } },
                { __LINE__, "CANBurst_50DC_Per8us", /**/8000e-9, /* */8, /**/20e-9, /* */400, /**/20e-9, { /* */1.80e-7, /**/1.25e-7, /* */50, /*  */40e-7 }, { /**/1.25e-7, /* */1.8e-7, /*  */50, /*  */40e-7 } },
                { __LINE__, "CANBurst_40DC_Per1us", /**/1000e-9, /**/15, /**/20e-9, /*  */50, /**/20e-9, { /* */1.80e-7, /**/1.25e-7, /* */37, /* */3.7e-7 }, { /**/1.25e-7, /* */1.8e-7, /*  */63, /* */6.3e-7 } },
                { __LINE__, "CANBurst_60DC_Per1us", /**/1000e-9, /* */1, /**/20e-9, /*  */50, /**/20e-9, { /* */1.80e-7, /**/1.25e-7, /* */60, /* */5.5e-7 }, { /**/1.25e-7, /* */1.8e-7, /*  */40, /* */4.5e-7 } },

                // Tests with extended period using X alias
                { __LINE__, "CANBurst_ExtTime_2_0", /**/2000e-9, /**/12, /**/20e-9, /* */100, /**/20e-9, { /* */5.90e-7, /* */5.6e-7, /* */30, /* */9.5e-7 }, { /* */5.6e-7, /* */5.9e-7, /*  */70, /**/1.05e-6 } },
                { __LINE__, "CANBurst_ExtTime_3_0", /**/3000e-9, /* */3, /**/20e-9, /* */150, /**/20e-9, { /* */1.00e-6, /* */1.0e-6, /* */20, /**/15.0e-7 }, { /* */1.0e-6, /* */1.0e-6, /*  */80, /* */1.5e-6 } },

                // Tests with non multiple of 20ns capRes
                { __LINE__, "CANBurst_50DC_Per1us", /**/1000e-9, /* */1, /**/30e-9, /*  */50, /**/20e-9, { /**/1.70e-07, /**/1.40e-7, /* */46, /**/4.4e-7 }, { /**/1.40e-7, /**/1.70e-07, /*  */53, /* */5.6e-7 } },
                { __LINE__, "CANBurst_50DC_Per1us", /**/1000e-9, /* */1, /**/40e-9, /*  */25, /**/40e-9, { /**/1.70e-07, /**/1.40e-7, /* */46, /**/4.4e-7 }, { /**/1.40e-7, /**/1.70e-07, /*  */53, /* */5.6e-7 } },
                { __LINE__, "CANBurst_50DC_Per1us", /**/1000e-9, /* */7, /**/10e-9, /**/1000, /* */1e-9, { /**/1.70e-07, /**/1.40e-7, /* */46, /**/4.4e-7 }, { /**/1.40e-7, /**/1.70e-07, /*  */53, /* */5.6e-7 } },
        };

        int numTests = sizeof(TestData) / sizeof(TestData[0]);

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(digitalPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(digitalPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(pins, TMU_DIRECT_TO_DUT);
        TMU.Initialize(pins);
        TMU.SetInvalidMeasureValue(pins, invalidMeasure);

        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");

        for (int testNo = 0; testNo < numTests; ++testNo)
        {
            TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);

            ////////////////////////////////////////////////////////////////
            // Setup  measure
            TMULevelStruct evenPinLevels(evenPins.GetNumPins(), +4.0, 1.0, -3.0);
            TMULevelStruct oddPinLevels(oddPins.GetNumPins(), +3.0, -1.0, -4.0);
            TMU.SetupWaveformMeasure(evenPins, TMU_MEASURE_DIFF, evenPinLevels, evenPinLevels, TestData[testNo].capPer * TestData[testNo].numPer, TestData[testNo].capRes, TMU_WAVEFORM_REPETITIVE, TestData[testNo].numPer);
            TMU.SetupWaveformMeasure(oddPins, TMU_MEASURE_DIFF, oddPinLevels, oddPinLevels, TestData[testNo].capPer * TestData[testNo].numPer, TestData[testNo].capRes, TMU_WAVEFORM_REPETITIVE, TestData[testNo].numPer);

            ////////////////////////////////////////////////////////////////
            StringS burstName(TestData[testNo].burstName);
            dprintf("   Test %4d. Pattern burst \'%s\'\n", TestData[testNo].lineNo, (const char *) burstName);
            DLOG.DebugText("");

            ////////////////////////////////////////////////////////////////
            /// Start TMU & Pattern
            DIGITAL.StartPattern(burstName);
            TMU.Start(pins);
            TMU.Wait(pins);

            // waveform count
            {
                UnsignedM1D results;
                UnsignedM1D expect(numPins, TestData[testNo].expCnt * TestData[testNo].numPer);

                VERBOSE(TMU.ReadMeasureWaveformCount(pins, results, expect));
                VERBOSE_CHECK(checkEqual(pins, expect, results));
            }

            // waveform sample rate
            {
                FloatS sampleRate;
                FloatM2D results;

                VERBOSE(TMU.ReadMeasureWaveform(pins, sampleRate, results, UTL_VOID));
                VERBOSE_CHECK_CLOSE(pins, TestData[testNo].expSR, sampleRate, 1e-12, "Sample Rate");
            }

            // rise time average
            {
                FloatM1D results;
                FloatM1D expect(numEvenPins, TestData[testNo].evenPins.expRT);

                VERBOSE(TMU.ReadMeasureRiseTimeAverage(evenPins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect));
                VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Rise Time");
            }

            // fall time average
            {
                FloatM1D results;
                FloatM1D expect(numEvenPins, TestData[testNo].evenPins.expFT);

                VERBOSE(TMU.ReadMeasureFallTimeAverage(evenPins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Fall Time");
            }

            // duty cycle average
            {
                FloatM1D results;
                FloatM1D expect(numEvenPins, TestData[testNo].evenPins.expDC);

                VERBOSE(TMU.ReadMeasureDutyCycleAverage(evenPins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, results, expect));
                VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Duty Cycle");
            }

            // pulse width average
            {
                FloatM1D results;
                FloatM1D expect(numEvenPins, TestData[testNo].evenPins.expPW);

                VERBOSE(TMU.ReadMeasurePulseWidthAverage(evenPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Pulse Width");
            }

            // rise time average
            {
                FloatM1D results;
                FloatM1D expect(numOddPins, TestData[testNo].oddPins.expRT);

                TMU.ReadMeasureRiseTimeAverage(oddPins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect);
                VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Rise Time");
            }

            // fall time average
            {
                FloatM1D results;
                FloatM1D expect(numOddPins, TestData[testNo].oddPins.expFT);

                VERBOSE(TMU.ReadMeasureFallTimeAverage(oddPins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Fall Time");
            }

            // duty cycle average
            {
                FloatM1D results;
                FloatM1D expect(numOddPins, TestData[testNo].oddPins.expDC);

                VERBOSE(TMU.ReadMeasureDutyCycleAverage(oddPins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, results, expect));
                VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Duty Cycle");
            }

            // pulse width average
            {
                FloatM1D results;
                FloatM1D expect(numOddPins, TestData[testNo].oddPins.expPW);

                VERBOSE(TMU.ReadMeasurePulseWidthAverage(oddPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
                VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Pulse Width");
            }
            DIGITAL.AbortPattern();
            BREAKPOINT("AfterTest", 1);
        }

        ////////////////////////////////////////////////////////////////////////
        /// Disconnect
        TMU.Disconnect(pins);
        DIGITAL.Disconnect(digitalPins, DIGITAL_DCL_TO_DUT);
    }
}

////////////////////////////////////////////////////////////////////////////////
//    Description of test                      
// Perform tmu measurement with or without trigger delay setup and see
// if timeout does happened as well as if the measurement is done by checking 
// the number of sample count

TEST(TriggerMeasureDelayTest)
{
    // requires digital loadboard mounted
    PrintTestName(loadBoardTest);

    UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");
    CHECK(setupObjects.Valid());
    PinML trigOut = "TrigOut1";

    PinML pins = "PXX_WFMS";
    uint32_t numPins = pins.GetNumPins();
    UnsignedM1D samplesM1D;
    double timeout = 0.025;

    TMU.Initialize(pins);
    VERBOSE(TMU.SetTimeout(timeout));
    TMU.Connect(pins, TMU_DIRECT_TO_DUT);
    SYS.ConnectSyncRef(trigOut, "SyncRef1");

    ////////////////////////////////////////////////////////////////////////////
    // Trigger Test. Arming and triggering TMU without trigger time delay
    {
        VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
        VERBOSE_CHECK(checkEqual(pins, TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pins)));
        VERBOSE_CHECK(StringS1D(numPins, "SyncRef1") == TMU.GetTriggerSyncRef(pins));
        VERBOSE(TMU.SetupWaveformMeasure(pins, TMU_MEASURE_DIFF, TMULevelStruct(numPins, -1.000, -2.000, -3.000), TMULevelStruct(numPins, -4.000, -5.000, -6.000), 2.0e-6 * 8192, 2.0e-6, TMU_WAVEFORM_SINGLE_SHOT, 1));
        VERBOSE(TMU.Start(pins));
        VERBOSE(SYS.GenerateTrigger(trigOut));

        if (!isSim())
        {
            TMUStatusM1D tmuStatus;
            VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));  // no timeout
            TMU.ReadStatus(pins, tmuStatus, (TMUStatusM) UTL_VOID);
            VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_IDLE, tmuStatus));
            VERBOSE(TMU.ReadMeasureWaveformCount(pins, samplesM1D, (UnsignedM1D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pins, (uint32_t ) 8192, samplesM1D));
            CHECK_REGISTER(pins, WF_SAMP_CNT, WF_SAMP_CNT_VAL, WF_SAMP_CNT_VAL_OFFSET, 8192);
            CHECK_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0);   
        }
        BREAKPOINT("AfterTest", 1);
    }

    ////////////////////////////////////////////////////////////////////////////
    // Trigger immediate Test. Arming with trigger time delay but not affect, DLY is still 0
    {
        VERBOSE(TMU.SetTriggerTimeDelay(pins, 40e-9));
        VERBOSE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE));
        VERBOSE(TMU.SetupWaveformMeasure(pins, TMU_MEASURE_DIFF, TMULevelStruct(numPins, -1.000, -2.000, -3.000), TMULevelStruct(numPins, -4.000, -5.000, -6.000), 2.0e-6 * 8192, 2.0e-6, TMU_WAVEFORM_SINGLE_SHOT, 1));
        VERBOSE(TMU.Start(pins));

        if (!isSim())
        {
            TMUStatusM1D tmuStatus;
            VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));  // no timeout
            TMU.ReadStatus(pins, tmuStatus, (TMUStatusM) UTL_VOID);
            VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_IDLE, tmuStatus));
            VERBOSE(TMU.ReadMeasureWaveformCount(pins, samplesM1D, (UnsignedM1D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pins, (uint32_t ) 8192, samplesM1D));
            CHECK_REGISTER(pins, WF_SAMP_CNT, WF_SAMP_CNT_VAL, WF_SAMP_CNT_VAL_OFFSET, 8192);
            CHECK_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0);
        }
        BREAKPOINT("AfterTest", 1);
    }

    ////////////////////////////////////////////////////////////////////////////
    // Trigger Test Again: Arming and triggering TMU with 40ns trigger time delay and no timeout
    {
        VERBOSE(TMU.SetTriggerTimeDelay(pins, 40e-9));
   
        VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
        VERBOSE_CHECK(checkEqual(pins, TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pins)));
        VERBOSE_CHECK(StringS1D(numPins, "SyncRef1") == TMU.GetTriggerSyncRef(pins));
        VERBOSE(TMU.SetupWaveformMeasure(pins, TMU_MEASURE_DIFF, TMULevelStruct(numPins, -1.000, -2.000, -3.000), TMULevelStruct(numPins, -4.000, -5.000, -6.000), 2.0e-6 * 8192, 2.0e-6, TMU_WAVEFORM_SINGLE_SHOT, 1));
        VERBOSE(TMU.Start(pins));
        VERBOSE(SYS.GenerateTrigger(trigOut));

        if (!isSim())
        {
            TMUStatusM1D tmuStatus;
            VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));  // no timeout
            TMU.ReadStatus(pins, tmuStatus, (TMUStatusM) UTL_VOID);
            VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_IDLE, tmuStatus));
            VERBOSE(TMU.ReadMeasureWaveformCount(pins, samplesM1D, (UnsignedM1D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pins, (uint32_t ) 8192, samplesM1D));
            CHECK_REGISTER(pins, WF_SAMP_CNT, WF_SAMP_CNT_VAL, WF_SAMP_CNT_VAL_OFFSET, 8192);
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 1);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 2);
        }
        BREAKPOINT("AfterTest", 1);
    }

    ////////////////////////////////////////////////////////////////////////////
    // Trigger Test. Arming and triggering TMU with large trigger time delay, expect causing timeout, and only part of waveform collected
    {
        VERBOSE(TMU.SetTriggerTimeDelay(pins, 0.02));

        VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
        VERBOSE_CHECK(checkEqual(pins, TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pins)));
        VERBOSE_CHECK(StringS1D(numPins, "SyncRef1") == TMU.GetTriggerSyncRef(pins));
        VERBOSE(TMU.SetupWaveformMeasure(pins, TMU_MEASURE_DIFF, TMULevelStruct(numPins, -1.000, -2.000, -3.000), TMULevelStruct(numPins, -4.000, -5.000, -6.000), 2e-6 * 8192, 2e-6, TMU_WAVEFORM_SINGLE_SHOT, 1));
        TIME.StartTimer();        
        VERBOSE(TMU.Start(pins));
        VERBOSE(SYS.GenerateTrigger(trigOut));

        if (!isSim())
        {
            TMUStatusM1D tmuStatus;
            VERBOSE_CHECK(checkEqual(pins, true, TMU.Wait(pins))); // timeout happend
            double stopTimer = (double)(TIME.StopTimer());
            CHECK(timeout - stopTimer <= 0.01);            
            TMU.ReadStatus(pins, tmuStatus, (TMUStatusM) UTL_VOID);
            VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_MEASURING, tmuStatus));
            VERBOSE(TMU.ReadMeasureWaveformCount(pins, samplesM1D, (UnsignedM1D ) UTL_VOID));
            CHECK(8192 > samplesM1D);
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 1);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0xF4240);  // 0.02/20e-9 = 1000000
        }
        BREAKPOINT("AfterTest", 1);
     }

    ////////////////////////////////////////////////////////////////////////////
    // Trigger Test Again: Arming and triggering TMU without trigger time delay and no timeout
    {
        VERBOSE(TMU.SetTriggerTimeDelay(pins, 0.0));   // reset
   
        VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
        VERBOSE_CHECK(checkEqual(pins, TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pins)));
        VERBOSE_CHECK(StringS1D(numPins, "SyncRef1") == TMU.GetTriggerSyncRef(pins));
        VERBOSE(TMU.SetupWaveformMeasure(pins, TMU_MEASURE_DIFF, TMULevelStruct(numPins, -1.000, -2.000, -3.000), TMULevelStruct(numPins, -4.000, -5.000, -6.000), 2.0e-6 * 8192, 2.0e-6, TMU_WAVEFORM_SINGLE_SHOT, 1));
        VERBOSE(TMU.Start(pins));
        VERBOSE(SYS.GenerateTrigger(trigOut));

        if (!isSim())
        {
            TMUStatusM1D tmuStatus;
            VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));  // no timeout
            TMU.ReadStatus(pins, tmuStatus, (TMUStatusM) UTL_VOID);
            VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_IDLE, tmuStatus));
            VERBOSE(TMU.ReadMeasureWaveformCount(pins, samplesM1D, (UnsignedM1D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pins, (uint32_t ) 8192, samplesM1D));
            CHECK_REGISTER(pins, WF_SAMP_CNT, WF_SAMP_CNT_VAL, WF_SAMP_CNT_VAL_OFFSET, 8192);
            seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 1);
            CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0);
        }
        BREAKPOINT("AfterTest", 1);
    }
    SYS.DisconnectSyncRef(trigOut);
    TMU.Disconnect(pins);
}

////////////////////////////////////////////////////////////////////////////////////
TEST(BusSequenceTest)
{
    PrintTestName(loadBoardTest && connectivityTest);

    const double invalidMeasure = 9999.0;

    PinML digitalPins = "BXX_WFMS+B_TREF";
    PinML evenPins = "P00_WFMS";
    PinML oddPins = "P01_WFMS";
    PinML pins = evenPins + oddPins;
    PinML trigOut = "TrigOut1";

    int numPins = pins.GetNumPins();
    int numEvenPins = evenPins.GetNumPins();
    int numOddPins = oddPins.GetNumPins();

    TMU.Initialize(pins);
    TMU.SetInvalidMeasureValue(pins, invalidMeasure);
    TMU.SetTimeout(0.5);

    UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.Connect(digitalPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState(digitalPins, DIGITAL_DRV_STATE_LOW);
    TMULevelStruct evenPinLevels(evenPins.GetNumPins(), +4.0, 1.0, -3.0);
    TMULevelStruct oddPinLevels(oddPins.GetNumPins(), +3.0, -1.0, -4.0);

    const double preCapPer = 1000e-9;
    const double preCapRes = 20e-9;
    const uint32_t preExpCnt = 50;
    const double preExpSR = 20e-9;
    const double preExpCanhRT = 1.8e-7;
    const double preExpCanhFT = 1.25e-7;
    const double preExpCanhDC = 50;
    const double preExpCanhPW = 4.5e-7;
    const double preExpCanlRT = 1.25e-7;
    const double preExpCanlFT = 1.8e-7;
    const double preExpCanlDC = 50;
    const double preExpCanlPW = 5.5e-7;
    
    TMU.Connect(pins, TMU_DIRECT_TO_DUT);
    TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
    ////////////////////////////////////////////////////////////////
    // Setup  measure
    TMU.SetupWaveformMeasure(evenPins, TMU_MEASURE_DIFF, evenPinLevels, evenPinLevels, preCapPer, preCapRes, TMU_WAVEFORM_REPETITIVE);
    TMU.SetupWaveformMeasure(oddPins, TMU_MEASURE_DIFF, oddPinLevels, oddPinLevels, preCapPer, preCapRes, TMU_WAVEFORM_REPETITIVE);

    DLOG.DebugText("");

    /// Start Pattern Burst
    DIGITAL.StartPattern("CANBurst_50DC_Per1us");
    TMU.Start(pins);
    TMU.Wait(pins);

    ////////////////////////////////////////////////////////////////
    // waveform count
    {
        UnsignedM1D results;
        UnsignedM1D expect(numPins, preExpCnt);

        VERBOSE(TMU.ReadMeasureWaveformCount(pins, results, expect));
        VERBOSE_CHECK(checkEqual(pins, preExpCnt, results));
    }

    // waveform sample rate
    {
        FloatS sampleRate;
        FloatM2D results;

        VERBOSE(TMU.ReadMeasureWaveform(pins, sampleRate, results, UTL_VOID));
        VERBOSE_CHECK_CLOSE(pins, preExpSR, sampleRate, 1e-12, "Sample Rate");
    }

    // rise time average
    {
        FloatM1D results;
        FloatM1D expect(numEvenPins, preExpCanhRT);

        VERBOSE(TMU.ReadMeasureRiseTimeAverage(evenPins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect));
        VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Rise Time");
    }

    // fall time average
    {
        FloatM1D results;
        FloatM1D expect(numEvenPins, preExpCanhFT);

        VERBOSE(TMU.ReadMeasureFallTimeAverage(evenPins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
        VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Fall Time");
    }

    // duty cycle average
    {
        FloatM1D results;
        FloatM1D expect(numEvenPins, preExpCanhDC);

        VERBOSE(TMU.ReadMeasureDutyCycleAverage(evenPins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, results, expect));
        VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Duty Cycle");
    }

    // pulse width average
    {
        FloatM1D results;
        FloatM1D expect(numEvenPins, preExpCanhPW);

        VERBOSE(TMU.ReadMeasurePulseWidthAverage(evenPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
        VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Pulse Width");
    }

    // rise time average
    {
        FloatM1D results;
        FloatM1D expect(numOddPins, preExpCanlRT);

        TMU.ReadMeasureRiseTimeAverage(oddPins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect);
        VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Rise Time");
    }

    // fall time average
    {
        FloatM1D results;
        FloatM1D expect(numOddPins, preExpCanlFT);

        VERBOSE(TMU.ReadMeasureFallTimeAverage(oddPins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
        VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Fall Time");
    }

    // duty cycle average
    {
        FloatM1D results;
        FloatM1D expect(numOddPins, preExpCanlDC);

        VERBOSE(TMU.ReadMeasureDutyCycleAverage(oddPins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, results, expect));
        VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Duty Cycle");
    }

    // pulse width average
    {
        FloatM1D results;
        FloatM1D expect(numOddPins, preExpCanlPW);

        VERBOSE(TMU.ReadMeasurePulseWidthAverage(oddPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
        VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Pulse Width");
    }

    DIGITAL.AbortPattern();
    TMU.Disconnect(pins);

    BREAKPOINT("AfterTest", 1);

    const double postCapPer = 8000e-9;
    const double postCapRes = 20e-9;
    const uint32_t postExpCnt = 400;
    const double postExpSR = 20e-9;
    const double postExpCanhRT = 1.8e-7;
    const double postExpCanhFT = 1.25e-7;
    const double postExpCanhDC = 50;
    const double postExpCanhPW = 40e-7;
    const double postExpCanlRT = 1.25e-7;
    const double postExpCanlFT = 1.8e-7;
    const double postExpCanlDC = 50;
    const double postExpCanlPW = 40e-7;

    SEQ.BeginRecording("CANSequenceRec");
    {
        TMU.Connect(pins, TMU_DIRECT_TO_DUT);
        SYS.ConnectSyncRef(trigOut, "SyncRef1");
        
        VERBOSE(TMU.SetTriggerTimeDelay(pins, 40e-9));
        VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));

        ////////////////////////////////////////////////////////////////
        // Setup  measure
        TMU.SetupWaveformMeasure(evenPins, TMU_MEASURE_DIFF, evenPinLevels, evenPinLevels, postCapPer, postCapRes, TMU_WAVEFORM_REPETITIVE);
        TMU.SetupWaveformMeasure(oddPins, TMU_MEASURE_DIFF, oddPinLevels, oddPinLevels, postCapPer, postCapRes, TMU_WAVEFORM_REPETITIVE);

        TMU.Start(pins);
        VERBOSE(SYS.GenerateTrigger(trigOut));
        TMU.Wait(pins);

        SYS.DisconnectSyncRef(trigOut);
        TMU.Disconnect(pins);
    }
    SEQ.EndRecording();

    // Just record, didn't run yet, should be preExpCnt count
    {
        UnsignedM1D results;
        UnsignedM1D expect(numPins, preExpCnt);
        VERBOSE(TMU.ReadMeasureWaveformCount(pins, results, expect));
        VERBOSE_CHECK(checkEqual(pins, preExpCnt, results));
        seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 1);
        CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0);
    }

    ////////////////////////////////////////////////////////////////
    /// Start Pattern Burst
    DIGITAL.StartPattern("CANBurst_50DC_Per8us");

    SEQ.Start("CANSequenceRec");
    TIME.Wait(FloatS(0.005));

    if (SEQ.Wait())
    {
        SEQ.Stop();
    }

    // Trigger time delay
    {
        seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 1);
        CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 2);  // 40e-9/20e-9 = 2
    }

    // waveform count
    {
        UnsignedM1D results;
        UnsignedM1D expect(numPins, postExpCnt);
        VERBOSE(TMU.ReadMeasureWaveformCount(pins, results, expect));
        VERBOSE_CHECK(checkEqual(pins, postExpCnt, results));
    }

    // waveform sample rate
    {
        FloatS sampleRate;
        FloatM2D floatM2D;
        VERBOSE(TMU.ReadMeasureWaveform(pins, sampleRate, floatM2D, UTL_VOID));
        VERBOSE_CHECK_CLOSE(pins, postExpSR, sampleRate, 1e-12, "Sample Rate");
    }

    // rise time average
    {
        FloatM1D results;
        FloatM1D expect(numEvenPins, postExpCanhRT);

        VERBOSE(TMU.ReadMeasureRiseTimeAverage(evenPins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect));
        VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Rise Time");
    }

    // fall time average
    {
        FloatM1D results;
        FloatM1D expect(numEvenPins, postExpCanhFT);

        VERBOSE(TMU.ReadMeasureFallTimeAverage(evenPins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
        VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Fall Time");
    }

    // duty cycle average
    {
        FloatM1D results;
        FloatM1D expect(numEvenPins, postExpCanhDC);

        VERBOSE(TMU.ReadMeasureDutyCycleAverage(evenPins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, results, expect));
        VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Duty Cycle");
    }

    // pulse width average
    {
        FloatM1D results;
        FloatM1D expect(numEvenPins, postExpCanhPW);

        VERBOSE(TMU.ReadMeasurePulseWidthAverage(evenPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
        VERBOSE_CHECK_CLOSE(evenPins, expect, results, expect * maxError, "Pulse Width");
    }

    // rise time average
    {
        FloatM1D results;
        FloatM1D expect(numOddPins, postExpCanlRT);

        TMU.ReadMeasureRiseTimeAverage(oddPins, TMU_CMP_LOW, TMU_CMP_HIGH, results, expect);
        VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Rise Time");
    }

    // fall time average
    {
        FloatM1D results;
        FloatM1D expect(numOddPins, postExpCanlFT);

        VERBOSE(TMU.ReadMeasureFallTimeAverage(oddPins, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
        VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Fall Time");
    }

    // duty cycle average
    {
        FloatM1D results;
        FloatM1D expect(numOddPins, postExpCanlDC);

        VERBOSE(TMU.ReadMeasureDutyCycleAverage(oddPins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, results, expect));
        VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Duty Cycle");
    }

    // pulse width average
    {
        FloatM1D results;
        FloatM1D expect(numOddPins, postExpCanlPW);

        VERBOSE(TMU.ReadMeasurePulseWidthAverage(oddPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expect));
        VERBOSE_CHECK_CLOSE(oddPins, expect, results, expect * maxError, "Pulse Width");
    }

    DIGITAL.AbortPattern();
    BREAKPOINT("AfterTest", 1);

    ////////////////////////////////////////////////////////////////////////
    /// Disconnect
    DIGITAL.Disconnect(digitalPins, DIGITAL_DCL_TO_DUT);
    SEQ.DeleteAll();
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(Cleanup)
{
    PinML pins = "PXX_WFMS";

    if (DO_SELF_CALIBRATION && loadBoardTest)
    {
        writeOffset(pins, offset);
        writeGain(pins, gain);
    }

    BREAKPOINT("AfterTest", 1);
}
