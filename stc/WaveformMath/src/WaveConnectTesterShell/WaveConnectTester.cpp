//================================================================================================================================
//	WaveConnectTester.cpp
//================================================================================================================================

//------------------------------------------------------
#include "TesterServiceMethods.h"
#include "WaveConnectTester.h"
//------------------------------------------------------

//===============================================================================================================================
//	Methods from IUnknown, we must provide them, but we do not want to implement them.
HRESULT __stdcall WaveConnectTester::QueryInterface( REFIID riid, void** ppv ){ return E_NOTIMPL; }
ULONG __stdcall WaveConnectTester::AddRef(){ return E_NOTIMPL; }
ULONG __stdcall WaveConnectTester::Release(){ return E_NOTIMPL; }

//
// See description of result allocation below in clientRequest method...
//
typedef struct _TSPRESULT {
	int nSerial;
	int nAllocationType;
	void* pvAdditionalInfo;
	union {
		int n;
		Co_read_result readResult;
		Co_resource_result resourceResult;
		Co_changes_result changesResult;
		Co_int_res intResult;
		Co_void_res voidResult;
		Co_scope_result scopeResult;
		Co_addr_res addressRangeResult;
		Co_pinlist_res pinlistResult;
	} u;
} TSPRESULT, *PTSPRESULT;

#define	BASEOF(p,s,e)		(s) (((char*) p) - ((int) &(((s) 0)->e)))

//===============================================================================================================================
//	IWaveConnectTester methods - must use these for callbacks from the RPC layer
//===============================================================================================================================
// Function name	: WaveConnectTester::clientRequest
// Description	    : 
//
//	This function provides the interface to the COM server which gets called when the Client requests some service from
//	the tester service provider. This function parses the REQUEST and determines what operation is to be performed.
//	It then 
//
// Return type		: HRESULT __stdcall 
// Argument         : struct REQUEST* req
// Argument         : RESULT* pResult
HRESULT __stdcall WaveConnectTester::clientRequest(struct REQUEST* req, RESULT* pResult)
{
	HRESULT hr = ERROR;			// assume the worst...
	*pResult = NULL;			// ditto

	_RPT1(_CRT_WARN,"clientRequest: %d\n",(req) ? req->type : -1);

	// There must have been a request sent in...
	if (req) {

		// This is a little subtle but needs to be explained. The RESULT pointer passed in points at
		// a server-owned location in which to return a pointer to our allocated results. We allocated
		// the result memory because the server cannot be knowledgeable enough to know what has to be
		// allocated (where from and how). It is this allocated pointer that we return that is then
		// passed back to us (in freeResult) for deallocation when the result memory is no longer needed
		// by the server (ie: the RPC subsystem). In order to be able to intelligently (and correctly)
		// deallocate this memory we need to know what type of allocation it was to begin with. There are
		// many ways of potentially doing this:
		//
		//		1. Maintain a table of allocated pointers and correlated allocation types.
		//		2. Allocate a block of memory in which the first few locations have stored
		//		   information about the type of allocation, returning a -> to the real results
		//		   location within the block.
		//		3 ...
		//
		// For this sample provider, we will just utilize method 2 above.
		//
		PTSPRESULT pTspResult = new TSPRESULT;
		pTspResult->nSerial = req->nSerial;
		pTspResult->pvAdditionalInfo = NULL;

		// Depending on request type...
		switch (req->type) {

			case Co_OPEN_CONNECTION: {
				pTspResult->nAllocationType = Co_OPEN_CONNECTION;
				hr = openConnection(req->REQUEST_u.openMessage,&pTspResult->u.n);
				break;
			}

			case Co_CLOSE_CONNECTION: {
				pTspResult->nAllocationType = Co_CLOSE_CONNECTION;
				hr = closeConnection(&pTspResult->u.n);
				break;
			}

			case Co_LOCK_TESTER: {
				pTspResult->nAllocationType = Co_LOCK_TESTER;
				hr = lockTester(&pTspResult->u.n);
				break;
			}

			case Co_UNLOCK_TESTER: {
				pTspResult->nAllocationType = Co_UNLOCK_TESTER;
				hr = unlockTester(&pTspResult->u.n);
				break;
			}

			case Co_READ_WAVEFORM: {
				pTspResult->nAllocationType = Co_READ_WAVEFORM;
				hr = readWaveform(req->REQUEST_u.readWaveformMessage,&pTspResult->u.readResult,&pTspResult->pvAdditionalInfo);
				break;
			}

			case Co_WRITE_WAVEFORM: {
				pTspResult->nAllocationType = Co_WRITE_WAVEFORM;
				hr = writeWaveform(req->REQUEST_u.writeMessage,&pTspResult->u.n);
				break;
			}

			case Co_READ_RESOURCES: {
				pTspResult->nAllocationType = Co_READ_RESOURCES;
				hr = readResources(req->REQUEST_u.readResourcesMessage,&pTspResult->u.resourceResult);
				break;
			}

			case Co_READ_CHANGES: {
				pTspResult->nAllocationType = Co_READ_CHANGES;
				hr = readChanges(&pTspResult->u.changesResult);
				break;
			}

			case Co_INVOKE_SCOPE: {
				pTspResult->nAllocationType = Co_INVOKE_SCOPE;
				hr = invokeScope(&pTspResult->u.intResult);
				break;
			}

			case Co_SCOPE_DISPLAY: {
				pTspResult->nAllocationType = Co_SCOPE_DISPLAY;
				hr = scopeDisplay(req->REQUEST_u.scopeMessage,&pTspResult->u.voidResult);
				break;
			}

			case Co_SCOPE_READ: {
				pTspResult->nAllocationType = Co_SCOPE_READ;
				hr = scopeRead(&pTspResult->u.scopeResult);
				break;
			}

			case Co_GET_ADDR_RANGE: {
				pTspResult->nAllocationType = Co_SCOPE_READ;
				hr = getAddrRange(req->REQUEST_u.addressRangeMessage,&pTspResult->u.addressRangeResult);
				break;
			}

			case Co_GET_PINLIST: {
				pTspResult->nAllocationType = Co_GET_PINLIST;
				hr = getPinlist(req->REQUEST_u.pinlistMsg,&pTspResult->u.pinlistResult);
				break;
			}

			case Co_CLIENT_CONNECTED: {
				pTspResult->nAllocationType = Co_CLIENT_CONNECTED;
				hr = clientConnected(req->REQUEST_u.connectedMsg,&pTspResult->u.intResult);
				break;
			}
		}

		// Return result if succeeded, else clean up allocation if failed...
		if (FAILED(hr)) {
			delete pTspResult;
		}
		else {
			*pResult = (int*) &pTspResult->u;
		}

	}

	return (hr);
}

//===============================================================================================================================
// Function name	: WaveConnectTester::freeResult
// Description	    : 
//
//	This is called by the COM server to signify that the RPC layer has finished transferring any data which has been 
//	allocated by the tester service provider. This is up to the implementor to determine what data has been allocated
//	during the last service request and delete it accordingly. A very basic implementation has been provided where, based
//	on the type of the last request, different chunks of memory are freed.
//
// Return type		: HRESULT
HRESULT __stdcall WaveConnectTester::freeResult(RESULT result)
{
	// As per discussion in clientRequest above, we have the pointer to the results
	// portion of data block allocated in clientRequest. In other words, the argument
	// passed into us here, result, is a void pointer pointing at:
	//
	//			struct _TSPRESULT {
	//				int nSerial;
	//				int nAllocationType;
	//				void* pvAdditionalInfo;
	//				union {
	//	------->		int n;
	//					Co_read_result readResult;
	//					Co_resource_result resourceResult;
	//					Co_changes_result changesResult;
	//					Co_int_res intResult;
	//					Co_void_res voidResult;
	//					Co_scope_result scopeResult;
	//					Co_addr_res addressRangeResult;
	//					Co_pinlist_res pinlistResult;
	//				} u;
	//			} TSPRESULT, *TSPRESULT;
	//
	// To get the pointer to the head of the TSPRESULT structure, back off the requisite
	// number of bytes.
	PTSPRESULT pTspResult = BASEOF(result,PTSPRESULT,u.n);

	switch (pTspResult->nAllocationType) {

		case Co_GET_ADDR_RANGE:
		case Co_GET_PINLIST:
		case Co_INVOKE_SCOPE:
		case Co_CLIENT_CONNECTED:
		case Co_SCOPE_DISPLAY:
		case Co_WRITE_WAVEFORM:
		case Co_UNLOCK_TESTER:
		case Co_LOCK_TESTER:
		case Co_CLOSE_CONNECTION:
		case Co_OPEN_CONNECTION: {
			break;
		}

		case Co_READ_WAVEFORM: {
			PRESULTLIST prl;

			for (
				prl = (PRESULTLIST) pTspResult->pvAdditionalInfo;
				prl && (prl->type != rlNone);
				prl++
			) {
				switch (prl->type) {
					case rlWaveform: {
						free_wf((WAVEFORM*) prl->list);
						break;
					}
					case rlMarkerList: {
						//Mk_deleteData( (mk_list*)results.list[i], "Something" );
						break;
					}
				}	
			}
			delete [] ((PRESULTLIST) pTspResult->pvAdditionalInfo);

			break;
		}

		case Co_READ_RESOURCES: {
			if (pTspResult->u.resourceResult.errnum == 0) {
				for (unsigned i = 0; i < pTspResult->u.resourceResult.Co_resource_result_u.Co_resource_list.resource_list_len; i++) {
					//	if we have a valid resource, delete its string, then delete it
					if (pTspResult->u.resourceResult.Co_resource_result_u.Co_resource_list.resource_list_val) {
						if (pTspResult->u.resourceResult.Co_resource_result_u.Co_resource_list.resource_list_val[i].name)
							delete [] pTspResult->u.resourceResult.Co_resource_result_u.Co_resource_list.resource_list_val[i].name;
					}
				}
				if (
					(pTspResult->u.resourceResult.Co_resource_result_u.Co_resource_list.resource_list_len > 0) && 
					pTspResult->u.resourceResult.Co_resource_result_u.Co_resource_list.resource_list_val
				) {
					delete [] pTspResult->u.resourceResult.Co_resource_result_u.Co_resource_list.resource_list_val;
				}
			}

			break;
		}

		case Co_READ_CHANGES: {
			deleteChangeMsg(pTspResult->u.changesResult.Co_changes_result_u.changes);
			break;
		}

		case Co_SCOPE_READ: {
			if (
				(pTspResult->u.scopeResult.errnum == 0) &&
				pTspResult->u.scopeResult.Co_scope_result_u.changes
			) {
				if (pTspResult->u.scopeResult.Co_scope_result_u.changes->name) {
					delete [] pTspResult->u.scopeResult.Co_scope_result_u.changes->name;
				}
				if (pTspResult->u.scopeResult.Co_scope_result_u.changes->pins) {
					delete[] pTspResult->u.scopeResult.Co_scope_result_u.changes->pins;
				}

				delete pTspResult->u.scopeResult.Co_scope_result_u.changes;
			}

			break;
		}

		default: {
			//	Return an error - invalid request type.
			return (ERROR);
		}
	}

	delete pTspResult;
	
	return (S_OK);
}

//================================================================================================================================
// Function name	: WaveConnectTester::deleteMarker
// Description	    : 
//
//	This function recursively deletes all the memory allocated to the marker nodes which are 
//	returned when we return a read_result.
//
// Return type		: void 
// Argument         : Co_MARKER_MSG* marker

void WaveConnectTester::deleteMarkerNode(Co_MK_NODE_MSG* markerNode)
{
	if (markerNode) {

		//	If we have more marker node messages, delete them first (do not worry about prev, because we should be starting from
		//	the beginning - prev is an int* anyway).
		if (markerNode->next) {
			deleteMarkerNode(markerNode->next);
		}

		//	If we have a linked list of marker data nodes, we need to delete them as well.
		if (markerNode->data) {
			deleteMarkerDataNode(markerNode->data);
		}

		if (markerNode->label) {
			delete [] markerNode->label;
		}

		delete markerNode;
	}
}

//================================================================================================================================
// Function name	: WaveConnectTester::deleteMarkerDataNode
// Description	    : Deletes the Co_MK_DATA_NODE_MSGs... part of the Co_MK_NODE_MSGs
// Return type		: void 
// Argument         : Co_MK_DATA_NODE_MSG* markerDataNode

void WaveConnectTester::deleteMarkerDataNode(Co_MK_DATA_NODE_MSG* markerDataNode)
{
	if (markerDataNode) {

		// If we have more data nodes in the list, we want to parse through them until we hit one that is NULL
		if (markerDataNode->next) {
			deleteMarkerDataNode(markerDataNode->next);
		}

		if (
			(markerDataNode->data.type == Co_MK_TEXT_DATA) &&
			markerDataNode->data.Co_MK_DATA_MSG_u.mk_text
		) {
			delete [] markerDataNode->data.Co_MK_DATA_MSG_u.mk_text;
		}

		if (markerDataNode->label) {
			delete [] markerDataNode->label;
		}

		delete markerDataNode;
	}
}

//================================================================================================================================
// Function name	: WaveConnectTester::deleteMarkerType
// Description	    : This deletes the Co_MK_TYPE_LIST_MSGs... part of the Co_MARKER_MSGs
// Return type		: void 
// Argument         : Co_MK_TYPE_LIST_MSG* markerType

void WaveConnectTester::deleteMarkerType(Co_MK_TYPE_LIST_MSG* markerType)
{
	while (markerType) {

		Co_MK_TYPE_LIST_MSG* pMkTypeThis = markerType;
		markerType = markerType->next;

		delete [] pMkTypeThis->marker_type;
		delete pMkTypeThis;
	}
}

void WaveConnectTester::deleteChangeMsg(Co_CHANGE_MSG* changeMsg)
{
	while (changeMsg) {

		Co_CHANGE_MSG* pChangeMsgThis = changeMsg;
		changeMsg = changeMsg->next;

		delete [] pChangeMsgThis->waveform_path;
		delete changeMsg;
	}
}

//===============================================================================================================================
// Function name	: WaveConnectTester::cancelLastRequest
// Description	    : 
//
//	This is called when the COM server gets a cancel request from the client. This method will be called ASYNCHRONOUSLY! It
//	is up to the implementor to decide the best way to handle a cancel request. This method will only be called when the 
//	service provider is actually handling a request from a client. (I.E. it is currently reading from a tester)
//	
// Return type		: HRESULT
HRESULT __stdcall WaveConnectTester::cancelRequest(int nSerial)
{
	_RPT1(_CRT_WARN,"cancelRequest(%d)\n",nSerial);
	return (S_OK);
}

//===============================================================================================================================
// Function name	: WaveConnectTester::getServer
// Description	    : 
// Return type		: IWaveConnectServer* 
IWaveConnectServer* WaveConnectTester::getServer()
{
	return (server);
}

//===============================================================================================================================
// Function name	: WaveConnectTester::WaveConnectTester
// Description	    : 
// Return type		: 
WaveConnectTester::WaveConnectTester(IWaveConnectServer* srv) : server(srv)
{
}

//===============================================================================================================================
// Function name	: WaveConnectTester::~WaveConnectTester
// Description	    : 
// Return type		: 
WaveConnectTester::~WaveConnectTester()
{
}