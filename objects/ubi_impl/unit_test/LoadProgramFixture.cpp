#include "LoadProgramFixture.h"
#include <boost/test/unit_test.hpp>
#include <fcntl.h>
#include "UipcInterfaces.h"
#include <vector>

using namespace std;
LoadProgramFixture::LoadProgramFixture(std::string filePath) : i(0)
{
    try
    {
        UipcInterfaces& interface = UipcInterfaces::instance();
        const int SLEEP_TIME = 100000;                         // in usec

        // Run everything locally
        m_releaseName = getenv("TARGET_NAME");
        string simDir(getenv("LOG_DEST") ?: "");
        string testerDir = interface.workstationHost().MakeUnitTestSimulator("", move(simDir) , "", "");
        interface.setTesterName(testerDir.substr(testerDir.find_last_of('\\')+1));
        interface.testerHost().Restart(move(m_releaseName), "", "", true, "-nfaproc", "");
        while (true)
        {
            try
            {
                LTXC::Uipc::RemoteServer testerServer(interface.testerName, "UxiTesterSession");
                break;
            }
            catch(std::exception&)
            {
                usleep(100000);
            }
        }
        interface.streamCallbackSubscriber();
        interface.stateCallbackSubscriber();

        while (!interface.testerSession().IsReady())
            usleep(SLEEP_TIME);
        //
        // Now load the program
        vector<string> args;
        args.push_back("-forcePinsNull");
        args.push_back("-noBinaries"); // to ignore errors for missing .un.so and .upf
        args.push_back("-noGUI");
        interface.testerSession().LoadProgram(filePath, args);

        bool done = false;
        while (!done)
        {
            try
            {
                interface.ubiServer();
                BOOST_TEST_MESSAGE("created UBI Server");
                done = true;
            }
            catch(...)
            {
                usleep(SLEEP_TIME);
            }
        }
        if (!done)
            BOOST_ERROR("timed out waiting for program load to start");

        BOOST_TEST_MESSAGE("created UBI Server");

        done = false;
        while (!interface.stateCallbackSubscriber().programReady())
        {
            usleep(SLEEP_TIME);
        }
        if (!interface.stateCallbackSubscriber().programReady())
            BOOST_ERROR("timed out waiting for program load to complete");

        bool success = false;

        while (!success)
        {
            try
            {
                UipcInterfaces::instance().programSession();
                success = true;
            }
            catch (exception &exp)
            {
            }
            usleep(SLEEP_TIME);
        }
    }
    catch (exception &exp)
    {
        ostringstream errMsg;
        errMsg << "Error: exception: " << exp.what();
        BOOST_ERROR(errMsg.str());
    }        
}

LoadProgramFixture::~LoadProgramFixture()
{
    try
    {
        UipcInterfaces::instance().programSession().Unload();
        UipcInterfaces::instance().testerHost().Kill("");
    }
    catch (exception &exp)
    {
        ostringstream errMsg;
        errMsg << "Error: Unload exception: " << exp.what();
        BOOST_ERROR(errMsg.str());
    }
}
