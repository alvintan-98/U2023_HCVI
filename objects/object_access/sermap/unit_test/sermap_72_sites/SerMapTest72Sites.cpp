#include "unit_test/LtxSutMacros.h"

#include "Unison.h"

#include "TestProg.hxx" // for EV_CURTP
#include "PinSupport.h" // for utl_IPinML

#include <fstream>
#include <iostream>
#include <string>

//-----------------------------------------------------------------------------
namespace {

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
        const std::string _testName;

    public:
        TestMsg(const std::string &testName) : _testName(testName) 
        {
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _testName << ")" << std::endl;
        }
        ~TestMsg() {
            std::cout << "Exiting  TEST(" << _testName << ")" << std::endl;
            std::cout << "-----------------------------" << std::endl;
        }
    };

    //--------------------------------------------------------------------------
    void CheckReport(const std::string &testName)
    {
        IMPORT_UT_CONTEXT();

        std::stringstream goldName;
        goldName << testName.c_str() << ".gold";

        // Check that the files match
        std::stringstream cmd;
        cmd << "diff -q " << testName.c_str() << " " << goldName.str().c_str();
        CHECK(system(cmd.str().c_str()) == 0);
    }

    //--------------------------------------------------------------------------
    class RedirectCout
    {
    private:
        std::streambuf *backupSB;
        std::ofstream fileOFS;
    public:
        RedirectCout(const std::string &testName)
        {
            fileOFS.open (testName.c_str());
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

//-----------------------------------------------------------------------------
TEST(SerMapSitesOnly_01)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    {
        SerMapIter it("SerMapSitesOnly_01");

        RedirectCout rco(testName); // constructor creates file. destructor closes file.
        int count(0);
        for (it.Begin(); !it.End(); it++) {
            ++count;
            cout << "SerMapIter number " << std::setw(2) << std::setfill('0') << count
                 << " ActiveSites " << ActiveSites << endl;
        }
    }

    CheckReport(testName); // Compare to gold file
}


//-----------------------------------------------------------------------------
TEST(SerMapPinsAndSites_01)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    {
        SerMapIter it("SerMapPinsAndSites_01");

        RedirectCout rco(testName); // constructor creates file. destructor closes file.
        int count(0);
        for (it.Begin(); !it.End(); it++) {
            ++count;
            cout << "SerMapIter number " << std::setw(2) << std::setfill('0') << count
                 << " ActiveSites " << ActiveSites << endl;

            PinML AllPins("AllPins");
            utl_IPinML iPinML(UTL_GetInternalPinML(AllPins));
            int numPins = iPinML.GetNumPins();
            for (SiteIter sitr(ActiveSites.Begin()); !sitr.End(); ++sitr) {
                for (int idx(0); idx < numPins; ++idx) {
                    utl_PinSRec pinSRec(iPinML.GetPinRec(*sitr, idx));
                    bool isActive = iPinML.IsActive(pinSRec, false);
                    UTL::StringS pinName = pinSRec.GetPinName();
                    cout << "  Pin " << pinName 
                         << " site " << std::setw(2) << *sitr 
                         << (isActive ? " is active" : " is not active") 
                         << std::endl;
                }
            }
        }
    }

    CheckReport(testName); // Compare to gold file
}
//-----------------------------------------------------------------------------
bool init()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_72_sites", EV_LOADBOARD);
    if (!lb) {
        std::cout << "Cannot find \"AdapterBoard_72_sites\"" << std::endl;
        return false;
    }
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
    return true;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("device.uno", init);
