 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Yokogawa_HS2040_RS232.hxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 12/28/10 23:10:25
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Yokogawa_HS2040_RS232.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_DeltaCastleS232.hxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/10    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     06/07/10    Support for managing GTR mode; Change***/
/***                            "CZ sm?" to "CZ sitemap?"; Fix for   ***/
/***                            package dimension in millimeters; Fix***/
/***                            for "CZ svc?" non-existent query     ***/
/***  dvo   1.3     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check        ***/
/***  dvo   1.4     10/16/10    Add HandlerChucksEnabled and         ***/
/***                            HandlerGetEnabledSites to account for***/
/***                            special Yokogawa HS2040 commands     ***/
/***  dvo   1.5     12/28/10    Turn off SVC early exit for HS2040   ***/
/***                                                                 ***/
/***********************************************************************/

/***************************************************************************/
/* Delta Castle Handler commands class                                   ***/
/*                                                                       ***/
/*  DESCRIPTION:                                                         ***/
/*	Implements the DeltaCastle handler command set                   ***/
/*                                                                       ***/
/***************************************************************************/

#ifndef _HD_Yokogawa_HS2040_RS232_HXX_
#define _HD_Yokogawa_HS2040_RS232_HXX_
#include "std_globs.hxx"
#include "TITypes.hxx"


class HD_Yokogawa_HS2040_RS232 : public HandlerDriver
{
public:
  static const char* CRIT_JAM_STRS[256];
  static const char* CORE_JAM_STRS[256];
  static const char* OUTP_JAM_STRS[256];

//
// Constructor and Destructor
//
  HD_Yokogawa_HS2040_RS232(TIHandlerType handlertype);
  ~HD_Yokogawa_HS2040_RS232();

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

  boolean     PackageDimensionInInches();

//
//  Any handler-specific functions, not in HandlerDriver
//

//
// Overrides of functions found in HandlerDriver, if needed for this handler type
//
        char* HandlerGetPackage();
        boolean HandlerRetractAllDevices(int numloadedsites);
        boolean HandlerInsertAllDevices(int numloadedsites, boolean programloaddone);
        int     HandlerGetTotalPartsSorted(boolean expect_no_response);
        boolean HandlerCheckSiteMapEarlyExit();
        int     HandlerChucksEnabled();
        int     HandlerSortReadList(int *handlersummary, int totaltested);
        boolean HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr);
        TIOEEEventType HandlerGetHandlerStatus(char *handlerstatusstr);
        void  HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites);
        boolean HandlerSetSiteMapVerifyMode(int verifycount);
        boolean HandlerSetGTRMode(boolean onoff);

};

#endif	// _HD_Yokogawa_HS2040_RS232_HXX_
