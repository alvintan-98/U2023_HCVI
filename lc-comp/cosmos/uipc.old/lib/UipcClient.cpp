#include "UipcClient.h"
#include "UipcCommsManager.h"
#include "UipcException.h"
#include <stdint.h>
#include <tuple>

using namespace std;
using namespace LTXC::Uipc;


//-----------------------------------------------------------------------------
//
// Default constructor. The client object will contain an empty object
// reference.
//
//-----------------------------------------------------------------------------

Client::Client()
{
}


//-----------------------------------------------------------------------------
//
// Constructs a client object from the object reference in the passed-in
// object.
//
//-----------------------------------------------------------------------------

Client::Client(const Object& obj)
    : Object(obj)
    , commsMgr(CommsManager::getManager(oref->ipAddress))
{
}


//-----------------------------------------------------------------------------
//
// Copy constructor.
//
//-----------------------------------------------------------------------------

Client::Client(const Client& rhs)
    : Object(rhs)
    , commsMgr(rhs.commsMgr)
{
}


//-----------------------------------------------------------------------------
//
// Destructor.
//
// Note, this does not tell the server we are going away. It is up to the
// client to explictly call uipcDestroy if it wants to tell the server.
//
//-----------------------------------------------------------------------------

Client::~Client()
{
}


//-----------------------------------------------------------------------------
//
// Request the server-side servant to delete itself. Note, the servant may or
// may not perform the delete.
//
//-----------------------------------------------------------------------------

void Client::uipcDestroy()
{
    shared_ptr<Comms> comms = commsMgr->getComms();

    comms->destroyObject(oref->objectId);
}


//-----------------------------------------------------------------------------
//
// Checks that the server-side servant is still alive. An exception will be
// thrown if it isn't alive.
//
//-----------------------------------------------------------------------------

void Client::uipcPing() // Move implementation to Comms object just like destroyObject ??
{
    shared_ptr<Comms> comms = commsMgr->getComms();

    comms->writeMethodCall(oref->objectId, 4004447272U); // call calcCrc("uipcPing") ??
    comms->writeEndOfData();
    comms->checkExceptions();
    comms->readEndOfData();
}


//-----------------------------------------------------------------------------
//
// Checks that the server-side servant is still alive. An exception will be
// thrown if it isn't alive.
//
//-----------------------------------------------------------------------------

vector<string> Client::uipcGetInterfaceMethods() // Move implementation to Comms object just like destroyObject??
{
    shared_ptr<Comms> comms = commsMgr->getComms();

    comms->writeMethodCall(oref->objectId, crcUipcGetInterfaceMethods);
    comms->writeEndOfData();
    comms->checkExceptions();

    vector<string> methods;
    methods = comms->readArrayOfString();
    comms->readEndOfData();

    return methods;
}
