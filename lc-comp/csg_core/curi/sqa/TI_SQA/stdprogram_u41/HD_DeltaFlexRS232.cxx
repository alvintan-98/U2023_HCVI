 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_DeltaFlexRS232.cxx                
        VERSION NO.     : 1.8
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 11/15/12 09:52:24
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_DeltaFlexRS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_DeltaFlexRS232.cxx            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     06/07/10    Add support for managing GTR mode    ***/
/***  dvo   1.3     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check        ***/
/***  dvo   1.4     03/30/11    Update minimum handler sw rev        ***/
/***  phb   1.5     09/12/11    Update minor software value to "0"   ***/
/***                            Change tempenabled string to "CZ tt" ***/
/***  dvo   1.6     10/05/11    Add HandlerAutomationCheck           ***/
/***  phb   1.7     11/04/11    Coverity fixes                       ***/
/***  dvo   1.8     11/15/12    Change priority of HandlerStatus bits***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_DeltaFlexRS232.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char*    HD_DeltaFlexRS232::CRIT_JAM_STRS[]          = { "8968","8969","8970","8972","8973","12803","12804","12805","" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char*    HD_DeltaFlexRS232::CORE_JAM_STRS[]          = { "8192","8194","8207","8445","8446","8447","8450","8452","8709","8961",\
                                                                   "8962","8963","8964","8965","8966","8967","8971","8974","8975","9217",\
                                                                   "9218","9219","9220","9221","9729","9730","9732","9733","8968","8969",\
                                                                   "8970","8972","8973","" };
  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char*    HD_DeltaFlexRS232::OUTP_JAM_STRS[]          = { "12288","12290","12292","12293","12303","12541","12542","12543","13057",\
                                                                   "13058","13313","13569","13570","13571","13572","13573","13574","13575",\
                                                                   "13576","14081","14337","14593","14594","14595","16384","16399","16637",\
                                                                   "16638","16639","20480","20495","20733","20734","20735","53248","53263",\
                                                                   "53501","53502","53503","53761","53762","54017","54018","54019","54273",\
                                                                   "54275","54276","57344","57359","57597","57598","57599","57857","57858",\
                                                                   "57859","57860","57861","57862","57863","57864","57865","57866","57870",\
                                                                   "57871","61440","61455","61693","61694","61695","12801","12802","12803",\
                                                                   "12804","12805","" };

HD_DeltaFlexRS232::HD_DeltaFlexRS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_DeltaFlexRS232::~HD_DeltaFlexRS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_DeltaFlexRS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_DeltaFlexRS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_DeltaFlexRS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_DeltaFlexRS232::HandlerGetSPCTypeString()
{
  return "DF";
}

const char* HD_DeltaFlexRS232::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "Flex";
}

const char* HD_DeltaFlexRS232::HandlerGetStartString()
{
  return "AE start";
}

const char* HD_DeltaFlexRS232::HandlerGetStopString()
{
  return "AE stop";
}

const char* HD_DeltaFlexRS232::HandlerGetContactorSetPointString()
{
  return "CZ testsite setpoint?";
}

const char* HD_DeltaFlexRS232::HandlerSetContactorSetPointString()
{
  return "AE testsite setpoint";
}

const char* HD_DeltaFlexRS232::HandlerGetContactorActualTempString()
{
  return "CZ tmp";
}

const char* HD_DeltaFlexRS232::HandlerGetHighGuardbandString()
{
  return "CZ testsite hg";
}

const char* HD_DeltaFlexRS232::HandlerGetLowGuardbandString()
{
  return "CZ testsite lg";
}

const char* HD_DeltaFlexRS232::HandlerSetHighGuardbandString()
{
  return "AE testsite hg";
}

const char* HD_DeltaFlexRS232::HandlerSetLowGuardbandString()
{
  return "AE testsite lg";
}

const char* HD_DeltaFlexRS232::HandlerGetSoakTimeString()
{
  return "CZ soaktime";
}

const char* HD_DeltaFlexRS232::HandlerSetSoakTimeString()
{
  return "AE soaktime";
}

const char* HD_DeltaFlexRS232::HandlerGetIntocontactorString()
{
  return "CZ intocontactor?";
}

const char* HD_DeltaFlexRS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "0 ";
  char* onstate = "1 ";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_DeltaFlexRS232::HandlerSetIntocontactorString(boolean onoff)
{
  if (onoff) { return "AE intocontactor on"; }
  else       { return "AE intocontactor off"; }
}

boolean HD_DeltaFlexRS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_DeltaFlexRS232::HandlerGetYieldString()
{
  return "CZ total yield";
}

const char* HD_DeltaFlexRS232::HandlerClearYieldString()
{
  return "AE total yield 0";
}

const char* HD_DeltaFlexRS232::HandlerGetSortYieldString()    
{
  return "";
}

const char* HD_DeltaFlexRS232::HandlerClearSortYieldString()
{
  return "AE total yield 0";
}

const char* HD_DeltaFlexRS232::HandlerGetAutoReprobeString()
{
  return "CZ mask autoreprobe";
}

const char* HD_DeltaFlexRS232::HandlerRetractString()
{
  return "AE retract 15";
}

const char* HD_DeltaFlexRS232::HandlerInsertString()
{
  return "AE retract 0";
}

const char* HD_DeltaFlexRS232::HandlerGetJamNumberString()
{
  return "CZ jamnumber";
}

const char* HD_DeltaFlexRS232::HandlerGetTempEnableString()
{
  return "CZ tc";
}

const char* HD_DeltaFlexRS232::HandlerGetStatusString()
{
  return "CZ status?";
}

const char* HD_DeltaFlexRS232::HandlerGetTypeString()
{
  return "CZ id?";
}

const char* HD_DeltaFlexRS232::HandlerGetSiteMapString()
{
  return "";
}

const char* HD_DeltaFlexRS232::HandlerGetNumSitesString()
{
  return "CZ numchucks?";
}

const char* HD_DeltaFlexRS232::HandlerGetIDString()
{
  return "CZ which?";
}

const char* HD_DeltaFlexRS232::HandlerGetSWVersionString()
{
  return "CZ which?";
}

const char* HD_DeltaFlexRS232::HandlerGetSocketDelayString()
{
  return "CZ sockettimeclose?";
}

const char* HD_DeltaFlexRS232::HandlerGetXDimString()
{
  return "";
}

const char* HD_DeltaFlexRS232::HandlerGetYDimString()
{
  return "";
}

const char* HD_DeltaFlexRS232::HandlerGetPkgString()
{

return "";
}

const char* HD_DeltaFlexRS232::HandlerGetGTRString()
{
  return "";
}

const char* HD_DeltaFlexRS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_DeltaFlexRS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_DeltaFlexRS232::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_DeltaFlexRS232::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_DeltaFlexRS232::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_DeltaFlexRS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return "AE red mle 1"; }
  else       { return "AE red mle 0"; }
}

const char* HD_DeltaFlexRS232::HandlerGetSecurityLevelString()
{
  return "";
}


int HD_DeltaFlexRS232::HandlerNumberContactorTempZones()
{
  return 4;
}

int HD_DeltaFlexRS232::HandlerEmptyStatusCheckValue()
{
  return 4;
}

int HD_DeltaFlexRS232::HandlerDoorsStatusCheckValue()
{
  return 2048;
}

int HD_DeltaFlexRS232::GetMaxHandlerBin()
{
  return 99;
}

int HD_DeltaFlexRS232::GetMaxLegalHardBin()
{
  return 99;
}

int HD_DeltaFlexRS232::GetHandlerRetestBin()
{
  return 0;
}

void HD_DeltaFlexRS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 15;
  minor = 0;
}

int HD_DeltaFlexRS232::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

//
// Flex specific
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
boolean HD_DeltaFlexRS232::HandlerCheckSRQMask(int expect)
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
boolean HD_DeltaFlexRS232::HandlerSetSRQMask()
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
int HD_DeltaFlexRS232::HandlerSRQByte(int default_val)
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
* *** HandlerAutomationCheck ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_DeltaFlexRS232::HandlerAutomationCheck()
{
    char response[HANDLERSTRSIZE]= "";
    boolean handlerautocheck = TRUE;
    HandlerQuery("CZ outputa atu", response);
    if (response[0] != '1') { handlerautocheck = FALSE; }
    return handlerautocheck;
}


/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_DeltaFlexRS232::HandlerGetPackage()
{
    static char  response[HANDLERSTRSIZE] = "";
    return response;
}


/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION: For FLEX, just return contactor tested parts
*****************************************************************************/
int HD_DeltaFlexRS232::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
    int     HandlerGetTotalPartsSorted_result=0;

    HandlerGetTotalPartsSorted_result = HandlerGetTotalPartsTested(expect_no_response);
    return HandlerGetTotalPartsSorted_result;
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for Flex, must also check the Ambient Mode setting
*****************************************************************************/
boolean HD_DeltaFlexRS232::HandlerCheckTempEnabled()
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
    HandlerQuery("CZ tt", response, HANDLERSTRSIZE, FALSE);
    if (*response == '0')
    {
       result = FALSE;
    }
    fprintf(stdout,  "HandlerCheckTempEnabled test at setpoint returned %s\n", response);
    return result;
}

/*****************************************************************************
* *** HandlerChucksEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_DeltaFlexRS232::HandlerChucksEnabled()
{
    int chucks = 0;
    char response[HANDLERSTRSIZE];

    HandlerQuery("CZ a killchuck", response);
    if (*response == '0') { chucks++; }

    HandlerQuery("CZ b killchuck", response);
    if (*response == '0') { chucks++; }

    HandlerQuery("CZ c killchuck", response);
    if (*response == '0') { chucks++; }

    HandlerQuery("CZ d killchuck", response);
    if (*response == '0') { chucks++; }

    fprintf(stdout,  "Handler has %d chucks enabled.", chucks);

    return chucks;
}

/*****************************************************************************
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sorted units and total sorted units
*****************************************************************************/
int HD_DeltaFlexRS232::HandlerSortReadList(int *handlersummary, int totaltested)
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
boolean HD_DeltaFlexRS232::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_DeltaFlexRS232::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    char response[HANDLERSTRSIZE] = ""; 
    char handlerid[HANDLERSTRSIZE]=""; 
    char handlerswrev[HANDLERSTRSIZE]="";
    int index;
    int strstart;

    HandlerQuery("CZ which?", response, HANDLERSTRSIZE, FALSE);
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
       handlerswrev[index - strstart] = response[index];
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
TIOEEEventType HD_DeltaFlexRS232::HandlerGetHandlerStatus(char *handlerstatusstr)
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
* *** HandlerDownloadJamStatistics ***
*
*  DESCRIPTION:
*    Download Handler Jam statistics to file in TI_apps directory
*****************************************************************************/
void HD_DeltaFlexRS232::HandlerDownloadJamStatistics(const char* jamstatsfile, char* handlerid)
{
}

/*****************************************************************************
* *** HandlerSetGTRMode
*
*  DESCRIPTION:
*    Set up gonetoretest mode of handler if it exists
*****************************************************************************/
boolean HD_DeltaFlexRS232::HandlerSetGTRMode(boolean onoff)
{
  return TRUE;
}

