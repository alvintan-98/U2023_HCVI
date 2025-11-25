 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Tesec_4170_RS232.cxx                
        VERSION NO.     : 1.8
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 11/15/12 09:52:26
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Tesec_4170_RS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_Tesec_4170_RS232.cxx          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  phb   1.1     06/27/11    Add HD_Tesec_4170_RS232              ***/
/***  dvo   1.2     06/27/11    Fix HandlerCheckTempEnabled to return***/
/***                            an unconditional TRUE                ***/
/***  phb   1.3     07/12/11    Update with handler specific fixes   ***/
/***  dvo   1.4     07/26/11    Add correct SCCS header              ***/
/***  phb   1.5     09/19/11    Remove unused variables in HandlerEnd***/
/***                            Lot, HanderSetLotName, HandlerCheck  ***/
/***                            StripOutputReader and HandlerReadID  ***/
/***  phb   1.6     11/07/11    Coverity Fixes                       ***/
/***  dvo   1.7     12/28/11    Set Tesec 4170 min sw rev to 1.29 to ***/
/***                            avoid vision alignment errors in     ***/
/***                            earlier revisions                    ***/
/***  dvo   1.8     11/15/12    Change priority of HandlerStatus bits***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_Tesec_4170_RS232.hxx"
#include "TIFileIO.hxx"


/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void LogError(const char * fmt, ...);
void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
boolean     OnHardware();
int         ParseMultiTestYieldString(const char *handlerstring, int *summary, int maxbin);
int         GetTotalHardBinArray(int *binarray);


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_Tesec_4170_RS232::CRIT_JAM_STRS[256]  = { "" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_Tesec_4170_RS232::CORE_JAM_STRS[256]  = { "" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_Tesec_4170_RS232::OUTP_JAM_STRS[256]  = { "" };



HD_Tesec_4170_RS232::HD_Tesec_4170_RS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{

}


HD_Tesec_4170_RS232::~HD_Tesec_4170_RS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_Tesec_4170_RS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_Tesec_4170_RS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_Tesec_4170_RS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_Tesec_4170_RS232::HandlerGetSPCTypeString()
{
  return "TL";      // Where is the list of types? 
}

const char* HD_Tesec_4170_RS232::HandlerTypeString()   // Used to compare with return string from handler for TestSPC rule check
{
  return "4170-IH";
}

const char* HD_Tesec_4170_RS232::HandlerGetStartString()
{
  return "AE start";
}

const char* HD_Tesec_4170_RS232::HandlerGetStopString()
{
  return "AE stop";
}

const char* HD_Tesec_4170_RS232::HandlerGetContactorSetPointString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerGetTempEnableString()
{
  return "";
}

int HD_Tesec_4170_RS232::HandlerNumberContactorTempZones()
{
  return 0;
}

const char* HD_Tesec_4170_RS232::HandlerGetContactorActualTempString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerGetHighGuardbandString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerGetLowGuardbandString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerGetSoakTimeString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerGetIntocontactorString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerSetIntocontactorString(boolean onoff)
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerGetPkgString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerGetGTRString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerGetSocketDelayString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerGetSecurityLevelString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerSetGTREnableString()
{
  return "";
}
const char* HD_Tesec_4170_RS232::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return ""; }
  else       { return ""; }
}

boolean HD_Tesec_4170_RS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return TRUE;
}

const char* HD_Tesec_4170_RS232::HandlerGetYieldString()
{
  return "CZ testerbin?";
}

const char* HD_Tesec_4170_RS232::HandlerClearYieldString()
{
  return "AE total yield 0";
}

const char* HD_Tesec_4170_RS232::HandlerGetSortYieldString()
{
  return "CZ testerbin?";
}

const char* HD_Tesec_4170_RS232::HandlerClearSortYieldString()
{
  return "AE total yield 0";
}

const char* HD_Tesec_4170_RS232::HandlerGetAutoReprobeString()
{
  return "CZ autoreprobe?";
}

const char* HD_Tesec_4170_RS232::HandlerRetractString()      // Needs site argument, must do one at a time
{
  return "AE retract";
}

const char* HD_Tesec_4170_RS232::HandlerInsertString()       // Needs site argument, must do one at a time
{
  return "AE contact";
}

const char* HD_Tesec_4170_RS232::HandlerGetJamNumberString()   // Returns <JAMID>_TEXTSTRING
{
  return "CZ jamnumber?";
}

const char* HD_Tesec_4170_RS232::HandlerGetStatusString()
{
  return "CZ status?";
}

const char* HD_Tesec_4170_RS232::HandlerGetTypeString()
{
  return "CZ id?";
}

const char* HD_Tesec_4170_RS232::HandlerGetSiteMapString()
{
  return "CZ sitemap?";
}


const char* HD_Tesec_4170_RS232::HandlerGetNumSitesString()   
{
  return "CZ numtestsites?";
}

const char* HD_Tesec_4170_RS232::HandlerGetIDString()         // Format is 4170-IH_0002
{
  return "CZ which?";
}

const char* HD_Tesec_4170_RS232::HandlerGetSWVersionString()  // Format is 01.00.00.0003
{
  return "CZ version?";
}

const char* HD_Tesec_4170_RS232::HandlerGetXDimString()
{
  return "CZ x mtp?";
}

const char* HD_Tesec_4170_RS232::HandlerGetYDimString()
{
  return "CZ y mtp?";
}

const char* HD_Tesec_4170_RS232::HandlerGetSiteOffsetString()
{
  return "CZ offsets?";
}

const char* HD_Tesec_4170_RS232::HandlerGetRowsColsString()
{
  return "";
}

const char* HD_Tesec_4170_RS232::HandlerGetStripIDString()
{
  return "CU";
}

const char* HD_Tesec_4170_RS232::HandlerGetXYString()
{
  return "CG";
}

const char* HD_Tesec_4170_RS232::HandlerSetLotNameString()
{
  return "";
}

int HD_Tesec_4170_RS232::HandlerEmptyStatusCheckValue()
{
  return 4096;   // Bit 12, 2**12
}

int HD_Tesec_4170_RS232::HandlerDoorsStatusCheckValue()
{
  return 2048;
}

int HD_Tesec_4170_RS232::GetMaxHandlerBin()
{
  return 31;
}

int HD_Tesec_4170_RS232::GetMaxLegalHardBin()
{
  return 30;
}

int HD_Tesec_4170_RS232::GetHandlerRetestBin()
{
  return 31;
}

const char* HD_Tesec_4170_RS232::GetPollForPartsQueryString()
{
  const char* qstr = "CE";
  return qstr;
}

void HD_Tesec_4170_RS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 1;
  minor = 29;
}

const char* HD_Tesec_4170_RS232::GetMediaOrientationString()
{
  return "CZ orientation?";
}

const char* HD_Tesec_4170_RS232::GetOriginLocString()
{
  return "CZ originlocation?";
}

boolean HD_Tesec_4170_RS232::HandlerCheckSiteMapCapability()
{
  return FALSE;
}


//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//
boolean HD_Tesec_4170_RS232::IsTIStripHandler()           // Default is to assume it is not a Strip Handler, override is needed
{
  return TRUE;
}






//
//  Overrides of HandlerDriver
//

/*                                                                                        */
/* These are overrides when necessary of handler communications functions.                */
/* Only needed when this handler is DIFFERENT from the standard code in HandlerDriver.cxx */
/*                                                                                        */


/*****************************************************************************
* *** HandlerGetJamNumber ***
*
*  DESCRIPTION:
*    Queries the handler for the current jam code.
*****************************************************************************/
int HD_Tesec_4170_RS232::HandlerGetJamNumber(char* jamvalue)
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
         char* jamptr = strtok(response, " ");    /* are jams separted by space */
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

///*****************************************************************************
//* *** HandlerEndLot ***
//*
//*  DESCRIPTION:
//*****************************************************************************/
boolean HD_Tesec_4170_RS232::HandlerEndLot()
{
    char response[HANDLERSTRSIZE] = "";
    boolean done = FALSE;
    boolean Aborted = FALSE;
    printf("Starting TESEC Handler Lot End\n");
    // MAKE SURE HANDLER IS EMPTY
    HandlerQuery ("CG" , response);
    char *tokptr = strtok(response," ,");
    tokptr = strtok(NULL," ,");
    tokptr = strtok(NULL," ,");    // get the third element and check for 0
    if (!tokptr) {
      HandlerSet("AE lotend");   // This command will only work once onload complete
    }
    done = TRUE;
    return ((!Aborted) && done); 
}
//
///*****************************************************************************
//* *** HandlerCheckLotNameMode  ***
//*
//*  DESCRIPTION:
//      returns TRUE if ready to accept LotName from tester
//*****************************************************************************/
//boolean HD_Tesec_4170_RS232::HandlerCheckLotNameMode()
//{
//   char response[HANDLERSTRSIZE] = "";
//
//   
//   HandlerQuery ("CZ LotNameMode?", response);
//   switch(response[0])
//   {
//     case '1':
//          printf("Set Handler Lot Name Aborted. Handler is in Manual Lot Name Input mode.\n");
//          return FALSE; 
//     case '2':
//          printf("Set Handler Lot Name Aborted. Handler is in Lot Name from strip ID Mode.\n");
//          return FALSE; 
//     case '3':
//          printf("Set Handler Lot Name Aborted. Handler is in Lot Name from Gem Secs host Mode.\n");
//          return FALSE; 
//     case '4':
//          return TRUE; 
//     default:
//          printf("Unexpected Response to handler Query \"CZ LotNameMode?\". Handler Response = %s\n", response);
//          return FALSE; 
//   } //--  end switch
//
//   return FALSE; 
//}

/*****************************************************************************
* *** HandlerSetLotName  ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Tesec_4170_RS232::HandlerSetLotName(const char * SMSLot)
{
    char response[HANDLERSTRSIZE] = "";
    char CurrLot[HANDLERSTRSIZE] = "";
    boolean Aborted = FALSE; 

    HandlerQuery ("CU", response);   // Get Curr LotName
    char *tokstr = strtok(response," -"); 
    if (tokstr != NULL)
    {
     strncpy(CurrLot,tokstr,sizeof(CurrLot)-1);
    }
    if (strcmp(CurrLot,SMSLot) != 0)
          {
            printf("Warning Strip ID and SMS Lot # do not match %s, %s \n", CurrLot, SMSLot);
            Aborted = FALSE;
          }
          else                                                         
          {
            printf("Strip ID and SMS Lot # match %s, %s \n", CurrLot, SMSLot);
            Aborted = TRUE;
          }
    return Aborted;
}

/*****************************************************************************
* *** HandlerLotStart ***
E
*  DESCRIPTION:
*****************************************************************************/
void HD_Tesec_4170_RS232::HandlerLotStart(TIScreenType screentype, const char* smslotnum)
{
  HandlerSetLotName(smslotnum);
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  
*****************************************************************************/
boolean HD_Tesec_4170_RS232::HandlerCheckTempEnabled()
{
  return TRUE; 
}


/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_Tesec_4170_RS232::HandlerGetHandlerStatus(char *handlerstatusstr)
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
    if (((replyint / 8192  )  % 2) == 1)   HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
    if (((replyint / 4    ) % 2) == 1)     HandlerGetHandlerStatus_result = HANDLER_INPUT_EMPTY_EVENT;
    if (((replyint / 32      ) % 2) == 1)  HandlerGetHandlerStatus_result = ALIGN_WAFER;
    if (((replyint / 64      ) % 2) == 1)  HandlerGetHandlerStatus_result = ALIGN_WAFER;
    if (((replyint / 32768 ) % 2) == 1)    HandlerGetHandlerStatus_result = HANDLER_LOADING_UNITS;
    if (((replyint / 16384  ) % 2) == 1)   HandlerGetHandlerStatus_result = HANDLER_SORTING_UNITS;
    if (((replyint / 8 ) % 2) == 1)        HandlerGetHandlerStatus_result = CONTACTOR_CLEANING;
    if (((replyint / 512) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT;
    if (((replyint / 2) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if (((replyint / 4096) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_EMPTY_EVENT;
    if (((replyint / 128) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_GUARDBAND_EVENT;
    if (((replyint / 1024) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_SOAK_EVENT;
    if (((replyint / 2048) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 16) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 8) % 2) == 1)         HandlerGetHandlerStatus_result = GONE_TO_RETEST_FULL_EVENT;
    if (((replyint / 256) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
    if (((replyint / 1) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_INITIALIZE;
  }
  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}

///*****************************************************************************
//* *** HandlerGetEnabledSites
//*
//*  DESCRIPTION: set the handler enabled sites array.
//*****************************************************************************/
void  HD_Tesec_4170_RS232::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
{
    char   response[HANDLERSTRSIZE] = ""; 
    char* sitestr;

    issitemaprfs = 1;
    handlernumsites = 1;
    numdisabledsites = 0;
    strcpy(enabledsites, "");

    HandlerQuery("CZ sitemap?", response);

    sitestr = strtok(response, ",");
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
      sitestr=strtok(NULL, ",");
    } while (sitestr != NULL);
    numdisabledsites = GetMaxHandlerSiteCapability() - handlernumsites;
}

///*****************************************************************************
//* *** HandlerAutoZ
//*
//*  DESCRIPTION: Perform Auto Contactor Learning process
//*****************************************************************************/
//void HD_Tesec_4170_RS232::HandlerAutoZ(char* autozresult)
//{
//  HandlerOpUnsupported(TRUE, "HandlerAutoZ");
//}

/*****************************************************************************
* *** HandlerCheckHandlerSetups
*
*  DESCRIPTION: Checks for all handler-specific mode or setup conditions required
*               by the USP. TRUE if all are OK, FALSE if any are wrong. Must 
*               provide screen output of errors so user can fix. 

*****************************************************************************/
boolean HD_Tesec_4170_RS232::HandlerCheckHandlerSetups()
{
  char response[HANDLERSTRSIZE];
  boolean result = FALSE;
  
  HandlerQuery("CZ originlocation?", response); 
  if (strlen(response) >= 1)
  {
    if (strcmp(response,"6") != 0)
       printf("Setting for Orloc is incorrect. Expected=6 Rcvd=%s\n",response);
  }else
     return FALSE;

  HandlerQuery("CZ seclevel?", response); 
  if (strlen(response) >= 1)
  {
    switch (response[0])
    {
      case '0': result = TRUE; break;
      case '1':  
      case '2': printf("\"Password Level\" is incorrectly set to: Power User. Change to User\n"); 
                result = FALSE; break;
      case '3': printf("\"Password Level\" is incorrectly set to: Admin. Change to User\n"); 
                result = FALSE; break;
      default : printf("Unknown Password Level setting\n");
                result = FALSE; break;
    }
  }
  return result; 
}


/*****************************************************************************
* *** HandlerCheckStripOutputReader  ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Tesec_4170_RS232::HandlerCheckStripOutputReader()
{
    char response[HANDLERSTRSIZE] = "";
    char StripID1[20] = "";
    int StripIDStatus = -99;
    boolean retval = FALSE;


    HandlerQuery ("CG", response);     // Check for new strip
    char *tokptr = strtok(response," ,");   // First char = 1 if new strip
    if (tokptr != NULL)
    { 
      StripIDStatus = atoi(tokptr);
    }
    if (StripIDStatus)
    {
        HandlerQuery ("CU", response);     // Get Curr LotName

        tokptr = strtok(response," ,");
        if (tokptr != NULL)
        {
          StripIDStatus = atoi(tokptr);
        }  
        if (strcmp(response,"none") != 0)
        {
              strncpy(StripID1, response,sizeof(StripID1)-1);
              printf("Info: Handler successfully reported Strip ID %s at reader.", StripID1);
              retval = TRUE;
        }
    }
    return retval; 
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_Tesec_4170_RS232::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
{
    char response[HANDLERSTRSIZE] = "";
    char inquiry[HANDLERSTRSIZE] = "";
    char handlerid[HANDLERSTRSIZE]="";
    char handlerswrev[HANDLERSTRSIZE]="";
    char* verptr = handlerswrev;

    strncpy(inquiry, HandlerGetIDString(),sizeof(inquiry)-1);
    if (strlen(inquiry))
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      strcpy(handlerid, response);

      strncpy(inquiry, HandlerGetSWVersionString(),sizeof(inquiry)-1);
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      strcpy(handlerswrev, response);

      while(!isdigit(verptr[0]))             // Skip any leading non-digit version information
      {
        verptr++;
      }
    }
    strcpy(phandler_typeID, handlerid);
    strcpy(phandler_typeSWRev, verptr);
}

/*                                                                                        */
/* For any BIN103 (UNTESTED) or BIN104 (UNEXPECTED) units sent to RETEST, log them to     */
/* TestWare so that the physical counts of a potential RETEST segment will be correct     */
/*                                                                                        */

// void HD_Tesec_4170_RS232::HandlerCheckForUntestedStrips()
// {
//  char   response[HANDLERSTRSIZE] = "";
//  char   inquiry[HANDLERSTRSIZE] = "";
//  int newsernum = GetCurrentSerialNumber();
//  int rows;
//  int cols;
//  int site;
//  int numtestsites;

//  strcpy(inquiry, "CZ gtr?");
//  if (strlen(inquiry) > 0)
//  {
//    HandlerQuery(inquiry, response, HANDLERSTRSIZE, TRUE); 
 //   HandlerGetRowsCols(rows, cols);
//    numtestsites = HandlerChucksEnabled();
    
//    for (int loopctr = 1; loopctr <= (rows * cols * atoi(response)); loopctr++) 
//    {
//      newsernum++;
//      site = (loopctr % numtestsites) + 1; 
//      UpdateTestWareDMessageData(site, newsernum, 103, 103);
      //LogError("HERE GTR %d %d 103", site, newsernum);
//    }
//  }
// }


