/*************************************************************************\
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
//-----------------------------------------------------------------------------
// configXseriesFxLIB.cpp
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
#include "xseries_fx1/FXGlobals.h"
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
    name += '_';


    // Get index of passed slot in the array of slots available for the instrument 
    const int boardSeqMX20C[] = { 16, 18, 15, 19, 20, 14, 21, 13 };
    const int boardSeqRX[]    = { 16, 18, 15, 19, 14, 20, 13, 21,    48, 50, 47, 51, 46, 52, 45, 53 };
    const int boardSeqEX[]    = { 16, 18, 15, 19, 14, 20, 13, 21,    48, 50, 47, 51, 46, 52, 45, 53,   80, 82, 79, 83, 78, 84, 77, 85,   112, 114, 111, 115, 110, 116, 109, 117 };//Also works for MX and LX

    const int* boardSeqStart(0);
    int boardSeqSize(0);
    if( strcmp(systemTypeName, "EX") == 0 ||
        strcmp(systemTypeName, "MX") == 0 ||
        strcmp(systemTypeName, "LX") == 0)
    {
        boardSeqStart = boardSeqEX;
        boardSeqSize = sizeof(boardSeqEX)/sizeof(int);
    }
    else if( strcmp(systemTypeName, "MX20C") == 0 )
    {
        boardSeqStart = boardSeqMX20C;
        boardSeqSize = sizeof(boardSeqMX20C)/sizeof(int);
    }
    else if( strcmp(systemTypeName, "RX") == 0 )
    {
        boardSeqStart = boardSeqRX;
        boardSeqSize = sizeof(boardSeqRX)/sizeof(int);
    }
    else
    {
        COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup: system type is not supported: ", systemTypeName);
    }

    int boardSeqIndx = std::find(boardSeqStart, boardSeqStart+boardSeqSize, slot) - boardSeqStart;

    //TODO get from TesterBus
#if 0
    int instanceUTL(boardSeqIndx * maxChannelsPerBoard + rsrcChn);
    name += boost::lexical_cast<std::string>(instanceUTL);
#else
	name = Xseries::XSResourceHelper::getSlotChannelSyntax( rsrcChn, slot, rsrcBaseName);
#endif
  }
}

TEST(configXseriesFxsDisplay)
{
  std::cout << "Running FX Instruments Display test...\n\n"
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

TEST(configXseriesFxs)
{
  std::cout << "Running TH_PECFX/TH_FACFX Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeIdFac = -1, instrTypeIdPec = -1;

  const int instRsrcSize(MAX_RESOURCES_PER_BOARD_FX);
  // const std::string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const std::string stateString("Configured");

  // Slot specific values
  const int numInstrs = 6;
  struct SlotValues {
    bool isFac;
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
//                                                                                       serialNum
//                                                                            full           ^    
//   isFac slot  slotStr    indexName  pathName            partNum     var    rev     rev    ^    
//   ----  ----  --------   ---------  ---------------    -----------  ----  -------  ---   -^-   
    {true,   14, "Slot14",  "Slot14",  "TH_FACFX:Slot14",  "974-1009", "00", "00.AZ", "AZ", "0" },
    {true,   15, "Slot15",  "Slot15",  "TH_FACFX:Slot15",  "974-1009", "02", "02.ZA", "ZA", "0" },
    {false,  16, "Slot16",  "Slot16",  "TH_PECFX:Slot16",  "974-1008", "00", "00.AZ", "AZ", "0" },
    {false, 109, "Slot109", "Slot109", "TH_PECFX:Slot109", "974-1008", "02", "02.ZA", "ZA", "0" },
    {false, 110, "Slot110", "Slot110", "TH_PECFX:Slot110", "974-1008", "03", "03.ZB", "ZB", "0" },
    {true,  111, "Slot111", "Slot111", "TH_FACFX:Slot111", "974-1630", "03", "03.ZB", "ZB", "0" }
};

  // Test all TH_PECFX/TH_FACFX Instruments
  Core::Resource AllPecRsrc("TH_PECFX", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_FX * 3, AllPecRsrc.getNumResourceItems());
  Core::Resource AllFacRsrc("TH_FACFX", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_FX * 3, AllFacRsrc.getNumResourceItems());

  std::set<int> instrItemIdSet;
  // Test the individual FX Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getNumResourceItems());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
	Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());
    bool isFac(slotVals[i].isFac);

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
    Core::InstrumentModule         &module       = inst.getModule("FX1");

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::ResourceId         &rscIdMod     = module.getRsrcId();
    const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL((isFac) ? "TH_FACFX" : "TH_PECFX", inst.getName());
    CHECK_EQUAL((isFac) ? "LTXC_TH_FACFX" : "LTXC_TH_PECFX", inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL((isFac) ? "LTXC_TH_FACFX" : "LTXC_TH_PECFX", instrInfo.getName());
    int &instrTypeId = (isFac) ? instrTypeIdFac : instrTypeIdPec;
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
	const char *regBusNames[] = { "BigBus", "HugeBus", 0 };
	int j(0);
	for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
		if (j < bus.getRegBuses().size())
			CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
	CHECK_EQUAL(j, bus.getRegBuses().size());

    CHECK_EQUAL(false,             module.validId(hwc));
    CHECK_EQUAL(true,              module.isAlive(hwc));
    CHECK_EQUAL("FX1", module.getName());

    CHECK_EQUAL("LTXC", instrumentId.parentName());
    CHECK_EQUAL((isFac) ? "TH_FACFX" : "TH_PECFX", instrumentId.getName());
    CHECK_EQUAL((isFac) ? "LTXC_TH_FACFX" : "LTXC_TH_PECFX", instrumentId.getFullName());
    CHECK_EQUAL((isFac) ? "TH_FACFX" : "TH_PECFX", instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

	Core::FpgaList fpgas; // Verify all expected FPGAs are available
	const char *expFpgas[] = { "FX1_BI", "FX1_REG", 0 };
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
			CHECK_EQUAL(jDev!=0, true);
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

TEST(configXseriesFxUnNumberedResources)
{
  std::cout << "Running FX Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get FX base resource values
  Core::Resource FX_Rsrc("TH_PECFX", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(FX_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_RESOURCES_PER_BOARD_FX;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, FX_Rsrc.constructMask());
}

TEST(configXseriesFxNumberedResources)
{
  std::cout << "Running TH_PECFX/TH_FACFX Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
  std::string name;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get TH_PECFX/TH_FACFX base resource values
  Core::Resource slot14Rsrc("Slot14", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("TH_FACFX", slot14Rsrc.getInstrument().getName());
  slotRsrcMap[14] = slot14Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot15Rsrc("Slot15", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("TH_FACFX", slot15Rsrc.getInstrument().getName());
  slotRsrcMap[15] = slot15Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot16Rsrc("Slot16", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("TH_PECFX", slot16Rsrc.getInstrument().getName());
  slotRsrcMap[16] = slot16Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot109Rsrc("Slot109", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("TH_PECFX", slot109Rsrc.getInstrument().getName());
  slotRsrcMap[109] = slot109Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot110Rsrc("Slot110", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("TH_PECFX", slot110Rsrc.getInstrument().getName());
  slotRsrcMap[110] = slot110Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot111Rsrc("Slot111", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("TH_FACFX", slot111Rsrc.getInstrument().getName());
  slotRsrcMap[111] = slot111Rsrc.getInstrument().getBaseRsrc();

  rsrcOffset = 0;
  maxChannelsPerBoard = MAX_RESOURCES_PER_BOARD_FX;
  const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );

  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      ConstructNumberedResource("DP", slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name, systemTypeName);
      Core::Resource rsrc(name, &rsrcValid);
#if 0
		std::cout << slotNum << ", " << baseRsrc << ": " << rsrcChn << ", " << name << ", " << rsrc << ", " << rsrcValid << std::endl;
#endif
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}


TEST(configXseriesfx1CustomResources)
{
    int slots[] = { 14, 15, 16, 109, 110, 111 };
    int numSlots = sizeof(slots)/sizeof(int);
    std::string primaryPinToken("pinIsPrimary");
    std::string partnerPinToken("partnerPin");

  // Test the individual Instruments
  for (int slot = 0; slot < numSlots; ++slot) {
       Core::Instrument *inst(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slots[slot]));
      const LTXC::Core::ResourceItemList &resourceItems = inst->getResourceItemList();
      for (LTXC::Core::ResourceItemList::const_iterator resourceItemIter = resourceItems.begin(); resourceItemIter != resourceItems.end(); resourceItemIter++)
      {
          int idx =  (*resourceItemIter)->getRsrcNum() - inst->getBaseRsrc();
          if (idx >= 0 && idx < MAX_RESOURCES_PER_BOARD_FX)
          {
              std::string partnerPinValue (Xseries::XSResourceHelper::getSlotChannelSyntax(idx^0x1, slots[slot], UTL_XS_CHDESIG_DP));
              std::string primaryPinValue((idx%2 == 0) ? "true" : "false"); 
              CHECK ((*resourceItemIter)->testAttribute(primaryPinToken, primaryPinValue));
              CHECK ((*resourceItemIter)->testAttribute(partnerPinToken, partnerPinValue));
          }
      }
  }
}
