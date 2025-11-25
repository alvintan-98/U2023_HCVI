 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_EvaluationHandler.cxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 08/01/11 10:19:51
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_EvaluationHandler.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_EvaluationHandler.cxx         ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     06/07/10    Add hooks for GTR mode               ***/
/***  dvo   1.3     06/26/10    Remove HandlerUpdateGTR empty code   ***/
/***  dvo   1.4     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check        ***/
/***  dvo   1.6     08/01/11    Add GetMaxLegalHardBin               ***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_EvaluationHandler.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_EvaluationHandler::CRIT_JAM_STRS[256]  = { "" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_EvaluationHandler::CORE_JAM_STRS[256]  = { "" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_EvaluationHandler::OUTP_JAM_STRS[256]  = { "" };



HD_EvaluationHandler::HD_EvaluationHandler(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_EvaluationHandler::~HD_EvaluationHandler()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_EvaluationHandler::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_EvaluationHandler::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_EvaluationHandler::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_EvaluationHandler::HandlerGetSPCTypeString()
{
  return "HT";
}

const char* HD_EvaluationHandler::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetStartString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetStopString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetContactorSetPointString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerSetContactorSetPointString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetContactorActualTempString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetHighGuardbandString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetLowGuardbandString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerSetHighGuardbandString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerSetLowGuardbandString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetSoakTimeString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerSetSoakTimeString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetIntocontactorString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  return "";
}

const char* HD_EvaluationHandler::HandlerSetIntocontactorString(boolean onoff)
{
  return "";
}

boolean HD_EvaluationHandler::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_EvaluationHandler::HandlerGetYieldString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerClearYieldString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetSortYieldString()    
{
  return "";
}

const char* HD_EvaluationHandler::HandlerClearSortYieldString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetAutoReprobeString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerRetractString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerInsertString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetJamNumberString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetTempEnableString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetStatusString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetTypeString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetSiteMapString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetNumSitesString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetIDString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetSWVersionString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetSocketDelayString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetXDimString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetYDimString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetPkgString()
{

return "";
}

const char* HD_EvaluationHandler::HandlerGetGTRString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetGTVRString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetGTSString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_EvaluationHandler::HandlerSetRedLightString(boolean onoff)
{
  return "";
}

const char* HD_EvaluationHandler::HandlerGetSecurityLevelString()
{
  return "";
}



int HD_EvaluationHandler::HandlerNumberContactorTempZones()
{
  return 0;
}

int HD_EvaluationHandler::HandlerEmptyStatusCheckValue()
{
  return 0;
}

int HD_EvaluationHandler::HandlerDoorsStatusCheckValue()
{
  return 0;
}

int HD_EvaluationHandler::GetMaxHandlerBin()
{
  return 99;
}

int HD_EvaluationHandler::GetMaxLegalHardBin()
{
  return 16;
}

int HD_EvaluationHandler::GetHandlerRetestBin()
{
  return 0;
}

void HD_EvaluationHandler::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 0;
  minor = 0;
}

int HD_EvaluationHandler::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

boolean HD_EvaluationHandler::IsSPCHandler()           // Default is to assume it is an SPCHandler, override to turn off
{
  return FALSE;
}


//
// EvaluationHandler specific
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
boolean HD_EvaluationHandler::HandlerIDCheck(const char * handlername)
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerStartImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerStartImmediate()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerStopImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerStopImmediate()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckTempSetPoint ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckTempSetPoint(int testtempvalue)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckTemp ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckTemp(int checktemp)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_EvaluationHandler::HandlerGetPackage()
{
  return "";
}


/*****************************************************************************
* *** HandlerSetTemp ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerSetTemp(int temperature)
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
boolean HD_EvaluationHandler::HandlerCheckActualTemp(int settemp, int guardband)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckHighGuard ***
*
*  DESCRIPTION: 
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckHighGuard(int temperature)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckLowGuard ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckLowGuard(int temperature)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerSetHighGuard ***
*
*  DESCRIPTION:
*    Set the handlers high temperature guardband.
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerSetHighGuard(int temperature)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerSetLowGuard ***
*
*  DESCRIPTION:
*    Set the handlers low temperature guardband.
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerSetLowGuard(int temperature)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerSetSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerSetSoakTime(int time_s)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetSoakTime ***
*
*  DESCRIPTION:
*    Returns the handler soaktime setting in seconds.
*****************************************************************************/
int HD_EvaluationHandler::HandlerGetSoakTime()
{
  return 0;
}

/*****************************************************************************
* *** HandlerCheckSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckSoakTime(int expected)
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
boolean HD_EvaluationHandler::HandlerSetIntocontactor(boolean disable)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckIntocontactor ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckIntocontactor(boolean disable)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerZeroBins ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerZeroBins()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerResetAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerResetAutoReprobe()
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerCheckAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckAutoReprobe()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerRetractAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerRetractAllDevices(int numloadedsites)
{
  
  return TRUE;
}


/*****************************************************************************
* *** HandlerInsertAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerInsertAllDevices(int numloadedsites, boolean programloaddone)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerGetJamNumber ***
*
*  DESCRIPTION:
*    Queries the handler for the current jam code.
*****************************************************************************/
int HD_EvaluationHandler::HandlerGetJamNumber(char* jamvalue)
{
  return 0;
}


/*****************************************************************************
* *** HandlerGetTotalPartsTested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EvaluationHandler::HandlerGetTotalPartsTested(boolean expect_no_response)
{
  return 0;
}

/*****************************************************************************
* *** HandlerGetTotalPartsUntested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EvaluationHandler::HandlerGetTotalPartsUntested(boolean expect_no_response)
{
    return 0;
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EvaluationHandler::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
  return 0;
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for MT9918, look for "TEMPERATURE MODE" in return string
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckTempEnabled()
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckStorageEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckStorageEnabled()
{
    return TRUE;
}



/*****************************************************************************
* *** HandlerCheckEmpty ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckEmpty(boolean endofsegment)
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckType ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckType()
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckDoors ***
*
*  DESCRIPTION: Returns TRUE if all doors closed, FALSE if any door open
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckDoors()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerGetSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_EvaluationHandler::HandlerGetSiteMap()
{
    static char      response[HANDLERSTRSIZE] = "NO SITEMAP";
    return response;
}

/*****************************************************************************
* *** HandlerCheckSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckSiteMap(const char* savedmap, int numsites, boolean initstate)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckSiteMapCapability ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckSiteMapCapability()
{
  return FALSE;
}

/*****************************************************************************
* *** HandlerCheckSiteMapEarlyExit ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckSiteMapEarlyExit()
{
  return FALSE;
}


/*****************************************************************************
* *** HandlerChucksEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EvaluationHandler::HandlerChucksEnabled()
{
  return 0;
}

/*****************************************************************************
* *** HandlerBinReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler bins and total tested units
*****************************************************************************/
int HD_EvaluationHandler::HandlerBinReadList(int *handlersummary, int totaltested)
{
  return 0;
}

/*****************************************************************************
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sorted units and total sorted units
*****************************************************************************/
int HD_EvaluationHandler::HandlerSortReadList(int *handlersummary, int totaltested)
{
  return 0;
}

/*****************************************************************************
* *** HandlerBinCompareTester ***
*
*  DESCRIPTION:
*    Compare handler bins with tester bins and fail if counts don't match
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerBinCompareTester(int totaltested, int* testerbins, char* failstr)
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
boolean HD_EvaluationHandler::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_EvaluationHandler::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    strcpy(phandler_typeID, "EvaluationHandler"); 
    strcpy(phandler_typeSWRev, "0.0");
}




/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_EvaluationHandler::HandlerGetHandlerStatus(char *handlerstatusstr)
{
  return HANDLER_UNKNOWN_EVENT;
}



/*****************************************************************************
* *** HandlerReadSocketDelay ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_EvaluationHandler::HandlerReadSocketDelay(int socketdelay)
{
}



/*****************************************************************************
* *** HandlerCheckWaitForInput ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_EvaluationHandler::HandlerCheckWaitForInput()
{
}

/*****************************************************************************
* *** HandlerRedLight ***
*
*  DESCRIPTION:
*    Turn the handler red light on or off.
*    UNIMPLEMENTED.
*****************************************************************************/
void HD_EvaluationHandler::HandlerRedLight(boolean onoff)
{
}

/*****************************************************************************
* *** HandlerGetPackageDimension
*
*  DESCRIPTION:
*****************************************************************************/
int HD_EvaluationHandler::HandlerGetPackageDimension(int &DIMX, int &DIMY)
{
  return 0;
}

/*****************************************************************************
* *** HandlerGetBinsForSort gets the BINs assigned to each handler SORT category
*
*  DESCRIPTION:
*****************************************************************************/
void HD_EvaluationHandler::HandlerGetBinsForSort(char sort, boolean *binarray)
{
}

/*****************************************************************************
* *** HandlerGetEnabledSites
*
*  DESCRIPTION: set the handler enabled sites array.
*****************************************************************************/
void  HD_EvaluationHandler::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
{
}

/*****************************************************************************
* *** HandlerCheckSiteMapVerifyMode
*
*  DESCRIPTION: Read handler site mapping value and compare to expected value
*****************************************************************************/

boolean HD_EvaluationHandler::HandlerCheckSiteMapVerifyMode()
{
    return TRUE;
}

/*****************************************************************************
* *** HandlerSetSiteMapVerifyMode
*
*  DESCRIPTION: Initialize handler for site mapping.
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerSetSiteMapVerifyMode(int verifycount)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerClearSiteMapVerifyMode()
*
*  DESCRIPTION: Turn off site map mode of handler
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerClearSiteMapVerifyMode()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerAutoZ
*
*  DESCRIPTION: Perform Auto Contactor Learning process
*****************************************************************************/
void HD_EvaluationHandler::HandlerAutoZ(char* autozresult)
{
}

/*****************************************************************************
* *** HandlerSetGTRMode
*
*  DESCRIPTION:
*    Set up gonetoretest mode of handler if it exists
*****************************************************************************/
boolean HD_EvaluationHandler::HandlerSetGTRMode(boolean onoff)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckMinSWRev
*
*  DESCRIPTION: Chekcks the minimum S/W rev for handlers that need the check. 

*****************************************************************************/
boolean HD_EvaluationHandler::HandlerCheckMinSWRev()
{
  return TRUE;
}

