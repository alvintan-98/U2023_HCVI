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

/**
\ingroup UBIBaseSymbol
*/
namespace LTXC
{
    namespace Uipc
    {
    }

    namespace UBI
    {
        enum class EventType
        {
            EventTypeChanged, ///< Object contents have changed
            EventTypeDeleted, ///< Object was deleted
            EventTypeRenamed, ///< Object was renamed
            EventExprChanged ///< Object expressions have changed
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(EventType lh,EventType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        /**
        applications
        */
        class UBIBaseSymbolEventSubscriber : public LTXC::Uipc::Client
        {
        public:
            UBIBaseSymbolEventSubscriber();
            UBIBaseSymbolEventSubscriber(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBIBaseSymbolEventSubscriber(const LTXC::Uipc::Object &obj);
            UBIBaseSymbolEventSubscriber &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBIBaseSymbolEventSubscriber();

            static const uint32_t uipcClassId = 2339869363U;

            void Callback(const LTXC::Uipc::Object &Object, uint64_t TransactionCount, LTXC::UBI::EventType Event /**event type*/); 
        };

        /**
        applications
        */
        class UBIBaseSymbolEventSubscriberServant : virtual public LTXC::Uipc::Servant
        {
        public:
            UBIBaseSymbolEventSubscriberServant();
            virtual ~UBIBaseSymbolEventSubscriberServant();

            static const uint32_t uipcClassId = 2339869363U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void Callback(const LTXC::Uipc::Object &/* Object*/ , uint64_t /* TransactionCount*/ , LTXC::UBI::EventType /* Event*/  /**event type*/) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBIBaseSymbolEventSubscriberServant(const UBIBaseSymbolEventSubscriberServant &) = delete;
            UBIBaseSymbolEventSubscriberServant &operator=(const UBIBaseSymbolEventSubscriberServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        /**
        to send events to subscribers
        */
        class UBIBaseSymbolEventPublisher : public LTXC::Uipc::Client
        {
        public:
            UBIBaseSymbolEventPublisher();
            UBIBaseSymbolEventPublisher(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBIBaseSymbolEventPublisher(const LTXC::Uipc::Object &obj);
            UBIBaseSymbolEventPublisher &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBIBaseSymbolEventPublisher();

            static const uint32_t uipcClassId = 840016758U;

            void Subscribe(const LTXC::Uipc::Object &Object, const LTXC::UBI::UBIBaseSymbolEventSubscriber &Subscriber /**subscriber instance to notify when object changes*/); 
            void Unsubscribe(const LTXC::Uipc::Object &Object, const LTXC::UBI::UBIBaseSymbolEventSubscriber &Subscriber /**subscriber instance to be removed from the list*/); 
        };

        /**
        to send events to subscribers
        */
        class UBIBaseSymbolEventPublisherServant : virtual public LTXC::Uipc::Servant
        {
        public:
            UBIBaseSymbolEventPublisherServant();
            virtual ~UBIBaseSymbolEventPublisherServant();

            static const uint32_t uipcClassId = 840016758U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void Subscribe(const LTXC::Uipc::Object &/* Object*/ , const LTXC::UBI::UBIBaseSymbolEventSubscriber &/* Subscriber*/  /**subscriber instance to notify when object changes*/) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void Unsubscribe(const LTXC::Uipc::Object &/* Object*/ , const LTXC::UBI::UBIBaseSymbolEventSubscriber &/* Subscriber*/  /**subscriber instance to be removed from the list*/) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBIBaseSymbolEventPublisherServant(const UBIBaseSymbolEventPublisherServant &) = delete;
            UBIBaseSymbolEventPublisherServant &operator=(const UBIBaseSymbolEventPublisherServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        /**
        applications
        */
        class UBIBaseSymbolListEventSubscriber : public LTXC::Uipc::Client
        {
        public:
            UBIBaseSymbolListEventSubscriber();
            UBIBaseSymbolListEventSubscriber(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBIBaseSymbolListEventSubscriber(const LTXC::Uipc::Object &obj);
            UBIBaseSymbolListEventSubscriber &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBIBaseSymbolListEventSubscriber();

            static const uint32_t uipcClassId = 657921444U;

            void Callback(uint32_t ClassId /**uipc classId of the object whose list has changed*/); 
        };

        /**
        applications
        */
        class UBIBaseSymbolListEventSubscriberServant : virtual public LTXC::Uipc::Servant
        {
        public:
            UBIBaseSymbolListEventSubscriberServant();
            virtual ~UBIBaseSymbolListEventSubscriberServant();

            static const uint32_t uipcClassId = 657921444U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void Callback(uint32_t /* ClassId*/  /**uipc classId of the object whose list has changed*/) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBIBaseSymbolListEventSubscriberServant(const UBIBaseSymbolListEventSubscriberServant &) = delete;
            UBIBaseSymbolListEventSubscriberServant &operator=(const UBIBaseSymbolListEventSubscriberServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        /**
        to send events to subscribers
        */
        class UBIBaseSymbolListEventPublisher : public LTXC::Uipc::Client
        {
        public:
            UBIBaseSymbolListEventPublisher();
            UBIBaseSymbolListEventPublisher(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBIBaseSymbolListEventPublisher(const LTXC::Uipc::Object &obj);
            UBIBaseSymbolListEventPublisher &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBIBaseSymbolListEventPublisher();

            static const uint32_t uipcClassId = 3463443549U;

            void Publish(uint32_t ClassId /**uipcClassId of the object whose list has changed*/); 
            void Subscribe(uint32_t ClassId, const LTXC::UBI::UBIBaseSymbolListEventSubscriber &Subscriber /**subscriber instance to notify when object list changes*/); 
            void Unsubscribe(uint32_t ClassId, const LTXC::UBI::UBIBaseSymbolListEventSubscriber &Subscriber /**subscriber instance to be removed from the list*/); 
        };

        /**
        to send events to subscribers
        */
        class UBIBaseSymbolListEventPublisherServant : virtual public LTXC::Uipc::Servant
        {
        public:
            UBIBaseSymbolListEventPublisherServant();
            virtual ~UBIBaseSymbolListEventPublisherServant();

            static const uint32_t uipcClassId = 3463443549U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void Publish(uint32_t /* ClassId*/  /**uipcClassId of the object whose list has changed*/) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void Subscribe(uint32_t /* ClassId*/ , const LTXC::UBI::UBIBaseSymbolListEventSubscriber &/* Subscriber*/  /**subscriber instance to notify when object list changes*/) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void Unsubscribe(uint32_t /* ClassId*/ , const LTXC::UBI::UBIBaseSymbolListEventSubscriber &/* Subscriber*/  /**subscriber instance to be removed from the list*/) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBIBaseSymbolListEventPublisherServant(const UBIBaseSymbolListEventPublisherServant &) = delete;
            UBIBaseSymbolListEventPublisherServant &operator=(const UBIBaseSymbolListEventPublisherServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::EventType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::EventType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::EventType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::EventType";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "EventTypeChanged", "EventTypeDeleted", "EventTypeRenamed", "EventExprChanged", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::UBIBaseSymbolEventSubscriber> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBIBaseSymbolEventSubscriber";
            static const size_t numElements = 1;
            static constexpr const char * names[1] = { "Callback", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::UBIBaseSymbolEventPublisher> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBIBaseSymbolEventPublisher";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Subscribe", "Unsubscribe", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::UBIBaseSymbolListEventSubscriber> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBIBaseSymbolListEventSubscriber";
            static const size_t numElements = 1;
            static constexpr const char * names[1] = { "Callback", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::UBIBaseSymbolListEventPublisher> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBIBaseSymbolListEventPublisher";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "Publish", "Subscribe", "Unsubscribe", };
        };
    }
}
#endif

