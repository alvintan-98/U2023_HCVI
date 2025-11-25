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
    namespace Encryption
    {
        namespace UIPC
        {
            class Notifications : public LTXC::Uipc::Client
            {
            public:
                Notifications();
                Notifications(LTXC::Uipc::RemoteServer &comms, const std::string &name);
                Notifications(const LTXC::Uipc::Object &obj);
                Notifications &operator=(const LTXC::Uipc::Object &obj);
                virtual ~Notifications();

                static const uint32_t uipcClassId = 2844411804U;

                void SetKey(const std::string &key); 
                void AllowPid(int32_t pid); 
                void DisallowPid(int32_t pid); 
                void AllowPgid(int32_t pgid); 
                void DisallowPgid(int32_t pgid); 
                void SetMountPoint(const std::string &mountPoint); 
                void SetProtectedProgram(bool protectedProgram); 
                void SetRemoteDebug(bool remoteDebug); 
            };

            class NotificationsServant : virtual public LTXC::Uipc::Servant
            {
            public:
                NotificationsServant();
                virtual ~NotificationsServant();

                static const uint32_t uipcClassId = 2844411804U;
                virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

                virtual void SetKey(std::string &&/* key*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void AllowPid(int32_t /* pid*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void DisallowPid(int32_t /* pid*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void AllowPgid(int32_t /* pgid*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void DisallowPgid(int32_t /* pgid*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void SetMountPoint(std::string &&/* mountPoint*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void SetProtectedProgram(bool /* protectedProgram*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void SetRemoteDebug(bool /* remoteDebug*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

                NotificationsServant(const NotificationsServant &) = delete;
                NotificationsServant &operator=(const NotificationsServant &) = delete;

            protected:
                virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
                virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
            };

            class MFACallback : public LTXC::Uipc::Client
            {
            public:
                MFACallback();
                MFACallback(LTXC::Uipc::RemoteServer &comms, const std::string &name);
                MFACallback(const LTXC::Uipc::Object &obj);
                MFACallback &operator=(const LTXC::Uipc::Object &obj);
                virtual ~MFACallback();

                static const uint32_t uipcClassId = 1262249145U;

                std::string GetMFACode(const std::string &str); 
            };

            class MFACallbackServant : virtual public LTXC::Uipc::Servant
            {
            public:
                MFACallbackServant();
                virtual ~MFACallbackServant();

                static const uint32_t uipcClassId = 1262249145U;
                virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

                virtual std::string GetMFACode(std::string &&/* str*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

                MFACallbackServant(const MFACallbackServant &) = delete;
                MFACallbackServant &operator=(const MFACallbackServant &) = delete;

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

                static const uint32_t uipcClassId = 2806119993U;

                void AllowPid(int32_t pid); 
                void DisallowPid(int32_t pid); 
                void AllowPgid(int32_t pgid); 
                void DisallowPgid(int32_t pgid); 
                void SetMountPoint(const std::string &mountPoint); 
                void SetProtectedProgram(bool protectedProgram); 
                void SetRemoteDebug(bool remoteDebug); 
                void LoginRemoteDebugSession(const std::string &username, const std::string &password, const stgcore::Encryption::UIPC::MFACallback &mfaCallback); 
                void Logout(); 
                void Subscribe(const stgcore::Encryption::UIPC::Notifications &cb); 
            };

            class PublisherServant : virtual public LTXC::Uipc::Servant
            {
            public:
                PublisherServant();
                virtual ~PublisherServant();

                static const uint32_t uipcClassId = 2806119993U;
                virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

                virtual void AllowPid(int32_t /* pid*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void DisallowPid(int32_t /* pid*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void AllowPgid(int32_t /* pgid*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void DisallowPgid(int32_t /* pgid*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void SetMountPoint(std::string &&/* mountPoint*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void SetProtectedProgram(bool /* protectedProgram*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void SetRemoteDebug(bool /* remoteDebug*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void LoginRemoteDebugSession(std::string &&/* username*/ , std::string &&/* password*/ , const stgcore::Encryption::UIPC::MFACallback &/* mfaCallback*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void Logout() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
                virtual void Subscribe(const stgcore::Encryption::UIPC::Notifications &/* cb*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

                PublisherServant(const PublisherServant &) = delete;
                PublisherServant &operator=(const PublisherServant &) = delete;

            protected:
                virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
                virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
            };

        }

    }

}

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::stgcore::Encryption::UIPC::Notifications> : std::true_type
        {
        public:
            static constexpr const char * name = "stgcore::Encryption::UIPC::Notifications";
            static const size_t numElements = 8;
            static constexpr const char * names[8] = { "SetKey", "AllowPid", "DisallowPid", "AllowPgid", "DisallowPgid", "SetMountPoint", "SetProtectedProgram", "SetRemoteDebug", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::stgcore::Encryption::UIPC::MFACallback> : std::true_type
        {
        public:
            static constexpr const char * name = "stgcore::Encryption::UIPC::MFACallback";
            static const size_t numElements = 1;
            static constexpr const char * names[1] = { "GetMFACode", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::stgcore::Encryption::UIPC::Publisher> : std::true_type
        {
        public:
            static constexpr const char * name = "stgcore::Encryption::UIPC::Publisher";
            static const size_t numElements = 10;
            static constexpr const char * names[10] = { "AllowPid", "DisallowPid", "AllowPgid", "DisallowPgid", "SetMountPoint", "SetProtectedProgram", "SetRemoteDebug", "LoginRemoteDebugSession", "Logout", "Subscribe", };
        };
    }
}
#endif

