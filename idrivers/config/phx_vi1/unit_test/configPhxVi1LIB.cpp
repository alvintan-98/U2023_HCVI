//-----------------------------------------------------------------------------
// configPhxVi1LIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "UTLDMDGlobals.h"
#include "config/phx_vi1/VI1_MatrixDefines.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "registers/PHX_DADAPTER.h"
#include "registers/PHX_VI1.h"

// To be able to print SimRegtable structure.
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"

#include <vector>
#include <map>
#include <iomanip>

#define OLD_DEBUG 0

#define Test_configPhxVi1sDisplay
#define Test_configPhxVi1
#define Test_configVerifyAdapterBoardResources

using namespace std;
using namespace LTXC;

namespace {

  int const MAX_RESOURCES_PER_BOARD_VI1(80); // 16 channels * 5 ports
  int const MTX_BASE_RSRC_OFFSET(16); // MatrixBus base resource offset

  char *dataSeqForceSim(getenv("DATA_SEQ_FORCE_SIM"));
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  bool isSim()
  {
    static bool isSim = dvrMgr->isSimulator();
    if (dataSeqForceSim != NULL) {
      if (strcmp(dataSeqForceSim, "true") == 0)
        isSim = true;
      else if (strcmp(dataSeqForceSim, "false") == 0)
        isSim = false;
      else {
        std::cout << "Warning: Unexpected environment variable for DATA_SEQ_FORCE_SIM: " << dataSeqForceSim
                  << " . Setting sim to true" << std::endl;
        isSim = true;
      }
    }
    return isSim;
  }

  //------------------------------------------------
  // DataSeqRecorder tests
  // values used by the shared unit test file
  //------------------------------------------------

  // Each test requires 2 independent registers
  // with register specific conversion function.
  struct Test {
    unsigned int regBusIndex;

    bool autoInc0; // true=register auto-increments after each read
    unsigned int reg0;
    unsigned int (*convertExpected0)(unsigned int expected);

    bool autoInc1;
    unsigned int reg1;
    unsigned int (*convertExpected1)(unsigned int expected);

    void display(int test, string &instStr)
    {
      std::cout << "Test::display(test = " << test
                << ", instStr = " << instStr
                << "): regBusIndex " << regBusIndex << std::endl;

      std::cout << "  autoInc0 " << autoInc0 << std::endl;
      std::cout << "  reg0 0x" << std::setfill ('0')
                << std::setw(8) << std::hex << reg0
                << std::dec << std::endl;

      std::cout << "  autoInc1 " << autoInc1 << std::endl;
      std::cout << "  reg1 0x" << std::setfill ('0')
                << std::setw(8) << std::hex
                << reg1 << std::dec << std::endl;
    }
  };

}

#ifdef Test_configPhxVi1sDisplay
TEST(configPhxVi1sDisplay)
{
  std::cout << "\n=========================Running VI1 Instruments Display test...\n\n"
            << "Display======================================================" << std::endl;

  Core::HWContext hwc;
  Core::Resource allRsrcs("AllSystemResources");

  Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  Core::TesterBusIf().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  Core::TesterBus::InstrumentTable::getInstrumentTable().displayConfig(std::cout, Core::ConfigDisplay::Extra);
  std::cout << " SlotMask=" << Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()
            << "\n\nIters======================================================\n"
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
#endif

#ifdef Test_configPhxVi1
TEST(configPhxVi1)
{
  if (!isSim())
    return;

  std::cout << "\n=========================Running VI1 Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid, rhwtValid;
  int instrTypeId = -1;

  // Constants common to all VI1 Instruments
  const string parentName ("LTXC");
  const string instName   ("PHX_VI1x");
  const string instIdName ("PHX_VI1x");
  const string partName   ("PHX_VI1x");
  const string factoryName("LTXC_PHX_VI1x");
  const string fullName   ("LTXC_PHX_VI1x");
  const string calName    ("CalData");

  const int instRsrcSize(MAX_RESOURCES_PER_BOARD_VI1); // Account for Seg2 rsrc
  const int calStorageSize = 6225920;
  const int histStorageSpace = 2097152;

  const bool hwAccessOk = false;
  const string stateString("Configured");

  // Slot specific values
  const int numInstrs = 3;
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
  } slotVals[numInstrs] =
  {{  3,  "Slot3",  "IMA0_Slot3", "PHX_VI1x:IMA0_Slot3", "979-1708", "04", "04.AZ", "AZ", "0" },
   { 33,  "Slot33", "IMA1_Slot1", "PHX_VI1x:IMA1_Slot1", "979-1708", "34", "34.ZA", "ZA", "0" },
   { 34,  "Slot34", "IMA1_Slot2", "PHX_VI1x:IMA1_Slot2", "979-1708", "35", "35.ZB", "ZB", "0" }};

  // Test all VI1 Instruments
  Core::Resource AllVi1Rsrc("PHX_VI1x", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_VI1 * numInstrs,    AllVi1Rsrc.getNumResourceItems());

  Core::Resource AllVi1HwType(UTL_DMD_HWTYPE_VI1, &rhwtValid);
  CHECK_EQUAL(true, rhwtValid);
  CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_VI1 * numInstrs, AllVi1HwType.getNumResourceItems());

  std::set<int> instrItemIdSet;

  // Test the individual VI1 Instruments
  for (int i(0); i < numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(MAX_RESOURCES_PER_BOARD_VI1, rsrc.getArraySize());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());

    Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);
    // Check slot specific values
    CHECK_EQUAL(slotVals[i].slot, rItr.getSlotId());

    Core::Instrument &inst(rItr.getInstrument());
    int const instBaseRsrc(inst.getBaseRsrc());

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL(instName,     inst.getName());
    CHECK_EQUAL(factoryName,  inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());

    // Test information from InstrumentInfo
    if (instrTypeId == -1)
        instrTypeId = instrInfo.getInstrTypeId();
    else
        CHECK_EQUAL(instrTypeId, instrInfo.getInstrTypeId());

    CHECK_EQUAL(fullName,              instrInfo.getName());
    CHECK_EQUAL(instBaseRsrc,          instrInfo.getBaseRsrc());
    CHECK_EQUAL(slotVals[i].indexName, instrInfo.getIndexName());
    CHECK_EQUAL(slotVals[i].pathName,  instrInfo.getPathName());
    CHECK_EQUAL(slotVals[i].slot,      instrInfo.getSlotId());
    CHECK_EQUAL(slotVals[i].fullRev,   instrInfo.getVRev());

    // Test information from InstrumentId
    CHECK_EQUAL(parentName,            instrumentId.parentName());
    CHECK_EQUAL(instIdName,            instrumentId.getName());
    CHECK_EQUAL(fullName,              instrumentId.getFullName());
    CHECK_EQUAL(partName,              instrumentId.partName());
    CHECK_EQUAL(slotVals[i].partNum,   instrumentId.partNum());
    CHECK_EQUAL(slotVals[i].fullRev,   instrumentId.getFullVRev());
    CHECK_EQUAL(slotVals[i].variation, instrumentId.variationId());
    CHECK_EQUAL(slotVals[i].revision,  instrumentId.revisionId());
    CHECK_EQUAL(slotVals[i].serialNum, instrumentId.serialNum());
    //CHECK_EQUAL(slotVals[i].comment,   instrumentId.comment());

    // Test information from Eeprom
    CHECK_EQUAL(calStorageSize,    calStorage.getSize());
    CHECK_EQUAL(calName,           calStorage.getName());

    // Test information from InstrumentHistory
    // No test for IdEeprom, other than it exists.
    //  It only contains 1 method Id extraction which must work for instrument existence on the system.
    unsigned int histSize;
    instrHist.remainingSpace(hwc, &histSize);
    CHECK_EQUAL(histStorageSpace, histSize);
    CHECK_EQUAL(0,                histList.size());

    // Test information from InstrumentBusSM
    CHECK_EQUAL(true,              bus.isAlive(hwc));

    // Test registerBus entries.
    const char *regBusNames[] = { "Seg0", "Seg1", "DmdBus", "CpiCfgBus", "Plx8112", "Plx9656", "DmdCfgBus", "MatrixBus", 0 };
    int j(0);
    for (const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) {
      if (j < bus.getRegBuses().size())
        CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
    }
    CHECK_EQUAL(j, bus.getRegBuses().size());

    // Test information from all InstrumentModules
    struct ModuleValues {
      std::string name; // module name
      int baseRsrc;     // module base resource
    } moduleVals[] = {
      { "VIS16",   instBaseRsrc },
      { "DMDbus",  instBaseRsrc },
      { "Matrix",  instBaseRsrc + MTX_BASE_RSRC_OFFSET },
      { "VI1Mezz", instBaseRsrc }
    };

    for (int mdx(0); mdx < (sizeof(moduleVals)/sizeof(moduleVals[0])); ++mdx) {
      Core::InstrumentModule &module(inst.getModule(moduleVals[mdx].name));
      std::cout << "  Module " << module << std::endl;
      Core::ResourceId const &rscIdMod(module.getRsrcId());
      Cosmos::BitMask  const &rsrcList(module.getRsrcList());
      std::cout << "    ResourceId: " << rscIdMod << std::endl;
      std::cout << "    BitMask: " << rsrcList << std::endl;
      if ( 0 == mdx ) {
        CHECK_EQUAL(true, module.validId(hwc));
      } else if ( 3 == mdx ) {
        const std::string name1("Id");
        std::string name2("");
        const std::string name3("");
        std::string name4("");

        module.findEeprom(name1, &name2);
        CHECK_EQUAL("", name2);

        module.findEeprom(name3, &name4);
        CHECK_EQUAL("Id", name4);
      }
      CHECK_EQUAL(true, module.isAlive(hwc));
      CHECK_EQUAL(moduleVals[mdx].name,     module.getName());
      CHECK_EQUAL(moduleVals[mdx].baseRsrc, module.getBaseRsrc());
    }

    // Test information from all FPGA's
    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
    const char *expFpgas[] = { "CPId", "VIS16_BI", "VIS16_LS", "VIS16_IC", "VIS16_IC", "VIS16_IC", "VIS16_IC", "Matrix", 0 };
    inst.gatherFpgas(hwc, fpgas, "*");
    for (const char **nptr(&expFpgas[0]); *nptr != 0; ++nptr) {
      Core::Fpga *fpga(0);
      for (Core::FpgaList::iterator itr(fpgas.begin()); itr != fpgas.end(); ++itr) {
        if ((*itr)->getName() == *nptr) {
          fpga = *itr;
          fpgas.erase(itr); // Elimnate from list so we can check for duplicates.
          break;
        }
      }
      if (!fpga) {
        CHECK_EQUAL(*nptr, "FPGA NOT FOUND"); // Test that will always fail.
      } else {
        const Core::JTagDevice *jDev = fpga->jTagDevice();
        if (jDev != NULL) {
          CHECK_EQUAL(true, jDev->isValid());  // Always true in sim if valid object.
          CHECK_EQUAL(true, jDev->isProgrammed());
        } else {
          CHECK_EQUAL(*nptr, "Has No JTagDevice for Programming");  // Test that will always fail.
        }
      }
    }
    CHECK_EQUAL(0, fpgas.size()); // Verify we have detected all expected FPGA's.

    // Make sure the instrument id is unique for each installed board (no need to compare with slotVals[i].instrItemId);
    CHECK(instrItemIdSet.find(instrInfo.getInstrItemId()) == instrItemIdSet.end());
    instrItemIdSet.insert(instrInfo.getInstrItemId());

    ++rItr;
    CHECK(rItr.atEnd());
  }
}
#endif

#ifdef Test_configVerifyAdapterBoardResources
TEST(configVerifyAdapterBoardResources)
{
  if (!isSim())
    return;

  std::cout << "\n=========================Running VI1 Instrument Numbered Resources test..." << std::endl;

  Core::Resource testGroup;
  bool rsrcValid;
  // Get VI1 base resource values
  Core::Resource slot3Rsrc("Slot3", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_VI1x", slot3Rsrc.getInstrument().getName());
  testGroup += slot3Rsrc;

  Core::Resource slot33Rsrc("Slot33", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_VI1x", slot33Rsrc.getInstrument().getName());
  testGroup += slot33Rsrc;

  Core::Resource slot34Rsrc("Slot34", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_VI1x", slot34Rsrc.getInstrument().getName());
  testGroup += slot34Rsrc;

  const char* port[] = { "_A", "_B", "_C", "_D", "_Alt"};

  Core::ResourceManager &rmgr(Core::ResourceManager::Reference());

  for (Core::SlotRsrcIter sItr(testGroup); !sItr.atEnd(); ++sItr) {
    const Core::Resource &rsrc(*sItr);

    int slotId(rsrc.getSlotId());

    std::string pogoName, mtxHwName;
    for (int i(0); i < MAX_RESOURCES_PER_BOARD_VI1; ++i) {
      int chanId(Phoenix::VI1_MatrixDefines::calcChanId(i));
      int portId(Phoenix::VI1_MatrixDefines::calcPortId(i));
      pogoName  = "Slot";
      pogoName += boost::lexical_cast<std::string>(slotId);
      pogoName += ".VI_";
      pogoName += boost::lexical_cast<std::string>(chanId + 1);
      pogoName += port[portId];

      mtxHwName  = "Slot";
      mtxHwName += boost::lexical_cast<std::string>(slotId);
      mtxHwName += ".MtxHw_C";
      mtxHwName += boost::lexical_cast<std::string>(chanId + 1);
      mtxHwName += "_HF";

      const Core::ResourceId &rId(rmgr.getResourceId(pogoName.c_str()));
      const Core::ResourceId &mId(rmgr.getResourceId(mtxHwName.c_str()));
      const Core::ResourceItem &rItem(rmgr.getResourceItem(rId.getMask().first()));
      CHECK(rId.getMask().isSingle());
      int relId(rItem.getInstrRelativeId());
      int mtxId(Phoenix::VI1_MatrixDefines::calcMatrixId(relId));
      int mtxRly(Phoenix::VI1_MatrixDefines::calcRlyData(relId));
      int revId(Phoenix::VI1_MatrixDefines::calcInstrRelId(mtxId, mtxRly));
      const Core::ResourceId &mItem(rmgr.getResourceItem(rItem.getInstrInfo().getBaseRsrc()+mtxId));

      std::cout << pogoName << " == " << i << "  " << rItem.getRegisterBus().getName(false) << "  " << rId
                << " :: MatrixId=" << mtxId-Phoenix::VI1_MatrixDefines::MatrixBaseOffs
                << "x" << std::hex << (mtxRly&0x3f) << std::dec
                << " " << mId.getName() << " / " << mItem << std::endl;
      CHECK_EQUAL(i, relId);
      CHECK_EQUAL(relId, revId);
      CHECK_EQUAL(mItem.getMask(), mId.getMask());
      CHECK(rsrc.fullyContains(rItem));
      CHECK(rsrc.fullyContains(rId));
    }
  }
}
#endif
