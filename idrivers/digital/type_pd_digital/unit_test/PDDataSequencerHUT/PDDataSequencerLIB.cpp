#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <Unison.h>
#include <unit_test/LtxUtso.h>
#include <dev/UTLDataSeqManager.h> // for UTL_DataSeqManager::getInstance().display();
#include <testerbus/manager/TesterBusIf.h> // for displayEvents
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include <UTLErrorHandlerSA.hxx>
utl_HWAttr &GetPDDigitalFilter();

//----------------------------------------------------------------------------
namespace {

    const IntS maxFails(10);
    const BoolS enableDlog(true);
    const double seqRecordTimeout(0.5);
    const double seqStartTimeout(2.0);
    enum CmdType { CPUFLAG, F1FLAG, F2FLAG, F3FLAG };
    //--------------------------------------------------------------------------
    // Global Test Variables with OperatorVariables
    //--------------------------------------------------------------------------
    bool isOnTester(true);
    bool doSeqDump(false);
    bool doSeqDumpOnFail(false);
    bool doPatDumpOnFail(false);
    bool doSimTraceCapture(false);
    int numSeqRpts(3);
    int numNonSeqRpts(3);
    static bool DBDone(false);

    // setenv PD3x_HUT_MULTI_SLOT_TEST 1
    bool isMultiSlotTest() {
        static bool multiSlotTest = !!::getenv("PD3x_HUT_MULTI_SLOT_TEST");
        return multiSlotTest;
    }

    //----------------------------------------------------------------------------
    bool GetBoolVariable(const char* name)
    {
        BoolM result(false);
        OpVar OpVar = OpVar::Find(name);
        if (OpVar.Valid()) {
            result = OpVar.GetContent().GetBoolValue();
        }
        return result[ActiveSites.Begin().GetValue()];
    }

    //------------------------------------------------------------------------------
    int GetIntVariable(const char* name)
    {
        IntM result = 0;
        OpVar OpVar = OpVar::Find(name);
        if (OpVar.Valid()) {
            result = OpVar.GetContent().GetIntValue();
        }
        return result[ActiveSites.Begin().GetValue()];
    }

    //--------------------------------------------------------------------------
    class TestMsg 
    {
    private:
        const std::string _test;
        bool _skip;

    public:
        TestMsg(const std::string &test) : _test(test), _skip(false) {
            std::ostringstream opVarStr;
            opVarStr << "Enable" << _test;
            _skip = !GetBoolVariable(opVarStr.str().c_str());

            std::cout << "-----------------------------" << std::endl;
            std::cout << ((_skip || !DBDone) ? "Skipping" : "Entering") << " TEST(" << _test << ")" << std::endl;
        }
        ~TestMsg() {
            if(_skip) {
                std::cout << std::endl;
                std::cout << std::endl;
            }
            else {
                std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
                std::cout << "-----------------------------" << std::endl;
            }
        }

        bool Skip() { 
            return (_skip || !DBDone); 
        }
    };

    //--------------------------------------------------------------------------
    std::string TestName(const std::string& prettyFunction)
    {
        size_t colons = prettyFunction.find("::");
        if (colons == std::string::npos)
            return "::";
        size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
        size_t end = colons - begin;
        return prettyFunction.substr(begin, end);
    }

    //--------------------------------------------------------------------------
    void BreakPointBeforeTest(const std::string &testName, StringS msg)
    {
        if (RunTime.BreakpointActive("BeforeTest")) {
            StringS eventStr = "BeforeTest";
            StringS commentStr = StringS(testName.c_str()) + StringS(" ") + msg + StringS(" - BreakPointBeforeTest");
            RunTime.Breakpoint(eventStr, commentStr);
        }
    }

    //--------------------------------------------------------------------------
    void BreakPointAfterTest(const std::string &testName, StringS msg, bool failed=false)
    {
        if ((RunTime.BreakpointActive("OnFail") && failed) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            StringS commentStr = StringS(testName.c_str()) + StringS(" ") + msg + StringS(" - BreakPointAfterTest");
            RunTime.Breakpoint(eventStr, commentStr);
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

    //--------------------------------------------------------------------------
    // void DisplayEvents(const char *msg)
    // {
    //     std::cout << "-- displayEvents " << msg << std::endl;
    //     LTXC::Core::TesterBusIf().displayEvents(std::cout);
    // }

    //--------------------------------------------------------------------------  
    static void DumpPatternInfo(const DigitalPatternInfoStruct& patternInfo)
    {
        cout << "    PatternInfo:" << endl;
        cout << "        BurstName     = " << patternInfo.BurstName << endl;
        cout << "        PatternBurst  = " << patternInfo.Burst.GetName() << endl;
        cout << "        PatternSetup  = " << patternInfo.Setup.GetName() << endl;
        cout << "        CollectMode   = " << patternInfo.Mode << endl;
        cout << "        Result        = " << patternInfo.Result << endl;
        cout << "        NumRecords    = " << patternInfo.NumRecords << endl;
        cout << "        Count         = " << patternInfo.Count << endl;
        cout << "        PatternObject = " << patternInfo.PatternObject << endl;
        cout << "        VecOffset     = " << patternInfo.VecOffset << endl;
        cout << "        SourceFile    = " << patternInfo.SourceFile << endl;
        cout << "        SourceLine    = " << patternInfo.SourceLine << endl;
        cout << "        ScanRegister  = " << patternInfo.ScanRegister << endl;
        cout << "        ScanBit       = " << patternInfo.ScanBit << endl;
        cout << "        DomainName    = " << patternInfo.DomainName << endl;
        cout << "        DataRatio     = " << patternInfo.DataRatio << endl;
        cout << "        MTDCount      = " << patternInfo.MTDCount << endl;
        cout << "        MTDVecOffset  = " << patternInfo.MTDVecOffset << endl;
        cout << "        MTDSourceLine = " << patternInfo.MTDSourceLine << endl;
    }

    //--------------------------------------------------------------------------
    static void DumpPatternPinInfo(const DigitalPatternPinStruct& pinInfo)
    {
        cout << "    PatternPinInfo:" << endl;

        int nPins = pinInfo.Pins.GetNumPins();
        cout << "      Pins =";
        for (int i = 0; i < nPins; i++)
            cout << " " << pinInfo.Pins[i].GetName();
        cout << endl;

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "      Site " << *siteItr << ":" << endl;
            int numRecs = pinInfo.NumRecords[*siteItr];
            cout << "        NumRecords = " << numRecs << endl;
            for (int rec = 0; rec < numRecs; rec++) {
                cout << "        Record " << rec << ":" << endl;
                cout << "          FailingPinsCount = " << pinInfo.FailingPinsCount[*siteItr][rec] << endl;

                cout << "          PinStatus =   ";
                for (int i = 0; i < nPins; i++)
                    cout << pinInfo.PinStatus[*siteItr][rec][i];
                cout << endl;

                cout << "          DatalogChar = " << pinInfo.DatalogChar[*siteItr][rec] << endl;
            }
        }

        int numHdrs = pinInfo.HeaderPins.GetSize();
        for (int i = 0; i < numHdrs; i++) {
            PinML headerPins = pinInfo.HeaderPins[i];
            cout << "HeaderPins[" << i << "]:";
            nPins = headerPins.GetNumPins();
            for (int j = 0; j < nPins; j++)
                cout << " " << headerPins[j].GetName();
            cout << endl;
        }
    }

    //--------------------------------------------------------------------------
    // Base Class for Set<cmd> testing with and without using a data sequencer
    class DigCmd
    {
    protected :
        DigCmd() {}
    public:
        virtual ~DigCmd() {}

        virtual void Set() = 0;
        BoolM _cpuFlagVal, _f1FlagVal, _f2FlagVal, _f3FlagVal;
        CmdType _cmdType;
    };

    //--------------------------------------------------------------------------
    //  DIGITAL.SetFlag(DIGITAL_FLAG_CPU)
    class SetCpuFlag : public DigCmd
    {
    public:
        SetCpuFlag(BoolM flagVal) { _cmdType = CPUFLAG; _cpuFlagVal = flagVal; }
        void Set()  { if(isOnTester) DIGITAL.SetFlag(DIGITAL_FLAG_CPU, _cpuFlagVal); } // SetFlag does not work in sim
    };

    //--------------------------------------------------------------------------
    //  DIGITAL.SetFlag(DIGITAL_FLAG_F1)
    class SetF1Flag : public DigCmd
    {
    public:
        SetF1Flag(BoolM flagVal) { _cmdType = F1FLAG; _f1FlagVal = flagVal; }
        void Set()  { if(isOnTester) DIGITAL.SetFlag(DIGITAL_FLAG_F1, _f1FlagVal); } // SetFlag does not work in sim
    };

    //--------------------------------------------------------------------------
    //  DIGITAL.SetFlag(DIGITAL_FLAG_F2)
    class SetF2Flag : public DigCmd
    {
    public:
        SetF2Flag(BoolM flagVal) { _cmdType = F2FLAG; _f2FlagVal = flagVal; }
        void Set()  { if(isOnTester) DIGITAL.SetFlag(DIGITAL_FLAG_F2, _f2FlagVal); } // SetFlag does not work in sim
    };

    //--------------------------------------------------------------------------
    //  DIGITAL.SetFlag(DIGITAL_FLAG_F3)
    class SetF3Flag : public DigCmd
    {
    public:
        SetF3Flag(BoolM flagVal) { _cmdType = F3FLAG; _f3FlagVal = flagVal; }
        void Set()  { if(isOnTester) DIGITAL.SetFlag(DIGITAL_FLAG_F3, _f3FlagVal); } // SetFlag does not work in sim
    };

    //--------------------------------------------------------------------------
    typedef std::vector<DigCmd*> DigCmds; // use pointers for polymorphism

    //--------------------------------------------------------------------------
    //  Manager of commands
    class DigCmdMgr
    {
    private:
        // Name of this object
        StringS _name;

        // List of DIGITAL.Set commands that are supported in a data sequencer
        DigCmds _digCmds;

        // Number of each command in _digCmds
        int _numCpuFlags, _numF1Flags, _numF2Flags, _numF3Flags;

        // Last value of each command in _digCmds. The last one is the one that would be read back from a Read/Get
        BoolM _lastCpuFlagVal, _lastF1FlagVal, _lastF2FlagVal, _lastF3FlagVal;

        // Default initial values.
        const BoolS _defaultCpuFlagVal, _defaultF1FlagVal, _defaultF2FlagVal, _defaultF3FlagVal;

        // Initial value to be set before calling Set or RunSeq.
        // Can be modified via SetInit<cmd>()
        BoolM _initCpuFlagVal, _initF1FlagVal, _initF2FlagVal, _initF3FlagVal;

    public:
        //----------------------------------------------------------------------
        DigCmdMgr(StringS name, DigCmds digCmds) : 
            _name(name), 
            _digCmds(digCmds), 
            _numCpuFlags(0), 
            _numF1Flags(0), 
            _numF2Flags(0), 
            _numF3Flags(0),
            _defaultCpuFlagVal(false),
            _defaultF1FlagVal(false),
            _defaultF2FlagVal(false),
            _defaultF3FlagVal(false),
            _initCpuFlagVal(_defaultCpuFlagVal), 
            _initF1FlagVal(_defaultF1FlagVal), 
            _initF2FlagVal(_defaultF2FlagVal), 
            _initF3FlagVal(_defaultF3FlagVal)
        {
            for(auto itr(_digCmds.begin()), etr(_digCmds.end()); itr != etr; ++itr) {
                DigCmd *digCmd(*itr);
                switch(digCmd->_cmdType) {
                case CPUFLAG:
                    _numCpuFlags++;
                    _lastCpuFlagVal = digCmd->_cpuFlagVal;
                    break;
                case F1FLAG:
                    _numF1Flags++;
                    _lastF1FlagVal = digCmd->_f1FlagVal;
                    break;
                case F2FLAG:
                    _numF2Flags++;
                    _lastF2FlagVal = digCmd->_f2FlagVal;
                    break;
                case F3FLAG:
                    _numF3Flags++;
                    _lastF3FlagVal = digCmd->_f3FlagVal;
                    break;
                }
            }                    
        }

        //----------------------------------------------------------------------
        ~DigCmdMgr()
        {
            for(auto itr(_digCmds.begin()), etr(_digCmds.end()); itr != etr; ++itr)
                delete *itr;
        }

        //----------------------------------------------------------------------
        void SetInitF1FlagVal(BoolM initVal)
        {
            _initF1FlagVal = initVal;
        }

        //----------------------------------------------------------------------
        void SetInitF2FlagVal(BoolM initVal)
        {
            _initF2FlagVal = initVal;
        }

        //----------------------------------------------------------------------
        void SetInitF3FlagVal(BoolM initVal)
        {
            _initF3FlagVal = initVal;
        }

        //----------------------------------------------------------------------
        void SetInitVals(const std::string& testName)
        {
            try {
                if(_numCpuFlags) DIGITAL.SetFlag(DIGITAL_FLAG_CPU, _initCpuFlagVal); 
                if(_numF1Flags)  DIGITAL.SetFlag(DIGITAL_FLAG_F1,  _initF1FlagVal);
                if(_numF2Flags)  DIGITAL.SetFlag(DIGITAL_FLAG_F2,  _initF2FlagVal);
                if(_numF3Flags)  DIGITAL.SetFlag(DIGITAL_FLAG_F3,  _initF3FlagVal);
            }
            catch(...) {
                BreakPointAfterTest(testName, StringS("Catch inside DigCmdMgr::SetInitVals() for " + _name ), false);
            }
        }

        //----------------------------------------------------------------------
        bool Set(const std::string& testName)
        {
            // Only used when not using a data sequencer
            bool passed(true);
            try {
                SetInitVals(testName);
                BreakPointBeforeTest(testName, StringS("After DigCmdMgr::SetInitVals() inside Set() for " + _name + StringS(" ") + StringS(testName.c_str())));
                for(auto itr(_digCmds.begin()), etr(_digCmds.end()); itr != etr; ++itr)
                    (*itr)->Set();
                BreakPointAfterTest(testName, StringS("After DigCmdMgr::Set() for " + _name  + StringS(" ") + StringS(testName.c_str())), false);
            }
            catch(...) {
                BreakPointAfterTest(testName, StringS("Catch inside DigCmdMgr::Set() for " + _name  + StringS(" ") + StringS(testName.c_str())), false);
                return false;
            }
            return passed;        
        }

        //----------------------------------------------------------------------
        bool RecSeq(const std::string& testName)
        {
            bool passed(true);
            try {
                SitesContext sitesContext(LOADED_SITES_TYPE);

                SEQ.SetTimeout(seqRecordTimeout);
                SEQ.BeginRecording(StringS(testName.c_str()));
                for(auto itr(_digCmds.begin()), etr(_digCmds.end()); itr != etr; ++itr)
                    (*itr)->Set();
                SEQ.EndRecording();
                if(doSeqDump)
                    UTL_DataSeqManager::getInstance().display();
                BreakPointAfterTest(testName, StringS("After DigCmdMgr::RecSeq() for " + _name  + StringS(" ") + StringS(testName.c_str())), false);
            }
            catch(...) {
                BreakPointAfterTest(testName, StringS("Catch inside DigCmdMgr::RecSeq() for " + _name + StringS(" ") + StringS(testName.c_str())), false);
                return false;
            }
            return passed;
        }

        //----------------------------------------------------------------------
        bool RunSeq(const std::string& testName)
        {
            IMPORT_UT_CONTEXT();

            bool passed(true);
            try {
                SetInitVals(testName);
                BreakPointBeforeTest(testName, StringS("After DigCmdMgr::SetInitVals() inside DigCmdMgr::RunSeq() for " + _name + StringS(" ") + StringS(testName.c_str())));
                SEQ.SetTimeout(seqStartTimeout);
                SEQ.Start(StringS(testName.c_str()));
                BoolS seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                if(seqTimedOut) {
                    if(doSeqDumpOnFail) UTL_DataSeqManager::getInstance().display();
                    BreakPointAfterTest(testName, StringS("After SEQ.Wait() timed out for " + _name + StringS(" ") + StringS(testName.c_str())), seqTimedOut);
                    SEQ.Stop();
                    passed = false;
                }
                BreakPointAfterTest(testName, StringS("After DigCmdMgr::RunSeq() for " + _name + StringS(" ") + StringS(testName.c_str())), false);
            }
            catch(...) {
                BreakPointAfterTest(testName, StringS("Catch inside DigCmdMgr::RunSeq() for " + _name + StringS(" ") + StringS(testName.c_str())), false);
                return false;
            }
            return passed;
        }

        //----------------------------------------------------------------------
        bool Read(const std::string& testName)
        {
            // Used for both data sequencer and when not using a data sequencer.
            IMPORT_UT_CONTEXT();

            bool passed(true);
            try {
                if(_numCpuFlags) {
                    BoolM actFlagVal;
                    DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, actFlagVal, _lastCpuFlagVal);
                    if(!isOnTester) actFlagVal = _lastCpuFlagVal;
                    CHECK_EQUAL(_lastCpuFlagVal, actFlagVal);
                    if(_lastCpuFlagVal != actFlagVal)
                        passed = false;
                }
                if(_numF1Flags) {
                    BoolM actFlagVal;
                    DIGITAL.ReadFlag(DIGITAL_FLAG_F1, actFlagVal, _lastF1FlagVal);
                    if(!isOnTester) actFlagVal = _lastF1FlagVal;
                    CHECK_EQUAL(_lastF1FlagVal, actFlagVal);
                    if(_lastF1FlagVal != actFlagVal)
                        passed = false;
                }
                if(_numF2Flags) {
                    BoolM actFlagVal;
                    DIGITAL.ReadFlag(DIGITAL_FLAG_F2, actFlagVal, _lastF2FlagVal);
                    if(!isOnTester) actFlagVal = _lastF2FlagVal;
                    CHECK_EQUAL(_lastF2FlagVal, actFlagVal);
                    if(_lastF2FlagVal != actFlagVal)
                        passed = false;
                }
                if(_numF3Flags) {
                    BoolM actFlagVal;
                    DIGITAL.ReadFlag(DIGITAL_FLAG_F3, actFlagVal, _lastF3FlagVal);
                    if(!isOnTester) actFlagVal = _lastF3FlagVal;
                    CHECK_EQUAL(_lastF3FlagVal, actFlagVal);
                    if(_lastF3FlagVal != actFlagVal)
                        passed = false;
                }
            }
            catch(...) {
                BreakPointAfterTest(testName, StringS("Catch inside DigCmdMgr::Read() for " + _name + StringS(" ") + StringS(testName.c_str())), false);
                return false;
            }
            BreakPointAfterTest(testName, StringS("After DigCmdMgr::Read() for " + _name + StringS(" ") + StringS(testName.c_str())), !passed);
            return passed;
        }
       
     };
};

void EnableLookbackFails()
{
    LTXC::Core::Register &reg = LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister();
    PinML AllPins("AllPins");                              
    
    utl_IPinML iPins = UTL_GetInternalPinML(AllPins);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetPDDigitalFilter());
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
    int numPins = iPins.GetNumPins();
    for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
        for (int pindex = 0; pindex < numPins; pindex++) {
            const utl_PinSRec pinRec = iPins.GetFilteredPinRec(*si, pindex);
            int tchannel = pinRec.GetBoardChannel();
            const LTXC::Core::ResourceItem &rsrc(pinRec.GetTesterBusResourceItem());
            reg.setResource(rsrc);
            
            reg.write(LTXC::PHX_PD3x::SEG1::PD3::PSR_MODE_STB, 0x2);  // normal mode 
            
            if ((tchannel % 2) == 0) {
                // make even channels drive - disable the loopback mode, mask stobe
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB, 0x47);  // even channel drive - disable lookback mode, mask strobe
            }
            else {
                // odd channels compare - enable loopback
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB, 0x64);  // odd channel compare - enable lookback mode 
            }
            
        }
    }
    
}

TEST(AdapterBoardSetup)
{
    cout << endl << endl << "Start of TEST(AdapterBoardSetup)" << endl;

    StringS AdapterObjectName = "";
    int numOfPd3xBoards(0);
    BoardInfoStruct slotInfo;
    BoolS isSoltValid(false);
    int numImas(SYS.GetNumberOfIMAModules());    
    IntS imaMod(SYS.GetIMAModuleNumber());
    int slot((imaMod == 0) ? 1 : 33);
    int numOfBoards(20 + slot);
    for ( ; slot < numOfBoards; ++slot){
        slotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, isSoltValid);
        if ((isSoltValid) && ((strcmp(slotInfo.PartName, "PHX_PD3x") == 0)))
            ++numOfPd3xBoards;
    }
    if (numOfPd3xBoards == 0) {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "No PD3x board in the tester" << endl;
        DBDone = false;
        CHECK(DBDone == true);
        cout << "End of TEST(AdapterBoardSetup)" << endl;
        return;
    }

    if (!isMultiSlotTest()) { // single PD3x slot used for the SQA testing
        AdapterObjectName = (numImas > 1) ? "PD3x_8Sites_AdapterBoard_Mima" : "PD3x_4Sites_AdapterBoard";
    } else { // multiple PD3x slots used for integration testing
        switch (numOfPd3xBoards) {
        case 1:
            AdapterObjectName = "PD3x_4Sites_AdapterBoard";
            break;
        case 2:
            AdapterObjectName = "PD3x_8Sites_AdapterBoard";
            break;
        case 3:
            AdapterObjectName = "PD3x_12Sites_AdapterBoard";
            break;
        case 4:
        default:
            AdapterObjectName = "PD3x_16Sites_AdapterBoard";
            break;
        }
    }

    Adapterboard AdapterObject = Adapterboard::Find(AdapterObjectName);
    if (AdapterObject.Valid()) {
       BaseSymbol *symb = TR_FindSymbol((const char *)AdapterObjectName);
       if (symb != NULL) {
           EV_CURTP -> SetActiveLoadboard(symb);
           std::cout << "Setting Adapterboard to " << AdapterObjectName << std::endl;
           DBDone = true;
       }
    }
    else {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "The Adapter Board Object name \"" << AdapterObjectName << "\" is not valid or does not exist!!!" << endl;
        DBDone = false;
    }

    CHECK(DBDone == true);
    cout << "End of TEST(AdapterBoardSetup)" << endl;    
}
//----------------------------------------------------------------------------
TEST(InitGlobals)
{
    if(!DBDone) {
        cout << endl << endl << "Skipping InitGlobals" << endl;
        return;
    }
    isOnTester = evc_RunTime::ConnectedToTester();

    doSeqDump         = GetBoolVariable("EnableSeqDump");
    doSeqDumpOnFail   = GetBoolVariable("EnableSeqDumpOnFail");
    doPatDumpOnFail   = GetBoolVariable("EnablePatDumpOnFail");
    doSimTraceCapture = GetBoolVariable("EnableSimTraceCapture");

    numNonSeqRpts     = GetIntVariable("NumNonSeqRpts");
    numSeqRpts        = GetIntVariable("NumSeqRpts");
}
    
//----------------------------------------------------------------------------
TEST(SimpleHwmsOffBurstTest)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupHwmsOff", "ACMask", "Levels1", "PatternSetupHwmsOff");
    CHECK(setupObjects.Valid());
    EnableLookbackFails();

    //---------------------------------------------------
    TMResultM resultM;
    PinML AllPins("AllPins");                               
    
    
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);
    
    StringS ActiveBurst = "PatHwmsOff.ST_Func";
    resultM = DIGITAL.TestPattern (ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    UnsignedM ExpectedCycleCount = 44;
    UnsignedM ActualCycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    BreakPointAfterTest(testName, StringS("TestPattern(\"PatHwmsOff.ST_Func\")"), (resultM != TM_PASS));

    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
}
//----------------------------------------------------------------------------
TEST(SimpleFlagTests)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupHwmsOff", "ACMask", "Levels1", "PatternSetupHwmsOff");
    CHECK(setupObjects.Valid());
    EnableLookbackFails();
    PinML AllPins("AllPins");                               
    
    
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    
    if(doSimTraceCapture) {
        LTXC::Core::TesterBusIf().enableLog();
    }
 
    ClearEvents();
    SEQ.DeleteAll(); // delete all existing data sequences

    DigCmds digCmds = { new SetF1Flag(true), new SetF2Flag(true), new SetF3Flag(true)};
    DigCmdMgr digCmdMgr(testName.c_str(), digCmds);

    //----------------------------------
    // SetFlag must be called within the scope of an active PatternSetup object. 
    // The pattern must be running to set the flags. 
    // Pattern start causes all flags to be cleared.
    //----------------------------------

    //----------------------------------
    std::cout << "  Run without using data sequencer, read the results, repeat." << std::endl;
    for(int i(0); i<numNonSeqRpts; ++i) {
        std::cout << "    Executing test " << i+1 << " of " << numNonSeqRpts << std::endl;
        DIGITAL.StartPattern ("PatHwmsOff.ST_InfiniteLoop");
        CHECK(true == digCmdMgr.Set(testName));
        CHECK(true == digCmdMgr.Read(testName));
        DIGITAL.AbortPattern();
    }

    //----------------------------------
    std::cout << "  Record a data sequence, run it, read the results, delete it, repeat." << std::endl;
    for(int i(0); i<numSeqRpts; ++i) {
        std::ostringstream seqName; seqName << testName << i;
        std::cout << "    Executing test " << i+1 << " of " << numSeqRpts << ". seqName: " << seqName.str() << std::endl;
        CHECK(true == digCmdMgr.RecSeq(seqName.str()));
        DIGITAL.StartPattern ("PatHwmsOff.ST_InfiniteLoop");
        CHECK(true == digCmdMgr.RunSeq(seqName.str()));
        CHECK(true == digCmdMgr.Read(seqName.str()));
        SEQ.DeleteAll();
        DIGITAL.AbortPattern();
    }

    //----------------------------------
    std::cout << "  Record a data sequence, run it, read the results, do NOT delete it, repeat." << std::endl;
    for(int i(0); i<numSeqRpts; ++i) {
        std::ostringstream seqName; seqName << testName << i;
        std::cout << "    Executing test " << i+1 << " of " << numSeqRpts << ". seqName: " << seqName.str() << std::endl;
        CHECK(true == digCmdMgr.RecSeq(seqName.str()));
        DIGITAL.StartPattern ("PatHwmsOff.ST_InfiniteLoop");
        CHECK(true == digCmdMgr.RunSeq(seqName.str()));
        CHECK(true == digCmdMgr.Read(seqName.str()));
        DIGITAL.AbortPattern();
    }

    //----------------------------------
    std::cout << "  Run previously recorded sequence, read the results, do NOT delete it, repeat." << std::endl;
    for(int i(0); i<numSeqRpts; ++i) {
        std::ostringstream seqName; seqName << testName << i;
        std::cout << "    Executing test " << i+1 << " of " << numSeqRpts << ". seqName: " << seqName.str() << std::endl;
        DIGITAL.StartPattern ("PatHwmsOff.ST_InfiniteLoop");
        CHECK(true == digCmdMgr.RunSeq(seqName.str()));
        CHECK(true == digCmdMgr.Read(seqName.str()));
        DIGITAL.AbortPattern();
    }

    //----------------------------------
    std::cout << "  Run again without using data sequencer, read the results, repeat." << std::endl;
    for(int i(0); i<numNonSeqRpts; ++i) {
        std::cout << "    Executing test " << i+1 << " of " << numNonSeqRpts << std::endl;
        DIGITAL.StartPattern ("PatHwmsOff.ST_InfiniteLoop");
        CHECK(true == digCmdMgr.Set(testName));
        CHECK(true == digCmdMgr.Read(testName));
        DIGITAL.AbortPattern();
    }
    
    if(doSimTraceCapture)
    { 
        LTXC::Core::TesterBusIf().disableLog();
    }
    
    if(doSeqDump)
        UTL_DataSeqManager::getInstance().display();

    SEQ.DeleteAll(); // delete all existing data sequences
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
}


TEST(HwmsOffFlagTestsLoadedSites)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupHwmsOff", "ACMask", "Levels1", "PatternSetupHwmsOff");
    CHECK(setupObjects.Valid());
    EnableLookbackFails();
    PinML AllPins("AllPins");                               
    //---------------------------------------------------
    BoolM flagTimeoutStatusM;
    BoolM flagValueM;
    BoolS seqTimedOut;
    DigitalPatternStatusM patternStatusM;
    StringS seqNameS;
    StringS testMsgS;
    TMResultM resultM;

    SEQ.DeleteAll(); // delete all existing data sequences
    SEQ.SetTimeout(0.5);
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);

    //---------------------------------------------------
    std::cout << "  Record data sequences for later use with LOADED_SITES_TYPE" << std::endl;
    {
        SitesContext sitesContext(LOADED_SITES_TYPE);

        SEQ.BeginRecording ("ClearCpuFlag");
        {
            // Add extras to make data sequence size unique
            // clear CPU flag
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        }
        SEQ.EndRecording ();
    
        SEQ.BeginRecording ("ClearF1Flag");
        {
            // Add extras to make data sequence size unique
            DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        }
        SEQ.EndRecording ();

        SEQ.BeginRecording ("ClearF2Flag");
        {
            DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        }
        SEQ.EndRecording ();

        SEQ.BeginRecording ("ClearF3Flag");
        {
            DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        }
        SEQ.EndRecording ();
    }

    SEQ.SetTimeout(2.0);

    int numExecs(numNonSeqRpts+numSeqRpts);
    for(int i(0); i<numExecs; ++i) {

        //---------------------------------------------------
        ClearEvents();
        bool useDataSeq(i>numNonSeqRpts-1 && isOnTester);
        std::cout << "  Executing test " << i+1 << " of " << numExecs << ". Using Data Sequencer = " << (useDataSeq ? "true" : "false") << std::endl;

        //---------------------------------------------------
        std::cout << "    - Start pattern burst \"PatHwmsOff.ST_Flags\"" << std::endl;
        DIGITAL.StartPattern ("PatHwmsOff.ST_Flags", 
                              DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);

        //---------------------------------------------------
        std::cout << "    - Verify that pattern is running in CPU loop" << std::endl;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK_EQUAL(TM_NOTEST, resultM);

        DIGITAL.ReadPatternStatus(patternStatusM, DIGITAL_PATTERN_RUNNING);
        CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, patternStatusM);

        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValueM, true);
        CHECK_EQUAL(true, flagValueM);

        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagValueM, false);
        CHECK_EQUAL(false, flagValueM );

        BreakPointAfterTest(testName, StringS("Pattern is running in CPU loop"), (resultM != TM_NOTEST));

        //---------------------------------------------------
        std::cout << "    - Set pattern to run in F1 loop" << std::endl;
        if(useDataSeq) {
            seqNameS = "ClearCpuFlag";
            SEQ.Start (seqNameS);
            BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
            seqTimedOut = SEQ.Wait();
            CHECK(!seqTimedOut);
            BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
            SEQ.Stop();
        }
        else {
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        }

        flagTimeoutStatusM = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        CHECK_EQUAL(false, flagTimeoutStatusM);

        DIGITAL.ReadPatternStatus(patternStatusM, DIGITAL_PATTERN_RUNNING);
        CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, patternStatusM);

        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValueM, false);
        CHECK_EQUAL(false, flagValueM );

        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flagValueM, false);
        CHECK_EQUAL(false, flagValueM );

        BreakPointAfterTest(testName, StringS("Pattern is running in F1 loop"), (flagTimeoutStatusM != false));

        //---------------------------------------------------
        std::cout << "    - Set pattern to run in F2 loop" << std::endl;
        if(useDataSeq) {
            seqNameS = "ClearF1Flag";
            SEQ.Start (seqNameS);
            BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
            seqTimedOut = SEQ.Wait();
            CHECK(!seqTimedOut);
            BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
            SEQ.Stop();
        }
        else {
            DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        }

        flagTimeoutStatusM = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        CHECK_EQUAL(false, flagTimeoutStatusM);

        DIGITAL.ReadPatternStatus(patternStatusM, DIGITAL_PATTERN_RUNNING);
        CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, patternStatusM);

        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValueM, false);
        CHECK_EQUAL(false, flagValueM );

        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagValueM, false);
        CHECK_EQUAL(false, flagValueM );

        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flagValueM, false);
        CHECK_EQUAL(false, flagValueM );

        BreakPointAfterTest(testName, StringS("Pattern is running in F2 loop"), (flagTimeoutStatusM != false));

        //---------------------------------------------------
        std::cout << "    - Set pattern to run in F3 loop" << std::endl;
        if(useDataSeq) {
            seqNameS = "ClearF2Flag";
            SEQ.Start (seqNameS);
            BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"), seqTimedOut);
            seqTimedOut = SEQ.Wait();
            CHECK(!seqTimedOut);
            BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
            SEQ.Stop();
        }
        else {
            DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        }

        flagTimeoutStatusM = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        CHECK_EQUAL(false, flagTimeoutStatusM);

        DIGITAL.ReadPatternStatus(patternStatusM, DIGITAL_PATTERN_RUNNING);
        CHECK(patternStatusM == DIGITAL_PATTERN_RUNNING);

        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValueM, false);
        CHECK_EQUAL(false, flagValueM );

        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagValueM, false);
        CHECK_EQUAL(false, flagValueM );

        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flagValueM, false);
        CHECK_EQUAL(false, flagValueM );

        BreakPointAfterTest(testName, StringS("Pattern is running in F3 loop"), (flagTimeoutStatusM != false));

        //---------------------------------------------------
        std::cout << "    - Set pattern to exit F3 loop, pattern is idle, and had no fails" << std::endl;
        if(useDataSeq) {
            seqNameS = "ClearF3Flag";
            SEQ.Start (seqNameS);
            BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
            seqTimedOut = SEQ.Wait();
            CHECK(!seqTimedOut);
            BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
            SEQ.Stop();
        }
        else {
            DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        }
        
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK_EQUAL(TM_PASS, resultM);
        if(resultM != TM_PASS) {
            if(doPatDumpOnFail) {
                DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
                DumpPatternInfo(patternInfo);
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
                DumpPatternPinInfo(patternPinInfo);
            }
        }

        BreakPointAfterTest(testName, StringS("Pattern is idle"), (resultM != TM_PASS));

        DIGITAL.AbortPattern(); // just in case
    }
}


//----------------------------------------------------------------------------
TEST(HwmsOffFlagTestsPerSite)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupHwmsOff", "ACMask", "Levels1", "PatternSetupHwmsOff");
    CHECK(setupObjects.Valid());
    EnableLookbackFails();

    //---------------------------------------------------
    BoolM flagTimeoutStatusM;
    BoolM flagValCpuM, flagValF1M, flagValF2M, flagValF3M;
    BoolM flagValueM;
    BoolM simFlagValCpuValM, simFlagValF1ValM, simFlagValF2ValM, simFlagValF3ValM;
    BoolS seqTimedOut;
    DigitalPatternStatusM patternStatusM, simPatternStatusValM;
    Sites savedActiveSites = ActiveSites;
    Sites sites0, sites1, sites2;
    StringS seqNameS;
    StringS testMsgS;
    TMResultM resultM;
    PinML AllPins("AllPins");

    SEQ.DeleteAll(); // delete all existing data sequences
    SEQ.SetTimeout(2.0);
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);

    //---------------------------------------------------
    // Build up sites into 3 buckets
    int site_counter = 0;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr, ++site_counter) {
        SITE curSite = *siteItr;
        switch (site_counter % 3) {
        case 0:
            sites0 += curSite;
            break;
        case 1:
            sites1 += curSite;
            break;
        case 2:
            sites2 += curSite;
            break;
        }
    }
    std::vector<Sites> sitesVec = { sites0, sites1, sites2 };

    //---------------------------------------------------
    std::cout << "  Record data sequences for later use per site" << std::endl;

    StringS1D seqNames_ClearCpuFlag(3);
    StringS1D seqNames_ClearF1Flag(3);
    StringS1D seqNames_ClearF2Flag(3);
    StringS1D seqNames_ClearF3Flag(3);

    for(UnsignedS bucket(0); bucket<3; ++bucket) {
        Sites bucketSites = sitesVec[bucket];
        if (bucketSites.GetNumSites() == 0) continue;

        std::cout << "  Begin recording for site bucket " <<  bucket << ", bucketSites = " << bucketSites << std::endl;
        RunTime.SetActiveSites(bucketSites);

        seqNameS = "ClearCpuFlag" + bucket;
        seqNames_ClearCpuFlag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // clear CPU flag
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        }
        SEQ.EndRecording ();

        seqNameS = "ClearF1Flag" + bucket;
        seqNames_ClearF1Flag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // clear F1 flag
            DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        }
        SEQ.EndRecording ();

        seqNameS = "ClearF2Flag" + bucket;
        seqNames_ClearF2Flag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // clear F2 flag
            DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        }
        SEQ.EndRecording ();

        seqNameS = "ClearF3Flag" + bucket;
        seqNames_ClearF3Flag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // clear F3 flag
            DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        }
        SEQ.EndRecording ();
    }

    int numExecs(numNonSeqRpts+numSeqRpts);
    //---------------------------------------------------
    for(int i(0); i<numExecs; ++i) {

        RunTime.SetActiveSites(savedActiveSites);

        //---------------------------------------------------
        bool useDataSeq(i>numNonSeqRpts-1);
        std::cout << "  Executing test " << i+1 << " of " << numExecs << ". Using Data Sequencer = " << (useDataSeq ? "true" : "false") << std::endl;

        //---------------------------------------------------
        for(int bucket(0); bucket<3; ++bucket) {

            Sites bucketSites = sitesVec[bucket];
            if (bucketSites.GetNumSites() == 0) continue;

            RunTime.SetActiveSites(savedActiveSites);
            //---------------------------------------------------
            // Expected value / status
            simFlagValCpuValM = true;
            simFlagValF1ValM = false;
            simFlagValF2ValM = false;
            simFlagValF3ValM = false;
            simPatternStatusValM = DIGITAL_PATTERN_RUNNING;

            RunTime.SetActiveSites(bucketSites);
            //---------------------------------------------------
            std::cout << "  Begin tests for site bucket " <<  bucket << ", bucketSites = " << bucketSites << std::endl;

            //---------------------------------------------------
            testMsgS = "    - Initialize to normal state with loaded sites\n";
            std::cout << testMsgS;
            {
                SitesContext sitesContext(LOADED_SITES_TYPE);
                
                DIGITAL.AbortPattern();
            }
            BreakPointBeforeTest(testName, testMsgS);

            //---------------------------------------------------
            std::cout << "    - Start pattern burst \"PatHwmsOff.ST_Flags\"" << std::endl;
            DIGITAL.StartPattern ("PatHwmsOff.ST_Flags", 
                                  DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);

            //---------------------------------------------------
            testMsgS = "    - Verify that pattern is running in CPU loop for all sites\n";
            std::cout << testMsgS;

            resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
            CHECK_EQUAL(TM_NOTEST, resultM);

            DIGITAL.ReadPatternStatus(patternStatusM, DIGITAL_PATTERN_RUNNING);
            CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, patternStatusM);

            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValCpuM, true);
            CHECK_EQUAL(true, flagValCpuM);

            DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagValF1M, false);
            CHECK_EQUAL(false, flagValF1M );

            DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flagValF2M, false);
            CHECK_EQUAL(false, flagValF2M );

            DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flagValF3M, false);
            CHECK_EQUAL(false, flagValF3M );

            BreakPointAfterTest(testName, testMsgS);

            //---------------------------------------------------
            testMsgS = "    - Advance to run in F1 loop\n";
            std::cout << testMsgS;

            if(useDataSeq) {
                seqNameS = seqNames_ClearCpuFlag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            // Expected value / status of bucket sites
            {
                SitesContext sitesContext(LOADED_SITES_TYPE);

                // with HWMS off all sites should advance in the pattern regardless of site.
                simFlagValCpuValM = false;
                simFlagValF1ValM  = true;
            }

            // Test across sites
            RunTime.SetActiveSites(savedActiveSites);

            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValCpuM, simFlagValCpuValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1,  flagValF1M,  simFlagValF1ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2,  flagValF2M,  simFlagValF2ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3,  flagValF3M,  simFlagValF3ValM);
            DIGITAL.ReadPatternStatus(patternStatusM, simPatternStatusValM);

            CHECK_EQUAL(simFlagValCpuValM,  flagValCpuM);
            CHECK_EQUAL(simFlagValF1ValM,   flagValF1M); //Mahesh revisit
            CHECK_EQUAL(simFlagValF2ValM,   flagValF2M);
            CHECK_EQUAL(simFlagValF3ValM,   flagValF3M);
            CHECK_EQUAL(simPatternStatusValM, patternStatusM);

            BreakPointAfterTest(testName, testMsgS);

            //---------------------------------------------------
            testMsgS = "    - Advance to run in F2 loop\n";
            std::cout << testMsgS;

            RunTime.SetActiveSites(bucketSites);
            if(useDataSeq) {
                seqNameS = seqNames_ClearF1Flag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
            }

            // Expected value / status of bucket sites
            {
                SitesContext sitesContext(LOADED_SITES_TYPE);

                // with HWMS off all sites should advance in the pattern regardless of site.
                simFlagValF1ValM = false;
                simFlagValF2ValM = true;
            }

            // Test across sites
            RunTime.SetActiveSites(savedActiveSites);

            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValCpuM, simFlagValCpuValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1,  flagValF1M,  simFlagValF1ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2,  flagValF2M,  simFlagValF2ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3,  flagValF3M,  simFlagValF3ValM);
            DIGITAL.ReadPatternStatus(patternStatusM, simPatternStatusValM);

            CHECK_EQUAL(simFlagValCpuValM,  flagValCpuM);
            CHECK_EQUAL(simFlagValF1ValM,   flagValF1M);
            CHECK_EQUAL(simFlagValF2ValM,   flagValF2M);
            CHECK_EQUAL(simFlagValF3ValM,   flagValF3M);
            CHECK_EQUAL(simPatternStatusValM, patternStatusM);

            BreakPointAfterTest(testName, testMsgS);

            //---------------------------------------------------
            testMsgS = "    - Advance to run in F3 loop\n";
            std::cout << testMsgS;

            RunTime.SetActiveSites(bucketSites);
            if(useDataSeq) {
                seqNameS = seqNames_ClearF2Flag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
            }

            // Expected value / status of bucket sites
            {
                SitesContext sitesContext(LOADED_SITES_TYPE);

                // with HWMS off all sites should advance in the pattern regardless of site.
                simFlagValF2ValM = false;
                simFlagValF3ValM = true;
            }

            // Test across sites
            RunTime.SetActiveSites(savedActiveSites);

            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValCpuM, simFlagValCpuValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1,  flagValF1M,  simFlagValF1ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2,  flagValF2M,  simFlagValF2ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3,  flagValF3M,  simFlagValF3ValM);
            DIGITAL.ReadPatternStatus(patternStatusM, simPatternStatusValM);

            CHECK_EQUAL(simFlagValCpuValM,  flagValCpuM);
            CHECK_EQUAL(simFlagValF1ValM,   flagValF1M);
            CHECK_EQUAL(simFlagValF2ValM,   flagValF2M);
            CHECK_EQUAL(simFlagValF3ValM,   flagValF3M);
            CHECK_EQUAL(simPatternStatusValM, patternStatusM);

            BreakPointAfterTest(testName, testMsgS);

            //---------------------------------------------------
            testMsgS = "    - Advance to exit F3 loop and pattern idle\n";
            std::cout << testMsgS;

            RunTime.SetActiveSites(bucketSites);
            if(useDataSeq) {
                seqNameS = seqNames_ClearF3Flag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
            }

            // Expected value / status of bucket sites
            {
                SitesContext sitesContext(LOADED_SITES_TYPE);

                // with HWMS off all sites should advance in the pattern regardless of site.
                simFlagValF3ValM = false;
                simPatternStatusValM = DIGITAL_PATTERN_IDLE;
            }

            // Test across sites
            RunTime.SetActiveSites(savedActiveSites);

            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValCpuM, simFlagValCpuValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1,  flagValF1M,  simFlagValF1ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2,  flagValF2M,  simFlagValF2ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3,  flagValF3M,  simFlagValF3ValM);
            DIGITAL.ReadPatternStatus(patternStatusM, simPatternStatusValM);

            CHECK_EQUAL(simFlagValCpuValM,  flagValCpuM);
            CHECK_EQUAL(simFlagValF1ValM,   flagValF1M);
            CHECK_EQUAL(simFlagValF2ValM,   flagValF2M);
            CHECK_EQUAL(simFlagValF3ValM,   flagValF3M);
            CHECK_EQUAL(simPatternStatusValM, patternStatusM);

            BreakPointAfterTest(testName, testMsgS);

            DIGITAL.AbortPattern(); // just in case
        }
    }

    RunTime.SetActiveSites(savedActiveSites);
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
}

TEST(HwmsOffFlagDisabledSitesTests)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupHwmsOff", "ACMask", "Levels1", "PatternSetupHwmsOff");
    CHECK(setupObjects.Valid());
    EnableLookbackFails();
    
    //---------------------------------------------------
    BoolM flagTimeoutStatusM;
    BoolM flagValueM;
    BoolS seqTimedOut;
    DigitalPatternStatusM patternStatusM;
    Sites savedActiveSites = ActiveSites;
    StringS seqNameS;
    TMResultM resultM;
    PinML AllPins("AllPins");

    SEQ.DeleteAll(); // delete all existing data sequences
    SEQ.SetTimeout(0.5);
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);

    //--------------------------------------------------------------------------
    // Determine which of the first 3 sites are active
    //--------------------------------------------------------------------------
    unsigned int activeSitesMask(0);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        activeSitesMask |= (1 << *siteItr);
        if(*siteItr >= SITE_3)
            break; // Only interested in SITE_1, SITE_2, and SITE_3
    }

    //---------------------------------------------------
    std::cout << "  Record data sequences for later use with LOADED_SITES_TYPE" << std::endl;
    {
        SitesContext sitesContext(LOADED_SITES_TYPE);

        SEQ.BeginRecording ("ClearCpuFlag");
        {
            // Set driver low, and clear CPU flag
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        }
        SEQ.EndRecording ();
    
        SEQ.BeginRecording ("ClearF1Flag");
        {
            // clear F1 flag
            DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        }
        SEQ.EndRecording ();

        SEQ.BeginRecording ("ClearF2Flag");
        {
            // clear F2 flag
            DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        }
        SEQ.EndRecording ();

        SEQ.BeginRecording ("ClearF3Flag");
        {
            // clear F3 flag
            DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        }
        SEQ.EndRecording ();
    }

    SEQ.SetTimeout(2.0);

    //--------------------------------------------------------------------------
    // Iterate through site permutations
    {
        unsigned int siteMask = (0xE & activeSitesMask); // 0xE == SITE_1, SITE_2, SITE_3
        std::set<unsigned int> alreadyRun;
        for(unsigned int i(1); i<=7; ++i) {
            unsigned int currSiteMask(i << 1); // 0x2 0x4 0x6 0x8 0xA 0xC 0xE
            if(siteMask & currSiteMask) {

                auto itrSet(alreadyRun.find(siteMask & currSiteMask));
                if(itrSet != alreadyRun.end())
                    continue;
                alreadyRun.insert(siteMask & currSiteMask);
                
                bool site1Enabled(siteMask & currSiteMask & 0x2);
                bool site2Enabled(siteMask & currSiteMask & 0x4);
                bool site3Enabled(siteMask & currSiteMask & 0x8);

                //--------------------------------------------------------------------------
                std::cout << "  Executing with site(s)";
                if(site1Enabled) std::cout << " SITE_1";
                if(site2Enabled) std::cout << " SITE_2";
                if(site3Enabled) std::cout << " SITE_3";
                std::cout << " enabled" << std::endl;

                RunTime.SetActiveSites(savedActiveSites);

                //---------------------------------------------------
                std::cout << "  - Start pattern burst \"PatHwmsOff.ST_Flags\" with all sites active" << std::endl;

                BreakPointBeforeTest(testName, StringS("Before DIGITAL.StartPattern"));
                DIGITAL.StartPattern ("PatHwmsOff.ST_Flags", 
                                      DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);

                //---------------------------------------------------
                std::cout << "  - Verify that pattern is running in CPU loop with all sites active" << std::endl;
                resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
                CHECK_EQUAL(TM_NOTEST, resultM);

                DIGITAL.ReadPatternStatus(patternStatusM, DIGITAL_PATTERN_RUNNING);
                CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, patternStatusM);

                DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValueM, true);
                CHECK_EQUAL(true, flagValueM);

                DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagValueM, false);
                CHECK_EQUAL(false, flagValueM );

                BreakPointAfterTest(testName, StringS("Pattern is running in CPU loop"), (resultM != TM_NOTEST));

                //---------------------------------------------------
                std::cout << "  - Run the sequence with only SITE_1 active" << std::endl;
                std::cout << "  - Set pattern to run in F1 loop" << std::endl;

                RunTime.SetActiveSites(SITE_1);

                seqNameS = "ClearCpuFlag";
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
                std::cout << "  - Restore to all sites active" << std::endl;
                RunTime.SetActiveSites(savedActiveSites);

                flagTimeoutStatusM = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
                CHECK_EQUAL(false, flagTimeoutStatusM);

                DIGITAL.ReadPatternStatus(patternStatusM, DIGITAL_PATTERN_RUNNING);
                CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, patternStatusM);

                DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValueM, false);
                CHECK_EQUAL(false, flagValueM );

                DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flagValueM, false);
                CHECK_EQUAL(false, flagValueM );

                BreakPointAfterTest(testName, StringS("Pattern is running in F1 loop"), (flagTimeoutStatusM != false));

                //---------------------------------------------------
                std::cout << "  - Run the sequence with only SITE_2 active" << std::endl;
                std::cout << "  - Set pattern to run in F2 loop" << std::endl;
                seqNameS = "ClearF1Flag";
                RunTime.SetActiveSites(SITE_2);
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
                std::cout << "  - Restore to all sites active" << std::endl;
                RunTime.SetActiveSites(savedActiveSites);

                flagTimeoutStatusM = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
                CHECK_EQUAL(false, flagTimeoutStatusM);

                DIGITAL.ReadPatternStatus(patternStatusM, DIGITAL_PATTERN_RUNNING);
                CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, patternStatusM);

                DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValueM, false);
                CHECK_EQUAL(false, flagValueM );

                DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagValueM, false);
                CHECK_EQUAL(false, flagValueM );

                DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flagValueM, false);
                CHECK_EQUAL(false, flagValueM );

                BreakPointAfterTest(testName, StringS("Pattern is running in F2 loop"), (flagTimeoutStatusM != false));

                //---------------------------------------------------
                std::cout << "  - Run the sequence with only SITE_3 active" << std::endl;
                std::cout << "  - Set pattern to run in F3 loop" << std::endl;
                seqNameS = "ClearF2Flag";
                RunTime.SetActiveSites(SITE_3);
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
                std::cout << "  - Restore to all sites active" << std::endl;
                RunTime.SetActiveSites(savedActiveSites);

                flagTimeoutStatusM = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
                CHECK_EQUAL(false, flagTimeoutStatusM);

                DIGITAL.ReadPatternStatus(patternStatusM, DIGITAL_PATTERN_RUNNING);
                CHECK(patternStatusM == DIGITAL_PATTERN_RUNNING);

                DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValueM, false);
                CHECK_EQUAL(false, flagValueM );

                DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagValueM, false);
                CHECK_EQUAL(false, flagValueM );

                DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flagValueM, false);
                CHECK_EQUAL(false, flagValueM );

                BreakPointAfterTest(testName, StringS("Pattern is running in F3 loop"), (flagTimeoutStatusM != false));

                //---------------------------------------------------
                std::cout << "  - Run the sequence with only SITE_1 active" << std::endl;
                std::cout << "  - Set pattern to exit F3 loop, pattern is idle, and had no fails" << std::endl;
                seqNameS = "ClearF3Flag";
                RunTime.SetActiveSites(SITE_1);
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
                std::cout << "  - Restore to all sites active" << std::endl;
                RunTime.SetActiveSites(savedActiveSites);
        
                resultM = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, resultM);
                if(resultM != TM_PASS) {
                    if(doPatDumpOnFail) {
                        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
                        DumpPatternInfo(patternInfo);
                        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
                        DumpPatternPinInfo(patternPinInfo);
                    }
                }

                BreakPointAfterTest(testName, StringS("Pattern is idle"), (resultM != TM_PASS));

                DIGITAL.AbortPattern(); // just in case
            }
        }
    }

    //--------------------------------------------------------------------------
    // cleanup
    //--------------------------------------------------------------------------
    RunTime.SetActiveSites(savedActiveSites);
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
}

//----------------------------------------------------------------------------
TEST(SimpleHwmsOnBurstTest)
{
    if(!isOnTester  || !DBDone) {
        cout << endl << endl << "Skipping SimpleHwmsOnBurstTest" << endl;
        return;
    }

    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupHwmsOn", "ACMask", "Levels1", "PatternSetupHwmsOn");
    CHECK(setupObjects.Valid());
    EnableLookbackFails();

    //---------------------------------------------------
    TMResultM resultM;
    PinML AllPins("AllPins");                               
    
    
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);
    
    StringS ActiveBurst = "PatHwmsOn.ST_Func";
    resultM = DIGITAL.TestPattern (ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    UnsignedM ExpectedCycleCount = 44;
    UnsignedM ActualCycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    BreakPointAfterTest(testName, StringS("TestPattern(\"PatHwmsOn.ST_Func\")"), (resultM != TM_PASS));

    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
}

TEST(HwmsOnFlagTests)
{
    if(!isOnTester  || !DBDone) {
        cout << endl << endl << "Skipping HwmsOnFlagTests" << endl;
        return;
    }

    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupHwmsOn", "ACMask", "Levels1", "PatternSetupHwmsOn");
    CHECK(setupObjects.Valid());
    EnableLookbackFails();
    
    //---------------------------------------------------
    BoolM flagValCpuM, flagValF1M, flagValF2M, flagValF3M;
    BoolM simFlagValCpuValM, simFlagValF1ValM, simFlagValF2ValM, simFlagValF3ValM;
    BoolS seqTimedOut;
    DigitalPatternStatusM patternStatusM, simPatternStatusValM;
    Sites savedActiveSites = ActiveSites;
    Sites sites0, sites1, sites2;
    StringS seqNameS;
    StringS testMsgS;
    TMResultM resultM;
    
    SEQ.DeleteAll(); // delete all existing data sequences
    SEQ.SetTimeout(2.0);
    ClearEvents();
    PinML AllPins("AllPins");                               
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    //---------------------------------------------------
    // Build up sites into 3 buckets
    int site_counter = 0;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr, ++site_counter) {
        SITE curSite = *siteItr;
        switch (site_counter % 3) {
        case 0:
            sites0 += curSite;
            break;
        case 1:
            sites1 += curSite;
            break;
        case 2:
            sites2 += curSite;
            break;
        }
    }
    std::vector<Sites> sitesVec = { sites0, sites1, sites2 };

    //---------------------------------------------------
    std::cout << "  Record data sequences for later use per site" << std::endl;

    StringS1D seqNames_ClearCpuFlag(3);
    StringS1D seqNames_ClearF1Flag(3);
    StringS1D seqNames_ClearF2Flag(3);
    StringS1D seqNames_ClearF3Flag(3);

    for(UnsignedS bucket(0); bucket<3; ++bucket) {
        Sites bucketSites = sitesVec[bucket];
        if (bucketSites.GetNumSites() == 0) continue;

        std::cout << "  Begin recording for site bucket " <<  bucket << ", bucketSites = " << bucketSites << std::endl;
        RunTime.SetActiveSites(bucketSites);

        seqNameS = "ClearCpuFlag" + bucket;
        seqNames_ClearCpuFlag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // clear CPU flag
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        }
        SEQ.EndRecording ();

        seqNameS = "ClearF1Flag" + bucket;
        seqNames_ClearF1Flag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // clear F1 flag
            DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        }
        SEQ.EndRecording ();

        seqNameS = "ClearF2Flag" + bucket;
        seqNames_ClearF2Flag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // clear F2 flag
            DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        }
        SEQ.EndRecording ();

        seqNameS = "ClearF3Flag" + bucket;
        seqNames_ClearF3Flag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // clear F3 flag
            DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        }
        SEQ.EndRecording ();
    }

    //---------------------------------------------------
    int numExecs(numNonSeqRpts+numSeqRpts);
    for(int i(0); i<numExecs; ++i) {

        RunTime.SetActiveSites(savedActiveSites);

        //---------------------------------------------------
        // Expected value / status of non-bucket sites
        simFlagValCpuValM = true;
        simFlagValF1ValM = false;
        simFlagValF2ValM = false;
        simFlagValF3ValM = false;
        simPatternStatusValM = DIGITAL_PATTERN_RUNNING;

        //---------------------------------------------------
        bool useDataSeq(i>numNonSeqRpts-1);
        std::cout << "  Executing test " << i+1 << " of " << numExecs << ". Using Data Sequencer = " << (useDataSeq ? "true" : "false") << std::endl;

        //---------------------------------------------------
        testMsgS = "    - Initialize to normal state\n";
        std::cout << testMsgS;

        DIGITAL.AbortPattern();

        BreakPointBeforeTest(testName, testMsgS);

        //---------------------------------------------------
        std::cout << "    - Start pattern burst \"PatHwmsOn.ST_Flags\"" << std::endl;
        DIGITAL.StartPattern ("PatHwmsOn.ST_Flags", 
                              DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);

        //---------------------------------------------------
        testMsgS = "    - Verify that pattern is running in CPU loop for all sites\n";
        std::cout << testMsgS;

        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK_EQUAL(TM_NOTEST, resultM);

        DIGITAL.ReadPatternStatus(patternStatusM, DIGITAL_PATTERN_RUNNING);
        CHECK_EQUAL(DIGITAL_PATTERN_RUNNING, patternStatusM);

        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValCpuM, true);
        CHECK_EQUAL(true, flagValCpuM);

        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagValF1M, false);
        CHECK_EQUAL(false, flagValF1M );

        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flagValF2M, false);
        CHECK_EQUAL(false, flagValF2M );

        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flagValF3M, false);
        CHECK_EQUAL(false, flagValF3M );

        BreakPointAfterTest(testName, testMsgS);

        //---------------------------------------------------
        for(int bucket(0); bucket<3; ++bucket) {

            Sites bucketSites = sitesVec[bucket];
            if (bucketSites.GetNumSites() == 0) continue;
            RunTime.SetActiveSites(bucketSites);

            //---------------------------------------------------
            std::cout << "  Begin tests for site bucket " <<  bucket << ", bucketSites " << bucketSites << std::endl;

            //---------------------------------------------------
            testMsgS = "    - Advance to run in F1 loop\n";
            std::cout << testMsgS;

            if(useDataSeq) {
                seqNameS = seqNames_ClearCpuFlag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            // Expected value / status of bucket sites
            for (SiteIter siteItr = bucketSites.Begin(); !siteItr.End(); ++siteItr) {
                SITE curSite = *siteItr;
                simFlagValCpuValM[curSite] = false;
                simFlagValF1ValM[curSite] = true;
            }

            // Test across active sites
            RunTime.SetActiveSites(savedActiveSites);

            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValCpuM, simFlagValCpuValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1,  flagValF1M,  simFlagValF1ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2,  flagValF2M,  simFlagValF2ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3,  flagValF3M,  simFlagValF3ValM);
            DIGITAL.ReadPatternStatus(patternStatusM, simPatternStatusValM);

            CHECK_EQUAL(simFlagValCpuValM,  flagValCpuM);
            CHECK_EQUAL(simFlagValF1ValM,   flagValF1M);
            CHECK_EQUAL(simFlagValF2ValM,   flagValF2M);
            CHECK_EQUAL(simFlagValF3ValM,   flagValF3M);
            CHECK_EQUAL(simPatternStatusValM, patternStatusM);

            BreakPointAfterTest(testName, testMsgS);

            //---------------------------------------------------
            testMsgS = "    - Advance to run in F2 loop\n";
            std::cout << testMsgS;

            RunTime.SetActiveSites(bucketSites);
            if(useDataSeq) {
                seqNameS = seqNames_ClearF1Flag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
            }

            // Expected value / status of bucket sites
            for (SiteIter siteItr = bucketSites.Begin(); !siteItr.End(); ++siteItr) {
                SITE curSite = *siteItr;
                simFlagValF1ValM[curSite] = false;
                simFlagValF2ValM[curSite] = true;
            }

            // Test across active sites
            RunTime.SetActiveSites(savedActiveSites);

            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValCpuM, simFlagValCpuValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1,  flagValF1M,  simFlagValF1ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2,  flagValF2M,  simFlagValF2ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3,  flagValF3M,  simFlagValF3ValM);
            DIGITAL.ReadPatternStatus(patternStatusM, simPatternStatusValM);

            CHECK_EQUAL(simFlagValCpuValM,  flagValCpuM);
            CHECK_EQUAL(simFlagValF1ValM,   flagValF1M);
            CHECK_EQUAL(simFlagValF2ValM,   flagValF2M);
            CHECK_EQUAL(simFlagValF3ValM,   flagValF3M);
            CHECK_EQUAL(simPatternStatusValM, patternStatusM);

            BreakPointAfterTest(testName, testMsgS);

            //---------------------------------------------------
            testMsgS = "    - Advance to run in F3 loop\n";
            std::cout << testMsgS;

            RunTime.SetActiveSites(bucketSites);
            if(useDataSeq) {
                seqNameS = seqNames_ClearF2Flag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
            }

            // Expected value / status of bucket sites
            for (SiteIter siteItr = bucketSites.Begin(); !siteItr.End(); ++siteItr) {
                SITE curSite = *siteItr;
                simFlagValF2ValM[curSite] = false;
                simFlagValF3ValM[curSite] = true;
            }

            // Test across active sites
            RunTime.SetActiveSites(savedActiveSites);

            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValCpuM, simFlagValCpuValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1,  flagValF1M,  simFlagValF1ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2,  flagValF2M,  simFlagValF2ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3,  flagValF3M,  simFlagValF3ValM);
            DIGITAL.ReadPatternStatus(patternStatusM, simPatternStatusValM);

            CHECK_EQUAL(simFlagValCpuValM,  flagValCpuM);
            CHECK_EQUAL(simFlagValF1ValM,   flagValF1M);
            CHECK_EQUAL(simFlagValF2ValM,   flagValF2M);
            CHECK_EQUAL(simFlagValF3ValM,   flagValF3M);
            CHECK_EQUAL(simPatternStatusValM, patternStatusM);

            BreakPointAfterTest(testName, testMsgS);

            //---------------------------------------------------
            testMsgS = "    - Advance to exit F3 loop and pattern idle\n";
            std::cout << testMsgS;

            RunTime.SetActiveSites(bucketSites);
            if(useDataSeq) {
                seqNameS = seqNames_ClearF3Flag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
            }

            // Expected value / status of bucket sites
            for (SiteIter siteItr = bucketSites.Begin(); !siteItr.End(); ++siteItr) {
                SITE curSite = *siteItr;
                simFlagValF3ValM[curSite] = false;
                simPatternStatusValM[curSite] = DIGITAL_PATTERN_IDLE;
            }

            // Test across active sites
            RunTime.SetActiveSites(savedActiveSites);

            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagValCpuM, simFlagValCpuValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1,  flagValF1M,  simFlagValF1ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2,  flagValF2M,  simFlagValF2ValM);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3,  flagValF3M,  simFlagValF3ValM);
            DIGITAL.ReadPatternStatus(patternStatusM, simPatternStatusValM);

            CHECK_EQUAL(simFlagValCpuValM,  flagValCpuM);
            CHECK_EQUAL(simFlagValF1ValM,   flagValF1M);
            CHECK_EQUAL(simFlagValF2ValM,   flagValF2M);
            CHECK_EQUAL(simFlagValF3ValM,   flagValF3M);
            CHECK_EQUAL(simPatternStatusValM, patternStatusM);

            BreakPointAfterTest(testName, testMsgS);
        }

        RunTime.SetActiveSites(savedActiveSites);
        DIGITAL.AbortPattern(); // just in case
    }

    RunTime.SetActiveSites(savedActiveSites);
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
}

