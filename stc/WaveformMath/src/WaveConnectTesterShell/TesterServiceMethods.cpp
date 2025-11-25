//===============================================================================================================================
//	TesterServiceMethods.cpp
//
//	The following methods are what are actually used in the Wave Connect system to perform operations on a tester.
//	These are called from the clientRequest() function with appropriate data which mirrors the RPC counterpart, but is
//	going throught the COM interface.
//===============================================================================================================================

//------------------------------------------------------
#include "TesterServiceMethods.h"
#include "WaveConnectTester.h"


//	Dynamic array to handle waveform paths, every time one is read or written, add it to the list.
static char** waveformPaths = NULL;
static int maxWaveformPaths = 0;
static int numWaveformPaths = 0;
static int addWaveformPath(const char* newPath);


//================================================================================================================================
// Function name	: setBasePath
// Description	    : 
// Return type		: void 
// Argument         : char* base

//	base path for resources - should be set by the TSP with setBasePath()
static char basePath[MAX_PATH] = { 0 };

static void setBasePath(char* base) {
	strcpy(basePath,base);
}

//===============================================================================================================================
// Function name	: openConnection
// Description	    : Called when a Client connects to the tester service provider.
// Return type		: HRESULT 
// Argument         : Co_OPEN_MSG* OpenMessage
HRESULT openConnection(Co_OPEN_MSG* OpenMessage, int* status)
{
	_RPT0(_CRT_WARN,"openConnection\n");
	
	//	Set our base path to the current working directory.
	char base[MAX_PATH];
	GetCurrentDirectory(_countof(base),base);
	setBasePath(base);

	//	Return success.
	return (*status = 0, S_OK);
}

//===============================================================================================================================
// Function name	: closeConnection
// Description	    : Called when a client closes a connection to the tester service provider.
// Return type		: HRESULT 
HRESULT closeConnection(int* status)
{
	_RPT0(_CRT_WARN,"closeConnection\n");

	//	Return success.
	return (*status = 0, S_OK);
}

//===============================================================================================================================
// Function name	: lockTester
// Description	    : Called when a client requests a lock to the tester service provider - once a lock is established, other
//						requests are not honored. This is handled within the COM server.
// Return type		: HRESULT 
HRESULT lockTester(int* status)
{
	_RPT0(_CRT_WARN,"lockTester\n");

	//	Return success.
	return (*status = 0, S_OK);
}

//===============================================================================================================================
// Function name	: unlockTester
// Description	    : Called to release the lock from a specific client. This is all handled within the COM server.
// Return type		: HRESULT 
HRESULT unlockTester(int* status)
{
	_RPT0(_CRT_WARN,"unlockTester\n");

	//	Return success.
	return (*status = 0, S_OK);
}

//===============================================================================================================================
// Function name	: readWaveform
// Description	    : 
// Return type		: HRESULT 
// Argument         :  Co_READ_MSG* ReadMessage
// Argument         : Co_read_result** ReadResult

HRESULT readWaveform(Co_READ_MSG* ReadMessage, Co_read_result* ReadResult, void** ppv)
{
	_RPT0(_CRT_WARN,"readWaveform\n");

	//	Add something to send in our changes message
	addWaveformPath((const char*) ReadMessage->path_name);

	// Read in specified waveform file...
	WAVEFORM* wf = NULL;
	mk_list* ml = NULL;

	char path[MAX_PATH];
	sprintf(path,"%s%s",basePath,ReadMessage->path_name);

	if (file_to_wf(path,&wf,&ml) <= WARN) {
		Co_COMBINED_READ_MSG* combined;
		
		combined = &ReadResult->read_result_u.combined;
		combined->marker.root = NULL;
		combined->marker.typeRoot = NULL;

		PRESULTLIST prl;
		if (prl = new RESULTLIST[3]) {

			memset(prl,0,(sizeof(RESULTLIST) * 3));

			prl[0].type = rlWaveform;
			prl[0].list = wf;

			// Marker list returned?
			if (ml) { // yes...
				if (!ml->root) {
					Mk_deleteList(ml);
					ml = NULL;
				}
				else {
					prl[1].type = rlMarkerList;
					prl[1].list = ml;
					markerToCOM(&combined->marker,ml); // to COM format
				}
			}

			//	Convert waveform to the COM format...
			waveformToCOM(&combined->waveform,wf);

			// Return -> dsp objects to be reclaimed later...
			*ppv = (void*) prl;

			return (ReadResult->errnum = 0, S_OK);
		}
	}

	// On error, reclaim any allocations...
	free_wf(wf);
	Mk_deleteList(ml);

	return (ReadResult->errnum = 1, ERROR);
}

//===============================================================================================================================
// Function name	: writeWaveform
// Description	    : 
// Return type		: HRESULT 
// Argument         : Co_WRITE_MSG* WriteMessage
HRESULT writeWaveform(Co_WRITE_MSG* WriteMessage, int* status)
{
	_RPT0(_CRT_WARN,"writeWaveform\n");

	// Add something to send in our changes message...
	addWaveformPath((const char*) WriteMessage->path_name);

	// Convert the waveform object from a COM-RPC waveform to a DSP waveform.
	WAVEFORM* wf;
	if (wf = new WAVEFORM) {

		waveformFromCOM(&WriteMessage->waveform,wf);

		// DSP function to write waveform to a file...
		{
			char path[MAX_PATH];
			strcpy(path,basePath);
			strcat(path,(const char*) WriteMessage->path_name);
			*status = wf_to_file(wf,path,NULL);
		}

		delete wf;
	}
	else {
		*status = FATAL;
	}

	// Return success.
	return (S_OK);
}

//===============================================================================================================================
// Function name	: readResources
// Description	    : This lists the directory which was specified by the awt.
// Return type		: HRESULT 
// Argument         :  Co_READ_MSG* ReadMessage
// Argument         : Co_resource_result** ResourceResult
HRESULT readResources(Co_READ_MSG* ReadMessage, Co_resource_result* ResourceResult)
{
	// Create our base directory search string from the current working directory,
	// the given subpath, and the wildcard *...
	char baseDir[MAX_PATH];
	strcpy(baseDir,basePath);
	strcat(baseDir,(const char*) ReadMessage->path_name);
	strcat(baseDir,"*");

	// Count directory and file entries in resource path...
	int nResources = 0;
	{
		WIN32_FIND_DATA fd;
		HANDLE hf;

		if ((hf = FindFirstFile(baseDir,&fd)) != INVALID_HANDLE_VALUE) {
			do {
				if (strcmp(fd.cFileName,".") && strcmp(fd.cFileName,"..")) { // valid resource...
					nResources++;
				}
			} while (FindNextFile(hf,&fd));
		}
	}

	//
	// Now format data for return...
	//

	int nResourcesReturned = 0;
	Co_RESOURCE* pResourceList = NULL;

	// If any resources found...
	if (nResources) {
		WIN32_FIND_DATA fd;
		HANDLE hf;

		// Allocate space to contain the maximum # of returned results...
		if (pResourceList = new Co_RESOURCE[nResources]) {

			// Populate output results with resource info...
			if ((hf = FindFirstFile(baseDir,&fd)) != INVALID_HANDLE_VALUE) {
				BOOL bNextFile;
				
				for (bNextFile = TRUE; bNextFile && (nResourcesReturned < nResources); bNextFile = FindNextFile(hf,&fd)) {

					if (strcmp(fd.cFileName,".") && strcmp(fd.cFileName,"..")) { // not . or .. directory...

						// If we have a directory, we need to specify it as a Co_RES_RESOURCE and append a "/" (?)...
						if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
							if (!(pResourceList[nResourcesReturned].name = new unsigned char[strlen(fd.cFileName) + 2])) {
								continue;
							}
							pResourceList[nResourcesReturned].type = Co_RES_RESOURCE;	//directory
							strcpy((char*) pResourceList[nResourcesReturned].name,fd.cFileName);
							strcat((char*) pResourceList[nResourcesReturned].name,"/");
						}
						else { // Otherwise it's a file...
							if (!(pResourceList[nResourcesReturned].name = new unsigned char[strlen(fd.cFileName) + 1])) {
								continue;
							}
							pResourceList[nResourcesReturned].type = Co_RES_WAVEFORM;	//file
							strcpy((char*) pResourceList[nResourcesReturned].name,fd.cFileName);
						}

						// Move on to next entry...
						nResourcesReturned++;
					}
				}
			}
		}
	}

	// Return back # resources returned, -> to those resources...
	ResourceResult->Co_resource_result_u.Co_resource_list.resource_list_len = nResourcesReturned;
	ResourceResult->Co_resource_result_u.Co_resource_list.resource_list_val = pResourceList;

	_RPT2(_CRT_WARN,"readResources(%s) - %d returned\n",baseDir,nResourcesReturned);

	return (ResourceResult->errnum = 0, S_OK);
}

//===============================================================================================================================
// Function name	: readChanges
// Description	    : 
// Return type		: HRESULT 
// Argument         : Co_changes_result** ChangesResult
HRESULT readChanges(Co_changes_result* ChangesResult)
{
	_RPT0(_CRT_WARN,"readChanges");

	// If paths on our changed list...
	if (numWaveformPaths > 0) {
		int i;
		Co_CHANGE_MSG** pChanges;

		ChangesResult->errnum = 0;

		// For each path, create an output waveform change result...
		for (
			i = 0, pChanges = &ChangesResult->Co_changes_result_u.changes;
			(
				*pChanges = NULL,
				i < numWaveformPaths
			);
			i++
		) {
			if (*pChanges = new Co_CHANGE_MSG) {

				if ((*pChanges)->waveform_path = new unsigned char[strlen(waveformPaths[i]) + 1]) {
					(*pChanges)->type = Co_WAVEFORM_CHANGE;
					strcpy((char*) (*pChanges)->waveform_path,waveformPaths[i]);
					pChanges = &(*pChanges)->next;
					continue;
				}

				delete *pChanges;
			}
		}

		return (S_OK);
	}

	// No changes...
	ChangesResult->errnum = Co_CB_UNKNOWN;
	ChangesResult->Co_changes_result_u.changes = NULL;

	return (ERROR);
}

//===============================================================================================================================
// Function name	: invokeScope
// Description	    : 
// Return type		: HRESULT 
// Argument         : Co_int_res** IntResult
HRESULT invokeScope(Co_int_res* IntResult)
{
	_RPT0(_CRT_WARN,"invokeScope");

	IntResult->errnum = 0;
	IntResult->Co_int_res_u.value = 0;

	return (S_OK);
}

//===============================================================================================================================
// Function name	: scopeDisplay
// Description	    : 
// Return type		: HRESULT 
// Argument         :  Co_scope_msg* ScopeMessage
// Argument         : Co_void_res** VoidResult
HRESULT scopeDisplay(Co_scope_msg* ScopeMessage, Co_void_res* VoidResult)
{
	_RPT0(_CRT_WARN,"scopeDisplay");

	ScopeMessage->autoOn = ScopeMessage->autoOn;

	VoidResult->errnum = 0;
	VoidResult->Co_void_res_u.unused = 0;

	return (S_OK);
}

//===============================================================================================================================
// Function name	: scopeRead
// Description	    : 
// Return type		: HRESULT 
// Argument         : Co_scope_result** ScopeResult
HRESULT scopeRead(Co_scope_result* ScopeResult)
{
	_RPT0(_CRT_WARN,"scopeRead\n");

	ScopeResult->errnum = 0;
	ScopeResult->Co_scope_result_u.changes = new Co_scope_msg;
	Co_scope_msg* changes = ScopeResult->Co_scope_result_u.changes;

	changes->name = new unsigned char[20];
	strcpy((char*)changes->name,"Super Change");

	changes->pins = new unsigned char[20];
	strcpy((char*) ScopeResult->Co_scope_result_u.changes->pins,"Pin Changes");

	changes->autoOn = 0;
	changes->pts = 0;
	changes->cycles = 0;
	changes->link = 0;
	changes->ref = 0;
	changes->flags = 0;

	changes->val = 0;
	changes->start = 0;
	changes->stop = 0;
	changes->samp = 0;
	changes->vmin = 0;
	changes->vmax = 1;
	changes->vreso = 0;

	return (S_OK);
}

//================================================================================================================================
// Function name	: getAddrRange
// Description	    : 
// Return type		: HRESULT 
// Argument         :  Co_addr_range_msg* AddressRangeMessage
// Argument         : Co_addr_res* AddressResult
HRESULT getAddrRange(Co_addr_range_msg* AddressRangeMessage, Co_addr_res* AddressResult)
{
	_RPT0(_CRT_WARN,"getAddrRange\n");

	AddressResult->errnum = 0;

	AddressResult->Co_addr_res_u.res.name = new unsigned char[ MAX_PATH ];
	strcpy((char*) AddressResult->Co_addr_res_u.res.name,(const char*) AddressRangeMessage->name);
	AddressResult->Co_addr_res_u.res.start_addr = 0;
	AddressResult->Co_addr_res_u.res.stop_addr = 1;
	AddressResult->Co_addr_res_u.res.table_idx = 0;

	return (S_OK);
}

//================================================================================================================================
// Function name	: getPinlist
// Description	    : 
// Return type		: HRESULT 
// Argument         :  Co_pinlist_msg* PinlistMessage
// Argument         : Co_pinlist_res* PinlistResult
HRESULT getPinlist(Co_pinlist_msg* PinlistMessage, Co_pinlist_res* PinlistResult)
{
	_RPT0(_CRT_WARN,"getPinlist\n");

	if (PinlistMessage->table_idx < 10) {

		PinlistResult->errnum = 0;
		PinlistResult->Co_pinlist_res_u.res.table_idx = PinlistMessage->table_idx;
		PinlistResult->Co_pinlist_res_u.res.name = PinlistMessage->name; //new unsigned char[ nameLength ];

		//strcpy( (char*)PinlistResult->Co_pinlist_res_u.res.name, name );
		//PRESULTLIST prl = new RESULTLIST[2];
		//memset(prl,0,(sizeof(RESULTLIST) * 2));
		//prl[0].type = typeOpNew;
		//prl[0].list = PinlistResult->Co_pinlist_res_u.res.name;
	}
	else {
		PinlistResult->errnum = 1;
	}

	return (S_OK);
}

//================================================================================================================================
// Function name	: clientConnected
// Description	    : 
// Return type		: HRESULT 
// Argument         :  Co_connected_msg* ConnectedMessage
// Argument         : Co_int_res* IntResult
HRESULT clientConnected(Co_connected_msg* ConnectedMessage, Co_int_res* IntResult)
{
	_RPT2(_CRT_WARN,"clientConnected(%s,0x%08x\n",ConnectedMessage->host_name,ConnectedMessage->pid);

	IntResult->errnum = 0;
	IntResult->Co_int_res_u.value = 0;

	return (S_OK);
}

//================================================================================================================================
//	Convenience methods for translating to and from the COM data representation types
//================================================================================================================================
// Function name	: waveformToCOM
// Description	    : 
// Return type		: bool 
// Argument         :  Co_WAVEFORM_MSG* waveform
// Argument         : WAVEFORM* wf
bool waveformToCOM(Co_WAVEFORM_MSG* waveform, WAVEFORM* wf)
{
	if (waveform && wf) {

		waveform->asize = wf->w_asize;

		switch (wf->w_type) {

			case RRECT: {
				waveform->dptr.dptr_len = wf->w_asize;
				waveform->dptr.dptr_val = (double*) wf->w_aptr;
				waveform->lptr.lptr_len = 0;
				waveform->lptr.lptr_val = NULL;
				break;
			}

			case CRECT: {
				waveform->dptr.dptr_len = 0;
				waveform->dptr.dptr_val = NULL;
				waveform->lptr.lptr_len = wf->w_asize;
				waveform->lptr.lptr_val = (int*) wf->w_aptr;
				break;
			}

			default: {
				waveform->dptr.dptr_len = 0;
				waveform->dptr.dptr_val = NULL;
				waveform->lptr.lptr_len = 0;
				waveform->lptr.lptr_val = NULL;
				break;
			}
		}

		waveform->flags = wf->w_flags;
		waveform->name = (unsigned char*) wf->w_name;
		waveform->phunits = (unsigned char*) wf->w_phunits;
		waveform->type = wf->w_type;
		waveform->xoffset = wf->w_xoffset;
		waveform->xscale = wf->w_xscale;
		waveform->xunits = (unsigned char*) wf->w_xunits;
		waveform->yunits = (unsigned char*) wf->w_yunits;

		return (true);
	}

	return (false);
}

//================================================================================================================================
// Function name	: waveformFromCOM
// Description	    : 
// Return type		: bool 
// Argument         :  Co_WAVEFORM_MSG* waveform
// Argument         : WAVEFORM* wf
bool waveformFromCOM(Co_WAVEFORM_MSG* waveform, WAVEFORM* wf)
{
	if (waveform && wf) {

		wf->w_asize = waveform->asize;

		switch (waveform->type) {

			case 0: { // RREAL...
				wf->w_asize = waveform->dptr.dptr_len;
				wf->w_aptr = (void*) waveform->dptr.dptr_val;
				break;
			}

			case 1: { // CREAL...
				wf->w_asize = waveform->dptr.dptr_len;
				wf->w_aptr = (void*) waveform->dptr.dptr_val;
				break;
			}

			default: {
				wf->w_asize = 0;
				wf->w_aptr = NULL;
				break;
			}
		}

		wf->w_flags = waveform->flags;
		wf->w_name = (char*) waveform->name;
		wf->w_phunits = (char*) waveform->phunits;
		wf->w_type = waveform->type;
		wf->w_xoffset = waveform->xoffset;
		wf->w_xscale = waveform->xscale;
		wf->w_xunits = (char*) waveform->xunits;
		wf->w_yunits = (char*) waveform->yunits;

		wf->w_prev = NULL;
		wf->w_subcnt = 0;

		return (true);
	}
	return (false);
}

//================================================================================================================================
// Function name	: markerToCOM
// Description	    : 
// Return type		: bool 
// Argument         :  Co_MARKER_MSG* marker
// Argument         : mk_list* ml
bool markerToCOM(Co_MARKER_MSG* marker, mk_list* ml)
{
	if (marker && ml) {

		marker->currSize = ml->currSize;
		marker->maxSize = ml->maxSize;
		marker->root = (Co_MK_NODE_MSG*) ml->root;

		if (marker->typeRoot = new Co_MK_TYPE_LIST_MSG) {

			if (ml->type) {
				marker->typeRoot->marker_type = (unsigned char*) *ml->type;
			}
			else {
				if (marker->typeRoot->marker_type = new unsigned char[2]) {
					marker->typeRoot->marker_type[0] = marker->typeRoot->marker_type[1] = '\0';
				}
				else {
					delete marker->typeRoot;
					return (false);
				}
			}

			marker->typeRoot->next = NULL;

			return (true);
		}

	}

	return (false);
}

//================================================================================================================================
// Function name	: markerFromCOM
// Description	    : 
// Return type		: bool 
// Argument         :  Co_MARKER_MSG* marker
// Argument         : mk_list* ml
bool markerFromCOM(Co_MARKER_MSG* marker, mk_list* ml)
{
	if (ml && marker) {

		ml->currSize = marker->currSize;
		ml->maxSize = marker->maxSize;
		ml->root = (mk_node*) marker->root;
		ml->curr = NULL;
		ml->type = NULL;

		return (true);
	}
	return (false);
}

//================================================================================================================================
// Function name	: addWaveformPath
// Description	    : Adds new waveform path to list of previous paths
// Return type		: void 
// Argument         : const char* newPath
static int addWaveformPath(const char* newPath)
{
	// Is this path already in the list?
	for (int i = 0; i < numWaveformPaths; i++ ) {
		if (!strcmp(newPath,waveformPaths[i])) {
			return (FALSE);
		}
	}

	// Allocate a new string to add to the paths array...
	char* psz;
	if (psz = _strdup(newPath)) {

		// Do we need to allocate a larger paths array?
		if (numWaveformPaths >= maxWaveformPaths) {
			
			// Allocate a new array...
			char** pPaths = new char*[maxWaveformPaths += 10];

			// Copy previous paths to new array...
			memcpy(pPaths,waveformPaths,(sizeof(char*) * numWaveformPaths));

			// Delete old array, assign new to global...
			delete [] waveformPaths;
			waveformPaths = pPaths;
		}

		// Finally, add the new path to the path list...
		waveformPaths[numWaveformPaths++] = psz;
	}

	return (psz != NULL);
}