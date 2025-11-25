#include "ServerMonitor.h"

#ifdef __linux__
#include <netdb.h>
#include <sys/inotify.h>
#include <unistd.h>
#include "UipcPortsDir.h"
#include <list>
#include <set>
#include <sstream>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string.h>
#include <thread>

using namespace std;
using namespace LTXC::Uipc;

// Some stuff we want to keep track of for each service that we are waiting on
struct Watch
{
    string               tester;  // tester name
    string               service; // service to look for
    void*                instance;
    ServerUpdateCallback callback; // function to call when the service is modified
    int                  watchDescriptor;
};

struct WatchesData
{
    WatchesData()
        : inotifyFd(-1)
    {
    }
    std::map<uint32_t, Watch> watches;        // map of services that we are looking for
    int                       inotifyFd;      // inotify descriptor
    mutex                     watchesMutex;   // mutex to protect the watch list
    std::thread               inotify_thread; // another thread where we will be polling for services to come up
};

static WatchesData& watchData()
{
    static auto* instance = new WatchesData {};
    return *instance;
}

static const unsigned WATCH_MASK = // changes that we are monitoring for
    IN_CREATE | IN_DELETE | IN_DELETE_SELF | IN_ATTRIB | IN_MODIFY;


//-----------------------------------------------------------------------------
//
// This is the main loop that will be waiting for services to become available
//
//-----------------------------------------------------------------------------

static void watchThread()
{
    timeval timeout {0, 100000}; // 0 seconds, 100000 usec
    size_t  counter = 0;
    while (1)
    {
        // every 10th iteration (once per second), ping the servers. The inotify
        // service doesn't work across NFS, so we cannot count on it.
        if (counter++ >= 10)
        {
            lock_guard<mutex> lock(watchData().watchesMutex);
            for (std::map<uint32_t, Watch>::const_iterator watchIter = watchData().watches.begin(); watchIter != watchData().watches.end();)
            {
                const Watch& watch = watchIter->second;
                watch.callback(watch.instance, watch.service, ServerChangeType::Ping);
                ++watchIter;
            }
            counter = 0;
            continue;
        }
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(watchData().inotifyFd, &readfds);

        timeout    = {0, 100000};
        int numfds = select(watchData().inotifyFd + 1, &readfds, 0, 0, &timeout);
        if (numfds < 0) // error
            break;

        char buffer[1024];

        // Read event(s) from non-blocking inotify fd (non-blocking specified in inotify_init1 above).
        ssize_t length = read(watchData().inotifyFd, buffer, 1024);
        { // one of the modified files has changed
            lock_guard<mutex> lock(watchData().watchesMutex);

            if (watchData().watches.empty())
                return; // exit if no more watches

            // Loop through event buffer
            for (int i = 0; i < length;)
            {
                struct inotify_event* event = (struct inotify_event*)&buffer[i];
                if (event->len)
                {
                    // See if the file name matches any of the services that we are looking for
                    string               name = event->name ?: "";
                    std::vector<int32_t> subscribersToRemove;
                    for (std::map<uint32_t, Watch>::const_iterator watchIter = watchData().watches.begin(); watchIter != watchData().watches.end();)
                    {
                        const Watch& watch       = watchIter->second;
                        string       serviceName = watch.service + ".uipc";

                        if ((name == serviceName) || (name.find("-" + serviceName) != string::npos))
                        {
                            try
                            {
                                if (event->mask & IN_MODIFY || event->mask & IN_CREATE)
                                {
                                    watch.callback(watch.instance, watch.service, ServerChangeType::Created);
                                }
                                else if (event->mask & IN_DELETE)
                                {
                                    watch.callback(watch.instance, watch.service, ServerChangeType::Destroyed);
                                }
                            }
                            catch (std::exception&)
                            {
                                subscribersToRemove.push_back(watchIter->first);
                            }
                        }
                        ++watchIter;
                    }
                    for (auto it = subscribersToRemove.begin(); it != subscribersToRemove.end(); ++it)
                        watchData().watches.erase(*it);
                }
                i += (int)sizeof(inotify_event) + event->len;
            }
        }
    }
}

// Add a new service that we are waiting on
static int addWatch(void* instance, const std::string& tester, const std::string& service,
                    ServerUpdateCallback callback, int subscriberId)
{
    {
        lock_guard<mutex> lock(watchData().watchesMutex);

        // If inotify has not yet been set up, start it now
        if (watchData().inotifyFd == -1)
            watchData().inotifyFd = inotify_init1(IN_NONBLOCK);

        string watchPath       = PortsDir::getPortsDir(tester);
        int    watchDescriptor = inotify_add_watch(watchData().inotifyFd, watchPath.c_str(), WATCH_MASK);
        watchData().watches.insert(make_pair(subscriberId, Watch {tester, service, instance, callback, watchDescriptor}));
    }
    if (!watchData().inotify_thread.joinable())
        watchData().inotify_thread = thread(watchThread);
    return subscriberId;
}
//
// Add a new service that we are waiting on
static void removeWatch(int subscriberId)
{
    bool watchesEmpty = false;
    {
        lock_guard<mutex> lock(watchData().watchesMutex);
        auto              watchIter = watchData().watches.find(subscriberId);
        if (watchIter != watchData().watches.end())
        {
            inotify_rm_watch(watchData().inotifyFd, watchIter->second.watchDescriptor);
            watchData().watches.erase(watchIter);
        }
        watchesEmpty = watchData().watches.empty(); // set this flag while we still have the mutex
    }
    // thread should exit automatically once watches is empty()
    if (watchesEmpty && watchData().inotify_thread.joinable())
        watchData().inotify_thread.join();
}

int ServerMonitor::nextSubscriberId = 0;
ServerMonitor::ServerMonitor(const std::string& tester)
    : tester(tester)
{
}

ServerMonitor::ServerMonitor()
{
}

int ServerMonitor::subscribe(std::string service, void* instance, ServerUpdateCallback callback)
{
    return addWatch(instance, tester, service, callback, nextSubscriberId++);
}

void ServerMonitor::unsubscribe(int subscriberId)
{
    removeWatch(subscriberId);
}

ServerMonitor& ServerMonitor::instance(const std::string& tester)
{
    static auto*                instances = new std::map<string, ServerMonitor*>();
    static mutex                instancesMutex;
    std::lock_guard<std::mutex> guard(instancesMutex);

    auto instancesIter = instances->find(tester);
    if (instancesIter == instances->end())
        instancesIter = instances->insert(make_pair(tester, new ServerMonitor(tester))).first;
    return *(instancesIter->second);
}
#endif
