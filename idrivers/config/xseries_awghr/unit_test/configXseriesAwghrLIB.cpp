/*************************************************************************\
* (c) Copyright 2012-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//-----------------------------------------------------------------------------
// configXseriesAwghrLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>

#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include <algorithm>
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "config/xseries_awghr/AWGHRGlobals.h"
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

   // Get index of passed slot in the array of slots available for the instrument 
    const int boardSeqCX[]    = {  16, 8,  15, 7,  14, 6 };
    const int boardSeqMX20C[] = {  9,  6,  8,  5,  7,  4 };
    const int boardSeqDX[]    = {  8,  3,  4,  7,  5,  6 };
    const int boardSeqEX[]    = { 9, 10, 13, 21, 11,  12,    41, 42, 45, 53, 43, 44,    73, 74, 77, 85, 75, 76,    105, 106, 109, 117, 107, 108,   5, 6, 37, 38, 69, 70, 101, 102 };//Also works for MX,LX,RX
    const int* boardSeqStart(0);
    int boardSeqSize(0);
    if( ( strcmp(systemTypeName, "MX") == 0 ) ||
        ( strcmp(systemTypeName, "LX") == 0 ) ||
        ( strcmp(systemTypeName, "EX") == 0 ) ||
        ( strcmp(systemTypeName, "RX") == 0 ))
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
    int instanceUTL(boardSeqIndx * maxChannelsPerBoard + rsrcChn);

#if 0
    name += boost::lexical_cast<std::string>((instanceUTL >> 1) + 1);
    name += (instanceUTL % 2) ? 'N' : 'P';
#else
    const char 	*suff[] = { "P", "N" };
	std::string suffix = suff[rsrcChn % 2];
	name = Xseries::XSResourceHelper::getSlotChannelSyntax( (rsrcChn / 2) + 1, slot, rsrcBaseName, suffix);
#endif
  }
}

TEST(configXseriesAwghrsDisplay)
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
    //std::cout << "\n  Slot: " << rItr.getSlotId() << " " << inst << std::endl;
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

TEST(configXseriesAwghrs)
{
  std::cout << "Running AWGHR Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;

  int instrTypeId = -1;
  const int instRsrcSize(MAX_RESOURCES_PER_BOARD_AWGHR);
  // const std::string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const std::string stateString("Configured");

  // Slot specific values
  const int numInstrs = 5;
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
  } slotVals[numInstrs] = {
//
//                                                                        serialNum
//                                                               full          ^
//  slot slotStr  indexName  pathName        partNum     var     Rev    rev    ^
//  ---- -------- ---------  --------------- ----------  ----  -------  ----  -^-
    {9,  "Slot9",  "Slot9",  "AWGHR:Slot9",  "974-0239", "02", "02.34", "34", "0" },
    {11, "Slot11", "Slot11", "AWGHR:Slot11", "974-0239", "00", "00.12", "12", "0" },
    {21, "Slot21", "Slot21", "AWGHR:Slot21", "974-0239", "03", "03.56", "56", "0" },
    {13, "Slot13", "Slot13", "AWGHR:Slot13", "974-0239", "03", "03.56", "56", "0" },
    {44, "Slot44", "Slot44", "AWGHR:Slot44", "974-0239", "03", "03.56", "56", "0" }};

  // Test all AWGHR Instruments
  Core::Resource AllAwghrRsrc("AWGHR", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_AWGHR * 5, AllAwghrRsrc.getNumResourceItems());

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

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
    Core::InstrumentModule         &module       = inst.getModule("AWGHR");

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::ResourceId         &rscIdMod     = module.getRsrcId();
    const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL("AWGHR", inst.getName());
    CHECK_EQUAL("LTXC_AWGHR", inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL("LTXC_AWGHR", instrInfo.getName());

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

    CHECK_EQUAL(0,    instrHist.remainingSpace(hwc));

    CHECK_EQUAL(true, bus.isAlive(hwc));

    // Test registerBus entries.
	const char *regBusNames[] = { "BigBus", 0 };
	int j(0);
	for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
		if (j < bus.getRegBuses().size())
			CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
	CHECK_EQUAL(j, bus.getRegBuses().size());

    CHECK_EQUAL(false,             module.validId(hwc));
    CHECK_EQUAL(true,              module.isAlive(hwc));
    CHECK_EQUAL("AWGHR", module.getName());

    CHECK_EQUAL("LTXC", instrumentId.parentName());
    CHECK_EQUAL("AWGHR", instrumentId.getName());
    CHECK_EQUAL("LTXC_AWGHR", instrumentId.getFullName());
    CHECK_EQUAL("AWGHR", instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

	Core::FpgaList fpgas; // Verify all expected FPGAs are available and NOT programmable.
	const char *expFpgas[] = {"AWGHR_BI", "AWGHR_IC1", "AWGHR_IC2", 0 };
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
			CHECK_EQUAL(jDev, ((void*)0));	// Always true in sim if valid object.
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

TEST(configXseriesAwghrUnNumberedResources)
{
  std::cout << "Running AWGHR Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxResourcesPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get AWGHR base resource values
  Core::Resource AWGHR_Rsrc("AWGHR", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(AWGHR_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  // 2 AWGHR Channels, 4 resources (2 sides P/N  * 2 channels)
  rsrcOffset = 0;
  bitMask.clear();
  maxResourcesPerBoard = MAX_RESOURCES_PER_BOARD_AWGHR;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxResourcesPerBoard, bitMask);
  CHECK_EQUAL(bitMask, AWGHR_Rsrc.constructMask());
}

TEST(configXseriesAwghrNumberedResources)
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

  Core::Resource slot9Rsrc("Slot9", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("AWGHR", slot9Rsrc.getInstrument().getName());
  slotRsrcMap[9] = slot9Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot11Rsrc("Slot11", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("AWGHR", slot11Rsrc.getInstrument().getName());
  slotRsrcMap[11] = slot11Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot21Rsrc("Slot21", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("AWGHR", slot21Rsrc.getInstrument().getName());
  slotRsrcMap[21] = slot21Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot13Rsrc("Slot13", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("AWGHR", slot13Rsrc.getInstrument().getName());
  slotRsrcMap[13] = slot13Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot44Rsrc("Slot44", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("AWGHR", slot44Rsrc.getInstrument().getName());
  slotRsrcMap[44] = slot44Rsrc.getInstrument().getBaseRsrc();

  // 2 AWGHR Channels, 4 resources (2 sides P/N  * 2 channels)
  rsrcOffset = 0;
  maxResourcesPerBoard = MAX_RESOURCES_PER_BOARD_AWGHR;
  const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );

  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    for (int rsrcChn=0; rsrcChn < maxResourcesPerBoard; ++rsrcChn) {
      ConstructNumberedResource("AWG", slotNum, baseRsrc, rsrcOffset, rsrcChn, maxResourcesPerBoard, bitMask, name, systemTypeName);
      Core::Resource rsrc(name, &rsrcValid);
#if 0
		std::cout << slotNum << ", " << baseRsrc << ": " << rsrcChn << ", " << name << ", " << rsrc << ", " << rsrcValid << std::endl;
#endif
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}
