/***************************************************************************
 *  Description: Unit test for the AT1xCalData class
 *  Created: Adel, 10/14/16
 *
 ***************************************************************************/

#include "unit_test/LtxSutMacros.h"
#include "boost/lexical_cast.hpp"
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace LTXC::AT1x;

namespace {
  class ForceUtlInvStartupMode {
  public:
    ForceUtlInvStartupMode() { // Force to not load IDrivers.  Do this by running as UtlInv
      LTXC::Cosmos::EnvAccess::putStr("1", "EVTC_CMI_NOLOAD"); // Do not run CmiService for FPGA loading.
    }
    ~ForceUtlInvStartupMode() {
    }
  };
  ForceUtlInvStartupMode makeRunAsUtlInv_so_IDriversDoNotLoad;

  int slot(3);
  int channel(1);
  LTXC::Core::Instrument *instr(0);

  bool isDebug() {
    static bool debug = !!::getenv("AT1x_DEBUG");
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
}
TEST(FactoryOnlyCalTest)
{
  char *tname = getenv("LTX_TESTER");
  std::cout << "TesterName=" << ((!tname) ? "EMPTY" : tname) << std::endl;
  DumpDebug0("FactoryOnlyCalTest");

  DumpDebug1("reference");
  AT1xCalData &calData(AT1xCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FACTORY_CAL));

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
  AT1xCalData &calData1(AT1xCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));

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
  AT1xCalData &calData(AT1xCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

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

  // return;

  DumpDebug1("reference");
  AT1xCalData &calData(AT1xCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FACTORY_CAL | LTXC::Core::InstrCal::FIELD_CAL));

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

  DumpDebug1("Leaf: getDefault, R/W access");

  struct NodesDArray {
    LTXC::Core::InstrCal::DArray &node;
    int const index;
  } nodesDArray[] = {
    {calData.centralCal.attenuator, 0},
    {calData.centralCal.attenuator, 1},
    {calData.centralCal.noAttenuator, 0},
 };
  maxNdx = sizeof(nodesDArray) / sizeof(NodesDArray);

  for (int ndx(0); ndx < maxNdx; ++ndx) {
    int const index(nodesDArray[ndx].index);
    LTXC::Cosmos::ConstArrayOfDouble const &valDefault(nodesDArray[ndx].node.getDefault());
    int const size(valDefault.size());
    double vald[size];
    double step(0.1);
    DumpDebug1(nodesDArray[ndx].node.getNodePath().cString());
    LTXC::Core::CalData::Element const &elemR(nodesDArray[ndx].node.getElement()[index]);
    for (int idx(0); idx < size; ++idx) {
      CHECK_EQUAL(valDefault[idx], elemR.getD(idx));
      vald[idx] = valDefault[idx] + step;
      step += 0.1;
    }
    nodesDArray[ndx].node.accessElement()[index].setDArray(LTXC::Cosmos::ConstArrayOfDouble(vald, size, false));
    for (int idx(0); idx < size; ++idx)
      CHECK_EQUAL(vald[idx], elemR.getD(idx));
    int jdx(size >> 1);
    int jndex(index);
    nodesDArray[ndx].node.accessElement()[jndex].setD(-vald[jdx], jdx);
    CHECK_EQUAL(-vald[jdx], nodesDArray[ndx].node.getElement()[jndex].getD(jdx));
  }

  struct Nodes2DArray {
    LTXC::Core::InstrCal::DArray &node;
    int const index1;
    int const index2;
  } nodes2DArray[] = {
    {calData.cmr.cmrr,    RANGE_POS,    channel},
    {calData.cmr.cmrr,    RANGE_NEG,    channel},
    {calData.ppmu.mi,     RANGE_POS,    channel},
    {calData.ppmu.mi,     RANGE_NEG,    channel},
    {calData.ppmu.fv,     RANGE_POS,    channel},
    {calData.ppmu.fv,     RANGE_NEG,    channel},
    {calData.wfms.mv,     ADC_SECTION0, channel},
    {calData.wfms.mv,     ADC_SECTION1, channel},
    {calData.wfms.mv,     ADC_SECTION2, channel},
    {calData.wfms.mv,     ADC_SECTION3, channel},
    {calData.wfms.mv,     ADC_SECTION4, channel},
    {calData.wfms.mv,     ADC_SECTION5, channel},
    {calData.wfms.mv,     ADC_SECTION6, channel},
    {calData.wfms.mv,     ADC_SECTION7, channel},
  };
  maxNdx = sizeof(nodes2DArray) / sizeof(Nodes2DArray);

  for (int ndx(0); ndx < maxNdx; ++ndx) {
    int const index1(nodes2DArray[ndx].index1);
    int const index2(nodes2DArray[ndx].index2);
    LTXC::Cosmos::ConstArrayOfDouble const &valDefault(nodes2DArray[ndx].node.getDefault());
    int const size(valDefault.size());
    double vald[size];
    double step(0.1);
    DumpDebug1(nodes2DArray[ndx].node.getNodePath().cString());
    LTXC::Core::CalData::Element const &elemR(nodes2DArray[ndx].node.getElement()[index1][index2]);
    for (int idx(0); idx < size; ++idx) {
      CHECK_EQUAL(valDefault[idx], elemR.getD(idx));
      vald[idx] = valDefault[idx] + step;
      step += 0.1;
    }
    nodes2DArray[ndx].node.accessElement()[index1][index2].setDArray(LTXC::Cosmos::ConstArrayOfDouble(vald, size, false));
    for (int idx(0); idx < size; ++idx)
      CHECK_EQUAL(vald[idx], elemR.getD(idx));
    int jdx(size >> 1);
    int jndex2(index2);
    if (jndex2)
      ++jndex2;
    nodes2DArray[ndx].node.accessElement()[index1][jndex2].setD(-vald[jdx], jdx);
    CHECK_EQUAL(-vald[jdx], nodes2DArray[ndx].node.getElement()[index1][jndex2].getD(jdx));
  }

  struct Nodes3DArray {
    LTXC::Core::InstrCal::DArray &node;
    int const index;
  } nodes3DArray[] = {
    {calData.linVTerm.vterm, channel},
    {calData.wfmsHwOffset.hwOffset, channel},
    {calData.wfmsInputVoltage.inputVoltage, channel},
    {calData.timingCal.t_digp2dig, channel},
    {calData.timingCal.t_dig2ac, channel},
    {calData.timingCal.t_dig2wfms, channel},
    {calData.timingCal.t_p2ac, channel},
    {calData.timingCal.t_wfms2ac, channel},
    {calData.timingCal.t_ch2tref_tc, channel},
    {calData.timingCal.t_trp2tref, 0},
    {calData.timingCal.t_wfms2fpga, 0},
    {calData.timingCal.t_tref2fpga, 0},
    {calData.pathResistance.r_dc2dut, channel},
    {calData.pathResistance.r_dig2dut, channel}
 };
  maxNdx = sizeof(nodes3DArray) / sizeof(Nodes3DArray);

  for (int ndx(0); ndx < maxNdx; ++ndx) {
    int const index(nodes3DArray[ndx].index);
    LTXC::Cosmos::ConstArrayOfDouble const &valDefault(nodes3DArray[ndx].node.getDefault());
    int const size(valDefault.size());
    double vald[size];
    double step(0.1);
    DumpDebug1(nodes3DArray[ndx].node.getNodePath().cString());
    LTXC::Core::CalData::Element const &elemR(nodes3DArray[ndx].node.getElement()[index]);
    for (int idx(0); idx < size; ++idx) {
      CHECK_EQUAL(valDefault[idx], elemR.getD(idx));
      vald[idx] = valDefault[idx] + step;
      step += 0.1;
    }
    nodes3DArray[ndx].node.accessElement()[index].setDArray(LTXC::Cosmos::ConstArrayOfDouble(vald, size, false));
    for (int idx(0); idx < size; ++idx)
      CHECK_EQUAL(vald[idx], elemR.getD(idx));
    int jdx(size >> 1);
    nodes3DArray[ndx].node.accessElement()[index].setD(-vald[jdx], jdx);
    CHECK_EQUAL(-vald[jdx], nodes3DArray[ndx].node.getElement()[index].getD(jdx));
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
  AT1xCalData &calData(AT1xCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));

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
