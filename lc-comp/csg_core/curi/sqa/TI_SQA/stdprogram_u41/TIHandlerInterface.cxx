 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIHandlerInterface.cxx                
        VERSION NO.     : 1.308
        FILE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 07/20/12 19:39:55
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIHandlerInterface.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIHandlerInterface.cxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/10/00    First releae of TIHandlerInterface   ***/
/***  dm    1.2     10/15/00    Debug simulator interface            ***/
/***  dvo   1.3     10/15/00    Change BuildFileNameString           ***/
/***  dvo   1.4     12/17/00    Move BuildFileNameString to TIFileIO ***/
/***  dvo   1.5     01/16/01    Implement HandlerQuery, HandlerSet   ***/
/***  dvo   1.6     01/16/01    Delete TIHandlerWait (it's the EIM)  ***/
/***                            and HandlerReprobeParallel           ***/
/***  dvo   1.7     01/16/01    Comment out HandlerCheckTempSetPoint ***/
/***                            for now                              ***/
/***  dvo   1.8     01/19/01    Major cleanup, eliminate several     ***/
/***                            unneeded functions (all HandlerInfo  ***/
/***                            and P849-related); fix several       ***/
/***                            functions to compile                 ***/
/***  dvo   1.9     02/04/01    Debug of several handler functions   ***/
/***  dvo   1.10    03/14/01    Get ParseDeltaYieldString working    ***/
/***  dvo   1.11    03/14/01    Remove BuildHandlerBinMap            ***/
/***  dvo   1.12    03/14/01    More debug of ParseDeltaYieldString  ***/
/***  dvo   1.13    03/16/01    Check for empty yield string with    ***/
/***                            atoi instead of strlen to deal with  ***/
/***                            handlers that returns blanks in str  ***/
/***  dvo   1.14    06/14/01    Add DeltaSummit                      ***/
/***  dvo   1.15    08/03/01    Add case to HandlerQuery/HandlerSet  ***/
/***                            to allow use of QTerm for HandTest   ***/
/***  dvo   1.16    08/19/01    Add HandlerTimedOut; Change arg of   ***/
/***                            HandlerGetJamNumber to char*         ***/
/***  dvo   1.17    08/19/01    Fix HandlerSet commands that stop    ***/
/***                            and start polling in HandlerTimedOut ***/
/***  dvo   1.18    08/19/01    Use new @SWP/@SWT to start/stop poll ***/
/***                            loop for HandlerStop management      ***/
/***  dvo   1.19    08/19/01    Use handlerpolling to manage when to ***/
/***                            use @SWP/@SWT to turn off/on polling ***/
/***  dvo   1.20    08/19/01    Eliminate handlerpolling and SWP/SWT ***/
/***  dvo   1.21    09/08/01    Add HandlerGetTotalTested and        ***/
/***                            HandlerGetHardBin                    ***/
/***  dvo   1.22    09/25/01    Init HandlerQuery result to NULL     ***/
/***  dvo   1.23    10/11/01    Some fixes to HandlerHasParts        ***/
/***  dvo   1.24    10/22/01    Replace LT833 with YokogawaHS2000    ***/
/***  dvo   1.25    11/25/01    Add HandlerBinCompareTester, not     ***/
/***                            debugged yet                         ***/
/***  dvo   1.26    12/31/01    Add HandlerInitialSetups             ***/
/***  dvo   1.27    02/05/02    Control buffer size in HandlerQuery  ***/
/***  dvo   1.28    05/10/02    Change handler start wait to 500ms   ***/
/***  dvo   1.29    05/20/02    Remove commented out debug statements***/
/***                            and change HandlerCheckGuard commands***/
/***                            to compare for <=                    ***/
/***  dvo   1.30    05/21/02    Initialize all inquiry strings to    ***/
/***                            NULL; Make inquiry checks based on   ***/
/***                            strlen to fix 1688                   ***/
/***  dvo   1.31    05/27/02    Fix HandlerCheckEmpty command        ***/
/***  dvo   1.32    06/13/02    Add clearStatus before all Program-> ***/
/***                            calls; Debug HandlerBinCompareTester ***/
/***  dvo   1.33    06/16/02    Deleted empty HandlerGetTotalTested  ***/
/***                            and HandlerGetHardBin, equivalent    ***/
/***                            routines were added to UserInterface ***/
/***  dvo   1.34    06/24/02    Change all "output" to "fprintf" to  ***/
/***                            eliminate buffering problem;         ***/
/***                            Implement Autoreprobe code; Fix      ***/
/***                            routines where first char of char*   ***/
/***                            array was assumed 1, not 0 (Pascal   ***/
/***                            translation error); Implement        ***/
/***                            HandlerInsert and HandlerRetract;    ***/
/***  dvo   1.35    07/27/02    Fix update of TIHandlerSWRev         ***/
/***  dvo   1.36    07/27/02    Add output when Handler init complete***/
/***  dvo   1.37    09/02/02    Add HandlerCheckSPCJamFail and       ***/
/***                            HandlerTimedOut                      ***/
/***  dvo   1.38    09/11/02    Fix HandlerBinCompareTester to use   ***/
/***                            GetTotalHardBin                      ***/
/***  dvo   1.39    10/31/02    Remove include of SPCglobal.hxx      ***/
/***  wbb   1.40    11/28/02    Fix HandlerJam code                  ***/
/***  wbb   1.41    12/11/02    remove Count from HandlerTimedOut    ***/
/***  dvo   1.42    01/03/03    Fix CastleSummit Handler ID code     ***/
/***  wbb   1.43    01/05/03    Fix Output jam setting for Flex.     ***/
/***                            NULL initialize some variables       ***/
/***  dvo   1.44    01/21/03    Fix sizes of some handlerstr vas     ***/
/***  dvo   1.45    01/22/03    Add GetTotalHardBinArray and use a   ***/
/***                            constant for MAXHANDLERBIN           ***/
/***  dvo   1.46    01/22/03    Add code for tracking HandlerEvents  ***/
/***                            to allow multiple Timeout events     ***/
/***                            during a Timeout                     ***/
/***  dvo   1.47    02/12/03    Fix comment in OEE output for Core   ***/
/***                            jams, HandlerJamCheckSPC return value***/
/***                            fix for failing condition            ***/
/***  dvo   1.48    02/27/03    Log string from handler in Timeout   ***/
/***  dvo   1.49    05/28/03    Use AskStrTimed for SPCRule Fails    ***/
/***  wbb   1.50    06/20/03    Fix summit commands for testspc      ***/
/***  wbb   1.51    07/22/03    Fix summit temperature command       ***/
/***  dvo   1.52    09/08/03    Fix return value in HandlerJamOutput ***/
/***  wbb   1.53    09/08/03    Summit empty is not checked for now  ***/
/***  wbb   1.54    09/08/03    Remove Summit Temperature checks     ***/
/***  dvo   1.55    09/09/03    Add HandlerReadTempSetPoint          ***/
/***  dvo   1.56    09/14/03    Add logstopstart to HandlerTimedOut  ***/
/***  dvo   1.57    09/15/03    Fix comments for HeartBeat events    ***/
/***  dvo   1.58    09/23/03    Modify handler "new reason" and      ***/
/***                            "heartbeat" code to ensure no out of ***/
/***                            sequence events from EIM interspersed***/
/***  dvo   1.59    12/14/03    Add support for Yokogawa_HS2040_RS232***/
/***                                                                 ***/
/***  dvo   1.60    12/22/03    Correct order of logging HandlerStop,***/
/***                            HandlerStart during Handler Jams     ***/
/***  dvo   1.61    01/05/04    Prevent out-of-order handler timeout ***/
/***                            codes                                ***/
/***  dvo   1.62    01/23/04    Return FALSE from HandlerRetract in  ***/
/***                            simulation and for Summit handler to ***/
/***                            prevent midlot hangs; Change output  ***/
/***                            from HandlerHasParts                 ***/
/***  msh   1.63    02/16/04    Include UserInterfaceUtilities.hxx.  ***/
/***                            Fixes for unused variables.          ***/
/***                            Eliminate redundant (and troublesome)***/
/***                            strcpy and (the terrible) strncpy.   ***/
/***                            HandlerJamCoreModule: fix potential  ***/
/***                            SEGV due to uninitialized jamcodes   ***/
/***                            for unlisted handlers.               ***/
/***                            Fix declaration of HandlerSet,       ***/
/***                            HandlerJamCoreModule, HandlerQuery:  ***/
/***                            const char* for argument.            ***/
/***                            HandlerCheckActualTemp was reporting ***/
/***                            zone 1 value for multiple zones.     ***/
/***                            Fix HandlerGetTotalPartsTested       ***/
/***                            potential SEGV due to strncpy.       ***/
/***                            Fix returns of HandlerOpUnimplemented***/
/***                            as an int (it is boolean so using it ***/
/***                            as an int can cause future problems);***/
/***                            not all have been fixed.             ***/
/***  dvo   1.64    02/20/04    Get a default handlerstatusstr for   ***/
/***                            OEE log of the string value of OEE   ***/
/***                            code in HandlerTimedOut              ***/
/***  dvo   1.65    02/26/04    Change replystr to char* in GetStatus***/
/***                            and delete HandlerQuery debug msg    ***/
/***  wbb   1.66    02/27/04    Update Summit handler for TestSPC    ***/
/***  wbb   1.67    03/05/04    comment out soaktime for Summit      ***/
/***  wbb   1.68    03/05/04    Return expected soaktime for Summit  ***/
/***  dvo   1.69    03/07/04    Took out "inquiry=" in HandlerQuery  ***/
/***  dvo   1.70    03/07/04    Clean up tabs for alignment          ***/
/***  wbb   1.71    03/09/04    turn off AutoReprobe check and       ***/
/***                            SoakTime check for Summit..temporary ***/
/***  dvo   1.72    03/14/04    Support for HandTest in HandlerSet   ***/
/***                            and HandlerQuery; Prevent Handler    ***/
/***                            comm attempt before Tester EVXA ready***/
/***  wbb   1.73    03/16/04    change strchr to strpbrk             ***/
/***  dvo   1.74    03/17/04    Cleanup of HandlerHasParts           ***/
/***  wbb   1.75    03/27/04    adjust the logic in HandlerHasParts  ***/
/***  wbb   1.76    04/07/04    add DeltaEdge, YokogawaHS040RS232    ***/
/***                            add HandlerHasNoParts, fix           ***/
/***                            HandlerTimedOut to capture jams      ***/
/***  dvo   1.77    04/09/04    Add HandlerSendTestWarePMessage      ***/
/***  dvo   1.78    04/12/04    Add support for detecting and saving ***/
/***                            P messages sent before TIHandler EIM ***/
/***                            is up, and sending later             ***/
/***  wbb   1.79    04/17/04    fix Summit bin parsing               ***/
/***  wbb   1.80    04/25/04    remove some debug prints             ***/
/***  dvo   1.81    04/25/04    Change HandlerSendTestWarePMessage   ***/
/***                            arg list to support TAG part of msg  ***/
/***  dvo   1.82    04/30/04    Add line to log handler stop reason  ***/
/***                            which was somehow missing            ***/
/***  dvo   1.83    05/01/04    Increase HANDLERSTRINGSIZE to 1024;  ***/
/***                            Combine ParseDeltaSummitYieldString  ***/
/***                            into ParseDeltaYieldString; Fix crash***/
/***                            on corrupt yield strings             ***/
/***  wbb   1.84    05/02/04    Put back '_' for Yokogawa            ***/
/***                            Fix parsing for PMessage             ***/
/***  dvo   1.85    05/02/04    Fix HandlerSet HandTest to not expect***/
/***                            response from EIM                    ***/
/***  dvo   1.86    05/05/04    Use SetEnvisionParam instead of      ***/
/***                            setExpression                        ***/
/***  wbb   1.87    05/05/04    Fix syntax error for TITesterType    ***/
/***  dvo   1.88    05/09/04    Correct code to send PMessages; Use  ***/
/***                            improved SendEnvisionParam           ***/
/***  dvo   1.89    05/11/04    Use full variable names for          ***/
/***                            SetEnvisionParam                     ***/
/***  dvo   1.90    06/24/04    Correct events, date/time of events  ***/
/***                            in HandlerTimedOut function          ***/
/***  dvo   1.91    06/29/04    Fix TesterProfile output for Core and***/
/***                            Output SPC Jam fails                 ***/
/***  wbb   1.92    07/16/04    Add Edge to HandlerQuery/Set         ***/
/***  wbb   1.93    07/21/04    Loop 5 times for HandlerTemp         ***/
/***                            Add Multitest9918,Multitest9308      ***/
/***                            break if we receive NULL from handler***/
/***                            for status response.                 ***/
/***  dvo   1.94    08/11/04    Check send ExtIntfCommand for OK     ***/
/***                            before using getExtIntfData          ***/
/***  dvo   1.95    08/20/04    Set HandlerInitializationComplete    ***/
/***  dvo   1.96    08/28/04    Change "CHL" loop to look for EIM    ***/
/***                            startup issues                       ***/
/***  dvo   1.97    08/30/04    Avoid wait for EIM start in simulator***/
/***  dvo   1.98    09/03/04    add EVXA_ChkError to all tester IOs  ***/
/***  dvo   1.99    09/08/04    Log actual handler status response in***/
/***                            handler timeout OEE message; Fix use ***/
/***                            of a returned local string in        ***/
/***                            HandlerGetHandlerStatus              ***/
/***  dvo   1.100   09/17/04    Correct return string in routine     ***/
/***                            HandlerGetHandlerStatus              ***/
/***  dvo   1.101   09/19/04    Add check for temp controller on Edge***/
/***                            in HandlerCheckTempEnabled           ***/
/***  dvo   1.102   10/07/04    Add core jam 122 for RFS handler     ***/
/***  dvo   1.103   10/24/04    Add missing MultiTest9918_RS232 cases***/
/***  dvo   1.104   12/09/04    Fix HandlerBinCompareTester for      ***/
/***                            Summit handler                       ***/
/***  dvo   1.105   12/21/04    Fix output of HandlerBinCompareTester***/
/***  dvo   1.106   01/10/05    Correct Summit status codes decoder  ***/
/***  dvo   1.107   01/12/05    Correct alignment of some code       ***/
/***  dvo   1.108   01/13/05    Use StartPollingForStdprogram to     ***/
/***                            restart polling                      ***/
/***  dvo   1.109   01/13/05    Set Castle status bit 12 to DOOR_OPEN***/
/***  dvo   1.110   01/13/05    Set Castle status bits:              ***/
/***                                13 : HANDLER_OUTPUT_FULL         ***/
/***                                 1 : HANDLER_JAM                 ***/
/***                                 5 : HANDLER_DIAGNOSTICS         ***/
/***                                 6 : HANDLER_JAM                 ***/
/***  dvo   1.111   01/19/05    Reimplement Summit status code fix   ***/
/***  dvo   1.112   01/25/05    Set Edge status bit 12 to DOOR_OPEN  ***/
/***  dvo   1.113   01/02/05    Update YOKOGAWA status codes         ***/
/***  dvo   1.114   02/21/05    Update Castle status codes           ***/
/***  dvo   1.115   02/27/05    Add immediate mode to function       ***/
/***                            HandlerSendTestWarePMessage          ***/
/***  dvo   1.116   02/12/05    Add bit 12 to HS2040 as HANDLER_EMPTY***/
/***  dvo   1.117   07/07/05    Add HandlerGetPackageDimension       ***/
/***  dvo   1.118   07/08/05    Set HandlerCheckHigh/LowGuard back to***/
/***                            validating guardband exactly equal to***/
/***                            limit, supported by change to support***/
/***                            guardband from site_config file      ***/
/***  dvo   1.119   07/19/05    Change Summit temp guardband command ***/
/***  dvo   1.120   07/31/05    Changes to support the new (Critical ***/
/***                            Jam / Door / ProductionMenu) based   ***/
/***                            TestSPC Jam rule implementation      ***/
/***  dvo   1.121   08/08/05    Add HandlerUpdateID, so we can update***/
/***                            Handler ID every new lot             ***/
/***  dvo   1.122   08/08/05    Correct Edge Core jam list           ***/
/***  dvo   1.123   08/08/05    Correct all HandlerStatus returns to ***/
/***                            match updated HandlerStatusBits list ***/
/***  dvo   1.124   08/08/05    Change calculations in routine       ***/
/***                            HandlerGetPackageDimension           ***/
/***  dvo   1.125   08/13/05    Eliminate jam number global variables***/
/***                            that caused downstream SPC fails     ***/
/***  dvo   1.126   08/13/05    Add type of SPC Jam fail to profile  ***/
/***  dvo   1.127   08/17/05    Move Castle jame 5.14 and Edge jams  ***/
/***                            4.58, 8.34, 8.35 off of CRIT jam list***/
/***  dvo   1.128   09/09/05    Remove Edge jams 4.46, 4.55 from CRIT***/
/***                            and DOOR_OPEN list; Castle jams 3.47,***/
/***                            3.49, 5.04, 6.01, 6.73, 6.74, 3.06,  ***/
/***                            3.07, 3.13, 3.14, 3.21, 3.22, 3.24,  ***/
/***                            3.25, 4.04, 4.05, 4.06, 4.07 from the***/
/***                            DOOR_OPEN list                       ***/
/***  dvo   1.129   09/19/05    Remove Edge jam 4.48 from CRITICAL   ***/
/***                            and DOOR_OPEN list; Remove Castle    ***/
/***                            jams 3.72, 3.02, 3.03, 3.04, 3.05,   ***/
/***                            3.09, 3.16, 4.08, 4.09, 4.14, 6.15,  ***/
/***                            6.47 from DOOR_OPEN list             ***/
/***  dvo   1.130    09/19/05   Add EvaluationHandler                ***/
/***  wbb   1.131    10/12/05   Adjust Summit handler status byte    ***/
/***  wbb   1.132    10/12/05   Fix typo                             ***/
/***  wbb   1.133    11/21/05   Add site map support                 ***/
/***  dvo   1.134    11/21/05   Remove Edge jams 8.36, 8.37, 8.42,   ***/
/***                            8.43, 8,71 from Critical and Core    ***/
/***                            list; Remove Edge jams 4.49, 4.56    ***/
/***                            from Critical and Output list; Remove***/
/***                            Edge jams 4.28, 4.29 from critical   ***/
/***                            list; Add Edge jam 4.58 to Core list;***/
/***                            Add Castle jam 5.14 to Critical list;***/
/***                            Remove Castle jam 4.30 from Critical ***/
/***                            list; Remove Castle jams 5.30, 5.34, ***/
/***                            5.35 from Critical and Core list; Add***/
/***                            Castle jams 3.26, 3.28 to Output     ***/
/***                            list; Remove Castle jam 6.21 from    ***/
/***                            Output list                          ***/
/***  wbb   1.135    11/30/05   Clean up                             ***/
/***  dvo   1.136    12/01/05   HandlerGetHandlerStatus return new   ***/
/***                            HANDLER_HANGUP when no response      ***/
/***  wbb   1.137    01/10/06   Initialize variables for site Map    ***/
/***  dvo   1.138    01/17/06   Add HandlerCheckType                 ***/
/***  dvo   1.139    01/27/06   Correct HandlerCheckEmpty for Summit ***/
/***  dvo   1.140    02/16/06   Update HandlerGetHandlerStatus for CC***/
/***                            response for Edge AutoContactorClean ***/
/***  dvo   1.141    02/27/06   Add emptyOK argument to HandlerQuery ***/
/***                            to support check for empty responses ***/
/***                            and add the code to implement the    ***/
/***                            check, retry, and log empty responses***/
/***  dvo   1.142    03/04/06   Fix CZ status in HandlerCheckDoors,  ***/
/***                            it was missing the "?"               ***/
/***  dvo   1.143    03/04/06   Fix "CE" checks to handle response of***/
/***                            "0" or ""                            ***/
/***  dvo   1.144    03/07/06   Add handler strings to HandlerQuery  ***/
/***                            fail log                             ***/
/***  dvo   1.145    03/08/06   Change Summit CZ arp? and CZ n yield?***/
/***                            requests to allow for empty response ***/
/***  dvo   1.146    03/29/06   Add IsDutInSocketCE                  ***/
/***  dvo   1.147    03/29/06   Another CZ n yield? case for Summit  ***/
/***                            needed fix to allow empty response   ***/
/***  dvo   1.148    03/29/06   Update jam code lists for rev 1.6 of ***/
/***                            the jam code document                ***/
/***  dvo   1.149    03/31/06   Remove Flex Output jam 53763; Move   ***/
/***                            Flex critical jams 12801, 12802 to   ***/
/***                            Output Door Open jams                ***/
/***  dvo   1.150    04/01/06   Take UnknownProberStop out of OEE    ***/
/***                            data stream so SCC can work          ***/
/***  dvo   1.151    04/01/06   Move the P849 retries for empty      ***/
/***                            handler responses to EIM by using the***/
/***                            ExtIntfSendCommand responseNeeded int***/
/***                            to pass the additional requirement in***/
/***  dvo   1.152    04/02/06   Use spclogenable control to eliminate***/
/***                            redundant logs in HandlerBinCompare  ***/
/***  dvo   1.153    04/03/06   Correct hang on first attempt to use ***/
/***                            new ExtIntfSendCommand responseNeeded***/
/***  dvo   1.154    04/12/06   Correct HandlerGetHandlerStatus for  ***/
/***                            new "CC" (contactor clean) response  ***/
/***  dvo   1.155    04/19/06   Remove 4.18 and 4.19 from Edge door  ***/
/***                            open and critical lists              ***/
/***  dvo   1.156    04/24/06   Add short wait during Summit CZ yield***/
/***                            loop                                 ***/
/***  dvo   1.157    04/26/06   Add HANDLER_INITIALIZE and fix       ***/
/***                            CONTACTOR_CLEANING in GetStatus      ***/
/***  dvo   1.158    04/28/06   Add HandlerGetBinsForSort and        ***/
/***                            HandlerStartAutoRescreen             ***/
/***  dvo   1.159    04/28/06   Correct CZ startautoretest? query by ***/
/***                            adding missing CZ                    ***/
/***  dvo   1.160    04/29/06   Setup HandlerGetTotalPartsTested to  ***/
/***                            accept an argument whether it expects***/
/***                            0 parts (empty result from handler); ***/
/***                            After HandlerZeroBins clears bins,   ***/
/***                            set call to HandlerGetTotalParts to  ***/
/***                            expect 0 parts; GetTotalHardBinArray ***/
/***                            changed to return total parts tested;***/
/***                            HandlerBinCompareTester changed to   ***/
/***                            expect empty handler response for 0  ***/
/***                            tester count                         ***/
/***  dvo   1.161    05/12/06   Modify StartHandlerAutoRescreen to   ***/
/***                            run only if valid tray positions are ***/
/***                            returned from "CZ startautoretest?"  ***/
/***  dvo   1.162    05/19/06   Update for Linux                     ***/
/***  dvo   1.163    05/30/06   More updates for Linux               ***/
/***  dvo   1.164    05/31/06   Fix R14.2.1 crash problem            ***/
/***  dvo   1.165    06/19/06   Remove unneeded include of iostream.h***/
/***  dvo   1.166    06/27/06   Add support for Handler SiteMapCheck;***/
/***                            Correct HandlerHasNoParts routine    ***/
/***  dvo   1.167    06/27/06   Change HandlerCheckStandardSiteMap to***/
/***                            more generic HandlerCheckSiteMap,    ***/
/***                            which will either verify the Map     ***/
/***                            that passed SiteMapVerification is   ***/
/***                            unchanaged, or will verify fixed map ***/
/***                            hard coded in USP                    ***/
/***  dvo   1.168    08/20/06   Correct logic in HandlerHasNoParts   ***/
/***  dvo   1.169    09/19/06   Add SiteMapCheck capability for the  ***/
/***                            Yokogawa HS2040 handler type         ***/
/***  dvo   1.170    09/19/06   Use new global TINumLoadedSites      ***/
/***  dvo   1.171    10/04/06   Add new OEE status returns:          ***/
/***                              GONE_TO_RETEST_FULL_EVENT          ***/
/***                              HANDLER_LOADING_UNITS              ***/
/***                              HANDLER_SORTING_UNITS              ***/
/***                            for Edge and Castle handlers         ***/
/***  dvo   1.172    10/04/06   Add new OEE status returns:          ***/
/***                              HANDLER_AUTO_RESCREEN              ***/
/***                            for Edge handlers;                   ***/
/***                            Correct a few HS2040 events          ***/
/***  dvo   1.173    10/23/06   Add savedsitemap to HandlerGetSiteMap***/
/***  dvo   1.174    10/25/06   Add string to StopPollingForStdProg  ***/
/***  dvo   1.175    10/25/06   Use new HandlerJamCheckSPC boolean   ***/
/***                            return result to open new HandlerStop***/
/***                            testerprofile event                  ***/
/***  dvo   1.176    10/30/06   Change Stopped after SPC fail log to ***/
/***                            testerprofile to have current time   ***/
/***  dvo   1.177    11/21/06   Change HS2040 handler mismatch error ***/
/***                            message to HS2040 from Summit        ***/
/***  dvo   1.178    12/03/06   Correct HandlerStartAutoRescreen to  ***/
/***                            avoid the problem of nested strtok   ***/
/***                            in called fn HandlerGetBinsForSort   ***/
/***  dvo   1.179    12/10/06   Add HS2040 HANDLER_LOADING_UNITS and ***/
/***                            HANDLER_UNLOADING_UNITS              ***/
/***  dvo   1.180    01/12/07   Changes to support PopUpManager      ***/
/***  dvo   1.181    01/17/07   Correct HS2040 hard-coded sitemap    ***/
/***                            for single-site (xx1x)               ***/
/***  dvo   1.182    01/18/07   Set handlernumsites for HS2040 result***/
/***                            in HandlerGetEnabledSites; Add the   ***/
/***                            delete IntToAscii calls needed to    ***/
/***                            avoid memory leak in using itoa      ***/
/***  dvo   1.183    01/19/07   Add HandlerAutoZ; Do not check hard  ***/
/***                            code site map settings for singlesite***/
/***  dvo   1.184    01/20/07   Add testinprogress to HandlerJam     ***/
/***                            Module calls to prevent polling start***/
/***                            in ProductionMenu                    ***/
/***  dvo   1.185    01/22/07   Initialize numloadedsites for Edge   ***/
/***                            in HandlerCheckSiteMap               ***/
/***  dvo   1.186    02/03/07   Complete testinprogress fix started  ***/
/***                            in 1.184                             ***/
/***  dvo   1.187    02/23/07   Remove "Unknown Handler Stop" from   ***/
/***                            HandTest if PopUpManager is running  ***/
/***  dvo   1.188    03/10/07   Add AutoRetest for Castle            ***/
/***  dvo   1.189    03/22/07   Change default SiteMap string to     ***/
/***                            "NO SITEMAP"                         ***/
/***  dvo   1.190    04/15/07   Enable SiteMapVerificaton for Edge   ***/
/***  dvo   1.191    04/17/07   Change Temp Check to check all zones ***/
/***                            on multizone handlers                ***/
/***  dvo   1.192    04/18/07   Modify HandlerCheckSiteMap to        ***/
/***                            compare to saved SiteMap whenever    ***/
/***                            SiteMapCheckInitialize has been      ***/
/***                            completed and program is multisite   ***/
/***  dvo   1.193    04/19/07   Change comment in HandlerTimeout and ***/
/***                            HandlerJam OEE events                ***/
/***  dvo   1.194    04/19/07   Add testerprofile events for Handler ***/
/***                            AutoZ                                ***/
/***  dvo   1.195    04/20/07   Add Yokogawa HS2040 trisite to       ***/
/***                            HandlerCheckSiteMap                  ***/
/***  dvo   1.196    04/20/07   Fix problem of appended strings with ***/
/***                            << argument by resetting strings when***/
/***                            needed                               ***/
/***  dvo   1.197    04/20/07   Use new @SPC after a Jam SPC fail    ***/
/***                            to get correct TesterProfile data    ***/
/***  dvo   1.198    05/02/07   Debug Castle AutoRescreen            ***/
/***  dvo   1.199    05/12/07   Correct JAM lists to match current   ***/
/***                            documented fail jams                 ***/
/***  dvo   1.200    05/16/07   Retry in case of bad jam ID returned ***/
/***  dvo   1.201    05/31/07   Return FALSE for Castle handler in   ***/
/***                            HandlerStartAutoRescreen if no bins  ***/
/***                            are set for rescreen; Add Castle     ***/
/***                            HANDLER_AUTO_RESCREEN status bit     ***/
/***  dvo   1.202    05/31/07   Provide graceful exit after repeated ***/
/***                            attempts to initialize handler comm  ***/
/***  dvo   1.203    06/21/07   Check both doors on Edge and Castle  ***/
/***                            in HandlerCheckDoors                 ***/
/***  dvo   1.204    07/08/07   Move HS2040 jam 264 to DoorOpen      ***/
/***  dvo   1.205    07/12/07   Remove extraneous AutoRescreen debug ***/
/***                            message                              ***/
/***  dvo   1.206    07/12/07   Add HandlerDownloadJamStatistics     ***/
/***  dvo   1.207    08/04/07   Summit status bit 4 is HANDLER_OK (it***/
/***                            really means the handler is trying to***/
/***                            test units)                          ***/
/***  dvo   1.208    08/18/07   Fix edit bug that caused compile err ***/
/***  dvo   1.209    08/20/07   Changes to support HS2040 fix to     ***/
/***                            wait for unit in socket before       ***/
/***                            resetting the intocontactor value    ***/
/***  dvo   1.210    08/28/07   Add WARNING to operator if Auto      ***/
/***                            Rescreen does not start              ***/
/***  dvo   1.211    09/03/07   Add Castle check for HandlerEmpty bit***/
/***                            after starting AutoRescreen to see if***/
/***                            it started, notify operator if not   ***/
/***  dvo   1.212    09/03/07   Reverse 0/1 values for intocontactor ***/
/***                            on Summit to match new Summit s/w rel***/
/***  dvo   1.213    10/02/07   Change default return to prompt to   ***/
/***                            retry Handler setup to TRUE          ***/
/***  dvo   1.214    10/03/07   Do HandlerSetIntocontactor on HS2040 ***/
/***                            for HandlerInsertAllDevices only if  ***/
/***                            program load is complete             ***/
/***  dvo   1.215    10/12/07   Add Jams 4.41 and 4.49 to the Edge   ***/
/***                            handler Ouput and Critical list      ***/
/***  dvo   1.216    11/07/07   Fix bug in HandlerBinCompareTester   ***/
/***                            that caused midlot checks not to     ***/
/***                            check counts; Change CE to ^CE to    ***/
/***                            prevent CA/CV                        ***/
/***  dvo   1.217    11/08/07   Add HS2040 to HandlerGetPackageDim   ***/
/***  dvo   1.218    11/08/07   If HandlerBinCompareTester totals do ***/
/***                            not match, retry one time            ***/
/***  dvo   1.219    11/23/07   Remove RFS jams 41, 42, 43, 44, 45,  ***/
/***                            46, 47, 48 from RFS OUTPUT list;     ***/
/***                            Remove extra jam 264 from HS2040     ***/
/***                            OUTPUT list                          ***/
/***  dvo   1.220    12/27/07   Check guardband in all zones on Edge ***/
/***                            and Castle handlers                  ***/
/***  dvo   1.221    02/21/08   Add status bits 18, 19, 20 for Delta ***/
/***                            Castle and Edge; Add bit 6 for HS2040***/
/***  dvo   1.222    04/06/08   Add PKG, Xd, Yd, TEMP, and JAM to    ***/
/***                            testerprofile output; Add Aetrium,   ***/
/***                            Matrix, LH4, LT9730 handler types    ***/
/***  dvo   1.223    04/14/08   Complete code to parse multiple-jam  ***/
/***                            jamlists                             ***/
/***  dvo   1.224    05/02/08   Fix Castle AutoRescreen code to use  ***/
/***                            CZ matrixcategory? correctly         ***/
/***  dvo   1.225    05/05/08   Add LH4, Matrix, Aetrium jam codes;  ***/
/***                            Add HandlerLotStart function; Add    ***/
/***                            support to do "AE endlot 0" for      ***/
/***                            Aetrium in HandlerCheckEmpty         ***/
/***  dvo   1.226    05/05/08   Fix Linux compile bug using zstr     ***/
/***                            TISMS370Lot                          ***/
/***  dvo   1.227    05/06/08   Add empty string to end Aetrium      ***/
/***                            critical jam list                    ***/
/***  dvo   1.228    05/06/08   Correct ParseDeltaYieldString to     ***/
/***                            handle new handler types             ***/
/***  dvo   1.229    05/06/08   Add handler-specific delay after     ***/
/***                            "AE total yield 0" before reading    ***/
/***                            bin counts back                      ***/
/***  dvo   1.230    05/23/08   Modify format of Castle jams x.0y to ***/
/***                            be x.y; Add 4.1 to Castle critical   ***/
/***                            and output jam lists                 ***/
/***  dvo   1.231    05/23/08   TIPI HS2040 jam changes from 2/17/08;***/
/***                            Edge 5.48, 5.71 to critical, Edge    ***/
/***                            5.70 off of critical and door open,  ***/
/***                            Edge 7.18 & 7.19 off door open       ***/
/***  dvo   1.232    05/23/08   Modify format of Edge jams x.0y to   ***/
/***                            be x.y                               ***/
/***  dvo   1.233    05/23/08   Enable SiteMapCheck on LH4, Matrix   ***/
/***  dvo   1.232    05/23/08   Modify format of Matrix jams x.0y to ***/
/***                            be x.y                               ***/
/***  dvo   1.233    05/23/08   Enable HandlerCommLog from SiteConfig***/
/***  dvo   1.234    05/23/08   Correct category and matrixcategory  ***/
/***                            code for Castle handler              ***/
/***  dvo   1.235    05/14/08   Fixes for Matrix and LH4 Site Map    ***/
/***                            Verification                         ***/
/***  dvo   1.236    05/29/08   Correct category and matrixcategory  ***/
/***                            code for Castle handler              ***/
/***  dvo   1.237    05/16/08   Fix Matrix and LH4 to GetPackageDim  ***/
/***  dvo   1.238    06/16/08   Fix Matrix and LH4 to GetPackageDim  ***/
/***  wbb   1.239    09/09/08   Add critical jams for DeltaSummit    ***/
/***  wbb   1.240    09/10/08   Adjust critical jams for DeltaSummit ***/
/***  dvo   1.241    10/14/08   Add AutoRescreen and AutoZ for LH4   ***/
/***                            and fix Matrix AutoRescreen          ***/
/***  dvo   1.242    10/19/08   Add HandlerCheckAnySPCJam to use to  ***/
/***                            give operator a chance to abort entry***/
/***                            to OperatorMenu                      ***/
/***  wbb   1.243    10/19/08   Update Summit jam lists              ***/
/***  dvo   1.244    11/24/08   Add GetCastlePlatformForBin and use  ***/
/***                            to map Bin to Platform to fix bug in ***/
/***                            HandlerGetBinsForSort                ***/
/***  dvo   1.245    11/24/08   Rearrange HandlerGetBinsForSort code ***/
/***                            to make it more efficient            ***/
/***  dvo   1.246    12/28/08   Correct HandlerGetEnabledSites for   ***/
/***                            HS2040 handler                       ***/
/***  dvo   1.247    01/16/09   Add HandlerCheckSiteMapEarlyExit     ***/
/***  dvo   1.248    02/11/09   Change HandlerSetSiteMapVerifyMode   ***/
/***                            to check status and return TRUE/FALSE***/
/***                            result based on success of setting   ***/
/***                            SVC mode                             ***/
/***  dvo   1.249    02/11/09   Add HandlerClearSiteMapVerifyMode;   ***/
/***                            Add explicit HandlerSet commands to  ***/
/***                            put EIM in SVC Enable/Disable mode   ***/
/***  dvo   1.250    02/17/09   Remove strcat of SVCNUM that made    ***/
/***                            HandlerClearSiteMapVerifyMode fail to***/
/***                            return handler to non-SVC mode       ***/
/***  dvo   1.251    02/26/08   Fixes for LH4 AutoRescreen           ***/
/***  dvo   1.252    03/04/09   Add Castle critical jam 4.24         ***/
/***  dvo   1.253    03/15/09   Add ROLLOVER function to WriteTIFile ***/
/***  dvo   1.254    03/26/09   Add Castle critical jam 4.48; Promote***/
/***                            Castle jams 3.34, 3.61, 3.62, 3.63,  ***/
/***                            3.64 to critial                      ***/
/***  dvo   1.255    04/05/09   Remove Castle critical jam 4.48 and  ***/
/***                            promote 3.48 to critical             ***/
/***  dvo   1.256    04/05/09   Add HandlerCheckSiteMapVerifyMode    ***/
/***  dvo   1.257    04/09/09   Switch from strcat to sprintf for    ***/
/***                            AE svc SVCNUM command                ***/
/***  dvo   1.258    04/22/09   Add Summit critical jams to CORE or  ***/
/***                            OUTPUT lists, also, because the code ***/
/***                            checks CORE and OUTPUT lists first   ***/
/***  dvo   1.259    04/22/09   Fix missing comma in SUMMIT jam list ***/
/***  dvo   1.260    04/23/09   Use static variable to remember SVC  ***/
/***                            mode instead of querying handler     ***/
/***  dvo   1.261    04/23/09   Update jam codes with version 3.1    ***/
/***  dvo   1.262    04/23/09   Do HandlerCheckSPC during Handler    ***/
/***                            Timeout heartbeats to avoid wrong    ***/
/***                            handler temperature setups; Move     ***/
/***                            LBID reading to during Heartbeats to ***/
/***                            avoid the overhead every 100 units   ***/
/***  dvo   1.263    04/24/09   Do not check SVC mode with "CZ svc?" ***/
/***                            on HS2040 which apparently does not  ***/
/***                            have that command                    ***/
/***  dvo   1.264    05/24/09   Put code in for HandlerRedLight      ***/
/***  dvo   1.265    08/10/09   Disable guardband checks at AMBIENT  ***/
/***  dvo   1.266    09/08/09   Add new Output Jams:                 ***/
/***                              Summit: 1003, 1004                 ***/
/***                              Edge:   4.55, 4.56, 8.42, 8.43     ***/
/***                            Add new Critical Jam:                ***/
/***                              RFS:    72                         ***/
/***  dvo   1.267    09/20/09   HandlerClearAutoRescreenCategories,  ***/
/***                            HandlerRestoreAutoRescreenCategories ***/
/***                            added; Send more explicit message    ***/
/***                            about unimplemented Handler commands ***/
/***                            to Error log file                    ***/
/***  dvo   1.268    09/22/09   Init HandlerPlatformsInitialized     ***/
/***  dvo   1.269    09/24/09   Correct sprintf formats in Clear and ***/
/***                            RestoreAutoRescreenCategories        ***/
/***  dvo   1.270    10/04/09   Add HandlerGetAutoRescreenCategories;***/
/***                            Add HandlerGetAutoRescreenBins; Use  ***/
/***                            two new functions to simplify the    ***/
/***                            management of AutoRescreen categories***/
/***  dvo   1.271    10/07/09   Correct a few MT9503 and MT9918 bus  ***/
/***  dvo   1.272    10/13/09   Move HandlerClearAutoRescreen to     ***/
/***                            HandlerLotStart function; Guard code ***/
/***                            in HandlerClearAutoRescreen to avoid ***/
/***                            clearing twice in a row and losing   ***/
/***                            setup information                    ***/
/***  dvo   1.273    11/10/09   Put HandlerSet("@SVCE") call inside  ***/
/***                            case statements of handlers that     ***/
/***                            have the capability to fix TWAC      ***/
/***                            MxS bug; Put HandlerCheckSPC into    ***/
/***                            SPC-Handler code instead of Probe    ***/
/***  dvo   1.274    11/30/09   Add correct arguments to fprintf of  ***/
/***                            "Handler link OK..."                 ***/
/***  dvo   1.275    02/28/10   Changes to support new HandlerDriver ***/
/***                            classes                              ***/
/***  dvo   1.276    03/22/10   Change SPCRules into records with    ***/
/***                            more information                     ***/
/***  dvo   1.277    03/22/10   Remove old variable LASkipRules      ***/
/***  dvo   1.278    04/06/10   Move HandlerBinCompareTester to new  ***/
/***                            HandlerDriver                        ***/
/***  dvo   1.279    06/07/10   Use GetPollForPartsQueryString in    ***/
/***                            HandlerHasNoParts()                  ***/
/***  dvo   1.280    06/26/10   Recheck HandlerStatus if JAM=<blank> ***/
/***  dvo   1.281    06/28/10   Fix simulator error on HandlerID     ***/
/***  dvo   1.282    06/29/10   Add FT UpdateLoadBoardID on handler  ***/
/***                            heartbeats                           ***/
/***  dvo   1.283    07/28/10   Move HandlerCheckSPC to before       ***/
/***                            restart of polling after heartbeat   ***/
/***  dvo   1.284    08/02/10   Add TWACQueryEQM                     ***/
/***  ags   1.285    08/06/10   Add SO3000 and Strip Test support fns***/
/***  dvo   1.286    08/08/10   Correct EndOfString character in     ***/
/***                            TWACQueryEQM                         ***/
/***  dvo   1.287    08/08/10   Change TWACQueryEQM to boolean       ***/
/***  dvo   1.288    08/08/10   Add response length argument to      ***/
/***                            TWACQueryEQM                         ***/
/***  dvo   1.289    08/10/10   Change position of UpdateLoadBoardID ***/
/***                            and HandlerCheckSPC to only when     ***/
/***                            HandlerStatus changes                ***/
/***  dvo   1.290    08/24/10   Restore original UpdateLoadBoardID   ***/
/***                            and HandlerCheckSPC timing and put   ***/
/***                            the HandlerStatus change in at the   ***/
/***                            original timing point                ***/
/***  dvo   1.291    09/11/10   Add HandlerTypeExtension to OEE log  ***/
/***                            handler type                         ***/
/***  dvo   1.292    09/11/10   Update ParseDeltaYieldString to      ***/
/***                            handle "RT" and "VR" bin names from  ***/
/***                            some handler types                   ***/
/***  dvo   1.293    09/17/10   Correct position of binnum++ in      ***/
/***                            ParseMultiTestYieldString routine    ***/
/***                            and move screen errors to logfile    ***/
/***  dvo   1.294    10/26/10   Move code to set TestProgram variable***/
/***                            TIHandlerSoakTime to HandlerSetup    ***/
/***                            section                              ***/
/***  dvo   1.295   02/06/11    Code and enable SPC Rules 30B and 30C***/
/***  dvo   1.296   03/01/11    Add HandlerCheckHandlerSetups to     ***/
/***                            HandlerInitialSetups                 ***/
/***  dvo   1.297   03/02/11    Check GTR when handlerstatus is EMPTY***/
/***  dvo   1.298   03/29/11    Fix bug that prevented SPC checks on ***/
/***                            handler jams                         ***/
/***  dvo   1.299   04/22/11    Add LFSH supprt                      ***/
/***  dvo   1.300   05/03/11    Clarify order of compares in Parse   ***/
/***                            YieldString functions                ***/
/***  phb   1.301   06/27/11    Check out / Check in no changes      ***/
/***  dvo   1.302   07/25/11    Fix %-sign fprintf output bugs (%%)  ***/
/***  phb   1.303   09/12/11    Check out / Check in no changes      ***/
/***  dvo   1.304   09/14/11    Fix ParseDeltaYieldString leading    ***/
/***                            blank issue                          ***/
/***  phb   1.305   11/14/11    Coverity Fixes                       ***/
/***  dvo   1.306   03/01/12    Add dimension size to HandlerJamCode ***/
/***  dvo   1.307   04/04/12    Fix ParseDeltaYieldString strncpy bug***/
/***  dvo   1.308   07/20/12    Unison integration                   ***/
/***                                                                 ***/
/***********************************************************************/

/*******************************************************************
*
*     DESCRIPTION:
*      TIHandlerInterface.cxx
*
*     AUTHOR:
*     Michael S. Holman converted from TI's pascal:
*        TIHandler.p Revision 1.186  12/30/99
*
*     HISTORY:    
*     1.00 - Orignal 2000.07.11
*******************************************************************/

/***    include files     ***/
#include <termio.h>			/* system terminal I/O include file   */
#include "TIStdglobal.hxx"
#include "UserInterfaceUtilities.hxx"

extern const char* TIHandlerTypeStrList[];
extern SPCHandlerJamRecord   SPCHandlerInfo;
extern char HandlerJamCode[80];
extern struct SiteConfigRecord SiteConfigValues;
extern int HandlerSoakTime;

ms_timer HandlerHeartBeatTimer;
zstr     PendingTestWarePMessages;




const char        WARNING_BANNER[] =
    "\n"
    "\n"
    "WW         WW  AAA     RRRRRRR NNN   NN IIIIII NNN   NN GGGGGG  !!\n"
    " WW   W   WW  AA AA    RR   RR NNNN  NN   II   NNNN  NN GG      !!\n"
    "  WW WWW WW  AAAAAAA   RRRRRRR NN NN NN   II   NN NN NN GGGGGG  !!\n"
    "   WWW WWW  AA     AA  RR  RR  NN  NNNN   II   NN  NNNN GG  GG  !!\n"
    "    W   W  AA       AA RR   RR NN   NNN IIIIII NN   NNN GGGGGG  !!\n";


/***********************************************************************/
/***                                                                 ***/
/***    Following Handler communication procedures are general purpse***/
/***  handler communication procedures used for TestSPC and other    ***/
/***  handler monitoring functions                                   ***/
/***                                                                 ***/
/***********************************************************************/


/*****************************************************************************
* *** HandlerQuery ***
*
*  DESCRIPTION:
*    Writes a command to the handler.
*****************************************************************************/

void HandlerQuery(const char* inquiry, char* result, size_t buflen, bool emptyOK)
{
#if !defined (UNISON)
    if (strlen(inquiry) > 0) 
    {
      *result = '\0';
      if (TesterObjects.Program) 
      {
        TesterObjects.Program->clearStatus();
        if (TesterObjects.Program->sendExtIntfCommand( EXTINTF_SERIAL, 0, const_cast<char*>(inquiry), (emptyOK ? 1 : 2), getpid()) == EVXA::OK)
        {  
           EVXA_ChkError(TesterObjects.Program->getExtIntfData(EXTINTF_SERIAL, 0, result, getpid()), "getExtIntfData");
        }
        else
        {  
           EVXA_ChkError("sendExtIntfCommand");
        }
      }

      if ((!emptyOK) && (*result == '\0'))
      { 
        LogError("Handler empty response UNEXPECTED: message %s : response %s", inquiry, result); 
      }
    }
#else // UNISON
    int cnt = 0;
    if (strlen(inquiry) > 0) 
    {
	*result = '\0';
	std::string rslt;
	if (TesterObjects.Program) 
	{
	    TesterObjects.Program->clearStatus();
	    EVXA_ChkError(TesterObjects.Program->faprocSet( inquiry, "faTriggerCmd"), "faprocSet");
	    if (TesterObjects.Program->faprocSendCommand(inquiry, inquiry, 0, true) == EVXA::OK)
	    {
		    const int wait_ms = 10;
		    const int max_cnt = wait_ms * 2000; // jp * 100;
		    bool data_ready = false;
		    while ((false == data_ready) && (cnt++ < max_cnt))
		    {
		        TesterObjects.Program->faprocGet( inquiry, rslt);
		        if (rslt.compare("faTriggerCmd") != 0)
			        data_ready = true;
		        else
			        ms_sleep(wait_ms);
		    }  
		    if (!rslt.empty() && (rslt.compare("faTriggerCmd") != 0)) 
		    {
		        strcpy(result, rslt.c_str());
		    }
	        else
		        EVXA_ChkError("faprocGet");
	    }
	    else
	    {  
		    EVXA_ChkError("faprocSendCommand");
	    }
	}

	if ((!emptyOK) && (*result == '\0'))
	{ 
	    LogError("Handler empty response UNEXPECTED: message %s : response %s", inquiry, result); 
	}
    }
#endif // !UNISON
}

/*****************************************************************************
* *** HandlerSet ***
*
*  DESCRIPTION:
*    sets Handler Paramaters
*****************************************************************************/
void HandlerSet(const char * inquiry)
{
#if !defined (UNISON)
    if (strlen(inquiry) > 0)
    {
      TesterObjects.Program->clearStatus();
      EVXA_ChkError(TesterObjects.Program->sendExtIntfCommand( EXTINTF_SERIAL, 0, const_cast<char*>(inquiry), 0, getpid()), "HandlerSet send");
    }
#else // UNISON
    if (strlen(inquiry) > 0)
    {
      TesterObjects.Program->clearStatus();
      EVXA_ChkError(TesterObjects.Program->faprocSendCommand(inquiry, inquiry), "HandlerSet send");
    }
#endif // !UNISON
}

/*                                                                       */
/* HandlerSendTestWarePMessage sends a P Message to be logged by the EIM */
/* If immediate is true, EIM sends it immediately.                       */
/* If immediate is false (the default), EIM sends it after the           */
/* next S message.                                                       */     

void HandlerSendTestWarePMessage(const char* msgtag, const char* message, const boolean immediate)
{
  if (strlen(message) > 0) {
    zstr pmsgstr;
    pmsgstr.reset();
    if (immediate) 
      { pmsgstr << "@TWPI=P HANDLER=1 " << msgtag << "=[" << message << "]"; }
    else
      { pmsgstr << "@TWP=P HANDLER=1 " << msgtag << "=[" << message << "]"; }
    if (TesterObjects.TestProgramLoadComplete) { HandlerSet(pmsgstr); }
    else { PendingTestWarePMessages << pmsgstr << ","; }
  }
}

void HandlerSendPendingTestWarePMessages()
{
  if (PendingTestWarePMessages.strlen()) {
    char* pendingmsg = strtok(PendingTestWarePMessages.ptr(), ",");
    while (pendingmsg != NULL) 
    {
      HandlerSet(pendingmsg);
      pendingmsg = strtok(NULL, ",");
    }
    PendingTestWarePMessages.reset();
  }
}

/*****************************************************************************
* *** TWACQueryEQM ***
*
*  DESCRIPTION:
*    Constructs a TWAC EQM command to TWAC and reads and parses response
*****************************************************************************/

boolean TWACQueryEQM(const char* inquiry, char* result, int resplen, bool emptyOK)
{
    char query[HANDLERSTRSIZE] = "";
    char response[HANDLERSTRSIZE] = "";
    char *rstag = "RESP=";
    char *rsptr;
    char *endptr;
    *result = '\0';                         // Initialize result to NULL pointer
    if (strlen(inquiry) > 0) 
    {
      sprintf(query, "EQM(PROBER=1 MSG=\"%s\" TIMO=500 TYPE=TEXT LENGTH=%d)", inquiry, resplen);
      HandlerQuery(query, response);
      rsptr = strstr(response, rstag);
      if (rsptr != NULL)
      {
        rsptr+= (strlen(rstag)+1);           // Skip past the RESP= and the quote mark
        endptr = strrchr(rsptr, '"');        // Find the final quote mark
        *endptr = '\0';                      // Replace it with end-of-string
        strcpy(result, rsptr);               // Copy the response characters
      }

      if ((!emptyOK) && (*result == '\0'))
      { 
        LogError("Prober empty response UNEXPECTED: message %s : response %s", query, response);
        return FALSE;
      }
      else if ((strstr(result, "MSG_ERR") != 0) || (strstr(result, "TIMEOUT") != 0))
      { 
        LogError("Prober comm error: message %s : response %s : parsed response %s", query, response, result);
        return FALSE;
      }
    }
    return TRUE;
}

/*****************************************************************************
*                      Specific handler instructions
*****************************************************************************/








/*****************************************************************************
* *** HandlerJamCoreModule ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerJamCoreModule(const char* jamstr, const char* reason, boolean testinprogress)
{
    char response[HANDLERSTRSIZE]= "";
    boolean HandlerJamCoreModule_result = FALSE;
    zstr profilestr;
     
    if (CheckSPCRule(HandlerJamCore))
    {
        HandlerJamCoreModule_result = TRUE;
        if (isnullstr(jamstr))   // Read jam # from handler
        {   CurrHandler->HandlerGetJamNumber(response);
            if (isnullstr(response)) { return TRUE; } //No jam or get jam not implemented for this handler
            jamstr = response;
        }

        if (CurrHandler->is_core_jam(jamstr))
        {   //get_time(HandlerJamTime);
            strncpy(HandlerJamCode, jamstr,sizeof(HandlerJamCode)-1);
            HandlerJamCoreModule_result = FALSE;
            LogSPCRuleFail(TISPCRules[HandlerJamCore].rulenumber, "Core Jam --%s", HandlerJamCode);
            fprintf(stdout,  WARNING_BANNER);
            fprintf(stdout, "The Handler Has Jammed in the Core. The Code For the jam is %s\n", HandlerJamCode);
            fprintf(stdout,  "If the next step is QA Lot Accept Certification then:\n");
            fprintf(stdout,  "PLEASE EXECUTE THE FOLLOWING:\n");
            fprintf(stdout,  " 1. STOP TEST OF THIS LOT.\n");
            fprintf(stdout,  " 2. FIX THE HANDLER.\n");
            fprintf(stdout,  " 3. UNLOAD HANDLER.\n");
            fprintf(stdout,  " 4. GOTO TESTFLOOR SPC ROUTINES AND ENTER S.\n");
            fprintf(stdout,  " 5. START 100%% FINAL TEST OF THE LOT.\n");
            fprintf(stdout,  "Press <ENTER> when you have understood the above.\n");
            if (testinprogress) StopPollingForStdprogram("HandlerJamCoreModule");
            profilestr << "SPC Core jam " << reason;
            TesterProfile (profilestr, SPC_RULES_STOP_BEGIN);
            AskStrTimed();
            profilestr.reset();
            profilestr << "SPC Core jam end";
            TesterProfile (profilestr, SPC_RULES_STOP_END);
            if (testinprogress) StartPollingForStdprogram("@SPC");
        }
    } // if LASkipRules
    else
    {
        fprintf(stdout,  "A previous CORE jam has failed this lot.\n");
        fprintf(stdout,  "If the next step is a QA LOT ACCEPT CERTIFICATION STEP you must\n");
        fprintf(stdout,  "execute a 100%% retest of the entire lot.\n");
    }
    return HandlerJamCoreModule_result;
}



/*****************************************************************************
* *** HandlerJamOutputModule ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HandlerJamOutputModule(const char* jamstr, const char* reason, boolean testinprogress)
{
    char response[HANDLERSTRSIZE] = "";
    boolean HandlerJamOutputModule_result = FALSE;
    zstr profilestr;

    if (CheckSPCRule(HandlerJamOutput))
    {
        HandlerJamOutputModule_result = TRUE;
        if (isnullstr(jamstr))   // Read jam # from handler
        {   CurrHandler->HandlerGetJamNumber(response);
            if (isnullstr(response)) { return TRUE; } // No jam or get jam not implemented for this handler
            jamstr = response;
        }
        if (CurrHandler->is_outp_jam(jamstr))
        {    //get_time (HandlerJamTime);
             strncpy(HandlerJamCode, jamstr, sizeof(HandlerJamCode)-1);
             HandlerJamOutputModule_result = FALSE;
             LogSPCRuleFail(TISPCRules[HandlerJamOutput].rulenumber, "Output Jam --%s", HandlerJamCode);
             fprintf(stdout,  WARNING_BANNER);
             fprintf(stdout,  "The Handler Has Jammed in the Output. The Code For the jam is %s\n", HandlerJamCode);
             fprintf(stdout,  "If the next step is QA Lot Accept Certification then:\n");
             fprintf(stdout,  "PLEASE EXECUTE THE FOLLOWING:\n");
             fprintf(stdout,  " 1. STOP TEST OF THIS LOT.\n");
             fprintf(stdout,  " 2. FIX THE HANDLER.\n");
             fprintf(stdout,  " 3. UNLOAD HANDLER.\n");
             fprintf(stdout,  " 4. GOTO TESTFLOOR SPC ROUTINES AND ENTER S.\n");
             fprintf(stdout,  " 5. START 100%% FINAL TEST OF THE LOT.\n");
             fprintf(stdout,  "Press <ENTER> when you have understood the above.\n");
             if (testinprogress) { StopPollingForStdprogram("HandlerJamOutputModule"); }
             profilestr << "SPC Output jam " << reason;
             TesterProfile (profilestr, SPC_RULES_STOP_BEGIN);
             AskStrTimed();
             profilestr.reset();
             profilestr << "SPC Output jam end";
             TesterProfile (profilestr, SPC_RULES_STOP_END);
             if (testinprogress) StartPollingForStdprogram("@SPC");
        }
    }
    else
    {
        fprintf(stdout,  "A previous OUTPUT jam has failed this lot.\n");
        fprintf(stdout,  "If the next step is a QA LOT ACCEPT CERTIFICATION STEP you must\n");
        fprintf(stdout,  "execute a 100%% retest of the entire lot.\n");
    }
    return HandlerJamOutputModule_result;
}



/*****************************************************************************
* *** ParseDeltaYieldString ***
*
*  DESCRIPTION:
*    Converts the Delta yield string into an array of Bin values, indexed
*       by bin number, with the number of units in that bin stored
*****************************************************************************/
int ParseDeltaYieldString(const char *handlerstring, int *summary, int maxbin, bool binnumfirst)
{
    int totalunits = 0;
    int binnum = 0;
    int binunits;
    char tempstring[HANDLERSTRSIZE] = "";
    char* tempstrptr = tempstring;

    int index = 0;
    for (index = 0; index <= maxbin; index++) summary[index] = 0;
    if (*handlerstring)                                       // If handlerstring is not a null pointer then copy it
    {
      strncpy(tempstrptr, handlerstring,sizeof(tempstring)-1);
      while (isspace(*tempstrptr)) { tempstrptr++; }          // Skip leading white space
    }
    if (isdigit(*tempstrptr))                                 // Skip if first char is not a number
    {
        char *tokptr = strtok(tempstrptr, ":");
        while (tokptr)
        {
             int value1, value2;

             if (strcmp(tokptr, "RT") == 0)       { value1 = CurrHandler->GetHandlerRetestBin(); }       // Process possible BIN values
             else if (strcmp(tokptr, "VR") == 0)  { value1 = CurrHandler->GetHandlerVisionBin(); }
             else                                 { value1 = atoi(tokptr);                       }       // Convert the integer

             tokptr = strtok(NULL, ", ");                        // Get second part of first bin data
             if (tokptr)
             {
               value2 = atoi(tokptr);                            // Convert the integer
               tokptr = strtok(NULL, ":");                       // Set ptr to next bin data
             }
             else
             {
               LogError("Corrupt YieldString : %s", handlerstring);
               value2 = 0;
             }

                if (binnumfirst) 
                {
                          binunits = value2;
                          binnum = value1;
                }
                else
                {
                          binnum = value2;
                          binunits = value1;
                }

            if (binnum > maxbin)
                LogError("WARNING - HANDLER REPORTED BIN > %d", maxbin);
            if ((binnum == 0) && (binunits > 0))
                LogError("WARNING - HANDLER REPORTED UNITS IN BIN 0");
            if ((binnum > 0) && (binnum <= maxbin))
                totalunits += binunits;
            if ((binnum >= 1) && (binnum <= maxbin))
                summary[binnum] = binunits;
        }
    }
    return totalunits;
}


/*****************************************************************************
* *** ParseMultiTestYieldString ***
*
*  DESCRIPTION:
*    Converts the MultiTest yield string into an array of Bin values, indexed
*       by bin number, with the number of units in that bin stored
*****************************************************************************/
int ParseMultiTestYieldString(const char *handlerstring, int *summary, int maxbin)
{
    int totalunits = 0;
    int binnum = 0;
    int binunits;
    char tempstring[HANDLERSTRSIZE];

    for (binnum = 0; binnum <= maxbin; binnum++) summary[binnum] = 0;
    if (isdigit(*handlerstring))                                 // Skip if first char is not a number
    {
        strncpy(tempstring, handlerstring,sizeof(tempstring)-1);
        char *tokptr = strtok(tempstring, ";");
        binnum = 0;
        while (tokptr)
        {
          binunits = atoi(tokptr);                               // Convert the integer
          summary[binnum] = binunits;                            // BINNUM is the loop counter, binunits is parsed
          if ((binnum > maxbin) && (binunits > 0))
              LogError("WARNING - HANDLER REPORTED %d UNITS IN UNKNOWN BIN %d!", binunits, binnum);
          if ((binnum == 0) && (binunits > 0))
              LogError("WARNING - HANDLER REPORTED UNITS IN BIN 0!");
          if ((binnum >= 1) && (binnum <= maxbin))
          {
              totalunits += binunits;
              summary[binnum] = binunits;
          }
          tokptr = strtok(NULL, ";");
          binnum++;
        }
    }
    return totalunits;
}




/*****************************************************************************
* *** HandlerHasNoParts ***
*
*  DESCRIPTION: Return TRUE if the handler has no parts, FALSE if there are parts
                in the contactor
*****************************************************************************/
boolean HandlerHasNoParts()
{
    char inquiry[HANDLERSTRSIZE];
    char response[HANDLERSTRSIZE] = "";

    sprintf(inquiry, "^%s", CurrHandler->GetPollForPartsQueryString());
    if (CurrHandler->IsSPCHandler())
    {
      HandlerQuery(inquiry, response);
      if (!CurrHandler->IsDutInSocketCE(response))
        return TRUE;
      else
        return FALSE;
    }
    else
    { 
      return FALSE; 
    }
}



/*****************************************************************************
* *** LogHandlerTimeoutCategory ***
*
*  DESCRIPTION:
*****************************************************************************/
void DoHandlerTimeoutHeartBeat(const char* testerprofilestr, TIOEEEventType handlerstatus, time_t utctime)
{
  if ((handlerstatus != HANDLER_UNKNOWN_EVENT) || (!PopUpManagerOK && !CurrHandler->IsTIProber()))
  {
    TesterProfileDateTime(testerprofilestr, handlerstatus, utctime);
  }
}
/*****************************************************************************
* *** DoHandlerTimeoutHeartBeat ***
*
*  DESCRIPTION:
*****************************************************************************/
void DoHandlerTimeoutHeartBeat(const char* testerprofilestr, TIOEEEventType handlerstatus)
{
  time_t utctime;
  utctime = time(0);                              // Get time for Start/Stop/status log
  TesterProfileDateTime("Start Handler HeartBeat", HANDLER_RESTART, utctime);
  TesterProfileDateTime("Stop Handler HeartBeat", HANDLER_TIMEOUT, utctime);
  DoHandlerTimeoutHeartBeat(testerprofilestr, handlerstatus, utctime);
  HandlerHeartBeatTimer.start(HEARTBEATTIMEOUT);
  PreviousHandlerTimeoutEvent = handlerstatus;
}

/*****************************************************************************
* *** HandlerTimedOut ***
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerTimedOut(boolean logstopstart)
{
    time_t utctime;
    int jamnum=0;
    char jamstr[80]="";
    char testerprofilestr[80]="";
    char handlerstatusstr[HANDLERSTRSIZE];
    char *handleroeestr;

    TIOEEEventType handlerstatus = HANDLER_UNKNOWN_EVENT;
    if (!GetEIMTesterProfileEvents())               // Log any pending EIM events first;
      if (CurrHandler->IsSPCHandler())              // if there are any, cannot send Timeouts
      {
         if (CurrHandler->IsTIStripHandler())
         {
           CurrHandler->HandlerCheckStripOutputReader();
         }

         handlerstatus = CurrHandler->HandlerGetHandlerStatus(handlerstatusstr);
         handleroeestr = (char*) TIOEEEventTypeStr(handlerstatus);

         sprintf(testerprofilestr, "%s:%s", handlerstatusstr, handleroeestr);  // Initialize, will be overwritten for jams
         if (handlerstatus == HANDLER_JAM_EVENT)
         {
           utctime = time(0);                          // Get time for Start/Stop/status log
           jamnum = CurrHandler->HandlerGetJamNumber(jamstr);
           strncpy(HandlerJamCode, jamstr,sizeof(HandlerJamCode)-1);
           if (strlen(jamstr) > 0)                                                     // Valid jam to record and deal with
           {
             sprintf(testerprofilestr, "%s: Jam #%s", handlerstatusstr, jamstr);
             if (handlerstatus != PreviousHandlerTimeoutEvent)
             {
                if (logstopstart)
                {
                  TesterProfileDateTime("Start new reason", HANDLER_RESTART, utctime);
                  TesterProfileDateTime("Stop new reason", HANDLER_TIMEOUT, utctime);
                }
                DoHandlerTimeoutHeartBeat(testerprofilestr, handlerstatus, utctime);
                PreviousHandlerTimeoutEvent = handlerstatus;
             }
             if (!HandlerJamCheckSPC(jamstr, jamnum))                       // Check to see if it is supercritical, or doors open during critical
             {
               TesterProfile("Still stopped after SPC fail", HANDLER_TIMEOUT);
             }
           }
           else
           {
             handlerstatus = CurrHandler->HandlerGetHandlerStatus(handlerstatusstr);   // Reconfirm status
             handleroeestr = (char*) TIOEEEventTypeStr(handlerstatus);
             if (handlerstatus == HANDLER_JAM_EVENT)                                   // If no longer jammed, back to other
             {
               sprintf(testerprofilestr, "%s:%s NO JAM NUMBER", handlerstatusstr, handleroeestr);
             }
             else
             {
               sprintf(testerprofilestr, "%s:%s AFTER CLEARED JAM", handlerstatusstr, handleroeestr);
             }
           }
         }
         else
           jamnum = 0;                                                                 // Reset jamnum to 0

         if ((handlerstatus == GONE_TO_RETEST_FULL_EVENT) || (handlerstatus == HANDLER_EMPTY_EVENT))
         {
           SPCProcessGT();
         }


         if (handlerstatus != PreviousHandlerTimeoutEvent)
         {
           utctime = time(0);                              // Get time for Start/Stop/status log
           if (logstopstart)
           {
             TesterProfileDateTime("Start new reason", HANDLER_RESTART, utctime);
             TesterProfileDateTime("Stop new reason", HANDLER_TIMEOUT, utctime);
           }
           DoHandlerTimeoutHeartBeat(testerprofilestr, handlerstatus, utctime);
           HandlerHeartBeatTimer.start(HEARTBEATTIMEOUT);
           PreviousHandlerTimeoutEvent = handlerstatus;
         }
         else if (HandlerHeartBeatTimer.done() )
         {
           if (!GetEIMTesterProfileEvents())              // Log any pending EIM events first
           {                                                 // and then cannot log timeouts
             DoHandlerTimeoutHeartBeat(testerprofilestr, handlerstatus);
             if (handlerstatus != PreviousHandlerTimeoutEvent)
             {
               StopPollingForStdprogram("FT UpdateLoadBoardID");
               UpdateLoadBoardID();
               HandlerCheckSPC(DuringLot);
               LoadBoardCheckSPC(DuringLot);
               StartPollingForStdprogram();
             }
           }
         }
      }
      else if (CurrHandler->IsTIProber())
      {
         if (handlerstatus != PreviousHandlerTimeoutEvent)
           {
             utctime = time(0);                          // Get time for Start/Stop/status log
             if (logstopstart) 
             {
               TesterProfileDateTime("Start new reason", HANDLER_RESTART, utctime);
               TesterProfileDateTime("Stop new reason", HANDLER_TIMEOUT, utctime);
             }
             DoHandlerTimeoutHeartBeat(testerprofilestr, handlerstatus, utctime);
             HandlerHeartBeatTimer.start(HEARTBEATTIMEOUT);
             PreviousHandlerTimeoutEvent = handlerstatus;
           }
         else if (HandlerHeartBeatTimer.done() )
           {
             if (!GetEIMTesterProfileEvents())                // Log any pending EIM events first
             {                                                   // and then cannot log timeouts
               DoHandlerTimeoutHeartBeat(testerprofilestr, handlerstatus);
             }
             StopPollingForStdprogram("Probe UpdateLoadBoardID");
             UpdateLoadBoardID();
             StartPollingForStdprogram();
           }
      }
      else if (!PopUpManagerOK) 
      {
         TesterProfile("Unknown Handler Stop", handlerstatus);
      }
}

/*****************************************************************************
* *** HandlerCheckSPCJamFail ***
*
*  DESCRIPTION: Checks to see if the jam is a "supercritical" jam that must immediately fail
*****************************************************************************/
boolean HandlerCheckSPCJamFail(const char *jamstr, int jamnum)
{
  return CurrHandler->is_critical_jam(jamstr);
}

/*****************************************************************************
* *** HandlerCheckAnySPCJam ***
*
*  DESCRIPTION: Checks to see if the jam is a "supercritical" jam that must immediately fail
*****************************************************************************/
boolean HandlerCheckAnySPCJam(const char *jamstr, int jamnum)
{
  return (CurrHandler->is_core_jam(jamstr) || CurrHandler->is_outp_jam(jamstr));
}




/*****************************************************************************
* *** HandlerInitialSetups ***
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerInitialSetups()
{
    zstr prompt;
    char linkstat[HANDLERSTRSIZE] = "";
    fprintf(stdout, "Waiting for handler link to be verified for handler type %s.\n", TIHandlerTypeStr(TIHandler));
    if (OnHardware())
    {
      do {
          HandlerQuery("@CHL", linkstat);
          if (linkstat[0] == 0) { fprintf(stdout, "Waiting for TIHandler to load.\n"); }
          if (strcmp(linkstat, "HANDLERREADY") == 0) 
          {
              break;
          }
          else
          {
            prompt.reset();
            prompt << "\n\n\nHandler Setup FAILED. RETRY? (Y/N)\n";
            if (!AskYNTimed(prompt, TRUE)) { DeleteAndExit(SUCCESS_EXIT, "HandlerCommInitFail"); }
          }
          ms_sleep(1000);
      } while ((strcmp(linkstat, "HANDLERNOTREADY") == 0) || (linkstat[0] == 0));
      if (SiteConfigValues.handlercommlog) { HandlerSet("@HCL"); }    // Enable HandlerCommLog if in SiteConfig
      fprintf(stdout, "Handler Link verified.\n");
    }
    else { fprintf(stdout, "TIHandler does not load in simulation. Continuing.\n"); }
      
    TesterObjects.HandlerInitializationComplete = TRUE;

    HandlerUpdateID();
    strcpy(TITesterSWRev, TesterObjects.Tester->getTesterRevision());
    SetEnvisionParam("TITesterSWRev.Typ.TIGlobalTypes", TITesterSWRev);
    SetEnvisionParam("TITesterType.Typ.TIGlobalTypes", "FUSION");
    SetEnvisionParam("TIHandlerSoakTime.Typ.TIGlobalTypes", HandlerSoakTime);
    fprintf(stdout, "Handler link OK for handler type %s. HandlerID = %s, Handler SW Rev = %s\n", TIHandlerTypeStr(TIHandler), TIHandlerID, TIHandlerSWRev);
    CurrHandler->HandlerGetPackageDimension(TIDIMX, TIDIMY);                   // Save package dimensions
    strncpy(TIPKG, CurrHandler->HandlerGetPackage(),sizeof(TIPKG)-1);
    while (!CurrHandler->HandlerCheckHandlerSetups())  
    {
      prompt.reset();
      prompt << "There are incorrect setups on the handler at program load. Please correct the handler setups.\n"
      << "Press <ENTER> when complete.\n";
      TesterProfile("LoadTime Handler Setup Errors", OPERATOR_INPUT_BEGIN);
      AskStrTimed(prompt);
      TesterProfile("LoadTime Handler Setup Errors", OPERATOR_INPUT_END);
    }
    HandlerSendPendingTestWarePMessages();
}

/*****************************************************************************
* *** HandlerUpdateID
*
*  DESCRIPTION:
*****************************************************************************/
void HandlerUpdateID()
{
   char StripID[20];
    if (OnHardware())
    {
      CurrHandler->HandlerReadID(TIHandlerID, TIHandlerSWRev);
      CurrHandler->HandlerGetPackageDimension(TIDIMX, TIDIMY);                   // Save package dimensions
      strncpy(TIPKG, CurrHandler->HandlerGetPackage(),sizeof(TIPKG)-1);
      if (CurrHandler->IsTIStripHandler())
      { 
        CurrHandler->HandlerGetStripID(StripID);
        //SetEnvisionParam("TIStripID.Typ.TIGlobalTypes", TIHandlerID);
        CurrHandler->HandlerCheckStripOutputReader();
      }

    }
    else
    {
      strcpy(TIHandlerID, "sim");
      strcpy(TIHandlerSWRev, "sim");
      TIDIMX = 0;
      TIDIMY = 0;
      strcpy(TIPKG, "sim");
    }
    SetEnvisionParam("TIHandlerID.Typ.TIGlobalTypes", TIHandlerID);
    SetEnvisionParam("TIHandlerSWRev.Typ.TIGlobalTypes", TIHandlerSWRev);
    CurrHandler->HandlerGetPackageDimension(TIDIMX, TIDIMY);                   // Save package dimensions
    strncpy(TIPKG, CurrHandler->HandlerGetPackage(),sizeof(TIPKG)-1);
}

void HandlerGetTypeExtension()
{
  strncpy(TIHandlerTypeExtension, CurrHandler->HandlerGetIOMediaType(),sizeof(TIHandlerTypeExtension)-1);
}

void DoHandlerAutoZ(boolean testinprogress)
{
  char autozresult[HANDLERSTRSIZE];
  if (testinprogress) {   StopPollingForStdprogram("HandlerAutoZ"); }
  TesterProfile("HandlerAutoZ Begin", HANDLER_TEST_BEGIN);
  CurrHandler->HandlerAutoZ(autozresult);
  cout << "Handler AutoZ test " << autozresult << "\n";
  TesterProfile(autozresult, HANDLER_TEST_END);
  if (testinprogress) { StartPollingForStdprogram(); }
}

