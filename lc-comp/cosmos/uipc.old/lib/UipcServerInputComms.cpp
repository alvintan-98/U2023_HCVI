#include "UipcServerInputComms.h"
#include "UipcLocalServer.h"
#include "UipcException.h"
#include <stdexcept>
#include <sstream>
#ifdef __linux__
#include <strings.h>
#include <unistd.h>
#else
#include <process.h>
#endif

using namespace std;
using namespace LTXC::Uipc;


ServerInputComms::ServerInputComms(LocalServer* server, RawSocket sock)
    : Comms(sock)
    , server(server)
    , clientPid(0)
{
    receiveClientVersion();
}


ServerInputComms::~ServerInputComms()
{
}


void ServerInputComms::serviceLoop()
{
    try
    {
        char command;

        while ((command = readFieldId()) != 0)
        {
            switch (command)
            {
            case 'I':
                saveClientInfo();
                break;
            case 'N':
                getNamedObject();
                break;
            case 'M':
                methodCall();
                break;
            case 'D':
                destroyObject();
                break;
            case 'B':
                resetBuffers();
                break;
            default:
                skipUnknown("unknown command", true);
            }
        }
    }
    catch (LTXC::Uipc::CommsException& exp)
    {
        stringstream context;
        context << ", client host " << clientHost
                << ", client pid " << clientPid;
        exp.addContext(context.str());
        throw;
    }
}


void ServerInputComms::saveClientInfo()
{
    // Read the client's info structure

    checkFieldId('s');
    readUint(); // Skip the structure size
    readUint(); // Skip the host crc
    clientHost = readString();
    readUint(); // Skip the pid crc
    clientPid = readUint();
    readEndOfData();

    // Write back an empty structure

    writeNoException();
    writeFieldId('s');
    writeUint(0);
    writeEndOfData();
}


void ServerInputComms::getNamedObject()
{
    uint32_t classId      = readUint();
    string   instanceName = readString();

    readEndOfData();

    Object obj = server->getNamedObject(classId, instanceName);

    if (!obj)
    {
        CommsException exp("no object found");
        writeException(crcCommsException, exp);
    }
    else
    {
        writeNoException();
        writeObject(obj);
        writeEndOfData();
    }
}


void ServerInputComms::methodCall()
{
    uint32_t objectId           = readUint();
    uint32_t methodSignatureCrc = readUint();

    if (objectId == 0)
    {
        // If no object was specified, then the method call is for the
        // server instead.

        if (methodSignatureCrc == 4004447272U) // crc("uipcPing")
        {
            readEndOfData();
            writeNoException();
            writeEndOfData();
        }
        else
            skipUnknown("unknown method", false);
    }
    else
    {
        shared_ptr<Servant> servant = server->getServant(objectId);

        if (servant == 0)
            skipUnknown("unknown object", true);
        else if (!servant->uipcDecodeMethodCall(this, methodSignatureCrc))
            skipUnknown("unknown method", false);
    }
}


//-----------------------------------------------------------------------------
//
// Delete an object. If the object does not exist (perhaps it has already
// been deleted), then the delete request is silently ignored.
//
//-----------------------------------------------------------------------------

void ServerInputComms::destroyObject()
{
    uint32_t objectId = readUint();
    readEndOfData();

    shared_ptr<Servant> servant = server->getServant(objectId);
    if (servant)
    {
        servant->uipcDestroy();

        writeNoException();
        writeEndOfData();
    }
    else
    {
        CommsException exp("unknown object");
        writeException(crcCommsException, exp);
    }
}


//-----------------------------------------------------------------------------
//
// Diffie-Hellman key exchange.
//
// The name of this function is obfuscated.
//
//-----------------------------------------------------------------------------

void ServerInputComms::resetBuffers()
{
    // Construct our server key

    const char*  shared = "Maximum buffer size exceeded";
    unsigned int now    = (unsigned)time(0);
#ifdef __linux__
    int serverRandom = rand_r(&now) ^ getpid();
#else
    srand(now);
    int serverRandom = rand() ^ _getpid();
#endif
    uint32_t serverKey = serverRandom ^ ((const uint32_t*)shared)[4];

    // Read the client's key

    uint32_t clientKey = readUint();
    readEndOfData();

    // Return our key

    writeNoException();
    writeUint(serverKey);
    writeEndOfData();

    // Switch to encrypted transmission

    setBufferSize(clientKey ^ serverRandom);
}


void ServerInputComms::skipUnknown(const string& what, bool commsError)
{
    // Skip everything up to the end of the command.

    while (skipField())
        ;

    // And then return an exception.

    if (commsError)
    {
        CommsException exp(what);
        writeException(crcCommsException, exp);
    }
    else
    {
        NotImplementedException exp(what);
        writeException(crcNotImplementedException, exp);
    }
}
