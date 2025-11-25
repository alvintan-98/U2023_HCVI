 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Yokogawa_HS2040_RS232.cxx                
        VERSION NO.     : 1.15
        FILE CREATED    : 11/29/12 14:31:37
        PREVIOUS DELTA  : 11/15/12 09:52:27
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Yokogawa_HS2040_RS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_Yokogawa_HS2040_RS232.cxx     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/10    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     06/07/10    Support for managing GTR mode; Change***/
/***                            "CZ sm?" to "CZ sitemap?"; Fix for   ***/
/***                            package dimension in millimeters; Fix***/
/***                            for "CZ svc?" non-existent query     ***/
/***  dvo   1.3     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check        ***/
/***  dvo   1.4     08/03/10    Change HandlerInsertAllDevices loop  ***/
/***                            to retry insert command              ***/
/***  dvo   1.5     10/16/10    Add HandlerChucksEnabled and         ***/
/***                            HandlerGetEnabledSites to account for***/
/***                            special Yokogawa HS2040 commands     ***/
/***  dvo   1.6     11/17/10    Correct RedLight strings             ***/
/***  dvo   1.7     12/28/10    Turn off SVC early exit for HS2040   ***/
/***  dvo   1.8     01/18/11    Change HS2040 status bit 2 to        ***/
/***                            HANDLER_INPUT_EMPTY                  ***/
/***  dvo   1.9     03/01/11    Change Min SWRev to 58.03            ***/
/***  dvo   1.10    05/15/11    Do not set Intocontactor FALSE after ***/
/***                            retract. This causes HS2040 to       ***/
/***                            reinsert the devices.                ***/
/***  dvo   1.11    06/20/11    Change HS2040 MaxBin to 99           ***/
/***  phb   1.12    09/19/11    Remove unused variables in Handler   ***/
/***                            RetractAllDevices,HandlerInsertAll   ***/
/***                            Device and HandlerSetSiteMapVerify   ***/
/***                            Mode.                                ***/
/***  dvo   1.13    10/24/11    Correct jam code lists               ***/
/***  phb   1.14    11/07/11    Coverity fixes                       ***/
/***  dvo   1.15    11/15/12    Change priority of HandlerStatus bits***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_Yokogawa_HS2040_RS232.hxx"
/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

boolean     OnHardware();
void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_Yokogawa_HS2040_RS232::CRIT_JAM_STRS[256]  = { "265","266","267","268","269","270","271","272","361","362","363","364","365","366","367",\
                                                                  "368","465","466","467","468","469","470","471","472","473","474","475","476","477","478",\
                                                                  "479","480","481","482","483","484","485","486","487","488","489","490","491","492","493",\
                                                                  "494","495","496","650","651","655","" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_Yokogawa_HS2040_RS232::CORE_JAM_STRS[256]  = { "544","554","555","556","557","577","578","579","589","590","591","592","593","594","595",\
                                                                  "596","465","466","467","468","469","470","471","472","473","474","475","476","477","478",\
                                                                  "479","480","481","482","483","484","485","486","487","488","489","490","491","492","493",\
                                                                  "494","495","496","513","514","515","516","650","" };  

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_Yokogawa_HS2040_RS232::OUTP_JAM_STRS[256]  = { "257","258","259","260","261","262","263","264","273","274","275","276","285","286","287",\
                                                                  "292","293","294","299","300","324","325","326","327","333","334","335","336","353","354",\
                                                                  "355","356","357","358","359","360","369","370","371","372","377","378",\
                                                                  "379","384","385","386","391","392","410","411","412","413","418","419","420","421","539",\
                                                                  "642","644","645","652","653","656","657","658","659","660","663","665",\
                                                                  "265","266","267","268","269","270","271","272","277","278","279","280",\
                                                                  "281","282","283","284","361","362","363","364","365","366","367","368","373","374","375",\
                                                                  "376","651","655","666","667","668","669","712","713","714","715","" }; 



HD_Yokogawa_HS2040_RS232::HD_Yokogawa_HS2040_RS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_Yokogawa_HS2040_RS232::~HD_Yokogawa_HS2040_RS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_Yokogawa_HS2040_RS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_Yokogawa_HS2040_RS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_Yokogawa_HS2040_RS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetSPCTypeString()
{
  return "YH";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "HS2040";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetStartString()
{
  return "AE start";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetStopString()
{
  return "AE stop";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetContactorSetPointString()
{
  return "CZ all setpoint?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerSetContactorSetPointString()
{
  return "AE all setpoint";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetContactorActualTempString()
{
  return "CZ testsite masstemp?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetHighGuardbandString()
{
  return "CZ upperguardband?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetLowGuardbandString()
{
  return "CZ lowerguardband?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerSetHighGuardbandString()
{
  return "AE all guardband";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerSetLowGuardbandString()
{
  return "AE all guardband";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetSoakTimeString()
{
  return "CZ soaktime?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerSetSoakTimeString()
{
  return "AE soaktime";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetIntocontactorString()
{
  return "CZ intocontactor?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "off";
  char* onstate = "on";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_Yokogawa_HS2040_RS232::HandlerSetIntocontactorString(boolean onoff)
{
  if (onoff) { return "AE intocontactor on"; }
  else       { return "AE intocontactor off"; }
}

boolean HD_Yokogawa_HS2040_RS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return TRUE;
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetYieldString()
{
  return "CZ total yield?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerClearYieldString()
{
  return "AE total yield 0";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetSortYieldString()    
{
  return "";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerClearSortYieldString()
{
  return "AE total yield 0";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetAutoReprobeString()
{
  return "CZ autoreprobe?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerRetractString()
{
  return "AE retract";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerInsertString()
{
  return "AE contact";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetJamNumberString()
{
  return "CZ jamnumber?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetTempEnableString()
{
  return "CZ all heat?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetStatusString()
{
  return "CZ status?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetTypeString()
{
  return "CZ id?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetSiteMapString()
{
  return "CZ sitemap?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetNumSitesString()
{
  return "CZ numtestsites?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetIDString()
{
  return "CZ which?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetSWVersionString()
{
  return "CZ version?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetSocketDelayString()
{
  return "";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetXDimString()
{
  return "CZ x inputtraypitch?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetYDimString()
{
  return "CZ y inputtraypitch?";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetPkgString()
{

return "";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetGTRString()
{
  return "";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_Yokogawa_HS2040_RS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return "AE alarm"; }
  else       { return ""; }
}

const char* HD_Yokogawa_HS2040_RS232::HandlerGetSecurityLevelString()
{
  return "";
}



int HD_Yokogawa_HS2040_RS232::HandlerNumberContactorTempZones()
{
  return 1;
}

int HD_Yokogawa_HS2040_RS232::HandlerEmptyStatusCheckValue()
{
  return 4096;
}

int HD_Yokogawa_HS2040_RS232::HandlerDoorsStatusCheckValue()
{
  return 2048;
}

int HD_Yokogawa_HS2040_RS232::GetMaxHandlerBin()
{
  return 99;
}

int HD_Yokogawa_HS2040_RS232::GetMaxLegalHardBin()
{
  return 99;
}

int HD_Yokogawa_HS2040_RS232::GetHandlerRetestBin()
{
  return 0;
}

void HD_Yokogawa_HS2040_RS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 58;
  minor = 02;
}

int HD_Yokogawa_HS2040_RS232::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

boolean HD_Yokogawa_HS2040_RS232::PackageDimensionInInches()              // Return true if package dimension in inches, false is millimeters
{
  return FALSE;
}


//
// Castle specific
//


/*                                                                                        */
/* These are overrides when necessary of handler communications functions.                */
/* Only needed when this handler is DIFFERENT from the standard code in HandlerDriver.cxx */
/*                                                                                        */


/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HD_Yokogawa_HS2040_RS232::HandlerGetPackage()
{
    static char  response[HANDLERSTRSIZE] = "";
    return response;
}

/*****************************************************************************
* *** HandlerRetractAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Yokogawa_HS2040_RS232::HandlerRetractAllDevices(int numloadedsites)
{
    char inquiry[HANDLERSTRSIZE];

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerRetractString(),sizeof(inquiry)-1);
    if (!OnHardware())
    {    fprintf(stdout,  "Retract all Devices will not work in Simulator\n");
        return FALSE;
    }
    HandlerSet(HandlerSetIntocontactorString(TRUE));
    HandlerSet(inquiry);

    fprintf(stdout,  "Handler to Retract devices for MiniDiags/BoardCheck\n");
    return TRUE;
}


/*****************************************************************************
* *** HandlerInsertAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Yokogawa_HS2040_RS232::HandlerInsertAllDevices(int numloadedsites, boolean programloaddone)
{
    boolean HandlerInsertAllDevices_result = TRUE;
    char inquiry[HANDLERSTRSIZE];
    int retrycounter = 0;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerInsertString(),sizeof(inquiry)-1);
    HandlerSet(HandlerSetIntocontactorString(TRUE));
    HandlerSet(inquiry);
    HandlerSet(HandlerSetIntocontactorString(FALSE));
    while (!HandlerHasParts())
    {   
      if (retrycounter >= 5) 
      {
        HandlerSet(HandlerSetIntocontactorString(TRUE));
        HandlerSet(inquiry);
        HandlerSet(HandlerSetIntocontactorString(FALSE));
        fprintf(stdout, "Handler did not respond to insert command after %d seconds. Trying AGAIN!\n", retrycounter);
        retrycounter = 0;
      }
      fprintf(stdout,  "Waiting for a device to be inserted into the contactor.\n");
      sleep(1);
      retrycounter++;
    }

    fprintf(stdout,  "Handler to Insert device for test after MiniDiags/BoardCheck \n");
    return HandlerInsertAllDevices_result;
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_Yokogawa_HS2040_RS232::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
  return 0;
}

/*****************************************************************************
* *** HandlerCheckSiteMapEarlyExit ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Yokogawa_HS2040_RS232::HandlerCheckSiteMapEarlyExit()
{
  return FALSE;
}


/*****************************************************************************
* *** HandlerChucksEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_Yokogawa_HS2040_RS232::HandlerChucksEnabled()
{
    int chucks = 0;
    char   response[HANDLERSTRSIZE] = "";
    char   inquiry[HANDLERSTRSIZE] = "";
    char*  respptr;
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetNumSitesString(),sizeof(inquiry)-1);

    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      respptr = strtok(response, ",");
      while (respptr != NULL)
      {
        chucks++;
        respptr = strtok(NULL, ",");
      }
    }
    return chucks;
}

/*****************************************************************************
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sorted units and total sorted units
*****************************************************************************/
int HD_Yokogawa_HS2040_RS232::HandlerSortReadList(int *handlersummary, int totaltested)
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
boolean HD_Yokogawa_HS2040_RS232::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_Yokogawa_HS2040_RS232::HandlerGetHandlerStatus(char *handlerstatusstr)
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
    if (((replyint / 4) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_INPUT_EMPTY_EVENT;
    if (((replyint / 16384) % 2) == 1)     HandlerGetHandlerStatus_result = HANDLER_LOADING_UNITS;
    if (((replyint / 32768) % 2) == 1)     HandlerGetHandlerStatus_result = HANDLER_SORTING_UNITS;
    if (((replyint / 64) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_INITIALIZE;
    if (((replyint / 512) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT;
    if (((replyint / 2) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if (((replyint / 4096) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_EMPTY_EVENT;
    if (((replyint / 128) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_GUARDBAND_EVENT;
    if (((replyint / 1024) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_SOAK_EVENT;
    if (((replyint / 2048) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 256) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
  }
  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}

/*****************************************************************************
* *** HandlerGetEnabledSites
*
*  DESCRIPTION: set the handler enabled sites array.
*****************************************************************************/
void  HD_Yokogawa_HS2040_RS232::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
{
    char   response[HANDLERSTRSIZE] = ""; 
    issitemaprfs = 1;
    numdisabledsites = 0;

    HandlerQuery(HandlerGetNumSitesString(), response, HANDLERSTRSIZE, TRUE);
    strcpy(enabledsites,response);
    handlernumsites = HandlerChucksEnabled();
}



/*****************************************************************************
* *** HandlerSetSiteMapVerifyMode
*
*  DESCRIPTION: Initialize handler for site mapping.
*****************************************************************************/
boolean HD_Yokogawa_HS2040_RS232::HandlerSetSiteMapVerifyMode(int verifycount)
{
    char inquiry[HANDLERSTRSIZE];
    HandlerSet("@SVCE");
    sprintf(inquiry, "AE svc %d", verifycount);
    HandlerSet(inquiry);
    return TRUE;
}

/*****************************************************************************
* *** HandlerSetGTRMode
*
*  DESCRIPTION:
*    Set up gonetoretest mode of handler if it exists
*****************************************************************************/
boolean HD_Yokogawa_HS2040_RS232::HandlerSetGTRMode(boolean onoff)
{
  return TRUE;
}

