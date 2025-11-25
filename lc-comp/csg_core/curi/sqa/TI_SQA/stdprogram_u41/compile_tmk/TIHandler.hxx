
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIHandler.hxx                
        VERSION NO.     : 2.79
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 10/17/12 18:35:35
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIHandler.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIHandler.hxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.0     04/27/00    First SCCS release of Fusion stdprog ***/
/***   dvo  1.1     04/27/00    Change name to TIHandler             ***/
/***   dvo  1.2     04/27/00    Unique name for SCCS string var      ***/
/***   msh  1.3     06/16/00    Add InstanceCount                    ***/
/***   dvo  1.4     07/25/00    Add define VX250 for R10.5.2         ***/
/***        1.5     10/07/00    Final major changes from LTX         ***/
/***   dvo  1.6     10/07/00    Eliminate static char SCCS line      ***/
/***   dvo  1.7     12/20/00    Add TesterName                       ***/
/***   dvo  1.8     12/21/00    Fix size of TesterName, HostName     ***/
/***   dvo  1.9     12/21/00    Delete DumpParts                     ***/
/***   dvo  1.10    12/21/00    Delete AutoStart boolean             ***/
/***   dvo  1.11    01/04/01    Add HandlerTypeStr                   ***/
/***   dvo  1.12    01/07/00    Remove PutStr, it hangs              ***/
/***   dvo  1.13    01/07/00    Remove the Pop error window support  ***/
/***   dvo  1.14    01/15/01    Delete PrintStatistics boolean       ***/
/***                            control, we always want it           ***/
/***   dvo  1.15    01/15/01    Make global EndOfUnitString buffer   ***/
/***   dvo  1.16    03/29/01    Eliminate OneShotTimer               ***/
/***   dvo  1.17    03/29/01    Eliminate DEBUG_TEST_SIM             ***/
/***   dvo  1.18    03/29/01    Add ManualStartTest to prevent user  ***/
/***                            manual start from starting polling   ***/
/***   dvo  1.19    03/30/01    Move LogMsg to TIFileIO.hxx          ***/
/***   dvo  1.20    03/30/01    Add LogMsg back, call LogHandlerMsg  ***/
/***   dvo  1.21    04/03/01    Add PassArray for P/F results by unit***/
/***   dvo  1.22    04/07/01    Add TWACProber of class TWAC         ***/
/***   dvo  1.23    05/16/01    Change HandlerType to TIHandlerType  ***/
/***   dvo  1.24    05/16/01    Added in new TWAC functionality      ***/
/***   dvo  1.25    05/17/01    Added all TWAC responses             ***/
/***   dvo  1.26    05/17/01    Fix instatiation of TWACProber       ***/
/***   dvo  1.27    05/17/01    Make calls to TestWare functions     ***/
/***   dvo  1.28    05/18/01    First round of debugging on hardware ***/
/***   dvo  1.29    05/30/01    Add TestWareRecv                     ***/
/***   dvo  1.30    06/01/01    Add more TWAC instructions (Auto-Z)  ***/
/***   dvo  1.31    06/05/01    Update size of TWACValidRequests and ***/
/***                            TWACRespFunctions arrays for new     ***/
/***                            Auto-Z functions                     ***/
/***   dvo  1.32    08/11/01    Add support for TesterProfile/OEE;   ***/
/***                            Add InitSiteVariables for site bug   ***/
/***                            when reinitializing EIM              ***/
/***   dvo  1.33    08/12/01    Increase DATA_REC_BUF_SIZE to 2048 to***/
/***                            handle pending OEE messages and add  ***/
/***                            variable PendingOEEMessages          ***/
/***   dvo  1.34    08/19/01    Add ProfileCountingEnabled           ***/
/***   dvo  1.35    08/19/01    Add EndOfUnitBuffer                  ***/
/***   dvo  1.36    08/30/01    Writie out WaferID, X, and Y         ***/
/***   dvo  1.37    08/30/01    Add GetTesterSublot                  ***/
/***   dvo  1.38    08/30/01    Fix GetTesterSublot                  ***/
/***   dvo  1.39    09/13/01    Add support for FT TestWare interface***/
/***   dvo  1.40    10/02/01    Add support for FT TestWare interface***/
/***   dvo  1.41    10/03/01    Implement TestTimeProfile            ***/
/***   dvo  1.42    10/04/01    Add EndOfUnitStringReady             ***/
/***   dvo  1.43    10/25/01    Remove all config file support       ***/
/***   dvo  1.44    10/25/01    Change "start" function to return and***/
/***                            start a TestStart countdown timer;   ***/
/***                            select 0ms PostBinDelay for all but  ***/
/***                            RS232 handlers                       ***/
/***   dvo  1.45    11/25/01    Put in TestWare state monitor        ***/
/***   dvo  1.46    12/31/01    Increase size of TITestTimeRecord to ***/
/***                            MAX_HANDLER_BIN+1 to account for     ***/
/***                            array position 0                     ***/
/***   dvo  1.47    01/30/02    Modify AddTWProgramExpressions to    ***/
/***                            support converting value to uppercase***/
/***   dvo  1.48    01/30/02    Add support for TWPDL output         ***/
/***   dvo  1.49    01/30/02    Add GetSoftBinName                   ***/
/***   wbb  1.50    03/26/02    Add Reference Vector/TWAC support    ***/
/***   msh  1.51    04/01/02    Make PendingOEEMessages a zstr.      ***/
/***   dvo  1.52    05/09/02    Add HandlerID, HandlerSWRev          ***/
/***   dvo  1.53    05/23/02    Add IsBlankStr, use to prevent TW log***/
/***                            of blank values                      ***/
/***   dvo  1.54    05/24/02    Create PendingOEEMessage with large  ***/
/***                            buffer size                          ***/
/***   dvo  1.55    05/27/02    Add ReadTesterBinCounters            ***/
/***   dvo  1.56    06/03/02    Change ERROR_BUF to 8192 bytes       ***/
/***   dvo  1.57    06/13/02    Delete ReadTesterBinCounters         ***/
/***   dvo  1.58    07/27/02    Add HandlerBinStringCat; add verify  ***/
/***                            control to HandlerSet                ***/
/***   dvo  1.59    07/28/02    Add variables for reinsert control   ***/
/***   dvo  1.60    07/29/02    Add capability for auto-reinsert, but***/
/***                            does not look like enVision supports ***/
/***                            it right. Turned off for now.        ***/
/***   wbb  1.61    07/29/02    add autoZ log for 3D cont.           ***/
/***   dvo  1.62    08/03/02    Add support for HandlerReprobe       ***/
/***   dvo  1.63    09/11/02    Add support to inhibit selected BINs ***/
/***                            from auto-reprobe                    ***/
/***   dvo  1.64    10/31/02    Do reinsert for SoftBin <= 0 (reset) ***/
/***   wbb  1.65    12/05/02    Add global ReInsertUnit              ***/
/***   wbb  1.66    12/05/02    Remove ReInsertUnit                  ***/
/***   dvo  1.67    01/28/03    Add UnitStartTime                    ***/
/***   dvo  1.68    03/15/03    Add CheckProgramStart                ***/
/***   dvo  1.69    04/01/03    Add global DataProcessingEvent       ***/
/***   dvo  1.70    04/03/03    Turn off some log in CheckForReprobe;***/
/***                            Move start/restart in TIStartTest    ***/
/***   dvo  1.71    07/31/03    Add support for TestWare P messages  ***/
/***   dvo  1.72    08/02/03    Add ProgramLoadComplete variable     ***/
/***   dvo  1.73    08/02/03    Add UnitWaitAfterMenu variable       ***/
/***   dvo  1.74    08/16/03    Add ClearStopReasons for profile data***/
/***   dvo  1.75    08/24/03    Finish debug of TestWare P messages  ***/
/***   dvo  1.76    08/24/03    Change EndOfSegmentPMsg approach. Use***/
/***                            new arg (EMsgOnly) to control when   ***/
/***                            we send it, turn off in ExtIntfExit  ***/
/***   dvo  1.77    09/07/03    Add TESTING_END/BEGIN heartbeat      ***/
/***   dvo  1.78    09/15/03    Add support for Datalog timer        ***/
/***   dvo  1.79    12/09/03    Pass softbinname to MakeTWEndOfUnit  ***/
/***                            to save time during indexing         ***/
/***   dvo  1.80    12/24/03    Additional TestWare error logging    ***/
/***   dvo  1.81    01/24/04    Add TesterProfileClearCurrent        ***/
/***   dvo  1.82    02/25/04    Add HandlerGetChuckID                ***/
/***   msh  2.1     03/09/04    Remove unused variables SiteArray,   ***/
/***                            SerialArray, HwBinArray, SwBinArray, ***/
/***                            PassArray, BinningArraySize,         ***/
/***                            PollingToggle; Make various          ***/
/***                            declarations use const char* instead ***/
/***                            of char*; Add NotifyUser function;   ***/
/***                            Add TITesterProfileRecord::clear();  ***/
/***                            Add TITestTimeRecord::clear();       ***/
/***                            Add WaitingResponse.                 ***/
/***   dvo  2.2     03/14/04    Add HandTestHandler to HandlerComm   ***/
/***                            class list                           ***/
/***   dvo  2.3     03/20/04    Add TWACInFile/TWACOutFile to support***/
/***                            new (no crash) TWAC startup process  ***/
/***   dvo  2.4     04/04/04    Add TWACZListACK                     ***/
/***   dvo  2.5     04/09/04    Add support for sending complete P   ***/
/***                            messages from the EVXA program; Add  ***/
/***                            TWLOTDEF to the S message            ***/
/***   dvo  2.6     05/02/04    Add program arg to CheckForReprobe   ***/
/***   dvo  2.7     05/06/04    Add support for LOT_CLOSE messages   ***/
/***   dvo  2.8     05/09/04    Add support for P messages from EVXA ***/
/***                            program; SPC_STATUS in E message     ***/
/***   dvo  2.9     06/16/04    Add wafer soak time for high temp    ***/
/***   dvo  2.10    07/26/04    Add wait argument to HandlerVerify   ***/
/***   dvo  2.10    08/01/04    Add EMsgOnly arg to MakeTWEndOfSeg   ***/
/***   wbb  2.12    08/08/04    Add Intocontactor for Yokogawa       ***/
/***   dvo  2.13    08/28/04    Add SetUpTIHandler                   ***/
/***   dvo  2.14    08/30/04    Add default string to Resetting args ***/
/***   dvo  2.15    10/08/04    Add TWXcoordinate and TWYcoordinate  ***/
/***   dvo  2.16    10/24/04    Add support for external function    ***/
/***                            LogError to allow TIFileIO to use    ***/
/***                            LogError in all use circumstances    ***/
/***   dvo  2.17    11/19/04    Add HandlerGetDeviceID               ***/
/***   dvo  2.18    11/21/04    Force LOT_CLOSE=ABORT if no D message***/
/***                            sent                                 ***/
/***   dvo  2.19    11/23/04    Add FindNumberInResponse             ***/
/***   dvo  2.20    12/03/04    Fix TestWareCheck to return TRUE for ***/
/***                            initialization, but return correct   ***/
/***                            status of TestWare at other times    ***/
/***   dvo  2.21    12/04/04    Add EnvironmentCompare               ***/
/***   dvo  2.22    01/03/05    Log message if handler presents unit ***/
/***                            in a site not enabled by program     ***/
/***   dvo  2.23    01/12/05    Change DATA_REC_BUF_SIZE to 1024;    ***/
/***                            Add TestInProgress                   ***/
/***   dvo  2.24    02/01/05    Add starttype string argument to     ***/
/***                            CheckProgramStart                    ***/
/***   dvo  2.25    02/07/05    Add multisite extensions to Code 19  ***/
/***   dvo  2.26    03/06/05    Add site arg to CheckForReprobe      ***/
/***   dvo  2.27    03/06/05    Decrease MAX OEE string to 1024      ***/
/***   dvo  2.28    05/13/05    Add UNIT_INDEX_TIME to TW output     ***/
/***   msh  2.29    06/03/05    Add SendTWPDLPMessageData            ***/
/***   dvo  2.30    11/03/05    Fix UNIT_INDEX_TIME bugs             ***/
/***   dvo  2.31    02/27/06    Add HandlerErrorClear                ***/
/***   dvo  2.32    03/04/06    Add ExtIntfBefore/AfterCalibration;  ***/
/***                            Add HandlerRetract/InsertAllDevices  ***/
/***   dvo  2.33    04/01/06    Add responseNeeded to HandlerQuery   ***/
/***   dvo  2.34    04/03/06    Change TWACProcessRequest to int     ***/
/***   dvo  2.35    04/24/06    Reduce max OEE messsage size to 960  ***/
/***   dvo  2.36    04/30/06    Add support for calculating correct  ***/
/***                            X, Y, TW_X, and TW_Y values for      ***/
/***                            multisite and pass back to stdprog   ***/
/***                            variables in multisite syntax        ***/
/***   dvo  2.37    05/04/06    Linux compile updates                ***/
/***   dvo  2.38    07/18/06    Add HandlerCommLog                   ***/
/***   dvo  2.39    09/19/06    Add HandlerManageReprobeSites        ***/
/***   dvo  2.40    10/04/06    Convert WaferIDs from TSMC, UMC to TI***/
/***                            format, log in ESDA_ID, and save in  ***/
/***                            TIWaferID                            ***/
/***   dvo  2.41    11/10/06    Add function for HandlerAutoZ support***/
/***   dvo  2.42    12/11/06    Correct DL start/stop to correctly   ***/
/***                            handle multisite setups.             ***/
/***   dvo  2.43    01/18/07    Add CheckForUnitsP849 to do more     ***/
/***                            complex "CE" management, including   ***/
/***                            dealing with any handler-specific    ***/
/***                            idiosyncracies                       ***/
/***   dvo  2.44    01/20/07    Add support for HandlerAutoZ         ***/
/***   dvo  2.45    02/01/07    Add Cycles and Site Yield to Code 19 ***/
/***   dvo  2.46    02/01/07    Fix bugs in Cy and SiteYield code    ***/
/***   dvo  2.47    03/02/07    Add ConvertUMCWaferNumber            ***/
/***   dvo  2.48    03/28/07    Add TestWareState NoMessage          ***/
/***   dvo  2.49    05/31/07    Add WAIT/NOWAIT option to PutTWData  ***/
/***                            and TestWareComm                     ***/
/***   dvo  2.50    09/28/07    Eliminate SaveReprobeBin reinit for  ***/
/***                            all insertions excpet first insert to***/
/***                            get RETEST_FLG correct; Change logic ***/
/***                            to send BIN message only if all sites***/
/***                            are not reinserted due to handler    ***/
/***                            capability limitation; Correct the   ***/
/***                            average test time calculations to    ***/
/***                            use the value in ProfileReprobeTest  ***/
/***                            for reprobe units; Prevent averaging ***/
/***                            of index time for reprobe units      ***/
/***   dvo  2.51    03/26/08    Add LH4, Matrix, LT935, LT9730, and  ***/
/***                            55V8 handler types                   ***/
/***   dvo  2.52    05/06/08    Fix newly introduced INDEX time bug  ***/
/***                            in HeartBeat checking code           ***/
/***   dvo  2.53    09/04/08    Changes for R15.2.0 compatibility    ***/
/***   dvo  2.54    10/14/08    Add TestWareBinAllUnits and related  ***/
/***                            changes to send all BIN messages to  ***/
/***                            Tdcode in the first D message        ***/
/***  dvo   2.55    10/19/08    Implement better P849 error handling ***/
/***                            for "CV" communication errors        ***/
/***  dvo   2.56    11/05/08    Add support for TestSPC DataCheck    ***/
/***                            rules                                ***/
/***  dvo   2.57    11/20.08    Change CheckDataCheckTestSPCRules to ***/
/***                            integer return value                 ***/
/***  dvo   2.58    03/26/09    Put SOFTBIN in TestWareBinAllUnits   ***/
/***  dvo   2.59    06/02/09    Increase OEE19_BUF_SIZE to 900       ***/
/***  dvo   2.60    02/06/10    Move some handler variables used in  ***/
/***                            EIM and EVXA to TITypes.hxx          ***/
/***   dvo  2.61    08/04/10    Add BuildDateTimeString milliseconds ***/
/***                            option; Set enVision stdprogram var  ***/
/***                            TdcodeWait if Tdcode hangs           ***/
/***   ags  2.62    08/06/10    Add Strip Test related vars          ***/
/***   dvo  2.63    08/19/10    Stage 1 of separating out Handler    ***/
/***                            specific code to make adding new     ***/
/***                            handlers easier                      ***/
/***   dvo  2.64    08/25/10    Add ChuckID capability for all PnP   ***/
/***                            handlers                             ***/
/***   dvo  2.65    08/25/10    Change all references to new handler ***/
/***                            string return function to const char ***/
/***   dvo  2.66    08/26/10    Fix first unit crash due to ChuckID  ***/
/***                            loop; Turn off CA/CV for Summit;     ***/
/***                            Remove HandlerGetDUTID command       ***/
/***   dvo  2.67    08/27/10    Correct ChuckID for Castle handler   ***/
/***   dvo  2.68    09/16/10    Fix bugs in DATALOG timeout monitor  ***/
/***                            code                                 ***/
/***   dvo  2.69    10/13/10    Add TestWareClearPipe to clear any   ***/
/***                            stray data off the input pipe at     ***/
/***                            startup                              ***/
/***   dvo  2.70    10/21/10    Fix GetHandlerCommandString crash    ***/
/***   dvo  2.71    11/17/10    Turn off verification of handler     ***/
/***                            commands for HandlerReprobe          ***/
/***   dvo  2.72    11/17/10    Add support for HandlerRedLight      ***/
/***   dvo  2.73    03/29/11    Add PROGRAM_ABNORMAL_EXIT to E msg   ***/
/***                            for program crashes at probe         ***/
/***   dvo  2.74    04/22/11    Add LFSH support                     ***/
/***   dvo  2.75    06/21/11    Sychronize EVXA to EIM at End Of Unit***/
/***                            using BinMsgDone                     ***/
/***   dvo  2.76    06/23/11    More code rearrange to separate out  ***/
/***                            all code that is HandlerType specific***/
/***                            for future ease of maintainability   ***/
/***   dvo  2.77    08/08/12    Fix MAXSITES value sent to TestWare  ***/
/***                            for cases of Handler-limited sites   ***/
/***   dvo  2.78    10/02/12    Additional corrections to avoid      ***/
/***                            counting GU units as GRU also in case***/
/***                            of handlers that do not manage       ***/
/***                            reprobe units                        ***/
/***   dvo  2.79    10/17/12    Implement all rules for MAXSITE and  ***/
/***                            NUMSITES and NUMCARDSITES            ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TIHandler.hxx
//  Purpose: Header file for TIHandler
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIHandler_HXX_)
#define _TIHandler_HXX_

// IMPORT LIBRARIES ************************************************************

#include <sys/types.h>
#include <time.h>
#include <ExtIntfMid.hxx>
#include <evc_RunTime.hxx>
#include "event_timeout.hxx"
#include "numtoa.hxx"
#include "stringfuncs.hxx"
#include "TestWare.hxx"

// DEFINE STRUCTURES ************************************************************

const boolean WAIT = 1;
const boolean NOWAIT = 0;
const boolean ISBINMSG = 1;
const boolean ISNOTBINMSG = 0;

struct TITestTimeRecord
{
	int							unitstested;
	double 							averagetesttime;
	double 							mintesttime;
	double 							maxtesttime;
 	void	 clear(); // init all the varaibles
};
struct TITesterProfileYieldRecord
{
        int                                                     GoodUnits[ev_MaxSite+1];
        int                                                     TestedUnits[ev_MaxSite+1];
};
struct TITesterProfileRecord
{
	int 							ProfileTested;
	int 							ProfileTestedGood;
	double							ProfileTime;
	double							ProfileCumulTime;
	double							ProfileCumulTimeGood;
	double							ProfileMinTime;
	double							ProfileMaxTime;
        boolean                                                 ProfileCountingEnabled;
        int                                                     ProfileSitesTested;
        int                                                     ProfileInsertions;
	void	clear(); // init all the varaibles
};

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

   const evo_flow_entry_point	MINIDIAGS_FLOW	= EVOF_USR_DEF_9;
   const int                    MAX_HANDLER_BIN = 99;
   const int                    PENDING_MSGS_WARN_SIZE = 2048;
   const int                    PENDING_MSGS_MAX_SIZE = 2 * PENDING_MSGS_WARN_SIZE;
   const int                    PENDING_OEE_MSGS_WARN_SIZE = 768;
   const int                    PENDING_OEE_MSGS_MAX_SIZE  = 960;

   const char                   STR_ERROR_BANNER[]            = "ERROR:";
   zstr                         PendingOEEMessages(PENDING_MSGS_MAX_SIZE);
   zstr                         PendingTestWarePMessages(PENDING_MSGS_MAX_SIZE);

// CLASS DECLARATION ***********************************************************

class TIHandler : public evm_BaseExtIntfMethod
{
   public: 

    // Here are the 'parameters' to the ExternalInterface.  The ExternalInterface
    // programmer should use these.
	enum
	{
		MSEC_TO_SEC_DENOM = 1000, MSEC_TO_NSEC_MULT = 1000000,
		TIMER_MIN_PERIODIC_MS = 10,
		TIMERID_BASE = 1100,
		TIMERID_POLL = TIMERID_BASE-1,
		TIMERID_TESTSTART = TIMERID_BASE+1,
		DATA_REC_BUF_SIZE = 1024,
		DATETIME_BUF_SIZE = 128,
		HOSTNAME_BUF_SIZE = 256,
		OEE19_BUF_SIZE = 900,
		ERROR_BUF_SIZE = 8192
	};

	enum HandlerCommStateEnum
	{
		NO_LINK,
		POLL_LINK,
		LINK_OK,
		POLL_SITE,
		POST_BIN_POLL
	};

        enum HandlerCommunicationClass
        {
                UNSUPPORTEDHandler, 
                DUMBPARALLELHandler, 
                RS232Handler,
                RS232Prober, 
                TWACHandler,
                HandTestHandler
        };


        enum HandlerCommand
        {
          HandlerCheckDUTReady, HandlerCheckError, HandlerEchoCmd, HandlerChuckID, HandlerDeviceID, HandlerClearError,
          HandlerDisableContactor, HandlerEnableContactor, HandlerRetractAll, HandlerInsertAll, HandlerReprobeDUT, 
          HandlerRedLightOn, HandlerRedLightOff, HandlerXY, HandlerXYoffset, HandlerRowsCols, HandlerRotation, HandlerOrLoc,
          HandlerStripID
        };

        enum TestWareState
        {
                NoMessage,
                QMessage,
                OMessage,
                SMessage,
                DMessage,
                PMessage,
                EMessage,
                LMessage,
                BADState
        };

        enum TdcodeStatus
        {
                TDCODE_COMMERR,
                TDCODE_UNKNOWN,
                ACK3,
                NAK3,
                ACK0,
                ACK1,
                NAK2,
                ACK4
        };


        enum VerifyHandlerMessage
        {
                NoVerify,
                Verify
        };

        enum {
                DFLT_VERIFY_WAIT = 5             // Default wait in ms for HandlerVerify
        };




	// The following functions are to be coded by the ExternalInterface programmer.
	virtual void ExtIntfInit( ProgramControl *program, const int head );
	virtual void ExtIntfInput( ProgramControl *program, int head, int hwid, int event );
	virtual void ExtIntfExit( ProgramControl *program, boolean last );
	virtual void StartTest( ProgramControl *program, const char *text_msg );
	virtual void EndOfTest( ProgramControl *program,const int array_size,const int site[],const int serial[],const int hwbin[],const int swbin[],const int pass[]);
	virtual void Resetting( ProgramControl *program,const char *text_msg = "NoData" );
	virtual void EndOfReset( ProgramControl *program,const char *text_msg );
	virtual void LoadTestProg( ProgramControl *program, const char *text_msg );
	virtual void EndLoadTestProg( ProgramControl *program,const char *text_msg );
	virtual void DeletingTestProg( ProgramControl *, const char * );
	virtual void ExtIntfSendCommand( ProgramControl *program, const ExtIntfPort port_type, const int address, const char *commandData, const int responseNeeded, const int fid );
	virtual void ExtIntfGetData( ProgramControl *program, const ExtIntfPort port_type, const int address, char *commandData, const int fid );

	// The following functions are coded by the MethodTool in the mid file.
	TIHandler( void );
	~TIHandler( void );
	virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );

	// The following functions are initially coded by the MethodTool in the cxx file.
	static const char* CompileDate( void );
    virtual void ExtIntfTimerExpire(ProgramControl *program, const int timerId);
    virtual void ExtIntfBeforeCalibration(ProgramControl *program, const char* text_msg);
    virtual void ExtIntfAfterCalibration(ProgramControl *program, const char* text_msg);



//  TI EIM Methods
	void				_ExtIntfInit(ProgramControl *program, const int head);
        void                            InitSiteVariables(ProgramControl *);
        void                            InitTestWareVariables(ProgramControl *);
        void                            HandleP849Error();
        void                            ClearStopReasons();
	boolean 			PeriodicTimer_ms(int timerId, long timer_msec);
        boolean                         HandlerSet(const char* cmd, VerifyHandlerMessage verify = Verify);
	boolean 			HandlerQuery(const char* cmd, char* response, int responseNeeded = 1);
	boolean 			HandlerVerify(const char* cmd, int mswait=DFLT_VERIFY_WAIT);
        boolean                         HandlerBin(char* bin_message);
        boolean                         CheckValidSites(ProgramControl *program, const int *handler_selected_sites, const char* hstr);
        boolean                         CheckForReprobe(ProgramControl *program, int swbin, int hwbin, int pass, int site, int currinsert);
        boolean                         ReprobeInhibited(int hwbin);
        void                            GetReprobeInhibitList(ProgramControl *program);
	void				DoBinning(ProgramControl *program, const int array_size,
                                                  const int* site, const int* serial,
                                                  const int* hwbin, const int* swbin, const int* pass, int currinsert);
        void                            GetSoftBinName(ProgramControl *, int, char* );
        void                            GetMaxBinNumbers(ProgramControlBinInfoStruct *binptr, int totalbins, int &hbin, int &sbin);
        int                             GetWaferSoakTime(ProgramControl * program);
        char*                           ConvertUMCChar(char inchr);
        char*                           ConvertUMCWaferNumber(const char* wafid);
        void                            ConvertWaferID(char* wafid, char* newwafid);

        void                            CalculateTWOffsets(int site);
        void                            SetProgramXYVariables(ProgramControl * program, int* selected_sites, int* xcoords, int* ycoords);
        int                             AutoZTest(const char* zheightstr, ProgramControl *program, char* sendstr);
        void                            HandlerAutoZRoutine(ProgramControl *program, const int fid);
        boolean                         HandlerAutoZWaitForUnits();
        boolean                         HandlerAutoZTest(ProgramControl *program);
        void                            HandleCEException(ProgramControl *program, const char* hstr);
        boolean                         PollForUnitsP849();

	OpVarStruct*		        LookupOpVar(ProgramControl *program, const char* name);
	const char* 		        GetOpVarStr(ProgramControl *program, const char* name, const char* default_val);
        int                             GetMaxSiteCount();
        boolean                         IsBlankStr( char* datastr );
	boolean 			SetPollingTimer(long poll_interval);
	boolean 			SetTestStartTimer(long poll_interval);
	boolean 			PollSites(ProgramControl *program);
	boolean 			CheckHandlerLink();
        void                            HandlerGetChuckID();
        void                            HandlerGetDeviceID(ProgramControl *program);
        void                            HandlerErrorClear();
        boolean                         CheckProgramStart(ProgramControl *program, EVXAStatus status, const char* starttype);
	boolean 			QuerySites(ProgramControl *program);
	boolean 			EVXA_ChkError(ProgramControl *program, EVXAStatus status, const char* context);
	boolean 			EVXA_ChkError(ProgramControl *program, const char* context);
        boolean                         CheckForHandlerMessage();
        void                            TIStartTest(ProgramControl * program);
        boolean                         TestingHeartBeat();
	void				LogError(const char* fmt, ...);
        void                            LogMsg(const char *fmt, ...);
	ostream&			lout() { return *pLogStream; }

        int                             TWACProcessRequest(char *, ProgramControl* );
        boolean                         TWACSendInfo (const char *, ProgramControl* );
        boolean                         TWACTestStart (const char *, ProgramControl* );
        boolean                         TWACStartOfWafer (const char *, ProgramControl* );
        boolean                         TWACEndOfWafer (const char *, ProgramControl* );
        boolean                         TWACZSetup (const char *, ProgramControl* );
        boolean                         TWACZTest (const char *, ProgramControl* );
        boolean                         TWACZPins (const char *, ProgramControl* );
        boolean                         TWACZDone (const char *, ProgramControl* );
        boolean                         TWACZListACK(char* sendstr);
        const char*                     TWACValidRequests[8];

        char*                           FindNumberInResponse(char* respstr);
        boolean                         (TIHandler::*TWACRespFunctions[8])(const char *, ProgramControl *program );

        void                            TestWareAddPMessage(ProgramControl *program, const char* pmessage);
        void                            SendPendingTestWarePMessages(ProgramControl *program, zstr pmessages);
        void                            TestWareNewSegment(ProgramControl *program);
        void                            TestWareEndSegment(ProgramControl *program, const char*, const char*, boolean EMsgOnly=FALSE);
        void                            TestWareBinAllUnits(ProgramControl *program, const int *fullsites, const int *reinsertsites, const int *hwbin, 
                                                            const int *swbin, const int *serial);
        boolean                         TestWareEndUnit(ProgramControl* program, const int site, const int bin, char* softbinname, 
                                                        const int swbin, const int passunit, const int serial, const int currentinsert, 
                                                        const double indextime, boolean dlogstart);
        void                            TestWareEndLot(ProgramControl *program);
        void                            LogTestWareError(const char* errstr, const char* sendstr, int status);
        void                            LogHandlerComm(int tofrom, const char* commstr);

        void                            AddTWProgramExpression(ProgramControl *program, const char* exprtag, const char* exprstr, 
                                                               char* deststr, boolean allcaps, EVX_EXPR_DISPLAY_MODE vtype);
        boolean                         IsTWDataLogTimerNeeded();
        void                            MakeTWSegmentData(char *, ProgramControl *);
        void                            PutTWData(ProgramControl *program, const char *, const boolean wait=WAIT, const boolean binmsg=ISNOTBINMSG);
        int                             CheckDataCheckTestSPCRules();
        int                             CheckTdcodeStatus(ProgramControl *program);
        void                            SerializeTWEndOfUnitHeader(char *datastr, int site, int serial);
        void                            MakeTWEndOfUnitHeader(char*, int, int);
        void                            MakeTWEndOfUnitData(char *, ProgramControl*, int, int, const char*, int, int, int, int, const double);
        boolean                         SendTWPDLUnitData(ProgramControl *, int, int, boolean);
        void                            SendTWEndOfSegmentPMessage(ProgramControl *);
        void                            SendTWNewLotData(ProgramControl *);
        void                            MakeTWEndOfSegmentData(ProgramControl *, char *, const char *,const char*,  boolean EMsgOnly);
        void                            MakeTWEndOfLotData(char*, ProgramControl* );
        void                            MakeTWEndOfLotLMessage(char*, ProgramControl* );
        boolean                         TestWareCheck(ProgramControl *program, boolean init=FALSE);
        boolean                         TestWareCheckState(const char* sendstr, TestWareState &nextstate);
        boolean                         TestWareClearPipe();
        boolean                         TestWareComm(ProgramControl *program, const char*, char*, const boolean wait=WAIT, const boolean binmsg=ISNOTBINMSG);
        boolean                         TestWareRead(ProgramControl *program, const char*, char*);
        void                            TesterProfileClearAll();
        void                            TesterProfileClearCurrent(TITesterProfileRecord &tprecord);
        void                            TesterProfileUpdate(TITesterProfileRecord &tprecord, double meastime, 
                                                            const int array_size, const int pass[]);
        void                            TesterProfileUpdate(TITesterProfileRecord&, double);
        void                            ProfileYieldUpdate(const int array_size, const int pass[], const int profileevent);
        void                            TesterProfile(const int, const char*, const int, const int pass[]);
        void                            AddOEECode(int profileevent, const char* profilecmt);
        void                            AddOEECode19();
        void                            TestTimeProfile(double testtime, int hardbin);
        void                            TestTimeProfileInitialize();
        void                            LogTestTimeProfile(ProgramControl* program);

        void                            GetTesterSublot(ProgramControl*, char*);
        char*                           GetTestProgramExpression(ProgramControl*, const char*, EVX_EXPR_DISPLAY_MODE);
        void                            TWACAutoZLog(ProgramControl *program);
        void                            HandlerRedLight(boolean onoff);
        boolean                         HandlerSetIntocontactor(boolean disable, VerifyHandlerMessage verify);
	void                            NotifyUser(const char* fmt, ...);
        boolean                         EnvironmentCompare(const char* envvar, const char* comparestr);
        void                            SetUpHandler(ProgramControl *program);
        void                            SendTWPDLPMessageData(ProgramControl* program);
        void                            TIStripHandlerStartTest();
        void                            HandlerNewLot();
        void                            HandlerGetRowsCols();
        void                            HandlerGetMediaOrientation();
        void                            HandlerGetOriginLocation();
        void                            HandlerGetSiteOffsets();
        void                            HandlerGetXY();
        void                            HandlerGetStripID(char * s_StripID);
        void                            AddStripGTRData(const char *StripID, int site_num, int unit_num, int bin_num);
        void                            InitStripGTRDataFile();

/**************************************************************************/
/***                                                                    ***/
/***                                                                    ***/
/***  All functions with has handler-type conditional code are here.    ***/
/***                                                                    ***/
/***                                                                    ***/
/**************************************************************************/

        void                            HandlerBinStringCat(char* binstr, int site, int bin, int sernum);
        void                            HandlerRetractAllDevices(ProgramControl *program);
        void                            HandlerInsertAllDevices(ProgramControl *program);
        boolean                         HandlerReprobe(int site);
        boolean                         HandlerReprobeCapability();
        boolean                         HandlerManageReprobeSites();
        void                            GetHandlerSetupParameters(HandlerCommunicationClass &hclass, long &htimeout);
        char*                           GetHandlerCommandStrings(TIHandlerType htype, HandlerCommand hcmd);
        void                            BuildChuckIDList(TIHandlerType htype, char* hstr, char chuckidlist[ev_MaxSite+1][20]);
        boolean                         CheckForUnitsReadyP849();

/**************************************************************************/




   private: 
	// Here is the member function for initializing the local member data.
	void init_local_member_data();
	void free_local_member_data();

        TestWareState                                           CurrentTestWareState;
        boolean                                                 TestWareDMessageState;
        HandlerCommunicationClass                               HandlerCommClass;
	const int						max_handler_site;
	P849_Serial 					        P849;
        TWAC*                                                   TWACProber;
        TWAC*                                                   TestWareIO;
        const char*                                             TWACInFile;
        const char*                                             TWACOutFile;
        numtoa*                                                 IntToAscii;
	boolean 						user_reset;
	int *							full_sites;
	int *							reinsert_sites;
        int *                                                   firstpass_pass_sites;
	int *							tested_sites;
	int *							selected_sites;
        int *                                                   xcoords;
        int *                                                   ycoords;
        float *                                                 xoffset_from_site1;
        float *                                                 yoffset_from_site1;
        int *                                                   TWxoffset_from_site1;
        int *                                                   TWyoffset_from_site1;
	int *							loaded_sites;
	int 							num_loaded_sites;
        int                                                     current_insertion;
	HandlerCommStateEnum			                HandlerCommState;
        boolean                                                 WaitingTestStart;
	boolean 						Polling;
	boolean 						Error;
	boolean 						LinkEstablished;
	boolean 						EnableMessages;
	boolean 				 		LogMessages;
	boolean 						ProgramInitiatedStart;
        boolean                                                 ManualStartTest;
	boolean 						DefaultEim;
	boolean 						TestProgramLoaded;
	boolean 						VerifyCommandAction;
	boolean 						VerifyCommandString;
	boolean							HandlerTimeoutEvent;
	boolean							DataProcessingEvent;
	boolean						        ProgramLoadComplete;
	boolean							ProductionMenuEvent;
	boolean							UnitWaitAfterMenu;
	boolean							PollingEnabled;
	boolean 						BinningIncomplete;
	boolean 						TestWareInitialized;
	boolean 						IsStripHandler; 
	long							TestStartTimeout_ms;
	long							HandlerTimeout_ms;
	long							PollingInterval_ms;
	long							SlowPollingInterval_ms;
	long							PostBinDelay_ms;
	int 							NumSitesTested;
	int 							DumpBin;
	int 							MaxBin;
	int 							ExceedBin;
	int 							Head;
	unsigned long			 		        EvxStreams;
        ms_timer                                                HeartBeatTimer;
	ms_timer						HandlerTimer;
	ms_timer						OperationalTimer;
	ms_timer						BinningTimer;
	ms_timer						CommTimer;
	ms_timer						ReprobeTimer;
        ms_timer                                                DatalogTimer;
	TestheadConnection* 	 		                TestHeadConn;
	ostream* 						pLogStream;
	ofstream* 						pLogFileStream;
	TIHandlerType                                           HandlerType;
        char                                                    TITestType[80];
        char                                                    TISMS370Lot[80];
        char                                                    TWNumCardSites[80];
        int                                                     TWNumCardSitesVal;
        char                                                    TITestTemp[80];
        int                                                     TITestTempVal;
        char                                                    TINeedleSoakTime[80];
        int                                                     TINeedleSoakTimeVal;
	int 							TimerIdPoll;
	int 							TimerIdTestStart;
	char 							HostName[80];
        char                                                    TesterName[80];
        char                                                    ProgramName[512];
        char                                                    DeviceProgram[80];
        char                                                    HandlerTypeStr[80];
        char                                                    HandlerID[80];
        char                                                    HandlerSWRev[80];
        char                                                    EndOfUnitString[DATA_REC_BUF_SIZE];
        char                                                    EndOfUnitBuffer[DATA_REC_BUF_SIZE];
        boolean                                                 EndOfUnitStringReady;
        time_t                                                  UnitStartTime;

        char                                                    Xcoordinate[10];
        char                                                    Ycoordinate[10];
        char                                                    TWXcoordinate[10];
        char                                                    TWYcoordinate[10];
        char                                                    ESDAWaferID[20];
        char                                                    WaferID[20];
        char                                                    StripID[20];
        int                                                     WaferRotation;
        int                                                     orloc;
        char                                                    TWProg[80];
        char                                                    TWMaxX[10];
        char                                                    TWMaxY[10];
        char                                                    TWXRef[10];
        char                                                    TWYRef[10];
        char                                                    TWWafDiam[10];
        char                                                    DieOffset[80];
        char                                                    TWCurrentSMS370Lot[80];

        int                                                     StartOfStrip;
        int                                                     EndOfStrip;
        boolean                                                 ReprobeInhibitedList[BINSIZE];
        boolean                                                 WaitingResponse;
        boolean                                                 TestInProgress;


	static int						InstanceCount;

        double                                                  ProfileAvgTestTime;
        double                                                  ProfileAvgIndexTime;

   TITesterProfileRecord                                        ProfileTest;
   TITesterProfileRecord                                        ProfileReprobeTest;
   TITesterProfileRecord                                        ProfileIndex;
   TITesterProfileRecord                                        ProfileReprobeIndex;
   TITesterProfileRecord                                        ProfileComm;
   TITesterProfileRecord                                        ProfileStopped;
   TITesterProfileRecord                                        ProfileDatalog;

   TITesterProfileYieldRecord                                   ProfileYieldBySite;

   TITestTimeRecord                                             TITestTimeProfile[MAX_HANDLER_BIN+1];
  

}; // class TIHandler */

#endif // _TIHandler_HXX_
