//-----------------------------------------------------------------------------
// systemPhxLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the system_phx driver.
// Requires a tester with at least 1 THCTL and 1 SDU boards, in order to pass.
// The systemPhxEUT.uno file must be adjusted to match the SDU board in the
// particular tester.
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h> // must be last due to defines conflicts
// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "registers/SDU.h"
#ifdef DEBUG_SPR138727
#include "cap/area/CapArea.h"
#endif

using namespace LTXC;
using namespace LTXC::SDU::SEG1::SDU;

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

  void SysWrite(Core::HWContext &hwc, int regAddr, unsigned int value) {
    Core::Register &reg(hwc.getRegister());
    for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      reg.write(regAddr, value);
    }
  }

  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("PHX_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinML " << padding << std::endl;
    }
  }

  std::string idPromToString(DUTBoardIDPromS const &IDProm)
  {
    switch (IDProm) {
    case DUT_BOARD_MAIN: return "DUT_BOARD_MAIN";
    case DUT_BOARD_AUX1: return "DUT_BOARD_AUX1";
    case DUT_BOARD_AUX2: return "DUT_BOARD_AUX2";
    case DUT_BOARD_AUX3: return "DUT_BOARD_AUX3";
    case DUT_BOARD_AUX4: return "DUT_BOARD_AUX4";
    case DUT_BOARD_AUX5: return "DUT_BOARD_AUX5";
    case DUT_BOARD_AUX6: return "DUT_BOARD_AUX6";
    case DUT_BOARD_AUX7: return "DUT_BOARD_AUX7";
    default: return "Unexpected IDProm";
    }
  }

  void DebugBoardInfoStruct(DUTBoardIDPromS const &IDProm, const BoardInfoStruct &info) {
    if (isDebug())
        std::cout << "SYS.ReadDUTBoardInfo(" << idPromToString(IDProm) << ")"
                << "\n  Prefix:      " << info.Prefix
                << "\n  Part Number: " << info.PartNumber
                << "\n  Variation:   " << info.Variation
                << "\n  Revision:    " << info.Revision
                << "\n  Serial Num:  " << info.SerialNumber
                << "\n  Date:        " << info.Date << std::endl;
  }

  bool isVTAP = false;
} // end namespace

TEST(InitializeAdapterBoard)
{
  bool DBDone = false;
  StringS DB = "my_lb";
  
  if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP") {
    DB = "my_lb_vtap";
    isVTAP = true;
  }

    
  Adapterboard AB(DB);
  if (AB.Valid()) {
    BaseSymbol *symb = TR_FindSymbol((const char *)DB);
    if (symb != NULL) {
      EV_CURTP -> SetActiveLoadboard(symb);
      std::cout << "Setting Adapterboard to " << DB << std::endl;
      DBDone = true;
    }
  }
  
  CHECK(DBDone == true);
  int nsites = 0;
  const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
  std::cout << "ActiveSites: ";
  for (int ii = 0; ii < nsites; ii++)
    std::cout << sites[ii];
  std::cout << std::endl << "LoadedSites: ";
  const UTL::SITE *ldSites = UTL_SiteInfo::GetLoadedSites(nsites);
  for (int ii = 0; ii < nsites; ii++)
    std::cout << ldSites[ii];
  std::cout << std::endl;

}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  DumpDebug0("ExtendedValidation");
  char const drivername[] = "system_phx";
  int hwType;
  if (!isVTAP) {
    hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SDUP48V");
    UTL_AddValidationTypes("pinP48", &hwType, 1);
    hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SDUN5V");
    UTL_AddValidationTypes("pinN5", &hwType, 1);
    hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SDUR5V");
    UTL_AddValidationTypes("pinR5", &hwType, 1);
    hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SDUP12V");
    UTL_AddValidationTypes("pinP12", &hwType, 1);
    hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SDUABUS");
    UTL_AddValidationTypes("pinAbus1", &hwType, 1);
    hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SDUCAL");
    UTL_AddValidationTypes("pinCal", &hwType, 1);
  }
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SDUP15V");
  UTL_AddValidationTypes("pinP15", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SDUN15V");
  UTL_AddValidationTypes("pinN15", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SDUP5V");
  UTL_AddValidationTypes("pinP5", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SDUSYNC");
  UTL_AddValidationTypes("pinSyncIn", &hwType, 1);
  UTL_AddValidationTypes("pinSyncOut", &hwType, 1);
  if (isVTAP)
    hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DMM34461A");
  else
    hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DMM34401A");
  UTL_AddValidationTypes("pinDmm", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SYSTRIGOUT");
  UTL_AddValidationTypes("trOut1", &hwType, 1);
  UTL_AddValidationTypes("trOut2", &hwType, 1);
  UTL_AddValidationTypes("trOut3", &hwType, 1);
  UTL_AddValidationTypes("trOut4", &hwType, 1);
  UTL_AddValidationTypes("trOut5", &hwType, 1);
  UTL_AddValidationTypes("trOut6", &hwType, 1);
  UTL_AddValidationTypes("trOut7", &hwType, 1);
  UTL_AddValidationTypes("trOut8", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SYSTRIGIN");
  UTL_AddValidationTypes("trIn1", &hwType, 1);
  UTL_AddValidationTypes("trIn2", &hwType, 1);
  UTL_AddValidationTypes("trIn3", &hwType, 1);
  UTL_AddValidationTypes("trIn4", &hwType, 1);
  UTL_AddValidationTypes("trIn5", &hwType, 1);
  UTL_AddValidationTypes("trIn6", &hwType, 1);
  UTL_AddValidationTypes("trIn7", &hwType, 1);
  UTL_AddValidationTypes("trIn8", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("cbit_sdu");
  UTL_AddValidationTypes("pinCbit", &hwType, 1);
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate systemPhxEUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   systemPhxEUT.ut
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
  UnitTestSetupObjects setupObjects("SyncTableInvalidPowerPinAsSource"); CHECK(setupObjects.Valid());
  SYS.ConnectSyncRef("pinP5", "SyncBadSource"); // error
  }
  { 
  UnitTestSetupObjects setupObjects("SyncTableInvalidCbitPinAsSource"); CHECK(setupObjects.Valid());
  SYS.ConnectSyncRef("pinCbit", "SyncBadSource"); // error
  }
  if (!isVTAP) { 
  UnitTestSetupObjects setupObjects("SyncTableInvalidPowerPinAsDestination"); CHECK(setupObjects.Valid());
  SYS.ConnectSyncRef("pinP48", "SyncBadDestination"); // error
  }
  { 
  UnitTestSetupObjects setupObjects("SyncTableInvalidCbitPinAsDestination"); CHECK(setupObjects.Valid());
  SYS.ConnectSyncRef("pinCbit", "SyncBadDestination"); // error
  }
  { 
  UnitTestSetupObjects setupObjects("SyncTableNotSupported"); CHECK(setupObjects.Valid() == false); // error
  }
  { // This syncTable won't fail because the syncType is no connect.
  UnitTestSetupObjects setupObjects("SyncTableNotSupportedNC"); CHECK(setupObjects.Valid() == true);
  }

  UnitTestSetupObjects setupObjects("SyncTable1"); 
  CHECK(setupObjects.Valid());

  SYS.GenerateTrigger("trOut1"); // error out of context

  SYS.ConnectSyncRef("pinNull", "SysTrigOut1ToVi1SysTrigIn1"); // error
  SYS.ConnectSyncRef("pinNull", "NullToVi1SysTrigIn1"); // 3 errors
  SYS.ConnectSyncRef("pinVi1", "NullToVi1SysTrigIn1"); // 3 errors
  SYS.ConnectSyncRef("pinNull", "NullToSysTrigIn3"); // 3 errors
  SYS.ConnectSyncRef("trIn3", "NullToSysTrigIn3"); // 3 errors

  SYS.GenerateTrigger("trIn1"); // error
  SYS.GenerateTrigger("pinSyncIn"); // error
  SYS.GenerateTrigger("pinSyncOut"); // error
  SYS.GenerateTrigger("pinVi1"); // error
  SYS.ReadTriggerState("trOut1", UTL_VOID); // error
  SYS.ReadTriggerState("pinSyncIn", UTL_VOID); // error
  SYS.ReadTriggerState("pinSyncOut", UTL_VOID); // error
  SYS.ReadTriggerState("pinVi1", UTL_VOID); // error
  SYS.ClearTrigger("trOut1"); // error
  SYS.ClearTrigger("pinSyncIn"); // error
  SYS.ClearTrigger("pinSyncOut"); // error
  SYS.ClearTrigger("pinVi1"); // error
}

TEST(DUTPower)
{
  DumpDebug0("DUTPower");
  // run both on hardware and simulator

  PinML pins("pinGroupSupplies");
  if (isVTAP)
    pins = "pinGroupSupplies_vtap";
  CHECK(pins.Valid());

  //if (isSim())
  //  connectSimLoadboard(pins);

  DumpDebug1ML("TestHeadPowered");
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
  DumpDebug1ML("ReadDUTPowerStatus");
  CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(pins));
  CHECK_EQUAL(false, SYS.DUTBoardPowered());

  DumpDebug1ML("EnableDUTPower");
  SYS.EnableDUTPower(pins);
  TIME.WaitForAllDelays();
  CHECK_EQUAL(SYS_POWER_ON, SYS.ReadDUTPowerStatus(pins));
  CHECK_EQUAL(true, SYS.DUTBoardPowered());

  // testing power on after LB removal
  DumpDebug1ML("EnableDUTPower after LB removal");
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  Core::HWContext hwc;
  Core::Resource rsrc;
  for (utl_IPinMLIter pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) { // Make it looks like LB was removed
    rsrc = pinItr->GetTesterBusResourceItem();
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    SysWrite(hwc, LB_CSR, LB_CSR_LB_PRESENT_WE | LB_CSR_LB_PRESENT_OE); // Force LBPRSNT to 0
    TIME.Wait(0.085); // debouncer delay
  }
  for (utl_IPinMLIter pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
    rsrc = pinItr->GetTesterBusResourceItem();
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    SysWrite(hwc, LB_CSR, LB_CSR_LB_PRESENT_WE); // Turn LB force off
    TIME.Wait(0.085); // debouncer delay
  }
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

  //if (isSim())
  //  disconnectSimLoadboard(pins);
}

TEST(Inventory)
{
  DumpDebug0("Inventory");

  DumpDebug1ML("TesterSimulated");
  CHECK_EQUAL(isSim(), SYS.TesterSimulated());

  // SYS.TestHeadPowered and SYS.DUTBoardPowered tested in TEST(DUTPower)
  // because they need power control

  DumpDebug1ML("DUTBoardPresent");
  CHECK_EQUAL(!isSim(), SYS.DUTBoardPresent());

  DumpDebug1ML("ReadDUTBoardInfo");
  // Check the first simulated load board as defined in user_config.
  // S240= LB_P1          , 982-1111-22-AB-?
  BoardInfoStruct info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
  if (isSim()) {
    DebugBoardInfoStruct(DUT_BOARD_MAIN, info);
    CHECK_EQUAL(982,  info.Prefix);
    CHECK_EQUAL(1111, info.PartNumber);
    CHECK_EQUAL(22,   info.Variation);
    CHECK_EQUAL("AB", info.Revision);
    CHECK_EQUAL("0",  info.SerialNumber);
    CHECK_EQUAL("",   info.Date);

#if 0
    // FIXME Doesn't work yet in simulation.
    // Aux boards do not instantiate without real eeproms / config objects to simulate.
    DUT_BOARD_IDPROM idproms[7] = {
      DUT_BOARD_AUX1,
      DUT_BOARD_AUX2,
      DUT_BOARD_AUX3,
      DUT_BOARD_AUX4,
      DUT_BOARD_AUX5,
      DUT_BOARD_AUX6,
      DUT_BOARD_AUX7 
    };
    for(int idx(0); idx < 7; ++idx) {
      info = SYS.ReadDUTBoardInfo(idproms[idx]);
      DebugBoardInfoStruct(idproms[idx], info);
      CHECK_EQUAL(0,   info.Prefix);
      CHECK_EQUAL(0,   info.PartNumber);
      CHECK_EQUAL(0,   info.Variation);
      CHECK_EQUAL("",  info.Revision);
      CHECK_EQUAL("",  info.SerialNumber);
      CHECK_EQUAL("",  info.Date);
    }
#endif
  }

  // access to mainstreet loadboard turns on some loadboard supplies: turn them off
  PinML pinsPower;
  pinsPower += "pinP5";
  pinsPower += "pinP15";
  pinsPower += "pinN15";
  CHECK(pinsPower.Valid());
  SYS.DisableDUTPower(pinsPower);
  TIME.WaitForAllDelays();
  if(isVTAP)
    CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus("pinGroupSupplies_vtap"));
  else
    CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus("pinGroupSupplies"));

  DumpDebug1ML("GetTesterName");
  CHECK_EQUAL(getenv("LTX_TESTER"), SYS.GetTesterName());
  DumpDebug1ML("GetTesterOS");
  // The following range check will also pass for strings such as "U1.0a".
  CHECK_RANGE("U1.0", "U9912.P9", SYS.GetTesterOS());
  CHECK_RANGE("U1.0", "U7.0", SYS.GetTesterOS());
  CHECK_EQUAL(getenv("UTL_TPRA_BUILD_NUMBER"), SYS.GetTesterBuildNumber());

  DumpDebug1ML("GetTestHeadType");
  if(isVTAP)
    CHECK_EQUAL("DxV", SYS.GetTestHeadType());
  else
    CHECK_EQUAL("DMDx", SYS.GetTestHeadType());
  DumpDebug1ML("GetStatementName");
  CHECK_EQUAL("", SYS.GetStatementName());
  DumpDebug1ML("GetSoftwareBin");
  CHECK_EQUAL(-1, SYS.GetSoftwareBin());

  if (SYS.GetProgramFileName().Length() == 0) {
  //if (SYS.GetProgramFileName().RFind("HUT") < 0)
    DumpDebug1ML("GetProgramContext");
    {ObjectSL Context = SYS.GetProgramContext();}
    DumpDebug1ML("GetProgramFileName");
    CHECK_EQUAL("", SYS.GetProgramFileName());
    DumpDebug1ML("GetProgramPath");
    CHECK_EQUAL("", SYS.GetProgramPath());
  }
  else if (isDebug()) {
    DumpDebug1ML("GetProgramFileName, GetProgramPath");
    std::cout << "\nSYS.GetProgramFileName(): " << SYS.GetProgramFileName()
              << "\nSYS.GetProgramPath()    : " << SYS.GetProgramPath()
              << std::endl;
  }

  if ( !SYS.GetNumberOfIMAModules() )  // if in MIMA mode, this test is not reliable as we don't know the actual ima
  {
      DumpDebug1ML("ModuleIMAMode");
      CHECK_EQUAL(false, SYS.ModuleIMAMode());
      DumpDebug1ML("IMAHost");
      CHECK_EQUAL(false, SYS.IMAHost());
      DumpDebug1ML("GetNumberOfIMAModules");
      CHECK_EQUAL(0, SYS.GetNumberOfIMAModules());
      DumpDebug1ML("GetIMAModuleNumber");
      CHECK_EQUAL(0, SYS.GetIMAModuleNumber());
   }
}

TEST(SyncReferences)
{
  DumpDebug0("SyncReferences");

  if (isSim() && SYS.GetProgramFileName().Length() == 0) {
  // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTable0"); CHECK_EQUAL(true, setupObjects.Valid());
    SYS.DisconnectSyncRef("pinNull"); // noop
  }

  // Enable the logging of trigger event lines (64-66)
  // This is a workaround to allow SYS.ReadTriggerState to correctly see that the event was generated
  // Should be removed once SPR178621 is resolved
  setenv("UTL_EVENT_CAPTURE_ENABLE", "390", 1); 

  // check successful new SyncTable sync line allocation
  // also tested are null pin type for src and dest pins
  UnitTestSetupObjects setupObjects("SyncTable1"); CHECK_EQUAL(true, setupObjects.Valid());

  PinML PinsTrigIn("pinAllTrigsIn");
  if(isVTAP)
    PinsTrigIn = "pinAllTrigsInVtap";
  PinML const PinsTrigOut("pinAllTrigsOut");
  CHECK(PinsTrigIn.Valid());
  CHECK(PinsTrigOut.Valid());

  // trigger lines:
  //  SYSTRIGOUT1 >--bckpln--> @VIS16_1
  //              >--bckpln--> @VIS16_3
  //              >--bckpln--> SYSTRIGIN1
  //              >--bckpln--> SYSTRIGIN4
  //  SYSTRIGOUT2 >--bckpln--> SDUSYNC1 >--lbrd_lpbck--> SDUSYNC2 >--bckpln--> SYSTRIGIN3
  //              >--bckpln--> SYSTRIGIN4
  //              >--bckpln--> SYSTRIGIN5
  //              >--bckpln--> SYSTRIGIN8
  //              >--bckpln--> @VIS16_2
  //              >--bckpln--> @VIS16_4
  // Tested in HSB UT:  @AWGHSB1AP  >--bckpln--> SYSTRIGIN2
  // Tested in HSB UT:  @DIGHSB1AP  >--bckpln--> SYSTRIGIN2
  // NOT SUPPORTED:     SYSTRIGOUT3 >--bckpln--> SYSTRIGIN3

  PinM const trOut1("trOut1");
  PinM const trIn1("trIn1");
  PinM const trOut2("trOut2");
  PinM const trIn2("trIn2");
  PinM const trOut3("trOut3");
  PinM const trIn3("trIn3");
  PinM const trIn4("trIn4");
  PinM const trIn5("trIn5");
  PinML const pinTrigsIn("pinTrigsIn");

  DumpDebug1ML("ConnectSyncRef");
  SYS.ConnectSyncRef("trOut1",     "SysTrigOut1ToVi1SysTrigIn1", SYNC_REF_SOURCE_SEQUENCE); // noop
  SYS.ConnectSyncRef("trIn1",      "SysTrigOut1ToVi1SysTrigIn1"); // noop
  VI.ConnectSourceTrigger("pinVi1", VI_TRIGGER_START, "SysTrigOut1ToVi1SysTrigIn1");
  SYS.ConnectSyncRef("trOut2",     "SysTrigOut2ToVi2SDUSyncInSysTrigIn4_5_8"); // noop
  SYS.ConnectSyncRef("pinSyncIn",  "SysTrigOut2ToVi2SDUSyncInSysTrigIn4_5_8");
  SYS.ConnectSyncRef("pinTrigsIn", "SysTrigOut2ToVi2SDUSyncInSysTrigIn4_5_8"); // noop
  VI.ConnectMeasureTrigger("pinVi2", VI_TRIGGER_START, "SysTrigOut2ToVi2SDUSyncInSysTrigIn4_5_8");
  SYS.ConnectSyncRef("pinSyncOut", "SDUSyncOutToSysTrigIn3");
  SYS.ConnectSyncRef("trIn3",      "SDUSyncOutToSysTrigIn3"); // noop
//  SYS.ConnectSyncRef("trOut3",     "Sync4"); // noop NOT SUPPORTED
//  SYS.ConnectSyncRef("trIn4",      "Sync4"); // noop NOT SUPPORTED

  ConnectStateM SysState = SYS.GetTriggerConnectState(trIn1);
  StringS SysSyncRef = SYS.GetTriggerSyncRef(trIn1);
  CHECK_EQUAL(CONNECT_ON, SysState);
  CHECK_EQUAL("SysTrigOut1ToVi1SysTrigIn1", SysSyncRef);

  SysState = SYS.GetTriggerConnectState(trOut1, SYNC_REF_SOURCE_SEQUENCE);
  SysSyncRef = SYS.GetTriggerSyncRef(trOut1, SYNC_REF_SOURCE_SEQUENCE);
  CHECK_EQUAL(CONNECT_ON, SysState);
  CHECK_EQUAL("SysTrigOut1ToVi1SysTrigIn1", SysSyncRef);
  SysState = SYS.GetTriggerConnectState(trOut1, SYNC_REF_SOURCE_CPU);
  SysSyncRef = SYS.GetTriggerSyncRef(trOut1, SYNC_REF_SOURCE_CPU);
  CHECK_EQUAL(CONNECT_OFF, SysState);
  CHECK_EQUAL("", SysSyncRef);

  SYS.ConnectSyncRef("trOut1", "SysTrigOut1ToVi1SysTrigIn1", SYNC_REF_SOURCE_CPU); // noop
  SysState = SYS.GetTriggerConnectState(trOut1);
  SysSyncRef = SYS.GetTriggerSyncRef(trOut1);
  CHECK_EQUAL(CONNECT_ON, SysState);
  CHECK_EQUAL("SysTrigOut1ToVi1SysTrigIn1", SysSyncRef);
  SysState = SYS.GetTriggerConnectState(trOut1, SYNC_REF_SOURCE_SEQUENCE);
  SysSyncRef = SYS.GetTriggerSyncRef(trOut1, SYNC_REF_SOURCE_SEQUENCE);
  CHECK_EQUAL(CONNECT_OFF, SysState);
  CHECK_EQUAL("", SysSyncRef);

  SysState = SYS.GetTriggerConnectState(trIn2);
  SysSyncRef = SYS.GetTriggerSyncRef(trIn2);
  CHECK_EQUAL(CONNECT_OFF, SysState);
  CHECK_EQUAL("", SysSyncRef);

  SysState = SYS.GetTriggerConnectState(trOut2);
  SysSyncRef = SYS.GetTriggerSyncRef(trOut2);
  CHECK_EQUAL(CONNECT_ON, SysState);
  CHECK_EQUAL("SysTrigOut2ToVi2SDUSyncInSysTrigIn4_5_8", SysSyncRef);

  SysState = SYS.GetTriggerConnectState(trIn3);
  SysSyncRef = SYS.GetTriggerSyncRef(trIn3);
  CHECK_EQUAL(CONNECT_ON, SysState);
  CHECK_EQUAL("SDUSyncOutToSysTrigIn3", SysSyncRef);

  SysState = SYS.GetTriggerConnectState(trOut3);
  SysSyncRef = SYS.GetTriggerSyncRef(trOut3);
  CHECK_EQUAL(CONNECT_OFF, SysState);
  CHECK_EQUAL("", SysSyncRef);

  SysState = SYS.GetTriggerConnectState(trIn4);
  SysSyncRef = SYS.GetTriggerSyncRef(trIn4);
  CHECK_EQUAL(CONNECT_ON, SysState);
  CHECK_EQUAL("SysTrigOut2ToVi2SDUSyncInSysTrigIn4_5_8", SysSyncRef);

  SysState = SYS.GetTriggerConnectState(trIn5);
  SysSyncRef = SYS.GetTriggerSyncRef(trIn5);
  CHECK_EQUAL(CONNECT_ON, SysState);
  CHECK_EQUAL("SysTrigOut2ToVi2SDUSyncInSysTrigIn4_5_8", SysSyncRef);

  ConnectStateM1D SysStateM1D = SYS.GetTriggerConnectState(pinTrigsIn);
  StringS1D SysSyncRefS1D = SYS.GetTriggerSyncRef(pinTrigsIn);
  CHECK_EQUAL(CONNECT_ON, SysStateM1D);
  CHECK_EQUAL("SysTrigOut2ToVi2SDUSyncInSysTrigIn4_5_8", SysSyncRefS1D);

  // make sure ReadTriggerState() returns 'false' after load synctable
  CHECK_EQUAL(false, SYS.ReadTriggerState(PinsTrigIn, UTL_VOID));

#ifdef DEBUG_SPR138727
  Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
  cap->setS("TesterBus.ErrorStatus","*");
//  Core::TesterBus::ErrorStatus errStat;
//  bool stat(Core::TesterBusIf().checkAndClearStatus(errStat, "SyncDump"));
  std::cout << "\nMessageDump:"<< std::endl;
  Core::TesterBusIf().displayEvents(std::cout);
#endif

  DumpDebug1ML("GenerateTrigger");
  SYS.GenerateTrigger(PinsTrigOut);
  TIME.Wait(0.5);

#ifdef DEBUG_SPR138727
  sched_yield();
  sched_yield();
  sched_yield();
  std::cout << "\ndetected Messages:" << std::endl;
  Core::TesterBusIf().displayEvents(std::cout);
  cap->setS("TesterBus.ErrorStatus","*");
#endif

  DumpDebug1ML("ReadTriggerState");
  BoolM1D simBoolM1D(PinsTrigIn.GetNumPins(), true);
  CHECK_EQUAL(true, SYS.ReadTriggerState(PinsTrigIn, simBoolM1D));

  DumpDebug1ML("ClearTrigger");
  SYS.ClearTrigger("trIn4");
  CHECK_EQUAL(false, SYS.ReadTriggerState("trIn4", UTL_VOID));
  // event log stored per EventMessage, thus clear applies to all trIn of EventMessage
  BoolM1D simBoolM1DnoTrIns(simBoolM1D);// trIn4+trIn5+trIn8+trIn1+trIn3
  simBoolM1DnoTrIns.SetValue(0, false); // trIn4
  simBoolM1DnoTrIns.SetValue(1, false); // trIn5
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
  SYS.DisconnectSyncRef("trOut1"); // noop
  SYS.DisconnectSyncRef("trIn1"); // noop
  SYS.DisconnectSyncRef("trOut2"); // noop
  SYS.DisconnectSyncRef("trIn3"); // noop
  SYS.DisconnectSyncRef("pinSyncIn");
  SYS.DisconnectSyncRef("pinSyncOut");
  SYS.DisconnectSyncRef(PinsTrigIn); // noop
  SYS.DisconnectSyncRef("pinAllTrigsOut"); // noop
  VI.DisconnectSourceTrigger("pinVi1", VI_TRIGGER_START);
  VI.DisconnectMeasureTrigger("pinVi2", VI_TRIGGER_START);

  DumpDebug1ML("Connect SYSTRIGOUT_1, SysTrigOut1ToVi1SysTrigIn1");
  // test SYS.ConnectSyncRef(), SYS.GenerateTrigger(), SYS.ReadTriggerState(), SYS.ClearTrigger()
  // by connecting different SyncRefs with similar source pin but different destination pin (SPR187799)
  SYS.ConnectSyncRef(trOut1, "SysTrigOut1ToVi1SysTrigIn1");
  SYS.ConnectSyncRef(trIn1,  "SysTrigOut1ToVi1SysTrigIn1");
  SYS.GenerateTrigger(trOut1); // SYSTRIGOUT_1 -> SYSTRIGIN_1
  TIME.Wait(0.5);

  BoolM1D simTrigInBoolM1D(1, true);
  CHECK_EQUAL(true, SYS.ReadTriggerState(trIn1, simTrigInBoolM1D));
  CHECK_EQUAL(false, SYS.ReadTriggerState(trIn4, UTL_VOID));
  SYS.ClearTrigger(trIn1);
  CHECK_EQUAL(false, SYS.ReadTriggerState(trIn1, UTL_VOID));
  
  SYS.DisconnectSyncRef(trOut1);
  SYS.DisconnectSyncRef(trIn1);

  DumpDebug1ML("Connect SYSTRIGOUT_1, SysTrigOut1ToVi1SysTrigIn4 (different destination)");
  SYS.ConnectSyncRef(trOut1, "SysTrigOut1ToVi1SysTrigIn4");
  SYS.ConnectSyncRef(trIn4,  "SysTrigOut1ToVi1SysTrigIn4");
  SYS.GenerateTrigger(trOut1); // SYSTRIGOUT_1 -> SYSTRIGIN_4
  TIME.Wait(0.5);

  BoolM1D simTrigIn2BoolM1D(1, true);
  CHECK_EQUAL(true, SYS.ReadTriggerState(trIn4, simTrigIn2BoolM1D));
  CHECK_EQUAL(false, SYS.ReadTriggerState(trIn1, UTL_VOID));
  SYS.ClearTrigger(trIn4);
  CHECK_EQUAL(false, SYS.ReadTriggerState(trIn4, UTL_VOID));

  SYS.DisconnectSyncRef(trOut1);
  SYS.DisconnectSyncRef(trIn4);

  DumpDebug1ML("Connect SYSTRIGIN_4, SysTrigOut2ToVi2SDUSyncInSysTrigIn4_5_8");
  // test SYS.ConnectSyncRef(), SYS.GenerateTrigger(), SYS.ReadTriggerState(), SYS.ClearTrigger()
  // by connecting different SyncRefs with similar destination pin but different source pin (SPR186879)
  SYS.ConnectSyncRef(trOut2, "SysTrigOut2ToVi2SDUSyncInSysTrigIn4_5_8");
  SYS.ConnectSyncRef(trIn4,  "SysTrigOut2ToVi2SDUSyncInSysTrigIn4_5_8");
  SYS.GenerateTrigger(trOut2);  // SYSTRIGOUT_2 -> SYSTRIGIN_4
  TIME.Wait(0.5);

  BoolM1D simTrigIn3BoolM1D(1, true);
  CHECK_EQUAL(true, SYS.ReadTriggerState(trIn4, simTrigIn3BoolM1D));
  CHECK_EQUAL(false, SYS.ReadTriggerState(trIn1, UTL_VOID));
  SYS.ClearTrigger(trIn4);
  CHECK_EQUAL(false, SYS.ReadTriggerState(trIn4, UTL_VOID));

  SYS.DisconnectSyncRef(trOut2);
  SYS.DisconnectSyncRef(trIn3);

  DumpDebug1ML("Connect SYSTRIGIN_4, SysTrigOut1ToVi1SysTrigIn4 (different source)");
  SYS.ConnectSyncRef(trOut1, "SysTrigOut1ToVi1SysTrigIn4");
  SYS.ConnectSyncRef(trIn4,  "SysTrigOut1ToVi1SysTrigIn4");
  SYS.GenerateTrigger(trOut1); // SYSTRIGOUT_1 -> SYSTRIGIN_4
  TIME.Wait(0.5);

  BoolM1D simTrigIn4BoolM1D(1, true);
  CHECK_EQUAL(true, SYS.ReadTriggerState(trIn4, simTrigIn4BoolM1D));
  CHECK_EQUAL(false, SYS.ReadTriggerState(trIn1, UTL_VOID));
  SYS.ClearTrigger(trIn4);
  CHECK_EQUAL(false, SYS.ReadTriggerState(trIn4, UTL_VOID));

  SYS.DisconnectSyncRef(trOut1);
  SYS.DisconnectSyncRef(trIn4);

  unsetenv("UTL_EVENT_CAPTURE_ENABLE");
}

#if 0
TEST(SystemCallback)
{
  DumpDebug0("SystemCallback");
//TODO  DumpDebug1ML("InstallDriverCallbackHandler");
//TODO  DumpDebug1ML("UninstallDriverCallbackHandler");
}
#endif
TEST(DMM)
{
  DumpDebug0("DMM");
  if (isVTAP){
    DumpDebug0(" Skipping DMM ABUS CONNECT. It is Not supported on VTAP");
    return;
  }
  PinM pinCal("pinCal");
  PinM pinDmm("pinDmm");
  if (!isSim()) {
    DumpDebug1ML("Initialize");
    DMM.Initialize(pinDmm);
  }

  DumpDebug1ML("SetMeasureMode, GetMeasureMode");
  enum { DMMModeSize = 4 };
  DMM_MEASURE_MODE modes[DMMModeSize] = {DMM_MODE_MEASURE_V, DMM_MODE_MEASURE_I, DMM_MODE_MEASURE_R2W, DMM_MODE_MEASURE_R4W};
  for (int ddx = 0; ddx < DMMModeSize; ++ddx) {
    DMM.SetMeasureMode(pinDmm, modes[ddx]);
    CHECK_EQUAL(modes[ddx], DMM.GetMeasureMode(pinDmm));
  }

  SYS.Connect(pinCal, SYS_PATH_DUT, SYS_MODE_ABUS, pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  CHECK_EQUAL(DMM_MODE_MEASURE_V, DMM.GetMeasureMode(pinDmm));
  CHECK_EQUAL(CONNECT_ON, DMM.GetConnectState(pinDmm));
//TODO  DumpDebug1ML("GetconnectState");
  DumpDebug1ML("SetMeasureSamples");
  DMM.SetMeasureSamples(pinDmm, 1);
  DumpDebug1ML("GetMeasureSamples");
  CHECK_EQUAL(1, DMM.GetMeasureSamples(pinDmm));

  if (!isSim()) {
    FloatM measure;
    DumpDebug1ML("Measure");
    DMM.Measure(pinDmm, 5.0, 10e-6, measure, 2.0);
    DumpDebug1ML("GetMeasureRange");
    CHECK_CLOSE(10.0, DMM.GetMeasureRange(pinDmm), 1e-10);
    DumpDebug1ML("GetMeasureResolution");
    CHECK_CLOSE(10e-6, DMM.GetMeasureResolution(pinDmm), 1e-10);
  }
  DMM.SetMeasureSamples(pinDmm, 12);
  CHECK_EQUAL(12, DMM.GetMeasureSamples(pinDmm));

//TODO  DumpDebug1ML("MeasurePower");
//TODO  DumpDebug1ML("GetPowerFrequency");
//TODO  DumpDebug1ML("GetPowerLevel");

  SYS.Disconnect(pinCal, pinDmm);
  CHECK_EQUAL(CONNECT_OFF, DMM.GetConnectState(pinDmm));
}

TEST(READ_WRITE_DUT_BOARD_USER_SPACE)
{
    BoardInfoStruct info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    int partNum = 1505;
    if (isVTAP)
      partNum = 1713;

    if (!isSim() && ((974 != info.Prefix) || (partNum != info.PartNumber)))
      {
	std::cout << "Wrong loadboard is installed, must be 974-"<<partNum<<" DMDx EEPROM JIG" << std::endl;
	CHECK_EQUAL(974, info.Prefix);
	CHECK_EQUAL(partNum, info.PartNumber);
	return;
      }

    //test the exceptional case when user tries to read/write more bytes than will fit into eeprom
    //the errors will be recorded in .err file
    UnsignedS1D dat;
    const UnsignedS addr = 9;
    const UnsignedS cnt = 62000;
    const UnsignedS cnt1 = 4;
    const UnsignedS1D simS1D(cnt, 15);
    SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, addr, cnt, dat, simS1D); //the error is 61436
    SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, addr, cnt1, dat, simS1D); // Throws module ID not found error
    UnsignedS1D w_data(cnt, 4);
    SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, addr, w_data);
    //end of exceptional case testing
  
    UnsignedS save;
    const UnsignedS address = 1;
    const UnsignedS simulatedData = 14;
    DUT_BOARD_IDPROM currPROM(DUT_BOARD_MAIN);
    for (int i = 0;i < 2;i++) { // Check both DUT_BOARD_MAIN and DUT_BOARD_AUX7
      SYS.ReadDUTBoardInfo(currPROM, address, save, simulatedData);
      
      UnsignedS write_data(5);
      SYS.WriteDUTBoardInfo(currPROM, address, write_data);

      UnsignedS read_data;
      SYS.ReadDUTBoardInfo(currPROM, address, read_data, simulatedData);

      if (isSim())
    	CHECK_EQUAL(read_data, simulatedData);
      else
    	CHECK_EQUAL(read_data, write_data);

      //restore previous data
      write_data = save;
      SYS.WriteDUTBoardInfo(currPROM, address, write_data);
      currPROM = DUT_BOARD_AUX7;
    }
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
    	CHECK_EQUAL(read_dataS1D, simulatedDataS1D);
    else
    	CHECK_EQUAL(read_dataS1D, write_dataS1D);

    //restore previous data
    write_dataS1D = saveS1D;
    SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, address, write_dataS1D);

}

TEST(ExtendedValidationMessage)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    UTL_ReportExtValidationError("This should not show up");
    EV_CURTP->SetExtendedValidationMode(true);
    UTL_DRIVER_MANAGER::SetExtendedValidation(EV_CURTP->GetExtendedValidationMode());
    CHECK_EQUAL (true, UTL_DRIVER_MANAGER::IsExtendedValidation());
    UTL_ReportExtValidationError("From Test_UTL_ReportExtValidationError");
    UTL_ReportExtValidationWarning("From Test_UTL_ReportExtValidationWarning");
}
