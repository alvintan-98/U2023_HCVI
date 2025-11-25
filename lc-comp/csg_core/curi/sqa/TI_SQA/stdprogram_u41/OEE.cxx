

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : OEE.cxx                
        VERSION NO.     : 1.86
        FILE CREATED    : 05/17/12 13:34:56
        PREVIOUS DELTA  : 05/02/12 17:16:12
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.OEE.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  OEE.cxx                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First release of OEE                 ***/
/***  dvo   1.2     01/16/01    Move CheckSegmentsForModifications   ***/
/***                            to SPC.cxx from here                 ***/
/***  dvo   1.3     01/16/01    Get main TestOEE format right        ***/
/***  dvo   1.4     03/14/01    Remove OEE STATUS write to screen    ***/
/***  dvo   1.5     06/05/01    Limit length of writes to OEE file   ***/
/***  dvo   1.6     08/12/01    Initial TestOEE debug, basics work   ***/
/***  dvo   1.7     08/19/01    Eliminate debug output; Make call to ***/
/***                            HandlerTimedOut on handler timeout   ***/
/***  dvo   1.8     08/19/01    Check for EIM OEE events at          ***/
/***                            TESTING_BEGIN                        ***/
/***  dvo   1.9     09/26/01    Fix purify memory bugs               ***/
/***  dvo   1.10    10/31/01    Log TesterProfileDeviceName to OEE   ***/
/***  dvo   1.11    02/05/02    Send buffer size to HandlerQuery     ***/
/***  wbb   1.12    11/28/02    Add check for SPCJams                ***/
/***  dvo   1.13    01/22/03    Add code for tracking HandlerEvents  ***/
/***                            to allow multiple Timeout events     ***/
/***                            during a Timeout                     ***/
/***  dvo   1.14    01/22/03    More fixes for code to track previous***/
/***                            Timeout events. Seems to work now.   ***/
/***  dvo   1.15    02/03/03    Modify GetEIMTesterProfileEvents to  ***/
/***                            be general, only gets the events.    ***/
/***                            Moved handling of SPCTimeout and     ***/
/***                            non-Dummy00 handler events to the    ***/
/***                            call in OperatorSetup. Modified      ***/
/***                            TesterProfileDateTime to get any     ***/
/***                            pending EIM events and write them    ***/
/***                            first to avoid out-of-order events.  ***/
/***  dvo   1.16    02/27/03    Add support for PopUpMenu            ***/
/***  dvo   1.17    03/05/03    Fix Code19 output bug in WriteAll    ***/
/***  dvo   1.18    03/07/03    Remove debug LogError messages       ***/
/***  dvo   1.19    04/16/03    Eliminate leading zeros in profile   ***/
/***  dvo   1.20    08/02/03    Fix comment in POPUP_MENU_END        ***/
/***  dvo   1.21    09/08/03    Temporarily log all OEE strings from ***/
/***                            EIM to debug missing OEE data        ***/
/***  dvo   1.22    09/11/03    Change operatorname to UID name      ***/
/***  dvo   1.23    09/14/03    Add logstopstart to HandlerTimedOut  ***/
/***  dvo   1.24    09/15/03    Remove debug code                    ***/
/***  dvo   1.25    09/23/03    Move GetEIMTesterProfileEvents from  ***/
/***                            TesterProfileDateTime to             ***/
/***                            TesterProfile to avoid out of order  ***/
/***                            time stamps, and because you would   ***/
/***                            only want to do this when logging    ***/
/***                            immediate. Delayed log will mess up. ***/
/***  dvo   1.26   09/25/03     Initialize oeebuf to NULL            ***/
/***  dvo   1.27   09/27/03     Eliminate extra <CR> from code 19    ***/
/***  dvo   1.28   09/28/03     Copy handler string using strcpy to  ***/
/***                            avoid problem in sprintf             ***/
/***  dvo   1.29   10/15/03     Change testerprofile user to UID for ***/
/***                            Engineering and Unknown, OperatorName***/
/***                            otherwise                            ***/
/***  dvo   1.30   12/30/03     Add progload argument to PopUpMenu to***/
/***                            prevent PopUp heartbeat at prog load ***/
/***  dvo   1.31   12/31/03     Use PROGRAM_LOADING enum in PopUpMenu***/
/***  dvo   1.32   01/05/03     Prevent out-of-order handler timeout ***/
/***                            codes                                ***/
/***  dvo   1.33   01/15/04     Add EV_NS to string arguments        ***/
/***  dvo   1.34   01/22/04     Add TesterProfileCR, use for PopUp   ***/
/***                            event logged before PROGRAM_LOAD     ***/
/***  dvo   1.35   01/23/04     Add SimulationMode to BuildFileName  ***/
/***  dvo   1.36   01/24/04     Use TesterProfileCR for PROGRAM_LOAD ***/
/***  dvo   1.37   02/14/04     Save most recent OEE event in        ***/
/***                            TICurrentProfileStatus               ***/
/***  dvo   1.38   02/14/04     Start using Global StdProgRev to log ***/
/***  msh   1.39   02/15/04     Tidy up.                             ***/
/***                            Eliminate the buggy/redundant func   ***/
/***                            ConvertDateTimeStringToDouble.       ***/
/***                            GetNoProgramIdleTime was not closing ***/
/***                            the file.                            ***/
/***                            Fix scope conflict: programloadtime. ***/
/***  dvo   1.40   03/09/04     Add currentuser file                 ***/
/***  dvo   1.41   03/10/04     Change PopUpMenu timeouttime to int  ***/
/***  dvo   1.42   03/15/04     Fix PopUpMenu so HeartBeat will be   ***/
/***                            the selected event after a selection ***/
/***  dvo   1.43   04/08/04     Add Save/GetCurrentOEEEvent          ***/
/***  dvo   1.44   05/21/04     Call SaveCurrentOEEEvent             ***/
/***  dvo   1.45   07/25/04     Clean up fprintf statements          ***/
/***  dvo   1.46   08/20/04     Only do HandlerQuery if HandlerInit  ***/
/***                            is complete                          ***/
/***  dvo   1.47   09/12/04     Write testerprofile data to a shadow ***/
/***                            file for debug purposes              ***/
/***  dvo   1.48   09/19/04     Initialize CurrentOEEEvent to Dummy00***/
/***  dvo   1.49   12/29/04     Log "R" mode to testerprofile when   ***/
/***                            doing RESCREEN_AFTER_LOT_CLOSE       ***/
/***  dvo   1.50    07/31/05    Changes to support the new (Critical ***/
/***                            Jam / Door / ProductionMenu) based   ***/
/***                            TestSPC Jam rule implementation      ***/
/***  dvo   1.51    10/13/05    Eliminate testerprofile shadow file  ***/
/***                            since data loss problem is fixed     ***/
/***  dvo   1.52    11/02/05    Use StdProgRev in handlerprofile     ***/
/***  dvo   1.53    12/04/05    Increase size of OEE buffers (crash) ***/
/***  dvo   1.54    01/02/06    Add TESTAREA to OEE output           ***/
/***  dvo   1.55    06/19/06    Remove unneeded include of iostream.h***/
/***  dvo   1.56    06/19/06    Remove unneeded include of fstream.h ***/
/***  dvo   1.57    10/04/06    Switch testerprofile HandlerName to  ***/
/***                            new, standard, shorter strings       ***/
/***  dvo   1.58    10/05/06    Correct order of time reads in       ***/
/***                            ProgramLoadProfile                   ***/
/***  dvo   1.59    01/12/07    Changes to support PopUpManager      ***/
/***  dvo   1.60    01/14/07    Fix stat function in PopUpManager    ***/
/***  dvo   1.61    01/18/07    Write testerstatus before profile to ***/
/***                            avoid race with popupmanager; correct***/
/***                            popupmanager startup command; chmod  ***/
/***                            /tmp/PUM.xxx files until PUM fix done***/
/***  dvo   1.62    02/01/07    Move addition of Code 19 LoadBoardID ***/
/***                            and TITestArea out of TIHadler to OEE***/
/***  dvo   1.63    02/13/07    Create and use CurrentLoadBoardID    ***/
/***                            global to avoid need to read from    ***/
/***                            test program memory at arbitrary time***/
/***  dvo   1.64   02/22/07     Add POP_UP_MENU_BEGIN to events that ***/
/***                            need StartOfProgram code 71; Change  ***/
/***                            PopUpManager system call; Check      ***/
/***                            popupmanagerenable before launching  ***/
/***  dvo   1.65   02/23/07     Kill PopUpManager before launching to***/
/***                            ensure correct revision; Launch with ***/
/***                            external scripts to avoid ps issue   ***/
/***  dvo   1.66   02/27/07     Remove debug "ls" and "ps" commands  ***/
/***  dvo   1.67   03/01/07     Do not launch PopUpManager in sim    ***/
/***  dvo   1.68   04/27/07     Remove GetEIMTesterProfileEvents     ***/
/***                            recursive call from TESTING_BEGIN to ***/
/***                            avoid writing out-of-order events    ***/
/***  dvo   1.69   05/01/07     Move LaunchPopUpManager to before the***/
/***                            PROGRAM_LOAD event                   ***/
/***  dvo   1.70   04/06/08     Add PKG, Xd, Yd, TEMP, and JAM to    ***/
/***                            testerprofile reports                ***/
/***  dvo   1.71   04/09/08     Correct data type for TEMP in        ***/
/***                            testerprofile output from %s to %d   ***/
/***  dvo   1.72   07/17/08     Change JAM to JAMCODE on Code 52 line***/
/***  dvo   1.73   09/09/08     Passthrough PKG from lotinfo TIPINPKG***/
/***  dvo   1.74   03/10/09     Save TICurrentProfileStatus for EIM  ***/
/***                            events                               ***/
/***  dvo   1.75   03/10/09     MAXLINE in GetEIMTesterProfileEvents ***/
/***                            increased to 50 to avoid crash       ***/
/***  dvo   1.76   03/16/09     Check for TestWare Datachecks before ***/
/***                            any EIM request for OEE data; Add    ***/
/***                            ROLLOVER capability to WriteTIFiles  ***/
/***  dvo   1.77   08/04/10     Prevent ReadAndCheckTestWareDataCheck***/
/***                            if test is in progress               ***/
/***  dvo   1.78   08/05/10     Add TIProbeCard, TIST, SMSD to OEE   ***/
/***  dvo   1.79   09/11/10     Add HandlerTypeExtension to OEE log  ***/
/***                            handler type                         ***/
/***  dvo   1.80   04/01/11     Fix OEE PKG output to use lotinfo val***/
/***  dvo   1.81   05/03/11     NoTouchLots function call to check   ***/
/***                            if event fails NoTouchLots rules     ***/
/***  dvo   1.82   06/21/11     Correct testerprofile output of      ***/
/***                            TIScreenType and TIHandler           ***/
/***  phb   1.83   09/19/11     Fix -Wall compiler issues            ***/
/***  phb   1.84   10/20/11     Coverity fixes                       ***/
/***  dvo   1.85   04/16/12     Add TOS (Tester Operating System) to ***/
/***                            testerprofile output                 ***/
/***  dvo   1.86   05/02/12     Correct TOS crash by using .c_str()  ***/
/***  phb   1.87   06/21/12     Add TIHandlerTempOffset to           ***/
/***                            TITestTempValue in TesterProfileOutpu***/
/***  dvo   1,88   10/27/12     Correct position of USPRev, LotNum,  ***/
/***                            and DeviceType in testerprofile file ***/
/***                                                                 ***/
/***********************************************************************/

/*******************************************************************
*
*     DESCRIPTION:
*      OEE.cxx
*
*     AUTHOR:
*     Michael S. Holman
*
*     HISTORY:    
*     1.00 - Orignal 2000.07.11
*******************************************************************/

/***    include files     ***/
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "TIStdglobal.hxx"
#include "std_globs.hxx"
#include "UserInterfaceUtilities.hxx"

static TIOEEEventType CurrentOEEEvent = DummyEvent00;

extern boolean RetestEnabled;
extern boolean TestInProgress;
extern const char* TIOEEHandlerTypeStrList[];
extern const char* TIScreenTypeList[];
extern struct SiteConfigRecord SiteConfigValues;
extern char HandlerJamCode[];

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void ProgramLoadProfile(const char* outstring)
{
    time_t loadtime = time(0);
    time_t program_loadtime = time(0);
    int event;
    double noprogidletime = GetNoProgramIdleTime(event);
    if (((event >= HANDLER_UNKNOWN_EVENT) && (event <= UNKNOWN_EVENT)) ||
        (event >= CONTACTOR_CLEANING) || (event == POP_UP_MENU_BEGIN))
    {
      TesterProfileCR();
      TesterProfile("Loadtime end of PopUpManager event", POP_UP_MENU_END);
      PUMLaunchTime = LaunchPopUpManager();
      TesterProfile(outstring, PROGRAM_LOAD);
    }
    else if (noprogidletime > BETWEEN_PROGRAMS_TIMEOUT)
    {   
        TesterProfileCR();
        TIOEEEventType popupevent = NO_OPERATOR_EVENT;
        PopUpMenu(noprogidletime/60, popupevent, loadtime, PROGRAM_LOADING);
        PUMLaunchTime = LaunchPopUpManager();
        TesterProfileDateTime(outstring, PROGRAM_LOAD, program_loadtime);
        TesterProfileDateTime("Loadtime PopUpMenu", POP_UP_MENU_BEGIN, program_loadtime);
        TesterProfile("Loadtime PopUpMenu End", POP_UP_MENU_END);
    }
    else 
    { 
      PUMLaunchTime = LaunchPopUpManager();
      TesterProfile(outstring, PROGRAM_LOAD); 
    }
}



////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
double GetNoProgramIdleTime(int &eventval)
{
    char testerstatusfile[MAX_PATH+1];
    char line[DFLT_BUF_SIZE];
    time_t time_now = time(0);
    BuildFileNameString(testerstatusfile, TesterStatusFile);
    ifstream input(testerstatusfile);
    if (!input) { return 0.0L; } // something is wrong with the testerstatus file 
    input.getline(line, DFLT_BUF_SIZE);
    // skip to the date string
    const char* date = line;
    while (isspace(*date)) { date++; }
    // grab the OEE event and convert it while we are here
    char event[10];
    strncpy(event, date, 3);
    event[3]='\0';
    eventval=atoi(event);
    while (isdigit(*date)) { date++; }
    // convert the ASCII string to tm and then to time_t (secs in the epoc)    
    struct tm prevtime;
    strptime(date, " %d %b %y   %H:%M:%S", &prevtime);
    time_t time_then = mktime(&prevtime);
    return (time_now - time_then) > 0 ? static_cast<double>(time_now - time_then) : 0.0L;
}


/*****************************************************************************
* *** SaveCurrentOEEEvent
*  DESCRIPTION:
*    Saves most recently logged OEE event
*
*****************************************************************************/
void SaveCurrentOEEEvent(TIOEEEventType event)
{
   CurrentOEEEvent = event;
}

/*****************************************************************************
* *** GetCurrentOEEEvent
*  DESCRIPTION:
*    Returns most recently logged OEE event
*
*****************************************************************************/
TIOEEEventType GetCurrentOEEEvent()
{
  return CurrentOEEEvent;
}

/*****************************************************************************
* *** GetOEELotChar ***
*  DESCRIPTION:
*    Converts the TILotType ordinal value into the single-char OEE type
*
*****************************************************************************/
char GetOEELotChar()
{
    switch (TILotType)
    {
        case UnknownLot     : return 'U';
        case ProductionLot  : return (RetestEnabled || 
                                     (GetCurrentTIScreenType() == RESCREEN_SPC_FAIL) || 
                                     (GetCurrentTIScreenType() == RESCREEN_AFTER_LOT_CLOSE)) ? 'R' : 'P';
        case QALot          : return 'Q';
        case EngineeringLot : return 'E';
        case DiagnosticLot  : return 'D';
        default             : cerr << "Illegal Lot Type Provided \n";
                              return 'U';
    }
}


/*****************************************************************************
* *** TesterProfile ***
*
*  DESCRIPTION:
*    Outputs a message at certain times during a test program. It is used to
*    profile the tester utlization. Note that GetEIMTesterProfileEvents can
*       only be used here, as we know anything we get will have an earlier 
*       time stamp than the one we build here. GetEIMTesterProfileEvents cannot
*       be put into TesterProfileDateTime, even though that seems logical.
*       Further, GetEIMTesterProfileEvents should not be run in the event of
*       a crash, as the crash may be due to a problem in the EIM, in which
*       case, this will hang or crash, and we won't get the crash code
*****************************************************************************/
void TesterProfile(const char* profilemsg, TIOEEEventType profileval)
{
    if ((profileval != PROGRAM_CRASH_BEGIN) && (profileval != PROGRAM_CRASH_END))
      GetEIMTesterProfileEvents();                // Log any pending EIM events first
    TesterProfileDateTime(profilemsg, profileval, time(0));
}
 


/*****************************************************************************
* *** TesterProfileOutput ***
*
*  DESCRIPTION:
*****************************************************************************/
static void TesterProfileOutput(char *outfile, TIOEEEventType profileval, const char* profilemsg, 
                                const char lottype, const char* datetime, boolean append)
{
    char  oeebuf[TI_FILE_BUF_SIZE];
    char  segnum = 1; // = GetSegmentNumber() For now, SegmentNumber always 1
    char  pinpkg[50];

    const char  *ModuleSWRev = StdProgRev;
    if (profileval == PROGRAM_LOAD)                    // Always start prog with <CR> 
    {       TesterProfileCR();
    }
    if (profileval == TESTING_END) 
    {       
       sprintf(oeebuf, "%5d%22s%s LBID=%-25.25s TESTAREA=%-30.30s PC=%-25.25s", int(profileval), EV_NS(datetime), EV_NS(profilemsg),
                                                                    CurrentLoadBoardID, TITestAreaString, EV_NS(TIProbeCard.c_str())); 
    }
    else
    {
        const char *userstr;
        if ((TILotType == EngineeringLot) || (TILotType == UnknownLot))
        {   userstr = getenv("USER");
        }
        else
        {   userstr = TIOperatorName.c_str();
        }
        char oeehandlertype[50];
        sprintf(oeehandlertype, "%s%s", EnumStr(TIOEEHandlerTypeStrList, TIHandler, 0, last_TIHandlerType), TIHandlerTypeExtension);

        sprintf(oeebuf, "%5d%-22.22s%-10.10s%-20.20s%-15.15s %-9.9s %-9.9s  %-30.30s%2c%12.12s%5.5s %-20.20s %-20.20s SEGN=%-4.4d LOGP=%-4.4d TESTAREA=%-30.30s TEMP=%-5d TIST=%-25.25s SMSD=%-25.25s TOS=%-12.12s",
        int(profileval), EV_NS(datetime), EV_NS(userstr), EV_NS(deviceprogram), 
        oeehandlertype, 
        EV_NS(TIHandlerID), EV_NS(TIHandlerSWRev), EV_NS(profilemsg), lottype, EV_NS(programloadtimestr),
        EV_NS(ModuleSWRev), EV_NS(TISMS370Lot.c_str()), EV_NS(TesterProfileDeviceName), 
        segnum, TIWorkCenter, TITestAreaString, (TITestTempValue+TIHandlerTempOffset), 
        EnumStr(TIScreenTypeList, GetCurrentTIScreenType(), 0, last_TIScreenType), 
        EV_NS(TesterProfileDeviceName), EV_NS(TITesterSWRev.c_str()));
        if (TIDIMX > 0)
        {
          sprintf(oeebuf, "%s Xd=%d", oeebuf, TIDIMX);
        }
        if (TIDIMY > 0)
        {
          sprintf(oeebuf, "%s Yd=%d", oeebuf, TIDIMY);
        }
        memset(pinpkg,0x00,sizeof(pinpkg));
        strncpy(pinpkg, GetOperatorVariableValue("TIPINPKG"),sizeof(pinpkg)-1);
        if (strlen(pinpkg) > 0)
        {
          sprintf(oeebuf, "%s PKG=%-10.10s", oeebuf, pinpkg);
        }
        if (profileval == HANDLER_JAM_EVENT)
        {
          sprintf(oeebuf, "%s JAMCODE=%-10.10s", oeebuf, HandlerJamCode);
        }
    }
    WriteTIFile(outfile, (append ? "a" : "w"), oeebuf, NOROLLOVER);
} 


/*****************************************************************************
* *** WriteAllProfileFiles ***
*
*  DESCRIPTION:
*****************************************************************************/
static void WriteAllProfileFiles(TIOEEEventType pval, const char* pmsg, const char lottype, const char* datetime)
{
    char  profilefile[MAX_PATH+1];
    char  currentuserline[80];
    char  userval[10];

    TICurrentProfileStatus = pval;
    SaveCurrentOEEEvent(pval);

    BuildFileNameString(profilefile, TesterStatusFile);
    TesterProfileOutput(profilefile, pval, pmsg, lottype, datetime, FALSE);

    BuildFileNameString(profilefile, TesterProfileFile);
    TesterProfileOutput(profilefile, pval, pmsg, lottype, datetime, TRUE);

    BuildFileNameString(profilefile, CurrentUserFile);
    strncpy(userval,getenv("USER"),sizeof(userval)-1);
    sprintf(currentuserline, "%5d%-22.22s%-10.10s", pval, datetime, userval);
    WriteTIFile(profilefile, "w", currentuserline, NOROLLOVER);

}


/*****************************************************************************
* *** TesterProfileCR ***
*
*  DESCRIPTION: 
*       Used to send one Carriage Return character to testerprofile file 
*       to be used at new program loads after a crash
*****************************************************************************/
void TesterProfileCR()
{
    char  profilefile[MAX_PATH];

    BuildFileNameString(profilefile, TesterProfileFile);
    WriteTIFile(profilefile, "a", "\n", NOROLLOVER);
}

/*****************************************************************************
* *** TesterProfileDateTime ***
*
*  DESCRIPTION:
*****************************************************************************/
void TesterProfileDateTime(const char* profilemsg, TIOEEEventType profileval, time_t timeval)
{
    char DateTime[DATETIME_BUF_SIZE];
    BuildDateTimeString(timeval, DateTime);
    WriteAllProfileFiles(profileval, profilemsg, GetOEELotChar(), DateTime);
    NoTouchSPCRules->CheckOEEEventRule(profileval);
}


/*****************************************************************************
* *** GetEIMTesterProfileEvents
*
*  DESCRIPTION:
*    Outputs a summary of interesting handler statistics whenever testing has
*    stopped for any reason.
*****************************************************************************/

boolean GetEIMTesterProfileEvents()
{
  const int MAXLINE = 50;
  const int MAXMSGLEN = 512;
  const int OEEBUFSIZE = 12*MAXMSGLEN;
  char *line[MAXLINE];
  char message[MAXMSGLEN]="\0";
  char outbuf[OEEBUFSIZE]="\0";
  char DateTime[DATETIME_BUF_SIZE]="\0";
  char *nexttok;
  TIOEEEventType profileval = DummyEvent00;
  boolean profilertn = FALSE;
  if (TesterObjects.HandlerInitializationComplete) {
    if (TestInProgress)                                 // Cannot combine these ifs because ReadAndCheckTestWareDataCheck()
    {                                                   // CANNOT BE RUN if the test is in progress
      HandlerQuery("@OEE", outbuf, OEEBUFSIZE);
    }
    else if (ReadAndCheckTestWareDataCheck() == 0)      // Run this check ONLY is TestInProgress is FALSE
    {
      HandlerQuery("@OEE", outbuf, OEEBUFSIZE);
    }
  }
  int  lastline=0;

  int i;
  if (strchr(outbuf, '\n')) 
    {
      i = 0;
      line[i] = strtok(outbuf, "\n");
      while ((line[i] != NULL) && (i < MAXLINE))
        {  
           i++;
           line[i] = strtok(NULL, "\n");
           if (line[i] != NULL)                     // Keep track of last non-NULL line in buffer
             lastline = i;
        }

      i = 0;
      while (line[i] != NULL) 
      {
        nexttok = strtok(line[i], "/");
        if (nexttok != NULL) 
          strncpy(DateTime, nexttok, sizeof(DateTime)-1);
        else
          cerr << "BAD FORMAT OEE FROM EIM : " << line[i] << "\n";
        if ((nexttok = strtok(NULL, "/")) != NULL) 
        {
          profileval = (TIOEEEventType) atoi(nexttok);
          profilertn = TRUE;
        }
        else
          cerr << "BAD FORMAT OEE FROM EIM : " << line[i] << "\n";

        if ((nexttok = strtok(NULL, "\0")) != NULL) 
          strncpy(message, nexttok, sizeof(message)-1);
        else
          cerr << "BAD FORMAT OEE FROM EIM : " << line[i] << "\n";

        WriteAllProfileFiles(profileval, message, GetOEELotChar(), DateTime);
        if (profileval == HANDLER_TIMEOUT)
          {
            if (i == lastline)
            {
              HandlerTimedOut(FALSE);
            }
          }
        else if (profileval == TESTING_BEGIN)
          {
            PreviousHandlerTimeoutEvent = DummyEvent00;
          }
        else if (profileval == HANDLER_RESTART)
          {
            PreviousHandlerTimeoutEvent = DummyEvent00;
          }
        i++;
      }
    }
  return profilertn;
}

/*****************************************************************************
* *** LaunchPopUpManager ***
*
*  DESCRIPTION:
*    Starts up PopUpManager and returns the time (time_t format) it was launched
*
*****************************************************************************/

time_t LaunchPopUpManager()
{
#ifdef LINUX
const char* PopUpManager= "/u/TI_apps/enVision/stdprogram/LaunchPUMLinux";
const char* KillPopUpManager= "/u/TI_apps/enVision/stdprogram/popupmanager_linux -kill";
#else
const char* PopUpManager= "/u/TI_apps/enVision/stdprogram/LaunchPUMSolaris";
const char* KillPopUpManager= "/u/TI_apps/enVision/stdprogram/popupmanager_solaris -kill";
#endif

  if (OnHardware())
  {
    system(KillPopUpManager);

    struct stat statbuf;
    struct stat *bufptr;
    bufptr=&statbuf;
    const char* pidfile= "/tmp/PUM.pid";
    for (int ii=0; ii<=1000; ii++)
    {
      if (stat(pidfile, bufptr) == 0)           // While file exists, wait for PUM to delete it and die
      {
        ms_sleep(50);
      }
      else
      {
        break;
      }
    }
    if (stat(pidfile, bufptr) == 0)            // If PUM does not remove it, USP must remove it
    {
      remove(pidfile);
    }

    time_t pumstart = time(0);
    if (SiteConfigValues.popupmanagerenable) 
    {
      system(PopUpManager);
    }
    return pumstart;
  }
  else
  {
    return 0;
  }
}

/*****************************************************************************
* *** CheckPopUpManager ***
*
*  DESCRIPTION:
*    Checks popupmanger processID file to see if it was started correctly
*
*****************************************************************************/

boolean CheckPopUpManager(time_t starttime)
{
  const char* pumbase= "/tmp/PUM";
  const char* pumpid= ".pid";
  const char* pumlog= ".log";
  struct stat statbuf;
  struct stat *bufptr;
  bufptr=&statbuf;
  char pumfile[256];
  char pumcmd[256];


  // Temporary until PopUpManager manages these permissions itself
  sprintf(pumcmd, "chmod 666 %s%s", pumbase, pumpid);
  system(pumcmd);
  sprintf(pumcmd, "chmod 666 %s%s", pumbase, pumlog);
  system(pumcmd);

  sprintf(pumfile, "%s%s", pumbase, pumpid);
  stat(pumfile, bufptr);
  if (statbuf.st_mtime > starttime) { return TRUE; }
  else { return FALSE; }
}

/*****************************************************************************
* *** xxxx ***
*
*  DESCRIPTION:
*    Outputs a summary of interesting handler statistics whenever testing has
*    stopped for any reason.
*****************************************************************************/
void HandlerProfile()
{
/*
    text profilefile;
    string profilefilestring;
    char lottype;
    integer loop=0;
    integer sockettestdelay=0;
    set_of_enum(TIHandlerType) socketdelayhandlers;


    if ((TesterProfileIndexTime.units != 0) || (TesterProfileCommTime.units != 0)) 
    {
        lottype = LotType();

        BuildFileNameString(profilefilestring, HandlerProfileFile, SimulationMode);
        if (Access(profilefilestring, 'a')) 
        {
            append(profilefile, profilefilestring);
            profilefile << format(currentdate(),11) << format(currenttime(),11)
                        << format(TIOperatorName,9) << format(deviceprogram,13)
                        << format(handlertypestring,15) << ' '
                        << format(TIHandlerID,8) << ' ' << format(TIHandlerSWRev,8)
                        << ' ' << format(CTIDeviceTypeStrings[TIDeviceType],20);
            if (HandlerHasFunction(HNDLR_SOCKET_DELAY)) 
            {    HandlerReadSocketDelay(sockettestdelay);
                profilefile << " TestDly= " << format(sockettestdelay,4);
            }
            profilefile <<  StdProgRev << format(lottype,2) << endl;
            profilefile <<  " 0ms100m200m300m400m500m600m700m800m900m1.0s1.1s1.2s1.3s1.4s1.5s";
            profilefile << "1.6s1.7s1.8s1.9s  2s  3s  4s  5s  6s  7s  8s  9s 10s 20s>30s\n";
            for (loop= 0; loop <= 30; loop++)
                profilefile << format(HandlerIndexProfile[loop],4);
            profilefile << endl;

            profilefile << " 0ms 10m 20m 30m 40m 50m 60m 70m 80m 90m100m200m300m400m500m600m";
            profilefile << "700m800m900m  1s  2s  3s  4s  5s  6s  7s  8s  9s 10s 11s>12s\n";
            for (loop= 0; loop <= 30; loop++)
                profilefile << format(HandlerCommProfile[loop],4);
            profilefile << endl;

            flush(profilefile);
            close(profilefile);
        }
        for (loop= 0; loop <= 30; loop++)
        {
            HandlerIndexProfile[loop]= 0;
            HandlerCommProfile[loop]= 0;
        }
    }
*/
}

