/*************************************************************************\
 * (c) Copyright 2013 Ltx-Credence Inc, unpublished work.
 *   This computer program includes Confidential, Proprietary Information
 *   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
 *   reproduction is prohibited unless authorized in writing by an officer
 *   of Ltx-Credence.  All Rights Reserved.
 \*************************************************************************/
//-----------------------------------------------------------------------------
// configPhxDctmLIB.cpp
//-----------------------------------------------------------------------------

#include <boost/lexical_cast.hpp>
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h" // To be able to print SimRegtable structure
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/xseries_dctm/DCTMGlobals.h"
#include "config/phx_dctm/DCTM_MatrixDefines.h"
#include <map>
#include <vector>
#include <iomanip>

#include "registers/DCTM.h"

using namespace LTXC;

namespace {
    enum { RESERVED_RESOURCE_SIZE = 192, // Reserved size to force 32bit alignment.
		   USER_ADAPTERBOARD_SIZE = 168,  // 168 resources defined for the AdapterBoard.
		   INST_RESOURCES_USED = 172   // 172 resources user per slot.
	};

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    bool isSim() {
        static bool isSim = dvrMgr->isSimulator();
        return isSim;
    }
}

TEST(configPhxDctmDisplay)
{
    std::cout << "Running DCTM Instruments Display test...\n\n";

	Core::Resource instrRsrcs("_PHX_DCTM");		 // Look for all related instrument resources, including SlotID.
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

    std::cout<<"DCTM: "<<sortList.size()<<" related resources: "<<instrRsrcs
			 <<std::setfill(' ')<<std::endl;
	for(SortedIds::const_iterator itr(sortList.begin()), etr(sortList.end()); itr != etr; ++itr) 
		std::cout<<"    "<<std::left<<std::setw(len)<<itr->first<<std::right<<" == "<<*itr->second<<std::endl;

	std::cout<< "\nDisplay======================================================" << std::endl;

    Core::HWContext hwc;
    Core::Resource allRsrcs("AllSystemResources");

	CHECK_EQUAL("PHX", Core::TesterBusIf().getSystemConfiguratorName());
	//FIXME CHECK_EQUAL("Osprey", Core::TesterBusIf().getSystemTypeName());
	//FIXME CHECK_EQUAL("123", Core::TesterBusIf().getSystemId());

    Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Normal);
    Core::TesterBusIf().displayConfig(std::cout, Core::ConfigDisplay::Extra);
    Core::TesterBus::InstrumentTable::getInstrumentTable().displayConfig(std::cout, Core::ConfigDisplay::Extra);
    std::cout <<" SlotMask=" << Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()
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

TEST(configPhxDctms)
{
    if(!isSim())
        return;

    std::cout << "\nRunning DCTM Instruments test..." << std::endl;

    Core::HWContext hwc;
    bool rsrcValid;
    int instrTypeId = -1;

    // Constants common to all DCTM Instruments
    const std::string parentName ("LTXC");
    const std::string calName    ("CalData");

    const int calStorageSize = 6225920;
    const int histStorageSpace = 2097152;

    // const string pogoId(""); // FIXME When is Instrument::insertPogoMap called?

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
        { 3, "Slot3",  "IMA0_Slot3",  "PHX_DCTM:IMA0_Slot3",  "974-1571", "00", "00.AZ", "AZ", "0" },
        {33, "Slot33", "IMA1_Slot1",  "PHX_DCTM:IMA1_Slot1",  "974-1570", "02", "02.ZA", "ZA", "0" },
        {34, "Slot34", "IMA1_Slot2",  "PHX_DCTM:IMA1_Slot2",  "974-1571", "05", "05.ZB", "ZB", "0" }};

	// Test all DCTM Instruments
	Core::Resource AllDctmRsrc("DCTM", &rsrcValid);
	CHECK_EQUAL(true, rsrcValid);
	int expectRsrcs(USER_ADAPTERBOARD_SIZE * 3);
	expectRsrcs -= 64; //account for no AC in slot33, pnum=1120
	CHECK_EQUAL(expectRsrcs, AllDctmRsrc.getNumResourceItems());

	std::set<int> instrItemIdSet;
	// Test the individual DCTM Instruments
	for (int i=0; i<numInstrs; ++i) {
		// Acquire the objects for testing
		Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
		CHECK(rsrcValid);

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
		const std::string moduleName("DCTM");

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

		int expectRsrcs(INST_RESOURCES_USED);
		const std::string &pNum(instrumentId.partNum());
		bool hasAudio(pNum[pNum.size()-1] & 1);
		if (!hasAudio) expectRsrcs -= 64;
		CHECK_EQUAL(expectRsrcs, rsrc.getNumResourceItems());

		// Check values common to all instruments
		CHECK_EQUAL("PHX_DCTM", inst.getName());
		CHECK_EQUAL("LTXC_PHX_DCTM", inst.getFactoryName());
		CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
		CHECK_EQUAL(((int)RESERVED_RESOURCE_SIZE), inst.getResourceSpaceSize());
		// CHECK_EQUAL(pogoId,            inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

		CHECK_EQUAL("LTXC_PHX_DCTM", instrInfo.getName());
		if(instrTypeId == -1)
			instrTypeId = instrInfo.getInstrTypeId();
		else
			CHECK_EQUAL(instrTypeId, instrInfo.getInstrTypeId());

		CHECK_EQUAL(inst.getBaseRsrc(), instrInfo.getBaseRsrc());
		if (!hasAudio)
			CHECK_EQUAL(inst.getBaseRsrc(), module.getBaseRsrc()-16);
		else
			CHECK_EQUAL(inst.getBaseRsrc(), module.getBaseRsrc());

		CHECK_EQUAL(calStorageSize,    calStorage.getSize());
		CHECK_EQUAL(calName,           calStorage.getName());

		// No test for IdEeprom, other than it exists.
		//  It only contains 1 method Id extraction which must work for instrument existence on the system.
		unsigned int histSpace;
		instrHist.remainingSpace(hwc, &histSpace);
		CHECK_EQUAL(histStorageSpace, histSpace);

		CHECK_EQUAL(true,              bus.isAlive(hwc));

		// Test registerBus entries.
		const char *regBusNames[] = { "Seg0", "Seg1", "BigBus", "CpiCfgBus", "MatrixBus", 0 };
		int j(0);
		for(const char **nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++j) 
			if (j < bus.getRegBuses().size())
				CHECK_EQUAL(*nptr, bus.getRegBuses()[j]->getName(false));
		CHECK_EQUAL(j, bus.getRegBuses().size());

		CHECK_EQUAL(false,             module.validId(hwc)); // Phx DCTM is ported so does NOT have module ID.
		CHECK_EQUAL(true,              module.isAlive(hwc));
		CHECK_EQUAL(moduleName,        module.getName());

		CHECK_EQUAL(parentName,        instrumentId.parentName());
		CHECK_EQUAL("PHX_DCTM",        instrumentId.getName());
		CHECK_EQUAL("LTXC_PHX_DCTM",   instrumentId.getFullName());
		CHECK_EQUAL("PHX_DCTM",        instrumentId.partName());

		CHECK_EQUAL(0,                 histList.size());

		Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
		const char *expFpgas[] = { "CPIxp", "Matrix", "Hydra", "Audio", 0 };
		if (!hasAudio)
			expFpgas[3] = 0; // No audio rider on 1120 board type.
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

namespace {
	std::vector<const Core::ResourceId*> ids;
}

TEST(configVerifyAdapterBoardResources)
{
    if(!isSim())
        return;

    std::cout << "\nRunning DCTM Instrument Numbered Resources test..." << std::endl;

    Core::Resource testGroup;
    bool rsrcValid;
    // Get DCTM base resource values
    Core::Resource slot3Rsrc("Slot3", &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL("PHX_DCTM", slot3Rsrc.getInstrument().getName());
    testGroup += slot3Rsrc;

    Core::Resource slot33Rsrc("Slot33", &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL("PHX_DCTM", slot33Rsrc.getInstrument().getName());
    testGroup += slot33Rsrc;

    Core::Resource slot34Rsrc("Slot34", &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL("PHX_DCTM", slot34Rsrc.getInstrument().getName());
    testGroup += slot34Rsrc;

	const char* port[] = { "_A", "_B", "_C", "_D", "_AltA", "_AltB"};
	const char* pgSuff[] = { "_MH", "_ML", "_HF", "_LF" };

	const char* mtSuff[] = { "_ACMH", "_ACML", "_ACHF", "_ACLF", 
							 "_DCMH", "_DCML", "_DCHF", "_DCLF", "_DCHS", "_DCLS", 
							 "_DZ" };

	Core::ResourceManager &rmgr(Core::ResourceManager::Reference());

	for(Core::SlotRsrcIter sItr(testGroup); !sItr.atEnd(); ++sItr) {
		const Core::Resource &rsrc(*sItr);

		const std::string &pNum(rsrc.getInstrInfo().getId().partNum());
		bool hasAudio(pNum[pNum.size()-1] & 1);
		int slotId(rsrc.getSlotId());

		std::string pogoName, mtxHwName;
		for(int i(0); i < RESERVED_RESOURCE_SIZE; ++i) {

			int chanId(Phoenix::DCTM_MatrixDefines::calcChanId(i));
			int portId(Phoenix::DCTM_MatrixDefines::calcPortId(i));
			int modeId(Phoenix::DCTM_MatrixDefines::calcModeId(i));
			int pgSuffId(Phoenix::DCTM_MatrixDefines::calcDiffId(i) + ((modeId %2) *2));
			int mtSuffId(Phoenix::DCTM_MatrixDefines::calcDiffId(i) + (modeId *2));
			bool isDC(modeId >= 2);
			bool isAlt(portId > 3);

			pogoName  = "Slot";
			pogoName += boost::lexical_cast<std::string>(slotId);
			pogoName += isDC ? ".DCTMDC_" : ".DCTMAC_";
			pogoName += boost::lexical_cast<std::string>(chanId + 1);
			pogoName += port[portId];
			pogoName += pgSuff[pgSuffId];

			mtxHwName  = "Slot";
			mtxHwName += boost::lexical_cast<std::string>(slotId);
			mtxHwName += ".MtxHw_C";
			mtxHwName += boost::lexical_cast<std::string>(chanId + 1);
			mtxHwName += mtSuff[mtSuffId];

			const Core::ResourceId &rId(rmgr.getResourceId(pogoName.c_str()));
			const Core::ResourceId &mId(rmgr.getResourceId(mtxHwName.c_str()));
			if ((isDC || isAlt || hasAudio) && (i < USER_ADAPTERBOARD_SIZE)) {
				CHECK(rId.getMask().isSingle()); 
				const Core::ResourceItem &rItem(rmgr.getResourceItem(rId.getMask().first()));
				int relId(rItem.getInstrRelativeId());
				int mtxId(Phoenix::DCTM_MatrixDefines::calcMatrixId(relId));
				int mtxRly(Phoenix::DCTM_MatrixDefines::calcRlyData(relId));
				int revId(Phoenix::DCTM_MatrixDefines::calcInstrRelId(mtxId, mtxRly));
				const Core::ResourceId &mItem(rmgr.getResourceItem(rItem.getInstrInfo().getBaseRsrc()+mtxId));
				std::cout<<pogoName<<" == "<<i<<"  "<<rItem.getRegisterBus().getName(false)<<"  "<<rId
						 <<" :: MatrixId="<<mtxId-Phoenix::DCTM_MatrixDefines::MatrixBaseOffs
						 <<"x"<<std::hex<<(mtxRly&0x3f)<<std::dec
						 <<" "<<mId.getName()<<" / "<<mItem<<std::endl;
				CHECK_EQUAL(i, relId);
				CHECK_EQUAL(relId, revId);
				CHECK_EQUAL(mItem.getMask(), mId.getMask());
				CHECK(rsrc.fullyContains(rItem));
				CHECK(rsrc.fullyContains(rId));
			}
			else 
				CHECK(rId.getMask().empty()); // Should not have item if No-Audio.
		}
	}
}

//----------------------------------------------------------------------------

