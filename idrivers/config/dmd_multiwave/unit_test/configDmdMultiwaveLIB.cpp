//-----------------------------------------------------------------------------
// configDmdMultiwaveLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include <unit_test/LtxUtso.h>
#include "config/infrastructures/DmdInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/DmdInfrastruc/globals/DmdResourceHelper.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "utl_support/UTLDMDGlobals.h"
#include <iomanip>

using namespace LTXC;

namespace {
  void ConstructUnNumberedResource(const std::vector<int>& baseRsrcVec,
                                   const int rsrcOffset,
                                   const int numRsrc,
                                   Cosmos::BitMask &bitMask) {
    std::vector<int>::const_iterator baseRsrcVecIter;
    for (baseRsrcVecIter = baseRsrcVec.begin(); baseRsrcVecIter < baseRsrcVec.end(); ++baseRsrcVecIter) {
      for (int rsrcNum(0), jdx(0); rsrcNum < numRsrc; ++rsrcNum) {
        bitMask += *baseRsrcVecIter + rsrcOffset + rsrcNum + jdx;
        if (rsrcNum % 2)
          jdx += 2;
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
#if 0
    name = rsrcBaseName;
    int instanceUTL(Diamond::DMDResourceHelper::system2userChannel(rsrcChn, slotNum, maxChannelsPerBoard, 0));
    name += boost::lexical_cast<std::string>((instanceUTL >> 1) + 1);
    name += (instanceUTL % 2) ? 'N' : 'P';
#else
	std::string suffix = "";
	suffix += (rsrcChn % 2) == 1 ? 'N' : 'P';

	name = Diamond::DMDResourceHelper::getSlotChannelSyntax( (rsrcChn / 2) + 1, slotNum, rsrcBaseName, suffix);
#endif
  }
}

TEST(configDmdMultiwavesDisplay)
{
  std::cout << "Running MULTIWAVE Instruments Display test...\n\n";

  Core::Resource instrRsrcs("_DMD_MULTIWAVE"); // Look for all related instrument resources, including SlotID.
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

  std::cout<<"MULTIWAVE: "<<sortList.size()<<" related resources: "<<instrRsrcs
		   <<std::setfill(' ')<<std::endl;
  for(SortedIds::const_iterator itr(sortList.begin()), etr(sortList.end()); itr != etr; ++itr) 
	  std::cout<<"    "<<std::left<<std::setw(len)<<itr->first<<std::right<<" == "<<*itr->second<<std::endl;

  std::cout<< "\nDisplay======================================================" << std::endl;

  Core::HWContext hwc;
  Core::Resource allRsrcs("AllSystemResources");

  Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Normal);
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
    const Core::InstrumentBusSM::RegBusTable &rbTbl(rItr.getInstrument().getBus().getRegBuses());
	for (unsigned int i(0); i<rbTbl.size(); ++i)
	  std::cout<<"    RegBus:"<<rbTbl[i]->getName(false)<<", Rsrcs="<<rbTbl[i]->getRsrcId()<<std::endl;
  }

  std::cout << "\n Iter by SegBus:" << std::endl;
  for (Core::SegmentRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    std::cout<<"  SegBus: " << rItr.getRegisterBus().getName() << " " << *rItr << std::endl;
  }

  std::cout << "\n Iter by ResourceIter:" << std::endl;
  for (Core::RsrcItemIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
	  std::cout<<"  RsrcItem: "<< *rItr
			   <<" = " << rItr.getRegisterBus().getName() 
			   <<" : " << rItr.getRegisterBus().getRsrcId()
			   << std::endl;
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
	for (unsigned int i(0); i<rbTbl.size(); ++i) { 
	  std::cout<<"  RegBus:"<<rbTbl[i]->getName(false)
			   <<" Rsrcs="<<rbTbl[i]->getRsrcId().getName()
			   <<std::endl;
	  rbTbl[i]->getRegisterTable().displayTable(std::cout, true, "    ");
	}
  }
}

TEST(configDmdMultiwaves)
{
  std::cout << "Running MULTIWAVE Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeId = -1;

  const int instRsrcSize(MAX_CHANNELS_PER_BOARD_AWGMW + MAX_CHANNELS_PER_BOARD_DIGMW );
  //std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
  const bool hwAccessOk = false;

  // Slot specific values
  const int numInstrs = 9;
  struct SlotValues {
    int slot;
    std::string slotStr;
    std::string indexName;
    std::string pathName;
    std::string partNum;
    std::string variation;
    std::string revision;
    std::string fullRev;
    std::string serialNum;
    // comment, uniqueId not simulated
  } slotVals[numInstrs] = {
    { 3, "Slot3", "Slot3", "DMD_MULTIWAVE:Slot3", "671-7540", "04", "AA", "04.AA", "0" },
    { 5, "Slot5", "Slot5", "DMD_MULTIWAVE:Slot5", "671-7540", "06", "BB", "06.BB", "0" },
    { 6, "Slot6", "Slot6", "DMD_MULTIWAVE:Slot6", "671-7540", "07", "CC", "07.CC", "0" },
    { 13, "Slot13", "Slot13", "DMD_MULTIWAVE:Slot13", "671-7540", "04", "AA", "04.AA", "0" },
    { 15, "Slot15", "Slot15", "DMD_MULTIWAVE:Slot15", "671-7540", "06", "BB", "06.BB", "0" },
    { 16, "Slot16", "Slot16", "DMD_MULTIWAVE:Slot16", "671-7540", "07", "CC", "07.CC", "0" },
    { 23, "Slot23", "Slot23", "DMD_MULTIWAVE:Slot23", "671-7540", "04", "AA", "04.AA", "0" },
    { 25, "Slot25", "Slot25", "DMD_MULTIWAVE:Slot25", "671-7540", "06", "BB", "06.BB", "0" },
    { 26, "Slot26", "Slot26", "DMD_MULTIWAVE:Slot26", "671-7540", "07", "CC", "07.CC", "0" },
  };

  // Test all MULTIWAVE Instruments
  Core::Resource AllAWGMWRsrc("AWGMW", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_CHANNELS_PER_BOARD_AWGMW * numInstrs, AllAWGMWRsrc.getNumResourceItems());

  Core::Resource AllDIGMWsrc("DIGMW", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_CHANNELS_PER_BOARD_DIGMW * numInstrs, AllDIGMWsrc.getNumResourceItems());

  std::set<int> instrItemIdSet;
  // Test the individual MULTIWAVE Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getNumResourceItems());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
	Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
    Core::InstrumentModule         &module       = inst.getModule("MULTIWAVE");

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::ResourceId         &rscIdMod     = module.getRsrcId();
    const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL("DMD_MULTIWAVE", inst.getName());
    CHECK_EQUAL("LTXC_DMD_MULTIWAVE", inst.getFactoryName());
    CHECK_EQUAL("Configured", inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL("LTXC_DMD_MULTIWAVE", instrInfo.getName());
    if(instrTypeId == -1)
        instrTypeId = instrInfo.getInstrTypeId();
    else
        CHECK_EQUAL(instrTypeId, instrInfo.getInstrTypeId());

    CHECK_EQUAL(inst.getBaseRsrc(), instrInfo.getBaseRsrc());
    CHECK_EQUAL(inst.getBaseRsrc(), module.getBaseRsrc());

    CHECK_EQUAL(0, calStorage.getSize());
    CHECK_EQUAL("NullEeprom", calStorage.getName());

    // No test for IdEeprom, other than it exists.
	//  It only contains 1 method Id extraction which must work for instrument existence on the system.

    CHECK_EQUAL(0, instrHist.remainingSpace(hwc));

    CHECK_EQUAL(true,              bus.isAlive(hwc));

    // Test registerBus entries.
	const char *regBusNames[] = { "DmdBus", "Plx9656", "DmdCfgBus", 0 };
	int j(0);
	for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
		if (j < bus.getRegBuses().size())
			CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
	CHECK_EQUAL(j, bus.getRegBuses().size());

    CHECK_EQUAL(false,             module.validId(hwc));
    CHECK_EQUAL(true,              module.isAlive(hwc));
    CHECK_EQUAL("MULTIWAVE", module.getName());

    CHECK_EQUAL("LTXC", instrumentId.parentName());
    CHECK_EQUAL("DMD_MULTIWAVE", instrumentId.getName());
    CHECK_EQUAL("LTXC_DMD_MULTIWAVE", instrumentId.getFullName());
    CHECK_EQUAL("DMD_MULTIWAVE", instrumentId.partName());

    CHECK_EQUAL(0, histList.size());

	Core::FpgaList fpgas; // Verify all expected FPGAs are available and NOT programmable.
	const char *expFpgas[] = { "MULTIWAVE_BI", "MULTIWAVE_IC", "MULTIWAVE_IC", "MULTIWAVE_IC", "MULTIWAVE_IC", 0 };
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
			CHECK_EQUAL(*nptr, "FPGA NOT FOUND"); // Test that will always fail.
		else {
			const Core::JTagDevice *jDev = fpga->jTagDevice();
			CHECK_EQUAL(jDev, ((void*)0));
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

TEST(configDmdMultiwaveUnNumberedResources)
{
  std::cout << "Running MULTIWAVE Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get AWGMW base resource values
  Core::Resource AWGMW_Rsrc("AWGMW", &rsrcValid);
  CHECK(rsrcValid);

  baseRsrcVec.clear();
  for (Core::SlotRsrcIter rItr(AWGMW_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  // 4 AWG * 2 sides = 8 AWGMW Channels
  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_AWGMW;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, AWGMW_Rsrc.constructMask());

  // Get DIGMW base resource values
  Core::Resource DIGMW_Rsrc("DIGMW", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(DIGMW_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  // 4 DIG * 2 sides = 8 DIGMW Channels
  rsrcOffset = 2;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DIGMW;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, DIGMW_Rsrc.constructMask());
}

TEST(configDmdMultiwaveNumberedResources)
{
  std::cout << "Running MULTIWAVE Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
  std::string instrName("DMD_MULTIWAVE");
  std::string name;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get MULTIWAVE base resource values
  Core::Resource slot3Rsrc("Slot3", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot3Rsrc.getInstrument().getName());
  slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot5Rsrc("Slot5", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot5Rsrc.getInstrument().getName());
  slotRsrcMap[5] = slot5Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot6Rsrc("Slot6", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot6Rsrc.getInstrument().getName());
  slotRsrcMap[6] = slot6Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot13Rsrc("Slot13", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot13Rsrc.getInstrument().getName());
  slotRsrcMap[13] = slot13Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot15Rsrc("Slot15", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot15Rsrc.getInstrument().getName());
  slotRsrcMap[15] = slot15Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot16Rsrc("Slot16", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot16Rsrc.getInstrument().getName());
  slotRsrcMap[16] = slot16Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot23Rsrc("Slot23", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot23Rsrc.getInstrument().getName());
  slotRsrcMap[23] = slot23Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot25Rsrc("Slot25", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot25Rsrc.getInstrument().getName());
  slotRsrcMap[25] = slot25Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot26Rsrc("Slot26", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot26Rsrc.getInstrument().getName());
  slotRsrcMap[26] = slot26Rsrc.getInstrument().getBaseRsrc();

  // 4 AWG * 2 sides = 8 AWGMW Channels
  std::string rsrcBaseName("AWG");
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_AWGMW;
  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    rsrcOffset = 0;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      ConstructNumberedResource(rsrcBaseName, slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name);
#if 0
	  printf( "\t rsrc name %-16s : slot %4d baseRsrc %4d  rsrcOffset %4d rsrcChn %4d maxChansPerBoard %3d  bitMask %#08X\n",
			  name.c_str(), slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask.str().c_str() );
#endif
      Core::Resource rsrc(name, &rsrcValid);
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
      if (rsrcChn % 2)
        rsrcOffset += 2;
    }
  }

  // 4 DIG * 2 sides = 8 DIGMW Channels
  rsrcBaseName = "DIG";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DIGMW;
  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    rsrcOffset = 2;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      ConstructNumberedResource(rsrcBaseName, slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name);
#if 0
	  printf( "\t rsrc name %-16s : slot %4d baseRsrc %4d  rsrcOffset %4d rsrcChn %4d maxChansPerBoard %3d  bitMask %#08X\n",
			  name.c_str(), slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask.str().c_str() );
#endif
      Core::Resource rsrc(name, &rsrcValid);
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
      if (rsrcChn % 2)
        rsrcOffset += 2;
    }
  }
}
