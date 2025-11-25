// suss.cpp : Defines the initialization routines for the DLL.
//

#include <kph.h>
#ifdef EMULATION_DEBUG_TEST
#include "emuSuss.h"
#endif

#pragma warning (disable : 4786) // For Map/StdString warnings
#include <StdString.h>
#include <map>

typedef std::map<CStdString, CStdString>	str2str;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


// Put the mapping here for the moment, will transfer this later to kph.



int suss_GetCurrentWafer(void);
char *suss_GetCurrentWaferID(char *buf);
int suss_SetXY(int x, int y);

/******************************************************************************\
*
\******************************************************************************/

str2str cmdStrMap;
bool useFullName = false;

typedef enum {
	PROBER_IDLE = 0,
	PROBER_PAUSED = 1,
	PROBER_RUNNING =2,
	PROBE_END_WAFER = 703,
	PROBE_END_CASSETTE = 953
} PROBER_STATUS;

typedef enum {
	TEST_INIT,
	TEST_FIRST_DIE,
	TEST_NEXT_DIE,
	TEST_LAST_DIE,
	TEST_LAST_WAFER
} TESTER_STATUS;

TESTER_STATUS testStatus = TEST_INIT;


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

int sussErrorCode = 0;
CStdString sussErrorString;

bool sussQuery(const char *cmd, char *resBuf, int len)
{
	// We use the '>' char to indicate that we want a serial poll for data ready.

	char outBuf[1024];

	sprintf(outBuf, ">%s", cmd);
	// sprintf(outBuf, "%s", cmd);

#ifdef EMULATION_DEBUG_TEST
	sussEmuWrite(outBuf);
#else
	phWrite(outBuf);
#endif

	int i = 0, retry = 3;
	bool foundSerialPoll = false;

	while (!foundSerialPoll && (i < retry)) {
#ifdef EMULATION_DEBUG_TEST
        foundSerialPoll = true;
#else
        foundSerialPoll = ((ph_serial_poll() & SRQ_VALID) == SRQ_VALID);
#endif
		i++;
	}

	if (!foundSerialPoll) {
		// Set the error code to indicate that it is a GPIB read failure.
		sussErrorCode = -retry;
		if (resBuf) sussErrorString = "Suss Query failed to respond with poll";
		else sussErrorString = "Suss Write failed to respond with poll";

		// Set the error message in the front panel.

		CStdString com;
		com.Format("%s : %d : %s", sussErrorString.c_str(), sussErrorCode, cmd);
		if (com.GetLength() >= COMMENT_STR_LEN) com.SetAt((COMMENT_STR_LEN-1), '\0');
		ph_set_user_comment(com.c_str());
		return false;
	}

	char internalBuf[512], *p;

#ifdef EMULATION_DEBUG_TEST
	int lr = sussEmuRead(internalBuf, 512);
#else
	int lr = phRead(internalBuf, 512);
#endif
	
	if (lr < 0) {
		// Set the error code to indicate that it is a GPIB read failure.
		sussErrorCode = lr;
		if (resBuf) sussErrorString = "Suss Query failed to respond";
		else sussErrorString = "Suss Write failed to respond";
		
		// Set the error message in the front panel.
		
		CStdString com;
		com.Format("%s : %d : %s", sussErrorString.c_str(), sussErrorCode, cmd);
		if (com.GetLength() >= COMMENT_STR_LEN) com.SetAt((COMMENT_STR_LEN-1), '\0');
		ph_set_user_comment(com.c_str());
		return false;
	}
	
	
	// Strip any error codes and strings if needed.

	p = strchr(internalBuf, ':');

	if (!p) {
		if (!resBuf) { // In write mode, should there be an error?
			// Lets check with the string lenght returned.
			if (strlen(internalBuf) > 0) { // We have some data, so set it.
				sussErrorCode = atoi(internalBuf);
				sussErrorString = "";
			}
		}
		else { // We should have had some data.... must check spy logs...
			sussErrorCode = -1000;
		    sussErrorString = "Suss Query failed to report error code";

			// Set the error message in the front panel.

			CStdString com;
			com.Format("%s : %d : %s", sussErrorString.c_str(), sussErrorCode, cmd);
			if (com.GetLength() >= COMMENT_STR_LEN) com.SetAt((COMMENT_STR_LEN-1), '\0');
			ph_set_user_comment(com.c_str());
			return false;
		}
	}
	else {
		*p = '\0'; p++;
		if (_STRNICMP_("ERROR", internalBuf) == 0) {
			if (useFullName) sussErrorCode = 4; // Just force an error.
			else sussErrorCode = 3; // Just force an error.
		}
		else sussErrorCode = atoi(internalBuf);
		if (sussErrorCode > 0) {
			char *ep = strchr(p, ':'); // Get the error String.
			if (ep) { *ep = '\0'; ep++; }
			else ep = (char *) cmd;
			sussErrorString = p;


			CStdString com;
			com.Format("%s : %d : %s : %s", sussErrorString.c_str(), sussErrorCode, ep, cmd);
			if (com.GetLength() >= COMMENT_STR_LEN) com.SetAt((COMMENT_STR_LEN-1), '\0');
			ph_set_user_comment(com.c_str());
			strcpy(resBuf, p);
			return false;
		}
		else if (resBuf != NULL) { // Query, therefor copy the response without codes.
			strncpy(resBuf, p, len);
		}
	}

	return true;
}


bool sussWrite(const char *cmd)
{
	return sussQuery(cmd, NULL, 0); // This will allow all error checking to happen in one function.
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
	char buf[256];

	ia_set_GetCurrentWafer_func(suss_GetCurrentWafer);
	ia_set_GetCurrentWaferID_func(suss_GetCurrentWaferID);
	ia_set_SetXY_func(suss_SetXY);



	if (ph_get_kpi_string("COMMAND_SET", buf)) { // COMMAND_SET can be NAME or CODE
		if (_STRNICMP_("NAME", buf) == 0) useFullName = true;
	}


	cmdStrMap["GetStatus"]            = (useFullName ? "GetStatus"            : "203");
	cmdStrMap["GetProductID"]         = (useFullName ? "GetProductID"         : "614");
	cmdStrMap["BeginProbing"]         = (useFullName ? "BeginProbing"         : "204");
	cmdStrMap["AbortProbing"]         = (useFullName ? "AbortProbing"         : "205");
	cmdStrMap["LoadFirstWafer"]       = (useFullName ? "LoadFirstWafer"       : "808");
	cmdStrMap["LoadNextWafer"]        = (useFullName ? "LoadNextWafer"        : "809");
	cmdStrMap["GetWaferID"]           = (useFullName ? "GetWaferID"           : "612");
	cmdStrMap["GetWaferNum"]          = (useFullName ? "GetWaferNUM"          : "610");
	cmdStrMap["IsProberReady"]        = (useFullName ? "IsProberReady"        : "901");
	cmdStrMap["GetSelectedDieCoords"] = (useFullName ? "GetSelectedDieCoords" : "618");
	cmdStrMap["BinStepDie"]           = (useFullName ? "BinStepDie"           : "60A");
	cmdStrMap["BinMapDie"]           = (useFullName ? "BinMapDie"            : "602");
	cmdStrMap["SaveMapFile"]          = (useFullName ? "SaveMapFile"          : "60C");

	cmdStrMap["PauseProbing"]         = (useFullName ? "PauseProbing"         : "206");
	cmdStrMap["ResumeProbing"]        = (useFullName ? "ResumeProbing"        : "207");
	cmdStrMap["LoadWafer"]            = (useFullName ? "LoadWafer"            : "800");
	cmdStrMap["PrepareWafer"]         = (useFullName ? "PrepareWafer"         : "80E");
	cmdStrMap["UnloadWafer"]          = (useFullName ? "UnloadWafer"          : "801");
	cmdStrMap["StepProber"]           = (useFullName ? "StepProber"           : "900");
	cmdStrMap["CloseWaferMap"]        = (useFullName ? "CloseWaferMap"        : "616");
	cmdStrMap["GetNumSelectedDies"]   = (useFullName ? "GetNumSelectedDies"   : "617");

	
	cmdStrMap["StepFirstDie"]         = (useFullName ? "StepFirstDie"         : "600");
	cmdStrMap["StepNextDie"]          = (useFullName ? "StepNextDie"          : "601");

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
{ // This function is called when the start button is pressed on Front Panel

	ph_set_origin(ORIGIN_BOTTOM_LEFT);

	ph_set_numSites(1); // This is written as a single site prober, future
						// development may change this.


	char res[32];

//	char prodID[256];

//	if (!sussQuery(cmdStrMap["GetProductID"].c_str(), prodID, 256)) return 0;
//	ph_set_lotName(prodID);

	
	if (!sussQuery(cmdStrMap["GetStatus"].c_str(), res, 32)) return 0;

	int pS = PROBER_IDLE;

	sscanf(res, "%*d %d %*d %*d", &pS);


	if (pS == PROBER_PAUSED) {
		if (!sussWrite(cmdStrMap["ResumeProbing"].c_str())) return 0;
	}
	//Based on info recieved from Rick, they use have not autoloader and
	// use GotoFirstDie, GotoNextDie, GotoDieXY, SetDeviceBin & GetDeviceYX
	// These functions seam to be high level functions and the probe commands
	// I have found to be the same are:
	// StepFirstDie, StepNextDie, StepNextDie x y, BinMapDie/BinStepDie,
	// 
//	if (pS == PROBER_IDLE) {
		// if (!sussWrite(cmdStrMap["BeginProbing"].c_str())) return 0;
//	}


	testStatus = TEST_FIRST_DIE;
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


kph_DevEvent kph_DevReady(int numDuts, int *activeDuts)
{
	int pS = PROBER_IDLE;
	char resBuffer[256];
	DEV_EVENT retVal = DEV_READY;

	switch (testStatus) {
	case TEST_LAST_DIE:
	case TEST_LAST_WAFER:
		return DEV_END_OF_LOT;
		break;
	case TEST_FIRST_DIE:
		// Check the status of the prober first:

		if (!sussQuery(cmdStrMap["GetStatus"].c_str(), resBuffer, 32)) return DEV_NOT_READY;
		sscanf(resBuffer, "%*d %d %*d %*d", &pS);
		if (pS == PROBER_PAUSED) {
			sussWrite(cmdStrMap["ResumeProbing"].c_str()); // Ignore the return status for the moment
			return DEV_NOT_READY;
		}
		
	//	sussWrite(cmdStrMap["IsProberReady"].c_str());
	//	if (sussErrorCode) return DEV_NOT_READY; // Should be zero if not ready.


		if (!sussQuery(cmdStrMap["StepFirstDie"].c_str(), resBuffer, 256)) return DEV_NOT_READY;
		testStatus = TEST_NEXT_DIE;
		retVal = DEV_START_OF_WAFER;
		break;
	case TEST_NEXT_DIE:
		if (!sussQuery(cmdStrMap["StepNextDie"].c_str(), resBuffer, 256)) {
			switch (sussErrorCode) {
				case 705: testStatus = TEST_FIRST_DIE;
					  return DEV_NOT_READY;
					  break;
				case 703: testStatus = TEST_FIRST_DIE;
					  return DEV_END_OF_LOT; // Only ever one wafer on prober
					  break;
				default: return DEV_NOT_READY;
			}
		}
		break;
	}

	// If we get to here, then one of the querys got the xy info.


	// Both StepFirstDie & StepNextDie return:
	// column
	// row
	// subsite
	// total subSites

	int x, y;

	sscanf(resBuffer, "%d %d %*d %*d", &x, &y);

	ph_set_xy(x, y);

	activeDuts[0] = 1;

    return retVal;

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

	char cmdBuf[256];

	int x, y;
	ph_get_site_xy(0, &x, &y);

	sprintf(cmdBuf, "%s %d %d %d", cmdStrMap["BinMapDie"].c_str(), hardBin[0], x, y);

	if (!sussWrite(cmdBuf)) {
		// Check the error code to see if it is end of wafer.
		if (sussErrorCode == PROBE_END_WAFER) testStatus = TEST_LAST_DIE;
		else if (sussErrorCode == PROBE_END_CASSETTE) testStatus = TEST_LAST_WAFER;
	}

    return K_OKAY;

} // SendBinInfo



/******************************************************************************\
* 
* The following variables are used to check if we already have the wafer ID and
* number so we only poll the prober once per wafer for this data.
*
\******************************************************************************/

bool inWaf = false;
int wafNum = 99;
CStdString wafID = "Unknown";

bool inWafer(bool status)
{
	inWaf = status;

	if (!inWaf) { // Reset the wafNum and ID to reflect unknown status.
		wafNum = 99;
		wafID = "Unknown";
	}

	return inWaf;
}

void suss_updateWaferInfo(void)
{
	if (inWaf) { // already have the wafer Info so just return.
		return;
	}


	char response[256];

	if (!sussQuery(cmdStrMap["GetWaferID"].c_str(), response, 256)) return;
	
	wafID = response;

	if (!sussQuery(cmdStrMap["GetWaferNum"].c_str(), response, 256)) return;
	

	sscanf(response, "%d", &wafNum);


	inWaf = true;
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
int suss_GetCurrentWafer(void)
{
    return wafNum;
} // end DLGetCurrentWafer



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
char *suss_GetCurrentWaferID(char *buf)
{

	strcpy(buf, wafID.c_str());
	return buf;
} // end DLGetCurrentWaferID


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
int suss_SetXY(int x, int y)
{
	char resBuffer[256];
	char setCmd[64];

	if (testStatus == TEST_NEXT_DIE) sprintf(setCmd, "%s %d %d", cmdStrMap["StepNextDie"], x, y);
	else if (testStatus == TEST_FIRST_DIE) sprintf(setCmd, "%s %d %d", cmdStrMap["StepFirstDie"], x, y);
	else return 0;


	if (!sussQuery(setCmd, resBuffer, 256)) return 0;

	testStatus = TEST_NEXT_DIE; // Just global reset here in case.

	int xr, yr;
	sscanf(resBuffer, "%d %d %*d %*d", &xr, &yr);

	ph_set_xy(xr, yr);

	return 1;
}

