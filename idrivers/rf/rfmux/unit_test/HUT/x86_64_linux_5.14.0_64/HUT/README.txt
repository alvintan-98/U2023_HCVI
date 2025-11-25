----------------------------------------------------------------
PORTEXP HUT
----------------------------------------------------------------

HISTORY           : 06/20/2023  Created new HUT based on Reddragon HUT

1. PORTEXPTestHUT

   Purpose:      Test PORTEXP driver on hardware
   Owner:        SW Drivers Team

   History:
   Date:         Name    Description of change
   ======================================================================
   06/20/2023    jsmendes    Initial creation

   Supported Testers : X-Series

   Required Hardware : 1 PORTEXP Brick, 1-2 REDDRAGON Brick (Supports Even, Odd or Dual), 1 SWGHSB, 1 DIGHB/WDSP, 2 SGS-12G-MOD (2 Source Gens), 1 SGS-12G (LO)

   Required Loadboard: RF AUTOCAL LOADBOARD (PART #: 979-1365-20)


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

