 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_DeltaMatrixRS232.cxx                
        VERSION NO.     : 1.13
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 11/15/12 09:52:24
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_DeltaMatrixRS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_DeltaMatrixRS232.cxx          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/10    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     04/28/10    Update jam codes for Matrix          ***/
/***  dvo   1.3     04/30/10    Fix missing comma in CRIT jam list   ***/
/***  dvo   1.4     05/02/10    Change jam codes 19, 21, 25, 27 to   ***/
/***                            19.0, 21.0, 25.0, 27.0               ***/
/***  dvo   1.5     05/06/10    Add category h to AutoRescreen check ***/
/***  dvo   1.6     06/07/10    Add support for managing GTR mode    ***/
/***  dvo   1.7     10/13/10    Add Matrix-specific HandlerCheckGuard***/
/***                            procedures; Correct setpoint strings ***/
/***  dvo   1.8     03/30/11    Update minimum handler sw rev        ***/
/***  phb   1.9     09/19/11    Remove unused variables in Handler   ***/
/***                            CheckHighGuard, HandlerCheckLowGuard,***/
/***                            HandlerGetTotalPartsSorted           ***/
/***  dvo   1.10    10/25/11    Reduce "CZ status?" calls in         ***/
/***                            HandlerCheckDoors                    ***/
/***  phb   1.11    11/04/11    Coverity Fixes                       ***/
/***  dvo   1.12    11/15/12    Change priority of HandlerStatus bits***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_DeltaMatrixRS232.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_DeltaMatrixRS232::CRIT_JAM_STRS[256]  = { "3.31","4.23","4.33","4.43","4.53","4.63","4.73","4.83",\
                                                             "19.0","19.55","19.63","21.0","21.55","21.63","25.0","25.65","25.70","27.0","35.10","" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_DeltaMatrixRS232::CORE_JAM_STRS[256]  = { "19.0","19.51","19.52","19.53","19.55","19.63","21.0","21.51","21.52","21.53","21.55",\
                                                             "21.63","25.70","" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_DeltaMatrixRS232::OUTP_JAM_STRS[256]  = { "3.31","3.32","4.23","4.24","4.33","4.34","4.43","4.44","4.53","4.54","4.63","4.64",\
                                                             "4.73","4.74","4.83","4.84","25.0","25.60","25.61","25.62","25.63","25.64","25.65",\
                                                             "25.68","25.70","27.0","35.10","" };



HD_DeltaMatrixRS232::HD_DeltaMatrixRS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_DeltaMatrixRS232::~HD_DeltaMatrixRS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_DeltaMatrixRS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_DeltaMatrixRS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_DeltaMatrixRS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_DeltaMatrixRS232::HandlerGetSPCTypeString()
{
  return "DM";
}

const char* HD_DeltaMatrixRS232::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "Matrix";
}

const char* HD_DeltaMatrixRS232::HandlerGetStartString()
{
  return "AE start";
}

const char* HD_DeltaMatrixRS232::HandlerGetStopString()
{
  return "AE stop";
}

const char* HD_DeltaMatrixRS232::HandlerGetContactorSetPointString()
{
  return "CZ setpoint?";
}

const char* HD_DeltaMatrixRS232::HandlerSetContactorSetPointString()
{
  return "AE setpoint";
}

const char* HD_DeltaMatrixRS232::HandlerGetContactorActualTempString()
{
  return "CZ masstemp?";
}

const char* HD_DeltaMatrixRS232::HandlerGetHighGuardbandString()
{
  return "CZ all upperguardband?";
}

const char* HD_DeltaMatrixRS232::HandlerGetLowGuardbandString()
{
  return "CZ all lowerguardband?";
}

const char* HD_DeltaMatrixRS232::HandlerSetHighGuardbandString()
{
  return "AE all upperguardband";
}

const char* HD_DeltaMatrixRS232::HandlerSetLowGuardbandString()
{
  return "AE all lowerguardband";
}

const char* HD_DeltaMatrixRS232::HandlerGetSoakTimeString()
{
  return "CZ soaktime?";
}

const char* HD_DeltaMatrixRS232::HandlerSetSoakTimeString()
{
  return "AE soaktime";
}

const char* HD_DeltaMatrixRS232::HandlerGetIntocontactorString()
{
  return "CZ intocontactor?";
}

const char* HD_DeltaMatrixRS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "off";
  char* onstate = "on";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_DeltaMatrixRS232::HandlerSetIntocontactorString(boolean onoff)
{
  if (onoff) { return "AE intocontactor on"; }
  else       { return "AE intocontactor off"; }
}

boolean HD_DeltaMatrixRS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_DeltaMatrixRS232::HandlerGetYieldString()
{
  return "CZ total yield?";
}

const char* HD_DeltaMatrixRS232::HandlerClearYieldString()
{
  return "AE total yield 0";
}

const char* HD_DeltaMatrixRS232::HandlerGetSortYieldString()    
{
  return "";
}

const char* HD_DeltaMatrixRS232::HandlerClearSortYieldString()
{
  return "AE total yield 0";
}

const char* HD_DeltaMatrixRS232::HandlerGetAutoReprobeString()
{
  return "CZ mask autoreprobe?";
}

const char* HD_DeltaMatrixRS232::HandlerRetractString()
{
  return "AE retract";
}

const char* HD_DeltaMatrixRS232::HandlerInsertString()
{
  return "AE contact";
}

const char* HD_DeltaMatrixRS232::HandlerGetJamNumberString()
{
  return "CZ jamnumber?";
}

const char* HD_DeltaMatrixRS232::HandlerGetTempEnableString()
{
  return "CZ tempcontrol?";
}

const char* HD_DeltaMatrixRS232::HandlerGetStatusString()
{
  return "CZ status?";
}

const char* HD_DeltaMatrixRS232::HandlerGetTypeString()
{
  return "CZ id?";
}

const char* HD_DeltaMatrixRS232::HandlerGetSiteMapString()
{
  return "CZ sitemap?";
}

const char* HD_DeltaMatrixRS232::HandlerGetNumSitesString()
{
  return "CZ numtestsites?";
}

const char* HD_DeltaMatrixRS232::HandlerGetIDString()
{
  return "CZ which?";
}

const char* HD_DeltaMatrixRS232::HandlerGetSWVersionString()
{
  return "CZ version?";
}

const char* HD_DeltaMatrixRS232::HandlerGetSocketDelayString()
{
  return "CZ tde?";
}

const char* HD_DeltaMatrixRS232::HandlerGetXDimString()
{
  return "CZ x maintraypitch?";
}

const char* HD_DeltaMatrixRS232::HandlerGetYDimString()
{
  return "CZ y maintraypitch?";
}

const char* HD_DeltaMatrixRS232::HandlerGetPkgString()
{

return "";
}

const char* HD_DeltaMatrixRS232::HandlerGetGTRString()
{
  return "";
}

const char* HD_DeltaMatrixRS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_DeltaMatrixRS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_DeltaMatrixRS232::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_DeltaMatrixRS232::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_DeltaMatrixRS232::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_DeltaMatrixRS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return "AE red mle 1"; }
  else       { return "AE red mle 0"; }
}

const char* HD_DeltaMatrixRS232::HandlerGetSecurityLevelString()
{
  return "";
}



int HD_DeltaMatrixRS232::HandlerNumberContactorTempZones()
{
  return 1;
}

int HD_DeltaMatrixRS232::HandlerEmptyStatusCheckValue()
{
  return 4;
}

int HD_DeltaMatrixRS232::HandlerDoorsStatusCheckValue()
{
  return 2048;
}

int HD_DeltaMatrixRS232::GetMaxHandlerBin()
{
  return 99;
}

int HD_DeltaMatrixRS232::GetMaxLegalHardBin()
{
  return 99;
}

int HD_DeltaMatrixRS232::GetHandlerRetestBin()
{
  return 0;
}

void HD_DeltaMatrixRS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 1;
  minor = 3;
}

int HD_DeltaMatrixRS232::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

//
// Matrix specific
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
boolean HD_DeltaMatrixRS232::HandlerCheckSRQMask(int expect)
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
boolean HD_DeltaMatrixRS232::HandlerSetSRQMask()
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
int HD_DeltaMatrixRS232::HandlerSRQByte(int default_val)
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
void HD_DeltaMatrixRS232::HandlerLotStart(TIScreenType screentype, const char* smslotnum)
{
}

/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_DeltaMatrixRS232::HandlerGetPackage()
{
    static char  response[HANDLERSTRSIZE] = "";
    return response;
}


/*****************************************************************************
* *** HandlerCheckHighGuard ***
*
*  DESCRIPTION: 
*****************************************************************************/
boolean HD_DeltaMatrixRS232::HandlerCheckHighGuard(int temperature)
{
    int     temp;
    boolean rtnval = TRUE;
    if (HandlerCheckTemp(AMBIENT_TEMP))
    {
        fprintf(stdout,  "HandlerTemp Set to 25C-No need to check High Guardband.\n");
        return TRUE;
    }
    temp = HandlerReadIntValue("CZ testsite upperguardband?");
    fprintf(stdout,  "Handler testsite HighGuard Band set to: %ddegC\n", temp);
    if (temp != temperature) rtnval = FALSE;

    temp = HandlerReadIntValue("CZ contactor upperguardband?");
    fprintf(stdout,  "Handler contactor HighGuard Band set to: %ddegC\n", temp);
    if (temp != temperature) rtnval = FALSE;

    temp = HandlerReadIntValue("CZ inp_shuttle upperguardband?");
    fprintf(stdout,  "Handler inp_shuttle HighGuard Band set to: %ddegC\n", temp);
    if (temp != temperature) rtnval = FALSE;

    temp = HandlerReadIntValue("CZ inp_chamber upperguardband?");
    fprintf(stdout,  "Handler inp_chamber HighGuard Band set to: %ddegC\n", temp);
    if (temp != temperature) rtnval = FALSE;

    temp = HandlerReadIntValue("CZ xfr_chamber upperguardband?");
    fprintf(stdout,  "Handler xfr_chamber HighGuard Band set to: %ddegC\n", temp);
    if (temp != temperature) rtnval = FALSE;

    return rtnval;
}

/*****************************************************************************
* *** HandlerCheckLowGuard ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_DeltaMatrixRS232::HandlerCheckLowGuard(int temperature)
{
    int     temp;
    boolean rtnval = TRUE;
    if (HandlerCheckTemp(AMBIENT_TEMP))
    {
        fprintf(stdout,  "HandlerTemp Set to 25C-No need to check High Guardband.\n");
        return TRUE;
    }
    temp = HandlerReadIntValue("CZ testsite lowerguardband?");
    fprintf(stdout,  "Handler testsite LowGuard Band set to: %ddegC\n", temp);
    if (temp != temperature) rtnval = FALSE;

    temp = HandlerReadIntValue("CZ contactor lowerguardband?");
    fprintf(stdout,  "Handler contactor LowGuard Band set to: %ddegC\n", temp);
    if (temp != temperature) rtnval = FALSE;

    temp = HandlerReadIntValue("CZ inp_shuttle lowerguardband?");
    fprintf(stdout,  "Handler inp_shuttle LowGuard Band set to: %ddegC\n", temp);
    if (temp != temperature) rtnval = FALSE;

    temp = HandlerReadIntValue("CZ inp_chamber lowerguardband?");
    fprintf(stdout,  "Handler inp_chamber LowGuard Band set to: %ddegC\n", temp);
    if (temp != temperature) rtnval = FALSE;

    temp = HandlerReadIntValue("CZ xfr_chamber lowerguardband?");
    fprintf(stdout,  "Handler xfr_chamber LowGuard Band set to: %ddegC\n", temp);
    if (temp != temperature) rtnval = FALSE;

    return rtnval;
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_DeltaMatrixRS232::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
    char    tempreadstring[HANDLERSTRSIZE] = "";
    int     HandlerGetTotalPartsSorted_result=0;

    HandlerQuery("CZ sortparts lotyield?", tempreadstring, HANDLERSTRSIZE, expect_no_response);
    HandlerGetTotalPartsSorted_result = atoi(tempreadstring);
    return HandlerGetTotalPartsSorted_result;
}

/*****************************************************************************
* *** HandlerCheckDoors ***
*
*  DESCRIPTION: Returns TRUE if all doors closed, FALSE if any door open
*****************************************************************************/
boolean HD_DeltaMatrixRS232::HandlerCheckDoors()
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
int HD_DeltaMatrixRS232::HandlerSortReadList(int *handlersummary, int totaltested)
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
boolean HD_DeltaMatrixRS232::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_DeltaMatrixRS232::HandlerGetHandlerStatus(char *handlerstatusstr)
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
    if (replyint == 0)                     HandlerGetHandlerStatus_result = HANDLER_HANGUP;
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
  }
  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}



/*****************************************************************************
* *** HandlerGetBinsForSort gets the BINs assigned to each handler SORT category
*
*  DESCRIPTION:
*****************************************************************************/
void HD_DeltaMatrixRS232::HandlerGetBinsForSort(char sort, boolean *binarray)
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
boolean HD_DeltaMatrixRS232::HandlerStartAutoRescreen(boolean *retestbinarray)
{
    char   response[HANDLERSTRSIZE] = ""; 
    HandlerQuery("CZ startautoretest?", response, HANDLERSTRSIZE, FALSE);
    if ((*response == 'd') || (*response == 'e') || (*response == 'f') || (*response == 'g') || (*response == 'h'))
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
void HD_DeltaMatrixRS232::HandlerDownloadJamStatistics(const char* jamstatsfile, char* handlerid)
{
}

/*****************************************************************************
* *** HandlerSetGTRMode
*
*  DESCRIPTION:
*    Set up gonetoretest mode of handler if it exists
*****************************************************************************/
boolean HD_DeltaMatrixRS232::HandlerSetGTRMode(boolean onoff)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckHandlerSetups
*
*  DESCRIPTION: Checks for all handler-specific mode or setup conditions required
*               by the USP. TRUE if all are OK, FALSE if any are wrong. Must 
*               provide screen output of errors so user can fix. 

*****************************************************************************/
boolean HD_DeltaMatrixRS232::HandlerCheckHandlerSetups()
{
  return TRUE;
}
