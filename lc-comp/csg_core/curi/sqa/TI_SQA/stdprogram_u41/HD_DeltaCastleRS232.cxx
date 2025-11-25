 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_DeltaCastleRS232.cxx                
        VERSION NO.     : 1.22
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 11/15/12 09:52:24
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_DeltaCastleRS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_DeltaCastleRS232.cxx          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     05/19/10    Change HandlerQuery to HandlerSet    ***/
/***                            in CheckHandlerSetups                ***/
/***  dvo   1.3     06/03/10    Add support for managing GTR mode    ***/
/***  dvo   1.4     06/07/10    Add HandlerDisableSpecialStates      ***/
/***  dvo   1.5     06/07/10    Use predefined string for GTREnable  ***/
/***  dvo   1.6     08/09/10    Fix carriage return characters in    ***/
/***                            AUTORESCREEN warning                 ***/
/***  dvo   1.7     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check        ***/
/***  dvo   1.8     11/17/10    Disable all GTR functions for Castle ***/
/***  dvo   1.9     03/30/11    Update minimum handler sw rev        ***/
/***  dvo   1.10    05/03/11    Do not check guardbands at ambient   ***/
/***  dvo   1.11    05/16/11    Remove jam # 5.29 from Critical and  ***/
/***                            Core list. This requires that the    ***/
/***                            Castle Minimum SW Rev must be at 3.14***/
/***                            which is checked in TestSPC Rule 2E  ***/
/***  dvo   1.12    06/23/11    Correct HandlerGetNumSitesString     ***/
/***  dvo   1.13    06/30/11    Turn off SiteMapEarlyExit on Castle  ***/
/***  dvo   1.14    09/14/11    Move jams 3.17, 3.61, 3.62, 3.63,    ***/
/***                            3.64 and 5.29 from Critical to Door  ***/
/***                            Open; Remove jam 6.2 from Door Open; ***/
/***                            Add some missing Castle jam codes    ***/
/***  dvo   1.15    09/15/11    Reinstate jams 3.17, 3.61, 3.62,     ***/
/***                            3.63, 3.64 on Critical list          ***/
/***  phb   1.16    09/19/11    Remove unused variables in Handler   ***/
/***                            CheckHighGuard, HandlerCheckLowGuard ***/
/***                            HandlerGetTotalPartsSorted, Handler  ***/
/***                            GetBinsForSort and HandlerStartAuto  ***/
/***                            Rescreen                             ***/
/***  dvo   1.17    10/25/11    Reduce "CZ status?" calls in         ***/
/***                            HandlerCheckDoors                    ***/
/***  phb   1.18    11/04/11    Coveriyt fixes                       ***/
/***  dvo   1.19    07/12/12    Add 5.29 into CORE Door Open list    ***/
/***  dvo   1.20    07/19/12    Add Castle-specific code for SW Ver  ***/
/***  phb   1.21    10/02/12    Fix ReadID code to parse version     ***/
/***                            correctly                            ***/
/***  dvo   1.22    11/15/12    Change priority of HandlerStatus bits***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_DeltaCastleRS232.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_DeltaCastleRS232::CRIT_JAM_STRS[256]  = { "3.17","3.3","3.34","3.48","3.61","3.62","3.63","3.64",\
                                                             "3.78","3.79","4.1","4.24","4.29","5.14","5.16","5.32","5.33","5.47","" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_DeltaCastleRS232::CORE_JAM_STRS[256]  = { "5.1","5.2","5.3","5.5","5.6","5.7","5.8","5.9","5.10","5.11","5.12","5.13","5.15",\
                                                             "5.21","5.22","5.23","5.24","5.25","5.26","5.27","5.28","5.36","5.37","5.38",\
                                                             "5.14","5.16","5.29","5.32","5.33","" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_DeltaCastleRS232::OUTP_JAM_STRS[256]  = { "3.1","3.3","3.8","3.10","3.11","3.12","3.15","3.17","3.18","3.20","3.23","3.26","3.27",\
                                                             "3.28","3.31","3.32","3.34","3.42","3.43","3.44","3.45","3.46","3.48","3.51","3.53",\
                                                             "3.55","3.57","3.58","3.59","3.60","3.61","3.62","3.63","3.64","3.66","3.70","3.71",\
                                                             "3.74","3.75","3.78","3.79","4.1","4.10","4.11","4.12","4.13","4.15","4.17","4.24",\
                                                             "4.29","4.30","4.33","4.34","4.35","4.36","5.47",\
                                                             "6.3","6.4","6.5","6.6","6.7","6.16","6.17","6.18","6.19","6.20","6.22",\
                                                             "6.23","6.24","6.25","6.26","6.27","6.28","6.48","6.49","6.50","6.51","6.52","6.56",\
                                                             "6.57","6.59","6.60","6.61","6.75","6.76","" };



HD_DeltaCastleRS232::HD_DeltaCastleRS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_DeltaCastleRS232::~HD_DeltaCastleRS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_DeltaCastleRS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_DeltaCastleRS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_DeltaCastleRS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_DeltaCastleRS232::HandlerGetSPCTypeString()
{
  return "DC";
}

const char* HD_DeltaCastleRS232::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "Castle";
}

const char* HD_DeltaCastleRS232::HandlerGetStartString()
{
  return "AE start";
}

const char* HD_DeltaCastleRS232::HandlerGetStopString()
{
  return "AE stop";
}

const char* HD_DeltaCastleRS232::HandlerGetContactorSetPointString()
{
  return "CZ zone3 setpoint?";
}

const char* HD_DeltaCastleRS232::HandlerSetContactorSetPointString()
{
  return "AE all setpoint";
}

const char* HD_DeltaCastleRS232::HandlerGetContactorActualTempString()
{
  return "CZ zone3 masstemp?";
}

const char* HD_DeltaCastleRS232::HandlerGetHighGuardbandString()
{
  return "CZ zone3 upperguardband?";
}

const char* HD_DeltaCastleRS232::HandlerGetLowGuardbandString()
{
  return "CZ zone3 lowerguardband?";
}

const char* HD_DeltaCastleRS232::HandlerSetHighGuardbandString()
{
  return "AE all guardband";
}

const char* HD_DeltaCastleRS232::HandlerSetLowGuardbandString()
{
  return "AE all guardband";
}

const char* HD_DeltaCastleRS232::HandlerGetSoakTimeString()
{
  return "CZ soaktime?";
}

const char* HD_DeltaCastleRS232::HandlerSetSoakTimeString()
{
  return "AE soaktime";
}

const char* HD_DeltaCastleRS232::HandlerGetIntocontactorString()
{
  return "CZ intocontactor?";
}

const char* HD_DeltaCastleRS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "off";
  char* onstate = "on";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_DeltaCastleRS232::HandlerSetIntocontactorString(boolean onoff)
{
  if (onoff) { return "AE intocontactor on"; }
  else       { return "AE intocontactor off"; }
}

boolean HD_DeltaCastleRS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_DeltaCastleRS232::HandlerGetYieldString()
{
  return "CZ total yield?";
}

const char* HD_DeltaCastleRS232::HandlerClearYieldString()
{
  return "AE total yield 0";
}

const char* HD_DeltaCastleRS232::HandlerGetSortYieldString()    
{
  return "";
}

const char* HD_DeltaCastleRS232::HandlerClearSortYieldString()
{
  return "AE total yield 0";
}

const char* HD_DeltaCastleRS232::HandlerGetAutoReprobeString()
{
  return "CZ mask autoreprobe?";
}

const char* HD_DeltaCastleRS232::HandlerRetractString()
{
  return "AE retract";
}

const char* HD_DeltaCastleRS232::HandlerInsertString()
{
  return "AE contact";
}

const char* HD_DeltaCastleRS232::HandlerGetJamNumberString()
{
  return "CZ jamnumber?";
}

const char* HD_DeltaCastleRS232::HandlerGetTempEnableString()
{
  return "CZ tempcontrol?";
}

const char* HD_DeltaCastleRS232::HandlerGetStatusString()
{
  return "CZ status?";
}

const char* HD_DeltaCastleRS232::HandlerGetTypeString()
{
  return "CZ id?";
}

const char* HD_DeltaCastleRS232::HandlerGetSiteMapString()
{
  return "CZ sm?";
}

const char* HD_DeltaCastleRS232::HandlerGetNumSitesString()
{
  return "CZ numtestsites?";
}

const char* HD_DeltaCastleRS232::HandlerGetIDString()
{
  return "CZ which?";
}

const char* HD_DeltaCastleRS232::HandlerGetSWVersionString()
{
  return "CZ version?";
}

const char* HD_DeltaCastleRS232::HandlerGetSocketDelayString()
{
  return "CZ tde?";
}

const char* HD_DeltaCastleRS232::HandlerGetXDimString()
{
  return "CZ x maintraypitch?";
}

const char* HD_DeltaCastleRS232::HandlerGetYDimString()
{
  return "CZ y maintraypitch?";
}

const char* HD_DeltaCastleRS232::HandlerGetPkgString()
{

return "";
}

const char* HD_DeltaCastleRS232::HandlerGetGTRString()
{
  return "";
}

const char* HD_DeltaCastleRS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_DeltaCastleRS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_DeltaCastleRS232::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_DeltaCastleRS232::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_DeltaCastleRS232::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_DeltaCastleRS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return "AE red mle on"; }
  else       { return "AE red mle off"; }
}

const char* HD_DeltaCastleRS232::HandlerGetSecurityLevelString()
{
  return "CZ pse?";
}

int HD_DeltaCastleRS232::HandlerNumberContactorTempZones()
{
  return 1;
}

int HD_DeltaCastleRS232::HandlerEmptyStatusCheckValue()
{
  return 4;
}

int HD_DeltaCastleRS232::HandlerDoorsStatusCheckValue()
{
  return 2048;
}

int HD_DeltaCastleRS232::GetMaxHandlerBin()
{
  return 99;
}

int HD_DeltaCastleRS232::GetMaxLegalHardBin()
{
  return 99;
}

int HD_DeltaCastleRS232::GetHandlerRetestBin()
{
  return 0;
}

void HD_DeltaCastleRS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 3;
  minor = 14;
}

int HD_DeltaCastleRS232::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

//
// Castle specific
//



/*****************************************************************************
* *** GetCastlePlatformForBin
*
*  DESCRIPTION: This routine expects a HardBin and returns a single alphanumeric
*               character for the Castle platform that the BIN is assigned to. 
*               In the case where the BIN is not assigned to any platform, the
*               character '0' is returned. 
*****************************************************************************/

char HD_DeltaCastleRS232::GetCastlePlatformForBin(int hardbin)
{
  char response[HANDLERSTRSIZE] = "";
  char query[HANDLERSTRSIZE];
  char curr_sort_category;

  for (int ii=0; ii<=7; ii++)
  {
    curr_sort_category = 'a'+ii;                            // Looping from a to h
    sprintf(query, "CZ %c category?", curr_sort_category);
    ms_sleep(20);
    HandlerQuery(query, response);
    if (atoi(response) == hardbin)                          // If the platform category matches the bin
    {                                                       // then return this platform ID character
      return curr_sort_category;
    }
  }
  return '0';                                               // If no match found, then it is defaulted to RETEST
}


/*                                                                                        */
/* These are overrides when necessary of handler communications functions.                */
/* Only needed when this handler is DIFFERENT from the standard code in HandlerDriver.cxx */
/*                                                                                        */


/*****************************************************************************
* *** HandlerCheckSRQMask ***
*
*  DESCRIPTION:
*    check SRQ mask for corruption
*****************************************************************************/
boolean HD_DeltaCastleRS232::HandlerCheckSRQMask(int expect)
{
    const char  *inquiry = "CZ sqm?";
    char         response[HANDLERSTRSIZE] = "";
    HandlerQuery(inquiry, response);
    int actual = atoi(response);
    return (actual == expect) ? TRUE : FALSE;
}



/*****************************************************************************
* *** HandlerSetSRQMask ***
*
*  DESCRIPTION:
*    Procedure to write SRQ mask if it gets corrupted
*****************************************************************************/
boolean HD_DeltaCastleRS232::HandlerSetSRQMask()
{
    const char      *inquiry = "", *setvalue = "";
    zstr            command;
    char            response[HANDLERSTRSIZE] = "";
    setvalue = "159";
    command  << "AE sqm " << setvalue;
    inquiry  = "CZ sqm?";
    HandlerSet(command);
    HandlerQuery(inquiry, response);
    return (strcmp(response, setvalue) == 0) ? TRUE : FALSE;
}

/*****************************************************************************
* *** HandlerSRQByte ***
*
*  DESCRIPTION:
*    Queries the current handler Service Request byte value.
*****************************************************************************/
int HD_DeltaCastleRS232::HandlerSRQByte(int default_val)
{
    const char  *inquiry = "";
    char        result[HANDLERSTRSIZE] = "";
    int            value;
    inquiry = "CZ sqb?";
    HandlerQuery(inquiry, result);
    value = atoi(result);
    fprintf(stdout,  "Handler SRQ Byte is %d\n", value);
    return value;
}



/*****************************************************************************
* *** HandlerLotStart ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_DeltaCastleRS232::HandlerLotStart(TIScreenType screentype, const char* smslotnum)
{
  if (screentype == RESCREEN_AFTER_LOT_CLOSE)
  {
    HandlerClearAutoRescreenCategories();   // Runs for Castle only, so that on RR seg units go to right tray
  }
}

/*****************************************************************************
* *** HandlerCheckTempSetPoint ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_DeltaCastleRS232::HandlerCheckTempSetPoint(int testtempvalue)
{
    char inquiry[HANDLERSTRSIZE];
    int handlertemp;
    boolean alltempsOK = TRUE;
    for (int ii=1; ii<=3; ii++)
    {
      sprintf(inquiry, "CZ zone%d setpoint?", ii);
      handlertemp = HandlerReadIntValue(inquiry);
      fprintf(stdout,  "Program Temperature Set to: %d degrees\n", testtempvalue);
      fprintf(stdout,  "Handler Zone %d Set to: %d degrees\n", ii, handlertemp);
      if (testtempvalue != handlertemp)
      { 
        alltempsOK = FALSE;
      }
    }
    return alltempsOK;
}


/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_DeltaCastleRS232::HandlerGetPackage()
{
    static char  response[HANDLERSTRSIZE] = "";
    return response;
}


/*****************************************************************************
* *** HandlerCheckHighGuard ***
*
*  DESCRIPTION: 
*****************************************************************************/
boolean HD_DeltaCastleRS232::HandlerCheckHighGuard(int temperature)
{
  int temp;
  char inquiry[HANDLERSTRSIZE];
  boolean alltempsOK = TRUE;


  if (HandlerCheckTemp(AMBIENT_TEMP))
  {
      fprintf(stdout,  "HandlerTemp Set to 25C-No need to check High Guardband.\n");
      return TRUE;
  }
  for (int ii=1; ii<=3; ii++)
  {
    sprintf(inquiry, "CZ zone%d upperguardband?", ii);
    temp = HandlerReadIntValue(inquiry);
    fprintf(stdout,  "Program Guardband Set to: %d degrees\n", temperature);
    fprintf(stdout,  "Handler Zone %d Set to: %d degrees\n", ii, temp);
    if (temperature != temp)
    { 
      alltempsOK = FALSE;
    }
  }
  return alltempsOK;
}

/*****************************************************************************
* *** HandlerCheckLowGuard ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_DeltaCastleRS232::HandlerCheckLowGuard(int temperature)
{
  int temp;
  char inquiry[HANDLERSTRSIZE];
  boolean alltempsOK = TRUE;

  if (HandlerCheckTemp(AMBIENT_TEMP))
  {
      fprintf(stdout,  "HandlerTemp Set to 25C-No need to check Low Guardband.\n");
      return TRUE;
  }
  for (int ii=1; ii<=3; ii++)
  {
    sprintf(inquiry, "CZ zone%d lowerguardband?", ii);
    temp = HandlerReadIntValue(inquiry);
    fprintf(stdout,  "Program Guardband Set to: %d degrees\n", temperature);
    fprintf(stdout,  "Handler Zone %d Set to: %d degrees\n", ii, temp);
    if (temperature != temp)
    { 
      alltempsOK = FALSE;
    }
  }
  return alltempsOK;
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_DeltaCastleRS232::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
    char    tempreadstring[HANDLERSTRSIZE] = "";
    int     HandlerGetTotalPartsSorted_result=0;

    HandlerQuery("CZ sortparts lotyield?", tempreadstring, HANDLERSTRSIZE, expect_no_response);
    HandlerGetTotalPartsSorted_result = atoi(tempreadstring);
    return HandlerGetTotalPartsSorted_result;
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for Castle, must also check the Ambient Mode setting
*****************************************************************************/
boolean HD_DeltaCastleRS232::HandlerCheckTempEnabled()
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
    if (*response == '0')
    {
       result = FALSE;
    }
    fprintf(stdout,  "HandlerCheckTempEnabled controller enabled returned %s\n", response);
    HandlerQuery("CZ tt?", response, HANDLERSTRSIZE, FALSE);
    if (*response == '0')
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
boolean HD_DeltaCastleRS232::HandlerCheckDoors()
{
    char      response[HANDLERSTRSIZE] = "";
    int replyint;
    boolean HandlerCheckDoors_result = TRUE;

    HandlerQuery("CZ status?", response, HANDLERSTRSIZE, FALSE);
    replyint = atoi(response);

    int DOORCHECK = 2048;          // Bit 11, 2**11
    if (((replyint / DOORCHECK) % 2) == 1)
    {
      HandlerCheckDoors_result = FALSE;
    }

    DOORCHECK = 4096;          // Bit 12, 2**12
    if (((replyint / DOORCHECK) % 2) == 1)
    {
      HandlerCheckDoors_result = FALSE;
    }

    return HandlerCheckDoors_result;
}

/*****************************************************************************
* *** HandlerCheckSiteMapEarlyExit ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_DeltaCastleRS232::HandlerCheckSiteMapEarlyExit()
{
  return FALSE;
}


/*****************************************************************************
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sorted units and total sorted units
*****************************************************************************/
int HD_DeltaCastleRS232::HandlerSortReadList(int *handlersummary, int totaltested)
{
  return 0;
}

/*****************************************************************************
* *** HandlerSortCompareTester ***
*
*  DESCRIPTION:
*    Compare handler sorted bins with tester bins and fail if counts don't match
*    within a limit
*****************************************************************************/
boolean HD_DeltaCastleRS232::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_DeltaCastleRS232::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    char response[HANDLERSTRSIZE] = ""; 
    char inquiry[HANDLERSTRSIZE] = ""; 
    char handlerid[HANDLERSTRSIZE]=""; 
    char handlerswrev[HANDLERSTRSIZE]="";
    char* verptr = handlerswrev;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetIDString(),sizeof(inquiry)-1);
    if (strlen(inquiry))
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      strcpy(handlerid, response);

      memset(inquiry,0x00,sizeof(inquiry));
      strncpy(inquiry, HandlerGetSWVersionString(),sizeof(inquiry)-1);
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      verptr = strtok(response, " ");              // Skip past the "Ver " part of the response
      verptr = strtok(NULL, " ");
      if (verptr != NULL)
      {
        strncpy(handlerswrev, verptr, sizeof(handlerswrev)-1);
      }    
    }
    strcpy(phandler_typeID, handlerid); 
    strcpy(phandler_typeSWRev, handlerswrev);
}

/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_DeltaCastleRS232::HandlerGetHandlerStatus(char *handlerstatusstr)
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
    if (((replyint / 1048576) % 2) == 1)   HandlerGetHandlerStatus_result = HANDLER_HANGUP;
    if (replyint == 0)                     HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
    if (((replyint / 64) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_SORT_OFF_EVENT;
    if (((replyint / 262144) % 2) == 1)    HandlerGetHandlerStatus_result = HANDLER_INPUT_EMPTY_EVENT;
    if (((replyint / 8388608) % 2) == 1)   HandlerGetHandlerStatus_result = HANDLER_LOADING_UNITS;
    if (((replyint / 4194304) % 2) == 1)   HandlerGetHandlerStatus_result = HANDLER_AUTO_RESCREEN;
    if (((replyint / 16777216) % 2) == 1)  HandlerGetHandlerStatus_result = HANDLER_SORTING_UNITS;
    if (((replyint / 32768) % 2) == 1)     HandlerGetHandlerStatus_result = CONTACTOR_CLEANING;
    if (((replyint / 131072) % 2) == 1)    HandlerGetHandlerStatus_result = HANDLER_INITIALIZE;
    if (((replyint / 512) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT;
    if (((replyint / 2) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if (((replyint / 8192) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if (((replyint / 524288) % 2) == 1)    HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if (((replyint / 4) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_EMPTY_EVENT;
    if (((replyint / 128) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_GUARDBAND_EVENT;
    if (((replyint / 1024) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_SOAK_EVENT;
    if (((replyint / 2048) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 4096) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 8) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 16) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 32) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 2097152) % 2) == 1)   HandlerGetHandlerStatus_result = GONE_TO_RETEST_FULL_EVENT;
    if (((replyint / 256) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
    if (replyint == 1)                     HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
  }
  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}



/*****************************************************************************
* *** HandlerGetBinsForSort gets the BINs assigned to each handler SORT category
*
*  DESCRIPTION:
*****************************************************************************/
void HD_DeltaCastleRS232::HandlerGetBinsForSort(char sort, boolean *binarray)
{
    char   response[HANDLERSTRSIZE] = ""; 
    zstr   query;
    int    curr_bin;
    int    platformcategory;
    int    matrixcategory;

    query << "CZ " << sort << " category?";
    HandlerQuery(query, response, HANDLERSTRSIZE, FALSE);
    platformcategory = atoi(response);
    for (curr_bin=0; curr_bin<=99; curr_bin++)
    {
      ms_sleep(20);
      if (curr_bin <= 15) 
      {
        query.reset();
        query << "CZ " << curr_bin << " matrixcategory?";
        HandlerQuery(query, response, HANDLERSTRSIZE, FALSE);
        matrixcategory = atoi(response);
      }
      else
      {
        matrixcategory = -1;                                       // For BINs > 15, MatrixCategory cannot be assigned
      }
       if (matrixcategory == platformcategory)                      // If this HandlerBin is set to this Category
      {
        binarray[curr_bin] = TRUE;
      }
      else if (matrixcategory == -1)                              // If there is no matrixcategory for the HardBin, then other checks
      {
        if (curr_bin == platformcategory)                         //    If HardBin and PlatformCategory match
        {
          binarray[curr_bin] = TRUE;
        }
        else if ((platformcategory == 0) && 
                      (GetCastlePlatformForBin(curr_bin) == '0')) //    If RETEST platform and the BIN is not assigned to a platform
        {
          binarray[curr_bin] = TRUE;
        }
      }
    }
}

/*****************************************************************************
* *** HandlerGetAutoRescreenCategories
*
*  DESCRIPTION: HandlerGetautoRescreenCategories reads the list of all handler
*               categories set for AutoRescreen. Returns true if any rescreen
*               categories are found, otherwise returns false. Currently used
*               only for Castle
*****************************************************************************/
boolean HD_DeltaCastleRS232::HandlerGetAutoRescreenCategories(char* retestlist)
{
  char   curr_sort_category;
  boolean rescreencatfound = FALSE;
  char   query[HANDLERSTRSIZE];
  char   response[HANDLERSTRSIZE] = ""; 
  int    ii;

  for (int ii = 0; ii<MAX_RETEST_PLATFORMS; ii++)    // Initialize list of Retest Platforms
  {
    RetestPlatforms[ii] = 0;
  }

  for (ii=1; ii<=7; ii++)
    {
      curr_sort_category = 'a'+ii;                                // Looping from b to h
      sprintf(query, "CZ %c retestplatform?", curr_sort_category);
      HandlerQuery(query, response);
      if (response[0] == '1')
          {
            sprintf(retestlist, "%s%c,", retestlist, curr_sort_category); 
            rescreencatfound = TRUE;
            RetestPlatforms[ii]=TRUE;
            RetestPlatformsFound = true;
          }
    }
  return rescreencatfound;
}

/*****************************************************************************
* *** HandlerClearAutoRescreenCatagories
*
*  DESCRIPTION: Clears AutoRescreen Catagories. Used only on Castle to 
*               deal with changing physical location to standard trays
*               during Rescreen
*****************************************************************************/
void HD_DeltaCastleRS232::HandlerClearAutoRescreenCategories()

{
    char   cmd[HANDLERSTRSIZE];
    char   retestlist[HANDLERSTRSIZE] = "";
    if (!RetestPlatformsCleared)                         // Avoid clearing twice in a row
    {
      if (HandlerGetAutoRescreenCategories(retestlist))
      {
        RetestPlatformsCleared = true;
        for (int ii=0; ii<7; ii++)
        {
          sprintf(cmd, "AE %c retestplatform 0", 'a'+ii);
          HandlerSet(cmd);
          ms_sleep(20);
        }
      }
    }
}

/*****************************************************************************
* *** HandlerRestoreAutoRescreenCatagories
*
*  DESCRIPTION: Restores AutoRescreen Catagories. Used only on Castle to 
*               deal with changing physical location to standard trays
*               during Rescreen.
*****************************************************************************/
void HD_DeltaCastleRS232::HandlerRestoreAutoRescreenCategories()
{
    char   cmd[HANDLERSTRSIZE];
    if (RetestPlatformsCleared) 
    {
      RetestPlatformsCleared = false;
      {
        for (int ii=0; ii<=7; ii++)
        {
          sprintf(cmd, "AE %c retestplatform %d", 'a'+ii, RetestPlatforms[ii]);
          HandlerSet(cmd);
          ms_sleep(20);
        }
      }
    }
}


/*****************************************************************************
* *** HandlerStartAutoRescreen
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_DeltaCastleRS232::HandlerStartAutoRescreen(boolean *retestbinarray)
{
    char   response[HANDLERSTRSIZE] = ""; 
    char   retestcatlist[HANDLERSTRSIZE] = "";
    char   *curr_sort_str;
    boolean rescreen_selected;
    int statusword = 0;
    rescreen_selected = HandlerGetAutoRescreenCategories(retestcatlist);
    if (!rescreen_selected)                                       // No categories for rescreen
    {
      fprintf(stdout, "\n\n\n\nWARNING : AUTORESCREEN did not start. No Platforms selected for Rescreen\n\n\n\n");
      return FALSE;
    }
    
    // Truncate the last comma if it is there
    curr_sort_str = strrchr(retestcatlist, ',');
    if (curr_sort_str) { *curr_sort_str = '\0'; }

    // Now get all retest bins
    HandlerGetAutoRescreenBins(retestcatlist, retestbinarray);
    HandlerSet("AE startautoretest");
    ms_sleep(500);
    HandlerQuery("CZ status?", response, HANDLERSTRSIZE, FALSE);
    statusword = atoi(response);
    if (((statusword / 4) % 2) == 1)
    {
      fprintf(stdout, "/n/n/n/nWARNING : AUTORESCREEN did not start. Handler responded with %s\n\n\n\n", response);
      return FALSE;
    }
    return TRUE;
}

/*****************************************************************************
* *** HandlerDownloadJamStatistics ***
*
*  DESCRIPTION:
*    Download Handler Jam statistics to file in TI_apps directory
*****************************************************************************/
void HD_DeltaCastleRS232::HandlerDownloadJamStatistics(const char* jamstatsfile, char* handlerid)
{
}

/*****************************************************************************
* *** HandlerCheckHandlerSetups
*
*  DESCRIPTION: Checks for all handler-specific mode or setup conditions required
*               by the USP. TRUE if all are OK, FALSE if any are wrong. Must 
*               provide screen output of errors so user can fix. 

*****************************************************************************/
boolean HD_DeltaCastleRS232::HandlerCheckHandlerSetups()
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
boolean HD_DeltaCastleRS232::HandlerDisableSpecialStates()
{
  return TRUE;
}

