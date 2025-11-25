----------------------------------------------------------------
RAVEN HUTs
----------------------------------------------------------------
SUPPORTED TESTERS : X, DMDx
HISTORY           : 09/19/2016  Created

1. RAVENTestXsHUT, RAVENTestDMDxSingleHUT, RAVENTestDMDxDualHUT

   Purpose:      Test RAVEN driver on hardware
   Owner:        Joao Mendes / Todor Petrov / Xi Zhou

   History:
   Date:         Name    Description of change
   ======================================================================
   09/19/2019    jsmendes   Updated outdated Raven HUT description
   09/19/2016    jfulco     Initial submission

   Supported Testers : DiamondX (RAVENTestDMDxSingleHUT.ut, RAVENTestDMDxDualHUT.ut), X-Series (RAVENTestXsHUT.ut)

   Required Hardware : RAVEN Brick(s), 1 SWGHSB, 1 DIGHB, 1 SGS-20G-MOD, 1 SGS-12G

   Required Loadboard: RF AUTOCAL LOADBOARD (PART #: 979-1365-10)

   APIs TESTED:
   ------------

   RF.DefineSetup()
   RF.ResolveSetup()
   RF.DeleteSetup()
   
   RF.SetSource()
   RF.SetSourceLevelOffset()
   RF.SendGeneratorCommand()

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
   
   RF.DefineWaveform()
   RF.DefineSequence()
   RF.AddSequenceWavelet()
   
   RF.DeleteSequence()
   RF.DeleteWaveform()
     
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

