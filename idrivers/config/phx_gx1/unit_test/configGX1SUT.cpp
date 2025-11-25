/***************************************************************************
 *  Description: Unit test for the GX1BoardCalData class
 *  Created: dlam, 01/14/13
 *
 ***************************************************************************/

#include "unit_test/LtxSutMacros.h"
#include "boost/lexical_cast.hpp"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "testerbus/manager/InstrumentTable.h"


using namespace LTXC::PHX_GX1;

namespace {
  int slot(3);
  int channel(1);
  int port(2);
  LTXC::Core::Instrument *instr(0);

  bool isDebug() {
    static bool debug = !!::getenv("GX1_DEBUG");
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

#if 1
TEST(FieldOnlyCalTest)
{
  DumpDebug0("FieldOnlyCalTest");

  DumpDebug1("instance");
  GX1BoardCalData &calData(GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

  // DumpDebug1("getSerialNumber");
  // CHECK_EQUAL("0", calData->getSerialNumber());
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
#endif


#if 1  //  TEST(FactoryAndFieldCalTest)
TEST(FactoryAndFieldCalTest)
{
  DumpDebug0("FactoryAndFieldCalTest");

  DumpDebug1("reference");
  GX1BoardCalData &calData(GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FACTORY_CAL | LTXC::Core::InstrCal::FIELD_CAL));

//  DumpDebug1("getSerialNumber");
//  CHECK_EQUAL("0", calData.getSerialNumber());
  DumpDebug1("isValid");
  CHECK_EQUAL(false, calData.isValid());

  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
  LTXC::Core::Resource myRsrcsToTest("AllSystemResources"); 
  LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
  DumpDebug1("Board: writeDefaultsToHw");
  calData.writeDefaultsToHw(hwc);
  DumpDebug1("Nodes: writeDefaultsToHw");
  testCharacterizers(hwc, calData.getRoot(), true);

  DumpDebug1("Leaf: getDefault, R/W access");
  struct NodesD {
    LTXC::Core::InstrCal::Double &node;
    int const index;
    double const valOffset;
  } nodesD[] = {
//    {calData.factoryCal.vrefTemperature, port, 10e-6},
//    {calData.factoryCal.impedance, channel, 0.1},
    {calData.adcTransfer.resistor, RESISTOR_500K, 1e3},
    {calData.adcTransfer.resistor, RESISTOR_125K, 1e3},
    {calData.adcTransfer.resistor, RESISTOR_32K,  1e3},
    {calData.adcTransfer.resistor, RESISTOR_8K,   1.0},
    {calData.adcTransfer.resistor, RESISTOR_2K,   0.1},
    {calData.adcTransfer.resistor, RESISTOR_500,  0.1},
    {calData.adcTransfer.resistor, RESISTOR_125,  0.1},
    {calData.adcTransfer.resistor, RESISTOR_33,   0.1},
    {calData.pathRes,              1,             0.2},
//    {calData.timing.deskew.drive, channel, 0.1},
//    {calData.timing.deskew.enable, channel, 0.1},
//    {calData.timing.deskew.compare, channel, 0.1},
//    {calData.timing.deskewSlotOffset, 0, 0.1},
  };
	unsigned const numNodesD = sizeof(nodesD) / sizeof(nodesD[0]);
  for (int ndx(0); ndx < numNodesD; ++ndx) {
    int const index(nodesD[ndx].index);
    double const valDefault(nodesD[ndx].node.getDefault(index));
    double const valOffset(nodesD[ndx].valOffset);
    DumpDebug1(nodesD[ndx].node.getNodePath().cString());
    LTXC::Core::CalData::Element const &elemR(nodesD[ndx].node.getElement()[index]);
    CHECK_EQUAL(valDefault, elemR.getD());
    nodesD[ndx].node.accessElement()[index].setD(valDefault + valOffset);
    CHECK_EQUAL(valDefault + valOffset, elemR.getD());
  }

  struct NodesDArray {
    LTXC::Core::InstrCal::DArray &node;
    int const index;
  } nodesDArray[] = {
    {calData.ppmu.mv,      channel},
  };
  struct NodesIArray {
    LTXC::Core::InstrCal::IArray &node;
    int const index;
  } nodesIArray[] = {
    {calData.ppmu.fv,      channel},
    {calData.ppmu.cvh,     channel},
    {calData.ppmu.cvl,     channel},
    {calData.levels.dvhhv, channel},
    {calData.levels.dvhhs, channel},
    {calData.levels.dvlhv, channel},
    {calData.levels.dvlhs, channel},
    {calData.levels.vtthv, channel},
    {calData.levels.vtths, channel},
    {calData.levels.cmph,  channel},
    {calData.levels.cmpl,  channel},
    {calData.levels.dimp,  channel},
  };


  for (int ndx(0); ndx < 1; ++ndx) {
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
    if (jndex)
      ++jndex;
    nodesDArray[ndx].node.accessElement()[jndex].setD(-vald[jdx], jdx);
    CHECK_EQUAL(-vald[jdx], nodesDArray[ndx].node.getElement()[jndex].getD(jdx));
  }

  for (int ndx(0); ndx < 12; ++ndx) {
    int const index(nodesIArray[ndx].index);
    LTXC::Cosmos::ConstArrayOfInt const &valDefault(nodesIArray[ndx].node.getDefault());
    int const size(valDefault.size());
    int    vald[size];
    int    step(1);
    DumpDebug1(nodesIArray[ndx].node.getNodePath().cString());
    LTXC::Core::CalData::Element const &elemR(nodesIArray[ndx].node.getElement()[index]);
    for (int idx(0); idx < size; ++idx) {
      CHECK_EQUAL(valDefault[idx], elemR.getI(idx));
      vald[idx] = valDefault[idx] + step;
      step += 1;
    }
    nodesIArray[ndx].node.accessElement()[index].setIArray(LTXC::Cosmos::ConstArrayOfInt(vald, size, false));
    for (int idx(0); idx < size; ++idx)
      CHECK_EQUAL(vald[idx], elemR.getI(idx));
    int jdx(size >> 1);
    int jndex(index);
    if (jndex)
      ++jndex;
    nodesIArray[ndx].node.accessElement()[jndex].setI(-vald[jdx], jdx);
    CHECK_EQUAL(-vald[jdx], nodesIArray[ndx].node.getElement()[jndex].getI(jdx));
  }


  struct Nodes2DArray {
    LTXC::Core::InstrCal::DArray &node;
    int const index1;
    int const index2;
  } nodes2DArray[] = {
    {calData.ppmu.mi, RANGEI_2_mA, channel},
  };
  struct Nodes2IArray {
    LTXC::Core::InstrCal::IArray &node;
    int const index1;
    int const index2;
  } nodes2IArray[] = {
    {calData.ppmu.fi, RANGEFI_2_mA, channel},
  };

  for (int ndx(0); ndx < 1; ++ndx) {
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
  for (int ndx(0); ndx < 1; ++ndx) {
    int const index1(nodes2IArray[ndx].index1);
    int const index2(nodes2IArray[ndx].index2);
    LTXC::Cosmos::ConstArrayOfInt const &valDefault(nodes2IArray[ndx].node.getDefault());
    int const size(valDefault.size());
    int    vald[size];
    int    step(1);
    DumpDebug1(nodes2IArray[ndx].node.getNodePath().cString());
    LTXC::Core::CalData::Element const &elemR(nodes2IArray[ndx].node.getElement()[index1][index2]);
    for (int idx(0); idx < size; ++idx) {
      CHECK_EQUAL(valDefault[idx], elemR.getI(idx));
      vald[idx] = valDefault[idx] + step;
      step += 1;
    }
    nodes2IArray[ndx].node.accessElement()[index1][index2].setIArray(LTXC::Cosmos::ConstArrayOfInt(vald, size, false));
    for (int idx(0); idx < size; ++idx)
      CHECK_EQUAL(vald[idx], elemR.getI(idx));
    int jdx(size >> 1);
    int jndex2(index2);
    if (jndex2)
      ++jndex2;
    nodes2IArray[ndx].node.accessElement()[index1][jndex2].setI(-vald[jdx], jdx);
    CHECK_EQUAL(-vald[jdx], nodes2IArray[ndx].node.getElement()[index1][jndex2].getI(jdx));
  }

#if 0 // CWLEE 0
  {
    DumpDebug1("FactoryCal.DacOverlap");
    LTXC::Cosmos::ConstArrayOfInt const &valDefault(calData.factoryCal.dacOverlap.getDefault());
    LTXC::Core::CalData::Element const &elemR(calData.factoryCal.dacOverlap.getElement()[channel]);
    LTXC::Cosmos::ConstArrayOfInt const &value(elemR.getIArray());
    for (int idx(0); idx < DAC_MAX; ++idx)
      CHECK_EQUAL(valDefault[idx], value[idx]);
    calData.factoryCal.dacOverlap.accessElement()[channel].setI(2, DAC_F1);
    CHECK_EQUAL(2, elemR.getI(DAC_F1));
  }
  {
    DumpDebug1("Ppmu.MIcmm");
    double const valDefault(calData.ppmu.micmm.getDefault());
    LTXC::Core::CalData::Element const &elemR(calData.ppmu.micmm.getElement()[RANGEI_4_mA][channel]);
    CHECK_EQUAL(valDefault, elemR.getD());
    calData.ppmu.micmm.accessElement()[RANGEI_4_mA][channel].setD(valDefault + 0.1);
    CHECK_EQUAL(valDefault + 0.1, elemR.getD());
  }
  {
    DumpDebug1("Timing.DeskewSlotOffset Attributes");
    CHECK_EQUAL(slot, calData.timing.deskewSlotOffset.getSlotId());
    calData.timing.deskewSlotOffset.setSlotId(slot + 1);
    CHECK_EQUAL(slot + 1, calData.timing.deskewSlotOffset.getSlotId());
    CHECK_EQUAL(slot, calData.timing.deskewSlotOffset.getRefSlotId());
    calData.timing.deskewSlotOffset.setRefSlotId(slot + 2);
    CHECK_EQUAL(slot + 2, calData.timing.deskewSlotOffset.getRefSlotId());
    LTXC::Cosmos::BitMask slotsUsed;
    slotsUsed += slot;
    CHECK_EQUAL(slotsUsed, calData.timing.deskewSlotOffset.getSlotsUseds());
    slotsUsed += slot + 1;
    slotsUsed += slot + 2;
    calData.timing.deskewSlotOffset.setSlotsUsed(slotsUsed);
    CHECK_EQUAL(slotsUsed, calData.timing.deskewSlotOffset.getSlotsUseds());
  }
#endif // CWLEE 0

  DumpDebug1("Board: writeDataToHw");
  calData.writeDataToHw(hwc);
  DumpDebug1("Nodes: writeDataToHw");
  testCharacterizers(hwc, calData.getRoot(), false);

  DumpDebug1("save");
  calData.save();
}
#endif  // TEST(FactoryAndFieldCalTest)

#if 1
TEST(NoCalWithExistingCalFileTest)
{
  DumpDebug0("NoCalTestWithExistingCalFile");

  DumpDebug1("reference");
  GX1BoardCalData &calData(GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));

//  DumpDebug1("getSerialNumber");
//  CHECK_EQUAL("0", calData.getSerialNumber());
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
#endif

SIMPLE_RUN_ALL();
