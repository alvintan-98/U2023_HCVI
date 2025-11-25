
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIStdglobal.cxx                
        VERSION NO.     : 1.81
        FLIE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 06/24/12 10:05:18
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIStdglobal.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIStdglobal.cxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/10/00    First releae of TIStdglobal          ***/
/***        1.2     10/15/00    Delete hostname, will use testerName ***/
/***        1.3     10/15/00    Add headnumberstring                 ***/
/***        1.4     10/15/00    Fix headnumberstr spelling           ***/
/***        1.5     10/15/00    Change headnumberstr to char         ***/
/***        1.6     10/15/00    Default headnumberstr to "1"         ***/
/***  dvo   1.7     10/16/00    Change deviceprogram to char         ***/
/***  dvo   1.8     01/16/01    Get all the enum handling fns right  ***/
/***  dvo   1.9     01/16/01    Add variable names for TestWare vars ***/
/***  dvo   1.10    01/16/01    Add TIHandlerID, SWRev variables     ***/
/***  dvo   1.11    01/16/01    Change programloadtime to str        ***/
/***  dvo   1.12    01/16/01    Initialized char* variables, and took***/
/***                            out all old tsys variables           ***/
/***  dvo   1.13    01/28/01    Chg TITestSiteStr to TITestSiteTypeSt***/
/***  dvo   1.14    05/14/01    Move all TI type lists to TITypes.hxx***/
/***  dvo   1.15    04/16/01    Many changes related to implementing ***/
/***                            TWAC. This rev gets ready. Creates an***/
/***                            interface to get HandlerType from the***/
/***                            program, moves the TI ordinal decs   ***/
/***                            and associated text lists to external***/
/***                            hxx files, changes the HandlerType to***/
/***                            TI standard naming convention.       ***/
/***  dvo   1.16    06/13/01    Add TICardType string variable       ***/
/***  dvo   1.17    08/12/01    Initialize TILotType to Unknown for  ***/
/***                            load time events                     ***/
/***  dvo   1.18    08/19/01    Add TIProberList                     ***/
/***  dvo   1.19    08/19/01    Add global handlerpolling            ***/
/***  dvo   1.20    08/19/01    Eliminate global handlerpolling      ***/
/***  dvo   1.21    09/13/01    Add TestWare for final test support  ***/
/***  dvo   1.22    10/11/01    Add IsTIHandler function             ***/
/***  dvo   1.23    10/11/01    Debug IsHandler/Prober/SPCHandler    ***/
/***  dvo   1.24    10/21/01    Change Yokogawa to HS2000            ***/
/***  dvo   1.25    10/31/01    Add TesterProfileDeviceName;         ***/
/***                            Make TICard ordinal                  ***/
/***  dvo   1.26    11/06/01    Add IsTWACProber                     ***/
/***  dvo   1.27    02/11/02    Do not send DummyHandlerType to OEE  ***/
/***  dvo   1.28    03/01/02    Change TITesterProfileRecord to      ***/
/***                            TITesterProfileSummaryRecord         ***/
/***  dvo   1.29    04/28/02    Add TIOutlierLimit                   ***/
/***  dvo   1.30    05/27/02    Add MiniDiagsStatus, HandlerProtocol ***/
/***  dvo   1.31    06/16/02    Change TIWaitDelay to us_sleep       ***/
/***  dvo   1.32    06/25/02    Kill auto-started DataViewer on exit ***/
/***  dvo   1.33    01/22/03    Add code for tracking HandlerEvents  ***/
/***                            to allow multiple Timeout events     ***/
/***                            during a Timeout                     ***/
/***  dvo   1.34    02/27/03    Add support for PopUpMenu            ***/
/***  dvo   1.35    05/08/03    Add CheckIfProgramLoaded             ***/
/***  wbb   1.36    06/16/03    Add DeltaSummitRS232 for testspc     ***/
/***  dvo   1.37    09/28/03    Initialize TIHandler to HandTest     ***/
/***  dvo   1.38    12/08/03    Move ignorestates list to TIStdglobal***/
/***  dvo   1.39    12/14/03    Add YokogawaHS2040 to SPC list       ***/
/***  dvo   1.40    12/31/03    Remove SPCRulesEnabling declaration  ***/
/***  dvo   1.41    01/23/04    Remove IsSimulation routine          ***/
/***  dvo   1.42    01/23/04    Add SimulationMode variable          ***/
/***  dvo   1.43    02/14/04    Add TICurrentProfileStatus           ***/
/***  msh   1.44    02/15/04    Remove unused hardbin, softbin which ***/
/***                            cause scope conflicts in compiler.   ***/
/***                            Add include UserInterfaceUtilities.  ***/
/***                            Fix TIHandlerTypeStr bug: returning  ***/
/***                            local data (random SEGV).            ***/
/***  dvo   1.45    03/05/04    Remove SimulationMode                ***/
/***  dvo   1.46    03/28/04    Remove EVX_AUTOMODE_CHANGE from the  ***/
/***                            ignorestates list, it's gone in R12  ***/
/***  dvo   1.47    04/06/04    Add TITestAreaString                 ***/
/***  wbb   1.48    04/07/04    Add Edge/YokogawaHS2040              ***/
/***  wbb   1.49    05/02/04    Put back '_' for yokogawa            ***/
/***  dvo   1.50    06/29/04    Add ManualStart for start/restart    ***/
/***  dvo   1.51    08/22/04    Change initialization of handler     ***/
/***                            equipment arrays to compiler-set     ***/
/***                            array size, get length with sizeof   ***/
/***  dvo   1.52    10/02/04    Add TIOEEEventTypeValue              ***/
/***  dvo   1.53    10/03/04    Debug TIOEEEventTypeValue            ***/
/***  dvo   1.54    12/07/04    Update process to build ignorestates ***/
/***                            to handle changes to EVX_STATES list ***/
/***  dvo   1.55    12/08/04    Increase size of ignorestates array  ***/
/***                            to MAX_EVX_STATE+1                   ***/
/***  dvo   1.56    05/20/05    Add MultiTest9918_RS232 to TIHandlers***/
/***  dvo   1.57    07/07/05    Add SiteConfigValues, IsLegalPopUp   ***/
/***  dvo   1.58    09/19/05    Add EvaluationHandler to handler list***/
/***  wbb   1.59    11/21/05    Add Site Map support                 ***/
/***  dvo   1.60    05/19/06    Update for Linux                     ***/
/***  dvo   1.61    06/27/06    Rearrange SiteMapSite variable setups***/
/***                            and add HandlerSiteMapCheck support  ***/
/***  dvo   1.62    09/19/06    Add TINumLoadedSites                 ***/
/***  dvo   1.63    10/24/06    Expand legal PopUp list              ***/
/***  dvo   1.64    01/12/07    Changes to support PopUpManager      ***/
/***  dvo   1.65    02/13/07    Create and use CurrentLoadBoardID    ***/
/***                            global to avoid need to read from    ***/
/***                            test program memory at arbitrary time***/
/***  dvo   1.66    03/03/07    Init TesterProfileDeviceName and     ***/
/***                            TISMSDeviceName                      ***/
/***  dvo   1.67    05/01/07    Move LaunchPopUpManager to before the***/
/***                            PROGRAM_LOAD event                   ***/
/***  dvo   1.68    08/19/07    Make UserInputBuf and UserInputStr   ***/
/***                            local static vars in WaitGetUserInput***/
/***  dvo   1.69    09/02/07    Add TIFusionTesterType variable and  ***/
/***                            FusionTesterTypes list               ***/
/***  dvo   1.70    03/26/08    Add LH4, Matrix, LT935, LT9730, and  ***/
/***                            55V8 handler types                   ***/
/***  dvo   1.71    04/06/08    Add PKG, Xd, Yd, TEMP, and JAM to    ***/
/***                            testerprofile reports                ***/
/***  dvo   1.72    10/07/09    Remove MultiTestRS232 (MT9508) from  ***/
/***                            SPCHandlers list                     ***/
/***  dvo   1.73    10/14/09    Fix crash in TIHandlerTypeStr        ***/
/***  dvo   1.74    02/28/10    Changes to support new HandlerDriver ***/
/***                            classes                              ***/
/***  dvo   1.75    03/22/01    Rearrange global variables to compile***/
/***  dvo   1.76    07/31/10    Remove TICardType ordinal list and   ***/
/***                            change TICard to zstr                ***/
/***  dvo   1.77    08/05/10    Add TIProbeCard to be used in OEE    ***/
/***  dvo   1.78    09/11/10    Add HandlerTypeExtension to OEE log  ***/
/***                            handler type                         ***/
/***  dvo   1.79    06/23/11    Add CurrentEnabledSiteCount          ***/
/***  dvo   1.80    07/25/11    Fix bug in Loadignorestates          ***/
/***  phb   1.81    06/20/12    Add TIHandlerTempOffset and          ***/
/***                            HandlerTempOffsets                   ***/
/***                                                                 ***/
/***********************************************************************/
#include "TIStdglobal.hxx"
#include "TITypeLists.hxx"
#include "event_timeout.hxx"
#include "UserInterfaceUtilities.hxx"
 
// external data
void SelectNumOfSites() {NOT_IMPLEMENTED("SelectNumOfSites");}

const char* TIHandlerTypeStr(int index)
{
	const char *s = EnumStr(TIHandlerTypeStrList, index, 0, last_TIHandlerType-1);
	return s;
}

EVX_STATE ignorestates[MAX_EVX_STATE+1];

void Loadignorestates()
{
  for (int evs= EVX_PROGRAM_CHANGE; evs <= MAX_EVX_STATE; evs++)
    ignorestates[evs] = (EVX_STATE) evs;
}


const char* TILotTypeStr(int index)
{
	return EnumStr(TILotTypeStrList, index, FirstTILotType, LastTILotType);
}

const char* TIFabSiteTypeStr(int index)
{
	return EnumStr(TIFabSiteTypeStrList, index, FirstTIFabSite, LastTIFabSite);
}

const char* TITestSiteTypeStr(int index)
{
	return EnumStr(TITestSiteTypeStrList, index, 0, last_TITestSite);
}


const char* TITestAreaTypeStr(int index)
{
	return EnumStr(TITestAreaTypeStrList, index, 0, last_TITestArea);
}

 
const char* TIOEEEventTypeStr(int index)
{
	return EnumStr(TIOEEEventTypeStrList, index, FirstOEEEventCode, LastOEEEventCode);
}

boolean IsLegalPopUpEvent(int index)
{
  if ((index >= FirstHandlerStopCode) && (index <= LastPopUpCode)) { return TRUE; }
  if ((index >= CONTACTOR_CLEANING) && (index <= last_TIOEEEventType)) { return TRUE; }
  return FALSE;
}

const char* TIOEEPopUpEventTypeStr(int index)
{
  if (IsLegalPopUpEvent(index))
        return  EnumStr(TIOEEEventTypeStrList, index, FirstOEEEventCode, LastOEEEventCode);
  else
        return  EnumStr(TIOEEEventTypeStrList, UNKNOWN_EVENT, FirstOEEEventCode, LastOEEEventCode);
}


////////////////////////////////////////////////////////////////////////////////
// end of enum string lists
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Find value of enum string
////////////////////////////////////////////////////////////////////////////////

int TIOEEEventTypeValue(const char* compareval)
{
  int listpos = 0;
  while (strlen(TIOEEEventTypeStrList[listpos]) > 0)
  {
    if (strcmp(TIOEEEventTypeStrList[listpos], compareval) == 0)
      return listpos;
    listpos++;
  }
  return 0;
}



////////////////////////////////////////////////////////////////////////////////
// End of Find value of enum string
////////////////////////////////////////////////////////////////////////////////


void TIWaitDelay (int delay)
 {
  us_sleep(delay);
 }



FusionTesterTypes TIFusionTesterType = FUSION_UNKNOWN;
boolean LocalSiteFileFound	= FALSE;
boolean TIMeasure			= FALSE;
boolean	TIProdLog			= FALSE;
boolean	TIScreenPrint		= FALSE;
boolean	TIIgnoreFail		= FALSE;
boolean TIEngMode			= FALSE;
boolean	TICharLog			= FALSE;
boolean TIDebug				= FALSE;
boolean	TIPrintPass			= FALSE;
boolean TIExitOnFirstFail	= FALSE;
boolean TITestSetFuncFailed	= FALSE;
boolean ManualStart             = FALSE;

TILot			TILotType = UnknownLot;      /* Init for loadtime OEE */
TIFabSiteType	        TIFabSite;
TIHandlerType        	TIHandler = HandTest;
TITestSiteType          TITestSite;
TITestAreaType          TITestArea;
char                    TITestAreaString[80] = "";
char	                TITestType[80] = "";
char		        TITestTemp[40] = "";
int                     TITestTempValue;
char			TIDeviceType[80] = "";
zstr                    TICard;                      /* Used for Probe Card type */
zstr                    TIProbeCard;                 /* Used for Probe Card ID */
zstr			TIOperatorName;              /* Used for name      */
zstr			TIFELot;                     /* Diffusion lot #    */
zstr			TISMS370Lot;                 /* I2D lot #          */
zstr			TWProgName;                 /*  Used for Program name          */
int                     TIWorkCenter;                /* PTSS/SMS logpoint  */
int                     TIUTT = 0;                       /* Units to test      */
TIOEEEventType          TICurrentProfileStatus = DummyEvent00;
zstr			TITesterSWRev;
boolean 		TILotTestActive = FALSE;
int                     TIOutlierLimit;
char                    programloadtimestr[20] = "";
int                     TINumLoadedSites = 1;
int                     TIHandlerTempOffset;

//OpensTestStatusType OpensTestStatus;
boolean OPENSOCKETFAIL = FALSE;
boolean ParallelTestEnable = FALSE; 
//int	softbin;                             /* Used for counting  */
//int	hardbin;                             /* Used for handler   */
boolean testing = FALSE;                     /* Used in USERINTERFC*/
int	headnumber = 1;                          /* Used to store Head#*/
char    headnumberstr[10] = "1";             /* Store headnumber as a string */
int	handlernumber = 1;                       /* Store handler#     */
zstr	programname;                         /* Used to store program*/
zstr	fabsite;                             /* Fab site           */
time_t	lotstarttime;                        /* wallclock start time*/
time_t	programloadtime;                     /* wallclock load time*/
zstr	devicetype;                          /* Store device type  */
char	deviceprogram[80];                   /* Shortened program name*/
zstr	username;                            /* User logged in     */
boolean	programloaded = FALSE;               /* Set after load     */
boolean setupscomplete = FALSE;              /* Set in UserInterface*/
zstr	handlertypestring;                   /* Handler type for dlog */
boolean productioncontrol = FALSE;           /* From ENV variable  */
boolean noHIBoption = FALSE;                 /* Handler control    */
char    CurrentLoadBoardID[80]="";           /* Current LBID in use*/
int     CurrentEnabledSiteCount=0;           /* Current number of handler sites enabled */
TIOEEEventType  PreviousHandlerTimeoutEvent = DummyEvent00; /* Keep track of handler timeout events */


char    TISMSDeviceName[80]="";
char    TesterProfileDeviceName[80]="";
int	TIPackageType;
int	prevdiecnt;
zstr	prevdiestr;

int     TIDIMX=0;
int     TIDIMY=0;
char    TIPKG[20]="";

boolean PopUpManagerOK = FALSE;              /* Keep track of PopUpManager status */
time_t  PUMLaunchTime  = 0;
char    TIHandlerTypeExtension[20]="";
char 	TIHandlerID[20]="";
char 	TIHandlerSWRev[20]="";
char 	TesterName[80]="";
char 	DataViewerName[80]="";
long    DataViewerPID=0;
PgmBinInfo  bininfo[100];
boolean HandlerBinMapInit;
boolean	TestWareSegmentOpen = FALSE;
struct MiniDiagsStatusType MiniDiagsStatus;
HandlerProtocolType HandlerProtocol;

struct SiteConfigRecord SiteConfigValues;
boolean     SiteMapCheckDone=FALSE;
boolean     SiteMapCheckInitDone =FALSE;
boolean     SiteMapCheckInitialized=FALSE;
int         SiteMapNumSites;
int         SiteMapNumHandlerSites;
char        SiteMapCheckSavedSiteMap[HANDLERSTRSIZE] = "";
boolean     SiteMapSitesAvailable[MAX_SITE_PLUSONE] = {
                   /* Init for 16+1 sites (LTX MAX_SITES+1) */
                   FALSE ,
                   FALSE ,  FALSE ,  FALSE ,  FALSE , 
                   FALSE ,  FALSE ,  FALSE ,  FALSE , 
                   FALSE ,  FALSE ,  FALSE ,  FALSE , 
                   FALSE ,  FALSE ,  FALSE ,  FALSE 
                };
boolean     SiteMapSitesChecked[MAX_SITE_PLUSONE] = {
                   /* Init for 16+1 sites (LTX MAX_SITES+1) */
                   FALSE ,
                   FALSE ,  FALSE ,  FALSE ,  FALSE , 
                   FALSE ,  FALSE ,  FALSE ,  FALSE , 
                   FALSE ,  FALSE ,  FALSE ,  FALSE , 
                   FALSE ,  FALSE ,  FALSE ,  FALSE 
                };
int        SiteMapSiteBin[MAX_SITE_PLUSONE] = {
                   /* Init for 16+1 sites (LTX MAX_SITES+1) */
                   0 ,
                   0 ,  0 ,  0 ,  0 , 
                   0 ,  0 ,  0 ,  0 , 
                   0 ,  0 ,  0 ,  0 , 
                   0 ,  0 ,  0 ,  0 
                };
int         SiteMapSitesPreviousSoftBin[MAX_SITE_PLUSONE] = {
                   /* Init for 16+1 sites (LTX MAX_SITES+1) */
                   0 ,
                   0 ,  0 ,  0 ,  0 , 
                   0 ,  0 ,  0 ,  0 , 
                   0 ,  0 ,  0 ,  0 , 
                   0 ,  0 ,  0 ,  0 
                };

// SPCglobal.hxx

LASkipRulesType TISPCRules[LastTestSPCRule];
HandlerTempOffsetsRecord HandlerTempOffsets;
