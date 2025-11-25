#include "unit_test/LtxUtso.h"
#include "cap/area/CapArea.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"


using namespace LTXC;

namespace {
    const int numInstrs = 3;
    
    bool isSim() {
        static bool isSim(Core::TesterBusIf().isSimMode());
        return isSim;
    }
}

TEST(configTExampleDisplay)
{
    std::cout << "Running TExample Instruments Display test...\n\n"
              << "Display======================================================" << std::endl;

    Core::HWContext hwc;
    Core::Resource ourRsrcs("_PHX_TEXAMPLE");
    Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Normal);

    std::vector<const Core::ResourceId*> relatedList;
    Core::ResourceManager::Reference().findIntersectingResources(ourRsrcs, relatedList);
    std::cout<<"  RelatedRsrcs:"<<std::endl;
    for(unsigned int i(0); i < relatedList.size(); ++i) 
        std::cout<<"   "<<*relatedList[i]<<std::endl;
    std::cout <<std::endl;

    Core::TesterBusIf().displayConfig(std::cout, Core::ConfigDisplay::Normal);
    Core::TesterBus::InstrumentTable::getInstrumentTable().displayConfig(std::cout, Core::ConfigDisplay::Normal);
    std::cout << " SlotMask=" << Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()
              << "\n\n\nIters======================================================\n"
              << " Iter by Type:" << std::endl;
    for (Core::InstrTypeRsrcIter rItr(ourRsrcs); !rItr.atEnd(); ++rItr) {
        const Core::InstrumentTypeInfo &tInfo(rItr.getInstrTypeInfo());
        std::cout << "  IType:  " << tInfo.getTypeName() << "\n   Rsrc=" << tInfo.getInstrRsrcId() << std::endl;
    }
    
    std::cout << "\n Iter by Item:" << std::endl;
    for (Core::InstrItemRsrcIter rItr(ourRsrcs); !rItr.atEnd(); ++rItr) {
        const Core::InstrumentInfo &iInfo(rItr.getInstrInfo());
        std::cout << "  Item:  " << iInfo << "\n   Rsrc=" << iInfo.getRsrcId() << std::endl;
    }

    std::cout << "\n Iter by Slot:" << std::endl;
    for (Core::SlotRsrcIter rItr(ourRsrcs); !rItr.atEnd(); ++rItr) {
        const Core::InstrumentInfo &iInfo(rItr.getInstrInfo());
        std::cout<<"  Slot: " << rItr.getSlotId() << " " << iInfo << std::endl;
    }

    std::cout << "\n Iter by SegBus:" << std::endl;
    for (Core::SegmentRsrcIter rItr(ourRsrcs); !rItr.atEnd(); ++rItr) {
        std::cout<<"  SegBus: " << rItr.getRegisterBus().getName() << " " << *rItr << std::endl;
    }

    std::cout << "\n******* Instrument displayConfig:" << std::endl;
    for (Core::SlotRsrcIter rItr(ourRsrcs); !rItr.atEnd(); ++rItr) {
        Core::HWContext::ResourcePusher push(hwc, *rItr);
        const Core::Instrument &inst(rItr.getInstrument());
        std::cout << "\n  Slot: " << rItr.getSlotId() << " " << inst << std::endl;
        inst.displayConfig(hwc, std::cout, (Core::ConfigDisplay::Flags)0xffff, "  ");
    }

    // no event capability
    std::cout << "\n******* Event Capability display:" << std::endl;
    Cosmos::CapArea::rootArea("")->setS("TesterBus.Event.Capability.Display", ""); // rootArea("") to force get current local cap worker
}

TEST(configTExample)
{
    if (!isSim())
        return;

    std::cout << "Running TExample Instruments test..." << std::endl;
    
    Core::HWContext hwc;
    bool rsrcValid;
    int instrTypeId = -1;
    
    // Constants common to all Tailor Instruments
    const std::string parentName ("LTXC");
    const std::string BTmodName  ("PHX_TEXAMPLE");
    const std::string TuxModName ("Tuxedo");

    const int rsrcAlloc(16); // Min resource allocation size for a tailor instrument.
    const int rsrcSize(4); // TExample active resource size per instrument.

    const bool hwAccessOk = false;
    const std::string stateString("Configured");

    // Slot specific values
    struct SlotValues {
        int slot;
        std::string slotStr;
        std::string indexName;
        std::string instName;
        std::string partNum;
        std::string variation;   // Equivalent to FlashHeader.version
        std::string fullRev;     // derived from (version.revision)
        std::string revision;    // Equivalent to FlashHeader.revision
        std::string serialNum;   // Optional field in user_config
        // comment, uniqueId not tested.
    } slotVals[numInstrs] =
    //                                                                          serialNum
    //                                                                full          ^    
    // slot  slotStr    indexName      instName    partNum     var    rev    rev    ^    
    // ----  --------  -------------  ----------  ----------  ----  -------  ---   -^-   
          {{ 18, "Slot18", "IMA0_Slot18", "PHX_TEXAMPLE", "123-4567", "00", "00.BB", "BB", "1293029" },
           { 19, "Slot19", "IMA0_Slot19", "PHX_TEXAMPLE", "123-4567", "00", "00.CA", "CA", "1291129" },
           { 50, "Slot50", "IMA1_Slot18", "PHX_TEXAMPLE", "123-4567", "03", "03.AC", "AC", "2910391" }};

    // Test all TExample Instruments
    Core::Resource AllTestRsrc("PHX_TEXAMPLE", &rsrcValid);
    CHECK_EQUAL(true, rsrcValid);
    CHECK_EQUAL(rsrcSize * numInstrs, AllTestRsrc.getArraySize()); 

    std::set<int> instrItemIdSet;
    // Test the individual TExample Instruments
    for (int i=0; i<numInstrs; ++i) {
        // Acquire the objects for testing
        Core::Resource rsrc(slotVals[i].slotStr, &rsrcValid);
        CHECK(rsrcValid);
        CHECK_EQUAL(rsrcSize, rsrc.getArraySize());

        Core::SlotRsrcIter rItr(rsrc);
        CHECK(!rItr.atEnd());
        Core::HWContext::ResourcePusher stuffRsrc(hwc,*rItr);

        Core::Instrument &inst(rItr.getInstrument());

        const Core::InstrumentInfo     &instrInfo    = inst.getInstrInfo();
        const Core::Eeprom             &calStorage   = inst.getCalStorage();
        const Core::IdEeprom           &idEeprom     = inst.getIdEeprom();
        Core::InstrumentHistory        &instrHist    = inst.getInstrHistory();
        const Core::InstrumentBusSM    &bus          = inst.getBus();
        Core::InstrumentModule         &BTmodule     = inst.getModule(BTmodName);
        Core::InstrumentModule         &THmodule     = inst.getModule(TuxModName);

        const Core::InstrumentId       &instrumentId = instrInfo.getId();
        const Core::InstrumentTypeInfo &typeInfo     = instrInfo.getTypeInfo();
        const Core::ResourceId         &rsrcIdInfo   = instrInfo.getRsrcId();

        // Check values common to all instruments
        CHECK_EQUAL(slotVals[i].instName, inst.getName());
        std::string const fullName("LTXC_"+slotVals[i].instName);
        CHECK_EQUAL(fullName,    inst.getFactoryName());
        CHECK_EQUAL(stateString, inst.getStateString(hwAccessOk));
        CHECK_EQUAL(rsrcAlloc,   inst.getResourceSpaceSize());

        CHECK_EQUAL(fullName, instrInfo.getName());
        if (instrTypeId == -1)
            instrTypeId = instrInfo.getInstrTypeId();
        else
            CHECK_EQUAL(instrTypeId, instrInfo.getInstrTypeId());

        CHECK_EQUAL(inst.getBaseRsrc(), instrInfo.getBaseRsrc());
        CHECK_EQUAL(inst.getBaseRsrc(), BTmodule.getBaseRsrc());

        CHECK_EQUAL(true,              bus.isAlive(hwc));

        std::cout<<"************\n Modules:";
        for(int k(0); k < inst.listModules().size(); ++k)
            std::cout<<" ["<<k<<"]:"<<inst.listModules()[k]->getName();
        std::cout<<std::endl;

        Core::FpgaList flist; // Verify all expected FPGAs are available and programmable.
        inst.gatherFpgas(hwc, flist, "*");
        std::cout<<" Fpgas:";
        for(int k(0); k < flist.size(); ++k)
            std::cout<<" ["<<k<<"]:"<<flist[k]->getName();
        std::cout<<std::endl;

        // ** Test the objects the UCST has added.
        int j(0); // Test Modules
        const char *modNames[] = { "CPIn", "Tuxedo", "PHX_TEXAMPLE", "TopHatID", 0 };
        for (const char **nptr(&modNames[0]); *nptr != 0; ++nptr, ++j) 
            if (j < inst.listModules().size())
                CHECK_EQUAL(*nptr, inst.listModules()[j]->getName());
        CHECK_EQUAL(j, inst.listModules().size());

        CHECK_EQUAL(true,       BTmodule.validId(hwc));
        CHECK_EQUAL(true,       BTmodule.isAlive(hwc));
        CHECK_EQUAL(BTmodName,  BTmodule.getName());
        CHECK_EQUAL(true,       THmodule.validId(hwc));
        CHECK_EQUAL(true,       THmodule.isAlive(hwc));
        CHECK_EQUAL(TuxModName, THmodule.getName());

        std::string eepName;
        BTmodule.findEeprom("", &eepName);
        CHECK_EQUAL("Id", eepName);
        THmodule.findEeprom("", &eepName);
        CHECK_EQUAL("Id", eepName);
        CHECK_EQUAL(parentName,        instrumentId.parentName());
        CHECK_EQUAL(slotVals[i].instName, instrumentId.getName());
        CHECK_EQUAL(fullName,          instrumentId.getFullName());
        CHECK_EQUAL(slotVals[i].instName, instrumentId.partName());

        Core::FpgaList fpgas; // Verify all expected FPGAs are available and programmable.
        const char *expFpgas[] = { "CPIn", "FPGA1", "FPGA2", 0 };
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
        CHECK_EQUAL(slotVals[i].instName+':'+slotVals[i].indexName, instrInfo.getPathName());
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
