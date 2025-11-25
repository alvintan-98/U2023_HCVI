 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_DeltaRFSRS232.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:40
        PREVIOUS DELTA  : 11/20/12 14:32:36
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_DeltaRFSRS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_DeltaRFSRS232.cxx             ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     11/20/12    First release of Delta RFS handler   ***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_DeltaRFSRS232.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_DeltaRFSRS232::CRIT_JAM_STRS[256]  = {"10","15","16","122","123","124","125","126","127",
                                          "128","129","130","131","132","133","134","135","136","137","143","144","145","146","147",
                                          "148","149","150","151","152","153","154","155","156","157","158","159","160","161","162",
                                          "163","164","165", "166", "72","49","50","51","52","53","54","55","56","57","58","138",""};
                                                          

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_DeltaRFSRS232::CORE_JAM_STRS[256]  = {"5", "6", "7","8", "9","11","12","13","14","17","18","111","112","113","114",
                                          "139","140","141","142","10","15","16","122","123","124","125","126","127",
                                          "128","129","130","131","132","133","134","135","136","137","143","144","145","146","147",
                                          "148","149","150","151","152","153","154","155","156","157","158","159","160","161","162",
                                          "163","164","165", "166", "72","" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_DeltaRFSRS232::OUTP_JAM_STRS[256]  = {"24","25","26","27","28","29","30","31","32","33","34","35","36","37","38",
                                                         "39","40","41","42","43","44","45","46","47","48","61","62","63","73","78",
                                                         "79","80","81","82","83","88","94","97","109","167","168",
                                                         "49","50","51","52","53","54","55","56","57","58","138",""};


HD_DeltaRFSRS232::HD_DeltaRFSRS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_DeltaRFSRS232::~HD_DeltaRFSRS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_DeltaRFSRS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_DeltaRFSRS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_DeltaRFSRS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_DeltaRFSRS232::HandlerGetSPCTypeString()
{
  return "DR";
}

const char* HD_DeltaRFSRS232::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "RFS";
}

const char* HD_DeltaRFSRS232::HandlerGetStartString()
{
  return "AE start";
}

const char* HD_DeltaRFSRS232::HandlerGetStopString()
{
  return "AE stop";
}

const char* HD_DeltaRFSRS232::HandlerGetContactorSetPointString()
{
  return "CZ testsite setpoint?";
}

const char* HD_DeltaRFSRS232::HandlerSetContactorSetPointString()
{
  return "AE all setpoint";
}

const char* HD_DeltaRFSRS232::HandlerGetContactorActualTempString()
{
  return "CZ testsite masstemp?";
}

const char* HD_DeltaRFSRS232::HandlerGetHighGuardbandString()
{
  return "CZ testsite upperguardband?";
}

const char* HD_DeltaRFSRS232::HandlerGetLowGuardbandString()
{
  return "CZ testsite lowerguardband?";
}

const char* HD_DeltaRFSRS232::HandlerSetHighGuardbandString()
{
  return "AE all guardband";
}

const char* HD_DeltaRFSRS232::HandlerSetLowGuardbandString()
{
  return "AE all guardband";
}

const char* HD_DeltaRFSRS232::HandlerGetSoakTimeString()
{
  return "CZ soaktime?";
}

const char* HD_DeltaRFSRS232::HandlerSetSoakTimeString()
{
  return "AE soaktime";
}

const char* HD_DeltaRFSRS232::HandlerGetIntocontactorString()
{
  return "CZ intocontactor?";
}

const char* HD_DeltaRFSRS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "off";
  char* onstate = "on";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_DeltaRFSRS232::HandlerSetIntocontactorString(boolean onoff)
{
  if (onoff) { return "AE intocontactor on"; }
  else       { return "AE intocontactor off"; }
}

boolean HD_DeltaRFSRS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return TRUE;
}

const char* HD_DeltaRFSRS232::HandlerGetYieldString()
{
  return "CZ total yield?";
}

const char* HD_DeltaRFSRS232::HandlerClearYieldString()
{
  return "AE total yield 0";
}

const char* HD_DeltaRFSRS232::HandlerGetSortYieldString()    
{
  return "";
}

const char* HD_DeltaRFSRS232::HandlerClearSortYieldString()
{
  return "AE total yield 0";
}

const char* HD_DeltaRFSRS232::HandlerGetAutoReprobeString()
{
  return "CZ set autoreprobe?";
}

const char* HD_DeltaRFSRS232::HandlerRetractString()
{
  return "AE retract";
}

const char* HD_DeltaRFSRS232::HandlerInsertString()
{
  return "AE contact";
}

const char* HD_DeltaRFSRS232::HandlerGetJamNumberString()
{
  return "CZ jamnumber?";
}

const char* HD_DeltaRFSRS232::HandlerGetTempEnableString()
{
  return "CZ tempcontrol?";
}

const char* HD_DeltaRFSRS232::HandlerGetStatusString()
{
  return "CZ status?";
}

const char* HD_DeltaRFSRS232::HandlerGetTypeString()
{
  return "CZ id?";
}

const char* HD_DeltaRFSRS232::HandlerGetSiteMapString()
{
  return "";
}

const char* HD_DeltaRFSRS232::HandlerGetNumSitesString()
{
  return "";
}

const char* HD_DeltaRFSRS232::HandlerGetIDString()
{
  return "CZ which?";
}

const char* HD_DeltaRFSRS232::HandlerGetSWVersionString()
{
  return "CZ which?";
}

const char* HD_DeltaRFSRS232::HandlerGetSocketDelayString()
{
  return "CZ tde?";
}

const char* HD_DeltaRFSRS232::HandlerGetXDimString()
{
  return "CZ x maintraypitch?";
}

const char* HD_DeltaRFSRS232::HandlerGetYDimString()
{
  return "CZ y maintraypitch?";
}

const char* HD_DeltaRFSRS232::HandlerGetPkgString()
{

return "";
}

const char* HD_DeltaRFSRS232::HandlerGetGTRString()
{
  return "";
}

const char* HD_DeltaRFSRS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_DeltaRFSRS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_DeltaRFSRS232::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_DeltaRFSRS232::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_DeltaRFSRS232::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_DeltaRFSRS232::HandlerSetRedLightString(boolean onoff)
{
  return "";
}

const char* HD_DeltaRFSRS232::HandlerGetSecurityLevelString()
{
  return "";
}

int HD_DeltaRFSRS232::HandlerNumberContactorTempZones()
{
  return 1;
}

int HD_DeltaRFSRS232::HandlerEmptyStatusCheckValue()
{
  return 4;
}

int HD_DeltaRFSRS232::HandlerDoorsStatusCheckValue()
{
  return 2048;
}

int HD_DeltaRFSRS232::GetMaxHandlerBin()
{
  return 99;
}

int HD_DeltaRFSRS232::GetMaxLegalHardBin()
{
  return 99;
}

int HD_DeltaRFSRS232::GetHandlerRetestBin()
{
  return 0;
}

void HD_DeltaRFSRS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 3;
  minor = 3;
}

int HD_DeltaRFSRS232::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

//
// RFS specific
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
boolean HD_DeltaRFSRS232::HandlerCheckSRQMask(int expect)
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
boolean HD_DeltaRFSRS232::HandlerSetSRQMask()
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
int HD_DeltaRFSRS232::HandlerSRQByte(int default_val)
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
* *** HandlerCheckTempSetPoint ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_DeltaRFSRS232::HandlerCheckTempSetPoint(int testtempvalue)
{
    char inquiry[HANDLERSTRSIZE];
    int handlertemp;
    boolean alltempsOK = TRUE;
    sprintf(inquiry, HandlerGetContactorSetPointString());
    handlertemp = HandlerReadIntValue(inquiry);
    fprintf(stdout,  "Program Temperature Set to: %d degrees\n", testtempvalue);
    fprintf(stdout,  "Handler TestSite Set to: %d degrees\n", handlertemp);
    if (testtempvalue != handlertemp)
    { 
      alltempsOK = FALSE;
    }

    sprintf(inquiry, "CZ storage setpoint?");
    handlertemp = HandlerReadIntValue(inquiry);
    fprintf(stdout,  "Program Temperature Set to: %d degrees\n", testtempvalue);
    fprintf(stdout,  "Handler Storage Set to: %d degrees\n", handlertemp);
    if (testtempvalue != handlertemp)
    { 
      alltempsOK = FALSE;
    }
    return alltempsOK;
}


/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_DeltaRFSRS232::HandlerGetPackage()
{
    static char  response[HANDLERSTRSIZE] = "";
    return response;
}


/*****************************************************************************
* *** HandlerCheckHighGuard ***
*
*  DESCRIPTION: 
*****************************************************************************/
boolean HD_DeltaRFSRS232::HandlerCheckHighGuard(int temperature)
{
  int temp;
  char inquiry[HANDLERSTRSIZE];
  boolean alltempsOK = TRUE;


  if (HandlerCheckTemp(AMBIENT_TEMP))
  {
      fprintf(stdout,  "HandlerTemp Set to 25C-No need to check High Guardband.\n");
      return TRUE;
  }
  sprintf(inquiry, HandlerGetHighGuardbandString());
  temp = HandlerReadIntValue(inquiry);
  fprintf(stdout,  "Program Guardband Set to: %d degrees\n", temperature);
  fprintf(stdout,  "Handler TestSite Set to: %d degrees\n", temp);
  if (temperature != temp)
  { 
    alltempsOK = FALSE;
  }

  sprintf(inquiry, "CZ storage upperguardband?");
  temp = HandlerReadIntValue(inquiry);
  fprintf(stdout,  "Program Guardband Set to: %d degrees\n", temperature);
  fprintf(stdout,  "Handler Storage Set to: %d degrees\n", temp);
  if (temperature != temp)
  { 
    alltempsOK = FALSE;
  }
  return alltempsOK;
}

/*****************************************************************************
* *** HandlerCheckLowGuard ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_DeltaRFSRS232::HandlerCheckLowGuard(int temperature)
{
  int temp;
  char inquiry[HANDLERSTRSIZE];
  boolean alltempsOK = TRUE;

  if (HandlerCheckTemp(AMBIENT_TEMP))
  {
      fprintf(stdout,  "HandlerTemp Set to 25C-No need to check Low Guardband.\n");
      return TRUE;
  }
  sprintf(inquiry, HandlerGetLowGuardbandString());
  temp = HandlerReadIntValue(inquiry);
  fprintf(stdout,  "Program Guardband Set to: %d degrees\n", temperature);
  fprintf(stdout,  "Handler TestSite Set to: %d degrees\n", temp);
  if (temperature != temp)
  { 
    alltempsOK = FALSE;
  }

  sprintf(inquiry, "CZ storage lowerguardband?");
  temp = HandlerReadIntValue(inquiry);
  fprintf(stdout,  "Program Guardband Set to: %d degrees\n", temperature);
  fprintf(stdout,  "Handler Storage Set to: %d degrees\n", temp);
  if (temperature != temp)
  { 
    alltempsOK = FALSE;
  }
  return alltempsOK;
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_DeltaRFSRS232::HandlerGetTotalPartsSorted(boolean expect_no_response)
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
*  DESCRIPTION:  Special for RFS, must also check the Ambient Mode setting
*****************************************************************************/
boolean HD_DeltaRFSRS232::HandlerCheckTempEnabled()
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
boolean HD_DeltaRFSRS232::HandlerCheckDoors()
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
boolean HD_DeltaRFSRS232::HandlerCheckSiteMapEarlyExit()
{
  return FALSE;
}


/*****************************************************************************
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sorted units and total sorted units
*****************************************************************************/
int HD_DeltaRFSRS232::HandlerSortReadList(int *handlersummary, int totaltested)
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
boolean HD_DeltaRFSRS232::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_DeltaRFSRS232::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    char response[HANDLERSTRSIZE] = ""; 
    char inquiry[HANDLERSTRSIZE] = ""; 
    char handlerid[HANDLERSTRSIZE]=""; 
    char handlerswrev[HANDLERSTRSIZE]="";
    int index, strstart;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetIDString(),sizeof(inquiry)-1);

    index = 0;
    do 
    {
      handlerid[index] = response[index];
      index++;
    } while (!((index == HANDLERSTRSIZE-1) || (response[index] == ' ')));
    handlerid[index] = '\0';

    do 
    {
      index++;
    } while (!((index >= HANDLERSTRSIZE-1) || (response[index] != ' ')));

   if (index >= HANDLERSTRSIZE) 
   {
     handlerswrev[0] = '\0';
   }

   strstart = index;
   do 
   {
     if (index < HANDLERSTRSIZE) 
     {
       if (isdigit(response[index]))
       {
         handlerswrev[index - strstart] = response[index];
       }
     }
     index++;
   } while (!((index >= HANDLERSTRSIZE-1) || (response[index] == ' ')));

    handlerswrev[1 + index - strstart] = '\0';

    strcpy(phandler_typeID, handlerid); 
    strcpy(phandler_typeSWRev, handlerswrev);
}

/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_DeltaRFSRS232::HandlerGetHandlerStatus(char *handlerstatusstr)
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
    if (((replyint / 32) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_INPUT_OFF_EVENT;
    if (((replyint / 64) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_SORT_OFF_EVENT;
    if (((replyint / 512) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT;
    if (((replyint / 2) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if (((replyint / 4) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_EMPTY_EVENT;
    if (((replyint / 128) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_GUARDBAND_EVENT;
    if (((replyint / 1024) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_SOAK_EVENT;
    if (((replyint / 2048) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 8) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 16) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 256) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
  }
  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}


/*****************************************************************************
* *** HandlerCheckHandlerSetups
*
*  DESCRIPTION: Checks for all handler-specific mode or setup conditions required
*               by the USP. TRUE if all are OK, FALSE if any are wrong. Must 
*               provide screen output of errors so user can fix. 

*****************************************************************************/
boolean HD_DeltaRFSRS232::HandlerCheckHandlerSetups()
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
boolean HD_DeltaRFSRS232::HandlerDisableSpecialStates()
{
  return TRUE;
}

