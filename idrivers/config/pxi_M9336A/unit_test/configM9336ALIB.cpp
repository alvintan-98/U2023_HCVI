#include <map>
#include <vector>
#include <iomanip>

#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "cap/area/CapArea.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "support_lib/rf_config/RFConfigManager.h"

#include "config/pxi_M9336A/M9336A_globals.h"

using namespace LTXC;
using namespace std;

#define ConfigDisplayTest         true
#define ConfigTest                true
#define NonNumberedResourcesTest  true
#define NumberedResourcesTest     true


#define PIN_NAME_PREFIX         UTL_M9336A_PIN_NAME_PREFIX
#define INSTRUMENT_NAME         UTL_M9336A_NAME
#define INSTRUMENT_FULL_NAME    UTL_M9336A_FULL_NAME
#define NUM_RESOURCES           MAX_RESOURCES_PER_M9336A
#define HWTYPE                  UTL_M9336A_HWTYPE
#define VENDOR                  "KS"
////////////////////////////////////////////////////////////////////////////////
//
#define verboseLevel() 1
#define dout if (verboseLevel()>=1) cout
#define derr if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": error: "
#define dinfo if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ <<": info: "
#define dwarn if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": warning: "

////////////////////////////////////////////////////////////////////////////////
//
std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

////////////////////////////////////////////////////////////////////////////////
//
class PrologueEpilogue
{
public:
    ////////////////////////////////////////////////////////////////////////////////
    PrologueEpilogue(string fileName, uint32_t lineNo, string testName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mTestName = testName;

        cout << "=================================================" << endl;
        cout << "TEST(" << mTestName << "):" << mLineNo << " begin" << endl;
    }

    ~PrologueEpilogue()
    {
        cout << "TEST(" << mTestName << "):" << mLineNo << " end" << endl;
        cout << endl;
    }

public:
    string mFileName;
    uint32_t mLineNo;
    string mTestName;
};

#define PrintTestName(); \
    PrologueEpilogue prologueEpilogue(__FILE__, __LINE__, __CLASS_NAME__);

////////////////////////////////////////////////////////////////////////////////
//
#if ConfigDisplayTest
TEST(ConfigDisplay)
{
    PrintTestName();

    Core::Resource instrRsrcs("_PXI_M9336A"); // Look for all related AWGKS instrument resources, including SlotID.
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
    
    std::cout<<"AWGKS: "<<sortList.size()<<" related resources: "<<instrRsrcs
             <<std::setfill(' ')<<std::endl;
    for(SortedIds::const_iterator itr(sortList.begin()), etr(sortList.end()); itr != etr; ++itr) 
        std::cout<<"    "<<std::left<<std::setw(len)<<itr->first<<std::right<<" == "<<*itr->second<<std::endl;

    Core::HWContext hwc;
    Core::Resource allRsrcs("AllSystemResources");

    dout << "..................................................................." << endl;
    Core::ResourceManager::Reference().displayConfig(cout, Core::ConfigDisplay::Extra);
    Core::TesterBusIf().displayConfig(cout, Core::ConfigDisplay::Extra);
    Core::TesterBus::InstrumentTable::getInstrumentTable().displayConfig(cout, Core::ConfigDisplay::Extra);
    cout << " SlotMask=" << Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()
         << "\n\n\nIters======================================================\n"
         << " Iter by Type:" << endl;
    for (Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr)
    {
        Core::InstrumentTypeInfo const &tInfo(rItr.getInstrTypeInfo());
        cout << "  IType:  " << tInfo.getTypeName() << "\n   Rsrc=" << tInfo.getInstrRsrcId() << endl;
    }

    cout << "\n Iter by Item:" << endl;
    for (Core::InstrItemRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr)
    {
        Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
        cout << "  Item:  " << iInfo << "\n   Rsrc=" << iInfo.getRsrcId() << endl;
    }

    cout << "\n Iter by Slot:" << endl;
    for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr)
    {
        Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
        cout << "  Slot: " << rItr.getSlotId() << " " << iInfo << endl;
    }

    cout << "\n Iter by SegBus:" << endl;
    for (Core::SegmentRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr)
    {
        cout << "  SegBus: " << rItr.getRegisterBus().getName() << " " << *rItr << endl;
    }

    cout << "\n******* Instrument displayConfig:" << endl;
    for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr)
    {
        Core::HWContext::ResourcePusher push(hwc, *rItr);
        Core::Instrument const &inst(rItr.getInstrument());
        cout << "\n  Slot: " << rItr.getSlotId() << " " << inst << endl;
        inst.displayConfig(hwc, cout, static_cast<Core::ConfigDisplay::Flags>(0xffff), "  ");
    }

    cout << "\n******* RegBus by type display:" << endl;
    for (Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr)
    {
        Core::InstrumentTypeInfo const &tInfo(rItr.getInstrTypeInfo());
        Core::Instrument const &inst(Core::SlotRsrcIter(*rItr).getInstrument());
        Core::InstrumentBusSM::RegBusTable const &rbTbl(inst.getBus().getRegBuses());
        cout << "\n  IType:  " << tInfo.getFactoryName()
             << ", num RegBus's= " << rbTbl.size() << endl;

    }

    dout << "\n******* Event Capability display:" << endl;
    Cosmos::CapArea::rootArea("")->setS("TesterBus.Event.Capability.Display", "");  // rootArea("") to force get current local cap worker
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if ConfigTest
TEST(Config)
{
    PrintTestName();

    Core::HWContext hwc;
    bool resourceValid;
    int instrTypeId = -1;

    int const calStorageSize = 0;
    int const histStorageSpace = 0;

    typedef struct tagSlotInfo
    {
        int slot;
        std::string slotStr;
        std::string indexName;
        std::string pathName;
        std::string partNum;
        std::string fullRev;    // derived from (version.revision)
        std::string variation;  // equivalent to FlashHeader.version
        std::string revision;   // equivalent to FlashHeader.revision
        std::string serialNum;  // Optional field in user_config
    } SlotInfo;

    vector<SlotInfo> slotInfos = {
            { 128, "Slot128", "PXI0_Slot128", "PXI_M9336A:PXI0_Slot128", "118-8431", "00", "00", "", "0" },
            { 129, "Slot129", "PXI0_Slot129", "PXI_M9336A:PXI0_Slot129", "118-8431", "00", "00", "", "0" },
    };

    int const numSlots = slotInfos.size();

    for (unsigned slotNo = 0; slotNo < numSlots; ++slotNo)
    {
        std::ostringstream buff;
        bool valid;
        Core::Resource rsrc(slotInfos[slotNo].slotStr, &valid);
        if (!valid)
            dout << "Resource not valid:  " << slotInfos[slotNo].slotStr << endl;
        CHECK_EQUAL(true, valid);
    }

    // Test all M9336A Instruments
    Core::Resource InstrumentRsrc(INSTRUMENT_NAME, &resourceValid);
    CHECK_EQUAL(true, resourceValid);
    CHECK_EQUAL(NUM_RESOURCES * numSlots, InstrumentRsrc.getArraySize());

    for (int slotNo = 0; slotNo < numSlots; ++slotNo)
    {
        // Acquire the objects for testing
        Core::Resource rsrc(slotInfos[slotNo].slotStr, &resourceValid);
        CHECK(resourceValid);
        CHECK_EQUAL(NUM_RESOURCES, rsrc.getArraySize());

        Core::SlotRsrcIter rItr(rsrc);
        CHECK(!rItr.atEnd());
        Core::HWContext::ResourcePusher stuffRsrc(hwc, *rItr);  // unused
        CHECK_EQUAL(slotInfos[slotNo].slot, rItr.getSlotId());

        Core::Instrument &inst(rItr.getInstrument());
        Core::IdEeprom const &idEeprom(inst.getIdEeprom());  // unused

        // Check values common to all instruments
        CHECK_EQUAL(INSTRUMENT_NAME, inst.getName());
        CHECK_EQUAL(INSTRUMENT_FULL_NAME, inst.getFactoryName());
        CHECK_EQUAL("Configured", inst.getStateString(false));
        CHECK_EQUAL(NUM_RESOURCES, inst.getResourceSpaceSize());

        // Testing information from InstrumentInfo
        Core::InstrumentInfo const &instrInfo(inst.getInstrInfo());
        int const instBaseRsrc(inst.getBaseRsrc());
        Core::InstrumentTypeInfo const &typeInfo(instrInfo.getTypeInfo());  // unused
        Core::ResourceId const &rsrcIdInfo(instrInfo.getRsrcId());  // unused
        CHECK_EQUAL(INSTRUMENT_FULL_NAME, instrInfo.getName());

        if (instrTypeId == -1)
        {
            instrTypeId = instrInfo.getInstrTypeId();
        }
        else
        {
            CHECK_EQUAL(instrTypeId, instrInfo.getInstrTypeId());
        }

        CHECK_EQUAL(instBaseRsrc, instrInfo.getBaseRsrc());
        CHECK_EQUAL(slotInfos[slotNo].indexName, instrInfo.getIndexName());
        CHECK_EQUAL(slotInfos[slotNo].pathName, instrInfo.getPathName());
        CHECK_EQUAL(slotInfos[slotNo].slot, instrInfo.getSlotId());
        CHECK_EQUAL(slotInfos[slotNo].fullRev, instrInfo.getVRev());
        //CHECK_EQUAL(slotVals[idx].uniqueId,  instrInfo.getUniqueId());

        // Testing information from InstrumentId
        Core::InstrumentId const &instrumentId(instrInfo.getId());
        CHECK_EQUAL(VENDOR, instrumentId.parentName());
        CHECK_EQUAL(INSTRUMENT_NAME, instrumentId.getName());
        CHECK_EQUAL(INSTRUMENT_FULL_NAME, instrumentId.getFullName());
        CHECK_EQUAL(INSTRUMENT_NAME, instrumentId.partName());
        CHECK_EQUAL(slotInfos[slotNo].partNum, instrumentId.partNum());
        CHECK_EQUAL(slotInfos[slotNo].variation, instrumentId.variationId());
        CHECK_EQUAL(slotInfos[slotNo].revision, instrumentId.revisionId());
        CHECK_EQUAL(slotInfos[slotNo].serialNum, instrumentId.serialNum());
        //CHECK_EQUAL(slotVals[idx].comment,     instrumentId.comment());

        // Testing information from Eeprom
        Core::Eeprom const &calStorage(inst.getCalStorage());
        CHECK_EQUAL(calStorageSize, calStorage.getSize());
        CHECK_EQUAL("NullEeprom", calStorage.getName());

        // Testing information from InstrumentHistory
        // No test for IdEeprom, other than it exists.
        // It only contains 1 method Id extraction which must work for instrument existence on the system.
        Core::InstrumentHistory &instrHist(inst.getInstrHistory());
        unsigned int histSpace;
        instrHist.remainingSpace(hwc, &histSpace);
        CHECK_EQUAL(histStorageSpace, histSpace);

        Core::InstrumentHistory::HistoryList const &histList(instrHist.getHistory(hwc));
        CHECK_EQUAL(0, histList.size());  // TODO should not check against size 0

        // Testing information from InstrumentBusSM
        Core::InstrumentBusSM const &bus(inst.getBus());
        CHECK_EQUAL(true, bus.isAlive(hwc));
        // Test registerBus entries.
        ++rItr;
        CHECK(rItr.atEnd());
    }
}
#endif

///////////////////////////////////////////////////////////////////////////////
//
#if NonNumberedResourcesTest
TEST(NonNumberedResources)
{
    PrintTestName();

    bool resourceValid;
    Core::Resource resource(HWTYPE, &resourceValid);
    CHECK(resourceValid);

    vector<int> baseResources;

    for (Core::SlotRsrcIter it = resource; !it.atEnd(); ++it)
        baseResources.push_back(it->getInstrument().getBaseRsrc());

    Cosmos::BitMask bitMask;
    bitMask.clear();

    for (vector<int>::const_iterator it = baseResources.begin(); it != baseResources.end(); ++it)
    {
        for (int resourceNo = 0; resourceNo < NUM_RESOURCES; ++resourceNo)
        {
            bitMask += *it + resourceNo;
        }
    }

    CHECK_EQUAL(bitMask, resource.constructMask());
}
#endif

///////////////////////////////////////////////////////////////////////////////
//
#if NumberedResourcesTest
TEST(NumberedResources)
{
    PrintTestName();

    bool resourceValid;
    std::map<int, int> slotToResourceMap;
    vector<string> rsrcNames = { "Slot128", "Slot129" };

    for (vector<string>::const_iterator it = rsrcNames.begin(); it != rsrcNames.end(); ++it)
    {
        Core::Resource slotRsrc(it->c_str(), &resourceValid);
        CHECK(resourceValid);
        CHECK_EQUAL(INSTRUMENT_NAME, slotRsrc.getInstrument().getName());
        slotToResourceMap[stoi(it->substr(4))] = slotRsrc.getInstrument().getBaseRsrc();
    }

    // Done checking all the simConfig AwgKS instruments exist.
    int numFound(0); // Verify they are registered to the RfSystem::HwConfigTable as AWG instruments.
    const Core::InstrumentList &iList(RFSystem::HwConfigTable::get().getRegisteredInstruments(Cosmos::PooledString("AWG")));
    for(unsigned int i(0); i< iList.size(); ++i) 
        if (slotToResourceMap.find(iList[i]->getSlotId()) != slotToResourceMap.end()) 
            numFound++;
    CHECK(numFound == slotToResourceMap.size());

    std::string name;
    for (std::map<int, int>::iterator it = slotToResourceMap.begin(); it != slotToResourceMap.end(); ++it)
    {
        int slotNo = it->first;
        int baseResourceNo = it->second;
        Cosmos::BitMask bitMask;

        {
            name = std::string("Slot") + std::to_string(slotNo) + "." + PIN_NAME_PREFIX + "_" + "1_P";
            Core::Resource rsrc(name, &resourceValid);
            CHECK(resourceValid);
            CHECK_EQUAL((bitMask = 0, bitMask += baseResourceNo + 0), rsrc.constructMask());
        }

        {
            name = std::string("Slot") + std::to_string(slotNo) + "." + PIN_NAME_PREFIX + "_" + "1_N";
            Core::Resource rsrc(name, &resourceValid);
            CHECK(resourceValid);
            CHECK_EQUAL((bitMask = 0, bitMask += baseResourceNo + 1), rsrc.constructMask());
        }

        {
            name = std::string("Slot") + std::to_string(slotNo) + "." + PIN_NAME_PREFIX + "_" + "2_P";
            Core::Resource rsrc(name, &resourceValid);
            CHECK(resourceValid);
            CHECK_EQUAL((bitMask = 0, bitMask += baseResourceNo + 2), rsrc.constructMask());
        }

        {
            name = std::string("Slot") + std::to_string(slotNo) + "." + PIN_NAME_PREFIX + "_" + "2_N";
            Core::Resource rsrc(name, &resourceValid);
            CHECK(resourceValid);
            CHECK_EQUAL((bitMask = 0, bitMask += baseResourceNo + 3), rsrc.constructMask());
        }

        {
            name = std::string("Slot") + std::to_string(slotNo) + "." + PIN_NAME_PREFIX + "_" + "3_P";
            Core::Resource rsrc(name, &resourceValid);
            CHECK(resourceValid);
            CHECK_EQUAL((bitMask = 0, bitMask += baseResourceNo + 4), rsrc.constructMask());
        }

        {
            name = std::string("Slot") + std::to_string(slotNo) + "." + PIN_NAME_PREFIX + "_" + "3_N";
            Core::Resource rsrc(name, &resourceValid);
            CHECK(resourceValid);
            CHECK_EQUAL((bitMask = 0, bitMask += baseResourceNo + 5), rsrc.constructMask());
        }

        for (int jnum(1); jnum<4; jnum++) { // Check for RFConnectionMap Jnumbers
            name = "AWGKS"+std::to_string(slotNo)+"_J"+std::to_string(jnum);
            Core::Resource rsrc(name, &resourceValid);
#if 0
            std::cout << slotNum << ", " << baseRsrc << ": " << name << ", " << rsrc << ", " << rsrcValid << std::endl;
#endif
            CHECK(resourceValid);
        }
    }
}
#endif
