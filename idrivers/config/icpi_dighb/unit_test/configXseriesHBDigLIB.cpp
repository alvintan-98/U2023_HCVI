/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//-----------------------------------------------------------------------------
// configXseriesDighsbLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include <algorithm>
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "config/icpi_dighb/DIGHBGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"
#include "support_lib/rf_config/RFConfigManager.h"
#include <iomanip>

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
}

TEST(configXseriesHBDigDisplay)
{
  std::cout << "Running HBDig Instruments Display test...\n\n";

  Core::Resource instrRsrcs("_DIGHB"); // Look for all related DIGHB instrument resources, including SlotID.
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

  std::cout<<"DIGHB: "<<sortList.size()<<" related resources: "<<instrRsrcs
           <<std::setfill(' ')<<std::endl;
  for(SortedIds::const_iterator itr(sortList.begin()), etr(sortList.end()); itr != etr; ++itr) 
    std::cout<<"    "<<std::left<<std::setw(len)<<itr->first<<std::right<<" == "<<*itr->second<<std::endl;

  std::cout<< "\nDisplay======================================================" << std::endl;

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

TEST(configXseriesHBDig)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "Running HBDIG Instruments test..." << std::endl;

  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all GX1 Instruments
  std::string const parentName ("LTXC");
  std::string const instName   ("DIGHB");
  std::string const instIdName ("DIGHB");
  std::string const partName   ("DIGHB");
  std::string const factoryName("LTXC_DIGHB");
  std::string const fullName   ("LTXC_DIGHB");
  std::string const calName    ("CalData");
  // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
  const int instRsrcSize(DIGHB::RESOURCES_PER_BOARD);
  int const calStorageSize = 6225920;
  int const histStorageSpace = 2097152;

  const bool hwAccessOk = false;
  const std::string stateString("Configured");

  // Slot specific values
  const int numInstrs = 3;
  struct SlotValues {
    int slot;
    std::string slotStr;
    std::string indexName;
    std::string pathName;
    std::string partNum;
	std::string variation;   // Equivalent to FlashHeader.version
    std::string fullRev;     // derived from (version.revision)
    std::string revision;    // Equivalent to FlashHeader.revision
    std::string serialNum;   // Optional field in user_config
    // comment, uniqueId not tested.
  } slotVals[numInstrs] = {
//
//                                                                          serialNum
//                                                               full           ^    
//  slot slotStr   indexName pathName         partNum     var    rev     rev    ^    
//  ---- --------  --------- ---------------  ----------  ----  -------  ---   -^-   
    {11, "Slot11", "ICpi[0]", "DIGHB:ICpi[0]", "974-1616", "00", "00.03", "03", "0" },
    {12, "Slot12", "ICpi[1]", "DIGHB:ICpi[1]", "974-1616", "00", "00.02", "02", "0" },
    {13, "Slot13", "ICpi[2]", "DIGHB:ICpi[2]", "974-1616", "00", "00.00", "00", "0" }
};

  // Test all DIGHB Instruments
  const char *name = "DIGHB";
  Core::Resource AllHBDigRsrc(name, &rsrcValid);
  std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
  CHECK_EQUAL(true, rsrcValid);
  std::cout << "Checking(name=" << name << ",size=" << AllHBDigRsrc.getArraySize() << ")" << std::endl;
  CHECK_EQUAL(instRsrcSize * numInstrs, AllHBDigRsrc.getArraySize());

  // Test the individual HB Instruments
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
    char const *const regBusNames[] = { "Seg0", "Seg1", "Seg2", "CpiCfgBus", "Plx8604", "CPLD", 0 };
    int jdx(0);
    for (char const *const *nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++jdx) {
      if (jdx < bus.getRegBuses().size()) {
        CHECK_EQUAL(std::string(*nptr), bus.getRegBuses()[jdx]->getName(false));
      }
    }
    CHECK_EQUAL(jdx, bus.getRegBuses().size());

	// Testing information from all InstrumentModules
    int const numModules = 3; // HB seg1,seg2 + CPLD
    struct ModuleValues {
      std::string name; // module name
      int baserRsrc; // module base resource
    } moduleVals[/*numModules*/] =
        {{"SEG1", instBaseRsrc},
         {"SEG2", instBaseRsrc + 2},
         {"DIGHBCPLD", instBaseRsrc}};

    for (int mdx = 0; mdx < numModules; ++mdx) {
      Core::InstrumentModule &module(inst.getModule(moduleVals[mdx].name));
      Core::ResourceId const &rscIdMod(module.getRsrcId());
      Cosmos::BitMask const &rsrcList(module.getRsrcList());
      CHECK_EQUAL(false, module.validId(hwc));
      CHECK_EQUAL(true, module.isAlive(hwc));
      CHECK_EQUAL(moduleVals[mdx].baserRsrc, module.getBaseRsrc());
      CHECK_EQUAL(moduleVals[mdx].name, module.getName());
    }

    // Testing information from all Fpgas
    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
    char const *expFpgas[] = { "CPIn", "DIGHB", "DIGHB", "DIGHBCPLD", "FlashImage", "FlashImage", 0 };

    inst.gatherFpgas(hwc, fpgas, "*");
    for (char const **nptr(&expFpgas[0]); *nptr != 0; ++nptr) {
      Core::Fpga *fpga(0);
      for (Core::FpgaList::iterator itr(fpgas.begin()), iEnd(fpgas.end()); itr != iEnd; ++itr) {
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
        else if (fpga->getName() != "FlashImage")
          CHECK_EQUAL(*nptr, "Has No JTagDevice for Programming");  // Test that will always fail.
      }
    }
    CHECK_EQUAL(0, fpgas.size()); // Verify we have detected all expected FPGA's.

    ++rItr;
    CHECK(rItr.atEnd());
  }
}

TEST(configXseriesHBDigbUnNumberedResources)
{
  std::cout << "Running DIGHB Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxRsrcsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get DIGHB base resource values
  Core::Resource DIGHB_Rsrc("DIGHB", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(DIGHB_Rsrc); !rItr.atEnd(); ++rItr) {
    baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  // 16 resources per board
  rsrcOffset = 0;
  bitMask.clear();
  maxRsrcsPerBoard = DIGHB::RESOURCES_PER_BOARD;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxRsrcsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, DIGHB_Rsrc.constructMask());
}

TEST(configXseriesHBDigNumberedResources)
{
  std::cout << "Running DIGHB Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  //int rsrcOffset;
  int maxChannelsPerBoard;
  std::string name;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  // Get DIGHB base resource values
  Core::Resource slot12Rsrc("Slot12", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("DIGHB", slot12Rsrc.getInstrument().getName());
  slotRsrcMap[12] = slot12Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot11Rsrc("Slot11", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("DIGHB", slot11Rsrc.getInstrument().getName());
  slotRsrcMap[11] = slot11Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot13Rsrc("Slot13", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL("DIGHB", slot13Rsrc.getInstrument().getName());
  slotRsrcMap[13] = slot13Rsrc.getInstrument().getBaseRsrc();

  // Done checking all the simConfig DIGHB instruments exist.
  int numFound(0); // Verify they are registered to the RfSystem::HwConfigTable as DIG instruments.
  const Core::InstrumentList &iList(RFSystem::HwConfigTable::get().getRegisteredInstruments(Cosmos::PooledString("DIG")));
  for(unsigned int i(0); i< iList.size(); ++i) 
      if (slotRsrcMap.find(iList[i]->getSlotId()) != slotRsrcMap.end()) 
          numFound++;
  CHECK(numFound == slotRsrcMap.size());

  // 2 DIGHB Channels, 2 resources
  //rsrcOffset = 0;
  maxChannelsPerBoard = DIGHB::CHANNELS_PER_BOARD;
  const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );

  Cosmos::BitMask bitMask;
  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      name = Xseries::XSResourceHelper::getSlotChannelSyntax( rsrcChn + 1, slotNum, "DIG");
      bitMask.clear();
      bitMask += baseRsrc + rsrcChn;
      Core::Resource rsrc(name, &rsrcValid);
#if 0
		std::cout << slotNum << ", " << baseRsrc << ": " << rsrcChn << ", " << name << ", " << rsrc << ", " << rsrcValid << std::endl;
#endif
      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }

    for (int jnum(10); jnum<26; jnum++) { // Check for RFConnectionMap Jnumbers
        name = "DIGHB"+std::to_string(slotNum)+"_J"+std::to_string(jnum);
        Core::Resource rsrc(name, &rsrcValid);
#if 0
		std::cout << slotNum << ", " << baseRsrc << ": " << name << ", " << rsrc << ", " << rsrcValid << std::endl;
#endif
        CHECK(rsrcValid);
    }
  }
}
