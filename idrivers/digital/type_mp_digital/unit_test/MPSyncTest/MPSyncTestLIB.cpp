// Copyright (C) LTX-Credence Corporation 2015
//               ALL RIGHTS RESERVED

#include <Unison.h>
#include <config/phx_mp1/MP1Globals.h> // for UTL_PHX_HWTYPE_MP1
#include <dev/UTLDigitalSupport.h>
#include <testerbus/manager/TesterBusIf.h>
#include <testerbus/manager/ThreadInfo.h>
#include <testerbus/eventbus/EventFolder.h>
#include "testerbus/resource/SegmentRsrcIter.h"
#include <XDB/Phoenix/derived/registers/PHX_MP1.h>

#include <unit_test/LtxUtso.h>
#include <memory> // for shared_ptr
#include <stdarg.h>

//----------------------------------------------------------------------------
class TestMsg 
{
public:
    TestMsg(const char* msg) : _msg(msg) {
        std::cout << "-----------------------------" << std::endl;
        std::cout << "Entering TEST(" << _msg << ")" << std::endl;
    }

    ~TestMsg() {
        std::cout << "Exiting  TEST(" << _msg << ")" << std::endl;
    }
private:
    const char* _msg;
};

//----------------------------------------------------------------------------
bool IsDebug() {
    static bool debug = !!::getenv("MP_SYNC_DEBUG");
    return debug;
}

//----------------------------------------------------------------------------
bool IsSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
}

//----------------------------------------------------------------------------
bool IsEUT()
{
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
}

//----------------------------------------------------------------------------
void DisplayEvents(const char *msg)
{
    if(IsDebug()) {
        std::cout << "-- displayEvents " << msg << std::endl;
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }
}

//----------------------------------------------------------------------------
class KillCout
{
public:
    KillCout() { std::cout.setstate(std::ios_base::badbit); }
    ~KillCout() { std::cout.clear(); }
};

//----------------------------------------------------------------------------
void ClearEvents()
{
    KillCout kc;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
}

//----------------------------------------------------------------------------
void Breakpoint (const char* BPName, StringS const BurstName)
{
    if (RunTime.BreakpointActive(BPName)) { 
        StringS UserStr = "At Breakpoint: "; 
        UserStr += BPName; 
        UserStr += " for Burst ";
        UserStr += BurstName; 
        RunTime.Breakpoint(BPName, UserStr); 
    }
}

//----------------------------------------------------------------------------
bool GetBoolVariable(const char* name)
{
    BoolM result(false);
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_BOOL)
        {
            result = expr.GetBoolValue();
        }
    }
    return result == true;
}

//------------------------------------------------------------------------------
int GetIntVariable(const char* name)
{
    IntM result = 0;
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid()) {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_INT) {
            result = expr.GetIntValue();
        }
    }
    return result[ActiveSites.Begin().GetValue()];
}

//----------------------------------------------------------------------------
utl_HWAttr& getHwAttr()
{
    static utl_HWAttr hwAttr;
    if (hwAttr.GetNumHWTypes() == 0)
    {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        hwAttr.Add(PM->GetHardwareType(LTXC::UTL_PHX_HWTYPE_MP1));
        hwAttr.DisableInvalidPins();
    }
    return hwAttr;
}

//----------------------------------------------------------------------------
void DumpRegisters()
{
    std::set<LTXC::Core::RegisterBus*> buses;

    PinML allPins("PinGroupSyncSrc");
    utl_IPinML iPins = UTL_GetInternalPinML(allPins);
    iPins.SetFilter(getHwAttr());

    for (LTXC::Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
        buses.insert(segItr->currRegisterBus());

    uint32_t val;
    for (auto it = buses.begin(); it != buses.end(); ++it) {
        auto bus = *it;
        int baseRscr = bus->getBaseRsrc();
        uint32_t seg = bus->getUid();
        LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(*bus);

        val = reg.read(LTXC::PHX_MP1::SEG1::PAT::TRIG_FLG_EN);
        printf("PHX_MP1::SEG1::PAT::TRIG_FLG_EN 0x%08X (segment id %d)\n", val, seg);

        val = reg.read(LTXC::PHX_MP1::SEG1::CPIN::EVMAP);
        printf("PHX_MP1::SEG1::CPIN::EVMAP      0x%08X (segment id %d)\n", val, seg);
    }
    std::cout << std::endl;
}

//----------------------------------------------------------------------------
class SyncTest
{
public:
    SyncTest(StringS const burstName, double period, bool enabled) : 
        _BurstName(burstName), _Period(period), _Enabled(enabled), _ExpTrigCount(0), _ActTrigCount(0) {}
    ~SyncTest() {}

    StringS const GetBurstName() const { return _BurstName; }
    bool IsEnabled() const { return _Enabled; }
    int GetExpTrigCount() const { return _ExpTrigCount; }
    int GetActTrigCount() const { return _ActTrigCount; }

    void AddTrig(StringS const syncRow, int first, ...);
    bool HasTrig(StringS const syncRow) const;
    bool HasTrig(StringS const syncRow, double atTime);
    bool IsTrigCountCorrect();
    void Init();

    void Display() const;

private:
    // disallow copies
    SyncTest(const SyncTest&);
    SyncTest &operator=(const SyncTest&);
 
    StringS const _BurstName;
    double _Period;
    bool _Enabled;
    int _ExpTrigCount;
    int _ActTrigCount;

    typedef std::map<StringS const, std::set<int> > TrigMap;
    TrigMap _TrigMap;
};

//------------------------------------------------------------------------------
void SyncTest::AddTrig(StringS const syncRow, int first, ...)
{
    va_list vl;
    int count = first;
    va_start(vl,first);

    while(count > 0) {
        _TrigMap[syncRow].insert(count);
        count = va_arg(vl,int);
        ++_ExpTrigCount;
    }
    va_end(vl);
}

//------------------------------------------------------------------------------
bool SyncTest::HasTrig(StringS const syncRow) const
{
    auto itr = _TrigMap.find(syncRow);
    return itr != _TrigMap.end();
}

//------------------------------------------------------------------------------
bool SyncTest::HasTrig(StringS const syncRow, double atTime)
{
    ++_ActTrigCount;
    static double tol(_Period*5); // arbitrary tolerance
    auto itrMap = _TrigMap.find(syncRow);
    if(itrMap != _TrigMap.end()) {
        for(auto itrSet = itrMap->second.begin(); itrSet != itrMap->second.end(); ++itrSet) {
            int vec(*itrSet);
            double time = (vec-1)*_Period;
            if(((time-tol) < atTime) && (atTime < (time+tol)))
                return true;
        }
    }
    return false;
}

//------------------------------------------------------------------------------
bool SyncTest::IsTrigCountCorrect()
{
    return (_ActTrigCount == _ExpTrigCount);
}

//------------------------------------------------------------------------------
void SyncTest::Init()
{
    _ActTrigCount = 0;
}

//------------------------------------------------------------------------------
void SyncTest::Display() const
{
    std::cout.precision(3);

    std::cout << "********************" << std::endl;
    std::cout << "SyncTest::BurstName " << _BurstName 
              << ", Period " << std::scientific << _Period
              << ", Enabled " << (_Enabled ? "true" : "false")
              << ", Expected trigger count " << _ExpTrigCount
              << std::endl;

    if(_TrigMap.size() == 0)
        std::cout << "SyncTest::_TrigMap = <empty>" << std::endl;
    else { 
        for(auto itrMap = _TrigMap.begin(); itrMap != _TrigMap.end(); ++itrMap) {
            std::cout << "SyncTest::_TrigMap[" << itrMap->first << "] = { ";
            for(auto itrSet = itrMap->second.begin(); itrSet != itrMap->second.end(); ++itrSet) {
                int vec(*itrSet);
                double time = (vec-1)*_Period;
                std::cout << std::scientific << *itrSet << " (" << time << ") ";

            }
            std::cout << "}" << std::endl;
        }
    }
    std::cout << std::endl;
}

typedef std::vector<std::shared_ptr<SyncTest> > SyncTests;

//------------------------------------------------------------------------------
void PrintErrorInfo(SyncTest &st, LTXC::Core::TesterBusIf &tbusIf)
{
    st.Display();
    std::cout << "******************" <<std::endl;
    std::cout << "displayEventConfig" <<std::endl;
    tbusIf.displayEventConfig(std::cout);
    std::cout << "******************" <<std::endl;
    std::cout << "displayEvents" <<std::endl;
    tbusIf.displayEvents(std::cout);
    std::cout << "******************" <<std::endl;
    DumpRegisters();
}

//------------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

//------------------------------------------------------------------------------
TEST(MPTestSync)
{
    TestMsg tm("MPTestSync");
    setenv("UTL_EVENT_CAPTURE_ENABLE", "390", 1);
    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSyncMP1ToSysTrig", "MaskTiming", "MaskLevels", "Levels0", "PatternSetupMP1ToSysTrig", "SyncTableMP1ToSysTrig");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const sync1("SyncRow1");
    StringS const sync2("SyncRow2");
    StringS const sync3("SyncRow3");
    StringS const sync4("SyncRow4");
    StringS const sync5("SyncRow5");
    StringS const sync6("SyncRow6");
    StringS const sync7("SyncRow7");
    StringS const sync8("SyncRow8");

    PinML const trigIn1("PinSysTrigIn1");
    PinML const trigIn2("PinSysTrigIn2");
    PinML const trigIn3("PinSysTrigIn3");
    PinML const trigIn4("PinSysTrigIn4");
    PinML const trigIn5("PinSysTrigIn5");
    PinML const trigIn6("PinSysTrigIn6");
    PinML const trigIn7("PinSysTrigIn7");
    PinML const trigIn8("PinSysTrigIn8");

    PinML const allTrigIn("PinGroupSysTrigIn");

    BoolM1D simTBoolM1D(trigIn1.GetNumPins(), true);
    BoolM1D simFBoolM1D(trigIn1.GetNumPins(), false);

    UnsignedM const ExpectedCycleCount(8*810);

    double period(8*1.875e-9); // FIXME get this from the pattern setup

    // Variables
    UnsignedM CycleCount;

    // Get the bit field operator variable for enabled tests.
    uint32_t enabled = GetIntVariable("ENABLED_TESTS");

    // Get the bool operator variable for a forced failure.
    bool forceFail = GetBoolVariable("FORCE_FAIL");

    // Create the vector of sync tests with expected results.
    // These need to match PatternSync.uno
    SyncTests syncTests;

    std::shared_ptr<SyncTest> syncTest_00 { new SyncTest("PatternBurst_00", period, (enabled & 0x1)) }; // no triggers
    syncTests.push_back(syncTest_00);

    std::shared_ptr<SyncTest> syncTest_01 { new SyncTest("PatternBurst_01", period, (enabled & 0x2)) };
    syncTest_01->AddTrig(sync1, 1, 102, 0);
    syncTest_01->AddTrig(sync2, 1, 0);
    syncTest_01->AddTrig(sync3, 1, 0);
    syncTest_01->AddTrig(sync4, 1, 0);
    syncTest_01->AddTrig(sync5, 1, 0);
    syncTest_01->AddTrig(sync6, 1, 0);
    syncTest_01->AddTrig(sync7, 1, 0);
    syncTest_01->AddTrig(sync8, 1, 0);
    syncTests.push_back(syncTest_01);

    std::shared_ptr<SyncTest> syncTest_02 { new SyncTest("PatternBurst_02", period, (enabled & 0x4)) };
    syncTest_02->AddTrig(sync1, 1, 0);
    syncTest_02->AddTrig(sync2, 1, 203, 0);
    syncTest_02->AddTrig(sync3, 1, 0);
    syncTest_02->AddTrig(sync4, 1, 0);
    syncTest_02->AddTrig(sync5, 1, 0);
    syncTest_02->AddTrig(sync6, 1, 0);
    syncTest_02->AddTrig(sync7, 1, 0);
    syncTest_02->AddTrig(sync8, 1, 0);
    syncTests.push_back(syncTest_02);

    std::shared_ptr<SyncTest> syncTest_03 { new SyncTest("PatternBurst_03", period, (enabled & 0x8)) };
    syncTest_03->AddTrig(sync1, 1, 0);
    syncTest_03->AddTrig(sync2, 1, 0);
    syncTest_03->AddTrig(sync3, 1, 304, 0);
    syncTest_03->AddTrig(sync4, 1, 0);
    syncTest_03->AddTrig(sync5, 1, 0);
    syncTest_03->AddTrig(sync6, 1, 0);
    syncTest_03->AddTrig(sync7, 1, 0);
    syncTest_03->AddTrig(sync8, 1, 0);
    syncTests.push_back(syncTest_03);

    std::shared_ptr<SyncTest> syncTest_04 { new SyncTest("PatternBurst_04", period, (enabled & 0x10)) };
    syncTest_04->AddTrig(sync1, 1, 0);
    syncTest_04->AddTrig(sync2, 1, 0);
    syncTest_04->AddTrig(sync3, 1, 0);
    syncTest_04->AddTrig(sync4, 1, 405, 0);
    syncTest_04->AddTrig(sync5, 1, 0);
    syncTest_04->AddTrig(sync6, 1, 0);
    syncTest_04->AddTrig(sync7, 1, 0);
    syncTest_04->AddTrig(sync8, 1, 0);
    syncTests.push_back(syncTest_04);

    std::shared_ptr<SyncTest> syncTest_05 { new SyncTest("PatternBurst_05", period, (enabled & 0x20)) };
    syncTest_05->AddTrig(sync1, 1, 0);
    syncTest_05->AddTrig(sync2, 1, 0);
    syncTest_05->AddTrig(sync3, 1, 0);
    syncTest_05->AddTrig(sync4, 1, 0);

    if(forceFail) 
        syncTest_05->AddTrig(sync5, 1, 999, 0); // Change expected time
    else
        syncTest_05->AddTrig(sync5, 1, 506, 0);

    syncTest_05->AddTrig(sync6, 1, 0);
    syncTest_05->AddTrig(sync7, 1, 0);
    syncTest_05->AddTrig(sync8, 1, 0);
    syncTests.push_back(syncTest_05);

    std::shared_ptr<SyncTest> syncTest_06 { new SyncTest("PatternBurst_06", period, (enabled & 0x40)) };
    syncTest_06->AddTrig(sync1, 1, 0);
    syncTest_06->AddTrig(sync2, 1, 0);
    syncTest_06->AddTrig(sync3, 1, 0);
    syncTest_06->AddTrig(sync4, 1, 0);

    if(forceFail) 
        syncTest_06->AddTrig(sync4, 999, 0); // Add unexpected trigger

    syncTest_06->AddTrig(sync5, 1, 0);
    syncTest_06->AddTrig(sync6, 1, 607, 0);
    syncTest_06->AddTrig(sync7, 1, 0);
    syncTest_06->AddTrig(sync8, 1, 0);
    syncTests.push_back(syncTest_06);

    std::shared_ptr<SyncTest> syncTest_07 { new SyncTest("PatternBurst_07", period, (enabled & 0x80)) };
    syncTest_07->AddTrig(sync1, 1, 0);
    syncTest_07->AddTrig(sync2, 1, 0);
    syncTest_07->AddTrig(sync3, 1, 0);
    syncTest_07->AddTrig(sync4, 1, 0);
    syncTest_07->AddTrig(sync5, 1, 0);
    syncTest_07->AddTrig(sync6, 1, 0);
    syncTest_07->AddTrig(sync7, 1, 708, 0);
    syncTest_07->AddTrig(sync8, 1, 0);
    syncTests.push_back(syncTest_07);

    std::shared_ptr<SyncTest> syncTest_08 { new SyncTest("PatternBurst_08", period, (enabled & 0x100)) };
    syncTest_08->AddTrig(sync1, 1, 0);
    syncTest_08->AddTrig(sync2, 1, 0);
    syncTest_08->AddTrig(sync3, 1, 0);
    syncTest_08->AddTrig(sync4, 1, 0);
    syncTest_08->AddTrig(sync5, 1, 0);
    syncTest_08->AddTrig(sync6, 1, 0);
    syncTest_08->AddTrig(sync7, 1, 0);
    syncTest_08->AddTrig(sync8, 1, 809, 0);
    syncTests.push_back(syncTest_08);

    std::shared_ptr<SyncTest> syncTest_09 { new SyncTest("PatternBurst_09", period, (enabled & 0x200)) };
    syncTest_09->AddTrig(sync1, 1, 102, 0);
    syncTest_09->AddTrig(sync2, 1, 203, 0);
    syncTest_09->AddTrig(sync3, 1, 304, 0);
    syncTest_09->AddTrig(sync4, 1, 405, 0);
    syncTest_09->AddTrig(sync5, 1, 506, 0);
    syncTest_09->AddTrig(sync6, 1, 607, 0);
    syncTest_09->AddTrig(sync7, 1, 708, 0);
    syncTest_09->AddTrig(sync8, 1, 809, 0);
    syncTests.push_back(syncTest_09);

    std::shared_ptr<SyncTest> syncTest_10 { new SyncTest("PatternBurst_10", period, (enabled & 0x400)) };
    syncTest_10->AddTrig(sync1, 1, 102, 0);
    syncTest_10->AddTrig(sync2, 1, 102, 0);
    syncTest_10->AddTrig(sync3, 1, 102, 0);
    syncTest_10->AddTrig(sync4, 1, 102, 809, 0);
    syncTest_10->AddTrig(sync5, 1, 102, 809, 0);
    syncTest_10->AddTrig(sync6, 1, 809, 0);
    syncTest_10->AddTrig(sync7, 1, 809, 0);
    syncTest_10->AddTrig(sync8, 1, 809, 0);
    syncTests.push_back(syncTest_10);

    std::shared_ptr<SyncTest> syncTest_11 { new SyncTest("PatternBurst_11", period, (enabled & 0x800)) };
    syncTest_11->AddTrig(sync1, 1, 809, 0);
    syncTest_11->AddTrig(sync2, 1, 809, 0);
    syncTest_11->AddTrig(sync3, 1, 809, 0);
    syncTest_11->AddTrig(sync4, 1, 0);
    syncTest_11->AddTrig(sync5, 1, 0);
    syncTest_11->AddTrig(sync6, 1, 102, 0);
    syncTest_11->AddTrig(sync7, 1, 102, 0);
    syncTest_11->AddTrig(sync8, 1, 102, 0);
    syncTests.push_back(syncTest_11);

    std::shared_ptr<SyncTest> syncTest_12 { new SyncTest("PatternBurst_12", period, (enabled & 0x1000)) };
    syncTest_12->AddTrig(sync1, 1, 102, 203, 304, 405, 506, 607, 708, 0);
    syncTest_12->AddTrig(sync2, 1,      203, 304, 405, 506, 607, 0);
    syncTest_12->AddTrig(sync3, 1,           304, 405, 506, 0);
    syncTest_12->AddTrig(sync4, 1,                405, 0);
    syncTest_12->AddTrig(sync5, 1,                405, 0);
    syncTest_12->AddTrig(sync6, 1,           304, 405, 506, 0);
    syncTest_12->AddTrig(sync7, 1,      203, 304, 405, 506, 607, 0);
    syncTest_12->AddTrig(sync8, 1, 102, 203, 304, 405, 506, 607, 708, 0);
    syncTests.push_back(syncTest_12);

    std::shared_ptr<SyncTest> syncTest_13 { new SyncTest("PatternBurst_13", period, (enabled & 0x2000)) };
    syncTest_13->AddTrig(sync1, 1, 102, 203, 304, 405, 506, 607, 708, 0);
    syncTest_13->AddTrig(sync2, 1, 102, 203, 304, 405, 506, 607, 708, 0);
    syncTest_13->AddTrig(sync3, 1, 102, 203, 304, 405, 506, 607, 708, 0);
    syncTest_13->AddTrig(sync4, 1, 102, 203, 304, 405, 506, 607, 708, 0);
    syncTest_13->AddTrig(sync5, 1, 102, 203, 304, 405, 506, 607, 708, 0);
    syncTest_13->AddTrig(sync6, 1, 102, 203, 304, 405, 506, 607, 708, 0);
    syncTest_13->AddTrig(sync7, 1, 102, 203, 304, 405, 506, 607, 708, 0);
    syncTest_13->AddTrig(sync8, 1, 102, 203, 304, 405, 506, 607, 708, 0);
    syncTests.push_back(syncTest_13);

    // Run them again in reverse order
    syncTests.push_back(syncTest_13);
    syncTests.push_back(syncTest_12);
    syncTests.push_back(syncTest_11);
    syncTests.push_back(syncTest_10);
    syncTests.push_back(syncTest_09);
    syncTests.push_back(syncTest_08);
    syncTests.push_back(syncTest_07);
    syncTests.push_back(syncTest_06);
    syncTests.push_back(syncTest_05);
    syncTests.push_back(syncTest_04);
    syncTests.push_back(syncTest_03);
    syncTests.push_back(syncTest_02);
    syncTests.push_back(syncTest_01);
    syncTests.push_back(syncTest_00);

    // Execute the tests
    for(auto itr = syncTests.begin(); itr != syncTests.end(); ++itr) {

        auto st(*itr);
        StringS const BurstName(st->GetBurstName());
        if(!st->IsEnabled()) {
            std::cout << "Bypassing test for " << BurstName << std::endl;
            continue;
        }
        
        ClearEvents();
        st->Init();

        // Get the bool operator variable to enable debug for a failure.
        bool enableDebugOnFail = GetBoolVariable("ENABLE_DEBUG_ON_FAIL");

        // Connect src triggers
        DIGITAL.ConnectSyncRefs(BurstName);    
        DIGITAL.ConnectSyncRefs(BurstName); // A second connect for same burst should be silently ignored.

        // Connect dest triggers
        SYS.ConnectSyncRef(trigIn1, sync1);
        SYS.ConnectSyncRef(trigIn2, sync2);
        SYS.ConnectSyncRef(trigIn3, sync3);
        SYS.ConnectSyncRef(trigIn4, sync4);
        SYS.ConnectSyncRef(trigIn5, sync5);
        SYS.ConnectSyncRef(trigIn6, sync6);
        SYS.ConnectSyncRef(trigIn7, sync7);
        SYS.ConnectSyncRef(trigIn8, sync8);

        SYS.ClearTrigger(allTrigIn);

        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn1, simFBoolM1D));
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn2, simFBoolM1D));
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn3, simFBoolM1D));
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn4, simFBoolM1D));
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn5, simFBoolM1D));
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn6, simFBoolM1D));
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn7, simFBoolM1D));
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn8, simFBoolM1D));

        // Connect
        DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);

        DisplayEvents("Before DIGITAL.TestPattern");
        Breakpoint("BeforeBurst", BurstName);

        TMResultM resultsM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                        resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);

        DisplayEvents("After DIGITAL.TestPattern");
        Breakpoint("AfterBurst", BurstName);

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
        CHECK_EQUAL(ExpectedCycleCount, CycleCount);

        // This returns true if there are 1 or more triggers.
        CHECK_EQUAL(st->HasTrig(sync1), SYS.ReadTriggerState(trigIn1, (st->HasTrig(sync1) ? simTBoolM1D : simFBoolM1D)));
        CHECK_EQUAL(st->HasTrig(sync2), SYS.ReadTriggerState(trigIn2, (st->HasTrig(sync2) ? simTBoolM1D : simFBoolM1D)));
        CHECK_EQUAL(st->HasTrig(sync3), SYS.ReadTriggerState(trigIn3, (st->HasTrig(sync3) ? simTBoolM1D : simFBoolM1D)));
        CHECK_EQUAL(st->HasTrig(sync4), SYS.ReadTriggerState(trigIn4, (st->HasTrig(sync4) ? simTBoolM1D : simFBoolM1D)));
        CHECK_EQUAL(st->HasTrig(sync5), SYS.ReadTriggerState(trigIn5, (st->HasTrig(sync5) ? simTBoolM1D : simFBoolM1D)));
        CHECK_EQUAL(st->HasTrig(sync6), SYS.ReadTriggerState(trigIn6, (st->HasTrig(sync6) ? simTBoolM1D : simFBoolM1D)));
        CHECK_EQUAL(st->HasTrig(sync7), SYS.ReadTriggerState(trigIn7, (st->HasTrig(sync7) ? simTBoolM1D : simFBoolM1D)));
        CHECK_EQUAL(st->HasTrig(sync8), SYS.ReadTriggerState(trigIn8, (st->HasTrig(sync8) ? simTBoolM1D : simFBoolM1D)));

        // Get the trigger events
        LTXC::Core::TesterBusIf tbusIf;
        LTXC::Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
        LTXC::Core::HWContext &hwc(tInfo.getHWContext());
        LTXC::Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());

        // Get the ActiveEvents for this sync table.
        std::map<int, StringS> uidSyncMap;
        LTXC::Core::TesterBus::ThreadInfo::ActiveEvents checkFolders;
        for(int i(0); i<activeEvents.size(); i++) {
            if (activeEvents[i]->getName().find("SyncTableMP1ToSysTrig") != std::string::npos) {
                checkFolders.push_back(activeEvents[i]);
                LTXC::Core::EventFolder::MessageList const &msgs(activeEvents[i]->getMessages());
                for(int j(0); j<msgs.size(); ++j) {
                    // std::cout << " evt[" << i << "] msg[" << j << "] = " << msgs[j]->getName() << ", uid = " << msgs[j]->getUid() << std::endl;
                    uidSyncMap[msgs[j]->getUid()] = msgs[j]->getName();
                }
            }
        }
        CHECK_EQUAL(1, checkFolders.size());
        CHECK_EQUAL(8, uidSyncMap.size());

        // Get the absolute time of each event.
        typedef std::map<StringS const, std::vector<double> > EvtTimesMap;
        EvtTimesMap evtAbsTimesMap;

        if (!IsSim()) {
            int expTrigCount(st->GetExpTrigCount());
            for(int attempt=1; attempt<=10; ++attempt) {
                evtAbsTimesMap.clear();
                int actTrigCount(0);
                for(int i(0); i<checkFolders.size(); ++i) {
                    for(int j(0); j<checkFolders[i]->getNumMarks(); ++j) {
                        LTXC::Core::EventTimeMark etime(checkFolders[i]->getMark(j));
                        auto itr = uidSyncMap.find(etime.getEventUid());
                        if(itr == uidSyncMap.end()) {
                            CHECK(false); // should not happen
                            continue;
                        }
                        StringS const sync(itr->second);
                        evtAbsTimesMap[sync].push_back(etime.getTime());
                        ++actTrigCount;
                    }
                }
                if(actTrigCount >= expTrigCount) // We got what we expected or too many.
                    break;

                // I found that for ~1% of the executions that the EventTimeMarks needed more time.
                std::cout<<"- attempt "<<attempt<<", expTrigCount "<< expTrigCount<<" != actTrigCount "<<actTrigCount<<", waiting for 0.5 seconds"<<std::endl;
                TIME.Wait(0.5);
            }
        }

        // All patterns with triggers have triggers on vector 1.
        // Treat that event as occurring at time zero and find the relative times of the remaining triggers.
        EvtTimesMap evtRelTimesMap;
        for(auto itrMap = evtAbsTimesMap.begin(); itrMap != evtAbsTimesMap.end(); ++itrMap) {
            auto sync = itrMap->first;
            auto vec = itrMap->second;
            double prev(0.0);
            if(vec.size() > 0) prev = vec[0];
            for(auto itrVec = vec.begin(); itrVec != vec.end(); ++itrVec) {
                double time = (*itrVec);
                evtRelTimesMap[sync].push_back(time - prev);
            }
        }

        // Check that the triggers were expected and occurred at the correct time
        bool hasFailed(false);
        for(auto itrMap = evtRelTimesMap.begin(); itrMap != evtRelTimesMap.end(); ++itrMap) {
            auto sync = itrMap->first;
            auto vec = itrMap->second;
            for(auto itrVec = vec.begin(); itrVec != vec.end(); ++itrVec) {
                auto time = (*itrVec);
                bool hasTrig(st->HasTrig(sync, time));
                CHECK(hasTrig);
                if(!hasTrig) {
                    std::cout.precision(3);
                    std::cout << "SyncTest::HasTrig(" << sync 
                              << std::scientific 
                              << ", " << time 
                              << ") was not expected for burst " << BurstName
                              << std::endl;
                    if(enableDebugOnFail && !hasFailed) {
                        hasFailed = true; // only dump on first failure
                        PrintErrorInfo(*st, tbusIf);
                    }
                }
            }
        }

        if(IsDebug()) {
            st->Display();
            tbusIf.displayEventConfig(std::cout);
            DumpRegisters();
        }

        // Check that the number of expected triggers is correct.
        bool trigCountCorrect(IsSim() ? true : st->IsTrigCountCorrect());
        CHECK(trigCountCorrect);
        if(!trigCountCorrect) {
            std::cout << "BurstName " << BurstName 
                      << " expected " << st->GetExpTrigCount() 
                      << " triggers but got " << st->GetActTrigCount() << "." 
                      << std::endl;
            if(enableDebugOnFail && !hasFailed) {
                hasFailed = true; // only dump on first failure
                PrintErrorInfo(*st, tbusIf);
            }
        }

        Breakpoint("AfterTest", BurstName);

        // DIGITAL.GetSyncRefs
        StringS1D BurstSyncRefs = DIGITAL.GetSyncRefs (BurstName);
        CHECK(BurstSyncRefs.GetSize() == 8);
        CHECK_EQUAL(BurstSyncRefs[0], "SyncRow1");
        CHECK_EQUAL(BurstSyncRefs[1], "SyncRow2");
        CHECK_EQUAL(BurstSyncRefs[2], "SyncRow3");
        CHECK_EQUAL(BurstSyncRefs[3], "SyncRow4");
        CHECK_EQUAL(BurstSyncRefs[4], "SyncRow5");
        CHECK_EQUAL(BurstSyncRefs[5], "SyncRow6");
        CHECK_EQUAL(BurstSyncRefs[6], "SyncRow7");
        CHECK_EQUAL(BurstSyncRefs[7], "SyncRow8");

        // DIGITAL.GetSyncRefPinInfo is not supported but no fault will be set.
        DigitalSyncRefInfoStruct syncInfo;

        syncInfo = DIGITAL.GetSyncRefPinInfo(sync1);
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo(sync2);
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo(sync3);
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo(sync4);
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo(sync5);
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo(sync6);
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo(sync7);
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo(sync8);
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        // disconnect
        SYS.DisconnectSyncRef(trigIn1);
        SYS.DisconnectSyncRef(trigIn2);
        SYS.DisconnectSyncRef(trigIn3);
        SYS.DisconnectSyncRef(trigIn4);
        SYS.DisconnectSyncRef(trigIn5);
        SYS.DisconnectSyncRef(trigIn6);
        SYS.DisconnectSyncRef(trigIn7);
        SYS.DisconnectSyncRef(trigIn8);

        // Disconnect SyncRefs
        DIGITAL.DisconnectSyncRefs();
        DIGITAL.DisconnectSyncRefs(); // A second disconnect request should be silently ignored.
    }

    DisplayEvents("Test exit");
    unsetenv("UTL_EVENT_CAPTURE_ENABLE");
}

//------------------------------------------------------------------------------
TEST(MPTestSyncNegConnect)
{
    TestMsg tm("MPTestSyncNegConnect");

    if(!IsEUT())
        return;

    UnitTestSetupObjects setupObjects("TestGroupSyncMP1ToSysTrig", "MaskTiming", "MaskLevels", "Levels0", "PatternSetupMP1ToSysTrig", "SyncTableMP1ToSysTrig");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName1("PatternBurst_01");
    StringS const BurstName2("PatternBurst_02");

    // Connect SyncRefs with burst
    DIGITAL.ConnectSyncRefs(BurstName1);

    // Connect SyncRefs with a different burst without a disconnect. expect error.
    DIGITAL.ConnectSyncRefs(BurstName2);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Connect SyncRefs with burst
    DIGITAL.ConnectSyncRefs(BurstName1);

    // Execute pattern with connected burst. expect pass
    DIGITAL.TestPattern(BurstName1, false, TM_PASS);

    // Use incorrect burst. expect error for each statement
    DIGITAL.TestPattern(BurstName2, false, TM_FAIL);
    DIGITAL.StartPattern(BurstName2);
    DIGITAL.ExecutePattern(BurstName2);
    DIGITAL.CaptureFailCycles("PinGroupSyncSrc", BurstName2, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);
    DIGITAL.CaptureAllCycles ("PinGroupSyncSrc", BurstName2, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Should be OK after disconnect
    DIGITAL.TestPattern(BurstName2, false, TM_PASS);
    DIGITAL.StartPattern(BurstName2);
    DIGITAL.ExecutePattern(BurstName2);
    DIGITAL.CaptureFailCycles("PinGroupSyncSrc", BurstName2, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);
    DIGITAL.CaptureAllCycles ("PinGroupSyncSrc", BurstName2, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);
}

//------------------------------------------------------------------------------
TEST(MPTestSyncIllegalCalls)
{
    TestMsg tm("MPTestSyncIllegalCalls");

    if(!IsEUT())
        return;

    // Validity checked by SysSyncReference.
    {  UnitTestSetupObjects setupObjects("SyncTableIllegalGlobalFlag"); CHECK(setupObjects.Valid() == false); }
    {  UnitTestSetupObjects setupObjects("SyncTableIllegalGroupID");    CHECK(setupObjects.Valid() == false); }
    {  UnitTestSetupObjects setupObjects("SyncTableMissingDestPin");    CHECK(setupObjects.Valid() == false); }
    {  UnitTestSetupObjects setupObjects("SyncTableMissingSrcPin");     CHECK(setupObjects.Valid() == false); }
    {  UnitTestSetupObjects setupObjects("SyncTableTooManySrcPins");    CHECK(setupObjects.Valid() == false); }

    // Validity not checked by SysSyncReference.
    UnitTestSetupObjects setupObjects("SyncTableIllegalSrcPin");
    CHECK(setupObjects.Valid());

    // Expect "Attempt made to perform unsupported ConnectSyncRefTrigger ..."
    DIGITAL.ConnectSyncRefTrigger("SyncRowIllegalSrcPin", "PinMp0", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
}
