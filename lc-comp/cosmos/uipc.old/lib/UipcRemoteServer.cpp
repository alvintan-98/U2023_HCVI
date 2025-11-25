#include "UipcRemoteServer.h"
#include "UipcBufferedSocket.h"
#include "UipcException.h"
#include "UipcPortsDir.h"
#include <list>
#include <set>
#include <sstream>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string.h>
#include <thread>
#ifdef __linux__
#include <netdb.h>
#include <sys/inotify.h>
#include <unistd.h>
#else
#include <WinSock2.h>
#include <Ws2tcpip.h>
#include <process.h>
#endif

using namespace std;
using namespace LTXC::Uipc;


RemoteServer::RemoteServer()
{
}


#ifdef __linux__

//-----------------------------------------------------------------------------
//
// Looks up the service on the tester and returns it's IP address and port.
//
// Return string format: ip-address:port
//
//-----------------------------------------------------------------------------

string LTXC::Uipc::lookupService(const string& tester, const string& service)
{
    string address;

    // Find the port and ip-address for the requested service.

    ifstream file(PortsDir::getFilename(tester, service));

    // And read the contents of the file.

    file >> address;

    // Did we read the file successfully?

    if (!file.good())
    {
        string error = "Cannot read service information for " + service
                       + " on host " + tester
                       + ", perhaps the server is not running";
        throw CommsException(error);
    }

    return address;
}


RemoteServer::RemoteServer(const string& tester, const string& service)
    : commsMgr(CommsManager::getManager(IpAddress(lookupService(tester, service))))
{
    sendConnectionInfo();
}

#endif

RemoteServer::RemoteServer(const string& ipAddr, uint16_t port)
    : commsMgr(CommsManager::getManager(IpAddress(ipAddr, port)))
{
    sendConnectionInfo();
}


RemoteServer::RemoteServer(const string& address)
    : commsMgr(CommsManager::getManager(IpAddress(address)))
{

    sendConnectionInfo();
}


RemoteServer::~RemoteServer()
{
}


Object RemoteServer::getNamedObject(uint32_t      classId,
                                    const string& instanceName)
{
    shared_ptr<Comms> comms = commsMgr->getComms();

    comms->writeFieldId('N');
    comms->writeUint(classId);
    comms->writeString(instanceName);
    comms->writeEndOfData();

    if (comms->peek() != 'o')
        comms->checkExceptions();

    Object obj = comms->readObject();
    comms->readEndOfData();

    return obj;
}


//-----------------------------------------------------------------------------
//
// Checks that the server is still alive. An exception will be thrown if it
// isn't alive.
//
//-----------------------------------------------------------------------------

void RemoteServer::ping()
{
    shared_ptr<Comms> comms = commsMgr->getComms();

    // If we get any exception here, it means the server is down

    comms->writeMethodCall(0, 4004447272U); // call calcCrc("uipcPing") ??
    comms->writeEndOfData();

    // Old servers will give us a comms exception because they don't
    // implement the ping function. This is ok, the server is still alive.

    try
    {
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (CommsException&)
    {
    }
}


//-----------------------------------------------------------------------------
//
// When we make a new connection to a server, tell the server who we are.
// This is useful for debugging connection issues.
//
//-----------------------------------------------------------------------------

void RemoteServer::sendConnectionInfo()
{
    shared_ptr<Comms> comms = commsMgr->getComms();

    // Nothing to do if there is no socket, we are already the server side

    if (!comms->isSockValid())
        return; // Can this ever fail ??

	// Who are we?

    char host[NI_MAXHOST];
	if (gethostname(host, NI_MAXHOST) != 0)
		throw CommsException("cannot get hostname");

    // Now write any extra info as a Uipc structure.

    comms->writeFieldId('I'); // Client info follows
    comms->writeFieldId('s');
    comms->writeUint(2);
    comms->writeUint(3475444733U); // crc("host");
    comms->writeString(host);
    comms->writeUint(1431356653U); // crc("pid");
#ifdef __linux__
    comms->writeUint(getpid());
#else
    comms->writeUint(_getpid());
#endif
    comms->writeEndOfData();

    // Correct for introduced change in protocol

    if (comms->peek() != 's')
        comms->checkExceptions();

    // Now read back the server's extra info structure. We ignore everything
    // for now because we don't support any extra server info.

    comms->checkFieldId('s');
    comms->skipStructure();
    comms->readEndOfData();
}

//-----------------------------------------------------------------------------
//          
// This will switch the connection to be encrypted.
//
//-----------------------------------------------------------------------------

void RemoteServer::resetBuffers()
{
    // Construct our client key

    const char*  shared = "Maximum buffer size exceeded";
    unsigned int now    = (unsigned)time(0);
#ifdef __linux__
    int clientRandom = rand_r(&now) ^ getpid();
#else
    srand(now);
    int clientRandom = rand() ^ _getpid();
#endif
    uint32_t clientKey = clientRandom ^ ((const uint32_t*)shared)[4];

    // Write our key

    shared_ptr<Comms> comms = commsMgr->getComms();
    comms->writeFieldId('B');
    comms->writeUint(clientKey);
    comms->writeEndOfData();

    // Read the server's key

    comms->checkExceptions();
    uint32_t serverKey = comms->readUint();
    comms->readEndOfData();

    // Switch to encrypted transmission

    comms->setBufferSize(clientRandom ^ serverKey);
}
