#include "stdafx.h"
#include <rpc.h> 
#include <d32-rpc.h>
#include "wave_con.h"

#include "WaveConnectServer.h"
#include "CWaveConnectServer.h"

/* WED waveform connection functions */
#ifdef __cplusplus
extern "C" {
#endif

// Integer error return codes...
static int systemError = E_SYSTEM_ERROR;
static int lockError = E_NO_LOCK;
static int accessError = E_NO_ACCESS;

//================================================================================================================================
// Function name	:                  *open_connection_3
// Description	    : Called by RPC when a client requests an open connection.
// Return type		: int  
// Argument         : OPEN_MSG openMessage
int* open_connection_3(OPEN_MSG* openMessage, void* pv)
{
	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	// Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	// We have the service request in parameter 2 to get some info about the client
	svc_request* svcrqst = (svc_request*) pv;

	// Now we parse the OPEN_MSG to get the information and spawn the TCP listener thread.
	ClientInfo cInfo;
	//_tcscpy( cInfo.hostname, openMessage->client_host_name );
	charTo_TCHAR( openMessage->client_host_name, cInfo.hostname, 20 );
	cInfo.tcpPort = htons(openMessage->client_notify_port);
	cInfo.udpPort = htons(openMessage->client_reconnect_port);
	cInfo.server = server;

	//	Get the client's IP address and port
	cInfo.rpcPortInfo = svc_getcaller(svcrqst->hSvc);

	//	Adds the client to our list as well as initiating port listening for the given client
	addClient(cInfo);

	//	Next we want to send a notification to the Tester Service Provider that we have an open connection.
	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = OPEN_CONNECTION;
	testerRequest.REQUEST_u.openMessage = (Co_OPEN_MSG*) openMessage;

	//	Create a return result
	int* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

//================================================================================================================================
// Function name	:                  *close_connection_3
// Description	    : Called by RPC when a CLOSE_CONNECTION from a client is requested
// Return type		: int  
// Argument         : void
int* close_connection_3(void* nothing, void* pv)
{
	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	//	Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	//------------------------------------------------------
	//	We have the service request in parameter 2 to get some info about the client
	//	So set the client's port information and remove it from our list.
	svc_request* svcrqst = (svc_request*) pv;
	sockaddr_in inCaller = svc_getcaller(svcrqst->hSvc);

	ClientInfo cInfo;
	cInfo.rpcPortInfo = inCaller;
	removeClient(cInfo);
	//------------------------------------------------------

	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = CLOSE_CONNECTION;
	testerRequest.REQUEST_u.i2 = NULL;

	//	Create a return result
	int* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

//================================================================================================================================
// Function name	:                  *lock_tester_3
// Description	    : Called by RPC to lock the tester.
// Return type		: int  
// Argument         : void
int* lock_tester_3(void* nothing, void* pv)
{
	_RPT0(_CRT_WARN,"WaveConnectServer::lock_tester\n");

	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	//	Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	//	Says the tester has been locked, and gives the client who locked it. Will fail if it is locked by
	//	another client.
	if (!lockTester(getCurrentClient()))	{
		return (NULL);
	}

	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = LOCK_TESTER;
	testerRequest.REQUEST_u.i3 = NULL;

	//	Create a return result
	int* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

//================================================================================================================================
// Function name	:                  *unlock_tester_3
// Description	    : Called by RPC to unlock the tester.
// Return type		: int  
// Argument         : void
int* unlock_tester_3(void* nothing, void* pv)
{
	_RPT0(_CRT_WARN,"WaveConnectServer::unlock_tester\n");

	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	//	Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	//	Attempt to unlock the tester resource. Will fail if it is locked by a different client...
	if (!unlockTester(getCurrentClient())) {
		return (NULL);
	}
	
	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = UNLOCK_TESTER;
	testerRequest.REQUEST_u.i4 = NULL;

	//	Create a return result
	int* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

//================================================================================================================================
// Function name	:          *read_waveform_3
// Description	    : Called by RPC to read a waveform object from the tester.
// Return type		: read_result  
// Argument         : READ_MSG readMessage
read_result* read_waveform_3(READ_MSG* readMessage, void* pv)
{
	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	//	Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = READ_WAVEFORM;
	testerRequest.REQUEST_u.readWaveformMessage = (Co_READ_MSG*) readMessage;

	//	Create a return result
	read_result* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

//================================================================================================================================
// Function name	:                  *write_waveform_3
// Description	    : Called by RPC to write a waveform object to the tester
// Return type		: int  
// Argument         : WRITE_MSG writeMessage
int* write_waveform_3(WRITE_MSG* writeMessage, void* pv)
{
	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	//	Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = WRITE_WAVEFORM;
	testerRequest.REQUEST_u.writeMessage = (Co_WRITE_MSG*) writeMessage;

	//	Create a return result
	int* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

//================================================================================================================================
// Function name	:      *read_resources_3
// Description	    : Called by RPC to read the tester resources.
// Return type		: resource_result  
// Argument         : READ_MSG readMessage
resource_result* read_resources_3(READ_MSG* readMessage, void* pv)
{
	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	//	Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = READ_RESOURCES;
	testerRequest.REQUEST_u.readResourcesMessage = (Co_READ_MSG*) readMessage;

	//	Create a return result
	resource_result* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

//================================================================================================================================
// Function name	:       *read_changes_3
// Description	    : Called by RPC to read the changes on the tester
// Return type		: changes_result  
// Argument         : void
changes_result* read_changes_3(void* nothing, void* pv)
{
	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	//	Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = READ_CHANGES;
	testerRequest.REQUEST_u.i8 = NULL;

	//	Create a return result
	changes_result* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

//================================================================================================================================
// Function name	:              *invoke_scope_3
// Description	    : Called by RPC to invoke scope mode.
// Return type		: int_res  
// Argument         : void
int_res* invoke_scope_3(void* nothing, void* pv)
{
	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	//	Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = INVOKE_SCOPE;
	testerRequest.REQUEST_u.i9 = NULL;

	//	Create a return result
	int_res* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

//================================================================================================================================
// Function name	:             *scope_display_3
// Description	    : Called by RPC to do something to the scope display.
// Return type		: void_res  
// Argument         : scope_msg scopeMessage
void_res* scope_display_3(scope_msg* scopeMessage, void* pv)
{
	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	//	Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = SCOPE_DISPLAY;
	testerRequest.REQUEST_u.scopeMessage = (Co_scope_msg*) scopeMessage;

	//	Create a return result
	void_res* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

//================================================================================================================================
// Function name	:         *scope_read_3
// Description	    : Called by RPC to read something in scope mode.
// Return type		: scope_result  
// Argument         : void
scope_result* scope_read_3(void* nothing, void* pv)
{
	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	//	Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = SCOPE_READ;
	testerRequest.REQUEST_u.i11 = NULL;

	//	Create a return result
	scope_result* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

//===============================================================================================================================
// Function name	:             *get_addr_range_3
// Description	    : 
// Return type		: addr_res  
// Argument         :  addr_range_msg* addressRangeMessage
// Argument         : void* pv
addr_res* get_addr_range_3(addr_range_msg* addressRangeMessage, void* pv)
{
	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	//	Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = GET_ADDR_RANGE;
	testerRequest.REQUEST_u.addressRangeMessage = (Co_addr_range_msg*) addressRangeMessage;

	//	Create a return result
	addr_res* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

//===============================================================================================================================
// Function name	:          *get_pinlist_3
// Description	    : 
// Return type		: pinlist_res  
// Argument         :  pinlist_msg* pinilstMessage
// Argument         : void* pv
pinlist_res* get_pinlist_3(pinlist_msg* pinlistMessage, void* pv)
{
	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	//	Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = GET_PINLIST;
	testerRequest.REQUEST_u.pinlistMsg = (Co_pinlist_msg*) pinlistMessage;

	//	Create a return result
	pinlist_res* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

//===============================================================================================================================
// Function name	:              *client_connected_3
// Description	    : 
// Return type		: int_res  
// Argument         :  connected_msg* connectedMessage
// Argument         : void* pv
int_res* client_connected_3(connected_msg* connectedMessage, void* pv)
{
	//	Nasty hack to get the reference to the COM object within these static callback methods.
	CWaveConnectServer* server;
	if (!(server = (CWaveConnectServer*) getServer())) {
		return (NULL);
	}

	//	Make sure we have a valid tester service provider before going further
	IWaveConnectTester* tester;
	if (!(tester = server->getTesterServiceProvider())) {
		return (NULL);
	}

	//	Sets the currently requesting service client's address
	setCurrentClient(svc_getcaller(((svc_request*) pv)->hSvc));

	//	Create a request to specify the type of operation to perform
	REQUEST testerRequest;
	testerRequest.nSerial = getSerial();
	testerRequest.type = CLIENT_CONNECTED;
	testerRequest.REQUEST_u.connectedMsg = (Co_connected_msg*) connectedMessage;

	//	Create a return result
	int_res* pResult;
	if (FAILED(tester->clientRequest(&testerRequest,(RESULT*) &pResult))) {
		return (NULL);
	}

	return (pResult);
}

#ifdef __cplusplus
}
#endif
