#include <TestProg.hxx> // for EV_CURTP
#include <UTL_ModelInterface.h> // for UTL_SyncReference_AllocationReport

#include <UnisonDriver.h>
#include <unit_test/LtxUtso.h>
#include <iostream>
#include <fstream>
#include <EVO_SyncReference.hxx>

namespace {

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    // Copied from /vobs/idrivers/common/UTLSyncReference.cpp
    unsigned int SHMEM_BIT_2 = 0x00000004; // - the pattern sync ref resolve process
    unsigned int SHMEM_BIT_3 = 0x00000008; // - main folder creation
    unsigned int SHMEM_BIT_4 = 0x00000010; // - rf folder creation
    unsigned int SHMEM_BIT_5 = 0x00000020; // - folder registration
    unsigned int SHMEM_BIT_6 = 0x00000040; // - folder allocation
    unsigned int SHMEM_BIT_7 = 0x00000080; // - pattern sync ref results
    unsigned int SHMEM_BIT_8 = 0x00000100; // - available pattern triggers
    unsigned int SHMEM_BIT_9 = 0x00000200; // - allocation reports

    unsigned int SHMEM_ALLOCATION = SHMEM_BIT_2|SHMEM_BIT_3|SHMEM_BIT_5|SHMEM_BIT_6|SHMEM_BIT_7|SHMEM_BIT_8|SHMEM_BIT_9;
    unsigned int SHMEM_ALLOCATION_REPORT = SHMEM_BIT_9;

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
        std::cout << std::endl << "CheckReport(" << syncRefName << ", " << testName << ")" << std::endl << std::endl;

        IMPORT_UT_CONTEXT();

        BaseSymbol *baseSymbol(TR_FindSymbol(syncRefName));
        CHECK(baseSymbol != NULL);
        if(baseSymbol == NULL)
            return;

        EVO_SyncReference *syncReference((EVO_SyncReference *) baseSymbol);

        CHECK(syncReference->LineAllocationReport()    == true);
        CHECK(UTL_SyncReference_PatternTriggerReport(GetOnStartSubFlowName()) == true);
    }
}

//----------------------------------------------------------------------------
TEST(SyncTableBad_TooManyGX1BoardLines_PinType)
{
    TestMsg tm(TestName(__PRETTY_FUNCTION__));

    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << "  Testing SyncTableBad_TooManyGX1BoardLines_PinType" << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;

    // Verify SyncRef allocation exception for SyncType:Pin SyncRows that
    // exceed the maximum number of board lines.
    //
    SystemInit si;
    {
        // Shmem shmem(SHMEM_ALLOCATION);
        UnitTestSetupObjects setupObjects("SyncTableBad_TooManyGX1BoardLines_PinType"); // expect error message and allocation report in DataViewer
        CHECK(setupObjects.Valid());
    }
}

//----------------------------------------------------------------------------
TEST(SyncTableBad_TooManyGX1BoardLines_MixPinTypePatType)
{
    TestMsg tm(TestName(__PRETTY_FUNCTION__));

    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << "  Testing SyncTableBad_TooManyGX1BoardLines_MixPinTypePatType" << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;

    // Verify SyncRef allocation exceptions for a mix of SyncType:Pin and SyncType:Pattern SyncRows that
    // exceed the maximum number of board lines.
    //
    SystemInit si;
    {
        // Shmem shmem(SHMEM_ALLOCATION);
        UnitTestSetupObjects setupObjects("PatternSetupBad_TooManyGX1BoardLines_MixPinTypePatType", "SyncTableBad_TooManyGX1BoardLines_MixPinTypePatType"); // expect no error message
        CHECK(setupObjects.Valid());
        //CheckReport("SyncTableBad_TooManyGX1BoardLines_MixPinTypePatType", "entry");

        DIGITAL.ConnectSyncRefs("PatternGX1_1_HWMS"); // expect error message and allocation report in DataViewer

        DIGITAL.DisconnectSyncRefs();
        //CheckReport("SyncTableBad_TooManyGX1BoardLines_MixPinTypePatType", "After DIGITAL.DisconnectSyncRefs"); // expect no error message
    }
}

//----------------------------------------------------------------------------
TEST(SyncTableBad_TooManyGX1BoardLines_PatType_HWMS)
{
    TestMsg tm(TestName(__PRETTY_FUNCTION__));

    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << "  Testing SyncTableBad_TooManyGX1BoardLines_PatType_HWMS" << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;

    // Verify SyncRef allocation exceptions for SyncType:Pattern SyncRows that
    // exceed the maximum number of board lines.
    //
    SystemInit si;
    {
        // Shmem shmem(SHMEM_ALLOCATION);
        UnitTestSetupObjects setupObjects("PatternSetupBad_TooManyGX1BoardLines_PatType_HWMS", "SyncTableBad_TooManyGX1BoardLines_PatType_HWMS"); // expect no error message
        CHECK(setupObjects.Valid());
        CheckReport("SyncTableBad_TooManyGX1BoardLines_PatType_HWMS", "entry");

        DIGITAL.ConnectSyncRefs("PatternGX1_2"); // expect no error message
        CheckReport("SyncTableBad_TooManyGX1BoardLines_PatType_HWMS", "After DIGITAL.ConnectSyncRefs(PatternGX1_2)");

        DIGITAL.DisconnectSyncRefs();

        DIGITAL.ConnectSyncRefs("PatternGX1_2_HWMS"); // expect error message and allocation report in DataViewer

        DIGITAL.DisconnectSyncRefs(); // expect no error message
        CheckReport("SyncTableBad_TooManyGX1BoardLines_PatType_HWMS", "After DIGITAL.DisconnectSyncRefs()");
    }
}

//----------------------------------------------------------------------------
TEST(SyncTableBad_TooManyGX1BoardLines_PinType_Slot0_OK_Slot1_Bad)
{
    TestMsg tm(TestName(__PRETTY_FUNCTION__));

    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << "  Testing SyncTableBad_TooManyGX1BoardLines_PinType_Slot0_OK_Slot1_Bad" << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;

    // Verify SyncRef has No allocation exceptions for SyncType:Pin SyncRows that
    // do not exceed exceed the maximum number of board lines for one slot

    // Verify SyncRef HAS allocation exceptions for SyncType:Pin SyncRows that
    // do exceed exceed the maximum number of board lines for another slot
    //
    SystemInit si;
    {
        // Shmem shmem(SHMEM_ALLOCATION);
        UnitTestSetupObjects setupObjects("SyncTableBad_TooManyGX1BoardLines_PinType_Slot0_OK_Slot1_Bad"); // expect error message and allocation report in DataViewer
        CHECK(setupObjects.Valid());
    }
}

//----------------------------------------------------------------------------
TEST(SyncTableBad_TooManySystemLines)
{
    TestMsg tm(TestName(__PRETTY_FUNCTION__));

    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << "  Testing SyncTableBad_TooManySystemLines" << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;

    // Verify SyncRef allocation exceptions for excessive System line allocations
    //

    SystemInit si;
    {
        // Shmem shmem(SHMEM_ALLOCATION);
        UnitTestSetupObjects setupObjects("SyncTableBad_TooManySystemLines"); // expect error message and allocation report in DataViewer
        CHECK(setupObjects.Valid());
    }
}

//----------------------------------------------------------------------------
TEST(SyncTableBad_TooManyD96BoardLines_PinType)
{
    TestMsg tm(TestName(__PRETTY_FUNCTION__));

    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << "  Testing SyncTableBad_TooManyD96BoardLines_PinType" << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;

    SystemInit si;
    {
        // Shmem shmem(SHMEM_ALLOCATION);
        UnitTestSetupObjects setupObjects("SyncTableBad_TooManyD96BoardLines_PinType"); // expect error message and allocation report in DataViewer
        CHECK(setupObjects.Valid());
    }
}
