
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : SPC.cxx                
        VERSION NO.     : 1.277
        FILE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 10/27/12 17:17:32
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.SPC.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  SPC.cxx                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/10/00    First releae of SPC                  ***/
/***        1.2     10/15/00    Change hostname to TesterName        ***/
/***        1.3     10/15/00    Update BuildFileNameString           ***/
/***        1.4     10/16/00    Change deviceprogram to char from zst***/
/***  dvo   1.5     10/19/00    Delete TWLotReq variables            ***/
/***  dvo   1.6     12/17/00    Move BuildFileNameString to TIFileIO ***/
/***  dvo   1.7     01/16/01    Move CheckSegmentsForModifications   ***/
/***                            here from OEE.cxx                    ***/
/***  dvo   1.8     03/14/01    Remove BuildHandlerBinMap            ***/
/***  dvo   1.9     03/14/01    Fix bug in HandlerIDCheck loop;      ***/
/***                            TesterCheckSPC; comment routines     ***/
/***                            SegmentReplace, ProgramModification  ***/
/***                            in ProgramCheckSPC for now           ***/
/***  dvo   1.10    03/14/01    Debug SPCRulesEnabling               ***/
/***  dvo   1.11    03/16/01    Make ProgramVerify rule tolerant of  ***/
/***                            .eva or no .eva                      ***/
/***  dvo   1.12    03/29/01    Eliminate c compile warning          ***/
/***  dvo   1.13    06/07/01    Add DeltaSummit support              ***/
/***  dvo   1.14    09/28/01    Short-term fix to prevent SPC rules  ***/
/***                            running in simulation or with TWAC   ***/
/***  dvo   1.15    10/09/01    Put HandlerInsert after Retract      ***/
/***  dvo   1.16    11/25/01    Fix output of Handler temp mismatch  ***/
/***  dvo   1.17    02/05/02    Use HANDLERSTRSIZE for HandlerQuery  ***/
/***  dvo   1.18    05/20/02    Change HANDLERTEMPGUARD to 5 DegC    ***/
/***  dvo   1.19    05/27/02    Turn on a lot of SPC code            ***/
/***  dvo   1.20    06/13/02    SPC I/O cleanup, implement more OEE  ***/
/***                            statements, implement SummaryBinGet  ***/
/***  dvo   1.21    06/16/02    Lots of SPC debug. Now all rules will***/
/***                            pass at end of lot, though some are  ***/
/***                            ignored now                          ***/
/***  dvo   1.22    06/24/02    Fix several bugs in calls to various ***/
/***                            HandlerCheck routines (missing       ***/
/***                            parens); Debug ProgramVerifyCheck    ***/
/***  dvo   1.23    08/04/02    Remove TotalPartsTested debug output ***/
/***                            and other extraneous debug printfs   ***/
/***  dvo   1.24    09/02/02    Fix bug where program crashes if     ***/
/***                            Program name entered is blank; Add   ***/
/***  dvo   1.25    09/11/02    Implement SPC Rescreen routines      ***/
/***                            HandlerJamCheckSPC/HandlerDoorsCheck ***/
/***  dvo   1.26    11/04/02    Correct hardbin loops to MAXHARDBIN  ***/
/***  wbb   1.27    11/28/02    Moved Core/OUtput jam checking to    ***/
/***                            HandlerCheckSPCJamFail               ***/
/***  dvo   1.28    01/30/03    Add SummaryBinGetArray to speed up   ***/
/***                            SummaryBin checks                    ***/
/***  dvo   1.29    02/03/03    Use new STD/SPD ExtIntfCommands to   ***/
/***                            stop handler polling during midlot   ***/
/***                            MiniDiags.                           ***/
/***  dvo   1.30    02/10/03    Change summbinarray to SummaryBinType***/
/***  dvo   1.31    02/12/03    Use SPD/STD to stop polling when     ***/
/***                            HandlerBinCheckSPC fails during test ***/
/***  dvo   1.32    02/19/03    Move TESTING_END events from SPC.cxx ***/
/***                            to TIHandler.cxx @SPD call           ***/
/***  dvo   1.33    02/27/03    Eliminate bogus arguments from       ***/
/***                            EndSegment, add string argument to   ***/
/***                            HandlerGetHandlerStatus              ***/
/***  dvo   1.34    03/02/03    Enable MidLot to get immediate UTT   ***/
/***                            too big fail, clean up MidLot bugs   ***/
/***  dvo   1.35    03/07/03    Add StopPollingForStdprogram         ***/
/***  dvo   1.36    03/15/03    Fix MidLot to run with multisite     ***/
/***  dvo   1.37    03/29/03    Add program names to ProgramVerify   ***/
/***                            rule fail output to logfile          ***/
/***  dvo   1.38    05/28/03    Use AskStrTimed for SPCRule Fails    ***/
/***  wbb   1.39    06/25/03    Don't do HandlerID check on summit   ***/
/***  wbb   1.40    06/27/03    Fix no handlerid on summit           ***/
/***  wbb   1.41    06/29/03    Add more unavail features on summit  ***/
/***  wbb   1.42    07/23/03    Counts do not work for summit        ***/
/***  dvo   1.43    08/01/03    Fix duplicate code 18 OEE data       ***/
/***  dvo   1.44    09/07/03    Add fail type to MidLot testerprofile***/
/***  dvo   1.45    09/09/03    Add temp to SPC Temp check rule log  ***/
/***  dvo   1.46    12/14/03    Update WaitForHandler to run with all***/
/***                            handler types                        ***/
/***  dvo   1.47    12/31/03    Do MiniDiags and BoardCheck for Probe***/
/***                            ProductionLots and all Program Loads ***/
/***  dvo   1.48    01/23/04    Change behavior of WaitForHandler to ***/
/***                            avoid midlot hangs when Retract fails***/
/***  dvo   1.49    01/23/04    Add SimulationMode to BuildFileName  ***/
/***  dvo   1.50    01/24/04    Do not run MiniDiags or BoardCheck   ***/
/***                            in Simulation                        ***/
/***  dvo   1.51    02/11/04    Add retries to WaitForHandler to     ***/
/***                            recover from communication errors;   ***/
/***                            If recovery fails, provide manual    ***/
/***                            retract instructions                 ***/
/***  dvo   1.52    02/14/04    Change REV strings to StdProgRev     ***/
/***  msh   1.53    02/17/04    Added escape from StartOfLot board   ***/
/***                            check fail loop.                     ***/
/***  dvo   1.54    02/25/04    Add option in BoardCheck routine to  ***/
/***                            ignore fail and continue if TILotType***/
/***                            is EngineeringLot                    ***/
/***  wbb   1.55    02/27/04    Update for Summit handler TestSPC    ***/
/***  wbb   1.56    03/05/04    set SimulationMode                   ***/
/***  wbb   1.57    03/05/04    SimulationMode to be set elsewhere   ***/
/***  dvo   1.58    03/05/04    Replace SimulationMode with either   ***/
/***                            OnHardware or OnSimulator functions  ***/
/***  dvo   1.59    03/10/04    Send strings for MidLotFails         ***/
/***  dvo   1.60    03/15/04    Change BoardCheck exit to SUCCESS    ***/
/***                            to avoid restart_tester in tpfusion  ***/
/***  dvo   1.61    04/06/04    Use StartPollingForStdprogram in     ***/
/***                            place of HandlerSet(@STD)            ***/
/***  dvo   1.62    04/07/03    Fix BoardCheck code to avoid OEE bugs***/
/***  wbb   1.63    04/07/03    Add HandlerHasNoParts. Execute jam   ***/
/***                            check only if the rule has not failed***/
/***  dvo   1.64    04/20/04    Add lotinfocontrol to RetestCheck    ***/
/***  dvo   1.65    05/04/04    Add check for EngineeringTools to    ***/
/***                            rule 1 checks                        ***/
/***  dvo   1.66    05/06/04    Add LOT_CLOSE messages               ***/
/***  dvo   1.67    05/14/04    Send rescreen UTT to test program    ***/
/***  dvo   1.68    05/14/04    Move TestWareNewSegment after UTT    ***/
/***                            update                               ***/
/***  dvo   1.69    05/21/04    All exits through DeleteAndExit      ***/
/***  dvo   1.70    04/06/02    Turn off MiniDiags                   ***/
/***  dvo   1.71    06/08/04    Fix UTT rule to be +0%               ***/
/***  dvo   1.72    06/08/04    Do count check every 50 units        ***/
/***  dvo   1.73    06/08/04    Add spcendlot arg to EndSegment to   ***/
/***                            support correct timing for SPC_STATUS***/
/***  dvo   1.74    06/09/04    Make programname cmp case insensitive***/
/***  dvo   1.75    06/10/04    Add ABORT support to SPCRulesEndLot; ***/
/***                            Do TestWareNewSegment outside of     ***/
/***                            RetestCheckRoutine                   ***/
/***  dvo   1.76    06/24/04    Remove StopPollingForStdprogram from ***/
/***                            HandlerJamCheckSPC                   ***/
/***  dvo   1.77    06/24/04    Remove polling start command from    ***/
/***                            HandlerJamCheckSPC                   ***/
/***  dvo   1.78    06/25/04    Change Yokogawa_HS2040_RS232 soak    ***/
/***                            time to 90s                          ***/
/***  dvo   1.79    07/25/04    Fix % to %% in fprint statements     ***/
/***  dvo   1.80    07/27/04    Use StartPollingForStdprogram instead***/
/***                            of @STD in HandlerBinCheckSPC        ***/
/***  dvo   1.81    07/27/04    Add else in SPCRulesMidLot to clean  ***/
/***                            up code                              ***/
/***  dvo   1.82    08/21/04    Initialize EngineeringToolsCheck and ***/
/***                            EngineeringMenuCheck only at program ***/
/***                            load because any engineering changes ***/
/***                            can be permanent, so lot init is a   ***/
/***                            quality risk                         ***/
/***  dvo   1.83    08/21/04    Do ProgramCheckSPC at MidLot         ***/
/***  dvo   1.84    08/22/04    Add SPCAbortLot routine              ***/
/***  dvo   1.85    08/22/04    Remove HandlerGetTotalTested from    ***/
/***                            SPCAbortLot to avoid talking to h/w  ***/
/***                            during a crash                       ***/
/***  dvo   1.86    08/28/04    Change all menus to reprint the menu ***/
/***                            after PopUpMenu                      ***/
/***  dvo   1.87    09/17/04    Add correct prompt to HandlerTempGB  ***/
/***                            and SoakTime code                    ***/
/***  dvo   1.88    09/17/04    If TIHandlerSoakTime already set from***/
/***                            lotinfo, do not use default value    ***/
/***  dvo   1.89    12/03/04    Call PrintProgramData periodically   ***/
/***  dvo   1.90    12/07/04    Correct MiniDiags execution process  ***/
/***                            to check time correctly              ***/
/***  dvo   1.91    01/17/05    Log SPCRulesEnd message to the       ***/
/***                            testerprofile file in all cases      ***/
/***  dvo   1.92    01/25/05    Move TestWareEndSegment to SPCRules  ***/
/***                            LASkipRulesCheck to send before the  ***/
/***                            prompt, and send ABORT for 0 unit lot***/
/***  dvo   1.93    03/24/05    Initialize MiniDiagsStatus variables;***/
/***                            Correct conditions for StartOfLot    ***/
/***                            MiniDiags                            ***/
/***  dvo   1.94    07/07/05    Eliminate operator prompt and wait   ***/
/***                            before automatically clearing handler***/
/***                            bins                                 ***/
/***  dvo   1.95    07/08/05    Add support to override handler temp ***/
/***                            guardband from site_config file      ***/
/***  dvo   1.96    07/31/05    Changes to support the new (Critical ***/
/***                            Jam / Door / ProductionMenu) based   ***/
/***                            TestSPC Jam rule implementation      ***/
/***  dvo   1.97    07/31/05    Do not print SPC Jam message in      ***/
/***                            non-SPC test conditions              ***/
/***  dvo   1.98    08/08/05    Modify EngineeringTools rule for     ***/
/***                            better datalogging of rule failures  ***/
/***  dvo   1.99    08/12/05    Improve MiniDiag LotStart message    ***/
/***  dvo   1.100   08/13/05    Eliminate jam number global variables***/
/***                            that caused downstream SPC fails     ***/
/***  dvo   1.101   08/13/05    Add type of SPC Jam fail to profile  ***/
/***  dvo   1.102   09/08/05    Change TestWareEndSegment to LotClose***/
/***                            ="YES" for lots with no good units   ***/
/***  dvo   1.103   09/09/05    Change default HANDLERGUARDBAND to 2 ***/
/***  wbb   1.104   11/21/05    add site map support                 ***/
/***  dvo   1.105   11/22/05    Make LASkipRulesCheck boolean and log***/
/***                            SPC result to testerprofile comments ***/
/***  dvo   1.106   12/01/05    Fix UTT Rule check to avoid enVision ***/
/***                            "Gobbling Data" problem              ***/
/***  dvo   1.107   12/01/05    Add code to stop testing and force   ***/
/***                            handler empty and lot restart if     ***/
/***                            SiteMap check fails                  ***/
/***  dvo   1.108   12/01/05    Disable SPCSiteMapCheck              ***/
/***  dvo   1.109   01/02/06    Enable SPCSiteMapCheck               ***/
/***  dvo   1.110   01/02/06    Guard SPCSiteMapCheck with boolean   ***/
/***                            SPCRulesEnabled; Turn off Handler    ***/
/***                            Polling when processing a SiteMap    ***/
/***                            failure                              ***/
/***  dvo   1.111   01/09/06    Turn off Handler Polling for entire  ***/
/***                            SiteMapCheck routine                 ***/
/***  dvo   1.112   01/16/06    Use global SiteMapNumHandlerSites    ***/
/***                            instead of local hnumsites for loop  ***/
/***                            control to prevent crash do to reinit***/
/***                            of hnumsites                         ***/
/***  dvo   1.113   01/16/06    Use the pass array to determine unit ***/
/***                            PASS/FAIL status for SPCSiteMapCheck;***/
/***                            Modify SPCSiteMapCheck to use actual ***/
/***                            site variable                        ***/
/***  dvo   1.114   01/19/06    Add HandlerCheckType; Check SPC rules***/
/***                            when lot close with 0 units happens  ***/
/***  dvo   1.115   01/19/06    Disable SPCSiteMapCheck              ***/
/***  dvo   1.116   01/20/06    Add ProgramModificationCheck; Disable***/
/***                            Rule 1 prompt for test program if in ***/
/***                            AT Lot Control                       ***/
/***  dvo   1.117   01/27/06    Correct prompts in SiteMapCheck      ***/
/***  dvo   1.118   01/31/06    Change ProgramVerifyCheck to check   ***/
/***                            only at LotStart                     ***/
/***  dvo   1.119   02/16/06    Eliminate extra "-->" in prompts;    ***/
/***                            Correct logic in ProgramVerifyCheck  ***/
/***  dvo   1.120   02/20/06    Remove the "NA" in SPCEndLot profile ***/
/***                            message to match SPC rules change in ***/
/***                            rev 1.114                            ***/
/***  dvo   1.121   02/21/06    Remove "|| progload" from SPCRule    ***/
/***                            initialization guard, was added in   ***/
/***                            debug and left in accidentally       ***/
/***  dvo   1.122   03/02/06    Put progload back in for the "else"  ***/
/***                            where it belongs                     ***/
/***  dvo   1.123   03/29/06    Change check for CE response from    ***/
/***                            isdigit to IsDutInSocketCE           ***/
/***  dvo   1.124   03/31/06    Repeat HandlerCheckEmpty instead of  ***/
/***                            failing                              ***/
/***  dvo   1.125   04/01/06    Change output in fail bin match      ***/
/***                            report to have OEE event string      ***/
/***  dvo   1.126   05/02/06    Clean up flow in SPCRulesMidLot      ***/
/***  dvo   1.127   04/26/06    Modify SPCRulesEnabling so MiniDiags ***/
/***                            and BoardCheck do not get run with   ***/
/***                            DUT in socket in Engineering/QA mode ***/
/***  dvo   1.128   04/28/06    Remove prompt before clearing Handler***/
/***                            Bins at rescreen for autorescreen    ***/
/***  dvo   1.129   04/28/06    Add HandlerCheckType for Rule 2      ***/
/***                            in HandlerCheckSPC                   ***/
/***  dvo   1.130   04/28/06    Set HandlerCheckType to true at Lot  ***/
/***                            Start PASS condition                 ***/
/***  dvo   1.131   04/29/06    Change HandlerGetTotalPartsTested    ***/
/***                            loops to send "cleared bins" state   ***/
/***                            so we know to expect an empty handler***/
/***                            string                               ***/
/***  dvo   1.132   05/12/06    Allow empty HandlerQuery response to ***/
/***                            "CE" command                         ***/
/***  dvo   1.133   05/19/06    Update for Linux                     ***/
/***  dvo   1.134   05/30/06    More updates for Linux               ***/
/***  dvo   1.135   06/19/06    Remove unneeded include of iostream.h***/
/***  dvo   1.136   06/23/06    Update and debug of SiteMapVerify on ***/
/***                            Castle handler; Add BANNER error     ***/
/***                            message when ProgramName verification***/
/***                            fails                                ***/
/***  dvo   1.137   06/27/06    Save the verified SiteMap after the  ***/
/***                            SPCSiteMapCheck passes; Verify the   ***/
/***                            map is unchanged in HandlerChekSPC by***/
/***                            adding HandlerCheckSiteMap           ***/
/***  dvo   1.138   07/04/06    Enforce SPCRules for QALot           ***/
/***  rhq   1.139   07/20/06    Correct maxsite handling bug in Site ***/
/***                            Map Verification code                ***/
/***  dvo   1.140   08/02/06    Correct bug that prevented SiteMap   ***/
/***                            check from saving current SoftBin;   ***/
/***                            Remove confusing and incorrect Site  ***/
/***                            value from Rule23 FAIL output text   ***/
/***  dvo   1.141   08/20/06    Correct logic using HandlerHasNoParts***/
/***  dvo   1.142   08/30/06    Add debug statements for the checks  ***/
/***                            that are supposed to skip MiniDiags  ***/
/***                            based on previous MiniDiags runs, but***/
/***                            are apparently not working           ***/
/***  dvo   1.143   09/01/06    Remove MiniDiags debug code and move ***/
/***                            initialization of MiniDiagsStatus to ***/
/***                            be done only at Program Load         ***/
/***  dvo   1.144   09/18/06    Add LoadTime MiniDiags and BoardCheck***/
/***                            for HandTest setups                  ***/
/***  dvo   1.145   09/19/06    Do not perform SiteMapCheck for      ***/
/***                            single-site test programs            ***/
/***  dvo   1.146   09/23/06    Tell HandlerGetTotalPartsTested to   ***/
/***                            expect 0 parts when SegmentParts     ***/
/***                            is zero at EndOfLot check            ***/
/***  dvo   1.147   10/04/06    Correct syntax error on enabledsites ***/
/***                            strlen check                         ***/
/***  dvo   1.148   10/20/06    Retry initial read of handler SiteMap***/
/***                            if the read fails, until a valid     ***/
/***                            SiteMap string is returned           ***/
/***  dvo   1.149   10/23/06    Ensure SiteMap settings on handler   ***/
/***                            are not modified during execution of ***/
/***                            AutoSiteMapVerification              ***/
/***  dvo   1.150   10/25/06    Add string to StopPollingForStdProg  ***/
/***  dvo   1.151   10/25/06    Make HandlerJamCheckSPC boolean and  ***/
/***                            return false if first-time SPC fail  ***/
/***  dvo   1.152   01/28/06    Correct HandlerJamCheckSPC return    ***/
/***                            value to be false only if one of the ***/
/***                            SPC Rules evaluated to false         ***/
/***  dvo   1.153   11/10/06    Init SiteMapSitesPreviousSoftBin for ***/
/***                            retry with NewLot to avoid false pass***/
/***                            of AutoSiteMapCheck                  ***/
/***  dvo   1.154   11/16/06    Initialize maxsite outside of "if"   ***/
/***                            in SPCSiteMapCheck                   ***/
/***  dvo   1.155   01/18/07    Improve error message when SiteMap is***/
/***                            not matching; Stop polling to do SVC0***/
/***  dvo   1.156   01/20/07    Add testinprogress to HandlerJam     ***/
/***                            Module calls to prevent polling start***/
/***                            in ProductionMenu                    ***/
/***  dvo   1.157   01/24/07    Support HandlerGuardBand from Site   ***/
/***                            Config file with max of 5 Deg-C      ***/
/***  dvo   1.158   01/27/07    Remove extraneous testerprofile START***/
/***                            message after SiteMapFail            ***/
/***  dvo   1.159   02/01/07    Add verification of legal LoadBoardID***/
/***                            and reread LoadBoardID every 100     ***/
/***                            units                                ***/
/***  dvo   1.160   02/13/07    Create and use CurrentLoadBoardID    ***/
/***                            global to avoid need to read from    ***/
/***                            test program memory at arbitrary time***/
/***  dvo   1.161   03/02/07    Add TesterProfile around prompt for  ***/
/***                            ProgramVerify                        ***/
/***  dvo   1.162   03/08/07    Change ProgramVerify time to OPERATOR***/
/***                            INPUT                                ***/
/***  dvo   1.163   04/14/07    Add information to TesterProfile for ***/
/***                            HandlerEmpty to distinguish which one***/
/***  dvo   1.164   04/14/07    More HandlerEmpty Profile cleanup    ***/
/***  dvo   1.165   04/17/07    Change Temp Check to check all zones ***/
/***                            on multizone handlers                ***/
/***  dvo   1.166   04/18/07    Move initial HandlerCheckSiteMap     ***/
/***                            after SiteMapCheckInit               ***/
/***  dvo   1.167   05/02/07    Do SiteMapVerification for nonTestSPC***/
/***                            lots; Change sequence of SiteMapInit ***/
/***                            to support doing SiteMapCheckInit    ***/
/***                            after EVX_PROGRAM_CALIBRATING_DONE   ***/
/***  dvo   1.168   05/13/07    Change SPCRulesMidLot 100 unit check ***/
/***                            to avoid output after unit 1         ***/
/***  dvo   1.169   05/31/07    Change RetestCheckRoutine to use     ***/
/***                            RescreenStartMethod for logic control***/
/***  dvo   1.170   06/01/07    Fix comparison to MANUALRESCREEN in  ***/
/***                            RetestCheckRoutine                   ***/
/***  dvo   1.171   07/06/07    Move initial ProgramVerify early in  ***/
/***                            load process                         ***/
/***  dvo   1.172   07/07/07    Change prompt to remove units for    ***/
/***                            HandTest to AskStrTimed              ***/
/***  dvo   1.173   07/10/07    Fix logic in handling ProgramVerify  ***/
/***                            at LotStart                          ***/
/***  dvo   1.174   09/03/07    Change midlot check to compare to    ***/
/***                            NumLoadedSites, not just 0           ***/
/***  dvo   1.175   10/31/07    Fix error in HandlerZeroBins loop    ***/
/***                            that caused CZ total yield retry     ***/
/***  dvo   1.176   11/08/07    Change CE to ^CE to prevent CA/CV    ***/
/***  dvo   1.177   11/08/07    Send !testinprogress to HandlerBin   ***/
/***                            CompareTester in HandlerBinCheckSPC  ***/
/***  dvo   1.178   12/27/07    Implement ProgramUpdateCheck for SPC ***/
/***                            Rule 1D (changes to executable)      ***/
/***  dvo   1.179   01/15/08    Move call to AutoCal to SPC.cxx so it***/
/***                            can be done for StartOfLot only      ***/
/***  dvo   1.180   01/28/08    Force a NewLot when MidLot SPC fails ***/
/***  dvo   1.181   05/01/08    Change NewLot to EndLot in automatic ***/
/***                            SPC fail processing MidLotFailRoutine***/
/***  dvo   1.182   05/02/08    Add Rescreen AutoAdjust              ***/
/***  dvo   1.183   05/05/08    Add endofsegment argument to function***/
/***                            HandlerCheckEmpty                    ***/
/***  dvo   1.184   05/23/08    Send SEG_END_REASON                  ***/
/***  dvo   1.185   06/16/08    Add SPCIllegalEntryPoint to fail SPC ***/
/***                            rules for for enVision entry points  ***/
/***                            that are illegal in a TestSPC        ***/
/***                            controlled program (like OVERLAY)    ***/
/***  dvo   1.186   09/03/08    Only log IllegalEntryPoint SPC fails ***/
/***                            when SPC is enabled                  ***/
/***  dvo   1.187   09/23/08    Set AutoAdjustQuantity to 0 for      ***/
/***                            segments with no auto adjust to avoid***/
/***                            carrying old segment value forward   ***/
/***  dvo   1.188   11/05/08    Add support for DataCheck TestSPC    ***/
/***                            rules                                ***/
/***  dvo   1.189   11/06/08    When DataCheck fails, wait for TW    ***/
/***                            ErrorClear before continuing to be   ***/
/***                            sure EIM is unlocked                 ***/
/***  dvo   1.190   11/17/08    Handle non-SPC fail Tdcode errors;   ***/
/***                            Change prompt for DataCheck errors   ***/
/***  dvo   1.191   12/01/08    Allow SVC to pass as soon as at least***/
/***                            one pass in each site is identified  ***/
/***  dvo   1.192   01/08/09    Use TINumLoadedSites to initialize   ***/
/***                            maxsite in SPCSiteMapCheck instead of***/
/***                            array_size                           ***/
/***  dvo   1.193   01/16/09    Guard SPCSiteMapCheckInit by variable***/
/***                            SiteMapCheckInitDone instead of using***/
/***                            SiteMapCheckInitialized; Change      ***/
/***                            AllSitesVerifiedOK to EarlySVCExitOK;***/
/***                            Call HandlerCheckSiteMapEarlyExit in ***/
/***                            EarlySVCExitOK to find handlers that ***/
/***                            support early "SVC 0"                ***/
/***  dvo   1.194   02/11/09    Loop on HandlerSetSiteMapVerifyMode  ***/
/***                            until confirmed that mode is set;    ***/
/***                            Loop on code to read active site map ***/
/***                            until a non-empty map is successfully***/
/***                            returned; Add temporary LogErrors to ***/
/***                            help debug remaining Site Map Verify ***/
/***                            issues; Use new function             ***/
/***                            HandlerClearSiteMapVerify to stop SVC***/
/***  dvo   1.195   02/17/09    Remove debug LogErrors in SVC code   ***/
/***  dvo   1.196   03/16/09    Add ReadAndCheckTestWareDataCheck;   ***/
/***                            Reset Tdcode errors for Rule 13 YIELD***/
/***                            fails for non-FIRST_PASS or non-RSF  ***/
/***                            segments; Add rollover support for   ***/
/***                            TI_apps log files                    ***/
/***  dvo   1.197   04/05/09    Use HandlerCheckSiteMapVerifyMode to ***/
/***                            prevent failure on non-Empty handler ***/
/***                            if SVC mode was set at program load  ***/
/***  dvo   1.198   04/23/09    Use serial instead of hwbin to check ***/
/***                            for populated site; Finish code to   ***/
/***                            clear TestSPC Rule 13 errors in      ***/
/***                            RETEST segments                      ***/
/***  dvo   1.199   04/23/09    Fix ClearTdcodeError; Fix case in    ***/
/***                            TestWareDataCheckSPC; Limit SVC check***/
/***                            to array_size due to the way enVision***/
/***                            loads serial[] parameter             ***/
/***  dvo   1.200   04/23/09    Move LBID reading to during Handler  ***/
/***                            Timeout heartbeats to avoid the      ***/
/***                            overhead every 100 units             ***/
/***  dvo   1.201   04/23/09    Add missing break in R13 processing  ***/
/***  dvo   1.202   04/24/09    Add missing quote mark in /bin/csh   ***/
/***  dvo   1.203   04/24/09    Finish debug and checkout of code to ***/
/***                            handle DataChecks                    ***/
/***  dvo   1.204   04/24/09    Set TIScreenType to RETEST_REJECTS in***/
/***                            Manual retest code                   ***/
/***  dvo   1.205   05/22/09    Move assignment of value to          ***/
/***                            SiteMapCheckInitialized = TRUE to    ***/
/***                            correct level of if statement;       ***/
/***                            Prevent HandlerBinCompare during     ***/
/***                            SiteMapVerify loop                   ***/
/***  dvo   1.206   02/28/10    Changes to support new HandlerDriver ***/
/***                            classes; Changes to support gravity  ***/
/***                            SiteMapVerification                  ***/
/***  dvo   1.207   03/22/10    Change SPCRules into records with    ***/
/***                            more information                     ***/
/***  dvo   1.208   04/06/10    Implement several new TestSPC rules  ***/
/***                            including Gravity Handler rules      ***/
/***  dvo   1.209   04/06/10    Updates for CorrelationLockout OEE   ***/
/***  dvo   1.210   04/15/10    Change MidLotFailRoutine to new      ***/
/***                            MidLotFailCheckRoutine; Fix MidLot   ***/
/***                            bug that caused all MidLotChecks to  ***/
/***                            fail                                 ***/
/***  dvo   1.211   04/27/10    Change Rule 20 quantity to exactly   ***/
/***                            equal instead of +0%/-2%             ***/
/***  dvo   1.212   04/28/10    Change Rule 20 quantity to exactly   ***/
/***                            equal instead of +0%/-2%             ***/
/***  dvo   1.213   06/26/10    Combine HandlerUpdateGTR/GTS into one***/
/***  dvo   1.214   07/08/10    Fix Rule 28 TotalSorted bug          ***/
/***  dvo   1.215   07/13/10    Disable Rule 28B TotalSorted for now ***/
/***  dvo   1.216   07/29/10    Implement Rules 28A (SortBinCount)   ***/
/***                            and 33 (SecurityLevel); Hooks to     ***/
/**                             allow skipping of R10; MidLot fails  ***/
/***                            cause automatic lot close with all   ***/
/***                            SPC Rules except rule 10; Update TW  ***/
/***                            reconciliation messages; Modify GT   ***/
/***                            code to fewer procedures with GTMode ***/
/***  dvo   1.217   07/30/10    Mark Rule 32 (MaximumLostUnits) as   ***/
/***                            enabled                              ***/
/***  dvo   1.218   08/01/10    Clean up SPCRule initialization code;***/
/***                            Add ProbeStartLotSPCRules            ***/
/***  dvo   1.219   08/03/10    Add missing breaks to cases in       ***/
/***                            GetGTSummary functions               ***/
/***  dvo   1.220   08/04/10    Add TdcodeWait to allow TIHandler EIM***/
/***                            to tell LoadFusion EVXA that it is   ***/
/***                            waiting on Tdcode to eliminate loop  ***/
/***                            on mon_upd from ReadAndCheckTestWare ***/
/***  dvo   1.221   08/08/10    Loosen rule on probe ProberID, non-0 ***/
/***                            only for now                         ***/
/***  dvo   1.222   08/24/10    Set SPCRule to PASS for StartOfLot   ***/
/***                            MiniDiags every time it is run to    ***/
/***                            allow retries for Probe              ***/
/***  dvo   1.223   08/25/10    Change TdcodeWait.Typ.TIGlobalTypes  ***/
/***                            to TdcodeWait.Typ in GetEnvisionParam***/
/***  dvo   1.224   08/29/10    Check isProgramLoaded before running ***/
/***                            ReadAndCheckTestWareDataCheck        ***/
/***  dvo   1.225   09/04/10    Allow Probe Production user to skip  ***/
/***                            failed LBID valid ID check for now   ***/
/***  dvo   1.226   09/04/10    Fix loadtime SiteMapVerify bug       ***/
/***  dvo   1.227   09/11/10    Change HandlerCategoryCheckSPC to use***/
/***                            MaxLegalHardBin, not MaxHandlerBin,  ***/
/***                            to stay within handler limits        ***/
/***  dvo   1.228   09/12/10    Add UpdateGTSummary; Add VR arrays   ***/
/***                            to clear functions                   ***/
/***  dvo   1.229   09/13/10    Move code to enable additional Site  ***/
/***                            Map Verification site inside the     ***/
/***                            "if current site passed" condition   ***/
/***  dvo   1.230   09/14/10    Add HandlerCheckSiteMapUnitLimit to  ***/
/***                            allow different rules to end SVC on  ***/
/***                            different handler types              ***/
/***  dvo   1.231   09/17/10    Fail SPC if HandlerSecurity is wrong ***/
/***                            at EndOfLot processing; Change name  ***/
/***                            of GetGTTotalCount to                ***/
/***                            GetGTRecategorizedTotalCount         ***/
/***  dvo   1.232   09/28/10    Fix EndLot bug where AutoAdjustQty   ***/
/***                            did not get set; Fix CheckRetestUTT  ***/
/***                            to validate against adjusted UTT     ***/
/***  dvo   1.233   10/13/10    Do not read TdcodeWait variable if   ***/
/***                            test program is running              ***/
/***  dvo   1.234   10/14/10    Rearrange SPCRule log file           ***/
/***  dvo   1.235   10/19/10    Set SPC_STATUS to FAIL for ABORT lots***/
/***  dvo   1.236   10/20/10    Change HandlerUpdateGT process to    ***/
/***                            allow checking for duplicate between ***/
/***                            GTR and GTS                          ***/
/***  dvo   1.237   10/31/10    Correct subrule set for HandlerSetup ***/
/***                            failure from HandlerCheckType to     ***/
/***                            HandlerVerifyHandlerModes            ***/
/***  dvo   1.238   11/10/10    Allow clean exit for BoardCheck fails***/
/***  dvo   1.239   11/16/10    Use stdprogram var TestInProgress to ***/
/***                            guard reading TdcodeWait instead of  ***/
/***                            isProgramRunning                     ***/
/***  dvo   1.240   01/13/11    Fix handling of the onesite variable ***/
/***                            that broke PnP SiteMapVerification   ***/
/***  dvo   1.241   02/06/11    Code and enable SPC Rules 30B and 30C***/
/***  dvo   1.242   02/16/11    Run rule 1F only at StartOfLot       ***/
/***  ags   1.243   03/07/11    Fix SiteMap check for gvty hdlrs     ***/
/***  dvo   1.244   04/06/11    One more mod for SiteMap check to    ***/
/***                            allow pass when site has exactly     ***/
/***                            SVCNUM units tested; Changes to      ***/
/***                            support NoTouchLot rules             ***/
/***  dvo   1.245   04/07/11    Disable contactor for EndOfLot       ***/
/***                            MiniDiags and BoardCheck; Remove     ***/
/***                            ProgramVerifyCheck at StartOfLot so  ***/
/***                            it is only run at ProgramLoad time   ***/
/***                            for ATLC program loads               ***/
/***  ags   1.246   04/22/11    save sitemap string at SOL           ***/
/***  dvo   1.247   05/03/11    Make SOL BoardCheck require 5 passes ***/
/***                            in a row to allow testing to start   ***/
/***  dvo   1.248   05/16/11    Immediate LotClose and FAIL if       ***/
/***                            ProgramCheckSPC fails any subrule;   ***/
/***                            Fix 5-loop StartOfLot BoardCheck bug ***/
/***                            that only looped 5 times on first try***/
/***  dvo   1.249   05/19/11    Fix repeat loop logic in BoardCheck  ***/
/***  dvo   1.250   06/23/11    Change TestSPC Rule 22A from SPC to  ***/
/***                            Cal; Add TestSPC Rules 22D, 22E, 22F,***/
/***                            22G, 23E, 23F, 37A, 37B, 38. Not all ***/
/***                            are implemented yet                  ***/
/***  dvo   1.251   06/23/11    Add check for HandlerEnabledSites at ***/
/***                            start of lot. Can be overridden by   ***/
/***                            RequireMaxSites=0 in SiteConfig      ***/
/***  dvo   1.252   06/27/11    Fix utt count in SPCRulesMidLot for  ***/
/***                            RETEST_REJECT segments               ***/
/***  dvo   1.253   06/28/11    Do not do SPC site number rules if   ***/
/***                            test program is single site          ***/
/***  dvo   1.254   07/11/11    Fix MidLot EnabledSites compare logic***/
/***  dvo   1.255   07/25/11    Eliminate -Wall compiler warnings    ***/
/***  dvo   1.256   07/27/11    Eliminate duplicate killalloptools   ***/
/***                            string                               ***/
/***  dvo   1.257   07/27/11    Turn on Tester and TestWare host     ***/
/***                            clock time TestSPC rule StartOfLot   ***/
/***  dvo   1.258   09/06/11    Allow SiteMapVerification to fail    ***/
/***                            immediately if more than one site    ***/
/***                            is added in an SVC cycle             ***/
/***  phb   1.259   09/19/11    Fix bug in TesterClockCheckSPC where ***/
/***                            an assignment should have been a     ***/
/***                            compare                              ***/
/***  dvo   1.260   10/06/11    Change ADJUST to TWADJUST            ***/
/***  dvo   1.261   10/06/11    Turn off TestSPC Rule 20B (RetestGood***/
/***                            Units)                               ***/
/***  dvo   1.262   10/16/11    Add StartOfLot override capability   ***/
/***                            for TestSPC Rule 23F                 ***/
/***  dvo   1.263   10/18/11    Do not check Rule 23F for RALC       ***/
/***  dvo   1.264   11/09/11    Change Rule 23F logging to P message ***/
/***  phb   1.265   11/11/11    Coverity Fix                         ***/
/***  dvo   1.266   03/02/12    Change array_size to currsite in     ***/
/***                            HandlerCheckSiteMapUnitLimit         ***/
/***  dvo   1.267   04/16/12    Remove Probe bypass of Legal LBID    ***/
/***                            verification                         ***/
/***  dvo   1.268   04/18/12    Do not enforce TestSPC Rule 23E in   ***/
/***                            RESCREEN_AFTER_LOT_CLOSE or          ***/
/***                            RETEST_REJECTS segments; Ignore      ***/
/***                            all DataChecks in RALC and RR modes  ***/
/***  dvo   1.269   05/01/12    Change TIUTT to checkutt in MidLot   ***/
/***                            to avoid MiniDiags on small RR segs  ***/
/***  dvo   1.270   05/12/12    Change Clock Offset rule to +/-10s   ***/
/***  dvo   1.271   06/13/12    Revert TIEngineeringLot to single    ***/
/***                            run of BoardCheck at StartOfLot      ***/
/***  phb   1.272   06/21/12    Add TIHandlerTempOffset to all       ***/
/***                            TITestTempValue statements.          ***/
/***  dvo   1.273   07/02/12    Ensure HandlerID are integers for FT ***/
/***  dvo   1.274   07/17/12    Allow decimals in HandlerID strings  ***/
/***  dvo   1.275   10/02/12    Change HandlerCheckMinSWRev and      ***/
/***                            HandlerSecurityLevelCheck rules into ***/
/***                            infinite loop at StartOfLot; Add     ***/
/***                            rule check and option to retry or    ***/
/***                            exit to SPCRulesEnabling             ***/
/***  dvo   1.276   10/04/12    Eliminate bogus SPC Fail messages at ***/
/***                            Start of Lot                         ***/
/***  dvo   1.277   10/27/12    Fix several testerprofile sequence   ***/
/***                            errors; Fix Handler Jam number logs  ***/
/***                            in spcrulefails output               ***/
/***                                                                 ***/
/***********************************************************************/

/*******************************************************************
*
*     DESCRIPTION:
*	  SPC.cxx
*
*     AUTHOR:
*     Michael S. Holman
*
*     HISTORY:    
*     1.00 - Orignal 2000.07.11
*******************************************************************/

/***    include files     ***/
#include "TIStdglobal.hxx"
#include "errno.h"
#include "SPCglobal.hxx"
#include "UserInterfaceUtilities.hxx"

#include "DataCheck.hxx"

extern const char* TIOEEHandlerTypeStrList[];
extern boolean TestInProgress;       // Test in progress indicator
extern struct SiteConfigRecord SiteConfigValues;

const char STR_WARNING_BANNER[] =
    "******************************************************************\n"
	"\n"
	"**         **  ***     ******* ***   ** ****** ***   ** ******  !!\n"
	" **   *   **  ** **    **   ** ****  **   **   ****  ** **      !!\n"
	"  ** *** **  *******   ******* ** ** **   **   ** ** ** ******  !!\n"
	"   *** ***  **    ***  **  **  **  ****   **   **  **** **  **  !!\n"
	"    *   *  **       ** **   ** **   *** ****** **   *** ******  !!\n"
	"\n"
    "******************************************************************\n";

const int MIN_LOT_NUM_LEN = 4;

const int MINIDIAGS_MIDLOT_TIME	        = 7200;     // seconds
const int SMALL_LOT                     = 1000;
const int HANDLERBINWAIT		= 200000;	// us

char* STR_YIELD_LOG_REV                = StdProgRev;
char* STR_SPCRULE_LOG_REV              = StdProgRev;

/*                                               */
/* Methods to help with AutoRescreen             */
/*                                               */

static int CurrRescreenMethod = MANUALRESCREEN;

void SetRescreenMethod(int rsm)
{
  CurrRescreenMethod = rsm;
}

int GetRescreenMethod()
{
  return CurrRescreenMethod;
}

int CalculateAutoAdjustQuantity()
{
  int aadj = 0;
  if ((RetestNumberUTT > SegmentPartsTested) && (strcmp(GetOperatorVariableValue("TWADJUST"), "0")==0) &&
      (GetRescreenMethod() != AUTORESCREEN))
  { 
    aadj = RetestNumberUTT-SegmentPartsTested;
  }
  else
  {
    aadj = 0;
  }
  return aadj;
}



void InitializeSPCRuleRecord(TISPCRuleTypes ruletype, boolean status, boolean implemented, char* name, char* number)
{
  TISPCRules[ruletype].rulestatus                = status;  // because any changes can be permanent
  TISPCRules[ruletype].ruleimplemented           = implemented;
  strncpy(TISPCRules[ruletype].rulename,          name,sizeof(TISPCRules[ruletype].rulename)-1);
  strncpy(TISPCRules[ruletype].rulenumber,        number,sizeof(TISPCRules[ruletype].rulenumber)-1);
}
void PassSPCRule(TISPCRuleTypes ruletype)
{
  TISPCRules[ruletype].rulestatus = TRUE;
}
void FailSPCRule(TISPCRuleTypes ruletype)
{
  TISPCRules[ruletype].rulestatus = FALSE;
}
void FailSPCRule(TISPCRuleTypes ruletype, const char* failstr, ...)
{
  char MsgBuf[ERROR_BUF_SIZE];
  if (failstr)
  {
    int  nPrinted=0;
    va_list argp;
    va_start(argp, failstr);
    nPrinted += vsprintf(MsgBuf, failstr, argp);
    va_end(argp);
    ASSERT(nPrinted < ERROR_BUF_SIZE);
    }
    else { failstr = ""; }
  TISPCRules[ruletype].rulestatus = FALSE;
  LogSPCRuleFail(TISPCRules[ruletype].rulenumber, MsgBuf);
}
boolean CheckSPCRule(TISPCRuleTypes ruletype)
{
  if (TISPCRules[ruletype].ruleimplemented)
    return TISPCRules[ruletype].rulestatus;
  else
    return TRUE;
}
boolean CheckSPCRuleImplemented(TISPCRuleTypes ruletype)
{
  return TISPCRules[ruletype].ruleimplemented;
}

void InitializeAllSPCRuleRecords()
{
//
//                        RULENAME               INITSATE  IMPLEMENTED  NAMESTRING           NUMBERSTRING
//
  InitializeSPCRuleRecord(ProgramVerifyCheck,          TRUE,  TRUE,     "ProgramVerifyCheck",          "1A");
  InitializeSPCRuleRecord(ProgramModificationCheck,    TRUE,  TRUE,     "ProgramModificationCheck",    "1B");
  InitializeSPCRuleRecord(EngineeringToolsCheck,       TRUE,  TRUE,     "EngineeringToolsCheck",       "1C");
  InitializeSPCRuleRecord(EngineeringMenuCheck,        TRUE,  TRUE,     "EngineeringMenuCheck",        "1C");
  InitializeSPCRuleRecord(ProgramUpdateCheck,          TRUE,  TRUE,     "ProgramUpdateCheck",          "1D");
  InitializeSPCRuleRecord(TesterHardBinMixing,         TRUE,  TRUE,     "TesterHardBinMixing",         "1E");
  InitializeSPCRuleRecord(TesterLegalHardBins,         TRUE,  TRUE,     "TesterLegalHardBins",         "1F");
  InitializeSPCRuleRecord(HandlerAutomationType,       TRUE,  TRUE,     "HandlerAutomationType",       "2A");
  InitializeSPCRuleRecord(HandlerVerifyHandlerModes,   TRUE,  TRUE,     "HandlerVerifyHandlerModes",   "2B");
  InitializeSPCRuleRecord(HandlerCheckType,            TRUE,  TRUE,     "HandlerCheckType",            "2C");
  InitializeSPCRuleRecord(HandlerCategoryBinMixing,    TRUE,  FALSE,    "HandlerCategoryBinMixing",    "2D");
  InitializeSPCRuleRecord(HandlerMinSoftwareRevision,  TRUE,  TRUE,     "HandlerMinSoftwareRevision",  "2E");
  InitializeSPCRuleRecord(HandlerCommunicationType,    TRUE,  TRUE,     "HandlerCommunicationType",    "3A");
  InitializeSPCRuleRecord(HandlerCommunicationType,    TRUE,  TRUE,     "HandlerValidID",              "3B");
  InitializeSPCRuleRecord(HandlerTempSetting,          TRUE,  TRUE,     "HandlerTempSetting",          "4A");
  InitializeSPCRuleRecord(HandlerTempEnabled,          TRUE,  TRUE,     "HandlerTempEnabled",          "4B");
  InitializeSPCRuleRecord(HandlerTempStorageEnabled,   TRUE,  TRUE,     "HandlerTempStorageEnabled",   "4C");
  InitializeSPCRuleRecord(HandlerGuardBandSetting,     TRUE,  TRUE,     "HandlerGuardBandSetting",      "5");
  InitializeSPCRuleRecord(HandlerSoakTimeSetting,      TRUE,  TRUE,     "HandlerSoakTimeSetting",       "6");
  InitializeSPCRuleRecord(HandlerReprobeSetting,       TRUE,  TRUE,     "HandlerReprobeSetting",        "7");
  InitializeSPCRuleRecord(HandlerJamCore,              TRUE,  TRUE,     "HandlerJamCore",              "8A");
  InitializeSPCRuleRecord(HandlerJamCoreDoorOpened,    TRUE,  TRUE,     "HandlerJamCoreDoorOpened",    "8B");
  InitializeSPCRuleRecord(HandlerJamCoreProdMenu,      TRUE,  TRUE,     "HandlerJamCoreProdMenu",      "8C");
  InitializeSPCRuleRecord(HandlerJamOutput,            TRUE,  TRUE,     "HandlerJamOutput",            "9A");
  InitializeSPCRuleRecord(HandlerJamOutputDoorOpened,  TRUE,  TRUE,     "HandlerJamOutputDoorOpened",  "9B");
  InitializeSPCRuleRecord(HandlerJamOutputProdMenu,    TRUE,  TRUE,     "HandlerJamOutputProdMenu",    "9C");
  InitializeSPCRuleRecord(HandlerBinCountMatch,        TRUE,  TRUE,     "HandlerBinCountMatch",       "10A");
  InitializeSPCRuleRecord(BinSummaryCheck,             TRUE,  TRUE,     "BinSummaryCheck",            "10B");
  InitializeSPCRuleRecord(HandlerTotalTestedMatch,     TRUE,  TRUE,     "HandlerTotalTestedMatch",    "11A");
  InitializeSPCRuleRecord(TesterHandlerBinMatch,       TRUE,  TRUE,     "TesterHandlerBinMatch",      "11B");
  InitializeSPCRuleRecord(UTTEndFirstPassMatch,        TRUE,  TRUE,     "UTTEndFirstPassMatch",       "12A");
  InitializeSPCRuleRecord(UTTvsGOODEndLotMatch,        TRUE,  TRUE,     "UTTvsGOODEndLotMatch",       "12B");
  InitializeSPCRuleRecord(UTTMatch,                    TRUE,  TRUE,     "UTTMatch",                   "12C");
  InitializeSPCRuleRecord(SiteToSiteTest,              TRUE,  TRUE,     "SiteToSiteTest",             "13A");
  InitializeSPCRuleRecord(YieldMonitor,                TRUE,  FALSE,    "YieldMonitor",               "13B");
  InitializeSPCRuleRecord(LoadTimeBoardCheck,          TRUE,  TRUE,     "LoadTimeBoardCheck",          "14");
  InitializeSPCRuleRecord(RunTimeBoardCheck,           TRUE,  TRUE,     "RunTimeBoardCheck",           "15");
  InitializeSPCRuleRecord(EndLotBoardCheck,            TRUE,  TRUE,     "EndLotBoardCheck",            "16");
  InitializeSPCRuleRecord(LoadTimeMiniDiags,           TRUE,  TRUE,     "LoadTimeMiniDiags",           "17");
  InitializeSPCRuleRecord(RunTimeMiniDiags,            TRUE,  TRUE,     "RunTimeMiniDiags",            "18");
  InitializeSPCRuleRecord(EndLotMiniDiags,             TRUE,  TRUE,     "EndLotMiniDiags",             "19");
  InitializeSPCRuleRecord(HandlerEmptyRetest,          TRUE,  TRUE,     "HandlerEmptyRetest",         "20A");
  InitializeSPCRuleRecord(RetestGoodUnits,             TRUE,  FALSE,    "RetestGoodUnits",            "20B");
  InitializeSPCRuleRecord(RetestCheck,                 TRUE,  TRUE,     "RetestCheck",                "20C");
  InitializeSPCRuleRecord(HandlerEmptyEndLot,          TRUE,  TRUE,     "HandlerEmptyEndLot",          "21");
  InitializeSPCRuleRecord(TesterCalOK,                 TRUE,  FALSE,    "TesterCalOK",                "22A");
  InitializeSPCRuleRecord(DiagCalOK,                   TRUE,  FALSE,    "DiagCalOK",                  "22B");
  InitializeSPCRuleRecord(SystemSoftwareOK,            TRUE,  FALSE,    "SystemSoftwareOK",           "22C");
  InitializeSPCRuleRecord(TestWareInterfaceOK,         TRUE,  FALSE,    "TestWareInterfaceOK",        "22D");
  InitializeSPCRuleRecord(TestOEEInterfaceOK,          TRUE,  FALSE,    "TestOEEInterfaceOK",         "22E");
  InitializeSPCRuleRecord(USPSoftwareOK,               TRUE,  FALSE,    "USPSoftwareOK",              "22F");
  InitializeSPCRuleRecord(TesterOSReleaseLevelOK,      TRUE,  FALSE,    "TesterOSReleaseLevelOK",     "22G");
  InitializeSPCRuleRecord(HandlerSiteMapCapability,    TRUE,  TRUE,     "HandlerSiteMapCapability",   "23A");
  InitializeSPCRuleRecord(HandlerSiteMapCheck,         TRUE,  TRUE,     "HandlerSiteMapCheck",        "23B");
  InitializeSPCRuleRecord(SiteMapOK,                   TRUE,  TRUE,     "SiteMapOK",                  "23C");
  InitializeSPCRuleRecord(UnverifiedSiteTested,        TRUE,  TRUE,     "UnverifiedSiteTested",       "23D");
  InitializeSPCRuleRecord(VerifiedSiteDisabled,        TRUE,  TRUE,     "VerifiedSiteDisabled",       "23E");
  InitializeSPCRuleRecord(AllSitesEnabled,             TRUE,  TRUE,     "AllSitesEnabled",            "23F");
  InitializeSPCRuleRecord(CorrelationLockoutOK,        TRUE,  TRUE,     "CorrelationLockoutOK",        "24");
  InitializeSPCRuleRecord(DeviceIDCheck,               TRUE,  FALSE,    "DeviceIDCheck",               "25");
  InitializeSPCRuleRecord(IntegrityTest,               TRUE,  TRUE,     "IntegrityTest",               "26");
  InitializeSPCRuleRecord(GoodHardBinCheck,            TRUE,  FALSE,    "GoodHardBinCheck",            "27");
  InitializeSPCRuleRecord(HandlerSortBinCountCheck,    TRUE,  TRUE,     "HandlerSortBinCountCheck",   "28A");
  InitializeSPCRuleRecord(HandlerSortTotalCountCheck,  TRUE,  FALSE,    "HandlerSortTotalCountCheck", "28B");
  InitializeSPCRuleRecord(InlineRetestCheck,           TRUE,  FALSE,    "InlineRetestCheck",           "29");
  InitializeSPCRuleRecord(LegalLoadBoardID,            TRUE,  TRUE,     "LegalLoadBoardID",           "30A");
  InitializeSPCRuleRecord(SameLoadBoardDuringLot,      TRUE,  TRUE,     "SameLoadBoardDuringLot",     "30B");
  InitializeSPCRuleRecord(SameLoadBoardForSVC,         TRUE,  TRUE,     "SameLoadBoardForSVC",        "30C");
  InitializeSPCRuleRecord(DifferentSiteBinsCheck,      TRUE,  FALSE,    "DifferentSiteBinsCheck",      "31");
  InitializeSPCRuleRecord(MaximumLostUnits,            TRUE,  TRUE,     "MaximumLostUnits",            "32");
  InitializeSPCRuleRecord(HandlerSecurityLevelCheck,   TRUE,  TRUE,     "HandlerSecurityLevelCheck",   "33");
  InitializeSPCRuleRecord(AutoZFail,                   TRUE,  FALSE,    "AutoZFail",                   "34");
  InitializeSPCRuleRecord(WCSPXYAndBinCheck,           TRUE,  FALSE,    "WCSPXYAndBinCheck",           "35");
  InitializeSPCRuleRecord(TestUnitsWithoutOpenLot,     TRUE,  FALSE,    "TestUnitsWithoutOpenLot",     "36");
  InitializeSPCRuleRecord(TesterHostTimeOK,            TRUE,  TRUE,     "TesterHostTimeOK",           "37A");
  InitializeSPCRuleRecord(TestWareHostTimeOK,          TRUE,  TRUE,     "TestWareHostTimeOK",         "37B");
  InitializeSPCRuleRecord(TesterConfigMatchRequirement,TRUE,  FALSE,    "TesterConfirMatchRequirement","38");

  NoTouchSPCRules = new NoTouchLots();
  NoTouchSPCRules->InitializeNoTouchRules();
}

void ProgramVerifyAtProgramLoad()
{
    zstr prompt;
    if (CurrHandler->IsSPCHandler() && ((TILotType == ProductionLot) || (TILotType == QALot)))
    {
      if (!ProgramVerifyCheckRoutine())
      {
        FailSPCRule(ProgramVerifyCheck, "ProgramVerification rule violation at ProgramLoad");
        prompt.reset();
        prompt << "Program Verification failed at program load.\n"
               << "Test Program will exit now.\n"
               << "Press <ENTER> to continue.\n";
        TesterProfile("ProgramVerificationFail", SPC_RULES_STOP_BEGIN);
        AskStr(prompt);
        TesterProfile("ProgramVerificationFail end", SPC_RULES_STOP_END);
        cout << "\n\n\n\nPROGRAM VERIFICATION FAILED - EXITING NOW\n\n\n";
        DeleteAndExit(SUCCESS_EXIT, "ProgramVerification fail");
      }
      if (!ProgramUpdateCheckRoutine()) 
      {
        fprintf(stdout, "The test program has been modified without revision change.\n");
        fprintf(stdout, "This is not allowed for lots tested with SPC\n");
        fprintf(stdout, "Please EXIT the program and reload the correct program.\n");
        FailSPCRule(ProgramUpdateCheck, "ProgramUpdate rule violation at ProgramLoad");
        prompt.reset();
        prompt << "Program Update Check failed at program load.\n"
               << "This program has been modified on disk since program release.\n"
               << "Test Program will exit now.\n"
               << "Press <ENTER> to continue.\n";
        TesterProfile("ProgramUpdateCheckFail", SPC_RULES_STOP_BEGIN);
        AskStr(prompt);
        TesterProfile("ProgramUpdateCheckFail end", SPC_RULES_STOP_END);
        cout << "\n\n\n\nPROGRAM VERIFICATION FAILED - EXITING NOW\n\n\n";
        DeleteAndExit(SUCCESS_EXIT, "ProgramUpdateCheck fail");
      }
    }
}


/*****************************************************************************
* *** ProbeSPCRulesInitialize ***
*
*  DESCRIPTION:
*	Initializes SPC rules for Probe
*****************************************************************************/
void ProberStartOfLotRulesCheck()
{
        zstr prompt;
	if (CurrHandler->HandlerAutomationCheck()) 
	{
                PassSPCRule(HandlerAutomationType);
		fprintf(stdout, "Prober Automated I/O Checked OK\n");
	}
	else 
	{
                FailSPCRule(HandlerAutomationType, "Not automated handler");
		fprintf(stdout, " WARNING --->  Prober DOES NOT HAVE Automated I/O \n");
		fprintf(stdout, " *******               *************\n");
	}

        FailSPCRule(HandlerVerifyHandlerModes);
	while (!CurrHandler->HandlerCheckHandlerSetups())  
  	{
                prompt.reset();
                prompt << "There are incorrect setups on the handler. Please correct the handler setups.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Handler Setup Errors", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Handler Setup Errors", SPC_RULES_STOP_END);
	}
        PassSPCRule(HandlerVerifyHandlerModes);
	fprintf(stdout, "Checked Handler Setups OK\n");

        FailSPCRule(HandlerCheckType);
	while (!CurrHandler->HandlerCheckType())  
  	{
                prompt.reset();
                prompt << "The handler connected does not match the handler type selected.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Wrong handler type", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Wrong handler type end", SPC_RULES_STOP_END);
	}
        PassSPCRule(HandlerCheckType);
	fprintf(stdout, "Checked Handler Type OK\n");

        FailSPCRule(HandlerCommunicationType);
        FailSPCRule(HandlerValidID);
	const char *handlerrefstr = "0";
	while (!LegalHandlerIDCheckSPC(TIHandlerID))
	{
                prompt.reset();
                prompt << "The HandlerID is " << TIHandlerID << "\n"
		       << "Please correct ID to a valid HandlerID\n"
		       << "Press <ENTER> when complete.\n";
		AskStrTimed(prompt);
		TesterProfile("HandlerID 0", SPC_RULES_STOP_BEGIN);
		CurrHandler->HandlerReadID(TIHandlerID, TIHandlerSWRev);
		TesterProfile("HandlerID 0 end", SPC_RULES_STOP_END);
	}
	fprintf(stdout, "Checked HandlerID OK\n");
        PassSPCRule(HandlerCommunicationType);
        PassSPCRule(HandlerValidID);

        FailSPCRule(HandlerTempSetting);
	while (!CurrHandler->HandlerCheckTempSetPoint(TITestTempValue+TIHandlerTempOffset))  
	{
                prompt.reset();
		prompt << "The handler temperature setting does not match program temperature.\n"
		       << "Please correct handler temperature to " << (TITestTempValue+TIHandlerTempOffset)  << " Degrees.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Wrong handler temp", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Wrong handler temp end", SPC_RULES_STOP_END);
	}
	fprintf(stdout, "Checked Handler TempSet OK\n");
        PassSPCRule(HandlerTempSetting);

        FailSPCRule(LegalLoadBoardID);
        strcpy(LoadBoardIDStart, CurrentLoadBoardID);
	while (!TIValidateLoadBoardID(LoadBoardIDStart))
	{
                prompt.reset();
		prompt << "The EEPROM Programmed LoadBoard ID is illegal.\n"
		       << "Please correct the LoadBoardID and try again.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Invalid LoadBoardID", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Invalid LoadBoardID end", SPC_RULES_STOP_END);
                UpdateLoadBoardID();
                strcpy(LoadBoardIDStart, CurrentLoadBoardID);
	}
	fprintf(stdout, "Valid LoadBoardID detected\n");
        PassSPCRule(LegalLoadBoardID);

}

/*****************************************************************************
* *** ProbeSPCRulesInitialize ***
*
*  DESCRIPTION:
*	Initializes SPC rules for Probe
*****************************************************************************/
void ProbeSPCRulesInitialize()
{
  for (int spcrule = ProgramVerifyCheck; spcrule < LastTestSPCRule; spcrule++)
  {
    PassSPCRule( (TISPCRuleTypes) spcrule);
  }
}

/*****************************************************************************
* *** ProbeSPCRulesCheck ***
*
*  DESCRIPTION:
*	Checks SPC rules for Probe
*****************************************************************************/
void ProbeSPCRulesCheck(ProgramPosition position)
{
  char mlstr[50];
  zstr prompt;
  boolean status;
  int ruleloop;
  
  do
  {
    status = TRUE;
    ProgramCheckSPC(TRUE, position);
    MiniDiagsCheckRoutine(position);
    DutBoardCheckRoutine(position);
    if (strcmp(GetOperatorVariableValue("TISPCEnable") , "NO") != 0)
    {
      ProberStartOfLotRulesCheck();
    }

    for (ruleloop = ProgramVerifyCheck; ruleloop < LastTestSPCRule; ruleloop++)
    {
      if (!CheckSPCRule( (TISPCRuleTypes) ruleloop))
      {
        fprintf(stdout, STR_WARNING_BANNER);
        fprintf(stdout, "PROBE LOT START CHECK HAS FAILED %s RuleNum %s\n", TISPCRules[ruleloop].rulename, TISPCRules[ruleloop].rulenumber);
        sprintf(mlstr, "Probe LotStart fail %4s %s", TISPCRules[ruleloop].rulenumber, TISPCRules[ruleloop].rulename);
        status = FALSE;
        break;
      }
    }
    if (!status)
    {
      fprintf(stdout, " START OF LOT PROBE RULES HAVE FAILED!\n");
      TesterProfile(mlstr, SPC_RULES_STOP_BEGIN);
      if (TILotType == EngineeringLot) 
        if (AskYNTimed("ENGINEERING MODE : Do you wish to ignore the fail and continue (Y/N)"))
        {
           break;
        }
      else if (!AskYNTimed("Do you wish to retry the check (N to quit)?", TRUE))
      {
        if (AskYN("Do you really want to exit?"))
        {
          FailSPCRule( (TISPCRuleTypes) ruleloop,  "PROBE START RULES");
          DeleteAndExit(SUCCESS_EXIT, "PROBE START RULES EXIT");
        }
      }
      TesterProfile("PROBE LOT START CHECK FAIL end", SPC_RULES_STOP_END);
      SetEnvisionParam("SEG_END_REASON.Typ.TIGlobalTypes", "PROBE_START_FAIL");
    }
  } while (!status);
}

/*****************************************************************************
* *** LASkipRulesInitialize ***
*
*  DESCRIPTION:
*	Called whenever SPCRulesEnabled are TRUE.
*	1. Called when operator answers yes to QA Skip query in UserInterface
*	2. Called in NewLot when a newlot is initialized.
*****************************************************************************/
void LASkipRulesInitialize(const boolean progload)
{
        zstr prompt;
        boolean promptresp;
        zstr uid;
        zstr idmsg;
	RetestEnabled = FALSE;
	TotalPartsTested = 0;
	SegmentPartsTested = 0;
	for (int hardbinloop = 0; hardbinloop <= MAXHARDBIN; hardbinloop++) 
	{
          FirstPassGoodParts[hardbinloop]= 0;
          RetestGoodParts[hardbinloop] = 0;
	}
        ClearGTCounters();
	RetestAttempt = 0;
	RetestNumberUTT = 0;
        AutoAdjustQuantity = 0;
	EndHandlerCountNoRetest = 0;
	EndHandlerCount = 0;
	HandlerTimeOutCount = 0;
	MotorDiagnosticsCount = 0;
	HandlerDiagnosticsCount = 0;
	HandlerDiagnosticsCountNoRetest = 0;
	HandlerMenuEntered = 0;
	HandlerChucksEnabledStart = 0;
	HandlerChucksEnabledStop = 0;
	strcpy(HandlerJamCode,"00000");
	strcpy(LoadBoardIDStart, "  ");
	strcpy(LoadBoardIDStop, "  ");

// Any rule checked at StartOfLot is initialized to FALSE, others are initialized to TRUE

        for (int spcrule = ProgramVerifyCheck; spcrule < LastTestSPCRule; spcrule++)
        {
          switch (spcrule) 
          {
            case ProgramModificationCheck:  if (!progload)           // Do not reinit for first lot after load, 
                                            {                        // since check has been moved earlier for this lot
                                                                     // be done now
                                               PassSPCRule( (TISPCRuleTypes) spcrule);
                                            }
                                            break;
            case HandlerSiteMapCapability:
            case HandlerSiteMapCheck:
            case SiteMapOK:
            case EngineeringToolsCheck:
            case EngineeringMenuCheck:      if (progload)            // Only init these at prog load time
                                            {                        // because failures need to be permanenet
                                              PassSPCRule( (TISPCRuleTypes) spcrule);
                                            }
                                            break;
            case HandlerAutomationType:
            case HandlerVerifyHandlerModes:
            case HandlerCheckType:
            case HandlerCategoryBinMixing:
            case HandlerMinSoftwareRevision:
            case HandlerCommunicationType:
            case HandlerValidID:
            case HandlerTempSetting:
            case HandlerTempEnabled:
            case HandlerTempStorageEnabled:
            case HandlerGuardBandSetting:
            case HandlerSoakTimeSetting:
            case HandlerReprobeSetting:     FailSPCRule( (TISPCRuleTypes) spcrule);   // Init these to FAIL, because we are going to check
                                            break;                                    // them now

            default:                        PassSPCRule( (TISPCRuleTypes) spcrule);
                                            break;
          }
        }

        if (progload)                                                        // Initialize MiniDiags control at program load
        {
          MiniDiagsStatus.mdresult          = FALSE;
          MiniDiagsStatus.mdtime            = 0;
        }

        if (HandlerSoakTime == 0)                                           // Do not set if it was set in lotinfo file 
        {
	 HandlerSoakTime = STD_HANDLER_SOAK_TIME;
        }

        if (HandlerGuardBand == 0) 
        {
	 HandlerGuardBand = HANDLERTEMPGUARD;
        }
        if (!OnHardware() || (TIHandler == TSKActiveController))
        {
           fprintf(stdout, "SPC Rules not Initialized or RS232 not used\n");
           return;
        }

	while (!CurrHandler->HandlerCheckHandlerSetups())  
  	{
                prompt.reset();
                prompt << "There are incorrect setups on the handler. Please correct the handler setups.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Handler Setup Errors", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Handler Setup Errors", SPC_RULES_STOP_END);
	}
        PassSPCRule(HandlerVerifyHandlerModes);
	fprintf(stdout, "Checked Handler Setups OK\n");

	while (!CurrHandler->HandlerCheckType())  
  	{
                prompt.reset();
                prompt << "The handler connected does not match the handler type selected.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Wrong handler type", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Wrong handler type end", SPC_RULES_STOP_END);
	}
        PassSPCRule(HandlerCheckType);
	fprintf(stdout, "Checked Handler Type OK\n");

	while (!HandlerCategoryCheckSPC())
  	{
                prompt.reset();
                prompt << "The handler BINs have GOOD and BAD units mixed in at least one BIN. Pleas correct.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Bad HandlerBin Mixing", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Bad HandlerBin Mixing end", SPC_RULES_STOP_END);
	}
        PassSPCRule(HandlerCategoryBinMixing);
	fprintf(stdout, "Checked HandlerBin Setups OK\n");

	while (!CurrHandler->HandlerCheckMinSWRev())
	{
                prompt.reset();
                prompt << "The HandlerSW Revision is " << TIHandlerSWRev << "\n"
		       << "This HandlerSW Revision is OUT OF DATE\n"
                       << "Please correct the HandlerSW Revision\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("HandlerSWRev FAIL", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		CurrHandler->HandlerReadID(TIHandlerID, TIHandlerSWRev);
		TesterProfile("HandlerSWRev FAIL end", SPC_RULES_STOP_END);
	}
        PassSPCRule(HandlerMinSoftwareRevision);
        fprintf(stdout, "Handler Min Software Checked OK\n");

	while (!HandlerSecurityLevelCheckSPC(StartOfLot))
  	{
                prompt.reset();
                prompt << "The Handler SecurityLevel is NOT Operator level\n"
                       << "Please correct the Handler Security Level\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("HandlerSecurity FAIL", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("HandlerSecurity FAIL end", SPC_RULES_STOP_END);

          FailSPCRule(HandlerSecurityLevelCheck, "Wrong Handler Security Level");
	}
        PassSPCRule(HandlerSecurityLevelCheck);
        fprintf(stdout, "Checked Handler Security Level OK\n");


	if (!CurrHandler->HandlerSetSRQMask()) { fprintf(stdout, "HandlerSRQ Mask Not Set\n"); }

	if (CurrHandler->HandlerAutomationCheck()) 
	{
                PassSPCRule(HandlerAutomationType);
		fprintf(stdout, "Handler Automated I/O Checked OK\n");
	}
	else 
	{
                FailSPCRule(HandlerAutomationType, "Not automated handler");
		fprintf(stdout, " WARNING --->  Handler DOES NOT HAVE Automated I/O \n");
		fprintf(stdout, " *******               *************\n");
	}

	if (HandlerProtocol == RS232) 
	{
		while (!LegalHandlerIDCheckSPC(TIHandlerID))
		{
                        prompt.reset();
                        prompt << "The HandlerID is " << TIHandlerID << "\n"
			       << "Please correct ID to a valid HandlerID\n"
			       << "Press <ENTER> when complete.\n";
			AskStrTimed(prompt);
			TesterProfile("HandlerID 0", SPC_RULES_STOP_BEGIN);
			CurrHandler->HandlerReadID(TIHandlerID, TIHandlerSWRev);
			TesterProfile("HandlerID 0 end", SPC_RULES_STOP_END);
		}
		fprintf(stdout, "Checked HandlerID OK\n");
                PassSPCRule(HandlerCommunicationType);
                PassSPCRule(HandlerValidID);
	}

	while (!CurrHandler->HandlerCheckTempSetPoint(TITestTempValue+TIHandlerTempOffset))  
	{
                prompt.reset();
		prompt << "The handler temperature setting does not match program temperature.\n"
		       << "Please correct handler temperature to " << (TITestTempValue+TIHandlerTempOffset)  << " Degrees.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Wrong handler temp", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Wrong handler temp end", SPC_RULES_STOP_END);
	}
	fprintf(stdout, "Checked Handler TempSet OK\n");
        PassSPCRule(HandlerTempSetting);

	while (!CurrHandler->HandlerCheckHighGuard(HandlerGuardBand))  
	{
                prompt.reset();
		prompt << "The handler temperature high guardband is incorrect.\n"
		       << "Please correct handler temperature guardband to " << HandlerGuardBand << " Degrees.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Wrong handler high gb", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Wrong handler high gb end", SPC_RULES_STOP_END);
	}
	fprintf(stdout, "Handler High Guardband Checked OK\n");
	while (!CurrHandler->HandlerCheckLowGuard(HandlerGuardBand))  
	{
                prompt.reset();
		prompt << "The handler temperature low guardband is incorrect.\n"
		       << "Please correct handler temperature guardband to " << HandlerGuardBand << " Degrees.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Wrong handler low gb", SPC_RULES_STOP_BEGIN);
                AskStrTimed(prompt);
		TesterProfile("Wrong handler low gb end", SPC_RULES_STOP_END);
	}
	fprintf(stdout, "Handler Low Guardband Checked OK\n");
        PassSPCRule(HandlerGuardBandSetting);

	while (!(CurrHandler->HandlerCheckSoakTime(HandlerSoakTime))) 
	{
                prompt.reset();
		prompt << "The handler soaktime is incorrect.\n"
		       << "Please correct handler soaktime " << HandlerSoakTime << "seconds.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Wrong handler soaktime", SPC_RULES_STOP_BEGIN);
                AskStrTimed(prompt);
		TesterProfile("Wrong handler soaktime end", SPC_RULES_STOP_END);
	}
	fprintf(stdout, "Handler SoakTime checked OK\n");
        PassSPCRule(HandlerSoakTimeSetting);

	while (!CurrHandler->HandlerCheckTempEnabled()) 
	{
                prompt.reset();
		prompt << "The handler temperature is not enabled.\n"
		       << "Please enable handler temperature.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Handler Temp disabled", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Handler Temp disabled end", SPC_RULES_STOP_END);
	}
	fprintf(stdout, "Handler Temperature Enabled Checked OK\n");
        PassSPCRule(HandlerTempEnabled);

	while (!CurrHandler->HandlerCheckStorageEnabled()) 
	{
                prompt.reset();
		prompt << "The handler storage chamber is not enabled.\n"
		       << "Please enable handler storage.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Handler Storage disabled", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Handler Storage disabled end", SPC_RULES_STOP_END);
	}
	fprintf(stdout, "Handler Storage Enabled Checked OK\n");
        PassSPCRule(HandlerTempStorageEnabled);

	while (!CurrHandler->HandlerCheckAutoReprobe())          
	{
                prompt.reset();
		prompt << "The handler reprobe options should all be cleared.\n"
		       << "RETEST is managed by the TEST PROGRAM.\n"
		       << "Please reset retest option on all bins.\n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Handler reprobe enabled", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Handler reprobe enabled end", SPC_RULES_STOP_END);
	}
	fprintf(stdout, "Handler Autoreprobe Checked OK\n");
        PassSPCRule(HandlerReprobeSetting);

	while (!HandlerEnabledSitesCheckSPC(StartOfLot))          
        {
		TesterProfile("Handler enable sites override check", SPC_RULES_STOP_BEGIN);
                prompt.reset();
		prompt << "The handler enabled sites do not match the test program.\n"
		       << "Do you wish to override the requirement for ALL HANDLER SITES to be enabled?\n";
                promptresp = AskYN(prompt);
             
                if (promptresp)
                {
                  prompt.reset();
                  prompt << "Please enter your AID/XID to authorize override for ALL HANDLER SITES enabled\n";
                  strcpy(uid, AskStrAlphaNum(prompt, "a0000000", 8, 8, NO_TIMEOUT));
                  idmsg = ("23F:%s;", uid);
                  HandlerSendTestWarePMessage("SPC_OVERRIDE", idmsg, TRUE);
                  TesterProfile("Handler enable sites OVERRIDDEN", SPC_RULES_STOP_END);
                  break;
                }
                else
                {
                  TesterProfile("Handler enable sites ENFORCED", SPC_RULES_STOP_END);
                }

                prompt.reset();
		prompt << "The handler enabled sites do not match the test program.\n"
		       << "Please Enable the correct sites on the handler. \n"
		       << "Press <ENTER> when complete.\n";
		TesterProfile("Handler enable sites check", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Handler enable sites check end", SPC_RULES_STOP_END);
	}
	fprintf(stdout, "Handler EnableSites Checked OK\n");
        PassSPCRule(AllSitesEnabled);

        strcpy(LoadBoardIDStart, CurrentLoadBoardID);
	while (!TIValidateLoadBoardID(LoadBoardIDStart))
	{
                prompt.reset();
		prompt << "The EEPROM Programmed LoadBoard ID is illegal.\n"
		       << "Please correct the LoadBoardID and try again.\n"
		       << "Do you want to retry? ";
		TesterProfile("Invalid LoadBoardID", SPC_RULES_STOP_BEGIN);
                if (AskYN(prompt, FALSE))
                {
                  TesterProfile("Invalid LoadBoardID end", SPC_RULES_STOP_END);
                  UpdateLoadBoardID();
                  strcpy(LoadBoardIDStart, CurrentLoadBoardID);
                }
                else
                {
                  TesterProfile("Invalid LoadBoardID at LotStart", SPC_RULES_STOP_END);
                  DeleteAndExit(SUCCESS_EXIT, "Bad LoadBoardID at LotStart");
                }
	}
	fprintf(stdout, "Valid LoadBoardID detected\n");
        PassSPCRule(LegalLoadBoardID);



	TesterCheckSPC(StartOfLot);

        ProgramCheckSPC(progload, StartOfLot);       // ProgramVerifyCheckRoutine not done at ProgramLoad, done earlier

        boolean cleared = FALSE;
	do 
	{
                prompt.reset();
		prompt << "The handler bin counts must be cleared to start a lot.\n"
		       << "This will be done automatically\n";
		TesterProfile("LASkipInit Handler bin counts not clear", SPC_RULES_STOP_BEGIN);
		TesterProfile("LASkipInit Handler bin counts not clear end", SPC_RULES_STOP_END);
		if (!(CurrHandler->HandlerZeroBins())) 
		{
                        prompt.reset();
			prompt << "Automatic bin clearing FAILED\n"
			       << "You will need to clear the handler bin counts manually\n"
			       << "Press <ENTER> when handler bins have been cleared\n";
			TesterProfile("Handler auto bin clear fail", SPC_RULES_STOP_BEGIN);
			AskStrTimed(prompt);
			TesterProfile("Handler auto bin clear fail end", SPC_RULES_STOP_END);
		}
                else
                {
                        cleared = TRUE;
                }
	} while (CurrHandler->HandlerGetTotalPartsTested(cleared) != 0);

        if (!SiteMapCheckInitDone && (TINumLoadedSites > 1))
        {
           SPCSiteMapCheckInit();
        } 

        if (TINumLoadedSites > 1)
        {
  	  while (!CurrHandler->HandlerCheckSiteMap(SiteMapCheckSavedSiteMap, TINumLoadedSites, SiteMapCheckInitDone))
          {
            prompt.reset();
            prompt << "The handler does not have a correct SiteMap set.\n"
                   << "Number of sites expected is " << TINumLoadedSites << "\n"
                   << "SiteMap Expected is " << SiteMapCheckSavedSiteMap << "\n"
                   << "Please verify and correct the Handler SiteMap settings.\n"
                   << "Press <ENTER> when complete.\n";
            TesterProfile("Handler Standard SiteMap", SPC_RULES_STOP_BEGIN);
            AskStrTimed(prompt);
            TesterProfile("Handler Standard SiteMap end", SPC_RULES_STOP_END);
          }
          fprintf(stdout, "Handler Standard SiteMap Checked OK\n");
        }
        PassSPCRule(HandlerSiteMapCheck);                               // Passes at end of loop, or because it is single-site

        SPCUpdateHandlerChucksEnabled(StartOfLot);
}   



/*****************************************************************************
* *** SPCRulesEnabling ***
*
*  DESCRIPTION:
*	Turns off and on the SPC Rules. It is used in UserInterface and NewLot.
*****************************************************************************/
void SPCRulesEnabling(const boolean progload)
{
        char mlstr[50];
        zstr prompt;
        boolean status;
        int ruleloop;


      do
      {
         status = TRUE;
	SPCRulesEnabled = FALSE;
        
	if (CurrHandler->IsSPCHandler() && ((TILotType == ProductionLot) || (TILotType == QALot) || progload))
	{
                if ((TILotType == ProductionLot) || (TILotType == QALot))
                {
                  SPCRulesEnabled = TRUE;
                  LASkipRulesInitialize(progload);
                }
                RunMiniDiagsAndBoardCheck(StartOfLot);
	}
        else if (CurrHandler->IsTIProber() && (TILotType == ProductionLot))
        {
          ProbeSPCRulesInitialize();
          ProbeSPCRulesCheck(StartOfLot);
        }
        else if ((TIHandler == HandTest) && progload)
        {
          AskStrTimed("REMOVE ANY UNITS IN SOCKETS FOR MiniDiags and BoardCheck");
          MiniDiagsCheckRoutine(StartOfLot);
          DutBoardCheckRoutine(StartOfLot);
        }


// Validate that all StartOfLot rules have passed, otherwise drop out of test program

        for (ruleloop = ProgramVerifyCheck; ruleloop < LastTestSPCRule; ruleloop++)
        {
          if (!CheckSPCRule( (TISPCRuleTypes) ruleloop))
          {
            fprintf(stdout, STR_WARNING_BANNER);
            fprintf(stdout, "TestSPC LOT START CHECK HAS FAILED %s RuleNum %s\n", TISPCRules[ruleloop].rulename, TISPCRules[ruleloop].rulenumber);
            sprintf(mlstr, "TestSPC LotStart fail %4s %s", TISPCRules[ruleloop].rulenumber, TISPCRules[ruleloop].rulename);
            status = FALSE;
            break;
          }
        }
        if (!status)
        {
          fprintf(stdout, " START OF LOT PROBE RULES HAVE FAILED!\n");
          TesterProfile(mlstr, SPC_RULES_STOP_BEGIN);
          if (TILotType == EngineeringLot) 
            if (AskYNTimed("ENGINEERING MODE : Do you wish to ignore the fail and continue (Y/N)"))
            {
               TesterProfile("IGNORE LOT START FAIL", SPC_RULES_STOP_END);
               break;
            }
          else if (!AskYNTimed("Do you wish to retry the check (N to quit)?", TRUE))
          {
            if (AskYN("Do you really want to exit?"))
            {
              FailSPCRule( (TISPCRuleTypes) ruleloop,  "PROBE START RULES");
              TesterProfile("EXIT ON LOT START FAIL", SPC_RULES_STOP_END);
              DeleteAndExit(SUCCESS_EXIT, "PROBE START RULES EXIT");
            }
          }
          TesterProfile("LOT START CHECK FAIL end", SPC_RULES_STOP_END);
          SetEnvisionParam("SEG_END_REASON.Typ.TIGlobalTypes", "PROBE_START_FAIL");
        }
      } while (!status);
} 


/*****************************************************************************
* *** SPCRulesMidLot ***
*
*  DESCRIPTION:
*	Checks SPC rules at mid-lot. It is called by UserInterface and NewLot.
*****************************************************************************/
void SPCRulesMidLot(int totaltested, int numsites)
{
    int testerbins[HANDLERBINSIZE];
    int testercount;
    char failstr[HANDLERSTRSIZE];
    boolean midlotpoint = FALSE;
    int checkutt;
 
    if (SPCRulesEnabled)
    {
        if (totaltested > 100) 
        {
          if ((totaltested % 100) < TINumLoadedSites)                       //print the count to the screen every 100 units
          {
             StopPollingForStdprogram("SPCRulesMidLot@100");
             PrintProgramData();
             testercount = GetTotalHardBinArray(testerbins);
             int matchresult=CurrHandler->HandlerBinCompareTester(testercount, testerbins, failstr);
             if (matchresult)
                  fprintf(stdout, "Verified all Tester and Handler BinCounts Match\n");
             else
                  fprintf(stdout, "Tester and Handler BinCounts DID NOT Match: %s\n", failstr);
             StartPollingForStdprogram();
          }
        }

        checkutt = (GetCurrentTIScreenType() == RETEST_REJECTS) ? RetestNumberUTT : TIUTT; // Select the correct UTT for this segment
        if ((totaltested >= (checkutt/2)) && (totaltested < ((checkutt/2)+numsites)))
	{
                StopPollingForStdprogram("SPCRulesMidLot@UTT/2");
		midlotpoint = TRUE;
		TesterProfile("SPC Rules MidLot", SPC_MIDLOT_BEGIN);

                time_t current_time;
                current_time = time(0);
		if ((checkutt >= SMALL_LOT) && ((current_time-lotstarttime) > MINIDIAGS_MIDLOT_TIME))
		{
			WaitForHandler();
			MiniDiagsCheckRoutine(DuringLot);
			DutBoardCheckRoutine(DuringLot);
			if (!CurrHandler->HandlerInsertAllDevices(TINumLoadedSites, TesterObjects.TestProgramLoadComplete)) 
                        {
                          fprintf(stdout, "Not able to insert devices\n"); 
                        }
		} 
		HandlerCheckSPC(DuringLot);
		LoadBoardCheckSPC(DuringLot);
                ProgramCheckSPC(TRUE, DuringLot);
		/* Verify all MidLot rules passed */
		TesterProfile("End SPC Rules MidLot", SPC_MIDLOT_END);
                MidLotFailCheckRoutine();
                StartPollingForStdprogram();
	}
	else if (!RetestEnabled && (totaltested > TIUTT) && CheckSPCRule(UTTMatch))
	{
                StopPollingForStdprogram("SPCRulesMidLot@Tested>UTT");
                if (GetTotalTested() > TIUTT) 
                {
                  FailSPCRule(UTTMatch, "UTTMatch fail Tested = %d UTT = %d", totaltested, TIUTT);
                  MidLotFailCheckRoutine();
                }
                StartPollingForStdprogram();
        }
    }
}



/*****************************************************************************
* *** SPCRulesEndLot ***
*
*  DESCRIPTION:
*	Checks SPC rules at end of lot. It is called by EndLot.
*****************************************************************************/
void SPCRulesEndLot(const char* lcestr, boolean doR10)
{
        SummaryBinType summbinarray[BINSIZE];

	//Harbin typedefed to int - Need to set it to EnumeratedElement - SKPY
	//Harbin typedefed to array of int - Need to set it to EnumeratedVariable - SKPY
	HardBin firstgoodbin;
	boolean firstgoodbinfound;
        boolean SPCresult = FALSE;
	HardBin hardbinindex;
        char spccomment[50];

        sprintf(spccomment, "SPC EndLot %s", lcestr);
        TesterProfile(spccomment, SPC_ENDLOT_BEGIN);
        if (strcmp(lcestr, "ABORT") == 0)
        {
          fprintf(stdout, "SPC Lot ABORTED by ABORT in lotinfo file\n");
          EndSegment(lcestr, FALSE);
        }
        else 
        {
          if (!CurrHandler->HandlerCheckEmpty(true)) 
          {
            zstr prompt;
            do
            {
              prompt.reset();
              prompt << "HANDLER IS NOT EMPTY.\n"
                     << "HANDLER MUST BE EMPTY TO END LOT.\n"
                     << "PURGE ALL UNITS FROM THE HANDLER TO CONTINE.\n"
                     << "Press <ENTER> when handler is empty ";
              TesterProfile("Handler not empty ENDLOTLOOP", SPC_RULES_STOP_BEGIN);
              AskStrTimed(prompt);
              TesterProfile("Handler not empty LOOP end", SPC_RULES_STOP_END);
            } while (!CurrHandler->HandlerCheckEmpty(true));
            if (!CurrHandler->HandlerCheckEmpty(false)) 
              {
                FailSPCRule(HandlerEmptyEndLot, "Handler was not empty at EndLot");
                prompt.reset();
                prompt << STR_WARNING_BANNER
                       << "HANDLER IS NOT EMPTY.\n"
                       << "Handler must be empty to end lot. This lot has failed SPC Rule 21\n"
                       << " 1. STOP TEST OF THIS LOT.\n"
                       << " 2. UNLOAD HANDLER.\n"
                       << " 3. GOTO TESTFLOOR SPC ROUTINES AND ENTER S.\n"
                       << " 4. START 100%% FINAL TEST OF THE LOT.\n"
                       << "Press <ENTER> when you have understood the above.\n";
                TesterProfile("Handler not empty ENDLOT", SPC_RULES_STOP_BEGIN);
                AskStrTimed(prompt);
                TesterProfile("Handler not empty ENDLOT end", SPC_RULES_STOP_END);
              }
          }
          else
            fprintf(stdout, "HandlerCheckEmpty passed\n");
          EndSegment(lcestr, TRUE);
          TotalPartsTested = TotalPartsTested + SegmentPartsTested;
          boolean zeropartsOK = SegmentPartsTested ? TRUE : FALSE;
          if (RetestEnabled) 
          {
            AutoAdjustQuantity = CalculateAutoAdjustQuantity();
            CheckRetestUTT(SegmentPartsTested);
            EndHandlerCount = EndHandlerCount+CurrHandler->HandlerGetTotalPartsTested(zeropartsOK)+EndHandlerCountNoRetest;
          }
          else
          {
            EndHandlerCount = CurrHandler->HandlerGetTotalPartsTested(zeropartsOK);          // Lots that do not have rescreen both values the same
            EndHandlerCountNoRetest = CurrHandler->HandlerGetTotalPartsTested(zeropartsOK);  // Get it here only for use in SPCRules logging
            HandlerDiagnosticsCountNoRetest = HandlerDiagnosticsCount;
          }
          SegmentPartsTested = 0;
          CurrHandler->SendTestWareReconciliationDMessages(HandlerGTRUnits, TINumLoadedSites, GTRMode);
          CurrHandler->SendTestWareReconciliationDMessages(HandlerGTVRUnits, TINumLoadedSites, GTVRMode);
          ClearGTCounters();
          SummaryBinGetArray(summbinarray);
          if (RetestEnabled) 
          {
            firstgoodbinfound = FALSE;
            for (hardbinindex = 1; hardbinindex <= MAXHARDBIN; hardbinindex++) 
            {
              if (summbinarray[hardbinindex] == GoodBin)
              {
                if (!firstgoodbinfound) { firstgoodbin = hardbinindex; }
                firstgoodbinfound = TRUE;
                RetestGoodParts[hardbinindex] = LotSummaryHardBins[hardbinindex];
                RetestGoodParts[hardbinindex] = RetestGoodParts[hardbinindex]-
                    FirstPassGoodParts[hardbinindex];
              }
            }
          }
          else
          {
            firstgoodbinfound = FALSE;
            for (hardbinindex = 0; hardbinindex <= MAXHARDBIN; hardbinindex++) 
            {
              if (summbinarray[hardbinindex] == GoodBin)
              {
                if (!firstgoodbinfound) { firstgoodbin = hardbinindex; }
                firstgoodbinfound = TRUE;
                FirstPassGoodParts[hardbinindex] = LotSummaryHardBins[hardbinindex];
              }
            }
          }
          SPCUpdateHandlerChucksEnabled(EndOfLot);
          strcpy(LoadBoardIDStop, CurrentLoadBoardID);
          HandlerCheckSPC(EndOfLot);
          ProgramCheckSPC(TRUE, EndOfLot);
          
          MiniDiagsCheckRoutine(EndOfLot);
          DutBoardCheckRoutine(EndOfLot);
          LoadBoardCheckSPC(EndOfLot);
          SPCresult = LASkipRulesCheck(lcestr, doR10);
          LotSummary();
          SPCRulesEnabled = FALSE;                               /* Disable til next NewLot */
        }
      sprintf(spccomment, "SPC EndLot End %s", (SPCresult ? "PASS" : "FAIL"));
      TesterProfile(spccomment, SPC_ENDLOT_END);
}

/*****************************************************************************
* *** FirstPassCountCheckSPC ***
*
*  DESCRIPTION:
*	Do First Pass count check SPC rule. -(offset count) for too few units tested, 0
*       for pass, +(offset count) for too many units tested. 
*****************************************************************************/
int FirstPassCountCheckSPC(const int limit)
{
  int uttmatchfirstpass;
  uttmatchfirstpass = EndHandlerCountNoRetest-HandlerDiagnosticsCountNoRetest;
  int minallowed = ((100-limit) * TIUTT) / 100;
  int maxallowed = TIUTT;
  if (uttmatchfirstpass < minallowed)
  {
    return (uttmatchfirstpass - minallowed);
  }
  else if (uttmatchfirstpass > maxallowed)
  {
    return (uttmatchfirstpass - maxallowed);
  }
  else
  {
    return 0;
  }
}

/*****************************************************************************
* *** RetestCheckRoutine ***
*
*  DESCRIPTION:
*	Called from SPCMenu whenever the operator begins to retest rejects.
*****************************************************************************/
void RetestCheckRoutine(int rescreencontroltype)
{
	int hardbinindex;
	int retestbinloop;
        int totalretest;
        zstr prompt;
        SummaryBinType  summbinarray[BINSIZE];


        SetRescreenMethod(rescreencontroltype);                                                 // Saves the Rescreen Control Type for possible EndLot use
	if (!CurrHandler->HandlerCheckEmpty(true) && (rescreencontroltype != AUTORESCREEN))     // For AUTORESCREEN, handler is already running again
	{
            zstr prompt;
            do
            {
              prompt.reset();
              prompt << "HANDLER IS NOT EMPTY.\n"
                     << "HANDLER MUST BE EMPTY TO START RETEST REJECTS.\n"
                     << "Press <ENTER> when handler is empty ";
              TesterProfile("Handler not empty STARTRTST LOOP", SPC_RULES_STOP_BEGIN);
              AskStrTimed(prompt);
              TesterProfile("Handler not empty LOOP end", SPC_RULES_STOP_END);
            } while (!CurrHandler->HandlerCheckEmpty(true));

            if (!CurrHandler->HandlerCheckEmpty(false)) 
            {
                FailSPCRule(HandlerEmptyRetest, "Handler was not empty at retest");
		prompt << STR_WARNING_BANNER
		       << "HANDLER IS NOT EMPTY.\n"
		       << "Handler must be empty to start retest. This lot has failed SPC Rule 21\n"
		       << " 1. STOP TEST OF THIS LOT.\n"
		       << " 2. UNLOAD HANDLER.\n"
		       << " 3. GOTO TESTFLOOR SPC ROUTINES AND ENTER S.\n"
		       << " 4. START 100%% FINAL TEST OF THE LOT.\n"
		       << "Press <ENTER> when you have understood the above.\n";
		TesterProfile("Handler not empty RETEST ", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Handler not empty RETEST end", SPC_RULES_STOP_END);
            }
	}
        PassSPCRule(HandlerEmptyRetest);
        if (CurrHandler->HandlerCheckEmpty(false) || (rescreencontroltype == AUTORESCREEN))
	{
                SummaryBinGetArray(summbinarray);
		RetestAttempt++;
		EndSegment("NO", FALSE);
		TotalPartsTested = TotalPartsTested + SegmentPartsTested;
                boolean zeropartsOK = SegmentPartsTested ? TRUE : FALSE;
		if (!RetestEnabled)  
		{
                  EndHandlerCountNoRetest = CurrHandler->HandlerGetTotalPartsTested(zeropartsOK);
                  HandlerDiagnosticsCountNoRetest = HandlerDiagnosticsCount;
                  for (hardbinindex = 0; hardbinindex <= MAXHARDBIN; hardbinindex++) 
                  {
                    if (summbinarray[hardbinindex] == GoodBin)
                    {  
                      FirstPassGoodParts[hardbinindex] = LotSummaryHardBins[hardbinindex];
                     }
                  }
                  RetestEnabled = TRUE;
		}
		else
		{
		   EndHandlerCount = EndHandlerCount + CurrHandler->HandlerGetTotalPartsTested(zeropartsOK);        // Set when STARTING RETEST
                   AutoAdjustQuantity = CalculateAutoAdjustQuantity();
		   CheckRetestUTT(SegmentPartsTested);
		}
		SegmentPartsTested = 0;
                CurrHandler->SendTestWareReconciliationDMessages(HandlerGTRUnits, TINumLoadedSites, GTRMode);
                CurrHandler->SendTestWareReconciliationDMessages(HandlerGTVRUnits, TINumLoadedSites, GTVRMode);
                ClearGTCounters();

                boolean cleared = FALSE;
		while (CurrHandler->HandlerGetTotalPartsTested(cleared) != 0) 
		{
			if (!CurrHandler->HandlerZeroBins()) 
			{
                                prompt.reset();
				prompt << "Automatic bin clearing FAILED\n"
				       << "You will need to clear the handler bin counts manually\n"
				       << "Press <ENTER> when handler bins have been cleared\n";
				TesterProfile("Handler auto bin clear fail", SPC_RULES_STOP_BEGIN);
				AskStrTimed(prompt);
				TesterProfile("Handler auto bin clear fail end", SPC_RULES_STOP_END);
			}
                        cleared = TRUE;
		}

		const char *RETESTstring;
		switch (RetestAttempt)
		{
			case 1  : RETESTstring = "first";  break;
			case 2  : RETESTstring = "second"; break;
			case 3  : RETESTstring = "third";  break;
			case 4  : RETESTstring = "fourth"; break;
			case 5  : RETESTstring = "fifth";  break;
			default : RETESTstring = "more than fifth"; break;
		}
		fprintf(stdout, "Retesting units for %s time.\n", RETESTstring);

                if (rescreencontroltype == MANUALRESCREEN)                       // If manual operation, get BINs for rescreen
                {
                  int retestbinset[BINSIZE];
                  for (;;)
                  {
                     for (retestbinloop = 1; retestbinloop <= MAXHARDBIN; retestbinloop++) 
                       retestbinset[retestbinloop] = FALSE;
                     totalretest = 0;
                     fprintf(stdout, "\n\nPlease enter which BINs will be retested.\n");
                     fprintf(stdout, "Enter Y or N for each BIN as listed.\n");
                     for (retestbinloop = 1; retestbinloop <= MAXHARDBIN; retestbinloop++) 
                     {  if ((summbinarray[retestbinloop] != GoodBin) && (LotSummaryHardBins[retestbinloop] > 0)) 
                        {
                          fprintf(stdout, "\nWill you retest %d (Y/N)-->", retestbinloop);
                          if (AskYN()) 
                          {
                            retestbinset[retestbinloop] = TRUE;
                          }
                        }
                     }
                    fprintf(stdout, "\n\nYou have chosen to retest the following bins:\n");
                    for (retestbinloop = 1; retestbinloop <= MAXHARDBIN; retestbinloop++) 
                    {    if (retestbinset[retestbinloop]) 
                         {
                            totalretest= totalretest + LotSummaryHardBins[retestbinloop]
                                                     - GetGTBinSummaryCounter(retestbinloop, GTRMode)
                                                     - GetGTBinSummaryCounter(retestbinloop, GTVRMode)
                                                     - GetGTBinSummaryCounter(retestbinloop, GTSMode);
                            fprintf(stdout, " BIN%0d\n", retestbinloop);
                         }
                    }
                    fprintf(stdout, "\nThe TOTAL NUMBER of units that will be retested is %d\n\n", totalretest);
                    if (AskYN("Please verify that this is correct")) { break; }
                  }

                  RetestNumberUTT = totalretest;
                  for (retestbinloop = 1; retestbinloop <= MAXHARDBIN; retestbinloop++) 
                  {
                    if (retestbinset[retestbinloop])
                    {
                      ClearLotSummaryBin(retestbinloop);
                      ClearGTSummaryBinCounters(retestbinloop);
                    }
                  }
                }
                ClearGTSummaryBinCounters(103);
                ClearGTSummaryBinCounters(104);
                SetEnvisionParam("TIUTT.Typ.TIGlobalTypes", RetestNumberUTT);
                SetEnvisionParam("TICurrPassUTT.Typ.TIGlobalTypes", RetestNumberUTT);
                SetEnvisionEnumParam("TIScreenType.Typ.TIGlobalTypes", "TIScreenType", "RETEST_REJECTS");

                SetCurrentTIScreenType(RETEST_REJECTS);

    } // if Handler is Empty
}



/*****************************************************************************
* *** MidLotFailCheckRoutine ***
*
*  DESCRIPTION:
*****************************************************************************/
void MidLotFailCheckRoutine()
{
	int testertotal;
        boolean status = TRUE;
        char mlstr[50];
        zstr prompt;

        for (int ruleloop = ProgramVerifyCheck; ruleloop < LastTestSPCRule; ruleloop++)
        {
          if (!CheckSPCRule( (TISPCRuleTypes) ruleloop))
          {
            fprintf(stdout, STR_WARNING_BANNER);
            fprintf(stdout, "MIDLOT SPC CHECK HAS FAILED %s RuleNum %s\n", TISPCRules[ruleloop].rulename, TISPCRules[ruleloop].rulenumber);
            sprintf(mlstr, "SPCMidLot fail %4s %s", TISPCRules[ruleloop].rulenumber, TISPCRules[ruleloop].rulename);
            if (ruleloop == UTTMatch)
            {
              testertotal = GetTotalTested();
              fprintf(stdout, "The Tester Has Tested %d Devices\n", testertotal);
              fprintf(stdout, "UTT is %d Devices\n", TIUTT);
              fprintf(stdout, "UTT CAN NOT BE MORE THAN AMOUNT TESTED ON HANDLER/TESTER\n");
            }
            status = FALSE;
            break;
          }
	}
        if (!status)
        {
          EndLot("YES", Rule10NO);
          prompt << " 1. STOP TEST OF THIS LOT WILL HAPPEN AUTOMATICALLY.\n"
	         << " 2. UNLOAD HANDLER.\n"
	         << " 3. START 100%% FINAL TEST OF THE LOT.\n"
	         << "Press <ENTER> when you have understood the above.\n";

          TesterProfile(mlstr, SPC_RULES_STOP_BEGIN);
          AskStrTimed(prompt);
          TesterProfile("SPC Mid Lot fail end", SPC_RULES_STOP_END);
          SetEnvisionParam("SEG_END_REASON.Typ.TIGlobalTypes", "MIDLOT_SPCFAIL");
        }
}



/*****************************************************************************
* *** LoadBoardCheckSPC ***
*
*  DESCRIPTION:
*	Called to check to see whether the handler is still in control from the
*	time when it was originally setup.
*	1. During the UTT/2 testing of the lot.
*	2. During the EndLot procedure.
*****************************************************************************/
void LoadBoardCheckSPC(ProgramPosition position)
{
  if (SPCRulesEnabled)
  {
	if (strcmp(LoadBoardIDStart, CurrentLoadBoardID) != 0)                             // Rule 30B
	{
		fprintf(stdout, "The LoadBoard has been changed from LBID=%s to LBID=%s.\n", LoadBoardIDStart, CurrentLoadBoardID);
                if (position == StartOfLot) 
                {
		  FailSPCRule(SameLoadBoardForSVC, "The LoadBoard was changed during Site Map Verification from LBID=%s to LBID=%s", LoadBoardIDStart, CurrentLoadBoardID);
		}
		else if ((position == DuringLot) || (position == EndOfLot))
                {
		  FailSPCRule(SameLoadBoardDuringLot, "The LoadBoard was changed during the lot from LBID=%s to LBID=%s", LoadBoardIDStart, CurrentLoadBoardID);
		}
	}
  }
}



/*****************************************************************************
* *** HandlerCheckSPC ***
*
*  DESCRIPTION:
*	Called to check to see whether the handler is still in control from the
*	time when it was originally setup.
*	1. During the UTT/2 testing of the lot.
*	2. During the EndLot procedure.
*****************************************************************************/
void HandlerCheckSPC(ProgramPosition position)
{
  if (SPCRulesEnabled)
  {

	if (!CurrHandler->HandlerCheckTempSetPoint(TITestTempValue+TIHandlerTempOffset))        // Rule 4A
	{
		fprintf(stdout, "The handler temperature does not match program temperature.\n");
		FailSPCRule(HandlerTempSetting, "Handler Temp does not match %d", (TITestTempValue+TIHandlerTempOffset));
	}
	if (!CurrHandler->HandlerCheckHighGuard(HandlerGuardBand))                              // Rule 5
	{
		fprintf(stdout, "The handler high guardband is not set to +%dC.\n", HandlerGuardBand);
		FailSPCRule(HandlerGuardBandSetting, "High GB wrong");
	}
	if (!CurrHandler->HandlerCheckLowGuard(HandlerGuardBand))                               // Rule 5
	{
		fprintf(stdout, "The handler low guardband is not set to -%dC.\n", HandlerGuardBand);
		FailSPCRule(HandlerGuardBandSetting, "Low GB wrong");
	}
	if (!CurrHandler->HandlerCheckSoakTime(HandlerSoakTime))                                // Rule 6
	{
		fprintf(stdout, "The handler soaktime is not set to %d seconds.\n", HandlerSoakTime);
		FailSPCRule(HandlerSoakTimeSetting, "Soaktime is -- %f", CurrHandler->HandlerGetSoakTime());
	}
	if (!CurrHandler->HandlerCheckTempEnabled())                                            // Rule 4B
	{
		fprintf(stdout, "The handler is not set to test at temperature.\n");
		FailSPCRule(HandlerTempEnabled, "Temp not enabled");
	}
	if (!CurrHandler->HandlerCheckStorageEnabled())                                         // Rule 4C
	{
		fprintf(stdout, "The handler storage is not enabled on the handler.\n");
		FailSPCRule(HandlerTempStorageEnabled, "Storage disabled");
	}
	if (!CurrHandler->HandlerCheckAutoReprobe())                                            // Rule 7
	{
		fprintf(stdout, "The handler reprobe options are enabled.\n");
		FailSPCRule(HandlerReprobeSetting, "AutoReprobe set on some bins");
	}
	if (!CurrHandler->HandlerCheckHandlerSetups())                                          // Rule 2B
	{
		fprintf(stdout, "Incorrect handler setups.\n");
		FailSPCRule(HandlerVerifyHandlerModes, "HandlerCheckHandlerSetups failed");
	}
	if (!CurrHandler->HandlerCheckType())                                                   // Rule 2C
	{
		fprintf(stdout, "The handler type does not match selected type.\n");
		FailSPCRule(HandlerCheckType, "HandlerCheckType failed");
	}
	if (!CurrHandler->HandlerCheckSiteMap(SiteMapCheckSavedSiteMap, TINumLoadedSites, SiteMapCheckInitDone))  // Rule 23B
	{
		fprintf(stdout, "The handler site map does not match the verified or expected map.\n");
		FailSPCRule(HandlerSiteMapCheck, "HandlerCheckSiteMap failed");
	}
	if (!CurrHandler->HandlerCheckMaxLostUnits(TIUTT))                                     // Rule 32
	{
		fprintf(stdout, "Maximum Lost Units exceeded\n");
		FailSPCRule(MaximumLostUnits, "MaximumLostUnits exceeded");
	}
	if (!HandlerSecurityLevelCheckSPC(position))                                          // Rule 33
	{
		fprintf(stdout, "Handler Security not at Operator Level\n");
		FailSPCRule(HandlerSecurityLevelCheck, "Handler Security not at Operator Level");
	}
        if (!HandlerDisabledSitesCheckSPC(position))
	{
		fprintf(stdout, "Handler Sites have been DISABLED since LotStart\n");
		FailSPCRule(VerifiedSiteDisabled, "Handler Sites have been DISABLED since LotStart");
	}
  }
}



/*****************************************************************************
* *** ProgramCheckSPC ***
*
*  DESCRIPTION:
*	Called to check to see whether the program is loaded correctly with no
*	Modifications and no Engineering tools up.
*	1. At load time.
*	2. During the UTT/2 testing of the lot.
*	3. During the EndLot procedure.
*****************************************************************************/
void ProgramCheckSPC(boolean afterlotstart, ProgramPosition position)
{
        boolean progcheckstatus;
        progcheckstatus = TRUE;
        if (!afterlotstart && !IsSetInLotInfo("PROGRAM_NAME"))                 // Only do operator check at LotStart if not in lotinfo1
        {
	  if (!ProgramVerifyCheckRoutine()) 
	  {
		fprintf(stdout, "The test program was not verified correctly.\n");
		fprintf(stdout, "This is not allowed for lots tested with SPC\n");
		fprintf(stdout, "Please EXIT the program and reload the correct program.\n");
		FailSPCRule(ProgramVerifyCheck, "Rule 1A: ProgramVerification rule violation");
                progcheckstatus = FALSE;
	  }
        }

        if (!ProgramModificationCheckRoutine()) 
	{
		fprintf(stdout, "The test program has been modified interactively.\n");
		fprintf(stdout, "This is not allowed for lots tested with SPC\n");
		fprintf(stdout, "Please EXIT the program and reload the correct program.\n");
		FailSPCRule(ProgramModificationCheck, "Rule 1B: ProgramModification rule violation");
                progcheckstatus = FALSE;
	}
	if (!EngineeringToolsCheckRoutine()) 
	{
		fprintf(stdout, "Engineering Tools are running.\n");
		fprintf(stdout, "This is not allowed for lots tested with SPC\n");
		fprintf(stdout, "Please EXIT the program and reload with no EngineeringTools\n");
		FailSPCRule(EngineeringToolsCheck, "Rule 1C: EngineeringTools rule violation");
                progcheckstatus = FALSE;
	}
        if (position == StartOfLot) 
        {
          int binsok = CheckAllBinRecords();
          if (binsok == 4)
          {
		fprintf(stdout, "MIXED GOOD/BAD BIN Setups.\n");
		fprintf(stdout, "This is not allowed for lots tested with SPC.\n");
		fprintf(stdout, "Please EXIT the program and correct the problem. \n");
		FailSPCRule(TesterHardBinMixing, "Rule 1E: Mixed Tester HardBins");
                progcheckstatus = FALSE;
          }
          else if (binsok != 1)
          {
		fprintf(stdout, "Illegal Tester BIN Setups.\n");
		fprintf(stdout, "This is not allowed for lots tested with SPC.\n");
		fprintf(stdout, "Please EXIT the program and correct the problem. \n");
		FailSPCRule(TesterLegalHardBins, "Rule 1F: Illegal Tester BIN settups");
                progcheckstatus = FALSE;
          }
        }
        if (!progcheckstatus)
        {
          if (TILotType == EngineeringLot) 
          {
            if (AskYNTimed("ENGINEERING MODE : Do you wish to ignore the fail and continue (Y/N)"))
            {
              progcheckstatus = TRUE;
              return;
            }
          }
          DeleteAndExit(SUCCESS_EXIT, "ProgramCheckSPC EXIT");
        }
}

/*****************************************************************************
* *** SPCIllegalEntryPoint ***
*
*  DESCRIPTION:
*	Called by enVision entry points that are illegal for TestSPC
*	1. Overlay
*	2. Save
*****************************************************************************/
void SPCIllegalEntryPoint(const char *epmsg)
{
        if (SPCRulesEnabled) 
	{
          fprintf(stdout, "ILLEGAL enVision Entry Point for TestSPC /%s/.\n", epmsg);
          fprintf(stdout, "This is not allowed for lots tested with SPC\n");
          fprintf(stdout, "Please EXIT the program and reload the correct program.\n");
          FailSPCRule(ProgramModificationCheck, "Rule 1D: EntryPoint violation /%50.50s/", epmsg);
	}
}



/*****************************************************************************
* *** TesterCheckSPC ***
*
*  DESCRIPTION:
*	Called to check to see if all Tester Rules are OK. 
*****************************************************************************/
void TesterCheckSPC(ProgramPosition position)
{
  zstr prompt;
  boolean rtnval = TRUE;
  if (SPCRulesEnabled)
  {
    switch (position)
    {
      case StartOfLot: while (!TesterClockCheckSPC()) 
                       {
                         fprintf(stdout, "The tester clock time is not correct.\n");
                         fprintf(stdout, "Please correct the tester clock time.\n");
                         if (!AskYNTimed("Do you wish to retry the check (N to quit)?", TRUE))
                         {
                           TesterProfile("Fail TesterHostTime 37A", SPC_RULES_STOP_END);
                           FailSPCRule(TesterHostTimeOK, "Rule 37A: TesterHostTime rule violation");
                           DeleteAndExit(SUCCESS_EXIT, "TesterHostTimeFail EXIT");
                         }
                       }
                       while (!TesterClockCheckSPC()) 
                       {
                         fprintf(stdout, "The TestWare host clock time is not correct.\n");
                         fprintf(stdout, "Please correct the tester clock time.\n");
                         if (!AskYNTimed("Do you wish to retry the check (N to quit)?", TRUE))
                         {
                           TesterProfile("Fail TesterHostTime 37B", SPC_RULES_STOP_END);
                           FailSPCRule(TesterHostTimeOK, "Rule 37B: TestWareHostTime rule violation");
                           DeleteAndExit(SUCCESS_EXIT, "TestWareHostTimeFail EXIT");
                         }
                       }
                       break;
      case DuringLot:  rtnval = TRUE;
                       break;
      case EndOfLot:   rtnval = TRUE;
                       break;
      default : ;
    }
  }
}



/*****************************************************************************
* *** HandlerBinCheckSPC ***
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerBinCheckSPC(boolean testinprogress)
{
	int matchtries;
	boolean matchresult = FALSE;
	const int MAXTRIES = 5;
        char handlerstatus[HANDLERSTRSIZE];
        int testerbins[HANDLERBINSIZE];
        int testercount;
        char failstr[HANDLERSTRSIZE];

        fprintf(stdout,  "\n\n");
        fprintf(stdout,  "*****************************************************\n");
        fprintf(stdout,  "*****************************************************\n");
        fprintf(stdout,  "VERIFYING TESTER AND HANDLER BIN COUNTS MATCH\n\n");

        testercount = GetTotalHardBinArray(testerbins);
	for (matchtries = 1;  matchtries <= MAXTRIES ;matchtries++)
	{

		TIWaitDelay(HANDLERBINWAIT*matchtries);
                matchresult = CurrHandler->HandlerBinCompareTester(testercount, testerbins, failstr);
                if (matchresult)
                {
                  break;
                }
	}
	if (matchresult) 
		fprintf(stdout, "Verified all Tester and Handler BinCounts Match on try %d\n", matchtries);
	else if (testinprogress) 
	{
		fprintf(stdout, STR_WARNING_BANNER);
		fprintf(stdout, "Tester and Handler Bin Counts DO NOT MATCH %s\n", failstr);
		fprintf(stdout, "This may be because Handler Status is %s\n ", TIOEEEventTypeStr(CurrHandler->HandlerGetHandlerStatus(handlerstatus)));
		fprintf(stdout, "No TestSPC fail will be generated now, but this will be checked again.\n");
		fprintf(stdout, "**********************************************************************\n");
	}
	else
	{
		fprintf(stdout, "\n");
		fprintf(stdout, "******************************************\n");
		fprintf(stdout, "Tester and Handler Bin Counts DO NOT MATCH %s\n", failstr);
		fprintf(stdout, "This will cause an SPC Rule 11 FAIL\n");
		fprintf(stdout, "******************************************\n");
		if (CheckSPCRule(TesterHandlerBinMatch))          /* Stop for input on first fail */
		{
                        FailSPCRule(TesterHandlerBinMatch, "HandlerBinCheckSPC FAIL %s", failstr);
                        zstr prompt;
                        prompt.reset();
			prompt << "Please be sure the problem that caused this is corrected now.\n"
			       << "When the problem is corrected, you must:\n"
			       << "    1. Empty all units from the handler\n"
			       << "    2. Use NewLot (\"N\") option in Main Menu to restart the lot\n"
			       << "    3. Retest ALL UNITS in the lot\n"
			       << "Press <ENTER> when you have understood the above.\n";
			TesterProfile("HandlerBinCheck fail", SPC_RULES_STOP_BEGIN);
			AskStrTimed(prompt);
			TesterProfile("HandlerBinCheck fail end", SPC_RULES_STOP_END);
		}
	}
}


/*****************************************************************************
* *** HandlerSortCheckSPC***
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerSortCheckSPC(boolean testinprogress)
{
	int matchtries;
	boolean matchresult = FALSE;
	const int MAXTRIES = 5;
        int testerbins[HANDLERBINSIZE];
        int testercount;
        char failstr[HANDLERSTRSIZE];

        int matchlimit = CurrHandler->GetMaxHandlerRule28MissingUnitsAllowed();

        fprintf(stdout,  "\n\n");
        fprintf(stdout,  "*****************************************************\n");
        fprintf(stdout,  "*****************************************************\n");
        fprintf(stdout,  "VERIFYING TESTER AND HANDLER SORT COUNTS MATCH\n\n");

        testercount = GetTotalHardBinArray(testerbins);
	for (matchtries = 1;  matchtries <= MAXTRIES ;matchtries++)
	{

		TIWaitDelay(HANDLERBINWAIT*matchtries);
                matchresult = CurrHandler->HandlerSortCompareTester(testercount, testerbins, matchlimit, failstr);
                if (matchresult)
                {
                  break;
                }
	}
	if (matchresult) 
		fprintf(stdout, "Verified all Tester and Handler Sort Counts Match on try %d\n", matchtries);
	else if (testinprogress) 
	{
		fprintf(stdout, STR_WARNING_BANNER);
		fprintf(stdout, "Tester and Handler Sort Counts DO NOT MATCH %s\n", failstr);
		fprintf(stdout, "No TestSPC fail will be generated now, but this will be checked again.\n");
		fprintf(stdout, "**********************************************************************\n");
	}
	else
	{
		fprintf(stdout, "\n");
		fprintf(stdout, "******************************************\n");
		fprintf(stdout, "Tester and Handler Sort Counts DO NOT MATCH %s\n", failstr);
		fprintf(stdout, "This will cause an SPC Rule 28 FAIL\n");
		fprintf(stdout, "******************************************\n");
		if (CheckSPCRule(HandlerSortBinCountCheck))          /* Stop for input on first fail */
		{
                        FailSPCRule(HandlerSortBinCountCheck, "HandlerSortCheckSPC FAIL %s", failstr);
                        zstr prompt;
                        prompt.reset();
			prompt << "Please be sure the problem that caused this is corrected now.\n"
			       << "When the problem is corrected, you must:\n"
			       << "    1. Empty all units from the handler\n"
			       << "    2. Use NewLot (\"N\") option in Main Menu to restart the lot\n"
			       << "    3. Retest ALL UNITS in the lot\n"
			       << "Press <ENTER> when you have understood the above.\n";

			TesterProfile("HandlerSortCheck fail", SPC_RULES_STOP_BEGIN);
			AskStrTimed(prompt);
			TesterProfile("HandlerSortCheck fail end", SPC_RULES_STOP_END);
		}
	}
}


/*****************************************************************************
* *** RunMiniDiagsAndBoardCheck
*
* DESCRIPTION:
*      This routine will check for parts in the handler, take appropriate 
*      handler actions to ensure no parts in sockets, then run MiniDiags 
*      and BoardCheck
*
*****************************************************************************/
void RunMiniDiagsAndBoardCheck(ProgramPosition position)
{
  char response[HANDLERSTRSIZE];
  HandlerQuery("^CE", response, TRUE);	// check if their are any parts
  if (CurrHandler->IsDutInSocketCE(response)) 
  {
    if (CurrHandler->HandlerRetractAllDevices(TINumLoadedSites)) 
    {
      fprintf(stdout, "HandlerRetracted All Devices \n\n");
      MiniDiagsCheckRoutine(position);
      DutBoardCheckRoutine(position);
      if (CurrHandler->HandlerInsertAllDevices(TINumLoadedSites, TesterObjects.TestProgramLoadComplete))
        fprintf(stdout, "HandlerInserted All Devices \n\n");
      else
      {
        fprintf(stdout, "Handler unable to insert devices.  \n\n");
      }
    }
    else
    {
      fprintf(stdout, "Handler unable to retract devices for MiniDiags and BoardCheck. MiniDiags will FAIL.\n");
      FailSPCRule(position == StartOfLot ? LoadTimeMiniDiags : EndLotMiniDiags, "Handler Retract Devices fail prevented MiniDiags");
    }
  }
  else
  {
    if (CurrHandler->HandlerSetIntocontactor(TRUE)) 
    {
      MiniDiagsCheckRoutine(position);
      DutBoardCheckRoutine(position);
      if (!CurrHandler->HandlerSetIntocontactor(FALSE)) 
        fprintf(stdout, "Could not re-enable contactor\n");
    }
    else
    {
      fprintf(stdout, "Could not disable contactor. MiniDiags will FAIL.\n");
      fprintf(stdout, "Handler unable to disable contactor for MiniDiags and BoardCheck. MiniDiags will FAIL.\n");
      FailSPCRule(position == StartOfLot ? LoadTimeMiniDiags : EndLotMiniDiags, "Handler intocontactor fail prevented MiniDiags");
    }
  }
}

/*****************************************************************************
* *** MiniDiagsCheckRoutine ***
*
*  DESCRIPTION:
*	Called:
*		1. At the beginning of program execution when testing =FALSE.
*		2. When Half of the lot number (UTT) is reached.
*		3. At the end of program execution when going to a newlot
*	This code waits for a device to be in the socket before running this routine
*	during conditions 1 and 2 listed above.  Condition 3 is done after all the
*	devices are finished testing so we do not have to worry about devices being
*	in the socket.
*****************************************************************************/
void MiniDiagsCheckRoutine(ProgramPosition position)
{
    zstr prompt;
    if (OnHardware())
	switch (position)
	{
		case StartOfLot:
			if (!MiniDiagsStatus.mdresult || ((time(0) - MiniDiagsStatus.mdtime) > MINIDIAGS_MIDLOT_TIME)) 
			{
				if (!MiniDiagsStatus.mdresult)
                                  fprintf(stdout, TesterObjects.TIStandardInitializationComplete ? 
                                     "MiniDiags is running for PROGRAM LOAD.\n" : "MiniDiags is running because previous EndOfLot MiniDiags FAILED.\n");
				else
                                  fprintf(stdout, "Previous EndOfLot MiniDiags was more than %ds ago.\n", MINIDIAGS_MIDLOT_TIME);
				fprintf(stdout, "Running StartOfLot MiniDiags now. Please wait 2 minutes\n");
				if (!MiniDiags("SPCStartLot", FunctionalVerification))
				{
					FailSPCRule(LoadTimeMiniDiags, "Load time MiniDiags");
					fprintf(stdout, "%s\n", STR_WARNING_BANNER);
                                        prompt.reset();
					prompt << "The Tester MiniDiags has failed.\n"
					       << "The Lot will fail Rule17 if you continue\n"
					       << "Please get R&M\n"
					       << "Press <ENTER> when complete\n";
					TesterProfile("StartLot MiniDiags fail", SPC_RULES_STOP_BEGIN);
					AskStrTimed(prompt);
					TesterProfile("StartLot MiniDiags fail end", SPC_RULES_STOP_END);
				}
                                else
                                {
                                        PassSPCRule(LoadTimeMiniDiags);
                                }
			}
			break;
		case DuringLot: 
			fprintf(stdout, "MiniDiags Running at MidLot of program. Please Wait for 2 Minutes\n");
			if (!MiniDiags("SPCMidLot", FunctionalVerification)) 
			{
				FailSPCRule(RunTimeMiniDiags, "Midlot MiniDiags");
                                prompt.reset();
				prompt << "The Tester MiniDiags has failed.\n"
				       << "Please get R&M\n"
				       << "Press <ENTER> when complete\n";
				TesterProfile("MidLot MiniDiags fail", SPC_RULES_STOP_BEGIN);
				AskStrTimed(prompt);
				TesterProfile("MidLot MiniDiags fail end", SPC_RULES_STOP_END);
			}
			break;
		case EndOfLot:
			fprintf(stdout, "MiniDiags Running at EndLot of program. Please Wait for 2 Minutes\n");
			if (!(MiniDiags("SPCEndLot", FunctionalVerification))) 
			{
				FailSPCRule(EndLotMiniDiags, "Endlot MiniDiags");
                                prompt.reset();
				prompt << "The Tester MiniDiags has failed.\n"
				       << "Please get R&M\n"
				       << "Press <ENTER> when complete\n";
				TesterProfile("EndLot MiniDiags fail", SPC_RULES_STOP_BEGIN);
				AskStrTimed(prompt);
				TesterProfile("EndLot MiniDiags fail end", SPC_RULES_STOP_END);
			}
			break;
		default:fprintf(stdout, "Invalid Program Position\n"); break;
	} // switch
}



/*****************************************************************************
* *** DutBoardCheckRoutine ***
*
*  DESCRIPTION:
*	Called:
*		1. At the beginning of program execution when testing =FALSE.
*		2. When Half of the lot number (UTT) +25 is reached.
*		3. At the end of program execution when going to a newlot
*	This runs the device specific code that is located in the users test program
*****************************************************************************/
void DutBoardCheckRoutine(ProgramPosition position)
{
  zstr prompt;
  int boardcheckpass = 0;
  int boardcheckfail = 0;
  int SOL_BOARDCHECK_TRIES;
  char failmsg[256];
  if (TILotType == EngineeringLot) { SOL_BOARDCHECK_TRIES = 1; }
  else { SOL_BOARDCHECK_TRIES = 5; }
  if (OnHardware())
  {
    fprintf(stdout, "DutBoardCheck Running at %d\n", position);
    switch (position)
    {
		case StartOfLot:
                        do 
                        {
                          boardcheckpass = 0;
                          boardcheckfail = 0;
                          for (int ii=1; ii<= SOL_BOARDCHECK_TRIES; ii++)          // Loop runs BoardCheck 
                          {                                                        // multiple times to make Start Of 
                            if (BoardCheck()) { boardcheckpass++; }                // Lot more stringent than Mid/EndLot
                            else              { boardcheckfail++; }
                            ms_sleep(100);                                         // Board Cooldown time, just in case
                          }
                          sprintf(failmsg, "StartLot BdChk FAIL %d/%d tries", boardcheckfail, SOL_BOARDCHECK_TRIES);
                          if (boardcheckpass < SOL_BOARDCHECK_TRIES)
                          {
                            TesterProfile("StartLot BoardCheck fail", SPC_RULES_STOP_BEGIN);
                            fprintf(stdout, "The DutBoard has failed self check.\n");
                            fprintf(stdout, "BoardCheck ATTEMPTS = %d : PASS = %d : FAIL = %d\n", 
                                                                    SOL_BOARDCHECK_TRIES, boardcheckpass, boardcheckfail);
                            fprintf(stdout, "Please fix or replace DutBoard\n");
                            if (TILotType == EngineeringLot) 
                            {
                              if (AskYNTimed("ENGINEERING MODE : Do you wish to ignore the fail and continue (Y/N)"))
                              {
                                TesterProfile(failmsg, SPC_RULES_STOP_END);
                                break;
                              }
                            }
                            if (!AskYNTimed("Do you wish to retry the check (N to quit)?", TRUE))
                            {
                              TesterProfile(failmsg, SPC_RULES_STOP_END);
                              FailSPCRule(LoadTimeBoardCheck, "LoadTime BoardCheck");
                              DeleteAndExit(SUCCESS_EXIT, "BoardCheckFail EXIT");
                            }
                            TesterProfile(failmsg, SPC_RULES_STOP_END);
                          }
                        } while (boardcheckpass < SOL_BOARDCHECK_TRIES);
			fprintf(stdout, "DutBoardCheckRoutine Has Passed at %d\n", position);
                        PassSPCRule(LoadTimeBoardCheck);
                        strcpy(LoadBoardIDStart, CurrentLoadBoardID);
                        if (!TIValidateLoadBoardID(LoadBoardIDStart))
                        {
                          prompt.reset();
                          prompt << "The EEPROM Programmed LoadBoard ID is illegal.\n"
                                 << "A bad LBID may cause program crash or TestWare hang.\n"
                                 << "Press <ENTER> to continue.\n";
                          TesterProfile("Invalid LoadBoardID", SPC_RULES_STOP_BEGIN);
                          AskStrTimed(prompt);
                          TesterProfile("Invalid LoadBoardID end", SPC_RULES_STOP_END);
                        }
                        if (CheckForCalAtLotChange()) { RunLoadBoardCalibration("AutoCal at LotStart"); }
			break;
		case DuringLot: 
			if (!BoardCheck()) 
			{
				FailSPCRule(RunTimeBoardCheck, "MidLot BoardCheck");
                                prompt.reset();
				prompt << "The DutBoard has failed self check.\n"
				       << "Please fix the Dutboard, this error has required 100%% retest\n"
				       << "Press <ENTER> when complete\n";
				TesterProfile("MidLot BoardCheck fail", SPC_RULES_STOP_BEGIN);
				AskStrTimed(prompt);
				TesterProfile("MidLot BoardCheck fail end", SPC_RULES_STOP_END);
			}
			else
				fprintf(stdout, "DutBoardCheckRoutine Has Passed at %d\n", position);
			break;
		case EndOfLot:
			if (!BoardCheck()) 
			{
				FailSPCRule(EndLotBoardCheck, "EndLot BoardCheck");
                                prompt.reset();
				prompt << "The DutBoard has failed self check.\n"
				       << "Please fix the Dutboard, this error has requires 100%% retest\n"
				       << "Press <ENTER> when complete\n";
				TesterProfile("EndLot BoardCheck fail", SPC_RULES_STOP_BEGIN);
				AskStrTimed(prompt);
				TesterProfile("EndLot BoardCheck fail end", SPC_RULES_STOP_END);
			}
			else
				fprintf(stdout, "DutBoardCheckRoutine Has Passed at %d\n", position);
			break;
		default:
			fprintf(stdout, "Invalid Program Position\n"); break;
    } // switch    
  }
}



/*****************************************************************************
* *** WaitForHandler ***
*
*  DESCRIPTION:
*	Retracts devices.
*****************************************************************************/
void WaitForHandler()
{
        const int MAXTRIES = 5;
	boolean savetiscreenprint = TIScreenPrint;
	TIScreenPrint = FALSE;
	TIWaitDelay(HANDLERBINWAIT);	// Give handler time to bin last unit

	while (!CurrHandler->HandlerHasParts())
	{
		fprintf(stdout, "Waiting for a device to be inserted into the contactor.\n");
		TIWaitDelay(HANDLERINSERTWAIT);
	}
        TIWaitDelay(HANDLERINSERTWAIT);        // Give handler time before issuing another move command

        int retractattempts=0;
        boolean partsincontactor = TRUE;
        do 
        {
          retractattempts++;
          if (!CurrHandler->HandlerRetractAllDevices(TINumLoadedSites))  
          {  fprintf(stdout, "Not able to retract devices.\n");
             TIWaitDelay(HANDLERINSERTWAIT);
          }
          else
          {
            int checkattempts = 0;
            do
            {
              checkattempts++;
              if (HandlerHasNoParts())
              {
                partsincontactor = FALSE;
              }
              else
              {
                partsincontactor = TRUE;
                fprintf(stdout, "Waiting for OPEN SOCKET\n");
                TIWaitDelay(HANDLERINSERTWAIT);
              }
            } while ((checkattempts <= MAXTRIES) && partsincontactor);

          }
        } while ((retractattempts <= MAXTRIES) && partsincontactor);
        if (partsincontactor)
        {
          zstr prompt;
          prompt << "FAILED to retract units from handler after " << MAXTRIES <<  " tries.\n"
                 << "Please retract units manually from the handler console.\n"
                 << "You must do this or MiniDiags and BoardCheck will fail.\n"
                 << "Press <ENTER> when complete.\n";
          TesterProfile("Retract failed", SPC_RULES_STOP_BEGIN);
          AskStrTimed(prompt);
          TesterProfile("Retract failed end", SPC_RULES_STOP_END);
        }
        else
          TIWaitDelay(SOCKETSETTLINGDLY);

	TIScreenPrint = savetiscreenprint;
} // WaitForHandler



/*****************************************************************************
* *** EngineeringToolsCheckRoutine ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean EngineeringToolsCheckRoutine()
{
        char* checkstr = "/u/TI_apps/enVision/stdprogram/killalloptools";
        int checkint;
        if (access(checkstr, X_OK) != 0)
        {
           LogSPCRuleFail(TISPCRules[EngineeringToolsCheck].rulenumber, "File %s missing, errno = %d", checkstr, errno);
           TesterProfile("EngineeringToolsCheck fail", SPC_RULES_STOP_BEGIN);
           TesterProfile("EngineeringToolsCheck fail end", SPC_RULES_STOP_END);
           return FALSE;
        }
        if ((checkint = system(checkstr)) == 0)
	{ 
           return TRUE;
	}
        else
	{ 
           LogSPCRuleFail(TISPCRules[EngineeringToolsCheck].rulenumber, "EngineeringToolsCheckRoutine return = %d", checkint);
           TesterProfile("EngineeringToolsCheck fail", SPC_RULES_STOP_BEGIN);
           TesterProfile("EngineeringToolsCheck fail end", SPC_RULES_STOP_END);
           return FALSE;
	}
}

/*****************************************************************************
* *** ProgramVerifyCheckRoutine ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean ProgramVerifyCheckRoutine()
{
	char	        programinput[80] = "";
	char*	        tmpprograminput;
	char* 	        tmpdeviceprogram;
        int             tries = 0;
	boolean ProgramVerifyCheckRoutine_result = FALSE;
        TesterProfile("ProgramVerify prompt", OPERATOR_INPUT_BEGIN);
        do
        { 
                zstr prompt;
                prompt.reset();
		prompt << "\n\n*************************************************\n"
		       << "Verifying that the correct test program is loaded\n"
		       << "This is try number " << tries+1 << "\n"
                       << "Please enter the program from PTSS traveler ";
	        strncpy(programinput, AskStr(prompt, "", 1, 80, NO_TIMEOUT),sizeof(programinput)-1);

		fprintf(stdout, "*************************************************\n");
		tmpdeviceprogram = strtok(deviceprogram, ".");
		tmpprograminput = strtok(programinput, ".");
		if (((tmpdeviceprogram != NULL) && (tmpprograminput != NULL)) && strcasecmp(tmpdeviceprogram, tmpprograminput) == 0)
		{
			ProgramVerifyCheckRoutine_result= TRUE;
			break;
		}
                else
                {
                        prompt.reset();
                        prompt << "\n\n*************************************************\n"
                               << "Program Verification FAILED. Operator Entry did not match Loaded Program\n"
                               << "Try Again?";
                        if (!AskYN(prompt))
                        {
                          break;
                        }                 
                }
        } while (!ProgramVerifyCheckRoutine_result);
        TesterProfile("ProgramVerify prompt end", OPERATOR_INPUT_END);
	if (!ProgramVerifyCheckRoutine_result)
	{
		fprintf(stdout, STR_WARNING_BANNER);
                fflush(stdout);
                zstr prompt;
		prompt << "\n\n\nThe Test Program Name has NOT BEEN VERIFIED.\n"
		       << "TestSPC Rules 1 WILL FAIL.\n"
		       << "Press <ENTER> when you have understood the above.\n";
		TesterProfile("ProgramVerify fail", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("ProgramVerify fail end", SPC_RULES_STOP_END);
 		LogSPCRuleFail(TISPCRules[ProgramVerifyCheck].rulenumber, "Rule 1A: ProgramVerifyCheckRoutine,%s,%s",deviceprogram,programinput);
	}
	return ProgramVerifyCheckRoutine_result;
}



/*****************************************************************************
* *** SPCAbortLot ***
*
*  DESCRIPTION:
*    Logs aborted TestSPC lots to the abort file
*****************************************************************************/
void SPCAbortLot()
{
	FILE *fp;
        fp = fopen(SPCVerificationFile, "r");
        if (fp)
          {  char spcoutfile[256];
             memset(spcoutfile,0x00,sizeof(spcoutfile)-1);
             fscanf(fp, "%s", spcoutfile);
             fclose(fp);
             strcat(spcoutfile, "_abort");

             char datetime[128];
             time_t tt = time(0);
             strftime(datetime, DATETIME_BUF_SIZE, "%H:%M %d %b", localtime(&tt));
             char outstr[512];
             sprintf(outstr, "%-7s %-12.12s %-6.6s %-11.11s %12.12s %5d       ABORTED.",
                              TISMS370Lot.ptr(), TIDeviceType, TIOperatorName.ptr(), TesterName, 
                              datetime, TIUTT);
             WriteTIFile(spcoutfile, "a", outstr, NOROLLOVER);
          }
        else
          fprintf(stdout,  "WARNING - File Access failed for SPC file %s\n", SPCVerificationFile);
        SetEnvisionParam("SPC_STATUS.Typ.TIGlobalTypes", "FAIL");
        SPCRulesEnabled = FALSE;

}

/*****************************************************************************
* *** ProgramModificationCheckRoutine ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean ProgramModificationCheckRoutine()
{
  if (CheckForInteractiveProgramChanges())
  {
    return TRUE;
  }
  else
  {
    TesterProfile("InteractiveProgramModifications fail", SPC_RULES_STOP_BEGIN);
    TesterProfile("InteractiveProgramModifications fail end", SPC_RULES_STOP_END);
    return FALSE;
  }
}

/*****************************************************************************
* *** ProgramUpdateCheckRoutine ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean ProgramUpdateCheckRoutine()
{
    char hostname[80];
    gethostname(hostname, 80);
    if (strcmp(hostname, TesterName) == 0)        // Only do if on tester (hostname = TesterName)
    {
      if (CheckForSavedProgramChanges())
      {
        return TRUE;
      }
      else
      {
        TesterProfile("ProgramUpdatedSinceRelease fail", SPC_RULES_STOP_BEGIN);
        TesterProfile("ProgramUpdatedSinceRelease fail end", SPC_RULES_STOP_END);
        return FALSE;
      }
    }
    else
    {
      return TRUE;
    }
}

/*****************************************************************************
* *** LogSPCRuleFails ***
*
*  DESCRIPTION:
*	Logs details of SPC Rule fails to allow continuous improvement of fail rate
*****************************************************************************/
void LogSPCRuleFail(const char* rulenum, const char* rulestring, ...)
{
	char MsgBuf[ERROR_BUF_SIZE];
        char LogBuf[ERROR_BUF_SIZE];
	if (rulestring)
	{
                int  nPrinted=0;
		va_list argp;
	        va_start(argp, rulestring);
	        nPrinted += vsprintf(MsgBuf, rulestring, argp);
		va_end(argp);
		ASSERT(nPrinted < ERROR_BUF_SIZE);
	}
	else { rulestring = ""; }
	char lottype;
	//Make sure TISMS370Lot is stored as a string in RunOperatorMenu() - SKPY
	if ( (int) strlen(TISMS370Lot) >= MIN_LOT_NUM_LEN)  // Don't log bogus lot numbers
	{
		switch (TILotType)
		{ 
			case UnknownLot    :  lottype = 'U'; break;
			case ProductionLot :  lottype = 'P'; break;
			case QALot         :  lottype = 'Q'; break;
			case EngineeringLot:  lottype = 'E'; break;
			case DiagnosticLot :  lottype = 'D'; break;
			default            :  lottype = 'X'; break;
		}
                sprintf(LogBuf, "%3s %11s%11s %15s %10s %-8s%c %8s %-40s", rulenum, currentdate(), 
                        currenttime(), TIHandlerTypeStr(TIHandler), deviceprogram, 
                        TISMS370Lot.ptr(), lottype, STR_SPCRULE_LOG_REV, MsgBuf);

                char rulefailfile[MAX_PATH];
                BuildFileNameString(rulefailfile, SPCRuleFailFile, TesterName, headnumber, OnSimulator());
                WriteTIFile(rulefailfile, "a", LogBuf, ROLLOVER);
	}
}

/*****************************************************************************
* *** CheckRetestUTT ***
*
*  DESCRIPTION:
*	Compares expected number of retest units with actual tested, and generates
*	an SPC rule fail if they do not match.
*****************************************************************************/
void CheckRetestUTT(int unitstested)
{
        int expect=RetestNumberUTT-AutoAdjustQuantity;
	if (unitstested != expect)
	{
		FailSPCRule(RetestCheck, "Rule 20C: RetestUTT=%d, AutoAdjust=%d Expect=%d Actual=%d", RetestNumberUTT, AutoAdjustQuantity, expect, unitstested);

		fprintf(stdout, STR_WARNING_BANNER);
                fflush(stdout);
                zstr prompt;
		prompt << "The number of units retested does not equal number of units expected\n"
		       << "Limit of error is " << TestSPCUTTRuleLimit << "%.\n"
		       << "Expected " << RetestNumberUTT << " but actually tested " << unitstested << "\n"
		       << "The Lot will fail Rule 20 if you continue\n" 
		       << "Please be sure the problem that caused this is corrected now.\n"
		       << "When the problem is corrected, you must:\n"
		       << "    1. Empty all units from the handler\n"
		       << "    2. Use NewLot (\"N\") option in Main Menu to restart the lot\n"
		       << "    3. Retest ALL UNITS in the lot\n"
		       << "Press <ENTER> when you have understood the above.\n";
		TesterProfile("Retest UTT fail", SPC_RULES_STOP_BEGIN);
		AskStrTimed(prompt);
		TesterProfile("Retest UTT fail end", SPC_RULES_STOP_END);
	}
}

/*****************************************************************************
* *** HandlerJamCheckSPC ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerJamCheckSPC(const char* jamstring, int jamnumber, boolean pmenu)
{
  boolean rtnstatus = TRUE;
  boolean testinprogress = !pmenu;
  if (CheckSPCRule(HandlerJamCore) && CheckSPCRule(HandlerJamOutput))      // Only check if both jam rules still true
  {
     if (HandlerCheckSPCJamFail(jamstring, jamnumber))                 // If supercritical
     {
        if (!HandlerJamCoreModule(jamstring, "Supercritical", testinprogress))
        {
          FailSPCRule(HandlerJamCore, "Critical Core Jam fail %d", jamstring);
          rtnstatus = false;
        }
        if (!HandlerJamOutputModule(jamstring, "Supercritical", testinprogress))
        {
          FailSPCRule(HandlerJamOutput, "Critical Output Jam fail %d", jamstring);
          rtnstatus = false;
        }
     }
     else if (!HandlerDoorsCheckSPC(jamstring, jamnumber))             // If Door is open
     {
        if (!HandlerJamCoreModule(jamstring, "DoorOpen", testinprogress))
        {
          FailSPCRule(HandlerJamCoreDoorOpened, "DoorOpen Core Jam fail %s", jamstring);
          rtnstatus = false;
        }
        if (!HandlerJamOutputModule(jamstring, "DoorOpen", testinprogress))
        {
          FailSPCRule(HandlerJamOutputDoorOpened, "DoorOpen Output Jam fail %s", jamstring);
          rtnstatus = false;
        }
     }
     else if (pmenu)                                                  // If production menu
     {
        if (!HandlerJamCoreModule(jamstring, "ProdMenu", testinprogress))
        {
          FailSPCRule(HandlerJamCoreProdMenu, "ProductionMenu Core Jam fail %s", jamstring);
          rtnstatus = false;
        }
        if (!HandlerJamOutputModule(jamstring, "ProdMenu", testinprogress))
        {
          FailSPCRule(HandlerJamOutputProdMenu, "ProductionMenu Output Jam fail %s", jamstring);
          rtnstatus = false;
        }
     }
  }
  else if (CurrHandler->IsSPCHandler() && SPCRulesEnabled)  

  {
    fprintf(stdout, STR_WARNING_BANNER);
    fprintf(stdout, "A previous jam has caused this lot to fail TestSPC.\n");
    fprintf(stdout, "Lot should be restarted at this time.\n\n\n");
    fprintf(stdout, "**********************************************************************\n");
  }
  return rtnstatus;
}  

/*****************************************************************************
* *** TestWareDataCheckSPC ***
*
*  DESCRIPTION:
*****************************************************************************/
void TestWareDataCheckSPC(int tdcodestatus, char* tdcodestr)
{
  char *tdcoderesp = '\0';
  int  tdcodeerror;
  switch (tdcodestatus)
  {
    case 0  : return;                                     // Tdcode is in OK state; take no action
    case 1  : switch (GetCurrentTIScreenType())           // Tdcode is in an error state, but not SPC Fail; Clear for RESCREEN
              { 
                case RETEST_REJECTS:
                case RESCREEN_AFTER_LOT_CLOSE: 
                         {
                           tdcodeerror = ReadTdcodeErrorNumber();
                           IgnoreTdcodeError(tdcodeerror);
                           ClearTdcodeErrorFlag();
                           ContinueTdcode();
                           return;
                         }
                default: ;
              }
              return;                                     
    case 13 : switch (GetCurrentTIScreenType())           // Fail Yield rules only for FIRST_PASS and RSF
              { 
                case FIRST_PASS:
                case RESCREEN_ALL:
                case FORCE_LC:
                case RESCREEN_SPC_FAIL:  FailSPCRule(SiteToSiteTest, "Rule13 Fail"); break;
                default: {
                           tdcodeerror = ReadTdcodeErrorNumber();
                           IgnoreTdcodeError(tdcodeerror);
                           ClearTdcodeErrorFlag();
                           ContinueTdcode();
                           return;
                         }
              }
              break;
    case 26 : FailSPCRule(IntegrityTest, "Rule 26 Fail");
    default : ;
  }
  fprintf(stdout, STR_WARNING_BANNER);
  fflush(stdout);
  cout   << "\n\n\nA TestWare DataCheck SPC Rule has FAILED.\n"
         << "TestSPC Rule " << tdcodestatus << " is " << tdcodestr << ".\n"
         << "Press RESET on the TestWare tool bar to CLEAR THE ERROR now.\n";
  do 
  {
    ms_sleep(TDCODE_ERROR_WAIT);
  } while (ReadTdcodeStatusString(tdcoderesp) != 0);     // Wait until Tdcode is in OK state
  StopPollingForStdprogram("TestWareDataCheckSPC Fail");
  TesterProfile("TestWareDataCheckSPC fail", SPC_RULES_STOP_BEGIN);
  TesterProfile("TestWareDataCheck fail end", SPC_RULES_STOP_END);
  StartPollingForStdprogram();
}  

/*****************************************************************************
* *** ReadAndCheckTestWareDataCheck ***
*
*  DESCRIPTION: tdcodestat is 0 if Tdcode is OK or not valid to check. 
*               It is 1 if Tdcoce is in error state for a non-TestSPC Rule. 
                Other values are the failed TestSPC rule. 
*****************************************************************************/
int ReadAndCheckTestWareDataCheck()
{
  boolean promptsent = FALSE;
  char* tdcodestr;
  int tdcodestat = 0;
  char TdcodeWait[20];
  if (TesterObjects.Program->isProgramLoaded())
  {
    if (!TestInProgress)                                                        // If program is RUNNING we know Tdcode is not hung
    {
      memset(TdcodeWait,0x00,sizeof(TdcodeWait)); 
      strncpy(TdcodeWait, GetEnvisionParam("TdcodeWait.Typ"),sizeof(TdcodeWait)-1);
      if (strcasecmp(TdcodeWait, "TRUE") == 0)                                  // EIM has notified we are waiting on Tdcode
      {
        tdcodestat = ReadTdcodeStatusString(tdcodestr);
        TestWareDataCheckSPC(tdcodestat, tdcodestr);
        while (strcasecmp(TdcodeWait, "TRUE") == 0)
        {
            if (!promptsent)
            {
              fprintf(stdout, STR_WARNING_BANNER);
              fprintf(stdout, "\n\n\n\n\n\n\n\n\n\n\nTestWare is in ERROR STATE %s. Press RESET button on TestWare tool bar to clear.\n\n\n\n\n", tdcodestr);
              promptsent = TRUE;
            }
          ms_sleep(TDCODE_ERROR_WAIT);
          strncpy(TdcodeWait, GetEnvisionParam("TdcodeWait.Typ"),sizeof(TdcodeWait)-1);
        }
      }
    }
  }
  return tdcodestat;
}

/*****************************************************************************
* *** HandlerDoorsCheckSPC ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDoorsCheckSPC(const char *jamstr, int jamnum)
{
	boolean result = TRUE;

	if ((strlen(jamstr)!= 0) && !CurrHandler->HandlerCheckDoors()) 
	{
		fprintf(stdout, STR_WARNING_BANNER);
		fprintf(stdout, "Handler Door has been opened during a jam condition.\n");
		fprintf(stdout, "If this is an SPC critical jam condition, a TestSPC failure will occur.\n");
		fprintf(stdout, "Checking the jam status now.\n");
		fprintf(stdout, "Jam number: %d: %s\n", jamnum, jamstr);
		fprintf(stdout, "**********************************************************************\n");
		result = FALSE; 
	}
	return result;
}



/*****************************************************************************
* *** SiteMapCheckSPCInit ***
*
*  DESCRIPTION:
*	Site Map check performed at test program load time ONLY.
*   This routine does all the checking and setup early during program load. 
*****************************************************************************/
void SPCSiteMapCheckInit()
{
    char enabledsites[HANDLERSTRSIZE];
    char *eachsite;
    int  i;
    zstr prompt;
    int isrfs, hnumsites, numdisabledsites;
    int numloadedsites = TINumLoadedSites;

    PassSPCRule(SiteMapOK);    // Reinit rule since we allow another try
    if (CurrHandler->HandlerCheckSiteMapCapability())
    {
      PassSPCRule(HandlerSiteMapCapability);
      if (!SiteMapCheckInitDone)
      {
        if (!CurrHandler->HandlerCheckSiteMapVerifyMode())
        {
          if (!CurrHandler->HandlerCheckEmpty(false)) 
          {
            TesterProfile("SiteMapCheckInit not Empty", SPC_RULES_STOP_BEGIN);
            fprintf(stdout, STR_WARNING_BANNER);
            fflush(stdout);
            zstr prompt;
            prompt << "\n\n\n\n\n\n\nSite Map Check Initialization FAILED Not Empty" << ".\n"
                   << " Please empty the handler, correct the problem, and restart the lot.\n"
                   << " A NewLot is required to reinitialize all settings to allow a new attempt.\n"
                   << " Press <ENTER> when handler is empty.\n";
            do {  
              AskStr(prompt);
            } while (!CurrHandler->HandlerCheckEmpty(false));
            TesterProfile("Site Map Check Init", SPC_RULES_STOP_END);
          }
        }
        strncpy(SiteMapCheckSavedSiteMap, CurrHandler->HandlerGetSiteMap(),sizeof(SiteMapCheckSavedSiteMap)-1);      // Record the SiteMap setting of the handler
        if (strlen(SiteMapCheckSavedSiteMap) == 0)
        {
           fprintf(stdout, STR_WARNING_BANNER);
           fflush(stdout);
           prompt.reset();
           prompt << "\n\n\n\n\n\n\n FAILED to Read Active Site Map from Handler.\n"
                  << " Press <ENTER> to try again.\n";
           do
           {
             TesterProfile("Failed to read SiteMap", SPC_RULES_STOP_BEGIN);
             AskStrTimed(prompt);
             strncpy(SiteMapCheckSavedSiteMap, CurrHandler->HandlerGetSiteMap(),sizeof(SiteMapCheckSavedSiteMap)-1);           
             TesterProfile("Completed retry read SiteMap", SPC_RULES_STOP_END);
           } while (strlen(SiteMapCheckSavedSiteMap) == 0);
        }

        SiteMapNumSites = 0;
        
        for(i=0;i<=MAX_SITES;i++)   //16 sites max for fusion
           SiteMapSitesAvailable[i]=FALSE;
        for(i=0;i<=MAX_SITES;i++)   //16 sites max for fusion
           SiteMapSitesChecked[i]=FALSE;
        for(i=0;i<=MAX_SITES;i++)   //16 sites max for fusion
           SiteMapSiteBin[i]=FALSE;
        fprintf(stdout,"going to get enabled,or sitemap\n"); 

        CurrHandler->HandlerGetEnabledSites(isrfs,hnumsites,enabledsites,numdisabledsites);
        fprintf(stdout,"got enabled,%s, isrfs=%d, hnumsites=%d,numdisabledsites=%d.\n",
                        enabledsites,isrfs,hnumsites,numdisabledsites); 
        SiteMapNumHandlerSites=hnumsites;
        if(strlen(enabledsites) <=0 )
           fprintf(stdout,"Please make sure at least one site is enabled\n"); 
        else
           {

              eachsite=strtok(enabledsites,",;");

              while(eachsite != NULL )
              {
                 SiteMapSitesAvailable[atoi(eachsite)] = TRUE;
                 eachsite=strtok(NULL,",;");
                 SiteMapNumSites++;
              }
              fprintf(stdout,"SiteMapNumSites=%d\n",SiteMapNumSites); 
              if (CurrHandler->HandlerCheckSiteMapVerifyMode())
              {
                SiteMapCheckInitDone=TRUE;
              }
              else if (CurrHandler->HandlerCheckEmpty(false))
              {
                while (!CurrHandler->HandlerSetSiteMapVerifyMode(SVCNUM))
                {
                  fprintf(stdout, STR_WARNING_BANNER);
                  fflush(stdout);
                  prompt.reset();
                  prompt << "\n\n\n\n\n\n\n FAILED to Initialize Handler Site Map Verify mode.\n"
                         << " Press <ENTER> to try again.\n";
                  AskStrTimed(prompt);
                }
                SiteMapCheckInitDone=TRUE;
              }
              else
              {
                fprintf(stdout, "\n\n\n\n\n\n HANDLER IS NOT EMPTY! CANNOT CONTINUE SITE MAP VERIFICATION PROCESS!\n");
              }
        }
      }/*   SiteMapCheckInitDone   has been done   */
      else
      {
        fprintf(stdout, "\n\n\nWARNING : SiteMapCheckInitDone already complete. Only allowed at ProgramLoad\n\n\n");
      }
      CurrHandler->HandlerSetInitialSiteMapSites(SiteMapSitesAvailable, numloadedsites);    // Do any handler setups required for site map verification
    }
    else
    {
      strncpy(SiteMapCheckSavedSiteMap, CurrHandler->HandlerGetSiteMap(),sizeof(SiteMapCheckSavedSiteMap)-1);      // Record the SiteMap setting of the handler
      if (strlen(SiteMapCheckSavedSiteMap) == 0) {
         FailSPCRule(HandlerSiteMapCapability, "Handler %s does not have SiteMap capability", EnumStr(TIOEEHandlerTypeStrList, TIHandler, 0, last_TIHandlerType));
      }
    }
    if (SiteMapCheckInitDone)                                                  // If we successfully initialized SiteMapVerification setup
    {
      SiteMapCheckInitialized = TRUE;
    }
}

/*****************************************************************************
* *** AllSitesVerifiedOK ***
*
*  DESCRIPTION:
*	Loop through all sites to see if they have all been verified to be
*   correct site mapping

*****************************************************************************/
boolean EarlySVCExitOK(int maxsite)
{
  int site;
  if (!CurrHandler->HandlerCheckSiteMapEarlyExit()) { return FALSE; }
  for (site = 1; site <=maxsite; site++)
  {
    if (!SiteMapSiteBin[site]) { return FALSE; }
  }
  return TRUE;
}

/*****************************************************************************
* *** SPCUpdateHandlerChucksEnabled ***
*
*  DESCRIPTION:
*	Read the currently enabled list of handler sites and update global
*   HandlerChucksEnabled variable
*****************************************************************************/

void SPCUpdateHandlerChucksEnabled(ProgramPosition position)
{
  switch (position)
  {
    case StartOfLot:  HandlerChucksEnabledStart = CurrHandler->HandlerGetNumberOfEnabledSites(); break;
    case DuringLot:   break;
    case EndOfLot:    HandlerChucksEnabledStop = CurrHandler->HandlerGetNumberOfEnabledSites(); break;
    default: LogError("Invalid position in SPCUpdateHandlerChucksEnabled");
  }
}

/*****************************************************************************
* *** SPCSiteMapCheck ***
*
*  DESCRIPTION:
*	Site Map check performed at test program load time ONLY.
*   One site at a time.  Perform testing until a good bin is reached for each
*   site. On some handler types, sites will be added incrementally. As long
*   as all other sites are checked before, this will be OK.
*****************************************************************************/
void SPCSiteMapCheck(const int* serial, int array_size, const int *swbin, const int *hwbin, const int *pass, boolean testinprogress)
{
    int            currsite=1;
    int            i;
    int            goodbincheck=0;
    boolean        morethanonesite=FALSE;
    int            onesite=0;
    int            maxsite;
    int numloadedsites = TINumLoadedSites;
    static int SiteMapChkCount[16] = {0};
    boolean EvalSiteMapResult = FALSE;

    goodbincheck = FALSE;

    if (SiteMapCheckInitDone)
    {
//tested a unit. determine if valid site and passing bin
      if (SiteMapNumHandlerSites > TINumLoadedSites)
        maxsite = TINumLoadedSites;
      else
        maxsite = SiteMapNumHandlerSites;

      if (!SiteMapCheckDone)
      {
        for (i=1;i<=array_size;i++)
        {
           if (serial[i] != -1) 
           {  
              currsite = i;
              if (!SiteMapSiteBin[i])            // If site has a unit and HAS NOT ALREADY PASSED, then count and check
              {                                  // Sites that have already passed will not pollute the result, this allows
                onesite++;                       // incremental sites to be added during the check for speed
              }
           }
        }
        if (onesite > 1)
           morethanonesite=TRUE;
        if ((SiteMapSitesAvailable[currsite] != 0) && (serial[currsite] != -1) && (!morethanonesite))
        {
            SiteMapChkCount[currsite]++;
            if(!SiteMapSiteBin[currsite])
            {
              // If part either PASSES or the SOFTBIN changes from previous part, we know there is a DUT in the site
               if (pass[currsite] || 
                  ((SiteMapSitesPreviousSoftBin[currsite] != 0) && (swbin[currsite] != SiteMapSitesPreviousSoftBin[currsite])))
               {
                 goodbincheck = TRUE;
                 SiteMapSiteBin[currsite] = TRUE;
                 CurrHandler->HandlerAddOneSiteMapSite(SiteMapSitesAvailable, currsite, numloadedsites);
               }
            }
          SiteMapSitesPreviousSoftBin[currsite] = swbin[currsite];     // Save swbin for comparison next time
        }
        EvalSiteMapResult = (SiteMapChkCount[currsite] >= SVCNUM) && CurrHandler->HandlerCheckSiteMapUnitLimit(serial[currsite], SiteMapNumSites, SVCNUM, currsite);

        if (EvalSiteMapResult || EarlySVCExitOK(maxsite) || morethanonesite)
        {
          SiteMapCheckDone=TRUE;
          for(int ii=1;ii<=maxsite;ii++)
          {
            if((!SiteMapSiteBin[ii])&&(SiteMapSitesAvailable[ii]))
            {
              FailSPCRule(SiteMapOK, "SiteVerification FAILED for Site %d", ii);
              fprintf(stdout, " FAILED Site Map Verification for site=%d\n",ii);
            }
          }
          if (CheckSPCRule(SiteMapOK)) 
          { 
            // Verify SiteMap was not changed during SVC check
            if (CurrHandler->HandlerCheckSiteMap(SiteMapCheckSavedSiteMap, TINumLoadedSites, SiteMapCheckInitialized))  
            {
              fprintf(stdout, "\n\n\nSite Map Verification has PASSED!\n\n\n\n"); 
            }
            else
            {
              FailSPCRule(HandlerSiteMapCheck, "SiteMap Modified during test");
              fprintf(stdout, "\n\n\nSite Map was modified during execution of SiteMapVerification!\n\n\n");
            }
          }

          StopPollingForStdprogram("SiteMapDone SVC0");
          CurrHandler->HandlerClearSiteMapVerifyMode();   // Reset handler back to non-SVC condition
          UpdateLoadBoardID();
          LoadBoardCheckSPC(StartOfLot);
          SPCUpdateHandlerChucksEnabled(StartOfLot);
          StartPollingForStdprogram();
        }

      }  //site map check not done.
      else
      { //  Do this for every unit after init is done and after the site map check is done.
        //  Here, make sure no unavailable sites at the start of lot have been enabled during test.

        for (i=1;i<=array_size;i++)
        {
          if((!SiteMapSitesAvailable[i])&&(serial[i]!=-1))
          {
             FailSPCRule(UnverifiedSiteTested,  "Site %d ENABLED but not SiteMap Verified", i);
             fprintf(stdout, "FAILED TestSPC Rule23 due to site being enabled after being disabled at start of lot.  Site#%d.\n",i);
          }
        }
      }
      if (!(CheckSPCRule(SiteMapOK)) || !(CheckSPCRule(HandlerSiteMapCheck)) || !(CheckSPCRule(UnverifiedSiteTested)))
      {  
        if (testinprogress) 
        {
          StopPollingForStdprogram("SiteMapCheck");
        }
        TesterProfile("SiteMapCheck FAIL", SPC_RULES_STOP_BEGIN);
        fprintf(stdout, STR_WARNING_BANNER);
        fflush(stdout);
        zstr prompt;
        prompt << "\n\n\n\n\n\n\nTestSPC Rule23 FAILED.\n"
               << " Please empty the handler, correct the problem, and restart the lot.\n"
               << " Press <ENTER> when handler is empty.\n";
        do {
          AskStrTimed(prompt);
        } while (!CurrHandler->HandlerCheckEmpty(false));
        //
        // Reinitialize all these variables to allow a second cycle of the lot after fixing
        // whatever problem caused the initial fail in the first place without requiring a
        // program reload
        //
        SiteMapCheckInitialized = FALSE;
        SiteMapCheckInitDone = FALSE;
        SiteMapCheckDone = FALSE;
        for (int ii=0; ii<=maxsite;ii++) { SiteMapSitesPreviousSoftBin[ii] = 0; }

        TesterProfile("Site Map Check FAIL", SPC_RULES_STOP_END);
        if (testinprogress) 
        {
          StartPollingForStdprogram();
        }
      }
    }
} 

/*****************************************************************************
* *** HandlerCategoryCheckSPC
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerCategoryCheckSPC()
{
  SummaryBinType summbinarray[BINSIZE];
  boolean pfbinarray[BINSIZE];

  SummaryBinGetArray(summbinarray);

  for (int ii = 1; ii <= CurrHandler->GetMaxLegalHardBin(); ii++) 
    if (summbinarray[ii] == GoodBin)
      pfbinarray[ii] = TRUE;
    else
      pfbinarray[ii] = FALSE;
  return CurrHandler->HandlerCheckBinMixing(pfbinarray);

}

/*****************************************************************************
* *** HandlerSecurityCheckSPC
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerSecurityLevelCheckSPC(ProgramPosition position)
{
  zstr prompt;
  boolean rtnval = TRUE;
  switch (position)
  {
    case StartOfLot:
    case DuringLot:
                    while (!CurrHandler->HandlerCheckSecurityLevel())
                    {
                      prompt.reset();
                      prompt << "The handler security level is not OPERATOR level. Please correct.\n"
                  	   << "Press <ENTER> when complete.\n";
                      TesterProfile("Wrong Handler Security", SPC_RULES_STOP_BEGIN);
                      AskStrTimed(prompt);
                      TesterProfile("Wrong Handler Security end", SPC_RULES_STOP_END);
                      rtnval = TRUE;
                    }
                    break;
    case EndOfLot:  if (!CurrHandler->HandlerCheckSecurityLevel())
                    {
                      rtnval = FALSE;
                    }
                    else
                    {
                      rtnval = TRUE;
                    }
                    break;
    default : ;
  }
  return rtnval;
}

/*****************************************************************************
* *** HandlerDisabledSitesCheckSPC
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerDisabledSitesCheckSPC(ProgramPosition position)
{
  zstr prompt;
  boolean rtnval = TRUE;
  if (TINumLoadedSites > 1)
  {
    switch (position)
    {
      case StartOfLot: CurrentEnabledSiteCount = CurrHandler->HandlerGetNumberOfEnabledSites();
                       break;
      case DuringLot:
                      while (CurrHandler->HandlerGetNumberOfEnabledSites() < HandlerChucksEnabledStart)
                      {
                        prompt.reset();
                        prompt << "Handler Sites that were enabled at StartOfLot have been Disabled. Please Enable.\n"
                    	   << "Press <ENTER> when complete.\n";
                        TesterProfile("Unexpected Disabled Sites", SPC_RULES_STOP_BEGIN);
                        AskStrTimed(prompt);
                        TesterProfile("Unexpected Disabled Sites end", SPC_RULES_STOP_END);
                        rtnval = TRUE;
                      }
                      break;
      case EndOfLot:  if (CurrHandler->HandlerGetNumberOfEnabledSites() < HandlerChucksEnabledStart)
                      {
                        rtnval = FALSE;
                      }
                      else
                      {
                        rtnval = TRUE;
                      }
                      break;
      default : ;
    }
  }
  return rtnval;
}

/*****************************************************************************
* *** HandlerEnabledSitesCheckSPC
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerEnabledSitesCheckSPC(ProgramPosition position)
{
  boolean rtnval = TRUE;
  int handlersites;
  int expectsites;

  if (!SiteConfigValues.requiremxs) 
  {
    HandlerSendTestWarePMessage("SPC_OVERRIDE", "23F:DISABLED;", TRUE);
  }
  else if (SiteConfigValues.requiremxs && (TINumLoadedSites > 1) && (GetCurrentTIScreenType() != RESCREEN_AFTER_LOT_CLOSE))
  {
    handlersites = CurrHandler->HandlerGetNumberOfEnabledSites();
    expectsites = TINumLoadedSites <= MaxSitesByHandler[TIHandler] ? TINumLoadedSites : MaxSitesByHandler[TIHandler];
    switch (position)
    {
      case StartOfLot: if (handlersites != expectsites) 
                       {
                         fprintf(stdout, "Handler Enabled Sites does not match Test Program sites.\n");
                         fprintf(stdout, "Handler Sites Enabled = %d. Test Program Sites = %d. Handler Capability Sites = %d.\n\n", 
                                                                      handlersites, TINumLoadedSites, MaxSitesByHandler[TIHandler]);
                         rtnval = FALSE;
                       }
                       break;
      case DuringLot: break;
      case EndOfLot:  break;
      default : ;
    }
  }
  return rtnval;
}

/*****************************************************************************
* *** TesterClockCheckSPC
*
*  DESCRIPTION: Uses Unix ntpdate function to validate correct date/time
*               on the tester host computer
*****************************************************************************/
boolean TesterClockCheckSPC()
{
  const int MAXCLOCKOFFSET = 10; // 10 seconds maximum offset allowed
  const char* checkdate = "/u/TI_apps/enVision/stdprogram/checkdate";
  int clockoffset = 0;
  boolean rtnval = TRUE;

  clockoffset = system(checkdate);
  if (clockoffset == -1)
  {
    LogError("CheckDate function FAILED. Default to PASS TestSPC Rule\n");
    rtnval = TRUE;
  }
  else if (abs(clockoffset) > MAXCLOCKOFFSET)
  {
    LogError("Clock offset = %d", clockoffset);
    rtnval = FALSE;
  }
  else
  {
    rtnval = TRUE;
  }
  return rtnval;
}

/*****************************************************************************
* *** LegalHandlerIDCheckSPC
*
*  DESCRIPTION: Verifies that the HandlerID is legal
*               
*****************************************************************************/
boolean LegalHandlerIDCheckSPC(char* handleridstr)
{
  const char *handlerrefstr = "0";
  boolean legalhandlerid = TRUE;
  boolean alldigits = TRUE;

  if (CurrHandler->IsTIProber())
  {
    if (!strcmp(TIHandlerID, handlerrefstr))      // For probe, only single digit string of "0" is illegal
    {
      legalhandlerid = FALSE;
    }
  }
  else
  {
    for (int ii=0; ii < strlen(TIHandlerID); ii++)
    {
      if (!(isdigit(TIHandlerID[ii]) || (TIHandlerID[ii] == '.')))
      {
        alldigits = FALSE;
        legalhandlerid = FALSE;
      }
    }
    if (alldigits) 
    { 
      if (atoi(TIHandlerID) == 0)
      {
        legalhandlerid = FALSE;
      }
    }
  }
  return legalhandlerid;
}



/*****************************************************************************
* *** Handler GoneToXXXX routines
*
*  DESCRIPTION:
*****************************************************************************/


int GetGTBinCounter(int bin, int gtmode)
{
  int totcnt = 0;
  for (int ii=0; ii<MAX_SITES; ii++)
  {
    switch (gtmode)
    {
      case GTRMode : totcnt+= HandlerGTRUnits[ii][bin]; break;
      case GTVRMode: totcnt+= HandlerGTVRUnits[ii][bin]; break;
      case GTSMode : totcnt+= HandlerGTSUnits[ii][bin]; break;
      default : LogError("GetGTBinCounter illegal mode %d for bin %d", gtmode, bin);
    }
  }
  return totcnt;
}

int GetGTRecategorizedTotalCount(int gtmode)          // Gets the total units that had a valid BIN then were recategorized by handler
{
  int totcnt = 0;
  for (int ii=0; ii<MAX_SITES; ii++)
  {
    for (int bin = 1; bin <= CurrHandler->GetMaxHandlerBin(); bin++)
    {
      switch (gtmode)
      {
        case GTRMode : totcnt+= HandlerGTRUnits[ii][bin]; break;
        case GTVRMode: totcnt+= HandlerGTVRUnits[ii][bin]; break;
        case GTSMode : totcnt+= HandlerGTSUnits[ii][bin]; break;
        default : LogError("GetGTTotalCount illegal mode %d for bin %d", gtmode, bin);
      }
    }
  }
  return totcnt;
}

int GetGTBinSummaryCounter(int bin, int gtmode)
{
  int totcnt = 0;
  for (int ii=0; ii<MAX_SITES; ii++)
  {
    switch (gtmode)
    {
      case GTRMode : totcnt+= HandlerGTRSummaryUnits[ii][bin];  break;
      case GTVRMode: totcnt+= HandlerGTVRSummaryUnits[ii][bin]; break;
      case GTSMode : totcnt+= HandlerGTSSummaryUnits[ii][bin];  break;
      default : LogError("GetGTBinSummaryCounter illegal mode %d for bin %d", gtmode, bin);
    }
  }
  return totcnt;
}

int GetGTTotalSummaryCount(int gtmode)
{
  int totcnt = 0;
  for (int ii=0; ii<MAX_SITES; ii++)
  {
    for (int bin = 1; bin <= CurrHandler->GetMaxHandlerBin(); bin++)
    {
      switch (gtmode)
      {
        case GTRMode : totcnt+= HandlerGTRSummaryUnits[ii][bin];  break;
        case GTVRMode: totcnt+= HandlerGTVRSummaryUnits[ii][bin]; break;
        case GTSMode : totcnt+= HandlerGTSSummaryUnits[ii][bin];  break;
        default : LogError("GetGTTotalSummaryCount illegal mode %d for bin %d", gtmode, bin);
      }
    }
  }
  return totcnt;
}

void ClearGTCounters()
{
  for (int hardbinloop = 0; hardbinloop <= MAXHANDLERBIN; hardbinloop++) 
  {
    for (int ii=0; ii<MAX_SITES; ii++)
    {
      HandlerGTRUnits[ii][hardbinloop] = 0;
      HandlerGTVRUnits[ii][hardbinloop] = 0;
      HandlerGTSUnits[ii][hardbinloop] = 0;
    }
  }
}

void ClearGTSummaryBinCounters(int hardbin)
{
  for (int ii=0; ii<MAX_SITES; ii++)
  {
    HandlerGTRSummaryUnits[ii][hardbin] = 0;
    HandlerGTVRSummaryUnits[ii][hardbin] = 0;
    HandlerGTSSummaryUnits[ii][hardbin] = 0;
  }
}

void ClearGTSummaryCounters()
{
  for (int hardbinloop = 0; hardbinloop < HANDLERBINSIZE; hardbinloop++) 
  {
    for (int ii=0; ii<MAX_SITES; ii++)
    {
      HandlerGTRSummaryUnits[ii][hardbinloop] = 0;
      HandlerGTVRSummaryUnits[ii][hardbinloop] = 0;
      HandlerGTSSummaryUnits[ii][hardbinloop] = 0;
    }
  }
}

/*                                                      */
/*  Update GT counters and GT Summary counters. GT      */
/*  counters are for the current segment. GT Summary    */
/*  are for the lot. GT Summary get cleared at each     */
/*  segment ONLY for the BINs that are retested for any */
/*  retest segment. Otherwise, they must be maintained  */
/*  so that EndOfLot counts will match                  */
/*                                                      */

void SPCProcessGT()
{
  CurrHandler->HandlerUpdateAllGTCounters(HandlerGTSUnits, HandlerGTRUnits, HandlerGTVRUnits);
}

void UpdateGTSummary()
{
  for (int hardbinloop = 0; hardbinloop < HANDLERBINSIZE; hardbinloop++) 
  {
    for (int ii=0; ii<MAX_SITES; ii++)
    {
      HandlerGTRSummaryUnits[ii][hardbinloop] += HandlerGTRUnits[ii][hardbinloop];
      HandlerGTVRSummaryUnits[ii][hardbinloop] += HandlerGTVRUnits[ii][hardbinloop];
      HandlerGTSSummaryUnits[ii][hardbinloop] += HandlerGTSUnits[ii][hardbinloop];
    }
  }
}
