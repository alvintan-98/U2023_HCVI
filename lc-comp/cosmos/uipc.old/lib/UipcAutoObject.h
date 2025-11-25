#pragma once
#ifdef __linux__
#include "UipcAutoRemoteServer.h"
#include "ServerUpdateCallback.h"
#include <memory>
#include <mutex>


namespace LTXC {
namespace Uipc {

    class ObjectNotAvailableException : public std::runtime_error
    {
    public:
        ObjectNotAvailableException(const std::string& message)
            : std::runtime_error(message)
        {
        }
    };

    // This class is divided into a base class, which is generic to the Uipc Object base class
    // and a templated derived class which is specific to a particular Uipc Object
    class AutoObjectBase
    {
    public:
        AutoObjectBase(AutoRemoteServer& server, std::string const& objectName);
        virtual ~AutoObjectBase();
        operator bool() const;

    protected:
        virtual LTXC::Uipc::Object&                 getObj();
        virtual std::unique_ptr<LTXC::Uipc::Object> createObject(LTXC::Uipc::RemoteServer& remoteServer, const std::string& objectName) = 0;
        void                                        instantiate();
        void                                        destroy();
        static void                                 staticCallbackFromRemoteServer(void* instance, const std::string& service, ServerChangeType changeType);
        void                                        callbackFromRemoteServer(const std::string& service, ServerChangeType changeType);

        mutable std::mutex                  mutex;
        AutoRemoteServer&                   server;
        std::string                         objectName;
        std::unique_ptr<LTXC::Uipc::Object> objectPtr;
        int32_t                             remoteServerSubscriberId;
    };

    // The derived class contains the functions that require knowledge of a specified Uipc object
    template <class T>
    class AutoObject : public AutoObjectBase
    {
    public:
        AutoObject(AutoRemoteServer& server, std::string const& objectName)
            : AutoObjectBase(server, objectName)
        {
            // attempt instantiation, just in case the server is already available
            // it will silently fail if it isn't
            instantiate();
        }

        virtual ~AutoObject()
        {
        }

        // uipcPing is in the generated code for a specific Uipc object, so this function can't
        // be in the base class
        void pingServer()
        {
            try
            {
                if (bool())
                    get().uipcPing();
            }
            catch (std::exception&)
            {
                server.disconnect();
            }
        }

        // Note: Never try to store a reference to the object, since it could be deleted at any time
        // Storing copies of the object is fine.
        virtual T get()
        {
            std::lock_guard<std::mutex> guard(mutex);
            return dynamic_cast<T&>(getObj());
        }

    protected:
        virtual std::unique_ptr<LTXC::Uipc::Object> createObject(LTXC::Uipc::RemoteServer& remoteServer, const std::string& objectName)
        {
            try
            {
                return std::unique_ptr<LTXC::Uipc::Object>(new T(remoteServer, objectName));
            }
            catch(std::exception&)
            {
            }
            return std::unique_ptr<LTXC::Uipc::Object>();
        }
    };
}
}
#endif
