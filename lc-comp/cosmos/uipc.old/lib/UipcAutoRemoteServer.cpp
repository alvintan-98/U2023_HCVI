#ifdef __linux__
#include "UipcAutoRemoteServer.h"

using namespace std;
using namespace LTXC::Uipc;

int AutoRemoteServer::nextSubscriberId = -1;

AutoRemoteServer::AutoRemoteServer(const std::string& tester, const std::string& service)
    : tester(tester)
    , service(service)
    , serverMonitorSubscriberId(-1)
    , serverUpFlag(false)
{
    if (this->tester.empty())
        this->tester = getenv("LTX_TESTER") ?: "";

    instantiate();
    subscribeToServerMonitor();
}

AutoRemoteServer::~AutoRemoteServer()
{
    disconnect();
    unsubscribeFromServerMonitor();
}

void AutoRemoteServer::setTesterName(const std::string& newTester)
{
    if (newTester != tester)
    {
        disconnect();
        unsubscribeFromServerMonitor();
        tester = newTester;
        instantiate();
        subscribeToServerMonitor();
    }
}

int32_t AutoRemoteServer::subscribe(void* instance, ServerUpdateCallback callback)
{
    lock_guard<mutex> lg(subscribersMutex);
    subscribers[++nextSubscriberId] = make_pair(instance, callback);
    return nextSubscriberId;
}

void AutoRemoteServer::unsubscribe(int32_t subscriberId)
{
    lock_guard<mutex> lg(subscribersMutex);
    subscribers.erase(subscriberId);
}

bool AutoRemoteServer::isServerUp() const
{
    return serverUpFlag;
}

void AutoRemoteServer::pingServer()
{
    if (!isServerUp())
    {
        instantiate();
    }
    else
    {
        try
        {
            lock_guard<mutex> lg(serverMutex);
            server->ping(); // throws an exception if server is not running
        }
        catch (exception&)
        {
            disconnect();
        }
    }
}

std::shared_ptr<RemoteServer> AutoRemoteServer::getServer()
{
    lock_guard<mutex> lg(serverMutex);
    return server;
}

void AutoRemoteServer::instantiate()
{
    unique_lock<mutex> lock(serverMutex);
    if (server)
    {
        try
        {
            server->ping(); // throws an exception if server is not running
            return;
        }
        catch (exception&)
        {
        }
    }

    try
    {
            server = shared_ptr<RemoteServer>(new RemoteServer(tester, service));
            lock.unlock();
            notifySubscribers(service, ServerChangeType::Created);
            {
                // Make sure we flag the server is up after notifying subscribers so that
                // they can hook up the object before users start trying to call them
                serverUpFlag = true;
            }
        }
    catch (exception&)
    {
    }
}

void AutoRemoteServer::subscribeToServerMonitor()
{
    if (!service.empty())
        serverMonitorSubscriberId = ServerMonitor::instance(tester).subscribe(service, this, staticCallbackFromServerMonitor);
}

void AutoRemoteServer::unsubscribeFromServerMonitor()
{
    if (serverMonitorSubscriberId >= 0)
    {
        ServerMonitor::instance(tester).unsubscribe(serverMonitorSubscriberId);
        serverMonitorSubscriberId = -1;
    }
}

void AutoRemoteServer::disconnect()
{
    bool serverShutDown = false;
    {
        lock_guard<mutex> lg(serverMutex);
        if (server)
        {
            serverUpFlag = false;
            server.reset();
            serverShutDown = true;
        }
    }
    if (serverShutDown)
        notifySubscribers(service, ServerChangeType::Destroyed);
}

void AutoRemoteServer::staticCallbackFromServerMonitor(void* instance, const std::string& service, ServerChangeType changeType)
{
    static_cast<AutoRemoteServer*>(instance)->callbackFromServerMonitor(service, changeType);
}

void AutoRemoteServer::callbackFromServerMonitor(const std::string& serviceChanged, ServerChangeType changeType)
{
    if (service == serviceChanged)
    {
        if (changeType == ServerChangeType::Created)
            instantiate();
        else if (changeType == ServerChangeType::Destroyed)
            disconnect();
        else if (changeType == ServerChangeType::Ping)
            pingServer();
    }
}

void AutoRemoteServer::notifySubscribers(const std::string& serviceChanged, ServerChangeType changeType)
{
    lock_guard<mutex> lg(subscribersMutex);
    for (auto subscriberIter = subscribers.begin(); subscriberIter != subscribers.end(); ++subscriberIter)
        subscriberIter->second.second(subscriberIter->second.first, serviceChanged, changeType);
}


#endif
