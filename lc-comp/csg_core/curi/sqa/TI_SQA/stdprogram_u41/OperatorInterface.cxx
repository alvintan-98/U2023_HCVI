 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : OperatorInterface.cxx                
        VERSION NO.     : 1.301
        FILE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 11/20/12 14:32:10
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.OperatorInterface.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  OperatorInterface.cxx            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/13/00    First releae of OperatorInterface    ***/
/***        1.2     10/13/00    Fix release-related compile errors   ***/
/***        1.3     10/15/00    Separate standard and user enum files***/
/***        1.4     10/15/00    Store deviceprogram, TesterName, and ***/
/***                            headnumber in global variables       ***/
/***        1.5     10/15/00    Save string value of headnumberstr   ***/
/***  dvo   1.6     10/15/00    Remove lotinfo file after reading;   ***/
/***                            Change RunOperatorMenu to            ***/
/***                            RunOperatorSetup                     ***/
/***  dvo   1.7     10/15/00    Use BuildFileNameString to build the ***/
/***                            file for OperatorInputData           ***/
/***  dvo   1.8     10/15/00    Fix order of arguments in strcpy of  ***/
/***                            deviceprogram                        ***/
/***  dvo   1.9     10/19/00    Add unload code to at end of run;    ***/
/***                            delete SetEnvisionParam loop after   ***/
/***                            program load complete, it's handled  ***/
/***                            in LoadOperatorInputs                ***/
/***  dvo   1.10    11/03/00    Change load and unload functions to  ***/
/***                            use EVXA call, not CEX call; build   ***/
/***                            notify loop after load call to wait  ***/
/***                            for load completion; change program  ***/
/***                            name arg processing to find fully    ***/
/***                            qualified pathname every time; change***/
/***                            sleep to sleep(1) from sleep(2)      ***/
/***                            pending future switch to usleep      ***/
/***  dvo   1.11    12/17/00    Move BuildFileNameString to TIFileIO ***/
/***  dvo   1.12    12/19/00    Convert to WriteTIFile               ***/
/***  dvo   1.13    12/19/00    Add mode to WriteTIFile              ***/
/***  dvo   1.14    01/07/01    Add loop to wait for tester boot,    ***/
/***                            add command to start handler after   ***/
/***                            program loaded                       ***/
/***  dvo   1.15    01/15/01    Use us_sleep to get tighter loops    ***/
/***  dvo   1.16    01/15/01    Replace getExtIntfCommand with       ***/
/***                            HandlerSet                           ***/
/***  dvo   1.17    01/16/01    Change loadtime messasges to be less ***/
/***                            alarming                             ***/
/***  dvo   1.18    01/16/01    Save all TI variable values in global***/
/***                            variable names for TestWare/TestOEE  ***/
/***  dvo   1.19    01/16/01    Move ProgramLoadProfile to after     ***/
/***                            ReadArgs                             ***/
/***  dvo   1.20    01/17/01    Eliminate extra TesterProfile call   ***/
/***  dvo   1.21    01/17/01    Eliminate SetHandlerType and related ***/
/***                            and all the other goofy stuff dealing***/
/***                            with HandlerInfoFile, which was Mega ***/
/***                            specific                             ***/
/***  dvo   1.22    01/23/01    Change tr_main to main to eliminate  ***/
/***                            enVision internal dependencies       ***/
/***  dvo   1.23    01/28/01    Eliminate "previouslyset" atttempt   ***/
/***                            for ordinal menu selections, it did  ***/
/***                            not work, and was confusing          ***/
/***  dvo   1.24    03/16/01    Fixed bug parsing 1 digit positive   ***/
/***                            temperatures in TITestTemp           ***/
/***  dvo   1.25    05/21/01    Move lotinfo file to correct location***/
/***  dvo   1.26    05/22/01    Change TAB to SPACE in OperatorData  ***/
/***                            temporary file                       ***/
/***  dvo   1.27    05/30/01    Change TIHandlerType to TIHandler for***/
/***                            LotInfo lookup                       ***/
/***  dvo   1.28    06/01/01    Fix "double menu output" problem when***/
/***                            correcting input mistakes            ***/
/***  dvo   1.29    06/13/01    Add TICardType string variable       ***/
/***  dvo   1.30    08/12/01    Add EIM OEE check to server loop     ***/
/***  dvo   1.31    08/12/01    Load programloadtimestr              ***/
/***  dvo   1.32    08/19/01    Move TESTING_END OEE log to after    ***/
/***                            confirmation of data                 ***/
/***  dvo   1.33    08/19/01    Increase time between OEE polls, add ***/
/***                            handlerpolling to control handler    ***/
/***                            polling control code                 ***/
/***  dvo   1.34    08/19/01    Eliminate handlerpolling             ***/
/***  dvo   1.35    08/19/01    More debug on OEE polling            ***/
/***  dvo   1.36    08/24/01    Add TISMSDeviceName                  ***/
/***  dvo   1.37    09/06/01    Setup EnumeratedLists earlier in the ***/
/***                            flow to avoid resetting them for     ***/
/***                            NewLot; Return TRUE on successful    ***/
/***                            completion of RunOperatorSetup;      ***/
/***                            Add EnumIsSetInLotInfo to check for  ***/
/***                            Enum values valid; Convert TIHandler ***/
/***                            to TIHandlerType in ReadLotInfoFile  ***/
/***  dvo   1.38    09/08/01    Start TestWare if on hardware        ***/
/***  dvo   1.39    09/13/01    Add loadtime S message and SPC check ***/
/***  dvo   1.40    10/02/01    Add additional LotControl/TestWare   ***/
/***                            variables; Initialize variables; Many***/
/***                            corrections to LotInformation/Menu   ***/
/***                            code                                 ***/
/***  dvo   1.41    10/02/01    Get TITestTempValue correct; Debug   ***/
/***                            output of "Is this info correct"     ***/
/***                            checklist                            ***/
/***  dvo   1.42    10/11/01    Only do TestWareNewSegment after load***/
/***                            for final test                       ***/
/***  dvo   1.43    10/11/01    Allow all characters in SMSDeviceName***/
/***  dvo   1.44    10/11/01    Convert TILotType from lotinf file to***/
/***                            TILot for internal use               ***/
/***  dvo   1.45    10/11/01    Fix ReadLotInfo to notice if a tag is***/
/***                            already defined, overwrite it if so  ***/
/***  dvo   1.46    10/26/01    Check for TIHandlerType, rather than ***/
/***                            TIHandler in OperatorVariables list  ***/
/***  dvo   1.47    10/26/01    Do static casts for LotInfo entries  ***/
/***                            and hand entries; Add loop to get    ***/
/***                            retval for InfoFile entries          ***/
/***  dvo   1.48    10/31/01    Initialize TesterProfileDeviceName;  ***/
/***                            Change TICard to ordinal             ***/
/***  dvo   1.49    11/25/01    Disallow selection of UnknownLot     ***/
/***  dvo   1.50    01/02/02    Make CheckStateNotifications a       ***/
/***                            function; Check OEE events only if   ***/
/***                            program load complete; Add loop      ***/
/***                            to wait for end of test before break ***/
/***                            to menu from keyboard interrupt      ***/
/***  dvo   1.51    01/30/02    Correct code to truncate .eva from   ***/
/***                            programName and deviceprogram        ***/
/***  dvo   1.52    01/30/02    Put back the truncated .eva for      ***/
/***                            programName, which load the program  ***/
/***  dvo   1.53    02/06/02    Fix conversion of Enums.evo type vals***/
/***                            to global name values which were off ***/
/***                            by 1 because of Enums.evo lists      ***/
/***                            starting at 0, TITypes.hxx at 1      ***/
/***  dvo   1.54    02/11/02    Prevent crash on lotinfo tags with   ***/
/***                            no value                             ***/
/***  dvo   1.55    02/12/02    Handle special case of converting    ***/
/***                            COBRAHEAD card type in lotinfo to    ***/
/***                            COBRA                                ***/
/***  dvo   1.56    02/19/02    Fix COBRAHEAD/COBRA handling bug     ***/
/***  dvo   1.57    04/11/02    Add message to try restart_tester if ***/
/***                            connection unsuccessful              ***/
/***  dvo   1.58    04/28/02    Add TIOutlierLimit                   ***/
/***  dvo   1.59    05/20/02    Move EndLot to before unload         ***/
/***  dvo   1.60    05/20/02    Add support for SkipPatternLoad      ***/
/***  dvo   1.61    05/21/02    Move SkipPatternLoad to handleLoad   ***/
/***  dvo   1.62    05/22/02    Add "Start Testing" OEE event        ***/
/***  dvo   1.63    05/27/02    Set HandlerProtocol variable         ***/
/***  dvo   1.64    06/10/02    Check for loaded program before doing***/
/***                            unload.                              ***/
/***  dvo   1.65    06/13/02    Start dataviewer at program load     ***/
/***  dvo   1.66    06/16/02    Add ClearLotSummary at program load  ***/
/***  dvo   1.67    06/24/02    Change return 0 to SUCCESS_EXIT      ***/
/***  dvo   1.68    06/25/02    Kill auto-started DataViewer on exit ***/
/***  dvo   1.69    07/02/02    Support starting program from "other"***/
/***                            directory                            ***/
/***  dvo   1.70    07/27/02    Move StopDataViewer after unload     ***/
/***  dvo   1.71    07/27/02    Add output for Initializing TestWare ***/
/***                            at first S message send              ***/
/***  dvo   1.72    08/03/02    Change sequence of instructions after***/
/***                            load completes to get better OEE data***/
/***  wbb   1.73    11/28/02    remove digit requirement for oper    ***/
/***                            fix TWLotControl, operatorname, UTT  ***/
/***                            TWSMS370Lot                          ***/
/***  dvo   1.74    12/10/02    Fix TIFELot and TIWorkCenter         ***/
/***  dvo   1.75    01/30/03    Correct location of TESTING_BEGIN    ***/
/***                            OEE code                             ***/
/***  dvo   1.76    02/03/03    Remove extraneous LogError function  ***/
/***                            header. Move HandlerTimedOut call    ***/
/***                            from EIM timer check to here         ***/
/***  dvo   1.77    03/02/03    Save lotstarttime for SPC MidLot     ***/
/***  dvo   1.78    03/29/03    Prevent OperatorMenu during load     ***/
/***  dvo   1.79    04/01/03    Add HandlerSet("@TE") for accurate   ***/
/***                            OEE when interrupting testing        ***/
/***  dvo   1.80    04/22/03    Move StopDataViewer to before unload ***/
/***  dvo   1.81    05/08/03    Add CheckIfProgramLoaded, fix code   ***/
/***                            to correctly handle case when program***/
/***                            is already loaded                    ***/
/***  dvo   1.82    06/25/03    Add ChangeType to OperatorSetupDialog***/
/***  wbb   1.83    07/15/03    Fix ALL inputs at ProgramLoad        ***/
/***  dvo   1.84    08/02/03    Remove TESTING_BEGIN TesterProfile   ***/
/***                            message when program load complete,  ***/
/***                            send PL message to TIHandler EIM so  ***/
/***                            it can correctly log the first BEGIN ***/
/***  dvo   1.85    08/13/03    Fix ReadLotInfo crash for blank line;***/
/***                            Add check to see if lotinfo file got ***/
/***                            deleted                              ***/
/***  dvo   1.86    08/24/03    Modify and test lotinfo delete check ***/
/***  dvo   1.87    09/08/03    Correct code for ChangeLot operator  ***/
/***                            entries that did not search the whole***/
/***                            list of already set values. Add code ***/
/***                            to clear OperatorVariables for Load  ***/
/***                            and ChangeAll, but not for ChangeLot ***/
/***  dvo   1.88    09/09/03    Add periodic check for OEE heartbeat ***/
/***  dvo   1.89    09/11/03    Fix brackets in periodic heartbeat   ***/
/***                            check to get if-then-else right      ***/
/***  dvo   1.90    09/13/03    Add CheckEIMOEEHeartBeatTimer because***/
/***                            the CheckEIMOEETimer has to restart  ***/
/***                            every EndOfTest for long test times  ***/
/***  dvo   1.91    09/14/03    Add logstopstart to HandlerTimedOut  ***/
/***  dvo   1.92    09/15/03    Restart HeartBeat timer whenever the ***/
/***                            check for EIM events occurs          ***/
/***  dvo   1.93    09/26/03    Add TestInProgressTimer and log long ***/
/***                            test time incidents                  ***/
/***  dvo   1.94    09/27/03    Clean up LONG DUT TEST TIME warnings ***/
/***  dvo   1.95    09/28/03    Handle keyboard interrupts (^C)      ***/
/***  dvo   1.96    09/28/03    Check tester status to generate best ***/
/***                            testerprofile event at abort         ***/
/***  dvo   1.97    10/04/03    Put better comments into Aborts      ***/
/***  dvo   1.98    10/05/03    Shut down Dataviewer on CTL-C        ***/
/***  dvo   1.99    10/17/03    Set ProgramLoadComplete true in      ***/
/***                            reconnect                            ***/
/***  dvo   1.100   10/20/03    Add killalloptools before load       ***/
/***  dvo   1.101   11/17/03    Do deleteTesterObjects before exit   ***/
/***  dvo   1.102   12/04/03    Fix bugs related to handling a new   ***/
/***                            lot information file with wrong case ***/
/***  dvo   1.103   12/09/03    Add support for auto-new-lot when a  ***/
/***                            new LotInfo file is read; Move       ***/
/***                            StopDataViewer after unload; Add     ***/
/***                            unregisterNotification in ^C code;   ***/
/***                            Change order of TesterObject deletes ***/
/***                            to opposite of creation order        ***/
/***  dvo   1.104   12/13/03    Replace killalloptools with new      ***/
/***                            KillRogueProcesses                   ***/
/***  dvo   1.105   12/14/03    Change YokogawaHS2000 to HS2040      ***/
/***  dvo   1.106   12/22/03    Set TIStandardLoad when load complete***/
/***  dvo   1.107   12/22/03    Move KillRogueProcesses to Operator  ***/
/***                            Input section                        ***/
/***  dvo   1.108   12/30/03    Put HandTest into the protocol list  ***/
/***  dvo   1.109   12/31/03    Add PROGRAM_LOADING to arg list      ***/
/***                            of SPCRulesEnabling                  ***/
/***  dvo   1.110   01/06/04    Move Exit functions to global        ***/
/***  dvo   1.111   01/15/04    Add EV_NS                            ***/
/***  dvo   1.112   01/23/04    Set SimulationMode variable          ***/
/***  dvo   1.113   01/23/04    Add SimulationMode to BuildFileName  ***/
/***  dvo   1.114   01/24/04    Set SimulationMode before Load OEE   ***/
/***  dvo   1.115   02/14/04    Handle more Unix signals for OEE     ***/
/***                            logs, and modify OEE crash logs to   ***/
/***                            distinguish where in the process the ***/
/***                            crash or User Abort occurred         ***/
/***  msh   1.116   02/14/04    Fix memory leaks and several other   ***/
/***                            bugs in ReadLotInfoFile.             ***/
/***                            Moved ClearOperatorVariables to      ***/
/***                            UserInterfaceUtilities.              ***/
/***                            Delete global head which duplicated  ***/
/***                            global headnumber and caused a scope ***/
/***                            conflict with local namesakes.       ***/
/***                            Fixed potential SEGV in SIGhandler;  ***/
/***                            wasn't checking some pointers.       ***/
/***                            Delete unused variables:             ***/
/***                            turnoffcontactor, TesterControlRetest***/
/***                            initializationcomplete.              ***/
/***                            Delete unused constants: BOARD.      ***/
/***                            Use double elapsed_s() instead of    ***/
/***                            long elapsed()/1000.                 ***/
/***                            Rename DEBUG variable to DebugEnable ***/
/***                            to avoid clash with DEBUG macro.     ***/
/***                            Implemented set/clearSelectTimeout.  ***/
/***                            Added signal additional processing:  ***/
/***                            signal name, errno, source.          ***/
/***                            Modified HandleSpecialStringValues   ***/
/***                            to return a const string.            ***/
/***                            Improved ReadLotInfoFile to make it  ***/
/***                            simpler and to better handle deleting***/
/***                            the lotinfo file. Now can try to     ***/
/***                            change permissions and allows a clean***/
/***                            exit if it fails.                    ***/
/***                            Added delete lotinfo file on signal. ***/
/***                            Change TesterObjectsStruct::         ***/
/***                            createTesterObjects arg tester_name  ***/
/***                            to const.                            ***/
/***                            Replace redundant global testerName  ***/
/***                            with TesterName.                     ***/
/***                            Delete unused global answer.         ***/
/***                            Delete unused global handlerinfofile.***/
/***                            Delete unused global program.        ***/
/***                            Use new syntax for BuildFileName;    ***/
/***                            now using TPTIFileName encapsulating ***/
/***                            buffer, tester name, head, sim mode. ***/
/***                            Remove redundant EV_NSs (on static   ***/
/***                            buffers & well-behaved functions).   ***/
/***  dvo   1.117   02/14/04    Take out EV_NS on line 1105          ***/
/***  dvo   1.118   02/24/04    Remove all evxio setups to avoid     ***/
/***                            lockups during blocked reads when    ***/
/***                            enVision evxio overruns buffer       ***/
/***  dvo   1.119   02/25/04    Add indirection pointer to params in ***/
/***                            CheckStateNotifications              ***/
/***  dvo   1.120   02/26/04    Dump stack trace to screen on crash  ***/
/***  dvo   1.121   03/03/04    Fix "if msg" in SIGhandler, which did***/
/***                            not work right for zstr              ***/
/***  dvo   1.122   03/09/04    Keep track of when load is started,  ***/
/***                            any ^C before that is not logged as  ***/
/***                            crash                                ***/
/***  dvo   1.123   03/10/04    Use msg.strlen to see size of msg in ***/
/***                            SIGhandler                           ***/
/***  dvo   1.124   03/10/04    Use ValidEnumList to avoid asking for***/
/***                            TIProbeCard when not on a prober     ***/
/***  dvo   1.125   03/10/04    Change from isEnvisionLoaded to      ***/
/***                            isProgramLoaded. isEnvisionLoaded is ***/
/***                            not true until start of OnLoadFlow.  ***/
/***  dvo   1.126   03/14/04    Do the select loop right. Put a real ***/
/***                            timeout in the select loop, and dump ***/
/***                            the 10000 us_sleep in the loop that  ***/
/***                            calls main_serverLoop. Also correct  ***/
/***                            setSelectTimeout to allow for no     ***/
/***                            delay, non-blocking selects. Finally,***/
/***                            selectively set the behavior of the  ***/
/***                            select. It's more efficient to block ***/
/***                            during load, but during testing must ***/
/***                            not block, so it can collect messages***/
/***                            from the TIHandler EIM.              ***/
/***  dvo   1.127   03/14/04    Fix code that cleared all pending    ***/
/***                            StateNotifications before allowing   ***/
/***                            break to OperatorMenu. This will     ***/
/***                            eliminate the business of getting the***/
/***                            bin for a unit after restart, among  ***/
/***                            other issues.                        ***/
/*** dvo    1.128   03/14/04    Add OPERATOR_INPUT_END event for     ***/
/***                            User Abort Before Load condition     ***/
/*** dvo    1.129   03/14/04    More indentation alignment           ***/
/*** dvo    1.130   03/15/04    Preserve program load status when    ***/
/***                            retrying tester connections; Change  ***/
/***                            "delete lot info" exit to SUCCESS    ***/
/*** dvo    1.131   03/20/04    Add command to sync C/C++ output     ***/
/*** dvo    1.132   03/20/04    Add checks to check_envision         ***/
/*** dvo    1.133   03/20/04    Remove command to sync C/C++ output  ***/
/*** dvo    1.134   03/23/04    Remove global TILotInfoFilePath, it  ***/
/***                            can't work because TesterName is not ***/
/***                            initialized before execution         ***/
/*** dvo    1.135   03/30/04    Changes for R6 compiler              ***/
/*** dvo    1.136   04/04/04    Print banners for crash exits        ***/
/*** dvo    1.137   04/06/04    Put Stop/StartPoll in ProcessLotInfo;***/
/***                            Add support for non-standard TestArea***/
/***                            values by adding TITestAreaString and***/
/***                            logic to support                     ***/
/*** wbb    1.138   04/07/04    add Yokogawa/Edge handlers           ***/
/*** dvo    1.139   04/08/04    Prevent out-of-order OEE events for  ***/
/***                            abort before program load attempted  ***/
/*** dvo    1.140   04/08/04    Fix TestArea code for Operator entry ***/
/***                            broken in non-standard TestArea code ***/
/*** dvo    1.141   04/09/04    Move all LotControl related code into***/
/***                            LotControl.cxx                       ***/
/*** dvo    1.142   04/09/04    Send OPER_QUERIED info to TestWare   ***/
/*** dvo    1.143   04/09/04    Guard OPER_QUERIED by lotinfofound   ***/
/*** dvo    1.144   04/12/04    Checkout and release CheckEnVision   ***/
/***                            for loading and loaded programs      ***/
/*** dvo    1.145   04/13/04    Add StartOptool                      ***/
/*** dvo    1.146   04/25/04    Add killalloptools to exit sequence; ***/
/***                            Add support for LotControl 2.0 type  ***/
/***                            Rescreen files at program load       ***/
/*** dvo    1.147   04/30/04    Put select setup and check into new  ***/
/***                            check_select routine to allow other  ***/
/***                            procedures to call it                ***/
/*** wbb    1.148   05/02/04    Put back '_' for Yokogawa            ***/
/*** dvo    1.149   05/06/04    Add LOT_CLOSE messages               ***/
/*** dvo    1.150   05/09/04    LotControl 3.0:                      ***/
/***                              - Check for TIScreenType before    ***/
/***                                doing Rescreen work              ***/
/***                              - Use NewLotInfo to enable Rescreen***/
/***                                and OperQueried checks           ***/
/*** dvo    1.151   05/11/04    Use autogenerated element of the     ***/
/***                            OperatorVariable record to guard     ***/
/***                            OPER_QUERIED; Update SetEnvisionParam***/
/***                            for full variable names              ***/
/*** dvo    1.152   05/11/04    Remove screen debug output           ***/
/*** dvo    1.153   05/14/04    Do IntToAscii = new numtoa           ***/
/*** dvo    1.154   05/16/04    Change CheckForLotInfo code to handle***/
/***                            three values : No|Good|Bad lotinfo   ***/
/***                            file and exit for bad rev2.0 file at ***/
/***                            loadtime                             ***/
/*** dvo    1.155   05/21/04    All exits through DeleteAndExit      ***/
/*** dvo    1.156   05/21/04    Use FAILURE_EXIT for fails           ***/
/*** dvo    1.157   05/21/04    Additional cleanup on exit code      ***/
/*** dvo    1.158   06/16/04    Fix .Meas variable setting           ***/
/*** dvo    1.159   06/17/04    Set TISPCEnable up case-insensitive  ***/
/*** dvo    1.160   06/29/04    Execute OnLoadFlow again after the   ***/
/***                            program load completes to handle any ***/
/***                            MultiSite AdapterBoard changes. Bad  ***/
/***                            solution, need a better one from LTX ***/
/*** dvo    1.161   07/19/04    If load fails, immediately exit      ***/
/*** dvo    1.162   08/11/04    Add TestProgramLoad100Percent, to use***/
/***                            unload instead of abort after 100%   ***/
/***                            load point reached                   ***/
/*** dvo    1.163   08/11/04    Handle new REMOTE_EXIT exittype in   ***/
/***                            DeleteAndExit                        ***/
/*** dvo    1.164   08/12/04    Do DeleteAndExit if tester connection***/
/***                            is ever lost. No more attempts to    ***/
/***                            reconnect.                           ***/
/*** dvo    1.165   08/20/04    Initialize HandlerInitializationComp ***/
/*** dvo    1.166   08/22/04    Do SPCAbortLot in SIGhandler         ***/
/*** dvo    1.167   08/24/04    Add CheckAllBinRecords at load time  ***/
/*** dvo    1.168   08/24/04    Run StopExtraDataViewers after load  ***/
/*** dvo    1.169   08/31/04    Log reason for Lost Tester Connection***/
/*** dvo    1.170   08/31/04    Add check for isConnected and        ***/
/***                            isProgramLoaded before unloading on  ***/
/***                            non-OK StateNotification result      ***/
/*** dvo    1.171   09/03/04    Add EVXA_ChkError to all tester IO   ***/
/***                            where it wasn't already set up; Make ***/
/***                            operator prompts repeat after PopUp  ***/
/*** dvo    1.172   09/08/04    Correct if in crash comments         ***/
/*** dvo    1.173   09/13/04    Clear all EVXA errors before doing   ***/
/***                            StateNotification check; Stop using  ***/
/***                            isConnected in StateNotification     ***/
/***                            check error handling                 ***/
/*** dvo    1.174   09/17/04    Get TIHandlerSoakTime from lotinfo   ***/
/***                            file if it is found there            ***/
/*** dvo    1.175   09/17/04    Fix problem causing PatternLoads to  ***/
/***                            not get reported during load         ***/
/*** dvo    1.176   09/19/04    Check CurrentOEEEvent in SIGhandler, ***/
/***                            if it is DummyEvent00, then log LOAD ***/
/*** dvo    1.177   10/01/04    Differentiate between UserAbort and  ***/
/***                            other exit signal before program load***/
/*** dvo    1.178   10/02/04    Eliminate annoying first-time load   ***/
/***                            crash during idle time PopUpMenu     ***/
/*** dvo    1.179   10/03/04    Prompt and abort if OnLoadFlow is not***/
/***                            run by enVision                      ***/
/*** dvo    1.180   10/15/04    Better logging of program load fail  ***/
/*** dvo    1.181   10/15/04    Do not process new signals if waiting***/
/***                            for program unload to complete       ***/
/*** dvo    1.182   10/17/04    Fix missing TITestArea in menu lists ***/
/***                            that are retried to correct errors   ***/
/*** dvo    1.183   11/01/04    Do not prompt to verify inputs if    ***/
/***                            there were no operator queries       ***/
/*** dvo    1.184   12/03/04    Use WaitForProgramExecutionComplete  ***/
/***                            when waiting for DUT test to end     ***/
/*** dvo    1.185   12/07/04    Call Loadignorestates at start of run***/
/*** dvo    1.186   12/09/04    pstack all SIGSEGVs                  ***/
/*** wbb    1.187   12/16/04    Fix pstack all SIGSEGVs              ***/
/*** dvo    1.188   12/21/04    Increase EVXA timeout from 1s to 5s  ***/
/*** dvo    1.189   12/29/04    Add TIStandardInitializationComplete ***/
/***                            flag to prevent breaks to menu during***/
/***                            Load and Resolve time; Modify select ***/
/***                            processing to check for pending EVXA ***/
/***                            StateNotifications after executing   ***/
/***                            any EIM "STOP" (@SPxxx) function to  ***/
/***                            prevent EVXA communication during    ***/
/***                            testing.                             ***/
/*** dvo   1.190    01/18/05    Remove the ifdef #NEVER code from the***/
/***                            SIGHANDLER; SetCurrentTIScreenType   ***/
/***                            after lot setup                      ***/
/*** dvo   1.191    02/07/05    Change TIScreenType to FIRST_PASS for***/
/***                            manual NewLot inputs                 ***/
/*** dvo   1.192    03/22/05    Remove extra execution of OnLoadFlow ***/
/***                            at load time as R12 should have fixed***/
/***                            the underlying problem               ***/
/*** dvo   1.193    04/18/05    Add EVXA_ChkError for isProgramLoaded***/
/***                            in CheckStateNotifications           ***/
/*** dvo   1.194    06/28/05    Add OnLoad flow after MiniDiags      ***/
/*** dvo   1.195    07/08/05    Add ReadSiteConfigFile               ***/
/*** dvo   1.196    07/09/05    Add TITempGuardband lotinfo entry    ***/
/*** dvo   1.197    07/09/05    Make TIStandardOperatorSetupDialog   ***/
/***                            boolean so it can fail on LotControl ***/
/***                            2.0 bad lotinfo files                ***/
/*** dvo   1.198    07/29/05    Require SMSLot to be 7 to 14 chars   ***/
/*** dvo   1.199    07/31/05    Changes to support the new (Critical ***/
/***                            Jam / Door / ProductionMenu) based   ***/
/***                            TestSPC Jam rule implementation      ***/
/*** dvo   1.200    09/19/05    Add EvaluationHandler to handler list***/
/*** dvo   1.201    01/23/06    Use GetTWLotInfoVersion in setups    ***/
/*** dvo   1.202    01/27/06    Add support for TWPROGNAME when not  ***/
/***                            found in lotinfo                     ***/
/*** dvo   1.203    01/31/06    Reduce EIMOEETimeout to 500ms        ***/
/*** dvo   1.204    02/20/06    Move TILotTestActive set to function ***/
/***                            that sends "S" message               ***/
/*** dvo   1.205    03/04/06    Add loadtime message that it is OK to***/
/***                            start loading parts to handler       ***/
/*** dvo   1.206    03/22/06    Log PROGRAM_END after any crash log  ***/
/*** dvo   1.207    04/01/06    Increase EIMOEETimeout to 2500ms     ***/
/*** dvo   1.208    04/28/06    Add DoAutoRescreen, but comment out  ***/
/***                            for now                              ***/
/*** dvo   1.209    04/28/06    Uncomment DoAutoRescreen             ***/
/*** dvo   1.210    05/04/06    Guard "OK TO LOAD PARTS" message by  ***/
/***                            SPCHandler()                         ***/
/*** dvo   1.211    05/30/06    Update for Linux                     ***/
/*** dvo   1.212    06/06/06    Update to handle Linux change in     ***/
/***                            select function that caused Linux    ***/
/***                            test time hit                        ***/
/*** dvo   1.213    06/08/06    Another fix in the select code       ***/
/*** dvo   1.214    06/19/06    Remove unneeded include of iostream.h***/
/*** dvo   1.215    06/19/06    Reference InfoFileEntries as extern  ***/
/*** dvo   1.216    06/20/06    Correct TWPROGNAME engineering-mode  ***/
/***                            code so we don't lose the name when  ***/
/***                            doing lot changes                    ***/
/*** dvo   1.217    06/23/06    Do not print message OK TO LOAD PARTS***/
/***                            if handler is SiteMapVerification    ***/
/***                            capable, because SiteMapVerification ***/
/***                            needs empty handler to start         ***/
/*** dvo   1.218    07/03/06    Only run HandlerTimedOut in cases    ***/
/***                            where there were no EIM events to log***/
/***                            to avoid quick double "status?" msg  ***/
/*** dvo   1.219    09/01/06    Take TWPROGNAME from deviceprogram   ***/
/***                            for FT setups with no lotinfo        ***/
/*** dvo   1.220    09/19/06    Get NumLoadedSites after program load***/
/*** dvo   1.221    10/04/06    Save TISMSDeviceName after found     ***/
/*** dvo   1.222    10/05/06    Execute site_execute_after_load for  ***/
/***                            temporary fix to ac_stop/ac_start    ***/
/***                            problem in EBT                       ***/
/*** dvo   1.223    10/30/06    Remove site_execute_after_load       ***/
/*** dvo   1.224    01/12/07    Changes to support PopUpManager      ***/
/*** dvo   1.225    01/18/07    Move CheckPopUpManager to after      ***/
/***                            testware startup                     ***/
/*** dvo   1.226    01/18/07    Comment out all PopUpManager stuff   ***/
/*** dvo   1.227    01/24/07    Support HandlerGuardBand from Site   ***/
/***                            Config file with max of 5 Deg-C      ***/
/*** dvo   1.228    02/13/07    Create and use CurrentLoadBoardID    ***/
/***                            global to avoid need to read from    ***/
/***                            test program memory at arbitrary time***/
/*** dvo   1.229    02/23/07    Clean up signal handling setup code; ***/
/***                            Add IgnoreSignals function and use   ***/
/***                            when LoadFusion is already exiting   ***/
/*** dvo   1.230    03/02/07    Move PROGRAM_LOAD_COMP to after all  ***/
/***                            test cell initializations            ***/
/*** dvo   1.231    03/14/07    Turn on PopUpManager                 ***/
/*** dvo   1.232    03/23/07    Move LaunchPopUpManager after read   ***/
/***                            of Site_Config file                  ***/
/*** dvo   1.233    03/28/07    CheckIfProgramLoaded for Remote      ***/
/***                            Unload, if ProgramUnload was not     ***/
/***                            successful, then use FAILURE_EXIT    ***/
/*** dvo   1.234    04/14/07    Add more detail to TesterProfile     ***/
/***                            CRASH comments                       ***/
/*** dvo   1.235    04/19/07    Change $s to %s in sprintf calls;    ***/
/***                            Change KILLSIG to KILL to prevent    ***/
/***                            redundant string KILLSIGSIG          ***/
/*** dvo   1.236    04/21/07    Correct CRASH log logic in function  ***/
/***                            DeleteAndExit                        ***/
/*** dvo   1.237    04/27/07    Add HandlerSetIntocontactor when     ***/
/***                            ProgramLoad finished; Shorten error  ***/
/***                            message Program Load Failed          ***/
/*** dvo   1.238    05/01/07    Move LaunchPopUpManager to before the***/
/***                            PROGRAM_LOAD event                   ***/
/*** dvo   1.239    05/05/07    Update TesterProfile with EIM events ***/
/***                            at start of SIGhandler               ***/
/*** dvo   1.240    05/12/07    Default TIScreenType to FIRST_PASS;  ***/
/***                            OEE comment "End of Test Program"    ***/
/***                            shortened to "End of Test Pgm"       ***/
/*** dvo   1.241    05/12/07    Add checks for legal lotinfo file    ***/
/***                            based on Site_Config setting to allow***/
/***                            sites to require LotControl          ***/
/*** dvo   1.242    05/12/07    Change illegal lotinfo prompts to    ***/
/***                            AskTimed                             ***/
/*** dvo   1.243    05/13/07    Use CheckForTILotType at program load***/
/***                            to get right mode into testerprofile ***/
/*** dvo   1.244    05/13/07    Add loadtime infinite loop check on  ***/
/***                            ValidateLoadBoardID                  ***/
/*** dvo   1.245    05/26/07    Do not do GetOperatorVariableValue   ***/
/***                            unless it is confirmed set with IsSet***/
/*** dvo   1.246    05/31/07    Initialize value pointer before menu ***/
/***                            calls in all OperatorSetup prompts   ***/
/*** dvo   1.247    06/03/07    Add check if "ChangeAll" tries to    ***/
/***                            modify handler type                  ***/
/*** dvo   1.248    06/20/07    Require manual entry lot numbers to  ***/
/***                            be alphanumeric only                 ***/
/*** dvo   1.249    06/28/07    Allow LotNumber entries to be up to  ***/
/***                            25 characters                        ***/
/*** dvo   1.250    07/06/07    Eliminate "default" in manual prompts***/
/*** dvo   1.251    07/06/07    Move initial ProgramVerify early in  ***/
/***                            load process                         ***/
/*** dvo   1.252    07/07/07    Add support for saving and checking  ***/
/***                            program data to avoid pattern load on***/
/***                            repeat program loads                 ***/
/*** dvo   1.253    07/10/07    Fix logic in handling ProgramVerify  ***/
/***                            at LotStart                          ***/
/*** dvo   1.254    07/13/07    Put OPERATOR_INPUT_BEGIN/END pair    ***/
/***                            around Program Load Fail prompt      ***/
/*** dvo   1.255    08/06/07    Move PROGRAM_LOAD_COMP to later in   ***/
/***                            the initial setup flow to catch the  ***/
/***                            rerun of OnLoadFlow                  ***/
/*** dvo   1.256    08/21/07    Initialize token & value in Setup    ***/
/*** dvo   1.257    08/28/07    Fixes to code that enforces use of   ***/
/***                            ATLC based on SiteConfig file        ***/
/*** dvo   1.258    09/02/07    Do not save program data after crash ***/
/***                            and set TIFusionTesterType to fix    ***/
/***                            issues with AutoSkipPatternLoad      ***/
/*** dvo   1.259    09/02/07    Log whether PatternLoad skipped on   ***/
/***                            PROGRAM_LOAD_COMPLETE in profile     ***/
/*** dvo   1.260    09/02/07    Fix double-request for ProgramName   ***/
/***                            during NewLot                        ***/
/*** dvo   1.261    09/10/07    Do not check for legal lotinfo file  ***/
/***                            for a load with no lotinfo file until***/
/***                            after all questions are answered     ***/
/*** dvo   1.262    11/08/07    Put check for LegalLotInfo file after***/
/***                            manual entries for ProductionLot     ***/
/*** dvo   1.263    03/14/08    Recreate tester objects after tester ***/
/***                            boot due to enVision race condition  ***/
/*** dvo   1.264    03/26/08    Add LH4, Matrix, LT935, LT9730, and  ***/
/***                            55V8 handler types                   ***/
/*** dvo   1.265    05/01/08    Force exit if manual load is not     ***/
/***                            TILotType=EngineeringLot and Site    ***/
/***                            Config requires lotinfo file         ***/
/*** dvo   1.266    05/05/08    Add HandlerStartLot call             ***/
/*** dvo   1.267    07/09/08    Add CorrelationLockout               ***/
/*** dvo   1.268    10/14/08    Change EVXA timeout to 20s           ***/
/*** dvo   1.269    11/05/08    Changes to support TestWare DataCheck***/
/***                            TestSPC Rules and to avoid polling   ***/
/***                            EIM when Tdcode is in error state    ***/
/*** dvo   1.270    11/06/08    Move DataCheck fns to DataCheck.hxx  ***/
/*** dvo   1.271    11/17/08    Move TestWareDataCheckSPC to EndTest ***/
/***                            entrypoint handler; Check for Tdcode ***/
/***                            errors before EIM communication      ***/
/*** dvo   1.272    03/16/09    Move DataChecks into check for EIM   ***/
/***                            testerprofile data to avoid hangs;   ***/
/***                            Add call to manage TI_apps log files ***/
/***  dvo  1.273    03/16/09    Avoid assigning const string direct  ***/
/***                            to zstr variable at initialization   ***/
/***  dvo  1.274    04/08/09    Always print stack trace in signal   ***/
/***                            handler for information              ***/
/***  dvo  1.275    10/12/09    Add HandlerClearAutoRescreenCategorie***/
/***                            to load time HandleRescreen function ***/
/***  dvo  1.276    10/13/09    Move HandlerClearAutoRescreen to     ***/
/***                            HandlerLotStart function             ***/
/***  dvo  1.277    04/27/10    Break out all handlers into separate ***/
/***                            code files                           ***/
/***  dvo  1.278    05/03/10    Add in more handler types            ***/
/***  dvo  1.279    06/07/10    Add LT9730 and Aetrium 55V10         ***/
/***  dvo  1.280    06/29/10    Log stack traces to files            ***/
/***  dvo  1.281    07/28/10    Add hooks to skip R10 counts         ***/
/***  dvo  1.282    07/31/10    Change TICardType to STRING          ***/
/***  dvo  1.283    08/03/10    Add tester name, device program and  ***/
/***                            date to stack trace output; Remove   ***/
/***                            attempt to GetEIMTesterProfileEvents ***/
/***                            during crash                         ***/
/***  dvo  1.284    08/05/10    Add TIProbeCard to be used in OEE    ***/
/***  ags  1.285    08/06/10    Add SO3000                           ***/
/***  dvo  1.286    08/27/10    Allow engineering override of load   ***/
/***                            time LoadBoardID failure             ***/
/***  dvo  1.287    08/29/10    Move deleteTesterObjects to very end ***/
/***                            to allow TesterProfile to look up    ***/
/***                            program load status                  ***/
/***  dvo  1.288    10/20/10    Attempt to re-enable handler sites   ***/
/***                            during a crash                       ***/
/***  dvo  1.289    11/10/10    Allow probe to continue past LBID    ***/
/***                            fail                                 ***/
/***  dvo  1.290    12/07/10    Add LH4 handler support              ***/
/***  ags  1.291    02/17/10    Add LT9900 handler supprt            ***/
/***  dvo  1.292    02/24/11    Log LBID value at Lot Start for      ***/
/***                            invalid LBID                         ***/
/***  ags  1.293    04/22/11    Add Tesec 4380                       ***/
/***  dvo  1.294    05/03/11    Initialize all TestSPC immediately   ***/
/***                            at start                             ***/
/***  phb  1.295    06/27/11    Add Rasco SO2000 and Tesec 4170      ***/
/***  phb  1.296    07/25/11    Add Atrium 55V16, Yokagawa LT935     ***/
/***                            and Pentamaster PM60 handler types   ***/
/***  phb  1.297    10/05/11    Fixed -Wall warnings                 ***/
/***  phb  1.298    10/20/11    Coverity Fixes                       ***/
/***  dvo  1.299    04/16/12    Update TITesterSWRev when tester is  ***/
/***                            opened                               ***/
/***  phb  1.300    06/20/12    Add VerifyHandlerOffset checks       ***/
/***  dvo  1.301    11/20/12    Enable DeltaRFS handler type         ***/
/***                                                                 ***/
/***********************************************************************/
#ifndef __EXTENSIONS__
#define __EXTENSIONS__ // get enhanced signal handler defn
#endif
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <sys/types.h>
#include <sys/time.h>
#include <unistd.h>
#include <sys/stat.h> // for chmod
#include <errno.h>
#include <signal.h>
#include <pwd.h> // for siginfo
//#include <sys/ucontext.h> // for ucontext_t
#undef __EXTENSIONS__
#include <EVXASupport.hxx>
#include <TIStdglobal.hxx>
#include <UserInterfaceUtilities.hxx>
#include <ReadEnums.hxx>
#include <event_timeout.hxx>
#include <siginfo_data.hxx>
#include "numtoa.hxx"
#include "DataCheck.hxx"


//constants
const int    NAMESIZE                = 1024;
const int    FILESIZE                = 1024;
const int    LISTSIZE                = 12;
const int    MIN_NUM_ARGS            = 2;
const int    MIN_EMPLOYEE_NUM        = 99999999;
const int    MAX_EMPLOYEE_NUM        = 99999999;
const int    MAX_DIFF_LOT_NUM        = 99999999;
const int    MAX_SMS_LOT_NUM         = 7;
const int    MAX_UTT                 = 99999999;
const int    MAX_WORK_CENTER         = 9999;
const int    EVXA_TIMEOUT            = 20; // EVXA timeout value in seconds

int          MAX_TEST_TIME           = 300000;    // Start logging long test time after 5 minutes
int          MAX_CONN_RETRIES        = 10;
double       CONN_RETRY_DELAY        = 1.0L;
bool         DebugEnable             = false;
bool         SnapShotEnable          = true;
boolean      EmployeeNumberRequired  = FALSE;
int          EIMOEETimeout           = 2500;       // Start checking for EIM OEE events @ 2500ms
const long   SELECT_TIMEOUT_NONE     = -1;         // User -1 to generate a NULL for select_timeout
const long   SELECT_TIMEOUT_DFLT     = 10;         // milliseconds
// operational varables
extern int                    InfoFileEntries;
extern int                    HandlerSoakTime;
extern int                    HandlerGuardBand;




//-----------------------------------------------------------
extern void handleStdIn();
extern void handleSelectBreak();
extern void executeHelp();
extern ReadEnums EnumeratedLists;


//External Globals ------------------------------------------
TesterObjectsStruct TesterObjects;
HandlerDriver *CurrHandler;
int exitServerLoop       = 0;       //Flag to exit server loop and program
int testerReconnect      = 0;       //Flag to reconnect to tester.
int RunOperatorSetupFlag = 0;       //Flag to execute User Stuff if Tester is ready.
ms_timer CheckEIMOEETimer;          // Timer to signal when to look for EIM OEE events
ms_timer CheckEIMOEEHeartBeatTimer; // Timer to signal when to look for EIM OEE Heartbeats
ms_timer TestInProgressTimer;       // Timer to count approximate TestInProgress time
boolean  TestInProgress;            // Test in progress indicator

//------------------------------------------------------------
boolean       parseArgs(int argc, char **argv);
void          serverLoop();
int           main_serverLoop();
boolean       getTesterState();
void          initUserStuff();
void          initGlobalArgs();
void          deleteGlobalArgs();
void          setSelectTimeout(long timeout = SELECT_TIMEOUT_DFLT);
void          clearSelectTimeout();
void          PutStr(const char* str);
void          GetLotData();
void          GetOtherData();
extern "C" void SIGhandler(int sig, siginfo_t *, void */*uap*/);

int  selectLoop = 1;  // Flag to get back to select
char programName[NAMESIZE]  = "";
char TWProgramName[NAMESIZE] = "";
timeval *select_timeout    = NULL;  //select loop timeout value
timeval select_timeout_instance;

OperatorVariableRec OperatorVariable[MAX_OPERATOR_VARIABLES];


// ----- settings -----
#if defined (DEBUG)
#    define CFG_FILES_PATH "" // don't mess with the real files (if any) during testing
#else
#    define CFG_FILES_PATH "/u/TI_apps/enVision/stdprogram/"
#endif
const char*     SettingsFile    = NULL; // Turn off any possibility of getting external setup info, was : CFG_FILES_PATH"settings.cfg";
void ReadSettings(const char* file_name);

#ifdef TI_STACK_DUMP_CMD_
#	undef TI_STACK_DUMP_CMD_
#endif
#ifdef LINUX
#	define TI_STACK_DUMP_CMD_ "(echo -n 'TIStackTraceRecord TESTER:%s PROGRAM:%s '; date; /usr/bin/pstack %d) | tee -a %s"
#else
#	define TI_STACK_DUMP_CMD_ "(echo -n 'TIStackTraceRecord TESTER:%s PROGRAM:%s '; date; /usr/proc/bin/pstack %d) | tee -a %s"
#endif
void TIpstack()
{
        char filename[MAX_PATH+1];
	char cmd[BUFSIZ];
        BuildFileNameString(filename, StackTraceFile);
	sprintf(cmd, TI_STACK_DUMP_CMD_, TesterName, deviceprogram, static_cast<int>(getpid()), filename);
	system(cmd);
}




void SetupSignalHandler()
{
    struct       sigaction SIGaction;
    // signal handling initialization
    SIGaction.sa_flags = 0;
    SIGaction.sa_sigaction = &SIGhandler;
    for (int signum = SIGHUP; signum <= SIGUSR2; signum++)
    {    if (signum != SIGKILL && signum != SIGSTOP)
        {    sigaction(signum, &SIGaction, NULL);
        }
    }
}

void IgnoreSignals()
{
    struct       sigaction SIGaction;
    // signal handling initialization
    SIGaction.sa_flags = 0;
    SIGaction.sa_sigaction = NULL;
    SIGaction.sa_handler = SIG_IGN;
    for (int signum = SIGHUP; signum <= SIGUSR2; signum++)
    {    if (signum != SIGKILL && signum != SIGSTOP)
        {    sigaction(signum, &SIGaction, NULL);
        }
    }
}

void CreateTesterObjects(const char* message)
{
    if (!TesterObjects.createTesterObjects(TesterName, headnumber)) {
        fprintf(stderr, "Could not connect to Tester %s, exiting\n", TesterName);
        IgnoreSignals();
        DeleteAndExit(FAILURE_EXIT, message);
    }
}

//-----------------------------------------------------------------------------

int main(int argc, char **argv)
{
    SetupSignalHandler();
    parseArgs(argc, argv);
    InitializeAllSPCRuleRecords();

    Loadignorestates();
    ManageLogDataFiles();
    sprintf(programloadtimestr, "%lu",  time(0));
    CheckForTILotType();
    ProgramLoadProfile("Loading Program");
    CreateTesterObjects("Initial connection to tester");

    if (!getTesterState()) {
        fprintf(stderr, "Could not get tester state\n");
        IgnoreSignals();
        DeleteAndExit(FAILURE_EXIT, "No Tester State");
    }
    strcpy(TITesterSWRev, TesterObjects.Tester->getTesterRevision());
    // Load up all the Enumerated Lists into the 'Enumerated Lists' object
    EnumeratedLists.Config(1024);
    EnumeratedLists.LoadEnumsFile(StandardEnumsFile);
    EnumeratedLists.LoadEnumsFile(UserEnumsFile);

    // Start TestWare if on hardware
    if (OnHardware()) {
        fprintf(stdout,  "Starting TestWare processes now.\n");
        system("/bin/csh -c 'unsetenv TESTER;source ~testware/.cshrc;echo HOST = $HOST;echo TESTER = $TESTER;twstart.sh'");
    }
    if (CheckPopUpManager(PUMLaunchTime)) { PopUpManagerOK = TRUE; }

    ReadSiteConfigFile();                   // Pre-Program-Load read to ensure load time rules compliance
    if (!RunOperatorSetup(ProgramLoad)) {
        cout << "Failed in RunOperatorSetup" << endl;
        return 1;
    }
    if (!LoadTestProgram()) {
        cout << "Could not load test program" << endl;
        return 1;
    }
    serverLoop();
    IgnoreSignals();    // Program exit process has begun. Ignore all signals until complete. 
    EndLot("YES", Rule10YES);
    DeleteAndExit(SUCCESS_EXIT, "End of Test Pgm");
    return SUCCESS_EXIT;
}


//--------------------------------------------------------------------
// Handles signals including keyboard ^C
// Logs the signal event including the signal name & number. Also logs
// for internal signals: errno (as a mnemonic), the cause, addr etc.;
// or for external signals: the uid and user name of the sender and
// the pid of the sending process.
// Performs cleanup before exiting including deleting the lotinfo
// file if it (still) exists.
extern "C" void SIGhandler(int sig, siginfo_t */*sip*/, void */*uap*/)
{
    const int MAXSIGSTR = 32;
    char datetime[128];
    PrintBanner("SIG EXIT");
    if (TesterObjects.Program->isProgramLoaded())
    {
      fprintf(stdout, "\n\nENABLING SITES ON HANDLER IF DISABLED\n\n\n");
      CurrHandler->HandlerSetIntocontactor(FALSE);
    }
    fprintf(stdout, "\n\nCHECKING CRASH STATUS\n\n");
    BuildDateTimeString(time(0), datetime);
    fprintf(stdout, "\n\nTESTER %s : PROGRAM %s : DATE %s\n\n", TesterName, deviceprogram, datetime);
    TIpstack();                             // Always print the stack trace for information
    zstr msg;
    msg << "Received signal";
    DBG(psignal(sig, msg));
    char signame[MAXSIGSTR] = "";
    sprintf(signame, "SG%d", sig);
    msg << " SIG" << signame << " (" << sig << ")";
    LogError(msg.c_str());
    DBG_MSG(msg);
    msg.reset();
    
    if (sig == SIGUSR1 || sig == SIGUSR2)
    {    return;
    }

    IgnoreSignals();                                         // We are crashing. Ignore any new signals. 
    if (SPCRulesEnabled) { SPCAbortLot(); }
    if (TesterObjects.TestProgramExternalUnloadInitiated)    // Do not interrupt if Unload sequence is started already
    {    
         msg << "External Process already initiated Program Unload. Waiting for it to complete.\n";
         cerr << msg;
         LogError(msg);
         WaitForChangeState(EVX_PROGRAM_UNLOADED, 65000);   // Wait 65 seconds for unload to complete
    }
    if (!TesterObjects.TestProgramLoadInitiated) 
    {
    // Note: TesterObjects.TestProgramLoadInitiated is set immediately following execution of the EVXA load function
      if (sig == SIGINT) 
      {
        msg << "User Abort before Load";
      }
      else
      {
        msg << "LoadFusion exit before Load";
      }
      if (GetCurrentOEEEvent() == DummyEvent00) {
        TesterProfile(msg, PROGRAM_LOAD);
      }
      if (GetCurrentOEEEvent() == OPERATOR_INPUT_BEGIN) {
        TesterProfile(msg, OPERATOR_INPUT_END);
      }
      TesterProfile(msg, PROGRAM_LOAD_COMP);
      msg << " End";
      cout << "\n\n\n\nEXIT BEFORE PROGRAM LOAD ATTEMPTED!\n\n\n\n";
    }
    else if (sig == SIGINT || sig == SIGQUIT || sig == SIGHUP)
    {
        if (sig == SIGHUP)
        {    // hang-up signal is sent by restart_tester but could also be from kill -1 0 or kill -1 <pid>
            // !!! need to figure out if it came from restart_tester
        }
        if (TesterObjects.statePtr)
        {    
             TesterObjects.statePtr->unregisterNotification(MAX_EVX_STATE, ignorestates);
             if (!EVXA_ChkError(TesterObjects.statePtr->getStatus(), "unregisterNotification")) 
             { 
               TesterObjects.statePtr->clearStatus(); 
             }
        }
        else
        {    LogError("Invalid TesterObjects.statePtr pointer");
        }
        if (!TesterObjects.Program)
        {    LogError("Invalid TesterObjects.Program pointer");
             msg << "Evt " << TICurrentProfileStatus << " - Bad ptr/User Abort";
        }
        else
        {
            TesterObjects.Program->clearStatus();
            
            if (!TesterObjects.TestProgramLoadComplete)
            {
                TesterObjects.Program->clearStatus();
                if (TesterObjects.Program->isProgramLoaded())
                {    // Note: isProgramLoaded is true before program is fully resolved etc. This is just seeing if enVision is alive.
                    EVXA_ChkError("isProgramLoaded");
                    if (TesterObjects.TestProgramLoad100Percent)
                      msg << "UsrAbt" << signame << " PWT Ld";
                    else
                      msg << "UsrAbt" << signame << " OBJ Ld";
                    TesterProfile(msg, PROGRAM_LOAD_COMP);
                }
                else
                {    
                    EVXA_ChkError("isProgramLoaded");
                    msg << "UsrAbt" << signame << " Load Incomplete";
                    TesterProfile(msg, PROGRAM_LOAD_COMP);
                }
            }
            else 
            {
                TesterObjects.Program->clearStatus();
                if (TesterObjects.Program->isTesterLoaded())
                {    EVXA_ChkError("isTesterLoaded");
                     msg << "UsrAbt" << signame << "Evt" << TICurrentProfileStatus;
                     cout << "\n\n\n\nPROGRAM ABORTED BY USER!\n\n\n\n";
                }
                else
                {    EVXA_ChkError("isTesterLoaded");
                     msg << "UsrAbt" << signame << "Evt" << TICurrentProfileStatus << " Env Crash";
                }
            }
        } // valid Program pointer
    } // user abort (SIGINT/SIGQUIT/SIGHUP)
    else
    {    // not a user abort
        msg << "KILL" << signame << "Evt" << TICurrentProfileStatus;
    }
    LogError(msg);
    DeleteAndExit(FAILURE_EXIT, msg);
}


//--------------------------------------------------------------------
/* Takes care of command line arguments.  */
boolean parseArgs(int argc, char **argv)
{
    // If there are any arguments, parse them.  
    if (argc < MIN_NUM_ARGS) {
        fprintf(stdout, "usage %s -tester <tester_name> -prog <full pathname> [-head <head_num>][-help]\n", argv[0]);
        DeleteAndExit(SUCCESS_EXIT, "Bad argument list");
    }

    ReadSettings(SettingsFile);
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-t") || !strcmp(argv[i], "-tester")) {
            if ( ++i >= argc ) {
                LogError("found -t/-tester argument but no tester name.\n");
            }
            else {
                memset(TesterName,0x00,sizeof(TesterName));
                strncpy(TesterName, argv[i],sizeof(TesterName)-1);
            }
        }
        else if (!(strcmp(argv[i], "-head")) || !(strcmp(argv[i], "-hd"))) {
            if ( ++i >= argc ) {
                LogError("found -head argument but no head number.\n");
            } 
            else {
                headnumber = atoi(argv[i]);
                memset(headnumberstr,0x00,sizeof(headnumberstr));
                strncpy(headnumberstr, argv[i],sizeof(headnumberstr)-1);
                fprintf(stderr, "head %d will be used\n", headnumber);
            }
        }
        else if (!(strcmp(argv[i], "help")) || !(strcmp(argv[i], "-help"))) {
            fprintf(stdout, "usage %s -tester <tester_name> -prog <full pathname> [-head <head_num>][-help]\n", argv[0]);
            executeHelp();
            DeleteAndExit(SUCCESS_EXIT, "Bad argument list");
        }
        else if (!(strcmp(argv[i], "-p")) || !(strcmp(argv[i], "-prog"))) {
            if ( ++i >= argc ) {
                LogError("found -prog argument but no program.\n");
            } 
            else {
                memset(programName,0x00,sizeof(programName));
                strncpy(programName, argv[i],sizeof(programName)-1);
                char dir_buf[MAX_PATH+1];
                char *p = strrchr(programName, '/');    // Fully qualified pathname
                memset(deviceprogram,0x00,sizeof(deviceprogram));
                if (p) { 
                    strncpy(deviceprogram, p+1,sizeof(deviceprogram)-1);         // Store short program name in global variable
                    cpystr(dir_buf, programName, (p-programName), MAX_PATH); // Strip out directory name
                    chdir(dir_buf);
                }
                else {
                    strncpy(deviceprogram, programName,sizeof(deviceprogram)-1); // Save short program name
                }
                getcwd(programName, NAMESIZE);          // Get directory we're in now
                strcat(programName, "/");               // Fully qualify programName
                strcat(programName, deviceprogram);
                p = strrchr(deviceprogram, '.');
                if (p) { *p = '\0'; }                   // Truncate the ".eva"
            }
        }
        else {
            LogError("found unknown argument '%s'.\n\tIgnoring.\n", argv[i]);
        }
    }
    return TRUE;
}


//--------------------------------------------------------------------
/* Here's the function that checks the state of the tester when
this application starts up.  */
boolean getTesterState()
{
    //if not ready then TesterReady notification will tell us when
    // the tester is ready.
    if (TesterObjects.Tester->isTesterReady(headnumber)) {
        EVXA_ChkError("isTesterReady");
        RunOperatorSetupFlag = 1;
        fprintf(stdout, "Tester ready for use\n");
    }
    else {
        EVXA_ChkError("isTesterReady");
        while (!TesterObjects.Tester->isTesterReady(headnumber)) {
            EVXA_ChkError("isTesterReady loop");
            fprintf(stdout, "Waiting while tester boots \n");
            sleep(2);
        }
        RunOperatorSetupFlag = 1;
        fprintf(stdout, "Tester boot complete, ready for use\n");
    }
    CreateTesterObjects("Reconnection to tester after tester boot");

    if (CheckIfProgramLoaded()) {
        fprintf(stdout, "Program is loaded\n");
        // If program is loaded then the next thing to do is poll handler
    }
    return TRUE;
}

//--------------------------------------------------------------------
// Sends OPER_QUERIED information to TestWare
void HandleOperQueried(zstr &outstr, boolean operqueried)
{
        if (operqueried) {                                                 // Stuff this into the OperatorInputs file 
          outstr << "OPER_QUERIED YES\n";                                  // without saving into OperatorVariables
          HandlerSendTestWarePMessage("LOTINFO", "QUERIED_OPER:YES");      // and send a P message
        }
        else {
          outstr << "OPER_QUERIED NO\n";
          HandlerSendTestWarePMessage("LOTINFO", "QUERIED_OPER:NO");
        }
}

//--------------------------------------------------------------------
// Sends RESCREEN_BINS information to TestWare
void HandleRescreen(zstr &outstr)
{
        int utt = 0;
        char binstring[DFLT_BUF_SIZE]="";
        if ((strcmp(GetTWLotInfoVersion(), "1.0") != 0) && (GetTWLotControlEvent() == LOTOPEN) &&
            IsSet("TIScreenType"))
        {
          TIScreenType screentype = GetTWLotControlScreenType(GetOperatorVariableValue("TIIScreenType"));
          if ((screentype == RESCREEN_SPC_FAIL) || (screentype == RESCREEN_AFTER_LOT_CLOSE)) 
          {
            utt = GetRescreenValues(binstring);                              // Stuff this into the OperatorInputs file 
            outstr << "RESCREEN_BINS " << binstring;                         // without saving into OperatorVariables
            HandlerSendTestWarePMessage("RESCREEN", binstring);              // and send a P message
            if (!IsSetInLotInfo("TIUTT"))                                    // If UTT was not in lotinfo file, set it 
            {                                                                // based on rescreen counts
              TIUTT = utt;
              numtoa* IntToAscii;
              IntToAscii = new numtoa;
              SetOperatorVariable("TIUTT", IntToAscii->itoa(utt));
              SetOperatorVariable("TICurrPassUTT", IntToAscii->itoa(utt), "hide");
              delete(IntToAscii);
            }
          }
        }
}

//--------------------------------------------------------------------

boolean RunOperatorSetup(LotInformationChangeType ctype)
{
    zstr prompt;
    //Check if tester is ready
    if (RunOperatorSetupFlag == 0) { return FALSE; } //tester wasn't ready when we checked this flag.

    switch (ctype)
    {
        case ProgramLoad: ClearOperatorVariables(); 
                          SetOperatorVariable("TIScreenType", "FIRST_PASS");
                          SetCurrentTIScreenType(FIRST_PASS);
                          break;
        case ChangeAll  : ClearOperatorVariables(); 
                          SetOperatorVariable("TIScreenType", "FIRST_PASS");
                          SetCurrentTIScreenType(FIRST_PASS);
                          break;
        case ChangeLot  : SetOperatorVariable("TIScreenType", "FIRST_PASS");
                          SetCurrentTIScreenType(FIRST_PASS);
                          break;
        case NewLotInfo : break;
        default         : ClearOperatorVariables(); break;
    }

    zstr outstr;
    if (ctype == ProgramLoad)
    {   TesterProfile("Operator Input Begin", OPERATOR_INPUT_BEGIN);
        KillRogueProcesses();
    }
    for(;;)
    {   
        int lotinfofound;
        lotinfofound = CheckForLotInfo();
        if (lotinfofound != 0)                       // Do not check legal lot info for Engineering load
        {
          while(!CheckLegalLotInfo(lotinfofound))
          {
             prompt.reset();
             prompt << "\n\n\nAN ILLEGAL LOT INFORMATION FILE WAS DETECTED. RETRY? (Y/N)\n";
             if (!AskYNTimed(prompt, FALSE)) { DeleteAndExit(SUCCESS_EXIT, "Bad lotinfo file"); }
             lotinfofound = CheckForLotInfo();
          }
        }
        while (!TIStandardOperatorSetupDialog(ctype, (lotinfofound == 0) ? FALSE : TRUE)) 
        {
           prompt.reset();
           prompt << "\n\n\nAN ERROR HAS OCCURRED DURING LOT SETUP. A NEW LOT INFORMATION FILE IS REQUIRED.\n"
                  << "PRESS <ENTER> WHEN READY.\n";
           AskStrTimed(prompt);
           LogError("TIStandardOperatorSetupDialog FAILED. Operator must try again.");
        }
        while (!VerifyHandlerOffset())
          {
            zstr   prompt;
            prompt.reset();
            prompt << "\n\n\nAN ERROR HAS OCCURRED DURING LOT SETUP. REQUIRED HANDLER TEMP OFFSET NOT FOUND.\n"
                   << "AN ERROR HAS OCCURRED DURING LOT SETUP. A NEW LOT INFORMATION FILE IS REQUIRED.\n"
                   << "PRESS <ENTER> WHEN READY.\n";
            AskStrTimed(prompt);
            LogError("TIStandardOperatorSetupDialog FAILED. Operator must try again.");
            DeleteAndExit(SUCCESS_EXIT, "Bad lotinfo file");
          }

        cout << "\n"
            "\n"
            "\n"
            "PROGRAM IS READY TO LOAD. CONFIRMATION STEP\n"
            "BE SURE THERE ARE NO DEVICES IN TEST SOCKET DURING LOAD\n"
            "\n"
            "\n"
            "     Test and Datalog information entered\n"
            "\n";
        cout << "TestHead number is " << headnumber << ".\n" << endl;
        outstr.reset();
        boolean operqueried = FALSE;
        for (FirstOperatorVariable(); IsMoreOperatorVariable(); NextOperatorVariable())
        {   outstr << CurrentOperatorVariable().token << " " << CurrentOperatorVariable().value << "\n";
            if (CurrentOperatorVariable().hide) { continue; }
            fprintf(stdout, "       %20s       %s\n", CurrentOperatorVariable().token, CurrentOperatorVariable().value);
            if (!CurrentOperatorVariable().inlotinfo &&
                !CurrentOperatorVariable().autogenerated) { 
              operqueried = TRUE; 
            }
        }
        if (lotinfofound || (ctype == NewLotInfo))
        {
          HandleOperQueried(outstr, operqueried);
        }
        if (lotinfofound)
        {
          HandleRescreen(outstr);
        }
        if (operqueried) {
          if (AskYN("\n\n\nIs this information correct?", FALSE)) 
          { 
            if (TILotType != EngineeringLot) 
            {
              if (!CheckLegalLotInfo(lotinfofound))
              {
                prompt.reset();
                prompt << "\n\n\nAN ILLEGAL LOT INFORMATION FILE WAS DETECTED FOR NON_ENGINEERING. EXITING NOW. \n";
                DeleteAndExit(SUCCESS_EXIT, "Bad lotinfo file");
              }
            }
            break; 
          }
        }
        else { break; }
        ClearOperatorVariables(TRUE);
    } // for
    if (ctype == ProgramLoad)
    {
        TesterProfile("Operator Input End", OPERATOR_INPUT_END);
    }

    //Store this info in "TIOperatorInputFile"
    //So a test method can get the data during OnLoadFlow 
    TPTIFileName inputfile(TIOperatorInputFile);
    WriteTIFile(inputfile, "w", outstr, NOROLLOVER);

    if (ctype == ProgramLoad) { ProgramVerifyAtProgramLoad(); }

    return TRUE;
}

//--------------------------------------------------------------------
boolean LoadTestProgram()
{
    zstr prompt;


    TesterObjects.Program->clearStatus();

    //If program is already loaded then ask before unloading.

    boolean unloadcheck = TRUE;
    if (CheckIfProgramLoaded()) {
        const char* current_name = TesterObjects.Program->getProgramName();    
        EVXA_ChkError("getProgramName");
        if (!strstr(current_name, programName)) {
              cout << "WARNING - WARNING - WARNING - WARNING - WARNING" << endl
                   << "WARNING - " << current_name << ".eva is currently loaded.\n" << endl
                   << "WARNING - WARNING - WARNING - WARNING - WARNING" << endl;
              unloadcheck = AskYN("Are you SURE you want to unload the current program?", FALSE);
              if (unloadcheck) { 
                  TesterObjects.Program->clearStatus();
                EndLot("YES", Rule10NO);
                EVXA_ChkError(TesterObjects.Program->unload(), "unload");
              } //if unloadcheck
              else {
                cout << current_name << "is ALREADY loaded.\n" << endl;
                TesterObjects.TestProgramLoad100Percent = TRUE;
                TesterObjects.TestProgramLoadComplete = TRUE;
                TesterObjects.TIStandardInitializationComplete = TRUE;
              }
        }
    }

  // Now load the program if no program is loaded

    if (unloadcheck) {
        if (CurrHandler->IsSPCHandler() && !CurrHandler->HandlerCheckSiteMapCapability()) 
        { 
          cout << "\n\n\n\n OK TO LOAD PARTS INTO HANDLER NOW \n\n\n\n "; 
        }
        TesterObjects.Program->clearStatus();
        DataViewerPID = StartDataViewer();
        if (EVXA_ChkError(TesterObjects.Program->load(programName, EVXA::NO_WAIT, EVXA::NO_DISPLAY), "load"))
        {
          TesterObjects.TestProgramLoadInitiated = TRUE;
          TesterObjects.TestProgramExternalUnloadInitiated = FALSE;
          sleep(5);
          clearSelectTimeout();                         // During load, we know we'll get messages, block til we get them
          do {
                main_serverLoop();
          } while (!TesterObjects.TestProgramLoadComplete);
          setSelectTimeout(SELECT_TIMEOUT_DFLT);        // Now set the select function to timeout
        }
        else
        {
          cerr << "ERROR - PROGRAM LOAD FAILED. DOING restart_tester NOW.\n";
          DeleteAndExit(FAILURE_EXIT, "Could not load program");
        }
    }
    if (!TesterObjects.OnLoadExecutionStarted)
    {
      TesterProfile("ProgramLoadFail", PROGRAM_LOAD_COMP);
      LogError("Program Load Failed");
      prompt.reset();
      prompt << "\n\n\n\nProgram Load has FAILED. tpfusion will exit.\n"
             << "Press <ENTER> when ready to exit.\n";

      TesterProfile("Program Load Failed", OPERATOR_INPUT_BEGIN);
      AskStr(prompt);
      TesterProfile("Program Load Fail End", OPERATOR_INPUT_END);
      DeleteAndExit(SUCCESS_EXIT, "Program Load Failed");
    }
    SetEnvisionParam("TIHandlerTempOffset.Typ.TIGlobalTypes", TIHandlerTempOffset); //Set offset temp after pgm load

    TINumLoadedSites = TesterObjects.Program->getNumberOfLoadedSites()-1;
    SetEnvisionBooleanParam("TIStandardLoad.Meas", TRUE);
    TIReadBoardID(CurrentLoadBoardID);
    while (!TIValidateLoadBoardID(CurrentLoadBoardID))
    {
      prompt.reset();
      prompt << "The EEPROM Programmed LoadBoard ID is illegal.\n"
             << "Please correct the LoadBoardID and try again.\n";
// REMOVE IsTIProber CHECK WHEN FABs ARE READY TO HAVE VALID LBIDs
      if ((TILotType == EngineeringLot) || CurrHandler->IsTIProber())
          
      {
        prompt << "Do you want to continue testing anyway?\n";
        if (AskYN(prompt, FALSE))
        {
          break;
        }
        else
        {
          DeleteAndExit(SUCCESS_EXIT, "Bad LoadBoardID Engineering");          
        }
      }
      else
      {
        prompt << "Do you want to retry?\n";
        char profstr[80];
        sprintf(profstr, "Invalid LBID %s @ Pgm Load", CurrentLoadBoardID);
        TesterProfile("Invalid LBID Pgm Load", SPC_RULES_STOP_BEGIN);
        if (AskYN(prompt, FALSE))
        {
          TesterProfile("Invalid LoadBoardID Pgm Load end", SPC_RULES_STOP_END);
          UpdateLoadBoardID();
        }
        else
        {
          TesterProfile("Invalid LoadBoardID at Load", SPC_RULES_STOP_END);
          DeleteAndExit(SUCCESS_EXIT, "Bad LoadBoardID");
        }
      }
    }
    
    if (CheckAllBinRecords() != 1) 
    {
       if (!AskYN("Found at least one incorrect BIN record. Do you want to continue testing (Y/N) ->", FALSE))
         DeleteAndExit(SUCCESS_EXIT, "Bad Bin Records Found");
    }
    StopExtraDataViewers();
    HandlerInitialSetups();
    CurrHandler->HandlerSetIntocontactor(FALSE); // Turn all sites back on before trying SPC setups
    if (!LoadTimeCorrelationLockoutCheck())
    {
      cout << "Load Time CorrelationLockoutCheck FAILED" << endl;
      DeleteAndExit(SUCCESS_EXIT, "Correlation Lockout Fail");
    }
    ClearLotSummary();
    ReadSiteConfigFile();                  // Post-Program-Load Read to recheck all settings
    SPCRulesEnabling(PROGRAM_LOADING);
    ExecuteFlow(EVOF_ON_LOAD);             // Rerun OnLoad flow to recondition after MiniDiags
    if (CurrHandler->IsTIHandler()) {
          fprintf(stdout, "Initializing TestWare interface now.\n");
          TestWareNewSegment();
          fprintf(stdout, "Initialization of TestWare complete.\n");
    }
    if (TIHandler == HandTest) { StartOptool(); } 
    TIScreenType screentype = GetTWLotControlScreenType(GetOperatorVariableValue("TIIScreenType"));
    CurrHandler->HandlerLotStart(screentype, TISMS370Lot.ptr());
    //  Set ProgramLoadComplete in EIM 
    HandlerSet("@PL");
    //  Enable handler polling
    HandlerSet("@ST");
    char loadcompmsg[50];
    sprintf(loadcompmsg, "ProgLd Comp: SkipPatLoad=%d", TesterObjects.Program->GetSkipPatternLoad());
    TesterProfile(loadcompmsg, PROGRAM_LOAD_COMP );
    TesterObjects.TIStandardInitializationComplete = TRUE;

    return TRUE;
}


/*****************************************************************************
* *** TIStandardOperatorSetupDialog ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean TIStandardOperatorSetupDialog(LotInformationChangeType ctype, boolean lotinfofound)
{
    int retval = -1;
    boolean elementmatch = TRUE;                 // Default to true for non-lotinfo entries
    boolean funcrtn = TRUE;                      // Default return TRUE. Set FALSE if something unexpected happens.
    const char* token = '\0';
    const char* value = '\0';

    // Request Lot Specific Non-enumerated Values
    GetLotData();                           // Change lot data every time called
    if (ctype == ChangeAll || ctype == ProgramLoad || 
        ctype == NewLotInfo || lotinfofound) // Only do all data when selected
    {
        // Request other Non-enumerated Values
        GetOtherData(); 
        
        // Request enumerated Values
        EnumeratedVariable* CurrentVariable;
        int NumCurrentElements = 0;
        for (int ii = 0; ii <  EnumeratedLists.GetNumberEnumVariables(); ii++)
        {
            CurrentVariable = EnumeratedLists.GetEnumVariable(ii);
            token = CurrentVariable->name();
            NumCurrentElements = CurrentVariable->getnumelements()  ;
            if (ValidEnumList(token))
            {
              elementmatch = TRUE;                                       // Default to TRUE
              if (!EnumIsSetInLotInfo(CurrentVariable, InfoFileEntries))
              {
                  if (strcmp(GetTWLotInfoVersion(), "2.0") == 0)
                  {
                    funcrtn = FALSE;
                    cout << "\n\n  ERROR : Version 2.0 LotControl lotinfo file. \n"
                         << "          No manual lot entries allowed. \n"
                         << "          " << CurrentVariable->name() << " is missing or does not match test program.\n";
                  }
                  else
                  {
                    cout << "\n\n   Select the value for " << CurrentVariable->name() << endl;
                    for (int jj= 0; jj <  NumCurrentElements; jj++)
                    {    cout << "\n       " << (jj +1) << " : \t"  << CurrentVariable->getelemname(jj) << "\t\t" ;
                        if (CurrentVariable->getelemvalue(jj))   { cout << CurrentVariable->getelemvalue(jj); }
                    }
                    cout << endl << endl;
                  
                    int firstallowedelement = (strcmp(CurrentVariable->name(), "TILot") == 0) ? 2 : 1;
                    retval = AskInt("Please make a selection -->\n", firstallowedelement, NumCurrentElements, firstallowedelement);
                    SetOperatorVariable(token, CurrentVariable->getelemname(retval-1));
                    value = CurrentVariable->getelemname(retval-1);
                  }
              }
              else
              {
                  value = GetOperatorVariableValue(token);
                  elementmatch = FALSE;
                  for (int jj = 0; jj < NumCurrentElements; jj++)
                  {
                      if (strstr(CurrentVariable->getelemname(jj), value))
                      {   retval = jj+1;              /* Do this because TIEnums.evo lists start at 0, TITypes at 1 */
                          elementmatch = TRUE;        /* If we found a matching element, set to TRUE                */
                          break;
                      }
                  }
              }
            }
            else 
            { 
              continue; 
            }
            
            
            if (strstr(token, "TILot")) { 
                TILotType = static_cast<TILot>(retval); 
            }
            else if (strstr(token, "TIFabSite")) { 
                TIFabSite = static_cast<TIFabSiteType>(retval); 
            }
            else if (strstr(token, "TIScreenType")) {
                SetCurrentTIScreenType( static_cast<TIScreenType> (retval) );
            }
            else if (strstr(token, "TIHandlerType"))
            {
                if ((ctype == ChangeAll) && (TIHandler != static_cast<TIHandlerType> (retval)))
                {
                  if (!AskYN("WARNING: HandlerType has been changed. Are you sure (Y/N) ")) { return FALSE; }                  
                }
                TIHandler = static_cast<TIHandlerType>(retval);
                switch (TIHandler)
                {                                   /*  Select Handler Protocol  */
                    case DeltaFlexRS232:           HandlerProtocol = RS232;
                                                   CurrHandler = new HD_DeltaFlexRS232(TIHandler);
                                                   break;
                    case MultiTestRS232:           HandlerProtocol = RS232;
                                                   CurrHandler = new HD_MultiTestRS232(TIHandler);
                                                   break;
//                    case SymTekKPRS232:            HandlerProtocol = RS232;
//                                                   CurrHandler = new HD_SymTekKPRS232(TIHandler);
//                                                   break;
                    case DeltaRFSRS232:            HandlerProtocol = RS232;
                                                   CurrHandler = new HD_DeltaRFSRS232(TIHandler);
                                                   break;
//                    case Delta1688RS232:           HandlerProtocol = RS232;
//                                                   CurrHandler = new HD_Delta1688RS232(TIHandler);
//                                                   break;
//                    case KuwanoRS232:              HandlerProtocol = RS232;
//                                                   CurrHandler = new HD_KuwanoRS232(TIHandler);
//                                                   break;
                    case DeltaCastleRS232:         HandlerProtocol = RS232;
                                                   CurrHandler = new HD_DeltaCastleRS232(TIHandler);
                                                   break;
                    case DeltaSummitRS232:         HandlerProtocol = RS232;
                                                   CurrHandler = new HD_DeltaSummitRS232(TIHandler);
                                                   break;
                    case DeltaEdgeRS232:           HandlerProtocol = RS232;
                                                   CurrHandler = new HD_DeltaEdgeRS232(TIHandler);
                                                   break;
                    case MultiTest9308_RS232:      HandlerProtocol = RS232;
                                                   CurrHandler = new HD_MultiTest9308_RS232(TIHandler);
                                                   break;
                    case Yokogawa_HS2040_RS232:    HandlerProtocol = RS232;
                                                   CurrHandler = new HD_Yokogawa_HS2040_RS232(TIHandler);
                                                   break;
                    case Advantest_LH4_RS232:      HandlerProtocol = RS232;
                                                   CurrHandler = new HD_Advantest_LH4_RS232(TIHandler);
                                                   break;
                    case DeltaMatrixRS232:         HandlerProtocol = RS232;
                                                   CurrHandler = new HD_DeltaMatrixRS232(TIHandler);
                                                   break;
                    case Yokogawa_LT935_RS232:     HandlerProtocol = RS232;
                                                   CurrHandler = new HD_Yokogawa_LT935_RS232(TIHandler);
                                                   break;
                    case Yokogawa_LT9900_RS232:    HandlerProtocol = RS232;
                                                   CurrHandler = new HD_Yokogawa_LT9900_RS232(TIHandler);
                                                   break;
                    case Yokogawa_LT9730_RS232:    HandlerProtocol = RS232;
                                                   CurrHandler = new HD_Yokogawa_LT9730_RS232(TIHandler);
                                                   break;
                    case Aetrium_55V8_RS232:       HandlerProtocol = RS232;
                                                   CurrHandler = new HD_Aetrium_55V8_RS232(TIHandler);
                                                   break;
                    case Aetrium_55V16_RS232:      HandlerProtocol = RS232;
                                                   CurrHandler = new HD_Aetrium_55V16_RS232(TIHandler);
                                                   break;
                    case MultiTest9918_RS232:      HandlerProtocol = RS232;
                                                   CurrHandler = new HD_MultiTest9918_RS232(TIHandler);
                                                   break;
                    case EvaluationHandler:        HandlerProtocol = RS232;
                                                   CurrHandler = new HD_EvaluationHandler(TIHandler);
                                                   break;
//                    case EG2001RS232:
//                    case EG4080:                   HandlerProtocol = RS232;
//                                                   CurrHandler = new HD_EG2001RS232(TIHandler);
//                                                   break;
//                    case TSKAPM90:                 HandlerProtocol = GPIB;
//                                                   CurrHandler = new HD_TSKAPM90(TIHandler);
//                                                   break;
                    case HandTest:                 HandlerProtocol = RS232;
                                                   CurrHandler = new HD_HandTest(TIHandler);
                                                   break;
//                    case EGMSP:                    HandlerProtocol = HIB;
//                                                   CurrHandler = new HD_EGMSP(TIHandler);
//                                                   break;
//                    case IPSTIJ:                   HandlerProtocol = HIB;
//                                                   CurrHandler = new HD_IPSTIJ(TIHandler);
//                                                   break;
                    case TSKActiveController:      HandlerProtocol = TWAC;
                                                   CurrHandler = new HD_TSKActiveController(TIHandler);
                                                   break;
                    case EG2001ActiveController:   HandlerProtocol = TWAC;
                                                   CurrHandler = new HD_EG2001ActiveController(TIHandler);
                                                   break;
                    case EG4080ActiveController:   HandlerProtocol = TWAC;
                                                   CurrHandler = new HD_EG4080ActiveController(TIHandler);
                                                   break;
                    case Rasco_SO3000_RS232:       HandlerProtocol = RS232;
                                                   CurrHandler = new HD_Rasco_SO3000_RS232(TIHandler);
                                                   break;
                    case Tesec_4380_RS232:         HandlerProtocol = RS232;
                                                   CurrHandler = new HD_Tesec_4380_RS232(TIHandler);
                                                   break;
                    case Rasco_SO2000_RS232:       HandlerProtocol = RS232;
                                                   CurrHandler = new HD_Rasco_SO2000_RS232(TIHandler);
                                                   break;
                    case Tesec_4170_RS232:         HandlerProtocol = RS232;
                                                   CurrHandler = new HD_Tesec_4170_RS232(TIHandler);
                                                   break;
                    case Pentamaster_PM60_RS232:   HandlerProtocol = RS232;
                                                   CurrHandler = new HD_Pentamaster_PM60_RS232(TIHandler);
                                                   break;
                    default:
                    HandlerProtocol = HIB;
                    fprintf(stdout, "Handler type %d is an UNKNOWN Handler type. HELP!\n", TIHandler);
                    break;
                }
            }
            else if (strstr(token, "TITestSite")) { 
                TITestSite = static_cast<TITestSiteType>(retval);
            }
            else if (strstr(token, "TITestArea")) { 
                if (elementmatch) {
                  TITestArea = static_cast<TITestAreaType>(retval);
                }
                else {
                  TITestArea = UnknownTestArea;
                }
                memset(TITestAreaString,0x00,sizeof(TITestAreaString));  
                if (value != NULL) 
                 {
                  strncpy(TITestAreaString, value,sizeof(TITestAreaString)-1);                   // Save string value
                 }
                else
                 {
                  value = "";                                                                  // Set value to blank to prevent dereference (Coverity) 
                  strncpy(TITestAreaString, value,sizeof(TITestAreaString)-1);                   // Save string value
                 }
                SetOperatorVariable("TITestAreaString", TITestAreaString, "autogenerated");   // in OperatorVariable 
                SetOperatorVariable(token, TITestAreaTypeStr(TITestArea), "autogenerated");   // and set ord indexed val to Unknown
            }
            else if (strstr(token, "TIDeviceType")) { 
                memset(TIDeviceType,0x00,sizeof(TIDeviceType));
                if (value != NULL)
                 {
                  strncpy(TIDeviceType, value,sizeof(TIDeviceType)-1);
                 }
                else
                 {
                  value = "";
                  strncpy(TIDeviceType, value,sizeof(TIDeviceType)-1);
                 }
            }
            else if (strstr(token, "TITestTemp")) { 
                memset(TITestTemp,0x00,sizeof(TITestTemp));
                if (value != NULL)
                 {
                  strncpy(TITestTemp, value,sizeof(TITestTemp)-1);
                 }
                else
                 {
                  value = "";
                  strncpy(TITestTemp, value,sizeof(TITestTemp)-1);
                 }

            }
            else if (strstr(token, "TITestType")) { 
                memset(TITestType,0x00,sizeof(TITestType));
               if (value != NULL)
                 {
                  strncpy(TITestType, value,sizeof(TITestType)-1);
                 }
                else
                 {
                  value = "";
                  strncpy(TITestType, value,sizeof(TITestType)-1);
                 }
            }
        } // for enum vars

        
        // Select device test temperature from those listed in test program
        // convert "Temp_XXX_Degrees_C" to int (N indicates negative)
        zstr temp = GetOperatorVariableValue("TITestTemp");
        if (!isnullstr(temp))
        {
          temp.skip(temp.find_first_of('_'));
          if ( *(++temp) == 'N') { *temp = '-'; }
          temp.trimtosize(temp.find_first_of('_'));
          if (ChkDigit(temp+1)) // returns number of chars that are NOT digits
           {   zstr menubuf;
                menubuf.reset();
                menubuf << "\nTITestTemp format is unparseable.\n"
                        << "Needs to be in format Temp_XXX_Degrees_C\n"
                        << "where XXX is a value, preceded by a character \"N\" for negative\n"
                        << "Hit <ENTER> when you understand\n";
                AskStrTimed(menubuf);
                TITestTempValue = BAD_TEST_TEMP;
            }
            else
            {    TITestTempValue = atoi(temp);
                SetOperatorVariable("TITestTempValue", temp, "autogenerated");
            }
        }
        
        // Set TesterProfileDeviceName
        
        if (strlen(TISMSDeviceName) > 4)
            strcpy(TesterProfileDeviceName, TISMSDeviceName);
        else
            strcpy(TesterProfileDeviceName, TIDeviceType);
    } // if ctype

    // Request TestWare Program Name for TW setups and log to TestWare
    token = "TWPROGNAME";
    if (!IsSetInLotInfo(token))
    {   
      if (ctype == ProgramLoad)
      {
        if (CurrHandler->IsTIProber())
        {
          value = AskStr("\n\n   Enter TestWare Program Name", "", 1, 30);
          SetOperatorVariable(token, value);
        }
        else
        {
          SetOperatorVariable(token, deviceprogram);
        }
      }
      else
      {
        SetOperatorVariable(token, TWProgramName);            // Restore from saved local variable
      }
    }
    memset(TWProgramName,0x00,sizeof(TWProgramName)); 
    strncpy(TWProgramName, GetOperatorVariableValue(token),sizeof(TWProgramName)-1);   // Save in local variable

    // Request CardType if not in lotinfo
    token = "TICardType";
    if (IsSetInLotInfo(token))
    {
      value = GetOperatorVariableValue(token); // get the default value if already set
    }
    else
    {  
      if (CurrHandler->IsTIProber())
      {
        value = AskStrAlphaNum("\n\n   Enter TICardType ", "", 1, 80);
        SetOperatorVariable(token, value);
      }
    }
    TICard = value;


    return funcrtn;
}



/*****************************************************************************
* *** GetLotData ***
*
*  DESCRIPTION:
*****************************************************************************/
void GetLotData()
{
    lotstarttime = time(NULL);            // Save lot start time
    const char *token = '\0';
    const char *value = '\0';

    // Request Operator Name for use in datalog reports
    token = "TIOperatorName";
    if (IsSetInLotInfo(token))
    {
      value = GetOperatorVariableValue(token); // get the default value if already set
    }
    else
    {   
        if (EmployeeNumberRequired)
        {    value = AskStrDigits("\n\n   Enter EMPLOYEE NUMBER between 4 and 8 digits",  "", 4, 8);
        }
        else
        {   value = AskStrAlphaNum("\n\n   Enter operator name (1-8 alphanums)", "", 1, 8);
        }
        SetOperatorVariable(token, value);
    }
    TIOperatorName = value;

    // Request the diffusion lot name.  eva must be called <TIFELot>.eva
    token = "TIFELot";
    if (IsSetInLotInfo(token))
    {
      value = GetOperatorVariableValue(token); // get the default value if already set
    }
    else
    {    
        value = AskStrAlphaNum("\n\n   Enter the diffusion lot number", "", 1, 25);
        SetOperatorVariable(token, value);
    }
    TIFELot = value;

    // Request SMS lot number for use in datalog reports
    token = "TISMS370Lot";
    if (IsSetInLotInfo(token))
    {
      value = GetOperatorVariableValue(token); // get the default value if already set
    }
    else
    {  
        value = AskStrAlphaNum("\n\n   Enter SMS370 lot number ", "", 7, 25);
        SetOperatorVariable(token, value);
    }
    TISMS370Lot = value;

    // Request UTT number for use in datalog reports
    token = "TIUTT";
    if (IsSetInLotInfo(token))
    {
      value = GetOperatorVariableValue(token); // get the default value if already set
    }
    else
    {
        value = AskStrDigits("\n\n   Enter UTT (enter 0 for probe or unknown UTT)", "", 1, 10);
        SetOperatorVariable(token, value);
    }
    TIUTT = atoi(value);
    SetOperatorVariable("TICurrPassUTT", value, "hide");

    // Request TIROMCode if needed
    token = "TIROMCode";
    if (EnvironmentCompare(token, "1"))
    {
      if (IsSetInLotInfo(token))
      {
        value = GetOperatorVariableValue(token); // get the default value if already set
      }
      else
      {    
        value = AskStrAlphaNum("\n\n   Enter ROM Code", "", 1, 32);
        SetOperatorVariable(token, value);
      }
    }
    if (IsSet(token))
    {
      SetOperatorVariable("TIROMCodeSet", "TRUE", "hide");
    }

    // Request TIDieName if needed
    token = "TIDieName";
    if (EnvironmentCompare(token, "1"))
    {
      if (IsSetInLotInfo(token))
      {    
        value = GetOperatorVariableValue(token); // get the default value if already set
      }
      else
      {
        value = AskStr("\n\n   Enter Die Name", "", 1, 32);
        SetOperatorVariable(token, value);
      }
    }
    if (IsSet(token))
    {
      SetOperatorVariable("TIDieNameSet", "TRUE", "hide");
    }

    // Request TIDesignRev if needed
    token = "TIDesignRev";
    if (EnvironmentCompare(token, "1"))
    {
      if (IsSetInLotInfo(token))
      {
        value = GetOperatorVariableValue(token); // get the default value if already set
      }
      else
      {
        value = AskStr("\n\n   Enter Design Rev", "", 1, 32);
        SetOperatorVariable(token, value);
      }
    }
    if (IsSet(token))
    {
      SetOperatorVariable("TIDesignRevSet", "TRUE", "hide");
    }

    token = "TISPCEnable";                          // Done just to switch case of the tag in lotinfo
    if (IsSetInLotInfo(token)) 
    {
      SetOperatorVariable(token, GetOperatorVariableValue(token));
    }

    token = "TIOutlierLimit";
    if (IsSetInLotInfo(token)) 
    {    TIOutlierLimit = atoi(GetOperatorVariableValue(token));
    }

    token = "TIHandlerSoakTime";
    if (IsSetInLotInfo(token)) 
    {    HandlerSoakTime = atoi(GetOperatorVariableValue(token));
    }

    token = "TITempGuardband";
    if (IsSetInLotInfo(token)) 
    {
      int hgb = atoi(GetOperatorVariableValue(token));
      if (hgb > MAXHANDLERTEMPGUARD)
      {
         cerr << "Attempt to set illegal Handler Guardband of " << hgb << " greater than max of "
              << MAXHANDLERTEMPGUARD << " in lotinfo. Using " << MAXHANDLERTEMPGUARD << ".\n";
         HandlerGuardBand = MAXHANDLERTEMPGUARD;
      }
      else
      {
        HandlerGuardBand = hgb;
      }
    }

    token = "TIProbeCard";
    if (IsSetInLotInfo(token)) 
    {    TIProbeCard = atoi(GetOperatorVariableValue(token));
    }


} // GetLotData



/*****************************************************************************
* *** GetOtherData ***
*
*  DESCRIPTION:
*****************************************************************************/
void GetOtherData()
{
    const char *token, *value;

    // Save TIProgramName
    token = "TIProgramName";
    SetOperatorVariable(token, programName, "hide");

    // Save TIDeviceProgram
    token = "TIDeviceProgram";
    SetOperatorVariable(token, deviceprogram, "autogenerated");

    // Request the Work Center
    token = "TIWorkCenter";
    if (IsSetInLotInfo(token))
    {
      value = GetOperatorVariableValue(token); // get the deault value if already set
    }
    else
    {   
        value = AskStrDigits("\n\n   Enter Work Center", "", 1, 4);
        SetOperatorVariable(token, value);
    }
    TIWorkCenter = atoi(value);

    // Request SMS device name to use in datalog reports
    token = "TISMSDeviceName";
    if (IsSetInLotInfo(token))
    {
      value = GetOperatorVariableValue(token); // get the default value if already set
    }
    else
    {
        value = AskStr("\n\n   Enter SMS Device Name from SMS traveler", "", 1, 30);
        SetOperatorVariable(token, value);
    }
    memset(TISMSDeviceName,0x00, sizeof(TISMSDeviceName));
    strncpy(TISMSDeviceName, value,sizeof(TISMSDeviceName)-1);

}






//-----------------------------------------------------------------------------
// Read config file to set values for operational parameters
void ReadSettings(const char* file_name)
{
#    if defined (DEBUG)
    DebugEnable = true;
#    endif
    CfgProfile cfg(file_name);
    if (DebugEnable && cfg.IsOpen()) { cerr << "Reading settings file " << file_name << endl; }
    cfg.SetSection("Debug");
    DebugEnable     = cfg.GetBool("Enable", DebugEnable);
    cfg.SetSection("EVXA");
    MAX_TEST_TIME    = cfg.Get("MAX_TEST_TIME", MAX_TEST_TIME);
    MAX_CONN_RETRIES= cfg.Get("MAX_CONN_RETRIES", MAX_CONN_RETRIES);
    CONN_RETRY_DELAY= cfg.Get("CONN_RETRY_DELAY", CONN_RETRY_DELAY);
    cfg.SetSection("General");
    EmployeeNumberRequired = cfg.GetBool("EmployeeNumberRequired", EmployeeNumberRequired);
    EIMOEETimeout    = cfg.Get("EIMOEETimeout", EIMOEETimeout);
    setSelectTimeout( cfg.Get("SelectTimeout", SELECT_TIMEOUT_DFLT));
    SnapShotEnable     = cfg.GetBool("SnapShotEnable", SnapShotEnable);
}


//---- TestObjects class functions ---------------------------
TesterObjectsStruct::TesterObjectsStruct() : Tester(NULL), cxnPtr(NULL),
    Program(NULL), statePtr(NULL), evxioPtr(NULL)
{
        HandlerInitializationComplete = FALSE;
        OnLoadExecutionStarted = FALSE;
        TIStandardInitializationComplete = FALSE;
        TestProgramExternalUnloadInitiated = FALSE;
        TestProgramLoad100Percent = FALSE;
        TestProgramLoadComplete = FALSE;
        TestProgramLoadInitiated = FALSE;
}



TesterObjectsStruct::~TesterObjectsStruct()
{
    deleteTesterObjects();
}
//-----------------------------------------------------------------------------
/*CreateTesterObjects creates the pointers necessary to communicate with the 
  tester.
 */
boolean TesterObjectsStruct::createTesterObjects(const char *tester_name, int head)
{    int32 timeout = EVXA_TIMEOUT;
    //Try to connect to tester, waiting between retries.
    int retries;
    for ( retries = 0; retries < MAX_CONN_RETRIES; s_sleep(CONN_RETRY_DELAY), retries++)
    {
        deleteTesterObjects();

        Tester = new TesterConnection(tester_name, timeout);

        TestProgramLoadInitiated = FALSE;

        if (Tester->getStatus() != EVXA::OK) {
            fprintf(stderr, "RETRYING TesterConnection constructor: %s\n", EV_NS(Tester->getStatusBuffer()));
            continue;
        }
        cxnPtr = new TestheadConnection(tester_name, head, timeout);
        if (cxnPtr->getStatus() !=  EVXA::OK) {
            fprintf(stderr, "RETRYING in TestheadConnection constructor:%s\n%s\n", EV_NS(cxnPtr->getStatusBuffer()), tester_name);
            continue;
        }
        Program = new ProgramControl(*cxnPtr);
        if (Program->getStatus() !=  EVXA::OK) {
            fprintf(stderr, "RETRYING in ProgramControl constructor:%s\n", EV_NS(Program->getStatusBuffer()));
            continue;
        }
        statePtr = new BasicStateNotification(*cxnPtr);
        if (statePtr->getStatus() !=  EVXA::OK) {
            fprintf(stderr, "RETRYING in statePtr constructor:%s\n", EV_NS(Program->getStatusBuffer()));
            continue;
        }

        TestProgramLoadComplete = FALSE;
        TestProgramLoad100Percent = FALSE;
        HandlerInitializationComplete = FALSE;
        TIStandardInitializationComplete = FALSE;
        OnLoadExecutionStarted = FALSE;
        TIFusionTesterType = GetFusionTesterType();
        return TRUE;
    }
    fprintf(stderr, "ERROR : FAILED to  connect to tester after %d tries.\n", retries);
    fprintf(stderr, "Tester Processes are probably not running. Try restart_tester.");
    return FALSE;
}


//-----------------------------------------------------------------------------
/* DeleteTesterObjects is called when a connection is broken. 
*/
void TesterObjectsStruct::deleteTesterObjects()
{
    if (evxioPtr)
    {    delete evxioPtr;
        evxioPtr = NULL;
    }
    if (statePtr)
    {    delete statePtr;
        statePtr = NULL;
    }
    if (Program)
    {    delete Program;
        Program = NULL;
    }
    if (cxnPtr)
    {    delete cxnPtr;
        cxnPtr = NULL;
    }
    if (Tester)
    {    delete Tester;
        Tester = NULL;
    }
}
//---------------------------------------------------------------------
/* State Change handler. Put here because it needs to be called in more
than one place. 
*/
boolean CheckStateNotifications(int stateSockId, fd_set &read_fd, int &fd_handled)
  {
    boolean status;

    if (FD_ISSET(stateSockId, &read_fd)) {//handle requests for state notifications.
      fd_handled = 1;
      EVXAStatus rtncode;
      TesterObjects.statePtr->clearStatus();
      TesterObjects.Program->clearStatus();
      TesterObjects.cxnPtr->clearStatus();
      if ((rtncode = TesterObjects.statePtr->respond(stateSockId)) != EVXA::OK) {
        status = FALSE;
        const char *errbuf = TesterObjects.statePtr->getStatusBuffer();
        if (TesterObjects.Program->isProgramLoaded())
        {
          EVXA_ChkError("isProgramLoaded in CheckStateNotifications");
          LogError("respond error : %d : %s", rtncode, errbuf);
        }
        else
        {
          EVXA_ChkError("isProgramLoaded in CheckStateNotifications");
          fprintf(stdout, "ERROR state respond: %s\n", errbuf);
          LogError("Lost Tester Connection %d : %s", rtncode, errbuf);
          DeleteAndExit(FAILURE_EXIT, "Lost Tester Connection");
        }
        TesterObjects.statePtr->clearStatus();
      } 
      else { status = TRUE; }
    }
    else { 
      fd_handled = 0; 
      status = FALSE;
    }
    return status;
  }

int check_select(fd_set &read_fd, int &fd_handled, int &stateSockId )
{
  struct timeval to;
  if (TesterObjects.statePtr != NULL)
  {
    fd_handled=0;
    stateSockId = TesterObjects.statePtr->getSocketId();
    if (!EVXA_ChkError(TesterObjects.statePtr->getStatus(),"getSocketId")) { TesterObjects.statePtr->clearStatus(); }
    FD_ZERO(&read_fd);
    FD_SET(fileno(stdin), &read_fd);           //add input to select
    FD_SET(stateSockId, &read_fd);             //add state notifications to select
    int num_fds = stateSockId+1;               //reduced from evxioSockId+1 when evxio code removed
    if ( select_timeout != NULL ) {
       memcpy (&to, select_timeout, sizeof(to));
       int num_ready = select(num_fds, &read_fd, (fd_set *)NULL, (fd_set*)NULL, &to);
       return num_ready;
    }
    else {
       int num_ready = select(num_fds, &read_fd, (fd_set *)NULL, (fd_set*)NULL, select_timeout);
       return num_ready;
    }
  }
  return 0;
}

/* Here's the main serverloop.  The select only cares about a few
inputs.  It cares about user input (stdin), state notifications, 
evxio messages, and evxio error stream.  Put these file descriptors in 
the select and wait for something to happen.
Return 0 to break from serverLoop.
*/
int main_serverLoop()
{
    fd_set read_fd;
    int fd_handled;

    int stateSockId= 0;
   
      int num_ready = check_select(read_fd, fd_handled, stateSockId);
      if (num_ready  < 0) {
          fprintf(stderr, "main_serverLoop select failed with errno %d\n", errno);
      }
      else {
          if (CheckStateNotifications(stateSockId, read_fd, fd_handled)) { return 1; }   // If we handle a StateNotification, return

          if (TesterObjects.TIStandardInitializationComplete)
          {
            ReadPendingNotifications();
            if (CheckEIMOEETimer.elapsed() > EIMOEETimeout) 
            {
              if (!TestInProgress)                                       // Should we check for any EIM OEE events?
              {
                if (!GetEIMTesterProfileEvents())
                {
                  if (PreviousHandlerTimeoutEvent != DummyEvent00)    // If we have a HandlerTimeout event active, check for SPC fail
                  {
                        HandlerTimedOut(TRUE);
                  }
                }
              }
              if (CheckForLotInfo() >= 1) { ProcessLotInfo(); }
              DoAutoRescreen();
              CheckEIMOEETimer.start();
              CheckEIMOEEHeartBeatTimer.start();
            }
            else if ((CheckEIMOEEHeartBeatTimer.elapsed() > HEARTBEATTIMEOUT) && TesterObjects.HandlerInitializationComplete)
            {
              HandlerSet("@SPOEE");
              WaitForProgramExecutionComplete(50);
              ms_sleep (10);
              GetEIMTesterProfileEvents();
              HandlerSet("@STOEE");
              CheckEIMOEEHeartBeatTimer.start();

              // If test time is long, log it
              if (TestInProgress && TestInProgressTimer.elapsed() > MAX_TEST_TIME) 
                {
                  LogError("LONG DUT TEST TIME %f", TestInProgressTimer.elapsed_s());
                  fprintf(stdout, "WARNING : LONG DUT TEST TIME %fs\n", TestInProgressTimer.elapsed_s());
                }
            } // heart beat
          }

          if (FD_ISSET(fileno(stdin), &read_fd) && (!fd_handled))      
          {
            if (TesterObjects.TIStandardInitializationComplete)
            {
              HandlerSet("@SP");
              fd_handled = 1;
              ReadPendingNotifications();       // Handle requests from stdin only after all StateNotifications cleared.
              if (TestInProgress)               // If menu requested while program running, wait for test to finish, then 
              {                                 // go back into select loop to handle any EndOfTest state notifications
                fprintf(stdout, "Waiting for DUT test to finish....\n");
                WaitForProgramExecutionComplete(100);
              }
              else                                                     // Only after all StateNotifications handled and end of DUT test
              {
                HandlerSet("@TE");
                handleStdIn();
              }
            } // fd set & TIStandardInitializationComplete
            else
            {
              char buf[BUFSIZ] = "";
              read(fileno(stdin), buf, BUFSIZ);
              fprintf(stdout, "Waiting for Program Load to complete....No Menu Allowed\n");
            }
          }



      }
  
      // call selectBreak if no fd was handled
    //  if (fd_handled == 0)  handleSelectBreak();
  
      return 1;
}
    


//---------------------------------------------------------------------
/* This routine is used to setup the server loop.  In it is the controls 
to exit out of the loop and the program.
*/
void serverLoop()
{
    int mainLoop = 1;
    fprintf(stdout, "Hit start test on handler or prober, or a Return for menu\n");
    
    CheckEIMOEETimer.start();
    CheckEIMOEEHeartBeatTimer.start();
    
    while(mainLoop == 1) { // This is to allow reconnects if needed
        selectLoop = 1;
        while((selectLoop == 1) && (exitServerLoop == 0)) { // This is to go back to select loop after select is handled.
            selectLoop = main_serverLoop();
        }
        if (testerReconnect == 1)                          //try to reconnect to tester
        {
            boolean saveloadstatus = TesterObjects.TestProgramLoadComplete;
            boolean saveinitstatus = TesterObjects.TIStandardInitializationComplete;
            boolean saveloadstart  = TesterObjects.TestProgramLoadInitiated;
            testerReconnect = 0;
            exitServerLoop = 0;
            fprintf(stderr, "serverLoop trying to reconnect\n");
            TesterObjects.deleteTesterObjects();
            if (TesterObjects.createTesterObjects(TesterName, headnumber))
            {
                fprintf(stdout, "reconnect successful\n");
                TesterObjects.TestProgramLoadComplete = TRUE;
            }
            else {
                fprintf(stdout, "reconnect unsuccessful, exiting\n");
                mainLoop = 0;
            }  
            TesterObjects.TestProgramLoadComplete = saveloadstatus;
            TesterObjects.TIStandardInitializationComplete = saveinitstatus;
            TesterObjects.TestProgramLoadInitiated = saveloadstart;
        }
        else // quit server and exit program.
            mainLoop = 0;
    }
}


//---------------------------------------------------------------------
// Clean up before quitting program. All exits should be via this function.
void DeleteAndExit(int exittype, const char* profilestr)
{
    char exitmsg[DFLT_BUF_SIZE];
    memset(exitmsg,0x00,sizeof(exitmsg));
    strncpy(exitmsg, profilestr,sizeof(exitmsg)-1);

    boolean envstatus;
    if (exittype == REMOTE_EXIT) {
        if (!CheckIfProgramLoaded())
        {
          envstatus = TRUE;
          exittype = SUCCESS_EXIT;
          SaveCurrentProgramInfo();
        }
        else
        {
          envstatus = FALSE;
          exittype = FAILURE_EXIT;
        }
    }
    else if (TesterObjects.TestProgramLoadComplete)                    // Fully loaded
    {
      if (CheckIfProgramLoaded()) 
      {
        cout << "\n\n\n\nATTEMPTING TO UNLOAD PROGRAM.......\n\n\n\n";
        EVXAStatus unloadstatus = TesterObjects.Program->unload(EVXA::WAIT);
        envstatus = EVXA_ChkError(unloadstatus, "unload");
        if (envstatus)
        {
          cout << "UNLOAD SUCESSFUL\n";
          sprintf(exitmsg, "%s UnldOK", profilestr);
          SaveCurrentProgramInfo();
        }
        else
        {
          cout << "UNLOAD FAILED!!\n";
          exittype = FAILURE_EXIT;
          sprintf(exitmsg, "%s UnldFL:st=%d", profilestr, unloadstatus);
        }
      }
      else                               // Program got loaded, but it is not now, so it died
      { 
        envstatus = FALSE; 
        exittype = FAILURE_EXIT;
        sprintf(exitmsg, "%s LoadedProgDied", profilestr);
      }
    }
    else if (TesterObjects.TestProgramLoadInitiated)                // Load started but not done yet
    {
      cout << "\n\n\n\nATTEMPTING TO ABORT LOAD.......\n\n\n\n";
      EVXAStatus abortstatus = TesterObjects.Program->abortLoad();
      envstatus = EVXA_ChkError(abortstatus, "Abort OBJ Load");
      if (envstatus)
      {
        cout << "ABORT SUCESSFUL\n";
        sprintf(exitmsg, "%s AbrtOK", profilestr);
      }
      else
      {
        cout << "ABORT FAILED!!\n";
        sprintf(exitmsg, "%s AbrtFL:st=%d", profilestr, abortstatus);
      }
    }
    else {
        envstatus = TRUE;
        cout << "No program loaded. Exiting tpfusion." << endl;
    }
    StopDataViewer();
    system("/u/TI_apps/enVision/stdprogram/killalloptools");
    TPTIFileName lotinfofilepath(TILotInfoFile);
    DeleteLotInfoFile(lotinfofilepath);
    if (!envstatus) {
      PrintBanner("CRASH LOGGED");
      TesterProfile(exitmsg, PROGRAM_CRASH_BEGIN);
      TesterProfile(exitmsg, PROGRAM_CRASH_END);
      TIpstack();                                  // stack trace to screen
      if (SnapShotEnable) { CheckEnVision(TRUE, TRUE); } // make a snap-shot of enVision processes
    }
    TesterProfile(exitmsg, PROGRAM_END);
    TesterObjects.deleteTesterObjects();
    LaunchPopUpManager();
    exit(exittype);
}


//---------------------------------------------------------------------
// Set the select() function timeout for the main_serverLoop function. 
// -1 will set to NULL (no timeout).
// 0 is a non-blocking select with no wait
//
void    setSelectTimeout(long ms_timeout)
{
    if (ms_timeout != SELECT_TIMEOUT_NONE && ms_timeout >= 0) // redundant checking in case someone decides SELECT_TIMEOUT_NONE should be other than -1
    {    
        select_timeout_instance = msec_to_timeval(ms_timeout);
        select_timeout = &select_timeout_instance;
    }
    else
    {    select_timeout = NULL;
    }
}

void    clearSelectTimeout()
{
    setSelectTimeout(SELECT_TIMEOUT_NONE);
}
