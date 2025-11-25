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

namespace LTXC
{
    namespace GUI
    {
        class ParentCommunicatorServer : public LTXC::Uipc::Client
        {
        public:
            ParentCommunicatorServer();
            ParentCommunicatorServer(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            ParentCommunicatorServer(const LTXC::Uipc::Object &obj);
            ParentCommunicatorServer &operator=(const LTXC::Uipc::Object &obj);
            virtual ~ParentCommunicatorServer();

            static const uint32_t uipcClassId = 126905487U;

            void Activate(); 
            void ActivateObject(const std::string &object_type, const std::string &object_name); 
        };

        class ParentCommunicatorServerServant : virtual public LTXC::Uipc::Servant
        {
        public:
            ParentCommunicatorServerServant();
            virtual ~ParentCommunicatorServerServant();

            static const uint32_t uipcClassId = 126905487U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void Activate() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void ActivateObject(std::string &&/* object_type*/ , std::string &&/* object_name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            ParentCommunicatorServerServant(const ParentCommunicatorServerServant &) = delete;
            ParentCommunicatorServerServant &operator=(const ParentCommunicatorServerServant &) = delete;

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
        template <> struct traits< ::LTXC::GUI::ParentCommunicatorServer> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::GUI::ParentCommunicatorServer";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Activate", "ActivateObject", };
        };
    }
}
#endif

