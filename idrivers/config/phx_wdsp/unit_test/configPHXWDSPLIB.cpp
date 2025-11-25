/*************************************************************************\
* (c) Copyright 2021 Cohu Inc,              unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/

//-----------------------------------------------------------------------------
// configPHXWDSPLIB.cpp
// This EUT only works for the scenario of 2 WDSP boards in the config
//-----------------------------------------------------------------------------

#include <unit_test/LtxUtso.h>
#include <map>
#include <vector>
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/jtag/JTagDevice.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "config/icpi_wdsp/WDSPGlobals.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "support_lib/rf_config/RFConfigManager.h"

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

TEST(configPhxWDSPDisplay)
{
    std::cout << "Running WDSP Instruments Display test...\n\n"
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

TEST(configPhxWDSP)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;
  
    std::cout << "Running WDSP Instruments test..." << std::endl;
  
    bool rsrcValid;
    int instrTypeId = -1;
  
    // Constants common to all WDSP Instruments
    std::string const parentName   ("LTXC");
    std::string const instName     ("PHX_WDSP");
    std::string const instIdName   ("PHX_WDSP");
    std::string const partName     ("PHX_WDSP");
    std::string const factoryName  ("LTXC_PHX_WDSP");
    std::string const marketingName("LTXC_PHX_WDSP");
    std::string const fullName     ("LTXC_PHX_WDSP");
    std::string const calName      ("CalData");
    // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
    const int instRsrcSize(WDSP_DIG::MAX_RESOURCES_PER_BOARD+8);
    int const calStorageSize = 6225920;
    int const histStorageSpace = 2097152;
  
    const bool hwAccessOk = false;
    const std::string stateString("Configured");
  
    // Slot specific values
    const int numInstrs = 2;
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
    //                                                                              serialNum
    //                                                                   full           ^    
    //  slot slotStr   indexName  pathName            partNum     var    rev     rev    ^    
    //  ---- --------  ---------  ------------------  ----------  ----  -------  ---   -^-   
        {18, "Slot18", "IMA0_Slot18", "PHX_WDSP:IMA0_Slot18",     "979-1847", "00", "00.03", "03", "0" },
        {19, "Slot19", "IMA0_Slot19", "PHX_WDSP:IMA0_Slot19",     "979-1847", "00", "00.02", "02", "0" }
    };

    // Test all WDSP_DIG Instruments
    const char *name = "PHX_WDSP";
    Core::Resource AllWDSPRsrc(name, &rsrcValid);
    std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
    CHECK_EQUAL(true, rsrcValid);
    std::cout << "Checking(name=" << name << ",size=" << AllWDSPRsrc.getArraySize() << ")" << std::endl;
    CHECK_EQUAL(instRsrcSize * numInstrs, AllWDSPRsrc.getArraySize());
  
    // Test the individual WDSP Instruments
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
        CHECK_EQUAL(marketingName,           instrInfo.getName());
        if (instrTypeId == -1)
            instrTypeId = instrInfo.getInstrTypeId();
        else
            CHECK_EQUAL(instrTypeId,           instrInfo.getInstrTypeId());
        CHECK_EQUAL(instBaseRsrc,            instrInfo.getBaseRsrc());
        CHECK_EQUAL(slotVals[idx].indexName, instrInfo.getIndexName());
        CHECK_EQUAL(slotVals[idx].pathName,  instrInfo.getPathName());
        CHECK_EQUAL(slotVals[idx].slot,      instrInfo.getSlotId());
        CHECK_EQUAL(slotVals[idx].fullRev,   instrInfo.getVRev());
    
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
        #if 0
            for ( int j(0); j < bus.getRegBuses().size(); ++j )
                std::cout << "Bus[" << j << "] = " << bus.getRegBuses()[j]->getName(false) << std::endl;
        #endif
        // Test registerBus entries.
        char const *const regBusNames[] = { "Seg0", "Seg1", "Seg2", "CpiCfgBus", "Plx8724", "AD9689Seg1", "DFA1", "AD9689Seg2", "DFA2", "Kayak", "DigClkBus", 0 };
        int jdx(0);
        for (char const *const *nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++jdx) {
            if (jdx < bus.getRegBuses().size()) {
                CHECK_EQUAL(std::string(*nptr), bus.getRegBuses()[jdx]->getName(false));
            }
        }
        CHECK_EQUAL(jdx, bus.getRegBuses().size());
  
        // Testing information from all InstrumentModules
        int const numModules = 3; // WDSP seg1, seg2, ClkModule, Kayak
        struct ModuleValues {
            std::string name; // module name
            int baserRsrc; // module base resource
        } moduleVals[/*numModules*/] =
            {{"WDSP_DIGSeg1", instBaseRsrc},
             {"WDSP_DIGSeg2", instBaseRsrc + WDSP_DIG::MAX_RESOURCES_PER_SEGMENT},
             {"Kayak", instBaseRsrc}};
  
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
        char const *expFpgas[] = { "CPIn", "Sailboat", "Sailboat", "KayakWdsp", "FlashImage", "FlashImage", 0 };
    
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
                else if (fpga->getName() != "FlashImage" && fpga->getName() != "KayakWdsp")
                    CHECK_EQUAL(*nptr, "Has No JTagDevice for Programming");  // Test that will always fail.
            }
        }
        CHECK_EQUAL(0, fpgas.size()); // Verify we have detected all expected FPGA's.

        ++rItr;
        CHECK(rItr.atEnd());
    }
}

TEST(configPhxWDSPUnNumberedResources)
{
    std::cout << "Running WDSP Instrument Un-Numbered Resources test..." << std::endl;
  
    int rsrcOffset;
    bool rsrcValid;
    int maxChannelsPerBoard;
    std::vector<int> baseRsrcVec;
    Cosmos::BitMask bitMask;
  
    // Get WDSP base resource values
    Core::Resource WDSP_Rsrc("PHX_WDSP", &rsrcValid);
    CHECK(rsrcValid);
  
    for (Core::SlotRsrcIter rItr(WDSP_Rsrc); !rItr.atEnd(); ++rItr) {
        baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
    }
  
    // 2 WDSP Channels, 2 resources 
    rsrcOffset = 0;
    bitMask.clear();
    maxChannelsPerBoard = WDSP_DIG::MAX_RESOURCES_PER_BOARD+8;
    ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
    CHECK_EQUAL(bitMask, WDSP_Rsrc.constructMask());
}

TEST(configPhxWDSPNumberedResources)
{
    std::cout << "Running WDSP Instrument Numbered Resources test..." << std::endl;
  
    bool rsrcValid;
    int rsrcOffset;
    int maxDigChannelsPerBoard, maxSwgChannelsPerBoard;
    std::string name;
    std::map<int,int> slotRsrcMap;
    std::map<int,int>::iterator slotRsrcMapItr;
  
    // Get WDSP base resource values
    Core::Resource slot19Rsrc("Slot19", &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL("PHX_WDSP", slot19Rsrc.getInstrument().getName());
    slotRsrcMap[19] = slot19Rsrc.getInstrument().getBaseRsrc();
  
    Core::Resource slot18Rsrc("Slot18", &rsrcValid);
    CHECK(rsrcValid);
    CHECK_EQUAL("PHX_WDSP", slot18Rsrc.getInstrument().getName());
    slotRsrcMap[18] = slot18Rsrc.getInstrument().getBaseRsrc();
  
    // 2 WDSP Channels per board(slot), 2 resources per slice(channel)
    //const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
  
    int numFound(0); // Verify they are registered to the RfSystem::HwConfigTable as DIG instruments.
    const Core::InstrumentList &iList(RFSystem::HwConfigTable::get().getRegisteredInstruments(Cosmos::PooledString("DIG")));
    for(unsigned int i(0); i< iList.size(); ++i) 
        if (slotRsrcMap.find(iList[i]->getSlotId()) != slotRsrcMap.end()) 
            numFound++;
    CHECK(numFound == slotRsrcMap.size());
#if 0
    std::cout << "numFound = " << numFound << " slotRsrcMap.size()= " << slotRsrcMap.size() << std::endl;
#endif
  
    Cosmos::BitMask bitMask;
    for (slotRsrcMapItr = slotRsrcMap.begin(); slotRsrcMapItr != slotRsrcMap.end(); ++slotRsrcMapItr) {
        int slotNum = (*slotRsrcMapItr).first;
        int baseRsrc = (*slotRsrcMapItr).second;
        int rsrcChn(0);
        for (int sdx(0); sdx < WDSP_DIG::MAX_SEGMENTS_PER_BOARD; ++sdx) {
            for (int rdx(0); rdx < WDSP_DIG::MAX_RESOURCES_PER_SEGMENT; ++rdx, ++rsrcChn) {
                name = Phoenix::PHXResourceHelper::getSlotChannelSyntax(1 + rsrcChn / WDSP_DIG::MAX_RESOURCES_PER_CHANNEL, slotNum, "DIG", (rdx % 2) ? "B" : "A");
                bitMask.clear();
                bitMask += baseRsrc + rsrcChn;
                Core::Resource rsrc(name, &rsrcValid);
#if 0
                std::cout << slotNum << ", " << baseRsrc << ": " << rsrcChn << ", " << name << ", " << rsrc << ", " << rsrcValid << std::endl;
#endif
                CHECK(rsrcValid);
                CHECK_EQUAL(bitMask, rsrc.constructMask());
    
                std::string slotStr(std::to_string(slotNum));
                std::string nameJ(LTXC::WDSP_DIG::UTL_BOARD_NAME_WDSP + slotStr + "_J_" + name.substr(name.find("DIG")));
                bitMask.clear();
                bitMask += baseRsrc + rsrcChn;
                Core::Resource rsrcJ(nameJ, &rsrcValid);        
#if 0
                std::cout << slotNum << ", " << nameJ << ", " << rsrcJ << ", " << rsrcValid << std::endl;
#endif
                CHECK(rsrcValid);
                CHECK_EQUAL(bitMask, rsrc.constructMask());        
    
                // Only 2 Adc resources/Segment (4 per instrument)
                if (rsrcChn >= 4)
                    continue;
                std::string nameAdc(Phoenix::PHXResourceHelper::getSlotChannelSyntax(1 + rsrcChn , slotNum, "DIGADC"));
                bitMask.clear();
                bitMask += baseRsrc + WDSP_DIG::MAX_RESOURCES_PER_BOARD + rsrcChn;
                Core::Resource rsrcAdc(nameAdc, &rsrcValid); 
#if 0
                std::cout << slotNum << ", " << nameAdc << ", " << rsrcAdc << ", " << rsrcValid << std::endl;
#endif
                CHECK(rsrcValid);
                CHECK_EQUAL(bitMask, rsrcAdc.constructMask());
            }
        }
    }
}
