//-----------------------------------------------------------------------------
// configDMM3458ALIB.cpp
//-----------------------------------------------------------------------------

#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "cap/area/CapArea.h"
//#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/rack_hp34401/DMMGlobals.h"
#include "eeprom/Eeprom.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include <map>
#include <vector>

using namespace LTXC;

namespace {
  typedef std::vector<int> RsrcList;
  void constructUnNumberedResource(RsrcList const &baseRsrcs, int const rsrcOffset, int const numRsrc, Cosmos::BitMask &bitMask) {
    for (RsrcList::const_iterator btr(baseRsrcs.begin()), bEnd(baseRsrcs.end()); btr < bEnd; ++btr)
      for (int rsrcNum=0; rsrcNum < numRsrc; ++rsrcNum)
        bitMask += *btr + rsrcOffset + rsrcNum;
  }

  void constructNumberedResource(std::string const &rsrcBaseName, int const slotNum,
                                 int const baseRsrc, int const rsrcOffset, int const rsrcChn,
                                 int const maxChannelsPerBoard, Cosmos::BitMask &bitMask, std::string &name) {
    int const chnIdx(1);
    bitMask += baseRsrc + rsrcOffset + rsrcChn;
    name = Phoenix::PHXResourceHelper::getSlotChannelSyntax(chnIdx, slotNum, rsrcBaseName);
  }

  bool isSim() {
    static bool isSim = Core::TesterBusIf().isSimMode();
    return isSim;
  }
}

TEST(configHP3458AsDisplay)
{
  std::cout << "Running HP3458A Instruments Display test...\n\n"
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
  for (Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    Core::InstrumentTypeInfo const &tInfo(rItr.getInstrTypeInfo());
    Core::Instrument const &inst(Core::SlotRsrcIter(*rItr).getInstrument());
    Core::InstrumentBusSM::RegBusTable const &rbTbl(inst.getBus().getRegBuses());
    std::cout << "\n  IType:  " << tInfo.getFactoryName()
              << ", num RegBus's= " << rbTbl.size() << std::endl;
#if 0
    for (unsigned int i(0); i<rbTbl.size(); ++i) {
      Phoenix::CpiRegMirror *simBus(dynamic_cast<Phoenix::CpiRegMirror*>(rbTbl[i]));
      if (simBus) simBus->displaySimTable(std::cout);
      else rbTbl[i]->getRegisterTable().displayTable(std::cout, true, "    ");
    }
#endif
  }

  std::cout << "\n******* Event Capability display:" << std::endl;
  Cosmos::CapArea::rootArea("")->setS("TesterBus.Event.Capability.Display", ""); // rootArea("") to force get current local cap worker
}

TEST(configHP3458As)
{
  if (!isSim())
    return;

  std::cout << "Running HP3458A Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all HP3458A Instruments
  std::string const parentName ("LTXC");
  std::string const instName   (BOARD_NAME_DMM3458A);
  std::string const instIdName (BOARD_NAME_DMM3458A);
  std::string const partName   (BOARD_NAME_DMM3458A);
  std::string const factoryName("LTXC_HP3458A");
  std::string const fullName   ("LTXC_HP3458A");
  std::string const calName    ("NullEeprom");
  // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
  int const instRsrcSize(1);
  int const calStorageSize = 0;
  int const histStorageSpace = 0;
  bool const hwAccessOk = false;
  std::string const stateString("Configured");

  // Slot specific values
  int const numInstrs = 7;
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
    { 208, "Slot208",  "UBOX0_Slot208",  "HP3458A:UBOX0_Slot208",  "874-9851", "01.AB", "01", "AB", "0" },
    { 209, "Slot209",  "UBOX0_Slot209",  "HP3458A:UBOX0_Slot209",  "874-5193", "33.CD", "33", "CD", "0" },
    { 210, "Slot210",  "UBOX1_Slot210",  "HP3458A:UBOX1_Slot210",  "874-5193", "02.EF", "02", "EF", "0" },
    { 211, "Slot211",  "UBOX1_Slot211",  "HP3458A:UBOX1_Slot211",  "874-9851", "00",    "00", "",   "0" },
    { 212, "Slot212",  "UBOX2_Slot212",  "HP3458A:UBOX2_Slot212",  "874-5193", "00",    "00", "",   "0" },
    { 213, "Slot213",  "UBOX2_Slot213",  "HP3458A:UBOX2_Slot213",  "874-5193", "00",    "00", "",   "0" },
    { 214, "Slot214",  "UBOX0_Slot214",  "HP3458A:UBOX0_Slot214",  "874-9851", "02.GH", "02", "GH", "0" }};
  // Test each meter invidually for valid.
  for (unsigned i=0; i<numInstrs; ++i) {
    std::ostringstream buff;
    bool valid;
    Core::Resource rsrc(slotVals[i].slotStr, &valid);
    if (!valid)
      std::cout << "Resource not valid:  " << slotVals[i].slotStr << std::endl;
    CHECK_EQUAL(true, valid);
  }
  // Test all HP3458A Instruments
  Core::Resource AllDMM3458ARsrc("DMM3458A", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(instRsrcSize * numInstrs, AllDMM3458ARsrc.getArraySize());

  // Test the individual HP3458A Instruments
  for (int idx = 0; idx < numInstrs; ++idx) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[idx].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(1, rsrc.getArraySize());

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
#if 0
    char const *const regBusNames[] = { "Seg0", "Seg1", "CpiCfgBus", 0 };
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
      {{"HP3458A", instBaseRsrc}};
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
    char const *expFpgas[] = { "CPIn", 0 };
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
          CHECK_EQUAL(true, jDev->isValid()); // Always true in sim if valid object.
          CHECK_EQUAL(true, jDev->isProgrammed());
        }
        else
          CHECK_EQUAL(*nptr, "Has No JTagDevice for Programming");  // Test that will always fail.
      }
    }
    CHECK_EQUAL(0, fpgas.size()); // Verify we have detected all expected FPGA's.
#endif
    ++rItr;
    CHECK(rItr.atEnd());
  }
}

TEST(configHP3458AUnNumberedResources)
{
  if (!isSim())
    return;

  std::cout << "Running HP3458A Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  RsrcList baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get HP3458A base resource values
  Core::Resource rsrc(UTL_DMM_HWTYPE_DMM3458A, &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());

  // 1 HP3458A Channel
  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = 1;
  constructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, rsrc.constructMask());
}

TEST(configHP3458ANumberedResources)
{
  if (!isSim())
    return;

  std::cout << "Running HP3458A Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  std::string instrName("HP3458A");
  typedef std::map<int,int> SlotRsrcMap;
  SlotRsrcMap slotRsrcMap;

  // Get HP3458A base resource values
  char const *const rsrcNames[] = { "Slot208", "Slot209", "Slot210", "Slot214", 0 };
  for (char const *const *nptr(&rsrcNames[0]); *nptr != 0; ++nptr) {
    Core::Resource slotRsrc(*nptr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instrName, slotRsrc.getInstrument().getName());
    slotRsrcMap[atoi(*nptr + 4)] = slotRsrc.getInstrument().getBaseRsrc();
  }

  // 1 HP3458A Channel
  int rsrcOffset(0);
  int maxChannelsPerBoard(1);
  std::string const & rsrcBaseName(UTL_DMM_PIN_NAME_PREFIX);
  std::string name;

  for (SlotRsrcMap::iterator str(slotRsrcMap.begin()), sEnd(slotRsrcMap.end()); str != sEnd; ++str) {
    int slotNum = str->first;
    int baseRsrc = str->second;
    Cosmos::BitMask bitMask;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      constructNumberedResource(rsrcBaseName, slotNum, baseRsrc, rsrcOffset, rsrcChn, 1, bitMask, name);
      Core::Resource rsrc(name, &rsrcValid);
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}
