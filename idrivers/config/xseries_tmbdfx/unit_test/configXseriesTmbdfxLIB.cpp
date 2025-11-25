/*************************************************************************\
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
//-----------------------------------------------------------------------------
// configXseriesTmbdfxLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include <algorithm>
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/i2c/I2cBus.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "xseries_tmbdfx/TMBDFXGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"

using namespace LTXC;

namespace {

  const char* shortNames[] = {
    "TH_TMBDFX",
    "TH_TMBDFX_DIR",
    "TH_TMBDFX_DIR_REFCLK",
    "TH_TMBDFX_DIR_TMP",
    "TH_TMBDFX_DIR_TMP_REFCLK",
    "TH_TMBDFX_REFCLK",
    "TH_TMBDFX_TMU",
    "TH_TMBDFX_TMU_REFCLK"
  };

  const char*  longNames[] = {
    "LTXC_TH_TMBDFX",
    "LTXC_TH_TMBDFX_DIR",
    "LTXC_TH_TMBDFX_DIR_REFCLK",
    "LTXC_TH_TMBDFX_DIR_TMP",
    "LTXC_TH_TMBDFX_DIR_TMP_REFCLK",
    "LTXC_TH_TMBDFX_REFCLK",
    "LTXC_TH_TMBDFX_TMU",
    "LTXC_TH_TMBDFX_TMU_REFCLK"
  };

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

  void ConstructSlotChanResource(const std::string &rsrcBaseName,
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

    //TODO get from TesterBus
    const char 	*suff[] = { "A" , "B", "TRIG" };
	std::string suffix = suff[rsrcChn % 3];
	name = Xseries::XSResourceHelper::getSlotChannelSyntax( (rsrcChn / 3) + 1, slot, rsrcBaseName, suffix);

  }
}

TEST(configXseriesTmbdfxsDisplay)
{
  std::cout << "Running TMBDFX Instruments Display test...\n\n"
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

TEST(configXseriesTmbdfxs)
{
  std::cout << "Running TMBDFX Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeIds[] = { -1, -1, -1, -1, -1, -1, -1, -1 };

  const int instRsrcSize(MAX_RESOURCES_PER_BOARD_TMBDFX);
  // const std::string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const std::string stateString("Configured");
  
  // Slot specific values
  struct SlotValues {
    int instType;            // Index into shortNames[], etc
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
  } slotVals[] = {
//
//                                                                                                    serialNum
//                                                                                         full           ^    
// instTyp slot  slotStr  indexName  pathName                           partNum     var    rev     rev    ^    
//   ----- ----  -------- ---------  -------------------------------    ----------  ----  -------  ---   -^-   
//  {1,     16,  "Slot16", "Slot16", "TH_TMBDFX_DIR:Slot16",            "974-1107", "00", "00.AA", "AA", "0" },
//  {2,     18,  "Slot18", "Slot18", "TH_TMBDFX_DIR_REFCLK:Slot18",     "974-1109", "00", "00.AA", "AA", "0" },
//  {0,     80,  "Slot80", "Slot80", "TH_TMBDFX:Slot80",                "974-1010", "00", "00.AA", "AA", "0" },
//  {5,     82,  "Slot82", "Slot82", "TH_TMBDFX_REFCLK:Slot82",         "974-1012", "00", "00.AA", "AA", "0" },
    {3,     17,  "Slot17", "Slot17", "TH_TMBDFX_DIR_TMP:Slot17",        "974-1108", "00", "00.AA", "AA", "0" },
    {4,     49,  "Slot49", "Slot49", "TH_TMBDFX_DIR_TMP_REFCLK:Slot49", "974-1110", "00", "00.AA", "AA", "0" },
    {6,     81,  "Slot81", "Slot81", "TH_TMBDFX_TMU:Slot81",            "974-1011", "00", "00.AA", "AA", "0" },
    {7,    113, "Slot113","Slot113", "TH_TMBDFX_TMU_REFCLK:Slot113",    "974-0500", "00", "00.AA", "AA", "0" }
};
  const int numInstrs = sizeof(slotVals) / sizeof(slotVals[0]);


  std::cout << "Checking FXTMU" << std::endl;
  Core::Resource AllRsrc_FXTMU("FXTMU", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
	// 2 TMP boards + 2 TMU boards in the unison_config = 4 boards
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_TMBDFX * 4, AllRsrc_FXTMU.getNumResourceItems());

#if 0
	// TODO:  enable this when the physical driver registers both FXTMU and
	// FXTMP hardware types.
  std::cout << "Checking TMP" << std::endl;
  Core::Resource AllRsrc_TMP("TMP", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_TMBDFX * 2, AllRsrc_TMP.getNumResourceItems());
#endif

  std::cout << "Checking CLK" << std::endl;
  Core::Resource AllRsrc_CLK("CLK", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
	// There are 2 boards with REFCLK in the unison_config
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_TMBDFX * 2, AllRsrc_CLK.getNumResourceItems());

  std::set<int> instrItemIdSet;
  // Test the individual TMBDFX Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getNumResourceItems());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
    Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());
    int instType(slotVals[i].instType);

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
    Core::InstrumentModule         &module       = inst.getModule("TMBDFX");

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::InstrumentBusSM::I2cBusTable &i2cBusTable = bus.getI2cBuses();

    const Core::ResourceId         &rscIdMod     = module.getRsrcId();
    const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL(shortNames[instType], inst.getName());
    CHECK_EQUAL(longNames[instType], inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL(longNames[instType], instrInfo.getName());
    int &instrTypeId = instrTypeIds[instType];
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
    CHECK_EQUAL("TMBDFX", module.getName());

    CHECK_EQUAL("LTXC", instrumentId.parentName());
    CHECK_EQUAL(shortNames[instType], instrumentId.getName());
    CHECK_EQUAL(longNames[instType], instrumentId.getFullName());
    CHECK_EQUAL(shortNames[instType], instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

	Core::FpgaList fpgas; // Verify all expected FPGAs are available and NOT programmable.
	const char *expFpgas[] = { "TMBDFX_BI", 0 };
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
    
    for(auto i2cBus : i2cBusTable) {
      CHECK(i2cBus != NULL);
      if(i2cBus) {
        CHECK(bus.findI2cBus(i2cBus->name()) != NULL);
        CHECK_EQUAL(false, i2cBus->hasError(hwc));
      }
    }

    ++rItr;
    CHECK(rItr.atEnd());
  }
}

TEST(configXseriesTmbdfxUnNumberedResources)
{
  std::cout << "Running TMBDFX Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get TMBDFX base resource values
  Core::Resource TMBDFX_Rsrc("TH_TMBDFX_DIR_TMP", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(TMBDFX_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_RESOURCES_PER_BOARD_TMBDFX;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, TMBDFX_Rsrc.constructMask());
}

TEST(configXseriesTmbdfxNumberedResources)
{
  std::cout << "Running TMBDFX Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
  std::string name;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;

  // Get TH_TMBDFX_DIR_TMP/TH_TMBDFX_TMU base resource values

  Core::Resource slot17Rsrc("Slot17", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("TH_TMBDFX_DIR_TMP", slot17Rsrc.getInstrument().getName());
  slotRsrcMap[17] = slot17Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot49Rsrc("Slot49", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("TH_TMBDFX_DIR_TMP_REFCLK", slot49Rsrc.getInstrument().getName());
  slotRsrcMap[49] = slot49Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot81Rsrc("Slot81", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("TH_TMBDFX_TMU", slot81Rsrc.getInstrument().getName());
  slotRsrcMap[81] = slot81Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot113Rsrc("Slot113", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("TH_TMBDFX_TMU_REFCLK", slot113Rsrc.getInstrument().getName());
  slotRsrcMap[113] = slot113Rsrc.getInstrument().getBaseRsrc();

  rsrcOffset = 0;
  maxChannelsPerBoard = MAX_RESOURCES_PER_BOARD_TMBDFX;
  const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );

  const int slotSeq[] = { 17, 49, 81, 113 };
  const int numSlots = sizeof(slotSeq)/sizeof(slotSeq[0]);
  for (int i = 0; i < numSlots; i++)
  {
    int slotNum = slotSeq[i];
    int baseRsrc = slotRsrcMap[slotNum];
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      ConstructSlotChanResource("TMU", slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name, systemTypeName);
      Core::Resource rsrc(name, &rsrcValid);
#if 0
		std::cout << slotNum << ", " << baseRsrc << ": " << rsrcChn << ", " << name << ", " << rsrc << ", " << rsrcValid << std::endl;
#endif
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}
