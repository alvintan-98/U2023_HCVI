//-----------------------------------------------------------------------------
// configAT1xLIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "boost/lexical_cast.hpp"
#include "cap/area/CapArea.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"       // for CpiRegMirror
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"  // for getSlotChannelSyntax()
#include "instrument_generic/generic/Instrument.h"          // for SlotRsrcIter
#include "instrument_generic/generic/InstrumentBusSM.h"     // for InstrumentBusSM
#include "instrument_generic/generic/InstrumentHistory.h"   // for InstrumentHistory
#include "testerbus/manager/InstrumentTable.h"              // for InstrumentTable
#include "testerbus/manager/TesterBusIf.h"                  // for TesterBusIf
#include "testerbus/resource/InstrTypeRsrcIter.h"           // for InstrTypeRsrcIter
#include "testerbus/resource/InstrItemRsrcIter.h"           // for InstrItemRsrcIter
#include "testerbus/resource/SlotRsrcIter.h"                // for SlotRsrcIter
#include "cosmlib/time/LoopTimer.h"                         // for LoopTimer
#include <iomanip>                                          // for setfill, setw

#include "config/phx_at1x/at1xGlobals.h"

using namespace LTXC;
//using namespace Phoenix;
using namespace PHX_AT1x;    // for MAX_RESOURCES_PER_BOARD, MAX_RESOURCES_PER_SEGMENT..

namespace {
    typedef std::vector<int> RsrcList;
    void ConstructUnNumberedResource(RsrcList const &baseRsrcs, int const rsrcOffset, int const numRsrc, Cosmos::BitMask &bitMask) {
        std::cout << "ConstructUnNumberedResource : numRsrc " << numRsrc << std::endl;
        int rsrcNum = 0;
        for (RsrcList::const_iterator btr(baseRsrcs.begin()), bEnd(baseRsrcs.end()); btr < bEnd; ++btr) {        
            for (rsrcNum=0; rsrcNum < numRsrc; ++rsrcNum) { 
                bitMask += *btr + rsrcOffset + rsrcNum;     // AT_xx   
            }
        }
    }
    void ConstructNumberedResource(std::string const &rsrcBaseName, int const slotNum,
                                   int const segBaseRsrc, int const rsrcChn, int const segRscOffset, 
                                   Cosmos::BitMask &bitMask, std::string &name) {

        bitMask = boost::lexical_cast<std::string>(segBaseRsrc + rsrcChn);
        name = Phoenix::PHXResourceHelper::getSlotChannelSyntax(segRscOffset + rsrcChn + 1, slotNum, rsrcBaseName);
        
    }
}

  TEST(configAT1xDisplay)
  {
      std::cout << "Running AT1x Instruments Display test...\n\n";

      Core::Resource instrRsrcs("_PHX_AT1x");           // Look for all related AT1x instrument resources, including SlotID.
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

      std::cout<<"AT1x: "<<sortList.size()<<" related resources: "<<instrRsrcs <<std::setfill(' ')<<std::endl;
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
    for (Core::InstrTypeRsrcIter rItr(instrRsrcs); !rItr.atEnd(); ++rItr) {
        Core::InstrumentTypeInfo const &tInfo(rItr.getInstrTypeInfo());
        Core::Instrument const &inst(Core::SlotRsrcIter(*rItr).getInstrument());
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

TEST(configAT1x)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;

    std::cout << "Running AT1x Instruments test..." << std::endl;

    bool rsrcValid;
    int instrTypeId = -1;

    // Constants common to all AT1x Instruments
    std::string const parentName ("LTXC");
    std::string const instName   (UTL_PHX_BOARD_NAME_AT1x);
    std::string const instIdName (UTL_PHX_BOARD_NAME_AT1x);
    std::string const partName   (UTL_PHX_BOARD_NAME_AT1x);
    std::string const factoryName(UTL_PHX_INSTRUMENT_FAC_AT1x);
    std::string const fullName   (UTL_PHX_INSTRUMENT_FAC_AT1x);
    std::string const calName    ("CalData");
    // std::string const pogoId(""); // FIXME When is Instrument::insertPogoMap called?
    int const instRsrcSize(MAX_RESOURCES_PER_BOARD);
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
        { 3 , "Slot3",  "IMA0_Slot3",  "PHX_AT1x:IMA0_Slot3", "979-1697", "00.AA", "00", "AA", "88880000" },
        { 4 , "Slot4",  "IMA0_Slot4",  "PHX_AT1x:IMA0_Slot4", "979-1697", "01.AB", "01", "AB", "88880001" },
        { 33, "Slot33", "IMA1_Slot1",  "PHX_AT1x:IMA1_Slot1", "979-1697", "02.BC", "02", "BC", "88880002" }
    };

    // Test all AT1x Instruments
    Core::Resource AllAT1xRsrc("AT1x", &rsrcValid);
    const char *name = "AT1x";
    std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
    CHECK(rsrcValid);
    std::cout << "Checking(name=" << name << ",size=" << AllAT1xRsrc.getArraySize() << ")" << std::endl;
    std::cout << "name = " << AllAT1xRsrc.getName() << std::endl;
    CHECK_EQUAL(instRsrcSize * numInstrs, AllAT1xRsrc.getArraySize());

    // Test the individual AT1x Instruments
    for (int idx = 0; idx < numInstrs; ++idx) {
        // Acquire the objects for testing
        Core::Resource rsrc(slotVals[idx].slotStr, &rsrcValid);
        CHECK(rsrcValid);
        CHECK_EQUAL(MAX_RESOURCES_PER_BOARD * 3, rsrc.getArraySize()); // *3 for AT_#, AT_#_DIGITAL, AT_#_DC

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
        CHECK_EQUAL(MAX_RESOURCES_PER_BOARD * 3, inst.getResourceSpaceSize()); // *3 for AT_#, AT_#_DIGITAL, AT_#_DC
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
        char const *const regBusNames[] = { "Seg0", "Seg1", "Seg2", "Seg3", "Seg4", "CpiCfgBus", 0 };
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
            {"AT1xSeg1", instBaseRsrc + (MAX_RESOURCES_PER_SEGMENT*3) * 0}, // *3 for AT_#, AT_#_DIGITAL, AT_#_DC
            {"AT1xSeg2", instBaseRsrc + (MAX_RESOURCES_PER_SEGMENT*3) * 1}, // *3 for AT_#, AT_#_DIGITAL, AT_#_DC
            {"AT1xSeg3", instBaseRsrc + (MAX_RESOURCES_PER_SEGMENT*3) * 2}, // *3 for AT_#, AT_#_DIGITAL, AT_#_DC
            {"AT1xSeg4", instBaseRsrc + (MAX_RESOURCES_PER_SEGMENT*3) * 3}  // *3 for AT_#, AT_#_DIGITAL, AT_#_DC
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
        char const *expFpgas[] = { "CPIq", "AT1x", "AT1x", "AT1x", "AT1x", 0 };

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

TEST(configAT1xUnNumberedResources)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;

    std::cout << "Running AT1x Instrument Un-Numbered Resources test..." << std::endl;
    // Get AT1x base resource values
    {
        int rsrcOffset=0;
        bool rsrcValid=false;
        int maxRsrcPerSegment = MAX_RESOURCES_PER_SEGMENT;
        RsrcList baseRsrcVec;
        Cosmos::BitMask bitMask;

        Core::Resource AT1x_Rsrc(UTL_PHX_HWTYPE_AT1x, &rsrcValid);
        const char *name = UTL_PHX_HWTYPE_AT1x;
        std::cout << "Checking(name=" << name << ",valid=" << (rsrcValid ? "true" : "false" ) << ")" << std::endl;
        CHECK(rsrcValid);

        for (Core::SlotRsrcIter rItr(AT1x_Rsrc); !rItr.atEnd(); ++rItr)    {
            std::cout << "baseRsc = " <<  rItr->getInstrument().getBaseRsrc() << std::endl;
            baseRsrcVec.push_back(rItr->getInstrument().getBaseRsrc());
        }
        
        bitMask.clear();
        for (int segIdx=0; segIdx < NUM_SEGMENTS; ++segIdx) {
            int segRsrcOffset = (segIdx * maxRsrcPerSegment * 3);  // *3 for AT_#, AT_#_DIGITAL, AT_#_DC
            ConstructUnNumberedResource(baseRsrcVec, segRsrcOffset, maxRsrcPerSegment, bitMask);
        }
        std::cout << "Checking(bitmask="
                  << '"' << bitMask << '"' << "=="
                  << '"' << AT1x_Rsrc.constructMask() << '"' << ")" << std::endl;
        CHECK_EQUAL(bitMask, AT1x_Rsrc.constructMask());
    }
}

TEST(configAT1xNumberedResources)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode())
        return;

    std::cout << "Running AT1x Instrument Numbered Resources test..." << std::endl;
    {
        bool rsrcValid=false;
        std::string instrName("PHX_AT1x");
        std::string name;
        Cosmos::BitMask bitMask;
        typedef std::map<int,int> SlotRsrcMap;
        SlotRsrcMap slotRsrcMap;

        // Get AT1x base resource values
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

        // 64 at1x resources per board
        std::string rsrcBaseName("AT");
        
        int maxSegmentsPerBoard = NUM_SEGMENTS;
        int maxResourcesPerSegment = MAX_RESOURCES_PER_SEGMENT;
        for (SlotRsrcMap::iterator str(slotRsrcMap.begin()), sEnd(slotRsrcMap.end()); str != sEnd; ++str) {
            int slotNum = str->first;
            int baseRsrc = str->second;
            // std::cout << "---1--- slotNum: " << slotNum << ", baseRsrc: " << baseRsrc << std::endl;
            for (int segIdx=0; segIdx < maxSegmentsPerBoard; ++segIdx) {
                int baseSegIdx = baseRsrc + (maxResourcesPerSegment * segIdx * 3);  // *3 for AT_#, AT_#_DIGITAL, AT_#_DC
                for (int rsrcChn=0; rsrcChn < maxResourcesPerSegment; ++rsrcChn) {
                    ConstructNumberedResource(rsrcBaseName, slotNum, baseSegIdx, rsrcChn, (maxResourcesPerSegment*segIdx), bitMask, name);
                    Core::Resource rsrc(name, &rsrcValid);
                    CHECK(rsrcValid);
                    CHECK_EQUAL(bitMask, rsrc.constructMask());
                    // std::cout << "    ---2--- slotNum: " << slotNum << ", baseRsrc: " << baseRsrc << ", segIdx: " << segIdx << ", baseSegIdx: " << baseSegIdx << ", rsrcChn: " << rsrcChn << ", name: " << name << ", bitMask: " << bitMask << std::endl;
                    std::string dpName = name + "_DIGITAL";
                    Core::Resource dpRsrc(dpName, &rsrcValid);
                    bitMask.shift(maxResourcesPerSegment);
                    CHECK(rsrcValid);
                    CHECK_EQUAL(bitMask, dpRsrc.constructMask());
                    std::string acName = name + "_DC";
                    Core::Resource acRsrc(acName, &rsrcValid);
                    bitMask.shift(maxResourcesPerSegment);
                    CHECK(rsrcValid);
                    CHECK_EQUAL(bitMask, acRsrc.constructMask());
                }
            }
        }
    }
}



TEST(checkAT1xRuntimeTagSpeed)
{
    Core::Resource instrRsrcs("PHX_AT1x");          // Look for all related AT1x instrument resources, including SlotID.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    std::cout << "Running AT1x register Tag round-trip timing measurement..." << std::endl;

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
