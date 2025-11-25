 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_HandTest.cxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 10/10/12 12:39:31
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_HandTest.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_HandTest.cxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     06/07/10    Add hooks to manage GTR mode         ***/
/***  dvo   1.3     06/26/10    Remove HandlerUpdateGTR empty code   ***/
/***  dvo   1.4     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check        ***/
/***  dvo   1.5     10/10/12    Change HandlerID to integer 0 from   ***/
/***                            HandTest                             ***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_HandTest.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_HandTest::CRIT_JAM_STRS[256]  = { "" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_HandTest::CORE_JAM_STRS[256]  = { "" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_HandTest::OUTP_JAM_STRS[256]  = { "" };



HD_HandTest::HD_HandTest(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_HandTest::~HD_HandTest()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_HandTest::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_HandTest::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_HandTest::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_HandTest::HandlerGetSPCTypeString()
{
  return "HT";
}

const char* HD_HandTest::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "";
}

const char* HD_HandTest::HandlerGetStartString()
{
  return "";
}

const char* HD_HandTest::HandlerGetStopString()
{
  return "";
}

const char* HD_HandTest::HandlerGetContactorSetPointString()
{
  return "";
}

const char* HD_HandTest::HandlerSetContactorSetPointString()
{
  return "";
}

const char* HD_HandTest::HandlerGetContactorActualTempString()
{
  return "";
}

const char* HD_HandTest::HandlerGetHighGuardbandString()
{
  return "";
}

const char* HD_HandTest::HandlerGetLowGuardbandString()
{
  return "";
}

const char* HD_HandTest::HandlerSetHighGuardbandString()
{
  return "";
}

const char* HD_HandTest::HandlerSetLowGuardbandString()
{
  return "";
}

const char* HD_HandTest::HandlerGetSoakTimeString()
{
  return "";
}

const char* HD_HandTest::HandlerSetSoakTimeString()
{
  return "";
}

const char* HD_HandTest::HandlerGetIntocontactorString()
{
  return "";
}

const char* HD_HandTest::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  return "";
}

const char* HD_HandTest::HandlerSetIntocontactorString(boolean onoff)
{
  return "";
}

boolean HD_HandTest::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_HandTest::HandlerGetYieldString()
{
  return "";
}

const char* HD_HandTest::HandlerClearYieldString()
{
  return "";
}

const char* HD_HandTest::HandlerGetSortYieldString()    
{
  return "";
}

const char* HD_HandTest::HandlerClearSortYieldString()
{
  return "";
}

const char* HD_HandTest::HandlerGetAutoReprobeString()
{
  return "";
}

const char* HD_HandTest::HandlerRetractString()
{
  return "";
}

const char* HD_HandTest::HandlerInsertString()
{
  return "";
}

const char* HD_HandTest::HandlerGetJamNumberString()
{
  return "";
}

const char* HD_HandTest::HandlerGetTempEnableString()
{
  return "";
}

const char* HD_HandTest::HandlerGetStatusString()
{
  return "";
}

const char* HD_HandTest::HandlerGetTypeString()
{
  return "";
}

const char* HD_HandTest::HandlerGetSiteMapString()
{
  return "";
}

const char* HD_HandTest::HandlerGetNumSitesString()
{
  return "";
}

const char* HD_HandTest::HandlerGetIDString()
{
  return "";
}

const char* HD_HandTest::HandlerGetSWVersionString()
{
  return "";
}

const char* HD_HandTest::HandlerGetSocketDelayString()
{
  return "";
}

const char* HD_HandTest::HandlerGetXDimString()
{
  return "";
}

const char* HD_HandTest::HandlerGetYDimString()
{
  return "";
}

const char* HD_HandTest::HandlerGetPkgString()
{

return "";
}

const char* HD_HandTest::HandlerGetGTRString()
{
  return "";
}

const char* HD_HandTest::HandlerGetGTVRString()
{
  return "";
}

const char* HD_HandTest::HandlerGetGTSString()
{
  return "";
}

const char* HD_HandTest::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_HandTest::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_HandTest::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_HandTest::HandlerSetRedLightString(boolean onoff)
{
  return "";
}

const char* HD_HandTest::HandlerGetSecurityLevelString()
{
  return "";
}



int HD_HandTest::HandlerNumberContactorTempZones()
{
  return 0;
}

int HD_HandTest::HandlerEmptyStatusCheckValue()
{
  return 0;
}

int HD_HandTest::HandlerDoorsStatusCheckValue()
{
  return 0;
}

int HD_HandTest::GetMaxHandlerBin()
{
  return 99;
}

int HD_HandTest::GetMaxLegalHardBin()
{
  return 99;
}

int HD_HandTest::GetHandlerRetestBin()
{
  return 0;
}

void HD_HandTest::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 0;
  minor = 0;
}

int HD_HandTest::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

boolean HD_HandTest::IsSPCHandler()           // Default is to assume it is an SPCHandler, override to turn off
{
  return FALSE;
}


//
// HandTest specific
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
boolean HD_HandTest::HandlerIDCheck(const char * handlername)
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerStartImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerStartImmediate()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerStopImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerStopImmediate()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckTempSetPoint ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerCheckTempSetPoint(int testtempvalue)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckTemp ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerCheckTemp(int checktemp)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_HandTest::HandlerGetPackage()
{
  return "";
}


/*****************************************************************************
* *** HandlerSetTemp ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerSetTemp(int temperature)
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
boolean HD_HandTest::HandlerCheckActualTemp(int settemp, int guardband)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckHighGuard ***
*
*  DESCRIPTION: 
*****************************************************************************/
boolean HD_HandTest::HandlerCheckHighGuard(int temperature)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckLowGuard ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerCheckLowGuard(int temperature)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerSetHighGuard ***
*
*  DESCRIPTION:
*    Set the handlers high temperature guardband.
*****************************************************************************/
boolean HD_HandTest::HandlerSetHighGuard(int temperature)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerSetLowGuard ***
*
*  DESCRIPTION:
*    Set the handlers low temperature guardband.
*****************************************************************************/
boolean HD_HandTest::HandlerSetLowGuard(int temperature)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerSetSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerSetSoakTime(int time_s)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetSoakTime ***
*
*  DESCRIPTION:
*    Returns the handler soaktime setting in seconds.
*****************************************************************************/
int HD_HandTest::HandlerGetSoakTime()
{
  return 0;
}

/*****************************************************************************
* *** HandlerCheckSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerCheckSoakTime(int expected)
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
boolean HD_HandTest::HandlerSetIntocontactor(boolean disable)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckIntocontactor ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerCheckIntocontactor(boolean disable)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerZeroBins ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerZeroBins()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerResetAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerResetAutoReprobe()
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerCheckAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerCheckAutoReprobe()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerRetractAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerRetractAllDevices(int numloadedsites)
{
  
  return TRUE;
}


/*****************************************************************************
* *** HandlerInsertAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerInsertAllDevices(int numloadedsites, boolean programloaddone)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerGetJamNumber ***
*
*  DESCRIPTION:
*    Queries the handler for the current jam code.
*****************************************************************************/
int HD_HandTest::HandlerGetJamNumber(char* jamvalue)
{
  return 0;
}


/*****************************************************************************
* *** HandlerGetTotalPartsTested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_HandTest::HandlerGetTotalPartsTested(boolean expect_no_response)
{
  return 0;
}

/*****************************************************************************
* *** HandlerGetTotalPartsUntested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_HandTest::HandlerGetTotalPartsUntested(boolean expect_no_response)
{
    return 0;
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_HandTest::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
  return 0;
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for MT9918, look for "TEMPERATURE MODE" in return string
*****************************************************************************/
boolean HD_HandTest::HandlerCheckTempEnabled()
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckStorageEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerCheckStorageEnabled()
{
    return TRUE;
}



/*****************************************************************************
* *** HandlerCheckEmpty ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerCheckEmpty(boolean endofsegment)
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckType ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerCheckType()
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckDoors ***
*
*  DESCRIPTION: Returns TRUE if all doors closed, FALSE if any door open
*****************************************************************************/
boolean HD_HandTest::HandlerCheckDoors()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerGetSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_HandTest::HandlerGetSiteMap()
{
    static char      response[HANDLERSTRSIZE] = "NO SITEMAP";
    return response;
}

/*****************************************************************************
* *** HandlerCheckSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerCheckSiteMap(const char* savedmap, int numsites, boolean initstate)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckSiteMapCapability ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerCheckSiteMapCapability()
{
  return FALSE;
}

/*****************************************************************************
* *** HandlerCheckSiteMapEarlyExit ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_HandTest::HandlerCheckSiteMapEarlyExit()
{
  return FALSE;
}


/*****************************************************************************
* *** HandlerChucksEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_HandTest::HandlerChucksEnabled()
{
  return 0;
}

/*****************************************************************************
* *** HandlerBinReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler bins and total tested units
*****************************************************************************/
int HD_HandTest::HandlerBinReadList(int *handlersummary, int totaltested)
{
  return 0;
}

/*****************************************************************************
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sorted units and total sorted units
*****************************************************************************/
int HD_HandTest::HandlerSortReadList(int *handlersummary, int totaltested)
{
  return 0;
}

/*****************************************************************************
* *** HandlerBinCompareTester ***
*
*  DESCRIPTION:
*    Compare handler bins with tester bins and fail if counts don't match
*****************************************************************************/
boolean HD_HandTest::HandlerBinCompareTester(int totaltested, int* testerbins, char* failstr)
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
boolean HD_HandTest::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_HandTest::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    strcpy(phandler_typeID, "0"); 
    strcpy(phandler_typeSWRev, "0.0");
}




/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_HandTest::HandlerGetHandlerStatus(char *handlerstatusstr)
{
  return HANDLER_UNKNOWN_EVENT;
}



/*****************************************************************************
* *** HandlerReadSocketDelay ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_HandTest::HandlerReadSocketDelay(int socketdelay)
{
}



/*****************************************************************************
* *** HandlerCheckWaitForInput ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_HandTest::HandlerCheckWaitForInput()
{
}

/*****************************************************************************
* *** HandlerRedLight ***
*
*  DESCRIPTION:
*    Turn the handler red light on or off.
*    UNIMPLEMENTED.
*****************************************************************************/
void HD_HandTest::HandlerRedLight(boolean onoff)
{
}

/*****************************************************************************
* *** HandlerGetPackageDimension
*
*  DESCRIPTION:
*****************************************************************************/
int HD_HandTest::HandlerGetPackageDimension(int &DIMX, int &DIMY)
{
  return 0;
}

/*****************************************************************************
* *** HandlerGetBinsForSort gets the BINs assigned to each handler SORT category
*
*  DESCRIPTION:
*****************************************************************************/
void HD_HandTest::HandlerGetBinsForSort(char sort, boolean *binarray)
{
}

/*****************************************************************************
* *** HandlerGetEnabledSites
*
*  DESCRIPTION: set the handler enabled sites array.
*****************************************************************************/
void  HD_HandTest::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
{
}

/*****************************************************************************
* *** HandlerCheckSiteMapVerifyMode
*
*  DESCRIPTION: Read handler site mapping value and compare to expected value
*****************************************************************************/

boolean HD_HandTest::HandlerCheckSiteMapVerifyMode()
{
    return TRUE;
}

/*****************************************************************************
* *** HandlerSetSiteMapVerifyMode
*
*  DESCRIPTION: Initialize handler for site mapping.
*****************************************************************************/
boolean HD_HandTest::HandlerSetSiteMapVerifyMode(int verifycount)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerClearSiteMapVerifyMode()
*
*  DESCRIPTION: Turn off site map mode of handler
*****************************************************************************/
boolean HD_HandTest::HandlerClearSiteMapVerifyMode()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerAutoZ
*
*  DESCRIPTION: Perform Auto Contactor Learning process
*****************************************************************************/
void HD_HandTest::HandlerAutoZ(char* autozresult)
{
}

/*****************************************************************************
* *** HandlerSetGTRMode
*
*  DESCRIPTION:
*    Set up gonetoretest mode of handler if it exists
*****************************************************************************/
boolean HD_HandTest::HandlerSetGTRMode(boolean onoff)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckMinSWRev
*
*  DESCRIPTION: Chekcks the minimum S/W rev for handlers that need the check. 

*****************************************************************************/
boolean HD_HandTest::HandlerCheckMinSWRev()
{
  return TRUE;
}

