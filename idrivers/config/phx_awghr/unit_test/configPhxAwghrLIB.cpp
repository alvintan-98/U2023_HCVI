/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//-----------------------------------------------------------------------------
// configPhxAwghrLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h" // To be able to print SimRegtable structure
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "xseries_awghr/AWGHRGlobals.h"

using namespace LTXC;
using namespace std;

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
                                 const int maxResourcesPerBoard,
                                 Cosmos::BitMask &bitMask,
                                 std::string &name) {
    bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcOffset + rsrcChn);
#if 0
    name = rsrcBaseName;
    int instanceUTL(Phoenix::PHXResourceHelper::system2userChannel(rsrcChn, slotNum, maxResourcesPerBoard, 0));
    name += boost::lexical_cast<std::string>((instanceUTL >> 1) + 1);
    name += (instanceUTL % 2) ? 'N' : 'P';
#else
	std::string suffix = "";
	suffix += (rsrcChn % 2) == 1 ? 'N' : 'P';

	name = Phoenix::PHXResourceHelper::getSlotChannelSyntax( (rsrcChn / 2) + 1, slotNum, rsrcBaseName, suffix);
#endif
  }
}

TEST(configPhxAwghrsDisplay)
{
  std::cout << "Running AWGHR Instruments Display test...\n\n"
            << "Display======================================================" << std::endl;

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
    for (unsigned int i(0); i<rbTbl.size(); ++i) {
      Phoenix::CpiRegMirror *simBus(dynamic_cast<Phoenix::CpiRegMirror*>(rbTbl[i]));
      if (simBus) simBus->displaySimTable(std::cout);
      else rbTbl[i]->getRegisterTable().displayTable(std::cout, true, "    ");
    }
  }
}

TEST(configPhxAwghrs)
{
  std::cout << "Running AWGHR Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all AWGHR Instruments
  const string parentName ("LTXC");
  const string calName    ("CalData");

  const int instRsrcSize(MAX_RESOURCES_PER_BOARD_AWGHR);
  const int calStorageSize = 6225920;
  const int histStorageSpace = 2097152;

  // const string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const string stateString("Configured");

  // Slot specific values
  const int numInstrs = 6;
  struct SlotValues {
    int slot;
    string slotStr;
    string indexName;
    string pathName;
    string partNum;
	string variation;   // Equivalent to FlashHeader.version
    string fullRev;     // derived from (version.revision)
    string revision;    // Equivalent to FlashHeader.revision
    string serialNum;   // Optional field in user_config
    // comment, uniqueId not tested.
  } slotVals[numInstrs] = {
//
//                                                                                       serialNum
//                                                                            full           ^
//  slot slotStr  indexName       pathName                 partNum     var    rev     rev    ^
//  ---- -------- ---------       ------------------------ ----------  ----  -------  ---   -^-   
    {2,  "Slot2",  "IMA0_Slot2",  "PHX_AWGHR:IMA0_Slot2",  "982-0239", "00", "00.AZ", "AZ", "0" },
    {3,  "Slot3",  "IMA0_Slot3",  "PHX_AWGHR:IMA0_Slot3",  "982-0239", "00", "00.AZ", "AZ", "0" },
    {33, "Slot33", "IMA1_Slot1",  "PHX_AWGHR:IMA1_Slot1",  "982-0239", "02", "02.ZA", "ZA", "0" },
    {34, "Slot34", "IMA1_Slot2",  "PHX_AWGHR:IMA1_Slot2",  "982-0239", "05", "05.ZB", "ZB", "0" },
    {45, "Slot45", "IMA1_Slot13", "PHX_AWGHR:IMA1_Slot13", "982-0239", "02", "02.ZA", "ZA", "0" },
    {47, "Slot47", "IMA1_Slot15", "PHX_AWGHR:IMA1_Slot15", "982-0239", "08", "08.ZB", "ZB", "0" }};

  // Test all AWGHR Instruments
  Core::Resource AllAwghrRsrc("PHX_AWGHR", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL( (MAX_RESOURCES_PER_BOARD_AWGHR) * 6, AllAwghrRsrc.getNumResourceItems());

  std::set<int> instrItemIdSet;
  // Test the individual AWGHR Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getNumResourceItems());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
	Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());
	const string moduleName("AWGHR");

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
    Core::InstrumentModule         &module       = inst.getModule(moduleName);

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::ResourceId         &rscIdMod     = module.getRsrcId();
    const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL("PHX_AWGHR", inst.getName());
    CHECK_EQUAL("LTXC_PHX_AWGHR", inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL("LTXC_PHX_AWGHR", instrInfo.getName());

    if(instrTypeId == -1)
        instrTypeId = instrInfo.getInstrTypeId();
    else
      CHECK_EQUAL(instrTypeId,       instrInfo.getInstrTypeId());

    CHECK_EQUAL(inst.getBaseRsrc(), instrInfo.getBaseRsrc());
    CHECK_EQUAL(inst.getBaseRsrc(), module.getBaseRsrc());

    CHECK_EQUAL(calStorageSize,    calStorage.getSize());
    CHECK_EQUAL(calName,           calStorage.getName());

    // No test for IdEeprom, other than it exists.
	//  It only contains 1 method Id extraction which must work for instrument existence on the system.
	unsigned int histSpace;
	instrHist.remainingSpace(hwc, &histSpace);
	CHECK_EQUAL(histStorageSpace, histSpace);

    CHECK_EQUAL(true,              bus.isAlive(hwc));

    // Test registerBus entries.
	const char *regBusNames[] = { "Seg0", "Seg1", "BigBus", "CpiCfgBus", 0 };
	int j(0);
	for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
		if (j < bus.getRegBuses().size())
			CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
	CHECK_EQUAL(j, bus.getRegBuses().size());

    CHECK_EQUAL(true,              module.validId(hwc));
    CHECK_EQUAL(true,              module.isAlive(hwc));
    CHECK_EQUAL(moduleName,        module.getName());

    CHECK_EQUAL(parentName,        instrumentId.parentName());
    CHECK_EQUAL("PHX_AWGHR", instrumentId.getName());
    CHECK_EQUAL("LTXC_PHX_AWGHR", instrumentId.getFullName());
    CHECK_EQUAL("PHX_AWGHR", instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

    struct expFpgaList {
      const char *expFpga;
      const bool devExists;
    } expFpgas[] = {{"CPIx", 1}, {"AWGHR_BI", 1}, {"AWGHR_IC1", 0}, {"AWGHR_IC2", 0}};

	Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
	//	const char *expFpgas[] = { "CPIx", "AWGHR_BI", "AWGHR_IC1", "AWGHR_IC2", 0 };
	inst.gatherFpgas(hwc, fpgas, "*");
	for(int fpgaNum(0); fpgaNum < (sizeof(expFpgas)/sizeof(struct expFpgaList));fpgaNum++) {
		Core::Fpga *fpga(0);
		for(Core::FpgaList::iterator itr(fpgas.begin()); itr != fpgas.end(); ++itr) 
			if ((*itr)->getName() == expFpgas[fpgaNum].expFpga) {
				fpga = *itr;
				fpgas.erase(itr); // Elimnate from list so we can check for duplicates.
				break;
			}
		if (!fpga)
			CHECK_EQUAL(expFpgas[fpgaNum].expFpga, "FPGA NOT FOUND"); // Test that will always fail.
		else if (expFpgas[fpgaNum].devExists) {
			const Core::JTagDevice *jDev = fpga->jTagDevice();
			if (jDev != NULL) {
				CHECK_EQUAL(true, jDev->isValid());	// Always true in sim if valid object.
				CHECK_EQUAL(true, jDev->isProgrammed());
			}
			else
				CHECK_EQUAL(expFpgas[fpgaNum].expFpga, "Has No JTagDevice for Programming");  // Test that will always fail.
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

TEST(configPhxAwghrUnNumberedResources)
{
  std::cout << "Running AWGHR Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxResourcesPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get AWGHR base resource values
  Core::Resource AWGHR_Rsrc("PHX_AWGHR", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(AWGHR_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  // 2 AWGHR Channels, 8 resources (2 sides P/N * 2 pairs A/B * 2 channels)
  rsrcOffset = 0;
  bitMask.clear();
  maxResourcesPerBoard = MAX_RESOURCES_PER_BOARD_AWGHR;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxResourcesPerBoard, bitMask);
  CHECK_EQUAL(bitMask, AWGHR_Rsrc.constructMask());
}

TEST(configPhxAwghrNumberedResources)
{
  std::cout << "Running AWGHR Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxResourcesPerBoard;
  std::string name;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get AWGHR base resource values
  Core::Resource slot2Rsrc("Slot2", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_AWGHR", slot2Rsrc.getInstrument().getName());
  slotRsrcMap[2] = slot2Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot3Rsrc("Slot3", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_AWGHR", slot3Rsrc.getInstrument().getName());
  slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot33Rsrc("Slot33", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_AWGHR", slot33Rsrc.getInstrument().getName());
  slotRsrcMap[33] = slot33Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot34Rsrc("Slot34", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_AWGHR", slot34Rsrc.getInstrument().getName());
  slotRsrcMap[34] = slot34Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot45Rsrc("Slot45", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_AWGHR", slot45Rsrc.getInstrument().getName());
  slotRsrcMap[45] = slot45Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot47Rsrc("Slot47", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_AWGHR", slot47Rsrc.getInstrument().getName());
  slotRsrcMap[47] = slot47Rsrc.getInstrument().getBaseRsrc();

  // 2 AWGHR Channels, 4 resources (2 sides P/N  * 2 channels)
  rsrcOffset = 0;
  maxResourcesPerBoard = MAX_RESOURCES_PER_BOARD_AWGHR;

  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    for (int rsrcChn=0; rsrcChn < maxResourcesPerBoard; ++rsrcChn) {
      ConstructNumberedResource("AWG", slotNum, baseRsrc, rsrcOffset, rsrcChn, maxResourcesPerBoard, bitMask, name);
#if 0
	  printf( "\t rsrc name %-16s : slot %4d baseRsrc %4d  rsrcOffset %4d rsrcChn %4d maxChansPerBoard %3d  bitMask %#08X\n",
			  name.c_str(), slotNum, baseRsrc, rsrcOffset, rsrcChn, maxResourcesPerBoard, bitMask.str().c_str() );
#endif
      Core::Resource rsrc(name, &rsrcValid);
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}
