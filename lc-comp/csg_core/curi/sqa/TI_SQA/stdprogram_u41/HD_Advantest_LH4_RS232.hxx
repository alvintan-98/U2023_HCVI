
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Advantest_LH4_RS232.hxx                
        VERSION NO.     : 1.6
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 06/26/12 21:27:44
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Advantest_LH4_RS232.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_Advantest_LH4_S232.hxx        ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     12/07/10    Add Advantest LH4                    ***/
/***  dvo   1.2     10/06/11    Add HandlerSetSiteMapVerifyMode to   ***/
/***                            handle lack of "CZ svc?" command;    ***/
/***                            Add HandlerGetEnabledSites and       ***/
/***                            HandlerChucksEnabled                 ***/
/***  dvo   1.3     10/18/11    Add HandlerClearSiteMapVerifyMode to ***/
/***                            handle lack of "CZ svc?" command     ***/
/***  phb   1.4     03/06/12    Accidental SCCS rev                  ***/
/***  phb   1.5     03/08/12    Added HandlerCheckTempEnabled and    ***/
/***                            HandlerCheckLowTempEnabled to allow  ***/
/***                            cold temp settings                   ***/
/***  dvo   1.6     06/13/12    Add PackageDimensionInInches         ***/
/***                                                                 ***/
/***********************************************************************/

/***************************************************************************/
/* Delta Matrix Handler commands class                                   ***/
/*                                                                       ***/
/*  DESCRIPTION:                                                         ***/
/*	Implements the Advantest_LH4_ handler command set                ***/
/*                                                                       ***/
/***************************************************************************/

#ifndef _HD_Advantest_LH4_RS232_HXX_
#define _HD_Advantest_LH4_RS232_HXX_
#include "std_globs.hxx"
#include "TITypes.hxx"


class HD_Advantest_LH4_RS232 : public HandlerDriver
{
public:
  static const char* CRIT_JAM_STRS[512];
  static const char* CORE_JAM_STRS[512];
  static const char* OUTP_JAM_STRS[512];

//
// Constructor and Destructor
//
  HD_Advantest_LH4_RS232(TIHandlerType handlertype);
  ~HD_Advantest_LH4_RS232();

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
  const char* HandlerGetLowTempEnableString();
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

//
//  Any overrides of usually "good" general functions
//
  int         GetHandlerVisionBin();
  boolean     PackageDimensionInInches();
  int         HandlerOperatorSecurityLevelValue();

//
//  Any handler-specific functions, not in HandlerDriver
//
        char  GetMatrixPlatformForBin(int hardbin);

//
// Overrides of functions found in HandlerDriver, if needed for this handler type
//
        boolean HandlerRetractAllDevices(int numloadedsites);
        boolean HandlerInsertAllDevices(int numloadedsites, boolean programloaddone);
        boolean HandlerCheckDoors();
        boolean HandlerCheckSiteMapEarlyExit();
        int     HandlerChucksEnabled();
        TIOEEEventType HandlerGetHandlerStatus(char *handlerstatusstr);
        void HandlerGetBinsForSort(char sort, boolean *binarray);
        boolean HandlerStartAutoRescreen(boolean *retestbinarray);
        void HandlerDownloadJamStatistics(const char* jamstatsfile, char* handlerid);
        void    HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites);
        boolean HandlerSetSiteMapVerifyMode(int verifycount);
        boolean HandlerClearSiteMapVerifyMode();
        boolean HandlerSetGTRMode(boolean onoff);
        boolean HandlerCheckHandlerSetups();
        boolean HandlerCheckTempEnabled();

};

#endif	// _HD_Advantest_LH4_RS232_HXX_
