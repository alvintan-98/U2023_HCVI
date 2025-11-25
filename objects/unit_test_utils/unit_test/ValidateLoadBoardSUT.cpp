#include <unit_test/LtxSutMacros.h>
#include <string>
#include <fstream>

namespace 
{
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
            std::cout << "---------------------------------------" << std::endl;
            std::cout << "Entering  TEST(" << _test << ")" << std::endl;
        }

        ~TestMsg() 
        { 
            std::cout << "Exiting   TEST(" << _test << ")" << std::endl;
            std::cout << "---------------------------------------" << std::endl;
        }
    };

    //--------------------------------------------------------------------------
    class RedirectCout
    {
    private:
        std::streambuf *backupSB;
        std::ofstream fileOFS;
    public:
        RedirectCout(const std::string &outFile)
        {
            fileOFS.open (outFile.c_str());
            backupSB = std::cout.rdbuf();
            std::streambuf *fileSB = fileOFS.rdbuf();
            std::cout.rdbuf(fileSB);
        }

        ~RedirectCout()
        {
            std::cout.rdbuf(backupSB);
            fileOFS.close();
        }
    };
};

//--------------------------------------------------------------------------
TEST(ValidateLoadBoard_PASS)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    {
        RedirectCout rco(testName);

        //--------------------------------------------------------------------------
        UT_SetSimLoadBoardInfo(0, 0, 0); 
        UT_LoadBoardInfo();

        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0)));

        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0) + 
                                               UT_LoadBoard(650, 6437, 03, 03)));

        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 03, 03) + 
                                               UT_LoadBoard(0, 0, 0, 0)));

        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 03, 03) + 
                                               UT_LoadBoard(123, 4567, 00, 100) + 
                                               UT_LoadBoard(0, 0, 0, 0)));

        //--------------------------------------------------------------------------
        UT_SetSimLoadBoardInfo(650, 6437, 03); 
        UT_LoadBoardInfo();

        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 03, 03)));

        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 02, 03)));

        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 03, 04)));

        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 00, 100)));

        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 00, 100) + 
                                               UT_LoadBoard(123, 4567, 00, 100)));
    }

    // Check that the output file matches gold file
    std::stringstream cmd;
    cmd << "diff -q " << testName.c_str() << ".gold " << testName.c_str();
    CHECK(system(cmd.str().c_str()) == 0);
}

//--------------------------------------------------------------------------
TEST(ValidateLoadBoard_FAIL)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    {
        RedirectCout rco(testName);

        //--------------------------------------------------------------------------
        UT_SetSimLoadBoardInfo(650, 6437, 05);
        UT_LoadBoardInfo();

        // Note: The default is for UT_ValidateLoadBoard to return true for a mis-match 
        // unless run by SQA or if environment variable FAIL_ON_LOADBOARD_MISMATCH is set.
        // This SUT is meant to validate the load board match logic and output messages.

        // no load board
        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0)));

        // wrong prefix
        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(123, 6437, 05, 05)));

        // wrong part number
        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(650, 1234, 05, 05)));

        // wrong variation
        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 00, 04)));

        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 06, 100)));

        CHECK_EQUAL(true, UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 04, 04) + 
                                               UT_LoadBoard(650, 6437, 06, 06) + 
                                               UT_LoadBoard(650, 6437, 07, 100)));
    }

    // Check that the output file matches gold file
    std::stringstream cmd;
    cmd << "diff -q " << testName.c_str() << ".gold " << testName.c_str();
    CHECK(system(cmd.str().c_str()) == 0);
}

//--------------------------------------------------------------------------
bool Setup()
{
    return true;
}

//--------------------------------------------------------------------------
SIMPLE_RUN_ALL_WITH_SETUP(Setup);

