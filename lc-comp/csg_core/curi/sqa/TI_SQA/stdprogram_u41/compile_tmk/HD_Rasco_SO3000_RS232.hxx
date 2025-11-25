
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Rasco_SO3000_RS232.hxx
        VERSION NO.     : 1.4
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 05/05/11 16:05:53
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Rasco_SO3000_RS232.hxx
        copyright          Texas Instruments, Inc.

 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_Rasco_SO3000_RS232            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/10    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     06/07/10    Add support for managing GTR/GTS mode***/
/***  ags   1.3     03/07/11    Fix misc bugs from remote session    ***/
/***  ags   1.4     04/22/11    Update Rasco driver from TITL debug  ***/
/***  ags   1.5     05/05/11    Fix Security Level code              ***/
/***                                                                 ***/
/***********************************************************************/

/***************************************************************************/
/* Delta Castle Handler commands class                                   ***/
/*                                                                       ***/
/*  DESCRIPTION:                                                         ***/
/*	Implements the MultiTest9918 handler command set                 ***/
/*                                                                       ***/
/***************************************************************************/

#ifndef _HD_Rasco_SO3000_RS232_HXX_
#define _HD_Rasco_SO3000_RS232_HXX_
#include "std_globs.hxx"
#include "TITypes.hxx"


class HD_Rasco_SO3000_RS232 : public HandlerDriver
{
public:
  static const char* CRIT_JAM_STRS[256];
  static const char* CORE_JAM_STRS[256];
  static const char* OUTP_JAM_STRS[256];

//
// Constructor and Destructor
//
  HD_Rasco_SO3000_RS232(TIHandlerType handlertype);
  ~HD_Rasco_SO3000_RS232();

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
//  const char* HandlerSetContactorSetPointString();
  const char* HandlerGetContactorActualTempString();
  const char* HandlerGetHighGuardbandString();
  const char* HandlerGetLowGuardbandString();
//  const char* HandlerSetHighGuardbandString();
//  const char* HandlerSetLowGuardbandString();
  const char* HandlerGetSoakTimeString();
//  const char* HandlerSetSoakTimeString();
  const char* HandlerDisableAllSitesString();
  const char* HandlerGetIntocontactorString();
  const char* HandlerDisableSiteString();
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
  const char* HandlerGetGTSString();
  const char* HandlerGetGTVRString();
  const char* HandlerSetGTREnableString();
  const char* HandlerSetGTRDisableString();
  const char* HandlerGetGTREnableString();
  const char* HandlerSetRedLightString(boolean onoff);
  const char* HandlerGetSecurityLevelString();
  int         HandlerOperatorSecurityLevelValue();
  const char* HandlerGetSiteOffsetString();
  const char* HandlerGetRowsColsString();
  const char* HandlerGetStripIDString();
  const char* HandlerGetXYString();
  const char* HandlerSetLotNameString();
  int         HandlerNumberContactorTempZones();
  int         HandlerEmptyStatusCheckValue();
  int         HandlerDoorsStatusCheckValue();
  int         GetMaxHandlerBin();
  int         GetMaxLegalHardBin();
  int         GetHandlerRetestBin();
  const char* GetPollForPartsQueryString();
  void        HandlerGetMinSWRev(int &major, int &minor);
  const char* GetMediaOrientationString();
  const char* GetOriginLocString();
  boolean     HandlerCheckSiteMapCapability();



//
//  Any overrides of usually "good" general functions
//
  boolean IsTIStripHandler();           // Default is to assume it is not a Strip Handler, override is needed


//
//  Any handler-specific functions, not in HandlerDriver
//

//
// Overrides of functions found in HandlerDriver, if needed for this handler type
//
        int HandlerGetJamNumber(char* jamvalue);
        boolean HandlerEndLot();
        boolean HandlerCheckLotNameMode();
        boolean HandlerSetLotName(const char * SMSLot);
        void HandlerLotStart(TIScreenType screentype, const char* smslotnum);
        boolean HandlerCheckTempEnabled();
        TIOEEEventType HandlerGetHandlerStatus(char *handlerstatusstr);
        void  HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites);
        void HandlerAutoZ(char* autozresult);
        boolean HandlerCheckHandlerSetups();
        boolean HandlerCheckStripOutputReader();
//        void  InitStripGTRDataFile();
//        void  AddStripGTRData(const char *StripID, int site_num, int unit_num, int bin_num);
        void  RemoveStripGTRData(const char *StripID);
        void  ProcessStripGTRFile(const char *StripID);
        void  HandlerReadID(char* phandler_typeID, char* phandler_typeSWRev);
        void  HandlerCheckForUntestedStrips();
        boolean HandlerSetSiteMapVerifyMode(int verifycount);





};

#endif	// _HD_Rasco_SO3000_RS232_HXX_
