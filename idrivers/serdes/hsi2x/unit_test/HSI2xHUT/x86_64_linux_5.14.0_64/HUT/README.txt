
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. HSI2xHUT.ut

   Purpose: Test Helios APIs on Diamondx Helios, including defaults
   Created: 08/15/2018

   History:
   Date:    Name       Description of change
   ================================================
   08/15/18 athongkh   Initial creations
   07/05/19 athongkh   Updated the README.txt for the latest HUT
   12/14/20 jolee      SPR176469 Optimization HSI2xHUT test time to 189.94sec from 593.92sec.
                       Use operator variable En_ExtendTest TRUE for enabling all tests.
   09/14/22 azunino    SPR188365 added SYS.DisconnectSyncRef() and SYS.ConnectSyncRef() statements
                       around SYS.GenerateTrigger() so it is in context.


   Supported Tester: Phoenix
   Required HW: HSI2x any slot 

   Supported Tester Models: DMDx
   Required Load Board: Helios TX to RX LoadBoard (974-1721-03-AB)

   Notes: To optimize the SQA HUT testing time, some API's that are not
     required to test on hardware are tested in EUT. See the EUT file:
     ../HSI2xFunctionalSUT/HSI2xFunctionalEUTLIB.cpp

   API's Tested:
       Initialization
          UTL_SERDES::Initialize()
       Connection
          UTL_SERDES::Connect()
          UTL_SERDES::Disconnect()
          UTL_SERDES::GetConnectState() (see EUT)
       Levels
          UTL_SERDES::SetVswing()
          UTL_SERDES::GetVswing()
          UTL_SERDES::SetEmphasis()
          UTL_SERDES::GetEmphasis()
          UTL_SERDES::SetEqualization()
          UTL_SERDES::GetEqualization()
          UTL_SERDES::SetVcom()
          UTL_SERDES::GetVcom()
          UTL_SERDES::SetVih() (see EUT)
          UTL_SERDES::GetVih() (see EUT)
          UTL_SERDES::SetVil() (see EUT)
          UTL_SERDES::GetVil() (see EUT)
          UTL_SERDES::SetVihVil() (see EUT)
          UTL_SERDES::SetVob() (see EUT)
          UTL_SERDES::GetVob() (see EUT)
          UTL_SERDES::SetVod()
          UTL_SERDES::GetVod()
          UTL_SERDES::SetVref() (see EUT)
          UTL_SERDES::GetVref() (see EUT)

       Pin Mode
          UTL_SERDES::SetDriveMode() 
          UTL_SERDES::GetDriveMode() (see EUT)
          UTL_SERDES::SetCommonMode()
          UTL_SERDES::GetCommonMode() (see EUT)
          UTL_SERDES::SetJitterMode()
          UTL_SERDES::GetJitterMode() (see EUT)
          UTL_SERDES::SetCompareMode()
          UTL_SERDES::GetCompareMode() (see EUT)
          UTL_SERDES::SetLoadMode() (see EUT)
          UTL_SERDES::GetLoadMode() (see EUT)
       Trigger
          UTL_SERDES::ConnectDUTTrigger()
          UTL_SERDES::ConnectTrigger()
          UTL_SERDES::DisconnectTrigger() 
          UTL_SERDES::GetTriggerConnectState()
          UTL_SERDES::GetTriggerSyncRef() 
       Sequence Definition
          UTL_SERDES::DefineSequence()
          UTL_SERDES::EndSequence()
          UTL_SERDES::AddWavelet()
          UTL_SERDES::AddDataset()
          UTL_SERDES::AddSyncWord() (see EUT)
          UTL_SERDES::AddMatchWord() (see EUT)
          UTL_SERDES::DeleteAllSequences()
          UTL_SERDES::DeleteSequence()
          UTL_SERDES::GetSequenceNames()
          UTL_SERDES::GetSeqEntryCount() (see EUT)
          UTL_SERDES::GetSeqEntrySettings() (see EUT)
       Sequence Control
          UTL_SERDES::Select()      
          UTL_SERDES::Prepare()
          UTL_SERDES::Start()
          UTL_SERDES::Stop()
          UTL_SERDES::StopAll()
          UTL_SERDES::WaitForSequenceResult()
          UTL_SERDES::SetTimeout()
          UTL_SERDES::GetTimeout() (see EUT)
          UTL_SERDES::ReadStatus()
          UTL_SERDES::ReadCounter()
          UTL_SERDES::ReadAlarms()
       Datasets and Waveforms
          UTL_SERDES::DefineSendWaveform() 
          UTL_SERDES::DeleteAllWaveforms() 
          UTL_SERDES::DeleteWaveform() (see EUT)
          UTL_SERDES::GetWaveformNames() (see EUT)
          UTL_SERDES::DefineDataset()
          UTL_SERDES::DefineCaptureWaveform() (see EUT)
          UTL_SERDES::ReadWaveform() (see EUT)
       Jitter
          UTL_SERDES::SetJitterAmplitude()
          UTL_SERDES::GetJitterAmplitude() (see EUT)
          UTL_SERDES::SetJitterFrequency()
          UTL_SERDES::GetJitterFrequency() (see EUT)
          UTL_SERDES::SetJitterWaveform() 
          UTL_SERDES::GetJitterWaveform() (see EUT)
          UTL_SERDES::SetRandomJitterAmplitude()
          UTL_SERDES::GetRandomJitterAmplitude() (see EUT)
       Eye Measure
          UTL_SERDES::SetupEyeMeasure()
          UTL_SERDES::ReadEyeMeasureResult()
       Timing Offsets
          UTL_SERDES::SetDriveOffset() 
          UTL_SERDES::GetDriveOffset() (see EUT)
       Capture
          UTL_SERDES::SetupBitStreamCapture()
          UTL_SERDES::ReadBitStreamCapture()
          UTL_SERDES::ClearBitStreamCapture()
          UTL_SERDES::SetupAnalogCapture()
          UTL_SERDES::ReadAnalogCapture()
          UTL_SERDES::ClearAnalogCapture()
       Constraints
          UTL_SERDES::GetConstraints() (see EUT)

   Limitations:

   Instructions: run HSI2xHUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
