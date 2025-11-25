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

#include "ProgramEventsData.h"
#include "UxiDefs.h"
namespace LTXC
{
    namespace Uxi
    {
        /**
        * Event types
        */
        enum class ProgramEventType
        {
            LotStart, ///< used to identify start of lot information
            TesterOs, ///< used to identify tester os events like starting/exiting and user mode change
            RunStart, ///< used to identify start of wafer/strip
            RunSummary, ///< used for partial & final summary of Run
            StartOfTest, ///< used for program execution start
            EndOfTest, ///< used for program execution end
            TestData, ///< used for a test data
            Halt,
            MaintStart, ///< used for starting a maintenance (DCV) execution (not yet implemented)
            MaintEnd, ///< used for the end of a maintenance (DCV) execution (not yet implemented)
            FileChange, ///< used for opening/closing/moving/etc of datalog files
            TestProgramSetupInfo, ///< used to send program information (not yet implemented)
            TestProgramLoad, ///< used for test program load/unload information
            Configuration ///< used for tester configuration (SW info, HW info) information
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(ProgramEventType lh,ProgramEventType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        /**
        * Callback functions to use for the program events
        */
        class ProgramEventsCallback : public LTXC::Uipc::Client
        {
        public:
            ProgramEventsCallback();
            ProgramEventsCallback(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            ProgramEventsCallback(const LTXC::Uipc::Object &obj);
            ProgramEventsCallback &operator=(const LTXC::Uipc::Object &obj);
            virtual ~ProgramEventsCallback();

            static const uint32_t uipcClassId = 3307303374U;

            void testerOs(const LTXC::Uxi::TesterOsData &data); 
            void lotStart(const LTXC::Uxi::LotStartData &data); 
            void runStart(const LTXC::Uxi::RunStartData &data); 
            void runSummary(const LTXC::Uxi::RunSummaryData &data); 
            void startOfTest(const LTXC::Uxi::StartOfTestData &data); 
            void endOfTest(const LTXC::Uxi::EndOfTestData &data); 
            void testData(const LTXC::Uxi::TestDataData &data); 
            /**
            oid programSetupInfo(in ProgramSetupInfoData data) nowait;
            */
            void testProgramLoad(const LTXC::Uxi::TestProgramLoadData &data); 
            void fileChange(const LTXC::Uxi::FileChangeData &data); 
            void configuration(const LTXC::Uxi::ConfigurationData &data); 
        };

        /**
        * Callback functions to use for the program events
        */
        class ProgramEventsCallbackServant : virtual public LTXC::Uipc::Servant
        {
        public:
            ProgramEventsCallbackServant();
            virtual ~ProgramEventsCallbackServant();

            static const uint32_t uipcClassId = 3307303374U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void testerOs(LTXC::Uxi::TesterOsData &&/* data*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void lotStart(LTXC::Uxi::LotStartData &&/* data*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void runStart(LTXC::Uxi::RunStartData &&/* data*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void runSummary(LTXC::Uxi::RunSummaryData &&/* data*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void startOfTest(LTXC::Uxi::StartOfTestData &&/* data*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void endOfTest(LTXC::Uxi::EndOfTestData &&/* data*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void testData(LTXC::Uxi::TestDataData &&/* data*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            oid programSetupInfo(in ProgramSetupInfoData data) nowait;
            */
            virtual void testProgramLoad(LTXC::Uxi::TestProgramLoadData &&/* data*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void fileChange(LTXC::Uxi::FileChangeData &&/* data*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void configuration(LTXC::Uxi::ConfigurationData &&/* data*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            ProgramEventsCallbackServant(const ProgramEventsCallbackServant &) = delete;
            ProgramEventsCallbackServant &operator=(const ProgramEventsCallbackServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class ProgramEventsPublisher : public LTXC::Uipc::Client
        {
        public:
            ProgramEventsPublisher();
            ProgramEventsPublisher(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            ProgramEventsPublisher(const LTXC::Uipc::Object &obj);
            ProgramEventsPublisher &operator=(const LTXC::Uipc::Object &obj);
            virtual ~ProgramEventsPublisher();

            static const uint32_t uipcClassId = 847603465U;

            void subscribe(LTXC::Uxi::ProgramEventType type, const LTXC::Uxi::ProgramEventsCallback &subscriber); 
            void unsubscribe(LTXC::Uxi::ProgramEventType type, const LTXC::Uxi::ProgramEventsCallback &subscriber); 
        };

        class ProgramEventsPublisherServant : virtual public LTXC::Uipc::Servant
        {
        public:
            ProgramEventsPublisherServant();
            virtual ~ProgramEventsPublisherServant();

            static const uint32_t uipcClassId = 847603465U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void subscribe(LTXC::Uxi::ProgramEventType /* type*/ , const LTXC::Uxi::ProgramEventsCallback &/* subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void unsubscribe(LTXC::Uxi::ProgramEventType /* type*/ , const LTXC::Uxi::ProgramEventsCallback &/* subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            ProgramEventsPublisherServant(const ProgramEventsPublisherServant &) = delete;
            ProgramEventsPublisherServant &operator=(const ProgramEventsPublisherServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::ProgramEventType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::ProgramEventType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ProgramEventType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ProgramEventType";
            static const size_t numElements = 14;
            static constexpr const char * names[14] = { "LotStart", "TesterOs", "RunStart", "RunSummary", "StartOfTest", "EndOfTest", "TestData", "Halt", "MaintStart", "MaintEnd", "FileChange", "TestProgramSetupInfo", "TestProgramLoad", "Configuration", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ProgramEventsCallback> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ProgramEventsCallback";
            static const size_t numElements = 10;
            static constexpr const char * names[10] = { "testerOs", "lotStart", "runStart", "runSummary", "startOfTest", "endOfTest", "testData", "testProgramLoad", "fileChange", "configuration", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ProgramEventsPublisher> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ProgramEventsPublisher";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "subscribe", "unsubscribe", };
        };
    }
}
#endif

