
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. systemPhxHUT.ut

   Purpose: Test all SYSTEM APIs on DMDx SDU and THCTL, including defaults
   Owner:   David Lam
   Created: 10/01/2011

   History:
   Date:    Name       Description of change
   ================================================
   07/12/22 azunino    Added test coverage to SyncReferences for connecting
                       two different SyncRefs with the same pin-based SourcePin
                       and DestinationPins in a SyncTable. See: SPR187799.
   08/17/16 tlamson    Updated .una file to use Standard cal
   11/09/14 tlamson    Replace SetupEntryObject with UnitTestSetupObjects.
   09/03/14 dlam       Allow DMM34401A or DMM3458A as system DMM Slot208.DMM_1
   09/02/14 dlam       DMM as slot/channel resource; cleanup TODOs in README
   11/18/13 aday       Removed InventoryUnitPresent tests.
   10/23/13 mmkhitar   SPR146065 Added test for ReadDUTBoardInfo and
                       WriteDUTBoardInfo API's, which are intended to
                       read/write to EEPROM(type: 2byte addressing) user apace
   10/24/12 jabbate    Removed the execution of the utso from the UT framework.
                       It was causing failures when running the secomd time
                       without doing an EOT/SOT. See: SPR145255.
   10/19/12 asawaya    SPR141918 Added support for SYS.ConfigDUTBus pinless. 
                       Also Added data Array testing for pinless
                       SYS.WriteDUTBus and SYS.ReadDUTBus
   01/26/12 dlam       SPR140052: +5V, +15V and -15V are turned on
                       whenever Mainstreet diag loadboard is accessed,
                       thus turn them off after its access.
   10/28/11 athongkh   SPR138454: Added a test on DUT power initializtion.
   10/21/11 athongkh   SPR138454: Updated the DUTPower test in systemPhxHUT not
                       to call connectSimLoadboard since the SDU fingerboard is
                       required on tester hardware. It is called in simulator
                       only to fake the loadboard present. Added more tests
                       to test redundant checking.
   10/11/11 dbaghdas   SPR137332: updated *.una file
   10/01/11 dlam       Creation of README.txt

   Supported Tester: DMDx
   Required HW: 1 SDU, 1 VIS16, DMM system meter

   Supported Tester Models: PHX
   Required Load Board: 
     for DMDx = DMDx_EEPROM_Jig(with 2byte addressing eeprom) - 974-1505,
     for DxV(Vtap) = DxV_EEPROM_Jig(with byte addressing eeprom) - 974-1713,
     Diag loadboard (example part# 974-1337-00-CA) with 
     SDU fingerboard (example part# 974-1391-00-AA)
   Associated Adapter Board(s): using "my_lb"

   API's Tested:
     ExtendedValidation
     NegativeTestsDutPower (EUT only)
     NegativeTestsInventory (EUT only)
       SYS.ReadDUTBoardInfo(DUTBoardIDPromS)
     NegativeTestsSyncReferences (EUT only)
       SyncTable with invalid Power Pin as Source
       SyncTable with invalid Cbit Pin as Source
       SyncTable with invalid Power Pin as Destination
       SyncTable with invalid Cbit Pin as Destination
       SYS.GenerateTrigger(Pins),
       SYS.ReadTriggerState(Pins, SimulatedData),
       SYS.ClearTrigger(Pins),
     DUTPower
       SYS.TestHeadPowered()
       SYS.SocketAdapterPowered()
       SYS.EnableDUTPower(Pins)
       SYS.ReadDUTPowerStatus(Pins)
       SYS.DisableDUTPower(Pins)
     Inventory
       SYS.TesterSimulated()
       SYS.TestHeadPowered() tested in DUTPower
       SYS.SocketAdapterPresent()
       SYS.SocketAdapterPowered() tested in DUTPower
       SYS.ReadSocketAdapterInfo(Component)
       SYS.GetTesterOS()
       SYS.GetTestHeadType()
       SYS.GetStatementName()
       SYS.GetSoftwareBin()
       SYS.GetProgramContext()
       SYS.GetTesterName()
       SYS.GetProgramFileName()
       SYS.GetProgramPath()
       SYS.ModuleIMAMode()
       SYS.IMAHost()
       SYS.GetNumberOfIMAModules()
       SYS.GetIMAModuleNumber()
     SyncReferences
       SYS.ConnectSyncRef(Pins, SyncRef),
       SYS.DisconnectSyncRef(Pins)
       SYS.GenerateTrigger(Pins),
       SYS.ReadTriggerState(Pins, SimulatedData),
       SYS.ClearTrigger(Pins),

     DutBus   Refer to section 6. systemPhxDutBusHUT.ut

     SystemCallback
     
     READ_WRITE_DUT_BOARD_USER_SPACE
	   SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN)
	   SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, data, simulatedData)
	   SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, count, dataS1D, simulatedDataS1D)
	   SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, address, data)
	   SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, address, dataS1D)
     

   Instructions:
     Make sure SDU fingerboard loadboard is docked and NOT connect to Main Street diag loadboard (required for floating SDUSYNC loopback)
     Connect the DMM system meter and turned it ON, set terminals: REAR; 
     run systemPhxHUT.ut on tester
     There should be no error messages. All tests must pass.
     Following are debug options:
     'setenv PHX_DEBUG' adds many helpful debug printouts.

2. systemPhxSeqHUT.ut

   Purpose: Test all Sequencer APIs on DMDx SDU and VIS16
   Owner:   Thomas Lamson
   Created: 10/01/2011

   History:
   Date:    Name       Description of change
   ================================================
   10/01/11 dlam       Creation of README.txt
   10/07/11 tlamson    Updated Required HW, Required Load Board, API's Tested, and Instructions
   01/26/12 tlamson    Added TEST(WaitForStatusItem) for waitForTag with HwStatus::ItemPtr.
                       Added systemPhxSeqLIB.err to allow negative testing.
                       Enabled some, now functional, disabled tests for VI.ReadMeasureAverage.
                       Removed some unused variables.
                       Corrected SequenceSyncTest description below.
   02/27/12 tlamson    Added TEST(WaitForStatusItem2Seq) to test CJump fix.
   08/14/13 tlamson    Added tests for additional permutations of 
                       SEQ.QueueDelay(string, float) and SEQ.Wait(string).
   01/13/14 tlamson    Fixed a bug in WaitForStatusItem2Seq introduced by SPR148859.
                       Improved exception handling for the case where SEQ.BeginRecording()
                       is called and an exception is thrown before SEQ.EndRecording() is called.
   07/18/14 tlamson    Updated EUT negative test for behavior change: out of range timeout error only occurs for SEQ.WaitForTrigger().
                       Moved negative tests in TEST(ContextTimeWithHW1) into TEST(NegContextTime) which is only run in the EUT.
                       Note TEST(ContextTimeWithHW1) was introduced 12-05-2013 but HUT was not submitted to SQA.
   11/25/14 tlamson    Added TEST(SeqGetLastEvent) to validate UTL_DRIVER_MANAGER::GetLastEvent().
                       Revised WaitForStatusItem() to validate UTL_DRIVER_MANAGER::GetLastEvent().
   05/22/15 tlamson    Add TEST(DSeqMicroSecDelayWithHW)
                       Add TEST(DSeqMicroSecDelayWithoutHW)
                       Add TEST(NegDSeqMicroSecDelay)
                       Remove/revise duplicated tests.
                       Remove unused objects and variables.
   04/04/16 tlamson    Revise Test(WaitForStatusItem) to verify changes made via SPR161911.
   05/10/16 tlamson    Add TEST(SeqIsRedundant) to validate IsRedundant methods when a sequence is recorded.
   05/11/16 tlamson    Add TEST(WaitForStatusItemUsDelay) to validate DSeqMicroSecDelay::wait()
   08/01/16 nvaghars   Removed "hdviPin" and "dspAwgPins" pins from "UT_Adapterboard1". SPR163330
		       Removed "UT_Adapterboard2". The adapterboard isn't used.
   08/17/16 tlamson    Updated .una file to use Standard cal
   12/13/16 tlamson    Updated to work on DxV (VTAP)

   Supported Tester: DMDx, DxV
   Required HW: 1 SDU, 1 VIS16

   Supported Tester Models: PHX
   Required Load Board: none
     Associated Adapter Board(s): using "UT_Adapterboard1"

   API's Tested:
      NegSeqDelete (EUT only)
          SEQ.BeginRecording(string);
          SEQ.Delete(string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.QueueDelay(string,float);
          SEQ.SetTimeout(float);
          SEQ.Start(string);

      NegSeqTime (EUT only)
          SEQ.BeginRecording(string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.QueueDelay(string, float)
          SEQ.SetTimeout(float)
          SEQ.Start(string)
          SEQ.Wait()
          SEQ.Wait(float);
          SEQ.Wait(string)

      NegSeqFlow (EUT only)
          SEQ.BeginRecording(string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.QueueDelay(string, float);
          SEQ.SetTimeout(float);
          SEQ.Start(string
          SEQ.Stop();
          SEQ.Wait();

      SeqPersistsAcrossTests1
          SEQ.BeginRecording(string);
          SEQ.EndRecording();
          SEQ.SetTimeout(float);
          SEQ.Wait(float);
          VI.SetClampsI (pin, float, float);

      SeqPersistsAcrossTests2
          SEQ.DeleteAll();
          SEQ.SetTimeout(float);
          SEQ.Start(string);
          SEQ.Stop();
          SEQ.Wait();

      SeqDelete
          SEQ.BeginRecording(string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.SetTimeout(float)
          SEQ.Wait(float);
          VI.SetClampsI (pin, float, float);

      SeqTimeWithoutHW
          SEQ.BeginRecording(string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.GetTimeout());
          SEQ.QueueDelay(string, float);
          SEQ.SetTimeout(float);
          SEQ.Start(string);
          SEQ.Stop();
          SEQ.Stop();
          SEQ.Wait();
          SEQ.Wait(float);
          SEQ.Wait(string);

      SeqTimeWithHW
          SEQ.BeginRecording(string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.GetTimeout());
          SEQ.QueueDelay(string, float);
          SEQ.SetTimeout(float);
          SEQ.Start(string);
          SEQ.Stop();
          SEQ.Wait()
          SEQ.Wait(float);
          SEQ.Wait(string);
          VI.SetClampsI (pin, float, float);

      SeqQueueWaitWithoutHW
          SEQ.BeginRecording (string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.QueueDelay(string, float);
          SEQ.SetTimeout(float);
          SEQ.Start(string);
          SEQ.Stop();
          SEQ.Wait(string);
          SEQ.Wait();

      SeqQueueWaitWithHW
          SEQ.BeginRecording (string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.QueueDelay(string, float);
          SEQ.SetTimeout(float);
          SEQ.Start(string);
          SEQ.Stop();
          SEQ.Wait(string);
          SEQ.Wait();
          VI.SetClampsI (pin, float, float);

      SeqFlowWithoutHW
          SEQ.BeginRecording(string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.GetTimeout()); // default
          SEQ.QueueDelay(string, float);
          SEQ.SetTimeout(float);
          SEQ.Start(string);
          SEQ.Stop();
          SEQ.Wait();

      SeqFlowWithHW
          SEQ.BeginRecording(string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.GetTimeout()
          SEQ.QueueDelay(string, float);
          SEQ.SetTimeout(float);
          SEQ.Start(string);
          SEQ.Stop();
          SEQ.Wait()
          VI.SetClampsI (pin, float, float);

      SeqCachedTime
          SEQ.BeginRecording(string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.GetTimeout()); // default
          SEQ.QueueDelay(string, float);
          SEQ.SetTimeout(float);
          SEQ.Start(string);
          SEQ.Stop();
          SEQ.Wait()
          SEQ.Wait(float);
          SEQ.Wait(string);
          VI.SetClampsI (pin, float, float);

      SequenceWait
          SEQ.BeginRecording(string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.GetTimeout()
          SEQ.QueueDelay(string, float);
          SEQ.SetTimeout(float);
          SEQ.Start(string);
          SEQ.Stop();
          SEQ.Wait();
          SEQ.Wait(float);
          SEQ.Wait(string);
          VI.SetClampsI (pin, float, float);

      SeqFVMV
          SEQ.BeginRecording (string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.SetTimeout(float);
          SEQ.Start(string);
          SEQ.Stop();
          SEQ.Wait();
          SEQ.Wait(measureDelay);
          VI.ClearMeasurements(pin);
          VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);
          VI.Disconnect (pin);
          VI.ForceV (pin, float);
          VI.ForceV (pin, float);
          VI.ForceV(pin, float);
          VI.Gate (pin, VI_GATE_OFF_LOZ);
          VI.Gate(pin, VI_GATE_ON);
          VI.GetForceV (pin);
          VI.ReadMeasureAverage (pin, measres, float);
          VI.SetBandwidthV(pin, VI_COMP_MIN_OVERSHOOT, float);
          VI.SetClampsI(pin,float);
          VI.SetMeasureDelay(pin, measureDelay);
          VI.SetMeasureIRange(pin, float);
          VI.SetMeasureSamples(pin, float);
          VI.SetMeasureVRange(pin, float);
          VI.StartMeasure (pin, VI_MEASURE_V, VI_MEASURE_AVERAGE);

      SequenceSyncTest0
          SEQ.BeginRecording(string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.GetTimeout()
          SEQ.SetTimeout(startTimeout);
          SEQ.Start(string);
          SEQ.Stop();
          SEQ.Wait();
          VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
          VI.Disconnect(pin);
          VI.ForceV    (pin, float);
          VI.ForceV (pin, float);
          VI.Gate (pin, VI_GATE_OFF_LOZ);
          VI.Initialize(pin);
          VI.SetClampsI(pin, float, float);

      SequenceSyncTest<0-7> // Test various permutations of number of channels, SEQ.Wait() and VI Measure. 
          SEQ.BeginRecording(string);
          SEQ.DeleteAll();
          SEQ.EndRecording();
          SEQ.GetTimeout()
          SEQ.QueueDelay(string, float);
          SEQ.SetTimeout(float);
          SEQ.Start(string);
          SEQ.Stop();
          SEQ.Wait();
          SEQ.Wait(float);
          SEQ.Wait(string);
          VI.ClearMeasurements(pin);
          VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);
          VI.Disconnect(pin);
          VI.ForceV(pin, float);
          VI.Gate(pin, VI_GATE_ON);
          VI.Initialize(pin);
          VI.ReadMeasureAverage(pin, SamplesAvg, float);
          VI.SetBandwidthV(pin, VI_COMP_MIN_OVERSHOOT, float);
          VI.SetClampsI (pin, float, float);
          VI.SetMeasureDelay(pin, measureDelay);
          VI.SetMeasureIRange(pin, float);
          VI.SetMeasureSamples(pin, NUM_SAMPLES);
          VI.SetMeasureVRange(pin, float);
          VI.StartMeasure (pin, VI_MEASURE_V, VI_MEASURE_AVERAGE);

      WaitForStatusItem // Test various permutations with and without a sequencer and other control parameters
         SEQ.BeginRecording(string);
         SEQ.DeleteAll();
         SEQ.EndRecording();
         SEQ.SetTimeout(float);
         SEQ.Start(string);
         SEQ.Stop();
         SEQ.Wait();
         SEQ.Wait(float);
         VI.ClearMeasurements(pin);
         VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);
         VI.Disconnect (pin);
         VI.ForceV(pin, float);
         VI.Gate(pin, VI_GATE_OFF_LOZ);
         VI.Gate(pin, VI_GATE_ON);
         VI.ReadMeasureAverage(pin, SamplesAvg, float);
         VI.SetBandwidthV(pin, VI_COMP_MIN_OVERSHOOT, float);
         VI.SetClampsI(pin, float);
         VI.SetMeasureDelay(pin, float);
         VI.SetMeasureIRange(pin, float);
         VI.SetMeasureSamples(pin, int);
         VI.SetMeasureVRange(pin, float);
         VI.StartMeasure(pin, VI_MEASURE_V, VI_MEASURE_AVERAGE);

   Instructions:
     run systemPhxSeqHUT.ut on tester
     There should be no error messages. All tests must pass.

3. systemPhxSyncHUT.ut

   Purpose: Test Sequencer and System Sync APIs on Phoenix SDU and AWGHSB/DIGHSSB
   Owner:   David Lam
   Created: 10/01/2011

   History:
   Date:    Name       Description of change
   ================================================
   10/01/11 dlam       Creation of README.txt
   10/07/11 tlamson    Disabled failing TriggerIntoSequence
   02/22/12 tlamson    Added/modified data sequencer SyncRef tests.
   02/29/12 tlamson    Disabled intermittant TEST(TriggerIntoSequenceWithoutHW).
                       This tests an atypical usage: Calling SEQ.WaitForTrigger 
                       without identifying a hardware sequencer. 
                       It is sensitive to CPU scheduling variations and has been disabled.
                       The typical usage is tested in TEST(TriggerIntoSequenceWithHW)
                       and is left enabled.
   07/10/15 tlamson    Added 1 VIS16 to required HW. 
                       Changed Required load board to none.
                       Added some breakpoints and debug statements to the test.
   08/14/13 tlamson    Added VIS16 to required HW (actually required since 02/22/12
                       for Sequencer tests).
   04/04/16 tlamson    Add validation that recorded data sequence
                       can be used after EOT for SPR161183.
   08/17/16 tlamson    Updated .una file to use Standard cal
   11/18/16 tlamson    Updated Supported Tester to say not supported on DxV (VTAP)
   09/07/22 azunino    Moved SYS.ReadTriggerState() after SYS.ConnectSyncRef() so the
                       SYSTRIGIN pin is properly connected and in context. See SPR188333.

   Supported Tester: DMDx (not supported on DxV (VTAP))
   Required HW: 1 SDU, 1 AWGHSB, 1 DIGHSB, 1 VIS16

   Required Load Board: none for normal execution.
     Note: For debug Use AWGHSB connected (loopback) to DIGHSB.
   Associated Adapter Board(s): using "my_lb"

   API's Tested:
     CpuTriggerOutMultiple
       SYS.ConnectSyncRef(Pins, SyncRef),
       SYS.DisconnectSyncRef(Pins)
       SYS.GenerateTrigger(Pins),
     TriggerOutFromSequenceWithoutHW
       SYS.ConnectSyncRef(Pins, SyncRef),
       SYS.DisconnectSyncRef(Pins)
       SYS.GenerateTrigger(Pins),
       SEQ.SetTimeout();
       SEQ.Wait();
       SEQ.BeginRecording(String);
       SEQ.EndRecording();
       SEQ.Start(String);
       SEQ.Stop();
     TriggerIn
       SYS.ConnectSyncRef(Pins, SyncRef),
       SYS.DisconnectSyncRef(Pins)
       SYS.ReadTriggerState(Pins, SimulatedData),
       SYS.ClearTrigger(Pins),
     TriggerOutFromSequenceWithHW
       SYS.ConnectSyncRef(Pins, SyncRef);
       SYS.DisconnectSyncRef(Pins);
       SYS.GenerateTrigger(Pins);
       SEQ.SetTimeout();
       SEQ.Wait();
       SEQ.BeginRecording(String);
       SEQ.EndRecording();
       SEQ.Start(String);
       SEQ.Stop();
     TriggerIntoSequenceWithHW
       SEQ.BeginRecording(String);
       SEQ.EndRecording();
       SEQ.SetTimeout(float);
       SEQ.Start(String);
       SEQ.Stop();
       SEQ.Wait();
       SEQ.Wait(float);
       SEQ.WaitForTrigger(Pin);
       SYS.ClearTrigger(Pin);
       SYS.ConnectSyncRef(Pin, String);
       SYS.ReadTriggerState(trigInPin, SimulatedData);

   Instructions:
     Make sure AWGHSB is connected to DIGHSB
     run systemPhxSyncHUT.ut on tester
     There should be no error messages. All tests must pass.
     Following are debug options:
     'setenv PHX_DEBUG' adds many helpful debug printouts.


4. systemPhxABusHUT.ut

   Purpose: Test the ABus/ CalBus connection
   Owner: Asawaya  
   Created: 10/01/2011

   History:
   Date:    Name       Description of change
   ================================================
   10/20/11 asawaya       Creation of README.txt
   08/17/16 tlamson       Updated .una file to use Standard cal
   12/07/16 asawaya       Updated Supported Tester to say not supported on DxV (VTAP)

   Supported Tester: DMDx  (not supported on DxV (VTAP))
   Required HW: 1 SWGHSB, 1 DIGHSB,

   Supported Tester Models: PHX
   Required Load Board: none
     Associated Adapter Board(s): using "my_lb"

   API's Tested:
     CalibrationBusAndAnalogBus
       SYS.Connect(Pins1, Path1, Mode1, Pins2, Path2, Mode2)
       SYS.Disconnect(Pins1, Pins2)

   Instructions:
     run systemPhxSeqHUT.ut on tester
     There should be no error messages. All tests must pass.

5. systemPhxDmmHUT.ut

   Purpose:  Obsolete - Removed
   Owner:   Asawaya
   Created: 10/01/2011

   History:
   Date:    Name       Description of change
   ================================================
   10/20/11 asawaya       Creation of README.txt
   10/26/11 jpridham      Add SYS.GetConnectState to list of tested API
   09/05/13 bwhite        This test has been replaced by dmm34401aHUT
                          and dmm3458aHUT.



6. systemPhxDutBusHUT.ut

   Purpose:  The purpose of this HUT is to test Dut Bus functions. Currently it only supports the Parallel bus
   Owner:   Asawaya
   Created: 03/26/2012

   History:
   Date:    Name       Description of change
   ================================================
   03/26/12 asawaya       Creation of README.txt
   08/17/16 tlamson       Updated .una file to use Standard cal
   12/07/16 asawaya       Updated skips DUTBUS IO on DxV (VTAP)

   Supported Tester: DMDx, DxV
   Required HW: 1 SDU on slot 0. 

   Supported Tester Models: PHX
   Required Load Board: 
     for DMDx = DMDx EEPROM JIG (Part# 974-1505-00) finger card installed on slot 0.
     for DxV(Vtap) = DMDx EEPROM JIG (Part# 974-1713-00) finger card installed on slot 0.
 
     Associated Adapter Board(s): using "my_lb" for DMDx, and my_lb_vtap for VTAP. 
     The code will load the right adapter board depending on system type automatically.

   API's Tested:
     ExtendedValidation (Not tested yet)
     NegativeTestsDutPower (EUT only)
       SYS.WriteDUTBus invalid address
       SYS.WriteDUTBus invalid data
       SYS.WriteDUTBus invalid task/data
       SYS.ReadDUTBus invalid address
       SYS.ReadDUTBus invalid task/data
       SYS.WriteDUTBus invalid bus instance (pinless)
       SYS.WriteDUTBus invalid Data (pinless)
       SYS.ReadDUTBus invalid bus instance (pinless)
       SYS.ReadDUTBus invalid Address (pinless)

     DUTBUS_IO
       SYS.ConfigDUTBus(i2cPin, Config)
       SYS.ConfigDUTBus(SYS_BUS_I2C, busInstance, Config)
       SYS.WriteDUTBus(ioPin, address, writeData)
       SYS.WriteDUTBus(i2CPin, address, data)
       SYS.WriteDUTBus(i2cPin, address, writeDataArr)
       SYS.ReadDUTBus(ioPin, address, readData, expectedData)
       SYS.ReadDUTBus(i2cPin, address, readData, expectedData)
       SYS.ReadDUTBus(i2cPin, address, dataCountS, readDataArr, expectedDataArr)
       SYS.WriteDUTBus(SYS_BUS_PARALLEL, busInstance, address, writeDataS)
       SYS.WriteDUTBus(SYS_BUS_I2C, busInstance, address, writeDataS)
       SYS.WriteDUTBus(SYS_BUS_I2C, busInstance, address, writeDataS1D)
       SYS.ReadDUTBus(SYS_BUS_PARALLEL, busInstance, address, readDataS, expectedDataS)   
       SYS.ReadDUTBus(SYS_BUS_I2C, busInstance, address, readDataS, expectedDataS)
       SYS.ReadDUTBus(SYS_BUS_I2C, busInstance, address, dataCountS, readDataS1D, expectedDataS1D)

   Instructions:
     run systemPhxDutBusHUT.ut on tester using the DMDx Jig (See above for the LoadBoard requirements).
     There should be no error messages. All tests must pass.

7. systemPhxSeqSyncHUT.ut

   Purpose: Test Sequencer and System Sync APIs on DMDx with GX1
   Owner:   Tom Lamson
   Created: 03/23/2016

   History:
   Date:    Name       Description of change
   ================================================
   03/23/16 tlamson    Initial version
   11/21/17 tlamson    Added 0.01 second wait after starting the sequence and before sending the trigger.

   Supported Tester: DMDx, DxV
   Required HW: 1 GX1
   Required Load Board: No loadboard is required, if a loadboard is installed the test will still pass

   API's Tested:
    SYS.GenerateTrigger()
    SEQ.WaitForTrigger()

   API's used in support of the tests: 
    DIGITAL.SetDriveMode ()
    SEQ.BeginRecording()
    SEQ.EndRecording()
    SEQ.SetTimeout()
    SEQ.Start()
    SEQ.Stop()
    SEQ.Wait()
    SYS.ClearTrigger()
    SYS.ConnectSyncRef()
    SYS.ReadTriggerState()

   Instructions:
     run systemPhxSeqSyncHUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
