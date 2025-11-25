/***************************************************************************
 *  Description: Unit test for the MP1BoardCalData class
 *  Created: dlam, 01/14/13
 *
 ***************************************************************************/

#include "unit_test/LtxSutMacros.h"
#include "cosmlib/bitmask/BitMask.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "config/phx_lbrd_mainstreet/MainStreetLoadboard.h"
#include "config/phx_lbrd_mainstreet/Tcal_FC.h"
#include "config/phx_lbrd_mainstreet/TcalFBCalData.h"


using namespace LTXC;
using namespace DCV;

namespace {
  int slot(224);   // First loadboard handler
  int channel(1);  // Here, channel refers to one of the common nodes on the FB.
	CommonSys::LoadBoard *parentLB(0);
	Core::I2C_Bus *i2c(0);
  Core::Instrument  *instr(0);
	CommonSys::LoadBoard *mainStreetLB(0);
  CommonSys::Tcal_FC *FBmodule(0);

  bool isDebug() {
    static bool debug = !!::getenv("MP1_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " " << padding << std::endl;
    }
  }

}  // namespace;

TEST(Initialization)
{
	// The test requires a fingerboard object (an FCIdMod object) to operate on.
	// Working back from there, I believe we need a MAINSTREET object (derived
	// from Loadboard) to contain the FCIdMod object, and an I2C bus object.

  instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
	mainStreetLB = dynamic_cast<CommonSys::LoadBoard *>(instr);
	// 'name' below means Fingercard in slot 6 -- for sim, the name is
	// arbitrary, and so is the devId.
	//CommonSys::FCIdMod FBmodule(*parentLB, "FingerSlot6Id" /*name*/, *i2c, 0x58 /*devId*/ );
  FBmodule = new CommonSys::Tcal_FC(*mainStreetLB, "FingerSlot6Id" /*name*/, *i2c, 0x58 /*devId*/ );


  CHECK_EQUAL(false, ! (&FBmodule));
}

TEST(FactoryOnlyCalTest)
{
  char *tname = getenv("LTX_TESTER");
  std::cout << "TesterName=" << ((!tname) ? "EMPTY" : tname) << std::endl;
  DumpDebug0("FactoryOnlyCalTest");

  DumpDebug1("reference");
  TcalFBCalData &calData(TcalFBCalData::reference((*FBmodule), LTXC::Core::InstrCal::FACTORY_CAL));

//  DumpDebug1("getSerialNumber");
//  CHECK_EQUAL("0", calData.getSerialNumber());
  DumpDebug1("isValid");
  CHECK_EQUAL(false, calData.isValid());

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource myRsrcsToTest("AllSystemResources"); 
  LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
  DumpDebug1("Board: defaultRegisters");
  //calData.writeDefaultsToHw(hwc);

  {
    DumpDebug1("levels");
    LTXC::Cosmos::ConstArrayOfDouble const &valDefault(calData.factoryCal.levels.getDefault());
    LTXC::Core::CalData::Element const &elemR(calData.factoryCal.levels.getElement()[channel]);
    CHECK_EQUAL(valDefault[channel], elemR.getD());
    LTXC::Core::CalData::Element &elemW(calData.factoryCal.levels.accessElement()[channel]);
    elemW.setD(2);
    CHECK_EQUAL(2, elemR.getD());
    elemW.setDArray(valDefault);
    LTXC::Cosmos::ConstArrayOfDouble const &value(elemR.getDArray());
    for (int idx(0); idx < NUM_FB_CAL_NODES; ++idx)
      CHECK_EQUAL(valDefault[idx], value[idx]);
  }
  {
    DumpDebug1("groupOffset");
    LTXC::Cosmos::ConstArrayOfDouble const &valDefault(calData.factoryCal.groupOffset.getDefault());
    LTXC::Core::CalData::Element const &elemR(calData.factoryCal.groupOffset.getElement()[channel]);
    CHECK_EQUAL(valDefault[channel], elemR.getD());
    LTXC::Core::CalData::Element &elemW(calData.factoryCal.groupOffset.accessElement()[channel]);
    elemW.setD(200e-9);
    CHECK_EQUAL(200e-9, elemR.getD());
    elemW.setDArray(valDefault);
    LTXC::Cosmos::ConstArrayOfDouble const &value(elemR.getDArray());
    for (int idx(0); idx < NUM_FB_CAL_NODES; ++idx)
      CHECK_EQUAL(valDefault[idx], value[idx]);
  }

  DumpDebug0("NoCalWithoutCalFileTest");
  DumpDebug1("reference");
  TcalFBCalData &calData1(TcalFBCalData::reference((*FBmodule), LTXC::Core::InstrCal::READONLY_CAL));

//  DumpDebug1("getSerialNumber");
//  CHECK_EQUAL("0", calData1.getSerialNumber());
  DumpDebug1("isValid");
  CHECK_EQUAL(false, calData1.isValid());

  DumpDebug1("defaultRegisters");
  calData1.writeDefaultsToHw(hwc);
  DumpDebug1("writeDataToHw");
  calData1.writeDataToHw(hwc);
  DumpDebug1("save negative test");
  CHECK_THROW(calData1.save(), LTXC::Cosmos::RuntimeError); // neg test
}



TEST(NoCalWithExistingCalFileTest)
{
  DumpDebug0("NoCalTestWithExistingCalFile");

  DumpDebug1("reference");
  TcalFBCalData &calData(TcalFBCalData::reference((*FBmodule), LTXC::Core::InstrCal::READONLY_CAL));

//  DumpDebug1("getSerialNumber");
//  CHECK_EQUAL("0", calData.getSerialNumber());
  DumpDebug1("isValid");
  CHECK_EQUAL(false, calData.isValid());

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource myRsrcsToTest("AllSystemResources"); 
  LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
  DumpDebug1("defaultRegisters");
  calData.writeDefaultsToHw(hwc);
  DumpDebug1("writeDataToHw");
  calData.writeDataToHw(hwc);
  DumpDebug1("save negative test");
  CHECK_THROW(calData.save(), LTXC::Cosmos::RuntimeError); // neg test
}

SIMPLE_RUN_ALL();
