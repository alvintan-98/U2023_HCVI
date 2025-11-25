/***************************************************************************
 *  Description: Unit test for the PADps1CalData class
 *  Created: dlam, 05/25/16
 *
 ***************************************************************************/

#include "unit_test/LtxSutMacros.h"
#include "boost/lexical_cast.hpp"
#include "support_lib/padps1/PADps1CalData.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace LTXC::PADPS1;

namespace {
  // Force to not load IDrivers. Do this by running as UtlInv
  class ForceUtlInvStartupMode {
  public:
    ForceUtlInvStartupMode() {
      LTXC::Cosmos::EnvAccess::putStr("1", "EVTC_CMI_NOLOAD"); // Do not run CmiService for FPGA loading.
    }
    ~ForceUtlInvStartupMode() {
    }
  };
  ForceUtlInvStartupMode makeRunAsUtlInv_so_IDriversDoNotLoad;

  int slot(5);
  int channel(1);
  LTXC::Core::Instrument *instr(0);

  bool isDebug() {
    static bool debug = !!::getenv("PADPS1_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " " << padding << std::endl;
    }
  }

  // reentrant test of each Characterizers
  void testCharacterizers(LTXC::Core::HWContext &hwc, LTXC::Core::InstrCal::Characterizer const &parent, bool isWriteDefaultsToHw) {
    LTXC::Core::InstrCal::Characterizer::List const &childrens(parent.getChildren());
    for (LTXC::Core::InstrCal::Characterizer::List::const_iterator itr(childrens.begin()), iEnd(childrens.end()); itr != iEnd; ++itr) {
      LTXC::Core::InstrCal::Characterizer const &child(*(*itr));
      DumpDebug1("  -> "+std::string(child.getNodePath()));
      if (isWriteDefaultsToHw)
        child.writeDefaultsToHw(hwc);
      else
        child.writeDataToHw(hwc);
      testCharacterizers(hwc, child, isWriteDefaultsToHw);
    }
  }
}

TEST(Initialization)
{
  instr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
  std::cout <<(*instr)<<std::endl;
}

TEST(FactoryOnlyCalTest)
{
  char *tname = getenv("LTX_TESTER");
  std::cout << "TesterName=" << ((!tname) ? "EMPTY" : tname) << std::endl;
  DumpDebug0("FactoryOnlyCalTest");

  DumpDebug1("reference");
  PADps1CalData &calData(PADps1CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FACTORY_CAL));

  DumpDebug1("isValid");
  CHECK_EQUAL(false, calData.isValid());

  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
  LTXC::Core::Resource myRsrcsToTest("AllSystemResources"); 
  LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
  DumpDebug1("Board: defaultRegisters");
  calData.writeDefaultsToHw(hwc);

  DumpDebug1("writeDataToHw");
  calData.writeDataToHw(hwc);
  DumpDebug1("save");
  calData.save();


  DumpDebug0("NoCalWithoutCalFileTest");
  DumpDebug1("reference");
  PADps1CalData &calData1(PADps1CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));

  DumpDebug1("isValid");
  CHECK_EQUAL(false, calData1.isValid());

  DumpDebug1("defaultRegisters");
  calData1.writeDefaultsToHw(hwc);
  DumpDebug1("writeDataToHw");
  calData1.writeDataToHw(hwc);
  DumpDebug1("save negative test");
  CHECK_THROW(calData1.save(), LTXC::Cosmos::RuntimeError); // neg test
}

TEST(FieldOnlyCalTest)
{
  DumpDebug0("FieldOnlyCalTest");

  DumpDebug1("reference");
  PADps1CalData &calData(PADps1CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

  DumpDebug1("isValid");
  CHECK_EQUAL(false, calData.isValid());

  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
  LTXC::Core::Resource myRsrcsToTest("AllSystemResources"); 
  LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
  DumpDebug1("defaultRegisters");
  calData.writeDefaultsToHw(hwc);
  DumpDebug1("writeDataToHw");
  calData.writeDataToHw(hwc);
  DumpDebug1("save");
  calData.save();
}

TEST(FactoryAndFieldCalTest)
{
  DumpDebug0("FactoryAndFieldCalTest");

  DumpDebug1("reference");
  PADps1CalData &calData(PADps1CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FACTORY_CAL | LTXC::Core::InstrCal::FIELD_CAL));

  DumpDebug1("isValid");
  CHECK_EQUAL(false, calData.isValid());

  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
  LTXC::Core::Resource myRsrcsToTest("AllSystemResources"); 
  LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
  DumpDebug1("Board: writeDefaultsToHw");
  calData.writeDefaultsToHw(hwc);
  DumpDebug1("Nodes: writeDefaultsToHw");
  testCharacterizers(hwc, calData.getRoot(), true);

  int maxNdx = 0;

  struct Nodes2DArray {
    LTXC::Core::InstrCal::DArray &node;
    int const index1;
    int const index2;
  } nodes2DArray[] = {
    {calData.mv, RANGEMV_4V , channel},
    {calData.mi, RANGEI_5mA, channel},
    {calData.fv, RANGEFV_8V , channel},
    {calData.fi, RANGEI_50uA , channel},
  };
  maxNdx = sizeof(nodes2DArray) / sizeof(Nodes2DArray);
  for (int ndx(0); ndx < maxNdx; ++ndx) {
    int const index1(nodes2DArray[ndx].index1);
    int const index2(nodes2DArray[ndx].index2);
    nodes2DArray[ndx].node.selectDefault(index1);
    LTXC::Cosmos::ConstArrayOfDouble const &valDefault(nodes2DArray[ndx].node.getDefault());
    int const size(valDefault.size());
    double vald[size];
    double step(0.001);
    DumpDebug1(nodes2DArray[ndx].node.getNodePath().cString());
    LTXC::Core::CalData::Element const &elemR(nodes2DArray[ndx].node.getElement()[index1][index2]);
    for (int idx(0); idx < size; ++idx) {
      CHECK_EQUAL(valDefault[idx], elemR.getD(idx));
      vald[idx] = valDefault[idx] + step;
      step += 0.001;
    }
    nodes2DArray[ndx].node.accessElement()[index1][index2].setDArray(LTXC::Cosmos::ConstArrayOfDouble(vald, size, false));
    for (int idx(0); idx < size; ++idx)
      CHECK_EQUAL(vald[idx], elemR.getD(idx));
    int jdx((size > 2) ? (size >> 1) : 0);
    int jndex2(index2);
    if (jndex2)
      ++jndex2;
    nodes2DArray[ndx].node.accessElement()[index1][jndex2].setD(-vald[jdx], jdx);
    CHECK_EQUAL(-vald[jdx], nodes2DArray[ndx].node.getElement()[index1][jndex2].getD(jdx));
  }

  DumpDebug1("Board: writeDataToHw");
  calData.writeDataToHw(hwc);
  DumpDebug1("Nodes: writeDataToHw");
  testCharacterizers(hwc, calData.getRoot(), false);

  DumpDebug1("save");
  calData.save();
}

TEST(NoCalWithExistingCalFileTest)
{
  DumpDebug0("NoCalTestWithExistingCalFile");

  DumpDebug1("reference");
  PADps1CalData &calData(PADps1CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));

  DumpDebug1("isValid");
  CHECK_EQUAL(false, calData.isValid());

  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
  LTXC::Core::Resource myRsrcsToTest("AllSystemResources"); 
  LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
  DumpDebug1("defaultRegisters");
  calData.writeDefaultsToHw(hwc);
  DumpDebug1("writeDataToHw");
  calData.writeDataToHw(hwc);
  DumpDebug1("save negative test");
  CHECK_THROW(calData.save(), LTXC::Cosmos::RuntimeError); // neg test
}

SIMPLE_RUN_ALL();
