#pragma once

#include "UipcServant.h"
#include "UipcRawSocket.h"
#include <map>
#include <memory>
#include <mutex>
#include <vector>
#include <thread>
#include <set>
#include <mutex>

namespace LTXC { namespace Uipc {
    class BufferedSocket;

    class LocalServer
    {
    public:
        explicit LocalServer(bool autoShutdown = false);
        virtual ~LocalServer();

        void        publishService(const std::string& service);
        void        publishService(const std::string& tester, const std::string& service);
        void        requestShutdown();
        void        waitForShutdown();
        void        setAutoShutdown(bool autoShutdown = true);
        static void requestShutdownAllServers();
        static void waitForShutdownAllServers();

        void serve(Servant* object);
        void serve(const std::shared_ptr<Servant>& object);
        void serve(Servant* object, const std::string& name);
        void serve(const std::shared_ptr<Servant>& object, const std::string& name);
        void unregisterServant(Servant* object);
        void unregisterServant(const std::shared_ptr<Servant>& object);

        uint16_t getPort() const;
        int      getNumConnectedClients();

        Object                   getNamedObject(uint32_t classId, const std::string& name);
        std::shared_ptr<Servant> getServant(uint32_t objectId);

    private:
        static void  runMainLoop(LocalServer* ptr);
        void         mainLoop();
        void         receiveRequests(ServerInputComms* ptr);
        void         shutdownServers();
        bool         getSocket(RawSocket& s);
        std::thread* findFirstDeadThread();
        void         reapDeadThreads();

#ifdef __linux__
        std::mutex  portsFileMutex;
        std::string portsFile;
#endif
        uint16_t    port;
        std::thread mainLoopThread; // Thread of our main loop.

        std::mutex sockMutex;
        RawSocket  sock;

        // Map of all the server threads we've started

        std::mutex                                commsMapMutex;
        std::map<std::thread*, ServerInputComms*> commsThreads;

        // Map from an objectId to a particular object instance.

        std::recursive_mutex                         objectMapMutex;
        std::map<uint32_t, std::shared_ptr<Servant>> allObjects;

        // Map from a classId type to an object name to an objectId.

        std::map<uint32_t, std::map<std::string, uint32_t>> namedObjects;
    };
}}
