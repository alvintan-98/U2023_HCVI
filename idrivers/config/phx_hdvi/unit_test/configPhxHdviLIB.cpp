//-----------------------------------------------------------------------------
// configPhxHdviLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include "UnisonDriver.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include <vector>
#include <map>

#define NOT_THIRD_PARTY // do not define if as third party idriver because third party does not have access to all code

using namespace LTXC;

namespace {
  int const MAX_CHANNELS_PER_BOARD_HDVI(72);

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
#if 0
    name = rsrcBaseName;
    name += boost::lexical_cast<std::string>(Phoenix::PHXResourceHelper::system2userChannel(rsrcChn, slotNum, maxChannelsPerBoard, 1));
#else
	name = Phoenix::PHXResourceHelper::getSlotChannelSyntax( rsrcChn + 1, slotNum, rsrcBaseName);
#endif
  }

  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }
}

TEST(configPhxHdvisDisplay)
{
  std::cout << "Running HDVI Instruments Display test...\n\n"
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
#ifdef NOT_THIRD_PARTY
      Phoenix::CpiRegMirror *simBus(dynamic_cast<Phoenix::CpiRegMirror*>(rbTbl[i]));
      if (simBus) simBus->displaySimTable(std::cout);
      else
#endif
        rbTbl[i]->getRegisterTable().displayTable(std::cout, true, "    ");
    }
  }
}

TEST(configPhxHdvis)
{
  if(!isSim())
    return;

  std::cout << "Running HDVI Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all HDVI Instruments
  const std::string parentName ("LTXC");
  const std::string instName   ("PHX_HDVI");
  const std::string instIdName ("PHX_HDVI");
  const std::string partName   ("PHX_HDVI");
  const std::string moduleName ("HDVI");
  const std::string bimoduleName ("DMDbus");
  const std::string factoryName("LTXC_PHX_HDVI");
  const std::string fullName   ("LTXC_PHX_HDVI");
  const std::string calName    ("CalData");

  const int instRsrcSize(MAX_CHANNELS_PER_BOARD_HDVI);
  const int calStorageSize = 6225920;
  const int histStorageSpace = 2097152;

  // const std::string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const std::string stateString("Configured");

  // Slot specific values
  const int numInstrs = 3;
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
  } slotVals[numInstrs] =
      {{  3, "Slot3",  "IMA0_Slot3", "PHX_HDVI:IMA0_Slot3", "982-7642", "04", "04.AZ", "AZ", "0" },
       { 33, "Slot33", "IMA1_Slot1", "PHX_HDVI:IMA1_Slot1", "982-7642", "34", "34.ZA", "ZA", "0" },
       { 34, "Slot34", "IMA1_Slot2", "PHX_HDVI:IMA1_Slot2", "982-7642", "35", "35.ZB", "ZB", "0" }};

  // Test all HDVI Instruments
  Core::Resource AllHdviRsrc("PHX_HDVI", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_CHANNELS_PER_BOARD_HDVI * numInstrs, AllHdviRsrc.getArraySize());

  std::set<int> instrItemIdSet;
  // Test the individual HDVI Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getArraySize());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
	Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
    Core::InstrumentModule         &module       = inst.getModule(moduleName);
    Core::InstrumentModule         &bimodule       = inst.getModule(bimoduleName);

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::ResourceId         &rscIdMod     = module.getRsrcId();
    const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL(instName,     inst.getName());
    CHECK_EQUAL(factoryName,  inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL(fullName,          instrInfo.getName());
    if(instrTypeId == -1)
        instrTypeId = instrInfo.getInstrTypeId();
    else
        CHECK_EQUAL(instrTypeId, instrInfo.getInstrTypeId());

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
	const char *regBusNames[] = { "Seg0", "Seg1", "DmdBus", "CpiCfgBus", "Plx8112", "Plx9656", "DmdCfgBus", 0 };
	int j(0);
	for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
		if (j < bus.getRegBuses().size())
			CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
	CHECK_EQUAL(j, bus.getRegBuses().size());

    CHECK_EQUAL(true,              module.validId(hwc));
    CHECK_EQUAL(true,              module.isAlive(hwc));
    CHECK_EQUAL(moduleName,        module.getName());

    CHECK_EQUAL(parentName,        instrumentId.parentName());
    CHECK_EQUAL(instIdName,        instrumentId.getName());
    CHECK_EQUAL(fullName,          instrumentId.getFullName());
    CHECK_EQUAL(partName,          instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

	Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
	const char *expFpgas[] = { "CPId", "HDVI_BI", "HDVI_IC", 0 };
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
			if (jDev != NULL) {
				CHECK_EQUAL(true, jDev->isValid());	// Always true in sim if valid object.
				CHECK_EQUAL(true, jDev->isProgrammed());
			}
			else
				CHECK_EQUAL(*nptr, "Has No JTagDevice for Programming");  // Test that will always fail.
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

TEST(configPhxHdviUnNumberedResources)
{
  if(!isSim())
    return;

  std::cout << "Running HDVI Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get HDVI base resource values
  Core::Resource HDVI_Rsrc("PHX_HDVI", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(HDVI_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  // 72 HDVI Channels
  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_HDVI;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, HDVI_Rsrc.constructMask());
}

TEST(configPhxHdviNumberedResources)
{
  if(!isSim())
    return;

  std::cout << "Running HDVI Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
  std::string instrName("PHX_HDVI");
  std::string name;
  std::string rsrcBaseName;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get HDVI base resource values
  Core::Resource slot3Rsrc("Slot3", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot3Rsrc.getInstrument().getName());
  slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot33Rsrc("Slot33", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot33Rsrc.getInstrument().getName());
  slotRsrcMap[33] = slot33Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot34Rsrc("Slot34", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot34Rsrc.getInstrument().getName());
  slotRsrcMap[34] = slot34Rsrc.getInstrument().getBaseRsrc();

  // 72 HDVI Channels
  rsrcOffset = 0;
  rsrcBaseName = "VI";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_HDVI;

  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      ConstructNumberedResource(rsrcBaseName, slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name);
#if 0
	  printf( "\t rsrc name %-16s : slot %4d baseRsrc %4d  rsrcOffset %4d rsrcChn %4d maxChansPerBoard %3d  bitMask %#08X\n",
			  name.c_str(), slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask.str().c_str() );
#endif
      Core::Resource rsrc(name, &rsrcValid);
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}
