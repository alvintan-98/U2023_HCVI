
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
   08/17/16 tlamson    Updated .una file to use Standard cal
   11/09/14 TL         Replace SetupEntryObject with UnitTestSetupObjects.
   11/18/13 aday       Removed InventoryUnitPresent tests.
   10/23/13 mmkhitar   SPR146065 Added test for ReadDUTBoardInfo and WriteDUTBoardInfo API's, 
                       which are intended to read/write to EEPROM(both type: 1byte and 2byte addressing) user psace 
   10/12/12 asawaya    SPR141918 Added support for the I2C DutBus. Also changed the ReadDUTBoardInfo 
                       to use the DMD_EEPROM_Jig instead of the DCCal loadBoard.
                       Added support for SYS.ConfigDUTBus pinless. 
                       Also Added data Array testing for pinless SYS.WriteDUTBus and SYS.ReadDUTBus.
   10/01/12 asawaya    Added Dpin voltage force (2.5v, 4v)to the Dmm voltage measurement in dmd_systemBusConnectHUT.
   04/12/12 dlam       SPR141895 fix sync, cleanup, remove dpin due to sync control clash with dibu
   04/03/12 asawaya    Moved the Connect and DMM to dmd_systemBusConnectHUT
   02/22/12 smardiya   Added test for DisconnectAll() API
   11/16/11 asawaya    Added test for Dpin96 PPMU connection to DMM.
                       SYS.Connect (...SYS_VI_MODE_LOCAL)

   11/15/11 jabbate    Changed expected values for ReadDUTBoardInfo for ACCAL3 LB after being programmed correctly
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
   Required HW: DIBU board on 10th slot, a VIS16 on any other slot

   Supported Tester Models: D10
   Required Load Board:	DMD_EEPROM_Jig(with 1byte or 2byte addressing eeprom)   , 974-1506.
     Associated Adapter Board(s): using "my_lb"

   API's Tested:
     ExtendedValidation
     NegativeTestsDutPower (EUT only)
     NegativeTestsInventory (EUT only)
     NegativeTestsSyncReferences (EUT only)
     NegativeTestsDUTBus (EUT only)
     NegativeTestsDutPower (EUT only)
     NegativeTestsDutPower (EUT only)
     DUTPower
       SYS.TestHeadPowered()
       SYS.DUTBoardPowered()
       SYS.ReadDUTPowerStatus(Pins)
       SYS.EnableDUTPower(Pins)
       SYS.DisableDUTPower(Pins)
     Inventory
       SYS.TesterSimulated()
       SYS.DUTBoardPresent()
       SYS.ReadDUTBoardInfo(IDProm)
       SYS.GetTesterName()
       SYS.GetTesterOS()
       SYS.GetTestHeadType()
       SYS.GetStatementName()
       SYS.GetSoftwareBin()
       SYS.GetProgramContext()
       SYS.GetProgramFileName()
       SYS.GetProgramPath()
       SYS.ModuleIMAMode()
       SYS.IMAHost()
       SYS.GetNumberOfIMAModules()
       SYS.GetIMAModuleNumber()
     SyncReferences
       SYS.ConnectSyncRef(Pins, SyncRef),
       SYS.GenerateTrigger(Pins),
       SYS.ReadTriggerState(Pins, SimulatedData)
       SYS.ClearTrigger(Pins),
       SYS.DisconnectSyncRef(Pins)
     DUTBus (I2C only)
       SYS.ConfigDUTBus(i2cPin, Config) 
       SYS.ConfigDUTBus(SYS_BUS_I2C, busInstance, Config) 
       SYS.WriteDUTBus(i2CPin, address, data) 
       SYS.WriteDUTBus(i2cPin, address, writeDataArr) 
       SYS.ReadDUTBus(i2cPin, address, readData, expectedData) 
       SYS.ReadDUTBus(i2cPin, address, dataCountS, readDataArr, expectedDataArr)
       SYS.WriteDUTBus(SYS_BUS_I2C, busInstance, address, writeDataS)
       SYS.WriteDUTBus(SYS_BUS_I2C, busInstance, address, writeDataS1D)
       SYS.ReadDUTBus(SYS_BUS_I2C, busInstance, address, readDataS, expectedDataS)
       SYS.ReadDUTBus(SYS_BUS_I2C, busInstance, address, dataCountS, readDataS1D, expectedDataS1D)
	READ_WRITE_DUT_BOARD_USER_SPACE
	   SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN)
	   SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, data, simulatedData)
	   SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, count, dataS1D, simulatedDataS1D)
	   SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, address, data)
	   SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, address, dataS1D)

   Instructions:
       run dmd_systemHUT.ut on tester
       There should be no error messages. All tests must pass.

2. dmd_systemBusConnectHUT.ut

   Purpose: Test the Analog bus and DMM, including defaults
   Owner:   Adel Sawaya
   Created: 04/03/2012

   History:
   Date:    Name       Description of change
   ================================================
   08/17/16 tlamson    Updated .una file to use Standard cal
   09/03/14 dlam       Allow DMM34401A or DMM3458A as system DMM Slot208.DMM_1
   04/03/12 asawaya    Created dmd_systemBusConnectHUT and moved Analog Buses and DMM from dmd_systemHUT.

   Supported Tester: Diamond
   Required HW: DIBU board on slot 10; Agilent DC34401A meter and a DPIN96.

   Supported Tester Models: D10
   Required Load Board: None.
     Associated Adapter Board(s): using "my_lb"

   API's Tested:
     CalBusAbus
       SYS.Connect(Pins1, Path1, Mode1, Pins2, Path2, Mode2)
       SYS.GetConnectState(Pins)
       SYS.Disconnect(Pins1, Pins2)
     DMM
       DMM.Initialize(pin)
       DMM.SetMeasureMode(pin, Mode)
       DMM.GetMeasureMode(pin)
       DMM.SetMeasureSamples(pin, Samples)
       DMM.GetMeasureSamples(pin)
       DMM.Measure(Pin, Range, Resolution, Result, SimulatedValue)
       DMM.GetMeasureRange(pin)
       DMM.GetMeasureResolution(pin)
TODO not tested       DMM.MeasurePower
TODO not tested       DMM.GetPowerFrequency
TODO not tested       DMM.GetPowerLevel

   Instructions: Connect the DC34401A meter and turned it ON, set terminals: REAR;
       run dmd_systemBusConnectHUT.ut on tester
       There should be no error messages. All tests must pass.

3. dmd_system_2ByteEEPromHUT.ut

   Purpose: Test ID EEPROM read interface
   Owner:   Jim Abbate
   Created: 01/03/2014

   History:
   Date:    Name       Description of change
   ================================================
   08/17/16 tlamson    Updated .una file to use Standard cal
   01/03/14 jabbate    Created.

   Supported Tester: Diamond D10
   Required Load Board:  DMD_EEPROM_Jig (with 1byte or 2byte addressing eeprom), 974-1506,
       installed on the DIBU.

   API's Tested:
     Inventory
       SYS.TesterSimulated()
       SYS.DUTBoardPresent()
       SYS.ReadDUTBoardInfo(IDProm)
     READ_WRITE_DUT_BOARD_USER_SPACE
       SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN)
       SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, data, simulatedData)
       SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, count, dataS1D, simulatedDataS1D)

   Instructions:
       run dmd_system_2ByteEEPromHUT.ut on tester
       There should be no error messages. All tests must pass.
       Although the test name is dmd_system_2ByteEEPromHUT, the test should
       pass with either the 1-byte or 2-byte EEPROM jig.


AUT's
-----
None
