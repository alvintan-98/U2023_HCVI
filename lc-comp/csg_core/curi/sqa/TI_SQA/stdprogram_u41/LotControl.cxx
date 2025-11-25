
/***********************************************************************
                        SCCS    INFO                                 

        MODULE          : LotControl.cxx
        VERSION NO.     : 1.101
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 10/17/12 10:11:52
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.LotControl.cxx
        copyright          Texas Instruments, Inc.
 
***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  LotControl.cxx                   ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/09/04    Move all LotControl related code into***/
/***                            LotControl.cxx                       ***/
/***  dvo   1.2     04/09/04    Get the basics of LotControl set up. ***/
/***                            Add ProcessLotInfo, get the Lot      ***/
/***                            Control Event and LotInfoVer for     ***/
/***                            flow control.                        ***/
/***  dvo   1.3     04/09/04    Build the LOTINFO P message and send ***/
/***                            to TIHandler EIM                     ***/
/***  dvo   1.4     04/09/04    Add critical error checking whenever ***/
/***                            a new Version 2.0 or higher lotinfo  ***/
/***                            file is found.                       ***/
/***  dvo   1.5     04/09/04    SendLotInfoPMessage uses new function***/
/***                            HandlerSendTestWarePMessage          ***/
/***  dvo   1.6     04/09/04    Change logic in CheckForLotInfo so it***/
/***                            returns true whenever a lotinfo found***/
/***  dvo   1.7     04/11/04    Fix compiler compatibility error     ***/
/***  dvo   1.8     04/20/04    Add code for DoLotRescreenEvent and  ***/
/***                            DoLotOpenEvent; First debug of LC3.0 ***/
/***  dvo   1.9     04/25/04    HandlerSendTestWarePMessage can now  ***/
/***                            send TAG for the list; Create new    ***/
/***                            GetRescreenValues function; Add error***/
/***                            and fail for attempt to rescreen good***/
/***                            bin; Send RESCREEN_BINS to Spec for  ***/
/***                            S message                            ***/
/***  wbb   1.10    04/26/04    Add remainder of control types       ***/
/***  wbb   1.11    05/02/04    Change TWLotControlScreenTypeList to ***/
/***                            TIScreenTypeList.  Fix string limit  ***/
/***                            for EIM comm.                        ***/
/***  dvo   1.12    05/05/04    Use SetEnvisionParam instead of      ***/
/***                            setExpression                        ***/
/***  dvo   1.13    05/06/04    Add LOT_CLOSE messages               ***/
/***  dvo   1.14    05/08/04    Additional lotinfo file error checks ***/
/***  dvo   1.15    05/09/04    Major reconstruction for TW 3.0      ***/
/***  dvo   1.16    05/09/04    Add error checks for no TWBIN/ADJUST ***/
/***  dvo   1.17    05/09/04    Add TIDeviceType/TITestTemp checks to***/
/***                            ValidateLotInfo                      ***/
/***  dvo   1.18    05/09/04    Case insensitive handling of Lot     ***/
/***                            Control event                        ***/
/***  dvo   1.19    05/11/04    Add ClearGlobalSpecs; Update for full***/
/***                            variable name in SetEnvisionParam;   ***/
/***                            Do case-insensitive recognition of   ***/
/***                            LotControlEvent and TIScreenType     ***/
/***  dvo   1.20    05/11/04    Add variable names for more instances***/
/***                            of SetEnvisionParams                 ***/
/***  dvo   1.21    05/11/04    Add rules for:                       ***/
/***                              1. No RESCREEN if Lot is not open  ***/
/***                              2. No RESCREEN w/o TWBIN or ADJUST ***/
/***                              3. REJECT_CONFIRMATION only in ENG ***/
/***  dvo   1.22    05/13/04    Remove char* cast in strcpyupper;    ***/
/***                            Take ClearOperatorVariables out of   ***/
/***                            LotControlError and put it in the    ***/
/***                            calling routines to avoid clearing   ***/
/***                            before all lotinfo checks complete   ***/
/***  dvo   1.23   05/14/04     Add keystr arg to SendLotInfoPMessage***/
/***                            so we can send LIFERR or LOTINFO;    ***/
/***                            Remove send of all ABORT, CLOSE, and ***/
/***                            PROGRAMEXIT lotinfo messages; Remove ***/
/***                            requirement for TILot, TIScreenType  ***/
/***                            in ABORT, CLOSE, and EXIT messages   ***/
/***  dvo   1.24   05/14/04     Disallow TIUTT in RESCREEN lotinfo   ***/
/***                            and update TIUTT from TWBIN data     ***/
/***  dvo   1.25   05/14/04     Remove debug printf in ReadLotInfo   ***/
/***  dvo   1.26   05/16/04     Changes in A/T lot control from tests***/
/***  dvo   1.27   05/16/04     Add TWFORCESPCFAIL and TWBURNINTYPE  ***/
/***  dvo   1.28   05/21/04     All exits through DeleteAndExit      ***/
/***  wbb   1.29   05/24/04     Fix RetestUTT for more than 1 ReScr. ***/
/***  wbb   1.30   05/25/04     Fix RetestUTT for first Rescreen     ***/
/***  dvo   1.31   06/08/04     Change LOTABORT to ABORT             ***/
/***  dvo   1.32   06/10/04     Move RetestCheckRoutine to run before***/
/***                            changing TIUTT; Do TestWareNewSegment***/
/***                            outside of RetestCheckRoutine; Do not***/
/***                            allow RESCREEN until handler is empty***/
/***  dvo   1.33   06/10/04     Add TWLOTDEF to ClearGlobalSpecs list***/
/***  dvo   1.34   06/11/04     Add TWLOTDEF to variables set during ***/
/***                            DoLotRescreenEvent                   ***/
/***  dvo   1.35   06/30/04     No query for ProgramExit             ***/
/***  dvo   1.36   10/24/04     Send LotInfoPMessage for LC version  ***/
/***                            1.0 lotinfo files; Change TWPROG to  ***/
/***                            TWPROGNAME                           ***/
/***  dvo   1.37   10/31/04     Check for all required and any needed***/
/***                            optional lot setup variables in rev 2***/
/***                            lotinfo files                        ***/
/***  dvo   1.38   11/01/04     Change TIUTT and CurrPassUTT setting ***/
/***                            to SetEnvisionParam to fix Retest UTT***/
/***  dvo   1.39   12/29/04     Add GetCurrentTIScreenType           ***/
/***  dvo   1.40   01/02/05     Add P message for ABORT:TERMINATE    ***/
/***  dvo   1.41   01/18/05     Add SetCurrentTIScreenType           ***/
/***  dvo   1.42   01/31/05     Check for TILotTestActive as well as ***/
/***                            same lot number when validating lot  ***/
/***                            for RESCREEN_SPC_FAIL                ***/
/***  dvo   1.43   03/11/05     Add "SLI" option to StartPolling for ***/
/***                            start after new LotInfo file         ***/
/***  dvo   1.44   03/19/05     Add @ to SLI option in StartPolling  ***/
/***  dvo   1.45   01/17/06     Modify GetTWLotInfoVersion to save   ***/
/***                            state after first non-Version-1.0    ***/
/***                            lotinfo is found                     ***/
/***  dvo   1.46   01/27/06     Clear SPCFLG in ClearGlobalSpecs     ***/
/***  dvo   1.47   02/16/06     Add LotInfo type and LCE type to     ***/
/***                            testerprofile comment section        ***/
/***  dvo   1.48   02/20/06     Take IsTIHandler guard off NewSegment***/
/***  dvo   1.49   03/30/06     Fix PARTIALLOT logic for ProgramExit ***/
/***  dvo   1.50   04/28/06     Add DoAutoRescreen                   ***/
/***  dvo   1.51   04/28/06     Send binstring P msg for AutoRescreen***/
/***  dvo   1.52   04/29/06     Debug of Edge AutoRescreen           ***/
/***  dvo   1.53   05/05/06     Prevent DoAutoRescreen from modifying***/
/***                            data unless HandlerStartAutoRescreen ***/
/***                            is TRUE                              ***/
/***  dvo   1.54   05/30/06     Update for Linux                     ***/
/***  dvo   1.55   10/23/06     Add support for new TIScreenTypes    ***/
/***                            RESCREEN_ALL and FORCE_LC            ***/
/***  dvo   1.56   10/25/06     Add string to StopPollingForStdProg  ***/
/***  dvo   1.57   10/30/06     StopPollingForStdprogram during      ***/
/***                            AutoRescreen EndSegment processing   ***/
/***  dvo   1.58   11/8/06      Remove incorrect string argument from***/
/***                            StartPollingForStdprogram            ***/
/***  dvo   1.59   12/07/06     Allow AutoRescreen to start at empty ***/
/***                            handler and units tested within 2%   ***/
/***                            AND 5 units of UTT                   ***/
/***  dvo   1.60   01/18/07     Correct construction of binstring    ***/
/***                            for RESCREEN_BINS in DoAutoRescreen  ***/
/***  dvo   1.61   03/22/07     Copy lotinfo to lotinfo.bak          ***/
/***  dvo   1.62   04/13/07     Modify DoAutoRescreen start rules to ***/
/***                            verify that some units were tested   ***/
/***                            in the original segment before doing ***/
/***                            AutoRescreen                         ***/
/***  dvo   1.63   04/14/07     Force handler polling timeouts to    ***/
/***                            start after AutoRescreen process with***/
/***                            StartPollingForStdprogram("@SLI")    ***/
/***  dvo   1.64   04/15/07     Check that there are at least some   ***/
/***                            reject units before AutoRescreen     ***/
/***  dvo   1.65   05/02/07     Add adjust quantity (A:0;) to Auto   ***/
/***                            Rescreen BIN string message          ***/
/***  dvo   1.66   05/12/07     Update CheckForLotInfo to distinguish***/
/***                            rev 1 and rev 2 lotinfo in return val***/
/***  dvo   1.67   05/12/07     Add CheckLegalLotInfo                ***/
/***  dvo   1.68   05/12/07     Ignore Site_Config lotinfo rules for ***/
/***                            TILotType = EngineeringLot           ***/
/***  dvo   1.69   05/12/07     Fix logic in totaltested vs GOOD unit***/
/***                            count check (< instead of >); Do not ***/
/***                            do AutoRescreen for RALC segments;   ***/
/***                            Add prompt when AutoRescreen units   ***/
/***                            are exhausted (ie, HANDLER_EMPTY) but***/
/***                            too few units have been rescreened   ***/
/***                            so operator can load any other units ***/
/***  dvo   1.70   05/13/07     Add CheckForTILotType to read        ***/
/***                            TILotType from lotinfo at load time  ***/
/***                            if available                         ***/
/***  dvo   1.71   05/26/07     Do not call GetOperatorVariableValue ***/
/***                            unless it is confirmed to be set with***/
/***                            IsSet                                ***/
/***  dvo   1.72   05/31/07     Change RetestCheckRoutine to use     ***/
/***                            RescreenStartMethod for logic control***/
/***  dvo   1.73   06/03/07     Add ENTITY_GROUP                     ***/
/***  dvo   1.74   06/30/07     Correct bug that prevented correct   ***/
/***                            mode from lotinfo file for PGMLOAD   ***/
/***  dvo   1.75   09/03/07     Prompt for missing autorescreen units***/
/***                            regardless of quantity (change from  ***/
/***                            ignoring up to 5 missing units)      ***/
/***  dvo   1.76   09/10/07     Move Illegal LotControl warnings to  ***/
/***                            after Eng return in CheckLegalLotInfo***/
/***  dvo   1.77   09/28/07     Set CurrentTIScreenType to UNKNOWN   ***/
/***                            at LOTCLOSE, ABORT, and PROGRAMEXIT  ***/
/***  dvo   1.78   01/03/07     Update LotOpen for RSF and RALC for  ***/
/***                            TW4.0 change allowing test without   ***/
/***                            TWBINS or TWADJUST sent in lotinfo   ***/
/***  dvo   1.79   11/09/07     Add TestSPC Datalogs to TestWare     ***/
/***  dvo   1.80   11/09/07     Fix bug in setExpression for RETEST  ***/
/***                            GOOD count                           ***/
/***  dvo   1.81   05/02/08     Add Rescreen AutoAdjust              ***/
/***  dvo   1.82   05/05/08     Add endofsegment argument to function***/
/***                            HandlerCheckEmpty                    ***/
/***  dvo   1.83   09/23/08     Set AutoRescreen RETEST_AUTOADJUST   ***/
/***                            and fix Castle AutoRescreen crash    ***/
/***  dvo   1.84   09/26/08     Convert AutoAdjustQuantity to string ***/
/***                            for enVision RETEST_AUTOADJUST       ***/
/***  dvo   1.85   11/03/08     Set ScreenType to UNKNOWN before     ***/
/***                            EndOfLot activities                  ***/
/***  dvo   1.86   11/17/08     Add SetCurrentTIScreenType to        ***/
/***                            UNKNOWNSCREEN in ValidateLotInfo for ***/
/***                            case where no TIScreenType in lotinfo***/
/***  dvo   1.87   04/24/09     Set TIScreenType to RETEST_REJECTS in***/
/***                            DoAutoRescreen                       ***/
/***  dvo   1.88   09/20/09     Clear HandlerAutoRescreen categories ***/
/***                            when starting any manual rescreen    ***/
/***                            (affects Castle only)                ***/
/***  dvo   1.89   10/04/09     Clear HandlerAutoRescreen categories ***/
/***                            for RESCREEN_AFTER_LOT_CLOSE         ***/
/***  dvo   1.90   10/11/09     Reposition HandlerClearAutoRescreen  ***/
/***                            to ensure it is after Restore        ***/
/***  dvo   1.91   10/13/09     Move HandlerClearAutoRescreen to     ***/
/***                            HandlerLotStart function             ***/
/***  dvo   1.92   02/28/10     Changes to support new HandlerDriver ***/
/***                            classes                              ***/
/***  dvo   1.93   03/22/10     Change SPCRules into records with    ***/
/***                            more information                     ***/
/***  dvo   1.94   04/06/10     Implement several new TestSPC Rules, ***/
/***                            including Gravity Handler rules      ***/
/***  dvo   1.95   07/28/10     Add hooks to skip R10 counts         ***/
/***  phb   1.96   10/05/11     Fixed -Wall warnings change ADJUST to***/
/***                            TWADJUST and CheckSPCRuleImplemented ***/
/***                            added to DoLotRescreenEvent          ***/
/***  phb   1.97   10/13/11     Coverity Fixes                       ***/
/***  phb   1.98   06/20/12     Added InitHandlerTempOffsets,        ***/
/***                            VerifyHandlerOffset and              ***/
/***                            CheckForTempOffsets                  ***/
/***  dvo   1.99   07/06/12     Use PositionInListCaseInsensitive in ***/
/***                            CheckForTempOffsets                  ***/
/***  phb   1.100  07/15/12     Added Check for TWLOTCONTROLEVENT=   ***/
/***                            LOTOPEN before loading temperature   ***/
/***                            offset values in CheckForLotInfo.    ***/
/***                            Added temperature offset calls in    ***/
/***                            DoLotOpenEvent.FIRST_PASS.           ***/
/***  dvo   1.101  10/17/12     Add TIOperatorName and TIPinPkg to   ***/
/***                            Rev 2.0 LotInfo required list        ***/
/***                                                                 ***/
/***********************************************************************/

#include <sys/types.h>
#include <sys/stat.h> // for chmod

#include <EVXASupport.hxx>
#include <TIStdglobal.hxx>
#include <UserInterfaceUtilities.hxx>
#include <ReadEnums.hxx>
#include <stringfuncs.hxx>
#include <numtoa.hxx>

/*****************************************************************************/
// LotControl Variables. Generally should not have to be imported to routines in other
// files. Use procedures in LotControl.cxx to deal with them. 
/*****************************************************************************/
static TIScreenType   CurrentTIScreenType = UNKNOWNSCREEN;
TWLotControlEventType TWLotControlEvent;
char                  TWLotInfoVersionBuf[20] = "1.0";
char*                 TWLotInfoVersion = TWLotInfoVersionBuf;
extern const char*    TWLotControlEventTypeList[];
extern const char*    TIScreenTypeList[];
extern const char*    TIHandlerTypeStrList[];
extern int  exitServerLoop;
extern boolean RetestEnabled;
extern int LotSummaryHardBins[];
extern struct SiteConfigRecord SiteConfigValues;
extern int AutoAdjustQuantity;

/*****************************************************************************/
// GetCurrentTIScreenType
//   Returns the current TIScreenType value from the most recent read of lotinfo
/*****************************************************************************/
TIScreenType GetCurrentTIScreenType()
{
  return CurrentTIScreenType;
}

/*****************************************************************************/
// SetCurrentTIScreenType
//   Sets the current TIScreenType value from the most recent read of lotinfo
/*****************************************************************************/
void SetCurrentTIScreenType(TIScreenType screentype)
{
  CurrentTIScreenType = screentype;
}

/*****************************************************************************/
// HandleSpecialStringValues:
//   Returns the appropriate string for special cases that have a different name in the
//   lotinfo file than they have in the parameter storage. If the input string is not a
//   special case then it is returned unmodified.
//   Note: A NULL pointer is simply returned!
/*****************************************************************************/
const char* HandleSpecialStringValues(const char *strval)
{
    if (!strval) { return strval; }
    //  tag string special cases where tag must change
    if (strcasecmp(strval, "TIHandler") == 0)   { return "TIHandlerType"; }
    if (strcasecmp(strval, "TILotType") == 0)   { return "TILot"; }
    //  value string special cases where value must change
    if (strcasecmp(strval, "COBRAHEAD") == 0)   { return "COBRA"; }
    return strval;
}


/*****************************************************************************/
// DeleteLotInfoFile:
//   Deletes the file. Tries to change the permission if necessary.
//   If the interactive flag is true then it will print messages for the user and
//   prompt as needed to try to resolve problems deleting the file. Allows the
//   user to quit.
//   Returns true if the file was deleted or false otherwise.
/*****************************************************************************/
boolean DeleteLotInfoFile(const char* file_name, boolean interactive)
{
    boolean try_chmod = TRUE;
    char bakfile[MAX_PATH]; 
    char cmd[MAX_PATH*2];
   // Copy lotinfo to lotinfo.bak before doing anything else
    sprintf(bakfile, "%s.bak", file_name);
    sprintf(cmd, "cp %s %s", file_name, bakfile);
    system(cmd);
    chmod(bakfile, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH);
   // Now try to remove lotinfo
    while ((access(file_name, F_OK) == 0) && (remove(file_name) != 0))
    {
        if (errno == EINTR)   { continue; }    // process was interrupted
        if (errno == ENOENT)  { break; }     // someone deleted the file
        if (interactive) { cout << "Could not delete lotinfo file " << file_name << " due to error " << strerror(errno) << ".\n"; }
        if (errno == EACCES)                // no permission
        {    if (try_chmod && (!interactive || AskYN("Shall I try to change permissions so that the file can be deleted?", TRUE)))
            {    if (chmod(file_name, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH) == 0) { continue; }
                if (interactive) { cout << "Could not change file permissions.\n"; }
                try_chmod = FALSE;
            }
            else if (AskYN("Try again", TRUE)) { continue; }
        }
        else if (interactive) { cout << "This is not a file permission problem. You may need assistance.\n"; }
        if (interactive)
        {    // Allow a clean way out. Previously this was an endless loop.
            if (!AskYN("Do you want to quit?", FALSE)) { continue; }
        }
        LogError("Cannot delete file; error %s: %s", EV_NS(strerror(errno)), file_name);
        return FALSE;
    } // while
    return TRUE;
}

/*****************************************************************************/
// *** SendLotInfoPMessage ***
//
//  DESCRIPTION:
//    Constructs a P message out of the information in lotinfo and sends it
//    to TIHandler EIM. TIHandler EIM will send it to TestWare with the
//    other lot information. 
/*****************************************************************************/
void SendLotInfoPMessage(const char* keystr)
{
  zstr outstr;
  outstr.reset();
  char tempstr[80];

  for (FirstOperatorVariable(); IsMoreOperatorVariable(); NextOperatorVariable())
  {
    strcpy(tempstr, CurrentOperatorVariable().token);
    unsigned int ii;
    for (ii=0; ii<strlen(tempstr); ii++)
    {
      if (tempstr[ii] == ':')
        tempstr[ii] = '_';
    }
    outstr << tempstr << ":";

    strcpy(tempstr, CurrentOperatorVariable().value);
    for (ii=0; ii<strlen(tempstr); ii++)
    {
      if (tempstr[ii] == ':')
        tempstr[ii] = '_';
    }
    outstr << tempstr << ";";
    if (outstr.length() > 800)           // the gpib and rs232 output buffer is 1024 ONLY
    {
      HandlerSendTestWarePMessage(keystr, outstr);          // Send message to TIHandler EIM
      outstr.reset();
    }
  }
  HandlerSendTestWarePMessage(keystr, outstr);          // Send message to TIHandler EIM
    
}


/*****************************************************************************/
// *** ReadLotInfoFile ***
//
//  DESCRIPTION:
//    Reads the entire contents of the specified file seeking valid token/value
//    pairs of the form <token>=<value>.
//    Ignores blank lines & lines where the first non-whitespace char is a '#'.
/*****************************************************************************/
boolean ReadLotInfoFile(const char* file_name, boolean deletefile)
{
    char LineBuffer[DFLT_BUF_SIZE];    

    ifstream input(file_name);
    if (!input) {  
        cout << "Could not open file \"" << file_name << "\"\n";
        return FALSE;
    }
    while (input.getline(LineBuffer, DFLT_BUF_SIZE) && (InfoFileEntries < MAX_OPERATOR_VARIABLES))
    {
       if (strlen(LineBuffer) != 0)     
      {
            char* data = LineBuffer;
            while (isspace(*data)) { data++; } // skip white
            if (*data == '#' || *data == '\0') { continue; } // skip comment/blank lines
            const char* tagstr = HandleSpecialStringValues(strtok(data, "="));
            if (tagstr != NULL)
            {
                const char *param;
                if ((param = strtok(NULL, " ,\t\n")) == NULL)                     // DO NOT PROCESS TAG IF NO VALUE
                {   cout << tagstr << " has no value assigned.  Please report to TestEE\n";
                    LogError("%s has no value assigned.\n", tagstr);
                    continue;
                }
                // update the opvar setting
                SetOperatorVariable(HandleSpecialStringValues(tagstr), HandleSpecialStringValues(param), "inlotinfo");
            }
      }
    }
    input.close();

    // Only read lotinfo file once, them remove it. Exception is for initial load for OEE data.
    if (deletefile) 
    {
      if (!DeleteLotInfoFile(file_name, TRUE))
      {   
        DeleteAndExit(SUCCESS_EXIT, "Can't delete lotinfo file; quit");
      }
    }
    return TRUE;
}

/*****************************************************************************/
// AnyTWBIN
//   TRUE is any TWBIN entries exist
//
/*****************************************************************************/
boolean AnyTWBIN()
{
  for (FirstOperatorVariable(); IsMoreOperatorVariable(); NextOperatorVariable())
  {
    if(strstr(CurrentOperatorVariable().token, "TWBIN")) { return TRUE; }
  }
  return FALSE;
}

/*****************************************************************************/
// ClearGlobalSpecs
//   Clears key Global specs from the program that must not be carried lot to lot
//
/*****************************************************************************/

void ClearGlobalSpecs()
{
    SetEnvisionParam("RESCREEN_BINS.Typ.TIGlobalTypes", "");
    SetEnvisionParam("OPER_QUERIED.Typ.TIGlobalTypes", "");
    SetEnvisionParam("TWPROGNAME.Typ.TIGlobalTypes", "");
    SetEnvisionParam("TWLOTDEF.Typ.TIGlobalTypes", "");
    SetEnvisionParam("TISPCEnable.Typ.TIGlobalTypes", "");
    SetEnvisionParam("TWLCMODE.Typ.TIGlobalTypes", "");
    SetEnvisionParam("ENTITY_GROUP.Typ.TIGlobalTypes", "");
    SetEnvisionParam("SPC_STATUS.Typ.TIGlobalTypes", "");
    SetEnvisionParam("SPCFLG.Typ.TIGlobalTypes", "");
    SetEnvisionParam("SPCRULE.Typ.TIGlobalTypes", "");
    SetEnvisionParam("SPC_DTTM.Typ.TIGlobalTypes", "");
    SetEnvisionParam("UTT_MATCH_FIRST_PASS.Typ.TIGlobalTypes", "");
    SetEnvisionParam("RETEST_ATTEMPT.Typ.TIGlobalTypes", "");
    SetEnvisionParam("RETEST_UTT.Typ.TIGlobalTypes", "");
    SetEnvisionParam("FINAL_HANDLER_COUNT.Typ.TIGlobalTypes", "");
    SetEnvisionParam("TOTAL_PARTS_TESTED.Typ.TIGlobalTypes", "");
    SetEnvisionParam("HNDLR_CHUCKS_ENABLED_START.Typ.TIGlobalTypes", "");
    SetEnvisionParam("HNDLR_CHUCKS_ENABLED_STOP.Typ.TIGlobalTypes", "");
    SetEnvisionParam("HNDLR_TIMEOUT_COUNT.Typ.TIGlobalTypes", "");
    SetEnvisionParam("HNDLR_MENU_ENTERED.Typ.TIGlobalTypes", "");
    SetEnvisionParam("HNDLR_DIAGNOSTICS_COUNT.Typ.TIGlobalTypes", "");
    SetEnvisionParam("MOTOR_DIAGNOSTICS_COUNT.Typ.TIGlobalTypes", "");
    SetEnvisionParam("HNDLR_JAM_CODE.Typ.TIGlobalTypes", "");
    SetEnvisionParam("FIRST_GOOD_TESTER_COUNT.Typ.TIGlobalTypes", "");
    SetEnvisionParam("RETEST_GOOD_TESTER_COUNT.Typ.TIGlobalTypes", "");
    SetEnvisionParam("TESTER_GOOD_BIN1.Typ.TIGlobalTypes", "");
    SetEnvisionParam("OPER_GOOD_BIN1.Typ.TIGlobalTypes", "");
    SetEnvisionParam("TESTER_GOOD_BIN2.Typ.TIGlobalTypes", "");
    SetEnvisionParam("OPER_GOOD_BIN2.Typ.TIGlobalTypes", "");
    SetEnvisionParam("TESTER_GOOD_BIN3.Typ.TIGlobalTypes", "");
    SetEnvisionParam("OPER_GOOD_BIN3.Typ.TIGlobalTypes", "");
    SetEnvisionParam("TESTER_GOOD_BIN4.Typ.TIGlobalTypes", "");
    SetEnvisionParam("OPER_GOOD_BIN4.Typ.TIGlobalTypes", "");
    SetEnvisionParam("TESTER_GOOD_BIN5.Typ.TIGlobalTypes", "");
    SetEnvisionParam("OPER_GOOD_BIN5.Typ.TIGlobalTypes", "");
    SetEnvisionParam("TESTER_GOOD_BIN6.Typ.TIGlobalTypes", "");
    SetEnvisionParam("OPER_GOOD_BIN6.Typ.TIGlobalTypes", "");
    SetEnvisionParam("LBID_STOP.Typ.TIGlobalTypes", "");
    SetEnvisionParam("SPC_END_REASON.Typ.TIGlobalTypes", "");
    SetEnvisionParam("TWFORCESPCFAIL.Typ.TIGlobalTypes", "");
    SetEnvisionParam("TWBURNINTYPE.Typ.TIGlobalTypes", "");
    SetEnvisionEnumParam("TIScreenType.Typ.TIGlobalTypes", "TIScreenType",  "UNKNOWNSCREEN");
}

/*****************************************************************************/
// GetTWLotInfoVersion
//   Inspects the OperatorVariable list for TWLOTINFOVER and sets
//   the value of the global TWLotInfoVersion variable, and returns
//   a pointer to that value. If TWLOTINFOVER is not found, it sets
//   TWLotInfoVersion to 1.0 (old style lotinfo files)
/*****************************************************************************/
char* GetTWLotInfoVersion()
{
  static boolean Version2Found = FALSE;
  const char* token = "TWLOTINFOVER";
  if (IsSet(token))
  {
    strcpy(TWLotInfoVersion, GetOperatorVariableValue(token));
    if (strcmp(TWLotInfoVersion, "1.0") != 0) { Version2Found = TRUE; }
  }
  else
  {
    if (Version2Found)
    {
      fprintf(stdout, "Version 2 LotInfo file previously found. A Version 2 LotInfo file is required.\n");
      strcpy(TWLotInfoVersion, "2.0");
    }
    else
      strcpy(TWLotInfoVersion, "1.0");
  }

  return TWLotInfoVersion;
}


/*****************************************************************************/
// GetTWLotControlEvent:
//   Inspects the OperatorVariable list for TWLOTCONTROLEVENT and returns
//   the ordinal value event. Returns UNKNOWNLCE if not found. 
/*****************************************************************************/
TWLotControlEventType GetTWLotControlEvent()
{
  char valbuf[100];
  char* value = valbuf;
  const char* token = "TWLOTCONTROLEVENT";
  if (IsSet(token))
  {
    strcpyupper(value, GetOperatorVariableValue(token));
    return ( TWLotControlEventType ) PositionInList(value, TWLotControlEventTypeList);    
  }
  return UNKNOWNLCE;
}

/*****************************************************************************/
// GetTWLotControlScreenType:
//   Inspects the OperatorVariable list for TISCREENTYPE and returns
//   the ordinal value event. Returns UNKNOWNSCREEN if not found. 
/*****************************************************************************/
TIScreenType GetTWLotControlScreenType( const char* ScreenTypeName)
{
  char valbuf[100];
  char* value = valbuf;
  const char* token = "TISCREENTYPE";
  TIScreenType screentypeindex;
  if (IsSet(token))
  {
    strcpyupper(value, GetOperatorVariableValue(token));
    screentypeindex= (TIScreenType) PositionInList(value, TIScreenTypeList);
    ScreenTypeName= EnumStr(TIScreenTypeList, screentypeindex, UNKNOWNSCREEN, last_TIScreenType);
    SetCurrentTIScreenType(screentypeindex);
    return ( GetCurrentTIScreenType() );
  }
  SetCurrentTIScreenType(UNKNOWNSCREEN);
  return ( GetCurrentTIScreenType() );
}

/*****************************************************************************/
// LotControlError:
//   Run whenever an illegal version 2.0 or higher lotinfo file is found. 
//   Dumps all information from the lotinfo file and tells user to go back
//   to GUI to fix the problem.
/*****************************************************************************/
void LotControlError(const char* lcestr)
{
  cerr << "ERROR in Lot Information : " << lcestr << "\n";
  cerr << "Correct the Lot Information from the Lot Control GUI and try again \n";
}

boolean VerifyLotNumber()
{
  const char* lotnum;
  if (IsSet("TISMS370Lot")) {
    lotnum = GetOperatorVariableValue("TISMS370Lot");
    if (strcmp(TISMS370Lot.str(), lotnum) != 0) {
      return FALSE;
    }
  }
  return TRUE;
}

/*****************************************************************************/
// ValidateLotInfo:
//   Validates that LotInfo meets the minimum rule set for a good Lot Info 
//   file for Version 2.0 and above of LotInfo files
//
/*****************************************************************************/
boolean ValidateLotInfo()
{

  const char* RequiredTags[] = { "TWPROGNAME", "TILot", "TIScreenType", "TIDeviceType",
                                 "TITestType", "TITestTemp", "TISMS370Lot", "TIFELot", 
                                 "TWLCMODE", "TISPCEnable", "TIUTT", "TIWorkCenter",
                                 "TISMSDeviceName", "TIFabSite", "TIHandlerType", 
                                 "TITestSite", "TITestArea", "TIPinPkg", "TIOperatorName",
                                 ""};
  const char* OptionalTags[]= {"TIROMCode", "TIDieName", "TIDesignRev", ""};
  char lotinfoerr[100];
  int lotinfostatus = TRUE;
  const char* tilottype; 
  TIScreenType screentype = UNKNOWNSCREEN;

  if (IsSet("TIScreenType")) { screentype = GetTWLotControlScreenType(GetOperatorVariableValue("TIScreenType")); }
  else                       { SetCurrentTIScreenType(UNKNOWNSCREEN); screentype = UNKNOWNSCREEN; }

  int tagnum = 0;
  switch (GetTWLotControlEvent())
  {
        case UNKNOWNLCE : LotControlError("Bad or missing LotControlEvent in Rev 2.0 lotinfo file");
                          lotinfostatus = FALSE;
                          break;
        case LOTOPEN    : do
                          {
                            if (!IsSet(RequiredTags[tagnum]))
                            { 

                              sprintf(lotinfoerr, "%s not found in lotinfo", RequiredTags[tagnum]);
                              LotControlError(lotinfoerr);
                              lotinfostatus = FALSE;
                            }
                            tagnum++;
                          } while (strlen(RequiredTags[tagnum]) > 0);
                          tagnum = 0;
                          do
                          {
                            if (!IsSet(OptionalTags[tagnum]) && EnvironmentCompare(OptionalTags[tagnum], "1"))
                            { 

                              sprintf(lotinfoerr, "%s not found in lotinfo", OptionalTags[tagnum]);
                              LotControlError(lotinfoerr);
                              lotinfostatus = FALSE;
                            }
                            tagnum++;
                          } while (strlen(OptionalTags[tagnum]) >0);

                          if (IsSet("TILot")) { 
                            tilottype = GetOperatorVariableValue("TILot");
                          }
                          else  {
                            tilottype = "UnknownLot";
                          }
                          if (screentype == UNKNOWNSCREEN) {
                            LotControlError("Bad TIScreenType for LOTOPEN");
                            lotinfostatus = FALSE;
                          }
                          if (screentype == RETEST_REJECTS) {
                            LotControlError("RETEST_REJECTS may not be done at LOTOPEN");
                            lotinfostatus = FALSE;
                          }
                          if (screentype == RESCREEN_SPC_FAIL) {
                            if (VerifyLotNumber() && TILotTestActive) {
                              LotControlError("RESCREEN_SPC_FAIL of a TISMS370Lot cannot be done until lot is closed");
                              lotinfostatus = FALSE;
                            }
                          }
                          if (screentype == REJECT_CONFIRMATION) {
                            if (strcasecmp(tilottype, "EngineeringLot") != 0)
                            {
                              LotControlError("REJECT_CONFIRMATION must be done under TILotType ENGINEERINGLOT");
                              lotinfostatus = FALSE;
                            }
                          }
                          if (screentype == OTHER_SCREEN) {
                            if (strcasecmp(tilottype, "ProductionLot") == 0)
                            {
                              LotControlError("OTHER_SCREEN is not allowed with TILotType PRODUCTIONLOT");
                              lotinfostatus = FALSE;
                            }
                          }
                          SendLotInfoPMessage(lotinfostatus ? "LOTINFO" : "LIFERR");
                          if (lotinfostatus)
                           {
                             TIHandlerTempOffset = 0;
                             InitHandlerTempOffsets();
                             CheckForTempOffsets();
                           } 
                          break;
        case RESCREEN   : if (!TILotTestActive) {
                            LotControlError("Cannot RESCREEN if no lot is OPEN");
                            lotinfostatus = FALSE;
                          }
                          if (!IsSet("TIScreenType")) { 
                            LotControlError("TIScreenType not found in lotinfo");
                            lotinfostatus = FALSE; 
                          }
                          if (!IsSet("TISMS370Lot")) {
                            LotControlError("TISMS370Lot not found in lotinfo");
                            lotinfostatus = FALSE;
                          }
                          if (IsSet("TIUTT")) {
                            LotControlError("Lot Control Event RESCREEN must not have TIUTT");
                            lotinfostatus = FALSE;
                          }
                          if (screentype != RETEST_REJECTS) {
                            LotControlError("Lot Control Event RESCREEN requires TIScreenType RETEST_REJECTS");
                            lotinfostatus = FALSE;
                          }
                          if (!VerifyLotNumber()) {
                            LotControlError("Lot Control Event RESCREEN TISMS370Lot number is CHANGED");
                            lotinfostatus = FALSE;
                          }
                          if (!AnyTWBIN() && !IsSet("TWADJUST")) {
                            LotControlError("RETETST_REJECTS must have either BINS or TWADJUST to test");
                            lotinfostatus = FALSE;
                          }
                          SendLotInfoPMessage(lotinfostatus ? "LOTINFO" : "LIFERR");
                          break;
        case LOTCLOSE   : if (!IsSet("TISMS370Lot")) {
                            LotControlError("TISMS370Lot not found in lotinfo");
                            lotinfostatus = FALSE;
                          }
                          if (!VerifyLotNumber()) {
                            LotControlError("Lot Control Event LOTCLOSE TISMS370Lot number is CHANGED");
                            lotinfostatus = FALSE;
                          }
                          break;
        case ABORT      : if (!IsSet("TISMS370Lot")) {
                            LotControlError("TISMS370Lot not found in lotinfo");
                            lotinfostatus = FALSE;
                          }
                          if (!VerifyLotNumber()) {
                            LotControlError("Lot Control Event ABORT TISMS370Lot number is CHANGED");
                            lotinfostatus = FALSE;
                          }
                          break;
        case PROGRAMEXIT: break;
             default:     break;
  }
  if (!lotinfostatus) {
    ClearOperatorVariables();
  }
  return lotinfostatus;
}

/*****************************************************************************/
// GetRescreenValues
//   Returns total units to be rescreened, and the TestWare RESCREEN_BINS 
//   string if there are any TWBIN and ADJUST messages
//
/*****************************************************************************/
int GetRescreenValues(char* twrescreenstr)
{
  char* binptr;
  int totalretest= 0;

  for (FirstOperatorVariable(); IsMoreOperatorVariable(); NextOperatorVariable())
  {
    if(NULL != (binptr = strstr(CurrentOperatorVariable().token, "TWBIN")))
    {
      binptr+=strlen("TWBIN");
      totalretest+=atoi(CurrentOperatorVariable().value);
      strcat(twrescreenstr,binptr);
      strcat(twrescreenstr,":");
      strcat(twrescreenstr, CurrentOperatorVariable().value);
      strcat(twrescreenstr,";");
    }
    if(NULL != (binptr = strstr(CurrentOperatorVariable().token, "TWADJUST")))
    {
      if (AutoAdjustQuantity > 0) 
      {
        sprintf(twrescreenstr+strlen(twrescreenstr), "A:%d;", AutoAdjustQuantity);
      }
      else
      {
        binptr+=strlen("TWADJUST");
        totalretest-=atoi(CurrentOperatorVariable().value);
        strcat(twrescreenstr,"A:");
        strcat(twrescreenstr, CurrentOperatorVariable().value);
        strcat(twrescreenstr,";");
      }
    }
  }
  return totalretest;
}

boolean CheckPartialLotClose()
{
  if (IsSet("TWPartialLotClose")) {
    if (strcasecmp(GetOperatorVariableValue("TWPartialLotClose"), "YES")==0) {
      return TRUE;
    }
  }
  return FALSE;
}

void DoLotOpenEvent()
{
      const char*  screentypeindex = NULL;
      char binstring[DFLT_BUF_SIZE]= {'\0'};
      switch (GetTWLotControlScreenType(screentypeindex))
      {
        case UNKNOWNSCREEN : LotControlError("LotControlScreen missing in Rev2.0 or higher LotInformation file");
                             ClearOperatorVariables();
                             break;
        case OTHER_SCREEN:                                        // OTHER_SCREEN to be treated same as FIRST_PASS
        case RESCREEN_ALL:                                        // RESCREEN_ALL to be treated same as FIRST_PASS
        case FORCE_LC:                                            // FORCE_LC to be treated same as FIRST_PASS
        case FIRST_PASS :    ClearGlobalSpecs();                  // FIRST_PASS
                             TIHandlerTempOffset = 0;
                             InitHandlerTempOffsets();
                             CheckForTempOffsets();
                             if (CheckPartialLotClose()) {
                               NewLot(NewLotInfo, "PARTIAL");
                             }
                             else {
                               NewLot(NewLotInfo, "YES");
                             }
                             break;
        case RESCREEN_SPC_FAIL:                                   // RESCREEN_SPC_FAIL
                             ClearGlobalSpecs();
                             if (GetRescreenValues(binstring) > 0)
                             {
                               SetEnvisionParam("RESCREEN_BINS.Typ.TIGlobalTypes", binstring);
                             }
                             if (CheckPartialLotClose()) {
                               NewLot(NewLotInfo, "PARTIAL");
                             }
                             else {
                               NewLot(NewLotInfo, "YES");
                             }
                             break;
        case RESCREEN_AFTER_LOT_CLOSE :                           // RESCREEN_AFTER_LOT_CLOSE Gets AutoRescreen bins
                             ClearGlobalSpecs();
                             TIHandlerTempOffset = 0;
                             InitHandlerTempOffsets();
                             CheckForTempOffsets();
                             if (GetRescreenValues(binstring) > 0)
                             {
                               SetEnvisionParam("RESCREEN_BINS.Typ.TIGlobalTypes", binstring);
                             }
                             if (CheckPartialLotClose()) {
                               NewLot(NewLotInfo, "PARTIAL");
                             }
                             else {
                               NewLot(NewLotInfo, "YES");
                             }
                             break;
        case RETEST_REJECTS   :          LotControlError("RETEST_REJECTS illegal at LotOpen");
                                         ClearOperatorVariables();
                                         break;
        case REJECT_CONFIRMATION:        ClearGlobalSpecs();
                                         NewLot(NewLotInfo, "YES");
                                         break;
        default : fprintf(stdout, "Bad ScreenType in DoLotOpen\n");
      }
}

void DoLotRescreenEvent()
{
  extern int RetestNumberUTT;
  char* binptr;
  char aadj[16];
  int binnum=0;
  char binstring[DFLT_BUF_SIZE]= {'\0'};

  if (RetestEnabled)                      // TRUE if we are on the second or higher Retest try
    RetestCheckRoutine(LOTINFORESCREEN);  // need to evaluate the current run before getting the next UTT count
                                          // need to evaluate the current run before clearing the current specs

  ClearGlobalSpecs();

  for (FirstOperatorVariable(); IsMoreOperatorVariable(); NextOperatorVariable())
  {
    if(NULL != (binptr = strstr(CurrentOperatorVariable().token, "TWBIN")))
    {
      binptr+=strlen("TWBIN");
      binnum=atoi(binptr);
      if (SummaryBinGet(binnum) != GoodBin) 
      {
        ClearLotSummaryBin(binnum);
        ClearGTSummaryBinCounters(binnum);
      }
      else
      {
      if(CheckSPCRuleImplemented(RetestGoodUnits))
         {
         cerr << "BIN" << binnum << " is a good bin and CANNOT be rescreened. Please correct in TW LotControl GUI and try again.\n";
         FailSPCRule(RetestGoodUnits, "Attempt to retest GOOD bin %d", binnum);
         return;
         }
      }
    }
  }
  PassSPCRule(RetestGoodUnits);
  RetestNumberUTT = GetRescreenValues(binstring);
  SetEnvisionParam("TIUTT.Typ.TIGlobalTypes", RetestNumberUTT);
  SetEnvisionParam("TICurrPassUTT.Typ.TIGlobalTypes", RetestNumberUTT);
  SetEnvisionParam("RESCREEN_BINS.Typ.TIGlobalTypes", binstring);
  sprintf(aadj, "%d", AutoAdjustQuantity);
  SetEnvisionParam("RETEST_AUTOADJUST.Typ.TIGlobalTypes", aadj);
  HandlerSendTestWarePMessage("RESCREEN", binstring);

  SetEnvisionParam("OPER_QUERIED.Typ.TIGlobalTypes", "NO");
  SetEnvisionParam("TWPROGNAME.Typ.TIGlobalTypes", GetOperatorVariableValue("TWPROGNAME"));
  SetEnvisionParam("TWLOTDEF.Typ.TIGlobalTypes", GetOperatorVariableValue("TWLOTDEF"));
  SetEnvisionParam("TISPCEnable.Typ.TIGlobalTypes", GetOperatorVariableValue("TISPCEnable"));
  SetEnvisionParam("TWLCMODE.Typ.TIGlobalTypes", GetOperatorVariableValue("TWLCMODE"));
  SetEnvisionParam("ENTITY_GROUP.Typ.TIGlobalTypes", GetOperatorVariableValue("ENTITY_GROUP"));
  SetEnvisionEnumParam("TIScreenType.Typ.TIGlobalTypes", "TIScreenType",
                                                GetOperatorVariableValue("TIScreenType"));

  if (!RetestEnabled) {
    RetestCheckRoutine(LOTINFORESCREEN);
  }
  TestWareNewSegment();
  CurrHandler->HandlerClearAutoRescreenCategories();   // Runs for Castle only, so that on RR seg units go to right tray
}


void DoAutoRescreen()
{
  const int MAX_ALLOWED_MISSING_UNITS = 5;
  extern int RetestNumberUTT;
  char binstring[HANDLERSTRSIZE]="";
  char handlerstr[HANDLERSTRSIZE];
  boolean rescreenbins[MAXHANDLERBIN];
  int totalretest = 0;
  static boolean AutoRescreenStarted = FALSE;
  static boolean UnitShortageQueryDone = FALSE;

  if (!RetestEnabled) { AutoRescreenStarted = FALSE; }                      // Ensure AutoRescreenStarted FALSE for every new segment

 /*                                                                                                                  */
 /* Leave this clumsy looking set of if statements alone, they are nested to avoid EVXA comm and HANDLER comm issues */
 /*                                                                                                                  */
  if (IsSet("TISPCEnable"))
  {
    if ((PreviousHandlerTimeoutEvent == HANDLER_EMPTY_EVENT) &&              // AutoRescreen if we are EMPTY
        (strcmp(GetOperatorVariableValue("TISPCEnable"), "YES") == 0))       // and SPC is enabled
    { 
      int totaltested = GetTotalTested();
      if (!RetestEnabled)                                                    // If FirstPass, do AutoRescreen
      {
        // AutoRescreen count check, verify units were tested and some were bad; 
        // then verify that this is really the end of the lot based on UTT and that there are not too many missing units
        if ((totaltested > 0) && ( GetTotalGoodTested() < totaltested) &&
            (totaltested >= (100-TestSPCUTTRuleLimit)*TIUTT/100) && (totaltested <= TIUTT) && 
            ((TIUTT-totaltested) <= MAX_ALLOWED_MISSING_UNITS)) 
        {
          if ((CurrHandler->HandlerGetHandlerStatus(handlerstr) == HANDLER_EMPTY_EVENT) &&  // Handler still Empty
              (GetCurrentTIScreenType() != RESCREEN_AFTER_LOT_CLOSE))                       // and it is not already a RESCREEN lot
          {
            for (int ii= 0; ii < CurrHandler->GetMaxHandlerBin(); ii++) { rescreenbins[ii] = FALSE; }
            if (CurrHandler->HandlerStartAutoRescreen(rescreenbins))
            {
              StopPollingForStdprogram("AutoRescreen Setup Start");
              TesterProfile("AutoRescreen Setup Start", PROD_CHANGE_BEGIN);
        
              AutoRescreenStarted = TRUE;
              UnitShortageQueryDone = FALSE;
              RetestCheckRoutine(AUTORESCREEN);
              ClearGlobalSpecs();
              for (int ii=1; ii<CurrHandler->GetMaxHandlerBin(); ii++) 
              {
                if (rescreenbins[ii])
                {
                  if (SummaryBinGet(ii) != GoodBin)
                  {
                    if (LotSummaryHardBins[ii] > 0) 
                    {
                      totalretest = totalretest + LotSummaryHardBins[ii];
                      sprintf(binstring, "%s%d:%d;", binstring, ii, LotSummaryHardBins[ii]);
                      ClearLotSummaryBin(ii);
                      ClearGTSummaryBinCounters(ii);
                    }
                  }
                  else
                  {
                     cerr << "BIN" << ii << " is a good bin and CANNOT be rescreened. AutoRescreen is started, but will fail TestSPC.\n";
                  }
                }
              }
              strcat(binstring, "A:0;");
              RetestNumberUTT = totalretest;
              SetEnvisionParam("TIUTT.Typ.TIGlobalTypes", RetestNumberUTT);
              SetEnvisionParam("TICurrPassUTT.Typ.TIGlobalTypes", RetestNumberUTT);
              SetEnvisionParam("RESCREEN_BINS.Typ.TIGlobalTypes", binstring);
              HandlerSendTestWarePMessage("ARSBINS", binstring);
              HandlerSendTestWarePMessage("RESCREEN", binstring);

              SetEnvisionParam("OPER_QUERIED.Typ.TIGlobalTypes", "NO");
              SetEnvisionParam("TWPROGNAME.Typ.TIGlobalTypes", GetOperatorVariableValue("TWPROGNAME"));
              SetEnvisionParam("TWLOTDEF.Typ.TIGlobalTypes", GetOperatorVariableValue("TWLOTDEF"));
              SetEnvisionParam("TISPCEnable.Typ.TIGlobalTypes", GetOperatorVariableValue("TISPCEnable"));
              SetEnvisionParam("TWLCMODE.Typ.TIGlobalTypes", GetOperatorVariableValue("TWLCMODE"));
              SetEnvisionParam("ENTITY_GROUP.Typ.TIGlobalTypes", GetOperatorVariableValue("ENTITY_GROUP"));
              SetEnvisionEnumParam("TIScreenType.Typ.TIGlobalTypes", "TIScreenType", "RETEST_REJECTS");

              SetCurrentTIScreenType(RETEST_REJECTS);

              TesterProfile("AutoRescreen Changes End", PROD_CHANGE_END);
              TestWareNewSegment();
              StartPollingForStdprogram("@SLI");
            }
          }
        }
      }
      else if (AutoRescreenStarted)                                                   // Handler is doing AutoRescreen and EMPTY
      {
        if ((totaltested > 0) && (totaltested < RetestNumberUTT))                     // Have not tested all Rescreen Units yet
        {
          if (!UnitShortageQueryDone)                                                 // Prompt first time AutoRescreen EMPTY
          {
            StopPollingForStdprogram("Not enough AutoRescreen Units");
            TesterProfile("AutoRescreen Units Missing", SPC_RULES_STOP_BEGIN);
            UnitShortageQueryDone = TRUE;
            zstr prompt;
            prompt << "\n\n\nWARNING: AutoRescreen Tested Unit Count is LESS THAN EXPECTED Rescreen Units.\n"
                   << "If there are additional RESCREEN units, please load them now.\n"
                   << "Press <ENTER> to continue.\n";
            AskStrTimed(prompt);
            TesterProfile("AutoRescreen Units Missing End", SPC_RULES_STOP_END);
            StartPollingForStdprogram("@SLI");
          }
        }
      }
    }
  }
}

void DoLotCloseEvent()
{
   if(TILotTestActive) {
     if (CheckPartialLotClose()) {
       EndLot("PARTIAL", Rule10NO);
     }
     else {
       EndLot("YES", Rule10YES);
     }
   }
   else {
     fprintf(stdout,"NO lot is currently open\n");
   }
   ClearOperatorVariables();             // Operator Variables are only preserved for new Segments
}

void DoLotAbortEvent()
{
   if(TILotTestActive)
   {
     HandlerSendTestWarePMessage("EVENT", "ABORT:TERMINATE;");
     EndLot("ABORT", Rule10NO);
   }
   else
     fprintf(stdout,"NO lot is currently open\n");
   ClearOperatorVariables();             // Operator Variables are only preserved for new Segments
}

void DoProgramExitEvent()
{
     exitServerLoop = 1;
     if(TILotTestActive) {
       if (CheckPartialLotClose()) {
         EndLot("PARTIAL", Rule10NO);
       }
       else {
         EndLot("YES", Rule10YES);
       }
    }
  ClearOperatorVariables();             // Operator Variables are only preserved for new Segments
}

/*****************************************************************************/
// GetLotInfoScreenType:
//   Get the ScreenType if in the lotinfo file
/*****************************************************************************/

char* GetLotInfoScreenTypeStr(char* lotinfoscreentype)
{
  switch (GetCurrentTIScreenType())
  {
    case UNKNOWNSCREEN            : strcpy(lotinfoscreentype, "UNK"); break;
    case OTHER_SCREEN             : strcpy(lotinfoscreentype, "OTH"); break;
    case FIRST_PASS               : strcpy(lotinfoscreentype, "FP"); break;
    case RESCREEN_ALL             : strcpy(lotinfoscreentype, "RA"); break;
    case FORCE_LC                 : strcpy(lotinfoscreentype, "FL"); break;
    case RESCREEN_SPC_FAIL        : strcpy(lotinfoscreentype, "RSF"); break;
    case RESCREEN_AFTER_LOT_CLOSE : strcpy(lotinfoscreentype, "RALC"); break;
    case RETEST_REJECTS           : strcpy(lotinfoscreentype, "RR"); break;
    case REJECT_CONFIRMATION      : strcpy(lotinfoscreentype, "RC"); break;
    default                       : strcpy(lotinfoscreentype, "DEF"); break;
  }
  return lotinfoscreentype;
}

/*****************************************************************************/
// GetLotInfoScreenType:
//   Get the ScreenType if in the lotinfo file
/*****************************************************************************/

char* GetLotInfoLCEStr(char* lcestr)
{
  switch (GetTWLotControlEvent())
  {
    case UNKNOWNLCE               : strcpy(lcestr, "UNK_LCE"); break;
    case LOTOPEN                  : strcpy(lcestr, "LOTOPEN"); break;
    case RESCREEN                 : strcpy(lcestr, "RESCREEN"); break;
    case LOTCLOSE                 : strcpy(lcestr, "LOTCLOSE"); break;
    case ABORT                    : strcpy(lcestr, "ABORT"); break;
    case PROGRAMEXIT              : strcpy(lcestr, "PROGRAMEXIT"); break;
    default                       : strcpy(lcestr, "DEF_LCE"); break;
  }
  return lcestr;
}

/*****************************************************************************/
// ProcessLotInfo:
//   Used to process a new lot info file (ie, one found after initial
//   program load). Stops all polling, logs to testerprofile, clears 
//   any of the Global specs that are not to be saved from S message to S message,
//   then does all the data checks on the lotinfo file and performs 
//   whatever actions lotinfo says to. For lotinfo files less than
//   revision 2.0, the action is always NewLot. For new-style lotinfo
//   files, the action can be one of several. 
/*****************************************************************************/
void ProcessLotInfo()
{
    char tempstr[20];
    char tpstring[80] = "AutoLotInfo ";
    int  tmpstrln;
   
    StopPollingForStdprogram("ProcessLotInfo");
    
    tmpstrln = strlen(tpstring);
    strncat(tpstring, GetLotInfoLCEStr(tempstr),sizeof(tpstring)-tmpstrln);
    strcat(tpstring, " ");
    tmpstrln = strlen(tpstring);
    strncat(tpstring, GetLotInfoScreenTypeStr(tempstr),sizeof(tpstring)-tmpstrln);
    TesterProfile(tpstring, PROD_CHANGE_BEGIN);
    if (strcmp(GetTWLotInfoVersion(), "1.0") == 0)
    {
      ClearGlobalSpecs();
      NewLot(NewLotInfo, "YES");
    }
    else
    {
      switch (GetTWLotControlEvent())
      {
        case UNKNOWNLCE : LotControlError("LotControlEvent has BAD EventType for LotControl rev > 2.0");
                          SendLotInfoPMessage("LIFERR");
                          ClearOperatorVariables();
                          break;
        case LOTOPEN    : DoLotOpenEvent();
                          break;
        case RESCREEN   : 
                          if (!CurrHandler->HandlerCheckEmpty(true)) 
                          {
                            output << "Handler is NOT EMPTY!\n";
	                        output << "Handler must be empty to start RETEST\n";
	                        output << "Please allow the handler to empty, then\n";
	                        output << "PRESS GO at the Lot Control GUI again.\n";
                          }
                          else
                          {
                            DoLotRescreenEvent();
                          }
                          break;
        case LOTCLOSE   : SetCurrentTIScreenType(UNKNOWNSCREEN);      // Set screen type to UNKNOWN til new lotinfo
                          DoLotCloseEvent();
                          break;
        case ABORT      : SetCurrentTIScreenType(UNKNOWNSCREEN);      // Set screen type to UNKNOWN til new lotinfo
                          DoLotAbortEvent();
                          break;
        case PROGRAMEXIT: SetCurrentTIScreenType(UNKNOWNSCREEN);      // Set screen type to UNKNOWN til new lotinfo
                          DoProgramExitEvent();
                          break;
             default:     break;
      }
    }
    TesterProfile("AutoLotInfo Changes End", PROD_CHANGE_END);
    StartPollingForStdprogram("@SLI");
}


/*****************************************************************************/
// CheckForTILotType:
//   Checks to see if a LotInfoFile is there and readable. 
//   If found, it reads the LotInfo file and updates the OperatorVariable record
//   just long enough to set TILotType so that initial testerprofile lines
//   will have the correct TILotType.
/*****************************************************************************/
void CheckForTILotType()
{
    char lottypevalue[40];
    TPTIFileName lotinfofilepath(TILotInfoFile);
    if (access(lotinfofilepath, R_OK) == 0)
    {
        ClearOperatorVariables();
        ReadLotInfoFile(lotinfofilepath, FALSE);
        if (IsSet("TILot"))
        {
          strncpy(lottypevalue, GetOperatorVariableValue("TILot"),sizeof(lottypevalue)-1);
          if      (strcasecmp(lottypevalue, "ProductionLot")==0)  { TILotType = ProductionLot; }
          else if (strcasecmp(lottypevalue, "QALot")==0)          { TILotType = QALot; }
          else if (strcasecmp(lottypevalue, "EngineeringLot")==0) { TILotType = EngineeringLot; }
        }
        else
        {
          TILotType = UnknownLot;
        }
        ClearOperatorVariables();
    }
}

/*****************************************************************************/
// CheckForLotInfo:
//   Checks to see if a LotInfoFile is there and readable. 
//   If found, it reads the LotInfo file and updates the OperatorVariable record
//   Returns : 0 for no lotinfo file, 1 for valid version 1 lotinfo file, 
//             2 for a valid version 2.0 lotinfo file, and
//             -1 for an invalid lotinfo file (only rev 2.0 files can be invalid)
/*****************************************************************************/
int CheckForLotInfo()
{
    TPTIFileName lotinfofilepath(TILotInfoFile);
    if (access(lotinfofilepath, R_OK) == 0)
    {
        ClearOperatorVariables();
        ReadLotInfoFile(lotinfofilepath, TRUE);
        if (GetTWLotControlEvent() == LOTOPEN)
          {
                        TIHandlerTempOffset = 0;
                        InitHandlerTempOffsets();
                        CheckForTempOffsets();
         }
        if (strcmp(GetTWLotInfoVersion(), "1.0") != 0) {
          if (ValidateLotInfo()) { return 2; }      // Good 2.0 or above version
          else { return -1; }                       // Bad 2.0 or above version
        }
        else {                                      // 1.0 version
          SendLotInfoPMessage("LOTINFO");           // Always send LOTINFO P message
          return 1; 
       }
    }
    else { return 0; }                              // No lotinfo file
}

/*****************************************************************************/
// CheckLegalLotInfo:
//   Checks to see if a LotInfoFile is legal. If illegal, exit program. 
//   A legal lotinfo file is a function of the Site_Config value of
//   REQUIRELOTCONTROL combined with the version of the lotinfo file
/*****************************************************************************/
boolean CheckLegalLotInfo(int lotinfotype)
{
  switch (lotinfotype) 
  {
    case -1 : cerr << "\n\n\nILLEGAL REVSION 2.0 lotinfo FILE\n\n";
              return(FALSE);
    case  0 : if (SiteConfigValues.requiredlotinfotype != DEFAULTLC)
              {
                if (TILotType == EngineeringLot) { return(TRUE); }     // No Site_Config restriction for Engineering
                cerr << "\n\n\n SiteConfig requires a Version " 
                     << (SiteConfigValues.requiredlotinfotype == FABLC ? "1.0" : "2.0")
                     << " Lot Information File. Please use Lot Control.\n\n";
                return(FALSE);
              }
              else
              {
                return(TRUE);
              }
    case  1 : if (SiteConfigValues.requiredlotinfotype == ATLC) 
              { 
                if (TILotType == EngineeringLot) { return(TRUE); }     // No Site_Config restriction for Engineering
                cerr << "\n\n\n SiteConfig requires a Version 2.0 ATLC Lot Information File\n\n";
                return(FALSE);
              }
              else
              {
                return(TRUE);
              }
     case 2 : return(TRUE);
     default : cerr << "\n\n\n BAD LOTINFOTYPE ARGMENT to CheckLegaLotInfo\n\n";
               return(FALSE);
  }
  return(FALSE);
}


void InitHandlerTempOffsets()
{
    for (int ii = 0; ii < MaxNumOfOffsets; ii++)
      {
         HandlerTempOffsets.offsetvalues[ii].offset_hndlr_type = (static_cast<TIHandlerType> (0));
         HandlerTempOffsets.offsetvalues[ii].offset_temp = 0;
      }
    HandlerTempOffsets.offsetenabled = FALSE;
}


void   CheckForTempOffsets()
{
     const char* basestr = "TIHNDLRTEMPOFFSET";
     char  offsetstr[50];
     char*  offsetidx;
     char   offsetchr;
     char  offsetval[50];
     char* offsetptr;
     int   offset;
     for (int ii=0; ii < MaxNumOfOffsets; ii++) 
       {
         offsetchr = 'A' +ii;
         sprintf(offsetstr,"%s%c",basestr,offsetchr);
         if (IsSetInLotInfo(offsetstr))
           {
             HandlerTempOffsets.offsetenabled = TRUE;
             memset(offsetval,0x00,sizeof(offsetval));
             strncpy(offsetval,GetOperatorVariableValue(offsetstr),sizeof(offsetval)-1);
             offsetptr = strtok(offsetval,".");
             HandlerTempOffsets.offsetvalues[ii].offset_hndlr_type = ((TIHandlerType) PositionInListCaseInsensitive(offsetptr,TIHandlerTypeStrList));
             offsetidx = strtok(NULL,".");
             
             if (offsetidx != NULL)
               {
                 while (isspace(*offsetidx)) { offsetidx++; }  // Make sure no leading white space
                   if (strchr(offsetidx,'N') != NULL )
                    {
                      offsetidx++;
                      zstr tmpval = offsetidx;
                      offset = atoi(tmpval);
                      offset *= -1;
                    }
                  else
                    {
                      zstr tmpval = offsetidx;
                      offset = atoi(tmpval);
                    }
                  HandlerTempOffsets.offsetvalues[ii].offset_temp = offset;
               }
             else HandlerTempOffsets.offsetvalues[ii].offset_temp = 0;
           }
       }

}

boolean VerifyHandlerOffset()
{
   char TempOffset[16];
   boolean offsetOK = FALSE;
   if (HandlerTempOffsets.offsetenabled)
      {
        for (int ii = 0; ii < MaxNumOfOffsets; ii++)
           {
             if (TIHandler == HandlerTempOffsets.offsetvalues[ii].offset_hndlr_type)
               {
                 offsetOK = TRUE;
                 TIHandlerTempOffset = HandlerTempOffsets.offsetvalues[ii].offset_temp;
                 break;
               }
           }
       }
     else
       {
         offsetOK = TRUE;
       }
   return(offsetOK);
}
