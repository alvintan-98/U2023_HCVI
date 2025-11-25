----------------------------------------------------------------
RF32 HUTs
----------------------------------------------------------------
SUPPORTED TESTERS : X and DiamondX
HISTORY           : 05/04/2012  Created




1. RF32TestDMDxHUT / RF32TestXsHUT

   Purpose:      Test RF32 on hardware
   Owner:        Joshua Fulco / Kyo Jin

   History:
   Date:         Name    Description of change
   ======================================================================
   05/15/2012    kjin    Initial submission
   10/17/2012    tlamson Re-enabled SyncReference related tests for X-Series
   01/29/2011    jfulco  Re-enabled Fixed Marker trigger test for DMDx
   10/09/2014    jfulco  Adding support for HB
   10/08/2013    tlamson Updated Required hardware per jfulco.
   07/19/2016    bjoss   Adding support for Swept-S and HB firmware update
   08/17/2016    tlamson Updated .una file to use Standard cal
   08/17/2016    dgoddard   Added HUT test for SPR160697 that uses the 10dB THRU standard. The 
                            S-parameter terms for the 10dB THRU are split into 2 user cal files RF_29.s2p & RF_31.s2p. 
                            The the sum of S21 & S12 magnitudes in each of the 2 user cal files are close to the S21 & S12 of the 10dB THRU
                            and will test that the RFUserCal factors are applied correctly in the rf32 driver for vector 2-port.
   12/13/2017    dgoddard   Fixed SweptS error calculation in HUT test for SPR170500. 
   02/11/2019    tlamson Added TEST(SPR173990) and TEST(SPR173991) for X-Series only
                         Updated Required hardware for X-Series to require 1 FX1 or FX2 in any slot
                         Added disabled test TEST(MarkersTimeout).
   04/24/2023            Add MaxLevel HUT. SPR 189366. Tested to SVM limits.

   Supported Testers : DMDx (RF32TestDMDxHUT.ut) and X-Series (RF32TestXsHUT.ut)

   Required Hardware : RF32[1..32], 2 x SWGHSB and 2 x DIGHSB or 1 x DIGHB
                       X-Series only: 1 FX1 or FX2 in any slot

   Required Loadboard: RF32 AUTOCAL LOADBOARD (PART #: 979-1365-00)

   APIs TESTED:
   ------------

   RF.DefineSetup()
   RF.ResolveSetup()
   RF.DeleteSetup()
   
   RF.SetSource()
   RF.SetSourceLevelOffset()
   RF.SetSourceNoise()
   RF.SendGeneratorCommand()
   RF.ReadGeneratorResponse()
  
   RF.SetMeasure()
   RF.ReadPower()
   RF.SetMeasureUser()
   RF.SetDigitizer()
   RF.ReadPowerUser()
   RF.SetMeasure1PortVector()
   RF.Read1PortVector()
   RF.SetMeasure2PortVector()
   RF.Read2PortVector()
   RF.ReadTimeDomain()
   RF.ReadFrequencyDomain()
   RF.StartMeasure()
   RF.Wait()
   
   RF.ConnectTrigger()
   RF.Prepare()
   RF.DisconnectTrigger()
  
   RF.DefineSineWaveform()
   RF.LoadWaveform()
   RF.ConnectAWG();
   RF.SetWaveformSampleRate()
   RF.SetWaveformFilterFrequency()
   RF.SelectWaveform()
   RF.SetAWGCommonModeOffset()
   RF.SetAWGGain()
   RF.EnableModulation()
   RF.LoadAWGMarkers()
  
   RF.StartAWG()
  
   RF.DeleteSequence()
   RF.DeleteWaveform()
   RF.DeleteWaveform()
   
   RF.DefineWaveform()
   RF.DefineSequence()
   RF.AddSequenceWavelet()
     
   RF.OpenAutoCalLoadBoard()
   RF.ConnectAutoCalLoadBoard()
   RF.MeasureAutoCalLoadBoardPower()
   RF.ReadAutoCalLoadBoardFactors()
   RF.CloseAutoCalLoadBoard()
   
   RF.EnableTimeDomainCalibration()
   RF.SetReadbackParameters()
   RF.ReadEnvelopePower()
   RF.SetEnvelopeTriggerLevel()
   RF.SetMeasureEnvelopePower()
   
   RF.SetMeasure1PortSwept()
   RF.SetMeasure2PortSwept()
   RF.GetSweptMeasureFrequencies()
   RF.Read1PortSwept()
   RF.Read2PortSwept()

2. RF32TestDualDMDxHUT / RF32TestDualXsHUT

   Purpose:      Test RF32 on hardware in dual site mode
   Owner:        Joshua Fulco

   History:
   Date:         Name    Description of change
   ======================================================================
   05/15/2012    kjin    Initial submission
   07/08/2013    jfulco  Adjusted vector frequencies
   08/17/2016    tlamson Updated .una file to use Standard cal

   Supported Testers : DMDx (RF32TestDualDMDxHUT.ut) and X-Series (RF32TestDualXsHUT.ut)

   Required Hardware : RF32[1..32], 2 x SWGHSB and 2 x DIGHSB

   Required Loadboard: RF32 AUTOCAL LOADBOARD (PART #: 979-1365-00)

   APIs TESTED:
   ------------

   RF.DefineSetup()
   RF.ResolveSetup()
   RF.DeleteSetup()
   
   RF.SetSource()
  
   RF.SetMeasure()
   RF.ReadPower()
   RF.SetMeasureUser()
   RF.SetDigitizer()
   RF.ReadPowerUser()
   RF.SetMeasure1PortVector()
   RF.Read1PortVector()
   RF.SetMeasure2PortVector()
   RF.Read2PortVector()
   RF.ReadTimeDomain()
   RF.ReadFrequencyDomain()
   RF.StartMeasure()
   RF.Wait()
   
   RF.OpenAutoCalLoadBoard()
   RF.ConnectAutoCalLoadBoard()
   RF.ReadAutoCalLoadBoardFactors()
   RF.CloseAutoCalLoadBoard()


3. HMMTestXsHUT

   Purpose:      Test HMM on hardware in single site mode on XSeries Tester
   Owner:        Brian Joss

   History:
   Date:         Name    Description of change
   ======================================================================
   03/20/2015    bjoss   Initial submission
   03/27/2020    hbenson Changed source generator level on several tests
                         from -20dBm to -5dBm, since the generator is not
                         spec'ed down to -20dBm

   Supported Testers : X-Series (HMMTestXsHUT.ut)

   Required Hardware : RF32[1..32], 1 x DIGHB

   Required Loadboard: HMM AUTOCAL LOADBOARD (PART #: 974-1629-00)

   APIs TESTED:
   ------------
   RF.OpenAutoCalLoadBoard(false)
   RF.CloseAutoCalLoadBoard(false)
   RF.SetAutoCalLoadBoardExternalSourceOff()
   RF.SetAutoCalLoadBoardExternalSourceOn()
   RF.SetAutoCalLoadBoardExternalSource ()
   RF.ReadAutoCalLoadBoardFactors()

   RF.DefineSetup(..., RF_MEASURE)
   RF.DefineSetup(..., RF_MEASURE_EXTENDED)
   RF.DeleteSetup()
   RF.ResolveSetup()

   RF.GetDigitizerConverterRate()
   RF.SetDigitizer()

   RF.GetMeasureBin()
   RF.GetMeasureIFGain()
   RF.GetMeasureRFGain()
   RF.GetMeasureSamples()

   RF.Initialize()
   RF.Prepare()

   RF.ReadCalFactorsRF()

   RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ...)
   RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ...)
   RF.ReadFrequencyDomain(msr, RF_LOG_DBC, RF_DATA_CALIBRATED, ...)
   RF.ReadFrequencyDomain(msr, RF_LOG_DBC, RF_DATA_RAW, ...)
   RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, ...)
   RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, ...)
   RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, ...)
   RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, ...)
   RF.ReadPower()
   RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, ...)
   RF.ReadTimeDomain(msr, RF_DATA_RAW, ...)

   RF.SetMeasureHarmonic()
   RF.SetMeasure()
   RF.SetMeasureUser()

   RF.StartMeasure()

