 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Rasco_SO3000_RS232.cxx
        VERSION NO.     : 1.8
        FILE CREATED    : 11/29/12 14:31:37
        PREVIOUS DELTA  : 11/15/12 14:08:19
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Rasco_SO3000_RS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_Rasco_SO3000_RS232.cxx       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     05/18/10    Fix verification of GTS mode string  ***/
/***  dvo   1.3     05/19/10    Fix retract/insert all strtok loop   ***/
/***                            assignment to string bug; Add code   ***/
/***                            to manage GTR/GTS modes              ***/
/***  dvo   1.4     06/07/10    Turn off GTS in DisableSpecialModes  ***/
/***  ags   1.5     03/07/11    Fix bug with LotStart & LotName code ***/
/***  ags   1.6     04/22/11    Update Rasco driver from TITL debug  ***/
/***  ags   1.7     05/05/11    Fix Security Level code              ***/
/***  phb   1.8     09/19/11    Remove unused variable in HandlerSet ***/
/***                            LotName and HandlerReadID. Fix flow  ***/
/***                            control in HandlerCheckHandlerSetups ***/
/***  phb   1.9     11/07/11    Coverity fixes                       ***/
/***  phb   1.10    11/14/12    Fix handler status / OEE event match ***/
/***                            also change handler status string    ***/
/***                            from CZ Status? to CKS               ***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_Rasco_SO3000_RS232.hxx"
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
    const char* HD_Rasco_SO3000_RS232::CRIT_JAM_STRS[256]  = {"4455","4456","4457","4458","4729","8202","" };

  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_Rasco_SO3000_RS232::CORE_JAM_STRS[256]  = { "" };

  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_Rasco_SO3000_RS232::OUTP_JAM_STRS[256]  = { "" };



HD_Rasco_SO3000_RS232::HD_Rasco_SO3000_RS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{

}


HD_Rasco_SO3000_RS232::~HD_Rasco_SO3000_RS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_Rasco_SO3000_RS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_Rasco_SO3000_RS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_Rasco_SO3000_RS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_Rasco_SO3000_RS232::HandlerGetSPCTypeString()
{
  return "RC";
}

const char* HD_Rasco_SO3000_RS232::HandlerTypeString()   // Used to compare with return string from handler for TestSPC rule check
{
  return "SO3000";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetStartString()
{
  return "";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetStopString()
{
  return "AX";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetContactorSetPointString()
{
  return "CST";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetTempEnableString()
{
  return "CK";
}

int HD_Rasco_SO3000_RS232::HandlerNumberContactorTempZones()
{
  return 1;
}

const char* HD_Rasco_SO3000_RS232::HandlerGetContactorActualTempString()
{
  return "CB1";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetHighGuardbandString()
{
  return "CSWA";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetLowGuardbandString()
{
  return "CSWA";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetSoakTimeString()
{
  return "CSSA";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetIntocontactorString()
{
  return "CN";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "1";
  char* onstate = "1";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_Rasco_SO3000_RS232::HandlerSetIntocontactorString(boolean onoff)
{
  if (onoff) { return "AQD"; }
  else       { return "AQE"; }
}

const char* HD_Rasco_SO3000_RS232::HandlerGetPkgString()
{
  return "";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetGTRString()
{
  return "";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetSocketDelayString()
{
  return "CSO";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetSecurityLevelString()
{
  return "CZ PassLvl?";
}

int HD_Rasco_SO3000_RS232::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

const char* HD_Rasco_SO3000_RS232::HandlerSetGTREnableString()
{
  return "";
}
const char* HD_Rasco_SO3000_RS232::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetGTREnableString()
{
  return "";
}

boolean HD_Rasco_SO3000_RS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return TRUE;
}

const char* HD_Rasco_SO3000_RS232::HandlerGetYieldString()
{
  return "CZ testerbin?";
}

const char* HD_Rasco_SO3000_RS232::HandlerClearYieldString()
{
  return "AE total yield 0";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetSortYieldString()
{
  return "CZ testerbin?";
}

const char* HD_Rasco_SO3000_RS232::HandlerClearSortYieldString()
{
  return "AE total yield 0";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetAutoReprobeString()
{
  return "CSR";
}

const char* HD_Rasco_SO3000_RS232::HandlerRetractString()      // Needs site argument, must do one at a time
{
  return "BB";
}

const char* HD_Rasco_SO3000_RS232::HandlerInsertString()       // Needs site argument, must do one at a time
{
  return "BC";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetJamNumberString()   // Returns <JAMID>_TEXTSTRING
{
  return "DD";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetStatusString()
{
  return "CKS";       
}

const char* HD_Rasco_SO3000_RS232::HandlerGetTypeString()
{
  return "DD11";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetSiteMapString()
{
  return "";
}


const char* HD_Rasco_SO3000_RS232::HandlerGetNumSitesString()   
{
  return "CF";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetIDString()         // Format is 3290         
{
  return "CD";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetSWVersionString()  // Format is 01.00.00.0003
{
  return "CDA";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetXDimString()
{
  return "CZ x mtp?";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetYDimString()
{
  return "CZ y mtp?";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetSiteOffsetString()
{
  return "CZ offsets?";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetRowsColsString()
{
  return "CZ lo?";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetStripIDString()
{
  return "CU";
}

const char* HD_Rasco_SO3000_RS232::HandlerGetXYString()
{
  return "CG";
}

const char* HD_Rasco_SO3000_RS232::HandlerSetLotNameString()
{
  return "AE NewLot";
}

int HD_Rasco_SO3000_RS232::HandlerEmptyStatusCheckValue()
{
  return 4096;   // Bit 12, 2**12
}

int HD_Rasco_SO3000_RS232::HandlerDoorsStatusCheckValue()
{
  return 2048;
}

int HD_Rasco_SO3000_RS232::GetMaxHandlerBin()
{
  return 31;
}

int HD_Rasco_SO3000_RS232::GetMaxLegalHardBin()
{
  return 30;
}

int HD_Rasco_SO3000_RS232::GetHandlerRetestBin()
{
  return 31;
}

const char* HD_Rasco_SO3000_RS232::GetPollForPartsQueryString()
{
  const char* qstr = "CE";
  return qstr;
}

void HD_Rasco_SO3000_RS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 0;
  minor = 0;
}

const char* HD_Rasco_SO3000_RS232::GetMediaOrientationString()
{
  return "";
}

const char* HD_Rasco_SO3000_RS232::GetOriginLocString()
{
  return "";
}

boolean HD_Rasco_SO3000_RS232::HandlerCheckSiteMapCapability()
{
  return FALSE;
}

const char* HD_Rasco_SO3000_RS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return ""; }
  else       { return ""; }
}


//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//
boolean HD_Rasco_SO3000_RS232::IsTIStripHandler()           // Default is to assume it is not a Strip Handler, override is needed
{
  return TRUE;
}



//
// MultiTest specific
//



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
int HD_Rasco_SO3000_RS232::HandlerGetJamNumber(char* jamvalue)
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

/*****************************************************************************
* *** HandlerEndLot ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO3000_RS232::HandlerEndLot()
{
    char resp[HANDLERSTRSIZE] = "";
    char response[HANDLERSTRSIZE] = "";
    char PrevResp[200] = "";
    boolean done = FALSE;
    boolean Aborted = FALSE;
    printf("Starting RASCO Handler Lot End\n");
    // MAKE SURE HANDLER IS EMPTY
    HandlerSet("AE ENDOFLOT 1");
    ms_sleep(1000);
    do
    {
      HandlerQuery ("CZENDOFLOT", response);
      switch(response[0])
      {
        case '0': sprintf(resp, "End of Lot Process is OFF"); done = TRUE; break;
        case '1': sprintf(resp, "End of Lot Requested");  break;
        case '2': sprintf(resp, "End of Lot In Progress");  break;
        case '3': sprintf(resp, "Stop after End Of Lot"); done = TRUE; break;
        case '4': sprintf(resp, "Warning : Change Handler to the Main Screen to Continue End of Lot Process!!");  break;
        case '5': sprintf(resp, "Warning : Change the Handler to the Main Screen to Continue!!");  break;
        default:  sprintf(resp, "Unexpected Response to Query=CZENDOFLOT Response=%s", response); Aborted = TRUE;
      } //--  end switch
      if(strcmp(PrevResp,resp) != 0 )
      {
        printf("%s\n",resp);
        strncpy(PrevResp,resp,sizeof(PrevResp)-1);
      }else
        printf("."); 

    } while(!(done || Aborted ));
    if (done)
    {
      printf("Checking for Cleared LotName at Interface");
      do
      {
         ms_sleep(2000);
         printf(".");
         HandlerQuery ("CZ LotName?", response);     // Get Curr LotName
      } while(strlen(response));
      printf("Interface LotName is Cleared. Handler End of Lot Complete.\n");
      HandlerCheckForUntestedStrips();
    }else
    {
       printf("Handler End Of Lot Aborted\n");
    } 
    while (!HandlerCheckStripOutputReader()) { ms_sleep(2000); }
    return ((!Aborted) && done); 
}

/*****************************************************************************
* *** HandlerCheckLotNameMode  ***
*
*  DESCRIPTION:
      returns TRUE if ready to accept LotName from tester
*****************************************************************************/
boolean HD_Rasco_SO3000_RS232::HandlerCheckLotNameMode()
{
   char response[HANDLERSTRSIZE] = "";

   
   HandlerQuery ("CZ LotNameMode?", response);
   switch(response[0])
   {
     case '1':
          printf("Set Handler Lot Name Aborted. Handler is in Manual Lot Name Input mode.\n");
          return FALSE; 
     case '2':
          printf("Set Handler Lot Name Aborted. Handler is in Lot Name from strip ID Mode.\n");
          return FALSE; 
     case '3':
          printf("Set Handler Lot Name Aborted. Handler is in Lot Name from Gem Secs host Mode.\n");
          return FALSE; 
     case '4':
          return TRUE; 
     default:
          printf("Unexpected Response to handler Query \"CZ LotNameMode?\". Handler Response = %s\n", response);
          return FALSE; 
   } //--  end switch

   return FALSE; 
}

/*****************************************************************************
* *** HandlerSetLotName  ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO3000_RS232::HandlerSetLotName(const char * SMSLot)
{
    char inquiry[HANDLERSTRSIZE] = "";
    char CurrLot[HANDLERSTRSIZE] = "";
    boolean done = FALSE; 
    boolean Aborted = FALSE; 

    do
    {
        Aborted = !(HandlerCheckLotNameMode());
        if (!Aborted)                  // success -> Hdlr Lot is set by tester
        {
          HandlerQuery ("CZ LotName?", CurrLot);     // Get Curr LotName
          if ((strcmp(CurrLot,SMSLot) != 0) && (strlen(CurrLot) > 0) )
          {
            printf("Attempting to close active lot on the handler. Curr lot=%s\n", CurrLot);
            Aborted = !(HandlerEndLot());
          } 
          if (!Aborted)               // success -> Hdlr lot was ended
          {
             if (strcmp(CurrLot,SMSLot) != 0)
             {
                done = FALSE;
                do
                {
                   sprintf(inquiry,"%s %s",HandlerSetLotNameString(),SMSLot);
                   HandlerSet(inquiry);
                   ms_sleep(2000);
                   HandlerQuery ("CZ LotName?", CurrLot);     // Get Curr LotName
                   if (strcmp(CurrLot,SMSLot) != 0)
                      printf("The Lot Name Set on the handler Failed. CurrLot=%s NewLot=%s\n",CurrLot,SMSLot);
                   else
                   {
                      done = TRUE;
                      printf("Handler New Lot Set Okay\n");
                   }
                } while(!done );
             } else
             {
                 printf("Handler New Lot Set Okay\n");
                 done = TRUE;
             }
          } //-- end !Aborted
        } // -- end !Aborted
    } while (!done);
/********************************
    sprintf(inquiry,HandlerSetLotNameString()," ",SMSLot);
    HandlerSet(inquiry);
    ms_sleep(100);
    fprintf(stdout,  "HANDLER LOT HAS BEEN SET TO %s\n",SMSLot);
********************************/
    return TRUE;
}

/*****************************************************************************
* *** HandlerLotStart ***
*
*  DESCRIPTION:
*****************************************************************************/
void HD_Rasco_SO3000_RS232::HandlerLotStart(TIScreenType screentype, const char* smslotnum)
{
  HandlerSetLotName(smslotnum);
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for MT9918, look for "TEMPERATURE MODE" in return string
*****************************************************************************/
boolean HD_Rasco_SO3000_RS232::HandlerCheckTempEnabled()
{
    char        response[HANDLERSTRSIZE] = "";
    boolean     result = TRUE;
    char        inquiry[HANDLERSTRSIZE] = "";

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
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_Rasco_SO3000_RS232::HandlerGetHandlerStatus(char *handlerstatusstr)
{
  #define STATUS_OKAY          (0)
  #define STATUS_STOP          (1)
  #define STATUS_JAM           (2)
  #define STATUS_WAIT_EOT      (3)
  #define STATUS_OUT_FULL      (4)
  #define STATUS_INPUT_EMPTY   (5)
  #define STATUS_OPERATIONS    (6)
  #define STATUS_LOADING       (7)
  #define STATUS_TEMP_OUT      (8)
  #define STATUS_SOAKING       (9)
  #define STATUS_SETUP_MODE   (10)
  #define STATUS_INFO         (11)
  #define STATUS_PENDING_JAM  (12)
  #define STATUS_OPER_REQ     (13)
  #define STATUS_HNDLR_EMPTY  (14)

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
    switch (replyint)
     {
     case STATUS_OKAY:
     case STATUS_WAIT_EOT:
     case STATUS_OPERATIONS:
     case STATUS_INFO:

          HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
          break;
  
     case STATUS_JAM:
     case STATUS_PENDING_JAM:

          HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
          break;

     case STATUS_SETUP_MODE:
     case STATUS_LOADING:

          HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
          break;

    case STATUS_TEMP_OUT:

         HandlerGetHandlerStatus_result = HANDLER_GUARDBAND_EVENT;
         break;

     case STATUS_SOAKING:

          HandlerGetHandlerStatus_result = HANDLER_SOAK_EVENT;

     case STATUS_OUT_FULL:

          HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
          break;

     case STATUS_STOP:

          HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT;
          break;

      case STATUS_OPER_REQ:
 
      default:

           HandlerGetHandlerStatus_result = HANDLER_UNKNOWN_EVENT;
           break;
      }
  }

  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}

/*****************************************************************************
* *** HandlerGetEnabledSites
*
*  DESCRIPTION: set the handler enabled sites array.
*****************************************************************************/
void  HD_Rasco_SO3000_RS232::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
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
void HD_Rasco_SO3000_RS232::HandlerAutoZ(char* autozresult)
{
  HandlerOpUnsupported(TRUE, "HandlerAutoZ");
}

/*****************************************************************************
* *** HandlerCheckHandlerSetups
*
*  DESCRIPTION: Checks for all handler-specific mode or setup conditions required
*               by the USP. TRUE if all are OK, FALSE if any are wrong. Must 
*               provide screen output of errors so user can fix. 

*****************************************************************************/
boolean HD_Rasco_SO3000_RS232::HandlerCheckHandlerSetups()
{
  char response[HANDLERSTRSIZE];
  HandlerQuery("CZ xml?", response);                     // Check GTS state
  if (strlen(response) >= 17)
  {
    if (response[12] != '0') printf("Setting for \"Operator request on StripID read error\" not disabled. Please disable \n");
    if (response[14] != '1') printf("Setting for \"XML file with line breaks\" not enabled. Please enable \n");
    if (response[0] != '1')  printf("Setting for \"Setting for writing tmp XML files\" not enabled. Please enable \n");
  }else
     return FALSE;
  
  HandlerQuery("CZ OriginLocations?", response); 
  if (strlen(response) >= 3)
  {
    if (strcmp(response,"3,2") != 0)
       printf("Setting for Orloc is incorrect. Expected=3,2  Rcvd=%s\n",response);
  }else
     return FALSE;

  HandlerQuery("CZ SimulatedBIN_DataElimination?", response); 
  if (strlen(response) != 0)
  {
    if (response[0] != '1')
       printf("Setting for \"Simulated Bin Data Elimination\" not enabled. Please enable \n");
  }else
     return FALSE;

  HandlerQuery("CZ CRActive?", response); 
  if (strlen(response) >= 3)
  {
    if (response[0] != '1') printf("Setting for \"Input Code Reader\" not enabled. Please enable \n");
    if (response[2] != '1') printf("Setting for \"Output Code Reader\" not enabled. Please enable \n");
  }else
     return FALSE;

//  HandlerQuery("CZ PassLvl?", response); 
//  if (strlen(response) >= 1)
//  {
//    switch (response[0])
//    {
//      case '0': 
//      case '1': return TRUE;
//      case '2': printf("\"Password Level\" is incorrectly set to: Power User. Change to User\n"); break;
//      case '3': printf("\"Password Level\" is incorrectly set to: Admin. Change to User\n"); break;
//      case '4': printf("\"Password Level\" is incorrectly set to: Rasco Service. Change to User\n");break; 
//      default : printf("Unknown Password Level setting\n");
//    }
//    return FALSE;
//  }
  return TRUE;
}


/*****************************************************************************
* *** HandlerCheckStripOutputReader  ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Rasco_SO3000_RS232::HandlerCheckStripOutputReader()
{
    char response[HANDLERSTRSIZE] = "";
    char StripID1[20] = "";
    char StripID2[20] = "";
    int StripIDStatus = -99;
    boolean retval = TRUE;
    do
    {
        strcpy(response, "");
        HandlerQuery ("CZ StripPassedCRout?", response);     // Get Curr LotName
        /*  Format                                                            */
        /* strip_id,0  Strip was not readable. Strip passed output reader     */
        /* strip_id,1  Strip read successfully, strip passed out reader       */
        /* strip_id,4  Strip read successfully, strip GTR due to LowYeild     */
        /* strip_id,5  Strip tested. Error during strip. To untested cassette */
        /* strip_id,6  Strip was tested. CR out camera is disabled            */
        /* strip_id,2,strip_id Strip Id out of sequence.                      */
        /*                first strip_id = expected; second  strip_id = read  */
        /* NOSTRIP = no strip passed reader or strip ID not readable          */

        if (strcmp(response,"NOSTRIP") != 0)
        {
           char *tokptr = strtok(response," ,");
           if (tokptr)
           {
              strncpy(StripID1, tokptr,sizeof(StripID1)-1);
              tokptr = strtok(NULL," ,");
              if (tokptr)
              {
                 StripIDStatus = atoi(tokptr);
                 switch(StripIDStatus)
                 {
                   case 0:
                      printf("Warning: Handler reported Strip ID %s as unreadable at the output reader.\n", StripID1);
                      retval = FALSE; break;
                   case 1:
                      printf("Info: Handler successfully reported Strip ID %s at output reader. %d\n", StripID1, StripIDStatus);
                      retval = TRUE; break;
                   case 2:
                      printf("Warning: Handler reported Strip ID %s as out of sequence.\n", StripID1);
                      retval = FALSE; break;
                   case 4:
                      printf("Warning: Handler reported Strip ID %s with low yield.\n", StripID1);
                      retval = FALSE; break;
                   case 5:
                      printf("Warning: Handler reported error in Strip ID %s. Sent to Untested cassette.\n", StripID1);
                      retval = FALSE; break;
                   case 6:
                      printf("Warning: Handler reported Strip ID %s as tested but with CR out disabled.\n", StripID1);
                      retval = FALSE; break;
                   default:
                      printf("Warning: Handler reported Strip ID %s as unreadable at the output reader.\n", StripID1);
                      retval = FALSE;
                 }
                 tokptr = strtok(NULL," ,");
                 if (tokptr)
                 {
                   strncpy(StripID2, tokptr,sizeof(StripID2)-1);
                   printf("Error: Strip ID was reported as out of sequence. Expected=%s Actual=%s\n", StripID1, StripID2);
                   retval = FALSE;
                 } else if (StripIDStatus == 2)
                 {
                   printf("Error: Invalid response. Strip ID from OCR was expected but not reported. PassedCRout = %s\n",response);
                   retval = FALSE;
                 }
              } else
              {
                 printf("Error: Invalid response. Missing status. PassedCRout = %s\n", response);
                 retval = FALSE;
              }
           } else
           {
             printf("Error: Invalid response. Missing StripID. PassedCRout = %s\n", response);
             retval = FALSE;
           }
           if (StripIDStatus == 1) 
           {
              RemoveStripGTRData(StripID1);
           } else
           {
              ProcessStripGTRFile(StripID1);
           }
        }
    } while(strcmp(response,"NOSTRIP") );
    return retval; 
}

/**************************************************************************
*  RemoveStripGTRData
*
* This routine is called when a tested strip passes the output camera. This
* confirms the strip did not go retest. All saved data in the GTR file for the
* strip will be removed from the GTR file.
*
* This routine copies any data that does not match the stripID parameter
* to a file in memory. Then, the file in memory is copied back to the
* original file name.
*
* The return value will be TRUE only if the Strip ID was found in the GTR
* file.  If this routine does not find the Strip ID, it is an error condition.
* All strips on the output should have started testing.
*
*  PARAMETERS:
*   StripID  : The stripID whose data is to be removed.
***************************************************************************/
void  HD_Rasco_SO3000_RS232::RemoveStripGTRData(const char *StripID)
{
   FILE *ifp;
   FILE *ofp;
   char ifilename[] = "/tmp/USP_StripGTRFile";
   char ofilename[] = "/tmp/USP_StripGTRFile1";
   char readstr[20];
   int inta, intb, intc;
   if ((ifp = fopen(ifilename, "r")) != NULL) 
   {
      if ((ofp = fopen(ofilename, "w")) != NULL )
      {
         while (fscanf(ifp,"%s %d %d %d",readstr, &inta, &intb, &intc) != EOF)  
         {  
           if (strcmp(readstr,StripID) != 0) {
             fprintf(ofp,"%s %d %d %d\n", readstr, inta, intb, intc);
           } else {
             //LogError("%s %s %d %d %d HERE RemoveGTR", StripID, readstr, inta, intb, intc);
           }
         }
         if (fclose(ifp) != 0) LogError("Close FAILED on file %s with error %d\n", ifilename, errno);
         if (fclose(ofp) != 0) LogError("Close FAILED on file %s with error %d\n", ofilename, errno);
         if (remove(ifilename) != 0)            LogError("Remove FAILED on file %s with error %d\n", ifilename, errno); 
         if (rename(ofilename, ifilename) != 0) LogError("Rename FAILED on file %s with error %d\n", ofilename, errno); 
      } else
      {  
         LogError("Open FAILED on file %s with error %d\n", ofilename, errno);
         if (fclose(ifp) != 0) LogError("Close FAILED on file %s with error %d\n", ifilename, errno);
      }
   } else
      LogError("Open FAILED on file %s with error %d\n", ifilename, errno);
}


/**************************************************************************
*  ProcessStripGTRFile
*
*  This routine is called if the output strip ID reader failed. It is also
*  called  and at end of a sequence to change the testware bin to retest.
*
*  If called when the output reader fails, the strip ID parameter will
*  be the strip ID which was not readable at the reader. All units which
*  match this strip ID will be send to retest. The SO3000 handler also sends
*  all strips which fail the output reader to retest.
*
*  If called at end of sequence, the strip ID parameter will be null.
*  Any data left in the Strip GTR file is assumed to be of a strips that went
*  to retest after it was testing.  All strips that are confirmed to pass
*  the output reader on the SO3000 will have that strip's  data removed from
*  the GTR file.
*
*  PARAMETERS:
*   stripID  : contains the strip ID if the strip failed at the output reader.
*
***************************************************************************/
void  HD_Rasco_SO3000_RS232::ProcessStripGTRFile(const char *StripID)
{
   FILE *ifp;
   char ifilename[] = "/tmp/USP_StripGTRFile";
   char readstr[20];
   int inta = 0;
   int intb = 0;
   int intc = 0;
   boolean reinitTWptr = FALSE;
   if ((ifp = fopen(ifilename, "r")) != NULL)
   {
      while (fscanf(ifp,"%s %d %d %d",readstr, &inta, &intb, &intc) != EOF)
      {
         if (strcmp(readstr,StripID) == 0)
         {
           if ( (inta + intb+ intc) != 0 )
           {
              UpdateTestWareDMessageData(inta, intb, 103);
              reinitTWptr = TRUE;
              //LogError("%s %s %d %d %d HERE ProcesGTR", StripID, readstr, inta, intb, intc);
           } else
           {
              LogError("Invalid GTR data in file site=%d serial=%d bin=%d\n",inta, intb, intc);
           }
         } 
      }
      if (fclose(ifp) != 0) LogError("Close FAILED on file %s with error %d\n", ifilename, errno);
   } else
      LogError("Open FAILED on file %s with error %d\n", ifilename, errno);
   
   if (reinitTWptr) 
   {
     if (intb < GetCurrentSerialNumber()) 
     {
         ResetTestWareDPointer();
     }
     RemoveStripGTRData(StripID);
   }
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HD_Rasco_SO3000_RS232::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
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

void HD_Rasco_SO3000_RS232::HandlerCheckForUntestedStrips()
{
  char   response[HANDLERSTRSIZE] = "";
  char   inquiry[HANDLERSTRSIZE] = "";
  int newsernum = GetCurrentSerialNumber();
  int rows;
  int cols;
  int site;
  int numtestsites;

  strcpy(inquiry, "CZ gtr?");
  if (strlen(inquiry) > 0)
  {
    HandlerQuery(inquiry, response, HANDLERSTRSIZE, TRUE); 
    HandlerGetRowsCols(rows, cols);
    numtestsites = HandlerChucksEnabled();
    
    for (int loopctr = 1; loopctr <= (rows * cols * atoi(response)); loopctr++) 
    {
      newsernum++;
      site = (loopctr % numtestsites) + 1; 
      UpdateTestWareDMessageData(site, newsernum, 103, 103);
      //LogError("HERE GTR %d %d 103", site, newsernum);
    }
  }
}


/*****************************************************************************
* *** HandlerSetSiteMapVerifyMode
*
*  DESCRIPTION: Initialize handler for site mapping.
*****************************************************************************/
boolean HD_Rasco_SO3000_RS232::HandlerSetSiteMapVerifyMode(int verifycount)
{
    return TRUE;
}

