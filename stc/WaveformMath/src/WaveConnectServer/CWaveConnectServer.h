//================================================================================================================================
// CWaveConnectServer.h : Declaration of the CWaveConnectServer
//================================================================================================================================

#ifndef __WAVECONNECTSERVER_H_
#define __WAVECONNECTSERVER_H_

#ifndef U_INT_DEFINED
#define U_INT_DEFINED
typedef unsigned int u_int;
#endif

#include "resource.h"       // main symbols
#include <stdlib.h>

#include <d32-rpc.h>
#ifdef __cplusplus 
extern "C" {
#endif
	#include "wave_con.h"
#ifdef __cplusplus
}
#endif

#include "WaveConnectServer.h"

#include "messages.h"		//	Message constants include file - only include once!
#include "EventLogger.h"	//	Class for writing to the Event Log

#include "AddedRpcVariables.h"

//	Global handle for the EventLog name
#define	WaveConnectServerEventLogHandle		"WaveConnectServer"

//	Stuff for dealing with Distinct's Buffer Size issue...
#define	DISTINCT_KEY				"SOFTWARE\\Distinct\\DLLS\\RPC32"
#define	DISTINCT_BUFSIZE_VALUE		"BufferSize"
#define	DISTINCT_BUFSIZE_DEFAULT	9216
#define	MAX_ASYNC_REQUESTS			1			// # concurrent RPC requests we can handle

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------
//	Functions which the RPC side uses to communicate with the COM object
void setRPCServer( HSERVER server );
void* getServer();
bool serviceIsTester();
void freeTesterMemory(void* pv);
void setRPCInfo( int WCProgramNum, int WCVersion );

//	NASTY hack to get a pointer to the COM object itself such that the RPC callback functions can talk to it.
//	For some reason, the functions in the wave_svc.c see this pointer as NULL after it has been initialized. The
//	workaround is for the CWaveConnectServer.cpp to have a function which returns this (prototyped in AddedRpcVariables.h):
//		void* getServer()
static void* svr = NULL;

#ifdef __cplusplus
}
#endif

//================================================================================================================================

class ATL_NO_VTABLE CWaveConnectServer : 
	public CComObjectRootEx<CComSingleThreadModel>,
	public CComCoClass<CWaveConnectServer, &CLSID_WaveConnectServer>,
	public IDispatchImpl<IWaveConnectServer, &IID_IWaveConnectServer, &LIBID_WAVECONNECTSERVERLib>
{
private:
	//	Class for logging to the EventLogger
	EventLogger* log;

	//	The instance of the interface for performing callbacks
	IWaveConnectTester* testerService;

	//	Whether the Tester Service Provder is actually a tester or not.
	bool tspIsTester;

	//	The RPC Program ID - this is specific for actual testers or emulators
	long RPCProgramID;

	//	The RPC version that the TesterService Provider suports.
	long RPCVersion;

	//	Maximum simultaneous connections that the TesterServiceProvider can support
	//	Unsupported in Version 3 RPC. Will only allow 1.
	int maximumConnections;

	//	Level that events are logged into the Windows EventViewer log
	//	between 4-0: 4 = all, 0 = none
	int eventLogLevel;

	//	The actual running RPC server, needed so we can get the inetaddr of the client who is currently requesting
	//	something
	HSERVER rpcServer;

public:
	CWaveConnectServer();
	~CWaveConnectServer();
	IWaveConnectTester* getTesterServiceProvider();

	void CWaveConnectServer::setRPCServer( HSERVER server );
	HSERVER CWaveConnectServer::getRPCServer();

	bool isTester();	
	void LogEvent( DWORD dwID, const _TCHAR* pszS1, const _TCHAR* pszS2, const _TCHAR* pszS3);
	void setProgAndVersion( int WCProgramNum, int WCVersion );

DECLARE_REGISTRY_RESOURCEID(IDR_WAVECONNECTSERVER)

DECLARE_PROTECT_FINAL_CONSTRUCT()

BEGIN_COM_MAP(CWaveConnectServer)
	COM_INTERFACE_ENTRY(IWaveConnectServer)
	COM_INTERFACE_ENTRY(IDispatch)
END_COM_MAP()

// IWaveConnectServer
public:
	HRESULT __stdcall Register( IWaveConnectTester* tester, int hasHardwareAccess, int sessionNumber, int maximumConnections );
	HRESULT __stdcall Unregister( IWaveConnectTester* tester );
	HRESULT __stdcall FireChangeNotification();
	HRESULT __stdcall GetReceiveBufferSize( int* bufferSize );
	HRESULT __stdcall SetReceiveBufferSize( int bufferSize );
};

#endif //__WAVECONNECTSERVER_H_
