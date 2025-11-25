// Signatone.cpp : Defines the initialization routines for the DLL.
//

#define _ENABLE_DIRECT_GPIB_SUPPORT_ // GIL: Must take this out later, just for onsite debug
#include <kph.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define SRQ_VALID   0x40


bool onSigData(void);
bool sigExecute(char *cmd);
bool sigStatus(char *cmd, char *expect);
bool sigQuery(char *cmd, char *reply, int replySize);

bool eow = false;

int sig_GetCurrentWafer(void);
char *sig_GetCurrentWaferID(char *buf);


static AFX_EXTENSION_MODULE Signatone_DLL = { NULL, NULL };

extern "C" int APIENTRY


DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("Signatone.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(Signatone_DLL, hInstance))
			return 0;

		// Insert this DLL into the resource chain
		// NOTE: If this Extension DLL is being implicitly linked to by
		//  an MFC Regular DLL (such as an ActiveX Control)
		//  instead of an MFC application, then you will want to
		//  remove this line from DllMain and put it in a separate
		//  function exported from this Extension DLL.  The Regular DLL
		//  that uses this Extension DLL should then explicitly call that
		//  function to initialize this Extension DLL.  Otherwise,
		//  the CDynLinkLibrary object will not be attached to the
		//  Regular DLL's resource chain, and serious problems will
		//  result.

		new CDynLinkLibrary(Signatone_DLL);

		kph_set_handle(hInstance);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("Signatone.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(Signatone_DLL);
	}
	return 1;   // ok
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool onSigData(void)
{
	unsigned int ibStatus = 0;
	int spollCnt = 0;
	unsigned char spoll;

	do {
//		ibStatus = ph_gpibWait(TIMO | END | RQS | CMPL);
		ibStatus = ph_gpibWait(TIMO | END | RQS);
		spoll = ph_directRSP();

		if (spollCnt < 10) spollCnt++;
		else return false;
	} while (!(spoll & 0x01));

	return true;
}

bool sigExecute(char *cmd)
{
	int ret = 0;
	char buf[128];

	buf[0] = '\0';

//    if (!phWrite(cmd)) return false;
    phWrite(cmd);

	if (!onSigData()) return false;

	if (!phRead(buf, sizeof(buf))) return false;

	if (_STRNICMP_("C", buf) == 0) return true;  // accepted and complete

	// else if (_STRNICMP_("#", reply) == 0)// something else


    return false;
}

bool sigStatus(char *cmd, char *expect)
{

	if (!cmd || !expect) return false;

	char buf[128];

	phWrite(cmd);

	if (!onSigData()) return false;

	if (!phRead(buf, sizeof(buf))) return false;

	if (_STRNICMP_(expect, buf) == 0) return true;

	return false;
}

bool sigQuery(char *cmd, char *reply, int replySize)
{

	if (!cmd || !reply) return false;

	phWrite(cmd);

	if (!onSigData()) return false;

	if (!phRead(reply, replySize)) return false;

	return true;
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

kph_return kph_initialize(void)
{
	ia_set_GetCurrentWafer_func(sig_GetCurrentWafer);
	ia_set_GetCurrentWaferID_func(sig_GetCurrentWaferID);

	ph_gpibTerm(NO_TERM);

	return 1;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

kph_return kph_start(void)
{
    char buf[2048], *p;

//	clearGPIB_buffer();


   	if (sigQuery("GETPVERSION", buf, 2048)) {
		p = strrchr(buf, ' ');
		if (p) *p = '\0'; // Get rid of date to reduce size of string.
		
		if (strlen(buf) > 31) buf[31] = '\0';
		ph_set_model(buf);
	}
	else return false;

   	if (sigQuery("GETMAP", buf, 2048)) {
		char toks[] = ",\n";

		p = strtok(buf, toks);

		if (p) { // shape
			p = strtok(NULL, toks);
		}

		if (p) { // MICRON
			p = strtok(NULL, toks);
		}

		if (p) { // WaferSize
			int wafSize;
			scanf("%d", &wafSize);
			switch (wafSize) {
			case 100:	ph_set_waferSize(WAFER_SIZE_4);
				break;
			case 110:	ph_set_waferSize(WAFER_SIZE_4_5);
				break;
			case 150:	ph_set_waferSize(WAFER_SIZE_5);
				break;
			case 160:	ph_set_waferSize(WAFER_SIZE_6);
				break;
			case 200:	ph_set_waferSize(WAFER_SIZE_8);
				break;
			case 210:	ph_set_waferSize(WAFER_SIZE_9);
				break;
			case 220:	ph_set_waferSize(WAFER_SIZE_10);
				break;
			case 230:	ph_set_waferSize(WAFER_SIZE_11);
				break;
			case 240:	ph_set_waferSize(WAFER_SIZE_12);
				break;
			}
			p = strtok(NULL, toks);
		}

		if (p) { // x-step
			p = strtok(NULL, toks);
		}

		if (p) { // y-step
			p = strtok(NULL, toks);
		}

		if (p) { // x-map-home
			p = strtok(NULL, toks);
		}

		if (p) { // y-map-home
			p = strtok(NULL, toks);
		}

		if (p) { // FLAT

			if      (_STRNICMP_(p, "BOTTOM") == 0) ph_set_waferFlat(FLAT_BOTTOM);
			else if (_STRNICMP_(p, "RIGHT") == 0)  ph_set_waferFlat(FLAT_RIGHT);
			else if (_STRNICMP_(p, "TOP") == 0)    ph_set_waferFlat(FLAT_TOP);
			else if (_STRNICMP_(p, "LEFT") == 0)  ph_set_waferFlat(FLAT_LEFT);

			p = strtok(NULL, toks);
		}
		if (p) { // x-scale-home
			p = strtok(NULL, toks);
		}

		if (p) { // y-scale-home
			p = strtok(NULL, toks);
		}

		if (p) { // wafer-center
			p = strtok(NULL, toks);
		}

		if (p) { // x-max-dies
			p = strtok(NULL, toks);
		}

		if (p) { // y-max-dies
			p = strtok(NULL, toks);
		}


	}
	else return false;

	int numDuts = 1; // Need to set this as it is a function parameter.
	ph_make_offset_table(numDuts); // Single site testing.
	ph_set_origin(ORIGIN_TOP_LEFT);


//	sigExecute("LOADWAFER"); // May not be needed, will find out tommorow.

    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


kph_DevEvent kph_DevReady(int numDuts, int *activeDuts)
{
    static char buf[2048], *p;
    static int  spoll;
	static DEV_EVENT ret = DEV_NOT_READY;
	static bool LoadNewWafer = false;

    buf[0] = '\0';

	if (!sigStatus("GETREADY", "YES")) return DEV_NOT_READY;

	if (eow) {
		LoadNewWafer = true;
		sigExecute("UNLOADWAFER");
#if 0
		return DEV_END_OF_WAFER;
#endif
		return DEV_END_OF_LOT;
	}
#if 0
	if (LoadNewWafer) {
		sigExecute("LOADWAFER");
		LoadNewWafer = false;
		return DEV_NOT_READY;
	}
#endif


	if (sigStatus("GETCHUCK", "UP")) {
		int x, y;

		if (!sigQuery("GETCR", buf, sizeof(buf))) return DEV_NOT_READY;
		sscanf(buf, "%d,%d", &x, &y);
		ph_set_xy(x,  y);

		activeDuts[0] = 1; 

		return DEV_READY;
	}
	else { 
		if (!sigExecute("CHUCK UP")) return DEV_NOT_READY;
	}


    return DEV_NOT_READY;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{
    static char binOut[2048];


    sprintf(binOut, "COLOR %d", (activeDuts[0] == 1 ? hardBin[0] : ph_ErrorBin()));
        
   	if (!sigExecute(binOut)) return K_DEV_COMM_ERR;

	if (sigStatus("ISLASTPOINT", "YES")) eow = true;
	else sigExecute("NEXT");

    return K_OKAY;
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


int sig_GetCurrentWafer(void)
{
    static char iBuf[128];
    int wID = 0;


    sigQuery("GETWAFERID", iBuf, sizeof(iBuf));

	sscanf(iBuf, "%d", &wID);

    return wID;
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

char *sig_GetCurrentWaferID(char *buf)
{
    static char iBuf[128], *p;

    sigQuery("GETWAFERID", iBuf, sizeof(iBuf));

	if (buf) {
		strcpy(buf, iBuf);
		p = buf;
	} else p = iBuf;

    return p;
}


