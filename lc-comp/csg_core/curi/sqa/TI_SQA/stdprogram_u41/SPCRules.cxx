

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : SPCRules.cxx                
        VERSION NO.     : 1.78
        FILE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 03/02/12 14:51:45
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.SPCRules.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  SPCRules.cxx                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.0     04/27/00    First releae of SPCRules             ***/
/***  dvo   1.1     05/27/02    Turn on a lot of SPC code            ***/
/***  dvo   1.2     06/16/02    Lots of SPC debug. Now all rules will***/
/***                            pass at end of lot, though some are  ***/
/***                            ignored now                          ***/
/***  dvo   1.3     06/16/02    Lots of SPC debug. Now all rules will***/
/***                            pass at end of lot, though some are  ***/
/***                            ignored now                          ***/
/***  dvo   1.4     06/24/02    Debug output from several rules;     ***/
/***                            Debug HardBin counting rules         ***/
/***  dvo   1.5     08/04/02    Put in output to SPC log file        ***/
/***  dvo   1.6     10/13/02    Remove debug output lines            ***/
/***  dvo   1.7     10/31/02    Remove include of SPCglobal.hxx      ***/
/***  dvo   1.8     01/30/03    Add SummaryBinGetArray to speed up   ***/
/***                            SummaryBin checks                    ***/
/***  dvo   1.9     02/10/03    Change summbinarray to SummaryBinType***/
/***  dvo   1.10    02/27/03    Add support for PopUpMenu; Log Yield ***/
/***                            Rule violations                      ***/
/***  dvo   1.11    12/30/03    Remove bogus file access WARNING     ***/
/***  dvo   1.12    01/24/03    Fix % sign in Rule 12 output         ***/
/***  msh   1.13    02/19/04    Added include UserInterfaceUtilties  ***/
/***  dvo   1.14    05/04/04    Add check for EngineeringTools to    ***/
/***                            rule 1 checks                        ***/
/***  dvo   1.15    05/09/04    Log SPC_STATUS to TestWare           ***/
/***  dvo   1.16    05/11/04    Change SetEnvisionParam to require   ***/
/***                            fully qualified expression name      ***/
/***  dvo   1.17    07/25/04    Clean up of fprintf Insure++ errors  ***/
/***  dvo   1.18    09/03/04    Set up prompts to reprint after PopUp***/
/***  dvo   1.19    09/03/04    EVXA_ChkError on isTesterLoaded fail ***/
/***  dvo   1.20    09/03/04    Add complete prompts after PopUpMenu ***/
/***  dvo   1.21    09/08/04    Correct Rule 10 code to correctly    ***/
/***                            handle situation where no good bins  ***/
/***                            are defined                          ***/
/***  dvo   1.22    11/12/04    Reduce FINAL_TEST_LIMIT yield to 0.0%***/
/***  dvo   1.23    12/09/04    Fix Rule Number fail output          ***/
/***  dvo   1.24    12/09/04    Fix WARNING fail output              ***/
/***  dvo   1.25    12/17/04    Remove isTesterLoaded check          ***/
/***  dvo   1.26    01/25/05    Move TestWareEndSegment to SPCRules  ***/
/***                            LASkipRulesCheck to send before the  ***/
/***                            prompt                               ***/
/***  dvo   1.27    01/28/05    Change SPC_RULES_REV to stdprog rev  ***/
/***  dvo   1.28    03/14/05    Add Rule 12 check for > TIUTT        ***/
/***  wbb   1.29    11/21/05    Add rule 23 SiteMap                  ***/
/***  dvo   1.30    11/21/05    Remove PopUpMenu timeouts on SPC     ***/
/***                            operator IO                          ***/
/***  dvo   1.31    11/22/05    Make LASkipRulesCheck boolean and log***/
/***                            SPC result to testerprofile comments ***/
/***  dvo   1.32    01/27/06    Log SPCFLG to TestWare               ***/
/***  dvo   1.33    03/03/06    Log handlertype to SPCResults file   ***/
/***  dvo   1.34    03/29/06    Fix AskYN for Good Bin check         ***/
/***  dvo   1.35    04/02/06    Fix spcrulefail output for R11, R12  ***/
/***  dvo   1.36    04/28/06    Add RunTimeSPCRuleCheck to support   ***/
/***                            continuous output of SPCRule fails;  ***/
/***                            Add HandlerCheckType in Rule 2       ***/
/***  dvo   1.37    04/28/06    Initialize failrulelist every time   ***/
/***                            in RunTimeCheckSPC                   ***/
/***  dvo   1.38    06/23/06    Add rule check for StandardSiteMap   ***/
/***  dvo   1.39    06/27/06    Change HandlerStandardSiteMap to     ***/
/***                            HandlerSiteMapCheck                  ***/
/***  dvo   1.40    01/24/07    Support HandlerGuardBand from Site   ***/
/***                            Config file with max of 5 Deg-C      ***/
/***  dvo   1.41    02/01/07    Change LoadBoardIDStopStart to char  ***/
/***  dvo   1.42    07/12/07    Expand size of allbincountstr to     ***/
/***                            handle >10 GOOD bins                 ***/
/***  dvo   1.43    11/08/07    Change RunTimeSPCRuleCheck to void   ***/
/***                            and move fail processing into the    ***/
/***                            routine                              ***/
/***  dvo   1.44    11/09/07    Correct HandlerBinCountMatch P/F     ***/
/***                            handling for multiple GOOD bins      ***/
/***  dvo   1.45    11/09/07    Add TestSPC Datalogs to TestWare     ***/
/***  dvo   1.46    11/14/07    Make format of SPC_DTTM same as VLCT ***/
/***  dvo   1.47    12/27/07    Implement ProgramUpdateCheck for SPC ***/
/***                            Rule 1D (changes to executable)      ***/
/***  dvo   1.48    02/21/08    Require at least one good bin in the ***/
/***                            Rule 10 check                        ***/
/***  dvo   1.49    02/22/08    Feedback to operator the entry read  ***/
/***                            for good unit count in R10 process   ***/
/***  dvo   1.50    03/26/08    Add LH4, Matrix, LT935, LT9730, and  ***/
/***                            55V8 handler types                   ***/
/***  dvo   1.51    03/26/08    Fix compile bugs                     ***/
/***  dvo   1.52    04/30/08    Add "/" delimiter around operator    ***/
/***                            count input in Rule 10 check         ***/
/***  dvo   1.53    04/30/08    Add "/" delimiter around operator    ***/
/***                            count log to SPCRulesFail file       ***/
/***  dvo   1.54    05/02/08    Add Rescreen AutoAdjust              ***/
/***  dvo   1.55    06/16/08    Log HandlerJamCode to spcresults file***/
/***                            only if a Jam fail happened          ***/
/***  dvo   1.56    07/09/08    Add CorrelationLockout               ***/
/***  dvo   1.57    11/05/08    Add support for DataCheck TestSPC    ***/
/***                            rules                                ***/
/***  dvo   1.58    03/15/09    Add ROLLOVER function to WriteTIFile ***/
/***  dvo   1.59    03/16/09    Avoid assigning const string direct  ***/
/***                            to zstr variable at initialization   ***/
/***  dvo   1.60    04/23/09    Change site-to-site yield rule to #13***/
/***  dvo   1.61    04/23/09    Change R35 to R13 in RunTimeCheck    ***/
/***  dvo   1.62    02/28/10    Changes to support new HandlerDriver ***/
/***                            classes                              ***/
/***  dvo   1.63    03/22/10    Change SPCRules into records with    ***/
/***                            more information                     ***/
/***  dvo   1.64    03/22/10    Remove old variable LASkipRules      ***/
/***  dvo   1.65    04/06/10    Implement several new TestSPC rules  ***/
/***                            including Gravity Handler rules      ***/
/***  dvo   1.66    07/08/10    Fix Rule 28 TotalSorted bug; Report  ***/
/***                            Rule 28 fail as Rule 28, not Rule 11 ***/
/***  dvo   1.67    07/13/10    Disable Rule 28B TotalSorted for now ***/
/***  dvo   1.68    07/28/10    Add hooks to skip Rule 10; Eliminate ***/
/***                            runlotaccept option in code; Compress***/
/***                            multiple GT functions into fewer     ***/
/***                            functions with GTMode control        ***/
/***  dvo   1.69    08/03/10    Fixes to avoid crash when R10 skipped***/
/***  dvo   1.70    04/06/11    Support NoTouchLots rules            ***/
/***  ags   1.71    04/22/11    Strip: Disable R10, R12 limit=0%     ***/
/***  dvo   1.72    05/16/11    Populate values into testercount,    ***/
/***                            operatoranswers, totalretestgoodparts***/
/***                            and totalfirstpassgoodparts when R10 ***/
/***                            is skipped                           ***/
/***  dvo   1.73    06/14/11    Log NoTouchStatus and NoTouchFlag    ***/
/***  dvo   1.74    06/23/11    Change TestSPC Rule 22A from SPC to  ***/
/***                            Cal; Add TestSPC Rules 22D, 22E, 22F,***/
/***                            22G, 23E, 23F, 37A, 37B, 38          ***/
/***  dvo   1.75    07/25/11    Fix "-Wall" compiler warnings        ***/
/***  dvo   1.76    08/25/11    Reduce NoTouchLots log output        ***/
/***  phb   1.77    11/11/11    Coverity Fixes                       ***/
/***  dvo   1.78    03/01/12    Add dimension size to extern char    ***/
/***                            variables                            ***/
/***                                                                 ***/
/***********************************************************************/

/*******************************************************************
*
*     DESCRIPTION:
*          SPCRules.cxx
*
*     AUTHOR:
*     Michael S. Holman
*
*     HISTORY:    
*     1.00 - Orignal 2000.07.11
*                - converted from SPCRules.p (TI pascal)
*******************************************************************/

/***    include files     ***/
#include "TIStdglobal.hxx"
#include "UserInterfaceUtilities.hxx"
const int MAXRULE = 38;             /* Number of SPC rules checked                 */
extern int HandlerTimeOutCount;
extern int LotSummaryHardBins[];
extern int FirstPassGoodParts[];
extern int RetestGoodParts[];
extern int EndHandlerCount;
extern int HandlerDiagnosticsCount;
extern int TotalPartsTested;
extern int EndHandlerCountNoRetest;
extern int HandlerDiagnosticsCountNoRetest;
extern int RetestAttempt;
extern int AutoAdjustQuantity;
extern boolean TWSPCUsed;
extern int HandlerChucksEnabledStart;
extern int HandlerChucksEnabledStop;
extern int MotorDiagnosticsCount;
extern int HandlerMenuEntered;
extern char HandlerJamCode[80];
extern boolean TWSPCStatus;
extern char TWSPCFlag[80];
extern char TWSPCRulesEnabled[80];
extern char LoadBoardIDStart[80];
extern char LoadBoardIDStop[80];
extern int HandlerGuardBand;


const char *STR_SPC_RULES_REV = StdProgRev;

const char STR_WARNING_BANNER[] =
        "**         **  ***     ******* ***   ** ****** ***   ** ******  !!\n"  
        " **   *   **  ** **    **   ** ****  **   **   ****  ** **      !!\n"
        "  ** *** **  *******   ******* ** ** **   **   ** ** ** ******  !!\n"
        "   *** ***  **    ***  **  **  **  ****   **   **  **** **  **  !!\n"
        "    *   *  **       ** **   ** **   *** ****** **   *** ******  !!\n";
const char STR_BADLOT_BANNER[] =
        "         ######     #    ######     #       ####### ####### \n"
        "         #     #   # #   #     #    #       #     #    #    \n"
        "         #     #  #   #  #     #    #       #     #    #    \n"
        "         ######  #     # #     #    #       #     #    #    \n"
        "         #     # ####### #     #    #       #     #    #    \n"
        "         #     # #     # #     #    #       #     #    #    \n"
        "         ######  #     # ######     ####### #######    #    \n";
const char STR_GOODLOT_BANNER[] =
        "   #####  ####### ####### ######      #       #######  #######  !!\n" 
        "  #     # #     # #     # #     #     #       #     #     #     !!\n" 
        "  #       #     # #     # #     #     #       #     #     #     !!\n" 
        "  #  #### #     # #     # #     #     #       #     #     #     !!\n" 
        "  #     # #     # #     # #     #     #       #     #     #     !!\n"
        "  #     # #     # #     # #     #     #       #     #     #     !!\n" 
        "   #####  ####### ####### ######      ####### #######     #     !!\n"; 

inline const char * PFStr(boolean pf)
{        return pf ? "Passed" : "Failed";
}

char* MakeSPCTIHandlerID(const char* hid)
{
  static char SPCTIHandlerID[80];
  strncpy(SPCTIHandlerID, CurrHandler->HandlerGetSPCTypeString(),sizeof(SPCTIHandlerID)-1);
  strncat(SPCTIHandlerID, hid,sizeof(SPCTIHandlerID)-1 );
  return SPCTIHandlerID;
}


/*******************************************************************************/
/* LASkipRulesCheck is called when the end of the lot has been reached.        */
/* It checks to make sure that the complete test system was under control      */
/* during testing of the lot                                                   */
/*******************************************************************************/
boolean LASkipRulesCheck(const char* lcestr, boolean doR10)
{
        boolean    SPCresult;
        int        hardbinindex;
        int        hardbinarray[BINSIZE];
        int        operatoranswers[BINSIZE], testercount[BINSIZE];
        int        inputvalue;
        int        retestutt = 0;
        int        FinalHandlerCount;
        int        loop, uttmatchfirstpass;
        int        totalfirstpassgoodparts = 0, totalretestgoodparts = 0;
        boolean    run100percentretest = FALSE;
        boolean    rulesarray[MAXRULE+1];
        boolean    rulesimplemented[MAXRULE+1];
        int        goodbincount = 0;
        zstr       menubuf(DFLT_BUF_SIZE);
        char       binquery[256];
        char       jamcode[10]="00000";
        SummaryBinType summbinarray[BINSIZE];


        for (loop=1; loop <= MAXRULE; loop++)
        {
                rulesarray[loop] = TRUE;
                rulesimplemented[loop] = FALSE;
                strcpy(TWSPCFlag, "");   /*reset all rules log for testware*/
                strcpy(TWSPCRulesEnabled, "");
        }

        for (hardbinindex = 1; hardbinindex <= MAXHARDBIN; hardbinindex++) 
        {
          hardbinarray[hardbinindex] = FALSE;
          operatoranswers[hardbinindex] = 0;
          testercount[hardbinindex] = 0;
        }

        /***************************************************************************************/
        /*** CHECKING WHETHER TESTER SEGMENT REPLACES ARE ACTIVE IN THE TEST PROGRAM          **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#1:Checking that program was verified against      **\n");
                fprintf(stdout,  "** PTSS, and that no interactive modifications are active **\n");
                fprintf(stdout,  "** and that the Engineering Menu was not entered          **\n");
                fprintf(stdout,  "************************************************************\n");
        }

        if (CheckSPCRuleImplemented(EngineeringToolsCheck) || CheckSPCRuleImplemented(ProgramVerifyCheck) || 
                CheckSPCRuleImplemented(EngineeringMenuCheck) || CheckSPCRuleImplemented(ProgramModificationCheck) || 
                    CheckSPCRuleImplemented(ProgramUpdateCheck) || CheckSPCRuleImplemented(TesterHardBinMixing) ||
                        CheckSPCRuleImplemented(TesterLegalHardBins))
        {
          rulesimplemented[1] = TRUE;
        }

        if (CheckSPCRule(EngineeringToolsCheck) && CheckSPCRule(ProgramVerifyCheck) && 
                CheckSPCRule(EngineeringMenuCheck) && CheckSPCRule(ProgramModificationCheck) && 
                    CheckSPCRule(ProgramUpdateCheck) && CheckSPCRule(TesterHardBinMixing) &&
                        CheckSPCRule(TesterLegalHardBins))
        {
                fprintf(stdout,  "   RULE#1:ProgramVerificationRule Passed\n");
        }
        else
        {
                fprintf(stdout,  "   RULE#1:ProgramVerificationRule Failed\n");
                rulesarray[1]= FALSE;
                run100percentretest= TRUE;
        }
        fprintf(stdout, "\n");

        /***************************************************************************************/
        /*** CHECKING HANDLER QA LOT ACCEPT RULES:   IS HANDLER AUTOMATED-INPUT AND OUTPUT   ***/
        /*** ONLY CHECK FOR INPUTA, AND OUTPUTA.  TIPI USES THIS CONFIGURATION ON ALL FLEXES ***/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#2:Checking HandlerAutomation Rules for TesterSPC  **\n");
                fprintf(stdout,  "** This Rule Checks for Automated Input and Output        **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#2:HandlerAutomationRule %s\n\n", PFStr(CheckSPCRule(HandlerAutomationType)));
        }

        if (CheckSPCRuleImplemented(HandlerAutomationType) || CheckSPCRuleImplemented(HandlerVerifyHandlerModes) ||
            CheckSPCRuleImplemented(HandlerCheckType) || CheckSPCRuleImplemented(HandlerMinSoftwareRevision))
        {
          rulesimplemented[2] = TRUE;
        }

        if (!CheckSPCRule(HandlerAutomationType))  
        {
                rulesarray[2] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(HandlerVerifyHandlerModes))  
        {
                rulesarray[2] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(HandlerCheckType))  
        {
                rulesarray[2] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(HandlerCategoryBinMixing))  
        {
                rulesarray[2] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(HandlerMinSoftwareRevision))  
        {
                rulesarray[2] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HANDLER QA LOT ACCEPT RULES:   IS HANDLER COMMUNICATION TYPE RS232 BASED**/
        /*** THIS RULE IS TRUE FOR RS232/P849/GPIB BASED TESTER/HANDLER COMMUNICATION PROTOCOLS*/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#3:Check HandlerCommunication Rule for TesterSPC   **\n");
                fprintf(stdout,  "** This Rule Checks for RS232/GPIB/P849.                  **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#3:HandlerCommunicationRule %s\n\n", PFStr(CheckSPCRule(HandlerCommunicationType)));
        }

        if (CheckSPCRuleImplemented(HandlerCommunicationType) || CheckSPCRuleImplemented(HandlerValidID))
        {
          rulesimplemented[3] = TRUE;
        }

        if (!CheckSPCRule(HandlerCommunicationType))  
        {
                rulesarray[3] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(HandlerValidID))
        {
                rulesarray[3] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HANDLER QA LOT ACCEPT RULES:  DOES HANDLER TEMPERATURE SETTING EQUAL THE**/
        /*** TEMPERATURE SETTING FROM THE TEST PROGRAM. RESTRICTIONS ON TEST PROGRAM TEMPTYPE:**/
        /*** Temp_90_Degrees_C, Plus_90_C, Temp_N90_Degrees_C, Minus_90_C.                    **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#4:Checking HandlerTemperature = TestProgram       **\n");
                fprintf(stdout,  "** Temperature Rules for TesterSPC                        **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#4:HandlerTempSetting %s\n\n", PFStr(CheckSPCRule(HandlerTempSetting)));
        }

        if (CheckSPCRuleImplemented(HandlerTempSetting) || CheckSPCRuleImplemented(HandlerTempEnabled) || 
            CheckSPCRuleImplemented(HandlerTempStorageEnabled))
        {
          rulesimplemented[4] = TRUE;
        }

        if (!CheckSPCRule(HandlerTempSetting))  
        {
                rulesarray[4] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(HandlerTempEnabled))  
        {
                rulesarray[4] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(HandlerTempStorageEnabled))  
        {
                rulesarray[4] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HANDLER QA LOT ACCEPT RULES:  DOES HANDLER TEMPERATURE GUARDBANDS ON THE**/
        /*** HANDLER EQUAL TO +/- 2DEGREES C? IF HANDLER VARIES OUTSIDE +/-2C, HANDLER WILL   **/
        /*** SOAK ALL DEVICES IN CHAMBER FOR ANOTHER 180 SECONDS.                             **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#5:Checking HandlerGuardBands Equal +/- %d DegreesC **\n", HandlerGuardBand);
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#5:HandlerGuardBandSetting %s\n\n", PFStr(CheckSPCRule(HandlerGuardBandSetting)));
        }

        if (CheckSPCRuleImplemented(HandlerGuardBandSetting))
        {
          rulesimplemented[5] = TRUE;
        }

        if (!CheckSPCRule(HandlerGuardBandSetting))  
        {
                rulesarray[5] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HANDLER QA LOT ACCEPT RULES:  IS HANDLER SOAKTIME > 180 SECONDS.        **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#6:Checking Handler Soak Time Setting > 180seconds **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#6:HandlerSoakTimeSetting %s\n\n", PFStr(CheckSPCRule(HandlerSoakTimeSetting)));
        }

        if (CheckSPCRuleImplemented(HandlerSoakTimeSetting))
        {
          rulesimplemented[6] = TRUE;
        }

        if (!CheckSPCRule(HandlerSoakTimeSetting))  
        {
                rulesarray[6] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HANDLER QA LOT ACCEPT RULES:  IS HANDLER REPROBE PARALLEL INTERFACE     **/
        /*** DISABLED?  TESTER WILL CONTROL ALL RETESTS TO KEEP HANDLER COUNT = TESTER COUNT  **/
        /*** COMMANDS IN ctisetup.p WILL TAKE CARE OF WHICH BINS YOU WOULD LIKE TO RETEST     **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#7:Checking Handler Reprobe Settings               **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#7:HandlerReprobeSetting %s\n\n", PFStr(CheckSPCRule(HandlerReprobeSetting)));
        }

        if (CheckSPCRuleImplemented(HandlerReprobeSetting))
        {
          rulesimplemented[7] = TRUE;
        }

        if (!CheckSPCRule(HandlerReprobeSetting))  
        {
                rulesarray[7] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HANDLER QA LOT ACCEPT RULES:  HAS HANDLER JAMMED IN THE CORE WHILE      **/
        /*** TESTING THE PRODUCTION LOT?  HANDLERTIMEOUT MUST BE CALLED TO GET AN ANSWER FOR  **/
        /*** THIS ROUTINE.                                                                    **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#8:Checking Whether Handler Jammed In Core         **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#8: %s Jams Have Occurred in the Core -- HandlerJamCore %s\n", 
                                       (CheckSPCRule(HandlerJamCore) ? "No" : ""), PFStr(CheckSPCRule(HandlerJamCore)));
        }

        if (CheckSPCRuleImplemented(HandlerJamCore) || CheckSPCRuleImplemented(HandlerJamCoreDoorOpened) ||
            CheckSPCRuleImplemented(HandlerJamCoreProdMenu))
        {
          rulesimplemented[8] = TRUE;
        }

        if (!CheckSPCRule(HandlerJamCore))  
        {
                strncpy(jamcode, HandlerJamCode,sizeof(jamcode)-1);
                rulesarray[8] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(HandlerJamCoreDoorOpened))  
        {
                strncpy(jamcode, HandlerJamCode,sizeof(jamcode)-1);
                rulesarray[8] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(HandlerJamCoreProdMenu))  
        {
                strncpy(jamcode, HandlerJamCode,sizeof(jamcode)-1);
                rulesarray[8] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HANDLER QA LOT ACCEPT RULES:  HAS HANDLER JAMMED IN THE OUTPUT MODULE   **/
        /*** WHILE TESTING THE PRODUCTION LOT?  HANDLERTIMEOUT MUST BE CALLED TO GET AN ANSWER**/
        /*** FOR THIS ROUTINE.                                                                **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#9:Checking Whether Handler Jammed In Output       **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#9: %s Jams Have Occurred in the Output -- HandlerJamOutput %s\n", 
                                       (CheckSPCRule(HandlerJamOutput) ? "No" : ""), PFStr(CheckSPCRule(HandlerJamOutput)));
                fprintf(stdout,  "Number of Times Handler Timed Out = %d\n", HandlerTimeOutCount);
                fprintf(stdout,  "Number of Chucks Enabled = %d\n",  CurrHandler->HandlerChucksEnabled());
        }

        if (CheckSPCRuleImplemented(HandlerJamOutput) || CheckSPCRuleImplemented(HandlerJamOutputDoorOpened) ||
            CheckSPCRuleImplemented(HandlerJamOutputProdMenu))
        {
          rulesimplemented[9] = TRUE;
        }

        if (!CheckSPCRule(HandlerJamOutput))  
        {
                strncpy(jamcode, HandlerJamCode,sizeof(jamcode)-1);
                rulesarray[9] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(HandlerJamOutputDoorOpened))  
        {
                strncpy(jamcode, HandlerJamCode,sizeof(jamcode)-1);
                rulesarray[9] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(HandlerJamOutputProdMenu))  
        {
                strncpy(jamcode, HandlerJamCode,sizeof(jamcode)-1);
                rulesarray[9] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** COUNTCHECK QA LOT ACCEPT RULES:  ASK THE OPERATOR FOR THE NUMBER OF GOOD UNITS   **/
        /*** AND COMPARE TO THE TESTER SOFTBIN COUNT.                                         **/
        /***************************************************************************************/
        int GTsummary = 0;
        if (FirstPassCountCheckSPC(0) != 0)                   // Check EXACT R12 UTT
        {
          NoTouchSPCRules->FailNoTouchRule(NoTouchSPCRules->R12FirstPassUTTExactMatch);
        }

        SummaryBinGetArray(summbinarray);
        for (hardbinindex = 1; hardbinindex <= MAXHARDBIN; hardbinindex++) 
        {
                if (summbinarray[hardbinindex] == GoodBin)
                {
                        goodbincount += 1;
                        hardbinarray[hardbinindex] = TRUE;
                }
                else
                        hardbinarray[hardbinindex] = FALSE;
                operatoranswers[hardbinindex] = 0;
                testercount[hardbinindex] = 0;
        }
        if (doR10 && (!NoTouchSPCRules->GetStatusNoTouchRules(FALSE)) && (!CurrHandler->IsTIStripHandler()))               // Do Rule 10 count checks based on lot position and NoTouchLot rules
        {
          int allowedloss = CurrHandler->GetMaxHandlerRule10MissingUnitsAllowed();

          if (goodbincount > 1) 
          {
                  menubuf.reset();
                  menubuf << "There is more than one Good Bin defined\n"
                          << "The list of Good Bins defined in the Test Program is: \n";
                  for (hardbinindex = 0; hardbinindex <= MAXHARDBIN; hardbinindex++) 
                          if (summbinarray[hardbinindex] == GoodBin)
                            { menubuf <<  "BIN " << hardbinindex << "\n"; }
                  menubuf << "\nPlease verify this list of Good Bins on the PTSS traveler\n"
                          <<"Is this a correct list of Good Bins according to PTSS?";
                  if (!AskYN(menubuf))
                  {
                    boolean foundgoodbin = FALSE;
                    do 
                    {
                          fprintf(stdout,  "You need to correct the list of Good Bins.\n");
                          fprintf(stdout,  "Each potential Good Bin will be printed.\n");
                          fprintf(stdout,  "You must enter Y or N. Y means this is a Good Bin, N means it is not\n");
                          for (hardbinindex= 0; hardbinindex <= MAXHARDBIN; hardbinindex++)
                          {
                                  if (summbinarray[hardbinindex] == GoodBin)
                                  {
                                          sprintf(binquery,  "Is BIN %d a Good Bin (Y/N)? -->", hardbinindex);
                                          if (!AskYN(binquery))
                                                  hardbinarray[hardbinindex] = FALSE;
                                          else
                                                  foundgoodbin = TRUE;
                                  }
                          }
                    } while (!foundgoodbin);
                  }
          }
          else if (goodbincount == 0)
          {
                  fprintf(stdout,  "There are no Good Bins defined in this Test Program\n");
                  fprintf(stdout,  "You need to build the list of Good Bins.\n");
                  fprintf(stdout,  "Each potential Good Bin will be printed.\n");
                  fprintf(stdout,  "You must enter Y or N. Y means this is a Good Bin, N means it is not\n");
                  for (hardbinindex = 0; hardbinindex <= MAXHARDBIN; hardbinindex++)
                  {
                          sprintf(binquery,  "Is BIN %d a Good Bin (Y/N)? -->", hardbinindex);
                          hardbinarray[hardbinindex] = AskYN(binquery);
                  }
          }

          for (hardbinindex = 1; hardbinindex <= MAXHARDBIN; hardbinindex++) 
          {
                  if (hardbinarray[hardbinindex]) 
                  {
                          GTsummary = GetGTBinSummaryCounter(hardbinindex, GTRMode) + 
                                      GetGTBinSummaryCounter(hardbinindex, GTVRMode) + 
                                      GetGTBinSummaryCounter(hardbinindex, GTSMode);
                          testercount[hardbinindex] = LotSummaryHardBins[hardbinindex] - GTsummary;
                          for (int chances = 2; chances > 0; chances--)
                          {
                                  sprintf(binquery,  "Please enter physical unit count of BIN %d --> ", hardbinindex);
                                  fflush(stdout);
                                  inputvalue = AskInt(binquery);
                                  if ((inputvalue >= (testercount[hardbinindex] - allowedloss)) && (inputvalue <= testercount[hardbinindex]))
                                  { 
                                    break; 
                                  }
                                  fprintf(stdout,  "Counts do not match. Please recount your BIN %d units. Your input was /%d/\n", hardbinindex, inputvalue);
                                  fflush(stdout);
                          }
                          if ((inputvalue >= (testercount[hardbinindex] - allowedloss)) && (inputvalue <= testercount[hardbinindex]))
                          {                                
                                  fprintf(stdout, "    BIN%d   Tester Count is %6d\n", hardbinindex, testercount[hardbinindex]);
                                  fprintf(stdout, "    BIN%d Operator Count is %6d\n", hardbinindex, inputvalue);
                                  fflush(stdout);
                          }
                          else           
                          {
                                  run100percentretest = TRUE;
                                  FailSPCRule(HandlerBinCountMatch, "BIN%d: Tested=%d Recategorized= %d OpCnt= %d", 
                                                     hardbinindex, LotSummaryHardBins[hardbinindex], GTsummary, inputvalue);
                                  rulesarray[10] = FALSE;
                          }
                          operatoranswers[hardbinindex] = inputvalue;
  
                          totalfirstpassgoodparts = totalfirstpassgoodparts + FirstPassGoodParts[hardbinindex];
                          totalretestgoodparts = totalretestgoodparts + RetestGoodParts[hardbinindex];
                  }
          }
        }
        else
        {
          for (hardbinindex = 1; hardbinindex <= MAXHARDBIN; hardbinindex++) 
          {
                  if (hardbinarray[hardbinindex]) 
                  {
                          GTsummary = GetGTBinSummaryCounter(hardbinindex, GTRMode) + 
                                      GetGTBinSummaryCounter(hardbinindex, GTVRMode) + 
                                      GetGTBinSummaryCounter(hardbinindex, GTSMode);
                          testercount[hardbinindex] = LotSummaryHardBins[hardbinindex] - GTsummary;
                          operatoranswers[hardbinindex] = inputvalue;
                          totalfirstpassgoodparts = totalfirstpassgoodparts + FirstPassGoodParts[hardbinindex];
                          totalretestgoodparts = totalretestgoodparts + RetestGoodParts[hardbinindex];
                }
          }
        }

        if (CheckSPCRuleImplemented(HandlerBinCountMatch) || CheckSPCRuleImplemented(BinSummaryCheck))
        {
          rulesimplemented[10] = TRUE;
        }

        if (!CheckSPCRule(HandlerBinCountMatch)) 
        {
                rulesarray[10]= FALSE;
                run100percentretest= TRUE;
        }
        if (!CheckSPCRule(BinSummaryCheck)) 
        {
                rulesarray[10]= FALSE;
                run100percentretest= TRUE;
        }

        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#10:Match Tester Count of Good Units to            **\n");
                fprintf(stdout,  "**        Operator Count of Good Units                    **\n");
                fprintf(stdout,  "************************************************************\n");

                if (!CheckSPCRule(BinSummaryCheck)) 
                        fprintf(stdout,  "   RULE#10:BinSummaryCheck Failed\n");

                if (CheckSPCRule(HandlerBinCountMatch))  
                        fprintf(stdout,  "   RULE#10:HandlerBinCountMatch Passed\n");
                else
                        fprintf(stdout,  "   RULE#10:HandlerBinCountMatch Failed\n");
                for (hardbinindex= 1; hardbinindex <= MAXHARDBIN; hardbinindex ++) 
                {
                        if (hardbinarray[hardbinindex]) 
                        {
                                testercount[hardbinindex] = LotSummaryHardBins[hardbinindex];
                                fprintf(stdout, "    BIN%d   Tester Count is %6d\n", hardbinindex, testercount[hardbinindex]);
                                fprintf(stdout, "    BIN%d Operator Count is %6d\n", hardbinindex, operatoranswers[hardbinindex]);
                        }
                }
        }


        /***************************************************************************************/
        /*** COUNTCHECK QA LOT ACCEPT RULES: MATCH OF ACTUAL DEVICES THAT HAVE GONE THROUGH   **/
        /*** THE HANDLER TO THE NUMBER OF DEVICES ACCUMULATED BY HandlerGetTotalTested Command**/
        /*** LOCATED IN UserInterface.p                                                       **/
        /***************************************************************************************/
        FinalHandlerCount = EndHandlerCount-HandlerDiagnosticsCount;

        if (CheckSPCRuleImplemented(HandlerTotalTestedMatch) || CheckSPCRuleImplemented(TesterHandlerBinMatch))
        {
          rulesimplemented[11] = TRUE;
        }

        if (FinalHandlerCount == TotalPartsTested)  
                PassSPCRule(HandlerTotalTestedMatch);
        else
        {
                FailSPCRule(HandlerTotalTestedMatch, "Total Tested: Tstr=%d Hdlr=%d", TotalPartsTested, FinalHandlerCount);
                rulesarray[11] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(TesterHandlerBinMatch)) 
        {
                rulesarray[11] = FALSE;
                run100percentretest = TRUE;
        }

        if (TIScreenPrint)  
        {
                fprintf(stdout, "\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#11:Check for Total Devices Through Handler        **\n");
                fprintf(stdout,  "**         Equals HandlerGetTotalTested and               **\n");
                fprintf(stdout,  "**         Tester and Handler counts match by bin         **\n");
                fprintf(stdout,  "************************************************************\n");
                if (CheckSPCRule(HandlerTotalTestedMatch) && CheckSPCRule(TesterHandlerBinMatch))  
                {
                        fprintf(stdout,  "   RULE#11:Handler and Tester Software have agreed on # of Devices= %6d\n", FinalHandlerCount);
                }
                else if (!CheckSPCRule(HandlerTotalTestedMatch)) 
                {
                        fprintf(stdout,  "   RULE#11:Handler and Tester Software do not agree.\n");
                        fprintf(stdout,  "   Tester  Throughput Count is = %6d\n", TotalPartsTested);
                        fprintf(stdout,  "   Handler Throughput Count is = %6d\n", FinalHandlerCount);
                }
                if (!CheckSPCRule(TesterHandlerBinMatch)) 
                {
                        fprintf(stdout,  "   RULE#11:Handler and Tester Bin Counts do not agree.\n");
                }
                fprintf(stdout, "\n");
        }


        /***************************************************************************************/
        /*** COUNTCHECK QA LOT ACCEPT RULES: MATCH OF UTT VARIABLE THAT IS ENTERED AT PROGRAM **/
        /*** LOAD TIME TO THE NUMBER OF DEVICES THAT HAS GONE THROUGH THE HANDLER             **/
        /***************************************************************************************/
        uttmatchfirstpass = EndHandlerCountNoRetest-HandlerDiagnosticsCountNoRetest;
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#12:Checking UTT Entered is within +0/-2 percent of**\n");
                fprintf(stdout,  "**         the actual devices tested by the Tester        **\n");
                fprintf(stdout,  "************************************************************\n");
                if (CheckSPCRule(UTTMatch))  
                        fprintf(stdout,  "   RULE#12:Devices Through Handler is Less or Equal to UTT Entered.\n\n");
                else
                        fprintf(stdout,  "   RULE#12:Devices Through Handler is Greater than UTT Entered.\n\n");
                fprintf(stdout,  "   UTT entered  = %6d\n",  TIUTT);
                fprintf(stdout,  "   Handler Count at Beginning of Retest= %8d\n", EndHandlerCountNoRetest);
        }

        if (CheckSPCRuleImplemented(UTTMatch) || CheckSPCRuleImplemented(UTTEndFirstPassMatch) ||
            CheckSPCRuleImplemented(UTTvsGOODEndLotMatch))
        {
          rulesimplemented[12] = TRUE;
        }

        int UTTRuleLimit = TestSPCUTTRuleLimit;
        if (CurrHandler->IsTIStripHandler()) {
            UTTRuleLimit = 0;
        } 
        if (!CheckSPCRule(UTTMatch))                         /* Check for Tester Count greater than UTT during lot run*/
        {
                fprintf(stdout,  "   FAILED Rule 12 due to TESTER COUNT greater than UTT\n");
                rulesarray[12] = FALSE;
                run100percentretest = TRUE;
                LogSPCRuleFail(TISPCRules[UTTMatch].rulenumber, "Actual>UTT, Tester =%d UTT =%d", TotalPartsTested, TIUTT);
        }
        else if (FirstPassCountCheckSPC(UTTRuleLimit) > 0)
        {                                    /* Check for Handler Count within RuleLimit % of UTT  */
                FailSPCRule(UTTEndFirstPassMatch, "Actual>TIUTT, Actual=%d UTT =%d", uttmatchfirstpass, TIUTT);
                fprintf(stdout,  "   FAILED Rule 12 due to HANDLER COUNT greater than UTT\n");
                rulesarray[12]= FALSE;
                run100percentretest = TRUE;
        }
        else if (FirstPassCountCheckSPC(UTTRuleLimit) < 0)
        {                                    /* Check for Tester Count within RuleLimit % of UTT  */
                FailSPCRule(UTTEndFirstPassMatch, "Actual<0.98*TIUTT, Actual=%d MinAllowed =%d", uttmatchfirstpass, (TIUTT*(100-UTTRuleLimit))/100);
                fprintf(stdout,  "   FAILED Rule 12 due to actual tested less than %d%% of UTT\n", (100-UTTRuleLimit));
                rulesarray[12]= FALSE;
                run100percentretest = TRUE;
        }
        else if ((totalfirstpassgoodparts+totalretestgoodparts) > TIUTT) 
        {                                    /* Check for good units > UTT     */
                FailSPCRule(UTTvsGOODEndLotMatch, "GOOD = %d : UTT = %d", totalfirstpassgoodparts+totalretestgoodparts, TIUTT);
                fprintf(stdout,  "   FAILED Rule 12 due to good units greater than UTT\n");
                rulesarray[12]= FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING SiteToSite Yield RULE. IF SiteToSite Yield VARIES BY MORE THAN THE LIMIT**/
        /*** IN TWSETUP, RULE WILL FAIL                                                       **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#13:Checking for Site To Site Yield variation      **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#13:SiteToSiteTest %s\n\n", PFStr(CheckSPCRule(SiteToSiteTest)));
        }

        if (CheckSPCRuleImplemented(SiteToSiteTest) || CheckSPCRuleImplemented(YieldMonitor))
        {
          rulesimplemented[13] = TRUE;
        }

        if (!CheckSPCRule(SiteToSiteTest))  
        {
                rulesarray[13] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(YieldMonitor))  
        {
                rulesarray[13] = FALSE;
                run100percentretest = TRUE;
        }


        /***************************************************************************************/
        /*** CHECKING HARDWARE QA LOT ACCEPT RULES:  DID DUTBOARD DIAGNOSTICS PASS AT LOADTIME?*/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#14:LoadTime DutBoard Diagnostics                  **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#14:LoadTimeBoardCheck %s\n\n", PFStr(CheckSPCRule(LoadTimeBoardCheck)));
        }

        if (CheckSPCRuleImplemented(LoadTimeBoardCheck))
        {
          rulesimplemented[14] = TRUE;
        }

        if (!CheckSPCRule(LoadTimeBoardCheck))  
        {
                rulesarray[14] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HARDWARE QA LOT ACCEPT RULES:  DID DUTBOARD DIAGNOSTICS PASS AT RUNTIME?*/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#15:RunTime DutBoard Diagnostics                   **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#15:RunTimeBoardCheck %s\n\n", PFStr(CheckSPCRule(RunTimeBoardCheck)));
        }

        if (CheckSPCRuleImplemented(RunTimeBoardCheck))
        {
          rulesimplemented[15] = TRUE;
        }

        if (!CheckSPCRule(RunTimeBoardCheck))  
        {
                rulesarray[15] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HARDWARE QA LOT ACCEPT RULES:  DID DUTBOARD DIAGNOSTICS PASS AT ENDLOT? **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#16:EndLot DutBoard Diagnostics                    **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#16:EndLotBoardCheck %s\n\n",  PFStr(CheckSPCRule(EndLotBoardCheck)));
        }

        if (CheckSPCRuleImplemented(EndLotBoardCheck))
        {
          rulesimplemented[16] = TRUE;
        }

        if (!CheckSPCRule(EndLotBoardCheck))  
        {
                rulesarray[16] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HARDWARE QA LOT ACCEPT RULES:  DID TESTER PASS MINIDIAGS AT LOADTIME?   **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#17:LoadTime Tester MiniDiags                      **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#17:LoadTimeMiniDiags %s\n\n", PFStr(CheckSPCRule(LoadTimeMiniDiags)));
        }

        if (CheckSPCRuleImplemented(LoadTimeMiniDiags))
        {
          rulesimplemented[17] = TRUE;
        }

        if (!CheckSPCRule(LoadTimeMiniDiags))  
        {
                rulesarray[17] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HARDWARE QA LOT ACCEPT RULES:  DID TESTER PASS MINIDIAGS AT RUNTIME?    **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#18:RunTime Tester MiniDiags                       **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#18:RunTimeMiniDiags %s\n\n",  PFStr(CheckSPCRule(RunTimeMiniDiags)));
        }

        if (CheckSPCRuleImplemented(RunTimeMiniDiags))
        {
          rulesimplemented[18] = TRUE;
        }

        if (!CheckSPCRule(RunTimeMiniDiags))  
        {
                rulesarray[18] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HARDWARE QA LOT ACCEPT RULES:  DID TESTER PASS MINIDIAGS AT ENDLOT?     **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#19:EndLot Tester MiniDiags                        **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#19:EndLotMiniDiags %s\n\n",  PFStr(CheckSPCRule(EndLotMiniDiags)));
        }

        if (CheckSPCRuleImplemented(EndLotMiniDiags))
        {
          rulesimplemented[19] = TRUE;
        }

        if (!CheckSPCRule(EndLotMiniDiags))  
        {
                rulesarray[19] = FALSE;
                run100percentretest = TRUE;
        }


        /***************************************************************************************/
        /*** CHECKING RETEST QA LOT ACCEPT RULES:  DID RETEST GET EXECUTED CORRECTLY?          */
        /***************************************************************************************/
        retestutt = EndHandlerCount-EndHandlerCountNoRetest-AutoAdjustQuantity-
        (HandlerDiagnosticsCount-HandlerDiagnosticsCountNoRetest);

        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#20:Lot Retest                                     **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#20:RetestCheck %s\n\n", PFStr(CheckSPCRule(RetestCheck)));
                fprintf(stdout,  "   Retest was run %2d times.\n", RetestAttempt);
                fprintf(stdout,  "   Number of Insertions for Retest %5d\n", retestutt);
        }

        if (CheckSPCRuleImplemented(HandlerEmptyRetest) || CheckSPCRuleImplemented(RetestGoodUnits) ||
            CheckSPCRuleImplemented(RetestCheck))
        {
          rulesimplemented[20] = TRUE;
        }

        if (!CheckSPCRule(HandlerEmptyRetest))  
        {
                rulesarray[20] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(RetestGoodUnits))  
        {
                rulesarray[20] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(RetestCheck))  
        {
                rulesarray[20] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HANDLER EMPTY RULES. IS HANDLER EMPTY AT END LOT. WAS IT EMPTY AT RETEST */
        /***************************************************************************************/

        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#21:HandlerEmpty                                   **\n");
                fprintf(stdout,  "************************************************************\n");
                if (CheckSPCRule(HandlerEmptyRetest) && CheckSPCRule(HandlerEmptyEndLot))  
                        fprintf(stdout,  "  RULE#21:HandlerEmpty Passed\n\n");
                else
                        fprintf(stdout,  "  RULE#21:HandlerEmpty Failed\n\n");
        }

        if (CheckSPCRuleImplemented(HandlerEmptyEndLot))
        {
          rulesimplemented[21] = TRUE;
        }

        if (!CheckSPCRule(HandlerEmptyEndLot))
        {
                rulesarray[21] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING TESTER OK RULES. WAS TESTERSPC UP TO DATE                                */
        /***************************************************************************************/

        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#22:TesterSPC Up-to-date                           **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#22:TesterSPC OK %s\n\n", PFStr(CheckSPCRule(TesterCalOK)));
        }

        if (CheckSPCRuleImplemented(TesterCalOK) || CheckSPCRuleImplemented(DiagCalOK) ||
            CheckSPCRuleImplemented(SystemSoftwareOK) || CheckSPCRuleImplemented(TestWareInterfaceOK) ||
            CheckSPCRuleImplemented(TestOEEInterfaceOK) || CheckSPCRuleImplemented(USPSoftwareOK) ||
            CheckSPCRuleImplemented(TesterOSReleaseLevelOK))
        {
          rulesimplemented[22] = TRUE;
        }

        if (!CheckSPCRule(TesterCalOK)) 
        {
                rulesarray[22] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(DiagCalOK)) 
        {
                rulesarray[22] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(SystemSoftwareOK)) 
        {
                rulesarray[22] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(TestWareInterfaceOK)) 
        {
                rulesarray[22] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(TestOEEInterfaceOK)) 
        {
                rulesarray[22] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(USPSoftwareOK)) 
        {
                rulesarray[22] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(TesterOSReleaseLevelOK)) 
        {
                rulesarray[22] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING SITEMAP RULE. WAS the correct site map used                              */
        /***************************************************************************************/

        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#23:SiteMap Check                                  **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#23:SiteMap Check %s\n\n", PFStr(CheckSPCRule(SiteMapOK)));
                fprintf(stdout,  "   RULE#23:Standard Map  %s\n\n", PFStr(CheckSPCRule(HandlerSiteMapCheck)));
        }

        if (CheckSPCRuleImplemented(HandlerSiteMapCapability) || CheckSPCRuleImplemented(HandlerSiteMapCheck) ||
            CheckSPCRuleImplemented(SiteMapOK) || CheckSPCRuleImplemented(UnverifiedSiteTested) ||
            CheckSPCRuleImplemented(VerifiedSiteDisabled) || CheckSPCRuleImplemented(AllSitesEnabled))
        {
          rulesimplemented[23] = TRUE;
        }

        if (!CheckSPCRule(HandlerSiteMapCapability)) 
        {
                rulesarray[23] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(HandlerSiteMapCheck)) 
        {
                rulesarray[23] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(SiteMapOK)) 
        {
                rulesarray[23] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(UnverifiedSiteTested)) 
        {
                rulesarray[23] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(VerifiedSiteDisabled)) 
        {
                rulesarray[23] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(AllSitesEnabled)) 
        {
                rulesarray[23] = FALSE;
                run100percentretest = TRUE;
        }


        /***************************************************************************************/
        /*** CHECKING Correlation LockoutRULE.                                                 */
        /***************************************************************************************/

        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#24:CorrelationLockout Check                       **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#24:CorrelationLockout Check %s\n\n", PFStr(CheckSPCRule(CorrelationLockoutOK)));
        }

        if (CheckSPCRuleImplemented(CorrelationLockoutOK))
        {
          rulesimplemented[24] = TRUE;
        }

        if (!CheckSPCRule(CorrelationLockoutOK)) 
        {
                rulesarray[24] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING DeviceID RULE.                                                           */
        /***************************************************************************************/

        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#25:DeviceID Check                                 **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#25:DeviceID Check %s\n\n", PFStr(CheckSPCRule(DeviceIDCheck)));
        }

        if (CheckSPCRuleImplemented(DeviceIDCheck))
        {
          rulesimplemented[25] = TRUE;
        }

        if (!CheckSPCRule(DeviceIDCheck)) 
        {
                rulesarray[25] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING IntegrityTest RULE. IF UNITS FAILED THE IntegrityTest IN HIGHER QUANTITY**/
        /*** THAN ALLOWED BY KPARM, RULE WILL FAIL                                            **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#26:Checking for any unit that failed IntegrityTest**\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#26:IntegrityTest %s\n\n", PFStr(CheckSPCRule(IntegrityTest)));
        }

        if (CheckSPCRuleImplemented(IntegrityTest))
        {
          rulesimplemented[26] = TRUE;
        }

        if (!CheckSPCRule(IntegrityTest))  
        {
                rulesarray[26] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HardBins vs KPARMS RULE.                                                **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#27:Checking for any GOOD Bin and KPARM mismatch   **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#27:GoodHardBin Check %s\n\n", PFStr(CheckSPCRule(GoodHardBinCheck)));
        }

        if (CheckSPCRuleImplemented(GoodHardBinCheck))
        {
          rulesimplemented[27] = TRUE;
        }

        if (!CheckSPCRule(GoodHardBinCheck))  
        {
                rulesarray[27] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HANDLER SORT COUNTS.                                                    **/
        /***************************************************************************************/
/*        int totalsorted = EndHandlerSortCount;
        int untestedatsort = EndHandlerUntestedCount;
        FinalHandlerCount = totalsorted - untestedatsort;
        int matchlimit = CurrHandler->GetMaxHandlerRule28MissingUnitsAllowed();
        if ((FinalHandlerCount <= TotalPartsTested) && (FinalHandlerCount >= (TotalPartsTested-matchlimit)))
                PassSPCRule(HandlerSortTotalCountCheck);
        else
        {
                FailSPCRule(HandlerSortTotalCountCheck, "Total Tested: Tstr=%d Sorted=%d Untested=%d", TotalPartsTested, totalsorted, untestedatsort);
                rulesarray[28] = FALSE;
                run100percentretest = TRUE;
        }
*/

        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#28:Checking for Handler Sort Count match          **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#28:HandlerSortCount Check %s\n\n", PFStr(CheckSPCRule(HandlerSortBinCountCheck)));
        }

        if (CheckSPCRuleImplemented(HandlerSortBinCountCheck) || CheckSPCRuleImplemented(HandlerSortTotalCountCheck))
        {
          rulesimplemented[28] = TRUE;
        }

        if (!CheckSPCRule(HandlerSortBinCountCheck))  
        {
                rulesarray[28] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(HandlerSortTotalCountCheck))  
        {
                rulesarray[28] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING InlineRetest RULE.                                                      **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#29:Checking any unit that failed Inline Retest    **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#29:InlineRetestCheck %s\n\n", PFStr(CheckSPCRule(InlineRetestCheck)));
        }

        if (CheckSPCRuleImplemented(InlineRetestCheck))
        {
          rulesimplemented[29] = TRUE;
        }

        if (!CheckSPCRule(InlineRetestCheck))  
        {
                rulesarray[29] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING LoadBoardCheck RULES                                                    **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#30:Checking for violation of LoadBoard rules      **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#30:LoadBoard Rules %s\n\n", PFStr(CheckSPCRule(LegalLoadBoardID)));
        }

        if (CheckSPCRuleImplemented(LegalLoadBoardID) || CheckSPCRuleImplemented(SameLoadBoardDuringLot) ||
            CheckSPCRuleImplemented(SameLoadBoardForSVC))
        {
          rulesimplemented[30] = TRUE;
        }

        if (!CheckSPCRule(LegalLoadBoardID))  
        {
                rulesarray[30] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(SameLoadBoardDuringLot))  
        {
                rulesarray[30] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(SameLoadBoardForSVC))  
        {
                rulesarray[30] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING DifferentSiteBinCheck RULE. EXPECT DIFFERENT BINS BY SITE FOR AT LEAST  **/
        /*** SOME INSERTIONS                                                                  **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#31:Checking that some insertions had different BIN**\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#31:DifferentSiteBinsCheck %s\n\n", PFStr(CheckSPCRule(DifferentSiteBinsCheck)));
        }

        if (CheckSPCRuleImplemented(DifferentSiteBinsCheck))
        {
          rulesimplemented[31] = TRUE;
        }

        if (!CheckSPCRule(DifferentSiteBinsCheck))  
        {
                rulesarray[31] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING MaximumLostUnits RULE. IF LOST UNITS EXCEED MAX COUNT, RULE WILL FAIL   **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#32:Checking Maximum Lost Units Rule**\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#32:MaximumLostUnits %s\n\n", PFStr(CheckSPCRule(MaximumLostUnits)));
        }

        if (CheckSPCRuleImplemented(MaximumLostUnits))
        {
          rulesimplemented[32] = TRUE;
        }

        if (!CheckSPCRule(MaximumLostUnits))  
        {
                rulesarray[32] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING HandlerSecurityLevel RULE.                                              **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#33:Checking for illegal Handler Security level    **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#33:HandlerSecurityLevelCheck %s\n\n", PFStr(CheckSPCRule(HandlerSecurityLevelCheck)));
        }

        if (CheckSPCRuleImplemented(HandlerSecurityLevelCheck))
        {
          rulesimplemented[33] = TRUE;
        }

        if (!CheckSPCRule(HandlerSecurityLevelCheck))  
        {
                rulesarray[33] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING AutoZ RULE. WCSP only, AutoZ is required to pass                        **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#34:Checking for AutoZ PASS**\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#34:AutoZFail %s\n\n", PFStr(CheckSPCRule(AutoZFail)));
        }

        if (CheckSPCRuleImplemented(AutoZFail))
        {
          rulesimplemented[34] = TRUE;
        }

        if (!CheckSPCRule(AutoZFail))  
        {
                rulesarray[34] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING WCSPXYAndBinCheck                                                       **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#35:Checking for WCSP XY and BIN matching to TW    **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#35:WCSPXYAndBinCheck %s\n\n", PFStr(CheckSPCRule(WCSPXYAndBinCheck)));
        }

        if (CheckSPCRuleImplemented(WCSPXYAndBinCheck))
        {
          rulesimplemented[35] = TRUE;
        }

        if (!CheckSPCRule(WCSPXYAndBinCheck))  
        {
                rulesarray[35] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING OpenLot RULE. IF UNITS WERE TESTED WITHOUT A LOT OPEN, RULE WILL FAIL   **/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#36:Checking for anyy unit tested without OpenLot  **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#36:TestUnitsWithoutOpenLot %s\n\n", PFStr(CheckSPCRule(TestUnitsWithoutOpenLot)));
        }

        if (CheckSPCRuleImplemented(TestUnitsWithoutOpenLot))
        {
          rulesimplemented[36] = TRUE;
        }

        if (!CheckSPCRule(TestUnitsWithoutOpenLot))  
        {
                rulesarray[36] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING Host Clock RULE. IF TIME IS WRONG ON TESTER, FAIL                      ***/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#37:Checking for correct host time on computer  **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#37:Check Host Time %s\n\n", PFStr(CheckSPCRule(TestUnitsWithoutOpenLot)));
        }

        if (CheckSPCRuleImplemented(TesterHostTimeOK) || CheckSPCRuleImplemented(TestWareHostTimeOK))
        {
          rulesimplemented[37] = TRUE;
        }

        if (!CheckSPCRule(TesterHostTimeOK))  
        {
                rulesarray[37] = FALSE;
                run100percentretest = TRUE;
        }
        if (!CheckSPCRule(TestWareHostTimeOK))  
        {
                rulesarray[37] = FALSE;
                run100percentretest = TRUE;
        }

        /***************************************************************************************/
        /*** CHECKING TesterConfig RULE.                                                     ***/
        /***************************************************************************************/
        if (TIScreenPrint)  
        {
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "** RULE#38:Checking ACTUAL vs REQUIRED tester config       **\n");
                fprintf(stdout,  "************************************************************\n");
                fprintf(stdout,  "   RULE#36:TestUnitsWithoutOpenLot %s\n\n", PFStr(CheckSPCRule(TesterConfigMatchRequirement)));
        }

        if (CheckSPCRuleImplemented(TesterConfigMatchRequirement))
        {
          rulesimplemented[38] = TRUE;
        }

        if (!CheckSPCRule(TesterConfigMatchRequirement))  
        {
                rulesarray[38] = FALSE;
                run100percentretest = TRUE;
        }



        /***************************************************************************************/
        /***                      PRINT SPC HISTORY FILE OF SMS LOT                           **/
        /***************************************************************************************/


        FILE *fp;
        char datetime[128];
        char rulestr[80]= "\0";
        time_t tt = time(0);

        TWSPCStatus = TRUE;
        for (loop=1; loop <= MAXRULE; loop++) 
        {
           if (rulesarray[loop])  
           {
             strcat(rulestr, "0");
             strcat(TWSPCFlag, "0");
           }
           else
           {
             strcat(rulestr, "1");        // failed 
             strcat(TWSPCFlag, "1");      // failed
             TWSPCStatus = FALSE;                        // failed for testware
           }
           if (rulesimplemented[loop])
           {
             strcat(TWSPCRulesEnabled, "1");
           }
           else
           {
             strcat(TWSPCRulesEnabled, "0");
           }
        }
        fp = fopen(SPCVerificationFile, "r");
        if (fp)
          {  char spcoutfile[256];
             fscanf(fp, "%s", spcoutfile);
             fclose(fp);

             TWSPCUsed = TRUE;  // test spc enabled for this lot for testware
             strftime(datetime, DATETIME_BUF_SIZE, "%H:%M %d %b", localtime(&tt));
             char outstr[DFLT_BUF_SIZE+HANDLERSTRSIZE];
             sprintf(outstr, "%-7s %-12.12s %-12.12s %-6.6s %-11.11s %12.12s %5d %5d %2d %4d %5d %5d %1d %1d %2d %2d %4d %3d %5.5s ",
                              TISMS370Lot.ptr(), TIDeviceType, TITestType, TIOperatorName.ptr(), TesterName, 
                              datetime, TIUTT, uttmatchfirstpass, RetestAttempt, retestutt, 
                              FinalHandlerCount, TotalPartsTested, HandlerChucksEnabledStart, HandlerChucksEnabledStop, 
                              HandlerTimeOutCount, HandlerMenuEntered,
                              HandlerDiagnosticsCount,  MotorDiagnosticsCount,
                              jamcode);

             strcat(outstr, rulestr);
             char allbincountstr[HANDLERSTRSIZE];
             sprintf(allbincountstr, " %5d %5d", totalfirstpassgoodparts, totalretestgoodparts);
             char bincountstr[HANDLERSTRSIZE] = {'\0'};
             for( hardbinindex= 1; hardbinindex <= MAXHARDBIN; hardbinindex ++) 
                {
                        if (hardbinarray[hardbinindex])
                        { 
                                sprintf(bincountstr, " %5d %5d", testercount[hardbinindex], operatoranswers[hardbinindex]);
                                if ((int) (strlen(allbincountstr)+strlen(bincountstr)) <= HANDLERSTRSIZE)
                                {
                                  strcat(allbincountstr, bincountstr);
                                }
                                else
                                {
                                  LogSPCRuleFail(0, "BinString too long. Truncated : %s", bincountstr);
                                }
                        }
                }
             strcat(outstr, allbincountstr);

             char endofstring[128];
             sprintf(endofstring, " %-4s %-5.5s %-5.5s %-12.12s %-12.12s", 
                                  STR_SPC_RULES_REV, MakeSPCTIHandlerID(TIHandlerID), TIHandlerSWRev, 
                                  LoadBoardIDStart, LoadBoardIDStop);

             strcat(outstr, endofstring);

             WriteTIFile(spcoutfile, "a", outstr, NOROLLOVER);
          }
        else
          fprintf(stdout,  "WARNING - File Access failed for SPC file %s\n", SPCVerificationFile);

        // Update RESCREEN_BINS if AutoAdjustQuantity is non-zero
        if (AutoAdjustQuantity > 0)
        {
          char binstring[DFLT_BUF_SIZE]= {'\0'};
          GetRescreenValues(binstring);
          SetEnvisionParam("RESCREEN_BINS.Typ.TIGlobalTypes", binstring);
        }


        char spcparm[100];
        SetEnvisionParam("SPCFLG.Typ.TIGlobalTypes", TWSPCFlag);
        SetEnvisionParam("SPCRULE.Typ.TIGlobalTypes", TWSPCRulesEnabled);
        strftime(datetime, DATETIME_BUF_SIZE, "%m/%d/%Y_%H.%M.%S", localtime(&tt));
        SetEnvisionParam("SPC_DTTM.Typ.TIGlobalTypes", datetime);
        sprintf(spcparm, "%d", uttmatchfirstpass);
        SetEnvisionParam("UTT_MATCH_FIRST_PASS.Typ.TIGlobalTypes", spcparm);
        sprintf(spcparm, "%d", RetestAttempt);
        SetEnvisionParam("RETEST_ATTEMPT.Typ.TIGlobalTypes", spcparm);
        sprintf(spcparm, "%d", retestutt);
        SetEnvisionParam("RETEST_UTT.Typ.TIGlobalTypes", spcparm);
        sprintf(spcparm, "%d", AutoAdjustQuantity);
        SetEnvisionParam("RETEST_AUTOADJUST.Typ.TIGlobalTypes", spcparm);
        sprintf(spcparm, "%d", FinalHandlerCount);
        SetEnvisionParam("FINAL_HANDLER_COUNT.Typ.TIGlobalTypes", spcparm);
        sprintf(spcparm, "%d", TotalPartsTested);
        SetEnvisionParam("TOTAL_PARTS_TESTED.Typ.TIGlobalTypes", spcparm);
        sprintf(spcparm, "%d", HandlerChucksEnabledStart);
        SetEnvisionParam("HNDLR_CHUCKS_ENABLED_START.Typ.TIGlobalTypes", spcparm);
        sprintf(spcparm, "%d", HandlerChucksEnabledStop);
        SetEnvisionParam("HNDLR_CHUCKS_ENABLED_STOP.Typ.TIGlobalTypes", spcparm);
        sprintf(spcparm, "%d", HandlerTimeOutCount);
        SetEnvisionParam("HNDLR_TIMEOUT_COUNT.Typ.TIGlobalTypes", spcparm);
        sprintf(spcparm, "%d", HandlerMenuEntered);
        SetEnvisionParam("HNDLR_MENU_ENTERED.Typ.TIGlobalTypes", spcparm);
        sprintf(spcparm, "%d", HandlerDiagnosticsCount);
        SetEnvisionParam("HNDLR_DIAGNOSTICS_COUNT.Typ.TIGlobalTypes", spcparm);
        sprintf(spcparm, "%d", MotorDiagnosticsCount);
        SetEnvisionParam("MOTOR_DIAGNOSTICS_COUNT.Typ.TIGlobalTypes", spcparm);
        SetEnvisionParam("HNDLR_JAM_CODE.Typ.TIGlobalTypes", jamcode);
        sprintf(spcparm, "%d", totalfirstpassgoodparts);
        SetEnvisionParam("FIRST_GOOD_TESTER_COUNT.Typ.TIGlobalTypes", spcparm);
        sprintf(spcparm, "%d", totalretestgoodparts);
        SetEnvisionParam("RETEST_GOOD_TESTER_COUNT.Typ.TIGlobalTypes", "");
        if (hardbinarray[1]) 
        {
          sprintf(spcparm, "%d", testercount[1]);
          SetEnvisionParam("TESTER_GOOD_BIN1.Typ.TIGlobalTypes", "");
          sprintf(spcparm, "%d", operatoranswers[1]);
          SetEnvisionParam("OPER_GOOD_BIN1.Typ.TIGlobalTypes", "");
        }
        if (hardbinarray[1]) 
        {
          sprintf(spcparm, "%d", testercount[2]);
          SetEnvisionParam("TESTER_GOOD_BIN2.Typ.TIGlobalTypes", "");
          sprintf(spcparm, "%d", operatoranswers[2]);
          SetEnvisionParam("OPER_GOOD_BIN2.Typ.TIGlobalTypes", "");
        }
        if (hardbinarray[3]) 
        {
          sprintf(spcparm, "%d", testercount[3]);
          SetEnvisionParam("TESTER_GOOD_BIN3.Typ.TIGlobalTypes", "");
          sprintf(spcparm, "%d", operatoranswers[3]);
          SetEnvisionParam("OPER_GOOD_BIN3.Typ.TIGlobalTypes", "");
        }
        if (hardbinarray[4]) 
        {
          sprintf(spcparm, "%d", testercount[4]);
          SetEnvisionParam("TESTER_GOOD_BIN4.Typ.TIGlobalTypes", "");
          sprintf(spcparm, "%d", operatoranswers[4]);
          SetEnvisionParam("OPER_GOOD_BIN4.Typ.TIGlobalTypes", "");
        }
        if (hardbinarray[5]) 
        {
          sprintf(spcparm, "%d", testercount[5]);
          SetEnvisionParam("TESTER_GOOD_BIN5.Typ.TIGlobalTypes", "");
          sprintf(spcparm, "%d", operatoranswers[5]);
          SetEnvisionParam("OPER_GOOD_BIN5.Typ.TIGlobalTypes", "");
        }
        if (hardbinarray[6]) 
        {
          sprintf(spcparm, "%d", testercount[6]);
          SetEnvisionParam("TESTER_GOOD_BIN6.Typ.TIGlobalTypes", "");
          sprintf(spcparm, "%d", operatoranswers[6]);
          SetEnvisionParam("OPER_GOOD_BIN6.Typ.TIGlobalTypes", "");
        }
        SetEnvisionParam("LBID_STOP.Typ.TIGlobalTypes", LoadBoardIDStop);

        if (run100percentretest) 
        {
                SPCresult = FALSE;
                SetEnvisionParam("SPC_STATUS.Typ.TIGlobalTypes", "FAIL");
                menubuf <<  "\n\n\n\n" << STR_WARNING_BANNER << STR_BADLOT_BANNER
                        <<  "LOT NUMBER " <<  TISMS370Lot.ptr() << "\n"
                        <<  "REVISION OF SPC RULES PROGRAM IS " << STR_SPC_RULES_REV << "\n"
                        <<  "If QA Lot Accept Certification Work Center is next process step on PTSS:\n"
                        <<  "                  LOT NEEDS TO BE 100%% RETESTED.\n"
                        <<  "\n"
                        <<  "Please mark the PTSS work center with the following rules that failed: \n";
                for( loop=1; loop <= MAXRULE; loop ++) 
                        if (!(rulesarray[loop]))  { menubuf << "Rule Number " << loop << " Failed\n"; }
                menubuf <<  "Press <ENTER> when complete\n";
        }

        else if (!run100percentretest)  
        {
                        SPCresult = TRUE;
                        SetEnvisionParam("SPC_STATUS.Typ.TIGlobalTypes", "PASS");
                        menubuf << "\n\n\n" << STR_GOODLOT_BANNER
                                <<  "LOT NUMBER " << TISMS370Lot.ptr() << "\n"
                                <<  "REVISION OF SPC RULES PROGRAM IS " << STR_SPC_RULES_REV << "\n"
                                <<  "If next work center is QA Lot Accept Certification step:\n"
                                <<  " 1. Answer QA Lot Accept Certification Questions on PTSS.\n"
                                <<  " 2. Follow instructions about which work center to skip.\n"
                                <<  " 3. If you have any questions get the testfloor supervisor.\n"
                                <<  "Press <ENTER> when complete\n";
        }


        /***************************************************************************************/
        /***                      LOG STATUS OF NoTouchRule                                  ***/
        /***************************************************************************************/

        SetEnvisionParam("NoTouchFlag.Typ.TIGlobalTypes", NoTouchSPCRules->GetNoTouchStatusString());
        SetEnvisionParam("NoTouchStatus.Typ.TIGlobalTypes", NoTouchSPCRules->GetStatusNoTouchRules(TRUE) ? "PASS" : "FAIL");

        TestWareEndSegment(lcestr);
        AskStrTimed(menubuf);
        fprintf(stdout, "\n\n\n    LOT HARDBIBN SUMMARY    \n\n\n");
        for (hardbinindex= 1; hardbinindex <= MAXHARDBIN; hardbinindex ++) 
        {
          if (LotSummaryHardBins[hardbinindex] > 0)
          {
            fprintf(stdout, "          BIN%d   Count is %6d\n", hardbinindex, LotSummaryHardBins[hardbinindex]);
          }
        }

        return SPCresult;
}


void RunTimeSPCRuleCheck()
{
  char failrulelist[1000];
  *failrulelist= '\0';
  if (!CheckSPCRule(EngineeringToolsCheck) || !CheckSPCRule(ProgramVerifyCheck) ||
      !CheckSPCRule(EngineeringMenuCheck) || !CheckSPCRule(ProgramModificationCheck) || 
      !CheckSPCRule(ProgramUpdateCheck))
    strcat(failrulelist, " #1");
  if (!CheckSPCRule(HandlerAutomationType) || !CheckSPCRule(HandlerCheckType))
    strcat(failrulelist, " #2");
  if (!CheckSPCRule(HandlerCommunicationType))
    strcat(failrulelist, " #3");
  if (!CheckSPCRule(HandlerTempSetting))
    strcat(failrulelist, " #4");
  if (!CheckSPCRule(HandlerGuardBandSetting))
    strcat(failrulelist, " #5");
  if (!CheckSPCRule(HandlerSoakTimeSetting))
    strcat(failrulelist, " #6");
  if (!CheckSPCRule(HandlerReprobeSetting))
    strcat(failrulelist, " #7");
  if (!CheckSPCRule(HandlerJamCore))
    strcat(failrulelist, " #8");
  if (!CheckSPCRule(HandlerJamOutput))
    strcat(failrulelist, " #9");
  if (!CheckSPCRule(UTTMatch))
    strcat(failrulelist, " #12");
  if (!CheckSPCRule(SiteToSiteTest))
    strcat(failrulelist, " #13");
  if (!CheckSPCRule(LoadTimeBoardCheck))
    strcat(failrulelist, " #14");
  if (!CheckSPCRule(RunTimeBoardCheck))
    strcat(failrulelist, " #15");
  if (!CheckSPCRule(LoadTimeMiniDiags))
    strcat(failrulelist, " #17");
  if (!CheckSPCRule(RunTimeMiniDiags))
    strcat(failrulelist, " #18");
  if (!CheckSPCRule(RetestCheck))
    strcat(failrulelist, " #20");
  if (!CheckSPCRule(HandlerEmptyRetest))
    strcat(failrulelist, " #21");
  if (!CheckSPCRule(TesterCalOK))
    strcat(failrulelist, " #22");
  if (!CheckSPCRule(SiteMapOK))
    strcat(failrulelist, " #23");
  if (!CheckSPCRule(IntegrityTest))
    strcat(failrulelist, " #26");


 if (SPCRulesEnabled && (*failrulelist != '\0'))
 {
   fprintf(stdout, "\n\nWARNING: TestSPC Rule(s) %s have FAILED. This lot will FAIL TestSPC Rules at EndOfLot.\n\n\n", failrulelist);
 }
}
