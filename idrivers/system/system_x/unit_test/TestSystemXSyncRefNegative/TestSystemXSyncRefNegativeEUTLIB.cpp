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
}

//----------------------------------------------------------------------------
TEST(SyncTableBad_TooManyBoardLines_SrcPin)
{
    TestMsg tm(TestName(__PRETTY_FUNCTION__));

    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << "  Testing SyncTableBad_TooManyBoardLines_SrcPin" << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;

    // Verify SyncRef allocation exception for SyncType:Pin SyncRows that
    // exceed the maximum number of board lines.
    //
    // SyncTableBad_TooManyBoardLines_SrcPin has 6 SyncType:Pin SyncRows
    // The Source pins are FX1 Slot_15 pins 0 to 11
    // Each FX1 slot can provide up to 8 trigger lines so the exception is caused by requesting 12 on slot 15
    // All of the destinations pins are the same 2 site pin so a total of 2 lines are used.
    // No system lines are required

    SystemInit si;
    {
        // Shmem shmem(SHMEM_ALLOCATION_REPORT);
        UnitTestSetupObjects setupObjects("SyncTableBad_TooManyBoardLines_SrcPin"); // expect error message and allocation report in DataViewer
        CHECK(setupObjects.Valid());
    }
}
