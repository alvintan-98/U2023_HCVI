//-----------------------------------------------------------------------------
// dmd_systemLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the dmd_system driver.
// Requires a tester with at least 1 DIBU boards, in order to pass.
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("DIBU_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " " << padding << std::endl;
    }
  }
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  DumpDebug0("ExtendedValidation");
  char const drivername[] = "dmd_system";
  int hwType;

  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DIBUF24V");
  UTL_AddValidationTypes("pinF24", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DIBUP12V");
  UTL_AddValidationTypes("pinP12", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DIBUP5V");
  UTL_AddValidationTypes("pinP5", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DIBUN5V");
  UTL_AddValidationTypes("pinN5", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DIBUR5V");
  UTL_AddValidationTypes("pinR5", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SYSTRIGOUT");
  UTL_AddValidationTypes("trOut1", &hwType, 1);
  UTL_AddValidationTypes("trOut2", &hwType, 1);
  UTL_AddValidationTypes("trOut3", &hwType, 1);
  UTL_AddValidationTypes("trOut4", &hwType, 1);
  UTL_AddValidationTypes("trOut56", &hwType, 1);
  UTL_AddValidationTypes("trOut7", &hwType, 1);
  UTL_AddValidationTypes("trOut8", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SYSTRIGIN");
  UTL_AddValidationTypes("trIn1", &hwType, 1);
  UTL_AddValidationTypes("trIn2", &hwType, 1);
  UTL_AddValidationTypes("trIn3", &hwType, 1);
  UTL_AddValidationTypes("trIn4", &hwType, 1);
  UTL_AddValidationTypes("trIn56", &hwType, 1);
  UTL_AddValidationTypes("trIn7", &hwType, 1);
  UTL_AddValidationTypes("trIn8", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("cbit_dibu");
  UTL_AddValidationTypes("pinCbit", &hwType, 1);
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate dmd_systemEUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   dmd_systemEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTestsDutPower)
{
  DumpDebug0("NegativeTestsDutPower");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;
}

TEST(NegativeTestsInventory)
{
  DumpDebug0("NegativeTestsInventory");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  BoardInfoStruct info = SYS.ReadDUTBoardInfo(static_cast<DUTBoardIDPromS>(-1));
}

TEST(NegativeTestsSyncReferences)
{
  DumpDebug0("NegativeTestsSyncReferences");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  // supported sync pin hwtype validation at connect/disconnect, not at resolve
  {
    UnitTestSetupObjects setupObjects("SyncTableInvalidPowerPinAsSource");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef("pinP5", "SyncBadSource"); // 2 errors
  }
  {
    UnitTestSetupObjects setupObjects("SyncTableInvalidCbitPinAsSource");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef("pinCbit", "SyncBadSource"); // error
  }
  {
    UnitTestSetupObjects setupObjects("SyncTableInvalidPowerPinAsDestination");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef("pinF24", "SyncBadDestination"); // 2 errors
  }
  {
    UnitTestSetupObjects setupObjects("SyncTableInvalidCbitPinAsDestination");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef("pinCbit", "SyncBadDestination"); // error
  }
  {
    UnitTestSetupObjects setupObjects("SyncTableOutOfSyncLines");
    CHECK(setupObjects.Valid()); // error
  }

  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  SYS.ConnectSyncRef("pinNull", "Sync1"); // noop, why?
  SYS.ConnectSyncRef("pinNull", "Sync1_null"); // error
  SYS.ConnectSyncRef("pinVi1", "Sync1_null"); // error
  SYS.ConnectSyncRef("pinNull", "Sync2_bis_null"); // error
  SYS.ConnectSyncRef("trIn3", "Sync2_bis_null"); // error

  SYS.GenerateTrigger("trIn1"); // 2 errors
  SYS.GenerateTrigger("trIn56"); // 2 errors
  SYS.GenerateTrigger("trOut56"); // error
  SYS.GenerateTrigger("pinVi1"); // 2 errors
  SYS.ReadTriggerState("trOut1", UTL_VOID); // error
  SYS.ReadTriggerState("trIn56", UTL_VOID); // error
  SYS.ReadTriggerState("trOut56", UTL_VOID); // error
  SYS.ReadTriggerState("pinVi1", UTL_VOID); // 2 errors
  SYS.ClearTrigger("trOut1"); // 2 errors
  SYS.ClearTrigger("trIn56"); // error
  SYS.ClearTrigger("trOut56"); // 2 errors
  SYS.ClearTrigger("pinVi1"); // 2 errors
}

TEST(NegativeTestsDUTBus)
{
  DumpDebug0("NegativeTestsDUTBus");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;
}

TEST(DUTPower)
{
  DumpDebug0("DUTPower");
  // run both on hardware and simulator

  PinML pins("pinGroupSupplies");
  CHECK(pins.Valid());

  DumpDebug1ML("TestHeadPowered");
  // always true for the Diamond tester
  CHECK_EQUAL(true, SYS.TestHeadPowered());

  CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(pins));

  SYS.DisableDUTPower(pins);
  TIME.WaitForAllDelays();
  DumpDebug1ML("ReadDUTPowerStatus");
  CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(pins));
  DumpDebug1ML("DUTBoardPowered");
  CHECK_EQUAL(false, SYS.DUTBoardPowered());
  // testing redundant checking on disable DUT power
  SYS.DisableDUTPower(pins);
  TIME.WaitForAllDelays();
  CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(pins));
  CHECK_EQUAL(false, SYS.DUTBoardPowered());

  DumpDebug1ML("EnableDUTPower");
  SYS.EnableDUTPower(pins);
  TIME.WaitForAllDelays();
  CHECK_EQUAL(SYS_POWER_ON, SYS.ReadDUTPowerStatus(pins));
  CHECK_EQUAL(true, SYS.DUTBoardPowered());
  // testing redundant checking on enable DUT power
  SYS.EnableDUTPower(pins);
  TIME.WaitForAllDelays();
  CHECK_EQUAL(SYS_POWER_ON, SYS.ReadDUTPowerStatus(pins));
  CHECK_EQUAL(true, SYS.DUTBoardPowered());

  DumpDebug1ML("DisableDUTPower");
  SYS.DisableDUTPower(pins);
  TIME.WaitForAllDelays();
  CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(pins));
  CHECK_EQUAL(false, SYS.DUTBoardPowered());

  // test using single pin
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr) {
    PinM pin(*pItr);
    SYS.EnableDUTPower(pin);
    TIME.WaitForAllDelays();
    CHECK_EQUAL(SYS_POWER_ON, SYS.ReadDUTPowerStatus(pin));
    CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(pins - pin));
    SYS.DisableDUTPower(pin);
    TIME.WaitForAllDelays();
    CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(pins));
  }
}

TEST(Inventory)
{
  DumpDebug0("Inventory");
  // run both on hardware and simulator

  DumpDebug1ML("TesterSimulated");
  CHECK_EQUAL(isSim(), SYS.TesterSimulated());

  // SYS.TestHeadPowered and SYS.DUTBoardPowered tested in TEST(DUTPower)
  // because they need power control

  DumpDebug1ML("DUTBoardPresent");
  // DUTBoardPresent() returns true on simulator if a loadboard is in the user_config file
  CHECK_EQUAL(true, SYS.DUTBoardPresent());

  DumpDebug1ML("ReadDUTBoardInfo");
  // On tester read the eeprom on the DMD EEPROM Jig loadboard
  // In Simulation, the loadboard info comes from the user_config file
  BoardInfoStruct info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
  if (isDebug())
    std::cout << "SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN):"
              << "\n  Prefix:      " << info.Prefix
              << "\n  Part Number: " << info.PartNumber
              << "\n  Variation:   " << info.Variation
              << "\n  Revision:    " << info.Revision
              << "\n  Serial Num:  " << info.SerialNumber
              << "\n  Date:        " << info.Date << std::endl;

  CHECK_EQUAL(974, info.Prefix);
  CHECK_EQUAL(1506, info.PartNumber);
  //  CHECK_EQUAL(0, info.Variation);
  //  CHECK_EQUAL("BA", info.Revision);
  //  CHECK_EQUAL(0, info.Date.Length());
  CHECK_RANGE("0", "9999999999", info.SerialNumber);

  DumpDebug1ML("GetTesterName");
  CHECK_EQUAL(getenv("LTX_TESTER"), SYS.GetTesterName());
  DumpDebug1ML("GetTesterOS");
  // The following range check will also pass for strings such as "U1.0a".
  if (isDebug())
    std::cout << "SYS.GetTesterOS(): " << SYS.GetTesterOS() << std::endl;
  CHECK_RANGE("U1.0", "U9912.P9", SYS.GetTesterOS());
  DumpDebug1ML("GetTestHeadType");
  CHECK_EQUAL("DMD", SYS.GetTestHeadType());
  DumpDebug1ML("GetStatementName");
  CHECK_EQUAL("", SYS.GetStatementName());
  DumpDebug1ML("GetSoftwareBin");
  CHECK_EQUAL(-1, SYS.GetSoftwareBin());

  if (SYS.GetProgramFileName().Length() == 0) {
    DumpDebug1ML("GetProgramContext");
    {ObjectSL Context = SYS.GetProgramContext();}
    DumpDebug1ML("GetProgramFileName");
    CHECK_EQUAL("", SYS.GetProgramFileName());
    DumpDebug1ML("GetProgramPath");
    CHECK_EQUAL("", SYS.GetProgramPath());
  }
  else if (isDebug()) {
    DumpDebug1ML("GetProgramFileName, GetProgramPath");
    std::cout << "SYS.GetProgramFileName(): " << SYS.GetProgramFileName()
              << "\nSYS.GetProgramPath()    : " << SYS.GetProgramPath()
              << std::endl;
  }

  DumpDebug1ML("ModuleIMAMode");
  CHECK_EQUAL(false, SYS.ModuleIMAMode());
  DumpDebug1ML("IMAHost");
  CHECK_EQUAL(false, SYS.IMAHost());
  DumpDebug1ML("GetNumberOfIMAModules");
  CHECK_EQUAL(0, SYS.GetNumberOfIMAModules());
  DumpDebug1ML("GetIMAModuleNumber");
  CHECK_EQUAL(0, SYS.GetIMAModuleNumber());
}

TEST(SyncReferences)
{
  DumpDebug0("SyncReferences");
  // run both on hardware and simulator

  if (isSim() && SYS.GetProgramFileName().Length() == 0) {
    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTable0");
    CHECK(setupObjects.Valid());
    SYS.DisconnectSyncRef("pinNull"); // noop
  }

  // check successful new SyncTable sync line allocation
  // also tested are null pin type for src and dest pins
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());

  PinML const PinsTrigIn("pinAllTrigsIn");
  PinML const PinsTrigOut("pinAllTrigsOut");
  CHECK(PinsTrigIn.Valid());
  CHECK(PinsTrigOut.Valid());

  PinM const trOut1("trOut1");
  PinM const trIn1("trIn1");
  PinML const pinTrigsIn("pinTrigsIn");
  PinML const trIn56("trIn56");

  // trigger lines:
  //  SYSTRIGOUT1 >--bckpln--> @VIS16_1
  //              >--bckpln--> @VIS16_3
  //              >--bckpln--> SYSTRIGIN1
  //  SYSTRIGOUT2 >--bckpln--> SYSTRIGIN4
  //              >--bckpln--> SYSTRIGIN5
  //              >--bckpln--> SYSTRIGIN6
  //              >--bckpln--> SYSTRIGIN8
  //              >--bckpln--> @VIS16_2
  //              >--bckpln--> @VIS16_4
  //  SYSTRIGOUT3 >--bckpln--> SYSTRIGIN3
  //  SYSTRIGOUT5 >--bckpln--> SYSTRIGIN5  overwrites sync from SYSTRIGOUT2
  //  SYSTRIGOUT6 >--bckpln--> SYSTRIGIN6  overwrites sync from SYSTRIGOUT2

  DumpDebug1ML("ConnectSyncRef");
  SYS.ConnectSyncRef("trOut1",     "Sync1");
  ConnectStateM SysState = SYS.GetTriggerConnectState(trOut1);
  StringS SysSyncRef = SYS.GetTriggerSyncRef(trOut1);
  CHECK_EQUAL(CONNECT_ON, SysState);
  CHECK_EQUAL("Sync1", SysSyncRef);
  SysState = SYS.GetTriggerConnectState(trIn1);
  SysSyncRef = SYS.GetTriggerSyncRef(trIn1);
  CHECK_EQUAL(CONNECT_OFF, SysState);
  CHECK_EQUAL("", SysSyncRef);
  SYS.ConnectSyncRef("trIn1",      "Sync1");
  SysState = SYS.GetTriggerConnectState(trIn1);
  SysSyncRef = SYS.GetTriggerSyncRef(trIn1);
  CHECK_EQUAL(CONNECT_ON, SysState);
  CHECK_EQUAL("Sync1", SysSyncRef);
  VI.ConnectSourceTrigger("pinVi1", VI_TRIGGER_START, "Sync1");
  SYS.ConnectSyncRef("trOut2",     "Sync2");
  SYS.ConnectSyncRef("pinTrigsIn", "Sync2");
  ConnectStateM1D SysStateM1D = SYS.GetTriggerConnectState(pinTrigsIn);
  StringS1D SysSyncRefS1D = SYS.GetTriggerSyncRef(pinTrigsIn);
  CHECK_EQUAL(CONNECT_ON, SysStateM1D);
  CHECK_EQUAL("Sync2", SysSyncRefS1D);
  VI.ConnectMeasureTrigger("pinVi2", VI_TRIGGER_START, "Sync2");
  SYS.ConnectSyncRef("trOut3",     "Sync3");
  SYS.ConnectSyncRef("trIn3",      "Sync3");
  SysStateM1D = SYS.GetTriggerConnectState(trIn56);
  SysSyncRefS1D = SYS.GetTriggerSyncRef(trIn56);
  CHECK_EQUAL(CONNECT_ON, SysStateM1D);
  CHECK_EQUAL("Sync2", SysSyncRefS1D);
  SYS.ConnectSyncRef("trOut56",    "Sync4");
  SysStateM1D = SYS.GetTriggerConnectState(trIn56);
  SysSyncRefS1D = SYS.GetTriggerSyncRef(trIn56);
  CHECK_EQUAL(CONNECT_OFF, SysStateM1D);
  CHECK_EQUAL("", SysSyncRefS1D);
  SYS.ConnectSyncRef("trIn56",     "Sync4");
  SysStateM1D = SYS.GetTriggerConnectState(trIn56);
  SysSyncRefS1D = SYS.GetTriggerSyncRef(trIn56);
  CHECK_EQUAL(CONNECT_ON, SysStateM1D);
  CHECK_EQUAL("Sync4", SysSyncRefS1D);

  // make sure ReadTriggerState() returns 'false' after load synctable
  CHECK_EQUAL(false, SYS.ReadTriggerState(PinsTrigIn, UTL_VOID));

  DumpDebug1ML("GenerateTrigger");
  SYS.GenerateTrigger(PinsTrigOut);
  TIME.Wait(0.5);

  DumpDebug1ML("ReadTriggerState");
  BoolM1D simBoolM1D(PinsTrigIn.GetNumPins(), true);
  CHECK_EQUAL(true, SYS.ReadTriggerState(PinsTrigIn, simBoolM1D));

  DumpDebug1ML("ClearTrigger");
  SYS.ClearTrigger("trIn4");
  CHECK_EQUAL(false, SYS.ReadTriggerState("trIn4", UTL_VOID));
  // trigger state is per syncline, thus clear applies to all trIn of syncline
  BoolM1D simBoolM1DnoTrIns(simBoolM1D);// trIn4+trIn56+trIn8+trIn1+trIn3
  simBoolM1DnoTrIns.SetValue(0, false); // trIn4
  simBoolM1DnoTrIns.SetValue(2, false); // trIn8
  CHECK_EQUAL(simBoolM1DnoTrIns, SYS.ReadTriggerState(PinsTrigIn, simBoolM1DnoTrIns));
  SYS.ClearTrigger(PinsTrigIn);
  CHECK_EQUAL(false, SYS.ReadTriggerState(PinsTrigIn, UTL_VOID));

  SYS.GenerateTrigger(PinsTrigOut); // trig 2nd time
  TIME.Wait(1.0);
  CHECK_EQUAL(true, SYS.ReadTriggerState(PinsTrigIn, simBoolM1D));
  SYS.ClearTrigger(PinsTrigIn);
  CHECK_EQUAL(false, SYS.ReadTriggerState(PinsTrigIn, UTL_VOID));

  DumpDebug1ML("DisconnectSyncRef");
  SYS.DisconnectSyncRef("trIn1");
  SYS.DisconnectSyncRef("trOut1");
  SysState = SYS.GetTriggerConnectState(trIn1);
  SysSyncRef = SYS.GetTriggerSyncRef(trIn1);
  CHECK_EQUAL(CONNECT_OFF, SysState);
  CHECK_EQUAL("", SysSyncRef);
  SysState = SYS.GetTriggerConnectState(trOut1);
  SysSyncRef = SYS.GetTriggerSyncRef(trOut1);
  CHECK_EQUAL(CONNECT_OFF, SysState);
  CHECK_EQUAL("", SysSyncRef);
  SYS.DisconnectSyncRef("pinAllTrigsIn");
  SYS.DisconnectSyncRef("pinAllTrigsOut");
  SysStateM1D = SYS.GetTriggerConnectState(pinTrigsIn);
  SysSyncRefS1D = SYS.GetTriggerSyncRef(pinTrigsIn);
  CHECK_EQUAL(CONNECT_OFF, SysStateM1D);
  CHECK_EQUAL("", SysSyncRefS1D);
  VI.DisconnectSourceTrigger("pinVi1", VI_TRIGGER_START);
  VI.DisconnectMeasureTrigger("pinVi2", VI_TRIGGER_START);
}

TEST(DUTBus)
{
  DumpDebug0("DUTBus I2C");
  // run both on hardware and simulator


  UnsignedS address;
  UnsignedM writeData, readData;
  UnsignedM expectedData;
  Sites     savedSites = ActiveSites;

  int dataCount(8); // 8 data elements (one slot)
  UnsignedS dataCountS(dataCount); // 8 data elements (one slot)
  UnsignedM1D writeDataArr(dataCount);
  UnsignedM1D readDataArr(dataCount);
  UnsignedM1D expectedDataArr;

  int addr = 2;

  SYSBusConfigInfoStruct Config; // I2C
  PinM i2cPin("pinI2C1");
  Config.ClockFrequency = 0.4 MHz;
  Config.SlaveID = 0;
  Config.AddressLength = addr;


  int IntDataArr1[] = {0x11, 0x22, 0x44, 0x53, 0x61, 0x76, 0x83, 0x99}; // 8 data elements (one slot)

  for (int idx=0; idx < dataCount; idx++){
    writeDataArr[SITE_1][idx] = IntDataArr1[idx];
  }

  expectedDataArr =  writeDataArr;

  Config.SlaveID = 87; // current ID for the DMD EEprom Jig
  SYS.ConfigDUTBus(i2cPin, Config);

  for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter) {
    RunTime.SetActiveSites(*siter);

    for (int addr = 1; addr<=7; addr++) {
      address = (UnsignedS) addr;

      // walk bits 1 thru 8 of data line
      for (int idx = 0; idx <= 7; idx++) {
        writeData    = 0xFF & (0x1<<idx);
        expectedData = UnsignedM(writeData);
        DumpDebug1ML("SYS.WriteDUTBus I2C");
        SYS.WriteDUTBus(i2cPin, address, writeData);

        DumpDebug1ML("SYS.ReadDUTBus I2C");
        if (!isSim())  TIME.Wait(0.004); // some delay until the write has taken effect.
        SYS.ReadDUTBus(i2cPin, address, readData, expectedData);
        CHECK_EQUAL(expectedData, readData );

        DumpDebug1ML("SYS.WriteDUTBus I2C");
        SYS.WriteDUTBus(i2cPin, UnsignedS(addr+1),  UnsignedS(0x00));

        if (!isSim())  TIME.Wait(0.004); // some delay until the write has taken effect.
        DumpDebug1ML("SYS.ReadDUTBus I2C");
        SYS.ReadDUTBus(i2cPin, address, readData, expectedData);
        CHECK_EQUAL(expectedData, readData );
      }
    }

    DumpDebug1ML("SYS.WriteDUTBus I2C");
    SYS.WriteDUTBus(i2cPin, address, writeDataArr);

    DumpDebug1ML("SYS.ReadDUTBus I2C");
    if (!isSim())  TIME.Wait(0.004); // some delay until the write has taken effect.
    SYS.ReadDUTBus(i2cPin, address, dataCountS, readDataArr, expectedDataArr);
    CHECK_EQUAL(expectedDataArr, readDataArr );
  }
  RunTime.SetActiveSites(savedSites);

  //      Pinless DUT Bus IO

  UnsignedS   busInstance(0); // instance 0 is the Dibu slot 9
  UnsignedS   writeDataS, readDataS;
  UnsignedS   expectedDataS;

  SYS.ConfigDUTBus(SYS_BUS_I2C, busInstance, Config);

  for (int addrIdx = 0; addrIdx <=7; addrIdx++){
    address = (UnsignedS) (0xFF & (0x1<<addrIdx));

    // walk bits 1 thru 8 of data line
    for (int idx = 0; idx <= 6; idx++){
      writeDataS    = 0xFF & (0x3<<idx);
      expectedDataS = UnsignedS(writeDataS);

      DumpDebug1ML("SYS.WriteDUTBus I2C Pinless ");
      SYS.WriteDUTBus(SYS_BUS_I2C, busInstance, address, writeDataS);
      DumpDebug1ML("SYS.ReadDUTBus I2C Pinless ");
      if (!isSim())  TIME.Wait(0.004); // some delay until the write has taken effect.
      SYS.ReadDUTBus(SYS_BUS_I2C, busInstance, address, readDataS, expectedDataS);
      CHECK_EQUAL( expectedDataS, readDataS);

      DumpDebug1ML("SYS.WriteDUTBus I2C Pinless ");
      SYS.WriteDUTBus(SYS_BUS_I2C, busInstance, UnsignedS(0x6), UnsignedS(0x00));
      DumpDebug1ML("SYS.ReadDUTBus I2C Pinless ");
      if (!isSim())  TIME.Wait(0.004); // some delay until the write has taken effect.
      SYS.ReadDUTBus(SYS_BUS_I2C, busInstance, address, readDataS, expectedDataS);
      CHECK_EQUAL(expectedDataS, readDataS );
    }
  }

  UnsignedS1D writeDataS1D(dataCount);
  UnsignedS1D readDataS1D(dataCount);
  int IntDataArr2[] = {0x13, 0x25, 0x46, 0x57, 0x63, 0x71, 0x89, 0x93}; // 8 data elements (one slot)

  for (int idx=0; idx < dataCount; idx++){
    writeDataS1D[idx] = IntDataArr2[idx];
  }
  UnsignedS1D expectedDataS1D =  writeDataS1D;

  DumpDebug1ML("SYS.WriteDUTBus I2C Pinless");
  SYS.WriteDUTBus(SYS_BUS_I2C, busInstance, address, writeDataS1D);

  DumpDebug1ML("SYS.ReadDUTBus I2C Pinless");
  if (!isSim())  TIME.Wait(0.004); // some delay until the write has taken effect.
  SYS.ReadDUTBus(SYS_BUS_I2C, busInstance, address, dataCountS, readDataS1D, expectedDataS1D);
  CHECK_EQUAL(expectedDataS1D, readDataS1D );
}

TEST(READ_WRITE_DUT_BOARD_USER_SPACE)
{
  BoardInfoStruct info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);

  if (!isSim() && ((974 != info.Prefix) || (1506 != info.PartNumber))) {
    std::cout << "Wrong loadboard is installed, must be 974-1506 DMD EEPROM JIG" << std::endl;
    CHECK_EQUAL(974, info.Prefix);
    CHECK_EQUAL(1506, info.PartNumber);
    return;
  }

  if (!isSim()) {
    if (info.Variation == 0)
      std::cout << "Found DMD EEPROM JIG 974-1506-00 (1-byte eeprom)" << std::endl;
    else if (info.Variation == 1)
      std::cout << "Found DMD EEPROM JIG 974-1506-01 (2-byte eeprom)" << std::endl;
  }

  //test the exceptional case when user tries to read/write more bytes than will fit into eeprom
  //the errors will be recorded in .err file
  UnsignedS1D dat;
  const UnsignedS addr = 9;
  const UnsignedS cnt = 62000;
  const UnsignedS1D simS1D(cnt, 15);
  SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, addr, cnt, dat, simS1D); // Warning: Address + Count is out of eeprom user space

  UnsignedS1D w_data(cnt, 4);
  SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, addr, w_data); // Warning: Address + Count is out of eeprom user space

  //test the exceptional case when user tries to read/write from AUX1 EEPROM
  try {
    SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, addr, cnt, dat, simS1D); // Warning: Address + Count is out of eeprom user space
  }
  catch(...) {
    CHECK(false); // Should not be reached
  }
  //end of exceptional case testing

  UnsignedS save;
  const UnsignedS address = 1;
  const UnsignedS simulatedData = 14;
  SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, save, simulatedData);

  UnsignedS write_data(5);
  SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, address, write_data);

  UnsignedS read_data;
  SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, read_data, simulatedData);

  if (isSim())
    CHECK_EQUAL(simulatedData, read_data);
  else
    CHECK_EQUAL(write_data, read_data);

  //restore previous data
  write_data = save;
  SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, address, write_data);

  UnsignedS1D saveS1D;
  const UnsignedS count = 4;
  const UnsignedS1D simulatedDataS1D(count, simulatedData);
  SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, count, saveS1D, simulatedDataS1D);

  UnsignedS1D write_dataS1D(count, 0);
  for (int i = 0; i < count; ++i)
    write_dataS1D[i] = i;

  SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, address, write_dataS1D);

  UnsignedS1D read_dataS1D;
  SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, count, read_dataS1D, simulatedDataS1D);

  if (isSim())
    CHECK_EQUAL(simulatedDataS1D, read_dataS1D);
  else
    CHECK_EQUAL(write_dataS1D, read_dataS1D);

  //restore previous data
  write_dataS1D = saveS1D;
  SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, address, write_dataS1D);
}
