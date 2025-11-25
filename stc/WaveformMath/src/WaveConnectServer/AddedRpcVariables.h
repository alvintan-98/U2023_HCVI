//===============================================================================================================================
//	AddedRpcVariables.h
//	Everything RPC needs for cancel requests and to free memory after transfer.
//===============================================================================================================================
#ifndef ADDEDRPCVARIABLES_H
#define ADDEDRPCVARIABLES_H

#include "wave_con.h"

#ifdef __cplusplus
extern "C" {
#endif

//================================================================================================================================
class CWaveConnectServer;

typedef struct {
	HANDLE hEvent;
	int sessionNumber;
	int numThreads;
	CWaveConnectServer* server;
} MainThreadInfo;

typedef struct {
	_TCHAR hostname[20];
	int tcpPort;
	int udpPort;
	sockaddr_in rpcPortInfo;
	SOCKET sock;
	void* server;
} ClientInfo;

#define CANCEL_REQUEST (BYTE)5

//------------------------------------------------------
//	Maximum length with current ip/port definition our registry values can be. (21 = xxx.xxx.xxx.xxx:xxxxx\n)
static const int maxValueLength = 32;

//	Success return
static int rpcSuccessMessage = 0;

//	These are used in the RPC routine to cancel and free memory
static long iteration = 0;
static long cancelIteration = 0;

//	This provides a lock when a cancel is received so it knows whether or not the
//	tester service provider is servicing the request or not.
static long testerRequestBeingServiced = 0;

//	These hold what RPC program number and version are being used.
static int WaveConnectProgramNum = WAVECONNECTPROG;
static int WaveConnectVersion = WAVECONNECTVERS;

//	This is our list of clients with references to their threads and sockets. We need the socket reference to close it, which
//	gracefully exits the thread
static ClientInfo* clients = NULL;
static int numClients = 0;
static int clientListSize = 0;
static const int clientListIncrement = 10;

//	The client that currently has a lock on the tester...
static sockaddr_in lockedClient;

//	The handle & ID to the thread which services the port listening
static HANDLE portListener = NULL;
static LPDWORD portListenerID = NULL;

//	Current client requesting services
static sockaddr_in currentClient;

//-------------------------------------------------------------------

//	Functions to set and get the current client requesting services
void setCurrentClient( sockaddr_in current );
sockaddr_in getCurrentClient();

// Functions to get/set current serial # per thread...
int getSerial(void);
void setSerial(int nSerial);

//	Functions dealing with synchronization of the socket set
CRITICAL_SECTION* getCriticalSection();
fd_set* getFdSet();

//	Thread calling functions
ULONG __stdcall StartRPCThread( void* inf );
ULONG __stdcall portListenerThread( void* fds );

//	Functions which deal with the client list which the TesterConnect functions use quite a bit
void addClient( ClientInfo client );
void removeClient( ClientInfo client );
void getClients( ClientInfo** clientList, int* listLength );
int getClientIndex( ClientInfo client );

//	Where we store things for the UDP reconnect port
int addReconnect( sockaddr_in recon );
int addCancelPort( ClientInfo client );
int removeReconnect( sockaddr_in recon );

void fireReconnects();
int fireChangeNotification();

//	Methods for maintaining a lock when requested from the client
int isLockedBy( sockaddr_in clientaddr );
bool lockTester( sockaddr_in clientaddr );
bool unlockTester( sockaddr_in clientaddr );

sockaddr_in valueToAddr( _TCHAR* addr );
void charTo_TCHAR( const char* oldString, _TCHAR* newString, int newStringLength );

//------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif //ADDEDRPCVARIABLES_H