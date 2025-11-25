
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIStdglobal.hxx                
        VERSION NO.     : 1.232
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 07/02/12 14:44:59
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIStdglobal.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIStdglobal.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/10/00    First releae of TIStdglobal          ***/
/***        1.2     10/15/00    Separate standard and user Enum files***/
/***        1.3     10/15/00    Separate standard and user enum files***/
/***        1.4     10/15/00    Delete hostname, will use TesterName ***/
/***        1.5     10/15/00    Delete testerName                    ***/
/***        1.6     10/15/00    Change BuildFileNameString           ***/
/***        1.7     10/15/00    Add headnumberstring                 ***/
/***        1.8     10/15/00    Fix headnumberstr spelling           ***/
/***        1.9     10/15/00    Change headnumberstr to char         ***/
/***  dvo   1.10    10/15/00    Change RunOperatorMenu to            ***/
/***                            RunOperatorSetup                     ***/
/***  dvo   1.11    10/16/00    Change deviceprogram to char         ***/
/***  dvo   1.12    10/16/00    Add SPCProductionRoutines            ***/
/***  dvo   1.13    10/19/00    Remove the TWLotReq variables        ***/
/***  dvo   1.14    10/20/00    Remove the "OPENS FLOW", will do as  ***/
/***                            part of MiniDiags; change the const  ***/
/***                            BOARD_CHECK_FLOW to UsrFlow0; add a  ***/
/***                            new version of ExecuteFlow that does ***/
/***                            not check results                    ***/
/***  dvo   1.15    12/02/00    Remove SelectLoopWaitUserInput       ***/
/***  dvo   1.16    12/17/00    Move BuildFileNameString to TIFileIO ***/
/***  dvo   1.17    12/18/00    Move MAX_PATH to TIFileIO.hxx        ***/
/***  dvo   1.18    12/19/00    Change include to TIFileIO           ***/
/***  dvo   1.19    12/19/00    Move BuildFileNameString declaration ***/
/***  dvo   1.20    01/04/01    Move I/O enums to TIFileIO.hxx       ***/
/***  dvo   1.21    01/15/01    Implement HandlerQuery & HandlerSet  ***/
/***  dvo   1.22    01/15/01    Fix header for HandlerQuery/Set      ***/
/***  dvo   1.23    01/15/01    More header fixes for Handler cmds   ***/
/***  dvo   1.24    01/16/01    Get all the enum handling fns right  ***/
/***  dvo   1.25    01/16/01    Add variable names for TestWare vars ***/
/***  dvo   1.26    01/16/01    Add TIHandlerID, SWRev variables     ***/
/***  dvo   1.27    01/16/01    Change programloadtime to str        ***/
/***  dvo   1.28    01/16/01    Initialized char* variables, and took***/
/***                            out all old tsys variables           ***/
/***  dvo   1.29    01/17/01    Eliminate several Handler functions  ***/
/***                            dealing with comm and errors that    ***/
/***                            are now in EIM                       ***/
/***  dvo   1.30    01/17/01    Change float to int in CheckActTemp  ***/
/***  dvo   1.31    01/28/01    Change HandlerSetSoakTime to int     ***/
/***  dvo   1.32    01/28/01    Delete SaveBinsInitHandler           ***/
/***  dvo   1.33    01/28/01    Change all soak times to int         ***/
/***  dvo   1.34    01/28/01    Fix arg in HandlerReadSocketDelay    ***/
/***  dvo   1.35    01/28/01    Eliminate indirect address of ints   ***/
/***  dvo   1.36    01/28/01    Put back array address for           ***/
/***                            ParseDeltaYieldString                ***/
/***  dvo   1.37    03/14/01    Remove BuildHandlerBinMap            ***/
/***  dvo   1.38    03/30/01    Eliminate LogMsg                     ***/
/***  dvo   1.39    05/14/01    Move all TI type lists to TITypes.hxx***/
/***                            Move inline enum type functions to   ***/
/***                            TITypes.hxx                          ***/
/***  dvo   1.40    04/16/01    Many changes related to implementing ***/
/***                            TWAC. This rev gets ready. Creates an***/
/***                            interface to get HandlerType from the***/
/***                            program, moves the TI ordinal decs   ***/
/***                            and associated text lists to external***/
/***                            hxx files, changes the HandlerType to***/
/***                            TI standard naming convention.       ***/
/***  dvo   1.41    06/13/01    Add TICardType string variable       ***/
/***  dvo   1.42    08/12/01    Add GetEIMTesterProfileEvents()      ***/
/***  dvo   1.43    08/12/01    Add GetOEELotChar()                  ***/
/***  dvo   1.44    08/12/01    Delete RemoveCorrelationWaferFromRep ***/
/***  dvo   1.45    08/19/01    Add HandlerTimedOut; Change arg of   ***/
/***                            HandlerGetJamNumber to char*         ***/
/***  dvo   1.46    08/19/01    Add global handlerpolling            ***/
/***  dvo   1.47    08/19/01    Eliminate global handlerpolling      ***/
/***  dvo   1.48    09/06/01    Add EnumIsSetInLotInfo               ***/
/***  dvo   1.49    09/08/01    Added OnHardware function; Deleted   ***/
/***                            several TesterProfile functions that ***/
/***                            are in the EIM on Fusion             ***/
/***  dvo   1.50    09/13/01    Add TestWare for final test support  ***/
/***  dvo   1.51    10/02/01    Add AddSingleQuotes function and     ***/
/***                            EnvironmentCompare function          ***/
/***  dvo   1.52    10/11/01    Add IsTIHandler function             ***/
/***  dvo   1.53    10/31/01    Add TesterProfileDeviceName;         ***/
/***                            Make TICard ordinal                  ***/
/***  dvo   1.54    11/06/01    Add IsTWACProber                     ***/
/***  dvo   1.55    12/31/01    Add HandlerInitialSetups             ***/
/***  dvo   1.56    02/05/02    Add HANDLERSTRSIZE                   ***/
/***  dvo   1.57    03/01/02    Change TITesterProfileRecord to      ***/
/***                            TITesterProfileSummaryRecord         ***/
/***  dvo   1.58    04/28/02    Add TIOutlierLimit                   ***/
/***  dvo   1.59    05/20/02    Add support for SkipPatternLoad      ***/
/***  dvo   1.60    05/27/02    Add HandlerProtocol, MiniDiagsStatus,***/
/***                            SummaryBinGet, TIReadBoardID         ***/
/***  dvo   1.61    06/16/02    Change names of Result strings for   ***/
/***                            BoardCheck, MiniDiags, Opens; Change ***/
/***                            to constants for BINSIZE, MAXHARDBIN;***/
/***                            Delete GetProgBinInfo, GetBinCount,  ***/
/***                            NumOfGoodBins, GetTotalTesterTested  ***/
/***                            which are replaced with new routines ***/
/***  dvo   1.62    06/24/02    Add ClearLotSummaryBin               ***/
/***  dvo   1.63    06/25/02    Kill auto-started DataViewer on exit ***/
/***  dvo   1.64    07/26/02    Remove BinSummary, use LotSummary    ***/
/***  dvo   1.65    07/27/02    Put BinSummary back for use in Menu  ***/
/***  dvo   1.66    09/02/02    Add jamstr, jamnum arguments to      ***/
/***                            HandlerDoorsCheckSPC and             ***/
/***                            HandlerCheckSPCJamFail               ***/
/***  dvo   1.67    10/31/02    Initialize global counters to 0;     ***/
/***                            Move constants and structs to        ***/
/***                            from SPCglobal.hxx to TIStdglobal.hxx***/
/***  wbb   1.68    11/28/02    Change HandlerJamCore/Module to pass ***/
/***                            string instead of int.               ***/
/***                            Add origjamstring/origjamnumber      ***/
/***  wbb   1.69    11/28/02    Fix syntax error.                    ***/ 
/***                            Add HandlerJamCheckSPC               ***/
/***  dvo   1.70    01/22/03    Add GetTotalHardBinArray and use a   ***/
/***                            constant for MAXHANDLERBIN           ***/
/***  dvo   1.71    01/22/03    Add code for tracking HandlerEvents  ***/
/***                            to allow multiple Timeout events     ***/
/***                            during a Timeout                     ***/
/***  dvo   1.72    01/30/03    Add SummaryBinGetArray to speed up   ***/
/***                            SummaryBin checks                    ***/
/***  wbb   1.73    02/10/03    Fix SummaryBinGetArray bugs          ***/
/***  dvo   1.74    02/27/03    Eliminate bogus arguments from       ***/
/***                            EndSegment, add string argument to   ***/
/***                            HandlerGetHandlerStatus, add PopUp   ***/
/***  dvo   1.75    03/02/03    Move SMALL_LOT to SPC.cxx            ***/
/***  dvo   1.76    03/07/03    Add StopPollingForStdprogram         ***/
/***  dvo   1.77    03/15/03    Add numsites to SPCRulesMidLot args  ***/
/***  dvo   1.78    03/29/03    Add PrintBanner                      ***/
/***  dvo   1.79    05/08/03    Add CheckIfProgramLoaded             ***/
/***  dvo   1.80    06/25/03    Add ChangeType to OperatorInterface  ***/
/***  dvo   1.81    09/08/03    Add ClearOperatorVariables           ***/
/***  wbb   1.82    09/09/03    Add HandlerGetTemp, return temp      ***/
/***  wbb   1.83    09/09/03    Remove HandlerGetTemp                ***/
/***  dvo   1.84    09/09/03    Add HandlerReadTempSetPoint          ***/
/***  dvo   1.85    09/14/03    Add logstopstart to HandlerTimedOut  ***/
/***  dvo   1.86    09/19/03    Change PopUpMenu timeouts from 60s   ***/
/***                            to 10s for inside program, from 1800s***/
/***                            to 600s for between programs         ***/
/***  dvo   1.87    10/15/03    Add NewLot LotInformationChangeType  ***/
/***  dvo   1.88    12/04/03    Add lotinfofound boolean to          ***/
/***                            TIStandardOperatorSetupDialog        ***/
/***  dvo   1.89    12/08/03    Move ignorestates list to TIStdglobal***/
/***  dvo   1.90    12/09/03    Add NewLotInfo to LotInformation list***/
/***  dvo   1.91    12/13/03    Add KillRogueProcesses               ***/
/***  dvo   1.92    12/22/03    Change Operator PopUpMenu timeout to ***/
/***                            180 seconds                          ***/
/***  dvo   1.93    12/30/03    Add PollStdin                        ***/
/***  dvo   1.94    12/30/03    Add prompt to WaitGetUserInput       ***/
/***  dvo   1.95    12/30/03    Add progload argument to PopUpMenu   ***/
/***  dvo   1.96    12/31/03    Add ProgLoadState enum list          ***/
/***  dvo   1.97    01/05/04    Make GetEIMTesterProfileEvents bool  ***/
/***  dvo   1.98    01/06/05    Move Exit functions to global        ***/
/***  dvo   1.99    01/22/04    Add TesterProfileCR                  ***/
/***  dvo   1.100   01/23/04    Remove IsSimulation routine          ***/
/***  dvo   1.101   01/23/04    Add SimulationMode variable          ***/
/***  dvo   1.102   02/14/04    Add TICurrentProfileStatus           ***/
/***  dvo   1.103   02/14/04    Add StdProgRev                       ***/
/***  msh   1.104   02/15/04    Added clear() to OperatorVariableRec.***/
/***                            Removed redundant IsSet(char*...)    ***/
/***                            Defaulted IsSet NumItems to          ***/
/***                            InfoFileEntries.                     ***/
/***                            OperatorVariableRec : added hide flag***/
/***                                added clear()                    ***/
/***                            changed HEARTBEATTIMEOUT to long int ***/
/***                            Removed duplicate declarations for   ***/
/***                            UserInterfaceUtilities.              ***/
/***                            Move DFLT_BUF_SIZE here.             ***/
/***                            Remove unused hardbin, softbin which ***/
/***                            cause scope conflicts in compiler.   ***/
/***                            Delete redundant testerName global.  ***/
/***                            Added OnSimulator.                   ***/
/***  dvo   1.105   02/25/04    Added CheckStateNotification         ***/
/***  dvo   1.106   03/05/04    Remove SimulationMode                ***/
/***  dvo   1.107   03/10/04    Change PopUpMenu timeouttime to int  ***/
/***  dvo   1.108   03/15/04    Fix PopUpMenu so HeartBeat will be   ***/
/***                            the selected event after a selection ***/
/***  dvo   1.109   04/06/04    Add TITestAreaString                 ***/
/***  wbb   1.110   04/07/04    Add HandlerHasNoParts                ***/
/***  dvo   1.111   04/08/04    Add Save/GetCurrentOEEEvent          ***/
/***  dvo   1.112   04/09/04    Move all LotControl related code into***/
/***                            LotControl.cxx                       ***/
/***  dvo   1.113   04/09/04    Remove ValidateLotInfo               ***/
/***  dvo   1.114   04/09/04    Add HandlerSendTestWarePMessage      ***/
/***  dvo   1.115   04/20/04    Add lotinfocontrol to RetestCheck    ***/
/***  dvo   1.116   04/25/04    New HandlerSendTestWarePMessage arg  ***/
/***  dvo   1.117   04/25/04    Add new functions from LotControl.cxx***/
/***  dvo   1.118   04/30/04    Add check_select                     ***/
/***  dvo   1.119   05/01/04    Increase HANDLERSTRINGSIZE to 1024   ***/
/***  dvo   1.120   05/04/04    Add EngineeringRulesCheck            ***/
/***  dvo   1.121   05/06/04    Add LOT_CLOSE messages               ***/
/***  dvo   1.122   05/09/04    Add GetTWLotControlScreenType        ***/
/***  dvo   1.123   05/11/04    Add autogenerated to OperatorVariable***/
/***  dvo   1.124   05/14/04    Add keystr arg to SendLotInfoPMessage***/
/***  dvo   1.125   05/16/04    Change CheckForLotInfo to int        ***/
/***  dvo   1.126   05/21/04    All exits through DeleteAndExit      ***/
/***  dvo   1.127   05/28/04    Fully qualify names of program specs ***/
/***  dvo   1.128   05/28/04    Remove full qualification of specs   ***/
/***  dvo   1.129   06/10/04    Add ClearGlobalSpecs to export       ***/
/***  dvo   1.130   06/29/04    Add ManualStart for start/restart    ***/
/***  dvo   1.131   07/25/04    Change KUWANO_HANDLER_SOAK_TIME to   ***/
/***                            HANDLER_SOAK_TIME_90                 ***/
/***  dvo   1.132   07/25/04    Purify code cleanup of warnings      ***/
/***  dvo   1.133   08/11/04    Add REMOTE_EXIT const                ***/
/***  dvo   1.134   08/21/04    Add progload arg to LASkipRulesInit  ***/
/***  dvo   1.135   08/22/04    Add SPCAbortLot                      ***/
/***  dvo   1.136   10/02/04    Add TIOEEEventTypeValue              ***/
/***  dvo   1.137   10/03/04    Debug TIOEEEventTypeValue            ***/
/***  dvo   1.138   10/17/04    Add savelotinfodata argument to      ***/
/***                            ClearOperatorVariables               ***/
/***  dvo   1.139   12/07/04    Update process to build ignorestates ***/
/***                            to handle changes to EVX_STATES list ***/
/***  dvo   1.140   12/29/04    Add GetCurrentTIScreenType           ***/
/***  dvo   1.141   01/18/05    Add SetCurrentTIScreenType           ***/
/***  dvo   1.142   01/25/05    Add lcestr arg to LASkipRulesCheck   ***/
/***                            so TestWareEndSegment can be called  ***/
/***                            before prompt                        ***/
/***  dvo   1.143   02/27/05    Add immediate mode to function       ***/
/***                            HandlerSendTestWarePMessage          ***/
/***  dvo   1.144   07/07/05    Add SiteConfigRecord                 ***/
/***  dvo   1.145   07/07/05    Add HandlerGetPackageDimension       ***/
/***  dvo   1.146   07/17/05    Make TIStandardOperatorSetupDialog   ***/
/***                            boolean                              ***/
/***  dvo   1.147   07/31/05    Changes to support the new (Critical ***/
/***                            Jam / Door / ProductionMenu) based   ***/
/***                            TestSPC Jam rule implementation      ***/
/***  dvo   1.148   08/08/05    Add HandlerUpdateID, so we can update***/
/***                            Handler ID every new lot             ***/
/***  dvo   1.149   08/13/05    Eliminate jam number global variables***/
/***                            that caused downstream SPC fails     ***/
/***  dvo   1.150   08/13/05    Add type of SPC Jam fail to profile  ***/
/***  wbb   1.151   11/21/05    Add sitemap support                  ***/
/***  dvo   1.152   11/22/05    Make LASkipRulesCheck boolean        ***/
/***  dvo   1.153   01/16/06    Add pass array arg to SPCSiteMapCheck***/
/***  dvo   1.154   01/17/06    Add HandlerCheckType                 ***/
/***  dvo   1.155   01/20/06    Add CheckForInteractiveProgramChanges***/
/***  dvo   1.156   01/31/06    Change ProgramVerifyCheck to check   ***/
/***                            only at LotStart                     ***/
/***  dvo   1.157   02/27/06    Add HANDLERMAXRETRIES and BADMSGWAIT ***/
/***                            to support retry of handler messages ***/
/***                            expecting responses that get nothing ***/
/***  dvo   1.158   03/29/06    Add IsDutInSocketCE                  ***/
/***  dvo   1.159   04/28/06    Add HandlerGetBinsForSort and        ***/
/***                            HandlerStartAutoRescreen             ***/
/***  dvo   1.160   04/28/06    Add RunTimeSPCRuleCheck to support   ***/
/***                            continuous output of SPCRule fails   ***/
/***  dvo   1.161   04/29/06    HandlerGetTotalPartsTested changed to***/
/***                            support argument for expect 0 units  ***/
/***  dvo   1.162   05/19/06    Update for Linux                     ***/
/***  dvo   1.163   06/19/06    Remove bin_array_size and iomanip.h  ***/
/***                            which were both unused               ***/
/***  dvo   1.164   06/27/06    Add support for Site Map Verification***/
/***  dvo   1.165   06/27/06    Correct sizing of SiteMapSites vars; ***/
/***                            Add swbin arg to SPCSiteMapCheck     ***/
/***  dvo   1.166   06/27/06    Rearrange SiteMapSite variable setups***/
/***                            and add HandlerSiteMapCheck support  ***/
/***  dvo   1.167   09/19/06    Add TINumLoadedSites                 ***/
/***  dvo   1.168   10/23/06    Add savedsitemap to HandlerGetSiteMap***/
/***  dvo   1.169   10/25/06    Make HandlerJamCheckSPC boolean      ***/
/***  dvo   1.170   12/03/06    Change HandlerGetBinsForSort first   ***/
/***                            argument from char* to char          ***/
/***  dvo   1.171   01/12/07    Changes to support PopUpManager      ***/
/***  dvo   1.172   01/19/07    Add HandlerAutoZ                     ***/
/***  dvo   1.173   01/20/07    Add testinprogress to HandlerJam     ***/
/***                            Module calls to prevent polling start***/
/***                            in ProductionMenu                    ***/
/***  dvo   1.174   01/24/07    Support HandlerGuardBand from Site   ***/
/***                            Config file with max of 5 Deg-C      ***/
/***  dvo   1.175   02/13/07    Create and use CurrentLoadBoardID    ***/
/***                            global to avoid need to read from    ***/
/***                            test program memory at arbitrary time***/
/***  dvo   1.176   02/23/07    Clean up signal handling setup code; ***/
/***                            Add IgnoreSignals function and use   ***/
/***                            when LoadFusion is already exiting   ***/
/***  dvo   1.177   03/22/07    Add popupmanagerenable to SiteConfig ***/
/***  dvo   1.178   04/17/07    Change Temp Check to check all zones ***/
/***                            on multizone handlers                ***/
/***  dvo   1.179   05/01/07    Move LaunchPopUpManager to before the***/
/***                            PROGRAM_LOAD event                   ***/
/***  dvo   1.180   05/12/07    Add requiredlotinfotype to SiteConfig***/
/***  dvo   1.181   05/12/07    Add CheckLegalLotInfo                ***/
/***  dvo   1.182   05/13/07    Add CheckForTILotType to read        ***/
/***                            TILotType from lotinfo at load time  ***/
/***                            if available                         ***/
/***  dvo   1.183   05/31/07    Change RetestCheckRoutine to use     ***/
/***                            RescreenStartMethod for logic control***/
/***  dvo   1.184   07/10/07    Fix logic in handling ProgramVerify  ***/
/***                            at LotStart                          ***/
/***  dvo   1.185   07/12/07    Add HandlerDownloadJamStatistics     ***/
/***  dvo   1.186   08/19/07    Make UserInputBuf and UserInputStr   ***/
/***                            local static vars in WaitGetUserInput***/
/***  dvo   1.187   09/02/07    Add TIFusionTesterType variable and  ***/
/***                            FusionTesterTypes list               ***/
/***  dvo   1.188   11/08/07    Change RunTimeSPCRuleCheck to void   ***/
/***                            and move fail processing into the    ***/
/***                            routine                              ***/
/***  dvo   1.189   12/27/07    Implement ProgramUpdateCheck for SPC ***/
/***                            Rule 1D (changes to executable)      ***/
/***  dvo   1.190   03/27/08    Remove HandlerReprobe function       ***/
/***  dvo   1.191   04/06/08    Add PKG, Xd, Yd, TEMP, and JAM to    ***/
/***                            testerprofile reports                ***/
/***  dvo   1.192   05/05/08    Add support for Handler "lot start"  ***/
/***                            and "lot end," needed for Aetrium    ***/
/***  dvo   1.193   05/24/08    Add handlercommlog to SiteConfigVals ***/
/***  dvo   1.194   06/16/08    Add SPCIllegalEntryPoint to fail SPC ***/
/***                            rules for for enVision entry points  ***/
/***                            that are illegal in a TestSPC        ***/
/***                            controlled program (like OVERLAY)    ***/
/***  dvo   1.195   07/09/08    Add CorrelationLockout               ***/
/***  dvo   1.196   10/14/08    Add HandlerCheckAnySPCJam            ***/
/***  dvo   1.197   11/05/08    Add support for DataCheck TestSPC    ***/
/***                            rules                                ***/
/***  dvo   1.198   01/16/09    Add HandlerCheckSiteMapEarlyExit     ***/
/***  dvo   1.199   02/11/09    Change name of HandlerSetInitSiteMap ***/
/***                            to HandlerSetSiteMapVerifyMode       ***/
/***  dvo   1.200   02/11/09    Add HandlerClearSiteMapVerifyMode;   ***/
/***  dvo   1.201   03/02/09    Remove TIOEEPopUpEventTypeStrList    ***/
/***  dvo   1.202   03/16/09    Add ReadAndCheckTestWareDataCheck    ***/
/***  dvo   1.203   04/05/09    Add HandlerCheckSiteMapVerifyMode    ***/
/***  dvo   1.204   05/24/09    Remove unused functions UpdateYield  ***/
/***                            and CheckSegmentFile                 ***/
/***  dvo   1.205   09/20/09    HandlerClearAutoRescreenCategories,  ***/
/***                            HandlerRestoreAutoRescreenCategories ***/
/***                            added                                ***/
/***  dvo   1.206   02/28/10    Changes to support new HandlerDriver ***/
/***                            classes                              ***/
/***  dvo   1.207   03/22/10    Change SPCRules into records with    ***/
/***                            more information                     ***/
/***  dvo   1.208   03/22/10    Rearrange global variables to compile***/
/***  dvo   1.209   04/06/10    Implement several new TestSPC Rules, ***/
/***                            including Gravity Handler rules      ***/
/***  dvo   1.210   04/06/10    Updates for CorrelationLockout OEE   ***/
/***  dvo   1.211   07/28/10    Add hooks to skip Rule 10; Collapse  ***/
/***                            various GTR/GTS/GTVR functions into  ***/
/***                            single functions with GTMode control ***/
/***  dvo   1.212   07/31/10    Remove TICardType ordinal list and   ***/
/***                            change TICard to zstr                ***/
/***  dvo   1.213   08/02/10    Add TWACQueryEQM                     ***/
/***  dvo   1.214   08/05/10    Add TIProbeCard to be used in OEE    ***/
/***  dvo   1.215   08/08/10    Change TWACQueryEQM to boolean       ***/
/***  dvo   1.216   08/08/10    Add response length argument to      ***/
/***                            TWACQueryEQM                         ***/
/***  dvo   1.217   09/11/10    Add HandlerTypeExtension to OEE log  ***/
/***                            handler type                         ***/
/***  dvo   1.218   09/12/10    Add UpdateGTSummary                  ***/
/***  dvo   1.219   09/17/10    Change name of GetGTTotalCount to    ***/
/***                            GetGTRecategorizedTotalCount;        ***/
/***                            Move ProgramPosition to TIStdglobals ***/
/***  dvo   1.220   02/06/11    Code and enable SPC Rules 30B and 30C***/
/***  dvo   1.221   02/16/11    Run rule 1F only at StartOfLot       ***/
/***  dvo   1.222   04/06/11    Support for NoTouch lots             ***/
/***  dvo   1.223   04/07/11    Disable contactor for EndOfLot       ***/
/***                            MiniDiags and BoardCheck             ***/
/***  dvo   1.224   06/23/11    Add CurrentEnabledSiteCount          ***/
/***  dvo   1.225   06/23/11    Add HandlerDisabledSitesCheckSPC;    ***/
/***                            Add requiremxs to SiteConfig record  ***/
/***  dvo   1.226   07/25/11    Fix _next function to avoid warning  ***/
/***  dvo   1.227   07/27/11    Add TesterClockCheckSPC              ***/
/***  phb   1.228   10/27/11    Coverity updates to support other    ***/
/***                            modules                              ***/
/***  dvo   1.229   03/01/12    Add dimension size to extern char    ***/
/***                            variables                            ***/
/***  dvo   1.230   04/19/12    Add SPCUpdateHandlerChucksEnabled    ***/
/***  phb   1.231   06/20/12    Add HandlerTempOffsetRecord,         ***/
/***                            HandlerTempOffsetsRecord and         ***/
/***                            HandlerTempOffset                    ***/
/***  dvo   1.232   07/02/12    Add LegalHandlerIDCheckSPC           ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#ifndef _TISTDGLOBAL_HXX_
#define _TISTDGLOBAL_HXX_

#define LEGACY_BOOLEAN
#include "TIFileIO.hxx"
#include "TITypes.hxx"

#include <stdlib.h>
#include <sys/time.h>
#include <stdio.h>
#include <time.h>
#include <stdarg.h>
#include <string.h>
#include <sys/types.h>
#include <sys/time.h>
#include <unistd.h>
#include <pwd.h>
#include <limits.h>


#include <HandlerDriverList.hxx>
#include "NoTouchLots.hxx"

#include <EVXASupport.hxx>
#include <evxa/EVXA_Structs.hxx>
#include <evxa/ProgramControl.hxx>
#include "debug_goodies.hxx"
#include "zstr.hxx"
#include "cfg_profile.hxx"
#include "event_timeout.hxx"
#include "ReadEnums.hxx"



extern TesterObjectsStruct TesterObjects;
extern HandlerDriver *CurrHandler;
extern NoTouchLots *NoTouchSPCRules;
struct  OperatorVariableRec
{
    char    token[80];
    char    value[80];
    boolean inlotinfo;
    boolean hide;
    boolean autogenerated;
    OperatorVariableRec() { clear(); }
    void clear()
    {
        strcpy(token,"");
        strcpy(value,"");
        inlotinfo = FALSE;
        hide = FALSE;
        autogenerated = FALSE;
    }
    ~OperatorVariableRec() { }
};



struct PgmBinInfo
       { 
        char*    bin_name;
        int      bin_count;
        int      hw_bin;
        boolean  good_bin;
       };

struct SPCHandlerJamRecord
{
        int        jamnumber;
        char       jamstring[10];
};


enum ProgramPosition {StartOfLot, DuringLot, EndOfLot, last_ProgramPosition};
enum LotInfoFileRequired  { DEFAULTLC=0, FABLC=1, ATLC=2 };
enum RescreenStartMethod  { MANUALRESCREEN=0, LOTINFORESCREEN=1, AUTORESCREEN=2 };
enum FusionTesterTypes { FUSION_UNKNOWN, FUSION_DNT, FUSION_VX500, FUSION_VX4, FUSION_VX6, FUSION_FX1 };

struct SiteConfigRecord
{
        int        soaktime;
        int        guardband;
        boolean    popupmanagerenable;
        int        requiredlotinfotype;
        int        handlercommlog;
        boolean    requiremxs;
};


const size_t    DFLT_BUF_SIZE               = 1024;
const int        SUCCESS_EXIT                = 0;
const int        FAILURE_EXIT                = 1;
const int        REMOTE_EXIT                 = 2;
const char        STR_OPENS_RESULT[]            = "TIOpensResult.Meas";
const char        STR_BOARDCHECK_RESULT[]        = "TIBoardCheckResult.Meas";
const char        STR_MINIDIAGS_RESULT[]        = "TIMiniDiagsResult.Meas";
const evo_flow_entry_point    BOARDCHECK_FLOW    = EVOF_USR_DEF_0; 
const evo_flow_entry_point    CLO_GENERATE_FLOW  = EVOF_USR_DEF_1; 
const evo_flow_entry_point    CLO_VERIFY_FLOW    = EVOF_USR_DEF_2; 
const evo_flow_entry_point    MINIDIAGS_FLOW    = EVOF_USR_DEF_9;
const char        STR_EVXA_FAIL[]                = "ProgramControl function failed";
const char        ERR_EVXA_FAIL__sd[]            = "ProgramControl function %s failed: status=%d";
const long        BETWEEN_PROGRAMS_TIMEOUT    = 1800;      // seconds, or 30 minute
const char        STR_ERROR_BANNER[]            = "ERROR:";

const int     STD_HANDLER_SOAK_TIME     = 180;  // seconds
const int     HANDLER_SOAK_TIME_90      = 90;   // seconds
const int     HANDLERTEMPGUARD		= 2;    // Deg-C
const int     MAXHANDLERTEMPGUARD       = 5;    // Deg-C
const int     SECS_PER_MINUTE           = 60;   // seconds
const int     SECS_PER_HOUR             = 3600; // seconds
const int     MaxNumOfOffsets           = 8;    

const int     MAX_OPERATOR_VARIABLES          = 512;
const long    HEARTBEATTIMEOUT = 300000L;         // Check for EIM OEE events every 5 minutes regardless

extern char TIHandlerTypeExtension[20];
extern char TIHandlerID[20];
extern char TIHandlerSWRev[20];
extern char TesterName[80];
extern char DataViewerName[80];
extern long DataViewerPID;



const char        EV_ENUM_FILE_NAME[]        = "enums.evo";
const int        INT_UNDEF_VALUE            = INT_MAX;
//const int        EXIT_FAILURE            = 1;
const int        BAD_TEST_TEMP            = INT_UNDEF_VALUE;

#define NOT_IMPLEMENTED(s) cerr << __FILE__ << ":" << __LINE__ << " - " << (s) << " NOT IMPLEMENTED\n";
#ifdef DEBUG
#    define DBG_NOT_IMPLEMENTED(s) cerr << __FILE__ << ":" << __LINE__ << " - " << (s) << " NOT IMPLEMENTED\n";
#else
#    define DBG_NOT_IMPLEMENTED(s)
#endif


#define output cout
#define ord(val) static_cast<int>(val)



typedef int HardBin;
typedef int SoftBin;
typedef    const char* HandlerString;


extern const char* TILotTypeStrList[];
extern const char* TIFabSiteStrList[];
extern const char* TIHandlerStrList[];
extern const char* TIMotherBoardTypeStrList[];
extern const char* TIOEEEventTypeStrList[];
extern boolean     IsLegalPopUpEvent(int);



// Functions to manipulate TITypes list

const char* TILotTypeStr(int index);
const char* TIFabSiteTypeStr(int index);
const char* TIHandlerTypeStr(int index);
const char* TITestSiteTypeStr(int index);
const char* TITestAreaTypeStr(int index);
const char* TIOEEEventTypeStr(int index);
const char* TIOEEPopUpEventTypeStr(int index);

int TIOEEEventTypeValue(const char* compareval);


extern TIHandlerType    TIHandler;




struct TITestTimeRecord
{
    int        unitstested;
    double    averagetesttime;
    double    mintesttime, maxtesttime; // us
};

extern char StdProgRev[];

extern EVX_STATE ignorestates[];

enum ProgLoadState {NOT_PROGRAM_LOADING = FALSE, PROGRAM_LOADING = TRUE};


extern FusionTesterTypes TIFusionTesterType;
extern boolean    LocalSiteFileFound;
extern boolean    TIMeasure;
extern boolean    TIProdLog;
extern boolean    TIScreenPrint;
extern boolean    TIIgnoreFail;
extern boolean    TIEngMode;
extern boolean    TICharLog;
extern boolean    TIDebug;
extern boolean    TIPrintPass;
extern boolean    TIExitOnFirstFail;
extern boolean    TITestSetFuncFailed;
extern boolean    ManualStart;
extern boolean    SPCRulesEnabled;

// set_of_enum(TIHandlerType) TIHandlerList;
// set_of_enum(TIHandlerType) TIProberList;
// set_of_enum(TIHandlerType) TestWareProberList;

extern TILot                TILotType;
extern TIFabSiteType        TIFabSite;
extern TITestSiteType       TITestSite;
extern TITestAreaType       TITestArea;
extern char                 TITestAreaString[80];
extern char                 TITestType[80];
extern char                 TITestTemp[40];
extern int                  TITestTempValue;
extern char                 TIDeviceType[80];
extern zstr                 TICard;                      /* Used for Probe Card type */
extern zstr                 TIProbeCard;                 /* Used for Probe Card ID */
extern zstr                 TIOperatorName;              /* Used for name      */
extern zstr                 TIFELot;                     /* Diffusion lot #    */
extern zstr                 TISMS370Lot;                 /* I2D lot #          */
extern zstr                 TWProgName;                 /* Used For test program name  */
extern int                  TIWorkCenter;                /* PTSS/SMS logpoint  */
extern int                  TIUTT;                       /* Units to test      */
extern TIOEEEventType       TICurrentProfileStatus;
extern zstr                 TITesterSWRev;
extern boolean              TILotTestActive;
extern int                  TIOutlierLimit;
extern char                 programloadtimestr[];
extern int                  TINumLoadedSites;
extern int                  TIHandlerTempOffset;

//OpensTestStatusType OpensTestStatus;
extern boolean              OPENSOCKETFAIL;
extern boolean              ParallelTestEnable; 
extern boolean              testing;                             /* Used in USERINTERFC*/
extern int                  headnumber;                          /* Used to store Head#*/
extern char                 headnumberstr[10];                   /* Store headnumber as a string */
extern int                  handlernumber;                       /* Store handler#     */
extern zstr                 programname;                         /* Used to store program*/
extern zstr                 fabsite;                             /* Fab site           */
extern time_t               lotstarttime;                        /* wallclock start time*/
extern time_t               programloadtime;                     /* wallclock load time*/
extern zstr                 devicetype;                          /* Store device type  */
extern char                 deviceprogram[80];                   /* Shortened program name*/
extern zstr                 username;                            /* User logged in     */
extern boolean              programloaded;                       /* Set after load     */
extern boolean              setupscomplete;                      /* Set in UserInterface*/
extern zstr                 handlertypestring;                   /* Handler type for dlog */
extern boolean              productioncontrol;                   /* From ENV variable  */
extern boolean              noHIBoption;                         /* Handler control    */
extern char                 CurrentLoadBoardID[80];              /* Current LBID in use*/
extern int                  CurrentEnabledSiteCount;             /* Current number of handler sites enabled */
extern TIOEEEventType       PreviousHandlerTimeoutEvent;         /* Keep track of handler timeout events */
extern char                 TISMSDeviceName[80];
extern char                 TesterProfileDeviceName[80];
extern int                  TIPackageType;
extern int                  prevdiecnt;
extern zstr                 prevdiestr;

extern int                  TIDIMX;
extern int                  TIDIMY;
extern char                 TIPKG[20];

extern boolean              PopUpManagerOK;                      /* Keep track of PopUpManager status */
extern time_t  PUMLaunchTime;




enum MiniDiagsLimitsType
{
    FunctionalVerification,
    LongFunctionalVerification, 
    MaintenanceVerification,
    LongMaintenanceVerification,
    QuickSpecVerification,
    SpecVerification
};

struct MiniDiagsStatusType
{
    boolean        mdresult;
    time_t        mdtime;
};

extern MiniDiagsStatusType MiniDiagsStatus;

//!!! need bodies
extern boolean    TIHandlerIsInitialized;

// TestWare
extern boolean    TestWareSegmentOpen;
// TW funcs
void TestWareNewSegment();
void TestWareEndSegment(const char* lecstr);


enum HandlerFunctionEnum
{
    HNDLR_SOCKET_DELAY
};

enum HandlerProtocolType 
{
    HIB,RS232,GPIB,TWAC
};

enum LotInformationChangeType
{
   ProgramLoad, ChangeLot, ChangeAll, NewLotInfo
};

extern HandlerProtocolType HandlerProtocol;


template<class T> class array
{
public:
                  array(size_t max_size,  size_t offset = 0)
                  {
                    _index = 0;
                    _size = max_size + (offset == 0) ? 0 : 1;
                    _array = new T[_size];
                  }
                  ~array()
                  {    delete[] _array;
                  }
    T             value(size_t n) const
                  {    ASSERT(n < size());
                    return _array[n];
                  }
    T             value() const        { return _array[_index]; }
    void          value(size_t n, T val)
                  {    ASSERT(n < size());
                    _array[n] = val;
                  }
    void          value(T val)        { _array[_index] = val; }
    void          first()                { _index = 0; }
    void          next()                { if (!is_done()) { _index++; } }
    boolean       is_done() const        { return (index() == size()) ? TRUE : FALSE; }
    boolean       is_last() const        { return is_done(); }
    size_t        index()    const        { return _index; }
    void          index(size_t n)        { ASSERT(n < size()); _index = n; }
    size_t        size() const        { return _size; }
    size_t        capacity() const    { return _size; }
    array&        operator++()        { next(); return *this; }
    T             operator[](size_t n) const { return value(n); }
    T&            operator[](size_t n){ return value(n); }
    T             operator*()            { return _array[_index]; }
    void          fill(T val)            { for (first(); !is_done(); next()) { value(val); }}
private:
    size_t        _size;
    size_t        _index;
    T            *_array;
};


#include "TestFlags.hxx"




// FUNCTION PROTOTYPES
boolean     OnHardware();
inline boolean     OnSimulator() { return OnHardware() ? FALSE : TRUE; }
void               Loadignorestates();
// Menus.cxx
void        ProductionMenu();
void        EngineeringMenu();
void        ModifySetupMenu(boolean& changes);
void        RandMMenu();
void        PopUpMenu(double timeouttime, TIOEEEventType &oeeevent, time_t timeval, boolean progload = FALSE);
void        HandlerTestMenu();
//void      OneBin(boolean looping, HardBin binnum, SoftBin softbin);
void        ProductionRun(boolean& looping);
void        ContinuousBin();
void        SequentialBin();
void        loopbinname();

// OperatorInterface.cxx
boolean     RunOperatorSetup(LotInformationChangeType ctype);
boolean     LoadTestProgram();
void        DeleteAndExit(int exittype, const char* profilestr);
void        SelectNumOfSites();
int         check_select(fd_set &read_fd, int &fd_handled, int &stateSockId );
void        TIStandardUserInterface();
boolean     TIStandardOperatorSetupDialog(LotInformationChangeType ctype, boolean lotinfofound);
void        ClearOperatorVariables(boolean savelotinfodata = FALSE);
boolean     CheckStateNotifications(int stateSockId, fd_set &read_fd, int &fd_handled);
void        IgnoreSignals();

// LotControl.cxx
TIScreenType          GetCurrentTIScreenType();
void                  SetCurrentTIScreenType(TIScreenType screentype);
const char*           HandleSpecialStringValues(const char *strval);
void                  ClearGlobalSpecs();
void                  CheckForTILotType();
int                   CheckForLotInfo();
boolean               CheckLegalLotInfo(int lotinfotype);
void                  SendLotInfoPMessage(const char*);
void                  ProcessLotInfo();
void                  DoAutoRescreen();
boolean               ReadLotInfoFile(const char* file_name, boolean deletefile = TRUE);
boolean               DeleteLotInfoFile(const char* file_name, boolean interactive = FALSE);
char*                 GetTWLotInfoVersion();
TWLotControlEventType GetTWLotControlEvent();
TIScreenType          GetTWLotControlScreenType( const char* ScreenTypeName);
int                   GetRescreenValues(char* twrescreenstr);
void                  InitHandlerTempOffsets();
void                  CheckForTempOffsets();
boolean               VerifyHandlerOffset();

// SPC.cxx
void        PassSPCRule(TISPCRuleTypes ruletype);
void        FailSPCRule(TISPCRuleTypes ruletype, const char* failstr, ...);
boolean     CheckSPCRule(TISPCRuleTypes ruletype);
boolean     CheckSPCRuleImplemented(TISPCRuleTypes ruletype);
void        InitializeAllSPCRuleRecords();

void        ProgramVerifyAtProgramLoad();
void        LASkipRulesInitialize(const boolean progload);
void        SPCRulesEnabling(const boolean progload);
void        SPCRulesMidLot(int totaltested, int numsites);
void        SPCRulesEndLot(const char* lcestr, boolean doR10);
int         FirstPassCountCheckSPC(const int limit);
void        RetestCheckRoutine(int rescreencontroltype);
void        HandlerCheckSPC(ProgramPosition position);
void        LoadBoardCheckSPC(ProgramPosition position);
void        ProgramCheckSPC(boolean afterlotstart, ProgramPosition position);
void        SPCIllegalEntryPoint(const char *epmsg);
void        TesterCheckSPC(ProgramPosition position);
void        HandlerBinCheckSPC(boolean testinprogress);
void        HandlerSortCheckSPC(boolean testinprogress);
void        RunMiniDiagsAndBoardCheck(ProgramPosition position);
void        WaitForHandler();
boolean     EngineeringToolsCheckRoutine();
boolean     ProgramVerifyCheckRoutine();
boolean     ProgramModificationCheckRoutine();
boolean     ProgramUpdateCheckRoutine();
void        LogSPCRuleFail(const char* rulenum, const char* rulestring, ...);
void        LogYieldRuleFail(int failbin, float avgyield, const char* logstring);
void        CheckRetestUTT(int unitstested);
void        SPCUpdateHandlerChucksEnabled(ProgramPosition position);
void        SPCSiteMapCheck(const int* serial, int array_size, const int *swbin, const int *hwbin, const int *pass, boolean testinprogress);
void        SPCSiteMapCheckInit();
boolean     HandlerCategoryCheckSPC();
boolean     HandlerSecurityLevelCheckSPC(ProgramPosition position);
boolean     HandlerDisabledSitesCheckSPC(ProgramPosition position);
boolean     HandlerEnabledSitesCheckSPC(ProgramPosition position);
boolean     TesterClockCheckSPC();
boolean     LegalHandlerIDCheckSPC(char* handleridstr);
int         GetGTBinCounter(int bin, int gtmode);
int         GetGTRecategorizedTotalCount(int gtmode);
int         GetGTBinSummaryCounter(int bin, int gtmode);
int         GetGTTotalSummaryCount(int gtmode);
void        ClearGTCounters();
void        ClearGTSummaryBinCounters(int hardbin);
void        ClearGTSummaryCounters();
void        SPCProcessGT();
void        UpdateGTSummary();


extern boolean     SiteMapCheckDone;
extern boolean     SiteMapCheckInitialized;
extern boolean     SiteMapCheckInitDone ;
extern int         SiteMapNumSites;
extern int         SiteMapNumHandlerSites;
extern char        SiteMapCheckSavedSiteMap[HANDLERSTRSIZE];
extern boolean     SiteMapSitesAvailable[MAX_SITE_PLUSONE];
extern boolean     SiteMapSitesChecked[MAX_SITE_PLUSONE];
extern int         SiteMapSiteBin[MAX_SITE_PLUSONE];
extern int         SiteMapSitesPreviousSoftBin[MAX_SITE_PLUSONE];

const  int SVCNUM = 4;   // number of units for the svc command

//TIStdglobal.cxx
void            TIWaitDelay(int delay);

//OEE.cxx
void SaveCurrentOEEEvent(TIOEEEventType event);
TIOEEEventType GetCurrentOEEEvent();
char GetOEELotChar();
void ProgramLoadProfile(const char* outstring);
double GetNoProgramIdleTime(int &eventval);
void TesterProfileCR();
void TesterProfile(const char* profilemsg, TIOEEEventType profileval);
void TesterProfileDateTime(const char* profilemsg, TIOEEEventType profileval, time_t timeval);
boolean GetEIMTesterProfileEvents();
time_t LaunchPopUpManager();
boolean CheckPopUpManager(time_t starttime);
void HandlerProfile();



boolean      LASkipRulesCheck(const char* lcestr, boolean doR10);
void         RunTimeSPCRuleCheck();
boolean      HandlerDoorsCheckSPC(const char *jamstr, int jamnum);
void         SPCAbortLot(); 

const int    TesterSPCRunRate = 240;          /* Hours allowed since last TesterSPC run */
const int    TesterSPCHandlerTimeOut = 150;   /* Seconds allowed before failing for HandlerTimeout */
const int    YieldMonitorCount = 50;          /* Number of units in yield monitor groups*/
const int    YieldGroupsToKeep = 8;           /* Number of yield groups to keep */
const int    TestSPCUTTRuleLimit = 2;         /* Percent variation from expected UTT allowed */





// TIHandlerInterface.cxx
void        SetTIHandler (const char * handlername);
boolean     HandlerCheckSPCJamFail(const char *jamstr, int jamnum);
boolean     HandlerCheckAnySPCJam(const char *jamstr, int jamnum);
boolean     HandlerJamCheckSPC(const char* jamstr, int jamnum, boolean pmenu = FALSE);
void        TestWareDataCheckSPC(int tdcodestatus, char* tdcodestr);
int         ReadAndCheckTestWareDataCheck();
void        CTCS_Check();
void        SPCProductionRoutines();
void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char* inquiry);
boolean     TWACQueryEQM(const char* inquiry, char* result, int resplen, bool emptyOK=TRUE);
void        HandlerSendTestWarePMessage(const char* msgtag, const char* message, const boolean immediate = FALSE);
boolean     HandlerJamCoreModule(const char* jamstr, const char* reason, boolean testinprogress);
boolean     HandlerJamOutputModule(const char* jamstr, const char* reason, boolean testinprogress);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);
int         ParseMultiTestYieldString(const char *handlerstring, int *summary, int maxbin);
void        DoHandlerTimeoutHeartBeat(const char* testerprofilestr, TIOEEEventType handlerstatus);
void        DoHandlerAutoZ(boolean testinprogress);
void        HandlerTimedOut(boolean logstopstart);
boolean     HandlerHasNoParts();
void        HandlerInitialSetups();
void        HandlerUpdateID();
void        HandlerGetTypeExtension();

void            KillRogueProcesses();
boolean     CheckForInteractiveProgramChanges();

// CorrelationLockout.cxx
boolean     GenerateCorrelationLockoutData();
boolean     VerifyCorrelationLockoutUnit();
boolean     LoadTimeCorrelationLockoutCheck();
boolean     OperatorVerifyCorrelationLockoutUnit();

// misc inlines
inline boolean IsNullStr(const char* str)
{    return (!str || *str == '\0') ? TRUE : FALSE;
} 

inline const char* NullChk(const char* str)
{    return str ? str : "";
} 

//!!! unimplmented
inline void            VerifyGoodUnits() { NOT_IMPLEMENTED("VerifyGoodUnits");}
inline void            ZSetup() {  NOT_IMPLEMENTED("ZSetup");}



// OperatorVariable
extern int OperatorVariableIndex;
extern OperatorVariableRec OperatorVariable[MAX_OPERATOR_VARIABLES];


/*****************************************************************************
* *** SetOperatorVariable ***
*
*  DESCRIPTION: Sets an OperatorVariable. If it does not exist then it is
*    added to the list. If the flags string is not NULL or an empty string
*    it is used to set flags if it contains certain strings.
*    Currently supported specifiers:
*        "initall"   - Reset all flags; this is evaluated first so that
*                      "initall inlotinfo" will set inlotinfo TRUE
*        "inlotinfo" - Set inlotinfo TRUE
*        "hide"      - Set hide TRUE (not displayed to user)
*    Returns the OperatorVariable index.
*****************************************************************************/
int SetOperatorVariable(const char* tag, const char* value, const char* flags = "");
/*****************************************************************************
* *** SelectOperatorVariable ***
*
*  DESCRIPTION:
*    Checks the parameter argument; if it has already been set then the function
*    returns the index; otherwise it returns the next available index.
*    Sets the current OperatorVariable.
*****************************************************************************/
int SelectOperatorVariable(const char* tag);
/*****************************************************************************
* *** GetOperatorVariableIndex ***
*
*  DESCRIPTION:
*    Checks the parameter argument; if it has already been set then the function
*    returns the index; otherwise if allocate is true it returns the next
*   available index, or if allocate is false it returns 0 (the dummy index).
*****************************************************************************/
int GetOperatorVariableIndex(const char* tag, bool allocate = false);
// iterators and access routines for OperatorVariable array
// The iterators will set the current (selected) variable
// All of this should be encapsulated in a class
void FirstOperatorVariable();
void NextOperatorVariable();
bool IsLastOperatorVariable();
bool IsMoreOperatorVariable();
//    Set which is the currently selected variable
void SelectOperatorVariable(int index);
//    Get the currently selected variable
OperatorVariableRec& CurrentOperatorVariable();
// Get value string for the named variable or empty string if unset.
const char* GetOperatorVariableValue(const char* tag);
// Returns the value string for the indexed variable
const char* GetOperatorVariableValue(int index);


// streamline some common ops
inline void BuildFileNameString(char* filename, const char* basenamestr)
{    BuildFileNameString(filename, basenamestr, TesterName, headnumber, OnSimulator());
}
class TPTIFileName : public TIFileName
{
public:
    TPTIFileName() { }
    TPTIFileName(const char* base_name, const char* tester_name = TesterName,
                 int headnum = headnumber, boolean simmode = OnSimulator()) :
                 TIFileName(base_name, tester_name, headnum, simmode)
    {
    }
    ~TPTIFileName() { }
};


struct LASkipRulesType
{
    boolean rulestatus;
    boolean ruleimplemented;
    char    rulenumber[20];
    char    rulename[50];
};


extern LASkipRulesType TISPCRules[LastTestSPCRule];


struct HandlerTempOffsetRecord
{
   TIHandlerType  offset_hndlr_type;
   int            offset_temp;
};


struct HandlerTempOffsetsRecord
{
   boolean        offsetenabled;
   struct HandlerTempOffsetRecord  offsetvalues[MaxNumOfOffsets];
};  

extern HandlerTempOffsetsRecord HandlerTempOffsets;

#endif // _TISTDGLOBAL_HXX_
