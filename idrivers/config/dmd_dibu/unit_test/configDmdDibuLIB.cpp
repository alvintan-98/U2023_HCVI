//-----------------------------------------------------------------------------
// configDmdDibuLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include "config/infrastructures/DmdInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "config/infrastructures/DmdInfrastruc/globals/DmdResourceHelper.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "UTLDMDGlobals.h"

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
#if 0
    name = rsrcBaseName;
    name += boost::lexical_cast<std::string>(Diamond::DMDResourceHelper::system2userChannel(rsrcChn, slotNum, maxChannelsPerBoard, 1));
#else
	name = Diamond::DMDResourceHelper::getSlotChannelSyntax( rsrcChn + 1, slotNum, rsrcBaseName);
#endif
  }
}

TEST(configDmdDibusDisplay)
{
  std::cout << "Running DIBU Instruments Display test...\n\n"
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
  }
}

TEST(configDmdDibus)
{
  std::cout << "Running DIBU Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeId = -1;

  const int instRsrcSize(MAX_CHANNELS_PER_BOARD_DIBUCBIT +
                     MAX_CHANNELS_PER_BOARD_DIBUP5V +
                     MAX_CHANNELS_PER_BOARD_DIBUN5V +
                     MAX_CHANNELS_PER_BOARD_DIBUR5V +
                     MAX_CHANNELS_PER_BOARD_DIBUP12V +
                     MAX_CHANNELS_PER_BOARD_DIBUF24V +
                     MAX_CHANNELS_PER_BOARD_DIBUSPI +
                     MAX_CHANNELS_PER_BOARD_DIBUI2C +
                     MAX_CHANNELS_PER_BOARD_DIBUCAL +
                     MAX_CHANNELS_PER_BOARD_DIBUSYSTRIGIN +
                     MAX_CHANNELS_PER_BOARD_DIBUSYSTRIGOUT);
  // const string pogoId(""); // FIXME When is Instrument::insertPogoMap called?
  const bool hwAccessOk = false;

  // Slot specific values
  const int numInstrs = 1;
  struct SlotValues {
    int slot;
    string slotStr;
    string indexName;
    string pathName;
    string partNum;
    string variation;
    string revision;
    string fullRev;
    string serialNum;
    // comment, uniqueId not simulated
  } slotVals[numInstrs] = {
    { 9, "Slot9", "Slot9", "DMD_DIBU:Slot9", "671-7045", "09", "AA", "09.AA", "0" }};

  // Test all DIBU Instruments
  Core::Resource AllDibuRsrc("DMD_DIBU", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(instRsrcSize * numInstrs, AllDibuRsrc.getNumResourceItems());

  std::set<int> instrItemIdSet;
  // Test the individual DIBU Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getNumResourceItems());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
	Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
    Core::InstrumentModule         &module       = inst.getModule("DIBU");

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::ResourceId         &rscIdMod     = module.getRsrcId();
    const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL("DMD_DIBU", inst.getName());
    CHECK_EQUAL("LTXC_DMD_DIBU", inst.getFactoryName());
    CHECK_EQUAL("Configured", inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL("LTXC_DMD_DIBU", instrInfo.getName());
    if(instrTypeId == -1)
        instrTypeId = instrInfo.getInstrTypeId();
    else
        CHECK_EQUAL(instrTypeId, instrInfo.getInstrTypeId());

    CHECK_EQUAL(inst.getBaseRsrc(), instrInfo.getBaseRsrc());
    CHECK_EQUAL(inst.getBaseRsrc(), module.getBaseRsrc());

    CHECK_EQUAL(0, calStorage.getSize());
    CHECK_EQUAL("NullEeprom", calStorage.getName());

    // No test for IdEeprom, other than it exists.
	//  It only contains 1 method Id extraction which must work for instrument existence on the system.

    CHECK_EQUAL(0, instrHist.remainingSpace(hwc));

    CHECK_EQUAL(true,              bus.isAlive(hwc));

    // Test registerBus entries.
	const char *regBusNames[] = { "DmdBus", "Plx9656", "DmdCfgBus", 0 };
	int j(0);
	for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
		if (j < bus.getRegBuses().size())
			CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
	CHECK_EQUAL(j, bus.getRegBuses().size());

    CHECK_EQUAL(false,             module.validId(hwc));
    CHECK_EQUAL(true,              module.isAlive(hwc));
    CHECK_EQUAL("DIBU", module.getName());

    CHECK_EQUAL("LTXC", instrumentId.parentName());
    CHECK_EQUAL("DMD_DIBU", instrumentId.getName());
    CHECK_EQUAL("LTXC_DMD_DIBU", instrumentId.getFullName());
    CHECK_EQUAL("DMD_DIBU", instrumentId.partName());

    CHECK_EQUAL(0, histList.size());

	Core::FpgaList fpgas; // Verify all expected FPGAs are available and NOT programmable.
	const char *expFpgas[] = { "DIBU_BI", "DIBU_IC", 0 };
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
			CHECK_EQUAL(jDev, ((void*)0));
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

TEST(configDmdDibuUnNumberedResources)
{
  std::cout << "Running DIBU Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get DIBU base resource values
  Core::Resource DIBU_Rsrc("DMD_DIBU", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(DIBU_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  // cbits
#if 0
  Core::Resource CBIT_Rsrc("DIBUCBIT", &rsrcValid);
#else
  Core::Resource CBIT_Rsrc("Slot9.CBIT", &rsrcValid);
#endif
  CHECK(rsrcValid);
  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DIBUCBIT;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, CBIT_Rsrc.constructMask());

  // power supplies
#if 0
  Core::Resource P5V_Rsrc("DIBUP5V", &rsrcValid);
#else
  Core::Resource P5V_Rsrc("Slot9.P5V", &rsrcValid);
#endif
  CHECK(rsrcValid);
  rsrcOffset += MAX_CHANNELS_PER_BOARD_DIBUCBIT;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DIBUP5V;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, P5V_Rsrc.constructMask());

#if 0
  Core::Resource N5V_Rsrc("DIBUN5V", &rsrcValid);
#else
  Core::Resource N5V_Rsrc("Slot9.N5V", &rsrcValid);
#endif
  CHECK(rsrcValid);
  ++rsrcOffset;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DIBUN5V;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, N5V_Rsrc.constructMask());

#if 0
  Core::Resource R5V_Rsrc("DIBUR5V", &rsrcValid);
#else
  Core::Resource R5V_Rsrc("Slot9.R5V", &rsrcValid);
#endif
  CHECK(rsrcValid);
  ++rsrcOffset;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DIBUR5V;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, R5V_Rsrc.constructMask());

#if 0
  Core::Resource P12V_Rsrc("DIBUP12V", &rsrcValid);
#else
  Core::Resource P12V_Rsrc("Slot9.P12V", &rsrcValid);
#endif
  CHECK(rsrcValid);
  ++rsrcOffset;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DIBUP12V;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, P12V_Rsrc.constructMask());

#if 0
  Core::Resource F24V_Rsrc("DIBUF24V", &rsrcValid);
#else
  Core::Resource F24V_Rsrc("Slot9.F24V", &rsrcValid);
#endif
  CHECK(rsrcValid);
  ++rsrcOffset;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DIBUF24V;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, F24V_Rsrc.constructMask());

#if 0
  Core::Resource SPI_Rsrc("DIBUSPI", &rsrcValid);
#else
  Core::Resource SPI_Rsrc("Slot9.SPI", &rsrcValid);
#endif
  CHECK(rsrcValid);
  ++rsrcOffset;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DIBUSPI;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, SPI_Rsrc.constructMask());

#if 0
  Core::Resource I2C_Rsrc("DIBUI2C", &rsrcValid);
#else
  Core::Resource I2C_Rsrc("Slot9.I2C", &rsrcValid);
#endif
  CHECK(rsrcValid);
  ++rsrcOffset;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DIBUI2C;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, I2C_Rsrc.constructMask());

#if 0
  Core::Resource CAL_Rsrc("DIBUCAL", &rsrcValid);
#else
  Core::Resource CAL_Rsrc("Slot9.CAL", &rsrcValid);
#endif
  CHECK(rsrcValid);
  ++rsrcOffset;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DIBUCAL;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, CAL_Rsrc.constructMask());
}

TEST(configDmdDibuNumberedResources)
{
  std::cout << "Running DIBU Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
  std::string instrName("DMD_DIBU");
  std::string name;
  std::string rsrcBaseName;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get DIBU base resource values
  Core::Resource slot9Rsrc("Slot9", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot9Rsrc.getInstrument().getName());
  slotRsrcMap[9] = slot9Rsrc.getInstrument().getBaseRsrc();

  // DIBU Channels
  rsrcOffset = 0;
  rsrcBaseName = "Slot9.CBIT";
  maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_DIBUCBIT;

  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int dibuSlot = slotNum / 10;
    int baseRsrc = (*slotRsrcMapItr).second;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      ConstructNumberedResource(rsrcBaseName, dibuSlot, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name);
      Core::Resource rsrc(name, &rsrcValid);
#if 0
		std::cout << slotNum << ", " << baseRsrc << ": " << rsrcChn << ", " << name << ", " << rsrc << ", " << rsrcValid << std::endl;
#endif
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}
