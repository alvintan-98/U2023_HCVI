
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_MultiTestRS232.hxx                
        VERSION NO.     : 1.4
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 07/29/10 13:15:35
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_MultiTestRS232.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_MultiTestRS232                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/10    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     04/27/10    Fix a few compile bugs               ***/
/***  dvo   1.3     06/07/10    Add support for GTR management       ***/
/***  dvo   1.4     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check        ***/
/***                                                                 ***/
/***********************************************************************/

/***************************************************************************/
/* Delta Castle Handler commands class                                   ***/
/*                                                                       ***/
/*  DESCRIPTION:                                                         ***/
/*	Implements the MultiTest9918 handler command set                 ***/
/*                                                                       ***/
/***************************************************************************/

#ifndef _HD_MultiTestRS232_HXX_
#define _HD_MultiTestRS232_HXX_
#include "std_globs.hxx"
#include "TITypes.hxx"


class HD_MultiTestRS232 : public HandlerDriver
{
public:
  static const char* CRIT_JAM_STRS[256];
  static const char* CORE_JAM_STRS[256];
  static const char* OUTP_JAM_STRS[256];

//
// Constructor and Destructor
//
  HD_MultiTestRS232(TIHandlerType handlertype);
  ~HD_MultiTestRS232();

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
  void        HandlerGetMinSWRev(int &major, int &minor);
  int         HandlerOperatorSecurityLevelValue();
  int         GetMaxHandlerBin();
  int         GetMaxLegalHardBin();
  int         GetHandlerRetestBin();
  const char* GetPollForPartsQueryString();

//
//  Any overrides of usually "good" general functions
//
  boolean     IsSPCHandler();


//
//  Any handler-specific functions, not in HandlerDriver
//

//
// Overrides of functions found in HandlerDriver, if needed for this handler type
//
        int GetMaxHandlerRule32LostUnitsAllowed(int sqty);
        int GetMaxHandlerRule10MissingUnitsAllowed();
        int GetMaxHandlerRule28MissingUnitsAllowed();
        char* HandlerGetPackage();
        boolean HandlerSetIntocontactor(boolean disable);
        boolean HandlerCheckIntocontactor(boolean disable);
        boolean HandlerRetractAllDevices(int numloadedsites);
        boolean HandlerInsertAllDevices(int numloadedsites, boolean programloaddone);
        int HandlerGetJamNumber(char* jamvalue);
        int HandlerGetTotalPartsTested(boolean expect_no_response);
        int HandlerGetTotalPartsUntested(boolean expect_no_response);
        int HandlerGetTotalPartsSorted(boolean expect_no_response);
        boolean HandlerCheckTempEnabled();
        boolean HandlerCheckDoors();
        boolean HandlerCheckSiteMapCapability();
        boolean HandlerCheckSiteMapEarlyExit();
        int HandlerBinReadList(int *handlersummary, int totaltested);
        void HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev);
        TIOEEEventType HandlerGetHandlerStatus(char *handlerstatusstr);
        int HandlerGetPackageDimension(int &DIMX, int &DIMY);
        void  HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites);
        void HandlerAutoZ(char* autozresult);
        boolean HandlerSetGTRMode(boolean onoff);
        boolean HandlerCheckBinMixing(boolean *passfailbinarray);


};

#endif	// _HD_MultiTestRS232_HXX_
