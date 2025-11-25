#pragma once
#include <mutex>
#include <vector>
#include <atomic>
#include <set>
#include <condition_variable>
#include "subflowsync_client/idl/SubflowSync.h"

using namespace std;

namespace stgcore {
    namespace SubflowSync {
        enum class ProgramMode
        {
            NotRunning,
            Running,
            Error,
            Reset
        };
        class SubflowSyncPublisherImpl : public stgcore::SubflowSync::SubflowSyncPublisherServant
        {
        public:
            static SubflowSyncPublisherImpl *instance();

            void Subscribe(const SubflowSyncCallback &subscriber) override;
            void Unsubscribe(const SubflowSyncCallback &subscriber) override;
            void ContinueFromSyncPoint(string &&name, bool actOnContinue) override;
            void OwnershipContextAcquired(std::vector<int32_t> &&/* resources*/ ) override;
            void FinishTest() override;
            void Error(std::string && errorMessage, bool resetAll) override;
            void Reset() override;

            bool WaitAtSyncPoint();
            void WaitAtEndOfTest();
            void GetOwnershipContext(std::vector<int32_t> const& resources, std::string const& context);
            void WaitForOwnershipContext();
            bool AlreadyReset();
            void SetAtSyncName(const string &name);
            void SetProgMode(const ProgramMode mode);
            void SetConnected(bool connected); // for unit testing, pretend like we are connected to miuserver
            inline bool GetActOnContinue() { return actOnContinue; }
            inline bool GetResetAll() { return resetAll; }
            
            template<typename Func>
            void publish(Func func);
            template<typename Func, typename... Args>
            void publish(Func func, Args... args);
            bool pingSubscribers();
            int GetTimeout();


        private:
            SubflowSyncPublisherImpl(): pMode(ProgramMode::NotRunning), actOnContinue(false), resetAll(false) {}
            ~SubflowSyncPublisherImpl() {}

            mutex mtx;
            // where are we waiting at?
            string atSyncName;
            string errorMsg;
            bool actOnContinue;
            bool resetAll;
            ProgramMode pMode;
            condition_variable syncWait;
            condition_variable endofTestWait;
            condition_variable ownershipContextWait;
            std::vector<int32_t> ownershipContextResources;
            typedef std::set<stgcore::SubflowSync::SubflowSyncCallback> callbacks_list_type;
            callbacks_list_type subscribers;
            std::atomic<bool> connected;
        };
        
        void startOfTest();

        void endOfTest();

        void notifyReset();

        void reachedSyncPoint(const string &name, stgcore::SubflowSync::PointType pointType, std::string const& context);

        void beginSerializationWithOrderMasks(const string &name, std::vector<uint32_t> &serialMapOrder, std::string const& context);
        
        void setSelectedSites(const int siteCount);

        // don't need to pass syncpoint name because when utlrt is stuck at sync point, we're stuck until we let go
        bool waitAtSyncPoint();

        // wait until Host lets it go
        void waitAtEndOfTest();

        /**
        Attempt to claim exclusive ownership to the list of resources requested
        */
        void GetOwnershipContext(std::vector<int32_t> const&/* resources*/, const std::string &/* context*/ );

        /**
        Wait until we receive the message that we have the ownership context
        */
        void WaitForOwnershipContext();
        /**
        Release ownership of the list of resources
        */
        void ReleaseOwnershipContext(std::vector<int32_t> const&/* resources*/ );
    
        // set timeout value
        void setTimeout(int timeoutMilliSeconds);
        // get timeout value
        int getTimeout();
    }
}
