#include "uipc/UipcClient.h"
#include "uipc/UipcException.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcTraits.h"
#include <string>
#include <vector>

#pragma once

#ifndef SUPPORTS_OVERRIDE_AND_CONSTEXPR
#if __linux__ && !defined(__clang__)
#define SUPPORTS_OVERRIDE_AND_CONSTEXPR ((__GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__) > 40600)
#else
#define SUPPORTS_OVERRIDE_AND_CONSTEXPR 1
#endif
#endif
#ifndef CLASS_MEMBER_OVERRIDE
#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
#define CLASS_MEMBER_OVERRIDE override
#else
#define CLASS_MEMBER_OVERRIDE
#endif
#endif

namespace stgcore
{
    /**
    * This defined the UIPC interface used to coordinate SubflowSync
    * across multiple MIMA modules
    */
    namespace SubflowSync
    {
        enum class PointType
        {
            Align,
            BeginSerialization,
            BeginSingleExecution,
            EndSerialization,
            EndSingleExecution
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(PointType lh,PointType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        /**
        * Callback function that runs in the MIMA host.
        */
        class SubflowSyncCallback : public LTXC::Uipc::Client
        {
        public:
            SubflowSyncCallback();
            SubflowSyncCallback(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            SubflowSyncCallback(const LTXC::Uipc::Object &obj);
            SubflowSyncCallback &operator=(const LTXC::Uipc::Object &obj);
            virtual ~SubflowSyncCallback();

            static const uint32_t uipcClassId = 1293011473U;

            /**
            * Tester modules will call these APIs to notify the MIMA host
            * that a test run is being executed. This allows the host to release
                        * modules SyncPoints before ending the full testrun. (If module 0 ends
                        * the test, but 1 hits a Sync, then let 1 go on.)
                        * 
                        * Need the extra message here to stay in the same communication 
                        * channel here (and not use-EVXA message) b/c EVXA message is aggregated
                        * and we need per-module information.
            */
            void StartOfTest(); 
            void EndOfTest(); 
            void NotifyReset(bool requestResetAll); 
            /**
            Tester modules will call this API to notify the MIMA host
            that a sync point has been reached.
                        MIMA host will call ContinueFromSyncPoint after all modules
                        have registered the syncPoint has been reached
            */
            void ReachedSyncPoint(const std::string &syncPointName, stgcore::SubflowSync::PointType pointType, const std::string &context); 
            /**
            Instead of the overhead of 2 calls (set order then reachedSync) or an extra arg to 
            ReachedSyncPoint which is only valid for a PointType of BeginSerialization, there is this 
                        function to set the module release order based on a SerialMap
            */
            void BeginSerializationWithOrder(const std::string &syncPointName, const std::vector<int32_t> &serialMapOrder, const std::string &context); 
            /**
            Instead of the overhead of 2 calls (set order then reachedSync) or an extra arg to 
            ReachedSyncPoint which is only valid for a PointType of BeginSerialization, there is this 
                        function to set the module release order based on a SerialMap.
                        Note: serialMapOrder is an array of bitmasks with each element representing one or more instances
            */
            void BeginSerializationWithOrderMasks(const std::string &syncPointName, const std::vector<uint32_t> &serialMapOrder, const std::string &context); 
            /**
            Modules need to report number of selected sites as Ghost skips execution
            for objects (flows) when there are no selected sites.
            */
            void SetNumSelectedSites(int32_t siteCount); 
            /**
            Attempt to claim exclusive ownership to the list of resources requested
            */
            void GetOwnershipContext(const std::vector<int32_t> &resources, const std::string &context); 
            /**
            Release ownership of the list of resources
            */
            void ReleaseOwnershipContext(const std::vector<int32_t> &resources); 
            /**
            Sets the instancing timeout in milliSeconds, which will be checked ever .1 seconds
            Last time received from all instances will take precedence
            */
            void SetInstanceTimeout(int32_t timeoutMilliSeconds); 
            /**
            Gets the current timeout value in milliseconds
            */
            int32_t GetInstanceTimeout(); 
        };

        /**
        * Callback function that runs in the MIMA host.
        */
        class SubflowSyncCallbackServant : virtual public LTXC::Uipc::Servant
        {
        public:
            SubflowSyncCallbackServant();
            virtual ~SubflowSyncCallbackServant();

            static const uint32_t uipcClassId = 1293011473U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            * Tester modules will call these APIs to notify the MIMA host
            * that a test run is being executed. This allows the host to release
                        * modules SyncPoints before ending the full testrun. (If module 0 ends
                        * the test, but 1 hits a Sync, then let 1 go on.)
                        * 
                        * Need the extra message here to stay in the same communication 
                        * channel here (and not use-EVXA message) b/c EVXA message is aggregated
                        * and we need per-module information.
            */
            virtual void StartOfTest() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void EndOfTest() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void NotifyReset(bool /* requestResetAll*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Tester modules will call this API to notify the MIMA host
            that a sync point has been reached.
                        MIMA host will call ContinueFromSyncPoint after all modules
                        have registered the syncPoint has been reached
            */
            virtual void ReachedSyncPoint(std::string &&/* syncPointName*/ , stgcore::SubflowSync::PointType /* pointType*/ , std::string &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Instead of the overhead of 2 calls (set order then reachedSync) or an extra arg to 
            ReachedSyncPoint which is only valid for a PointType of BeginSerialization, there is this 
                        function to set the module release order based on a SerialMap
            */
            virtual void BeginSerializationWithOrder(std::string &&/* syncPointName*/ , std::vector<int32_t> &&/* serialMapOrder*/ , std::string &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Instead of the overhead of 2 calls (set order then reachedSync) or an extra arg to 
            ReachedSyncPoint which is only valid for a PointType of BeginSerialization, there is this 
                        function to set the module release order based on a SerialMap.
                        Note: serialMapOrder is an array of bitmasks with each element representing one or more instances
            */
            virtual void BeginSerializationWithOrderMasks(std::string &&/* syncPointName*/ , std::vector<uint32_t> &&/* serialMapOrder*/ , std::string &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Modules need to report number of selected sites as Ghost skips execution
            for objects (flows) when there are no selected sites.
            */
            virtual void SetNumSelectedSites(int32_t /* siteCount*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Attempt to claim exclusive ownership to the list of resources requested
            */
            virtual void GetOwnershipContext(std::vector<int32_t> &&/* resources*/ , std::string &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Release ownership of the list of resources
            */
            virtual void ReleaseOwnershipContext(std::vector<int32_t> &&/* resources*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Sets the instancing timeout in milliSeconds, which will be checked ever .1 seconds
            Last time received from all instances will take precedence
            */
            virtual void SetInstanceTimeout(int32_t /* timeoutMilliSeconds*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Gets the current timeout value in milliseconds
            */
            virtual int32_t GetInstanceTimeout() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            SubflowSyncCallbackServant(const SubflowSyncCallbackServant &) = delete;
            SubflowSyncCallbackServant &operator=(const SubflowSyncCallbackServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        /**
        Publisher interface that runs on the tester modules
        */
        class SubflowSyncPublisher : public LTXC::Uipc::Client
        {
        public:
            SubflowSyncPublisher();
            SubflowSyncPublisher(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            SubflowSyncPublisher(const LTXC::Uipc::Object &obj);
            SubflowSyncPublisher &operator=(const LTXC::Uipc::Object &obj);
            virtual ~SubflowSyncPublisher();

            static const uint32_t uipcClassId = 610375927U;

            /**
            MIMA host will subscribe to notifications from the tester modules
            */
            void Subscribe(const stgcore::SubflowSync::SubflowSyncCallback &callback); 
            /**
            There's no reason to unsubscribe, this is provided for completeness.
            */
            void Unsubscribe(const stgcore::SubflowSync::SubflowSyncCallback &callback); 
            /**
            MIMA host will monitor the ReachedSyncPoint messages.
            When all tester modules have registered that they are waiting
                        on a sync point (or finished the subflow), the MIMA host
                        will call this function to tell them to continue.
            
                        actOnContinue is true if the release is an actionable release (ie an instance 
                        from ExecuteOnOne that got picked)
            */
            void ContinueFromSyncPoint(const std::string &syncPointName, bool actOnContinue); 
            /**
            Ownership has been granted to the list of resources being passed
            */
            void OwnershipContextAcquired(const std::vector<int32_t> &resources); 
            /**
            MIMA host will monitor the ReachedEndOfTest messages. 
            When all tester modules have registered that they are 
                        finished, the MIMA host will call this function to tell
                        them to continue
            */
            void FinishTest(); 
            /**
            MIMA host will monitor the instance sync point messages. 
            When a tester module has a sync issue with another module,
                        handle the error and exit.
            */
            void Error(const std::string &errorMessage, bool resetAll); 
            /**
            MIMA host notifies modules to Reset instead of waiting if they hit a SyncPoint.
            */
            void Reset(); 
        };

        /**
        Publisher interface that runs on the tester modules
        */
        class SubflowSyncPublisherServant : virtual public LTXC::Uipc::Servant
        {
        public:
            SubflowSyncPublisherServant();
            virtual ~SubflowSyncPublisherServant();

            static const uint32_t uipcClassId = 610375927U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            MIMA host will subscribe to notifications from the tester modules
            */
            virtual void Subscribe(const stgcore::SubflowSync::SubflowSyncCallback &/* callback*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            There's no reason to unsubscribe, this is provided for completeness.
            */
            virtual void Unsubscribe(const stgcore::SubflowSync::SubflowSyncCallback &/* callback*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            MIMA host will monitor the ReachedSyncPoint messages.
            When all tester modules have registered that they are waiting
                        on a sync point (or finished the subflow), the MIMA host
                        will call this function to tell them to continue.
            
                        actOnContinue is true if the release is an actionable release (ie an instance 
                        from ExecuteOnOne that got picked)
            */
            virtual void ContinueFromSyncPoint(std::string &&/* syncPointName*/ , bool /* actOnContinue*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Ownership has been granted to the list of resources being passed
            */
            virtual void OwnershipContextAcquired(std::vector<int32_t> &&/* resources*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            MIMA host will monitor the ReachedEndOfTest messages. 
            When all tester modules have registered that they are 
                        finished, the MIMA host will call this function to tell
                        them to continue
            */
            virtual void FinishTest() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            MIMA host will monitor the instance sync point messages. 
            When a tester module has a sync issue with another module,
                        handle the error and exit.
            */
            virtual void Error(std::string &&/* errorMessage*/ , bool /* resetAll*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            MIMA host notifies modules to Reset instead of waiting if they hit a SyncPoint.
            */
            virtual void Reset() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            SubflowSyncPublisherServant(const SubflowSyncPublisherServant &) = delete;
            SubflowSyncPublisherServant &operator=(const SubflowSyncPublisherServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, stgcore::SubflowSync::PointType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, stgcore::SubflowSync::PointType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::stgcore::SubflowSync::PointType> : std::true_type
        {
        public:
            static constexpr const char * name = "stgcore::SubflowSync::PointType";
            static const size_t numElements = 5;
            static constexpr const char * names[5] = { "Align", "BeginSerialization", "BeginSingleExecution", "EndSerialization", "EndSingleExecution", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::stgcore::SubflowSync::SubflowSyncCallback> : std::true_type
        {
        public:
            static constexpr const char * name = "stgcore::SubflowSync::SubflowSyncCallback";
            static const size_t numElements = 11;
            static constexpr const char * names[11] = { "StartOfTest", "EndOfTest", "NotifyReset", "ReachedSyncPoint", "BeginSerializationWithOrder", "BeginSerializationWithOrderMasks", "SetNumSelectedSites", "GetOwnershipContext", "ReleaseOwnershipContext", "SetInstanceTimeout", "GetInstanceTimeout", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::stgcore::SubflowSync::SubflowSyncPublisher> : std::true_type
        {
        public:
            static constexpr const char * name = "stgcore::SubflowSync::SubflowSyncPublisher";
            static const size_t numElements = 7;
            static constexpr const char * names[7] = { "Subscribe", "Unsubscribe", "ContinueFromSyncPoint", "OwnershipContextAcquired", "FinishTest", "Error", "Reset", };
        };
    }
}
#endif

