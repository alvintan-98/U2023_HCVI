/*************************************************************************\
* (c) Copyright 2012-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
//-----------------------------------------------------------------------------
// configXseriesOviLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "config/xseries_ovi/OVIGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"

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

	void ConstructNumberedResource(const std::string &rsrcBaseName,
			const int slot,
			const int baseRsrc,
			const int rsrcOffset,
			const int rsrcChn,
			const int maxChannelsPerBoard,
			Cosmos::BitMask &bitMask,
			std::string &name,
			const char *systemTypeName) {
		bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcOffset + rsrcChn);
		name = rsrcBaseName;
		// Get index of passed slot in the array of slots available for the instrument 
		// Use -1 for dummy slot
		const int boardSeqCX[]    = { -1, 20,  3, 19,  4, 18,  5, 17 };//Also works for RX
		const int boardSeqMX20C[] = { -1, 11,  3, 10, 13, 21, 14, 20 };
		const int boardSeqDX[]    = { -1,  3,  8,  4,  7,  5,  6 };
		const int boardSeqEX[]    = { -1,  3,  4,  5,  6,  7,  8, 14,    34, 35, 36, 37, 38, 39, 40, 46,    66, 67, 68, 69, 70, 71, 72, 78,    98, 99, 100, 101, 102, 103, 104, 110,    9, 10, 11, 12, 13, 15, 16, 17, 18, 19, 20, 21,    41, 42, 43, 44, 45, 47, 48, 49, 50, 51, 52, 53,    73, 74, 75, 76, 77, 79, 80, 81, 82, 83, 84, 85,    105, 106, 107, 108, 109, 11, 112, 113, 114, 115, 116, 117 };//Also works for MX and LX

		const int* boardSeqStart(0);
		int boardSeqSize(0);
		if( strcmp(systemTypeName, "EX") == 0 ||
			strcmp(systemTypeName, "MX") == 0 ||
			strcmp(systemTypeName, "LX") == 0 )
		{
			boardSeqStart = boardSeqEX;
			boardSeqSize = sizeof(boardSeqEX)/sizeof(int);
		}
		else if( strcmp(systemTypeName, "CX") == 0 )
		{
			boardSeqStart = boardSeqCX;
			boardSeqSize = sizeof(boardSeqCX)/sizeof(int);
		}
		else if( strcmp(systemTypeName, "MX20C") == 0 )
		{
			boardSeqStart = boardSeqMX20C;
			boardSeqSize = sizeof(boardSeqMX20C)/sizeof(int);
		}
		else if( strcmp(systemTypeName, "DX") == 0 )
		{
			boardSeqStart = boardSeqDX;
			boardSeqSize = sizeof(boardSeqDX)/sizeof(int);
		}
		else
		{
			COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup: system type is not supported: ", systemTypeName);
		}
		int boardSeqIndx = std::find(boardSeqStart, boardSeqStart+boardSeqSize, slot) - boardSeqStart;

		//TODO get from TesterBus
#if 0
		int instanceUTL(boardSeqIndx * maxChannelsPerBoard + rsrcChn);
		name += boost::lexical_cast<std::string>(instanceUTL + 1);
#else
		name = Xseries::XSResourceHelper::getSlotChannelSyntax( rsrcChn + 1, slot, rsrcBaseName);
#endif
	}
}

TEST(configXseriesOvisDisplay)
{
	std::cout << "Running OVI Instruments Display test...\n\n"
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

TEST(configXseriesOvis)
{
	std::cout << "Running OVI Instruments test..." << std::endl;

	Core::HWContext hwc;
	bool rsrcValid;
	int instrTypeId = -1;

	const int instRsrcSize(NUM_OVI_RESOURCES);
	// const std::string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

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
		//
		//                                                                         serialNum
		//                                                              full           ^    
		//  slot slotStr   indexName pathName         partNum    var    rev     rev    ^    
		//  ---- --------  --------- ---------------  ---------  ----  -------  ---   -^-   
		{ 3, "Slot3",  "Slot3",  "OCTAL_VI:Slot3",  "974-0122", "01", "01.05", "05", "0" },
		{35, "Slot35", "Slot35", "OCTAL_VI:Slot35", "974-0122", "01", "01.05", "05", "0" },
		{ 9, "Slot9",  "Slot9",  "OCTAL_VI:Slot9",  "974-0122", "01", "01.05", "05", "0" },
		{41, "Slot41", "Slot41", "OCTAL_VI:Slot41", "974-0122", "01", "01.05", "05", "0" }
	};

	// Test all OVI Instruments
	Core::Resource AllOviRsrc("OCTAL_VI", &rsrcValid);
	CHECK_EQUAL(true, rsrcValid);
	CHECK_EQUAL(NUM_OVI_RESOURCES * 4, AllOviRsrc.getNumResourceItems());

	std::set<int> instrItemIdSet;
	// Test the individual OVI Instruments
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
		Core::InstrumentModule         &module       = inst.getModule("OCTAL_VI");

		// const Core::ResourceItem       &resourceItem = inst.getResourceItem(pogoId); // FIXME Instrument::insertPogoMap has not been called

		const Core::InstrumentId       &instrumentId = instrInfo.getId();
		const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
		const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

		const Core::ResourceId         &rscIdMod     = module.getRsrcId();
		const Cosmos::BitMask          &rsrcList     = module.getRsrcList();

		const Core::InstrumentHistory::HistoryList &histList = instrHist.getHistory(hwc);

		// Check values common to all instruments
		CHECK_EQUAL("OCTAL_VI", inst.getName());
		CHECK_EQUAL("LTXC_OCTAL_VI", inst.getFactoryName());
		CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
		CHECK_EQUAL(instRsrcSize, inst.getResourceSpaceSize());
		// CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

		CHECK_EQUAL("LTXC_OCTAL_VI", instrInfo.getName());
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
		CHECK_EQUAL("OCTAL_VI", module.getName());

		CHECK_EQUAL("LTXC", instrumentId.parentName());
		CHECK_EQUAL("OCTAL_VI", instrumentId.getName());
		CHECK_EQUAL("LTXC_OCTAL_VI", instrumentId.getFullName());
		CHECK_EQUAL("OCTAL_VI", instrumentId.partName());

		CHECK_EQUAL(0,                 histList.size());

		Core::FpgaList fpgas; // Verify all expected FPGAs are available and NOT programmable.
		const char *expFpgas[] = { "OCTAL_VI_BI", 0 };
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

TEST(configXseriesOviUnNumberedResources)
{
	std::cout << "Running OVI Instrument Un-Numbered Resources test..." << std::endl;

	int rsrcOffset;
	bool rsrcValid;
	int maxChannelsPerBoard;
	std::vector<int> baseRsrcVec;
	Cosmos::BitMask bitMask;

	// Get OVI base resource values
	Core::Resource OVI_Rsrc("OCTAL_VI", &rsrcValid);
	CHECK(rsrcValid);

	for (Core::SlotRsrcIter rItr(OVI_Rsrc); !rItr.atEnd(); ++rItr) {
		baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
	}

	rsrcOffset = 0;
	bitMask.clear();
	maxChannelsPerBoard = NUM_OVI_RESOURCES;
	ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
	CHECK_EQUAL(bitMask, OVI_Rsrc.constructMask());
}

TEST(configXseriesOviNumberedResources)
{
	std::cout << "Running OVI Instrument Numbered Resources test..." << std::endl;

	bool rsrcValid;
	int rsrcOffset;
	int maxChannelsPerBoard;
	std::string name;
	Cosmos::BitMask bitMask;
	std::map<int,int> slotRsrcMap;
	std::map<int,int>::iterator slotRsrcMapItr;

	// Get OVI base resource values
	Core::Resource slot3Rsrc("Slot3", &rsrcValid);
	CHECK(rsrcValid);
	CHECK_EQUAL("OCTAL_VI", slot3Rsrc.getInstrument().getName());
	slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

	Core::Resource slot35Rsrc("Slot35", &rsrcValid);
	CHECK(rsrcValid);
	CHECK_EQUAL("OCTAL_VI", slot35Rsrc.getInstrument().getName());
	slotRsrcMap[35] = slot35Rsrc.getInstrument().getBaseRsrc();

	Core::Resource slot9Rsrc("Slot9", &rsrcValid);
	CHECK(rsrcValid);
	CHECK_EQUAL("OCTAL_VI", slot9Rsrc.getInstrument().getName());
	slotRsrcMap[9] = slot9Rsrc.getInstrument().getBaseRsrc();

	Core::Resource slot41Rsrc("Slot41", &rsrcValid);
	CHECK(rsrcValid);
	CHECK_EQUAL("OCTAL_VI", slot41Rsrc.getInstrument().getName());
	slotRsrcMap[41] = slot41Rsrc.getInstrument().getBaseRsrc();

	rsrcOffset = 0;
	maxChannelsPerBoard = NUM_OVI_RESOURCES;
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );

	for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
		int slotNum = (*slotRsrcMapItr).first;
		int baseRsrc = (*slotRsrcMapItr).second;
		for (int rsrcChn=0; rsrcChn < maxChannelsPerBoard; ++rsrcChn) {
			ConstructNumberedResource("VI", slotNum, baseRsrc, rsrcOffset, rsrcChn, maxChannelsPerBoard, bitMask, name, systemTypeName);
			Core::Resource rsrc(name, &rsrcValid);
#if 0
			std::cout << slotNum << ", " << baseRsrc << ": " << rsrcChn << ", " << name << ", " << rsrc << ", " << rsrcValid << std::endl;
#endif
			CHECK(rsrcValid);
			CHECK_EQUAL(bitMask, rsrc.constructMask());
		}
	}
}
