 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Yokogawa_LT9900_RS232.cxx
	VERSION NO.     : 1.11
	FILE CREATED    : 11/29/12 14:31:41
	PREVIOUS DELTA  : 11/15/12 11:01:31
	SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Yokogawa_LT9900_RS232.cxx
	copyright          Texas Instruments, Inc.

 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_Yokogawa_LT9900_RS232.cxx     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  ags   1.2     02/17/11    Add LT9900 handler type              ***/
/***  ags   1.3     03/07/11    Fix hdlr s/w check; site map chk     ***/
/***  dvo   1.4     03/30/11    Update Minimum handler SWRev         ***/
/***  phb   1.5     09/19/11    Remove unused variables in HandlerGet***/
/***                            PackageDimension and HandlerSet      ***/
/***                            InitialSiteMapSites                  ***/
/***  dvo   1.6     10/18/11    Change calc for MaxRule32Lost        ***/
/***  phb   1.7     11/07/11    Coverity fixes                       ***/
/***  dvo   1.8     03/02/12    Correct HandlerCheckSiteMapUnitLimit ***/
/***                            logic                                ***/
/***  dvo   1.9     07/19/12    Correct code to read SW Version      ***/
/***  dvo   1.10    11/15/12    Change priority of HandlerStatus bits***/
/***  dvo   1.11    11/15/12    Prioritize GTR status higher than JAM***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_Yokogawa_LT9900_RS232.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void LogError(const char * fmt, ...);
void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
boolean     OnHardware();
int         ParseMultiTestYieldString(const char *handlerstring, int *summary, int maxbin);
int         GetTotalHardBinArray(int *binarray);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_Yokogawa_LT9900_RS232::CRIT_JAM_STRS[256]  = {"2706","3003","3103","3203","3303","3404",""};

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_Yokogawa_LT9900_RS232::CORE_JAM_STRS[256]  = {"2706","3003","3103","3203","3303","3404",""};

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_Yokogawa_LT9900_RS232::OUTP_JAM_STRS[256]  = { "" };

  // Local HandlerDriver variable to hold current Site Map Verification EnabledSites command string
    char HD_Yokogawa_LT9900_RS232::CurrentDisableSiteCommandString[HANDLERSTRSIZE];


HD_Yokogawa_LT9900_RS232::HD_Yokogawa_LT9900_RS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{

}


HD_Yokogawa_LT9900_RS232::~HD_Yokogawa_LT9900_RS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_Yokogawa_LT9900_RS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_Yokogawa_LT9900_RS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_Yokogawa_LT9900_RS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetSPCTypeString()
{
  return "YB";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerTypeString()   // Used to compare with return string from handler for TestSPC rule check
{
  return "LT9900";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetStartString()
{
  return "AE start";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetStopString()
{
  return "AE stop";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetContactorSetPointString()
{
  return "CZ all setpoint?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerSetContactorSetPointString()
{
  return "AE all setpoint";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetContactorActualTempString()
{
  return "CZ all masstemp?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetLowTempEnableString()
{
  return "CZ all cool?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetTempEnableString()
{
  return "CZ all heat?";
}

int HD_Yokogawa_LT9900_RS232::HandlerNumberContactorTempZones()
{
  return 3;
}


const char* HD_Yokogawa_LT9900_RS232::HandlerGetHighGuardbandString()
{
  return "CZ upperguardband?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetLowGuardbandString()
{
  return "CZ lowerguardband?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerSetHighGuardbandString()
{
  return "AE testsite guardband";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerSetLowGuardbandString()
{
  return "AE guardband";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetSoakTimeString()
{
  return "CZ soaktime?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerSetSoakTimeString()
{
  return "AE soaktime";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerDisableAllSitesString()   
{
  return "AE disablesite 1,2,3,4,5,6,7,8";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerDisableSiteString()   
{
  return "AE disablesite ";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetIntocontactorString()   
{
  return "CZ intocontactor?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "0";
  char* onstate = "1";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_Yokogawa_LT9900_RS232::HandlerSetIntocontactorString(boolean onoff) 
{
  if (onoff) { return "AE intocontactor on"; }
  else       { return "AE intocontactor off"; }
}

boolean HD_Yokogawa_LT9900_RS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return TRUE;
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetYieldString()
{
  return "CZ testerbin?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerClearYieldString()
{
  return "AE total yield 0";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetSortYieldString()
{
  return "CZ total yield?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerClearSortYieldString()
{
  return "AE total yield 0";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetAutoReprobeString()
{
  return "CZ autoreprobe?"; 
}

const char* HD_Yokogawa_LT9900_RS232::HandlerRetractString()      
{
  return "AE retract";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerInsertString()       
{
  return "AE contact";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetJamNumberString()   // Returns multiple <JAMID>'s "w,x,y,z"
{
  return "CZ jamnumber?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetStatusString()
{
  return "CZ status?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetTypeString()
{
  return "CZ id?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetSiteMapString()
{
  return "CZ sitemap?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetNumSitesString()   
{
  return ""; //N.A
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetIDString()         // Format is n VersionXX.XX.XX  where 'n' is HandlerID
{
  return "CZ which?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetSWVersionString()  // Format is 'n VersionXX.XX.XX'  where 'XX.X....' is HandlerID
{
  return "CZ which?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetSocketDelayString()
{
  return "CZ testdelay?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetXDimString()
{
  return ""; //N.A
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetYDimString()
{
  return ""; //N.A
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetPkgString()
{
  return "CZ pkg?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetGTRString()
{
  return "CZ gonetoretest?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetGTVRString()
{
  return "CZ gonetoVR?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetGTSString()
{
  return "CZ gts?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerSetGTREnableString()
{
  return "AE retestenable 1";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerSetGTRDisableString()
{
  return "AE retestenable 0";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetGTREnableString()
{
  return "CZ retestenable?";
}

const char* HD_Yokogawa_LT9900_RS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return ""; } // N.A
  else       { return ""; } // N.A
}

const char* HD_Yokogawa_LT9900_RS232::HandlerGetSecurityLevelString()
{
  //return "CZ seclevel?";
  return "";
}

int HD_Yokogawa_LT9900_RS232::HandlerEmptyStatusCheckValue()
{
  return 4096;   // Bit 12 high, Bit 14 low
}

int HD_Yokogawa_LT9900_RS232::HandlerDoorsStatusCheckValue()
{
  return 0; // N.A
}

int HD_Yokogawa_LT9900_RS232::GetMaxHandlerBin()
{
  return 17;
}

int HD_Yokogawa_LT9900_RS232::GetMaxLegalHardBin()
{
  return 15;
}

int HD_Yokogawa_LT9900_RS232::GetHandlerRetestBin()
{
  return GetMaxLegalHardBin() + 1;   // AMRIT's notes: Bin identifier is 'RT', not an integer, we will use MaxBin+1;
}

void HD_Yokogawa_LT9900_RS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 1;
  minor = 176;
}

int HD_Yokogawa_LT9900_RS232::HandlerOperatorSecurityLevelValue()
{
  return 1; 
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//
int HD_Yokogawa_LT9900_RS232::GetHandlerVisionBin()
{
  return GetMaxLegalHardBin()+2;                         // Use MaxLegalHardBin+1 for RETEST and +2 for Vision
}


//
// Yokogawa LT9900 specific
//



//
//  Overrides of HandlerDriver
//

/*****************************************************************************
* *** GetMaxHandlerRule32LostUnitsAllowed ***
*
*  DESCRIPTION:
*****************************************************************************/

int HD_Yokogawa_LT9900_RS232::GetMaxHandlerRule32LostUnitsAllowed(int sqty)
{
  if (sqty < 2500) return 13;
  return (int) (0.005*sqty + 0.5);   // Round 0.5% of sqty to nearest integer
}

/*****************************************************************************
* *** GetMaxHandlerRule10MissingUnitsAllowed ***
*
*  DESCRIPTION:
*****************************************************************************/

int HD_Yokogawa_LT9900_RS232::GetMaxHandlerRule10MissingUnitsAllowed()
{
  return 10;
}

/*****************************************************************************
* *** GetMaxHandlerRule28MissingUnitsAllowed ***
*
*  DESCRIPTION:
*****************************************************************************/

int HD_Yokogawa_LT9900_RS232::GetMaxHandlerRule28MissingUnitsAllowed()
{
  return 10;
}

/*                                                                                        */
/* These are overrides when necessary of handler communications functions.                */
/* Only needed when this handler is DIFFERENT from the standard code in HandlerDriver.cxx */
/*                                                                                        */

/*****************************************************************************
* *** HandlerAutomationCheck ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Yokogawa_LT9900_RS232::HandlerAutomationCheck()
{
    char  inquiry[HANDLERSTRSIZE];
    char  response[HANDLERSTRSIZE] = "";
    strcpy(inquiry, "CZ output atu?");
    HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
    fprintf(stdout,  "Checking Handler Automation %s\n", response);
    return (atoi(response) != 0) ? TRUE : FALSE;
}


/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_Yokogawa_LT9900_RS232::HandlerGetPackage()
{
    static char  response[HANDLERSTRSIZE] = "";
    return response;
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_Yokogawa_LT9900_RS232::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    char response[HANDLERSTRSIZE] = ""; 
    char inquiry[HANDLERSTRSIZE] = ""; 
    char handlerid[HANDLERSTRSIZE]=""; 
    char handlerswrev[HANDLERSTRSIZE]="";

    strncpy(inquiry, HandlerGetIDString(),sizeof(inquiry)-1);
    HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
    // 21 Version LT9900-1.174
    sscanf(response, "%s%*s%s", handlerid, handlerswrev);
    char* strptr = strtok(handlerswrev, "-");
    if (strptr != NULL)
    {
      strncpy(handlerswrev, strptr,sizeof(handlerswrev)-1); 
    }

    strcpy(phandler_typeID, handlerid); 
    strcpy(phandler_typeSWRev, handlerswrev);
}

/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_Yokogawa_LT9900_RS232::HandlerGetHandlerStatus(char *handlerstatusstr)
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
    if (((replyint / 8192) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
    if (((replyint / 64) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_INPUT_OFF_EVENT;
    if (((replyint / 32) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_SORT_OFF_EVENT;
    if (((replyint / 4) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_INPUT_EMPTY_EVENT;
    if (((replyint / 16384) % 2) == 1)     HandlerGetHandlerStatus_result = HANDLER_LOADING_UNITS;
    if (((replyint / 32768) % 2) == 1)     HandlerGetHandlerStatus_result = HANDLER_SORTING_UNITS;
    if (((replyint / 512) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT;
    if (((replyint / 2) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if ((((replyint / 4096) % 2) == 1) &&
       (((replyint / 16384) % 2) == 0))    HandlerGetHandlerStatus_result = HANDLER_EMPTY_EVENT;
    if (((replyint / 128) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_GUARDBAND_EVENT;
    if (((replyint / 1024) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_SOAK_EVENT;
    if (((replyint / 2048) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 16) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 256) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
    if (((replyint / 8) % 2) == 1)         HandlerGetHandlerStatus_result = GONE_TO_RETEST_FULL_EVENT;
    if (((replyint / 1) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_INITIALIZE;
  }
  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}

/*****************************************************************************
* *** HandlerGetPackageDimension
*
*  DESCRIPTION:
*****************************************************************************/
int HD_Yokogawa_LT9900_RS232::HandlerGetPackageDimension(int &DIMX, int &DIMY)
{
    return 0;
}

/*****************************************************************************
* *** HandlerGetEnabledSites
*
*  DESCRIPTION: set the handler enabled sites array.
*****************************************************************************/
void  HD_Yokogawa_LT9900_RS232::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
{
    char   response[HANDLERSTRSIZE] = "";
    char* sitestr;

    issitemaprfs = 1;
    handlernumsites = 0;
    numdisabledsites = 0;
    strcpy(enabledsites, "");

    HandlerQuery("CZ enablesite?", response);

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

boolean HD_Yokogawa_LT9900_RS232::HandlerCheckSiteMapVerifyMode()
{
    return sitemapverifymodestatus;
}

/*****************************************************************************
* *** HandlerSetSiteMapVerifyMode
*
*  DESCRIPTION: Initialize handler for site mapping.
*****************************************************************************/
boolean HD_Yokogawa_LT9900_RS232::HandlerSetSiteMapVerifyMode(int verifycount)
{
    sitemapverifymodestatus = TRUE;
    return TRUE;
}

/*****************************************************************************
* *** HandlerClearSiteMapVerifyMode()
*
*  DESCRIPTION: Turn off site map mode of handler
*****************************************************************************/
boolean HD_Yokogawa_LT9900_RS232::HandlerClearSiteMapVerifyMode()
{
    return TRUE;
}

void HD_Yokogawa_LT9900_RS232::HandlerSetInitialSiteMapSites(int* sitelist, int maxsitecount)
{
  boolean foundfirstsite = FALSE;

  char disablesites[HANDLERSTRSIZE] = "AE disablesite ";
  for (int ii=1; ii<=maxsitecount; ii++)
  {
    if (sitelist[ii])
    {
      if (!foundfirstsite)
      {
        foundfirstsite = TRUE;               // Skip first site, leave it enabled
      }
      else
      {
        sprintf(disablesites, "%s%d", disablesites, ii);
        if (ii < maxsitecount)
        {
          strcat(disablesites, ",");         // Tack on the semicolon unless it is last unit
        }
      }
    }
  }
  strcpy(CurrentDisableSiteCommandString, disablesites);         // Save the command to set the current enable/disable site list
  HandlerSet(disablesites);
}

void HD_Yokogawa_LT9900_RS232::HandlerAddOneSiteMapSite(int* sitelist, int currsite, int maxsitecount)
{
  char inquiry[HANDLERSTRSIZE];

  for (int ii=1; ii<= maxsitecount; ii++)
  {
    if ((ii > currsite) && sitelist[ii])
    {
      sprintf(inquiry, "AE enablesite %d", ii);
      HandlerSet(inquiry);
      break;                            // Add only one site, so break after this is done
    }
  }
}

boolean HD_Yokogawa_LT9900_RS232::HandlerCheckSiteMapUnitLimit(int serialno, int enabledsites, int svcnum, int testedsites)
{
  static int lastsitetries = 0;
  boolean maxlimitstatus = FALSE;         // Initial state is that we are NOT at the end of the SVC sequence
  if (testedsites == enabledsites) 
  {
    lastsitetries++;
    if (lastsitetries >= svcnum)          // Last site gets max SVCNUM tries to pass or change bins
    {
      maxlimitstatus = TRUE;
    }
  }
  return maxlimitstatus;
}


/*****************************************************************************
* *** HandlerAutoZ
*
*  DESCRIPTION: Perform Auto Contactor Learning process
*****************************************************************************/
void HD_Yokogawa_LT9900_RS232::HandlerAutoZ(char* autozresult)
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
char* HD_Yokogawa_LT9900_RS232::HandlerGetIOMediaType()
{
  static char mediatype[20];
  char response[HANDLERSTRSIZE];
  HandlerQuery("CZ id?", response);
  if(strstr(mediatype, "mm_to_mm") != 0)
  {
    strcpy(mediatype, "MM");
  }
  else if(strstr(mediatype, "mm_to_tt") != 0)
  {
    strcpy(mediatype, "MT");
  }
  else if(strstr(mediatype, "tt_to_mm") != 0)
  {
    strcpy(mediatype, "TM");
  }
  else if(strstr(mediatype, "tt_to_tt") != 0)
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
void HD_Yokogawa_LT9900_RS232::HandlerSetSpecialSetups()
{
}

/*****************************************************************************
* *** HandlerCheckHandlerSetups
*
*  DESCRIPTION: Checks for all handler-specific mode or setup conditions required
*               by the USP. TRUE if all are OK, FALSE if any are wrong. Must 
*               provide screen output of errors so user can fix. 

*****************************************************************************/
boolean HD_Yokogawa_LT9900_RS232::HandlerCheckHandlerSetups()
{
  char response[HANDLERSTRSIZE];

  HandlerQuery("CZ lotuse?", response);
  if (response[0] != '0')
  {
    fprintf(stdout, "Handler must NOT be set up to expect lot information\n");
    return FALSE;
  }

  HandlerQuery(HandlerGetGTREnableString(), response);             // Check GTR state
  if (response[0] != '1')
  {
    HandlerSet(HandlerSetGTREnableString());                      // Set GTR mode if necessary
    ms_sleep(100);
    HandlerQuery(HandlerGetGTREnableString(), response);          // Verify success            
    if (response[0] != '1')
    {
      fprintf(stdout, "Handler could not be put into GTR mode!\n");
      return FALSE;
    }
    else
    {
      HandlerQuery (HandlerGetGTRString(), response);
    }
  }

  HandlerQuery("CZ gtsenable?", response);                     // Check GTR state
  if (response[0] != '1')
  {
    HandlerSet("AE gtsenable 1");                               // Set GTR mode if necessary
    ms_sleep(100);
    HandlerQuery("CZ gtsenable?", response);                   // Verify success            
    if (response[0] != '1')
    {
      fprintf(stdout, "Handler could not be put into GTS mode!\n");
      return FALSE;
    }
    else
    {
      HandlerQuery ("CZ gts?", response);
    }
  }
  HandlerSet("AE gonetoretest 0");
  HandlerSet("AE gonetoVR 0");
  HandlerSet("AE gts 0");
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckBinMixing
*
*  DESCRIPTION: Receives a list of BIN with GOOD/BAD assignment in program
*               for each BIN. Checks the Handler category groups to be sure 
*               no GOOD and BAD bins are mixed in a Handler Category. 

*****************************************************************************/
boolean HD_Yokogawa_LT9900_RS232::HandlerCheckBinMixing(boolean *passfailbinarray)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerDisableSpecialStates
*
*  DESCRIPTION: Disables any special handler states like GTR and GTS that 
*               the USP may have initiated on the handler. 
*
*****************************************************************************/
boolean HD_Yokogawa_LT9900_RS232::HandlerDisableSpecialStates()
{
  char response[HANDLERSTRSIZE];
  if (!HandlerSetGTRMode(FALSE))
  {
    return FALSE;
  }
  HandlerQuery("CZ gtsenable?", response);              // Check GTS state           
  if (response[0] != '1')	                                                     
  {				                                                     
    HandlerSet("AE gtsenable 0");	                // Set GTS mode if necessary 
    ms_sleep(100);		                                                     
    HandlerQuery("CZ gtsenable?", response);            // Verify success            
    if (response[0] == '1')
    {
      fprintf(stdout, "Handler could not be removed from GTS mode!\n");
      return FALSE;
    }
  }
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckEmpty ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Yokogawa_LT9900_RS232::HandlerCheckEmpty(boolean endofsegment)
{
    char    replyhandlerstring[HANDLERSTRSIZE] = "";
    char    inquiry[HANDLERSTRSIZE] = "";
    int     replyint;
    boolean HandlerCheckEmpty_result = FALSE;
    strncpy(inquiry, HandlerGetStatusString(),sizeof(inquiry)-1);
    HandlerQuery(inquiry, replyhandlerstring, HANDLERSTRSIZE, FALSE);
    replyint = atoi(replyhandlerstring);
    // bit 12 high, bit 14 low
    if ((((replyint / HandlerEmptyStatusCheckValue()) % 2) == 1) && (((replyint / 16384) % 2) == 0))
    {
       HandlerCheckEmpty_result = TRUE;
    }
    return HandlerCheckEmpty_result;
}


/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for MT9918, look for "TEMPERATURE MODE" in return string
*****************************************************************************/
boolean HD_Yokogawa_LT9900_RS232::HandlerCheckTempEnabled()
{
    char        response[HANDLERSTRSIZE] = "";
    boolean     result = TRUE;
    char        inquiry[HANDLERSTRSIZE] = "";

    strncpy(inquiry, HandlerGetTempEnableString(),sizeof(inquiry)-1);
    if (HandlerCheckTemp(AMBIENT_TEMP))
    {
        return TRUE;
    }
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      if (*response == '0')
      {
         result = FALSE;
      }
      fprintf(stdout,  "HandlerCheckTempEnabled controller enabled returned %s\n", response);
    } else 
    strncpy(inquiry, HandlerGetLowTempEnableString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      if (*response == '0')
      {
         result = FALSE;
      }
      fprintf(stdout,  "HandlerCheckLowTempEnabled controller enabled returned %s\n", response);
    }
    return result;
}

