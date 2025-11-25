//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_DlogProgInfo.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_DLOGPROGINFO_HXX
#define EV_DLOGPROGINFO_HXX

#include <stdio.h>
#include "Multisite.hxx"
class Expr;


class PgidCxnInfo
// This class encapsulates the cached pgid connection info for each pin
{
 public:
  PgidCxnInfo(int pgid);
  ~PgidCxnInfo();

  int getNumConnections() { return(num_cxns); }
  int getPgid() { return(my_pgid); }

  char* getTCStr(int site, int cxn_num);
  char* getCxnName(int cxn_num);

  void setTCStr(int site, int cxn_num, const char* cxn_tc_str);
  void setCxnName(int cxn_num, const char* cxn_name);

  void dump(FILE* file=stdout);

 private:
  int my_pgid;
  int num_cxns;
  char** cxn_names; // points to array len num_cxns
  char** cxn_tcstrs[MAX_SITES+1]; // each index points to an array, len num_cxns
};

class ProgramControl;
class TestheadConnection;
class EV_DlogPgid;

class EV_DlogProgInfo
// This class is really just a placeholder for all the global information of a
// test program.
{
  public:
    enum
    {
	BUFSIZE = 256   // was 128 - SPR:109369 STDF fields need max string of 255
    };

    //this class has all static member and functions, no object is actually created

    //this function initialize all static members to the default values to be used
    //by the new process model evtc (for each new session)
    static void InitDlogProgInfo();

    static TransCounter64 UpdateProductionString(char* buf, const Expr* ee);
    static TransCounter64 UpdateProductionInt(int& val, const Expr* ee);
    static void UpdateProductionInfo();
    static void UpdateRuntimeInfo();

    static const char* GetTestProgName();
    static const char *GetTestProgFileName();
    static const char *GetDeviceName();
    static const char *GetLotID();
    static const char *GetUserName();
    static const char *GetSubLotID();
    static const char *GetLotStatus(); // returns "NEW TEST","RETEST" or "UNKNOWN"
    static const char *GetLotType();   // returns "PRE BURN","POST BURN" or "UNKNOWN"
    static const char *GetLotDescription();
    static const char *GetProductID();
    static const char *GetFabID();
    static const char *GetWaferID();
	static const char *GetShift();
    static const char *GetOperatorID();
    static const char* GetSummaryHeader();
    static const char *GetActiveFlow();
    static const char *GetActiveLoadBoard();
    static const char *GetProberHandler();
    static int        GetTestHead();
    static int        GetSerialNumber(ev_SiteNumber site = 1) { return SerialNumber[site]; }

    // Additional fields added for STDF MIR records, etc...
    static void OutputSOTHeaderOnFailOnly(FILE *ffp);
    static void Set_Setup_Printed_SOTHeader(boolean value = TRUE);
    static void SetSOTHeaderValid(int value = 1);
    static void FreeCachedPinInfo();
    static int  GetMaxSite() { return(max_site); }

    static const char* GetCachedPinName(int pgid); // Works for pin_groups

    static int  GetNumPins() { return(pinname_array_size); }
    static int  GetNumPinGroups() { return(pingroup_array_size); }    
    static void ReleaseProgInfo();

    friend class EV_DlogPgid;

  private:

    // Several of the fields below are represented by expressions in the
    // TestProgData object. In these cases (and possibly others if I can figure
    // out a way), use the expression transaction count mechanism to only copy
    // things that change between runs of the program.
    static TransCounter64 TransactionCount;

    // EV_CURTP->GetOpTime ();????
    // EV_CURTP->GetTesterType ();
    // EV_CURTP->GetDlgSamplingSize ();
    // EV_CURTP->GetDlgFuncFails ();



    static char TestProgName[BUFSIZE];     // EV_CURTP->GetProgNameExpr();
    static char UserName[BUFSIZE];         // EV_CURTP->GetUserExpr ();
    static char TestProgFileName[BUFSIZE]; // EV_CURTP->GetFileNameExpr();
    static char DeviceName[BUFSIZE];       // EV_CURTP->GetDeviceExpr ();
    static char LotID[BUFSIZE];            // EV_CURTP->GetLotIdExpr ();
    static char LotStartTime[BUFSIZE];     // EV_CURTP->GetLotStartTimeExpr ();
    static char SubLotID[BUFSIZE];         // EV_CURTP->GetSublotIdExpr ();
    static int  LotStatus;                 // EV_CURTP->GetLotStatusTest ();
    static int  LotType;                   // EV_CURTP->GetLotStatusBurn();
    static char LotDescription[BUFSIZE];   // EV_CURTP->GetLotDescExpr ();
    static char ProductID[BUFSIZE];        // EV_CURTP->GetProdIdExpr ();
    static char WaferID[BUFSIZE];          // EV_CURTP->GetWaferIdExpr ();
    static char FabID[BUFSIZE];            // EV_CURTP->GetFabIdExpr ();
    static char PHID[BUFSIZE];             // EV_CURTP->GetPHIdExpr ();
    static char StartTime[BUFSIZE];        // EV_CURTP->GetLoadTimeExpr ();
    static char Shift[BUFSIZE];            // EV_CURTP->GetShiftExpr ();
    static char OperatorID[BUFSIZE];       // EV_CURTP->GetOperatorExpr ();
    static int  TestHead;                  // EV_CURTP->GetHeadExpr();
    static char CustomerHeader[BUFSIZE];   // EV_CURTP->GetDlgHeaderExpr ();???
    static char ActiveFlow[BUFSIZE];       // EV_CURTP->GetActiveFlowNameExpr();
    static char ActiveLoadBoard[BUFSIZE];  // EV_CURTP->GetActiveLoadboardExpr();
    static char ActiveTrigger[BUFSIZE];    // ???
    static char ProberHandler[BUFSIZE];    // EV_CURTP->GetHandlerTypeExpr();
    static char DlgComment[BUFSIZE];       // EV_CURTP->GetDlgCommentExpr ();
    static char SummaryHeader[BUFSIZE];    // EV_CURTP->GetSumHeaderExpr ();
    static char SummaryComment[BUFSIZE];   // EV_CURTP->GetSumCommentExpr ();
    static char TsName[BUFSIZE];           // EV_CURTP->GetTsNameExpr ();
    static char TcName[BUFSIZE];           // EV_CURTP->GetTcNameExpr ();
    static char TesterName[BUFSIZE];
    static int  SerialNumber[ev_MaxSite+1]; // EV_CURTP->GetCurSiteSerial();

    // Additional fields added for STDF MIR records, etc...
    static char ActiveLoadBrdName[BUFSIZE];
    static char AuxDataFile[BUFSIZE];
    static char CardId[BUFSIZE];
    static char CardType[BUFSIZE];
    static char CommandMode[BUFSIZE];
    static char ContactorId[BUFSIZE];
    static char ContactorType[BUFSIZE];
    static char DIBType[BUFSIZE];
    static char DateCode[BUFSIZE];
    static char DesignRev[BUFSIZE];
    static char DispCode[BUFSIZE];
    static char EngrLotId[BUFSIZE];
    static char ExecDesc[BUFSIZE];
    static char ExtEquipId[BUFSIZE];
    static char ExtEquipType[BUFSIZE];
    static char FabWaferFrame[BUFSIZE];
    static char FabWaferId[BUFSIZE];
    static char FileNameRev[BUFSIZE];
    static char HandlerType[BUFSIZE];
    static char IfCableId[BUFSIZE];
    static char IfCableType[BUFSIZE];
    static char LaserId[BUFSIZE];
    static char LaserType[BUFSIZE];
    static char LoadBrdId[BUFSIZE];
    static char LoadBrdType[BUFSIZE];
    static char OperFreq[BUFSIZE];
    static char Package[BUFSIZE];
    static char ProtectionCode[BUFSIZE];
    static char RomCode[BUFSIZE];
    static char Supervisor[BUFSIZE];
    static char SystemName[BUFSIZE];
    static char TargetName[BUFSIZE];
    static char TestFacility[BUFSIZE];
    static char TestFloor[BUFSIZE];
    static char TestMode[BUFSIZE];
    static char TestPhase[BUFSIZE];
    static char TestSetup[BUFSIZE];
    static char TestSpecName[BUFSIZE];
    static char TestSpecRev[BUFSIZE];
    static char TestTemp[BUFSIZE];
    static char TesterSerNum[BUFSIZE];
    static char UserText[BUFSIZE];
    static char WaferMask[BUFSIZE];
    static char WaferUserDesc[BUFSIZE];
    static char ActiveWaferMapName[BUFSIZE];
    static char STDFFileName[BUFSIZE];
    static char TstrTyp[BUFSIZE];  // MIR TSTR_TYP

    static int LotBurnInTime;

    // Additional fields for HBIN_NAME (HW Bin Names)
    static char HWBinName[EVX_MAX_HWBIN_SIZE][BUFSIZE];  // mtplib/evx_typdefs.hxx

    static char** pinname_array;
    static int pinname_array_size;
    static uintptr_t* pingroup_array;
    static int pingroup_array_size;
    static LWORD* pgid_to_group_lookup;
    static int num_group_pgids;
    static int max_site;

    static ProgramControl* EVXDlogProgramControlPtr;
    static TestheadConnection* EVXDlogTestheadConnectionPtr;

    static PgidCxnInfo** pgid_cxn_info_array; // array, num_pins * PgidCxnInfo

    static int   SOTHeaderValid;
    static boolean Setup_Printed_SOTHeader;

    static boolean ExtendedDlog;
    static boolean MulticolumnDlog;
    static boolean UniformDlogUnitsScaling;
    static boolean DlogAllSegmentInfo;
    static int TestEvent;		/* per exec */
    static ev_SiteInfo LoadedSites;
    static ev_SiteInfo SelectedSites;		/* per exec */
    static int RunMode;			/* per exec */
    static boolean UpdateBreakout;		/* per exec */
    static boolean DlogPinsOpVar;		/* per exec */

    static boolean ProductionDoneOnce;

};


class EV_DlogPgid {
    public:
	EV_DlogPgid(int pgid = -1, const char *name = NULL);
	EV_DlogPgid(const EV_DlogPgid &);
	~EV_DlogPgid();

	EV_DlogPgid &operator = (const EV_DlogPgid &);
	void SetPgid(int pgid, const char *name = NULL);

	boolean Valid() const;

	int GetPgid() const;		// Get group pgid number 
	const char *GetName() const;
    private:
	int Pgid;
	char *Name;
	int NPins;
        int *Pins;

	void Zap();
};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

