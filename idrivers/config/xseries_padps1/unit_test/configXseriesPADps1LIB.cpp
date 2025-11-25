/*************************************************************************\
* (c) Copyright 2015-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
//-----------------------------------------------------------------------------
// configXseriesPADps1LIB.cpp
//-----------------------------------------------------------------------------

#include "dev/unit_test/UTL_UnitTestUtso.h"
#include <iomanip>
#include <map>
#include <vector>
#include <algorithm>
#include "boost/lexical_cast.hpp"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"
#include "config/xseries_padps1/PADps1Globals.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"

using namespace LTXC;

namespace {
  typedef std::vector<int> RsrcList;
  void ConstructUnNumberedResource(RsrcList const &baseRsrcs, int const rsrcOffset, int const numRsrc, Cosmos::BitMask &bitMask) {
    for (RsrcList::const_iterator btr(baseRsrcs.begin()), bEnd(baseRsrcs.end()); btr < bEnd; ++btr)
      for (int rsrcNum=0; rsrcNum < numRsrc; ++rsrcNum)
        bitMask += *btr + rsrcOffset + rsrcNum;
  }

  void ConstructNumberedResource(const std::string &rsrcBaseName,
                                 const int slot,
                                 const int baseRsrc,
                                 const int rsrcOffset,
                                 const int rsrcChn,
                                 Cosmos::BitMask &bitMask,
                                 std::string &name,
                                 const char *systemTypeName) {
    bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcOffset + rsrcChn);
    name = Xseries::XSResourceHelper::getSlotChannelSyntax((rsrcChn >> 1) + 1, slot, rsrcBaseName);
    if (rsrcChn % 2)
      name += "_B";
  }
}

TEST(configXseriesPADps1sDisplay)
{
  std::cout << "\nRunning PADPS1 Instruments Display test...\n";
  Core::Resource instrRsrcs("_PADPS1"); // Look for all related instrument resources, including SlotID.
  std::vector<const Core::ResourceId*> relatedIds;
  Core::ResourceManager::Reference().findIntersectingResources(instrRsrcs, relatedIds);
  typedef std::map<std::string, const Core::ResourceId*> SortedIds;
  SortedIds sortList;
  int max = 0, len = 0;
  double sum = 0;
  for(int idx(0); idx < relatedIds.size(); ++idx) {
    const std::string &name(relatedIds[idx]->getName());
    sum += (len = name.length());
    if (len > max) max = len;
    sortList[name] = relatedIds[idx];
  }
  len = ((int)(sum/sortList.size())) + 6;
  if (len > max) len = max;

  std::cout<<"DPS1: "<<sortList.size()<<" related resources: "<<instrRsrcs<<std::setfill(' ')<<std::endl;
  for(SortedIds::const_iterator itr(sortList.begin()), etr(sortList.end()); itr != etr; ++itr) 
    std::cout<<"    "<<std::left<<std::setw(len)<<itr->first<<std::right<<" == "<<*itr->second<<std::endl;

  std::cout<< "\nDisplay======================================================" << std::endl;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource allRsrcs("AllSystemResources");

  Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  Core::TesterBusIf().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  Core::TesterBus::InstrumentTable::getInstrumentTable().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  std::cout << " SlotMask=" << Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()
            << "\n\n\nIters======================================================\n"
            << " Iter by Type:" << std::endl;
  for (Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    Core::InstrumentTypeInfo const &tInfo(rItr.getInstrTypeInfo());
    std::cout << "  IType:  " << tInfo.getTypeName() << "\n   Rsrc=" << tInfo.getInstrRsrcId() << std::endl;
  }

  std::cout << "\n Iter by Item:" << std::endl;
  for (Core::InstrItemRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
    std::cout << "  Item:  " << iInfo << "\n   Rsrc=" << iInfo.getRsrcId() << std::endl;
  }

  std::cout << "\n Iter by Slot:" << std::endl;
  for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
    std::cout<<"  Slot: " << rItr.getSlotId() << " " << iInfo << std::endl;
  }

  std::cout << "\n Iter by SegBus:" << std::endl;
  for (Core::SegmentRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    std::cout<<"  SegBus: " << rItr.getRegisterBus().getName() << " " << *rItr << std::endl;
  }

  std::cout << "\n******* Instrument displayConfig:" << std::endl;
  for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    Core::HWContext::ResourcePusher push(hwc, *rItr);
    Core::Instrument const &inst(rItr.getInstrument());
    std::cout << "\n  Slot: " << rItr.getSlotId() << " " << inst << std::endl;
    inst.displayConfig(hwc, std::cout, static_cast<Core::ConfigDisplay::Flags>(0xffff), "  ");
  }
  std::cout << "\n******* RegBus by type display:" << std::endl;
  for (Core::InstrTypeRsrcIter rItr(instrRsrcs); !rItr.atEnd(); ++rItr) {
    Core::InstrumentTypeInfo const &tInfo(rItr.getInstrTypeInfo());
    Core::Instrument const &inst(Core::SlotRsrcIter(*rItr).getInstrument());
    Core::InstrumentBusSM::RegBusTable const &rbTbl(inst.getBus().getRegBuses());
    std::cout << "\n  IType:  " << tInfo.getFactoryName()
              << ", num RegBus's= " << rbTbl.size() << std::endl;
  }
}

TEST(configXseriesPADps1s)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running PADPS1 Instruments test..." << std::endl;

  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all DPS1 Instruments
  int const instRsrcSize(MAX_RESOURCES_PER_BOARD_PADPS1);
  std::string const parentName ("LTXC");
  std::string const instName   (UTL_XS_BOARD_NAME_PADPS1);
  std::string const instIdName (UTL_XS_BOARD_NAME_PADPS1);
  std::string const partName   (UTL_XS_BOARD_NAME_PADPS1);
  std::string const factoryName("LTXC_PADPS1");
  std::string const fullName   ("LTXC_PADPS1");
  std::string const calName    ("NullEeprom");
  // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
  int const calStorageSize(0);
  int const histStorageSpace(0);
  bool const hwAccessOk(false);
  std::string const stateString("Configured");

  // Slot specific values
  int const numInstrs = 10;
  struct SlotValues {
    int slot;
    std::string slotStr;
    std::string indexName;
    std::string pathName;
    std::string partNum;
    std::string variation;   // equivalent to FlashHeader.version
    std::string fullRev;     // derived from (version.revision)
    std::string revision;    // equivalent to FlashHeader.revision
    std::string serialNum;   // Optional field in user_config
    // comment, uniqueId not tested.
  } slotVals[numInstrs] = {
//                                                                           serialNum
//                                                               full           ^    
//  slot slotStr   indexName pathName         partNum     var    rev     rev    ^    
//  ---- --------  --------- ---------------  ----------  ----  -------  ---   -^-   
    { 3, "Slot3",  "Slot3",  "PADPS1:Slot3",  "974-1647", "01", "01.AB", "AB", "123456" },
    { 4, "Slot4",  "Slot4",  "PADPS1:Slot4",  "974-1647", "33", "33.CD", "CD", "7890" },
    { 5, "Slot5",  "Slot5",  "PADPS1:Slot5",  "974-1647", "51", "51.EF", "EF", "0" },
    { 6, "Slot6",  "Slot6",  "PADPS1:Slot6",  "974-1647", "01", "01.05", "05", "0" },
    { 7, "Slot7",  "Slot7",  "PADPS1:Slot7",  "974-1647", "01", "01.05", "05", "0" },
    { 8, "Slot8",  "Slot8",  "PADPS1:Slot8",  "974-1647", "01", "01.05", "05", "0" },
    {35, "Slot35", "Slot35", "PADPS1:Slot35", "974-1647", "01", "01.05", "05", "0" },
    { 9, "Slot9",  "Slot9",  "PADPS1:Slot9",  "974-1647", "01", "01.05", "05", "0" },
    {41, "Slot41", "Slot41", "PADPS1:Slot41", "974-1647", "01", "01.05", "05", "0" },
    {67, "Slot67", "Slot67", "PADPS1:Slot67", "974-1647", "01", "01.05", "05", "0" }};

  // Test all PADPS1 Instruments
  Core::Resource AllPADps1Rsrc(UTL_XS_BOARD_NAME_PADPS1, &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_PADPS1 * 76, AllPADps1Rsrc.getNumResourceItems());

  // Test the individual PADPS1 Instruments
  for (int idx = 0; idx < numInstrs; ++idx) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[idx].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getNumResourceItems());
    CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_PADPS1, rsrc.getArraySize());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
    Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);
    CHECK_EQUAL(slotVals[idx].slot, rItr.getSlotId());

    Core::Instrument &inst(rItr.getInstrument());
    Core::IdEeprom const &idEeprom(inst.getIdEeprom()); // unused
    //Core::ResourceItem const &resourceItem(inst.getResourceItem(pogoId)); // FIXME Instrument::insertPogoMap has not been called

    // Check values common to all instruments
    CHECK_EQUAL(instName,     inst.getName());
    CHECK_EQUAL(factoryName,  inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(32,           inst.getResourceSpaceSize());
    //CHECK_EQUAL(pogoId,       inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    // Testing information from InstrumentInfo
    Core::InstrumentInfo const &instrInfo(inst.getInstrInfo());
    int const instBaseRsrc(inst.getBaseRsrc());
    Core::InstrumentTypeInfo const &typeInfo(instrInfo.getTypeInfo()); // unused
    Core::ResourceId const &rsrcIdInfo(instrInfo.getRsrcId()); // unused
    CHECK_EQUAL(fullName, instrInfo.getName());
    if (instrTypeId == -1)
      instrTypeId = instrInfo.getInstrTypeId();
    else
      CHECK_EQUAL(instrTypeId,           instrInfo.getInstrTypeId());
    CHECK_EQUAL(instBaseRsrc,            instrInfo.getBaseRsrc());
    CHECK_EQUAL(slotVals[idx].indexName, instrInfo.getIndexName());
    CHECK_EQUAL(slotVals[idx].pathName,  instrInfo.getPathName());
    CHECK_EQUAL(slotVals[idx].slot,      instrInfo.getSlotId());
    CHECK_EQUAL(slotVals[idx].fullRev,   instrInfo.getVRev());
    //CHECK_EQUAL(slotVals[idx].uniqueId,  instrInfo.getUniqueId());

    // Testing information from InstrumentId
    Core::InstrumentId const &instrumentId(instrInfo.getId());
    CHECK_EQUAL(parentName,                instrumentId.parentName());
    CHECK_EQUAL(instIdName,                instrumentId.getName());
    CHECK_EQUAL(fullName,                  instrumentId.getFullName());
    CHECK_EQUAL(partName,                  instrumentId.partName());
    CHECK_EQUAL(slotVals[idx].partNum,     instrumentId.partNum());
    CHECK_EQUAL(slotVals[idx].variation,   instrumentId.variationId());
    CHECK_EQUAL(slotVals[idx].revision,    instrumentId.revisionId());
    CHECK_EQUAL(slotVals[idx].serialNum,   instrumentId.serialNum());
    //CHECK_EQUAL(slotVals[idx].comment,     instrumentId.comment());

    // Testing information from Eeprom
    Core::Eeprom const &calStorage(inst.getCalStorage());
    CHECK_EQUAL(calStorageSize, calStorage.getSize());
    CHECK_EQUAL(calName,        calStorage.getName());

    // Testing information from InstrumentHistory
    // No test for IdEeprom, other than it exists.
    // It only contains 1 method Id extraction which must work for instrument existence on the system.
    Core::InstrumentHistory &instrHist(inst.getInstrHistory());
    unsigned int histSpace;
    instrHist.remainingSpace(hwc, &histSpace);
    CHECK_EQUAL(histStorageSpace, histSpace);

    Core::InstrumentHistory::HistoryList const &histList(instrHist.getHistory(hwc));
    CHECK_EQUAL(0, histList.size()); // TODO should not check against size 0

    // Testing information from InstrumentBusSM
    Core::InstrumentBusSM const &bus(inst.getBus());
    CHECK_EQUAL(true, bus.isAlive(hwc));
    // Test registerBus entries.
    char const *const regBusNames[] = { "BigBus", 0 };
    int jdx(0);
    for (char const *const *nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++jdx) 
      if (jdx < bus.getRegBuses().size())
        CHECK_EQUAL(*nptr, bus.getRegBuses()[jdx]->getName(false));
    CHECK_EQUAL(jdx, bus.getRegBuses().size());

    // Testing information from all InstrumentModules
    int const numModules = 1;
    struct ModuleValues {
      std::string name; // module name
      int baserRsrc; // module base resource
    } moduleVals[] = {
      {"PADPS1", instBaseRsrc}};
    for (int mdx = 0; mdx < numModules; ++mdx) {
      Core::InstrumentModule &module(inst.getModule(moduleVals[mdx].name));
      //std::cout << "  Module " << module << std::endl;
      Core::ResourceId const &rscIdMod(module.getRsrcId());
      Cosmos::BitMask const &rsrcList(module.getRsrcList());
      CHECK_EQUAL(false, module.validId(hwc));
      CHECK_EQUAL(true, module.isAlive(hwc));
      CHECK_EQUAL(moduleVals[mdx].baserRsrc, module.getBaseRsrc());
      CHECK_EQUAL(moduleVals[mdx].name, module.getName());
    }

    // Testing information from all Fpgas
    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
    char const *expFpgas[] = { "PADPS1", 0 };
    inst.gatherFpgas(hwc, fpgas, "*");
    for (char const **nptr(&expFpgas[0]); *nptr != 0; ++nptr) {
      Core::Fpga *fpga(0);
      for (Core::FpgaList::iterator itr(fpgas.begin()), iEnd(fpgas.end()); itr != iEnd; ++itr)
        if ((*itr)->getName() == *nptr) {
          fpga = *itr;
          fpgas.erase(itr); // Eliminate from list so we can check for duplicates.
          break;
        }
      if (!fpga)
        CHECK_EQUAL(*nptr, "FPGA NOT FOUND"); // Test that will always fail.
      else
        CHECK_EQUAL((void*)0, fpga->jTagDevice());
    }
    CHECK_EQUAL(0, fpgas.size()); // Verify we have detected all expected FPGA's.

    ++rItr;
    CHECK(rItr.atEnd());
  }
}

TEST(configXseriesPADps1UnNumberedResources)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running PADPS1 Instrument Un-Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset = 0;
  RsrcList baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get PADPS1 base resource values
  Core::Resource PADps1_Rsrc("PADPS1", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(PADps1_Rsrc); !rItr.atEnd(); ++rItr)
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());

  // All PADPS1 resources
  bitMask.clear();
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, MAX_RESOURCES_PER_BOARD_PADPS1, bitMask);
  CHECK_EQUAL(bitMask, PADps1_Rsrc.constructMask());
}

TEST(configXseriesPADps1NumberedResources)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "\nRunning PADPS1 Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  std::string instrName(UTL_XS_BOARD_NAME_PADPS1);
  Cosmos::BitMask bitMask;
  typedef std::map<int,int> SlotRsrcMap;
  SlotRsrcMap slotRsrcMap;

  // Get PADPS1 base resource values
  Core::Resource slot3Rsrc("Slot3", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot3Rsrc.getInstrument().getName());
  slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot4Rsrc("Slot4", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot4Rsrc.getInstrument().getName());
  slotRsrcMap[4] = slot4Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot5("Slot5", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot5.getInstrument().getName());
  slotRsrcMap[5] = slot5.getInstrument().getBaseRsrc();

  Core::Resource slot6Rsrc("Slot6", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot6Rsrc.getInstrument().getName());
  slotRsrcMap[6] = slot6Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot33Rsrc("Slot7", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot33Rsrc.getInstrument().getName());
  slotRsrcMap[7] = slot33Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot8Rsrc("Slot8", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot8Rsrc.getInstrument().getName());
  slotRsrcMap[8] = slot8Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot9Rsrc("Slot9", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot9Rsrc.getInstrument().getName());
  slotRsrcMap[9] = slot9Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot35Rsrc("Slot35", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot35Rsrc.getInstrument().getName());
  slotRsrcMap[35] = slot35Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot41Rsrc("Slot41", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot41Rsrc.getInstrument().getName());
  slotRsrcMap[41] = slot41Rsrc.getInstrument().getBaseRsrc();

  // Check All DPS1 & DPS1CBIT resources per slot
  int const rsrcOffset(0);
  std::string rsrcBaseName("VI");
  char const *systemTypeName(LTXC::Core::TesterBusIf().getSystemTypeName().c_str());
  int rsrcIdx;

  for (SlotRsrcMap::iterator str(slotRsrcMap.begin()), sEnd(slotRsrcMap.end()); str != sEnd; ++str) {
    int slotNum = str->first;
    int baseRsrc = str->second;
    for (rsrcIdx = 0; rsrcIdx < MAX_RESOURCES_PER_BOARD_PADPS1; ++rsrcIdx) {
      std::string name;
      ConstructNumberedResource(rsrcBaseName, slotNum, baseRsrc, rsrcOffset, rsrcIdx, bitMask, name, systemTypeName);
      Core::Resource rsrc(name, &rsrcValid);
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}
