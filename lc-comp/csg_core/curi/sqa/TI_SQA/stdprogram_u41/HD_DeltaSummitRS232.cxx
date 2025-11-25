
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_DeltaSummitRS232.cxx                
        VERSION NO.     : 1.19
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 10/06/12 12:04:44
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_DeltaSummitRS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_DeltaSummitRS232.cxx          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     05/07/10    Fix GuardBandLow string              ***/
/***  dvo   1.3     05/07/10    HandlerCheckSoakTime always return   ***/
/***                            TRUE                                 ***/
/***  dvo   1.4     06/07/10    Support changes to manage GTR mode   ***/
/***  dvo   1.5     06/30/10    Add Summit HandlerBinReadList        ***/
/***  dvo   1.6     07/01/10    Remove HandlerSort output statements ***/
/***  dvo   1.7     07/05/10    Default HandlerChucksEnabled to 4    ***/
/***  dvo   1.8     02/15/11    Remove chuck # debug output line     ***/
/***  dvo   1.9     03/30/11    Update minimum handler sw rev        ***/
/***  dvo   1.10    06/28/11    Return 1 from HandlerEnabledSites    ***/
/***  dvo   1.11    09/12/11    Add HandlerRedLight commands         ***/
/***  dvo   1.12    09/15/11    Remove jam 3991 from SPC List;       ***/
/***                            remove jam 3993 from Critical list   ***/
/***  phb   1.13    09/19/11    Remove unused variable  in HandlerGet***/
/***                            TotalPartsSorted                     ***/
/***  phb   1.14    09/20/11    Fix compile error                    ***/
/***  dvo   1.15    10/24/11    Correct jam code lists               ***/
/***  phb   1.16    11/04/11    Coverity fixes                       ***/
/***  phb   1.17    11/09/11    Coverity fix release                 ***/
/***  dvo   1.18    10/04/12    Add Summit specific HandlerReadID to ***/
/***                            get SW Rev correctly                 ***/
/***  dvo   1.19    10/06/12    Correct strtok in HandlerReadID      ***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_DeltaSummitRS232.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char*    HD_DeltaSummitRS232::CRIT_JAM_STRS[]        = {"2100","2105","2110","2115","2120","2125","2130","2135","2300","2305","2310","2315","2320",\
                                                                  "2325","2330","2335","3509","3531","3539","" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char*    HD_DeltaSummitRS232::CORE_JAM_STRS[]        = { "2006","2009","2019","3507","3512","3535","3993",\
                                                                   "2100","2105","2110","2115","2120","2125","2130","2135","" };
  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char*    HD_DeltaSummitRS232::OUTP_JAM_STRS[]        = { "1003","1004",\
                                                                   "2300","2305","2310","2315","2320",\
                                                                   "2325","2330","2335","3509","3531","3539","" };

HD_DeltaSummitRS232::HD_DeltaSummitRS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_DeltaSummitRS232::~HD_DeltaSummitRS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_DeltaSummitRS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_DeltaSummitRS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_DeltaSummitRS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_DeltaSummitRS232::HandlerGetSPCTypeString()
{
  return "DS";
}

const char* HD_DeltaSummitRS232::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "Summit";
}

const char* HD_DeltaSummitRS232::HandlerGetStartString()
{
  return "AE start";
}

const char* HD_DeltaSummitRS232::HandlerGetStopString()
{
  return "AE stop";
}

const char* HD_DeltaSummitRS232::HandlerGetContactorSetPointString()
{
  return "CZ setpoint?";
}

const char* HD_DeltaSummitRS232::HandlerSetContactorSetPointString()
{
  return "AE all setpoint";
}

const char* HD_DeltaSummitRS232::HandlerGetContactorActualTempString()
{
  return "CZ setpoint?";
}

const char* HD_DeltaSummitRS232::HandlerGetHighGuardbandString()
{
  return "CZ sgbh?";
}

const char* HD_DeltaSummitRS232::HandlerGetLowGuardbandString()
{
  return "CZ sgbl?";
}

const char* HD_DeltaSummitRS232::HandlerSetHighGuardbandString()
{
  return "AE sgbh";
}

const char* HD_DeltaSummitRS232::HandlerSetLowGuardbandString()
{
  return "AE sgbl";
}

const char* HD_DeltaSummitRS232::HandlerGetSoakTimeString()
{
  return "CZ atcsoaktime?";
}

const char* HD_DeltaSummitRS232::HandlerSetSoakTimeString()
{
  return "AE atcsoaktime";
}

const char* HD_DeltaSummitRS232::HandlerGetIntocontactorString()
{
  return "CZ intocontactor?";
}

const char* HD_DeltaSummitRS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "0 ";
  char* onstate = "1 ";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_DeltaSummitRS232::HandlerSetIntocontactorString(boolean onoff)
{
  if (onoff) { return "AE intocontactor 1"; }
  else       { return "AE intocontactor 0"; }
}

boolean HD_DeltaSummitRS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_DeltaSummitRS232::HandlerGetYieldString()
{
  return "";
}

const char* HD_DeltaSummitRS232::HandlerClearYieldString()
{
  return "AE yield cs";
}

const char* HD_DeltaSummitRS232::HandlerGetSortYieldString()    
{
  return "";
}

const char* HD_DeltaSummitRS232::HandlerClearSortYieldString()
{
  return "AE yield cs";
}

const char* HD_DeltaSummitRS232::HandlerGetAutoReprobeString()
{
  return "CZ arp?";
}

const char* HD_DeltaSummitRS232::HandlerRetractString()
{
  return "AE retract";
}

const char* HD_DeltaSummitRS232::HandlerInsertString()
{
  return "AE contact";
}

const char* HD_DeltaSummitRS232::HandlerGetJamNumberString()
{
  return "CZ jamnumber?";
}

const char* HD_DeltaSummitRS232::HandlerGetTempEnableString()
{
  return "CZ tc?";
}

const char* HD_DeltaSummitRS232::HandlerGetStatusString()
{
  return "CZ status?";
}

const char* HD_DeltaSummitRS232::HandlerGetTypeString()
{
  return "CZ id?";
}

const char* HD_DeltaSummitRS232::HandlerGetSiteMapString()
{
  return "";
}

const char* HD_DeltaSummitRS232::HandlerGetNumSitesString()
{
  return "CZ numtestsites?";
}

const char* HD_DeltaSummitRS232::HandlerGetIDString()
{
  return "CZ which?";
}

const char* HD_DeltaSummitRS232::HandlerGetSWVersionString()
{
  return "CZ id?";
}

const char* HD_DeltaSummitRS232::HandlerGetSocketDelayString()
{
  return "CZ sockettimeclose?";
}

const char* HD_DeltaSummitRS232::HandlerGetXDimString()
{
  return "";
}

const char* HD_DeltaSummitRS232::HandlerGetYDimString()
{
  return "";
}

const char* HD_DeltaSummitRS232::HandlerGetPkgString()
{
return "";
}

const char* HD_DeltaSummitRS232::HandlerGetGTRString()
{
  return "";
}

const char* HD_DeltaSummitRS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_DeltaSummitRS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_DeltaSummitRS232::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_DeltaSummitRS232::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_DeltaSummitRS232::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_DeltaSummitRS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return "AE red light on"; }
  else       { return "AE red light off"; }
}

const char* HD_DeltaSummitRS232::HandlerGetSecurityLevelString()
{
  return "";
}



int HD_DeltaSummitRS232::HandlerNumberContactorTempZones()
{
  return 1;
}

int HD_DeltaSummitRS232::HandlerEmptyStatusCheckValue()
{
  return 4;
}

int HD_DeltaSummitRS232::HandlerDoorsStatusCheckValue()
{
  return 2048;
}

int HD_DeltaSummitRS232::GetMaxHandlerBin()
{
  return 99;
}

int HD_DeltaSummitRS232::GetMaxLegalHardBin()
{
  return 99;
}

int HD_DeltaSummitRS232::GetHandlerRetestBin()
{
  return 0;
}

void HD_DeltaSummitRS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 3;
  minor = 10;
}

int HD_DeltaSummitRS232::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

//
// Summit specific
//



/*                                                                                        */
/* These are overrides when necessary of handler communications functions.                */
/* Only needed when this handler is DIFFERENT from the standard code in HandlerDriver.cxx */
/*                                                                                        */

/*****************************************************************************
* *** HandlerCheckSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_DeltaSummitRS232::HandlerCheckSoakTime(int expected)
{

    if (HandlerCheckTemp(AMBIENT_TEMP))
    {
        fprintf(stdout,  "HandlerTemp Set to 25C-No need to enable SoakTime.\n");
        return TRUE;
    }
    int actual = HandlerGetSoakTime();
    fprintf(stdout,  "Handler Soak Time set to: %d seconds, expected %d\n", actual, expected);
    return TRUE;
}

/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_DeltaSummitRS232::HandlerGetPackage()
{
    static char  response[HANDLERSTRSIZE] = "";
    return response;
}

/*****************************************************************************
* *** HandlerGetTotalPartsTested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_DeltaSummitRS232::HandlerGetTotalPartsTested(boolean expect_no_response)
{
    char    tempreadstring[HANDLERSTRSIZE] = "";
    int     binarray[HANDLERBINSIZE]; 
    int     HandlerGetTotalPartsTested_result=0;
    zstr    command;

    for (int ii=1;ii<=8;ii++)
    {
      command.reset()  << "CZ  " << ii;
      command  << " yield?" ;
      ms_sleep(SUMMIT_YIELD_WAIT);                 // Slow down loop to avoid overrunning handler
      HandlerQuery(command, tempreadstring, HANDLERSTRSIZE, TRUE);
      if (strstr(tempreadstring,":"))
        HandlerGetTotalPartsTested_result += ParseDeltaYieldString (tempreadstring, binarray, GetMaxHandlerBin(), HandlerYieldBinNumFirst());
    }

    return HandlerGetTotalPartsTested_result;
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_DeltaSummitRS232::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
    char    tempreadstring[HANDLERSTRSIZE] = "";
    int     HandlerGetTotalPartsSorted_result=0;
    zstr    command;

    for (char cc='a';cc<='i';cc++)
    {
      command.reset()  << "CZ  " << cc;
      command  << " sortstats?" ;
      ms_sleep(SUMMIT_YIELD_WAIT);                 // Slow down loop to avoid overrunning handler
      HandlerQuery(command, tempreadstring, HANDLERSTRSIZE, TRUE);
      HandlerGetTotalPartsSorted_result += atoi(tempreadstring);
    }
    return HandlerGetTotalPartsSorted_result;
}


/*****************************************************************************
* *** HandlerChucksEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_DeltaSummitRS232::HandlerChucksEnabled()
{
    int chucks = 4;
    return chucks;
}

/*****************************************************************************
* *** HandlerBinReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler bins and total tested units
*****************************************************************************/
int HD_DeltaSummitRS232::HandlerBinReadList(int *handlersummary, int totaltested)
{
  int handlertotaltested;
  zstr command;
  char tempreadstring[HANDLERSTRSIZE];
  int summitsocketbins[HANDLERBINSIZE];
  handlertotaltested=0;
  for (int index = 0; index <= MAXHANDLERBIN; index++) handlersummary[index] = 0;
  for (int ii=1;ii<=8;ii++)
  {
    ms_sleep(SUMMIT_YIELD_WAIT);                 // Slow down loop to avoid overrunning handler
    command.reset()  << "CZ  " << ii << " yield?";
    HandlerQuery(command, tempreadstring, HANDLERSTRSIZE, TRUE);
    if (strstr(tempreadstring,":"))
    {
      ParseDeltaYieldString (tempreadstring , summitsocketbins, GetMaxHandlerBin(), HandlerYieldBinNumFirst());
      for (int jj=1;jj < MAXHARDBIN; jj++)
      {  
        handlersummary[jj] += summitsocketbins[jj];
        handlertotaltested += summitsocketbins[jj];
      }
    }
  }
  return handlertotaltested;
}

/*****************************************************************************
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sorted units and total sorted units
*****************************************************************************/
int HD_DeltaSummitRS232::HandlerSortReadList(int *handlersummary, int totaltested)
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
boolean HD_DeltaSummitRS232::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_DeltaSummitRS232::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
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
      verptr = strtok(response, " ");              // Skip past the "Summit " part of the response
      verptr = strtok(NULL, " ");                  // with two steps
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
TIOEEEventType HD_DeltaSummitRS232::HandlerGetHandlerStatus(char *handlerstatusstr)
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
    if (((replyint / 16) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
    if (((replyint / 512) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT;
    if (((replyint / 2) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if (((replyint / 4) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_EMPTY_EVENT;
    if (((replyint / 128) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_GUARDBAND_EVENT;
    if (((replyint / 1024) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_SOAK_EVENT;
    if (((replyint / 2048) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 8) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 256) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
  }
  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}


/*****************************************************************************
* *** HandlerGetNumberOfEnabledSites
*
*  DESCRIPTION: Use HandlerGetEnabledSites and parse out the number of enabled sites
*****************************************************************************/

int HD_DeltaSummitRS232::HandlerGetNumberOfEnabledSites()
{
  return 1;
}


/*****************************************************************************
* *** HandlerDownloadJamStatistics ***
*
*  DESCRIPTION:
*    Download Handler Jam statistics to file in TI_apps directory
*****************************************************************************/
void HD_DeltaSummitRS232::HandlerDownloadJamStatistics(const char* jamstatsfile, char* handlerid)
{
}

/*****************************************************************************
* *** HandlerSetGTRMode
*
*  DESCRIPTION:
*    Set up gonetoretest mode of handler if it exists
*****************************************************************************/
boolean HD_DeltaSummitRS232::HandlerSetGTRMode(boolean onoff)
{
  return TRUE;
}

