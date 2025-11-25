#include <TestProg.hxx> // for EV_CURTP
#include <UTL_ModelInterface.h> // for UTL_SyncReference_AllocationReport

#include <UnisonDriver.h>
#include <unit_test/LtxUtso.h>
#include <iostream>
#include <fstream>
#include <EVO_SyncReference.hxx>

namespace {

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    bool skip_redirect(false);
    bool skip_check(false);

    // Copied from /vobs/idrivers/common/UTLSyncReference.cpp
    unsigned int SHMEM_BIT_2 = 0x00000004; // - the pattern sync ref resolve process
    unsigned int SHMEM_BIT_3 = 0x00000008; // - main folder creation
    unsigned int SHMEM_BIT_4 = 0x00000010; // - rf folder creation
    unsigned int SHMEM_BIT_5 = 0x00000020; // - folder registration
    unsigned int SHMEM_BIT_6 = 0x00000040; // - folder allocation
    unsigned int SHMEM_BIT_7 = 0x00000080; // - pattern sync ref results
    unsigned int SHMEM_BIT_8 = 0x00000100; // - available pattern triggers
    unsigned int SHMEM_BIT_9 = 0x00000200; // - allocation reports

    unsigned int SHMEM_RF         = SHMEM_BIT_4;
    unsigned int SHMEM_REPORT     = SHMEM_BIT_9;
    unsigned int SHMEM_REPORT_RF  = SHMEM_BIT_9|SHMEM_BIT_4;
    unsigned int SHMEM_ALLOCATION = SHMEM_BIT_2|SHMEM_BIT_3|SHMEM_BIT_5|SHMEM_BIT_6|SHMEM_BIT_7|SHMEM_BIT_8;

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
    class TestMsg 
    {
    private:
        const std::string _test;

    public:
        TestMsg(const std::string &test) : _test(test) 
        {
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _test << ")" << std::endl;
            std::cout << std::endl;
        }

        ~TestMsg() 
        {
            std::cout << std::endl;
            std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
            std::cout << "-----------------------------" << std::endl;
        }
    };

    //--------------------------------------------------------------------------
    class Shmem
    {
    public:
        // Enable shmem
        Shmem(unsigned int bits)
        {
            std::stringstream shmemCmd;
            shmemCmd << "shmem +C" << tr_sp->tcid << " bits SyncReference 0x" << std::hex << bits;
            system (shmemCmd.str().c_str());
        }

        // Disable shmem
        ~Shmem()
        {
            std::stringstream shmemCmd;
            shmemCmd << "shmem +C" << tr_sp->tcid << " bits SyncReference 0";
            system (shmemCmd.str().c_str());
        }
    };

    //--------------------------------------------------------------------------
    class SystemInit
    {
    public:

        SystemInit()
        {
            UTL_SyncReference_ChangeNotifyResolver(-1);
            UTL_SyncReference_GlobalResolve ();
        }

        ~SystemInit()
        {
            dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
        }
    };

    //--------------------------------------------------------------------------
    class RedirectCout
    {
    public:
        RedirectCout(const char* outFile)
        {
            fileOFS.open (outFile);
            backupSB = std::cout.rdbuf();
            std::streambuf *fileSB = fileOFS.rdbuf();
            std::cout.rdbuf(fileSB);
        }
        ~RedirectCout()
        {
            std::cout.rdbuf(backupSB);
            fileOFS.close();
        }
    private:
        std::streambuf *backupSB;
        std::ofstream fileOFS;
    };

    StringS GetOnStartSubFlowName()
    {
        const char* onStartSubFlowName(NULL);
        EVO_Flow *activeNewFlow = (EVO_Flow *) EV_CURTP -> GetActiveNewFlow ();
        if(activeNewFlow != NULL) {
            EVO_SubFlow* onStartSubFlow = activeNewFlow-> GetEntryPoint((evo_flow_entry_point)(EVOF_ON_START));
            if(onStartSubFlow != NULL) { 
                onStartSubFlowName = onStartSubFlow->GetName();
            }
        }
        return UTL::StringS(onStartSubFlowName);
    }

    //--------------------------------------------------------------------------
    void CheckReport(const char* syncRefName, const char* testName)
    {
        IMPORT_UT_CONTEXT();

        std::cout << "------------ CheckReport(" << syncRefName << ", " << testName << ")" << std::endl;

        BaseSymbol *baseSymbol(TR_FindSymbol(syncRefName));
        CHECK(baseSymbol != NULL);
        if(baseSymbol == NULL)
            return;

        EVO_SyncReference *syncReference((EVO_SyncReference *) baseSymbol);

        // For debugging just run the report without redirecting to file and/or checking gold file.
        bool skipRedirect = (!!::getenv("SKIP_REDIRECT")) || (skip_redirect);
        bool skipCheck    = (!!::getenv("SKIP_CHECK"))    || (skip_check);

        std::stringstream reportName, goldName;
        reportName << "ResourceReport_" << syncRefName << "_" << testName << ".txt";
        goldName << reportName.str() << ".gold";

        if(!skipRedirect) {
            // SyncReference AllocationReport report uses std::cout and is checked by this unit test.
            // RedirectCout constructor will re-direct cout to a file.
            // RedirectCout destructor will restore cout.
            RedirectCout rco(reportName.str().c_str());

            CHECK(syncReference->ExecPrep() == true);
            CHECK(syncReference->LineAllocationReport()    == true);
            CHECK(UTL_SyncReference_PatternTriggerReport(GetOnStartSubFlowName()) == true);
        }
        else {
            CHECK(syncReference->ExecPrep() == true);
            CHECK(syncReference->LineAllocationReport()    == true);
            CHECK(UTL_SyncReference_PatternTriggerReport(GetOnStartSubFlowName()) == true);
        }

        if(skipRedirect || skipCheck)
            return;

        // Check that the files match
        std::stringstream cmd;
        cmd << "diff -q " << reportName.str().c_str() << " " << goldName.str().c_str();
        CHECK(system(cmd.str().c_str()) == 0);
    }

}

//----------------------------------------------------------------------------
TEST(SyncRefResource)
{
    TestMsg tm(TestName(__PRETTY_FUNCTION__));

    {
        std::cout << "--------------------------------------------------" << std::endl;
        std::cout << "  Testing SyncTableD96PinToMany" << std::endl;
        std::cout << "--------------------------------------------------" << std::endl;

        // Verify resource reports for SyncRefs with shared and non-shared source pins
        //
        SystemInit si;

        // Shmem shmem(SHMEM_REPORT);
        // Shmem shmem(SHMEM_ALLOCATION);
        // Shmem shmem(SHMEM_ALLOCATION|SHMEM_REPORT);
        
        CheckReport("SyncTableD96PinToMany", "entry");

        // ----------------------------------------------------
        // UTL_GetSyncRefSourceLine
        // ----------------------------------------------------

        // Need to call Execute for these methods
        UnitTestSetupObjects setupObjects("SyncTableD96PinToMany");
        CHECK(setupObjects.Valid());

        bool rval;

        PinML srcPinML("PinD96_Slot1_1_Slot2_1");
        UTL::IntM1D srcLine(srcPinML.GetNumPins());
        UTL::IntM1D srcCrate(srcPinML.GetNumPins());

        StringS SyncRowD96PinToMany2S("SyncRowD96PinToMany2");

        srcLine = 111;
        rval = UTL_GetSyncRefSourceLine(SyncRowD96PinToMany2S, srcPinML, srcLine);
        CHECK(rval);
        
        cout << "UTL_GetSyncRefSourceLine(" << SyncRowD96PinToMany2S
             << std::endl
             << "  PinML= " << srcPinML
             << std::endl
             << "  srcLine)"
             << std::endl
             << "  srcLine= " << srcLine
             << std::endl << std::endl;

        srcLine = 222;

        rval = UTL_GetSyncRefGDTLine(SyncRowD96PinToMany2S, srcPinML, srcCrate, srcLine);
        CHECK(rval);
        CHECK_EQUAL(-1, srcCrate);
        
        cout << "UTL_GetSyncRefGDTLine(" << SyncRowD96PinToMany2S
             << std::endl
             << "  PinML= " << srcPinML
             << std::endl
             << "  crate"
             << std::endl
             << "  srcLine)"
             << std::endl
             << "  crate= " << srcCrate
             << "  srcLine= " << srcLine
             << std::endl << std::endl;


        // ----------------------------------------------------
        // UTL_GetSyncRefDestinationLine
        // ----------------------------------------------------
        PinML destPinML("PinGroupMwPins");
        UTL::IntM1D destLine(destPinML.GetNumPins());
        UTL::IntM1D destCrate(destPinML.GetNumPins());

        destLine = 333;
        rval = UTL_GetSyncRefDestinationLine(SyncRowD96PinToMany2S, destPinML, destLine);
        CHECK(rval);
        
        cout << "UTL_GetSyncRefDestinationLine(" << SyncRowD96PinToMany2S
             << std::endl
             << "  PinML= " << destPinML
             << std::endl
             << "  destLine)"
             << std::endl
             << "  destLine= " << destLine
             << std::endl << std::endl;


        destLine = 444;
        rval = UTL_GetSyncRefGDTLine(SyncRowD96PinToMany2S, destPinML, destCrate, destLine);
        CHECK(rval);
        CHECK_EQUAL(-1, destCrate);

        cout << "UTL_GetSyncRefGDTLine(" << SyncRowD96PinToMany2S
             << std::endl
             << "  PinML= " << destPinML
             << std::endl
             << "  crate"
             << std::endl
             << "  destLine)"
             << std::endl
             << "  crate= " << destCrate
             << "  destLine= " << destLine
             << std::endl << std::endl;
    }
    {
        std::cout << "--------------------------------------------------" << std::endl;
        std::cout << "  Testing SyncTableD96PatToMany" << std::endl;
        std::cout << "--------------------------------------------------" << std::endl;

        // Verify resource reports for SyncType:Pattern SyncRefs
        // before and after ConnectSyncRefs and after DisconnectSyncRefs
        //
        SystemInit si;

        // Shmem shmem(SHMEM_REPORT);
        // Shmem shmem(SHMEM_ALLOCATION);

        CheckReport("SyncTableD96PatToMany", "entry");

        UnitTestSetupObjects setupObjects("PatternSetupD96PatToMany", "SyncTableD96PatToMany");
        CHECK(setupObjects.Valid());

        DIGITAL.ConnectSyncRefs("PatternD96_PatTrig_D96PatToMany");
        CheckReport("SyncTableD96PatToMany", "after_ConnectSyncRefs");

        bool rval;
        IntS patTrigLine;
        IntS crate;
        StringS SyncRowD96PatToMany2S("SyncRowD96PatToMany2");
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            UTL::SITE site(*siteIter);

            patTrigLine = site*11;
            rval = UTL_GetSyncRefGDTSourceLineForPatternTrigger(SyncRowD96PatToMany2S, site, crate, patTrigLine);
            CHECK(rval);
            CHECK_EQUAL(-1, crate);
            
            cout << "UTL_GetSyncRefGDTSourceLineForPatternTrigger(" << SyncRowD96PatToMany2S
                 << "  site=" << site
                 << "  crate"
                 << "  patTrigLine)"
                 << std::endl
                 << "  crate = " << crate
                 << "  patTrigLine = " << patTrigLine
                 << std::endl << std::endl;
        }
        DIGITAL.DisconnectSyncRefs();
        CheckReport("SyncTableD96PatToMany", "after_DisconnectSyncRefs");
    }

    {
        std::cout << "--------------------------------------------------" << std::endl;
        std::cout << "  Testing SyncTableD96PinToManyD96PatToMany" << std::endl;
        std::cout << "--------------------------------------------------" << std::endl;

        // Verify resource reports for a mix of SyncType:Pin and SyncType:Pattern SyncRows
        // before and after ConnectSyncRefs and after DisconnectSyncRefs
        //
        SystemInit si;

        // Shmem shmem(SHMEM_REPORT);
        // Shmem shmem(SHMEM_ALLOCATION);

        CheckReport("SyncTableD96PinToManyD96PatToMany", "entry");
    }

    {
        SystemInit si;

        // Shmem shmem(SHMEM_REPORT);
        // Shmem shmem(SHMEM_ALLOCATION);

        UnitTestSetupObjects setupObjects("PatternSetupD96PinToManyD96PatToMany", "SyncTableD96PinToManyD96PatToMany");
        CHECK(setupObjects.Valid());

        DIGITAL.ConnectSyncRefs("PatternD96_PatTrig_D96PinToManyD96PatToMany");
        CheckReport("SyncTableD96PinToManyD96PatToMany", "after_ConnectSyncRefs");

        DIGITAL.DisconnectSyncRefs();
        CheckReport("SyncTableD96PinToManyD96PatToMany", "after_DisconnectSyncRefs");
    }

    {
        std::cout << "--------------------------------------------------" << std::endl;
        std::cout << "  Testing SyncTableSysTrgSdu" << std::endl;
        std::cout << "--------------------------------------------------" << std::endl;

        // Verify resource reports for a mix of shared and non-shared SyncRef source pins of different pin types.
        //
        SystemInit si;

        // Shmem shmem(SHMEM_REPORT);
        // Shmem shmem(SHMEM_ALLOCATION);

        CheckReport("SyncTableSysTrgSdu", "entry");
    }

    {
        std::cout << "--------------------------------------------------" << std::endl;
        std::cout << "  Testing SyncTableRF" << std::endl;
        std::cout << "--------------------------------------------------" << std::endl;

        // Verify resource reports for a mix of SyncType:Pin and SyncType:Pattern SyncRows
        // with RF Source Pins and RF and other PinType Destination Pins using a GX1 pattern
        // before and after RF.Prepare/ConnectSyncRefs and after DisconnectSyncRefs/RF.DeleteSetup
        //
        SystemInit si;

        // Shmem shmem(SHMEM_RF);
        // Shmem shmem(SHMEM_REPORT);
        // Shmem shmem(0xffffffff); // FIXME Shmem shmem(SHMEM_REPORT_RF);
        // Shmem shmem(SHMEM_ALLOCATION);

        CheckReport("SyncTableRF", "entry");

        UnitTestSetupObjects setupObjects("PatternSetupRF", "SyncTableRF");
        CHECK(setupObjects.Valid());

        // FIXME remove UTL_RF_SETUP_MANAGER* rFSetupManager(UTL_RF_SETUP_MANAGER::GetRFSetupManager());

        double level = -40.0;
        double frequency = 1e9;

        PinM SrcPin1("PinRF_Slot0_1_Slot0_5");
        PinM MsrPin1("PinRF_Slot0_3_Slot0_7");

        RF.DefineSetup("Setup1", SrcPin1, RF_SOURCE_MOD, RF_GEN_SPLIT);
        RF.DefineSetup("Setup1", MsrPin1, RF_MEASURE);
        RF.ResolveSetup("Setup1");

        RF.SetSource(SrcPin1, level, frequency);
        RF.DefineWaveform("sine", SrcPin1, 100e6, 0.0, RF_MODULATION_I_Q);
        FloatM1D wave(100);
        RF.LoadWaveform("sine", wave, wave, RF_TONE_1);
        FloatM2D mrk(1,1,1);
        RF.LoadAWGMarkers("sine", SrcPin1, mrk, true, RF_MODULATION_I);
        RF.EnableAWGMarker(SrcPin1, DSP_MARKER_1, RF_MODULATION_I);
        RF.SelectWaveform("sine", SrcPin1, RF_MODULATION_I_Q);
        RF.SetMeasure(MsrPin1, RF_SCALAR, level, frequency, 3e3);

        RF.ConnectTrigger(SrcPin1, DSP_TRIGGER_MARKER_1, "SyncRowRFToRFSYS", RF_MODULATION_I, RF_TONE_1);
        RF.ConnectTrigger(MsrPin1, DSP_TRIGGER_START,    "SyncRowRFToRFSYS");

        RF.Prepare();

        DIGITAL.ConnectSyncRefs("PatternGX1_RF_PatTrig");
        
        CheckReport("SyncTableRF", "after_Prepare_and_ConnectSyncRefs");

        bool rval;
        IntS patTrigLine;
        StringS SyncRowGX1PatToRFSYSS("SyncRowGX1PatToRFSYS");
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            UTL::SITE site(*siteIter);

            patTrigLine = site*11;
            IntS crate;
            rval = UTL_GetSyncRefGDTSourceLineForPatternTrigger(SyncRowGX1PatToRFSYSS, site, crate, patTrigLine);
            CHECK(rval);
            CHECK_EQUAL(-1, crate);
            
            cout << "UTL_GetSyncRefGDTSourceLineForPatternTrigger(" << SyncRowGX1PatToRFSYSS
                 << "  site=" << site
                 << "  crate"
                 << "  patTrigLine)"
                 << std::endl
                 << "  crate = " << crate
                 << "  patTrigLine = " << patTrigLine
                 << std::endl << std::endl;
        }
        RF.DisconnectTrigger(SrcPin1, DSP_TRIGGER_MARKER_1, RF_MODULATION_I);
        RF.DisconnectTrigger(MsrPin1, DSP_TRIGGER_START);
        RF.DeleteSetup("Setup1");
        DIGITAL.DisconnectSyncRefs();

        CheckReport("SyncTableRF", "after_DisconnectSyncRefs_and_DeleteSetup");
    }

    {
        std::cout << "--------------------------------------------------" << std::endl;
        std::cout << "  Testing SyncTableGX1_HWMS" << std::endl;
        std::cout << "--------------------------------------------------" << std::endl;

        // Verify resource reports for SyncType:Pattern SyncRefs with HWMS pattern
        // before and after ConnectSyncRefs and after DisconnectSyncRefs
        //
        SystemInit si;

        // Shmem shmem(SHMEM_REPORT);
        // Shmem shmem(SHMEM_ALLOCATION);

        CheckReport("SyncTableGX1_HWMS", "entry");

        UnitTestSetupObjects setupObjects("PatternSetupGX1_HWMS", "SyncTableGX1_HWMS");
        CHECK(setupObjects.Valid());

        DIGITAL.ConnectSyncRefs("PatternGX1_PatTrig_HWMS");
        CheckReport("SyncTableGX1_HWMS", "after_ConnectSyncRefs");

        bool rval;
        IntS patTrigLine;
        IntS crate;

        for(int row(0); row <= 1; ++row) {

            // ----------------------------------------------------
            // UTL_GetSyncRefGDTSourceLineForPatternTrigger
            // ----------------------------------------------------

            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                UTL::SITE site(*siteIter);
            
                std::ostringstream syncRowStr;
                syncRowStr << "SyncRowGX1Pat_" << row;
                StringS syncRowStrS(syncRowStr.str().c_str());

                patTrigLine = site*11;
                rval = UTL_GetSyncRefGDTSourceLineForPatternTrigger(syncRowStrS, site, crate, patTrigLine);
                CHECK(rval);
                CHECK_EQUAL(-1, crate);
                
                cout << "UTL_GetSyncRefGDTSourceLineForPatternTrigger(" << syncRowStrS
                     << "  site=" << site
                     << "  crate"
                     << "  patTrigLine)"
                     << std::endl
                     << "  crate = " << crate
                     << "  patTrigLine = " << patTrigLine
                     << std::endl << std::endl;
            }
        }
        std::vector<std::string> SrcPinNames = {"PinGX1_Slot0_0_Slot0_64", "PinGX1_Slot0_1_Slot0_65" };
        std::vector<std::string> DstPinNames = {"SysTrgIn_3_4",            "PinVis16_Slot1_1_Slot1_2" };
        for(int row(0); row <= 1; ++row) {
                
            // ----------------------------------------------------
            // UTL_GetSyncRefSourceLine
            // ----------------------------------------------------

            std::ostringstream syncRowStr;
            syncRowStr << "SyncRowGX1Pin_" << row;
            StringS syncRowStrS(syncRowStr.str().c_str());

            PinML srcPinML(SrcPinNames[row].c_str());
            UTL::IntM1D srcLine(srcPinML.GetNumPins());
            UTL::IntM1D srcCrate(srcPinML.GetNumPins());

            srcLine = (row+1)*11;
            rval = UTL_GetSyncRefSourceLine(syncRowStrS, srcPinML, srcLine);
            CHECK(rval);
            
            cout << "UTL_GetSyncRefSourceLine(" << syncRowStrS
                 << std::endl
                 << "  PinML= " << srcPinML
                 << std::endl
                 << "  srcLine)"
                 << std::endl
                 << "  srcLine= " << srcLine
                 << std::endl << std::endl;

            srcLine = (row+1)*111;
            rval = UTL_GetSyncRefGDTLine(syncRowStrS, srcPinML, srcCrate, srcLine);
            CHECK(rval);
            CHECK_EQUAL(-1, crate);
            
            cout << "UTL_GetSyncRefGDTLine(" << syncRowStrS
                 << std::endl
                 << "  PinML= " << srcPinML
                 << std::endl
                 << "  crate"
                 << "  srcLine)"
                 << std::endl
                 << "  crate = " << srcCrate
                 << "  srcLine= " << srcLine
                 << std::endl << std::endl;

            // ----------------------------------------------------
            // UTL_GetSyncRefDestinationLine
            // ----------------------------------------------------

            PinML destPinML(DstPinNames[row].c_str());
            UTL::IntM1D destLine(destPinML.GetNumPins());
            UTL::IntM1D destCrate(destPinML.GetNumPins());

            destLine = (row+1)*1111;
            rval = UTL_GetSyncRefDestinationLine(syncRowStrS, destPinML, destLine);
            CHECK(rval);
            
            cout << "UTL_GetSyncRefDestinationLine(" << syncRowStrS
                 << std::endl
                 << "  PinML= " << destPinML
                 << std::endl
                 << "  destLine)"
                 << std::endl
                 << "  destLine= " << destLine
                 << std::endl << std::endl;

            destLine = (row+1)*11111;
            rval = UTL_GetSyncRefGDTLine(syncRowStrS, destPinML, destCrate, destLine);
            CHECK(rval);
            CHECK_EQUAL(-1, crate);
            
            cout << "UTL_GetSyncRefGDTLine(" << syncRowStrS
                 << std::endl
                 << "  PinML= " << destPinML
                 << std::endl
                 << "  crate"
                 << "  destLine)"
                 << std::endl
                 << "  crate = " << destCrate
                 << "  destLine= " << destLine
                 << std::endl << std::endl;
        }
        DIGITAL.DisconnectSyncRefs();
        CheckReport("SyncTableGX1_HWMS", "after_DisconnectSyncRefs");
    }

    {
        std::cout << "--------------------------------------------------" << std::endl;
        std::cout << "  Testing SyncTableD96LongName8901234567890123456789012345678" << std::endl;
        std::cout << "--------------------------------------------------" << std::endl;

        // Verify resource reports for objects with long names
        //
        SystemInit si;

        // Shmem shmem(SHMEM_REPORT);
        // Shmem shmem(SHMEM_ALLOCATION);

        CheckReport("SyncTableD96LongName8901234567890123456789012345678", "entry");

        UnitTestSetupObjects setupObjects("PatternSetupD96LongName1234567890123456789012345678", "SyncTableD96LongName8901234567890123456789012345678");
        CHECK(setupObjects.Valid());

        DIGITAL.ConnectSyncRefs("PatternD96_PatTrig_LongName12345678901234567890123456789012345678");
        CheckReport("SyncTableD96LongName8901234567890123456789012345678", "after_ConnectSyncRefs");

        DIGITAL.DisconnectSyncRefs();
        CheckReport("SyncTableD96LongName8901234567890123456789012345678", "after_DisconnectSyncRefs");
    }

    {
        std::cout << "--------------------------------------------------" << std::endl;
        std::cout << "  Testing SyncTableSysTrig" << std::endl;
        std::cout << "--------------------------------------------------" << std::endl;

        // Verify resource reports for objects with multiple SysTrig pins
        //
        SystemInit si;

        // Shmem shmem(SHMEM_REPORT);
        // Shmem shmem(SHMEM_ALLOCATION);

        CheckReport("SyncTableSysTrig", "entry");
    }
}
