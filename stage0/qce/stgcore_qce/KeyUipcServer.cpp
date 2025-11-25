#include "KeyUipcServer.h"
#include "idl/EncryptedKeys.h"
#include "encrypt/Encryption_AES256CTR.h"
#include "encrypt/EncryptionKeyContext.h"

#include "uipc/UipcLocalServer.h"
#include "RemoteDebugTimeout.h"
#include "RemoteDebugCallbacks.h"

#include <boost/algorithm/string/predicate.hpp>
#include <boost/utility/string_view.hpp>
#include <boost/lexical_cast/try_lexical_convert.hpp>

#include <cstdint>
#include <memory>
#include <mutex>
#include <set>
#include <fstream>

namespace stgcore { namespace Encryption {
    using namespace stgcore::Encryption::UIPC;
    namespace {
        struct PublisherImpl : public PublisherServant
        {
            PublisherImpl() { }
            ~PublisherImpl() { }

            template <typename M, typename... Args>
            void Publish(M method, Args&&... args);

            void AllowPid(int32_t pid) override;
            void DisallowPid(int32_t pid) override;
            void AllowPgid(int32_t pgid) override;
            void DisallowPgid(int32_t pgid) override;
            void SetMountPoint(std::string&& mountPoint) override;
            void SetProtectedProgram(bool protectedProgram) override;
            void SetRemoteDebug(bool remoteDebug) override;
            void LoginRemoteDebugSession(std::string&&, std::string&&, const MFACallback&) override { }
            void Logout() override { }
            void Subscribe(Notifications const& cb) override;

        private:
            std::mutex              mtx;
            std::set<Notifications> subscribers;
        };

        struct MFACallbackImpl : public MFACallbackServant
        {
            MFACallbackImpl(std::function<std::string(std::string)> const& func)
                : func(func)
            {
            }
            ~MFACallbackImpl() { }

            std::function<std::string(std::string)> const& func;
            std::string                                    GetMFACode(std::string&& str) override;
        };

        struct NotificationsImpl : public NotificationsServant
        {
            NotificationsImpl() { }
            ~NotificationsImpl() { }

            void SetKey(std::string&& key) override;
            void AllowPid(int32_t pid) override;
            void DisallowPid(int32_t pid) override;
            void AllowPgid(int32_t pgid) override;
            void DisallowPgid(int32_t pgid) override;
            void SetMountPoint(std::string&& mountPoint) override;
            void SetProtectedProgram(bool protectedProgram) override;
            void SetRemoteDebug(bool remoteDebug) override;
        };

        struct Globals
        {
            std::recursive_mutex               publisherMutex;
            std::shared_ptr<PublisherImpl>     publisher;
            std::mutex                         MFACallbackMutex;
            std::shared_ptr<MFACallbackImpl>   MFACallbackPublisher;
            std::mutex                         notificationsMutex;
            std::shared_ptr<NotificationsImpl> notifications;
            std::shared_ptr<Publisher>         clientPublisher; // Protected by notificationsMutex
            LTXC::Uipc::LocalServer            localServer;
            std::mutex                         dataMutex;

            std::set<int> allowedPids;
            std::set<int> allowedPgids;
            std::string   mountPoint;
            bool          protectedProgram;
            bool          remoteDebug;
            std::string   remoteDebugExpiration;

            std::string programKeyBase64;

            Globals()
                : publisherMutex {}
                , publisher {}
                , MFACallbackMutex {}
                , MFACallbackPublisher {}
                , notificationsMutex {}
                , notifications {}
                , clientPublisher {}
                , localServer {}
                , protectedProgram(false)
                , remoteDebug(false)
                , remoteDebugExpiration("")
                , programKeyBase64 {}
            {
            }
        };

        Globals& globals()
        {
            static Globals* instance = new Globals();
            return *instance;
        }

        ////////////////////////////////////////////////////////////////
        // Publisher interface implementation

        template <typename M, typename... Args>
        void PublisherImpl::Publish(M method, Args&&... args)
        {
            for (auto sub = subscribers.begin(); sub != subscribers.end();)
            {
                try
                {
                    Notifications cb = *sub;
                    (cb.*method)(args...);
                    ++sub;
                }
                catch (LTXC::Uipc::CommsException&) // bad subscriber
                {
                    sub = subscribers.erase(sub);
                }
                catch (std::exception&)
                {
                    // Ignore any other exceptions that we may get from a client
                    ++sub;
                }
            }
        }

        void PublisherImpl::Subscribe(Notifications const& cb)
        {
            {
                std::lock_guard<std::mutex> lock {mtx};
                subscribers.insert(cb);
            }

            try
            {
                Notifications ncCb = cb;

                std::lock_guard<std::mutex> lock {globals().dataMutex};

                if (!globals().programKeyBase64.empty())
                    ncCb.SetKey(globals().programKeyBase64);

                for (auto pid : globals().allowedPids)
                    ncCb.AllowPid(pid);
                for (auto pgid : globals().allowedPgids)
                    ncCb.AllowPgid(pgid);
                ncCb.SetMountPoint(globals().mountPoint);
                ncCb.SetProtectedProgram(globals().protectedProgram);
                ncCb.SetRemoteDebug(globals().remoteDebug);
            }
            catch (std::exception&)
            {
            }
        }

        void PublisherImpl::AllowPid(int32_t pid)
        {
            {
                std::lock_guard<std::mutex> lock {globals().dataMutex};
                globals().allowedPids.insert(pid);
            }
            std::lock_guard<std::mutex> lock {mtx};
            Publish(&Notifications::AllowPid, pid);
        }

        void PublisherImpl::DisallowPid(int32_t pid)
        {
            {
                std::lock_guard<std::mutex> lock {globals().dataMutex};
                globals().allowedPids.erase(pid);
            }
            std::lock_guard<std::mutex> lock {mtx};
            Publish(&Notifications::DisallowPid, pid);
        }

        void PublisherImpl::AllowPgid(int32_t pgid)
        {
            {
                std::lock_guard<std::mutex> lock {globals().dataMutex};
                globals().allowedPgids.insert(pgid);
            }
            std::lock_guard<std::mutex> lock {mtx};
            Publish(&Notifications::AllowPgid, pgid);
        }

        void PublisherImpl::DisallowPgid(int32_t pgid)
        {
            {
                std::lock_guard<std::mutex> lock {globals().dataMutex};
                globals().allowedPgids.erase(pgid);
            }
            std::lock_guard<std::mutex> lock {mtx};
            Publish(&Notifications::DisallowPgid, pgid);
        }

        void PublisherImpl::SetMountPoint(std::string&& mountPoint)
        {
            {
                std::lock_guard<std::mutex> lock {globals().dataMutex};
                globals().mountPoint = mountPoint;
            }
            std::lock_guard<std::mutex> lock {mtx};
            Publish(&Notifications::SetMountPoint, mountPoint);
        }

        void PublisherImpl::SetProtectedProgram(bool protectedProgram)
        {
            {
                std::lock_guard<std::mutex> lock {globals().dataMutex};
                globals().protectedProgram = protectedProgram;
            }
            std::lock_guard<std::mutex> lock {mtx};
            Publish(&Notifications::SetProtectedProgram, protectedProgram);
        }

        // void PublisherImpl::LoginRemoteDebugSession(std::string && username, std::string && password, const MFACallback &mfaCallback)
        // {
        //     MFACallback actualCallback = mfaCallback;
        //     std::function<std::string(std::string)> func = [&] (std::string str) { return actualCallback.GetMFACode(str);};
        //     stgcore::EncryptionKeyClient::LoginRemoteDebugSession(username, password, func);
        // }

        // void PublisherImpl::Logout()
        // {
        //     stgcore::EncryptionKeyClient::Logout();
        // }

        void PublisherImpl::SetRemoteDebug(bool remoteDebug)
        {
            {
                std::lock_guard<std::mutex> lock {globals().dataMutex};
                // Only continue if the value changed
                if (globals().remoteDebug == remoteDebug)
                    return;
                globals().remoteDebug = remoteDebug;
            }
            {
                std::lock_guard<std::mutex> lock {mtx};
                Publish(&Notifications::SetRemoteDebug, remoteDebug);
            }

            // if we are enabling remote debug, we want to start the debug timer
            // else we are disabling remote debug, we want to send a close remote debug callback
            if (remoteDebug)
            {
                std::thread PingTimer(&stgcore::Encryption::RemoteDebugTimer);
                PingTimer.detach();
            }
            else
            {
                if (RemoteDebugCallbacks::getInstance().refreshCallbackCalled && RemoteDebugCallbacks::getInstance().closeRemoteDebugRefreshCallback)
                    RemoteDebugCallbacks::getInstance().closeRemoteDebugRefreshCallback();

                RemoteDebugCallbacks::getInstance().refreshCallbackCalled = false;

                // After disabling remote debug,  notify detached thread, RemoteDebugTimer, to exit
                RemoteDebugCallbacks::getInstance().conditionVariable.notify_all();
            }

            // this function call must be called after closeRemoteDebugRefreshCallback
            // The reason being because EV_CURTP->GlobalUpdate, which gets called within the function below
            // utilizes the same socket lock as the one that gets called in closeRemoteDebugRefreshCallback
            // If it is not called after, a deadlock will occurr
            if (RemoteDebugCallbacks::getInstance().remoteDebugChangedCallback)
                RemoteDebugCallbacks::getInstance().remoteDebugChangedCallback(remoteDebug);
        }

        ////////////////////////////////////////////////////
        // MFACallback interface implementation

        std::string MFACallbackImpl::GetMFACode(std::string&& str)
        {
            return this->func(str);
        }


        ////////////////////////////////////////////////////
        // Notifications interface implementation

        // If we get a notification for a key, call the listener callback
        void NotificationsImpl::SetKey(std::string&& programKey)
        {
            Keys::Import(programKey);
        }

        void NotificationsImpl::AllowPid(int32_t pid)
        {
            std::lock_guard<std::mutex> lock {globals().dataMutex};
            globals().allowedPids.insert(pid);
        }

        void NotificationsImpl::DisallowPid(int32_t pid)
        {
            std::lock_guard<std::mutex> lock {globals().dataMutex};
            globals().allowedPids.erase(pid);
        }

        void NotificationsImpl::AllowPgid(int32_t pgid)
        {
            std::lock_guard<std::mutex> lock {globals().dataMutex};
            globals().allowedPgids.insert(pgid);
        }

        void NotificationsImpl::DisallowPgid(int32_t pgid)
        {
            std::lock_guard<std::mutex> lock {globals().dataMutex};
            globals().allowedPgids.erase(pgid);
        }

        void NotificationsImpl::SetMountPoint(std::string&& mountPoint)
        {
            std::lock_guard<std::mutex> lock {globals().dataMutex};
            globals().mountPoint = mountPoint;
        }

        void NotificationsImpl::SetProtectedProgram(bool protectedProgram)
        {
            std::lock_guard<std::mutex> lock {globals().dataMutex};
            globals().protectedProgram = protectedProgram;
        }

        void NotificationsImpl::SetRemoteDebug(bool remoteDebug)
        {
            std::lock_guard<std::mutex> lock {globals().dataMutex};
            globals().remoteDebug = remoteDebug;
        }
    }

    ////////////////////////////////////////////
    // EXTERNAL API
    void StartKeyNotifyServer()
    {
        auto& data = globals();

        {
            std::lock_guard<std::mutex> lock {data.notificationsMutex};
            if (data.notifications)
                return;
        }

        std::lock_guard<std::recursive_mutex> lock {data.publisherMutex};
        // Ignore listen if we are the publisher or already have a listener
        if (data.publisher)
            return;

        try
        {
            data.publisher = std::make_shared<PublisherImpl>();
            data.localServer.serve(data.publisher, "top");
            data.localServer.publishService("stgcore_qce");
        }
        catch (...)
        {
            data.publisher.reset();
        }
    }

    void NotifyKeyChange(std::string const& programKey)
    {
        auto&                                 data = globals();
        std::lock_guard<std::recursive_mutex> lock {data.publisherMutex};
        // Only send the key if we are the publisher
        if (!data.publisher)
            return;

        data.programKeyBase64 = programKey;
        data.publisher->Publish(&Notifications::SetKey, programKey);
    }

    void ListenForKeyChange()
    {
        auto& data = globals();

        {
            std::lock_guard<std::recursive_mutex> lock {data.publisherMutex};
            if (data.publisher)
                return;
        }

        std::lock_guard<std::mutex> lock {data.notificationsMutex};
        try
        {
            // Ignore listen if we are the publisher or already have a listener
            if (data.notifications)
                return;

            std::string testerName = (getenv("LTX_TESTER") ? getenv("LTX_TESTER") : "");
            LTXC::Uipc::RemoteServer server(testerName, "stgcore_qce");
            server.resetBuffers();
            data.clientPublisher = std::make_shared<Publisher>(Publisher(server, "top"));
            data.notifications   = std::make_shared<NotificationsImpl>();
            data.localServer.serve(data.notifications);
            data.clientPublisher->Subscribe(*data.notifications);
        }
        catch (...)
        {
            data.notifications.reset();
        }
    }

    template <class ServantFunc, class ClientFunc, class... Args>
    void PublishCall(ServantFunc serverFunc, ClientFunc clientFunc, Args&&... args)
    {
        auto& data = globals();
        {
            std::lock_guard<std::recursive_mutex> lock {data.publisherMutex};
            if (data.publisher)
            {
                ((*data.publisher).*serverFunc)(std::forward<Args>(args)...);
                return;
            }
        }
        std::shared_ptr<Publisher> clientPublisher;
        {
            std::lock_guard<std::mutex> lock {data.notificationsMutex};
            clientPublisher = data.clientPublisher;
        }
        if (clientPublisher)
            ((*clientPublisher).*clientFunc)(std::forward<Args>(args)...);
    }

    void AllowPid(int32_t pid)
    {
        PublishCall(&PublisherServant::AllowPid, &Publisher::AllowPid, pid);
    }

    void DisallowPid(int32_t pid)
    {
        PublishCall(&PublisherServant::DisallowPid, &Publisher::DisallowPid, pid);
    }

    void AllowPgid(int32_t pgid)
    {
        PublishCall(&PublisherServant::AllowPgid, &Publisher::AllowPgid, pgid);
    }

    void DisallowPgid(int32_t pgid)
    {
        PublishCall(&PublisherServant::DisallowPgid, &Publisher::DisallowPgid, pgid);
    }

    void SetMountPoint(std::string&& mountPoint)
    {
        PublishCall(&PublisherServant::SetMountPoint, &Publisher::SetMountPoint, std::move(mountPoint));
    }

    void SetProtectedProgram(bool protectedProgram)
    {
        PublishCall(&PublisherServant::SetProtectedProgram, &Publisher::SetProtectedProgram, protectedProgram);
    }

    void SetRemoteDebug(bool remoteDebug)
    {
        PublishCall(&PublisherServant::SetRemoteDebug, &Publisher::SetRemoteDebug, remoteDebug);
    }

    bool IsAllowedPid(int pid)
    {
        std::lock_guard<std::mutex> lock {globals().dataMutex};
        if (!globals().protectedProgram)
            return true;

        bool inList = globals().allowedPids.count(pid);
        if (inList)
            return inList;

        try
        {
            std::string path = "/proc/";
            path += std::to_string(pid);
            path += "/status";

            std::ifstream strm(path);
            if (strm)
            {
                std::string line;
                while (std::getline(strm, line))
                {
                    constexpr const char tgidStr[] = "Tgid:\t";
                    if (boost::starts_with(line, tgidStr))
                    {
                        boost::string_view str = line;
                        str                    = str.substr(sizeof(tgidStr) - 1);
                        pid_t tgid             = 0;
                        if (boost::conversion::try_lexical_convert(str, tgid))
                            return globals().allowedPids.count(tgid);
                        break;
                    }
                }
            }
        }
        catch (std::exception&)
        {
        }

        return false;
    }

    bool IsAllowedPgid(int pid)
    {
        std::lock_guard<std::mutex> lock {globals().dataMutex};
        return (globals().allowedPgids.count(pid) > 0);
    }

    std::string GetMountPoint()
    {
        std::lock_guard<std::mutex> lock {globals().dataMutex};
        return globals().mountPoint;
    }

    bool IsProtectedProgram()
    {
        std::lock_guard<std::mutex> lock {globals().dataMutex};
        return globals().protectedProgram;
    }

    bool IsRemoteDebug()
    {
        std::lock_guard<std::mutex> lock {globals().dataMutex};
        return globals().remoteDebug;
    }

    // void Logout()
    // {
    //     auto& data = globals();
    //     std::shared_ptr<Publisher> publisher;
    //     {
    //         std::lock_guard<std::mutex> lock {data.notificationsMutex};
    //         publisher = data.clientPublisher;
    //         if (publisher)
    //         {
    //             publisher->Logout();
    //         }
    //     }
    // }

    // void LoginRemoteDebugSession(const std::string &username, const std::string &password, const std::function<std::string(const std::string &)> &mfaCallback)
    // {
    //     auto& data = globals();
    //     std::shared_ptr<Publisher> publisher;
    //     {
    //         std::lock_guard<std::mutex> lock {data.notificationsMutex};
    //         publisher = data.clientPublisher;
    //         if (publisher)
    //         {
    //             std::function<std::string(std::string)> func = [&](std::string const & str) {
    //                 return mfaCallback(str);
    //             };

    //             auto cbPtr = std::make_shared<MFACallbackImpl>(func);
    //             LTXC::Uipc::LocalServer localServer;
    //             localServer.serve(cbPtr);

    //             publisher->LoginRemoteDebugSession(username, password, *cbPtr);
    //         }
    //     }
    // }
}}
