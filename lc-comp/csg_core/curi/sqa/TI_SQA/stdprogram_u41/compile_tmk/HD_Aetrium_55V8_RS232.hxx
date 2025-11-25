 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Aetrium_55V8_RS232.hxx                
        VERSION NO.     : 1.4
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 09/11/10 22:22:08
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Aetrium_55V8_RS232.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_Aetrium_55V8_RS232            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  ags   1.1     06/07/10    Add LT9730 handler type              ***/
/***  dvo   1.2     07/29/10    Add support for vision rejects and   ***/
/***                            operator security level check        ***/
/***  dvo   1.3     07/29/10    Remove GetPollForPartsQueryString,   ***/
/***                            the standard CE will do fine         ***/
/***  dvo   1.4     09/11/10    Add HandlerGetIOMediaType and        ***/
/***                            HandlerSetSpecialSetups              ***/
/***                                                                 ***/
/***********************************************************************/

/***************************************************************************/
/* Delta Castle Handler commands class                                   ***/
/*                                                                       ***/
/*  DESCRIPTION:                                                         ***/
/*	Implements the Aetrium 55V8  handler command set                 ***/
/*                                                                       ***/
/***************************************************************************/

#ifndef _HD_Aetrium_55V8_RS232_HXX_
#define _HD_Aetrium_55V8_RS232_HXX_
#include "std_globs.hxx"
#include "TITypes.hxx"


class HD_Aetrium_55V8_RS232 : public HandlerDriver
{
public:
  static const char* CRIT_JAM_STRS[256];
  static const char* CORE_JAM_STRS[256];
  static const char* OUTP_JAM_STRS[256];

//
// Constructor and Destructor
//
  HD_Aetrium_55V8_RS232(TIHandlerType handlertype);
  ~HD_Aetrium_55V8_RS232();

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
  const char* HandlerDisableAllSitesString();
  const char* HandlerDisableSiteString();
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
  int         GetMaxLegalHardBin();
  int         GetMaxHandlerBin();
  int         GetHandlerRetestBin();

//
//  Any overrides of usually "good" general functions
//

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
        void HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev);
        TIOEEEventType HandlerGetHandlerStatus(char *handlerstatusstr);
        int HandlerGetPackageDimension(int &DIMX, int &DIMY);
        boolean HandlerCheckSiteMapVerifyMode();
        boolean HandlerSetSiteMapVerifyMode(int verifycount);
        boolean HandlerClearSiteMapVerifyMode();
        void HandlerSetInitialSiteMapSites(int* sitelist, int maxsitecount);
        void HandlerAddOneSiteMapSite(int* sitelist, int currsite, int maxsitecount);
        void HandlerAutoZ(char* autozresult);
        char* HandlerGetIOMediaType();
        void HandlerSetSpecialSetups();
        boolean HandlerCheckHandlerSetups();
        boolean HandlerDisableSpecialStates();
        boolean HandlerCheckBinMixing(boolean *passfailbinarray);


};

#endif	// _HD_Aetrium_55V8_RS232_HXX_
