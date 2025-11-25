#include "comm_utils/ProcessInfo.h"
#include <boost/test/unit_test.hpp>
#include "uxi/UxiManager.h"
#include "Fixtures.h"
#include "StateCallback.h"
#include <iostream>

using namespace std;
using namespace LTXC;

    std::ostream& operator<<(std::ostream& out, LTXC::Uxi::IOType ioType)
    {
        switch (ioType)
        {
            case LTXC::Uxi::IOType::DataViewer:
                out << "DataViewer";
                break;
            case LTXC::Uxi::IOType::File:
                out << "File";
                break;
            case LTXC::Uxi::IOType::Socket:
                out << "Socket";
                break;
        }
        return out;
    };
    std::ostream&  operator<<(std::ostream& out, LTXC::Uxi::StreamType streamType)
    {
        switch (streamType)
        {
            case LTXC::Uxi::StreamType::Stdin:
                out << "Stdin";
                break;
            case LTXC::Uxi::StreamType::Stdout:
                out << "Stdout";
                break;
            case LTXC::Uxi::StreamType::Stderr:
                out << "Stderr";
                break;
            case LTXC::Uxi::StreamType::Bootup:
                out << "Bootup";
                break;
            case LTXC::Uxi::StreamType::Summary:
                out << "Summary";
                break;
            case LTXC::Uxi::StreamType::Wafermap:
                out << "Wafermap";
                break;
            case LTXC::Uxi::StreamType::Characterization:
                out << "Characterization";
                break;
            case LTXC::Uxi::StreamType::ExtValidation:
                out << "ExtValidation";
                break;
            case LTXC::Uxi::StreamType::HardwareTool:
                out << "HardwareTool";
                break;
            case LTXC::Uxi::StreamType::Default:
                out << "Default";
                break;
            case LTXC::Uxi::StreamType::Datalog:
                out << "Datalog";
                break;
            case LTXC::Uxi::StreamType::UserDatalog0:
                out << "UserDatalog0";
                break;
            case LTXC::Uxi::StreamType::UserDatalog1:
                out << "UserDatalog1";
                break;
            case LTXC::Uxi::StreamType::UserDatalog2:
                out << "UserDatalog2";
                break;
            case LTXC::Uxi::StreamType::UserDatalog3:
                out << "UserDatalog3";
                break;
            case LTXC::Uxi::StreamType::UserDatalog4:
                out << "UserDatalog4";
                break;
            case LTXC::Uxi::StreamType::UserDatalog5:
                out << "UserDatalog5";
                break;
            case LTXC::Uxi::StreamType::UserDatalog6:
                out << "UserDatalog6";
                break;
            case LTXC::Uxi::StreamType::UserDatalog7:
                out << "UserDatalog7";
                break;
            case LTXC::Uxi::StreamType::UserDatalog8:
                out << "UserDatalog8";
                break;
            case LTXC::Uxi::StreamType::UserDatalog9:
                out << "UserDatalog9";
                break;
            case LTXC::Uxi::StreamType::UserDatalog:
                out << "UserDatalog";
                break;
        }
        return out;
    };

class TesterSessionFixture : public StartUnisonFixture
{
public:
    TesterSessionFixture()
        : StartUnisonFixture()
        , stateCallback(shared_ptr<StateCallback>(new StateCallback()))
    {
        manager().setStateCallback(stateCallback);
    }
    shared_ptr<StateCallback> stateCallback;
};

BOOST_FIXTURE_TEST_SUITE(TesterSessionTest, TesterSessionFixture)

BOOST_AUTO_TEST_CASE(CheckReleaseTest)
{
    if (isU1909Release())
    {
        string tpraFile = "/opt/ltx/releases/U1909/tpra_files/174400.tpra";
        auto check = manager().workstationHost().CheckRelease(tpraFile);
        if (string(getenv("ARCH_NAME")) == string("x86_64_linux_3.10.0"))
            BOOST_TEST(check.Errors.size() > 0);
        else
            BOOST_TEST(check.Valid == false); // AL9 doesn't support U1909, so doesn't even get to the errors
    }
}

BOOST_AUTO_TEST_CASE(LoadProgramTest)
{
    while (!manager().testerSession().IsReady())
        usleep(100000);
    /*  bool IsReady() - Gets the state of a tester (whether it is ready or not).
    Params: N/A
    Returns/Assigns: Returns true if tester is ready, or false otherwise. */
    BOOST_TEST(manager().testerSession().IsReady());

    /*  Test 1/2) bool IsLoaded() - Gets the tester's status of having loaded a test program, or not.
    Params: N/A
    Returns/Assigns: Returns true if a program is loaded, or false otherwise. This test will be implemented
        once before loading and once after loading.

    Test 2/2) void LoadProgram(string ProgramName, vector<string> Args) - Creates a program session and loads the specified program.
    Params: string ProgramName - The name of the program to load.
            vector<string> Args - Vector of additional commands to be added to the command line.
    Returns/Assigns: N/A        */
    BOOST_TEST(manager().testerSession().IsLoaded() == false);
    stateCallback->clear();
    loadProgram("SimpleTest.una");
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramLoaded);
    BOOST_TEST(manager().testerSession().IsLoaded() == true);

    /* Now unload and reload */
    stateCallback->clear();
    unloadProgram();
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramUnloaded);
    BOOST_TEST(manager().testerSession().IsLoaded() == false);

    /* load again */
    stateCallback->clear();
    loadProgram("SimpleTest.una");
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramLoaded);
    BOOST_TEST(manager().testerSession().IsLoaded() == true);

    /*  bool isGemRunning() - Gets the running state of GEM
    Params: N/A
    Returns/Assigns: Returns true if GEM is running, else false
    The unit test for this API was not included in the first sprint. */


    /*  string GetUserName() - Gets the username of the user that is running the currently running tester session.
    Params: N/A
    Returns/Assigns: Returns the name of the current user  */
    // TODO: This API does not work because the TesterSession::LoadProgram does not set the
    // load time user info the same way that the EVXA load program does.
    // UPI doesn't use this method, but the behavior might be slightly different.
    // string apiUserName = manager().testerSession().GetUserName();
    // if (getenv("LOGNAME") != nullptr)
    //     BOOST_TEST(apiUserName == getenv("LOGNAME"));


    /*  string GetProgramName() - Gets the name of the program that is loaded in the tester.
    Params: N/A
    Returns/Assigns: Returns the name of the current program*/
    string apiProgName = manager().testerSession().GetProgramName();
    BOOST_TEST(apiProgName == "SimpleTestProg");

    /*  string GetProgramPath() - Gets the path of the program that is loaded in the tester.
    Params: N/A
    Returns/Assigns: Returns the full path of the loaded program */
    string apiProgPath = manager().testerSession().GetProgramPath();
    BOOST_CHECK(apiProgPath.find("SimpleTest.una") != string::npos);


    /*  string GetReleaseName() - Gets the name of the release that is running on the tester or simulator.
    Params: N/A
    Returns/Assigns: Returns the current release name */
    string apiRelName = manager().testerSession().GetReleaseName();
    string relName    = unitTestReleaseName;
    BOOST_TEST(apiRelName == relName);


    /*  string GetTesterInventory() - Gets the name of the release, build number and iu_data_file tester inventory in ascii form
    Params: N/A
    Returns/Assigns: Returns the string of release, build number and iu_data_file tester inventory */
    string testerInventory = manager().testerSession().GetTesterInventory();
    string buildNumber = manager().testerSession().GetBuildNumber();
    BOOST_TEST(testerInventory.find(unitTestReleaseName) != std::string::npos);
    BOOST_TEST(testerInventory.find(buildNumber) != std::string::npos);
    BOOST_TEST(testerInventory.find("Crate") != std::string::npos);
    BOOST_TEST(testerInventory.find("Slot") != std::string::npos);
    BOOST_TEST(testerInventory.find("Board Name") != std::string::npos);
    if (string(getenv("ARCH_NAME")) == string("x86_64_linux_3.10.0"))
        BOOST_TEST(testerInventory.find("Part Number") != std::string::npos);
    else
        BOOST_TEST(testerInventory.find("FRU") != std::string::npos);
    BOOST_TEST(testerInventory.find("Serial Number") != std::string::npos);

    BOOST_TEST(manager().testerSession().IsInstance() == false);

    /*  string GetDefaultFileFilter(FF_LOAD) - Gets the test program file extension list for the provided file filter type.
    Params: FileFilterType Type - Enum value representing file filter type.
    Returns/Assigns: Returns test program file extension list for provided filter type. */
    string apiFilterName = "";

    apiFilterName = manager().testerSession().GetDefaultFileFilter(LTXC::Uxi::FileFilterType::Load);
    BOOST_TEST(apiFilterName == string("*.un[ao]"));

    apiFilterName = manager().testerSession().GetDefaultFileFilter(LTXC::Uxi::FileFilterType::Overlay);
    BOOST_TEST(apiFilterName == string("*.(un[ao])|lib*.({un.,ut}so)"));


    /*  void SetOperationMode(ProductionMode) - Sets the operation mode to production or engineering.
    Params: ProductionMode Mode - Enum value representing the operation mode to be set.
    Returns/Assigns: N/A */
    manager().testerSession().SetOperationMode(LTXC::Uxi::OperationMode::Engineering);
    manager().testerSession().SetOperationMode(LTXC::Uxi::OperationMode::Production);


    /*  int StartTool(vector<string> Args) - Starts a tester tool on the current host system.
    Params: Vector of arguments to pass to the new process
    Returns/Assigns: Returns the process id of the test tool. (Args[0] is the name of the tester tool to execute.) */

    // IOStreamManager test

    // virtual void                                  AddClient(std::string&& /*ClientName*/, LTXC::Uxi::IOType /*Type*/, std::string&& /*Path*/) override;
    // virtual void                                  DeleteClient(std::string&& /*ClientName*/, LTXC::Uxi::IOType /*Type*/) override;
    // virtual std::vector<LTXC::Uxi::IOStreamSetup> GetClients() override;
    // virtual std::vector<LTXC::Uxi::StreamType>    GetStreams(std::string&& /*ClientName*/, LTXC::Uxi::IOType /*Type*/) override;
    // virtual void                                  SetStreams(std::string&& /*ClientName*/, LTXC::Uxi::IOType /*Type*/, std::vector<LTXC::Uxi::StreamType>&& /*Types*/) override;
    // virtual void                                  SetDataviewerDestination(int32_t /* DatalogIndex*/, std::string&& /* DataviewerName*/) override;
    // virtual std::string                           GetDataviewerDestination(int32_t /* DatalogIndex*/) override;

// Client: DataViewerDefault Type: DataViewer Path: 
// Stdin, Stdout, Stderr, Bootup, Summary, Wafermap, Characterization, ExtValidation, HardwareTool, Datalog, UserDatalog0, UserDatalog1, 
            // IOStreamSetup(const std::string &name, LTXC::Uxi::IOType type, const std::string &path, const std::vector<LTXC::Uxi::StreamType> &streams, int32_t module);

    // Program starts with DataviewerDefault and the standard streams
    LTXC::Uxi::IOStreamSetup dataViewerDefault("DataViewerDefault", LTXC::Uxi::IOType::DataViewer, "", 
        std::vector<LTXC::Uxi::StreamType>({LTXC::Uxi::StreamType::Stdin, LTXC::Uxi::StreamType::Stdout, LTXC::Uxi::StreamType::Stderr, LTXC::Uxi::StreamType::Bootup, 
        LTXC::Uxi::StreamType::Summary, LTXC::Uxi::StreamType::Wafermap, LTXC::Uxi::StreamType::Characterization, LTXC::Uxi::StreamType::ExtValidation, 
        LTXC::Uxi::StreamType::HardwareTool, LTXC::Uxi::StreamType::Datalog, LTXC::Uxi::StreamType::UserDatalog0, LTXC::Uxi::StreamType::UserDatalog2}), -1);
    std::vector<LTXC::Uxi::IOStreamSetup> clients = manager().iostreamManager().GetClients();
    BOOST_TEST(clients.size() == 2);
    BOOST_TEST(clients[0].name == dataViewerDefault.name);
    BOOST_CHECK(clients[0].type == dataViewerDefault.type);
    BOOST_TEST(clients[0].path == dataViewerDefault.path);
    BOOST_TEST(clients[1].name == "Dlog0DataViewer");
    std::vector<LTXC::Uxi::StreamType> actualDataviewerDefaultStreams =manager().iostreamManager().GetStreams("DataViewerDefault", LTXC::Uxi::IOType::DataViewer);
    BOOST_TEST(actualDataviewerDefaultStreams.size() == dataViewerDefault.streams.size());
    BOOST_TEST(actualDataviewerDefaultStreams == dataViewerDefault.streams);
    
    // Add a new dataviewer client
    manager().iostreamManager().AddClient("NewDataviewer", LTXC::Uxi::IOType::DataViewer, "");
    manager().iostreamManager().SetStreams("NewDataviewer", LTXC::Uxi::IOType::DataViewer, std::vector<LTXC::Uxi::StreamType>({LTXC::Uxi::StreamType::Stdout}));

    std::vector<LTXC::Uxi::IOStreamSetup> clients2 = manager().iostreamManager().GetClients();
    BOOST_TEST(clients2.size() == 3);
    BOOST_TEST(clients2[2].name == "NewDataviewer");
    BOOST_CHECK(clients2[2].type == LTXC::Uxi::IOType::DataViewer);
    BOOST_TEST(clients2[2].path == "");
    std::vector<LTXC::Uxi::StreamType> actualNewDataviewerStreams =manager().iostreamManager().GetStreams("NewDataviewer", LTXC::Uxi::IOType::DataViewer);
    BOOST_TEST(actualNewDataviewerStreams.size() == 1);
    BOOST_CHECK(actualNewDataviewerStreams[0] == LTXC::Uxi::StreamType::Stdout);

    // Delete the new dataviewer client
    manager().iostreamManager().DeleteClient("NewDataviewer", LTXC::Uxi::IOType::DataViewer);
    std::vector<LTXC::Uxi::IOStreamSetup> clients3 = manager().iostreamManager().GetClients();
    BOOST_TEST(clients3.size() == 2);
    BOOST_TEST(clients3[0].name == dataViewerDefault.name);
    BOOST_CHECK(clients3[0].type == dataViewerDefault.type);
    BOOST_TEST(clients3[0].path == dataViewerDefault.path);

    // The last dataviewer client with the UserDatalog0 stream should be DataviewerDefault
    string actualDestination = manager().iostreamManager().GetDatalogDataviewerDestination(0);
    BOOST_TEST(actualDestination == "DataViewerDefault");

    // SetDatalogDataviewerDestination should create a new dataviewer client and set its output stream to UserDatalog0
    manager().iostreamManager().SetDatalogDataviewerDestination(0, "NewDlogDataviewer");
    string actualDestination2 = manager().iostreamManager().GetDatalogDataviewerDestination(0);
    BOOST_TEST(actualDestination2 == "NewDlogDataviewer");
    std::vector<LTXC::Uxi::IOStreamSetup> clients4 = manager().iostreamManager().GetClients();
    BOOST_TEST(clients4.size() == 3);
    BOOST_TEST(clients4[2].name == "NewDlogDataviewer");
    BOOST_CHECK(clients4[2].type == LTXC::Uxi::IOType::DataViewer);
    BOOST_TEST(clients4[2].path == "");
    std::vector<LTXC::Uxi::StreamType> actualNewDlogDataviewerStreams =manager().iostreamManager().GetStreams("NewDlogDataviewer", LTXC::Uxi::IOType::DataViewer);
    BOOST_TEST(actualNewDlogDataviewerStreams.size() == 1);
    BOOST_CHECK(actualNewDlogDataviewerStreams[0] == LTXC::Uxi::StreamType::UserDatalog0);

    // Should add the output stream for datalog 1 to the streams for NewDlogDataviewer
    manager().iostreamManager().SetDatalogDataviewerDestination(2, "NewDlogDataviewer");
    string actualDestination3 = manager().iostreamManager().GetDatalogDataviewerDestination(2);
    BOOST_TEST(actualDestination3 == "NewDlogDataviewer");
    std::vector<LTXC::Uxi::IOStreamSetup> clients5 = manager().iostreamManager().GetClients();
    BOOST_TEST(clients5.size() == 3);
    BOOST_TEST(clients5[2].name == "NewDlogDataviewer");
    BOOST_CHECK(clients5[2].type == LTXC::Uxi::IOType::DataViewer);
    BOOST_TEST(clients5[2].path == "");
    std::vector<LTXC::Uxi::StreamType> actualNewDlogDataviewerStreams2 =manager().iostreamManager().GetStreams("NewDlogDataviewer", LTXC::Uxi::IOType::DataViewer);
    BOOST_TEST(actualNewDlogDataviewerStreams2.size() == 2);
    BOOST_CHECK(actualNewDlogDataviewerStreams2[0] == LTXC::Uxi::StreamType::UserDatalog0);
    BOOST_CHECK(actualNewDlogDataviewerStreams2[1] == LTXC::Uxi::StreamType::UserDatalog2);


    /*  void StartDiagnostics(vector<string> Args) - Starts the SMC+ diagnostic program
    Params: Vector of arguments to pass to the process.
    Returns/Assigns: N/A */
    unloadProgram();
}

BOOST_AUTO_TEST_SUITE_END()
