
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. TestHsioBurstHUT.ut

   Purpose: Test the Defining Serdes Sequence and Waveform definitions on HSIO.
            Also starts/stops a pattern burst via CPU register write and via CPU trigger.
   Owner:   Jeff Hanson
   Created: 10/19/2011

   History:
   Date:    Name    Description of change
   ================================================
   10/19/11 jhanson        Created
   01/07/12 jhanson        Added a test to check against SPR139971
   07/10/12 jhanson        Added/enhanced test coverage for Use Model 2/3 API's
   08/08/12 jhanson        Added a test to check against SPR143864 and removed an unwanted std::cout
   08/15/12 jhanson        Added a test to check against SPR144257
   09/01/12 tpo/jhanson    Added a test to verify match mode SPR144056
   10/02/12 jhanson        Added a test the verify Tx and Rx Disparity
   10/31/13 tpo/jhanson    Added a new TestUserDefineSync to verify SPR150535 fix
   05/16/14 niraj          Added reseting of timing setup in TestHsioSPR142394 and TestHsioSPR143864 as
                           these tests are coming of OutOfBand and Failure tests which could cause Lapis
                           to give fifo error due to its mis-alignment of what it thinks center is.
                           Also added utility functions to dump the Lapis registers for debug.
   03/03/15  vkurkchi      Replace SetupEntryObject and ExecuteSetupObject with UnitTestSetupObjects
   07/28/18  zzhang        Update the README.TXT with PhoenixMainstreet as the Requried Load Board(ERT:172481)

   Supported Tester Models: XSeries and DMDx
   Required HW: one HSIO board
   Required Load Board: FVLB2 or PhoenixMainstreet (974-1337) with HSIO-PHX LOOPBACK FINGERBOARD (pn 974-1402)
   Required Load Board: FVLB2, PhoenixMainstreet
   Associated Adapter Board(s): using "FVLB2_XSlot21_2Site_8_LANES"

   API's Tested:
     /vobs/idrivers/serdes/apps/SERDES.h
     Sequence
       SERDES.DefineSequence
       SERDES.EndSequence
       SERDES.AddWavelet
       SERDES.DeleteAllSequences
       SERDES.Wait
       SERDES.ReadStatus
       SERDES.ReadAlarms
       SERDES.Start
       SERDES.Stop
       SERDES.StopAll
       SERDES.SetTimeout
       SERDES.GetTimeout
       SERDES.ConnectTrigger
       SERDES.DisconnectTrigger
       SERDES.GetTriggerConnectState
       SERDES.GetTriggerSyncRef
       SERDES.AddMatchWord
     Waveform
       SERDES.DefineCaptureWaveform
       SERDES.DefineSendWaveform
       SERDES.ReadWaveform
       SERDES.DeleteAllWaveforms
     Misc
       SERDES.Connect
       SERDES.Disconnect
       SERDES.SetVod
     
   Additional API's tested for UM2/3
       SERDES.DefineDataset
       SERDES.AddDataset
       SERDES.GetSeqEntryCount
       SERDES.GetSeqEntrySettings
       SERDES.WaitForSequenceResult
          
    
   Instructions: run TestHsioBurstHUT.ut on tester
     There should be no error messages. All tests must pass.

2. TestHsioPinModesHUT.ut

   Purpose: Test the 
   Owner:   Chi Jones
   Created: 10/25/2011

   History:
   Date:    Name    Description of change
   ================================================
   10/25/11 cjones        Created
   08/17/16 tlamson       Updated .una file to use Standard cal

   Supported Tester Models: XSeries and DMDx
   Required HW: one HSIO board
   Required Load Board: FVLB2 or PhoenixMainstreet (974-1337) with HSIO-PHX LOOPBACK FINGERBOARD (pn 974-1402)
   Required Load Board: FVLB2, PhoenixMainstreet
   Associated Adapter Board(s): using "FVLB2_2_Site"

   API's Tested:
    SERDES.SetDriveMode     
    SERDES.GetDriveMode
    SERDES.SetCompareMode
    SERDES.GetCompareMode
    SERDES.SetLoadMode 
    SERDES.GetLoadMode
    SERDES.SetCommonMode
    SERDES.GetCommonMode
    SERDES.SetJitterMode
    SERDES.GetJitterMode
        
   Instructions: run TestHsioPinModesHUT.ut on tester
     There should be no error messages. All tests must pass.

3. TestHsioLevelHUT.ut

   Purpose: Test HSIO levels
   Owner:   Ta-Wei Po
   Created: 10/25/2011

   History:
   Date:    Name    Description of change
   ================================================
   10/25/11 tpo        Created
   08/17/16 tlamson    Updated .una file to use Standard cal

   Supported Tester Models: XSeries and DMDx
   Required HW: one HSIO board
   Required Load Board: FVLB2 or PhoenixMainstreet (974-1337) with HSIO-PHX LOOPBACK FINGERBOARD (pn 974-1402)
   Required Load Board: FVLB2, PhoenixMainstreet  
   Associated Adapter Board(s): using "MyHsioAdapterBoard"

   API's Tested:
    SERDES.Connect
    SERDES.GetConstraints
    SERDES.GetEmphasis
    SERDES.GetEqualization
    SERDES.GetVcom
    SERDES.GetVih
    SERDES.GetVil
    SERDES.GetVob
    SERDES.GetVod
    SERDES.GetVref
    SERDES.Initialize
    SERDES.SetCommonMode
    SERDES.SetDriveMode
    SERDES.SetEmphasis
    SERDES.SetEqualization
    SERDES.SetVcom
    SERDES.SetVih
    SERDES.SetVihVil
    SERDES.SetVil
    SERDES.SetVob
    SERDES.SetVod
    SERDES.SetVref

   Instructions: run TestHsioLevelHUT.ut on tester
     There should be no error messages. All tests must pass.

4. TestHsioJitterHUT.ut

   Purpose: Test HSIO Jitter APIs
   Owner:   Chi Jones
   Created: 11/8/2011

   History:
   Date:    Name    Description of change
   ================================================
   11/8/11  CJ      Created - 
                    Currently the HUT functionally test the APIs,
                    but with no Jitter functional operations with hardware.
   08/17/16 tlamson Updated .una file to use Standard cal
   
   Supported Tester Models:  XSeries and DMDx
   Required HW: one HSIO board
   Required Load Board: FVLB2 or PhoenixMainstreet (974-1337) with HSIO-PHX LOOPBACK FINGERBOARD (pn 974-1402)
   Required Load Board: FVLB2, PhoenixMainstreet
   Associated Adapter Board(s): using "FVLB2_2_Site"

   API's Tested:
    SERDES.SetJitterAmplitude
    SERDES.GetJitterAmplitude
    SERDES.SetJitterFrequency
    SERDES.GetJitterFrequency
    SERDES.SetJitterWaveform
    SERDES.GetJitterWaveform

   Instructions: run TestHsioJitterHUT.ut on tester
     There should be no error messages. All tests must pass.

5. TestHsioEyeHUT.ut

   Purpose: Test HSIO EyeMeasure APIs
   Owner:   Ta-Wei Po 
   Created: 7/18/2012

   History:
   Date:    Name    Description of change
   ================================================
   7/18/12  TP      Created - 
                    Currently the HUT functionally test the APIs,
   11/19/12 TP      Added Jitter Amplitude optimization validation
                    plus loopback test with EyeMeasure
   03/22/13 TP      Tighten up the eyeMeasure test limit after the
                    recent SD fpga(rev 905) EyeMeasure algorithm enhancement. 
   07/12/22 azunino SPR187799 Updated so SYS.GenerateTrigger() is in context
                    of SYS.ConnectSyncRef() and SYS.DisconnectSyncRef()
                  
   Supported Tester Models: XSeries and DMDx
   Required HW: one HSIO board
   Required Load Board: FVLB2 or PhoenixMainstreet (974-1337) with HSIO-PHX LOOPBACK FINGERBOARD (pn 974-1402)
   Required Load Board: FVLB2,PhoenixMainstreet
   Associated Adapter Board(s): using "FVLB2_2_Site"

   API's Tested:

    SERDES.AddDataset 
    SERDES.AddMatchWord 
    SERDES.Connect 
    SERDES.ConnectTrigger 
    SERDES.DefineDataset 
    SERDES.DefineSequence 
    SERDES.DeleteAllSequences 
    SERDES.DeleteAllWaveforms 
    SERDES.Disconnect 
    SERDES.DisconnectTrigger 
    SERDES.EndSequence 
    SERDES.ReadAlarms 
    SERDES.ReadCounter
    SERDES.ReadEyeMeasureResult
    SERDES.ReadStatus
    SERDES.SetJitterAmplitude
    SERDES.SetJitterFrequency
    SERDES.SetJitterMode
    SERDES.SetJitterWaveform
    SERDES.SetTimeout 
    SERDES.SetupEyeMeasure
    SERDES.Start 
    SERDES.Stop 
    SERDES.WaitForSequenceResult

   Instructions: run TestHsioEyeHUT.ut on tester
   There should be no error messages. All tests must pass.

AUT's
-----
None
