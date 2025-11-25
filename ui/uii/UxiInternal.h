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
    /**
    Unison Internal Interfaces that we do not want to share with customers.
    */
    namespace Uii
    {
        enum class IOType
        {
            DataViewer,
            File,
            Socket
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(IOType lh,IOType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class GemLinkState
        {
            LinkDisabled,
            NotCommunicating,
            Communicating,
            LinkNoConnect
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(GemLinkState lh,GemLinkState rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class GemControlState
        {
            ControlDisabled,
            EquipmentOffline,
            AttemptOnline,
            HostOffLine,
            OnlineLocal,
            OnlineRemote,
            ControlNoConnect
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(GemControlState lh,GemControlState rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class GemSpoolState
        {
            Disabled,
            Inactive,
            Active,
            NoConnect
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(GemSpoolState lh,GemSpoolState rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        class UtlnicSettings : public LTXC::Uipc::Client
        {
        public:
            UtlnicSettings();
            UtlnicSettings(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UtlnicSettings(const LTXC::Uipc::Object &obj);
            UtlnicSettings &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UtlnicSettings();

            static const uint32_t uipcClassId = 4138580885U;

            void set_user_name(const std::string &userName); 
            void set_start_time(const std::string &startTime); 
            void set_display(const std::string &display_str); 
            void set_program_running(bool pgm_running); 
            void set_envif_pid(int32_t envifPid); 
            /**
            special functions for testing EVXA notification calls in UIPC
            */
            void testerMessage(int32_t messageType, const std::string &textMessage); 
            void datalogChange(int32_t state, const std::string &datalogType, const std::string &identifier, const std::string &interim); 
            void alarmChange(int32_t alarmState, int32_t alarmType, int32_t timeOccurred, const std::string &description); 
            void generateNotification_waferChange(int32_t waferState, const std::string &waferId); 
        };

        class UtlnicSettingsServant : virtual public LTXC::Uipc::Servant
        {
        public:
            UtlnicSettingsServant();
            virtual ~UtlnicSettingsServant();

            static const uint32_t uipcClassId = 4138580885U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void set_user_name(std::string &&/* userName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void set_start_time(std::string &&/* startTime*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void set_display(std::string &&/* display_str*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void set_program_running(bool /* pgm_running*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void set_envif_pid(int32_t /* envifPid*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            special functions for testing EVXA notification calls in UIPC
            */
            virtual void testerMessage(int32_t /* messageType*/ , std::string &&/* textMessage*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void datalogChange(int32_t /* state*/ , std::string &&/* datalogType*/ , std::string &&/* identifier*/ , std::string &&/* interim*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void alarmChange(int32_t /* alarmState*/ , int32_t /* alarmType*/ , int32_t /* timeOccurred*/ , std::string &&/* description*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void generateNotification_waferChange(int32_t /* waferState*/ , std::string &&/* waferId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UtlnicSettingsServant(const UtlnicSettingsServant &) = delete;
            UtlnicSettingsServant &operator=(const UtlnicSettingsServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class GemInternal : public LTXC::Uipc::Client
        {
        public:
            GemInternal();
            GemInternal(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            GemInternal(const LTXC::Uipc::Object &obj);
            GemInternal &operator=(const LTXC::Uipc::Object &obj);
            virtual ~GemInternal();

            static const uint32_t uipcClassId = 1941305748U;

            void NotifyGemRunning(); 
            void NotifyGemLinkState(LTXC::Uii::GemLinkState LinkState, const std::string &Message); 
            void NotifyGemControlState(LTXC::Uii::GemControlState ControlState, const std::string &Message); 
            void NotifyGemSpoolState(LTXC::Uii::GemSpoolState SpoolState, const std::string &Message); 
            void NotifyGemTerminalMessage(const std::string &Message); 
        };

        class GemInternalServant : virtual public LTXC::Uipc::Servant
        {
        public:
            GemInternalServant();
            virtual ~GemInternalServant();

            static const uint32_t uipcClassId = 1941305748U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void NotifyGemRunning() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void NotifyGemLinkState(LTXC::Uii::GemLinkState /* LinkState*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void NotifyGemControlState(LTXC::Uii::GemControlState /* ControlState*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void NotifyGemSpoolState(LTXC::Uii::GemSpoolState /* SpoolState*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void NotifyGemTerminalMessage(std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            GemInternalServant(const GemInternalServant &) = delete;
            GemInternalServant &operator=(const GemInternalServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class UtlioSubscriber : public LTXC::Uipc::Client
        {
        public:
            UtlioSubscriber();
            UtlioSubscriber(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UtlioSubscriber(const LTXC::Uipc::Object &obj);
            UtlioSubscriber &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UtlioSubscriber();

            static const uint32_t uipcClassId = 2829747090U;

            void errorResponse(int32_t mtype, int32_t buttonType, int8_t mtext); 
        };

        class UtlioSubscriberServant : virtual public LTXC::Uipc::Servant
        {
        public:
            UtlioSubscriberServant();
            virtual ~UtlioSubscriberServant();

            static const uint32_t uipcClassId = 2829747090U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void errorResponse(int32_t /* mtype*/ , int32_t /* buttonType*/ , int8_t /* mtext*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UtlioSubscriberServant(const UtlioSubscriberServant &) = delete;
            UtlioSubscriberServant &operator=(const UtlioSubscriberServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class UtlioPublisher : public LTXC::Uipc::Client
        {
        public:
            UtlioPublisher();
            UtlioPublisher(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UtlioPublisher(const LTXC::Uipc::Object &obj);
            UtlioPublisher &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UtlioPublisher();

            static const uint32_t uipcClassId = 912735617U;

            void subscribeErrorRespnse(const LTXC::Uii::UtlioSubscriber &subscriber); 
            void unsubscribeErrorRespnse(const LTXC::Uii::UtlioSubscriber &subscriber); 
        };

        class UtlioPublisherServant : virtual public LTXC::Uipc::Servant
        {
        public:
            UtlioPublisherServant();
            virtual ~UtlioPublisherServant();

            static const uint32_t uipcClassId = 912735617U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void subscribeErrorRespnse(const LTXC::Uii::UtlioSubscriber &/* subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void unsubscribeErrorRespnse(const LTXC::Uii::UtlioSubscriber &/* subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UtlioPublisherServant(const UtlioPublisherServant &) = delete;
            UtlioPublisherServant &operator=(const UtlioPublisherServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class UnisonifIoStream : public LTXC::Uipc::Client
        {
        public:
            UnisonifIoStream();
            UnisonifIoStream(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UnisonifIoStream(const LTXC::Uipc::Object &obj);
            UnisonifIoStream &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UnisonifIoStream();

            static const uint32_t uipcClassId = 3815073366U;

            void addClient(const std::string &clientName, LTXC::Uii::IOType ioType); 
            void delClient(const std::string &clientName, LTXC::Uii::IOType ioType); 
        };

        class UnisonifIoStreamServant : virtual public LTXC::Uipc::Servant
        {
        public:
            UnisonifIoStreamServant();
            virtual ~UnisonifIoStreamServant();

            static const uint32_t uipcClassId = 3815073366U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void addClient(std::string &&/* clientName*/ , LTXC::Uii::IOType /* ioType*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void delClient(std::string &&/* clientName*/ , LTXC::Uii::IOType /* ioType*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UnisonifIoStreamServant(const UnisonifIoStreamServant &) = delete;
            UnisonifIoStreamServant &operator=(const UnisonifIoStreamServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::IOType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::IOType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uii::IOType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uii::IOType";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "DataViewer", "File", "Socket", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::GemLinkState arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::GemLinkState &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uii::GemLinkState> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uii::GemLinkState";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "LinkDisabled", "NotCommunicating", "Communicating", "LinkNoConnect", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::GemControlState arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::GemControlState &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uii::GemControlState> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uii::GemControlState";
            static const size_t numElements = 7;
            static constexpr const char * names[7] = { "ControlDisabled", "EquipmentOffline", "AttemptOnline", "HostOffLine", "OnlineLocal", "OnlineRemote", "ControlNoConnect", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::GemSpoolState arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::GemSpoolState &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uii::GemSpoolState> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uii::GemSpoolState";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "Disabled", "Inactive", "Active", "NoConnect", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uii::UtlnicSettings> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uii::UtlnicSettings";
            static const size_t numElements = 9;
            static constexpr const char * names[9] = { "set_user_name", "set_start_time", "set_display", "set_program_running", "set_envif_pid", "testerMessage", "datalogChange", "alarmChange", "generateNotification_waferChange", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uii::GemInternal> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uii::GemInternal";
            static const size_t numElements = 5;
            static constexpr const char * names[5] = { "NotifyGemRunning", "NotifyGemLinkState", "NotifyGemControlState", "NotifyGemSpoolState", "NotifyGemTerminalMessage", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uii::UtlioSubscriber> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uii::UtlioSubscriber";
            static const size_t numElements = 1;
            static constexpr const char * names[1] = { "errorResponse", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uii::UtlioPublisher> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uii::UtlioPublisher";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "subscribeErrorRespnse", "unsubscribeErrorRespnse", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uii::UnisonifIoStream> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uii::UnisonifIoStream";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "addClient", "delClient", };
        };
    }
}
#endif

