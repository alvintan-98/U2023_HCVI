//-----------------------------------------------------------------------------
// configPD1LIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "boost/lexical_cast.hpp"
#include "cap/area/CapArea.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/phx_pd1/PD1Globals.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "cosmlib/time/LoopTimer.h"
#include <iomanip>

using namespace LTXC;

namespace {
  typedef std::vector<int> RsrcList;
  void ConstructUnNumberedResource(RsrcList const &baseRsrcs, int const rsrcOffset, int const numRsrc, Cosmos::BitMask &bitMask) {
    for (RsrcList::const_iterator btr(baseRsrcs.begin()), bEnd(baseRsrcs.end()); btr < bEnd; ++btr)
      for (int rsrcNum=0; rsrcNum < numRsrc; ++rsrcNum)
        bitMask += *btr + rsrcOffset + rsrcNum;
  }

  void ConstructNumberedResource(std::string const &rsrcBaseName, int slotNum, int baseRsrc, int rsrcChn, Cosmos::BitMask &bitMask, std::string &name) {
    bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcChn);
    name = Phoenix::PHXResourceHelper::getSlotChannelSyntax(rsrcChn + 1, slotNum, rsrcBaseName);
  }
}

TEST(configPD1PD2Display)
{
  std::cout << "Running PD1 & PD2 Instruments Display test...\n\n";

  Core::Resource instrRsrcs("_PHX_PD1x"); // Look for all related PD1 instrument resources, including SlotID.
  instrRsrcs += Core::Resource("_PHX_PD2x"); // Look for all related PD2 instrument resources, including SlotID.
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

  std::cout<<"PD1 & PD2: "<<sortList.size()<<" related resources: "<<instrRsrcs
           <<std::setfill(' ')<<std::endl;
  for(SortedIds::const_iterator itr(sortList.begin()), etr(sortList.end()); itr != etr; ++itr) 
    std::cout<<"    "<<std::left<<std::setw(len)<<itr->first<<std::right<<" == "<<*itr->second<<std::endl;

  std::cout<< "\nDisplay======================================================" << std::endl;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource allRsrcs("AllSystemResources");

  Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Extra);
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

TEST(configPD1s)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running PD1 Instruments test..." << std::endl;

  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all PD1 Instruments
  std::string const parentName ("LTXC");
  std::string const instName   (UTL_PHX_BOARD_NAME_PD1);
  std::string const instIdName (UTL_PHX_BOARD_NAME_PD1);
  std::string const partName   (UTL_PHX_BOARD_NAME_PD1);
  std::string const factoryName("LTXC_PHX_PD1x");
  std::string const fullName   ("LTXC_PHX_PD1x");
  std::string const calName    ("CalData");
  // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
  int const instRsrcSize(MAX_VI_CHANNELS_PER_BOARD_PD1);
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
    {  3, "Slot3",  "IMA0_Slot3",  "PHX_PD1x:IMA0_Slot3",  "979-1633", "01.AB", "01", "AB", "123456" },
    {  4, "Slot4",  "IMA0_Slot4",  "PHX_PD1x:IMA0_Slot4",  "979-1633", "33.CD", "33", "CD", "7890" },
    { 33, "Slot33", "IMA1_Slot1",  "PHX_PD1x:IMA1_Slot1",  "979-1633", "51.EF", "51", "EF", "0" }};

  // Test all PD1 Instruments
  Core::Resource AllPD1Rsrc("PD1", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(instRsrcSize * numInstrs, AllPD1Rsrc.getArraySize());

  // Test the individual PD1 Instruments
  for (int idx = 0; idx < numInstrs; ++idx) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[idx].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_PD1, rsrc.getArraySize());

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
    CHECK_EQUAL(352, inst.getResourceSpaceSize());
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
      {{"PD1", instBaseRsrc}};
    for (int mdx = 0; mdx < numModules; ++mdx) {
      Core::InstrumentModule &module(inst.getModule(moduleVals[mdx].name));
//std::cout << "  Module " << module << std::endl;
      Core::ResourceId const &rscIdMod(module.getRsrcId());
      Cosmos::BitMask const &rsrcList(module.getRsrcList());
      CHECK_EQUAL(false, module.validId(hwc));
      CHECK_EQUAL(true, module.isAlive(hwc));
      CHECK_EQUAL(moduleVals[mdx].baserRsrc, module.getBaseRsrc());
      CHECK_EQUAL(moduleVals[mdx].name, module.getName());
    }

    // Testing information from all Fpgas
    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
    char const *expFpgas[] = { "CPIn", "PDig", 0 };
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

TEST(configPD2s)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running PD2 Instruments test..." << std::endl;

  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all PD2 Instruments
  std::string const parentName ("LTXC");
  std::string const instName   (UTL_PHX_BOARD_NAME_PD2);
  std::string const instIdName (UTL_PHX_BOARD_NAME_PD2);
  std::string const partName   (UTL_PHX_BOARD_NAME_PD2);
  std::string const factoryName("LTXC_PHX_PD2x");
  std::string const fullName   ("LTXC_PHX_PD2x");
  std::string const calName    ("CalData");
  // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
  int const instRsrcSize(MAX_VI_CHANNELS_PER_BOARD_PD1);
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
    {  5, "Slot5",  "IMA0_Slot5",  "PHX_PD2x:IMA0_Slot5",  "979-1654", "01.AB", "01", "AB", "123456" },
    {  6, "Slot6",  "IMA0_Slot6",  "PHX_PD2x:IMA0_Slot6",  "979-1654", "33.CD", "33", "CD", "7890" },
    { 34, "Slot34", "IMA1_Slot2",  "PHX_PD2x:IMA1_Slot2",  "979-1654", "51.EF", "51", "EF", "0" }};

  // Test all PD2 Instruments
  Core::Resource AllPD2Rsrc("PD2", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(instRsrcSize * numInstrs, AllPD2Rsrc.getArraySize());

  // Test the individual PD2 Instruments
  for (int idx = 0; idx < numInstrs; ++idx) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[idx].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_PD1, rsrc.getArraySize());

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
    CHECK_EQUAL(352, inst.getResourceSpaceSize());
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
      {{"PD2", instBaseRsrc}};
    for (int mdx = 0; mdx < numModules; ++mdx) {
      Core::InstrumentModule &module(inst.getModule(moduleVals[mdx].name));
//std::cout << "  Module " << module << std::endl;
      Core::ResourceId const &rscIdMod(module.getRsrcId());
      Cosmos::BitMask const &rsrcList(module.getRsrcList());
      CHECK_EQUAL(false, module.validId(hwc));
      CHECK_EQUAL(true, module.isAlive(hwc));
      CHECK_EQUAL(moduleVals[mdx].baserRsrc, module.getBaseRsrc());
      CHECK_EQUAL(moduleVals[mdx].name, module.getName());
    }

    // Testing information from all Fpgas
    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
    char const *expFpgas[] = { "CPIn", "PDig", 0 };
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

TEST(configPD1UnNumberedResources)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running PD1 Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  RsrcList baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get PD1 base resource values
  Core::Resource PD1_Rsrc(UTL_PHX_HWTYPE_PD1, &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(PD1_Rsrc); !rItr.atEnd(); ++rItr)
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());

  // 322 PD1 resources
  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_VI_CHANNELS_PER_BOARD_PD1;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, PD1_Rsrc.constructMask());
}

TEST(configPD2UnNumberedResources)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running PD2 Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  RsrcList baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get PD2 base resource values
  Core::Resource PD2_Rsrc(UTL_PHX_HWTYPE_PD2, &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(PD2_Rsrc); !rItr.atEnd(); ++rItr)
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());

  // 322 PD2 resources
  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_VI_CHANNELS_PER_BOARD_PD1;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, PD2_Rsrc.constructMask());
}

TEST(configPD1NumberedResources)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running PD1 Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int maxChannelsPerBoard;
  std::string instrName("PHX_PD1x");
  std::string name;
  Cosmos::BitMask bitMask;
  typedef std::map<int,int> SlotRsrcMap;
  SlotRsrcMap slotRsrcMap;

  // Get PD1 base resource values
  Core::Resource slot3Rsrc("Slot3", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot3Rsrc.getInstrument().getName());
  slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot4Rsrc("Slot4", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot4Rsrc.getInstrument().getName());
  slotRsrcMap[4] = slot4Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot33Rsrc("Slot33", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot33Rsrc.getInstrument().getName());
  slotRsrcMap[33] = slot33Rsrc.getInstrument().getBaseRsrc();

  // 320 PD1 VI Channels per slot
  std::string rsrcBaseName("VI");
  maxChannelsPerBoard = MAX_VI_CHANNELS_PER_BOARD_PD1;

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

TEST(configPD2NumberedResources)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running PD2 Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int maxChannelsPerBoard;
  std::string instrName("PHX_PD2x");
  std::string name;
  Cosmos::BitMask bitMask;
  typedef std::map<int,int> SlotRsrcMap;
  SlotRsrcMap slotRsrcMap;

  // Get PD2 base resource values
  Core::Resource slot5Rsrc("Slot5", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot5Rsrc.getInstrument().getName());
  slotRsrcMap[5] = slot5Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot6Rsrc("Slot6", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot6Rsrc.getInstrument().getName());
  slotRsrcMap[6] = slot6Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot34Rsrc("Slot34", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot34Rsrc.getInstrument().getName());
  slotRsrcMap[34] = slot34Rsrc.getInstrument().getBaseRsrc();

  // 320 PD2 VI Channels per slot
  std::string rsrcBaseName("VI");
  maxChannelsPerBoard = MAX_VI_CHANNELS_PER_BOARD_PD1;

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

TEST(checkPD1RuntimeTagSpeed)
{
    Core::Resource instrRsrcs("PHX_PD1"); // Look for all related instrument resources, including SlotID.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    std::cout << "Running PD1 register Tag round-trip timing measurement..." << std::endl;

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

TEST(checkPD2RuntimeTagSpeed)
{
    Core::Resource instrRsrcs("PHX_PD2"); // Look for all related instrument resources, including SlotID.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    std::cout << "Running PD2 register Tag round-trip timing measurement..." << std::endl;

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

