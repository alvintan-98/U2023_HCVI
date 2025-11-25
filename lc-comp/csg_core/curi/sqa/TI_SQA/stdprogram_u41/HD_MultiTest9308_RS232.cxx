 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_MultiTest9308_RS232.cxx                
        VERSION NO.     : 1.22
        FILE CREATED    : 11/29/12 14:31:40
        PREVIOUS DELTA  : 11/15/12 11:01:31
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_MultiTest9308_RS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_MultiTest9308_RS232.cxx       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     05/19/10    Fix retract/insert all strtok loop   ***/
/***                            assignment to string bug             ***/
/***  dvo   1.3     06/07/10    Add hooks to manage GTR/GTS mode     ***/
/***  dvo   1.4     06/25/10    Remove HandlerGetJamNumber and use   ***/
/***                            standard version                     ***/
/***  dvo   1.5     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check; Add   ***/
/***                            HandlerSortReadList for special      ***/
/***                            MT bin reporting format              ***/
/***  dvo   1.6     08/03/10    Change HandlerInsertAllDevices loop  ***/
/***                            to retry insert command              ***/
/***  dvo   1.7     08/19/10    Fix intocontactor so it does not mess***/
/***                            up site management for SiteMapVerify;***/
/***                            Eliminate unsupported GTS calls; Set ***/
/***                            minimum handler s/w release to 6.0   ***/
/***  dvo   1.8     08/24/10    HandlerGetGTSString return empty     ***/
/***                            response                             ***/
/***  dvo   1.9     08/25/10    Fix CurrentDisableSiteCommandString  ***/
/***                            compile error                        ***/
/***  dvo   1.10    09/04/10    Do not send AQD or AQE without site  ***/
/***                            list; Do not verify handler command  ***/
/***                            in HandlerSetSiteMapVerifyMode       ***/
/***  dvo   1.11    09/11/10    Fix multiple MT9308 command bugs;    ***/
/***                            Add HandlerGetIOMediaType and        ***/
/***                            HandlerSetSpecialSetups              ***/
/***  dvo   1.12    09/14/10    Add HandlerCheckSiteMapUnitLimit     ***/
/***  dvo   1.13    09/14/10    Fix lastsitetries compile error      ***/
/***  dvo   1.14    09/15/10    Fix loop in HandlerAddOneSiteMapSite ***/
/***                            to include the last site number      ***/
/***  dvo   1.15    10/16/10    Change CQO to CQL for 4-site mapping ***/
/***  dvo   1.16    11/17/10    Add HandlerRedLight strings          ***/
/***  dvo   1.17    12/06/10    Add check for Parallel I/F OFF       ***/
/***  phb   1.18    09/19/11    Remove unused variables in Handler   ***/
/***                            GetTotalPartsUntested, HandlerGet    ***/
/***                            PackageDimension, HandlerClearSiteMap***/
/***                            VerifyMode, HandlerSetInitialSiteMap ***/
/***                            Sites and HandlerDisableSpecialStates***/
/***                            Fix flow control in HandlerCheckSite ***/
/***                            MapUnitLimit.                        ***/
/***  phb   1.19    11/04/11    Coverity fixes                       ***/
/***  dvo   1.20    03/02/12    Correct HandlerCheckSiteMapUnitLimit ***/
/***                            logic                                ***/
/***  dvo   1.21    11/15/12    Change priority of HandlerStatus bits***/
/***  dvo   1.22    11/15/12    Prioritize GTR status higher than JAM***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_MultiTest9308_RS232.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void LogError(const char * fmt, ...);
void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
boolean     OnHardware();
int         ParseMultiTestYieldString(const char *handlerstring, int *summary, int maxbin);
int         GetTotalHardBinArray(int *binarray);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_MultiTest9308_RS232::CRIT_JAM_STRS[256]  = {"H035E12","H035E13","H035E14","H035E23","H036E12","H036E13","H036E14","H036E23",\
                                                               "H037E12","H037E13","H037E14","H037E23","H038E12","H038E13","H038E14","H038E23",\
                                                               "H040E12","H040E14","" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_MultiTest9308_RS232::CORE_JAM_STRS[256]  = {"H035E12","H035E13","H035E14","H035E23","H036E12","H036E13","H036E14","H036E23",\
                                                               "H037E12","H037E13","H037E14","H037E23","H038E12","H038E13","H038E14","H038E23","" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_MultiTest9308_RS232::OUTP_JAM_STRS[256]  = {"H040E12","H040E14","" };

  // Local HandlerDriver variable to hold current Site Map Verification EnabledSites command string
    char HD_MultiTest9308_RS232::CurrentDisableSiteCommandString[HANDLERSTRSIZE];

HD_MultiTest9308_RS232::HD_MultiTest9308_RS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{
  strcpy(CurrentDisableSiteCommandString, "");
}


HD_MultiTest9308_RS232::~HD_MultiTest9308_RS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_MultiTest9308_RS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_MultiTest9308_RS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_MultiTest9308_RS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_MultiTest9308_RS232::HandlerGetSPCTypeString()
{
  return "MB";
}

const char* HD_MultiTest9308_RS232::HandlerTypeString()   // Used to compare with return string from handler for TestSPC rule check
{
  return "9308";
}

const char* HD_MultiTest9308_RS232::HandlerGetStartString()
{
  return "AW";
}

const char* HD_MultiTest9308_RS232::HandlerGetStopString()
{
  return "AX";
}

const char* HD_MultiTest9308_RS232::HandlerGetContactorSetPointString()
{
  return "CST";
}

const char* HD_MultiTest9308_RS232::HandlerSetContactorSetPointString()
{
  return "AA1";
}

const char* HD_MultiTest9308_RS232::HandlerGetContactorActualTempString()
{
  return "DF1";
}

const char* HD_MultiTest9308_RS232::HandlerGetHighGuardbandString()
{
  return "CSW";
}

const char* HD_MultiTest9308_RS232::HandlerGetLowGuardbandString()
{
  return "CSW";
}

const char* HD_MultiTest9308_RS232::HandlerSetHighGuardbandString()
{
  return "AB";
}

const char* HD_MultiTest9308_RS232::HandlerSetLowGuardbandString()
{
  return "AB";
}

const char* HD_MultiTest9308_RS232::HandlerGetSoakTimeString()
{
  return "CSSA";
}

const char* HD_MultiTest9308_RS232::HandlerSetSoakTimeString()
{
  return "AC";
}

const char* HD_MultiTest9308_RS232::HandlerGetIntocontactorString()    // On MT, just check to see if any sites are enabled
{
  return "CN";
}

const char* HD_MultiTest9308_RS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "1";
  char* onstate = "1";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_MultiTest9308_RS232::HandlerSetIntocontactorString(boolean onoff)    // On MT, must be followed by site list
{
  if (onoff) { return "AU"; }
  else       { return "AU"; }
}

boolean HD_MultiTest9308_RS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_MultiTest9308_RS232::HandlerGetYieldString()
{
  return "CZTPA";
}

const char* HD_MultiTest9308_RS232::HandlerClearYieldString()
{
  return "AZPY";
}

const char* HD_MultiTest9308_RS232::HandlerGetSortYieldString()
{
  return "CZSPA";
}

const char* HD_MultiTest9308_RS232::HandlerClearSortYieldString()
{
  return "AZPY";
}

const char* HD_MultiTest9308_RS232::HandlerGetAutoReprobeString()
{
  return "CSR";
}

const char* HD_MultiTest9308_RS232::HandlerRetractString()      // Needs site argument, must do one at a time
{
  return "BB";
}

const char* HD_MultiTest9308_RS232::HandlerInsertString()       // Needs site argument, must do one at a time
{
  return "BC";
}

const char* HD_MultiTest9308_RS232::HandlerGetJamNumberString()   // Returns <JAMID>_TEXTSTRING
{
  return "DD";
}

const char* HD_MultiTest9308_RS232::HandlerGetTempEnableString()
{
  return "CK";
}

const char* HD_MultiTest9308_RS232::HandlerGetStatusString()
{
  return "CKLD";
}

const char* HD_MultiTest9308_RS232::HandlerGetTypeString()
{
  return "CD";
}

const char* HD_MultiTest9308_RS232::HandlerGetSiteMapString()
{
  return "CQL";
}

const char* HD_MultiTest9308_RS232::HandlerGetNumSitesString()   
{
  return "CF";
}

const char* HD_MultiTest9308_RS232::HandlerGetIDString()         // Format is MULTITEST MT9308x, YYY... where YYY is HandlerID
{
  return "CD";
}

const char* HD_MultiTest9308_RS232::HandlerGetSWVersionString()  // Format is ....Vxx.yy, we want everything after the V
{
  return "CMA";
}

const char* HD_MultiTest9308_RS232::HandlerGetSocketDelayString()
{
  return "CSOT";
}

const char* HD_MultiTest9308_RS232::HandlerGetXDimString()
{
  return "";
}

const char* HD_MultiTest9308_RS232::HandlerGetYDimString()
{
  return "";
}

const char* HD_MultiTest9308_RS232::HandlerGetPkgString()
{
  return "";
}

const char* HD_MultiTest9308_RS232::HandlerGetGTRString()
{
  return "CZGTRC";
}

const char* HD_MultiTest9308_RS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_MultiTest9308_RS232::HandlerSetGTREnableString()
{
  return "AERE";
}

const char* HD_MultiTest9308_RS232::HandlerSetGTRDisableString()
{
  return "AERD";
}

const char* HD_MultiTest9308_RS232::HandlerGetGTREnableString()
{
  return "CZRE";
}

const char* HD_MultiTest9308_RS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_MultiTest9308_RS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return "ASTC3,0,0,0"; }
  else       { return "ASTC0,0,0,0"; }
}

const char* HD_MultiTest9308_RS232::HandlerGetSecurityLevelString()
{
  return "";
}

int HD_MultiTest9308_RS232::HandlerNumberContactorTempZones()
{
  return 1;
}

int HD_MultiTest9308_RS232::HandlerEmptyStatusCheckValue()
{
  return 4096;   // Bit 12, 2**12
}

int HD_MultiTest9308_RS232::HandlerDoorsStatusCheckValue()
{
  return 0;
}

int HD_MultiTest9308_RS232::GetMaxHandlerBin()
{
  return 31;
}

int HD_MultiTest9308_RS232::GetMaxLegalHardBin()
{
  return 30;
}

int HD_MultiTest9308_RS232::GetHandlerRetestBin()
{
  return 31;
}

const char* HD_MultiTest9308_RS232::GetPollForPartsQueryString()
{
  const char* qstr = "CEC";
  return qstr;
}

void HD_MultiTest9308_RS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 6;
  minor = 0;
}

int HD_MultiTest9308_RS232::HandlerOperatorSecurityLevelValue()
{
  return 10;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//


//
// MultiTest specific
//



//
//  Overrides of HandlerDriver
//

/*****************************************************************************
* *** GetMaxHandlerRule32LostUnitsAllowed ***
*
*  DESCRIPTION:
*****************************************************************************/

int HD_MultiTest9308_RS232::GetMaxHandlerRule32LostUnitsAllowed(int sqty)
{
  return 0;
}

/*****************************************************************************
* *** GetMaxHandlerRule10MissingUnitsAllowed ***
*
*  DESCRIPTION:
*****************************************************************************/

int HD_MultiTest9308_RS232::GetMaxHandlerRule10MissingUnitsAllowed()
{
  return 10;
}

/*****************************************************************************
* *** GetMaxHandlerRule28MissingUnitsAllowed ***
*
*  DESCRIPTION:
*****************************************************************************/

int HD_MultiTest9308_RS232::GetMaxHandlerRule28MissingUnitsAllowed()
{
  return 10;
}

/*                                                                                        */
/* These are overrides when necessary of handler communications functions.                */
/* Only needed when this handler is DIFFERENT from the standard code in HandlerDriver.cxx */
/*                                                                                        */


/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_MultiTest9308_RS232::HandlerGetPackage()
{
    static char  response[HANDLERSTRSIZE] = "";
    return response;
}


/*****************************************************************************
* *** HandlerSetIntocontactor ***
*
*  DESCRIPTION:
*    Function to Enable/Disable the handler contactor. Passing a "TRUE"
*    will DISABLE the contactor, "FALSE" will ENABLE the contactor.
*****************************************************************************/
boolean HD_MultiTest9308_RS232::HandlerSetIntocontactor(boolean disable)
{
    char inquiry[HANDLERSTRSIZE];
    static char enablesites[HANDLERSTRSIZE]= "1;2;3;4";      // Static so that we remember the enablesites
    boolean result = TRUE;
    if (disable)
    {
      HandlerQuery("CN", enablesites);   // Get the list of handler enabled sites if we are disabling
      if (strlen(enablesites) > 0)       // If any sites enabled, then disable them
      {
        sprintf(inquiry, "%s%s",  HandlerSetIntocontactorString(disable), enablesites);   // Disable all enabled sites
        HandlerSet(inquiry);
      }
    }
    else
    {    
      if (strlen(enablesites) > 0)                                     // If any sites were previously enabled, enable them again
      {
        sprintf(inquiry, "%s%s",  HandlerSetIntocontactorString(disable), enablesites);
        HandlerSet(inquiry);                                           // This enables all sites
        if (strlen(CurrentDisableSiteCommandString) > 0) 
        {
          HandlerSet(CurrentDisableSiteCommandString);                   // Now disable some sites if we are in SiteMapVerify process
        }
      }
    }

    HandlerSet(inquiry);
    if (disable)
        fprintf(stdout, "HANDLER CONTACTOR IS DISABLED. YOU MAY LOAD PARTS.\n");
    else
        fprintf(stdout, "HANDLER CONTACTOR IS ENABLED.\n");
    return result;
}


/*****************************************************************************
* *** HandlerCheckIntocontactor ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_MultiTest9308_RS232::HandlerCheckIntocontactor(boolean disable)
{
    char inquiry[HANDLERSTRSIZE];
    char       response[HANDLERSTRSIZE] = ""; 
    boolean result = TRUE;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetIntocontactorString(),sizeof(inquiry)-1);

    HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
    if (disable)
    {
      if (strlen(response) > 0) { result = FALSE; }         // Should be no sites enabled
    }
    else
    {
      if (strlen(response) == 0) { result = FALSE; }        // At least some sites should be enabled
    }
    return result;
}


/*****************************************************************************
* *** HandlerRetractAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_MultiTest9308_RS232::HandlerRetractAllDevices(int numloadedsites)
{
    char inquiry[HANDLERSTRSIZE];
    char response[HANDLERSTRSIZE];

    if (!OnHardware())
    {    fprintf(stdout,  "Retract all Devices will not work in Simulator\n");
        return FALSE;
    }
    HandlerQuery("CE", response);
    char* site = strtok(response, ";");
    while (site != NULL)                         // Cycle through all ready sites and open the socket
    {
      sprintf(inquiry, "%s%s", HandlerRetractString(), site);
      HandlerSet(inquiry);
      site = strtok(NULL, ";");
    }

    while(HandlerHasParts())
    {
      fprintf(stdout, "Waiting for all parts to be retracted.\n");
      sleep(1);
    }

    fprintf(stdout,  "Handler to Retract devices for MiniDiags/BoardCheck\n");
    return TRUE;
}


/*****************************************************************************
* *** HandlerInsertAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_MultiTest9308_RS232::HandlerInsertAllDevices(int numloadedsites, boolean programloaddone)
{
    char response[HANDLERSTRSIZE]= "";
    boolean HandlerInsertAllDevices_result = TRUE;
    char inquiry[HANDLERSTRSIZE];
    boolean done = FALSE;

    do
    {
      while (!(done = HandlerHasParts()))
      {
        HandlerQuery("^CE", response);               // Query if there are ready but retracted sites
        char* site = strtok(response, ";");
        while (site != NULL)                         // Cycle through all ready but open sites and close the socket
        {
          sprintf(inquiry, "%s%s", HandlerInsertString(), site);
          HandlerSet(inquiry);
          site = strtok(NULL, ";");
        }
        fprintf(stdout,  "Waiting for all devices to be inserted into the contactor.\n");
        sleep(1);
      }
    }  while (!done);

    fprintf(stdout,  "Handler to Insert device for test after MiniDiags/BoardCheck \n");
    return HandlerInsertAllDevices_result;
}


/*****************************************************************************
* *** HandlerGetTotalPartsTested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_MultiTest9308_RS232::HandlerGetTotalPartsTested(boolean expect_no_response)
{
    char    response[HANDLERSTRSIZE] = "";
    int     binarray[HANDLERBINSIZE]; 
    int     HandlerGetTotalPartsTested_result=0;
    zstr    command;
    command << HandlerGetYieldString();

    HandlerQuery(command, response, HANDLERSTRSIZE, expect_no_response);
    HandlerGetTotalPartsTested_result = ParseMultiTestYieldString (response, binarray, GetMaxHandlerBin());
    return HandlerGetTotalPartsTested_result;
}

/*****************************************************************************
* *** HandlerGetTotalPartsUntested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_MultiTest9308_RS232::HandlerGetTotalPartsUntested(boolean expect_no_response)
{
    char    response[HANDLERSTRSIZE] = "";
    int     binarray[HANDLERBINSIZE]; 
    zstr    command;
    command << HandlerGetYieldString();

    HandlerQuery(command, response, HANDLERSTRSIZE, expect_no_response);
    ParseMultiTestYieldString (response, binarray, GetMaxHandlerBin()+1); // +1 to get the UNTESTED parts on MT9308
    return binarray[32]; 
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_MultiTest9308_RS232::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
    char    response[HANDLERSTRSIZE] = "";
    int     binarray[HANDLERBINSIZE]; 
    int     HandlerGetTotalPartsSorted_result=0;
    zstr    command;
    command << HandlerGetSortYieldString();

    HandlerQuery(command, response, HANDLERSTRSIZE, expect_no_response);
    HandlerGetTotalPartsSorted_result = ParseMultiTestYieldString (response, binarray, GetMaxHandlerBin());
    return HandlerGetTotalPartsSorted_result;
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for MT9308, look for "TEMPERATURE MODE" in return string
*****************************************************************************/
boolean HD_MultiTest9308_RS232::HandlerCheckTempEnabled()
{
    char        response[HANDLERSTRSIZE] = "";
    boolean     result = TRUE;
    char        inquiry[HANDLERSTRSIZE] = "";

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetTempEnableString(),sizeof(inquiry)-1);
    if (HandlerCheckTemp(AMBIENT_TEMP))
    {
        return TRUE;
    }
    HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
    if (strstr(response,  "TEMPERATURE") == NULL)
    {
       result = FALSE;
    }
    fprintf(stdout,  "HandlerCheckTempEnabled test at setpoint returned %s\n", response);
    return result;
}


/*****************************************************************************
* *** HandlerCheckDoors ***
*
*  DESCRIPTION: Returns TRUE if all doors closed, FALSE if any door open
*****************************************************************************/
boolean HD_MultiTest9308_RS232::HandlerCheckDoors()
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerBinReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler bins and total tested units
*****************************************************************************/
int HD_MultiTest9308_RS232::HandlerBinReadList(int *handlersummary, int totaltested)
{
    const int MAXTRIES=2;
    int handlertotaltested=0;
    zstr command;
    char response[HANDLERSTRSIZE]="";
    command << HandlerGetYieldString();

    for (int ii = 1; ii <=MAXTRIES; ii++)                          // If total handler units not updated, try again
    {
      HandlerQuery(command, response, HANDLERSTRSIZE, (totaltested == 0) ? TRUE : FALSE);
      handlertotaltested = ParseMultiTestYieldString(response, handlersummary, GetMaxHandlerBin());
      if (handlertotaltested > 0) { break; }
      ms_sleep(100);
    }
    return handlertotaltested;
}

/*****************************************************************************
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sort bins and total sorted units
*****************************************************************************/
int HD_MultiTest9308_RS232::HandlerSortReadList(int *handlersummary, int totaltested)
{
    const int MAXTRIES=2;
    int handlertotaltested=0;
    zstr command;
    char response[HANDLERSTRSIZE]="";
    command << HandlerGetSortYieldString();

    for (int ii = 1; ii <=MAXTRIES; ii++)                          // If total handler units not updated, try again
    {
      HandlerQuery(command, response, HANDLERSTRSIZE, (totaltested == 0) ? TRUE : FALSE);
      handlertotaltested = ParseMultiTestYieldString(response, handlersummary, GetMaxHandlerBin());
      if (handlertotaltested > 0) { break; }
      ms_sleep(100);
    }
    return handlertotaltested;
}


/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_MultiTest9308_RS232::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    char response[HANDLERSTRSIZE] = ""; 
    char inquiry[HANDLERSTRSIZE] = ""; 
    char handlerid[HANDLERSTRSIZE]=""; 
    char handlerswrev[HANDLERSTRSIZE]="";
    char *handlerswptr;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetIDString(),sizeof(inquiry)-1);
    HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
    sscanf(response, "%*s%*s%s", handlerid);

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetSWVersionString(),sizeof(inquiry)-1);
    HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
    handlerswptr = strchr(response, 'V');
    if (handlerswptr != NULL)
    {
      memset(handlerswrev,0x00,sizeof(handlerswrev));
      strncpy(handlerswrev, handlerswptr,sizeof(handlerswrev)-1);
    }
    else
    {
      strcpy(handlerswrev, response);
      LogError("Unexpected MT9308 HandlerSWRev format %s", handlerswrev);
    }

    strcpy(phandler_typeID, handlerid); 
    strcpy(phandler_typeSWRev, handlerswrev);
}




/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_MultiTest9308_RS232::HandlerGetHandlerStatus(char *handlerstatusstr)
{
  long replyint;
  char replystring[HANDLERSTRSIZE] = {'\0'};
  char inquiry[HANDLERSTRSIZE];
  memset(inquiry,0x00,sizeof(inquiry));
  strncpy(inquiry, HandlerGetStatusString(),sizeof(inquiry)-1);
  TIOEEEventType HandlerGetHandlerStatus_result = HANDLER_UNKNOWN_EVENT;
  replyint = HandlerReadIntValue(inquiry);
  HandlerQuery(inquiry, replystring, HANDLERSTRSIZE, FALSE);
  if(strlen(replystring)==0) 
  {
    HandlerGetHandlerStatus_result = HANDLER_HANGUP;
  }
  else
  {
    replyint = atoi(replystring);
    if (replyint == 0)                     HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
    if (((replyint / 262144)  % 2) == 1)   HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
    if (((replyint / 1048576) % 2) == 1)   HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
    if (((replyint / 8388608) % 2) == 1)   HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
    if (((replyint / 16777216) % 2) == 1)  HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
    if (((replyint / 33554432) % 2) == 1)  HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
    if (((replyint / 64) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_INPUT_OFF_EVENT;
    if (((replyint / 16384) % 2) == 1)     HandlerGetHandlerStatus_result = HANDLER_INPUT_EMPTY_EVENT;
    if (((replyint / 4) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_INPUT_EMPTY_EVENT;
    if (((replyint / 524288) % 2) == 1)    HandlerGetHandlerStatus_result = HANDLER_LOADING_UNITS;
    if (((replyint / 4194304) % 2) == 1)   HandlerGetHandlerStatus_result = HANDLER_SORTING_UNITS;
    if (((replyint / 1) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_INITIALIZE;
    if (((replyint / 512) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT;
    if (((replyint / 8192) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT;
    if (((replyint / 2) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if (((replyint / 32768) % 2) == 1)     HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if (((replyint / 4096) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_EMPTY_EVENT;
    if (((replyint / 128) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_GUARDBAND_EVENT;
    if (((replyint / 1024) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_SOAK_EVENT;
    if (((replyint / 2048) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 65536) % 2) == 1)     HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 2097152) % 2) == 1)   HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 16) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 131072) % 2) == 1)    HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 256) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
    if (((replyint / 8) % 2) == 1)         HandlerGetHandlerStatus_result = GONE_TO_RETEST_FULL_EVENT;
  }
  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}



/*****************************************************************************
* *** HandlerGetPackageDimension
*
*  DESCRIPTION:
*****************************************************************************/
int HD_MultiTest9308_RS232::HandlerGetPackageDimension(int &DIMX, int &DIMY)
{
    return 0;
}

/*****************************************************************************
* *** HandlerGetEnabledSites
*
*  DESCRIPTION: set the handler enabled sites array.
*****************************************************************************/
void  HD_MultiTest9308_RS232::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
{
    char   response[HANDLERSTRSIZE] = ""; 
    char* sitestr;

    issitemaprfs = 1;
    handlernumsites = 1;
    numdisabledsites = 0;
    strcpy(enabledsites, "");

    HandlerQuery("CN", response);

    sitestr = strtok(response, ";");
    if (sitestr == NULL)
    {
      handlernumsites = 0;
      strcpy(enabledsites, "");
      return;
    }
    do
    {
      handlernumsites++;
      if (strlen(enabledsites) == 0) { strcpy(enabledsites, sitestr); }
      else                           { sprintf(enabledsites, "%s;%s", enabledsites, sitestr); }
      sitestr=strtok(NULL, ";");
    } while (sitestr != NULL);
    numdisabledsites = GetMaxHandlerSiteCapability() - handlernumsites;
}

/*****************************************************************************
* *** HandlerCheckSiteMapVerifyMode
*
*  DESCRIPTION: Read handler site mapping value and compare to expected value
*****************************************************************************/

boolean HD_MultiTest9308_RS232::HandlerCheckSiteMapVerifyMode()
{
    return sitemapverifymodestatus;
}

/*****************************************************************************
* *** HandlerSetSiteMapVerifyMode
*
*  DESCRIPTION: Initialize handler for site mapping.
*****************************************************************************/
boolean HD_MultiTest9308_RS232::HandlerSetSiteMapVerifyMode(int verifycount)
{
    char inquiry[HANDLERSTRSIZE];
    char response[HANDLERSTRSIZE];
    boolean cmdstatus;
    HandlerSet("@SVCE");
    HandlerSet("^AEFE");              // Set SAFE mode, no HandlerVerify needed
    strcpy(inquiry, "^CZFE");
    HandlerQuery(inquiry, response);   // Check SAFE mode response, no HandlerVerify needed
    if (atoi(response) == 1) 
    { 
      cmdstatus = TRUE;
    }
    else
    {
      cmdstatus = FALSE;
      LogError("HandlerSetSiteMapVerify failed: Send AEFE: Response to %s = %s", inquiry, response);
    }
    sitemapverifymodestatus = cmdstatus;
    return cmdstatus;
}

/*****************************************************************************
* *** HandlerClearSiteMapVerifyMode()
*
*  DESCRIPTION: Turn off site map mode of handler
*****************************************************************************/
boolean HD_MultiTest9308_RS232::HandlerClearSiteMapVerifyMode()
{
    char inquiry[HANDLERSTRSIZE];
    char response[HANDLERSTRSIZE];
    boolean cmdstatus;
    HandlerSet("@SVCO");
    HandlerSet("AEFD");             // Exit SAFE mode
    strcpy(inquiry,"CZFE");
    HandlerQuery(inquiry, response);
    if (atoi(response) == 0) 
    { 
      cmdstatus = TRUE;
    }
    else
    {
      cmdstatus = FALSE;
      LogError("HandlerClearSiteMapVerify failed: Expect 0 but Response to %s = %s", inquiry, response);
    }
    sitemapverifymodestatus = !cmdstatus;
    return cmdstatus;
}

void HD_MultiTest9308_RS232::HandlerSetInitialSiteMapSites(int* sitelist, int maxsitecount)
{

  char enablesites[HANDLERSTRSIZE] = "AU";
  for (int ii=1; ii<=maxsitecount; ii++)
  {
    if (sitelist[ii]) 
    {
      sprintf(enablesites, "%s%d", enablesites, ii);
      break;
    }
  }
  memset(CurrentDisableSiteCommandString,0x00,sizeof(CurrentDisableSiteCommandString));
  strncpy(CurrentDisableSiteCommandString, enablesites,sizeof(CurrentDisableSiteCommandString)-1);         // Save the command to set the current enable/disable site list
  HandlerSet(enablesites);
}

void HD_MultiTest9308_RS232::HandlerAddOneSiteMapSite(int* sitelist, int currsite, int maxsitecount)
{
  char inquiry[HANDLERSTRSIZE];

  strcpy(inquiry, "AU");
  for (int ii=1; ii<= maxsitecount; ii++)
  {
    if (sitelist[ii])
    {
      if (ii <= currsite)
      {
        sprintf(inquiry, "%s%d;", inquiry, ii);                   // Build up all previously checked sites
      }
      else                                                        // This adds one site
      {
        sprintf(inquiry, "%s%d", inquiry, ii);
        memset(CurrentDisableSiteCommandString,0x00,sizeof(CurrentDisableSiteCommandString)); 
        strncpy(CurrentDisableSiteCommandString, inquiry,sizeof(CurrentDisableSiteCommandString)-1);         // Save the command to set the current enable/disable site list
        HandlerSet(inquiry);
        break;                                                    // Add only one site, so break after this is done
      }
    }
  }
}

boolean HD_MultiTest9308_RS232::HandlerCheckSiteMapUnitLimit(int serialno, int enabledsites, int svcnum, int testedsites)
{
  static int lastsitetries = 0;
  boolean maxlimitstatus = FALSE;         // Initial state is that we are NOT at the end of the SVC sequence
  if (testedsites == enabledsites) 
  {
    lastsitetries++;
    if (lastsitetries > svcnum)          // Last site gets max SVCNUM tries to pass or change bins
    {
      maxlimitstatus =  TRUE;
    }
  }
  return maxlimitstatus;
}


/*****************************************************************************
* *** HandlerAutoZ
*
*  DESCRIPTION: Perform Auto Contactor Learning process
*****************************************************************************/
void HD_MultiTest9308_RS232::HandlerAutoZ(char* autozresult)
{
  HandlerOpUnsupported(TRUE, "HandlerAutoZ");
}

/*****************************************************************************
* *** HandlerGetIOMediaType
*
*  DESCRIPTION: Reads back the media type for handlers that can run different
*               IO media. Only a few handler types have this capability.
*
*****************************************************************************/
char* HD_MultiTest9308_RS232::HandlerGetIOMediaType()
{
  static char mediatype[20];
  char response[HANDLERSTRSIZE];
  HandlerQuery("CDN", response);
  if(strcmp(mediatype, "MM_MM") == 0)
  {
    strcpy(mediatype, "MM");
  }
  else if(strcmp(mediatype, "MM_TT") == 0)
  {
    strcpy(mediatype, "MT");
  }
  else if(strcmp(mediatype, "TT_MM") == 0)
  {
    strcpy(mediatype, "TM");
  }
  else if(strcmp(mediatype, "TT_TT") == 0)
  {
    strcpy(mediatype, "TT");
  }
  else
  {
    strcpy(mediatype, "");
  }
  return mediatype;
}

/*****************************************************************************
* *** HandlerSetSpecialSetups
*
*  DESCRIPTION: Any special handler setups that we force in the USP are done
*               here. Handler specific.  
*
*****************************************************************************/
void HD_MultiTest9308_RS232::HandlerSetSpecialSetups()
{
  HandlerSet("DZ0");
}

/*****************************************************************************
* *** HandlerCheckHandlerSetups
*
*  DESCRIPTION: Checks for all handler-specific mode or setup conditions required
*               by the USP. TRUE if all are OK, FALSE if any are wrong. Must 
*               provide screen output of errors so user can fix. 

*****************************************************************************/
boolean HD_MultiTest9308_RS232::HandlerCheckHandlerSetups()
{

  char response[HANDLERSTRSIZE];
  HandlerQuery(HandlerGetGTREnableString(), response);     // Check GTR state
  if (response[0] != '1')
  {
    HandlerSet(HandlerSetGTREnableString());              // Set GTR mode if necessary
    ms_sleep(100);
    HandlerQuery(HandlerGetGTREnableString(), response);  // Verify success            
    if (response[0] != '1')
    {
      fprintf(stdout, "Handler could not be put into GTR mode!\n");
      return FALSE;
    }
    else
    {
      HandlerQuery ("CZGTRC", response);
    }
  }
  HandlerQuery("CQP1", response);                       // Ensure parallel interface is disabled
  if (strstr(response, "ON"))                           // to avoid false BINs on MT9918
  {
    fprintf(stdout, "Handler PARALLEL INTERFACE is Enabled. Please disable.");
    return FALSE;
  }
  return TRUE;
}

/*****************************************************************************
* *** HandlerDisableSpecialStates
*
*  DESCRIPTION: Disables any special handler states like GTR and GTS that 
*               the USP may have initiated on the handler. 
*
*****************************************************************************/
boolean HD_MultiTest9308_RS232::HandlerDisableSpecialStates()
{
  if (!HandlerSetGTRMode(FALSE))
  {
    return FALSE;
  }
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckBinMixing
*
*  DESCRIPTION: Receives a list of BIN with GOOD/BAD assignment in program
*               for each BIN. Checks the Handler category groups to be sure 
*               no GOOD and BAD bins are mixed in a Handler Category. 

*****************************************************************************/
boolean HD_MultiTest9308_RS232::HandlerCheckBinMixing(boolean *passfailbinarray)
{
  return TRUE;
}

