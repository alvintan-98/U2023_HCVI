 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_EG2001ActiveController.cxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 08/02/10 00:00:41
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_EG2001ActiveController.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_EG2001ActiveController.cxx    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     06/07/10    Add hooks to manage GTR              ***/
/***  dvo   1.3     06/26/10    Remove HandlerUpdateGTR empty code   ***/
/***  dvo   1.4     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check        ***/
/***  dvo   1.5     08/01/10    Remove HandlerCheckTemp              ***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_EG2001ActiveController.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_EG2001ActiveController::CRIT_JAM_STRS[256]  = { "" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_EG2001ActiveController::CORE_JAM_STRS[256]  = { "" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_EG2001ActiveController::OUTP_JAM_STRS[256]  = { "" };



HD_EG2001ActiveController::HD_EG2001ActiveController(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_EG2001ActiveController::~HD_EG2001ActiveController()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HD_EG2001ActiveController
//

const char* HD_EG2001ActiveController::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_EG2001ActiveController::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_EG2001ActiveController::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_EG2001ActiveController::HandlerGetSPCTypeString()
{
  return "HT";
}

const char* HD_EG2001ActiveController::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetStartString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetStopString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetContactorSetPointString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerSetContactorSetPointString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetContactorActualTempString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetHighGuardbandString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetLowGuardbandString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerSetHighGuardbandString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerSetLowGuardbandString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetSoakTimeString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerSetSoakTimeString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetIntocontactorString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerSetIntocontactorString(boolean onoff)
{
  return "";
}

boolean HD_EG2001ActiveController::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_EG2001ActiveController::HandlerGetYieldString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerClearYieldString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetSortYieldString()    
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerClearSortYieldString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetAutoReprobeString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerRetractString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerInsertString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetJamNumberString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetTempEnableString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetStatusString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetTypeString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetSiteMapString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetNumSitesString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetIDString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetSWVersionString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetSocketDelayString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetXDimString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetYDimString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetPkgString()
{

return "";
}

const char* HD_EG2001ActiveController::HandlerGetGTRString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetGTVRString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetGTSString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerSetRedLightString(boolean onoff)
{
  return "";
}

const char* HD_EG2001ActiveController::HandlerGetSecurityLevelString()
{
  return "";
}



int HD_EG2001ActiveController::HandlerNumberContactorTempZones()
{
  return 0;
}

int HD_EG2001ActiveController::HandlerEmptyStatusCheckValue()
{
  return 0;
}

int HD_EG2001ActiveController::HandlerDoorsStatusCheckValue()
{
  return 0;
}

int HD_EG2001ActiveController::GetMaxHandlerBin()
{
  return 99;
}

int HD_EG2001ActiveController::GetMaxLegalHardBin()
{
  return 99;
}

int HD_EG2001ActiveController::GetHandlerRetestBin()
{
  return 0;
}

void HD_EG2001ActiveController::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 0;
  minor = 0;
}

int HD_EG2001ActiveController::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

boolean HD_EG2001ActiveController::IsSPCHandler()           // Default is to assume it is an SPCHandler, override to turn off
{
  return FALSE;
}

boolean HD_EG2001ActiveController::IsTIHandler()           // Default is to assume it is a Handler, Probers must override
{
  return FALSE;
}

boolean HD_EG2001ActiveController::IsTIProber()           // Default is to assume it is a Handler, Probers override
{
  return TRUE;
}

boolean HD_EG2001ActiveController::IsTWACProber()         // Default is to assume it is a Handler, Probers override
{
  return TRUE;
}


//
// EG2001ActiveController specific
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
boolean HD_EG2001ActiveController::HandlerIDCheck(const char * handlername)
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerStartImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerStartImmediate()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerStopImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerStopImmediate()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckTempSetPoint ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckTempSetPoint(int testtempvalue)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_EG2001ActiveController::HandlerGetPackage()
{
  return "";
}


/*****************************************************************************
* *** HandlerSetTemp ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerSetTemp(int temperature)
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
boolean HD_EG2001ActiveController::HandlerCheckActualTemp(int settemp, int guardband)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckHighGuard ***
*
*  DESCRIPTION: 
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckHighGuard(int temperature)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckLowGuard ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckLowGuard(int temperature)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerSetHighGuard ***
*
*  DESCRIPTION:
*    Set the handlers high temperature guardband.
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerSetHighGuard(int temperature)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerSetLowGuard ***
*
*  DESCRIPTION:
*    Set the handlers low temperature guardband.
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerSetLowGuard(int temperature)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerSetSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerSetSoakTime(int time_s)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetSoakTime ***
*
*  DESCRIPTION:
*    Returns the handler soaktime setting in seconds.
*****************************************************************************/
int HD_EG2001ActiveController::HandlerGetSoakTime()
{
  return 0;
}

/*****************************************************************************
* *** HandlerCheckSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckSoakTime(int expected)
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
boolean HD_EG2001ActiveController::HandlerSetIntocontactor(boolean disable)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckIntocontactor ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckIntocontactor(boolean disable)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerZeroBins ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerZeroBins()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerResetAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerResetAutoReprobe()
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerCheckAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckAutoReprobe()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerRetractAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerRetractAllDevices(int numloadedsites)
{
  
  return TRUE;
}


/*****************************************************************************
* *** HandlerInsertAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerInsertAllDevices(int numloadedsites, boolean programloaddone)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerGetJamNumber ***
*
*  DESCRIPTION:
*    Queries the handler for the current jam code.
*****************************************************************************/
int HD_EG2001ActiveController::HandlerGetJamNumber(char* jamvalue)
{
  return 0;
}


/*****************************************************************************
* *** HandlerGetTotalPartsTested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EG2001ActiveController::HandlerGetTotalPartsTested(boolean expect_no_response)
{
  return 0;
}

/*****************************************************************************
* *** HandlerGetTotalPartsUntested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EG2001ActiveController::HandlerGetTotalPartsUntested(boolean expect_no_response)
{
    return 0;
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EG2001ActiveController::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
  return 0;
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for MT9918, look for "TEMPERATURE MODE" in return string
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckTempEnabled()
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckStorageEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckStorageEnabled()
{
    return TRUE;
}



/*****************************************************************************
* *** HandlerCheckEmpty ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckEmpty(boolean endofsegment)
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckType ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckType()
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckDoors ***
*
*  DESCRIPTION: Returns TRUE if all doors closed, FALSE if any door open
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckDoors()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerGetSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_EG2001ActiveController::HandlerGetSiteMap()
{
    static char      response[HANDLERSTRSIZE] = "NO SITEMAP";
    return response;
}

/*****************************************************************************
* *** HandlerCheckSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckSiteMap(const char* savedmap, int numsites, boolean initstate)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckSiteMapCapability ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckSiteMapCapability()
{
  return FALSE;
}

/*****************************************************************************
* *** HandlerCheckSiteMapEarlyExit ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckSiteMapEarlyExit()
{
  return FALSE;
}


/*****************************************************************************
* *** HandlerChucksEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EG2001ActiveController::HandlerChucksEnabled()
{
  return 0;
}

/*****************************************************************************
* *** HandlerBinReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler bins and total tested units
*****************************************************************************/
int HD_EG2001ActiveController::HandlerBinReadList(int *handlersummary, int totaltested)
{
  return 0;
}

/*****************************************************************************
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sorted units and total sorted units
*****************************************************************************/
int HD_EG2001ActiveController::HandlerSortReadList(int *handlersummary, int totaltested)
{
  return 0;
}

/*****************************************************************************
* *** HandlerBinCompareTester ***
*
*  DESCRIPTION:
*    Compare handler bins with tester bins and fail if counts don't match
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerBinCompareTester(int totaltested, int* testerbins, char* failstr)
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
boolean HD_EG2001ActiveController::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_EG2001ActiveController::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    strcpy(phandler_typeID, "EG2001ActiveController"); 
    strcpy(phandler_typeSWRev, "0.0");
}




/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_EG2001ActiveController::HandlerGetHandlerStatus(char *handlerstatusstr)
{
  return HANDLER_UNKNOWN_EVENT;
}



/*****************************************************************************
* *** HandlerReadSocketDelay ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_EG2001ActiveController::HandlerReadSocketDelay(int socketdelay)
{
}



/*****************************************************************************
* *** HandlerCheckWaitForInput ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_EG2001ActiveController::HandlerCheckWaitForInput()
{
}

/*****************************************************************************
* *** HandlerRedLight ***
*
*  DESCRIPTION:
*    Turn the handler red light on or off.
*    UNIMPLEMENTED.
*****************************************************************************/
void HD_EG2001ActiveController::HandlerRedLight(boolean onoff)
{
}

/*****************************************************************************
* *** HandlerGetPackageDimension
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EG2001ActiveController::HandlerGetPackageDimension(int &DIMX, int &DIMY)
{
  return 0;
}

/*****************************************************************************
* *** HandlerGetBinsForSort gets the BINs assigned to each handler SORT category
*
*  DESCRIPTION:
*****************************************************************************/
void HD_EG2001ActiveController::HandlerGetBinsForSort(char sort, boolean *binarray)
{
}

/*****************************************************************************
* *** HandlerGetEnabledSites
*
*  DESCRIPTION: set the handler enabled sites array.
*****************************************************************************/
void  HD_EG2001ActiveController::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
{
}

/*****************************************************************************
* *** HandlerCheckSiteMapVerifyMode
*
*  DESCRIPTION: Read handler site mapping value and compare to expected value
*****************************************************************************/

boolean HD_EG2001ActiveController::HandlerCheckSiteMapVerifyMode()
{
    return TRUE;
}

/*****************************************************************************
* *** HandlerSetSiteMapVerifyMode
*
*  DESCRIPTION: Initialize handler for site mapping.
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerSetSiteMapVerifyMode(int verifycount)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerClearSiteMapVerifyMode()
*
*  DESCRIPTION: Turn off site map mode of handler
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerClearSiteMapVerifyMode()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerAutoZ
*
*  DESCRIPTION: Perform Auto Contactor Learning process
*****************************************************************************/
void HD_EG2001ActiveController::HandlerAutoZ(char* autozresult)
{
}

/*****************************************************************************
* *** HandlerSetGTRMode
*
*  DESCRIPTION:
*    Set up gonetoretest mode of handler if it exists
*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerSetGTRMode(boolean onoff)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckMinSWRev
*
*  DESCRIPTION: Chekcks the minimum S/W rev for handlers that need the check. 

*****************************************************************************/
boolean HD_EG2001ActiveController::HandlerCheckMinSWRev()
{
  return TRUE;
}

