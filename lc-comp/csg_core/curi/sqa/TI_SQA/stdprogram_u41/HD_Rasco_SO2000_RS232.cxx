 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Rasco_SO2000_RS232.cxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 11/15/12 09:52:26
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Rasco_SO2000_RS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_Rasco_SO2000_RS232.cxx        ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  phb   1.1     07/25/11    Inital release of SO2000 driver      ***/
/***  dvo   1.2     07/26/11    Add correct SCCS header              ***/
/***  dvo   1.3     08/01/11    Add GetMaxLegalHardBin               ***/
/***  dvo   1.4     10/24/11    Correct TestSPC HandlerString        ***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_Rasco_SO2000_RS232.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_Rasco_SO2000_RS232::CRIT_JAM_STRS[256]  = { "" };    // SO3000 has 4455,4456,4457,4458,4729,8202 don't see any codes for SO2000 need to investigate 

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_Rasco_SO2000_RS232::CORE_JAM_STRS[256]  = { "" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_Rasco_SO2000_RS232::OUTP_JAM_STRS[256]  = { "" };



HD_Rasco_SO2000_RS232::HD_Rasco_SO2000_RS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_Rasco_SO2000_RS232::~HD_Rasco_SO2000_RS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_Rasco_SO2000_RS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_Rasco_SO2000_RS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_Rasco_SO2000_RS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_Rasco_SO2000_RS232::HandlerGetSPCTypeString()
{
  return "RB";   
}

const char* HD_Rasco_SO2000_RS232::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "SO2000";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetStartString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetStopString()
{
  return "AX";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetContactorSetPointString()
{
  return "CST";
}

const char* HD_Rasco_SO2000_RS232::HandlerSetContactorSetPointString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetContactorActualTempString()
{
  return "CB";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetHighGuardbandString()
{
  return "CSWA";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetLowGuardbandString()
{
  return "CSWA";
}

const char* HD_Rasco_SO2000_RS232::HandlerSetHighGuardbandString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerSetLowGuardbandString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetSoakTimeString()
{
  return "CSSA";
}

const char* HD_Rasco_SO2000_RS232::HandlerSetSoakTimeString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetIntocontactorString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerSetIntocontactorString(boolean onoff)
{
  return "";
}

boolean HD_Rasco_SO2000_RS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_Rasco_SO2000_RS232::HandlerGetYieldString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerClearYieldString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetSortYieldString()    
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerClearSortYieldString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetAutoReprobeString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerRetractString()
{
  return "BB";  
}

const char* HD_Rasco_SO2000_RS232::HandlerInsertString()
{
  return "BC";   
}

const char* HD_Rasco_SO2000_RS232::HandlerGetJamNumberString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetTempEnableString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetStatusString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetTypeString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetSiteMapString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetNumSitesString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetIDString()
{
  return "CD";  
}

const char* HD_Rasco_SO2000_RS232::HandlerGetSWVersionString()
{
  return "CDA";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetSocketDelayString()
{
  return "CSO";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetXDimString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetYDimString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetPkgString()
{

return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetGTRString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerSetRedLightString(boolean onoff)
{
  return "";
}

const char* HD_Rasco_SO2000_RS232::HandlerGetSecurityLevelString()
{
  return "";
}



int HD_Rasco_SO2000_RS232::HandlerNumberContactorTempZones()
{
  return 0;
}

int HD_Rasco_SO2000_RS232::HandlerEmptyStatusCheckValue()
{
  return 0;
}

int HD_Rasco_SO2000_RS232::HandlerDoorsStatusCheckValue()
{
  return 0;
}

int HD_Rasco_SO2000_RS232::GetMaxHandlerBin()
{
  return 31;
}

int HD_Rasco_SO2000_RS232::GetMaxLegalHardBin()
{
  return 31;
}

int HD_Rasco_SO2000_RS232::GetHandlerRetestBin()
{
  return 0;
}

void HD_Rasco_SO2000_RS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 0;
  minor = 0;
}

int HD_Rasco_SO2000_RS232::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

boolean HD_Rasco_SO2000_RS232::IsSPCHandler()           // Default is to assume it is an SPCHandler, override to turn off
{
  return FALSE;
}


//
// Rasco_SO2000_RS232 specific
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
boolean HD_Rasco_SO2000_RS232::HandlerIDCheck(const char * handlername)
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerStartImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerStartImmediate()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerStopImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerStopImmediate()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckTempSetPoint ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckTempSetPoint(int testtempvalue)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckTemp ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckTemp(int checktemp)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_Rasco_SO2000_RS232::HandlerGetPackage()
{
  return "";
}


/*****************************************************************************
* *** HandlerSetTemp ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerSetTemp(int temperature)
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
boolean HD_Rasco_SO2000_RS232::HandlerCheckActualTemp(int settemp, int guardband)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckHighGuard ***
*
*  DESCRIPTION: 
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckHighGuard(int temperature)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckLowGuard ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckLowGuard(int temperature)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerSetHighGuard ***
*
*  DESCRIPTION:
*    Set the handlers high temperature guardband.
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerSetHighGuard(int temperature)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerSetLowGuard ***
*
*  DESCRIPTION:
*    Set the handlers low temperature guardband.
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerSetLowGuard(int temperature)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerSetSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerSetSoakTime(int time_s)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetSoakTime ***
*
*  DESCRIPTION:
*    Returns the handler soaktime setting in seconds.
*****************************************************************************/
int HD_Rasco_SO2000_RS232::HandlerGetSoakTime()
{
  return 0;
}

/*****************************************************************************
* *** HandlerCheckSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckSoakTime(int expected)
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
boolean HD_Rasco_SO2000_RS232::HandlerSetIntocontactor(boolean disable)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckIntocontactor ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckIntocontactor(boolean disable)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerZeroBins ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerZeroBins()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerResetAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerResetAutoReprobe()
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerCheckAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckAutoReprobe()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerRetractAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerRetractAllDevices(int numloadedsites)
{
  
  return TRUE;
}


/*****************************************************************************
* *** HandlerInsertAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerInsertAllDevices(int numloadedsites, boolean programloaddone)
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerGetJamNumber ***
*
*  DESCRIPTION:
*    Queries the handler for the current jam code.
*****************************************************************************/
int HD_Rasco_SO2000_RS232::HandlerGetJamNumber(char* jamvalue)
{
  return 0;
}


/*****************************************************************************
* *** HandlerGetTotalPartsTested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_Rasco_SO2000_RS232::HandlerGetTotalPartsTested(boolean expect_no_response)
{
  return 0;
}

/*****************************************************************************
* *** HandlerGetTotalPartsUntested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_Rasco_SO2000_RS232::HandlerGetTotalPartsUntested(boolean expect_no_response)
{
    return 0;
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_Rasco_SO2000_RS232::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
  return 0;
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for MT9918, look for "TEMPERATURE MODE" in return string
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckTempEnabled()
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckStorageEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckStorageEnabled()
{
    return TRUE;
}



/*****************************************************************************
* *** HandlerCheckEmpty ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckEmpty(boolean endofsegment)
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckType ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckType()
{
  return TRUE;
}



/*****************************************************************************
* *** HandlerCheckDoors ***
*
*  DESCRIPTION: Returns TRUE if all doors closed, FALSE if any door open
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckDoors()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerGetSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_Rasco_SO2000_RS232::HandlerGetSiteMap()
{
    static char      response[HANDLERSTRSIZE] = "NO SITEMAP";
    return response;
}

/*****************************************************************************
* *** HandlerCheckSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckSiteMap(const char* savedmap, int numsites, boolean initstate)
{
  return TRUE;   // should this be set to false?
}

/*****************************************************************************
* *** HandlerCheckSiteMapCapability ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckSiteMapCapability()
{
  return FALSE;
}

/*****************************************************************************
* *** HandlerCheckSiteMapEarlyExit ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckSiteMapEarlyExit()
{
  return FALSE;
}


/*****************************************************************************
* *** HandlerChucksEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_Rasco_SO2000_RS232::HandlerChucksEnabled()
{
  return 0;
}

/*****************************************************************************
* *** HandlerBinReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler bins and total tested units
*****************************************************************************/
int HD_Rasco_SO2000_RS232::HandlerBinReadList(int *handlersummary, int totaltested)
{
  return 0;
}

/*****************************************************************************
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sorted units and total sorted units
*****************************************************************************/
int HD_Rasco_SO2000_RS232::HandlerSortReadList(int *handlersummary, int totaltested)
{
  return 0;
}

/*****************************************************************************
* *** HandlerBinCompareTester ***
*
*  DESCRIPTION:
*    Compare handler bins with tester bins and fail if counts don't match
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerBinCompareTester(int totaltested, int* testerbins, char* failstr)
{
  return FALSE;  // Did not see a command to collect bins from handler
}

/*****************************************************************************
* *** HandlerSortCompareTester ***
*
*  DESCRIPTION:
*    Compare handler sorted bins with tester bins and fail if counts don't match
*    within a limit
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return FALSE;    // Did not see a command to collect bins from handler
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_Rasco_SO2000_RS232::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    strcpy(phandler_typeID, "Rasco_SO2000_RS232"); 
    strcpy(phandler_typeSWRev, "0.0");
}




/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_Rasco_SO2000_RS232::HandlerGetHandlerStatus(char *handlerstatusstr)
{
  return HANDLER_UNKNOWN_EVENT;
}



/*****************************************************************************
* *** HandlerReadSocketDelay ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_Rasco_SO2000_RS232::HandlerReadSocketDelay(int socketdelay)
{
}



/*****************************************************************************
* *** HandlerCheckWaitForInput ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_Rasco_SO2000_RS232::HandlerCheckWaitForInput()
{
}

/*****************************************************************************
* *** HandlerRedLight ***
*
*  DESCRIPTION:
*    Turn the handler red light on or off.
*    UNIMPLEMENTED.
*****************************************************************************/
void HD_Rasco_SO2000_RS232::HandlerRedLight(boolean onoff)
{
}

/*****************************************************************************
* *** HandlerGetPackageDimension
*
*  DESCRIPTION:
*****************************************************************************/
int HD_Rasco_SO2000_RS232::HandlerGetPackageDimension(int &DIMX, int &DIMY)
{
  return 0;
}

/*****************************************************************************
* *** HandlerGetBinsForSort gets the BINs assigned to each handler SORT category
*
*  DESCRIPTION:
*****************************************************************************/
void HD_Rasco_SO2000_RS232::HandlerGetBinsForSort(char sort, boolean *binarray)
{
}

/*****************************************************************************
* *** HandlerGetEnabledSites
*
*  DESCRIPTION: set the handler enabled sites array.
*****************************************************************************/
void  HD_Rasco_SO2000_RS232::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
{
}

/*****************************************************************************
* *** HandlerCheckSiteMapVerifyMode
*
*  DESCRIPTION: Read handler site mapping value and compare to expected value
*****************************************************************************/

boolean HD_Rasco_SO2000_RS232::HandlerCheckSiteMapVerifyMode()
{
    return TRUE;
}

/*****************************************************************************
* *** HandlerSetSiteMapVerifyMode
*
*  DESCRIPTION: Initialize handler for site mapping.
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerSetSiteMapVerifyMode(int verifycount)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerClearSiteMapVerifyMode()
*
*  DESCRIPTION: Turn off site map mode of handler
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerClearSiteMapVerifyMode()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerAutoZ
*
*  DESCRIPTION: Perform Auto Contactor Learning process
*****************************************************************************/
void HD_Rasco_SO2000_RS232::HandlerAutoZ(char* autozresult)
{
}

/*****************************************************************************
* *** HandlerSetGTRMode
*
*  DESCRIPTION:
*    Set up gonetoretest mode of handler if it exists
*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerSetGTRMode(boolean onoff)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckMinSWRev
*
*  DESCRIPTION: Chekcks the minimum S/W rev for handlers that need the check. 

*****************************************************************************/
boolean HD_Rasco_SO2000_RS232::HandlerCheckMinSWRev()
{
  return TRUE;
}

