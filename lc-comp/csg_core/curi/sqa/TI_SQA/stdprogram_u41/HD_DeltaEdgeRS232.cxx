 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_DeltaEdgeRS232.cxx                
        VERSION NO.     : 1.15
        FILE CREATED    : 11/29/12 14:31:40
        PREVIOUS DELTA  : 11/15/12 11:01:31
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_DeltaEdgeRS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_DeltaEdgeRS232.cxx            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     04/28/10    Add blank to delimiters expected in  ***/
/***                            response to CZ all setpoint          ***/
/***  dvo   1.3     05/23/10    Check gonetoretest mode on Edge      ***/
/***  dvo   1.4     06/07/10    Add hooks to manage GTR mode         ***/
/***  dvo   1.5     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check; Add   ***/
/***                            gonetoretest command                 ***/
/***  ags   1.6     09/09/10    Remove 7.21 7.31 7.20 7.24 7.25 7.26 ***/
/***                            7.27 from SPC list                   ***/
/***  dvo   1.7     01/04/11    Do not check guardbands at AMBIENT   ***/
/***  dvo   1.8     03/30/11    Update minimum handler sw rev        ***/
/***  dvo   1.9     04/01/11    Add GONE_TO_RETEST_FULL_EVENT to     ***/
/***                            HandlerGetHandlerStatus              ***/
/***  dvo   1.10    06/13/11    Move jams 8.38, 8.39, 8.44, 8.45,    ***/
/***                            4.40 from critical to Door Open;     ***/
/***                            Remove 9.20, 8.34, 8.35              ***/
/***  phb   1.11    09/19/11    Remove unused variable in Handler    ***/
/***                            GetTotalPartsSorted                  ***/
/***  dvo   1.12    10/25/11    Reduce "CZ status?" calls in         ***/
/***                            HandlerCheckDoors                    ***/
/***  phb   1.13    11/04/11    Coverity fixes                       ***/
/***  dvo   1.14    11/15/12    Change priority of HandlerStatus bits***/
/***  dvo   1.15    11/15/12    Prioritize GTR status higher than JAM***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_DeltaEdgeRS232.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_DeltaEdgeRS232::CRIT_JAM_STRS[256]  =   { "8.32","8.33","8.95","8.96","8.71","7.17","4.25",\
                                                             "4.26","4.27","4.41","4.47","4.49","4.52","4.53","4.54","4.57","4.58",\
                                                             "4.95","" };  

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_DeltaEdgeRS232::CORE_JAM_STRS[256]  =   { "4.58","7.0","8.32","8.33",\
                                                             "8.38","8.39","8.44","8.45","8.71","8.95","8.96","7.1","7.17","" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_DeltaEdgeRS232::OUTP_JAM_STRS[256]  =   { "4.25","4.26","4.27","4.28","4.29","4.40","4.41","4.47","4.49","4.52","4.53","4.54",\
                                                             "4.55","4.56","4.57","4.95","8.42","8.43","" }; 



HD_DeltaEdgeRS232::HD_DeltaEdgeRS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_DeltaEdgeRS232::~HD_DeltaEdgeRS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_DeltaEdgeRS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_DeltaEdgeRS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_DeltaEdgeRS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_DeltaEdgeRS232::HandlerGetSPCTypeString()
{
  return "DE";
}

const char* HD_DeltaEdgeRS232::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "Edge";
}

const char* HD_DeltaEdgeRS232::HandlerGetStartString()
{
  return "AE start";
}

const char* HD_DeltaEdgeRS232::HandlerGetStopString()
{
  return "AE stop";
}

const char* HD_DeltaEdgeRS232::HandlerGetContactorSetPointString()
{
  return "CZ all setpoint?";
}

const char* HD_DeltaEdgeRS232::HandlerSetContactorSetPointString()
{
  return "AE all setpoint";
}

const char* HD_DeltaEdgeRS232::HandlerGetContactorActualTempString()
{
  return "CZ zone1 masstemp?";
}

const char* HD_DeltaEdgeRS232::HandlerGetHighGuardbandString()
{
  return "CZ all upperguardband?";
}

const char* HD_DeltaEdgeRS232::HandlerGetLowGuardbandString()
{
  return "CZ all lowerguardband?";
}

const char* HD_DeltaEdgeRS232::HandlerSetHighGuardbandString()
{
  return "AE all upperguardband";
}

const char* HD_DeltaEdgeRS232::HandlerSetLowGuardbandString()
{
  return "AE all lowerguardband";
}

const char* HD_DeltaEdgeRS232::HandlerGetSoakTimeString()
{
  return "CZ soaktime?";
}

const char* HD_DeltaEdgeRS232::HandlerSetSoakTimeString()
{
  return "AE soaktime";
}

const char* HD_DeltaEdgeRS232::HandlerGetIntocontactorString()
{
  return "CZ intocontactor?";
}

const char* HD_DeltaEdgeRS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "off";
  char* onstate = "on";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_DeltaEdgeRS232::HandlerSetIntocontactorString(boolean onoff)
{
  if (onoff) { return "AE intocontactor on"; }
  else       { return "AE intocontactor off"; }
}

boolean HD_DeltaEdgeRS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_DeltaEdgeRS232::HandlerGetYieldString()
{
  return "CZ total yield?";
}

const char* HD_DeltaEdgeRS232::HandlerClearYieldString()
{
  return "AE total yield 0";
}

const char* HD_DeltaEdgeRS232::HandlerGetSortYieldString()    
{
  return "";
}

const char* HD_DeltaEdgeRS232::HandlerClearSortYieldString()
{
  return "AE total yield 0";
}

const char* HD_DeltaEdgeRS232::HandlerGetAutoReprobeString()
{
  return "CZ mask autoreprobe?";
}

const char* HD_DeltaEdgeRS232::HandlerRetractString()
{
  return "AE retract";
}

const char* HD_DeltaEdgeRS232::HandlerInsertString()
{
  return "AE contact";
}

const char* HD_DeltaEdgeRS232::HandlerGetJamNumberString()
{
  return "CZ jamnumber?";
}

const char* HD_DeltaEdgeRS232::HandlerGetTempEnableString()
{
  return "CZ tc?";
}

const char* HD_DeltaEdgeRS232::HandlerGetStatusString()
{
  return "CZ status?";
}

const char* HD_DeltaEdgeRS232::HandlerGetTypeString()
{
  return "CZ id?";
}

const char* HD_DeltaEdgeRS232::HandlerGetSiteMapString()
{
  return "CZ sitemap?";
}

const char* HD_DeltaEdgeRS232::HandlerGetNumSitesString()
{
  return "CZ numtestsites?";
}

const char* HD_DeltaEdgeRS232::HandlerGetIDString()
{
  return "CZ which?";
}

const char* HD_DeltaEdgeRS232::HandlerGetSWVersionString()
{
  return "CZ version?";
}

const char* HD_DeltaEdgeRS232::HandlerGetSocketDelayString()
{
  return "CZ testdelay?";
}

const char* HD_DeltaEdgeRS232::HandlerGetXDimString()
{
  return "CZ x maintraypitch?";
}

const char* HD_DeltaEdgeRS232::HandlerGetYDimString()
{
  return "CZ y maintraypitch?";
}

const char* HD_DeltaEdgeRS232::HandlerGetPkgString()
{

return "";
}

const char* HD_DeltaEdgeRS232::HandlerGetGTRString()
{
  return "CZ gonetoretest?";
}

const char* HD_DeltaEdgeRS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_DeltaEdgeRS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_DeltaEdgeRS232::HandlerSetGTREnableString()
{
  return "AE gonetoretestenable 1";
}

const char* HD_DeltaEdgeRS232::HandlerSetGTRDisableString()
{
  return "AE gonetoretestenable 0";
}

const char* HD_DeltaEdgeRS232::HandlerGetGTREnableString()
{
  return "CZ gonetoretestenable?";
}

const char* HD_DeltaEdgeRS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return "AE red mle 1"; }
  else       { return "AE red mle 0"; }
}

const char* HD_DeltaEdgeRS232::HandlerGetSecurityLevelString()
{
  return "";
}



int HD_DeltaEdgeRS232::HandlerNumberContactorTempZones()
{
  return 1;
}

int HD_DeltaEdgeRS232::HandlerEmptyStatusCheckValue()
{
  return 4;
}

int HD_DeltaEdgeRS232::HandlerDoorsStatusCheckValue()
{
  return 2048;
}

int HD_DeltaEdgeRS232::GetMaxHandlerBin()
{
  return 99;
}

int HD_DeltaEdgeRS232::GetMaxLegalHardBin()
{
  return 99;
}

int HD_DeltaEdgeRS232::GetHandlerRetestBin()
{
  return 0;
}

void HD_DeltaEdgeRS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 5;
  minor = 4;
}

int HD_DeltaEdgeRS232::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

//
// Edge specific
//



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
boolean HD_DeltaEdgeRS232::HandlerCheckSRQMask(int expect)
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
boolean HD_DeltaEdgeRS232::HandlerSetSRQMask()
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
int HD_DeltaEdgeRS232::HandlerSRQByte(int default_val)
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
void HD_DeltaEdgeRS232::HandlerLotStart(TIScreenType screentype, const char* smslotnum)
{
}

/*****************************************************************************
* *** HandlerCheckTempSetPoint ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_DeltaEdgeRS232::HandlerCheckTempSetPoint(int testtempvalue)
{
    char inquiry[HANDLERSTRSIZE];
    char response[HANDLERSTRSIZE];
    int handlertemp;
    char* zonetemp;
    int ii = 0;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetContactorSetPointString(),sizeof(inquiry)-1);
    HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
    boolean alltempsOK = TRUE;
    zonetemp = strtok(response, ",; ");
    while (zonetemp)
    {
      ii++;
      handlertemp = atoi(zonetemp);
      fprintf(stdout,  "Program Temperature Set to: %d degrees\n", testtempvalue);
      fprintf(stdout,  "Handler Zone %d Set to: %d degrees\n", ii, handlertemp);
      if (testtempvalue != handlertemp)
      { 
        alltempsOK = FALSE;
      }
      zonetemp = strtok(NULL, ",; ");
    }
    return alltempsOK;
}


/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_DeltaEdgeRS232::HandlerGetPackage()
{
    static char  response[HANDLERSTRSIZE] = "";
    return response;
}


/*****************************************************************************
* *** HandlerCheckHighGuard ***
*
*  DESCRIPTION: 
*****************************************************************************/
boolean HD_DeltaEdgeRS232::HandlerCheckHighGuard(int temperature)
{
  int temp;
  char inquiry[HANDLERSTRSIZE];
  char        response[HANDLERSTRSIZE] = "";
  boolean alltempsOK = TRUE;
  char* zonegb;
  int ii = 0;

  if (HandlerCheckTemp(AMBIENT_TEMP))
  {
      fprintf(stdout,  "HandlerTemp Set to 25C-No need to check High Guardband.\n");
      return TRUE;
  }
  memset(inquiry,0x00,sizeof(inquiry)); 
  strncpy(inquiry, HandlerGetHighGuardbandString(),sizeof(inquiry)-1);
  HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
  zonegb = strtok(response, ",;");
  while (zonegb)
  {
    ii++;
    temp = atoi(zonegb);
    fprintf(stdout,  "Program High Guardband Set to: %d degrees\n", temperature);
    fprintf(stdout,  "Handler Zone High GB %d Set to: %d degrees\n", ii, temp);
    if (temperature != temp)
    { 
      alltempsOK = FALSE;
    }
    zonegb = strtok(NULL, ",;");
  }
  return alltempsOK;
}

/*****************************************************************************
* *** HandlerCheckLowGuard ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_DeltaEdgeRS232::HandlerCheckLowGuard(int temperature)
{
  int temp;
  char inquiry[HANDLERSTRSIZE];
  char        response[HANDLERSTRSIZE] = "";
  boolean alltempsOK = TRUE;
  char* zonegb;
  int ii = 0;

  if (HandlerCheckTemp(AMBIENT_TEMP))
  {
      fprintf(stdout,  "HandlerTemp Set to 25C-No need to check High Guardband.\n");
      return TRUE;
  }
  memset(inquiry,0x00,sizeof(inquiry));
  strncpy(inquiry, HandlerGetLowGuardbandString(),sizeof(inquiry)-1);
  HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
  zonegb = strtok(response, ",;");
  while (zonegb)
  {
    ii++;
    temp = atoi(zonegb);
    fprintf(stdout,  "Program Low Guardband Set to: %d degrees\n", temperature);
    fprintf(stdout,  "Handler Zone Low GB %d Set to: %d degrees\n", ii, temp);
    if (temperature != temp)
    { 
      alltempsOK = FALSE;
    }
    zonegb = strtok(NULL, ",;");
  }
  return alltempsOK;
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_DeltaEdgeRS232::HandlerGetTotalPartsSorted(boolean expect_no_response)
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
*  DESCRIPTION:  Special for Edge, must also check the Ambient Mode setting
*****************************************************************************/
boolean HD_DeltaEdgeRS232::HandlerCheckTempEnabled()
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

    HandlerQuery("CZ st heat?", response, HANDLERSTRSIZE, FALSE);
    if (*response == '0')
    {
       result = FALSE;
    }
    fprintf(stdout,  "HandlerCheckStorageTempEnabled test at setpoint returned %s\n", response);

    HandlerQuery("CZ ts heat?", response, HANDLERSTRSIZE, FALSE);
    if (*response == '0')
    {
       result = FALSE;
    }
    fprintf(stdout,  "HandlerCheckTestSiteTempEnabled test at setpoint returned %s\n", response);

    return result;
}

/*****************************************************************************
* *** HandlerCheckDoors ***
*
*  DESCRIPTION: Returns TRUE if all doors closed, FALSE if any door open
*****************************************************************************/
boolean HD_DeltaEdgeRS232::HandlerCheckDoors()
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
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sorted units and total sorted units
*****************************************************************************/
int HD_DeltaEdgeRS232::HandlerSortReadList(int *handlersummary, int totaltested)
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
boolean HD_DeltaEdgeRS232::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_DeltaEdgeRS232::HandlerGetHandlerStatus(char *handlerstatusstr)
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
    if (((replyint / 1048576) % 2) == 1)   HandlerGetHandlerStatus_result = HANDLER_HANGUP;
    if (((replyint / 64) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_SORT_OFF_EVENT;
    if (((replyint / 262144) % 2) == 1)    HandlerGetHandlerStatus_result = HANDLER_INPUT_EMPTY_EVENT;
    if (((replyint / 8388608) % 2) == 1)   HandlerGetHandlerStatus_result = HANDLER_LOADING_UNITS;
    if (((replyint / 4194304) % 2) == 1)   HandlerGetHandlerStatus_result = HANDLER_AUTO_RESCREEN;
    if (((replyint / 16777216) % 2) == 1)  HandlerGetHandlerStatus_result = HANDLER_SORTING_UNITS;
    if (((replyint / 32768) % 2) == 1)     HandlerGetHandlerStatus_result = CONTACTOR_CLEANING;
    if (((replyint / 131072) % 2) == 1)    HandlerGetHandlerStatus_result = HANDLER_INITIALIZE;
    if (((replyint / 512) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT;
    if (((replyint / 524288) % 2) == 1)    HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if (((replyint / 4) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_EMPTY_EVENT;
    if (((replyint / 128) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_GUARDBAND_EVENT;
    if (((replyint / 1024) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_SOAK_EVENT;
    if (((replyint / 2048) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 4096) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 8) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 16) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 32) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 256) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
    if (replyint == 1)                     HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
    if (((replyint / 2097152) % 2) == 1)   HandlerGetHandlerStatus_result = GONE_TO_RETEST_FULL_EVENT;
  }
  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}



/*****************************************************************************
* *** HandlerGetBinsForSort gets the BINs assigned to each handler SORT category
*
*  DESCRIPTION:
*****************************************************************************/
void HD_DeltaEdgeRS232::HandlerGetBinsForSort(char sort, boolean *binarray)
{
  zstr query;
  char   response[HANDLERSTRSIZE] = ""; 
  int curr_bin;
  char* curr_bin_str;

  query << "CZ " << sort << " categorylist?";
  HandlerQuery(query, response, HANDLERSTRSIZE, FALSE);
  curr_bin_str = strtok(response, ",");
  while (curr_bin_str)
  {
    curr_bin = atoi(curr_bin_str);
    if (curr_bin >= 0)
    {
      binarray[curr_bin] = TRUE; 
    }
    curr_bin_str = strtok(NULL, ",");
  }
}

/*****************************************************************************
* *** HandlerStartAutoRescreen
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_DeltaEdgeRS232::HandlerStartAutoRescreen(boolean *retestbinarray)
{
    char   response[HANDLERSTRSIZE] = ""; 
    HandlerQuery("CZ startautoretest?", response, HANDLERSTRSIZE, FALSE);
    if ((*response == 'd') || (*response == 'e') || (*response == 'f') || (*response == 'g'))
    {
      HandlerGetAutoRescreenBins(response, retestbinarray);
    }
    else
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
void HD_DeltaEdgeRS232::HandlerDownloadJamStatistics(const char* jamstatsfile, char* handlerid)
{
}

/*****************************************************************************
* *** HandlerCheckHandlerSetups
*
*  DESCRIPTION: Checks for all handler-specific mode or setup conditions required
*               by the USP. TRUE if all are OK, FALSE if any are wrong. Must 
*               provide screen output of errors so user can fix. 

*****************************************************************************/
boolean HD_DeltaEdgeRS232::HandlerCheckHandlerSetups()
{
  char response[HANDLERSTRSIZE];
  HandlerQuery(HandlerGetGTREnableString(), response);      // Check GTR state
  if (response[0] != '1')
  {
    if (HandlerSetGTRMode(TRUE))
    {
      HandlerSet("AE gonetoretest 0");                      // Clear GTR counters
    }
    else
    {
      fprintf(stdout, "Handler could not be put into GTR mode!\n");
      return FALSE;
    }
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
boolean HD_DeltaEdgeRS232::HandlerDisableSpecialStates()
{
  return HandlerSetGTRMode(FALSE);
}

