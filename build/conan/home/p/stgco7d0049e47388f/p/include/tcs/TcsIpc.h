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

#include "MessageType.h"
namespace TcsIpc
{
    /**
    *interface that inherits the LTXC::Uipc::Client code
    *
    */
    class DasClientCallbacks : public LTXC::Uipc::Client
    {
    public:
        DasClientCallbacks();
        DasClientCallbacks(LTXC::Uipc::RemoteServer &comms, const std::string &name);
        DasClientCallbacks(const LTXC::Uipc::Object &obj);
        DasClientCallbacks &operator=(const LTXC::Uipc::Object &obj);
        virtual ~DasClientCallbacks();

        static const uint32_t uipcClassId = 100617233U;

        /**
        end data to Uipc server that a client has been added
        */
        void addClient(const std::string &name); 
        /**
        end data to Uipc server that a client has been removed
        */
        void removeClient(const std::string &name); 
        /**
        end data to Uipc server that there is an update in messages
        */
        void updatedMessageTypes(const std::string &name, const std::vector<Tcs::MessageType> &types); 
    };

    /**
    *interface that inherits the LTXC::Uipc::Client code
    *
    */
    class DasClientCallbacksServant : virtual public LTXC::Uipc::Servant
    {
    public:
        DasClientCallbacksServant();
        virtual ~DasClientCallbacksServant();

        static const uint32_t uipcClassId = 100617233U;
        virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

        /**
        end data to Uipc server that a client has been added
        */
        virtual void addClient(std::string &&/* name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
        /**
        end data to Uipc server that a client has been removed
        */
        virtual void removeClient(std::string &&/* name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
        /**
        end data to Uipc server that there is an update in messages
        */
        virtual void updatedMessageTypes(std::string &&/* name*/ , std::vector<Tcs::MessageType> &&/* types*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

        DasClientCallbacksServant(const DasClientCallbacksServant &) = delete;
        DasClientCallbacksServant &operator=(const DasClientCallbacksServant &) = delete;

    protected:
        virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
        virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
    };

    /**
    *Interface that inherits the LTXC::Uipc::Servant code
    *
    */
    class TcsServerPublisher : public LTXC::Uipc::Client
    {
    public:
        TcsServerPublisher();
        TcsServerPublisher(LTXC::Uipc::RemoteServer &comms, const std::string &name);
        TcsServerPublisher(const LTXC::Uipc::Object &obj);
        TcsServerPublisher &operator=(const LTXC::Uipc::Object &obj);
        virtual ~TcsServerPublisher();

        static const uint32_t uipcClassId = 1186027379U;

        /**
        erver to subscribe client object to list of subscribers
        */
        void subscribe(const TcsIpc::DasClientCallbacks &subscriber); 
        /**
        imple test code to send message from server to recipient
        */
        void testTEMSMessage(const std::string &faType, const std::string &msg); 
    };

    /**
    *Interface that inherits the LTXC::Uipc::Servant code
    *
    */
    class TcsServerPublisherServant : virtual public LTXC::Uipc::Servant
    {
    public:
        TcsServerPublisherServant();
        virtual ~TcsServerPublisherServant();

        static const uint32_t uipcClassId = 1186027379U;
        virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

        /**
        erver to subscribe client object to list of subscribers
        */
        virtual void subscribe(const TcsIpc::DasClientCallbacks &/* subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
        /**
        imple test code to send message from server to recipient
        */
        virtual void testTEMSMessage(std::string &&/* faType*/ , std::string &&/* msg*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

        TcsServerPublisherServant(const TcsServerPublisherServant &) = delete;
        TcsServerPublisherServant &operator=(const TcsServerPublisherServant &) = delete;

    protected:
        virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
        virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
    };

}

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::TcsIpc::DasClientCallbacks> : std::true_type
        {
        public:
            static constexpr const char * name = "TcsIpc::DasClientCallbacks";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "addClient", "removeClient", "updatedMessageTypes", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::TcsIpc::TcsServerPublisher> : std::true_type
        {
        public:
            static constexpr const char * name = "TcsIpc::TcsServerPublisher";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "subscribe", "testTEMSMessage", };
        };
    }
}
#endif

