
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HandlerDriver.hxx                
        VERSION NO.     : 1.17
        FILE CREATED    : 11/29/12 14:31:40
        PREVIOUS DELTA  : 10/31/11 13:16:16
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HandlerDriver.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HandlerDriver.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/26/09    Separate Handler RS232 code by type  ***/
/***  dvo   1.2     06/07/10    Add hooks to manage GTR mode         ***/
/***  dvo   1.3     06/07/10    Add function to tell if handler sends***/
/***                            package dimension in inches or mm    ***/
/***  dvo   1.4     06/26/10    Combine HandlerUpdateGTR and GTS     ***/
/***  dvo   1.5     07/30/10    Use new GTMode-based GT commands to  ***/
/***                            get GT counts; Fix code that sends   ***/
/***                            UNEXPECTED, UNTESTED reconciliation  ***/
/***                            D messages; Add support for vision   ***/
/***                            reject handling and security level   ***/
/***                            check; Fix HandlerSortCompareTester  ***/
/***                            bugs; Add HandlerCheckMaxLostUnits   ***/
/***  ags   1.6     08/06/10    Add Strip Test related functions     ***/
/***  dvo   1.7     09/11/10    Add HandlerGetIOMediaType and        ***/
/***                            HandlerSetSpecialSetups              ***/
/***  dvo   1.8     09/11/10    Add GetHandlerVisionBin              ***/
/***  dvo   1.9     09/14/10    Add HandlerCheckSiteMapUnitLimit     ***/
/***  dvo   1.10    09/27/10    Add HardBin to SetCurrentUnitData    ***/
/***  dvo   1.11    10/16/10    Change SetCurrentUnitData to search  ***/
/***                            for legal highest serial number; Fix ***/
/***                            condition UpdateCurrentGTData to let ***/
/***                            all UNTESTED and UNEXPECTED units get***/
/***                            counted; Fix string manipulation bug ***/
/***                            on empty Jam string in GetJamNumber  ***/
/***  dvo   1.12    10/20/10    Change HandlerUpdateGT process to    ***/
/***                            allow checking for duplicate between ***/
/***                            GTR and GTS                          ***/
/***  dvo   1.13    11/14/10    Correct HardBin # for Unexpected GTR ***/
/***                            unit to TestWare; Add SoftBins to    ***/
/***                            TestWare for Untested and Unexpected ***/
/***                            units                                ***/
/***  dvo   1.14    11/16/10    Keep up to 100 of most recent GTR    ***/
/***                            fails to compare to GTS fails to     ***/
/***                            avoid double-counts                  ***/
/***  ags   1.15    04/22/11    Add LFSH support functions           ***/
/***  dvo   1.16    06/23/11    Add HandlerGetNumberOfEnabledSites   ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************/
/*** Top Level Handler Driver for EVXA program                             ***/
/***                                                                       ***/
/***  DESCRIPTION:                                                         ***/
/***    This is the top-level global Handler driver. It will be invoke all ***/
/***    handler related functions, and will call correct handler-specific  ***/
/***    class functions if needed.                                         ***/
/***                                                                       ***/
/*****************************************************************************/

#ifndef _HandlerDriver_HXX_
#define _HandlerDriver_HXX_
#include "std_globs.hxx"
#include "event_timeout.hxx"
#include "TITypes.hxx"

const int MAX_RETEST_PLATFORMS = 20;
const int MAX_GT_LIST_LEN = 100;                                   
const int GT_RECORDS = 3;                                          
const int GT_SITE = 0;         // Meaning of GT record by position 
const int GT_SERNO = 1;                                            
const int GT_BIN = 2;                                              


class HandlerDriver
{
public:

//
// Constructor and Destructor
//
  HandlerDriver(TIHandlerType handlertype);
  virtual ~HandlerDriver();

//
// Utilities
//
          void SetCurrentUnitData(int array_size, const int *sernum, const int *site, const int *hardbin);
          void ClearCurrentUnitData();
          int  GetCurrentSerialNumber();
          int  GetCurrentHardBin();
          int  GetHighSerialSiteNumber();
          void UpdateTestWareDMessageData(int site, int serno, int bin, int softbin = 0);
          void ResetTestWareDPointer();
          void SendTestWareReconciliationDMessages(int gtdatabybin[MAX_SITE_PLUSONE][HANDLERBINSIZE], int numsites, int gtmode);
          void HandlerClearGTData(int gtdata[MAX_GT_LIST_LEN][GT_RECORDS]);
          int  HandlerAppendGTData(int dest[MAX_GT_LIST_LEN][GT_RECORDS], int source[MAX_GT_LIST_LEN][GT_RECORDS], int gtrecords, int savegtlen);
          void UpdateGTRecord(int gtrec[GT_RECORDS], int site, int serno, int bin);
          int  UpdateCurrentGTData(int gtdata[MAX_GT_LIST_LEN][GT_RECORDS], int currdatalen, char* hdlrstr, 
                                    const int savegtdata[MAX_GT_LIST_LEN][GT_RECORDS], const int savegtlen);


//
// Standard code, never overridden. Not declared virtual to
// prevent override from happening
//
          
          boolean is_critical_jam(const char* jamstr);
          boolean is_core_jam(const char* jamstr);
          boolean is_outp_jam(const char* jamstr);

          boolean IsDutInSocketCE(char* respstr);
          boolean HandlerHasParts();
          int HandlerReadIntValue(const char* inquiry);
          boolean HandlerOpUnimplemented(boolean fake_success, const char* callfn);
          boolean HandlerOpUnsupported(boolean fake_success, const char* callfn);

//
// Must always be in every HD Handler-specific driver
//

  virtual const char* GetCoreJam(int idx);
  virtual const char* GetOutputJam(int idx);
  virtual const char* GetCriticalJam(int idx);
  virtual const char* HandlerGetSPCTypeString();
  virtual const char* HandlerTypeString();
  virtual const char* HandlerGetStartString();
  virtual const char* HandlerGetStopString();
  virtual const char* HandlerGetContactorSetPointString();
  virtual const char* HandlerSetContactorSetPointString();
  virtual const char* HandlerGetContactorActualTempString();
  virtual const char* HandlerGetHighGuardbandString();
  virtual const char* HandlerGetLowGuardbandString();
  virtual const char* HandlerSetHighGuardbandString();
  virtual const char* HandlerSetLowGuardbandString();
  virtual const char* HandlerGetSoakTimeString();
  virtual const char* HandlerSetSoakTimeString();
  virtual const char* HandlerGetIntocontactorString();
  virtual const char* HandlerGetIntocontactorCompareString(boolean expectdisable);
  virtual const char* HandlerSetIntocontactorString(boolean onoff);
  virtual boolean     HandlerYieldBinNumFirst();     // Returns TRUE is handler yield string is BINNUM:BINCOUNT, false is reversed
  virtual const char* HandlerGetYieldString();
  virtual const char* HandlerClearYieldString();
  virtual const char* HandlerGetSortYieldString();
  virtual const char* HandlerClearSortYieldString();
  virtual const char* HandlerGetAutoReprobeString();
  virtual const char* HandlerRetractString();
  virtual const char* HandlerInsertString();
  virtual const char* HandlerGetJamNumberString();
  virtual const char* HandlerGetTempEnableString();
  virtual const char* HandlerGetStatusString();
  virtual const char* HandlerGetTypeString();
  virtual const char* HandlerGetSiteMapString();
  virtual const char* HandlerGetNumSitesString();
  virtual const char* HandlerGetIDString();
  virtual const char* HandlerGetSWVersionString();
  virtual const char* HandlerGetSocketDelayString();
  virtual const char* HandlerGetXDimString();
  virtual const char* HandlerGetYDimString();
  virtual const char* HandlerGetPkgString();
  virtual const char* HandlerGetGTRString();
  virtual const char* HandlerGetGTVRString();
  virtual const char* HandlerGetGTSString();
  virtual const char* HandlerSetGTREnableString();
  virtual const char* HandlerSetGTRDisableString();
  virtual const char* HandlerGetGTREnableString();
  virtual const char* HandlerGetSiteOffsetString();
  virtual const char* HandlerGetRowsColsString();
  virtual const char* HandlerGetStripIDString();
  virtual const char* HandlerGetXYString();
  virtual const char* HandlerSetLotNameString();
  virtual const char* HandlerSetRedLightString(boolean onoff);
  virtual const char* HandlerGetSecurityLevelString();
  virtual int         HandlerNumberContactorTempZones();
  virtual int         HandlerEmptyStatusCheckValue();
  virtual int         HandlerDoorsStatusCheckValue();
  virtual int         GetMaxHandlerBin(); 
  virtual int         GetMaxLegalHardBin();
  virtual int         GetHandlerRetestBin();
  virtual int         GetMaxHandlerSiteCapability();
  virtual void        HandlerGetMinSWRev(int &major, int &minor);
  virtual const char* GetMediaOrientationString();
  virtual const char* GetOriginLocString();


//
// Functions that may or may not be overriden in HD Handler-specific driver.
// Try to make these general when possible to limit code duplication.
//
  virtual int GetHandlerVisionBin();                 // Only for the few handlers with Vision inspection
  virtual const char* GetPollForPartsQueryString();
  virtual boolean IsSPCHandler();
  virtual boolean IsTIHandler();
  virtual boolean IsTIProber();
  virtual boolean IsTWACProber();
  virtual boolean IsTIStripHandler();
  virtual int GetMaxHandlerRule32LostUnitsAllowed(int sqty);
  virtual int GetMaxHandlerRule10MissingUnitsAllowed();
  virtual int GetMaxHandlerRule28MissingUnitsAllowed();
  virtual boolean PackageDimensionInInches();
  virtual int HandlerOperatorSecurityLevelValue();


  virtual boolean HandlerCheckSRQMask(int expect);
  virtual boolean HandlerSetSRQMask();
  virtual int HandlerSRQByte(int defalut_val);
  virtual void HandlerLotStart(TIScreenType screentype, const char* smslotnum);
  virtual boolean HandlerDisableSpecialStates();
  virtual boolean HandlerEndLot();
  virtual boolean HandlerAutomationCheck();
  virtual boolean HandlerIDCheck(const char * handlername);
  virtual boolean HandlerStartImmediate();
  virtual boolean HandlerStopImmediate();
  virtual boolean HandlerCheckTempSetPoint(int testtempvalue);
  virtual boolean HandlerCheckTemp(int checktemp);
  virtual char* HandlerGetPackage();
  virtual boolean HandlerSetTemp(int temperature);
  virtual boolean HandlerCheckActualTemp(int settemp, int guardband);
  virtual boolean HandlerCheckHighGuard(int temperature);
  virtual boolean HandlerCheckLowGuard(int temperature);
  virtual boolean HandlerSetHighGuard(int temperature);
  virtual boolean HandlerSetLowGuard(int temperature);
  virtual boolean HandlerSetSoakTime(int time_s);
  virtual int HandlerGetSoakTime();
  virtual boolean HandlerCheckSoakTime(int expected);
  virtual boolean HandlerSetIntocontactor(boolean disable);
  virtual boolean HandlerCheckIntocontactor(boolean disable);
  virtual boolean HandlerZeroBins();
  virtual boolean HandlerResetAutoReprobe();
  virtual boolean HandlerCheckAutoReprobe();
  virtual boolean HandlerRetractAllDevices(int numloadedsites);
  virtual boolean HandlerInsertAllDevices(int numloadedsites, boolean programloaddone);
  virtual int HandlerGetJamNumber(char* jamvalue);
  virtual int HandlerGetTotalPartsTested(boolean expect_no_response);
  virtual int HandlerGetTotalPartsUntested(boolean expect_no_response);
  virtual int HandlerGetTotalPartsSorted(boolean expect_no_response);
  virtual boolean HandlerCheckTempEnabled();
  virtual boolean HandlerCheckStorageEnabled();
  virtual boolean HandlerCheckEmpty(boolean endofsegment);
  virtual boolean HandlerCheckType();
  virtual boolean HandlerCheckDoors();
  virtual char* HandlerGetSiteMap();
  virtual boolean HandlerCheckSiteMap(const char* savedmap, int numsites, boolean initstate);
  virtual boolean HandlerCheckSiteMapCapability();
  virtual boolean HandlerCheckSiteMapEarlyExit();
  virtual int HandlerChucksEnabled();
  virtual int HandlerBinReadList(int *handlersummary, int totaltested);
  virtual int HandlerSortReadList(int *handlersummary, int totaltested);
  virtual boolean HandlerBinCompareTester(int totaltested, int* testerbins, char* failstr);
  virtual boolean HandlerSortCompareTester(int testersortcount, int* testerbins, int matchlimit, char* failstr);
  virtual void HandlerReadID(char* pTIHandlerID, char* pTIHandlerSWRev);
  virtual TIOEEEventType HandlerGetHandlerStatus(char *handlerstatusstr);
  virtual void HandlerReadSocketDelay(int socketdelay);
  virtual void HandlerCheckWaitForInput();
  virtual void HandlerRedLight(boolean onoff);
  virtual int HandlerGetPackageDimension(int &DIMX, int &DIMY);
  virtual void HandlerGetBinsForSort(char sort, boolean *binarray);
  virtual boolean HandlerGetAutoRescreenCategories(char* retestlist);
  virtual void HandlerGetAutoRescreenBins(char* sortstr, boolean* binarray);
  virtual void HandlerClearAutoRescreenCategories();
  virtual void HandlerRestoreAutoRescreenCategories();
  virtual boolean HandlerStartAutoRescreen(boolean *retestbinarray);
  virtual void HandlerDownloadJamStatistics(const char* jamstatsfile, char* handlerid);
  virtual void  HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites);
  virtual int HandlerGetNumberOfEnabledSites();
  virtual boolean HandlerCheckSiteMapVerifyMode();
  virtual boolean HandlerSetSiteMapVerifyMode(int verifycount);
  virtual boolean HandlerClearSiteMapVerifyMode();
  virtual void HandlerSetInitialSiteMapSites(int* sitelist, int maxsitecount);
  virtual void HandlerAddOneSiteMapSite(int* sitelist, int currsite, int maxsitecount);
  virtual boolean HandlerCheckSiteMapUnitLimit(int serialno, int enabledsites, int svcnum, int testedsites);
  virtual void HandlerAutoZ(char* autozresult);
  virtual boolean HandlerSetGTRMode(boolean onoff);
  virtual void HandlerUpdateGT(int gtbybin[MAX_SITE_PLUSONE][HANDLERBINSIZE], int gtmode, 
                                    int savegtdata[MAX_GT_LIST_LEN][GT_RECORDS], int &savegtlen);
  virtual void HandlerUpdateAllGTCounters(int gtscounters[MAX_SITE_PLUSONE][HANDLERBINSIZE], int gtrcounters[MAX_SITE_PLUSONE][HANDLERBINSIZE], 
                          int gtvrcounters[MAX_SITE_PLUSONE][HANDLERBINSIZE]);
  virtual char* HandlerGetIOMediaType();
  virtual void HandlerSetSpecialSetups();
  virtual boolean HandlerCheckHandlerSetups();
  virtual boolean HandlerCheckBinMixing(boolean *passfailbinarray);
  virtual boolean HandlerCheckMinSWRev();
  virtual boolean HandlerCheckSecurityLevel();
  virtual boolean HandlerCheckMaxLostUnits(int startqty);
  virtual void HandlerGetSiteOffsets(int *SiteXOffset, int * SiteYOffset);
  virtual void HandlerGetRowsCols(int &Rows, int &Cols);
  virtual void HandlerGetStripID(char * StripID);
  virtual void HandlerGetXY(char XPos, char YPos, int SOStrip, int EOStrip);
  virtual boolean HandlerSetLotName(const char * SMSLot);
  virtual boolean HandlerCheckStripOutputReader();
  virtual void  AddStripGTRData(const char *StripID, int site_num, int unit_num, int bin_num);
  virtual void  RemoveStripGTRData(const char *StripID);
  virtual void  ProcessStripGTRFile(const char *StripID);
  virtual void  HandlerGetMediaOrientation(int rot);
  virtual void  HandlerGetOriginLocation(int orloc);
  virtual void  HandlerCheckForUntestedStrips();

  



protected:
//
//  Variables global to this class and available to HD drivers
//

  TIHandlerType handler_type;
  boolean sitemapverifymodestatus;

  char     RetestPlatforms[MAX_RETEST_PLATFORMS];
  boolean  RetestPlatformsCleared;
  boolean  RetestPlatformsFound;
  char     HANDLER_WARNING_BANNER[2048];
  int      CurrentHighSerialNumber;
  int      CurrentHardBin;
  int      HighSerialSiteNumber;

  int SaveGTData[MAX_GT_LIST_LEN][GT_RECORDS];
  int SaveGTLen;

};

#endif	// _HandlerDriver_HXX_
