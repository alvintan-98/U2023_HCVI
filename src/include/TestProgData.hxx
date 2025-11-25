//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: TestProgData.hxx
// Created: Nov 09, 1995
// Description:
//   This class is used to store global values for enVision test programs. Each
//   value is an expression with a name that cn be referenced from other
//   expressions. 
//

#ifndef TESTPROGDATA_HXX
#define TESTPROGDATA_HXX

#include <tr_typedefs.h>
#include <symtab.hxx>
#include <Multisite.hxx>
#include <Calibration.hxx>
#include "Chrptr1dArray.hxx"
#include <vector>

namespace UTL { class TestProgram; }		// forward declaration

class EVO_TestProgData
  : public BaseSymbol
{
  public:

    EVO_TestProgData(ev_CascadeSite &LoadedSites);
    // Only the default constructor is supported because there can only ever be
    // one of these objects. Essentially this is here only for the expr
    // table. Its type is EV_TEST_PROG. Each expression inside this should have
    // a name.
    
    ~EVO_TestProgData();
    
    static const char* const TestProgDataName;
    // The name of this object in the symbol table.

    const char* GetCalMethod(ev_ExprDisplayMode=Expr::GetDisplayMode()) const;

    void SetCalMethod(const char* method);
    // ev_cal_method is declared in exec/test_methods/ExprEnums.0. Currently
    // there's only Standard and Focus that are supported, but an enumeration
    // was used for 2 reasons:
    // 1. It's clearer what the value means
    // 2. It's extensible, where a boolean would not be
    const Expr* GetCalMethodExpr() const { return &CalMethod; }
    static const char* const CalMethodName;
    boolean StandardCalOnly() const;

    //////////////////////////////////////////////////////////////////////////
    // Changes moved from TestProg.hxx
    //////////////////////////////////////////////////////////////////////////
    void SetFileName(const char *fileName);
    const char* GetFileName();
    const char* GetPathName();
    const char* GetProgFileName();
    const char *GetProgName();
    void SetProgName(const char *name);
    const char *GetDevice ();
    void SetDevice (const char *device);
    const char *GetLotId ();
    void SetLotId (const char *lotid);
    const char *GetNextLotId ();
    void SetNextLotId (const char *lotid);
    void UpdateLotId();
    const char *GetSublotId ();
    void SetSublotId (const char *sublotid);
    const char *GetNextSublotId ();
    void SetNextSublotId (const char *sublotid);
    const char *GetLotDesc ();
    void SetLotDesc (const char *d);
    const char *GetLotStatusTest ();
    void SetLotStatusTest (const char *test);
    EV_LOT_BURN GetLotStatusBurn ();
    void SetLotStatusBurn (int burn);
    struct EV_LOTSTATUS GetLotStatus ();
    void SetLotStatus (struct EV_LOTSTATUS st); 
    const char *GetLotStartTime ();
    void SetLotStartTime (const char *lotStartTime);
    const char *GetProdId ();
    void SetProdId (const char *prodid);
    const char *GetFabId ();
    void SetFabId (const char *fabid);
    const char *GetNextFabId ();
    void SetNextFabId (const char *fabid);
    const char *GetWaferId ();
    void SetWaferId (const char *waferid=NULL);
    const char *GetNextWaferId ();
    void SetNextWaferId (const char *waferid);
    void UpdateWaferId();
    const char *GetPHId ();
    void SetPHId (const char *phid);
    const char *GetNextPHId ();
    void SetNextPHId (const char *phid);
    const char *GetUser ();
    void SetUser (const char *userid);
    const char *GetOperator ();
    void SetOperator (const char *op);
    const char *GetOpTime ();
    void SetOpTime (const char *optime);
    const char *GetShift ();
    void SetShift (const char *shift);
    //   Tester Status
    const char *GetTsName ();
    void SetTsName (const char *tshost);
    const char *GetTcName ();
    void SetTcName (const char *tchost);
    const char *GetTesterType ();
    void SetTesterType (const char *testertype);
    const char *GetLoadTime ();
    void SetLoadTime (const char *time);
    const char * GetPartText (ev_SiteNumber site = ev_AllSites);
    void SetPartText(const char *part_text, ev_SiteNumber site = ev_AllSites);
    Expr & GetPartTextExpr();
    void SetLotRetest(bool);
    bool GetLotRetest() const;
    void SetLotRetestBins(const std::vector<int> &bins);
    void SetLotRetestBins(const std::vector<std::string> &bins);
    const IntArray &GetLotRetestBinNumbers() const; 
    const Chrptr1dArray &GetLotRetestBinNames() const;

    int32 GetParamCheck ();
    void SetParamCheck (int32 d);
    boolean GetCheckSpecsOnFlownode() const;
    void SetCheckSpecsOnFlownode(boolean);

    boolean GetFaultCheck() const;
    void SetFaultCheck(boolean);

    const char *GetDlgHeader ();
    void SetDlgHeader (const char *name);
    const char *GetDlgComment ();
    void SetDlgComment (const char *name);
    int GetDlgSamplingSize (int dlog_index = 0);
    void SetDlgSamplingSize (int s, int dlog_index = -1);
    int GetDlgFuncFails ();
    void SetDlgFuncFails (int f);
    int GetDlgScanFails ();
    void SetDlgScanFails (int f);
    boolean GetDefaultDlogMode ();
    void SetDefaultDlogMode (boolean mode);
    int GetDefaultDlogBefore();
    void SetDefaultDlogBefore(int b);
    boolean GetExtendedDlog ();
    void SetExtendedDlog (boolean mode);
    boolean GetDlogAllDeviceInfo ();
    void SetDlogAllDeviceInfo (boolean mode);
    boolean GetDlogAllSegmentInfo ();
    void SetDlogAllSegmentInfo (boolean mode);
    boolean GetMulticolumnDlog ();
    void SetMulticolumnDlog (boolean mode);
    boolean GetDlogAllTestDescInfo ();
    void SetDlogAllTestDescInfo (boolean mode);
    boolean GetCollectTestSummaryInfo ();
    void SetCollectTestSummaryInfo (boolean mode);
    void  SetDlogSetupTime(const char *time);
    boolean GetUniformDlogUnitsScaling ();
    void SetUniformDlogUnitsScaling(boolean mode);
 
    Expr *GetTestIdFilter(int dlog_index);
    void SetTestIdFilter(int dlog_index, const char* filter);
    const char* GetFileDestination(int dlog_index);
    void SetFileDestination(int dlog_index, const char* dest);
    Expr *GetDlgFileFreq(int dlog_index);
    void SetDlgFileFreq(int dlog_index, const char* freq);
    Expr *GetFileDestinationExpr(int dlog_index);

    Expr *GetDlogType(int dlog_index);
    void  SetDlogType(int dlog_index, const char *type);
    void  SetDlogType(int dlog_index, bool inlineQA);
    bool  IsDlogTypeInlineQA(int dlog_index);
   
    const char *GetSumHeader ();
    void SetSumHeader (const char *s);
    const char *GetSumComment ();
    void SetSumComment (const char *s);
    boolean GetUpdateBreakout();
    void SetUpdateBreakout(boolean b);

    void SetBeforeFailCount(int numvec, ev_SiteNumber site = ev_AllSites);
    int  GetBeforeFailCount(ev_SiteNumber site = ev_AllSites);
    void SetAfterFailCount(int numvec, ev_SiteNumber site = ev_AllSites);
    int  GetAfterFailCount(ev_SiteNumber site = ev_AllSites);

    //   Wafer Coords
    void SetXWaferCoord(int xcoord, ev_SiteNumber site = ev_AllSites);
    int  GetXWaferCoord(ev_SiteNumber site = ev_AllSites);
    void SetYWaferCoord(int ycoord, ev_SiteNumber site = ev_AllSites);
    int  GetYWaferCoord(ev_SiteNumber site = ev_AllSites);
    void SetXOverallWaferCoord(int xcoord, ev_SiteNumber site = ev_AllSites);
    int  GetXOverallWaferCoord(ev_SiteNumber site = ev_AllSites);
    void SetYOverallWaferCoord(int ycoord, ev_SiteNumber site = ev_AllSites);
    int  GetYOverallWaferCoord(ev_SiteNumber site = ev_AllSites);

    //   Summary
    boolean GetUpdateFinal (ev_SiteNumber site = ev_AllSites);
    void SetUpdateFinal (boolean b,ev_SiteNumber site = ev_AllSites);
    boolean GetClearPartial (ev_SiteNumber site = ev_AllSites);
    void SetClearPartial (boolean b,ev_SiteNumber site = ev_AllSites);
    boolean GetClearFinal (ev_SiteNumber site = ev_AllSites);
    void SetClearFinal (boolean b,ev_SiteNumber site = ev_AllSites);
    boolean GetSummaryBySite() const;
    void SetSummaryBySite(boolean b);

    int  GetHead ();
    void SetHead (int testhead);

    int32 GetFirstSerial (ev_SiteNumber site = ev_AllSites);
    void SetFirstSerial (int32 no, ev_SiteNumber site = ev_AllSites);

			// *******  Tester Init & Quick Diag  *****
    const char *GetInitHeader ();
    void SetInitHeader (const char *s);
    const char *GetInitComment ();
    void SetInitComment (const char *s);

    // Test Prog Output
    const char *GetTPHeader ();
    void SetTPHeader (const char *s);
    const char *GetTPComment ();
    void SetTPComment (const char *s);

    int  GetLastBin ();
    int  GetLastHWBin ();
    void SetTotalPass (int num,ev_SiteNumber site = ev_AllSites);
    void SetTotalFail (int num,ev_SiteNumber site = ev_AllSites);
    int GetTotalPass (ev_SiteNumber site = ev_AllSites);
    int GetTotalFail (ev_SiteNumber site = ev_AllSites);
    void IncrementTotalPass (ev_SiteNumber site = ev_AllSites);
    void IncrementTotalFail (ev_SiteNumber site = ev_AllSites);
    void DecrementTotalPass (ev_SiteNumber site = ev_AllSites);
    void DecrementTotalFail (ev_SiteNumber site = ev_AllSites);
    void SetTotalPassFinal (int num,ev_SiteNumber site = ev_AllSites);
    void SetTotalFailFinal (int num,ev_SiteNumber site = ev_AllSites);
    int GetTotalPassFinal (ev_SiteNumber site = ev_AllSites); 
    int GetTotalFailFinal (ev_SiteNumber site = ev_AllSites);

    int32 GetLoopNum ();
    int32 GetNextSerial (ev_SiteNumber site = ev_AllSites);
    void AssignNextSerial(int32 ser_no, ev_SiteNumber site = ev_AllSites);
    void SetNextSerial (int32 no, ev_CascadeSite &OverallLoadedSites,
			ev_CascadeSite &OverallSelectedSites);
    int32 GetCurSerial (ev_CascadeSite &OverallSelectedSites, ev_SiteNumber site = ev_AllSites);
    void SetCurSerial (int32 no, ev_CascadeSite &OverallSelectedSites);    // set current serial
    void UpdateSerial(ev_CascadeSite &OverallSelectedSites);   // called at start of test
    
    void SetAioDefaultFile(const char *s);
    const char* GetAioDefaultFile();
    void SetAioDefaultPath(const char *s);
    const char* GetAioDefaultPath();

    double GetevInitTime();
    void SetevInitTime(double d);
    double GetevEndExecTime();
    void SetevEndExecTime(double d);
    double GetevIndexTime();
    void SetevIndexTime(double d);
    double GetevFirstExecTime();
    void SetevFirstExecTime(double d);
    double GetevExecTime();
    void SetevExecTime(double d);
    double GetevMinExecTime();
    void SetevMinExecTime(double d);
    double GetevTPLoadTime();
    void SetevTPLoadTime(double d);
    double GetevPatLoadTime();
    void SetevPatLoadTime(double d);
    double GetevResolveTime();
    void SetevResolveTime(double d);
    double GetevCalibrationTime();
    void SetevCalibrationTime(double d);

    boolean IsSystemVariable(Expr *expr);

    void SetFastBinning(boolean val);
    boolean GetFastBinning() const;

    friend class UTL::TestProgram;

    void DebugDump(FILE *fout,
		   unsigned int indent,
		   const char* section) const;

    static const Expr* GetProgNameExpr();
    static const Expr* GetUserExpr ();
    static const Expr* GetFileNameExpr();
    static const Expr* GetDeviceExpr ();
    static const Expr* GetLotIdExpr ();
    static const Expr* GetSublotIdExpr ();
    static const Expr* GetLotStatusBurnExpr ();
    static const Expr* GetLotStartTimeExpr ();
    static const Expr* GetLotDescExpr ();
    static const Expr* GetProdIdExpr ();
    static const Expr* GetWaferIdExpr ();
    static const Expr* GetFabIdExpr ();
    static const Expr* GetPHIdExpr ();
    static const Expr* GetLoadTimeExpr ();
    static const Expr* GetShiftExpr ();
    static const Expr* GetOperatorExpr ();
    static const Expr* GetHeadExpr();
    static const Expr* GetDlgHeaderExpr ();
    static const Expr* GetActiveFlowNameExpr(); 
    static const Expr* GetActiveLoadboardExpr();
    static const Expr* GetDlgCommentExpr ();
    static const Expr* GetSumHeaderExpr ();
    static const Expr* GetSumCommentExpr ();
    static const Expr* GetTsNameExpr ();
    static const Expr* GetTcNameExpr ();

    // new fields added for STDF records (MIR, etc.)...
    static const Expr* GetActiveLoadBrdName ();
    static const Expr* GetAuxDataFile ();
    static const Expr* GetCardId ();
    static const Expr* GetCardType ();
    static const Expr* GetCommandMode ();
    static const Expr* GetContactorId ();
    static const Expr* GetContactorType ();
    static const Expr* GetDIBType ();
    static const Expr* GetDateCode ();
    static const Expr* GetDesignRev ();
    static const Expr* GetDispCode ();
    static const Expr* GetEngrLotId ();
    static const Expr* GetExecDesc ();
    static const Expr* GetExtEquipId ();
    static const Expr* GetExtEquipType ();
    static const Expr* GetFabWaferFrame ();
    static const Expr* GetFabWaferId ();
    static const Expr* GetFileNameRev ();
    static const Expr* GetHandlerType ();
    static const Expr* GetIfCableId ();
    static const Expr* GetIfCableType ();
    static const Expr* GetLaserId ();
    static const Expr* GetLaserType ();
    static const Expr* GetLoadBrdId ();
    static const Expr* GetLoadBrdType ();
    static const Expr* GetOperFreq ();
    static const Expr* GetPackage ();
    static const Expr* GetProtectionCode ();
    static const Expr* GetRomCode ();
    static const Expr* GetSupervisor ();
    static const Expr* GetSystemName ();
    static const Expr* GetTargetName ();
    static const Expr* GetTestFacility ();
    static const Expr* GetTestFloor ();
    static const Expr* GetTestMode ();
    static const Expr* GetTestPhase ();
    static const Expr* GetTestSetup ();
    static const Expr* GetTestSpecName ();
    static const Expr* GetTestSpecRev ();
    static const Expr* GetTestTemp ();
    static const Expr* GetTesterSerNum ();
    static const Expr* GetUserText ();
    static const Expr* GetWaferMask ();
    static const Expr* GetWaferUserDesc ();
    static const Expr* GetActiveWaferMapName();
    static const Expr* GetLotBurnInTimeExpr();
    static const Expr* GetTesterTypeExpr();

    // new fields for HBR record
    static const Expr *GetHWBinNameExpr(int bin_index);
  
    static const EVO_TestProgData* GetTestProgData();
    static void ZapTestProgData() { TestProgData = NULL; } //set the global static TestProgData member to be NULL (for evtc each new session)


protected:

private:
    Expr CalMethod;
    // This is a boolean expression that is used define how calibration will be
    // done for this program. It defaults to EVf_STANDARD_CALIBRATION.
    static EVO_TestProgData* TestProgData;

    Expr *AddLotExpression(const char *name);		// will return expression if already defined

    //////////////////////////////////////////////////////////////////////////
    // Changes moved from TestProg.hxx
    //////////////////////////////////////////////////////////////////////////

    Expr FileName;
    Expr PathName;      // Set when File Name set, no separate set function
    Expr ProgFileName;  // Set when File Name set, no separate set function
    Expr ObjName;	// test program's obj name
    Expr Device;	// device name 
    Expr NextDevice;	// next device name 
    Expr FirstSerial;	// initial device serial number
    Expr LotId;
    Expr NextLotId;
    Expr SublotId;
    Expr NextSublotId;
    Expr LotDesc;	// lot description
    Expr LotStatusTest; // Test Status
    Expr LotStatusBurn; // Burn Status
    Expr LotStartTime;  // Time lot was started as human formatted date time str
    Expr ProdId;	// product ID
    Expr NextProdId;	// next Next product ID
    Expr FabId;	// fabrication ID
    Expr NextFabId;	// next fabrication ID
    Expr WaferId;	// wafer ID
    Expr NextWaferId;	// next wafer ID
    Expr PHID;	// prober/handler ID
    Expr NextPHID;	// next prober/handler ID
    Expr User;	// ot invoker's name
    Expr OperatorTm;
    Expr Operator;	// operator's name
    Expr Shift;
    Expr TsName;	// tester supervisor cpu namze
    Expr TcName;	// tester controller cpu name
    Expr TesterType;	// tester type name
    Expr LoadTime;	// time ot is loaded
    Expr ParamCheck;	// 0 - normal,1 - on, 2 - off
    Expr CheckSpecsOnFlownode;
    Expr FaultCheck;    // 0 - clear, 1 - set (Yeah, yeah! I know. 0 - False, 1 - True.  Whatever...)
    Expr FaultStatus;   // keeps the status of when a fault occurs from the TC.
    Expr OptoolMode;    // 1 - Engineering or 0 - Production 

    // Datalog
    Expr DlgHeader;
    Expr DlgComment;
    Expr DlgSamplingSize[10];
    Expr DlgFuncFails;
    Expr DlgScanFails;
    Expr DefaultDlogMode;
    Expr DefaultDlogBefore; 
    Expr ExtendedDlog;
    Expr DlogAllDeviceInfo;
    Expr DlogAllSegmentInfo;
    Expr MulticolumnDlog;
    Expr DlogAllTestDescInfo;
    Expr CollectTestSummaryInfo;
    Expr TestIdFilter[10];
    Expr FileDestination[10];
    Expr DlgFileFreq[10];
    Expr DlogType[10];
    Expr DlogSetupTime;
    Expr UniformDlogUnitsScaling;

    // Summary
    Expr SumHeader;	// summary header information
    Expr SumComment;	// summary comment information

    // ******* Dlog Functional Fail Limits *******
    Expr BeforeFailCount;
    // number of vectors before the fail
    Expr AfterFailCount;	// Number of vectors after the fail

    Expr UpdateFinal;   // update final after output
    Expr ClearPartial;
			// clear partial after output
    Expr ClearFinal;	// clear final after output
    Expr SummaryBySite;

    Expr InitHeader;
    Expr InitComment;

			// *******  Test Prog Output   ************
    Expr TPHeader;
    Expr TPComment;

    Expr LastBin;
    Expr LastHWBin;
    Expr PUTResult;
    Expr TotalPass;	// Total devices passed
    Expr TotalFail;	// Total devices Failed
    Expr TotalPassFinal;	// Total devices passed for Final Summary
    Expr TotalFailFinal;	// Total devices Failed for Final Summary
    Expr TotalPassAllSites;	// Total devices passed for all sites
    Expr TotalFailAllSites;	// Total devices Failed for all sites
    Expr TotalPassFinalAllSites;	// Total devices passed for Final Summary for all sites
    Expr TotalFailFinalAllSites;	// Total devices Failed for Final Summary for all sites

    Expr LoopNum;	// a number for LOOPNUM
    Expr CurSiteSerial; // current site device serial number
    Expr NextSerial;	// next device serial number
    Expr NextSerialZeroSite;	// This is probably place holder. I don't know
				// the implementation. - Ravi
    Expr Head;		// integer so it may support more test heads

    Expr aio_default_file;
			// Ascii io default file name
    Expr aio_default_path;
			// Ascii io default path

			// ******* Metrics variables ******
    Expr evInitTime;	// used to gather execute and load times
			// since load and execute cannot occure at the same
			// time, one timer is enough 

    Expr evEndExecTime; // EndOfTest time.

    Expr evIndexTime;   // Index time (EndOfTest to StartOfTest time)
      
    Expr evFirstExecTime;
			// First Execution time
    Expr evExecTime;	// Nth Execution time

    Expr evMinExecTime;
			// Minimum Nth Execution time
    Expr evTPLoadTime;
			// Time required to load ASCII-IO 
    Expr evPatLoadTime;
			// Time required to load patterns
    Expr evResolveTime;
			// Time required to perform Timing Resolve
    Expr evCalibrationTime;
                       // Time required to perform Focus calibration
    Expr evFastBinning;
 
  // Additional STDF4 variables added as expressions.

  Expr TestMode;		// Test mode code (ie. Prod, Devel, QA)     MIR.MODE_COD  C*1  A,C,D,E,M,P,Q,0..9
  //Expr LotStatusTest;            // Test Status                              MIR_RTST_COD  C+1  
  Expr ProtectionCode;		// Data protection code                     MIR.PROT_COD  C*1  A..Z,0..9
  Expr LotBurnInTime;       // Burn-in time (in minutes)                MIR.BURN_TIM  U*2
  Expr CommandMode;		// Command mode code                        MIR.CMOD_COD  C*1  A..Z,0..9
  //Expr TesterType;		// Tester type                              MIR.TSTR_TYP  C*n
  Expr FileNameRev;		// Test program revision                    MIR.JOB_REV   C*n
  Expr SystemName;		//   OS Name "enVison++"
  Expr TargetName;		//   OS Revision
  Expr TestPhase;		// Test phase or step code                  MIR.TEST_COD  C*n 
  Expr TestTemp;		// Test temperature                         MIR.TST_TEMP  C*n  20C, HOT, COLD, etc.
  Expr UserText;		// Generic user text                        MIR.USER_TXT  C*n
  Expr PartText;                // Part description text                    PRR.PART_TXT  C*n
  Expr AuxDataFile;		// Name of auxiliary data file              MIR.AUX_FILE  C*n
  Expr Package;			// Package type                             MIR.PKG_TYP   C*n 
  Expr DateCode;		// Date code                                MIR.DATE_COD  C*n
  Expr TestFacility;		// Test facility ID                         MIR.FACIL_ID  C*n
  Expr TestFloor;		// Test floor ID                            MIR.FLOOR_ID  C*n
  Expr OperFreq;		// Operation frequency or step              MIR.OPER_FRQ  C*n
  Expr TestSpecName;		// Test specification name                  MIR.SPEC_NAM  C*n
  Expr TestSpecRev;		// Test specification version number        MIR.SPEC_VER  C*n
  Expr ActiveFlowName;		// Test flow ID                             MIR.FLOW_ID   C*n   
  Expr TestSetup;		// Test setup ID                            MIR.SETUP_ID  C*n
  Expr DesignRev;		// Device design revision                   MIR.DSGN_REV  C*n
  Expr EngrLotId;               // Engineering lot ID                       MIR.ENG_ID    C*n
  Expr RomCode;                 // ROM code ID                              MIR.ROM_COD   C*n
  Expr TesterSerNum;            // Tester serial number                     MIR.SERL_NUM  C*n
  Expr Supervisor;              // Supervisor name or ID                    MIR.SUPR_NAM  C*n
  Expr DispCode;                // Lot disposition code                     MRR.DISP_COD  C*1  A..Z,0..9
  Expr ExecDesc;                // Lot description supplied by exec         MRR.EXC_DESC  C*n
  Expr HandlerType;             // Handler or prober type                   SDR.HAND_TYP  C*n
  Expr CardType;                // Probe card type                          SDR.CARD_TYP  C*n
  Expr CardId;                  // Probe card ID                            SDR.CARD_ID   C*n
  Expr LoadBrdType;             // Load board type                          SDR.LOAD_TYP  C*n
  Expr LoadBrdId;               // Load board ID                            SDR.LOAD_ID   C*n
  Expr DIBType;                 // DIB board type                           SDR.DIB_TYP   C*n
  Expr ActiveLoadBrdName;       // 
  Expr IfCableType;             // Interface cable type                     SDR.CABL_TYP  C*n
  Expr IfCableId;               // Interface cable ID                       SDR.CABL_ID   C*n
  Expr ContactorType;           // Handler contactor type                   SDR.CONT_TYP  C*n
  Expr ContactorId;             // Handler contactor ID                     SDR.CONT_ID   C*n
  Expr LaserType;               // Laser type                               SDR.LASR_TYP  C*n
  Expr LaserId;                 // Laser ID                                 SDR.LASR_ID   C*n
  Expr ExtEquipType;            // Extra equipment type field               SDR.EXTR_TYP  C*n
  Expr ExtEquipId;              // Extra equipment ID                       SDR.EXTR_ID   C*n
  Expr FabWaferId;              // Fab wafer ID                             WRR.FABWR_ID  C*n
  Expr FabWaferFrame;           // Wafer frame ID                           WRR.FRAME_ID  C*n
  Expr WaferMask;               // Wafer mask ID                            WRR.MASK_ID   C*n
  Expr WaferUserDesc;           // Wafer desription supplied by user        WRR.USR_DESC  C*n
  Expr ActiveWaferMapName;      //
  Expr ActiveBinMapName;        //
  //Hold wafer x and y coords so Cadence can get them
  Expr XWaferCoords;            // wafer x coordinates
  Expr YWaferCoords;            // wafer y coordinates

  //Hold Tester wide wafer x and y coords
  Expr XOverallWaferCoords;            // wafer x coordinates
  Expr YOverallWaferCoords;            // wafer y coordinates

  //Hold HBR HBIN Name
  Expr HWBinName[EVX_MAX_HWBIN_SIZE];

  // Generic expression available for external use.
  Expr ExternalResponseString;

  // MIMA Expressions
  Expr IMAModule;
  Expr NumIMAModules;

   // Retest Expression
  Expr LotRetest;		// TRUE to cause RDR to be added
  IntArray RetestBinIds;	// List of hardware bins ids for retest    RDR.RTST_BIN   Kxu*2
  Chrptr1dArray RetestBinNames;	// List of hardware bin names for retest   RDR.RTST_BIN   Kxu*2

  Expr SharedMemorySegment; // Tcid

  virtual void SetExprChange__vtl(const EVO_Status &, const Expr *);


    // Don't implement these
    EVO_TestProgData(const EVO_TestProgData&);
    const EVO_TestProgData& operator=(const EVO_TestProgData&);
    //To eliminate warning EVO_TestProgData::DebugDump hides the function BaseStatusObj::DebugDump(FILE*, int) const.
    void DebugDump(FILE * = stderr, int = 0) const { EV_ASSERT0(FALSE, "Method not defined"); }

    // moved this here from TestProgData.cxx for gcc port -Brune 4/2004
    const SharedString* GetSharedString(const char*string);

  
};

// Local Variables:
// mode: c++
// End:
#endif
