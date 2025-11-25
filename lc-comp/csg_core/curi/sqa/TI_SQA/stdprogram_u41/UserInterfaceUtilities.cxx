

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : UserInterfaceUtilities.cxx                
        VERSION NO.     : 1.348
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 07/20/12 19:39:56
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.UserInterfaceUtilities.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  UserInterfaceUtilities.cxx       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/10/00    First rel of UserInterfaceUtilities  ***/
/***  dvo   1.2     10/15/00    Change BuildFileNameString           ***/
/***  dvo   1.3     10/15/00    Change RunOperatorMenu to            ***/
/***                            RunOperatorSetup                     ***/
/***  dvo   1.4     10/15/00    Redesign BuildFileNameString         ***/
/***  dvo   1.5     10/19/00    Delete TWLotReq variables            ***/
/***  dvo   1.6     10/19/00    Remove UserEndLot                    ***/
/***  dvo   1.7     10/20/00    Add another version of ExecuteFlow   ***/
/***                            that does not look for result        ***/
/***  dvo   1.8     10/20/00    Have OPENS call MiniDiags with arg   ***/
/***  dvo   1.9     12/02/00    Take (commented) serverloop call out ***/
/***                            of WaitForUserInput                  ***/
/***  dvo   1.10    12/02/00    Remove SelectLoopWaitUserInput       ***/
/***  dvo   1.11    12/03/00    Remove Reconnect routine             ***/
/***  dvo   1.12    12/12/00    Remove LASkipRulesCheck from EndLot  ***/
/***  dvo   1.13    12/17/00    Move BuildFileNameString to TIFileIO ***/
/***  dvo   1.14    01/16/01    Execute OnLoad after new lot info    ***/
/***  dvo   1.15    02/04/01    Don't run NewLot SPCRules yet        ***/
/***  dvo   1.16    03/16/01    Filename fixes to LogToFile          ***/
/***  dvo   1.17    03/30/01    Eliminate LogMsg                     ***/
/***  dvo   1.18    07/24/01    Surround execute ON_LOAD_FLOW with   ***/
/***                            ON_INIT_FLOW and ON_POWERDOWN, just  ***/
/***                            like enVision does                   ***/
/***  dvo   1.19    08/12/01    Eliminate default of RetestEnabled   ***/
/***                            false                                ***/
/***  dvo   1.20    08/12/01    Delete RemoveCorrelationWaferFromRep ***/
/***  dvo   1.21    08/19/01    Move HandlerTimedOut to TIHandlerI/F ***/
/***  dvo   1.22    09/06/01    Add EnumIsSetInLotInfo               ***/
/***  dvo   1.23    09/08/01    Add OnHardware; Move two HandlerGet  ***/
/***                            functions to TIHandlerInterface;     ***/
/***                            Delete the TestOneUnit and           ***/
/***                            TestTimeProfile functions (in EIM)   ***/
/***  dvo   1.24    09/13/01    Add TestWare for final test support  ***/
/***  dvo   1.25    09/26/01    Kludge sleep in ExecuteFlow for now  ***/
/***  dvo   1.26    10/02/01    EnvironmentCompare,  AddSingleQuotes ***/
/***                            added; Change strstr to strcmp in    ***/
/***                            all "IsSet" functions; Case ignored  ***/
/***                            in "IsSetInLotInfo" functions        ***/
/***  dvo   1.27    10/02/01    Start work on EndSegment, EndLot     ***/
/***  dvo   1.28    10/02/01    Add NEWLOT and ENDLOT calls to EIM   ***/
/***                            to do TestTimeProfile                ***/
/***  dvo   1.29    10/11/01    Only do TestWareNewSegment in NewLot ***/
/***                            for Final Test                       ***/
/***  dvo   1.30    10/11/01    Put <CR> on segment closed message   ***/
/***  dvo   1.31    10/25/01    EnumIsSetInLotInfo loop from 0 to <  ***/
/***                            instead of 1 to <=                   ***/
/***  dvo   1.32    11/07/01    Do not do TestWare Segments for TWAC ***/
/***  dvo   1.33    11/25/01    AskInt verify all chars numeric      ***/
/***  dvo   1.34    02/14/02    Add EVXA::WAIT to ExecuteFlow        ***/
/***  dvo   1.35    04/28/02    Make enum value matching from lotinfo***/
/***                            case-insensitive                     ***/
/***  dvo   1.36    04/28/02    Take out debug code accidentally left***/
/***  dvo   1.37    05/20/02    Guard EndLot with TILotTestActive    ***/
/***  dvo   1.38    05/20/02    Add support for SkipPatternLoad      ***/
/***  dvo   1.39    05/27/02    Add TIReadBoardID, SummaryBinGet     ***/
/***  dvo   1.40    06/13/02    Add clearStatus before all Program-> ***/
/***                            calls; Debug SummaryBinGet           ***/
/***  dvo   1.41    06/13/02    Clear serial number at EndSegment    ***/
/***  dvo   1.42    06/16/02    Delete GetProgBinInfo, GetBinCount,  ***/
/***                            GetTotalTesterTestedUnits, GoodBins; ***/
/***                            Do TestSPC checking at EndSegment;   ***/
/***                            Fix ExecuteFlow procedure; Comment   ***/
/***                            out call to MiniDiags; Add and debug ***/
/***                            all needed Bin information routines; ***/
/***                            Add LotSummary routines              ***/
/***  dvo   1.43    06/24/02    Make clearPartialSummary conditional ***/
/***                            in EndSegment; Add ClearLotSummaryBin***/
/***  dvo   1.44    06/25/02    Kill auto-started DataViewer on exit ***/
/***  dvo   1.45    06/28/02    Fix strcmp if in EnumIsSetInLotInfo  ***/
/***  dvo   1.46    07/26/02    Do setSummary commands so Datalog    ***/
/***  dvo   1.47    07/26/02    Remove BinSummary, use LotSummary    ***/
/***                            methods will close files             ***/
/***  dvo   1.48    07/27/02    Put BinSummary back for use in Menu  ***/
/***  dvo   1.49    09/02/02    Change order of NewLot functions so  ***/
/***                            EIM reads updated data               ***/
/***  dvo   1.50    09/11/02    Implement SPC Rescreen routines      ***/
/***  dvo   1.51    10/31/02    Fix BinNameBinCount                  ***/
/***  dvo   1.52    11/04/02    Add waits after Summaries to prevent ***/
/***                            EVXA crashes; Create runtimeerrorlog ***/
/***                            for EVXA errors                      ***/
/***  dvo   1.53    12/16/02    Add waits in GetBinStruct to avoid   ***/
/***                            crashes, and add debug output to     ***/
/***                            RuntimeError file                    ***/
/***  dvo   1.54    12/19/02    Put wait in GetBinStruct before rtn; ***/
/***                            add more debug output                ***/
/***  dvo   1.55    01/13/03    Put in more debug output             ***/
/***  dvo   1.56    01/22/03    Add GetTotalHardBinArray             ***/
/***  dvo   1.57    01/22/03    Take out GetBinInfo debug waits, now ***/
/***                            that LTX has found the problem       ***/
/***  dvo   1.58    01/22/03    Remove unused binparts variable from ***/
/***                            GetTotalHardBinArray                 ***/
/***  dvo   1.59    01/30/03    Add SummaryBinGetArray to speed up   ***/
/***                            SummaryBin checks                    ***/
/***  wbb   1.60    02/10/03    Fix SummaryBinGetArray bugs          ***/
/***  dvo   1.61    02/27/03    Eliminate bogus arguments from       ***/
/***                            EndSegment, add string argument to   ***/
/***                            HandlerGetHandlerStatus, add PopUp   ***/
/***  dvo   1.62    03/02/03    Change comment in PopUpMenu OEE; Add ***/
/***                            DeleteBinStruct until we get R11 WW  ***/
/***  dvo   1.63    03/07/03    Remove all debug LogError calls      ***/
/***  dvo   1.64    03/07/03    Add StopPollingForStdprogram         ***/
/***  dvo   1.65    03/16/03    Add CheckValidBinData                ***/
/***  dvo   1.66    03/29/03    Add PrintBanner; Add temporary code  ***/
/***                            to check and log bad BIN numbers     ***/
/***  dvo   1.67    03/29/03    Calculate wait for Summary output    ***/
/***  dvo   1.68    04/01/03    Add HandlerSet("@TE") for accurate   ***/
/***                            OEE when interrupting testing        ***/
/***  dvo   1.69    04/03/03    Move GetMaxBinObject in Summaries to ***/
/***                            avoid possible crashes; Do not delete***/
/***                            binptr for BinInfo data if NULL      ***/
/***  dvo   1.70    05/08/03    Add CheckIfProgramLoaded             ***/
/***  dvo   1.71    05/12/03    Tune up wait times for Summary output***/
/***                            to avoid shutting down Dataviewer    ***/
/***                            with data in the pipe                ***/
/***  dvo   1.72    06/25/03    Add ChangeType to RunOperatorSetup   ***/
/***  dvo   1.73    08/01/03    Fix PrintMenu to return the correct  ***/
/***                            maximum value, prior to NULL string  ***/
/***  dvo   1.74    08/24/03    Move @ENDLOT to before EndSegment to ***/
/***                            avoid "L" message after "E" message  ***/
/***  dvo   1.75    08/25/03    Correct tags found in lotinfo for    ***/
/***                            standard case if lotinfo incorrect   ***/
/***  dvo   1.76    08/25/03    Use strcasecmp in IsSet              ***/
/***  dvo   1.77    09/07/03    Reduce final wait to 10ms in         ***/
/***                            StopPollingForStdprogram             ***/
/***  dvo   1.78    09/08/03    Log pending OEE events from EIM in   ***/
/***                            StopPollingForStdprogram             ***/
/***  dvo   1.79    09/08/03    Log pending OEE events from EIM in   ***/
/***                            StopPollingForStdprogram             ***/
/***  dvo   1.80    09/11/03    Change delay time before "TE" call   ***/
/***  dvo   1.81    09/27/03    Move "Waiting for DUT" message inside***/
/***                            isProgramRunning check               ***/
/***  dvo   1.82    10/15/03    Add NewLot LotInformationChangeType  ***/
/***  dvo   1.83    12/04/03    Remove sleep from ExecuteFlow since  ***/
/***                            WAIT now works                       ***/
/***  dvo   1.84    12/13/03    Add KillRogueProcesses               ***/
/***  dvo   1.85    12/22/03    Fix spelling in KillRogueProcesses   ***/
/***  dvo   1.86    12/30/03    Add PollStdin; Retrigger PopUpMenu   ***/
/***                            until valid response to original menu***/
/***  dvo   1.87    12/30/03    Add prompt to WaitGetUserInput to    ***/
/***                            allow re-prompt after PopUpMenu      ***/
/***  dvo   1.88    12/30/03    Correct PopUpMenu event times in     ***/
/***                            WaitGetUserInput                     ***/
/***  dvo   1.89    12/31/03    Add PROGRAM_LOADING to arg list      ***/
/***                            of SPCRulesEnabling                  ***/
/***  dvo   1.90    01/23/04    Add SimulationMode to BuildFileName  ***/
/***  msh   1.91    02/14/04    Added SetOperatorVariable.           ***/
/***                            Moved ClearOperatorVariables here &  ***/
/***                            modified it to use new clear function***/
/***                            Removed redundant IsSet(char*...)    ***/
/***                            Use new BuildFileName syntax.        ***/
/***                            Eliminate poll fdlist warning.       ***/
/***                            Change PollStdin decl to use long.   ***/
/***                            Added IsEnVisionOk.                  ***/
/***  dvo   1.92    02/23/04    Correct new OnHardware function, it  ***/
/***                            did not handle blank TesterName well ***/
/***  dvo   1.93    03/07/04    Delete OPENS routine; Realign text   ***/
/***  dvo   1.94    03/10/04    Change PopUpMenu timeouttime to int  ***/
/***  dvo   1.95    03/10/04    Add ValidEnumList routine            ***/
/***  dvo   1.96    03/15/04    Fix PopUpMenu so HeartBeat will be   ***/
/***                            the selected event after a selection ***/
/***  dvo   1.97    03/20/04    Add checks to check_envision         ***/
/***  dvo   1.98    03/30/04    Fixes for R6 compiler                ***/
/***  dvo   1.99    04/06/04    Add EnumIsSetTokenOnly for handling  ***/
/***                            Enum values that can be overridden   ***/
/***                            by lotinfo; Use EnumIsSetTokenOnly;  ***/
/***                            Add StartPollingForStdprogram        ***/
/***  dvo   1.100   04/09/04    Remove debug messages                ***/
/***  dvo   1.101   04/12/04    Checkout and release CheckEnVision   ***/
/***                            for loading and loaded programs      ***/
/***  dvo   1.102   04/13/04    Add StartOptool routine              ***/
/***  dvo   1.103   04/26/04    Do not query at probe for            ***/
/***                            TWLotControlScreenType               ***/
/***  dvo   1.104   04/30/04    Add StateNotification checks to all  ***/
/***                            menu prompts via PollStdIn; Take out ***/
/***                            TI special optool uic                ***/
/***  dvo   1.105   05/01/04    Add WaitForChangeState routine, use  ***/
/***                            it to track StateNotifications during***/
/***                            Flow and Summaray execution          ***/
/***  wbb   1.106   05/02/04    Change TWLotControlScreenType to     ***/
/***                            TIScreenType                         ***/
/***  dvo   1.107   05/04/04    Changes to support more information  ***/
/***                            from killalloptools                  ***/
/***  dvo   1.108   05/05/04    Add support for SPC_ENABLE           ***/
/***  dvo   1.109   05/05/04    Do not change SPC_ENABLE based on    ***/
/***                            LotType. It comes from lotinfo.      ***/
/***  dvo   1.110   05/06/04    Add LOT_CLOSE messages               ***/
/***  dvo   1.111   05/07/04    Generate better messages to fail log ***/
/***                            in SetEnvisionParam routines         ***/
/***  dvo   1.112   05/09/04    Upgrade SetEnvisionParam to handle   ***/
/***                            the single-quotes in STRINGS; Add    ***/
/***                            SetEnvisionBooleanParam              ***/
/***  dvo   1.113   05/11/04    Add "Start handler" comment after    ***/
/***                            NewLot complete; Use GetEnvisionParam***/
/***                            in place of getExpressioin; Add      ***/
/***                            autogenerated to OperatorVariable;   ***/
/***                            Update SetEnvisionParam to require   ***/
/***                            complete variable name               ***/
/***  dvo   1.114   05/13/04    Remove debug fprintf statements      ***/
/***  dvo   1.115   05/16/04    Fix string in SetEnvisionEnumParam   ***/
/***  dvo   1.116   05/21/04    All exits through DeleteAndExit      ***/
/***  dvo   1.117   05/28/04    Turn on MiniDiags                    ***/
/***  dvo   1.118   05/28/04    Set TIExecMiniDiags to true before   ***/
/***                            running MiniDiags; Fix sites_selected***/
/***                            before running any ExecuteFlow       ***/
/***  dvo   1.119   05/02/04    Turn off MiniDiags                   ***/
/***  dvo   1.120   06/08/04    Add spcendlot arg to EndSegment to   ***/
/***                            support correct timing for SPC_STATUS***/
/***  dvo   1.121   06/10/04    No SPC checks in EndSegment if ABORT ***/
/***  dvo   1.122   06/10/04    ClearGlobalSpecs at NewLot if it was ***/
/***                            initiated through the menus          ***/
/***  dvo   1.123   06/16/04    Add TITurnDLogOn/Off routines; Turn  ***/
/***                            on MiniDiags                         ***/
/***  dvo   1.124   06/17/04    Turn MiniDiags off                   ***/
/***  dvo   1.125   06/17/04    Turn Minidiags on                    ***/
/***  dvo   1.126   06/22/04    Remove DeleteBinStruct               ***/
/***  dvo   1.127   06/22/04    Graceful exit if renegade processes  ***/
/***                            running and user decides to exit     ***/
/***  dvo   1.128   06/29/04    Take headnum out of optool for R12   ***/
/***  dvo   1.129   07/09/04    Modify TITurnDLogOn/Off to avoid     ***/
/***                            walking on already enabled DLogs     ***/
/***  dvo   1.130   07/25/04    More debug of TITurnDLogOn/Off to get***/
/***                            it fully working and robust          ***/
/***  dvo   1.131   07/26/04    Change FilterFail to FailOnly in     ***/
/***                            TITurnDLogOn                         ***/
/***  dvo   1.132   08/02/04    More work on TITurnDLogOn/Off, now   ***/
/***                            it handles when user turns DLog on   ***/
/***                            after load.                          ***/
/***  dvo   1.133   08/02/04    Add ReadPendingNotifications and use ***/
/***                            before prompt in WaitGetUserInput    ***/
/***  dvo   1.134   08/11/04    More specific error messages for fail***/
/***                            during setDataLogString              ***/
/***  dvo   1.135   08/18/04    Move MiniDiags return to after code  ***/
/***                            that turns DLogOff                   ***/
/***  dvo   1.136   08/18/04    Turn off MiniDiags                   ***/
/***  dvo   1.137   08/18/04    Turn on MiniDiags                    ***/
/***  dvo   1.138   08/22/04    Do ProgramCheckSPC during stdin poll ***/
/***                            time to ensure no engineering tools  ***/
/***  dvo   1.139   08/22/04    Notify if new lotinfo found while    ***/
/***                            waiting at an operator prompt        ***/
/***  dvo   1.140   08/24/04    Add CheckAllBinRecords               ***/
/***  dvo   1.141   08/24/04    Add StopExtraDataViewers             ***/
/***  dvo   1.142   08/18/04    Turn off MiniDiags                   ***/
/***  dvo   1.143   08/18/04    Turn on MiniDiags                    ***/
/***  dvo   1.144   08/27/04    Change order of dataviewer start args***/
/***                            to put name first and separate out   ***/
/***                            cd to directory to allow kill to work***/
/***  dvo   1.145   09/03/04    Add EVXA_ChkError to all tester IOs  ***/
/***  dvo   1.146   09/03/04    Clear input buffer before prompts    ***/
/***  dvo   1.147   09/03/04    More EVXA_ChkError statements        ***/
/***  dvo   1.148   09/09/04    Modify format of message about new   ***/
/***                            lotinfo file to be less confusing    ***/
/***  dvo   1.149   09/13/04    Turn on MiniDiags                    ***/
/***  dvo   1.150   09/14/04    Check for duplicate SoftBin numbers  ***/
/***                            and HardBins that have both PASS and ***/
/***                            FAIL bintypes assigned               ***/
/***  dvo   1.151   09/13/04    Turn off MiniDiags                   ***/
/***  dvo   1.152   09/13/04    Turn on MiniDiags                    ***/
/***  dvo   1.153   09/13/04    Remove extraneous debug output       ***/
/***  dvo   1.154   09/13/04    Turn off MiniDiags                   ***/
/***  dvo   1.155   09/13/04    Turn on MiniDiags                    ***/
/***  dvo   1.156   09/15/04    Do not do SoftBin check on Cadence   ***/
/***                            autogenerated bins                   ***/
/***  dvo   1.157   09/15/04    Turn off MiniDiags                   ***/
/***  dvo   1.158   09/13/04    Turn on MiniDiags                    ***/
/***  dvo   1.159   09/15/04    Move @ENDLOT to after all data is    ***/
/***                            updated                              ***/
/***  dvo   1.160   09/20/04    Turn off MiniDiags                   ***/
/***  dvo   1.161   09/13/04    Turn on MiniDiags                    ***/
/***  dvo   1.162   10/15/04    Add timeout arg to WaitForChangeState***/
/***  dvo   1.163   10/17/04    Fix missing TITestArea in menu lists ***/
/***                            that are retried to correct errors   ***/
/***  dvo   1.164   10/24/04    Turn off MiniDiags                   ***/
/***  dvo   1.165   10/26/04    Turn on MiniDiags                    ***/
/***  dvo   1.166   10/31/04    Eliminate extraneous lotinfo file    ***/
/***                            message during program load          ***/
/***  dvo   1.167   11/01/04    Move @ENDLOT to before EndSegment to ***/
/***                            avoid "L" message after "E" message  ***/
/***  dvo   1.168   12/03/04    Add WaitForProgramExecutionComplete, ***/
/***                            and use anywhere a wait for DUT test ***/
/***                            to complete is required              ***/
/***  dvo   1.169   12/03/04    Add empty DeleteLBtdrFile for later  ***/
/***                            use; Remove several obsolete fcns    ***/
/***  dvo   1.170   12/03/04    Add PrintProgramData                 ***/
/***  dvo   1.171   12/07/04    Print MiniDiags results, update the  ***/
/***                            MiniDiagsStatus values               ***/
/***  dvo   1.172   12/08/04    Turn off MiniDiags                   ***/
/***  dvo   1.173   12/09/04    Do not do ProgramCheckSPC in routine ***/
/***                            PollStdin if timeout_ms=0 (non-prod) ***/
/***  dvo   1.174   12/09/04    Turn on MiniDiags                    ***/
/***  dvo   1.175   12/17/04    Remove the isTesterLoaded check in   ***/
/***                            EndSegment; Add CompareBinTypes to   ***/ 
/***                            do string error checking, then do    ***/
/***                            the bin string compare; Use the new  ***/
/***                            compare routine to do all d_bin_type ***/
/***                            compares; Add load time bin check    ***/
/***                            for Null pointer in Bin Result value ***/
/***  dvo   1.176   12/21/04    Clean up TurnDLogOn/Off code and add ***/
/***                            notification of DLog state           ***/
/***  dvo   1.177   12/29/04    Break out of ReadPendingNotifications***/
/***                            when we stop detecting notifications ***/
/***  dvo   1.178   12/29/04    When WaitForProgramExecutionComplete ***/
/***                            detects EndOfTest, do not wait to    ***/
/***                            exit procedure                       ***/
/***  dvo   1.179   01/11/05    Add StopPollingStack to allow the    ***/
/***                            Stop/StartPolling routines to avoid  ***/
/***                            nested Stops/Starts, which mess up   ***/
/***                            the OEE data                         ***/
/***  dvo   1.180   01/13/05    Turn MiniDiags off                   ***/
/***  dvo   1.181   01/13/05    Turn MiniDiags on                    ***/
/***  dvo   1.182   01/18/05    Add LotSummary P Message;            ***/
/***                            Turn MiniDiags off                   ***/
/***  dvo   1.183   01/18/05    Turn MiniDiags on                    ***/
/***  dvo   1.184   01/18/05    Fix bug in SendLotSummaryPMessage for***/
/***                            loop that caused NewLot crash        ***/
/***  dvo   1.185   01/18/05    Turn MiniDiags off                   ***/
/***  dvo   1.186   01/18/05    Turn MiniDiags on                    ***/
/***  dvo   1.187   01/28/05    Move SendLotSummaryPMessage so it is ***/
/***                            after UpdateLotSummary; Turn MiniDiag***/
/***                            off                                  ***/
/***  dvo   1.188   01/28/05    Turn MiniDiags on                    ***/
/***  dvo   1.189   02/27/05    Add immediate option to LOTSUM P Msg ***/
/***  dvo   1.190   02/27/05    Turn MiniDiags off                   ***/
/***  dvo   1.191   02/27/05    Turn MiniDiags on                    ***/
/***  dvo   1.192   03/04/05    Add check for evResetBin defined     ***/
/***  dvo   1.193   03/06/05    Turn MiniDiags off                   ***/
/***  dvo   1.194   03/06/05    Turn MiniDiags on, use new funtion   ***/
/***                            executeTestFlow                      ***/
/***  dvo   1.195   03/11/05    Add sendstr to StartPollingForStdprog***/
/***                            to distinguish types of returns      ***/
/***  dvo   1.196   03/06/05    Turn MiniDiags off                   ***/
/***  dvo   1.197   03/06/05    Turn MiniDiags on                    ***/
/***  dvo   1.198   03/15/05    Switch back to executeFlow, due to   ***/
/***                            executeTestFlow causing EndOfTest to ***/
/***                            execute, also                        ***/
/***  dvo   1.199   03/15/05    Turn MiniDiags off                   ***/
/***  dvo   1.200   03/15/05    Turn MiniDiags on                    ***/
/***  dvo   1.201   03/24/05    Clean up MiniDiags control; Set dlog ***/
/***                            for MiniDiags to Fail only except for***/
/***                            RandMMenu calls; Add MiniDiags result***/
/***                            logging                              ***/
/***  dvo   1.202   03/27/05    Add code to DeleteLBtdrFile to delete***/
/***  dvo   1.203   04/01/05    Do OnInit/OnPowerDown for BoardCheck ***/
/***  dvo   1.204   04/18/05    Take out BoardCheck INIT/POWERDOWN   ***/
/***                            and clean up MD Fail output          ***/
/***  dvo   1.205   05/07/05    Change ExecuteFlow to WAIT and put   ***/
/***                            INIT/POWERDOWN back into BoardCheck  ***/
/***  dvo   1.206   05/08/05    Change Dataviewer startup to start in***/
/***                            program directory                    ***/
/***  dvo   1.207   05/11/05    Change register/unregister to all    ***/
/***                            states in ExecuteFlow                ***/
/***  dvo   1.208   06/03/05    More debug of the ExecuteFlow calls  ***/
/***                            for MiniDiags                        ***/
/***  dvo   1.209   06/03/05    Fix MiniDiags file output            ***/
/***  dvo   1.210   06/20/05    Final debug of ExecuteFlow calls     ***/
/***  dvo   1.211   06/28/05    Move OnLoad execute in NewLot after  ***/
/***                            SPCEnabling (MiniDiags)              ***/
/***  dvo   1.212   06/29/05    Add SkipMiniDiags                    ***/
/***  dvo   1.213   07/08/05    Add ReadSiteConfigFile support; Add  ***/
/***                            switches to turn EIM off/on for      ***/
/***                            non-test tests like MiniDiags; Add   ***/
/***                            empty ReadSiteConfigListFile         ***/
/***  dvo   1.214   07/09/05    Change PopUp timeout to 10 minutes   ***/
/***                            for engineering mode                 ***/
/***  dvo   1.215   07/31/05    Add testerprofile logs for DIB_DIAGS ***/
/***  dvo   1.216   07/31/05    Correct DIB_DIAGNOSTICS_END OEE log; ***/
/***                            Add OEE logs for MINI_DIAGS_BEGIN/END***/
/***  dvo   1.217   08/08/05    Add HandlerUpdateID, so we can update***/
/***                            Handler ID every new lot             ***/
/***  dvo   1.218   08/08/05    Eliminate warning message on fail to ***/
/***                            open optional SiteConfigFile         ***/
/***  dvo   1.219   08/08/05    Correct bug introduced in 1.214 that ***/
/***                            caused PopUpMenu to come up in eng   ***/
/***  dvo   1.220   08/08/05    Correct logic in package dimension   ***/
/***                            check for soak time                  ***/
/***  dvo   1.221   08/30/05    Correct site_config reading code     ***/
/***  dvo   1.222   08/30/05    Add debug log to ReadSiteConfig      ***/
/***  dvo   1.223   08/30/05    Always clear summaries in EndLot     ***/
/***  dvo   1.224   11/01/05    Run MiniDiags, but do not return SPC ***/
/***                            fail for MiniDiags fails. This is a  ***/
/***                            temporary change to allow fanout and ***/
/***                            MiniDiags data collection            ***/
/***  dvo   1.225   11/28/05    Correct GetMaxBinObjects error logs  ***/
/***  dvo   1.226   01/02/06    Eliminate executeTestFlow, MiniDiags ***/
/***                            will handle datalog internal         ***/
/***  dvo   1.227   01/02/06    Match TITestTemp on Deg and Degrees_C***/
/***  dvo   1.228   01/20/06    Add CheckForInteractiveProgramChanges***/
/***  dvo   1.229   01/23/06    Do not prompt for TIScreenType with  ***/
/***                            version 1.0 lotinfo files            ***/
/***  dvo   1.230   01/27/06    Correct TIScreenType prompt check    ***/
/***  dvo   1.231   02/20/06    Move TILotTestActive set to function ***/
/***                            that sends "S" message; Take         ***/
/***                            IsTIHandler guard off TWNewSegment   ***/
/***  dvo   1.232   03/30/06    Move @ENDLOT into TestWareEndSegment ***/
/***  dvo   1.233   04/02/06    Remove debug message "Waiting for DUT***/
/***                            test..." in StopPollingForStdprogram ***/
/***  dvo   1.234   04/24/06    Change PopUpMenu algorithm to come up***/
/***                            in production after 10s, but if a    ***/
/***                            response is entered by program is    ***/
/***                            left at same prompt, repeated PopUps ***/
/***                            come up at 5 minute intervals        ***/
/***  dvo   1.235   04/29/06    Modify GetTotalHardBinArray to also  ***/
/***                            return totaltested                   ***/
/***  dvo   1.236   05/19/06    Updates for Linux                    ***/
/***  dvo   1.237   05/30/06    More updates for Linux               ***/
/***  dvo   1.238   06/08/06    Add OnInit before MiniDiags and      ***/
/***                            OnPowerDown after MiniDiags          ***/
/***  dvo   1.239   06/19/06    Remove unneeded include iostreams.h  ***/
/***  dvo   1.240   07/04/06    Support different MiniDiags limits at***/
/***                            NewLot vs EndLot                     ***/
/***  dvo   1.241   08/30/06    Log to testerprofile when MiniDiags  ***/
/***                            is skipped for Engineering           ***/
/***  dvo   1.242   10/24/06    Change logic in WaitGetUserInput to  ***/
/***                            manage PopUpMenu output more realtime***/
/***  dvo   1.243   10/25/06    Add string to StopPollingForStdProg  ***/
/***                            and output debug states to error log ***/
/***  dvo   1.244   10/28/06    Keep track of TestingEnd as well as  ***/
/***                            StopPolling, and ensure only one each***/
/***                            gets called for each true stoppage   ***/
/***                            in StopPollingForStdprogram. Debug   ***/
/***                            code still in.                       ***/
/***  dvo   1.245   10/30/06    Another round of corrections to track***/
/***                            TestingEnd to prevent false Code 19s ***/
/***  dvo   1.246   11/02/06    Fix logic in TestingEndEnable        ***/
/***  dvo   1.247   11/02/06    Remove debug statements              ***/
/***  dvo   1.248   11/10/06    Add stdprogram revision to MD summary***/
/***  dvo   1.249   11/13/06    Correct wrong sprintf parenthesis    ***/
/***                            in MiniDiags output                  ***/
/***  dvo   1.250   01/24/07    Support HandlerGuardBand from Site   ***/
/***                            Config file with max of 5 Deg-C      ***/
/***  dvo   1.251   02/01/07    Add UpdateLoadBoardID and TIValidate ***/
/***                            LoadBoardID                          ***/
/***  dvo   1.252   02/01/07    Correct name of TILoadBoardID        ***/
/***  dvo   1.253   02/13/07    Create and use CurrentLoadBoardID    ***/
/***                            global to avoid need to read from    ***/
/***                            test program memory at arbitrary time***/
/***  dvo   1.254   03/10/07    Support multiple package dimension   ***/
/***                            soak times per handler type          ***/
/***  dvo   1.255   03/22/07    Read POPUPMANAGER from Site_Config   ***/
/***  dvo   1.256   04/15/07    Add GetTotalGoodTested               ***/
/***  dvo   1.257   04/27/07    Fix GetTotalGoodTested               ***/
/***  dvo   1.258   05/12/07    Read REQUIRELOTCONTROL from          ***/
/***                            Site_Config                          ***/
/***  dvo   1.259   05/13/07    Log invalid LoadBoardID to RunTime   ***/
/***                            Error Log file without failing       ***/
/***  dvo   1.260   05/13/07    Fix Linux compile bug in LBID code   ***/
/***  dvo   1.261   05/14/07    Prompt for TIScreenType at FT if reqd***/
/***  dvo   1.262   05/31/07    Initialize enVision result spec to   ***/
/***                            TRUE in ExecuteFlow before running   ***/
/***                            the flow to avoid "remembering" fails***/
/***  dvo   1.263   06/01/07    Use SetEnvisionBooleanParam for the  ***/
/***                            ExecuteFlow fix                      ***/
/***  dvo   1.264   06/05/07    Correct datalog of bad LBID program  ***/
/***  dvo   1.265   06/07/07    Another fix for GetTotalGoodTested   ***/
/***                            to use GetTotalBinTested to get bin  ***/
/***                            counts                               ***/
/***  dvo   1.266   06/20/07    Rework the site_config soak time code***/
/***                            again to handle entries in any order ***/
/***  dvo   1.267   06/30/07    Another fix for GetTotalGoodTested   ***/
/***                            since it has to be called before     ***/
/***                            SummaryBins are updated              ***/
/***  dvo   1.268   06/30/07    Eliminate Ansii C++ MAX_PKG_SIZE err ***/
/***  dvo   1.269   07/07/07    Add support for saving and checking  ***/
/***                            program data to avoid pattern load on***/
/***                            repeat program loads                 ***/
/***  dvo   1.270   07/09/07    Begin adding CheckSum verifications  ***/
/***  dvo   1.271   07/10/07    Only save ProgramInfo if OnHardware  ***/
/***  dvo   1.272   07/11/07    Correct logic in CompareToPrevious   ***/
/***  dvo   1.273   07/12/07    Finish debug of CompareToPrevious    ***/
/***  dvo   1.274   08/20/07    Make UserInput variables local in    ***/
/***                            WaitGetUserInput                     ***/
/***  dvo   1.275   08/28/07    Fixes to code that enforces use of   ***/
/***                            ATLC based on SiteConfig file        ***/
/***  dvo   1.276   09/02/07    Add ClearStdIn to flush all input in ***/
/***                            stdin before waiting for new input   ***/
/***  dvo   1.277   09/02/07    Add GetFusionTesterType and do not   ***/
/***                            allow SkipPatternLoad for FusionEX   ***/
/***                            until LTX fixes bug; SkipPatternLoad ***/
/***                            allowed only for TILotType=Production***/
/***  dvo   1.278   09/11/07    Fix bugs in Handler/Package soak time***/
/***                            setup code.                          ***/
/***  dvo   1.279   09/18/07    Correct RELOAD_PATTERNS logic        ***/
/***  dvo   1.280   10/13/07    Echo the input to user on the Ask    ***/
/***                            function error messages              ***/
/***  dvo   1.281   10/17/07    Add TestProgramValidation            ***/
/***  dvo   1.282   11/09/07    Add dflt prompt in WaitGetUserInput  ***/
/***                            in case an empty prompt received     ***/
/***  dvo   1.283   11/15/07    Read package dimension only after    ***/
/***                            program load complete                ***/
/***  dvo   1.284   11/28/07    Use tcflush in ClearStdIn            ***/
/***  dvo   1.285   12/08/07    Another attempt to eliminate lost    ***/
/***                            prompts when flushing stdin          ***/
/***  dvo   1.286   12/12/07    Comment out code in ClearStdIn to    ***/
/***                            prevent loss of stdout prompts and   ***/
/***                            replace with the old code that was   ***/
/***                            in WaitGetUserInput                  ***/
/***  dvo   1.287   12/27/07    Implement ProgramUpdateCheck for SPC ***/
/***                            Rule 1D (changes to executable)      ***/
/***  dvo   1.288   01/14/08    Modify ProgramUpdateCheck to save    ***/
/***                            detail file with clear name, but     ***/
/***                            encode the pathname in summary list  ***/
/***  dvo   1.289   01/15/08    Put loadboard cal routines into      ***/
/***                            RunLoadBoardCalibration routine      ***/
/***  dvo   1.290   01/15/08    Add option to rerun LoadBoard Cal    ***/
/***                            automatically in BoardCheck based on ***/
/***                            environment variable CAL_AT_LOTCHANGE***/
/***  dvo   1.291   01/15/08    Provide accurate TesterProfile       ***/
/***                            comment for Board cal reason; Move   ***/
/***                            call to AutoCal to SPC.cxx so it can ***/
/***                            be done for StartOfLot only          ***/
/***  dvo   1.292   01/15/08    Start enforcing legal LBIDs          ***/
/***  dvo   1.293   01/27/08    Change ProgramModificationCheck to   ***/
/***                            distinguish full pathnames           ***/
/***  dvo   1.294   04/13/08    Handle difference between Linux and  ***/
/***                            Solaris cksum output for SPC Rule 1  ***/
/***  dvo   1.295   04/27/08    Correct cksum system call to avoid   ***/
/***                            extraneous csh output from going to  ***/
/***                            checksum file                        ***/
/***  dvo   1.296   05/01/08    Set DEFAULTLC as default required    ***/
/***                            lotcontrol type                      ***/
/***  dvo   1.297   05/05/08    Add HandlerStartLot call             ***/
/***  dvo   1.298   05/06/08    Comment everything in ClearStdin     ***/
/***  dvo   1.299   05/23/08    Start optool with TIoptool.uic for   ***/
/***                            production to eliminate "Save" option***/     
/***  dvo   1.300   05/24/08    Add handlercommlog to SiteConfigVals ***/
/***  dvo   1.301   05/29/08    Change mode of device program detail ***/
/***                            checksum file to 444; Do not write   ***/
/***                            checksum files if TITestArea is      ***/
/***                            ProgramCheckoutArea                  ***/
/***  dvo   1.302   06/16/08    Fix ProgramCheckout logic in checksum***/
/***                            verification code                    ***/
/***  dvo   1.303   11/24/08    Change AskInt to require at least one***/
/***                            character in the input               ***/
/***  dvo   1.304   03/15/09    Add ManageLogDataFiles to manage the ***/
/***                            stdprogram log files                 ***/
/***  dvo   1.305   03/15/09    Add ROLLOVER function to WriteTIFile ***/
/***  dvo   1.306   04/23/09    Remove extraneous "Executing flow"   ***/
/***                            output                               ***/
/***  dvo   1.307   09/20/09    HandlerRestoreAutoRescreenCategories ***/
/***                            called at EndLot to restore any      ***/
/***                            AutoRescreen changes (Castle only)   ***/
/***  dvo   1.308   10/06/09    Log TestSPC ABORT if LotControl ABORT***/
/***                            is used to terminate lots            ***/
/***  dvo   1.309   02/28/10    Changes to support new HandlerDriver ***/
/***                            classes                              ***/
/***  dvo   1.310   03/22/10    Change CheckAllBinRecords to return  ***/
/***                            integer results so calling routine   ***/
/***                            can distinguish what type of BIN     ***/
/***                            setup error exists                   ***/                           
/***  dvo   1.311   04/06/10    Implement TestSPC Rule 28            ***/
/***  dvo   1.312   05/25/10    Process any final GTR/GTS at Segment ***/
/***                            end; Clear EVXA Program Status for   ***/
/***                            EVXA_OK events also                  ***/
/***  dvo   1.313   05/25/10    Allow SKIP_PATTERN_LOAD on EX        ***/
/***  dvo   1.314   06/07/10    Call HandlerDisableSpecialStates at  ***/
/***                            EndLot                               ***/
/***  dvo   1.315   06/26/10    Initialize CurrentUnitData at NewLot ***/
/***  dvo   1.316   06/29/10    Log USP rev to runtimeerrorlog       ***/
/***  dvo   1.317   06/29/10    Log stack traces to file             ***/
/***  dvo   1.318   07/12/10    Log LBID value to testerprofile      ***/
/***  dvo   1.319   07/28/10    Add hooks to skip R10 counts; Add    ***/
/***                            HandlerCheckSPC to EndSegment        ***/
/***  dvo   1.320   08/02/10    Add maximum legal handler HardBin to ***/
/***                            CheckValidBinData                    ***/
/***  dvo   1.321   08/02/10    Correct user output for HARDBIN too  ***/
/***                            big                                  ***/
/***  ags   1.322   08/06/10    Replace HandlerDisableSpecialStates  ***/
/***                            with HandlerEndLot                   ***/
/***  dvo   1.323   08/25/10    Verify that SerialNumber of LBID has ***/
/***                            valid first character                ***/
/***  dvo   1.324   08/26/10    Always pass BoardID check when in    ***/
/***                            simulation                           ***/
/***  dvo   1.325   08/29/10    Fix missing <CR> in CheckAllBinRecord***/
/***  dvo   1.326   08/12/10    Fix MaxLegalHandlerBin check to only ***/
/***                            check "greater-than"; Update GT      ***/
/***                            Summary at EndSegment; Clear GT      ***/
/***                            Summary at EndLot                    ***/
/***  dvo   1.327   09/17/10    Add ProgramPosition argument to      ***/
/***  dvo   1.328   09/27/10    Add HardBin to SetCurrentUnitData    ***/
/***                            HandlerCheckSPC                      ***/
/***  dvo   1.329   10/12/10    Send HandlerSoakTime to TestWare     ***/
/***  dvo   1.330   10/16/10    Change args to SetCurrentUnitData    ***/
/***  dvo   1.331   10/26/10    Move code to set TestProgram variable***/
/***                            TIHandlerSoakTime to HandlerSetup    ***/
/***                            section                              ***/
/***  dvo   1.332   02/14/11    Add ms_sleep to GetBinStruct         ***/
/***  dvo   1.333   02/16/11    Run rule 1F only at StartOfLot       ***/
/***  dvo   1.334   03/03/11    Add GetSoftBinName                   ***/
/***  dvo   1.335   03/06/11    Fix GetSoftBinName to correctly      ***/
/***                            return the string                    ***/
/***  ags   1.336   04/28/11    Fix SPCRule1F                        ***/
/***  dvo   1.337   06/21/11    Fix ReadSiteConfig tag ptr handling  ***/
/***  dvo   1.338   06/21/11    Add requiremxs to SiteConfig         ***/
/***  dvo   1.339   07/25/11    Eliminate compiler warnings          ***/
/***  dvo   1.340   03/08/12    Log Error if HandlerEndLot fails     ***/
/***  phb   1.341   03/26/12    Coverity Fix remove null check in    ***/
/***                            GetSoftBinName.                      ***/
/***  dvo   1.342   04/02/12    Initialize continueload to TRUE in   ***/
/***                            KillRogueProcesses                   ***/
/***  phb   1.343   06/20/12    Add CTCS_Check function              ***/
/***  phb   1.344   06/27/12    Remove text from StartPollingForStd  ***/
/***                            program in CTCS_Check                ***/
/***  dvo   1.345   07/05/12    Remove ON_INIT_FLOW from CTCS_Check  ***/
/***  phb   1.346   07/10/12    Remove ON_INIT_FLOW from while loop  ***/
/***                            in CTCS_Check.                       ***/
/***  dvo   1.347   07/20/12    Unison integration                   ***/
/***                                                                 ***/
/***********************************************************************/

/*******************************************************************
*
*     DESCRIPTION:
*      UserInterfaceUtilites.cxx
*
*     AUTHOR:
*     Michael S. Holman
*
*     HISTORY:    
*     1.00 - Orignal 2000.07.11
*******************************************************************/

/***    include files     ***/
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <poll.h>
#include <termios.h>

#include "UserInterfaceUtilities.hxx"
#include "Encode.hxx"
#include "event_timeout.hxx"
#include "BannerChars.hxx"

const int MAX_DATALOG_NUMBER=10;
const int DL_EXP_COL=0;
const int DL_IMM_COL=1;
const int DL_BUFF_COL=2;

const int SUMMARYWAIT=10;

const char* DataViewerPath="/opt/ltx/ltx_os/com/dataviewer";

extern const char* TITestAreaTypeStrList[];
extern const char* TIHandlerTypeStrList[];
extern boolean TestInProgress;       // Test in progress indicator
extern boolean RetestEnabled;
extern int SegmentPartsTested;
extern int LotSummaryHardBins[];
extern PgmBinInfo bininfo[100];
extern OperatorVariableRec OperatorVariable[MAX_OPERATOR_VARIABLES];
int OperatorVariableIndex = 0;
int InfoFileEntries = 1;
int DlogRow = -1;
extern EVX_PROGRAM_STATE CurrentEVXProgramState;
extern struct SiteConfigRecord SiteConfigValues;
extern int HandlerSoakTime;
extern int HandlerGuardBand;

void WaitForChangeState(EVX_PROGRAM_STATE expectstate, int ms_timeout)
{
    fd_set read_fd;
    int fd_handled;
    int stateSockId= 0;
    ms_timer eventwait;
    eventwait.start();
    do 
    {
      if (check_select(read_fd, fd_handled, stateSockId) >=0)
      {
        CheckStateNotifications(stateSockId, read_fd, fd_handled);
      }
      if (ms_timeout > 0)
      {
        if (eventwait.elapsed() > ms_timeout) break;
      }
    } while (CurrentEVXProgramState != expectstate);
    fflush(stdout);
    ms_sleep(200);
}

/*****************************************************************************
* *** LogError ***
*
*  DESCRIPTION:
*    Logs error message; sets error flag.
*****************************************************************************/
void LogError(const char * fmt, ...)
{
    char DateTime[DATETIME_BUF_SIZE];
    time_t tt = time(0);
    strftime(DateTime, DATETIME_BUF_SIZE-1, "%d %b %Y %H:%M:%S", localtime(&tt));

    char MsgBuf[ERROR_BUF_SIZE];
    int nPrinted = sprintf(MsgBuf, "%s:%d %s %6s ERROR: ", STR_ERROR_BANNER, headnumber, DateTime, StdProgRev);
    if (fmt)
    {
        va_list argp;
        va_start(argp, fmt);
        nPrinted += vsprintf(&MsgBuf[nPrinted], fmt, argp);
        va_end(argp);
    }
    ASSERT(nPrinted < ERROR_BUF_SIZE);

    // ouput the message to run time error file
    TPTIFileName rterrorfile(RuntimeErrorFile);
    WriteTIFile(rterrorfile, "a", MsgBuf, ROLLOVER);
}


/*****************************************************************************
* *** SendLotSummaryPMessage
*
*  DESCRIPTION:
*****************************************************************************/
void SendLotSummaryPMessage()
{
  char msgbuf[DATA_REC_BUF_SIZE] = "\0";
  char binmsg[20];
  for (int bin=1; bin <= MAXHARDBIN; bin++)
  {
    if (LotSummaryHardBins[bin] > 0) 
    {
      sprintf(binmsg, "%d:%d;", bin, LotSummaryHardBins[bin]);
      strcat(msgbuf, binmsg);
    }
  }
  HandlerSendTestWarePMessage("LOTSUM", msgbuf, TRUE);
}

/*****************************************************************************
* *** BinSummary ***
*
*  DESCRIPTION:
*****************************************************************************/
void BinSummary()
{
    TesterObjects.Program->clearStatus();
    EVXA_ChkError("GetMaxBinObjects BinSummary");
    EVXA_ChkError(TesterObjects.Program->setSummary(EVX_UpdateFinal, EVXA::OFF), "setSummary BinSummary UpdateFinal");
    EVXA_ChkError(TesterObjects.Program->setSummary(EVX_ClearPartial, EVXA::OFF), "setSummary BinSummary ClearPartial");
    EVXA_ChkError(TesterObjects.Program->setSummary(EVX_ClearFinal, EVXA::OFF), "setSummary BinSummary ClearFinal");
    EVXA_ChkError(TesterObjects.Program->outputFinalSummary(), "outputFinalSummary BinSummary");
    fprintf(stdout, "Waiting for summary to finish\n");
    WaitForChangeState(EVX_SUMMARY_COMPLETE, NO_TIMEOUT);
}
 
/*****************************************************************************
* *** LotSummary ***
*
*  DESCRIPTION:
*****************************************************************************/
void LotSummary()
{
    TesterObjects.Program->clearStatus();
    EVXA_ChkError("GetMaxBinObjects LotSummary");
    EVXA_ChkError(TesterObjects.Program->setSummary(EVX_UpdateFinal, EVXA::ON), "setSummary LotSummary UpdateFinal");
    EVXA_ChkError(TesterObjects.Program->setSummary(EVX_ClearPartial, EVXA::ON), "setSummary LotSummary ClearPartial");
    EVXA_ChkError(TesterObjects.Program->setSummary(EVX_ClearFinal, EVXA::ON), "setSummary LotSummary ClearFinal");
    EVXA_ChkError(TesterObjects.Program->outputFinalSummary(), "outputFinalSummary LotSummary");
    fprintf(stdout, "Waiting for summary to finish\n");
    WaitForChangeState(EVX_SUMMARY_COMPLETE, NO_TIMEOUT);
    EVXA_ChkError(TesterObjects.Program->clearFinalSummary(), "clearFinalSummary");
    fprintf(stdout, "Waiting for summary to finish\n");
    WaitForChangeState(EVX_SUMMARY_COMPLETE, NO_TIMEOUT);
    EVXA_ChkError(TesterObjects.Program->setLotInformation(EVX_LotNextSerial, "1"), "set Serial#");
}
 


/*****************************************************************************
* *** LotHeader ***
*
*  DESCRIPTION:
*    Prints out the lot header used in Bin Summaries and routine tracking.
*****************************************************************************/
void LotHeader()
{
}
 


/*****************************************************************************
* *** NewLot ***
*
*  DESCRIPTION:
*****************************************************************************/
void NewLot(LotInformationChangeType ctype, const char* lcestr)
{
    EndLot(lcestr, Rule10YES);
    if (ctype != NewLotInfo) 
      ClearGlobalSpecs();
    CurrHandler->ClearCurrentUnitData();
    RunOperatorSetup(ctype);

    ReadSiteConfigFile();
    SPCRulesEnabling(NOT_PROGRAM_LOADING);

    ExecuteFlow(EVOF_ON_INIT_FLOW);
    ExecuteFlow(EVOF_ON_LOAD);
    ExecuteFlow(EVOF_ON_POWERDOWN);
    TIScreenType screentype = GetTWLotControlScreenType(GetOperatorVariableValue("TIIScreenType"));
    CurrHandler->HandlerLotStart(screentype, TISMS370Lot.ptr());
    HandlerSet("@NEWLOT");
    HandlerUpdateID();
    TestWareNewSegment();

    fprintf(stdout, "\n\n\n Hit start test on handler or prober, or a Return for menu\n\n");
}
 

/*****************************************************************************
* *** EndSegment ***
*
*  DESCRIPTION:
*    Performs all functions for end of segment.
*****************************************************************************/
void EndSegment(const char* lcestr, const boolean spcendlot)
{
   EVXA_ChkError("isTesterLoaded EndSegment");
   if (SPCRulesEnabled)
   {
     SPCProcessGT();
   }
   SegmentPartsTested = GetTotalTested();
   UpdateLotSummary();
   UpdateGTSummary();
   if ((strcmp(lcestr, "YES") == 0) || (strcmp(lcestr, "PARTIAL")==0)) {
     SendLotSummaryPMessage();
   }
   if (SPCRulesEnabled) 
   {
     if  (strcmp(lcestr, "ABORT") == 0)
     {
       SPCAbortLot();
     }
     else
     {
       ProgramCheckSPC(TRUE, DuringLot);
       HandlerCheckSPC(DuringLot);
       HandlerBinCheckSPC(FALSE);
       HandlerSortCheckSPC(FALSE);
     }
   }
  if (!spcendlot)    // SPC EndLot, this must be deferred until after rule checks
  {
    TestWareEndSegment(lcestr);
    LotSummary();
  }
  CurrHandler->HandlerRestoreAutoRescreenCategories();
}
 
 

/*****************************************************************************
* *** EndLot ***
*
*  DESCRIPTION:
*    Performs all functions for end of lot.
*****************************************************************************/
void EndLot(const char* lcestr, boolean doR10)
{
  if (TILotTestActive)
  {
    if (SPCRulesEnabled)
    {    SPCRulesEndLot(lcestr, doR10);
    }
    else
    {    EndSegment(lcestr, FALSE); 
    }
    RetestEnabled = FALSE;
  }
  LotSummary();
  ClearLotSummary();
  // ags CurrHandler->HandlerDisableSpecialStates();
  if (CurrHandler->HandlerEndLot()) { LogError("HandlerEndLot FAILED"); }
  ClearGTSummaryCounters();
  TILotTestActive = FALSE;

}



/*****************************************************************************
* *** TestWareNewSegment ***
*
*  DESCRIPTION:
*****************************************************************************/
void TestWareNewSegment()
{
    TILotTestActive = TRUE;               //  Set TILotTTestActive when S message sent
    if (!CurrHandler->IsTWACProber()) {   //  TWAC does NewSegment automatically
      HandlerSet("@TWNS");
      TestWareSegmentOpen = TRUE;
    }
}

/*****************************************************************************
* *** TestWareEndSegment ***
*
*  DESCRIPTION:
*****************************************************************************/
void TestWareEndSegment(const char* lcestr)
{
    if (!CurrHandler->IsTWACProber())                 //  TWAC does EndSegment automatically
        if (TestWareSegmentOpen) {
          if ((strcmp(lcestr, "YES") ==0 ) || (strcmp(lcestr, "PARTIAL") == 0)) {
            HandlerSet("@ENDLOT");
          }
          char endmsg[50] = "@TWES ";
          strncat(endmsg, lcestr,sizeof(endmsg)-1);
          HandlerSet(endmsg);
          TestWareSegmentOpen = FALSE;
        }
        else
          fprintf(stdout, "Tried to End TestWare Segment that is not open!\n\n");
}

/*****************************************************************************
* *** WaitForProgramExecutionComplete
* 
*  DESCRIPTION:
*     Waits for program execution to complete, if test is currently 
*     in progress
*****************************************************************************/
void WaitForProgramExecutionComplete(int ms_delay, const char *outstr)
{
  if (outstr) { LogError(outstr); }
  while (TestInProgress) 
  {
    ReadPendingNotifications();
    if (TestInProgress)
      ms_sleep(ms_delay);
  }
  if (outstr) { LogError("DUT test finished"); }
}

/*****************************************************************************
* *** StopPollingForStdprogram
* 
*  DESCRIPTION:
*     Stops handler polling to do some stdprogram work, then waits until 
*     current unit is done testing
*****************************************************************************/
static int     StopPollingStack = 0;                                // Declare counter to track Stop/Starts
static boolean TestingEndEnable = TRUE;                             // Control for TestingEnd
void StopPollingForStdprogram(const char* stopreason)
{
  if (StopPollingStack == 0) 
  { 
    HandlerSet("@SPD");                                            // Turn off polling if not already off
    TestingEndEnable = TRUE;                                       // Next TestingEnd is allowed
  }
  StopPollingStack++;
  ReadPendingNotifications();
  WaitForProgramExecutionComplete(100);
  ms_sleep (100);                                             // Wait for EIM to do EndOfTest
  if (TestingEndEnable)                                       //  TESTING_END message if not already sent
  { 
     HandlerSet("@TE");
     TestingEndEnable = FALSE;                                // No more TE until SPD stack fully unwrapped
  }
  GetEIMTesterProfileEvents();                                // Log any pending OEE events
  
}

/*****************************************************************************
* *** StartPollingForStdprogram
* 
*  DESCRIPTION:
*     Starts handler polling after a stop for stdprogram work
*****************************************************************************/
void StartPollingForStdprogram(const char* sendstr)
{
    StopPollingStack --;
    if (StopPollingStack == 0) { HandlerSet(sendstr); }
    else if (StopPollingStack < 0) { LogError("StopPollingStack bad value %d", StopPollingStack); }
}

/*****************************************************************************
* *** LogTesterResourcesUsed ***
*
*  DESCRIPTION:
*****************************************************************************/
void LogTesterResourcesUsed()
{
    DBG_NOT_IMPLEMENTED("LogTesterResourcesUsed");
}

/*****************************************************************************
* *** OnHardware
*
*  DESCRIPTION: Determines if this is simulation or hardware. Returns TRUE on
                hardware, FALSE if simulation
*****************************************************************************/
boolean OnHardware()
{
    return true;
    enum
    {
        MODE_UNKNOWN,
        MODE_HARDWARE,
        MODE_SIM
    };
    static int mode = MODE_UNKNOWN;
    if (mode == MODE_UNKNOWN && (strlen(TesterName) > 0))
    {    mode = strstr(TesterName, "_sim") ? MODE_SIM : MODE_HARDWARE;
    }
    return (mode == MODE_HARDWARE ? TRUE : FALSE);
}



/*****************************************************************************
* *** Halt ***
*
*  DESCRIPTION:
*****************************************************************************/
void Halt()
{
    EndLot("YES", Rule10NO);

    TesterProfile("Halt to end Program", PROGRAM_END);
    exit(EXIT_FAILURE);
}
 

/*****************************************************************************
* *** EnvironmentCompare ***
*
*  DESCRIPTION:
*    Reads an Environmental variable, compares to a string, returns result
*       TRUE if they match, FALSE if they do not
*****************************************************************************/
boolean EnvironmentCompare(const char* envvar, const char* comparestr)
{
    const char* environmentstring = getenv(envvar);
    if (environmentstring == NULL) return FALSE;
    if (strcmp(environmentstring, comparestr) == 0) return TRUE;
    else return FALSE;
}



/*****************************************************************************
* *** MiniDiags ***
*
*  DESCRIPTION:
*    Runs the mini diags flow.
*****************************************************************************/
boolean MiniDiags(const char* context, int /*spectype*/)
{
    char mdfile[MAX_PATH+1];
    char datetime[DATETIME_BUF_SIZE];
    char mdfailline[256];

    if (SkipMiniDiags()) 
    { 
      TesterProfile("MiniDiags Start", MINI_DIAGS_BEGIN);
      cout << "\n\n\nWARNING...WARNING...MiniDiags being skipped!!!\n"; 
      TesterProfile("MiniDiags Skipped", MINI_DIAGS_END);
      return TRUE;
    }
    else
    {
      TesterProfile("MiniDiags Start", MINI_DIAGS_BEGIN);
      cout << "\n\n\nEXECUTING MINIDIAGS FOR " << context << ". Check Dataviewer for output.\n";
      SetEnvisionParam("MINIDIAGPOSITION.Typ.TIGlobalTypes", context);
      SetEnvisionBooleanParam("TIExecMiniDiags.Typ.TIGlobalTypes", TRUE);
      MiniDiagsStatus.mdtime = time(0);
      ExecuteFlow(EVOF_ON_INIT_FLOW);
      boolean result =  ExecuteFlow(MINIDIAGS_FLOW, STR_MINIDIAGS_RESULT);
      ExecuteFlow(EVOF_ON_POWERDOWN);
      MiniDiagsStatus.mdresult = result;
      SetEnvisionBooleanParam("TIExecMiniDiags.Typ.TIGlobalTypes", FALSE);
      cout << "MINIDIAGS RESULT FOR " << context << " IS " << (result ? "PASS.\n" : "FAIL.\n");
      BuildFileNameString(mdfile, MiniDiagsFailFile);
      BuildDateTimeString(MiniDiagsStatus.mdtime, datetime);
      sprintf(mdfailline, "%-22.22s %-20.20s %-14.14s %4s %8s", datetime+1, context, deviceprogram, (result ? "PASS" : "FAIL"), StdProgRev);
      WriteTIFile(mdfile, "a", mdfailline, ROLLOVER);
      char mddone[20];
      strcpy(mddone, (result ? "MiniDiags PASS" : "MiniDiags FAIL"));
      TesterProfile(mddone, MINI_DIAGS_END);
      return result;
    }
}

/*****************************************************************************
* *** UpdateLoadBoardID ***
*
*  DESCRIPTION:
*    Runs the mini diags flow to read the LoadBoardID
*****************************************************************************/
boolean UpdateLoadBoardID()
{
  TesterProfile("Reading LoadBoardID", DIB_DIAGNOSTIC_BEGIN);
  SetEnvisionBooleanParam("TIExecMiniDiags.Typ.TIGlobalTypes", FALSE);
  SetEnvisionBooleanParam("TIExecZTest.Typ.TIGlobalTypes", FALSE);
  SetEnvisionBooleanParam("TIExecLoadBoardID.Typ.TIGlobalTypes", TRUE);
  SetEnvisionBooleanParam("TIExecCTCSStatus.Typ.TIGlobalTypes", FALSE);
  ExecuteFlow(EVOF_ON_INIT_FLOW);
  ExecuteFlow(MINIDIAGS_FLOW);
  ExecuteFlow(EVOF_ON_POWERDOWN);
  SetEnvisionBooleanParam("TIExecLoadBoardID.Typ.TIGlobalTypes", FALSE);
  TIReadBoardID(CurrentLoadBoardID);
  boolean status=TIValidateLoadBoardID(CurrentLoadBoardID);
  char profilemsg[80];
  sprintf(profilemsg, "LoadBoardID %s", CurrentLoadBoardID);
  TesterProfile(profilemsg, DIB_DIAGNOSTIC_END);
  return status;
}



/*****************************************************************************
* *** BoardCheck ***
*
*  DESCRIPTION:
*    Ensures that environment variables are set appropriately for production.
*****************************************************************************/
boolean BoardCheck()
{
    boolean rtnval;
    TesterProfile("BoardCheck Start", DIB_DIAGNOSTIC_BEGIN);
    ExecuteFlow(EVOF_ON_INIT_FLOW);
    rtnval = ExecuteFlow(BOARDCHECK_FLOW, STR_BOARDCHECK_RESULT);
    ExecuteFlow(EVOF_ON_POWERDOWN);
    char bcdone[20];
    strcpy(bcdone, (rtnval ? "BoardCheck PASS" : "BoardCheck FAIL"));
    TesterProfile(bcdone, DIB_DIAGNOSTIC_END);
    return rtnval;
}

/*****************************************************************************
* *** CTCS_Check ***
*
*  DESCRIPTION:
*    Ensures that if the CTCS is in error mode the hander does not index.
*    CTCS is in error mode when CTCS_Error True.
*****************************************************************************/
void CTCS_Check()
{
    boolean CTCS_Status;

    const char * ctcs_enabled = GetEnvisionParam("CTCS_Enabled.Meas");
    if (strcmp(ctcs_enabled, "TRUE") == 0)
     {

        SetEnvisionBooleanParam("TIExecMiniDiags.Typ.TIGlobalTypes", FALSE);
        SetEnvisionBooleanParam("TIExecZTest.Typ.TIGlobalTypes", FALSE);
        SetEnvisionBooleanParam("TIExecLoadBoardID.Typ.TIGlobalTypes", FALSE);
        SetEnvisionBooleanParam("TIExecCTCSStatus.Typ.TIGlobalTypes", TRUE);
        ExecuteFlow(MINIDIAGS_FLOW);
        const char * CTCS_State = GetEnvisionParam("CTCS_Error.Meas");
        CTCS_Status = ((strcmp(CTCS_State, "TRUE") == 0) ? TRUE : FALSE);
        if (CTCS_Status == TRUE )
         {
           cout << "CTCS TEMPERATURE CONTROLLER ERROR" << endl;
           cout << "Possible Causes:"  << endl;
           cout << "Liquid Nitrogen - No Flow" << endl;
           cout << "Need to Purge LN2 Supply Line" << endl;
           cout << "PRESS RESET BUTTON ON THE CTCS BOX ONCE ISSUE IS RESOLVED" << endl; 
           StopPollingForStdprogram("CTCS Guardband");
           TesterProfile("CTCS Out of Range",HANDLER_TIMEOUT);
           TesterProfile("CTCS Guardband",HANDLER_GUARDBAND_EVENT);
           CurrHandler->HandlerRedLight(TRUE);
           while (CTCS_Status == TRUE )
             {
               ExecuteFlow(MINIDIAGS_FLOW);
               CTCS_Status = ((strcmp(GetEnvisionParam("CTCS_Error.Meas"), "TRUE") == 0) ? TRUE : FALSE);
               sleep(1);
             }
           CurrHandler->HandlerRedLight(FALSE);
           TesterProfile("Restart after CTCS Error",HANDLER_RESTART);
           StartPollingForStdprogram();

         }
        SetEnvisionBooleanParam("TIExecCTCSStatus.Typ.TIGlobalTypes", FALSE);
     }
}



/*****************************************************************************
* *** ExecuteFlow ***
*
*  DESCRIPTION:
*    Runs the specified flow
*****************************************************************************/
void ExecuteFlow(evo_flow_entry_point flow)
{
    TesterObjects.Program->clearStatus();
    int numloadedsites = TesterObjects.Program->getNumberOfLoadedSites();
    EVXA_ChkError("getNumberOfLoadedSites");
    int* loadedsites = TesterObjects.Program->getLoadedSites();
    EVXA_ChkError("getLoadedSites");
    EVXA_ChkError(TesterObjects.Program->setSelectedSites(numloadedsites, loadedsites), "setSelectedSites");

    TesterObjects.statePtr->unregisterNotification(EVX_PROGRAM_CHANGE);
    TesterObjects.statePtr->unregisterNotification(EVX_PROGRAM_RUN_DONE);
    TesterObjects.statePtr->unregisterNotification(EVX_TESTER_READY);
    TesterObjects.Program->clearStatus();
    EVXA_ChkError(TesterObjects.Program->executeFlow(flow, EVXA::WAIT), "executeFlow");
    TesterObjects.statePtr->registerNotification(EVX_PROGRAM_CHANGE);
    TesterObjects.statePtr->registerNotification(EVX_PROGRAM_RUN_DONE);
    TesterObjects.statePtr->registerNotification(EVX_TESTER_READY);
    TesterObjects.Program->clearStatus();
    
}



/*****************************************************************************
* *** ExecuteFlow ***
*
*  DESCRIPTION:
*    Runs the specified flow and returns the flow PASS/FAIL result.
*****************************************************************************/
boolean ExecuteFlow(evo_flow_entry_point flow, const char* result_var_name)
{
    boolean rtnval;
    TesterObjects.Program->clearStatus();
    int numloadedsites = TesterObjects.Program->getNumberOfLoadedSites();
    EVXA_ChkError("getNumberOfLoadedSites");
    int* loadedsites = TesterObjects.Program->getLoadedSites();
    EVXA_ChkError("getLoadedSites");
    EVXA_ChkError(TesterObjects.Program->setSelectedSites(numloadedsites, loadedsites), "setSelectedSites");
    SetEnvisionBooleanParam(result_var_name, TRUE);

    TesterObjects.statePtr->unregisterNotification(EVX_PROGRAM_CHANGE);
    TesterObjects.statePtr->unregisterNotification(EVX_PROGRAM_RUN_DONE);
    TesterObjects.statePtr->unregisterNotification(EVX_TESTER_READY);
    if (!EVXA_ChkError(TesterObjects.statePtr->getStatus(), "unregisterNotification ExecuteFlow2"))
    {
      TesterObjects.statePtr->clearStatus();
    }
    TesterObjects.Program->clearStatus();
    if (EVXA_ChkError(TesterObjects.Program->executeFlow(flow, EVXA::WAIT), "executeFlow2"))
    {
        ms_sleep(500);
        const char * expr_val = GetEnvisionParam(result_var_name);
        rtnval = ((strcmp(expr_val, "TRUE") == 0) ? TRUE : FALSE);
    }
    else
    {
      rtnval = FALSE; 
    }
    TesterObjects.Program->clearStatus();
    TesterObjects.statePtr->registerNotification(EVX_PROGRAM_CHANGE);
    TesterObjects.statePtr->registerNotification(EVX_PROGRAM_RUN_DONE);
    TesterObjects.statePtr->registerNotification(EVX_TESTER_READY);
    if (!EVXA_ChkError(TesterObjects.statePtr->getStatus(), "registerNotification ExecuteFlow2")) 
    { 
      TesterObjects.statePtr->clearStatus(); 
    }
    return rtnval; // 
}



/*****************************************************************************
* *** EVXA_ChkError ***
*
*  DESCRIPTION:
*    Checks EVXA return values & logs error if the EVXA status is not OK.
*    Returns FALSE if an error occured.
*****************************************************************************/
boolean EVXA_ChkError(EVXAStatus status, const char* context)
{
    if (status != EVXA::OK)
    {   LogError(ERR_EVXA_FAIL__sd, context, status);
        TesterObjects.Program->clearStatus();
        return FALSE;
    }
    TesterObjects.Program->clearStatus();
    return TRUE;
}

boolean EVXA_ChkError(const char* context)
{
    return EVXA_ChkError(TesterObjects.Program->getStatus(), context);
}


/*****************************************************************************
* *** PutStr ***
*
*  DESCRIPTION:
*    Prints out message in specified locations (EvxStreams).
*****************************************************************************/
void PutStr(const char* str)
{
    cout << str << "\n";
}



/*****************************************************************************
* *** ClearOperatorVariables ***
*
*  DESCRIPTION: Clears all OperatorVariables
*****************************************************************************/
void ClearOperatorVariables(boolean savelotinfodata)
{
    // Initialize InfofileEntries, leave location 0 blank;
    InfoFileEntries = 1;
    for (int index = 0; index < MAX_OPERATOR_VARIABLES; index++)
    {
      if (savelotinfodata)
      {
        if (!OperatorVariable[index].inlotinfo)
        {
          OperatorVariable[index].clear();
        }
      }
      else
      {
        OperatorVariable[index].clear();
      }
    }
    OperatorVariableIndex = 0;
}



/*****************************************************************************
* *** SetOperatorVariable ***
*
*  DESCRIPTION: Sets an OperatorVariable. If it does not exist then it is
*    added to the list. If the flags string is not NULL or an empty string
*    it is used to set flags if it contains certain strings.
*    Currently supported specifiers:
*        "initall"        - Reset all flags; this is evaluated first so that
*                           "initall inlotinfo" will set inlotinfo TRUE
*        "inlotinfo"      - Set inlotinfo TRUE
*        "hide"           - Set hide TRUE (not displayed to user)
         "autogenerated"  - Set autogenerated TRUE (generated from other
                            lotinfo data, or from program data
*    Returns the OperatorVariable index.
*****************************************************************************/
int SetOperatorVariable(const char* tag, const char* value, const char* flags)
{
    // update the opvar setting
    int index = GetOperatorVariableIndex(tag, true);
    strncpy(OperatorVariable[index].token, tag,sizeof(OperatorVariable[index].token)-1);
    strncpy(OperatorVariable[index].value, value,sizeof(OperatorVariable[index].value)-1);
    if (flags && *flags)
    {   if (strstr(flags, "initall"))
        {    OperatorVariable[index].inlotinfo = FALSE;
             OperatorVariable[index].autogenerated = FALSE;
        }
        if (strstr(flags, "inlotinfo"))     { OperatorVariable[index].inlotinfo = TRUE; }
        if (strstr(flags, "hide"))          { OperatorVariable[index].hide = TRUE; }
        if (strstr(flags, "autogenerated")) { OperatorVariable[index].autogenerated = TRUE; }
    }
    OperatorVariableIndex = index;
    return index;
}



/*****************************************************************************
* *** GetOperatorVariableIndex ***
*
*  DESCRIPTION:
*    Checks the parameter argument; if it has already been set then the function
*    returns the index; otherwise if allocate is true it returns the next
*   available index, or if allocate is false it returns 0 (the dummy index).
*****************************************************************************/
int GetOperatorVariableIndex(const char* tag, bool allocate)
{
    int index;
    for (index = 0; index <= InfoFileEntries; index++) 
    {   if (strcasecmp(OperatorVariable[index].token, tag) == 0)
        {    return index;
        }
    }
    index = allocate ? InfoFileEntries++ : 0;
    ASSERT(InfoFileEntries < MAX_OPERATOR_VARIABLES);
    return index;
}



//*****************************************************************************
// iterators and access routines for OperatorVariable array
// The iterators will set the current (selected) variable
// All of this should be encapsulated in a class
//*****************************************************************************
void FirstOperatorVariable()
{
    OperatorVariableIndex = 1;
}
void NextOperatorVariable()
{
    OperatorVariableIndex++;
}
bool IsLastOperatorVariable()
{
    return (OperatorVariableIndex == InfoFileEntries) ? TRUE : FALSE; 
}
bool IsMoreOperatorVariable()
{
    return (OperatorVariableIndex != 0 && OperatorVariableIndex < InfoFileEntries) ? TRUE : FALSE; 
}
//    Set which is the currently selected variable
void SelectOperatorVariable(int index)
{
    ASSERT(index < MAX_OPERATOR_VARIABLES);
    OperatorVariableIndex = index;
}
//    Get the currently selected variable
OperatorVariableRec& CurrentOperatorVariable()
{
    return OperatorVariable[OperatorVariableIndex];
}
// Get value string for the named variable or empty string if unset.
const char* GetOperatorVariableValue(const char* tag)
{
    return OperatorVariable[GetOperatorVariableIndex(tag)].value;
}
// Returns the value string for the indexed variable
const char* GetOperatorVariableValue(int index)
{
    ASSERT(index < MAX_OPERATOR_VARIABLES);
    return OperatorVariable[index].value;
}


/*****************************************************************************
* *** ValidEnumList ***
*
*  DESCRIPTION:
*    Checks the name of the Enum list, determines if it is valid for use in 
*    this load. For instance, TICardType is not valid for final test. 
*****************************************************************************/
boolean ValidEnumList(const char* listname)
{
   if ((strcmp(listname, "TICardType") == 0) && !CurrHandler->IsTIProber())
     return FALSE;
   if ((strcmp(listname, "TIScreenType") == 0) && CurrHandler->IsTIProber())
     return FALSE;
   return TRUE;
}


/*****************************************************************************
* *** IsSet ***
*
*  DESCRIPTION:
*    Checks the parameter argument; if it has already been set then the function
*    returns the index; otherwise 0.
*****************************************************************************/
int IsSet(const char* MenuItem, int NumItems)
{
    if (NumItems < MAX_OPERATOR_VARIABLES)
    for (int ii=0; ii<= NumItems; ii++) 
    {    
         if (strcasecmp(OperatorVariable[ii].token, MenuItem) == 0) { return ii; }
    }
    return 0;
}



/*****************************************************************************
* *** IsSetInLotInfo ***
*
*  DESCRIPTION:
*    Checks to see if the parameter has already been set in the lotinfo
*    file. If it has, returns TRUE, otherwise FALSE.
*    Updates the stored token name if the case differs.
*****************************************************************************/
boolean IsSetInLotInfo(const char* MenuItem, int NumItems)
{ 
     if (NumItems < MAX_OPERATOR_VARIABLES)
    {   for (int ii=0; ii<= NumItems; ii++) 
        {    if (strcasecmp(OperatorVariable[ii].token, MenuItem) == 0)
            {
                if (strcmp(OperatorVariable[ii].token, MenuItem) != 0)
                    strncpy(OperatorVariable[ii].token, MenuItem,sizeof(OperatorVariable[ii].token)-1);
                return OperatorVariable[ii].inlotinfo;
            }
        }
    }
    return FALSE;
}

/*****************************************************************************
* *** EnumIsSetTokenOnly
*
*  DESCRIPTION:
*    Check to see if we are only supposed to check LotInfo for the token, and
*    accept any value assigned, or if we validate the values against the Enum
*    list. 
*
*****************************************************************************/
boolean EnumIsSetTokenOnly(char* token)
{
  if (strcmp(token, "TITestArea") == 0) { return TRUE; }

  return FALSE;
}

/*****************************************************************************
* *** CompareEnumValues
*
*  DESCRIPTION:
*    Compare two values from Enum list, handling any special cases
*
*****************************************************************************/
boolean CompareEnumValues(const char* token, const char* val1, const char* val2)
{
  if (strcmp(token, "TITestTemp") == 0) 
  { 
    if (strncasecmp(val1, val2, 11) == 0) return TRUE;
  }

  if (strcasecmp(val1, val2) == 0) return TRUE;

  return FALSE;
}




/*****************************************************************************
* *** EnumIsSetInLotInfo ***
*
*  DESCRIPTION:
*    Checks to see if the parameter has already been set in the lotinfo
*    file and check to see that the value assigned is a valid member of
*    the Enum list. If it has, returns TRUE, otherwise FALSE.
*****************************************************************************/
boolean EnumIsSetInLotInfo(EnumeratedVariable* MenuItem, int NumItems)
{
      if (NumItems < MAX_OPERATOR_VARIABLES)
        for (int ii=0; ii<= NumItems; ii++) 
{
          if (strcasecmp(OperatorVariable[ii].token, MenuItem->name()) == 0) 
          {
            if (strcmp(OperatorVariable[ii].token, MenuItem->name()) != 0)
              strncpy(OperatorVariable[ii].token, MenuItem->name(),sizeof(OperatorVariable[ii].token)-1);
            for (int jj=0; jj < MenuItem->getnumelements(); jj++)
              if (CompareEnumValues(OperatorVariable[ii].token, OperatorVariable[ii].value, MenuItem->getelemname(jj)))
                if (OperatorVariable[ii].inlotinfo) {
                  strncpy(OperatorVariable[ii].value, MenuItem->getelemname(jj),sizeof(OperatorVariable[ii].value)-1 );
                  return TRUE;
               }
            if (EnumIsSetTokenOnly(OperatorVariable[ii].token))              // If no match, check if we accept any
            {                                                                // string. 
              return TRUE; 
            }
          }
}
    return FALSE;
}



boolean IsSet(zstr& param)
{
    return *param.str() != '\0' ? TRUE : FALSE;
}


const char* GetEnvisionParam(const char* pname)
{
   const char* rtnval;
   TesterObjects.Program->clearStatus();
   rtnval = EV_NS(TesterObjects.Program->getExpression(pname, EVX_SHOW_VALUE));
   zstr failmsg;
   failmsg << "getExpression " << pname;
   EVXA_ChkError(failmsg);
   return rtnval;
}



/*****************************************************************************
* *** SetEnvisionParam ***
*
*  DESCRIPTION:
*    Sets an enVision parameter to the string value given. TRUE if Ok.
*****************************************************************************/
boolean SetEnvisionParam(const char *expr_name, const char *expr_value)
{
    zstr failstr;
    failstr << "setExpression " << expr_name << " : " << expr_value;
    zstr exprstr;
    exprstr.reset() << "'" << expr_value << "'";
    TesterObjects.Program->clearStatus();
    return (EVXA_ChkError(TesterObjects.Program->setExpression(expr_name, exprstr), failstr)) ? FALSE : TRUE;
}

/*****************************************************************************
* *** SetEnvisionParam ***
*
*  DESCRIPTION:
*    Sets an enVision parameter to the integer value given. TRUE if Ok.
*****************************************************************************/
boolean SetEnvisionParam(const char *expr_name, int expr_value)
{
    zstr expr_str; 
    expr_str << expr_value;
    TesterObjects.Program->clearStatus();
    zstr failstr;
    failstr << "setExpression " << expr_name << " : " << expr_value;
    return EVXA_ChkError(TesterObjects.Program->setExpression(expr_name, expr_str), failstr) ? FALSE : TRUE;
}

/*****************************************************************************
* *** SetEnvisionBooleanParam ***
*
*  DESCRIPTION:
*    Sets an enVision parameter to the boolean value given. TRUE if Ok.
*****************************************************************************/
boolean SetEnvisionBooleanParam(const char *expr_name, boolean expr_value)
{
    zstr expr_str;
    expr_str << (expr_value ? "TRUE" : "FALSE");
    TesterObjects.Program->clearStatus();
    zstr failstr;
    failstr << "setExpression " << expr_name << " : " << expr_value;
    return EVXA_ChkError(TesterObjects.Program->setExpression(expr_name, expr_str), failstr) ? FALSE : TRUE;
}


/*****************************************************************************
* *** SetEnvisionEnumParam ***
*
*  DESCRIPTION:
*    Sets an enVision parameter to the enum value given. TRUE if Ok.
*****************************************************************************/
boolean SetEnvisionEnumParam(const char *expr_name, const char *enum_name, const char *enum_value)
{
    zstr expr_value;
    expr_value << "value("<< enum_name << ":" << enum_value  << ")";
    zstr failstr;
    failstr << "setExpression " << expr_name << " : " << enum_value;
    TesterObjects.Program->clearStatus();
    return (EVXA_ChkError(TesterObjects.Program->setExpression(expr_name, expr_value), failstr) ) ? FALSE : TRUE;
}

/*****************************************************************************
* *** TITurnDLogOn ***
*
*  DESCRIPTION:
*    Turns on Datalog to dataviewer with filtering selected by calling routine
*****************************************************************************/

void TITurnDLogOn(EVX_Filter dlogfilter)
{
  long unsigned int streams;
  long unsigned int newstreams;
  char dlimmname[100];
  char dldefername[100];
  if (DlogRow == -1) 
  {
    for (int dl_index = 0; dl_index < MAX_DATALOG_NUMBER; dl_index++)
      {
        memset(dlimmname,0x00,sizeof(dlimmname)-1); 
        strncpy(dlimmname, TesterObjects.Program->getDatalogString(dl_index, DL_IMM_COL, 0),sizeof(dlimmname)-1);
        EVXA_ChkError("getDatalogString immediate");
        memset(dldefername,0x00,sizeof(dldefername)-1);
        strncpy(dldefername, TesterObjects.Program->getDatalogString(dl_index, DL_BUFF_COL, 0),sizeof(dldefername)-1);
        EVXA_ChkError("getDatalogString defered");
        if ((strlen(dlimmname) == 0) && (strlen(dldefername) == 0))
        {
          DlogRow = dl_index;
          break;
        }
      }
    if (DlogRow < MAX_DATALOG_NUMBER)
    {
      if (dlogfilter == EVX_FilterOn) 
        EVXA_ChkError(TesterObjects.Program->setDatalogString(DlogRow, DL_EXP_COL, "Dlog:FilterOn"), "Datalogger setting Dlog:FilterOn");
      else if (dlogfilter == EVX_FilterFail) 
        EVXA_ChkError(TesterObjects.Program->setDatalogString(DlogRow, DL_EXP_COL, "Dlog:FailOnly"), "Datalogger setting Dlog:FailOnly");
      else
        EVXA_ChkError(TesterObjects.Program->setDatalogString(DlogRow, DL_EXP_COL, "Dlog:FilterOff"), "Datalogger setting Dlog:FilterOff");
      EVXA_ChkError(TesterObjects.Program->setDatalogString(DlogRow, DL_IMM_COL, "enVision_AsciiDL"), "Datalogger setting enVision_AsciiDL");
      EVXA_ChkError(TesterObjects.Program->setDatalogString(-1,-1,"EXEC_OUTPUT_CHANGE"), "Datalogger setting EXEC_OUTPUT_CHANGE");
  
      switch (DlogRow)
      {
        case 0: streams = DLUSER0; break;
        case 1: streams = DLUSER1; break;
        case 2: streams = DLUSER2; break;
        case 3: streams = DLUSER3; break;
        case 4: streams = DLUSER4; break;
        case 5: streams = DLUSER5; break;
        case 6: streams = DLUSER6; break;
        case 7: streams = DLUSER7; break;
        case 8: streams = DLUSER8; break;
        case 9: streams = DLUSER9; break;
        default : streams = 0;
      }

      newstreams = TesterObjects.cxnPtr->getStreams(DataViewerName, EV_IO_TYPE_DATAVIEWER) | streams;
      EVXA_ChkError("getStreams");
      EVXA_ChkError(TesterObjects.cxnPtr->setStreams(DataViewerName,EV_IO_TYPE_DATAVIEWER, newstreams),"datalogger streams");

    }
    else
    {  
      DlogRow = -1;
      cerr << "Cannot turn on Datalogger, Too many DLog clients already enabled.\n";
    }
  }
  else
  {
    cerr << "Datalogger already turned on.\n";
  }
}

/*****************************************************************************
* *** TITurnDLogOff ***
*
*  DESCRIPTION:
*    Turns off all Datalog to dataviewer
*****************************************************************************/

void TITurnDLogOff()
{
  TesterObjects.Program->clearStatus();
  if (DlogRow != -1)
  {
    EVXA_ChkError(TesterObjects.Program->setDatalogString(DlogRow,DL_EXP_COL,"Dlog:FilterOff"), "datalogger set off");
    EVXA_ChkError(TesterObjects.Program->setDatalogString(DlogRow,DL_IMM_COL,""), "datalogger col 1 blanked");
    EVXA_ChkError(TesterObjects.Program->setDatalogString(-1,-1,"EXEC_OUTPUT_CHANGE"), "Datalogger set off EXEC_OUTPUT_CHANGE");
    DlogRow = -1;
  }
}


/*****************************************************************************
* *** LookupOrMenu ***
*
*  DESCRIPTION:
*    Checks the variable argument; if it has already been set then the function
*    checks that it is a valid selection from the list specified.
*    If OK it returns w/o modifying it. Otherwise it will present a menu to
*    the operator. When a value is selected it will set the variable and return.
*****************************************************************************/
boolean LookupOrMenu(zstr& param, const char* headline, const char** list)
{
    if (IsSet(param) && IsInList(param, list)) { return TRUE; }

    // param not set or was not valid so ask operator for value
    int max_choice = PrintMenu(headline, list, 1);
    int selection = AskInt("Enter selection --> ", 1, max_choice);
    param = selection;
    return TRUE;
}



/*****************************************************************************
* *** PollStdin ***
*  DESCRIPTION:
*    Polls Stdin for input for a specified time. If no input, returns 
*       false, otherwise returns true. pollwait time is in milliseconds.
*
*****************************************************************************/
boolean PollStdin(long pollwait_ms)
{
    const long PollTime = 50;
    fd_set read_fd;
    int fd_handled;
    struct pollfd fdlist[] = { { fileno(stdin), POLLIN, 0 } };

    int stateSockId= 0;

    if (SPCRulesEnabled && !pollwait_ms) 
    {
      ProgramCheckSPC(TRUE, DuringLot);
    }

    if (TesterObjects.TestProgramLoadComplete)
    {
      TPTIFileName lotinfofilepath(TILotInfoFile);
      if (access(lotinfofilepath, R_OK) == 0)
      {
         cout << "\n\n\n\n\n NEW LOTINFO FILE DETECTED. PLEASE EXIT FROM MENU TO PROCESS NEW LOTINFO FILE.\n\n";
      }
    }
   
    for (ms_timer timeout(pollwait_ms); ; ms_sleep(PollTime))
    {
        if (check_select(read_fd, fd_handled, stateSockId) >=0)
        {
          CheckStateNotifications(stateSockId, read_fd, fd_handled);
        }
        if (poll(fdlist, 1, 0) > 0) { return TRUE; }
        if (timeout.done()) break;
    }
    return FALSE;
}


/*****************************************************************************
* *** ReadPendingNotifications ***
*  DESCRIPTION:
*    Reads all pending enVision notifications, to keep output in appropriate 
*    sequence.
*
*****************************************************************************/
void ReadPendingNotifications()
{
  fd_set read_fd;
  int fd_handled;
  int stateSockId= 0;
  for (int ii=1; ii <=100; ii++)
  {
    if (check_select(read_fd, fd_handled, stateSockId))
    {
      if (!CheckStateNotifications(stateSockId, read_fd, fd_handled)) { break; }     // Read until out of pending state notifications
    }
    else break;                                                                      // Stop if there are no selects waiting
  }
  cout << flush;
}



/*****************************************************************************
* *** ClearStdIn ***
*  DESCRIPTION:
*    Flushes all characters waiting on stdin, in preparation for reading new 
*    operator input. This prevents type-ahead, but also prevents accidental input
*
*****************************************************************************/
void ClearStdIn()
{
/*
  fflush(stdout);
  tcdrain(STDOUT_FILENO);
  tcflush(STDIN_FILENO, TCIFLUSH);
    if (PollStdin(10)) 
    {
      char bufjunk[USER_INPUT_BUF_SIZE];                            // Clear any junk in input buffer
      cin.getline(bufjunk, USER_INPUT_BUF_SIZE);                    // Only works if input has <CR>
    }
*/
}

/*****************************************************************************
* *** WaitGetUserInput ***
*
*  DESCRIPTION:
*    Clears all input on stdin, then waits for user input.
*    If there is a timeout waiting for user input then the default value is 
*       returned. A timeout value of 0 indicates an infinite timeout. Skips over 
*       leading whitespace.
*****************************************************************************/
const char* WaitGetUserInput(long timeout_ms, const char* prompt, const char* dflt_val)
{
    const char*  UserInputStr = "";
    static zstr  UserInputBuf(USER_INPUT_BUF_SIZE);

    time_t timenow;
    ms_timer OperatorInputTimer;
    long popupwait;                                    // Add popupwait to differentiate between Prod and Eng
    const long PRODUCTION_REPEAT_POPUP_WAIT = 300000;  // 5 minutes (300 seconds, 300,000ms) repeated PopUp timeout after first PopUp
    const long ENGINEERING_POPUP_WAIT = 600000;        // 10 minutes (600 seconds, 600,000ms) engineering PopUp wait
    TIOEEEventType saveevent = NO_OPERATOR_EVENT;      // Used for PopUp hearbeat
    ReadPendingNotifications();                        // Read all pending notifications
    ClearStdIn();                                      // Clear any junk in input buffer

    ASSERT(timeout_ms >= 0);
    popupwait = (((TILotType == EngineeringLot) && (TITestArea == Engineering) && timeout_ms) ? ENGINEERING_POPUP_WAIT : timeout_ms);
    boolean popupcalled = FALSE;
    for (;;)
    {
        if (prompt) { fprintf(stdout, prompt); }
        else { fprintf(stdout, "Empty Prompt -->"); }
        fflush(stdout);
        tcdrain(STDOUT_FILENO);
        timenow = time(0);
        OperatorInputTimer.start();
        if (popupwait == 0 || PollStdin(popupwait)) { break; }
        popupwait = PRODUCTION_REPEAT_POPUP_WAIT;
        if (popupcalled) { TesterProfile("PopUpMenu End", POP_UP_MENU_END); }
        TesterProfileDateTime("Wait for input PopUpMenu", POP_UP_MENU_BEGIN, popupcalled ? time(0) : timenow);
        PopUpMenu(OperatorInputTimer.elapsed_s()/60, saveevent, popupcalled ? time(0) : timenow);
        popupcalled = TRUE;        
    }
    while (!PollStdin(1000));                               // Polls for StateNotifications
    if (popupcalled) { TesterProfile("WaitForInput PopUpMenu End", POP_UP_MENU_END); }
    cin.getline(UserInputBuf.ptr(), UserInputBuf.capacity());
    if (UserInputBuf.empty())
    {   return dflt_val;
    }
    UserInputStr = UserInputBuf.eatwhite();
    return UserInputStr;
} 



/*****************************************************************************
* *** PrintBanner ***
*
*  DESCRIPTION:
*    Prints a message to screen as a large banner, multiple characters high
*****************************************************************************/
void PrintBanner(const char* bannerstr)
{
  int numofletter = 0;
  fprintf(stdout, "\n");
  for (int ii=0; ii<7; ii++)
  {
    for (int jj=0; jj < (int) strlen(bannerstr); jj++)
    {
      numofletter = ((int) bannerstr[jj]) - ((int) 'A');
      if ((numofletter >=0) && (numofletter < 26))
        fprintf(stdout, "%s ", Letters[numofletter][ii]);
      else
        fprintf(stdout, "     ");
    }
    fprintf(stdout, "\n");
  }
}


/*****************************************************************************
* *** PrintMenu ***
*
*  DESCRIPTION:
*    Prints a menu from a null-string-terminated array of strings. The menu is
*    displayed with a number at the left side of each menu line. The numbers
*    start at the value specified by the offset argument.
*****************************************************************************/
int PrintMenu(const char* headline, const char** list, int offset)
{
    ASSERT(list != NULL);
    if (headline && *headline != '\0') { cout << headline << endl; }
    int i;
    for (i = 0; *list[i] && *list[i] != '\0'; i++)
    {
         cout << "\t\t" << i+offset << " : " << list[i] << endl;
    }
    ASSERT(*list[i] == 0);
    return (i-1)+offset;            // MaxValue is the list entry prior to the NULL
}



/*****************************************************************************
* *** PrintMenu ***
*
*  DESCRIPTION:
*    Prints a menu from a null-string-terminated array of strings. Each menu
*    line is expected to start with a character that matched one in the chr_list.
*    Only lines that have a 1st char that matches one in the chr_list will be
*    printed.
*****************************************************************************/
int PrintMenu(const char* headline, const char** list, const char* chr_list, const char* prefix)
{
    ASSERT(list != NULL);
    ASSERT(chr_list != NULL);
    if (headline && *headline != '\0') { cout << headline << endl; }
    int i;
    for (i = 0; *list[i] && *list[i] != '\0' && *chr_list != '\0'; i++, chr_list++)
    {   if (strchr(chr_list, *list[i]))
        {    cout << prefix << "\t\t" << *chr_list << " : " << list[i] << endl;
        }
    }
    ASSERT(*list[i] != 0);
    return i;
}



/*****************************************************************************
* *** AskStr ***
*
*  DESCRIPTION:
*    Prompts user for a string response. Returns the string.
*****************************************************************************/
const char* AskStr(const char* prompt, const char* dflt_val, size_t minlen, size_t maxlen, long timeout_ms, const char* options)
{
    size_t len;
    ASSERT(prompt != NULL);
    ASSERT(minlen <= maxlen);
    zstr prompt_str(prompt);
    if (dflt_val && options && strstr(options, "default"))    // display default value if specified
    {    ASSERT(strlen(dflt_val) <= maxlen);
        prompt_str << " [ " << dflt_val << " ]";
    }
    prompt_str << " -->";
    for (;;)
    {
        const char* str = WaitGetUserInput(timeout_ms, prompt_str, dflt_val);
        if (str == NULL) 
         {
             cerr << "Entry has no characters.\n";
             continue;
         }
        else
         {
           len = strlen(str);
            if (len < minlen)
             {    cerr << "Entry <" << str << "> must be at least " << minlen << " characters.\n";
               continue;
             }
            if (maxlen > 0 && len > maxlen)
             {    cerr << "Entry <" << str << ">  must be at most " << maxlen << " characters.\n";
                continue;
             }
            if (options)
              {    if (strstr(options, "isdigit") && ChkDigit(str) != 0)
                    {    cerr << "Entry <" << str << ">  must have only numeric characters.\n";
                       continue;
                    }
            if (strstr(options, "isalnum") && ChkAlphaNum(str) != 0)
               {    cerr << "Entry <" << str << ">  must have only alpha-numeric characters.\n";
                continue;
               }
          }
        return str;
        }
    }
}



/*****************************************************************************
* *** ChkAlphaNum ***
*
*  DESCRIPTION:
*    Checks that every char of a string is alphanumeric and returns number of chars
*    that are NOT alphanumeric
*****************************************************************************/
int ChkAlphaNum(const char* p) {
    int len = strlen(p);
    int digits = 0;
    for( ; (*p != '\0') ; p++) {
        if (isalnum(*p))  digits++;
    }
    return (len-digits);
}



/*****************************************************************************
* *** ChkDigit ***
*
*  DESCRIPTION:
*    Checks that every char of a string is numeric and returns number of chars
*    that are NOT a digit
*****************************************************************************/
int ChkDigit(const char* p) {
    int len = strlen(p);
    int digits = 0;
    for( ; (*p != '\0') ; p++) {
        if (isdigit(*p))  digits++;
    }
    return (len-digits);
}



/*****************************************************************************
* *** AskInt ***
*
*  DESCRIPTION:
*    Prompts user for a string response. Returns the string.
*****************************************************************************/
int AskInt(const char* prompt, int minval, int maxval, int dflt_val, long timeout_ms)
{
    ASSERT(prompt != NULL);
    ASSERT(minval <= maxval);
    ASSERT(dflt_val >= minval && dflt_val <= maxval);
    zstr dflt_buf;
    dflt_buf << dflt_val;
    for (;;)
    {
        const char* str = WaitGetUserInput(timeout_ms, prompt, dflt_buf);
        if (str == NULL)
         {
             cerr << "Entry has no characters.\n";
         }
        else
         { 
          int val = atoi(str);
          if (ChkDigit(str) != 0) 
           {    cerr << "Entry <" << str << ">  must be all numeric.\n";
            }
          else if (val < minval)
           {    cerr << "Entry <" << str << ">  must be >= " << minval << ".\n";
           }
          else if (val > maxval)
            {    cerr << "Entry <" << str << ">  must be <= " << maxval << ".\n";
           }
          else 
           { 
            return val; 
           }
         } 
    }
}



/*****************************************************************************
* *** AskChr ***
*
*  DESCRIPTION:
*    Prompts user for a char response. Returns the char. Optionally restrict
*    the choices. Does not return until a valid choice is made.
*****************************************************************************/
char AskChr(const char* prompt, const char* valid_choices, char dflt_val, long timeout_ms)
{
    ASSERT(prompt != NULL);
    if (valid_choices) { ASSERT(*valid_choices != '\0'); }    // no zero length str
    zstr prompt_str(prompt);
    charbuf dflt_buf(dflt_val);
    if (dflt_val != '\0') { prompt_str << " [" << dflt_val << "] "; }
    for (;;)
    {
        const char* str = WaitGetUserInput(timeout_ms, prompt_str, dflt_buf);
        if (strlen(str) != sizeof(char))
        {    cerr << "Entry <" << str << ">  must be a single character.\n";
        }
        else if (valid_choices && !strchr(valid_choices, *str))
        {    cerr << "Invalid entry <" << str << "> . Choose one of the following: " << valid_choices << endl;
        }
        else { return *str; }
    }
}



/*****************************************************************************
* *** AskYN ***
*
*  DESCRIPTION:
*    Prompts user for a Yes/No response. Returns TRUE for Y; FALSE for N.
*****************************************************************************/
boolean AskYN(const char* prompt, boolean dflt_val, long timeout_ms)
{
    zstr prompt_str(prompt);
    if (prompt_str) { prompt_str << " (Y/N) "; }
    for (;;)
    {
        char c = toupper(*WaitGetUserInput(timeout_ms, prompt_str, (dflt_val ? "Y" : "N")));
        if ('Y' == c) { return TRUE; }
        if ('N' == c) { return FALSE; }
        cerr << "Invalid entry <" << c << "> . Choose one of the following: Y/N" << endl;
    }
}



/*****************************************************************************
* *** AskIntMenu ***
*
*  DESCRIPTION:
*    Presents a menu to the operator. When a valid value is selected it is
*    returned.
*****************************************************************************/
int AskIntMenu(const char* headline, const char** list, int min_choice)
{
    int max_choice = PrintMenu(headline, list, min_choice);
    return AskInt("Enter selection --> ", min_choice, max_choice, max_choice);
}



/*****************************************************************************
* *** AskChrMenu ***
*
*  DESCRIPTION:
*    Presents a menu to the operator. When a valid value is selected it is
*    returned.
*****************************************************************************/
char AskChrMenu(const char* headline, const char** list, const char* valid_choices, char dflt_val)
{
    PrintMenu(headline, list, valid_choices);
    return AskChr("Enter selection --> ", valid_choices, dflt_val);
}



/*****************************************************************************
* *** LookupOrAskStr ***
*
*  DESCRIPTION:
*    Checks the variable argument; if it has already been set then the function
*    checks that it is a valid selection. Otherwise it will prompt the user.
*    When a value is selected it will set the variable and return.
*****************************************************************************/
void LookupOrAskStr(const char* param, int /*NumItems*/, const char* prompt, size_t minlen, size_t maxlen, const char* dflt_val)
{
    size_t len =  strlen(param);
    if ( len < minlen || len > maxlen)
    {
        {    // previous string did not have the right number of chars so ask operator for value
            cerr << "Error - The current value must have " << minlen << " to " << maxlen << "characters\n" << endl;
            param =  (char *)AskStr(prompt, dflt_val, minlen, maxlen);
        } 
    } 
    return ;
}

/*****************************************************************************
* *** LookupOrAskInt ***
*
*  DESCRIPTION:
*    Checks the variable argument; if it has already been set then the function
*    checks that it is a valid selection. Otherwise it will prompt the user.
*    When a value is selected it will set the variable and return.
*****************************************************************************/
int LookupOrAskInt(const char* MenuItem, int NumItems, const char* prompt, int minval, int maxval, int dflt_val)
{
    int previouslyset = IsSet(MenuItem, NumItems);
    if (previouslyset)
    {
        int param =  atoi(OperatorVariable[previouslyset].value);
        if ( param < minval || param > maxval)
        {    // param not set or was not valid so ask operator for value
            cerr << "The predefined value ( " << param << " ) was invalid!\n";
            param = AskInt(prompt, minval, maxval, dflt_val);
        }
        else { return param; }
    } 
    return 0;
}


/*****************************************************************************
* *** DateTime ***
*
*  DESCRIPTION:
*    Returns current date/time as a string.
*    NOT MULTI-THREAD SAFE since it uses a static buffer.
*****************************************************************************/
const char* DateTime()
{
    static char buf[DATETIME_BUF_SIZE];
    time_t tt = time(0);
    strftime(buf, DATETIME_BUF_SIZE-1, "%d-%b-%Y %H:%M:%S", localtime(&tt));
    return buf;
}



/*****************************************************************************
* *** currentdate ***
*
*  DESCRIPTION:
*    Returns current date as a string.
*    NOT MULTI-THREAD SAFE since it uses a static buffer.
*****************************************************************************/
const char* currentdate()
{
    static char buf[DATETIME_BUF_SIZE];
    time_t tt = time(0);
    strftime(buf, DATETIME_BUF_SIZE-1, "%d-%b-%Y", localtime(&tt));
    return buf;
}



/*****************************************************************************
* *** currenttime ***
*
*  DESCRIPTION:
*    Returns current time as a string.
*    NOT MULTI-THREAD SAFE since it uses a static buffer.
*****************************************************************************/
const char* currenttime()
{
    static char buf[DATETIME_BUF_SIZE];
    time_t tt = time(0);
    strftime(buf, DATETIME_BUF_SIZE-1, "%H:%M:%S", localtime(&tt));
    return buf;
}



/*****************************************************************************
* *** LogToFile ***
*
*  DESCRIPTION:
*    Logs information to a file.
* !!! note: always appends regardless of mode!
*****************************************************************************/
boolean LogToFile(LogMode mode, const char* filename, const char* format, ...)
{
    ASSERT(filename != NULL);
    ASSERT(format != NULL);

    const char *fo_mode = "a";
    char fullfilename[MAX_PATH+1];
    memset(fullfilename,0x00,sizeof(fullfilename)-1);
    switch (mode)
    {
        case WRITE:
            fo_mode = "w";
            strncpy(fullfilename, filename,sizeof(fullfilename)-1);
            break; 
        case APPEND:
            fo_mode = "a";
            strncpy(fullfilename, filename,sizeof(fullfilename)-1);
            break;
        case BUILDFNAME_WRITE:
            fo_mode = "w";
            BuildFileNameString(fullfilename, filename);
            break;
        case BUILDFNAME_APPEND:
            fo_mode = "a";
            BuildFileNameString(fullfilename, filename);
            break;
        default:
            fo_mode = "a";
    }
    FILE *logfile = fopen(fullfilename, "a");
    if (logfile) 
    {
        va_list argp;
        va_start(argp, format);
        vfprintf(logfile, format, argp);
        va_end(argp);
        fclose(logfile);
        return TRUE;
    }
    else
    {    output << "Could not open log file: \"" << fullfilename << "\"\n";
        return FALSE;
    }
    
}

/*****************************************************************************
* *** AddSingleQuotes
*
*  DESCRIPTION:
*    Adds single quote marks around a string for enVision string compatibility
*****************************************************************************/

void AddSingleQuotes(char* cnvtstr)
{
  char tempstr[512];
  strcpy(tempstr, "'");
  strncat(tempstr, cnvtstr,sizeof(tempstr)-2);
  strcat(tempstr, "'");
  strcpy(cnvtstr, tempstr);
}

/*****************************************************************************
* *** GetFusionTesterType
*
*  DESCRIPTION:
*      Read Fusion tester type and return a FusionTesterTypes value
*****************************************************************************/

FusionTesterTypes GetFusionTesterType()
{
   char testertypestr[50];
   memset(testertypestr,0x00,sizeof(testertypestr)-1);
   strncpy(testertypestr, EVXA::getTesterType(TesterName),sizeof(testertypestr)-1);
   if (strcmp(testertypestr, "DNT")   == 0) { return FUSION_DNT; }
   if (strcmp(testertypestr, "VX500") == 0) { return FUSION_VX500; }
   if (strcmp(testertypestr, "VX4")   == 0) { return FUSION_VX4; }
   if (strcmp(testertypestr, "VX6")   == 0) { return FUSION_VX6; }
   if (strcmp(testertypestr, "FX1")   == 0) { return FUSION_FX1; }
   cerr << "WARNING: getTesterType returned UNKNOWN Tester Type " << testertypestr << "\n";
   LogError("UNKNOWN TesterType %s from getTesterType in GetFusionTesterType", testertypestr);
   return FUSION_UNKNOWN;
}

/*****************************************************************************
* *** CheckPatternLoad
*
*  DESCRIPTION:
*      Checks to see is patterns should be reloaded, or try to use what 
*      is in pattern memory. Return value of TRUE means to skip pattern load.
*****************************************************************************/

boolean CheckPatternLoad()
{
   return (EnvironmentCompare("RELOAD_PATTERNS", "0") || ((TILotType==ProductionLot) && CompareToPreviousProgram()));
}

/*****************************************************************************
* *** SkipMiniDiags
*
*  DESCRIPTION:
*      Checks to see if MiniDiags should be skipped. May only be skipped if
*      TILotType is EngineeringLot
*****************************************************************************/

boolean SkipMiniDiags()
{
   return (EnvironmentCompare("SKIP_MINIDIAGS", "1") && (TILotType == EngineeringLot));
}

/*****************************************************************************
* *** CheckForCalAtLotChange
*
*  DESCRIPTION:
*      Checks to see if we need to run loadboard cal at lot change
*****************************************************************************/

boolean CheckForCalAtLotChange()
{
   return (EnvironmentCompare("CAL_AT_LOTCHANGE", "1") && TesterObjects.TIStandardInitializationComplete);
}

/*****************************************************************************
* *** TIReadBoardID
*
*  DESCRIPTION:
*      Reads LoadBoardID from Test program Globals spec file
*
*****************************************************************************/

void TIReadBoardID(char* lbid)
{
  TesterObjects.Program->clearStatus();
  strcpy(lbid, GetEnvisionParam("TILoadBoardID.Meas"));
}

/*****************************************************************************
* *** TIValidateLoadBoardID
*
*  DESCRIPTION:
*      Verifies the LoadBoardID is legal
*
*****************************************************************************/

boolean TIValidateLoadBoardID(const char* lbid)
{
  static boolean lbidFAILmessagesent = FALSE;
  boolean lbidOK= TRUE;
  
  if (!OnHardware()) { return TRUE; }           // Skip in simulation

  if (!((lbid[0] >= 'A' && lbid[0]<= 'Z') ||
       (lbid[0]>='a' && lbid[0]<='z') || (lbid[0]>='1' && lbid[0]<='9')))
  {
    cerr << "Bad LoadBoardID character in position 0.  Please correct the LoadBoardID programming. LBID = " << lbid << "\n";
    cerr << "LoadBoardID must start with a non-ZERO alphanumeric character.\n";
    lbidOK = FALSE;
  }
  for (int ii=1; ii < (int) strlen(lbid); ii++)
  {
    if (!((lbid[ii]=='-') || lbid[ii]=='_' || (lbid[ii] >= 'A' && lbid[ii]<= 'Z') ||
         (lbid[ii]>='a' && lbid[ii]<='z') || (lbid[ii]>='0' && lbid[ii]<='9')))
    {
      cerr << "Bad LoadBoardID character in position " << ii << " Please correct the LoadBoardID programming. LBID = " << lbid << "\n";
      cerr << "Legal characters are alphanumeric, underscore and dash.\n";
      lbidOK = FALSE;
    }
  }
  if (!lbidOK)
  {
    cerr << "LoadBoardID " << lbid << " has illegal characters.\n";
    cerr << "Correct LoadBoardID programming now.\n";
    if (!lbidFAILmessagesent) 
    {
      LogError("BAD LBID Program %s User %s LBID %s", deviceprogram, TIOperatorName.ptr(), lbid);
      lbidFAILmessagesent = TRUE;
    }
  }
  return lbidOK;
}


/****************************************************************************1*
* *** GetSoftBinName
*
*  DESCRIPTION:
*      Looks the name of a SoftBin given the SoftBin Number
*
*****************************************************************************/

void GetSoftBinName(int swbin, char* softbinname)
{
    const int TYPSTRLEN = 256;
    cpystr(softbinname, (swbin ? EV_NS(TesterObjects.Program->GetBinName(swbin)) : "SBIN0"), TYPSTRLEN);
    if (!EVXA_ChkError("GetBinName . Trying again")) {
      cpystr(softbinname, EV_NS(TesterObjects.Program->GetBinName(swbin)), TYPSTRLEN);
      if (!EVXA_ChkError("GetBinName FAILED second try.")) 
        sprintf(softbinname, "%d", swbin);
    }
 /* This works around the apparent LTX "hard code" of extra information into some SoftBins */
    char tempstr[TYPSTRLEN];
    memset(tempstr,0x00,sizeof(tempstr)-1);
    if (strchr(softbinname, ';')) {
      if (swbin == 1) {
        char *ptr = strtok(softbinname, ";");
        if (ptr) 
          strcpy(softbinname, ptr);
      }
      if ((swbin == 10) || (swbin == 20)) {
        char *ptr = strchr(softbinname, ';');
        if (ptr) 
        {
          strncpy(tempstr, ptr+2,sizeof(tempstr)-1);
          strcpy(softbinname, tempstr);
        }
      }
    }
 /* Finally, to be sure we never return a NULL string, if it is NULL, use the int value */
    if (strlen(softbinname) == 0) {
      sprintf(softbinname, "%d", swbin);
    }
}



/****************************************************************************1*
* *** GetBinStruct
*
*  DESCRIPTION:
*      Gets the enVision point to the Bin information structure
*
*****************************************************************************/

ProgramControlBinInfoStruct *GetBinStruct(int &numofbins)
{
   TesterObjects.Program->clearStatus();
   numofbins = TesterObjects.Program->GetMaxBinObjects();
   EVXA_ChkError("GetMaxBinObjects GetBinStruct");
   struct ProgramControlBinInfoStruct *binPtr = NULL;
   ms_sleep(10);
   TesterObjects.Program->clearStatus();
   if (EVXA_ChkError(TesterObjects.Program->GetBinInfo(binPtr), "GetBinInfo"))
     {
       return binPtr;
     }
   else 
     {
       return NULL;
     }
}

/*****************************************************************************
* *** CompareBinTypes
*
*  DESCRIPTION:
*      Does a compare of two d_bin_type values, with checking to avoid
*      problems, and log them if they occur
*
*****************************************************************************/

boolean CompareBinTypes(const char* binname1, const char* bin1, const char* binname2, const char* bin2)
{
  boolean result = TRUE;
  if (bin1 == NULL)
  {
    LogError("Bin %s had NULL Result pointer", binname1);
    result = FALSE;
  }
  if (bin2 == NULL) 
  {
    LogError("Bin %s had NULL Result pointer", binname2);
    result = FALSE;
  }
  if (result)
  {
    if (strncmp(bin1, bin2, 4) == 0) { result = TRUE; }
    else                             { result = FALSE; }
  }
  return result;
}

/*****************************************************************************
* *** CheckValidBinData
*
*  DESCRIPTION:
*      Verifies that the Bin record makes sense, and does not conflict with 
*      other bins. If you pass a 0 as second argument (bincount), it does not
*      do the bin-to-bin consistency checks. Returns 1 if everything is OK.
*      Return Values:    1   OK
*                        2   0 or Negative BIN
*                        3   Multiple BinNames with the same SoftBin number
*                        4   Mixed PASS/FAIL results mapped to the same HardBin number
*                        5   EnVision maximum unit counts to this Bin too restrictive
*                        6   No Bin Class (Pass/Fail) assigned
*                        7   RESET Bin. User should not assign a RESET Bin.
*                        8   HardBin too large for handler type in use
*
*****************************************************************************/

int CheckValidBinData(ProgramControlBinInfoStruct *binPtr, int bincount, int binnum)
{
  if (binPtr->d_hwbin[binnum] > CurrHandler->GetMaxLegalHardBin())
  {
    return 8;
  }
  else if (binPtr->d_hwbin[binnum] >=0)
  {
    if ((binPtr->d_bin_count[binnum] < 100000) && (binPtr->d_bin_count[binnum] >= 0))
    {
      if (binPtr->d_bin_type[binnum] == NULL)
      {
        return 6;
      }
      if (strcmp(binPtr->d_bin_name[binnum], "evResetBin")  == 0)
      {
        return 7;
      }
      for (int binloop=0; binloop < bincount; binloop++)
      {
         if (binloop != binnum)                                                              // Check all OTHER bins
         {
           if (binPtr->d_swbin[binloop] == (binPtr->d_swbin[binnum]))    
           { 
             if (!( ((strcmp(binPtr->d_bin_name[binloop], "Alarm") == 0) && (binPtr->d_swbin[binloop] == 20)) ||
                    ((strcmp(binPtr->d_bin_name[binloop], "Fail")  == 0) && (binPtr->d_swbin[binloop] == 10)) ||
                    ((strcmp(binPtr->d_bin_name[binloop], "Halt")  == 0) && (binPtr->d_swbin[binloop] == 0)) ||
                    ((strcmp(binPtr->d_bin_name[binloop], "Pass")  == 0) && (binPtr->d_swbin[binloop] == 1)) ||
                    binPtr->d_swbin[binloop] == 0 ))
             {
               return 3;                                                                        // Multiple bin names, same SWBin
             }
           }
           if (binPtr->d_hwbin[binloop] == (binPtr->d_hwbin[binnum]))
           {
             if (!CompareBinTypes(binPtr->d_bin_name[binloop], binPtr->d_bin_type[binloop], 
                                  binPtr->d_bin_name[binnum],  binPtr->d_bin_type[binnum]))
             {
               return 4;                                                                    // Different PASS/FAIL for same HWBin
             }
           }
         }
      }
    }
    else
      return 5;
  }
  else
  {
      return 2;
  }
  return 1;    // All checks OK
}

int CheckAllBinRecords()
{
   int array_size= 0;
   int binsok = 1;
   int ckresult = 0;
   struct ProgramControlBinInfoStruct *binPtr = GetBinStruct(array_size);
   if (binPtr != NULL) 
   {
     for (int binnum=0;binnum < array_size; binnum++)
     {
       if ((ckresult = CheckValidBinData(binPtr, array_size, binnum)) != 1)
         if (!( ((strcmp(binPtr->d_bin_name[binnum], "Alarm") == 0) && (binPtr->d_swbin[binnum] == 20)) ||
                ((strcmp(binPtr->d_bin_name[binnum], "Fail")  == 0) && (binPtr->d_swbin[binnum] == 10)) ||
                ((strcmp(binPtr->d_bin_name[binnum], "Halt")  == 0) && (binPtr->d_swbin[binnum] == 0)) ||
                ((strcmp(binPtr->d_bin_name[binnum], "Pass")  == 0) && (binPtr->d_swbin[binnum] == 1)) ))
         {
             switch (ckresult)
             {
               case 1 : break;  // Cannot ever happen since the if to get in here says this is not 1
               case 2 : LogError("Bad bin record hw bin %d, sw binnum %d, count %d, sw bin %s", 
                                                            binPtr->d_hwbin[binnum], binPtr->d_swbin[binnum],
                                                            binPtr->d_bin_count[binnum], binPtr->d_bin_name[binnum]);
                        cerr << "Found bad BIN record. " << binPtr->d_bin_name[binnum] 
                             << " has an invalid HardBin value of " << binPtr->d_hwbin[binnum] << "\n";
                        binsok = ckresult;
                        break;
               case 3 : LogError("Duplicate SW bin: hw binnum %d, sw binnum %d, count %d, sw bin %s", 
                                                            binPtr->d_hwbin[binnum], binPtr->d_swbin[binnum],
                                                            binPtr->d_bin_count[binnum], binPtr->d_bin_name[binnum]);
                        cerr << "Found duplicate SW bin. " << binPtr->d_bin_name[binnum] 
                             << " has a SW bin number duplicated in another bin record. Duplicated SW bin num is  " 
                             << binPtr->d_swbin[binnum] << "\n";
                        binsok = ckresult;
                        break;
               case 4 : LogError("Mixed PASS/FAIL for HW bin %d, sw binnum %d, result %s, sw bin %s", 
                                                            binPtr->d_hwbin[binnum], binPtr->d_swbin[binnum],
                                                            binPtr->d_bin_type[binnum], binPtr->d_bin_name[binnum]);
                        cerr << "Found same HW bin with both PASS/FAIL assigned. " << binPtr->d_bin_name[binnum] 
                             << " HW bin " << binPtr->d_hwbin[binnum]
                             << " and another bin have non-matching PASS/FAIL bintype set " << binPtr->d_bin_type[binnum] << "\n";
                        binsok = ckresult;
                        break;
               case 5 : LogError("Bad count %d in Bin %d", binPtr->d_bin_count[binnum], binPtr->d_swbin[binnum]);
                        cerr << "Found count of " << binPtr->d_bin_count[binnum] 
                             << " in SW bin " << binPtr->d_bin_name[binnum] << "\n";
                        binsok = ckresult;
                        break;
               case 6 : LogError("Uninitialized Result in Bin %d", binPtr->d_hwbin[binnum]);
                        cerr << "Found uninitialized Result value in SW bin " << binPtr->d_bin_name[binnum] << "\n";
                        binsok = ckresult;
                        break;
               case 7 : LogError("UserDefined evResetBin %d", binPtr->d_swbin[binnum]);
                        cerr << "Found a UserDefined evResetBin " << binPtr->d_bin_name[binnum] << "  "
                             << binPtr->d_hwbin[binnum] << " User should never define evResetBin \n";
                        binsok = ckresult;
                        break;
               case 8 : LogError("HardBin %d greater than MaxLegalHandlerBin %d", binPtr->d_hwbin[binnum], CurrHandler->GetMaxLegalHardBin());
                        cerr << "HardBin " << binPtr->d_hwbin[binnum] << " GREATER THAN MAX HANDLER BIN " 
                             << CurrHandler->GetMaxLegalHardBin() << "\n";
                        binsok = ckresult;
                        break;
               default : cerr << "Unrecognized return from CheckValidBinData " << binnum << "\n";
             }
         }
     }
   }
   return binsok;
}
    
/*****************************************************************************
* *** SummaryBinGetArray
*
*  DESCRIPTION:
*      Searches BinList for a matching HardBin, and returns type (PASS/FAIL)
*      of that BIN
*
*****************************************************************************/

void SummaryBinGetArray(SummaryBinType summbinarray[BINSIZE])
{
   int array_size= 0;
   for (int i=0;i<=MAXHARDBIN;i++)
     summbinarray[i] = FailBin;
   struct ProgramControlBinInfoStruct *binPtr = GetBinStruct(array_size);
   if (binPtr != NULL)
   {
     for (int j=0;j <=MAXHARDBIN; j++)
       for (int k=0;k < array_size; k++)
         if (j == binPtr->d_hwbin[k])
           if (CompareBinTypes(binPtr->d_bin_name[k], binPtr->d_bin_type[k], 
                                "CONSTANTBIN", "PASS"))
            summbinarray[j]=GoodBin;
           else
            summbinarray[j]=FailBin;
   }
}


/*****************************************************************************
* *** SummaryBinGet
*
*  DESCRIPTION:
*      Searches BinList for a matching HardBin, and returns type (PASS/FAIL)
*      of that BIN
*
*****************************************************************************/

SummaryBinType SummaryBinGet(int hardbin)
{
   int array_size= 0;
   SummaryBinType bintype;
   struct ProgramControlBinInfoStruct *binPtr = GetBinStruct(array_size);
   bintype=FailBin;                       // Default return condition
   if (binPtr != NULL) 
   {
     for (int i=0;i < array_size; i++) 
       if (hardbin == binPtr->d_hwbin[i])
         if (CompareBinTypes(binPtr->d_bin_name[i], binPtr->d_bin_type[i], 
                              "CONSTANTBIN", "PASS"))
         {
           bintype=GoodBin;
           break;
         }
   }
   return (bintype);                     
}

int GetTotalTested()
{
   int array_size= 0;
   struct ProgramControlBinInfoStruct *binPtr = GetBinStruct(array_size);
   int totalparts = 0;
   if (binPtr != NULL) 
     for (int i=0;i < array_size; i++)
       if (CheckValidBinData(binPtr, 0, i) == 1)
         totalparts += binPtr->d_bin_count[i];
   return totalparts;
}

int GetTotalGoodTested()
{
   int array_size= 0;
   struct ProgramControlBinInfoStruct *binPtr = GetBinStruct(array_size);
   SummaryBinType summbin[BINSIZE];
   SummaryBinGetArray(summbin);
   int totalparts = 0;
   if (binPtr != NULL) 
     for (int i=0;i < array_size; i++)
       if (CheckValidBinData(binPtr, 0, i) == 1)
         if (summbin[binPtr->d_hwbin[i]] == GoodBin)
         {
           totalparts += binPtr->d_bin_count[i];
         }
   return totalparts;
}

int GetTotalHardBin(int binnum)
{
   int array_size= 0;
   struct ProgramControlBinInfoStruct *binPtr = GetBinStruct(array_size);
   int binparts = 0;
   if (binPtr != NULL) 
     for (int i=0;i < array_size; i++)
       if (binPtr->d_hwbin[i] == binnum) 
       {
         if (CheckValidBinData(binPtr, 0, i) == 1)
           binparts += binPtr->d_bin_count[i];
       }
   return binparts;
}

/*                                                        */
/* Fills array indexed by HardBin and returns TotalTested */
/*                                                        */
int GetTotalHardBinArray(int *binarray)
{
   int array_size= 0;
   int totalparts = 0;

   for (int i=0; i<= MAXHANDLERBIN; i++)
     binarray[i] = 0;
   struct ProgramControlBinInfoStruct *binPtr = GetBinStruct(array_size);
   if (binPtr != NULL) 
     for (int i=0;i < array_size; i++)
       if (CheckValidBinData(binPtr, 0, i) == 1)
       {
         binarray[binPtr->d_hwbin[i]] += binPtr->d_bin_count[i];
         totalparts += binPtr->d_bin_count[i];
       }
  return totalparts;
}

/*****************************************************************************
* *** Tester BinName and Count ***
*
*  DESCRIPTION: This function prints out Total Bin count and Bin Name 
*****************************************************************************/
void BinNameBinCount()
{
   int array_size= 0;
   struct ProgramControlBinInfoStruct *binPtr = GetBinStruct(array_size);
   cout << "BinNAME    " << "BinCount   " << "HardBin   " << "BinType\n";
   if (binPtr != NULL)
    {
     for(int z = 0; z < array_size; z++)
         {
               cout << binPtr->d_bin_name[z] << "       ";
               cout << binPtr->d_bin_count[z] << "         ";
               cout << binPtr->d_hwbin[z]   << "       ";
               cout << binPtr->d_bin_type[z]   << "       ";
               cout << endl;
         }
    }
}

void UpdateLotSummary()
{
   int array_size= 0;
   struct ProgramControlBinInfoStruct *binPtr = GetBinStruct(array_size);
   if (binPtr != NULL) {
     for (int i=0;i < array_size; i++) {
       if (CheckValidBinData(binPtr, 0, i) == 1) {
         LotSummaryHardBins[binPtr->d_hwbin[i]] += binPtr->d_bin_count[i];
       }
     }
   }
}

void ClearLotSummary()
{  
   for (int ii=0; ii<BINSIZE; ii++) { LotSummaryHardBins[ii] = 0; }
}

void ClearLotSummaryBin(int hardbin)
{
   LotSummaryHardBins[hardbin] = 0;
}

boolean CheckIfProgramLoaded()
{
    boolean rtnval;
    TesterObjects.Program->clearStatus();
    rtnval = TesterObjects.Program->isProgramLoaded();
    EVXA_ChkError("isProgramLoaded CheckIfProgramLoaded");
    return rtnval;
}

void DeleteLBtdrFile()
{
  zstr calfile(MAX_PATH);
  calfile << FusionAppsPath << TesterName << "/calfiles/lengths_" << deviceprogram 
          << "_" << TesterObjects.Program->getActiveObject(EVX_ActiveAdapter);
  remove(calfile);
}

void PrintProgramData()
{
  fprintf(stdout, "%14s : %20s \n", deviceprogram, EnumStr(TITestAreaTypeStrList, TITestArea, 1, last_TITestArea));
  if ((DlogRow != -1) && (TILotType == ProductionLot))
  {
    fprintf(stdout, "\n\n\nWARNING : DATALOG IS TURNED ON\n\n\n");
  }
}

void ReadSiteConfigFile()
{
    SiteConfigValues.guardband=0;
    SiteConfigValues.soaktime=0;
    SiteConfigValues.popupmanagerenable=TRUE;
    SiteConfigValues.requiredlotinfotype=DEFAULTLC;
    SiteConfigValues.handlercommlog = 0;
    SiteConfigValues.requiremxs = TRUE;

    char LineBuffer[DFLT_BUF_SIZE];    
    const char* file_name = SiteConfigFile;
    char* valptr;
    char* tag;
    char handlertype[80] = "";
    char dimension[10] = "";
    int  value = 0;
    int  handlerdimension;
    int  currsoaktimedimension;
    int  currsoaktime;
    boolean soaktimedimfound=FALSE;

    char EmptyTag[] = "";

    const int MAX_PKG_SIZE = 256;          // Max package size in millimeters
    int  soaktimetable[MAX_PKG_SIZE];

    ifstream input(file_name);

    for (int ii = 0; ii < MAX_PKG_SIZE; ii++) { soaktimetable[ii] = STD_HANDLER_SOAK_TIME; }  // Init  soak time table
    while (input.getline(LineBuffer, DFLT_BUF_SIZE))
    {
        value = 0;
        if (LineBuffer[0] != 0)
        {
            char* data = LineBuffer;
            while (isspace(*data)) { data++; }                       // skip white
            if (*data == '#' || *data == '\0') { continue; }         // skip comment/blank lines
            tag = strtok(data, "=");
            if (tag != NULL)
             {
               valptr = strtok(NULL, "=");
               if (valptr) 
                { 
                 value = atoi(valptr);                        // Get the value
                }
               if (strstr(tag, "soaktime"))                   // It is a soak time 
                {
                 valptr = strtok(tag, ".");
                 if (valptr) { strncpy(handlertype, valptr,sizeof(handlertype)-1); }
                 valptr = strtok(NULL, ".");
                 if (!strstr(valptr, "soaktime"))              // If a value, won't find soaktime yet
                  {
                   if (valptr) { strncpy(dimension, valptr,sizeof(dimension)-1); } // Copy out the dimension value
                   valptr = strtok(NULL, ".");                // Then move valptr to the "soaktime" part
                  }
                 tag = valptr ? valptr : EmptyTag;            // Save tag; avoid setting tag to NULL pointer
                 if (strcasecmp(EnumStr(TIHandlerTypeStrList, TIHandler, SymTek7936, last_TIHandlerType), handlertype) == 0)
                  {
                   if (*dimension == '\0')
                    {
                     SiteConfigValues.soaktime = value;
                    }
                   else
                    {
                     soaktimedimfound = TRUE;
                     currsoaktimedimension = atoi(dimension);
                     soaktimetable[currsoaktimedimension] = value;           // Store each new breakpoint in table
            }
                  }
                }
               
               else if (strcasecmp(tag, "TITempGuardBand") == 0) { SiteConfigValues.guardband = value; }
               else if (strcasecmp(tag, "PopUpManager") == 0) { SiteConfigValues.popupmanagerenable = value; }
               else if (strcasecmp(tag, "RequireLotControl") == 0)
                {
                 if (valptr != NULL)
                  {
                   if      (strcasecmp(valptr, "DEFAULT")==0) { SiteConfigValues.requiredlotinfotype = DEFAULTLC; }
                   else if (strcasecmp(valptr, "FABLC")==0)   { SiteConfigValues.requiredlotinfotype = FABLC; }
                   else if (strcasecmp(valptr, "ATLC")==0)    { SiteConfigValues.requiredlotinfotype = ATLC; }
                  }
                }
               else if (strcasecmp(tag, "HandlerCommLog") == 0) { SiteConfigValues.handlercommlog = value; }
               else if (strcasecmp(tag, "RequireMaxSites") == 0) { SiteConfigValues.requiremxs = value; }
             }
        }
    }
    input.close();

    if (TesterObjects.TestProgramLoadComplete)           // This section only runs after program load complete
    {
      if (soaktimedimfound)
      {
        currsoaktime = soaktimetable[MAX_PKG_SIZE-1];      // Previously set default soak time
        for (int ii = MAX_PKG_SIZE-1; ii >= 0; ii--)       // Fill in table with ordered soak time values from breakpoints
        {
          if (soaktimetable[ii] < currsoaktime)           // When package size soak time change found, update the "filler" with new value
          {
            currsoaktime = soaktimetable[ii];
          }
          soaktimetable[ii] = currsoaktime;                // Stuff current value into the table
        }

        handlerdimension = CurrHandler->HandlerGetPackageDimension(TIDIMX, TIDIMY);   // Now just look up the right soak time based on pkg size
        SiteConfigValues.soaktime = soaktimetable[handlerdimension];
      }
    }
    

// Now finalize all values

    if (!IsSetInLotInfo("TIHandlerSoakTime"))
    {
      if (SiteConfigValues.soaktime != 0) { HandlerSoakTime = SiteConfigValues.soaktime; }
    }
    if (!IsSetInLotInfo("TITempGuardband"))
    {
      if (SiteConfigValues.guardband != 0) 
      { 
        if (SiteConfigValues.guardband > MAXHANDLERTEMPGUARD)
        {
          cerr << "Attempt to set illegal Handler Guardband of " << SiteConfigValues.guardband << " greater than max of "
               << MAXHANDLERTEMPGUARD << " in Site Config file. Using " << MAXHANDLERTEMPGUARD << ".\n";
          HandlerGuardBand = MAXHANDLERTEMPGUARD; 
        }
        else
        {
          HandlerGuardBand = SiteConfigValues.guardband; 
        }
      }  
    }
}

void ReadSiteConfigListFile()
{
}

long StartDataViewer()
{
#if !defined (UNISON)
    char cmdstr[256];
    sprintf(DataViewerName, "DataViewerStdProgram:%d_Head_%d:%s", getpid(), headnumber, TesterName);
    sprintf(cmdstr, "%s -name %s -head %d -tester %s -uniconic &", 
                    DataViewerPath, DataViewerName, headnumber, TesterName);
    system(cmdstr);

    long dvpid = 0;
    while (dvpid == 0) {
      TesterObjects.cxnPtr->clearStatus();
      dvpid = TesterObjects.cxnPtr->getClientPid(DataViewerName, EV_IO_TYPE_DATAVIEWER);
      EVXA_ChkError("getClientPid");
      ms_sleep(100);
    }
#else // UNISON
    //  sprintf(cmdstr, "%s -name %s -head %d -tester %s -uniconic &", 
    //                DataViewerPath, DataViewerName, headnumber, TesterName);
    int argc = 0;
    long dvpid = 0;
    char *argv[10] = {0,0,0,0,0,0,0,0,0,0};    
    argv[argc] = new char[256];
    strcpy(argv[argc], "dataviewer");
    argc++;
    argv[argc] = new char[256];
    strcpy(argv[argc], "-name");
    argc++;
    sprintf(DataViewerName, "DataViewerStdProgram:%d_Head_%d:%s", getpid(), headnumber, TesterName);
    argv[argc] = new char[BUFSIZ];
    sprintf(argv[argc], DataViewerName);
    argc++;
    argv[argc] = new char[256];
    strcpy(argv[argc], "-head");
    argc++;
    argv[argc] = new char[256];
    sprintf(argv[argc], "%d", headnumber);
    argc++;
    argv[argc] = new char[256];
    strcpy(argv[argc], "-tester");
    argc++;
    argv[argc] = new char[256];
    strcpy(argv[argc], TesterName);
    argc++;
    argv[argc] = new char[256];
    strcpy(argv[argc], "-uniconic");
    argc++;  
	
    pid_t l_pid = 0;
    EVXA::startTool(argv, &l_pid);
    dvpid = (long)l_pid;

    for (int ii=0; ii<argc; ii++)
	delete []argv[ii];
#endif // !UNISON
    return dvpid; 

}

void StopExtraDataViewers()
{
  char killstr[256];
  strcpy(killstr, "/u/TI_apps/enVision/stdprogram/killalldataviewers ");
  strcat(killstr, DataViewerName);
  char* eostr= strstr(killstr, "_Head");    // Find the character immediately after the PID
  eostr[0] = '\0';                          // and truncate and end of PID
  system(killstr);
}

void StopDataViewer()
{
  if (DataViewerPID != 0)
  {
    EVXA::killTool(DataViewerPID);
    ms_sleep(500);
  }
}

void StartOptool()
{
#if !defined (UNISON)
    char cmdstr[256];
    if (OnHardware())
    {
        if ((TILotType == ProductionLot) || (TILotType == QALot))
        {
          sprintf(cmdstr, "/opt/ltx/ltx_os/com/optool -nodataviewer -uic /u/TI_apps/enVision/stdprogram/TIoptool.uic &");
        }
        else
        {
          sprintf(cmdstr, "/opt/ltx/ltx_os/com/optool -nodataviewer &");
        }
    }
    else
        sprintf(cmdstr, "/opt/ltx/ltx_os/com/optool -nodataviewer -sim %s &", EV_NS(TesterName));
    system(cmdstr);
#else // UNISON
    int argc = 0;
    char *argv[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };	
    if (OnHardware())
    {
        if ((TILotType == ProductionLot) || (TILotType == QALot))
        {
	    // sprintf(cmdstr, "/opt/ltx/ltx_os/com/optool -nodataviewer -uic /u/TI_apps/enVision/stdprogram/TIoptool.uic &");
	    argv[argc] = new char[256];
	    strcpy(argv[argc],  "optool");
	    argc++;
	    argv[argc] = new char[256];
	    strcpy(argv[argc], "-nodataviewer");
	    argc++;
	    argv[argc] = new char[256];
	    strcpy(argv[argc], "-uic");
	    argc++;
	    argv[argc] = new char[256];
	    strcpy(argv[argc], "/u/TI_apps/enVision/stdprogram/TIoptool.uic");
	    argc++;
	}
        else
        {
	    //sprintf(cmdstr, "/opt/ltx/ltx_os/com/optool -nodataviewer &");
  	    argv[argc] = new char[256];
	    strcpy(argv[argc],  "optool");
	    argc++;
	    argv[argc] = new char[256];
	    strcpy(argv[argc], "-nodataviewer");
	    argc++;
	}
    }	
    else
    {
        //sprintf(cmdstr, "/opt/ltx/ltx_os/com/optool -nodataviewer -sim %s &", EV_NS(TesterName));
	argv[argc] = new char[256];
	strcpy(argv[argc],  "optool");
	argc++;
	argv[argc] = new char[256];
	strcpy(argv[argc], "-nodataviewer");
	argc++;
	argv[argc] = new char[256];
	strcpy(argv[argc], "-sim");
	argc++;
	argv[argc] = new char[256];
	strcpy(argv[argc], EV_NS(TesterName));
	argc++;
    }	
    EVXA::startTool(argv);

    for (int ii=0; ii<argc; ii++)
	delete []argv[ii];
#endif // !UNISON
}

void KillRogueProcesses()
{
  boolean  continueload = TRUE;
  if (system("/u/TI_apps/enVision/stdprogram/killalloptools") == 2)
  {
    LogError("Detected unkillable rogue optool process");
    continueload = AskYNTimed("At least one rogue optool process could not be killed. Continue?");
  }
  if (system("/u/TI_apps/enVision/stdprogram/killalldataviewers") != 0)
  {
    LogError("Detected unkillable rogue dataviewer process");
    continueload = AskYNTimed("At least one rogue dataviewer process could not be killed. Continue?");
  }
  if(!continueload) 
  {
    TesterObjects.TestProgramLoadInitiated = FALSE;
    TesterObjects.TestProgramLoadComplete = FALSE;
    DeleteAndExit(SUCCESS_EXIT, "Program End Other Tools");
  }
    
}


/*****************************************************************************
* *** TestProgramValidation
*
*  DESCRIPTION: Return false if any of the Test Program Validate routines
                fails
*****************************************************************************/
boolean TestProgramValidation()
{
  int s1; 
  boolean status=TRUE;
  s1=TesterObjects.Program->ProgramValidate(EVC_TIMING_VALIDATE, EVC_HEADER_ON, EVC_CONTINUE_ON_ERROR);
cout << "Timing Validate result = " << s1 << "\n";
  s1=TesterObjects.Program->ProgramValidate(EVC_LEVELS_VALIDATE, EVC_HEADER_ON, EVC_CONTINUE_ON_ERROR);
cout << "Levels Validate result = " << s1 << "\n";
  s1=TesterObjects.Program->ProgramValidate(EVC_EXPRESSION_VALIDATE, EVC_HEADER_ON, EVC_CONTINUE_ON_ERROR);
cout << "Expression Validate result = " << s1 << "\n";
  s1=TesterObjects.Program->ProgramValidate(EVC_PINTYPE_VALIDATE, EVC_HEADER_ON, EVC_CONTINUE_ON_ERROR);
cout << "PinType Validate result = " << s1 << "\n";
  s1=TesterObjects.Program->ProgramValidate(EVC_LEVELS_DUPLICATE, EVC_HEADER_ON, EVC_CONTINUE_ON_ERROR);
cout << "Levels Duplicate result = " << s1 << "\n";
  s1=TesterObjects.Program->ProgramValidate(EVC_WAVEFORM_DUPLICATE, EVC_HEADER_ON, EVC_CONTINUE_ON_ERROR);
cout << "Waveform Duplicate result = " << s1 << "\n";
  s1=TesterObjects.Program->ProgramValidate(EVC_PINMODES_DUPLICATE, EVC_HEADER_ON, EVC_CONTINUE_ON_ERROR);
cout << "PinModes Duplicate result = " << s1 << "\n";


  return status;
}



/*****************************************************************************
* *** CheckForInteractiveProgramChanges
*
*  DESCRIPTION: Return false if an interactive program changae has been made, 
                true if the program is unchanged
*****************************************************************************/
boolean CheckForInteractiveProgramChanges()
{
  if (TesterObjects.Program->isEnvisionProgramChanged() || TesterObjects.Program->isCadenceProgramChanged())
    return FALSE;
  else
    return TRUE;
}


/*****************************************************************************
* *** CheckSum routines
*
*  DESCRIPTION: The following routines are used to perform the checksum 
*               verification that the test program on disk has not changed
*               since the original release
*****************************************************************************/

/*****************************************************************************
* *** ReadCheckSumFile
*
*  DESCRIPTION: Reads the value of a one-line checksum file and returns
                the checksum
*****************************************************************************/
boolean ReadCheckSumFile(const char* filename, int& cksum)
{
  FILE *fp;
  int size;
  char instr[MAXSTRING];

  fp = fopen(filename, "r");
  if (fp)
  {
    int end_of_file = fscanf(fp, "%d%d%s", &cksum, &size, instr);
    fclose(fp);
    if (end_of_file != EOF)
    {
      return TRUE;
    }
    else
    {
      LogError("Bad checksumfile %s", filename);
      return FALSE;
    }
  }
  LogError("Failed to open checksum file %s", filename);
  return FALSE;
}

/*****************************************************************************
* *** MakeCheckSumFile
*
*  DESCRIPTION: Makes a one-line checksum file from filename
*****************************************************************************/
int MakeCheckSumFile(const char* infile, const char* outfile)
{
  char command[256];
  int rtnval;
  sprintf(command, "/bin/csh -c '%s %s > %s'", SUMROUTINE, infile, outfile);
  rtnval = system(command);
  return rtnval;
}

/*****************************************************************************
* *** BuildCheckSumFile
*
*  DESCRIPTION: Builds a current checksum file for the test program and 
                returns the name of the file
*****************************************************************************/
boolean BuildCheckSumFile(char * filename, int& cksum)
{
  char hostname[80];
  char command[256];
  char cksumfile[256];
  gethostname(hostname, 80);
  sprintf(filename, "/tmp/CurrentCheckSumFile_%s_%d", hostname, getpid());
  sprintf(command, "/bin/csh -c '/u/TI_apps/enVision/stdprogram/BuildSumFile > %s'", filename);
  int makesums = system(command);
  sprintf(command, "/bin/csh -c 'chmod 666 %s'", filename);
  int chfile   = system(command);
  sprintf(cksumfile, "/tmp/cksumfile_%s_%d", hostname, getpid());
  int makecksum = MakeCheckSumFile(filename, cksumfile);
  if ((chfile ==0 ) && (makesums == 0) && (makecksum == 0)) 
  { 
    if (ReadCheckSumFile(cksumfile, cksum))
    {
      remove(cksumfile);
      return TRUE; 
    }
    else
    {
      LogError("ReadCheckSumFile failed");
      remove(cksumfile);
      return FALSE;
    }
  }
  else 
  { 
    LogError("BuildCheckSumFile failed %s=%d; chmod=%d cksum=%d", SUMROUTINE, makesums, chfile, makecksum);
    remove(cksumfile);
    return FALSE; 
  }
}

/*****************************************************************************
* *** FindProgramInCheckSumList
*
*  DESCRIPTION: Searches through a list of checksums and encoded test program
                names to find a matching test program in the list if it exists
*****************************************************************************/
boolean FindProgramInCheckSumList(const char* pgmname, int& cksum, char* oldpgmdetailfile)
{
  FILE *fp;
  int size;
  int savedcksum;
  int foundmatch = FALSE;
  char instr[MAXSTRING];
  char *pgmnamestr;
  char pgmdecode[MAXSTRING];
  char *tmpptr;
  if (access(CheckSumListFile, R_OK) == 0)
  {
    fp=fopen(CheckSumListFile, "r");
    if (fp)
    {
      int end_of_file = fscanf(fp, "%d%d%s", &savedcksum, &size, instr);
      pgmnamestr=strrchr(instr, '/')+1;
      while (end_of_file != EOF)
      {
        memset(pgmdecode,0x00,sizeof(pgmdecode)-1);
        strncpy(pgmdecode, decode(pgmnamestr),sizeof(pgmdecode)-1);
        if (strcmp(pgmname, pgmdecode) == 0) 
        { 
          cksum = savedcksum;
          strcpy(oldpgmdetailfile, CheckSumsDirectory);
          strcat(oldpgmdetailfile, pgmdecode);
          for (int ii=strlen(CheckSumsDirectory)+1; ii < (int) strlen(oldpgmdetailfile); ii++)
          {
            if (oldpgmdetailfile[ii] == '/') { oldpgmdetailfile[ii] = '.'; }
          }
          tmpptr = strstr(oldpgmdetailfile, ".eva");
          if (tmpptr)
          {
            *tmpptr='\0';
          }
          foundmatch = TRUE;
          break; 
        }
        end_of_file = fscanf(fp, "%d%d%s", &savedcksum, &size, instr);
        pgmnamestr=strrchr(instr, '/')+1;
      }
    }
    else
    {
      LogError("fopen failed on %s", CheckSumListFile);
      return FALSE;
    }
  }
  else
  {
    LogError("No read permission on %s", CheckSumListFile);
    return FALSE;
  }
  fclose(fp);
  return foundmatch;
}

/*****************************************************************************
* *** CheckForSavedProgramChanges
*
*  DESCRIPTION: Return false if the program files do not match the 
                checksums saved in the safe file
*****************************************************************************/
boolean CheckForSavedProgramChanges()
{
  char pgmencode[MAXSTRING] = { "\0" };
  char pgmname[MAXSTRING] = { "\0" };
  char catpgmname[MAXSTRING] = { "\0" };
  char devicepgm[MAXSTRING] = { "\0" };
  char pgmdetailfile[MAXSTRING] = { "\0" };
  char pgmsumfile[MAXSTRING] = { "\0" };
  char newpgmdetailfile[MAXSTRING] = { "\0" };
  char finalpgmdetailfile[MAXSTRING] = { "\0" };
  char temppgmdetailfile[MAXSTRING] = { "\0" };
  char *tmpptr;
  char command[256];
  char hostname[80];
  boolean pgmdetailfileexists=FALSE;
  boolean pgmlistfileexists=FALSE;
  boolean pgmfoundinlist=FALSE;
  int savedchecksum;
  int saveddetailfilechecksum;
  int newsummarychecksum;
  int fp;

  //
  // First, check to see if the CheckSums directory is build and has the right access permissions
  //
  if (access(CheckSumsDirectory, R_OK || W_OK || X_OK) !=0)
  {
    LogError("Error accessing directory %s : errno= %d", CheckSumsDirectory, errno);
    return FALSE;
  }

  //
  // Second, check to see if the CheckSum summary list file exists, create it if it does not
  //
  if (access(CheckSumListFile, F_OK) != 0)
  { 
    mode_t saveumask = umask(0); 
    fp = open(CheckSumListFile, O_WRONLY | O_CREAT | O_SYNC | O_TRUNC,  0666);
    if (fp != -1)
    {
      pgmlistfileexists = TRUE; 
      close(fp);
    } 
    else 
    {
      pgmlistfileexists = FALSE;
    }
    umask(saveumask);
  }
  else
  {
    pgmlistfileexists = TRUE;
  }

  //
  // Third, look for the encoded program name in the summary list file, get the checksum and filename if there
  //
  strncpy(pgmname, GetOperatorVariableValue("TIProgramName"),sizeof(pgmname)-1);
  for (int ii=0; ii < (int) strlen(pgmname); ii++)
  {
    if (pgmname[ii] == '/') { catpgmname[ii] = '.'; }
    else                    { catpgmname[ii] = pgmname[ii]; }
  }
  tmpptr = strstr(catpgmname, ".eva");
  if (tmpptr)
  {
    *tmpptr = '\0';
  }
  strncpy(devicepgm, GetOperatorVariableValue("TIDeviceProgram"),sizeof(devicepgm)-1);
  strncpy(pgmencode, encode(pgmname),sizeof(pgmencode)-1);
  if (pgmlistfileexists)
  {
    if (FindProgramInCheckSumList(pgmname, savedchecksum, pgmdetailfile))
    {
      pgmfoundinlist = TRUE;
    }
    else
    {
      pgmfoundinlist = FALSE;
    }
  }
  else
  {
    LogError("Could not find or build file %s", CheckSumListFile);
    return FALSE;
  }

  //
  // Fourth, see if file in which the detailed checksums were saved exists and get checksum if there
  //
  if (access(pgmdetailfile, R_OK) == 0)
  {
    gethostname(hostname, 80);
    sprintf(pgmsumfile, "/tmp/pgmsumfile_%s_%d", hostname, getpid());
    MakeCheckSumFile(pgmdetailfile, pgmsumfile);
    if (ReadCheckSumFile(pgmsumfile, saveddetailfilechecksum))
    {
      pgmdetailfileexists = TRUE;
    }
    else
    {
      LogError("Could not make summary checksum from %s", pgmsumfile);
      remove(pgmsumfile);
      return FALSE;
    }
    remove(pgmsumfile);
  }
  else
  {
    pgmdetailfileexists = FALSE;
  }
   
  // Fifth, perform the tests

  sprintf(newpgmdetailfile, "%s/%s", CheckSumsDirectory, pgmencode);
  sprintf(finalpgmdetailfile, "%s/%s", CheckSumsDirectory, catpgmname+1);
  if (pgmdetailfileexists && pgmfoundinlist)
  {
    BuildCheckSumFile(temppgmdetailfile, newsummarychecksum);
    remove(temppgmdetailfile);
    if (saveddetailfilechecksum != savedchecksum)
    {
      LogError("Saved detailed file and Saved Summary check sums do not match");
      return FALSE;
    }
    if (saveddetailfilechecksum != newsummarychecksum)
    {
      LogError("Saved detailed file and new detail file check sums do not match");
      return FALSE;
    }
  }
  else if (!pgmdetailfileexists && !pgmfoundinlist)
  {
    if (TITestArea != ProgramCheckout)
    {
      BuildCheckSumFile(temppgmdetailfile, newsummarychecksum);

      sprintf(command, "/bin/csh -c 'mv %s %s'", temppgmdetailfile, newpgmdetailfile);
      system(command);
      sprintf(command, "/bin/csh -c 'cksum %s >> %s'", newpgmdetailfile, CheckSumListFile);
      system(command);
      sprintf(command, "/bin/csh -c 'mv %s %s'", newpgmdetailfile, finalpgmdetailfile);
      system(command);
      sprintf(command, "/bin/csh -c 'chmod 444 %s'", finalpgmdetailfile);
      system(command);
    }
  }
  else if (!pgmdetailfileexists && pgmfoundinlist)
  {
    LogError("Found summary entry, but no detailed checksum file %d %d.", pgmdetailfileexists, pgmfoundinlist);
    return FALSE;
  }
  else if (pgmdetailfileexists && !pgmfoundinlist)
  {
    LogError("Found detailed checksum file, but no summary entry %d %d.", pgmdetailfileexists, pgmfoundinlist);
    return FALSE;
  }
  return TRUE;
}


//------------------------------------------------------------------------------
// Runs an external command to check enVision processes.
// If snapshot is true a stack trace is obtained for each process an written to
// the tester log file
// If checkprocs is true the program will attempt multiple pstack operations
// until it obtains an expected stack trace (deepest function call as expected).
// This function returns the status code from the check program which is a bit
// field indicating the processes that have problems. The return code is 0 if
// everything is OK. See the check_envision.pl script help for more info.
#include <sys/wait.h>
int CheckEnVision(boolean loaded, boolean snapshot, boolean checkprocs)
{
    const char *check_envision_cmd = "/u/TI_apps/enVision/stdprogram/check_envision.pl";
    zstr cmd;
    if (loaded) {
      cmd << check_envision_cmd << " -quiet -loaded -tester " << TesterName;
    }
    else {
      cmd << check_envision_cmd << " -quiet -tester " << TesterName;
    }
    cmd << " -out lSbmr"; // logging options
    if (OnHardware()) { cmd << " -head " << headnumber << " -extra"; }
    if (snapshot)     { cmd << " -snap"; }
    if (checkprocs)   { cmd << " -idle"; }
    if (access(check_envision_cmd, R_OK | X_OK) == 0)
    {	int status = system(cmd);
        return status > 0 ? WEXITSTATUS(status) : CHECK_ENVISION_INVALID;
    }
    return CHECK_ENVISION_INVALID;
}


/*****************************************************************************
* *** SaveCurrentProgramInfo
*
*  DESCRIPTION: Saves critical parameters from lotinfo or other setup so 
                later comparison can be made. Critical parameters are those
                that would cause pattern reload to be required if they change.
*****************************************************************************/
void SaveCurrentProgramInfo()
{
    char outstr[256];
    if (TesterObjects.TestProgramLoadComplete && OnHardware())
    {
      TPTIFileName progdatafile(LastProgramInfoFile);
      sprintf(outstr, "FileTime=%d", (int) time(0));
      WriteTIFile(progdatafile, "w", outstr, NOROLLOVER);
      sprintf(outstr, "TIProgram=%s", GetOperatorVariableValue("TIProgramName"));
      WriteTIFile(progdatafile, "a", outstr, NOROLLOVER);
      sprintf(outstr, "TIDeviceType=%s", GetOperatorVariableValue("TIDeviceType"));
      WriteTIFile(progdatafile, "a", outstr, NOROLLOVER);
      sprintf(outstr, "TITestType=%s", GetOperatorVariableValue("TITestType"));
      WriteTIFile(progdatafile, "a", outstr, NOROLLOVER);
      sprintf(outstr, "TILot=%s", GetOperatorVariableValue("TILot"));
      WriteTIFile(progdatafile, "a", outstr, NOROLLOVER);
    }

}

/*****************************************************************************
* *** CompareToPreviousProgram
*
*  DESCRIPTION: Compares critical setup parameters to previously saved set
                and returns TRUE if the same. Used to determine if pattern 
                reload is necessary. 
*****************************************************************************/
boolean CompareToPreviousProgram()
{
    const time_t TEN_MIN = 600;    // 600s is 10 minutes
    char instr[256];
    char* tag;
    char* val;
    boolean returnval = TRUE;
    if (OnHardware())
    {
      TPTIFileName progdatafile(LastProgramInfoFile);
      if (access(progdatafile, R_OK) == 0)
      {  
        FILE *p1 = fopen(progdatafile, "r");
        if (p1 != NULL)
        {
          int end_of_file = fscanf(p1, "%s", instr);
          while (end_of_file != EOF) 
          {
            tag = strtok(instr, "=");
            if (tag != NULL) 
            {          
              val = strtok(NULL, "");
              if (val == NULL) { val = ""; }
            }
            else
            {
              val = "";
            }
            if (tag != NULL) 
             {          
              if (strcmp(tag, "FileTime") == 0)
               {
                if ((time(0) - atoi(val)) > TEN_MIN) { returnval = FALSE; }
               }
              if (strcmp(tag, "TIProgram") == 0)
               {
                if (strcmp(val, GetOperatorVariableValue("TIProgramName")) != 0) {returnval = FALSE; }
               }
              if (strcmp(tag, "TIDeviceType") == 0)
               {
                if (strcmp(val, GetOperatorVariableValue("TIDeviceType")) != 0) {returnval = FALSE; }
               }
              if (strcmp(tag, "TITestType") == 0)
               {
                if (strcmp(val, GetOperatorVariableValue("TITestType")) != 0) {returnval = FALSE; }
               }
              if (strcmp(tag, "TILot") == 0)
               {
                if (strcmp(val, GetOperatorVariableValue("TILot")) != 0) {returnval = FALSE; }
               }
             }
            end_of_file = fscanf(p1, "%s", instr);
          }
          fclose(p1);
          remove(progdatafile);
        }
        else
        {
           returnval = FALSE;
        }
      }
      else
      {
        returnval = FALSE;
      }
    }
    else
    {
      returnval = FALSE;
    }
  if (returnval)
  {
    cout << "SKIPPING PATTERN LOAD FOR DUPLICATE PROGRAM AND SETUP FROM PREVIOUS SETUP\n";
  }
  return returnval;
}

/*****************************************************************************
* *** RunLoadBoardCalibration
*
*  DESCRIPTION: Runs the Fusion loadboard calibration procedure. Assumes 
                there are no devices in socket, so the calling routine must
                assure this. 
*****************************************************************************/
void RunLoadBoardCalibration(const char* profilestr)
{
  TesterProfile(profilestr, AUTOCAL_BEGIN);
  DeleteLBtdrFile();
  EVXA_ChkError(TesterObjects.Program->recalibrateTester(), "recalibrateTester");
  WaitForChangeState(EVX_PROGRAM_CALIBRATING_DONE, 600000);
  TesterProfile(profilestr, AUTOCAL_END);
}

/*****************************************************************************
* *** ManageLogDataFiles
*
*  DESCRIPTION: Runs the routine for check date and save log data files 
                for all standard program log files.
*****************************************************************************/
void ManageLogDataFiles()
{
  char filename[MAX_PATH+1];
  BuildFileNameString(filename, TesterProfileErrorFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, HandlerProfileFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, SPCRuleFailFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, YieldRuleFailFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, HandlerCommFailFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, HandlerCommLogFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, TestTimeFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, IndexTimeFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, LotTestTimeFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, StackTraceFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, RuntimeErrorFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, TesterResourcesFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, TestWareErrorFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, MiniDiagsFailFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, DataLogToggleHistory);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, HandlerJamStatisticsFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, TWACErrorLogFile);
  CheckDateAndMove(filename);
  BuildFileNameString(filename, StackTraceFile);
  CheckDateAndMove(filename);

  CheckDateAndMove("/opt/ltx_nic/TI_apps/MiniDiagsFailFile1");
  CheckDateAndMove("/opt/ltx_nic/TI_apps/TesterResourceUsage.txt");

}
