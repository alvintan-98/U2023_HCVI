//-----------------------------------------------------------------------------
// configVIS72LIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "boost/lexical_cast.hpp"
#include "cap/area/CapArea.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "VIS72Globals.h"
#include "vis72.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include <map>
#include <vector>

#define TEST_CONFIG_DISPLAY   1
#define TEST_CONFIG_PMVIx     1
#define TEST_UNNUMBERED_PMVIx 1
#define TEST_NUMBERED_PMVIx   1

using namespace LTXC;
using namespace LTXC::PHX_VIS72;

namespace {
    typedef std::vector<int> RsrcList;
    void ConstructUnNumberedResource(RsrcList const &baseRsrcs, int const rsrcOffset, int const numRsrc, Cosmos::BitMask &bitMask) 
    {
        for (RsrcList::const_iterator btr(baseRsrcs.begin()), bEnd(baseRsrcs.end()); btr < bEnd; ++btr)
        {
            for (int rsrcNum=0; rsrcNum < numRsrc; ++rsrcNum)
            {
                bitMask += *btr + rsrcOffset + rsrcNum;
            }
        }
    }

    void ConstructNumberedResource(std::string const &rsrcName, int const slotNum,
                                   int const baseRsrc, int const rsrcOffset, int const rsrcChn,
                                   int const maxChannelsPerBoard, Cosmos::BitMask &bitMask, std::string &name) 
    {
        std::ostringstream nameStream;
        bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcOffset + rsrcChn);

        if (0 == rsrcName.compare(UTL_PHX_CHDESIG_VI))
        {
            //VI
            bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcOffset + rsrcChn);
        }
        else
        {
            //CBIT
            bitMask = boost::lexical_cast<std::string>(baseRsrc + rsrcOffset + rsrcChn + maxChannelsPerBoard);
        }
        nameStream << "Slot" << slotNum << '.' << rsrcName << '_' << rsrcChn ;
        name = nameStream.str();
    }

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    bool isSim() 
    {
        static bool isSim = dvrMgr->isSimulator();
        return isSim;
    }
}

#ifdef TEST_CONFIG_DISPLAY
TEST(configPMVIDisplay)
{
    std::cout << "Running PMVI Instruments Display test...\n\n"
              << "Display======================================================" << std::endl;

    Core::HWContext hwc;
    Core::Resource allRsrcs("AllSystemResources");

    Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Extra);
    Core::TesterBusIf().displayConfig(std::cout, Core::ConfigDisplay::Extra);
    Core::TesterBus::InstrumentTable::getInstrumentTable().displayConfig(std::cout, Core::ConfigDisplay::Extra);
    std::cout << " SlotMask=" << Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()
              << "\n\n\nIters======================================================\n"
              << " Iter by Type:" << std::endl;
    for (Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) 
    {
        Core::InstrumentTypeInfo const &tInfo(rItr.getInstrTypeInfo());
        std::cout << "  IType:  " << tInfo.getTypeName() << "\n   Rsrc=" << tInfo.getInstrRsrcId() << std::endl;
    }

    std::cout << "\n Iter by Item:" << std::endl;
    for (Core::InstrItemRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) 
    {
        Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
        std::cout << "  Item:  " << iInfo << "\n   Rsrc=" << iInfo.getRsrcId() << std::endl;
    }

    std::cout << "\n Iter by Slot:" << std::endl;
    for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) 
    {
        Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
        std::cout<<"  Slot: " << rItr.getSlotId() << " " << iInfo << std::endl;
    }

    std::cout << "\n Iter by SegBus:" << std::endl;
    for (Core::SegmentRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) 
    {
        std::cout<<"  SegBus: " << rItr.getRegisterBus().getName() << " " << *rItr << std::endl;
    }

    std::cout << "\n******* Instrument displayConfig:" << std::endl;
    for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) 
    {
        Core::HWContext::ResourcePusher push(hwc, *rItr);
        Core::Instrument const &inst(rItr.getInstrument());
        std::cout << "\n  Slot: " << rItr.getSlotId() << " " << inst << std::endl;
        inst.displayConfig(hwc, std::cout, static_cast<Core::ConfigDisplay::Flags>(0xffff), "  ");
    }

    std::cout << "\n******* RegBus by type display:" << std::endl;
    for (Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) 
    {
        Core::InstrumentTypeInfo const &tInfo(rItr.getInstrTypeInfo());
        Core::Instrument const &inst(Core::SlotRsrcIter(*rItr).getInstrument());
        Core::InstrumentBusSM::RegBusTable const &rbTbl(inst.getBus().getRegBuses());
        std::cout << "\n  IType:  " << tInfo.getFactoryName()
                  << ", num RegBus's= " << rbTbl.size() << std::endl;
        for (unsigned int i(0); i<rbTbl.size(); ++i) 
        {
            Phoenix::CpiRegMirror *simBus(dynamic_cast<Phoenix::CpiRegMirror*>(rbTbl[i]));
            if (simBus) simBus->displaySimTable(std::cout);
            else rbTbl[i]->getRegisterTable().displayTable(std::cout, true, "    ");
        }
    }

    std::cout << "\n******* Event Capability display:" << std::endl;
    Cosmos::CapArea::rootArea("")->setS("TesterBus.Event.Capability.Display", ""); // rootArea("") to force get current local cap worker
}
#endif // TEST_CONFIG_DISPLAY

#ifdef TEST_CONFIG_PMVIx
TEST(configPMVIxs)
{
    std::cout << "Running PMVIx Instruments test..." << std::endl;

    Core::HWContext hwc;
    bool rsrcValid;
    int instrTypeId = -1;

    // Constants common to all PMVIx Instruments
    std::string const parentName ("LTXC");
    std::string const instName   (UTL_PHX_BOARD_NAME_PMVIx);
    std::string const instIdName (UTL_PHX_BOARD_NAME_PMVIx);
    std::string const partName   (UTL_PHX_BOARD_NAME_PMVIx);
    std::string const factoryName("LTXC_PHX_PMVIx");
    std::string const fullName   ("LTXC_PHX_PMVIx");
    std::string const calName    ("CalData");
    // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
    int const instHWRsrcSize(MAX_CHANNELS_PER_BOARD_PMVI); // account for Seg4 rsrc
    int const instSWRsrcSize(MAX_CHANNELS_PER_BOARD_PMVI * 2); // account for Seg4 rsrc
    int const calStorageSize = 6225920;
    int const histStorageSpace = 2097152;
    bool const hwAccessOk = false;
    std::string const stateString("Configured");

    // Slot specific values
    int numInstrs = 1;
    struct SlotValues 
    {
        int slot;
        std::string slotStr;
        std::string indexName;
        std::string pathName;
        std::string partNum;
        std::string fullRev; // derived from (version.revision)
        std::string variation; // equivalent to FlashHeader.version
        std::string revision; // equivalent to FlashHeader.revision
        std::string serialNum; // Optional field in user_config
        // comment, uniqueId not tested.
    }; 
    SlotValues slotValsSim[] = {
      {  3, "Slot3",  "IMA0_Slot3",  "PHX_PMVIx:IMA0_Slot3",  "979-1534", "01.AB", "01", "AB", "0" },
      { 33, "Slot33", "IMA1_Slot1",  "PHX_PMVIx:IMA1_Slot1",  "979-1534", "33.CD", "33", "CD", "0" },
      { 51, "Slot51", "IMA1_Slot19", "PHX_PMVIx:IMA1_Slot19", "979-1534", "51.EF", "51", "EF", "0" }};
    SlotValues slotValsHW[] = {
      {  3, "Slot3",  "IMA0_Slot3",  "PHX_PMVIx:IMA0_Slot3",  "979-1534", "00.AA", "00", "AA", "11453297" }};

    SlotValues * slotVals;
    if (isSim())
    {
        numInstrs = (sizeof(slotValsSim)/sizeof(slotValsSim[0]));
        slotVals = slotValsSim;
    }
    else
    {
        numInstrs = (sizeof(slotValsHW)/sizeof(slotValsHW[0]));
        slotVals = slotValsHW;
    }

    // Test all PMVIx Instruments
    Core::Resource AllVIS72Rsrc(VIS72::VI::HARDWARE_TYPENAME_PMVIx, &rsrcValid);
    CHECK_EQUAL(true, rsrcValid);
    CHECK_EQUAL(MAX_CHANNELS_PER_BOARD_PMVI/*instRsrcSize*/ * numInstrs, AllVIS72Rsrc.getArraySize());

    // Test the individual PMVIx Instruments
    for (int idx = 0; idx < numInstrs; ++idx) 
    {
        // Acquire the objects for testing
        Core::Resource rsrc(slotVals[idx].slotStr, &rsrcValid);
        CHECK(rsrcValid);
        CHECK_EQUAL(instSWRsrcSize, rsrc.getArraySize());

        Core::SlotRsrcIter rItr(rsrc);
        CHECK(!rItr.atEnd());
        Core::HWContext::ResourcePusher stuffRsrc(hwc, *rItr); // unused
        CHECK_EQUAL(slotVals[idx].slot, rItr.getSlotId());

        Core::Instrument &inst(rItr.getInstrument());
        Core::IdEeprom const &idEeprom(inst.getIdEeprom()); // unused
        //Core::ResourceItem const &resourceItem(inst.getResourceItem(pogoId)); // FIXME Instrument::insertPogoMap has not been called

        // Check values common to all instruments
        CHECK_EQUAL(instName,     inst.getName());
        CHECK_EQUAL(factoryName,  inst.getFactoryName());
        CHECK_EQUAL(stateString,  inst.getStateString(hwAccessOk));
        CHECK_EQUAL(instSWRsrcSize, inst.getResourceSpaceSize());
        //CHECK_EQUAL(pogoId,       inst.getPogoId(resourceItem)); // FIXME Instrument::insertPogoMap has not been called

        // Testing information from InstrumentInfo
        Core::InstrumentInfo const &instrInfo(inst.getInstrInfo());
        int const instBaseRsrc(inst.getBaseRsrc());
        Core::InstrumentTypeInfo const &typeInfo(instrInfo.getTypeInfo()); // unused
        Core::ResourceId const &rsrcIdInfo(instrInfo.getRsrcId()); // unused
        CHECK_EQUAL(fullName,                instrInfo.getName());
        if (instrTypeId == -1)
        {
            instrTypeId = instrInfo.getInstrTypeId();
        }
        else
        {
            CHECK_EQUAL(instrTypeId,           instrInfo.getInstrTypeId());
        }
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
        char const *const regBusNames[] = { "Seg0", "Seg1", "Seg2", "CpiCfgBus", 0 };
        int jdx(0);
        for (char const *const *nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++jdx)
        {
            if (jdx < bus.getRegBuses().size())
            {
                CHECK_EQUAL(*nptr, bus.getRegBuses()[jdx]->getName(false));
            }
        }
        CHECK_EQUAL(jdx, bus.getRegBuses().size());

        // Testing information from all InstrumentModules
        struct ModuleValues 
        {
            std::string name; // module name
            int baserRsrc; // module base resource
        };
        ModuleValues moduleVals[] =
          {{"PMVIx_LO", instBaseRsrc},
           {"PMVIx_HI", instBaseRsrc + Num_Lo_Channels},
           {"PVM0", instBaseRsrc},
           {"PVM1", instBaseRsrc},
           {"PVM2", instBaseRsrc} };

        for (int mdx = 0; mdx < (sizeof(moduleVals)/sizeof(moduleVals[0])); ++mdx) 
        {
            Core::InstrumentModule &module(inst.getModule(moduleVals[mdx].name));
            std::cout << "  Module " << module << std::endl;
            Core::ResourceId const &rscIdMod(module.getRsrcId());
            Cosmos::BitMask const &rsrcList(module.getRsrcList());
            std::cout << "  ResourceId: " << rscIdMod << std::endl;
            std::cout << "  BitMask: " << rsrcList << std::endl;
            //CHECK_EQUAL(true, module.validId(hwc));
            if (mdx > 1) // only PVM module
            {
                const std::string name1("Id");
                std::string name2("");
                const std::string name3("");
                std::string name4("");

                module.findEeprom(name1, &name2);
                CHECK_EQUAL("", name2);

                module.findEeprom(name3, &name4);
                CHECK_EQUAL("Id", name4);
            }
            CHECK_EQUAL(true, module.isAlive(hwc));
            CHECK_EQUAL(moduleVals[mdx].baserRsrc, module.getBaseRsrc());
            CHECK_EQUAL(moduleVals[mdx].name, module.getName());
        }

        // Testing information from all Fpgas
        Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
        char const *expFpgas[] = { "CPIn", "PMVIx_LO", "PMVIx_HI", 0 };
        inst.gatherFpgas(hwc, fpgas, "*");
        for (char const **nptr(&expFpgas[0]); *nptr != 0; ++nptr) 
        {
            Core::Fpga *fpga(0);
            for (Core::FpgaList::iterator itr(fpgas.begin()), iEnd(fpgas.end()); itr != iEnd; ++itr)
            {
                if ((*itr)->getName() == *nptr) 
                {
                    fpga = *itr;
                    fpgas.erase(itr); // Eliminate from list so we can check for duplicates.
                    break;
                }
            }
            if (!fpga)
            {
                CHECK_EQUAL(*nptr, "FPGA NOT FOUND"); // Test that will always fail.
            }
            else 
            {
                Core::JTagDevice const *jDev = fpga->jTagDevice();
                if (jDev) 
                {
                    CHECK_EQUAL(true, jDev->isValid());   // Always true in sim if valid object.
                    CHECK_EQUAL(true, jDev->isProgrammed());
                }
                else
                {
                    CHECK_EQUAL(*nptr, "Has No JTagDevice for Programming");  // Test that will always fail.
                }
            }
        }
        CHECK_EQUAL(0, fpgas.size()); // Verify we have detected all expected FPGA's.

        ++rItr;
        CHECK(rItr.atEnd());
    }
}
#endif // TEST_CONFIG_PMVIx

#ifdef TEST_UNNUMBERED_PMVIx
TEST(configPMVIxUnNumberedResources)
{
    std::cout << "Running PMVIx Instrument Un-Numbered Resources test..." << std::endl;

    int rsrcOffset;
    bool rsrcValid;
    int maxChannelsPerBoard;
    RsrcList baseRsrcVec;
    Cosmos::BitMask bitMask;

    // Get PMVIx base resource values
    Core::Resource VIS72_Rsrc(UTL_PHX_HWTYPE_PMVIx, &rsrcValid);
    CHECK(rsrcValid);

    for (Core::SlotRsrcIter rItr(VIS72_Rsrc); !rItr.atEnd(); ++rItr)
    {
        baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
    }

    // 72 PMVIx Channels
    rsrcOffset = 0;
    bitMask.clear();
    maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_PMVI;
    ConstructUnNumberedResource(baseRsrcVec, rsrcOffset, maxChannelsPerBoard, bitMask);
    CHECK_EQUAL(bitMask, VIS72_Rsrc.constructMask());
}
#endif //TEST_UNNUMBERED_PMVIx

#ifdef TEST_NUMBERED_PMVIx
TEST(configPMVIxNumberedResources)
{
    std::cout << "Running PMVIx Instrument Numbered Resources test..." << std::endl;

    bool rsrcValid;
    int rsrcOffset;
    int maxChannelsPerBoard;
    std::string instrName("PHX_PMVIx");
    std::string name;
    std::string rsrcNameVI = UTL_PHX_CHDESIG_VI;
    std::string rsrcNameCBIT = UTL_PHX_CHDESIG_CBIT;
    Cosmos::BitMask bitMask;
    typedef std::map<int,int> SlotRsrcMap;
    SlotRsrcMap slotRsrcMap;

    // Get PMVIx base resource values
    if (isSim())
    {
        Core::Resource slot3Rsrc("Slot3", &rsrcValid);
        CHECK(rsrcValid);
        CHECK_EQUAL(instrName, slot3Rsrc.getInstrument().getName());
        slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

        Core::Resource slot33Rsrc("Slot33", &rsrcValid);
        CHECK(rsrcValid);
        CHECK_EQUAL(instrName, slot33Rsrc.getInstrument().getName());
        slotRsrcMap[33] = slot33Rsrc.getInstrument().getBaseRsrc();

        Core::Resource slot51Rsrc("Slot51", &rsrcValid);
        CHECK(rsrcValid);
        CHECK_EQUAL(instrName, slot51Rsrc.getInstrument().getName());
        slotRsrcMap[51] = slot51Rsrc.getInstrument().getBaseRsrc();
    }
    else
    {
        Core::Resource slot3Rsrc("Slot3", &rsrcValid);
        CHECK(rsrcValid);
        CHECK_EQUAL(instrName, slot3Rsrc.getInstrument().getName());
        slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();
    }

    // 72 PMVIx Channels but allocation is 160 channels per slot
    rsrcOffset = -1;
    maxChannelsPerBoard = MAX_CHANNELS_PER_BOARD_PMVI;

    for (SlotRsrcMap::iterator str(slotRsrcMap.begin()), sEnd(slotRsrcMap.end()); str != sEnd; ++str) 
    {
        int slotNum = str->first;
        int baseRsrc = str->second;
        for (int rsrcChn=1; rsrcChn <= maxChannelsPerBoard; ++rsrcChn) 
        {
            // Check VI pin
            ConstructNumberedResource(rsrcNameVI, slotNum, baseRsrc, rsrcOffset, rsrcChn, MAX_CHANNELS_PER_BOARD_PMVI, bitMask, name);
            Core::Resource rsrcVI(name, &rsrcValid);
            CHECK(rsrcValid);
            CHECK_EQUAL(bitMask, rsrcVI.constructMask());
            CHECK_EQUAL(rsrcChn-1, rsrcVI.getInstrRelativeId());

            // Check CBIT pin
            ConstructNumberedResource(rsrcNameCBIT, slotNum, baseRsrc, rsrcOffset, rsrcChn, MAX_CHANNELS_PER_BOARD_PMVI, bitMask, name);
            Core::Resource rsrcCBIT(name, &rsrcValid);
            CHECK(rsrcValid);
            CHECK_EQUAL(bitMask, rsrcCBIT.constructMask());
            CHECK_EQUAL(rsrcChn-1, rsrcCBIT.getInstrRelativeId());
        }
    }
}
#endif //TEST_NUMBERED_PMVIx
