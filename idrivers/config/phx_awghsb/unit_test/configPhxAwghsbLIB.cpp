/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
//-----------------------------------------------------------------------------
// configPhxAwghsbLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "registers/PHX_XADAPTER.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h" // To be able to print SimRegtable structure
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "xseries_awghsb/AWGHSBGlobals.h"
#include "support_lib/rf_config/RFConfigManager.h"
#include <iomanip>

using namespace std;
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
                                 const int slotNum,
                                 const int baseRsrc,
                                 const int rsrcOffset,
                                 const int rsrcChn,
                                 const int maxChannelsPerBoard,
                                 Cosmos::BitMask &bitMask,
                                 std::string &name) {
    bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcOffset + rsrcChn);
#if 0
    int instanceUTL(Phoenix::PHXResourceHelper::system2userChannel(rsrcChn, slotNum, maxChannelsPerBoard, 0));
    name = rsrcBaseName;
    name += boost::lexical_cast<std::string>((instanceUTL >> 2) + 1);
    name += ((instanceUTL >> 1) % 2) ? 'B' : 'A';
    name += (instanceUTL % 2) ? 'N' : 'P';
#else
	std::string suffix = "";
	suffix += ((rsrcChn / 2) % 2) == 1 	? 'B' : 'A';
	suffix += (rsrcChn % 2) == 1 		? 'N' : 'P';

	name = Phoenix::PHXResourceHelper::getSlotChannelSyntax( (rsrcChn / 4) + 1, slotNum, rsrcBaseName, suffix);
#endif
  }

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    bool isSim() {
	static bool isSim = dvrMgr->isSimulator();
	return isSim;
    }
}

TEST(configPhxAwghsbsDisplay)
{
  std::cout << "Running AWGHSB Instruments Display test...\n\n";

  Core::Resource instrRsrcs("_PHX_AWGHSB"); // Look for all related AWGHSB instrument resources, including SlotID.
  instrRsrcs |= Core::Resource("_PHX_SWGHSB"); // Include SWG also.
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

  std::cout<<"AWG/SWG-HSB: "<<sortList.size()<<" related resources: "<<instrRsrcs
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
    for (unsigned int i(0); i<rbTbl.size(); ++i) {
      Phoenix::CpiRegMirror *simBus(dynamic_cast<Phoenix::CpiRegMirror*>(rbTbl[i]));
      if (simBus) simBus->displaySimTable(std::cout);
      else rbTbl[i]->getRegisterTable().displayTable(std::cout, true, "    ");
    }
  }
}

TEST(configPhxAwghsbs)
{
    if(!isSim())
	return;

  std::cout << "Running AWGHSB/SWGHSB Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeIdSwg = -1, instrTypeIdAwg = -1;

  // Constants common to all AWGHSB Instruments
  const string parentName ("LTXC");
  const string calName    ("CalData");

  const int instRsrcSize(MAX_RESOURCES_PER_BOARD_AWGHSB);
  const int calStorageSize = 6225920;
  const int histStorageSpace = 2097152;

  // const string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const string stateString("Configured");

  // Slot specific values
  const int numInstrs = 6;
  struct SlotValues {
    bool isSwg;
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
//                                                                                               serialNum
//                                                                                    full           ^    
//   isSwg slot slotStr  indexName       pathName                  partNum     var    rev     rev    ^    
//   ----  ---- -------- ---------       ------------------------  ----------  ----  -------  ---   -^-   
    {true,   2, "Slot2",  "IMA0_Slot2",  "PHX_SWGHSB:IMA0_Slot2",  "982-1157", "00", "00.AZ", "AZ", "0" },
    {false,  3, "Slot3",  "IMA0_Slot3",  "PHX_AWGHSB:IMA0_Slot3",  "982-1005", "00", "00.AZ", "AZ", "0" },
    {false, 33, "Slot33", "IMA1_Slot1",  "PHX_AWGHSB:IMA1_Slot1",  "982-1005", "02", "02.ZA", "ZA", "0" },
    {false, 34, "Slot34", "IMA1_Slot2",  "PHX_AWGHSB:IMA1_Slot2",  "982-1005", "05", "05.ZB", "ZB", "0" },
    {true,  45, "Slot45", "IMA1_Slot13", "PHX_SWGHSB:IMA1_Slot13", "982-1157", "02", "02.ZA", "ZA", "0" },
    {true,  47, "Slot47", "IMA1_Slot15", "PHX_SWGHSB:IMA1_Slot15", "982-1157", "08", "08.ZB", "ZB", "0" }};

  // Test all AWGHSB Instruments
  Core::Resource AllAwghsbRsrc("PHX_AWGHSB", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_AWGHSB * numInstrs, AllAwghsbRsrc.getNumResourceItems());  //	3 for Seg1 on AWGHSB


  std::set<int> instrItemIdSet;
  // Test the individual AWGHSB Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getNumResourceItems());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
	Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());
    bool isSwg(slotVals[i].isSwg);
    const string moduleName("AWGHSB");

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
    CHECK_EQUAL((isSwg) ? "PHX_SWGHSB" : "PHX_AWGHSB", inst.getName());
    CHECK_EQUAL((isSwg) ? "LTXC_PHX_SWGHSB" : "LTXC_PHX_AWGHSB", inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL((isSwg) ? "LTXC_PHX_SWGHSB" : "LTXC_PHX_AWGHSB", instrInfo.getName());
    int &instrTypeId = (isSwg) ? instrTypeIdSwg : instrTypeIdAwg;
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
    CHECK_EQUAL((isSwg) ? "PHX_SWGHSB" : "PHX_AWGHSB", instrumentId.getName());
    CHECK_EQUAL((isSwg) ? "LTXC_PHX_SWGHSB" : "LTXC_PHX_AWGHSB", instrumentId.getFullName());
    CHECK_EQUAL((isSwg) ? "PHX_SWGHSB" : "PHX_AWGHSB", instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
    struct expFpgaList {
      const char *expFpga;
      const bool devExists;
    } expFpgas[] = {{"CPIx", 1}, {"AWGHSB_BI", 1}, {"CPLD1", 0}, {"CPLD2", 0}};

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

TEST(configPhxAwghsbUnNumberedResources)
{
    if(!isSim())
	return;

  std::cout << "Running AWGHSB Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get AWGHSB base resource values
  Core::Resource AWGHSB_Rsrc("PHX_AWGHSB", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(AWGHSB_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  // 2 AWGHSB Channels, 8 resources (2 sides P/N * 2 pairs A/B * 2 channels)
  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_RESOURCES_PER_BOARD_AWGHSB;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
#if 0		
  		//	RETURN TO THIS AND FIX IT
  CHECK_EQUAL(bitMask, AWGHSB_Rsrc.constructMask());
#endif
}

TEST(configPhxAwghsbNumberedResources)
{
    if(!isSim())
	return;

  std::cout << "Running AWGHSB/SWGHSB Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
  std::string name;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get AWGHSB/SWGHSB base resource values
  Core::Resource slot2Rsrc("Slot2", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_SWGHSB", slot2Rsrc.getInstrument().getName());
  slotRsrcMap[2] = slot2Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot3Rsrc("Slot3", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_AWGHSB", slot3Rsrc.getInstrument().getName());
  slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot33Rsrc("Slot33", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_AWGHSB", slot33Rsrc.getInstrument().getName());
  slotRsrcMap[33] = slot33Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot34Rsrc("Slot34", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_AWGHSB", slot34Rsrc.getInstrument().getName());
  slotRsrcMap[34] = slot34Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot45Rsrc("Slot45", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_SWGHSB", slot45Rsrc.getInstrument().getName());
  slotRsrcMap[45] = slot45Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot47Rsrc("Slot47", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_SWGHSB", slot47Rsrc.getInstrument().getName());
  slotRsrcMap[47] = slot47Rsrc.getInstrument().getBaseRsrc();

  // Done checking all the simConfig AwgSwg instruments exist.
  int numFound(0); // Verify they are registered to the RfSystem::HwConfigTable as AWG instruments.
  const Core::InstrumentList &iList(RFSystem::HwConfigTable::get().getRegisteredInstruments(Cosmos::PooledString("AWG")));
  for(unsigned int i(0); i< iList.size(); ++i) 
      if (slotRsrcMap.find(iList[i]->getSlotId()) != slotRsrcMap.end()) 
          numFound++;
  CHECK(numFound == slotRsrcMap.size());

  // 2 AWGHSB Channels, 8 resources (2 sides P/N * 2 pairs A/B * 2 channels)
  rsrcOffset = 0;
  maxChannelsPerBoard = MAX_RESOURCES_PER_BOARD_AWGHSB;

  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    std::string instrConnmapName;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      ConstructNumberedResource("AWG", slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name);
#if 0
	  printf( "\t rsrc name %-16s : slot %4d baseRsrc %4d  rsrcOffset %4d rsrcChn %4d maxChansPerBoard %3d  bitMask %#08X\n",
			  name.c_str(), slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask.str().c_str() );
#endif
      Core::Resource rsrc(name, &rsrcValid);
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
      if (rsrcValid && instrConnmapName.empty())
          instrConnmapName = rsrc.getInstrument().getName().substr(4); // Knock off leading PHX_
    }
    for (int jnum(5); jnum<9; jnum++) { // Check for RFConnectionMap Jnumbers
      name = instrConnmapName+std::to_string(slotNum)+"_J"+std::to_string(jnum);
      Core::Resource rsrc(name, &rsrcValid);
#if 0
		std::cout << slotNum << ", " << baseRsrc << ": " << name << ", " << rsrc << ", " << rsrcValid << std::endl;
#endif
        CHECK(rsrcValid);
    }
  }
}

//----------------------------------------------------------------------------
