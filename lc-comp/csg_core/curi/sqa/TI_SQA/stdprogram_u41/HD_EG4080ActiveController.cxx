 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_EG4080ActiveController.cxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 08/02/10 00:00:41
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_EG4080ActiveController.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_EG4080ActiveController.cxx    ***/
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
#include "HD_EG4080ActiveController.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_EG4080ActiveController::CRIT_JAM_STRS[256]  = { "" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_EG4080ActiveController::CORE_JAM_STRS[256]  = { "" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_EG4080ActiveController::OUTP_JAM_STRS[256]  = { "" };



HD_EG4080ActiveController::HD_EG4080ActiveController(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_EG4080ActiveController::~HD_EG4080ActiveController()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HD_EG4080ActiveController
//

const char* HD_EG4080ActiveController::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_EG4080ActiveController::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_EG4080ActiveController::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_EG4080ActiveController::HandlerGetSPCTypeString()
{
  return "HT";
}

const char* HD_EG4080ActiveController::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetStartString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetStopString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetContactorSetPointString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerSetContactorSetPointString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetContactorActualTempString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetHighGuardbandString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetLowGuardbandString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerSetHighGuardbandString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerSetLowGuardbandString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetSoakTimeString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerSetSoakTimeString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetIntocontactorString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerSetIntocontactorString(boolean onoff)
{
  return "";
}

boolean HD_EG4080ActiveController::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_EG4080ActiveController::HandlerGetYieldString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerClearYieldString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetSortYieldString()    
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerClearSortYieldString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetAutoReprobeString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerRetractString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerInsertString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetJamNumberString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetTempEnableString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetStatusString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetTypeString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetSiteMapString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetNumSitesString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetIDString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetSWVersionString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetSocketDelayString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetXDimString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetYDimString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetPkgString()
{

return "";
}

const char* HD_EG4080ActiveController::HandlerGetGTRString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetGTVRString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetGTSString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerSetRedLightString(boolean onoff)
{
  return "";
}

const char* HD_EG4080ActiveController::HandlerGetSecurityLevelString()
{
  return "";
}



int HD_EG4080ActiveController::HandlerNumberContactorTempZones()
{
  return 0;
}

int HD_EG4080ActiveController::HandlerEmptyStatusCheckValue()
{
  return 0;
}

int HD_EG4080ActiveController::HandlerDoorsStatusCheckValue()
{
  return 0;
}

int HD_EG4080ActiveController::GetMaxHandlerBin()
{
  return 99;
}

int HD_EG4080ActiveController::GetMaxLegalHardBin()
{
  return 99;
}

int HD_EG4080ActiveController::GetHandlerRetestBin()
{
  return 0;
}

void HD_EG4080ActiveController::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 0;
  minor = 0;
}

int HD_EG4080ActiveController::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

boolean HD_EG4080ActiveController::IsSPCHandler()           // Default is to assume it is an SPCHandler, override to turn off
{
  return FALSE;
}

boolean HD_EG4080ActiveController::IsTIHandler()           // Default is to assume it is a Handler, Probers must override
{
  return FALSE;
}

boolean HD_EG4080ActiveController::IsTIProber()           // Default is to assume it is a Handler, Probers override
{
  return TRUE;
}

boolean HD_EG4080ActiveController::IsTWACProber()         // Default is to assume it is a Handler, Probers override
{
  return TRUE;
}


//
// EG4080ActiveController specific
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
boolean HD_EG4080ActiveController::HandlerIDCheck(const char * handlername)
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerStartImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerStartImmediate()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerStopImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerStopImmediate()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckTempSetPoint ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckTempSetPoint(int testtempvalue)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_EG4080ActiveController::HandlerGetPackage()
{
  return "";
}


/*****************************************************************************
* *** HandlerSetTemp ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerSetTemp(int temperature)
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
boolean HD_EG4080ActiveController::HandlerCheckActualTemp(int settemp, int guardband)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckHighGuard ***
*
*  DESCRIPTION: 
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckHighGuard(int temperature)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckLowGuard ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckLowGuard(int temperature)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerSetHighGuard ***
*
*  DESCRIPTION:
*    Set the handlers high temperature guardband.
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerSetHighGuard(int temperature)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerSetLowGuard ***
*
*  DESCRIPTION:
*    Set the handlers low temperature guardband.
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerSetLowGuard(int temperature)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerSetSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerSetSoakTime(int time_s)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetSoakTime ***
*
*  DESCRIPTION:
*    Returns the handler soaktime setting in seconds.
*****************************************************************************/
int HD_EG4080ActiveController::HandlerGetSoakTime()
{
  return 0;
}

/*****************************************************************************
* *** HandlerCheckSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckSoakTime(int expected)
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
boolean HD_EG4080ActiveController::HandlerSetIntocontactor(boolean disable)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckIntocontactor ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckIntocontactor(boolean disable)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerZeroBins ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerZeroBins()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerResetAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerResetAutoReprobe()
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerCheckAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckAutoReprobe()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerRetractAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerRetractAllDevices(int numloadedsites)
{
  
  return TRUE;
}


/*****************************************************************************
* *** HandlerInsertAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerInsertAllDevices(int numloadedsites, boolean programloaddone)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerGetJamNumber ***
*
*  DESCRIPTION:
*    Queries the handler for the current jam code.
*****************************************************************************/
int HD_EG4080ActiveController::HandlerGetJamNumber(char* jamvalue)
{
  return 0;
}


/*****************************************************************************
* *** HandlerGetTotalPartsTested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EG4080ActiveController::HandlerGetTotalPartsTested(boolean expect_no_response)
{
  return 0;
}

/*****************************************************************************
* *** HandlerGetTotalPartsUntested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EG4080ActiveController::HandlerGetTotalPartsUntested(boolean expect_no_response)
{
    return 0;
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EG4080ActiveController::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
  return 0;
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for MT9918, look for "TEMPERATURE MODE" in return string
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckTempEnabled()
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckStorageEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckStorageEnabled()
{
    return TRUE;
}



/*****************************************************************************
* *** HandlerCheckEmpty ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckEmpty(boolean endofsegment)
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckType ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckType()
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckDoors ***
*
*  DESCRIPTION: Returns TRUE if all doors closed, FALSE if any door open
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckDoors()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerGetSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_EG4080ActiveController::HandlerGetSiteMap()
{
    static char      response[HANDLERSTRSIZE] = "NO SITEMAP";
    return response;
}

/*****************************************************************************
* *** HandlerCheckSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckSiteMap(const char* savedmap, int numsites, boolean initstate)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckSiteMapCapability ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckSiteMapCapability()
{
  return FALSE;
}

/*****************************************************************************
* *** HandlerCheckSiteMapEarlyExit ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckSiteMapEarlyExit()
{
  return FALSE;
}


/*****************************************************************************
* *** HandlerChucksEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EG4080ActiveController::HandlerChucksEnabled()
{
  return 0;
}

/*****************************************************************************
* *** HandlerBinReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler bins and total tested units
*****************************************************************************/
int HD_EG4080ActiveController::HandlerBinReadList(int *handlersummary, int totaltested)
{
  return 0;
}

/*****************************************************************************
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sorted units and total sorted units
*****************************************************************************/
int HD_EG4080ActiveController::HandlerSortReadList(int *handlersummary, int totaltested)
{
  return 0;
}

/*****************************************************************************
* *** HandlerBinCompareTester ***
*
*  DESCRIPTION:
*    Compare handler bins with tester bins and fail if counts don't match
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerBinCompareTester(int totaltested, int* testerbins, char* failstr)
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
boolean HD_EG4080ActiveController::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_EG4080ActiveController::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    strcpy(phandler_typeID, "EG4080ActiveController"); 
    strcpy(phandler_typeSWRev, "0.0");
}




/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_EG4080ActiveController::HandlerGetHandlerStatus(char *handlerstatusstr)
{
  return HANDLER_UNKNOWN_EVENT;
}



/*****************************************************************************
* *** HandlerReadSocketDelay ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_EG4080ActiveController::HandlerReadSocketDelay(int socketdelay)
{
}



/*****************************************************************************
* *** HandlerCheckWaitForInput ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_EG4080ActiveController::HandlerCheckWaitForInput()
{
}

/*****************************************************************************
* *** HandlerRedLight ***
*
*  DESCRIPTION:
*    Turn the handler red light on or off.
*    UNIMPLEMENTED.
*****************************************************************************/
void HD_EG4080ActiveController::HandlerRedLight(boolean onoff)
{
}

/*****************************************************************************
* *** HandlerGetPackageDimension
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EG4080ActiveController::HandlerGetPackageDimension(int &DIMX, int &DIMY)
{
  return 0;
}

/*****************************************************************************
* *** HandlerGetBinsForSort gets the BINs assigned to each handler SORT category
*
*  DESCRIPTION:
*****************************************************************************/
void HD_EG4080ActiveController::HandlerGetBinsForSort(char sort, boolean *binarray)
{
}

/*****************************************************************************
* *** HandlerGetEnabledSites
*
*  DESCRIPTION: set the handler enabled sites array.
*****************************************************************************/
void  HD_EG4080ActiveController::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
{
}

/*****************************************************************************
* *** HandlerCheckSiteMapVerifyMode
*
*  DESCRIPTION: Read handler site mapping value and compare to expected value
*****************************************************************************/

boolean HD_EG4080ActiveController::HandlerCheckSiteMapVerifyMode()
{
    return TRUE;
}

/*****************************************************************************
* *** HandlerSetSiteMapVerifyMode
*
*  DESCRIPTION: Initialize handler for site mapping.
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerSetSiteMapVerifyMode(int verifycount)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerClearSiteMapVerifyMode()
*
*  DESCRIPTION: Turn off site map mode of handler
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerClearSiteMapVerifyMode()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerAutoZ
*
*  DESCRIPTION: Perform Auto Contactor Learning process
*****************************************************************************/
void HD_EG4080ActiveController::HandlerAutoZ(char* autozresult)
{
}

/*****************************************************************************
* *** HandlerSetGTRMode
*
*  DESCRIPTION:
*    Set up gonetoretest mode of handler if it exists
*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerSetGTRMode(boolean onoff)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckMinSWRev
*
*  DESCRIPTION: Chekcks the minimum S/W rev for handlers that need the check. 

*****************************************************************************/
boolean HD_EG4080ActiveController::HandlerCheckMinSWRev()
{
  return TRUE;
}

