

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : Menus.cxx                
        VERSION NO.     : 1.159
        FILE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 11/19/12 17:58:13
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.Menus.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  Menus.cxx                        ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/10/00    First release of Menus               ***/
/***        1.2     10/16/00    Second release of Menus              ***/
/***        1.3     10/16/00    Comment out ModifyOperatorSetupDialog***/
/***                            for now. Probably want to do with mod***/
/***                            to OperatorSetupDialog               ***/
/***  dvo   1.4     10/17/00    Make lower case accepted by menus    ***/
/***  dvo   1.5     10/19/00    Delete TWLotReq variables            ***/
/***  dvo   1.6     10/19/00    Get exit out of menu, use variable   ***/
/***                            exitServerLoop instead; uncomment all***/
/***                            TesterProfile commands               ***/
/***  dvo   1.7     10/03/00    Take out meaningless options, general***/
/***                            cleanup                              ***/
/***  dvo   1.8     01/15/01    Replace sendExtIntfCommand and       ***/
/***                            getExtIntfData with HandlerSet/Query ***/
/***  dvo   1.9     01/16/01    Menu cleanups                        ***/
/***  dvo   1.10    01/17/01    Add TestOEE log statements           ***/
/***  dvo   1.11    02/04/01    Add capability to show status of TI  ***/
/***                            standard variables;add a lot of      ***/
/***                            Handler commands for debug support   ***/
/***  dvo   1.12    02/20/01    Fix TotalPartsTested output          ***/
/***  dvo   1.13    03/29/01    Add feature to allow menu to force   ***/
/***                            full reset of Poll timer             ***/
/***  dvo   1.14    08/11/01    Eliminate 'X' default on Operator    ***/
/***                            Menu to prevent cycle in and out of  ***/
/***                            handler mode                         ***/
/***  dvo   1.15    08/12/01    Eliminate double OEE output for      ***/
/***                            Engineering Menu                     ***/
/***  dvo   1.16    08/19/01    Modify args to HandlerGetJamNumber   ***/
/***  dvo   1.17    08/19/01    Use handlerpolling to control polling***/
/***  dvo   1.18    08/19/01    Eliminage handlerpolling             ***/
/***  dvo   1.19    10/02/01    Use new EnvironmentCompare function  ***/
/***  dvo   1.20    10/02/01    Correct spelling of Quitting         ***/
/***  dvo   1.21    02/05/02    Use HANDLERSTRSIZE for HandlerQuery  ***/
/***  dvo   1.22    06/13/02    Allow Optool start to start up for   ***/
/***                            non-default simulators               ***/
/***  dvo   1.23    06/16/02    Replace GetBinCount and              ***/
/***                            GetTotalTesterTestedUnits with new   ***/
/***                            GetTotalHardBin and GetTotalTested   ***/
/***  dvo   1.24    06/24/02    Add HandlerBinCheckSPC at menu exit; ***/
/***                            Add test for HandlerReprobe in R&M   ***/
/***  dvo   1.25    09/02/02    Modify "T" function of ProductionMenu***/
/***                            to run OnInit/OnStart/OnPowerDown,   ***/
/***                            but not Bin                          ***/
/***  dvo   1.26    09/11/02    Add RandM menu functions "B" and "C" ***/
/***                            to allow user-selected inhibit of    ***/
/***                            auto-reprobe by HardBin              ***/
/***  dvo   1.27    09/11/02    Implement SPC Rescreen routines      ***/
/**   dvo   1.28    10/28/02    Modify auto-reprobe to work for the  ***/
/***                            enable list and inhibit list         ***/
/***  dvo   1.29    10/31/02    Remove include of SPCglobal.hxx      ***/
/***  dvo   1.30    10/31/02    Add head number to optool startup    ***/
/***  dvo   1.31    11/02/02    Eliminate double-output of SPCRoutine***/
/***                            Begin to testerprofile file          ***/
/***  wbb   1.32    02/27/03    Add PopUpMenu support; Eliminate     ***/
/***                            bogus arguments from EndSegment;     ***/
/***                            Add handlerstatus string argument to ***/
/***                            HandlerGetHandlerStatus              ***/
/***  dvo   1.33    02/28/03    Delete IntToAscii on exit            ***/
/***  dvo   1.34    03/02/03    Give handler debug menus infinite T/O***/
/***  dvo   1.35    03/16/03    Fix HandlerGetTotalPartsTested calls ***/
/***  dvo   1.36    06/25/03    Add ChangeType to OperatorSetupDialog***/
/***  dvo   1.37    08/16/03    Move OPERATOR_MENU_END into the code ***/
/***                            for OperatorMenu to avoid out of     ***/
/***                            order TESTING_BEGIN; Fix double      ***/
/***                            RANDMMENU events                     ***/
/***  dvo   1.38    09/30/03    Fix bug that always started simulate ***/
/***                            optool on <username>_sim             ***/
/***  dvo   1.39    01/01/03    Fix optool startup bug again         ***/
/***  dvo   1.40    10/05/03    Unregister from all StateNotification***/
/***                            while anywhere in the menu systems   ***/
/***  dvo   1.41    10/15/03    Add "Other" change functionality to  ***/
/***                            ProductionMenu                       ***/
/***  dvo   1.42    10/18/03    Kill all optools and Engineering     ***/
/***                            tools on engineering menu exit       ***/
/***  dvo   1.43    10/20/03    Guard killing of tools by TILot and  ***/
/***                            don't try to kill Engineering tools  ***/
/***  dvo   1.44    12/04/03    Add "O" selection to ProductionMenu  ***/
/***                            allowed choices; Fix NewLot to be    ***/
/***                            ChangeAll, not ProgramLoad; Remove   ***/
/***                            the unused ModifySetupMenu function  ***/
/***  dvo   1.45    12/08/03    Move ignorestates list to TIStdglobal***/
/***  dvo   1.46    12/08/03    Make PopUpMenu default NO_OPERATOR   ***/
/***  dvo   1.47    12/09/03    Fix bug in PopUpMenu default         ***/
/***  dvo   1.48    12/09/03    Do not register for notifications if ***/
/***                            exiting the program                  ***/
/***  dvo   1.49    12/30/03    Add PopUpMenu heartbeat              ***/
/***  dvo   1.50    01/15/04    Add EV_NS for string output          ***/
/***  msh   1.51    02/14/04    Include UserInterfaceUtilities.hxx   ***/
/***                            Remove EndSegment (W) menu option.   ***/
/***                            Fix unused var warnings.             ***/
/***  dvo   1.52    03/07/04    Add break to "O" option in ProdMenu  ***/
/***  dvo   1.53    03/10/04    PopUpMenu timeouttime to double      ***/
/***  dvo   1.54    03/14/04    Set precision on PopUp time to 1     ***/
/***  dvo   1.55    03/14/04    Do not kill optools for HandTest     ***/
/***  dvo   1.56    03/15/04    Fix PopUpMenu so HeartBeat will be   ***/
/***                            the selected event after a selection ***/
/***  dvo   1.57    03/24/04    Start up optool with TIoptool.uic    ***/
/***                            with "unload" commented out          ***/
/***  dvo   1.58    04/13/04    Add StartOptool routine              ***/
/***  dvo   1.59    04/20/04    Add lotinfocontrol to RetestCheck    ***/
/***  dvo   1.60    04/30/04    Eliminate StateNotification register ***/
/***                            changes. Now we handle State change  ***/
/***                            in all prompt waits                  ***/
/***  dvo   1.61    05/06/04    Add LOT_CLOSE messages               ***/
/***  dvo   1.62    05/11/04    Update SetEnvisionParam calls with   ***/
/***                            full variable name; Switch to new    ***/
/***                            GetEnvisionParam from getExpression  ***/
/***  wbb   1.63    05/14/04    Add Datalog to P option              ***/
/***  dvo   1.64    05/14/04    Complete conversion to new routines  ***/
/***                            GetEnvisionParam and SetEnvisionParam***/
/***  wbb   1.65    05/17/04    Fix Dataviewer options for datalog   ***/
/***  dvo   1.66    05/28/04    Fix TIScreenPrint variable name      ***/
/***  dvo   1.67    06/02/04    Prevent menu lot management when     ***/
/***                            running A/T lot control              ***/
/***  dvo   1.68    06/07/04    Fix TIScreenPrint to be .Meas        ***/
/***  dvo   1.69    06/08/04    Integrate more LotControl changes    ***/
/***  dvo   1.70    06/09/04    Reprint PopUpMenu after bad entry    ***/
/***  dvo   1.71    06/10/04    Do TestWareNewSegment outside of     ***/
/***                            RetestCheckRoutine; Setup so once we ***/
/***                            start in lot control, no way out     ***/
/***  dvo   1.72    06/16/04    Fix .Meas variable setting           ***/
/***  dvo   1.73    06/16/04    Put DLog control into external funcs ***/
/***                            TITurnDLogOn/TITurnDLogOff           ***/
/***  dvo   1.74    06/24/04    Fix comment in PopUpMenu oee event   ***/
/***  dvo   1.75    06/29/04    Modify 'T' menu option to do complete***/
/***                            test with start or restart, selected ***/
/***                            by new global ManualStart variable   ***/
/***  dvo   1.76    06/30/04    Do not do PopUpMenu at ProductionMenu***/
/***                            prompt if TIHandler is HandTest      ***/
/***  wbb   1.77    06/30/04    Fix DLog to dataviewer to turn off   ***/
/***  dvo   1.78    06/30/04    Fix prompt bug created in 1.76       ***/
/***  dvo   1.79    08/22/04    Implement SPC Abort                  ***/
/***  dvo   1.80    08/24/04    Remove AddSingleQuotes from reprobe  ***/
/***                            binlists because the new function    ***/
/***                            SetEnvisionParam handles it          ***/
/***  dvo   1.81    08/24/04    Change PopUpMenu heartbeat back to   ***/
/***                            HEARTBEATTIMEOUT                     ***/
/***  dvo   1.82    08/27/04    Change all menu prints to buffers,   ***/
/***                            send buffer to the Ask routines so   ***/
/***                            they can reprint the menu            ***/
/***  dvo   1.83    08/30/04    Add recalibrateTester function       ***/
/***  dvo   1.84    09/03/04    Wrap recalibrateTester in EVXA_ChkErr***/
/***  dvo   1.85    09/03/04    Clear input buffer before prompts    ***/
/***  dvo   1.86    09/19/04    Inhibit operator from deleting any   ***/
/***                            bins from TINoReinsertBinList        ***/
/***  dvo   1.87    09/19/04    Add verification that no DUT is in   ***/
/***                            socket for HandTest NewLot           ***/
/***  dvo   1.88    10/12/04    Change PopUpMenu input so it does not***/
/***                            require contiguous events            ***/
/***  dvo   1.89    10/15/04    Remove "R" option (Remove Eng Tools) ***/
/***                            from engineering menu (kill led)     ***/
/***  dvo   1.90    10/15/04    Add new arg to WaitForChangeState    ***/
/***  dvo   1.91    11/12/04    Use EnumStrListLen to eliminate crash***/
/***                            in PopUpMenu on illegal event        ***/
/***  dvo   1.92    12/03/04    Remove CheckHungProcesses from RandM ***/
/***                            Menu; Add DeleteLBtdrFile            ***/
/***  dvo   1.93    12/07/04    Add MiniDiags option to RandMMenu    ***/
/***  dvo   1.94    12/09/04    Correct spacing in bin match output  ***/
/***  dvo   1.95    03/24/05    Turn on RandMMenu BoardCheck option; ***/
/***                            Switch to external PopUpMenu         ***/
/***  dvo   1.96    03/31/05    No PopUpMenu at Production Menu in   ***/
/***                            Engineering mode                     ***/
/***  dvo   1.97    04/01/05    Select correct PopUpMenu for equip   ***/
/***  dvo   1.98    05/12/05    Add OnHardware to load time check for***/
/***                            PopUpMenu so it does not come up in  ***/
/***                            simulation                           ***/
/***  dvo   1.99    07/07/05    Correct code for handling setting and***/
/***                            unsetting bins for reprobe; Eliminate***/
/***                            timeout on PopUpMenu at program load ***/
/***  dvo   1.100   07/20/05    Change to popupmenu_solaris          ***/
/***  dvo   1.101   07/31/05    Do HandlerJam check when Production  ***/
/***                            Menu is called                       ***/
/***  dvo   1.102   08/12/05    Correct timing bugs in new PopUpMenu ***/
/***                            implementation                       ***/
/***  dvo   1.103   08/13/05    Eliminate jam number global variables***/
/***                            that caused downstream SPC fails     ***/
/***  dvo   1.104   01/17/06    Fix bug in RECAL function            ***/
/***  dvo   1.105   01/20/06    Support to check for program changes ***/
/***  dvo   1.106   02/16/06    Allow escape from OperatorMenu on X  ***/
/***                            when any valid version 2.0 lotinfo   ***/
/***                            file has been read                   ***/
/***  dvo   1.107   02/20/06    Change menu exit to look for existing***/
/***                            lotinfo and allow exit if it exists; ***/
/***                            Take IsTIHandler guard off NewSegment***/
/***  dvo   1.108   03/04/06    Add WaitForChangeState in recal code ***/
/***                            to prevent crash when user does not  ***/
/***                            wait                                 ***/
/***  dvo   1.109   03/29/06    Change check for CE response from    ***/
/***                            isdigit to IsDutInSocketCE           ***/
/***  dvo   1.110   04/01/06    Final debug of Reinsert Bin toggling ***/
/***                            code; Add retract/insert code to     ***/
/***                            RandMMiniDiags                       ***/
/***  dvo   1.111   05/03/06    Use NO_ENTRY instead of 255 in PopUp ***/
/***  dvo   1.112   06/19/06    Remove unneeded include of iostream.h***/
/***  dvo   1.113   06/19/06    Remove unneeded include of fstream.h ***/
/***  dvo   1.114   07/03/06    Keep up to 20 characters of ProdMenu ***/
/***                            input selections and log to the      ***/
/***                            testerprofile at MenuEnd             ***/
/***  dvo   1.115   07/04/06    Add linux PopUpMenu support          ***/
/***  dvo   1.116   07/24/06    Change to SetEnvisionParam in reprobe***/
/***                            bin management code                  ***/
/***  dvo   1.117   10/05/06    Change PopUpMenu to log the default  ***/
/***                            event immediately, so OnLine Monitor ***/
/***                            always has the right PopUp event     ***/
/***  dvo   1.118   10/22/06    Change calibration timeout to 10 mins***/
/***                            from 50s.                            ***/
/***  dvo   1.119   10/25/06    Correct bug introduced into loadtime ***/
/***                            PopUp entry by new PopUp changes     ***/
/***  dvo   1.120   11/10/06    Support "AE" and "CZ" commands in    ***/
/***                            engineering handler interface, and   ***/
/***                            make "AE" commands run with NoVerify ***/
/***  dvo   1.121   01/17/07    Support "BA" command in engineering  ***/
/***                            handler interface                    ***/
/***  dvo   1.122   01/19/07    Add RandMMenu call to HandlerAutoZ   ***/
/***  dvo   1.123   01/20/07    Log ID of user changing DLOG state   ***/
/***  dvo   1.124   02/13/07    Add menu history monitor to RandMMenu***/
/***  dvo   1.125   04/19/07    Change PopUpMenu event comment to    ***/
/***                            reflect manual nature of input       ***/
/***  dvo   1.126   04/23/07    Add TesterProfile statements around  ***/
/***                            R&MMenu autocalibration              ***/
/***  dvo   1.127   05/09/07    Reenable contactor after calibration ***/
/***  dvo   1.128   05/27/07    Do HandlerJamCheck only if a jam     ***/
/***                            is active                            ***/
/***  dvo   1.129   05/31/07    Change RetestCheckRoutine to use     ***/
/***                            RescreenStartMethod for logic control***/
/***  dvo   1.130   07/12/07    Add HandlerDownloadJamStatistics     ***/
/***  dvo   1.131   09/03/07    Change PopUp Heartbeat comment to    ***/
/***                            make clear it is a repeated value    ***/
/***  dvo   1.132   10/17/07    Add TestProgramValidation to RandM   ***/
/***  dvo   1.133   11/07/07    Make "V" a legal choice in RandMMenu ***/
/***  dvo   1.134   11/08/07    Change CE to ^CE to prevent CA/CV    ***/
/***  dvo   1.135   01/12/08    LogError for unknown event return    ***/
/***                            from PopUpMenu                       ***/
/***  dvo   1.136   01/15/08    Put loadboard cal routines into      ***/
/***                            RunLoadBoardCalibration routine      ***/
/***  dvo   1.137   01/15/08    Provide accurate TesterProfile       ***/
/***                            comment for Board cal reason         ***/
/***  dvo   1.138   03/27/08    Remove HandlerReprobe call           ***/
/***  dvo   1.139   05/05/08    Add endofsegment argument to function***/
/***                            HandlerCheckEmpty                    ***/
/***  dvo   1.140   07/09/08    Add CorrelationLockout               ***/
/***  dvo   1.141   10/19/08    Check for SPC jams and do not allow  ***/
/***                            entry to ProductionMenu if jammed    ***/
/***  dvo   1.142   03/15/09    Add ROLLOVER function to WriteTIFile ***/
/***  dvo   1.143   03/16/09    Avoid assigning const string direct  ***/
/***                            to zstr variable at initialization   ***/
/***  dvo   1.144   04/23/09    Do HandlerCheckSPC before leaving    ***/
/***                            Operator Menu to avoid wrong handler ***/
/***                            temperature setups                   ***/
/***  dvo   1.145   10/04/09    Add EngineeringMenu option to clear  ***/
/***                            Castle AutoRescreen categories       ***/
/***  dvo   1.146   02/28/10    Changes to support new HandlerDriver ***/
/***                            classes; Delete old Polaris unused   ***/
/***                            functions                            ***/
/***  dvo   1.147   03/22/10    Change SPCRules into records with    ***/
/***                            more information                     ***/
/***  dvo   1.148   03/22/10    Remove old variable LASkipRules      ***/
/***  dvo   1.149   04/06/10    Move HandlerBinCompareTester into    ***/
/***                            HandlerDriver                        ***/
/***  dvo   1.150   04/06/10    Updates for CorrelationLockout OEE   ***/
/***  dvo   1.151   07/28/10    Add hooks to skip R10 counts         ***/
/***  dvo   1.152   09/17/10    Add ProgramPosition argument to      ***/
/***                            HandlerCheckSPC                      ***/
/***  dvo   1.153   10/26/10    Fix RandMMenu early termination bug  ***/
/***  dvo   1.154   04/06/11    Fail NoTouch if OperatorMenu entered ***/
/***  dvo   1.155   05/03/11    Change OpMenu "X" HandlerCheckSPC    ***/
/***                            from EndOfLot to DuringLot           ***/
/***  phb   1.156   09/19/11    Fix -Wall compiler issues            ***/
/***  phb   1.157   10/05/11    Coverity fix to datalogid init       ***/
/***  dvo   1.158   07/20/12    Unison integration                   ***/
/***  dvo   1.159   11/19/12    Add TesterProfile code to close out  ***/
/***                            ProductionMenu in case of skipping   ***/
/***                            to avoid Jam SPC fail                ***/
/***                                                                 ***/
/***********************************************************************/

/*******************************************************************
*
*     DESCRIPTION:
*	  Menus.cxx
*
*     AUTHOR:
*     Michael S. Holman
*
*     HISTORY:    
*     1.00 2000.07.11
*		- Orignal converted/modified from TI pascal code.
*******************************************************************/

/***    include files     ***/
#include "TIStdglobal.hxx"
#include "std_globs.hxx"
#include <UserInterfaceUtilities.hxx>
#include "numtoa.hxx"
#include "zstr.hxx"
#include "sys/wait.h"

extern int exitServerLoop;  //Flag to quit server loop
static boolean intwlc=FALSE;
static boolean DataviewerDLogFlag=FALSE;
const int MAX_MENU_HISTORY = 20;

/*****************************************************************************
* *** ProductionMenu ***
*
*  DESCRIPTION:
*	A production support menu. It is invoked from the operator interface.
*****************************************************************************/

void ProductionMenu()
{
        char pmenuhistory[MAX_MENU_HISTORY] = "";
        char menuendstr[80] = "MenuEnd: ";
        TPTIFileName lotinfofilepath(TILotInfoFile);
        char handlerstatus[HANDLERSTRSIZE];
        int jamnumber;
        char jamstr[HANDLERSTRSIZE];
        zstr prompt;

     // Give operator a chance to avoid entering ProductionMenu is an SPC jam is set
        if (SPCRulesEnabled) 
        {
          NoTouchSPCRules->FailNoTouchRule(NoTouchSPCRules->NoOperatorMenu);
          if (CurrHandler->HandlerGetHandlerStatus(handlerstatus) == HANDLER_JAM_EVENT) 
          {
            jamnumber = CurrHandler->HandlerGetJamNumber(jamstr);
            if (HandlerCheckAnySPCJam(jamstr, jamnumber))
            {
              cout   << "\n\n WARNING: There is a jam condition that will cause TestSPC FAIL if you enter ProductionMenu\n"
                     << "Exiting from ProductionMenu now.";
              TesterProfile("Avoid ProdMenu CriticalJam", OPERATOR_MENU_END);
              HandlerSet("@ST");
              return;
            }
          }
        }

	// loop till menu exit
	boolean done;

        if (!intwlc) {
          if (strcmp(GetTWLotInfoVersion(), "1.0") != 0)
            intwlc = TRUE;  //once we are in lotcontrol we cannot get out.
        }

	zstr menubuf;
             menubuf.reset();
             menubuf << "\n"
	             << "********** Production Menu for " << TIDeviceType << " **********\n"
	             << "\n"
	             << "A : TestFloor SPC Routines\n"
	             << "D : End the current lot without initializing a new lot\n"
	             << "E : Engineering Menu\n"
                     << "G : Generate Correlation Lockout Data for one unit\n"
	             << "M : R and M maintenance and checkout menu\n"
	             << "N : Initialize a new lot\n"
                     << "O : Change lot information parameters\n"
	             << "S : Get a Partial Bin Summary\n"
	             << "P : Toggle screen output on/off\n"
	             << "T : Execute the entire test one time\n"
                     << "V : Verify Correlation Lockout for one unit\n"
	             << "X : Exit menu and return to previous procedure\n"
	             << "Q : Exit menu and exit the test program\n"
	             << "\n"
                     << "Enter your selection -- > ";
	for ( done = FALSE; !done;)
	{
		char selection = AskChr(menubuf,"AaCcDdEeGgRrLlMmNnSsOoPpTtVvZzXxQq",'\0', 
                                       (((TIHandler == HandTest) || (TILotType == EngineeringLot)) ? 0 : STD_TIMEOUT));
                if ((int)strlen(pmenuhistory) < MAX_MENU_HISTORY) { sprintf(pmenuhistory, "%s%c", pmenuhistory, selection); }
		switch (toupper(selection))
		{
			  case 'A':
                                if (!intwlc)
                                   SPCProductionRoutines();
                                else
                                {   
                                   fprintf(stdout," Command not allowed with LotControl 2.0\n");
                                   fprintf(stdout," Please use LotControl  \n");
                                }
                                break;
			case 'D':
                                if (!intwlc) 
				   EndLot("YES", Rule10YES);
                                else
                                {   
                                   fprintf(stdout," Command not allowed with LotControl 2.0\n");
                                   fprintf(stdout," Please use LotControl  \n");
                                }
                                break;
			case 'E':
				if (SPCRulesEnabled)
				{
					if (!AskYNTimed("Entering the ENGINEERING MENU will cause an SPC Rule #1 failure"
						            "\nAre you sure you want to enter the ENGINEERING MENU? ")) { break; }
                                        FailSPCRule(EngineeringMenuCheck, "EngineeringMenuCheck");
				}
                                TesterProfile("Engineering Menu", ENGINEERING_MENU);
				EngineeringMenu();
                                TesterProfile("Engineering Menu End", ENGINEERING_MENU_END);
				break;
                        case 'G': 
                                GenerateCorrelationLockoutData();
                                break;
			case 'M':
                                 RandMMenu();
				 break;
			case 'N':
                                if (!intwlc)
                                {
				   TesterProfile("New Lot", PROD_NEW_LOT_BEGIN);
                                   if (TIHandler == HandTest) 
                                   {
                                     AskYN("Please ensure there is no DUT in the hand-test socket\n");
                                   }
                                   NewLot(ChangeLot, "YES");
				   TesterProfile("New Lot End", PROD_NEW_LOT_END);
                                }
                                else
                                {
                                   fprintf(stdout," Command not allowed with LotControl 2.0\n");
                                   fprintf(stdout," Please use LotControl  \n");
                                }
				break;
                        case 'O':
                                if (!intwlc)
                                {
                                    TesterProfile("Change Production Setups", PROD_CHANGE_BEGIN);
                                    NewLot(ChangeAll, "YES");
                                    TesterProfile("Change Setups End", PROD_CHANGE_END);
                                }
                                else
                                {
                                    fprintf(stdout," Command not allowed with LotControl 2.0\n");
                                    fprintf(stdout," Please use LotControl  \n");
                                }
                                break;
                        case 'P':
                        	TIScreenPrint = TIScreenPrint ? FALSE : TRUE;
                        	SetEnvisionBooleanParam("TIScreenPrint.Meas", TIScreenPrint );
                        	cout << "Screen output is now " << (TIScreenPrint ? "enabled" : "disabled") << ".\n";
                        	break;
                        case 'S':
                        	{
                                  if (!AskYNTimed("Executing a Bin Summary will cause an SPC Rule #10 failure.\n"
                                                         "Are you sure you want to do a Bin Summary? ")) { break; }
                                  if (EnvironmentCompare("SUMMARY_DISABLE", "1"))
                                    {  cout << "Bin Summaries are Disabled\n";
                                       cout << "To enable, setenv SUMMARY_DISABLE 0\n";
                                       break;
                                    }
                                  FailSPCRule(BinSummaryCheck, "BinSummaryCheck");
                                }
                                BinSummary();
                                break;
                        case 'T':
                                TesterObjects.Program->clearStatus();
                                if (!ManualStart)
                                {
#if defined (UNISON)
                                  EVXA_ChkError(TesterObjects.Program->faprocInvoke("oneshot", "all sites"), "Menu Start");
#else
                                  EVXA_ChkError(TesterObjects.Program->start(EVXA::WAIT), "Menu Start");
#endif
                                }
                                else
                                {
                                  EVXA_ChkError(TesterObjects.Program->restart(EVXA::WAIT), "Menu Restart");
                                }
                                WaitForChangeState(EVX_PROGRAM_READY, NO_TIMEOUT);
                                break;
                        case 'V': 
                                if (OperatorVerifyCorrelationLockoutUnit())
                                {
                                  fprintf(stdout, "Delta Correlation verification OK for all sites\n");
                                }
                                else
                                {
                                  fprintf(stdout, "Delta Correlation failed for at least one site. Lot will not start\n");
                                }
                                break;
                        case 'X':
                        	if (!TILotTestActive)
                        	{
                                  if (!intwlc)
                                  {
                        	      TesterProfile("New Lot @ X", PROD_NEW_LOT_BEGIN);
                        	      NewLot(ChangeLot, "YES");
                                      TesterProfile("New Lot End @ X", PROD_NEW_LOT_END);
                                      done = TRUE;
                                  }
                                  else if (access(lotinfofilepath, R_OK) == 0)
                                  {
                                    done = TRUE;
                                  }
                                  else
                                  {
                                      fprintf(stdout," Waiting for new LotControl command\n");
                                      fprintf(stdout," Please use LotControl  \n");
                                  }
                        	}
                                else
                                  done = TRUE;
                                if (done)
                                {
                                  if (SPCRulesEnabled)
                                  {  
                                    HandlerBinCheckSPC(TRUE);
                                    HandlerSortCheckSPC(TRUE);
                                    HandlerCheckSPC(DuringLot);
                                  }
                                  fprintf(stdout, "\n\n\n Hit start test on handler or prober, or a Return for menu\n\n");
                                  strcat(menuendstr, pmenuhistory);
                                  TesterProfile(menuendstr, OPERATOR_MENU_END);
                                  HandlerSet("@ST");
                                }
				break;
			case 'Q':
                                if (!intwlc)
                                {
                                  fprintf(stdout, "Quitting from this Menu Will Unload the Program \n");
				  if (AskYN("\nDO YOU REALLY WANT TO QUIT -->")) {
				     exitServerLoop = 1;
				     done = TRUE;
				     EndLot("YES", Rule10YES);
                                     strcat(menuendstr, pmenuhistory);
                                     TesterProfile(menuendstr, OPERATOR_MENU_END);
                                  }
                                }
                                else
                                {
                                  fprintf(stdout,"Command not allowed with LotControl 2.0\n");
                                  fprintf(stdout," Please use LotControl  \n");
                                }
                                break; 
			default: cout << "Invalid entry. Please try again.\n";
		} // switch
	} // for
} // ProductionMenu
 
 
 
/*****************************************************************************
* *** EngineeringMenu ***
*
*  DESCRIPTION:
*	Engineering support menu. It is invoked from the production menu.
*****************************************************************************/
void EngineeringMenu()
{
	char	name[50] = "";
	for (;;)
	{
             zstr menubuf;
             menubuf.reset();
             menubuf << "\n"
		     << "\n"
		     << "\n"
		     << "********** Engineering Menu for " << TIDeviceType << " **********\n"
		     << "\n"
		     << "A : Abort Load\n"
                     << "B : Get BinName/BinCount from Test Program\n"
                     << "C : Get BinCount of a single from Test Program\n"
                     << "D : GET Total Units Tested from tester\n"
		     << "H : Check Handler commands\n"
                     << "I : Get HandlerID\n"
		     << "L : Load program\n"
		     << "O : Start optool\n"
		     << "R : Clear Castle AutoRescreen categories\n"
		     << "X : Exit menu and return to previous procedure\n"
		     << "\n"
                     << "Enter your selection --> ";
		char selection = (AskChr(menubuf,  "aAbBcCdDhHiIlLoOrRuUxX",' '));
                int TotalUnits;
                int inputvalue;
                char eim[130] = "^CE";
		switch (toupper(selection))
		{
			case 'A':
    			        EVXA_ChkError(TesterObjects.Program->abortLoad(), "abortLoad");
				break;
			case 'B':
                                BinNameBinCount();
				break;
                        case 'C':
                                 cout << "Please Enter the HardBin Number --> ";
                                 inputvalue = AskInt();
                                 TotalUnits = GetTotalHardBin(inputvalue);
                                 if(TotalUnits == 0)
                                    {
                                        cout << "Either HardBin " << inputvalue << " does not exist or BinCount is 0 \n";
                                        break;
                                    }
                                 cout << "The BinCount for HardBin  " << inputvalue << "  is " << TotalUnits << endl;
                                 break;
			case 'D':
                                TotalUnits = GetTotalTested();
                                cout << "UTT Entered by Operator :" << TIUTT << "\n";
                                cout << " Total Tested Units from Tester Count = \n" << TotalUnits;
				break;
                        case 'H':
                                TesterProfile("Handler Test Menu", HANDLER_TEST_BEGIN);
                                cout << "Please Enter Command(quit to quit loop) : " ;
                                strcpy(eim,AskStr("Please Enter Command :", "^CE", 1, 128, 0));
                                while (strcmp(eim,"quit"))
                                { 
                                     char response[HANDLERSTRSIZE];
                                    if (strstr(eim, "AE ") || strstr(eim, "BA")) 
                                     { 
                                       char newcmd[HANDLERSTRSIZE];
                                       sprintf(newcmd, "^%s", eim);        // Put on leading ^ to make NoVerify in EIM
                                       HandlerSet(newcmd); 
                                     }
                                     else 
                                     { 
                                       HandlerQuery(eim, response); 
                                     }
				     fprintf(stdout, "response = %s\n", EV_NS(response));
                                     cout << "Please Enter Command(quit to quit loop) : " ;
                                     strcpy(eim,AskStr("Please Enter Command :", "^CE", 1, 128, 0));
                                };
                                TesterProfile("Handler Test Menu End", HANDLER_TEST_END);
                                break;
                        case 'I':
                                 CurrHandler->HandlerReadID(TIHandlerID, TIHandlerSWRev);
                                 cout << " The HandlerID returned : " << TIHandlerID;
                                 cout << " The SoftWareRev returned : " << TIHandlerSWRev;
                                 break;

			case 'L':
				//name = AskStr("Enter program path/name --> ");
				if (name[0] != '\0')
    				{	EVXA_ChkError(TesterObjects.Program->load(name, EVXA::NO_WAIT), "load");
					output << "loading...\n";
				}
				break;
			case 'O':
                                StartOptool();
				break;
			case 'R':
                                CurrHandler->HandlerClearAutoRescreenCategories();
				break;
			case 'X':
                                if ((TILotType != EngineeringLot) && (TIHandler != HandTest))
                                  system("/u/TI_apps/enVision/stdprogram/killalloptools");
				return;
				break;
			case 'Z':
				return;
				break;
			default: output << "Invalid entry. Please try again.\n";
		}
	}
}

/*****************************************************************************
* *** R and M Menu ***
*
*  DESCRIPTION:
*****************************************************************************/
void RandMMenu()
{
	TesterProfile("RandM Menu", RANDMMENU_BEGIN);
        char pmenuhistory[MAX_MENU_HISTORY] = "";
        char menuendstr[80] = "RandMMenuEnd: ";
        char reinsertlist[1024] = {'\0'};
        char noreinsertlist[1024] = {'\0'};
        boolean reinsertbybin[1024];
        boolean noreinsertbybin[1024];
        boolean inhibitlist;
        boolean enablelist;
        int bintotoggle;
        int ii;
        char inhibitlistname[] = "TINoReinsertBinList.Meas";
        char enablelistname[] = "TIReinsertBinList.Meas";
        char *binnumstr;
        char response[HANDLERSTRSIZE] = "";
        boolean boardcheckresult;
        boolean firsttogglereinsert, firsttogglenoreinsert;
        boolean dutinsocket = FALSE;
        char dlogtogglefile[MAX_PATH+1];
        const char* datalogid = NULL;
        char datetime[DATETIME_BUF_SIZE];
        char dlogtogglemessage[DFLT_BUF_SIZE];
        zstr prompt;
        TPTIFileName jamstatsfile(HandlerJamStatisticsFile);

	for (boolean done = FALSE; !done;)
	{
                zstr menubuf;
                menubuf.reset();
                menubuf << "\n"
			"********** R and M Menu for " << TIDeviceType << " **********\n"
			"\n"
                         "A : Show all variable values for TI standard variables\n"
			 "B : Show Hardbins on which Retest is enabled\n"
			 "C : Change Hardbins to Retest\n"
			 "D : Delete a pattern\n"
                         "F : Force handler polling to start\n"
                         "G : Datalog to DataViewer\n"
			 "H : Run the handler interface test routine\n"
			 "I : Enable Handler contactor on handlers that support Intocontactor function\n"
                         "J : Download current Jam Statistics to /opt/ltx_nic/jamstats\n"
                         "L : Execute Handler AutoZ (Auto Contactor Learning) procedure\n"
			 "M : Execute MiniDiags procedure\n"
			 "N : Reinitialize MiniDiags PinLists\n"
			 "O : Execute device-specific BoardCheck routine\n"
			 "P : Delete and reload a pattern\n"
			 "R : Check to see if any program files have been modified\n"
			 "S : Rerun TDR and Deskew for program\n"
			 "T : Reinitialize GPIB interface\n"
                         "V : Run all Test Program Validations\n"
			 "X : Exit menu and return to previous procedure\n"
                	 "\n"
                         "Enter your selection -->";
			char selection = (AskChr(menubuf,"aAbBcCdDhGgHiIlLmMnNoOpPrRsStTvVxX",'X'));
                        if ((int)strlen(pmenuhistory) < MAX_MENU_HISTORY) { sprintf(pmenuhistory, "%s%c", pmenuhistory, selection); }

		switch (toupper(selection))
		{
                        case 'A':
                                cout << "TILotType     = " << TILotTypeStr(TILotType)         << "   " << TILotType     << " \n";
                                cout << "TIFabSite     = " << TIFabSiteTypeStr(TIFabSite)     << "   " << TIFabSite     << " \n";
                                cout << "TIHandlerType = " << TIHandlerTypeStr(TIHandler)     << "   " << TIHandler     << " \n";
                                cout << "TITestSite    = " << TITestSiteTypeStr(TITestSite)   << "   " << TITestSite    << " \n";
                                cout << "TITestArea    = " << TITestAreaTypeStr(TITestArea)   << "   " << TITestArea    << " \n";
                                cout << "TIDeviceType  = " << TIDeviceType  << " \n";
                                cout << "TITestTemp    = " << TITestTemp    << " \n";
                                cout << "TITestType    = " << TITestType    << " \n";
                                break;
			case 'B':
                                strncpy(reinsertlist, GetEnvisionParam(enablelistname),sizeof(reinsertlist)-1);  // Read list from vars
                                if (strlen(reinsertlist) > 0) {
                                    fprintf(stdout, "\n\nThe following BINs have automatic reinsert ENABLED. \n\n");
                                    if ((binnumstr = strtok(reinsertlist, ":")) != NULL)
                                      do {
                                        fprintf(stdout, "Reinsert ENABLED on BIN%02s\n", EV_NS(binnumstr));
                                      } while ((binnumstr = strtok(NULL, ":,")) != NULL);
                                }
                                else {
                                  strncpy(noreinsertlist, GetEnvisionParam(inhibitlistname),sizeof(noreinsertlist)-1 );  // Read list from vars
                                  if (strlen(noreinsertlist) > 0) {
                                    fprintf(stdout, "\n\nThe following BINs have automatic reinsert INHIBITED. \n\n");
                                    if ((binnumstr = strtok(noreinsertlist, ":")) != NULL)
                                      do {
                                        fprintf(stdout, "Reinsert INHIBITED on BIN%02s\n", EV_NS(binnumstr));
                                      } while ((binnumstr = strtok(NULL, ":,")) != NULL);
                                }
                                  }
				break;
			case 'C': 
                                numtoa* IntToAscii;
                                IntToAscii = new numtoa;
                                inhibitlist = FALSE;
                                enablelist = TRUE;
                                for (ii=0; ii<=1023; ii++) {
                                  noreinsertbybin[ii] = FALSE;
                                  reinsertbybin[ii] = FALSE;
                                }
                                strncpy(noreinsertlist, GetEnvisionParam(inhibitlistname),sizeof(noreinsertlist)-1);              // Read list from vars
                                if ((binnumstr = strtok(noreinsertlist, ":")) != NULL)
                                  do {
                                    inhibitlist = TRUE;
                                    noreinsertbybin[atoi(binnumstr)] = TRUE;                            // Init bin list from 
                                  } while ((binnumstr = strtok(NULL, ":")) != NULL);                    // test program list
                                strncpy(reinsertlist, GetEnvisionParam(enablelistname),sizeof(reinsertlist)-1);                 // Read list from vars
                                if ((binnumstr = strtok(reinsertlist, ":")) != NULL)
                                  do {
                                     inhibitlist = FALSE;
                                     reinsertbybin[atoi(binnumstr)] = TRUE;                             // Init bin list from 
                                  } while ((binnumstr = strtok(NULL, ":")) != NULL);                    // test program list
				fprintf(stdout, "Input Hardbin to Toggle ie: input 8 for BIN08\n");
                                char binnuminput[10] ;
                                memset(binnuminput,0x00,sizeof(binnuminput));
				strncpy(binnuminput, AskStr("Enter Bin--> "),sizeof(binnuminput)-1);
                                bintotoggle = atoi(binnuminput);
                                if (!inhibitlist) {
                                  reinsertbybin[bintotoggle] = !reinsertbybin[bintotoggle];
                                }
                                else {
                                  if (noreinsertbybin[bintotoggle])
                                    fprintf(stdout, "It is not legal to enable a BIN in the TINoReinsertBinList for reprobe.\n");
                                  else
                                    reinsertbybin[bintotoggle] = !reinsertbybin[bintotoggle];
                                }
                                strcpy(noreinsertlist, "");
                                strcpy(reinsertlist, "");
                                firsttogglereinsert = FALSE; firsttogglenoreinsert = FALSE;
                                for (ii=0; ii<=1023; ii++) {
                                  if (noreinsertbybin[ii]) {
                                    if (!firsttogglenoreinsert) { firsttogglenoreinsert = !firsttogglenoreinsert;  }
                                    else              { strcat(noreinsertlist, ":"); }
                                    strncat(noreinsertlist, IntToAscii->itoa(ii),sizeof(noreinsertlist)-1);
                                  }
                                  if (reinsertbybin[ii]) {
                                    if (!firsttogglereinsert) { firsttogglereinsert = !firsttogglereinsert;  }
                                    else                      { strcat(reinsertlist, ":"); }
                                    strncat(reinsertlist, IntToAscii->itoa(ii),sizeof(reinsertlist)-1);
                                  } 
                                }
                                delete(IntToAscii);
                                TesterObjects.Program->clearStatus();
                                SetEnvisionParam(inhibitlistname, noreinsertlist);
                                SetEnvisionParam(enablelistname, noreinsertlist);
                                HandlerSet("@RPH");
				break;
			case 'D':
				NOT_IMPLEMENTED("RandMMenu: 'M'");
				break;
                        case 'F':
                                HandlerSet("@FP");
                                HandlerSet("@SP");
                                cout << "Handler Poll timer restarted, then paused. 'X, X' to start running\n";
                                break;
                        case 'G':
                                DataviewerDLogFlag = DataviewerDLogFlag ? FALSE : TRUE;
                                BuildFileNameString(dlogtogglefile, DataLogToggleHistory);
                                prompt.reset();
                                prompt << "Please enter AID/XID to toggle DataLog setting";
                                datalogid=AskStrTimed(prompt, datalogid, 6, 10);
                                BuildDateTimeString(time(0), datetime);
                                sprintf(dlogtogglemessage, " %-22.22s %-20.20s %-10.10s DataLog %-3.3s",
                                          datetime, TesterName, datalogid, DataviewerDLogFlag ? "ON" : "OFF");
                                WriteTIFile(dlogtogglefile, "a", dlogtogglemessage, ROLLOVER);
                                if (DataviewerDLogFlag)
                                {
                                  cout << "Datalogger turning on\n";
                                  TITurnDLogOn(EVX_FilterOn);
                                }
                                else
                                {
                                  cout << "Datalogger turning off\n";
                                  TITurnDLogOff();
                                }
                                break;
			case 'H': 
				TesterProfile("Handler Test Menu", HANDLER_TEST_BEGIN);
				HandlerTestMenu();
				TesterProfile("Handler Test Menu End", HANDLER_TEST_END); 
				break;
			case 'I':
				if (CurrHandler->HandlerSetIntocontactor(FALSE))
				{	cout << "Contactor is enabled\n";
				}
				else
				{	cout << "WARNING - COULD NOT REENABLE THE CONTACTOR\n";
				}
                                break;
                        case 'J':
                                CurrHandler->HandlerDownloadJamStatistics(jamstatsfile, TIHandlerID);
                                break;
                        case 'L': 
                                DoHandlerAutoZ(FALSE);
                                break;
			case 'M': 
                                {
                                  dutinsocket = FALSE;
                                  HandlerQuery("^CE", response);	// check if their are any parts
                                  if (CurrHandler->IsDutInSocketCE(response)) 
                                  {
                                    dutinsocket = TRUE;
                                    if (CurrHandler->HandlerRetractAllDevices(TINumLoadedSites)) 
                                    { 
                                      fprintf(stdout, "HandlerRetracted All Devices \n\n"); 
                                    }
                                    else 
                                    { 
                                      fprintf(stdout, "HandlerRetract FAILED. Cannot perform recal. \n");
                                      break; 
                                    }
                                  }
                                  const char *mdcall="RandMMenu";
                                  boolean pf = MiniDiags(mdcall, FunctionalVerification);
                                  cout << "MINIDIAGS at"  << mdcall << (pf ? " PASSED\n" : " FAILED\n");
                                  if (dutinsocket)
                                  {
                                    if (CurrHandler->HandlerInsertAllDevices(TINumLoadedSites, TesterObjects.TestProgramLoadComplete))
                                      fprintf(stdout, "HandlerInserted All Devices \n\n");
                                    else
                                      fprintf(stdout, "Handler unable to insert devices \n\n");
                                  }
                                }
				break;
			case 'N': 
				cout << "\n\nVERIFY THAT THERE IS NO DUT IN THE SOCKET.\n";
				AskStr("Type <ENTER> when ready.\n\n");
				break;
			case 'O': 
				cout << "\nThis will execute the user-written, device-specific LoadBoard check.\n"
			             << "There must be NO PART IN THE SOCKET. Please remove any units from the socket.\n";
				AskStr("Type <ENTER> when ready.\n\n");
                                boardcheckresult = BoardCheck();
				cout << "BoardCheck " << (boardcheckresult ? "PASSED" : "FAILED") << ".\n";
				break;
			case 'P': 
				NOT_IMPLEMENTED("RandMMenu: 'P'");
				break;
			case 'R': 
                                if (CheckForInteractiveProgramChanges())
                                  cout << "TestProgram has not been modified\n";
                                else
                                  cout << "Test Program has been modified since load complete\n";
				break;
			case 'S': 
                                dutinsocket = FALSE;
                                HandlerQuery("^CE", response);	// check if their are any parts
                                if (CurrHandler->IsDutInSocketCE(response)) 
                                {
                                  dutinsocket = TRUE;
                                  if (CurrHandler->HandlerRetractAllDevices(TINumLoadedSites)) 
                                  {
                                    fprintf(stdout, "HandlerRetracted All Devices \n\n"); 
                                  }
                                  else 
                                  { 
                                    fprintf(stdout, "HandlerRetract FAILED. Cannot perform recal. \n");
                                    break; 
                                  }
                                }
                                RunLoadBoardCalibration("Interactive AutoCal Rerun");
                                CurrHandler->HandlerSetIntocontactor(FALSE);
                                if (dutinsocket)
                                {
                                  if (CurrHandler->HandlerInsertAllDevices(TINumLoadedSites, TesterObjects.TestProgramLoadComplete))
                                    fprintf(stdout, "HandlerInserted All Devices \n\n");
                                  else
                                    fprintf(stdout, "Handler unable to insert devices \n\n");
                                }
				break;
			case 'T':
			//	InitializeProber();
				break;
                        case 'V':
                                if (TestProgramValidation()) { fprintf(stdout, "All Validations PASS\n"); }
                                else { fprintf(stdout, "Test Program Validation FAILED\n"); }
                                break;
			case 'X':
				done= TRUE;
				break;
			default:
				cout << "Invalid entry. Please try again.\n";
				break;
		} // switch
	} // for
        strcat(menuendstr, pmenuhistory);
	TesterProfile(menuendstr, RANDMMENU_END); 
} // RandMMenu



/*****************************************************************************
* *** PopUpMenu ***
*
*  DESCRIPTION:
*****************************************************************************/
void PopUpMenu(double timeouttime, TIOEEEventType &oeeevent, time_t timeval, boolean progload)
{
#ifdef LINUX
const char* PopUpLoad = "/bin/csh -c 'unsetenv TESTER;source ~testware/.cshrc;/u/TI_apps/enVision/stdprogram/popupmenu_linux'";
const char* PopUpFT   = "/u/TI_apps/enVision/stdprogram/popupmenu_linux -timeout=60 -equipment=handler";
const char* PopUpProbe= "/u/TI_apps/enVision/stdprogram/popupmenu_linux -timeout=60 -equipment=prober";
#else
const char* PopUpLoad = "/bin/csh -c 'unsetenv TESTER;source ~testware/.cshrc;/u/TI_apps/enVision/stdprogram/popupmenu_solaris'";
const char* PopUpFT   = "/u/TI_apps/enVision/stdprogram/popupmenu_solaris -timeout=60 -equipment=handler";
const char* PopUpProbe= "/u/TI_apps/enVision/stdprogram/popupmenu_solaris -timeout=60 -equipment=prober";
#endif
 const int NO_ENTRY = 255;
 int pid =  0;
 int eventint = UNKNOWN_EVENT;
        if (!progload)
        {
          TesterProfileDateTime("POPUP Menu EVENT", oeeevent, timeval);   // Log Default event immediately for OnLineMonitor
        }

        setprecision(1);
	cout << "\n"
		"TESTER IDLE TIME TIMEOUT\n"
		"THIS TESTER HAS BEEN IDLE LONGER THAN EXPECTED.\n"
		"This tester has been idle for " << timeouttime << " minutes.\n\n"
		"Please enter the reason for this idle time in the POPUP MENU PROMPT WINDOW.\n";
        setprecision(6);

        ms_timer timeout(HEARTBEATTIMEOUT);
        do
        {
          if (progload) 
          { 
            if (OnHardware()) 
            { 
             pid = system(PopUpLoad);
            }
          }
          else if (CurrHandler->IsTIProber()) { pid = system(PopUpProbe); }
          else { pid = system(PopUpFT); }
          eventint = WEXITSTATUS(pid);
          if (!IsLegalPopUpEvent(eventint) && (eventint != NO_ENTRY))         // Check for legal popup value
            { 
              LogError("PopUpMenu returned unknown event #%d", eventint);
              eventint = UNKNOWN_EVENT; 
            }
         if (!progload)                                                      // No HEARTBEAT during program load
          {
            if (timeout.done())                                               // If HEARTBEAT timer times out, 
            {                                                                 // then
              TesterProfile("PopUpMenu Heartbeat", POP_UP_MENU_END);          // Close initial default PopUpMenu pair
              TesterProfile("PopUpMenu Heartbeat", POP_UP_MENU_BEGIN);        // Open new PopUpMenu pair
              TesterProfile("Repeat POPUP Code", oeeevent);                   // Log PopUp Heartbeat with previous event code
              timeval = time(0);
              timeout.start(HEARTBEATTIMEOUT);                                // Restart HEARTBEAT timer
            }
          } 
        } while (eventint == NO_ENTRY);

        oeeevent = static_cast<TIOEEEventType>(eventint);
        if (progload) 
          TesterProfileDateTime("LoadTime PopUpEvent", oeeevent, timeval);      // Log ProgramLoad PopUp event
        else
        {
          TesterProfile("PopUpMenu Default", POP_UP_MENU_END);                  // Close default event (or heartbeat event)
          TesterProfile("PopUpMenu Entry", POP_UP_MENU_BEGIN);                  // POP_UP_MENU_BEGIN for selected event
          TesterProfile("Manual Timeout Category Entry", oeeevent);                  // Log selected event
        }

}



/*****************************************************************************
* *** HandlerTestMenu ***
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerTestMenu()
{
	boolean		ok;
	int temperature, guardband;
	char handlerid[HANDLERSTRSIZE] = "";
	TIOEEEventType oeeevent;
        int testerbins[HANDLERBINSIZE];
        int testercount;
        char failstr[HANDLERSTRSIZE] = "";
    
	//HandlerMenuEntered=HandlerMenuEntered + 1;
	//HandlerGetTotalTested(handlernumber, testertotal);
	//for hardbinctr = FirstHardBin to LastHardBin do
	//HandlerGetHardBin (handlernumber, hardbinctr, oldhardbin[hardbinctr]);
	//for softbinctr = FirstSoftBin to LastSoftBin do
	//HandlerGetSoftBin (handlernumber, softbinctr, oldsoftbin[softbinctr]);
	//for hardbinctr = FirstHardBin to LastHardBin do 
	//HandlerSetHardBin (handlernumber, hardbinctr, 0);
	//for softbinctr = FirstSoftBin to LastSoftBin do
	//HandlerSetSoftBin (handlernumber, softbinctr, 0);

	const char* valid_choices;
	for (boolean done = FALSE; !done;)
	{
		cout << "\n\n";
		//if (strcmp (HandlerProtocol,"RS232") == 0) 
                if (TRUE)
		{
			cout <<
				"  YOU HAVE ENTERED THE RS232 HANDLER INTERFACE MENU\n"
				"  =================================================\n"
				"A : Start handler.\n"
				"B : Stop handler.\n"
				"C : Continuous bin.\n"
				"D : Verify program and handler temperature match.\n"
				"E : Set the temperature on the handler.\n"
				"F : Send an EOT to force handler start.\n"
				"G : Check to see if handler is within temperature and guardband limits.\n"
				"H : Do HandlerAutomationCheck.\n"
				"I : Do HandlerIDCheck.\n"
				"J : Check the handler high guardband.\n"
				"K : Check the handler low guardBand.\n"
				"L : Set the handler high guardBand.\n"
				"M : Set the handler low guardband.\n"
				"N : Check the handler soakTime.\n"
				"O : Set the handler soakTime.\n"
				"P : Zero out the handler bins.\n"
				"Q : Set SRQByte handler mask to read correct handler status, then check.\n"
				"R : Reset the handler for no reprobe.\n"
				"S : Sequential bin.\n"
				"T : Check handler for retest to be disabled.\n"
				"V : Run one testflow.\n"
				"W : Run production test.\n"
				"Y : Retract a device from the socket.\n"
				"Z : Insert a device to the socket.\n"
                                "1 : Disable contactor with intocontactor.\n"
                                "2 : Enable contactor with intocontactor.\n"
                                "3 : Read current jam number.\n"
                                "4 : Get total parts tested from handler.\n"
                                "5 : Verify temperature control is enabled.\n"
                                "6 : Verify storage is enabled.\n"
                                "7 : Do HandlerCheckEmpty.\n"
                                "8 : Do HandlerCheckDoors.\n"
                                "9 : Do HandlerChucksEnables.\n"
                                "0 : Do HandlerBinCompareTester.\n"
                                "& : Do HandlerReadID.\n"
                                "$ : Read HandlerStatus.\n"
                                "# : Read SocketDelay.\n"
                                "@ : Do HandlerRedLight.\n";
                         cout<< "X : Exit menu and return to previous procedure\n\n";
                 cout << endl;
				valid_choices = "aAbBcCdDeEfFgGhHiIjJkKlLmMnNoOpPqQrRsStTuUvVwWyYzZxX0123456789&$#@";
		}
		else
		{
			cout <<
				"  YOU HAVE ENTERED THE HIB HANDLER INTERFACE MENU\n"
				"  ===============================================\n"
				"C : Continuous bin.\n"
				"I : Initialize handler.\n"
				"S : Sequential bin.\n";
				valid_choices = "CFISX\n";
		}
		//cout <<
	//		"X : Exit menu.\n"
	//		"Hit a carriage return to end binning loops.\n";

                TIScreenPrint = TRUE;
		switch (toupper(AskChr("Enter your selection --> ", valid_choices,'X', NO_TIMEOUT)))
		{
			case 'A':
				if (!CurrHandler->HandlerStartImmediate())	{ cout << "Handler not Started\n"; }
				break;
			case 'B':
				if (!CurrHandler->HandlerStopImmediate())	{ cout << "Handler not Stopped\n"; }
				cout << "When ready to start handler again use option A\n";
				break;
			case 'C':
//				ContinuousBin();
				break;
			case 'D':
				if (CurrHandler->HandlerCheckTempSetPoint(TITestTempValue))
				{	cout << "Temperature set on the Handler equals Temperature set in the Test Program\n";
				}
				else
				{	cout << "Temperatures are different!\n";
				}
				break;
			case 'E':
				temperature = AskInt("Enter Temperature to set handler to--> ");
				if (CurrHandler->HandlerSetTemp(temperature))
				{	cout << "Temperature set to " << temperature << "C\n";
				}
				else 
				{	cout << "Temperature not set\n";
				}
				break;                                                         
			case 'G':
				temperature = AskInt("Enter Temperature that you want Handler to be at--> ");
				guardband   = AskInt("Enter Guardbands you want to compare Temperature to--> ");
				ok = CurrHandler->HandlerCheckActualTemp(temperature,guardband); 
				cout << "Temperature " << (ok ? "is" : "not") << " within above set limits.\n";
				break;                                                         
			case 'H':
				ok = CurrHandler->HandlerAutomationCheck();
				cout << "HandlerAutomation " << (ok ? "" : "not ") << "OK \n";
				break;
			case 'I':
                                strncpy(handlerid, AskStr("Please enter expected Handler Name --> "),sizeof(handlerid)-1);
				ok = CurrHandler->HandlerIDCheck(handlerid);
				cout << "Handler ID " << (ok ? "is" : "not") << " expected value. \n";
				break;
			case 'J':
				guardband = AskInt("Enter High Temp Guardband you want to check for--> ");
				ok = CurrHandler->HandlerCheckHighGuard(guardband); 
				cout << "High GuardBand is " << (ok ? "" : "not ") << "set to " << guardband << "C\n";
				break;                                                         
			case 'K':
				guardband = AskInt("Enter Low Temp Guardband you want to check for--> ");
				ok = CurrHandler->HandlerCheckLowGuard(guardband);
				cout << "Low GuardBand is " << (ok ? "" : "not ") << "set to " << guardband << "C\n";
				break;                                                         
			case 'L':
				guardband = AskInt("Enter High Temp Guardband SetPoint--> ");
				ok = CurrHandler->HandlerSetHighGuard(guardband); 
				cout << "High GuardBand is " << (ok ? "" : "not ") << "set to " << guardband << "C\n";
				break;                                                         
			case 'M':
				guardband = AskInt("Enter Low Temp Guardband SetPoint--> ");
				ok = CurrHandler->HandlerSetLowGuard(guardband); 
				cout << "Low GuardBand is " << (ok ? "" : "not ") << "set to " << guardband << "C\n";
				break;                                                         
			case 'N':
				guardband = AskInt("Enter SoakTime -in seconds- that you want to check for--> ");
				ok = CurrHandler->HandlerCheckSoakTime(guardband); 
				cout << "Handler SoakTime is " << (ok ? "" : "not ") << "set to " << guardband << endl;
				break;                                                         
			case 'O':
				guardband = AskInt("Set SoakTime -in seconds- on the handler to--> ");
                                ok = CurrHandler->HandlerSetSoakTime(guardband);
				cout << "Handler SoakTime is " << (ok ? "" : "not ") << "set to " << guardband << endl;
				break;                                                         
			case 'P':
				if (!CurrHandler->HandlerZeroBins()) { cout << "Bins not zeroed\n"; }
				break;                                                         
			case 'Q':
				if (!CurrHandler->HandlerSetSRQMask()) { cout << "Unable to set SRQ mask"; }
				break;                                                         
			case 'R':
				if (!CurrHandler->HandlerResetAutoReprobe()) { cout << "Unable to Reset Reprobe"; }
				break;                                                         
			case 'S':
//				SequentialBin();
				break;
			case 'T':
				ok = CurrHandler->HandlerCheckAutoReprobe(); 
				cout << (ok ? "" : "No ") << "Bins are set to retest with Parallel Interface Panel\n";
				break;
			case 'V':
				//TestFlow();
				break;
			case 'W':
			/*	cout <<
					"YOU HAVE ENTERED THE PRODUCTION TEST ROUTINE!\n"
					"THIS ROUTINE WILL ALLOW THE TECHNICIAN TO DEBUG ANY\n"
					"PROBLEMS WITH THE TEST SETUP\n"
					"Please follow these instructions exactly:\n"
					" 1. Remove all tested devices from the handler output.\n"
					" 2. The output boat in the handler must be empty.\n"
					" 3. The core picker must be empty OR testing the first device.\n"
					" 4. After you have finished testing inside this menu\n"
					"    retest all devices that were used during this routine.\n"
					" 5. You are allowed to execute the following commands:\n"
					"    A. Exercise handler/tester together.\n"
					" 6. When finished with this procedure.  Make sure no devices\n"
					"    are in the contactor and hit return on the keyboard.\n";
				//AskStr("Hit enter when you have executed the above.\n");
				looping = TRUE;
				while (looping) { ProductionRun(looping); } */
				break;
			case 'X': 
				/* done = TRUE;
				if (HandlerProtocol == RS232) 
				{

					endhandlercount=HandlerGetTotalPartsTested();
					overallhandlercount=endhandlercount-starthandlercount;
					HandlerDiagnosticsCount=overallhandlercount+HandlerDiagnosticsCount;
					write("Please check that you have",overallhandlercount," devices "); 
					cout << "to put back through the handler.\n";
					writeln("Count subtracted from handler will be ", HandlerDiagnosticsCount:6);

				}  */                   
                                done = TRUE;
				break;
			case 'Y':
				ok = CurrHandler->HandlerRetractAllDevices(TINumLoadedSites);
				cout << "Handler " << (ok ? "retracted" : "unable to retract") << " devices into socket\n";
				break;
			case 'Z':
				ok = CurrHandler->HandlerInsertAllDevices(TINumLoadedSites, TesterObjects.TestProgramLoadComplete);
				cout << "Handler " << (ok ? "inserted" : "unable to insert") << " devices into socket\n";
				break;
                        case '1': 
                                ok = CurrHandler->HandlerSetIntocontactor(TRUE);
				cout << "Contactor " << (ok ? "disabled" : "unable to disable") << " \n";
                                break;
                        case '2': 
                                ok = CurrHandler->HandlerSetIntocontactor(FALSE);
				cout << "Contactor " << (ok ? "enabled" : "unable to enable") << " \n";
                                break;
                        case '3':
                                char gbstr[80];
                                guardband = CurrHandler->HandlerGetJamNumber(gbstr);
                                cout << "Current jam number " << guardband << " \n";
                                break;
                        case '4':
                                guardband = CurrHandler->HandlerGetTotalPartsTested(TRUE);
                                cout << "Total Parts Tested "<< guardband  << " \n";
                                break;
                        case '5': 
                                ok = CurrHandler->HandlerCheckTempEnabled();
				cout << "Handler temp system  " << (ok ? "enabled" : "disabled") << " \n";
                                break;
                        case '6': 
                                ok = CurrHandler->HandlerCheckStorageEnabled();
				cout << "Handler storage  " << (ok ? "enabled" : "disabled") << " \n";
                                break;
                        case '7': 
                                ok = CurrHandler->HandlerCheckEmpty(false);
				cout << "Handler is  " << (ok ? "" : "not") << "empty. \n";
                                break;
                        case '8': 
                                ok = CurrHandler->HandlerCheckDoors();
				cout << "Handler doors are  " << (ok ? "not" : "") << "open. \n";
                                break;
                        case '9':
                                guardband = CurrHandler->HandlerChucksEnabled();
                                cout << "Total chucks enabled " << guardband << " \n";
                                break;
                        case '0': 
                                testercount = GetTotalHardBinArray(testerbins);
                                ok = CurrHandler->HandlerBinCompareTester(testercount, testerbins, failstr);
				cout << "Handler and Tester bin counts " << (ok ? "" : "do not") << " match. " << failstr << "\n";
                                break;
                        case '&': 
                                char id[HANDLERSTRSIZE], swrev[HANDLERSTRSIZE];
                                CurrHandler->HandlerReadID(id, swrev);
				cout << "Handler ID " << id << "and SW Revision " << swrev << ". \n";
                                break;
                        case '$': 
                                char handlerstatus[HANDLERSTRSIZE];
                                oeeevent = CurrHandler->HandlerGetHandlerStatus(handlerstatus);
				cout << "Handler status " << oeeevent << "  " << handlerstatus << ". \n";
                                break;
                        case '#': 
                                CurrHandler->HandlerReadSocketDelay(guardband);
				cout << "Handler socket delay is  " << guardband << ". \n";
                                break;
                        case '@': 
				guardband = AskInt("Enter 1 to turn on handler red light, 0 to turn off --> ");
                                if (guardband) { CurrHandler->HandlerRedLight(TRUE); }
                                else           { CurrHandler->HandlerRedLight(FALSE); }
				cout << "Turned red light " << (guardband ? "on" : "off") << " \n";
                                break;
			default:
				done = FALSE; // Does nothing
				break;
		} // switch
	} // for

        TIScreenPrint = FALSE;
/*	HandlerSetTotalTested(handlernumber, totaltested);
	for hardbinctr = FirstHardBin to LastHardBin do
	HandlerSetHardBin (handlernumber, hardbinctr, oldhardbin[hardbinctr]);
	for softbinctr = FirstSoftBin to LastSoftBin do
	HandlerSetSoftBin (handlernumber, softbinctr, oldsoftbin[softbinctr]); */

} // HandlerTestMenu



/*****************************************************************************
* *** SPCProductionRoutines ***
*
*  DESCRIPTION:
*	SPCProductionRoutines are the SPC interaction menu, called from
*	OperatorMenu
*****************************************************************************/
void SPCProductionRoutines()
{
 
	TesterProfile("SPC Routines", SPC_ROUTINES_BEGIN);
	boolean		done = FALSE;

	while (! done) 
	{ 
                zstr menubuf;
                menubuf.reset();
                menubuf << "\n"
	               << "********** TestFloorSPC Menu for " << TIDeviceType << " **********\n"
	               << "\n"
	               << "Type R to  Retest Devices. Handler must be empty to start.\n"
	               << "Type F to  Exit Program WITHOUT Saving SPC Results.\n"
	               << " This routine is used for:\n"
	               << "   1. Exiting test program when Minidiags Fails.\n"
	               << "   2. Initializing Tester.\n"
	               << "   3. Changing Lot/Stopping Test in middle of lot test.\n"
	               << " You need to exit the test program after this step.\n"
	               << "\n"
	               << "Type S to  Reset SPC Routines After Rule Failed/Technician Work.\n"
	               << " This routine is used for:\n"
	               << "   1. Restarting lot test after any one of the SPC rules have failed.\n"
	               << "   2. Putting the test system back under SPC control.\n"
	               << " You need to take all the tested devices and submit to test again.\n"
	               << "\n"
	               << "Type X to  Exit menu and return to previous procedure.\n"
	               << "\n"
                       << "Enter your selection --> ";
                char selection = (AskChrTimed(menubuf,"rRfFxX",'X'));
                switch (toupper(selection))
		{
			case 'R' :
				if (CurrHandler->HandlerCheckEmpty(false)) 
				{
					RetestCheckRoutine(MANUALRESCREEN);
                                        TestWareNewSegment();
					done = TRUE;
				}
				else
				{
					output << "Handler is NOT EMPTY!\n";
					output << "Handler must be empty to start RETEST\n";
					output << "Please exit menu and allow current segment to continue\n";
					output << "test until handler is empty.\n";
				}
				break;
			case 'F' :
				output << "F is used to abort a lot without saving data\n";
				output << "It should be used only at Engineering disposition\n";
				if (SPCRulesEnabled && AskYNTimed("Are you SURE you want to abort this lot")) 
				{

                                  SPCAbortLot();
                                  done = TRUE;
				}
				else
				{
					output << "There is no SPC lot open at this time.\n";
					output << "Nothing to abort. No action taken\n";
				}
				break;
			case 'S' :
				menubuf << "You have chosen to restart test of this lot.\n"
			                << "You should only do this when you have had a lot fail\n"
                                        << "Are you SURE you want to restart this lot";
				if (AskYNTimed(menubuf)) 
				{
                                        menubuf.reset();
					menubuf << "Please be sure the problem that caused this is corrected now.\n"
					        << "When the problem is corrected, you must:\n"
				               << "    1. Empty all units from the handler\n"
				               << "    2. Run MiniDiag-FunctionalVerification from the R&M Menu\n"
				               << "    3. Use NewLot (\"N\") option in Main Menu\n"
				               << "    4. Retest ALL UNITS in the lot\n"
                                               << "Press Y when you have understood the above ";
					AskYNTimed(menubuf);
					//AskChrTimed("Press <ENTER> when you have understood the above.\n");
					done = TRUE;
				}
				break;
			case 'X' : done= TRUE; break;

			default: output << "Invalid entry. Please try again.\n"; break;
		} // switch
	} // loop
        TesterProfile("SPC Routines End", SPC_ROUTINES_END);
} // SPCProductionRoutines


