
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_DeltaSummitRS232.hxx                
        VERSION NO.     : 1.7
        FILE CREATED    : 11/29/12 14:31:43
        PREVIOUS DELTA  : 10/04/12 13:27:39
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_DeltaSummitRS232.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_DeltSummitRS232.hxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     05/07/10    HandlerCheckSoakTime always return   ***/
/***                            TRUE                                 ***/
/***  dvo   1.3     06/07/10    Support changes to manage GTR mode   ***/
/***  dvo   1.4     06/30/10    Add Summit HandlerBinReadList        ***/
/***  dvo   1.5     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check        ***/
/***  dvo   1.6     06/28/11    Return 1 from HandlerEnabledSites    ***/
/***  dvo   1.7     10/04/12    Add Summit specific HandlerReadID to ***/
/***                            get SW Rev correctly                 ***/
/***                                                                 ***/
/***********************************************************************/

/***************************************************************************/
/* Delta Summit Handler commands class                                   ***/
/*                                                                       ***/
/*  DESCRIPTION:                                                         ***/
/*	Implements the DeltaSummit handler command set                   ***/
/*                                                                       ***/
/***************************************************************************/

#ifndef _HD_DeltaSummitRS232_HXX_
#define _HD_DeltaSummitRS232_HXX_
#include "std_globs.hxx"
#include "TITypes.hxx"

const int SUMMIT_YIELD_WAIT = 5;    // Wait in ms for Summit CZ yield loop

class HD_DeltaSummitRS232 : public HandlerDriver
{
public:
  static const char* CRIT_JAM_STRS[256];
  static const char* CORE_JAM_STRS[256];
  static const char* OUTP_JAM_STRS[256];

//
// Constructor and Destructor
//
  HD_DeltaSummitRS232(TIHandlerType handlertype);
  ~HD_DeltaSummitRS232();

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
        char  GetSummitPlatformForBin(int hardbin);

//
// Overrides of functions found in HandlerDriver, if needed for this handler type
//
        boolean HandlerCheckSoakTime(int expected);
        char*   HandlerGetPackage();
        int     HandlerGetTotalPartsTested(boolean expect_no_response);
        int     HandlerGetTotalPartsSorted(boolean expect_no_response);
        int     HandlerChucksEnabled();
        int     HandlerBinReadList(int *handlersummary, int totaltested);
        int     HandlerSortReadList(int *handlersummary, int totaltested);
        boolean HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr);
        void    HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev);
        TIOEEEventType HandlerGetHandlerStatus(char *handlerstatusstr);
        int     HandlerGetNumberOfEnabledSites();
        void HandlerDownloadJamStatistics(const char* jamstatsfile, char* handlerid);
        boolean HandlerSetGTRMode(boolean onoff);

};

#endif	// _HD_DeltaSummitRS232_HXX_
