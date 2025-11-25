#include <iostream>

#include <UTL_ModDemod.h>
#include "Routines.h"
#include "support_lib/rf/rfUnitTestDebug.h"

const double timeoutRfMeasure = (IsLongRunEnvBuild() ? (60*32) : 10); //seconds


TMResultM UTRfPowerSweep(const MeasurePower &measureType, const RfSourceMode &sourceMode, const MeasureTriggerMode &trigMode, const StringS& waveName="")
{ 
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================

    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6, frequency+30e6, frequency+50e6 };

    PinM    MeasurePin      = "RfMeasure";
    FloatS  period          = 40e-6;
    FloatS  utpAverages     = 1;

    UnitTestSetupObjects setupObjects("RFSync");
    
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    RfPowerSweep mySweep("sweepTest");

    mySweep.ClearMeasurePoints();
    
    FloatS level = -5;
    FloatS par(0);

    mySweep.SetMeasurePins(MeasurePin);
    mySweep.SetSourcePin(SourcePin);
    mySweep.SetSourceMode(sourceMode);
    if(trigMode == MeasureTriggerMode::TRIGGER_SOFTWARE)
    {
        mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    }
    else 
    {
        mySweep.SetSyncTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0);
        mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS);
    }
    mySweep.SetSourceSplitMode(true);
    mySweep.SetBasebandHardware(SYSTEM_AWG);
    
    if(sourceMode == RfSourceMode::MODULATED) {
        RfModulation::RfWaveformInfo waveInfo("MyWave");
        waveInfo.LoadWaveform("./waveforms/" + waveName);
        
        period = waveInfo.GetPeriod()[*ActiveSites.Begin()];
        
        mySweep.SetSourceWaveform(waveInfo);
        par = waveInfo.GetPeakToAverage()[*ActiveSites.Begin()];
    }
     
     mySweep.SetMeasureType(measureType);
     mySweep.SetupBandMeasure("bandMeas", 10e6);
     mySweep.SpectrumSetRbw(15e3);

     mySweep.OptimizeMeasurePoints(true);
    
   
    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {
        //excercizing all options, should behave the same
        mySweep.AddMeasurePoint(CONV.IntToString(i), --level, 3.0+par, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages);  
        mySweep.AddMeasurePoint(CONV.IntToString(i), 0,  --level, 3.0+par, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages);  
        mySweep.AddMeasurePoint(CONV.IntToString(i), FloatM(--level), FloatM(3.0+par), sourceFrequencies[i], sourceFrequencies[i], period, utpAverages);  
        mySweep.AddMeasurePoint(CONV.IntToString(i), 0, FloatM(--level), FloatM(3.0+par), sourceFrequencies[i], sourceFrequencies[i], period, utpAverages);  
    }
    
    mySweep.GetSourcePin();
    mySweep.GetBasebandHardware();
    mySweep.GetMeasurePins();
    mySweep.GetMeasureType();
    mySweep.GetSourceMode();
    mySweep.GetSpectrumRbw();
    mySweep.GetTriggerMode();
    
    mySweep.Prepare();
    if(trigMode == MeasureTriggerMode::TRIGGER_BUS)
    {
        trig.ExecAfterPrepare();
    }
    
    auto sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
        mySweep.GetNextPoint();
        mySweep.StartNextPoint();

        if(trigMode == MeasureTriggerMode::TRIGGER_BUS)
        {
            trig.Generate();
        }
        TIME.Wait(period);
       
    }
    
    mySweep.StartProcessing();

    FloatM1D powers(sourceFrequencies.size());
    StringS1D tags(sourceFrequencies.size());

    if(measureType == MeasurePower::ENVELOPE)
    {
        // 1st way to read power
        mySweep.ReadPower(MeasurePin, tags, powers);
        
        // 2nd way to read power
        for(int i = 0; i < sourceFrequencies.size(); ++i)
        {   
            mySweep.GetPower(CONV.IntToString(i));

        }
    }
    else
    {
        for(int i = 0; i < sourceFrequencies.size(); ++i)
        {   
           mySweep.GetPower(CONV.IntToString(i),  "bandMeas" );

        }
    }
    mySweep.Cleanup();
    mySweep.Cleanup(false, false);
    
    // right now we don't support sim data entry
    // so it doesn't make sense to datalog any results.
    // if the test block executes without error we call it a pass
    return localTMResult;
}

TMResultM UTRfPowerSweepDualPin(const MeasurePower &measureType, const RfSourceMode &sourceMode, const MeasureTriggerMode &trigMode)
{ 
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");
    //================================================================================
    //                   Measure Setup                
    //================================================================================

    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6, frequency+30e6, frequency+50e6 };

    PinM    MeasurePin      = "RfMeasure";
    PinM    MeasurePinAux   = "RfMeasureAux";
    PinML   DualPins = MeasurePin + MeasurePinAux;
    FloatS  period          = 40e-6;
    FloatS  utpAverages     = 1;
    

    RfPowerSweep mySweep("sweepTestDual");

    mySweep.ClearMeasurePoints();
    
    FloatS level = -5;
    FloatS par(0);

    mySweep.SetMeasurePins(DualPins);
    mySweep.SetSourcePin(SourcePin);
    mySweep.SetSourceMode(sourceMode);

    if(trigMode == MeasureTriggerMode::TRIGGER_SOFTWARE)
    {
        mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    }
    else 
    {
        mySweep.SetSyncTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0);
        mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS);
    }
    mySweep.SetSourceSplitMode(true);
    mySweep.SetBasebandHardware(SYSTEM_AWG);
    
    if(sourceMode == RfSourceMode::MODULATED) {
        RfModulation::RfWaveformInfo waveInfo("MyWave");
        waveInfo.LoadWaveform("./waveforms/LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT.urf");
        
        period = waveInfo.GetPeriod()[*ActiveSites.Begin()];
        
        mySweep.SetSourceWaveform(waveInfo);
        par = waveInfo.GetPeakToAverage()[*ActiveSites.Begin()];
    }
     
     mySweep.SetMeasureType(measureType);
     mySweep.SetupBandMeasure("bandMeas", 10e6);
     mySweep.SpectrumSetRbw(15e3);

     mySweep.OptimizeMeasurePoints(true);
    
   
    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {
        mySweep.AddMeasurePoint(CONV.IntToString(i), --level, 3.0+par, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages);  
    }
    
    mySweep.GetSourcePin();
    mySweep.GetBasebandHardware();
    mySweep.GetMeasurePins();
    mySweep.GetMeasureType();
    mySweep.GetSourceMode();
    mySweep.GetSpectrumRbw();
    mySweep.GetTriggerMode();
    
    mySweep.Prepare();
    if(trigMode == MeasureTriggerMode::TRIGGER_BUS)
    {
        trig.ExecAfterPrepare();
    }
    
    auto sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
        mySweep.GetNextPoint();
        mySweep.StartNextPoint();

        if(trigMode == MeasureTriggerMode::TRIGGER_BUS)
        {
            trig.Generate();
        }
        TIME.Wait(period);
       
    }
    
    mySweep.StartProcessing();

    FloatM1D powers(sourceFrequencies.size());
    StringS1D tags(sourceFrequencies.size());

    
    if(measureType == MeasurePower::ENVELOPE)
    {
        for(PinMLIter pinIter = DualPins.Begin(); !pinIter.End(); ++pinIter)
        {
            // 1st way to read power
            mySweep.ReadPower(*pinIter, tags, powers);
        }
        // 2nd way to read power
        for(int i = 0; i < sourceFrequencies.size(); ++i)
        {   
            mySweep.GetPower(CONV.IntToString(i));

        }
        
    }
    else
    {
        for(int i = 0; i < sourceFrequencies.size(); ++i)
        {   
           mySweep.GetPower(CONV.IntToString(i),  "bandMeas" );

        }
    }
    mySweep.Cleanup();
    mySweep.Cleanup(false, false);
    
    // right now we don't support sim data entry
    // so it doesn't make sense to datalog any results.
    // if the test block executes without error we call it a pass
    return localTMResult;
}

enum class ErrType
{
    INVALID_POINTS
};

TMResultM UTRfPowerSweepNegative(ErrType error)
{ 
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = (error == ErrType::INVALID_POINTS) ? 0.0 : 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================

    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6 };

    PinM    MeasurePin      = "RfMeasure";
    FloatS  period          = 40e-6;
    FloatS  utpAverages     = 1;

    UnitTestSetupObjects setupObjects("RFSync");
    
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    RfPowerSweep mySweep("sweepTest");

    mySweep.ClearMeasurePoints();
    
    FloatS level = -5;
    FloatS par(0);

    mySweep.SetMeasurePins(MeasurePin);
    mySweep.SetSourcePin(SourcePin);
    mySweep.SetSourceMode(RfSourceMode::CW);

    mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    

    mySweep.SetSourceSplitMode(true);
    mySweep.SetBasebandHardware(SYSTEM_AWG);
     
    mySweep.SetMeasureType(MeasurePower::ENVELOPE);
    mySweep.SetupBandMeasure("bandMeas", 10e6);
    mySweep.SpectrumSetRbw(15e3);

    mySweep.OptimizeMeasurePoints(true);
    
   
    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {
        mySweep.AddMeasurePoint(CONV.IntToString(i), --level, 3.0+par, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages);  
    }
    
    mySweep.GetSourcePin();
    mySweep.GetBasebandHardware();
    mySweep.GetMeasurePins();
    mySweep.GetMeasureType();
    mySweep.GetSourceMode();
    mySweep.GetSpectrumRbw();
    mySweep.GetTriggerMode();
    
    NEGATIVE(mySweep.Prepare());

    auto sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
        mySweep.GetNextPoint();
        mySweep.StartNextPoint();
        TIME.Wait(period);
    }

    mySweep.StartProcessing();

    FloatM1D powers(sourceFrequencies.size());
    StringS1D tags(sourceFrequencies.size());


    // 1st way to read power
    mySweep.ReadPower(MeasurePin, tags, powers);

    // 2nd way to read power
    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {   
        mySweep.GetPower(CONV.IntToString(i));

    }

    mySweep.Cleanup();
    mySweep.Cleanup(false, false);

    // right now we don't support sim data entry
    // so it doesn't make sense to datalog any results.
    // if the test block executes without error we call it a pass
    return localTMResult;
}

TMResultM UTRf_LteMeasurement(StringS MeasureLabel)
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    StringS waveName("fdd_1p4MHz_rb6_ecp");
    StringS wavePath("lte-ul_fdd_1.4MHz_cell0_rb6_rboff0_seed1_ecp_filt-wide_fs11.52MHz_ref11.52MHz");
    StringS path = "./waveforms/" + wavePath + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    LteRFMeasurement meas(MeasureLabel);

    meas.SetPins(MeasurePin);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(-10);
    meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, false);
    meas.SetDynamicRangeEnhancement(1);
    meas.SetDataTimeout(timeoutRfMeasure);
    

    meas.SignalDescribeFromWaveform(wave);
    meas.SignalLoadReferenceData(wave);

    meas.DemodSetSyncMode(LTE_SYNC_MODE::FREE_RUN);
    meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);
    meas.DemodSetDataEqualizer(LTE_EQ_MODE::DMRS);
    meas.DemodSetDcOffsetCorrection(LTE_DC_CORRECTION::DC_CORRECTION_ON);
    
    meas.EnableEVMResult(true);
    meas.DemodSetCFOCorrection(LTE_CFO_MODE::CFO_OFF);
    meas.DemodSetEvmWindow(LTE_EVM_WINDOW::WINDOW_MODE_ON);
    meas.DemodSetTimeGate(wave, 0.0, 0.0);
    meas.DemodSetTimeGate(wave);
    meas.EnableIqImbalanceResult(true);
    meas.EnableAclrEUTRAResult(true);
    meas.EnableAclrUTRA1Result(true);
    meas.EnableAclrUTRA2Result(false);
    
    meas.ACLRSetTimeGate(wave);
    // testing that overshoot is adjusted back to the start and end of capture
    meas.ACLRSetTimeGate(wave, -10e-6, 10e-6);
    
    meas.EnableIqImbalanceResult(true);
    meas.EnableOverrangeResult(true);
    meas.EnablePowerResult(true);
    meas.PowerSetTimeGate(wave);
    meas.PowerSetTimeGate(wave, 0.0, 0.0);
    
    meas.EnableTimeDomainResult(true);
    meas.EnableConstellationResult(true);

    //getters
    BoolM getError = (meas.GetCenterFrequency() == frequency);
    getError &= (meas.GetPins() == MeasurePin);
    getError &= (meas.GetCalibrationMode() == RF_DATA_CALIBRATED);
    getError &= (meas.GetIFEqualizationEnabled() == false);
    getError &= (meas.GetRefLevel() == -10);
    getError &= (meas.GetPerformanceMode() == RF_PERFORMANCE_HIGH_SNR);
    getError &= (meas.GetDynamicRangeEnhancement() == 1);
    getError &= (meas.GetSignalPeriod() == wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetTriggerMode() == MeasureTriggerMode::TRIGGER_SOFTWARE);
    getError &= (meas.GetPowerEnabled() == true);
    getError &= (meas.GetOverrangeEnabled() == true);

    RfModulation::LteWaveformInfo lteInfo(wave);
    getError &= (meas.GetSignalBandwidth() == lteInfo.GetChannelBandwidth());
    getError &= (meas.GetSignalCyclicPrefixType() == lteInfo.GetCpType());
    getError &= (meas.GetSignalLinkDirection() == lteInfo.GetLinkDirection());
    getError &= (meas.GetSignalFrameType() == lteInfo.GetFrameStructure());
    getError &= (meas.GetSignalUplinkDownlinkConfiguration() == lteInfo.GetUdConfig());
    getError &= (meas.GetDemodSyncMode() == LTE_SYNC_MODE::FREE_RUN);
    getError &= (meas.GetDemodDataEqualizer() == LTE_EQ_MODE::DMRS);
    getError &= (meas.GetDemodCFOCorrection() == LTE_CFO_MODE::CFO_OFF);
    getError &= (meas.GetDemodEvmWindow() == LTE_EVM_WINDOW::WINDOW_MODE_ON);
    getError &= (meas.GetDemodResamplingMode() == ResamplingMode::RESAMPLE_REFERENCE);
    getError &= (meas.GetDemodDcOffsetCorrection() == LTE_DC_CORRECTION::DC_CORRECTION_ON);
    getError &= (meas.GetDemodIqImbalanceEnabled() == true);
    getError &= (meas.GetDemodEnabled() == true);

    meas.Prepare();

    FloatM burstStart = wave.GetBurstStartMarker()[0] / wave.GetSampleRate();
    FloatM burstStop = wave.GetBurstStopMarker()[0] / wave.GetSampleRate();
    FloatS burstDuration = burstStop[*ActiveSites.Begin()] - burstStart[*ActiveSites.Begin()];

    getError &= (meas.GetPowerGateStart() == burstStart);
    getError &= (meas.GetPowerGateDuration() ==  burstDuration);
    getError &= (meas.GetDemodGateStart() == burstStart);
    getError &= (meas.GetDemodGateDuration() ==  wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetACLRGateStart() == burstStart);
    getError &= (meas.GetACLRGateDuration() == wave.GetPeriod()[*ActiveSites.Begin()]);

    meas.StartMeasurement();
    
    FloatM power = meas.GetEnvelopePower(MeasurePin);

    meas.StartProcessing();


    FloatM dataEvm = meas.GetDataEvm(MeasurePin);
    power = meas.GetEnvelopePower(MeasurePin);
    
    meas.GetGainImbalance(MeasurePin);
    meas.GetIQOffset(MeasurePin);
    meas.GetQuadratureError(MeasurePin);
    meas.GetCarrierFrequencyOffset(MeasurePin);

   meas.GetMagErrorHiWindow(MeasurePin);
   meas.GetMagErrorLoWindow(MeasurePin);
    meas.GetRmsMagError(MeasurePin);

    meas.GetMaxDataEvm(MeasurePin);
    meas.GetMaxDataEvmLocation(MeasurePin);

    meas.GetMeasuredTimeDomain(MeasurePin);

   meas.GetPhaseErrorHiWindow(MeasurePin);
   meas.GetPhaseErrorLoWindow(MeasurePin);
    meas.GetRmsPhaseError(MeasurePin);

    meas.GetRmsEvmDb(MeasurePin);
    meas.GetRmsEvmPercent(MeasurePin);
   meas.GetRmsEvmHiWindow(MeasurePin);
   meas.GetRmsEvmLoWindow(MeasurePin);

    meas.GetAclrCenterChannelPower(MeasurePin);
    meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, UPPER_CHANNEL);
    meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, LOWER_CHANNEL);
    meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_EUTRA, UPPER_CHANNEL);
    meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_EUTRA, LOWER_CHANNEL);

    meas.GetConstellation(MeasurePin);

    localTMResult |= DLOG.Value(UTL_VOID, dataEvm, 0.0, 5.0);
    if(localTMResult.AnyEqual(TM_FAIL)) std::cout << MeasureLabel << " EVM Result = " << dataEvm << std::endl;

     localTMResult |= DLOG.Value(UTL_VOID, power, -80.0, 20.0);
    if(localTMResult.AnyEqual(TM_FAIL)) std::cout << MeasureLabel << " Power Result = " << power << std::endl;

    localTMResult |= (getError.AnyEqual(false)) ? TM_FAIL : TM_PASS;
    if(localTMResult.AnyEqual(TM_FAIL)) std::cout << MeasureLabel << " Getting Settings" << std::endl;

    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    meas.Cleanup();

    return localTMResult;
}

TMResultM UTRf_LteMeasurement_Manual(StringS MeasureLabel)
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    StringS waveName("LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT");
    StringS path = "./waveforms/" + waveName + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    LteRFMeasurement meas(MeasureLabel);

    meas.SetPins(MeasurePin);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(-10);
    meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, false);
    meas.SetDynamicRangeEnhancement(1);
    meas.SetDataTimeout(timeoutRfMeasure);
    
    meas.SignalSetPeriod(wave.GetPeriod()[*ActiveSites.Begin()]);

    RfModulation::LteWaveformInfo lteInfo(wave);
    meas.SignalLoadReferenceData(lteInfo.GetRefArray(), lteInfo.GetRefSampleRate(), true);

    meas.SignalSetChannelBandwidth(lteInfo.GetChannelBandwidth());
    meas.SignalSetCyclicPrefixType(lteInfo.GetCpType());
    meas.SignalSetFrameType(lteInfo.GetFrameStructure());
    meas.SignalSetLinkDirection(lteInfo.GetLinkDirection());
    meas.SignalSetUplinkDownlinkConfiguration(lteInfo.GetUdConfig());

    meas.DemodSetSyncMode(LTE_SYNC_MODE::FREE_RUN);
    meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);
    meas.DemodSetDataEqualizer(LTE_EQ_MODE::DMRS);
    meas.DemodSetDcOffsetCorrection(LTE_DC_CORRECTION::DC_CORRECTION_ON);
    
    meas.EnableEVMResult(true);
    meas.DemodSetCFOCorrection(LTE_CFO_MODE::CFO_ON);
    meas.DemodSetEvmWindow(LTE_EVM_WINDOW::WINDOW_MODE_ON);
    meas.DemodSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
    meas.EnableIqImbalanceResult(true);
    meas.EnableAclrEUTRAResult(true);
    meas.EnableAclrUTRA1Result(true);
    meas.EnableAclrUTRA2Result(false);
    meas.ACLRSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
    
    meas.EnableIqImbalanceResult(true);
    meas.EnableOverrangeResult(true);
    meas.EnablePowerResult(true);
    meas.PowerSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);

    //getters
    BoolM getError = (meas.GetCenterFrequency() == frequency);
    getError &= (meas.GetPins() == MeasurePin);
    getError &= (meas.GetCalibrationMode() == RF_DATA_CALIBRATED);
    getError &= (meas.GetIFEqualizationEnabled() == false);
    getError &= (meas.GetRefLevel() == -10);
    getError &= (meas.GetPerformanceMode() == RF_PERFORMANCE_HIGH_SNR);
    getError &= (meas.GetDynamicRangeEnhancement() == 1);
    getError &= (meas.GetSignalPeriod() == wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetTriggerMode() == MeasureTriggerMode::TRIGGER_SOFTWARE);
    getError &= (meas.GetPowerGateStart() == 0.0);
    getError &= (meas.GetPowerGateDuration() ==  wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetPowerEnabled() == true);
    getError &= (meas.GetOverrangeEnabled() == true);

    getError &= (meas.GetSignalBandwidth() == lteInfo.GetChannelBandwidth());
    getError &= (meas.GetSignalCyclicPrefixType() == lteInfo.GetCpType());
    getError &= (meas.GetSignalLinkDirection() == lteInfo.GetLinkDirection());
    getError &= (meas.GetSignalFrameType() == lteInfo.GetFrameStructure());
    getError &= (meas.GetSignalUplinkDownlinkConfiguration() == lteInfo.GetUdConfig());
    getError &= (meas.GetDemodGateStart() == 0.0);
    getError &= (meas.GetDemodGateDuration() ==  wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetDemodSyncMode() == LTE_SYNC_MODE::FREE_RUN);
    getError &= (meas.GetDemodDataEqualizer() == LTE_EQ_MODE::DMRS);
    getError &= (meas.GetDemodCFOCorrection() == LTE_CFO_MODE::CFO_ON);
    getError &= (meas.GetDemodEvmWindow() == LTE_EVM_WINDOW::WINDOW_MODE_ON);
    getError &= (meas.GetDemodResamplingMode() == ResamplingMode::RESAMPLE_REFERENCE);
    getError &= (meas.GetDemodDcOffsetCorrection() == LTE_DC_CORRECTION::DC_CORRECTION_ON);
    getError &= (meas.GetDemodIqImbalanceEnabled() == true);
    getError &= (meas.GetACLRGateStart() == 0.0);
    getError &= (meas.GetACLRGateDuration() == wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetDemodEnabled() == true);

    meas.Prepare();
    meas.StartMeasurement();
    meas.WaitForCapture();

    FloatM power;
    power = meas.GetEnvelopePower(MeasurePin);

    
    // Have to give it the data manually because the measurement was not set up using the waveform data object.
    // without waveform data the simulation falls back to cw so the demod only works if we inject "capture" data here
    meas.StartProcessing(MeasurePin, lteInfo.GetRefSampleRate(), lteInfo.GetRefArray());


    FloatM dataEvm = meas.GetDataEvm(MeasurePin);

    power = meas.GetEnvelopePower(MeasurePin);

    meas.GetGainImbalance(MeasurePin);
    meas.GetIQOffset(MeasurePin);
    meas.GetQuadratureError(MeasurePin);
    meas.GetCarrierFrequencyOffset(MeasurePin);

    meas.GetMagErrorHiWindow(MeasurePin);
    meas.GetMagErrorLoWindow(MeasurePin);
    meas.GetRmsMagError(MeasurePin);

    meas.GetMaxDataEvm(MeasurePin);
    meas.GetMaxDataEvmLocation(MeasurePin);

    meas.GetMeasuredTimeDomain(MeasurePin);

    meas.GetPhaseErrorHiWindow(MeasurePin);
    meas.GetPhaseErrorLoWindow(MeasurePin);
    meas.GetRmsPhaseError(MeasurePin);

    meas.GetRmsEvmDb(MeasurePin);
    meas.GetRmsEvmPercent(MeasurePin);
    meas.GetRmsEvmHiWindow(MeasurePin);
    meas.GetRmsEvmLoWindow(MeasurePin);

    meas.GetAclrCenterChannelPower(MeasurePin);
    meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, UPPER_CHANNEL);
    meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, LOWER_CHANNEL);
    meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_EUTRA, UPPER_CHANNEL);
    meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_EUTRA, LOWER_CHANNEL);

    localTMResult |= DLOG.Value(UTL_VOID, dataEvm, 0.0, 1.0);
    if(localTMResult.AnyEqual(TM_FAIL)) std::cout << MeasureLabel << " EVM Result = " << dataEvm << std::endl;

    localTMResult |= DLOG.Value(UTL_VOID, power, -80.0, 20.0);
    if(localTMResult.AnyEqual(TM_FAIL)) std::cout << MeasureLabel << " Power Result = " << power << std::endl;

    localTMResult |= (getError.AnyEqual(false)) ? TM_FAIL : TM_PASS;
    if(localTMResult.AnyEqual(TM_FAIL)) std::cout << MeasureLabel << " Getting Settings" << std::endl;

    std::cerr << meas << std::endl; // excercise ostream but sends to null
    meas.Display();
    meas.PlotResults(MeasurePin);

    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    meas.Cleanup(true, true);

    return localTMResult;
}

// Test for the change in sample rate when the Spectrum Optimization is on. 
// We use one of the existing waveforms for LTE 
// It also checks for the time domain results.
TMResultM UTRf_LteMeasurementSpecOpt(StringS MeasureLabel)
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    StringS waveName("fdd_20MHz_rb100_ncp");
    StringS wavePath("lte-ul_fdd_20MHz_cell0_rb100_rboff0_seed1_ncp_filt-wide_fs59.52MHz_ref59.52MHz");
    StringS path = "./waveforms/" + wavePath + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    LteRFMeasurement meas(MeasureLabel);

    meas.SetPins(MeasurePin);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(-10);
    meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, false);
    meas.SetDynamicRangeEnhancement(1);
    meas.SetDataTimeout(timeoutRfMeasure);
    

    meas.SignalDescribeFromWaveform(wave);
    meas.SignalLoadReferenceData(wave);

    meas.DemodSetSyncMode(LTE_SYNC_MODE::FREE_RUN);
    meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);
    meas.DemodSetDataEqualizer(LTE_EQ_MODE::DMRS);
    meas.DemodSetDcOffsetCorrection(LTE_DC_CORRECTION::DC_CORRECTION_ON);
    
    meas.EnableEVMResult(true);
    meas.DemodSetCFOCorrection(LTE_CFO_MODE::CFO_OFF);
    meas.DemodSetEvmWindow(LTE_EVM_WINDOW::WINDOW_MODE_ON);
    meas.DemodSetTimeGate(wave, 0.0, 0.0);
    meas.DemodSetTimeGate(wave);
    meas.EnableIqImbalanceResult(true);
    meas.EnableAclrEUTRAResult(true);
    meas.EnableAclrUTRA1Result(true);
    meas.EnableAclrUTRA2Result(false);
    
    meas.ACLRSetTimeGate(wave);
    // testing that overshoot is adjusted back to the start and end of capture
    meas.ACLRSetTimeGate(wave, -10e-6, 10e-6);
    
    meas.EnableIqImbalanceResult(true);
    meas.EnableOverrangeResult(true);
    meas.EnablePowerResult(true);
    meas.PowerSetTimeGate(wave);
    meas.PowerSetTimeGate(wave, 0.0, 0.0);
    
    meas.EnableTimeDomainResult(true);
    meas.EnableConstellationResult(true);

    //getters
    BoolM getError = (meas.GetCenterFrequency() == frequency);
    getError &= (meas.GetPins() == MeasurePin);
    getError &= (meas.GetCalibrationMode() == RF_DATA_CALIBRATED);
    getError &= (meas.GetIFEqualizationEnabled() == false);
    getError &= (meas.GetRefLevel() == -10);
    getError &= (meas.GetPerformanceMode() == RF_PERFORMANCE_HIGH_SNR);
    getError &= (meas.GetDynamicRangeEnhancement() == 1);
    getError &= (meas.GetSignalPeriod() == wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetTriggerMode() == MeasureTriggerMode::TRIGGER_SOFTWARE);
    getError &= (meas.GetPowerEnabled() == true);
    getError &= (meas.GetOverrangeEnabled() == true);

    RfModulation::LteWaveformInfo lteInfo(wave);
    getError &= (meas.GetSignalBandwidth() == lteInfo.GetChannelBandwidth());
    getError &= (meas.GetSignalCyclicPrefixType() == lteInfo.GetCpType());
    getError &= (meas.GetSignalLinkDirection() == lteInfo.GetLinkDirection());
    getError &= (meas.GetSignalFrameType() == lteInfo.GetFrameStructure());
    getError &= (meas.GetSignalUplinkDownlinkConfiguration() == lteInfo.GetUdConfig());
    getError &= (meas.GetDemodSyncMode() == LTE_SYNC_MODE::FREE_RUN);
    getError &= (meas.GetDemodDataEqualizer() == LTE_EQ_MODE::DMRS);
    getError &= (meas.GetDemodCFOCorrection() == LTE_CFO_MODE::CFO_OFF);
    getError &= (meas.GetDemodEvmWindow() == LTE_EVM_WINDOW::WINDOW_MODE_ON);
    getError &= (meas.GetDemodResamplingMode() == ResamplingMode::RESAMPLE_REFERENCE);
    getError &= (meas.GetDemodDcOffsetCorrection() == LTE_DC_CORRECTION::DC_CORRECTION_ON);
    getError &= (meas.GetDemodIqImbalanceEnabled() == true);
    getError &= (meas.GetDemodEnabled() == true);

    meas.Prepare();

    FloatM burstStart = wave.GetBurstStartMarker()[0] / wave.GetSampleRate();
    FloatM burstStop = wave.GetBurstStopMarker()[0] / wave.GetSampleRate();
    FloatS burstDuration = burstStop[*ActiveSites.Begin()] - burstStart[*ActiveSites.Begin()];

    getError &= (meas.GetPowerGateStart() == burstStart);
    getError &= (meas.GetPowerGateDuration() ==  burstDuration);
    getError &= (meas.GetDemodGateStart() == burstStart);
    getError &= (meas.GetDemodGateDuration() ==  wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetACLRGateStart() == burstStart);
    getError &= (meas.GetACLRGateDuration() == wave.GetPeriod()[*ActiveSites.Begin()]);

    meas.StartMeasurement();
    
    FloatM power = meas.GetEnvelopePower(MeasurePin);

    meas.StartProcessing();


    FloatM dataEvm = meas.GetDataEvm(MeasurePin);
    power = meas.GetEnvelopePower(MeasurePin);
    
    meas.GetGainImbalance(MeasurePin);
    meas.GetIQOffset(MeasurePin);
    meas.GetQuadratureError(MeasurePin);
    meas.GetCarrierFrequencyOffset(MeasurePin);

    meas.GetMagErrorHiWindow(MeasurePin);
    meas.GetMagErrorLoWindow(MeasurePin);
    meas.GetRmsMagError(MeasurePin);

    meas.GetMaxDataEvm(MeasurePin);
    meas.GetMaxDataEvmLocation(MeasurePin);

    meas.GetPhaseErrorHiWindow(MeasurePin);
    meas.GetPhaseErrorLoWindow(MeasurePin);
    meas.GetRmsPhaseError(MeasurePin);

    meas.GetRmsEvmDb(MeasurePin);
    meas.GetRmsEvmPercent(MeasurePin);
    meas.GetRmsEvmHiWindow(MeasurePin);
    meas.GetRmsEvmLoWindow(MeasurePin);

    meas.GetAclrCenterChannelPower(MeasurePin);
    meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, UPPER_CHANNEL);
    meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, LOWER_CHANNEL);
    meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_EUTRA, UPPER_CHANNEL);
    meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_EUTRA, LOWER_CHANNEL);

    FloatM  delta0p1Float   = 0.1;
    IntM    delta1Int       = 1;
    FloatM  delta0p01Float  = 0.01;
    FloatM1D    constArry = meas.GetConstellation(MeasurePin);
    FloatM      constArrySize = constArry.GetSize();
    FloatM1D    measTd = meas.GetMeasuredTimeDomain(MeasurePin);
    FloatM      measDotProduct = VSA.Math.DotProduct(measTd, measTd);
    FloatM      measTdSize = measTd.GetSize();
    
    FloatM expectedMeasTdSize       = 245760;
    FloatM expectedMeasDotProduct   = 5066;
    IntM   expectedConstSize        = 245760;

    localTMResult |= DLOG.Value(UTL_VOID, measDotProduct, expectedMeasDotProduct-2*delta1Int, expectedMeasDotProduct+2*delta1Int);
    if(localTMResult.AnyEqual(TM_FAIL))
    { 
        std::cout << MeasureLabel << " Meas Dot Product expected = " << expectedMeasDotProduct << " resulted: "<< measDotProduct << std::endl;
    }
    
    localTMResult |= DLOG.Value(UTL_VOID, measTdSize, expectedMeasTdSize-delta0p1Float, expectedMeasTdSize+delta0p1Float);
    if(localTMResult.AnyEqual(TM_FAIL))
    { 
        std::cout << MeasureLabel << " Meas Size expected = " << expectedMeasTdSize << " resulted: "<< measTdSize << std::endl;
    }
    
    localTMResult |= DLOG.Value(UTL_VOID, constArrySize, expectedConstSize-delta0p1Float, expectedConstSize+delta0p1Float);
    if(localTMResult.AnyEqual(TM_FAIL))
    { 
        std::cout << MeasureLabel << " Const Size expected = " << expectedConstSize << " resulted: "<< constArrySize << std::endl;
    }
    
    localTMResult |= DLOG.Value(UTL_VOID, dataEvm, 0.0, 5.0);
    if(localTMResult.AnyEqual(TM_FAIL)) 
        std::cout << MeasureLabel << " EVM Result = " << dataEvm << std::endl;

     localTMResult |= DLOG.Value(UTL_VOID, power, -80.0, 20.0);
    if(localTMResult.AnyEqual(TM_FAIL))
        std::cout << MeasureLabel << " Power Result = " << power << std::endl;

    localTMResult |= (getError.AnyEqual(false)) ? TM_FAIL : TM_PASS;
    if(localTMResult.AnyEqual(TM_FAIL))
        std::cout << MeasureLabel << " Getting Settings" << std::endl;

    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }


    meas.EnableSpectrumOptimization(true);
    meas.Prepare();    
    meas.StartMeasurement();
    meas.StartProcessing();

    FloatM1D    constArryOpt = meas.GetConstellation(MeasurePin);
    FloatM      constArryOptSize = constArryOpt.GetSize();
    FloatM1D    measTdOpt = meas.GetMeasuredTimeDomain(MeasurePin);
    FloatM      measOptDotProduct = VSA.Math.DotProduct(measTdOpt, measTdOpt);
    FloatM      measTdOptSize = measTdOpt.GetSize();
    
    FloatM expectedMeasTdOptSize       = 122880;
    FloatM expectedMeasOptDotProduct   = 2533;
    IntM   expectedConstOptSize        = 122880;  // sampleRate 61.44Mhz instead of 122.88MHz due to enabling Spec Optimization => 2*61440 = 122 880 expected samples
    
    localTMResult |= DLOG.Value(UTL_VOID, measOptDotProduct, expectedMeasOptDotProduct-2*delta1Int, expectedMeasOptDotProduct+2*delta1Int);
    if(localTMResult.AnyEqual(TM_FAIL))
    { 
        std::cout << MeasureLabel << " Meas Opt Dot Product expected = " << expectedMeasOptDotProduct << " resulted: "<< measOptDotProduct << std::endl;
    }
    
    localTMResult |= DLOG.Value(UTL_VOID, measTdOptSize, expectedMeasTdOptSize-delta0p1Float, expectedMeasTdOptSize+delta0p1Float);
    if(localTMResult.AnyEqual(TM_FAIL))
    { 
        std::cout << MeasureLabel << " Meas Opt Size expected = " << expectedMeasTdOptSize << " resulted: "<< measTdOptSize << std::endl;
    }
    
    localTMResult |= DLOG.Value(UTL_VOID, constArryOptSize, expectedConstOptSize-delta0p1Float, expectedConstOptSize+delta0p1Float);
    if(localTMResult.AnyEqual(TM_FAIL))
    { 
        std::cout << MeasureLabel << " Const Opt Size expected = " << expectedConstOptSize << " resulted: "<< constArryOptSize << std::endl;
    }
    
    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    meas.Cleanup();

    return localTMResult;
}


TMResultM UTRf_LteMeasurement_NEGATIVE()
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    StringS waveName("LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT");
    StringS path = "./waveforms/" + waveName + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    /* Tests:

        No power data to read
        No calc with this setup name (evm)
        No Pins set
        No calculations enabled
        0 period/no waveform data set
        negative time gate settings
        invalid aclr band enabled
    */
    {
        LteRFMeasurement meas("UTRf_LteMeasurement_NEGATIVE_1");
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(-10);
        //meas.EnablePowerResult(true);

        meas.GetEnvelopePower(MeasurePin);
        meas.GetRmsEvmPercent(MeasurePin);

        // No Pins set, no measurements enabled
        meas.Prepare();

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.EnableEVMResult(true);

        // no waveform info (error is 0 period)
        meas.Prepare();
        meas.SignalDescribeFromWaveform(wave);

        meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);

        // no negative time gate settings
        meas.DemodSetTimeGate(-10e3, wave.GetPeriod()[*ActiveSites.Begin()]);

        meas.Prepare();

        // utra 2 not valid for 1.4 MHz
        meas.EnableAclrEUTRAResult(true);
        meas.EnableAclrUTRA1Result(true);
        meas.EnableAclrUTRA2Result(true);

        meas.Prepare();
        meas.EnableAclrUTRA2Result(false);
        
        meas.ACLRSetTimeGate(-10e-3, wave.GetPeriod()[*ActiveSites.Begin()]);
        

        meas.PowerSetTimeGate(-10e-3, wave.GetPeriod()[*ActiveSites.Begin()]);

        meas.Prepare();
        // no need to continue past here

    }

    /* Tests:
        start measurement before prepare
    */
    {
        LteRFMeasurement meas("UTRf_LteMeasurement_NEGATIVE_2");

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(-10);
        meas.EnableEVMResult(true);

        meas.SignalDescribeFromWaveform(wave);

        meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);

        // utra 2 not valid for 1.4 MHz
        meas.EnableAclrEUTRAResult(true);
        meas.EnableAclrUTRA1Result(true);

        meas.StartMeasurement();
    }

    /* Tests:
        start processing before start measurement
    */
    {
        LteRFMeasurement meas("UTRf_LteMeasurement_NEGATIVE_3");

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(-10);
        meas.EnableEVMResult(true);

        meas.SignalDescribeFromWaveform(wave);

        meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);

        // utra 2 not valid for 1.4 MHz
        meas.EnableAclrEUTRAResult(true);
        meas.EnableAclrUTRA1Result(true);

        meas.Prepare();
        meas.StartProcessing();
    }


    return localTMResult;
}

TMResultM UTRf_LteMeasurementHarmonic(StringS MeasureLabel)
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 2e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //===================================================Power=============================
    PinM    MeasurePin      = "RfMeasure";
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    StringS waveName("LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT");
    StringS path = "./waveforms/" + waveName + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    HarmonicRFMeasurement meas(MeasureLabel);

    meas.SetPins(MeasurePin);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(-10);
    meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, false);
    meas.SetDynamicRangeEnhancement(1);
    meas.SetDataTimeout(timeoutRfMeasure);
    meas.EnablePowerResult(true);
    
    //meas.SignalSetPeriod(wave.GetPeriod()[*ActiveSites.Begin()]);

     meas.SignalDescribeFromWaveform(wave);

    meas.SetHarmonicNum(3);
    meas.EnablePowerResult(true);

    meas.Prepare();
    meas.StartMeasurement();

    meas.StartProcessing();

    FloatM power;
    power = meas.GetEnvelopePower(MeasurePin);

    power = meas.GetSpectrumPower(MeasurePin);

    localTMResult |= DLOG.Value(UTL_VOID, power, -100.0, 20.0);
    if(localTMResult.AnyEqual(TM_FAIL)) std::cout << MeasureLabel << " Power Result = " << power << std::endl;

    std::cerr << meas << std::endl; // excercise ostream but sends to null
    meas.Display();
    meas.PlotResults(MeasurePin);

    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    return localTMResult;
}

TMResultM UTRf_LteMeasurementHarmonic_Manual(StringS MeasureLabel)
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 2e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    StringS waveName("LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT");
    StringS path = "./waveforms/" + waveName + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    HarmonicRFMeasurement meas(MeasureLabel);

    meas.SetPins(MeasurePin);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(-10);
    meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, false);
    meas.SetDynamicRangeEnhancement(1);
    meas.SetDataTimeout(timeoutRfMeasure);

    meas.SignalSetPeriod(wave.GetPeriod()[*ActiveSites.Begin()]);

    meas.SignalDescribeFromType(RfModulation::InfoType::LTE, wave.GetBandwidth(), wave.GetCentroid());

    meas.SetHarmonicNum(3);
    meas.EnablePowerResult(true);

    meas.Prepare();
    meas.StartMeasurement();

    meas.StartProcessing();

    FloatM power;
    power = meas.GetEnvelopePower(MeasurePin);

    localTMResult |= DLOG.Value(UTL_VOID, power, -100.0, 20.0);
    if(localTMResult.AnyEqual(TM_FAIL)) std::cout << MeasureLabel << " Power Result = " << power << std::endl;

    std::cerr << meas << std::endl; // excercise ostream but sends to null
    meas.Display();
    meas.PlotResults(MeasurePin);

    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    return localTMResult;
}

void UTRf_RFSource_CW()
{
    PinM Source("RfSource");
    FloatS level(-10);
    FloatS frequency(1e9);
    
    RFSource source("source_cw");
    source.SetPins(Source);
    source.SetSplitMode(true);
    source.SetLevel(level);
    source.SetFrequency(frequency);
    source.SetRangingMode(RF_PERFORMANCE_HIGH_LINEARITY);
    source.Prepare();

    source.SetLevel(level);
    source.SetFrequency(frequency);
    source.UpdateRF();

    source.SetLevel(-15);
    source.SetFrequency(2e9);
    source.UpdateRF();

    source.SetLevel(-20, -15);
    source.SetFrequency(3e9);
    source.UpdateRF();

    source.SetLevel(-25);
    source.SetFrequency(4e9);
    source.UpdateRF();

    source.Cleanup();

}

void UTRf_RFSource_MOD()
{

    StringS waveName("LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT");
    StringS path = "./waveforms/" + waveName + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    PinM Source("RfSource");
    FloatS level(-10);
    FloatS frequency(1e9);
    
    RFSource source("source_mod");
    source.SetPins(Source);
    source.SetSplitMode(true);
    source.SetWaveform(Source, wave);
    source.SetSourceMode(RfSourceMode::MODULATED);
    source.SetLevel(level);
    source.SetFrequency(frequency);
    source.Prepare();
    
    source.StartBasebandSource();

    source.SetLevel(-15);
    source.SetFrequency(2e9);
    source.UpdateRF();

    source.SetLevel(-20);
    source.SetFrequency(3e9);
    source.UpdateRF();

    source.SetLevel(-25);
    source.SetFrequency(4e9);
    source.UpdateRF();

    source.StopBasebandSource();
    source.Cleanup(false, true);
}

TMResultM UTRf_RFSource_MULTI()
{
    StringS waveName("LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT");
    StringS path = "./waveforms/" + waveName + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    PinM Source("RfSource");
    FloatS level(-10);
    FloatS frequency(1e9);
    
    RFSource source("source_multi");
    source.SetPins(Source);
    source.SetSplitMode(true);
    source.SetWaveform(Source, wave);
    source.SetLoops(1);
    source.SetSourceMode(RfSourceMode::MODULATED);
    source.SetLevel(level);
    source.SetFrequency(frequency);
    source.Prepare();
    
    source.StartBasebandSource();

    source.SetLevel(-15);
    source.SetFrequency(2e9);
    source.UpdateRF();

    source.SetLevel(-20);
    source.SetFrequency(3e9);
    source.UpdateRF();

    source.SetLevel(-25);
    source.SetFrequency(4e9);
    source.UpdateRF();

    source.StopBasebandSource();

    source.SetSourceMode(RfSourceMode::CW);
    source.Prepare();
    source.SetLevel(-30);
    source.SetFrequency(5e9);
    source.UpdateRF();

    source.SetSourceMode(RfSourceMode::MODULATED);
    source.Prepare();


    BoolM getTest = true;
    getTest &= (source.GetBasebandSource() == SYSTEM_AWG);
    getTest &= (source.GetFrequency() == 5e9);
    getTest &= (source.GetLevel() == -30);
    getTest &= (source.GetNumLoops() == 1);
    getTest &= (source.GetPins() == Source);
    getTest &= (source.GetSourceMode() == RfSourceMode::MODULATED);
    getTest &= (source.GetSourceTriggerMode() == SourceTriggerMode::TRIGGER_SOFTWARE);
    getTest &= (source.GetSplitModeEnabled() == true); 
    getTest &=  (source.GetWaveformName(Source) == waveName);


    std::cerr << source << std::endl; //send to null so we don't pollute ut output

    TMResultM localTMResult = (getTest.AnyEqual(false)) ? TM_FAIL : TM_PASS;
    if(localTMResult.AnyEqual(TM_FAIL)) std::cout << "RFSource Multi Getting Settings" << std::endl;

    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << source << std::endl;
    }
    
    return localTMResult;
}

void UTRf_RFSource_TRIG()
{

    StringS waveName("LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT");
    StringS path = "./waveforms/" + waveName + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    PinM Source("RfSource");
    FloatS level(-10);
    FloatS frequency(1e9);
    
    RFSource source("source_mod");

    source.Initialize();
    source.SetPins(Source);
    source.SetSplitMode(true);
    source.SetWaveform(Source, wave);
    source.SetSourceMode(RfSourceMode::MODULATED);
    source.SetBasebandSource(SYSTEM_AWG);
    source.SetTriggerMode(SourceTriggerMode::TRIGGER_BUS);
    source.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_RISING);
    source.SetLevel(level);
    source.SetFrequency(frequency);
    source.EnableIQCal(true);
    source.Prepare(true);
    
    source.StartBasebandSource();

    source.SetLevel(-15);
    source.SetFrequency(2e9);
    source.UpdateRF();

    source.SetLevel(-20);
    source.SetFrequency(3e9);
    source.UpdateRF();

    source.SetLevel(-25);
    source.SetFrequency(4e9);
    source.UpdateRF();

    source.StopBasebandSource();
    source.Cleanup(false, true);
}

// Testing the NR5G RfMessurement demodulator and class by using internal simulated data (created from the waveform) for 4 ports. 
TMResultM UTRf_Nr5gMeasurement(StringS MeasureLabel)
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

//    StringS waveName("nr5g_cpofdm_256qam_fr1_80MHz_30kHz_S1_rb217_rboff0_filt-wide_fs245.76MHz_ref245.76MHz");
    StringS waveName("nr5g_cpofdm_64qam_fr1_20MHz_15kHz_S1_rb25_rboff81_filt-off_fs76.8MHz_ref19.2MHz");
//    StringS waveName("nr5g_cpofdm_256qam_fr1_50MHz_30kHz_S1-2_rb133_rboff0_filt-wide_fs122.88MHz_ref61.44MHz");
    StringS path = "./waveforms/" + waveName + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    Nr5gRFMeasurement meas(MeasureLabel);

    meas.SetPins(MeasurePin);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(-10);
    meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, false);
    meas.SetDynamicRangeEnhancement(1);
    meas.SetDataTimeout(timeoutRfMeasure);
    
    meas.SignalDescribeFromWaveform(wave);
    meas.SignalLoadReferenceData(wave);
    
    meas.DemodSetSyncMode(NR5G_SYNC_MODE::NR5G_FREE_RUN);
    meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);
    meas.DemodSetDcOffsetCorrection(NR5G_DC_CORRECTION::DC_CORRECTION_ON);
    
    meas.EnableEVMResult(true);
    meas.DemodSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
    meas.EnableConstellationResult(true);
    meas.EnableTimeDomainResult(true);
    meas.EnableAclrNrResult(true);
    meas.EnableAclrUTRA1Result(true);
    meas.EnableAclrUTRA2Result(true);
    meas.ACLRSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
    
    meas.EnableOverrangeResult(true);
    meas.EnablePowerResult(true);
    meas.PowerSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);

    //UTRf_Nr5gMeasurement    //getters
    BoolM getError = (meas.GetCenterFrequency() == frequency);
    getError &= (meas.GetPins() == MeasurePin);
    getError &= (meas.GetCalibrationMode() == RF_DATA_CALIBRATED);
    getError &= (meas.GetIFEqualizationEnabled() == false);
    getError &= (meas.GetRefLevel() == -10);
    getError &= (meas.GetPerformanceMode() == RF_PERFORMANCE_HIGH_SNR);
    getError &= (meas.GetDynamicRangeEnhancement() == 1);
    getError &= (meas.GetSignalPeriod() == wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetTriggerMode() == MeasureTriggerMode::TRIGGER_SOFTWARE);
    getError &= (meas.GetPowerGateStart() == 0.0);
    getError &= (meas.GetPowerGateDuration() ==  wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetPowerEnabled() == true);
    getError &= (meas.GetOverrangeEnabled() == true);
    getError &= (meas.GetConstellationResultEnabled() == true);
    getError &= (meas.GetTimeDomainResultEnabled() == true);

    RfModulation::Nr5gWaveformInfo waveInfo(wave);
    getError &= (meas.GetSignalChannelBandwidth()   == waveInfo.GetChannelBandwidth() );
    getError &= (meas.GetSignalDmrsAddPos()         == waveInfo.GetDmrsAddPosition() );
    getError &= (meas.GetSignalDmrsConfiguration()  == waveInfo.GetDmrsConfiguration() );
    getError &= (meas.GetSignalDmrsDuration()       == waveInfo.GetDmrsDuration() );
    getError &= (meas.GetSignalDmrsPosition()       == waveInfo.GetDmrsPosition() );
    getError &= (meas.GetSignalFrequencyRange()     == waveInfo.GetFrequencyRange() );
    getError &= (meas.GetSignalNumerology()         == waveInfo.GetNumerology() );
    getError &= (meas.GetSignalPuschMappingType()   == waveInfo.GetPuschType() );
    getError &= (meas.GetSignalTransformPrecoding() == ( waveInfo.GetTransformPrecoding() == true ? (NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_ON) : (NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_OFF) ) );    // compares an ENUM with a bool
    
    getError &= (meas.GetAclrNrEnabled()    == true );
    getError &= (meas.GetAclrUTRA1Enabled() == true );
    getError &= (meas.GetAclrUTRA2Enabled() == true );
    getError &= (meas.GetACLRGateStart()    == 0.0);
    getError &= (meas.GetACLRGateDuration() == wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetDemodEnabled()     == true);


    localTMResult |= (getError.AnyEqual(false)) ? TM_FAIL : TM_PASS;
    
    if(localTMResult.AnyEqual(TM_FAIL)) 
        std::cout << MeasureLabel << " Getting Settings failure" << std::endl;

    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    meas.Prepare();
    meas.StartMeasurement();

//    meas.Print();
    meas.StartProcessing();

    FloatM nrUtra1ResU, nrUtra1ResD;
    FloatM nrUtra2ResU, nrUtra2ResD;
    meas.GetAclrCenterChannelPower(MeasurePin);
    nrUtra1ResU = meas.GetAclrResult(MeasurePin, NR5G_ACLR_UTRA_1, UPPER_CHANNEL);
    nrUtra1ResD = meas.GetAclrResult(MeasurePin, NR5G_ACLR_UTRA_1, LOWER_CHANNEL);
    nrUtra2ResU = meas.GetAclrResult(MeasurePin, NR5G_ACLR_UTRA_2, UPPER_CHANNEL);
    nrUtra2ResD = meas.GetAclrResult(MeasurePin, NR5G_ACLR_UTRA_2, LOWER_CHANNEL);
    FloatM nrAclrResU, nrAclrResD;
    nrAclrResU = meas.GetAclrResult(MeasurePin, NR5G_ACLR_EUTRA, UPPER_CHANNEL);
    nrAclrResD = meas.GetAclrResult(MeasurePin, NR5G_ACLR_EUTRA, LOWER_CHANNEL);
    
//    std::cout<< " nrAclrResU  : " << nrAclrResU << std::endl;
//    std::cout<< " nrAclrResD  : " << nrAclrResD << std::endl;
//    std::cout<< " nrUtra1ResU : " << nrUtra1ResU << std::endl;
//    std::cout<< " nrUtra1ResD : " << nrUtra1ResD << std::endl;
//    std::cout<< " nrUtra2ResU : " << nrUtra2ResU << std::endl;
//    std::cout<< " nrUtra2ResD : " << nrUtra2ResD << std::endl;
       
    
    FloatM  delta0p1Float   = 0.1;
    IntM    delta1Int       = 1;
    FloatM  delta0p01Float  = 0.01;

    FloatM resultDataEvm, resultRmsEvmPrc, resultRmsEvmDb;
    resultRmsEvmDb      = meas.GetRmsEvmDb(MeasurePin);
    resultRmsEvmPrc     = meas.GetRmsEvmPercent(MeasurePin);
    resultDataEvm       = meas.GetDataEvm(MeasurePin);
    FloatM resultIqOffset;          
    resultIqOffset = meas.GetIQOffset(MeasurePin);
//    std::cout<< "IqOffset: "<< meas.GetIQOffset(MeasurePin) <<std::endl;
//    std::cout<< "Evm results: "<< resultRmsEvmDb << " "<< resultRmsEvmPrc << " "<< resultDataEvm <<std::endl;
    

    FloatM1D constArry  = meas.GetConstellation(MeasurePin);
    FloatM1D measArry   = meas.GetMeasuredTimeDomain(MeasurePin);
    FloatM resultConstDotProduct    =  VSA.Math.DotProduct(constArry, constArry);
    FloatM resultMeasTimeDotProduct =  VSA.Math.DotProduct(measArry, measArry);
    
//    std::cout<< "DotProduct: const: "<< resultConstDotProduct << " measTime: " << resultMeasTimeDotProduct << std::endl;
    
    // expected results
    const FloatM    expectedResConstDotProduct(4035.3),  expectedResMeasTimeDotProduct(2994);
    const FloatM    expectedResRmsEvmDb(-54.75),   expectedResRmsEvmPrc(0.184), expectedResDataEvm(0.184);
    const FloatM    expectedNrAclrResU(-30.73),    expectedNrAclrResD(-48.06), 
                    expectedNrUtra1ResU(-36.33),   expectedNrUtra1ResD(-55.05), 
                    expectedNrUtra2ResU(-36.94),   expectedNrUtra2ResD(-55.1);
    
    // check on results 
    localTMResult |= DLOG.Value(UTL_VOID, resultConstDotProduct,    expectedResConstDotProduct-delta1Int, expectedResConstDotProduct+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, resultMeasTimeDotProduct, expectedResMeasTimeDotProduct-3*delta1Int, expectedResMeasTimeDotProduct+3*delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, resultDataEvm,            expectedResDataEvm-delta0p1Float, expectedResDataEvm+delta0p1Float);
    localTMResult |= DLOG.Value(UTL_VOID, resultRmsEvmPrc,          expectedResRmsEvmPrc-delta0p1Float, expectedResRmsEvmPrc+delta0p1Float);
    localTMResult |= DLOG.Value(UTL_VOID, resultRmsEvmDb,           expectedResRmsEvmDb-delta1Int, expectedResRmsEvmDb+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrAclrResU,               expectedNrAclrResU-delta1Int, expectedNrAclrResU+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrAclrResD,               expectedNrAclrResD-delta1Int, expectedNrAclrResD+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrUtra1ResU,              expectedNrUtra1ResU-delta1Int, expectedNrUtra1ResU+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrUtra1ResD,              expectedNrUtra1ResD-delta1Int, expectedNrUtra1ResD+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrUtra2ResU,              expectedNrUtra2ResU-delta1Int, expectedNrUtra2ResU+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrUtra2ResD,              expectedNrUtra2ResD-delta1Int, expectedNrUtra2ResD+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, resultIqOffset,           -180, 180);
    if (localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << MeasureLabel << " Constellation Dot Product Expected:" << expectedResConstDotProduct       <<" Result = " << resultConstDotProduct << std::endl;
        std::cout << MeasureLabel << " TimeMeasureDomain Dot Product Expected:"<< expectedResMeasTimeDotProduct <<" Result = " << resultMeasTimeDotProduct << std::endl;
        std::cout << MeasureLabel << " EVM data Expected:"                  << expectedResDataEvm               <<" Result = " << resultDataEvm << std::endl;
        std::cout << MeasureLabel << " RMS EVM dB Expected:"                << expectedResRmsEvmDb              <<" Result = " << resultRmsEvmDb << std::endl;
        std::cout << MeasureLabel << " RMS EVM percent Expected:"           << expectedResRmsEvmPrc             <<" Result = " << resultRmsEvmPrc << std::endl;
        std::cout << MeasureLabel << " ACLR NR U Expected:"                 << expectedNrAclrResU               <<" Result = " << nrAclrResU << std::endl;
        std::cout << MeasureLabel << " ACLR NR D Expected:"                 << expectedNrAclrResD               <<" Result = " << nrAclrResD << std::endl;
        std::cout << MeasureLabel << " ACLR UTRA1 U Expected:"              << expectedNrUtra1ResU              <<" Result = " << nrUtra1ResU << std::endl;
        std::cout << MeasureLabel << " ACLR UTRA1 D Expected:"              << expectedNrUtra1ResD              <<" Result = " << nrUtra1ResD << std::endl;
        std::cout << MeasureLabel << " ACLR UTRA2 U Expected:"              << expectedNrUtra2ResU              <<" Result = " << nrUtra2ResU << std::endl;
        std::cout << MeasureLabel << " ACLR UTRA2 D Expected:"              << expectedNrUtra2ResD              <<" Result = " << nrUtra2ResD << std::endl;
    }

    
    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    
    return localTMResult;
    
}

// manual setup of the signal settings (Not using SignalDescribeFromWaveform )
TMResultM UTRf_Nr5gMeasurementManual(StringS MeasureLabel)
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

//    StringS waveName("nr5g_cpofdm_256qam_fr1_80MHz_30kHz_S1_rb217_rboff0_filt-wide_fs245.76MHz_ref245.76MHz");
    StringS waveName("nr5g_cpofdm_64qam_fr1_20MHz_15kHz_S1_rb25_rboff81_filt-off_fs76.8MHz_ref19.2MHz");
//    StringS waveName("nr5g_cpofdm_256qam_fr1_50MHz_30kHz_S1-2_rb133_rboff0_filt-wide_fs122.88MHz_ref61.44MHz");
    StringS path = "./waveforms/" + waveName + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    RfModulation::Nr5gWaveformInfo waveInfo(wave);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    Nr5gRFMeasurement meas(MeasureLabel);

    meas.SetPins(MeasurePin);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(-10);
    meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, false);
    meas.SetDynamicRangeEnhancement(1);
    meas.SetDataTimeout(timeoutRfMeasure);
    

//    meas.SignalDescribeFromWaveform(wave);
    meas.SignalSetChannelBandwidth(NR5G_BW_20MHZ);
    meas.SignalSetDmrsAddPos(waveInfo.GetDmrsAddPosition());
    meas.SignalSetDmrsConfiguration(waveInfo.GetDmrsConfiguration());
    meas.SignalSetDmrsDuration(waveInfo.GetDmrsDuration());
    meas.SignalSetDmrsPosition(waveInfo.GetDmrsPosition());
    meas.SignalSetFrequencyRange(waveInfo.GetFrequencyRange());
    meas.SignalSetNumerology(waveInfo.GetNumerology());
    meas.SignalSetPeriod(wave.GetPeriod()[SITE_1]);
    meas.SignalSetPuschMappingType(waveInfo.GetPuschType());
    meas.SignalSetTransformPrecoding( waveInfo.GetTransformPrecoding() == true ? (NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_ON) : (NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_OFF) );
    meas.SignalLoadReferenceData(wave);
    
    meas.DemodSetSyncMode(NR5G_SYNC_MODE::NR5G_FREE_RUN);
    meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);
    meas.DemodSetDcOffsetCorrection(NR5G_DC_CORRECTION::DC_CORRECTION_ON);
    
    meas.EnableEVMResult(true);
    meas.DemodSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
    meas.EnableConstellationResult(true);
    meas.EnableTimeDomainResult(true);
    meas.EnableAclrNrResult(true);
    meas.EnableAclrUTRA1Result(true);
    meas.EnableAclrUTRA2Result(true);
    meas.ACLRSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
    
    meas.EnableOverrangeResult(true);
    meas.EnablePowerResult(true);
    meas.PowerSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);

    //UTRf_Nr5gMeasurement    //getters
    BoolM getError = (meas.GetCenterFrequency() == frequency);
    getError &= (meas.GetPins() == MeasurePin);
    getError &= (meas.GetCalibrationMode() == RF_DATA_CALIBRATED);
    getError &= (meas.GetIFEqualizationEnabled() == false);
    getError &= (meas.GetRefLevel() == -10);
    getError &= (meas.GetPerformanceMode() == RF_PERFORMANCE_HIGH_SNR);
    getError &= (meas.GetDynamicRangeEnhancement() == 1);
    getError &= (meas.GetSignalPeriod() == wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetTriggerMode() == MeasureTriggerMode::TRIGGER_SOFTWARE);
    getError &= (meas.GetPowerGateStart() == 0.0);
    getError &= (meas.GetPowerGateDuration() ==  wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetPowerEnabled() == true);
    getError &= (meas.GetOverrangeEnabled() == true);
    getError &= (meas.GetConstellationResultEnabled() == true);
    getError &= (meas.GetTimeDomainResultEnabled() == true);

    
    getError &= (meas.GetSignalChannelBandwidth()   == waveInfo.GetChannelBandwidth() );
    getError &= (meas.GetSignalDmrsAddPos()         == waveInfo.GetDmrsAddPosition() );
    getError &= (meas.GetSignalDmrsConfiguration()  == waveInfo.GetDmrsConfiguration() );
    getError &= (meas.GetSignalDmrsDuration()       == waveInfo.GetDmrsDuration() );
    getError &= (meas.GetSignalDmrsPosition()       == waveInfo.GetDmrsPosition() );
    getError &= (meas.GetSignalFrequencyRange()     == waveInfo.GetFrequencyRange() );
    getError &= (meas.GetSignalNumerology()         == waveInfo.GetNumerology() );
    getError &= (meas.GetSignalPuschMappingType()   == waveInfo.GetPuschType() );
    getError &= (meas.GetSignalTransformPrecoding() == ( waveInfo.GetTransformPrecoding() == true ? (NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_ON) : (NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_OFF) ) );    // compares an ENUM with a bool
    
    getError &= (meas.GetAclrNrEnabled()    == true );
    getError &= (meas.GetAclrUTRA1Enabled() == true );
    getError &= (meas.GetAclrUTRA2Enabled() == true );
    getError &= (meas.GetACLRGateStart()    == 0.0);
    getError &= (meas.GetACLRGateDuration() == wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetDemodEnabled()     == true);


    localTMResult |= (getError.AnyEqual(false)) ? TM_FAIL : TM_PASS;
    
    if(localTMResult.AnyEqual(TM_FAIL)) 
        std::cout << MeasureLabel << " Getting Settings failure" << std::endl;

    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    meas.Prepare();
    meas.StartMeasurement();

//    meas.Print();
    meas.StartProcessing();

    FloatM nrUtra1ResU, nrUtra1ResD;
    FloatM nrUtra2ResU, nrUtra2ResD;
    meas.GetAclrCenterChannelPower(MeasurePin);
    nrUtra1ResU = meas.GetAclrAbsResult(MeasurePin, NR5G_ACLR_UTRA_1, UPPER_CHANNEL);
    nrUtra1ResD = meas.GetAclrAbsResult(MeasurePin, NR5G_ACLR_UTRA_1, LOWER_CHANNEL);
    nrUtra2ResU = meas.GetAclrAbsResult(MeasurePin, NR5G_ACLR_UTRA_2, UPPER_CHANNEL);
    nrUtra2ResD = meas.GetAclrAbsResult(MeasurePin, NR5G_ACLR_UTRA_2, LOWER_CHANNEL);
    FloatM nrAclrResU, nrAclrResD;
    nrAclrResU = meas.GetAclrResult(MeasurePin, NR5G_ACLR_EUTRA, UPPER_CHANNEL);
    nrAclrResD = meas.GetAclrResult(MeasurePin, NR5G_ACLR_EUTRA, LOWER_CHANNEL);

    FloatM  delta0p1Float   = 0.1;
    IntM    delta1Int       = 1;
    FloatM  delta0p01Float  = 0.01;

    FloatM resultDataEvm, resultRmsEvmPrc, resultRmsEvmDb, resultDmrsEvm;
    resultRmsEvmDb      = meas.GetRmsEvmDb(MeasurePin);
    resultRmsEvmPrc     = meas.GetRmsEvmPercent(MeasurePin);
    resultDataEvm       = meas.GetDataEvm(MeasurePin);
    resultDmrsEvm       = meas.GetDmrsEvm(MeasurePin);
    FloatM resultIqOffset;          
    resultIqOffset = meas.GetIQOffset(MeasurePin);
//    std::cout<< "IqOffset: "<< meas.GetIQOffset(MeasurePin) <<std::endl;
//    std::cout<< "Evm results: "<< resultRmsEvmDb << " "<< resultRmsEvmPrc << " "<< resultDataEvm <<std::endl;
    meas.GetExecutionTime(MeasurePin);

    FloatM1D constArry  = meas.GetConstellation(MeasurePin);
    FloatM1D measArry   = meas.GetMeasuredTimeDomain(MeasurePin);
    FloatM resultConstDotProduct    =  VSA.Math.DotProduct(constArry, constArry);
    FloatM resultMeasTimeDotProduct =  VSA.Math.DotProduct(measArry, measArry);
    
//    std::cout<< "DotProduct: const: "<< resultConstDotProduct << " measTime: " << resultMeasTimeDotProduct << std::endl;
    
    // expected results
    const FloatM    expectedResConstDotProduct(4035.3),  expectedResMeasTimeDotProduct(2994),
                    expectedResDmrsEvm(0.18);
    const FloatM    expectedResRmsEvmDb(-54.75),   expectedResRmsEvmPrc(0.184), expectedResDataEvm(0.184);
    const FloatM    expectedNrAclrResU(-30.73),    expectedNrAclrResD(-48.06), 
                    expectedNrUtra1ResU(-42.4),   expectedNrUtra1ResD(-61.1), 
                    expectedNrUtra2ResU(-43.05),   expectedNrUtra2ResD(-61.1);
    
    // check on results 
    localTMResult |= DLOG.Value(UTL_VOID, resultConstDotProduct,    expectedResConstDotProduct-delta1Int, expectedResConstDotProduct+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, resultMeasTimeDotProduct, expectedResMeasTimeDotProduct-3*delta1Int, expectedResMeasTimeDotProduct+3*delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, resultDataEvm,            expectedResDataEvm-delta0p1Float, expectedResDataEvm+delta0p1Float);
    localTMResult |= DLOG.Value(UTL_VOID, resultRmsEvmPrc,          expectedResRmsEvmPrc-delta0p1Float, expectedResRmsEvmPrc+delta0p1Float);
    localTMResult |= DLOG.Value(UTL_VOID, resultRmsEvmDb,           expectedResRmsEvmDb-delta1Int, expectedResRmsEvmDb+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, resultDmrsEvm,            expectedResDmrsEvm-5*delta0p1Float, expectedResDmrsEvm+5*delta0p1Float);
    localTMResult |= DLOG.Value(UTL_VOID, nrAclrResU,               expectedNrAclrResU-delta1Int, expectedNrAclrResU+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrAclrResD,               expectedNrAclrResD-delta1Int, expectedNrAclrResD+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrUtra1ResU,              expectedNrUtra1ResU-delta1Int, expectedNrUtra1ResU+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrUtra1ResD,              expectedNrUtra1ResD-delta1Int, expectedNrUtra1ResD+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrUtra2ResU,              expectedNrUtra2ResU-delta1Int, expectedNrUtra2ResU+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrUtra2ResD,              expectedNrUtra2ResD-2*delta1Int, expectedNrUtra2ResD+2*delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, resultIqOffset,           -180, 180);
    if (localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << MeasureLabel << " Constellation Dot Product Expected:" << expectedResConstDotProduct       <<" Result = " << resultConstDotProduct << std::endl;
        std::cout << MeasureLabel << " TimeMeasureDomain Dot Product Expected:"<< expectedResMeasTimeDotProduct <<" Result = " << resultMeasTimeDotProduct << std::endl;
        std::cout << MeasureLabel << " EVM data Expected:"                  << expectedResDataEvm               <<" Result = " << resultDataEvm << std::endl;
        std::cout << MeasureLabel << " RMS EVM dB Expected:"                << expectedResRmsEvmDb              <<" Result = " << resultRmsEvmDb << std::endl;
        std::cout << MeasureLabel << " RMS EVM percent Expected:"           << expectedResRmsEvmPrc             <<" Result = " << resultRmsEvmPrc << std::endl;
        std::cout << MeasureLabel << " DMRS EVM Expected:"                  << expectedResDmrsEvm               <<" Result = " << resultDmrsEvm << std::endl;
        std::cout << MeasureLabel << " ACLR NR U Expected:"                 << expectedNrAclrResU               <<" Result = " << nrAclrResU << std::endl;
        std::cout << MeasureLabel << " ACLR NR D Expected:"                 << expectedNrAclrResD               <<" Result = " << nrAclrResD << std::endl;
        std::cout << MeasureLabel << " ACLR ABS UTRA1 U Expected:"          << expectedNrUtra1ResU              <<" Result = " << nrUtra1ResU << std::endl;
        std::cout << MeasureLabel << " ACLR ABS UTRA1 D Expected:"          << expectedNrUtra1ResD              <<" Result = " << nrUtra1ResD << std::endl;
        std::cout << MeasureLabel << " ACLR ABS UTRA2 U Expected:"          << expectedNrUtra2ResU              <<" Result = " << nrUtra2ResU << std::endl;
        std::cout << MeasureLabel << " ACLR ABS UTRA2 D Expected:"          << expectedNrUtra2ResD              <<" Result = " << nrUtra2ResD << std::endl;
    }

    
    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    
    return localTMResult;
    
}


TMResultM UTRf_Nr5gMeasurement_NEGATIVE()
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    StringS waveName("nr5g_cpofdm_64qam_fr1_20MHz_15kHz_S1_rb25_rboff81_filt-off_fs76.8MHz_ref19.2MHz");
    StringS path = "./waveforms/" + waveName + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    /*
    * Negative NR5G test: 
    * measurement is not enabled 
    * capture period is not 0 
    *
    *
    */

    {
        Nr5gRFMeasurement meas("UTRf_Nr5gMeasurement_NEGATIVE_1");
    
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(-10);
//    meas.EnableEVMResult(true);
        meas.GetRmsEvmPercent(MeasurePin);      // should error out no measure enabled . . . 
        // no measurements enabled
        meas.Prepare();


        
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(-10);
        meas.EnableEVMResult(true);
        meas.GetRmsEvmPercent(MeasurePin);
        // no pins set, waveform has not been set (error is 0 period)
        meas.Prepare();
    
        meas.SetPins(MeasurePin);
        meas.SignalDescribeFromWaveform(wave);
        meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);
        // no negative time gate settings
        meas.DemodSetTimeGate(-10e3, wave.GetPeriod()[*ActiveSites.Begin()]);
        meas.Prepare();
    }
    
    /* Tests:
        start processing before start measurement
    */
    {
        Nr5gRFMeasurement meas("UTRf_Nr5gMeasurement_NEGATIVE_2");

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(-10);
        meas.EnableEVMResult(true);
        meas.SignalDescribeFromWaveform(wave);
        meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);
        meas.Prepare();
        meas.StartProcessing();     // <-- This should error out. The Calc has not been started ! ! ! 
    }

    return localTMResult;
}





TMResultM UTRf_Nr5gMeasurementHarmonic_Manual(StringS MeasureLabel)
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 2e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");
    
    StringS waveName("nr5g_cpofdm_64qam_fr1_20MHz_15kHz_S1_rb25_rboff81_filt-off_fs76.8MHz_ref19.2MHz");
    StringS path = "./waveforms/" + waveName + ".urf";
    StringS waveIdString = "nr5g_cpofdm_64qam_fr1_20MHz";

    RfModulation::RfWaveformInfo wave(waveIdString);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    HarmonicRFMeasurement meas(MeasureLabel);

    meas.SetPins(MeasurePin);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(-10);
    meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, false);
    meas.SetDynamicRangeEnhancement(1);
    meas.SetDataTimeout(timeoutRfMeasure);
    
    meas.SignalSetPeriod(wave.GetPeriod()[*ActiveSites.Begin()]);

    meas.SignalDescribeFromType(RfModulation::InfoType::NR5G, wave.GetBandwidth(), wave.GetCentroid());

    meas.SetHarmonicNum(3);
    meas.EnablePowerResult(true);

    meas.Prepare();
    meas.StartMeasurement();

    meas.StartProcessing();

    FloatM power;
    power = meas.GetSpectrumPower(MeasurePin);

    localTMResult |= DLOG.Value(UTL_VOID, power, 11.0, 14.0);
    if(localTMResult.AnyEqual(TM_FAIL)) std::cout << MeasureLabel << " Power Result = " << power << std::endl;

    std::cerr << meas << std::endl; // excercise ostream but sends to null
    meas.Display();
    meas.PlotResults(MeasurePin);

    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    return localTMResult;
}

TMResultM UTRf_Nr5gMeasurementHarmonic(StringS MeasureLabel)
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 2e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    StringS waveName("nr5g_cpofdm_64qam_fr1_20MHz_15kHz_S1_rb25_rboff81_filt-off_fs76.8MHz_ref19.2MHz");
    StringS path = "./waveforms/" + waveName + ".urf";
    StringS waveIdString = "nr5g_cpofdm_64qam_fr1_20MHz";

    RfModulation::RfWaveformInfo wave(waveIdString);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    HarmonicRFMeasurement meas(MeasureLabel);

    meas.SetPins(MeasurePin);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(-10);
    meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, false);
    meas.SetDynamicRangeEnhancement(1);
    meas.SetDataTimeout(timeoutRfMeasure);
    

    meas.SignalDescribeFromWaveform(wave);

    meas.SetHarmonicNum(3);
    meas.EnablePowerResult(true);

    meas.Prepare();
    meas.StartMeasurement();

    meas.StartProcessing();

    FloatM power;
    power = meas.GetSpectrumPower(MeasurePin);

    localTMResult |= DLOG.Value(UTL_VOID, power, 11.0, 14.0);
    if(localTMResult.AnyEqual(TM_FAIL)) std::cout << MeasureLabel << " Power Result = " << power << std::endl;

    std::cerr << meas << std::endl; // excercise ostream but sends to null
    meas.Display();
    meas.PlotResults(MeasurePin);

    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    return localTMResult;
}

TMResultM UTRf_MeasureGroups(const StringS& TestLabel)
{
    TMResultM localTMResult(TM_PASS);
    std::vector<FloatS> freqs = { 1e9,  2e9,   3e9,   4e9,   5e9,  6e9  };
    std::vector<FloatM> lvls =  { 0.0, -5.0, -10.0, -15.0, -20.0, -30.0 };

    StringS waveName("fdd_1p4MHz_rb6_ecp");
    StringS wavePath("lte-ul_fdd_1.4MHz_cell0_rb6_rboff0_seed1_ecp_filt-wide_fs11.52MHz_ref11.52MHz");
    StringS path = "./waveforms/" + wavePath + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    PinM Source("RfSource");
    FloatS initFreq(*freqs.begin());
    FloatM initLvl(*lvls.begin());
    RFSource src(TestLabel + "grpSrc");
    src.SetPins(Source);
    src.SetFrequency(initFreq);
    src.SetBasebandSource(SYSTEM_AWG);
    src.SetLevel(initLvl);
    src.SetLoops(2);
    src.SetWaveform(Source, wave);
    src.SetSourceMode(RfSourceMode::MODULATED);
    src.SetSplitMode(true);
    src.SetWaveform(Source, wave);


    PinM Measure("RfMeasure");
    std::vector<StringS> msrNames = { "grpMsr_0", "grpMsr_1", "grpMsr_2", "grpMsr_3", "grpMsr_4", "grpMsr_5"};
    
    for(int i = 0; i < msrNames.size(); ++i)
    {
        LteRFMeasurement meas(TestLabel + msrNames[i]);
        meas.SetPins(Measure);
        meas.SetCenterFrequency(freqs[i]);
        FloatM msrRange (lvls[i] + wave.GetPeakToAverage() + 3.0);
        meas.SetReferenceLevel(msrRange[*ActiveSites.Begin()]);
        meas.SetDynamicRangeEnhancement(1);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
        FloatS msrTriggerDelay (0.0us);
        meas.SetSyncBusTrigger("cpuTrig", DSP_TRIGGER_RISING, msrTriggerDelay);
        

        meas.DemodSetTimeGate(0.0, 1e-3);
        
        meas.EnableEVMResult(true);
        meas.EnableOverrangeResult(true);
        meas.EnablePowerResult(true);
        
        meas.SignalDescribeFromWaveform(wave);
    }

    MeasureGroup grp(TestLabel + "grpTest");
    grp.SetSourceSetup(TestLabel + "grpSrc");
    
    for(int i = 0; i < msrNames.size(); ++i)
    {
        grp.AddMeasureSetup(TestLabel + msrNames[i]);
    }

    grp.Prepare();
    grp.StartBaseband();
    
    for(int i = 0; i < grp.GetSize(); ++i)
    {
        grp.SourceUpdateRF(lvls[i], freqs[i]);
        grp.StartMeasurement();
        grp.WaitForCapture();
        grp.GetEnvelopePower(Measure);

        grp.SourceUpdateRF(lvls[i] - 2.0, freqs[i]);
        grp.StartMeasurement();
        grp.WaitForCapture();
        grp.GetEnvelopePower(Measure);

        grp.StartProcessing();
        grp.MoveToNextSetup();
    }

    


    return localTMResult;
}

TMResultM UTRf_MeasureGroupsTrig(const StringS& TestLabel)
{
    TMResultM localTMResult(TM_PASS);
    std::vector<FloatS> freqs = { 1e9,  2e9,   3e9,   4e9,   5e9,  6e9  };
    std::vector<FloatM> lvls =  { 0.0, -5.0, -10.0, -15.0, -20.0, -30.0 };

    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    StringS waveName("fdd_1p4MHz_rb6_ecp");
    StringS wavePath("lte-ul_fdd_1.4MHz_cell0_rb6_rboff0_seed1_ecp_filt-wide_fs11.52MHz_ref11.52MHz");
    StringS path = "./waveforms/" + wavePath + ".urf";

    RfModulation::RfWaveformInfo wave(waveName);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    PinM Source("RfSource");
    FloatS initFreq(*freqs.begin());
    FloatM initLvl(*lvls.begin());
    RFSource src(TestLabel + "grpSrc");
    src.SetPins(Source);
    src.SetFrequency(initFreq);
    src.SetBasebandSource(SYSTEM_AWG);
    src.SetLevel(initLvl);
    src.SetLoops(2);
    src.SetWaveform(Source, wave);
    src.SetTriggerMode(SourceTriggerMode::TRIGGER_BUS);
    src.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_RISING);
    src.SetSourceMode(RfSourceMode::MODULATED);
    src.SetSplitMode(true);
    src.SetWaveform(Source, wave);


    PinM Measure("RfMeasure");
    std::vector<StringS> msrNames = { "grpMsr_0", "grpMsr_1", "grpMsr_2", "grpMsr_3", "grpMsr_4", "grpMsr_5"};
    
    for(int i = 0; i < msrNames.size(); ++i)
    {
        LteRFMeasurement meas(TestLabel + msrNames[i]);
        meas.SetPins(Measure);
        meas.SetCenterFrequency(freqs[i]);
        FloatM msrRange (lvls[i] + wave.GetPeakToAverage() + 3.0);
        meas.SetReferenceLevel(msrRange[*ActiveSites.Begin()]);
        meas.SetDynamicRangeEnhancement(1);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS);
        FloatS msrTriggerDelay (0.0us);
        meas.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, msrTriggerDelay);
        

        meas.DemodSetTimeGate(0.0, 1e-3);
        
        meas.EnableEVMResult(true);
        meas.EnableOverrangeResult(true);
        meas.EnablePowerResult(true);
        
        meas.SignalDescribeFromWaveform(wave);
    }

    MeasureGroup grp(TestLabel + "grpTest");
    grp.SetSourceSetup(TestLabel + "grpSrc");
    
    
    for(int i = 0; i < msrNames.size(); ++i)
    {
        grp.AddMeasureSetup( TestLabel + msrNames[i]);
    }

    grp.Prepare();
    grp.EnableSourceDynamicRangeEnhancement(false);
    grp.EnableMeasureDynamicRangeEnhancement(false);

    SYS.ConnectSyncRef("SystemTrigger1", "LOOP_TRIG");
    
    for(int i = 0; i < grp.GetSize(); ++i)
    {
        grp.SourceUpdateRF(lvls[i], freqs[i]);
        grp.StartBaseband();
        grp.StartMeasurement();
        trig.Generate();
        grp.WaitForCapture();
        grp.GetEnvelopePower(Measure);

        grp.EnableSourceDynamicRangeEnhancement(true);
        grp.EnableMeasureDynamicRangeEnhancement(true);

        grp.SourceUpdateRF(lvls[i] - 2.0, freqs[i]);
        grp.StartBaseband();
        grp.StartMeasurement();
        trig.Generate();
        grp.WaitForCapture();
        grp.GetEnvelopePower(Measure);

        grp.StartProcessing();
        grp.MoveToNextSetup();
    }

    


    return localTMResult;
}

// check for Spectrum Optimization in Nr5gRFMeasurement
TMResultM UTRf_Nr5gMeasurementSpecOpt(StringS MeasureLabel)
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

//    StringS waveName("nr5g_cpofdm_256qam_fr1_80MHz_30kHz_S1_rb217_rboff0_filt-wide_fs245.76MHz_ref245.76MHz");
    StringS waveName("nr5g_cpofdm_64qam_fr1_20MHz_15kHz_S1_rb25_rboff81_filt-off_fs76.8MHz_ref19.2MHz");
    StringS waveIdStr(MeasureLabel+"Wv");
//    StringS waveName("nr5g_cpofdm_256qam_fr1_50MHz_30kHz_S1-2_rb133_rboff0_filt-wide_fs122.88MHz_ref61.44MHz");
    StringS path = "./waveforms/" + waveName + ".urf";

    RfModulation::RfWaveformInfo wave(waveIdStr);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    Nr5gRFMeasurement meas(MeasureLabel);

    meas.SetPins(MeasurePin);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(-10);
    meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, false);
    meas.SetDynamicRangeEnhancement(1);
    meas.SetDataTimeout(timeoutRfMeasure);
    
    meas.SignalDescribeFromWaveform(wave);
    meas.SignalLoadReferenceData(wave);
    
    meas.DemodSetSyncMode(NR5G_SYNC_MODE::NR5G_FREE_RUN);
//    meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);
    meas.DemodSetDcOffsetCorrection(NR5G_DC_CORRECTION::DC_CORRECTION_ON);
    
    meas.EnableEVMResult(true);
    meas.DemodSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
    meas.EnableConstellationResult(true);
    meas.EnableTimeDomainResult(true);
    
    meas.EnableSpectrumOptimization(true);
    
    meas.EnableAclrNrResult(true);
    meas.EnableAclrUTRA1Result(true);
    meas.EnableAclrUTRA2Result(true);
    meas.ACLRSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
    
    meas.EnableOverrangeResult(true);
    meas.EnablePowerResult(true);
    meas.PowerSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);

    //UTRf_Nr5gMeasurement    //getters
    BoolM getError = (meas.GetCenterFrequency() == frequency);
    getError &= (meas.GetPins() == MeasurePin);
    getError &= (meas.GetCalibrationMode() == RF_DATA_CALIBRATED);
    getError &= (meas.GetIFEqualizationEnabled() == false);
    getError &= (meas.GetRefLevel() == -10);
    getError &= (meas.GetPerformanceMode() == RF_PERFORMANCE_HIGH_SNR);
    getError &= (meas.GetDynamicRangeEnhancement() == 1);
    getError &= (meas.GetSignalPeriod() == wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetTriggerMode() == MeasureTriggerMode::TRIGGER_SOFTWARE);
    getError &= (meas.GetPowerGateStart() == 0.0);
    getError &= (meas.GetPowerGateDuration() ==  wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetPowerEnabled() == true);
    getError &= (meas.GetOverrangeEnabled() == true);
    getError &= (meas.GetConstellationResultEnabled() == true);
    getError &= (meas.GetTimeDomainResultEnabled() == true);
    getError &= (meas.GetSpectrumOptimizationEnabled() == true);

    RfModulation::Nr5gWaveformInfo waveInfo(wave);
    getError &= (meas.GetSignalChannelBandwidth()   == waveInfo.GetChannelBandwidth() );
    getError &= (meas.GetSignalDmrsAddPos()         == waveInfo.GetDmrsAddPosition() );
    getError &= (meas.GetSignalDmrsConfiguration()  == waveInfo.GetDmrsConfiguration() );
    getError &= (meas.GetSignalDmrsDuration()       == waveInfo.GetDmrsDuration() );
    getError &= (meas.GetSignalDmrsPosition()       == waveInfo.GetDmrsPosition() );
    getError &= (meas.GetSignalFrequencyRange()     == waveInfo.GetFrequencyRange() );
    getError &= (meas.GetSignalNumerology()         == waveInfo.GetNumerology() );
    getError &= (meas.GetSignalPuschMappingType()   == waveInfo.GetPuschType() );
    getError &= (meas.GetSignalTransformPrecoding() == ( waveInfo.GetTransformPrecoding() == true ? (NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_ON) : (NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_OFF) ) );    // compares an ENUM with a bool
    
    getError &= (meas.GetAclrNrEnabled()    == true );
    getError &= (meas.GetAclrUTRA1Enabled() == true );
    getError &= (meas.GetAclrUTRA2Enabled() == true );
    getError &= (meas.GetACLRGateStart()    == 0.0);
    getError &= (meas.GetACLRGateDuration() == wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetDemodEnabled()     == true);


    localTMResult |= (getError.AnyEqual(false)) ? TM_FAIL : TM_PASS;
    
    if(localTMResult.AnyEqual(TM_FAIL)) 
        std::cout << MeasureLabel << " Getting Settings failure" << std::endl;

    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    meas.Prepare();
    meas.StartMeasurement();

    meas.StartProcessing();

    FloatM nrUtra1ResU, nrUtra1ResD;
    FloatM nrUtra2ResU, nrUtra2ResD;
    meas.GetAclrCenterChannelPower(MeasurePin);
    nrUtra1ResU = meas.GetAclrResult(MeasurePin, NR5G_ACLR_UTRA_1, UPPER_CHANNEL);
    nrUtra1ResD = meas.GetAclrResult(MeasurePin, NR5G_ACLR_UTRA_1, LOWER_CHANNEL);
    nrUtra2ResU = meas.GetAclrResult(MeasurePin, NR5G_ACLR_UTRA_2, UPPER_CHANNEL);
    nrUtra2ResD = meas.GetAclrResult(MeasurePin, NR5G_ACLR_UTRA_2, LOWER_CHANNEL);
    FloatM nrAclrResU, nrAclrResD;
    nrAclrResU = meas.GetAclrResult(MeasurePin, NR5G_ACLR_EUTRA, UPPER_CHANNEL);
    nrAclrResD = meas.GetAclrResult(MeasurePin, NR5G_ACLR_EUTRA, LOWER_CHANNEL);
    
    FloatM  delta0p1Float   = 0.1;
    IntM    delta1Int       = 1;
    FloatM  delta0p01Float  = 0.01;

    FloatM resultDataEvm, resultRmsEvmPrc, resultRmsEvmDb;
    resultRmsEvmDb      = meas.GetRmsEvmDb(MeasurePin);
    resultRmsEvmPrc     = meas.GetRmsEvmPercent(MeasurePin);
    resultDataEvm       = meas.GetDataEvm(MeasurePin);
    FloatM resultIqOffset;          
    resultIqOffset = meas.GetIQOffset(MeasurePin);

    FloatM1D constArry  = meas.GetConstellation(MeasurePin);
    FloatM1D measArry   = meas.GetMeasuredTimeDomain(MeasurePin);
    FloatM resultConstDotProduct    =  VSA.Math.DotProduct(constArry, constArry);
    FloatM resultMeasTimeDotProduct =  VSA.Math.DotProduct(measArry, measArry);
     
    // expected results
    const FloatM    expectedResConstDotProduct(4035.25),  expectedResMeasTimeDotProduct(1497);
    const FloatM    expectedResRmsEvmDb(-51.68),   expectedResRmsEvmPrc(0.259), expectedResDataEvm(0.259);
    const FloatM    expectedNrAclrResU(-30.64),    expectedNrAclrResD(-44.90), 
                    expectedNrUtra1ResU(-36.07),   expectedNrUtra1ResD(-51.82), 
                    expectedNrUtra2ResU(-36.66),   expectedNrUtra2ResD(-51.86);
    
    // check on results 
    localTMResult |= DLOG.Value(UTL_VOID, resultConstDotProduct,    expectedResConstDotProduct-delta1Int, expectedResConstDotProduct+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, resultMeasTimeDotProduct, expectedResMeasTimeDotProduct-3*delta1Int, expectedResMeasTimeDotProduct+3*delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, resultDataEvm,            expectedResDataEvm-delta0p1Float, expectedResDataEvm+delta0p1Float);
    localTMResult |= DLOG.Value(UTL_VOID, resultRmsEvmPrc,          expectedResRmsEvmPrc-delta0p1Float, expectedResRmsEvmPrc+delta0p1Float);
    localTMResult |= DLOG.Value(UTL_VOID, resultRmsEvmDb,           expectedResRmsEvmDb-delta1Int, expectedResRmsEvmDb+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrAclrResU,               expectedNrAclrResU-delta1Int, expectedNrAclrResU+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrAclrResD,               expectedNrAclrResD-delta1Int, expectedNrAclrResD+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrUtra1ResU,              expectedNrUtra1ResU-delta1Int, expectedNrUtra1ResU+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrUtra1ResD,              expectedNrUtra1ResD-delta1Int, expectedNrUtra1ResD+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrUtra2ResU,              expectedNrUtra2ResU-delta1Int, expectedNrUtra2ResU+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, nrUtra2ResD,              expectedNrUtra2ResD-delta1Int, expectedNrUtra2ResD+delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, resultIqOffset,           -180, 180);
    if (localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << MeasureLabel << " Constellation Dot Product Expected:" << expectedResConstDotProduct       <<" Result = " << resultConstDotProduct << std::endl;
        std::cout << MeasureLabel << " TimeMeasureDomain Dot Product Expected:"<< expectedResMeasTimeDotProduct <<" Result = " << resultMeasTimeDotProduct << std::endl;
        std::cout << MeasureLabel << " EVM data Expected:"                  << expectedResDataEvm               <<" Result = " << resultDataEvm << std::endl;
        std::cout << MeasureLabel << " RMS EVM dB Expected:"                << expectedResRmsEvmDb              <<" Result = " << resultRmsEvmDb << std::endl;
        std::cout << MeasureLabel << " RMS EVM percent Expected:"           << expectedResRmsEvmPrc             <<" Result = " << resultRmsEvmPrc << std::endl;
        std::cout << MeasureLabel << " ACLR NR U Expected:"                 << expectedNrAclrResU               <<" Result = " << nrAclrResU << std::endl;
        std::cout << MeasureLabel << " ACLR NR D Expected:"                 << expectedNrAclrResD               <<" Result = " << nrAclrResD << std::endl;
        std::cout << MeasureLabel << " ACLR UTRA1 U Expected:"              << expectedNrUtra1ResU              <<" Result = " << nrUtra1ResU << std::endl;
        std::cout << MeasureLabel << " ACLR UTRA1 D Expected:"              << expectedNrUtra1ResD              <<" Result = " << nrUtra1ResD << std::endl;
        std::cout << MeasureLabel << " ACLR UTRA2 U Expected:"              << expectedNrUtra2ResU              <<" Result = " << nrUtra2ResU << std::endl;
        std::cout << MeasureLabel << " ACLR UTRA2 D Expected:"              << expectedNrUtra2ResD              <<" Result = " << nrUtra2ResD << std::endl;
    }

    // dissable the SpectrumOptimization to see an increase in the sample rate. Since at the moment we
    // can not retrieve the measured sample rate, we test the length of the time domain. It should be higher
    // then the result above when the SpectrumOptimization was enabled. 
    
    meas.EnableSpectrumOptimization(false);
    meas.Prepare();                 // update the measure object
    meas.StartMeasurement();
    meas.StartProcessing();         // start the processing
    
    // expected number of samples = 2 for (real and im parts), period, measure sample rate (We know it because it is being set by the RfMeasure object at 122.88MHz for ACLR for 20MHz waveform BW.)
    IntM expectednumberSamples = 2 * wave.GetPeriod() * 122.88*pow(10,6);
    FloatM expectedMeasTimeDotOptProduct = 2995;
    FloatM1D measArryOpt   = meas.GetMeasuredTimeDomain(MeasurePin);
    FloatM resultMeasTimeDotProductOpt =  VSA.Math.DotProduct(measArryOpt, measArryOpt);
    IntM sizeTimeDomainOpt = measArryOpt.GetSize();
    localTMResult |= DLOG.Value(UTL_VOID, resultMeasTimeDotProductOpt, expectedMeasTimeDotOptProduct-2*delta1Int, expectedMeasTimeDotOptProduct+2*delta1Int);
    localTMResult |= DLOG.Value(UTL_VOID, sizeTimeDomainOpt, expectednumberSamples-1*delta1Int, expectednumberSamples+1*delta1Int);
    if (localTMResult.AnyEqual(TM_FAIL))
    {   
      std::cout << MeasureLabel << " TimeMeasureDomain NoOpt Dot Product Expected:"<< expectedResMeasTimeDotProduct <<" Result = " << resultMeasTimeDotProductOpt << std::endl;
      std::cout << MeasureLabel << " TimeMeasureDomain NoOpt Size Expected:"<< expectednumberSamples <<" Result = " << sizeTimeDomainOpt << std::endl;
                  
    }
    
    
    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    meas.Cleanup();
    return localTMResult;
    
}

// For SPR 193566, this test is expanded to include boolean variables to enable the time domain result and the 
// constellation result. 
// check for Spectrum Optimization in Nr5gRFMeasurement
// This test uses the same waveform as the one in UTRf_Nr5gMeasurementSpecOpt, 
// The test can enable power measurement, constellation measurement, and power result. It retrieves the measured data without the EVM measurement
// being enabled. The length of the time domain, is smaller then in the previous test, since only the power
// measurement is being enabled. (Hence the dot product is different.)
TMResultM UTRf_Nr5gMeasurementEvmDisabled(StringS MeasureLabel, BoolS enableTimeResult, BoolS enableConstellationResult, BoolS enablePowerResult)
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";
    UnitTestSetupObjects setupObjects("RFSync");
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

//    StringS waveName("nr5g_cpofdm_256qam_fr1_80MHz_30kHz_S1_rb217_rboff0_filt-wide_fs245.76MHz_ref245.76MHz");
    StringS waveName("nr5g_cpofdm_64qam_fr1_20MHz_15kHz_S1_rb25_rboff81_filt-off_fs76.8MHz_ref19.2MHz");
    StringS waveIdStr(MeasureLabel+"Wv");
//    StringS waveName("nr5g_cpofdm_256qam_fr1_50MHz_30kHz_S1-2_rb133_rboff0_filt-wide_fs122.88MHz_ref61.44MHz");
    StringS path = "./waveforms/" + waveName + ".urf";

    RfModulation::RfWaveformInfo wave(waveIdStr);
    // only load once per unit test run
    if(!wave.IsWaveformLoaded()) {
        wave.LoadWaveform(path);
    }

    Nr5gRFMeasurement meas(MeasureLabel);

    meas.SetPins(MeasurePin);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(-10);
    meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, false);
    meas.SetDataTimeout(timeoutRfMeasure);
    
    meas.SignalDescribeFromWaveform(wave);
    meas.SignalLoadReferenceData(wave);
    meas.DemodSetSyncMode(NR5G_SYNC_MODE::NR5G_FREE_RUN);
    meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);
    meas.DemodSetDcOffsetCorrection(NR5G_DC_CORRECTION::DC_CORRECTION_ON);
    
    meas.EnableEVMResult(false);
//    meas.DemodSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
    meas.EnableConstellationResult(enableConstellationResult);
    meas.EnableTimeDomainResult(enableTimeResult); 
    meas.EnablePowerResult(enablePowerResult);
    

    //UTRf_Nr5gMeasurement    //getters
    BoolM getError = (meas.GetCenterFrequency() == frequency);
    getError &= (meas.GetPins() == MeasurePin);
    getError &= (meas.GetCalibrationMode() == RF_DATA_CALIBRATED);
    getError &= (meas.GetIFEqualizationEnabled() == false);
    getError &= (meas.GetRefLevel() == -10);
    getError &= (meas.GetPerformanceMode() == RF_PERFORMANCE_HIGH_SNR);
    getError &= (meas.GetSignalPeriod() == wave.GetPeriod()[*ActiveSites.Begin()]);
    getError &= (meas.GetTriggerMode() == MeasureTriggerMode::TRIGGER_SOFTWARE);
    getError &= (meas.GetPowerEnabled() == enablePowerResult);
    getError &= (meas.GetOverrangeEnabled() == true);
    getError &= (meas.GetConstellationResultEnabled() == enableConstellationResult);
    getError &= (meas.GetTimeDomainResultEnabled() == enableTimeResult);
    getError &= (meas.GetSpectrumOptimizationEnabled() == false);

    RfModulation::Nr5gWaveformInfo waveInfo(wave);
    getError &= (meas.GetSignalChannelBandwidth()   == waveInfo.GetChannelBandwidth() );
    getError &= (meas.GetSignalDmrsAddPos()         == waveInfo.GetDmrsAddPosition() );
    getError &= (meas.GetSignalDmrsConfiguration()  == waveInfo.GetDmrsConfiguration() );
    getError &= (meas.GetSignalDmrsDuration()       == waveInfo.GetDmrsDuration() );
    getError &= (meas.GetSignalDmrsPosition()       == waveInfo.GetDmrsPosition() );
    getError &= (meas.GetSignalFrequencyRange()     == waveInfo.GetFrequencyRange() );
    getError &= (meas.GetSignalNumerology()         == waveInfo.GetNumerology() );
    getError &= (meas.GetSignalPuschMappingType()   == waveInfo.GetPuschType() );
    getError &= (meas.GetSignalTransformPrecoding() == ( waveInfo.GetTransformPrecoding() == true ? (NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_ON) : (NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_OFF) ) );    // compares an ENUM with a bool
    
    getError &= (meas.GetAclrNrEnabled()    == false );
    getError &= (meas.GetAclrUTRA1Enabled() == false );
    getError &= (meas.GetAclrUTRA2Enabled() == false );
    getError &= (meas.GetDemodEnabled()     == false );

    localTMResult |= (getError.AnyEqual(false)) ? TM_FAIL : TM_PASS;
    
    if(localTMResult.AnyEqual(TM_FAIL)) 
        std::cout << MeasureLabel << " Getting Settings failure" << std::endl;

    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    meas.Prepare();
    meas.StartMeasurement();

//    meas.Print();
    meas.StartProcessing();
       
    FloatM  delta0p1Float   = 0.1;
    IntM    delta1Int       = 1;
    FloatM  delta0p01Float  = 0.01;   

    if (enablePowerResult) {
        FloatM powerResult = meas.GetEnvelopePower(MeasurePin);
        const FloatM expectedPower(-6.13035);
        //std::cout << "Power Results: " << powerResult << std::endl;

        localTMResult |= DLOG.Value(UTL_VOID, powerResult, expectedPower-delta1Int, expectedPower+delta1Int);        
    }

    if (enableTimeResult) {
        FloatM1D measArry   = meas.GetMeasuredTimeDomain(MeasurePin);
        FloatM resultMeasTimeDotProduct =  VSA.Math.DotProduct(measArry, measArry);
        //std::cout<< "DotProduct: measTime: " << resultMeasTimeDotProduct << std::endl;
        // expected results
        const FloatM    expectedSizeTimeDomain(61440),  expectedResMeasTimeDotProduct(748.566); 
        const FloatM    sizeTimeDomain = measArry.GetSize();
        
        // check on results 
        localTMResult |= DLOG.Value(UTL_VOID, resultMeasTimeDotProduct, expectedResMeasTimeDotProduct-3*delta1Int, expectedResMeasTimeDotProduct+3*delta1Int);
        localTMResult |= DLOG.Value(UTL_VOID, sizeTimeDomain, expectedSizeTimeDomain-delta0p1Float, expectedSizeTimeDomain+delta0p1Float);   

        if (localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << MeasureLabel << " TimeMeasureDomain Length Expected:"<< expectedSizeTimeDomain <<" Result = " << sizeTimeDomain << std::endl;
            std::cout << MeasureLabel << " TimeMeasureDomain Dot Product Expected:"<< expectedResMeasTimeDotProduct <<" Result = " << resultMeasTimeDotProduct << std::endl;
        }             
    }

    if (enableConstellationResult) {
        FloatM1D constArry   = meas.GetConstellation(MeasurePin);
        FloatM resultConstDotProduct =  VSA.Math.DotProduct(constArry, constArry);
        //std::cout<< "DotProduct: const: "<< resultConstDotProduct << std::endl;
        // expected results
        const FloatM    expectedSizeConst(61440),  expectedResConstDotProduct( 4035.38);
        const FloatM    sizeConst = constArry.GetSize();
        
        // check on results 
        localTMResult |= DLOG.Value(UTL_VOID, resultConstDotProduct, expectedResConstDotProduct-3*delta1Int, expectedResConstDotProduct+3*delta1Int);
        localTMResult |= DLOG.Value(UTL_VOID, sizeConst, expectedSizeConst-delta0p1Float, expectedSizeConst+delta0p1Float);   

        if (localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << MeasureLabel << " Constellation Length Expected:"<< expectedSizeConst <<" Result = " << sizeConst << std::endl;
            std::cout << MeasureLabel << " Constellation Dot Product Expected:"<< expectedResConstDotProduct <<" Result = " << resultConstDotProduct << std::endl;
        }       
    }
    
    if(localTMResult.AnyEqual(TM_FAIL))
    {
        std::cout << meas << std::endl;
    }

    meas.Cleanup();
    return localTMResult;
    
}

