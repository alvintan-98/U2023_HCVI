//-----------------------------------------------------------------------------
// configPhxHsioLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h" // To be able to print SimRegtable structure
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "cosmlib/time/LoopTimer.h"
#include "xseries_hsio/HSIOGlobals.h"

#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SiteRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "config/infrastructures/PhxAdaptXInfra/XSysHugeReg.h"
#include "config/infrastructures/PhxAdaptXInfra/XSysHugeRsrcIter.h"
#include "cosmlib/string_util/EnvAccess.h"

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
                                 const int maxChannelsPerBoard,
                                 Cosmos::BitMask &bitMask,
                                 std::string &name) {
    bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcOffset + rsrcChn);
	if ( ( rsrcChn % 4) == 0 )
	{
		name = Phoenix::PHXResourceHelper::getSlotChannelSyntax( (rsrcChn / 4) + 1, slotNum, UTL_PHX_CHDESIG_TX, "P");
	} 
	else if ( ( rsrcChn % 4) == 1 )
	{
		name = Phoenix::PHXResourceHelper::getSlotChannelSyntax( (rsrcChn / 4) + 1, slotNum, UTL_PHX_CHDESIG_TX, "N");
	} 
	else if ( ( rsrcChn % 4) == 2 )
	{
		name = Phoenix::PHXResourceHelper::getSlotChannelSyntax( (rsrcChn / 4) + 1, slotNum, UTL_PHX_CHDESIG_RX, "P");
	} 
	else
	{
		name = Phoenix::PHXResourceHelper::getSlotChannelSyntax( (rsrcChn / 4) + 1, slotNum, UTL_PHX_CHDESIG_RX, "N");
	}
  }
}

TEST(configPhxHsiosDisplay)
{
  std::cout << "Running HSIO Instruments Display test...\n\n"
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

TEST(configPhxHsios)
{
  std::cout << "Running HSIO Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all HSIO Instruments
  const string parentName ("LTXC");
  const string calName    ("CalData");

  const int instRsrcSize(MAX_RESOURCES_PER_BOARD_HSIO);
  const int calStorageSize = 6225920;
  const int histStorageSpace = 2097152;

  // const string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const string stateString("Configured");

  // Slot specific values
  const int numInstrs = 4;  //Number of test instruments defined below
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
    { 3, "Slot3",  "IMA0_Slot3",  "PHX_HSIO:IMA0_Slot3",  "979-1363", "00", "00.AA", "AA", "0" },
    { 7, "Slot7",  "IMA0_Slot7",  "PHX_HSIO:IMA0_Slot7",  "979-1363", "00", "00.AA", "AA", "0" },
    {33, "Slot33", "IMA1_Slot1",  "PHX_HSIO:IMA1_Slot1",  "974-1363", "00", "00.AA", "AA", "0" },
    {34, "Slot34", "IMA1_Slot2",  "PHX_HSIO:IMA1_Slot2",  "974-1363", "00", "00.AA", "AA", "0" }
  };

  // Test all HSIO Instruments
  Core::Resource AllHsioRsrc("HSIO", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_HSIO * 4, AllHsioRsrc.getNumResourceItems());

  std::set<int> instrItemIdSet;
  // Test the individual HSIO Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getNumResourceItems());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
    Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());
    const string moduleName("HSIO");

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
    CHECK_EQUAL("PHX_HSIO", inst.getName());
    CHECK_EQUAL("LTXC_PHX_HSIO", inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL("LTXC_PHX_HSIO", instrInfo.getName());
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
    const char *regBusNames[] = { "Seg0", "Seg1", "BigBus", "HugeBus", "CpiCfgBus", 0 };
    int j(0);
    for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
      if (j < bus.getRegBuses().size())
        CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
    CHECK_EQUAL(j, bus.getRegBuses().size());

    CHECK_EQUAL(false,             module.validId(hwc));
    CHECK_EQUAL(false,             module.validId(hwc)); // PHX_HSIO is a nativeCPIx with only the top-level instrument ID.
    CHECK_EQUAL(true,              module.isAlive(hwc));
    CHECK_EQUAL(moduleName,        module.getName());

    CHECK_EQUAL(parentName,        instrumentId.parentName());
    CHECK_EQUAL("PHX_HSIO", instrumentId.getName());
    CHECK_EQUAL("LTXC_PHX_HSIO", instrumentId.getFullName());
    CHECK_EQUAL("PHX_HSIO", instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
    const char *expFpgas[] = { "CPIx", /* XXXX FIXME "HSIO_IC",*/ 0 };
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
          CHECK_EQUAL(true, jDev->isValid());
          CHECK_EQUAL(true, jDev->isProgrammed());
        }
        else
          CHECK_EQUAL(*nptr, "Has No JTagDevice for Programming");  // Test that will always fail.
      }
    }
    CHECK_EQUAL(3, fpgas.size()); // Verify we have detected all expected FPGA's.

    // Check slot specific values
    CHECK_EQUAL(slotVals[i].slot,         rItr.getSlotId());

    // Make sure the instrument id is unique for each installed board (no need to compare with slotVals[i].instrItemId);
    CHECK(instrItemIdSet.find (instrInfo.getInstrItemId()) == instrItemIdSet.end ());
    instrItemIdSet.insert (instrInfo.getInstrItemId());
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

TEST(configPhxHsioUnNumberedResources)
{
  std::cout << "Running HSIO Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get HSIO base resource values
  Core::Resource HSIO_Rsrc("HSIO", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(HSIO_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  // 2 HSIO Channels, 8 resources (2 sides TX/RX * 2 pairs P/N * 2 channels)
  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_RESOURCES_PER_BOARD_HSIO;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, HSIO_Rsrc.constructMask());
}

TEST(configPhxHsioNumberedResources)
{
  std::cout << "Running HSIO Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
  std::string name;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get HSIO base resource values
  Core::Resource slot3Rsrc("Slot3", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_HSIO", slot3Rsrc.getInstrument().getName());
  slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot7Rsrc("Slot7", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_HSIO", slot7Rsrc.getInstrument().getName());
  slotRsrcMap[7] = slot7Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot33Rsrc("Slot33", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_HSIO", slot33Rsrc.getInstrument().getName());
  slotRsrcMap[33] = slot33Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot34Rsrc("Slot34", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_HSIO", slot34Rsrc.getInstrument().getName());
  slotRsrcMap[34] = slot34Rsrc.getInstrument().getBaseRsrc();

  // 32 HSIO Channels, 8 lanes of 2 sides P/N * 2 pairs TX/RX
  rsrcOffset = 0;
  maxChannelsPerBoard = MAX_RESOURCES_PER_BOARD_HSIO;

  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      ConstructNumberedResource("HSIO", slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name);
#if 0
	  printf( "\t rsrc name %-16s : slot %4d baseRsrc %4d  rsrcOffset %4d rsrcChn %4d maxChansPerBoard %3d  bitMask %#08X\n",
			  name.c_str(), slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask.str().c_str() );
#endif
      Core::Resource rsrc(name, &rsrcValid);
      // HELP, Niraj : Debug purpose only
      std::cout << "PHX_HSIO " << slotNum << ", " << baseRsrc << ": " << rsrcChn << ", " << name << ", " << rsrc << ", " << rsrcValid << std::endl;
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
  if (!Cosmos::EnvAccess::getInt("PHX_TEST_HUGESPEED")) {
    std::cout<<" Skipping speed test, setenv PHX_TEST_HUGESPEED 1 to enable."<<std::endl;
    return;
  }
  Cosmos::LoopTimer segRegWr     (" Seg1 RegWr Time");
  Cosmos::LoopTimer segRegRd     (" Seg1 RegRd Time");
  Cosmos::LoopTimer dhugRegWr    (" Direct HugeWr Time");
  Cosmos::LoopTimer dhugRegRd    (" Direct HugeRd Time");
  Cosmos::LoopTimer ahug0RegWr   (" Adjust F1  HugeWr Time");
  Cosmos::LoopTimer ahug0RegRd   (" Adjust F1  HugeRd Time");
  Cosmos::LoopTimer ahug5RegWr   (" Adjust F32 HugeWr Time");
  Cosmos::LoopTimer ahug5RegRd   (" Adjust F32 HugeRd Time");
  Cosmos::LoopTimer dRsrc0RegWr  (" 1Rsrc Fmt0  Wr Time");
  Cosmos::LoopTimer dRsrc0RegRd  (" 1Rsrc Fmt0  Rd Time");
  Cosmos::LoopTimer dRsrc5RegWr  (" 1Rsrc Fmt32 Wr Time");
  Cosmos::LoopTimer dRsrc5RegRd  (" 1Rsrc Fmt32 Rd Time");
  Cosmos::LoopTimer xsysHugWrC0  (" XsysHugeWr 1Rsrc F1  Time");
  Cosmos::LoopTimer xsysHugRdC0  (" XsysHugeRd 1Rsrc F1  Time");
  Cosmos::LoopTimer xsysHugWrC5  (" XsysHugeWr 1Rsrc F32 Time");
  Cosmos::LoopTimer xsysHugRdC5  (" XsysHugeRd 1Rsrc F32 Time");
  Cosmos::LoopTimer xsysHugWrG1C0(" XsysHugeWr Grp4  F1  Time");
  Cosmos::LoopTimer xsysHugRdG1C0(" XsysHugeRd Grp4  F1  Time");
  Cosmos::LoopTimer xsysHugWrG1C5(" XsysHugeWr Grp4  F32 Time");
  Cosmos::LoopTimer xsysHugRdG1C5(" XsysHugeRd Grp4  F32 Time");
  Cosmos::LoopTimer xsysHugWrG2C0(" XsysHugeWr Grp16 F1  Time");
  Cosmos::LoopTimer xsysHugRdG2C0(" XsysHugeRd Grp16 F1  Time");
  Cosmos::LoopTimer xsysHugWrG2C5(" XsysHugeWr Grp16 F32 Time");
  Cosmos::LoopTimer xsysHugRdG2C5(" XsysHugeRd Grp16 F32 Time");
  Cosmos::LoopTimer xsysHugWrGAC0(" XsysHugeWr All   F1  Time");
  Cosmos::LoopTimer xsysHugRdGAC0(" XsysHugeRd All   F1  Time");
  Cosmos::LoopTimer xsysHugWrGAC1(" XsysHugeWr All   F2  Time");
  Cosmos::LoopTimer xsysHugRdGAC1(" XsysHugeRd All   F2  Time");
  Cosmos::LoopTimer xsysHugWrGAC2(" XsysHugeWr All   F4  Time");
  Cosmos::LoopTimer xsysHugRdGAC2(" XsysHugeRd All   F4  Time");
  Cosmos::LoopTimer xsysHugWrGAC3(" XsysHugeWr All   F8  Time");
  Cosmos::LoopTimer xsysHugRdGAC3(" XsysHugeRd All   F8  Time");
  Cosmos::LoopTimer xsysHugWrGAC4(" XsysHugeWr All   F16 Time");
  Cosmos::LoopTimer xsysHugRdGAC4(" XsysHugeRd All   F16 Time");
  Cosmos::LoopTimer xsysHugWrGAC5(" XsysHugeWr All   F32 Time");
  Cosmos::LoopTimer xsysHugRdGAC5(" XsysHugeRd All   F32 Time");

  Cosmos::LoopTimer getTInfoLoop (" GetThreadInfo Time");
  Cosmos::LoopTimer setRsrcLoop (" SetResource   Time");
  Cosmos::LoopTimer getHWCLoop (" Get HWContext Reg & Rsrc");
  Cosmos::LoopTimer localRegLoop (" LocalReg     Time");
  Cosmos::LoopTimer localSRInsaLoop (" LocalSlotInstance a Time");
  Cosmos::LoopTimer localBRInsaLoop (" LocalSeg Instance a Time");
  Cosmos::LoopTimer localXRInsaLoop (" LocalSiteInstance a Time");
  Cosmos::LoopTimer localHRInsaLoop (" LocalHugeInstance a Time");
  Cosmos::LoopTimer localSRInsbLoop (" LocalSlotInstance b Time");
  Cosmos::LoopTimer localBRInsbLoop (" LocalSeg Instance b Time");
  Cosmos::LoopTimer localXRInsbLoop (" LocalSiteInstance b Time");
  Cosmos::LoopTimer localHRInsbLoop (" LocalHugeInstance b Time");

  Cosmos::LoopTimer localRRUseLoop (" LocalRsrcItrUsage Time");
  Cosmos::LoopTimer localSRUseLoop (" LocalSlotItrUsage Time");
  Cosmos::LoopTimer localBRUseLoop (" LocalSegItrUsage  Time");
  Cosmos::LoopTimer localIRUseLoop (" LocalItemItrUsage Time");
  Cosmos::LoopTimer localTRUseLoop (" LocalTypeItrUsage Time");
  Cosmos::LoopTimer localXRUseLoop (" LocalSiteItrUsage Time");
  Cosmos::LoopTimer localHRUseLoop (" LocalHugeItrUsage Time");

  Cosmos::LoopTimer localRRItrLoopa(" LocalRsrcItrLoopa Time");
  Cosmos::LoopTimer localSRItrLoopa(" LocalSlotItrLoopa Time");
  Cosmos::LoopTimer localBRItrLoopa(" LocalSegItrLoopa  Time");
  Cosmos::LoopTimer localIRItrLoopa(" LocalItemItrLoopa Time");
  Cosmos::LoopTimer localTRItrLoopa(" LocalTypeItrLoopa Time");
  Cosmos::LoopTimer localXRItrLoopa(" LocalSiteItrLoopa Time");
  Cosmos::LoopTimer localHRItrLoopa(" LocalHugeItrLoopa Time");

  Cosmos::LoopTimer localRRItrLoopb(" LocalRsrcItrLoopb Time");
  Cosmos::LoopTimer localSRItrLoopb(" LocalSlotItrLoopb Time");
  Cosmos::LoopTimer localBRItrLoopb(" LocalSegItrLoopb  Time");
  Cosmos::LoopTimer localIRItrLoopb(" LocalItemItrLoopb Time");
  Cosmos::LoopTimer localTRItrLoopb(" LocalTypeItrLoopb Time");
  Cosmos::LoopTimer localXRItrLoopb(" LocalSiteItrLoopb Time");
  Cosmos::LoopTimer localHRItrLoopb(" LocalHugeItrLoopb Time");

  Cosmos::LoopTimer localRRItrLoop4(" LocalRsrcItrLoop4 Time");
  Cosmos::LoopTimer localSRItrLoop4(" LocalSlotItrLoop4 Time");
  Cosmos::LoopTimer localBRItrLoop4(" LocalSegItrLoop4  Time");
  Cosmos::LoopTimer localIRItrLoop4(" LocalItemItrLoop4 Time");
  Cosmos::LoopTimer localTRItrLoop4(" LocalTypeItrLoop1 Time");
  Cosmos::LoopTimer localXRItrLoop4(" LocalSiteItrLoop1 Time");
  Cosmos::LoopTimer localHRItrLoop41(" LocalHugeItrLoop41 Time");
  Cosmos::LoopTimer localHRItrLoop42(" LocalHugeItrLoop42 Time");
  Cosmos::LoopTimer localHRItrLoop44(" LocalHugeItrLoop44 Time");

  Core::Resource phxHsioAll("PHX_HSIO");
  Core::Resource phxHsioGrp1a;
  Core::Resource phxHsioGrp1b;
  Core::Resource phxHsioGrp4;
  Core::Resource phxHsioGrp16;
  phxHsioGrp1a = slot3Rsrc.getFirstResourceItem();
  phxHsioGrp1b = Core::Resource("Slot33[15]");
  phxHsioGrp4  = slot3Rsrc.getFirstResourceItem(); // Group 4 = 1 per instrument.
  phxHsioGrp4 |= Core::Resource("Slot7[9]");
  phxHsioGrp4 |= Core::Resource("Slot33[5]");
  phxHsioGrp4 |= Core::Resource("Slot34[13]");
  phxHsioGrp16 = phxHsioGrp4;
  phxHsioGrp16 |= Core::Resource("Slot3[4]");
  phxHsioGrp16 |= Core::Resource("Slot3[8]");
  phxHsioGrp16 |= Core::Resource("Slot3[12]");
  phxHsioGrp16 |= Core::Resource("Slot7[4]");
  phxHsioGrp16 |= Core::Resource("Slot7[0]");
  phxHsioGrp16 |= Core::Resource("Slot7[12]");
  phxHsioGrp16 |= Core::Resource("Slot33[0]");
  phxHsioGrp16 |= Core::Resource("Slot33[8]");
  phxHsioGrp16 |= Core::Resource("Slot33[12]");
  phxHsioGrp16 |= Core::Resource("Slot34[4]");
  phxHsioGrp16 |= Core::Resource("Slot34[8]");
  phxHsioGrp16 |= Core::Resource("Slot34[0]");

  int regIterations(10000);
  int grpIterations(1000);
  Core::HWContext hwc;
  Core::Register &reg(hwc.getRegister());

  Core::RegisterBus &segBus(slot3Rsrc.getInstrument().getBus().getRegisterBus("Seg1")); // Seg1Bus.
  reg.setRegisterBus(segBus);
  while(segRegWr.loop(regIterations)) reg.write(0x00, 0x00);
  while(segRegRd.loop(regIterations)) reg.read (0x00);

  Core::RegisterBus &hugeBus(slot3Rsrc.getInstrument().getBus().getRegisterBus("HugeBus")); // HugeBus.
  reg.setRegisterBus(hugeBus);
  while(dhugRegWr.loop(regIterations)) reg.write(0x0800, 0x00);   // CPIx code for a Fmt1 register.
  while(dhugRegRd.loop(regIterations)) reg.read (0x0800);      
  while(ahug0RegWr.loop(regIterations)) reg.write(0x00004, 0x00);   // Huge code for a Fmt1 register.
  while(ahug0RegRd.loop(regIterations)) reg.read (0x00004);      
  while(ahug5RegWr.loop(regIterations)) reg.write(0x00080, 0x00);   // Huge code for a Fmt1 register.
  while(ahug5RegRd.loop(regIterations)) reg.read (0x00080);      

  reg.setResource(phxHsioGrp1a); // Select 1 Rsrc.
  while(dRsrc0RegWr.loop(regIterations)) reg.write(0x0800, 0x00);   // CPIx code for a Fmt1 register.
  while(dRsrc0RegRd.loop(regIterations)) reg.read (0x0800);      
  while(dRsrc5RegWr.loop(regIterations)) reg.write(0x5800, 0x00);   // CPIx code for a Fmt32 register.
  while(dRsrc5RegRd.loop(regIterations)) reg.read (0x5800);      

  Phoenix::XSysHugeReg::setResource(phxHsioGrp1a); // Select 1 Rsrc.
  while(xsysHugWrC0.loop(regIterations)) Phoenix::XSysHugeReg::write(0x0800, 0x00);  // CPIx code for a Fmt1 register.
  while(xsysHugRdC0.loop(regIterations)) Phoenix::XSysHugeReg::read (0x0800);
  while(xsysHugWrC5.loop(regIterations)) Phoenix::XSysHugeReg::write(0x5800, 0x00);  // CPIx code for a Fmt32 register.
  while(xsysHugRdC5.loop(regIterations)) Phoenix::XSysHugeReg::read (0x5800);      

  Phoenix::XSysHugeReg::setResource(phxHsioGrp4); // Select 1 Rsrc per instrument (4 total).
  while(xsysHugWrG1C0.loop(grpIterations)) Phoenix::XSysHugeReg::write(0x0800, 0x00);
  while(xsysHugRdG1C0.loop(grpIterations)) Phoenix::XSysHugeReg::read (0x0800);      
  while(xsysHugWrG1C5.loop(grpIterations)) Phoenix::XSysHugeReg::write(0x5800, 0x00);
  while(xsysHugRdG1C5.loop(grpIterations)) Phoenix::XSysHugeReg::read (0x5800);      

  Phoenix::XSysHugeReg::setResource(phxHsioGrp16); // Select 4 Rsrc per instrument (16 total).
  while(xsysHugWrG2C0.loop(grpIterations)) Phoenix::XSysHugeReg::write(0x0800, 0x00);
  while(xsysHugRdG2C0.loop(grpIterations)) Phoenix::XSysHugeReg::read (0x0800);      
  while(xsysHugWrG2C5.loop(grpIterations)) Phoenix::XSysHugeReg::write(0x5800, 0x00);
  while(xsysHugRdG2C5.loop(grpIterations)) Phoenix::XSysHugeReg::read (0x5800);      

  Phoenix::XSysHugeReg::setResource(phxHsioAll); // Select All HSIO Rsrcs (4 * 32).
  while(xsysHugWrGAC0.loop(grpIterations)) Phoenix::XSysHugeReg::write(0x0800, 0x00);
  while(xsysHugRdGAC0.loop(grpIterations)) Phoenix::XSysHugeReg::read (0x0800);      
  while(xsysHugWrGAC1.loop(grpIterations)) Phoenix::XSysHugeReg::write(0x1800, 0x00);
  while(xsysHugRdGAC1.loop(grpIterations)) Phoenix::XSysHugeReg::read (0x1800);      
  while(xsysHugWrGAC2.loop(grpIterations)) Phoenix::XSysHugeReg::write(0x2800, 0x00);
  while(xsysHugRdGAC2.loop(grpIterations)) Phoenix::XSysHugeReg::read (0x2800);      
  while(xsysHugWrGAC3.loop(grpIterations)) Phoenix::XSysHugeReg::write(0x3800, 0x00);
  while(xsysHugRdGAC3.loop(grpIterations)) Phoenix::XSysHugeReg::read (0x3800);      
  while(xsysHugWrGAC4.loop(grpIterations)) Phoenix::XSysHugeReg::write(0x4800, 0x00);
  while(xsysHugRdGAC4.loop(grpIterations)) Phoenix::XSysHugeReg::read (0x4800);      
  while(xsysHugWrGAC5.loop(grpIterations)) Phoenix::XSysHugeReg::write(0x5800, 0x00);
  while(xsysHugRdGAC5.loop(grpIterations)) Phoenix::XSysHugeReg::read (0x5800);      

  /* void XSysHugeReg::write(unsigned int cpixReg, unsigned int val)
  {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(XSysHugeRsrcIter hugeItr(_threadRsrc(tinfo.getId()),cpixReg); !hugeItr.atEnd(); ++hugeItr) {
      reg.setResource(*hugeItr);
      reg.write(cpixReg,val);
    }
  } */
  
  reg.setResource(phxHsioGrp1a); // Select 1 Rsrc.
  while(getTInfoLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    //Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    //reg.setResource(phxHsioGrp1a); // Select 1 Rsrc.
    //reg.write(0x0800,0x00);
  }
  Core::TesterBus::ThreadInfo &rtinfo(Core::TesterBusIf().getThreadInfo());
  rtinfo.getHWContext().getRegister().setResource(phxHsioGrp1a); // Select 1 Rsrc.
  while(getHWCLoop.loop(regIterations)) {
    Core::Register &reg(rtinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    //reg.setResource(phxHsioGrp1a); // Select 1 Rsrc.
    //reg.write(0x0800,0x00);
  }
  while(setRsrcLoop.loop(regIterations)) {
    reg.setResource(phxHsioGrp1a); // Select 1 Rsrc.
  }
  while(localRegLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    reg.setResource(phxHsioGrp1a); // Select 1 Rsrc.
    reg.write(0x0800,0x00);
  }
  while(localSRInsaLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Core::SlotRsrcIter sItr(phxHsioGrp1a);
    reg.setResource(phxHsioGrp1a); // Select 1 Rsrc.
    reg.write(0x0800,sItr.getRsrcId().getUpdCount());
  }
  while(localBRInsaLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Core::SegmentRsrcIter bItr(phxHsioGrp1a);
    reg.setResource(phxHsioGrp1a); // Select 1 Rsrc.
    reg.write(0x0800,bItr.getRsrcId().getUpdCount());
  }
  while(localXRInsaLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Core::SiteRsrcIter xItr(phxHsioGrp1a);
    reg.setResource(phxHsioGrp1a); // Select 1 Rsrc.
    reg.write(0x0800,xItr.getRsrcId().getUpdCount());
  }
  while(localHRInsaLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Phoenix::XSysHugeRsrcIter hItr(phxHsioGrp1a,0x0800);
    reg.setResource(phxHsioGrp1a); // Select 1 Rsrc.
    reg.write(0x0800,hItr.getRsrcId().getUpdCount());
  }

  while(localSRInsbLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Core::SlotRsrcIter sItr(phxHsioGrp1b);
    reg.setResource(phxHsioGrp1b); // Select 1 Rsrc.
    reg.write(0x0800,sItr.getRsrcId().getUpdCount());
  }
  while(localBRInsbLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Core::SegmentRsrcIter bItr(phxHsioGrp1b);
    reg.setResource(phxHsioGrp1b); // Select 1 Rsrc.
    reg.write(0x0800,bItr.getRsrcId().getUpdCount());
  }
  while(localXRInsbLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Core::SiteRsrcIter xItr(phxHsioGrp1b);
    reg.setResource(phxHsioGrp1b); // Select 1 Rsrc.
    reg.write(0x0800,xItr.getRsrcId().getUpdCount());
  }
  while(localHRInsbLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Phoenix::XSysHugeRsrcIter hItr(phxHsioGrp1b,0x0800);
    reg.setResource(phxHsioGrp1b); // Select 1 Rsrc.
    reg.write(0x0800,hItr.getRsrcId().getUpdCount());
  }

  Core::Resource spdRsrc(phxHsioGrp1b);
  while(localRRUseLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Core::RsrcItemIter rItr(spdRsrc);
    reg.setResource(*rItr); // Select 1 Rsrc.
    reg.write(0x0800,rItr.getRsrcId().getUpdCount());
  }
  while(localSRUseLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Core::SlotRsrcIter sItr(spdRsrc);
    reg.setResource(*sItr); // Select 1 Rsrc.
    reg.write(0x0800,sItr.getRsrcId().getUpdCount());
  }
  while(localBRUseLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Core::SegmentRsrcIter bItr(spdRsrc);
    reg.setResource(*bItr); // Select 1 Rsrc.
    reg.write(0x0800,bItr.getRsrcId().getUpdCount());
  }
  while(localIRUseLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Core::InstrItemRsrcIter iItr(spdRsrc);
    reg.setResource(*iItr); // Select 1 Rsrc.
    reg.write(0x0800,iItr.getRsrcId().getUpdCount());
  }
  while(localTRUseLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Core::InstrTypeRsrcIter tItr(spdRsrc);
    reg.setResource(*tItr); // Select 1 Rsrc.
    reg.write(0x0800,tItr.getRsrcId().getUpdCount());
  }
  while(localXRUseLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Core::SiteRsrcIter xItr(spdRsrc);
    reg.setResource(*xItr); // Select 1 Rsrc.
    reg.write(0x0800,xItr.getRsrcId().getUpdCount());
  }
  while(localHRUseLoop.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    Phoenix::XSysHugeRsrcIter hItr(spdRsrc,0x0800);
    reg.setResource(*hItr); // Select 1 Rsrc.
    reg.write(0x0800,hItr.getRsrcId().getUpdCount());
  }

  //----------------------------------------------------------------
  while(localRRItrLoopa.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::RsrcItemIter rItr(phxHsioGrp1a); !rItr.atEnd(); ++rItr) {
      reg.setResource(*rItr);
      reg.write(0x0800,rItr.getRsrcId().getUpdCount());
    }
  }
  while(localSRItrLoopa.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::SlotRsrcIter sItr(phxHsioGrp1a); !sItr.atEnd(); ++sItr) {
      reg.setResource(*sItr);
      reg.write(0x0800,sItr.getRsrcId().getUpdCount());
    }
  }
  while(localBRItrLoopa.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::SegmentRsrcIter bItr(phxHsioGrp1a); !bItr.atEnd(); ++bItr) {
      reg.setResource(*bItr);
      reg.write(0x0800,bItr.getRsrcId().getUpdCount());
    }
  }
  while(localIRItrLoopa.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::InstrItemRsrcIter iItr(phxHsioGrp1a); !iItr.atEnd(); ++iItr) {
      reg.setResource(*iItr);
      reg.write(0x0800,iItr.getRsrcId().getUpdCount());
    }
  }
  while(localTRItrLoopa.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::InstrTypeRsrcIter tItr(phxHsioGrp1a); !tItr.atEnd(); ++tItr) {
      reg.setResource(*tItr);
      reg.write(0x0800,tItr.getRsrcId().getUpdCount());
    }
  }
  while(localXRItrLoopa.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::SiteRsrcIter xItr(phxHsioGrp1a); !xItr.atEnd(); ++xItr) {
      reg.setResource(*xItr);
      reg.write(0x0800,xItr.getRsrcId().getUpdCount());
    }
  }
  while(localHRItrLoopa.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Phoenix::XSysHugeRsrcIter hItr(phxHsioGrp1a,0x0800); !hItr.atEnd(); ++hItr) {
      reg.setResource(*hItr);
      reg.write(0x0800,hItr.getRsrcId().getUpdCount());
    }
  }

  //----------------------------------------------------------------
  while(localRRItrLoopb.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::RsrcItemIter rItr(phxHsioGrp1b); !rItr.atEnd(); ++rItr) {
      reg.setResource(*rItr);
      reg.write(0x0800,rItr.getRsrcId().getUpdCount());
    }
  }
  while(localSRItrLoopb.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::SlotRsrcIter sItr(phxHsioGrp1b); !sItr.atEnd(); ++sItr) {
      reg.setResource(*sItr);
      reg.write(0x0800,sItr.getRsrcId().getUpdCount());
    }
  }
  while(localBRItrLoopb.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::SegmentRsrcIter bItr(phxHsioGrp1b); !bItr.atEnd(); ++bItr) {
      reg.setResource(*bItr);
      reg.write(0x0800,bItr.getRsrcId().getUpdCount());
    }
  }
  while(localIRItrLoopb.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::InstrItemRsrcIter iItr(phxHsioGrp1b); !iItr.atEnd(); ++iItr) {
      reg.setResource(*iItr);
      reg.write(0x0800,iItr.getRsrcId().getUpdCount());
    }
  }
  while(localTRItrLoopb.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::InstrTypeRsrcIter tItr(phxHsioGrp1b); !tItr.atEnd(); ++tItr) {
      reg.setResource(*tItr);
      reg.write(0x0800,tItr.getRsrcId().getUpdCount());
    }
  }
  while(localXRItrLoopb.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::SiteRsrcIter xItr(phxHsioGrp1b); !xItr.atEnd(); ++xItr) {
      reg.setResource(*xItr);
      reg.write(0x0800,xItr.getRsrcId().getUpdCount());
    }
  }
  while(localHRItrLoopb.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Phoenix::XSysHugeRsrcIter hItr(phxHsioGrp1b,0x0800); !hItr.atEnd(); ++hItr) {
      reg.setResource(*hItr);
      reg.write(0x0800,hItr.getRsrcId().getUpdCount());
    }
  }

  //----------------------------------------------------------------
  while(localRRItrLoop4.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::RsrcItemIter rItr(phxHsioGrp4); !rItr.atEnd(); ++rItr) {
      reg.setResource(*rItr);
      reg.write(0x0800,rItr.getRsrcId().getUpdCount());
    }
  }
  while(localSRItrLoop4.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::SlotRsrcIter sItr(phxHsioGrp4); !sItr.atEnd(); ++sItr) {
      reg.setResource(*sItr);
      reg.write(0x0800,sItr.getRsrcId().getUpdCount());
    }
  }
  while(localBRItrLoop4.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::SegmentRsrcIter bItr(phxHsioGrp4); !bItr.atEnd(); ++bItr) {
      reg.setResource(*bItr);
      reg.write(0x0800,bItr.getRsrcId().getUpdCount());
    }
  }
  while(localIRItrLoop4.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::InstrItemRsrcIter iItr(phxHsioGrp4); !iItr.atEnd(); ++iItr) {
      reg.setResource(*iItr);
      reg.write(0x0800,iItr.getRsrcId().getUpdCount());
    }
  }
  while(localTRItrLoop4.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::InstrTypeRsrcIter tItr(phxHsioGrp4); !tItr.atEnd(); ++tItr) {
      reg.setResource(*tItr);
      reg.write(0x0800,tItr.getRsrcId().getUpdCount());
    }
  }
  while(localXRItrLoop4.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Core::SiteRsrcIter xItr(phxHsioGrp4); !xItr.atEnd(); ++xItr) {
      reg.setResource(*xItr);
      reg.write(0x0800,xItr.getRsrcId().getUpdCount());
    }
  }
  while(localHRItrLoop41.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Phoenix::XSysHugeRsrcIter hItr(phxHsioGrp4,0x0800); !hItr.atEnd(); ++hItr) {
      reg.setResource(*hItr);
      reg.write(0x0800,hItr.getRsrcId().getUpdCount());
    }
  }
  while(localHRItrLoop42.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Phoenix::XSysHugeRsrcIter hItr(phxHsioGrp4,0x1800); !hItr.atEnd(); ++hItr) {
      reg.setResource(*hItr);
      reg.write(0x0800,hItr.getRsrcId().getUpdCount());
    }
  }
  while(localHRItrLoop44.loop(regIterations)) {
    Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
    Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
    for(Phoenix::XSysHugeRsrcIter hItr(phxHsioGrp4,0x2800); !hItr.atEnd(); ++hItr) {
      reg.setResource(*hItr);
      reg.write(0x0800,hItr.getRsrcId().getUpdCount());
    }
  }
  //-----------------------------------------------

  std::cout<< segBus.getName(true) << std::endl;
  std::cout<< segRegWr      << std::endl;
  std::cout<< segRegRd      << std::endl;

  std::cout<< hugeBus.getName(true) << std::endl;
  std::cout<< dhugRegWr     << std::endl;
  std::cout<< dhugRegRd     << std::endl;
  std::cout<< ahug0RegWr    << std::endl;
  std::cout<< ahug0RegRd    << std::endl;
  std::cout<< ahug5RegWr    << std::endl;
  std::cout<< ahug5RegRd    << std::endl;

  std::cout<< phxHsioGrp1a << std::endl;
  std::cout<< dRsrc0RegWr   << std::endl;
  std::cout<< dRsrc0RegRd   << std::endl;
  std::cout<< dRsrc5RegWr   << std::endl;
  std::cout<< dRsrc5RegRd   << std::endl;
  std::cout<< xsysHugWrC0   << std::endl;
  std::cout<< xsysHugRdC0   << std::endl;
  std::cout<< xsysHugWrC5   << std::endl;
  std::cout<< xsysHugRdC5   << std::endl;

  std::cout<< phxHsioGrp4 << std::endl;
  std::cout<< xsysHugWrG1C0 << std::endl;
  std::cout<< xsysHugRdG1C0 << std::endl;
  std::cout<< xsysHugWrG1C5 << std::endl;
  std::cout<< xsysHugRdG1C5 << std::endl;
  std::cout<< phxHsioGrp16 << std::endl;
  std::cout<< xsysHugWrG2C0 << std::endl;
  std::cout<< xsysHugRdG2C0 << std::endl;
  std::cout<< xsysHugWrG2C5 << std::endl;
  std::cout<< xsysHugRdG2C5 << std::endl;
  std::cout<< phxHsioAll << std::endl;
  std::cout<< xsysHugWrGAC0 << std::endl;
  std::cout<< xsysHugRdGAC0 << std::endl;
  std::cout<< xsysHugWrGAC1 << std::endl;
  std::cout<< xsysHugRdGAC1 << std::endl;
  std::cout<< xsysHugWrGAC2 << std::endl;
  std::cout<< xsysHugRdGAC2 << std::endl;
  std::cout<< xsysHugWrGAC3 << std::endl;
  std::cout<< xsysHugRdGAC3 << std::endl;
  std::cout<< xsysHugWrGAC4 << std::endl;
  std::cout<< xsysHugRdGAC4 << std::endl;
  std::cout<< xsysHugWrGAC5 << std::endl;
  std::cout<< xsysHugRdGAC5 << std::endl;
  //-----------------------------------------------
  //-----------------------------------------------
  std::cout<<"----------------------------------------------"<<std::endl;
  std::cout<<phxHsioGrp1a << std::endl;
  std::cout<<phxHsioGrp1b   << std::endl;
  std::cout<<getTInfoLoop   << std::endl;
  std::cout<<getHWCLoop     << std::endl;
  std::cout<<setRsrcLoop    << std::endl;
  std::cout<<localRegLoop   << std::endl;
  std::cout<<"----------------------------------------------"<<std::endl;
  std::cout<<localSRInsaLoop << std::endl;
  std::cout<<localBRInsaLoop << std::endl;
  std::cout<<localXRInsaLoop << std::endl;
  std::cout<<localHRInsaLoop << std::endl;
  std::cout<<"----------------------------------------------"<<std::endl;
  std::cout<<localSRInsbLoop << std::endl;
  std::cout<<localBRInsbLoop << std::endl;
  std::cout<<localXRInsbLoop << std::endl;
  std::cout<<localHRInsbLoop << std::endl;
  std::cout<<"----------------------------------------------"<<std::endl;
  std::cout<<localRRUseLoop << std::endl;
  std::cout<<localSRUseLoop << std::endl;
  std::cout<<localBRUseLoop << std::endl;
  std::cout<<localIRUseLoop << std::endl;
  std::cout<<localTRUseLoop << std::endl;
  std::cout<<localXRUseLoop << std::endl;
  std::cout<<localHRUseLoop << std::endl;
  std::cout<<"----------------------------------------------"<<std::endl;
  std::cout<<localRRItrLoopa<< std::endl;
  std::cout<<localSRItrLoopa<< std::endl;
  std::cout<<localBRItrLoopa<< std::endl;
  std::cout<<localIRItrLoopa<< std::endl;
  std::cout<<localTRItrLoopa<< std::endl;
  std::cout<<localXRItrLoopa<< std::endl;
  std::cout<<localHRItrLoopa<< std::endl;
  std::cout<<"----------------------------------------------"<<std::endl;
  std::cout<<localRRItrLoopb<< std::endl;
  std::cout<<localSRItrLoopb<< std::endl;
  std::cout<<localBRItrLoopb<< std::endl;
  std::cout<<localIRItrLoopb<< std::endl;
  std::cout<<localTRItrLoopb<< std::endl;
  std::cout<<localXRItrLoopb<< std::endl;
  std::cout<<localHRItrLoopb<< std::endl;
  std::cout<<"----------------------------------------------"<<std::endl;
  std::cout<<localRRItrLoop4<< std::endl;
  std::cout<<localSRItrLoop4<< std::endl;
  std::cout<<localBRItrLoop4<< std::endl;
  std::cout<<localIRItrLoop4<< std::endl;
  std::cout<<localTRItrLoop4<< std::endl;
  std::cout<<localXRItrLoop4<< std::endl;
  std::cout<<localHRItrLoop41<< std::endl;
  std::cout<<localHRItrLoop42<< std::endl;
  std::cout<<localHRItrLoop44<< std::endl;
  std::cout<<"----------------------------------------------"<<std::endl;
  std::cout<<"---HsioGrp:"<<phxHsioGrp4<<std::endl;
  for(Phoenix::XSysHugeRsrcIter hItr(phxHsioGrp4,0x0800); !hItr.atEnd(); ++hItr)
    std::cout<<"    Fmt1: "<<hItr.getFirstResourceItem() <<"  "<<hItr.getRsrcId()<<std::endl;
  
  for(Phoenix::XSysHugeRsrcIter hItr(phxHsioGrp4,0x1800); !hItr.atEnd(); ++hItr)
    std::cout<<"    Fmt2: "<<hItr.getFirstResourceItem() <<"  "<<hItr.getRsrcId()<<std::endl;
  
  for(Phoenix::XSysHugeRsrcIter hItr(phxHsioGrp4,0x2800); !hItr.atEnd(); ++hItr)
    std::cout<<"    Fmt4: "<<hItr.getFirstResourceItem() <<"  "<<hItr.getRsrcId()<<std::endl;
  
  for(Phoenix::XSysHugeRsrcIter hItr(phxHsioGrp4,0x4800); !hItr.atEnd(); ++hItr)
    std::cout<<"    Fmt8: "<<hItr.getFirstResourceItem() <<"  "<<hItr.getRsrcId()<<std::endl;
  std::cout<<"----------------------------------------------"<<std::endl;
  //-----------------------------------------------
}
