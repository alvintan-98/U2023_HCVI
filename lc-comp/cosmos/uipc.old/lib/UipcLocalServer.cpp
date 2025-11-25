#include "UipcLocalServer.h"
#include "UipcException.h"
#include "UipcPortsDir.h"
#include "UipcServerInputComms.h"
#include "UipcBufferedSocket.h"
#include "UipcUMask.h"
#include <stdint.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include <map>
#include <set>
#include <fstream>
#include <mutex>
#ifdef __linux__
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#else
#include <WinSock2.h>
#include <Ws2tcpip.h>
#include <process.h>
#endif
#include <sstream>

using namespace std;
using namespace LTXC::Uipc;

namespace {
struct ServerInfo
{
    ServerInfo();
    ServerInfo(bool autoShutdown);

    bool        autoShutdown;
    int         clientCount;
};


ServerInfo::ServerInfo()
{
    autoShutdown = false;
    clientCount  = 0;
}


ServerInfo::ServerInfo(bool autoShutdown)
 : autoShutdown(autoShutdown)
{
    clientCount = 0;
}

    struct AllServersData
    {
        AllServersData()
            : mtx{}
            , lookup{}
        {
        }
        mutex                         mtx;
        map<LocalServer*, ServerInfo> lookup;
    };

    AllServersData& allServers()
    {
        static auto* instance = new AllServersData{};
        return *instance;
    }
}


#ifdef __linux__
//-----------------------------------------------------------------------------
//
// Checks to see if the service we are going to start is actually already
// running.
//
//-----------------------------------------------------------------------------

static bool isPortInUse(const string& portsFile)
{
    // Can we read the contents of the ports file?

    string address;

    ifstream file(portsFile);
    file >> address;
    if (!file.good())
        return false; // If not, then the port is not in use

    // The ports file exists, but maybe its old and just not cleaned up.
    // Is the server actually running?

    RawSocket sock;
    try
    {
        sock = makeSocketToServer(IpAddress(address));
    }
    catch (std::exception&)
    {
        return false; // Can't connect to the server, so it's not running
    }

    return sock.isValid();
}
#endif


//-----------------------------------------------------------------------------
//
// This is a separate method so that we can get the server's info and then
// unlock the mutex. We don't want to hang on to the lock while we are
// waiting for the server to die.
//
//-----------------------------------------------------------------------------

thread* LocalServer::findFirstDeadThread()
{
	lock_guard<mutex> lock(commsMapMutex);

    for (auto it = commsThreads.begin(); it != commsThreads.end(); ++it)
    {
        if (it->second == 0)
        {
            thread* t = it->first;
            commsThreads.erase(it);
            return t;
        }
    }

    return 0;
}


//-----------------------------------------------------------------------------
//
// If any entries in the server map have a thread id but no corresponding
// server (the server pointer is null), then the server has quit (or died)
// and the thread needs to be joined to clean it up.
//
//-----------------------------------------------------------------------------

void LocalServer::reapDeadThreads()
{
    thread* t;

    while ((t = findFirstDeadThread()) != 0)
    {
        t->join();
        delete t;
    }
}


LocalServer::LocalServer(bool autoShutdown)
{
    RawSocket::initialize();

    sock = makeServerSocket();
#ifdef __linux__
    if (sock <= STDERR_FILENO)
        throw runtime_error("socket is not usable");
#endif

    port = sock.getPort(); // Remember for future use

    lock_guard<mutex> lock(allServers().mtx);
    allServers().lookup[this] = ServerInfo(autoShutdown);

    mainLoopThread = thread(runMainLoop, this);
}


LocalServer::~LocalServer()
{
	requestShutdown();
	waitForShutdown();

	// When the allObjects map is deleted, every servant it contains is
	// deleted. However, When a servant is deleted, it will unregister itself
	// from the server which tries to remove it from the map. This is not a
	// good thing to do when the map is going away! Therefore, disconnect
	// (remove) the server from all the objects so that they don't try to
	// unregister.

	lock_guard<recursive_mutex> lock(objectMapMutex);

	for (auto it = allObjects.begin(); it != allObjects.end(); ++it)
		it->second->uipcSetServer(0);
}


//-----------------------------------------------------------------------------
//
// Publish our IP address and port for the service.
//
//-----------------------------------------------------------------------------

#ifdef __linux__	// We never publish for windows clients
void LocalServer::publishService(const string& service)
{
    publishService("", service);
}

void LocalServer::publishService(const string& tester, const string& service)
{
	UMask umask(0);

	// Remember the filename for later.
    std::lock_guard<std::mutex> lock(portsFileMutex);
    try
    {
        portsFile = PortsDir::getFilename(tester, service);
    }
    catch (std::exception& e)
    {
        throw CommsException("Unable to start service " + service + ", " + e.what());
    }

    // Is this service already running?

    if (isPortInUse(portsFile))
        throw CommsException(service + " service is already running");

    // We're good to go. Write the info to the file.

    ofstream file;
    file.open(portsFile.c_str(), ios_base::trunc);

    file << getHostname() << ":" << port << endl;

    if (!file.good())
		throw CommsException(string("cannot save Uipc service information to ") + portsFile);
}
#else
void LocalServer::publishService(const string&)
{
}
#endif


uint16_t LocalServer::getPort() const
{
	return port;
}


int LocalServer::getNumConnectedClients()
{
    lock_guard<mutex> lock(allServers().mtx);

    return allServers().lookup[this].clientCount;
}


void LocalServer::runMainLoop(LocalServer* ptr)
{
#ifdef __linux__
    pthread_setname_np(pthread_self(), "UipcMainLoop");
#endif

    LocalServer* server = (LocalServer*)ptr;
	server->mainLoop();
}


void LocalServer::mainLoop()
{
    RawSocket s;

    // Keep accepting connections until we are shutdown

    while (getSocket(s))
    {
        RawSocket accepted = accept(s, 0, 0);

        // Start a new thread for each new connection. If a signal interrupted
        // the accept call, then the returned socket will not be valid and so
        // we will just go back and restart the while loop.

        if (accepted.isValid())
        {
            accepted.enableKeepAlive();    // Because we are a server

            ServerInputComms* comms = new ServerInputComms(this, accepted);

            {
                lock_guard<mutex> lock(allServers().mtx);
                ++allServers().lookup[this].clientCount;
            }

			// Creating the thread and storing the thread-id
			// needs to be an atomic operation.

            lock_guard<mutex> lock(commsMapMutex);

            thread* tptr       = new thread(&LocalServer::receiveRequests, this, comms);
            commsThreads[tptr] = comms;
        }

        // Now is a good time to reap any dead server threads.

		reapDeadThreads();
	}

	shutdownServers();
	reapDeadThreads();
#ifdef __linux__
    // Remove the ports file to un-publish the service.
    std::lock_guard<std::mutex> lock(portsFileMutex);
    unlink(portsFile.c_str());
#endif

}


bool LocalServer::getSocket(RawSocket& s)
{
    lock_guard<mutex> lock(sockMutex);

    s = sock;
    return sock.isValid();
}


void LocalServer::requestShutdown()
{
    lock_guard<mutex> lock(sockMutex);

	// Shutdown the socket that accept is waiting on. This  will cause it
	// to return (with an error) and hence break out of mainLoop.

    sock.shutdown();
    sock.close();
}


void LocalServer::waitForShutdown()
{
	if (mainLoopThread.joinable())
		mainLoopThread.join();
}

void LocalServer::requestShutdownAllServers()
{
    lock_guard<mutex> lock(allServers().mtx);
    auto              it = allServers().lookup.begin(), end = allServers().lookup.end();
    for (; it != end; ++it)
        it->first->requestShutdown();
}

void LocalServer::waitForShutdownAllServers()
{
    lock_guard<mutex> lock(allServers().mtx);
    auto              it = allServers().lookup.begin(), end = allServers().lookup.end();
    for (; it != end; ++it)
        it->first->waitForShutdown();
}


void LocalServer::receiveRequests(ServerInputComms* comms)
{
#ifdef __linux__
    pthread_setname_np(pthread_self(), "UipcRequests");
#endif

	// If the client quits cleanly, then serviceLoop will just return.
	// If the connection is disconnected unexpectedly, then an exception
	// will be thrown. In either case, we just need the same clean up
	// and then we exit the thread.

	try
	{
		comms->serviceLoop();
	}
    catch (CommsException&)
	{
		// Nothing special to do here.
	}
	catch (...)
	{
		// Nothing much we can do here. Catch it so we can clean up.
	}

	// Remove ourselves from the list of servers.

	{
		lock_guard<mutex> lock(commsMapMutex);

		for (auto it = commsThreads.begin(); it != commsThreads.end(); ++it)
		{
			if (it->second == comms)
				it->second = 0;
		}
	}

    // Do we need to shutdown the server when the last client disconnects?

    {
        lock_guard<mutex> lock(allServers().mtx);

        if ((--allServers().lookup[this].clientCount == 0)
            && allServers().lookup[this].autoShutdown)
        {
            requestShutdown();
        }
	}

	// Clean up.

	delete comms;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------


void LocalServer::shutdownServers()
{
	lock_guard<mutex> lock(commsMapMutex);

	for (auto it = commsThreads.begin(); it != commsThreads.end(); ++it)
	{
        if (it->second != 0)
        {
		    it->second->shutdown();
		    it->second = 0;    // So reapDeadThreads will wait for the thread
        }
	}
}


void LocalServer::serve(Servant* object)
{
	serve(shared_ptr<Servant>(object));
}


void LocalServer::serve(const shared_ptr<Servant>& object)
{
	object->uipcSetServer(this);

	uint32_t objectId = object->uipcGetObjectId();

	lock_guard<recursive_mutex> lock(objectMapMutex);

	allObjects[objectId] = object;
}


void LocalServer::serve(Servant* object, const string& name)
{
	serve(shared_ptr<Servant>(object), name);
}


void LocalServer::serve(const shared_ptr<Servant>& object, const string& name)
{
	serve(object);

	uint32_t objectId = object->uipcGetObjectId();
	uint32_t classId  = object->uipcGetClassId();

	// Now add it to the named objects map.
	// The names are unique per class type.

	lock_guard<recursive_mutex> lock(objectMapMutex);

    map<string, uint32_t>& objects = namedObjects[classId];

	auto it = objects.find(name);
	if (it != objects.end())
		throw CommsException("duplicate named object");

	objects[name] = objectId;
}


void LocalServer::unregisterServant(Servant* servant)
{
    uint32_t objectId = servant->uipcGetObjectId();

    lock_guard<recursive_mutex> lock(objectMapMutex);

    auto it = allObjects.find(objectId);
    if (it != allObjects.end()) // Check in case it's not registered.
        allObjects.erase(it);
}

void LocalServer::unregisterServant(const std::shared_ptr<Servant>& servant)
{
	uint32_t objectId = servant->uipcGetObjectId();

	lock_guard<recursive_mutex> lock(objectMapMutex);

	auto it = allObjects.find(objectId);
	if (it != allObjects.end())	// Check in case it's not registered.
		allObjects.erase(it);
}


//-----------------------------------------------------------------------------
//
// If the name isn't found, then an empty ObjectReference is returned.
// The objectId in an empty ObjectReference is zero.
//
//-----------------------------------------------------------------------------

Object LocalServer::getNamedObject(uint32_t classId, const string& name)
{
	auto oref = make_shared<ObjectReference>();

    oref->ipAddress.host = "";
    oref->ipAddress.port = port;
#ifdef __linux__
	oref->pid      = getpid();
#else
	oref->pid      = _getpid();
#endif
	oref->classId  = classId;
	oref->objectId = 0;	// Not yet a valid object.

	// Look up the object's class and name. If they are not found, then
	// the objectId will remain zero.

	lock_guard<recursive_mutex> lock(objectMapMutex);

	auto it = namedObjects.find(classId);
	if (it != namedObjects.end())
	{
        map<string, uint32_t>& objects = it->second;

		auto it2 = objects.find(name);
		if (it2 != objects.end())
			oref->objectId = it2->second;
	}

	shared_ptr<Servant> s = getServant(oref->objectId);

	if (s)
		return *s;
	else
	{
		Object obj;
		obj.oref = oref;	// Hack

		return obj;	// Contains an empty/null object reference.
	}
}


//-----------------------------------------------------------------------------
//
// Find the servant with the specified objectId.
//
// If the servant does not exist (perhaps it has already been deleted),
// then null is returned.
//
//-----------------------------------------------------------------------------

shared_ptr<Servant> LocalServer::getServant(uint32_t objectId)
{
	lock_guard<recursive_mutex> lock(objectMapMutex);

	auto it = allObjects.find(objectId);

	if (it != allObjects.end())
		return it->second;
	else
		return shared_ptr<Servant>();
}
