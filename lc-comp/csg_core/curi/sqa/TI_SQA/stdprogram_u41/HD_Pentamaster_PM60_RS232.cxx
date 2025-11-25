 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Pentamaster_PM60_RS232.cxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 11/15/12 09:52:25
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Pentamaster_PM60_RS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_Pentamaster_PM60_RS232.cxx    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  phb   1.1     07/25/11    Inital release of Pentamaster driver ***/
/***  dvo   1.2     07/26/11    Add correct SCCS header              ***/
/***  phb   1.3     09/19/11    Remove unused variable in HandlerGet ***/
/***                            TotalPartsSorted                     ***/
/***  phb   1.4     11/07/11    Coverity fixes                       ***/
/***  dvo   1.5     11/15/12    Change priority of HandlerStatus bits***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_Pentamaster_PM60_RS232.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""

    const char* HD_Pentamaster_PM60_RS232::CRIT_JAM_STRS[256]  =   { "10075","10138","10139","10221","10222","10223","10224","10225",\
                                                             "10226","10227","10228","10229","10263","10264","" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_Pentamaster_PM60_RS232::CORE_JAM_STRS[256]  =   { "10083","10100","10107","10108","10109","10110","10113","10114",\
                                                             "10115","10116","10117","10118","10119","10120","10121","10122","10123",\
                                                             "10124","10125","10136","10137","10142","10147","10148","10149","10152",\
                                                             "10157","10158","10159","10168","10172","10184","10185","10186","10187",\
                                                             "10188","10189","10190","10191","10211","10232","10254","10262","" };             

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_Pentamaster_PM60_RS232::OUTP_JAM_STRS[256]  =   { "" };



HD_Pentamaster_PM60_RS232::HD_Pentamaster_PM60_RS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_Pentamaster_PM60_RS232::~HD_Pentamaster_PM60_RS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_Pentamaster_PM60_RS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_Pentamaster_PM60_RS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_Pentamaster_PM60_RS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetSPCTypeString()
{
  return "PM";
}

const char* HD_Pentamaster_PM60_RS232::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "PM60";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetStartString()
{
  return "AE start";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetStopString()
{
  return "AE stop";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetContactorSetPointString()
{
  return "CZ all setpoint?";
}

const char* HD_Pentamaster_PM60_RS232::HandlerSetContactorSetPointString()
{
  return "AE all setpoint";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetContactorActualTempString()
{
  return "CZ testsite masstemp?";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetHighGuardbandString()
{
  return "CZ upperguardband?";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetLowGuardbandString()
{
  return "CZ lowerguardband?";
}

const char* HD_Pentamaster_PM60_RS232::HandlerSetHighGuardbandString()
{
  return "AE all guardband";
}

const char* HD_Pentamaster_PM60_RS232::HandlerSetLowGuardbandString()
{
  return "AE all guardband";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetSoakTimeString()
{
  return "CZ soaktime?";
}

const char* HD_Pentamaster_PM60_RS232::HandlerSetSoakTimeString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetIntocontactorString()
{
  return "CZ intocontactor?";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "off";
  char* onstate = "on";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_Pentamaster_PM60_RS232::HandlerSetIntocontactorString(boolean onoff)
{
  return "";
//  if (onoff) { return "AE intocontactor on"; }
//  else       { return "AE intocontactor off"; }
}

boolean HD_Pentamaster_PM60_RS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetYieldString()
{
  return "DVx";     
}

const char* HD_Pentamaster_PM60_RS232::HandlerClearYieldString()
{
  return "AE total yield 0";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetSortYieldString()    
{
  return "DM0";
}

const char* HD_Pentamaster_PM60_RS232::HandlerClearSortYieldString()
{
  return "AE total yield 0";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetAutoReprobeString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerRetractString()
{
  return "AE retract";
}

const char* HD_Pentamaster_PM60_RS232::HandlerInsertString()
{
  return "AE contact";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetJamNumberString()
{
  return "CZ jamnumber?";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetTempEnableString()
{
  return "CZ all heat?";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetStatusString()
{
  return "CZ status?";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetTypeString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetSiteMapString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetNumSitesString()
{
  return "CZ enablesite?";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetIDString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetSWVersionString()
{
  return "CZ version?";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetSocketDelayString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetXDimString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetYDimString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetPkgString()
{

return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetGTRString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_Pentamaster_PM60_RS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return ""; }
  else       { return ""; }
}

const char* HD_Pentamaster_PM60_RS232::HandlerGetSecurityLevelString()
{
  return "";
}



int HD_Pentamaster_PM60_RS232::HandlerNumberContactorTempZones()
{
  return 1;
}

int HD_Pentamaster_PM60_RS232::HandlerEmptyStatusCheckValue()
{
  return 256;
}

int HD_Pentamaster_PM60_RS232::HandlerDoorsStatusCheckValue()
{
  return 2048;
}

int HD_Pentamaster_PM60_RS232::GetMaxHandlerBin()
{
  return 99;
}

int HD_Pentamaster_PM60_RS232::GetMaxLegalHardBin()
{
  return 99;
}

int HD_Pentamaster_PM60_RS232::GetHandlerRetestBin()
{
  return 0;
}

void HD_Pentamaster_PM60_RS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 0;
  minor = 0;
}

int HD_Pentamaster_PM60_RS232::HandlerOperatorSecurityLevelValue()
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
//boolean HD_Pentamaster_PM60_RS232::HandlerCheckSRQMask(int expect)
//{
//    const char  *inquiry = "CZ sqm?";
//    char         response[HANDLERSTRSIZE] = "";
//    HandlerQuery(inquiry, response);
//    int actual = atoi(response);
//    return (actual == expect) ? TRUE : FALSE;
//}



/*****************************************************************************
* *** HandlerSetSRQMask ***
*
*  DESCRIPTION:
*    Procedure to write SRQ mask if it gets corrupted
*****************************************************************************/
//boolean HD_Pentamaster_PM60_RS232::HandlerSetSRQMask()
//{
//    const char      *inquiry = "", *setvalue = "";
//    zstr            command;
//    char            response[HANDLERSTRSIZE] = "";
//    setvalue = "159";
//    command  << "AE sqm " << setvalue;
//    inquiry  = "CZ sqm?";
//    HandlerSet(command);
//    HandlerQuery(inquiry, response);
//    return (strcmp(response, setvalue) == 0) ? TRUE : FALSE;
//}


/*****************************************************************************
* *** HandlerSRQByte ***
*
*  DESCRIPTION:
*    Queries the current handler Service Request byte value.
*****************************************************************************/
//int HD_Pentamaster_PM60_RS232::HandlerSRQByte(int default_val)
//{
//    const char  *inquiry = "";
//    char        result[HANDLERSTRSIZE] = "";
//    int            value;
//    inquiry = "CZ sqb?";
//    HandlerQuery(inquiry, result);
//    value = atoi(result);
//    fprintf(stdout,  "Handler SRQ Byte is %d\n", value);
//    return value;
//}



/*****************************************************************************
* *** HandlerLotStart ***
*
*  DESCRIPTION:
*****************************************************************************/
//void HD_Pentamaster_PM60_RS232::HandlerLotStart(TIScreenType screentype, const char* smslotnum)
//{
//}

/*****************************************************************************
* *** HandlerCheckTempSetPoint ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Pentamaster_PM60_RS232::HandlerCheckTempSetPoint(int testtempvalue)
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
char* HD_Pentamaster_PM60_RS232::HandlerGetPackage()
{
    static char  response[HANDLERSTRSIZE] = "";
    return response;
}


/*****************************************************************************
* *** HandlerCheckHighGuard ***
*
*  DESCRIPTION: 
*****************************************************************************/
boolean HD_Pentamaster_PM60_RS232::HandlerCheckHighGuard(int temperature)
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
boolean HD_Pentamaster_PM60_RS232::HandlerCheckLowGuard(int temperature)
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
int HD_Pentamaster_PM60_RS232::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
    char    tempreadstring[HANDLERSTRSIZE] = "";
    int     HandlerGetTotalPartsSorted_result=0;

    HandlerQuery("CZ DM0", tempreadstring, HANDLERSTRSIZE, expect_no_response);
    HandlerGetTotalPartsSorted_result = atoi(tempreadstring);
    return HandlerGetTotalPartsSorted_result;
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for Edge, must also check the Ambient Mode setting
*****************************************************************************/
boolean HD_Pentamaster_PM60_RS232::HandlerCheckTempEnabled()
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

    HandlerQuery("CZ all setpoint?", response, HANDLERSTRSIZE, FALSE);
    if (*response == '0')
    {
       result = FALSE;
    }
    fprintf(stdout,  "HandlerCheckStorageTempEnabled test at setpoint returned %s\n", response);

    HandlerQuery("CZ testsite masstemp?", response, HANDLERSTRSIZE, FALSE);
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
boolean HD_Pentamaster_PM60_RS232::HandlerCheckDoors()
{
    char      response[HANDLERSTRSIZE] = "";
    int replyint;
    boolean HandlerCheckDoors_result = TRUE;

    int DOORCHECK = 1024;          // Bit 10, 2**10
    HandlerQuery("CZ status?", response, HANDLERSTRSIZE, FALSE);
    replyint = atoi(response);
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
int HD_Pentamaster_PM60_RS232::HandlerSortReadList(int *handlersummary, int totaltested)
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
boolean HD_Pentamaster_PM60_RS232::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_Pentamaster_PM60_RS232::HandlerGetHandlerStatus(char *handlerstatusstr)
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
    if (((replyint / 8)% 2) == 1)          HandlerGetHandlerStatus_result = HANDLER_INPUT_OFF_EVENT;
    if (((replyint / 16) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_SORT_OFF_EVENT;
    if (((replyint / 32) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_INPUT_EMPTY_EVENT;
    if (replyint == 1)                     HandlerGetHandlerStatus_result = HANDLER_UNKNOWN_EVENT;
    if (((replyint / 2) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
    if (((replyint / 4) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT;
    if (((replyint / 64) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if (((replyint / 128) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_EMPTY_EVENT;
    if (((replyint / 256) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_GUARDBAND_EVENT;
    if (((replyint / 512) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_SOAK_EVENT;
    if (((replyint / 1024) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 2048) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 4096) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
  }
  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}



/*****************************************************************************
* *** HandlerGetBinsForSort gets the BINs assigned to each handler SORT category
*
*  DESCRIPTION:
*****************************************************************************/
void HD_Pentamaster_PM60_RS232::HandlerGetBinsForSort(char sort, boolean *binarray)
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
//boolean HD_Pentamaster_PM60_RS232::HandlerStartAutoRescreen(boolean *retestbinarray)
//{
//    char   response[HANDLERSTRSIZE] = ""; 
//    HandlerQuery("CZ startautoretest?", response, HANDLERSTRSIZE, FALSE);
//    if ((*response == 'd') || (*response == 'e') || (*response == 'f') || (*response == 'g'))
//    {
//      HandlerGetAutoRescreenBins(response, retestbinarray);
//    }
//    else
//    {
//      fprintf(stdout, "/n/n/n/nWARNING : AUTORESCREEN did not start. Handler responded with %s\n\n\n\n", response);
//      return FALSE;
//    }
//    return TRUE;
//}

/*****************************************************************************
* *** HandlerDownloadJamStatistics ***
*
*  DESCRIPTION:
*    Download Handler Jam statistics to file in TI_apps directory
*****************************************************************************/
//void HD_Pentamaster_PM60_RS232::HandlerDownloadJamStatistics(const char* jamstatsfile, char* handlerid)
//{
//}

/*****************************************************************************
* *** HandlerCheckHandlerSetups
*
*  DESCRIPTION: Checks for all handler-specific mode or setup conditions required
*               by the USP. TRUE if all are OK, FALSE if any are wrong. Must 
*               provide screen output of errors so user can fix. 

*****************************************************************************/
boolean HD_Pentamaster_PM60_RS232::HandlerCheckHandlerSetups()
{
//  char response[HANDLERSTRSIZE];
//  HandlerQuery(HandlerGetGTREnableString(), response);      // Check GTR state
//  if (response[0] != '1')
//  {
//    if (HandlerSetGTRMode(TRUE))
//    {
//      HandlerSet("AE gonetoretest 0");                      // Clear GTR counters
//    }
//    else
//    {
//      fprintf(stdout, "Handler could not be put into GTR mode!\n");
//      return FALSE;
//    }
//  }
  return TRUE;
}

/*****************************************************************************
* *** HandlerDisableSpecialStates
*
*  DESCRIPTION: Disables any special handler states like GTR and GTS that 
*               the USP may have initiated on the handler. 
*
*****************************************************************************/
boolean HD_Pentamaster_PM60_RS232::HandlerDisableSpecialStates()
{
  return HandlerSetGTRMode(FALSE);
}

