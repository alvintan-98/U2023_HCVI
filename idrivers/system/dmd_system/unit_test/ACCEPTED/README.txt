
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. dmd_systemHUT.ut

   Purpose: Test all SYSTEM APIs on Diamond DIBU, including defaults
   Owner:   Mikhail Popov
   Created: 02/26/2010

   History:
   Date:    Name       Description of change
   ================================================
   09/13/11 tlamson    Renamed *SocketAdapter* to *DUTBoard*.
		       Clarify loadboard requirements.

   06/16/10 dlam       wait for all delays instead of arbitrary usleep

   06/14/10 kbasque    Removed the reference to SyncRefEndInfoStruct in the
                       SystemBifTests and the commented out Syncref tests.
                       These tests are redundant since the generic driver unit
                       test checks them.

   06/11/10 mpopov     Added tests for
                         SYS.SocketAdapterPresent(),
                         SYS.ReadSocketAdapterInfo(),
                         SYS.ConfigDUTBus(),
                         SYS.WriteDUTBus(),
                         SYS.ReadDUTBus()
                       API functions.
                         
   06/11/10 mpopov     Removed unnecessary isSim() checks before
                       SYS.ReadDUTPowerStatus() calls in DUTPower test.
                        
   06/01/10 mpopov     Added tests for
                         SYS.ClearTrigger(),
                         SYS.GenerateTrigger(),
                         SYS.ReadTriggerState(),
                         SYS.ConnectSyncRef(),
                         SYS.DisconnectSyncRef()
                       API functions.
                       
   05/31/10 mpopov     Added test for SYS.TestHeadPowered() and 
                       SYS.SocketAdapterPowered()
   
   05/27/10 mpopov     Fixed "UOD: dmd_systemHUT returns a pass to QAF
                       even when it fails". ERT #129511
                       
   04/26/10 mpopov     Added extended validation for all pins.
   
   04/20/10 mpopov     Added missed checking modes for SYS.Connect()
                       and DMM.SetMeasureMode(). SPR #128717

   02/26/10 mpopov     Created and modified dmd_systemHUT.

   Supported Tester: Diamond
   Required HW: DIBU board on slot 10; Agilent DC34401A meter

   Supported Tester Models: D10
   Required Load Board: AC-CAL LoadBoard with EEPROM and DIBPRESENT bit tied to ground.
     Associated Adapter Board(s): using "my_lb"

   API's Tested:
     DUT Power Control
       SYS.EnableDUTPower(Pins)
       SYS.ReadDUTPowerStatus(Pins)
       SYS.DisableDUTPower(Pins)
     System Information 
       SYS.TesterSimulated()
       SYS.TestHeadPowered()
       SYS.DUTBoardPresent()
       SYS.DUTBoardPowered()
       SYS.ReadDUTBoardInfo(IDProm)
       SYS.GetTesterName()
       SYS.GetProgramFileName()
       SYS.GetTesterOS()
       SYS.GetTestHeadType()
       SYS.GetProgramPath()
       SYS.GetStatementName()
       SYS.GetSoftwareBin()
     Sync References
       SYS.ConnectSyncRef(Pins, SyncRef),
       SYS.DisconnectSyncRef(Pins)
       SYS.GenerateTrigger(Pins),
       SYS.ReadTriggerState(Pins, SimulatedData),
       SYS.ClearTrigger(Pins),
     Calibration and Analog Buses
       SYS.Connect(Pins1, Path1, Mode1, Pins2, Path2, Mode2)
       SYS.GetConnectState(Pins)
       SYS.Disconnect(Pins1, Pins2)
     DUT Bus Access
       SYS.ConfigDUTBus(Pin, ConfigInfo),
       SYS.WriteDUTBus(Pin, Address, Data),
       SYS.ReadDUTBus(Pin, Address, Data, SimulatedData)
     DMM Access
       DMM.Initialize(pin)
       DMM.SetMeasureMode(pin, Mode)
       DMM.GetMeasureMode(pin)
       DMM.SetMeasureSamples(pin, Samples)
       DMM.GetMeasureSamples(pin)
       DMM.Measure(Pin, Range, Resolution, Result, SimulatedValue)
       DMM.GetMeasureRange(pin)
       DMM.GetMeasureResolution(pin)

   Instructions: Connect the DC34401A meter and turned it ON, set terminals: REAR; 
       run dmd_systemHUT.ut on tester
       There should be no error messages. All tests must pass.

AUT's
-----
None
