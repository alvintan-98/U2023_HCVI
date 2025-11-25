#include "uxi/idl/UxiIf.h"
#include <set>
#include <map>
#include <mutex>

//-----------------------------------------------------------------------------
//
// This class implements the StatePublisher servant.
//
//-----------------------------------------------------------------------------

class StatePublisherImpl : public LTXC::Uxi::StatePublisherServant
{
public:
    StatePublisherImpl();
    virtual ~StatePublisherImpl();

    virtual void Subscribe(const LTXC::Uxi::StateCallback &subscriber) override;
    virtual void Unsubscribe(const LTXC::Uxi::StateCallback &Subscriber) override;
    virtual void SendRecipeStatus(LTXC::Uxi::RecipeParseStatus ParseStatus) override;
    virtual void SendTesterStateChanged(LTXC::Uxi::TesterState /* State*/ ) override;
    virtual LTXC::Uxi::JobLoadingDetail GetJobLoadingHistory() override;
    virtual LTXC::Uxi::TesterStateDetail GetTesterStateHistory() override;
    virtual std::vector<LTXC::Uxi::SiteResultDetails> GetTestResultHistory() override;

    void programLoading(const std::string& message);
    void programLoaded(const std::string& message);
    void programLoadAborted(const std::string& message);
    void programUnloaded();
    void programSaving();
    void programSaved(const std::string& message);
    void programUnloading();
    void programLoadFailed(const std::string& message);
    void programStarting(const std::string& message);
    void programResetting();
    void programResetDone();
    void focusCalibrating();
    void patternLoading();
    void resolvingTiming();
    void datalogFileClosed(const std::string& Type, const std::string& Filename, const std::string& TempFilename);
    void datalogFileOpened(const std::string& Type, const std::string& Filename, const std::string& TempFilename);
    void datalogFilterChanged(LTXC::Uxi::DatalogFilter Filter);
    void datalogFailOverrideFilterChanged();
    void breakpointChanged();
    void focusCalibrationDone();
    void transferProfile();
    void programReady();
    void programRunning();
    void expressionChanged(const std::string& ObjectName, const std::string& ExpressionName, const std::string& ExpressionValue, int Site);
    void programLoadContinuing(const std::string& message);
    void programLoadProgress(int32_t /* Index*/ , std::string const&/* Message*/ );
    void programValidating();
    void patternLoadingOnDemand(const std::string& message);
    void patternLoadContinuing(const std::string& message);
    void programSaveContinuing(const std::string& message);
    void programOverlayContinuing(const std::string& message);
    void atBreakpoint(const std::string& message);
    void summaryCompleted();
    void operatorChanged(const std::string& message);
    void lotIdChanged(const std::string& message);
    void sublotIdChanged(const std::string& message);
    void waitData();
    void focusCalibrationBeginning();
    void powerFault(const std::string& message);
    void libraryCompiling();
    void libraryCompiled();
    void robotChanged(const std::string& message);
    void opVarSet();
    void patternCompiling();
    void patternCompiled();
    void programRunDone(const std::vector<LTXC::Uxi::SiteResult>& results);
    void testerRestarted();
    void streamChange();
    void testerReady();
    void alarmCleared(uint32_t Time, const std::string& Description);
    void alarmSet(uint32_t Time, const std::string& Description);
    void testerStateChanged(LTXC::Uxi::TesterState testerState);
    void waferStart(const std::string& waferId);
    void waferEnd(const std::string& waferId);
    void lotStart(const std::string& LotId);
    void lotEnd(const std::string& LotId);
    void selectedSitesChange(int32_t overallMaxSites, const std::vector<int32_t>& selectedSitesList);
    void selectedSitesChangeWithModule(int32_t overallMaxSites, const std::vector<int32_t>& moduleSelectedSitesList, int32_t module);
    void loadedSitesChange(int32_t overallMaxSites, const std::vector<int32_t>& loadedSitesList);
    void loadedSitesChangeWithModule(int32_t overallMaxSites, const std::vector<int32_t>& moduleLoadedSitesList, int32_t module);
    void testerMessage(const std::string& textMessage);

    // for when we connect to an already running session, get what information we can and use it to initialize the
    // history data structures
    void InitHistories();


private:
    template <typename M, typename... Args>
    void NotifySubs(M method, Args&&... args);

private:
    void clearJobLoading();
    
    std::mutex stateLock;
    std::mutex subscribersLock;
    typedef std::set<LTXC::Uxi::StateCallback> Subscribers;
    typedef std::map<std::string, Subscribers> ObjSubscribers;


    Subscribers    subscribers;
    ObjSubscribers objSubscribers;
};
