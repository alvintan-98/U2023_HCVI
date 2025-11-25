///////////////////////////////////////////////////////////////////
// Name:          ModDemodHardware.cpp
// Purpose:       RF Modulation Demodulation Hardware Control
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Nov 17, 2011   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodHardware.h"
#include "UTL_ModDemodChannelizer.h"
#include "UTL_ModDemodWaveform.h"
#include <algorithm>
#include <math.h>
#include <stdio.h>

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

#include "UTL_ModDemodPlotter.h"

#include "UTL_InterpS1D.h"

#include "UTL_ModDemodIQCorrectionManager.h"

#include "waveformTracker.h"
#include "CalcManager.h"
#include "GenericCalcBuffered.h"
#include "cosmlib/time/CpuTickTime.h"
#include "dev/UnisonErrors.h"

#include "CorrectionManager.h"
#include "ModDemodPortExpManager.h"

#include "support_lib/rf_config/RFConfigManager.h"
#include "testerbus/resource/Resource.h"
#include "testerbus/instrument/InstrumentInfo.h"


namespace UTL {
    namespace APPS {

#define NH_API_INCLUDED

            
ModDemodHw::ModDemodHw()
{
     //fprintf(stderr, "ModDemod Hardware Init\n");
    m_warningsEnabled = true;
    m_MeasurePinCache = UTL_VOID;

    m_MeasureSetupMode = RF_LOADED_SITES;
    m_SourceSetupMode  = RF_LOADED_SITES;

    m_SourceRangingMode  = RF_RANGE_DEFAULT;
    m_MeasureRangingMode = RF_RANGE_DEFAULT;

    m_MeasureTriggerSourceType = RF_TRIGGER_SOURCE_NONE;
    m_SimulationMode           = SYS.TesterSimulated();

    m_measureTimeDomainCorrectionEnabled = false;

    // m_MeasureDiplexer = 200MHz;
    // m_MeasureDigitizerFilterType = DSP_FILTER_LOW_PASS;
    // m_MeasureIfFilter = 200MHz;
    // m_MeasureDigFilter = 200MHz;


    RfSubsystem = RF_TYPE_NONE;
    // InventoryUnitPresent("JUNK");

    if (InventoryUnitPresent("RF16"))
    {
        RfSubsystem = RF_TYPE_16;
    }
    if (InventoryUnitPresent("RF32"))
    {
        IntS typex = GetDigitizerType();

        if (typex == 2)
            RfSubsystem = RF_TYPE_32_HB;
        else
            RfSubsystem = RF_TYPE_32;
    }
    if (InventoryUnitPresent("RF32_BRICK"))
    {
        IntS typex = GetDigitizerType();

        if (typex == 2)
            RfSubsystem = RF_TYPE_32_HB;
        else
            RfSubsystem = RF_TYPE_32;
    }
    if (InventoryUnitPresent("RFNH"))
    {
        RfSubsystem = RF_TYPE_NH;

        //        printf("System Has Nighthawk!\n");
    }
    if (InventoryUnitPresent("RAVEN"))
    {

        RfSubsystem = RF_TYPE_RAVEN;
    }

    if (InventoryUnitPresent("RED_DRAGON"))
    {

        IntS typex = GetDigitizerType();
        if (typex == 3)
        {
            RfSubsystem = RF_TYPE_RED_DRAGON_WD;
        }
        else
            RfSubsystem = RF_TYPE_RED_DRAGON;
        // printf("System has RED DRAGON!\n");
    }
    ModDemodPortExpManager::get().SetPORTEXPInstalled(InventoryUnitPresent("PORTEXP"));

    DiplexerCutoffFreqs.clear();
    MaxDREAverages = 512;
    switch (RfSubsystem)
    {
    case (RF_TYPE_32_HB):
    case (RF_TYPE_32):
        DiplexerCutoffFreqs.push_back(50e6);
        DiplexerCutoffFreqs.push_back(7e6);
        DiplexerCutoffFreqs.push_back(200e6);
        break;
    case (RF_TYPE_16):
        DiplexerCutoffFreqs.push_back(100e6);
        break;
    case (RF_TYPE_NH):
        DiplexerCutoffFreqs.push_back(200e6);
        MaxDREAverages = 4096;
        break;
    case (RF_TYPE_RAVEN):
        DiplexerCutoffFreqs.push_back(800e6);
        break;
    case (RF_TYPE_RED_DRAGON):
    case (RF_TYPE_RED_DRAGON_WD):
        DiplexerCutoffFreqs.push_back(800e6);
        DiplexerCutoffFreqs.push_back(400e6); // Only going to support the 400MHz diplexer
        DiplexerCutoffFreqs.push_back(200e6); // SPR193113: Enabled for FC7 only ! 
        DiplexerCutoffFreqs.push_back(7e6);
        DiplexerCutoffFreqs.push_back(50e6);
        DiplexerCutoffFreqs.push_back(3200e6);
        break;
    default:
        DiplexerCutoffFreqs.push_back(100e6);
        break;
    };

    sort(DiplexerCutoffFreqs.begin(), DiplexerCutoffFreqs.end());

    // printf("Number of Diplexer Cutoff freq = %lu\n",
    // DiplexerCutoffFreqs.size());
    // for(size_t i = 0;i<DiplexerCutoffFreqs.size();i++)
    // printf("	%f\n", DiplexerCutoffFreqs[i]);

    m_CurrentMeasureSetupNameCache = MD_HW_MSR_SETUP_STRING;

    // m_MeasurePinCache = "";
    m_NumSamplesCache  = 0;
    m_SampleRateCache  = 0.0;
    m_IsComplexCache   = false;
    m_NumAveragesCache = 1;
    m_measureOverrange = false;

    m_IfCalfactor       = 0.0;
    m_RfCalfactor       = 0.0;
    m_MeasureIsComplete = false;

    m_loOffsetCache = 0.0;

    m_DigLoFreqCache = 0.0;

    m_envelopeTriggerCache = false;
    m_dutTriggerCache      = false;

    m_OffsetSamples   = UTL_VOID;
    m_ReadbackSamples = UTL_VOID;

    Tracker::waveformTracker.clear();
    m_WaveNameToPowerCorrectionMap.clear();

    m_SourcePowerMode = RF_POWER_AVERAGE;

    m_CurrentSourceSetupNameCache = "";
    // m_SourcePinCache = "";
    m_SourceSplitMode = false;

    m_SourceLevelCache       = -199.99;
    m_SourceFrequencyCache   = 0.0;
    m_WaveNameCache          = "";
    m_SourceModulatedCache   = false;
    m_SourceTriggerConnected = false;

    Tracker::basebandSource = SYSTEM_AWG;
    m_IqCorrectorIndex = IqCorrectorManager::getInstance()->RequestIqCorrectorStorage();
    m_IqCorrector      = new IqCorrector("NoCorrector");
    IqCorrectorManager::getInstance()->MarkClean(m_IqCorrector->GetName(), m_IqCorrectorIndex);
    ;

    // printf(" Marking %s at %p\n", m_IqCorrector->implementationName.c_str(),
    // m_IqCorrectorEntry->ptr);

    m_SourceAlcEnabled = false;

    m_CalDateFromFile = 0;

    m_HighSideLoCache = false;
}

ModDemodHw::~ModDemodHw()
{
        if (m_IqCorrector)
            delete m_IqCorrector;

    ModDemodPortExpManager::get().DeletePORTEXPSplitModeEntry(this);
    ModDemodPortExpManager::get().DeleteAttenUserMap(this);

    //   printf("Done ~ModDemodHw\n");
}
ModDemodHw &ModDemodHw::operator=(const ModDemodHw &that)
{
    RfSubsystem          = that.RfSubsystem;
    m_SimulationMode     = that.m_SimulationMode;
    m_SourceSetupMode    = that.m_SourceSetupMode;
    m_MeasureSetupMode   = that.m_MeasureSetupMode;
    m_MeasureRangingMode = that.m_MeasureRangingMode;
    m_SourceRangingMode  = that.m_SourceRangingMode;
    m_warningsEnabled    = that.m_warningsEnabled;

    // Measure Cache
    m_MeasurePinCache              = that.m_MeasurePinCache;
    m_NumSamplesCache              = that.m_NumSamplesCache;
    m_IsComplexCache               = that.m_IsComplexCache;
    m_SampleRateCache              = that.m_SampleRateCache;
    m_NumAveragesCache             = that.m_NumAveragesCache;
    m_DigitizerWaveformCache       = that.m_DigitizerWaveformCache;
    m_MeasureIsComplete            = that.m_MeasureIsComplete;
    m_MeasureFreqCache             = that.m_MeasureFreqCache;
    m_loOffsetCache                = that.m_loOffsetCache;
    m_envelopeTriggerCache         = that.m_envelopeTriggerCache;
    m_dutTriggerCache              = that.m_dutTriggerCache;
    m_DigLoFreqCache               = that.m_DigLoFreqCache;
    m_MeasureTriggerSourceType     = that.m_MeasureTriggerSourceType;
    m_OffsetSamples                = that.m_OffsetSamples;
    m_ReadbackSamples              = that.m_ReadbackSamples;
    m_CurrentMeasureSetupNameCache = that.m_CurrentMeasureSetupNameCache;
    m_measureOverrange             = that.m_measureOverrange;
    // m_MeasureDiplexer = that.m_MeasureDiplexer;
    // m_MeasureDigitizerFilterType = that.m_MeasureDigitizerFilterType;
    // m_MeasureIfFilter =  that.m_MeasureIfFilter;
    //  m_MeasureDigFilter = that.m_MeasureDigFilter;

    // Static calfactors, not accounting for IF flatness
    m_IfCalfactor = that.m_IfCalfactor;
    m_RfCalfactor = that.m_RfCalfactor;

    // Source Cache
    m_SourcePinCache              = that.m_SourcePinCache;
    m_CurrentSourceSetupNameCache = that.m_CurrentSourceSetupNameCache;
    m_SourcePowerMode             = that.m_SourcePowerMode;
    m_SourceSplitMode             = that.m_SourceSplitMode;
    m_SourceLevelCache            = that.m_SourceLevelCache;
    m_SourceFrequencyCache        = that.m_SourceFrequencyCache;
    m_WaveNameCache               = that.m_WaveNameCache;
    m_SourceModulatedCache        = that.m_SourceModulatedCache;
    m_SourceTriggerConnected      = that.m_SourceTriggerConnected;

    m_SourceAlcEnabled = that.m_SourceAlcEnabled;

    DiplexerCutoffFreqs = that.DiplexerCutoffFreqs;
    MaxDREAverages      = that.MaxDREAverages;

    // SourceGenerators = that.SourceGenerators;
    //  LoGeneratorPresent = that.LoGeneratorPresent;

    m_WaveNameToPowerCorrectionMap = that.m_WaveNameToPowerCorrectionMap;

    UnSetIqCorrectionObject();
    SetIqCorrectionObject(*that.m_IqCorrector);

    m_CalDateFromFile = that.m_CalDateFromFile;

    return *this;
}
ModDemodHw::ModDemodHw(const ModDemodHw &that) { *this = that; }

void ModDemodHw::EnableHardwareWarningMessages(const bool &enableWarnings) { m_warningsEnabled = enableWarnings; }

RfHardwareType ModDemodHw::GetHardwareType() { return (RfSubsystem); }
BoolS          ModDemodHw::InventoryUnitPresent(const StringS &iuString)
{

#ifdef USING_U4
    return (SYS.InventoryUnitPresent(iuString));

#else
    for (int slot = 0; slot < 400; slot++)
    {
        BoolS valid;
        BoardInfoStruct info = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, valid);
        if (valid && info.PartName == iuString)
            return true;
    }
#endif

    return (false);
}

FloatS ModDemodHw::ComputeDigitizerSampleClock(const FloatS &SampleRate)
{
    FloatS DigitizerClock;
    if (RfSubsystem == RF_TYPE_NH)
    {
        if (SampleRate <= 62.5e6)
        {
            FloatS deciRatioFrac  = 62.5e6 / SampleRate;
            FloatS deciStagesFrac = log2(deciRatioFrac);
            FloatS deciStages     = ceil(deciStagesFrac);
            FloatS deciRatio      = pow(2, deciStages);
            DigitizerClock        = SampleRate * deciRatio;
        }
        else
        {
            DigitizerClock = SampleRate;
        }
    }

    if (RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN || RfSubsystem == RF_TYPE_RED_DRAGON)
    {
        if (SampleRate <= 125e6)
        {
            FloatS deciRatioFrac  = 125e6 / SampleRate;
            FloatS deciStagesFrac = log2(deciRatioFrac);
            FloatS deciStages     = ceil(deciStagesFrac);
            FloatS deciRatio      = pow(2, deciStages);
            DigitizerClock        = SampleRate * deciRatio;
        }
        else
            DigitizerClock = SampleRate;
    }
    else
    {
        if (SampleRate <= 50e6)
        {
            FloatS deciRatioFrac  = 50e6 / SampleRate;
            FloatS deciStagesFrac = log2(deciRatioFrac);
            FloatS deciStages     = ceil(deciStagesFrac);
            FloatS deciRatio      = pow(2, deciStages);
            DigitizerClock        = SampleRate * deciRatio;
        }
        else
        {
            DigitizerClock = SampleRate;
        }
    }

    return (DigitizerClock);
}

void          ModDemodHw::SetMeasureRangingMode(const RfRangingMode &mode) { m_MeasureRangingMode = mode; }
void          ModDemodHw::SetSourceRangingMode(const RfRangingMode &mode) { m_SourceRangingMode = mode; }
RfRangingMode ModDemodHw::GetSourceRangingMode() { return (m_SourceRangingMode); }
RfRangingMode ModDemodHw::GetMeasureRangingMode() { return (m_MeasureRangingMode); }
void          ModDemodHw::SetMeasureReadbackTimeGate(const UnsignedM &offsetSamples, const UnsignedS &readbackSamples,
                                            const bool &enforceArraySizeOptimization)
{
    if (readbackSamples > m_NumSamplesCache)
    {
        fprintf(stderr, "ModDemodHw::SetMeasureDataReadbackPeriod-> Error, "
                        "requested readback samples exceeds capture period\n");
        m_ReadbackSamples = m_NumSamplesCache;
        m_OffsetSamples   = 0;
        return;
    }

    if (enforceArraySizeOptimization)
    {
        m_ReadbackSamples = MD_MATH.FindFftSize(readbackSamples, true);
    }
    else
        m_ReadbackSamples = readbackSamples;
    m_OffsetSamples = 0;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (offsetSamples[*siterator] + readbackSamples > m_NumSamplesCache)
        {
            StringS siteName = MD_MATH.SiteToString((*siterator));
            fprintf(stderr, "ModDemodHw::SetMeasureDataReadbackPeriod-> Error, "
                            "requested readback samples + offset exceeds capture "
                            "period on site ");
            siteName.Print();
            m_OffsetSamples   = 0;
            m_ReadbackSamples = m_NumSamplesCache;
        }
        else
            m_OffsetSamples[*siterator] = offsetSamples[*siterator];
    }
}
void ModDemodHw::SetMeasureReadbackTimeGate(const FloatM &offsetPeriodSeconds, const FloatS &readbackPeriodSeconds)
{
    FloatS sampleRate   = m_SampleRateCache;
    FloatS samplePeriod = 1 / sampleRate;

    UnsignedM offset = MATH.Round(offsetPeriodSeconds / samplePeriod);
    UnsignedS period = MATH.Round(readbackPeriodSeconds / samplePeriod);

    SetMeasureReadbackTimeGate(offset, period);
}

void ModDemodHw::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                              const FloatS &captureBandwidth, const FloatS &capturePeriod, RfTriggerSource &trigger)
{

    MeasureSetup(measurePin, measureLevel, measureFrequency, captureBandwidth, capturePeriod, 1, trigger);
}

void ModDemodHw::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                              const FloatS &captureBandwidth, const FloatS &capturePeriod, const UnsignedS &numAverages,
                              RfTriggerSource &trigger)
{

    FloatS targetClock = 122.88e6;
    if (RfSubsystem == RF_TYPE_32)
    {

        fprintf(stderr, "ModDemodHw::ERROR->API MeasureSetup(const PinM "
                        "&measurePin, const FloatM &measureLevel, const FloatS "
                        "&measureFrequency, const FloatS &captureBandwidth, const "
                        "FloatS &capturePeriod, const UnsignedS &numAverages) not "
                        "supported on Dragon with DIGHSB\n");

        targetClock = 102.4e6;
    }
    if (RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN)
    {

        targetClock = 204.8e6 * 2; // Not supporting the 400MHz converter at the moment
    }
    if (RfSubsystem == RF_TYPE_RED_DRAGON)
    {

        targetClock = 399.36e6;
    }

    // FloatS SampleRate = captureBandwidth * 1.28;

    FloatS SampleRate = targetClock / MATH.Pow(FloatS((double)2),
                                               floor(MATH.Log(targetClock / captureBandwidth) / MATH.Log(FloatS(2.0))));
    FloatS DigitizerClock;
    // printf("Sample Rate = %f\n", SampleRate.GetScalarValue());
    // Check for the sampling error
    FloatS ratio = capturePeriod * SampleRate;
    //  ratio.Print();
    FloatS fracval;
    IntS   intval;
    MD_MATH.IntFrac(ratio, fracval, intval);
    // printf("Frac %f int = %i Ratio %f\n", fracval.GetScalarValue(),
    // intval.GetScalarValue(), ratio.GetScalarValue());
    if (fracval != 0.0 || intval % 2 != 0)
    {
        if (intval % 2 != 0)
            ++intval;
        //   printf("not UTP sync\n");
        FloatS clockAdjust = FloatS((double)intval) / capturePeriod;

        SampleRate = clockAdjust;

        //   printf("clock adjust = %e  Sample Rate = %f New Ratio = %f\n",
        //   clockAdjust.GetScalarValue(), SampleRate.GetScalarValue(),
        //   (capturePeriod*SampleRate).GetScalarValue());
    }
    UnsignedS NumSamples      = intval;
    FloatS    filterDigitizer = 40e6;
    FloatS    filterIfPath    = 50e6;
    if (RfSubsystem == RF_TYPE_NH)
    {
        if (SampleRate <= 62.5e6)
        {
            FloatS deciRatioFrac  = 62.5e6 / SampleRate;
            FloatS deciStagesFrac = log2(deciRatioFrac);
            FloatS deciStages     = ceil(deciStagesFrac);
            FloatS deciRatio      = pow(2, deciStages);
            DigitizerClock        = SampleRate * deciRatio;
        }
        else
        {
            fprintf(stderr,
                    "ModDemodHw::MeasureSetup -> Warning, requested "
                    "bandwidth %f is too high. Setting to maximum %f\n",
                    captureBandwidth.GetScalarValue(), 62.5e6);
            SampleRate     = 62.5e6;
            DigitizerClock = SampleRate * 2;
        }

        filterDigitizer = 50e6;
        filterIfPath    = 50e6;
    }
    else
    {

        if (RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN || RfSubsystem == RF_TYPE_RED_DRAGON)
        {
            double sampleRateLimit      = 102.4e6;
            double lowestConverterClock = 125e6;
            if (RfSubsystem == RF_TYPE_RED_DRAGON)
            {
                lowestConverterClock = 200e6;
                sampleRateLimit      = 199.68e6;
            }

            // printf("Sample Rate = ");SampleRate.Print();
            if (SampleRate <= sampleRateLimit)
            {
                FloatS deciRatioFrac  = lowestConverterClock / SampleRate;
                FloatS deciStagesFrac = log2(deciRatioFrac);
                FloatS deciStages     = ceil(deciStagesFrac);
                FloatS deciRatio      = pow(2, deciStages);
                DigitizerClock        = SampleRate * deciRatio;
            }
            else
            {
                fprintf(stderr,
                        "ModDemodHw::MeasureSetup -> Warning, requested "
                        "bandwidth %f is too high. Setting to maximum %f\n",
                        captureBandwidth.GetScalarValue(), 102.4e6);
                SampleRate     = sampleRateLimit;
                DigitizerClock = SampleRate * 2;
            }
        }
        else // DIGHSB legacy stuff
        {

            if (SampleRate <= 50e6)
            {
                FloatS deciRatioFrac  = 50e6 / SampleRate;
                FloatS deciStagesFrac = log2(deciRatioFrac);
                FloatS deciStages     = ceil(deciStagesFrac);
                FloatS deciRatio      = pow(2, deciStages);
                DigitizerClock        = SampleRate * deciRatio;
            }
            else
            {

                fprintf(stderr,
                        "ModDemodHw::MeasureSetup -> Warning, requested "
                        "bandwidth %f is too high. Setting to maximum %f\n",
                        captureBandwidth.GetScalarValue(), 50e6);
                SampleRate     = 50e6;
                DigitizerClock = SampleRate * 2;
            }
        }
    }

    if (RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN || RfSubsystem == RF_TYPE_RED_DRAGON)
    {
        FloatS rfLoOffset = 150e6; // captureBandwidth/2.0  +
                                    // (((DigitizerClock/2)-(captureBandwidth/2))/2);
        if (RfSubsystem == RF_TYPE_RED_DRAGON)
        {
            rfLoOffset = 299.52e6;
        }
        rfLoOffset *= -1.0;
        // printf("rfLoOffset = %f\n", rfLoOffset.GetScalarValue());

        MeasureSetup(measurePin, measureLevel, measureFrequency, rfLoOffset, SampleRate, NumSamples, numAverages,
                     150e6, DSP_FILTER_BANDPASS, 200e6, MATH.Abs(rfLoOffset), trigger);
    }
    else
    {

        // printf("Digitizer Clock - %f\n", DigitizerClock.GetScalarValue());
        //  FloatS rfLoOffset = -DigitizerClock/4.0;
        FloatS rfLoOffset = captureBandwidth / 2.0 + (((DigitizerClock / 2) - (captureBandwidth / 2)) / 2);
        rfLoOffset *= -1.0;
        // printf("rfLoOffset = %f\n", rfLoOffset.GetScalarValue());

        MeasureSetup(measurePin, measureLevel, measureFrequency, rfLoOffset, SampleRate, NumSamples, numAverages,
                     filterDigitizer, filterIfPath, MATH.Abs(rfLoOffset), trigger);
    }
    // printf("Cap Period = %5.19f\n", (NumSamples/SampleRate).GetScalarValue());
}

void ModDemodHw::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                              const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples,
                              const UnsignedS &numAverages, const FloatS &filterDigitizer, const FloatS &filterIfPath,
                              RfTriggerSource &trigger)
{
    MeasureSetup(measurePin, measureLevel, measureFrequency, rfLoOffset, sampleRate, numSamples, numAverages,
                 filterDigitizer, filterIfPath, 0.0, trigger);
}

// New MeasureSetup API that takes in SampleRateCombo object in place of sampleRate
void ModDemodHw::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                              const FloatS &rfLoOffset, const SampleRateCombo &srCombo, const UnsignedS &numSamples,
                              const UnsignedS &numAverages, const FloatS &filterDigitizer, const FloatS &filterIfPath,
                              RfTriggerSource &trigger)
{
    MeasureSetup(measurePin, measureLevel, measureFrequency, rfLoOffset, srCombo, numSamples, numAverages,
                 filterDigitizer, filterIfPath, 0.0, trigger);
}


void ModDemodHw::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                              const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples,
                              const UnsignedS &numAverages, const FloatS &filterDigitizer, const FloatS &filterIfPath,
                              const FloatS &digLoFrequency, RfTriggerSource &trigger)
{

    MeasureSetup(measurePin, measureLevel, measureFrequency, rfLoOffset, sampleRate, numSamples, numAverages,
                 filterDigitizer, DSP_FILTER_LOW_PASS, filterIfPath, digLoFrequency, trigger);
}

// New MeasureSetup API that takes in SampleRateCombo object in place of sampleRate
void ModDemodHw::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                              const FloatS &rfLoOffset, const SampleRateCombo &srCombo, const UnsignedS &numSamples,
                              const UnsignedS &numAverages, const FloatS &filterDigitizer, const FloatS &filterIfPath,
                              const FloatS &digLoFrequency, RfTriggerSource &trigger)
{

    MeasureSetup(measurePin, measureLevel, measureFrequency, rfLoOffset, srCombo, numSamples, numAverages,
                 filterDigitizer, DSP_FILTER_LOW_PASS, filterIfPath, digLoFrequency, trigger);
}

// New API that takes in EnvelopePowerMeasureSetup object
void ModDemodHw::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                              const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples,
                              const UnsignedS &numAverages, const FloatS &filterDigitizer, const FloatS &filterIfPath,
                              const FloatS &digLoFrequency, const EnvelopePowerMeasureSetup &envPwrMeasSetup, RfTriggerSource &trigger)
{

    MeasureSetup(measurePin, measureLevel, measureFrequency, rfLoOffset, sampleRate, numSamples, numAverages,
                 filterDigitizer, DSP_FILTER_LOW_PASS, filterIfPath, digLoFrequency, envPwrMeasSetup, trigger);
}

void ModDemodHw::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                              const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples,
                              const UnsignedS &numAverages, const FloatS &filterDigitizer,
                              const DSPFilterTypeS &digitizerFilterType, const FloatS &filterIfPath,
                              RfTriggerSource &trigger)
{

    MeasureSetup(measurePin, measureLevel, measureFrequency, rfLoOffset, sampleRate, numSamples, numAverages,
                 filterDigitizer, digitizerFilterType, filterIfPath, 0.0, trigger);
}

// New MeasureSetup API that takes in SampleRateCombo object in place of sampleRate
void ModDemodHw::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                              const FloatS &rfLoOffset, const SampleRateCombo &srCombo, const UnsignedS &numSamples,
                              const UnsignedS &numAverages, const FloatS &filterDigitizer,
                              const DSPFilterTypeS &digitizerFilterType, const FloatS &filterIfPath,
                              RfTriggerSource &trigger)
{

    MeasureSetup(measurePin, measureLevel, measureFrequency, rfLoOffset, srCombo, numSamples, numAverages,
                 filterDigitizer, digitizerFilterType, filterIfPath, 0.0, trigger);
}


void ModDemodHw::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                              const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples,
                              const UnsignedS &numAverages, const FloatS &filterDigitizer,
                              const DSPFilterTypeS &digitizerFilterType, const FloatS &filterIfPath,
                              const FloatS &digLoFrequency, RfTriggerSource &trigger)
{
    Profiler p(__PRETTY_FUNCTION__);
    RFFilterTypeS FilterTypeToUse   = RF_FILTER_LOW_PASS;
    FloatS IfFilterFreqToUse = filterIfPath;
    if (IfFilterFreqToUse == 0.0)
    {
        FilterTypeToUse   = RF_FILTER_NONE;
        IfFilterFreqToUse = 999.99;
    }
    
    if (RfSubsystem == RF_TYPE_RAVEN)
    {
        if (IfFilterFreqToUse > 45e6)
        {
            FilterTypeToUse   = RF_FILTER_NONE;
            IfFilterFreqToUse = 999.99;
        }
    }
    
    FloatS DiplexerToUse      = 200e6;
    FloatM LoFrequency = measureFrequency + rfLoOffset;
    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RED_DRAGON ||
        RfSubsystem == RF_TYPE_RED_DRAGON_WD) // If the system has RF32 we can
                                              // select multiple diplexer filters
    {
        // Pick the highest frequency we can that suppresses the LO
        // Start searching at the highest freq
        for (int i = NumDiplexerFilters() - 1; i >= 0; i--)
        {
            if ((LoFrequency) > DiplexerCutoffFreqs[i]) // need fabs
            {
                DiplexerToUse = DiplexerCutoffFreqs[i];
                break;
            }
        }
    }

    // OK, For NOW with RedDragon we are not supporting any other diplexer aside
    // from 400MHz
    // So I am going to hard code this to 400MHz now. Later when we start
    // supporting the other
    // diplexer filters we can remove the two lines below.
    // SPR193113: we expend the hardcoded value to include 200MHz for FC7
    if (RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD){
        if(  (measureFrequency>=400e6) && (measureFrequency<=600e6)&& ( filterIfPath==200e6 ) ) {
            DiplexerToUse = 200e6; 
        }else{
            DiplexerToUse = 400e6;
        }
        
    }
    
    MeasureFilterCombo legacyCombo(filterDigitizer, IfFilterFreqToUse, DiplexerToUse, digitizerFilterType, FilterTypeToUse);
    MeasureSetup(measurePin, measureLevel, measureFrequency, rfLoOffset, sampleRate, numSamples, numAverages, legacyCombo, digLoFrequency, trigger);

}

// New MeasureSetup API that takes in SampleRateCombo object in place of sampleRate
void ModDemodHw::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                              const FloatS &rfLoOffset, const SampleRateCombo &srCombo, const UnsignedS &numSamples,
                              const UnsignedS &numAverages, const FloatS &filterDigitizer,
                              const DSPFilterTypeS &digitizerFilterType, const FloatS &filterIfPath,
                              const FloatS &digLoFrequency, RfTriggerSource &trigger)
{
    Profiler p(__PRETTY_FUNCTION__);
    RFFilterTypeS FilterTypeToUse   = RF_FILTER_LOW_PASS;
    FloatS IfFilterFreqToUse = filterIfPath;
    if (IfFilterFreqToUse == 0.0)
    {
        FilterTypeToUse   = RF_FILTER_NONE;
        IfFilterFreqToUse = 999.99;
    }
    
    if (RfSubsystem == RF_TYPE_RAVEN)
    {
        if (IfFilterFreqToUse > 45e6)
        {
            FilterTypeToUse   = RF_FILTER_NONE;
            IfFilterFreqToUse = 999.99;
        }
    }
    
    FloatS DiplexerToUse      = 200e6;
    FloatM LoFrequency = measureFrequency + rfLoOffset;
    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RED_DRAGON ||
        RfSubsystem == RF_TYPE_RED_DRAGON_WD) // If the system has RF32 we can
                                              // select multiple diplexer filters
    {
        // Pick the highest frequency we can that suppresses the LO
        // Start searching at the highest freq
        for (int i = NumDiplexerFilters() - 1; i >= 0; i--)
        {
            if ((LoFrequency) > DiplexerCutoffFreqs[i]) // need fabs
            {
                DiplexerToUse = DiplexerCutoffFreqs[i];
                break;
            }
        }
    }

    // OK, For NOW with RedDragon we are not supporting any other diplexer aside
    // from 400MHz
    // So I am going to hard code this to 400MHz now. Later when we start
    // supporting the other
    // diplexer filters we can remove the two lines below.
    // SPR193113: we expend the hardcoded value to include 200MHz for FC7
    if (RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD){
        if (  (measureFrequency>=400e6) && (measureFrequency<=600e6)&& ( filterIfPath==200e6 ) ){
            DiplexerToUse = 200e6; 
        }else{
            DiplexerToUse = 400e6;
        }
    }
    
    MeasureFilterCombo legacyCombo(filterDigitizer, IfFilterFreqToUse, DiplexerToUse, digitizerFilterType, FilterTypeToUse);
    MeasureSetup(measurePin, measureLevel, measureFrequency, rfLoOffset, srCombo, numSamples, numAverages, legacyCombo, digLoFrequency, trigger);

}

void ModDemodHw::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                              const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples,
                              const UnsignedS &numAverages, const FloatS &filterDigitizer,
                              const DSPFilterTypeS &digitizerFilterType, const FloatS &filterIfPath,
                              const FloatS &digLoFrequency, const EnvelopePowerMeasureSetup &envPwrMeasSetup, RfTriggerSource &trigger)
{
    Profiler p(__PRETTY_FUNCTION__);
    RFFilterTypeS FilterTypeToUse   = RF_FILTER_LOW_PASS;
    FloatS IfFilterFreqToUse = filterIfPath;
    if (IfFilterFreqToUse == 0.0)
    {
        FilterTypeToUse   = RF_FILTER_NONE;
        IfFilterFreqToUse = 999.99;
    }
    
    if (RfSubsystem == RF_TYPE_RAVEN)
    {
        if (IfFilterFreqToUse > 45e6)
        {
            FilterTypeToUse   = RF_FILTER_NONE;
            IfFilterFreqToUse = 999.99;
        }
    }
    
    FloatS DiplexerToUse      = 200e6;
    FloatM LoFrequency = measureFrequency + rfLoOffset;
    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RED_DRAGON ||
        RfSubsystem == RF_TYPE_RED_DRAGON_WD) // If the system has RF32 we can
                                              // select multiple diplexer filters
    {
        // Pick the highest frequency we can that suppresses the LO
        // Start searching at the highest freq
        for (int i = NumDiplexerFilters() - 1; i >= 0; i--)
        {
            if ((LoFrequency) > DiplexerCutoffFreqs[i]) // need fabs
            {
                DiplexerToUse = DiplexerCutoffFreqs[i];
                break;
            }
        }
    }

    // OK, For NOW with RedDragon we are not supporting any other diplexer aside
    // from 400MHz
    // So I am going to hard code this to 400MHz now. Later when we start
    // supporting the other
    // diplexer filters we can remove the two lines below.
    // SPR193113: we expend the hardcoded value to include 200MHz for FC7
    if (RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD){
        if (  (measureFrequency>=400e6) && (measureFrequency<=600e6)&& ( filterIfPath==200e6 ) ){
            DiplexerToUse = 200e6; 
        }else{
            DiplexerToUse = 400e6;
        }
    }
    
    MeasureFilterCombo legacyCombo(filterDigitizer, IfFilterFreqToUse, DiplexerToUse, digitizerFilterType, FilterTypeToUse);
    MeasureSetup(measurePin, measureLevel, measureFrequency, rfLoOffset, sampleRate, numSamples, numAverages, legacyCombo, digLoFrequency, envPwrMeasSetup, trigger);

}

void ModDemodHw::MeasureSetup(const PinM &measurePin, 
                    const FloatM &measureLevel, 
                    const FloatS &measureFrequency, 
                    const FloatS &rfLoOffset, 
                    const FloatS &sampleRate, 
                    const UnsignedS &numSamples, 
                    const UnsignedS &numAverages,  
                    const MeasureFilterCombo &filtCombo, 
                    const FloatS &digLoFrequency, 
                    RfTriggerSource &trigger)
{
        // printf("In MeasureSetup\n");
    if (m_MeasureSetupMode == RF_ACTIVE_SITES)
    {
        RF.DefineSetup(MD_HW_MSR_SETUP_STRING, measurePin, RF_MEASURE);
        RF.ResolveSetup(MD_HW_MSR_SETUP_STRING);
        RF.SelectSetup(MD_HW_MSR_SETUP_STRING);
    }
    else
    {
        //SiteContextType theType = SELECTED_SITES_TYPE; // LOADED_SITES_TYPE;
        //if (m_MeasureSetupMode == RF_LOADED_SITES)
            //theType = LOADED_SITES_TYPE;
            
        SiteContextType theType = GetMsrSiteContext();

        SitesContext cxt(theType); // WHY DO I NEED THIS>!>!>!
        RF.DefineSetup(MD_HW_MSR_SETUP_STRING, measurePin, RF_MEASURE);
        RF.ResolveSetup(MD_HW_MSR_SETUP_STRING);
        RF.SelectSetup(MD_HW_MSR_SETUP_STRING);
    }

    m_MeasurePinCache = measurePin;

    DisconnectTriggers();

    m_OffsetSamples   = UTL_VOID;
    m_ReadbackSamples = UTL_VOID;

    // User DSA
    if ((RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD) && 
                  ModDemodPortExpManager::get().IsPORTEXPInstalled())
    {
        bool attenUserCallRequired = false;
        FloatM attenUserValues = GetAttenUser(measurePin, /*IsNewRFSetup?*/true, /*deleteCache?*/true, attenUserCallRequired);
        if (attenUserCallRequired)
            RF.SetAttenUser(measurePin, attenUserValues);
    }

    m_loOffsetCache = rfLoOffset;

    RFPerformanceS performanceToUse = RF_PERFORMANCE_HIGH_LINEARITY;
    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN ||
        RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {
        performanceToUse = RF_PERFORMANCE_HIGH_SNR;
    }

    if (m_MeasureRangingMode != RF_RANGE_DEFAULT)
    {

        if (m_MeasureRangingMode == RF_RANGE_HIGH_LINEARITY)
            performanceToUse = RF_PERFORMANCE_HIGH_LINEARITY;
        else
        {
#ifndef NOENHANCEDSNR
            if (m_MeasureRangingMode == RF_RANGE_ENHANCED_SNR)
                performanceToUse = RF_PERFORMANCE_ENHANCED_SNR;
            else
#endif
                performanceToUse = RF_PERFORMANCE_HIGH_SNR;
        }
    }
    // RF.SetMeasureUser (measurePin, RF_INCIDENT, measureLevel, measureFrequency,
    // rfLoOffset, FilterTypeToUse, IfFilterFreqToUse,
    // DiplexerToUse,performanceToUse );
    //  RF.SetMeasureUser (measurePin, RF_SCALAR, measureLevel, measureFrequency,
    //  rfLoOffset, FilterTypeToUse, IfFilterFreqToUse, DiplexerToUse,
    //  RF_PERFORMANCE_HIGH_SNR);
    m_HighSideLoCache = false;
    if (rfLoOffset > 0.0)
        m_HighSideLoCache = true;



    // printf("Diplexer to Use = ");DiplexerToUse.Print();
    // printf("IfFiter To Use = "); IfFilterFreqToUse.Print();
    // printf("Filter Digitizer = "); filterDigitizer.Print();

    FloatS        DiplexerToUse = filtCombo.DiplexerFreq();
    RFFilterTypeS FilterTypeToUse = filtCombo.RfFilterType();
    FloatS        IfFilterFreqToUse = filtCombo.IfFilterFreq();
    // There is an order dependence between set digitizer and st measure usre
    // so for red dragon we will do this after the set digitizer
    // but leave the order the same for the other instruments to not break
    // anything...
    if (RfSubsystem != RF_TYPE_RED_DRAGON && RfSubsystem != RF_TYPE_RED_DRAGON_WD)
    {
        RF.SetMeasureUser(measurePin, RF_SCALAR, measureLevel, measureFrequency, rfLoOffset, FilterTypeToUse,
                          IfFilterFreqToUse, DiplexerToUse, performanceToUse);
    }

    RFPrecisionS PrecisionToUse = RF_LOW_PRECISION; // RF_HIGH_PRECISION;
    DSPFilterTypeS digitizerFilterType = filtCombo.DigFilterType();
    FloatS filterDigitizer = filtCombo.DigFilterFreq();
    if (digLoFrequency == 0.0)                      // LO is at DC, we are real
    {
        m_IsComplexCache = false;
        if (numAverages > 1)
            PrecisionToUse = RF_HIGH_PRECISION;
        // if(PrecisionToUse == RF_LOW_PRECISION)
        // printf("LOW PRECISION !\n");
        if (RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN || RfSubsystem == RF_TYPE_RED_DRAGON ||
            RfSubsystem == RF_TYPE_RED_DRAGON_WD)
#ifdef USEDSPFILTERTYPE
            RF.SetDigitizer(measurePin, sampleRate, numSamples, digitizerFilterType, filterDigitizer, PrecisionToUse,
                            numAverages, RF_AVERAGE_UTP, 1, false);
#else
            RF.SetDigitizer(measurePin, sampleRate, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                            RF_AVERAGE_UTP, 1, false);
#endif
        else
            RF.SetDigitizer(measurePin, sampleRate, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                            RF_AVERAGE_UTP, 1, false);
    }
    else
    {
        PrecisionToUse   = RF_HIGH_PRECISION;
        m_IsComplexCache = true;

        if (RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN || RfSubsystem == RF_TYPE_RED_DRAGON ||
            RfSubsystem == RF_TYPE_RED_DRAGON_WD)
        {

            if (numAverages <= 1)
                PrecisionToUse = RF_LOW_PRECISION;

            // for hummingbird, if the sample rate is greater than 125MHz or less than
            // or eq to 200MHz we can use the 400MHz converter and enable decimation
            // by 2 if the DDC is enabled
            if (sampleRate > 125e6 && sampleRate <= 200e6 && RfSubsystem == RF_TYPE_32_HB)
            {
                FloatS sampleClock = sampleRate * 2.0;
#ifdef USEDSPFILTERTYPE
                RF.SetDigitizer(measurePin, sampleClock, 2, numSamples, digitizerFilterType, filterDigitizer,
                                PrecisionToUse, numAverages, RF_AVERAGE_UTP, 1, MATH.Abs(rfLoOffset), RF_LO_FREQUENCY,
                                digLoFrequency);
#else
                RF.SetDigitizer(measurePin, sampleClock, 2, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(rfLoOffset), RF_LO_FREQUENCY, digLoFrequency);
#endif
            }
            else
            {

#ifdef USEDSPFILTERTYPE
                RF.SetDigitizer(measurePin, sampleRate, numSamples, digitizerFilterType, filterDigitizer,
                                PrecisionToUse, numAverages, RF_AVERAGE_UTP, 1, MATH.Abs(rfLoOffset), RF_LO_FREQUENCY,
                                digLoFrequency);
#else
                RF.SetDigitizer(measurePin, sampleRate, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(rfLoOffset), RF_LO_FREQUENCY, digLoFrequency);
#endif
            }
        }
        else
        {
            // Everything else
            RF.SetDigitizer(measurePin, sampleRate, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                            RF_AVERAGE_UTP, 1, MATH.Abs(rfLoOffset), RF_LO_FREQUENCY, digLoFrequency);
        }
    }

    // Order dependence between set measure and set digitizer Do red dragon down
    // here
    // all other instruments above
    if (RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {
        RF.SetMeasureUser(measurePin, RF_SCALAR, measureLevel, measureFrequency, rfLoOffset, FilterTypeToUse,
                          IfFilterFreqToUse, DiplexerToUse, performanceToUse);
    }

    if (RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN || RfSubsystem == RF_TYPE_RED_DRAGON ||
        RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {
        if (m_measureTimeDomainCorrectionEnabled)
            RF.EnableTimeDomainCalibration(measurePin);
        else
            RF.DisableTimeDomainCalibration(measurePin);
    }

    trigger.ExecBeforeMeasurePrepare(measurePin);

    RF.Prepare();  // DN

    trigger.ExecAfterPrepare();
    trigger.ExecAfterMeasurePrepare(measurePin);

    m_MeasureTriggerSourceType = trigger.GetTriggerType();

    m_NumAveragesCache  = numAverages;
    m_NumSamplesCache   = numSamples;
    m_SampleRateCache   = sampleRate;
    m_MeasureFreqCache  = measureFrequency;
    m_DigLoFreqCache    = digLoFrequency;
    m_MeasureIsComplete = false;
    m_measureOverrange  = false;
    // m_MeasureDiplexer = DiplexerToUse;
    // m_MeasureDigitizerFilterType = digitizerFilterType;
    // m_MeasureIfFilter = IfFilterFreqToUse;
    // m_MeasureDigFilter = filterDigitizer;
}

// New MeasureSetup overload that take in Converter Rate and Decimation Ratio instead of Sample Rate
void ModDemodHw::MeasureSetup(const PinM &measurePin, 
                    const FloatM &measureLevel, 
                    const FloatS &measureFrequency, 
                    const FloatS &rfLoOffset,
                    const SampleRateCombo &srCombo,  
                    const UnsignedS &numSamples, 
                    const UnsignedS &numAverages,  
                    const MeasureFilterCombo &filtCombo, 
                    const FloatS &digLoFrequency, 
                    RfTriggerSource &trigger)
{
    FloatS ConverterRate = srCombo.ConverterRate();
    UnsignedS DecimationRatio = srCombo.DecimationRatio();
    FloatS SampleRate = srCombo.SampleRate();
    
        // printf("In MeasureSetup\n");
    if (m_MeasureSetupMode == RF_ACTIVE_SITES)
    {
        RF.DefineSetup(MD_HW_MSR_SETUP_STRING, measurePin, RF_MEASURE);
        RF.ResolveSetup(MD_HW_MSR_SETUP_STRING);
        RF.SelectSetup(MD_HW_MSR_SETUP_STRING);
    }
    else
    {
        //SiteContextType theType = SELECTED_SITES_TYPE; // LOADED_SITES_TYPE;
        //if (m_MeasureSetupMode == RF_LOADED_SITES)
            //theType = LOADED_SITES_TYPE;
            
        SiteContextType theType = GetMsrSiteContext();

        SitesContext cxt(theType); // WHY DO I NEED THIS>!>!>!
        RF.DefineSetup(MD_HW_MSR_SETUP_STRING, measurePin, RF_MEASURE);
        RF.ResolveSetup(MD_HW_MSR_SETUP_STRING);
        RF.SelectSetup(MD_HW_MSR_SETUP_STRING);
    }

    m_MeasurePinCache = measurePin;

    DisconnectTriggers();

    m_OffsetSamples   = UTL_VOID;
    m_ReadbackSamples = UTL_VOID;

    // User DSA
    if ((RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD) && 
                  ModDemodPortExpManager::get().IsPORTEXPInstalled())
    {
        bool attenUserCallRequired = false;
        FloatM attenUserValues = GetAttenUser(measurePin, /*IsNewRFSetup?*/true, /*deleteCache?*/true, attenUserCallRequired);
        if (attenUserCallRequired)
            RF.SetAttenUser(measurePin, attenUserValues);
    }

    m_loOffsetCache = rfLoOffset;

    RFPerformanceS performanceToUse = RF_PERFORMANCE_HIGH_LINEARITY;
    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN ||
        RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {
        performanceToUse = RF_PERFORMANCE_HIGH_SNR;
    }

    if (m_MeasureRangingMode != RF_RANGE_DEFAULT)
    {

        if (m_MeasureRangingMode == RF_RANGE_HIGH_LINEARITY)
            performanceToUse = RF_PERFORMANCE_HIGH_LINEARITY;
        else
        {
#ifndef NOENHANCEDSNR
            if (m_MeasureRangingMode == RF_RANGE_ENHANCED_SNR)
                performanceToUse = RF_PERFORMANCE_ENHANCED_SNR;
            else
#endif
                performanceToUse = RF_PERFORMANCE_HIGH_SNR;
        }
    }
    // RF.SetMeasureUser (measurePin, RF_INCIDENT, measureLevel, measureFrequency,
    // rfLoOffset, FilterTypeToUse, IfFilterFreqToUse,
    // DiplexerToUse,performanceToUse );
    //  RF.SetMeasureUser (measurePin, RF_SCALAR, measureLevel, measureFrequency,
    //  rfLoOffset, FilterTypeToUse, IfFilterFreqToUse, DiplexerToUse,
    //  RF_PERFORMANCE_HIGH_SNR);
    m_HighSideLoCache = false;
    if (rfLoOffset > 0.0)
        m_HighSideLoCache = true;

    FloatS        DiplexerToUse = filtCombo.DiplexerFreq();
    RFFilterTypeS FilterTypeToUse = filtCombo.RfFilterType();
    FloatS        IfFilterFreqToUse = filtCombo.IfFilterFreq();
    // There is an order dependence between set digitizer and set measure user
    // so for red dragon we will do this after the set digitizer
    // but leave the order the same for the other instruments to not break
    // anything...
    if (RfSubsystem != RF_TYPE_RED_DRAGON && RfSubsystem != RF_TYPE_RED_DRAGON_WD)
    {
        RF.SetMeasureUser(measurePin, RF_SCALAR, measureLevel, measureFrequency, rfLoOffset, FilterTypeToUse,
                          IfFilterFreqToUse, DiplexerToUse, performanceToUse);
    }

    // printf("Diplexer to Use = ");DiplexerToUse.Print();
    // printf("IfFiter To Use = "); IfFilterFreqToUse.Print();
    // printf("Filter Digitizer = "); FilterTypeToUse.Print();

    RFPrecisionS PrecisionToUse = RF_LOW_PRECISION; // RF_HIGH_PRECISION;
    DSPFilterTypeS digitizerFilterType = filtCombo.DigFilterType();
    FloatS filterDigitizer = filtCombo.DigFilterFreq();
    if (digLoFrequency == 0.0)                      // LO is at DC, we are real
    {
        m_IsComplexCache = false;
        if (numAverages > 1)
            PrecisionToUse = RF_HIGH_PRECISION;
        // if(PrecisionToUse == RF_LOW_PRECISION)
        // printf("LOW PRECISION !\n");
        if (RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN || RfSubsystem == RF_TYPE_RED_DRAGON ||
            RfSubsystem == RF_TYPE_RED_DRAGON_WD)
#ifdef USEDSPFILTERTYPE
            RF.SetDigitizer(measurePin, ConverterRate, DecimationRatio, numSamples, digitizerFilterType, filterDigitizer, PrecisionToUse,
                            numAverages, RF_AVERAGE_UTP, 1, false);
#else
            RF.SetDigitizer(measurePin, ConverterRate, DecimationRatio, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                            RF_AVERAGE_UTP, 1, false);
#endif
        else
            RF.SetDigitizer(measurePin, ConverterRate, DecimationRatio, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                            RF_AVERAGE_UTP, 1, false);
    }
    else
    {
        PrecisionToUse   = RF_HIGH_PRECISION;
        m_IsComplexCache = true;

        if (RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN || RfSubsystem == RF_TYPE_RED_DRAGON ||
            RfSubsystem == RF_TYPE_RED_DRAGON_WD)
        {

            if (numAverages <= 1)
                PrecisionToUse = RF_LOW_PRECISION;



#ifdef USEDSPFILTERTYPE
            RF.SetDigitizer(measurePin, ConverterRate, DecimationRatio, numSamples, digitizerFilterType, filterDigitizer,
                            PrecisionToUse, numAverages, RF_AVERAGE_UTP, 1, MATH.Abs(rfLoOffset), RF_LO_FREQUENCY,
                                digLoFrequency);
#else
            RF.SetDigitizer(measurePin, ConverterRate, DecimationRatio, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                            RF_AVERAGE_UTP, 1, MATH.Abs(rfLoOffset), RF_LO_FREQUENCY, digLoFrequency);
#endif
        }
        else
        {
            // Everything else
            RF.SetDigitizer(measurePin, ConverterRate, DecimationRatio, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                            RF_AVERAGE_UTP, 1, MATH.Abs(rfLoOffset), RF_LO_FREQUENCY, digLoFrequency);
        }
    }

    // Order dependence between set measure and set digitizer Do red dragon down
    // here
    // all other instruments above
    if (RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {
        RF.SetMeasureUser(measurePin, RF_SCALAR, measureLevel, measureFrequency, rfLoOffset, FilterTypeToUse,
                          IfFilterFreqToUse, DiplexerToUse, performanceToUse);
    }

    if (RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN || RfSubsystem == RF_TYPE_RED_DRAGON ||
        RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {
        if (m_measureTimeDomainCorrectionEnabled)
            RF.EnableTimeDomainCalibration(measurePin);
        else
            RF.DisableTimeDomainCalibration(measurePin);
    }

    trigger.ExecBeforeMeasurePrepare(measurePin);
    
    RF.Prepare();  // DN

    trigger.ExecAfterPrepare();
    trigger.ExecAfterMeasurePrepare(measurePin);

    m_MeasureTriggerSourceType = trigger.GetTriggerType();

    m_NumAveragesCache  = numAverages;
    m_NumSamplesCache   = numSamples;
    m_SampleRateCache   = SampleRate; //ConverterRate / DecimationRatio; 
    m_MeasureFreqCache  = measureFrequency;
    m_DigLoFreqCache    = digLoFrequency;
    m_MeasureIsComplete = false;
    m_measureOverrange  = false;
    // m_MeasureDiplexer = DiplexerToUse;
    // m_MeasureDigitizerFilterType = digitizerFilterType;
    // m_MeasureIfFilter = IfFilterFreqToUse;
    // m_MeasureDigFilter = filterDigitizer;
}

// New MeasureSetup overload that takes in EnvelopePowerMeasureSetup object to setup envelop power measurement parameters
void ModDemodHw::MeasureSetup(const PinM &measurePin, 
                    const FloatM &measureLevel, 
                    const FloatS &measureFrequency, 
                    const FloatS &rfLoOffset, 
                    const FloatS &sampleRate, 
                    const UnsignedS &numSamples, 
                    const UnsignedS &numAverages,  
                    const MeasureFilterCombo &filtCombo, 
                    const FloatS &digLoFrequency,
                    const EnvelopePowerMeasureSetup &envPwrMeasSetup, 
                    RfTriggerSource &trigger)
{
        // printf("In MeasureSetup\n");
    if (m_MeasureSetupMode == RF_ACTIVE_SITES)
    {
        RF.DefineSetup(MD_HW_MSR_SETUP_STRING, measurePin, RF_MEASURE);
        RF.ResolveSetup(MD_HW_MSR_SETUP_STRING);
        RF.SelectSetup(MD_HW_MSR_SETUP_STRING);
    }
    else
    {
        //SiteContextType theType = SELECTED_SITES_TYPE; // LOADED_SITES_TYPE;
        //if (m_MeasureSetupMode == RF_LOADED_SITES)
            //theType = LOADED_SITES_TYPE;
            
        SiteContextType theType = GetMsrSiteContext();

        SitesContext cxt(theType); // WHY DO I NEED THIS>!>!>!
        RF.DefineSetup(MD_HW_MSR_SETUP_STRING, measurePin, RF_MEASURE);
        RF.ResolveSetup(MD_HW_MSR_SETUP_STRING);
        RF.SelectSetup(MD_HW_MSR_SETUP_STRING);
    }

    m_MeasurePinCache = measurePin;

    DisconnectTriggers();

    m_OffsetSamples   = UTL_VOID;
    m_ReadbackSamples = UTL_VOID;

    // User DSA
    if ((RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD) && 
                  ModDemodPortExpManager::get().IsPORTEXPInstalled())
    {
        bool attenUserCallRequired = false;
        FloatM attenUserValues = GetAttenUser(measurePin, /*IsNewRFSetup?*/true, /*deleteCache?*/true, attenUserCallRequired);
        if (attenUserCallRequired)
            RF.SetAttenUser(measurePin, attenUserValues);
    }

    m_loOffsetCache = rfLoOffset;

    RFPerformanceS performanceToUse = RF_PERFORMANCE_HIGH_LINEARITY;
    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN ||
        RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {
        performanceToUse = RF_PERFORMANCE_HIGH_SNR;
    }

    if (m_MeasureRangingMode != RF_RANGE_DEFAULT)
    {

        if (m_MeasureRangingMode == RF_RANGE_HIGH_LINEARITY)
            performanceToUse = RF_PERFORMANCE_HIGH_LINEARITY;
        else
        {
#ifndef NOENHANCEDSNR
            if (m_MeasureRangingMode == RF_RANGE_ENHANCED_SNR)
                performanceToUse = RF_PERFORMANCE_ENHANCED_SNR;
            else
#endif
                performanceToUse = RF_PERFORMANCE_HIGH_SNR;
        }
    }
    // RF.SetMeasureUser (measurePin, RF_INCIDENT, measureLevel, measureFrequency,
    // rfLoOffset, FilterTypeToUse, IfFilterFreqToUse,
    // DiplexerToUse,performanceToUse );
    //  RF.SetMeasureUser (measurePin, RF_SCALAR, measureLevel, measureFrequency,
    //  rfLoOffset, FilterTypeToUse, IfFilterFreqToUse, DiplexerToUse,
    //  RF_PERFORMANCE_HIGH_SNR);
    m_HighSideLoCache = false;
    if (rfLoOffset > 0.0)
        m_HighSideLoCache = true;

    FloatS        DiplexerToUse = filtCombo.DiplexerFreq();
    RFFilterTypeS FilterTypeToUse = filtCombo.RfFilterType();
    FloatS        IfFilterFreqToUse = filtCombo.IfFilterFreq();
    // There is an order dependence between set digitizer and st measure usre
    // so for red dragon we will do this after the set digitizer
    // but leave the order the same for the other instruments to not break
    // anything...
    if (RfSubsystem != RF_TYPE_RED_DRAGON && RfSubsystem != RF_TYPE_RED_DRAGON_WD)
    {
        RF.SetMeasureUser(measurePin, RF_SCALAR, measureLevel, measureFrequency, rfLoOffset, FilterTypeToUse,
                          IfFilterFreqToUse, DiplexerToUse, performanceToUse);
    }

    // printf("2:Diplexer to Use = ");DiplexerToUse.Print();
    // printf("2:IfFiter To Use = "); IfFilterFreqToUse.Print();
    // printf("2:Filter Digitizer = "); FilterTypeToUse.Print();


    RFPrecisionS PrecisionToUse = RF_LOW_PRECISION; // RF_HIGH_PRECISION;
    DSPFilterTypeS digitizerFilterType = filtCombo.DigFilterType();
    FloatS filterDigitizer = filtCombo.DigFilterFreq();
    if (digLoFrequency == 0.0)                      // LO is at DC, we are real
    {
        m_IsComplexCache = false;
        if (numAverages > 1)
            PrecisionToUse = RF_HIGH_PRECISION;
        // if(PrecisionToUse == RF_LOW_PRECISION)
        // printf("LOW PRECISION !\n");
        if (RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN || RfSubsystem == RF_TYPE_RED_DRAGON ||
            RfSubsystem == RF_TYPE_RED_DRAGON_WD)
#ifdef USEDSPFILTERTYPE
            RF.SetDigitizer(measurePin, sampleRate, numSamples, digitizerFilterType, filterDigitizer, PrecisionToUse,
                            numAverages, RF_AVERAGE_UTP, 1, false);
#else
            RF.SetDigitizer(measurePin, sampleRate, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                            RF_AVERAGE_UTP, 1, false);
#endif
        else
            RF.SetDigitizer(measurePin, sampleRate, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                            RF_AVERAGE_UTP, 1, false);
    }
    else
    {
        PrecisionToUse   = RF_HIGH_PRECISION;
        m_IsComplexCache = true;

        if (RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN || RfSubsystem == RF_TYPE_RED_DRAGON ||
            RfSubsystem == RF_TYPE_RED_DRAGON_WD)
        {

            if (numAverages <= 1)
                PrecisionToUse = RF_LOW_PRECISION;

            // for hummingbird, if the sample rate is greater than 125MHz or less than
            // or eq to 200MHz we can use the 400MHz converter and enable decimation
            // by 2 if the DDC is enabled
            if (sampleRate > 125e6 && sampleRate <= 200e6 && RfSubsystem == RF_TYPE_32_HB)
            {
                FloatS sampleClock = sampleRate * 2.0;
#ifdef USEDSPFILTERTYPE
                RF.SetDigitizer(measurePin, sampleClock, 2, numSamples, digitizerFilterType, filterDigitizer,
                                PrecisionToUse, numAverages, RF_AVERAGE_UTP, 1, MATH.Abs(rfLoOffset), RF_LO_FREQUENCY,
                                digLoFrequency);
#else
                RF.SetDigitizer(measurePin, sampleClock, 2, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(rfLoOffset), RF_LO_FREQUENCY, digLoFrequency);
#endif
            }
            else
            {

#ifdef USEDSPFILTERTYPE
                RF.SetDigitizer(measurePin, sampleRate, numSamples, digitizerFilterType, filterDigitizer,
                                PrecisionToUse, numAverages, RF_AVERAGE_UTP, 1, MATH.Abs(rfLoOffset), RF_LO_FREQUENCY,
                                digLoFrequency);
#else
                RF.SetDigitizer(measurePin, sampleRate, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(rfLoOffset), RF_LO_FREQUENCY, digLoFrequency);
#endif
            }
        }
        else
        {
            // Everything else
            RF.SetDigitizer(measurePin, sampleRate, numSamples, filterDigitizer, PrecisionToUse, numAverages,
                            RF_AVERAGE_UTP, 1, MATH.Abs(rfLoOffset), RF_LO_FREQUENCY, digLoFrequency);
        }
    }

    // Order dependence between set measure and set digitizer Do red dragon down
    // here
    // all other instruments above
    if (RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {
        RF.SetMeasureUser(measurePin, RF_SCALAR, measureLevel, measureFrequency, rfLoOffset, FilterTypeToUse,
                          IfFilterFreqToUse, DiplexerToUse, performanceToUse);
    }

    if (RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN || RfSubsystem == RF_TYPE_RED_DRAGON ||
        RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {
        if (m_measureTimeDomainCorrectionEnabled)
            RF.EnableTimeDomainCalibration(measurePin);
        else
            RF.DisableTimeDomainCalibration(measurePin);
    }

    trigger.ExecBeforeMeasurePrepare(measurePin);
    
    UnsignedS holdSamples(0), windowSamples(0);
    
    if (envPwrMeasSetup.Hold() == UTL_VOID && envPwrMeasSetup.Window() == UTL_VOID)
    {
       holdSamples = UnsignedS((unsigned int)(envPwrMeasSetup.TimeGateStart() * sampleRate));
       windowSamples = UnsignedS((unsigned int)(envPwrMeasSetup.TimeGateDuration() * sampleRate));         
    }
    else
    {
       holdSamples = envPwrMeasSetup.Hold();
       windowSamples = envPwrMeasSetup.Window();
    }
    
    if ((holdSamples + windowSamples) > numSamples){
       fprintf(stderr, "ModDemodHw::MeasureSetup-> Error, envelop power measurement setting "
                            "holdSamples(%d) + windowSamples(%d) exceeds capture samples(%d)\n",
                            (unsigned int)holdSamples, (unsigned int) windowSamples,(unsigned int) numSamples);
    }                               
                            
    //check if hold and window exceed capture point compare to DigN
    RF.SetMeasureEnvelopePower(PinML(measurePin), windowSamples, holdSamples, envPwrMeasSetup.Decimation());

    RF.Prepare();  // DN

    trigger.ExecAfterPrepare();
    trigger.ExecAfterMeasurePrepare(measurePin);

    m_MeasureTriggerSourceType = trigger.GetTriggerType();

    m_NumAveragesCache  = numAverages;
    m_NumSamplesCache   = numSamples;
    m_SampleRateCache   = sampleRate;
    m_MeasureFreqCache  = measureFrequency;
    m_DigLoFreqCache    = digLoFrequency;
    m_MeasureIsComplete = false;
    m_measureOverrange  = false;
    // m_MeasureDiplexer = DiplexerToUse;
    // m_MeasureDigitizerFilterType = digitizerFilterType;
    // m_MeasureIfFilter = IfFilterFreqToUse;
    // m_MeasureDigFilter = filterDigitizer;
}


///

BoolM ModDemodHw::Measure()
{

    FloatS captureTime = m_NumSamplesCache / m_SampleRateCache;
    captureTime *= FloatS((double)m_NumAveragesCache);

    return (Measure(captureTime * 1.5));
}
BoolM ModDemodHw::Measure(const FloatS &timeout)
{
    Profiler p(__PRETTY_FUNCTION__);
    if (m_MeasureTriggerSourceType != RF_TRIGGER_SOURCE_NONE)
    {
        fprintf(stderr, "ModdemodHw::Measure() -> Warning: Measure port has "
                        "trigger enabled.\n A trigger must be generated to "
                        "initiate the measurement!\n Please consider "
                        "ModDemodHw::StartMeasure() for triggered measurements\n");
    }

    BoolM timedOOt = false;
    RF.SelectSetup(MD_HW_MSR_SETUP_STRING);
    // timeout.Print();
    RF.SetTimeout(timeout);

    RF.StartMeasure(m_MeasurePinCache);

    //  TIME.Wait(timeout );

    timedOOt = RF.Wait(m_MeasurePinCache);

    UnsignedM offsetToUse  = 0;
    UnsignedS samplesToUse = m_NumSamplesCache;
    if (m_OffsetSamples != UTL_VOID && m_ReadbackSamples != UTL_VOID)
    {
        if (m_OffsetSamples + m_ReadbackSamples <= m_NumSamplesCache)
        {
            offsetToUse  = m_OffsetSamples;
            samplesToUse = m_ReadbackSamples;
        }
        else
        {

            fprintf(stderr, "ModDemodHw::Measure-> Error, requested readback "
                            "samples+ offset exceeds capture period\n");
        }
    }

    if (m_IsComplexCache)
        m_DigitizerWaveformCache.Resize(samplesToUse * 2, SV_CONTENT_LOSE);
    else
        m_DigitizerWaveformCache.Resize(samplesToUse, SV_CONTENT_LOSE);

    if (timedOOt.AnyEqual(true))
    {
        fprintf(stderr, "Error: Measurement timed out in: ModDemodHw::Measure()\n");
        timedOOt.Print();
    }

    BoolM flagz;
    RF.ReadDigitizerOverrangeFlag(m_MeasurePinCache, flagz);
    m_measureOverrange = flagz;
    if (flagz.AnyEqual(true))
    {
        if (m_warningsEnabled)
        {
            fprintf(stderr, "ModDemodHw::Measure -> Warning: digitizer is clipping!!!! -- ");
            flagz.Print();
        }
    }

    // TIME.StartTimer();
    // RF.ReadTimeDomain(m_MeasurePinCache, RF_DATA_RAW, m_DigitizerWaveformCache,
    // UTL_VOID);

    if (!SYS.TesterSimulated())
        RF.ReadTimeDomain(m_MeasurePinCache, offsetToUse, samplesToUse, RF_DATA_RAW, m_DigitizerWaveformCache,
                          UTL_VOID);
    else
        MD_MATH.GaussianNoise(0.0, 0.01, m_DigitizerWaveformCache);

    // FloatS stopt = TIME.StopTimer();
    // printf("Time = %f\n", stopt.GetScalarValue());
    // m_DigitizerWaveformCache.GetSize().Print();
    m_IfCalfactor = 0.0;
    RF.ReadCalFactorsRF(m_MeasurePinCache, m_RfCalfactor);

    //  m_loOffsetCache.Print();
    if (!SYS.TesterSimulated())
    {
        if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN ||
            RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
            RF.ReadCalFactorsIF(m_MeasurePinCache, MATH.Abs(m_loOffsetCache),
                                m_IfCalfactor); // THIS NEEDS TO BE SPR'd both
                                                // positive and negative IF's are
                                                // ok....
        else
            RF.ReadCalFactorsIF(m_MeasurePinCache, m_loOffsetCache, m_IfCalfactor);
    }
    else
    {
        m_IfCalfactor = 0.0;
    }
    // m_IfCalfactor.Print();
    m_MeasureIsComplete = true;

    return (timedOOt);
}
void ModDemodHw::StartMeasure(const StringS &syncRef, const RfTriggerEdgeMode &triggerEdge)
{
    Profiler p(__PRETTY_FUNCTION__);
    RF.SelectSetup(MD_HW_MSR_SETUP_STRING);

    //  if(syncRef != "" || syncRef != UTL_VOID || syncRef.Length()>0) //Issue in
    //  1709 where the driver now throws an error if we go into thos code. The
    //  logic here will always run through if the default parameters are not used,
    //  so we need to modify
    if (syncRef.Length() > 0)
    {
        if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_16 || RfSubsystem == RF_TYPE_32_HB ||
            RfSubsystem == RF_TYPE_RAVEN || RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
        {
            RF.ConnectTrigger(m_MeasurePinCache, DSP_TRIGGER_START, syncRef, DSP_TRIGGER_RISING);
        }
        else // Nighthawk
        {
            if (syncRef == NIGHTHAWK_TRIGGER_SYNCREF)
            {

                DSPTriggerEventS trig = DSP_TRIGGER_RISING;
                if (triggerEdge == RF_FALLING_EDGE)
                    trig = DSP_TRIGGER_FALLING;

                RF.ConnectDUTTrigger(m_MeasurePinCache, DSP_TRIGGER_START, trig);
                m_dutTriggerCache = true;
            }
        }
    }

    RF.StartMeasure(m_MeasurePinCache);
}

void ModDemodHw::StartMeasure(const FloatM &rfTriggerLevel, const FloatS &filterPeriod, const FloatM &triggerDelay,
                              const RfTriggerEdgeMode &triggerEdge)
{
    Profiler p(__PRETTY_FUNCTION__);

#ifdef NH_API_INCLUDED

    RF.SelectSetup(MD_HW_MSR_SETUP_STRING);
    RF.ConnectTrigger(m_MeasurePinCache, DSP_TRIGGER_ENVELOPE_DETECTOR);

    DSPTriggerEventS trig = DSP_TRIGGER_RISING;
    if (triggerEdge == RF_FALLING_EDGE)
        trig = DSP_TRIGGER_FALLING;

    RF.SetEnvelopeTriggerLevel(m_MeasurePinCache, rfTriggerLevel, filterPeriod, trig, false);
    RF.SetTriggerDelay(m_MeasurePinCache, DSP_TRIGGER_ENVELOPE_DETECTOR, triggerDelay);

    RF.StartMeasure(m_MeasurePinCache);
    m_envelopeTriggerCache = true;

#else
    printf("ModDemodHw:: API not supported in this version\n");

#endif
}

BoolM ModDemodHw::WaitForMeasure(const FloatS &timeoutPeriod)
{
    Profiler p(__PRETTY_FUNCTION__);
    BoolM timedOOt = false;

    RF.SetTimeout(timeoutPeriod);

    timedOOt = RF.Wait(m_MeasurePinCache);
    //////WARNING WARNING DUPLICATE CODE ALERT
    UnsignedM offsetToUse  = 0;
    UnsignedS samplesToUse = m_NumSamplesCache;
    if (m_OffsetSamples != UTL_VOID && m_ReadbackSamples != UTL_VOID)
    {
        if (m_OffsetSamples + m_ReadbackSamples <= m_NumSamplesCache)
        {
            offsetToUse  = m_OffsetSamples;
            samplesToUse = m_ReadbackSamples;
        }
        else
        {

            fprintf(stderr, "ModDemodHw::Measure-> Error, requested readback "
                            "samples+ offset exceeds capture period\n");
        }
    }

    if (m_IsComplexCache)
        m_DigitizerWaveformCache.Resize(samplesToUse * 2, SV_CONTENT_LOSE);
    else
        m_DigitizerWaveformCache.Resize(samplesToUse, SV_CONTENT_LOSE);

    if (timedOOt.AnyEqual(true))
    {
        if (m_warningsEnabled)
        {
            fprintf(stderr, "Error: Measurement timed out in: ModDemodHw::Measure()\n");
            timedOOt.Print();
        }
    }

    BoolM flagz;
    RF.ReadDigitizerOverrangeFlag(m_MeasurePinCache, flagz);
    m_measureOverrange = flagz;
    if (flagz.AnyEqual(true))
    {
        if (m_warningsEnabled)
        {
            fprintf(stderr, "ModDemodHw::Measure -> Warning: digitizer is clipping!!!! -- ");
            flagz.Print();
        }
    }

    // TIME.StartTimer();
    // RF.ReadTimeDomain(m_MeasurePinCache, RF_DATA_RAW, m_DigitizerWaveformCache,
    // UTL_VOID);
    if (!SYS.TesterSimulated())
    {
        RF.ReadTimeDomain(m_MeasurePinCache, offsetToUse, samplesToUse, RF_DATA_RAW, m_DigitizerWaveformCache,
                          UTL_VOID);
        //      RF.ReadTimeDomain(m_MeasurePinCache,offsetToUse, samplesToUse,
        //      RF_DATA_CALIBRATED, m_DigitizerWaveformCache, UTL_VOID);
    }
    else
        MD_MATH.GaussianNoise(0.0, 0.01, m_DigitizerWaveformCache);

    //    if(m_IsComplexCache)
    //        m_DigitizerWaveformCache.Resize(m_NumSamplesCache*2,
    //        SV_CONTENT_LOSE);
    //    else
    //        m_DigitizerWaveformCache.Resize(m_NumSamplesCache, SV_CONTENT_LOSE);
    //
    //    if(timedOOt.AnyEqual(true))
    //        fprintf(stderr, "Error: Measurement timed out in:
    //        ModDemodHw::WaitForMeasure()\n");
    //
    //    RF.ReadTimeDomain(m_MeasurePinCache, RF_DATA_RAW,
    //    m_DigitizerWaveformCache, UTL_VOID);
    //

    m_IfCalfactor = 0.0;
    RF.ReadCalFactorsRF(m_MeasurePinCache, m_RfCalfactor);
    if (!SYS.TesterSimulated())
    {

        if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN ||
            RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
            RF.ReadCalFactorsIF(m_MeasurePinCache, MATH.Abs(m_loOffsetCache),
                                m_IfCalfactor); // THIS NEEDS TO BE SPR'd both
                                                // positive and negative IF's are
                                                // ok....
        else
            RF.ReadCalFactorsIF(m_MeasurePinCache, m_loOffsetCache, m_IfCalfactor);
    }

    DisconnectTriggers();

    m_MeasureIsComplete = true;

    return (timedOOt);
}
void ModDemodHw::DisconnectTriggers()
{
    Profiler p(__PRETTY_FUNCTION__);
    if (m_envelopeTriggerCache)
        RF.DisconnectTrigger(m_MeasurePinCache, DSP_TRIGGER_ENVELOPE_DETECTOR);
    if (m_dutTriggerCache)
        RF.DisconnectTrigger(m_MeasurePinCache, DSP_TRIGGER_START);

    m_envelopeTriggerCache = false;
    m_dutTriggerCache      = false;
}
void ModDemodHw::SetMeasureTimeDomain(const FloatM1D &timeDomain)
{

    m_DigitizerWaveformCache = timeDomain;
    m_MeasureIsComplete      = true;
}
void ModDemodHw::SetMeasureTimeDomain(const FloatM1D &timeDomain, const FloatS &sampleRate, const BoolS &isComplex)
{
    SetMeasureTimeDomain(timeDomain);

    UnsignedS numSamples = timeDomain.GetSize();
    if (isComplex)
    {
        numSamples /= 2;
    }
    m_NumSamplesCache = numSamples;
    m_IsComplexCache  = isComplex;

    if (sampleRate != UTL_VOID)
        m_SampleRateCache = sampleRate;
}

FloatM1D ModDemodHw::GetMeasureUserComplexTimeDomain(const FloatS &userSampleRate, const FloatS &signalCenterFrequency,
                                                     const FloatS &signalBandwidth, const BoolS &calibrated)
{
    Profiler p(__PRETTY_FUNCTION__);
    if (!m_MeasureIsComplete)
    {
        fprintf(stderr, "ModDemodHW::GetMeasureTimeDomain() -> Warning::Measure is "
                        "not complete!\n");
    }
    FloatM calfactor = 0;
    FloatM scale     = 1;
    FloatS startFreq = 0.0;

    if (calibrated)
    {
        calfactor = GetMeasureCalfactor();
        scale     = MATH.Pow(10, calfactor / 20.0);
    }

    if ((userSampleRate == m_SampleRateCache) && (signalCenterFrequency == m_MeasureFreqCache) &&
        ((signalBandwidth == m_SampleRateCache) || (signalBandwidth == UTL_VOID)) && m_IsComplexCache)
    {
        return (m_DigitizerWaveformCache * scale);
    }
    // printf("Resampler\n");
    if (m_IsComplexCache)
    {
        FloatS freqOffset = -((m_loOffsetCache) + m_DigLoFreqCache);
        startFreq         = m_MeasureFreqCache - freqOffset;
    }
    else
    {
        double aliasfreq;
        int    NyquistBand = ((int)(fabs(m_loOffsetCache) / (m_SampleRateCache / 2.0)));
        if ((NyquistBand % 2) == 0)
            aliasfreq = fabs(m_loOffsetCache.GetScalarValue()) - (((double)NyquistBand) * (m_SampleRateCache / 2.0));
        else
            aliasfreq =
                (((double)NyquistBand + 1) * (m_SampleRateCache / 2.0)) - fabs(m_loOffsetCache.GetScalarValue());

        startFreq = m_MeasureFreqCache - aliasfreq;
    }

    FloatS bw = signalBandwidth;
    if (signalBandwidth == UTL_VOID)
    {

        if (m_SampleRateCache < userSampleRate)
        {
            bw = m_SampleRateCache;

            if (!m_IsComplexCache)
                bw /= 2.0;
        }
        else
        {
            bw = userSampleRate;
        }
    }
    Channelizer thechan(m_SampleRateCache, m_IsComplexCache, startFreq, 1);
    thechan.AddChannel(signalCenterFrequency, bw, userSampleRate);
    thechan.Channelize(m_DigitizerWaveformCache);

    FloatM1D newTimeDomain;
    thechan.RetrieveTimeDomain(0, newTimeDomain);

    newTimeDomain /= m_NumSamplesCache;

    return (newTimeDomain * scale);
}
FloatM1D ModDemodHw::GetMeasureTimeDomain(const BoolS &calibrated)
{
    Profiler p(__PRETTY_FUNCTION__);
    if (!m_MeasureIsComplete)
    {
        fprintf(stderr, "ModDemodHW::GetMeasureTimeDomain() -> Warning::Measure is "
                        "not complete!\n");
    }

    if (calibrated)
    {
        FloatM calfactor = 0;
        FloatM scale     = 1;
        calfactor        = GetMeasureCalfactor();
        scale            = MATH.Pow(10, calfactor / 20.0);
        return (m_DigitizerWaveformCache * scale);
    }
    return (m_DigitizerWaveformCache);
}
FloatS          ModDemodHw::GetMeasurePeriod() { return (FloatS((double)m_NumSamplesCache) / m_SampleRateCache); }
FloatM          ModDemodHw::GetMeasureCalfactor() { return (m_RfCalfactor + m_IfCalfactor); }
RfPowerSpectrum ModDemodHw::GetMeasurePowerSpectrum()
{
    Profiler p(__PRETTY_FUNCTION__);
    RfPowerSpectrum testDebug;
    FloatM1D        junk                         = GetMeasureTimeDomain();
    BoolS inverseNeeded(false);


    if (m_IsComplexCache)
    {
        inverseNeeded = (
                         ((m_DigLoFreqCache < 0) && ( m_HighSideLoCache == true)) ||
                         ((m_DigLoFreqCache > 0) && ( m_HighSideLoCache == false))
                        ) ? false : true;
        FloatS freqOffset = MATH.Abs(m_loOffsetCache) - MATH.Abs(m_DigLoFreqCache);
        if(m_HighSideLoCache)
            freqOffset = -1*freqOffset;

        testDebug.CreateFromCplxTime(junk, m_SampleRateCache, m_SampleRateCache / (junk.GetSize() / 2),
                                     m_MeasureFreqCache - freqOffset, 0.9);
    }
    else
    {
        double startFreq;
        double aliasfreq;
        int    NyquistBand = ((int)(fabs(m_loOffsetCache) / (m_SampleRateCache / 2.0)));
        if ((NyquistBand % 2) == 0)
            aliasfreq = fabs(m_loOffsetCache.GetScalarValue()) - (((double)NyquistBand) * (m_SampleRateCache / 2.0));
        else
            aliasfreq =
                (((double)NyquistBand + 1) * (m_SampleRateCache / 2.0)) - fabs(m_loOffsetCache.GetScalarValue());

        startFreq = m_MeasureFreqCache - aliasfreq;
        if (m_HighSideLoCache)
        {
            inverseNeeded = true;
            FloatS loFreq = m_MeasureFreqCache + aliasfreq;
            startFreq     = loFreq - (m_SampleRateCache / 2.0);

            // printf("Alias freq = %f   \n", startFreq);
        }
        testDebug.CreateFromRealTime(junk, m_SampleRateCache, m_SampleRateCache / (junk.GetSize()), startFreq, 0.9);
    }

    if (inverseNeeded)
        testDebug.SetSpectralInversion(true);

    return (testDebug);
}
RfPowerSpectrum ModDemodHw::GetMeasurePowerSpectrum(const FloatS &desiredRbw, const BoolS &allowCompensationForHiSideLo,
                                                    const FloatS &              percentOverlap,
                                                    const SpectrumDetectorMode &detectorMode)
{
    Profiler p(__PRETTY_FUNCTION__);
    RfPowerSpectrum testDebug;
    FloatM1D        junk = GetMeasureTimeDomain();
    BoolS inverseNeeded(false);

    if (m_IsComplexCache)
    {
        inverseNeeded = (
                         ((m_DigLoFreqCache < 0) && ( m_HighSideLoCache == true)) ||
                         ((m_DigLoFreqCache > 0) && ( m_HighSideLoCache == false))
                        ) ? false : true;
                        
        FloatS freqOffset(0.0);
        if (inverseNeeded && allowCompensationForHiSideLo) {
            freqOffset = MATH.Abs(m_loOffsetCache) - MATH.Abs(m_DigLoFreqCache);
            if(m_HighSideLoCache)
                freqOffset = -1*freqOffset;
        }
        else {             
         freqOffset = -((m_loOffsetCache) + m_DigLoFreqCache); // oct 25, 2013, was 0.0
        }

        testDebug.CreateFromCplxTime(junk, m_SampleRateCache, desiredRbw, m_MeasureFreqCache - freqOffset,
                                     percentOverlap, detectorMode);
    }
    else
    {
        double startFreq;
        double aliasfreq;
        int    NyquistBand = ((int)(fabs(m_loOffsetCache) / (m_SampleRateCache / 2.0)));
        if ((NyquistBand % 2) == 0)
            aliasfreq = fabs(m_loOffsetCache.GetScalarValue()) - (((double)NyquistBand) * (m_SampleRateCache / 2.0));
        else
            aliasfreq =
                (((double)NyquistBand + 1) * (m_SampleRateCache / 2.0)) - fabs(m_loOffsetCache.GetScalarValue());
        startFreq = m_MeasureFreqCache - aliasfreq;
        if (m_HighSideLoCache && allowCompensationForHiSideLo)
        {
            inverseNeeded = true;
            FloatS loFreq = m_MeasureFreqCache + aliasfreq;
            startFreq     = loFreq - (m_SampleRateCache / 2.0);

            // printf("Alias freq = %f   \n", startFreq);
        }
        testDebug.CreateFromRealTime(junk, m_SampleRateCache, desiredRbw, m_MeasureFreqCache - aliasfreq,
                                     percentOverlap, detectorMode);
    }

    if (inverseNeeded && allowCompensationForHiSideLo)
        testDebug.SetSpectralInversion(true);

    return (testDebug);
}
RfEnvelope ModDemodHw::GetMeasureEnvelope()
{
    Profiler p(__PRETTY_FUNCTION__);
    RfEnvelope envel;
    FloatM1D   junk = GetMeasureTimeDomain();
    envel.CreateFromCplxTime(junk, m_SampleRateCache);
    return (envel);
}

FloatM ModDemodHw::GetMeasureEnvelopePower() 
{   
    FloatM Power(0.0);
    RF.ReadEnvelopePower(m_MeasurePinCache, Power, UTL_VOID);
    return(Power);
}
 
RfSiteSetupMode ModDemodHw::GetSourceSiteMode() { return (m_SourceSetupMode); }
RfSiteSetupMode ModDemodHw::GetMeasureSiteMode() { return (m_MeasureSetupMode); }
void            ModDemodHw::SetSourceSiteMode(const RfSiteSetupMode &mode) { m_SourceSetupMode = mode; }
void            ModDemodHw::SetMeasureSiteMode(const RfSiteSetupMode &mode) { m_MeasureSetupMode = mode; }

void ModDemodHw::SetSourcePowerMode(const RfSourcePowerMode &powerMode) { m_SourcePowerMode = powerMode; }
void ModDemodHw::SetSourceModLevelControl(const BoolS &modulatedAlcEnabled)
{

    m_SourceAlcEnabled = modulatedAlcEnabled;
}
BoolS ModDemodHw::GetSourceModLevelControl() { return (m_SourceAlcEnabled); }
void  ModDemodHw::SetSourceSplitMode(const BoolS &splitEnabled) { m_SourceSplitMode = splitEnabled; }
BoolS ModDemodHw::GetSourceSplitMode() { return (m_SourceSplitMode); }

void  ModDemodHw::SetSourceSplitMode(const BoolS &splitEnabled, const BoolS &portExpSplitEnabled)
{ 
    SetSourceSplitMode(splitEnabled);
    ModDemodPortExpManager::get().SetPORTEXPSplitMode(this, portExpSplitEnabled);
}
BoolS ModDemodHw::GetSourcePortExpSplitMode()
{ 
    return ModDemodPortExpManager::get().GetPORTEXPSplitMode(this);
}

RfSourcePowerMode ModDemodHw::GetSourcePowerMode() { return (m_SourcePowerMode); }
void ModDemodHw::SetBasebandHardware(RfBasebandSourceS option) { Tracker::basebandSource = option; }
RfBasebandSourceS ModDemodHw::GetBasebandHardware() { return Tracker::basebandSource; }

void              ModDemodHw::UnSetIqCorrectionObject()
{
    Profiler p(__PRETTY_FUNCTION__);
    
    CorrectionManager::get().Disable(m_IqCorrectorIndex);
    auto name = CorrectionManager::get().GetCorrector(m_IqCorrectorIndex)->GetName();
    IqCorrectorManager::getInstance()->MarkClean(name, m_IqCorrectorIndex);
}

// void ModDemodHw::SetIqCorrectionObject(IqCorrector &corrector)
void ModDemodHw::SetIqCorrectionObject(IqCorrector &corrector)
{
    Profiler p(__PRETTY_FUNCTION__);

    CorrectionManager::get().Enable(calObjectType::user, m_IqCorrectorIndex);
    CorrectionManager::get().SetUserObject(corrector.Clone(), m_IqCorrectorIndex);
    
    auto name = CorrectionManager::get().GetCorrector(m_IqCorrectorIndex)->GetName();
    IqCorrectorManager::getInstance()->MarkClean(name, m_IqCorrectorIndex);
}

void ModDemodHw::EnableSourceIqCorrection()
{
    Profiler p(__PRETTY_FUNCTION__);

    CorrectionManager::get().Enable(calObjectType::internal, m_IqCorrectorIndex);
    
    auto name = CorrectionManager::get().GetCorrector(m_IqCorrectorIndex)->GetName();
    IqCorrectorManager::getInstance()->MarkClean(name, m_IqCorrectorIndex);
}

void ModDemodHw::DisableSourceIqCorrection()
{
    CorrectionManager::get().Disable(m_IqCorrectorIndex);
    
    auto name = CorrectionManager::get().GetCorrector(m_IqCorrectorIndex)->GetName();
    IqCorrectorManager::getInstance()->MarkClean(name, m_IqCorrectorIndex);
}

void ModDemodHw::SetAttenUser(const PinM& RfPin, const FloatM& userAtten)
{
    IntM portNumbers = RfPin.GetSlotChannel();

    for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        ModDemodPortExpManager::get().SetAttenUser(this, portNumbers[*si], userAtten[*si]);
}

FloatM ModDemodHw::GetAttenUser(const PinM& RfPin)
{
    bool requiresRFcall = false;

    // call internal GetAttenUser for FloatM atten values
    return GetAttenUser(RfPin, false, false, requiresRFcall);
}

FloatM ModDemodHw::GetAttenUser(const PinM& RfPin, bool IsNewRFSetup, bool deleteCache, /*output*/bool& requiresUnisonCall)
{
    FloatM result(0.0);
    requiresUnisonCall = false;

    // skip right away if ModDemodHardware::SetAttenUser has not been called with this ModDemodHw obj
    if (!ModDemodPortExpManager::get().UsingAttenUser(this))
    {
        return result;
    }

    IntM portNumbers = RfPin.GetSlotChannel();
    for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        result[*si] = ModDemodPortExpManager::get().GetAttenUser(this, portNumbers[*si], deleteCache);
       
        // if any of Rf Pins in PinM is Port Expander pin, and value is not default 0.0dB in new setup,
        // will need to call RF.SetAttenUser() to ensure cached value is used
        if (portNumbers[*si] > 32 && (!IsNewRFSetup || (IsNewRFSetup && result[*si] != 0.0)))
            requiresUnisonCall = true;
    }
    return result;
}

FloatM ModDemodHw::GetCalResidualError(const StringS &waveName, const PinM &SourcePin, const FloatM &SourceFrequency)
{
    if(CorrectionManager::get().GetCalType(m_IqCorrectorIndex) == calObjectType::internal){
        
        bool needWavePerFreq = false;
        if (!IqCorrectorManager::getInstance()->isDirty(m_IqCorrectorIndex))
        {
            needWavePerFreq = CorrectionManager::get().GetCorrector(m_IqCorrectorIndex)->RequiresWaveformPerCenterFreq();
        }
        
        StringS name = waveName;
        if (needWavePerFreq){
            name += StringS(CONV.FloatToString(SourceFrequency[*ActiveSites.Begin()])); 
        }
        name += SourcePin.GetText();
    
        StringS oldName = waveName;
    
        TruncateForLegacyDriver(name);
        
        if(Tracker::waveformTracker.count(name)){
            return Tracker::waveformTracker.at(name).calResError;
        }
        
        return UTL_VOID;
    }

    UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                          "IQ calibration not enabled or not residual error not reported for this cal version", 
                          UTL_VOID, 
                          NO_SITES, 
                          StringS(""),
                          __FILE__, __LINE__);
                          
    return UTL_VOID;
}

IqCalStatusM ModDemodHw::GetCalStatus(const StringS &waveName, const PinM &SourcePin, const FloatM &SourceFrequency)
{
    IqCalStatusM status(CAL_NOT_RUN);
    FloatM error = GetCalResidualError(waveName, SourcePin, SourceFrequency);
    
    for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si){
        
        if(error == UTL_VOID){
            status[*si] = CAL_NOT_RUN;
        }
        else if(error[*si] < 0.0) { 
            status[*si] = CAL_READ_FROM_FILE;
        }
        else if(error[*si] < 1.0){
            status[*si] = CAL_RUN;
        }
        else {
            status[*si] = CAL_FAIL;
        }
    }
    
    return status;
}
            
void ModDemodHw::SetCalDbg(int dbg)
{
    if(CorrectionManager::get().GetCalType(m_IqCorrectorIndex) == calObjectType::internal){
        CorrectionManager::get().GetWaveCorrector(m_IqCorrectorIndex)->SetDbg(dbg);
    }
}

void ModDemodHw::StopSourceWaveform(const PinM &SourcePin) { RF.StopAWG(SourcePin, RF_MODULATION_I_Q, RF_TONE_1); }

void ModDemodHw::SourceWaveform( const PinM& SourcePin, const FloatM& SourceFrequency, const FloatM& SourceLevel, const RfModulation::RfWaveformInfo& Info, const BoolS& LoadWave, RfTriggerSource &trigger, const UnsignedS &loops)
{
    FloatS filter = 50e6;
    FloatS realChanBw = Info.GetAwgChannelBandwidth()[*ActiveSites.Begin()];
    if (realChanBw > 0)
        filter = realChanBw;

    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN ||
        RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {
        if (filter < 50e6)
            filter = 50e6;
        else 
            filter = 100*1e6;
    }

    SourceWaveform(SourcePin, Info.GetWaveId(), SourceFrequency, SourceLevel, Info.GetIArray(), Info.GetQArray(), Info.GetSampleRate(), filter, Info.GetPeakToAverage(), LoadWave,  trigger, loops);
}

void ModDemodHw::SourceWaveform(const PinM &SourcePin, const StringS &waveName, const BasicRfWaveform &wave,
                                const FloatM &SourceFrequency, const FloatM &SourceLevel, const BoolS &LoadWave,
                                RfTriggerSource &trigger, const UnsignedS &loops)
{

    FloatS filter = 50e6;
    if (wave.bbBandwidth > 0)
        filter = wave.bbBandwidth;

    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN ||
        RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {
        if (filter < 50e6)
            filter = 50e6;
    }

    // If BB Samples differs from the array size, pad it out with zeros
    UnsignedS size = wave.bbSamples;
    if (size > wave.iArray.GetSize())
    {
        //  wave.iArray.Resize(size, SV_CONTENT_KEEP);
        //  wave.qArray.Resize(size, SV_CONTENT_KEEP);

        FloatM1D iloc(wave.bbSamples, 0.0);
        FloatM1D qloc(wave.bbSamples, 0.0);
        
        {
            SitesContext cxt(LOADED_SITES_TYPE); 

            iloc.Slice(0, wave.iArray.GetSize() - 1) = wave.iArray;
            qloc.Slice(0, wave.qArray.GetSize() - 1) = wave.qArray;
        }

        SourceWaveform(SourcePin, waveName, SourceFrequency, SourceLevel, iloc, qloc, wave.bbSampleRate, filter,
                       wave.bbPeakToAverage, LoadWave, trigger, loops);
    }
    else

        SourceWaveform(SourcePin, waveName, SourceFrequency, SourceLevel, wave.iArray, wave.qArray, wave.bbSampleRate,
                       filter, wave.bbPeakToAverage, LoadWave, trigger, loops);
}
void ModDemodHw::WriteAlcFile()
{
    Profiler p(__PRETTY_FUNCTION__);

    StringS AlcPathName =
        "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/DragonRFModLevel/" + SYS.GetProgramFileName();
    if (IO.Exist(AlcPathName))
        ;
    else
    {
        SYS.Command("mkdir -p " + AlcPathName);
        SYS.Command("chmod 777 " + AlcPathName);
    }

    unsigned dragonCalDate = GetDragonRfCalDate();

    FloatM calfactor;

    SitesContext                                       cxt(LOADED_SITES_TYPE);
    std::map<StringS, std::map<int, double>>::iterator cmapi;

    std::string fname   = (std::string)(AlcPathName + "/PowerFactors.cal");
    FILE *      thefile = NULL;
    thefile             = fopen(fname.c_str(), "w");
    if (!thefile)
    {
        fprintf(stderr, "ModDemodHw::WriteAlcFile->Error, unable to write file!\n");
        return;
    }

    fprintf(thefile, "<systemCalDate>\n");

    fprintf(thefile, "    %u\n", dragonCalDate);
    fprintf(thefile, "</systemCalDate>\n\n");
    for (cmapi = m_WaveNameToPowerCorrectionMap.begin(); cmapi != m_WaveNameToPowerCorrectionMap.end(); cmapi++)
    {
        // wave name, s1, rs1, s2, rs2, s3, rs3, s4, rs4
        StringS wavename = cmapi->first;

        fprintf(thefile, "<waveAdjust>\n");
        fprintf(thefile, "      %s\n", ((std::string)wavename).c_str());
        std::map<int, double>::iterator innermap;
        for (innermap = cmapi->second.begin(); innermap != cmapi->second.end(); innermap++)
        {
            fprintf(thefile, "          %i    %f\n", innermap->first, innermap->second);
        }
        fprintf(thefile, "</waveAdjust>\n\n");
    }
    fclose(thefile);
}
void ModDemodHw::ReadAlcFile()
{
    Profiler p(__PRETTY_FUNCTION__);

    StringS AlcPathName =
        "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/DragonRFModLevel/" + SYS.GetProgramFileName();
    if (IO.Exist(AlcPathName))
        ;
    else
    {
        SYS.Command("mkdir -p " + AlcPathName);
        SYS.Command("chmod 777 " + AlcPathName);
    }
    m_WaveNameToPowerCorrectionMap.clear();

    std::string fname = (std::string)(AlcPathName + "/PowerFactors.cal");

    std::ifstream     textFile(fname.c_str(), std::ifstream::in);
    std::stringstream data_stream(std::stringstream::out | std::stringstream::in);
    data_stream << textFile.rdbuf();
    std::string   linestring;
    unsigned long line_count = 0;
    double        d;

    bool        getcaldate  = false;
    bool        getWavename = true;
    bool        getData     = true;
    std::string wavename;
    while (getline(data_stream, linestring)) // Parse each line
    {
        line_count++;
        std::vector<std::string> tokenz;

        int snum = 0;
        //  printf("%s \n", linestring.c_str());

        tokenz              = MD_MATH.split_string(linestring);
        unsigned num_tokenz = tokenz.size();
        for (int i = 0; i < num_tokenz; i++)
        {
            MD_MATH.RemoveSpecialChars(tokenz[i]);
            std::remove(tokenz[i].begin(), tokenz[i].end(), ' ');

            //  std::cout<<tokenz[i]<<std::endl;

            if (getcaldate && i == 0)
            {
                m_CalDateFromFile = MD_MATH.string_to_unsigned(tokenz[i].c_str());
                // printf("System Cal Date = %u\n", m_CalDateFromFile);
                getcaldate = false;
            }
            if (getWavename && i == 0)
            {
                wavename    = tokenz[i];
                getWavename = false;
                getData     = true;
            }
            if (getData && i == 0)
                snum = MD_MATH.string_to_unsigned(tokenz[i].c_str());
            if (getData && i == 1)
            {
                m_WaveNameToPowerCorrectionMap[StringS(wavename.c_str())][snum] =
                    MD_MATH.string_to_double(tokenz[i].c_str());
            }
            if (tokenz[i] == "</waveAdjust>")
            {
                getData = false;
            }
            if (tokenz[i] == "<systemCalDate>")
                getcaldate = true;

            if (tokenz[i] == "<waveAdjust>")
                getWavename = true;
        }
    }
    textFile.close();
}
UnsignedM ModDemodHw::GetSourceChanNum(PinM Pin, IntM eraseSize)
{
    // get channel number from pin the hard way!

    SiteContextType theType = GetSrcSiteContext(); // SELECTED_SITES_TYPE; // LOADED_SITES_TYPE;
   // if (m_SourceSetupMode == RF_LOADED_SITES)
   // {
    //    theType = LOADED_SITES_TYPE;
        //    printf("LOADED SITES!\n");
    //}
    SitesContext cxt(theType);

    StringM srcChanStr;
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si)
    {
        srcChanStr[*si] = Pin.GetChannelName(*si);
    }
    srcChanStr.Erase(0, eraseSize);

    UnsignedM srcChan;
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si)
    {
        srcChan[*si] = UnsignedS(srcChanStr[*si]);
    }
    return (srcChan);
}

UnsignedS ModDemodHw::PortIsOdd(const UnsignedS sPort)
{
    // return 1 if odd, 0 if even
    if (sPort % 2)
        return (1);
    return (0);
}

UnsignedM ModDemodHw::GetGenNums(PinM SRC)
{

    SiteContextType theType = GetSrcSiteContext(); // SELECTED_SITES_TYPE; // LOADED_SITES_TYPE;
    //if (m_SourceSetupMode == RF_LOADED_SITES)
   // {
     //   theType = LOADED_SITES_TYPE;
        //    printf("LOADED SITES!\n");
   // }
    SitesContext cxt(theType);

    UnsignedS srcGenI;
    UnsignedM srcGen;
    UnsignedM srcChan   = GetSourceChanNum(SRC, 5);
    BoolS     firstOdd  = true;
    BoolS     firstEven = true;

    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si)
    {
        if (m_SourceSplitMode)
        {
            firstOdd  = true;
            firstEven = true;
        } // RF_GEN_SPLIT mode only uses gen 1 or 2
        if (PortIsOdd(srcChan[*si]))
        {
            if (firstOdd)
            {
                srcGen[*si] = 1;
                firstOdd    = false;
            }
            else
            {
                srcGen[*si] = 3;
            } // RF_GEN_PER_PORT mode
        }
        else
        {
            if (firstEven)
            {
                srcGen[*si] = 2;
                firstEven   = false;
            }
            else
            {
                srcGen[*si] = 4;
            } // RF_GEN_PER_PORT mode
        }
        srcGenI = srcGen[*si];
    }
    return (srcGen);
}

UnsignedS ModDemodHw::GetDragonRfCalDate()
{
    UnsignedS1D str(8);
    UnsignedS   calDate;
    IntS        bytes;
    IntS        file1;
    if (IO.Exist("/ltx/testers/" + SYS.GetTesterName() + "/calfiles/RF32Calibration"))
    {
        file1 = IO.Open("/ltx/testers/" + SYS.GetTesterName() + "/calfiles/RF32Calibration", "r");
        UnsignedS byte;
        bytes = IO.Read(file1, str, NO_CONVERT);
        IO.Close(file1);
        calDate = ((str[3] << 16) & 0xFFFF0000) + ((str[2] >> 16) & 0xFFFF);
    }
    return (calDate);
}

void ModDemodHw::ResetSourceModLevelControl()
{
    Profiler p(__PRETTY_FUNCTION__);

    m_WaveNameToPowerCorrectionMap.clear();
    WriteAlcFile(); // clear the file
}
FloatM ModDemodHw::SourcePowerAlc(const PinM &SourcePin, const FloatM &SourceFrequency, FloatM1D iArray,
                                  FloatM1D qArray, const FloatS &SampleRate, const FloatS &FilterFreq,
                                  const FloatM &powerdbm, const StringS &waveName)
{
    Profiler p(__PRETTY_FUNCTION__);

   // printf("Site Context: ");
    SiteContextType theType = GetSrcSiteContext();  //SELECTED_SITES_TYPE; // LOADED_SITES_TYPE;
   // if (m_SourceSetupMode == RF_LOADED_SITES)
    //{
     //   printf("Loaded Sites\n");
      //  theType = LOADED_SITES_TYPE;
        //    printf("LOADED SITES!\n");
   // }
   // else
   // {
   //     printf("Active Sites\n");
    //}
    SitesContext cxt(theType);

    //   pcs.AdjustedSites = false;
    FloatM PowerValues = 0.0;
    // SitesContext cxt(LOADED_SITES_TYPE);

    Sites StoreSites = ActiveSites;
    if (m_SourceSetupMode == RF_LOADED_SITES)
        RunTime.SetActiveSites(LoadedSites);

    FloatM   waveformPar;
    FloatM1D cplx;

    MD_MATH.NormalizeToRss(iArray, qArray);
    MD_MATH.InterleaveComplex(iArray, qArray, cplx);
    MD_MATH.PeakToAverage(cplx, waveformPar);

    RfPowerSpectrum bbspec;
    bbspec.CreateFromCplxTime(cplx, SampleRate, 100e3, 0.0);
    ObwResults resultx = bbspec.GetObw(99.9);
    //  bbspec.Plot("BBSectrum");
    FloatM maxFreqM = MATH.Abs(resultx.CentroidFrequency + (resultx.OccupiedBandwidth / 2.0));
    FloatM minFreqM = MATH.Abs(resultx.CentroidFrequency - (resultx.OccupiedBandwidth / 2.0));
    FloatS maxFreq  = maxFreqM[*ActiveSites.Begin()];
    if (minFreqM[*ActiveSites.Begin()] > maxFreq)
        maxFreq = minFreqM[*ActiveSites.Begin()];

    printf("Signal Bandwidth [MHz] : ");
    (resultx.OccupiedBandwidth / 1e6).Print();
    printf("Baseband Filter Freq [MHz]:    ");
    (FilterFreq / 1e6).Print();

    FloatS filter     = FilterFreq;
    FloatM rfFreq     = 1e9;                                            // SourceFrequency[*ActiveSites.Begin()];
    FloatS centerFreq = resultx.CentroidFrequency[*ActiveSites.Begin()]; // FloatS(results[1]);

    FloatS ifFreq            = 150e6;
    FloatS FF                = SampleRate / iArray.GetSize();
    FloatS DigConverterClock = 200e6;
    FloatS DigDecimation     = 2.0;
    FloatS DigFs             = DigConverterClock / DigDecimation;
    double realfreq          = 50e6;

    if (RfSubsystem != RF_TYPE_32_HB)
    {
        fprintf(stderr, "ModDemodHw::SourcePowerAlc->Warning::Hummingbird "
                        "digitizer not found, unable to auto level modulated "
                        "source power\n");
        fprintf(stderr, "ModDemodHw::SourcePowerAlc->Note::This message may be "
                        "removed by disabling the SourcePowerAlc\n");
        return (0.0);
    }

    bool useBandpass = true;
    if ((maxFreq * 2) > 100e6) // wider than the BPF, do not use the BPF in this case
    {

        StringS os = SYS.GetTesterOS();

        if (!RunTime.TestForLicenseFeature("HBF400")) // hummingbird 400MHz
        {
            fprintf(stderr, "ModDemodHw::SourcePowerAlc->Warning::License not found "
                            "for Humminbird high speed ADC, unable to auto level "
                            "modulated source power\n");
            fprintf(stderr, "ModDemodHw::SourcePowerAlc->Note::source leveling for "
                            "signals with a bandwidth wider than 100MHz requires the "
                            "400MHz ADC option of the Hummingbird digitizer\n");
            return (0.0);
        }

        useBandpass = false;

        DigConverterClock = 400e6;
        DigDecimation     = 2;
        DigFs             = DigConverterClock / DigDecimation;
        ifFreq            = 100e6;
        realfreq          = 100e6;
    }

    UnsignedS DigN = (unsigned)MATH.Round(DigFs / FF);

    FloatS deciRatioFrac  = DigFs / (maxFreq * 2);
    FloatS deciStagesFrac = log2(deciRatioFrac);
    FloatS deciStages     = floor(deciStagesFrac);
    FloatS deciRatio      = pow(2, deciStages);

    if (deciRatio > 128)
        deciRatio = 128;

    FloatS DigitizerSampleRate = DigFs / deciRatio;
    DigN /= (int)deciRatio;

    UnsignedS numAverages = 512;
    if (FF != (DigitizerSampleRate / DigN))
    {
        numAverages = 1;
        fprintf(stderr, "ModDemodHw::SourcePowerAlc->Message: Averaging Has been disabled\n");
    }

    for (SiteIter itor = ActiveSites.Begin(); !itor.End(); ++itor)
    {
        if (powerdbm[*itor] < -30/*dBm*/)
        {
            fprintf(stderr, "ModDemodHw::SourcePowerAlc->Warning: Minimum level for "
                            "Alc is -30dBm. \n");
            return (0.0);
        }

        if ((numAverages == 1) && powerdbm[*itor] < -10/*dBm*/)
        {

            fprintf(stderr, "ModDemodHw::SourcePowerAlc->Warning: Minimum level for "
                            "Alc with averaging disabled is -10dBm. \n");
            return (0.0);
        }
    }

    StringS WaveName = "MD_LTXC_CalibrationWaveId";
    RF.DeleteSetup("IQz");

    printf("Generator Mode: ");
    if (m_SourceSplitMode && RfSubsystem == RF_TYPE_32_HB)
    {
        RF.DefineSetup("IQz", SourcePin, RF_SOURCE_MOD, RF_GEN_SPLIT);
        printf("Split\n");
    }
    else
    {
        RF.DefineSetup("IQz", SourcePin, RF_SOURCE_MOD, RF_GEN_PER_PORT);
        printf("Gen Per Port\n");
    }

    RF.DefineSetup("IQz", SourcePin, RF_MEASURE);
    RF.ResolveSetup("IQz");
    RF.SelectSetup("IQz");
    RF.DisconnectTrigger(SourcePin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
    RF.DefineWaveform(WaveName, SourcePin, SampleRate, filter, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
    RF.LoadWaveform(WaveName, iArray, qArray, RF_TONE_1);
    RF.DisableModulation(SourcePin);
    RF.ConnectAWG(SourcePin, RF_MODULATION_I_Q, RF_TONE_1);
    RF.SelectWaveform(WaveName, SourcePin, RF_MODULATION_I_Q, RF_TONE_1);
    RF.SetSource(SourcePin, powerdbm, rfFreq, RF_PERFORMANCE_HIGH_SNR);
    RF.SetMeasureUser(SourcePin, RF_INCIDENT, powerdbm + 3.0, rfFreq, -ifFreq, RF_FILTER_LOW_PASS, 200e6, 200e6,
                      RF_PERFORMANCE_HIGH_SNR);

    if (useBandpass)
        RF.SetDigitizer(SourcePin, FloatS(DigitizerSampleRate), DigN, (DSPFilterTypeS)DSP_FILTER_BANDPASS,
                        FloatS(150e6), RF_HIGH_PRECISION, UnsignedS(numAverages), RF_AVERAGE_UTP, UnsignedS(1),
                        FloatS(ifFreq), RF_LO_FREQUENCY, FloatS(ifFreq));
    else
        RF.SetDigitizer(SourcePin, FloatS(DigConverterClock), DigDecimation, DigN, (DSPFilterTypeS)DSP_FILTER_LOW_PASS,
                        FloatS(200e6), RF_HIGH_PRECISION, UnsignedS(numAverages), RF_AVERAGE_UTP, UnsignedS(1),
                        FloatS(ifFreq), RF_LO_FREQUENCY, FloatS(ifFreq));

    RF.Prepare();
    RF.StartAWG(SourcePin, RF_MODULATION_I_Q, RF_TONE_1);

    TIME.Wait(20e-3); // first measure
    RF.StartMeasure(SourcePin);
    RF.SetTimeout((DigN / DigitizerSampleRate) * 2 * 2.0 * numAverages);
    RF.Wait(SourcePin);

    BoolM overranged;
    RF.ReadDigitizerOverrangeFlag(SourcePin, overranged);

    if (overranged.AnyEqual(true))
    {
        fprintf(stderr, "ModDemodHw::SourcePowerAlc->ERROR: Digitizer is clipping!\n");
    }

    FloatM power;

    FloatM1D capAry;
    RF.ReadTimeDomain(SourcePin, RF_DATA_RAW, capAry, UTL_VOID);

    if (SYS.TesterSimulated())
    {
        capAry.Resize(DigN * 2);
        MD_MATH.GaussianNoise(0.0, 0.1, capAry);
    }

    RfEnvelope envel;
    envel.CreateFromCplxTime(capAry, DigitizerSampleRate);
    power          = envel.GetAveragePower();
    FloatM cwPower = power;

    /////////////////////////////////////////////////
    std::vector<InterpolateS1D> interpolators;

    FloatM1D mycalfactors;
    FloatM1D myfreqs;
    FloatM   correction       = 0.0;
    FloatM   cumulativeAdjust = 0.0;
    {
        FloatS theFreq = realfreq - minFreqM[*ActiveSites.Begin()];
        FloatM mfreq;
        FloatM maxfreq;

        mfreq   = resultx.CentroidFrequency - (resultx.OccupiedBandwidth / 2.0);
        maxfreq = resultx.CentroidFrequency + (resultx.OccupiedBandwidth / 2.0);

        theFreq = DigitizerSampleRate / 2.0 + mfreq[*ActiveSites.Begin()];

        FloatML calfactors;
        FloatML calfreqs;

        {
            FloatM powervalue = 0.0;
            FloatM scale      = 0.0;
            capAry            = (MATH.ComplexPowerFFT(capAry));

            capAry /= MATH.Max(capAry);
            FloatM1D shifted;
            MD_MATH.FftShift(capAry, shifted);
            //  VSAPlotter::PLOT.BasicLine("ASDF", "GHTY", "spectr", shifted);

            if (useBandpass)
                RF.SetDigitizer(SourcePin, FloatS(DigitizerSampleRate), DigN, (DSPFilterTypeS)DSP_FILTER_BANDPASS,
                                FloatS(150e6), RF_HIGH_PRECISION, UnsignedS(1), RF_AVERAGE_UTP, UnsignedS(1),
                                FloatS(ifFreq), RF_LO_FREQUENCY, FloatS(ifFreq));
            else
                RF.SetDigitizer(SourcePin, FloatS(DigConverterClock), DigDecimation, DigN,
                                (DSPFilterTypeS)DSP_FILTER_LOW_PASS, FloatS(200e6), RF_HIGH_PRECISION, UnsignedS(1),
                                RF_AVERAGE_UTP, UnsignedS(1), FloatS(ifFreq), RF_LO_FREQUENCY, FloatS(ifFreq));

            RF.Prepare();  // DN
            int    counter   = 0;
            FloatM stepError = 0.0;

            int    numDots    = 25;
            int    numSteps   = 250;
            double stepsize   = (maxFreq * 2) / (double)numSteps;
            int    printEvery = numSteps / numDots;

            printf("Running Receiver Sweep: 0------------------------100pct\n");
            printf("                        ");
            bool referencePassed = false;
            //  for(double freq = ifFreq+mfreq[*ActiveSites.Begin()];
            //  freq<=ifFreq+maxfreq[*ActiveSites.Begin()]   ; freq+=FF*10.0)
            for (double freq = ifFreq + mfreq[*ActiveSites.Begin()]; freq <= ifFreq + maxfreq[*ActiveSites.Begin()];
                 freq += stepsize)
            {

                if (useBandpass)
                    RF.SetDigitizer(SourcePin, FloatS(DigConverterClock), 256, DigN / (256 / DigDecimation),
                                    (DSPFilterTypeS)DSP_FILTER_BANDPASS, FloatS(150e6), RF_HIGH_PRECISION,
                                    UnsignedS(1), RF_AVERAGE_UTP, UnsignedS(1), FloatS(freq), RF_LO_FREQUENCY,
                                    FloatS(freq));
                else
                    RF.SetDigitizer(SourcePin, FloatS(DigConverterClock), 256, DigN / (256 / DigDecimation),
                                    (DSPFilterTypeS)DSP_FILTER_LOW_PASS, FloatS(200e6), RF_HIGH_PRECISION,
                                    UnsignedS(1), RF_AVERAGE_UTP, UnsignedS(1), FloatS(freq), RF_LO_FREQUENCY,
                                    FloatS(freq));

                RF.Prepare();  //DN
                RF.SetSource(SourcePin, powerdbm, rfFreq - ifFreq + freq, RF_PERFORMANCE_HIGH_SNR);

                TIME.Wait(2e-3);
                RF.StartMeasure(SourcePin);
                RF.SetTimeout((DigN / DigitizerSampleRate) * 2 * 2.0 * numAverages);
                RF.Wait(SourcePin);

                BoolM overranged;
                RF.ReadDigitizerOverrangeFlag(SourcePin, overranged);

                if (overranged.AnyEqual(true))
                {
                    fprintf(stderr, "ModDemodHw::SourcePowerAlc->ERROR: Digitizer is clipping!\n");
                }

                FloatM power;

                FloatM1D capAry;
                RF.ReadTimeDomain(SourcePin, RF_DATA_RAW, capAry, UTL_VOID);
                if (SYS.TesterSimulated())
                {
                    capAry.Resize(DigN * 2);
                    MD_MATH.GaussianNoise(0.0, 0.1, capAry);
                }
                RfEnvelope envel;
                envel.CreateFromCplxTime(capAry, DigitizerSampleRate);
                power         = envel.GetAveragePower();
                FloatM xpower = power; //-correction;   //-cwPower;

                if (counter > 0)
                {
                    FloatM lastcalfactor = calfactors.Back();
                    for (SiteIter iterator = ActiveSites.Begin(); !iterator.End(); ++iterator)
                    {

                        if (MATH.Abs((-xpower[*iterator] - stepError[*iterator]) - lastcalfactor[*iterator]) > 0.125)
                        {
                            // printf("*******STEP STEP STEP*********\n");

                            stepError[*iterator] = -xpower[*iterator] - lastcalfactor[*iterator];
                            //  stepError.Print();
                            cumulativeAdjust[*iterator] += stepError[*iterator];
                        }
                    }
                }
                xpower += stepError;
                if ((counter % printEvery) == 0)
                    printf(".");

                calfactors.PushBack(xpower * -1.0);
                calfreqs.PushBack(freq);

                // printf("%f    ", freq);
                //   xpower.Print();
                counter++;
            }
            printf("Done!\n");
            printf("\n");
            if (!referencePassed)
            {

                double freq = ifFreq;

                if (useBandpass)
                    RF.SetDigitizer(SourcePin, FloatS(DigConverterClock), 256, DigN / (256 / DigDecimation),
                                    (DSPFilterTypeS)DSP_FILTER_BANDPASS, FloatS(150e6), RF_HIGH_PRECISION,
                                    UnsignedS(1), RF_AVERAGE_UTP, UnsignedS(1), FloatS(freq), RF_LO_FREQUENCY,
                                    FloatS(freq));
                else
                    RF.SetDigitizer(SourcePin, FloatS(DigConverterClock), 256, DigN / (256 / DigDecimation),
                                    (DSPFilterTypeS)DSP_FILTER_LOW_PASS, FloatS(200e6), RF_HIGH_PRECISION,
                                    UnsignedS(1), RF_AVERAGE_UTP, UnsignedS(1), FloatS(freq), RF_LO_FREQUENCY,
                                    FloatS(freq));

                RF.Prepare();  //DN
                RF.SetSource(SourcePin, powerdbm, rfFreq, RF_PERFORMANCE_HIGH_SNR);

                TIME.Wait(2e-3); // first measure
                RF.StartMeasure(SourcePin);
                RF.SetTimeout((DigN / DigitizerSampleRate) * 2.0 * 2.0 * numAverages);
                RF.Wait(SourcePin);

                BoolM overranged;
                RF.ReadDigitizerOverrangeFlag(SourcePin, overranged);

                if (overranged.AnyEqual(true))
                {
                    fprintf(stderr, "ModDemodHw::SourcePowerAlc->ERROR: Digitizer is clipping!\n");
                }

                FloatM   power;
                FloatM1D capAry;
                RF.ReadTimeDomain(SourcePin, RF_DATA_RAW, capAry, UTL_VOID);
                if (SYS.TesterSimulated())
                {
                    capAry.Resize(DigN * 2);
                    MD_MATH.GaussianNoise(0.0, 0.1, capAry);
                }
                RfEnvelope envel;
                envel.CreateFromCplxTime(capAry, DigitizerSampleRate);
                power         = envel.GetAveragePower();
                FloatM xpower = power;

                correction = xpower;
            }
        }

        mycalfactors.Resize(calfactors[*ActiveSites.Begin()].GetSize());
        myfreqs.Resize(calfactors[*ActiveSites.Begin()].GetSize());
        for (int ii = 0; ii < calfactors.GetSize(); ii++)
        {
            mycalfactors.SetValue(ii, calfactors[ii] + correction);
            myfreqs.SetValue(ii, calfreqs[ii]);
        }

        for (SiteIter itor = ActiveSites.Begin(); !itor.End(); ++itor)
        {
            FloatS1D mcfa = mycalfactors[*itor];
            FloatS1D mcff = myfreqs[*itor];
            interpolators.push_back(InterpolateS1D(mcff, mcfa, INTERPOLATE_LINEAR));
        }

        RF.SetMeasureUser(SourcePin, RF_INCIDENT, powerdbm + 3.0, rfFreq, -ifFreq, RF_FILTER_LOW_PASS, 200e6, 200e6,
                          RF_PERFORMANCE_HIGH_SNR);

        if (useBandpass)
            RF.SetDigitizer(SourcePin, FloatS(DigitizerSampleRate), DigN, (DSPFilterTypeS)DSP_FILTER_BANDPASS,
                            FloatS(150e6), RF_HIGH_PRECISION, UnsignedS(numAverages), RF_AVERAGE_UTP, UnsignedS(1),
                            FloatS(ifFreq), RF_LO_FREQUENCY, FloatS(ifFreq));
        else
            RF.SetDigitizer(SourcePin, FloatS(DigConverterClock), DigDecimation, DigN,
                            (DSPFilterTypeS)DSP_FILTER_LOW_PASS, FloatS(200e6), RF_HIGH_PRECISION,
                            UnsignedS(numAverages), RF_AVERAGE_UTP, UnsignedS(1), FloatS(ifFreq), RF_LO_FREQUENCY,
                            FloatS(ifFreq));

        RF.SetSource(SourcePin, powerdbm, rfFreq, RF_PERFORMANCE_HIGH_SNR);

        RF.Prepare();
    }
    //////////////////////////////////////////////

    capAry.Resize(DigN * 2);
    RF.EnableModulation(SourcePin);
    TIME.Wait(20e-3); // first measure
    RF.StartMeasure(SourcePin);
    RF.Wait(SourcePin);

    RF.ReadDigitizerOverrangeFlag(SourcePin, overranged);

    if (overranged.AnyEqual(true))
    {
        fprintf(stderr, "ModDemodHw::SourcePowerAlc->ERROR: Digitizer is clipping!\n");
    }

    FloatM powerMod;

    RF.ReadTimeDomain(SourcePin, RF_DATA_RAW, capAry, UTL_VOID);
    if (SYS.TesterSimulated())
    {
        capAry.Resize(DigN * 2);
        MD_MATH.GaussianNoise(0.0, 0.1, capAry);
    }
    RfEnvelope envelMod;
    envelMod.CreateFromCplxTime(capAry, DigitizerSampleRate);
    powerMod = envelMod.GetAveragePower();

    ////////
    FloatM avgCalf = 0.0;
    int    count   = 0;
    FloatS theFreq = realfreq - minFreqM[*ActiveSites.Begin()];
    FloatM mfreq;
    FloatM maxfreq;

    {

        mfreq   = resultx.CentroidFrequency - (resultx.OccupiedBandwidth / 2.0);
        maxfreq = resultx.CentroidFrequency + (resultx.OccupiedBandwidth / 2.0);

        theFreq = DigitizerSampleRate / 2.0 + mfreq[*ActiveSites.Begin()];
    }

    FloatML calfactors;
    FloatML calfactorsInterp;

    {
        FloatM powervalue = 0.0;
        FloatM scale      = 0.0;
        capAry            = (MATH.ComplexPowerFFT(capAry));

        FloatM1D shifted;
        MD_MATH.FftShift(capAry, shifted);

        int dots = 25;
        int steps =
            (int)MATH.Round(((ifFreq + maxfreq[*ActiveSites.Begin()]) - (ifFreq + mfreq[*ActiveSites.Begin()])) / FF);
        int printEvery = steps / dots;

        printf("Measuring Waveform:     0------------------------100pct\n");
        printf("                        ");
        int    bincounter = 0;
        FloatM totalPower = 0.0;
        for (double freq = ifFreq + mfreq[*ActiveSites.Begin()]; freq <= ifFreq + maxfreq[*ActiveSites.Begin()];
             freq += FF)
        {
            IntS bin = MD_MATH.BinNumberReal(theFreq, DigitizerSampleRate * 2, DigN * 2);

            FloatM ifc;
            RF.ReadCalFactorsIF(SourcePin, freq, ifc);

            int si = 0;
            for (SiteIter itor = ActiveSites.Begin(); !itor.End(); ++itor)
            {
                ifc[*itor] = interpolators[si][freq];
                si++;
            }

            calfactorsInterp.PushBack(ifc);

            ifc = MATH.Pow(10.0, (ifc / 10.0));

            totalPower += (shifted[bin]); //*ifc);
            ifc *= (shifted[bin]);

            avgCalf += ifc; // MATH.Pow(10.0, (ifc/10.0));

            theFreq += FF;
            count++;
            scale += (shifted[bin]);

            if ((bincounter % printEvery) == 0)
                printf(".");
            bincounter++;
        }
        printf("Done!\n");

        avgCalf /= scale;

        avgCalf = MATH.Log(avgCalf) * 10.0;

        powerMod += avgCalf;

        powerMod = CONV.VoltsTodBm(MATH.Sqrt(totalPower / 2.0), 50.0) + avgCalf;
        //  powerMod.Print();
    }

    //    FloatM1D calplot((int)calfactors[*ActiveSites.Begin()].GetSize(), 0.0);
    //    FloatM1D
    //    calplotInterp((int)calfactorsInterp[*ActiveSites.Begin()].GetSize(),
    //    0.0);
    //    for(int ii = 0; ii<calfactorsInterp.GetSize(); ii++)
    //    {
    //
    //        calplotInterp.SetValue(ii, calfactorsInterp[ii]);
    //
    //
    //    }
    //    VSAPlotter::PLOT.BasicLine("IFresponse", "ifr", "calfactors", calplot);
    //    VSAPlotter::PLOT.BasicLine("IFresponse", "ifr", "mine", mycalfactors);
    //    VSAPlotter::PLOT.BasicLine("IFresponse", "ifr", "mineInterp",
    //    calplotInterp);

    /////////
    FloatM expectedPower   = cwPower - waveformPar;
    FloatM error           = expectedPower - powerMod;
    FloatM powerCorrection = error;

    RF.DisableModulation(SourcePin);

    RF.DisconnectAWG(SourcePin, RF_MODULATION_I_Q, RF_TONE_1);

    RF.DeleteWaveform(WaveName);

    printf("Adjust: ");
    powerCorrection.Print();

    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {

        m_WaveNameToPowerCorrectionMap[waveName][(int)(*iter)] = powerCorrection[*iter];
    }
    WriteAlcFile();
    return (powerCorrection);
}

void ModDemodHw::SetupSourceWaveform(const PinM &SourcePin, StringS &waveName, const FloatM &SourceFrequency,
                                     FloatM1D iArray, FloatM1D qArray, const FloatS &SampleRate,
                                     const FloatS &FilterFreq, const FloatM &powerdbm, FloatM &powerCorrection,
                                     const FloatM &waveformParDb, const BoolS &LoadWave)
{
    Profiler p(__PRETTY_FUNCTION__);
    bool needWavePerFreq = false;
    bool forceLoad       = false;
    bool dirty           = false;

    RfBasebandSourceS localSource = Tracker::basebandSource;

    powerCorrection = 0.0;

    if (!IqCorrectorManager::getInstance()->isDirty(m_IqCorrectorIndex))
    {
        needWavePerFreq = CorrectionManager::get().GetCorrector(m_IqCorrectorIndex)->RequiresWaveformPerCenterFreq();
    }
    else
    {
        dirty = true;
        fprintf(stderr, "ModDemodHw::ERROR:: IQ Corrector is NULL. Perhaps the "
                        "Library was recompiled and unloaded?\n Please re-set the "
                        "corrector with ModDemodHw::SetIqCorrectionObject\n");
    }
    //   printf("      SourceWave point = %p\n", m_IqCorrector);

    //  if(m_SourceAlcEnabled)
    //     needWavePerFreq = true;

    // SourceFrequency.Print();
    if (needWavePerFreq){
        waveName += StringS(CONV.FloatToString(SourceFrequency[*ActiveSites.Begin()])); 
    }
    waveName += SourcePin.GetText();

    StringS oldName = waveName;

    TruncateForLegacyDriver(waveName);
    
    forceLoad = !Tracker::waveformTracker.count(waveName);
    
    if ( Tracker::waveformTracker.count(waveName)){
        if ( Tracker::waveformTracker[waveName].bbSource != Tracker::basebandSource){
            std::cerr << "ModDemodHw::SetupSourceWaveform->Warning::Waveform was first loaded \n"
             "using a different baseband instrument than the instrument currently selected. \n"
              "Program execution will continue using the originally selected instrument \n"
             "unless waveform name is changed or waveform is force reloaded." << std::endl;
            std::cerr << "Baseband instrument first used for waveform is " << Tracker::waveformTracker[waveName].bbSource << std::endl;
            std::cerr << "Current baseband instrument is " << Tracker::basebandSource << std::endl;
            localSource = Tracker::waveformTracker[waveName].bbSource;
         }
    }
    // printf("WaveName\n");
    //
    // waveName.Print();
    StringS RfSetup = "MD_LTXC_MOD_SOURCE_USER_IQ" + waveName; //+ SourcePin.GetText();
    
    m_CurrentSourceSetupNameCache = RfSetup;
    if (LoadWave || forceLoad) // Force waveform load first time through
    {

        //  printf("Load Waveform\n");
        // LoadWave.Print();
        //  printf("Force Load = %i\n", forceLoad);
        if (waveName.Length() != oldName.Length())
        {

            fprintf(stderr, "ModDemodHw::SetupSourceWaveform->Warning::Waveform Name \n"
                            "is greater than 63 characters in length, which is the \n"
                            "maximum allowed by the RF instrument driver.\n");
            fprintf(stderr, "   The waveform name: %s  \n", ((std::string)(oldName)).c_str());
            fprintf(stderr, "   has been replaced with: %s\n", ((std::string)(waveName)).c_str());
        }

        SiteContextType theType =GetSrcSiteContext();  // SELECTED_SITES_TYPE; // LOADED_SITES_TYPE;
       // if (m_SourceSetupMode == RF_LOADED_SITES)
       // {
        //    theType = LOADED_SITES_TYPE;
            //    printf("LOADED SITES!\n");
        //}
        SitesContext cxt(theType);
        // SitesContext cxt(LOADED_SITES_TYPE);

        Sites StoreSites = ActiveSites;
        if (m_SourceSetupMode == RF_LOADED_SITES)
            RunTime.SetActiveSites(LoadedSites);

        // get PORTEXP Split Mode setting for this ModDemodHw obj
        BoolS portExpSplit = ModDemodPortExpManager::get().GetPORTEXPSplitMode(this);

        if (m_SourceSplitMode && (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB ||
                                  RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)){
            if (localSource == SYSTEM_AWG)
            {
                if (portExpSplit)
                    RF.DefineSetup(RfSetup, SourcePin, RF_SOURCE_MOD, RF_PORTEXP_GEN_SPLIT);
                else
                    RF.DefineSetup(RfSetup, SourcePin, RF_SOURCE_MOD, RF_GEN_SPLIT);
            }
            else
            {
                if (portExpSplit)
                    RF.DefineSetup(RfSetup, SourcePin, RF_SOURCE_MOD, RF_PORTEXP_GEN_SPLIT_EXTERNAL);
                else
                    RF.DefineSetup(RfSetup, SourcePin, RF_SOURCE_MOD, RF_GEN_SPLIT_EXTERNAL);
                
            }
        }
        else {
            if (localSource == SYSTEM_AWG)
            {
                if (portExpSplit)
                    RF.DefineSetup(RfSetup, SourcePin, RF_SOURCE_MOD, RF_PORTEXP_SPLIT);
                else
                    RF.DefineSetup(RfSetup, SourcePin, RF_SOURCE_MOD);
            }
            else
            {
                if (portExpSplit)
                    RF.DefineSetup(RfSetup, SourcePin, RF_SOURCE_MOD, RF_PORTEXP_SPLIT_EXTERNAL);
                else
                    RF.DefineSetup(RfSetup, SourcePin, RF_SOURCE_MOD, RF_EXTERNAL);
                
            }
        }

        RF.ResolveSetup(RfSetup);
        RF.SelectSetup(RfSetup);
        
        // User DSA
        if ((RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD) && 
                  ModDemodPortExpManager::get().IsPORTEXPInstalled())
        {
            bool attenUserCallRequired = false;
            FloatM attenUserValues = GetAttenUser(SourcePin, /*IsNewRFSetup?*/true, /*deleteCache?*/true, attenUserCallRequired);
            if (attenUserCallRequired)
                RF.SetAttenUser(SourcePin, attenUserValues);
        }

        FloatS SampleClock = SampleRate;
        if (RfSubsystem == RF_TYPE_NH)
        {
            if (SampleRate < 6.25e6)
            {

                FloatS interpRatioFrac  = 6.25e6 / SampleRate;
                FloatS interpStagesFrac = log2(interpRatioFrac);
                FloatS interpStages     = ceil(interpStagesFrac);
                FloatS interpRatio      = pow(2, interpStages);
                SampleClock             = SampleRate * interpRatio;

                iArray = MATH.UpSample(iArray, interpRatio, UP_SAMPLE_IDEAL);
                qArray = MATH.UpSample(qArray, interpRatio, UP_SAMPLE_IDEAL);
            }

            // printf("SampleClock = %f\n", SampleClock.GetScalarValue());
        }

        RF.DeleteWaveform(waveName);

        RF.DefineWaveform(waveName, SourcePin, SampleClock, FilterFreq, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);

        // FloatM pary ;
        // MD_MATH.PeakToAverage(iArray, qArray, pary);
        if (!dirty)
        {
            //if the generic corrector is enabled set the baseband instrument before cal
            //for other cal objects the user in in charge of setting this
            if(CorrectionManager::get().GetCalType(m_IqCorrectorIndex) == calObjectType::internal){
                WaveCorrector* genericCorrector = CorrectionManager::get().GetWaveCorrector(m_IqCorrectorIndex);
                genericCorrector->SetBasebandSource(localSource);
            }
            
            IqCorrector* calPtr = CorrectionManager::get().GetCorrector(m_IqCorrectorIndex);
            if (RfSubsystem != RF_TYPE_NH || (RfSubsystem == RF_TYPE_NH && calPtr->SupportsNighthawk()))
                calPtr->ApplyCorrection(iArray, qArray, SampleClock, FilterFreq, SourceFrequency, SourcePin, m_SourceSplitMode, waveName);
             
        }
        else
        {
            fprintf(stderr, "ModDemodHw::ERROR:: IQ Corrector is NULL. Perhaps the "
                            "Library was recompiled and unloaded?\n Please re-set "
                            "the corrector with ModDemodHw::SetIqCorrectionObject\n");
        }

        if (m_SourceAlcEnabled)
        {
            ReadAlcFile();
            bool runpowercal = false;
            if (m_WaveNameToPowerCorrectionMap.count(waveName))
            {
                for (SiteIter itx = ActiveSites.Begin(); !itx.End(); ++itx)
                {
                    int siteNum = (int)(*itx);
                    if (!m_WaveNameToPowerCorrectionMap[waveName].count(siteNum))
                    {
                        runpowercal = true;
                    }
                    else
                    {
                        powerCorrection[*itx] = m_WaveNameToPowerCorrectionMap[waveName][siteNum];
                    }
                }
            }
            else
                runpowercal = true;

            if (m_CalDateFromFile < GetDragonRfCalDate())
            {

                runpowercal = true;
            }

            if ((RfSubsystem == RF_TYPE_32_HB) && runpowercal)
            {

                printf("******************************************\n");
                printf("Running SourceModLevelControl for waveform: %s\n", ((std::string)waveName).c_str());
                printf("Pin :");
                SourcePin.Print();

                powerCorrection = SourcePowerAlc(SourcePin, SourceFrequency, iArray, qArray, SampleRate, FilterFreq,
                                                 powerdbm, waveName);
                // m_WaveNameToPowerCorrectionMap[waveName] = powerCorrection;

                printf("******************************************\n");
            }

            //        pcs.AdjustedSites.Print();
            //    m_WaveNameToPowerCorrectionMap[waveName] = pcs;	//will get set to
            //    0 if SourceAlc is not enabled

            // m_WaveNameToPowerCorrectionMap[waveName].PowerValues.Print();

            //      for(SiteIter itx = ActiveSites.Begin();!itx.End();++itx)
            //            {
            //                int siteNum = (int)(*itx);
            //                if(
            //                m_WaveNameToPowerCorrectionMap[waveName].count(siteNum))
            //                    printf("Caldata = %i    %f\n", siteNum,
            //                    m_WaveNameToPowerCorrectionMap[waveName][siteNum]);
            //
            //                }

            //    pcs.AdjustedSites.Print();
        }

        RF.SelectSetup(m_CurrentSourceSetupNameCache); // needed to put here for IQ
                                                       // Calibration purposes

        MD_MATH.NormalizeToRss(iArray, qArray);

        //  iArray.Print();
        //  qArray.Print();

        RF.LoadWaveform(waveName, iArray, qArray, RF_TONE_1, true);
        // RF.LoadWaveform(waveName, iArray, qArray, false, RF_TONE_1 );

        if (m_SourceSetupMode == RF_LOADED_SITES)
            RunTime.SetActiveSites(StoreSites);

        FloatM par;

        if (waveformParDb == UTL_VOID)
            MD_MATH.PeakToAverage(iArray, qArray, par);
        else
            par = waveformParDb;

        FloatM calError;
        if(CorrectionManager::get().GetCalType(m_IqCorrectorIndex) == calObjectType::internal){
                WaveCorrector* genericCorrector = CorrectionManager::get().GetWaveCorrector(m_IqCorrectorIndex);
                calError = genericCorrector->GetErrorValue();
        }
        Tracker::waveformTracker[waveName] = {par, localSource, calError};

        if (m_SourcePowerMode == RF_POWER_AVERAGE && (RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD))
        {
            RF.SetWaveformPAPR(waveName, par);
        }
    }
    else
    {
        RF.SelectSetup(RfSetup);
    }
}
void ModDemodHw::StartSource()
{
    Profiler p(__PRETTY_FUNCTION__);
    RF.StopAWG(m_SourcePinCache, RF_MODULATION_I_Q,
               RF_TONE_1); // make sure we start from the beginning
    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN ||
        RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {
        // FOR WAVEFORMS THAT WERE STARTED WITHOUT A TRIGGER CONNECTED WE NEED TO DO
        // THIS
        // If the trigger was connected then this is not required...
        // There doesnt seem to be a RF.Get statement to retrieve the trigger
        // connection
        if (!m_SourceTriggerConnected)
        {
            RF.SelectWaveform(m_WaveNameCache, m_SourcePinCache, RF_MODULATION_I_Q);
            RF.Prepare();
        }
    }
    RF.StartAWG(m_SourcePinCache, RF_MODULATION_I_Q, RF_TONE_1);
}
void ModDemodHw::SetSourceLevel(const FloatM &SourceLevel, const FloatS &MaxLevel)
{
    Profiler p(__PRETTY_FUNCTION__);
    FloatM level = ComputeSourceLevel(m_WaveNameCache, SourceLevel);

    FloatM mLevel = UTL_VOID;
    if (MaxLevel != UTL_VOID)
        mLevel = ComputeSourceLevel(m_WaveNameCache, MaxLevel);

    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN ||
        RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {

        RFPerformanceS performanceToUse = RF_PERFORMANCE_HIGH_SNR;

        if (m_SourceRangingMode != RF_RANGE_DEFAULT)
        {

            if (m_SourceRangingMode == RF_RANGE_HIGH_LINEARITY)
                performanceToUse = RF_PERFORMANCE_HIGH_LINEARITY;
            else
                performanceToUse = RF_PERFORMANCE_HIGH_SNR;
        }

        if (MaxLevel != UTL_VOID)
            RF.SetSource(m_SourcePinCache, level, m_SourceFrequencyCache, performanceToUse,
                         mLevel[*ActiveSites.Begin()]);
        else
            RF.SetSource(m_SourcePinCache, level, m_SourceFrequencyCache, performanceToUse);
//        printf("DEBUG SetSourceLEvel: Level = ");
//        level.Print();
//        printf("DEBUG SetSourceLEvel: MAX Level = ");
//        mLevel.Print();
    }
    else // Nighthawk
    {

        if (m_SourceModulatedCache)
            RF.SelectWaveform(m_WaveNameCache, m_SourcePinCache, RF_MODULATION_I_Q);
        RF.SetSource(m_SourcePinCache, level, m_SourceFrequencyCache);
        if (m_SourceModulatedCache)
            RF.Prepare();
    }

    m_SourceLevelCache = level;
}

void ModDemodHw::SetSource(const FloatM &SourceLevel, const FloatM &SourceFrequency, const FloatS &MaxLevel)
{
    Profiler p(__PRETTY_FUNCTION__);
    FloatM level = ComputeSourceLevel(m_WaveNameCache, SourceLevel);

    FloatM mLevel = UTL_VOID;
    if (MaxLevel != UTL_VOID){
        mLevel = ComputeSourceLevel(m_WaveNameCache, MaxLevel);
        if(!m_SourceModulatedCache){
            mLevel = MaxLevel;
        }
     }
    
    // User DSA
    if ((RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD) && 
                  ModDemodPortExpManager::get().IsPORTEXPInstalled())
    {
        bool attenUserCallRequired = false;
        FloatM attenUserValues = GetAttenUser(m_SourcePinCache, /*IsNewRFSetup?*/false, /*deleteCache?*/true, attenUserCallRequired);
        if (attenUserCallRequired)
            RF.SetAttenUser(m_SourcePinCache, attenUserValues);
    }

    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN ||
        RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {

        RFPerformanceS performanceToUse = RF_PERFORMANCE_HIGH_SNR;

        if (m_SourceRangingMode != RF_RANGE_DEFAULT)
        {

            if (m_SourceRangingMode == RF_RANGE_HIGH_LINEARITY)
                performanceToUse = RF_PERFORMANCE_HIGH_LINEARITY;
            else
                performanceToUse = RF_PERFORMANCE_HIGH_SNR;
        }

        if (MaxLevel != UTL_VOID)
            RF.SetSource(m_SourcePinCache, level, SourceFrequency, performanceToUse,
                         mLevel[*ActiveSites.Begin()]);
        else
            RF.SetSource(m_SourcePinCache, level, SourceFrequency, performanceToUse);
            
        
//        printf("DEBUG SetSourceLEvel: Level = ");
//        level.Print();
//        printf("DEBUG SetSourceLEvel: MAX Level = ");
//        mLevel.Print();
    }
    else // Nighthawk
    {

        if (m_SourceModulatedCache)
            RF.SelectWaveform(m_WaveNameCache, m_SourcePinCache, RF_MODULATION_I_Q);
        RF.SetSource(m_SourcePinCache, level, SourceFrequency);
        if (m_SourceModulatedCache)
            RF.Prepare();
    }

    m_SourceLevelCache = level;
    m_SourceFrequencyCache = SourceFrequency;
}

void ModDemodHw::SetSource(const FloatM &SourceLevel, const FloatM &SourceFrequency)
{
    SetSource(SourceLevel, SourceFrequency, UTL_VOID);
}

void ModDemodHw::SetSourceLevel(const FloatM &SourceLevel)
{
    SetSourceLevel(SourceLevel, UTL_VOID);

    return;

    FloatM level = ComputeSourceLevel(m_WaveNameCache, SourceLevel);

    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN ||
        RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {

        RFPerformanceS performanceToUse = RF_PERFORMANCE_HIGH_SNR;

        if (m_SourceRangingMode != RF_RANGE_DEFAULT)
        {

            if (m_SourceRangingMode == RF_RANGE_HIGH_LINEARITY)
                performanceToUse = RF_PERFORMANCE_HIGH_LINEARITY;
            else
                performanceToUse = RF_PERFORMANCE_HIGH_SNR;
        }
        RF.SetSource(m_SourcePinCache, level, m_SourceFrequencyCache, performanceToUse);
    }
    else // Nighthawk
    {

        if (m_SourceModulatedCache)
            RF.SelectWaveform(m_WaveNameCache, m_SourcePinCache, RF_MODULATION_I_Q);
        RF.SetSource(m_SourcePinCache, level, m_SourceFrequencyCache);
        if (m_SourceModulatedCache)
            RF.Prepare();
    }

    m_SourceLevelCache = level;
}
FloatM ModDemodHw::ComputeSourceLevel(const StringS &waveName, const FloatM &userProgrammedValue)
{
    FloatM par             = 0.0;
    FloatM powerCorrection = 0.0;
    if (m_SourceModulatedCache)
    {
        if (Tracker::waveformTracker.count(waveName))
        {
            par = Tracker::waveformTracker[waveName].par;
        }
        else
            fprintf(stderr, "ModDemodHw::SourceWaveform -> Warning, no peak to "
                            "average available for waveform\n");

        if (m_WaveNameToPowerCorrectionMap.count(waveName))
        {

            for (SiteIter itx = ActiveSites.Begin(); !itx.End(); ++itx)
            {
                int siteNum = (int)(*itx);
                if (m_WaveNameToPowerCorrectionMap[waveName].count(siteNum))
                    powerCorrection[*itx] = m_WaveNameToPowerCorrectionMap[waveName][siteNum];
                // printf("Caldata = %i    %f\n", siteNum,
                // m_WaveNameToPowerCorrectionMap[waveName][siteNum]);
            }

            //   powerCorrection =
            //   m_WaveNameToPowerCorrectionMap[waveName].PowerValues;
        }
    }
    FloatM level = userProgrammedValue;

    if (m_SourcePowerMode == RF_POWER_AVERAGE && RfSubsystem != RF_TYPE_RED_DRAGON && RfSubsystem != RF_TYPE_RED_DRAGON_WD)
        level += par;

    if (m_SourceAlcEnabled)
        level += powerCorrection;

    return (level);
}
void ModDemodHw::SourceWaveform(const PinM &SourcePin, const StringS &waveName, const FloatM &SourceFrequency,
                                const FloatM &SourceLevel, FloatM1D iArray, FloatM1D qArray, const FloatS &SampleRate,
                                const FloatS &FilterFreq, const FloatM &waveformParDb, const BoolS &LoadWave,
                                RfTriggerSource &trigger,
                                const UnsignedS &loops) //, const UnsignedS &zeroPaddingSamples)
{
    Profiler p(__PRETTY_FUNCTION__);

    m_SourcePinCache = SourcePin;

    StringS waveNameLoc = waveName;
    FloatM  powerOffset = 0.0;

    SetupSourceWaveform(SourcePin, waveNameLoc, SourceFrequency, iArray, qArray, SampleRate, FilterFreq, SourceLevel,
                        powerOffset, waveformParDb, LoadWave);

    m_WaveNameCache        = waveNameLoc;

    m_SourceFrequencyCache = SourceFrequency;

    RF.SetWaveformLoopCount(waveNameLoc, loops);

    m_SourceModulatedCache = true;

    FloatM level       = ComputeSourceLevel(waveNameLoc, SourceLevel);
    m_SourceLevelCache = level;
    // RF.SetAWGGain(SourcePin, 0.0, DSP_DIGITAL_GAIN, RF_MODULATION_I_Q,
    // RF_TONE_1);
    // RF.SetAWGGain(SourcePin, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q,
    // RF_TONE_1);
    RF.ConnectAWG(SourcePin, RF_MODULATION_I_Q, RF_TONE_1);
    // RF.SetWaveformLoopCount (waveName, loops, RF_MODULATION_I_Q, RF_TONE_1);

    RF.SelectWaveform(waveNameLoc, SourcePin, RF_MODULATION_I_Q, RF_TONE_1);
    RF.EnableModulation(SourcePin);

    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN ||
        RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {

        RFPerformanceS performanceToUse = RF_PERFORMANCE_HIGH_SNR;

        if (m_SourceRangingMode != RF_RANGE_DEFAULT)
        {

            if (m_SourceRangingMode == RF_RANGE_HIGH_LINEARITY)
                performanceToUse = RF_PERFORMANCE_HIGH_LINEARITY;
            else
                performanceToUse = RF_PERFORMANCE_HIGH_SNR;
        }
        RF.SetSource(SourcePin, level, SourceFrequency, performanceToUse);
    }
    else
    {
        if(RfSubsystem != RF_TYPE_RED_DRAGON && RfSubsystem != RF_TYPE_RED_DRAGON_WD)
            RF.SetSource(SourcePin, level, SourceFrequency);
//    printf("DEBUG: Source Level = ");
//    level.Print();
    }
#if 0 // disconnect trigger error...ugg...needs SPR
    if(RfSubsystem == RF_TYPE_NH)
        RF.DisconnectTrigger(SourcePin, DSP_TRIGGER_START); //DANGER DANGER, does this halt on dragon if not connected????

    //Use the long one for the disconnect trigger, which apparently works on dragon???

#endif

    trigger.ExecBeforeSourcePrepare(SourcePin);

    RF.Prepare();  //DN

    //  RF.ConnectAWG (SourcePin,RF_MODULATION_I_Q,RF_TONE_1);
    // RF.SetAWGGain(SourcePin, 1.0, DSP_DIGITAL_GAIN, RF_MODULATION_I_Q,
    // RF_TONE_1);

    trigger.ExecAfterPrepare();
    trigger.ExecAfterSourcePrepare(SourcePin);

    // RF.SetSource(SourcePin, level,  SourceFrequency);		//Thurs Sep26, 2013
    // moved here. Issue with "offset if" mode

    if (trigger.AllowStartImmediate())
    {
        RF.StartAWG(SourcePin, RF_MODULATION_I_Q, RF_TONE_1);
        // printf("Starting AWG!\n");
    }
    else
    {

        RF.StopAWG(SourcePin, RF_MODULATION_I_Q,
                   RF_TONE_1); // need to stop it so subsequent trigger connections
                               // on the bus do not start it up??
    }

    m_SourceTriggerConnected = trigger.ConnectsRfSourceTrigger();
}

void ModDemodHw::SourceWaveform(const PinM &SourcePin, const StringS &waveName, const FloatM &SourceFrequency,
                                const FloatM &SourceLevel, FloatM1D iArray, FloatM1D qArray, const FloatS &SampleRate,
                                const FloatS &FilterFreq, const BoolS &LoadWave, RfTriggerSource &trigger,
                                const UnsignedS &loops) //, const UnsignedS
                                                        //&zeroPaddingSamples)
                                                        ////, const UnsignedS
                                                        //&loops  )
{

    SourceWaveform(SourcePin, waveName, SourceFrequency, SourceLevel, iArray, qArray, SampleRate, FilterFreq, UTL_VOID,
                   LoadWave, trigger,
                   loops); //, zeroPaddingSamples);
}

void ModDemodHw::SourceWaveform(const PinM &SourcePin, const StringS &waveName, const FloatM &SourceFrequency,
                                const FloatM &SourceLevel, FloatM1D iArray, FloatM1D qArray, const FloatS &SampleRate,
                                const BoolS &LoadWave, RfTriggerSource &trigger,
                                const UnsignedS &loops) //, const UnsignedS
                                                        //&zeroPaddingSamples)
                                                        ////, const UnsignedS
                                                        //&loops)
{

    SourceWaveform(SourcePin, waveName, SourceFrequency, SourceLevel, iArray, qArray, SampleRate, SampleRate / 2.0,
                   LoadWave, trigger,
                   loops); //, zeroPaddingSamples);  //, loops);
}

// This stays here for existing support. But no longer developed
void ModDemodHw::SourceWaveform(const PinM &SourcePin, const StringS &UrfTag, const FloatM &SourceFrequency,
                                const FloatM &SourceLevel, const BoolS &LoadWave, RfTriggerSource &trigger,
                                const UnsignedS &loops)
{

    RfWaveform theWaveform;
    if (!theWaveform.WaveformExists(UrfTag))
    {
        fprintf(stderr, "ModDemodHw::SourceWaveform::ERROR:: Waveform %s doesn't exist\n",
                ((std::string)(UrfTag)).c_str());
        return;
    }

    BasicRfWaveform wave;

    if (LoadWave)
    {

        wave = theWaveform.GetBasicWaveform(UrfTag);
    }
    else
        wave.bbSampleRate = theWaveform.GetBasebandSampleRate(UrfTag);

    SourceWaveform(SourcePin, UrfTag, SourceFrequency, SourceLevel, wave.iArray, wave.qArray, wave.bbSampleRate,
                   LoadWave, trigger, loops);
    // SourceWaveform(SourcePin, UrfTag, wave,  SourceFrequency,
    // SourceLevel,LoadWave, trigger, loops);
}

void ModDemodHw::Terminate(const PinM &PinVal) { RF.Terminate(PinVal); }

void ModDemodHw::SourceCw(const PinM &SourcePin, const FloatM &SourceLevel, const FloatM &SourceFreq)
{
    Profiler p(__PRETTY_FUNCTION__);

    // get PORTEXP Split Mode setting for this ModDemodHw obj
    BoolS portExpSplit = ModDemodPortExpManager::get().GetPORTEXPSplitMode(this);

    if (m_SourceSplitMode && (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB ||
                              RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD))
    {
        if (portExpSplit)
            RF.DefineSetup("MD_LTXC_SOURCE_CW", SourcePin, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);     
        else
            RF.DefineSetup("MD_LTXC_SOURCE_CW", SourcePin, RF_SOURCE_CW, RF_GEN_SPLIT);        
    }
    else
    {
        if (portExpSplit)
            RF.DefineSetup("MD_LTXC_SOURCE_CW", SourcePin, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
        else
            RF.DefineSetup("MD_LTXC_SOURCE_CW", SourcePin, RF_SOURCE_CW);
    }

    // RF.DefineSetup("MD_LTXC_SOURCE_CW", SourcePin, RF_SOURCE_CW);
    RF.ResolveSetup("MD_LTXC_SOURCE_CW");
    RF.SelectSetup("MD_LTXC_SOURCE_CW");

    m_CurrentSourceSetupNameCache = "MD_LTXC_SOURCE_CW";

    // User DSA
    if ((RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD) && 
                  ModDemodPortExpManager::get().IsPORTEXPInstalled())
    {
        bool attenUserCallRequired = false;
        FloatM attenUserValues = GetAttenUser(SourcePin, /*IsNewRFSetup?*/true, /*deleteCache?*/true, attenUserCallRequired);
        if (attenUserCallRequired)
            RF.SetAttenUser(SourcePin, attenUserValues);
    }

    RFPerformanceS performanceToUse = RF_PERFORMANCE_HIGH_SNR;

    if (RfSubsystem == RF_TYPE_32 || RfSubsystem == RF_TYPE_32_HB || RfSubsystem == RF_TYPE_RAVEN ||
        RfSubsystem == RF_TYPE_RED_DRAGON || RfSubsystem == RF_TYPE_RED_DRAGON_WD)
    {

        if (m_SourceRangingMode != RF_RANGE_DEFAULT)
        {
            if (m_SourceRangingMode == RF_RANGE_HIGH_LINEARITY)
                performanceToUse = RF_PERFORMANCE_HIGH_LINEARITY;
            else
                performanceToUse = RF_PERFORMANCE_HIGH_SNR;
        }
    }
    RF.SetSource(SourcePin, SourceLevel, SourceFreq, performanceToUse);

    m_SourceFrequencyCache = SourceFreq;
    m_SourceLevelCache     = SourceLevel;
    m_SourcePinCache       = SourcePin;
    m_SourceModulatedCache = false;
}
void ModDemodHw::SourceTwoTone(const PinM &SourcePin, const FloatM &SourceLevel, const FloatM &SourceFreq,
                               const FloatS &ToneSpacing, const BoolS &LoadWave)
{
    FloatS maxSample = 105e6; // This all looks wrong. TODO: Modify for actual AWG sample rates
    if (RfSubsystem == RF_TYPE_NH)
    {
        maxSample = 200e6;
    }
    BasicRfWaveform wave = MD_MATH.TwoTone(ToneSpacing, ToneSpacing / 2, maxSample);

    SourceWaveform(SourcePin, "MD_SourceTwoTOne", wave, SourceFreq + ToneSpacing / 2, SourceLevel, LoadWave);
}

FloatM ModDemodHw::GetSourceWaveformPeakToAverageRatio(const StringS &waveName)
{
    if (Tracker::waveformTracker.count(waveName))
    {
        return (Tracker::waveformTracker[waveName].par);
    }

    return (UTL_VOID);
}
void ModDemodHw::PrintSourceWaveformTable()
{
    printf("*****************************************************\n");
    printf("*             ModDemodHw Source Waveforms           *\n");
    printf("*****************************************************\n");

    for (std::map<StringS, waveformInfo>::iterator parmap = Tracker::waveformTracker.begin(); parmap != Tracker::waveformTracker.end();
         parmap++)
    {
        std::cout << "   " << parmap->first << "   " << (parmap->second).par << std::endl;
    }

    printf("\n");
}
void ModDemodHw::PrintHardwareSetup()
{

    printf("*****************************************************\n");
    printf("*             ModDemodHw Status Dump                *\n");
    printf("*****************************************************\n");

    printf("RF Subsystem Type: ");
    switch (RfSubsystem)
    {

    case (RF_TYPE_32):
        printf("Dragon RF with DIGHSB\n");
        break;
    case (RF_TYPE_32_HB):
        printf("Dragon RF with DIGHB\n");
        break;
    case (RF_TYPE_16):
        printf("XRF (RF16)\n");
        break;
    case (RF_TYPE_NH):
        printf("Nighthawk\n");
        break;
    case (RF_TYPE_RAVEN):
        printf("Raven\n");
        break;
    case (RF_TYPE_RED_DRAGON):
        printf("Red Dragon\n");
        break;
    case (RF_TYPE_RED_DRAGON_WD):
        printf("Red Dragon with WDSP\n");
        break;
    default:
        printf("None\n");
    };

    printf("Source Setup Mode: ");
    if (m_SourceSetupMode == RF_SELECTED_SITES)
        printf("     Selected Sites\n");
    else{
		if(m_SourceSetupMode == RF_ACTIVE_SITES)
			printf("     Active Sites\n");
		else
			printf("     Loaded Sites\n");
	}

    printf("Source Power Mode: ");
    if (m_SourcePowerMode == RF_POWER_PEAK)
        printf("    Peak Power\n");
    else
        printf("    Average Power\n");

    printf("\nWaveform Peak-To-Average Table\n");
    std::map<StringS, waveformInfo>::iterator                parmap;
    std::map<StringS, std::map<int, double>>::iterator cormap;

    for (parmap = Tracker::waveformTracker.begin(); parmap != Tracker::waveformTracker.end(); parmap++)
    {
        std::cout << "   " << parmap->first << "   " << (parmap->second).par << std::endl;
    }

    printf("\n");

    printf("\nWaveform Power-Adjustment Table\n");
    for (cormap = m_WaveNameToPowerCorrectionMap.begin(); cormap != m_WaveNameToPowerCorrectionMap.end(); cormap++)
    {
        std::cout << "   " << cormap->first << "   ";

        std::map<int, double>::iterator innermap;
        for (innermap = cormap->second.begin(); innermap != cormap->second.end(); innermap++)
            std::cout << innermap->second << "    ";
        std::cout << std::endl;

        //   cormap->second.PowerValues<<std::endl;
    }

    printf("\n");

    printf("Source Pin: ");
    m_SourcePinCache.Print();
    printf("Current Source Setup Name: ");
    m_CurrentSourceSetupNameCache.Print();
    printf("Source Split Mode: ");
    m_SourceSplitMode.Print();
    printf("Source PortExp Split Mode: ");
    ModDemodPortExpManager::get().GetPORTEXPSplitMode(this).Print();
    printf("Source Level Cache: ");
    m_SourceLevelCache.Print();
    printf("Source Freq: ");
    m_SourceFrequencyCache.Print();
    printf("Source WaveName: ");
    m_WaveNameCache.Print();
    printf("Source Modulated: ");
    m_SourceModulatedCache.Print();
    printf("Source Triggered: ");
    m_SourceTriggerConnected.Print();
    printf("Source Level Control: ");
    m_SourceAlcEnabled.Print();

    printf("Source Ranging Mode: ");
    if (m_SourceRangingMode == RF_RANGE_HIGH_LINEARITY)
        printf("High Linearity\n");
    else
        printf("High SNR\n");

    printf("-------------------------------------------------\n");

    printf("Measure Setup Mode: ");
    if (m_MeasureSetupMode == RF_SELECTED_SITES)
        printf("     Selected Sites\n");
    else
    {

        if (m_MeasureSetupMode == RF_LOADED_SITES)
            printf("     Loaded Sites\n");
        else
            printf("	Active Sites\n");
    }

    printf("Measure Pin: ");
    m_MeasurePinCache.Print();

    printf("Num Samples: ");
    m_NumSamplesCache.Print();

    printf("Is Complex?: ");
    if (m_IsComplexCache)
        printf("YES!\n");
    else
        printf("NO!\n");

    printf("Sample Rate: ");
    m_SampleRateCache.Print();

    printf("Number Averages: ");
    m_NumAveragesCache.Print();

    printf("Measure Complete?: ");
    if (m_MeasureIsComplete)
        printf("YES!\n");
    else
        printf("NO!\n");

    printf("Measure Frequency: ");
    m_MeasureFreqCache.Print();

    printf("Measure LO Offset Freq: ");
    m_loOffsetCache.Print();

    printf("Digitizer LO Freq: ");
    m_DigLoFreqCache.Print();

    printf("Measure RF Calfactor: ");
    m_RfCalfactor.Print();

    printf("Measure IF Calfactor: ");
    m_IfCalfactor.Print();

    printf("Total Measure Calfactor: ");
    (m_RfCalfactor + m_IfCalfactor).Print();

    printf("Measure Envelope Trigger Enabled: ");
    m_envelopeTriggerCache.Print();
    printf("Measure DUT Trigger Enabled: ");
    m_dutTriggerCache.Print();
    printf("Measure Offset Samples: ");
    m_OffsetSamples.Print();
    printf("Measure Readback Samples: ");
    m_ReadbackSamples.Print();
    printf("Measure Setup Name: ");
    m_CurrentMeasureSetupNameCache.Print();
    printf("Measure Overranged: ");
    m_measureOverrange.Print();
    // printf("Measure Diplexer Freq: ");m_MeasureDiplexer.Print();
    //  printf("Measure If Filter: ");m_MeasureIfFilter.Print();
    // printf("Measure Dig Filter Type: ");m_MeasureDigitizerFilterType.Print();
    //   printf("Measure Dig Filter: ");m_MeasureDigFilter.Print();

    printf("Measure Ranging Mode: ");
    if (m_MeasureRangingMode == RF_RANGE_HIGH_LINEARITY)
        printf("High Linearity\n");
    else
        printf("High SNR\n");
}

/*
IntS ModDemodHw::GetDigitizerType()
{
    StringS   cmd;
    IntS      cmdOk;
    IntS      file1;
    IntS      i;
    IntS      j;
    IntS      posOfDIG;
    IntS      bytesRead;
    IntS      bytes;
    StringS   digCfg;
    StringS1D s(7);
    if (SYS.GetTesterName().Length() > 0)
        cmd = "grep RF32MSB /ltx/testers/" + SYS.GetTesterName() + "/pwrup/unison_config | grep DIG  >  /tmp/scratch.tmp ";
    else
        cmd = "grep RF32MSB ./unison_config | grep DIG  >  /tmp/scratch.tmp ";	// unit test solution
    cmdOk = SYS.Command(cmd);
    if (IO.Exist("/tmp/scratch.tmp"))
    {
        file1 = IO.Open("/tmp/scratch.tmp", "r");
        for (i = 0; i < 40; ++i)
        {

            bytesRead = IO.ReadLine(file1, digCfg);
            bytes     = IO.Scan(digCfg, "%s %s %s %s %s %s %s", s[0], s[1], s[2], s[3], s[4], s[5], s[6]);
            if (bytesRead < 1)
                break;

            if (s[0].Find(";") < 0)
            {

                for (j = 1; j < 7; ++j)
                {

                    posOfDIG = s[j].Find("WDSPDIG");
                    if (posOfDIG >= 0)
                    {
                        IO.Close(file1);
                        cmd   = "rm /tmp/scratch.tmp ";
                        cmdOk = SYS.Command(cmd);
                        return (3);
                    }
                    posOfDIG = s[j].Find("DIGHB");
                    if (posOfDIG >= 0)
                    {
                        IO.Close(file1);
                        cmd   = "rm /tmp/scratch.tmp ";
                        cmdOk = SYS.Command(cmd);
                        return (2);
                    }
                    posOfDIG = s[j].Find("DIGHSB");
                    if (posOfDIG >= 0)
                    {
                        IO.Close(file1);
                        cmd   = "rm /tmp/scratch.tmp ";
                        cmdOk = SYS.Command(cmd);
                        return (1);
                    }
                }
            }
            if (bytesRead < 1)
                break;
        }
        IO.Close(file1);
    }

    return (0);
}
*/

IntS ModDemodHw::GetDigitizerType()
{
    using namespace LTXC;

    RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());

    auto brickDigMap(rfConfig.getBrickDigMap());
    for(auto const & brickDigList : brickDigMap) 
    {
        Core::Resource digRsrc(brickDigList.second[0]->getDest());  // Only need to look at first Dig Connection for type.
        const Core::InstrumentInfo &digInfo(digRsrc.getInstrInfo());
        StringS partName(digInfo.getId().partName().c_str());
        //std::cout << "("<< digInfo.getSlotId() <<", "<< partName <<")"<< std::endl;
        if (partName.Find("WDSP") >= 0)
            return (3);
        else if (partName.Find("DIGHB") >= 0)
            return (2);
        else if (partName.Find("DIGHSB") >= 0)
            return (1);       
    }

    return 0;
}

void ModDemodHw::DeleteSourceWaveforms()
{

    printf("**************************************************************\n");
    printf("*             ModDemodHw Deleting Source Waveforms           *\n");
    printf("**************************************************************\n");
    int count = 0;
    for (std::map<StringS, waveformInfo>::iterator parmap = Tracker::waveformTracker.begin(); parmap != Tracker::waveformTracker.end();
         parmap++)
    {
        std::cout << "   " << count << ": " << parmap->first << std::endl;
        RF.DeleteWaveform(parmap->first);
    }

    Tracker::waveformTracker.clear();
    m_WaveNameToPowerCorrectionMap.clear();

    printf("\n");
}

void ModDemodHw::StartCalcs(BaseCalc &calc, const RFDataModeS &DataMode, const FloatM1D &SimData)
{
    using clock = LTXC::Cosmos::CpuTickTime;
clock start;
    BaseCalc* localCalc = &calc;

    StringS1D names = localCalc->GetCalcNames();
    if(names.GetSize() < 1)
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                         "StartCalcs::The Calc has no associated name", 
                         UTL_VOID, 
                         NO_SITES, 
                         StringS("ModDemodStartCalcs"),  
                         __FILE__, __LINE__);
        
    StringS localName = names[0] + "_MODDEMOD_CAPTURE";
    

      TimeStamper::Stamp("ModDemodHw::StartCalcs_Begin: "+std::string(localName));
      
    
    PinM measurePin = localCalc->GetCapturePin();
    UnsignedS capturedSamples(RF.GetMeasureSamples(measurePin)[*ActiveSites.Begin()]);
    FloatS captureSampleRate(RF.GetMeasureSampleRate(measurePin)[*ActiveSites.Begin()]);
    
    std::vector<GenericCalcBuffered*> calcSetups;
    int numActiveCalcs(0);
    
    for(auto it = 0; it != names.GetSize(); ++it)
    {
        auto calcSetup = CalcManager::RequestCalc(std::string(names[it])).get();
        if(calcSetup)
        {
            calcSetups.emplace_back(calcSetup);
        
            if(calcSetup->IsCalcEnabled()) {
                ++numActiveCalcs;
            }
        }
    }
    
      UnsignedM digOffset(std::numeric_limits<unsigned>::max());
    UnsignedS readbackSamples(0);

    //we want to use whatever calc has the lowest offset fot the readback offset
    for(auto calcSetup : calcSetups) {
    
        calcSetup->SetCaptureSamples(unsigned(capturedSamples));
    
        //we do not want to use disabled calc settings to set dig readback
        //if we did the user could be wasting test time by reading back extra samples for no reason
        if(calcSetup->IsCalcEnabled()) {

            //std::cout << "DigOffset = " << digOffset << std::endl;
            //std::cout << "Calc Offset = " << calcSetup->CalcOffsetSamples() << "Calc: " << names[it] << std::endl;
            if(calcSetup->CalcOffsetSamples().AnyGreater(capturedSamples))
            {
                UTL_ErrorValueList errInfo = {{"Minimum offset", FloatS(0.0)},
                                              {"Maximum offset", capturedSamples},
                                              {"Offset Samples", calcSetup->CalcOffsetSamples()} };
                UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                         "StartCalcs::Calc offset samples is not in valid range. Check setups", 
                         measurePin, 
                         NO_SITES,
                         errInfo,
                         __FILE__, __LINE__);
            }

            for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
                if(calcSetup->CalcOffsetSamples()[*si] < digOffset[*si]) {
                    digOffset[*si] = calcSetup->CalcOffsetSamples()[*si];
                }
            }
            
            //std::cout << "New DigOffset = " << digOffset << std::endl;
        }
    }
clock offsetLoop;



    localCalc->Prepare();

 
    CalcManager::AddCapture(localName);  
clock getNames;


    
    DATABUFF.Create(localName, DATABUFF_DOUBLE_DATA);
    DATABUFF.SetAttribute(localName, "DisplayVisibility", "True");
    DATABUFF.ReenableExecution(localName);
    //code above needs to run before setcapturename
 
clock enableExecution;  
    
    DATABUFF.SetAttribute(localName, "SampleRate", CONV.FloatToString(captureSampleRate));
    
    for(auto setup : calcSetups)
    {
        //we do not want to use disabled calc settings to set dig readback
        //if we did the user could be wasting test time by reading back extra samples for no reason
        if(setup->IsCalcEnabled()) {
        
            //if calc has a larger offset than what is programmed to the readback is 
            //we need to still skip some data during the calc.. the buffer offset accounts for this
            setup->SetBufferOffset(setup->CalcOffsetSamples() - digOffset);
            
            
            //std::cout <<"Readback Samples = " << readbackSamples << std::endl;
            //std::cout << "Calc Samples = " << setup->CalcSamples() << " Calc: " << setup->CalcName() << std::endl;
            for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
                
                //assume that if the calc has 0 samples we want to readback all the data
                UnsignedS calcSamples = (setup->CalcSamples() == 0) ? capturedSamples : setup->CalcSamples();
                
                // std::cout<<"capturedSamples "<<capturedSamples<<" readbackSamples "<<readbackSamples<<" digOffset "<<digOffset<<" CalcSamples() "<<setup->CalcSamples() << "   Calc: " << setup->CalcName()<<std::endl; 

                UnsignedS calcReadbackSamples = setup->BufferOffset()[*si]+ calcSamples;
                //std::cout << "calc readback samples = " << calcReadbackSamples << std::endl;
                
                if(calcReadbackSamples > readbackSamples) { 
                    readbackSamples = calcReadbackSamples;
                }
                //std::cout << "New Readback Samples = " << readbackSamples << std::endl;
            }
        }
        setup->SetCaptureName(localName);
        setup->SetActiveCalcSites(ActiveSites);
    }
clock sampleLoop; 

    unsigned loops(1);
    std::vector<unsigned> allLoops;
    
    for(auto setup : calcSetups){
           if(setup->IsCalcEnabled()){
               loops = setup->GetNumLoops();
               allLoops.push_back(loops);
            }
    }
    
    auto allEqual = [](std::vector<unsigned> &testCase) {
         return std::adjacent_find(testCase.begin(), testCase.end(), std::not_equal_to<unsigned>()) == testCase.end();
    };
    
    if( !allEqual(allLoops) ){
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                         "StartCalcs::Calcs do not all have the same number of captures. This is not allowed. Check setups", 
                         measurePin, 
                         NO_SITES,
                         "Calc Name", 
                         StringS(localCalc->GetCalcName()),
                         __FILE__, __LINE__);
    }
    
    
    //anything that the calcs need to take care of before the calc starts
    //should be done here. typically it will be
    //the calc to the capture buffer and setting calc specific offset and sample size
    //based on the actual capture readback determined above
    for(auto setup : calcSetups)
    {
        setup->SetCaptureSampleRate(double(captureSampleRate)); //(unsigned(m_SampleRateCache));
        setup->UpdateCaptureParams();
    }
    
    

clock prepare;

    if(numActiveCalcs == 0){
        readbackSamples = capturedSamples;
        digOffset = 0;
    }
    
    //Allowing the calc loops to be different from
    //the actual defined dig loop in the RF setup
    //allows flexibility for user to setup a loop capture
    //but treat all the samples as 1 loop for the calc
    UnsignedS digSetupLoops(RF.GetDigitizerLoops(measurePin)[*ActiveSites.Begin()]);
    
     if( digSetupLoops > 1 && digOffset > 0 ){
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                         "StartCalcs::Digitizer readback offset is not currently supported when using digizer loop > 1.", 
                         measurePin, 
                         NO_SITES,
                         "Calc Name", 
                         StringS(localCalc->GetCalcName()),
                         __FILE__, __LINE__);
        return; //needed to avoid bad behavior in unit tests that blow through error calls
    }
    
    if(((readbackSamples + digOffset)*loops).AnyGreater(capturedSamples*digSetupLoops)) {
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                         "StartCalcs::The number of samples requested for the calc is greater than the number of samples in the measure setup", 
                         measurePin, 
                         NO_SITES,
                         "Calc Name", 
                         StringS(localCalc->GetCalcName()),
                         "Captured Samples",
                          capturedSamples,
                          "ReadBack Samples",
                          readbackSamples,
                          "Offset Samples",
                          digOffset,
                         __FILE__, __LINE__);
        return; //needed to avoid bad behavior in unit tests that blow through error calls
    }
    //set up a lock here to ensure that the user can't edit
    //settings while the calc is running
    for(auto setup : calcSetups)
    {
        setup->SetDeviceId();
        setup->LockCalcForExecution();
    }
    

      TimeStamper::Stamp("ModDemodHw::StartCalcs_ReadBegin: "+std::string(localName));

    RF.ReadDataBuffTimeDomain(measurePin, digOffset, readbackSamples*loops, DataMode, localName, SimData);
clock readBuff;

    //started flag verifies that we got through the driver
    //call without error, if we don't make it to this point
    // the calc threads won't be running so we will know
    // not to keep the calc locked
    for(auto setup : calcSetups)
    {
        setup->SetCalcStartedStatus(true);
    }
      TimeStamper::Stamp("ModDemodHw::StartCalcs_End: "+std::string(localName));

//std::cout << "Get Names = " << getNames.time(start) << std::endl;
//std::cout << "Enable Execution = " << enableExecution.time(getNames) << std::endl;
//std::cout << "offset Loop = " << offsetLoop.time(enableExecution) << std::endl;
//std::cout << "Sample Loop = " << sampleLoop.time(offsetLoop) << std::endl;
//std::cout << "Prepare = " << prepare.time(sampleLoop) << std::endl;
//std::cout << "read buff = " << readBuff.time(prepare) << std::endl;
//std::cout << "total start calcs = " << readBuff.time(start) << std::endl;


      
    
}

void ModDemodHw::PrintCalcProfile()
{
    TimeStamper::Dump();    
    TimeStamper::Clear();
}


void ModDemodHw::StartCalcs(BaseCalc &calc, BaseCalc &calc2, const RFDataModeS &DataMode, const FloatM1D &SimData)
{
    BaseCalc* localCalc = &calc;
    
    BaseCalc* localCalc2 = &calc2;
    
    PinM measurePin = localCalc->GetCapturePin();
    
    //validate both calcs use the same pin
    if(measurePin != localCalc2->GetCapturePin())
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                         "Measure Pin does not match between calcs", 
                         UTL_VOID, 
                         NO_SITES, 
                         StringS("ModDemod::StartCalcs"),  
                         __FILE__, __LINE__);
    
    StringS1D namesFirst = localCalc->GetCalcNames();
    StringS1D namesSecond = localCalc2->GetCalcNames();
    
    if(namesFirst.GetSize() < 1 || namesSecond.GetSize() < 1)
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                        "StartCalcs::One or more calcs have no associated name", 
                        UTL_VOID, 
                        NO_SITES, 
                        StringS("StartCalc"),  
                        __FILE__, __LINE__);
                        
    
    
    StringS localName = namesFirst[0] + "+" + namesSecond[0] + "_MODDEMOD_CAPTURE";
    
  TimeStamper::Stamp("ModDemodHw::StartCalcs_Begin: "+std::string(localName));
    
    UnsignedS capturedSamples(RF.GetMeasureSamples(measurePin)[*ActiveSites.Begin()]);
    FloatS captureSampleRate(RF.GetMeasureSampleRate(measurePin)[*ActiveSites.Begin()]);
  
  
    //maybe there is a better way to concatenate StringS1D??
    //Frustrating if not...
    std::vector<StringS> names;
    for(auto it = 0; it != namesFirst.GetSize(); ++it) {
        names.push_back(namesFirst[it]);
    }
    for(auto it = 0; it != namesSecond.GetSize(); ++it) {
        names.push_back(namesSecond[it]);
    }
    
    std::vector<GenericCalcBuffered*> calcSetups;
    int numActiveCalcs(0);
    
    for(auto name : names)
    {
        auto calcSetup = CalcManager::RequestCalc(std::string(name)).get();
        if(calcSetup)
        {
            calcSetups.emplace_back(calcSetup);
        
            if(calcSetup->IsCalcEnabled()) {
                ++numActiveCalcs;
            }
        }
    }
    
  
  
    UnsignedM digOffset(std::numeric_limits<unsigned>::max());
    UnsignedS readbackSamples(0);
    
    //we want to use whatever calc has the lowest offset fot the readback offset
    for(auto calcSetup : calcSetups)
    {
    
        calcSetup->SetCaptureSamples( capturedSamples.GetScalarValue());
        
        if(calcSetup->CalcOffsetSamples().AnyGreater(capturedSamples))
        {
            UTL_ErrorValueList errInfo = {{"Minimum offset", FloatS(0.0)},
                                            {"Maximum offset", capturedSamples},
                                            {"Offset Samples", calcSetup->CalcOffsetSamples()} };
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                        "StartCalcs::Calc offset samples is not in valid range. Check setups", 
                        measurePin, 
                        NO_SITES,
                        errInfo,
                        __FILE__, __LINE__);
        }
        //we do not want to use disabled calc settings to set dig readback
        //if we did the user could be wasting test time by reading back extra samples for no reason
        if(calcSetup->IsCalcEnabled()) {
            for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
                if(calcSetup->CalcOffsetSamples()[*si] < digOffset[*si]) {
                    digOffset[*si] = calcSetup->CalcOffsetSamples()[*si];
                }
            }
        }
    }
  
  
  
    localCalc->Prepare();
    localCalc2->Prepare();
  

    

    
    DATABUFF.ReleaseStorage(localName);
    CalcManager::AddCapture(localName);
    
    DATABUFF.SetAttribute(localName, "DisplayVisibility", "True");
    DATABUFF.SetAttribute(localName, "SampleRate", CONV.FloatToString(captureSampleRate));
    
    for(auto setup : calcSetups)
    {
    
        //we do not want to use disabled calc settings to set dig readback
        //if we did the user could be wasting test time by reading back extra samples for no reason
        if(setup->IsCalcEnabled()) {
            
            //if calc has a larger offset than what is programmed to the readback is 
            //we need to still skip some data during the calc.. the buffer offset accounts for this
            setup->SetBufferOffset(setup->CalcOffsetSamples() - digOffset);
            
         
            //assume that if the calc has 0 samples we want to readback all the data
            UnsignedS calcSamples = (setup->CalcSamples() == 0) ? capturedSamples : setup->CalcSamples();
            
            for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
            UnsignedS calcReadbackSamples = setup->BufferOffset()[*si]+ calcSamples;
                if(calcReadbackSamples > readbackSamples) { 
                    readbackSamples = calcReadbackSamples;
                }
            }
        }
        setup->SetCaptureName(localName);
        setup->SetActiveCalcSites(ActiveSites);
    }
    
    unsigned loops(1);
    std::vector<unsigned> allLoops;
    
    for(auto setup : calcSetups){
           if(setup->IsCalcEnabled()){
               loops = setup->GetNumLoops();
               allLoops.push_back(loops);
            }
    }
    
    auto allEqual = [](std::vector<unsigned> &testCase) {
         return std::adjacent_find(testCase.begin(), testCase.end(), std::not_equal_to<unsigned>()) == testCase.end();
    };
    
    if( !allEqual(allLoops) ){
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                         "StartCalcs::Calcs do not all have the same number of captures. This is not allowed. Check setups", 
                         measurePin, 
                         NO_SITES,
                         "Calc Name", 
                         StringS(localCalc->GetCalcName()),
                         __FILE__, __LINE__);
        return; //needed to avoid bad behavior in unit tests that blow through error calls
    }
    
    //anything that the calcs need to take care of before the calc starts
    //should be done here. typically it will be
    //the calc to the capture buffer and setting calc specific offset and sample size
    //based on the actual capture readback determined above
    for(auto setup : calcSetups)
    {
        setup->SetCaptureSampleRate(double(captureSampleRate));
        setup->UpdateCaptureParams();
    }
    
     if(numActiveCalcs == 0){
        readbackSamples = capturedSamples;
        digOffset = 0;
    }
    
    //Allowing the calc loops to be different from
    //the actual defined dig loop in the RF setup
    //allows flexibility for user to setup a loop capture
    //but treat all the samples as 1 loop for the calc
    UnsignedS digSetupLoops(RF.GetDigitizerLoops(measurePin)[*ActiveSites.Begin()]);
    
    if( digSetupLoops > 1 && digOffset > 0 ){
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                         "StartCalcs::Digitizer readback offset is not currently supported when using digizer loop > 1.", 
                         measurePin, 
                         NO_SITES,
                         "Calc Name", 
                         StringS(localCalc->GetCalcName()),
                         __FILE__, __LINE__);
    }
    
    if(((readbackSamples + digOffset)*loops).AnyGreater(capturedSamples*digSetupLoops)) {
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                         "StartCalcs::The number of samples requested for the calc is greater than the number of samples in the measure setup", 
                         measurePin, 
                         NO_SITES,
                         "Calc Name", 
                         StringS(localCalc->GetCalcName()),
                         "Captured Samples",
                          capturedSamples,
                          "ReadBack Samples",
                          readbackSamples,
                          "Offset Samples",
                          digOffset,
                         __FILE__, __LINE__);
         return; //needed to avoid bad behavior in unit tests that blow through error calls
    }
    

    //set up a lock here to ensure that the user can't edit
    //settings while the calc is running
    for(auto setup : calcSetups)
    {
        setup->SetDeviceId();
        setup->LockCalcForExecution();
    }
    

          TimeStamper::Stamp("ModDemodHw::StartCalcs_ReadBegin: "+std::string(localName));

    RF.ReadDataBuffTimeDomain(measurePin, digOffset, readbackSamples*loops, DataMode, localName, SimData);
    
    //started flag verifies that we got through the driver
    //call without error, if we don't make it to this point
    // the calc threads won't be running so we will know
    // not to keep the calc locked
    for(auto setup : calcSetups)
    {
        setup->SetCalcStartedStatus(true);
    }
    
          TimeStamper::Stamp("ModDemodHw::StartCalcs_End: "+std::string(localName));


}

void ModDemodHw::StartCalcs(BaseCalc &calc, const FloatM1D &userData, const FloatS userDataSampleRate, const BoolS isComplex)
{
    using clock = LTXC::Cosmos::CpuTickTime;
clock start;
    BaseCalc* localCalc = &calc;

    StringS1D names = localCalc->GetCalcNames();
    if(names.GetSize() < 1)
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                         "StartCalcs::The Calc has no associated name", 
                         UTL_VOID, 
                         NO_SITES, 
                         StringS("ModDemodStartCalcs"),  
                         __FILE__, __LINE__);
        
    StringS localName = names[0] + "_MODDEMOD_CAPTURE";
    

      TimeStamper::Stamp("ModDemodHw::StartCalcs_Begin: "+std::string(localName));

    m_IsComplexCache = isComplex;
    PinM measurePin = localCalc->GetCapturePin(); 
    UnsignedS userSamples(isComplex?(userData.GetSize()/2):userData.GetSize()); //m_IsComplexCache 
    FloatS userSampleRate(userDataSampleRate);  
    
    std::vector<GenericCalcBuffered*> calcSetups;
    int numActiveCalcs(0);
    
    for(auto it = 0; it != names.GetSize(); ++it)
    {
        auto calcSetup = CalcManager::RequestCalc(std::string(names[it])).get();
        if(calcSetup)
        {
            calcSetups.emplace_back(calcSetup);
        
            if(calcSetup->IsCalcEnabled()) {
                ++numActiveCalcs;
            }
        }
    }    
    
    UnsignedM digOffset(std::numeric_limits<unsigned>::max());
    UnsignedS readbackSamples(0);

    //we want to use whatever calc has the lowest offset fot the readback offset
    for(auto calcSetup : calcSetups) {
    
        calcSetup->SetCaptureSamples(unsigned(userSamples));
    
        //we do not want to use disabled calc settings to set dig readback
        //if we did the user could be wasting test time by reading back extra samples for no reason
        if(calcSetup->IsCalcEnabled()) {

            //std::cout << "DigOffset = " << digOffset << std::endl;
            //std::cout << "Calc Offset = " << calcSetup->CalcOffsetSamples() << "Calc: " << names[it] << std::endl;
            if(calcSetup->CalcOffsetSamples().AnyGreater(userSamples))
            {
                UTL_ErrorValueList errInfo = {{"Minimum offset", FloatS(0.0)},
                                              {"Maximum offset", userSamples},
                                              {"Offset Samples", calcSetup->CalcOffsetSamples()} };
                UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                         "StartCalcs::Calc offset samples is not in valid range. Check setups", 
                         measurePin, 
                         NO_SITES,
                         errInfo,
                         __FILE__, __LINE__);
            }

            for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
                if(calcSetup->CalcOffsetSamples()[*si] < digOffset[*si]) {
                    digOffset[*si] = calcSetup->CalcOffsetSamples()[*si];                    
                }
            }
            
            //std::cout << "New DigOffset = " << digOffset << std::endl;
        }
    }
clock offsetLoop;



    localCalc->Prepare();

 
    CalcManager::AddCapture(localName);  
clock getNames;


    
    DATABUFF.Create(localName, DATABUFF_DOUBLE_DATA);
    DATABUFF.SetAttribute(localName, "DisplayVisibility", "True");
    DATABUFF.ReenableExecution(localName);
    //code above needs to run before setcapturename
 
clock enableExecution;  
    
    DATABUFF.SetAttribute(localName, "SampleRate", CONV.FloatToString(userSampleRate));
    
    for(auto setup : calcSetups)
    {
        //we do not want to use disabled calc settings to set dig readback
        //if we did the user could be wasting test time by reading back extra samples for no reason
        if(setup->IsCalcEnabled()) {
        
            //if calc has a larger offset than what is programmed to the readback is 
            //we need to still skip some data during the calc.. the buffer offset accounts for this
            setup->SetBufferOffset(setup->CalcOffsetSamples() - digOffset);
            
            
            //std::cout <<"Readback Samples = " << readbackSamples << std::endl;
            //std::cout << "Calc Samples = " << setup->CalcSamples() << " Calc: " << setup->CalcName() << std::endl;
            for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
                
                //assume that if the calc has 0 samples we want to readback all the data
                UnsignedS calcSamples = (setup->CalcSamples() == 0) ? userSamples : setup->CalcSamples();
                
                // std::cout<<"userSamples "<<userSamples<<" readbackSamples "<<readbackSamples<<" digOffset "<<digOffset<<" CalcSamples() "<<setup->CalcSamples() << "   Calc: " << setup->CalcName()<<std::endl; 

                UnsignedS calcReadbackSamples = setup->BufferOffset()[*si]+ calcSamples;
                //std::cout << "calc readback samples = " << calcReadbackSamples << std::endl;
                
                if(calcReadbackSamples > readbackSamples) { 
                    readbackSamples = calcReadbackSamples;
                }
                //std::cout << "New Readback Samples = " << readbackSamples << std::endl;
            }
        }
        setup->SetCaptureName(localName);
        setup->SetActiveCalcSites(ActiveSites);
    }
clock sampleLoop; 

    unsigned loops(1);
    std::vector<unsigned> allLoops;
    
    for(auto setup : calcSetups){
           if(setup->IsCalcEnabled()){
               loops = setup->GetNumLoops();
               allLoops.push_back(loops);
            }
    }
    
    auto allEqual = [](std::vector<unsigned> &testCase) {
         return std::adjacent_find(testCase.begin(), testCase.end(), std::not_equal_to<unsigned>()) == testCase.end();
    };
    
    if( !allEqual(allLoops) ){
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                         "StartCalcs::Calcs do not all have the same number of captures. This is not allowed. Check setups", 
                         measurePin, 
                         NO_SITES,
                         "Calc Name", 
                         StringS(localCalc->GetCalcName()),
                         __FILE__, __LINE__);
        return; //needed to avoid bad behavior in unit tests that blow through error calls
    }
    
    
    //anything that the calcs need to take care of before the calc starts
    //should be done here. typically it will be
    //the calc to the capture buffer and setting calc specific offset and sample size
    //based on the actual capture readback determined above
    for(auto setup : calcSetups)
    {
        setup->SetCaptureSampleRate(double(userSampleRate));
        setup->UpdateCaptureParams();
    }
    
    

clock prepare;

    if(numActiveCalcs == 0){
        readbackSamples = userSamples;
        digOffset = 0;
    }
      
    UnsignedS readbackSamplesArrSize(isComplex?(userSamples*UnsignedS(2)):userSamples);
    FloatM1D userDataWrite(userData);    
    
    if(((readbackSamples + digOffset)*loops).AnyGreater(userSamples)) {
        std::string message = std::string("StartCalcs::The number of samples requested for the calc( (ReadbackSamples + Offset)*Captures ) is greater than the number of samples in the user data array\n") +
                         std::string("Calc Name : ") + std::string(localCalc->GetCalcName());
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                         message.c_str(), 
                         UTL_VOID, 
                         NO_SITES,
                         "User Samples",
                          userSamples,
                          "Readback Samples",
                          readbackSamples,
                          "Offset Samples",
                          digOffset,
                          "Calc loops(captures)",
                          UnsignedS(loops),
                         __FILE__, __LINE__);
    
        userDataWrite.Resize(readbackSamplesArrSize, 0, SV_CONTENT_LOSE); // Write empty array to buffer
        return; //needed to avoid bad behavior in unit tests that blow through error calls
    }
    else
    {
        readbackSamplesArrSize = (isComplex)?(readbackSamples*UnsignedS(2)):readbackSamples;
        userDataWrite.Resize(readbackSamplesArrSize*loops, 0, SV_CONTENT_LOSE);

        UnsignedS startIdx(0), endIdx(0), loopSpan(0);    
        for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        {
            UnsignedS digOffsetS = digOffset[*si];
            if (isComplex)  
                digOffsetS = 2*digOffset[*si];
            
            loopSpan = readbackSamplesArrSize; 
            
            for (UnsignedS loopIdx = 0; loopIdx < loops; ++loopIdx)
            {   
                startIdx = (loopSpan*loopIdx); 
                endIdx   = startIdx + readbackSamplesArrSize - 1;      
                userDataWrite.Slice(startIdx, endIdx) = userData.Slice(startIdx, endIdx); 
            }                              
        }
    }
        
        
    //set up a lock here to ensure that the user can't edit
    //settings while the calc is running
    for(auto setup : calcSetups)
    {
        setup->SetDeviceId();
        setup->LockCalcForExecution();
    }


      TimeStamper::Stamp("ModDemodHw::StartCalcs_WriteBegin: "+std::string(localName));


    DATABUFF.Write(localName, measurePin, userDataWrite);
clock writeBuff;

    //started flag verifies that we got through the driver
    //call without error, if we don't make it to this point
    // the calc threads won't be running so we will know
    // not to keep the calc locked
    for(auto setup : calcSetups)
    {
        setup->SetCalcStartedStatus(true);
    }
      TimeStamper::Stamp("ModDemodHw::StartCalcs_End: "+std::string(localName));

//std::cout << "Get Names = " << getNames.time(start) << std::endl;
//std::cout << "Enable Execution = " << enableExecution.time(getNames) << std::endl;
//std::cout << "offset Loop = " << offsetLoop.time(enableExecution) << std::endl;
//std::cout << "Sample Loop = " << sampleLoop.time(offsetLoop) << std::endl;
//std::cout << "Prepare = " << prepare.time(sampleLoop) << std::endl;
//std::cout << "write buff = " << writeBuff.time(prepare) << std::endl;
//std::cout << "total start calcs = " << writeBuff.time(start) << std::endl;

   
    
}


void ModDemodHw::ClearCalcs()
{
    CalcManager::ClearCalcs(); //deletes execution objects
    /*
    StringS1D activeBuffers = DATABUFF.GetNames();
    for(int i = 0; i < activeBuffers.GetSize(); ++i){
        DATABUFF.ReleaseStorage(activeBuffers[i]);
    }
    */
}

void ModDemodHw::ClearCalcsResults()
{
    CalcManager::ClearCalcsResults();
}

SiteContextType ModDemodHw::GetSrcSiteContext()
{
	  SiteContextType theType = SELECTED_SITES_TYPE; // LOADED_SITES_TYPE;
      if (m_SourceSetupMode == RF_LOADED_SITES)
          theType = LOADED_SITES_TYPE;
	  if (m_SourceSetupMode == RF_ACTIVE_SITES)
		   theType = ACTIVE_SITES_TYPE;
	  return(theType);
}
SiteContextType ModDemodHw::GetMsrSiteContext()
{
	  SiteContextType theType = SELECTED_SITES_TYPE; // LOADED_SITES_TYPE;
      if (m_MeasureSetupMode == RF_LOADED_SITES)
          theType = LOADED_SITES_TYPE;
	  if (m_MeasureSetupMode == RF_ACTIVE_SITES)
		   theType = ACTIVE_SITES_TYPE;
	  return(theType);
}




//keeping as potential fix for legacy unison driver wave name length restriction
//StringS ModDemodHw::GetUniqueWaveId()
//{
//    IntS waveformCounter = Tracker::waveformTracker.size()+1;
//    StringS waveformId = "WAVE_ID_" + CONV.IntToString(waveformCounter);
//    return waveformId;
//}

    }; // namespace APPS
};     // namespace UTL         
