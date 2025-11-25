#include "StatePublisherImpl.h"
#include "mtplib/generate_notification.hxx"
#include "comm_utils/TraceLog.h"
#include <exception>

using namespace std;
using namespace LTXC;
using namespace Uxi;

extern SOCK_IPC utlnicSock;

namespace {

    //-------------------------------------------------------------------------
    //  Convert "list" of selected or loaded sites to bool array.
    //  overallMaxSites is the maximum loaded sites for the tester.
    //  SitesList is a packed array of int's with bit0 of int[0] being site1.
    //  Bits are valid up to overallMaxSites.
    //  bit=1 site is enabled.  bit=0 is site disabled.
    
    void convertSitesListToBoolArray(
        int32_t overallMaxSites,
        const vector<int32_t>& sitesList,
        vector<bool>& sites
    ) {
       sites.clear();
       sites.push_back(false);
       for (
           unsigned int siteIndex = 0;
           siteIndex < (unsigned int) overallMaxSites;
           siteIndex++
       ) {
          unsigned int i = siteIndex / 32;
          if (i < sitesList.size())
          {
             int data = sitesList[i];
             int iBit = siteIndex % 32;
             int mask = 1 << iBit;
             bool b = (data & mask);
             sites.push_back(b);
          }
       }
    }

} // End of anonymous namespace

std::atomic<bool> LTXC::Uxi::StatePublisherImpl::isFromStatePublisher = false;

std::shared_ptr<StatePublisherImpl> const& StatePublisherImpl::getStatePublisherImplInstance()
{
    static std::shared_ptr<StatePublisherImpl> instance = std::make_shared<StatePublisherImpl>();
    return instance;
}

std::shared_ptr<LTXC::Uipc::Servant> LTXC::Uxi::getStatePublisherServant()
{
    return StatePublisherImpl::getStatePublisherImplInstance();
}


StatePublisherImpl::StatePublisherImpl():
    siteResultDetails(1000),
    jobLoadingDetail{"", 0, "", {0, 0}},
    testerStateDetail{"", false, false, false, false, {0, 0}}
{
}


StatePublisherImpl::~StatePublisherImpl()
{
}


void StatePublisherImpl::Subscribe(const Uxi::StateCallback &subscriber)
{
    lock_guard<mutex> subscribersGuard(subscribersLock);
    subscribers.insert(subscriber);
}

void StatePublisherImpl::Unsubscribe(const Uxi::StateCallback &Subscriber)
{
    lock_guard<mutex> subscribersGuard(subscribersLock);
    subscribers.erase(Subscriber);
}


/*
void StatePublisherImpl::SendRecipeStatus(LTXC::Uxi::RecipeParseStatus ParseStatus)
{
    StatePublisherImpl::recipeStatus(ParseStatus);
}
*/

void StatePublisherImpl::SendTesterStateChanged(LTXC::Uxi::TesterState State)
{
    EVX_TESTER_STATE evxState = MAX_EVX_TESTER_STATE;
    switch (State)
    {
        case LTXC::Uxi::TesterState::Paused: evxState = EVX_TESTER_PAUSED; break;
        case LTXC::Uxi::TesterState::Resumed: evxState = EVX_TESTER_RESUMED; break;
        case LTXC::Uxi::TesterState::PollingStarted: evxState = EVX_TESTER_POLLING_STARTED; break;
        case LTXC::Uxi::TesterState::PollingStopped: evxState = EVX_TESTER_POLLING_STOPPED; break;
        case LTXC::Uxi::TesterState::RobotChangeDone: evxState = MAX_EVX_TESTER_STATE; break; // Set to max as this won't make it's way through evxa
        default: throw runtime_error("SendTesterStateChanged: unrecognized state.");
    }
    if (State != LTXC::Uxi::TesterState::RobotChangeDone)
    {
        // Send notification to EVXA subscribers
        // evxa command will send the notification in dsp_cmds.cxx
        STS sts;
        int head = 1;
        GenerateStateNotification generateStateNotification(&utlnicSock, head, sts);
        generateStateNotification.testerStateChange(evxState, sts);
    }
    else
    {
        // Send notification to Uxi subscribers
        testerStateChanged(State);
    }
}


Uxi::JobLoadingDetail StatePublisherImpl::GetJobLoadingHistory()
{
    lock_guard<mutex> stateGuard(stateLock);
    return jobLoadingDetail;
}


Uxi::TesterStateDetail StatePublisherImpl::GetTesterStateHistory()
{
    lock_guard<mutex> stateGuard(stateLock);
    return testerStateDetail;
}


vector<Uxi::SiteResultDetails> StatePublisherImpl::GetTestResultHistory()
{
    vector<Uxi::SiteResultDetails> clientSiteResultDetails;
    lock_guard<mutex> stateGuard(stateLock);
    for (const auto &detail : siteResultDetails) {
        clientSiteResultDetails.push_back(detail);
    }
    return clientSiteResultDetails;
}


void StatePublisherImpl::programLoading(const std::string& message) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramLoading, message);
}


void StatePublisherImpl::programLoaded(const std::string& message) {
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << std::endl;
    std::shared_ptr<StatePublisherImpl> statePublisher = getStatePublisherImplInstance();
    {
        std::lock_guard<std::mutex> stateGuard(statePublisher->stateLock);
        statePublisher->clearJobLoading(); // When program has been loaded, clear out job loading detail history

        // update tester state history
        statePublisher->testerStateDetail.isLoaded    = true;
        statePublisher->testerStateDetail.programName = message;
        statePublisher->testerStateDetail.timestamp   = createTimestampData();
        // end of updating tester state history
    }
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramLoaded, message);
}


void StatePublisherImpl::programLoadAborted(const std::string& message) {
    std::shared_ptr<StatePublisherImpl> statePublisher = getStatePublisherImplInstance();
    {
        std::lock_guard<std::mutex> stateGuard(statePublisher->stateLock);
        statePublisher->clearJobLoading(); // When program has been loaded, clear out job loading detail history
    }
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramLoadAborted, message);
}


void StatePublisherImpl::programUnloaded() {
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << std::endl;
    std::shared_ptr<StatePublisherImpl> statePublisher = getStatePublisherImplInstance();
    {
        std::lock_guard<std::mutex> stateGuard(statePublisher->stateLock);
        // update tester state history
        statePublisher->testerStateDetail.isLoaded    = false;
        statePublisher->testerStateDetail.programName = "";
        statePublisher->testerStateDetail.timestamp   = createTimestampData();
        statePublisher->siteResultDetails.clear();
        // end of updating tester state history
    }
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramUnloaded);
}


void StatePublisherImpl::programSaving() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramSaving);
}


void StatePublisherImpl::programSaved(const std::string& message) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramSaved, message);
}


void StatePublisherImpl::programUnloading() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramUnloading);
}


void StatePublisherImpl::programLoadFailed(const std::string& message) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramLoadFailed, message);
}


void StatePublisherImpl::programStarting(const std::string& message) {
    std::shared_ptr<StatePublisherImpl> statePublisher = getStatePublisherImplInstance();
    {
        std::lock_guard<std::mutex> stateGuard(statePublisher->stateLock);
        statePublisher->testerStateDetail.isRunning = true; // update tester state history
        statePublisher->testerStateDetail.timestamp = createTimestampData();
    }
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramStarting, message);
}


void StatePublisherImpl::programResetting() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramResetting);
}


void StatePublisherImpl::programResetDone() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramResetDone);
}


void StatePublisherImpl::focusCalibrating() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::FocusCalibrating);
}


void StatePublisherImpl::patternLoading() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::PatternLoading);
}


void StatePublisherImpl::resolvingTiming() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ResolvingTiming);
}


void StatePublisherImpl::datalogFileClosed(
    const std::string& type,
    const std::string& filename,
    const std::string& tempFilename
) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::DatalogFileClosed, type, filename, tempFilename);
}


void StatePublisherImpl::datalogFileOpened(
    const std::string& type,
    const std::string& filename,
    const std::string& tempFilename
) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::DatalogFileOpened, type, filename, tempFilename);
}

void StatePublisherImpl::datalogFilterChanged(LTXC::Uxi::DatalogFilter Filter) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::DatalogFilterChanged, Filter);
}


void StatePublisherImpl::datalogFailOverrideFilterChanged() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::DatalogFailOverrideFilterChanged);
}


void StatePublisherImpl::breakpointChanged() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::BreakpointChanged);
}


void StatePublisherImpl::focusCalibrationDone() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::FocusCalibrationDone);
}


void StatePublisherImpl::transferProfile() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::TransferProfile);
}


void StatePublisherImpl::programReady() {
    std::shared_ptr<StatePublisherImpl> statePublisher = getStatePublisherImplInstance();
    {
        std::lock_guard<std::mutex> stateGuard(statePublisher->stateLock);
        statePublisher->testerStateDetail.isRunning = false; // update tester state history
        statePublisher->testerStateDetail.timestamp = createTimestampData();
    }
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramReady);
}


void StatePublisherImpl::programRunning() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramRunning);
}

void StatePublisherImpl::expressionChanged(const std::string& objectName, const std::string& expressionName, const std::string& expressionValue, int site)
{
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ExpressionChanged, objectName, expressionName, expressionValue, site);
}

void StatePublisherImpl::programLoadContinuing(const std::string& message) {

    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramLoadContinuing, message);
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

void StatePublisherImpl::programLoadProgress(int32_t index, std::string const& message )
{
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "index: " << index << ", message: " << message << std::endl;
    std::shared_ptr<StatePublisherImpl> statePublisher = getStatePublisherImplInstance();
    {
        std::lock_guard<std::mutex> stateGuard(statePublisher->stateLock);
        statePublisher->jobLoadingDetail = {message, index, message, createTimestampData()};
    }
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramLoadProgress, index, message);
}

void StatePublisherImpl::programValidating() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramValidating);
}


void StatePublisherImpl::patternLoadingOnDemand(const std::string& message) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::PatternLoadingOnDemand, message);
}


void StatePublisherImpl::patternLoadContinuing(const std::string& message) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::PatternLoadContinuing, message);
}


void StatePublisherImpl::programSaveContinuing(const std::string& message) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramSaveContinuing, message);
}


void StatePublisherImpl::programOverlayContinuing(const std::string& message) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramOverlayContinuing, message);
}


void StatePublisherImpl::atBreakpoint(const std::string& message) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::AtBreakpoint, message, -1);
}


void StatePublisherImpl::summaryCompleted() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::SummaryCompleted);
}


void StatePublisherImpl::operatorChanged(const std::string& message) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::OperatorChanged, message);
}


void StatePublisherImpl::lotIdChanged(const std::string& message) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::LotIdChanged, message);
}


void StatePublisherImpl::sublotIdChanged(const std::string& message) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::SublotIdChanged, message);
}


void StatePublisherImpl::waitData() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::WaitData);
}


void StatePublisherImpl::focusCalibrationBeginning() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::FocusCalibrationBeginning);
}


void StatePublisherImpl::powerFault(const std::string& message) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::PowerFault, message);
}


void StatePublisherImpl::libraryCompiling() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::LibraryCompiling);
}


void StatePublisherImpl::libraryCompiled() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::LibraryCompiled);
}


void StatePublisherImpl::robotChanged(const std::string& message) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::RobotChanged, message);
}


void StatePublisherImpl::opVarSet() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::OpVarSet);
}


void StatePublisherImpl::patternCompiling() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::PatternCompiling);
}


void StatePublisherImpl::patternCompiled() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::PatternCompiled);
}


void StatePublisherImpl::programRunDone(const std::vector<LTXC::Uxi::SiteResult>& results) {
    std::shared_ptr<StatePublisherImpl> statePublisher = getStatePublisherImplInstance();
    {
        std::lock_guard<std::mutex> stateGuard(statePublisher->stateLock);
        statePublisher->siteResultDetails.push_back({results, createTimestampData()});
    }
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::ProgramRunDone, results);
}


void StatePublisherImpl::testerRestarted() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::TesterRestarted);
}


void StatePublisherImpl::streamChange() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::StreamChanged);
}


void StatePublisherImpl::testerReady() {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::TesterReady);
}


void StatePublisherImpl::alarmCleared(uint32_t time, const std::string& description) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::AlarmCleared, time, description);
}


void StatePublisherImpl::alarmSet(uint32_t time, const std::string& description) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::AlarmSet, time, description);
}


void StatePublisherImpl::testerStateChanged(LTXC::Uxi::TesterState testerState) {
    std::shared_ptr<StatePublisherImpl> statePublisher = getStatePublisherImplInstance();
    {
        std::lock_guard<std::mutex> stateGuard(statePublisher->stateLock);
        switch (testerState)
        {
            case LTXC::Uxi::TesterState::Paused:
                statePublisher->testerStateDetail.isRobotPaused = true;
                break;
            case LTXC::Uxi::TesterState::Resumed:
                statePublisher->testerStateDetail.isRobotPaused = false;
                break;
            case LTXC::Uxi::TesterState::PollingStarted:
                statePublisher->testerStateDetail.isRobotPolling = true;
                break;
            case LTXC::Uxi::TesterState::PollingStopped:
                statePublisher->testerStateDetail.isRobotPolling = false;
                break;
            default:;
        }
        statePublisher->testerStateDetail.timestamp = createTimestampData();
    }
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::TesterStateChanged, testerState);
}


void StatePublisherImpl::waferStart(const std::string& waferId) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::WaferStart, waferId);
}


void StatePublisherImpl::waferEnd(const std::string& waferId) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::WaferEnd, waferId);
}


void StatePublisherImpl::lotStart(const std::string& lotId) {
    std::shared_ptr<StatePublisherImpl> statePublisher = getStatePublisherImplInstance();
    {
        std::lock_guard<std::mutex> stateGuard(statePublisher->stateLock);
        // don't keep results from previous lot
        statePublisher->siteResultDetails.clear();
    }
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::LotStart, lotId);
}


void StatePublisherImpl::lotEnd(const std::string& lotId) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::LotEnd, lotId);
}

void StatePublisherImpl::selectedSitesChange(
    int32_t                     overallMaxSites,
    const std::vector<int32_t>& selectedSitesList
) {
    vector<bool> sites;
    convertSitesListToBoolArray(overallMaxSites, selectedSitesList, sites);

    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::SelectedSitesChanged, sites, -1);
}


void StatePublisherImpl::selectedSitesChangeWithModule(
    int32_t                     overallMaxSites,
    const std::vector<int32_t>& moduleSelectedSitesList,
    int32_t                     module
) {
    vector<bool> sites;
    convertSitesListToBoolArray(overallMaxSites, moduleSelectedSitesList, sites);

    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::SelectedSitesChanged, sites, -1);
}


void StatePublisherImpl::loadedSitesChange(
    int32_t                     overallMaxSites,
    const std::vector<int32_t>& loadedSitesList
) {
    vector<bool> sites;
    convertSitesListToBoolArray(overallMaxSites, loadedSitesList, sites);

    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::LoadedSitesChanged, sites, -1);
}


void StatePublisherImpl::loadedSitesChangeWithModule(
    int32_t                     overallMaxSites,
    const std::vector<int32_t>& moduleLoadedSitesList,
    int32_t                     module
) {
    vector<bool> sites;
    convertSitesListToBoolArray(overallMaxSites, moduleLoadedSitesList, sites);

    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::LoadedSitesChanged, sites, -1);
}


void StatePublisherImpl::testerMessage(const std::string& textMessage) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::TesterRestarting, textMessage);
}

/*
void StatePublisherImpl::gemLinkStateChanged(
    LTXC::Uxi::GemLinkState linkState,
    const std::string&      message
) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::GemLinkStateChanged, linkState, message);
}


void StatePublisherImpl::gemControlStateChanged(
    LTXC::Uxi::GemControlState controlState,
    const std::string&         message
) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::GemControlStateChanged, controlState, message);
}


void StatePublisherImpl::gemSpoolStateChanged(
    LTXC::Uxi::GemSpoolState spoolState,
    const std::string&       message
) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::GemSpoolStateChanged, spoolState, message);
}


void StatePublisherImpl::gemTerminalMessage(const std::string& message, uint32_t messageId) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::GemTerminalMessage, message, messageId);
}


bool StatePublisherImpl::recipeDecodeAvailable(const char* recipeText) {
    LTXC::Uxi::TimestampData transaction {createTimestampData()};
    std::shared_ptr<StatePublisherImpl> statePublisher = getStatePublisherImplInstance();
    Subscribers subscribersCopy, eraseSubscribers;
    {
        std::lock_guard<std::mutex> subscribersGuard(statePublisher->subscribersLock);
        subscribersCopy = statePublisher->subscribers;
    }
    for (auto it = subscribersCopy.begin(); it != subscribersCopy.end(); ++it)
    {
        try
        {
            LTXC::Uxi::StateCallback cb = *it;

            if (cb.RecipeDecodeAvailable(transaction, recipeText))
            {
                // Send the client the recipe to parse
                cb.DecodeRecipe(transaction, recipeText);
                return true;
            }
        }
        catch (Uipc::CommsException&)
        {
            eraseSubscribers.insert(*it);
        }
        catch (exception&)
        {
            // Ignore any other exceptions that we may get from a client
        }
    }
    if (!eraseSubscribers.empty())
    {
        std::lock_guard<std::mutex> subscribersGuard(statePublisher->subscribersLock);
        for (auto it = eraseSubscribers.begin(); it != eraseSubscribers.end(); ++it)
        {
            statePublisher->subscribers.erase(*it);
        }
    }

    return false;
}


void StatePublisherImpl::recipeDecode(const char* recipeText) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::DecodeRecipe, recipeText);
}


void StatePublisherImpl::recipeStatus(LTXC::Uxi::RecipeParseStatus recipeStatus) {
    getStatePublisherImplInstance()->notifySubscribers(&LTXC::Uxi::StateCallback::RecipeStatus, recipeStatus);
}
*/

void StatePublisherImpl::programChange(
    EVX_PROGRAM_STATE programState,
    char *message
) {

    switch (programState)
    {
    case EVX_PROGRAM_LOADING:
        programLoading(message);
        break;
    case EVX_PROGRAM_LOADED:
        programLoaded(message);
        break;
    case EVX_PROGRAM_UNLOADING:
        programUnloading();
        break;
    case EVX_PROGRAM_UNLOADED:
        programUnloaded();
        break;
    case EVX_PROGRAM_SAVING:
        break;  // Never happens
    case EVX_ENVISION_SAVING:
        programSaving();
        break;
    case EVX_PROGRAM_SAVED:
        programSaved(message);
        break;
    case EVX_PROGRAM_START:
        programStarting(message);
        break;
    case EVX_PROGRAM_READY:
        programReady();
        break;
    case EVX_PROGRAM_RUNNING:
        programRunning();
        break;
    case EVX_PROGRAM_LOAD_CONT:
        programLoadContinuing(message);
        break;
    case EVX_PROGRAM_SAVE_CONT:
        programSaveContinuing(message);
        break;
    case EVX_SUMMARY_COMPLETE:
        summaryCompleted();
        break;
    case EVX_AT_EVX_BREAKPOINT:
        atBreakpoint(message);
        break;
    case EVX_PROGRAM_BREAK_CHANGE:
        breakpointChanged();
        break;
    case EVX_ENVISION_DLOG_CHANGE:
        {
            LTXC::Uxi::DatalogFilter filter = LTXC::Uxi::DatalogFilter::Clear; // default state, means we don't know
            if (message)
            {
                if (strcmp(message, "FilterOn") == 0)
                    filter = LTXC::Uxi::DatalogFilter::On;
                else if (strcmp(message, "FilterOff") == 0)
                    filter = LTXC::Uxi::DatalogFilter::Off;
                else if (strcmp(message, "FailOnly") == 0)
                    filter = LTXC::Uxi::DatalogFilter::Fail;
                else if (strcmp(message, "AsTriggered") == 0)
                    filter = LTXC::Uxi::DatalogFilter::Trigger;
                else if (strcmp(message, "FuncPattern") == 0)
                    filter = LTXC::Uxi::DatalogFilter::FailFunPat;
                else if (strcmp(message, "FuncWaveform") == 0)
                    filter = LTXC::Uxi::DatalogFilter::FailFunWave;
            }
            datalogFilterChanged(filter);
        }
        break;
    case EVX_PROGRAM_OVERRIDE_CHANGE:
        datalogFailOverrideFilterChanged();
        break;
    case EVX_PROGRAM_CALIBRATING:
        focusCalibrating();
        break;
    case EVX_PROGRAM_BEGIN_CALIBRATION:
        focusCalibrationBeginning();
        break;
    case EVX_PROGRAM_CALIBRATING_DONE:
        focusCalibrationDone();
        break;
    case EVX_PROGRAM_LOT_ID_CHANGE:
        lotIdChanged(message);
        break;
    case EVX_PROGRAM_OPERATOR_CHANGE:
        operatorChanged(message);
        break;
    case EVX_PROGRAM_ON_LOAD_CONT:
        patternLoadContinuing(message);
        break;
    case EVX_PROGRAM_PATLOADING:
        patternLoading();
        break;
    case EVX_PROGRAM_ON_DEMAND_CONT:
        patternLoadingOnDemand(message);
        break;
    case EVX_POWER_FAULT:
        powerFault(message);
        break;
    case EVX_PROGRAM_OVERLAY_CONT:
        programOverlayContinuing(message);
        break;
    case EVX_PROGRAM_RESET_DONE:
        programResetDone();
        break;
    case EVX_PROGRAM_RESET:
        programResetting();
        break;
    case EVX_PROGRAM_VALIDATING:
        programValidating();
        break;
    case EVX_PROGRAM_RESOLVING:
        resolvingTiming();
        break;
    case EVX_PROGRAM_ROBOT_CHANGE:
        robotChanged(message);
        break;
    case EVX_PROGRAM_SUBLOT_ID_CHANGE:
        sublotIdChanged(message);
        break;
    case EVX_PROGRAM_TRANSFER_PROFILE:
        transferProfile();
        break;
    case EVX_PROGRAM_WAIT_DATA:
        waitData();
        break;
    case EVX_PROGRAM_LOAD_FAILED:
        programLoadFailed(message);
        break;
    case EVX_PROGRAM_LIBCOMPILED:
        libraryCompiled();
        break;
    case EVX_PROGRAM_LIBCOMPILING:
        libraryCompiling();
        break;
    case EVX_PROGRAM_SET_OPVAR_DONE:
        opVarSet();
        break;
    case EVX_PROGRAM_PATCOMPILED:
        patternCompiled();
        break;
    case EVX_PROGRAM_PATCOMPILING:
        patternCompiling();
        break;
    case EVX_PROGRAM_ABORT_LOAD:
        programLoadAborted(message);
        break;
    }
    
    return;
}

void StatePublisherImpl::clearJobLoading()
{
    jobLoadingDetail = {"", 0, "", {0, 0}}; // When program has been loaded, clear out job loading detail history
}
