/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "UnisonDriver.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/phx_hcvi/HCVIGlobals.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/i2c/I2cBus.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include <boost/lexical_cast.hpp>
#include <iomanip>
#include <map>
#include <vector>
#include "unit_test/LtxUtso.h" // must include after boost/lexical_cast.hpp otherwise compile error, TODO need root cause

using namespace LTXC;
using namespace LTXC::PHX_HCVI;

TEST(configPhxHcviDisplay)
{
  std::cout << "Running HCVI Instruments Display test...\n\n";

  Core::Resource instrRsrcs("_PHX_HCVI");     // Look for all HCVI related resources, including SlotID.
  instrRsrcs += Core::Resource("_PHX_HCVI_EMUL");		 // Look for all related HCVI_EMUL instrument resources, including SlotID.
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

  std::cout<<"HCVI: "<<sortList.size()<<" related resources: "<<instrRsrcs
           <<std::setfill(' ')<<std::endl;
  for(SortedIds::const_iterator itr(sortList.begin()), etr(sortList.end()); itr != etr; ++itr) 
    std::cout<<"    "<<std::left<<std::setw(len)<<itr->first<<std::right<<" == "<<*itr->second<<std::endl;

  std::cout<< "\nDisplay======================================================" << std::endl;

  Core::HWContext hwc;
  Core::Resource allRsrcs("AllSystemResources");

  CHECK_EQUAL(Core::TesterBusIf().getSystemConfiguratorName(), "PHX");

  Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Normal);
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
    // TODO workaround: THCTL3 displayConfig(Core::ConfigDisplay::Raw) inf loop print port extended info (> 0xff)
    inst.displayConfig(hwc, std::cout, (instrRsrcs.contains(rItr.getFirstResourceItem())) ? (Core::ConfigDisplay::Flags)0xffff : Core::ConfigDisplay::AllInfo, "  ");
  }

  std::cout << "\n******* RegBus by type display:" << std::endl;
  for (Core::InstrTypeRsrcIter rItr(instrRsrcs); !rItr.atEnd(); ++rItr) {
    const Core::InstrumentTypeInfo &tInfo(rItr.getInstrTypeInfo());
    const Core::Instrument &inst(Core::SlotRsrcIter(*rItr).getInstrument());
    const Core::InstrumentBusSM::RegBusTable &rbTbl(inst.getBus().getRegBuses());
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
  std::cout<<std::endl;
}

TEST(configPhxHcvi)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "\nRunning HCVI Instruments test..." << std::endl;

  bool rsrcValid;
  int instrTypeId = -1;

  // Constants common to all HCVI Instruments
  const std::string parentName ("LTXC");
  const std::string calName    ("CalData");

  const int instRsrcSize(PHX_HCVI::NUM_RESOURCES_PER_BOARD_HCVI);
  const int calStorageSize = 6225920;
  const int histStorageSpace = 2097152;

  const bool hwAccessOk = false;
  const std::string stateString("Configured");

  // Slot specific values
  const int numInstrs = 4;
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
  //slot slotStr   indexName      pathName                 partNum     var   fullrev  rev   SN 
  //---- --------  -----------    ----------------------   ----------  ----  -------  ---   ---
    { 3, "Slot3",  "IMA0_Slot3",  "PHX_HCVI:IMA0_Slot3",  "979-2046", "01", "01.GA", "GA", "0" },
    {33, "Slot33", "IMA1_Slot1",  "PHX_HCVI:IMA1_Slot1",  "979-2046", "02", "02.ZA", "ZA", "0" },
    {34, "Slot34", "IMA1_Slot2",  "PHX_HCVI:IMA1_Slot2",  "979-2046", "05", "05.ZB", "ZB", "0" },
    { 4, "Slot4",  "IMA0_Slot4",  "PHX_HCVI_EMUL:IMA0_Slot4",  "979-2046", "10", "10.GA", "GA", "0" }};

  // Test all HCVI Instruments
  Core::Resource AllHcviRsrc(PHX_HCVI::UTL_HWTYPE_HCVI, &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  CHECK_EQUAL(instRsrcSize * numInstrs, AllHcviRsrc.getNumResourceItems());

  std::set<int> instrItemIdSet;
  // Test the individual HCVI Instruments
  for (int i=0; i<numInstrs; ++i) {
    bool isHCVIEmul(slotVals[i].pathName.find("PHX_HCVI_EMUL") != std::string::npos);
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL(instRsrcSize, rsrc.getNumResourceItems());

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
    Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());
    std::cout<<inst<<std::endl;
    std::cout<<" Slot:"<<inst.getSlotId()
             <<", NumModules="<<inst.getModules().size()
             <<", NumRegBus="<<inst.getBus().getRegBuses().size()
             <<", BaseRsrc="<<inst.getBaseRsrc()
             <<", NumRsrcs="<<inst.getResourceItemList().size()-1 // Subtract slotItem for display.
             <<", RsrcId:"<<inst.getRsrcId()
             <<std::endl;
    for(int j(0); j < inst.getModules().size(); ++j) { 
      const Core::InstrumentModule &mod(*inst.getModules()[j]);
      std::cout<<" Mod:"<<mod.getName()
               <<", BaseRsrc="<<mod.getBaseRsrc()
               <<", NumRsrcs="<<mod.getRsrcId().getMask().numBits()
               <<", RsrcId:"<<mod.getRsrcId()
               <<std::endl;
    }
    for(int j(0); j < inst.getBus().getRegBuses().size(); ++j) { 
      const Core::RegisterBus &bus(*inst.getBus().getRegBuses()[j]);
      std::cout<<" Bus:"<<bus.getName(false)
               <<", BaseRsrc="<<bus.getBaseRsrc()
               <<", RsrcId:"<<bus.getRsrcId()
               <<std::endl;
    }
    std::cout << " I2CBuses: ";
    for(int j(0); j < inst.getBus().getI2cBuses().size(); ++j) {
      const Core::I2C_Bus &i2cbus(*inst.getBus().getI2cBuses()[j]);
      std::cout << i2cbus.name() << ",";
    }
    std::cout << std::endl;

    // Testing information from all instruments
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
    if (isHCVIEmul) {
      CHECK_EQUAL(PHX_HCVI::UTL_BOARD_NAME_HCVI_EMUL, inst.getName());
      CHECK_EQUAL(PHX_HCVI::UTL_BOARD_FULLNAME_HCVI_EMUL, inst.getFactoryName());
    }
    else {
      CHECK_EQUAL(PHX_HCVI::UTL_BOARD_NAME_HCVI, inst.getName());
      CHECK_EQUAL(PHX_HCVI::UTL_BOARD_FULLNAME_HCVI, inst.getFactoryName());
    }
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    // RESOURCES_SPACE_SIZE_PER_SEGMENT_HCVI(8) * NUM_SEGMENTS_PER_BOARD_HCVI(2)
    CHECK_EQUAL(PHX_HCVI::RESOURCES_SPACE_SIZE_PER_SEGMENT_HCVI*NUM_SEGMENTS_PER_BOARD_HCVI, inst.getResourceSpaceSize());

    if (isHCVIEmul) {
      CHECK_EQUAL("LTXC_PHX_HCVI_EMUL", instrInfo.getName());
      CHECK_EQUAL("LTXC_PHX_HCVI_EMUL", inst.getMarketingName());
    }
    else {
      CHECK_EQUAL("LTXC_PHX_HCVI", instrInfo.getName());
      CHECK_EQUAL("LTXC_PHX_HCVI", inst.getMarketingName());
    }
    if(instrTypeId == -1)
      instrTypeId = instrInfo.getInstrTypeId();
    else if (!isHCVIEmul)
      CHECK_EQUAL(instrTypeId, instrInfo.getInstrTypeId());

    CHECK_EQUAL(inst.getBaseRsrc(), instrInfo.getBaseRsrc());

    CHECK_EQUAL(calStorageSize,    calStorage.getSize());
    CHECK_EQUAL(calName,           calStorage.getName());

    // No test for IdEeprom, other than it exists.
    //  It only contains 1 method Id extraction which must work for instrument existence on the system.
    unsigned int histSpace;
    instrHist.remainingSpace(hwc, &histSpace);
    CHECK_EQUAL(histStorageSpace, histSpace);

    CHECK_EQUAL(true,              bus.isAlive(hwc));

    // Test registerBus entries.
    std::list<std::string> regBusNames;
    std::list<std::string> i2cBusNames;

    if (isHCVIEmul) {
      std::list<std::string> regBusNamesHCVIEmul = {"Seg0", "Seg1", "Seg2", "CpiCfgBus", "Plx8724"};
      std::list<std::string> i2cBusNamesHCVIEmul = {"CpiId", "CpiB1", "CpiB2", "VicI2cSeg1", "VicI2cSeg2"};
      regBusNames = regBusNamesHCVIEmul;
      i2cBusNames = i2cBusNamesHCVIEmul;
    }
    else {
      std::list<std::string> regBusNamesHCVI = { "Seg0", "Seg1", "Seg2", "CpiCfgBus"};
      std::list<std::string> i2cBusNamesHCVI = {"CpiId", "CpiB1", "CpiB2", "VicI2cSeg1"};
      regBusNames = regBusNamesHCVI;
      i2cBusNames = i2cBusNamesHCVI;      
    }

    int j(0);
    for(auto it = regBusNames.begin(); it != regBusNames.end(); ++it, ++j) 
      if (j < bus.getRegBuses().size())
        CHECK_EQUAL(*it, bus.getRegBuses()[j]->getName(false));
    CHECK_EQUAL(j, bus.getRegBuses().size());

    // Test i2c entries.
    j = 0;
    for (auto it = i2cBusNames.begin(); it != i2cBusNames.end(); ++it, ++j)
      if (j < bus.getI2cBuses().size())
        CHECK_EQUAL(*it, bus.getI2cBuses()[j]->name());
    CHECK_EQUAL(j, bus.getI2cBuses().size());

    CHECK_EQUAL(parentName,        instrumentId.parentName());
    if (isHCVIEmul) {
      CHECK_EQUAL(PHX_HCVI::UTL_BOARD_NAME_HCVI_EMUL, instrumentId.getName());
      CHECK_EQUAL(PHX_HCVI::UTL_BOARD_FULLNAME_HCVI_EMUL, instrumentId.getFullName());
      CHECK_EQUAL(PHX_HCVI::UTL_BOARD_NAME_HCVI_EMUL, instrumentId.partName());
    }
    else {
      CHECK_EQUAL(PHX_HCVI::UTL_BOARD_NAME_HCVI, instrumentId.getName());
      CHECK_EQUAL(PHX_HCVI::UTL_BOARD_FULLNAME_HCVI, instrumentId.getFullName());
      CHECK_EQUAL(PHX_HCVI::UTL_BOARD_NAME_HCVI, instrumentId.partName());
    }

    CHECK_EQUAL(0,                 histList.size());

    // Testing information from all InstrumentModules
    struct ModuleValues {
        std::string name; // module name
        int baserRsrc; // module base resource
    };
    std::vector<ModuleValues> moduleVals;

    moduleVals.push_back({"VICSeg1", inst.getBaseRsrc() + (PHX_HCVI::RESOURCES_SPACE_SIZE_PER_SEGMENT_HCVI) * 0});
    moduleVals.push_back({"VICSeg2", inst.getBaseRsrc() + (PHX_HCVI::RESOURCES_SPACE_SIZE_PER_SEGMENT_HCVI) * 1});
    if (isHCVIEmul) {
      moduleVals.push_back({"PCIeFrontEnd", inst.getBaseRsrc() + (PHX_HCVI::RESOURCES_SPACE_SIZE_PER_SEGMENT_HCVI) * 0});
    }

    for (int mdx = 0; mdx < inst.getModules().size(); ++mdx) {
      Core::InstrumentModule         &module       = inst.getModule(moduleVals[mdx].name);
      const Core::ResourceId         &rscIdMod     = module.getRsrcId();
      const Cosmos::BitMask          &rsrcList     = module.getRsrcList();
      CHECK_EQUAL(moduleVals[mdx].baserRsrc, module.getBaseRsrc());
      CHECK_EQUAL(false,                     module.validId(hwc)); // TODO
      CHECK_EQUAL(true,                      module.isAlive(hwc));
      CHECK_EQUAL(moduleVals[mdx].name,      module.getName());
    }

    Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
    std::vector<const char *> expFpgas = {"CPIn", "VIC"};
    if (isHCVIEmul) {
      expFpgas.push_back("VIC");
    }
    else {
      expFpgas.push_back("FC");
      expFpgas.push_back("FC");
      expFpgas.push_back("FC");
      expFpgas.push_back("FC");
    }
    expFpgas.push_back(0);

    inst.gatherFpgas(hwc, fpgas, "*");
    for (const char **nptr(&expFpgas[0]); *nptr != 0; ++nptr) {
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
          CHECK_EQUAL(true, jDev->isValid());  // Always true in sim if valid object.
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
  std::cout<<std::endl;
}

TEST(configVerifyAdapterBoardResources)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!hwc.isSimMode())
    return;

  std::cout << "\nRunning HCVI Instrument Numbered Resources test..." << std::endl;
  bool rsrcValid = false;
  const std::string instrName(UTL_BOARD_NAME_HCVI);
  std::string name;
  Cosmos::BitMask bitMask;
  typedef std::map<int,int> SlotRsrcMap;
  SlotRsrcMap slotRsrcMap;

  // Get HCVI base resource values
  Core::Resource slot3Rsrc("Slot3", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot3Rsrc.getInstrument().getName());
  slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot4Rsrc("Slot4", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(UTL_BOARD_NAME_HCVI_EMUL, slot4Rsrc.getInstrument().getName());
  slotRsrcMap[4] = slot4Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot33Rsrc("Slot33", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot33Rsrc.getInstrument().getName());
  slotRsrcMap[33] = slot33Rsrc.getInstrument().getBaseRsrc();

  Core::Resource slot34Rsrc("Slot34", &rsrcValid);
  CHECK(rsrcValid);
  CHECK_EQUAL(instrName, slot34Rsrc.getInstrument().getName());
  slotRsrcMap[34] = slot34Rsrc.getInstrument().getBaseRsrc();

  std::string rsrcBaseName("VI");

  for (SlotRsrcMap::iterator str(slotRsrcMap.begin()), sEnd(slotRsrcMap.end()); str != sEnd; ++str) {
    int slotNum = str->first;
    int baseRsrc = str->second;
    for (int seg(0); seg < NUM_SEGMENTS_PER_BOARD_HCVI; ++seg) { // 2 seg * 2 channels * port A, B, AB
      int idx = seg << 3; // TbRegId in segment
      int segStartChId((seg<<1)+1); // 1-base
      for (int rsrcIdx(0); rsrcIdx < 4; ++rsrcIdx, ++idx) { // 2 channels * port A, B
        bitMask = boost::lexical_cast<std::string>(baseRsrc + idx);
        name = Phoenix::PHXResourceHelper::getSlotChannelSyntax(segStartChId+(rsrcIdx>>1), slotNum, rsrcBaseName, ((rsrcIdx & 1) == 0) ? "A" : "B");
        Core::Resource rsrc(name, &rsrcValid);
        CHECK(rsrcValid);
        CHECK_EQUAL(bitMask, rsrc.constructMask());
      }
      for (int rsrcIdx(0); rsrcIdx < NUM_CHANNELS_PER_SEGMENT_HCVI; ++rsrcIdx, ++idx) {
        bitMask = boost::lexical_cast<std::string>(baseRsrc + idx);
        name = Phoenix::PHXResourceHelper::getSlotChannelSyntax(segStartChId+rsrcIdx, slotNum, rsrcBaseName, "AB");
        Core::Resource rsrc(name, &rsrcValid);
        CHECK(rsrcValid);
        CHECK_EQUAL(bitMask, rsrc.constructMask());
      }
    }
  }
}
