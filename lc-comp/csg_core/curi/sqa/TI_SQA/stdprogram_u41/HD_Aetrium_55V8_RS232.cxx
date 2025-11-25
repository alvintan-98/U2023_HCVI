 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Aetrium_55V8_RS232.cxx                
        VERSION NO.     : 1.11
        FILE CREATED    : 11/29/12 14:31:40
        PREVIOUS DELTA  : 11/15/12 09:52:23
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Aetrium_55V8_RS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_Aetrium_55V8_RS232.cxx        ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  ags   1.1     06/07/10    Add LT9730 handler type              ***/
/***  dvo   1.2     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check        ***/
/***  dvo   1.3     09/11/10    Add HandlerGetIOMediaType and        ***/
/***                            HandlerSetSpecialSetups              ***/
/***  dvo   1.4     09/15/10    Fix loop in HandlerAddOneSiteMapSite ***/
/***                            to include the last site number      ***/
/***  dvo   1.5     11/17/10    Fix Red Light strings                ***/
/***  dvo   1.6     12/20/10    Correct MaxLostUnits calculation     ***/
/***  dvo   1.7     03/30/11    Update minimum handler sw rev        ***/
/***  phb   1.8     09/19/11    Remove unused variables in HandlerGet***/
/***                            PackageDimension                     ***/
/***  dvo   1.9     10/18/11    Change calc for MaxRule32Lost        ***/
/***  phb   1.10    11/04/11    Coverity fixes                       ***/
/***  dvo   1.11    11/15/12    Change priority of HandlerStatus bits***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_Aetrium_55V8_RS232.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void LogError(const char * fmt, ...);
void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
boolean     OnHardware();
int         ParseMultiTestYieldString(const char *handlerstring, int *summary, int maxbin);
int         GetTotalHardBinArray(int *binarray);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_Aetrium_55V8_RS232::CRIT_JAM_STRS[256]  = { "2904","2905","2906","2907","2908","2909","2910","2911","4400","4408","4401","4409",\
                                                             "4402","4410","4403","4411","4404","4412","4405","4413","4406","4414","4407","4415","" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_Aetrium_55V8_RS232::CORE_JAM_STRS[256]  = { "2904","2905","2906","2907","2908","2909","2910","2911","4400","4408","4401","4409",\
                                                             "4402","4410","4403","4411","4404","4412","4405","4413","4406","4414","4407","4415","" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_Aetrium_55V8_RS232::OUTP_JAM_STRS[256]  = { "" };



HD_Aetrium_55V8_RS232::HD_Aetrium_55V8_RS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{

}


HD_Aetrium_55V8_RS232::~HD_Aetrium_55V8_RS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_Aetrium_55V8_RS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_Aetrium_55V8_RS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_Aetrium_55V8_RS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_Aetrium_55V8_RS232::HandlerGetSPCTypeString()
{
  return "AA";
}

const char* HD_Aetrium_55V8_RS232::HandlerTypeString()   // Used to compare with return string from handler for TestSPC rule check
{
  return "Aetrium";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetStartString()
{
  return ""; //N.A
}

const char* HD_Aetrium_55V8_RS232::HandlerGetStopString()
{
  return ""; //N.A
}

const char* HD_Aetrium_55V8_RS232::HandlerGetContactorSetPointString()
{
  return "CZ all setpoint?";
}

const char* HD_Aetrium_55V8_RS232::HandlerSetContactorSetPointString()
{
  return "AE all setpoint";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetContactorActualTempString()
{
  return "CZ zone masstemp?";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetHighGuardbandString()
{
  return "CZ testsite guardband?";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetLowGuardbandString()
{
  return "CZ testsite guardband?";
}

const char* HD_Aetrium_55V8_RS232::HandlerSetHighGuardbandString()
{
  return "AE testsite guardband";
}

const char* HD_Aetrium_55V8_RS232::HandlerSetLowGuardbandString()
{
  return "AE testsite guardband";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetSoakTimeString()
{
  return "CZ soaktime?";
}

const char* HD_Aetrium_55V8_RS232::HandlerSetSoakTimeString()
{
  return "AE soaktime";
}

const char* HD_Aetrium_55V8_RS232::HandlerDisableAllSitesString()   
{
  return "AE disablesite 1,2,3,4";
}

const char* HD_Aetrium_55V8_RS232::HandlerDisableSiteString()   
{
  return "AE disablesite ";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetIntocontactorString()   
{
  return "CZ intocontactor?";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "OFF";
  char* onstate = "ON";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_Aetrium_55V8_RS232::HandlerSetIntocontactorString(boolean onoff) 
{
  if (onoff) { return "AE intocontactor on"; }
  else       { return "AE intocontactor off"; }
}

boolean HD_Aetrium_55V8_RS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return TRUE;
}

const char* HD_Aetrium_55V8_RS232::HandlerGetYieldString()
{
  return "CZ testerbin?";
}

const char* HD_Aetrium_55V8_RS232::HandlerClearYieldString()
{
  return "AE total yield 0";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetSortYieldString()
{
  return "CZ total sort?";
}

const char* HD_Aetrium_55V8_RS232::HandlerClearSortYieldString()
{
  return "AE total yield 0";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetAutoReprobeString()
{
  return ""; // N.A
}

const char* HD_Aetrium_55V8_RS232::HandlerRetractString()      
{
  return "AE retract";
}

const char* HD_Aetrium_55V8_RS232::HandlerInsertString()       
{
  return "AE contact";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetJamNumberString()   // Returns multiple <JAMID>'s "w,x,y,z"
{
  return "CZ jamnumber?";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetTempEnableString()
{
  return "CZ temp enable?";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetStatusString()
{
  return "CZ status?";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetTypeString()
{
  return "CZ id?";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetSiteMapString()
{
  return "CZ sitemap?";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetNumSitesString()   
{
  return ""; //N.A
}

const char* HD_Aetrium_55V8_RS232::HandlerGetIDString()         // Format is Y where 'Y' is HandlerID
{
  return "CZ which?";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetSWVersionString()  // Format is "PLC 3.3.2, GUI 3.3.1", we want the PLC
{
  return "CZ version?";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetSocketDelayString()
{
  return ""; //N.A
}

const char* HD_Aetrium_55V8_RS232::HandlerGetXDimString()
{
  return ""; //N.A
}

const char* HD_Aetrium_55V8_RS232::HandlerGetYDimString()
{
  return ""; //N.A
}

const char* HD_Aetrium_55V8_RS232::HandlerGetPkgString()
{
  return "CZ pkg?";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetGTRString()
{
  return "CZ gonetoretest?";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetGTVRString()
{
  return "CZ gonetoretest?";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetGTSString()
{
  return "CZ gts?";
}

const char* HD_Aetrium_55V8_RS232::HandlerSetGTREnableString()
{
  return "AE retestenable 1";
}

const char* HD_Aetrium_55V8_RS232::HandlerSetGTRDisableString()
{
  return "AE retestenable 0";
}

const char* HD_Aetrium_55V8_RS232::HandlerGetGTREnableString()
{
  return "CZ retestenable?";
}

const char* HD_Aetrium_55V8_RS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return "AE red light on"; }
  else       { return "AE red light off"; }
}

const char* HD_Aetrium_55V8_RS232::HandlerGetSecurityLevelString()
{
  return "CZ seclevel?";
}



int HD_Aetrium_55V8_RS232::HandlerNumberContactorTempZones()
{
  return 6;
}

int HD_Aetrium_55V8_RS232::HandlerEmptyStatusCheckValue()
{
  return 4128;   // Bit 5 AND 12
}

int HD_Aetrium_55V8_RS232::HandlerDoorsStatusCheckValue()
{
  return 2048; // Bit 11
}

int HD_Aetrium_55V8_RS232::GetMaxHandlerBin()
{
  return 32;
}

int HD_Aetrium_55V8_RS232::GetMaxLegalHardBin()
{
  return 32;
}

int HD_Aetrium_55V8_RS232::GetHandlerRetestBin()
{
  return 0; // AMRIT's notes: Bin identifier is 'RT', not an integer
}

void HD_Aetrium_55V8_RS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 3;
  minor = 8;
}

int HD_Aetrium_55V8_RS232::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//


//
// Aetrium specific
//



//
//  Overrides of HandlerDriver
//

/*****************************************************************************
* *** GetMaxHandlerRule32LostUnitsAllowed ***
*
*  DESCRIPTION:
*****************************************************************************/

int HD_Aetrium_55V8_RS232::GetMaxHandlerRule32LostUnitsAllowed(int sqty)
{
  if (sqty < 2500) return 13;
  return (int) (0.005*sqty + 0.5);   // Round 0.5% of sqty to nearest integer
}

/*****************************************************************************
* *** GetMaxHandlerRule10MissingUnitsAllowed ***
*
*  DESCRIPTION:
*****************************************************************************/

int HD_Aetrium_55V8_RS232::GetMaxHandlerRule10MissingUnitsAllowed()
{
  return 10;
}

/*****************************************************************************
* *** GetMaxHandlerRule28MissingUnitsAllowed ***
*
*  DESCRIPTION:
*****************************************************************************/

int HD_Aetrium_55V8_RS232::GetMaxHandlerRule28MissingUnitsAllowed()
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
char* HD_Aetrium_55V8_RS232::HandlerGetPackage()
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
void HD_Aetrium_55V8_RS232::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    char response[HANDLERSTRSIZE] = ""; 
    char inquiry[HANDLERSTRSIZE] = ""; 
    char handlerswrev[HANDLERSTRSIZE]="";

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetIDString(),sizeof(inquiry)-1);
    HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
    strcpy(phandler_typeID, response);

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetSWVersionString(),sizeof(inquiry)-1);
    HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
    sscanf(response, "%*s%s%*s", handlerswrev);

    strcpy(phandler_typeSWRev, handlerswrev);
}

/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_Aetrium_55V8_RS232::HandlerGetHandlerStatus(char *handlerstatusstr)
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
    if (((replyint / 4) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_INPUT_EMPTY_EVENT;
    if (((replyint / 32768) % 2) == 1)     HandlerGetHandlerStatus_result = HANDLER_LOADING_UNITS;
    if (((replyint / 16384) % 2) == 1)     HandlerGetHandlerStatus_result = HANDLER_SORTING_UNITS;
    if (((replyint / 1) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_INITIALIZE;
    if (((replyint / 512) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT;
    if (((replyint / 2) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if (((replyint / 32) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_EMPTY_EVENT;
    if (((replyint / 4096) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_EMPTY_EVENT;
    if (((replyint / 128) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_GUARDBAND_EVENT;
    if (((replyint / 1024) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_SOAK_EVENT;
    if (((replyint / 2048) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 16) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 8) % 2) == 1)         HandlerGetHandlerStatus_result = GONE_TO_RETEST_FULL_EVENT;
    if (((replyint / 256) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
  }
  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}



/*****************************************************************************
* *** HandlerGetPackageDimension
*
*  DESCRIPTION:
*****************************************************************************/
int HD_Aetrium_55V8_RS232::HandlerGetPackageDimension(int &DIMX, int &DIMY)
{
    return 0;
}

/*****************************************************************************
* *** HandlerCheckSiteMapVerifyMode
*
*  DESCRIPTION: Read handler site mapping value and compare to expected value
*****************************************************************************/
boolean HD_Aetrium_55V8_RS232::HandlerCheckSiteMapVerifyMode()
{
    return TRUE;
}

/*****************************************************************************
* *** HandlerSetSiteMapVerifyMode
*
*  DESCRIPTION: Initialize handler for site mapping.
*****************************************************************************/
boolean HD_Aetrium_55V8_RS232::HandlerSetSiteMapVerifyMode(int verifycount)
{
    return TRUE;
}

/*****************************************************************************
* *** HandlerClearSiteMapVerifyMode()
*
*  DESCRIPTION: Turn off site map mode of handler
*****************************************************************************/
boolean HD_Aetrium_55V8_RS232::HandlerClearSiteMapVerifyMode()
{
    return TRUE;
}

void HD_Aetrium_55V8_RS232::HandlerSetInitialSiteMapSites(int* sitelist, int maxsitecount)
{
  boolean foundfirstsite = FALSE;
  char inquiry[HANDLERSTRSIZE];

  char disablesites[HANDLERSTRSIZE] = "";
  memset(inquiry,0x00,sizeof(inquiry));
  strncpy(inquiry, HandlerDisableSiteString(),sizeof(inquiry)-1); 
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
        ii == maxsitecount ? sprintf(disablesites, "%s%d", inquiry, ii) : sprintf(disablesites, "%s%d,", inquiry, ii);
      }
    }
  }
  HandlerSet(disablesites);
}

void HD_Aetrium_55V8_RS232::HandlerAddOneSiteMapSite(int* sitelist, int currsite, int maxsitecount)
{
  char inquiry[HANDLERSTRSIZE];

  for (int ii=1; ii<= maxsitecount; ii++)
  {
    if ((ii > currsite) && sitelist[ii])
    {
      sprintf(inquiry, "AE enablesite %d", ii);
      HandlerSet(inquiry);
    }
  }
}


/*****************************************************************************
* *** HandlerAutoZ
*
*  DESCRIPTION: Perform Auto Contactor Learning process
*****************************************************************************/
void HD_Aetrium_55V8_RS232::HandlerAutoZ(char* autozresult)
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
char* HD_Aetrium_55V8_RS232::HandlerGetIOMediaType()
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
void HD_Aetrium_55V8_RS232::HandlerSetSpecialSetups()
{
}

/*****************************************************************************
* *** HandlerCheckHandlerSetups
*
*  DESCRIPTION: Checks for all handler-specific mode or setup conditions required
*               by the USP. TRUE if all are OK, FALSE if any are wrong. Must 
*               provide screen output of errors so user can fix. 

*****************************************************************************/
boolean HD_Aetrium_55V8_RS232::HandlerCheckHandlerSetups()
{
  char response[HANDLERSTRSIZE];
  HandlerQuery(HandlerGetGTREnableString(), response);            // Check GTR state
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
      HandlerQuery ("CZ gonetoretest?", response);
    }
  }
  HandlerQuery("CZ gts?", response);                     // Check GTS state           
  return TRUE;
}

/*****************************************************************************
* *** HandlerDisableSpecialStates
*
*  DESCRIPTION: Disables any special handler states like GTR and GTS that 
*               the USP may have initiated on the handler. 
*
*****************************************************************************/
boolean HD_Aetrium_55V8_RS232::HandlerDisableSpecialStates()
{
  return HandlerSetGTRMode(FALSE);
}

/*****************************************************************************
* *** HandlerCheckBinMixing
*
*  DESCRIPTION: Receives a list of BIN with GOOD/BAD assignment in program
*               for each BIN. Checks the Handler category groups to be sure 
*               no GOOD and BAD bins are mixed in a Handler Category. 

*****************************************************************************/
boolean HD_Aetrium_55V8_RS232::HandlerCheckBinMixing(boolean *passfailbinarray)
{
  return TRUE;
}

