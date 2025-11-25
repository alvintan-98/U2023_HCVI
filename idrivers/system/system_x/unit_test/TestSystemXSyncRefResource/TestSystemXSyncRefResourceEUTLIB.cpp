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
        std::cout << "  Testing SyncTable_FXPinToOviOneCage" << std::endl;
        std::cout << "--------------------------------------------------" << std::endl;

        // Verify resource reports for SyncRefs with shared and non-shared source pins in a single cage
        //
        SystemInit si;

        // Shmem shmem(SHMEM_REPORT);
        // Shmem shmem(SHMEM_ALLOCATION|SHMEM_REPORT);
        
        CheckReport("SyncTable_FXPinToOviOneCage", "entry");
    }

    {
        std::cout << "--------------------------------------------------" << std::endl;
        std::cout << "  Testing SyncTable_FXPinToOviFourCage" << std::endl;
        std::cout << "--------------------------------------------------" << std::endl;

        // Verify resource reports for SyncRefs with shared and non-shared source pins in four cages
        //
        SystemInit si;

        // Shmem shmem(SHMEM_REPORT);
        // Shmem shmem(SHMEM_ALLOCATION|SHMEM_REPORT);

        CheckReport("SyncTable_FXPinToOviFourCage", "entry");
    }

    {
        std::cout << "--------------------------------------------------" << std::endl;
        std::cout << "  Testing SyncTable_FXPinToVarious" << std::endl;
        std::cout << "--------------------------------------------------" << std::endl;

        // Verify resource reports for SyncRefs with and without destination pins
        // and with GlobalFlag true and false.
        //
        SystemInit si;

        // Shmem shmem(SHMEM_REPORT);
        // Shmem shmem(SHMEM_ALLOCATION|SHMEM_REPORT);

        CheckReport("SyncTable_FXPinToVarious", "entry");
    }

    {
        std::cout << "--------------------------------------------------" << std::endl;
        std::cout << "  Testing SyncTable_SysTrig" << std::endl;
        std::cout << "--------------------------------------------------" << std::endl;

        // Verify resource reports for SyncRefs with SYSTRIG pins
        //
        SystemInit si;

        // Shmem shmem(SHMEM_REPORT);
        // Shmem shmem(SHMEM_ALLOCATION|SHMEM_REPORT);

        CheckReport("SyncTable_SysTrig", "entry");
    }
}


