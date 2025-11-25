//================================================================================================================================
// CWaveConnectServer.cpp : Implementation of CWaveConnectServer
//================================================================================================================================

#include "stdafx.h"
#include "CWaveConnectServer.h"

//===============================================================================================================================
// Function name	: serviceIsTester
// Description	    : returns whether or not the service is a tester.
// Return type		: bool 
bool serviceIsTester()
{
	return ((svr) ? ((CWaveConnectServer*) svr)->isTester() : false);
}

//================================================================================================================================
// Function name	: getServer
// Description	    : Returns a reference to the COM server.
// Return type		: void* 
void* getServer(){
	return svr;
}

//===============================================================================================================================
// Function name	: freeTesterMemory
// Description	    : Gets the tester service provider and tells him to free his memory.
// Return type		: void 
void freeTesterMemory(void* pv)
{
	// Tell the tester to free its memory - here so the RPC server can talk to the Tester Service Provider
	if (pv) { // memory to free...
		if (svr) {
			IWaveConnectTester* tst = ((CWaveConnectServer*) svr)->getTesterServiceProvider();
			if (tst) {
				tst->freeResult((RESULT) pv);
			}
		}
	}
}

//===============================================================================================================================
// Function name	: setRPCServer
// Description	    : Sets the RPC server handle by calling the subsequent method in the COM object
// Return type		: void 
// Argument         : HSERVER* server
void setRPCServer(HSERVER server)
{
	if (svr) {
		((CWaveConnectServer*) svr)->setRPCServer(server);
	}
}

//================================================================================================================================
// Function name	: CWaveConnectServer::setRPCServer
// Description	    : Sets a reference to the RPC server within the COM object - this provides a way of querying which client 
//						is currently requesting services.
// Return type		: void 
// Argument         : HSERVER* server
void CWaveConnectServer::setRPCServer(HSERVER server)
{
	rpcServer = server;
}

HSERVER CWaveConnectServer::getRPCServer()
{
	return (rpcServer);
}

//===============================================================================================================================
// Function name	: setRPCInfo
// Description	    : Sets the program number and version from the RPC server.
// Return type		: void 
// Argument         :  int WCProgramNum
// Argument         : int WCVersion
void setRPCInfo(int WCProgramNum, int WCVersion)
{
	if (svr) {
		((CWaveConnectServer*) svr)->setProgAndVersion(WCProgramNum,WCVersion);
	}
}

//================================================================================================================================
// Function name	: CWaveConnectServer::getTesterServiceProvider
// Description	    : returns the tester service provider.
// Return type		: IWaveConnectTester* 
IWaveConnectTester* CWaveConnectServer::getTesterServiceProvider()
{
	return (testerService);
}

//================================================================================================================================
// Function name	: CWaveConnectServer::isTester
// Description	    : 
// Return type		: bool 
bool CWaveConnectServer::isTester()
{
	return (tspIsTester);
}

//================================================================================================================================
// Function name	: CWaveConnectServer::LogEvent
// Description	    : Simply logs events in the event logger.
// Return type		: void 
// Argument         : WORD wType
// Argument         : DWORD dwID
// Argument         : const _TCHAR* pszS1
// Argument         : const _TCHAR* pszS2
// Argument         : const _TCHAR* pszS3
void CWaveConnectServer::LogEvent(DWORD dwID, const _TCHAR* pszS1, const _TCHAR* pszS2, const _TCHAR* pszS3)
{
	if (log) {
		log->logEvent(dwID,pszS1,pszS2,pszS3);
	}
}

//===============================================================================================================================
// Function name	: CWaveConnectServer::setProgAndVersion
// Description	    : Sets the program number and version that we are using for our RPC server.
// Return type		: void 
// Argument         :  int WCProgramNum
// Argument         : int WCVersion
void CWaveConnectServer::setProgAndVersion(int WCProgramNum, int WCVersion)
{
	RPCProgramID = WCProgramNum;
	RPCVersion = WCVersion;
}

//================================================================================================================================
// Function name	: CWaveConnectServer::Register
// Description	    : 
//
//	Register performs the registration with this COM side of the server and starts the RPC service. This also spawns off a new
//	thread to handle listening on the UDP port for a cancel message from the client.
//
// Return type		: HRESULT __stdcall 
// Argument         :  IWaveConnectTester* tester
// Argument         : int hasHardwareAccess
// Argument         : long RPCProgramID
// Argument         : long RPCVersion
// Argument         : int maximumConnections
HRESULT __stdcall CWaveConnectServer::Register(IWaveConnectTester* tester, int hasHardwareAccess, int sessionNumber, int maximumConnections)
{
	HRESULT hr = E_FAIL;		// assume the worst

	//	Caller must have passed in a reference to the tester service provider...
	if (
		(this->testerService = tester) &&				// valid tester instance
		(
			(sessionNumber == -1) ||					// we determine session #
			(											// else valid for type of access...
				(hasHardwareAccess) ?
					((sessionNumber >= 1)  && (sessionNumber <= 2))
					:
					((sessionNumber >= 1) && (sessionNumber <= 55))
			)
		)
	) {

		//	Determine whether this is a tester or emulator...
		this->tspIsTester = hasHardwareAccess != 0;

		//	Log that we are starting the RPC server...
		this->LogEvent(WC_RPC_START,NULL,NULL,NULL);

		// Make sure that the RPC receive buffer size is set to a large value initially, so we don't
		// fail RPC requests on large waveforms...
		SetReceiveBufferSize(0x4000000);

		//-------------------------------------------------------------------
		//	Starts the RPC server running with the maximum connections flag (the current implementation will only support 1)
		//	in a newly created thread
		MainThreadInfo mtInfo;

		if (mtInfo.hEvent = CreateEvent(NULL,false,false,NULL)) {
			HANDLE hThread;
			DWORD dwThreadId;

			mtInfo.server = this;
			mtInfo.sessionNumber = sessionNumber;
			mtInfo.numThreads = min(maximumConnections,MAX_ASYNC_REQUESTS);

			//	Start the main thread which initiates the RPC registration and listening.
			if (hThread = CreateThread(NULL,0,StartRPCThread,&mtInfo,0,&dwThreadId)) {
				HANDLE hand[] = {hThread,mtInfo.hEvent};

				//	Wait for the thread to start the RPC server - sets the status to reflect failure or success starting the RPC server
				if (WaitForMultipleObjects(_countof(hand),hand,false,INFINITE) == (WAIT_OBJECT_0 + 1)) { // success...
					hr = S_OK;
					//	Fires the reconnect call to all UDP ports still stored in the registry if we
					//	successfully started the RPC server.
					fireReconnects();
				}

				// No longer need handle to thread...
				CloseHandle(hThread);
			}

			// No longer need handle to event...
			CloseHandle(mtInfo.hEvent);
		}
	}

	return (hr);
}

//===============================================================================================================================
// Function name	: CWaveConnectServer::Unregister
// Description	    : 
//
//	Unregister performs unregistration of the Tester Service Provider. With the current Inprocess server, this is fairly
//	unneccesary. When an unregister is called, the process will be terminating anyway, for the most part. This should stop
//	the currently registered RPC program number from running on the machine.
//
// Return type		: HRESULT __stdcall 
// Argument         : IWaveConnectTester* tester
HRESULT __stdcall CWaveConnectServer::Unregister(IWaveConnectTester* tester)
{
	HRESULT hr = E_FAIL;	// assume the worst

	if (tester == this->testerService) {
		this->testerService = NULL;
		//BOOL tryUnreg = svc_unregister( RPCProgramID, RPCVersion );
		//(void)pmap_unset(RPCProgramID, RPCVersion);
		svc_exit();
		hr = S_OK;
	}

	return (hr);
}

//================================================================================================================================
// Function name	: CWaveConnectServer::FireChangeNotification
// Description	    : 
// Return type		: HRESULT __stdcall 
HRESULT __stdcall CWaveConnectServer::FireChangeNotification()
{
	//	Calls the function which actually fires the change notification.
	return (fireChangeNotification());
}

//===============================================================================================================================
// Function name	: GetReceiveBufferSize
// Description	    : 
// Return type		: HRESULT __stdcall 
// Argument         : int* bufferSize
HRESULT __stdcall CWaveConnectServer::GetReceiveBufferSize(int* bufferSize)
{
	HRESULT hr = E_FAIL;	// assume the worst

	// User must have passed in a buffer...
	if (bufferSize) {
		HKEY hKey;

		// There must be a key for Distinct, or else it's not correctly installed...
		if (RegOpenKeyEx(HKEY_LOCAL_MACHINE,DISTINCT_KEY,0,KEY_READ,&hKey) == ERROR_SUCCESS) {
			DWORD dwSize;
			DWORD dwLen;

			// See if there is an override on the default RPC buffer size...
			if (
				dwLen = sizeof(dwSize),
				(
					RegQueryValueEx(hKey,DISTINCT_BUFSIZE_VALUE,NULL,NULL,(LPBYTE) &dwSize,&dwLen) !=
					ERROR_SUCCESS
				)
			) {
				dwSize = DISTINCT_BUFSIZE_DEFAULT;
			}

			// Set the caller's value for buffer size...
			*bufferSize = dwSize;

			// Done with the registry...
			RegCloseKey(hKey);

			// This method succeeded...
			hr = S_OK;
		}
	}

	return (hr);
}

//===============================================================================================================================
// Function name	: SetReceiveBufferSize
// Description	    : 
// Return type		: HRESULT __stdcall 
// Argument         : int bufferSize
HRESULT __stdcall CWaveConnectServer::SetReceiveBufferSize(int bufferSize)
{
	HRESULT hr = E_FAIL;	// assume the worst
	HKEY hKey;

	// There must be a key for Distinct, or else it's not correctly installed...
	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE,DISTINCT_KEY,0,KEY_WRITE,&hKey) == ERROR_SUCCESS) {
		DWORD dwSize;

		// Attempt to write the value from the caller...
		if (
			dwSize = bufferSize,
			RegSetValueEx(
				hKey,DISTINCT_BUFSIZE_VALUE,0,REG_DWORD,(const BYTE*) &dwSize,sizeof(dwSize)
			) == ERROR_SUCCESS
		) { // this method succeeded...
			hr = S_OK;
		}

		RegCloseKey(hKey);
	}

	return (hr);
}

//================================================================================================================================
// Function name	: CWaveConnectServer::CWaveConnectServer
// Description	    : 
//
//	Constructor for the WaveConnectServer. Makes a new event logger and fires a reconnect call to all ports in the registry.
//	
// Return type		: 
CWaveConnectServer::CWaveConnectServer()
{
	svr = this;		//	Make the com object accessible from the RPC callback functions.

	rpcServer = NULL;

	maximumConnections = 1;
	eventLogLevel = 4;
	
	//	Create an event logger object 
	log = new EventLogger(WaveConnectServerEventLogHandle);
	log->writeErrorLevel(-1,NULL,NULL,NULL);
	log->readErrorLevel(NULL,NULL,NULL);
	this->LogEvent(WC_CREATED,NULL,NULL,NULL);

	//	initializes the critical section
	InitializeCriticalSection(getCriticalSection());

	// Setup other static variables here...
	memset(&lockedClient,0,sizeof(lockedClient));
}

//================================================================================================================================
// Function name	: CWaveConnectServer::~CWaveConnectServer
// Description	    : 
// Return type		: 
CWaveConnectServer::~CWaveConnectServer()
{
	svr = NULL;		//	Remove any reference of the com object from the callback functions.

	//	Logs that we are destructing the COM server and deletes the event logger.
	if (log) {
		log->logEvent(EMPTY_MESSAGE,_T("The WaveConnectServer has shut down."),NULL,NULL);
		delete log;
	}

	//	Removes the critical section from memory
	DeleteCriticalSection(getCriticalSection());
}
