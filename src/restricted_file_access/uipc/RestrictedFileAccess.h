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
    namespace RestrictedFileAccess
    {
        class Notifications : public LTXC::Uipc::Client
        {
        public:
            Notifications();
            Notifications(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            Notifications(const LTXC::Uipc::Object &obj);
            Notifications &operator=(const LTXC::Uipc::Object &obj);
            virtual ~Notifications();

            static const uint32_t uipcClassId = 1089225788U;

            /**
            Adds an allowed file, resolves symlinks via getting the canonical path
            */
            void AddFile(const std::string &filename); 
            /**
            Removes an allowed file
            */
            void RemoveFile(const std::string &filename); 
        };

        class NotificationsServant : virtual public LTXC::Uipc::Servant
        {
        public:
            NotificationsServant();
            virtual ~NotificationsServant();

            static const uint32_t uipcClassId = 1089225788U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            Adds an allowed file, resolves symlinks via getting the canonical path
            */
            virtual void AddFile(std::string &&/* filename*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Removes an allowed file
            */
            virtual void RemoveFile(std::string &&/* filename*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            NotificationsServant(const NotificationsServant &) = delete;
            NotificationsServant &operator=(const NotificationsServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class Publisher : public LTXC::Uipc::Client
        {
        public:
            Publisher();
            Publisher(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            Publisher(const LTXC::Uipc::Object &obj);
            Publisher &operator=(const LTXC::Uipc::Object &obj);
            virtual ~Publisher();

            static const uint32_t uipcClassId = 1419634228U;

            /**
            On registration, currently allowed pids/files will be sent
            */
            void Subscribe(const stgcore::RestrictedFileAccess::Notifications &cb); 
        };

        class PublisherServant : virtual public LTXC::Uipc::Servant
        {
        public:
            PublisherServant();
            virtual ~PublisherServant();

            static const uint32_t uipcClassId = 1419634228U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            On registration, currently allowed pids/files will be sent
            */
            virtual void Subscribe(const stgcore::RestrictedFileAccess::Notifications &/* cb*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            PublisherServant(const PublisherServant &) = delete;
            PublisherServant &operator=(const PublisherServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::stgcore::RestrictedFileAccess::Notifications> : std::true_type
        {
        public:
            static constexpr const char * name = "stgcore::RestrictedFileAccess::Notifications";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "AddFile", "RemoveFile", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::stgcore::RestrictedFileAccess::Publisher> : std::true_type
        {
        public:
            static constexpr const char * name = "stgcore::RestrictedFileAccess::Publisher";
            static const size_t numElements = 1;
            static constexpr const char * names[1] = { "Subscribe", };
        };
    }
}
#endif

