//-----------------------------------------------------------------------------
// configPhxSduLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "cap/area/CapArea.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h" // print SimRegtable structure
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include "config/phx_sdu/SDUGlobals.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/i2c/I2cBus.h"
#include "registers/CPIN_ONLY.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include <map>
#include <vector>

#define OLD_DEBUG 0

using namespace std;
using namespace LTXC;

namespace {
  const int numInstrs = 5;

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
	name = Phoenix::PHXResourceHelper::getSlotChannelSyntax( rsrcChn + 1, slotNum, rsrcBaseName);
  }

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    bool isSim() {
	static bool isSim = dvrMgr->isSimulator();
	return isSim;
    }
}

TEST(configPhxSdusDisplay)
{
  std::cout << "Running SDU Instruments Display test...\n\n"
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

  // no event capability
  std::cout << "\n******* Event Capability display:" << std::endl;
  Cosmos::CapArea::rootArea("")->setS("TesterBus.Event.Capability.Display", ""); // rootArea("") to force get current local cap worker
}

TEST(configPhxSdus)
{
    if(!isSim())
	return;

  std::cout << "Running SDU Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all SDU Instruments
  const string parentName ("LTXC");
  const string moduleName ("SDU");
  const string calName    ("CalData");

  const int rsrcSize(MAX_CHANNELS_PER_BOARD_SDUCBIT +
                     MAX_CHANNELS_PER_BOARD_SDUPS +
                     MAX_CHANNELS_PER_BOARD_SDUABUS +
                     MAX_CHANNELS_PER_BOARD_SDUSYNC +
                     MAX_CHANNELS_PER_BOARD_SDUSTP +
                     MAX_CHANNELS_PER_BOARD_SDUTMU +
                     MAX_CHANNELS_PER_BOARD_SDUI2CID +
                     MAX_CHANNELS_PER_BOARD_SDUI2C +
                     MAX_CHANNELS_PER_BOARD_SDUSPI +
                     MAX_CHANNELS_PER_BOARD_SDUIO +
                     MAX_CHANNELS_PER_BOARD_SDUCAL);
  const int calStorageSize = 6225920;
  const int histStorageSpace = 2097152;

  // const string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const string stateString("Configured");

  // Slot specific values
  struct SlotValues {
    int slot;
    string slotStr;
    string indexName;
    string instName;
    string partNum;
    string variation;   // Equivalent to FlashHeader.version
    string fullRev;     // derived from (version.revision)
    string revision;    // Equivalent to FlashHeader.revision
    string serialNum;   // Optional field in user_config
    // comment, uniqueId not tested.
  } slotVals[numInstrs] =
//                                                                         serialNum
//                                                              full           ^    
// slot slotStr    indexName     instName    partNum     var    rev     rev    ^    
// ---- --------   ------------- ----------  ----------  ----  -------  ---   -^-   
 {{  0, "Slot0",  "IMA0_Slot0",  "PHX_SDU",  "979-1300", "01", "01.AB", "AB", "0" },
  {  3, "Slot3",  "IMA0_Slot3",  "PHX_SDU2", "979-1300", "10", "10.AB", "AB", "0" },
  { 32, "Slot32", "IMA1_Slot0",  "PHX_SDU",  "974-1300", "03", "03.CD", "CD", "0" },
  { 46, "Slot46", "IMA1_Slot14", "PHX_SDU",  "974-1300", "07", "07.EF", "EF", "0" },
  { 47, "Slot47", "IMA1_Slot15", "PHX_SDU2", "979-1300", "11", "11.AB", "AB", "0" }};

  // Test all SDU Instruments
  Core::Resource AllSduRsrc("PHX_SDU", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(rsrcSize * numInstrs, AllSduRsrc.getArraySize()); // SDU2 rsrcs are include in SDU rsrcs
  Core::Resource AllSdu2Rsrc("PHX_SDU2", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(rsrcSize * 2, AllSdu2Rsrc.getArraySize());

  std::set<int> instrItemIdSet;
  // Test the individual SDU Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(rsrcSize, rsrc.getArraySize());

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

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::ResourceId         &rscIdMod     = module.getRsrcId();
    const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL(slotVals[i].instName, inst.getName());
    std::string const fullName("LTXC_"+slotVals[i].instName);
    //CHECK_EQUAL(fullName,    inst.getFactoryName()); // SPR 160529
    CHECK_EQUAL(stateString, inst.getStateString(hwAccessOk));
    int usedSize(inst.getRsrcId().getMask().last() - inst.getBaseRsrc());
    CHECK(rsrcSize <= inst.getResourceSpaceSize());
    CHECK(usedSize <= inst.getResourceSpaceSize());
    CHECK(usedSize >= rsrcSize);

    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL(fullName, instrInfo.getName());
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
	unsigned int histSize;
	instrHist.remainingSpace(hwc, &histSize);
    CHECK_EQUAL(histStorageSpace, histSize);

    CHECK_EQUAL(true,              bus.isAlive(hwc));

    // Test registerBus entries.
	const char *regBusNames[] = { "Seg0", "Seg1", "Seg2", "CpiCfgBus", 0 };
	int j(0);
	for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
		if (j < bus.getRegBuses().size())
			CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
	CHECK_EQUAL(j, bus.getRegBuses().size());

    CHECK_EQUAL(false,             module.validId(hwc));
    CHECK_EQUAL(true,              module.isAlive(hwc));
    CHECK_EQUAL(moduleName,        module.getName());

    CHECK_EQUAL(parentName,        instrumentId.parentName());
    CHECK_EQUAL(slotVals[i].instName, instrumentId.getName());
    CHECK_EQUAL(fullName,          instrumentId.getFullName());
    CHECK_EQUAL(slotVals[i].instName, instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

	Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
	const char *expFpgas[] = { "CPIn", "SDU", 0 };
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
    CHECK_EQUAL(slotVals[i].instName+':'+slotVals[i].indexName, instrInfo.getPathName());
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

TEST(configPhxSduUnNumberedResources)
{
    if(!isSim())
	return;
  std::cout << "Running SDU Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get SDU base resource values
  Core::Resource SDU_Rsrc("PHX_SDU", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(SDU_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  // 128 CBIT Outputs and Inputs
  Core::Resource  SDUCBIT_Rsrc("SDUCBIT", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUCBIT;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUCBIT_Rsrc.constructMask());

  // 7 Power Supplies
  Core::Resource SDUPS_Rsrc("SDUPS", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 128;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUPS;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUPS_Rsrc.constructMask());

  // SDUP5V Power Supply
  Core::Resource SDUP5V_Rsrc("SDUP5V", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 128;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUP5V;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUP5V_Rsrc.constructMask());

  // SDUN5V Power Supply
  Core::Resource SDUN5V_Rsrc("SDUN5V", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 129;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUN5V;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUN5V_Rsrc.constructMask());

  // SDUR5V Power Supply
  Core::Resource SDUR5V_Rsrc("SDUR5V", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 130;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUR5V;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUR5V_Rsrc.constructMask());

  // SDUP12V Power Supply
  Core::Resource SDUP12V_Rsrc("SDUP12V", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 131;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUP12V;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUP12V_Rsrc.constructMask());

  // SDUP15V Power Supply
  Core::Resource SDUP15V_Rsrc("SDUP15V", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 132;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUP15V;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUP15V_Rsrc.constructMask());

  // SDUN15V Power Supply
  Core::Resource SDUN15V_Rsrc("SDUN15V", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 133;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUN15V;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUN15V_Rsrc.constructMask());

  // SDUP48V Power Supply
  Core::Resource SDUP48V_Rsrc("SDUP48V", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 134;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUP48V;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUP48V_Rsrc.constructMask());

  // 4 Analog Bus
  Core::Resource SDUABUS_Rsrc("SDUABUS", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 136;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUABUS;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUABUS_Rsrc.constructMask());

  // 2 Event Bus
  Core::Resource SDUSYNC_Rsrc("SDUSYNC", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 144;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUSYNC;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUSYNC_Rsrc.constructMask());

  // 2 Scope Test Point
  Core::Resource SDUSTP_Rsrc("SDUSTP", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 146;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUSTP;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUSTP_Rsrc.constructMask());

  // 3 TMU
  Core::Resource SDUTMU_Rsrc("SDUTMU", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 148;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUTMU;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUTMU_Rsrc.constructMask());

  // IDPROM I2C
  Core::Resource SDUI2CID_Rsrc("SDUI2CID", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 152;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUI2CID;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUI2CID_Rsrc.constructMask());

  // User I2C
  Core::Resource SDUI2C_Rsrc("SDUI2C", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 153;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUI2C;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUI2C_Rsrc.constructMask());

  // SPI
  Core::Resource SDUSPI_Rsrc("SDUSPI", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 154;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUSPI;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUSPI_Rsrc.constructMask());

  // RegBus
  Core::Resource SDUIO_Rsrc("SDUIO", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 155;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUIO;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUIO_Rsrc.constructMask());

  // DC Calibration Bus
  Core::Resource SDUCAL_Rsrc("SDUCAL", &rsrcValid);
  CHECK(rsrcValid);
  rsrcOffset = 156;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUCAL;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SDUCAL_Rsrc.constructMask());
}

TEST(configPhxSduNumberedResources)
{
    if(!isSim())
	return;
  std::cout << "Running SDU Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
  std::string name;
  std::string rsrcBaseName;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get SDU base resource values
  Core::Resource slot0Rsrc("Slot0", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_SDU", slot0Rsrc.getInstrument().getName());
  slotRsrcMap[0] = slot0Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot3Rsrc("Slot3", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_SDU2", slot3Rsrc.getInstrument().getName());
  slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot32Rsrc("Slot32", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_SDU", slot32Rsrc.getInstrument().getName());
  slotRsrcMap[32] = slot32Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot46Rsrc("Slot46", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_SDU", slot46Rsrc.getInstrument().getName());
  slotRsrcMap[46] = slot46Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot47Rsrc("Slot47", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_SDU2", slot47Rsrc.getInstrument().getName());
  slotRsrcMap[47] = slot47Rsrc.getInstrument().getBaseRsrc();

  // 128 CBIT Outputs and Inputs
  rsrcOffset = 0;
  rsrcBaseName = "CBIT";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUCBIT;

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

  // SDUP5V Power Supply
  rsrcOffset = 128;
  rsrcBaseName = "P5V";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUP5V;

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

  // SDUN5V Power Supply
  rsrcOffset = 129;
  rsrcBaseName = "N5V";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUN5V;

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

  // SDUR5V Power Supply
  rsrcOffset = 130;
  rsrcBaseName = "R5V";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUR5V;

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

  // SDUP12V Power Supply
  rsrcOffset = 131;
  rsrcBaseName = "P12V";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUP12V;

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

  // SDUP15V Power Supply
  rsrcOffset = 132;
  rsrcBaseName = "P15V";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUP15V;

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

  // SDUN15V Power Supply
  rsrcOffset = 133;
  rsrcBaseName = "N15V";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUN15V;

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

  // SDUP48V Power Supply
  rsrcOffset = 134;
  rsrcBaseName = "P48V";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUP48V;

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

  // 4 Analog Bus
  rsrcOffset = 136;
  rsrcBaseName = "ABUS";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUABUS;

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

  // 2 Event Bus
  rsrcOffset = 144;
  rsrcBaseName = "SYNC";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUSYNC;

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

  // 2 Scope Test Point
  rsrcOffset = 146;
  rsrcBaseName = "STP";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUSTP;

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

  // 3 TMU
  rsrcOffset = 148;
  rsrcBaseName = "TMU";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUTMU;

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

  // IDPROM I2C
  rsrcOffset = 152;
  rsrcBaseName = "I2CID";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUI2CID;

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

  // User I2C
  rsrcOffset = 153;
  rsrcBaseName = "I2C";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUI2C;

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

  // SPI
  rsrcOffset = 154;
  rsrcBaseName = "SPI";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUSPI;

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

  // RegBus
  rsrcOffset = 155;
  rsrcBaseName = "IO";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUIO;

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

  // DC Calibration Bus
  rsrcOffset = 156;
  rsrcBaseName = "CAL";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_SDUCAL;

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

TEST(LoadBoardHandlerSet)
{
    if(!isSim())
	return;

  std::cout << "Running Load Board Handler Set test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;

  // Constants common to all LoadBoardHandler Instruments
  const string parentName   ("LTXC");
  const string instName     ("NotPresent");
  const string instIdname   ("LoadBoardHandler");
  const string partName     ("LoadBoardHandler");
  const string factoryName  ("LTXC_LoadBoardHandler");
  const string fullName     ("LTXC_LoadBoardHandler");

  const int rsrcSize = 1;
  const int resourceSpaceSize = 0; // FIXME this looks wrong
  // const int segId = 1; // FIXME

  bool hwAccessOk = false;
  const string stateString("Configured");

  // Slot specific values
  struct SlotValues {
    int slot;
    string slotStr;
    string indexName;
    string pathName;
    string partNum;
    string variation;   // Equivalent to FlashHeader.version
    string fullRev;     // derived from (version.revision)
    string revision;    // Equivalent to FlashHeader.revision
    string serialNum;   // Optional field in user_config (parser does not read it?)
    // comment, uniqueId not tested.
  } slotVals[numInstrs] =
//                                                                                   
//                                                                                         serialNum
// slot slotStr    indexName     pathName                 partNum        var   fullRev  rev    |
// ---- --------   ------------- ---------------------    -------------  ----  -------  ----  ---
 {{240, "Slot240", "LBRD_ITEM0", "NotPresent:LBRD_ITEM0", "",            "01", "01.AA", "AA", "" },
  {241, "Slot241", "LBRD_ITEM1", "NotPresent:LBRD_ITEM1", "",            "01", "01.AA", "AA", "" },
  {242, "Slot242", "LBRD_ITEM2", "NotPresent:LBRD_ITEM2", "",            "01", "01.AA", "AA", "" },
  {243, "Slot243", "LBRD_ITEM3", "NotPresent:LBRD_ITEM3", "",            "01", "01.AA", "AA", "" },
  {244, "Slot244", "LBRD_ITEM4", "NotPresent:LBRD_ITEM4", "",            "01", "01.AA", "AA", "" }};

  // Test all LoadBoardHandler Instruments
  Core::Resource LoadBoardHandlerRsrc(partName, &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(numInstrs, LoadBoardHandlerRsrc.getArraySize());  // 1 resource per instrument * #instruments

  Core::Resource AllLoadBoardRsrc("LoadBoard", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid); // Loadboard Rsrc should always be valid.
  CHECK_EQUAL(true, AllLoadBoardRsrc.empty()); // Loadboard Rsrc is empty with no loadboard installed.

  // Test the individual LoadBoardHandler Instruments
  for (int i=0; i<numInstrs; ++i) {

    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(rsrcSize, rsrc.getArraySize());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());

    Core::Instrument &inst = rItr.getInstrument();

    const Core::InstrumentInfo      &instrInfo    = inst.getInstrInfo();
    const Core::IdEeprom            &idEeprom     = inst.getIdEeprom();
    const Core::InstrumentHistory   &instrHist    = inst.getInstrHistory();
    const Core::Eeprom              &calStorage   = inst.getCalStorage();
    const Core::InstrumentBusSM     &bus          = inst.getBus();
    // const Core::RegisterBus         &registerBus  = inst.getRegisterBus(segId); // FIXME
    // const Core::ResourceItem        &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called
    CommonSys::LoadBoard::HwInterface &hwInterface = static_cast<CommonSys::LoadBoard&>(inst).getHwInterface();

    const Core::InstrumentId        &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo  &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId          &resourceId   = instrInfo.getRsrcId();

    // Check values common to all instruments
    CHECK_EQUAL(instName,           inst.getName());
    CHECK_EQUAL(factoryName,        inst.getFactoryName());
    CHECK_EQUAL(stateString,        inst.getStateString(hwAccessOk));
    CHECK_EQUAL(resourceSpaceSize,  inst.getResourceSpaceSize());

    CHECK_EQUAL(fullName,           instrInfo.getName());

    CHECK_EQUAL(inst.getBaseRsrc(), instrInfo.getBaseRsrc());

    CHECK_EQUAL(parentName,         instrumentId.parentName());
    CHECK_EQUAL(instIdname,         instrumentId.getName());
    CHECK_EQUAL(fullName,           instrumentId.getFullName());
    CHECK_EQUAL(partName,           instrumentId.partName());

    CHECK_EQUAL(false,              hwInterface.isLbrdPresent(hwc));
    CHECK_EQUAL(false,              hwInterface.isHvAuthorized(hwc));

    // Check slot specific values
    CHECK_EQUAL(slotVals[i].slot,         rItr.getSlotId());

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

TEST(TestSpiBusIO)
{
    if(!isSim())
        return;

    std::cout << "Running I2c/SpiBus alignment test using loadboard interface." << std::endl;

    Core::Resource lbrdHdlr("LoadBoardHandler");
    if (lbrdHdlr.empty()) return;

    Core::Instrument &inst(lbrdHdlr.getFirstResourceItem().getInstrument());
    CommonSys::LoadBoard::HwInterface &hwIf(static_cast<CommonSys::LoadBoard&>(inst).getHwInterface());

    Core::HWContext hwc;

    unsigned char testBuf[256];
    {
        Core::SPI_Bus &spi(hwIf.spiBus());
        Cosmos::Mutex::Lock lock(spi.getMutex());
        spi.init(hwc, 5);
        for(int i(0); i < 8; ++i) {
            spi.read (hwc, &testBuf[i], 64);
            spi.write(hwc, &testBuf[i], 64);
        }
        spi.disable(hwc);
    }

    {
        Core::I2C_Bus &i2c(hwIf.i2cBus());
        Cosmos::Mutex::Lock lock(i2c.getMutex());
        i2c.init(hwc, i2c.S400k);
        for(int i(0); i < 8; ++i) {
            i2c.read (hwc, &testBuf[i], 64, false, false);
            i2c.write(hwc, &testBuf[i], 64, false, false);
        }
        i2c.disable(hwc);
    }
}
//----------------------------------------------------------------------------
