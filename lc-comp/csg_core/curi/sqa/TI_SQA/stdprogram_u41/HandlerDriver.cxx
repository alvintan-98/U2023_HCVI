 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HandlerDriver.cxx                
        VERSION NO.     : 1.33
        FILE CREATED    : 11/29/12 14:31:40
        PREVIOUS DELTA  : 10/04/12 13:24:14
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HandlerDriver.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HandlerDriver.cxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     04/28/10    Add HandlerDriver class and HD_      ***/
/***                            extension class documentation of     ***/
/***                            organization and approach            ***/
/***  dvo   1.3     05/26/10    Do not check guardbands for AMBIENT  ***/
/***  dvo   1.4     06/07/10    Add hooks to manage GTR mode         ***/
/***  dvo   1.5     06/07/10    Add function to tell if handler sends***/
/***                            package dimension in inches or mm    ***/
/***  dvo   1.6     06/26/10    Combine HandlerUpdateGTR and GTS into***/
/***                            single function; HandlerGetJamNumber ***/
/***                            fixes to avoid too many retries and  ***/
/***                            pull MT requirements into main       ***/
/***                            HandlerDriver; Fix bin number in     ***/
/***                            SendTestWareReconciliationDMessages  ***/
/***  dvo   1.7     07/01/10    Remove extraneous output statements  ***/
/***  dvo   1.8     07/08/10    Add check for SortBins clear in      ***/
/***                            HandlerZeroBins                      ***/
/***  dvo   1.9     07/13/10    Fix crash on handling GT results;    ***/
/***                            Fix code for Retest bin in routine   ***/
/***                            HandlerSortCompareTester             ***/
/***  dvo   1.10    07/30/10    Use new GTMode-based GT commands to  ***/
/***                            get GT counts; Fix code that sends   ***/
/***                            UNEXPECTED, UNTESTED reconciliation  ***/
/***                            D messages; Add support for vision   ***/
/***                            reject handling and security level   ***/
/***                            check; Fix HandlerSortCompareTester  ***/
/***                            bugs; Add HandlerCheckMaxLostUnits   ***/
/***  dvo   1.11    08/01/10    HandlerCheckTemp just call function  ***/
/***                            HandlerCheckTempSetPoint; Ensure all ***/
/***                            functions do nothing if they get a   ***/
/***                            zero-length handler command to run   ***/
/***  dvo   1.12    08/03/10    Change HandlerInsertAllDevices loop  ***/
/***                            to retry insert command              ***/
/***  ags   1.13    08/06/10    Add SO3000 and Strip test support    ***/
/***  dvo   1.14    08/08/10    Correct compile errors introduced by ***/
/***                            adding STRIP code                    ***/
/***  dvo   1.15    09/11/10    Add HandlerGetIOMediaType and        ***/
/***                            HandlerSetSpecialSetups              ***/
/***  dvo   1.16    09/11/10    Add GetHandlerVisionBin; Add Vision  ***/
/***                            Bin to HandlerSortCompareTester;     ***/
/***                            Change HandlerBinCompareTester to    ***/
/***                            look only at Legal HardBins          ***/
/***  dvo   1.17    09/12/10    Change HandlerSortCompareTester to   ***/
/***                            use current segment GT counters      ***/
/***                            instead of GTSummary counters        ***/
/***  dvo   1.18    09/14/10    Add HandlerCheckSiteMapUnitLimit     ***/
/***  dvo   1.19    09/17/10    Add all recategorized units to RETEST***/
/***                            and VISION offset calculation in     ***/
/***                            HandlerSortCompareTester             ***/
/***  dvo   1.20    09/27/10    Add HardBin to ResetTestWareDPointer ***/
/***  dvo   1.21    10/16/10    Change SetCurrentUnitData to search  ***/
/***                            for legal highest serial number; Fix ***/
/***                            condition UpdateCurrentGTData to let ***/
/***                            all UNTESTED and UNEXPECTED units get***/
/***                            counted; Fix string manipulation bug ***/
/***                            on empty Jam string in GetJamNumber  ***/
/***  dvo   1.22    10/16/10    Change HandlerCheckSiteMapUnitLimit  ***/
/***                            from > to >=                         ***/
/***  dvo   1.23    10/20/10    Change HandlerUpdateGT process to    ***/
/***                            allow checking for duplicate between ***/
/***                            GTR and GTS                          ***/
/***  dvo   1.24    10/26/10    Fix crash in HandlerClearGTData and  ***/
/***                            HandlerCopyGTData                    ***/
/***  dvo   1.25    11/14/10    Correct HardBin # for Unexpected GTR ***/
/***                            unit to TestWare; Add SoftBins to    ***/
/***                            TestWare for Untested and Unexpected ***/
/***                            units                                ***/
/***  dvo   1.26    11/16/10    Keep up to 100 of most recent GTR    ***/
/***                            fails to compare to GTS fails to     ***/
/***                            avoid double-counts                  ***/
/***  dvo   1.27    03/30/11    Log MinHandlerSWRev failures         ***/
/***  ags   1.28    04/22/11    Add LFSH support functions           ***/
/***  dvo   1.29    06/13/2011  Stop stripping leading non-digit     ***/
/***                            characters from HandlerSWRev         ***/
/***  dvo   1.30    06/23/11    Add HandlerGetNumberOfEnabledSites   ***/
/***  dvo   1.31    07/25/11    Fix unused variable warnings         ***/
/***  phb   1.32    10/05/11    Coverity fixes                       ***/
/***  dvo   1.33    10/04/12    Fix for possible string overrun in   ***/
/***                            HandlerCheckMinSWRev                 ***/
/***                                                                 ***/
/***********************************************************************/


//
//
//    This is some basic background information on the HandlerDriver class and the
//    Handler-specific extensions to this class
//
//       1. The underlying HandlerDriver class is defined in HandlerDriver.cxx/HandlerDriver.hxx.
//       2. All of the HD classes are extensions of the HandlerDriver class. Each HD extension
//           driver has it's own HD_<handler_type>.cxx and .hxx file
//       3. There are four groups of functions in HandlerDriver and potentially five in the HD extensions:
//           They are grouped in HandlerDriver.cxx with the following comments:
//
//    GROUP 1:
//    
//    /*                                                                                        */
//    /* These are utilities used by the HandlerDrivers and WILL NOT be overridden              */
//    /*                                                                                        */
//    
//    This is a location where any standard utilities needed by the HandlerDrivers go.
//    What is in this section should never have overrides in any HD_ extension class.
//    These should not be handler specific. They are mostly routines for handling data
//    management housekeeping, which you'll see by the names.
//    
//    
//    GROUP 2:
//    
//    /*                                                                                        */
//    /* These are standard handler functions that are not handler specific and WILL NOT be     */
//    /* overridden                                                                             */
//    /*                                                                                        */
//     
//    These are functions that actually do interact with the handler, but are general enough to
//    be locked away in HandlerDriver and never changed for any handler type. At least, that is
//    what I think now. If that turns out to be wrong for any function, it should be moved to
//    the location functions that are allowed to be overridden.
//    
//    GROUP 3:
//    
//    /*                                                                                        */
//    /* These functions are designed to be overridden by the handler-specific versions         */
//    /*                                                                                        */
//    
//    These functions should ALWAYS be overridden in the HD_ extension class. This is basically
//    the set of commands and capabilities of each handler type.
//    
//    GROUP 4:
//    
//    /*                                                                                        */
//    /*                                                                                        */
//    /* These are the actual functions to communicate with handlers. In many cases, these will */
//    /* be the actual function used. In some cases, the handler-specific code will override.   */
//    /*                                                                                        */
//    /*                                                                                        */
//    
//    This is where all the work is on doing a new HD_ extension class. Each of these must be 
//    evaluated for each new handler type. If the code in HandlerDriver.cxx will work for the
//    new handler type, then you do not put this function in the HD_ extension class. If the 
//    code in HandlerDriver.cxx will not work for the new handler type, then you put the same
//    function call, same arguments into the new HD_ extension class, and the new code will 
//    override the "standard" code for the new handler type.
//    
//    
//    GROUP 5:  (FOUND IN HD_ extension classes ONLY)
//    
//    
//    //
//    // Castle specific
//    //
//    
//    
//    Sometimes an HD_ extension class will need some handler-specific utility. Maybe because the
//    organization of some response needs special parsing, for instance. There is one other section in the HD_ extension
//    classes
//    
//    In order to leave something relatively supportable behind us, we need to keep the functions organized
//    similar to this. I actually spent a lot of effort on the HD_ extensions I wrote trying to make sure that the
//    order of the functions was the same as the order in HandlerDriver.
//    
//    





#include <std_globs.hxx>
#include <stdio.h>
#include "debug_goodies.hxx"
#include "TIFileIO.hxx"
#include "HandlerDriver.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

void LogError(const char * fmt, ...);
const char* TIHandlerTypeStr(int);
void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
boolean     OnHardware();
void        TIWaitDelay(int delay);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);
int         GetGTBinCounter(int bin, int gtmode);
int         GetGTRecategorizedTotalCount(int gtmode);
int         GetGTTotalSummaryCount(int gtmode);




HandlerDriver::HandlerDriver(TIHandlerType handlertype)      // Constructor
{
  SaveGTLen = 0;
  HandlerClearGTData(SaveGTData);
  handler_type = handlertype;
  sitemapverifymodestatus = FALSE;
  RetestPlatformsCleared = false;
  RetestPlatformsFound = false;
  CurrentHighSerialNumber = 0;
  CurrentHardBin = 0;
  HighSerialSiteNumber = 1;
  strcpy(HANDLER_WARNING_BANNER, 
   "**********************************************************************\n\
    \n\
    HH    HH      AAA      NNN   NN  DDDDD   LL      EEEEE  RRRRRRR !!\n\
    HH    HH     AA AA     NNNN  NN  DD  DD  LL      EE     RR   RR !!\n\
    HHHHHHHH    AA   AA    NN NN NN  DD  DD  LL      EEEE   RRRRRRR !!\n\
    HH    HH   AAAAAAAAA   NN  NNNN  DD  DD  LL      EE     RR  RR  !!\n\
    HH    HH  AA       AA  NN   NNN  DDDDD   LLLLLL  EEEEE  RR   RR !!\n\
    \n\
    \n\
    WW         WW  AAA     RRRRRRR NNN   NN IIIIII NNN   NN GGGGGG  !!\n\
     WW   W   WW  AA AA    RR   RR NNNN  NN   II   NNNN  NN GG      !!\n\
      WW WWW WW  AAAAAAA   RRRRRRR NN NN NN   II   NN NN NN GGGGGG  !!\n\
       WWW WWW  AA     AA  RR  RR  NN  NNNN   II   NN  NNNN GG  GG  !!\n\
        W   W  AA       AA RR   RR NN   NNN IIIIII NN   NNN GGGGGG  !!\n\
    \n\
    **********************************************************************\n");
 memset(RetestPlatforms,0x00,sizeof(RetestPlatforms));
}

HandlerDriver::~HandlerDriver()     // Destructor
{

}

/*                                                                                        */
/* These are utilities used by the HandlerDrivers and WILL NOT be overridden              */
/*                                                                                        */

void HandlerDriver::SetCurrentUnitData(int array_size, const int *sernum, const int *site, const int *hardbin)
{
  for (int ii=1; ii<array_size; ii++)
  {
    if (sernum[ii] > GetCurrentSerialNumber())           // Must find highest serial number
    {
      CurrentHighSerialNumber = sernum[ii];
      HighSerialSiteNumber = site[ii];
      CurrentHardBin = hardbin[ii];
    }
  }
}

void HandlerDriver::ClearCurrentUnitData()
{
  CurrentHighSerialNumber = 0;
  HighSerialSiteNumber = 1;
  CurrentHardBin = 0;
}

int HandlerDriver::GetCurrentSerialNumber()
{
  return CurrentHighSerialNumber;
}

int HandlerDriver::GetCurrentHardBin()
{
  return CurrentHardBin;
}

int HandlerDriver::GetHighSerialSiteNumber()
{
  return HighSerialSiteNumber;
}

void HandlerDriver::UpdateTestWareDMessageData(int site, int serno, int bin, int softbin)
{
  char message[HANDLERSTRSIZE];

  if (softbin == 0)
  {
    sprintf(message, "@TWPI=D HANDLER=1 SITE=%d UNIT=%d BIN=%d", site, serno, bin);
  }
  else
  {
    sprintf(message, "@TWPI=D HANDLER=1 SITE=%d UNIT=%d BIN=%d SOFTBIN=%d", site, serno, bin, softbin);
  }
  HandlerSet(message);
}

void HandlerDriver::ResetTestWareDPointer()
{
  char message[HANDLERSTRSIZE];
  if (GetCurrentSerialNumber() > 0) 
  {
    sprintf(message, "@TWPI=D HANDLER=1 SITE=%d UNIT=%d BIN=%d", GetHighSerialSiteNumber(), GetCurrentSerialNumber(), GetCurrentHardBin());
    HandlerSet(message);
  }
}

/*                                                                                        */
/* For any BIN103 (UNTESTED) or BIN104 (UNEXPECTED) units sent to RETEST, log them to     */
/* TestWare so that the physical counts of a potential RETEST segment will be correct     */
/*                                                                                        */

void HandlerDriver::SendTestWareReconciliationDMessages(int gtdatabybin[MAX_SITE_PLUSONE][HANDLERBINSIZE], int numsites, int gtmode)
{
  int site;
  int unit;
  int newsernum = GetCurrentSerialNumber();
  int bin;
  switch (gtmode)
  {
    case GTRMode:  bin = 103; break;
    case GTVRMode: bin = 104; break;
    case GTSMode:  bin = 105; break;
    default : bin=110;                   // ERROR condition
  }
  if (gtmode == GTSMode)
  {
    LogError("SendTestWareReconciliationDMessages SHOULD NOT BE DONE FOR GTSMode COUNTERS");
  }
  for (site=1; site<=numsites; site++)
  {
    if (gtdatabybin[site][104] > 0) 
    {
      LogError("Send SITE %d D messages for %d GT%d UNTESTED", site, gtmode, gtdatabybin[site][104]);
      for (unit=1; unit<=gtdatabybin[site][104]; unit++)
      {
        newsernum++;
        UpdateTestWareDMessageData(site, newsernum, bin, 103);
      }
    }
    if (gtdatabybin[site][103] > 0) 
    {
      LogError("Send SITE %d D messages for %d GT%d UNEXPECTED", site, gtmode, gtdatabybin[site][103]);
      for (unit=1; unit<=gtdatabybin[site][103]; unit++)
      {
        newsernum++;
        UpdateTestWareDMessageData(site, newsernum, bin, 105);
      }
    }
  }
  // Clear any saved GTR data, get ready for next lot
  SaveGTLen = 0;
  HandlerClearGTData(SaveGTData);

  if (IsTIStripHandler()) 
  {
     HandlerCheckForUntestedStrips();
  }

}

/*****************************************************************************
* *** HandlerClearGTData
*
*  DESCRIPTION: Clear a GTData record
*****************************************************************************/
void HandlerDriver::HandlerClearGTData(int gtdata[MAX_GT_LIST_LEN][GT_RECORDS])
{
  for (int ii=0; ii<MAX_GT_LIST_LEN; ii++)
  {
    gtdata[ii][GT_SITE] = 0;
    gtdata[ii][GT_SERNO] = 0;
    gtdata[ii][GT_BIN] = 0;
  }
}

int HandlerDriver::HandlerAppendGTData(int dest[MAX_GT_LIST_LEN][GT_RECORDS], int source[MAX_GT_LIST_LEN][GT_RECORDS], int gtrecords, int savegtlen)
{
  int ii;
  int shiftsize;
  if ((savegtlen + gtrecords) >= MAX_GT_LIST_LEN)            // Shift all data downward to make room for new records
  {                                                          // which will save the most recent 100 GT records
    shiftsize = (savegtlen + gtrecords) - MAX_GT_LIST_LEN;
    if (shiftsize > MAX_GT_LIST_LEN)                         // This should never happen
    {
      HandlerClearGTData(dest);
      savegtlen = 0;
      LogError("HandlerAppendGTData shift unexpectedly large. Current length = %d, New records = %d", savegtlen, gtrecords);
    }
    else
    {
      for (ii=shiftsize; ii < savegtlen; ii++)
      {
        dest[ii-shiftsize][GT_SITE] = source[ii][GT_SITE];
        dest[ii-shiftsize][GT_SERNO] = source[ii][GT_SERNO];
        dest[ii-shiftsize][GT_BIN] = source[ii][GT_BIN];
        savegtlen -= shiftsize;
      }
    }
  }

  for (ii=savegtlen; ii< (savegtlen+gtrecords); ii++)
  {
    dest[ii][GT_SITE] = source[ii-savegtlen][GT_SITE];
    dest[ii][GT_SERNO] = source[ii-savegtlen][GT_SERNO];
    dest[ii][GT_BIN] = source[ii-savegtlen][GT_BIN];
  }
  return (savegtlen + gtrecords);
}

void HandlerDriver::UpdateGTRecord(int gtrec[GT_RECORDS], int site, int serno, int bin)
{
  gtrec[GT_SITE] = site;
  gtrec[GT_SERNO] = serno;
  if (serno > 0)        { gtrec[GT_BIN] = bin; }    // Reassigning a tested and BINned unit
  else if (serno == 0)  { gtrec[GT_BIN] = 104; }    // Sorting an UNTESTED unit
  else if (serno < 0)   { gtrec[GT_BIN] = 103; }    // Sorting an UNEXPECTED unit
LogError("Updated GT Record site=%d serno=%d bin=%d", gtrec[GT_SITE], gtrec[GT_SERNO], gtrec[GT_BIN]);
}

int HandlerDriver::UpdateCurrentGTData(int gtdata[MAX_GT_LIST_LEN][GT_RECORDS], int currdatalen, char* hdlrstr, 
                                    const int savegtdata[MAX_GT_LIST_LEN][GT_RECORDS], const int savegtlen)
{
  char* currgt;
  int site=0;
  int serno=0;
  int bin=0;
  int ii;
  boolean duplicatedata;

  currgt = strtok(hdlrstr, ";");
  while (currgt != NULL)
  {
    sscanf(currgt, "%d,%d,%d", &site, &serno, &bin);
    duplicatedata = FALSE;
    for (ii=0; ii< currdatalen; ii++)                        // Check for duplicate serial numbers
    {
      if ((serno == gtdata[ii][GT_SERNO]) && (serno > 0))   //  UNTESTED (serno 0) and UNEXPECTED (serno -1) assumed never duplicates
      {
        LogError("Duplicate GT data found: %s", currgt);
        UpdateGTRecord(gtdata[ii], site, serno, bin);       //  If we find a duplicate, we use the newer data. It should never 
        duplicatedata = TRUE;                               //  actually be different
      }
    }
    for (ii=0; ii< savegtlen; ii++)                             // Check for duplicate serial numbers from previous record
    {                                                           // (Used to handle duplicates between GTR and GTS)
      if ((serno == savegtdata[ii][GT_SERNO]) && (serno > 0))   // UNTESTED (serno 0) and UNEXPECTED (serno -1) assumed never duplicates
      {                                                         // If this happens we IGNORE the second instance of the unit (we will ignore the GTS)
        LogError("Duplicate GT data from PREVIOUS record: %s", currgt);
        duplicatedata = TRUE;
      }
    }
    if (!duplicatedata)
    {
      UpdateGTRecord(gtdata[currdatalen], site, serno, bin);
      currdatalen++;
    }
    currgt = strtok(NULL, ";");
  }
  return currdatalen;
}

/*                                                                                        */
/* These are standard handler functions that are not handler specific and WILL NOT be     */
/* overridden                                                                             */
/*                                                                                        */


boolean HandlerDriver::is_critical_jam(const char* jamstr)
{
    const char* code_str = { "" };
    int ii = 0;
    do 
    {
        code_str = GetCriticalJam(ii);
        if (strequ(jamstr, code_str)) { return true; }
        ii++;
    }
    while (!isnullstr(code_str));
    return false;
}
boolean HandlerDriver::is_core_jam(const char* jamstr)
{
    const char* code_str = { "" };
    int ii = 0;
    do 
    {
        code_str = GetCoreJam(ii);
        if (strequ(jamstr, code_str)) { return true; }
        ii++;
    }
    while (!isnullstr(code_str));
    return false;
}
boolean HandlerDriver::is_outp_jam(const char* jamstr)
{
    const char* code_str = { "" };
    int ii = 0;
    do 
    {
        code_str = GetOutputJam(ii);
        if (strequ(jamstr, code_str)) { return true; }
        ii++;
    }
    while (!isnullstr(code_str));
    return false;
}

boolean HandlerDriver::IsDutInSocketCE(char* respstr)
{
  if (isdigit(respstr[0]) && (respstr[0] != '0'))
    return TRUE;
  else
    return FALSE;
}

boolean HandlerDriver::HandlerHasParts()
{
    const int MAXTRIES=5;
    const char *waiting_msg = "Checking for part in handler socket.";
    const char *dot_msg = ".";
    char response[HANDLERSTRSIZE] = "";
    long insertwait = HANDLERINSERTWAIT;
    boolean msgsent = FALSE;
    boolean rtnval = FALSE;

    char inquiry[10];
    sprintf(inquiry, "^%s", GetPollForPartsQueryString());

    if (IsSPCHandler())
    {
        for (int ii=1; ii <= MAXTRIES; ii++)
        {
            if (!isnullstr(waiting_msg) && !msgsent) 
            { 
              fprintf(stdout, waiting_msg); 
              msgsent = TRUE;
            }
            else 
            {
              fprintf(stdout, dot_msg);
           }
            if (insertwait > 0) { TIWaitDelay(insertwait); }
            HandlerQuery(inquiry, response);
            if (IsDutInSocketCE(response))
            {
              rtnval = TRUE; 
              break;
            }
        }
        fprintf(stdout, "\n");
    }
    else
    {
      rtnval = TRUE;     // If not an SPC Handler, assume handler has parts
    }
    return rtnval;
} // HandlerHasParts


int HandlerDriver::HandlerReadIntValue(const char* inquiry)
{
    int handlerresp=-99;
    char        response[HANDLERSTRSIZE] = "";
    if (!isnullstr(inquiry)) 
    {
        HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
        handlerresp = atoi(response);
    }

    return handlerresp;
}


/*                                                                                        */
/* These two functions log unexpected Unimplemented accesses so they can be debugged.     */
/*                                                                                        */


boolean HandlerDriver::HandlerOpUnimplemented(boolean fake_success, const char* callfn)
{
    LogError("%25s: No Handlerstring available for %s", TIHandlerTypeStr(handler_type), callfn);
    return fake_success;
}


boolean HandlerDriver::HandlerOpUnsupported(boolean fake_success, const char* callfn)
{
    LogError("Handler does not support this operation %s", callfn);
    return fake_success;
}




/*                                                                                        */
/* These functions are designed to be overridden by the handler-specific versions         */
/*                                                                                        */

const char* HandlerDriver::GetCoreJam(int idx)
{
  const char* jam = "";
  return jam;
}

const char* HandlerDriver::GetOutputJam(int idx)
{
  const char* jam = "";
  return jam;
}

const char* HandlerDriver::GetCriticalJam(int idx)
{
  const char* jam = "";
  return jam;
}

const char* HandlerDriver::HandlerGetSPCTypeString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetSPCTypeString()\n");
  LogError("HD Handler specific driver is missing HandlerGetSPCTypeString()");
  return "UNKNOWNHANDLER";
}

const char* HandlerDriver::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerTypeString()\n");
  LogError("HD Handler specific driver is missing HandlerTypeString()");
  return "UNKNOWNHANDLERTYPE";
}

const char* HandlerDriver::HandlerGetStartString()
{
  LogError("HD Handler specific driver is missing HandlerGetStartString()");
  return "UNKNOWCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetStopString()
{
  LogError("HD Handler specific driver is missing HandlerGetStopString()");
  return "UNKNOWCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetContactorSetPointString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetContactorSetPointString()\n");
  LogError("HD Handler specific driver is missing HandlerGetContactorSetPointString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerSetContactorSetPointString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerSetContactorSetPointString()\n");
  LogError("HD Handler specific driver is missing HandlerSetContactorSetPointString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetContactorActualTempString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetContactorActualTempString()\n");
  LogError("HD Handler specific driver is missing HandlerGetContactorActualTempString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetHighGuardbandString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetHighGuardbandString()\n");
  LogError("HD Handler specific driver is missing HandlerGetHighGuardbandString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetLowGuardbandString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetLowGuardbandString()\n");
  LogError("HD Handler specific driver is missing HandlerGetLowGuardbandString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerSetHighGuardbandString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerSetHighGuardbandString()\n");
  LogError("HD Handler specific driver is missing HandlerSetHighGuardbandString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerSetLowGuardbandString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerSetLowGuardbandString()\n");
  LogError("HD Handler specific driver is missing HandlerSetLowGuardbandString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetSoakTimeString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetSoakTimeString()\n");
  LogError("HD Handler specific driver is missing HandlerGetSoakTimeString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerSetSoakTimeString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerSetSoakTimeString()\n");
  LogError("HD Handler specific driver is missing HandlerSetSoakTimeString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetIntocontactorString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetIntocontactorString()\n");
  LogError("HD Handler specific driver is missing HandlerGetIntocontactorString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "off";
  char* onstate = "on";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HandlerDriver::HandlerSetIntocontactorString(boolean onoff)
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerSetIntocontactorString(boolean onoff)\n");
  LogError("HD Handler specific driver is missing HandlerSetIntocontactorString(boolean onoff)");
  return "UNKNOWNCOMMANDSTRING";
}

boolean HandlerDriver::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return FALSE;
}

const char* HandlerDriver::HandlerGetYieldString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetYieldString()\n");
  LogError("HD Handler specific driver is missing HandlerGetYieldString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerClearYieldString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerClearYieldString()\n");
  LogError("HD Handler specific driver is missing HandlerClearYieldString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetSortYieldString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetSortYieldString()\n");
  LogError("HD Handler specific driver is missing HandlerGetSortYieldString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerClearSortYieldString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerClearSortYieldString()\n");
  LogError("HD Handler specific driver is missing HandlerClearSortYieldString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetAutoReprobeString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetAutoReprobeString()\n");
  LogError("HD Handler specific driver is missing HandlerGetAutoReprobeString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerRetractString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerRetractString()\n");
  LogError("HD Handler specific driver is missing HandlerRetractString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerInsertString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerInsertString()\n");
  LogError("HD Handler specific driver is missing HandlerInsertString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetJamNumberString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetJamNumberString()\n");
  LogError("HD Handler specific driver is missing HandlerGetJamNumberString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetTempEnableString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetTempEnableString()\n");
  LogError("HD Handler specific driver is missing HandlerGetTempEnableString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetStatusString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetStatusString()\n");
  LogError("HD Handler specific driver is missing HandlerGetStatusString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetTypeString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetTypeString()\n");
  LogError("HD Handler specific driver is missing HandlerGetTypeString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetSiteMapString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetSiteMapString()\n");
  LogError("HD Handler specific driver is missing HandlerGetSiteMapString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetNumSitesString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetNumSitesString()\n");
  LogError("HD Handler specific driver is missing HandlerGetNumSitesString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetIDString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetIDString()\n");
  LogError("HD Handler specific driver is missing HandlerGetIDString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetSWVersionString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetSWVersionString()\n");
  LogError("HD Handler specific driver is missing HandlerGetSWVersionString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetSocketDelayString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetSocketDelayString()\n");
  LogError("HD Handler specific driver is missing HandlerGetSocketDelayString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetXDimString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetXDimString()\n");
  LogError("HD Handler specific driver is missing HandlerGetXDimString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetYDimString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetYDimString()\n");
  LogError("HD Handler specific driver is missing HandlerGetYDimString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetPkgString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetPkgString()\n");
  LogError("HD Handler specific driver is missing HandlerGetPkgString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetGTRString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetGTRString()\n");
  LogError("HD Handler specific driver is missing HandlerGetGTRString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetGTVRString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetGTVRString()\n");
  LogError("HD Handler specific driver is missing HandlerGetGTVRString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetGTSString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetGTSString()\n");
  LogError("HD Handler specific driver is missing HandlerGetGTSString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerSetGTREnableString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerSetGTREnableString()\n");
  LogError("HD Handler specific driver is missing HandlerSetGTREnableString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerSetGTRDisableString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerSetGTRDisableString()\n");
  LogError("HD Handler specific driver is missing HandlerSetGTRDisableString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetGTREnableString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetGTREnableString()\n");
  LogError("HD Handler specific driver is missing HandlerGetGTREnableString()");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetSiteOffsetString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetSiteOffsetString()\n");
  LogError("HD Handler specific driver is missing HandlerGetSiteOffsetString()");
  return "";
}

const char* HandlerDriver::HandlerGetRowsColsString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetRowsColsString()\n");
  LogError("HD Handler specific driver is missing HandlerGetRowsColsString()");
  return "";
}

const char* HandlerDriver::HandlerGetStripIDString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetStripIDString()\n");
  LogError("HD Handler specific driver is missing HandlerGetStripIDString()");
  return "";
}

const char* HandlerDriver::HandlerGetXYString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetXYString()\n");
  LogError("HD Handler specific driver is missing HandlerGetXYString()");
  return "";
}

const char* HandlerDriver::HandlerSetLotNameString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerSetLotNameString()\n");
  LogError("HD Handler specific driver is missing HandlerSetLotNameString()");
  return "";
}


const char* HandlerDriver::HandlerSetRedLightString(boolean onoff)
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerSetRedLightString(boolean onoff)\n");
  LogError("HD Handler specific driver is missing HandlerSetRedLightString(boolean onoff)");
  return "UNKNOWNCOMMANDSTRING";
}

const char* HandlerDriver::HandlerGetSecurityLevelString()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetSecurityLevelString()\n");
  LogError("HD Handler specific driver is missing HandlerSetRedGetSecurityLevelString()");
  return "UNKNOWNCOMMANDSTRING";
}


int HandlerDriver::HandlerNumberContactorTempZones()
{
  return 1;
}

int HandlerDriver::HandlerEmptyStatusCheckValue()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerEmptyStatusCheckValue()\n");
  LogError("HD Handler specific driver is missing HandlerEmptyStatusCheckValue()");
  return 0;
}

int HandlerDriver::HandlerDoorsStatusCheckValue()
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerDoorsStatusCheckValue()\n");
  LogError("HD Handler specific driver is missing HandlerDoorsStatusCheckValue()");
  return 0;
}

int HandlerDriver::GetMaxHandlerBin()
{
  fprintf(stdout, "HD Handler specific driver is missing GetMaxHandlerBin()\n");
  LogError("HD Handler specific driver is missing GetMaxHandlerBin()");
  return 0;
}

int HandlerDriver::GetMaxLegalHardBin()
{
  fprintf(stdout, "HD Handler specific driver is missing GetMaxLegalHardBin()\n");
  LogError("HD Handler specific driver is missing GetMaxLegalHardBin()");
  return 0;
}

int HandlerDriver::GetHandlerRetestBin()
{
  fprintf(stdout, "HD Handler specific driver is missing GetHandlerRetestBin()\n");
  LogError("HD Handler specific driver is missing GetHandlerRetestBin()");
  return 0;
}

int HandlerDriver::GetMaxHandlerSiteCapability()   // Will not need to be overridden
{
  return MaxSitesByHandler[handler_type];
}

void HandlerDriver::HandlerGetMinSWRev(int &major, int &minor)
{
  fprintf(stdout, "HD Handler specific driver is missing HandlerGetMinSWRev\n");
  LogError("HD Handler specific driver is missing HandlerGetMinSWRev");
  major = 0;
  minor = 0;
}

const char* HandlerDriver::GetMediaOrientationString()
{
  fprintf(stdout, "HD Handler specific driver is missing GetMediaOrientationString()\n");
  LogError("HD Handler specific driver is missing GetMediaOrientationString()");
  return "";
}

const char* HandlerDriver::GetOriginLocString()
{
  fprintf(stdout, "HD Handler specific driver is missing GetOriginLocString()\n");
  LogError("HD Handler specific driver is missing GetOriginLocString()");
  return "";
}

/*                                                                                        */
/*  These functions will be good for most handlers, but have to be overridden for some    */
/*                                                                                        */

int HandlerDriver::GetHandlerVisionBin()                 // Only for the few handlers with Vision inspection
{
  return 0;
}

const char* HandlerDriver::GetPollForPartsQueryString()
{
  const char* qstr = "CE";
  return qstr;
}

boolean HandlerDriver::IsSPCHandler()           // Default is to assume it is an SPCHandler, override to turn off
{
  return TRUE;
}

boolean HandlerDriver::IsTIHandler()           // Default is to assume it is a Handler, Probers must override
{
  return TRUE;
}

boolean HandlerDriver::IsTIProber()           // Default is to assume it is a Handler, Probers override
{
  return FALSE;
}

boolean HandlerDriver::IsTWACProber()         // Default is to assume it is a Handler, Probers override
{
  return FALSE;
}
boolean HandlerDriver::IsTIStripHandler()           // Default is to assume it is not a Strip Handler, override is needed
{
  return FALSE;
}


int HandlerDriver::GetMaxHandlerRule32LostUnitsAllowed(int sqty)  // Default is 0 lost units allowed, gravity handlers override
{
  return 0;
}

int HandlerDriver::GetMaxHandlerRule10MissingUnitsAllowed()      // Default is 0 lost units allowed, gravity handlers override
{
  return 0;
}

int HandlerDriver::GetMaxHandlerRule28MissingUnitsAllowed()     // Default is 0 lost units allowed, gravity handlers override
{
  return 0;
}

boolean HandlerDriver::PackageDimensionInInches()              // Return true if package dimension in inches, false is millimeters
{
  return TRUE;
}

int HandlerDriver::HandlerOperatorSecurityLevelValue()         // Usual value of OperatorSecurityLevel is 1, may be different on some handlers
{
  return 1;
}


/*                                                                                        */
/*                                                                                        */
/* These are the actual functions to communicate with handlers. In many cases, these will */
/* be the actual function used. In some cases, the handler-specific code will override.   */
/*                                                                                        */
/*                                                                                        */

/*****************************************************************************
* *** HandlerCheckSRQMask ***
*
*  DESCRIPTION:
*    check SRQ mask for corruption
*****************************************************************************/
boolean HandlerDriver::HandlerCheckSRQMask(int expect)
{
    return TRUE;
}



/*****************************************************************************
* *** HandlerSetSRQMask ***
*
*  DESCRIPTION:
*    Procedure to write SRQ mask if it gets corrupted
*****************************************************************************/
boolean HandlerDriver::HandlerSetSRQMask()
{
    return TRUE;
}

/*****************************************************************************
* *** HandlerSRQByte ***
*
*  DESCRIPTION:
*    Queries the current handler Service Request byte value.
*****************************************************************************/
int HandlerDriver::HandlerSRQByte(int default_val)
{
    return default_val;
}



/*****************************************************************************
* *** HandlerLotStart ***
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerDriver::HandlerLotStart(TIScreenType screentype, const char* smslotnum)
{
  // For most handlers do nothing
}

/*****************************************************************************
* *** HandlerDisableSpecialStates
*
*  DESCRIPTION: Disables any special handler states like GTR and GTS that 
*               the USP may have initiated on the handler. 
*
*****************************************************************************/
boolean HandlerDriver::HandlerDisableSpecialStates()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerEndLot   ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerEndLot()
{
  boolean status = FALSE;
  while (!status)
  {
    status = HandlerDisableSpecialStates();
    if (!status)
    { 
      ms_sleep(2000); 
    }
  }
  return status;
}

/*****************************************************************************
* *** HandlerAutomationCheck ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerAutomationCheck()
{
    return TRUE;
}



/*****************************************************************************
* *** HandlerIDCheck ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerIDCheck(const char * handlername)
{
    char  inquiry[HANDLERSTRSIZE];
    char        response[HANDLERSTRSIZE] = "";
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetIDString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
    }
    fprintf(stdout,  "Checking Handler Name %s Actual Handler Name %s\n", handlername, response);
    return (strstr(response, handlername) != 0) ? TRUE : FALSE;
}


/*****************************************************************************
* *** HandlerStartImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerStartImmediate()
{
    char     inquiry[HANDLERSTRSIZE];
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetStartString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerSet(inquiry);
      fprintf(stdout,  "HANDLER HAS BEEN STARTED FROM THE TEST PROGRAM\n");
      return TRUE;
    }
    else
    {
      return FALSE;
    }
}


/*****************************************************************************
* *** HandlerStopImmediate ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerStopImmediate()
{
    char     inquiry[HANDLERSTRSIZE];
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetStopString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerSet(inquiry);
      fprintf(stdout,  "HANDLER HAS BEEN STOPPED FROM TEST PROGRAM\n");
      fprintf(stdout,  "DO NOT TRY TO REGAIN CONTROL OF THE HANDLER\n");
      return TRUE;
    }
    else
    {
      return FALSE;
    }
}


/*****************************************************************************
* *** HandlerCheckTempSetPoint ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerCheckTempSetPoint(int testtempvalue)
{
    int handlertemp;
    char inquiry[HANDLERSTRSIZE];
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetContactorSetPointString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      handlertemp = HandlerReadIntValue(inquiry);
      if (testtempvalue == handlertemp) { return TRUE;  }
      else                              { return FALSE; }
    }
    else
    {
      return TRUE;
    }
}


/*****************************************************************************
* *** HandlerCheckTemp ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerCheckTemp(int checktemp)
{
    return HandlerCheckTempSetPoint(checktemp);
}

/*****************************************************************************
* *** HandlerGetPackage ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HandlerDriver::HandlerGetPackage()
{
    char        inquiry[HANDLERSTRSIZE];
    static char  response[HANDLERSTRSIZE] = "";
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetPkgString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
    }
    return response;
}


/*****************************************************************************
* *** HandlerSetTemp ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerSetTemp(int temperature)
{
    zstr        command;
    command << HandlerSetContactorSetPointString() << " " << temperature;
    if (command.strlen() > 0)
    {
      HandlerSet(command);
      if (!HandlerCheckTemp(temperature))
      {
          fprintf(stdout,  "VERIFICATION OF HandlerSetTemp FAILED\n");
          return FALSE;
      }
      fprintf(stdout,  "HandlerTemp Set to %d\n", temperature);
    }
    return TRUE;
}


/*****************************************************************************
* *** HandlerCheckActualTemp ***
*
*  DESCRIPTION:
*    Verifies that the handler temperature matches the expected value within
*    +/- the guardband limit.
*****************************************************************************/
boolean HandlerDriver::HandlerCheckActualTemp(int settemp, int guardband)
{
    int        actualtemp;
    int        upperspectemp = settemp + guardband;
    int        lowerspectemp = settemp - guardband;
    int        zones;
    char       inquiry[HANDLERSTRSIZE] = "";
    char       response[HANDLERSTRSIZE] = "";
    boolean result = TRUE;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetContactorActualTempString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {

      zones = HandlerNumberContactorTempZones();

      fprintf(stdout,  "Checking for Temperature set to: %dC\n", settemp);
      fprintf(stdout,  "Checking for Guardband   set to: %dC\n", guardband);
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);

      const char* tdata = response;
      for (int zone = 1; zone <= zones; zone++)
      {
          if (!isnullstr(inquiry)) { actualtemp = atoi(tdata); }
          // set up for next zone if applicable
          while (isdigit(*tdata) || *tdata == '-' || isspace(*tdata)) { tdata++; }
          if (ispunct(*tdata)) { tdata++; }    // skip over any delimeter like a comma etc
          if (actualtemp > upperspectemp || actualtemp < lowerspectemp) { result = FALSE; }
          if (zones > 1) { fprintf(stdout, "Actual Temperature of Zone %d is: %dC\n", zone, actualtemp); }
          else           { fprintf(stdout, "Actual Temperature of Contact site is: %dC\n",  actualtemp); }

      }
      fprintf(stdout, "Actual Temperature of Contact site is: %dC\n",  actualtemp);
    }
    return result;
}

/*****************************************************************************
* *** HandlerCheckHighGuard ***
*
*  DESCRIPTION: 
*****************************************************************************/
boolean HandlerDriver::HandlerCheckHighGuard(int temperature)
{
    int     temp;
    char    inquiry[HANDLERSTRSIZE];
    if (HandlerCheckTemp(AMBIENT_TEMP))
    {
        fprintf(stdout,  "HandlerTemp Set to 25C-No need to check High Guardband.\n");
        return TRUE;
    }
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetHighGuardbandString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      temp = HandlerReadIntValue(inquiry);
      fprintf(stdout,  "Handler HighGuard Band set to: %ddegC\n", temp);
      return (temp == temperature) ? TRUE : FALSE;
    }
    else
    {
      return TRUE;
    }
}

/*****************************************************************************
* *** HandlerCheckLowGuard ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerCheckLowGuard(int temperature)
{
    int     temp;
    char    inquiry[HANDLERSTRSIZE];
    if (HandlerCheckTemp(AMBIENT_TEMP))
    {
        fprintf(stdout,  "HandlerTemp Set to 25C-No need to check Low Guardband.\n");
        return TRUE;
    }
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetLowGuardbandString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      temp = HandlerReadIntValue(inquiry);
      fprintf(stdout,  "Handler LowGuard Band set to: %ddegC\n", temp);
      return (temp == temperature) ? TRUE : FALSE;
    }
    else
    {
      return TRUE;
    }
}

/*****************************************************************************
* *** HandlerSetHighGuard ***
*
*  DESCRIPTION:
*    Set the handlers high temperature guardband.
*****************************************************************************/
boolean HandlerDriver::HandlerSetHighGuard(int temperature)
{
    zstr        command;
    boolean result = TRUE;

   command << HandlerSetHighGuardbandString() << " " << temperature;
   if (command.strlen() > 0)
   {
     HandlerSet(command);
     if (!HandlerCheckHighGuard(temperature))
     {
       fprintf(stdout,  "VERIFICATION OF HandlerSetHighGuard FAILED\n");
       result = FALSE;
     }
     if (result)
     {    
       fprintf(stdout,  "Handler High Guard Band Set to %d\n",  temperature);
     }
   }
   return result;
}


/*****************************************************************************
* *** HandlerSetLowGuard ***
*
*  DESCRIPTION:
*    Set the handlers low temperature guardband.
*****************************************************************************/
boolean HandlerDriver::HandlerSetLowGuard(int temperature)
{
    zstr        command;
    boolean result = TRUE;

    command << HandlerSetHighGuardbandString() << " " << temperature;
    if (command.strlen() > 0)
    {
      HandlerSet(command);
      if (!HandlerCheckLowGuard(temperature))
      {
          fprintf(stdout,  "VERIFICATION OF HandlerSetLowGuard FAILED\n");
         result = FALSE;
      }
      if (result)
      {
        fprintf(stdout,  "Handler Low Guard Band Set to %d\n", temperature);
      }
    }
    return result;
}


/*****************************************************************************
* *** HandlerSetSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerSetSoakTime(int time_s)
{
    char        command[HANDLERSTRSIZE];


    boolean HandlerSetSoakTime_result = TRUE;
    sprintf(command , "%s %d", HandlerSetSoakTimeString(), time_s);
    if (strlen(HandlerSetSoakTimeString()) > 0)
    {
      HandlerSet(command);
      if (!HandlerCheckSoakTime(time_s))
      {   
          fprintf(stdout,  "VERIFICATION OF HandlerSetSoakTime FAILED\n");
          HandlerSetSoakTime_result = FALSE;
      }
      else
      {
          fprintf(stdout,  "Handler SoakTime Set to %dseconds\n", time_s);
      }
      return HandlerSetSoakTime_result;
    }
    else
    {
      return TRUE;
    }
}

/*****************************************************************************
* *** HandlerGetSoakTime ***
*
*  DESCRIPTION:
*    Returns the handler soaktime setting in seconds.
*****************************************************************************/
int HandlerDriver::HandlerGetSoakTime()
{
    char       inquiry[HANDLERSTRSIZE] = "";
    int        result = 0;
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetSoakTimeString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      result = HandlerReadIntValue(inquiry);
    }
    return result;
}

/*****************************************************************************
* *** HandlerCheckSoakTime ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerCheckSoakTime(int expected)
{
    if (HandlerCheckTemp(AMBIENT_TEMP))
    {
        fprintf(stdout,  "HandlerTemp Set to 25C-No need to enable SoakTime.\n");
        return TRUE;
    }
    int actual = HandlerGetSoakTime();
    fprintf(stdout,  "Handler Soak Time set to: %d seconds, expected %d\n", actual, expected);
    return (actual == expected) ? TRUE : FALSE;
}

/*****************************************************************************
* *** HandlerSetIntocontactor ***
*
*  DESCRIPTION:
*    Function to Enable/Disable the handler contactor. Passing a "TRUE"
*    will DISABLE the contactor, "FALSE" will ENABLE the contactor.
*****************************************************************************/
boolean HandlerDriver::HandlerSetIntocontactor(boolean disable)
{
    char inquiry[HANDLERSTRSIZE];
    boolean result = TRUE;
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerSetIntocontactorString(disable),sizeof(inquiry)-1);

    if (strlen(inquiry) > 0)
    {
      HandlerSet(inquiry);
      if (disable)
          fprintf(stdout, "HANDLER CONTACTOR IS DISABLED. YOU MAY LOAD PARTS.\n");
      else
          fprintf(stdout, "HANDLER CONTACTOR IS ENABLED.\n");
      return result;
    } else 
        return TRUE;
}


/*****************************************************************************
* *** HandlerCheckIntocontactor ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerCheckIntocontactor(boolean disable)
{
    char inquiry[HANDLERSTRSIZE];
    char comparestr[HANDLERSTRSIZE];
    char       response[HANDLERSTRSIZE] = ""; 
    boolean result = TRUE;

    memset(comparestr,0x00,sizeof(comparestr));
    strncpy(comparestr, HandlerGetIntocontactorCompareString(disable),sizeof(comparestr)-1);
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetIntocontactorString(),sizeof(inquiry)-1);

    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      if (!strstr(response, comparestr)) { result = FALSE; }
    }
    return result;
}


/*****************************************************************************
* *** HandlerZeroBins ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerZeroBins()
{
    char inquiry[HANDLERSTRSIZE];
    boolean result;
    int sleeptime = 50;
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerClearYieldString(),sizeof(inquiry)-1);
    HandlerSet(inquiry);
    ms_sleep(sleeptime);
    int tested = HandlerGetTotalPartsTested(TRUE);
    if (tested == 0)
    {
       result = TRUE;
       fprintf(stdout,  "Handler Bins Zeroed\n"); 
    }
    else
    {  
       result = FALSE;
       if (tested) { fprintf(stdout,  "HandlerZeroBins did not clear the TEST Bin counters. Count is %d\n", tested); }
    }
    return result;
}


/*****************************************************************************
* *** HandlerResetAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerResetAutoReprobe()
{
    return TRUE;
}


/*****************************************************************************
* *** HandlerCheckAutoReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerCheckAutoReprobe()
{
    char  inquiry[HANDLERSTRSIZE];
    char  readstring[HANDLERSTRSIZE] = "";
    boolean emptyresponseOK = TRUE;
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetAutoReprobeString(),sizeof(inquiry)-1);

    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, readstring, HANDLERSTRSIZE, emptyresponseOK);
      return (atoi(readstring) == 0) ? TRUE : FALSE;
    }
    else
    {
      return TRUE;
    }
}

/*****************************************************************************
* *** HandlerRetractAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerRetractAllDevices(int numloadedsites)
{
    char inquiry[HANDLERSTRSIZE];
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerRetractString(),sizeof(inquiry)-1);

    if (!OnHardware())
    {    fprintf(stdout,  "Retract all Devices will not work in Simulator\n");
        return FALSE;
    }
    if (strlen(inquiry) > 0)
    {
      HandlerSet(inquiry);
      fprintf(stdout,  "Handler to Retract devices for MiniDiags/BoardCheck\n");
    }
    return TRUE;
}


/*****************************************************************************
* *** HandlerInsertAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerInsertAllDevices(int numloadedsites, boolean programloaddone)
{
    boolean HandlerInsertAllDevices_result = TRUE;
    char inquiry[HANDLERSTRSIZE];
    int retrycounter = 0;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerInsertString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerSet(inquiry);
      while (!HandlerHasParts())
      {
        if (retrycounter >= 5) 
        {
          HandlerSet(inquiry);
          fprintf(stdout, "Handler did not respond to insert command after %d seconds. Trying AGAIN!\n", retrycounter);
          retrycounter = 0;
        }
        fprintf(stdout,  "Waiting for a device to be inserted into the contactor.\n");
        sleep(1);
        retrycounter++;
      }
      fprintf(stdout,  "Handler to Insert device for test after MiniDiags/BoardCheck \n");
    }
    return HandlerInsertAllDevices_result;
}


/*****************************************************************************
* *** HandlerGetJamNumber ***
*
*  DESCRIPTION:
*    Queries the handler for the current jam code.
*****************************************************************************/
int HandlerDriver::HandlerGetJamNumber(char* jamvalue)
{
    const int MAXTRIES = 5;
    char  inquiry[HANDLERSTRSIZE];

    boolean validjam = TRUE;
    int maxtries = 0;
    char response[HANDLERSTRSIZE];
    char* jamptr;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetJamNumberString(),sizeof(inquiry)-1);
    if(strlen(inquiry)>0)
    {
       do
       {
         validjam = TRUE;
         maxtries++;
         HandlerQuery(inquiry, response, HANDLERSTRSIZE, TRUE);
         jamptr = strtok(response, ",");
         if (jamptr)
         {
           strcpy(jamvalue, jamptr);
           while (jamptr)
           {
             if (is_critical_jam(jamvalue))
             {
                // Retain first critical jam identified
             }
             else if (is_critical_jam(jamptr))
             {
               strcpy(jamvalue, jamptr);   // Save first critical jam found
             }
             else if (is_core_jam(jamvalue) || is_outp_jam(jamvalue))
             {
               // Retain first door open jam found
             }
             else if (is_core_jam(jamptr) || is_outp_jam(jamptr))
             {
               strcpy(jamvalue, jamptr);   // Save first door open jam found
             }
             jamptr = strtok(NULL, ",");
           }
         }
         else
         {
           strcpy(jamvalue, "");
           validjam = FALSE;
           ms_sleep(100);
         }
       } while (!validjam && (maxtries < MAXTRIES));
    }
    if (validjam)
    {
      if (maxtries > 1) 
      {
        LogError("Valid Jam Number |%s| returned after %d tries", jamvalue, maxtries);
      }
    }
    else
    {
      LogError("Invalid Jam Number |%s| returned after %d tries", jamvalue, maxtries);
    }
    jamptr=strtok(jamvalue, " ");     // Strip any extra information after the Jam number for some handler types
    if (jamptr != NULL)
    {
      strcpy(jamvalue, jamptr);
      return atoi(jamvalue);
    }
    else
    {
      LogError("Unexpected NULL value for jamvalue in HandlerGetJamNumber");
      strcpy(jamvalue, "");
      return 0;
    }
}


/*****************************************************************************
* *** HandlerGetTotalPartsTested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HandlerDriver::HandlerGetTotalPartsTested(boolean expect_no_response)
{
    char    tempreadstring[HANDLERSTRSIZE] = "";
    int     binarray[HANDLERBINSIZE]; 
    int     HandlerGetTotalPartsTested_result=0;
    zstr    command;
    command << HandlerGetYieldString();

    if (command.strlen())
    {
      HandlerQuery(command, tempreadstring, HANDLERSTRSIZE, expect_no_response);
      HandlerGetTotalPartsTested_result = ParseDeltaYieldString (tempreadstring, binarray, GetMaxHandlerBin(), HandlerYieldBinNumFirst());
    }
    return HandlerGetTotalPartsTested_result;
}

/*****************************************************************************
* *** HandlerGetTotalPartsUntested ***
*
*  DESCRIPTION:
*****************************************************************************/
int HandlerDriver::HandlerGetTotalPartsUntested(boolean expect_no_response)
{
    return 0;
}

/*****************************************************************************
* *** HandlerGetTotalPartsSorted ***
*
*  DESCRIPTION:
*****************************************************************************/
int HandlerDriver::HandlerGetTotalPartsSorted(boolean expect_no_response)
{
    char    tempreadstring[HANDLERSTRSIZE] = "";
    int     binarray[HANDLERBINSIZE]; 
    int     HandlerGetTotalPartsSorted_result=0;
    zstr    command;
    command << HandlerGetSortYieldString();

    if (command.strlen())
    {
      HandlerQuery(command, tempreadstring, HANDLERSTRSIZE, expect_no_response);
      HandlerGetTotalPartsSorted_result = ParseDeltaYieldString (tempreadstring, binarray, GetMaxHandlerBin(), HandlerYieldBinNumFirst());
    }
    return HandlerGetTotalPartsSorted_result;
}

/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Special for MT9918, look for "TEMPERATURE MODE" in return string
*****************************************************************************/
boolean HandlerDriver::HandlerCheckTempEnabled()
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
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      if (*response == '0')
      {
         result = FALSE;
      }
      fprintf(stdout,  "HandlerCheckTempEnabled controller enabled returned %s\n", response);
    }
    return result;
}



/*****************************************************************************
* *** HandlerCheckStorageEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerCheckStorageEnabled()
{
    return TRUE;
}



/*****************************************************************************
* *** HandlerCheckEmpty ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerCheckEmpty(boolean endofsegment)
{
    char    replyhandlerstring[HANDLERSTRSIZE] = "";
    char    inquiry[HANDLERSTRSIZE] = "";
    int     replyint;
    boolean HandlerCheckEmpty_result = FALSE;
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetStatusString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, replyhandlerstring, HANDLERSTRSIZE, FALSE);
      replyint = atoi(replyhandlerstring);
     if (((replyint / HandlerEmptyStatusCheckValue()) % 2) == 1)
      {
         HandlerCheckEmpty_result = TRUE;
      }
    }
    else
    {
      return TRUE;
    }
    return HandlerCheckEmpty_result;
}



/*****************************************************************************
* *** HandlerCheckType ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerCheckType()
{
  char    replyhandlerstring[HANDLERSTRSIZE] = "";
  char    inquiry[HANDLERSTRSIZE];
  boolean HandlerCheckType_result = FALSE;
  char    typestr[100];
  memset(typestr,0x00,sizeof(typestr));
  strncpy(typestr, HandlerTypeString(),sizeof(typestr)-1);
  memset(inquiry,0x00,sizeof(inquiry));
  strncpy(inquiry, HandlerGetTypeString(),sizeof(inquiry)-1);
  if (strlen(inquiry) > 0)
  {
    HandlerQuery(inquiry, replyhandlerstring, HANDLERSTRSIZE, FALSE);
    if (strstr(replyhandlerstring, typestr) != NULL)
      HandlerCheckType_result = TRUE;
    else
      cerr << "Handler Type mismatch. Expect " << typestr << " but got " << replyhandlerstring << "\n";
  }
  else
  {
    return TRUE;
  }
  return HandlerCheckType_result;
}



/*****************************************************************************
* *** HandlerCheckDoors ***
*
*  DESCRIPTION: Returns TRUE if all doors closed, FALSE if any door open
*****************************************************************************/
boolean HandlerDriver::HandlerCheckDoors()
{
    char      response[HANDLERSTRSIZE] = "";
    char      inquiry[HANDLERSTRSIZE] = "";
    int replyint;
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetStatusString(),sizeof(inquiry)-1);
    boolean HandlerCheckDoors_result = TRUE;
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      replyint = atoi(response);
      if (((replyint / HandlerDoorsStatusCheckValue()) % 2) == 1)
      {
        HandlerCheckDoors_result = FALSE;
      }
    }
    else
    {
      return TRUE;
    }
    return HandlerCheckDoors_result;
}


/*****************************************************************************
* *** HandlerGetSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
char* HandlerDriver::HandlerGetSiteMap()
{
    static char      response[HANDLERSTRSIZE] = "NO SITEMAP";
    char             inquiry[HANDLERSTRSIZE];
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetSiteMapString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
    }
    return response;
}

/*****************************************************************************
* *** HandlerCheckSiteMap ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerCheckSiteMap(const char* savedmap, int numsites, boolean initstate)
{
    char      response[HANDLERSTRSIZE] = "";
    char      inquiry[HANDLERSTRSIZE] = "";
    boolean HandlerCheckSiteMap_result = TRUE;
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetSiteMapString(),sizeof(inquiry)-1);

    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      if (numsites > 1) 
      {
        if (initstate || (!HandlerCheckSiteMapCapability()))
        {
          if (strcmp(savedmap, response) != 0) { HandlerCheckSiteMap_result = FALSE; }
        }
        else
        {
          fprintf(stdout, "Checking SiteMap before it has been initialized!\n");
          HandlerCheckSiteMap_result = FALSE;
        }
      }  
    }
    else
    {
      return TRUE;
    }
    return HandlerCheckSiteMap_result;
}

/*****************************************************************************
* *** HandlerCheckSiteMapCapability ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerCheckSiteMapCapability()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckSiteMapEarlyExit ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerCheckSiteMapEarlyExit()
{
  return TRUE;
}


/*****************************************************************************
* *** HandlerChucksEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
int HandlerDriver::HandlerChucksEnabled()
{
    int chucks = 0;
    char   response[HANDLERSTRSIZE] = "";
    char   inquiry[HANDLERSTRSIZE] = "";
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetNumSitesString(),sizeof(inquiry)-1);

    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      chucks = atoi(response);
    }
    return chucks;
}

/*****************************************************************************
* *** HandlerBinReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler bins and total tested units
*****************************************************************************/
int HandlerDriver::HandlerBinReadList(int *handlersummary, int totaltested)
{
    const int MAXTRIES = 2;
    int handlertotaltested=0;
    zstr command;
    char response[HANDLERSTRSIZE]="";
    command << HandlerGetYieldString();

    if (command.strlen() > 0)
    {
      for (int ii = 1; ii <=MAXTRIES; ii++)                          // If total handler units not updated, try again
      {
        HandlerQuery(command, response, HANDLERSTRSIZE, (totaltested == 0) ? TRUE : FALSE);
        handlertotaltested = ParseDeltaYieldString(response, handlersummary, GetMaxHandlerBin(), HandlerYieldBinNumFirst());
        if ((handlertotaltested > 0) || (totaltested == 0)) { break; }
        ms_sleep(100);
      }
    }
    return handlertotaltested;
}

/*****************************************************************************
* *** HandlerSortReadList ***
*
*  DESCRIPTION: Reads and returns the list of handler sorted units and total sorted units
*****************************************************************************/
int HandlerDriver::HandlerSortReadList(int *handlersummary, int totaltested)
{
    const int MAXTRIES = 2;
    int handlertotaltested=0;
    zstr command;
    char response[HANDLERSTRSIZE]="";
    command << HandlerGetSortYieldString();

    if (command.strlen() > 0)
    {
      for (int ii = 1; ii <=MAXTRIES; ii++)                          // If total handler units not updated, try again
      {
        HandlerQuery(command, response, HANDLERSTRSIZE, (totaltested == 0) ? TRUE : FALSE);
        handlertotaltested = ParseDeltaYieldString(response, handlersummary, GetMaxHandlerBin(), HandlerYieldBinNumFirst());
        if ((handlertotaltested > 0) || (totaltested == 0)) { break; }
        ms_sleep(100);
      }
    }
    return handlertotaltested;
}

/*****************************************************************************
* *** HandlerBinCompareTester ***
*
*  DESCRIPTION:
*    Compare handler bins with tester bins and fail if counts don't match
*****************************************************************************/
boolean HandlerDriver::HandlerBinCompareTester(int totaltested, int* testerbins, char* failstr)
{
    int     handlersummary[HANDLERBINSIZE];
    boolean fnresult = TRUE;
    int handlertotal;

    strcpy(failstr, "");
    handlertotal = HandlerBinReadList(handlersummary, totaltested);
    for (int ii=1;ii <= GetMaxLegalHardBin(); ii++)                  // Compare only legal test program HardBins
    {   
        if (testerbins[ii] != handlersummary[ii])
        {
          sprintf(failstr, "%s; BIN%d TstrCnt=%d Hdlrcnt= %d", 
                  failstr, ii, testerbins[ii], handlersummary[ii]);
          fnresult = FALSE;
        }
    }
    return fnresult;
}

/*****************************************************************************
* *** HandlerSortCompareTester ***
*
*  DESCRIPTION:
*    Compare handler sorted bins with tester bins and fail if counts don't match
*    within a limit
*****************************************************************************/
boolean HandlerDriver::HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr)
{
    int     handlersummary[HANDLERBINSIZE];
    int     offset = 0;
    boolean fnresult = TRUE;
    int handlertotal;
    int untested;
    int gts, gtr, gtvr;

    strcpy(failstr, "");
    handlertotal = HandlerSortReadList(handlersummary, testersortcount);
    for (int ii=1;ii <= GetMaxHandlerBin(); ii++) 
    {   
        if (ii == GetHandlerRetestBin())
        {
          gtr = GetGTRecategorizedTotalCount(GTRMode) + GetGTBinCounter(103, GTRMode) + GetGTBinCounter(104, GTRMode);
          gts = GetGTBinCounter(104, GTSMode);
          untested = HandlerGetTotalPartsUntested(FALSE);
          offset = -1*(gtr-gts);                             // Sum of RETEST units, then subtract any units identified as RETEST and then lost
        }
        else if (ii == GetHandlerVisionBin())
        {
          gtvr = GetGTRecategorizedTotalCount(GTVRMode);
          offset = -1*gtvr;
        }
        else
        {
          gts = GetGTBinCounter(ii, GTSMode);
          gtvr = GetGTBinCounter(ii, GTVRMode);
          gtr = GetGTBinCounter(ii, GTRMode);
          untested = 0;
          offset = gtr + gts + gtvr;
        }
        if ((handlersummary[ii]+offset > (testerbins[ii])) ||
            (handlersummary[ii]+offset < (testerbins[ii]-matchlimit)))
        {
          sprintf(failstr, "%s; BIN%d TstrCnt=%d Hdlrcnt=%d GTR=%d GTS=%d UNTSTD=%d", 
                  failstr, ii, testerbins[ii], handlersummary[ii], gtr, gts, untested);
          fnresult = FALSE;
        }
    }
    return fnresult;
}

/*****************************************************************************
* *** HandlerReadID ***
*
*  DESCRIPTION:
*    Sets global strings: handler_typeID, handler_typeSWRev.
*****************************************************************************/
void HandlerDriver::HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev)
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
      strcpy(handlerswrev, response);
    
    }
    strcpy(phandler_typeID, handlerid); 
    strcpy(phandler_typeSWRev, verptr);
}




/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HandlerDriver::HandlerGetHandlerStatus(char *handlerstatusstr)
{
  return HANDLER_UNKNOWN_EVENT;
}



/*****************************************************************************
* *** HandlerReadSocketDelay ***
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerDriver::HandlerReadSocketDelay(int socketdelay)
{
    char  inquiry[HANDLERSTRSIZE] = "";
    char  response[HANDLERSTRSIZE] = "";

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetSocketDelayString(),sizeof(inquiry)-1);
    if (strlen(inquiry))
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, TRUE);
      socketdelay = atoi(response);
     if (socketdelay > 0)
     {
         fprintf(stdout,  HANDLER_WARNING_BANNER);
         fprintf(stdout,  "HANDLER SOCKET SETTLING DELAY TIME IS %dms\n", socketdelay);
         fprintf(stdout,  "USING A NON-ZERO VALUE OF SOCKET SETTLING DELAY IS NOT THE MOST EFFICIENT\n");
         fprintf(stdout,  "**********************************************************************\n");
     }
   }
}



/*****************************************************************************
* *** HandlerCheckWaitForInput ***
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerDriver::HandlerCheckWaitForInput()
{

}

/*****************************************************************************
* *** HandlerRedLight ***
*
*  DESCRIPTION:
*    Turn the handler red light on or off.
*    UNIMPLEMENTED.
*****************************************************************************/
void HandlerDriver::HandlerRedLight(boolean onoff)
{
    char  sendstr[HANDLERSTRSIZE] = "";
    memset(sendstr,0x00,sizeof(sendstr));
    strncpy(sendstr, HandlerSetRedLightString(onoff),sizeof(sendstr)-1);
    if (strlen(sendstr))
    {
      HandlerSet(sendstr);
    }
}

/*****************************************************************************
* *** HandlerGetPackageDimension
*
*  DESCRIPTION:
*****************************************************************************/
int HandlerDriver::HandlerGetPackageDimension(int &DIMX, int &DIMY)
{
    char   response[HANDLERSTRSIZE] = ""; 
    char   inquiry[HANDLERSTRSIZE] = ""; 
    static int    dimX=0, dimY=0;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetXDimString(),sizeof(inquiry)-1);
    if (strlen(inquiry))
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      if (PackageDimensionInInches())
      {
        dimX = (int) (atof(response) * 1000 * 0.0254);               // Get the integer part in mils, convert to mm
      }
      else
      {
        dimX = (int) (atof(response));
      }
      memset(inquiry,0x00,sizeof(inquiry));
      strncpy(inquiry, HandlerGetYDimString(),sizeof(inquiry)-1);
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      if (PackageDimensionInInches())
      {
       dimY = (int) (atof(response) * 1000 * 0.0254);               // Get the integer part in mils, convert to mm
      }
      else
      {
        dimY = (int) (atof(response));
      }
      DIMX= dimX; 
      DIMY= dimY;
    }
    return (dimX > dimY ? dimX : dimY);
}

/*****************************************************************************
* *** HandlerGetBinsForSort gets the BINs assigned to each handler SORT category
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerDriver::HandlerGetBinsForSort(char sort, boolean *binarray)
{
}

/*****************************************************************************
* *** HandlerGetAutoRescreenCategories
*
*  DESCRIPTION: HandlerGetautoRescreenCategories reads the list of all handler
*               categories set for AutoRescreen. Returns true if any rescreen
*               categories are found, otherwise returns false. Currently used
*               only for Castle
*****************************************************************************/
boolean HandlerDriver::HandlerGetAutoRescreenCategories(char* retestlist)
{
  return FALSE;
}



/*****************************************************************************
* *** HandlerGetAutoRescreenBins
*
*  DESCRIPTION: HandlerGetAutoRescreenBins builds the list of all bins set
*               for AutoRescreen
*****************************************************************************/
void HandlerDriver::HandlerGetAutoRescreenBins(char* sortstr, boolean* binarray)
{
  char   curr_sort_category;
  while (sortstr)
  {
    if (*sortstr == ',') { sortstr++; }
    curr_sort_category = *sortstr;
    HandlerGetBinsForSort(curr_sort_category, binarray);
    sortstr = strstr(sortstr, ",");
  }
}

/*****************************************************************************
* *** HandlerStartAutoRescreen
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerStartAutoRescreen(boolean *retestbinarray)
{
    return FALSE;
}

/*****************************************************************************
* *** HandlerClearAutoRescreenCategories
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerDriver::HandlerClearAutoRescreenCategories()
{
}

/*****************************************************************************
* *** HandlerRestoreAutoRescreenCategories
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerDriver::HandlerRestoreAutoRescreenCategories()
{
}

/*****************************************************************************
* *** HandlerDownloadJamStatistics ***
*
*  DESCRIPTION:
*    Download Handler Jam statistics to file in TI_apps directory
*****************************************************************************/
void HandlerDriver::HandlerDownloadJamStatistics(const char* jamstatsfile, char* handlerid)
{
}

/*****************************************************************************
* *** HandlerGetEnabledSites
*
*  DESCRIPTION: set the handler enabled sites array.
*****************************************************************************/
void  HandlerDriver::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
{
    numtoa* IntToAscii;
    IntToAscii = new numtoa;
    char   response[HANDLERSTRSIZE] = ""; 
    char   tmphandlerstr1[HANDLERSTRSIZE] = "";
    int    numsitesint,i,disabledsites;
    int    siteenablearray[]={1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768};
    strcpy(response,"1;");
    issitemaprfs = 1;
    handlernumsites = 1;
    numdisabledsites = 0;
    HandlerQuery("CZ sitemapping?", response, HANDLERSTRSIZE, TRUE);
    issitemaprfs=atoi(response);
    HandlerQuery("CZ numtestsites?", response, HANDLERSTRSIZE, TRUE);
    strcpy(enabledsites,response);
    numsitesint=atoi(response);
    handlernumsites=numsitesint;
    HandlerQuery("CZ mask sitedisable?", response, HANDLERSTRSIZE, TRUE);
    disabledsites=atoi(response);
    numdisabledsites=disabledsites;
    memset(tmphandlerstr1,0x00,sizeof(tmphandlerstr1));
      for (i=0;i<=numsitesint-1;i++)
      {                
        if (disabledsites !=0)
        {
          if(disabledsites & (siteenablearray[i])) 
          {  
            fprintf(stdout,"site=%d is disabled\n",i+1);
          }
          else
          {
            strncat(tmphandlerstr1,IntToAscii->itoa(i+1),sizeof(tmphandlerstr1)-1);
          }
        }
        else
        {
          strncat(tmphandlerstr1,IntToAscii->itoa(i+1),sizeof(tmphandlerstr1)-1);
        }
        if (i != numsitesint) strncat(tmphandlerstr1,";",sizeof(tmphandlerstr1)-1);
      } 
    strcpy(response,tmphandlerstr1);
    strcpy(enabledsites,response);
    delete IntToAscii;
}

/*****************************************************************************
* *** HandlerGetNumberOfEnabledSites
*
*  DESCRIPTION: Use HandlerGetEnabledSites and parse out the number of enabled sites
*****************************************************************************/

int HandlerDriver::HandlerGetNumberOfEnabledSites()
{
  int isrfs, hnumsites, numdisabledsites;
  char enabledsites[HANDLERSTRSIZE];
  int sitesenabled = 0;
  char* eachsite;

  HandlerGetEnabledSites(isrfs,hnumsites,enabledsites,numdisabledsites);

  eachsite=strtok(enabledsites,",;");
  while(eachsite != NULL )
  {
    sitesenabled++;
    eachsite=strtok(NULL,",;");
  }
  return sitesenabled;
}

/*****************************************************************************
* *** HandlerCheckSiteMapVerifyMode
*
*  DESCRIPTION: Read handler site mapping value and compare to expected value
*****************************************************************************/

boolean HandlerDriver::HandlerCheckSiteMapVerifyMode()
{
    return sitemapverifymodestatus;
}

/*****************************************************************************
* *** HandlerSetSiteMapVerifyMode
*
*  DESCRIPTION: Initialize handler for site mapping.
*****************************************************************************/
boolean HandlerDriver::HandlerSetSiteMapVerifyMode(int verifycount)
{
    char inquiry[HANDLERSTRSIZE];
    char response[HANDLERSTRSIZE];
    boolean cmdstatus = FALSE;
    HandlerSet("@SVCE");
    sprintf(inquiry, "AE svc %d", verifycount);
    HandlerSet(inquiry);
    strcpy(inquiry,"CZ svc?");
    HandlerQuery(inquiry, response, HANDLERSTRSIZE, TRUE);
    if (atoi(response) == verifycount) 
    { 
      cmdstatus = TRUE;
    }
    else
    {
      LogError("HandlerSetSiteMapVerify failed: SVCNUM = %3d, Response to %s = %s", verifycount, inquiry, response);
    }
    sitemapverifymodestatus = cmdstatus;
    return cmdstatus;
}

/*****************************************************************************
* *** HandlerClearSiteMapVerifyMode()
*
*  DESCRIPTION: Turn off site map mode of handler
*****************************************************************************/
boolean HandlerDriver::HandlerClearSiteMapVerifyMode()
{
    char inquiry[HANDLERSTRSIZE];
    char response[HANDLERSTRSIZE];
    boolean cmdstatus = FALSE;
    HandlerSet("@SVCO");
    strcpy(inquiry,"AE svc 0");
    HandlerSet(inquiry);
    strcpy(inquiry,"CZ svc?");
    HandlerQuery(inquiry, response, HANDLERSTRSIZE, TRUE);
    if (atoi(response) == 0) 
    { 
      cmdstatus = TRUE;
    }
    else
    {
      LogError("HandlerClearSiteMapVerify failed: Expect 0 but Response to %s = %s", inquiry, response);
     }
    return cmdstatus;
}

void HandlerDriver::HandlerSetInitialSiteMapSites(int* sitelist, int maxsitecount)
{
}

void HandlerDriver::HandlerAddOneSiteMapSite(int* sitelist, int currsite, int maxsitecount)
{
}

boolean HandlerDriver::HandlerCheckSiteMapUnitLimit(int serialno, int enabledsites, int svcnum, int testedsites)
{
  if (serialno >= enabledsites * svcnum) { return TRUE; }
  else { return FALSE; }
}

/*****************************************************************************
* *** HandlerAutoZ
*
*  DESCRIPTION: Perform Auto Contactor Learning process
*****************************************************************************/
void HandlerDriver::HandlerAutoZ(char* autozresult)
{
  HandlerQuery("@HANDLERAUTOZ",  autozresult, HANDLERSTRSIZE, TRUE);
}

/*****************************************************************************
* *** HandlerSetGTRMode
*
*  DESCRIPTION: Set GTRMode on/off based on argument value, and verify setting
*****************************************************************************/
boolean HandlerDriver::HandlerSetGTRMode(boolean onoff)
{
  char response[HANDLERSTRSIZE];
  char gtrmodestr[HANDLERSTRSIZE];

  if (onoff) 
  {
    memset(gtrmodestr,0x00,sizeof(gtrmodestr));
    strncpy(gtrmodestr, HandlerSetGTREnableString(),sizeof(gtrmodestr)-1);
  }
  else
  {
    memset(gtrmodestr,0x00,sizeof(gtrmodestr));
    strncpy(gtrmodestr, HandlerSetGTRDisableString(),sizeof(gtrmodestr)-1);
  }
  HandlerSet(gtrmodestr);
  ms_sleep(100);
  HandlerQuery(HandlerGetGTREnableString(), response);
  if (atoi(response) == onoff) 
  {
    return TRUE;
  }
  else
  {
    return FALSE;
  }
}


/*****************************************************************************
* *** HandlerUpdateGT
*
*  DESCRIPTION: Read GTR/S string from handler and update GTR/S array. It will add
*               current handler GTR/S results to the appropriate positions in the
*               array. Then send an EIM HandlerQuery message to update the 
*               TestWare data if needed.
*****************************************************************************/
void HandlerDriver::HandlerUpdateGT(int gtbybin[MAX_SITE_PLUSONE][HANDLERBINSIZE], int gtmode, 
                                    int savegtdata[MAX_GT_LIST_LEN][GT_RECORDS], int &savegtlen)
{
  char   gtbuf[HANDLERSTRSIZE*5] = "";
  char   response[HANDLERSTRSIZE] = ""; 
  char   inquiry[HANDLERSTRSIZE] = ""; 
  int gtdata[MAX_GT_LIST_LEN][GT_RECORDS];
  int gtrecords = 0;
  int newbin;

  HandlerClearGTData(gtdata);
  memset(inquiry,0x00,sizeof(inquiry));

  switch (gtmode)
  {
    case GTRMode : strncpy(inquiry, HandlerGetGTRString(),sizeof(inquiry)-1);
                   newbin = 103;
                   break;
    case GTVRMode: strncpy(inquiry, HandlerGetGTVRString(),sizeof(inquiry)-1);
                   newbin = 104;
                   break;
    case GTSMode : strncpy(inquiry, HandlerGetGTSString(),sizeof(inquiry)-1);
                   newbin = 105;
                   break;
    default : LogError("Attempting HandlerUpdateGT on UNKNOWN GT Mode |%d|", gtmode);
  } 
  if (strlen(inquiry) > 0)
  {
    boolean dptrchg = FALSE;
    do                                                       // Keep reading GT buffer until empty
    {                                                        // and copy the current data into an array
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, TRUE); // which allows us to ignore duplicates
      if ((strlen(gtbuf)+strlen(response)) < (HANDLERSTRSIZE*5))  // Expect no more than 5 GT responses sequentially.
      {                                                           // This is limited by the fact that the handler jams
        sprintf(gtbuf, "%s;%s", gtbuf, response);                 // when the buffer fills up once, anyway, so two 
      }                                                           // should be the maximum possible from the handler
      else
      {
        LogError("gtbuf OVERRUN: gtbuf=/%s/ response=/%s/", gtbuf, response);
      }
    } while (strlen(response) > 0);
    gtrecords = UpdateCurrentGTData(gtdata, gtrecords, gtbuf, savegtdata, savegtlen);
    for (int ii=0; ii<gtrecords; ii++)
    {
      gtbybin[gtdata[ii][GT_SITE]][gtdata[ii][GT_BIN]]++;  // Increment GT counter for site / bin
      if (gtdata[ii][GT_SERNO] > 0)            // For units with serial number, seen by tester
      {
        UpdateTestWareDMessageData(gtdata[ii][GT_SITE], gtdata[ii][GT_SERNO], newbin);
        dptrchg = TRUE;
      }
    }
    savegtlen = HandlerAppendGTData(savegtdata, gtdata, gtrecords, savegtlen);
    if (dptrchg) 
    {
      ResetTestWareDPointer();  
    }
  }
}

void HandlerDriver::HandlerUpdateAllGTCounters(int gtscounters[MAX_SITE_PLUSONE][HANDLERBINSIZE], int gtrcounters[MAX_SITE_PLUSONE][HANDLERBINSIZE], 
                          int gtvrcounters[MAX_SITE_PLUSONE][HANDLERBINSIZE])
{
  int emptygtdata[MAX_GT_LIST_LEN][GT_RECORDS];
  int emptylen = 0;

  HandlerUpdateGT(gtrcounters, GTRMode, SaveGTData, SaveGTLen);   // Get back the list of GTR records with serial numbers and length
  HandlerUpdateGT(gtscounters, GTSMode, SaveGTData, SaveGTLen);   // Any GTS serial numbers that match GTR will be ignored

  HandlerClearGTData(emptygtdata);
  HandlerUpdateGT(gtvrcounters, GTVRMode, emptygtdata, emptylen); // GTVR is not related to GTR/GTS, so use an empty gtdata record for it
}
/*****************************************************************************
* *** HandlerGetIOMediaType
*
*  DESCRIPTION: Reads back the media type for handlers that can run different
*               IO media. Only a few handler types have this capability.
*
*****************************************************************************/
char* HandlerDriver::HandlerGetIOMediaType()
{
  static char* mediatype = "";
  return mediatype;
}

/*****************************************************************************
* *** HandlerSetSpecialSetups
*
*  DESCRIPTION: Any special handler setups that we force in the USP are done
*               here. Handler specific.  
*
*****************************************************************************/
void HandlerDriver::HandlerSetSpecialSetups()
{
}

/*****************************************************************************
* *** HandlerCheckHandlerSetups
*
*  DESCRIPTION: Checks for all handler-specific mode or setup conditions required
*               by the USP. TRUE if all are OK, FALSE if any are wrong. Must 
*               provide screen output of errors so user can fix. 
*
*****************************************************************************/
boolean HandlerDriver::HandlerCheckHandlerSetups()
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
boolean HandlerDriver::HandlerCheckBinMixing(boolean *passfailbinarray)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckMinSWRev
*
*  DESCRIPTION: Chekcks the minimum S/W rev for handlers that need the check. 

*****************************************************************************/
boolean HandlerDriver::HandlerCheckMinSWRev()
{
  char id[HANDLERSTRSIZE];
  char swrev[HANDLERSTRSIZE];
  char* revptr = swrev;
  char* currstr;
  int majorrev = 0;
  int minorrev = 0;
  int minmajor;
  int minminor;
  boolean rtnrslt;

  HandlerReadID(id, swrev);

  for (int ii = 0; ii < strlen(swrev); ii++)
  {
    if (!isdigit(*revptr)) { revptr++; }
  }
  currstr = strtok(revptr, ".");
  if (currstr != NULL)
  {
    majorrev = atoi(currstr);
    currstr = strtok(NULL, ".abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ");
    if (currstr != NULL) { minorrev = atoi(currstr); }
  }
  HandlerGetMinSWRev(minmajor, minminor);

  if      (majorrev > minmajor) { rtnrslt = TRUE; }        // Major rev higher, so OK
  else if (majorrev < minmajor) { rtnrslt = FALSE; }       // Major rev too low
  else if (minorrev >= minminor) { rtnrslt = TRUE; }       // Major rev EQUAL, Minor rev OK
  else rtnrslt = FALSE;                                    // Major rev EQUAL, Minor rev too low

  if (!rtnrslt)
  {
    fprintf(stdout, "\n\n\n HANDLER SOFTWARE REVISION TOO LOW. Expect %d.%d, got %d,%d\n", 
                                                               minmajor, minminor, majorrev, minorrev);
    LogError("\n\n\n HANDLER SOFTWARE REVISION TOO LOW. Expect %d.%d, got %d.%d\n", 
                                                               minmajor, minminor, majorrev, minorrev);
  }


  return rtnrslt;
}

/*****************************************************************************
* *** HandlerCheckSecurityLevel
*
*  DESCRIPTION: Verifies that handler security level is at "Operator" level
*               
*               
*****************************************************************************/
boolean HandlerDriver::HandlerCheckSecurityLevel()
{
    char      response[HANDLERSTRSIZE] = "";
    char      inquiry[HANDLERSTRSIZE] = "";
    int replyint;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetSecurityLevelString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0) 
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      replyint = atoi(response);
      if (replyint != HandlerOperatorSecurityLevelValue())
      {
        return FALSE;
      }
    }
    return TRUE;
}

/*****************************************************************************
* *** HandlerCheckMaxLostUnits
*
*  DESCRIPTION: Verifies that the maximum # lost units is not exceeded
*               
*               
*****************************************************************************/
boolean HandlerDriver::HandlerCheckMaxLostUnits(int startqty)
{
  if (GetGTTotalSummaryCount(GTSMode) > GetMaxHandlerRule32LostUnitsAllowed(startqty))
  {
    return FALSE;
  }
  return TRUE;
}

/*****************************************************************************
* *** HandlerGetSiteOffsets  ***
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerDriver::HandlerGetSiteOffsets(int *SiteXOffset, int * SiteYOffset)
{
    char  inquiry[HANDLERSTRSIZE] = "";
    char  response[HANDLERSTRSIZE] = "";

    
/* Since size of array is unknow, initialize needs to be done by calling procedure
    int index = 0;
    for (index = 0; index <= ev_MaxSite; index++) 
    {
      SiteXOffset[index] = 0;
      SiteYOffset[index] = 0;
    }
*/
    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerGetSiteOffsetString(),sizeof(inquiry)-1);
    HandlerQuery(inquiry, response, HANDLERSTRSIZE, TRUE);
    char *tokptr = strtok(response, ":,;");
    while (tokptr)
    {
         int sitenum;
         sitenum = atoi(tokptr);                              // Convert the integer
         tokptr = strtok(NULL, ":,;");                        // Get second part of first bin data
         if (tokptr)
         {
           SiteXOffset[sitenum] = atoi(tokptr);                            // Convert the integer
           tokptr = strtok(NULL, ":,;");                       // Set ptr to next bin data
           if (tokptr)
           {
             SiteYOffset[sitenum] = atoi(tokptr);                            // Convert the integer
             tokptr = strtok(NULL, ":,;");                       // Set ptr to next bin data
           }
           else
           {
             LogError("Corrupt YOffsetString : %s", response);
           }
         }
         else
         {
           LogError("Corrupt XOffsetString : %s", response);
         }
    } // while
}


/*****************************************************************************
* *** HandlerGetRowsCols  ***
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerDriver::HandlerGetRowsCols(int &Rows, int &Cols)
{
    char  response[HANDLERSTRSIZE] = "";

    
    HandlerQuery(HandlerGetRowsColsString(), response, HANDLERSTRSIZE, TRUE);
    sscanf(response,"%d,%d",&Rows, &Cols); 
}

/*****************************************************************************
* *** HandlerGetStripID   ***
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerDriver::HandlerGetStripID(char * StripID)
{
    char  response[HANDLERSTRSIZE] = "";

    
    HandlerQuery(HandlerGetStripIDString(), response, HANDLERSTRSIZE, TRUE);
    strcpy(StripID,response);
}

/*****************************************************************************
*  HandlerGetXY
* Reads the X and Y position from the srip handlers. The start of Strip and
* End of Strip
*
*
* PARAMETERS
*   Xpos    : Handler site 1 X position
*   Ypos    : Handler site 1 Y position
*   SOStrip : Start of Strip flag
*   EOStrip : End of Strip flag
*******************************************************************************/
void HandlerDriver::HandlerGetXY(char XPos, char YPos, int SOStrip, int EOStrip)
{
    char  response[HANDLERSTRSIZE] = "";

    
    HandlerQuery(HandlerGetXYString(), response, HANDLERSTRSIZE, TRUE);
    sscanf(response,"%d,%d,%c,%c",&SOStrip, &EOStrip, &XPos, &YPos); 
}

/*****************************************************************************
* *** HandlerSetLotName  ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerSetLotName(const char * SMSLot)
{
    char inquiry[HANDLERSTRSIZE] = "";

    sprintf(inquiry,HandlerSetLotNameString()," ",SMSLot);
    HandlerSet(inquiry);
    ms_sleep(100);
    fprintf(stdout,  "HANDLER LOT HAS BEEN SET TO %s\n",SMSLot);
    return TRUE;
}

/*****************************************************************************
* *** HandlerCheckStripOutputReader
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDriver::HandlerCheckStripOutputReader()
{
  return FALSE;
}

void  HandlerDriver::AddStripGTRData(const char *StripID, int site_num, int unit_num, int bin_num)
{
}

void  HandlerDriver::RemoveStripGTRData(const char *StripID)
{
}

void  HandlerDriver::ProcessStripGTRFile(const char *StripID)
{
}

/*****************************************************************************
*  HandlerGetMediaOrientation
*
* PARAMETERS
*******************************************************************************/
void HandlerDriver::HandlerGetMediaOrientation(int rot)
{
    char  response[HANDLERSTRSIZE] = "";

    HandlerQuery(GetMediaOrientationString(), response, HANDLERSTRSIZE, TRUE);
    rot = atoi(response);
}

/*****************************************************************************
*  HandlerCheckForUntestedStrips
*
* PARAMETERS
*******************************************************************************/
void HandlerDriver::HandlerCheckForUntestedStrips()
{
}

/*****************************************************************************
*  HandlerGetOriginLocation
*
* PARAMETERS
*******************************************************************************/
void HandlerDriver::HandlerGetOriginLocation(int orloc)
{
    char  response[HANDLERSTRSIZE] = "";

    HandlerQuery(GetOriginLocString(), response, HANDLERSTRSIZE, TRUE);
    orloc = atoi(response);
}

