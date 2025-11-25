
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIHandler.cxx                
        VERSION NO.     : 2.375
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 10/17/12 18:35:35
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIHandler.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIHandler.cxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.0     04/27/00    First SCCS release of Fusion stdprog ***/
/***   dvo  1.1     04/27/00    Change name to TIHandler             ***/
/***   dvo  1.2     04/27/00    Unique name for SCCS string var      ***/
/***   msh  1.3     06/15/00    Fixes for 10.4.1 compatibility       ***/
/***   dvo  1.4     06/15/00    Change DeltaFlex_Serial to TIHandler ***/
/***                            in new code                          ***/
/***   dvo  1.5     07/25/00    Move include tmglobals to bottom of  ***/
/***                            list so it picks up #define VX250    ***/
/***   dvo  1.6     10/07/00    Final major changes from LTX         ***/
/***   dvo  1.7     10/07/00    Options.hxx is called in P849_Seial, ***/
/***                            so delete the separate include here  ***/
/***   dvo  1.8     10/08/00    Change default port to PH            ***/
/***   dvo  1.9     12/19/00    Change LogMsg to TI standard output  ***/
/***   dvo  1.10    12/19/00    Add TIFileIO.hxx                     ***/
/***   dvo  1.11    12/19/00    Add mode argument to WriteTIFile     ***/
/***   dvo  1.12    12/21/00    Log to handlercommfails; eliminate   ***/
/***                            polling after init, start poll after ***/
/***                            program load complete                ***/
/***   dvo  1.13    01/04/01    Update LogMsg for date, time strings ***/
/***   dvo  1.14    01/07/01    Output comm fails to handlercommfail ***/
/***                            file, eliminate use of PutStr (which ***/
/***                            was hanging on writeln), eliminate   ***/
/***                            PopMessageWindow                     ***/
/***   dvo  1.15    01/14/00    Fix &d to %d in str handling         ***/
/***   dvo  1.16    01/15/01    Get max sites from program so loop   ***/
/***                            will work (oops)                     ***/
/***   dvo  1.17    01/15/01    Eliminate a lot of the LogMsg calls; ***/
/***                            move handler restart log into        ***/
/***                            QueryHandler; change TestStart to    ***/
/***                            WAIT from NO_WAIT to enforce correct ***/
/***                            order of events                      ***/
/***   dvo  1.18    01/15/01    Eliminate more LogMsg calls;         ***/
/***                            eliminate conditional on printing    ***/
/***                            output; eliminate Reset code that    ***/
/***                            could disable handler polling        ***/
/***   dvo  1.19    01/15/01    Eliminate one more LogMsg call       ***/
/***   dvo  1.20    01/16/01    Add back in LogMsg for StartTest and ***/
/***                            DoBinning; add support for EndofUnit ***/
/***                            (@EOU) EIM/LoadFusion messaging      ***/
/***   dvo  1.21    01/29/01    Remove ERROR banner from datalog     ***/
/***   dvo  1.22    03/16/01    Replace OneShot timer with ms_sleep  ***/
/***                            because OneShot errors create hangs; ***/
/***                            Log BinningIncomplete, don't retry;  ***/
/***                            Log manual StartTests                ***/
/***   dvo  1.23    03/16/01    Add more information to some log msgs***/
/***   dvo  1.24    03/29/01    Eliminate OneShotTimer               ***/
/***   dvo  1.25    03/29/01    Better mesages in CheckHandlerLink,  ***/
/***   dvo  1.26    03/29/01    Eliminate all DEBUG_TEST_SIM code,   ***/
/***                            Better message for interrupted       ***/
/***                            binning and wrong timer, Eliminate   ***/
/***                            unused code for TimeIdPostBinDelay   ***/
/***                            Modify P849 timeouts to 10s (from 1s)***/
/***   dvo  1.27    03/29/01    Add ManualStartTest to prevent user  ***/
/***                            manual start from starting polling   ***/
/***   dvo  1.28    03/29/01    Add feature to allow menu to force   ***/
/***                            full reset of Poll timer             ***/
/***   dvo  1.29    03/29/01    Remove unit line output, it's in     ***/
/***                            LoadFusion wrapper now,              ***/
/***                            Slow down cycle in CheckLink loop    ***/
/***   dvo  1.30    03/29/01    Fix compile bug in new code          ***/
/***   dvo  1.31    03/30/01    Move LogMsg to TIFileIO.hxx          ***/
/***   dvo  1.32    03/30/01    Add LogMsg back, call LogHandlerMsg  ***/
/***   dvo  1.33    03/30/01    Reset ManualStartTest for every unit ***/
/***   dvo  1.34    03/30/01    Restore original LogMsg              ***/
/***   dvo  1.35    03/30/01    Move some includes to P849_Serial    ***/
/***   dvo  1.36    03/30/01    Check for P849.IsError before trying ***/
/***                            to read error string, move all this  ***/
/***                            into LogError                        ***/
/***   dvo  1.37    03/30/01    Reduce comm timeout to 1 second      ***/
/***   dvo  1.38    04/03/01    Add TestComplete output for debug    ***/
/***   dvo  1.39    04/03/01    Add bogus assignments to eliminate   ***/
/***                            R10.8 error messages, Collect P/F    ***/
/***                            data by unit                         ***/
/***   dvo  1.40    04/04/01    Monitor start success because it     ***/
/***                            sometimes gets missed                ***/
/***   dvo  1.41    04/05/01    Check EVXA status on missed starts   ***/
/***                            and log it                           ***/
/***   dvo  1.42    05/16/01    Many changes related to implementing ***/
/***                            TWAC. This rev gets ready. Creates an***/
/***                            interface to get HandlerType from the***/
/***                            program, moves the TI ordinal decs   ***/
/***                            and associated text lists to external***/
/***                            hxx files, changes the HandlerType to***/
/***                            TI standard naming convention.       ***/
/***   dvo  1.43    05/16/01    Added in new TWAC functionality      ***/
/***   dvo  1.44    05/17/01    Added all TWAC responses             ***/
/***   dvo  1.45    05/17/01    Fix instatiation of TWACProber       ***/
/***   dvo  1.46    05/17/01    Make calls to TestWare functions     ***/
/***   dvo  1.47    05/18/01    First round of debugging on hardware ***/
/***   dvo  1.48    05/18/01    Fix bug (missing ';') in TE message  ***/
/***   dvo  1.49    05/18/01    Fix bug in TE message a different way***/
/***   dvo  1.50    05/18/01    Many more small bug fixes from debug ***/
/***   dvo  1.51    05/18/01    More bug fixes from debug sessions   ***/
/***   dvo  1.52    05/22/01    Add ACK for EndOfWafer               ***/
/***   dvo  1.53    05/23/01    Get TWAC break to menu working.      ***/
/***   dvo  1.54    05/30/01    Add support for TWAC Recv to return  ***/
/***                            0 (FAIL), 1 (DATA) or 2 (NO DATA)    ***/
/***   dvo  1.55    05/31/01    Clean up R10.8 compile issues; change***/
/***                            SITE= message to include actual site ***/
/***   dvo  1.56    06/01/01    More fixes to Read returning no data ***/
/***   dvo  1.57    06/01/01    Fix compile error in change          ***/
/***   dvo  1.58    06/01/01    Better error checking on TW pipes    ***/
/***   dvo  1.59    06/01/01    More TestWare comm fixes             ***/
/***   dvo  1.60    06/05/01    Begin putting in AutoZ               ***/
/***   dvo  1.61    06/05/01    Add DeltaSummit                      ***/
/***   dvo  1.62    06/05/01    Remove Summit from CA/CV capable list***/
/***   dvo  1.63    06/05/01    Put temporary TWAC Return debug msg  ***/
/***                            inside 'if' for TWAC                 ***/
/***   dvo  1.64    06/06/01    Handle Summit bug returning a "0" for***/
/***                            no parts in socket (should be NULL)  ***/
/***   dvo  1.65    06/06/01    Modify Summit bug fix to deal with   ***/
/***                            timeouts                             ***/
/***   dvo  1.66    08/03/01    Move handler timer start code out of ***/
/***                            DoBinning into EndOfTest; make most  ***/
/***                            HandlerType conditionals switch/case ***/
/***   dvo  1.67    08/11/01    Add structs for Profile times, code  ***/
/***                            all TesterProfile time accumulators, ***/
/***                            switch to using the standard OEE     ***/
/***                            event types from TITypes.hxx, replace***/
/***                            the NotifyEvent with TesterProfile.  ***/
/***                            Other fixes:                         ***/
/***                              - Moved SetPollingTime(0) to as    ***/
/***                                soon as we know we have parts    ***/
/***                              - Add InitSiteVariables to allow   ***/
/***                                EIM handler test site values to  ***/
/***                                be read at EndLoadProgram or at  ***/
/***                                ExtIntfInit if program loaded    ***/
/***  dvo   1.68    08/12/01    Modify BuildDateTimeString to pass   ***/
/***                            in the time; add PendingOEEMessages  ***/
/***                            buffer and update TesterProfile      ***/
/***                            routines to write the buffer         ***/
/***  dvo   1.69    08/12/01    Build pending OEE messages           ***/
/***  dvo   1.70    08/19/01    Add TESTING_END for ProductionMenu   ***/
/***                            interrupt; Initialize HandlerQuery   ***/
/***                            response string before using; fix    ***/
/***                            format errors in OEE Code 19 string  ***/
/***  dvo   1.71    08/19/01    Get TESTING_BEGIN right for recovery ***/
/***                            for HandlerTimeout after OpMenu;     ***/
/***                            Manage various accumulators with     ***/
/***                            ProfileCountingEnabled variable      ***/
/***  dvo   1.72    08/19/01    Correct error check on all "program" ***/
/***                            calls; Add CheckLinkNoWait to send   ***/
/***                            first ENQ at load time; Put in new   ***/
/***                            Test loop from Michael, more robust; ***/
/***                            add @SWP and @SWT (EVXA Start/Stop   ***/
/***                            polling commands) to interface       ***/
/***  dvo   1.73    08/19/01    Add EndOfUnitBuffer to work on syncup***/
/***                            of screen data, but not working yet; ***/
/***                            Remove many LogMsg statements;       ***/
/***                            Eliminate unneeded SWP/SWT EVXA code;***/
/***                            Disable polling during handler comm  ***/
/***                            initiated from EVXA                  ***/
/***  dvo   1.74    08/23/01    Eliminate more unneeded LogMsg calls ***/
/***  dvo   1.75    08/30/01    Add AutoZ support and write out      ***/
/***                            WaferID, X, and Y coordinates        ***/
/***  dvo   1.76    08/30/01    Add GetTesterSublot                  ***/
/***  dvo   1.77    08/30/01    Fix GetTesterSublot                  ***/
/***  dvo   1.78    09/04/01    Put deletes of new variables for X/Y ***/
/***                            into destructor                      ***/
/***  dvo   1.79    09/04/01    Allocate memory for x/yoffset vars   ***/
/***  dvo   1.80    09/05/01    Rework the handler loop code again,  ***/
/***                            the previous version had an infinite ***/
/***                            loop that happened on recovery from  ***/
/***                            an EVXA error                        ***/
/***  dvo   1.81    09/12/01    Eliminate TWAC debug messages; add   ***/
/***                            TWACZTest and debug; fix several TWAC***/
/***                            ZSetup related bugs                  ***/
/***  dvo   1.82    09/12/01    Debug of AutoZ completed; Fix test   ***/
/***                            loop again; Remove many debug logs;  ***/
/***                            Reduce frequency of TestWare wait log***/
/***  dvo   1.83    09/13/01    Add support for FT TestWare interface***/
/***  dvo   1.84    10/02/01    Implement all TestWare S messages;   ***/
/***                            Implement basic TestWare for FT;     ***/
/***                            Print out correct TestType, SoftBin; ***/
/***                            Get TWAC setup for 2-head support;   ***/
/***                            Add "Q" and "O" TestWare setup msgs  ***/
/***  dvo   1.85    10/03/01    Implement TestTimeProfile            ***/
/***  dvo   1.86    10/03/01    Fix TestWareCheck calls (need parens)***/
/***  dvo   1.87    10/04/01    Debug TestTimeProfile; add           ***/
/***                            EndOfUnitStringReady                 ***/
/***  dvo   1.88    10/12/01    Add DataViewer output from ZTest     ***/
/***  dvo   1.89    10/21/01    Change Yokogawa to HS2000            ***/
/***  dvo   1.90    10/25/01    Remove all config file support       ***/
/***  dvo   1.91    10/25/01    Change "start" function to return and***/
/***                            start a TestStart countdown timer;   ***/
/***                            select 0ms PostBinDelay for all but  ***/
/***                            RS232 handlers                       ***/
/***  dvo   1.92    10/25/01    Finally finish debug of screen output***/
/***  dvo   1.93    11/01/01    Send CLEAR_TW_ERROR S message is a   ***/
/***                            TestWare error condition detected;   ***/
/***                            Correct TestOEE "GP=" time for multi-***/
/***                            site testing.                        ***/
/***  dvo   1.94    11/06/01    Change all strings of 10 char to 20  ***/
/***                            to prevent overflow                  ***/
/***  dvo   1.95    11/12/01    Fix TestWareComm return on result 2  ***/
/***  dvo   1.96    11/25/01    Put in TestWare state monitor to     ***/
/***                            prevent out-of-sequence messages;    ***/
/***                            remove TW_CLEAR_ERROR S message kluge***/
/***  dvo   1.97    11/25/01    Remove shutdown log points           ***/
/***  dvo   1.98    12/31/01    Switch from CheckLinkNoWait to       ***/
/***                            WaitLinkAck for RS232 handlers; Move ***/
/***                            initialization of TestWare variables ***/
/***                            into InitTestWareVariables function; ***/
/***                            Add new ExtIntfSendCommand option CHL***/
/***                            to allow EVXA to check handler link  ***/
/***  dvo   1.99    12/31/01    Modify EndLoadTestProg code to not   ***/
/***                            call PollSites (so that QuerySites   ***/
/***                            cannot get called). It now attempts  ***/
/***                            to establish the handler link, inits ***/
/***                            the timer once, then deletes it.     ***/
/***                            Also fixed the polling control in the***/
/***                            ExtIntf handler communications code. ***/
/***  dvo   1.100   01/03/02    Convert TestWare TESTTIME to us      ***/
/***  dvo   1.101   01/30/02    Add capability to convert TestWare   ***/
/***                            value strings to all upper case and  ***/
/***                            convert LOTTYPE, TESTER_TYPE,        ***/
/***                            TEMP_TYPE to upper case; add debug   ***/
/***                            output for crashing problem          ***/
/***  dvo   1.102   01/30/02    Add support for TWPDL output         ***/
/***  dvo   1.103   01/30/02    Do EVXA check on GetBinName calls    ***/
/***  dvo   1.104   02/01/02    Stop doing GetBinName til bug fixed  ***/
/***  dvo   1.105   02/04/02    Add EV_NS to program-> char* calls   ***/
/***  dvo   1.106   02/11/02    Put back in GetBinName calls; Add    ***/
/***                            new information to TWAC INFO message ***/
/***                            and update TWAC BOW processor to     ***/
/***                            handle old and new BOW message; Add  ***/
/***                            support for TIProberOvertravel from  ***/
/***                            lotinfo file; Add support for new    ***/
/***                            STDSOFT and CANTIBUMP probe card     ***/
/***                            types; Add WAIT and remove 10s hard  ***/
/***                            coded wait in ZTest; Eliminate ZTest ***/
/***                            divide-by-zero error on failure of   ***/
/***                            GetTestProgramExpression.            ***/
/***                            NOTE: THIS REQUIRES R10.8.3.104 UP   ***/
/***  dvo   1.107   02/12/02    Put in workaround for extra info in  ***/
/***                            SoftBin strings (Pass/Fail/Alarm) in ***/
/***                            GetSoftBinName                       ***/
/***  dvo   1.108   02/16/02    Turn polling back on in QuerySites   ***/
/***                            if TWAC response is not a unit ready;***/
/***                            Log all TWAC requests for debug;     ***/
/***                            Correct pass/fail pin handling in    ***/
/***                            TWACZTest                            ***/
/***  dvo   1.109   02/19/02    Remove the ZTest minimum 10 pin pass ***/
/***                            for first touch                      ***/
/***  dvo   1.110   02/25/02    Fixes for TWAC processing identified ***/
/***                            by Willie Benitez                    ***/
/***  dvo   1.111   02/27/02    Remainder of changes from EBT debug  ***/
/***                            by Willie Benitez                    ***/
/***  wbb   1.112   03/26/02    added TWAC-ReferenceVector support   ***/
/***  dvo   1.113   03/26/02    re-wrote TWACStartOfWafer            ***/
/***  dvo   1.114   03/31/02    Fix Bin 1 bug in GetSoftBinName      ***/
/***  dvo   1.115   04/01/02    Fix Code19 TesterProfile errors      ***/
/***  msh   1.116   04/01/02    Fix PendingOEEMessages SEGV - the    ***/
/***                            buffer was appended to w/o any check ***/
/***                            for it's length.                     ***/
/***                            Make PendingOEEMessages a zstr that  ***/
/***                            can grow as needed.                  ***/
/***                            Replaced strcpy(<buf>, "\0") with    ***/
/***                            *<buf> = '\0'                        ***/
/***                            Make AddOEECode19 call AddOEECode    ***/
/***                            rather than duplicate the code for   ***/
/***                            writing to PendingOEEMessages.       ***/
/***                            Added warning and error to indicate  ***/
/***                            that the buffer is growing too large.***/
/***                            The warning is printed if the buffer ***/
/***                            exceeds PENDING_OEE_MSG_WARN_SIZE.   ***/
/***                            It is to aid in finding why the OEE  ***/
/***                            command was not coming often enough. ***/
/***                            The buffer is written to a file and  ***/
/***                            flushed if it exceeds the length of  ***/
/***                            PENDING_OEE_MSGS_MAX_SIZE.           ***/
/***                            Deleted unused constants.            ***/
/***  dvo   1.117   04/02/02    Fix strtok bugs in TWACStartOfWafer  ***/
/***  dvo   1.118   04/10/02    Debug MT9308 interface               ***/
/***  dvo   1.119   04/23/02    Fix ROT error in parsing BOW         ***/
/***  wbb   1.120   04/23/02    Fix bug with strtok parsing BOW      ***/
/***  dvo   1.121   04/28/02    One more cleanup fix to strtok BOW   ***/
/***  dvo   1.122   04/28/02    Verify SoftBinName is non-Null string***/
/***                            and truncate long DeviceProgram names***/
/***                            to 28 to avoid Tdcode errors         ***/
/***  dvo   1.123   04/28/02    Switch to sprintf for PendingOEECode ***/
/***  dvo   1.124   05/03/02    Change str declarations to {'\0'}    ***/
/***  dvo   1.125   05/08/02    Remove LogMsg for ExtIntf call       ***/
/***  dvo   1.126   05/10/02    Fixes for CA/CV to prevent CA/CV fail***/
/***                            from generating error conditions;    ***/
/***                            Retry HandlerVerify 1 time on fail;  ***/
/***                            Don't send D message for empty PDL;  ***/
/***                            Add HandlerID and HandlerSWRev to log***/
/***  dvo   1.127   05/11/02    Switch to EndOfUnitBuffer for EVXA   ***/
/***                            i/o; Put delay between Delta BINs    ***/
/***                            for multisite; Lots of cleanup of    ***/
/***                            CA, CV, and Msg code;                ***/
/***                            More debug work on dual-site "CV"    ***/
/***                            hangup.                              ***/
/***  dvo   1.128   05/20/02    Do InitTestWareVariables and         ***/
/***                            InitSiteVariables at NEWLOT          ***/
/***  dvo   1.129   05/22/02    Concatenate (strcat) new OEE messages***/
/***                            to PendingOEEMessages, rather than   ***/
/***                            overwrite (bug in 1.116 changes)     ***/
/***  dvo   1.130   05/23/02    Add IsBlankStr, use to prevent TW log***/
/***                            of blank values                      ***/
/***  dvo   1.131   05/24/02    Change TW order of UNIT=/SITE=       ***/
/***  dvo   1.132   05/24/02    Increase TYPSTRLEN to 256            ***/
/***  dvo   1.133   05/24/02    Add TTYPE to S message               ***/
/***  dvo   1.134   05/24/02    Fix LogError that should have been   ***/
/***                            LogMsg                               ***/
/***  dvo   1.135   05/27/02    Add support for reading BinCounters  ***/
/***  dvo   1.136   06/10/02    Move Handler information get to "ST" ***/
/***  dvo   1.137   06/10/02    Add space after Handler SWRev in Log ***/
/***  dvo   1.138   06/10/02    Set EndOfUnitStringReady FALSE when  ***/
/***                            buffer is cleared in "EOU" process   ***/
/***  dvo   1.139   06/13/02    Delete ReadTesterBinCounters         ***/
/***  wbb   1.140   06/14/02    Send Real pins to ZPINS for AutoZ    ***/
/***  dvo   1.141   06/14/02    Put back in TWACZDone                ***/
/***  wbb   1.142   06/18/02    Add fail pin display to TWACZDone    ***/
/***  wbb   1.143   06/24/02    Fix bug in  new TWACZDone code       ***/
/***  wbb   1.144   06/25/02    Make one column for pins/TC for AutoZ***/
/***  wbb   1.145   06/25/02    replace strcpy with sprintf when     ***/
/***                            using EV_DLOG                        ***/
/***  dvo   1.146   06/25/02    Correct average index time displayed ***/
/***  dvo   1.147   07/27/02    Major surgery to binning software,   ***/
/***                            modified to build a single, multi-   ***/
/***                            site bin string, and to put the OEE  ***/
/***                            commands for HANDLER_BIN/HANDLER_COMM***/
/***                            in the correct locations. Also did   ***/
/***                            a lot of work to optimize bin timing,***/
/***                            which is now as good as it gets until***/
/***                            LTX fixes the overhead in receiving a***/
/***                            serial message (_eVt_serial get_char)***/
/***  dvo   1.148   07/28/02    Initial debug of CA/CV; Change Summit***/
/***                            back to AE A code, P849 doesn't work ***/
/***  dvo   1.149   07/28/02    Change "BA" code serial # to always 0***/
/***                            due to sensitivity of Flex handler   ***/
/***  dvo   1.150   07/28/02    More debug of Summit; Eliminate TWPDL***/
/***                            LogMsg                               ***/
/***  dvo   1.151   07/29/02    Add capability for auto-reinsert, but***/
/***                            does not look like enVision supports ***/
/***                            it right. Turned off for now.        ***/
/***  wbb   1.152   07/29/02    added FORMFACTOR card type and       ***/
/***                            AutoZ 3d log                         ***/
/***  dvo   1.153   08/03/02    Complete development of basic tester ***/
/***                            controlled reprobe. It reprobes ALL  ***/
/***                            failures, needs a way for user or    ***/
/***                            operator to override. Fix several OEE***/
/***                            bugs.                                ***/
/***  dvo   1.154   08/04/02    Fix BinningIncomplete logic, impacts ***/
/***                            parts with long OnAfterBin flows     ***/
/***  dvo   1.155   09/11/02    Initialize CurrentTestWareState to   ***/
/***                            prevent some TestWare hangs; Provide ***/
/***                            interface to inhibit auto-reprobe on ***/
/***                            user-selected bins                   ***/
/***  dvo   1.156   10/10/02    Add comma delimiters to RetestInhibit***/
/***  wbb   1.157   10/10/02    fix AutoZ and log file               ***/
/***  wbb   1.158   10/10/02    add Abs value variables              ***/
/***  dvo   1.159   10/28/02    Add ReprobeEnabled functionality,    ***/
/***                            default to no bins reprobed          ***/
/***  wbb   1.160   10/28/02    Print out the tc/pin num even of     ***/
/***                            autoz fails; Eliminate bogus OEE     ***/
/***                            stop/starts during Auto-Z test       ***/
/***  dvo   1.161   10/31/02    Eliminated repeated "no pipe" msgs   ***/
/***  dvo   1.162   10/31/02    Do reinsert for SoftBin <= 0 (reset) ***/
/***  dvo   1.163   11/01/02    Change index access from BINSIZE to  ***/
/***                            MAXHARDBIN to avoid overrun          ***/
/***  dvo   1.164   11/02/02    Correct TMn/TMx testerprofile bug    ***/
/***  dvo   1.165   11/03/02    Remove printf for CheckForReprobe    ***/
/***  dvo   1.166   11/03/02    Fix avgindextime calculation         ***/
/***  dvo   1.167   11/24/02    Fix TestWare BIN= value reported in  ***/
/***                            dual-site for Site1 when don't match ***/
/***  dvo   1.168   11/24/02    Fix DumpBin code, warn if we ever    ***/
/***                            dump a previously tested part        ***/
/***  wbb   1.169   11/28/02    Remove some logging for TWAutoZ      ***/
/***  wbb   1.170   12/05/02    Add ReInsertUnit for RETEST_FLG      ***/
/***  wbb   1.171   12/05/02    Remove ReInsertUnit.    Use          ***/
/***                            reinsert_sites[site]  instead        ***/
/***  dvo   1.172   01/27/03    Fix problem of long delays responding***/
/***                            to EVXA ExtIntf calls. Probably will ***/
/***                            also reduce or eliminate handler hang***/
/***                            where handler stops responding.      ***/
/***  dvo   1.173   01/27/03    Preserve fast and slow polling in    ***/
/***                            new changes.                         ***/
/***  dvo   1.174   01/27/03    Add UNIT_START_TIME to basic D msg   ***/
/***  dvo   1.175   02/03/03    Add STD and SPD ExtIntf commands for ***/
/***                            tester-initiated test stops          ***/
/***  dvo   1.176   02/12/03    Fix bugs in STD/SPD OEE output       ***/
/***  dvo   1.177   02/19/03    Move TESTING_END events from SPC.cxx ***/
/***                            to TIHandler.cxx @SPD call           ***/
/***  dvo   1.178   02/19/03    Fix UNIT_START_TIME year format to 4 ***/
/***                            digit year; Make UNIT_START_TIME part***/
/***                            of unit message, not unit header     ***/
/***  dvo   1.179   02/28/03    Delete IntToAscii on exit            ***/
/***  dvo   1.180   03/03/03    Fix typo in UNIT_START_TIME          ***/
/***  dvo   1.181   03/03/03    Fix error in HANDLER_REINSERT_END    ***/
/***  dvo   1.182   03/05/03    Take out the EndOfTest abort on      ***/
/***                            user_reset. Let the reinsert of BIN-1***/
/***                            deal with it.                        ***/
/***  dvo   1.183   03/07/03    Reinsert / do not count manually     ***/
/***                            tested units                         ***/
/***  dvo   1.184   03/10/03    Clean up GetRecvMsg output           ***/
/***  dvo   1.185   03/12/03    Add multisite TWAC ZSetup/ZTest      ***/
/***  dvo   1.186   03/15/03    Fix bug in "AE errorclear"; Reprobe  ***/
/***                            after all RESETs; CheckProgramStart  ***/
/***                            added to make the "start/restart"    ***/
/***                            loop able to make error-specific     ***/
/***                            decisions                            ***/
/***  dvo   1.187   04/01/03    Debug multisite AutoZ; Add global    ***/
/***                            DataProcessingEvent for OEE control; ***/
/***                            Fix return bug in CheckProgramStart  ***/
/***  dvo   1.188   04/01/03    Add HandlerSet("@TE") for accurate   ***/
/***                            OEE when interrupting testing        ***/
/***  dvo   1.189   04/03/03    Fix bug in DataProcessingEvent OEE   ***/
/***  dvo   1.190   04/03/03    Take extra <CR> out of LogMsg calls  ***/
/***  dvo   1.191   04/03/03    Turn off some log in CheckForReprobe ***/
/***                            Move start/restart in TIStartTest to ***/
/***                            help fix bug that caused bogus Start ***/
/***                            based on StartTestTimer              ***/
/***  dvo   1.192   04/04/03    Fix logic in CheckForReprobe output  ***/
/***  dvo   1.193   04/15/03    Initialize TIZSetupPass/FailNumPins  ***/
/***                            to 0 at every TWACZSetup             ***/
/***  dvo   1.194   04/15/03    Fix bug in TIZSetupPass/Fail init    ***/
/***                            and remove debug LogMsg from ZTest   ***/
/***  dvo   1.195   04/16/03    Add TestWareEndSegment to ExtIntfExit***/
/***                            to send "E" message on crash;        ***/
/***                            Truncate "Area" from TTYPE message   ***/
/***  dvo   1.196   04/16/03    Eliminate double code 18 after jams  ***/
/***  dvo   1.197   04/22/03    Eliminate "Area" truncate code, it is***/
/***                            done in the conversion in LoadFusion ***/
/***  dvo   1.198   05/01/03    Stop wait loop at 50 after start fail***/
/***  dvo   1.199   07/31/03    Add TestWare P messages; Correct     ***/
/***                            PDL Datalog code to prevent overwrite***/
/***                            of TestWare 4096 char array crash;   ***/
/***                            Fixed RETEST_FLG unit data bug       ***/
/***  wbb   1.200   08/01/03    Fixed MultSite AutoZ                 ***/
/***  dvo   1.201   08/02/03    Add support to move initial profile  ***/
/***                            value TESTING_BEGIN into EIM to avoid***/
/***                            bad TesterProfile data at load time  ***/
/***  dvo   1.202   08/02/03    Avoid TESTING_END after a second     ***/
/***                            consecutive OPERATOR_MENU if no parts***/
/***                            have been tested so no TESTING_BEGIN ***/
/***  dvo   1.203   08/04/03    Restart BinningTimer in most places  ***/
/***                            where HandlerTimer is started to     ***/
/***                            fix double-counts in OEE accumulators***/
/***  dvo   1.204   08/05/03    Fix logic for EVXA_ChkError calls in ***/
/***                            TWPDL "P" message code               ***/
/***  dvo   1.205   08/13/03    Fix many bugs in P message code      ***/
/***  dvo   1.206   08/13/03    Fix pattern loop for PATLST message  ***/
/***  dvo   1.207   08/16/03    More corrections for TesterProfile   ***/
/***  dvo   1.208   08/16/03    Add ClearStopReasons for profile data***/
/***  dvo   1.209   08/17/03    Remove HandlerTimeoutEvent from      ***/
/***                            ClearStopReasons                     ***/
/***  dvo   1.210   08/17/03    Debug code for GetMaxBinNumbers      ***/
/***  dvo   1.211   08/20/03    More testerprofile sequence cleanup  ***/
/***  dvo   1.212   08/24/03    Finish debug of basic P messages;    ***/
/***                            Remove debug output for Reprobe and  ***/
/***                            TestWare                             ***/
/***  dvo   1.213   08/24/03    Do not try to send EndOfSegmentPMsg  ***/
/***                            at EndSegment if program not loaded  ***/
/***  dvo   1.214   08/24/03    Change EndOfSegmentPMsg approach. Use***/
/***                            new arg (EMsgOnly) to control when   ***/
/***                            we send it, turn off in ExtIntfExit  ***/
/***  dvo   1.215   09/07/03    Move @SPD LogMsg to right location;  ***/
/***                            Add OEE debug messages               ***/
/***  dvo   1.216   09/07/03    Add TESTING_END/BEGIN heartbeat      ***/
/***  wbb   1.217   09/08/03    adjust Z first touch for sec pass    ***/
/***  dvo   1.218   09/08/03    Remove some debug messages, log every***/
/***                            OEE string sent to LoadFusion        ***/
/***  dvo   1.219   09/09/03    Add SPOEE and STOEE to support the   ***/
/***                            TESTING_END/BEGIN heartbeat          ***/
/***  dvo   1.220   09/11/03    Don't send Heartbeat after Reset     ***/
/***  dvo   1.221   09/14/03    Move TESTING_END/BEGIN heartbeat to  ***/
/***                            StartTest code, which is the only    ***/
/***                            place you can stop/start with the    ***/
/***                            accumulators being right             ***/
/***  dvo   1.222   09/15/03    Add support for Datalog timer; Remove***/
/***                            flag and timer controls in STOEE     ***/
/***  dvo   1.223   09/15/03    Documentation cleanup and remove     ***/
/***                            debug code                           ***/
/***  dvo   1.224   09/17/03    Clear HandlerMessageWaiting in RS232 ***/
/***                            code in QuerySites                   ***/
/***  dvo   1.225   09/19/03    Change HandlerTimeout to 4 seconds   ***/
/***  dvo   1.226   09/20/03    Debug testerprofile DL on tester,    ***/
/***                            fix HandlerMessageWaiting position   ***/
/***  dvo   1.227   09/21/03    Fix bug in DL counter                ***/
/***  dvo   1.228   09/21/03    Fix logic on CheckForHandlerMessages ***/
/***                            to return TRUE only for a new message***/
/***  dvo   1.229   09/26/03    Add support for "MANUAL START TEST"  ***/
/***                            response to request for EOU string   ***/
/***  dvo   1.230   09/27/03    Subtract DL time from IS time in     ***/
/***                            TESTING_END                          ***/
/***  dvo   1.231   09/28/03    Change LogError to LogMsg when format***/
/***                            needed                               ***/
/***  dvo   1.232   09/30/03    Remove HeartBeat LogMsg              ***/
/***  dvo   1.233   10/05/03    Eliminate reprobe on Manual test     ***/
/***  dvo   1.234   10/05/03    Eliminate handler binning on Manual  ***/
/***                            test                                 ***/
/***  dvo   1.235   10/06/03    Temporary kludge in of /dev/ttyb for ***/
/***                            Ultra3 support on HTF.               ***/
/***  wbb   1.236   10/08/03    remove autoZ first touch adjustment  ***/
/***  wbb   1.237   10/13/03    make some autoZ adjustments          ***/
/***  dvo   1.238   10/15/03    Remove /dev/ttyb kludge              ***/
/***  dvo   1.239   10/20/03    Fix dumping message to include site  ***/
/***  dvo   1.240   11/17/03    Fix CheckProgramStart fail loop to   ***/
/***                            wait correctly, rather than dropping ***/
/***                            out after one loop                   ***/
/***  dvo   1.241   12/05/03    Add CAT_PF_LST; Use TIProbeCard for  ***/
/***                            AutoZ 3D log file                    ***/
/***  dvo   1.242   12/09/03    Pass softbinname to MakeTWEndOfUnit  ***/
/***                            to save time during indexing         ***/
/***  dvo   1.243   12/14/03    Add Yokogawa_HS2040_RS232            ***/
/***  dvo   1.244   12/24/03    Additional TestWare error logging    ***/
/***  dvo   1.245   01/05/04    Restart ReprobeTimer after interrupts***/
/***  dvo   1.246   01/05/04    Move DATA_LOG OEE statements into    ***/
/***                            SendTWPDLUnitData                    ***/
/***  dvo   1.247   01/08/04    Add TesterProfile calls for AutoZ,   ***/
/***                            use HANDLER_TEST_BEGIN/END           ***/
/***  dvo   1.248   01/22/04    Set all sites active at EndOfTest    ***/
/***  dvo   1.249   01/22/04    Send HANDLER_RESTART before AUTOZ    ***/
/***  dvo   1.250   01/23/04    Clear TesterProfile Datalog current  ***/
/***                            value at the end of each unit to     ***/
/***                            avoid double-subtracting DL value;   ***/
/***                            Restart Binning and HandlerTimeout   ***/
/***                            timers at AUTOZ complete             ***/
/***  dvo   1.251   01/24/04    Remove semicolon after CLSLST        ***/
/***  dvo   1.252   01/24/04    Remove extra NULL character in OEE   ***/
/***                            sprintf statement                    ***/
/***  dvo   1.253   02/19/04    Add sys/types.h and sys/stat.h;      ***/
/***                            Change LOOPBACK_CYCLE_TIME and       ***/
/***                            HEARTBEATTIMER to long               ***/
/***  wbb   1.254   02/22/04    fix Date for TWAC AutoZ log file     ***/
/***  dvo   1.255   02/25/04    Add HandlerGetChuckID and log to TW  ***/
/***  msh   2.1     02/16/04    Changes to make HandTest work with TW***/
/***                            -Add InitTestWareVariables to        ***/
/***                             ExtIntfInit for case where program  ***/
/***                             is already loaded. Restarting       ***/
/***                             EIM_Proc was missing this init      ***/
/***                             leaving nothing for the PROG= entry ***/
/***                             in the S message. TW would then eat ***/
/***                             the next tag which is LOT= thus     ***/
/***                             missing the lot number. The message ***/
/***                             was then rejected and TW would not  ***/
/***                             accept further input because it had ***/
/***                             not received an S message. Also     ***/
/***                             added the value "unknown" if all    ***/
/***                             else fails to get a string for PROG=***/
/***                             This is in MakeTWSegmentData; it may***/
/***                             be preferable to generate an error  ***/
/***                             but sending a corrupt S message is  ***/
/***                             no good in any case.                ***/
/***                            -Fix LogError so that it accepts     ***/
/***                             format and variable argument lists  ***/
/***                            -Eliminate sprintfs and buffers in   ***/
/***                             calls to LogError that use format.  ***/
/***                            -Added context to "Unsupported       ***/
/***                             Handler Type" messages.             ***/
/***                            -Realigned some of the indenting.    ***/
/***                            -Eliminate redundant strcpy calls.   ***/
/***                            -Replace strncpy with cpystr.        ***/
/***                            -Remove strcat(<buffer>, "\0");      ***/
/***                             which does nothing.                 ***/
/***                            -Fixed TestWareCheckState current    ***/
/***                             state switch for L message; was     ***/
/***                             missing break;.                     ***/
/***                            -Fixup HandlerQuery TWAC: logs wait  ***/
/***                             once, calls NotifyUser while waiting***/
/***                            -Fixup TestWareRead: logs wait once, ***/
/***                             calls NotifyUser while waiting.     ***/
/***                            -Add WaitingResponse so that we know ***/
/***                             if log tw error on destruct.        ***/
/***  dvo   2.2     03/10/04    Put HandlerMessageWaiting=FALSE back ***/
/***                            into QuerySites (Got lost by Holman) ***/
/***  dvo   2.3     03/10/04    Use new standard revision number from***/
/***                            Revision.cxx                         ***/
/***  dvo   2.4     03/10/04    Log bad TWAC strings                 ***/
/***  dvo   2.5     03/14/04    Slow down NotifyUser for TestWare;   ***/
/***                            Add <CR> to msg in NotifyUser        ***/
/***  dvo   2.6     03/14/04    Debug of HandTest interface. Messages***/
/***                            to screen work. Basic OEE seems to   ***/
/***                            work. S and D messages work.         ***/
/***  dvo   2.7     03/20/04    Fix TWAC interface so if tsk_control ***/
/***                            is not running, it just waits for it ***/
/***                            to start; Add Dataviewer output for  ***/
/***                            Waiting on Handler/TWAC interface to ***/
/***                            be ready                             ***/
/***  dvo   2.8     03/20/04    Change error logging on TestWare init***/
/***  dvo   2.9     03/24/04    Fix HandlerQuery for TWAC. Can only  ***/
/***                            do the Send once. Putting it into the***/
/***                            while loop was a mistake. Also, fix  ***/
/***                            up the code for only one fail report ***/
/***                            to report correct response time;     ***/
/***                            Put back the check for HandlerMessage***/
/***                            before trying P849.SendAndRecv; Fix  ***/
/***                            TWAC/TestWare code so it does not log***/
/***                            until after first UserNotify.        ***/
/***  dvo   2.10    03/30/04    Modify reprobe rules; Fixes for R6   ***/
/***                            compiler                             ***/
/***  dvo   2.11    04/01/04    Change loop variable decs to maintain***/
/***                            R6 and pre-R6 compatibility          ***/
/***  dvo   2.12    04/04/04    Initialize response string to empty  ***/
/***                            in HandlerQuery; Improve missing ACK ***/
/***                            message for TE; Eliminate possibility***/
/***                            of NULL string pointer crash in      ***/
/***                            TWACProcessRequest; Wait for ACK from***/
/***                            TWAC for partial ZLIST messages      ***/
/***  dvo   2.13    04/06/04    Switch TTYPE to TITestAreaString from***/
/***                            TITestArea                           ***/
/***  wbb   2.14    04/07/04    Remove "_" for Yokogawa.add Edge     ***/
/***  dvo   2.15    04/09/04    Add support for sending complete P   ***/
/***                            messages from the EVXA program; Add  ***/
/***                            TWLOTDEF to the S message            ***/
/***  dvo   2.16    04/09/04    Change LOTTYPE to PGM_MODE           ***/
/***  dvo   2.17    04/09/04    Add TWLCMODE / LC_MODE to TestWare   ***/
/***  dvo   2.18    04/09/04    Put back in LOTTYPE, send both tags  ***/
/***  dvo   2.19    04/09/04    Add OPER_QUERIED                     ***/
/***  dvo   2.20    04/11/04    Correct file for init setup messages ***/
/***  dvo   2.21    04/13/04    Correct HandlerQuery for TWAC. Loop  ***/
/***                            was set up to do two sequntial Recv  ***/
/***                            without checking result of first one.***/
/***                            Won't work since Recv reads the pipe,***/
/***                            so you only get a valid result once. ***/
/***  dvo   2.22    04/25/04    Switch all HandTest checks to be for ***/
/***                            HandlerCommClass; More debug of the  ***/
/***                            HandTest interface; Add support for  ***/
/***                            RESCREEN_BINS S message              ***/
/***  wbb   2.23    04/26/04    Add LCSCREENTYPE                     ***/
/***  dvo   2.24    04/27/04    Change LCSCREENTYPE to               ***/
/***                            TWLotControlScreenType               ***/
/***  dvo   2.25    04/29/04    Set UnitStartTime in StartTest func  ***/
/***                            to ensure it is correct every time.  ***/
/***  dvo   2.26    05/01/04    Increase HANDLERSTRINGSIZE to 1024;  ***/
/***                            Reduce logging;                      ***/
/***  dvo   2.27    05/01/04    Warn operator and reprobe units if   ***/
/***                            override is enabled                  ***/
/***  wbb   2.28    05/02/04    Put back '_' for Yokogawa. change    ***/
/***                            TWLotControlScreenType/TIScreenType  ***/
/***  dvo   2.29    05/02/04    Fix @SPD function to handle interrupt***/
/***                            when HandlerTimeOut true so that we  ***/
/***                            get the right testerprofile events   ***/
/***                            for AutoLotControl                   ***/
/***  dvo   2.30    05/05/04    Add support for SPC_ENABLE           ***/
/***  dvo   2.31    05/05/04    Change SPC_ENABLE to TISPCEnable     ***/
/***  dvo   2.32    05/06/04    Add support for LOT_CLOSE messages   ***/
/***  dvo   2.33    05/06/04    Check length of TWES before trying   ***/
/***                            to send LOT_CLOSE message            ***/
/***  dvo   2.34    05/06/04    Change TIScreenType to allcaps TRUE  ***/
/***  dvo   2.35    05/09/04    LotControl 3.0 changes:              ***/
/***                              - RETEST_FLG as bin result of the  ***/
/***                                reprobed unit                    ***/
/***                              - Add TWPROG, PROGRAM_MODE, OPN to ***/
/***                                S message                        ***/
/***                              - Add SPC_STATUS to E message      ***/
/***                              - Debug code for sending P message ***/
/***                                data from LoadFusion             ***/
/***                              - Correct bugs in the LST data     ***/
/***  dvo   2.36    05/09/04    Remove log of all TestWare strings   ***/
/***  dvo   2.37    05/09/04    Remove 100% LogTestWareError log     ***/
/***  dvo   2.38    05/11/04    Increase length of eosdata; Change   ***/
/***                            rtnstr in GetTestProgramExpression to***/
/***                            static                               ***/
/***  dvo   2.39    05/11/04    Remove 100% LogTestWareError log     ***/
/***  dvo   2.40    05/14/04    Add TW_HANDLER_BIN to TestWare S msg ***/
/***  dvo   2.41    05/16/04    Add TWFORCESPCFAIL and TWBURNINTYPE  ***/
/***  dvo   2.42    05/21/04    Add Yokogawa_HS2040_RS232 reprobe    ***/
/***  dvo   2.43    06/09/04    Reduce "Waiting on TWAC response" msg***/
/***                            to 5s intervals; Fix TIProbeCard and ***/
/***                            TIProberOvertravel to EVX_SHOW_VALUE;***/
/***                            Add CARD_ID to ZINFO message         ***/
/***  dvo   2.44    06/10/04    Change LOT_CLOSE PARTIAL to NO for   ***/
/***                            crash condition                      ***/
/***  dvo   2.45    06/16/04    Fix .Meas variable setting           ***/
/***  dvo   2.46    06/16/04    Add wafer soak time for high temp    ***/
/***  dvo   2.47    06/17/04    Fix buffer size in TestWareCheckState***/
/***                            to prevent crashes                   ***/
/***  dvo   2.48    06/24/04    Correct message in @SPD OEE message  ***/
/***  dvo   2.49    06/28/04    Fix "BIN 9" problem by not checking  ***/
/***                            for handler message in routine       ***/
/***                            CheckForHandlerMessages when Polling ***/
/***                            is off                               ***/
/***  dvo   2.50    06/30/04    Code correction in TIHandler "and"   ***/
/***  dvo   2.51    07/02/04    Change TILoadBoardID to .Meas        ***/
/***  wbb   2.52    07/17/04    CANNOT SET XXXX.Meas                 ***/
/***  dvo   2.53    07/21/04    Check for bad bin numbers in the     ***/
/***                            TIReinsert and TINoReinsert lists    ***/
/***  dvo   2.54    07/25/04    Fix testerprofile bug causing back   ***/
/***                            to back code 19 at SPC MidLot        ***/
/***  dvo   2.55    07/25/04    Fix current_insertion so that after  ***/
/***                            a ManualStartTest it is always 1     ***/
/***  dvo   2.56    07/26/04    Eliminate debug writeln; Add wait    ***/
/***                            before CA in HandlerVerify; Move     ***/
/***                            user_reset and UnitStartTime setting ***/
/***                            to TIStartTest; Return HandlerSet    ***/
/***                            result from HandlerReprobe           ***/
/***  dvo   2.57    07/27/04    Fix for back to back code 19 was not ***/
/***                            correct, more analysis, fixed again  ***/
/***  dvo   2.58    07/30/04    Move set of current_insertion to the ***/
/***                            end of the DoBinning procedure so    ***/
/***                            RETEST_FLG will be handled correctly ***/
/***   dvo  2.59    08/01/04    Add EMsgOnly arg to MakeTWEndOfSeg;  ***/
/***                            Log E=ABORT for a crashed program    ***/
/***   dvo  2.60    08/01/04    Add check for handlers that cannot   ***/
/***                            handle "Reprobe" (like TWAC), and set***/
/***                            all units for enVision reprobe if a  ***/
/***                            non-handling-related reprobe is reqd ***/
/***                            (like ManualStartTest)               ***/
/***   wbb  2.61    08/08/04    Fix Yokogawa Reprobe. Add Multitest  ***/
/***                            9918/9308 Reprobe, Intocontactor     ***/
/***   dvo  2.62    08/24/04    Change Waiting for TestWare message  ***/
/***                            and timing                           ***/
/***   dvo  2.63    08/24/04    Temporarily log all E messages       ***/
/***   dvo  2.64    08/28/04    Put all getExpresions for handler    ***/
/***                            setup into SetupHandler and call with***/
/***                            response to getExtIntfData "CHL"     ***/
/***                            request, which comes after all timing***/
/***                            resolve and pattern load are done;   ***/
/***                            Initialize HandlerType and SWRev     ***/
/***   dvo  2.65    08/30/04    Add datalog of text_msg to Resetting ***/
/***   dvo  2.66    08/30/04    Log ResettingComplete                ***/
/***   dvo  2.67    09/08/04    Add PROBECARD to S message           ***/
/***   dvo  2.68    09/08/04    Take out fixed overtravel values, do ***/
/***                            not send OVERTRAVEL if no value in   ***/
/***                            lotinfo                              ***/
/***   dvo  2.69    09/14/04    Additional work to take out fixed    ***/
/***                            overtravel values; Change name to    ***/
/***                            TIOvertravel from TIProberOvertravel ***/
/***   dvo  2.70    09/19/04    Do not set TestProgramLoaded true    ***/
/***                            until EVXA program calls @CHL; Reset ***/
/***                            OEE string and HandlerTimer at @CHL  ***/
/***   dvo  2.71    09/21/04    Move call to TestWareCheck out of    ***/
/***                            ExtIntfInit and into @CHL section    ***/
/***   dvo  2.72    09/21/04    Do not log TIChuckID if empty; Do not***/
/***                            log RETEST_FLG except on reinsert    ***/
/***   dvo  2.73    09/29/04    Add command string output to message ***/
/***                            for Unsupported Handler Type         ***/
/***   dvo  2.74    10/08/04    Add TWXcoordinate and TWYcoordinate  ***/
/***   dvo  2.75    10/12/04    Change TWX/TWYcoordinate to STPTWX/Y ***/
/***   dvo  2.76    10/21/04    Add InitSiteVariables back into      ***/
/***                            _ExtIntfInit                         ***/
/***                            Add global function LogError         ***/
/***   dvo  2.77    10/24/04    Add missing MultiTest9918_RS232 cases***/
/***   dvo  2.78    10/24/04    Change TWPROG to TWPROGNAME          ***/
/***   wbb  2.79    11/08/04    Read TW_X and TW_Y only when present ***/
/***                            Increase array for ZDONE static vars ***/
/***   wbb  2.80    11/08/04    Add logging to determine 0 num_sites ***/
/***   wbb  2.81    11/09/04    Add NORMALIZED_XY to INFO message    ***/
/***   dvo  2.82    11/19/04    Add DeltaEdge in HandlerReprobe      ***/
/***   dvo  2.83    11/19/04    Add HandlerGetDeviceID               ***/
/***   dvo  2.84    11/19/04    For HandTest, do not bin if RESET    ***/
/***   dvo  2.85    11/19/04    Add PROBERDEVICENAME, X_, Y_STEPSIZE ***/
/***                            to TestWare S message                ***/
/***   dvo  2.86    11/20/04    Add single quotes to Device ID string***/
/***   dvo  2.87    11/21/04    Force LOT_CLOSE=ABORT if no D message***/
/***                            sent                                 ***/
/***   dvo  2.88    11/23/04    Correct numsites in Dumping message; ***/
/***                            Correct order of NewSegment/ACK in   ***/
/***                            response to BOW message              ***/
/***   dvo  2.89    11/23/04    Strip the number part of the response***/
/***                            out of STEPSIZE EQM responses to send***/
/***                            only the numerical value             ***/
/***   dvo  2.90    11/23/04    Update DumpBin messages, and set up  ***/
/***                            for reinsert of DumpBin parts when   ***/
/***                            possible                             ***/
/***   dvo  2.91    11/24/04    Increase size of STEPSIZE EQM buffer ***/
/***   dvo  2.92    01/01/04    Fixed bug with reading TS after      ***/
/***                            adding normalized X/Y                ***/
/***   dvo  2.93    12/03/04    Fix TestWareCheck to return TRUE for ***/
/***                            initialization, but return correct   ***/
/***                            status of TestWare at other times    ***/
/***   dvo  2.94    12/04/04    Fix output bug in ReprobeInhibited   ***/
/***                            that logs Illegal hwbin for each unit***/
/***   dvo  2.95    12/04/04    Only do new EQMs for TWAC            ***/
/***   dvo  2.96    12/05/04    Check NO_TESTWARE environment value  ***/
/***                            to skip TestWare interface for non-TI***/
/***   dvo  2.97    12/09/04    Log handler string if full_site is   ***/
/***                            ever set for sites > num_loaded_sites***/
/***   dvo  2.98    12/09/04    Abort if full_site > num_loaded_sites***/
/***                            and send warning if BIN is attempted ***/
/***                            on a site > num_loaded_sites         ***/
/***   dvo  2.99    12/14/04    Correct initialization loops for any ***/
/***                            arrays of length ev_MaxSite+1 to     ***/
/***                            avoid overrunning end of arrays      ***/
/***   wbb  2.100   12/16/04    Move E message to DeletingTestProg   ***/
/***   dvo  2.101   12/17/04    Uncomment program arg in DeletingTest***/
/***   dvo  2.102   01/02/05    Add more information to some LogMsg  ***/
/***                            calls; Add ABORT:NO_D_MSG P message  ***/
/***                            when we abort because no units tested***/
/***   dvo  2.103   01/02/05    Do not do TestingHeartbeat if the    ***/
/***                            UTT presented are REINSERT units     ***/
/***   dvo  2.104   01/03/05    Log message if handler presents unit ***/
/***                            in a site not enabled by program     ***/
/***   dvo  2.105   01/12/05    Add TestInProgress monitor, do not   ***/
/***                            execute PollSites if it is already   ***/
/***                            true; Modify handling of EndOfUnit   ***/
/***                            to warn and avoid overflows          ***/
/***   dvo  2.106   01/13/05    Do not set HandlerTimeoutEvent FALSE ***/
/***                            for EVXA "@SPD" call, as this causes ***/
/***                            recovery not to log HANDLER_RESTART  ***/
/***   dvo  2.107   01/18/05    SendPendingTestWarePMessages before  ***/
/***                            doing TestWareEndOfLot               ***/
/***   dvo  2.108   01/18/05    Always send TESTING_END on @TE       ***/
/***                            regardless of HandlerTimeoutEvent    ***/
/***   dvo  2.109   01/31/05    Add STEPNUM; Add ChuckID for Castle  ***/
/***   dvo  2.110   01/31/05    Correct FindNumberInResponse for     ***/
/***                            the actual format of TSK responses   ***/
/***   dvo  2.111   02/01/05    Reconstruct the code to start tests  ***/
/***                            to avoid false start test success    ***/
/***                            return and set/unset TestInProgress  ***/
/***                            appropriately                        ***/
/***   dvo  2.112   02/03/05    Use gethostname for HostName         ***/
/***   dvo  2.113   02/07/05    Add multisite extensions to Code 19  ***/
/***   dvo  2.114   02/08/05    Fix divide-by-0 problem in Code 19   ***/
/***                            multisite extension                  ***/
/***   dvo  2.115   02/14/05    More fixes to the ur0004/ur0005 TSK  ***/
/***                            commands for die size; Eliminate the ***/
/***                            bogus CreateTimer error logs         ***/
/***   dvo  2.116   02/15/05    Fix current_poll_interval compile bug***/
/***   dvo  2.117   02/16/05    Fix CreateTimer error logs bug       ***/
/***   dvo  2.118   02/27/05    Add option to send P message in an   ***/
/***                            immediate mode                       ***/
/***   dvo  2.119   02/28/05    Remove the SendPendingTWPMessages    ***/
/***                            call in TestWareEndSegment from work ***/
/***                            on immediate mode fix                ***/
/***   dvo  2.120   03/06/05    Add NO_REPROBE_BIN value; Add error  ***/
/***                            messages when handler presents a unit***/
/***                            that does not get tested; Fix code   ***/
/***                            position for initialization of       ***/
/***                            reinsert_sites; SaveReprobeBin made  ***/
/***                            into array variable                  ***/
/***   dvo  2.121   03/06/05    Decrease MAX OEE string to 1024      ***/
/***   dvo  2.122   03/11/05    Add new HandlerQuery response "SLI"  ***/
/***                            for restart after new lot info       ***/
/***   dvo  2.123   03/23/05    Add START code for after new lotinfo ***/
/***   dvo  2.124   03/24/05    Add support for ignoring ST/EOT for  ***/
/***                            EVXA calls to BoardCheck/MiniDiags   ***/
/***   dvo  2.125   04/17/05    Remove redundant <CR> in AutoZLog    ***/
/***   msh  2.126   04/25/05    Fix number of patterns query.        ***/
/***   dvo  2.127   05/13/05    Add UNIT_INDEX_TIME to TW output     ***/
/***   msh  2.128   06/03/05    Add SendTWPDLPMessageData            ***/
/***   dvo  2.129   06/03/05    Add "NO VALID TEST" to @EOU returns  ***/
/***   dvo  2.130   06/20/05    Remove all the "NO VALID TEST" stuff ***/
/***   dvo  2.131   07/07/05    Limit "REINSERTING ALL" message to   ***/
/***                            only when all active sites are really***/
/***                            to be reprobed; Add ability to stop  ***/
/***                            and start EIM for EVXA executions of ***/
/***                            "non-test" tests (like MiniDiags)    ***/
/***   dvo  2.132   07/09/05    Use strlcat to add EOL character to  ***/
/***                            EndOfUnitBuffer to avoid Gpib buffer ***/
/***                            overrun                              ***/
/***   dvo  2.133   08/08/05    Add retry loop for P849 timeout in   ***/
/***                            response time in HandlerQuery        ***/
/***   dvo  2.134   08/08/05    Add LBID to Code19 line              ***/
/***   dvo  2.135   09/08/05    Fix GetSoftBin for HandTest bugs     ***/
/***   dvo  2.136   09/19/05    Print TWAC "NACK" in runtimeerror    ***/
/***   dvo  2.137   09/19/05    Add EvaluationHandler                ***/
/***   dvo  2.138   10/09/05    Echo TWAC strings to handlererrors   ***/
/***                            for debug                            ***/
/***   dvo  2.139   11/03/05    Fix UNIT_INDEX_TIME bugs             ***/
/***   dvo  2.140   11/07/05    Fix STPTWX/Y bugs                    ***/
/***   dvo  2.141   11/14/05    More debug of UNIT_INDEX_TIME        ***/
/***   dvo  2.142   12/01/05    Add TESTAREA to Code 19              ***/
/***   dvo  2.143   12/04/05    Clean up OEE data for LBID, TESTAREA ***/
/***   dvo  2.144   12/19/05    One more fix for UNIT_INDEX_TIME     ***/
/***   dvo  2.145   01/02/06    Add SITE/BIN output to TWAC TE msg   ***/
/***   dvo  2.146   01/21/06    Retest if HandlerVerify fails        ***/
/***   dvo  2.147   01/27/06    Add SPCFLG output to TestWare; Fix   ***/
/***                            potential reprobe bugs               ***/
/***   dvo  2.148   01/31/06    TesterProfile logs for TestWare stop ***/
/***                            on D messages (ie, log DataChecks)   ***/
/***   dvo  2.149   02/01/06    Change handler timeout @ probe to 1s ***/
/***   dvo  2.150   02/16/06    Take "TI" off TW names of DIENAME,   ***/
/***                            ROMCODE, and TESTSITE                ***/
/***   dvo  2.150   02/22/06    Take out new TesterProfile messages  ***/
/***                            and put in extra debug LogMsg        ***/
/***   dvo  2.151   02/27/06    Put back in TesterProfile messaging  ***/
/***                            for TestWare timeout; Add ErrorClear ***/
/***                            support for Edge, Summit, Castle     ***/
/***   dvo  2.152   03/04/06    Remove extra ErrorClear statements   ***/
/***                            since Delta will fix root cause in   ***/
/***                            Castle release 3.7.5                 ***/
/***   dvo  2.153   03/04/06    Add ExtIntfBeforeCalibration and     ***/
/***                            ExtIntfAfterCalibration. Use to      ***/
/***                            control Intocontactor function for   ***/
/***                            program load. Do Intocontactor FALSE ***/
/***                            when EIM exits to ensure the handler ***/
/***                            is not left in a bad state.          ***/
/***   dvo  2.154   03/04/06    Add support for new functions to load***/
/***                            EIM before Cal, and run a pre-cal    ***/
/***                            function to do "Intocontactor" which ***/
/***                            will allow parts to load and soak    ***/
/***                            during program load                  ***/
/***   dvo  2.155   03/05/06    Move SetUpHandler to BeforeCal       ***/
/***   dvo  2.156   03/05/06    Correct logic in retract/insert code ***/
/***                            for Before/AfterCalibration functions***/
/***   dvo  2.157   03/29/06    Update code in BeforeCalibration to  ***/
/***                            do isdigit, not strlen on CE response***/
/***   dvo  2.158   03/03/06    Add HANDLER_TYPE to TestWare S msg   ***/
/***   dvo  2.159   04/01/06    Change comment in TesterProfile in   ***/
/***                            TestWareRead HANDLER_TIMEOUT to      ***/
/***                            TestWare Timeout                     ***/
/***   dvo  2.160   04/01/06    Move the P849 retries for empty      ***/
/***                            handler responses to EIM by using the***/
/***                            ExtIntfSendCommand responseNeeded int***/
/***                            to pass the additional requirement in***/
/***   dvo  2.161   04/03/06    Increase handler timeout during AutoZ***/
/***                            so we don't log bogus OEE messages;  ***/
/***                            Modify TWACProcessRequest to return  ***/
/***                            3 states (parts ready, autoz, other) ***/
/***                            Replace the SetUpHandler at @CHL if  ***/
/***                            program has no calibration block; Fix***/
/***                            OEE logging around Needle Soak       ***/
/***   dvo  2.162   04/12/06    Correct introduced crash bug in code ***/
/***                            that handles TWACProcessRequest      ***/
/***                            response                             ***/
/***   dvo  2.163   04/24/06    Check response from HandlerQuery for ***/
/***                            legal handlerstring conditions       ***/
/***   dvo  2.164   04/24/06    Wait until TESTWARE_OEE_TIMEOUT time ***/
/***                            has elapsed before sending a TW OEE  ***/
/***                            timeout msg sequence to testerprofile***/
/***   dvo  2.165   04/30/06    Add support for calculating correct  ***/
/***                            X, Y, TW_X, and TW_Y values for      ***/
/***                            multisite and pass back to stdprog   ***/
/***                            variables in multisite syntax        ***/
/***   dvo  2.166   04/30/06    Leave in debug messages for multisite***/
/***                            X/Y coordinate code                  ***/
/***   dvo  2.167   05/01/06    Change TWAC EndOfUnit header back to ***/
/***                            TWAC-provided Site 1 X/Y coordinate  ***/
/***                            for all sites.                       ***/
/***   dvo  2.168   05/03/06    Fix infinite loop bug in processing  ***/
/***                            of OFFSET value in BOW message       ***/
/***   dvo  2.169   05/04/06    Prevent turning on HandlerPolling    ***/
/***                            after reset for UNSUPPORTEDHandler   ***/
/***   dvo  2.170   05/04/06    Linux compile updates                ***/
/***   dvo  2.171   05/12/06    Fix calculation and send of TW X/Y   ***/
/***                            offsets                              ***/
/***   dvo  2.172   05/12/06    Add HandlerErrorClear to LogError    ***/
/***                            error handling routine for P849 error***/
/***   dvo  2.173   05/12/06    Allow empty HandlerQuery response on ***/
/***                            "CE" queries                         ***/
/***   dvo  2.174   05/24/06    Correct TW X/Y offset calculation    ***/
/***                            for site 2 when Xoffset and Yoffset  ***/
/***                            both < 0.                            ***/
/***   dvo  2.175   06/27/06    Eliminate "NULL string" message for  ***/
/***                            cases where empty response is OK     ***/
/***   dvo  2.176   07/03/06    Remove premature fail return from    ***/
/***                            HandlerQuery when handler fails to   ***/
/***                            respond to allow for retries         ***/
/***   dvo  2.177   07/18/06    Add HandlerCommLog and log all comm  ***/
/***                            to it                                ***/
/***   dvo  2.178   07/20/06    Add fixes to recover better from comm***/
/***                            failures with handler                ***/
/***   dvo  2.179   07/24/06    Comment out HandlerCommLog output    ***/
/***   dvo  2.180   07/24/06    Fix bug that prevented SPCFLG from   ***/
/***                            being sent to TestWare               ***/
/***   dvo  2.181   08/09/06    Do not log PGMBASE/PGMREV message    ***/
/***                            if string returned is empty          ***/
/***   dvo  2.182   08/13/06    Eliminate bogus "CE" sent to TWAC at ***/
/***                            ExtIntBeforeCalibration              ***/
/***   dvo  2.183   08/29/06    Run OnPowerDown before AutoZ         ***/
/***   dvo  2.184   09/19/06    Add reprobe support for handlers that***/
/***                            do not manage site selections for    ***/
/***                            reprobe                              ***/
/***   dvo  2.185   10/04/06    Convert WaferIDs from TSMC, UMC to TI***/
/***                            format, log in ESDA_ID, and save in  ***/
/***                            TIWaferID                            ***/
/***   dvo  2.186   10/06/06    Fix comment bug in ConvertUMCChar    ***/
/***   dvo  2.187   10/12/06    Correct site handling code for HS2040***/
/***                            and other handlers that do not manage***/
/***                            reprobe automatically                ***/
/***   dvo  2.188   10/23/06    Increase handler timeout during AutoZ***/
/***                            to 100s and restart BinningTimer     ***/
/***                            after each return from TWACProcessReq***/
/***                            to correct out-of-order testerprofile***/
/***                            events; Add AddOEECode call to       ***/
/***                            default case in TesterProfile to get ***/
/***                            missing NeedleSoak categorization    ***/
/***   dvo  2.189   11/02/06    Re-comment LogHandlerComm            ***/
/***   dvo  2.190   11/03/06    Add AUTOGEN_REV to TestWare support  ***/
/***   dvo  2.191   11/10/06    Add support for NoVerify HandlerSet  ***/
/***                            commands from EVXA interface, first  ***/
/***                            code for HandlerAutoZ, but not yet   ***/
/***                            debugged, waiting on good handler SW ***/
/***   dvo  2.192   12/07/06    Turn off LogHandlerComm; Fix logic   ***/
/***                            in start of DL timer for RS232       ***/
/***   dvo  2.193   12/08/06    More fixes to get DL timer started;  ***/
/***                            Increase DataCheck wait for timeout  ***/
/***                            to 2500ms to avoid logging normal    ***/
/***                            D message events to testerprofile    ***/
/***   dvo  2.194   12/09/06    Additional cleanup on DL timer fixes ***/
/***   dvo  2.195   12/10/06    Limit DL start D messsage log to 20  ***/
/***                            characters                           ***/
/***   dvo  2.196   12/11/06    Correct DL start/stop to correctly   ***/
/***                            handle multisite setups.             ***/
/***   dvo  2.197   12/18/06    Fix crash caused when testing started***/
/***                            by EndOfTest call to PollSites       ***/
/***   dvo  2.198   12/21/06    Fix logic bug that prevented OEE     ***/
/***                            DATA_LOG_END from being called       ***/
/***   dvo  2.199   12/22/06    Add ClearStopReasons in SLI to avoid ***/
/***                            back to back code 18                 ***/
/***   dvo  2.200   01/18/07    Add CheckForUnitsP849 to do more     ***/
/***                            complex "CE" management, including   ***/
/***                            dealing with any handler-specific    ***/
/***                            idiosyncracies                       ***/
/***   dvo  2.201   01/19/07    Set HandlerMessageWaiting FALSE when ***/
/***                            any P849.Send happens, since it will ***/
/***                            change the waiting message; Recode   ***/
/***                            HandlerAutoZ to match the final spec ***/
/***                            from Delta and test/debug on Castle  ***/
/***   dvo  2.202   01/20/07    Correct HandlerMessageWaiting in     ***/
/***                            HandlerSet                           ***/
/***   dvo  2.203   01/21/07    Remove special CE handling for HS2040***/
/***                            handler, the real problem was the    ***/
/***                            HandlerMessageWaiting bug (2.201)    ***/
/***   dvo  2.204   01/25/07    Send HANDLERSW_REV to TestWare       ***/
/***   dvo  2.205   02/01/07    Move LoadBoardID and TITestArea part ***/
/***                            of Code19 line to OEE.cxx; Update    ***/
/***                            ZTest routine to control new variable***/
/***                            needed to support UpdateLoadBoardID  ***/
/***   dvo  2.206   02/01/07    Add Cycles and Site Yield to Code 19 ***/
/***   dvo  2.207   02/01/07    Fix bugs in Cy and SiteYield code    ***/
/***   dvo  2.208   02/02/07    More SiteYield bug fixes             ***/
/***   dvo  2.209   02/04/07    Reset Reprobe timer to prevent bogus ***/
/***                            uninitialized OEE values             ***/
/***   dvo  2.210   02/20/07    Fix ConvertWaferID to strip the "-"  ***/
/***                            on UMC wafer IDs; Update             ***/
/***                            ConvertWaferID for new TSMC formats  ***/
/***   dvo  2.211   02/22/07    Toggle HandlerTimeoutEvent to FALSE  ***/
/***                            in @SPD section if it is TRUE        ***/
/***   dvo  2.212   02/22/07    Check TWProg for any extension (like ***/
/***                            .eva or .EVA) and truncate if exists ***/
/***   dvo  2.213   03/03/07    Modify TSMC and UMC WaferID converter***/
/***   dvo  2.214   03/04/07    Add HS2040 to HandlerVerify list     ***/
/***   dvo  2.215   03/10/07    Fix UMC Wafer format statement       ***/
/***   dvo  2.216   03/28/07    Add TestWareState NoMessage, init    ***/
/***                            CurrentTestWareState to NoMessage    ***/
/***                            to enforce that first message sent   ***/
/***                            must be "Q" to prevent crash-related ***/
/***                            "E" messages from hanging TestWare   ***/
/***   dvo  2.217   04/13/07    Stop stripping off the checksum from ***/
/***                            WaferID; Add conversion for Chartered***/
/***                            wafer ID format                      ***/
/***   dvo  2.218   04/14/07    Log D message Datalog time to handler***/
/***                            log file only if TW Datalog > Index  ***/
/***   dvo  2.219   04/16/07    Extend TESTING HeartBeats for long   ***/
/***                            test time products                   ***/
/***   dvo  2.220   04/20/07    Use new @SPC after a Jam SPC fail    ***/
/***                            to get correct TesterProfile data    ***/
/***   dvo  2.221   04/27/07    Fix SnY for disabled sites; Fix INDEX***/
/***                            and REINSERT start issue by using    ***/
/***                            current_insertion to decide          ***/
/***   dvo  2.222   05/12/07    Add missing "=" to HANDLERSW_REV     ***/
/***   dvo  2.223   05/13/07    Output EndOfReset textstring         ***/
/***   dvo  2.224   05/14/07    Log SCREEN_TYPE only for FT          ***/
/***   dvo  2.225   05/24/07    Clear accumulators at TESTING_BEGIN  ***/
/***   dvo  2.226   05/31/07    Log and dump any unwritten EndOfUnit ***/
/***                            information in EndOfUnitBuffer to    ***/
/***                            prevent ExtIntf hang on >1024 chars; ***/
/***                            Fix misuse of zstr .ptr() to avoid   ***/
/***                            assert errors; Remove head 2 support;***/
/***                            Add a NOWAIT option to TestWareComm  ***/
/***                            and use it at program exit time; Add ***/
/***                            error log if TW pipes deleted after  ***/
/***                            init; Turn on HandlerCommLogs        ***/
/***   dvo  2.227   05/31/07    Provide graceful exit after repeated ***/
/***                            attempts to initialize handler comm  ***/
/***   dvo  2.228   06/03/07    Add ENTITY_GROUP                     ***/
/***   dvo  2.229   06/20/07    Add wait arg in call to TestWareComm ***/
/***                            in TWPutData                         ***/
/***   dvo  2.230   07/12/07    Reduce HandlerCheckLink retry count  ***/
/***   msh  2.231   08/20/07    Fix to send value in each partial P  ***/
/***                            message                              ***/
/***   dvo  2.232   09/02/07    Go back to stripping CheckSum on TI  ***/
/***                            WaferIDs                             ***/
/***   dvo  2.233   09/03/07    Reverse 0/1 values for intocontactor ***/
/***                            on Summit to match new Summit s/w rel***/
/***   dvo  2.234   09/03/07    Initialize all site_control arrays   ***/
/***                            at NewLot                            ***/
/***   dvo  2.235   09/17/07    Modify "CV" verification error msg   ***/
/***   dvo  2.236   09/27/07    Reduce Handler Timeout to 2s; Add    ***/
/***                            TESTING_BEGIN event after ZSetup     ***/
/***                            complete message                     ***/
/***   dvo  2.237   09/28/07    Eliminate SaveReprobeBin reinit for  ***/
/***                            all insertions excpet first insert to***/
/***                            get RETEST_FLG correct; Change logic ***/
/***                            to send BIN message only if all sites***/
/***                            are not reinserted due to handler    ***/
/***                            capability limitation; Correct the   ***/
/***                            average test time calculations to    ***/
/***                            use the value in ProfileReprobeTest  ***/
/***                            for reprobe units; Prevent averaging ***/
/***                            of index time for reprobe units      ***/
/***   dvo  2.238   10/13/07    Initialize current_insertion to 0 in ***/
/***                            init_site_variables                  ***/
/***   dvo  2.239   10/18/07    Fix bug in TWAC interface that left  ***/
/***                            ";)" characters in the BIN string    ***/
/***   dvo  2.240   10/31/07    Add Edge handler to HandlerVerify    ***/
/***   dvo  2.241   10/31/07    Change CAT_PF_LST and CATLST to      ***/
/***                            switch logic of SBIN name/number     ***/
/***   dvo  2.242   11/08/07    Turn off HandlerCommLog              ***/
/***   wbb  2.243   11/08/07    Fix AutoZ 3D output problems         ***/
/***   dvo  2.244   11/08/07    Add POSTCMDWAIT to ensure handler has***/
/***                            time to process BIN data before the  ***/
/***                            CA/CV verify check                   ***/
/***   dvo  2.245   11/09/07    Add TestSPC Datalogs to TestWare     ***/
/***   dvo  2.246   11/09/07    Update GetTestProgramExpression to   ***/
/***                            replace any blanks with underscore   ***/
/***   dvo  2.247   11/14/07    Fix CATLST bug                       ***/
/***   dvo  2.248   11/21/07    Remove space before PGMREV           ***/
/***   dvo  2.249   01/21/08    Fix TSMC lot number conversion string***/
/***                            truncation issue                     ***/
/***   dvo  2.250   01/21/08    Add XYMode control variable; Do not  ***/
/***                            send EndOfSegment P messages if in   ***/
/***                            XYMode                               ***/
/***   dvo  2.251   01/21/08    Remove the "_<number>" part of the   ***/
/***                            PATDEF_STEDEF_LST                    ***/
/***   dvo  2.252   01/28/08    Add new TW4.0 TEST_PROGRAM           ***/
/***   msh  2.253   01/29/08    Fix LogMsg to avoid crash on long str***/
/***   dvo  2.254   02/21/08    Changes to ensure softbin is never an***/
/***                            unterminated string or NULL pointer  ***/
/***   dvo  2.255   02/25/08    Do not do INDEX_END in the case of   ***/
/***                            recovering from a testing stop of    ***/
/***                            any type                             ***/
/***   dvo  2.256   03/17/08    Add handler message to testerprofile ***/
/***                            restart message                      ***/
/***   dvo  2.257   03/26/08    Add LH4, Matrix, LT935, LT9730, and  ***/
/***                            55V8 handler types                   ***/
/***   dvo  2.258   03/26/08    Turn on handlercommlog               ***/
/***   dvo  2.259   04/04/08    Put parenthesis around the string    ***/
/***                            checks to validate pattern in PATLST ***/
/***   wbb  2.260   04/08/08    Added parenthesis around the string  ***/
/***                            checks to validate pattern in PATLST ***/
/***   dvo  2.261   04/15/08    Comment out SendTWPDLPMessageData    ***/
/***                            until crash can be debugged          ***/
/***   wbb  2.262   04/24/08    Change strcpy,strcat to sprintf      ***/
/***                            for PATLST                           ***/
/***   wbb  2.263   05/01/08    Change strcat to sprintf in TESTTIME ***/
/***   dvo  2.264   05/02/08    Correct sequence errors in PATLST    ***/
/***                            logic, and switch to strcat for speed***/
/***                            where a simple cat is done           ***/
/***   dvo  2.265   05/02/08    Add Rescreen AutoAdjust              ***/
/***   dvo  2.266   05/06/08    Fix newly introduced INDEX time bug  ***/
/***                            in HeartBeat checking code           ***/
/***   dvo  1.267   05/23/08    Send SEG_END_REASON                  ***/
/***   dvo  1.268   05/23/08    Add support for CA response "5"      ***/
/***   dvo  1.269   05/23/08    Fix PATLST empty pattern workaround  ***/
/***                            code to correctly compare first char ***/
/***                            of pat_list[ii]                      ***/
/***   dvo  1.270   05/24/08    Enable HandlerCommLog from SiteConfig***/
/***   dvo  1.271   05/29/08    Another fix to LogMsg                ***/
/***   msh  1.272   06/23/08    Eliminate malloc deadlock in LogMsg  ***/
/***                            and LogError that causes hang on     ***/
/***                            crash sometimes                      ***/
/***   dvo  1.273   08/25/08    Fix numloadedsites in MultiTest code ***/
/***   dvo  1.274   09/03/08    Fix XYMode bug                       ***/
/***   dvo  2.275   09/04/08    Changes for R15.2.0 compatibility    ***/
/***   dvo  2.276   09/08/08    Remove call to mtplib/ev_iostream.hxx***/
/***   dvo  2.277   09/08/08    Specify userparmname.str() in        ***/
/***                            SendTWPDLPMessageData to avoid type  ***/
/***                            ambiguity with R15.2.0 LTX zstr      ***/
/***   dvo  2.278   09/16/08    Send TIPINPKG to TestWare            ***/
/***   dvo  2.279   09/17/08    Move std_globs before debug_goodies  ***/
/***   dvo  2.280   09/23/08    Correct sending of UPDATE_SQTY       ***/
/***   dvo  2.281   09/24/08    Change TIPINPKG to PINPKG            ***/
/***   dvo  2.282   10/13/08    Add TestWareBinAllUnits and related  ***/
/***                            changes to send all BIN messages to  ***/
/***                            Tdcode in the first D message; Add   ***/
/***                            message to "SECOND TRY" error message***/
/***   dvo  2.283   10/19/08    Implement better P849 error handling ***/
/***                            for "CV" communication errors        ***/
/***   dvo  2.284   10/20/08    Debug TestWareBinAllUnits            ***/
/***   dvo  2.285   11/05/08    Add support for TestSPC DataCheck    ***/
/***                            rules; Changes to improve TestOEE    ***/
/***                            data for Tdcode stops                ***/
/***   dvo  2.286   11/06/08    Move DataCheck fns to DataCheck.hxx  ***/
/***   dvo  2.287   11/20/08    Add TesterProfile data for DATACHECK ***/
/***                            stops from Tdcode by reading shared  ***/
/***                            memory                               ***/
/***   dvo  2.288   11/20/08    Changes to further speed up sending  ***/
/***                            unit-level PDL data to TestWare      ***/
/***   dvo  2.289   11/20/08    SendPendingPMessages after NO_D_MSG  ***/
/***                            is built                             ***/
/***   dvo  2.290   01/08/09    Add support for separate PgS and MxS ***/
/***                            to allow MxS to be the "cell-limited"***/
/***                            number of sites (sometimes handler   ***/
/***                            limited); Set MxS=1 in SVC mode      ***/
/***   dvo  2.291   02/03/09    Add Site number to standard output   ***/
/***                            line                                 ***/
/***   dvo  2.292   02/11/09    Create explicit HandlerSet calls to  ***/
/***                            control EIM SVCMODE variable; Fix    ***/
/***                            testerprofile MxS value for code 19  ***/
/***                            with 0 units tested                  ***/
/***   dvo  2.293   03/10/09    Correctly log TW response to Q msg   ***/
/***   dvo  2.294   03/10/09    Change AddOEEEvent sprintf code to   ***/
/***                            use integer value of profileevent    ***/
/***                            instead of converting to ascii first ***/
/***   dvo  2.295   03/16/09    Add rollover support for TI_apps logs***/
/***   dvo  2.296   03/25/09    Fix strncmp size for SVCE/SVCO       ***/
/***   dvo  2.297   03/26/09    Remove LOTTYPE TestWare message      ***/
/***   dvo  2.298   03/26/09    Put SOFTBIN in TestWareBinAllUnits   ***/
/***   dvo  2.299   04/14/09    Use IgnoreAllTests to prevent any    ***/
/***                            processing in the handler comm loop  ***/
/***                            after completing an EIM EndOfTest    ***/
/***                            until the EVXA EndOfTest is complete ***/
/***                            to avoid a race condition between    ***/
/***                            EVXA and EIM                         ***/
/***   dvo  2.300   06/11/09    Correct spelling of SOFTBIN          ***/
/***   dvo  2.301   01/05/10    Change AvS to have resolution of 0.1 ***/
/***   dvo  2.302   02/06/10    Change calculation for MxS in SVC    ***/
/***                            Mode to support incrementally adding ***/
/***                            sites on gravity handlers            ***/
/***   dvo  2.303   04/28/10    Add leading space to UPDATE_SQTY     ***/
/***                            TestWare message                     ***/
/***   dvo  2.304   05/23/10    Support serial numbers in BA for more***/
/***                            handler types                        ***/
/***   dvo  2.305   06/26/10    Fix MT9918 intocontactor commands    ***/
/***   dvo  2.306   06/29/10    Add FAMILYBD_EID and LOADBD_EID      ***/
/***   dvo  2.307   06/29/10    Log USP rev to HandlerCommFails      ***/
/***   dvo  2.308   07/25/10    Fix typo in RETEST_GOOD_TESTER_COUNT ***/
/***   dvo  2.309   07/31/10    Correct logic for error messages in  ***/
/***                            TestWareCheck                        ***/
/***   dvo  2.310   07/31/10    Change TICardType to STRING          ***/
/***   dvo  2.311   08/04/10    Add BuildDateTimeString milliseconds ***/
/***                            option; Set enVision stdprogram var  ***/
/***                            TdcodeWait if Tdcode hangs           ***/
/***   ags  2.312   08/06/10    Add StripTest                        ***/
/***   dvo  2.313   08/07/10    Commented out some STRIP changes for ***/
/***                            compilability while working them out ***/
/***   dvo  2.314   08/08/10    Initialize HandlerSetIntocontactor   ***/
/***                            inquiry string to avoid false handler***/
/***                            commands                             ***/
/***   dvo  2.315   08/19/10    Stage 1 of separating out Handler    ***/
/***                            specific code to make adding new     ***/
/***                            handlers easier                      ***/
/***   dvo  2.316   08/25/10    Add ChuckID capability for all PnP   ***/
/***                            handlers                             ***/
/***   dvo  2.317   08/25/10    Change all references to new handler ***/
/***                            string return function to const char ***/
/***   dvo  2.318   08/26/10    Add missing breaks in Handler string ***/
/***                            return function                      ***/
/***   dvo  2.319   08/26/10    Fix first unit crash due to ChuckID  ***/
/***                            loop; Turn off CA/CV for Summit;     ***/
/***                            Remove HandlerGetDUTID command       ***/
/***   dvo  2.320   08/27/10    Correct ChuckID for Castle handler   ***/
/***   dvo  2.321   08/27/10    Convert times in DMessage DATALOG    ***/
/***                            LogMsg to milliseconds elapsed       ***/
/***   dvo  2.322   09/10/10    Fix MT9918 contactor disable/enable  ***/
/***                            commands to remember original enable ***/
/***                            condition; Minor change to MxS       ***/
/***                            calculation                          ***/
/***   dvo  2.323   09/16/10    Fix bugs in DATALOG timeout monitor  ***/
/***                            code                                 ***/
/***   dvo  2.324   10/12/10    Add SMSALIAS, TWMATERIALTYPE,        ***/
/***                            TW_SHIPLOT, TWSAPBATGCHNO, FACILITY, ***/
/***                            TWNUMCARDSITES, TWLOTCONTROLEVENT,   ***/
/***                            TISWRFlag and HandlerSoakTime to S   ***/
/***                            message                              ***/
/***   dvo  2.325   10/13/10    Add TestWareClearPipe to clear any   ***/
/***                            stray data off the input pipe at     ***/
/***                            startup                              ***/
/***   dvo  2.326   10/20/10    Fix GetHandlerCommandString string   ***/
/***                            bugs                                 ***/
/***   dvo  2.327   10/21/10    Fix GetHandlerCommandString crash    ***/
/***   dvo  2.328   11/17/10    Turn off verification of handler     ***/
/***                            commands for HandlerReprobe          ***/
/***   dvo  2.329   11/17/10    Add support for HandlerRedLight      ***/
/***   dvo  2.330   11/19/10    More GetHandlerCommandString string  ***/
/***                            fixes                                ***/
/***   dvo  2.331   11/19/10    Fix false "E" message (EST) that     ***/
/***                            happened when no valid units tested  ***/
/***   dvo  2.332   11/23/10    Add EOLN characters to S, E and P TW ***/
/***                            messages                             ***/
/***   dvo  2.333   12/07/10    Correct HandlerRetract/Insert for    ***/
/***                            LH4 to use intocontactor control     ***/
/***   dvo  2.334   02/15/11    Add Rasco_SO3000_RS232               ***/
/***   ags  2.335   02/17/11    Add LT9900                           ***/
/***   dvo  2.336   03/02/11    Correct check for valid CE response  ***/
/***   dvo  2.337   03/03/11    Reduce EndOfUnit string down to just ***/
/***                            the unique test time and index time  ***/
/***                            information                          ***/
/***   dvo  2.338   03/06/11    Correct average index time calc      ***/
/***   dvo  2.339   03/29/11    Add PROGRAM_ABNORMAL_EXIT to E msg   ***/
/***                            for program crashes at probe         ***/
/***   dvo  2.340   04/06/11    Add log messages for test program    ***/
/***                            error related REPROBEs               ***/
/***   ags  2.341   04/22/11    Add LFSH support functions           ***/
/***                            Add x16 site support in TW           ***/
/***   dvo  2.342   06/14/11    Log NoTouchStatus and NoTouchFlag    ***/
/***   dvo  2.343   06/21/11    Sychronize EVXA to EIM at End Of Unit***/
/***                            using BinMsgDone                     ***/
/***   dvo  2.344   06/23/11    More code rearrange to separate out  ***/
/***                            all code that is HandlerType specific***/
/***                            for future ease of maintainability   ***/
/***   dvo  2.345   06/23/11    Change TestWare DLOG loop to poll    ***/
/***                            at DFLT_POLLING_INTERVAL as the D    ***/
/***                            message is constructed to get more   ***/
/***                            accurate index time                  ***/
/***   dvo  2.346   06/24/11    Update BinMsgDone in DoBinning for   ***/
/***                            cases when TestWare is not running   ***/
/***   phb  2.347   06/27/11    Add Rasco SO2000 and Tesec 4170      ***/
/***   dvo  2.348   06/27/11    Change testerprofileerrorfile and    ***/
/***                            testtimefile to ROLLOVER             ***/
/***   dvo  2.349   07/01/11    Eliminate "Illegal site 0" error msg ***/
/***   dvo  2.350   07/08/11    Add missing else statements in       ***/
/***                            CheckForUnitsReadyP849               ***/
/***   phb  2.351   07/08/11    Update to add reprobe for Tesec_4170 ***/
/***   dvo  2.352   07/19/11    Slow polling during D messaging in   ***/
/***                            case of handler timeout; Reset poll  ***/
/***                            timer in CheckForHandlerMessages to  ***/
/***                            0 when message is found              ***/
/***   phb  2.353   07/25/11    Add Atrium 55V16, Yokogawa LT935 and ***/
/***                            Pentamaster PM60 handler types.      ***/
/***   dvo  2.354   07/26/11    Fix pollinterval code in routine     ***/
/***                            CheckForHandlerMessages              ***/
/***   phb  2.355   08/18/11    Remove strip type commands from      ***/ 
/***                            SO2000 command list                  ***/
/***   dvo  2.356   09/19/11    Passthrough ZInterfaceBd and FamilyBD***/
/***   dvo  2.357   10/16/11    Add StartOfLot override capability   ***/
/***                            for TestSPC Rule 23F                 ***/
/***   dvo  2.358   10/24/11    Remove Rule 23 override L message    ***/
/***   phb  2.359   12/06/11    Fix HS2040 BuildChuckIDList to return***/
/***                            head.chuckid where head=1-4 and chuck***/
/***                            ID=1-2                               ***/
/***   dvo  2.360   02/09/12    Do not log LBID in XYMode; Finally   ***/
/***                            fix and verify the DataLog vs Index  ***/
/***                            time issue; Reduce Index time when   ***/
/***                            HandlerMessageWaiting is TRUE        ***/
/***   phb  2.361   03/21/12    Extensive Coverity Fixes             ***/
/***   phb  2.362   03/26/12    Coverity Fix - remove null check in  ***/
/***                            GetSoftBinName and add null check in ***/
/***                            TWACProcessRequest.                  ***/
/***   dvo  2.363   04/18/12    Correct polltimer logic in function  ***/
/***                            CheckForHandlerMessage; Remove       ***/
/***                            HANDLER_INDEX_END TesterProfile call ***/
/***                            in TestingHeartBeat which caused     ***/
/***                            extra index time to be logged        ***/
/***   dvo  2.364   04/19/12    Initialize polltimer if greater than ***/
/***                            bintimer in CheckForHandlerMessage   ***/
/***   dvo  2.365   05/01/12    Correct parsing of HS2040 SiteMap    ***/
/***   dvo  2.366   05/03/12    Add RCy output to Code 19 line; Add  ***/
/***                            WaitLinkAck after sending RS232 BA   ***/
/***                            message to more correctly measure IC ***/
/***   dvo  2.367   05/17/12    Check HS2040 HeadNumber for NULL     ***/
/***                            before manipulating as a string      ***/
/***   phb  2.368   06/20/12    Add read for TempOffsetValue and     ***/
/***                            write TempOffsetValue to Testware    ***/
/***   dvo  2.369   06/28/12    Clear full_sites at end of DoBinning ***/
/***   dvo  2.370   08/08/12    Fix MAXSITES value sent to TestWare  ***/
/***                            for cases of Handler-limited sites   ***/
/***   dvo  2.371   08/09/12    Fix HS2040 crash in BuildChuckIDList ***/
/***   dvo  2.372   08/14/12    Fix HS2040 AutoReprobe counting issue***/
/***                            where HS2040 cannot manage process   ***/
/***                            of reprobing partial set of units    ***/
/***   dvo  2.373   08/14/12    Correct RIP too large bug            ***/
/***   dvo  2.374   10/02/12    Additional corrections to avoid      ***/
/***                            counting GU units as GRU also in case***/
/***                            of handlers that do not manage       ***/
/***                            reprobe units                        ***/
/***   dvo  2.375   10/17/12    Implement all rules for MAXSITE and  ***/
/***                            NUMSITES and NUMCARDSITES            ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Module : TIHandler.cxx
  Purpose: ExternalInterface file TIHandler

  Tabs set to 4

  History:
    1.00 - Michael S Holman
        -Original
    1.10 - 1999.11.18 - MSH
        -Added version message to init. Added EIM timers for polling and timeouts.
        -Added error message pop-up.
    1.10a - 1999.12.09 - MSH
        -Stop timers if P849 Error.
        -Fixed handling of serial error where bad data was received. This fix required
        adding a RECOVER state to the CheckLink table in P849_Serial.
        -Made READY timer StopTimer function call even if not polling.
        -Added code to LogError to handle P849 errors and try to keep the interface
        going if possible (reverts to CheckLink mode on error).
    1.20 - 1999.12.08 - MSH (unreleased)
        -Added EVX streams output for logging and error messages.
        -Added support for this to run as default EIM.
        -Removed "&& Polling" from if() statement for ready timer in ExtIntfTimerExpire.
    1.20 - 2000.01.12 - MSH - TIPI
        -Changed default cfg file to include standard TI path.
        -Removed non-timer code in #ifdef sections.
        -Removed requirement for a Reset to clear an error.
        -Added log to handlercommfails file. (format is not correct yet)
        -Changed default dump bin to 99.
        -Added isProgramLoaded() call in Init to set the TestProgramLoaded flag.
        -Added post bin polling delay to allow handler time to work.
        -Removed support for old cfg env var name (TI_ASP_HANDLER_CFG_FILE).
        -Made the CheckLink mode poll at a slower rate than the regular polling rate.
    1.21 - 2000.01.21 - MSH
        -Added close/re-init serial to recover from I/O errors.
        -Added code to get loaded sites info in EndLoadTestProg. Added DeletingTestProg
         entry point to support this.
        -Changed error logging so that banner is only printed once for each new error.
        -No banner in comms fail log file; added transaction stats and hostname.
        -Changed comms fail log to open the log file in append mode (was write).
        -Added ExtIntfSendCommand and ExtIntfGetData to support pass-through communication
         with the handler.
        -Added simulated receive and send errors to test error handling in sim mode.
    1.22 - 2000.02.22 - MSH
        -Fixed problem where a comms error during binning will result in the part being
         re-tested. This causes a count difference between the tester and the handler.
    1.23 - 2000.03.16 - MSH
        -Minor change to update simulate functions to new naming convention (all pure
         simulations functions to start with Sim or sim_). P849_Serial.hxx and io-util.hxx
         were modified for this rev.
    1.30 - 2000.09.08 - MSH
        -This version should bring everything back into line on one current version.
        -Added InstanceCount with associated clean up code for file descriptors. This was
         already in the 1.20a and MT9308 branch of EIM revisions.
        -Added support for MT9308.
        -Made timer id fix for two headed systems. The timer ids must be head specific.
        -Requires P849_Serial module changes to provide better two head support:
            -Added CheckLinkNoWait (used in this EIM) to do a read char on serial port
             and THEN do a send afterwards. This is so that there is no delay when the
             handler is not responding.
            -Added configurable CheckLinkTimeout.
        -SetPollingTimer following a handler restart was using a fixed polling interval
         instead of the configurable value.
        -Added slow polling mode after a handler timeout so that the EIM instance will
         not tie up the CPU doing polls. This is important for two headed systems. There
         may be a delay on the other head for the handler timeout period.
        -Added some LOGENTRY debug messages.
        -A HandlerTimeout_ms value of 0 now disables handler timeout.
        -Added HT command to force a handler timeout.
        -Added NotifyEvent function (use for OEE).
        -Changed the way the host name is obtained.
        -Added support for per head configuration.
        -Fixed HandlerVerify.
        -Added Print_Statistics config option.
        -Added print out of head number in messages if more than one head.
.         1.31 - 2000.09.25 - ABM
                 - Added Polling Enabled switch to stop polling when needed.
                 - Copied the response from message buffer to a response buffer so that
                   responses can be accessed from outside of EIM.
To do:
    -Support reprobe by reading configurable spec variable (check on access), to find the
    hw bin numbers that require reprobe. Whenever a part is binned to one of these bins
    it should be reprobed "AE x reprobe" (where x=a,b...). Add reprobe counter.
    -Fix format of handlercommfails logging.
    -writeln appears to cause a seg vio when too many characters are in the string it is
    to print (100 will crash it). Currently have a work-around in place using static buffer.
    -Need array for bin test times.
    -Check the second index time (looks like 2x what it should be)
    -Get bin counts so that we can calc the avg bin test time
    -Get sw bin name so that it can be logged
    -Add OEE
    -When flush send is available change P849 state tables so that SEND_ENQ will go to
     RECOVER on a fatal failure.
******************************************************************************************
 NOTES:
Requirements:
============
Requires enVision release R10.3.1 Nov.18 or later.
Until R10.3.2 there may be timer error messages displayed in the EIM output.

Compiling:
=========
 To compile the EIM for:
    DEBUG use     : setenv LOCAL_CFLAGS "-DDEBUG".
Then run the make command. If switching from one compilation option to another
all of the object files (*.o, *.evso) must be deleted before running make.

Physical Connection:
===================
The handler interface requires a null modem cable connection (pins 2 & 3
swap over). On the handler use the connector labeled "RS-232 MODEM". The
handler must be in P849 mode.

EIM Configuration:
=================
The EIM can read a configuration file when it initializes. Using a
configuration file can customize the EIM operation. However, even without a
configuration file it will use default values that will work in most cases.
You can place the file anywhere and call it anything you like. Just set the
environment variable HANDLER_CFG_FILE to the full path and file name of the
file.

EIM/Handler Debug:
=================
Messages from the EIM can be logged to a file by setting the environment
variable HANDLER_LOG_FILE to the desired path/filename. This should only be
used for debugging since it will slow down EIM operations. The EIM can be
compiled for three types of operation: Production, Debug, Simulation.
Normally it would be compiled for production. If compiled for debug, extra
messages will be printed on the EIM output (stderr by default or redirected
via the HANDLER_LOG_FILE environment variable).

Debug macros such as DBG_VAL, DBG_MSG, P849_SIM_RECV etc. are compiled away in
vproduction (no execution time, memory or file size penalties).

Misc:
====
OperationalTimer starts at test initiation; elapsed time is read at EndOfTest (this is
the test time). Elapsed is read after the bin and again after the verify. If the verify
was a non event then give the interval read after the bin command as the communications
time, otherwise send the time after the verify is completed (comm time will thus represent
true dead time). The elapsed is also read after the next positive result CE (part(s) ready)
and this is used as the index time (note this is unavailable for the first device).
******************************************************************************************/
 

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <math.h>

#include <sys/types.h>    // umask etc.
#include <sys/stat.h>    // umask etc.

#include "std_globs.hxx"
#include "debug_goodies.hxx"
#include "TIFileIO.hxx"
#include "TITypes.hxx"
#include "TITypeLists.hxx"
#include "P849_Serial.hxx"
#include "TWAC.hxx"
#include "event_timeout.hxx"
#include "cfg_profile.hxx"
#include "zstr.hxx"
#include "TIHandler.hxx"
#include "TIHandler.mid"
#include <EVX_StreamLookup.hxx>
#include <EVO_Option.hxx>
#include "VarIterator.hxx"
#include "DataCheck.hxx"

#include "Revision.cxx"
const char        STR_MODULE_NM[]    = "TIHandler";

const char*     STR_REV_NUM     = StdProgRev;
const char      STR_REV_DATE[]  = "02/27/05";
const char*     BINCOUNTFILE    = "/tmp/Bincount.txt";
const int       POSTCMDWAIT     = 10;   // ms
const int       NOWAIT_MS       =  0;   // ms
const int       MAXPROGNAME     = 28;   // Max length of PROG= for TestWare
const int       TYPSTRLEN       = 256;  // Length of a typical string for names of things
const int       MAXINSERTIONS   = 2;    // Maximum number of insertions for immediate retest (1 is no reinsert)
const int       EMPTY_STR_OK    = 1;    // Used in HandlerQuery with "CE"
const int       MIN_TEST_CYCLES_BETWEEN_HEARTBEAT = 5;
const int       P849_EMPTY_RESPONSE_DELAY = 2000;   // milliseconds

//!!! these should come from a standard include
const char      *TWPDLRecordName = "TWPDLData";
const long      TestWareMaxLength = 4096;
const int       TestWareCheckLength = TestWareMaxLength-10;
const char      *PinRecordName = "PinData";
const char      *TWPDLPRecordName = "TWPDLPMsgData";

// Configuration defaults and strings

#define TWAC_ACK                      0x06
#define TWAC_NACK                     0x15

const char    STR_OPVAR_NM_OPTIONS[]               = "Handler_Options";

// General defaults and operational values
const long  DFLT_TESTSTART_TIMEOUT         = 20000;               // ms - max time to wait for TestStart to happen
const long  DFLT_HNDLR_TIMEOUT             = 2000;                // ms - max time waiting for a part
const long  DFLT_PRBR_TIMEOUT              = 1000;                // ms - max time waiting for a part
const long  DFLT_AUTOZ_TIMEOUT             = 100000;              // ms - max time waiting for next AutoZ "Z" message from TWAC
const long  DFLT_POLLING_INTERVAL          = 40;                  // ms - normal polling interval
const long  DFLT_SLOWPOLLING_INTERVAL      = 1000;                // ms - slow polling interval (after handler timeout)
const int   DFLT_DUMP_BIN                  = MAX_HANDLER_BIN;     // bin used to dump parts
const int   DFLT_EXCEED_BIN                = MAX_HANDLER_BIN;     // bin used if max bin number is exceeded
const int   FTINDEXMIN                     = 300;                 // Minimum expected index time at FT in ms
const int   PROBEINDEXMIN                  = 150;                 // Minimum expected index time at Probe in ms
const int   NO_REPROBE_BIN                 = -99;                 // means no reprobe bin was set
const int   MAX_TRIES_CA                   = 5;                   // max number of tries sending a CA looking for success
const long  RETRY_DELAY_CA                 = 200;                 // ms - base delay after a CA that returns an "unsuccessful" code
const long  CHECKLINK_DELAY                = 1000;                // ms - poll interval when waiting for connection
const long  BINCOMMSERR_DELAY              = 1000;                // ms - recovery periodic delay after a comms error interrupts binning
const long  LOOPBACK_CYCLE_TIME            = 3000;                // ms - loopback test cycle time between sends
const long  LOOPBACK_SLEEP_TIME            = 20;                  // ms - loopback test loop sleep time

// Serial - Default values
const char  STR_DFLT_COMMS_BUS[]           = "PH";
const char  STR_DFLT_COMMS_CFG[]           = "9600,8,N,1";
const long  DFLT_SER_HNDSHK_TIMEOUT        = 3000;                // ms
const long  DFLT_SER_MSG_CHAR_TIMEOUT      = 3000;                // ms
const long  DFLT_SER_MSG_TOTAL_TIMEOUT     = 5000;                // ms
const int   DFLT_SER_RETRY_DELAY           = 10;                  // ms
const int   DFLT_SER_MAX_RETRIES           = 10;
const int   DFLT_SER_MAX_RECOVERIES        = 3;
const char  DFLT_EVX_STREAMS[]             = "EV_DLOG";


// misc
const boolean    DFLT_ENABLELOGIO        = FALSE;
const size_t    DFLT_BUF_SIZE             = 256;

const long      HEARTBEATPERIOD         = 300000;   // ms


const char    STR_EVXA_FAIL[]    = "EVXA FAILURE!!";
// AutoZ log for 3D logfile
static char ZHtArray[1028][ev_MaxSite+1][5];
static int  TotalPins[ev_MaxSite+1];
static int  TotalPinsAllSites;
static char overtravel[10];
static char FirstTouch[20];
static char AllTouch[20];
static char FinalSetting[20];
static int gotfirsttouch=0;
static int firsttouchzht=0;
static char AbsFirstTouch[20];
static char AbsAllTouch[20];
static char sitemap[ev_MaxSite+1][20];
static char AbsFinalTouch[20];
static boolean resetfirsttouchdone=FALSE;
static boolean sitemapinit = FALSE;

// Extra TestWare message variables
static char TIChuckID[ev_MaxSite+1][20];            // Array of ChuckID indexed by SITE

// TW Pipe error control
boolean twpipemsg = FALSE;
boolean HandlerMessageWaiting = FALSE;

// static class variables
int     TIHandler::InstanceCount = 0;

// XYMode control
boolean XYMode = FALSE;

// SVCMODE control
boolean SVCMODE = FALSE;

//
int  SaveReprobeBin[ev_MaxSite+1];
int  TWStepNum = 0;
static int current_poll_interval = 0;
static boolean IgnoreAllTests = FALSE;
char LoadBoardID[256]="";
char TITestArea[256]="";
boolean RetractState = FALSE;
boolean HandlerCommLogEnable = FALSE;

void LogError(const char * fmt, ...)
{
    char DateTime[DATETIME_BUF_SIZE];
    time_t tt = time(0);
    strftime(DateTime, DATETIME_BUF_SIZE-1, "%d %b %Y %H:%M:%S", localtime(&tt));

    char MsgBuf[ERROR_BUF_SIZE];
    int nPrinted = sprintf(MsgBuf, "%s: %s ERROR: ", STR_ERROR_BANNER, DateTime);
    if (fmt)
    {
        va_list argp;
        va_start(argp, fmt);
        nPrinted += vsprintf(&MsgBuf[nPrinted], fmt, argp);
        va_end(argp);
    }
    cerr << MsgBuf << "\n";
}


int zero_round(float val)
{
  return (int) (val > 0 ? val+0.5 : val-0.5);
}


//////////////////////////////////////////////////////////////////////////////
//        EIM Support Functions
//////////////////////////////////////////////////////////////////////////////



// This is used because getOpVar bug causes seg vio if called after reset.
// Returns 0 if opvar is not found.
OpVarStruct* TIHandler::LookupOpVar(ProgramControl *program, const char* name)
{
    int num_opvars = program->getNumOpVars();
    if (EVXA_ChkError(program, "getNumOpVars")) { return 0; }
    if (num_opvars > 0)
    {    OpVarStruct *pov = program->getOpVarList();
        if (EVXA_ChkError(program, "getOpVarList")) { return 0; }
        for (int i = 0; i < num_opvars; i++, pov++)
        {    if (strcmp(pov->name, name) == 0)
            {    return pov;
            }
        }
    }
    return 0;
}



// Returns default_val if opvar is not found.
const char* TIHandler::GetOpVarStr(ProgramControl *program, const char* name, const char* default_val)
{
    OpVarStruct *pov = LookupOpVar(program, name);
    return (pov) ? pov->value_expression : default_val;
}



// Timer function

boolean TIHandler::PeriodicTimer_ms(int timerId, long timer_msec)
{
    if (timer_msec <= 0) { return FALSE; }
    ldiv_t rslt = ldiv(timer_msec, MSEC_TO_SEC_DENOM);
    return CreateTimer(timerId, Head, rslt.quot, rslt.rem * MSEC_TO_NSEC_MULT, TRUE);

}

boolean TIHandler::IsBlankStr( char* datastr )
{
  return(strspn(datastr, " ") == strlen(datastr));

}

int TIHandler::GetMaxSiteCount()
{
  int maxsites;

  if  (MaxSitesByHandler[HandlerType] < num_loaded_sites)       // Then look for possible overrides
  {
     maxsites = MaxSitesByHandler[HandlerType];                 // Handler Type limitation
  }
  else if (TWNumCardSitesVal < num_loaded_sites)
  {
    maxsites = TWNumCardSitesVal;
  }
  else
  {
    maxsites = num_loaded_sites;                                  // Initialize maxsites
  }
  return maxsites;
}



/*****************************************************************************
* *** init_local_member_data ***
*
*  DESCRIPTION:
*    Called by the constructor to allocate class resources and initialize.
*****************************************************************************/
void TIHandler::init_local_member_data()
{
    full_sites = new int[ev_MaxSite + 1];
    reinsert_sites = new int[ev_MaxSite + 1];
    firstpass_pass_sites = new int[ev_MaxSite + 1];
    tested_sites = new int[ev_MaxSite + 1];
    selected_sites = new int[ev_MaxSite + 1];
    xcoords = new int[ev_MaxSite + 1];
    ycoords = new int[ev_MaxSite + 1];
    StartOfStrip = 0;
    EndOfStrip   = 0;
    orloc        = 0;
    xoffset_from_site1 = new float[ev_MaxSite + 1];
    yoffset_from_site1 = new float[ev_MaxSite + 1];
    TWxoffset_from_site1 = new int[ev_MaxSite + 1];
    TWyoffset_from_site1 = new int[ev_MaxSite + 1];
    for (int i=0; i <= ev_MaxSite; i++)
    {   full_sites[i] = 0;
        reinsert_sites[i] = 0;
        firstpass_pass_sites[i] = 0;
        tested_sites[i] = 0;
        selected_sites[i] = 0;
        xcoords[i] = 0;
        ycoords[i] = 0;
        switch (i)
        {
            case 0 :
            case 1 :
                xoffset_from_site1[i] = 0;        // Reported by TWAC
                yoffset_from_site1[i] = 0;        // Reported by TWAC
                TWxoffset_from_site1[i] = 0;        // Reported by TWAC
                TWyoffset_from_site1[i] = 0;        // Reported by TWAC
                break;
            default:
                xoffset_from_site1[i] = i*1;      // For diagonal probe cards,
                yoffset_from_site1[i] = i*1;      // up and to the right. 
                TWxoffset_from_site1[i] = i*1;      // For diagonal probe cards,
                TWyoffset_from_site1[i] = i*1;      // up and to the right. 
                break;
        }
        SaveReprobeBin[i] = NO_REPROBE_BIN;
    }


    // see ExtIntfInit for remaining initialization of variables
    user_reset          = FALSE;
    num_loaded_sites    = 0;
    current_insertion   = 0;
    HandlerCommState    = NO_LINK;
    Polling             = FALSE;
    Error               = FALSE;
    LinkEstablished     = FALSE;
    EnableMessages      = TRUE;
    LogMessages         = TRUE;
    ProgramInitiatedStart = FALSE;
    DefaultEim          = FALSE;
    TestProgramLoaded   = FALSE;
    VerifyCommandAction    = TRUE;
    VerifyCommandString    = TRUE;
    HandlerTimeoutEvent    = FALSE;
    DataProcessingEvent    = FALSE;
    ProductionMenuEvent    = FALSE;
    ProgramLoadComplete = FALSE;
    UnitWaitAfterMenu   = FALSE;
    PollingEnabled        = TRUE;
    BinningIncomplete    = FALSE;
    IsStripHandler       = FALSE;
    CurrentTestWareState= NoMessage;

    TestHeadConn = 0;
    pLogStream = &cerr;
    pLogFileStream = 0;

    HandlerTimeout_ms = 0L;
    PollingInterval_ms = 0L;
    PostBinDelay_ms = 0L;

    strcpy(HandlerID, "");
    strcpy(HandlerSWRev, "");

    DumpBin = 0;
    MaxBin = 0;
    ExceedBin = 0;
    Head = 0;

    EvxStreams = EV_DLOG;

    TesterProfileClearAll();
    NumSitesTested = 0;

    IntToAscii = new numtoa;

    TWACValidRequests[0] = "SETUP"; TWACRespFunctions[0] = &TIHandler::TWACSendInfo;
    TWACValidRequests[1] = "TS";    TWACRespFunctions[1] = &TIHandler::TWACTestStart;
    TWACValidRequests[2] = "BOW";   TWACRespFunctions[2] = &TIHandler::TWACStartOfWafer;
    TWACValidRequests[3] = "EOW";   TWACRespFunctions[3] = &TIHandler::TWACEndOfWafer;
    TWACValidRequests[4] = "ZSETUP";TWACRespFunctions[4] = &TIHandler::TWACZSetup;
    TWACValidRequests[5] = "ZTEST"; TWACRespFunctions[5] = &TIHandler::TWACZTest;
    TWACValidRequests[6] = "ZPINS"; TWACRespFunctions[6] = &TIHandler::TWACZPins;
    TWACValidRequests[7] = "ZDONE"; TWACRespFunctions[7] = &TIHandler::TWACZDone;
        
    PendingOEEMessages.reset();
    *EndOfUnitBuffer = '\0';

    WaitingResponse = FALSE;
    TestInProgress = FALSE;

    InstanceCount++;        // keep track of EIM instances
}



/*****************************************************************************
* *** free_local_member_data ***
*
*  DESCRIPTION:
*    Called by the destructor to clean up.
*****************************************************************************/
void TIHandler::free_local_member_data( void )
{
    LogMsg("EIM instance terminating on host:%s head:%d Instance:%d", TesterName, Head, InstanceCount);
    if (WaitingResponse)
    {    LogTestWareError("Unexpected EIM termination during comms", "", 0);
    }

    if (full_sites)
    {    delete[] full_sites;
        full_sites = 0;
    }
    if (reinsert_sites)
    {    delete[] reinsert_sites;
        reinsert_sites = 0;
    }
    if (firstpass_pass_sites)
    {    delete[] firstpass_pass_sites;
        firstpass_pass_sites = 0;
    }
    if (tested_sites)
    {    delete[] tested_sites;
        tested_sites = 0;
    }
    if (selected_sites)
    {    delete[] selected_sites;
        selected_sites = 0;
    }
    if (xcoords)
    {    delete[] xcoords;
        xcoords = 0;
    }
    if (ycoords)
    {    delete[] ycoords;
        ycoords = 0;
    }
    if (xoffset_from_site1)
    {    delete[] xoffset_from_site1;
        xoffset_from_site1 = 0;
    }
    if (yoffset_from_site1)
    {    delete[] yoffset_from_site1;
        yoffset_from_site1 = 0;
    }
    if (TWxoffset_from_site1)
    {    delete[] TWxoffset_from_site1;
        TWxoffset_from_site1 = 0;
    }
    if (TWyoffset_from_site1)
    {    delete[] TWyoffset_from_site1;
        TWyoffset_from_site1 = 0;
    }
    if (pLogFileStream)
    {    delete pLogFileStream;
        pLogFileStream = 0;
    }
    delete(IntToAscii);
    InstanceCount--;        // keep track of EIM instances
    if (HandlerCommClass == RS232Handler)
    {
        if (!InstanceCount && P849.GetSerial())
        {    // to avoid serial port hang remove fd from select loop on last instance destruct
            RemoveStreamFromServer(P849.GetSerial()->get_fd());
        }
    }
}


void TIHandler::HandleP849Error()
{
  ms_sleep(P849_EMPTY_RESPONSE_DELAY);
  P849.ClrError();
  P849.FlushSend();
  P849.FlushRecv();
}

void TIHandler::ClearStopReasons()
{
    DataProcessingEvent = FALSE;
    ProductionMenuEvent = FALSE;
    ProgramLoadComplete = FALSE;
    UnitWaitAfterMenu    = FALSE;
}


/*****************************************************************************
* *** HandlerSet ***
*
*  DESCRIPTION:
*    Sends a "set" type command to the handler. These are non-query commands.
*    Successful completion of the command is verified via HandlerVerify.
*****************************************************************************/
boolean TIHandler::HandlerSet(const char* cmd, VerifyHandlerMessage verify)
{
    HandlerMessageWaiting = FALSE;
    switch (HandlerCommClass)
    {
        case RS232Handler : 
            LogHandlerComm(1, cmd);
            if (!P849.Send(cmd))
            {   LogMsg("HandlerSet Failed %s %s",cmd, P849.GetErrorMsg());
                return FALSE;
            }
            break;
        case TWACHandler :
            if (!TWACProber->Send(cmd))
            {   LogMsg("HandlerSet Failed %s %s", cmd, TWACProber->GetErrorMsg());
                return FALSE;
            }
            break;
        default : 
            LogMsg("1. Unsupported Handler Type %d in HandlerSet. Command %s", HandlerType, cmd);
            return FALSE;
    }
    if (verify == Verify) { HandlerVerify(cmd); }
    return TRUE;
}



/*****************************************************************************
* *** HandlerQuery ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean TIHandler::HandlerQuery(const char* cmd, char* response, int responseNeeded)
{
    const int MAXTRIES = 2;
    const int P849_RESPONSE_REQ_TRIES = 5;
    const int P849MAXTRIES = 2;
    const long RETRY_DELAY_ms = 5;
    const int USER_LOG_INTERVAL = 1000;   // Number of RETRY_DELAYs to wait between user notifications
    int usernotify = 0;
    ms_timer response_time;
    int rtnval;
    boolean is_wait = FALSE;
    boolean recvok;
    boolean cmdok = FALSE;
    int ii;
    int resp_req_tries;
    strcpy(response, "");
  
    HandlerMessageWaiting = FALSE;
    if (responseNeeded == 1) { resp_req_tries = 1; }
    else { resp_req_tries = P849_RESPONSE_REQ_TRIES; }
    for (ii=1; ii<= MAXTRIES; ii++) 
    {
        switch (HandlerCommClass)
        {
            case RS232Handler : 
                for (int jj=1; jj<= resp_req_tries; jj++)
                {
                  for (int kk=1; kk<=P849MAXTRIES; kk++) 
                  { 
                    LogHandlerComm(1, cmd);
                    if (recvok = P849.SendAndRecv(cmd)) { break; } 
                    else { HandleP849Error(); }
                  }
                  if (recvok) 
                  { 
                    strcpy(response, P849.GetRecvMsg()); 
                    LogHandlerComm(0, response);
                  }
                  else
                  {
                    LogError("HandlerQuery Failed Send %s", cmd);
                    strcpy(response, "");
                    LogHandlerComm(0, "RESPONSEFAIL");
                  }
                  if ((*response != '\0') || (responseNeeded == 1)) { break; }
                  ms_sleep(P849_EMPTY_RESPONSE_DELAY);
                }
                break;
            case TWACHandler :
                WaitingResponse = TRUE;
                rtnval = TWACProber->SendAndRecv(cmd);
                response_time.start();
                while ((rtnval == 2))
                {     ms_sleep(RETRY_DELAY_ms);
                      rtnval = TWACProber->Recv();
                      usernotify++;
                      if ((usernotify % USER_LOG_INTERVAL) == 0)
                      {
                        if (!is_wait) // log only once
                        {    LogTestWareError("Waiting on TWAC response", cmd, rtnval);
                             is_wait = TRUE;
                        }
                        NotifyUser("Waiting on TWAC response"); // keep bugging user till they fix it (no other way out of this loop!)
                      }
                }
                if (is_wait) // log the recovery
                { zstr recmsg;
                  recmsg << "TWAC responded after " << response_time.elapsed() << " milliseconds";
                  LogTestWareError(recmsg, cmd, rtnval);
                }
                WaitingResponse = FALSE; // make sure this is after the recovery log
                if (rtnval == 0)
                {   LogError("HandlerQuery Failed Send : %s", cmd);
                   return FALSE;
                }
                else if (rtnval == 1) 
                {     strcpy(response, TWACProber->GetRecvMsg());
                }
                break;

            default : 
               LogMsg("2. Unsupported Handler Type %d in HandlerQuery. Command %s", HandlerType, cmd);
               return FALSE;
        } // switch

        if (HandlerVerify(cmd)) 
        { 
          if (ii > 1) { LogMsg("Command %s took %d tries to complete", cmd, ii); }
          cmdok = TRUE;
          break;
        }
        else
        { 
          ms_sleep(BINCOMMSERR_DELAY); 
        }
    } // for
    if (!cmdok) { LogMsg("Command %s failed after %d tries", cmd, ii-1); }  // -1 because for loop increments an extra time to determine fail
    return TRUE;
}

void TIHandler::HandlerGetChuckID()
{
    char response[HANDLERSTRSIZE];
    char inquiry[HANDLERSTRSIZE];
    memset(inquiry,0x00,sizeof(inquiry)); 
    strncpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerChuckID),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response);
      BuildChuckIDList(HandlerType, response, TIChuckID);
    }
}

void TIHandler::HandlerErrorClear()
{
    char cmd[HANDLERSTRSIZE];
    HandlerMessageWaiting = FALSE;
    memset(cmd,0x00,sizeof(cmd)); 
    strncpy(cmd, GetHandlerCommandStrings(HandlerType, HandlerClearError),sizeof(cmd)-1);
    if (strlen(cmd) > 0)
    {
      P849.Send(cmd);
    }
}

void TIHandler::HandlerGetDeviceID(ProgramControl *program)
{
    char handlerdevid[HANDLERSTRSIZE] = "";
    char senddevid[HANDLERSTRSIZE] = "";
    char inquiry[HANDLERSTRSIZE];
    
    memset(inquiry,0x00,sizeof(inquiry)); 
    strncpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerDeviceID),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, handlerdevid);
      strcpy(senddevid, "'");
      strcat(senddevid, handlerdevid);
      strcat(senddevid, "'");
      if (program->setExpression("TIMaterialID.Typ.TIGlobalTypes", senddevid) != EVXA::OK)
      {
        LogMsg("FAILed to set TIMaterialID");
      }
    }
}


/*****************************************************************************
* *** HandlerVerify ***
*
*  DESCRIPTION:
*    Checks to see tha the last command (string should be passed in cmd)
*    executed properly. Verifies both that the last command was successful
*    and that the last command the handler received matches the one sent.
*    This routine also collects the handler communications time. If the
*    CA gets a non-success code then the time will reflect the extra delay
*    required to wait for a good response.
*****************************************************************************/
boolean TIHandler::HandlerVerify(const char* cmd, int mswait)
{
        char recvmsg[HANDLERSTRSIZE];
        const int CV_RETRIES = 2;
        boolean cvstatus;
        char checkerr[HANDLERSTRSIZE];
        char echocmd[HANDLERSTRSIZE];
        memset(checkerr,0x00,sizeof(checkerr)); 
        memset(echocmd,0x00,sizeof(echocmd)); 
        strncpy(checkerr, GetHandlerCommandStrings(HandlerType, HandlerCheckError),sizeof(checkerr)-1);
        strncpy(echocmd, GetHandlerCommandStrings(HandlerType, HandlerEchoCmd),sizeof(echocmd)-1);

        HandlerMessageWaiting = FALSE;
        if (strlen(checkerr) > 0)
        {
              if (VerifyCommandAction)
                {
                  int CAStatus = 0;
                  int count;
                  ms_sleep(mswait);
                  for (count = 0; count < MAX_TRIES_CA; count++)
                    {    
                      LogHandlerComm(1, checkerr);
                      if (!P849.SendAndRecv(checkerr))
                        {  LogError("SendAndRecv failed doing CA after msg %s", cmd);
                           LogHandlerComm(0, "CA_FAIL");
                           return FALSE;
                        }
                        CAStatus = atoi(P849.GetRecvMsg());
                        LogHandlerComm(0, P849.GetRecvMsg());
                        if ((CAStatus == 0) || (CAStatus == 1) || (CAStatus == 2) ||
                            (CAStatus == 3) || (CAStatus == 4) || (CAStatus == 5))
                        {  break;
                        }
                        ms_sleep(RETRY_DELAY_CA * count);
                    }
                   if (CAStatus != 0)
                     {  
                        for (int ii=1; ii<=CV_RETRIES; ii++)
                        {
                          LogHandlerComm(1, echocmd);
                          cvstatus = P849.SendAndRecv(echocmd);
                          if (cvstatus) { break; }
                          else { HandleP849Error(); }
                        }
                        if (not cvstatus)
                        {  LogError("SendAndRecv failed doing CV after msg %s", cmd);
                           LogHandlerComm(0, "CV_FAIL");
                           return FALSE;
                        }
                        memset(recvmsg,0x00,sizeof(recvmsg)); 
                        strncpy(recvmsg, P849.GetRecvMsg(),sizeof(recvmsg)-1);
                        LogHandlerComm(0, recvmsg);
                        HandlerErrorClear();
                            
                        LogMsg("Command verify failed: CAStatus = %d: sent: \"%s\"; read: \"%s\"", CAStatus, cmd, recvmsg);
                        return FALSE;
                     }

                   if (count > 0) 
                     {
                       LogMsg("SendAndRecv CA took %d tries", count);
                     }
                // verify before reporting command failure in case it was badly communicated
                   if ((CAStatus == 0) && VerifyCommandString)
                    {
                      for (int ii=1; ii<=CV_RETRIES; ii++)
                      {
                        LogHandlerComm(1, echocmd);
                        cvstatus = P849.SendAndRecv(echocmd);
                        if (cvstatus) { break; }
                        else { HandleP849Error(); }
                      }
                      if (not cvstatus)
                      {  LogError("SendAndRecv failed doing CV verifying message %s", cmd);
                         LogHandlerComm(0, "CV_FAIL");
                         return FALSE;
                      }
                      memset(recvmsg,0x00,sizeof(recvmsg)); 
                      strncpy(recvmsg, P849.GetRecvMsg(),sizeof(recvmsg)-1);
                      LogHandlerComm(0, recvmsg);
                      if (strcmp(cmd, recvmsg) != 0)
                      {  LogMsg("Command verify string failed: CAStatus = %d: sent: \"%s\"; read: \"%s\"", CAStatus, cmd, recvmsg);
                         return FALSE;
                      }
                    }
                }
        }
        return TRUE;

}


/*****************************************************************************
* *** HandlerBin ***
*
*  DESCRIPTION:
*    Sends the bin command to the handler to bin one site. 
*****************************************************************************/
boolean TIHandler::HandlerBin(char* bin_message)
{
    char twacresp[20];
    boolean rtnval;

    switch (HandlerCommClass)
    {
        case RS232Handler: 
            rtnval = HandlerSet(bin_message, NoVerify);
            ms_sleep(POSTCMDWAIT);
            if (!P849.WaitLinkAck(CHECKLINK_DELAY))              // Single Wait for ENQ/ACK sequence up to 1s to measure COMM time correctly
            {
              LogError("P849 HandlerBin response error in wait for ENQ/ACK sequence");
            }
            break;
        case TWACHandler:
            if (rtnval = HandlerQuery(bin_message, twacresp)) {
                if (!(rtnval = (int(twacresp[0]) == TWAC_ACK)))
                    LogMsg("TE message did not receive ACK. Query state : %d. Resp : %s", rtnval, (int(twacresp[0] == TWAC_NACK) ? "NACK" : twacresp));
            }
            else LogMsg("HandlerQuery FAILED");
            break;
        default:
            rtnval = TRUE;
    }
    return rtnval;
}


/*****************************************************************************
* *** GetReprobeInhibitList ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::GetReprobeInhibitList(ProgramControl *program)
{
  char tempstr[DFLT_BUF_SIZE];
  char *binnumstr;
  int  ii;
  int  binnum;

  for (ii=0;ii<=MAXHARDBIN;ii++)              // Initial condition, all inhibited
    ReprobeInhibitedList[ii] = TRUE;
  memset(tempstr,0x00,sizeof(tempstr)); 
  strncpy(tempstr, GetTestProgramExpression(program, "TIReinsertBinList.Meas", EVX_SHOW_VALUE),sizeof(tempstr)-1);
  if (strlen(tempstr) > 0) {
    if ((binnumstr = strtok(tempstr, ":,")) != NULL)
      do {
         binnum = atoi(binnumstr);
         if ((binnum > 0) && (binnum <= MAXHARDBIN))
           ReprobeInhibitedList[atoi(binnumstr)] = FALSE;
         else
           LogMsg("ERROR : Bad BIN number in TIReinsertBinList : %s", binnumstr);
      } while ((binnumstr = strtok(NULL, ":,")) != NULL);
  }
  else {
    memset(tempstr,0x00,sizeof(tempstr)); 
    strncpy(tempstr, GetTestProgramExpression(program, "TINoReinsertBinList.Meas", EVX_SHOW_VALUE),sizeof(tempstr)-1);
    if (strlen(tempstr) > 0) {
      for (ii=0;ii<=MAXHARDBIN;ii++) 
        ReprobeInhibitedList[ii] = FALSE;
      if ((binnumstr = strtok(tempstr, ":,")) != NULL)
        do {
          binnum = atoi(binnumstr);
          if ((binnum > 0) && (binnum <= MAXHARDBIN))
            ReprobeInhibitedList[atoi(binnumstr)] = TRUE;
          else
            LogMsg("ERROR : Bad BIN number in TINoReinsertBinList : %s", binnumstr);
        } while ((binnumstr = strtok(NULL, ":,")) != NULL);
    }
  }
}


/*****************************************************************************
* *** ReprobeInhibited ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean TIHandler::ReprobeInhibited(int hwbin)
{
  if ((hwbin > 0) && (hwbin <= MAXHARDBIN))
  {
    if (ReprobeInhibitedList[hwbin]) return TRUE;
  }
  else
    LogMsg("ERROR : Illegal hwbin in ReprobeInhibited %d", hwbin);
  return FALSE;
}

/*****************************************************************************
* *** CheckValidSites ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean TIHandler::CheckValidSites(ProgramControl *program, const int *handler_selected_sites, const char* hstr)
{
  int *program_selected_sites;
  boolean result = FALSE;
  program_selected_sites = program->getSelectedSites();
  if (EVXA_ChkError(program, "getSelectedSites in CheckValidSites")) { return result; }
  for (int ii=1; ii <= num_loaded_sites; ii++) 
  {
    if (handler_selected_sites[ii])
    {
      if (!program_selected_sites[ii])
      {
        LogMsg("WARNING : HandlerString /%s/ attempted test in site %d not enabled in test program", hstr, ii);
        result = FALSE;
      }
    }
  }
  return result;
}

/*****************************************************************************
* *** CheckForReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean TIHandler::CheckForReprobe(ProgramControl *program, int swbin, int hwbin, int pass, int site, int currinsert)
{
    boolean reinsertunit;

    if (currinsert== 1)                             // Reinit the saved bin for first insertion only
    {
      SaveReprobeBin[site] = NO_REPROBE_BIN;
    }

    if (HandlerCommClass == HandTestHandler) 
    {    return FALSE;
    }

    if (user_reset)
    {    
        SaveReprobeBin[site] = -3;
        LogError("REPROBE: SITE = %d : SWBIN = %d : HWBIN = %d due to TESTER RESET", site, swbin, hwbin);
        return TRUE;
    }

    if (ManualStartTest)
    {   
        SaveReprobeBin[site] = -2; 
        return TRUE;
    }

    if (hwbin <= 0)
    {   
        SaveReprobeBin[site] = hwbin; 
        LogError("REPROBE: SITE = %d : SWBIN = %d : HWBIN = %d due to BAD HWBIN", site, swbin, hwbin);
        return TRUE;
    }

    if ( program->getOverride() != EVX_FilterOff)
    { 
      NotifyUser("ERROR : Override must be turned off when binning parts. Reprobing parts.");   
      SaveReprobeBin[site] = -4;
      LogError("REPROBE: SITE = %d : SWBIN = %d : HWBIN = %d due to OVERRIDE ON", site, swbin, hwbin);
      return TRUE;
    }

    if (currinsert >= MAXINSERTIONS || !HandlerReprobeCapability()) 
    {    return FALSE;
    }

    if      (pass == 1)               reinsertunit = FALSE;
    else if (swbin <= 0)              reinsertunit = TRUE;
    else if (ReprobeInhibited(hwbin)) reinsertunit = FALSE;
    else                              reinsertunit = TRUE;

    if (reinsertunit) {
      SaveReprobeBin[site] = hwbin;
    }
    return reinsertunit;
}



/*****************************************************************************
* *** DoBinning ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::DoBinning(ProgramControl *program, const int array_size,
                          const int* site, const int* serial,
                          const int* hwbin, const int* swbin, const int* pass, int currinsert)
{
    DBG_MSG("DoBinning");
    char handlerstring[DFLT_BUF_SIZE] = {'\0'};
    char twbinstring[DFLT_BUF_SIZE] = {'\0'};
    boolean allsitesOK;
    boolean anysiteOK;
    int site_num;
    int bin;
    
    DBG_VAL(array_size);
    ASSERT(array_size > 0);
    ASSERT(site != 0 && serial != 0 && hwbin != 0 && swbin != 0);

    if (HandlerCommClass == HandTestHandler)
    {    if (!user_reset) 
         {
           anysiteOK = TRUE;
           allsitesOK = TRUE;
         }
         else
         {
           anysiteOK = FALSE;
           allsitesOK = FALSE;
         }
         TesterProfile(HANDLER_INDEX_BEGIN, "BINning HandTest", array_size, pass);
    }
    else
    {
        // Bin the selected sites
        // Construct a multi-site BIN message
        allsitesOK = TRUE;
        anysiteOK = FALSE;
        TesterProfile(HANDLER_COMM_BEGIN, "BINning units", array_size, pass);
        for (site_num=1; site_num <= max_handler_site; site_num++)
        {
            if (full_sites[site_num])
            {    // this site had a part that was not tested in a previous insertion, bin it - dump if untested
                if (site_num > array_size || !site[site_num]) // NOTE short circuit eval prevents bounds error
                {
                    bin = DumpBin; //!!! note: this will need to be a new SPC rule failure when that has been defined
                    if (!tested_sites[site_num])
                    {    
                        LogMsg("WARNING: DumpBin (rescreen) untested part in site %d of %d sites enabled", site_num, array_size-1);
                    }
                    else
                    {
                        LogMsg("WARNING: DumpBin (rescreen) previously tested part in site %d...HOW?", site_num);
                    }
                }
                else if (site_num > num_loaded_sites) 
                {
                    bin = DumpBin;
                    LogMsg("WARNING: Attempt to test a site (%d) that is > than test program MAXSITE (%d)", site_num, num_loaded_sites);
                }
                else if (!selected_sites[site_num])
                {
                    bin = DumpBin;
                    LogError("DumpBin - Handler selected site %d but site was not selected for test", site_num);
                }
                else
                { 
                    bin = (hwbin[site_num] <= MaxBin) ? hwbin[site_num] : ExceedBin;
                    tested_sites[site_num] = 1;
                }
                if (CheckForReprobe(program, swbin[site_num], bin, pass[site_num], site_num, currinsert))
                {
                    reinsert_sites[site_num] = 1;
                    allsitesOK = FALSE;
                    if (!HandlerReprobe(site_num))
                    {  reinsert_sites[site_num] = 0;  
                       if (HandlerReprobeCapability())
                       {
                         LogMsg("HandlerReprobe FAILED for site %d", site_num);
                       }
                    }
                }
                else
                {
                    reinsert_sites[site_num] = 0;                         // Initialize reinsert for this unit
                    HandlerBinStringCat(handlerstring, site_num, bin, serial[site_num]);
                    anysiteOK = TRUE;
                }
            }
        }
        
        if (!HandlerManageReprobeSites() && !allsitesOK)                 // If no handler cannot manage partial reprobe logic
        {                                                                // and any unit needs reprobe, then they are all going
          for (site_num=1; site_num <= max_handler_site; site_num++)     // to have to be set for reprobe in enVision
          {                                                              // and no BIN message will be sent
            reinsert_sites[site_num] = 1;
            if (SaveReprobeBin[site_num] = -99)
            {
              SaveReprobeBin[site_num] = -6;                             // Change value for any non-reprobe units 
            }
            anysiteOK = FALSE;
          }
        }        
        else if (anysiteOK)                                              // Send the BIN message if there is one
        {
          if (!HandlerBin(handlerstring))
          {   LogMsg("WARNING: Communications error while binning.");
              BinningIncomplete = TRUE;
          }
        }
        
        TesterProfile(HANDLER_COMM_END, "BIN msg send", array_size, pass);
        // First insertion or reinsert
        TesterProfile(((allsitesOK) ? HANDLER_INDEX_BEGIN : HANDLER_REINSERT_BEGIN), "BINning units", array_size, pass);
        
        if (anysiteOK && !ManualStartTest)       // Check validity of BIN string sent. If handler complains, must retest but not reinsert.
          { 
            if (!HandlerVerify(handlerstring, NOWAIT_MS))      // Wait is now in the HandlerBin function with the ENQ/ACK wait
            {
              for (site_num=1; site_num <= max_handler_site; site_num++)     // Set all units for reprobe in enVision
              {
                reinsert_sites[site_num] = 1;
                SaveReprobeBin[site_num] = -5;
                allsitesOK = FALSE;
                anysiteOK = FALSE;
              }
            }
          }
              
    } // not hand test
    
    // Do all the UNIT-level Data Processing
    if (anysiteOK || ManualStartTest)
    {
        boolean firstunitfound = FALSE;
        double indextime = 0;
        boolean dlogstart = FALSE;
        if (strlen(EndOfUnitBuffer) > 0)                                       // Check for leftover, unpublished EndOfUnit data
        {
          LogError("Unpublished EOU Data found, dumping it: %s", EndOfUnitBuffer);
          *EndOfUnitBuffer = '\0';
        }
        TestWareBinAllUnits(program, full_sites, reinsert_sites, hwbin, swbin, serial);
        if (program->setExpression("BinMsgDone.Typ.TIGlobalTypes", "TRUE") != EVXA::OK)         // All BINning messages now complete
          EVXA_ChkError(program, "FAILED to set BinMsgDone");
        for (site_num=1; site_num <= max_handler_site; site_num++)
        {
            if (full_sites[site_num] && !reinsert_sites[site_num])             // Send data for sites with parts that will not be tested after reinsert
            {
                double avgindextime = 0.0;
                bin = (hwbin[site_num] <= MaxBin) ? hwbin[site_num] : ExceedBin;
                TestTimeProfile((currinsert == 1 ? ProfileTest.ProfileTime : ProfileReprobeTest.ProfileTime), bin);

                if (currinsert == 1)                                          // Index increments only on first pass, not reprobes
                {
                  if (!firstunitfound) { indextime = (ProfileIndex.ProfileTested > 1) ? ProfileIndex.ProfileTime : 0; firstunitfound = TRUE; }
                  else { indextime = 0; }

                  // Calculate average, not including very first unit in count, since it did not have an index time
                  avgindextime = (ProfileIndex.ProfileInsertions >= 1) ? (ProfileIndex.ProfileCumulTime/(ProfileIndex.ProfileInsertions)) : 0;    
                }
                
                int len = sprintf(EndOfUnitString, "TT= %#4.1f IT= %#4.1fs Avg IT= %#4.1f.",
                                                   TITestTimeProfile[hwbin[site_num]].averagetesttime, ProfileIndex.ProfileTime, avgindextime);
                ASSERT(len < DATA_REC_BUF_SIZE);
                if ((strlen(EndOfUnitBuffer) > 0) && (strlen(EndOfUnitBuffer) < DATA_REC_BUF_SIZE -1))            // If some data there, than tack on a <CR>
                {    strcat(EndOfUnitBuffer, "\n");
                }
                // Append EndOfUnitString to EndOfUnitBuffer
                if ( strlen(EndOfUnitBuffer) + strlen(EndOfUnitString) >= DATA_REC_BUF_SIZE)
                  { 
                    LogError("EndOfUnitBuffer %s truncated attempting to cat %s", EndOfUnitBuffer, EndOfUnitString); 
                  }
		  else
                  {
                    strcat(EndOfUnitBuffer, EndOfUnitString);
                  }
                EndOfUnitStringReady = TRUE;
                
                char softbinname[TYPSTRLEN] = {'\0'};
                GetSoftBinName(program, swbin[site_num], softbinname);
                if (TestWareCheck(program))
                {    
                  if (TestWareEndUnit(program, site_num, bin, softbinname, swbin[site_num], pass[site_num], serial[site_num], current_insertion, indextime, dlogstart))
                  {
                    dlogstart = TRUE;
                  }
                }
            }
        }
        if (dlogstart)
        {
          TesterProfile(DATA_LOG_END, "End of TW Datalogs", 0, 0);
        }
    }
    else
    {
        int len;
        if (array_size == (num_loaded_sites+1)) 
        {  len = sprintf(EndOfUnitString, "REINSERTING ALL UNITS.");
          ASSERT(len < DATA_REC_BUF_SIZE);
          strcat(EndOfUnitBuffer, EndOfUnitString);    // Append EndOfUnitString to EndOfUnitBuffer
          EndOfUnitStringReady = TRUE;
        }
    }

    if (HandlerCommClass == HandTestHandler)
    {
        current_insertion = 0;      // Always start insert count at 0 for hand test
    }
    if (ManualStartTest) 
    {
        current_insertion = 1;      // Always start insert count at 1 after a ManualStartTest
    }
    else if ((current_insertion >= MAXINSERTIONS) || allsitesOK)    // Set all control variables back to "raw units" conditions
    {
        current_insertion = 0;
        for (site_num=1; site_num <= max_handler_site; site_num++)
        {    
          tested_sites[site_num] = 0;
          firstpass_pass_sites[site_num] = 0;
        }
    }

  // Now that BINning is complete for all units, Clear the full_sites array to avoid any carry-overs
    for (site_num = 0; site_num <= ev_MaxSite; site_num++)
    {    full_sites[site_num] = 0;
    }

}



void TIHandler::GetSoftBinName(ProgramControl *program, int swbin, char* softbinname)
{
    cpystr(softbinname, (swbin ? EV_NS(program->GetBinName(swbin)) : "SBIN0"), TYPSTRLEN);
    if (EVXA_ChkError(program, "GetBinName . Trying again")) {
      cpystr(softbinname, EV_NS(program->GetBinName(swbin)), TYPSTRLEN);
      if (EVXA_ChkError(program, "GetBinName FAILED second try.")) 
        strcpy(softbinname, IntToAscii->itoa(swbin));
    }
 /* This works around the apparent LTX "hard code" of extra information into some SoftBins */
    char tempstr[TYPSTRLEN];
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
          memset(tempstr,0x00,sizeof(tempstr)); 
          strncpy(tempstr, ptr+2,sizeof(tempstr)-1);
          strcpy(softbinname, tempstr);
        }
      }
    }
 /* Finally, to be sure we never return a NULL string, if it is NULL, use the int value */
    if (strlen(softbinname) == 0) {
      strcpy(softbinname, IntToAscii->itoa(swbin));
    }

}

/*****************************************************************************
* *** EVXA_ChkError ***
*
*  DESCRIPTION:
*    Checks EVXA return values & logs error if the EVXA status is not OK.
*    Returns TRUE if an error occured.
*****************************************************************************/
boolean TIHandler::EVXA_ChkError(ProgramControl *program, EVXAStatus status, const char* context)
{
    ASSERT(program != NULL);
    if (status != EVXA::OK)
    {    LogMsg("%s: %s, code=%d - %s", STR_EVXA_FAIL, EV_NS(program->getStatusBuffer()), status, context);
        program->clearStatus();
        return TRUE;
    }
    return FALSE;

}

boolean TIHandler::EVXA_ChkError(ProgramControl *program, const char* context)
{
    return EVXA_ChkError(program, program->getStatus(), context);

}


/*****************************************************************************
* *** LogTestWareError ***
*
*  DESCRIPTION:
*    Logs message to testwareerrorlog file
*****************************************************************************/

void TIHandler::LogTestWareError(const char* errstr, const char* sendstr, int status)
{

    char MsgBuf[ERROR_BUF_SIZE] = {'\0'};
    char DateTime[DATETIME_BUF_SIZE] = {'\0'};
    BuildDateTimeString(time(0), DateTime);
    sprintf(MsgBuf," %24s %4s %40s Status=%3d %s", DateTime, STR_REV_NUM, errstr, status, sendstr);

    char outfilestr[MAX_PATH+1];
    BuildFileNameString(outfilestr, TestWareErrorFile, TesterName, Head);
    WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);

}

/*****************************************************************************
* *** LogHandlerComm ***
*
*  DESCRIPTION:
*    Logs messages to Handler Communication Trace file. 
*          tofrom = 0   Handler to Tester
*          tofrom = 1   Tester to Handler
*****************************************************************************/

void TIHandler::LogHandlerComm(int tofrom, const char* commstr)
{
  if (HandlerCommLogEnable)
  {
    char MsgBuf[ERROR_BUF_SIZE] = {'\0'};
    char DateTime[DATETIME_BUF_SIZE] = {'\0'};
    BuildDateTimeString(time(0), DateTime, TRUE);
    sprintf(MsgBuf," %28s %4s %20s : %s", DateTime, STR_REV_NUM, 
            (tofrom ? "Tester to Handler " : "Handler to Tester"), commstr);

    char outfilestr[MAX_PATH+1];
    BuildFileNameString(outfilestr, HandlerCommLogFile, TesterName, Head);
    WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);
  }
}

/*****************************************************************************
  TWACAutoZLog will do the logging of the TWAC AutoZ.  The format is 5 lines 
  per record : 
  line 1 : #<date>,<time>,<tester>,<progname>,<card_type>,<num_site>,
           <num_pins>,<overtravel>,<stdprog_ver>,<probecardid>
  line 2 : <first touch>,<all touch>, <final setting>, <Abs FirstTouch>, 
           <Abs AllTouch>, <Abs Final Setting>
  line 3 : <DutPin>,<DutPin>,...<DutPin>
  line 4 : <chan1>,<chan2>...<chanN>
  line 5 : <chan1-Zht>,<chan2-Zht>,...<ChanN-ZHt>   

******************************************************************************/

void TIHandler::TWACAutoZLog(ProgramControl *program)
{
    char passpinlst[4096] = {'\0'};
    char passtcpinlst[4096] = {'\0'};
    char zhtbuf[4096] = {'\0'};
    char numsites[TYPSTRLEN] = {'\0'};
    char tempstr[TYPSTRLEN] = {'\0'};
    char loadboardid[TYPSTRLEN] = {'\0'};
    char MsgBuf[4096] = {'\0'};
    char DateTime[DATETIME_BUF_SIZE] = {'\0'};
    struct timeval tp;
    struct timezone *tzp = NULL;

    // Build file name and check access to directory 
    boolean stop = FALSE;
    char outfilestr[MAX_PATH+1];
    strcpy(outfilestr, FusionAppsPath);
    strcat(outfilestr, TesterName);
    strcat(outfilestr, "/TI_apps/");
    mode_t saveumask = umask(0);
    if (!(access(outfilestr, W_OK) == 0)) {
      if (!(mkdir(outfilestr, S_IRWXU | S_IRWXG | S_IROTH | S_IWOTH | S_IXOTH) == 0)) {
        fprintf(stderr, "Could not make directory %s\n", outfilestr);
          stop = TRUE;
      }
    }
    umask(saveumask);
    if (!stop) {
      strcat(outfilestr, TWACAutoZLogFile);
    }

    gettimeofday(&tp,tzp);
    strftime(DateTime, DATETIME_BUF_SIZE-1, "%d %b %Y,%H:%M:%S ", localtime(&tp.tv_sec));
    strncpy(tempstr, GetTestProgramExpression(program, "TICardType.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(tempstr)-1);
    strncpy(loadboardid,GetTestProgramExpression(program, "TIProbeCard.Typ.TIGlobalTypes",EVX_SHOW_VALUE),sizeof(loadboardid)-1);
    char *PinName = NULL;
    char *TCNum = NULL;
    char *PinNum = NULL;
    char *PFflag = NULL;
    if(strlen(loadboardid) < 1)
    {
       sprintf(loadboardid,"\"");
    }
    strncpy(numsites, IntToAscii->itoa(num_loaded_sites),sizeof(numsites)-1);
    sprintf(MsgBuf,"#%s,%s,%s,%s,%s,%d,%s,%s,%s", DateTime, TesterName, DeviceProgram, tempstr, 
                                                   numsites, TotalPinsAllSites, overtravel, STR_REV_NUM,loadboardid);
    WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);      //line 1
    sprintf(MsgBuf,"%s,%s,%s,%s,%s,%s", FirstTouch, AllTouch, FinalSetting, 
            AbsFirstTouch, AbsAllTouch, AbsFinalTouch);
    WriteTIFile(outfilestr, "a", MsgBuf, NOROLLOVER);      //line 2

    VarIterator Iter (program, PinRecordName);
    for (int site =1;site<=num_loaded_sites;site++)
    {
      sprintf(passpinlst,"");
      for (Iter.PinStart(site); !Iter.PinDone (); Iter.PinNext ())
      {
         if (Iter.PinGetVariables (PinName, PinNum, TCNum, PFflag))
         {
           if (strlen(PinNum) > 0) 
           {
              strcat(passpinlst, PinNum);
              strcat(passpinlst,",");
              if ( strlen(passpinlst) >=3000)
              {
                 sprintf(MsgBuf,"%s", passpinlst);
                 WriteTIFile(outfilestr, "a", MsgBuf, FALSE, NOROLLOVER);      //line 3
                 sprintf(passpinlst,"");
              }
           }
        }
      }
      if (strlen(passpinlst) >=3)
      {
         sprintf(MsgBuf,"%s", passpinlst);
         WriteTIFile(outfilestr, "a", MsgBuf, FALSE, NOROLLOVER);        //finish up line 3
      }
    }

    for ( int site1 =1;site1<=num_loaded_sites;site1++)
    {
    sprintf(passtcpinlst,"");
      for (int jj = Iter.PinStart(site1); !Iter.PinDone (); jj = Iter.PinNext ())
      {
         if (Iter.PinGetVariables (PinName, PinNum, TCNum, PFflag))
         {
           if (strlen(TCNum) > 0) 
           {
               strcat(passtcpinlst, TCNum);
               strcat(passtcpinlst,",");
               if ( strlen(passtcpinlst) >=3000)
               {
                  sprintf(MsgBuf,"%s", passtcpinlst);
                  WriteTIFile(outfilestr, "a", MsgBuf, FALSE, NOROLLOVER);      //line 4
                  sprintf(passtcpinlst,"");
               }
           }
         }
      }
      if(strlen(passtcpinlst) >= 3)
      {
         sprintf(MsgBuf,"%s", passtcpinlst);
         WriteTIFile(outfilestr, "a", MsgBuf, FALSE, NOROLLOVER);      //finsh up line 4
      }
    }

    for ( int site2 =1;site2<=num_loaded_sites;site2++)
    {
    sprintf(zhtbuf,"");
       for (int kk = Iter.PinStart(site2);!Iter.PinDone (); kk = Iter.PinNext ())
       {
         if (Iter.PinGetVariables (PinName, PinNum, TCNum, PFflag))
         {
         if (strlen(TCNum) > 0)
         {
             int zhtint=atoi(TCNum);
             strcat(zhtbuf,ZHtArray[zhtint][site2]);          
             strcat(zhtbuf,",");
             if ( strlen(zhtbuf) >=3000)
             {
                sprintf(MsgBuf,"%s",zhtbuf);
                WriteTIFile(outfilestr, "a", MsgBuf, FALSE, NOROLLOVER);      //line 5
                sprintf(zhtbuf,"");
             }
          }
        }
      }
      if(strlen(zhtbuf) >=3)
      {
         sprintf(MsgBuf,"%s",zhtbuf);
         WriteTIFile(outfilestr, "a", MsgBuf, NOROLLOVER);      //finish up line 5
      }
    }
}


/*****************************************************************************
* *** LogMsg ***
*
*  DESCRIPTION:
*    Logs message to handlercommfails file
*****************************************************************************/

void TIHandler::LogMsg(const char *fmt, ...)
{
    char MsgBuf[ERROR_BUF_SIZE];
    char DateTime[DATETIME_BUF_SIZE];
    BuildDateTimeString(time(0), DateTime);

    int len = snprintf(MsgBuf, ERROR_BUF_SIZE, "%22s %6s %17s %5s %8s %d: %s  ",
        DateTime, STR_REV_NUM, HandlerTypeStr, HandlerID, HandlerSWRev,
        ((Head > 0) ? Head : 0), STR_REV_NUM);
    if (len < 0 || len > ERROR_BUF_SIZE -1 ) { len = 0; }

    va_list argp;
    va_start(argp, fmt);
    vsnprintf(&MsgBuf[len], ERROR_BUF_SIZE-len-1, fmt, argp);
    va_end(argp);
    char outfilestr[MAX_PATH];
    BuildFileNameString(outfilestr, HandlerCommFailFile, TesterName, Head);
    WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);
}

/*****************************************************************************
* *** LogError ***
*
*  DESCRIPTION:
*    Logs error message; sets error flag.
*****************************************************************************/
void TIHandler::LogError(const char * fmt, ...)
{
    char MsgBuf[ERROR_BUF_SIZE];
    va_list argp;
    va_start(argp, fmt);
    vsnprintf(MsgBuf, ERROR_BUF_SIZE, fmt, argp);
    va_end(argp);

    switch (HandlerCommClass)
    {
        case RS232Handler :
            if (P849.IsError())
            {
                LogMsg("%s %s", MsgBuf, P849.GetErrorMsg());
                // check error type. if the interface is down then close and reopen
                if (P849.GetState() == P849_Serial::DOWN)
                {    LogMsg("WARNING: Communications port DOWN. Trying to close and re-open.");
                    P849.CloseComm();
                    P849.OpenComm();
                }
                
                P849.ClrError();
                HandlerErrorClear();
                P849.FlushSend();
                P849.FlushRecv();
                if (Polling && LinkEstablished)
                {   LogMsg("WARNING: Handler communications lost. Trying to re-establish link. Polling set to %d", CHECKLINK_DELAY);
                    LinkEstablished = FALSE;
                    SetPollingTimer(CHECKLINK_DELAY);
                    return;
                }
            }
            else
            {
                LogMsg("TIHandler Error : %s", MsgBuf);
            }
            break;
        case TWACHandler :
            if (TWACProber->IsError())
            {
                LogMsg("%s %s", MsgBuf, TWACProber->GetErrorMsg());
                // check error type. if the interface is down then close and reopen
                if (TWACProber->GetState() == TWAC::DOWN)
                {    LogMsg("WARNING: Communications port DOWN. Trying to close and re-open.");
                    TWACProber->CloseComm();
                    TWACProber->OpenComm();
                }
                
                TWACProber->ClrError();
                if (Polling && LinkEstablished)
                {   LogMsg("WARNING: Handler communications lost. Trying to re-establish link. Polling set to %d", CHECKLINK_DELAY);
                    LinkEstablished = FALSE;
                    SetPollingTimer(CHECKLINK_DELAY);
                    return;
                }
            }
            else
            {
                LogMsg("No TWAC Error : %s", MsgBuf);
            }
            break;
        default :   LogMsg("3. Unsupported Handler Type %d in LogError. Msg %s", HandlerType, MsgBuf);
            break;
    }
    
    // set the error flag so that we know we have already given the banner etc
    Error = TRUE;
}


/*****************************************************************************
* *** SetPollingTimer ***
*
*  DESCRIPTION:
*    Sets up periodic timer to poll at intervals. Specifying a polling interval
*    of 0 will disable the poll timer. If the timer is already running it will
*    be stopped and restarted with the new polling interval.
*****************************************************************************/
boolean TIHandler::SetPollingTimer(long poll_interval)
{
    // !!! a failure here is fatal
    if (Polling)
    {
        StopTimer(TimerIdPoll);
        Polling = FALSE;
    }
    if (poll_interval <= 0)
    {
        return TRUE;
    }

    // start PERIODIC poll timer
    if (!PeriodicTimer_ms(TimerIdPoll, poll_interval))
    {    LogMsg("FATAL: SetPollingTimer CreateTimer error.");
        return FALSE;
    }
    Polling = TRUE;
    return TRUE;
}



/*****************************************************************************
* *** PollSites ***
*
*  DESCRIPTION:
*    Calls QuerySites(). If no sites are ready the polling timer is started so
*    that QuerySites() is called at intervals until the handler responds
*    with message that parts are ready or a timeout occurs. If parts are ready
*    then QuerySites() will start the test program.
*    Returns true if there was no error.
*****************************************************************************/
boolean TIHandler::PollSites(ProgramControl *program)
{
    if (PollingEnabled && !TestInProgress)
    {
        // if no link then use a slower poll interval and look for a response
        if (!LinkEstablished)
        {   
            if (CheckHandlerLink())
            {    
                LogMsg("Test for connection to handler passed. Polling set to OFF");
                SetPollingTimer(0);
            }
            else
            {
                LogMsg("Test for connection to handler passed. Polling set to %d", CHECKLINK_DELAY);
                return SetPollingTimer(CHECKLINK_DELAY);
            }
        }
        // if QuerySites finds parts ready then return (Test will have been executed, polling to 0)
        if (QuerySites(program)) { return TRUE; }
    
        // if no parts, no error and already have polling timer running then return
        if (Polling) { return TRUE; }
    
        // start PERIODIC poll timer
        return SetPollingTimer(PollingInterval_ms);
    }
    else
    {
        if (TestInProgress) { LogMsg("ERROR : Attempt to PollSites while testing. Setting Poll time to 0."); }
        return SetPollingTimer(0);
    }
}



/*****************************************************************************
* *** CheckHandlerLink ***
*
*  DESCRIPTION:
*    If the communications link is not flagged as being up, this routine
*    will test for a connection with the handler and set the LinkEstablished
*    flag accordingly.
*****************************************************************************/
boolean TIHandler::CheckHandlerLink()
{
    const int MAXTRIES = 2;
    boolean failmsg = FALSE;
    ms_timer linktimer;

    if (LinkEstablished)
    {    
        LogMsg("Link already OK");
        return TRUE;
    }
    for (int ii=1; ii<=MAXTRIES; ii++)
    {
        switch (HandlerCommClass)
        {
            case RS232Handler :
                if (!P849.WaitLinkAck(DFLT_SER_MSG_TOTAL_TIMEOUT))
                {
                    if (!failmsg) 
                    {
                      LogError("P849 ERROR Establishing Link. Continue trying... ");
                      linktimer.start();
                      failmsg = TRUE;
                      if (linktimer.elapsed() > TestStartTimeout_ms) {
                        ms_sleep(SlowPollingInterval_ms);
                      } 
                    }
                    NotifyUser("Handler Link not established. Be sure Handler RS232 is connected");
                }
                else
                {
                    LinkEstablished = TRUE;
                    if (failmsg) { LogError("P849 Link established %d s", linktimer.elapsed()/1000); }
                }
                break;
            case TWACHandler :

                if (!TWACProber->Open(TWACInFile, TWACOutFile))
                {
                    if (!failmsg) 
                    {
                      LogError("TWAC ERROR Establishing Link. Continue trying... ");
                      linktimer.start();
                      failmsg = TRUE;
                    }
                    NotifyUser("TWAC Link not established. Be sure tsk_control is running");
                    ms_sleep(DFLT_SER_MSG_TOTAL_TIMEOUT);
                }
                else
                {
                    LinkEstablished = TRUE;
                    if (failmsg) { LogError("TWAC Link established %d s", linktimer.elapsed()/1000); }
                }
                break;
            case HandTestHandler :
                    LinkEstablished = TRUE;
                    break;
            default : 
                LogMsg("HandlerType = %d", HandlerType); 
                LogMsg("4. Unsupported Handler Type %d in CheckHandlerLink.", HandlerType);
                LinkEstablished = TRUE;
                break;
        }
      if (LinkEstablished) { break; }
    }
    if (LinkEstablished) 
    {
      LogMsg("Link made successfully");
      return TRUE;
    }
    else
    {
      LogError("Handler Link FAILED");
      return FALSE;
    }
}



/*****************************************************************************
* *** CheckProgramStart ***
*
*  DESCRIPTION:
*    Verifies that program has started testing a unit. Returns true if 
*    testing started successfully, false if another "start" is needed.
*****************************************************************************/
boolean TIHandler::CheckProgramStart(ProgramControl *program, EVXAStatus evxstat, const char* starttype)
{
          int lpcnt = 0;
          char  evxstr[HANDLERSTRSIZE];

          if (EVXA_ChkError(program, evxstat, "start"))
          {   sprintf(evxstr, "Test did not start!! start() failed; EVXA status = %d. ", evxstat);
              switch (evxstat)
              {
                 case EVXA::CONNECTION_TIMEDOUT : LogMsg("TimeOut on %s. Continue to wait.", starttype);
                                                  return FALSE;
                 case EVXA::NO_ENVIF            : strcat(evxstr, "envif dead.");
                                                  LogMsg(evxstr);
                                                  return TRUE;
                 default                        : strcat(evxstr, "Trying again.");
                                                  LogMsg(evxstr);
                                                  us_sleep(200);
                                                  return FALSE;
                                            
              }
          }
          else
            return TRUE;
}

/*****************************************************************************
* *** HandleCEException ***
*
*  DESCRIPTION:
*    When CE returns a non-site-number response, this handles other possible
*    responses. For instance, AutoZ responses. 
*    
*****************************************************************************/
void TIHandler::HandleCEException(ProgramControl *program, const char* hstr)
{
  char handlerstr[HANDLERSTRSIZE];
  int autoz_sites[ev_MaxSite+1];
  char* nextsite;
  char response[HANDLERSTRSIZE];
  int index;
  memset(handlerstr,0x00,sizeof(handlerstr));
  strncpy(handlerstr, hstr,sizeof(handlerstr)-1);
  LogError("Bad CE response: %s", handlerstr);
}

/*****************************************************************************
* *** PollForUnitsP849 ***
*
*  DESCRIPTION:
*    Polls the handler with "CE"
*    Returns false if SendAndRecv error
*    Returns true if valid characters
*    Handles potential handler-specific idiosyncracies
*****************************************************************************/
boolean TIHandler::PollForUnitsP849()
{
  char command[HANDLERSTRSIZE];
  memset(command,0x00,sizeof(command));
  strncpy(command, GetHandlerCommandStrings(HandlerType, HandlerCheckDUTReady),sizeof(command)-1);
  LogHandlerComm(1, command);
  if (!P849.SendAndRecv(command)) { return FALSE; }
  else if (HandlerCommClass == RS232Handler)
  {
    return TRUE;
  }
  else
  {
    LogError("Bad HandlerType in PollForUnitsP849: %d", HandlerType);
    return FALSE;
  }
}

/*****************************************************************************
* *** QuerySites ***
*
*  DESCRIPTION:
*    Polls the handler. Runs the test program and returns true if site(s) are
*    ready, program is loaded & there was no error.
*****************************************************************************/
boolean TIHandler::QuerySites(ProgramControl *program)
{
    int             rtnval;
    int             polling_time;
    EVXAStatus      evxstat;
    
    // stop polling while we talk to equipment
    SetPollingTimer(0);
    polling_time = HandlerTimeoutEvent ? SlowPollingInterval_ms : PollingInterval_ms;
    
    switch (HandlerCommClass)
    {
        case RS232Handler :
            if (!HandlerMessageWaiting)                  // If message waiting, avoid slow "CE" process
            {
              if (!PollForUnitsP849())
                 {   LogError("Error in CE. Polling set to %d", CHECKLINK_DELAY); // Error in CE, so 
                     SetPollingTimer(CHECKLINK_DELAY);                            // restart polling slow
                     LinkEstablished = FALSE;
                     return FALSE;
                 }
            }
            else
            {  
              HandlerMessageWaiting = FALSE;
            }
            LogHandlerComm(0, P849.GetRecvMsg());
            // check for no sites ready (null message)
            // Also avoid Delta Summit bug that returns 0 not NULL.
            if (!CheckForUnitsReadyP849())
            {   
                SetPollingTimer(polling_time);  // Restart polling because there are no parts
                return FALSE;
            }
            break;
        case TWACHandler : 
            if (!HandlerMessageWaiting)
            {
                rtnval = TWACProber->Recv();
                if (rtnval == 0)
                {   LogError("Error in unsolicited TWAC input. Polling set to %d", polling_time);    // will start the check-link polling
                    LinkEstablished = FALSE;
                    SetPollingTimer(polling_time);  // Restart polling
                    return FALSE;
                }
                // check for no sites ready (null message)
                else if (rtnval == 2)
                {  
                    SetPollingTimer(polling_time);  // Restart polling
                    return FALSE;
                }
            }
            else
              HandlerMessageWaiting = FALSE;
            break;
        case HandTestHandler : 
            if (!ManualStartTest)                  // If no StartTest, then don't do any work
              return FALSE;
            break;
        default :
            LogMsg("HandlerType = %d", HandlerType); 
            LogMsg("5. Unsupported Handler Type %d in QuerySites.", HandlerType);
            break;
    }
    
    
    if (!TestProgramLoaded)
    {    return FALSE;
    }
    int site;
    char* pszSite;
    const int* user_selected_sites = NULL;
    int num_user_selected_sites;
    int twacresp;
    char hstr[HANDLERSTRSIZE];
    switch (HandlerCommClass)
    {
        case RS232Handler :
            // Determine which sites are full (have parts loaded)
            // parse a comma separated list of sites
            for (site = 0; site <= max_handler_site; site++)
            {    full_sites[site] = 0;
            }
            memset(hstr,0x00,sizeof(hstr));
            strncpy(hstr, P849.GetRecvMsg(),sizeof(hstr)-1);
            if (!((hstr[0] >= '0') && (hstr[0] <= '9')))
            { 
              HandleCEException(program, hstr); 
              return FALSE; 
            }
            pszSite = strtok(P849.GetRecvMsg(), ",;");
            while (pszSite)
            {   site = atoi(pszSite);
                if (site <= max_handler_site)
                {   
                    if (site > num_loaded_sites) 
                    { LogError("site > num_loaded_sites : site = %d : num_loaded_sites = %d : handlerstr = %s", site, num_loaded_sites, hstr);
                      return FALSE;
                    }
                    else if (site < 0)
                    { LogError("Illegal site %d", site);
                      return FALSE;
                    }
                    else if (site == 0)
                    { 
                      return FALSE;
                    }
                    full_sites[site] = 1;
                }
                pszSite = strtok(NULL, ",;");
            }
            
            // Determine which sites to be selected based on loaded sites and full sites
            for (NumSitesTested = 0, site=1; site <= num_loaded_sites; site++)
            {                                                                     // go through the loaded sites
                if (site <= max_handler_site)                                     // Make sure the handler can support this site
                {   if ((current_insertion == 0) || !HandlerManageReprobeSites()) // First insert or handler does not manage reprobe sites
                        selected_sites[site] = (full_sites[site] && loaded_sites[site]) ? 1 : 0;
                    else
                    {
                        selected_sites[site] = (full_sites[site] && loaded_sites[site] && reinsert_sites[site]) ? 1 : 0;
                        if (full_sites[site] && !reinsert_sites[site]) { LogError("Handler presented non-reprobe site %d during reprobe", site); }
                    }
                
                    if (selected_sites[site]) { NumSitesTested++; }
                }
                else
                {    selected_sites[site] = 0;
                }
            }
            CheckValidSites(program, selected_sites, hstr);
            evxstat = program->setSelectedSites(max_handler_site+1, selected_sites);
            if (EVXA_ChkError(program, evxstat, "setSelectedSites")) { return FALSE; }
            break;
        case TWACHandler :
            memset(hstr,0x00,sizeof(hstr));
            strncpy(hstr, P849.GetRecvMsg(),sizeof(hstr)-1);
            twacresp = TWACProcessRequest(TWACProber->GetRecvMsg(), program );
            if (twacresp == 0)
            {   SetPollingTimer(PollingInterval_ms);                      // Restart polling, since no part ready
                HandlerTimer.start(HandlerTimeout_ms);                    // Restart handler timeout timer
                BinningTimer.start();                                     // Restart binning timer
                ReprobeTimer.start();                                     // Reset reprobe timer
                return FALSE;
            }
            else if (twacresp == -1)                                      // AutoZ in progress, long handler timeouts
            {   SetPollingTimer(PollingInterval_ms);                      // Restart polling, since no part ready
                HandlerTimer.start(DFLT_AUTOZ_TIMEOUT);                   // Restart handler timeout timer with long AUTOZ waits
                BinningTimer.start();                                     // Restart binning timer
                ReprobeTimer.start();                                     // Reset reprobe timer
                return FALSE;
            }
            break;
        case HandTestHandler : 
            strcpy(hstr, "HANDTEST");
            user_selected_sites = program->getSelectedSites();
            if (EVXA_ChkError(program, "getSelectedSites")) { return FALSE; }
            num_user_selected_sites = program->getNumberOfSelectedSites() - 1;
            if (EVXA_ChkError(program, "getNumberOfSelectedSites")) { return FALSE; }
            for (NumSitesTested = 0, site = 1; site <= max_handler_site; site++)
            {    if (site <= num_user_selected_sites && user_selected_sites[site])
                {    full_sites[site] = 1; selected_sites[site] = 1; NumSitesTested++;
                }
                else
                {    full_sites[site] = 0; selected_sites[site] = 0;
                }
            }
            break;
        default : 
            strcpy(hstr, "BADHANDLER");
            LogMsg("6. Unsupported Handler Type %d. Stopping Polling", HandlerType);
            SetPollingTimer(0);
            return FALSE;
    }
    
    // we have parts so log a start if we were stopped, get INDEX time if not stopped
    boolean stopped = FALSE;
    if (HandlerTimeoutEvent)
    {    // we have recovered from a handler timeout
        ClearStopReasons();
        HandlerTimeoutEvent = FALSE;
        stopped = TRUE;
        strcat(hstr, "RestartQuerySites");
        TesterProfile(HANDLER_RESTART, hstr, 0, 0);
        TesterProfile(TESTING_BEGIN, "Start after HandlerRestart", 0, 0);
    }
    else if (DataProcessingEvent)
    {                                           // we have started after a stop for Data Processing
        ClearStopReasons();
        stopped = TRUE;
        TesterProfile(TESTING_BEGIN, "Start after Data Processing", 0, 0);
    }
    else if (ProductionMenuEvent)
    {                                           // we have started after a stop for ProductionMenu
        ClearStopReasons();
        stopped = TRUE;
        TesterProfile(TESTING_BEGIN, "Start after OperatorMenu", 0, 0);
    }
    else if (ProgramLoadComplete)              // we have started after initial Program Load
    {
        ClearStopReasons();
        stopped = TRUE;
        TesterProfile(TESTING_BEGIN, "Start after ProgramLoad", 0, 0);
    }
    else                                            // If no TESTING_BEGIN for other reasons, check to see if heartbeat needed
      if (!user_reset && (current_insertion == 0))  // No Heartbeat triggered by RESET or on rescreens
      {    
          stopped = TestingHeartBeat();             // Check and log TESTING_END/TESTING_BEGIN heartbeat if needed
      }
    
    if (current_insertion == 0) 
    {
        TWStepNum++;
        if (!stopped) { TesterProfile(HANDLER_INDEX_END, "New parts ready", 0, 0); }
        TesterProfile(TEST_IN_PROGRESS_BEGIN, "Testing started", 0, 0);
    }
    else
    {
        if (!stopped) { TesterProfile(HANDLER_REINSERT_END, "Reprobed parts ready", 0, 0); }
        TesterProfile(REINSERT_IN_PROGRESS_BEGIN, "Reprobe test started", 0, 0);
    }
    
    if (HandlerCommClass == HandTestHandler)
      return TRUE;                          // After OEE data logged, return here for HandTest interface
    
    current_insertion++;      // increment insertion counter

    ProgramInitiatedStart = TRUE;
    TIStartTest(program);
    
    return TRUE;
}

/*****************************************************************************
* *** SetTestStartTimer ***
*
*  DESCRIPTION:
*    Sets up periodic timer to monitor for TestStart. 
*    of 0 will disable the poll timer. If the timer is already running it will
*    be stopped and restarted with the new polling interval.
*****************************************************************************/
boolean TIHandler::SetTestStartTimer(long poll_interval)
{
    // !!! a failure here is fatal
    if (poll_interval == 0) 
    {
      if (WaitingTestStart)
      {
        LogMsg("Test has started");
        WaitingTestStart = FALSE;
      }
      if (current_poll_interval != 0) { StopTimer(TimerIdTestStart); }
      current_poll_interval = poll_interval;
      return TRUE;
    }
    else if (poll_interval < 0)
    {
        LogError("SetTestStartTimer < 0");
        return TRUE;
    }

    // start PERIODIC poll timer
    else if (!PeriodicTimer_ms(TimerIdTestStart, poll_interval))
    {   LogMsg("FATAL: SetTestStartTimer CreateTimer error.");
        return FALSE;
    }
    WaitingTestStart = TRUE;
    current_poll_interval = poll_interval;
    return TRUE;

}

/*****************************************************************************
* *** TestingHeartBeat ***
*
*  DESCRIPTION:
*    Checks timer for TESTING_BEGIN/END heartbeat, and logs OEE events
*****************************************************************************/
boolean TIHandler::TestingHeartBeat()
{
  if (HeartBeatTimer.done() && (ProfileIndex.ProfileInsertions >= MIN_TEST_CYCLES_BETWEEN_HEARTBEAT))
  {
    TesterProfile(TESTING_END, "Stop for Heartbeat", 0, 0);
    TesterProfile(TESTING_BEGIN, "Start after Heartbeat", 0, 0);
    return TRUE;
  }
  return FALSE;
}

/*****************************************************************************
* *** CheckForHandlerMessages ***
*
*  DESCRIPTION:
*    Checks Handling equipment to see if a new message is ready. 
*         If an existing message is already waiting, returns FALSE
*         If Polling has been turned off, returns FALSE
*         If no message is waiting, returns FALSE
*         If a new message is waiting, returns TRUE
*
*    Timing logic is:
*         Do not start any HandlerPolls until BinningTimer exceeds Minimum BIN time
*         Keep track of time of the most recent HandlerPoll in polltimer
*         Do not poll any faster than DFLT_POLLING_INTERVAL
*****************************************************************************/

boolean TIHandler::CheckForHandlerMessage()
{
    boolean newmessage = FALSE;
    static long polltimer = 0;
    long bintimer;
    long pollinterval = SlowPollingInterval_ms;
    if (!HandlerMessageWaiting)
    {
        switch (HandlerCommClass)
        {
            case RS232Handler :
                bintimer = BinningTimer.elapsed();
                if (polltimer > bintimer) { polltimer = 0; }    // polltimer has leftover value from a previous cycle which went to HandlerTimeout
                if (bintimer > FTINDEXMIN)                      // Do not do any polling until the minimum Handler Index time has passed
                {                                               // to avoid hammering the handler with CE commands too soon

                  pollinterval = (bintimer > HandlerTimeout_ms) ? SlowPollingInterval_ms : PollingInterval_ms;  // Poll interval based on timeout

                  if ((bintimer - polltimer) > pollinterval)    // Each cycle ensure that we have waited at least the standard polling interval
                  {                                             // to avoid hammering the handler with CE commands too fast
                    if (PollForUnitsP849())                
                    {
                      if (CheckForUnitsReadyP849())        // TRUE response means handler has parts
                      { 
                          HandlerMessageWaiting = TRUE;
                          newmessage = TRUE;
                          LogMsg("RS232 HandlerMessageWaiting = %s", P849.GetRecvMsg());
                          polltimer = 0;                  // Reset polltimer back to 0 condition for the next cycle of units
                      }
                      else
                      {
                        polltimer = bintimer;                 // Set poll timer back to current bintimer if we did not find units, 
                      }                                       // which will cause next poll to be at least DFLT_POLLING_INTERVAL later
                    }
                    else
                    {
                      polltimer = bintimer;                 // Set poll timer back to current bintimer if poll FAILS, 
                    }                                       // which will cause next poll to be at least DFLT_POLLING_INTERVAL later
                  }
                }
                else
                {
                  polltimer = bintimer;                  // Until bintimer exceeds the minimum expected index time, polltimer stays same as bintimer
                }
                break;
            case TWACHandler : 
                if (BinningTimer.elapsed() > PROBEINDEXMIN) // It looks like this can be combined        
                {					    //into an "&&"-ed if, but we need to be sure 
                  if (TWACProber->Recv() == 1)		    // the time has elapsed BEFORE reading message
                  {    // 1 means TWAC has a message
                      HandlerMessageWaiting = TRUE;
                      newmessage = TRUE;
                      LogMsg("TWAC HandlerMessageWaiting = %s", TWACProber->GetRecvMsg());
                  }
                }
                break;
            default :
                LogMsg("HandlerType = %d", HandlerType); 
                LogMsg("5. Unsupported Handler Type %d in CheckForHandlerMessage.", HandlerType);
                break;
        }
    }
    return newmessage;
}


//////////////////////////////////////////////////////////////////////////////
//        EIM Event Functions
//////////////////////////////////////////////////////////////////////////////



/*****************************************************************************
* *** ExtIntfTimerExpire ***
*
* DESCRIPTION:
*    Invoked when one of the timers expires.
*****************************************************************************/
void TIHandler::ExtIntfTimerExpire(ProgramControl *program, const int timerId)
{
    if (timerId == TimerIdPoll)
    {
        if (IgnoreAllTests) { return; }
        // check for connection
        if (!LinkEstablished)
        {
            LogMsg("Bad handler link, trying to reestablish. TimerID %d", timerId);
            if (CheckHandlerLink())
            {    // stop the poll timer to do other checks. It restarts below.
                LogMsg("Handler link OK, set polling off.");
                SetPollingTimer(0);
            }
            else
            {    
                LogMsg("ExtIntfTimeExpire CheckHandlerLink FAIL. Polling set to %d", CHECKLINK_DELAY);
                SetPollingTimer(CHECKLINK_DELAY); // keep trying with long time between tries
                return;
            }
        }

        // there was an error during the binning process; attempt to complete it now
        if (BinningIncomplete)
        {       LogMsg("Timer %d expired with Binning Incomplete. Polling set to OFF", timerId);
                BinningIncomplete = FALSE;   //  Force it back on
                SetPollingTimer(0);
        }

        // if there is a handler timeout and we haven't already logged it then do so
        if (!HandlerTimeoutEvent && (HandlerTimeout_ms > 0) && HandlerTimer.done())
        {    
            HandlerTimeoutEvent = TRUE;
            SetPollingTimer(SlowPollingInterval_ms); // don't eat up CPU waiting for parts
            if (DataProcessingEvent)
            {                                           // we have started after a stop for DataProcessing
              ClearStopReasons();
              TesterProfile(TESTING_BEGIN, "Start for timeout Data Processing", 0, 0);
            }
            else if (ProductionMenuEvent)
            {                                           // we have started after a stop for ProductionMenu
              ClearStopReasons();
              TesterProfile(TESTING_BEGIN, "Start for timeout OperatorMenu", 0, 0);
            }
            else if (ProgramLoadComplete)              // we have started after initial Program Load
            {
              ClearStopReasons();
              TesterProfile(TESTING_BEGIN, "Start for timeout ProgramLoad", 0, 0);
            }
            TesterProfile(TESTING_END, "Stop for HandlerTimeout", 0, 0);
            TesterProfile(HANDLER_TIMEOUT, "Handler Timeout", 0, 0);
        }

        // if we get here, start polling at normal intervals if polling not already started
        PollSites(program);

    }
    else if (timerId == TimerIdTestStart)
    {
                LogMsg("Test did not start within timeout. Trying again...");
                TIStartTest(program);
        }
    // Any other timer should not be in use
    else 
        {       LogMsg("WRONG timer, value %d", timerId);
        }

}

void TIHandler::ExtIntfBeforeCalibration(ProgramControl *program, const char* text_msg)
{
  char response[HANDLERSTRSIZE];
  char command[HANDLERSTRSIZE];
  LogMsg("ExtIntfBeforeCalibration starting wait");
  SetUpHandler(program);                       
  if (HandlerCommClass == RS232Handler) 
  {
    memset(command,0x00,sizeof(command));
    strncpy(command, GetHandlerCommandStrings(HandlerType, HandlerCheckDUTReady),sizeof(command)-1);
    HandlerQuery(command, response, EMPTY_STR_OK);
    if (isdigit(*response) && (response[0] != '0'))
    { 
      HandlerRetractAllDevices(program);
      RetractState = TRUE;
    }
    else
    {
      RetractState = FALSE;
    }
  }
  else 
  { 
    RetractState = FALSE; 
  }
  HandlerSetIntocontactor(TRUE, Verify);
  LogMsg("ExtIntfBeforeCalibration complete");
}

void TIHandler::ExtIntfAfterCalibration(ProgramControl *program, const char* text_msg)
{
  LogMsg("ExtIntfAfterCalibration starting wait");
  HandlerSetIntocontactor(FALSE, Verify);
  if (RetractState) 
  { 
    HandlerInsertAllDevices(program); 
    RetractState = FALSE;
  }
  LogMsg("ExtIntfAfterCalibration complete");
}


//////////////////////////////////////////////////////////////////////////////
//        TI EIM Functions
//////////////////////////////////////////////////////////////////////////////


/*****************************************************************************
* *** TIStartTest ***
*
*  DESCRIPTION:
*    Starts or restarts with all control handled
*****************************************************************************/
void TIHandler::TIStartTest(ProgramControl *program)
{
  char starttype[20];
  EVXAStatus evxstat;
  user_reset = FALSE;
  HandlerGetDeviceID(program);
  UnitStartTime = time(NULL);
  if (program->setExpression("BinMsgDone.Typ.TIGlobalTypes", "FALSE") != EVXA::OK)  // Clear BinMsgDone so EVXA
    EVXA_ChkError(program, "FAILED to set BinMsgDone");                             // EOT will wait until TW BINning is complete
  if (current_insertion == 1) {
    LogHandlerComm(1, "STARTTEST INITIATED");
    evxstat = program->start(EVXA::NO_WAIT);
    strcpy(starttype, "start");
  }
  else {
    LogHandlerComm(1, "RESTARTTEST INITIATED");
    evxstat = program->restart(EVXA::NO_WAIT);
    strcpy(starttype, "restart");
  }
  if (!CheckProgramStart(program, evxstat, starttype))
  {
    SetTestStartTimer(TestStartTimeout_ms);
  }
  TestInProgress = TRUE;                      // Set TestInProgress flag, test has been initiated
  HandlerGetChuckID();                        // Save the ChuckID of this part if available
  if (IsStripHandler) {
      TIStripHandlerStartTest();
  }
}


void TIHandler::TIStripHandlerStartTest()
{
  HandlerGetXY();
  if (StartOfStrip) 
  {
    HandlerGetStripID(StripID);
    //currhandler->HandlerCheckStripOutputReader();
  }
}

/*****************************************************************************
* HandlerNewLot 
*
* PARAMETERS
*
*******************************************************************************/
void TIHandler::HandlerNewLot()
{
    HandlerGetSiteOffsets();
    HandlerGetRowsCols();
    HandlerGetMediaOrientation();
    HandlerGetOriginLocation();
    HandlerGetStripID(StripID);
    char  tmpstr[HANDLERSTRSIZE] = "";
    // DEBUG sprintf(tmpstr, " %s, %s, %d, %d, %s",TWMaxX, TWMaxY, WaferRotation, orloc, StripID );
    LogMsg(tmpstr);
}

/*****************************************************************************
* *** HandlerGetRowsCols  ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::HandlerGetRowsCols()
{
    char  response[HANDLERSTRSIZE] = "";
    char  inquiry[HANDLERSTRSIZE] = "";
    char tmpchar;
    int ColsI;

    strncpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerRowsCols),sizeof(inquiry)-1);

    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response);
    }
//    sscanf(response,"%c,%c",&sRows[0], &sCols[0]);
    char *tokptr = strtok(response,",");
    if (tokptr) 
      { 
        memset(TWMaxX,0x00,sizeof(TWMaxX));
        strncpy(TWMaxX, tokptr,sizeof(TWMaxX)-1); 
      }
    tokptr = strtok(NULL,",");
    if (tokptr) 
      { 
        memset(TWMaxY,0x00,sizeof(TWMaxY));
        strncpy(TWMaxY, tokptr,sizeof(TWMaxY)-1); 
      }

/*
    sscanf(response,"%s, %s",TWMaxX, TWMaxY);
    sscanf(response,"%d,%d",&RowsI, &ColsI);
    sRows = IntToAscii->itoa(tmpx);
    sCols = IntToAscii->itoa(tmpy);
*/
}


/*****************************************************************************
* *** HandlerGetStripID   ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::HandlerGetStripID(char * s_StripID)
{
    char  response[HANDLERSTRSIZE] = "";
    char  inquiry[HANDLERSTRSIZE] = "";

    strncpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerStripID),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response);
    }
    strcpy(s_StripID,response);
}


/*****************************************************************************
*  HandlerGetMediaOrientation
*
* PARAMETERS
*******************************************************************************/
void TIHandler::HandlerGetMediaOrientation()
{
    char  response[HANDLERSTRSIZE] = "";
    char  inquiry[HANDLERSTRSIZE] = "";

    strncpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerRotation),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response);
    }
    WaferRotation = atoi(response);
}

/*****************************************************************************
*  HandlerGetOriginLocation
*
* PARAMETERS
*******************************************************************************/
void TIHandler::HandlerGetOriginLocation()
{
    char  response[HANDLERSTRSIZE] = "";
    char  inquiry[HANDLERSTRSIZE] = "";

    strncpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerOrLoc),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response);
    }
    orloc = atoi(response);
}



/*****************************************************************************
* *** HandlerGetSiteOffsets  ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::HandlerGetSiteOffsets()
{
    char  inquiry[HANDLERSTRSIZE] = "";
    char  response[HANDLERSTRSIZE] = "";


    int index = 0;
/* Since size of array is unknow, initialize needs to be done by calling procedure
    for (index = 0; index <= ev_MaxSite; index++)
    {
      SiteXOffset[index] = 0;
      SiteYOffset[index] = 0;
    }
*/
    strncpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerXYoffset),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response);
    }
    char *tokptr = strtok(response, ":,;");
    while (tokptr)
    {
         int sitenum, Xoffset, Yoffset;
         sitenum = atoi(tokptr);                              // Convert the integer
         tokptr = strtok(NULL, ":,;");                        // Get second part of first bin data
         if (tokptr)
         {
           xoffset_from_site1[sitenum] = atoi(tokptr);                            // Convert the integer
           tokptr = strtok(NULL, ":,;");                       // Set ptr to next bin data
           if (tokptr)
           {
             yoffset_from_site1[sitenum] = atoi(tokptr);                            // Convert the integer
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
void TIHandler::HandlerGetXY()
{
    char response[HANDLERSTRSIZE];
    char inquiry[HANDLERSTRSIZE];
    int XPos = 0;
    int YPos = 0;
    int site;

    strncpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerXY),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response);
      sscanf(response,"%d,%d,%d,%d",&StartOfStrip, &EndOfStrip, &XPos, &YPos);
    }
    char  tmpstr[HANDLERSTRSIZE] = "";
    // DEBUG sprintf(tmpstr, " %d, %d, %f, %f",XPos, YPos, xoffset_from_site1[2], yoffset_from_site1[2] );
    LogMsg(tmpstr);

  for (NumSitesTested = 0, site=1; site <= num_loaded_sites; site++)
  {    // go through the loaded sites
    if (site <= max_handler_site) // Make sure the handler can support this site
    {    
             if (loaded_sites[site]) { NumSitesTested++; }
             xcoords[site] = XPos + (int) xoffset_from_site1[site];
             ycoords[site] = YPos + (int) yoffset_from_site1[site];
    }
  }

}


/*****************************************************************************
* *** InitTestWareVariables ***
*
*  DESCRIPTION:
*    Initializes the TestWare related variables 
*****************************************************************************/
void TIHandler::InitTestWareVariables(ProgramControl *program)
{

    // Get TIProgramName, TIDeviceProgram from test program, initialize TWProg
        strncpy(ProgramName,  GetTestProgramExpression(program, "TIProgramName.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(ProgramName)-1);
        strncpy(DeviceProgram,  GetTestProgramExpression(program, "TIDeviceProgram.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(DeviceProgram)-1);
        strncpy(TITestType, GetTestProgramExpression(program, "TITestType.Typ.TIGlobalTypes", EVX_SHOW_EXPRESSION),sizeof(TITestType)-1);
        strncpy(TISMS370Lot, GetTestProgramExpression(program, "TISMS370Lot.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(TISMS370Lot)-1);
        strcpy(TWCurrentSMS370Lot, "");
        strncpy(TWProg,GetTestProgramExpression(program, "TWPROGNAME.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(TWProg)-1);

        // Check TWProg for any extension (like .eva or .EVA) and truncate if it exists
        char* progextension;
        progextension = strchr(TWProg, (int) '.');
        if (progextension != NULL)
        {
          progextension = '\0';
        }

    strncpy(TWNumCardSites, GetTestProgramExpression(program, "TWNUMCARDSITES.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(TWNumCardSites)-1);
    if ((strlen(TWNumCardSites) > 0) && !IsBlankStr(TWNumCardSites))
    {
      TWNumCardSitesVal = atoi(TWNumCardSites);
    }
    else
    {
      TWNumCardSitesVal = num_loaded_sites;
    }

}



/*****************************************************************************
* *** InitSiteVariables ***
*
*  DESCRIPTION:
*    Initializes the variables that control management of multisite testing
*****************************************************************************/
void TIHandler::InitSiteVariables(ProgramControl *program)
{
    ASSERT(max_handler_site <= ev_MaxSite);
    // get loaded site information before polling handler
    num_loaded_sites = program->getNumberOfLoadedSites()-1;       //  enVision is ALWAYS high by 1,
                                                                  //  because of 0 vs. 1 array indexing
    if (EVXA_ChkError(program, "getNumberOfLoadedSites")) 
        {
          num_loaded_sites = 0;
        }
    loaded_sites = program->getLoadedSites();
    if (EVXA_ChkError(program, "getLoadedSites"))
        {
          loaded_sites = 0;
        }
    current_insertion = 0;
    for (int i=0; i <= ev_MaxSite; i++)
    {   full_sites[i] = 0;
        reinsert_sites[i] = 0;
        firstpass_pass_sites[i] = 0;
        tested_sites[i] = 0;
        selected_sites[i] = 0;
        xcoords[i] = 0;
        ycoords[i] = 0;
        StartOfStrip = 0;
        EndOfStrip   = 0;
        orloc        = 0;
        switch (i)
        {
            case 0 :
            case 1 :
                xoffset_from_site1[i] = 0;        // Reported by TWAC
                yoffset_from_site1[i] = 0;        // Reported by TWAC
                TWxoffset_from_site1[i] = 0;        // Reported by TWAC
                TWyoffset_from_site1[i] = 0;        // Reported by TWAC
                break;
            default:
                xoffset_from_site1[i] = i*1;      // For diagonal probe cards,
                yoffset_from_site1[i] = i*1;      // up and to the right. 
                TWxoffset_from_site1[i] = i*1;      // For diagonal probe cards,
                TWyoffset_from_site1[i] = i*1;      // up and to the right. 
                break;
        }
        SaveReprobeBin[i] = NO_REPROBE_BIN;
    }


} // TIHandler::InitSiteVariables

/*****************************************************************************
* *** ExtIntfInit ***
*
*  DESCRIPTION:
*    Initializes the EIM. Calls _ExtIntfInit which actually does the work.
*****************************************************************************/
void TIHandler::ExtIntfInit(ProgramControl *program, const int head) 
{
    _ExtIntfInit(program, head);

} // TIHandler::ExtIntfInit



/*****************************************************************************
* *** _ExtIntfInit ***
*
*  DESCRIPTION:
*    Initializes the EIM. Get information from a configuration file or
*    uses defaults.
*****************************************************************************/
void TIHandler::_ExtIntfInit(ProgramControl *program, const int head)
{

    // if we are a default EIM then the head value will be negative
    if (head < 0)
    {    Head = -head;
        DefaultEim = TRUE;
    }
    else
    {    Head = head;
    }

    getTesterName(TesterName);
    LogMsg("Starting TIHandler");

    TestWareInitialized     = FALSE;
    EndOfUnitStringReady    = FALSE;



    TimerIdPoll = TIMERID_POLL + Head;
    TimerIdTestStart = TIMERID_TESTSTART + Head;

    // get the test head connection for writeln w/o need of program pointer
    TestHeadConn = program->getTestheadConnection();
    if (EVXA_ChkError(program, "getTestheadConnection")) { TestHeadConn = 0; }

    char namebuf[256] = {'\0'};
    char* name = namebuf;
    int namelen=sizeof(namebuf);
    if (gethostname(name, namelen) != 0) { strcpy(name, "host?"); }
    strncpy(HostName, name,sizeof(HostName)-1);

    LogMsg("%s - %s host:%s head:%d Instance:%d", STR_REV_NUM, STR_REV_DATE, TesterName, Head, InstanceCount);
    // get the option string & set flags according to whether specific chars are in str
    boolean DoLoopBackTest = FALSE, OptionsFound;
    const char *ovstr = GetOpVarStr(program, STR_OPVAR_NM_OPTIONS, 0);
    if (ovstr)
    {    // re-initialize on each reset
//        InitOnReset = strchr(ovstr, 'R') ? TRUE : FALSE;
        // operational logging for the EIM
        EnableMessages = strchr(ovstr, 'L') ? TRUE : FALSE;
        // I/O logging for serial P849 protocol
                if (HandlerCommClass == RS232Handler) {
          P849.EnableLogIO(strchr(ovstr, 'S') ? TRUE : FALSE);
                }
        // serial loop back test
        DoLoopBackTest = strchr(ovstr, 'U') ? TRUE : FALSE;

        LogMsg("Read OpVar: %s=\"%s\"", STR_OPVAR_NM_OPTIONS, ovstr);
        OptionsFound = TRUE;
    }
    else
    {    OptionsFound = FALSE;
    }


    // general settings
    // operational logging for the EIM (opvar overrides)
    EnableMessages          = OptionsFound ? EnableMessages :  TRUE;
    LogMessages             = TRUE;
    TestStartTimeout_ms     = DFLT_TESTSTART_TIMEOUT;
    HandlerTimeout_ms       = DFLT_HNDLR_TIMEOUT;
    PollingInterval_ms      = DFLT_POLLING_INTERVAL;
    SlowPollingInterval_ms  = DFLT_SLOWPOLLING_INTERVAL;
    PostBinDelay_ms         = (HandlerCommClass == RS232Handler) ? FTINDEXMIN : PROBEINDEXMIN;
    MaxBin                  = MAX_HANDLER_BIN;
    DumpBin                 = DFLT_DUMP_BIN;
    ExceedBin               = DFLT_EXCEED_BIN;
    EvxStreams              = LookupEvxStreamSpecifier(DFLT_EVX_STREAMS);
    // sanity check/correction on bin settings
    MaxBin                  = MaxBin < MAX_HANDLER_BIN ? MaxBin : MAX_HANDLER_BIN;
    DumpBin                 = DumpBin < MaxBin ? DumpBin : ExceedBin;


    InitSiteVariables(program);                     // Initialize multisite control variables
    TestTimeProfileInitialize();

} // TIHandler::_ExtIntfInit



/*****************************************************************************
* *** ExtIntfInput ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::ExtIntfInput(ProgramControl *program, int head, int hwid, int event)
{
    DBG_MSG("TIHandler::ExtIntfInput");
    program = program; head = head; hwid = hwid; event = event;
    LogMsg("ExtIntfInput");
} // TIHandler::ExtIntfInput



/*****************************************************************************
* *** ExtIntfExit ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::ExtIntfExit(ProgramControl * /*program*/, boolean /*last*/) 
{
    LogMsg("TIHandler setting intocontactor FALSE and exiting");
    HandlerSetIntocontactor(FALSE, Verify);
    

} // TIHandler::ExtIntfExit





/*****************************************************************************
* *** StartTest ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::StartTest(ProgramControl * program, const char * /*text_msg*/)
{

    
    DBG_MSG("StartTest");

    SetTestStartTimer(0);                               //  Got a start test, turn off the timer
    if (Error) 
    { 
        Error = FALSE; 
        switch (HandlerCommClass)
        {
            case RS232Handler :
                P849.ClrError();        // keep going
                break;
            case TWACHandler :
                TWACProber->ClrError();  // keep going
                break;
            default : break;
        }
    }


    // After the inital start this entry point is invoked by EndOfTest (via
    // PollSites via QuerySites via program->start())
    if (!ProgramInitiatedStart)
    {    // user caused Start manually
        UnitStartTime = time(NULL);
        LogMsg("Manually generated StartTest");
        ManualStartTest = TRUE;
        if (HandlerCommClass == HandTestHandler)
        {    
            QuerySites(program);
        }
    }
    else
    {
        ManualStartTest = FALSE;                  // Reset ManualStartTest for next unit
    }
    ProgramInitiatedStart = FALSE;
} // TIHandler::StartTest



/*****************************************************************************
* *** EndOfTest ***
*
*  DESCRIPTION:
*    Called at the end of the test flow. Also called after a reset.
*    Does the binning.
*****************************************************************************/
void TIHandler::EndOfTest(ProgramControl *program, const int array_size,
                 const int site[], const int serial[], const int hwbin[],
                 const int swbin[], const int pass[]) 
{
    LogHandlerComm(1, "ENDOFTEST");

    TestInProgress = FALSE;
    if ((current_insertion == 1) || (HandlerCommClass == HandTestHandler)) // First insertion
    {
        TesterProfile(TEST_IN_PROGRESS_END, "Testing completed", array_size, pass);
        for (int site_num=1; site_num <= max_handler_site; site_num++)
        {
          if (pass[site_num])
          {
            firstpass_pass_sites[site_num] = pass[site_num];
          }
        }
    }
    else
        TesterProfile(REINSERT_IN_PROGRESS_END, "Testing completed", array_size, pass);


    // Bin the selected sites
    DoBinning(program, array_size, site, serial, hwbin, swbin, pass, current_insertion);


    // start the handler timeout timer after binning complete
    HandlerTimer.start(HandlerTimeout_ms);
    EVXA_ChkError(program, program->setSelectedSites(num_loaded_sites+1, loaded_sites), "Set all sites active");

    if (!ManualStartTest)
    {                                           // Do not start polling if Manual Start
        long PostBinWait = PostBinDelay_ms - BinningTimer.elapsed();  // If not enough time has elapsed since the bin command, set a timer and wait before
                                                                      // polling. This is because the handler can't handle comms well when its busy.
        DBG_VAL(OperationalTimer.elapsed());                          // total time since we started the test
        DBG_VAL(BinningTimer.elapsed());                              // time since we sent the bin command
        if (PostBinWait > 0) { ms_sleep(PostBinWait); }
        SetPollingTimer(HandlerMessageWaiting ? 1 : PollingInterval_ms);  // Start the polling timer,
        IgnoreAllTests = TRUE;                                            // BUT ignore all requests for testing until EVXA says it is OK
    }

} // TIHandler::EndOfTest



/*****************************************************************************
* *** Resetting ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::Resetting(ProgramControl * /*program*/, const char * text_msg)
{
    LogMsg("Resetting : %s", text_msg);
    if (HandlerCommClass != UNSUPPORTEDHandler)
    { 
      BinningTimer.start();              // Ensure no bogus OEE data
      ReprobeTimer.start();              // Reset reprobe timer
    }                       

    user_reset = TRUE;
    ProgramInitiatedStart = FALSE;
    Error = FALSE;
    switch (HandlerCommClass)
    {
        case RS232Handler :
            P849.ClrError();        // keep going
            break;
        case TWACHandler :
            TWACProber->ClrError();  // keep going
            break;
        default : break;
    }

} // TIHandler::Resetting



/*****************************************************************************
* *** EndOfReset ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::EndOfReset(ProgramControl * /*program*/, const char * text_msg) 
{
    LogMsg("Resetting complete : %s", text_msg);
    if (HandlerCommClass != UNSUPPORTEDHandler)
    { 
      BinningTimer.start();              // Ensure no bogus OEE data
      ReprobeTimer.start();              // Reset reprobe timer
    }                       
}



/*****************************************************************************
* *** LoadTestProg ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::LoadTestProg(ProgramControl * /*program*/, const char * /*text_msg*/) 
{
}



/*****************************************************************************
* *** EndLoadTestProg ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::EndLoadTestProg(ProgramControl* /*program*/, const char *text_msg)
{
    LogMsg("EndLoadTestProg %s", text_msg);


    


} // TIHandler::EndLoadTestProg



/*****************************************************************************
* *** DeletingTestProg ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::DeletingTestProg(ProgramControl* program, const char * /*text_msg*/)
{
    LogMsg("DeletingTestProg. Polling set to OFF");
    SetPollingTimer(0);                           // Stop polling to unload program
    if (TestWareCheck(program))
       TestWareEndSegment(program, "ABORT", "PROGRAM_ABNORMAL_EXIT=program_terminated", TRUE);    // Send only E message
    TestProgramLoaded = FALSE;
    num_loaded_sites = 0;

} // TIHandler::EndDeletingTestProg



/*****************************************************************************
* *** ExtIntfSendCommand ***
*
* DESCRIPTION:
*    Called when a client wants to send a command to a device.
*    This is the way commands other than the ones in the EIM can be called.
*    For example: setting/querying temperature.
*****************************************************************************/
void TIHandler::ExtIntfSendCommand(ProgramControl *program, const ExtIntfPort port_type, const int /*address*/, const char *commandData, const int responseNeeded, const int fid)
{
    ASSERT(program != NULL);
    ASSERT(commandData != NULL);
    DBG_VAL(commandData);

    // check if the message is for this EIM instance if so evaluate and execute
    //if (port_type == EXTINTF_SERIAL && address == P849.GetNumber())
    if (port_type == EXTINTF_SERIAL)
    {
        if (*commandData == '@')    // if 1st char is @ then its a local EIM command
                   {
            commandData++;    // skip the intro character

//            StoreGpibResponse("\0", fid);                 // Clear response buffer, don't resend old data

            if (strcmp(commandData, "TWNS")==0)          // TestWare new segment
            {    
                if (IsStripHandler) {
                  HandlerNewLot();
                }
                if (TestWareCheck(program)) 
                    TestWareNewSegment(program);
            }
            else if (strncmp(commandData, "TWES", 4)==0)    // TestWare end segment
            {   
                const char* elotstr = "";
                if (strlen(commandData) > 4)
                  elotstr = commandData+5;
                if (TestWareCheck(program))
                  TestWareEndSegment(program, elotstr, "");
            }
            else if (strcmp(commandData, "NEWLOT")==0)    // New Lot start
            {    
                InitTestWareVariables(program);
                InitSiteVariables(program);
                TestTimeProfileInitialize();
                strncpy(TISMS370Lot, GetTestProgramExpression(program, "TISMS370Lot.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(TISMS370Lot)-1);
            }
            else if (strcmp(commandData, "ENDLOT")==0)    // End Lot processing
            {    
                LogTestTimeProfile(program);
                if (TestWareCheck(program))
                  TestWareEndLot(program);
            }
            else if (strcmp(commandData, "CHL")==0)                // Check Handler link, update handler information variables
            {                                                      // This request is made after Program completes loading ONLY!
              if (!TestProgramLoaded) { SetUpHandler(program); }   // No CAL was done, so handler did not get set up
              boolean twmsg = FALSE;
              while (!TestWareCheck(program, TRUE)) {
                if (!twmsg) { LogTestWareError("TestWare Initialization FAILED", "", 0); }
                NotifyUser("TestWare not ready. Be sure Tdcode is running");
                twmsg = TRUE;
                ms_sleep(DFLT_SER_MSG_TOTAL_TIMEOUT);
              }
              if (twmsg) { LogTestWareError("TestWare Initialization COMPLETE", "", 0); }
              InitTestWareVariables(program);                 // Initialize TestWare variables
              InitSiteVariables(program);                     // Initialize multisite control variables
              GetReprobeInhibitList(program);
              if (CheckHandlerLink()) {
                 LogMsg("Test for initial handler link PASSED.");
                 if (!Polling) {
                   SetPollingTimer(SlowPollingInterval_ms);
                   SetPollingTimer(0);
                 }
                 TesterProfileClearAll();
                 PendingOEEMessages.reset();                                // Make sure OEE message string is blank to start
                 HandlerTimer.start();                                      // Loadtime HandlerTimer startup
                 BinningTimer.start();                                      // Start BIN Timer after initial load
                 ReprobeTimer.start();                                      // Start REPROBE Timer after initial load
                 ProfileIndex.ProfileCountingEnabled = TRUE;
                 StoreGpibResponse("HANDLERREADY", fid);
              }
              else {
                 LogMsg("Test for initial handler link FAILED.");
                 StoreGpibResponse("HANDLERNOTREADY", fid);
              }
            }
            else if (strcmp(commandData, "TL")==0)    // test-link
            {   ASSERT(responseNeeded);
                switch (HandlerCommClass)
                {
                   case RS232Handler : 
                     StoreGpibResponse(P849.CheckLink() ? "1" : "0", fid);
                     break;
                   case TWACHandler :
                     StoreGpibResponse(TWACProber->CheckLink() ? "1" : "0", fid);
                     break;
                   default :
                     { LogMsg("HandlerType = %d", HandlerType); 
                     LogMsg("4. Unsupported Handler Type %d in ExtIntfSendCommand. Command %s", HandlerType, commandData);
                     }
                     break;
                }
            }
            else if (strcmp(commandData, "PR")==0)    // print "@PR:<message>"
            {   const char* str = strchr(commandData, ':');
                LogMsg(str ? str : "");
            }
            else if (strcmp(commandData, "HT")==0)    // force handler timeout
            {
                HandlerTimeoutEvent = TRUE;
                LogMsg("Force Handler timeout waiting for parts. Polling set to %d", SlowPollingInterval_ms);
                SetPollingTimer(SlowPollingInterval_ms); // don't eat up CPU waiting for parts
            }
            else if (strcmp(commandData, "TE")==0)    // Send TESTING_END OEE message
            {
                char stopstr[50];
                if      (ProductionMenuEvent) strcpy(stopstr, "Stop for ProductionMenu");
                else if (DataProcessingEvent) strcpy(stopstr, "Stop for Event Processing");
                else strcpy(stopstr, "ERR : Stop for Unknown Reason");
                if (!UnitWaitAfterMenu)
                {
                   TesterProfile(TESTING_END, stopstr, 0, 0);
                }
            }
            else if (strcmp(commandData, "SPD")==0)    // Stop for a data processing event (SPCMidLot, 
                                                                //HandlerSPCFail, New lotinfo file, HandlerBinCheckSPC @ test)
            {
                if (HandlerTimeoutEvent)
                  {  // we have interrupted a HandlerTimeout event with a Data Processing event
                     TesterProfile(HANDLER_RESTART, "Restart for Data during Timeout", 0, 0);
                     TesterProfile(TESTING_BEGIN, "Start code for following stop code", 0, 0);
                  }
                else if (DataProcessingEvent)
                  {  
                     UnitWaitAfterMenu = FALSE;
                     TesterProfile(TESTING_BEGIN, "Start waiting for DataProcessing start", 0, 0);
                  }
                PollingEnabled = FALSE;
                SetPollingTimer(0);
                if (HandlerTimeoutEvent)
                {
                    HandlerTimeoutEvent = FALSE;
                }
                else
                {  // we have interrupted polling for some data processing event
                    DataProcessingEvent = TRUE;
                }
            }
            else if (strcmp(commandData, "SLI")==0)    // Start after a data processing event (New lotinfo, AutoRescreen)
            {
                HandlerTimeoutEvent = FALSE;
                PollingEnabled = TRUE;
                HandlerTimer.start(HandlerTimeout_ms);        // Restart handler timeout timer
                BinningTimer.start();                         // Reset binning timer
                ReprobeTimer.start();                         // Reset reprobe timer
                TesterProfile(TESTING_BEGIN, "Start after segment", 0, 0);
                ClearStopReasons();
                SetPollingTimer(PollingInterval_ms);
            }
            else if (strcmp(commandData, "STD")==0)    // Start after a data processing event (SPCMidLot, Popup)
            {
                PollingEnabled = TRUE;
                HandlerTimer.start(HandlerTimeout_ms);        // Restart handler timeout timer
                BinningTimer.start();                         // Reset binning timer
                ReprobeTimer.start();                         // Reset reprobe timer
                SetPollingTimer(PollingInterval_ms);
            }
            else if (strcmp(commandData, "SPC")==0)    // Start after a HandlerSPC Fail
            {
                HandlerTimeoutEvent = TRUE;                   // Set back to timed out condition
                PollingEnabled = TRUE;
                HandlerTimer.start(HandlerTimeout_ms);        // Restart handler timeout timer
                BinningTimer.start();                         // Reset binning timer
                ReprobeTimer.start();                         // Reset reprobe timer
                SetPollingTimer(PollingInterval_ms);
            }
            else if (strcmp(commandData, "SP")==0)    // Production menu event interrupt
            {
                if (HandlerTimeoutEvent)
                  {  // we have interrupted a HandlerTimeout event with OperatorMenu
                     HandlerTimeoutEvent = FALSE;
                     TesterProfile(HANDLER_RESTART, "Restart for Menu during Timeout", 0, 0);
                     TesterProfile(TESTING_BEGIN, "Start code for following stop code", 0, 0);
                  }
                else if (UnitWaitAfterMenu) 
                  { // we have interrupted a WaitForUnits after previous menu
                     UnitWaitAfterMenu = FALSE;
                     TesterProfile(TESTING_BEGIN, "Start code for 2nd ProdMenu", 0, 0);
                     BinningTimer.start();
                     ReprobeTimer.start();                         // Reset reprobe timer
                  }
                else if (DataProcessingEvent) 
                  { // we have interrupted interrupted immediately after data processing
                     DataProcessingEvent = FALSE;
                     TesterProfile(TESTING_BEGIN, "Start code for post-DataProcessing", 0, 0);
                     BinningTimer.start();
                     ReprobeTimer.start();                         // Reset reprobe timer
                  }
                HandlerTimeoutEvent = FALSE;
                ClearStopReasons();
                PollingEnabled = FALSE;
                ProductionMenuEvent = TRUE;
                SetPollingTimer(0);
            }
            else if (strcmp(commandData, "ST")==0)    // Production Menu done, restart polling
            {
                strncpy(HandlerID, GetTestProgramExpression(program, "TIHandlerID.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(HandlerID)-1);
                strncpy(HandlerSWRev, GetTestProgramExpression(program, "TIHandlerSWRev.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(HandlerSWRev)-1);
                HandlerTimeoutEvent = FALSE;
                HandlerTimer.start(HandlerTimeout_ms);        // Restart handler timeout timer
                BinningTimer.start();
                ReprobeTimer.start();                         // Reset reprobe timer
                UnitWaitAfterMenu = TRUE;
                PollingEnabled = TRUE;
                SetPollingTimer(PollingInterval_ms);
            }
            else if (strcmp(commandData, "EOU")==0)    // Store EndOfUnit string for transmission
            {
                if (EndOfUnitStringReady) {
                   StoreGpibResponse(EndOfUnitBuffer, fid);
                   *EndOfUnitBuffer = '\0';
                   EndOfUnitStringReady  = FALSE;
                }
                else if (ManualStartTest && (HandlerCommClass != HandTestHandler)) {
                   StoreGpibResponse("MANUAL START TEST", fid);
                }
                else
                   StoreGpibResponse("EOU NOT READY", fid);
            }
            else if (strcmp(commandData, "FP")==0)    // Force handler polling to start again
            {
                LogMsg("Attempting to reinitialize HandlerPolling.");
                PollSites(program);
            }
            else if (strcmp(commandData, "SPOEE")==0)    // Request for OEE stop
            {
                PollingEnabled = FALSE;
                SetPollingTimer(0);
            }
            else if (strcmp(commandData, "OEE")==0)       // Request for OEE markers
            {
                StoreGpibResponse(PendingOEEMessages.ptr(), fid);
                PendingOEEMessages.reset();
            }
            else if (strcmp(commandData, "STOEE")==0)    // Start after OEE stop
            {
                PollingEnabled = TRUE;
                SetPollingTimer(PollingInterval_ms);
            }
            else if (strcmp(commandData, "RPH")==0)    // Set ReprobeInhibit list
            {
                GetReprobeInhibitList(program);
            }
            else if (strcmp(commandData, "ZTST")==0)    // Run the AutoZ Test
            {
                TWACZTest("ZHEIGHT=-60", program);
            }
            else if (strcmp(commandData, "HANDLERAUTOZ")==0)    // Run the AutoZ Test
            {
                HandlerAutoZRoutine(program, fid);
            }
            else if (strcmp(commandData, "PL")==0)    // Set to control initial TesterProfile TESTING_BEGIN
            {
                ProgramLoadComplete = TRUE;
            }
            else if (strncmp(commandData, "TWPI", 4)==0)   // Send an immediate P message
            {
                commandData+=5;                            // Skip the command part, get to the message
                PutTWData(program, commandData);           // Send the P message immediately
            }
            else if (strncmp(commandData, "TWP", 3)==0)    // New TestWare P message embedded. Format TWP=P ........
            {
                commandData+=4;                            // Skip the command part, get to the message
                TestWareAddPMessage(program, commandData);
            }
            else if (strncmp(commandData, "ETW", 3) == 0)  // Disable EIM from processing Test Start/End
            {
                IgnoreAllTests = TRUE;
            }
            else if (strncmp(commandData, "DETW", 4) == 0) // Enable EIM to process Test Start/End
            {
                IgnoreAllTests = FALSE;
            }
            else if (strncmp(commandData, "HCL", 3) == 0) // Enable EIM to process Test Start/End
            {
                HandlerCommLogEnable = TRUE;
            }
            else if (strncmp(commandData, "SVCE", 4) == 0) // SVC mode is on, maxsite = 1
            {
                SVCMODE = TRUE;
            }
            else if (strncmp(commandData, "SVCO", 4) == 0) // SVC mode is off
            {
                SVCMODE = FALSE;
            }
            else
            {   zstr msg("Unrecognized EIM command \"");
                msg << commandData << "\"";
                LogMsg(msg);
            }
        }
        else    // send the command to the handler
        {
           VerifyHandlerMessage verify = Verify;
           if (*commandData == '^')            // if 1st char is ^ then its a NoVerify handler command
           {
             commandData++;                   // Skip the first character
             verify = NoVerify;
           }
           boolean savepolling = FALSE;
           if (Polling) {                      // Turn polling off to talk to handler
             SetPollingTimer(0);
             savepolling = TRUE;
           }
           if (responseNeeded != 0)
           {    char temp[HANDLERSTRSIZE] = "";
             if (HandlerQuery(commandData, temp, responseNeeded))
               {  if (*temp == '\0')
                  {
                    if (responseNeeded != 1) { LogError("HandlerQuery returned NULL string : cmd = %s", commandData); }
                    StoreGpibResponse("", fid);
                  }
                  else if (strlen(temp) > HANDLERSTRSIZE)
                  {
                    temp[HANDLERSTRSIZE-1]='\0';     // Add null terminator at end
                    LogError("HandlerQuery returned string > legal length cmd = %s: resp = %s", commandData, temp);
                    StoreGpibResponse(temp, fid);
                  }
                  else
                  {
                    StoreGpibResponse(temp, fid);
                  }
               }
             else
               {    StoreGpibResponse("", fid);
               }
           }
           else
           {    HandlerSet(commandData, verify);
           }
           if (savepolling)               // Turn polling back on if necessary
           {
             SetPollingTimer(PollingInterval_ms);
           }
        }
    }

}



/*****************************************************************************
* *** ExtIntfGetData ***
*
* DESCRIPTION:
*    Called when a client wants to get data from a device.
*****************************************************************************/
void TIHandler::ExtIntfGetData(ProgramControl *program, const ExtIntfPort port_type, const int /*address*/, char *commandData, const int fid)
{
    ASSERT(program != NULL);

//    if (port_type == EXTINTF_SERIAL && address == P849.GetNumber())
    if (port_type == EXTINTF_SERIAL )
    {    ASSERT(commandData != NULL); 
        GetStoredGpibResponse(commandData, fid);
    }
}



/*****************************************************************************
* *** GetMaxBinNumbers ***
*
*  DESCRIPTION: Looks through a BinInfo record and finds the largest HardBin
*               and SoftBin number
*****************************************************************************/
void TIHandler::GetMaxBinNumbers(ProgramControlBinInfoStruct *binptr, int totalbins, int &hbin, int &sbin)
{
  hbin = -1; sbin= -1;
  if (binptr != NULL)
    for (int ii=0; ii<totalbins; ii++)
    {
      if (binptr->d_hwbin[ii] > hbin)
        hbin = binptr->d_hwbin[ii];
      if (binptr->d_swbin[ii] > sbin)
        sbin = binptr->d_swbin[ii];
  }  
}


/*****************************************************************************
* *** GetWaferSoakTime ***
*
*  DESCRIPTION: Determines correct wafer soak time for needle soak
*****************************************************************************/
int TIHandler::GetWaferSoakTime(ProgramControl * program)
{
    strncpy(TITestTemp,  GetTestProgramExpression(program, "TITestTemp.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(TITestTemp)-1);
    strncpy(TINeedleSoakTime,  GetTestProgramExpression(program, "TINeedleSoakTime.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(TINeedleSoakTime)-1);
    TITestTempVal = atoi(TITestTemp);
    TINeedleSoakTimeVal = atoi(TINeedleSoakTime);
    if (TINeedleSoakTimeVal > 0) 
      return TINeedleSoakTimeVal;
    else
      return (TITestTempVal > 30 ? (TITestTempVal - 30) * 2 : 0);
}

/*****************************************************************************
* *** ConvertUMCChar
*
*  DESCRIPTION: Converts alphanumeric UMC characters to two-character TI numerics
*****************************************************************************/

char* TIHandler::ConvertUMCChar(char inchr)
{
  static char outstr[10];
  switch (inchr)
  {
    case '0': strcpy(outstr, "00"); break;
    case '1': strcpy(outstr, "01"); break;
    case '2': strcpy(outstr, "02"); break;
    case '3': strcpy(outstr, "03"); break;
    case '4': strcpy(outstr, "04"); break;
    case '5': strcpy(outstr, "05"); break;
    case '6': strcpy(outstr, "06"); break;
    case '7': strcpy(outstr, "07"); break;
    case '8': strcpy(outstr, "08"); break;
    case '9': strcpy(outstr, "09"); break;
    case 'A':
    case 'a': strcpy(outstr, "10"); break;
    case 'B':
    case 'b': strcpy(outstr, "11"); break;
    case 'C':
    case 'c': strcpy(outstr, "12"); break;
    case 'D':
    case 'd': strcpy(outstr, "13"); break;
    case 'E':
    case 'e': strcpy(outstr, "14"); break;
    case 'F':
    case 'f': strcpy(outstr, "15"); break;
    case 'G':
    case 'g': strcpy(outstr, "16"); break;
    case 'H':
    case 'h': strcpy(outstr, "17"); break;
    case 'I':
    case 'i': strcpy(outstr, "18"); break;
    case 'J':
    case 'j': strcpy(outstr, "19"); break;
    case 'K':
    case 'k': strcpy(outstr, "20"); break;
    case 'L':
    case 'l': strcpy(outstr, "21"); break;
    case 'M':
    case 'm': strcpy(outstr, "22"); break;
    case 'N':
    case 'n': strcpy(outstr, "23"); break;
    case 'O':
    case 'o': strcpy(outstr, "24"); break;
    case 'P':
    case 'p': strcpy(outstr, "25"); break;
    case 'Q':
    case 'q': strcpy(outstr, "26"); break;
    case 'R':
    case 'r': strcpy(outstr, "27"); break;
    case 'S':
    case 's': strcpy(outstr, "28"); break;
    case 'T':
    case 't': strcpy(outstr, "29"); break;
    case 'U':
    case 'u': strcpy(outstr, "30"); break;
    case 'V':
    case 'v': strcpy(outstr, "31"); break;
    case 'W':
    case 'w': strcpy(outstr, "32"); break;
    case 'X':
    case 'x': strcpy(outstr, "33"); break;
    case 'Y':
    case 'y': strcpy(outstr, "34"); break;
    case 'Z':
    case 'z': strcpy(outstr, "35"); break;
    default : strcpy(outstr, "xx"); break;
  }
  return outstr;
}

/*****************************************************************************
* *** ConvertUMCWaferNumber
*
*  DESCRIPTION: Converts alphanumeric UMC 4-character WaferNumber to
*               7-digit TI wafer number
*****************************************************************************/

char* TIHandler::ConvertUMCWaferNumber(const char* wafid)
{
  static char outstr[10];
  char tstr[10];
  int num1 = atoi(ConvertUMCChar(wafid[1])) + 36;
  int num2 = atoi(ConvertUMCChar(wafid[2]))*36*36 + atoi(ConvertUMCChar(wafid[3]))*36 + atoi(ConvertUMCChar(wafid[4]));
  strncpy(tstr, IntToAscii->itoa(num2),sizeof(tstr)-1);

  strncpy(outstr, IntToAscii->itoa(num1),sizeof(outstr)-1);   // First two characters of converted lot number
  for (int ii=1; ii<=(5-strlen(tstr)); ii++)      // If conversion of chars 2-4 is <5 char result, pad with "0"
  {
    strcat(outstr, "0");
  }
  strcat(outstr, tstr);                           // Conversion result of UMC WafNum characters 2-4
  return outstr;
  
}

/*****************************************************************************
* *** ConvertCharteredYear
*
*  DESCRIPTION: Converts one alpha character to equivalent 2 character year, 
*               A = 04; B = 05; etc
*****************************************************************************/

char* ConvertCharteredYear(const char year)
{
  static char yearstr[10]= "99";
  switch (year)
  {
    case 'A':
    case 'a': strcpy(yearstr, "04"); break;
    case 'B':
    case 'b': strcpy(yearstr, "05"); break;
    case 'C':
    case 'c': strcpy(yearstr, "06"); break;
    case 'D':
    case 'd': strcpy(yearstr, "07"); break;
    case 'E':
    case 'e': strcpy(yearstr, "08"); break;
    case 'F':
    case 'f': strcpy(yearstr, "09"); break;
    case 'G':
    case 'g': strcpy(yearstr, "10"); break;
    case 'H':
    case 'h': strcpy(yearstr, "11"); break;
    case 'I':
    case 'i': strcpy(yearstr, "12"); break;
    case 'J':
    case 'j': strcpy(yearstr, "13"); break;
    case 'K':
    case 'k': strcpy(yearstr, "14"); break;
    case 'L':
    case 'l': strcpy(yearstr, "15"); break;
    case 'M':
    case 'm': strcpy(yearstr, "16"); break;
    case 'N':
    case 'n': strcpy(yearstr, "17"); break;
    case 'O':
    case 'o': strcpy(yearstr, "18"); break;
    case 'P':
    case 'p': strcpy(yearstr, "19"); break;
    case 'Q':
    case 'q': strcpy(yearstr, "20"); break;
    case 'R':
    case 'r': strcpy(yearstr, "21"); break;
    case 'S':
    case 's': strcpy(yearstr, "22"); break;
    case 'T':
    case 't': strcpy(yearstr, "23"); break;
    case 'U':
    case 'u': strcpy(yearstr, "24"); break;
    case 'V':
    case 'v': strcpy(yearstr, "25"); break;
    case 'W':
    case 'w': strcpy(yearstr, "26"); break;
    case 'X':
    case 'x': strcpy(yearstr, "27"); break;
    case 'Y':
    case 'y': strcpy(yearstr, "28"); break;
    case 'Z':
    case 'z': strcpy(yearstr, "29"); break;
    default : strcpy(yearstr, "99"); break;
  }
  return yearstr;
}


/*****************************************************************************
* *** ConvertWaferID
*
*  DESCRIPTION: Takes the WaferID as read by TWAC, and, if it is a UMC or
*               TSMC format, converts it to TI standard WaferID format using
*               the rules spelled out in lot_info_spec_xxx.xls. Then truncates
*               checksum characters of WaferID
*****************************************************************************/
void TIHandler::ConvertWaferID(char* wafid, char* newwafid)
{
  enum WafIDFormat {UnknownWaferIDFormat, TIWaferIDFormat, TSMCWaferIDFormat, 
                                          UMCWaferIDFormat, CHARTEREDWaferIDFormat};
  WafIDFormat wafidtype;

  char* dashpos;
  char* dotpos;

  dashpos = strchr(wafid, (int) '-');
  dotpos = strchr(wafid, (int) '.');
  if (dashpos != NULL) {
    switch (dashpos - wafid) {
      case 1 : wafidtype = TIWaferIDFormat; 
               if (strlen(wafid) > 13) 
               {
                 strcpy(wafid+(strlen(wafid)-3), "\0");   // Put back in TEMPORARILY for SPARC
                 strcpy(newwafid, wafid);
               }
               else { LogError("Bad TI WaferIDFormat string: %s", wafid); }
               break;
      case 6 : wafidtype =  TSMCWaferIDFormat;              // Also for SMIC Wafers
               if (strlen(wafid) > 9)
               {
                 if ((wafid[1] >= '0') && (wafid[1] <= '9'))
                 {
                   sprintf(newwafid, "%c-00%s", wafid[0], wafid+1);
                 }
                 else if ((wafid[2] >= '0') && (wafid[2] <= '9'))
                 {
                   sprintf(newwafid, "%c-0%2.2s%s", wafid[0], ConvertUMCChar(wafid[1]), wafid+2);
                 }
                 else
                 {
                   sprintf(newwafid, "%c-%2.2s%2.2s%s", wafid[0], ConvertUMCChar(wafid[1]), ConvertUMCChar(wafid[2]), wafid+3);
                 }
               }
               else { LogError("Bad TSMC WaferIDFormat string: %s", wafid); }
               break;
      case 7 : wafidtype = UMCWaferIDFormat; 
               if (strlen(wafid) > 9)
               {
                 if ((wafid[0] == 'B') && (wafid[1] == 'J'))             //  UMC8J
                 {
                   sprintf(newwafid, "%2.2s00%5.5s-%2.2s", wafid, wafid+2, wafid+8);
                 }
                 else
                 {
                   sprintf(newwafid, "%c-%7.7s-%5.5s", wafid[0],  ConvertUMCWaferNumber(wafid), wafid+5);
                 }
               }
               else { LogError("Bad UMC WaferIDFormat string: %s", wafid); }
               break;
      case 9 : wafidtype = CHARTEREDWaferIDFormat;  // CSM2 format
               if (strlen(wafid) > 11)
               {
                 sprintf(newwafid, "%c-%2.2s%s", wafid[0], ConvertCharteredYear(wafid[3]), wafid+4);
               }
               else { LogError("Bad CHARTERED WaferIDFormat string: %s", wafid); }
               break;
      default : wafidtype = UnknownWaferIDFormat; 
                strcpy(newwafid, wafid);
                break;
    }
  }
 else if ((dotpos - wafid) == 9)    
  {
    wafidtype = CHARTEREDWaferIDFormat;      // CSM7 format
    if (strlen(wafid) > 11)
    {
      sprintf(newwafid, "%c-%2.2s%5.5s-%2.2s-%2.2s", wafid[0], ConvertCharteredYear(wafid[3]), wafid+4, wafid+10, wafid+12);
    }
    else { LogError("Bad CHARTERED WaferIDFormat string: %s", wafid); }
  }
  else { LogError("Bad WaferIDFormat string: %s", wafid); }
}

/*****************************************************************************
* *** CalculateTWOffsets ***
*
*  DESCRIPTION: Calculates the TestWare rotated offsets based on offset for
*               each unit and wafer rotation to get the "flat down" offset.
*               Uses global Wafer variables, sets global offset variables.
*****************************************************************************/
void TIHandler::CalculateTWOffsets(int site)
{
  const float pi = M_PI;
  float flat_radians, XY_radians, totalradians;
  int signs;
  int Xo, Yo;
  
  if (site == 1) 
  {
    TWxoffset_from_site1[site] = 0;
    TWyoffset_from_site1[site] = 0;
  }
  else
  {
    flat_radians = -1 * WaferRotation * (pi/2);
    if (xoffset_from_site1[site] == 0)
    {
       if (yoffset_from_site1[site] >= 0) {signs = 1; }
       else { signs = -1; }
       XY_radians = (pi/2) * signs;
    }
    else 
    {
       if (xoffset_from_site1[site] > 0) { signs = 1; }
       else { signs = -1; }
       XY_radians = atan(yoffset_from_site1[site] / xoffset_from_site1[site]) + ((pi/2) * (signs-1));
    }
    totalradians = flat_radians + XY_radians;

    TWxoffset_from_site1[site] = zero_round(cos(totalradians) * 
                           sqrt(pow(xoffset_from_site1[site], 2) + pow(yoffset_from_site1[site],2)));
    TWyoffset_from_site1[site] = zero_round(sin(totalradians) * 
                           sqrt(pow(xoffset_from_site1[site],2) + pow(yoffset_from_site1[site],2)));
  }
}

/*****************************************************************************
* *** SetProgramXYVariables ***
*
*  DESCRIPTION: Calculates X, Y, TW_X, and TW_Y, formats to send the program, 
*               and sends them with setExpression
*****************************************************************************/
void TIHandler::SetProgramXYVariables(ProgramControl * program, int* sitevals, int* xvals, int* yvals)
{
  char AllX[100] = "Site(";
  char AllY[100] = "Site(";
  char AllTWX[100] = "Site(";
  char AllTWY[100] = "Site(";
  int site;

  for (site=1; site <= num_loaded_sites; site++)
  {
    if (sitevals[site])
    {
      strncat(AllX, IntToAscii->itoa(xvals[site]),sizeof(AllX)-6);  // terminator plus starting value from total size   
      strncat(AllY, IntToAscii->itoa(yvals[site]),sizeof(AllY)-6);
      strncat(AllTWX, IntToAscii->itoa(atoi(TWXcoordinate) + TWxoffset_from_site1[site]),sizeof(AllTWX)-6);
      strncat(AllTWY, IntToAscii->itoa(atoi(TWYcoordinate) + TWyoffset_from_site1[site]),sizeof(AllTWY)-6);
    }
    else
    {
      strcat(AllX, "0");
      strcat(AllY, "0");
      strcat(AllTWX, "0");
      strcat(AllTWY, "0");
    }
    if (site == num_loaded_sites)
    {
      strcat(AllX, ")");
      strcat(AllY, ")");
      strcat(AllTWX, ")");
      strcat(AllTWY, ")");
    }
    else
    {
      strcat(AllX, ", ");
      strcat(AllY, ", ");
      strcat(AllTWX, ", ");
      strcat(AllTWY, ", ");
    }
  }

  if (program->setExpression("TIXcoordinate.Typ.TIGlobalTypes", AllX) != EVXA::OK)
    LogMsg("FAILed to set TIXcoordinate");
  if (program->setExpression("TIYcoordinate.Typ.TIGlobalTypes", AllY) != EVXA::OK)
    LogMsg("FAILed to set TIYcoordinate");
  if (program->setExpression("STPTWX.Typ.TIGlobalTypes", AllTWX) != EVXA::OK)
    LogMsg("FAILed to set TWXcoordinate");
  if (program->setExpression("STPTWY.Typ.TIGlobalTypes", AllTWY) != EVXA::OK)
    LogMsg("FAILed to set TIYcoordinate");
}


int TIHandler::AutoZTest(const char* zheightstr, ProgramControl *program, char* sendstr)
{
  char      passpins[ev_MaxSite*5];
  char      failpins[ev_MaxSite*5];
  int       totalpasspins;
  int       totalfailpins;
  char      sitepasspins[ev_MaxSite+1][5];
  char      sitefailpins[ev_MaxSite+1][5];
  int       passcnt[ev_MaxSite+1];
  int       failcnt[ev_MaxSite+1];
  char      *currpinstr;
  char      sitestr[200];
  int       site;
  int       rtnval;

  for (site = 1; site <= num_loaded_sites; site++)     // Initialize all multisite arrays
  {
    strcpy(sitepasspins[site], "");
    strcpy(sitefailpins[site], "");
    passcnt[site] = 0;
    failcnt[site] = 0;
  }
  if (program->setExpression("TIExecMiniDiags.Typ.TIGlobalTypes", "FALSE") != EVXA::OK)
    LogMsg("FAILed to set TIExecMiniDiags");
  if (program->setExpression("TIExecZTest.Typ.TIGlobalTypes", "TRUE") != EVXA::OK)
    LogMsg("FAILed to set TIExecZTest");
  program->executeFlow(MINIDIAGS_FLOW, EVXA::WAIT);
  if (!EVXA_ChkError(program, "FAILED to Execute ZSetupOpens"))
  { 
       strncpy(passpins, GetTestProgramExpression(program, "TIZSetupPassNumPins.Meas", EVX_SHOW_MULTI_VALUE),sizeof(passpins)-1);
       strncpy(failpins, GetTestProgramExpression(program, "TIZSetupFailNumPins.Meas", EVX_SHOW_MULTI_VALUE),sizeof(failpins)-1);
       site=1;
       currpinstr = strtok(passpins, ",");
       if (currpinstr != NULL) 
         strncpy(sitepasspins[site], currpinstr,sizeof(sitepasspins[site])-1);
       else
         strcpy(sitepasspins[site], "999");
       do
       {
         site++;
         currpinstr = strtok(NULL, ",");
         if (currpinstr != NULL) 
           strncpy(sitepasspins[site], currpinstr,sizeof(sitepasspins[site])-1);
         else
           strcpy(sitepasspins[site], "999");
       }
       while (currpinstr != NULL);

       site=1;
       currpinstr = strtok(failpins, ",");
       if (currpinstr != NULL) 
         strncpy(sitefailpins[site], currpinstr,sizeof(sitefailpins[site])-1);
       else
         strcpy(sitefailpins[site], "999");
       do
       {
         site++;
         currpinstr = strtok(NULL, ",");
         if (currpinstr != NULL) 
           strncpy(sitefailpins[site], currpinstr,sizeof(sitefailpins[site])-1);
         else
           strcpy(sitefailpins[site], "999");
       }
       while (currpinstr != NULL);
       TotalPinsAllSites = 0;
       totalpasspins = 0;
       totalfailpins = 0;
       strcpy(sendstr, "ZRESULT(PROBER=1");
       strcpy(sitestr, "\0");
       for (site = 1; site <= num_loaded_sites; site++) 
         {
           passcnt[site] = atoi(sitepasspins[site]);
           totalpasspins += passcnt[site];
           if ((passcnt[site] >=1) && (gotfirsttouch == 0))
              gotfirsttouch = 1;
           failcnt[site] = atoi(sitefailpins[site]);
           totalfailpins += failcnt[site];
           TotalPins[site] = passcnt[site] + failcnt[site];
           TotalPinsAllSites+=TotalPins[site];
           sprintf(sitestr, " SITE=%d TOTAL=%d PASS=%d FAIL=%d;", site, TotalPins[site], passcnt[site], failcnt[site]);
           strcat(sendstr, sitestr);           
         }
       strcat(sendstr, ")");

       if (TotalPinsAllSites > 0) 
       {
          const int starstrlen = 50;
          char  starstr[starstrlen];
          char  outstr[TYPSTRLEN];
          int ii;
          for ( ii=0; ii < ((starstrlen*totalpasspins)/TotalPinsAllSites); ii++)
          {
             starstr[ii] = '*';
          }
          for ( ii = ii; ii < starstrlen; ii++)
          {
             starstr[ii] = ' ';
          }
          starstr[starstrlen-1] = '|';
          sprintf(outstr, "Z=%4s   F=%4d   P=%4d   %50s\n", zheightstr, totalfailpins, totalpasspins, starstr);
          TestHeadConn->writeln(EV_DLOG, outstr);
       }
       rtnval=totalpasspins;
  }
  else 
  {
       rtnval=-1;
  }
  if (program->setExpression("TIExecZTest.Typ.TIGlobalTypes", "FALSE") != EVXA::OK)
    LogMsg("FAILed to reset TIExecZTest");
  return rtnval;
}

boolean TIHandler::HandlerAutoZWaitForUnits()
{
  boolean commOK;
  char recvstr[HANDLERSTRSIZE];
  char *siteptr;
  int sitecntr=0;
  do
  {
    if (PollForUnitsP849())
    {
      memset(recvstr,0x00,sizeof(recvstr));
      strncpy(recvstr, P849.GetRecvMsg(),sizeof(recvstr)-1);
      LogHandlerComm(0, P849.GetRecvMsg());
      siteptr = strtok(recvstr, ",;");
      while (siteptr)
      {
        sitecntr++;
        siteptr = strtok(NULL, ",;");
      }
      if (sitecntr == num_loaded_sites)
      {
        return TRUE;
      }
      else if (sitecntr > 0)
      {
        LogError("HandlerAutoZ requires all sites populated, only %d sites are populated", sitecntr);
        return FALSE;
      }
    }
    else 
    { 
      LogError("HandlerAutoZ communication error");
      return FALSE; 
    }
    ms_sleep(25);    
  } while (sitecntr == 0);
}

void TIHandler::HandlerAutoZRoutine(ProgramControl *program, const int fid)
{
  char aclresult[HANDLERSTRSIZE];
  char aclreturn[HANDLERSTRSIZE];
  char handlerstatus[HANDLERSTRSIZE];
  boolean autozstatus = TRUE;
  HandlerSet("AE mode acl 1", Verify);
  if (HandlerAutoZWaitForUnits())
  {
    while (!HandlerAutoZTest(program))
    {
      HandlerSet("AE fail acl .025");
      HandlerQuery("CZ status?", handlerstatus);
      int statusint = atoi(handlerstatus);
      if (((statusint / 65536) % 2) == 1) 
      {
        LogError("ABORT HandlerAutoZ due to overtravel error");
        autozstatus = FALSE;
        break;
      }
      if (!HandlerAutoZWaitForUnits())
      {
        LogError("ABORT HandlerAutoZ due to Units error");
        autozstatus = FALSE;
        break;
      }
    }
  }
  else
  {
    LogError("ABORT HandlerAutoZ due to Units error at 1st insert");
    autozstatus = FALSE;
  }
  if (autozstatus)
  {
    HandlerSet("AE pass acl .030", Verify);
    HandlerQuery("CZ result acl?", aclresult);
    sprintf(aclreturn, "PASS HandlerAutoZ Test, Extend position is %s\n", aclresult);
  }
  else
  {
    sprintf(aclreturn, "FAIL HandlerAutoZ Test\n");
  }
  HandlerSet("AE mode acl 0");  
  StoreGpibResponse(aclreturn, fid);
}

boolean TIHandler::HandlerAutoZTest(ProgramControl *program)
{
  char      sendstr[200*ev_MaxSite];
  char      zhtstr[80] = {'\0'};
  int       totaltestpins = 0;
  int       totalpasspins = 0;
  totalpasspins = AutoZTest(zhtstr, program, sendstr);     // Perform AutoZ test, build response string. Return -1 if fail.
  if (totalpasspins < 0) 
  {
    LogError("HandlerAutoZTest FAILED");
    return FALSE;
  }
  for (int ii = 1; ii <= num_loaded_sites; ii++)
  {
    totaltestpins+= TotalPins[ii];
  }
  if (totalpasspins != totaltestpins)
  {
    LogMsg("HandlerAutoZTest failed pins: Pins Tested = %d : Pins Passed = %d Pins Failed = %d", 
              totaltestpins, totalpasspins, totaltestpins-totalpasspins);
    return FALSE;
  }
  LogMsg("HandlerAutoZTest PASSSED ALL PINS");
  return TRUE;
}






/*****************************************************************************
* *** CompileDate ***
*
*  DESCRIPTION:
*****************************************************************************/

const char* TIHandler::CompileDate ()
{
    return __DATE__ " " __TIME__;
} // TIHandler::CompileDate



/*****************************************************************************
* *** TWAC Interface functions. 
*
*  DESCRIPTION: These functions are called to build the correct response 
*               strings to TWAC requests and send them. The will also send
*               some messages to TestWare (maybe). 
*****************************************************************************/

/*****************************************************************************
* *** TWACProcessRequest
*
*  DESCRIPTION: Will receive the string that came from TWAC, and will determine
*               the appropriate response. The appropriate responses are
*                    From TWAC             Response
*                    =========             ========
*                     SETUP                INFO
*                     TS (Test Start)      ACK (or NAK), then later TE
*                     EOW                  ACK (or NAK)
*                     BOW                  No response (but need to handle start of wafer)
*                     ZSETUP               ZINFO
*                     ZTEST                ZRESULT
*                     ZPINS                ZLIST
*                     ZDONE                ACK
*                     Others (bad msgs)    QAC (try to figure out what is wrong)
*
*               Returns TRUE if StartTest required, FALSE otherwise
*****************************************************************************/


int TIHandler::TWACProcessRequest(char *reqstr, ProgramControl *program )
{
  boolean validmessage = FALSE;
  char *twacreq = strtok(reqstr, "(");
  char *datastr = strtok(NULL, ")");
  if (twacreq != NULL) {
  for (int i = 0; i < (sizeof(TWACValidRequests) / sizeof(char*)); i++) {
    if (strcmp(twacreq, TWACValidRequests[i]) == 0) {
      (this->*TWACRespFunctions[i])(datastr, program );
      validmessage = TRUE;
      break;
    }
   }
  }
  if (!validmessage) { LogMsg("Bad TWAC Message : %s : %s", EV_NS(twacreq), EV_NS(datastr)); }
  if (twacreq != NULL) 
  {
    if (strcmp(twacreq, "TS") == 0)  {
      return 1;
    }
    if (strcmp(twacreq, "ZDONE") == 0) {
      return 1;
    }
    if (*twacreq == 'Z') {
      return -1;
    }
  }
  return 0;
}

boolean TIHandler::TWACSendInfo (const char * /*datastr*/, ProgramControl * /*program*/ )
{
  zstr sendstr = "INFO(PROBER=1 NUM_SITES=";
  sendstr << num_loaded_sites << " SEND_DATA=MAX_XY SEND_DATA=SOFFSET SEND_DATA=REF_VECTOR SEND_DATA=NORMALIZED_XY)";  
  HandlerSet(sendstr);
  return TRUE;
}

boolean TIHandler::TWACTestStart (const char *datastr, ProgramControl *program )
{
  char datastrcpy[256]={'\0'};
  strncpy(datastrcpy,datastr,sizeof(datastrcpy)-1);      //need a copy, the original gets destroyed.
  char *nexttok = strtok(datastrcpy, " ");
  char activedie[80];

  if (strstr(nexttok, "PROBER=1")) {
    nexttok = strtok(NULL, "=");
    if (strstr(nexttok, "X")) {
      strncpy(Xcoordinate, strtok(NULL, " "),sizeof(Xcoordinate)-1);
    }
    else {
      LogMsg("NACK : Bad X coordinate");
      TWACProber->SendNACK();
      return FALSE;
    }

    nexttok = strtok(NULL, "=");
    if (strstr(nexttok, "Y")) {
      strncpy(Ycoordinate, strtok(NULL, " "),sizeof(Ycoordinate)-1);
    }
    else {
      LogMsg("NACK : Bad Y coordinate");
      TWACProber->SendNACK();
      return FALSE;
    }

    nexttok = strtok(NULL, "=");
    if (strstr(nexttok, "ACT"))
      strncpy(activedie, strtok(NULL, " ;"),sizeof(activedie)-1);
    else {
      LogMsg("NACK : Bad ActiveDie");
      TWACProber->SendNACK();
      return FALSE;
    }

    if (strstr(datastr, "TW_X")) {
       nexttok = strtok(NULL, "=");
       if (strstr(nexttok, "TW_X")) {
         strncpy(TWXcoordinate, strtok(NULL, " "),sizeof(TWXcoordinate)-1);	 
       }
       else {
         LogMsg("NACK : Bad TW_X coordinate");
         TWACProber->SendNACK();
         return FALSE;
       }

       nexttok = strtok(NULL, "=");
       if (strstr(nexttok, "TW_Y")) {
         strncpy(TWYcoordinate, strtok(NULL, ";"),sizeof(TWYcoordinate)-1);
       }
       else {
         LogMsg("NACK : Bad TW_Y coordinate");
         TWACProber->SendNACK();
         return FALSE;
       }
    }
  }
  else {
     LogMsg("NACK : Bad PROBER=");
     TWACProber->SendNACK();
     return FALSE;
  }
   TWACProber->SendACK();              // OK, the string we got looks OK, time to figure out die to test

  
  // Determine which sites are full (have parts loaded)
  // parse a comma separated list of sites
  int site;
  for (site = 0; site <= max_handler_site; site++)
    full_sites[site] = 0;


  int probesites = (int) strtol(activedie, (char **)NULL, 16);
  for (site = 1; site <= max_handler_site; site++) {
    full_sites[site] = probesites & (1<<(site-1)) ? 1 : 0;
  }
      // Determine which sites to be selected based on loaded sites and full sites

  for (NumSitesTested = 0, site=1; site <= num_loaded_sites; site++)
  {    // go through the loaded sites
    if (site <= max_handler_site) // Make sure the handler can support this site
        {    selected_sites[site] = (full_sites[site] && loaded_sites[site]) ? 1 : 0;
             if (selected_sites[site]) { NumSitesTested++; }
             xcoords[site] = atoi(Xcoordinate) + (int) xoffset_from_site1[site];
             ycoords[site] = atoi(Ycoordinate) + (int) yoffset_from_site1[site];
    }
    else
    {    selected_sites[site] = 0;
    }
  }
  if (program->setWaferCoords(max_handler_site+1, selected_sites, xcoords, ycoords) != EVXA::OK) {
    LogMsg("FAILed to set X/Y coordinate array");
  }
  SetProgramXYVariables(program, selected_sites, xcoords, ycoords);

  CheckValidSites(program, selected_sites, "");
  EVXAStatus   evxstat = program->setSelectedSites(max_handler_site+1, selected_sites);
  if (EVXA_ChkError(program, evxstat, "setSelectedSites")) { return FALSE; }

  return TRUE;
}

boolean TIHandler::TWACStartOfWafer (const char *datastr, ProgramControl *program )
{
  char tmpstr[50];
  int done=0;
  char *identifier, *param;
  char datastrcpy[256]={'\0'};
  strncpy(datastrcpy,datastr,sizeof(datastrcpy)-1);      //need a copy for strtok
  identifier = strtok(datastrcpy," ");  //skip PROBER=1

  while(!done)
  {
     if ((identifier = strtok(NULL,"=")) != NULL) {                 // If there is a tag
       if ((param = strtok(NULL," )")) != NULL) {                   // If there is a value
         if (!strcmp(identifier,"PROG"))                            // Process tag/value pair
            strncpy(TWProg,param,sizeof(TWProg)-1 );
         if (!strcmp(identifier,"ROT")) {
            char tempstr[10];
            strncpy(tempstr, param,sizeof(tempstr)-1);
            WaferRotation=atoi(tempstr);
         }
         if (!strcmp(identifier,"WAFID"))
            strncpy(WaferID,param,sizeof(WaferID)-1);
         if (!strcmp(identifier,"MAXX"))
            strncpy(TWMaxX,param,sizeof(TWMaxX)-1);
         if (!strcmp(identifier,"MAXY"))
            strncpy(TWMaxY,param,sizeof(TWMaxY)-1);
         if (!strcmp(identifier,"XREF_VECTOR_MEAS"))
            strncpy(TWXRef,param,sizeof(TWXRef)-1);
         if (!strcmp(identifier,"YREF_VECTOR_MEAS"))
            strncpy(TWYRef,param,sizeof(TWYRef)-1);
         if (!strcmp(identifier,"WAF_DIAM_MEAS"))
            strncpy(TWWafDiam,param,sizeof(TWWafDiam)-1);
         if (!strcmp(identifier,"SOFFSET"))
         {
            strncpy(DieOffset,param,sizeof(DieOffset)-1);
         }
       }
       else
         done=1;
     }
     else
       done=1;
  }

  done = 0;
  int site = 0;
  param = strtok(DieOffset, ",");
  while (!done) 
  {
    site++;
    if (param != NULL)
    {
      xoffset_from_site1[site] = atof(param);
      if ((param = strtok(NULL, "| ")) != NULL)
      {
        yoffset_from_site1[site] = atof(param);
        CalculateTWOffsets(site);
        param = strtok(NULL, ",");         // Get next X offset
      }
      else
      {
        done=1;
      }
    }
    else
    {
      done = 1;
    }
  }

  ConvertWaferID(WaferID, ESDAWaferID);
  program->setStartOfWafer(WaferID);
  EVXA_ChkError(program, "FAILed to set enVision setStartOfWafer");
  strcpy(tmpstr, "'");
  strcat(tmpstr, ESDAWaferID);
  strcat(tmpstr, "'");
  if (program->setExpression("TIWaferID.Typ.TIGlobalTypes", tmpstr) != EVXA::OK)
    LogMsg("FAILed to set TIWaferID");
  if (strlen(WaferID) < 3)
    {
      LogMsg("NACK : Bad WAFID");
      TWACProber->SendNACK();
      return FALSE;
    }
  TestWareNewSegment(program);
  TWACProber->SendACK();
  if (HandlerTimeoutEvent)
  {
    TesterProfile(HANDLER_RESTART, "Change timeout code", 0, 0);
  }
  else
  {
    TesterProfile(TESTING_END, "Stop for NeedleSoak", 0, 0);
  }
  TesterProfile(HANDLER_TIMEOUT, "NeedleSoak", 0, 0);
  TesterProfile(HANDLER_SOAK_EVENT, "NeedleSoak", 0, 0);
  ms_sleep(GetWaferSoakTime(program) * 1000);
  TesterProfile(HANDLER_RESTART, "Restart after NeedleSoak", 0, 0);
  if (HandlerTimeoutEvent)
  {
    TesterProfile(HANDLER_TIMEOUT, "NeedleSoak interrupted Timeout", 0, 0);
  }
  else
  {
    TesterProfile(TESTING_BEGIN, "Restart after NeedleSoak", 0, 0);
  }
  return TRUE;
}

boolean TIHandler::TWACEndOfWafer (const char * /*datastr*/, ProgramControl *program )
{
  TWACProber->SendACK();
  TestWareEndSegment(program, "", "");
  program->setEndOfWafer();
  EVXA_ChkError(program, "FAILed to set enVision setEndOfWafer");
  return TRUE;
}

boolean TIHandler::TWACZSetup (const char * /*datastr*/, ProgramControl *program )
{
  char tempstr[TYPSTRLEN];

  if (HandlerTimeoutEvent)
    {    // we have recovered from a handler timeout
        ClearStopReasons();
        HandlerTimeoutEvent = FALSE;
        TesterProfile(HANDLER_RESTART, "Handler Restart TWACZSetup", 0, 0);
    }
  TesterProfile(HANDLER_TEST_BEGIN, "AutoZ Begin", 0, 0);
  program->executeFlow(EVOF_ON_POWERDOWN, EVXA::WAIT);
  ms_sleep(100);
  char sendstr[200] = "ZINFO(PROBER=1 NUM_SITES=";
  const char* sitestr= IntToAscii->itoa(num_loaded_sites);
  strncat(sendstr, sitestr,sizeof(sendstr)-1);
  strcpy(tempstr, " CARD_TYPE=");
  strncat(sendstr, tempstr,sizeof(sendstr)-1);
  gotfirsttouch = 0;
  strncpy(tempstr, GetTestProgramExpression(program, "TICardType.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(tempstr)-1);
  strncat(sendstr, tempstr,sizeof(sendstr)-1);

  strncpy(overtravel, GetTestProgramExpression(program, "TIOvertravel.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(overtravel)-1);
// initialize the z height pin array
  for (int j=0; j<=ev_MaxSite; j++)
    for(int i=0;i<=1027;i++)
      strcpy(ZHtArray[i][j],"999");
  resetfirsttouchdone=FALSE; 
  if (atoi(overtravel) > 0) 
  {
    strcat(sendstr, " OVERTRAVEL=");
    strcat(sendstr, overtravel);
  }
  strncpy(tempstr, GetTestProgramExpression(program, "TIProbeCard.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(tempstr)-1);
  if (strlen(tempstr) > 0) {
    strcat(sendstr, " CARD_ID=");
    strcat(sendstr, tempstr);
  }

  strcat(sendstr, ")");
  HandlerSet(sendstr);
  strcpy(AbsFirstTouch,"0");
  strcpy(AbsAllTouch,"0");
  strcpy(AbsFinalTouch,"0");
  if (program->setExpression("TIZSetupPassNumPins", "0") != EVXA::OK)
    EVXA_ChkError(program, "FAILED to set TIZSetupPassNumPins");
  if (program->setExpression("TIZSetupFailNumPins", "0") != EVXA::OK)
    EVXA_ChkError(program, "FAILED to set TIZSetupFailNumPins");
  return TRUE;

}

boolean TIHandler::TWACZTest (const char *datastr, ProgramControl *program )
{
  int       totalpasspins;
  char*     zheightstr;
  char      zhtstr[80]={'\0'};
  char      tmpstr[80],tempstr[80];
  char      locdatastr[80];
  char      *param;
  int       sitestested = num_loaded_sites;
  int       site;
  char      sendstr[200*ev_MaxSite];
  char      *PinName = NULL;
  char      *TCNum = NULL;
  char      *PinNum = NULL;
  char      *PFflag = NULL;

  strncpy(locdatastr,datastr,sizeof(locdatastr)-1);
  zheightstr=strrchr(locdatastr, '=')+1;
  strncpy(zhtstr,zheightstr,sizeof(zhtstr)-1);

  totalpasspins = AutoZTest(zhtstr, program, sendstr);     // Perform AutoZ test, build response string. Return -1 if fail.
  if (totalpasspins >= 0) 
  {
      
//the next few lines will determine if the z height has been backed up after first touch and reset
       int curzht=atoi(zhtstr);
       if ((curzht < firsttouchzht) && (resetfirsttouchdone==FALSE)
          && (gotfirsttouch==2))
       {
           for (int j=0; j<=ev_MaxSite; j++)
              for(int i=0;i<=1027;i++)
                 strcpy(ZHtArray[i][j],"999");
           resetfirsttouchdone=TRUE;
       }
       // get the absolute value of z for first pin touch 
       if (gotfirsttouch == 1)
       {
          sprintf(tmpstr,"EQM(PROBER=1 MSG=\"i24\" TIMO=500 TYPE=TEXT LENGTH=8)");
          HandlerQuery(tmpstr,tempstr);
          if(strlen(tempstr) >= 1)
          {
             param=strrchr(tempstr, 'i')+1;
             strncpy(AbsFirstTouch,param,sizeof(AbsFirstTouch)-1);
             strcpy(AbsFirstTouch+(strlen(AbsFirstTouch)-3),"\0");
          }
          firsttouchzht= atoi(zhtstr); 
          gotfirsttouch=2;
       }
       // get the absolute value of z for all pins touching
       if ((totalpasspins == TotalPinsAllSites) && (TotalPinsAllSites >= 1 ))
       {
          sprintf(tmpstr,"EQM(PROBER=1 MSG=\"i24\" TIMO=500 TYPE=TEXT LENGTH=8)");
          HandlerQuery(tmpstr,tempstr);
          if(strlen(tempstr) >= 1)
          {
             param=strrchr(tempstr, 'i')+1;
             strncpy(AbsAllTouch,param,sizeof(AbsAllTouch)-1);
             strcpy(AbsAllTouch+(strlen(AbsAllTouch)-3),"\0");
          }
        }
       HandlerSet(sendstr);
       VarIterator Iter (program, PinRecordName);
       for (site = 1; site <= num_loaded_sites; site++) 
         for (Iter.PinStart(site); !Iter.PinDone (); Iter.PinNext ())
         {
            if (Iter.PinGetVariables (PinName, PinNum, TCNum, PFflag))
            {
              if (strcmp(PFflag,"PASS") == 0)
              {
                 //set the z height for the pins that passed
                 int zhtint=atoi(TCNum);
                 if(strcmp(ZHtArray[zhtint][site],"999")==0)
                    strncpy(ZHtArray[zhtint][site],zhtstr,sizeof(ZHtArray[zhtint][site])-1);
              }
            }
         }

   }
   return TRUE;
}

boolean TIHandler::TWACZListACK(char* sendstr)
{
  char twacresp[20];
  boolean rtnval;
  if (rtnval = HandlerQuery(sendstr, twacresp)) 
  {
      if (!(rtnval = (int(twacresp[0]) == TWAC_ACK)))
        LogMsg("ZLIST message %S did not receive ACK. Rtn val : %s", sendstr, (int(twacresp[0] == TWAC_NACK) ? "NACK" : twacresp));
  }
  else LogMsg("TWACZListACK Query FAILED");
  return rtnval;
}

boolean TIHandler::TWACZPins (const char * /*datastr*/, ProgramControl *program )
{
  char passstr[4096]={'\0'},failstr[4096]={'\0'},sendstr[4096]={'\0'};

  char *PinName = NULL;
  char *TCNum = NULL;
  char *PinNum = NULL;
  char *PFflag = NULL;

  VarIterator Iter (program, PinRecordName);
  for (int site = 1; site <= num_loaded_sites; site++) 
  {
    sprintf(passstr," ");
    sprintf(failstr," ");
    for (Iter.PinStart(site); !Iter.PinDone (); Iter.PinNext ())
    {
        if (Iter.PinGetVariables (PinName, PinNum, TCNum, PFflag))
        {
//          LogMsg("PinName=%s:TCNum=%s:PinNum=%s:PFflag=%s:site=%d", 
//               PinName,TCNum,PinNum,PFflag,site);
          if ((strlen(PinName) > 0) && (strlen(TCNum) > 0)
               && (strlen(PinNum) > 0))
          {
             if (strcmp(PFflag,"PASS") == 0)
             {
                 strcat(passstr, PinNum);
                 strcat(passstr,",");
                 strcat(passstr, TCNum);
                 strcat(passstr,";");
                 if (strlen(passstr)>=4000) 
                 {
                   sprintf(sendstr,"ZLIST(PROBER=1 SITE=%d PASS=",site);
                   strcat(sendstr,passstr);
                   strcat(sendstr,")");
                   TWACZListACK(sendstr);
                   sprintf(passstr," ");
                 }
             }
             else
             if (strcmp(PFflag,"FAIL") == 0)
             {
                 strcat(failstr, PinNum);
                 strcat(failstr,",");
                 strcat(failstr, TCNum);
                 strcat(failstr,";");
                 if (strlen(failstr)>=4000)
                 {
                   sprintf(sendstr,"ZLIST(PROBER=1 SITE=%d FAIL=",site);
                   strcat(sendstr,failstr);
                   strcat(sendstr,")");
                   TWACZListACK(sendstr);
                   sprintf(failstr," ");
                 }
             }
          }
        }
       }
       sprintf(sendstr,"ZLIST(PROBER=1 SITE=%d ",site);
       if (strlen(passstr) <= 1 )
          strcat(sendstr," PASS=NONE");
       else
       {
          strcat(sendstr,"PASS=");
          strcat(sendstr,passstr);
       }
       strcat(sendstr,")");
       TWACZListACK(sendstr);
       sprintf(sendstr,"ZLIST(PROBER=1 SITE=%d ",site);
       if (strlen(failstr) <= 1 )
          strcat(sendstr,"FAIL=NONE");
       else
       {
          strcat(sendstr,"FAIL=");
          strncat(sendstr,failstr,sizeof(sendstr)-1);
       }
       strcat(sendstr,")");
       TWACZListACK(sendstr);
    }  //end of getting the pass/fail pin information for each site
    sprintf(sendstr,"ZLIST(PROBER=1");
    strcat(sendstr," SITE=END)");
    HandlerSet(sendstr);              // SITE = END message does not get an ACK
return TRUE;
}


boolean TIHandler::TWACZDone (const char *datastr, ProgramControl *program )
{
  int  failcnt;
  char result[10]={'\0'};
  char tempstr[80],tmpstr[80];
  char outstr[80]={'\0'};
  char outstr1[80]={'\0'};
  char *param;
  char locdatastr[80];

  strncpy(locdatastr,datastr,sizeof(locdatastr)-1); 
// get the absolute value of z for final touch, this should include the overdrive
// response is EQM(PROBER=1 MSG="i24" RESP="i62218")
  if(TotalPinsAllSites >= 1)
  {
     sprintf(tmpstr,"EQM(PROBER=1 MSG=\"i24\" TIMO=500 TYPE=TEXT LENGTH=8)");
     HandlerQuery(tmpstr,tempstr);
     if(strlen(tempstr) >= 1)
     {
       param=strrchr(tempstr, 'i')+1;
       strncpy(AbsFinalTouch,param,sizeof(AbsFinalTouch)-1);
       strcpy(AbsFinalTouch+(strlen(AbsFinalTouch)-3),"\0");
     }
   }
  failcnt=0;
  char *PinName = NULL;
  char *TCNum = NULL;
  char *PinNum = NULL;
  char *PFflag = NULL;

  VarIterator Iter (program, PinRecordName);
  for (int site = 1; site <= num_loaded_sites; site++)
  {
    for (Iter.PinStart(site); !Iter.PinDone (); Iter.PinNext ())
    {
        if (Iter.PinGetVariables (PinName, PinNum, TCNum, PFflag))
        {
          if ((strlen(PinName) >=1) && (strlen(TCNum) >=1)
               && (strlen(PinNum) >=1))
          {
             if (strcmp(PFflag,"FAIL") == 0)
             {
                 if (failcnt == 0)
                 {
                     sprintf(outstr,"\nPinNumber:TesterChannel:Site\n");
                     TestHeadConn->writeln(EV_DLOG, outstr);
                 }
                 strcat(outstr1, PinNum);
                 strcat(outstr1, "   :   ");
                 strcat(outstr1, TCNum);
                 strcat(outstr1, "   :   ");
                 strncat(outstr1, IntToAscii->itoa(site),sizeof(outstr1)-2);
                 strcat(outstr1,"\n");
                 if (strlen(outstr1) >=60)
                 {
                    TestHeadConn->writeln(EV_DLOG, outstr1);
                    sprintf(outstr1," ");
                 }
                 failcnt++;
             }
          }
        }
     }
  }         //end of getting the pass/fail pin information
  if (failcnt >= 1)
    TestHeadConn->writeln(EV_DLOG, outstr1);
  char *dummy = strtok(locdatastr, " ");    //skip PROBER=1
  strncpy(result,strtok(NULL," "),sizeof(result)-1);
  strncpy(FirstTouch,strtok(NULL," "),sizeof(FirstTouch)-1);
  strncpy(AllTouch,strtok(NULL," "),sizeof(AllTouch)-1);
  strncpy(FinalSetting,strtok(NULL," "),sizeof(FinalSetting)-1);
  sprintf(outstr, "ZSetup %s %s  %s  %s\n", result, FirstTouch, AllTouch, FinalSetting);
  strncpy(FirstTouch,strchr(FirstTouch,'=')+1,sizeof(FirstTouch)-1);
  strncpy(AllTouch,strchr(AllTouch,'=')+1,sizeof(AllTouch)-1);
  strncpy(FinalSetting,strchr(FinalSetting,'=')+1,sizeof(FinalSetting)-1);
  TestHeadConn->writeln(EV_DLOG, outstr);
   // send the 3d information
  TWACAutoZLog(program);   

  TWACProber->SendACK();              // OK, the string we got looks OK, time to figure out die to test
  TesterProfile(HANDLER_TEST_END, outstr, 0, 0);
  TesterProfile(TESTING_BEGIN, "Restart after AutoZ", 0, 0);
  HandlerTimer.start(HandlerTimeout_ms);                    // Restart handler timeout timer
  BinningTimer.start();                                     // Restart binning timer
  ReprobeTimer.start();                                     // Reset reprobe timer

return TRUE;
}

/****************************************************************************
* *** TestWare Interface functions. 
*
*  DESCRIPTION: These functions are called to build the correct packets to 
*               send to TestWare. 
*****************************************************************************/

void TIHandler::TestWareNewSegment(ProgramControl* program)
{
     char twsegstr[TestWareMaxLength]="";
     MakeTWSegmentData(twsegstr, program);
     PutTWData(program, twsegstr);
     if (PendingTestWarePMessages.size())
       SendPendingTestWarePMessages(program, PendingTestWarePMessages);
     if (strcmp(TISMS370Lot, TWCurrentSMS370Lot) != 0)
     {
       strcpy(TWCurrentSMS370Lot, TISMS370Lot);
       SendTWNewLotData(program);
     }
    TWStepNum = 0;
    TestWareDMessageState = FALSE;
}
void TIHandler::TestWareEndSegment(ProgramControl* program, const char* lcestr, const char* badexitstr, boolean EMsgOnly)
{
     char estring[20];
     char eosdata[TestWareMaxLength]="";
     boolean TWwait = WAIT;

     if (TestWareDMessageState) 
     { 
       strncpy(estring, lcestr,sizeof(estring)-1); 
     }
     else 
     {
       TestWareAddPMessage(program, "P HANDLER=1 EVENT=[ABORT:NO_D_MSG;]");
       SendPendingTestWarePMessages(program, PendingTestWarePMessages);
       strcpy(estring, "ABORT"); 
     }

     if (EMsgOnly) 
     {
       TWwait = NOWAIT;
     }
     else
     {
       if (!XYMode) { SendTWEndOfSegmentPMessage(program); }
     }

     MakeTWEndOfSegmentData(program, eosdata, estring, badexitstr, EMsgOnly);
     PutTWData(program, eosdata, TWwait);
}

void TIHandler::TestWareAddPMessage(ProgramControl *program, const char* pmessage)
{
   if (PendingTestWarePMessages.size() > PENDING_MSGS_WARN_SIZE)
   {
      LogMsg("Pending TW P messages buffer size %d exceeds limit of %d - Attempting TWSend", PendingTestWarePMessages.size(), PENDING_MSGS_WARN_SIZE);
      SendPendingTestWarePMessages(program, PendingTestWarePMessages);
   }
   PendingTestWarePMessages << pmessage << ",";                // Add the new P message
}

void TIHandler::SendPendingTestWarePMessages(ProgramControl *program, zstr pmessages)
{
     char* pendingmsg = strtok(pmessages.ptr(), ",");
     while (pendingmsg != NULL) {
       PutTWData(program, pendingmsg);
       pendingmsg = strtok(NULL, ",");
     }
     PendingTestWarePMessages.reset();
}
void TIHandler::TestWareBinAllUnits(ProgramControl *program, const int *fullsites, const int *reinsertsites, const int *hwbin, const int *swbin, const int *serial)
{
  char twbinstring[MAX_SITES*60]="";
  boolean headerdone;
  if (TestWareCheck(program))
  {
    headerdone = FALSE;
    for (int site_num=1; site_num <= max_handler_site; site_num++)
    {
      if (fullsites[site_num] && !reinsertsites[site_num])             // Send BIN data in a single D message
      {
        int bin = (hwbin[site_num] <= MaxBin) ? hwbin[site_num] : ExceedBin;
        if (!headerdone) 
        { 
          MakeTWEndOfUnitHeader(twbinstring, site_num, serial[site_num]);  // First unit - put in header data
          sprintf(twbinstring, "%s BIN=%d SOFTBIN=%d", twbinstring, bin, swbin[site_num]);
          headerdone = TRUE;
        }
        else
        {
          SerializeTWEndOfUnitHeader(twbinstring, site_num, serial[site_num]); // Other units - add serialization
          sprintf(twbinstring, "%s BIN=%d SOFTBIN=%d", twbinstring, bin, swbin[site_num]);
        }
        if (IsStripHandler) {
            AddStripGTRData(StripID, site_num, serial[site_num], bin);
        }
      }
    }
    if (headerdone)                     // Only send to TestWare if there is data for at least one unit
    {
      PutTWData(program, twbinstring, WAIT, ISBINMSG);
    }
  }
}
boolean TIHandler::TestWareEndUnit(ProgramControl* program, const int site, const int bin, char* softbinname, 
                                const int swbin, const int passunit, const int serial, const int currentinsert, 
                                const double indextime, boolean dlogstart)
{
     char endofunitdata[TestWareMaxLength]="";
     long timetounitready=0;
     MakeTWEndOfUnitData(endofunitdata, program, site, bin, softbinname, swbin, passunit, serial, currentinsert, indextime);
     PutTWData(program, endofunitdata);
     if (IsTWDataLogTimerNeeded()) 
     { 
       timetounitready = BinningTimer.elapsed_ms() - DatalogTimer.elapsed_ms();
       LogMsg("DATALOG TOO LONG: Unit Ready after %5dms. TW Data Site %d, DMsg# %d, MsgLen %d, MSG %20.20s : ", timetounitready, site, 0, strlen(endofunitdata), endofunitdata);
       dlogstart = TRUE; 
     }
     if (SendTWPDLUnitData(program, site, serial, dlogstart)) { dlogstart = TRUE; }
     TestWareDMessageState = TRUE;
     return (dlogstart);
}
void TIHandler::TestWareEndLot(ProgramControl* program)
{
     char eoldata[TestWareMaxLength]="";
     if (PendingTestWarePMessages.size())
       SendPendingTestWarePMessages(program, PendingTestWarePMessages);
     MakeTWEndOfLotData(eoldata, program);
     PutTWData(program, eoldata);
     MakeTWEndOfLotLMessage(eoldata, program);
     PutTWData(program, eoldata);
//     SendTWPDLPMessageData(program);                      { Comment out for now, talk to Holman }
}

void TIHandler::SendTWPDLPMessageData(ProgramControl* program)
{
    const char* header;
    if (XYMode)
    {   header = "P PROBER=1";
    }
    else
    {   header = "P HANDLER=1";
    }

    char *name = 0;
    char *data = 0;
    char *units = 0;
    zstr remaining_data;
    zstr pdldata(TestWareMaxLength);
    zstr user_parm_name;

    VarIterator Iter(program, TWPDLPRecordName);
    for (Iter.Start(1); !Iter.Done(); Iter.Next())
    {
        if (Iter.GetVariables(name, data, units) && name && data && !IsBlankStr(data))
        {
            remaining_data = data;
            user_parm_name.reset();
            // handle "...=[<user_parm_name>:<list data>;...]" where <user_parm_name>: must appear in all multipart messages
            size_t pos = remaining_data.find_first_of(":");
            if (pos < remaining_data.size())
            {   user_parm_name.append(remaining_data, ++pos); // save <user_parm_name>:
                remaining_data.skip(pos); // skip over <user_parm_name>:
            }

            for (int multi_part_count = 0; ; ++multi_part_count)
            {
                pdldata.erase() << header << " " << name;
                pdldata << "=[";
                if (user_parm_name.str())
                {   pdldata << user_parm_name;
                }
                if (remaining_data.size() > TestWareCheckLength)
                {   // find the last ';' before the length is exeeded and send only up to that point
                    // saving the rest for the next multi-part iteration
                    pos = remaining_data.find_last_of(";", TestWareCheckLength);
                    if (pos < TestWareCheckLength)
                    {   pdldata.append(remaining_data, ++pos);
                        remaining_data.skip(pos);
                    }
                    else
                    {   LogTestWareError("TestWare overlong PMsg could not be split", "", 1);
                        DBG_MSG2("No semicolon to split pmsg: ", pdldata);
                        break;
                    }
                }
                else
                {   pdldata << remaining_data;
                    remaining_data.erase();
                }
                pdldata << ']';
                PutTWData(program, pdldata);
                DBG_VAL(pdldata);
                if (remaining_data.empty()) { break; }
            }
        }
    }
}

void TIHandler::SendTWEndOfSegmentPMessage(ProgramControl *program)
{
     char headerstr[20];
     char datastr[TestWareMaxLength];
     if (XYMode)
       strcpy(headerstr, "P PROBER=1");
     else
       strcpy(headerstr, "P HANDLER=1");
     program->clearStatus();
     int numbins = program->GetMaxBinObjects();
     EVXA_ChkError(program, "GetMaxBinObjects");
     struct ProgramControlBinInfoStruct *binPtr = NULL;
     program->clearStatus();
     if (!EVXA_ChkError(program, program->GetBinInfo(binPtr), "GetBinInfo"))
     {
       int maxhbin;
       int maxsbin;
       int ii;
       int jj;
       int totalcount;
       int goodunits=0;
       int badunits=0;
       char addstr[512];
       char varnamestr[20];
       GetMaxBinNumbers(binPtr, numbins, maxhbin, maxsbin);

       strcpy(datastr, headerstr);
       strcpy(varnamestr, " CLSSUM=[");
       strcat(datastr, varnamestr);
       for (jj=0; jj<numbins; jj++)
       {
         if (strcmp(binPtr->d_bin_type[jj], "PASS")==0)
           goodunits+= binPtr->d_bin_count[jj];
         else
           badunits+= binPtr->d_bin_count[jj];
       }
       strcat(datastr, "0:");
       strncat(datastr, IntToAscii->itoa(badunits),sizeof(datastr)-1);
       strcat(datastr, ";1:");
       strncat(datastr, IntToAscii->itoa(goodunits),sizeof(datastr)-1);
       strcat(datastr, ";]");
       PutTWData(program, datastr);

       strcpy(addstr, "");
       strcpy(datastr, headerstr);
       strcpy(varnamestr, " BINSUM=[");
       strcat(datastr, varnamestr);
       for (ii=1; ii<= maxhbin; ii++)
       {
         totalcount = 0;
         for (jj=0; jj<numbins; jj++)
           if (binPtr->d_hwbin[jj] == ii)
             totalcount+= binPtr->d_bin_count[jj];

         for (jj=0; jj<numbins; jj++)                // Send only used bins
           if (binPtr->d_hwbin[jj] == ii)
           {
             strncpy(addstr, IntToAscii->itoa(ii),sizeof(addstr)-1);
             strcat(addstr, ":");
             strncat(addstr, IntToAscii->itoa(totalcount),sizeof(addstr)-1);
             strcat(addstr, ";");
             if ((strlen(datastr) + strlen(addstr)) >= TestWareCheckLength)
             {
                strcat(datastr, "]");
                PutTWData(program, datastr);
                strcpy(datastr, headerstr);
                strcat(datastr, varnamestr);
             }
             strcat(datastr, addstr);
             break;
          }
       }
       strcpy(addstr, "]");
       strcat(datastr, addstr);
       PutTWData(program, datastr);

       strcpy(addstr, "");
       strcpy(datastr, headerstr);
       strcpy(varnamestr, " CATSUM=[");
       strcat(datastr, varnamestr);
       for (ii=1; ii<= maxsbin; ii++)
       {
         totalcount = 0;
         for (jj=0; jj<numbins; jj++)
           if (binPtr->d_swbin[jj] == ii)
             totalcount+= binPtr->d_bin_count[jj];

         for (jj=0; jj<numbins; jj++)                // Send only used bins
           if (binPtr->d_swbin[jj] == ii)
           {
             strncpy(addstr, IntToAscii->itoa(ii),sizeof(addstr)-2);
             strcat(addstr, ":");
             strncat(addstr, IntToAscii->itoa(totalcount),sizeof(addstr)-2);
             strcat(addstr, ";");
             if ((strlen(datastr) + strlen(addstr)) >= TestWareCheckLength)
             {
                strcat(datastr, "]");
                PutTWData(program, datastr);
                strcpy(datastr, headerstr);
                strcat(datastr, varnamestr);
             }
             strcat(datastr, addstr);
             break;
          }
       }
       strcpy(addstr, "]");
       strcat(datastr, addstr);
       PutTWData(program, datastr);
     }
     else
       LogMsg("Failed GetBinInfo in SendTWEndOfSegmentPMsg");

}

void TIHandler::SendTWNewLotData(ProgramControl *program)
{
     char headerstr[20];
     char varnamestr[20];
     char datastr[TestWareMaxLength];
     char addstr[512] = "";
     if (XYMode)
       strcpy(headerstr, "P PROBER=1");
     else
       strcpy(headerstr, "P HANDLER=1");
     program->clearStatus();
     int numbins = program->GetMaxBinObjects();
     EVXA_ChkError(program, "GetMaxBinObjects");
     struct ProgramControlBinInfoStruct *binPtr = NULL;
     program->clearStatus();
     if (!EVXA_ChkError(program, program->GetBinInfo(binPtr), "GetBinInfo"))
     {
       int maxhbin;
       int maxsbin;
       int ii;
       int jj;
       GetMaxBinNumbers(binPtr, numbins, maxhbin, maxsbin);

       strcpy(datastr, headerstr);
       strcat(datastr, " CLSLST=[FailBin:0;GoodBin:1]");
       PutTWData(program, datastr);

       strcpy(addstr, "");
       strcpy(datastr, headerstr);
       strcpy(varnamestr, " BINLST=[");
       strcat(datastr, varnamestr);
       for (ii=1; ii<= maxhbin; ii++)
         for (jj=0; jj<numbins; jj++)
         {
           if (binPtr->d_hwbin[jj] == ii)
           {
             strncpy(addstr, IntToAscii->itoa(ii),sizeof(addstr)-2);
             strcat(addstr, ":");
             strncat(addstr, IntToAscii->itoa(ii),sizeof(addstr)-2);
             strcat(addstr, ";");
             if ((strlen(datastr) + strlen(addstr)) >= TestWareCheckLength)
             {
                strcat(datastr, "]");
                PutTWData(program, datastr);
                strcpy(datastr, headerstr);
                strcat(datastr, varnamestr);
             }
             strcat(datastr, addstr);
             break;
           }
         }
       strcpy(addstr, "]");
       strcat(datastr, addstr);
       PutTWData(program, datastr);

       strcpy(addstr, "");
       strcpy(datastr, headerstr);
       strcpy(varnamestr, " BIN_PF_LST=[");
       strcat(datastr, varnamestr);
       for (ii=1; ii<= maxhbin; ii++)
         for (jj=0; jj<numbins; jj++)
           if (binPtr->d_hwbin[jj] == ii)
           {
             strncpy(addstr, IntToAscii->itoa(ii),sizeof(addstr)-4);
             strcat(addstr, ":");
             if (strcmp(binPtr->d_bin_type[jj], "PASS")==0)
               strcat(addstr, "P");
             else
               strcat(addstr, "F");
             strcat(addstr, ";");
             if ((strlen(datastr) + strlen(addstr)) >= TestWareCheckLength)
             {
                strcat(datastr, "]");
                PutTWData(program, datastr);
                strcpy(datastr, headerstr);
                strcat(datastr, varnamestr);
             }
             strcat(datastr, addstr);
             break;
           }
       strcpy(addstr, "]");
       strcat(datastr, addstr);
       PutTWData(program, datastr);
         
       strcpy(addstr, "");
       strcpy(datastr, headerstr);
       strcpy(varnamestr, " CAT_PF_LST=[");
       strcat(datastr, varnamestr);
       for (ii=0; ii< numbins; ii++)
         {
           strncpy(addstr, IntToAscii->itoa(binPtr->d_swbin[ii]),sizeof(addstr)-4);
           strcat(addstr, ":");
           if (strcmp(binPtr->d_bin_type[ii], "PASS")==0)
             strcat(addstr, "P");
           else
             strcat(addstr, "F");
           strcat(addstr, ";");
           if ((strlen(datastr) + strlen(addstr)) >= TestWareCheckLength)
           {
              strcat(datastr, "]");
              PutTWData(program, datastr);
              strcpy(datastr, headerstr);
              strcat(datastr, varnamestr);
           }
           strcat(datastr, addstr);
         }
       strcpy(addstr, "]");
       strcat(datastr, addstr);
       PutTWData(program, datastr);
         
       strcpy(addstr, "");
       strcpy(datastr, headerstr);
       strcpy(varnamestr, " CATLST=[");
       strcat(datastr, varnamestr);
       for (ii=1; ii<= maxsbin; ii++)
         for (jj=0; jj<numbins; jj++)
           if (binPtr->d_swbin[jj] == ii)
           {
             strncpy(addstr, binPtr->d_bin_name[jj],sizeof(addstr)-2);
             strcat(addstr, ":");
             strncat(addstr, IntToAscii->itoa(binPtr->d_swbin[jj]),sizeof(addstr)-2);
             strcat(addstr, ";");
             if ((strlen(datastr) + strlen(addstr)) >= TestWareCheckLength)
             {
                strcat(datastr, "]");
                PutTWData(program, datastr);
                strcpy(datastr, headerstr);
                strcat(datastr, varnamestr);
             }
             strcat(datastr, addstr);
           }
       strcpy(addstr, "]");
       strcat(datastr, addstr);
       PutTWData(program, datastr);
     }
     else
       LogMsg("Failed GetBinInfo in SendTWNewLotData");

     *addstr='\0';
     strcpy(varnamestr, " PATLST=[");
     sprintf(datastr,"%s %s",headerstr, varnamestr);
     int numpats = program->GetNumLoadedPatterns();
     const char ** pat_list = program->GetLoadedPatterns();
     for (int ii=0; ii< numpats; ii++)
     {
       if ((!pat_list[ii]) || (*pat_list[ii] == '\0')) { continue; }
       DBG_VAL(pat_list[ii]);
       sprintf(addstr,"%s:%d;",pat_list[ii],ii);
       if ((strlen(datastr) + strlen(addstr)) >= TestWareCheckLength)
       {
          strcat(datastr, "]");
          PutTWData(program, datastr);
          sprintf(datastr,"%s %s",headerstr, varnamestr);
       }
       strcat(datastr, addstr);
     }
     strcat(datastr, "]");
     PutTWData(program, datastr);
}


char* TIHandler::GetTestProgramExpression(ProgramControl* program, const char* symname, EVX_EXPR_DISPLAY_MODE vtype)
{
  static char rtnstr[2048] = "\0";
  char errorstr[DFLT_BUF_SIZE] = "";
  char* tmpstr;
  char* endstr;
  strncpy(rtnstr, EV_NS(program->getExpression(symname, vtype)),sizeof(rtnstr)-1);
  if (EVXA_ChkError(program, symname)) {
    ms_sleep(10);
    strncpy(rtnstr, EV_NS(program->getExpression(symname, vtype)),sizeof(rtnstr)-1);
    sprintf(errorstr, "FAILed SECOND TRY: %s", symname);
    if (EVXA_ChkError(program, errorstr)) 
      strcpy(rtnstr, "\0");
  }
  if (vtype == EVX_SHOW_EXPRESSION) {
    if (strstr(rtnstr, "value") != NULL) {
      if ((tmpstr = strchr(rtnstr, ':')) != NULL) {
        tmpstr++;
        if ((endstr = strrchr(tmpstr, ')')) != NULL) {
          strncpy(rtnstr,  tmpstr,sizeof(rtnstr)-1);
          rtnstr[endstr-tmpstr] = '\0';
        }
        else
          strncpy(rtnstr,  tmpstr,sizeof(rtnstr)-1);
      }

    }
  }
  for (int ii=0; ii < strlen(rtnstr); ii++)
  {
    if (rtnstr[ii] == ' ') { rtnstr[ii] = '_'; }
  }
  return rtnstr;
}


void TIHandler::GetTesterSublot(ProgramControl* program, char *tsublot)
{
  strcpy(tsublot, EV_NS(program->getLotInformation(EVX_LotSublotID)));
  if (EVXA_ChkError(program, "getLotInformation")) {
    ms_sleep(10);
    strcpy(tsublot, EV_NS(program->getLotInformation(EVX_LotSublotID)));
    if (EVXA_ChkError(program, "FAILED 2nd try for SublotID"))
      strcpy(tsublot, "0000000");
  }

}

char* TIHandler::FindNumberInResponse(char *respstr)
{
  char* newstart;
  char* response;
  size_t newlen=0;
  response = strstr(respstr, "RESP=");
  if (response != NULL) {
    newstart = response + strcspn(response, "0123456789");
    newlen = strspn(newstart, "0123456789.");
    newstart[newlen]= '\0';
  }
  else {
    LogError("Bad message format : %s", respstr);
    newstart = respstr;
    newstart[0] = '\0';
  }
  return newstart;
}

boolean TIHandler::IsTWDataLogTimerNeeded()
{
  if ((HandlerCommClass != HandTestHandler) && CheckForHandlerMessage())
  {
    TesterProfile(DATA_LOG_BEGIN, "Datalog > Index", 0, 0);
    return TRUE;
  }
  else 
  { 
    return FALSE; 
  }

}

void TIHandler::MakeTWSegmentData(char *datastr, ProgramControl *program)
{
  char tmpstr[TYPSTRLEN];
  char respstr[HANDLERSTRSIZE];
  char * numstr;
  int  TempOffsetValue;

  TempOffsetValue = atoi(GetTestProgramExpression(program, "TIHandlerTempOffset.Typ.TIGlobalTypes",EVX_SHOW_VALUE));
  sprintf(LoadBoardID, "\"%s\"", GetTestProgramExpression(program, "TILoadBoardID.Meas", EVX_SHOW_VALUE));  // Save current LoadBoardID for Code19 log
  strncpy(TITestArea,  GetTestProgramExpression(program, "TITestAreaString.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(TITestArea)-1);  // Save current TestArea for Code19 log
  strcpy(datastr, "S");
  if (XYMode)
  {
    strcat(datastr, " PROBER=1");
  }
  else
    strcat(datastr, " HANDLER=1");

  strcat(datastr, " PROG=");
  if      (strlen(TWProg) > 0)        { strcat(datastr, TWProg); }
  else if (strlen(DeviceProgram) > 0) { strncat(datastr, DeviceProgram, MAXPROGNAME); }
  else                                { strcat(datastr, "unknown"); }

  strcat(datastr, " TEST_PROGRAM=");
  strcat(datastr, DeviceProgram);

  strcat(datastr, " LOT=");
  char lotid[20];
  GetTesterSublot(program, lotid);
  strcat(datastr, lotid);

  if (XYMode)
  {
    strcat(datastr, " SLID=");
    strcat(datastr, WaferID);
    strcat(datastr, " ESDA_ID=");
    strcat(datastr, ESDAWaferID);
    strcat(datastr, " ROT=");
    strcat(datastr, IntToAscii->itoa(WaferRotation));
    AddTWProgramExpression(program, " PROBERDEVICENAME=", "TIProberDeviceFile.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  }
  else
  {
    if (IsStripHandler) {
      strcat(datastr, " LDF_MAX_ROWS=");
      strcat(datastr, TWMaxX);
      strcat(datastr, " LDF_MAX_COLS=");
      strcat(datastr, TWMaxY);
      strcat(datastr, " ROT=");
      strcat(datastr, IntToAscii->itoa(WaferRotation));
      strcat(datastr, " LDF_ORIGIN=");
      strcat(datastr, IntToAscii->itoa(orloc));
      InitStripGTRDataFile();
    }
    strcat(datastr, " SEG=01");
    AddTWProgramExpression(program, " SCREEN_TYPE=", "TIScreenType.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_EXPRESSION);
    AddTWProgramExpression(program, " PINPKG=", "TIPINPKG.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  }

  if (HandlerCommClass == TWACHandler) {
    sprintf(tmpstr,"EQM(PROBER=1 MSG=\"ur0004\" TIMO=500 TYPE=TEXT LENGTH=40)");
    HandlerQuery(tmpstr,respstr);
    numstr = FindNumberInResponse(respstr);
    if (strlen(numstr) > 0) {
      strcat(datastr, " X_STEPSIZE=");
      strcat(datastr, numstr);
    }
    sprintf(tmpstr,"EQM(PROBER=1 MSG=\"ur0005\" TIMO=500 TYPE=TEXT LENGTH=40)");
    HandlerQuery(tmpstr,respstr);
    numstr = FindNumberInResponse(respstr);
    if (strlen(numstr) > 0) {
      strcat(datastr, " Y_STEPSIZE=");
      strcat(datastr, numstr);
    }


    if(strlen(TWXRef)>=1){
      strcat(datastr, " XREF_VECTOR_MEAS=");
      strcat(datastr, TWXRef);
    }
    if(strlen(TWYRef)>=1){
      strcat(datastr, " YREF_VECTOR_MEAS=");
      strcat(datastr, TWYRef);
    }
    if(strlen(TWWafDiam)>=1){
      strcat(datastr, " WAF_DIAM_MEAS=");
      strcat(datastr, TWWafDiam);
    }
  }

  strncpy(tmpstr, IntToAscii->itoa(GetMaxSiteCount()),sizeof(tmpstr)-1);
  strcat(datastr, " MAXSITE=");
  strcat(datastr, tmpstr);
  strncpy(tmpstr, IntToAscii->itoa(num_loaded_sites), sizeof(tmpstr)-1);
  strcat(datastr, " NUMSITES=");
  strcat(datastr, tmpstr);

  AddTWProgramExpression(program,   " FABLOT=",        "TIFELot.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " TESTTYPE=",      "TITestType.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_EXPRESSION);
  AddTWProgramExpression(program,   " PROGRAM_MODE=",  "TILot.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_EXPRESSION);
  AddTWProgramExpression(program,   " SRCFAB=",        "TIFabSite.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_EXPRESSION);
  if (!XYMode)
  {
    AddTWProgramExpression(program, " LBID=",          "TILoadBoardID.Meas", datastr, FALSE, EVX_SHOW_VALUE);
  }
  AddTWProgramExpression(program,   " LOADBD_EID=",    "TILoadBoardID.Meas", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " FAMILYBD_EID=",  "TIFamilyBoardID.Meas", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " AUTOGEN_REV=",   "TIAutogenRev.Meas", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " LOGP=",          "TIWorkCenter.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " OPN=",           "TIOperation.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  strcat(datastr, " HSTNM=");
  strcat(datastr, HostName);
  strcat(datastr, " TSTHD=");
  strcat(datastr, IntToAscii->itoa(Head));
  strcat(datastr, " HANDLER_TYPE=");
  strcat(datastr, HandlerTypeStr);
  AddTWProgramExpression(program,   " HDLRID=", "TIHandlerID.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " HANDLERSW_REV=", "TIHandlerSWRev.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " TSTSW=", "TITesterSWRev.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  strcat(datastr, " USPSW=");
  strcat(datastr, STR_REV_NUM);
  AddTWProgramExpression(program,   " SQTY=",     "TICurrPassUTT.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " DEVICEALIAS=", "TIDeviceType.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_EXPRESSION);
  AddTWProgramExpression(program,   " SMSDEV=", "TISMSDeviceName.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  strncpy(tmpstr,  EV_NS(program->getLotInformation(EVX_LotOperator)),sizeof(tmpstr)-1);
  if (!EVXA_ChkError(program, "getLotOperator") && (strlen(tmpstr) > 0)) {
    strcat(datastr, " OPER=");
    strcat(datastr, tmpstr);
  }
  AddTWProgramExpression(program,   " TTYPE=", "TITestAreaString.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " TESTER_TYPE=", "TITesterType.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " PGMPATH=", "TIProgramName.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " TEMP_TYPE=", "TITestTemp.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_EXPRESSION);
  AddTWProgramExpression(program,   " TEMP=", "TITestTempValue.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " TESTSITE=", "TITestSite.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_EXPRESSION);
if (TempOffsetValue != 0) 
  {
   AddTWProgramExpression(program,   " HNDLRTEMPOFFSET=", "TIHandlerTempOffset.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  }
  AddTWProgramExpression(program,   " ROMCODE=", "TIROMCode.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " DIENAME=", "TIDieName.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " DESIGNREV=", "TIDesignRev.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " ZINTERFACEBD=", "TIZInterfaceBD.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " FAMILYBD=", "TIFamilyBD.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " TWLOTDEF=", "TWLOTDEF.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " LC_MODE=", "TWLCMODE.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);

  AddTWProgramExpression(program,   " MATERIAL_TYPE=", "TWMATERIALTYPE.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " SHIPLOT=", "TW_SHIPLOT.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " NUMCARDSITES=", "TWNUMCARDSITES.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " SAPBATCHNO=", "TWSAPBATCHNO.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " S_LOTCONTROL_EVENT=", "TWLOTCONTROLEVENTTyp.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);

  AddTWProgramExpression(program,   " SMSALIAS=", "TISMSAlias.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " SMS_FACILITY=", "FACILITY.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " SWRFLAG=", "TISWRFlag.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);

  AddTWProgramExpression(program,   " HANDLERSOAKTIME=", "TIHandlerSoakTime.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);


  AddTWProgramExpression(program,   " ENTITY_GROUP=", "ENTITY_GROUP.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " QUERIED_OPER=", "OPER_QUERIED.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " RESCREEN_BINS=", "RESCREEN_BINS.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " SPC_ENABLE=", "TISPCEnable.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " BURNIN_TYPE=", "TWBURNINTYPE.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
  AddTWProgramExpression(program,   " FORCE_SPCFAIL=", "TWFORCESPCFAIL.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);

  strcat(datastr, "\n");

}

void TIHandler::AddTWProgramExpression(ProgramControl *program, const char* exprtag, const char* exprstr, 
                                       char* deststr, boolean allcaps,  EVX_EXPR_DISPLAY_MODE vtype)
{
  char *tempstr;
  tempstr = GetTestProgramExpression(program, exprstr, vtype);
  char valstr[TYPSTRLEN];
  if (allcaps)
    strcpyupper(valstr, tempstr);
  else
    strncpy(valstr, tempstr, sizeof(valstr)-1);
  if ((strlen(valstr) > 0) && !IsBlankStr(valstr))
    {  strcat(deststr, exprtag);
       strcat(deststr, valstr);
    }
  
}

void TIHandler::PutTWData(ProgramControl *program, const char *datastr, const boolean wait, const boolean binmsg)
{
    char recvstr[5];
    TestWareComm(program, datastr, recvstr, wait, binmsg);
}

int TIHandler::CheckDataCheckTestSPCRules()
{
  char *datacheckstring = '\0';

  return ReadTdcodeStatusString(datacheckstring);      // 0 means Tdcode = OK; 1 means nonTestSPC DataCheck
}

int TIHandler::CheckTdcodeStatus(ProgramControl *program)
{
  int tdcodestatus;
  char twresponse[10];
  if (TestWareClearPipe())
  {
    if (TestWareComm(program, "Q", twresponse))
    {
      if (twresponse[0] == TWAC_ACK)
      {
        switch (twresponse[1])
        {
          case '0' : tdcodestatus = ACK0;
          case '1' : tdcodestatus = ACK1;
          case '3' : tdcodestatus = ACK3;
          case '4' : tdcodestatus = ACK4;
          default  : tdcodestatus = TDCODE_UNKNOWN;
        }
      }
      else if (twresponse[0] == TWAC_NACK)
      {
        switch (twresponse[1])
        {
          case '2' : tdcodestatus = NAK2;
          case '3' : tdcodestatus = NAK3;
          default  : tdcodestatus = TDCODE_UNKNOWN;
        }
      }
      else
      {
        tdcodestatus = TDCODE_UNKNOWN;
  
      }
    }
    else
    {
      tdcodestatus = TDCODE_COMMERR;
    }
  }
  else
  {
    tdcodestatus = TDCODE_COMMERR;
  }
  return tdcodestatus;
}

void TIHandler::SerializeTWEndOfUnitHeader(char *datastr, int site, int serial)
{
  if (HandlerCommClass == TWACHandler) {
    sprintf(datastr, "%s X=%s Y=%s", datastr, Xcoordinate, Ycoordinate);   // For TWAC, send X/Y or Site1 for all sites
  }
  else if (HandlerCommClass == RS232Prober) {
    sprintf(datastr, "%s X=%d Y=%d", datastr, xcoords[site], ycoords[site]);
  }
  else {
    sprintf(datastr, "%s UNIT=%d", datastr, serial);
    if (IsStripHandler) {
      sprintf(datastr, "%s X=%d Y=%d", datastr, xcoords[site], ycoords[site]);
    }
  }
  sprintf(datastr, "%s SITE=%d", datastr, site);
}

void TIHandler::MakeTWEndOfUnitHeader(char *datastr, int site, int serial)
{

  if (HandlerCommClass == TWACHandler) {
    strcpy(datastr, "D PROBER=1");
  }
  else if (HandlerCommClass == RS232Prober) {
    strcpy(datastr, "D PROBER=1");
  }
  else {
    strcpy(datastr, "D HANDLER=1");
  }
  SerializeTWEndOfUnitHeader(datastr, site, serial);
}

void TIHandler::MakeTWEndOfUnitData(char *datastr, ProgramControl* /*program*/, int site, int bin, const char* softbinname, 
                                    int swbin, int passunit, int serial, int currentinsert, const double indextime)
{
  const int MAXDATETIME = 40;
  MakeTWEndOfUnitHeader(datastr, site, serial);
  if (IsStripHandler) {
    sprintf(datastr, "%s LDFX=%d LDFY=%d", datastr, xcoords[site], ycoords[site]);
    sprintf(datastr, "%s LDFSTRIP=\"%s\"", datastr, StripID);
  }
  strcat(datastr, " UNIT_START_TIME=");
  char timestr[MAXDATETIME];
  strftime(timestr, MAXDATETIME, "\"%m/%d/%Y %T\"", localtime(&UnitStartTime));
  strcat(datastr, timestr);
  strcat(datastr, " STEPNUM=");
  strcat(datastr, IntToAscii->itoa(TWStepNum));
  strcat(datastr, " TW_HANDLER_BIN=");
  strcat(datastr, IntToAscii->itoa(bin));
  strcat(datastr, " SBINNAME=");

  strcat(datastr, "\"");
  strcat(datastr, softbinname);
  strcat(datastr, "\"");

  if (strlen(TIChuckID[site]) > 0) 
  {
    strcat(datastr, " CHUCKID=");
    strcat(datastr, "\"");
    strcat(datastr, TIChuckID[site]);
    strcat(datastr, "\"");
  }

  strcat(datastr, " TESTTIME=");
  sprintf(datastr+strlen(datastr),"%f",(currentinsert == 1 ? ProfileTest.ProfileTime*MILLION : ProfileReprobeTest.ProfileTime*MILLION));

  if (indextime != 0) {
    strcat(datastr, " UNIT_INDEX_TIME=");
    strcat(datastr, IntToAscii->itoa((int) (indextime*MILLION)));
  }

  if (currentinsert != 1) {
    strcat(datastr, " RETEST_FLG=");
    strcat(datastr, IntToAscii->itoa(SaveReprobeBin[site]));
  }

  strcat(datastr, " CLASS=");
  strcat(datastr, IntToAscii->itoa(passunit));

  strcat(datastr, "\n");
  
}

// SendTWPDLUnitData returns TRUE if DATA_LOG_START event occurred, FALSE if it did not
boolean TIHandler::SendTWPDLUnitData(ProgramControl* program, int site, int serial, boolean dlogstart)
{
  char *name = NULL;
  char *data = NULL;
  char *units = NULL;
  char addstr[512] = "";
  int  msgcnt = 0;
  int  totaldmsglen = 0;
  int  totaldmsgtime = 0;
  int  namelen = 0;
  int  datalen = 0;
  int  pdllen = 0;
  long timetounitready = 0;

  char pdldata[TestWareMaxLength] = {'\0'};
  MakeTWEndOfUnitHeader(pdldata, site, serial);
  pdllen = strlen(pdldata);


  boolean pdldatawaiting = FALSE;
  VarIterator Iter (program, TWPDLRecordName);
    for (Iter.Start (site); !Iter.Done ();Iter.Next ()) {
      if (Iter.GetVariables (name, data, units)) {
        namelen = strlen(name);
        datalen = strlen(data);
        if ((namelen > 0) && (datalen > 0)) {
          if (!IsBlankStr(data)) {
            if ((pdllen + namelen + datalen) >= (TestWareCheckLength)) 
            {
              PutTWData(program, pdldata);
              msgcnt++;
              totaldmsglen+= pdllen;
              MakeTWEndOfUnitHeader(pdldata, site, serial);
              pdllen = strlen(pdldata);
            }
            sprintf(pdldata, "%s %s=%s", pdldata, name, data);
            pdllen+= namelen+datalen+2;
            pdldatawaiting = TRUE;
            if (IsTWDataLogTimerNeeded())                           // Check for switch to DLOG timer after EVERY VARIABLE
            {                                                       // This change depends on the changes in CheckForHandlerMessage
                                                                    // that prevent polling handler faster than standard polling loop time
              timetounitready = BinningTimer.elapsed_ms() - DatalogTimer.elapsed_ms();
              LogMsg("DATALOG TOO LONG: Unit Ready after %5dms. TW Data Site %d, DMsg# %d, MsgLen %d, MSG %20.20s : ", timetounitready, site, msgcnt, totaldmsglen, pdldata);
              dlogstart = TRUE;
            }
          }
        }
      }
    }
  if (pdldatawaiting)
  {
    PutTWData(program, pdldata);
    msgcnt++;
    totaldmsglen+= pdllen;
    if (IsTWDataLogTimerNeeded())
    {
      timetounitready = BinningTimer.elapsed_ms() - DatalogTimer.elapsed_ms();
      LogMsg("DATALOG TOO LONG: Unit Ready after %5dms. TW Data Site %d, DMsg# %d, MsgLen %d, MSG %20.20s : ", timetounitready, site, msgcnt, totaldmsglen, pdldata);
      dlogstart = TRUE;
    }
  }
  if (dlogstart)
  {
    LogMsg("SITE %2d DATALOG : Cumulative Overhead %dms. Total DMessages = %4d, MsgLen = %10d, Time = %4d", site, DatalogTimer.elapsed_ms(), msgcnt, totaldmsglen, BinningTimer.elapsed_ms());
  }
  return (dlogstart);
}

void TIHandler::MakeTWEndOfSegmentData(ProgramControl *program, char *datastr, const char *lcestr, const char *badexitstr, boolean EMsgOnly)
{
  char autoadjqty[20];
  if (XYMode)
  {
    sprintf(datastr, "E PROBER=1 %s", badexitstr);
  }
  else {
    sprintf(datastr, "E HANDLER=1 LOT_CLOSE=%s", lcestr);
  }
  if (!EMsgOnly)
  { 
    AddTWProgramExpression(program, " SPC_STATUS=", "SPC_STATUS.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    strncpy(autoadjqty, GetTestProgramExpression(program, "RETEST_AUTOADJUST.Typ.TIGlobalTypes", EVX_SHOW_VALUE), sizeof(autoadjqty)-1);
    if (strcmp(autoadjqty, "0") != 0)
    {
      AddTWProgramExpression(program, " UPDATE_SQTY=", "RETEST_AUTOADJUST.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    }
  }
  strcat(datastr, "\n");
}

void TIHandler::MakeTWEndOfLotData(char* datastr, ProgramControl* program)
{
     if (XYMode)
       strcpy(datastr, "P PROBER=1");
     else
       strcpy(datastr, "P HANDLER=1");

     char deviceprogram[512];
     char pgmbase[512];
     char pgmrev[5];
     strncpy(deviceprogram, GetTestProgramExpression(program, "TIDeviceProgram.Typ.TIGlobalTypes", EVX_SHOW_VALUE), sizeof(deviceprogram)-1);
     if (strlen(deviceprogram) > 0) 
     {
       cpystr(pgmbase, deviceprogram, strlen(deviceprogram)-2);
       pgmbase[strlen(deviceprogram)-2] = '\0';
       cpystr(pgmrev, deviceprogram+strlen(deviceprogram)-2, 2);
       strcat(datastr, " LOTINFO=[PGMBASE:");
       strcat(datastr, pgmbase);
       strcat(datastr, ";");
       strcat(datastr, "PGMREV:");
       strcat(datastr, pgmrev);
       strcat(datastr, ";]");
     }
     strcat(datastr, "\n");
}
void TIHandler::MakeTWEndOfLotLMessage(char* datastr, ProgramControl* program)
{
  if (XYMode)
    strcpy(datastr, "L PROBER=1");
  else
  {
    strcpy(datastr, "L HANDLER=1");
    AddTWProgramExpression(program, " RESCREEN_BINS=", "RESCREEN_BINS.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " SPCSTS=", "SPC_STATUS.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " SPCFLG=", "SPCFLG.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " SPCRULE=", "SPCRULE.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " SPC_DTTM=", "SPC_DTTM.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " UTT_MATCH_FIRST_PASS=", "UTT_MATCH_FIRST_PASS.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " RETEST_ATTEMPT=", "RETEST_ATTEMPT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " RETEST_UTT=", "RETEST_UTT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " FINAL_HANDLER_COUNT=", "FINAL_HANDLER_COUNT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " TOTAL_PARTS_TESTED=", "TOTAL_PARTS_TESTED.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " HNDLR_CHUCKS_ENABLED_START=", "HNDLR_CHUCKS_ENABLED_START.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " HNDLR_CHUCKS_ENABLED_STOP=", "HNDLR_CHUCKS_ENABLED_STOP.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " HNDLR_TIMEOUT_COUNT=", "HNDLR_TIMEOUT_COUNT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " HNDLR_MENU_ENTERED=", "HNDLR_MENU_ENTERED.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " HNDLR_DIAGNOSTICS_COUNT=", "HNDLR_DIAGNOSTICS_COUNT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " MOTOR_DIAGNOSTICS_COUNT=", "MOTOR_DIAGNOSTICS_COUNT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " HNDLR_JAM_CODE=", "HNDLR_JAM_CODE.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " FIRST_GOOD_TESTER_COUNT=", "FIRST_GOOD_TESTER_COUNT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " RETEST_GOOD_TESTER_COUNT=", "RETEST_GOOD_TESTER_COUNT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " TESTER_GOOD_BIN1=", "TESTER_GOOD_BIN1.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " OPER_GOOD_BIN1=", "OPER_GOOD_BIN1.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " TESTER_GOOD_BIN2=", "TESTER_GOOD_BIN2.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " OPER_GOOD_BIN2=", "OPER_GOOD_BIN2.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " TESTER_GOOD_BIN3=", "TESTER_GOOD_BIN3.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " OPER_GOOD_BIN3=", "OPER_GOOD_BIN3.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " TESTER_GOOD_BIN4=", "TESTER_GOOD_BIN4.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " OPER_GOOD_BIN4=", "OPER_GOOD_BIN4.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " TESTER_GOOD_BIN5=", "TESTER_GOOD_BIN5.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " OPER_GOOD_BIN5=", "OPER_GOOD_BIN5.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " TESTER_GOOD_BIN6=", "TESTER_GOOD_BIN6.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " OPER_GOOD_BIN6=", "OPER_GOOD_BIN6.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " LBID_STOP=", "LBID_STOP.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " SEG_END_REASON=", "SEG_END_REASON.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);

    AddTWProgramExpression(program, " NOTOUCH_STATUS=", "NoTouchStatus.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " NOTOUCH_FLAG=", "NoTouchFlag.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
  }
  strcat(datastr, "\n");
}

boolean TIHandler::TestWareCheck(ProgramControl *program, boolean init)          // init variable means we intend to initialize TestWare
{
  if (TestWareInitialized)                              // If init already done, then check pipes and return immediately
  {
     if (!(access(TestWareInput, R_OK) ==0) && (access(TestWareOutput, W_OK) == 0))
     {
       LogError("TestWare Pipes removed during program run");
     }
     return TRUE;
  }

  if (EnvironmentCompare("NO_TESTWARE", "1")) 
  {
    TestWareInitialized = FALSE;
    if (init) { return TRUE; }                // In case where we intend to init TestWareCheck return TRUE
    else { return TestWareInitialized; }
  }


  if ((access(TestWareInput, R_OK) ==0) && (access(TestWareOutput, W_OK) == 0))
  {
    TestWareIO = new TWAC(TestWareInput, TestWareOutput);
    TestWareInitialized = TRUE;
  }
  else 
  {
    if (!twpipemsg) 
    {
      LogTestWareError("Pipes do not exist", "", 1);
      twpipemsg = TRUE;
    }
    TestWareInitialized = FALSE;
  }
  twpipemsg = FALSE;

  char twresponse[20];
  if (init)                                 // If this call is the initialization call, do all checking
  {
    if (TestWareInitialized) 
    {
      int tdcodestatus = CheckTdcodeStatus(program);
      if (!((tdcodestatus == ACK0) || (tdcodestatus == ACK1))) {
        LogTestWareError("TestWare error check FAILED.", "Q", tdcodestatus);
        TestWareInitialized = FALSE;
      }
    
      if ((HandlerCommClass == RS232Prober) || (HandlerCommClass == TWACHandler)) {
        if (!TestWareComm(program, "O PROBER=1 OPTION=XYMODE", twresponse)) {
          LogTestWareError("TestWare Mode Switch (O) failed", "O", (int) twresponse);
          TestWareInitialized = FALSE;
        }
        XYMode = true;
      }
      else {
        if (!TestWareComm(program, "O PROBER=1 OPTION=ATMODE", twresponse)) {
          LogTestWareError("TestWare Mode Switch (O) failed", "O", (int) twresponse);
          TestWareInitialized = FALSE;
        }
        XYMode = false;
      }
    }
    if (TestWareInitialized)
    {
      LogTestWareError("TestWare initialization complete", "", 1);
    }
  }
  return(TestWareInitialized);
}

boolean TIHandler::TestWareCheckState(const char* sendstr, TestWareState &nextstate)
{
  char propnextstate = sendstr[0];
  char currentstate;
  switch (propnextstate) {
    case 'Q' : nextstate = QMessage; break;
    case 'O' : nextstate = OMessage; break;
    case 'S' : nextstate = SMessage; break;
    case 'D' : nextstate = DMessage; break;
    case 'P' : nextstate = PMessage; break;
    case 'E' : nextstate = EMessage; break;
    case 'L' : nextstate = LMessage; break;
    default  : nextstate = BADState;
  }
  switch (CurrentTestWareState) {
    case NoMessage: currentstate = 'U';
                    if   (propnextstate == 'Q') return TRUE;
                    break;
    case QMessage : currentstate = 'Q';
                    return TRUE;
                    break;
    case OMessage : currentstate = 'O';
                    if   (propnextstate == 'S') return TRUE;
                    break;
    case SMessage : currentstate = 'S';
                    if ( (propnextstate == 'S') ||
                         (propnextstate == 'D') ||
                         (propnextstate == 'P') ) return TRUE;
                    break;
    case DMessage : currentstate = 'D';
                    if ( (propnextstate == 'S') ||
                         (propnextstate == 'D') ||
                         (propnextstate == 'P') ||
                         (propnextstate == 'L') ||
                         (propnextstate == 'E') ) return TRUE;
                    break;
    case PMessage : currentstate = 'P';
                    if ( (propnextstate == 'S') ||
                         (propnextstate == 'D') ||
                         (propnextstate == 'P') ||
                         (propnextstate == 'L') ||
                         (propnextstate == 'E') ) return TRUE;
                    break;
    case LMessage : currentstate = 'L';
                    if ( (propnextstate == 'E') ||
                         (propnextstate == 'P') ) return TRUE;
                    break;
    case EMessage : currentstate = 'E';
                    if ( (propnextstate == 'S') ||
                         (propnextstate == 'O') ) return TRUE;
                    break;
    case BADState : currentstate = 'B';
                    if ( (propnextstate == 'S') ) return TRUE;
                    break;
    default       : LogTestWareError("Got Unknown TestWare Next State ", sendstr, nextstate);
  }
  char twlog[ERROR_BUF_SIZE];
  sprintf(twlog, "Bad Transition, Current TW state = %c, next state proposed %d (message %s)", 
                                                       currentstate, nextstate, sendstr);
  LogTestWareError(twlog, "", 0);
  return FALSE;
}

boolean TIHandler::TestWareClearPipe()
{
  char rcvstr[5];
  char errstr[50];
  int pipestat = TestWareIO->Recv();
  switch (pipestat)
  {
    case 1: strncpy(rcvstr, TestWareIO->GetRecvMsg(),sizeof(rcvstr)-1);           // Unexpecte data, read it so pipe is clean
            sprintf(errstr, "Clearing unexpected data on TestWare pipe 0x%d 0x%d", rcvstr[0], rcvstr[1]);
            LogTestWareError(errstr, "", 0);
            return TRUE;                
    case 2: return TRUE;               //   Pipe can be read, and no data sitting on it. Everything OK.
    default: LogTestWareError("Read pipe FAILED in TestWareClearPipe", "", 0);
             return FALSE;
  }
}

boolean TIHandler::TestWareComm(ProgramControl *program, const char* sendstr, char *recvstr, const boolean wait, const boolean binmsg)
{
  DBG_VAL(sendstr);
  DBG_VAL(CurrentTestWareState);
  TestWareState currstate = CurrentTestWareState;
  boolean rtnstat = FALSE;
  if (TestWareCheckState(sendstr, currstate)) {
    CurrentTestWareState = currstate;
    char  statechar = sendstr[0];
    if (!TestWareCheck(program)) {
      LogTestWareError("TestWare not ready", "", 0);
      rtnstat = FALSE;
    }
    else
    {
      int rtnval;
      rtnval = TestWareIO->SendAndRecv(sendstr);
      if (binmsg)
      {
        if (program->setExpression("BinMsgDone.Typ.TIGlobalTypes", "TRUE") != EVXA::OK)
          EVXA_ChkError(program, "FAILED to set BinMsgDone");
      }
      if (rtnval == 1) {
        strcpy(recvstr, TestWareIO->GetRecvMsg());
        rtnstat = TRUE;
      }
      else if (rtnval == 2)  {
        if (wait) 
        {
          if (program->setExpression("TdcodeWait.Typ.TIGlobalTypes", "TRUE") != EVXA::OK)
            EVXA_ChkError(program, "FAILED to set TdcodeWait");
          TestWareRead(program, sendstr, recvstr);
          if (program->setExpression("TdcodeWait.Typ.TIGlobalTypes", "FALSE") != EVXA::OK)
            EVXA_ChkError(program, "FAILED to clear TdcodeWait");
        }
        rtnstat = TRUE;
      }
      else {
        LogTestWareError("TW SendAndRecv FAILED", sendstr, 0);
        rtnstat = FALSE;
      }
    }
  }
  return rtnstat;
}

boolean TIHandler::TestWareRead(ProgramControl *program, const char* sendstr, char* recvstr)
{
    int rtnval;
    boolean is_wait = FALSE;
    const long RETRY_DELAY_ms = 7;
    const int USER_LOG_INTERVAL = 10000;   // Number of RETRY_DELAYs to wait between user notifications
    int usernotify = 0;
    ms_timer response_time;
    boolean OEETestEndSent = FALSE;
    const long TESTWARE_OEE_TIMEOUT = 2500; // Timeout in ms until a TestWare stop OEE message is sent

    response_time.start();
    WaitingResponse = TRUE;
    while ((rtnval = TestWareIO->Recv()) == 2)
    {     ms_sleep(RETRY_DELAY_ms);
          usernotify++;
          if (response_time.elapsed_ms() > TESTWARE_OEE_TIMEOUT)
          {
            if ((sendstr[0] == 'D') && !OEETestEndSent)
            {
              OEETestEndSent=true;
              TesterProfile(TESTING_END, "Stop for TestWare timeout", 0, 0);
              char tdcodestr[20];
              TesterProfile(HANDLER_TIMEOUT, "TestWare timeout", 0, 0);
              HandlerRedLight(TRUE);
              int twstatus = CheckDataCheckTestSPCRules();
              if (twstatus > 1)
              { 
                sprintf(tdcodestr, "TestSPC DataCheck %d", twstatus);
                TesterProfile(DATACHECK_EVENT, tdcodestr, 0, 0);
              }
              else if (twstatus == 1) 
              {
                TesterProfile(DATACHECK_EVENT, "NonTestSPC DataCheck", 0, 0);
              }
              else
              {
                TesterProfile(DATACHECK_EVENT, "Tdcode UNKNOWN STOP", 0, 0);
              }
            }
          }
          if ((usernotify % USER_LOG_INTERVAL) == 0)
          {
            if (!is_wait) // log once
            {    LogTestWareError("Waiting on TestWare response", sendstr, rtnval);
                 is_wait = TRUE;
            }
     // keep bugging user till they fix it (no other way out of this loop!)
            NotifyUser("Waiting on TestWare response for %7d seconds. Please check TestWare tool bar for errors.", response_time.elapsed()/1000);
          }
    }
    if (OEETestEndSent)
    {
      HandlerRedLight(FALSE);
      TesterProfile(HANDLER_RESTART, "Restart after TestWare response", 0, 0);
      TesterProfile(TESTING_BEGIN, "Wait for StartTest after TestWare timeout", 0, 0);
    }
    if (is_wait) // log the recovery
    {   zstr recmsg;
        recmsg << "TestWare responded after " << response_time.elapsed() << " milliseconds";
        LogTestWareError(recmsg.c_str(), sendstr, rtnval);
    }
    WaitingResponse = FALSE; // make sure this is after the recovery log
    if (rtnval == 1)
    {     strcpy(recvstr, TestWareIO->GetRecvMsg());
          return TRUE;
    }
    else
    {      LogTestWareError("Got error waiting for TestWare response", sendstr, rtnval);
          return FALSE;
    }
}

/*****************************************************************************
* *** TestOEE Interface functions. 
*
*  DESCRIPTION: These functions are called to build the correct packets to 
*               send to TesterProfile for TestOEE. TesterProfile is actually
                handled by the EVXA program, these format data for it. 
*****************************************************************************/

void TITesterProfileRecord::clear()
{
    ProfileTested         = 0;
    ProfileTestedGood     = 0;
    ProfileTime           = 0;
    ProfileCumulTime      = 0;
    ProfileCumulTimeGood  = 0;
    ProfileMinTime        = 0;
    ProfileMaxTime        = 0;
    ProfileCountingEnabled= FALSE;
    ProfileSitesTested    = 0;
    ProfileInsertions     = 0;
}

void TIHandler::TesterProfileClearAll()
{
    // clear stats for the first device(s) in a group
    ProfileTest.clear();
    ProfileReprobeTest.clear();
    ProfileIndex.clear();
    ProfileReprobeIndex.clear();
    ProfileComm.clear();
    ProfileStopped.clear();
    ProfileDatalog.clear();

    for (int ii=0; ii<=ev_MaxSite; ii++) 
    {
      ProfileYieldBySite.GoodUnits[ii] = 0;
      ProfileYieldBySite.TestedUnits[ii] = 0;
    }
}

/*                                              */
/* TesterProfileClearCurrent :                  */
/*    Clears the value of the current value of  */
/*    the tprecord selected.                    */
/*                                              */

void TIHandler::TesterProfileClearCurrent(TITesterProfileRecord &tprecord)  
{
  tprecord.ProfileTime = 0;
}

void TIHandler::TesterProfileUpdate(TITesterProfileRecord &tprecord, double meastime, 
                                    const int array_size, const int pass[])
{
        if (tprecord.ProfileCountingEnabled)
        {
          tprecord.ProfileTime      = meastime;
          tprecord.ProfileTested       += NumSitesTested;
          tprecord.ProfileCumulTime += tprecord.ProfileTime;
          if (tprecord.ProfileMinTime == 0) 
            tprecord.ProfileMinTime = tprecord.ProfileTime;
          else
            if (tprecord.ProfileTime < tprecord.ProfileMinTime)
              tprecord.ProfileMinTime = tprecord.ProfileTime;
          if (tprecord.ProfileMaxTime == 0) 
            tprecord.ProfileMaxTime = tprecord.ProfileTime;
          else
            if (tprecord.ProfileTime > tprecord.ProfileMaxTime)
              tprecord.ProfileMaxTime = tprecord.ProfileTime;
          tprecord.ProfileInsertions++;
          boolean goodunitfound = FALSE;
          for (int sitenum=1; sitenum < array_size; sitenum++)
          {
            if (selected_sites[sitenum] && !firstpass_pass_sites[sitenum]) {
              tprecord.ProfileSitesTested++;
              if (pass[sitenum]) {
                tprecord.ProfileTestedGood++;
                if (!goodunitfound) {
                  tprecord.ProfileCumulTimeGood += tprecord.ProfileTime;
                  goodunitfound = TRUE;
                }
              }
            }
          }
        }
        ProfileTest.ProfileCountingEnabled = FALSE;
}

void TIHandler::ProfileYieldUpdate(const int array_size, const int pass[], const int profileevent)
{
  for (int sitenum=1; sitenum <array_size; sitenum++)
  {
    if (full_sites[sitenum])
    {
      if (pass[sitenum]) { ProfileYieldBySite.GoodUnits[sitenum]++; }
      if (profileevent == TEST_IN_PROGRESS_END) { ProfileYieldBySite.TestedUnits[sitenum]++; }
    }
  }
}

void TIHandler::TesterProfile(const int profileevent, const char* profilecmt, const int array_size, const int pass[])
{
  double rawtesttime;
  switch (profileevent)
    {
      case HANDLER_TEST_BEGIN:
      case HANDLER_TEST_END:
      case HANDLER_TIMEOUT:
      case HANDLER_RESTART            : AddOEECode(profileevent, profilecmt);
                                        break;
      case TESTING_BEGIN              : AddOEECode(profileevent, profilecmt);
                                        TesterProfileClearAll();
                                        BinningTimer.start();                                      // Restart BIN timer whenver testing restarts after stop
                                        ReprobeTimer.start();                                      // Reset reprobe timer
                                        HeartBeatTimer.start(HEARTBEATPERIOD);
                                        ProfileIndex.ProfileCountingEnabled = TRUE;
                                        break;
      case TESTING_END                : ProfileIndex.ProfileCountingEnabled = FALSE;                                          // Stop accumulating index
                                        ProfileReprobeIndex.ProfileCountingEnabled = FALSE;                                   // time since we stopped. 
                                        rawtesttime = BinningTimer.elapsed_s()-ProfileDatalog.ProfileTime;                    // Update the "STOP" timer
                                        ProfileStopped.ProfileCountingEnabled = TRUE;                                         // every time we stop.
                                        TesterProfileUpdate(ProfileStopped, rawtesttime, 0, 0);    
                                        AddOEECode19();
                                        TesterProfileClearAll();
                                        break;
      case TEST_IN_PROGRESS_BEGIN     : OperationalTimer.start(); // start timing
                                        ProfileTest.ProfileCountingEnabled = TRUE;
                                        break;
      case TEST_IN_PROGRESS_END       : rawtesttime = OperationalTimer.elapsed_s();
                                        TesterProfileUpdate(ProfileTest, rawtesttime, array_size, pass);
                                        ProfileYieldUpdate(array_size, pass, profileevent);
                                        break;
      case HANDLER_INDEX_BEGIN        : BinningTimer.start();
                                        ReprobeTimer.start();
                                        ProfileIndex.ProfileCountingEnabled = TRUE;
                                        TesterProfileClearCurrent(ProfileDatalog);                           
                                        break;
      case HANDLER_INDEX_END          : rawtesttime = BinningTimer.elapsed_s() - ProfileDatalog.ProfileTime;
                                        TesterProfileUpdate(ProfileIndex, rawtesttime, 0, 0);
                                        break;
      case HANDLER_COMM_BEGIN         : CommTimer.start();
                                        ProfileComm.ProfileCountingEnabled = TRUE;
                                        break;
      case HANDLER_COMM_END           : rawtesttime = CommTimer.elapsed_s();
                                        TesterProfileUpdate(ProfileComm, rawtesttime, 0, 0);
                                        break;
      case REINSERT_IN_PROGRESS_BEGIN : OperationalTimer.start(); // start timing
                                        ProfileReprobeTest.ProfileCountingEnabled = TRUE;
                                        break;
      case REINSERT_IN_PROGRESS_END   : rawtesttime = OperationalTimer.elapsed_s();
                                        TesterProfileUpdate(ProfileReprobeTest, rawtesttime, array_size, pass);
                                        ProfileYieldUpdate(array_size, pass, profileevent);
                                        break;
      case HANDLER_REINSERT_BEGIN     : ReprobeTimer.start();
                                        BinningTimer.start();                                     
                                        ProfileReprobeIndex.ProfileCountingEnabled = TRUE;
                                        TesterProfileClearCurrent(ProfileDatalog);
                                        break;
      case HANDLER_REINSERT_END       : rawtesttime = ReprobeTimer.elapsed_s() - ProfileDatalog.ProfileTime;
                                        TesterProfileUpdate(ProfileReprobeIndex, rawtesttime, 0, 0);
                                        break;
      case DATA_LOG_BEGIN             : DatalogTimer.start();
                                        ProfileDatalog.ProfileCountingEnabled = TRUE;
                                        break;
      case DATA_LOG_END               : if (ProfileDatalog.ProfileCountingEnabled)
                                          rawtesttime = DatalogTimer.elapsed_s();
                                        else
                                          rawtesttime = 0;
                                        TesterProfileUpdate(ProfileDatalog, rawtesttime, 0, 0);
                                        ProfileDatalog.ProfileCountingEnabled = FALSE;
                                        break;
      default                         : AddOEECode(profileevent, profilecmt);
                                        break;
    }
   
}

void TIHandler::AddOEECode(int profileevent, const char* profilecmt)

{
  char DateTime[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), DateTime);

  // Check for full buffer BEFORE adding data - this allows the possibility of a very large OEE string or
  // gives one-last-chance for the OEE command to clear out the buffer. If adding the current OEE event
  // exceeds the limit, then the buffer will be flushed the NEXT time this function is called (assuming
  // it is not already cleared by the OEE command).
  if (PendingOEEMessages.size() >= PENDING_OEE_MSGS_MAX_SIZE)
  {
      LogMsg("ERROR: Pending OEE Messages buffer size of %d exceeds limit of %d - PURGING", PendingOEEMessages.size(), PENDING_OEE_MSGS_MAX_SIZE);
      // save the OEE messages to OEE overflow log file
      char head = '0';
      if      (Head == 1) { head = '1'; }
      else if (Head == 2) { head = '2'; }
      zstr MsgBuf(PENDING_OEE_MSGS_MAX_SIZE+DATETIME_BUF_SIZE); // can grow if needed
      MsgBuf << DateTime << "  " << HandlerTypeStr << " " << head << ": " << STR_REV_NUM << "\n" << PendingOEEMessages << "\n\n\n";
      char outfilestr[MAX_PATH];
      BuildFileNameString(outfilestr, TesterProfileErrorFile, TesterName, Head);
      WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);
      // flush the buffer
      PendingOEEMessages.reset();
  }

  // add the OEE event data
  char newevent[DFLT_BUF_SIZE];
  sprintf(newevent, "%s/%d/%s\n", DateTime, profileevent, profilecmt);
  strcat(PendingOEEMessages.ptr(), newevent);

  // check if buffer is filling up
  if (PendingOEEMessages.size() >= PENDING_OEE_MSGS_WARN_SIZE)
  {    LogMsg("WARNING: Pending OEE Messages buffer size is %d", PendingOEEMessages.size());
  }
}

void TIHandler::AddOEECode19()
{
  int maxsites;

  float avgsites = (ProfileTest.ProfileInsertions == 0) ? 1.0*num_loaded_sites : 1.0*ProfileTest.ProfileSitesTested/ProfileTest.ProfileInsertions;


  if (SVCMODE)  maxsites = (int) (avgsites + 0.5); // Add 0.5 to get round rather than trunc
  else          maxsites = GetMaxSiteCount();

  char code19str[OEE19_BUF_SIZE];
  int len = sprintf(code19str, "TP=%7.1f RP=%7.1f GP=%7.1f GRP=%7.1f TMn/TMx=%5.1f / %5.1f U/RU/GU/GRU=%5d / %5d / %5d / %5d IP/RIP/IC/IS=%7.1f / %7.1f / %6.1f / %6.1f IMn/IMx=%5.1f / %5.1f DL= %7.1f MxS=%2d AvS=%3.1f PgS=%2d Cy=%4d RCy=%4d",
            ProfileTest.ProfileCumulTime+ProfileReprobeTest.ProfileCumulTime, 
            ProfileReprobeTest.ProfileCumulTime, 
            ProfileTest.ProfileCumulTimeGood,
            ProfileReprobeTest.ProfileCumulTimeGood,
            ProfileTest.ProfileMinTime,
            ProfileTest.ProfileMaxTime,
            ProfileTest.ProfileTested,
            ProfileReprobeTest.ProfileTested,
            ProfileTest.ProfileTestedGood,
            ProfileReprobeTest.ProfileTestedGood,
            ProfileIndex.ProfileCumulTime+ProfileReprobeIndex.ProfileCumulTime,
            ProfileReprobeIndex.ProfileCumulTime,
            ProfileComm.ProfileCumulTime,
            ProfileStopped.ProfileCumulTime, 
            ProfileIndex.ProfileMinTime, 
            ProfileIndex.ProfileMaxTime, 
            ProfileDatalog.ProfileCumulTime, 
            maxsites, 
            avgsites,
            num_loaded_sites,
            ProfileIndex.ProfileInsertions, 
            ProfileReprobeIndex.ProfileInsertions);
  char yldstr[20];
  for (int sitenum=1; sitenum<=num_loaded_sites; sitenum++)
  {
    if (ProfileYieldBySite.TestedUnits[sitenum] > 0)
    {
      sprintf(yldstr, " S%1dY=%4.2f ", sitenum, 1.0*ProfileYieldBySite.GoodUnits[sitenum]/ProfileYieldBySite.TestedUnits[sitenum]);
      strcat(code19str, yldstr);
    }
  } 
  len=strlen(code19str);
  ASSERT(len < sizeof(code19str));
  AddOEECode(TESTING_END, code19str);
}


/*****************************************************************************
* *** TestTimeProfile functions
*
*  DESCRIPTION: These functions are used to monitor and log test time by 
*               bin for every lot. 
*****************************************************************************/

void TITestTimeRecord::clear()
{
    unitstested     = 0;
    averagetesttime = 0;
    mintesttime     = 0;
    maxtesttime     = 0;
}

void TIHandler::TestTimeProfile(double testtime, int hardbin)
{
  TITestTimeProfile[hardbin].averagetesttime = 
     ((TITestTimeProfile[hardbin].averagetesttime*TITestTimeProfile[hardbin].unitstested) + testtime) / (TITestTimeProfile[hardbin].unitstested +1);
  TITestTimeProfile[hardbin].unitstested++;
  if (TITestTimeProfile[hardbin].unitstested > 1) {
    TITestTimeProfile[hardbin].maxtesttime = (testtime > TITestTimeProfile[hardbin].maxtesttime) ? testtime : TITestTimeProfile[hardbin].maxtesttime;    
    TITestTimeProfile[hardbin].mintesttime = (testtime < TITestTimeProfile[hardbin].mintesttime) ? testtime : TITestTimeProfile[hardbin].mintesttime;    
  }  
  else
    TITestTimeProfile[hardbin].maxtesttime = testtime;
    TITestTimeProfile[hardbin].mintesttime = testtime;
}

void TIHandler::TestTimeProfileInitialize()
{
  for (int ii=0; ii<=MAX_HANDLER_BIN; ii++) {
    TITestTimeProfile[ii].clear();
  }  
}

void TIHandler::LogTestTimeProfile(ProgramControl* program)
{

  int lastbin = 0;
  boolean nonzero = FALSE;
  int ii;
  for ( ii=0; ii<=MAX_HANDLER_BIN; ii++) {
    if (TITestTimeProfile[ii].unitstested != 0) {
      nonzero = TRUE;
      lastbin = ii;
    }
  }
  if (nonzero) {
    char outfilestr[MAX_PATH];
    char DateTime[DATETIME_BUF_SIZE];
    char devtype[TYPSTRLEN];
    char testtype[TYPSTRLEN];
    char testtemp[TYPSTRLEN];
    char programname[512];

    BuildDateTimeString(time(0), DateTime);

    BuildFileNameString(outfilestr, TestTimeFile, TesterName, Head);
    char MsgBuf[512];

    sprintf(MsgBuf,"%15s%20s%20s%10s%15s%7s%25sProgram TSTSW=%s", 
                   "DeviceType", "TestType", "TestTemp", "BIN", "TestTime", 
                   "Units", "Time/Date", 
                   GetTestProgramExpression(program, "TITesterSWRev.Typ.TIGlobalTypes", EVX_SHOW_VALUE));
    WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);
    strncpy(devtype, GetTestProgramExpression(program, "TIDeviceType.Typ.TIGlobalTypes", EVX_SHOW_EXPRESSION),sizeof(devtype)-1);
    strncpy(testtype, GetTestProgramExpression(program, "TITestType.Typ.TIGlobalTypes", EVX_SHOW_EXPRESSION),sizeof(testtype)-1);
    strncpy(testtemp, GetTestProgramExpression(program, "TITestTemp.Typ.TIGlobalTypes", EVX_SHOW_EXPRESSION),sizeof(testtemp)-1);
    strncpy(programname, GetTestProgramExpression(program, "TIProgramName.Typ.TIGlobalTypes", EVX_SHOW_VALUE),sizeof(programname)-1);
    for ( ii=0; ii<=lastbin; ii++) {
      if (TITestTimeProfile[ii].unitstested != 0) {
        sprintf(MsgBuf,"%15s%20s%20s BIN%-07d%#12.3f%7d%25s %s", devtype, testtype, testtemp, 
                     ii, TITestTimeProfile[ii].averagetesttime, TITestTimeProfile[ii].unitstested,DateTime, programname);
        WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);
      }
    }  
  }
}

void TIHandler::HandlerRedLight(boolean onoff)
{
  char command[HANDLERSTRSIZE];
  if (onoff) 
  {
    strncpy(command, GetHandlerCommandStrings(HandlerType, HandlerRedLightOn),sizeof(command)-1);
  }
  else
  {
    strncpy(command, GetHandlerCommandStrings(HandlerType, HandlerRedLightOff),sizeof(command)-1);
  }
  if (strlen(command) > 0)
  {
    HandlerSet(command);
  }
}

boolean TIHandler::HandlerSetIntocontactor(boolean disable, VerifyHandlerMessage verify)
{
    boolean result = TRUE;
    char inquiry[HANDLERSTRSIZE];
    
    if (disable)
    {
      strncpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerDisableContactor),sizeof(inquiry)-1);
    }
    else
    {
      strncpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerEnableContactor),sizeof(inquiry)-1); 
    }

    if (strlen(inquiry)>0)
       HandlerSet(inquiry);

    return result;
}





/*****************************************************************************
* *** NotifyUser ***
*
*  DESCRIPTION:
*    Sends a message to the TI tester control interface (LoadFusion) to be
*    displayed to the user.
*****************************************************************************/
void TIHandler::NotifyUser(const char* fmt, ...)
{
    zstr msg;
    va_list argp;
    va_start(argp, fmt);
    vsprintf(msg.tail(), fmt, argp);
    va_end(argp);
    msg.adjust();
    msg << "\n";
    TestHeadConn->writeln(EV_DLOG, msg); // for now write to dataviewer
}

/*****************************************************************************
* *** EnvironmentCompare ***
*
*  DESCRIPTION:
*    Reads an Environmental variable, compares to a string, returns result
*       TRUE if they match, FALSE if they do not
*****************************************************************************/
boolean TIHandler::EnvironmentCompare(const char* envvar, const char* comparestr)
{
    const char* environmentstring = getenv(envvar);
    if (environmentstring == NULL) return FALSE;
    if (strcmp(environmentstring, comparestr) == 0) return TRUE;
    else return FALSE;
}


/*****************************************************************************
* *** SetUpHandler
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::SetUpHandler(ProgramControl *program)
{
    if (!TestProgramLoaded)
    {
        TestProgramLoaded = TRUE;
    }

    // Get Handler type from Test Program (TIHandlerType)
       
    HandlerType = (TIHandlerType) (atoi(GetTestProgramExpression(program, "TIHandlerType.Typ.TIGlobalTypes", EVX_SHOW_VALUE)));

    strncpy(HandlerTypeStr, EnumStr(TIHandlerTypeStrList, HandlerType, 0, last_TIHandlerType),sizeof(HandlerTypeStr)-1);
    GetHandlerSetupParameters(HandlerCommClass, HandlerTimeout_ms);
    if (HandlerCommClass == RS232Handler) {
      P849.lout(lout());
    }
    
    // configure the serial comms
    if (HandlerCommClass == RS232Handler) {
      if (!P849.ConfigComm(STR_DFLT_COMMS_CFG, STR_DFLT_COMMS_BUS, Head))
      {  LogError("Error configuring P849 -" );
            return;
      }
    // Note: negative timeouts will result in 0ms timeouts.
      P849.SetHandshakeTimeout(   DFLT_SER_HNDSHK_TIMEOUT);
      P849.SetMessageCharTimeout( DFLT_SER_MSG_CHAR_TIMEOUT);
      P849.SetMessageTotalTimeout(DFLT_SER_MSG_TOTAL_TIMEOUT);
      P849.SetRetryDelay(         DFLT_SER_RETRY_DELAY);
      P849.SetMaxRetries(         DFLT_SER_MAX_RETRIES);
      P849.SetMaxRecoveries(      DFLT_SER_MAX_RECOVERIES);
      P849.DoRetryOnHandshakeFail(TRUE);
      P849.EnableLogIO(DFLT_ENABLELOGIO);

    }
    else if (HandlerCommClass == TWACHandler) 
    {
      TWACInFile = TWACInput;
      TWACOutFile = TWACOutput;
      TWACProber = new TWAC(TWACInFile, TWACOutFile);

    }
}

/**************************************************************************
*
* InitStripGTRDataFile
*
* This routine is called at segment start to gets the StripGTRfile ready
* to store data. The file is overritten if it alread exits;
*
* PARAMETERS:
*   NONE
***************************************************************************/
void  TIHandler::InitStripGTRDataFile()
{
   WriteTIFile("/tmp/USP_StripGTRFile","w","",NOROLLOVER);
}

/**************************************************************************
*  AddStripGTRData
*
* This routine is called when we build the bin data to go to the handler.
*
* It add data for a units tested on a GTR enabled Strip handler to a file.
* This data is used if a tested strip goes to retest after testing has started
* on the strip.
*
* Any unit data left in this file at end of sequence will have the
* bins changed to retest. Data is removed when the the strip passes the
* output reader.
*
* The fomat for the file is 1 unit of data per line;
* line format:
*  <strip ID>, <site>,<unit Number>,<Bin>
*
* PARAMETERS:
*   StripID  : Current Strip ID
*   site_num : Site number tested
*   unit_num : Unit Number
*   bin_num  : Bin Number
*
***************************************************************************/
void  TIHandler::AddStripGTRData(const char *s_StripID, int site_num, int unit_num, int bin_num)
{
   char inquiry[HANDLERSTRSIZE];
   char outstr[40];
   sprintf(outstr,"%s %d %d %d",s_StripID, site_num,unit_num,bin_num);
   WriteTIFile("/tmp/USP_StripGTRFile","a",outstr,NOROLLOVER);
}


/**************************************************************************/
/***                                                                    ***/
/***                                                                    ***/
/***  All code has handler-type conditionals is here. There should be   ***/
/***  no references to HandlerType anywhere else. Eventually, these     ***/
/***  should become a separate class or separate set of classes         ***/
/***                                                                    ***/
/***                                                                    ***/
/**************************************************************************/

/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
/***                                                                      ***/
/***                                                                      ***/
/***                                                                      ***/
/*** ALL Handler Dependent code is down here now to simplify adding new   ***/
/*** handlers and maintaining handlers.                                   ***/
/***                                                                      ***/
/***                                                                      ***/
/***                                                                      ***/
/***                                                                      ***/
/***                                                                      ***/
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/



void TIHandler::HandlerBinStringCat(char* binstr, int site, int bin, int sernum)
{
    static char bin_message[DFLT_BUF_SIZE];
    int len = 0;
    char* endparen;

    switch (HandlerType)
    {
        case DeltaFlexRS232:
        case DeltaRFSRS232:
        case Delta1688RS232:
        case MultiTestRS232:
        case KuwanoRS232:
        case Yokogawa_HS2040_RS232:
        case EvaluationHandler:
            if (strlen(binstr) == 0) 
                strcpy(binstr, "BA");
            else
            strcat(binstr, ";");
            len = sprintf(bin_message, "%d,%d,%02d", site, 0, bin);
            strcat(binstr, bin_message);
            break;
        case DeltaCastleRS232:
        case DeltaEdgeRS232:
        case DeltaMatrixRS232:
        case Rasco_SO3000_RS232:
        case Tesec_4380_RS232:
        case Rasco_SO2000_RS232:
        case Tesec_4170_RS232:
        case Pentamaster_PM60_RS232:
        case Advantest_LH4_RS232:
        case MultiTest9308_RS232:
        case MultiTest9918_RS232:
        case Yokogawa_LT935_RS232:
        case Yokogawa_LT9730_RS232:
        case Yokogawa_LT9900_RS232:
        case Aetrium_55V8_RS232:
        case Aetrium_55V16_RS232:
            if (strlen(binstr) == 0) 
                strcpy(binstr, "BA");
            else
            strcat(binstr, ";");
            len = sprintf(bin_message, "%d,%d,%02d", site, sernum, bin);
            strcat(binstr, bin_message);
            break;
        case DeltaSummitRS232:                       // NOTE : Single site ONLY
            sprintf(binstr, "AE %c BIN %02d", ('A' + (site - 1)), bin);
            break;
        case TSKActiveController:
        case EG2001ActiveController:
        case EG4080ActiveController:
            if (strlen(binstr) == 0)                 // If it is the first site, create the basic message
            { 
              strcpy(binstr, "TE(PROBER=1 ");
            }
            else                                    // If the paren is there, and we have more message, delete the paren
            { 
              if ((endparen = strchr(binstr, ')')) != NULL)
              {
                *endparen = '\0';
              }
            }
            len = sprintf(bin_message, "SITE=%d BIN=%d )", site, bin);
            strcat(binstr, bin_message);
            break;
        default:
            ASSERT(0);
    }
    ASSERT(len < DFLT_BUF_SIZE);
}

/*****************************************************************************
* *** HandlerRetractAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::HandlerRetractAllDevices(ProgramControl *program)
{
    char inquiry[HANDLERSTRSIZE] = "";
    char inquiry1[HANDLERSTRSIZE] = "";
    long insertwait = HANDLERINSERTWAIT;

    strncpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerRetractAll),sizeof(inquiry)-1);
    if(strlen(inquiry)>0)
       HandlerSet(inquiry);
//
//  Special case handlers - Still need to figure out how to remove from here
//
    switch (HandlerType)
    {
        case Yokogawa_HS2040_RS232  : 
        case Advantest_LH4_RS232  : 
        {
           boolean tmpboolean=HandlerSetIntocontactor(TRUE, Verify);
           strcpy(inquiry, "AE retract");
           HandlerSet(inquiry);
        } break;
        case MultiTest9308_RS232:
        case MultiTest9918_RS232:
        {
            int numloadedsites = num_loaded_sites;
            for (int site=1;site<=numloadedsites; site++)
           {
               sprintf(inquiry1,"BB%d",site);
               HandlerSet(inquiry1);
               ms_sleep(insertwait);
           }
        }
        break;
        default:;
    }
}

/*****************************************************************************
* *** HandlerInsertAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
void TIHandler::HandlerInsertAllDevices(ProgramControl *program)
{
    char inquiry[HANDLERSTRSIZE]= "";
    char inquiry1[HANDLERSTRSIZE]= "";
    long insertwait = HANDLERINSERTWAIT;
    char response[HANDLERSTRSIZE]= "";
    char waiting_inquiry[HANDLERSTRSIZE];
    strncpy(waiting_inquiry, GetHandlerCommandStrings(HandlerType, HandlerCheckDUTReady),sizeof(waiting_inquiry)-1);
    boolean HandlerInsertAllDevices_result = TRUE;

    strncpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerInsertAll),sizeof(inquiry)-1);
    if(strlen(inquiry)>0)
       HandlerSet(inquiry);

//
//  Special case handlers - Still need to figure out how to remove from here
//

    switch (HandlerType)
    {
        case Yokogawa_HS2040_RS232:
        case Advantest_LH4_RS232  : 
        {
           boolean tmpboolean=HandlerSetIntocontactor(TRUE, Verify);
           HandlerSet("AE contact");
           tmpboolean=HandlerSetIntocontactor(FALSE, Verify);
        } break;
        case MultiTest9308_RS232:
        case MultiTest9918_RS232:
        {
            int numloadedsites = num_loaded_sites;
            for (int site=1;site<=numloadedsites; site++)
           {
               sprintf(inquiry1,"BC%d",site);
               HandlerSet(inquiry1);
               ms_sleep(insertwait);
           }
        }
        break;
        default: ;
    }

// Log results 

    HandlerQuery(waiting_inquiry, response, EMPTY_STR_OK);
    LogMsg("Reinserting devices after cal, handler response is %s", response);
}

/*****************************************************************************
* *** HandlerReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean TIHandler::HandlerReprobe(int site)
{
        const int OFFSET_A = 96;                // Offset from ASCII NULL (0) to 'a' (97)
    char inquiry[HANDLERSTRSIZE] = {'\0'};

    boolean HandlerReprobe_result;
    HandlerReprobe_result = TRUE;
    ms_sleep(200);
    switch (HandlerType) {
    case DeltaFlexRS232: 
    case DeltaRFSRS232: 
    case DeltaCastleRS232: 
    case DeltaEdgeRS232:
    case DeltaMatrixRS232:
    case Advantest_LH4_RS232:
    case Yokogawa_HS2040_RS232:
    case KuwanoRS232: {
            if (HandlerType==Yokogawa_HS2040_RS232)
                HandlerSetIntocontactor(TRUE, NoVerify);
            sprintf(inquiry, "AE %c reprobe", (char) (site+OFFSET_A));  // Offset from '1' to 'a'
            HandlerReprobe_result = HandlerSet(inquiry, NoVerify);
            if (HandlerType==Yokogawa_HS2040_RS232)
                HandlerSetIntocontactor(FALSE, NoVerify);
            ms_sleep(200);
        }
        break;
    case Yokogawa_LT9730_RS232:
    case Yokogawa_LT9900_RS232:
    case Aetrium_55V8_RS232:
    case Aetrium_55V16_RS232:
    case Tesec_4170_RS232: 
    case DeltaSummitRS232: {
            sprintf(inquiry, "AE reprobe %1d", site);
            HandlerReprobe_result = HandlerSet(inquiry, NoVerify);
        }
        break;
    case Delta1688RS232: {
            HandlerReprobe_result = HandlerSet("AE reprobe", NoVerify);
            
        }
        break;
    case MultiTestRS232: {
            HandlerSet("BB1", NoVerify);
            ms_sleep(400);
            HandlerReprobe_result = HandlerSet("BB1", NoVerify);
        }
        break;
    case MultiTest9308_RS232:
    case MultiTest9918_RS232:
        {
            sprintf(inquiry,"BC%d",site);
            HandlerReprobe_result = HandlerSet(inquiry, NoVerify);
            ms_sleep(400);
        }
        break;
    case Yokogawa_LT935_RS232: break;
    case SymTekKPRS232: break;
    case Rasco_SO3000_RS232: break;
    case Tesec_4380_RS232: break;
    case Pentamaster_PM60_RS232: break;
    case Rasco_SO2000_RS232: break;
    default: return FALSE;
    }
    return HandlerReprobe_result;
}

/*****************************************************************************
* *** HandlerReprobeCapability ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean TIHandler::HandlerReprobeCapability()
{
    switch (HandlerType)
    {
        case DeltaFlexRS232:
        case DeltaRFSRS232:
        case Delta1688RS232:
        case KuwanoRS232:
        case DeltaCastleRS232:
        case DeltaEdgeRS232:
        case DeltaMatrixRS232:
        case DeltaSummitRS232:
        case Advantest_LH4_RS232:
        case Yokogawa_HS2040_RS232:
        case MultiTest9918_RS232:
        case Yokogawa_LT9730_RS232:
        case Yokogawa_LT9900_RS232:
        case Aetrium_55V8_RS232:
        case Aetrium_55V16_RS232:
        case Tesec_4170_RS232:

            return TRUE;

        case SymTek7936:
        case SymTekKP:
        case HandTest:
        case MultiTestRS232:
        case SymTekKPRS232:
        case MultiTest9308_RS232:
        case Yokogawa_LT935_RS232:
        case Rasco_SO3000_RS232:
        case Tesec_4380_RS232:
        case Pentamaster_PM60_RS232:
        case Rasco_SO2000_RS232:
        case EvaluationHandler:
            return FALSE;

        case EG2001RS232:
        case TSKAPM90:
        case EG4080:
        case EGMSP:
        case IPSTIJ:
        case TSKActiveController:
        case EG2001ActiveController:
        case EG4080ActiveController:
            return FALSE;

        default:
            return FALSE;
    }
}

/*****************************************************************************
* *** HandlerManageReprobeSites ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean TIHandler::HandlerManageReprobeSites()
{
    switch (HandlerType)
    {
        case DeltaFlexRS232:
        case DeltaRFSRS232:
        case Delta1688RS232:
        case DeltaCastleRS232:
        case DeltaEdgeRS232:
        case DeltaMatrixRS232:
        case DeltaSummitRS232:
        case Advantest_LH4_RS232:
        case MultiTest9918_RS232:
        case Yokogawa_LT9730_RS232:
        case Yokogawa_LT9900_RS232:
        case Aetrium_55V8_RS232:
        case Aetrium_55V16_RS232:
        case Tesec_4170_RS232:
            return TRUE;

        case SymTek7936:
        case SymTekKP:
        case HandTest:
        case MultiTestRS232:
        case SymTekKPRS232:
        case MultiTest9308_RS232:
        case Yokogawa_LT935_RS232:
        case KuwanoRS232:
        case Rasco_SO3000_RS232:
        case Tesec_4380_RS232:
        case Pentamaster_PM60_RS232:
        case Rasco_SO2000_RS232:
        case Yokogawa_HS2040_RS232:
        case EvaluationHandler:
            return FALSE;

        case EG2001RS232:
        case TSKAPM90:
        case EG4080:
        case EGMSP:
        case IPSTIJ:
        case TSKActiveController:
        case EG2001ActiveController:
        case EG4080ActiveController:
            return FALSE;

        default:
            return FALSE;
    }
}

/*****************************************************************************
* *** GetHandlerSetupParameters ***
*
*  DESCRIPTION:
*    Returns handler setup variable values for each handler type
*****************************************************************************/


void TIHandler::GetHandlerSetupParameters(HandlerCommunicationClass &hclass, long &htimeout)
{
    switch (HandlerType) {
          case SymTek7936:
          case SymTekKP:               hclass = DUMBPARALLELHandler; htimeout = DFLT_HNDLR_TIMEOUT; break;
          case HandTest:               hclass = HandTestHandler; htimeout = DFLT_HNDLR_TIMEOUT; break;
          case DeltaFlexRS232:
          case MultiTestRS232:
          case SymTekKPRS232:
          case DeltaRFSRS232:
          case Delta1688RS232:
          case KuwanoRS232:
          case DeltaCastleRS232:
          case DeltaEdgeRS232:
          case DeltaMatrixRS232:
          case DeltaSummitRS232:
          case Advantest_LH4_RS232:
          case MultiTest9308_RS232:
          case MultiTest9918_RS232:
          case Yokogawa_LT935_RS232:
          case Yokogawa_LT9730_RS232:
          case Yokogawa_LT9900_RS232:
          case Aetrium_55V8_RS232:
          case Aetrium_55V16_RS232:
          case Pentamaster_PM60_RS232:
          case EvaluationHandler:
          case Yokogawa_HS2040_RS232:  hclass = RS232Handler; htimeout = DFLT_HNDLR_TIMEOUT; break;
          case Rasco_SO3000_RS232:
          case Tesec_4380_RS232: 
          case Rasco_SO2000_RS232:
          case Tesec_4170_RS232:       hclass = RS232Handler; htimeout = DFLT_HNDLR_TIMEOUT; 
                                       IsStripHandler   =  TRUE; break;
          case EG2001RS232:
          case TSKAPM90:
          case EG4080:                 hclass = RS232Prober; htimeout = DFLT_PRBR_TIMEOUT; break;
          case EGMSP:
          case IPSTIJ:                 hclass = UNSUPPORTEDHandler; break;
          case TSKActiveController:
          case EG2001ActiveController:
          case EG4080ActiveController: hclass = TWACHandler; htimeout = DFLT_PRBR_TIMEOUT; break;
          default:                     hclass = UNSUPPORTEDHandler;
                                       LogMsg("Handler type %s is an UNKNOWN Handler type. HELP!", HandlerTypeStr);
                                       break;
    }


}

/*****************************************************************************
* *** SetHandlerCommandStrings ***
*
*  DESCRIPTION:
*    Sets up the HandlerCommandStrings for each handler type for
*    HandlerCommands used in the TIHandler EIM
*****************************************************************************/

char* TIHandler::GetHandlerCommandStrings(TIHandlerType htype, HandlerCommand hcmd)
{
  static char enabledsites[HANDLERSTRSIZE]= "";
  static char hcmdstr[HANDLERSTRSIZE]="";
  switch(htype) 
  {
    case SymTek7936:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case SymTekKP:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "BB"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "BC"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case HandTest:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case DeltaFlexRS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor 1"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor 0"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract 15"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE retract 0"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case MultiTestRS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "EC1"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "EC0"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "BB"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "BC"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case SymTekKPRS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "BB"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "BC"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case DeltaRFSRS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case Delta1688RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case KuwanoRS232:            
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case DeltaCastleRS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, "CZ chuckid?"); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, "AE errorclear"); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "AE red manlightenable on"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "AE red manlightenable off"); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case DeltaEdgeRS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, "CZ chuckid?"); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, "AE errorclear"); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor 1"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor 0"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "AE red manlightenable on"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "AE red manlightenable off"); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case DeltaMatrixRS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, "CZ chuckid?"); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, "AE errorclear"); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "AE red manlightenable on"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "AE red manlightenable off"); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case DeltaSummitRS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, "CZ chuckid?"); break;
        case HandlerDeviceID:            strcpy(hcmdstr, "CZ mid?"); break;
        case HandlerClearError:          strcpy(hcmdstr, "AE errorclear"); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor 1"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor 0"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case Pentamaster_PM60_RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE disablesite"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE enablesite"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case Rasco_SO3000_RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "BB"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "BC"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "BB"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "BC"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        case HandlerXY:                  strcpy(hcmdstr, "CG"); break;
        case HandlerXYoffset:            strcpy(hcmdstr, "CZ offsets?"); break;
        case HandlerRowsCols:            strcpy(hcmdstr, "CZ lo?"); break;
        case HandlerOrLoc:               strcpy(hcmdstr, "CZ OriginLocations?"); break;
        case HandlerRotation:            strcpy(hcmdstr, ""); break;
        case HandlerStripID:             strcpy(hcmdstr, "CU"); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case Rasco_SO2000_RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AED"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AU"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "BB"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "BC"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        case HandlerXY:                  strcpy(hcmdstr, ""); break;
        case HandlerXYoffset:            strcpy(hcmdstr, ""); break;
        case HandlerRowsCols:            strcpy(hcmdstr, ""); break;
        case HandlerOrLoc:               strcpy(hcmdstr, ""); break;
        case HandlerRotation:            strcpy(hcmdstr, ""); break;
        case HandlerStripID:             strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case Tesec_4380_RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE retract"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE contact"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        case HandlerXY:                  strcpy(hcmdstr, "CG"); break;
        case HandlerXYoffset:            strcpy(hcmdstr, "CZ offsets?"); break;
        case HandlerRowsCols:            strcpy(hcmdstr, "CZ maxrowscols?"); break;
        case HandlerOrLoc:               strcpy(hcmdstr, "CZ originlocation?"); break;
        case HandlerRotation:            strcpy(hcmdstr, "CZ orientation?"); break;
        case HandlerStripID:             strcpy(hcmdstr, "CU"); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case Tesec_4170_RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE retract"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE contact"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        case HandlerXY:                  strcpy(hcmdstr, "CG"); break;
        case HandlerXYoffset:            strcpy(hcmdstr, "CZ offsets?"); break;
        case HandlerRowsCols:            strcpy(hcmdstr, "CZ maxrowscols?"); break;
        case HandlerOrLoc:               strcpy(hcmdstr, "CZ originlocation?"); break;
        case HandlerRotation:            strcpy(hcmdstr, "CZ orientation?"); break;
        case HandlerStripID:             strcpy(hcmdstr, "CU"); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case MultiTest9308_RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CAS"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CVC"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    HandlerQuery("CN", enabledsites);
                                         if (strlen(enabledsites) > 0)
                                         {
                                           sprintf(hcmdstr, "AQD%s", enabledsites);
                                         }
                                         else
                                         {
                                           strcpy(hcmdstr, "");
                                         }
                                         break;
        case HandlerEnableContactor:     if(strlen(enabledsites) > 0)
                                         {
                                           sprintf(hcmdstr, "AQE%s", enabledsites);
                                         }
                                         else
                                         {
                                           strcpy(hcmdstr, "");
                                         }
                                         break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "ASTC3,0,0,0"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "ASTC0,0,0,0"); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case MultiTest9918_RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CAS"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CVC"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    HandlerQuery("CN", enabledsites);
                                         if (strlen(enabledsites) > 0)
                                         {
                                           sprintf(hcmdstr, "AQD%s", enabledsites);
                                         }
                                         else
                                         {
                                           strcpy(hcmdstr, "");
                                         }
                                         break;
        case HandlerEnableContactor:     if(strlen(enabledsites) > 0)
                                         {
                                           sprintf(hcmdstr, "AQE%s", enabledsites);
                                         }
                                         else
                                         {
                                           strcpy(hcmdstr, "");
                                         }
                                         break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "ASTC3,0,0,0"); break;
        default:                         strcpy(hcmdstr, "ASTC0,0,0,0"); break;
      }
      break;
    case Yokogawa_LT935_RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case Yokogawa_LT9730_RS232:
    case Yokogawa_LT9900_RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "AE red light on"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "AE red light off"); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case Aetrium_55V8_RS232:
    case Aetrium_55V16_RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "AE red light on"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "AE red light off"); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case Yokogawa_HS2040_RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, "CZ chuckid?"); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case Advantest_LH4_RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, "CZ chuckid?"); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "AE red light on"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "AE red light off"); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case EvaluationHandler:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case EG2001RS232:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case TSKAPM90:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case EG4080:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case EGMSP:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case IPSTIJ:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case TSKActiveController:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case EG2001ActiveController:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    case EG4080ActiveController: 
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      break;
    default:
      switch(hcmd)
      {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
      }
      LogMsg("Handler type %s is an UNKNOWN Handler type. HELP!", HandlerTypeStr);
      break;
  }
  return hcmdstr;
}

void TIHandler::BuildChuckIDList(TIHandlerType htype, char* hstr, char chuckidlist[ev_MaxSite+1][20])
{
  char   response[HANDLERSTRSIZE];
  char*  HeadNumber;
  char*  ChuckID;
  char*  DefaultHeadNumber = "0";
  char   ckid[10]  = "";
  char*  idptr;
  int    site = 1;

  switch (htype)
  {
    case DeltaEdgeRS232:
    case DeltaMatrixRS232:
    case Advantest_LH4_RS232:
    case Rasco_SO3000_RS232:
    case Tesec_4380_RS232:
    case Rasco_SO2000_RS232:
    case Tesec_4170_RS232:
    case DeltaSummitRS232:
        site = 1;
        idptr = strtok(hstr, ";,");
        while ((idptr != NULL)  && (site <= num_loaded_sites))      // This will loop through all the returned ChuckIDs and 
        {                                                           // put the chuckID into the next populated site position
          if (full_sites[site])                                     // NOTE: This assumes CZ chuckid? returns the chucks in the 
          {                                                         //       order of logical, populated sites. That is, if 
            strcpy(chuckidlist[site], idptr);                       //       CE returns 1,2,3,4 then CZ chuckid? will return 
            idptr = strtok(NULL, ";,");                             //       the chuckid for site 1,2,3,4. Unpopulated sites
          }                                                         //       will also get an unpopulated (missing) chuckid string
          else
          {
            strcpy(chuckidlist[site], "NOCHUCKID");                 // Copy error value, just in case something is wrong
          }
          site++;
        }
        break;

    case Yokogawa_HS2040_RS232:
        site = 1;
        while (!(sitemapinit))
        {
          HandlerQuery("CZ sitemap?", response);
          idptr = strtok(response, " ");

          if (idptr != NULL)
          {
            strncpy(sitemap[site],idptr,sizeof(sitemap[site])-1);
          }
          site++;
          for(site ; site <= max_handler_site; site++)
          {
            idptr = strtok(NULL, " ");                               // HS2040 uses blank delimiters in site list
            if (idptr)
            {
              strncpy(sitemap[site],idptr,sizeof(sitemap[site])-1);
            }
            else
            {
              strncpy(sitemap[site],"1",sizeof(sitemap[site])-1);
            }
          }
          sitemapinit = TRUE;
        }
        HeadNumber = strtok(hstr, ",.");
        if (HeadNumber == NULL) { HeadNumber = DefaultHeadNumber; }
        site = 1;
        while  (site <= num_loaded_sites)                                                 
        {                                                                                
          if (full_sites[site])                                                         
          {                                                                            
            if (num_loaded_sites <= 2 )
            {
              strcpy(ckid, "2");
            }
            else
            {
              if (atoi(sitemap[site]) > 2 )
              {
                strcpy(ckid, "2");
              }
              else
              {
              strcpy(ckid, "1");
              }
            }
            sprintf(chuckidlist[site],"%s.%s",HeadNumber,ckid);
          }
          else
          {
            strcpy(chuckidlist[site], "NOCHUCKID");                 // Copy error value, just in case something is wrong
          }
          site++;
        }

        break;


    case DeltaCastleRS232:
    case DeltaFlexRS232:
    case DeltaRFSRS232:
    case Delta1688RS232:
        for (site=1; site<=num_loaded_sites; site++)
        {
          if (full_sites[site])                                     // NOTE: This assumes CZ chuckid? returns a single ChuckID
          {                                                         //       that applies to all sites
            strcpy(chuckidlist[site], hstr);
          }                                                      
          else
          {
            strcpy(chuckidlist[site], "NOCHUCKID");                 // Copy error value, just in case something is wrong
          }
        }
        break;

    case KuwanoRS232:
    case MultiTest9918_RS232:
    case Yokogawa_LT9730_RS232:
    case Yokogawa_LT9900_RS232:
    case Aetrium_55V8_RS232:
    case Aetrium_55V16_RS232:
    case SymTek7936:
    case SymTekKP:
    case HandTest:
    case MultiTestRS232:
    case SymTekKPRS232:
    case MultiTest9308_RS232:
    case Yokogawa_LT935_RS232:
    case Pentamaster_PM60_RS232:
    case EvaluationHandler:
    case EG2001RS232:
    case TSKAPM90:
    case EG4080:
    case EGMSP:
    case IPSTIJ:
    case TSKActiveController:
    case EG2001ActiveController:
    case EG4080ActiveController:
    default:
        for (site=1; site<=num_loaded_sites; site++)
        {
          if (full_sites[site])                                     // NOTE: This assumes CZ chuckid? returns a single ChuckID
          {
            strcpy(chuckidlist[site], "");                          // Copy empty value for handlers without ChuckID
          }
        }
        break;
  }
    
}

/*****************************************************************************
* *** CheckForUnitsReadyP849 ***
*
*  DESCRIPTION:
*    Polls the handler with "CE"
*    Returns false if SendAndRecv error
*    Returns true is valid characters
*    Handles potential handler-specific idiosyncracies
*****************************************************************************/
boolean TIHandler::CheckForUnitsReadyP849()
{
  boolean rtnstat;
  if (HandlerType != DeltaSummitRS232)
  {
    if (P849.GetRecvLen() == 0)
    {
       rtnstat = FALSE;                   // Empty string, so no units
    }
    else
    {
       rtnstat = TRUE;                    // NonEmpty string, there are units ready
    }
  }
  else                                    // For Summit handler, a 0 response is no units
  {
    if (atoi(P849.GetRecvMsg()) == 0)
    {
       rtnstat = FALSE;
    }
    else
    {
       rtnstat = TRUE;
    }
  }
  return rtnstat;
}

