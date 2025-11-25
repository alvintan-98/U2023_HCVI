/*************************************************************************\
* (c) Copyright 2021-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// configVI100LIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "boost/lexical_cast.hpp"
#include "cap/area/CapArea.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "VI100Globals.h"
#include "VI100Instrument.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/manager/InstanceTable.h"

#define TEST_VI100_32

#define TEST_CONFIG_DISPLAY // for both VI100_16 and VI100_32
#define TEST_CONFIG_16      // only for VI100_16
#define TEST_CONFIG_32      // only for VI100_32
#define TEST_UNNUMBERED_16  // only for VI100_16
#define TEST_UNNUMBERED_32  // only for VI100_32
#define TEST_NUMBERED       // for both VI100_16 and VI100_32
#define TEST_PORT_A_SEG1    // for both VI100_16 and VI100_32
#define TEST_PORT_A_SEG2    // only for VI100_32
#define TEST_HVAUTHZD       // for both VI100_16 and VI100_32
#define TEST_RAILS_MIN_SPAN // for both VI100_16 and VI100_32
#define TEST_CPI_SENSORS    // for both VI100_16 and VI100_32

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG1::VIC;

namespace{
    typedef std::vector<int> RsrcList;
    class SystemSrvRoot {
        public:
            static SystemSrvRoot &get() {
                static SystemSrvRoot *self(new SystemSrvRoot); // Compiler assures one time thread-safe instantiation.
                return *self;
            }

            Cosmos::CapArea::Pointer svrCap;

            SystemSrvRoot(const SystemSrvRoot&) = delete; // no copies
            SystemSrvRoot &operator=(const SystemSrvRoot&) = delete; // no assignment
    
        private:
            SystemSrvRoot(Cosmos::Token const &token = "ITA.hw.Phoenix.Power") {
                std::ostringstream stm;
                svrCap = Cosmos::CapConnect::RootNavigator::accessSessionLeader();
                if (!svrCap.valid()) {
                    svrCap = Cosmos::CapArea::rootArea("LocalOnly");
                    stm << "SystemSrvRoot-Local";
                }
                else
                    stm << "SystemSrvRoot-cmiServer";
                if (!svrCap.valid()) {
                    //throw error
                    std::cout << "Encountered an unknown exception in SystemSrvRoot" << std::endl;
                }
                else {
                    svrCap->setAreaName(token);
                    Cosmos::ThreadTagger() << svrCap.get() << ' '<< stm.str() << std::endl;
                }
                return;
            }
            ~SystemSrvRoot() {}
    };
            
    void ConstructUnNumberedResource(RsrcList const &baseRsrcs, int const rsrcOffset, int const numRsrc, Cosmos::BitMask &bitMask) 
    {
        for (RsrcList::const_iterator btr(baseRsrcs.begin()), bEnd(baseRsrcs.end()); btr < bEnd; ++btr) {
            for (int rsrcNum=0; rsrcNum < numRsrc; ++rsrcNum) {
                bitMask += *btr + rsrcOffset + rsrcNum;
            }
        }
    }
    
    void ConstructNumberedResource(std::string const &rsrcBaseName, int const slotNum,
                                   int const segBaseRsrc, int const rsrcChn, int const segRsrcOffset,
                                   Cosmos::BitMask &bitMask, std::string &name) 
    {
        bitMask = boost::lexical_cast<std::string>(segBaseRsrc + rsrcChn);
        //Resource number(0-95)   Pins
        //     0-14 (even)        1A-8A
        //     1-15 (odd)         1B-8B
        //     16-30 (even)       9A-16A
        //     17-31 (odd)        9B-16B
        //     32-46 (even)       17A-24A
        //     33-47 (odd)        17B-24B
        //     48-62 (even)       25A-32A
        //     49-63 (odd)        25B-32B
        name = "Slot";
        name += std::to_string(slotNum);
        name += ".VI_";
        name += std::to_string(rsrcChn / 2 + 1); // channel
        name += '_';
        name += ((rsrcChn & 1) == 0) ? 'A' : 'B';
    }
}
    
#ifdef TEST_CONFIG_DISPLAY
TEST(configVI100Display)
{
    std::cout << "Running VI100 Instruments Display test...\n\n"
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
        Core::InstrumentTypeInfo const &tInfo(rItr.getInstrTypeInfo());
        std::cout << "  IType:  " << tInfo.getTypeName() << "\n   Rsrc=" << tInfo.getInstrRsrcId() << std::endl;
    }

    std::cout << "\n Iter by Item:" << std::endl;
    for (Core::InstrItemRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
        Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
        std::cout << "  Item:  " << iInfo << "\n   Rsrc=" << iInfo.getRsrcId() << std::endl;
    }

    std::cout << "\n Iter by Slot:" << std::endl;
    for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
        Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
        std::cout<<"  Slot: " << rItr.getSlotId() << " " << iInfo << std::endl;
    }

    std::cout << "\n Iter by SegBus:" << std::endl;
    for (Core::SegmentRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
        std::cout<<"  SegBus: " << rItr.getRegisterBus().getName() << " " << *rItr << std::endl;
    }

    std::cout << "\n******* Instrument displayConfig:" << std::endl;
    for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
        Core::HWContext::ResourcePusher push(hwc, *rItr);
        Core::Instrument const &inst(rItr.getInstrument());
        std::cout << "\n  Slot: " << rItr.getSlotId() << " " << inst << std::endl;
        inst.displayConfig(hwc, std::cout, static_cast<Core::ConfigDisplay::Flags>(0xffff), "  ");
    }

    std::cout << "\n******* RegBus by type display:" << std::endl;
    for (Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
        Core::InstrumentTypeInfo const &tInfo(rItr.getInstrTypeInfo());
        Core::Instrument const &inst(Core::SlotRsrcIter(*rItr).getInstrument());
        Core::InstrumentBusSM::RegBusTable const &rbTbl(inst.getBus().getRegBuses());
        std::cout << "\n  IType:  " << tInfo.getFactoryName()
                  << ", num RegBus's= " << rbTbl.size() << std::endl;
        for (unsigned int i(0); i<rbTbl.size(); ++i) {
            Phoenix::CpiRegMirror *simBus(dynamic_cast<Phoenix::CpiRegMirror*>(rbTbl[i]));
            if (simBus) simBus->displaySimTable(std::cout);
            else rbTbl[i]->getRegisterTable().displayTable(std::cout, true, "    ");
        }
    }

    std::cout << "\n******* Event Capability display:" << std::endl;
    Cosmos::CapArea::rootArea("")->setS("TesterBus.Event.Capability.Display", ""); // rootArea("") to force get current local cap worker
}
#endif // TEST_CONFIG_DISPLAY

#ifdef TEST_CONFIG_16
TEST(configVI100_16)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;
        
    std::cout << "\nRunning VI100_16 Instruments test..." << std::endl;

    bool rsrcValid;
    int instrTypeId = -1;
    
    // Constants common to all VI100 Instruments
    std::string const parentName ("LTXC");
    std::string const instName   (UTL_PHX_BOARD_NAME_VI100_16);
    std::string const instIdName (UTL_PHX_BOARD_NAME_VI100_16);
    std::string const partName   (UTL_PHX_BOARD_NAME_VI100_16);
    std::string const factoryName(UTL_PHX_INSTRUMENT_FAC_VI100_16);
    std::string const fullName   (UTL_PHX_INSTRUMENT_FAC_VI100_16);
    std::string const calName    ("CalData");
    // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
    int instRsrcSize(MAX_RESOURCES_PER_BOARD_16);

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
        std::string fullRev; // derived from (version.revision)
        std::string variation; // equivalent to FlashHeader.version
        std::string revision; // equivalent to FlashHeader.revision
        std::string serialNum; // Optional field in user_config
        // comment, uniqueId not tested.
    }

    slotVals[numInstrs] = {
        {  3, "Slot3",  "IMA0_Slot3",  "PHX_VI100_16:IMA0_Slot3",  "979-1855", "05.AA", "05", "AA", "0" },
        {  4, "Slot4",  "IMA0_Slot4",  "PHX_VI100_16:IMA0_Slot4",  "979-1855", "05.AB", "05", "AB", "0" },
        {  5, "Slot5",  "IMA0_Slot5",  "PHX_VI100_16:IMA0_Slot5",  "979-1855", "05.BC", "05", "BC", "0" }
    };
    
    // Test all VI100 Instruments
    Core::Resource AllVI100Rsrc(UTL_PHX_HWTYPE_VI100_16, &rsrcValid);
    const char *name = UTL_PHX_HWTYPE_VI100_16;
    std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
    CHECK(rsrcValid);
    std::cout << "Checking(name=" << name << ",size=" << AllVI100Rsrc.getArraySize() << ")" << std::endl;
    std::cout << "name = " << AllVI100Rsrc.getName() << std::endl;
    CHECK_EQUAL(instRsrcSize * numInstrs, AllVI100Rsrc.getArraySize());

    // Test the individual VI100 Instruments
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
        char const *const regBusNames[] = { "Seg0", "Seg1", "Seg2", "CpiCfgBus", 0 };
        
        int jdx(0);
        for (char const *const *nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++jdx) {
            if (jdx < bus.getRegBuses().size()) {
                CHECK_EQUAL(std::string(*nptr), bus.getRegBuses()[jdx]->getName(false));
            }
        }
        CHECK_EQUAL(jdx, bus.getRegBuses().size());

        // Testing information from all InstrumentModules
        int const numModules = 1;
        struct ModuleValues {
            std::string name; // module name
            int baserRsrc; // module base resource
        }

        moduleVals[/*numModules*/] = {
            {"Baseboard", instBaseRsrc + (MAX_RESOURCES_PER_SEGMENT) * 0}
        };

        for (int mdx = 0; mdx < numModules; ++mdx) {
            Core::InstrumentModule &module(inst.getModule(moduleVals[mdx].name));
            Core::ResourceId const &rscIdMod(module.getRsrcId());
            Cosmos::BitMask const &rsrcList(module.getRsrcList());
            //CHECK_EQUAL(true, module.validId(hwc));
            CHECK_EQUAL(true, module.isAlive(hwc));
            CHECK_EQUAL(moduleVals[mdx].baserRsrc, module.getBaseRsrc());
            CHECK_EQUAL(moduleVals[mdx].name, module.getName());
        }

        // Testing information from all Fpgas
        Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.

        char const *expFpgas[] = { "CPIn", UTL_PHX_FPGA_NAME_VI100, "SE_CH", "SE_CH", "SE_CH", "SE_CH", "SE_CAL", "SE_CAL", 0 };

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
                else
                    CHECK_EQUAL(*nptr, "Has No JTagDevice for Programming");  // Test that will always fail.
            }
        }
        CHECK_EQUAL(0, fpgas.size()); // Verify we have detected all expected FPGA's.

        ++rItr;
        CHECK(rItr.atEnd());
    }
}
#endif // TEST_CONFIG_16

#if defined(TEST_VI100_32) && defined(TEST_CONFIG_32)
TEST(configVI100_32)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;
        
    std::cout << "\nRunning VI100_32 Instruments test..." << std::endl;

    bool rsrcValid;
    int instrTypeId = -1;
    
    // Constants common to all VI100 Instruments
    std::string const parentName ("LTXC");
    std::string const instName   (UTL_PHX_BOARD_NAME_VI100_32);
    std::string const instIdName (UTL_PHX_BOARD_NAME_VI100_32);
    std::string const partName   (UTL_PHX_BOARD_NAME_VI100_32);
    std::string const factoryName(UTL_PHX_INSTRUMENT_FAC_VI100_32);
    std::string const fullName   (UTL_PHX_INSTRUMENT_FAC_VI100_32);
    std::string const calName    ("CalData");
    // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
    int instRsrcSize(MAX_RESOURCES_PER_BOARD_32);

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
        std::string fullRev; // derived from (version.revision)
        std::string variation; // equivalent to FlashHeader.version
        std::string revision; // equivalent to FlashHeader.revision
        std::string serialNum; // Optional field in user_config
        // comment, uniqueId not tested.
    }

    slotVals[numInstrs] = {
        { 33, "Slot33", "IMA1_Slot1",  "PHX_VI100_32:IMA1_Slot1",  "979-1854", "02.AA", "02", "AA", "0" },
        { 34, "Slot34", "IMA1_Slot2",  "PHX_VI100_32:IMA1_Slot2",  "979-1854", "02.AB", "02", "AB", "0" },
        { 35, "Slot35", "IMA1_Slot3",  "PHX_VI100_32:IMA1_Slot3",  "979-1854", "02.BC", "02", "BC", "0" }
    };
    
    // Test all VI100 Instruments
    Core::Resource AllVI100Rsrc(UTL_PHX_HWTYPE_VI100_32, &rsrcValid);
    const char *name = UTL_PHX_HWTYPE_VI100_32;
    std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
    CHECK(rsrcValid);
    std::cout << "Checking(name=" << name << ",size=" << AllVI100Rsrc.getArraySize() << ")" << std::endl;
    std::cout << "name = " << AllVI100Rsrc.getName() << std::endl;
    CHECK_EQUAL(instRsrcSize * numInstrs, AllVI100Rsrc.getArraySize());

    // Test the individual VI100 Instruments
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
        char const *const regBusNames[] = { "Seg0", "Seg1", "Seg2", "CpiCfgBus", 0 };
        
        int jdx(0);
        for (char const *const *nptr(&regBusNames[0]); *nptr != 0; ++nptr, ++jdx) {
            if (jdx < bus.getRegBuses().size()) {
                CHECK_EQUAL(std::string(*nptr), bus.getRegBuses()[jdx]->getName(false));
            }
        }
        CHECK_EQUAL(jdx, bus.getRegBuses().size());

        // Testing information from all InstrumentModules
        int const numModules = 2;
        struct ModuleValues {
            std::string name; // module name
            int baserRsrc; // module base resource
        }

        moduleVals[numModules] = {
            {"Baseboard", instBaseRsrc + (MAX_RESOURCES_PER_SEGMENT) * 0},
            {"Mezzanine", instBaseRsrc + (MAX_RESOURCES_PER_SEGMENT) * 1}
        };

        for (int mdx = 0; mdx < numModules; ++mdx) {
            Core::InstrumentModule &module(inst.getModule(moduleVals[mdx].name));
            Core::ResourceId const &rscIdMod(module.getRsrcId());
            Cosmos::BitMask const &rsrcList(module.getRsrcList());
            //CHECK_EQUAL(true, module.validId(hwc));
            CHECK_EQUAL(true, module.isAlive(hwc));
            CHECK_EQUAL(moduleVals[mdx].baserRsrc, module.getBaseRsrc());
            CHECK_EQUAL(moduleVals[mdx].name, module.getName());
        }

        // Testing information from all Fpgas
        Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.

        char const *expFpgas[] = { "CPIn", UTL_PHX_FPGA_NAME_VI100, "SE_CH", "SE_CH", "SE_CH", "SE_CH", "SE_CAL", "SE_CAL",
                                           UTL_PHX_FPGA_NAME_VI100, "SE_CH", "SE_CH", "SE_CH", "SE_CH", "SE_CAL", "SE_CAL", 0 };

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
                else
                    CHECK_EQUAL(*nptr, "Has No JTagDevice for Programming");  // Test that will always fail.
            }
        }
        CHECK_EQUAL(0, fpgas.size()); // Verify we have detected all expected FPGA's.

        ++rItr;
        CHECK(rItr.atEnd());
    }
}
#endif // TEST_CONFIG_32

#ifdef TEST_UNNUMBERED_16
TEST(configVI100UnNumberedResources_16)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;

    std::cout << "\nRunning VI100_16 Instrument Un-Numbered Resources test..." << std::endl;
    // Get VI100 base resource values
    {
        int rsrcOffset=0;
        bool rsrcValid=false;
        int maxRsrcPerSegment = MAX_RESOURCES_PER_SEGMENT;

        RsrcList baseRsrcVec;
        Cosmos::BitMask bitMask;

        Core::Resource VI100_Rsrc(UTL_PHX_HWTYPE_VI100_16, &rsrcValid);
        const char *name = UTL_PHX_HWTYPE_VI100_16;
        std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);

        for (Core::SlotRsrcIter rItr(VI100_Rsrc); !rItr.atEnd(); ++rItr)    {
            std::cout << "baseRsc = " <<  rItr->getInstrument().getBaseRsrc() << std::endl;
            baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
        }
        
        bitMask.clear();
        for (int segIdx=0; segIdx < MAX_SEGMENTS_PER_BOARD_16; ++segIdx) {
            int segRsrcOffset = (segIdx * maxRsrcPerSegment);
            ConstructUnNumberedResource(baseRsrcVec, segRsrcOffset, maxRsrcPerSegment, bitMask);
        }
        std::cout << "Checking(bitmask="
                  << '"' << bitMask << '"' << "=="
                  << '"' << VI100_Rsrc.constructMask() << '"' << ")" << std::endl;
        CHECK_EQUAL(bitMask, VI100_Rsrc.constructMask());
    }
}
#endif //TEST_UNNUMBERED_16

#if defined(TEST_VI100_32) && defined(TEST_UNNUMBERED_32)
TEST(configVI100UnNumberedResources_32)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;

    std::cout << "\nRunning VI100_32 Instrument Un-Numbered Resources test..." << std::endl;
    // Get VI100 base resource values
    {
        int rsrcOffset=0;
        bool rsrcValid=false;
        int maxRsrcPerSegment = MAX_RESOURCES_PER_SEGMENT;

        RsrcList baseRsrcVec;
        Cosmos::BitMask bitMask;

        Core::Resource VI100_Rsrc(UTL_PHX_HWTYPE_VI100_32, &rsrcValid);
        const char *name = UTL_PHX_HWTYPE_VI100_32;
        std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);

        for (Core::SlotRsrcIter rItr(VI100_Rsrc); !rItr.atEnd(); ++rItr)    {
            std::cout << "baseRsc = " <<  rItr->getInstrument().getBaseRsrc() << std::endl;
            baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
        }
        
        bitMask.clear();
        for (int segIdx=0; segIdx < MAX_SEGMENTS_PER_BOARD_32; ++segIdx) {
            int segRsrcOffset = (segIdx * maxRsrcPerSegment);
            ConstructUnNumberedResource(baseRsrcVec, segRsrcOffset, maxRsrcPerSegment, bitMask);
        }
        std::cout << "Checking(bitmask="
                  << '"' << bitMask << '"' << "=="
                  << '"' << VI100_Rsrc.constructMask() << '"' << ")" << std::endl;
        CHECK_EQUAL(bitMask, VI100_Rsrc.constructMask());
    }
}
#endif //TEST_UNNUMBERED_32

#ifdef TEST_NUMBERED
TEST(configVI100NumberedResources)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;

    std::cout << "\nRunning VI100 Instrument Numbered Resources test..." << std::endl;
    {
        bool rsrcValid=false;
        std::string instrName(UTL_PHX_BOARD_NAME_VI100_16);
        std::string name;
        Cosmos::BitMask bitMask;
        typedef std::map<int,int> SlotRsrcMap;
        SlotRsrcMap slotRsrcMap;

        // Get VI100 base resource values
        Core::Resource slot3Rsrc("Slot3", &rsrcValid);
        std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);
        CHECK_EQUAL(instrName, slot3Rsrc.getInstrument().getName());
        slotRsrcMap[3] = slot3Rsrc.getInstrument().getBaseRsrc();

        Core::Resource slot4Rsrc("Slot4", &rsrcValid);
        std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);
        CHECK_EQUAL(instrName, slot4Rsrc.getInstrument().getName());
        slotRsrcMap[4] = slot4Rsrc.getInstrument().getBaseRsrc();

        Core::Resource slot5Rsrc("Slot5", &rsrcValid);
        std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);
        CHECK_EQUAL(instrName, slot5Rsrc.getInstrument().getName());
        slotRsrcMap[5] = slot5Rsrc.getInstrument().getBaseRsrc();

        // 32 resources per VI100_16 board
        std::string rsrcBaseName("VI");
        int maxRsrcPerSegment (MAX_RESOURCES_PER_SEGMENT);

        for (SlotRsrcMap::iterator str(slotRsrcMap.begin()), sEnd(slotRsrcMap.end()); str != sEnd; ++str) {
            int slotNum = str->first;
            int baseRsrc = str->second;
            int index(0);
            for (int segIdx=0; segIdx < MAX_SEGMENTS_PER_BOARD_16; ++segIdx) {
                for (int rsrcChn=0; rsrcChn < maxRsrcPerSegment; ++rsrcChn, ++index) {
                    ConstructNumberedResource(rsrcBaseName, slotNum, baseRsrc, index, (MAX_RESOURCES_PER_SEGMENT*segIdx), bitMask, name);
                    
                    Core::Resource rsrc(name, &rsrcValid);
                    CHECK(rsrcValid);
                    CHECK_EQUAL(bitMask, rsrc.constructMask());
                }
            }
        }

#ifdef TEST_VI100_32
        slotRsrcMap.clear();
        instrName = UTL_PHX_BOARD_NAME_VI100_32;
        Core::Resource slot33Rsrc("Slot33", &rsrcValid);
        std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);
        CHECK_EQUAL(instrName, slot33Rsrc.getInstrument().getName());        
        slotRsrcMap[33] = slot33Rsrc.getInstrument().getBaseRsrc();

        Core::Resource slot34Rsrc("Slot34", &rsrcValid);
        std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);
        CHECK_EQUAL(instrName, slot34Rsrc.getInstrument().getName());
        slotRsrcMap[34] = slot34Rsrc.getInstrument().getBaseRsrc();

        Core::Resource slot35Rsrc("Slot35", &rsrcValid);
        std::cout << "Checking(instrName=" << instrName << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);
        CHECK_EQUAL(instrName, slot35Rsrc.getInstrument().getName());
        slotRsrcMap[35] = slot35Rsrc.getInstrument().getBaseRsrc();

        for (SlotRsrcMap::iterator str(slotRsrcMap.begin()), sEnd(slotRsrcMap.end()); str != sEnd; ++str) {
            int slotNum = str->first;
            int baseRsrc = str->second;
            int index(0);
            for (int segIdx=0; segIdx < MAX_SEGMENTS_PER_BOARD_32; ++segIdx) {
                for (int rsrcChn=0; rsrcChn < maxRsrcPerSegment; ++rsrcChn, ++index) {
                    ConstructNumberedResource(rsrcBaseName, slotNum, baseRsrc, index, (MAX_RESOURCES_PER_SEGMENT*segIdx), bitMask, name);
                    
                    Core::Resource rsrc(name, &rsrcValid);
                    CHECK(rsrcValid);
                    CHECK_EQUAL(bitMask, rsrc.constructMask());
                }
            }
        }
#endif
    }
}
#endif // TEST_NUMBERED

#ifdef TEST_PORT_A_SEG1
TEST(configVI100ResourcesPortA_Seg1)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;

    std::cout << "\nRunning VI100 Instrument Segment1 PortA Resources test..." << std::endl;
    // Get VI100 base resource values
    {
        int rsrcOffset=0;
        bool rsrcValid=false;
        int maxChansPerSegment = MAX_CHANNELS_PER_SEGMENT;

        RsrcList baseRsrcVec;
        Cosmos::BitMask bitMask;

        const char *name = VI100_PRIMARY_RESOURCES_SEG1;
        Core::Resource rsrcSeg1(name, &rsrcValid);
        std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);

        for (Core::SlotRsrcIter slotItr(rsrcSeg1); !slotItr.atEnd(); ++slotItr)    {
            int const baseRsrc = slotItr->getInstrument().getBaseRsrc();
            baseRsrcVec.push_back(baseRsrc);

            std::cout << "baseRsc = " <<  baseRsrc << ", Segment1 PortA resources list:" << std::endl;
            for (Core::RsrcItemIter rsrcItr(*slotItr); !rsrcItr.atEnd(); ++rsrcItr){
                std::cout << "Name: " << rsrcItr.getResourceItem().getName()
                          << " Number: " << rsrcItr.getResourceItem().getRsrcNum() << std::endl;
                
            }
        }

        int segRsrcOffset = 0;
        for (RsrcList::const_iterator btr(baseRsrcVec.begin()), bEnd(baseRsrcVec.end()); btr < bEnd; ++btr) {
            for (int rsrcNum=0; rsrcNum < maxChansPerSegment; ++rsrcNum) {
                // segRsrcOffset = 0, start from 1A
                // segRsrcOffset = NUM_RESOURCE_17A(32), start from 17A
                // rsrcNum*2
                // 1A-16A: 0,2,4,6...30
                // 17A - 32A: 32,34,36,38...62
                bitMask += *btr + segRsrcOffset + rsrcNum*2;
            }
        }

        std::cout << "Checking(bitmask="
                  << '"' << bitMask << '"' << "=="
                  << '"' << rsrcSeg1.constructMask() << '"' << ")" << std::endl;
        CHECK_EQUAL(bitMask, rsrcSeg1.constructMask());
    }
}
#endif // TEST_PORT_A_SEG1

#if defined(TEST_VI100_32) && defined(TEST_PORT_A_SEG2)
TEST(configVI100ResourcesPortA_Seg2)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;

    std::cout << "\nRunning VI100 Instrument Segment2 PortA Resources test..." << std::endl;
    // Get VI100 base resource values
    {
        int rsrcOffset=0;
        bool rsrcValid=false;
        int maxChansPerSegment = MAX_CHANNELS_PER_SEGMENT;

        RsrcList baseRsrcVec;
        Cosmos::BitMask bitMask;

        const char *name = VI100_PRIMARY_RESOURCES_SEG2;
        Core::Resource rsrcSeg2(name, &rsrcValid);
        std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);

        for (Core::SlotRsrcIter slotItr(rsrcSeg2); !slotItr.atEnd(); ++slotItr)    {
            int const baseRsrc = slotItr->getInstrument().getBaseRsrc();
            baseRsrcVec.push_back(baseRsrc);
            
            std::cout << "baseRsc = " <<  baseRsrc << ", Segment2 PortA resources list:" << std::endl;
            for (Core::RsrcItemIter rsrcItr(*slotItr); !rsrcItr.atEnd(); ++rsrcItr){
                std::cout << "Name: " << rsrcItr.getResourceItem().getName()
                          << " Number: " << rsrcItr.getResourceItem().getRsrcNum() << std::endl;
                
            }
        }

        int segRsrcOffset = NUM_RESOURCE_17A;
        for (RsrcList::const_iterator btr(baseRsrcVec.begin()), bEnd(baseRsrcVec.end()); btr < bEnd; ++btr) {
            for (int rsrcNum=0; rsrcNum < maxChansPerSegment; ++rsrcNum) {
                // segRsrcOffset = 0, start from 1A
                // segRsrcOffset = NUM_RESOURCE_17A(32), start from 17A
                // rsrcNum*2
                // 1A-16A: 0,2,4,6...30
                // 17A - 32A: 32,34,36,38...62
                bitMask += *btr + segRsrcOffset + rsrcNum*2;
            }
        }

        std::cout << "Checking(bitmask="
                  << '"' << bitMask << '"' << "=="
                  << '"' << rsrcSeg2.constructMask() << '"' << ")" << std::endl;
        CHECK_EQUAL(bitMask, rsrcSeg2.constructMask());
    }
}
#endif // TEST_PORT_A_SEG2

#ifdef TEST_HVAUTHZD
TEST(HighVoltagePassThruAuthorized)
{
    std::cout << "\nRunning VI100 High Voltage Pass Thru Authorized test..." << std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());

    Core::Resource instrRsrcs16(UTL_PHX_HWTYPE_VI100_16);  // Look for all of our instrument resources, including SlotID.
    for ( Core::SlotRsrcIter sItr(instrRsrcs16); !sItr.atEnd(); ++sItr ) {
        std::cout << "Checking VI100_16 Instrument High Voltage Pass Thru Authorized for Slot " << sItr.getSlotId() << std::endl;
        using namespace PHX_VI100::SEG0::CPIN;
        Core::RegisterBus &segBus(sItr->getInstrument().getBus().getRegisterBus("Seg0"));
        reg.setRegisterBus(segBus);
        uint32_t regData(reg.read(SEG0_CTL));
        regData &= SEG0_CTL_BP_HVAUTHZD_NC;
        CHECK_EQUAL(0, regData);
    }

#ifdef TEST_VI100_32
    Core::Resource instrRsrcs32(UTL_PHX_HWTYPE_VI100_32);  // Look for all of our instrument resources, including SlotID.
    for ( Core::SlotRsrcIter sItr(instrRsrcs32); !sItr.atEnd(); ++sItr ) {
        std::cout << "Checking VI100_32 Instrument High Voltage Pass Thru Authorized for Slot " << sItr.getSlotId() << std::endl;
        using namespace PHX_VI100::SEG0::CPIN;
        Core::RegisterBus &segBus(sItr->getInstrument().getBus().getRegisterBus("Seg0"));
        reg.setRegisterBus(segBus);
        uint32_t regData(reg.read(SEG0_CTL));
        regData &= SEG0_CTL_BP_HVAUTHZD_NC;
        CHECK_EQUAL(0, regData);
    }
#endif
}
#endif // TEST_HVAUTHZD

#ifdef TEST_RAILS_MIN_SPAN
TEST(RailsAtMinSpan)
{
    std::cout << "\nRunning VI100 Rails At Min Span test..." << std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());

    const unsigned railMin = (int)lround(fabs((-1.5 - 3.3)/     RAIL_REF_NEG_LSB)) << RAIL_REF_NEG_OFFSET;
    const unsigned railMax = (int)lround(fabs((1.5 + 3.3 + 0.7)/RAIL_REF_POS_LSB)) << RAIL_REF_POS_OFFSET;
    const unsigned railRefExpect(railMax | railMin);

    {
        using namespace PHX_VI100::SEG1::VIC;
        Core::Resource Seg1BankRsrc(VI100_BANK_RESOURCES_SEG1);
        int lastSlot(-1);
        int segNum(1);
        int bankNum(0);
        for ( Core::RsrcItemIter bankItr(Seg1BankRsrc); !bankItr.atEnd(); ++bankItr ) {
            const int slot(bankItr.getSlotId());
            if ( slot != lastSlot ) {
                bankNum = 1;
                lastSlot = slot;
            } else {
                ++bankNum;
            }
            std::cout << "Checking VI100 Rails at Min Span for " << *bankItr << "; Bank[" << bankNum << "]" << std::endl;
            reg.setResource(*bankItr);
            uint32_t regData(reg.read(RAIL_REF));
            CHECK_EQUAL(railRefExpect, regData);
        }
    }

#ifdef TEST_VI100_32
    {
        using namespace PHX_VI100::SEG1::VIC;
        Core::Resource Seg2BankRsrc(VI100_BANK_RESOURCES_SEG2);
        int lastSlot(-1);
        int segNum(2);
        int bankNum(0);
        for ( Core::RsrcItemIter bankItr(Seg2BankRsrc); !bankItr.atEnd(); ++bankItr ) {
            const int slot(bankItr.getSlotId());
            if ( slot != lastSlot ) {
                bankNum = 1 + ((segNum-1) * NUM_BANKS_SEGMENT);
                lastSlot = slot;
            } else {
                ++bankNum;
            }
            std::cout << "Checking VI100 Rails at Min Span for " << *bankItr << "; Bank[" << bankNum << "]" << std::endl;
            reg.setResource(*bankItr);
            uint32_t regData(reg.read(RAIL_REF));
            CHECK_EQUAL(railRefExpect, regData);
        }
    }
#endif
}
#endif // TEST_RAILS_MIN_SPAN

#ifdef TEST_CPI_SENSORS
TEST(CpiSensors)
{
    std::cout << "\nRunning VI100 CPI sensor test..." << std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());
    SystemSrvRoot &systemRt(SystemSrvRoot::get());
    Cosmos::CapArea::Pointer &pwrIta(systemRt.svrCap);

    struct SensorId {
        int swId;
        char const *const name;
    };
    SensorId sensorIds[] {{ 0, "Outlet" },
                          { 1, "Inlet" },
                          { 2, "Inlet Mezzanine" },
                          { 3, "Power" },
                          { 4, "DUT I/O" },
    };

    Core::Resource allRsrc(Core::AllSystemResources); // for now also testing non VI100 slots
    Core::Resource rsrc(UTL_PHX_HWTYPE_VI100);
    for (Core::SlotRsrcIter sItr(allRsrc); !sItr.atEnd(); ++sItr) {
        Core::Instrument const &instr(sItr.getInstrument());
        Core::SensorMgr const &sensorMgr(instr.getBus().getSensorMgr());
        std::cout << 'S' << sItr.getSlotId() << ": " << instr.getName() << std::endl;
        std::cout <<sensorMgr << std::endl;
        Core::HWContext::ResourcePusher push(hwc, *sItr);
        Cosmos::ArrayOfDouble temps;
        Cosmos::ArrayOfInt swIds, calIdxs;
        Cosmos::ArrayOfString names;
        sensorMgr.swIds(swIds);
        sensorMgr.ids(calIdxs, names);
        sensorMgr.blockRead(hwc, temps);
        Cosmos::ArrayOfDouble cap_temps;
        Cosmos::ArrayOfInt cap_swIds;
        Cosmos::ArrayOfString cap_names;
        double cap_avgtemp;

        if (instr.getRsrcId().getMask().numBits() <= 1)
            continue;
        pwrIta->setS("HWContext.Resource", instr.getRsrcId().getName().c_str());
        pwrIta->getIarray("Sensor", cap_swIds, 0, 0);
        pwrIta->getSarray("Sensor", cap_names, 0, 0);
        pwrIta->getDarray("Sensor", cap_temps, 0, 0);
        pwrIta->getD("Sensor", cap_avgtemp);

        if (!rsrc.hasIntersect(*sItr))
            continue;
        int const len((UTL_INSTRUMENT_PARTNUM_VI100_16 == instr.getId().partNum()) ? 4 : 5);
        CHECK_EQUAL(len, swIds.size());
        CHECK_EQUAL(len, calIdxs.size());
        CHECK_EQUAL(len, names.size());
        CHECK_EQUAL(len, temps.size());
        // check for data from CapArea
        CHECK_EQUAL(len, cap_temps.size());
        CHECK_EQUAL(len, cap_swIds.size());
        CHECK_EQUAL(len, cap_names.size());
        // temps and calIdxs, names are of the same size and order
        for (int idx(0), sdx(0); idx < len; ++idx, ++sdx) {
            if (4 == len && 2 == idx)
                ++sdx; // skip mezz for VI100_16
            //std::cout <<idx<<": i"<<calIdxs[idx]<<" n"<<names[idx]<<" t"<<temps[idx]<<" t"<<sensorMgr.read(calIdxs[idx], hwc)<<std::endl;
            SensorId const &sensorId(sensorIds[sdx]);
            CHECK_EQUAL(sensorId.swId, swIds[idx]);
            CHECK_EQUAL(sensorId.swId, calIdxs[idx]);
            CHECK_EQUAL(sensorId.name, names[idx]);
            CHECK_EQUAL(-273.15, temps[idx]);
            CHECK_EQUAL(-273.15, sensorMgr.read(calIdxs[idx], hwc));
            // check for data from CapArea
            CHECK_EQUAL(sensorId.swId, cap_swIds[idx]);
            CHECK_EQUAL(sensorId.name, cap_names[idx]);
            CHECK_EQUAL(-273.15, cap_temps[idx]);
        }
        CHECK_EQUAL(-273.15, sensorMgr.readAverage(hwc));
        CHECK_EQUAL(-273.15, sensorMgr.read(-1, hwc));
        CHECK_EQUAL(-273.15, cap_avgtemp);
        //for (int jdx(3); (--jdx)> 0;) {
        //  Cosmos::MicroSecDelay::wait(1000000);
        //  for (int idx(0), sdx(0); idx < len; ++idx, ++sdx) {
        //    if (4 == len && 2 == idx)
        //      ++sdx; // skip mezz for VI100_16
        //    std::cout <<idx<<": j"<<calIdxs[idx]<<" n"<<names[idx]<<" t"<<temps[idx]<<" t"<<sensorMgr.read(calIdxs[idx], hwc)<<std::endl;
        //  }
        //}
    }
}
#endif // TEST_CPI_SENSORS
