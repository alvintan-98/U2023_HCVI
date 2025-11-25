/*************************************************************************\
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
//-----------------------------------------------------------------------------
// configXseriesVi16LIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include <algorithm>
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "xseries_vi16/VI16Globals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"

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
    name = rsrcBaseName;
    if (std::isdigit(name[name.length() - 1]))
      name += '_';
	// Get index of passed slot in the array of slots available for the instrument 
	const int boardSeqCX[]    = {  3, 19, 20, 21,  4, 18,  5, 17 };//Also works for RX
	const int boardSeqMX20C[] = {  3, 10, 11, 12, 13, 21, 14, 20 };
	const int boardSeqDX[]    = {  3,  8,  4,  7,  5,  6 };
	const int boardSeqEX[]    = {  8,  7,  6,  5, 13, 21, 14, 20,    40, 39, 38, 37, 45, 53, 46, 52,    72, 71, 70, 69, 77, 85, 78, 84,    104, 103, 102, 101, 109, 117, 110, 116,    4, 3, 9, 10, 11, 12, 15, 16, 17, 18, 19,    36, 35, 41, 42, 43, 44, 47, 48, 49, 50, 51,    68, 67, 73, 74, 75, 76, 79, 80, 81, 82, 83,    100, 99, 105, 106, 107, 108, 111, 112, 113, 114, 115 };//Also works for MX and LX

	const int* boardSeqStart(0);
	int boardSeqSize(0);
	if( strcmp(systemTypeName, "EX") == 0 ||
			strcmp(systemTypeName, "MX") == 0 ||
			strcmp(systemTypeName, "LX") == 0)
	{
		boardSeqStart = boardSeqEX;
		boardSeqSize = sizeof(boardSeqEX)/sizeof(int);
	}
	else if( strcmp(systemTypeName, "CX") == 0 ||
			strcmp(systemTypeName, "RX") == 0)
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
    name += boost::lexical_cast<std::string>(instanceUTL + 1);
#else
		name = Xseries::XSResourceHelper::getSlotChannelSyntax( rsrcChn + 1, slot, rsrcBaseName);
#endif
  }
}

TEST(configXseriesVi16sDisplay)
{
  std::cout << "Running VI16 Instruments Display test...\n\n"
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

TEST(configXseriesVi16s)
{
  std::cout << "Running VI16/VI16B Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeIdVi16b = -1, instrTypeIdVi16 = -1;

  const int instRsrcSize(MAX_RESOURCES_PER_BOARD_VI16);
  // const std::string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const std::string stateString("Configured");

  // Slot specific values
  const int numInstrs = 5;
  struct SlotValues {
    bool isVi16b;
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
//                                                                                    serialNum
//                                                                         full           ^    
// isVi16b slot  slotStr  indexName  pathName           partNum     var    rev     rev    ^    
//   ----  ----  -------- ---------  ---------------    ----------  ----  -------  ---   -^-   
    {false,  5,  "Slot5", "Slot5",   "HEX_VI:Slot5",    "974-0230", "00", "00.07", "07", "0" },
    {true,   6,  "Slot6", "Slot6",   "HEX_VIB:Slot6",   "974-1025", "00", "00.07", "07", "0" },
    {true,   7,  "Slot7", "Slot7",   "HEX_VIB:Slot7",   "974-1025", "00", "00.07", "07", "0" },
    {false,  8,  "Slot8", "Slot8",   "HEX_VI:Slot8",    "974-0230", "00", "00.07", "07", "0" },
    {true,  13, "Slot13","Slot13",   "HEX_VIB:Slot13",  "974-1025", "00", "00.07", "07", "0" }
};

  // Test all VI16/VI16B Instruments
  Core::Resource AllVi16Rsrc("VI16", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_VI16 * 2, AllVi16Rsrc.getNumResourceItems());
  Core::Resource AllVi16bRsrc("VI16B", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_VI16 * 3, AllVi16bRsrc.getNumResourceItems());

  std::set<int> instrItemIdSet;
  // Test the individual VI16 Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getNumResourceItems());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
	Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());
    bool isVi16b(slotVals[i].isVi16b);

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
    Core::InstrumentModule         &module       = inst.getModule("VI16");

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::ResourceId         &rscIdMod     = module.getRsrcId();
    const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL((isVi16b) ? "HEX_VIB" : "HEX_VI", inst.getName());
    CHECK_EQUAL((isVi16b) ? "LTXC_HEX_VIB" : "LTXC_HEX_VI", inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL((isVi16b) ? "LTXC_HEX_VIB" : "LTXC_HEX_VI", instrInfo.getName());
    int &instrTypeId = (isVi16b) ? instrTypeIdVi16b : instrTypeIdVi16;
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
    CHECK_EQUAL("VI16", module.getName());

    CHECK_EQUAL("LTXC", instrumentId.parentName());
    CHECK_EQUAL((isVi16b) ? "HEX_VIB" : "HEX_VI", instrumentId.getName());
    CHECK_EQUAL((isVi16b) ? "LTXC_HEX_VIB" : "LTXC_HEX_VI", instrumentId.getFullName());
    CHECK_EQUAL((isVi16b) ? "HEX_VIB" : "HEX_VI", instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

	Core::FpgaList fpgas; // Verify all expected FPGAs are available and NOT programmable.
	const char *expFpgas[] = { "VI16_BI", 0 };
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

TEST(configXseriesVi16UnNumberedResources)
{
  std::cout << "Running VI16 Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get VI16 base resource values
  Core::Resource VI16_Rsrc("VI16", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(VI16_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  // 16 Channels
  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_RESOURCES_PER_BOARD_VI16;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, VI16_Rsrc.constructMask());
}

TEST(configXseriesVi16NumberedResources)
{
  std::cout << "Running VI16/VI16B Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
  std::string name;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get VI16/VI16B base resource values
  Core::Resource slot5Rsrc("Slot5", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("HEX_VI", slot5Rsrc.getInstrument().getName());
  slotRsrcMap[5] = slot5Rsrc.getInstrument().getBaseRsrc();
  
  Core::Resource slot6Rsrc("Slot6", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("HEX_VIB", slot6Rsrc.getInstrument().getName());
  slotRsrcMap[6] = slot6Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot7Rsrc("Slot7", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("HEX_VIB", slot7Rsrc.getInstrument().getName());
  slotRsrcMap[7] = slot7Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot8Rsrc("Slot8", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("HEX_VI", slot8Rsrc.getInstrument().getName());
  slotRsrcMap[8] = slot8Rsrc.getInstrument().getBaseRsrc();
  
  Core::Resource slot13Rsrc("Slot13", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("HEX_VIB", slot13Rsrc.getInstrument().getName());
  slotRsrcMap[13] = slot13Rsrc.getInstrument().getBaseRsrc();

  // 16 Channels
  rsrcOffset = 0;
  maxChannelsPerBoard = MAX_RESOURCES_PER_BOARD_VI16;
  const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );

  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      ConstructNumberedResource("VI", slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name, systemTypeName);
      Core::Resource rsrc(name, &rsrcValid);
#if 0
		std::cout << slotNum << ", " << baseRsrc << ": " << rsrcChn << ", " << name << ", " << rsrc << ", " << rsrcValid << std::endl;
#endif
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}
