#pragma once

#include "uxi/UxiIf.h"
#include "UxiUtils.h"
#include "mtplib/mtp_client.hxx"
#include <boost/circular_buffer.hpp>
#include <algorithm>
#include <iostream>
#include <set>
#include <map>


namespace LTXC {
namespace Uxi {

    //-------------------------------------------------------------------------
    //
    // This class implements the StatePublisher servant.
    //
    //-------------------------------------------------------------------------
    //
    class StatePublisherImpl : public LTXC::Uxi::StatePublisherServant
    {
        // Define the types we'll need in this library.
        using Subscribers = std::set<LTXC::Uxi::StateCallback>;
        using ObjSubscribers = std::map<std::string, Subscribers>;

    public:
        StatePublisherImpl();
        ~StatePublisherImpl();

        virtual void Subscribe(const LTXC::Uxi::StateCallback &subscriber) override;
        virtual void Unsubscribe(const LTXC::Uxi::StateCallback &Subscriber) override;
        virtual void SendTesterStateChanged(LTXC::Uxi::TesterState /* State*/ ) override;
        virtual LTXC::Uxi::JobLoadingDetail GetJobLoadingHistory() override;
        virtual LTXC::Uxi::TesterStateDetail GetTesterStateHistory() override;
        virtual std::vector<LTXC::Uxi::SiteResultDetails> GetTestResultHistory() override;

        static void programLoading(const std::string& message);
        static void programLoaded(const std::string& message);
        static void programLoadAborted(const std::string& message);
        static void programUnloaded();
        static void programSaving();
        static void programSaved(const std::string& message);
        static void programUnloading();
        static void programLoadFailed(const std::string& message);
        static void programStarting(const std::string& message);
        static void programResetting();
        static void programResetDone();
        static void focusCalibrating();
        static void patternLoading();
        static void resolvingTiming();
        static void datalogFileClosed(
                   const std::string& type,
                   const std::string& filename,
                   const std::string& tempFilename
               );
        static void datalogFileOpened(
                   const std::string& type,
                   const std::string& filename,
                   const std::string& tempFilename
               );
        static void datalogFilterChanged(LTXC::Uxi::DatalogFilter Filter);
        static void datalogFailOverrideFilterChanged();
        static void breakpointChanged();
        static void focusCalibrationDone();
        static void transferProfile();
        static void programReady();
        static void programRunning();
        static void expressionChanged(const std::string& objectName, const std::string& expressionName, const std::string& expressionValue, int site);
        static void programLoadContinuing(const std::string& message);
        static void programLoadProgress(int32_t /* Index*/ , std::string const&/* Message*/ );
        static void programValidating();
        static void patternLoadingOnDemand(const std::string& message);
        static void patternLoadContinuing(const std::string& message);
        static void programSaveContinuing(const std::string& message);
        static void programOverlayContinuing(const std::string& message);
        static void atBreakpoint(const std::string& message);
        static void summaryCompleted();
        static void operatorChanged(const std::string& message);
        static void lotIdChanged(const std::string& message);
        static void sublotIdChanged(const std::string& message);
        static void waitData();
        static void focusCalibrationBeginning();
        static void powerFault(const std::string& message);
        static void libraryCompiling();
        static void libraryCompiled();
        static void robotChanged(const std::string& message);
        static void opVarSet();
        static void patternCompiling();
        static void patternCompiled();
        static void programRunDone(const std::vector<LTXC::Uxi::SiteResult>& results);
        static void testerRestarted();
        static void streamChange();
        static void testerReady();
        static void gemRunning();
        static void alarmCleared(uint32_t time, const std::string& description);
        static void alarmSet(uint32_t time, const std::string& description);
        static void testerStateChanged(LTXC::Uxi::TesterState testerState);
        static void waferStart(const std::string& waferId);
        static void waferEnd(const std::string& waferId);
        static void lotStart(const std::string& lotId);
        static void lotEnd(const std::string& lotId);
        static void selectedSitesChange(
                   int32_t                     overallMaxSites,
                   const std::vector<int32_t>& selectedSitesList
               );
        static void selectedSitesChangeWithModule(
                   int32_t                     overallMaxSites,
                   const std::vector<int32_t>& moduleSelectedSitesList,
                   int32_t                     module
               );
        static void loadedSitesChange(
                   int32_t                     overallMaxSites,
                   const std::vector<int32_t>& loadedSitesList
               );
        static void loadedSitesChangeWithModule(
                   int32_t                     overallMaxSites,
                   const std::vector<int32_t>& moduleLoadedSitesList,
                   int32_t                     module
               );
        static void testerMessage(const std::string& textMessage);
/*
        static void gemLinkStateChanged(
                   LTXC::Uxi::GemLinkState linkState,
                   const std::string&      message
               );
        static void gemControlStateChanged(
                   LTXC::Uxi::GemControlState controlState,
                   const std::string&         message
               );
        static void gemSpoolStateChanged(
                   LTXC::Uxi::GemSpoolState spoolState,
                   const std::string&       message
               );
        static void gemTerminalMessage(const std::string& message, uint32_t messageId);
        static bool recipeDecodeAvailable(const char* recipeText);
        static void recipeDecode(const char* recipeText);
        static void recipeStatus(LTXC::Uxi::RecipeParseStatus recipeStatus);
*/
        static void programChange(EVX_PROGRAM_STATE programState, char *message);

        template <typename M, typename... Args>
        void notifySubscribers(M method, Args&&... args)
        {
            LTXC::Uxi::TimestampData transaction {createTimestampData()};
            Subscribers subscribersCopy, eraseSubscribers;
            {
                std::lock_guard<std::mutex> subscribersGuard(subscribersLock);
                subscribersCopy = subscribers;
            }
            for (auto it = subscribersCopy.begin(); it != subscribersCopy.end(); ++it)
            {
                try
                {
                    LTXC::Uxi::StateCallback cb = *it;
                    (cb.*method)(transaction, args...);
                }
                catch (Uipc::CommsException&)
                {
                    eraseSubscribers.insert(*it);
                }
                catch (std::exception&)
                {
                    // Ignore any other exceptions that we may get from a client
                }
            }
            {
                std::lock_guard<std::mutex> subscribersGuard(subscribersLock);
                for (auto it = eraseSubscribers.begin(); it != eraseSubscribers.end(); ++it)
                    subscribers.erase(*it);
            }
        }

        static std::shared_ptr<StatePublisherImpl> const& getStatePublisherImplInstance();
        static std::atomic<bool> isFromStatePublisher;

    private:
        Subscribers    subscribers;

        std::mutex stateLock;
        std::mutex subscribersLock;
        boost::circular_buffer<LTXC::Uxi::SiteResultDetails> siteResultDetails; // uxi history of end of test results
        LTXC::Uxi::JobLoadingDetail                          jobLoadingDetail;  // uxi history of job loading history
        LTXC::Uxi::TesterStateDetail                         testerStateDetail; // uxi history of tester state history

        void clearJobLoading();
    };

    std::shared_ptr<LTXC::Uipc::Servant> getStatePublisherServant();

} // End of Uxi namespace
} // End of LTXC namespace
