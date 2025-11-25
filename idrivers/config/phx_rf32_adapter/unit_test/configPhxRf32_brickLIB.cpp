//-----------------------------------------------------------------------------
// configPhxRf32_brickLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h" // To be able to print SimRegtable structure
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "xseries_rf32_brick/RF32_BRICKGlobals.h"

using namespace LTXC;
using namespace std;

namespace {
  void ConstructUnNumberedResource(const std::vector<int>& baseRsrcVec,
                                   const int numRsrc,
                                   Cosmos::BitMask &bitMask) {
    std::vector<int>::const_iterator baseRsrcVecIter;
    for (baseRsrcVecIter = baseRsrcVec.begin(); baseRsrcVecIter < baseRsrcVec.end(); ++baseRsrcVecIter) {
      for (int rsrcNum=0; rsrcNum < numRsrc; ++rsrcNum) {
        bitMask += *baseRsrcVecIter + rsrcNum;
      }
    }
  }

  void ConstructNumberedResource(const std::string &rsrcBaseName,
                                 const int slotNum,
                                 const int baseRsrc,
                                 int rsrcChn,
                                 const int maxChannelsPerBoard,
                                 Cosmos::BitMask &bitMask,
                                 std::string &name) {
    bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcChn);
	if ( ( slotNum % 2 ) == 0 )
	{
		name = Phoenix::PHXResourceHelper::getSlotChannelSyntax( (rsrcChn * 2) + 1, slotNum, rsrcBaseName );
	}
	else
	{
		name = Phoenix::PHXResourceHelper::getSlotChannelSyntax( (rsrcChn + 1) * 2, slotNum, rsrcBaseName );
	}
  }
}

TEST(configPhxRf32sDisplay)
{
  std::cout << "Running RF32 Instruments Display test...\n\n"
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

TEST(configPhxRf32s)
{
  std::cout << "Running RF32 Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeId[2] = {-1, -1}; // adapter and brick

  // Constants common to all RF32 Instruments
  const string parentName ("LTXC");

  const int segId0 = 0;
  const int segId1 = 1;

  // const string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const std::string stateString("Configured");

  // Slot specific values
  const int numInstrs = 3;
  struct SlotValues {
    bool isBrick;
    int slot;
    std::string slotStr;
    std::string indexName;
    std::string pathName;
    std::string partNum;
	string variation;   // Equivalent to FlashHeader.version
    string fullRev;     // derived from (version.revision)
    string revision;    // Equivalent to FlashHeader.revision
    string serialNum;   // Optional field in user_config
    // comment, uniqueId not tested.
  } slotVals[numInstrs] = {
//                                                                                                         serialNum
//                                                                                               full           ^ 
// isBrick slot slotStr   indexName       pathName                        partNum     var     rev    rev    ^ 
//  ------ ---- --------  -------------  -----------------------------   ----------  ----  -------  ----  -^-
    {false,  1, "Slot1",  "IMA0_Slot1",  "PHX_RF32_ADAPTER:IMA0_Slot1",  "979-1382", "20", "20.BB", "BB", "0" },
    {true,  20, "Slot20", "IMA0_BRICK0", "RF32_BRICK:IMA0_BRICK0",       "979-1259", "00", "00.AA", "AA", "0" },
    {true,  21, "Slot21", "IMA0_BRICK1", "RF32_BRICK:IMA0_BRICK1",       "979-1259", "00", "00.AA", "AA", "0" },
// NO SUPPORT
//    {false, 50, "Slot50", "IMA1_Slot18",      "PHX_RF32_ADAPTER:IMA1_Slot18", "979-1382", "00", "00.CC", "CC", "0" },
//    {true,  52, "Slot52", "IMA1_RF32_BRICK0", "RF32_BRICK:IMA1_RF32_BRICK0",  "979-1259", "00", "00.AA", "AA", "0" },
//    {true,  53, "Slot53", "IMA1_RF32_BRICK1", "RF32_BRICK:IMA1_RF32_BRICK1",  "979-1259", "00", "00.AA", "AA", "0" }
        };

  // Test all RF32 Instruments
  Core::Resource AllRf32AdapterRsrc("PHX_RF32_ADAPTER", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(6, AllRf32AdapterRsrc.getNumResourceItems()); // 2 adapters, 1 seg rsrcs per adapter
  Core::Resource AllRf32Rsrc("RF32", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(MAX_CHANNELS_PER_RF32_BRICK * 2, AllRf32Rsrc.getNumResourceItems());

  std::set<int> instrItemIdSet;
  // Test the individual RF32 Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    bool isBrick(slotVals[i].isBrick);
    int const instRsrcSize((isBrick) ? MAX_RESOURCES_PER_BOARD_RF32 : 6);
    int const instRsrcSpaceSize(~31 & ((instRsrcSize % 32) ? (instRsrcSize + 32) : instRsrcSize));
    CHECK_EQUAL(instRsrcSize, rsrc.getNumResourceItems());

#if 0
	printf( "\t ######  instr %2d : isBrick %2d  rsrcSize %2d  rsrcSpace %2d\n", i, isBrick, instRsrcSize, instRsrcSpaceSize );
#endif

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());

    Core::Instrument &inst(rItr.getInstrument());

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
    const Core::RegisterBus        &registerBus0 = inst.getRegisterBusByIndex(segId0);
    if (!isBrick)
      const Core::RegisterBus      &registerBus1 = inst.getRegisterBusByIndex(segId1);

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

#if 0
	printf( "\t ####   Instrument %s  : var %s\n", inst.getName().c_str(), inst.getInstrInfo().getId().variationId().c_str() );
#endif

    //const Core::JTagDevice        *bijTagDevice  = bifpga.jTagDevice();
    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

    // Check values common to all instruments
    CHECK_EQUAL((isBrick) ? "RF32_BRICK" : "PHX_RF32_ADAPTER", inst.getName());
    CHECK_EQUAL((isBrick) ? "LTXC_RF32_BRICK" : "LTXC_PHX_RF32_ADAPTER", inst.getFactoryName());
    CHECK_EQUAL(stateString, inst.getStateString(hwAccessOk));
    CHECK_EQUAL((isBrick) ? instRsrcSpaceSize : 6, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId, inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL((isBrick) ? "LTXC_RF32_BRICK" : "LTXC_PHX_RF32_ADAPTER", instrInfo.getName());
    if (instrTypeId[isBrick] == -1)
      instrTypeId[isBrick] = instrInfo.getInstrTypeId();
    else
      CHECK_EQUAL(instrTypeId[isBrick], instrInfo.getInstrTypeId());

    CHECK_EQUAL(inst.getBaseRsrc(), instrInfo.getBaseRsrc());

    CHECK_EQUAL((!isBrick) ? 6225920 : 0, calStorage.getSize());
    CHECK_EQUAL((!isBrick) ? "CalData" : "NullEeprom", calStorage.getName());

    // FIXME test idEeprom
	unsigned int histSpace;
	instrHist.remainingSpace(hwc, &histSpace);
    CHECK_EQUAL((!isBrick) ? 2097152 : 0, histSpace);

    CHECK_EQUAL(true, bus.isAlive(hwc));

    // FIXME test registerBus0
    // FIXME test registerBus1

    if (isBrick) { // no module on PHX_RF32_ADAPTER
      std::string const moduleName("RF32_BRICK");
      Core::InstrumentModule &module   = inst.getModule(moduleName);
      Core::ResourceId const &rscIdMod = module.getRsrcId();
      Cosmos::BitMask const &rsrcList  = module.getRsrcList();
      CHECK_EQUAL(inst.getBaseRsrc(), module.getBaseRsrc());
      CHECK_EQUAL(false,              module.validId(hwc));
      CHECK_EQUAL(true,               module.isAlive(hwc));
      CHECK_EQUAL(moduleName,         module.getName());
    }

    CHECK_EQUAL(parentName, instrumentId.parentName());
    CHECK_EQUAL((isBrick) ? "RF32_BRICK" : "PHX_RF32_ADAPTER", instrumentId.getName());
    CHECK_EQUAL((isBrick) ? "LTXC_RF32_BRICK" : "LTXC_PHX_RF32_ADAPTER", instrumentId.getFullName());
    CHECK_EQUAL((isBrick) ? "RF32_BRICK" : "PHX_RF32_ADAPTER", instrumentId.partName());

    CHECK_EQUAL(0, histList.size());

    // Check slot specific values
    CHECK_EQUAL(slotVals[i].slot, rItr.getSlotId());

    // Make sure the instrument id is unique for each installed board (no need to compare with slotVals[i].instrItemId);
    CHECK(instrItemIdSet.find(instrInfo.getInstrItemId()) == instrItemIdSet.end());
    instrItemIdSet.insert(instrInfo.getInstrItemId());
    CHECK_EQUAL(slotVals[i].indexName,   instrInfo.getIndexName());
    CHECK_EQUAL(slotVals[i].pathName,    instrInfo.getPathName());
    CHECK_EQUAL(slotVals[i].slot,        instrInfo.getSlotId());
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

TEST(configPhxRf32UnNumberedResources)
{
  std::cout << "Running RF32 Instrument Un-Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get RF32 base resource values
  Core::Resource RF32Rsrc("RF32_BRICK", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(RF32Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  // 2 RF32 Channels, 16 resources
  bitMask.clear();
  maxChannelsPerBoard = MAX_RESOURCES_PER_BOARD_RF32;
  ConstructUnNumberedResource(baseRsrcVec, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, RF32Rsrc.constructMask());
}

TEST(configPhxRf32NumberedResources)
{
  std::cout << "Running RF32 Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int maxChannelsPerBoard;
  std::string name;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get RF32 base resource values
  Core::Resource slot20Rsrc("Slot20", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("RF32_BRICK", slot20Rsrc.getInstrument().getName());
  slotRsrcMap[20] = slot20Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot21Rsrc("Slot21", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("RF32_BRICK", slot21Rsrc.getInstrument().getName());
  slotRsrcMap[21] = slot21Rsrc.getInstrument().getBaseRsrc();

	// NO SUPPORT
  //Core::Resource slot52Rsrc("Slot52", &rsrcValid);
  //CHECK(rsrcValid);
  //CHECK_EQUAL("RF32_BRICK", slot52Rsrc.getInstrument().getName());
  //slotRsrcMap[52] = slot52Rsrc.getInstrument().getBaseRsrc();

	// NO SUPPORT
  //Core::Resource slot53Rsrc("Slot53", &rsrcValid);
  //CHECK(rsrcValid);
  //CHECK_EQUAL("RF32_BRICK", slot53Rsrc.getInstrument().getName());
  //slotRsrcMap[53] = slot53Rsrc.getInstrument().getBaseRsrc();

  // 2 RF32 Channels, 16 resources
  maxChannelsPerBoard = MAX_CHANNELS_PER_RF32_BRICK;
  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    for (int rsrcChn = 0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      ConstructNumberedResource("RF", slotNum, baseRsrc, rsrcChn, maxChannelsPerBoard, bitMask, name);
      Core::Resource rsrc(name, &rsrcValid);
#if 0
	printf( "\t rsrc name %-16s : slot %4d baseRsrc %4d  rsrcChn %4d maxChansPerBoard %3d  bitMask %#08X\n",
			  name.c_str(), slotNum, baseRsrc, rsrcChn, maxChannelsPerBoard, bitMask.str().c_str() );
#endif
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}

TEST(configPhxViperResources)
{
  std::cout << "Running RF32 Instrument Viper Resources test..." << std::endl;

  bool rsrcValid;
  int maxChannelsPerBoard;
  std::string name;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get RF32 base resource values
  Core::Resource slot1Rsrc("Slot1", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("PHX_RF32_ADAPTER", slot1Rsrc.getInstrument().getName());
  slotRsrcMap[1] = slot1Rsrc.getInstrument().getBaseRsrc();

  Core::SlotRsrcIter 	iterSlotRsrcs( slot1Rsrc );
  for ( iterSlotRsrcs.setBegin(); ! iterSlotRsrcs.atEnd(); ++iterSlotRsrcs) 
  {
	  printf( "\t *** Slot number %2d  InstrItem %3d\n", iterSlotRsrcs.getSlotId(), iterSlotRsrcs.getInstrItemId() ); 
  }

  Core::RsrcItemIter 	iterRsrcItem( slot1Rsrc );
  int	numItems = 0;
  for ( iterRsrcItem.setBegin(); ! iterRsrcItem.atEnd(); ++iterRsrcItem, ++numItems) 
  {
#if 0
	  printf( "\t  $$$  Slot number %2d  InstrItem %3d : type name %s  base res %3d resource space %3d : num items %d : name %s\n", 
			  iterRsrcItem.getSlotId(), iterRsrcItem.getInstrItemId(), 
			  iterRsrcItem.currInstrTypeInfo()->getTypeName().c_str(), 
			  iterRsrcItem.currInstrInfo()->getBaseRsrc(), 
			  iterRsrcItem.currInstrInfo()->getInstrBase().getResourceSpaceSize(), 
			  iterRsrcItem.numItems(), iterRsrcItem.getInstrInfo().getName().c_str()); 
#endif
  }
  CHECK_EQUAL( 6, numItems );

  // 2 RF32 Channels, 16 resources
  maxChannelsPerBoard = 6;
  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;

    printf( "\t *** Slot number %2d  Baee Resource %3d\n", slotNum, baseRsrc );
    for (int rsrcChn = 0; rsrcChn < 6; ++rsrcChn) {
	  name  = slot1Rsrc.getName();
	  name += ".DDS_";
	  if ( rsrcChn < 2 ) 		name += "RX";
	  else if ( rsrcChn < 4 ) 	name += "TX";
	  else 						name += "ClkRef";
	  if ( (rsrcChn % 2) == 1 ) name += "2";
	  else 						name += "1";
      bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcChn);
      Core::Resource rsrc(name, &rsrcValid);
	  printf( "\t\t rsrc name %-20s : slot %4d baseRsrc %4d  rsrcChn %4d   maxChansPerBoard %3d  bitMask %s\n",
			  name.c_str(), slotNum, baseRsrc, rsrcChn, maxChannelsPerBoard, bitMask.str().c_str() );
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}
