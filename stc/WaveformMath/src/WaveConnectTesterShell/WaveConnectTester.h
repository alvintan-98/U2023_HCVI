//================================================================================================================================
//	WaveConnectTester.h
//================================================================================================================================

#ifndef WAVECONNECTTESTER_H
#define WAVECONNECTTESTER_H

#include <crtdbg.h>

#include <windows.h>


#ifdef __cplusplus
extern "C" {
#endif
#include <tekspd.h>
#ifdef __cplusplus
}
#endif

#include "IWaveConnectTester.h"
#include "WaveConnectServer.h"

#ifndef	_countof
#define	_countof(arr)		(sizeof(arr) / sizeof((arr)[0]))
#endif // _countof

#define	ERR_UNKNOWN		"Unknown error"

#define	typeOpNew		1

#define	ALLOC_FAILURE	0
#define	ALLOC_SUCCESS	1

//	ProgID for looking up the CLSID
#define	WCS_PROG_ID		OLESTR("WaveConnectServer.WaveConnectServer")

//	The structure which holds a variable array of void*s which are the pointers to results to pass to the dsp to free
typedef enum _RLTYPE {
	rlNone = 0,
	rlWaveform,
	rlMarkerList,
	numRlTypes
} RLTYPE, *PRLTYPE;
typedef struct _RESULTLIST {
	RLTYPE type;
	void* list;
} RESULTLIST, *PRESULTLIST;

class WaveConnectTester : public IWaveConnectTester {
private:
	//	The reference to the server.
	IWaveConnectServer* server;
public:
	//	IUnknown methods - not to be implemented beyond empty functions
	HRESULT __stdcall QueryInterface( REFIID riid, void** ppv );
	ULONG __stdcall AddRef();
	ULONG __stdcall Release();

	//	IWaveConnectTester methods - must use these for callbacks from the RPC layer
	HRESULT __stdcall clientRequest(struct REQUEST* req, RESULT* pResult);
	HRESULT __stdcall freeResult(RESULT result);
	HRESULT __stdcall cancelRequest(int nSerial);

	//	Recursive delete methods for various list parts of our data structures
	void deleteMarkerNode( Co_MK_NODE_MSG* markerNode );
	void deleteMarkerDataNode( Co_MK_DATA_NODE_MSG* markerDataNode );
	void deleteMarkerType( Co_MK_TYPE_LIST_MSG* markerType );
	void deleteChangeMsg( Co_CHANGE_MSG* changeMsg );

	IWaveConnectServer* getServer();

	//	Constructor / destructor
	WaveConnectTester( IWaveConnectServer* srv );
	~WaveConnectTester();
};

#endif