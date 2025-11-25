

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : SPCglobal.hxx                
        VERSION NO.     : 1.22
        FILE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 04/06/11 03:27:14
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.SPCglobal.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  SPCglobal.hxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First releae of SPCglobal            ***/
/***  dvo   1.2     08/19/01    Add event_timeout include            ***/
/***  dvo   1.3     05/27/02    Add MiniDiagsCheck/LoadBoardCheck    ***/
/***  dvo   1.4     06/16/02    Use constant BINSIZE for bin arrays  ***/
/***  dvo   1.5     08/04/02    Add TWSPCUsed, TWSPCFlag, TWSPCStatus***/
/***  dvo   1.6     09/02/02    Add jamnumber, jamstring to the      ***/
/***                            HandlerTimeoutRecord                 ***/
/***  dvo   1.7     10/31/02    Initialize global counters to 0;     ***/
/***                            Move constants and structs from      ***/
/***                            SPCglobal.hxx to TIStdglobal.hxx     ***/
/***  dvo   1.8     03/02/03    Move MIDLOTQTY to SPC.cxx            ***/
/***  dvo   1.9     03/10/04    Send strings for MidLotFails         ***/
/***  dvo   1.10    05/04/04    Add check for EngineeringTools to    ***/
/***                            rule 1 checks                        ***/
/***  dvo   1.11    09/17/04    Initialize HandlerSoakTime to 0      ***/
/***  dvo   1.12    07/08/05    Add HandlerGuardBand                 ***/
/***  dvo   1.13    05/02/08    Add Rescreen AutoAdjust              ***/
/***  dvo   1.14    03/22/10    Change SPCRules into records with    ***/
/***                            more information                     ***/
/***  dvo   1.15    03/22/01    Rearrange global variables to compile***/
/***  dvo   1.16    04/06/10    Implement several new TestSPC rules  ***/
/***                            including Gravity Handler rules      ***/
/***  dvo   1.17    04/15/10    Change MidLotFailRoutine to new      ***/
/***                            MidLotFailCheckRoutine               ***/
/***  dvo   1.18    07/08/10    Fix Rule 28 TotalSorted bug          ***/
/***  dvo   1.19    07/12/10    Remove EndHandlerSort variables      ***/
/***  dvo   1.20    07/28/10    Add support for GoneToVisionReject   ***/
/***  dvo   1.21    09/17/10    Move ProgramPosition to TIStdglobals ***/
/***  dvo   1.22    04/06/11    Support for NoTouchLots              ***/
/***                                                                 ***/
/***********************************************************************/

#ifndef _SPCGLOBAL_HXX
#define _SPCGLOBAL_HXX



//typedef set SPCHandlersType;

/*
struct YieldMonitorType
{
	int totalunits;
	array<HardBin,int> unitsbybin;
	array<HardBin,real> yieldbybin;
};

struct YieldMonitorRecord
{
	YieldMonitorType runningavg;
	int currentgroup;
	YieldMonitorType currentavg;
	array<1,YieldGroupsToKeep,YieldMonitorType> groupavg;
};
*/
struct ProgramModificationRecord
{
	boolean checkcomplete;
	boolean checkresult;
};


NoTouchLots *NoTouchSPCRules;

int EndHandlerCountNoRetest;         /* Count at the end of Lot, no Retest */
int EndHandlerCount;                 /* Count at the end of Lot + Retest */
int TotalPartsTested=0;
int SegmentPartsTested=0;
int RetestGoodParts[BINSIZE];
int LotSummaryHardBins[BINSIZE];
int FirstPassGoodParts[BINSIZE];
int SegmentStartHandlerCount;
int SegmentEndHandlerCount;
boolean SPCRulesEnabled;
boolean RetestEnabled;
int RetestAttempt;
int RetestNumberUTT=0;
int AutoAdjustQuantity=0;
int HandlerTimeOutCount;
int MotorDiagnosticsCount;          /* Keep track of devices through MotorDiags */
int HandlerMenuEntered;             /* Keep track of number of times entered HandlerInterface */
int HandlerDiagnosticsCount;        /* Keep track of devices tested in HandlerInterface.p */
int HandlerDiagnosticsCountNoRetest;
char HandlerJamCode[80];                  /* Used to keep track of the first handler jam */
char HandlerJamTime[80];                  /* Used to keep track of the time of the first handlerjam */
char LoadBoardIDStart[80];                /* Used to keep track of LBID at start of lot  */
char LoadBoardIDStop[80];                 /* Used to keep track of LBID at end of lot    */
int HandlerChucksEnabledStart;      /* Used to track the # of chucks at the start of lot */
int HandlerChucksEnabledStop;       /* Used to track the # of chucks at the end of lot */
int HandlerGTRUnits[MAX_SITE_PLUSONE][HANDLERBINSIZE];
int HandlerGTVRUnits[MAX_SITE_PLUSONE][HANDLERBINSIZE];
int HandlerGTSUnits[MAX_SITE_PLUSONE][HANDLERBINSIZE];
int HandlerGTRSummaryUnits[MAX_SITE_PLUSONE][HANDLERBINSIZE];
int HandlerGTVRSummaryUnits[MAX_SITE_PLUSONE][HANDLERBINSIZE];
int HandlerGTSSummaryUnits[MAX_SITE_PLUSONE][HANDLERBINSIZE];
boolean TWSPCUsed;                  /* Used to control TestWare logging from Test program */
char TWSPCRulesEnabled[80];         /* Used to record which Rules are actually implemented*/
char TWSPCFlag[80];                 /* Used to control TestWare logging from Test program */
boolean TWSPCStatus;                /* Used to control TestWare logging from Test program */

int HandlerSoakTime = 0;
int HandlerGuardBand = 0;

void            MidLotFailCheckRoutine();
void            MiniDiagsCheckRoutine(ProgramPosition position);
void            DutBoardCheckRoutine(ProgramPosition position);

#endif // _SPCGLOBAL_HXX
