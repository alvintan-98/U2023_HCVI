//-----------------------------------------------------------------------------
// configPhxDd1096LIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "UTLDMDGlobals.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "registers/PHX_DADAPTER.h"

// To be able to print SimRegtable structure.
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"

#include <vector>
#include <map>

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
    name = rsrcBaseName;
    name += boost::lexical_cast<std::string>(Phoenix::PHXResourceHelper::system2userChannel(rsrcChn, slotNum, maxChannelsPerBoard, 0));
#else
	name = Phoenix::PHXResourceHelper::getSlotChannelSyntax( rsrcChn, slotNum, rsrcBaseName);
#endif
  }

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    bool isSim() {
	static bool isSim = dvrMgr->isSimulator();
	return isSim;
    }
}

TEST(configPhxDd1096sDisplay)
{
  std::cout << "Running DD1096 Instruments Display test...\n\n"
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

TEST(configPhxDd1096s)
{
    if(!isSim())
	return;

  std::cout << "Running DD1096 Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeId32 = -1, instrTypeId64 = -1;

  // Constants common to all DD1096 Instruments
  const string parentName ("LTXC");
  string instName   ("PHX_DD1096_32");
  string instIdName ("PHX_DD1096_32");
  string partName   ("PHX_DD1096_32");
  const string moduleName ("DD1096");
  const string bimoduleName ("DMDbus");
  string factoryName("LTXC_PHX_DD1096_32");
  string fullName   ("LTXC_PHX_DD1096_32");
  const string calName    ("CalData");

  const int instRsrcSize(MAX_CHANNELS_PER_BOARD_DD1096_32);
  const int calStorageSize = 6225920;
  const int histStorageSpace = 2097152;

  // const string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const string stateString("Configured");

  // Slot specific values
  const int numInstrs = 3;
  struct SlotValues {
    int boardType;   // DD1096-64 = 64, DD1096-32 = 32  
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
  } slotVals[numInstrs] =
      {{ 64,  3, "Slot3",  "IMA0_Slot3",  "PHX_DD1096_64:IMA0_Slot3",  "982-7419", "50", "50.AZ", "AZ", "0" },
       { 32, 33, "Slot33", "IMA1_Slot1",  "PHX_DD1096_32:IMA1_Slot1",  "982-7419", "40", "40.ZA", "ZA", "0" },
       { 32, 51, "Slot51", "IMA1_Slot19", "PHX_DD1096_32:IMA1_Slot19", "982-7419", "40", "40.ZB", "ZB", "0" }};

  // Test all DD1096 Instruments
  Core::Resource AllDD1096_32Rsrc("PHX_DD1096_32", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL( MAX_CHANNELS_PER_BOARD_DD1096_32 * 2 /*numInstrs*/, AllDD1096_32Rsrc.getArraySize());

  Core::Resource AllDD1096_64Rsrc("PHX_DD1096_64", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL( MAX_CHANNELS_PER_BOARD_DD1096_64 * 1 /*numInstrs*/, AllDD1096_64Rsrc.getArraySize());
  
  std::set<int> instrItemIdSet;
  // Test the individual DD1096 Instruments
  for (int idx = 0; idx < numInstrs; ++idx) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[idx].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getArraySize());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
    Core::HWContext::ResourcePusher stuffRsrc(hwc, *rItr);

    Core::Instrument &inst(rItr.getInstrument());
    int iBoardType(slotVals[idx].boardType);
    
    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
    Core::InstrumentModule         &module       = inst.getModule(moduleName);
    Core::InstrumentModule         &bimodule     = inst.getModule(bimoduleName);

    //const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::ResourceId         &rscIdMod     = module.getRsrcId();
    const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    instName    = (iBoardType == 64) ? "PHX_DD1096_64" : "PHX_DD1096_32";              // ("PHX_DD1096_32");
    instIdName  = (iBoardType == 64) ? "PHX_DD1096_64" : "PHX_DD1096_32";              // ("PHX_DD1096_32");
    partName    = (iBoardType == 64) ? "PHX_DD1096_64" : "PHX_DD1096_32";              // ("PHX_DD1096_32");
    factoryName = (iBoardType == 64) ? "LTXC_PHX_DD1096_64" : "LTXC_PHX_DD1096_32";    // ("LTXC_PHX_DD1096_32");
    fullName   =  (iBoardType == 64) ? "LTXC_PHX_DD1096_64" : "LTXC_PHX_DD1096_32";    // ("LTXC_PHX_DD1096_32");
  
    CHECK_EQUAL(instName,     inst.getName());
    CHECK_EQUAL(factoryName,  inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    //CHECK_EQUAL(pogoId,       inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called
    CHECK_EQUAL(fullName,     instrInfo.getName());
    
    int &instrTypeId =  (iBoardType == 64) ? instrTypeId64 :  instrTypeId32;
    if (instrTypeId == -1)
      instrTypeId = instrInfo.getInstrTypeId();
    else
      CHECK_EQUAL(instrTypeId, instrInfo.getInstrTypeId());

    CHECK_EQUAL(inst.getBaseRsrc(), instrInfo.getBaseRsrc());
    CHECK_EQUAL(inst.getBaseRsrc(), module.getBaseRsrc());

    CHECK_EQUAL(calStorageSize,     calStorage.getSize());
    CHECK_EQUAL(calName,            calStorage.getName());

    // No test for IdEeprom, other than it exists.
    //  It only contains 1 method Id extraction which must work for instrument existence on the system.
	unsigned int histSpace;
	instrHist.remainingSpace(hwc, &histSpace);
	CHECK_EQUAL(histStorageSpace, histSpace);

    CHECK_EQUAL(true,               bus.isAlive(hwc));

    // Test registerBus entries.
    const char *regBusNames[] = { "Seg0", "Seg1", "DmdBus", "CpiCfgBus", "Plx8112", "Plx9656", "DmdCfgBus", 0 };
    int jdx(0);
    for (const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++jdx) 
      if (jdx < bus.getRegBuses().size())
        CHECK_EQUAL(*nptr, bus.getRegBuses()[jdx]->getName(false));
    CHECK_EQUAL(jdx, bus.getRegBuses().size());

    CHECK_EQUAL(true,       module.validId(hwc));
    CHECK_EQUAL(true,       module.isAlive(hwc));
    CHECK_EQUAL(moduleName, module.getName());

    CHECK_EQUAL(parentName, instrumentId.parentName());
    CHECK_EQUAL(instIdName, instrumentId.getName());
    CHECK_EQUAL(fullName,   instrumentId.getFullName());
    CHECK_EQUAL(partName,   instrumentId.partName());

    CHECK_EQUAL(0,          histList.size());

    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
    const char *expFpgas[] = { "CPId", "DD1096_BI", "DD1096_IC", "DD1096_MC", "DD1096_MC", 0 };
    inst.gatherFpgas(hwc, fpgas, "*");
    for (const char **nptr(&expFpgas[0]); *nptr != 0; ++nptr) {
      Core::Fpga *fpga(0);
      for (Core::FpgaList::iterator itr(fpgas.begin()), iEnd(fpgas.end()); itr != iEnd; ++itr) 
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
    CHECK_EQUAL(slotVals[idx].slot,         rItr.getSlotId());

    // Make sure the instrument id is unique for each installed board (no need to compare with slotVals[i].instrItemId);
    CHECK(instrItemIdSet.find(instrInfo.getInstrItemId()) == instrItemIdSet.end());
    instrItemIdSet.insert(instrInfo.getInstrItemId());
    CHECK_EQUAL(slotVals[idx].indexName,    instrInfo.getIndexName());
    CHECK_EQUAL(slotVals[idx].pathName,     instrInfo.getPathName());
    CHECK_EQUAL(slotVals[idx].slot,         instrInfo.getSlotId());
    CHECK_EQUAL(slotVals[idx].fullRev,      instrInfo.getVRev());

    CHECK_EQUAL(slotVals[idx].variation,    instrumentId.variationId());
    CHECK_EQUAL(slotVals[idx].revision,     instrumentId.revisionId());
    CHECK_EQUAL(slotVals[idx].fullRev,      instrumentId.getFullVRev());
    CHECK_EQUAL(slotVals[idx].partNum,      instrumentId.partNum());
    CHECK_EQUAL(slotVals[idx].serialNum,    instrumentId.serialNum());

    ++rItr;
    CHECK(rItr.atEnd());
  }
}

TEST(configPhxDd1096UnNumberedResources)
{
    if(!isSim())
	return;

  std::cout << "Running DD1096 Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get DD1096 base resource values
  Core::Resource DD1096_32Rsrc("PHX_DD1096_32", &rsrcValid);
  CHECK(rsrcValid);
  for (Core::SlotRsrcIter rItr(DD1096_32Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  // 96 DD1096 Channels
  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DD1096_32;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, DD1096_32Rsrc.constructMask());


  Core::Resource DD1096_64Rsrc("PHX_DD1096_64", &rsrcValid);
  CHECK(rsrcValid);
  baseRsrcVec.clear();
  for (Core::SlotRsrcIter rItr(DD1096_64Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DD1096_64;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, DD1096_64Rsrc.constructMask());

}

TEST(configPhxDd1096NumberedResources)
{
    if(!isSim())
	return;

  std::cout << "Running DD1096 Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
//  std::string instrName("PHX_DD1096_32");
  std::string name;
  std::string rsrcBaseName;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get DD1096 base resource values
  Core::Resource slot3Rsrc("Slot3", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(/*instrName*/"PHX_DD1096_64", slot3Rsrc.getInstrument().getName());
  slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot33Rsrc("Slot33", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(/*instrName*/"PHX_DD1096_32", slot33Rsrc.getInstrument().getName());
  slotRsrcMap[33] = slot33Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot51Rsrc("Slot51", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(/*instrName*/"PHX_DD1096_32", slot51Rsrc.getInstrument().getName());
  slotRsrcMap[51] = slot51Rsrc.getInstrument().getBaseRsrc();

  // 96 DD1096 Channels
  rsrcOffset = 0;
  rsrcBaseName = UTL_PHX_CHDESIG_DP;
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DD1096_32;

  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
#if 0
        if (slotNum == 3)
            rsrcBaseName = "DD1096_64_";
        else if ((slotNum == 33) || (slotNum == 51))
            rsrcBaseName = "DD1096_32_";
     // rsrcBaseName =  (slotNum == 3) ? "DD1096_64_" : "DD1096_32_";
#endif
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

//----------------------------------------------------------------------------
