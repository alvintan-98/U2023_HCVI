 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_TSKActiveController.cxx                
        VERSION NO.     : 1.8
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 11/09/11 10:22:01
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_TSKActiveController.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_TSKActiveController.cxx       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     06/07/10    Add hooks to manage GTR              ***/
/***  dvo   1.3     06/26/10    Remove HandlerUpdateGTR empty code   ***/
/***  dvo   1.4     06/26/10    Add support for vision rejects and   ***/
/***                            operator security level check        ***/
/***  dvo   1.5     08/02/10    Add code for checking handler temp   ***/
/***                            setpoint and to read Handler ID      ***/
/***  dvo   1.6     08/08/10    Handle errors returned from TWAC     ***/
/***                            queries; Get prober S/W version      ***/
/***  dvo   1.7     08/08/10    Use correct sizes for TSK return     ***/
/***                            strings; Change parsing of ID; Save  ***/
/***                            handlersw value                      ***/
/***  phb   1.8     11/07/11    Coverity Fixes                       ***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_TSKActiveController.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void LogError(const char * fmt, ...);
boolean     TWACQueryEQM(const char* inquiry, char* result, int resplen, bool emptyOK);

  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_TSKActiveController::CRIT_JAM_STRS[256]  = { "" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_TSKActiveController::CORE_JAM_STRS[256]  = { "" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_TSKActiveController::OUTP_JAM_STRS[256]  = { "" };



HD_TSKActiveController::HD_TSKActiveController(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_TSKActiveController::~HD_TSKActiveController()     // Destructor
{

}

/*                                                                                        */
/* Custom for TSK Prober                                                                  */
/*                                                                                        */

void ParseTSKQueryResponse(char* inquiry, char* response)
{
  char rsstr[HANDLERSTRSIZE];
  char *rsptr;

  rsptr = response;
  rsptr+= strlen(inquiry);
  memset(rsstr,0x00,sizeof(rsstr));
  strncpy(rsstr, rsptr,sizeof(rsstr)-1);
  strcpy(response, rsstr);
}




//
//  These are always in the handler-specific driver, must always override the HD_TSKActiveController
//

const char* HD_TSKActiveController::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_TSKActiveController::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_TSKActiveController::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_TSKActiveController::HandlerGetSPCTypeString()
{
  return "HT";
}

const char* HD_TSKActiveController::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetStartString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetStopString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetContactorSetPointString()
{
  return "f";
}

const char* HD_TSKActiveController::HandlerSetContactorSetPointString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetContactorActualTempString()
{
  return "f";
}

const char* HD_TSKActiveController::HandlerGetHighGuardbandString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetLowGuardbandString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerSetHighGuardbandString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerSetLowGuardbandString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetSoakTimeString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerSetSoakTimeString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetIntocontactorString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  return "";
}

const char* HD_TSKActiveController::HandlerSetIntocontactorString(boolean onoff)
{
  return "";
}

boolean HD_TSKActiveController::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_TSKActiveController::HandlerGetYieldString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerClearYieldString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetSortYieldString()    
{
  return "";
}

const char* HD_TSKActiveController::HandlerClearSortYieldString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetAutoReprobeString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerRetractString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerInsertString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetJamNumberString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetTempEnableString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetStatusString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetTypeString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetSiteMapString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetNumSitesString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetIDString()
{
  return "B";
}

const char* HD_TSKActiveController::HandlerGetSWVersionString()
{
  return "PV";
}

const char* HD_TSKActiveController::HandlerGetSocketDelayString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetXDimString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetYDimString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetPkgString()
{

return "";
}

const char* HD_TSKActiveController::HandlerGetGTRString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetGTVRString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetGTSString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_TSKActiveController::HandlerSetRedLightString(boolean onoff)
{
  return "";
}

const char* HD_TSKActiveController::HandlerGetSecurityLevelString()
{
  return "";
}



int HD_TSKActiveController::HandlerNumberContactorTempZones()
{
  return 0;
}

int HD_TSKActiveController::HandlerEmptyStatusCheckValue()
{
  return 0;
}

int HD_TSKActiveController::HandlerDoorsStatusCheckValue()
{
  return 0;
}

int HD_TSKActiveController::GetMaxHandlerBin()
{
  return 99;
}

int HD_TSKActiveController::GetMaxLegalHardBin()
{
  return 99;
}

int HD_TSKActiveController::GetHandlerRetestBin()
{
  return 0;
}

void HD_TSKActiveController::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 0;
  minor = 0;
}

int HD_TSKActiveController::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

boolean HD_TSKActiveController::IsSPCHandler()           // Default is to assume it is an SPCHandler, override to turn off
{
  return FALSE;
}

boolean HD_TSKActiveController::IsTIHandler()           // Default is to assume it is a Handler, Probers must override
{
  return FALSE;
}

boolean HD_TSKActiveController::IsTIProber()           // Default is to assume it is a Handler, Probers override
{
  return TRUE;
}

boolean HD_TSKActiveController::IsTWACProber()         // Default is to assume it is a Handler, Probers override
{
  return TRUE;
}


//
// TSKActiveController specific
//



/*                                                                                        */
/* These are overrides when necessary of handler communications functions.                */
/* Only needed when this handler is DIFFERENT from the standard code in HandlerDriver.cxx */
/*                                                                                        */


/*****************************************************************************
* *** HandlerIDCheck ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerIDCheck(const char * handlername)
{
    const int TSKIDLEN = 11;
    char  inquiry[HANDLERSTRSIZE];
    char        response[HANDLERSTRSIZE] = "";
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetIDString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      if (TWACQueryEQM(inquiry, response, TSKIDLEN, FALSE))
      {
        ParseTSKQueryResponse(inquiry, response);
      }
      else
      {
        fprintf(stdout, "ERROR reading Prober Name. HandlerIDCheck FAILs.\n");
        return FALSE;
      }
    }
    fprintf(stdout,  "Checking Handler Name %s Actual Handler Name %s\n", handlername, response);
    return (strstr(response, handlername) != 0) ? TRUE : FALSE;
}


/*****************************************************************************
* *** HandlerStartImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerStartImmediate()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerStopImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerStopImmediate()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckTempSetPoint ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckTempSetPoint(int testtempvalue)
{
  const int TEMPLEN = 11;
  char response[HANDLERSTRSIZE];
  char inquiry[HANDLERSTRSIZE];
  char *tempptr;
  int settemp;
  memset(inquiry,0x00,sizeof(inquiry));
  strncpy(inquiry, HandlerGetContactorSetPointString(),sizeof(inquiry)-1);
  if (TWACQueryEQM(inquiry, response, TEMPLEN, FALSE))
  {
    ParseTSKQueryResponse(inquiry, response);
    tempptr = response;                          // Point to the start of actual TSK response string
    tempptr+=4;                                  // Skip past 4 characters of actual temp
    settemp = atoi(tempptr) / 10;
  }
  else
  {
    fprintf(stdout, "ERROR reading prober temp setpoint. HandlerCheckTempSetPoint FAILs.\n");
    return FALSE;
  }
LogError("TSK settemp = %d, Expect = %d", settemp, testtempvalue);
  if (settemp == testtempvalue) 
  {
    return TRUE;
  }
  else
  {
    return FALSE;
  }
}


/*****************************************************************************
* *** HandlerCheckTemp ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckTemp(int checktemp)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_TSKActiveController::HandlerGetPackage()
{
  return "";
}


/*****************************************************************************
* *** HandlerSetTemp ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerSetTemp(int temperature)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckActualTemp ***
*
*  DESCRIPTION:
*    Verifies that the handler temperature matches the expected value within
*    +/- the guardband limit.
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckActualTemp(int settemp, int guardband)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckHighGuard ***
*
*  DESCRIPTION: 
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckHighGuard(int temperature)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckLowGuard ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckLowGuard(int temperature)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerSetHighGuard ***
*
*  DESCRIPTION:
*    Set the handlers high temperature guardband.
*****************************************************************************/
boolean HD_TSKActiveController::HandlerSetHighGuard(int temperature)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerSetLowGuard ***
*
*  DESCRIPTION:
*    Set the handlers low temperature guardband.
*****************************************************************************/
boolean HD_TSKActiveController::HandlerSetLowGuard(int temperature)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerSetSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerSetSoakTime(int time_s)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetSoakTime ***
*
*  DESCRIPTION:
*    Returns the handler soaktime setting in seconds.
*****************************************************************************/
int HD_TSKActiveController::HandlerGetSoakTime()
{
  return 0;
}

/*****************************************************************************
* *** HandlerCheckSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckSoakTime(int expected)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerSetIntocontactor ***
*
*  DESCRIPTION:
*    Function to Enable/Disable the handler contactor. Passing a "TRUE"
*    will DISABLE the contactor, "FALSE" will ENABLE the contactor.
*****************************************************************************/
boolean HD_TSKActiveController::HandlerSetIntocontactor(boolean disable)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckIntocontactor ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckIntocontactor(boolean disable)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerZeroBins ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerZeroBins()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerResetAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerResetAutoReprobe()
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerCheckAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckAutoReprobe()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerRetractAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerRetractAllDevices(int numloadedsites)
{
  
  return TRUE;
}


/*****************************************************************************
* *** HandlerInsertAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerInsertAllDevices(int numloadedsites, boolean programloaddone)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerGetJamNumber ***
*
*  DESCRIPTION:
*    Queries the handler for the current jam code.
*****************************************************************************/
int HD_TSKActiveController::HandlerGetJamNumber(char* jamvalue)
{
  return 0;
}


/*****************************************************************************
* *** HandlerGetTotalPartsTested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_TSKActiveController::HandlerGetTotalPartsTested(boolean expect_no_response)
{
  return 0;
}

/*****************************************************************************
* *** HandlerGetTotalPartsUntested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_TSKActiveController::HandlerGetTotalPartsUntested(boolean expect_no_response)
{
    return 0;
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_TSKActiveController::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
  return 0;
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for MT9918, look for "TEMPERATURE MODE" in return string
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckTempEnabled()
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckStorageEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckStorageEnabled()
{
    return TRUE;
}



/*****************************************************************************
* *** HandlerCheckEmpty ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckEmpty(boolean endofsegment)
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckType ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckType()
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckDoors ***
*
*  DESCRIPTION: Returns TRUE if all doors closed, FALSE if any door open
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckDoors()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerGetSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_TSKActiveController::HandlerGetSiteMap()
{
    static char      response[HANDLERSTRSIZE] = "NO SITEMAP";
    return response;
}

/*****************************************************************************
* *** HandlerCheckSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckSiteMap(const char* savedmap, int numsites, boolean initstate)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckSiteMapCapability ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckSiteMapCapability()
{
  return FALSE;
}

/*****************************************************************************
* *** HandlerCheckSiteMapEarlyExit ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckSiteMapEarlyExit()
{
  return FALSE;
}


/*****************************************************************************
* *** HandlerChucksEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_TSKActiveController::HandlerChucksEnabled()
{
  return 0;
}

/*****************************************************************************
* *** HandlerBinReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler bins and total tested units
*****************************************************************************/
int HD_TSKActiveController::HandlerBinReadList(int *handlersummary, int totaltested)
{
  return 0;
}

/*****************************************************************************
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sorted units and total sorted units
*****************************************************************************/
int HD_TSKActiveController::HandlerSortReadList(int *handlersummary, int totaltested)
{
  return 0;
}

/*****************************************************************************
* *** HandlerBinCompareTester ***
*
*  DESCRIPTION:
*    Compare handler bins with tester bins and fail if counts don't match
*****************************************************************************/
boolean HD_TSKActiveController::HandlerBinCompareTester(int totaltested, int* testerbins, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerSortCompareTester ***
*
*  DESCRIPTION:
*    Compare handler sorted bins with tester bins and fail if counts don't match
*    within a limit
*****************************************************************************/
boolean HD_TSKActiveController::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_TSKActiveController::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    const int TSKIDLEN = 11;
    const int TSKSWLEN = 16;
    char response[HANDLERSTRSIZE] = ""; 
    char inquiry[HANDLERSTRSIZE] = ""; 
    char handlerid[HANDLERSTRSIZE]="UNK_ID"; 
    char handlersw[HANDLERSTRSIZE]="0.0"; 
    char *tptr;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetIDString(),sizeof(inquiry)-1);
    if (strlen(inquiry))
    {
      if (TWACQueryEQM(inquiry, response, TSKIDLEN, FALSE))
      {
        ParseTSKQueryResponse(inquiry, response);
        strcpy(handlerid, response);
      }
    }

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetSWVersionString(),sizeof(inquiry)-1);
    if (strlen(inquiry))
    {
      if (TWACQueryEQM(inquiry, response, TSKSWLEN, FALSE))
      {
        ParseTSKQueryResponse(inquiry, response);
        tptr = response+6;
        strncpy(handlersw, tptr,sizeof(handlersw)-1);
      }
    }
    strcpy(phandler_typeID, handlerid); 
    strcpy(phandler_typeSWRev, handlersw);
}



/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_TSKActiveController::HandlerGetHandlerStatus(char *handlerstatusstr)
{
  return HANDLER_UNKNOWN_EVENT;
}



/*****************************************************************************
* *** HandlerReadSocketDelay ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_TSKActiveController::HandlerReadSocketDelay(int socketdelay)
{
}



/*****************************************************************************
* *** HandlerCheckWaitForInput ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_TSKActiveController::HandlerCheckWaitForInput()
{
}

/*****************************************************************************
* *** HandlerRedLight ***
*
*  DESCRIPTION:
*    Turn the handler red light on or off.
*    UNIMPLEMENTED.
*****************************************************************************/
void HD_TSKActiveController::HandlerRedLight(boolean onoff)
{
}

/*****************************************************************************
* *** HandlerGetPackageDimension
*
*  DESCRIPTION:
*****************************************************************************/
int HD_TSKActiveController::HandlerGetPackageDimension(int &DIMX, int &DIMY)
{
  return 0;
}

/*****************************************************************************
* *** HandlerGetBinsForSort gets the BINs assigned to each handler SORT category
*
*  DESCRIPTION:
*****************************************************************************/
void HD_TSKActiveController::HandlerGetBinsForSort(char sort, boolean *binarray)
{
}

/*****************************************************************************
* *** HandlerGetEnabledSites
*
*  DESCRIPTION: set the handler enabled sites array.
*****************************************************************************/
void  HD_TSKActiveController::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
{
}

/*****************************************************************************
* *** HandlerCheckSiteMapVerifyMode
*
*  DESCRIPTION: Read handler site mapping value and compare to expected value
*****************************************************************************/

boolean HD_TSKActiveController::HandlerCheckSiteMapVerifyMode()
{
    return TRUE;
}

/*****************************************************************************
* *** HandlerSetSiteMapVerifyMode
*
*  DESCRIPTION: Initialize handler for site mapping.
*****************************************************************************/
boolean HD_TSKActiveController::HandlerSetSiteMapVerifyMode(int verifycount)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerClearSiteMapVerifyMode()
*
*  DESCRIPTION: Turn off site map mode of handler
*****************************************************************************/
boolean HD_TSKActiveController::HandlerClearSiteMapVerifyMode()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerAutoZ
*
*  DESCRIPTION: Perform Auto Contactor Learning process
*****************************************************************************/
void HD_TSKActiveController::HandlerAutoZ(char* autozresult)
{
}

/*****************************************************************************
* *** HandlerSetGTRMode
*
*  DESCRIPTION:
*    Set up gonetoretest mode of handler if it exists
*****************************************************************************/
boolean HD_TSKActiveController::HandlerSetGTRMode(boolean onoff)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckMinSWRev
*
*  DESCRIPTION: Chekcks the minimum S/W rev for handlers that need the check. 

*****************************************************************************/
boolean HD_TSKActiveController::HandlerCheckMinSWRev()
{
  return TRUE;
}

