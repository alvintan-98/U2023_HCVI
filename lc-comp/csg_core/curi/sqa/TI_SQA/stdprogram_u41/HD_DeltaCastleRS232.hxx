
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_DeltaCastleRS232.hxx                
        VERSION NO.     : 1.6
        FILE CREATED    : 11/29/12 14:31:40
        PREVIOUS DELTA  : 07/19/12 17:08:45
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_DeltaCastleRS232.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_DeltaCastleS232.hxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     06/03/10    Add support for managing GTR mode    ***/
/***  dvo   1.3     06/07/10    Add HandlerDisableSpecialStates      ***/
/***  dvo   1.4     07/29/10    Add support for vision rejects and   ***/
/***  dvo   1.5     06/30/11    Turn off SiteMapEarlyExit on Castle  ***/
/***                            operator security level check        ***/
/***  dvo   1.6     07/19/12    Add Castle-specific code for SW Ver  ***/
/***                                                                 ***/
/***********************************************************************/

/***************************************************************************/
/* Delta Castle Handler commands class                                   ***/
/*                                                                       ***/
/*  DESCRIPTION:                                                         ***/
/*	Implements the DeltaCastle handler command set                   ***/
/*                                                                       ***/
/***************************************************************************/

#ifndef _HD_DeltaCastleRS232_HXX_
#define _HD_DeltaCastleRS232_HXX_
#include "std_globs.hxx"
#include "TITypes.hxx"


class HD_DeltaCastleRS232 : public HandlerDriver
{
public:
  static const char* CRIT_JAM_STRS[256];
  static const char* CORE_JAM_STRS[256];
  static const char* OUTP_JAM_STRS[256];

//
// Constructor and Destructor
//
  HD_DeltaCastleRS232(TIHandlerType handlertype);
  ~HD_DeltaCastleRS232();

//
// Must always be here in all HD Handler-specific drivers
//
  const char* GetCoreJam(int idx);
  const char* GetOutputJam(int idx);
  const char* GetCriticalJam(int idx);
  const char* HandlerGetSPCTypeString();
  const char* HandlerTypeString();
  const char* HandlerGetStartString();
  const char* HandlerGetStopString();
  const char* HandlerGetContactorSetPointString();
  const char* HandlerSetContactorSetPointString();
  const char* HandlerGetContactorActualTempString();
  const char* HandlerGetHighGuardbandString();
  const char* HandlerGetLowGuardbandString();
  const char* HandlerSetHighGuardbandString();
  const char* HandlerSetLowGuardbandString();
  const char* HandlerGetSoakTimeString();
  const char* HandlerSetSoakTimeString();
  const char* HandlerGetIntocontactorString();
  const char* HandlerGetIntocontactorCompareString(boolean expectdisable);
  const char* HandlerSetIntocontactorString(boolean onoff);
  boolean     HandlerYieldBinNumFirst();     // Returns TRUE is handler yield string is BINNUM:BINCOUNT, false is reversed
  const char* HandlerGetYieldString();
  const char* HandlerClearYieldString();
  const char* HandlerGetSortYieldString();
  const char* HandlerClearSortYieldString();
  const char* HandlerGetAutoReprobeString();
  const char* HandlerRetractString();
  const char* HandlerInsertString();
  const char* HandlerGetJamNumberString();
  const char* HandlerGetTempEnableString();
  const char* HandlerGetStatusString();
  const char* HandlerGetTypeString();
  const char* HandlerGetSiteMapString();
  const char* HandlerGetNumSitesString();
  const char* HandlerGetIDString();
  const char* HandlerGetSWVersionString();
  const char* HandlerGetSocketDelayString();
  const char* HandlerGetXDimString();
  const char* HandlerGetYDimString();
  const char* HandlerGetPkgString();
  const char* HandlerGetGTRString();
  const char* HandlerGetGTVRString();
  const char* HandlerGetGTSString();
  const char* HandlerSetGTREnableString();
  const char* HandlerSetGTRDisableString();
  const char* HandlerGetGTREnableString();
  const char* HandlerSetRedLightString(boolean onoff);
  const char* HandlerGetSecurityLevelString();
  int         HandlerNumberContactorTempZones();
  int         HandlerEmptyStatusCheckValue();
  int         HandlerDoorsStatusCheckValue();
  int         GetMaxHandlerBin(); 
  int         GetMaxLegalHardBin();
  int         GetHandlerRetestBin();
  void        HandlerGetMinSWRev(int &major, int &minor);
  int         HandlerOperatorSecurityLevelValue();

//
//  Any overrides of usually "good" general functions
//

//
//  Any handler-specific functions, not in HandlerDriver
//
        char  GetCastlePlatformForBin(int hardbin);

//
// Overrides of functions found in HandlerDriver, if needed for this handler type
//
        boolean HandlerCheckSRQMask(int expect);
        boolean HandlerSetSRQMask();
        int HandlerSRQByte(int default_val);
        void HandlerLotStart(TIScreenType screentype, const char* smslotnum);
        boolean HandlerCheckTempSetPoint(int testtempvalue);
        char* HandlerGetPackage();
        boolean HandlerCheckHighGuard(int temperature);
        boolean HandlerCheckLowGuard(int temperature);
        int     HandlerGetTotalPartsSorted(boolean expect_no_response);
        boolean HandlerCheckTempEnabled();
        boolean HandlerCheckDoors();
        boolean HandlerCheckSiteMapEarlyExit();
        int     HandlerSortReadList(int *handlersummary, int totaltested);
        boolean HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr);
        void    HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev);
        TIOEEEventType HandlerGetHandlerStatus(char *handlerstatusstr);
        void HandlerGetBinsForSort(char sort, boolean *binarray);
        boolean HandlerGetAutoRescreenCategories(char* retestlist);
        void HandlerClearAutoRescreenCategories();
        void HandlerRestoreAutoRescreenCategories();
        boolean HandlerStartAutoRescreen(boolean *retestbinarray);
        void HandlerDownloadJamStatistics(const char* jamstatsfile, char* handlerid);
        boolean HandlerCheckHandlerSetups();
        boolean HandlerDisableSpecialStates();

};

#endif	// _HD_DeltaCastleRS232_HXX_
