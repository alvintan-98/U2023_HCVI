 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Pentamaster_PM60_RS232.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 07/26/11 14:29:26
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Pentamaster_PM60_RS232.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_Pentamaster_PM60S232.hxx      ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  phb   1.1     07/25/11    Initial Release                      ***/
/***  dvo   1.2     07/26/11    Add correct SCCS header              ***/
/***                                                                 ***/
/***********************************************************************/

/***************************************************************************/
/* Delta Edge Handler commands class                                     ***/
/*                                                                       ***/
/*  DESCRIPTION:                                                         ***/
/*	Implements the Pentamaster_PM60 handler command set              ***/
/*                                                                       ***/
/***************************************************************************/

#ifndef _HD_Pentamaster_PM60_RS232_HXX_
#define _HD_Pentamaster_PM60_RS232_HXX_
#include "std_globs.hxx"
#include "TITypes.hxx"


class HD_Pentamaster_PM60_RS232 : public HandlerDriver
{
public:
  static const char* CRIT_JAM_STRS[256];
  static const char* CORE_JAM_STRS[256];
  static const char* OUTP_JAM_STRS[256];

//
// Constructor and Destructor
//
  HD_Pentamaster_PM60_RS232(TIHandlerType handlertype);
  ~HD_Pentamaster_PM60_RS232();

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
        char  GetEdgePlatformForBin(int hardbin);

//
// Overrides of functions found in HandlerDriver, if needed for this handler type
//
//        boolean HandlerCheckSRQMask(int expect);
//        boolean HandlerSetSRQMask();
//        int HandlerSRQByte(int default_val);
//        void HandlerLotStart(TIScreenType screentype, const char* smslotnum);
        boolean HandlerCheckTempSetPoint(int testtempvalue);
        char* HandlerGetPackage();
        boolean HandlerCheckHighGuard(int temperature);
        boolean HandlerCheckLowGuard(int temperature);
        int     HandlerGetTotalPartsSorted(boolean expect_no_response);
        boolean HandlerCheckTempEnabled();
        boolean HandlerCheckDoors();
        int     HandlerSortReadList(int *handlersummary, int totaltested);
        boolean HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr);
        TIOEEEventType HandlerGetHandlerStatus(char *handlerstatusstr);
        void HandlerGetBinsForSort(char sort, boolean *binarray);
//        boolean HandlerStartAutoRescreen(boolean *retestbinarray);
//        void HandlerDownloadJamStatistics(const char* jamstatsfile, char* handlerid);
        boolean HandlerCheckHandlerSetups();
        boolean HandlerDisableSpecialStates();

};

#endif	// _HD_Pentamaster_PM60_RS232_HXX_
