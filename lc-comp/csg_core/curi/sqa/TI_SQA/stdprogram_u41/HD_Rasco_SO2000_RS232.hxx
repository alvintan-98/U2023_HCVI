 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Rasco_SO2000_RS232.hxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 08/01/11 10:20:11
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Rasco_SO2000_RS232.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_Rasco_SO2000_RS232.cxx        ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  phb   1.1     07/25/11    Inital release of SO2000 driver      ***/
/***  dvo   1.2     07/26/11    Add correct SCCS header              ***/
/***  dvo   1.3     08/01/11    Add GetMaxLegalHardBin               ***/
/***                                                                 ***/
/***********************************************************************/

/***************************************************************************/
/* Delta Castle Handler commands class                                   ***/
/*                                                                       ***/
/*  DESCRIPTION:                                                         ***/
/*	Implements the DeltaCastle handler command set                   ***/
/*                                                                       ***/
/***************************************************************************/

#ifndef _HD_Rasco_SO2000_RS232_HXX_
#define _HD_Rasco_SO2000_RS232_HXX_
#include "std_globs.hxx"
#include "TITypes.hxx"


class HD_Rasco_SO2000_RS232 : public HandlerDriver
{
public:
  static const char* CRIT_JAM_STRS[256];
  static const char* CORE_JAM_STRS[256];
  static const char* OUTP_JAM_STRS[256];

//
// Constructor and Destructor
//
  HD_Rasco_SO2000_RS232(TIHandlerType handlertype);
  ~HD_Rasco_SO2000_RS232();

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
  boolean IsSPCHandler();

//
//  Any handler-specific functions, not in HandlerDriver
//
        char  GetCastlePlatformForBin(int hardbin);

//
// Overrides of functions found in HandlerDriver, if needed for this handler type
//
          boolean HandlerIDCheck(const char * handlername);
          boolean HandlerStartImmediate();
          boolean HandlerStopImmediate();
          boolean HandlerCheckTempSetPoint(int testtempvalue);
          boolean HandlerCheckTemp(int checktemp);
          char* HandlerGetPackage();
          boolean HandlerSetTemp(int temperature);
          boolean HandlerCheckActualTemp(int settemp, int guardband);
          boolean HandlerCheckHighGuard(int temperature);
          boolean HandlerCheckLowGuard(int temperature);
          boolean HandlerSetHighGuard(int temperature);
          boolean HandlerSetLowGuard(int temperature);
          boolean HandlerSetSoakTime(int time_s);
          int HandlerGetSoakTime();
          boolean HandlerCheckSoakTime(int expected);
          boolean HandlerSetIntocontactor(boolean disable);
          boolean HandlerCheckIntocontactor(boolean disable);
          boolean HandlerZeroBins();
          boolean HandlerResetAutoReprobe();
          boolean HandlerCheckAutoReprobe();
          boolean HandlerRetractAllDevices(int numloadedsites);
          boolean HandlerInsertAllDevices(int numloadedsites, boolean programloaddone);
          int HandlerGetJamNumber(char* jamvalue);
          int HandlerGetTotalPartsTested(boolean expect_no_response);
          int HandlerGetTotalPartsUntested(boolean expect_no_response);
          int HandlerGetTotalPartsSorted(boolean expect_no_response);
          boolean HandlerCheckTempEnabled();
          boolean HandlerCheckStorageEnabled();
          boolean HandlerCheckEmpty(boolean endofsegment);
          boolean HandlerCheckType();
          boolean HandlerCheckDoors();
          char* HandlerGetSiteMap();
          boolean HandlerCheckSiteMap(const char* savedmap, int numsites, boolean initstate);
          boolean HandlerCheckSiteMapCapability();
          boolean HandlerCheckSiteMapEarlyExit();
          int HandlerChucksEnabled();
          int HandlerBinReadList(int *handlersummary, int totaltested);
          int HandlerSortReadList(int *handlersummary, int totaltested);
          boolean HandlerBinCompareTester(int totaltested, int* testerbins, char* failstr);
          boolean HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr);
          void HandlerReadID(char* pTIHandlerID, char* pTIHandlerSWRev);
          TIOEEEventType HandlerGetHandlerStatus(char *handlerstatusstr);
          void HandlerReadSocketDelay(int socketdelay);
          void HandlerCheckWaitForInput();
          void HandlerRedLight(boolean onoff);
          int HandlerGetPackageDimension(int &DIMX, int &DIMY);
          void HandlerGetBinsForSort(char sort, boolean *binarray);
          void  HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites);
          boolean HandlerCheckSiteMapVerifyMode();
          boolean HandlerSetSiteMapVerifyMode(int verifycount);
          boolean HandlerClearSiteMapVerifyMode();
          void HandlerAutoZ(char* autozresult);
          boolean HandlerSetGTRMode(boolean onoff);
          boolean HandlerCheckMinSWRev();


};

#endif	// _HD_Rasco_SO2000_RS232_HXX_
