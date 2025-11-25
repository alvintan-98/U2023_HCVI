/*************************************************************************\
* (c) Copyright 2018-2018 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "UnisonDriver.h"
#include "boost/lexical_cast.hpp"
#include "cap/area/CapArea.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/phx_prism/PRISMGlobals.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "core/instrument_generic/generic/InstrumentHistory.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/InstrItemRsrcIter.h"
#include "core/testerbus/resource/InstrTypeRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "cosmlib/time/LoopTimer.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"
#include <iomanip>

using namespace LTXC;
using namespace LTXC::PHX_PRISM;

namespace {
    typedef std::vector<int> RsrcList;
    void ConstructUnNumberedResource(RsrcList const &baseRsrcs, int const rsrcOffset, int const numRsrc, Cosmos::BitMask &bitMask, int const unused) {
        //std::cout << "ConstructUnNumberedResource : numRsrc " << numRsrc << std::endl;
        int rsrcNum = 0;
        int totalRsrcs = numRsrc + unused;
        int halfRsrc = numRsrc / 2;
        for (RsrcList::const_iterator btr(baseRsrcs.begin()), bEnd(baseRsrcs.end()); btr < bEnd; ++btr) {
            for (rsrcNum=0; rsrcNum < totalRsrcs; ++rsrcNum) {
                if ((unused > 0) && (rsrcNum >= halfRsrc) && (rsrcNum < (halfRsrc + unused)))
                    continue;
                bitMask += *btr + rsrcOffset + rsrcNum;
            }
        }
    }
    void ConstructNumberedResource(std::string const &rsrcBaseName, std::string suffix, int const slotNum,
                                   int const segBaseRsrc, int const rsrcChn, int const chanNum,
                                   int const segRscOffset, Cosmos::BitMask &bitMask, std::string &name) {
        bitMask = boost::lexical_cast<std::string>(segBaseRsrc + rsrcChn);
        name = Phoenix::PHXResourceHelper::getSlotChannelSyntax(chanNum, slotNum, rsrcBaseName, suffix);

    }
}

TEST(configPRISMDisplay)
{
    std::cout << "\nRunning PRISM Instruments Display test...\n\n";

    Core::Resource instrRsrcs("_PHX_PRISM");           // Look for all related PRISM instrument resources, including SlotID.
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

    std::cout<<"PRISM: "<<sortList.size()<<" related resources: "<<instrRsrcs <<std::setfill(' ')<<std::endl;
    for(SortedIds::const_iterator itr(sortList.begin()), etr(sortList.end()); itr != etr; ++itr)
    std::cout<<"    "<<std::left<<std::setw(len)<<itr->first<<std::right<<" == "<<*itr->second<<std::endl;

    std::cout<< "\nDisplay======================================================" << std::endl;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource allRsrcs("AllSystemResources");

    CHECK_EQUAL(Core::TesterBusIf().getSystemConfiguratorName(), "PHX");

    Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Normal);
    Core::TesterBusIf().displayConfig(std::cout, Core::ConfigDisplay::Extra);
    Core::TesterBus::InstrumentTable::getInstrumentTable().displayConfig(std::cout, Core::ConfigDisplay::Extra);
    std::cout << " SlotMask=" << Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()
            << "\n\n\nIters======================================================\n"
            << " Iter by IType:" << std::endl;
    for (Core::InstrTypeRsrcIter typeItr(allRsrcs); !typeItr.atEnd(); ++typeItr) {
        Core::InstrumentTypeInfo const &tInfo(typeItr.getInstrTypeInfo());
        std::cout << "  IType:  " << tInfo.getTypeName() << "\n   Rsrc=" << tInfo.getInstrRsrcId() << std::endl;
    }

    std::cout << "\n Iter by Item:" << std::endl;
    for (Core::InstrItemRsrcIter itemItr(allRsrcs); !itemItr.atEnd(); ++itemItr) {
        Core::InstrumentInfo const &iInfo(itemItr.getInstrInfo());
        std::cout << "  Item:  " << iInfo << "\n   Rsrc=" << iInfo.getRsrcId() << std::endl;
    }

    std::cout << "\n Iter by Slot:" << std::endl;
    for (Core::SlotRsrcIter slotItr(allRsrcs); !slotItr.atEnd(); ++slotItr) {
        Core::InstrumentInfo const &iInfo(slotItr.getInstrInfo());
        std::cout<<"  Slot: " << slotItr.getSlotId() << " " << iInfo << std::endl;
    }

    std::cout << "\n Iter by SegBus:" << std::endl;
    for (Core::SegmentRsrcIter segBusItr(allRsrcs); !segBusItr.atEnd(); ++segBusItr) {
        std::cout<<"  SegBus: " << segBusItr.getRegisterBus().getName() << " " << *segBusItr << std::endl;
    }

    std::cout << "\n******* Instrument displayConfig:" << std::endl;
    for (Core::SlotRsrcIter srItr(allRsrcs); !srItr.atEnd(); ++srItr) {
        Core::HWContext::ResourcePusher push(hwc, *srItr);
        Core::Instrument const &inst(srItr.getInstrument());
        std::cout << "\n  Slot: " << srItr.getSlotId() << " " << inst << std::endl;
        inst.displayConfig(hwc, std::cout, static_cast<Core::ConfigDisplay::Flags>(0xffff), "  ");
    }

    std::cout << "\n******* RegBus by type display:" << std::endl;
    for (Core::InstrTypeRsrcIter regBusItr(instrRsrcs); !regBusItr.atEnd(); ++regBusItr) {
        Core::InstrumentTypeInfo const &tInfo(regBusItr.getInstrTypeInfo());
        Core::Instrument const &inst(Core::SlotRsrcIter(*regBusItr).getInstrument());
        Core::InstrumentBusSM::RegBusTable const &rbTbl(inst.getBus().getRegBuses());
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

    std::cout << "\n******* Event Capability display:" << std::endl;
    Cosmos::CapArea::rootArea("")->setS("TesterBus.Event.Capability.Display", ""); // rootArea("") to force get current local cap worker
}

TEST(configPRISM)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;

    std::cout << "\nRunning PRISM Instruments test..." << std::endl;

    bool rsrcValid;
    int instrTypeId = -1;

    // Constants common to all PRISM Instruments
    std::string const parentName ("LTXC");
    std::string const instName   (UTL_PHX_BOARD_NAME_PRISM);
    std::string const instIdName (UTL_PHX_BOARD_NAME_PRISM);
    std::string const partName   (UTL_PHX_BOARD_NAME_PRISM);
    std::string const factoryName(UTL_PHX_INSTRUMENT_FAC_PRISM);
    std::string const fullName   (UTL_PHX_INSTRUMENT_FAC_PRISM);
    std::string const calName    ("CalData");
    // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
    int const instRsrcSize((MAX_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_RESOURCES_PER_SEGMENT_DIGPRISM + MAX_ALT_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_ALT_RESOURCES_PER_SEGMENT_DIGPRISM + MAX_VCOM_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_VCOM_RESOURCES_PER_SEGMENT_DIGPRISM + MAX_VCOM_ALT_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_VCOM_ALT_RESOURCES_PER_SEGMENT_DIGPRISM) * MAX_SEGMENTS_AWGPRISM);
    int const unusedRsrcPerSegment (28);
    int const calStorageSize = 6225920;
    int const histStorageSpace = 2097152;
    bool const hwAccessOk = false;
    std::string const stateString("Configured");

    // Slot specific values
    int const numInstrs = 3;
    struct SlotValues {
        int slot;
        std::string slotStr;
        std::string indexName;
        std::string pathName;
        std::string partNum;
        std::string fullRev;   // derived from (version.revision)
        std::string variation; // equivalent to FlashHeader.version
        std::string revision;  // equivalent to FlashHeader.revision
        std::string serialNum; // Optional field in user_config
        // comment, uniqueId not tested.
    } slotVals[numInstrs] = {
        { 3 , "Slot3",  "IMA0_Slot3",  "PHX_PRISM:IMA0_Slot3", "979-1777", "01.AA", "01", "AA", "88880000" },
        { 4 , "Slot4",  "IMA0_Slot4",  "PHX_PRISM:IMA0_Slot4", "979-1777", "02.AB", "02", "AB", "88880001" },
        { 33, "Slot33", "IMA1_Slot1",  "PHX_PRISM:IMA1_Slot1", "979-1777", "03.BC", "03", "BC", "88880002" }
    };

    // Test all PRISM Instruments
    Core::Resource AllPRISMRsrc("PHX_PRISM", &rsrcValid);
    int const prismArraySize (AllPRISMRsrc.getArraySize());
    const char *name = "PHX_PRISM";
    std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
    CHECK(rsrcValid);
    std::cout << "Checking(name=" << name << ",size=" << prismArraySize << ")" << std::endl;
    std::cout << "name = " << AllPRISMRsrc.getName() << std::endl;
    CHECK_EQUAL(instRsrcSize * numInstrs, prismArraySize);

    // Test the individual PRISM Instruments
    for (int idx = 0; idx < numInstrs; ++idx) {
        // Acquire the objects for testing
        Core::Resource rsrc(slotVals[idx].slotStr, &rsrcValid);
        int const rsrcArraySize (rsrc.getArraySize());
        CHECK(rsrcValid);
        CHECK_EQUAL(instRsrcSize, rsrcArraySize);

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
        CHECK_EQUAL(MAX_RESOURCES_PER_BOARD, inst.getResourceSpaceSize());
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
        char const *const regBusNames[] = { "Seg0", "Seg1", "Seg2", "Seg3", "Seg4", "CpiCfgBus", "CPLD", 0 };
        int jdx(0);
        for (char const *const *nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++jdx) {
            if (jdx < bus.getRegBuses().size()) {
                CHECK_EQUAL(std::string(*nptr), bus.getRegBuses()[jdx]->getName(false));
            }
        }
        CHECK_EQUAL(jdx, bus.getRegBuses().size());

        // Testing information from all InstrumentModules
        int const numModules = 4;
        struct ModuleValues {
            std::string name; // module name
            int baserRsrc; // module base resource
        } moduleVals[/*numModules*/] = {
            {"Seg1", instBaseRsrc + (MAX_RESOURCES_PER_SEGMENT) * 0},
            {"Seg2", instBaseRsrc + (MAX_RESOURCES_PER_SEGMENT) * 1},
            {"Seg3", instBaseRsrc + (MAX_RESOURCES_PER_SEGMENT) * 2},
            {"Seg4", instBaseRsrc + (MAX_RESOURCES_PER_SEGMENT) * 3}
        };

        for (int mdx = 0; mdx < numModules; ++mdx) {
            Core::InstrumentModule &module(inst.getModule(moduleVals[mdx].name));
            Core::ResourceId const &rscIdMod(module.getRsrcId());
            Cosmos::BitMask const &rsrcList(module.getRsrcList());
            CHECK_EQUAL(true, module.validId(hwc));
            CHECK_EQUAL(true, module.isAlive(hwc));
            CHECK_EQUAL(moduleVals[mdx].baserRsrc, module.getBaseRsrc());
            CHECK_EQUAL(moduleVals[mdx].name, module.getName());
        }

        // Testing information from all Fpgas
        Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
        char const *expFpgas[] = { "CPIq", "PRISM", "PRISM", "PRISM", "PRISM", "PRISMCPLD", 0 };

        inst.gatherFpgas(hwc, fpgas, "*");
        for (char const **nptr(&expFpgas[0]); *nptr != 0; ++nptr)
        {
            Core::Fpga *fpga(0);
            for (Core::FpgaList::iterator itr(fpgas.begin()), iEnd(fpgas.end()); itr != iEnd; ++itr)
            {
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
                else
                    CHECK_EQUAL(*nptr, "Has No JTagDevice for Programming");  // Test that will always fail.
            }
        }
        CHECK_EQUAL(0, fpgas.size()); // Verify we have detected all expected FPGA's.

        ++rItr;
        CHECK(rItr.atEnd());
    }
}

TEST(configPRISMUnNumberedResources)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;

    std::cout << "\nRunning PRISM Instrument Un-Numbered Resources test..." << std::endl;
    // Get AWGPRISM base resource values
    {
        int rsrcOffset = 0;
        bool rsrcValid = false;
        int maxRsrcPerSegment = MAX_RESOURCES_PER_SEGMENT;
        RsrcList baseRsrcVecAWGPRISM, baseRsrcVecAWGPrismVCOM, baseRsrcVecAWGPrismALT, baseRsrcVecAWGPrismVCOM_ALT;
        Cosmos::BitMask bitMask;

        Core::Resource AWGPRISM_Rsrc(UTL_PHX_HWTYPE_AWGPRISM, &rsrcValid);
        const char *name = UTL_PHX_HWTYPE_AWGPRISM;
        std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);

        for (Core::SlotRsrcIter awgItr(AWGPRISM_Rsrc); !awgItr.atEnd(); ++awgItr)
            baseRsrcVecAWGPRISM.push_back(awgItr->getInstrument().getBaseRsrc());

        bitMask.clear();
        for (int segIdx=0; segIdx < MAX_SEGMENTS_AWGPRISM; ++segIdx) {
            int segRsrcOffset = (segIdx * maxRsrcPerSegment);
            ConstructUnNumberedResource(baseRsrcVecAWGPRISM, segRsrcOffset, MAX_RESOURCES_PER_SEGMENT_AWGPRISM, bitMask, 0);
        }
        std::cout << "Checking(bitmask="
                  << '"' << bitMask << '"' << "=="
                  << '"' << AWGPRISM_Rsrc.constructMask() << '"' << ")" << std::endl;
        CHECK_EQUAL(bitMask, AWGPRISM_Rsrc.constructMask());

        // AWGPRISM ALT
        rsrcValid = false;
        Core::Resource AWGPRISM_ALT_Rsrc(UTL_PHX_HWTYPE_AWGPRISM_ALT, &rsrcValid);
        const char *nameAlt = UTL_PHX_HWTYPE_AWGPRISM_ALT;
        std::cout << "Checking(name=" << nameAlt << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);

        for (Core::SlotRsrcIter awgAltItr(AWGPRISM_ALT_Rsrc); !awgAltItr.atEnd(); ++awgAltItr)
            baseRsrcVecAWGPrismALT.push_back(awgAltItr->getInstrument().getBaseRsrc());

        bitMask.clear();
        for (int segIdx=0; segIdx < MAX_SEGMENTS_AWGPRISM; ++segIdx) {
            int segRsrcOffset = (segIdx * maxRsrcPerSegment) + MAX_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_RESOURCES_PER_SEGMENT_DIGPRISM;
            int unusedRsrcs (2);
            ConstructUnNumberedResource(baseRsrcVecAWGPrismALT, segRsrcOffset, MAX_ALT_RESOURCES_PER_SEGMENT_AWGPRISM, bitMask, unusedRsrcs);
        }
        std::cout << "Checking(bitmask="
                  << '"' << bitMask << '"' << "=="
                  << '"' << AWGPRISM_ALT_Rsrc.constructMask() << '"' << ")" << std::endl;
        CHECK_EQUAL(bitMask, AWGPRISM_ALT_Rsrc.constructMask());

        // AWGPRISM VCOM
        rsrcValid = false;
        Core::Resource AWGPRISM_VCOM_Rsrc(UTL_PHX_HWTYPE_AWGPRISM_VCOM, &rsrcValid);
        const char *nameVcom = UTL_PHX_HWTYPE_AWGPRISM_VCOM;
        std::cout << "Checking(name=" << nameVcom << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);

        for (Core::SlotRsrcIter awgVcomItr(AWGPRISM_VCOM_Rsrc); !awgVcomItr.atEnd(); ++awgVcomItr)
            baseRsrcVecAWGPrismVCOM.push_back(awgVcomItr->getInstrument().getBaseRsrc());

        bitMask.clear();
        for (int segIdx=0; segIdx < MAX_SEGMENTS_AWGPRISM; ++segIdx) {
            int segRsrcOffset = (segIdx * maxRsrcPerSegment) + MAX_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_RESOURCES_PER_SEGMENT_DIGPRISM + MAX_ALT_RESOURCES_PER_SEGMENT_AWGPRISM + 4 + MAX_ALT_RESOURCES_PER_SEGMENT_DIGPRISM + 4;
            int unusedRsrcs (2);
            ConstructUnNumberedResource(baseRsrcVecAWGPrismVCOM, segRsrcOffset, MAX_VCOM_RESOURCES_PER_SEGMENT_AWGPRISM, bitMask, unusedRsrcs);
        }
        std::cout << "Checking(bitmask="
                  << '"' << bitMask << '"' << "=="
                  << '"' << AWGPRISM_VCOM_Rsrc.constructMask() << '"' << ")" << std::endl;
        CHECK_EQUAL(bitMask, AWGPRISM_VCOM_Rsrc.constructMask());

        // AWGPRISM VCOM ALT
        rsrcValid = false;
        Core::Resource AWGPRISM_VCOMALT_Rsrc(UTL_PHX_HWTYPE_AWGPRISM_VCOM_ALT, &rsrcValid);
        const char *nameVcomAlt = UTL_PHX_HWTYPE_AWGPRISM_VCOM_ALT;
        std::cout << "Checking(name=" << nameVcomAlt << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);

        for (Core::SlotRsrcIter awgVcomAltItr(AWGPRISM_VCOMALT_Rsrc); !awgVcomAltItr.atEnd(); ++awgVcomAltItr)
            baseRsrcVecAWGPrismVCOM_ALT.push_back(awgVcomAltItr->getInstrument().getBaseRsrc());

        bitMask.clear();
        for (int segIdx=0; segIdx < MAX_SEGMENTS_AWGPRISM; ++segIdx) {
            int segRsrcOffset = (segIdx * maxRsrcPerSegment) + MAX_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_RESOURCES_PER_SEGMENT_DIGPRISM + MAX_ALT_RESOURCES_PER_SEGMENT_AWGPRISM + 4 + MAX_ALT_RESOURCES_PER_SEGMENT_DIGPRISM + 4 + MAX_VCOM_RESOURCES_PER_SEGMENT_AWGPRISM + 4 + MAX_VCOM_RESOURCES_PER_SEGMENT_DIGPRISM + 4;
            int unusedRsrcs (3);
            ConstructUnNumberedResource(baseRsrcVecAWGPrismVCOM_ALT, segRsrcOffset, MAX_VCOM_ALT_RESOURCES_PER_SEGMENT_AWGPRISM, bitMask, unusedRsrcs);
        }
        std::cout << "Checking(bitmask="
                  << '"' << bitMask << '"' << "=="
                  << '"' << AWGPRISM_VCOMALT_Rsrc.constructMask() << '"' << ")" << std::endl;
        CHECK_EQUAL(bitMask, AWGPRISM_VCOMALT_Rsrc.constructMask());
    }
    // Get DIGPRISM base resource values
    {
        int rsrcOffset = 0;
        bool rsrcValid = false;
        int maxRsrcPerSegment = MAX_RESOURCES_PER_SEGMENT;
        RsrcList baseRsrcVecDIGPRISM, baseRsrcVecDIGPrismALT, baseRsrcVecDIGPrismVCOM, baseRsrcVecDIGPrismVCOM_ALT;
        Cosmos::BitMask bitMask;

        Core::Resource DIGPRISM_Rsrc(UTL_PHX_HWTYPE_DIGPRISM, &rsrcValid);
        const char *name = UTL_PHX_HWTYPE_DIGPRISM;
        std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);

        for (Core::SlotRsrcIter digItr(DIGPRISM_Rsrc); !digItr.atEnd(); ++digItr)
            baseRsrcVecDIGPRISM.push_back(digItr->getInstrument().getBaseRsrc());

        bitMask.clear();
        for (int segIdx=0; segIdx < MAX_SEGMENTS_DIGPRISM; ++segIdx) {
            int segRsrcOffset = (segIdx * maxRsrcPerSegment) + MAX_RESOURCES_PER_SEGMENT_AWGPRISM;
            ConstructUnNumberedResource(baseRsrcVecDIGPRISM, segRsrcOffset, MAX_RESOURCES_PER_SEGMENT_DIGPRISM, bitMask, 0);
        }
        std::cout << "Checking(bitmask="
                  << '"' << bitMask << '"' << "=="
                  << '"' << DIGPRISM_Rsrc.constructMask() << '"' << ")" << std::endl;
        CHECK_EQUAL(bitMask, DIGPRISM_Rsrc.constructMask());

        // DIGPRISM ALT
        rsrcValid = false;
        Core::Resource DIGPRISM_ALT_Rsrc(UTL_PHX_HWTYPE_DIGPRISM_ALT, &rsrcValid);
        const char *nameAlt = UTL_PHX_HWTYPE_DIGPRISM_ALT;
        std::cout << "Checking(name=" << nameAlt << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);

        for (Core::SlotRsrcIter digAltItr(DIGPRISM_ALT_Rsrc); !digAltItr.atEnd(); ++digAltItr)
            baseRsrcVecDIGPrismALT.push_back(digAltItr->getInstrument().getBaseRsrc());

        bitMask.clear();
        for (int segIdx=0; segIdx < MAX_SEGMENTS_DIGPRISM; ++segIdx) {
            int segRsrcOffset = (segIdx * maxRsrcPerSegment) + MAX_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_RESOURCES_PER_SEGMENT_DIGPRISM + MAX_ALT_RESOURCES_PER_SEGMENT_AWGPRISM + 4;
            int unusedRsrcs (2);
            ConstructUnNumberedResource(baseRsrcVecDIGPrismALT, segRsrcOffset, MAX_ALT_RESOURCES_PER_SEGMENT_DIGPRISM, bitMask, unusedRsrcs);
        }
        std::cout << "Checking(bitmask="
                  << '"' << bitMask << '"' << "=="
                  << '"' << DIGPRISM_ALT_Rsrc.constructMask() << '"' << ")" << std::endl;
        CHECK_EQUAL(bitMask, DIGPRISM_ALT_Rsrc.constructMask());

        // DIGPRISM VCOM
        rsrcValid = false;
        Core::Resource DIGPRISM_VCOM_Rsrc(UTL_PHX_HWTYPE_DIGPRISM_VCOM, &rsrcValid);
        const char *nameVcom = UTL_PHX_HWTYPE_DIGPRISM_VCOM;
        std::cout << "Checking(name=" << nameVcom << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);

        for (Core::SlotRsrcIter digVcomItr(DIGPRISM_VCOM_Rsrc); !digVcomItr.atEnd(); ++digVcomItr)
            baseRsrcVecDIGPrismVCOM.push_back(digVcomItr->getInstrument().getBaseRsrc());

        bitMask.clear();
        for (int segIdx=0; segIdx < MAX_SEGMENTS_DIGPRISM; ++segIdx) {
            int segRsrcOffset = (segIdx * maxRsrcPerSegment) + MAX_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_RESOURCES_PER_SEGMENT_DIGPRISM + MAX_ALT_RESOURCES_PER_SEGMENT_AWGPRISM + 4 + MAX_ALT_RESOURCES_PER_SEGMENT_DIGPRISM + 4 + MAX_VCOM_RESOURCES_PER_SEGMENT_AWGPRISM + 4;
            int unusedRsrcs (2);
            ConstructUnNumberedResource(baseRsrcVecDIGPrismVCOM, segRsrcOffset, MAX_VCOM_RESOURCES_PER_SEGMENT_DIGPRISM, bitMask, unusedRsrcs);
        }
        std::cout << "Checking(bitmask="
                  << '"' << bitMask << '"' << "=="
                  << '"' << DIGPRISM_VCOM_Rsrc.constructMask() << '"' << ")" << std::endl;
        CHECK_EQUAL(bitMask, DIGPRISM_VCOM_Rsrc.constructMask());

        // DIGPRISM VCOM ALT
        rsrcValid = false;
        Core::Resource DIGPRISM_VCOMALT_Rsrc(UTL_PHX_HWTYPE_DIGPRISM_VCOM_ALT, &rsrcValid);
        const char *nameVcomAlt = UTL_PHX_HWTYPE_DIGPRISM_VCOM_ALT;
        std::cout << "Checking(name=" << nameVcomAlt << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);

        for (Core::SlotRsrcIter digVcomAltItr(DIGPRISM_VCOMALT_Rsrc); !digVcomAltItr.atEnd(); ++digVcomAltItr)
            baseRsrcVecDIGPrismVCOM_ALT.push_back(digVcomAltItr->getInstrument().getBaseRsrc());

        bitMask.clear();
        for (int segIdx=0; segIdx < MAX_SEGMENTS_DIGPRISM; ++segIdx) {
            int segRsrcOffset = (segIdx * maxRsrcPerSegment) + MAX_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_RESOURCES_PER_SEGMENT_DIGPRISM + MAX_ALT_RESOURCES_PER_SEGMENT_AWGPRISM + 4 + MAX_ALT_RESOURCES_PER_SEGMENT_DIGPRISM + 4 + MAX_VCOM_RESOURCES_PER_SEGMENT_AWGPRISM + 4 + MAX_VCOM_RESOURCES_PER_SEGMENT_DIGPRISM + 4 + MAX_VCOM_ALT_RESOURCES_PER_SEGMENT_AWGPRISM + 6;
            int unusedRsrcs(3);
            ConstructUnNumberedResource(baseRsrcVecDIGPrismVCOM_ALT, segRsrcOffset, MAX_VCOM_ALT_RESOURCES_PER_SEGMENT_DIGPRISM, bitMask, unusedRsrcs);
        }
        std::cout << "Checking(bitmask="
                  << '"' << bitMask << '"' << "=="
                  << '"' << DIGPRISM_VCOMALT_Rsrc.constructMask() << '"' << ")" << std::endl;
        CHECK_EQUAL(bitMask, DIGPRISM_VCOMALT_Rsrc.constructMask());
    }
}

TEST(configPRISMNumberedResources)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;

    std::cout << "\nRunning PRISM Instrument Numbered Resources test..." << std::endl;
    {
        bool rsrcValid = false;
        std::string instrName("PHX_PRISM");
        std::string name;
        Cosmos::BitMask bitMask;
        typedef std::map<int,int> SlotRsrcMap;
        SlotRsrcMap slotRsrcMap;

        // Get PRISM base resource values
        Core::Resource slot3Rsrc("Slot3", &rsrcValid);
        CHECK(rsrcValid);
        CHECK_EQUAL(instrName, slot3Rsrc.getInstrument().getName());
        std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

        Core::Resource slot4Rsrc("Slot4", &rsrcValid);
        std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);
        CHECK_EQUAL(instrName, slot4Rsrc.getInstrument().getName());
        slotRsrcMap[4] = slot4Rsrc.getInstrument().getBaseRsrc();

        Core::Resource slot33Rsrc("Slot33", &rsrcValid);
        std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);
        CHECK_EQUAL(instrName, slot33Rsrc.getInstrument().getName());
        slotRsrcMap[33] = slot33Rsrc.getInstrument().getBaseRsrc();

        // 64*4 PRISM resources per board
        int maxSegmentsPerBoard = MAX_SEGMENTS_AWGPRISM;
        int maxResourcesPerSegmentAwgPrism = MAX_RESOURCES_PER_SEGMENT_AWGPRISM;
        int maxResourcesPerSegmentDigPrism = MAX_RESOURCES_PER_SEGMENT_DIGPRISM;
        int maxResourcesPerSegment = MAX_RESOURCES_PER_SEGMENT;
        std::string suffix ("");
        int chanNum (0);
        for (SlotRsrcMap::iterator str(slotRsrcMap.begin()), sEnd(slotRsrcMap.end()); str != sEnd; ++str) {
            int slotNum = str->first;
            int baseRsrc = str->second;
            int vcomChanAwg(1), vcomChanDig(1), altChanAwg(1), altChanDig(1), vcomAltChanAwg(1), vcomAltChanDig(1);
            int altAwgOffset = maxResourcesPerSegmentAwgPrism + maxResourcesPerSegmentDigPrism + MAX_ALT_RESOURCES_PER_SEGMENT_AWGPRISM + 4;
            int altDigOffset = altAwgOffset + MAX_ALT_RESOURCES_PER_SEGMENT_DIGPRISM + 4;
            int vcomAwgOffset = altDigOffset + MAX_VCOM_RESOURCES_PER_SEGMENT_AWGPRISM + 4;
            int vcomDigOffset = vcomAwgOffset + MAX_VCOM_RESOURCES_PER_SEGMENT_DIGPRISM + 4;
            int altVcomAwgOffset = vcomDigOffset + MAX_VCOM_ALT_RESOURCES_PER_SEGMENT_AWGPRISM + 6;
            int altVcomDigOffset = altVcomAwgOffset + MAX_VCOM_ALT_RESOURCES_PER_SEGMENT_DIGPRISM + 6;
            for (int segIdx=0; segIdx < maxSegmentsPerBoard; ++segIdx) {
                int baseSegIdx = baseRsrc + (maxResourcesPerSegment * segIdx);
                std::string rsrcBaseName("AWG");
                for (int rsrcChn=0; rsrcChn < maxResourcesPerSegmentAwgPrism; ++rsrcChn) {
                    if      ((rsrcChn % 4) == 0) suffix = "AP";
                    else if ((rsrcChn % 4) == 1) suffix = "AN";
                    else if ((rsrcChn % 4) == 2) suffix = "BP";
                    else                         suffix = "BN";
                    chanNum = ((rsrcChn < 4) ? 1 : 2) + (segIdx * 2);
                    ConstructNumberedResource(rsrcBaseName, suffix, slotNum, baseSegIdx, rsrcChn, chanNum, (maxResourcesPerSegment*segIdx), bitMask, name);
                    Core::Resource rsrc(name, &rsrcValid);
                    CHECK(rsrcValid);
                    CHECK_EQUAL(bitMask, rsrc.constructMask());
                }
                rsrcBaseName = "DIG";
                for (int rsrcChn=maxResourcesPerSegmentAwgPrism; rsrcChn < (maxResourcesPerSegmentAwgPrism + maxResourcesPerSegmentDigPrism); ++rsrcChn) {
                    if      ((rsrcChn % 4) == 0) suffix = "AP";
                    else if ((rsrcChn % 4) == 1) suffix = "AN";
                    else if ((rsrcChn % 4) == 2) suffix = "BP";
                    else                         suffix = "BN";
                    chanNum = ((rsrcChn < 12) ? 1 : 2) + (segIdx * 2);
                    ConstructNumberedResource(rsrcBaseName, suffix, slotNum, baseSegIdx, rsrcChn, chanNum, (maxResourcesPerSegment*segIdx), bitMask, name);
                    Core::Resource rsrc(name, &rsrcValid);
                    CHECK(rsrcValid);
                    CHECK_EQUAL(bitMask, rsrc.constructMask());
                }
                rsrcBaseName = "AWG";
                for (int rsrcChn=(maxResourcesPerSegmentAwgPrism + maxResourcesPerSegmentDigPrism); rsrcChn < altAwgOffset; ++rsrcChn) {
                    if (rsrcChn == 18 || rsrcChn == 19 || rsrcChn == 22 || rsrcChn == 23)
                        continue;
                    if ((rsrcChn % 2) == 0) suffix = "ALTP";
                    else                    suffix = "ALTN";
                    ConstructNumberedResource(rsrcBaseName, suffix, slotNum, baseSegIdx, rsrcChn, altChanAwg, (maxResourcesPerSegment*segIdx), bitMask, name);
                    Core::Resource rsrc(name, &rsrcValid);
                    CHECK(rsrcValid);
                    CHECK_EQUAL(bitMask, rsrc.constructMask());
                    if (rsrcChn % 2)
                        ++altChanAwg;
                }
                rsrcBaseName = "DIG";
                for (int rsrcChn=altAwgOffset; rsrcChn < altDigOffset; ++rsrcChn) {
                    if (rsrcChn == 26 || rsrcChn == 27 || rsrcChn == 30 || rsrcChn == 31)
                        continue;
                    if ((rsrcChn % 2) == 0) suffix = "ALTP";
                    else                    suffix = "ALTN";
                    ConstructNumberedResource(rsrcBaseName, suffix, slotNum, baseSegIdx, rsrcChn, altChanDig, (maxResourcesPerSegment*segIdx), bitMask, name);
                    Core::Resource rsrc(name, &rsrcValid);
                    CHECK(rsrcValid);
                    CHECK_EQUAL(bitMask, rsrc.constructMask());
                    if (rsrcChn % 2)
                        ++altChanDig;
                }

                rsrcBaseName = "AWG";
                for (int rsrcChn=altDigOffset; rsrcChn < vcomAwgOffset; ++rsrcChn) {
                    if (rsrcChn == 34 || rsrcChn == 35 || rsrcChn == 38 || rsrcChn == 39)
                        continue;
                    if ((rsrcChn % 2) == 0) suffix = "VCM1";
                    else                    suffix = "VCM2";
                    ConstructNumberedResource(rsrcBaseName, suffix, slotNum, baseSegIdx, rsrcChn, vcomChanAwg, (maxResourcesPerSegment*segIdx), bitMask, name);
                    Core::Resource rsrc(name, &rsrcValid);
                    CHECK(rsrcValid);
                    CHECK_EQUAL(bitMask, rsrc.constructMask());
                    if (rsrcChn % 2)
                        ++vcomChanAwg;
                }
                rsrcBaseName = "DIG";
                for (int rsrcChn=vcomAwgOffset; rsrcChn < vcomDigOffset; ++rsrcChn) {
                    if (rsrcChn == 42 || rsrcChn == 43 || rsrcChn == 46 || rsrcChn == 47)
                        continue;
                    if ((rsrcChn % 2) == 0) suffix = "VCM1";
                    else                    suffix = "VCM2";
                    ConstructNumberedResource(rsrcBaseName, suffix, slotNum, baseSegIdx, rsrcChn, vcomChanDig, (maxResourcesPerSegment*segIdx), bitMask, name);
                    Core::Resource rsrc(name, &rsrcValid);
                    CHECK(rsrcValid);
                    CHECK_EQUAL(bitMask, rsrc.constructMask());
                    if (rsrcChn % 2)
                        ++vcomChanDig;
                }

                rsrcBaseName = "AWG";
                for (int rsrcChn=vcomDigOffset; rsrcChn < altVcomAwgOffset; ++rsrcChn) {
                    if (rsrcChn == 49 || rsrcChn == 50 || rsrcChn == 51 || rsrcChn == 53 || rsrcChn == 54 || rsrcChn == 55)
                        continue;
                    suffix = "VCM_ALT";
                    ConstructNumberedResource(rsrcBaseName, suffix, slotNum, baseSegIdx, rsrcChn, vcomAltChanAwg, (maxResourcesPerSegment*segIdx), bitMask, name);
                    Core::Resource rsrc(name, &rsrcValid);
                    CHECK(rsrcValid);
                    CHECK_EQUAL(bitMask, rsrc.constructMask());
                    ++vcomAltChanAwg;
                }
                rsrcBaseName = "DIG";
                for (int rsrcChn=altVcomAwgOffset; rsrcChn < altVcomDigOffset; ++rsrcChn) {
                    if (rsrcChn == 57 || rsrcChn == 58 || rsrcChn == 59 || rsrcChn == 61 || rsrcChn == 62 || rsrcChn == 63)
                        continue;
                    suffix = "VCM_ALT";
                    ConstructNumberedResource(rsrcBaseName, suffix, slotNum, baseSegIdx, rsrcChn, vcomAltChanDig, (maxResourcesPerSegment*segIdx), bitMask, name);
                    Core::Resource rsrc(name, &rsrcValid);
                    CHECK(rsrcValid);
                    CHECK_EQUAL(bitMask, rsrc.constructMask());
                    ++vcomAltChanDig;
                }
            }
        }
    }
}

TEST(checkPRISMRuntimeTagSpeed)
{
    Core::Resource instrRsrcs("PHX_PRISM");          // Look for all related PRISM instrument resources, including SlotID.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    std::cout << "\nRunning PRISM register Tag round-trip timing measurement..." << std::endl;

    int loopSize(10);

    std::map<int,Cosmos::LoopTimer> segLoopTimers;

    hwc.usDelay() |= 1000;
    hwc.usDelay().wait(); // Wait for prior IO before starting test.

    for(Core::SegmentRsrcIter segItr(instrRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        Cosmos::LoopTimer &segTimer(segLoopTimers[segItr.getIterId()]);
        segTimer = segItr.getRegisterBus().getName();
        while(segTimer.loopTag(loopSize)) reg.waitForTag(reg.getTag(0));
    }

    for(Core::SegmentRsrcIter segItr(instrRsrcs); !segItr.atEnd(); ++segItr) {
        Cosmos::LoopTimer &segTimer(segLoopTimers[segItr.getIterId()]);
        std::cout<<"  Segment TagTime: "<<segTimer<<std::endl;
    }

}

TEST(checkRelativeId)
{
    std::cout << "\nRunning PRISMResourceItem getInstrRelativeId() test..." << std::endl;
    Core::HWContext &hwc (Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    bool rsrcValid;

    static Core::Resource digVcmAltRsrc("DIGPRISM_VCM_ALT");

    Core::Resource dspRsrcSlot3("PRISM_DSP");
    Core::Resource altpRsrcSlot3("PRISM_ALTP");
    Core::Resource altnRsrcSlot3("PRISM_ALTN");
    Core::Resource vcm1RsrcSlot3("PRISM_VCM1");
    Core::Resource vcm2RsrcSlot3("PRISM_VCM2");
    Core::Resource vcmAltRsrcSlot3("AWGPRISM_VCM_ALT");
    vcmAltRsrcSlot3 |= digVcmAltRsrc;
    Core::Resource slot3rsrc("Slot3", &rsrcValid);
    CHECK(rsrcValid);

    dspRsrcSlot3 &= slot3rsrc;
    altpRsrcSlot3 &= slot3rsrc;
    altnRsrcSlot3 &= slot3rsrc;
    vcm1RsrcSlot3 &= slot3rsrc;
    vcm2RsrcSlot3 &= slot3rsrc;
    vcmAltRsrcSlot3 &= slot3rsrc;

    std::cout << "Checking DSP relative ID's. \nResources (" << dspRsrcSlot3 << ")" << std::endl;
    int relativeId(0);
    for (Core::RsrcItemIter rItr(dspRsrcSlot3); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        ++relativeId;
    }

    std::cout << "Checking ALTP relative ID's. \nResources (" << altpRsrcSlot3 << ")" << std::endl;
    relativeId = 0;
    for (Core::RsrcItemIter rItr(altpRsrcSlot3); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }

    std::cout << "Checking ALTN relative ID's. \nResources (" << altnRsrcSlot3 << ")" << std::endl;
    relativeId = 1;
    for (Core::RsrcItemIter rItr(altnRsrcSlot3); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }

    std::cout << "Checking VCM1 relative ID's. \nResources (" << vcm1RsrcSlot3 << ")" << std::endl;
    relativeId = 0;
    for (Core::RsrcItemIter rItr(vcm1RsrcSlot3); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }

    std::cout << "Checking VCM2 relative ID's. \nResources (" << vcm2RsrcSlot3 << ")" << std::endl;
    relativeId = 1;
    for (Core::RsrcItemIter rItr(vcm2RsrcSlot3); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }

    std::cout << "Checking VCM_ALT relative ID's. \nResources (" << vcmAltRsrcSlot3 << ")" << std::endl;
    relativeId = 0;
    for (Core::RsrcItemIter rItr(vcmAltRsrcSlot3); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }


    Core::Resource dspRsrcSlot4("PRISM_DSP");
    Core::Resource altpRsrcSlot4("PRISM_ALTP");
    Core::Resource altnRsrcSlot4("PRISM_ALTN");
    Core::Resource vcm1RsrcSlot4("PRISM_VCM1");
    Core::Resource vcm2RsrcSlot4("PRISM_VCM2");
    Core::Resource vcmAltRsrcSlot4("AWGPRISM_VCM_ALT");
    vcmAltRsrcSlot4 |= digVcmAltRsrc;

    Core::Resource slot4rsrc("Slot4", &rsrcValid);
    CHECK(rsrcValid);
    dspRsrcSlot4 &= slot4rsrc;
    altpRsrcSlot4 &= slot4rsrc;
    altnRsrcSlot4 &= slot4rsrc;
    vcm1RsrcSlot4 &= slot4rsrc;
    vcm2RsrcSlot4 &= slot4rsrc;
    vcmAltRsrcSlot4 &= slot4rsrc;

    std::cout << "Checking DSP relative ID's. \nResources (" << dspRsrcSlot4 << ")" << std::endl;
    relativeId = 0;
    for (Core::RsrcItemIter rItr(dspRsrcSlot4); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        ++relativeId;
    }

    std::cout << "Checking ALTP relative ID's. \nResources (" << altpRsrcSlot4 << ")" << std::endl;
    relativeId = 0;
    for (Core::RsrcItemIter rItr(altpRsrcSlot4); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }

    std::cout << "Checking ALTN relative ID's. \nResources (" << altnRsrcSlot4 << ")" << std::endl;
    relativeId = 1;
    for (Core::RsrcItemIter rItr(altnRsrcSlot4); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }

    std::cout << "Checking VCM1 relative ID's. \nResources (" << vcm1RsrcSlot4 << ")" << std::endl;
    relativeId = 0;
    for (Core::RsrcItemIter rItr(vcm1RsrcSlot4); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }

    std::cout << "Checking VCM2 relative ID's. \nResources (" << vcm2RsrcSlot4 << ")" << std::endl;
    relativeId = 1;
    for (Core::RsrcItemIter rItr(vcm2RsrcSlot4); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }

    std::cout << "Checking VCM_ALT relative ID's. \nResources (" << vcmAltRsrcSlot4 << ")" << std::endl;
    relativeId = 0;
    for (Core::RsrcItemIter rItr(vcmAltRsrcSlot4); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }


    Core::Resource dspRsrcSlot33("PRISM_DSP");
    Core::Resource altpRsrcSlot33("PRISM_ALTP");
    Core::Resource altnRsrcSlot33("PRISM_ALTN");
    Core::Resource vcm1RsrcSlot33("PRISM_VCM1");
    Core::Resource vcm2RsrcSlot33("PRISM_VCM2");
    Core::Resource vcmAltRsrcSlot33("AWGPRISM_VCM_ALT");
    vcmAltRsrcSlot33 |= digVcmAltRsrc;
    Core::Resource slot33rsrc("Slot33", &rsrcValid);
    CHECK(rsrcValid);

    dspRsrcSlot33 &= slot33rsrc;
    altpRsrcSlot33 &= slot33rsrc;
    altnRsrcSlot33 &= slot33rsrc;
    vcm1RsrcSlot33 &= slot33rsrc;
    vcm2RsrcSlot33 &= slot33rsrc;
    vcmAltRsrcSlot33 &= slot33rsrc;

    std::cout << "Checking DSP relative ID's. \nResources (" << dspRsrcSlot33 << ")" << std::endl;
    relativeId = 0;
    for (Core::RsrcItemIter rItr(dspRsrcSlot33); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        ++relativeId;
    }

    std::cout << "Checking ALTP relative ID's. \nResources (" << altpRsrcSlot33 << ")" << std::endl;
    relativeId = 0;
    for (Core::RsrcItemIter rItr(altpRsrcSlot33); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }

    std::cout << "Checking ALTN relative ID's. \nResources (" << altnRsrcSlot33 << ")" << std::endl;
    relativeId = 1;
    for (Core::RsrcItemIter rItr(altnRsrcSlot33); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }

    std::cout << "Checking VCM1 relative ID's. \nResources (" << vcm1RsrcSlot33 << ")" << std::endl;
    relativeId = 0;
    for (Core::RsrcItemIter rItr(vcm1RsrcSlot33); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }

    std::cout << "Checking VCM2 relative ID's. \nResources (" << vcm2RsrcSlot33 << ")" << std::endl;
    relativeId = 1;
    for (Core::RsrcItemIter rItr(vcm2RsrcSlot33); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }

    std::cout << "Checking VCM_ALT relative ID's. \nResources (" << vcmAltRsrcSlot33 << ")" << std::endl;
    relativeId = 0;
    for (Core::RsrcItemIter rItr(vcmAltRsrcSlot33); !rItr.atEnd(); ++rItr) {
        int myRelativeId(rItr.getInstrRelativeId());
        CHECK_EQUAL(relativeId, myRelativeId);
        relativeId += 4;
    }
}
