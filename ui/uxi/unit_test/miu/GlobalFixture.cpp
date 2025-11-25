#include "GlobalFixture.h"
#include "WorkstationHost.h"
#include "comm_utils/FileUtil.h"
#include "comm_utils/TesterHost.h"
#include <boost/system/detail/error_code.hpp>
#include <iostream>
#include <boost/filesystem.hpp>
#include <boost/program_options.hpp>
#include <boost/test/unit_test.hpp>
#include <algorithm>
#include <sstream>
#include "tpra/TpraDetails.h"
#include <fstream>
#include <stdexcept>
#include <string>


using namespace std;
using namespace LTXC;
namespace bfs = boost::filesystem;
namespace bpo = boost::program_options;


static string unisonRelease;
static string simulatorName;
static string simulatorPath;
static string tpraFile;
static string buildNumber;
unsigned      GlobalFixture::numModules(2);

GlobalFixture::GlobalFixture()
{
    scanArgs();
    createIMASimulator();
}


GlobalFixture::~GlobalFixture()
{
}

const string& GlobalFixture::getUnisonRelease()
{
    return unisonRelease;
}

const string& GlobalFixture::getBuildNumber()
{
    return buildNumber;
}

const string& GlobalFixture::getSimulatorName()
{
    return simulatorName;
}

const std::string& GlobalFixture::getSimulatorPath()
{
    return simulatorPath;
}

const string& GlobalFixture::getTpraFile()
{
    return tpraFile;
}

unsigned GlobalFixture::getNumModules()
{
    return numModules;
}

void GlobalFixture::setNumModules(unsigned numModulesArg)
{
    numModules = numModulesArg;
}

vector<string> GlobalFixture::getInstanceNames()
{
    vector<string> ret;
    if (numModules > 1 && !simulatorName.empty())
    {
        for (unsigned i = 0; i < numModules; ++i)
            ret.push_back(simulatorName + "." + to_string(i));
    }
    return ret;
}

void GlobalFixture::scanArgs()
{
    bpo::options_description desc("Allowed options");
    desc.add_options()("help,h", "help message")("tester", bpo::value<string>(), "tester")("tpraFile,r", bpo::value<string>(), "tpraFile");

    bpo::variables_map args;

    try
    {
        auto argc = boost::unit_test::framework::master_test_suite().argc;
        auto argv = boost::unit_test::framework::master_test_suite().argv;
        bpo::store(bpo::parse_command_line(argc, argv, desc), args);
        bpo::notify(args);
    }
    catch (exception& exp)
    {
        cerr << "Error: " << exp.what() << endl
             << desc;
        exit(1);
    }

    if (args.count("help"))
    {
        cout << desc << endl;
        exit(0);
    }

    if (args.count("tpraFile"))
        tpraFile = args["tpraFile"].as<string>();
    else
        tpraFile = getenv("TPRA") ?: "";

    if (!tpraFile.empty())
    {
        UTL::TPRA::TpraDetails tpraDetails(tpraFile);
        if (tpraDetails.Valid())
        {
            unisonRelease = tpraDetails.GetVersion();
            buildNumber   = tpraDetails.GetBuildNumber();
        }
        else if (!tpraDetails.GetErrors().empty())
            throw runtime_error("Invalid TPRA file " + tpraFile + ": " + tpraDetails.GetErrorString());
    }


    if (tpraFile.empty())
        throw std::runtime_error("TPRA file not set. Please specify the -tpraFile parameter.");
}


void GlobalFixture::createIMASimulator()
{
    try
    {
        // fullPath could be a full path or just a name or it could be empty
        bfs::path   fullPath;
        std::string simDir(getenv("UNIT_TEST_SIMULATOR_DIR") ?: "");

        // mksim returns the actual path to the tester directory
        fullPath      = LTXC::Uxi::WorkstationHost::MakeUnitTestSimulator("unison_config", simDir, "", "-k");
        simulatorName = fullPath.filename().string();
        simulatorPath = fullPath.string();
        cout << "Created simulator " << simDir << " - " << simulatorPath << endl;
    }
    catch (exception& e)
    {
        cerr << __FUNCTION__ << " " << e.what() << endl;
    }
}

void MiuUTSession::initialize()
{
    unsetenv("LD_LIBRARY_PATH");
    // Tell the licensing code to pretend we are on a hardware system, so licenses like the instancing features are not skipped
    setenv("LTXC_SIM_HW_LMON", "1", 1);
    // Strange singleton, but this is only used as a fixture
    if (manager != nullptr)
        return;
    auto controllerPath = GlobalFixture::getSimulatorPath();

    // use 'base' ErrorCallbackServant - let UnitTests set the ErrorCallback they want to use
    manager = new LTXC::Uxi::UxiManager(controllerPath, streamCallback, stateCallback,
                                        std::shared_ptr<LTXC::Uxi::ErrorCallbackServant>(), peCallback);

    streamCallback->setUxiManager(manager);

    if (doLoad)
        manager->testerHost().LoadProgram(GlobalFixture::getTpraFile(), programName, adapterBoardName, false, "", "", "", true, 600);
    else
    {
        manager->testerHost().Restart(GlobalFixture::getTpraFile(), programName, adapterBoardName, false, "", "");

        bool                                      testerReady    = false;
        int                                       timeoutCounter = 600;
        std::shared_ptr<LTXC::Uipc::RemoteServer> testerSessionServer;
        std::shared_ptr<LTXC::Uxi::TesterSession> testerSession;
        while (!testerReady && timeoutCounter-- > 0)
        {
            try
            {
                // These calls will throw an exception until utlmon gets to the point where
                // UxiTesterSession is published.
                testerSessionServer = std::make_shared<LTXC::Uipc::RemoteServer>(simulatorPath, "UxiTesterSession");
                testerSession       = std::make_shared<LTXC::Uxi::TesterSession>(*testerSessionServer, "TesterSession");
                while (!testerSession->IsReady() && timeoutCounter-- > 0)
                    usleep(100000);
                testerReady = true;
            }
            catch (std::exception&)
            {
                usleep(100000);
            }
        }
    }
}

MiuUTSession::MiuUTSession()
    : doLoad()
{
    initialize();
}

MiuUTSession::MiuUTSession(const std::string& program, const std::string& adapterBoard, bool doLoad)
    : programName(program)
    , adapterBoardName(adapterBoard)
    , doLoad(doLoad)
{
    initialize();
}

MiuUTSession::~MiuUTSession()
{
    std::cout << __PRETTY_FUNCTION__ << std::endl;
    stateCallback->clear(LTXC::Uxi::StateNotification::TesterRestarted);
    manager->testerHost().Kill("");
    delete manager;
    manager = nullptr;
}

LTXC::Uxi::UxiManager*            MiuUTSession::manager        = nullptr;
shared_ptr<StateCallbackImpl>     MiuUTSession::stateCallback  = make_shared<StateCallbackImpl>();
shared_ptr<StreamCallback>        MiuUTSession::streamCallback = make_shared<StreamCallback>();
shared_ptr<ProgramEventsCallback> MiuUTSession::peCallback     = make_shared<ProgramEventsCallback>();


ErrorCallbackSkipAdv::ErrorCallbackSkipAdv(LTXC::Uxi::UxiManager& manager)
    : manager(manager)
    , ready(true)
    , messageReceived(false)
    , responseReceived(false)
    , severity(Uxi::ErrorSeverity::Question)
    , sequenceNumber(0)
{
}

void ErrorCallbackSkipAdv::Message(LTXC::Uxi::TimestampData&&,
                                   Uxi::ErrorSeverity         Severity,
                                   string&&                   Text,
                                   vector<Uxi::ErrorButton>&& Buttons,
                                   int32_t                    SequenceNumber,
                                   int32_t                    Module)
{
    {
        lock_guard<std::mutex> logLock(logMtx);
        stringstream           errSS;
        errSS << __FUNCTION__ << " for module " << Module << " Severity " << int(Severity) << " '" << Text << "'";
        log.push_back(errSS.str());
    }
    cout << "(UT-level) " << __FUNCTION__ << " start for module " << Module << " Severity " << int(Severity) << " '" << Text << "'\n    Buttons=[";
    int i = -1;
    for (auto& b : Buttons)
        cout << (++i ? "," : "") << int(b);
    cout << "]" << std::endl;
    if (Severity == Uxi::ErrorSeverity::Advisory)
        return; // don't care in this UT - adapterboard errors for missing HW
    {
        unique_lock<std::mutex> readyLck(readyMtx);
        while (!ready)
            readyCondVar.wait(readyLck);
        ready = false;
        // cout << "(UT-level) " << __FUNCTION__ << " proceeding with Sequence (" << SequenceNumber << ") from module " << Module << std::endl;
    }
    unique_lock<std::mutex> msgLock(messageReceivedMtx);
    severity        = Severity;
    buttons         = Buttons;
    sequenceNumber  = SequenceNumber;
    module          = Module;
    messageReceived = true;
    messageReceivedCondVar.notify_all();
}

void ErrorCallbackSkipAdv::waitMessage()
{
    unique_lock<std::mutex> msgLock(messageReceivedMtx);
    while (!messageReceived)
        messageReceivedCondVar.wait(msgLock);
    messageReceived = false;
}

void ErrorCallbackSkipAdv::respond()
{
    unique_lock<std::mutex> msgLock(messageReceivedMtx);

    if (buttons.size() > 0 && severity != LTXC::Uxi::ErrorSeverity::Warning)
    {
        // Doesn't return until Respond is finished
        manager.errorPublisher().Respond(buttons[buttons.size() > 1 ? 1 : 0], sequenceNumber, module);
    }
}

void ErrorCallbackSkipAdv::Response(LTXC::Uxi::TimestampData&&,
                                    Uxi::ErrorButton Button,
                                    int32_t          SequenceNumber,
                                    int32_t          Module)
{
    // cout << "(UT-level) " << __FUNCTION__ << " Button " << int(Button) << " Sequence " << SequenceNumber << " Module " << Module << endl;
    std::lock_guard<std::mutex> lck(responseReceivedMtx);
    compButton         = Button;
    compSequenceNumber = SequenceNumber;
    compModule         = Module;
    responseReceived   = true;
    responseReceivedCondVar.notify_all();
}

void ErrorCallbackSkipAdv::waitForPublisherResponse()
{
    unique_lock<std::mutex> msgLock(responseReceivedMtx);
    while (!responseReceived)
        responseReceivedCondVar.wait(msgLock);
    responseReceived = false;
}

void ErrorCallbackSkipAdv::readyForNextMessage()
{
    unique_lock<std::mutex> readyLck(readyMtx);
    ready = true;
    readyCondVar.notify_all();
}

void ErrorCallbackSkipAdv::clearLog()
{
    lock_guard<std::mutex> logLock(logMtx);
    log.clear();
}

std::vector<std::string> ErrorCallbackSkipAdv::getLog()
{
    lock_guard<std::mutex> logLock(logMtx);
    return log;
}
