#include <boost/test/unit_test.hpp>
#include "Fixtures.h"
#include <iostream>
#include <stdlib.h>

using namespace std;

namespace {
    bool is_curi_installed()
    {
        return (system("/usr/bin/yum list installed unison_curi* 2> /dev/null") == 0);
    }

    // These are not supported in faproc's FamoduleImpl.cpp.  They will just return EVXA::OK
    /*
        EVXAStatus faprocSetServerConnection(const EVX_FAPROC_SERVER_CONNECTION connection);
        EVXAStatus faprocLoadUserLibrary(const std::string &libName, const int priority);
        EVXAStatus faprocUnloadUserLibrary(const std::string &libName);
        EVXAStatus faprocGetUserLibraryList(std::vector<std::string> &libList);
    */

    // Because FamoduleImpl/curi don't have a way to check to see if these were processed correctly,
    // they have to be manually checked in a debugger for file /vobs/lc-comp/csg_platform/unison/faproc/FamoduleImpl.cpp
    /*
        EVXAStatus faprocInvoke(const std::string &command);
        EVXAStatus faprocInvoke(const std::string &command, const EVXA_ULONG site);
        EVXAStatus faprocInvoke(const std::string &command, const std::string &param);
        EVXAStatus faprocInvoke(const std::string &command, const std::string &param, const EVXA_ULONG site);
        EVXAStatus faprocGetEquipmentList(std::vector<std::string> &equipList);
        EVXAStatus faprocSendCommand(const std::string &command, const std::string &s_param1="", const EVXA_ULONG l_param2=0, const bool b_param3=false);
    */
    void ProgramControlFaprocInstalledCuriTest(ProgramControl& Program)
    {
        std::cout << "In ProgramControlFaprocInstalledCuriTest" << std::endl;
        // int set/get
        {
            std::string token = "TESTING_THIS_TOKEN_INTEGER";
            int value = 22;
            BOOST_TEST(Program.faprocSet(token, value) == EVXA::OK);
            int rval;
            BOOST_TEST(Program.faprocGet(token, rval) == EVXA::OK);
            BOOST_TEST(value == rval);

            // Site set/get
            std::string tokenSite = "TESTING_THIS_TOKEN_INTEGER_SITE";
            int valueSite = 44;
            int site = 1;
            BOOST_TEST(Program.faprocSet(tokenSite, valueSite, site) == EVXA::OK);
            int rvalSite;
            BOOST_TEST(Program.faprocGet(tokenSite, site, rvalSite) == EVXA::OK);
            BOOST_TEST(valueSite == rvalSite);
        }

        // string set/get
        {
            std::string token = "TESTING_THIS_TOKEN_STRING";
            std::string value = "SETTING_VALUE";
            BOOST_TEST(Program.faprocSet(token, value) == EVXA::OK);
            std::string rval;
            BOOST_TEST(Program.faprocGet(token, rval) == EVXA::OK);
            BOOST_TEST(value == rval);

            // Site set/get
            std::string tokenSite = "TESTING_THIS_TOKEN_STRING_SITE";
            std::string valueSite = "SETTING_SITE_VALUE";
            int site = 1;
            BOOST_TEST(Program.faprocSet(tokenSite, valueSite, site) == EVXA::OK);
            std::string rvalSite;
            BOOST_TEST(Program.faprocGet(tokenSite, site, rvalSite) == EVXA::OK);
            BOOST_TEST(valueSite == rvalSite);
        }
    }
}

void ProgramControlFaprocTest()
{
     ProgramControl*         Program           = StartUnisonFixture::Program.get();
     BasicStateNotification* stateNotification = StartUnisonFixture::stateNotification.get();

     std::vector<std::string> equipList;
     BOOST_TEST(Program->faprocGetEquipmentList(equipList) == EVXA::OK);
     if (!(StartUnisonFixture::isU1709Release() || StartUnisonFixture::isU4Release()))
         BOOST_TEST(equipList.size() > 0);

     std::vector<std::string> userLibraryList;
     BOOST_TEST(Program->faprocGetUserLibraryList(userLibraryList) == EVXA::OK);

     BOOST_TEST(Program->faprocSetServerConnection((EVX_FAPROC_SERVER_CONNECTION)0) == EVXA::OK);
     BOOST_TEST(Program->faprocSetServerConnection((EVX_FAPROC_SERVER_CONNECTION)1) == EVXA::OK);
     
     BOOST_TEST(Program->faprocLoadUserLibrary(std::string(""), 1) == EVXA::OK);
     BOOST_TEST(Program->faprocUnloadUserLibrary(std::string("")) == EVXA::OK);

     std::string command = "command";
     std::string param   = "param";
     std::string token   = "token";
     std::string valueString   = "value";
     int valueLong = 1;
     int site = 1;

     BOOST_TEST(Program->faprocInvoke(command) == EVXA::OK);
     BOOST_TEST(Program->faprocInvoke(command, site) == EVXA::OK);
     BOOST_TEST(Program->faprocInvoke(command, param) == EVXA::OK);
     BOOST_TEST(Program->faprocInvoke(command, param, site) == EVXA::OK);


     BOOST_TEST(Program->faprocSet(token, valueLong) == EVXA::OK);
     BOOST_TEST(Program->faprocSet(token, valueLong, site) == EVXA::OK);
     BOOST_TEST(Program->faprocSet(token, valueString) == EVXA::OK);
     BOOST_TEST(Program->faprocSet(token, valueString, site) == EVXA::OK);

     BOOST_TEST(Program->faprocGet(token, valueString) == EVXA::OK);
     BOOST_TEST(Program->faprocGet(token, site, valueString) == EVXA::OK);
     BOOST_TEST(Program->faprocGet(token, valueLong) == EVXA::OK);
     BOOST_TEST(Program->faprocGet(token, site, valueLong) == EVXA::OK);

     BOOST_TEST(Program->faprocSendCommand(command) == EVXA::OK);
     BOOST_TEST(Program->faprocSendCommand(command, param) == EVXA::OK);
     BOOST_TEST(Program->faprocSendCommand(command, param, 1) == EVXA::OK);
     BOOST_TEST(Program->faprocSendCommand(command, param, 1, true) == EVXA::OK);


    // If we are running the unit test as U2023, check if curi is installed to run additional testing
    // else if we are running as U1909 within a container, run the unit test since we are expecting the containers to contain curi within the images
    if ((!StartUnisonFixture::isU1909ContainerRelease() && is_curi_installed()) || StartUnisonFixture::isU1909ContainerRelease())
        ProgramControlFaprocInstalledCuriTest(*Program);

//     faproc interface APIs
//     EVXAStatus faprocInvoke(const std::string &command);
//     EVXAStatus faprocInvoke(const std::string &command, const EVXA_ULONG site);
//     EVXAStatus faprocInvoke(const std::string &command, const std::string &param);
//     EVXAStatus faprocInvoke(const std::string &command, const std::string &param, const EVXA_ULONG site);
//     EVXAStatus faprocSet(const std::string &token, const EVXA_LONG value);
//     EVXAStatus faprocSet(const std::string &token, const EVXA_LONG value, const EVXA_ULONG site);
//     EVXAStatus faprocSet(const std::string &token, const std::string &value);
//     EVXAStatus faprocSet(const std::string &token, const std::string &value, const EVXA_ULONG site);
//     EVXAStatus faprocGet(const std::string &token, std::string &value);
//     EVXAStatus faprocGet(const std::string &token, const EVXA_ULONG site, std::string &value);
//     EVXAStatus faprocGet(const std::string &token, EVXA_LONG &value);
//     EVXAStatus faprocGet(const std::string &token, const EVXA_ULONG site, EVXA_LONG &value);
//     EVXAStatus faprocGetEquipmentList(std::vector<std::string> &equipList);
//     EVXAStatus faprocSetServerConnection(const EVX_FAPROC_SERVER_CONNECTION connection);
//     EVXAStatus faprocLoadUserLibrary(const std::string &libName, const int priority);
//     EVXAStatus faprocUnloadUserLibrary(const std::string &libName);
//     EVXAStatus faprocGetUserLibraryList(std::vector<std::string> &libList);
//     EVXAStatus faprocSendCommand(const std::string &command, const std::string &s_param1="", const EVXA_ULONG l_param2=0, const bool b_param3=false);

}
