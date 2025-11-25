//-----------------------------------------------------------------------------
// configMP1LIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "boost/lexical_cast.hpp"
#include "cap/area/CapArea.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/phx_mp1/MP1Globals.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "cosmlib/time/LoopTimer.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include <iomanip>

using namespace LTXC;

namespace {
  typedef std::vector<int> RsrcList;
  void ConstructUnNumberedResource(RsrcList const &baseRsrcs, int const rsrcOffset, int const numRsrc, Cosmos::BitMask &bitMask) {
    for (RsrcList::const_iterator btr(baseRsrcs.begin()), bEnd(baseRsrcs.end()); btr < bEnd; ++btr)
      for (int rsrcNum=0; rsrcNum < numRsrc; ++rsrcNum)
        bitMask += *btr + rsrcOffset + rsrcNum;
  }

  void ConstructNumberedResource(
    std::string const &rsrcBaseName,
    int                slotNum,
    int                baseRsrc,
    int                rsrcChn,
    Cosmos::BitMask   &bitMask,
    std::string       &name)
  {
    std::string suffix[12] = {"D0","D1","D2","D3","D4","D5","D6","D7","D8","D9","CP","CN"};

    int port = rsrcChn / 12;
    name = "Slot";
    name += boost::lexical_cast<std::string>(slotNum);                   	// Slot0
    name += ".";
    name += rsrcBaseName + "_" + boost::lexical_cast<std::string>(port); 	// Slot0.DP_0
    name += "_" + suffix[rsrcChn % 12];                                  	// Slot0.DP_0_D0
#if 0
    std::cout << "constructing resource name = " << name << std::endl;
#endif

    bitMask = 0;
    bitMask += (baseRsrc + rsrcChn);
  }
}

TEST(configMP1sDisplay)
{
  std::cout << "Running MP1 Instruments Display test...\n\n";

  Core::Resource instrRsrcs("_PHX_MP1"); // Look for all related instrument resources, including SlotID.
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

  std::cout<<"MP1: "<<sortList.size()<<" related resources: "<<instrRsrcs
           <<std::setfill(' ')<<std::endl;
  for(SortedIds::const_iterator itr(sortList.begin()), etr(sortList.end()); itr != etr; ++itr) 
    std::cout<<"    "<<std::left<<std::setw(len)<<itr->first<<std::right<<" == "<<*itr->second<<std::endl;

  std::cout<< "\nDisplay======================================================" << std::endl;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource allRsrcs("AllSystemResources");

  Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Normal);
  Core::TesterBusIf().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  Core::TesterBus::InstrumentTable::getInstrumentTable().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  std::cout << " SlotMask=" << Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()
            << "\n\n\nIters======================================================\n"
            << " Iter by Type:" << std::endl;
  for (Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    Core::InstrumentTypeInfo const &tInfo(rItr.getInstrTypeInfo());
    std::cout << "  IType:  " << tInfo.getTypeName() << "\n   Rsrc=" << tInfo.getInstrRsrcId() << std::endl;
  }

  std::cout << "\n Iter by Item:" << std::endl;
  for (Core::InstrItemRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
    std::cout << "  Item:  " << iInfo << "\n   Rsrc=" << iInfo.getRsrcId() << std::endl;
  }

  std::cout << "\n Iter by Slot:" << std::endl;
  for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
    std::cout<<"  Slot: " << rItr.getSlotId() << " " << iInfo << std::endl;
  }

  std::cout << "\n Iter by SegBus:" << std::endl;
  for (Core::SegmentRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    std::cout<<"  SegBus: " << rItr.getRegisterBus().getName() << " " << *rItr << std::endl;
  }

  std::cout << "\n******* Instrument displayConfig:" << std::endl;
  for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    Core::HWContext::ResourcePusher push(hwc, *rItr);
    Core::Instrument const &inst(rItr.getInstrument());
    std::cout << "\n  Slot: " << rItr.getSlotId() << " " << inst << std::endl;
    inst.displayConfig(hwc, std::cout, static_cast<Core::ConfigDisplay::Flags>(0xffff), "  ");
  }

  std::cout << "\n******* RegBus by type display:" << std::endl;
  for (Core::InstrTypeRsrcIter rItr(instrRsrcs); !rItr.atEnd(); ++rItr) {
    Core::InstrumentTypeInfo const &tInfo(rItr.getInstrTypeInfo());
    Core::Instrument const &inst(Core::SlotRsrcIter(*rItr).getInstrument());
    Core::InstrumentBusSM::RegBusTable const &rbTbl(inst.getBus().getRegBuses());
    std::cout << "\n  IType:  " << tInfo.getFactoryName()
              << ", num RegBus's= " << rbTbl.size() << std::endl;
    for (unsigned int i(0); i<rbTbl.size(); ++i) {
      std::cout<<"  RegBus:"<<rbTbl[i]->getName(false)
               <<" Rsrcs="<<rbTbl[i]->getRsrcId().getName()
               <<std::endl;
      Phoenix::CpiRegMirror *simBus(dynamic_cast<Phoenix::CpiRegMirror*>(rbTbl[i]));
      if (simBus) simBus->displaySimTable(std::cout);
      else rbTbl[i]->getRegisterTable().displayTable(std::cout, true, "    ");
    }
  }

  std::cout << "\n******* Event Capability display:" << std::endl;
  Cosmos::CapArea::rootArea("")->setS("TesterBus.Event.Capability.Display", ""); // rootArea("") to force get current local cap worker
}

TEST(configMP1s)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running MP1 Instruments test..." << std::endl;

  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all MP1 Instruments
  std::string const parentName ("LTXC");
  std::string const instName   (UTL_PHX_BOARD_NAME_MP1);
  std::string const instIdName (UTL_PHX_BOARD_NAME_MP1);
  std::string const partName   (UTL_PHX_BOARD_NAME_MP1);
  std::string const factoryName("LTXC_PHX_MP1");
  std::string const fullName   ("LTXC_PHX_MP1");
  std::string const calName    ("CalData");
  // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
  int const instRsrcSize(MAX_RESOURCES_PER_BOARD_MP1); // account for Seg4 rsrc
  int const calStorageSize = 6225920;
  int const histStorageSpace = 2097152;
  bool const hwAccessOk = false;
  std::string const stateString("Configured");

  // Slot specific values
  int const numInstrs = 3;
  struct SlotValues {
    int slot;
    std::string slotStr;
    std::string indexName;
    std::string pathName;
    std::string partNum;
    std::string fullRev; // derived from (version.revision)
    std::string variation; // equivalent to FlashHeader.version
    std::string revision; // equivalent to FlashHeader.revision
    std::string serialNum; // Optional field in user_config
    // comment, uniqueId not tested.
  } slotVals[numInstrs] = {
    {  3, "Slot3",  "IMA0_Slot3",  "PHX_MP1:IMA0_Slot3",  "979-1469", "01.AB", "01", "AB", "123456" },
    { 33, "Slot33", "IMA1_Slot1",  "PHX_MP1:IMA1_Slot1",  "979-1469", "33.CD", "33", "CD", "7890" },
    { 51, "Slot51", "IMA1_Slot19", "PHX_MP1:IMA1_Slot19", "979-1469", "51.EF", "51", "EF", "0" }};

  // Test all MP1 Instruments
  Core::Resource AllMP1Rsrc("MP1", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_CHANNELS_PER_BOARD_MP1/*instRsrcSize*/ * numInstrs, AllMP1Rsrc.getArraySize());

  // Test the individual MP1 Instruments
  for (int idx = 0; idx < numInstrs; ++idx) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[idx].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getArraySize());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
    Core::HWContext::ResourcePusher stuffRsrc(hwc, *rItr); // unused
    CHECK_EQUAL(slotVals[idx].slot, rItr.getSlotId());

    Core::Instrument &inst(rItr.getInstrument());
    Core::IdEeprom const &idEeprom(inst.getIdEeprom()); // unused
    //Core::ResourceItem const &resourceItem(inst.getResourceItem(pogoId)); // FIXME Instrument::insertPogoMap has not been called

    // Check values common to all instruments
    CHECK_EQUAL(instName,     inst.getName());
    CHECK_EQUAL(factoryName,  inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    //CHECK_EQUAL(pogoId,       inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    // Testing information from InstrumentInfo
    Core::InstrumentInfo const &instrInfo(inst.getInstrInfo());
    int const instBaseRsrc(inst.getBaseRsrc());
    Core::InstrumentTypeInfo const &typeInfo(instrInfo.getTypeInfo()); // unused
    Core::ResourceId const &rsrcIdInfo(instrInfo.getRsrcId()); // unused
    CHECK_EQUAL(fullName,                instrInfo.getName());
    if (instrTypeId == -1)
      instrTypeId = instrInfo.getInstrTypeId();
    else
      CHECK_EQUAL(instrTypeId,           instrInfo.getInstrTypeId());
    CHECK_EQUAL(instBaseRsrc,            instrInfo.getBaseRsrc());
    CHECK_EQUAL(slotVals[idx].indexName, instrInfo.getIndexName());
    CHECK_EQUAL(slotVals[idx].pathName,  instrInfo.getPathName());
    CHECK_EQUAL(slotVals[idx].slot,      instrInfo.getSlotId());
    CHECK_EQUAL(slotVals[idx].fullRev,   instrInfo.getVRev());
    //CHECK_EQUAL(slotVals[idx].uniqueId,  instrInfo.getUniqueId());

    // Testing information from InstrumentId
    Core::InstrumentId const &instrumentId(instrInfo.getId());
    CHECK_EQUAL(parentName,                instrumentId.parentName());
    CHECK_EQUAL(instIdName,                instrumentId.getName());
    CHECK_EQUAL(fullName,                  instrumentId.getFullName());
    CHECK_EQUAL(partName,                  instrumentId.partName());
    CHECK_EQUAL(slotVals[idx].partNum,     instrumentId.partNum());
    CHECK_EQUAL(slotVals[idx].variation,   instrumentId.variationId());
    CHECK_EQUAL(slotVals[idx].revision,    instrumentId.revisionId());
    CHECK_EQUAL(slotVals[idx].serialNum,   instrumentId.serialNum());
    //CHECK_EQUAL(slotVals[idx].comment,     instrumentId.comment());

    // Testing information from Eeprom
    Core::Eeprom const &calStorage(inst.getCalStorage());
    CHECK_EQUAL(calStorageSize, calStorage.getSize());
    CHECK_EQUAL(calName,        calStorage.getName());

    // Testing information from InstrumentHistory
    // No test for IdEeprom, other than it exists.
    // It only contains 1 method Id extraction which must work for instrument existence on the system.
    Core::InstrumentHistory &instrHist(inst.getInstrHistory());
    unsigned int histSpace;
    instrHist.remainingSpace(hwc, &histSpace);
    CHECK_EQUAL(histStorageSpace, histSpace);

    Core::InstrumentHistory::HistoryList const &histList(instrHist.getHistory(hwc));
    CHECK_EQUAL(0, histList.size()); // TODO should not check against size 0

    // Testing information from InstrumentBusSM
    Core::InstrumentBusSM const &bus(inst.getBus());
    CHECK_EQUAL(true, bus.isAlive(hwc));
    // Test registerBus entries.
    char const *const regBusNames[] = { "Seg0", "Seg1", "Seg2", "CpiCfgBus", 0 };
    int jdx(0);
    for (char const *const *nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++jdx) 
      if (jdx < bus.getRegBuses().size())
        CHECK_EQUAL(*nptr, bus.getRegBuses()[jdx]->getName(false));
    CHECK_EQUAL(jdx, bus.getRegBuses().size());

    // Testing information from all InstrumentModules
    int const numModules = 1;
    struct ModuleValues {
      std::string name; // module name
      int baserRsrc; // module base resource
    } moduleVals[] =
      {{"MP1", instBaseRsrc}};
    for (int mdx = 0; mdx < numModules; ++mdx) {
      Core::InstrumentModule &module(inst.getModule(moduleVals[mdx].name));
//std::cout << "  Module " << module << std::endl;
      Core::ResourceId const &rscIdMod(module.getRsrcId());
      Cosmos::BitMask const &rsrcList(module.getRsrcList());
      CHECK_EQUAL(true, module.validId(hwc));
      CHECK_EQUAL(true, module.isAlive(hwc));
      CHECK_EQUAL(moduleVals[mdx].baserRsrc, module.getBaseRsrc());
      CHECK_EQUAL(moduleVals[mdx].name, module.getName());
    }

    // Testing information from all Fpgas
    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
    char const *expFpgas[] = { "CPIn", "MPAT", "XPAT","CPLD1","CPLD2","CPLD3","CPLD4", 0 };
    inst.gatherFpgas(hwc, fpgas, "*");
    for (char const **nptr(&expFpgas[0]); *nptr != 0; ++nptr) {
      Core::Fpga *fpga(0);
      for (Core::FpgaList::iterator itr(fpgas.begin()), iEnd(fpgas.end()); itr != iEnd; ++itr)
        if ((*itr)->getName() == *nptr) {
          fpga = *itr;
          fpgas.erase(itr); // Eliminate from list so we can check for duplicates.
          break;
        }
      if (!fpga)
        CHECK_EQUAL(*nptr, "FPGA NOT FOUND"); // Test that will always fail.
      else {
        Core::JTagDevice const *jDev = fpga->jTagDevice();
        if (jDev) {
          CHECK_EQUAL(true, jDev->isValid());	// Always true in sim if valid object.
          CHECK_EQUAL(true, jDev->isProgrammed());
        }
        else
          CHECK_EQUAL(*nptr, "Has No JTagDevice for Programming");  // Test that will always fail.
      }
    }
    CHECK_EQUAL(0, fpgas.size()); // Verify we have detected all expected FPGA's.

    ++rItr;
    CHECK(rItr.atEnd());
  }
}

TEST(configMP1UnNumberedResources)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running MP1 Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  RsrcList baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get MP1 base resource values
  Core::Resource MP1_Rsrc(UTL_PHX_HWTYPE_MP1, &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(MP1_Rsrc); !rItr.atEnd(); ++rItr)
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());

  // 84 MP1 Channels
  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_MP1;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, MP1_Rsrc.constructMask());
}

TEST(configMP1NumberedResources)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running MP1 Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
  std::string instrName("PHX_MP1");
  std::string name;
  Cosmos::BitMask bitMask;
  typedef std::map<int,int> SlotRsrcMap;
  SlotRsrcMap slotRsrcMap;

  // Get MP1 base resource values
  Core::Resource slot3Rsrc("Slot3", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot3Rsrc.getInstrument().getName());
  slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot33Rsrc("Slot33", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot33Rsrc.getInstrument().getName());
  slotRsrcMap[33] = slot33Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot51Rsrc("Slot51", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot51Rsrc.getInstrument().getName());
  slotRsrcMap[51] = slot51Rsrc.getInstrument().getBaseRsrc();

  // 84 MP1 Channels per slot
  std::string rsrcBaseName("DP");
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_MP1;

  for (SlotRsrcMap::iterator str(slotRsrcMap.begin()), sEnd(slotRsrcMap.end()); str != sEnd; ++str) {
    int slotNum = str->first;
    int baseRsrc = str->second;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      ConstructNumberedResource(rsrcBaseName, slotNum, baseRsrc, rsrcChn, bitMask, name);
      Core::Resource rsrc(name, &rsrcValid);
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}

TEST(configMP1CustomResources)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;

    const char *suffix[12] =         {"D0","D1","D2","D3","D4","D5","D6","D7","D8","D9","CP","CN"};
    const char *partnerSuffix[12] = {"D1",  "D0",  "D3",  "D2",  "D5",  "D4",  "D7",  "D6",  "D9","D8","CN","CP"};
    const char *primaryPin[12] = {"true", "false", "true", "false", "true", "false", "true", "false", "true", "false", "true", "false"  };

    std::cout << "Running MP Custom Resources test..." << std::endl;

    int slots[] = { 3, 33, 51 };
    int numSlots = sizeof(slots)/sizeof(int);
    std::string primaryPinToken("pinIsPrimary");
    std::string partnerPinToken("partnerPin");

    for (int slot = 0; slot < numSlots; ++slot) {
        Core::Instrument *inst(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slots[slot]));
        const LTXC::Core::ResourceItemList &resourceItems = inst->getResourceItemList();
        for (LTXC::Core::ResourceItemList::const_iterator resourceItemIter = resourceItems.begin(); resourceItemIter != resourceItems.end(); resourceItemIter++)
        { 
            int idx =  (*resourceItemIter)->getRsrcNum() - inst->getBaseRsrc();
            int portNum = idx / MAX_CHANNELS_PER_PORT_MP1;
            int portPin = idx % MAX_CHANNELS_PER_PORT_MP1;
            if (idx >= 0 && idx < (7*MAX_CHANNELS_PER_PORT_MP1) && strlen(primaryPin[portPin]) > 0)
            {
                std::string partnerPinValue (Phoenix::PHXResourceHelper::getSlotChannelSyntax(portNum, slots[slot], UTL_PHX_CHDESIG_DP, partnerSuffix[portPin]));
                std::string primaryPinValue(primaryPin[portPin]);
                CHECK ((*resourceItemIter)->testAttribute(primaryPinToken, primaryPinValue));
                CHECK ((*resourceItemIter)->testAttribute(partnerPinToken, partnerPinValue));
            }
        }
    }
}

TEST(checkRuntimeTagSpeed)
{
    Core::Resource instrRsrcs("PHX_MP1"); // Look for all related instrument resources, including SlotID.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    std::cout << "Running MP register Tag round-trip timing measurement..." << std::endl;

    int loopSize(10);

    std::map<int,Cosmos::LoopTimer> segLoopTimers;

    hwc.usDelay() |= 1000;
    hwc.usDelay().wait(); // Wait for prior IO before starting test.

    for(Core::SegmentRsrcIter segItr(instrRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        Cosmos::LoopTimer &segTimer(segLoopTimers[segItr.getIterId()]);
        segTimer = segItr.getRegisterBus().getName();
        while(segTimer.loopTag(loopSize)) reg.waitForTag(reg.getTag(0));
    }

    for(Core::SegmentRsrcIter segItr(instrRsrcs); !segItr.atEnd(); ++segItr) {
        Cosmos::LoopTimer &segTimer(segLoopTimers[segItr.getIterId()]);
        std::cout<<"  Segment TagTime: "<<segTimer<<std::endl;
    }
}

TEST(rsrcMask)
{
  using namespace std;
  using namespace LTXC::PHX_MP1::SEG1::CPIN;
  using namespace LTXC::PHX_MP1::SEG1::PAT;

  cout << "Testing resource mask" << endl;

  // Test for proper operation of reg.setResource and the RSRC_MSK register
  // in the FPGA.
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  if (hwc.isSimMode())
      return;

  Core::Resource rsrc("MP1");
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    // Define 3 expect masks corresponding to the 3 RSRC_MSK register
    // instances.
    unsigned int msk0 = 0;
    unsigned int msk1 = 0;
    unsigned int msk2 = 0;
    for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
      Core::Resource r(*rItr);
      int chan = r.getInstrRelativeId();
      // Calculate the expect mask(s).
      if (chan < 31) {
        msk0 = (1 << chan) | (1 << (chan+1));
        msk1 = 0;
        msk2 = 0;
      }
      else if (chan < 63) {
        msk1 = (1 << chan) | (1 << (chan+1));
        msk0 = 0;
        msk2 = 0;
      }
      else {
        msk2 = (1 << chan) | (1 << (chan+1));
        msk0 = 0;
        msk1 = 0;
      }

      // Add two resources to r.  Then set the resource mask.
      ++rItr;
      r += (*rItr);
      reg.setResource(r);

      // Read back the resource mask (all 84 bits worth), and make sure the
      // proper 2 bits are set in each case.  The addr ptr should
      // auto-increment on each read.
      reg.write(RSRC_MSK_P, (RSRC_MSK_P_ADR_WE | 0) );
      unsigned data0 = reg.read(RSRC_MSK);
      unsigned data1 = reg.read(RSRC_MSK);
      unsigned data2 = reg.read(RSRC_MSK);
      CHECK_EQUAL(msk0, data0);
      CHECK_EQUAL(msk1, data1);
      CHECK_EQUAL(msk2, data2);
      // Check the MPAT_RSRC_MSK also.  It should be the same as RSRC_MSK.
      reg.write(MPAT_RSRC_MSK_P, (MPAT_RSRC_MSK_P_ADR_WE | 0) );
      data0 = reg.read(MPAT_RSRC_MSK);
      data1 = reg.read(MPAT_RSRC_MSK);
      data2 = reg.read(MPAT_RSRC_MSK);
      CHECK_EQUAL(msk0, data0);
      CHECK_EQUAL(msk1, data1);
      CHECK_EQUAL(msk2, data2);

    }
    // One slot is sufficient for this test.
    break;
  }

  // Test a different pattern of non-adjacent resource assignments.
	// This subtest is designed to test for a bug that was recently fixed
	// in /vobs/idrivers/config/phx_mp1/MP1BusSM.cpp@@/main/UTL_integration/bwhite_U1709_UPD_170356/1.
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    // Define 3 expect masks corresponding to the 3 RSRC_MSK register
    // instances.
    unsigned int msk0 = 0x1;
    unsigned int msk1 = 0x1;
    unsigned int msk2 = 0x1;
    Core::Resource r("NullResourceItem");
    for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
      int chan = rItr.getInstrRelativeId();
      if ((chan % 32) == 0) {
        // Add each channel (modulo 32) to r.  Then set the resource mask.
        r += (*rItr);
        reg.setResource(r);
      }
    }

    // Read back the resource mask (all 84 bits worth), and make sure the
    // proper 2 bits are set in each case.  The addr ptr should
    // auto-increment on each read.
    reg.write(RSRC_MSK_P, (RSRC_MSK_P_ADR_WE | 0) );
    unsigned data0 = reg.read(RSRC_MSK);
    unsigned data1 = reg.read(RSRC_MSK);
    unsigned data2 = reg.read(RSRC_MSK);
    CHECK_EQUAL(msk0, data0);
    CHECK_EQUAL(msk1, data1);
    CHECK_EQUAL(msk2, data2);
    // Check the MPAT_RSRC_MSK also.  It should be the same as RSRC_MSK.
    reg.write(MPAT_RSRC_MSK_P, (MPAT_RSRC_MSK_P_ADR_WE | 0) );
    data0 = reg.read(MPAT_RSRC_MSK);
    data1 = reg.read(MPAT_RSRC_MSK);
    data2 = reg.read(MPAT_RSRC_MSK);
    CHECK_EQUAL(msk0, data0);
    CHECK_EQUAL(msk1, data1);
    CHECK_EQUAL(msk2, data2);

    // One slot is sufficient for this test.
    break;
  }

}
