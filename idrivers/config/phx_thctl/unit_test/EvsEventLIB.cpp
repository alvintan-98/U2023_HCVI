#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

//
//  THCTL - EVS Event system test.  Utilizes a GX instrument which allows a single 
//   board to generate multiple Events that occur in parallel and singularly.
//
//   Look at pattern file to see expected sequence: 123456782134576823456781
//
//  EUT-SimMode is mainly used to assure pattern definition and system/HW setup are legal.
//   Results processing only occurs on real HW in the HUT.
//   The testing is executed multiple times (currenlty 500) to look for intermittent missed events.
//



#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

#include "config/phx_gx1/GX1Globals.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/eventbus/EventFolder.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "cosmlib/time/LoopTimer.h"
#include <iomanip>

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

////////////////////////////////////////////////////////////////////////////////
using namespace UTL;
using namespace LTXC;

#define LOCAL static

////////////////////////////////////////////////////////////////////////////////
LOCAL bool isSim();

////////////////////////////////////////////////////////////////////////////////
LOCAL utl_HWAttr& getHwAttr();
LOCAL void dumpRegisters();
LOCAL void dumpEvents();

////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------
LOCAL bool isSim()
{
    static bool val = Core::TesterBusIf().isSimMode();
    return val;
}

//------------------------------------------------------------------------------
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
LOCAL void BreakPoint(const char* label, bool failFlag)
{
    char msg[512];
    snprintf(msg, sizeof(msg), "Breakpoint \"%s\" :", label);

    if (RunTime.BreakpointActive("OnFail") && failFlag) {
        std::cout << msg << std::endl;
        dumpRegisters();
        dumpEvents();
        RunTime.Breakpoint("OnFail", msg);
    }
    else {
        char byLabel[512];
        snprintf(byLabel, sizeof(byLabel), "%s", label);
        if (RunTime.BreakpointActive(byLabel)) {
            std::cout << msg << std::endl;
            RunTime.Breakpoint(byLabel, msg);
        }
    }
}

////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for GX1 instrument that supports pattern triggering
LOCAL utl_HWAttr& getHwAttr()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}


////////////////////////////////////////////////////////////////////////////////////////////
// TG_COMP_TRIG
//+-----------+-----+-------+-----------------------------------------------+
//| BIT FIELD | R/W | RESET |           DESCRIPTION                         |
//+-----------+-----+-------+-----------------------------------------------+
//| [14]      |  WE |  -    |  EN_WE: write enable for [13:10]              |
//+-----------+-----+-------+-----------------------------------------------+
//| [13]      |  RW |  0    |  EN:  Enable event.                           |
//+-----------+-----+-------+-----------------------------------------------+
//| [12:10]   |  RW |  0    |  EV:  Event number to drive                   |
//+-----------+-----+-------+-----------------------------------------------+
//| [9]       |  WE |  -    |  CMP_WE: write enable for [8:0]               |
//+-----------+-----+-------+-----------------------------------------------+
//| [8]       |  RW |  0    |  CMP:  Comparator to select.                  |
//|           |     |       |    0: Comparator Low Vol                      |
//|           |     |       |    1: Comparator High Voh                     |
//+-----------+-----+-------+-----------------------------------------------+
//| [7]       |  RW |  0    |  POL:  Polarity                               |
//|           |     |       |    0: Dut  falling edge generates event pulse |
//|           |     |       |    1: Dut rising edge generates event pulse   |
//+-----------+-----+-------+-----------------------------------------------+
//| [5:0]     |  RW |  0    |  CH:  Channel to select as trigger source.    |
//+-----------+-----+-------+-----------------------------------------------+

LOCAL void dumpRegisters()
{
    std::set<Core::RegisterBus*> buses;

    {

        PinML allPins("AllPins");
        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        iPins.SetFilter(getHwAttr());

        for (Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
        {
            buses.insert(segItr->currRegisterBus());
        }

        printf("\n................................................................\n");

        printf("Pin Triggers (register TG_COMP_TRIG):\n");
        printf("%4s%8s%8s%12s%10s%9s%10s\n", "Seg", "Enable", "Event", "Comparator", "Polarity", "Channel", "     Raw");
        printf("%4s%8s%8s%12s%10s%9s%10s\n", "---", "------", "-----", "----------", "--------", "-------", "--------");

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        for (std::set<Core::RegisterBus*>::iterator it = buses.begin(); it != buses.end(); it++) {
            Core::RegisterBus* bus = *it;
            int baseRscr = bus->getBaseRsrc();
            uint32_t seg = bus->getUid();
            reg.setRegisterBus(*bus);

            uint32_t val = reg.read(PHX_GX1::SEG1::STG::TG_COMP_TRIG);
            printf("%4d%8c%8d%12c%10c%9d  %08X\n", seg, "NY"[(val >> 13) & 1], (val >> 10) & 3, "LH"[(val >> 8) & 1], "\\/"[(val >> 7) & 1], (val >> 0) & 0x3F, val);

        }

        printf("\n");
        printf("Pattern Triggers (register TRIG_FLG_EN):\n");
        printf("%4s%10s%10s\n", " Seg", "01234567", "  Raw");
        printf("%4s%10s%10s\n", "----", "--------", "--------");
        for (std::set<Core::RegisterBus*>::iterator it = buses.begin(); it != buses.end(); it++) {
            Core::RegisterBus* bus = *it;
            int baseRscr = bus->getBaseRsrc();
            uint32_t seg = bus->getUid();
            reg.setRegisterBus(*bus);

            uint32_t val = reg.read(PHX_GX1::SEG1::STG::TRIG_FLG_EN);
            printf("%4d%3c%c%c%c%c%c%c%c  %08X\n", seg, " *"[(val >> 0) & 1], " *"[(val >> 1) & 1], " *"[(val >> 2) & 1], " *"[(val >> 3) & 1], " *"[(val >> 4) & 1], " *"[(val >> 5) & 1], " *"[(val >> 6) & 1],
                   " *"[(val >> 7) & 1],
                   val);
        }

        printf("\n");
        printf("EVMAP:\n");
        printf("%4s%10s\n", " Seg", "  Raw");
        printf("%4s%10s\n", "----", "--------");
        for (std::set<Core::RegisterBus*>::iterator it = buses.begin(); it != buses.end(); it++) {
            Core::RegisterBus* bus = *it;
            int baseRscr = bus->getBaseRsrc();
            uint32_t seg = bus->getUid();
            reg.setRegisterBus(*bus);

            uint32_t val = reg.read(PHX_GX1::SEG1::CPIN::EVMAP);
            printf("%4d  %08X\n", seg, val);
        }
        printf("\n");
    }
}


////////////////////////////////////////////////////////////////////////////////
LOCAL void dumpEvents()
{
    printf("\n................................................................\n");
    Core::TesterBusIf().displayEvents(std::cout);
    cout << endl;
}

////////////////////////////////////////////////////////////////////////////////
TEST(Rsrc)
{
    std::cout << "=====System resources====" << std::endl;
    std::string rsrcName;
    Core::Resource tstRsrc("AllSystemResources");
    for(Core::RsrcItemIter rItr(tstRsrc); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem &rItm(rItr.getFirstResourceItem());
        rsrcName = ("Slot"+std::to_string(rItm.getSlotId())
                    +"["+std::to_string(rItm.getInstrRelativeId())+"]");
        Core::Resource tstRsrc(rsrcName);
        const Core::ResourceItem &tItm(tstRsrc.getFirstResourceItem());
        bool isSelf(tstRsrc.contains(rItm));
        bool inBus(rItm.getRegisterBus().getBaseMask()[rItm.getRsrcNum()]);
        std::cout<<((isSelf&inBus)?"       ":
                    (isSelf)?      "*NoBus ":
                    (inBus)?       "*Miss* ": "*Both* ")
                 <<rsrcName<<" == "<<rItm
                 <<" Bus:"<<rItm.getRegisterBus().getName()
                 <<" Mask:"<<rItm.getRegisterBus().getBaseMask()
                 <<" Test:"<<tstRsrc
                 <<" S[]:"<<tItm.getSlotId()
                 <<"  "<<tItm.getInstrRelativeId()
                 <<std::endl;
    }
    std::cout << "==================" << std::endl;
}


////////////////////////////////////////////////////////////////////////////////
TEST(Info)
{
    static uint32_t loopNo = 0;
    loopNo ++;

    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();

    cout << endl;
    cout << "========================= Info =================================" << endl;
    cout << endl;
    cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
    cout << "Loaded  Sites = " << LoadedSites << endl;
    cout << "Loop          = " << loopNo << endl;
    cout << endl;

    if ((loopNo % 8) == 0)
    {
//        printf("//////////////////\n");
//        system("/u/talton/bin/EVtest.py -t=ena_logs");
    }
}

////////////////////////////////////////////////////////////////////////////////
TEST(TestEventsGen)
{
    DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("TrigPins", DIGITAL_DRV_STATE_LOW);

    ////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MyTestGroupSync", "MaskTiming", "MaskLevels", "Levels1", "MyPatternSetup", "MySyncTable");
    CHECK(setupObjects.Valid());

    ////////////////////////////////////////////////////////////////////////////
    StringS const burstName("PatBurstEvents");

    StringS const sync1("SyncRowPin1");
    StringS const sync2("SyncRowPin2");
    StringS const sync3("SyncRowPin3");
    StringS const sync4("SyncRowPat4");
    StringS const sync5("SyncRowPat5");
    StringS const sync6("SyncRowPat6");
    StringS const sync7("SyncRowPat7");
    StringS const sync8("SyncRowPat8");

    PinML const trigIn1("TrigIn1");
    PinML const trigIn2("TrigIn2");
    PinML const trigIn3("TrigIn3");
    PinML const trigIn4("TrigIn4");
    PinML const trigIn5("TrigIn5");
    PinML const trigIn6("TrigIn6");
    PinML const trigIn7("TrigIn7");
    PinML const trigIn8("TrigIn8");

    CHECK(PinML("TrigIn").Valid());

    std::cout<<"Got here starting DIGITAL.ConnectSyncRefs"<<std::endl;
    ////////////////////////////////////////////////////////////////////////////
    // Connect generators
    DIGITAL.ConnectSyncRefs(burstName);
    DIGITAL.ConnectSyncRefTrigger(sync1, "TrigOut1", DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);
    DIGITAL.ConnectSyncRefTrigger(sync2, "TrigOut2", DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);
    DIGITAL.ConnectSyncRefTrigger(sync3, "TrigOut3", DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);

    std::cout<<"Got here starting SYS.ConnectSyncRef"<<std::endl;
    ////////////////////////////////////////////////////////////////////////////
    // Connect actors
    SYS.ConnectSyncRef(trigIn1, sync1);
    SYS.ConnectSyncRef(trigIn2, sync2);
    SYS.ConnectSyncRef(trigIn3, sync3);
    SYS.ConnectSyncRef(trigIn4, sync4);
    SYS.ConnectSyncRef(trigIn5, sync5);
    SYS.ConnectSyncRef(trigIn6, sync6);
    SYS.ConnectSyncRef(trigIn7, sync7);
    SYS.ConnectSyncRef(trigIn8, sync8);

    std::cout<<"Got here starting SYS.ClearTrigger"<<std::endl;
    SYS.ClearTrigger("TrigIn");

    std::cout<<"Got here reading SYS.ReadTriggerState"<<std::endl;
    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));
    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), false)));
    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), false)));
    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn4.GetNumPins(), false)));
    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn5.GetNumPins(), false)));
    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn6.GetNumPins(), false)));
    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn7.GetNumPins(), false)));
    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn8.GetNumPins(), false)));

    Cosmos::LoopTimer ltSyncHist("EvFolder.syncHistory");
    Cosmos::LoopTimer ltReadTrig("SYS.ReadTriggerState");

    Core::TesterBusIf tbusIf;
    Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
    Core::HWContext &hwc(tInfo.getHWContext());
    Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());

    // uidIdxMap[EventMessage UID] == TrigIn1-8  index to allow simple matching of expected sequence.
    std::map<int, int> uidIdxMap;
    Core::TesterBus::ThreadInfo::ActiveEvents checkFolders;
    for(int i(0); i<activeEvents.size(); i++)
        if (activeEvents[i]->getName().find("MySyncTable") != std::string::npos) {
            checkFolders.push_back(activeEvents[i]);

			Core::EventFolder::MessageList const &msgs(activeEvents[i]->getMessages());
            for(int j(0); j<msgs.size(); ++j) {
                if (strlen(msgs[j]->getName().cString()) > 10) {
                    int id(msgs[j]->getName().cString()[10]-'0');
                    if ((id > 0) && (id < 9)) {
                        //std::cout<< "found event: "<<*msgs[j]<<std::endl;
                        uidIdxMap[msgs[j]->getUid()] = id;
                    }
                }
            }
        }
    CHECK(checkFolders.size() > 0);
    CHECK(uidIdxMap.size() == 8);

    std::cout<< "++++ EventSetup:"<<std::endl;
    tbusIf.displayEventConfig(std::cout);
    tbusIf.displayEvents(std::cout);
    std::cout<< "++++++++++++++++++++++"<<std::endl;

    std::cout<<"Got here starting dynamic testing"<<std::endl;
    int loopCount = isSim() ? 3 : 500;
    while(1) {
            
        if (!isSim()) {
            std::cout.setstate(std::ios_base::badbit);
            tbusIf.displayEvents(std::cout);
            std::cout.clear();
        }
        for(int i(0); i<activeEvents.size(); i++)
            const_cast<Core::EventFolder*>(activeEvents[i])->clearHistory(hwc);

        BreakPoint("BeforeTest", 0);

        UnsignedM counter;
        UnsignedM expectCycles = 1202;
        TMResultM result = DIGITAL.TestPattern(burstName, false, TM_NOTEST);

        if (!isSim()) {
            result = DIGITAL.WaitForPatternResult(TM_PASS);
        }

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
        CHECK_EQUAL(expectCycles, counter);

        // TIME.Wait(0.5);
        ltSyncHist.startTag();
        checkFolders[0]->syncronizeHistory(hwc);
        ltSyncHist.stopTag();
        bool failFlag = false;

        int trigFMask(0);
        bool trigExpT(true);
        ltReadTrig.startTag();
        if (trigExpT != SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), true))) trigFMask |= 0x01;
        ltReadTrig.stopTag();
        if (trigExpT != SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), true))) trigFMask |= 0x02;
        if (trigExpT != SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), true))) trigFMask |= 0x04;
        if (trigExpT != SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn4.GetNumPins(), true))) trigFMask |= 0x08;
        if (trigExpT != SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn5.GetNumPins(), true))) trigFMask |= 0x10;
        if (trigExpT != SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn6.GetNumPins(), true))) trigFMask |= 0x20;
        if (trigExpT != SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn7.GetNumPins(), true))) trigFMask |= 0x40;
        if (trigExpT != SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn8.GetNumPins(), true))) trigFMask |= 0x80;

        double firstE(1e80), lastE(0);
        std::string expectOrder("123456782134576823456781");
        std::string actualOrder;
        if (tbusIf.isSimMode()) {
            actualOrder = expectOrder;
            firstE = 0;
        }
        else {
            // TimeIndexTable will auto-sort the events based on time (as seen by the EVS FPGA).
            typedef std::map<Core::EventTimeMark, int> TimeIndexTable;
            TimeIndexTable timeTbl;
            for(int i(0); i<checkFolders.size(); i++)
                for(int j(0); j<checkFolders[i]->getNumMarks(); ++j) {
                    Core::EventTimeMark etime(checkFolders[i]->getMark(j));
                    if (uidIdxMap.find(etime.getEventUid()) != uidIdxMap.end()) {
                        timeTbl[etime] = uidIdxMap[etime.getEventUid()];
                        double t(etime.getTime());
                        if      (t < firstE) firstE = t;
                        else if (t > lastE)  lastE  = t;
                    }
                }
            // Then build a string of the recieved sequence and compare to the expected.
            for(TimeIndexTable::iterator itr(timeTbl.begin()); itr != timeTbl.end(); ++itr)
                actualOrder += (char) ('0'+itr->second);
        }
        bool expError = (actualOrder != expectOrder);
        if ((trigFMask != 0) || expError) {
            failFlag = true;
            std::cout<<" EVS Event Sequence capture"<<(expError?" error *****":"")
                     <<"\n  Expect="<<expectOrder
                     <<"\n  Actual="<<actualOrder
                     <<std::endl;
            if (trigFMask != 0)
                std::cout<<"  TriggerState read error detected on bits: 0x"<<std::hex<<trigFMask
                         <<" *****"<<std::dec<<std::endl;
            tbusIf.displayEvents(std::cout);
        }
        CHECK(!failFlag);

        BreakPoint("AfterTest", failFlag);

        std::cout<<" LOOP="<<loopCount<<" == "<<failFlag<<"  =="<<actualOrder<<" "<<(lastE-firstE)<<std::endl;
        if (--loopCount <= 0) break;
    }
    std::cout<<" Timing info:"
             <<"\n   "<<ltSyncHist
             <<"\n   "<<ltReadTrig
             <<std::endl;
    
    // disconnect
    SYS.DisconnectSyncRef(trigIn1);
    SYS.DisconnectSyncRef(trigIn2);
    SYS.DisconnectSyncRef(trigIn3);
    SYS.DisconnectSyncRef(trigIn4);
    SYS.DisconnectSyncRef(trigIn5);
    SYS.DisconnectSyncRef(trigIn6);
    SYS.DisconnectSyncRef(trigIn7);
    SYS.DisconnectSyncRef(trigIn8);

    DIGITAL.DisconnectSyncRefs();
}


