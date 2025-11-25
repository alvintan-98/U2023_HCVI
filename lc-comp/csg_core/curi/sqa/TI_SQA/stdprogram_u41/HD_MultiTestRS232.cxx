 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_MultiTestRS232.cxx                
        VERSION NO.     : 1.8
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 11/09/11 10:19:11
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_MultiTestRS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_MultiTestRS232.cxx            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     05/19/10    Fix retract/insert all strtok loop   ***/
/***                            assignment to string bug             ***/
/***  dvo   1.3     06/07/10    Add support for GTR management       ***/
/***  dvo   1.4     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check        ***/
/***  dvo   1.5     12/20/10    Correct MaxLostUnits calculation     ***/
/***  phb   1.6     09/19/11    Remove unused variables in HandlerGet***/
/***                            TotalPartsUntested, HandlerReadID and***/
/***                            HandlerGetPackageDimension           ***/
/***  dvo   1.7     10/18/11    Change calc for MaxRule32Lost        ***/
/***  phb   1.8     11/04/11    Coveriyt fixes                       ***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_MultiTestRS232.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void LogError(const char * fmt, ...);
void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
boolean     OnHardware();
int         ParseMultiTestYieldString(const char *handlerstring, int *summary, int maxbin);
int         GetTotalHardBinArray(int *binarray);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_MultiTestRS232::CRIT_JAM_STRS[256]  = {"H035E050","H035E051","H036E050","H036E051","H037E050","H037E051","H038E050","H038E051","U060E001","" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_MultiTestRS232::CORE_JAM_STRS[256]  = {"H035E050","H035E051","H036E050","H036E051","H037E050","H037E051","H038E050","H038E051","" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_MultiTestRS232::OUTP_JAM_STRS[256]  = {"U060E001","" };



HD_MultiTestRS232::HD_MultiTestRS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{

}


HD_MultiTestRS232::~HD_MultiTestRS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_MultiTestRS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_MultiTestRS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_MultiTestRS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_MultiTestRS232::HandlerGetSPCTypeString()
{
  return "MA";
}

const char* HD_MultiTestRS232::HandlerTypeString()   // Used to compare with return string from handler for TestSPC rule check
{
  return "MT 8503";
}

const char* HD_MultiTestRS232::HandlerGetStartString()
{
  return "AW";
}

const char* HD_MultiTestRS232::HandlerGetStopString()
{
  return "AX";
}

const char* HD_MultiTestRS232::HandlerGetContactorSetPointString()
{
  return "CST";
}

const char* HD_MultiTestRS232::HandlerSetContactorSetPointString()
{
  return "AA1";
}

const char* HD_MultiTestRS232::HandlerGetContactorActualTempString()
{
  return "DF1";
}

const char* HD_MultiTestRS232::HandlerGetHighGuardbandString()
{
  return "CSWA2";
}

const char* HD_MultiTestRS232::HandlerGetLowGuardbandString()
{
  return "CSWA2";
}

const char* HD_MultiTestRS232::HandlerSetHighGuardbandString()
{
  return "AB";
}

const char* HD_MultiTestRS232::HandlerSetLowGuardbandString()
{
  return "AB";
}

const char* HD_MultiTestRS232::HandlerGetSoakTimeString()
{
  return "CSSA";
}

const char* HD_MultiTestRS232::HandlerSetSoakTimeString()
{
  return "AC";
}

const char* HD_MultiTestRS232::HandlerGetIntocontactorString()    // On MT, just check to see if any sites are enabled
{
  return "CN";
}

const char* HD_MultiTestRS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "1";
  char* onstate = "1";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_MultiTestRS232::HandlerSetIntocontactorString(boolean onoff)  
{
  if (onoff) { return "EC1"; }
  else       { return "EC0"; }
}

boolean HD_MultiTestRS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HD_MultiTestRS232::HandlerGetYieldString()
{
  return "CZTPA";
}

const char* HD_MultiTestRS232::HandlerClearYieldString()
{
  return "AZPY";
}

const char* HD_MultiTestRS232::HandlerGetSortYieldString()
{
  return "CZSPA";
}

const char* HD_MultiTestRS232::HandlerClearSortYieldString()
{
  return "AZPY";
}

const char* HD_MultiTestRS232::HandlerGetAutoReprobeString()
{
  return "CSR";
}

const char* HD_MultiTestRS232::HandlerRetractString()      // Needs site argument, must do one at a time
{
  return "BB";
}

const char* HD_MultiTestRS232::HandlerInsertString()       // Needs site argument, must do one at a time
{
  return "BC";
}

const char* HD_MultiTestRS232::HandlerGetJamNumberString()   // Returns <JAMID>_TEXTSTRING
{
  return "DD";
}

const char* HD_MultiTestRS232::HandlerGetTempEnableString()
{
  return "CK";
}

const char* HD_MultiTestRS232::HandlerGetStatusString()
{
  return "CKLD";
}

const char* HD_MultiTestRS232::HandlerGetTypeString()
{
  return "CD";
}

const char* HD_MultiTestRS232::HandlerGetSiteMapString()
{
  return "CQO";
}

const char* HD_MultiTestRS232::HandlerGetNumSitesString()   
{
  return "CF";
}

const char* HD_MultiTestRS232::HandlerGetIDString()         // Format is MULTITEST MT9918x, YYY... where YYY is HandlerID
{
  return "CD";
}

const char* HD_MultiTestRS232::HandlerGetSWVersionString()  // Format is ....Vxx.yy, we want everything after the V
{
  return "CMA";
}

const char* HD_MultiTestRS232::HandlerGetSocketDelayString()
{
  return "CSOT";
}

const char* HD_MultiTestRS232::HandlerGetXDimString()
{
  return "";
}

const char* HD_MultiTestRS232::HandlerGetYDimString()
{
  return "";
}

const char* HD_MultiTestRS232::HandlerGetPkgString()
{
  return "";
}

const char* HD_MultiTestRS232::HandlerGetGTRString()
{
  return "";
}

const char* HD_MultiTestRS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_MultiTestRS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_MultiTestRS232::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_MultiTestRS232::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_MultiTestRS232::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_MultiTestRS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return ""; }
  else       { return ""; }
}

const char* HD_MultiTestRS232::HandlerGetSecurityLevelString()
{
  return "";
}



int HD_MultiTestRS232::HandlerNumberContactorTempZones()
{
  return 1;
}

int HD_MultiTestRS232::HandlerEmptyStatusCheckValue()
{
  return 4096;   // Bit 12, 2**12
}

int HD_MultiTestRS232::HandlerDoorsStatusCheckValue()
{
  return 0;
}

int HD_MultiTestRS232::GetMaxHandlerBin()
{
  return 31;
}

int HD_MultiTestRS232::GetMaxLegalHardBin()
{
  return 30;
}

int HD_MultiTestRS232::GetHandlerRetestBin()
{
  return 31;
}

const char* HD_MultiTestRS232::GetPollForPartsQueryString()
{
  const char* qstr = "CEC";
  return qstr;
}

void HD_MultiTestRS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 2;
  minor = 89;
}

int HD_MultiTestRS232::HandlerOperatorSecurityLevelValue()
{
  return 1;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//

boolean HD_MultiTestRS232::IsSPCHandler()           // Default is to assume it is an SPCHandler, override to turn off
{
  return FALSE;
}

//
// MultiTest specific
//



//
//  Overrides of HandlerDriver
//

/*****************************************************************************
* *** GetMaxHandlerRule32LostUnitsAllowed ***
*
*  DESCRIPTION:
*****************************************************************************/

int HD_MultiTestRS232::GetMaxHandlerRule32LostUnitsAllowed(int sqty)
{
  if (sqty < 2500) return 13;
  return (int) (0.005*sqty + 0.5);   // Round 0.5% of sqty to nearest integer
}

/*****************************************************************************
* *** GetMaxHandlerRule10MissingUnitsAllowed ***
*
*  DESCRIPTION:
*****************************************************************************/

int HD_MultiTestRS232::GetMaxHandlerRule10MissingUnitsAllowed()
{
  return 10;
}

/*****************************************************************************
* *** GetMaxHandlerRule28MissingUnitsAllowed ***
*
*  DESCRIPTION:
*****************************************************************************/

int HD_MultiTestRS232::GetMaxHandlerRule28MissingUnitsAllowed()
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
char* HD_MultiTestRS232::HandlerGetPackage()
{
    static char  response[HANDLERSTRSIZE] = "";
    return response;
}


/*****************************************************************************
* *** HandlerSetIntocontactor ***
*
*  DESCRIPTION:
*    Function to Enable/Disable the handler contactor. Passing a "TRUE"
*    will DISABLE the contactor, "FALSE" will ENABLE the contactor.
*****************************************************************************/
boolean HD_MultiTestRS232::HandlerSetIntocontactor(boolean disable)
{
    char inquiry[HANDLERSTRSIZE];
    static char enablesites[HANDLERSTRSIZE]= "1;2;3;4;5;6;7;8";      // Static so that we remember the enablesites
    boolean result = TRUE;
    if (disable)
    {
      HandlerQuery("CN", enablesites);   // Save the enabled sites if we are disabling
    }
    
    sprintf(inquiry, "%s%s",  HandlerSetIntocontactorString(disable), enablesites);

    HandlerSet(inquiry);
    if (disable)
        fprintf(stdout, "HANDLER CONTACTOR IS DISABLED. YOU MAY LOAD PARTS.\n");
    else
        fprintf(stdout, "HANDLER CONTACTOR IS ENABLED.\n");
    return result;
}


/*****************************************************************************
* *** HandlerCheckIntocontactor ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_MultiTestRS232::HandlerCheckIntocontactor(boolean disable)
{
    char inquiry[HANDLERSTRSIZE];
    char       response[HANDLERSTRSIZE] = ""; 
    boolean result = TRUE;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetIntocontactorString(),sizeof(inquiry)-1);

    HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
    if (disable)
    {
      if (strlen(response) > 0) { result = FALSE; }         // Should be no sites enabled
    }
    else
    {
      if (strlen(response) == 0) { result = FALSE; }        // At least some sites should be enabled
    }
    return result;
}


/*****************************************************************************
* *** HandlerRetractAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_MultiTestRS232::HandlerRetractAllDevices(int numloadedsites)
{
    char inquiry[HANDLERSTRSIZE];
    char response[HANDLERSTRSIZE];

    if (!OnHardware())
    {    fprintf(stdout,  "Retract all Devices will not work in Simulator\n");
        return FALSE;
    }
    HandlerQuery("CE", response);
    char* site = strtok(response, ";");
    while (site != NULL)                         // Cycle through all ready sites and open the socket
    {
      sprintf(inquiry, "%s%s", HandlerRetractString(), site);
      HandlerSet(inquiry);
      site = strtok(NULL, ";");
    }

    while(HandlerHasParts())
    {
      fprintf(stdout, "Waiting for all parts to be retracted.\n");
      sleep(1);
    }

    fprintf(stdout,  "Handler to Retract devices for MiniDiags/BoardCheck\n");
    return TRUE;
}


/*****************************************************************************
* *** HandlerInsertAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_MultiTestRS232::HandlerInsertAllDevices(int numloadedsites, boolean programloaddone)
{
    char response[HANDLERSTRSIZE]= "";
    boolean HandlerInsertAllDevices_result = TRUE;
    char inquiry[HANDLERSTRSIZE];
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerInsertString(),sizeof(inquiry)-1);

    HandlerQuery("CEC", response);
    char* site = strtok(response, ";");
    while (site != NULL)                         // Cycle through all ready but open sites and close the socket
    {
      sprintf(inquiry, "%s%s", HandlerInsertString(), site);
      HandlerSet(inquiry);
      site = strtok(NULL, ";");
    }

    while (!HandlerHasParts())
    {   
      fprintf(stdout,  "Waiting for all devices to be inserted into the contactor.\n");
      sleep(1);
    }

    fprintf(stdout,  "Handler to Insert device for test after MiniDiags/BoardCheck \n");
    return HandlerInsertAllDevices_result;
}


/*****************************************************************************
* *** HandlerGetJamNumber ***
*
*  DESCRIPTION:
*    Queries the handler for the current jam code.
*****************************************************************************/
int HD_MultiTestRS232::HandlerGetJamNumber(char* jamvalue)
{
    const int MAXTRIES = 5;
    char  inquiry[HANDLERSTRSIZE];

    boolean validjam = TRUE;
    int maxtries = 0;
    char response[HANDLERSTRSIZE];

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetJamNumberString(),sizeof(inquiry)-1);
    if(strlen(inquiry)>0)
    {
       do
       {
         validjam = TRUE;
         maxtries++;
         HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
         if (strlen(response) == 0) 
         {
           validjam = FALSE;
         }
         char* jamptr = strtok(response, " ");
         if (jamptr)
         {
           strcpy(jamvalue, jamptr);
         }
         else
         {
           strcpy(jamvalue, "0");
         }
         if (jamvalue[0] == '0')
         {
           ms_sleep(100);
           validjam = FALSE;
         }
       } while (!validjam && (maxtries <= MAXTRIES));
    }
    if (maxtries > 1) 
    {
      LogError("Invalid Jam Number |%s| returned after %d tries", jamvalue, maxtries);
    }
    return atoi(jamvalue);
}


/*****************************************************************************
* *** HandlerGetTotalPartsTested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_MultiTestRS232::HandlerGetTotalPartsTested(boolean expect_no_response)
{
    char    response[HANDLERSTRSIZE] = "";
    int     binarray[HANDLERBINSIZE]; 
    int     HandlerGetTotalPartsTested_result=0;
    zstr    command;
    command << HandlerGetYieldString();

    HandlerQuery(command, response, HANDLERSTRSIZE, expect_no_response);
    HandlerGetTotalPartsTested_result = ParseMultiTestYieldString (response, binarray, GetMaxHandlerBin());
    return HandlerGetTotalPartsTested_result;
}

/*****************************************************************************
* *** HandlerGetTotalPartsUntested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_MultiTestRS232::HandlerGetTotalPartsUntested(boolean expect_no_response)
{
    char    response[HANDLERSTRSIZE] = "";
    int     binarray[HANDLERBINSIZE]; 
    zstr    command;
    command << HandlerGetYieldString();

    HandlerQuery(command, response, HANDLERSTRSIZE, expect_no_response);
    ParseMultiTestYieldString (response, binarray, GetMaxHandlerBin()+1); // +1 to get the UNTESTED parts on MT9918
    return binarray[32]; 
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_MultiTestRS232::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
    char    response[HANDLERSTRSIZE] = "";
    int     binarray[HANDLERBINSIZE]; 
    int     HandlerGetTotalPartsSorted_result=0;
    zstr    command;
    command << HandlerGetSortYieldString();

    HandlerQuery(command, response, HANDLERSTRSIZE, expect_no_response);
    HandlerGetTotalPartsSorted_result = ParseMultiTestYieldString (response, binarray, GetMaxHandlerBin());
    return HandlerGetTotalPartsSorted_result;
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for MT9918, look for "TEMPERATURE MODE" in return string
*****************************************************************************/
boolean HD_MultiTestRS232::HandlerCheckTempEnabled()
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
    if (strstr(response,  "TEMPERATURE") == NULL)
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
boolean HD_MultiTestRS232::HandlerCheckDoors()
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerCheckSiteMapCapability ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_MultiTestRS232::HandlerCheckSiteMapCapability()
{
  return FALSE;
}

/*****************************************************************************
* *** HandlerCheckSiteMapEarlyExit ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_MultiTestRS232::HandlerCheckSiteMapEarlyExit()
{
  return FALSE;
}


/*****************************************************************************
* *** HandlerBinReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler bins and total tested units
*****************************************************************************/
int HD_MultiTestRS232::HandlerBinReadList(int *handlersummary, int totaltested)
{
    const int MAXTRIES=2;
    int handlertotaltested=0;
    zstr command;
    char response[HANDLERSTRSIZE]="";
    command << HandlerGetYieldString();

    for (int ii = 1; ii <=MAXTRIES; ii++)                          // If total handler units not updated, try again
    {
      HandlerQuery(command, response, HANDLERSTRSIZE, (totaltested == 0) ? TRUE : FALSE);
      handlertotaltested = ParseMultiTestYieldString(response, handlersummary, GetMaxHandlerBin());
      if (handlertotaltested > 0) { break; }
      ms_sleep(100);
    }
    return handlertotaltested;
}


/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_MultiTestRS232::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    char response[HANDLERSTRSIZE] = ""; 
    char handlerid[HANDLERSTRSIZE]=""; 
    char handlerswrev[HANDLERSTRSIZE]="";
    int strstart;
    int index = 0;
    HandlerQuery("CD", response);
    for (int blankcount = 1; blankcount <= 4; blankcount++)
        do {
        index++;
    } while (!((index >= (HANDLERSTRSIZE-1)) || (response[index] == ' ') ));
    if (index < 75)
    {
        index++;
        strstart = index;
        do {
            handlerid[index - strstart] = response[index];
            index++;
        } while (!((index >= HANDLERSTRSIZE-1) || (response[index] == ' ')) );
        handlerid[1 + index - strstart] = '\0';
    }
    else
        fprintf(stdout,  "Did not find correct format in %s", response);

    HandlerQuery("CR", response);
    index = 0;
    do {
        if (index < HANDLERSTRSIZE) 
        {
          handlerswrev[index] = response[index];
        }
        index++;
    } while (!((index >= HANDLERSTRSIZE-1) || (response[index] == ' ')));
    if (index < HANDLERSTRSIZE-1 )
    {
    handlerswrev[index] = '\0';
    } 
    else
    {
    handlerswrev[index-1] = '\0';
    }

}




/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_MultiTestRS232::HandlerGetHandlerStatus(char *handlerstatusstr)
{
  char replystring[HANDLERSTRSIZE];
  int replyint;
  TIOEEEventType HandlerGetHandlerStatus_result = HANDLER_UNKNOWN_EVENT;

  HandlerQuery("CKE", replystring);
  replyint = atoi(replystring);
  switch (replyint)
  {
      case  2: HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT; break;
      case 14: HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT; break;
      case  9: HandlerGetHandlerStatus_result = HANDLER_SOAK_EVENT; break;
      case  8: HandlerGetHandlerStatus_result = HANDLER_GUARDBAND_EVENT; break;
      case  4: HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT; break;
      case  5: HandlerGetHandlerStatus_result = HANDLER_INPUT_EMPTY_EVENT; break;
      case  1: HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT; break;
      case  7: HandlerGetHandlerStatus_result = HANDLER_OK_EVENT; break;
      default: break;
  }

  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}



/*****************************************************************************
* *** HandlerGetPackageDimension
*
*  DESCRIPTION:
*****************************************************************************/
int HD_MultiTestRS232::HandlerGetPackageDimension(int &DIMX, int &DIMY)
{
    return 0;
}

/*****************************************************************************
* *** HandlerGetEnabledSites
*
*  DESCRIPTION: set the handler enabled sites array.
*****************************************************************************/
void  HD_MultiTestRS232::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
{
    char   response[HANDLERSTRSIZE] = ""; 
    char* sitestr;

    issitemaprfs = 1;
    handlernumsites = 1;
    numdisabledsites = 0;
    strcpy(enabledsites, "");

    HandlerQuery("CN", response);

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
* *** HandlerAutoZ
*
*  DESCRIPTION: Perform Auto Contactor Learning process
*****************************************************************************/
void HD_MultiTestRS232::HandlerAutoZ(char* autozresult)
{
  HandlerOpUnsupported(TRUE, "HandlerAutoZ");
}

/*****************************************************************************
* *** HandlerSetGTRMode
*
*  DESCRIPTION:
*    Set up gonetoretest mode of handler if it exists
*****************************************************************************/
boolean HD_MultiTestRS232::HandlerSetGTRMode(boolean onoff)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckBinMixing
*
*  DESCRIPTION: Receives a list of BIN with GOOD/BAD assignment in program
*               for each BIN. Checks the Handler category groups to be sure 
*               no GOOD and BAD bins are mixed in a Handler Category. 

*****************************************************************************/
boolean HD_MultiTestRS232::HandlerCheckBinMixing(boolean *passfailbinarray)
{
  return TRUE;
}


