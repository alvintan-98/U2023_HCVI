/***************************************************************************
 *  Description: Unit test for the MP1BoardCalData class
 *  Created: dlam, 01/14/13
 *
 ***************************************************************************/

#include "unit_test/LtxSutMacros.h"
#include "boost/lexical_cast.hpp"
#include "config/phx_mp1/MP1BoardCalData.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace LTXC::MP1;

namespace {
  int slot(3);
  int channel(1);
  int port(2);
  LTXC::Core::Instrument *instr(0);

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
  MP1BoardCalData &calData(MP1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FACTORY_CAL));

  DumpDebug1("isValid");
  CHECK_EQUAL(false, calData.isValid());

  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
  LTXC::Core::Resource myRsrcsToTest("AllSystemResources"); 
  LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
  DumpDebug1("Board: defaultRegisters");
  calData.writeDefaultsToHw(hwc);

  {
    DumpDebug1("DacOverlap");
    LTXC::Cosmos::ConstArrayOfInt const &valDefault(calData.factoryCal.dacOverlap.getDefault());
    LTXC::Core::CalData::Element const &elemR(calData.factoryCal.dacOverlap.getElement()[channel]);
    CHECK_EQUAL(valDefault[DAC_F1], elemR.getI(DAC_F1));
    LTXC::Core::CalData::Element &elemW(calData.factoryCal.dacOverlap.accessElement()[channel]);
    elemW.setI(2, DAC_F1);
    CHECK_EQUAL(2, elemR.getI(DAC_F1));
    elemW.setIArray(valDefault);
    LTXC::Cosmos::ConstArrayOfInt const &value(elemR.getIArray());
    for (int idx(0); idx < DAC_MAX; ++idx)
      CHECK_EQUAL(valDefault[idx], value[idx]);
  }
  {
    DumpDebug1("Impedance");
    double const valDefault(calData.factoryCal.impedance.getDefault());
    LTXC::Core::CalData::Element const &elemR(calData.factoryCal.impedance.getElement()[channel]);
    CHECK_EQUAL(valDefault, elemR.getD());
    LTXC::Core::CalData::Element &elemW(calData.factoryCal.impedance.accessElement()[channel]);
    elemW.setD(0.1);
    CHECK_EQUAL(0.1, elemR.getD());
    elemW.setD(valDefault);
    CHECK_EQUAL(valDefault, elemR.getD());
  }

  DumpDebug1("writeDataToHw");
  calData.writeDataToHw(hwc);
  DumpDebug1("save");
  calData.save();


  DumpDebug0("NoCalWithoutCalFileTest");
  DumpDebug1("reference");
  MP1BoardCalData &calData1(MP1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));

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
  MP1BoardCalData &calData(MP1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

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
  MP1BoardCalData &calData(MP1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FACTORY_CAL | LTXC::Core::InstrCal::FIELD_CAL));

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
  struct NodesD {
    LTXC::Core::InstrCal::Double &node;
    int const index;
    double const valOffset;
  } nodesD[] = {
    {calData.factoryCal.impedance, channel, 0.1},
    {calData.adcTransfer.resistor, RANGEI_4_uA, 1e3},
    {calData.adcTransfer.resistor, RANGEI_40_uA, 100.0},
    {calData.adcTransfer.resistor, RANGEI_400_uA, 10.0},
    {calData.adcTransfer.resistor, RANGEI_4_mA, 1.0},
    {calData.adcTransfer.resistor, RANGEI_40_mA, 0.1},
    {calData.timing.deskew.drive, channel, 0.1},
    {calData.timing.deskew.enable, channel, 0.1},
    {calData.timing.deskew.compare, channel, 0.1},
    {calData.timing.deskew.drivePort, port, 2},
    {calData.timing.deskew.comparePort, port, 3},
    {calData.timing.deskewSlotOffset, 0, 0.1},
    {calData.timing.driveCreepFactor, 0, 200.0},
    {calData.timing.clockDivOffset.tx, port, 19},
    {calData.timing.clockDivOffset.atx, port, 20},
    {calData.timing.clockDivOffset.rx, port, 21},
    {calData.timing.vernierSpan.drive, channel, 55},
    {calData.timing.vernierSpan.enable, channel, 60},
    {calData.timing.vernierSpan.compare, channel, 65},
  };
  maxNdx = sizeof(nodesD) / sizeof(NodesD);
  for (int ndx(0); ndx < maxNdx; ++ndx) {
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
    {calData.ppmu.mv, channel},
    {calData.ppmu.fv, channel},
    {calData.levels.dvh, channel},
    {calData.levels.dvl, channel},
    {calData.levels.cv, channel},
    {calData.levels.vtt, channel},
    {calData.levels.analogIn, 0},
    {calData.timing.clockVernier.tx, port},
    {calData.timing.clockVernier.atx, port},
    {calData.timing.clockVernier.rx, port},
    {calData.timing.clockVernier.tref, 0},
    {calData.timing.deskew.driveLvlSwing, channel},
  };
  maxNdx = sizeof(nodesDArray) / sizeof(NodesDArray);
  for (int ndx(0); ndx < maxNdx; ++ndx) {
    int const index(nodesDArray[ndx].index);
    LTXC::Cosmos::ConstArrayOfDouble const &valDefault(nodesDArray[ndx].node.getDefault());
    int const size(valDefault.size());
    double vald[size];
    double step(0.001);
    DumpDebug1(nodesDArray[ndx].node.getNodePath().cString());
    LTXC::Core::CalData::Element const &elemR(nodesDArray[ndx].node.getElement()[index]);
    for (int idx(0); idx < size; ++idx) {
      CHECK_EQUAL(valDefault[idx], elemR.getD(idx));
      vald[idx] = valDefault[idx] + step;
      step += 0.001;
    }
    nodesDArray[ndx].node.accessElement()[index].setDArray(LTXC::Cosmos::ConstArrayOfDouble(vald, size, false));
    for (int idx(0); idx < size; ++idx)
      CHECK_EQUAL(vald[idx], elemR.getD(idx));
    int jdx((size > 2) ? (size >> 1) : 0);
    int jndex(index);
    if (jndex)
      ++jndex;
    nodesDArray[ndx].node.accessElement()[jndex].setD(-vald[jdx], jdx);
    CHECK_EQUAL(-vald[jdx], nodesDArray[ndx].node.getElement()[jndex].getD(jdx));
  }

  struct Nodes2DArray {
    LTXC::Core::InstrCal::DArray &node;
    int const index1;
    int const index2;
  } nodes2DArray[] = {
    {calData.adcTransfer.adc, ADC_GAIN_I, port},
    {calData.ppmu.mi, RANGEI_4_mA, channel},
    {calData.ppmu.fisrc, RANGEI_4_mA, channel},
    {calData.ppmu.fisnk, RANGEI_4_mA, channel},
    {calData.ppmu.cv, CV_UPPER, channel},
    {calData.timing.bitCellVern0.tx, FREQ_1066_MHz, port},
    {calData.timing.bitCellVern0.atx, FREQ_1066_MHz, port},
    {calData.timing.bitCellVern0.rx, FREQ_1066_MHz, port},
    {calData.timing.bitCellPhaserMod.tx, FREQ_1066_MHz, port},
    {calData.timing.bitCellPhaserMod.atx, FREQ_1066_MHz, port},
    {calData.timing.bitCellPhaserMod.rx, FREQ_1066_MHz, port},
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

  struct NodesI {
    LTXC::Core::InstrCal::Integer &node;
    int const index;
    int const valOffset;
  } nodesI[] = {
    {calData.timing.pipeStageAlign.txRxClkDlyOs, port, 40},
    {calData.timing.pipeStageAlign.atxRxClkDlyOs, port, 45},
    {calData.timing.vernierSpanDac.tMaxDac, port, 50},
    {calData.timing.fixtureCalCache.fixtureTxPortToPort, port, 1},
    {calData.timing.fixtureCalCache.fixtureRxPortToPort, port, 2},
    {calData.timing.fixtureCalCache.fixtureAtxPortToPort, port, 3},
  };
  maxNdx = sizeof(nodesI) / sizeof(NodesI);
  for (int ndx(0); ndx < maxNdx; ++ndx) {
    int const index(nodesI[ndx].index);
    double const valDefault(nodesI[ndx].node.getDefault(index));
    double const valOffset(nodesI[ndx].valOffset);
    DumpDebug1(nodesI[ndx].node.getNodePath().cString());
    LTXC::Core::CalData::Element const &elemR(nodesI[ndx].node.getElement()[index]);
    CHECK_EQUAL(valDefault, elemR.getI());
    nodesI[ndx].node.accessElement()[index].setI(valDefault + valOffset);
    CHECK_EQUAL(valDefault + valOffset, elemR.getI());
  }

  struct Nodes2IArray {
    LTXC::Core::InstrCal::IArray &node;
    int const index1;
    int const index2;
  } nodes2IArray[] = {
    {calData.timing.pipeStageAlign.txPhaseAlign, FREQ_1066_MHz, port},
    {calData.timing.pipeStageAlign.atxPhaseAlign, FREQ_1066_MHz, port},
    {calData.timing.pipeStageAlign.txDataAlign, FREQ_1066_MHz, port},
    {calData.timing.pipeStageAlign.atxDataAlign, FREQ_1066_MHz, port},
  };
  maxNdx = sizeof(nodes2IArray) / sizeof(Nodes2IArray);
  for (int ndx(0); ndx < maxNdx; ++ndx) {
    int const index1(nodes2IArray[ndx].index1);
    int const index2(nodes2IArray[ndx].index2);
    nodes2IArray[ndx].node.selectDefault(index1);
    LTXC::Cosmos::ConstArrayOfInt const &valDefault(nodes2IArray[ndx].node.getDefault());
    int const size(valDefault.size());
    int valI[size];
    int step(1);
    DumpDebug1(nodes2IArray[ndx].node.getNodePath().cString());
    LTXC::Core::CalData::Element const &elemR(nodes2IArray[ndx].node.getElement()[index1][index2]);
    for (int idx(0); idx < size; ++idx) {
      CHECK_EQUAL(valDefault[idx], elemR.getI(idx));
      valI[idx] = valDefault[idx] + step;
      ++step;
    }
    nodes2IArray[ndx].node.accessElement()[index1][index2].setIArray(LTXC::Cosmos::ConstArrayOfInt(valI, size, false));
    for (int idx(0); idx < size; ++idx)
      CHECK_EQUAL(valI[idx], elemR.getI(idx));
    int jdx((size > 2) ? (size >> 1) : 0);
    int jndex2(index2);
    if (jndex2)
      ++jndex2;
    nodes2IArray[ndx].node.accessElement()[index1][jndex2].setI(-valI[jdx], jdx);
    CHECK_EQUAL(-valI[jdx], nodes2IArray[ndx].node.getElement()[index1][jndex2].getI(jdx));
  }

  {
    // Example for testing a one-dimensional IArray.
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

  {
    DumpDebug1("Timing.DriveCreepFactor Attributes");
    CHECK_EQUAL(slot, calData.timing.driveCreepFactor.getSlotId());
    calData.timing.driveCreepFactor.setSlotId(slot + 1);
    CHECK_EQUAL(slot + 1, calData.timing.driveCreepFactor.getSlotId());
    CHECK_EQUAL(slot, calData.timing.driveCreepFactor.getRefSlotId());
    calData.timing.driveCreepFactor.setRefSlotId(slot + 2);
    CHECK_EQUAL(slot + 2, calData.timing.driveCreepFactor.getRefSlotId());
    LTXC::Cosmos::BitMask slotsUsed;
    slotsUsed += slot;
    CHECK_EQUAL(slotsUsed, calData.timing.driveCreepFactor.getSlotsUseds());
    slotsUsed += slot + 1;
    slotsUsed += slot + 2;
    calData.timing.driveCreepFactor.setSlotsUsed(slotsUsed);
    CHECK_EQUAL(slotsUsed, calData.timing.driveCreepFactor.getSlotsUseds());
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
  MP1BoardCalData &calData(MP1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));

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

TEST(AttributeTest)
{
  using namespace LTXC;
  using namespace std;
  DumpDebug0("AttributeTest");

  DumpDebug1("reference");
  MP1BoardCalData &calData(MP1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

  DumpDebug1("isValid");
  CHECK_EQUAL(false, calData.isValid());

  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
  LTXC::Core::Resource myRsrcsToTest("AllSystemResources"); 
  LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
  const Cosmos::KeyNameToken &tMpatRev(Cosmos::KeyNameToken::get("MpatRev", true));
  const Cosmos::KeyNameToken &tXpatRev(Cosmos::KeyNameToken::get("XpatRev", true));
  const Cosmos::KeyNameToken &tRelease(Cosmos::KeyNameToken::get("Release", true));

  // This is a test for a bug described in SPR168891.  In some cases,
  // the newer value of the attribute is not saved in the cal file.
  {
    char dXpatBuff[32] = "0x10940";  
    Core::CalData::Attribute dXpatRevAttr(tXpatRev, dXpatBuff);
    calData.setRootAttribute(dXpatRevAttr);
    char dMpatBuff[32] = "0x10980";
    Core::CalData::Attribute dMpatRevAttr(tMpatRev, dMpatBuff);
    calData.setRootAttribute(dMpatRevAttr);
  }
  {
    char dXpatBuff[32] = "0x10941";  
    Core::CalData::Attribute dXpatRevAttr(tXpatRev, dXpatBuff);
    calData.setRootAttribute(dXpatRevAttr);
    char dMpatBuff[32] = "0x10981";
    Core::CalData::Attribute dMpatRevAttr(tMpatRev, dMpatBuff);
    calData.setRootAttribute(dMpatRevAttr);
  }

  CHECK(0 != getenv("TARGET_NAME"));
  Core::CalData::Attribute releaseAttr(tRelease, getenv("TARGET_NAME"));
  calData.setRootAttribute(releaseAttr);

  DumpDebug1("save");
  calData.save();

}

// See if correct attributes were saved to file.  Since there is no
// getRootAttribute(), this will compare the new cal file with a golden
// file.
TEST(DIFF)
{
    using namespace std;
    string goldenTxt("/vobs/idrivers/config/phx_mp1/unit_test/MP1BoardCalData.golden.txt");

    //string calfile(outDir + outFileBase + string(".txt"));
    string calfileAppendStr (MP1_APPEND_CALFILE_STRING);
    string calfile = "LTXC_PHX_MP1_SN123456_Slot3"+calfileAppendStr+".xml";
    string tmpFilePathTxt("tmp_calfile.txt");

    string cmd("head --lines=2 ");
    string findStr("Release=\'.*\'");
    string replaceStr("Release=\'any\'");
    cmd += calfile;
    cmd += " | sed -e \"s/";
    cmd += findStr;
    cmd += "/";
    cmd += replaceStr;
    cmd += "/\" ";
    cmd += " > ";
    cmd += tmpFilePathTxt;

    cout << endl
        << endl << "Running " << cmd << endl;
    int result = system(cmd.c_str());

    cmd = "/usr/bin/diff -s ";
    cmd += goldenTxt;
    cmd += " ";
    cmd += tmpFilePathTxt;

    cout << endl
        << "-------- "
        << "Comparing the golden file vs. the new Ascii file"
        << " --------"
        << endl << "Running " << cmd << endl;
    result = system(cmd.c_str());
    CHECK_EQUAL(/*expected*/ 0, /*actual*/ result);
    cout << "diff done" << endl;

}

SIMPLE_RUN_ALL();
