/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

//-----------------------------------------------------------------------------
// configXseriesSlotLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"
#include "support_lib/rf_config/RFConfigManager.h"
#include <iomanip>

using namespace LTXC;

int const MAX_CHANNELS_PER_SLOTBOARD(4);

namespace {
  void ConstructUnNumberedResource(const std::vector<int>& baseRsrcVec,
                                   const int rsrcOffset,
                                   const int numRsrc,
                                   Cosmos::BitMask &bitMask) {
    std::vector<int>::const_iterator baseRsrcVecIter;
    for (baseRsrcVecIter = baseRsrcVec.begin(); baseRsrcVecIter < baseRsrcVec.end(); ++baseRsrcVecIter) {
      for (int rsrcNum=0; rsrcNum < numRsrc; ++rsrcNum) {
        bitMask += *baseRsrcVecIter + rsrcOffset + rsrcNum;
      }
    }
  }

  void ConstructNumberedResource(const std::string &rsrcBaseName,
                                 const int slotNum,
                                 const int baseRsrc,
                                 const int rsrcOffset,
                                 const int rsrcChn,
                                 const int maxChannelsPerBoard,
                                 Cosmos::BitMask &bitMask,
                                 std::string &name) {
    bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcOffset + rsrcChn);
    name = Xseries::XSResourceHelper::getSlotChannelSyntax( rsrcChn + 1, slotNum, rsrcBaseName );
  }
}

TEST(configXseriesSlotDisplay)
{
  std::cout << "Running Slot Instruments Display test...\n\n";

  Core::Resource instrRsrcs("_MMW_SLOT"); // Look for all related instrument resources, including SlotID.
  std::vector<const Core::ResourceId*> relatedIds;
  Core::ResourceManager::Reference().findIntersectingResources(instrRsrcs, relatedIds);
  typedef std::map<std::string, const Core::ResourceId*> SortedIds;
  SortedIds sortList;
  int max = 0, len = 0;
  double sum = 0;
  for(int i(0); i < relatedIds.size(); ++i) {
    const std::string &name(relatedIds[i]->getName());
    sum += (len = name.length());
    if (len > max) max = len;
    sortList[name] = relatedIds[i];
  }
  len = ((int)(sum/sortList.size())) + 6;
  if (len > max) len = max;

  std::cout<<"MMW_SLOT: "<<sortList.size()<<" related resources: "<<instrRsrcs
           <<std::setfill(' ')<<std::endl;
  for(SortedIds::const_iterator itr(sortList.begin()), etr(sortList.end()); itr != etr; ++itr) 
    std::cout<<"    "<<std::left<<std::setw(len)<<itr->first<<std::right<<" == "<<*itr->second<<std::endl;

  std::cout << "\nDisplay======================================================" << std::endl;

  Core::HWContext hwc;
  Core::Resource allRsrcs("AllSystemResources");

  Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  Core::TesterBusIf().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  Core::TesterBus::InstrumentTable::getInstrumentTable().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  std::cout << " SlotMask=" << Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()
            << "\n\n\nIters======================================================\n"
            << " Iter by Type:" << std::endl;
  for (Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    const Core::InstrumentTypeInfo &tInfo(rItr.getInstrTypeInfo());
    std::cout << "  IType:  " << tInfo.getTypeName() << "\n   Rsrc=" << tInfo.getInstrRsrcId() << std::endl;
  }

  std::cout << "\n Iter by Item:" << std::endl;
  for (Core::InstrItemRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    const Core::InstrumentInfo &iInfo(rItr.getInstrInfo());
    std::cout << "  Item:  " << iInfo << "\n   Rsrc=" << iInfo.getRsrcId() << std::endl;
  }

  std::cout << "\n Iter by Slot:" << std::endl;
  for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    const Core::InstrumentInfo &iInfo(rItr.getInstrInfo());
    std::cout<<"  Slot: " << rItr.getSlotId() << " " << iInfo << std::endl;
  }

  std::cout << "\n Iter by SegBus:" << std::endl;
  for (Core::SegmentRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    std::cout<<"  SegBus: " << rItr.getRegisterBus().getName() << " " << *rItr << std::endl;
  }

  std::cout << "\n******* Instrument displayConfig:" << std::endl;
  for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    Core::HWContext::ResourcePusher push(hwc, *rItr);
    const Core::Instrument &inst(rItr.getInstrument());
    std::cout << "\n  Slot: " << rItr.getSlotId() << " " << inst << std::endl;
    inst.displayConfig(hwc, std::cout, (Core::ConfigDisplay::Flags)0xffff, "  ");
  }

  std::cout << "\n******* RegBus by type display:" << std::endl;
  for (Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    const Core::InstrumentTypeInfo &tInfo(rItr.getInstrTypeInfo());
    const Core::Instrument &inst(Core::SlotRsrcIter(*rItr).getInstrument());
    const Core::InstrumentBusSM::RegBusTable &rbTbl(inst.getBus().getRegBuses());
    std::cout << "\n  IType:  " << tInfo.getFactoryName()
              << ", num RegBus's= " << rbTbl.size() << std::endl;
  }
}

TEST(configXseriesSlot)
{
  std::cout << "Running Slot Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeId = -1;

  // const std::string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const std::string stateString("Configured");

  // Slot specific values
  int numInstrs = 2;
  struct SlotValues {
    int slot;
    std::string slotStr;
    std::string indexName;
    std::string pathName;
    std::string partNum;
    std::string variation;   // Equivalent to FlashHeader.version
    std::string fullRev;     // derived from (version.revision)
    std::string revision;    // Equivalent to FlashHeader.revision
    std::string serialNum;   // Optional field in user_config
    // comment, uniqueId not tested.
  } slotVals[2] = {
//                                                                                  serialNum
//                                                                       full           ^    
//  slot  slotStr    indexName  pathName                partNum     var    rev     rev    ^    
//  ----  ---------  ---------  --------------------    ----------  ----  -------  ---   -^-   
          {12, "Slot12", "Slot12", "MMW_SLOT:Slot12", "974-1844", "00", "00.AA", "AA", "0" },
          {15, "Slot15", "Slot15", "MMW_SLOT:Slot15", "974-1844", "00", "00.AA", "AA", "0" }
};

  // Test all Slot Instruments
  Core::Resource AllSlotRsrc("MMW_SLOT", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  int expNumRsrc(MAX_CHANNELS_PER_SLOTBOARD);
  if (numInstrs > 1) expNumRsrc += MAX_CHANNELS_PER_SLOTBOARD; // Second instr is variation 00 and does not have R&S Slot module.
  CHECK_EQUAL(expNumRsrc, AllSlotRsrc.getNumResourceItems());

  std::set<int> instrItemIdSet;
  // Test the individual Slot Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    int instRsrcSize(MAX_CHANNELS_PER_SLOTBOARD);
//  if (i == 0) instRsrcSize += MAX_CHANNELS_PER_SLOTBOARD;
    CHECK_EQUAL(instRsrcSize, rsrc.getNumResourceItems());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
    Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());
//    const std::string moduleName("MMW_SLOT");

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
//    Core::InstrumentModule         &module       = inst.getModule(moduleName);

// const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

//    const Core::ResourceId         &rscIdMod     = module.getRsrcId();
//    const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL("MMW_SLOT", inst.getName());
    CHECK_EQUAL("LTXC_MMW_SLOT", inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(MAX_CHANNELS_PER_SLOTBOARD, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL("LTXC_MMW_SLOT", instrInfo.getName());
    if(instrTypeId == -1)
        instrTypeId = instrInfo.getInstrTypeId();
    else
        CHECK_EQUAL(instrTypeId, instrInfo.getInstrTypeId());

    CHECK_EQUAL(inst.getBaseRsrc(), instrInfo.getBaseRsrc());
//    CHECK_EQUAL(inst.getBaseRsrc(), module.getBaseRsrc());

    CHECK_EQUAL(0, calStorage.getSize());
    CHECK_EQUAL("NullEeprom", calStorage.getName());

    // No test for IdEeprom, other than it exists.
    //  It only contains 1 method Id extraction which must work for instrument existence on the system.

    CHECK_EQUAL(0, instrHist.remainingSpace(hwc));

    CHECK_EQUAL(true,              bus.isAlive(hwc));

    // Test registerBus entries.
    const char *regBusNames[] = { "BigBus", 0 };
    int j(0);
    for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
        if (j < bus.getRegBuses().size())
            CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
    CHECK_EQUAL(j, bus.getRegBuses().size());

//    CHECK_EQUAL(false,             module.validId(hwc));
//    CHECK_EQUAL(true,              module.isAlive(hwc));
//    CHECK_EQUAL("MMW_SLOT", module.getName());

    CHECK_EQUAL("LTXC", instrumentId.parentName());
    CHECK_EQUAL("MMW_SLOT", instrumentId.getName());
    CHECK_EQUAL("LTXC_MMW_SLOT", instrumentId.getFullName());
    CHECK_EQUAL("MMW_SLOT", instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

    Core::FpgaList fpgas; // Verify all expected FPGAs are available and NOT programmable (when run from X-testcase).
    const char *expFpgas[] = { "MMW_SLOT_BI", 0 };
    inst.gatherFpgas(hwc, fpgas, "*");
    for(const char **nptr(&expFpgas[0]); *nptr != 0; ++nptr) {
        Core::Fpga *fpga(0);
        for(Core::FpgaList::iterator itr(fpgas.begin()); itr != fpgas.end(); ++itr) 
            if ((*itr)->getName() == *nptr) {
                fpga = *itr;
                fpgas.erase(itr); // Elimnate from list so we can check for duplicates.
                break;
            }
        if (!fpga)
            continue;
//            CHECK_EQUAL(*nptr, "FPGA NOT FOUND"); // Test that will always fail.
        else {
            const Core::JTagDevice *jDev = fpga->jTagDevice();
            if (Core::TesterBusIf().getSystemConfiguratorName() != "PHX") 
                CHECK_EQUAL(jDev, ((void*)0));
            else if (fpga->getName() == expFpgas[0]) 
                CHECK(jDev != 0);
        }
    }
    CHECK_EQUAL(0, fpgas.size()); // Verify we have detected all expected FPGA's.

    // Check slot specific values
    CHECK_EQUAL(slotVals[i].slot,         rItr.getSlotId());

    // Make sure the instrument id is unique for each installed board (no need to compare with slotVals[i].instrItemId);
    CHECK(instrItemIdSet.find(instrInfo.getInstrItemId()) == instrItemIdSet.end());
    instrItemIdSet.insert(instrInfo.getInstrItemId());
    CHECK_EQUAL(slotVals[i].indexName,    instrInfo.getIndexName());
    CHECK_EQUAL(slotVals[i].pathName,     instrInfo.getPathName());
    CHECK_EQUAL(slotVals[i].slot,         instrInfo.getSlotId());
    CHECK_EQUAL(slotVals[i].fullRev,      instrInfo.getVRev());

    CHECK_EQUAL(slotVals[i].variation,    instrumentId.variationId());
    CHECK_EQUAL(slotVals[i].revision,     instrumentId.revisionId());
    CHECK_EQUAL(slotVals[i].fullRev,      instrumentId.getFullVRev());
    CHECK_EQUAL(slotVals[i].partNum,      instrumentId.partNum());
    CHECK_EQUAL(slotVals[i].serialNum,    instrumentId.serialNum());

    ++rItr;
    CHECK(rItr.atEnd());
  }
}

TEST(configXseriesSlotUnNumberedResources)
{
  std::cout << "Running Slot Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get Slot base resource values
  Core::Resource SlotRsrc("MMW_SLOT", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(SlotRsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_SLOTBOARD;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SlotRsrc.constructMask());
}

TEST(configXseriesSlotNumberedResources)
{
  std::cout << "Running Slot Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
  std::string name;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get Slot base resource values
  if (Core::TesterBusIf().getSystemConfiguratorName() == "PHX") {
      Core::Resource slot12Rsrc("Slot12", &rsrcValid);
      CHECK(rsrcValid);
      CHECK_EQUAL("MMW_SLOT", slot12Rsrc.getInstrument().getName());
      slotRsrcMap[12] = slot12Rsrc.getInstrument().getBaseRsrc();

      Core::Resource slot15Rsrc("Slot15", &rsrcValid);
      CHECK(rsrcValid);
      CHECK_EQUAL("MMW_SLOT", slot15Rsrc.getInstrument().getName());
      slotRsrcMap[15] = slot15Rsrc.getInstrument().getBaseRsrc();
  }
  else {
      Core::Resource slot12_Rsrc("Slot12", &rsrcValid);
      CHECK(rsrcValid);
      CHECK_EQUAL("MMW_SLOT", slot12_Rsrc.getInstrument().getName());
      slotRsrcMap[12] = slot12_Rsrc.getInstrument().getBaseRsrc();
  }

  rsrcOffset = 0;
  maxChannelsPerBoard = MAX_CHANNELS_PER_SLOTBOARD;

  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      ConstructNumberedResource("SYNC", slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name);
      Core::Resource rsrc(name, &rsrcValid);
#if 0
    printf( "\t rsrc name %-16s : slot %4d baseRsrc %4d  rsrcOffset %4d rsrcChn %4d maxChansPerBoard %3d  bitMask %#08X\n",
                                  name.c_str(), slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask.str().c_str() );
#endif
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}

