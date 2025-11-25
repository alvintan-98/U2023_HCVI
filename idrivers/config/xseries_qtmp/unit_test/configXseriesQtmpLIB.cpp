/*************************************************************************\
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
//-----------------------------------------------------------------------------
// configXseriesQtmpLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "config/xseries_qtmp/QTMPGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"
#include <algorithm>

using namespace LTXC;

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
                                 const int slot,
                                 const int baseRsrc,
                                 const int rsrcOffset,
                                 const int rsrcChn,
                                 const int maxChannelsPerBoard,
                                 Cosmos::BitMask &bitMask,
                                 std::string &name,
                                 const char *systemTypeName) {
    bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcOffset + rsrcChn);
	name = "QTMU";
	// Get index of passed slot in the array of slots available for the instrument
	const int boardSeqCX[]    = {  13,  9, 14,  8, 15,  7 };
	const int boardSeqMX20C[] = {  19, 15,  7,  6,  8,  5 };
	const int boardSeqDX[]    = {   8,  3,  4,  7,  5,  6 };
	const int boardSeqEX[]    = {   9, 10, 11, 12, 13, 21,     41, 42, 43, 44, 45, 53,     73, 74, 75, 76, 77, 85,   105, 106, 107, 108, 109, 117,     5, 6, 37, 38 , 69, 70, 101, 102};//Also works for MX and LX

	const int* boardSeqStart(0);
	int boardSeqSize(0);
	if( strcmp(systemTypeName, "EX") == 0 ||
			strcmp(systemTypeName, "MX") == 0 ||
			strcmp(systemTypeName, "LX") == 0)
	{
		boardSeqStart = boardSeqEX;
		boardSeqSize = sizeof(boardSeqEX)/sizeof(int);
	}
	else if( strcmp(systemTypeName, "CX") == 0 )
	{
		boardSeqStart = boardSeqCX;
		boardSeqSize = sizeof(boardSeqCX)/sizeof(int);
	}
	else if( strcmp(systemTypeName, "MX20C") == 0 )
	{
		boardSeqStart = boardSeqMX20C;
		boardSeqSize = sizeof(boardSeqMX20C)/sizeof(int);
	}
	else if( strcmp(systemTypeName, "DX") == 0 )
	{
		boardSeqStart = boardSeqDX;
		boardSeqSize = sizeof(boardSeqDX)/sizeof(int);
	}
	else
	{
		COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup: system type is not supported: ", systemTypeName);
	}



    int boardSeqIndx = std::find(boardSeqStart, boardSeqStart+boardSeqSize, slot) - boardSeqStart;

    //TODO get from TesterBus
#if 0
    int instanceUTL(boardSeqIndx * maxChannelsPerBoard + rsrcChn);
    name += boost::lexical_cast<std::string>(((instanceUTL % 12) & 8) ?
    		                  (((instanceUTL / 12) * 4) + ((instanceUTL % 12) & 3) + 1) : // TRIG
    		                  (((instanceUTL / 12) * 4) + ((instanceUTL % 12) >> 1) + 1));
    name += '_';
    name += ((instanceUTL % 12) & 8) ? "TRIG" : ((instanceUTL % 2) ? "B" : "A");
#else
	std::string suffix = ((rsrcChn % 3) == 2) ? "TRIG" : ((rsrcChn % 3) == 1) ? "B" : "A";

	name = Xseries::XSResourceHelper::getSlotChannelSyntax( (rsrcChn / 3) + 1, slot, rsrcBaseName, suffix);
#endif
  }
}

TEST(configXseriesQtmpDisplay)
{
  std::cout << "Running QTMP Instruments Display test...\n\n"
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
    // std::cout << "\n  Slot: " << rItr.getSlotId() << " " << inst << std::endl;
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

TEST(configXseriesQtmps)
{
  std::cout << "Running QTMP/QTMU Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeIdQtmp = -1, instrTypeIdQtmu = -1;

  const int instRsrcSize(MAX_RESOURCES_PER_BOARD_QTMP);
  // const std::string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const std::string stateString("Configured");

  // Slot specific values
  const int numInstrs = 4;
  struct SlotValues {
    bool isQtmu;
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
  } slotVals[numInstrs] = {
//
//                                                                      
//                                                                   full          serialNum
//   isSwg slot slotStr  indexName  pathName       partNum     var   rev      rev     ^ 
//   ----  ---- -------- ---------  -------------  ----------  ----  -------  ----   -^- 
    {true,  10, "Slot10", "Slot10", "QTMU:Slot10", "974-1045", "00", "00.00", "00", "0" },
    {false, 12, "Slot12", "Slot12", "QTMP:Slot12", "974-1111", "00", "00.00", "00", "0" },
    {false, 41, "Slot41", "Slot41", "QTMP:Slot41", "974-1111", "00", "00.00", "00", "0" },
    {true,  45, "Slot45", "Slot45", "QTMU:Slot45", "974-1045", "00", "00.00", "00", "0" }
};

  // Test all QTMP/QTMU Instruments
  Core::Resource AllQtmpRsrc("QTMP", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  Core::Resource AllQtmuRsrc("QTMU", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_QTMP * numInstrs, AllQtmpRsrc.getNumResourceItems() + AllQtmuRsrc.getNumResourceItems());

  std::set<int> instrItemIdSet;
  // Test the individual QTMP Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getNumResourceItems());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
	Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());
    bool isQtmu(slotVals[i].isQtmu);

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
    Core::InstrumentModule         &module       = inst.getModule("QTMP");

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::ResourceId         &rscIdMod     = module.getRsrcId();
    const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL((isQtmu) ? "QTMU" : "QTMP", inst.getName());
    CHECK_EQUAL((isQtmu) ? "LTXC_QTMU" : "LTXC_QTMP", inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL((isQtmu) ? "LTXC_QTMU" : "LTXC_QTMP", instrInfo.getName());
    int &instrTypeId = (isQtmu) ? instrTypeIdQtmu : instrTypeIdQtmp;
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
	const char *regBusNames[] = { "BigBus", 0 };
	int j(0);
	for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j)
		if (j < bus.getRegBuses().size())
			CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
	CHECK_EQUAL(j, bus.getRegBuses().size());

    CHECK_EQUAL(false,             module.validId(hwc));
    CHECK_EQUAL(true,              module.isAlive(hwc));
    CHECK_EQUAL("QTMP", module.getName());

    CHECK_EQUAL("LTXC", instrumentId.parentName());
    CHECK_EQUAL((isQtmu) ? "QTMU" : "QTMP", instrumentId.getName());
    CHECK_EQUAL((isQtmu) ? "LTXC_QTMU" : "LTXC_QTMP", instrumentId.getFullName());
    CHECK_EQUAL((isQtmu) ? "QTMU" : "QTMP", instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

	Core::FpgaList fpgas; // Verify all expected FPGAs are available and NOT programmable.
	const char *expFpgas[] = { "QTMP_BI", "Tmu", "Tmu", 0 };
	inst.gatherFpgas(hwc, fpgas, "*");
	for(const char **nptr(&expFpgas[0]); *nptr != 0; ++nptr) {
		Core::Fpga *fpga(0);
		for(Core::FpgaList::iterator itr(fpgas.begin()); itr != fpgas.end(); ++itr)
			if ((*itr)->getName() == *nptr) {
				fpga = *itr;
				fpgas.erase(itr); // Elimnate from list so we can check for duplicates.
				break;
			}
		if (!fpga) {
			if (!isQtmu)
			CHECK_EQUAL(*nptr, "FPGA NOT FOUND"); // Test that will always fail.
		}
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

TEST(configXseriesQtmpUnNumberedResources)
{
  std::cout << "Running QTMP Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get QTMP base resource values
  Core::Resource QTMP_Rsrc("QTMP", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(QTMP_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_RESOURCES_PER_BOARD_QTMP;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, QTMP_Rsrc.constructMask());
}

TEST(configXseriesQtmpNumberedResources)
{
  std::cout << "Running QTMP/QTMU Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
  std::string name;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get QTMP/QTMU base resource values
  Core::Resource slot10Rsrc("Slot10", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("QTMU", slot10Rsrc.getInstrument().getName());
  slotRsrcMap[10] = slot10Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot12Rsrc("Slot12", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("QTMP", slot12Rsrc.getInstrument().getName());
  slotRsrcMap[12] = slot12Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot41Rsrc("Slot41", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("QTMP", slot41Rsrc.getInstrument().getName());
  slotRsrcMap[41] = slot41Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot45Rsrc("Slot45", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("QTMU", slot45Rsrc.getInstrument().getName());
  slotRsrcMap[45] = slot45Rsrc.getInstrument().getBaseRsrc();

  // 2 QTMP Channels, 8 resources (2 sides P/N * 2 pairs A/B * 2 channels)
  rsrcOffset = 0;
  maxChannelsPerBoard = MAX_RESOURCES_PER_BOARD_QTMP;
  const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );

  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
#if 0
      ConstructNumberedResource((slotNum == 10 || slotNum == 45) ? "QTMU" : "QTMP", slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name, systemTypeName);
#else
      ConstructNumberedResource("TMU", slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name, systemTypeName);
#endif
      Core::Resource rsrc(name, &rsrcValid);
#if 0
std::cout << slotNum << ", " << baseRsrc << ": " << rsrcChn << ", " << name << ", " << rsrc << ", " << rsrcValid << std::endl;
#endif
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}
