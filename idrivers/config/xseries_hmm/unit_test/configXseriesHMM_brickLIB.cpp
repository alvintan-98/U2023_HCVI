/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//-----------------------------------------------------------------------------
// configXseriesHMM_brickLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "xseries_hmm/HMM_Globals.h"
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

  void ConstructHmmNumberedResource(const std::string &rsrcBaseName,
                                    const int slotNum,
                                    const int baseRsrc,
                                    const int rsrcOffset,
                                    const int rsrcChn,
                                    Cosmos::BitMask &bitMask,
                                    std::string &name) {
      bitMask = 0; 
      bitMask += baseRsrc + rsrcOffset + rsrcChn;
      static int connId[MAX_CHANNELS_PER_HMM] = { 5, 1, 3, 7, 2, 8, 6, 4 };
      name = Xseries::XSResourceHelper::getSlotChannelSyntax(connId[rsrcChn], slotNum, rsrcBaseName );
  }
}

TEST(configXseriesHmmDisplay)
{
  std::cout << "Running HMM Instruments Display test...\n\n";

  Core::Resource instrRsrcs("_RF_HMM"); // Look for all related instrument resources, including SlotID.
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

  std::cout<<"RF_HMM: "<<sortList.size()<<" related resources: "<<instrRsrcs
           <<std::setfill(' ')<<std::endl;
  for(SortedIds::const_iterator itr(sortList.begin()), etr(sortList.end()); itr != etr; ++itr) 
    std::cout<<"    "<<std::left<<std::setw(len)<<itr->first<<std::right<<" == "<<*itr->second<<std::endl;

  std::cout << "\nDisplay======================================================" << std::endl;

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

TEST(configXseriesHMM)
{
  std::cout << "Running HMM Instruments test..." << std::endl;

  Core::HWContext hwc;
  bool rsrcValid;
  int instrTypeId = -1;

  int instRsrcSize(MAX_CHANNELS_PER_HMM);
  // const std::string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

  const bool hwAccessOk = false;
  const std::string stateString("Configured");

  // Slot specific values
  const int numInstrs = 1;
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
	  //                                                                                  serialNum
	  //                                                                       full           ^    
	  //  slot  slotStr    indexName  pathName              partNum     var    rev     rev    ^    
	  //  ----  ---------  ---------  ------------------  ----------  ----  -------  ---   -^-   
	  {    230, "Slot230", "Slot230", "RF_HMM:Slot230",   "974-1626", "02", "02.AA", "AA", "0" }
  };

  // Test all HMM Instruments
  Core::Resource AllHMMRsrc("RF_HMM", &rsrcValid);
  CHECK_EQUAL(true, rsrcValid);
  if (Core::TesterBusIf().getSystemConfiguratorName() == "PHX") {
	  if (AllHMMRsrc.getSlotId() == 21) {
		  slotVals[0].slot      = 21;
		  slotVals[0].slotStr   = "Slot21";
		  slotVals[0].indexName = "IMA0_BRICK1";
		  slotVals[0].pathName  = "RF_HMM:IMA0_BRICK1";
	  }
	  else {
		  slotVals[0].slot      = 22;
		  slotVals[0].slotStr   = "Slot22";
		  slotVals[0].indexName = "IMA0_BRICK2";
		  slotVals[0].pathName  = "RF_HMM:IMA0_BRICK2";
	  }
  }

  std::set<int> instrItemIdSet;
  // Test the individual RF Instruments
  for (int i=0; i<numInstrs; ++i) {
    // Acquire the objects for testing
    Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
    CHECK(rsrcValid);

    Core::SlotRsrcIter rItr(rsrc);
    CHECK(!rItr.atEnd());
	Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

    Core::Instrument &inst(rItr.getInstrument());

    const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
    const Core::Eeprom             &calStorage   = inst.getCalStorage();
    const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
    Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
    const Core::InstrumentBusSM    &bus          = inst.getBus();
    Core::InstrumentModule         &module       = inst.getModule("RF_HMM");

    // const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

    const Core::InstrumentId       &instrumentId = instrInfo.getId();
    const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
    const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

    const Core::ResourceId         &rscIdMod     = module.getRsrcId();
    const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

    const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

	bool is8Chan(atoi(instrumentId.variationId().c_str())==4); // Variation 4 is 8 chan (4port) brick.
    CHECK_EQUAL((is8Chan?instRsrcSize:instRsrcSize/2), rsrc.getNumResourceItems());

    // Check values common to all instruments
    CHECK_EQUAL("RF_HMM", inst.getName());
    CHECK_EQUAL("LTXC_RF_HMM", inst.getFactoryName());
    CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
    CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
    // CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

    CHECK_EQUAL("LTXC_RF_HMM", instrInfo.getName());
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
	const char *regBusNames[] = { "BigBus", 0 };
	int j(0);
	for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
		if (j < bus.getRegBuses().size())
			CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
	CHECK_EQUAL(j, bus.getRegBuses().size());

    CHECK_EQUAL(false,             module.validId(hwc));
    CHECK_EQUAL(true,              module.isAlive(hwc));
    CHECK_EQUAL("RF_HMM", module.getName());

    CHECK_EQUAL("LTXC", instrumentId.parentName());
    CHECK_EQUAL("RF_HMM", instrumentId.getName());
    CHECK_EQUAL("LTXC_RF_HMM", instrumentId.getFullName());
    CHECK_EQUAL("RF_HMM", instrumentId.partName());

    CHECK_EQUAL(0,                 histList.size());

	Core::FpgaList fpgas; // Verify all expected FPGAs are available and NOT programmable (when run from X-testcase).
	const char *expFpgas[] = { "RF_HMM_BI", "HMM1_CPLD", "HMM2_CPLD", "HMM3_CPLD", "HMM4_CPLD", 0 };
	int fcnt(0);
	inst.gatherFpgas(hwc, fpgas, "*");
	for(const char **nptr(&expFpgas[0]); *nptr != 0; ++nptr, ++fcnt) {
		if (!is8Chan && (fcnt >= 3)) break; // For 2 port brick only look for mod1,2 fpga's.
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
            if (Core::TesterBusIf().getSystemConfiguratorName() != "PHX") 
                CHECK_EQUAL(jDev, ((void*)0));
            else if (fpga->getName() == expFpgas[0]) 
                CHECK(jDev != 0);
        }
	}
	CHECK_EQUAL(0, fpgas.size()); // Verify we have detected all expected FPGA's.

    // Check slot specific values
    CHECK_EQUAL(slotVals[i].slot,         rItr.getSlotId());

    if (is8Chan) {
		slotVals[i].fullRev[1]   = '4';
		slotVals[i].variation[1] = '4';
	}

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

TEST(configXseriesHmmUnNumberedResources)
{
  std::cout << "Running HMM Instrument Un-Numbered Resources test..." << std::endl;

  int rsrcOffset;
  bool rsrcValid;
  int maxChannelsPerBoard;
  std::vector<int> baseRsrcVec;
  Cosmos::BitMask bitMask;

  // Get HMM base resource values
  Core::Resource HMMRsrc("HMM", &rsrcValid);
  CHECK(rsrcValid);

  for (Core::SlotRsrcIter rItr(HMMRsrc); !rItr.atEnd(); ++rItr) {
	  baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
  }

  const Core::InstrumentInfo &iInfo(HMMRsrc.getInstrInfo());
  rsrcOffset = 0;
  bitMask.clear();
  maxChannelsPerBoard = MAX_CHANNELS_PER_HMM;
  if (atoi(iInfo.getId().variationId().c_str()) != 4) maxChannelsPerBoard /= 2;
  ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
  CHECK_EQUAL(bitMask, HMMRsrc.constructMask());
}

TEST(configXseriesHmmNumberedResources)
{
  std::cout << "Running HMM Instrument Numbered Resources test..." << std::endl;

  bool rsrcValid;
  int rsrcOffset;
  int maxChannelsPerBoard;
  std::string name;
  Cosmos::BitMask bitMask;
  std::map<int,int> slotRsrcMap;
  std::map<int,int>::iterator slotRsrcMapItr;

  maxChannelsPerBoard = MAX_CHANNELS_PER_HMM;
  // Get HMM base resource values
  if (Core::TesterBusIf().getSystemConfiguratorName() == "PHX") {
      Core::Resource slotRsrc("Slot22", &rsrcValid);
	  if (!rsrcValid) slotRsrc = Core::Resource("Slot21", &rsrcValid);
      CHECK(rsrcValid);
      CHECK_EQUAL("RF_HMM", slotRsrc.getInstrument().getName());
      slotRsrcMap[slotRsrc.getSlotId()] = slotRsrc.getInstrument().getBaseRsrc();
	  if (atoi(slotRsrc.getInstrInfo().getId().variationId().c_str()) != 4) maxChannelsPerBoard /= 2;
  }
  else {
      Core::Resource slot230Rsrc("Slot230", &rsrcValid);
      CHECK(rsrcValid);
      CHECK_EQUAL("RF_HMM", slot230Rsrc.getInstrument().getName());
      slotRsrcMap[230] = slot230Rsrc.getInstrument().getBaseRsrc();
	  if (atoi(slot230Rsrc.getInstrInfo().getId().variationId().c_str()) != 4) maxChannelsPerBoard /= 2;
  }

  // Done checking all the simConfig BRICK instruments exist.
  int numFound(0); // Verify they are registered to the RfSystem::HwConfigTable as BRICK instruments.
  const Core::InstrumentList &iList(RFSystem::HwConfigTable::get().getRegisteredInstruments(Cosmos::PooledString("BRICK")));
  for(unsigned int i(0); i< iList.size(); ++i) 
      if (slotRsrcMap.find(iList[i]->getSlotId()) != slotRsrcMap.end()) 
          numFound++;
  CHECK(numFound == slotRsrcMap.size());

  rsrcOffset = 0;

  for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
    int slotNum = (*slotRsrcMapItr).first;
    int baseRsrc = (*slotRsrcMapItr).second;
    for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
      ConstructHmmNumberedResource("HMM", slotNum, baseRsrc, rsrcOffset, rsrcChn, bitMask, name);
      Core::Resource rsrc(name, &rsrcValid);

	  std::cout<<"Rsrc:"<<name<<" : slot "<<slotNum
			   <<" baseRsrc "<<baseRsrc
			   <<" rsrcOffset "<<rsrcOffset
			   <<" rsrcChn "<<rsrcChn
			   <<" maxChansPerBoard "<<maxChannelsPerBoard
			   <<" bitMask "<<bitMask
			   <<std::endl;

      CHECK(rsrcValid);
      CHECK_EQUAL(bitMask, rsrc.constructMask());
    }
  }
}

#include "include/dev/UTLDriver.h"

TEST(hmmPM_Props)
{
	std::cout << "Running HMM Property registration check..." << std::endl;

	UTL_DRIVER *myDriver(UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("HMM"));
	CHECK(myDriver != 0);
	if (myDriver) {
		CHECK_EQUAL(std::string(myDriver->GetGenericName()), "rf");
		CHECK_EQUAL(myDriver->GetDriverType(), UTL_DRIVER_TYPE_PHYSICAL);
		CHECK(myDriver->GetPropertiesNum() > 0);
		CHECK(myDriver->GetResourceDescriptorsNum() > 0);
		std::cout<<" HMM iDriver: generic="<<myDriver->GetGenericName()
				 <<" NumProps:"<<myDriver->GetPropertiesNum()
				 <<" NumRsrcDescriptors:"<<myDriver->GetResourceDescriptorsNum()
				 <<std::endl;
	}
}
