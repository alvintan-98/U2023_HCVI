#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <Unison.h>
#include <unit_test/LtxUtso.h>
#include <dev/UTLDataSeqManager.h> // for UTL_DataSeqManager::getInstance().display();
#include <testerbus/manager/TesterBusIf.h> // for displayEvents
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "config/phx_gx1/GX1Globals.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

namespace {

    //--------------------------------------------------------------------------
    // Global Test Constants
    //--------------------------------------------------------------------------
    const PinML allPins("AllPins");
    const PinML patPins("DIG1Pins");
    const PinML drvModePins("InPins1+InPins2");
    const IntS maxFails(10);
    const BoolS enableDlog(true);
    const double seqRecordTimeout(0.5);
    const double seqStartTimeout(2.0);
    
    enum CmdType { DRVMODE, CPUFLAG, F1FLAG, F2FLAG, F3FLAG };

    //--------------------------------------------------------------------------
    // Global Test Variables
    //--------------------------------------------------------------------------
    bool systemFail(false);
    bool isOnTester(true);

    //--------------------------------------------------------------------------
    // Global Test Variables with OperatorVariables
    //--------------------------------------------------------------------------
    bool doSeqDump(false);
    bool doSeqDumpOnFail(false);
    bool doPatDumpOnFail(false);
    bool doSimTraceCapture(false);
    bool doPciTraceCapture(false);

    int numNonSeqRpts(3);
    int numSeqRpts(3);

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
            std::cout << (_skip ? "Skipping" : "Entering") << " TEST(" << _test << ")" << std::endl;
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
            return _skip; 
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
    TMResultM CheckConnectionResistance (PinML FromPins, PinML ToPins, const FloatM &LoLimit, const FloatM &HiLimit, FloatS FI1, FloatS FI2)
    {
        TMResultM test_result = TM_PASS;
        TMResultM local_result = TM_PASS;

        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }
        if (FI1 == UTL_VOID)
            FI1 = 1 mA;
        if (FI2 == UTL_VOID)
            FI2 = 25 mA;

        std::stringstream forceCurrentInfo;
        forceCurrentInfo << "CheckConnectionResistance(FromPins = " << FromPins 
                         << ", ToPins = " << ToPins 
                         << ", LoLimit = " << LoLimit 
                         << ", HiLimit = " << HiLimit 
                         << ", FI1 = " << FI1 
                         << ", FI2 = " << FI2 << ")";

        DLOG.DebugText(forceCurrentInfo.str().c_str());

        // Set all pins to VTT mode (0V)
        DIGITAL.SetInstrumentMode(FromPins + ToPins, "GX1:PWRMODE:HISPEED");
        DIGITAL.Connect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveMode(FromPins + ToPins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode (FromPins + ToPins, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetVref(FromPins + ToPins, 0 V);

        // Initialize all the pins, before the measurement
        VI.InitializeMeasure(FromPins + ToPins);

        // Connect the VI
        VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);

        // Set the measurement parameters
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetMeasureSamples(FromPins + ToPins, 16);

        // Set up for ToPins
        // Force 0V on 50 mA range. Do not measure
        VI.ForceV(ToPins, 0.0);
        VI.SetMeasureIRange(ToPins, 50e-3);

        // Setup for FromPins (1st measurement)
        // Force FI1 (1 mA) on 50 mA range,  Measure Voltage, save M1 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI1, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI1;
        FloatM simValue1(2.5*FI1); // 2.5*1 mA = 2.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI1, simValue1);
        FloatM1D expVminValAtFI1(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI1(FromPins.GetNumPins(), +0.5);
        local_result = DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", 
                                  "CheckConnectionResistance() - ResultsAtFI1", "BinFailConnection", UTL_VOID, 1000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", 
                       "CheckConnectionResistance() - ResultsAtFI1", "BinFailConnection", UTL_VOID, -11001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI1");
        }

        // Setup for FromPins (2nd measurement)
        // Force FI2 (25 mA) on 50 mA range,  Measure Voltage,  save M2 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI2, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI2;
        FloatM simValue2(2.5*FI2); // 2.5*25 mA=62.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI2, simValue2);
        FloatM1D expVminValAtFI2(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI2(FromPins.GetNumPins(), +0.5);
        local_result = DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", 
                                  "CheckConnectionResistance() - ResultsAtFI2", "BinFailConnection", UTL_VOID, 2000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", 
                       "CheckConnectionResistance() - ResultsAtFI2", "BinFailConnection", UTL_VOID, -12001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI2");
        }

        // Compute the resitance
        FloatM1D Resistance(FromPins.GetNumPins(), 0);
        Resistance = (ResultsAtFI2 - ResultsAtFI1) / (FI2 - FI1);
        FloatM1D expRminVal(FromPins.GetNumPins(), LoLimit);
        FloatM1D expRmaxVal(FromPins.GetNumPins(), HiLimit);
        local_result = DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", 
                                  "CheckConnectionResistance() - Resistance", "BinFailConnection", UTL_VOID, 3000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", 
                       "CheckConnectionResistance() - Resistance", "BinFailConnection", UTL_VOID, -13001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - Resistance");
        }

        // Disconnect the VI
        VI.Disconnect(FromPins + ToPins);

        // Disconnect the DIGITAL
        DIGITAL.Disconnect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        TestProg.SetDatalogFilter(saved_dlog_filter);

        return (test_result);
    }

    //--------------------------------------------------------------------------
    utl_HWAttr &GetGXHWAttrFilter()
    {
        return GX::GXDigitalSupport::GetGXHWAttrFilter();
    }

    //--------------------------------------------------------------------------
    int32 getTotalCycleCountFunc(const PinML& pins, int simVal)
    {
        if(!isOnTester)
            return simVal;

        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        ipins.SetFilter(GetGXHWAttrFilter());
        const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
        LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
        LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
        reg.setResource(*segItr);
        const int regAddr = LTXC::PHX_GX1::SEG1::STG::FCC_TSTCB;
        int32 val = reg.read(regAddr);
        return val;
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
        DigitalDrvModeM _drvMode;
        BoolM _cpuFlagVal, _f1FlagVal, _f2FlagVal, _f3FlagVal;
        CmdType _cmdType;
    };

    //--------------------------------------------------------------------------
    //  DIGITAL.SetDriveMode
    class SetDrvMode : public DigCmd
    {
    public:
        SetDrvMode(DigitalDrvModeM drvMode) { _cmdType = DRVMODE; _drvMode = drvMode; }
        void Set() { DIGITAL.SetDriveMode(drvModePins, _drvMode); }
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
        int _numDrvModes, _numCpuFlags, _numF1Flags, _numF2Flags, _numF3Flags;

        // Last value of each command in _digCmds. The last one is the one that would be read back from a Read/Get
        DigitalDrvModeM _lastDrvMode;
        BoolM _lastCpuFlagVal, _lastF1FlagVal, _lastF2FlagVal, _lastF3FlagVal;

        // Default initial values.
        const DigitalDrvModeS _defaultDrvMode;
        const BoolS _defaultCpuFlagVal, _defaultF1FlagVal, _defaultF2FlagVal, _defaultF3FlagVal;

        // Initial value to be set before calling Set or RunSeq.
        // Can be modified via SetInit<cmd>()
        DigitalDrvModeM _initDrvMode;
        BoolM _initCpuFlagVal, _initF1FlagVal, _initF2FlagVal, _initF3FlagVal;

    public:
        //----------------------------------------------------------------------
        DigCmdMgr(StringS name, DigCmds digCmds) : 
            _name(name), 
            _digCmds(digCmds), 
            _numDrvModes(0), 
            _numCpuFlags(0), 
            _numF1Flags(0), 
            _numF2Flags(0), 
            _numF3Flags(0),
            _defaultDrvMode(DIGITAL_DRV_MODE_PATTERN),
            _defaultCpuFlagVal(false),
            _defaultF1FlagVal(false),
            _defaultF2FlagVal(false),
            _defaultF3FlagVal(false),
            _initDrvMode(_defaultDrvMode), 
            _initCpuFlagVal(_defaultCpuFlagVal), 
            _initF1FlagVal(_defaultF1FlagVal), 
            _initF2FlagVal(_defaultF2FlagVal), 
            _initF3FlagVal(_defaultF3FlagVal)
        {
            for(auto itr(_digCmds.begin()), etr(_digCmds.end()); itr != etr; ++itr) {
                DigCmd *digCmd(*itr);
                switch(digCmd->_cmdType) {
                case DRVMODE:
                    _numDrvModes++;
                    _lastDrvMode = digCmd->_drvMode;
                    break;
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
        void SetInitDrvMode(DigitalDrvModeM initVal)
        {
            _initDrvMode = initVal;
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
                if(_numDrvModes) DIGITAL.SetDriveMode(drvModePins, _initDrvMode);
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
                if(_numDrvModes) {
                    DigitalDrvModeM1D actDrvMode(DIGITAL.GetDriveMode(drvModePins));
                    if(!isOnTester) actDrvMode = _lastDrvMode;
                    CHECK_EQUAL(_lastDrvMode, actDrvMode);
                    if(_lastDrvMode != actDrvMode)
                        passed = false;
                }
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

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

//----------------------------------------------------------------------------
TEST(InitGlobals)
{
    systemFail = false;
    isOnTester = evc_RunTime::ConnectedToTester();

    doSeqDump         = GetBoolVariable("EnableSeqDump");
    doSeqDumpOnFail   = GetBoolVariable("EnableSeqDumpOnFail");
    doPatDumpOnFail   = GetBoolVariable("EnablePatDumpOnFail");
    doSimTraceCapture = GetBoolVariable("EnableSimTraceCapture");
    doPciTraceCapture = GetBoolVariable("EnablePciTraceCapture");

    numNonSeqRpts     = GetIntVariable("NumNonSeqRpts");
    numSeqRpts        = GetIntVariable("NumSeqRpts");
}
//----------------------------------------------------------------------------
TEST(GXSystemCheckTest)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;

    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    EV_CURTP -> SetMajorId(0);
    EV_CURTP -> SetMinorId(0);

    FloatM LoLimit(1), HiLimit(6);
    FloatS FI1(1 mA), FI2(25 mA);

    TMResultM CheckEven = CheckConnectionResistance ("EvenPins", "OddPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckEven == TM_PASS);

    TMResultM CheckOdd = CheckConnectionResistance ("OddPins", "EvenPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckOdd == TM_PASS);

    if ((CheckEven != TM_PASS) || (CheckOdd != TM_PASS)) {
        systemFail = true;
    }
    ev_RunTime.Zap(TRUE);
}

//----------------------------------------------------------------------------
TEST(SimpleHwmsOffBurstTest)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;

    UnitTestSetupObjects setupObjects("TestGroupHwmsOff", "Mask1", "Levels1", "PatternSetupHwmsOff");
    CHECK(setupObjects.Valid());

    //---------------------------------------------------
    TMResultM resultM;

    DIGITAL.Connect(patPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);

    resultM = DIGITAL.TestPattern ("PatHwmsOff.ST_Func", DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
    
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "BinFail", UTL_VOID,
                    RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = "
                 << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                 << ".  Expected = TM_PASS" << endl;
        }
    }

    int32 expCycleCount(44);
    int32 cycleCount = getTotalCycleCountFunc(patPins, expCycleCount);
    CHECK(cycleCount == expCycleCount);
    if (cycleCount != expCycleCount) {
        cout << "Normal burst (TestPattern) cycle count = " << cycleCount
             << ".  Expected = " << expCycleCount << endl;
    }
    BreakPointAfterTest(testName, StringS("TestPattern(\"PatHwmsOff.ST_Func\")"), (resultM != TM_PASS));

    DIGITAL.Disconnect(patPins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
}

//----------------------------------------------------------------------------
TEST(SimpleDriveModeTests)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;

    ClearEvents();
    SEQ.DeleteAll(); // delete all existing data sequences

    DigCmds digCmds = { new SetDrvMode(DIGITAL_DRV_MODE_ON), new SetDrvMode(DIGITAL_DRV_MODE_OFF) };
    DigCmdMgr digCmdMgr(testName.c_str(), digCmds);

    //----------------------------------
    std::cout << "  Run without using data sequencer, read the results, repeat." << std::endl;
    for(int i(0); i<numNonSeqRpts; ++i) {
        std::cout << "    Executing test " << i+1 << " of " << numNonSeqRpts << std::endl;
        CHECK(true == digCmdMgr.Set(testName));
        CHECK(true == digCmdMgr.Read(testName));
    }

    //----------------------------------
    std::cout << "  Record a data sequence, run it, read the results, delete it, repeat." << std::endl;
    for(int i(0); i<numSeqRpts; ++i) {
        std::ostringstream seqName; seqName << testName << i;
        std::cout << "    Executing test " << i+1 << " of " << numSeqRpts << ". seqName: " << seqName.str() << std::endl;
        CHECK(true == digCmdMgr.RecSeq(seqName.str()));
        CHECK(true == digCmdMgr.RunSeq(seqName.str()));
        CHECK(true == digCmdMgr.Read(seqName.str()));
        SEQ.DeleteAll();
    }

    //----------------------------------
    std::cout << "  Record a data sequence, run it, read the results, do NOT delete it, repeat." << std::endl;
    for(int i(0); i<numSeqRpts; ++i) {
        std::ostringstream seqName; seqName << testName << i;
        std::cout << "    Executing test " << i+1 << " of " << numSeqRpts << ". seqName: " << seqName.str() << std::endl;
        CHECK(true == digCmdMgr.RecSeq(seqName.str()));
        CHECK(true == digCmdMgr.RunSeq(seqName.str()));
        CHECK(true == digCmdMgr.Read(seqName.str()));
    }

    //----------------------------------
    std::cout << "  Run previously recorded sequence, read the results, do NOT delete it, repeat." << std::endl;
    for(int i(0); i<numSeqRpts; ++i) {
        std::ostringstream seqName; seqName << testName << i;
        std::cout << "    Executing test " << i+1 << " of " << numSeqRpts << ". seqName: " << seqName.str() << std::endl;
        CHECK(true == digCmdMgr.RunSeq(seqName.str()));
        CHECK(true == digCmdMgr.Read(seqName.str()));
    }

    //----------------------------------
    std::cout << "  Run again without using data sequencer, read the results, repeat." << std::endl;
    for(int i(0); i<numNonSeqRpts; ++i) {
        std::cout << "    Executing test " << i+1 << " of " << numNonSeqRpts << std::endl;
        CHECK(true == digCmdMgr.Set(testName));
        CHECK(true == digCmdMgr.Read(testName));
    }

    if(doSeqDump)
        UTL_DataSeqManager::getInstance().display();

    SEQ.DeleteAll(); // delete all existing data sequences
    ev_RunTime.Zap(TRUE);
}

//----------------------------------------------------------------------------
TEST(SimpleFlagTests)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;

    UnitTestSetupObjects setupObjects("TestGroupHwmsOff", "Mask1", "Levels1", "PatternSetupHwmsOff");
    CHECK(setupObjects.Valid());

    if(doSimTraceCapture) {
        LTXC::Core::TesterBusIf().enableLog();
    }

    if(doPciTraceCapture)
    { 
        BreakPointBeforeTest(testName, StringS("Before reg.write(FPGA_REV)"));
        utl_IPinML ipins = UTL_GetInternalPinML(allPins);
        ipins.SetFilter(GetGXHWAttrFilter());
        const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
        LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
        LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
        reg.setResource(*segItr);
        const int regAddr = LTXC::PHX_GX1::SEG1::CPIN::FPGA_REV;
        std::cout << "regAddr = " << hex << regAddr << dec << std::endl;
        reg.write(regAddr, 0x1234);
        BreakPointBeforeTest(testName, StringS("After reg.write(FPGA_REV)"));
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

    if(doPciTraceCapture)
    { 
        BreakPointBeforeTest(testName, StringS("Before reg.write(FPGA_REV)"));
        utl_IPinML ipins = UTL_GetInternalPinML(allPins);
        ipins.SetFilter(GetGXHWAttrFilter());
        const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
        LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
        LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
        reg.setResource(*segItr);
        const int regAddr = LTXC::PHX_GX1::SEG1::CPIN::FPGA_REV;
        std::cout << "regAddr = " << hex << regAddr << dec << std::endl;
        reg.write(regAddr, 0x4321);
        BreakPointBeforeTest(testName, StringS("After reg.write(FPGA_REV)"));
    }

    if(doSeqDump)
        UTL_DataSeqManager::getInstance().display();

    SEQ.DeleteAll(); // delete all existing data sequences
    ev_RunTime.Zap(TRUE);
}

//----------------------------------------------------------------------------
TEST(HwmsOffDrvModeFlagTestsLoadedSites)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;

    UnitTestSetupObjects setupObjects("TestGroupHwmsOff", "Mask1", "Levels1", "PatternSetupHwmsOff");
    CHECK(setupObjects.Valid());

    //---------------------------------------------------
    BoolM flagTimeoutStatusM;
    BoolM flagValueM;
    BoolS seqTimedOut;
    DigitalDrvModeM1D getDrvMode;
    DigitalPatternStatusM patternStatusM;
    StringS seqNameS;
    StringS testMsgS;
    TMResultM resultM;

    SEQ.DeleteAll(); // delete all existing data sequences
    SEQ.SetTimeout(0.5);
    DIGITAL.Connect(patPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);

    //---------------------------------------------------
    std::cout << "  Record data sequences for later use with LOADED_SITES_TYPE" << std::endl;
    {
        SitesContext sitesContext(LOADED_SITES_TYPE);

        SEQ.BeginRecording ("DrvModeLo_ClearCpuFlag");
        {
            // Add extras to make data sequence size unique
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            // Set driver low, and clear CPU flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        }
        SEQ.EndRecording ();
    
        SEQ.BeginRecording ("DrvModeHi_ClearF1Flag");
        {
            // Add extras to make data sequence size unique
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
            // Set driver high, and clear F1 flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_HIGH);
            DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        }
        SEQ.EndRecording ();

        SEQ.BeginRecording ("DrvModeLo_ClearF2Flag");
        {
            // Add extras to make data sequence size unique
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_HIGH);
            // Set driver low, and clear F2 flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
            DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        }
        SEQ.EndRecording ();

        SEQ.BeginRecording ("DrvModeOn_ClearF3Flag");
        {
            // Add extras to make data sequence size unique
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_OFF);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            // Set driver ON (needs pattern first), and clear F3 flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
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

        //--------------------------------------------------------------------------
        // Initialize to a known state with loaded sites
        {
            SitesContext sitesContext(LOADED_SITES_TYPE);

            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
            getDrvMode = DIGITAL.GetDriveMode(drvModePins);
            CHECK_EQUAL( DIGITAL_DRV_MODE_ON, getDrvMode );
        }

        //---------------------------------------------------
        std::cout << "    - Start pattern burst \"PatHwmsOff.ST_DrvModeFlags\"" << std::endl;
        DIGITAL.StartPattern ("PatHwmsOff.ST_DrvModeFlags", 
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
        std::cout << "    - Set pattern to run in F1 loop and drive low" << std::endl;
        if(useDataSeq) {
            seqNameS = "DrvModeLo_ClearCpuFlag";
            SEQ.Start (seqNameS);
            BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
            seqTimedOut = SEQ.Wait();
            CHECK(!seqTimedOut);
            BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
            SEQ.Stop();
        }
        else {
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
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
        std::cout << "    - Set pattern to run in F2 loop and drive high" << std::endl;
        if(useDataSeq) {
            seqNameS = "DrvModeHi_ClearF1Flag";
            SEQ.Start (seqNameS);
            BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
            seqTimedOut = SEQ.Wait();
            CHECK(!seqTimedOut);
            BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
            SEQ.Stop();
        }
        else {
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_HIGH);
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
        std::cout << "    - Set pattern to run in F3 loop and drive low" << std::endl;
        if(useDataSeq) {
            seqNameS = "DrvModeLo_ClearF2Flag";
            SEQ.Start (seqNameS);
            BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"), seqTimedOut);
            seqTimedOut = SEQ.Wait();
            CHECK(!seqTimedOut);
            BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
            SEQ.Stop();
        }
        else {
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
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
        std::cout << "    - Set pattern to exit F3 loop, drive on, pattern is idle, and had no fails" << std::endl;
        if(useDataSeq) {
            seqNameS = "DrvModeOn_ClearF3Flag";
            SEQ.Start (seqNameS);
            BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
            seqTimedOut = SEQ.Wait();
            CHECK(!seqTimedOut);
            BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
            SEQ.Stop();
        }
        else {
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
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
TEST(HwmsOffDrvModeFlagTestsPerSite)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;

    UnitTestSetupObjects setupObjects("TestGroupHwmsOff", "Mask1", "Levels1", "PatternSetupHwmsOff");
    CHECK(setupObjects.Valid());

    //---------------------------------------------------
    BoolM flagTimeoutStatusM;
    BoolM flagValCpuM, flagValF1M, flagValF2M, flagValF3M;
    BoolM flagValueM;
    BoolM simFlagValCpuValM, simFlagValF1ValM, simFlagValF2ValM, simFlagValF3ValM;
    BoolS seqTimedOut;
    DigitalDrvModeM1D getDrvMode, expDriveMode;
    DigitalPatternStatusM patternStatusM, simPatternStatusValM;
    Sites savedActiveSites = ActiveSites;
    Sites sites0, sites1, sites2;
    StringS seqNameS;
    StringS testMsgS;
    TMResultM resultM;
    int numDrvModePins(drvModePins.GetNumPins());

    expDriveMode.Resize(numDrvModePins);

    SEQ.DeleteAll(); // delete all existing data sequences
    SEQ.SetTimeout(2.0);
    DIGITAL.Connect(patPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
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

    StringS1D seqNames_DrvModeLo_ClearCpuFlag(3);
    StringS1D seqNames_DrvModeHi_ClearF1Flag(3);
    StringS1D seqNames_DrvModeLo_ClearF2Flag(3);
    StringS1D seqNames_DrvModeOn_ClearF3Flag(3);

    for(UnsignedS bucket(0); bucket<3; ++bucket) {
        Sites bucketSites = sitesVec[bucket];
        if (bucketSites.GetNumSites() == 0) continue;

        std::cout << "  Begin recording for site bucket " <<  bucket << ", bucketSites = " << bucketSites << std::endl;
        RunTime.SetActiveSites(bucketSites);

        seqNameS = "DrvModeLo_ClearCpuFlag" + bucket;
        seqNames_DrvModeLo_ClearCpuFlag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // Set driver low, and clear CPU flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        }
        SEQ.EndRecording ();

        seqNameS = "DrvModeHi_ClearF1Flag" + bucket;
        seqNames_DrvModeHi_ClearF1Flag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // Set driver high, and clear F1 flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_HIGH);
            DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        }
        SEQ.EndRecording ();

        seqNameS = "DrvModeLo_ClearF2Flag" + bucket;
        seqNames_DrvModeLo_ClearF2Flag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // Set driver low, and clear F2 flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
            DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        }
        SEQ.EndRecording ();

        seqNameS = "DrvModeOn_ClearF3Flag" + bucket;
        seqNames_DrvModeOn_ClearF3Flag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // Set driver ON (needs pattern first), and clear F3 flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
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
                DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
                getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                CHECK_EQUAL( DIGITAL_DRV_MODE_ON, getDrvMode );
                expDriveMode = DIGITAL_DRV_MODE_ON;
            }
            BreakPointBeforeTest(testName, testMsgS);

            //---------------------------------------------------
            std::cout << "    - Start pattern burst \"PatHwmsOff.ST_DrvModeFlags\"" << std::endl;
            DIGITAL.StartPattern ("PatHwmsOff.ST_DrvModeFlags", 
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
            testMsgS = "    - Advance to run in F1 loop with drive low\n";
            std::cout << testMsgS;

            if(useDataSeq) {
                seqNameS = seqNames_DrvModeLo_ClearCpuFlag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            // Expected value / status of bucket sites
            {
                SitesContext sitesContext(LOADED_SITES_TYPE);

                // Drive Mode will change per site ... 
                for (SiteIter siteItr = bucketSites.Begin(); !siteItr.End(); ++siteItr) {
                    SITE curSite = *siteItr;
                    expDriveMode[curSite] = DIGITAL_DRV_MODE_LOW;
                }

                getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                CHECK_EQUAL( expDriveMode, getDrvMode);

                // but with HWMS off all sites should advance in the pattern regardless of site.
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
            CHECK_EQUAL(simFlagValF1ValM,   flagValF1M);
            CHECK_EQUAL(simFlagValF2ValM,   flagValF2M);
            CHECK_EQUAL(simFlagValF3ValM,   flagValF3M);
            CHECK_EQUAL(simPatternStatusValM, patternStatusM);

            BreakPointAfterTest(testName, testMsgS);

            //---------------------------------------------------
            testMsgS = "    - Advance to run in F2 loop with drive high\n";
            std::cout << testMsgS;

            RunTime.SetActiveSites(bucketSites);
            if(useDataSeq) {
                seqNameS = seqNames_DrvModeHi_ClearF1Flag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_HIGH);
                DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
            }

            // Expected value / status of bucket sites
            {
                SitesContext sitesContext(LOADED_SITES_TYPE);

                // Drive Mode will change per site ... 
                for (SiteIter siteItr = bucketSites.Begin(); !siteItr.End(); ++siteItr) {
                    SITE curSite = *siteItr;
                    expDriveMode[curSite] = DIGITAL_DRV_MODE_HIGH;
                }

                getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                CHECK_EQUAL( expDriveMode, getDrvMode);

                // but with HWMS off all sites should advance in the pattern regardless of site.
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
            testMsgS = "    - Advance to run in F3 loop with drive low\n";
            std::cout << testMsgS;

            RunTime.SetActiveSites(bucketSites);
            if(useDataSeq) {
                seqNameS = seqNames_DrvModeLo_ClearF2Flag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
                DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
            }

            // Expected value / status of bucket sites
            {
                SitesContext sitesContext(LOADED_SITES_TYPE);

                // Drive Mode will change per site ... 
                for (SiteIter siteItr = bucketSites.Begin(); !siteItr.End(); ++siteItr) {
                    SITE curSite = *siteItr;
                    expDriveMode[curSite] = DIGITAL_DRV_MODE_LOW;
                }

                getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                CHECK_EQUAL( expDriveMode, getDrvMode);

                // but with HWMS off all sites should advance in the pattern regardless of site.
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
            testMsgS = "    - Advance to exit F3 loop with drive on and pattern idle\n";
            std::cout << testMsgS;

            RunTime.SetActiveSites(bucketSites);
            if(useDataSeq) {
                seqNameS = seqNames_DrvModeOn_ClearF3Flag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
                DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
            }

            // Expected value / status of bucket sites
            {
                SitesContext sitesContext(LOADED_SITES_TYPE);

                // Drive Mode will change per site ... 
                for (SiteIter siteItr = bucketSites.Begin(); !siteItr.End(); ++siteItr) {
                    SITE curSite = *siteItr;
                    expDriveMode[curSite] = DIGITAL_DRV_MODE_ON;
                }

                getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                CHECK_EQUAL( expDriveMode, getDrvMode);

                // but with HWMS off all sites should advance in the pattern regardless of site.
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
    DIGITAL.Disconnect(patPins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
}

//----------------------------------------------------------------------------
TEST(SetDriveModeDisabledSitesTests)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;

    UnitTestSetupObjects setupObjects("TestGroupHwmsOff", "Mask1", "Levels1", "PatternSetupHwmsOff");
    CHECK(setupObjects.Valid());

    //---------------------------------------------------
    BoolS seqTimedOut;
    DigitalDrvModeM1D mixSetDrvMode, getDrvMode;
    Sites savedActiveSites = ActiveSites;
    StringS seqNameS;
    int numDrvModePins(drvModePins.GetNumPins());

    SEQ.DeleteAll(); // delete all existing data sequences
    SEQ.SetTimeout(2.0);
    DIGITAL.Connect(patPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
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

    //--------------------------------------------------------------------------
    // Set to unique values per site using a sequence
    //--------------------------------------------------------------------------
    mixSetDrvMode.Resize(numDrvModePins);
    mixSetDrvMode[SITE_1] = DIGITAL_DRV_MODE_OFF;  // 3
    mixSetDrvMode[SITE_2] = DIGITAL_DRV_MODE_LOW;  // 1
    mixSetDrvMode[SITE_3] = DIGITAL_DRV_MODE_HIGH; // 2

    //--------------------------------------------------------------------------
    std::cout << "  Record data sequence with LOADED_SITES_TYPE" << std::endl;
    {
        SitesContext sitesContext(LOADED_SITES_TYPE);

        seqNameS = "Seq_123";
        SEQ.BeginRecording (seqNameS);
        {
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN); // 0
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);      // 4
            DIGITAL.SetDriveMode (drvModePins, mixSetDrvMode);            // 3 1 2 ...
        }
        SEQ.EndRecording ();
    }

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
                std::cout << "  Executing sequence \"" << seqNameS << "\" with site(s)";
                if(site1Enabled) std::cout << " SITE_1";
                if(site2Enabled) std::cout << " SITE_2";
                if(site3Enabled) std::cout << " SITE_3";
                std::cout << " enabled" << std::endl;

                RunTime.SetActiveSites(savedActiveSites);

                //--------------------------------------------------------------------------
                // Initialize to a known state with loaded sites
                {
                    SitesContext sitesContext(LOADED_SITES_TYPE);

                    DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                    DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
                    getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                    CHECK_EQUAL( DIGITAL_DRV_MODE_ON, getDrvMode );
                }

                //--------------------------------------------------------------------------
                std::cout << "  - Run the sequence with all active sites" << std::endl;
                BreakPointBeforeTest(testName, seqNameS);

                if(doSimTraceCapture) {
                    LTXC::Core::TesterBusIf().enableLog();
                }
                SEQ.Start (seqNameS);
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                SEQ.Stop();

                if(doSimTraceCapture) {
                    LTXC::Core::TesterBusIf().disableLog();
                }
                BreakPointAfterTest(testName, seqNameS, seqTimedOut);

                //--------------------------------------------------------------------------
                // Check the results for loaded sites
                {
                    SitesContext sitesContext(LOADED_SITES_TYPE);

                    getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                    CHECK_EQUAL( DIGITAL_DRV_MODE_OFF,  getDrvMode[SITE_1] );
                    CHECK_EQUAL( DIGITAL_DRV_MODE_LOW,  getDrvMode[SITE_2] );
                    CHECK_EQUAL( DIGITAL_DRV_MODE_HIGH, getDrvMode[SITE_3] );

                    //--------------------------------------------------------------------------
                    // Initialize to a known state
                    DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                    DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
                    getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                    CHECK_EQUAL( DIGITAL_DRV_MODE_ON, getDrvMode );
                }

                //--------------------------------------------------------------------------
                if(site1Enabled) {
                    std::cout << "  - Run the sequence with only SITE_1 active" << std::endl;

                    RunTime.SetActiveSites(SITE_1);
                    BreakPointBeforeTest(testName, seqNameS);
                    if(doSimTraceCapture) {
                        TIME.Wait(5);
                        LTXC::Core::TesterBusIf().enableLog();
                    }
                    SEQ.Start (seqNameS);
                    seqTimedOut = SEQ.Wait();
                    CHECK(!seqTimedOut);
                    SEQ.Stop();
                    if(doSimTraceCapture) {
                        LTXC::Core::TesterBusIf().disableLog();
                    }
                    BreakPointAfterTest(testName, seqNameS, seqTimedOut);
                    RunTime.SetActiveSites(savedActiveSites);

                    //--------------------------------------------------------------------------
                    // Check the results for loaded sites
                    {
                        SitesContext sitesContext(LOADED_SITES_TYPE);

                        getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                        CHECK_EQUAL( DIGITAL_DRV_MODE_OFF,  getDrvMode[SITE_1] );
                        CHECK_EQUAL( DIGITAL_DRV_MODE_LOW,  getDrvMode[SITE_2] );
                        CHECK_EQUAL( DIGITAL_DRV_MODE_HIGH, getDrvMode[SITE_3] );

                        //--------------------------------------------------------------------------
                        // Initialize to a known state
                        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
                        getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                        CHECK_EQUAL( DIGITAL_DRV_MODE_ON, getDrvMode );
                    }
                }

                //--------------------------------------------------------------------------
                if(site2Enabled) {
                    std::cout << "  - Run the sequence with only SITE_2 active" << std::endl;

                    RunTime.SetActiveSites(SITE_2);
                    BreakPointBeforeTest(testName, seqNameS);
                    if(doSimTraceCapture) {
                        TIME.Wait(5);
                        LTXC::Core::TesterBusIf().enableLog();
                    }
                    SEQ.Start (seqNameS);
                    seqTimedOut = SEQ.Wait();
                    CHECK(!seqTimedOut);
                    SEQ.Stop();
                    if(doSimTraceCapture) {
                        LTXC::Core::TesterBusIf().disableLog();
                    }
                    BreakPointAfterTest(testName, seqNameS, seqTimedOut);
                    RunTime.SetActiveSites(savedActiveSites);

                    //--------------------------------------------------------------------------
                    // Check the results for loaded sites
                    {
                        SitesContext sitesContext(LOADED_SITES_TYPE);

                        getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                        CHECK_EQUAL( DIGITAL_DRV_MODE_OFF,  getDrvMode[SITE_1] );
                        CHECK_EQUAL( DIGITAL_DRV_MODE_LOW,  getDrvMode[SITE_2] );
                        CHECK_EQUAL( DIGITAL_DRV_MODE_HIGH, getDrvMode[SITE_3] );

                        //--------------------------------------------------------------------------
                        // Initialize to a known state
                        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
                        getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                        CHECK_EQUAL( DIGITAL_DRV_MODE_ON, getDrvMode );
                    }
                }

                //--------------------------------------------------------------------------
                if(site3Enabled) {
                    std::cout << "  - Run the sequence with only SITE_3 active" << std::endl;

                    RunTime.SetActiveSites(SITE_3);
                    BreakPointBeforeTest(testName, seqNameS);
                    if(doSimTraceCapture) {
                        TIME.Wait(5);
                        LTXC::Core::TesterBusIf().enableLog();
                    }
                    SEQ.Start (seqNameS);
                    seqTimedOut = SEQ.Wait();
                    CHECK(!seqTimedOut);
                    SEQ.Stop();
                    if(doSimTraceCapture) {
                        LTXC::Core::TesterBusIf().disableLog();
                        TIME.Wait(5);
                    }
                    BreakPointAfterTest(testName, seqNameS, seqTimedOut);
                    RunTime.SetActiveSites(savedActiveSites);

                    //--------------------------------------------------------------------------
                    // Check the results for loaded sites
                    {
                        SitesContext sitesContext(LOADED_SITES_TYPE);

                        getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                        CHECK_EQUAL( DIGITAL_DRV_MODE_OFF,  getDrvMode[SITE_1] );
                        CHECK_EQUAL( DIGITAL_DRV_MODE_LOW,  getDrvMode[SITE_2] );
                        CHECK_EQUAL( DIGITAL_DRV_MODE_HIGH, getDrvMode[SITE_3] );

                        //--------------------------------------------------------------------------
                        // Initialize to a known state
                        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
                        getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                        CHECK_EQUAL( DIGITAL_DRV_MODE_ON, getDrvMode );
                    }
                }
            }
        }
    }

    //--------------------------------------------------------------------------
    std::cout << "  Record data sequences with single site enabled" << std::endl;
    std::vector<std::pair<StringS, unsigned int> > seqNameSiteMaskVector;
    {
        RunTime.SetActiveSites(SITE_1);
        seqNameS = "Seq_1";
        SEQ.BeginRecording (seqNameS);
        {
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN); // 0
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);      // 4
            DIGITAL.SetDriveMode (drvModePins, mixSetDrvMode);            // 3 1 2 ...
        }
        SEQ.EndRecording ();
        seqNameSiteMaskVector.push_back(std::make_pair(seqNameS, 0x2)); // 0x2 = SITE_1
    }

    {
        RunTime.SetActiveSites(SITE_2);
        seqNameS = "Seq_2";
        SEQ.BeginRecording (seqNameS);
        {
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN); // 0
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);      // 4
            DIGITAL.SetDriveMode (drvModePins, mixSetDrvMode);            // 3 1 2 ...
        }
        SEQ.EndRecording ();
        seqNameSiteMaskVector.push_back(std::make_pair(seqNameS, 0x4)); // 0x4 = SITE_2
    }

    {
        RunTime.SetActiveSites(SITE_3);
        seqNameS = "Seq_3";
        SEQ.BeginRecording (seqNameS);
        {
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN); // 0
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);      // 4
            DIGITAL.SetDriveMode (drvModePins, mixSetDrvMode);            // 3 1 2 ...
        }
        SEQ.EndRecording ();
        seqNameSiteMaskVector.push_back(std::make_pair(seqNameS, 0x8)); // 0x8 = SITE_3
    }

    // Iterate through the recorded sequences
    for(auto itr(seqNameSiteMaskVector.begin()), etr(seqNameSiteMaskVector.end()); itr != etr; ++itr) {
        seqNameS = itr->first;
        unsigned int siteMask = (itr->second & activeSitesMask);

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
                // Execute sequence when an active site is present in the recording
                std::cout << "  Executing sequence \"" << seqNameS << "\" with site(s)";
                if(site1Enabled) std::cout << " SITE_1";
                if(site2Enabled) std::cout << " SITE_2";
                if(site3Enabled) std::cout << " SITE_3";
                std::cout << " enabled" << std::endl;

                RunTime.SetActiveSites(savedActiveSites);

                //--------------------------------------------------------------------------
                // Initialize to a known state
                {
                    SitesContext sitesContext(LOADED_SITES_TYPE);

                    DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                    DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
                    getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                    CHECK_EQUAL( DIGITAL_DRV_MODE_ON, getDrvMode );
                }

                //--------------------------------------------------------------------------
                std::cout << "  - Run the sequence with all active sites" << std::endl;
                BreakPointBeforeTest(testName, seqNameS);

                if(doSimTraceCapture) {
                    LTXC::Core::TesterBusIf().enableLog();
                }
                SEQ.Start (seqNameS);
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                SEQ.Stop();

                if(doSimTraceCapture) {
                    LTXC::Core::TesterBusIf().disableLog();
                }
                BreakPointAfterTest(testName, seqNameS, seqTimedOut);

                //--------------------------------------------------------------------------
                // Check the results for loaded sites
                {
                    SitesContext sitesContext(LOADED_SITES_TYPE);

                    getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                    CHECK_EQUAL(site1Enabled ? DIGITAL_DRV_MODE_OFF  : DIGITAL_DRV_MODE_ON,  getDrvMode[SITE_1]);
                    CHECK_EQUAL(site2Enabled ? DIGITAL_DRV_MODE_LOW  : DIGITAL_DRV_MODE_ON,  getDrvMode[SITE_2]);
                    CHECK_EQUAL(site3Enabled ? DIGITAL_DRV_MODE_HIGH : DIGITAL_DRV_MODE_ON,  getDrvMode[SITE_3]);

                    //--------------------------------------------------------------------------
                    // Initialize to a known state
                    DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                    DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
                    getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                    CHECK_EQUAL( DIGITAL_DRV_MODE_ON, getDrvMode );
                }

                //--------------------------------------------------------------------------
                if(site1Enabled) {
                    std::cout << "  - Run the sequence with only SITE_1 active" << std::endl;

                    RunTime.SetActiveSites(SITE_1);
                    BreakPointBeforeTest(testName, seqNameS);
                    if(doSimTraceCapture) {
                        TIME.Wait(5);
                        LTXC::Core::TesterBusIf().enableLog();
                    }
                    SEQ.Start (seqNameS);
                    seqTimedOut = SEQ.Wait();
                    CHECK(!seqTimedOut);
                    SEQ.Stop();
                    if(doSimTraceCapture) {
                        LTXC::Core::TesterBusIf().disableLog();
                    }
                    BreakPointAfterTest(testName, seqNameS, seqTimedOut);
                    RunTime.SetActiveSites(savedActiveSites);

                    //--------------------------------------------------------------------------
                    // Check the results for loaded sites
                    {
                        SitesContext sitesContext(LOADED_SITES_TYPE);

                        getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                        CHECK_EQUAL( DIGITAL_DRV_MODE_OFF,  getDrvMode[SITE_1] ); // should have changed
                        CHECK_EQUAL( DIGITAL_DRV_MODE_ON,   getDrvMode[SITE_2] ); // should not have changed
                        CHECK_EQUAL( DIGITAL_DRV_MODE_ON,   getDrvMode[SITE_3] ); // should not have changed

                        //--------------------------------------------------------------------------
                        // Initialize to a known state
                        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
                        getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                        CHECK_EQUAL( DIGITAL_DRV_MODE_ON, getDrvMode );
                    }
                }

                //--------------------------------------------------------------------------
                if(site2Enabled) {
                    std::cout << "  - Run the sequence with only SITE_2 active" << std::endl;
                    RunTime.SetActiveSites(SITE_2);
                    BreakPointBeforeTest(testName, seqNameS);
                    if(doSimTraceCapture) {
                        TIME.Wait(5);
                        LTXC::Core::TesterBusIf().enableLog();
                    }
                    SEQ.Start (seqNameS);
                    seqTimedOut = SEQ.Wait();
                    CHECK(!seqTimedOut);
                    SEQ.Stop();
                    if(doSimTraceCapture) {
                        LTXC::Core::TesterBusIf().disableLog();
                    }
                    BreakPointAfterTest(testName, seqNameS, seqTimedOut);
                    RunTime.SetActiveSites(savedActiveSites);

                    //--------------------------------------------------------------------------
                    // Check the results for loaded sites
                    {
                        SitesContext sitesContext(LOADED_SITES_TYPE);

                        getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                        CHECK_EQUAL( DIGITAL_DRV_MODE_ON,   getDrvMode[SITE_1] ); // should not have changed
                        CHECK_EQUAL( DIGITAL_DRV_MODE_LOW,  getDrvMode[SITE_2] ); // should have changed
                        CHECK_EQUAL( DIGITAL_DRV_MODE_ON,   getDrvMode[SITE_3] ); // should not have changed

                        //--------------------------------------------------------------------------
                        // Initialize to a known state
                        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
                        getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                        CHECK_EQUAL( DIGITAL_DRV_MODE_ON, getDrvMode );
                    }
                }

                //--------------------------------------------------------------------------
                if(site3Enabled) {
                    std::cout << "  - Run the sequence with only SITE_3 active" << std::endl;
                    RunTime.SetActiveSites(SITE_3);
                    BreakPointBeforeTest(testName, seqNameS);
                    if(doSimTraceCapture) {
                        TIME.Wait(5);
                        LTXC::Core::TesterBusIf().enableLog();
                    }
                    SEQ.Start (seqNameS);
                    seqTimedOut = SEQ.Wait();
                    CHECK(!seqTimedOut);
                    SEQ.Stop();
                    if(doSimTraceCapture) {
                        LTXC::Core::TesterBusIf().disableLog();
                        TIME.Wait(5);
                    }
                    BreakPointAfterTest(testName, seqNameS, seqTimedOut);
                    RunTime.SetActiveSites(savedActiveSites);

                    //--------------------------------------------------------------------------
                    // Check the results for loaded sites
                    {
                        SitesContext sitesContext(LOADED_SITES_TYPE);

                        getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                        CHECK_EQUAL( DIGITAL_DRV_MODE_ON,   getDrvMode[SITE_1] ); // should not have changed
                        CHECK_EQUAL( DIGITAL_DRV_MODE_ON,   getDrvMode[SITE_2] ); // should not have changed
                        CHECK_EQUAL( DIGITAL_DRV_MODE_HIGH, getDrvMode[SITE_3] ); // should have changed

                        //--------------------------------------------------------------------------
                        // Initialize to a known state
                        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
                        getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                        CHECK_EQUAL( DIGITAL_DRV_MODE_ON, getDrvMode );
                    }
                }
            }
        }
    }

    //--------------------------------------------------------------------------
    // cleanup
    //--------------------------------------------------------------------------
    RunTime.SetActiveSites(savedActiveSites);
    DIGITAL.Disconnect(patPins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
}

//----------------------------------------------------------------------------
TEST(HwmsOffDrvModeFlagDisabledSitesTests)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;

    UnitTestSetupObjects setupObjects("TestGroupHwmsOff", "Mask1", "Levels1", "PatternSetupHwmsOff");
    CHECK(setupObjects.Valid());

    //---------------------------------------------------
    BoolM flagTimeoutStatusM;
    BoolM flagValueM;
    BoolS seqTimedOut;
    DigitalDrvModeM1D getDrvMode;
    DigitalPatternStatusM patternStatusM;
    Sites savedActiveSites = ActiveSites;
    StringS seqNameS;
    TMResultM resultM;

    SEQ.DeleteAll(); // delete all existing data sequences
    SEQ.SetTimeout(0.5);
    DIGITAL.Connect(patPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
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

        SEQ.BeginRecording ("DrvModeLo_ClearCpuFlag");
        {
            // Set driver low, and clear CPU flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        }
        SEQ.EndRecording ();
    
        SEQ.BeginRecording ("DrvModeHi_ClearF1Flag");
        {
            // Set driver high, and clear F1 flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_HIGH);
            DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        }
        SEQ.EndRecording ();

        SEQ.BeginRecording ("DrvModeLo_ClearF2Flag");
        {
            // Set driver low, and clear F2 flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
            DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        }
        SEQ.EndRecording ();

        SEQ.BeginRecording ("DrvModeOn_ClearF3Flag");
        {
            // Set driver ON (needs pattern first), and clear F3 flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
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

                //--------------------------------------------------------------------------
                // Initialize to a known state with loaded sites
                {
                    SitesContext sitesContext(LOADED_SITES_TYPE);

                    DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                    DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
                    getDrvMode = DIGITAL.GetDriveMode(drvModePins);
                    CHECK_EQUAL( DIGITAL_DRV_MODE_ON, getDrvMode );
                }

                //---------------------------------------------------
                std::cout << "  - Start pattern burst \"PatHwmsOff.ST_DrvModeFlags\" with all sites active" << std::endl;

                BreakPointBeforeTest(testName, StringS("Before DIGITAL.StartPattern"));
                DIGITAL.StartPattern ("PatHwmsOff.ST_DrvModeFlags", 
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
                std::cout << "  - Set pattern to run in F1 loop and drive low" << std::endl;

                RunTime.SetActiveSites(SITE_1);

                seqNameS = "DrvModeLo_ClearCpuFlag";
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
                std::cout << "  - Set pattern to run in F2 loop and drive high" << std::endl;
                seqNameS = "DrvModeHi_ClearF1Flag";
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
                std::cout << "  - Set pattern to run in F3 loop and drive low" << std::endl;
                seqNameS = "DrvModeLo_ClearF2Flag";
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
                std::cout << "  - Set pattern to exit F3 loop, drive on, pattern is idle, and had no fails" << std::endl;
                seqNameS = "DrvModeOn_ClearF3Flag";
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
    DIGITAL.Disconnect(patPins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
}

//----------------------------------------------------------------------------
TEST(SimpleHwmsOnBurstTest)
{
    if(!isOnTester)
        return;

    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;

    UnitTestSetupObjects setupObjects("TestGroupHwmsOn", "Mask1", "Levels1", "PatternSetupHwmsOn");
    CHECK(setupObjects.Valid());

    //---------------------------------------------------
    TMResultM resultM;

    DIGITAL.Connect(patPins, DIGITAL_DCL_TO_DUT); // Connect the pins before tes
    DIGITAL.SetTimeout(2);

    resultM = DIGITAL.TestPattern ("PatHwmsOn.ST_Func", DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
    
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "BinFail", UTL_VOID,
                    RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = "
                 << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                 << ".  Expected = TM_PASS" << endl;
        }
    }

    int32 expCycleCount(44);
    int32 cycleCount = getTotalCycleCountFunc(patPins, expCycleCount);
    CHECK(cycleCount == expCycleCount);
    if (cycleCount != expCycleCount) {
        cout << "Normal burst (TestPattern) cycle count = " << cycleCount
             << ".  Expected = " << expCycleCount << endl;
    }
    BreakPointAfterTest(testName, StringS("TestPattern(\"PatHwmsOff.ST_Func\")"), (resultM != TM_PASS));

    DIGITAL.Disconnect(patPins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
}

//----------------------------------------------------------------------------
TEST(HwmsOnDrvModeFlagTests)
{
    if(!isOnTester)
        return;

    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    if(tm.Skip())
        return;

    UnitTestSetupObjects setupObjects("TestGroupHwmsOn", "Mask1", "Levels1", "PatternSetupHwmsOn");
    CHECK(setupObjects.Valid());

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
    DIGITAL.Connect(patPins, DIGITAL_DCL_TO_DUT);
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

    StringS1D seqNames_DrvModeLo_ClearCpuFlag(3);
    StringS1D seqNames_DrvModeHi_ClearF1Flag(3);
    StringS1D seqNames_DrvModeLo_ClearF2Flag(3);
    StringS1D seqNames_DrvModeOn_ClearF3Flag(3);

    for(UnsignedS bucket(0); bucket<3; ++bucket) {
        Sites bucketSites = sitesVec[bucket];
        if (bucketSites.GetNumSites() == 0) continue;

        std::cout << "  Begin recording for site bucket " <<  bucket << ", bucketSites = " << bucketSites << std::endl;
        RunTime.SetActiveSites(bucketSites);

        seqNameS = "DrvModeLo_ClearCpuFlag" + bucket;
        seqNames_DrvModeLo_ClearCpuFlag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // Set driver low, and clear CPU flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        }
        SEQ.EndRecording ();

        seqNameS = "DrvModeHi_ClearF1Flag" + bucket;
        seqNames_DrvModeHi_ClearF1Flag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // Set driver high, and clear F1 flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_HIGH);
            DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        }
        SEQ.EndRecording ();

        seqNameS = "DrvModeLo_ClearF2Flag" + bucket;
        seqNames_DrvModeLo_ClearF2Flag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // Set driver low, and clear F2 flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
            DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        }
        SEQ.EndRecording ();

        seqNameS = "DrvModeOn_ClearF3Flag" + bucket;
        seqNames_DrvModeOn_ClearF3Flag[bucket] = seqNameS;
        SEQ.BeginRecording (seqNameS);
        {
            // Set driver ON (needs pattern first), and clear F3 flag
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
            DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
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
        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
        DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);

        BreakPointBeforeTest(testName, testMsgS);

        //---------------------------------------------------
        std::cout << "    - Start pattern burst \"PatHwmsOn.ST_DrvModeFlags\"" << std::endl;
        DIGITAL.StartPattern ("PatHwmsOn.ST_DrvModeFlags", 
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
            testMsgS = "    - Advance to run in F1 loop with drive low\n";
            std::cout << testMsgS;

            if(useDataSeq) {
                seqNameS = seqNames_DrvModeLo_ClearCpuFlag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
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
            testMsgS = "    - Advance to run in F2 loop with drive high\n";
            std::cout << testMsgS;

            RunTime.SetActiveSites(bucketSites);
            if(useDataSeq) {
                seqNameS = seqNames_DrvModeHi_ClearF1Flag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_HIGH);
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
            testMsgS = "    - Advance to run in F3 loop with drive low\n";
            std::cout << testMsgS;

            RunTime.SetActiveSites(bucketSites);
            if(useDataSeq) {
                seqNameS = seqNames_DrvModeLo_ClearF2Flag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_LOW);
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
            testMsgS = "    - Advance to exit F3 loop with drive on and pattern idle\n";
            std::cout << testMsgS;

            RunTime.SetActiveSites(bucketSites);
            if(useDataSeq) {
                seqNameS = seqNames_DrvModeOn_ClearF3Flag[bucket];
                SEQ.Start (seqNameS);
                BreakPointAfterTest(testName, StringS("After SEQ.Start(" + seqNameS + ")"));
                seqTimedOut = SEQ.Wait();
                CHECK(!seqTimedOut);
                BreakPointAfterTest(testName, StringS("After SEQ.Wait()", seqTimedOut));
                SEQ.Stop();
            }
            else {
                DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_PATTERN);
                DIGITAL.SetDriveMode (drvModePins, DIGITAL_DRV_MODE_ON);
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
    DIGITAL.Disconnect(patPins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
}
