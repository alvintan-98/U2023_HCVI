/*************************************************************************\
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
//-----------------------------------------------------------------------------
// configPhxHeliosLIB.cpp
//-----------------------------------------------------------------------------
#include <boost/lexical_cast.hpp>
//#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h" // To be able to print SimRegtable structure
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "../HeliosGlobals.h"
#include <map>
#include <vector>
#include <iomanip>


using namespace LTXC;

namespace {
    enum { USER_ADAPTERBOARD_SIZE = 160 // 160 resources for Helios (128 adapter pins + 32 SV3D lanes)
	};
}

TEST(configPhxHeliosDisplay)
{
	std::cout << "Running HSI1x/HSI2x Instruments Display test...\n\n";

	Core::Resource instrRsrcs("_PHX_HSI1x");		 // Look for all HELIOS related resources, including SlotID.
        instrRsrcs += Core::Resource("_PHX_HSI2x");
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

    std::cout<<"HELIOS: "<<sortList.size()<<" related resources: "<<instrRsrcs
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
		inst.displayConfig(hwc, std::cout, (Core::ConfigDisplay::Flags)0xffff, "  ");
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

TEST(configPhxHSI1x)
{
	Core::HWContext hwc;
    if(!hwc.isSimMode())
		return;

	std::cout << "\nRunning HSI1x Instruments test..." << std::endl;

	bool rsrcValid;
	int instrTypeId = -1;

	// Constants common to all HSI1x Instruments
	const std::string parentName ("LTXC");
	const std::string calName    ("CalData");

	const int instRsrcSize(USER_ADAPTERBOARD_SIZE);
	const int calStorageSize = 6225920;
	const int histStorageSpace = 2097152;

	// const std::string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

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
		//                                                                                        serialNum
		//                                                                             full           ^ 
		//  slot slotStr   indexName     pathName                   partNum     var    rev     rev    ^ 
		//  ---- --------  ---------     -----------------------    ----------  ----  -------  ---   -^-
		{ 3, "Slot3",  "IMA0_Slot3",  "PHX_HSI1x:IMA0_Slot3",  "969-1720", "00", "00.AA", "AA", "0" },
		{46, "Slot46", "IMA1_Slot14", "PHX_HSI1x:IMA1_Slot14", "969-1720", "00", "00.AA", "AA", "0" },
		{47, "Slot47", "IMA1_Slot15", "PHX_HSI1x:IMA1_Slot15", "969-1720", "00", "00.AA", "AA", "0" }};

	// Test all HSI1x Instruments
	Core::Resource AllHeliosRsrc("HSI1x", &rsrcValid);
	CHECK_EQUAL(true, rsrcValid);
	CHECK_EQUAL((instRsrcSize + Helios::MAX_SERDES_LANES_PER_BOARD) * 2, AllHeliosRsrc.getNumResourceItems());

	std::set<int> instrItemIdSet;
	// Test the individual HSI1x Instruments
	for (int i=0; i<numInstrs; ++i) {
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
		const std::string module1Name("PHX_HSI1x");
		const std::string module2Name(Helios::UTL_HSI_PATTERN_GENERATOR); // "HSIPG"

		const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
		const Core::Eeprom             &calStorage   = inst.getCalStorage();
		const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
		Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
		const Core::InstrumentBusSM    &bus          = inst.getBus();
		Core::InstrumentModule         &module1      = inst.getModule(module1Name);
		Core::InstrumentModule         &module2      = inst.getModule(module2Name);

		// const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

		const Core::InstrumentId       &instrumentId = instrInfo.getId();
		const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
		const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

		const Core::ResourceId         &rscIdMod1    = module1.getRsrcId();
		const Cosmos::BitMask          &rsrcList1    = module1.getRsrcList();
		const Core::ResourceId         &rscIdMod2    = module2.getRsrcId();
		const Cosmos::BitMask          &rsrcList2    = module2.getRsrcList();

		const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

		// Check values common to all instruments
		CHECK_EQUAL("PHX_HSI1x", inst.getName());
		CHECK_EQUAL("LTXC_PHX_HSI1x", inst.getFactoryName());
		CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
		CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
		// CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

		CHECK_EQUAL("LTXC_PHX_HSI1x", instrInfo.getName());
		CHECK_EQUAL("LTXC_PHX_HSI1x", inst.getMarketingName());
		if(instrTypeId == -1)
			instrTypeId = instrInfo.getInstrTypeId();
		else
			CHECK_EQUAL(instrTypeId, instrInfo.getInstrTypeId());

		CHECK_EQUAL(inst.getBaseRsrc(), instrInfo.getBaseRsrc());
		CHECK_EQUAL(inst.getBaseRsrc(), module1.getBaseRsrc());
		CHECK_EQUAL(inst.getBaseRsrc() + 128, module2.getBaseRsrc());

		CHECK_EQUAL(calStorageSize,    calStorage.getSize());
		CHECK_EQUAL(calName,           calStorage.getName());

		// No test for IdEeprom, other than it exists.
		//  It only contains 1 method Id extraction which must work for instrument existence on the system.
		unsigned int histSpace;
		instrHist.remainingSpace(hwc, &histSpace);
		CHECK_EQUAL(histStorageSpace, histSpace);
		CHECK_EQUAL(true,             bus.isAlive(hwc));

		// Test registerBus entries.
		const char *regBusNames[] = { "Seg0", "Seg1", "Seg2", "CpiCfgBus", "Plx8604", 
                                      "UsbCfgBus", "UsbHciBus", "UsbMsiBus", "SV3BusA", "SV3BusB", 0 };
		int j(0);
		for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
			if (j < bus.getRegBuses().size())
				CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
		CHECK_EQUAL(j, bus.getRegBuses().size());

		CHECK_EQUAL(true,              module1.validId(hwc)); // Phx HELIOS 
		CHECK_EQUAL(true,              module1.isAlive(hwc));
		CHECK_EQUAL(module1Name,       module1.getName());
		CHECK_EQUAL(false,             module2.validId(hwc)); // Phx SV3D 
		CHECK(module2.getId().partName() != instrumentId.parentName()); 
		CHECK_EQUAL(true,              module2.isAlive(hwc));
		CHECK_EQUAL(module2Name,       module2.getName());

		CHECK_EQUAL(parentName,        instrumentId.parentName());
		CHECK_EQUAL("PHX_HSI1x",      instrumentId.getName());
		CHECK_EQUAL("LTXC_PHX_HSI1x", instrumentId.getFullName());
		CHECK_EQUAL("PHX_HSI1x",      instrumentId.partName());

		CHECK_EQUAL(0,                 histList.size());

		Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
		const char *expFpgas[] = { "CPIn", Helios::UTL_HSI1x_FPGA_NAME, Helios::UTL_HSI_PATTERN_GENERATOR, 0 };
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

#if 1
TEST(configPhxHSI2x)
{
	Core::HWContext hwc;
	if(!hwc.isSimMode())
		return;

	std::cout << "\nRunning HSI2x Instruments test..." << std::endl;

	bool rsrcValid;
	int instrTypeId = -1;

	// Constants common to all HSI2x Instruments
	const std::string parentName ("LTXC");
	const std::string calName    ("CalData");

	const int instRsrcSize(USER_ADAPTERBOARD_SIZE);
	const int calStorageSize = 6225920;
	const int histStorageSpace = 2097152;

	// const std::string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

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
		//                                                                                        serialNum
		//                                                                             full           ^ 
		//  slot slotStr   indexName     pathName                   partNum     var    rev     rev    ^ 
		//  ---- --------  ---------     -----------------------    ----------  ----  -------  ---   -^-
		{ 4, "Slot4",  "IMA0_Slot4",  "PHX_HSI2x:IMA0_Slot4",  "979-1760", "00", "00.AA", "AA", "0" },
		{48, "Slot48", "IMA1_Slot16", "PHX_HSI2x:IMA1_Slot16", "979-1760", "00", "00.AA", "AA", "0" },
		{49, "Slot49", "IMA1_Slot17", "PHX_HSI2x:IMA1_Slot17", "979-1760", "00", "00.AA", "AA", "0" }};

	// Test all HSI2x Instruments
	Core::Resource AllHeliosRsrc("HSI2x", &rsrcValid);
	CHECK_EQUAL(true, rsrcValid);
	CHECK_EQUAL((instRsrcSize + Helios::MAX_SERDES_LANES_PER_BOARD) * 2, AllHeliosRsrc.getNumResourceItems());

	std::set<int> instrItemIdSet;
	// Test the individual HSI2x Instruments
	for (int i=0; i<numInstrs; ++i) {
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
             	const std::string module1Name(Helios::UTL_HELIOS2_BOARD); // "Helios2"
		const std::string module2Name(Helios::UTL_HSI_PATTERN_GENERATOR); // "HSIPG"


		const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
		const Core::Eeprom             &calStorage   = inst.getCalStorage();
		const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
		Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
		const Core::InstrumentBusSM    &bus          = inst.getBus();
		Core::InstrumentModule         &module1      = inst.getModule(module1Name);
		Core::InstrumentModule         &module2      = inst.getModule(module2Name);

		// const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

		const Core::InstrumentId       &instrumentId = instrInfo.getId();
		const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
		const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

		const Core::ResourceId         &rscIdMod1    = module1.getRsrcId();
		const Cosmos::BitMask          &rsrcList1    = module1.getRsrcList();
		const Core::ResourceId         &rscIdMod2    = module2.getRsrcId();
		const Cosmos::BitMask          &rsrcList2    = module2.getRsrcList();

		const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

		// Check values common to all instruments
		CHECK_EQUAL("PHX_HSI2x", inst.getName());
		CHECK_EQUAL("LTXC_PHX_HSI2x", inst.getFactoryName());
		CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
		CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
		// CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

		CHECK_EQUAL("LTXC_PHX_HSI2x", instrInfo.getName());
		CHECK_EQUAL("LTXC_PHX_HSI2x", inst.getMarketingName());
		if(instrTypeId == -1)
			instrTypeId = instrInfo.getInstrTypeId();
		else
			CHECK_EQUAL(instrTypeId, instrInfo.getInstrTypeId());

		CHECK_EQUAL(inst.getBaseRsrc(), instrInfo.getBaseRsrc());
		CHECK_EQUAL(inst.getBaseRsrc(), module1.getBaseRsrc());
		CHECK_EQUAL(inst.getBaseRsrc() + 128, module2.getBaseRsrc());

		CHECK_EQUAL(calStorageSize,    calStorage.getSize());
		CHECK_EQUAL(calName,           calStorage.getName());

		// No test for IdEeprom, other than it exists.
		//  It only contains 1 method Id extraction which must work for instrument existence on the system.
		unsigned int histSpace;
		instrHist.remainingSpace(hwc, &histSpace);
		CHECK_EQUAL(histStorageSpace, histSpace);
		CHECK_EQUAL(true,             bus.isAlive(hwc));

		// Test registerBus entries.
		const char *regBusNames[] = { "Seg0", "Seg1", "Seg2", "Seg3", "Seg4", "CpiCfgBus", "SV3BusA", "SV3BusB", 0 };
		int j(0);
		for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
			if (j < bus.getRegBuses().size())
				CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
		CHECK_EQUAL(j, bus.getRegBuses().size());

		CHECK_EQUAL(false,             module1.validId(hwc)); // Phx HELIOS 
		CHECK_EQUAL(true,              module1.isAlive(hwc));
		CHECK_EQUAL(module1Name,       module1.getName());
		CHECK_EQUAL(false,             module2.validId(hwc)); // Phx SV3D 
		CHECK(module2.getId().partName() != instrumentId.parentName()); 
		CHECK_EQUAL(true,              module2.isAlive(hwc));
		CHECK_EQUAL(module2Name,       module2.getName());

		CHECK_EQUAL(parentName,       instrumentId.parentName());
		CHECK_EQUAL("PHX_HSI2x",      instrumentId.getName());
		CHECK_EQUAL("LTXC_PHX_HSI2x", instrumentId.getFullName());
		CHECK_EQUAL("PHX_HSI2x",      instrumentId.partName());

		CHECK_EQUAL(0,                 histList.size());

		Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
		const char *expFpgas[] = { "CPIq", Helios::UTL_HSI2x_FPGA_NAME, Helios::UTL_HSI_PATTERN_GENERATOR, 
					   "SE_G1", "SE_G2", "SE_G3", "SE_G4", 0 };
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
#endif

TEST(configVerifyAdapterBoardResources)
{
	Core::Resource testGroup;
	if(!testGroup.isSimMode())
		return;

	std::cout << "\nRunning HSI1x/HSI2x Instrument Numbered Resources test..." << std::endl;

	bool rsrcValid;
	// Get HELIOS base resource values
	Core::Resource slot3Rsrc("Slot3", &rsrcValid);
	CHECK(rsrcValid);
	CHECK_EQUAL("PHX_HSI1x", slot3Rsrc.getInstrument().getName());
	testGroup += slot3Rsrc;

	Core::Resource slot4Rsrc("Slot4", &rsrcValid);
	CHECK(rsrcValid);
	CHECK_EQUAL("PHX_HSI2x", slot4Rsrc.getInstrument().getName());
	testGroup += slot4Rsrc;

	Core::Resource slot46Rsrc("Slot46", &rsrcValid);
	CHECK(rsrcValid);
	CHECK_EQUAL("PHX_HSI1x", slot46Rsrc.getInstrument().getName());
	testGroup += slot46Rsrc;

	Core::Resource slot47Rsrc("Slot47", &rsrcValid);
	CHECK(rsrcValid);
	CHECK_EQUAL("PHX_HSI1x", slot47Rsrc.getInstrument().getName());
	testGroup += slot47Rsrc;

	Core::Resource slot48Rsrc("Slot48", &rsrcValid);
	CHECK(rsrcValid);
	CHECK_EQUAL("PHX_HSI2x", slot48Rsrc.getInstrument().getName());
	testGroup += slot48Rsrc;

	Core::Resource slot49Rsrc("Slot49", &rsrcValid);
	CHECK(rsrcValid);
	CHECK_EQUAL("PHX_HSI2x", slot49Rsrc.getInstrument().getName());
	testGroup += slot49Rsrc;

	Core::ResourceManager &rmgr(Core::ResourceManager::Reference());

	for(Core::SlotRsrcIter sItr(testGroup); !sItr.atEnd(); ++sItr) {
		const Core::Resource &rsrc(*sItr);

		int slotId(rsrc.getSlotId());

		std::string pogoName;
		for(int i(0); i < USER_ADAPTERBOARD_SIZE; ++i) {
			int typeId = (i / 32);
			pogoName  = "Slot";
			pogoName += boost::lexical_cast<std::string>(slotId);
			if (i < Helios::MAX_DUTCHANNELS_PER_BOARD) {
				int const chanId = (i % 32);
			pogoName += (typeId & 1) ? ".RX_" : ".TX_";
			pogoName += boost::lexical_cast<std::string>(chanId + 1);
			pogoName += (typeId & 2) ? "_N" : "_P";
			} else {
				int const laneId(i - Helios::MAX_DUTCHANNELS_PER_BOARD);
				pogoName += ".Lane_";
				pogoName += boost::lexical_cast<std::string>(laneId + 1);
			}
			const Core::ResourceId &rId(rmgr.getResourceId(pogoName.c_str()));
			const Core::ResourceItem &rItem(rmgr.getResourceItem(rId.getMask().first()));
			CHECK(rId.getMask().isSingle()); 
			int relId(rItem.getInstrRelativeId());
			std::cout<<pogoName<<" == "<<i<<"  "<<rItem.getRegisterBus().getName(false)<<"  "<<rId<<std::endl;
			CHECK_EQUAL(i, relId);
			CHECK(rsrc.fullyContains(rItem));
			CHECK(rsrc.fullyContains(rId));
		}
	}
}

//----------------------------------------------------------------------------

// FIXME #include "../../phx_system/unit_test/configPhxDataSeqLIB.cpp.h"
