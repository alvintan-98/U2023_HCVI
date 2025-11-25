//================================================================================================================================
//	Main.cpp
//================================================================================================================================

//------------------------------------------------------
#include "TesterServiceMethods.h"
#include "WaveConnectTester.h"
#include <conio.h>
//------------------------------------------------------

static char*
ComErrToStr(HRESULT hr)
{
	char* pszErr;

	if (!FormatMessage(
			(
				FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
				FORMAT_MESSAGE_IGNORE_INSERTS
			),NULL,hr,0,(LPTSTR) &pszErr,0,NULL
		)
	) {
		if (pszErr = (char*) LocalAlloc(LPTR,(sizeof(ERR_UNKNOWN) + 1))) {
			strcpy(pszErr,ERR_UNKNOWN);
		}
	}

	if (pszErr) {
		while (isspace(pszErr[strlen(pszErr) - 1])) {
			pszErr[strlen(pszErr) - 1] = '\0';
		}
	}

	return (pszErr);
}

static void
DisplayError(HRESULT hr, bool bDisplayTerminate)
{
	char* pszErr = ComErrToStr(hr);
	fprintf(stdout," failed with error: %s\n",((pszErr) ? pszErr : "unknown error"));
	if (pszErr) {
		LocalFree(pszErr);
	}

	fprintf(stdout,"Press any key to terminate the program...\n");
	_getch();
}


//===============================================================================================================================
// Function name	: main
// Description	    : 
//
//	This starts the process by getting a reference to the WaveConnectServer COM object and registering itself, thus starting
//	the RPC service and waiting for client requests.
//
// Return type		: void 
// Argument         :  int args
// Argument         : char** argv
void main(int args, char** argv)
{
	HRESULT hr;

	// Set report modes...
	_CrtSetReportMode(_CRT_WARN,(_CRTDBG_MODE_DEBUG | _CRTDBG_MODE_FILE));
	_CrtSetReportFile(_CRT_WARN,_CRTDBG_FILE_STDERR);
	_CrtSetReportMode(_CRT_ERROR,(_CRTDBG_MODE_DEBUG | _CRTDBG_MODE_FILE));
	_CrtSetReportFile(_CRT_ERROR,_CRTDBG_FILE_STDERR);
	_CrtSetReportMode(_CRT_ASSERT,(_CRTDBG_MODE_DEBUG | _CRTDBG_MODE_FILE));
	_CrtSetReportFile(_CRT_ERROR,_CRTDBG_FILE_STDERR);

#ifdef	_DEBUG
	// Set heap debugging
	_CrtSetDbgFlag(
		_CRTDBG_ALLOC_MEM_DF | _CRTDBG_CHECK_ALWAYS_DF | _CRTDBG_CHECK_CRT_DF | _CRTDBG_LEAK_CHECK_DF
	);
#endif

	//	Initialize the COM libraries
	if (SUCCEEDED(hr = CoInitialize(NULL))) {

		try {

			//	Get the CLSID from the ProgID (WaveConnectServer)
			IWaveConnectServer* server;
			{
				CLSID ClassID;

				if (FAILED(hr = CLSIDFromProgID(WCS_PROG_ID,&ClassID))) {
					fprintf(stdout,"CLSIDFromProgID");
					throw(hr);
				}

				//	Use the CLSID to create an instance of the WaveConnectServer
				if (FAILED(hr = ::CoCreateInstance(
						ClassID,NULL,CLSCTX_INPROC_SERVER,::IID_IUnknown,(void**) &server
					))
				) {
					fprintf(stdout,"CoCreateInstance");
					throw(hr);
				}
			}

			// Register the service provider with the WaveConnectTester, providing the callback methods for client requests
			WaveConnectTester* tester;
			if (!(tester = new WaveConnectTester(server))) {
				fprintf(stdout,"new WaveConnectTester:");
				throw(hr = E_OUTOFMEMORY);
			}
			if (FAILED(
					hr = server->Register(
						(IWaveConnectTester*) tester,	// Tester Service Provider reference
						0,								// no hardware access - we're an emulator
						1,								// emulator session 1
						1								// # concurrent requests we can handle
					)
				)
			) {
				fprintf(stdout,"IWaveConnectServer::Register");
				throw(hr);
			}

			fprintf(stdout,"Successfully started the RPC Server...\n");
			fprintf(stdout,"Press 'q' or 'x' to exit. Any other key will fire a change notification.\n");

			char ch;
			while (((ch = _getch()) != 'x') && (ch != 'q')) {
				server->FireChangeNotification();
			}

			server->Unregister(tester);
		}
		catch (HRESULT hr) {
			DisplayError(hr,true);
		}

		// Uninitialize the COM libraries at exit...
		CoUninitialize();
	}
	else {
		fprintf(stdout,"CoInitialize");
		DisplayError(hr,true);
	}
}