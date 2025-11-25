#include "StatePublisherImpl.h"
#include "evxa/ProgramControl.hxx"
#include "BridgeStateNotification.h"
#include "common.h"
#include "evxa/MutexSupport.hxx"
#include <mtplib/generate_notification.hxx>
#include <stdexcept>

extern TestheadConnection*      testheadConnection;
extern ProgramControl*          programControl;
extern BridgeStateNotification* stateNotification;
extern GenerateStateNotification* generateStateNotification;

using namespace std;
using namespace LTXC;

static vector<Uxi::SiteResultDetails> siteResults;                                                // uxi history of end of test results
static Uxi::JobLoadingDetail          jobLoadingDetail {"", 0, "", {0, 0}};                       // uxi history of job loading history
static Uxi::TesterStateDetail         testerStateDetail {"", false, false, false, false, {0, 0}}; // uxi history of tester state history
static unsigned int                   maxResults = 1000;

//-----------------------------------------------------------------------------
//  Convert "list" of selected or loaded sites to bool array.
//  overallMaxSites is the maximum loaded sites for the tester.
//  SitesList is a packed array of int's with bit0 of int[0] being site1.
//  Bits are valid up to overallMaxSites.
//  bit=1 site is enabled.  bit=0 is site disabled.

static void convertSitesListToBoolArray(int32_t overallMaxSites, const vector<int32_t>& SitesList, vector<bool>& Sites)
{
    Sites.clear();
    Sites.push_back(false);
    for (unsigned int site_index = 0; site_index < (unsigned int)overallMaxSites; site_index++)
    {
        unsigned int i = site_index / 32;
        if (i < SitesList.size())
        {
            int  data  = SitesList[i];
            int  i_bit = site_index % 32;
            int  mask  = 1 << i_bit;
            bool b     = (data & mask);
            Sites.push_back(b);
        }
    }
}

//-----------------------------------------------------------------------------

StatePublisherImpl::StatePublisherImpl()
{
}

StatePublisherImpl::~StatePublisherImpl()
{
}


void StatePublisherImpl::Subscribe(const LTXC::Uxi::StateCallback& subscriber)
{
    std::lock_guard<std::mutex> lock(subscribersLock);
    subscribers.insert(subscriber);
}

void StatePublisherImpl::Unsubscribe(const LTXC::Uxi::StateCallback& subscriber)
{
    std::lock_guard<std::mutex> lock(subscribersLock);
    subscribers.erase(subscriber);
}

void StatePublisherImpl::SendRecipeStatus(LTXC::Uxi::RecipeParseStatus ParseStatus)
{
#if UNISON_RELEASE >= 520
    EVX_RECIPE_PARSE_STATUS erps = EVX_MAX_RECIPE_PARSE_STATUS;
    switch (ParseStatus)
    {
    case LTXC::Uxi::RecipeParseStatus::Begin: erps = EVX_RECIPE_PARSE_BEGIN; break;
    case LTXC::Uxi::RecipeParseStatus::Complete: erps = EVX_RECIPE_PARSE_COMPLETE; break;
    case LTXC::Uxi::RecipeParseStatus::Fail: erps = EVX_RECIPE_PARSE_FAIL; break;
    case LTXC::Uxi::RecipeParseStatus::Abort: erps = EVX_RECIPE_PARSE_ABORT; break;
    default: break;
    }

    EvxaMutex mutexLock(evxaMutex);
    programControl->notifyRecipeStatus(erps);
#endif
}

void StatePublisherImpl::SendTesterStateChanged(LTXC::Uxi::TesterState State )
{
    EVX_TESTER_STATE evxState = MAX_EVX_TESTER_STATE;
    switch (State)
    {
    case LTXC::Uxi::TesterState::Paused: evxState = EVX_TESTER_PAUSED; break;
    case LTXC::Uxi::TesterState::Resumed: evxState = EVX_TESTER_RESUMED; break;
    case LTXC::Uxi::TesterState::PollingStarted: evxState = EVX_TESTER_POLLING_STARTED; break;
    case LTXC::Uxi::TesterState::PollingStopped: evxState = MAX_EVX_TESTER_STATE; break;
    default: throw runtime_error("SendTesterStateChanged: unrecognized state.");
    }
    // Send notification to EVXA subscribers
    STS sts;
    if (generateStateNotification)
        generateStateNotification->testerStateChange(evxState, sts);

    // Send notification to Uxi subscribers
    testerStateChanged(State);
}


vector<Uxi::SiteResultDetails> StatePublisherImpl::GetTestResultHistory()
{
    std::lock_guard<std::mutex> lock(stateLock);
    return siteResults;
}

Uxi::JobLoadingDetail StatePublisherImpl::GetJobLoadingHistory()
{
    std::lock_guard<std::mutex> lock(stateLock);
    return jobLoadingDetail;
}

Uxi::TesterStateDetail StatePublisherImpl::GetTesterStateHistory()
{
    std::lock_guard<std::mutex> lock(stateLock);
    return testerStateDetail;
}


// for when we connect to an already running session, get what information we can and use it to initialize the
// history data structures
void StatePublisherImpl::InitHistories()
{
    bool programLoaded = false;
    const char* programName(nullptr);
    bool programRunning = false;
    bool testerPaused = false;
    {
        EvxaMutex mutexLock(evxaMutex);
        programLoaded = testheadConnection->isProgramLoaded();
        if (programLoaded)
        {
            EvxaMutex mutexLock(evxaMutex);
            programName = programControl->getProgramName();
            programRunning = programControl->isProgramRunning();
            testerPaused = programControl->isTesterPaused();
        }
    }
    {
        std::lock_guard<std::mutex> lock(stateLock);

        testerStateDetail.isLoaded = programLoaded;
        testerStateDetail.programName = programName ?: "";
        testerStateDetail.isRunning = programRunning;
        testerStateDetail.isRobotPaused = testerPaused;
        testerStateDetail.isRobotPolling = false;
    }
 }


template <typename M, typename... Args>
void StatePublisherImpl::NotifySubs(M method, Args&&... args)
{
    LTXC::Uxi::TimestampData    transaction {createTimestampData()};
    std::lock_guard<std::mutex> lock(subscribersLock);
    for (auto it = subscribers.begin(); it != subscribers.end();)
    {
        try
        {
            LTXC::Uxi::StateCallback cb = *it;
            (cb.*method)(transaction, args...);
            ++it;
        }
        catch (Uipc::CommsException&)
        {
            it = subscribers.erase(it);
        }
        catch (exception&)
        {
            // Ignore any other exceptions that we may get from a client
            ++it;
        }
    }
}

void StatePublisherImpl::programLoading(const string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramLoading, message);
}

void StatePublisherImpl::programLoaded(const string& message)
{
    {
        std::lock_guard<std::mutex> lock(stateLock);
        clearJobLoading();
        
        // update tester state history
        testerStateDetail.isLoaded    = true;
        testerStateDetail.programName = message;
        testerStateDetail.timestamp   = createTimestampData();
        // end of updating tester state history
    }
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramLoaded, message);
}

void StatePublisherImpl::programLoadAborted(const string& message)
{
    {
        std::lock_guard<std::mutex> lock(stateLock);
        clearJobLoading();
    }
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramLoadAborted, message);
}

void StatePublisherImpl::programUnloaded()
{
    {
        std::lock_guard<std::mutex> lock(stateLock);
        // update tester state history
        testerStateDetail.isLoaded    = false;
        testerStateDetail.programName = "";
        testerStateDetail.timestamp   = createTimestampData();
        siteResults.clear();
        // end of updating tester state history
    }
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramUnloaded);
}

void StatePublisherImpl::programSaving()
{
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramSaving);
}

void StatePublisherImpl::programSaved(const string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramSaved, message);
}

void StatePublisherImpl::programUnloading()
{
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramUnloading);
}

void StatePublisherImpl::programLoadFailed(const std::string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramLoadFailed, message);
}

void StatePublisherImpl::programStarting(const string& message)
{
    {
        std::lock_guard<std::mutex> lock(stateLock);
        testerStateDetail.isRunning = true; // update tester state history
        testerStateDetail.timestamp = createTimestampData();
    }
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramStarting, message);
}

void StatePublisherImpl::programResetting()
{
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramResetting);
}

void StatePublisherImpl::programResetDone()
{
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramResetDone);
}

void StatePublisherImpl::focusCalibrating()
{
    NotifySubs(&LTXC::Uxi::StateCallback::FocusCalibrating);
}

void StatePublisherImpl::patternLoading()
{
    NotifySubs(&LTXC::Uxi::StateCallback::PatternLoading);
}

void StatePublisherImpl::resolvingTiming()
{
    NotifySubs(&LTXC::Uxi::StateCallback::ResolvingTiming);
}

void StatePublisherImpl::datalogFileClosed(const string& Type, const string& Filename, const string& TempFilename)
{
    NotifySubs(&LTXC::Uxi::StateCallback::DatalogFileClosed, Type, Filename, TempFilename);
}

void StatePublisherImpl::datalogFileOpened(const string& Type, const string& Filename, const string& TempFilename)
{
    NotifySubs(&LTXC::Uxi::StateCallback::DatalogFileOpened, Type, Filename, TempFilename);
}

void StatePublisherImpl::datalogFilterChanged(LTXC::Uxi::DatalogFilter Filter)
{
    NotifySubs(&LTXC::Uxi::StateCallback::DatalogFilterChanged, Filter);
}

void StatePublisherImpl::datalogFailOverrideFilterChanged()
{
    NotifySubs(&LTXC::Uxi::StateCallback::DatalogFailOverrideFilterChanged);
}

void StatePublisherImpl::breakpointChanged()
{
    NotifySubs(&LTXC::Uxi::StateCallback::BreakpointChanged);
}

void StatePublisherImpl::focusCalibrationDone()
{
    NotifySubs(&LTXC::Uxi::StateCallback::FocusCalibrationDone);
}

void StatePublisherImpl::transferProfile()
{
    NotifySubs(&LTXC::Uxi::StateCallback::TransferProfile);
}

void StatePublisherImpl::programReady()
{
    {
        std::lock_guard<std::mutex> lock(stateLock);
        testerStateDetail.isRunning = false; // update tester state history
        testerStateDetail.timestamp = createTimestampData();
    }
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramReady);
}

void StatePublisherImpl::programRunning()
{
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramRunning);
}

void StatePublisherImpl::expressionChanged(const string& ObjectName, const string& ExpressionName, const string& ExpressionValue, int Site)
{
    //cout << "~^~ " << "!!!!!!!!!!! StatePublisherImpl::expressionChanged"  << " " << ObjectName << ", " << ExpressionName << ", " << ExpressionValue << ", " << Site << endl;
    if (ExpressionName.empty())
        return;
    NotifySubs(&LTXC::Uxi::StateCallback::ExpressionChanged, ObjectName, ExpressionName, ExpressionValue, Site);
    LTXC::Uxi::TimestampData transaction {createTimestampData()};
}

void StatePublisherImpl::programLoadContinuing(const string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramLoadContinuing, message);

    // Forward this message to programLoadProgress notification
    size_t numChars = 0;
    int index = 0;
    try
    {
        // ProgramLoadContinuing messages come with a progress number at the start. This is part
        // of the utlrt load which is overall progress numbers 25-100. So adjust the number here.
        index = std::stoi(message, &numChars);
        index = (index * .75) + 25;
    }
    catch (std::exception&)
    {
    }
    // strip the number field off the front of the message plus the semi and the space
    std::string progressMessage(message.substr((numChars > 0) ? numChars+2 : 0));
    programLoadProgress(index, progressMessage);
}

void StatePublisherImpl::programLoadProgress(int32_t Index , std::string const&Message )
{
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramLoadProgress, Index, Message);
    {
        std::lock_guard<std::mutex> lock(stateLock);
        jobLoadingDetail = {Message, Index, Message, createTimestampData()};
    }
}

void StatePublisherImpl::programValidating()
{
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramValidating);
}

void StatePublisherImpl::patternLoadingOnDemand(const string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::PatternLoadingOnDemand, message);
}

void StatePublisherImpl::patternLoadContinuing(const string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::PatternLoadContinuing, message);
}

void StatePublisherImpl::programSaveContinuing(const string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramSaveContinuing, message);
}

void StatePublisherImpl::programOverlayContinuing(const string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramOverlayContinuing, message);
}

void StatePublisherImpl::atBreakpoint(const string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::AtBreakpoint, message, -1);
}

void StatePublisherImpl::summaryCompleted()
{
    NotifySubs(&LTXC::Uxi::StateCallback::SummaryCompleted);
}

void StatePublisherImpl::operatorChanged(const string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::OperatorChanged, message);
}

void StatePublisherImpl::lotIdChanged(const string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::LotIdChanged, message);
}

void StatePublisherImpl::sublotIdChanged(const string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::SublotIdChanged, message);
}

void StatePublisherImpl::waitData()
{
    NotifySubs(&LTXC::Uxi::StateCallback::WaitData);
}

void StatePublisherImpl::focusCalibrationBeginning()
{
    NotifySubs(&LTXC::Uxi::StateCallback::FocusCalibrationBeginning);
}

void StatePublisherImpl::powerFault(const string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::PowerFault, message);
}

void StatePublisherImpl::libraryCompiling()
{
    NotifySubs(&LTXC::Uxi::StateCallback::LibraryCompiling);
}

void StatePublisherImpl::libraryCompiled()
{
    NotifySubs(&LTXC::Uxi::StateCallback::LibraryCompiled);
}

void StatePublisherImpl::robotChanged(const string& message)
{
    NotifySubs(&LTXC::Uxi::StateCallback::RobotChanged, message);
}

void StatePublisherImpl::opVarSet()
{
    NotifySubs(&LTXC::Uxi::StateCallback::OpVarSet);
}

void StatePublisherImpl::patternCompiling()
{
    NotifySubs(&LTXC::Uxi::StateCallback::PatternCompiling);
}

void StatePublisherImpl::patternCompiled()
{
    NotifySubs(&LTXC::Uxi::StateCallback::PatternCompiled);
}

void StatePublisherImpl::programRunDone(const vector<LTXC::Uxi::SiteResult>& results)
{
    // if the size of consoleMEssages vector is greater than max amount of messages,
    // erase up to maxMessages + 1
    {
        std::lock_guard<std::mutex> lock(stateLock);
        if (siteResults.size() > maxResults)
            siteResults.erase(siteResults.begin(), siteResults.begin() + (siteResults.size() - maxResults) + 1);

        siteResults.push_back({results, createTimestampData()});
    }
    NotifySubs(&LTXC::Uxi::StateCallback::ProgramRunDone, results);
}

void StatePublisherImpl::testerRestarted()
{
    NotifySubs(&LTXC::Uxi::StateCallback::TesterRestarted);
}

void StatePublisherImpl::streamChange()
{
    NotifySubs(&LTXC::Uxi::StateCallback::StreamChanged);
}

void StatePublisherImpl::testerReady()
{
    NotifySubs(&LTXC::Uxi::StateCallback::TesterReady);
}

void StatePublisherImpl::alarmCleared(uint32_t Time, const string& Description)
{
    NotifySubs(&LTXC::Uxi::StateCallback::AlarmCleared, Time, Description);
}

void StatePublisherImpl::alarmSet(uint32_t Time, const string& Description)
{
    NotifySubs(&LTXC::Uxi::StateCallback::AlarmSet, Time, Description);
}

void StatePublisherImpl::testerStateChanged(LTXC::Uxi::TesterState testerState)
{
    {
        std::lock_guard<std::mutex> lock(stateLock);
        switch (testerState)
        {
        case LTXC::Uxi::TesterState::Paused:
            testerStateDetail.isRobotPaused = true;
            break;
        case LTXC::Uxi::TesterState::Resumed:
            testerStateDetail.isRobotPaused = false;
            break;
        case LTXC::Uxi::TesterState::PollingStarted:
            testerStateDetail.isRobotPolling = true;
            break;
        case LTXC::Uxi::TesterState::PollingStopped:
            testerStateDetail.isRobotPolling = false;
            break;
        default:;
        }
        testerStateDetail.timestamp = createTimestampData();
    }
    NotifySubs(&LTXC::Uxi::StateCallback::TesterStateChanged, testerState);
}

void StatePublisherImpl::waferStart(const string& waferId)
{
    NotifySubs(&LTXC::Uxi::StateCallback::WaferStart, waferId);
}

void StatePublisherImpl::waferEnd(const string& waferId)
{
    NotifySubs(&LTXC::Uxi::StateCallback::WaferEnd, waferId);
}

void StatePublisherImpl::lotStart(const string& LotId)
{
    // don't keep results from previous lot
    siteResults.clear();
    NotifySubs(&LTXC::Uxi::StateCallback::LotStart, LotId);
}


void StatePublisherImpl::lotEnd(const string& LotId)
{
    NotifySubs(&LTXC::Uxi::StateCallback::LotEnd, LotId);
}


void StatePublisherImpl::selectedSitesChange(int32_t overallMaxSites, const vector<int32_t>& selectedSitesList)
{
    vector<bool> Sites;
    convertSitesListToBoolArray(overallMaxSites, selectedSitesList, Sites);

    int32_t module = -1; // not in IMA mode

    NotifySubs(&LTXC::Uxi::StateCallback::SelectedSitesChanged, Sites, module);
}

void StatePublisherImpl::selectedSitesChangeWithModule(int32_t overallMaxSites, const vector<int32_t>& moduleSelectedSitesList, int32_t module)
{
    vector<bool> Sites;
    convertSitesListToBoolArray(overallMaxSites, moduleSelectedSitesList, Sites);

    NotifySubs(&LTXC::Uxi::StateCallback::SelectedSitesChanged, Sites, -1);
}

void StatePublisherImpl::loadedSitesChange(int32_t overallMaxSites, const vector<int32_t>& loadedSitesList)
{
    vector<bool> Sites;
    convertSitesListToBoolArray(overallMaxSites, loadedSitesList, Sites);

    int32_t module = 0; // not in IMA mode
    NotifySubs(&LTXC::Uxi::StateCallback::LoadedSitesChanged, Sites, module);
}

void StatePublisherImpl::loadedSitesChangeWithModule(int32_t overallMaxSites, const vector<int32_t>& moduleLoadedSitesList, int32_t module)
{
    vector<bool> Sites;
    convertSitesListToBoolArray(overallMaxSites, moduleLoadedSitesList, Sites);

    NotifySubs(&LTXC::Uxi::StateCallback::LoadedSitesChanged, Sites, module);
}

void StatePublisherImpl::testerMessage(const string& textMessage)
{
    NotifySubs(&LTXC::Uxi::StateCallback::TesterRestarting, textMessage);
}

void StatePublisherImpl::clearJobLoading()
{
    jobLoadingDetail = {"", 0, "", {0, 0}}; // When program has been loaded, clear out job loading detail history
}
