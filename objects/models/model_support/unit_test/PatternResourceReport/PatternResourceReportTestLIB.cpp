#include <PatSetup.hxx>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include <unit_test/LtxUtso.h>

#include <iostream>
#include <fstream>

namespace {

    //--------------------------------------------------------------------------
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

    //--------------------------------------------------------------------------
    class CheckReport
    {
    public:
        CheckReport(const char* patsetup)
        {
            IMPORT_UT_CONTEXT();

            EVO_PatSetup* pat_setup = (EVO_PatSetup*)TR_FindSymbol(patsetup, EV_PAT_SETUP);
            CHECK_ABORT_FAIL(pat_setup != NULL);

            // For debugging just run the report without redirecting to file and/or checking gold file.
            static bool skipRedirect = !!::getenv("SKIP_REDIRECT");
            static bool skipCheck    = !!::getenv("SKIP_CHECK");

            std::stringstream reportName, goldName;
            reportName << "ResourceReport_" << patsetup << ".txt";
            goldName << reportName.str() << ".gold";

            if(!skipRedirect) {
                // Pattern report uses std::cout and is checked by this unit test.
                // RedirectCout constructor will re-direct cout to a file.
                // RedirectCout destructor will restore cout.
                RedirectCout rco(reportName.str().c_str());
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }
            else {
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }

            if(skipRedirect || skipCheck)
                return;

            // Check that the files match
            std::stringstream cmd;
            cmd << "diff -q " << reportName.str().c_str() << " " << goldName.str().c_str();
            CHECK(system(cmd.str().c_str()) == 0);
        }

    private:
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
    };
};

//------------------------------------------------------------------------------
TEST(PatternResourceReport1)
{
    TestMsg tm("PatternResourceReport1");

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup1", "PatternSetup1");
    CHECK(setupObjects.Valid());
    CheckReport("PatternSetup1");
}

//------------------------------------------------------------------------------
TEST(PatternResourceReport2)
{
    TestMsg tm("PatternResourceReport2");

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup2", "PatternSetup2");
    CHECK(setupObjects.Valid());
    CheckReport("PatternSetup2");
}
