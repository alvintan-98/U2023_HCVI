----------------------------------------------------------------
REDDRAGON HUTs
----------------------------------------------------------------
SUPPORTED TESTERS : X, DMDx
HISTORY           : 04/27/2021  Updated for DMDx
                    04/07/2020  Updated for Reddragon

1. REDDRAGONTestHUT

   Purpose:      Test REDDRAGON driver on hardware
   Owner:        SW Drivers Team

   History:
   Date:         Name    Description of change
   ======================================================================
   9/17/2021     mkutsman    Added Test_Source_Overshoot
   07/22/2021    tmiller     Change test name from REDDRAGONTestXsHUT to REDDRAGONTestHUT
   03/08/2021    sbassi      Added Test_TriggerDelaysRev2 and disabled Test_TriggerDelaysRev1 by default.
   01/25/2021    tlamson     Add Test_TriggerDelaysRev1
   05/28/2020    hbenson     Add SweptS APIs
   04/07/2020    jsmendes    Initial update for Reddragon

   Supported Testers : X-Series, DMDx (REDDRAGONTestHUT.ut)

   Required Hardware : REDDRAGON Brick (Supports Even, Odd or Dual), 1 SWGHSB, 1 DIGHB/WDSP, 2 SGS-12G-MOD (2 Source Gens), 1 SGS-12G (LO)

   Required Loadboard: RF AUTOCAL LOADBOARD (PART #: 979-1365-20)

   Set OperatorVariable Test_TriggerDelaysRev1_ExtendedCoverage to TRUE to measure an extended set of sample rates.
   Set OperatorVariable Test_TriggerDelaysRev2_ExtendedCoverage to TRUE to measure an extended set of sample rates.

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
   RF.SetMeasureHarmonic()
   RF.ReadPowerUser()
   RF.SetMeasure1PortVector()
   RF.Read1PortVector()
   RF.SetMeasure2PortVector()
   RF.Read2PortVector()
   RF.SetMeasure1PortSwept()
   RF.Read1PortSwept()
   RF.SetMeasure2PortSwept()
   RF.Read2PortSwept()
   RF.ReadTimeDomain()
   RF.ReadFrequencyDomain()
   RF.StartMeasure()
   RF.Wait()
   
   RF.ConnectTrigger()
   RF.Prepare()
   RF.DisconnectTrigger()
  
   RF.DefineSineWaveform()
   RF.LoadWaveform()
   RF.ConnectAWG()
   RF.SetWaveformSampleRate()
   RF.SetWaveformFilterFrequency()
   RF.SetWaveformPAPR()
   RF.SelectWaveform()
   RF.SetAWGCommonModeOffset()
   RF.SetAWGGain()
   RF.EnableModulation()
   RF.LoadAWGMarkers()
  
   RF.StartAWG()
   RF.StopAWG()
  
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
   
   RF.ReadCalFactorsRF()
   RF.GetMeasureRFGain()
   RF.SetTimeout()
   
   RF.EnableTimeDomainCalibration()
   RF.SetReadbackParameters()
   RF.ReadEnvelopePower()
   RF.SetEnvelopeTriggerLevel()
   RF.SetMeasureEnvelopePower()

