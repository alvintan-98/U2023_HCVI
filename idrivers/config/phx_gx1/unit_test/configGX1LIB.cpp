//-----------------------------------------------------------------------------
// configGX1LIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "boost/lexical_cast.hpp"
#include "cap/area/CapArea.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/phx_gx1/GX1Globals.h"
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
using namespace PHX_GX1;

namespace {
  typedef std::vector<int> RsrcList;
  void ConstructUnNumberedResource(RsrcList const &baseRsrcs, int const rsrcOffset, int const numRsrc, Cosmos::BitMask &bitMask) {
    for (RsrcList::const_iterator btr(baseRsrcs.begin()), bEnd(baseRsrcs.end()); btr < bEnd; ++btr)
      for (int rsrcNum=0; rsrcNum < numRsrc; ++rsrcNum)
        bitMask += *btr + rsrcOffset + rsrcNum;
  }

  void ConstructNumberedResource(std::string const &rsrcBaseName, int const slotNum,
                                 int const baseRsrc, int const rsrcOffset, int const rsrcChn,
                                 int const maxChannelsPerBoard, Cosmos::BitMask &bitMask, std::string &name) {
    bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcOffset + rsrcChn);
	name = Phoenix::PHXResourceHelper::getSlotChannelSyntax( rsrcChn, slotNum, rsrcBaseName);
  }
}

TEST(configGXDisplay)
{
  std::cout << "Running GX Instruments Display test...\n\n";

  Core::Resource instrRsrcs("_PHX_GX1");		 // Look for all related GX1     instrument resources, including SlotID.
  instrRsrcs += Core::Resource("_PHX_GX1_256");		 // Look for all related GX1_256 instrument resources, including SlotID.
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

  std::cout<<"GX: "<<sortList.size()<<" related resources: "<<instrRsrcs
           <<std::setfill(' ')<<std::endl;
  for(SortedIds::const_iterator itr(sortList.begin()), etr(sortList.end()); itr != etr; ++itr) 
    std::cout<<"    "<<std::left<<std::setw(len)<<itr->first<<std::right<<" == "<<*itr->second<<std::endl;

  std::cout<< "\nDisplay======================================================" << std::endl;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource allRsrcs("AllSystemResources");

  CHECK_EQUAL(Core::TesterBusIf().getSystemConfiguratorName(), "PHX");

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

TEST(configGX1)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running GX1 Instruments test..." << std::endl;

  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all GX1 Instruments
  std::string const parentName ("LTXC");
  std::string const instName   (UTL_PHX_BOARD_NAME_GX1);
  std::string const instIdName (UTL_PHX_BOARD_NAME_GX1);
  std::string const partName   (UTL_PHX_BOARD_NAME_GX1);
  std::string const factoryName("LTXC_PHX_GX1");
  std::string const fullName   ("LTXC_PHX_GX1");
  std::string const calName    ("CalData");
  // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
  int const instRsrcSize(MAX_RESOURCES_PER_BOARD);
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
    std::string fullRev;   // derived from (version.revision)
    std::string variation; // equivalent to FlashHeader.version
    std::string revision;  // equivalent to FlashHeader.revision
    std::string serialNum; // Optional field in user_config
    // comment, uniqueId not tested.
  } slotVals[numInstrs] = {
    {  3, "Slot3",  "IMA0_Slot3",  "PHX_GX1:IMA0_Slot3",  "979-1597", "03.AA", "03", "AA", "88880003" },
    { 33, "Slot33", "IMA1_Slot1",  "PHX_GX1:IMA1_Slot1",  "979-1597", "04.BB", "04", "BB", "88880033" },
    { 51, "Slot51", "IMA1_Slot19", "PHX_GX1:IMA1_Slot19", "979-1597", "05.CC", "05", "CC", "88880051" }};

  // Test all GX1 Instruments
  Core::Resource AllGX1Rsrc("GX1", &rsrcValid);
  const char *name = "GX1";
  std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
  CHECK(rsrcValid);
  std::cout << "Checking(name=" << name << ",size=" << AllGX1Rsrc.getArraySize() << ")" << std::endl;
  CHECK_EQUAL(instRsrcSize * numInstrs, AllGX1Rsrc.getArraySize());

  // Test the individual GX1 Instruments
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
    // Note the parameter order for CHECK_EQUAL() are (expected, actual)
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
    char const *const regBusNames[] = { "Seg0", "Seg1", "Seg2", "Seg3", "Seg4", "CpiCfgBus", 0 };
    int jdx(0);
    for (char const *const *nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++jdx) {
      if (jdx < bus.getRegBuses().size()) {
        CHECK_EQUAL(std::string(*nptr), bus.getRegBuses()[jdx]->getName(false));
      }
    }
    CHECK_EQUAL(jdx, bus.getRegBuses().size());

    // Testing information from all InstrumentModules
#if 1
    int const numModules = 3; // TODO: should be 4?
#else
  // Temporary workaround for SPR 147659
  // Spearlet only has 2 sections
    int const numModules = 2; // TODO: should be 4?
#endif /* 0 */

    struct ModuleValues {
      std::string name; // module name
      int baserRsrc; // module base resource
    } moduleVals[/*numModules*/] =
        {{"STGSeg1", instBaseRsrc},
         {"STGSeg2", instBaseRsrc + 64},
         {"STGSeg3", instBaseRsrc + 64 + 64}};

    for (int mdx = 0; mdx < numModules; ++mdx) {
      Core::InstrumentModule &module(inst.getModule(moduleVals[mdx].name));
      Core::ResourceId const &rscIdMod(module.getRsrcId());
      Cosmos::BitMask const &rsrcList(module.getRsrcList());
      CHECK_EQUAL(true, module.validId(hwc));
      CHECK_EQUAL(true, module.isAlive(hwc));
      CHECK_EQUAL(moduleVals[mdx].baserRsrc, module.getBaseRsrc());
      CHECK_EQUAL(moduleVals[mdx].name, module.getName());
    }

    // Testing information from all Fpgas
    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
#if 1
    char const *expFpgas[] = { "CPIq", "STG", "STG", "STG", 0 };
#else
  // Temporary workaround for SPR 147659
  // Spearlet only has 2 sections
    char const *expFpgas[] = { "CPIq", "STG", "STG", 0 };
#endif /* 0 */

    inst.gatherFpgas(hwc, fpgas, "*");
    for (char const **nptr(&expFpgas[0]); *nptr != 0; ++nptr)
    {
      Core::Fpga *fpga(0);
      for (Core::FpgaList::iterator itr(fpgas.begin()), iEnd(fpgas.end()); itr != iEnd; ++itr)
      {
        if ((*itr)->getName().compare(*nptr) == 0) {
          fpga = *itr;
          fpgas.erase(itr); // Eliminate from list so we can check for duplicates.
          break;
        }
      }
      if (!fpga) {
        CHECK_EQUAL(*nptr, "FPGA NOT FOUND"); // Test that will always fail.
      }
      else {
        Core::JTagDevice const *jDev = fpga->jTagDevice();
        if (jDev) {
          CHECK_EQUAL(true, jDev->isValid()); // Always true in sim if valid object.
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

TEST(configGX1_256)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running GX1_256 Instruments test..." << std::endl;

  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all GX1_256 Instruments
  std::string const parentName ("LTXC");
  std::string const instName   (UTL_PHX_BOARD_NAME_GX1_256);
  std::string const instIdName (UTL_PHX_BOARD_NAME_GX1_256);
  std::string const partName   (UTL_PHX_BOARD_NAME_GX1_256);
  std::string const factoryName("LTXC_PHX_GX1_256");
  std::string const fullName   ("LTXC_PHX_GX1_256");
  std::string const calName    ("CalData");
  // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
  int const instRsrcSize(MAX_RESOURCES_PER_BOARD);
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
    std::string fullRev;   // derived from (version.revision)
    std::string variation; // equivalent to FlashHeader.version
    std::string revision;  // equivalent to FlashHeader.revision
    std::string serialNum; // Optional field in user_config
    // comment, uniqueId not tested.
  } slotVals[numInstrs] = {
    { 12, "Slot12", "IMA0_Slot12", "PHX_GX1_256:IMA0_Slot12", "979-1597", "10.DD", "10", "DD", "88880012" },
    { 14, "Slot14", "IMA0_Slot14", "PHX_GX1_256:IMA0_Slot14", "979-1597", "11.EE", "11", "EE", "88880014" },
    { 50, "Slot50", "IMA1_Slot18", "PHX_GX1_256:IMA1_Slot18", "979-1597", "12.FF", "12", "FF", "88880050" }};

  // Test all GX1_256 Instruments
  Core::Resource AllGX1_256Rsrc("GX1_256", &rsrcValid);
  const char *name = "GX1_256";
  std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
  CHECK(rsrcValid);
  std::cout << "Checking(name=" << name << ",size=" << AllGX1_256Rsrc.getArraySize() << ")" << std::endl;
  CHECK_EQUAL(instRsrcSize * numInstrs, AllGX1_256Rsrc.getArraySize());

  // Test the individual GX1_256 Instruments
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
    // Note the parameter order for CHECK_EQUAL() are (expected, actual)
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
    char const *const regBusNames[] = { "Seg0", "Seg1", "Seg2", "Seg3", "Seg4", "CpiCfgBus", 0 };
    int jdx(0);
    for (char const *const *nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++jdx) {
      if (jdx < bus.getRegBuses().size()) {
        CHECK_EQUAL(std::string(*nptr), bus.getRegBuses()[jdx]->getName(false));
      }
    }
    CHECK_EQUAL(jdx, bus.getRegBuses().size());

    // Testing information from all InstrumentModules
#if 1
    int const numModules = 3; // TODO: should be 4?
#else
  // Temporary workaround for SPR 147659
  // Spearlet only has 2 sections
    int const numModules = 2; // TODO: should be 4?
#endif /* 0 */

    struct ModuleValues {
      std::string name; // module name
      int baserRsrc; // module base resource
    } moduleVals[/*numModules*/] =
        {{"STGSeg1", instBaseRsrc},
         {"STGSeg2", instBaseRsrc + 64},
         {"STGSeg3", instBaseRsrc + 64 + 64}};

    for (int mdx = 0; mdx < numModules; ++mdx) {
      Core::InstrumentModule &module(inst.getModule(moduleVals[mdx].name));
      Core::ResourceId const &rscIdMod(module.getRsrcId());
      Cosmos::BitMask const &rsrcList(module.getRsrcList());
      CHECK_EQUAL(true, module.validId(hwc));
      CHECK_EQUAL(true, module.isAlive(hwc));
      CHECK_EQUAL(moduleVals[mdx].baserRsrc, module.getBaseRsrc());
      CHECK_EQUAL(moduleVals[mdx].name, module.getName());
    }

    // Testing information from all Fpgas
    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
#if 1
    char const *expFpgas[] = { "CPIq", "STG", "STG", "STG", 0 };
#else
  // Temporary workaround for SPR 147659
  // Spearlet only has 2 sections
    char const *expFpgas[] = { "CPIq", "STG", "STG", 0 };
#endif /* 0 */

    inst.gatherFpgas(hwc, fpgas, "*");
    for (char const **nptr(&expFpgas[0]); *nptr != 0; ++nptr)
    {
      Core::Fpga *fpga(0);
      for (Core::FpgaList::iterator itr(fpgas.begin()), iEnd(fpgas.end()); itr != iEnd; ++itr)
      {
        if ((*itr)->getName().compare(*nptr) == 0) {
          fpga = *itr;
          fpgas.erase(itr); // Eliminate from list so we can check for duplicates.
          break;
        }
      }
      if (!fpga) {
        CHECK_EQUAL(*nptr, "FPGA NOT FOUND"); // Test that will always fail.
      }
      else {
        Core::JTagDevice const *jDev = fpga->jTagDevice();
        if (jDev) {
          CHECK_EQUAL(true, jDev->isValid()); // Always true in sim if valid object.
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

TEST(configGXUnNumberedResources)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running GX1 Instrument Un-Numbered Resources test..." << std::endl;
  // Get GX1 base resource values
  {
    int rsrcOffset;
    bool rsrcValid;
    int maxChannelsPerBoard;
    RsrcList baseRsrcVec;
    Cosmos::BitMask bitMask;

    Core::Resource GX1_Rsrc(UTL_PHX_HWTYPE_GX1, &rsrcValid);
    const char *name = UTL_PHX_HWTYPE_GX1;
    std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
    CHECK(rsrcValid);

    for (Core::SlotRsrcIter rItr(GX1_Rsrc); !rItr.atEnd(); ++rItr)
      baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());

    rsrcOffset = 0;
    bitMask.clear();
    maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD;
    ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
    std::cout << "Checking(bitmask="
              << '"' << bitMask << '"' << "=="
              << '"' << GX1_Rsrc.constructMask() << '"' << ")" << std::endl;
    CHECK_EQUAL(bitMask, GX1_Rsrc.constructMask());
  }

  std::cout << "Running GX1_256 Instrument Un-Numbered Resources test..." << std::endl;
  // Get GX1_256 base resource values
  {
    int rsrcOffset;
    bool rsrcValid;
    int maxChannelsPerBoard;
    RsrcList baseRsrcVec;
    Cosmos::BitMask bitMask;

    Core::Resource GX1_Rsrc(UTL_PHX_HWTYPE_GX1_256, &rsrcValid);
    const char *name = UTL_PHX_HWTYPE_GX1_256;
    std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
    CHECK(rsrcValid);

    for (Core::SlotRsrcIter rItr(GX1_Rsrc); !rItr.atEnd(); ++rItr)
      baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());

    rsrcOffset = 0;
    bitMask.clear();
    maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD;
    ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
    std::cout << "Checking(bitmask="
              << '"' << bitMask << '"' << "=="
              << '"' << GX1_Rsrc.constructMask() << '"' << ")" << std::endl;
    CHECK_EQUAL(bitMask, GX1_Rsrc.constructMask());
  }
}

TEST(configGXNumberedResources)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running GX1 Instrument Numbered Resources test..." << std::endl;
  {
    bool rsrcValid;
    int rsrcOffset;
    int maxChannelsPerBoard;
    std::string instrName("PHX_GX1");
    std::string name;
    std::string rsrcBaseName;
    Cosmos::BitMask bitMask;
    typedef std::map<int,int> SlotRsrcMap;
    SlotRsrcMap slotRsrcMap;

    // Get GX1 base resource values
    Core::Resource slot3Rsrc("Slot3", &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instrName, slot3Rsrc.getInstrument().getName());
    std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
    slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

    Core::Resource slot33Rsrc("Slot33", &rsrcValid);
    std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
    CHECK(rsrcValid);
    CHECK_EQUAL(instrName, slot33Rsrc.getInstrument().getName());
    slotRsrcMap[33] = slot33Rsrc.getInstrument().getBaseRsrc();

    Core::Resource slot51Rsrc("Slot51", &rsrcValid);
    std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
    CHECK(rsrcValid);
    CHECK_EQUAL(instrName, slot51Rsrc.getInstrument().getName());
    slotRsrcMap[51] = slot51Rsrc.getInstrument().getBaseRsrc();

    rsrcOffset = 0;
    rsrcBaseName = "DP";
    maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD;

    for (SlotRsrcMap::iterator str(slotRsrcMap.begin()), sEnd(slotRsrcMap.end()); str != sEnd; ++str) {
      int slotNum = str->first;
      int baseRsrc = str->second;
      for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
	ConstructNumberedResource(rsrcBaseName, slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name);
	Core::Resource rsrc(name, &rsrcValid);
	if ((rsrcChn == 0) || (rsrcChn == (maxChannelsPerBoard-1))) {
	  std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
	}
	CHECK(rsrcValid);
	CHECK_EQUAL(bitMask, rsrc.constructMask());
      }
    }
  }

  std::cout << "Running GX1_256 Instrument Numbered Resources test..." << std::endl;
  {
    bool rsrcValid;
    int rsrcOffset;
    int maxChannelsPerBoard;
    std::string instrName("PHX_GX1_256");
    std::string name;
    std::string rsrcBaseName;
    Cosmos::BitMask bitMask;
    typedef std::map<int,int> SlotRsrcMap;
    SlotRsrcMap slotRsrcMap;

    // Get GX1 base resource values
    Core::Resource slot12Rsrc("Slot12", &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instrName, slot12Rsrc.getInstrument().getName());
    std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
    slotRsrcMap[12] = slot12Rsrc.getInstrument().getBaseRsrc();

    Core::Resource slot14Rsrc("Slot14", &rsrcValid);
    std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
    CHECK(rsrcValid);
    CHECK_EQUAL(instrName, slot14Rsrc.getInstrument().getName());
    slotRsrcMap[14] = slot14Rsrc.getInstrument().getBaseRsrc();

    Core::Resource slot50Rsrc("Slot50", &rsrcValid);
    std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
    CHECK(rsrcValid);
    CHECK_EQUAL(instrName, slot50Rsrc.getInstrument().getName());
    slotRsrcMap[50] = slot50Rsrc.getInstrument().getBaseRsrc();

    rsrcOffset = 0;
    rsrcBaseName = "DP";
    maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD;

    for (SlotRsrcMap::iterator str(slotRsrcMap.begin()), sEnd(slotRsrcMap.end()); str != sEnd; ++str) {
      int slotNum = str->first;
      int baseRsrc = str->second;
      for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
	ConstructNumberedResource(rsrcBaseName, slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name);
	Core::Resource rsrc(name, &rsrcValid);
	if ((rsrcChn == 0) || (rsrcChn == (maxChannelsPerBoard-1))) {
	  std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
	}
	CHECK(rsrcValid);
	CHECK_EQUAL(bitMask, rsrc.constructMask());
      }
    }
  }
}


TEST(configGXCustomResources)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running GX Custom Resources test..." << std::endl;

  int slots[] = { 3, 12, 33, 51 };
  int numSlots = sizeof(slots)/sizeof(int);
  std::string primaryPinToken("pinIsPrimary");
  std::string partnerPinToken("partnerPin");

  // Test the individual GX Instruments
  for (int slot = 0; slot < numSlots; ++slot) {
       Core::Instrument *inst(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slots[slot]));
      const LTXC::Core::ResourceItemList &resourceItems = inst->getResourceItemList();
      for (LTXC::Core::ResourceItemList::const_iterator resourceItemIter = resourceItems.begin(); resourceItemIter != resourceItems.end(); resourceItemIter++)
      {
          int idx =  (*resourceItemIter)->getRsrcNum() - inst->getBaseRsrc();
          if (idx >= 0 && idx < MAX_CHANNELS_PER_BOARD)
          {
              std::string partnerPinValue (Phoenix::PHXResourceHelper::getSlotChannelSyntax(idx^0x1, slots[slot], UTL_PHX_CHDESIG_DP));
              std::string primaryPinValue((idx%2 == 0) ? "true" : "false"); 
              CHECK ((*resourceItemIter)->testAttribute(primaryPinToken, primaryPinValue));
              CHECK ((*resourceItemIter)->testAttribute(partnerPinToken, partnerPinValue));
          }
      }
  }
}


TEST(checkGXRuntimeTagSpeed)
{
    Core::Resource instrRsrcs("PHX_GX1");        // Look for all related GX1     instrument resources, including SlotID.
    instrRsrcs += Core::Resource("PHX_GX1_256"); // Look for all related GX1_256 instrument resources, including SlotID.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    std::cout << "Running GX register Tag round-trip timing measurement..." << std::endl;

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
