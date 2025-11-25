/*
  Confidential and Proprietary.  Copyright 2006 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file is the header file for the EVO_PatSetup class
  Created:      10/18/06 Henk Zantman
  Source:       /vobs/src/4gl/class/PatSetup/PatSetup.cxx

*/

//-------------------------------------------------------------------------------------------------------------------
// Note that Clocking.hxx includes TimeSet.hxx which requires this enum
// enum for row cell status               
//-------------------------------------------------------------------------------------------------------------------
#pragma once
#include <EV_DigitalBase.hxx>
#include <PinModes.hxx>
#include <Clocking.hxx>
#include <Pgid.hxx>
#include <WFTid.hxx>
#include <mtplib/ev_ExprDisplayMode.hxx>
#include <TransactionCounter.h>
#include "UnisonGlobals.h"
#include "InstrumentRowData.hxx" // for EV_IR_DataFields
#include <UTL_BurstLoader.h>
#include "TimesetArray.hxx"
#include "PatternExec.hxx" // for EV_VSegData
#include "EVO_SyncReference.hxx" // for EV_SYNCREF_CADENCE_Status
#include "UTLBurstSupport.h"
#include "include/user/UnisonObjects.h"
#include "include/user/UnisonVars.h"
#include "include/dev/PinSupport.h"
#include <string>
#define EVs_TS_PERIOD_DASH "-"

enum EV_PatListFlags {
    EV_PL_Virgin            = 0x00000000,
    EV_PL_ForceReload       = 0x00000004,
    EV_PL_HardwareMultisite = 0x00000008,
    EV_PL_NeedsPatternBind  = 0x00000010,
    EV_PL_Inherited         = 0x00000020,
};

// PAR UDIG - tentative, not in use
enum UTL_PatBurstFlags {
    EV_PB_Virgin            = 0x00000000,
    EV_PB_Inherited         = 0x00000001,
    EV_PB_HasError          = 0x00000002,
    EV_PB_HasPerSite        = 0x00000004,
};

enum UTL_PatBurstRowFlags {
    EV_PBR_Virgin              = 0x00000000,
    EV_PBR_ActionErr           = 0x00000001,
    EV_PBR_ExecuteRowErr       = 0x00000002,
    EV_PBR_StartLabelErr       = 0x00000004,
    EV_PBR_EndLabelErr         = 0x00000008,
    EV_PBR_PatErr              = 0x00000010,
    EV_PBR_ActionReadOnly      = 0x00000020,
    EV_PBR_ExecuteRowReadOnly  = 0x00000040,
    EV_PBR_StartLabelReadOnly  = 0x00000080,
    EV_PBR_EndLabelReadOnly    = 0x00000100,
    EV_PBR_PatReadOnly         = 0x00000200
};

enum EV_PatSetupFlags {
    EV_PS_Virgin            = 0x00000000,
    EV_PS_AliasMapLocked    = 0x00000001,   // if not set object, load can change AliasMap from Default to new
    EV_PS_WFTsOutOfDate     = 0x00000002,   // The TimesetRefs have been updated the pattern
    EV_PS_SegmentOutOfDate  = 0x00000004,   // Segment Context information needs updates
    EV_PS_WFTsHaveErrors    = 0x00000008,   // WFTid has errors, invalid aliases were found.
    EV_PS_PeriodDashUsage   = 0x00000010,   // Indicates use of Period Dash in one or more patterns
    EV_PS_SyncRefsOutOfDate = 0x00000020,   // SyncRef names are out of date, syncref was added or the name changed.
    EV_PS_HardwareMultisite = 0x00000040,   // Indicates use of Hardware Multisite feature by one or more if its patterns
    EV_PS_PatternLoadDirty  = 0x00000080,   // one of the patterns has been marked dirty
    EV_PS_HWMSPinsConflict  = 0x00000100,   // Indicates pins conflict across sites under Hardware Multisite usage
    EV_PS_DSPRefsOutOfDate  = 0x00000200,   // Indicates dsp references need to be re-loaded.
    EV_PS_NeedWFCStage1     = 0x00000400,   // Indicates that WFCompiler needs to execute Stage 1
    EV_PS_NeedWFCStage2     = 0x00000800,   // Indicates that WFCompiler needs to execute Stage 2
    EV_PS_InitializeDirty   = ( EV_PS_SegmentOutOfDate | EV_PS_PatternLoadDirty | EV_PS_DSPRefsOutOfDate | EV_PS_NeedWFCStage1 )
};

enum EV_TS_DisplayFields {   // used to indentify the different display fields of the time set container object
    EV_TS_USER_NAME,
    EV_TS_USER,
    EV_TS_ACTUAL,
    EV_TS_ERROR,
    EV_TS_DISPLAY_LAST_FIELD
};

enum EV_SYNC_TS_DisplayFields {   // used to indentify the different display fields of the time set container object
    EV_SYNC_TS_USER_NAME,
    EV_SYNC_TS_USER_A0,
    EV_SYNC_TS_ACTUAL_A0,
    EV_SYNC_TS_ERROR_A0,
    EV_SYNC_TS_DISPLAY_LAST_FIELD
};

    
//-------------------------------------------------------------------------------------------------------------------
//
// The PatternBurst object provides the user with the ability to specify an ordered execution of multiple 
// Patterns. 
class EV_PatternBurstRow : public BaseSharedObject
{
private:
    EV_PatternBurstRow (const EV_PatternBurst *parent, int row_index);
    EV_PatternBurstRow (const EV_PatternBurst *parent, int row_index, const char *name, const char *action, const BaseSymbol &pattern, const char *start_label, const char *end_label);
    EV_PatternBurstRow (const EV_PatternBurstRow &other, const EV_PatternBurst *parent);
    ~EV_PatternBurstRow ();

public:
    const BaseSymbol *GetPattern() const;  
    const char *GetPatternName() const;  
    void SetPattern (const BaseSymbol &pattern);
    void SetPattern (const char *pattern_name);
    void ClearRow();
    const char *GetStartLabel(ev_ExprDisplayMode mode) const;
    bool SetStartLabel (const char *startLabel);
    const char *GetEndLabel(ev_ExprDisplayMode mode) const;
    bool SetEndLabel (const char *startLabel);
    int GetRowNumber() const;              
    void SetRowNumber(int rowIndex, int executableRowIndex);
    const char *GetName() const;           
    void SetName (const char *rowName);    
    const char *GetAction(ev_ExprDisplayMode mode) const;
    bool SetAction(const char *action);
    void DebugDump(FILE *fout = stderr, int indent=0)	const;
    UTL::BURST_ACTION GetAction() const;
    const char *GetTag() const;
    const char *GetExecutableTag() const;
private:
    
    EV_PatternBurstPtr m_parent; // Parent PatternBurst object
    sm_chrptr m_rowName;         // Optional name of row used to generate the name of the Action field expression.
    int m_rowIndex;              // the row index within the EV_PatternBurst object
    int m_executableRowIndex;    // the index of the executable row withing the EV_PatternBurst, -1 if row is not executable
    BaseSymbolPtr m_pattern;     // Pattern object to execute. This field will be inferred from the optional Start or 
                                 // End labels if they are entered first. The object can be entered independently from 
                                 // the label fields. This field is valid on all actions.
    ExprPtr m_startLabel;        // Start Label: Optional Pattern label to be used as starting condition where applicable. 
                                 // This field is valid only on the Start, Execute, and Bypass actions.
    ExprPtr m_endLabel;          // End Label: Optional Pattern label to be used as ending condition where applicable. 
                                 // This field is valid only on the End, Execute, and Bypass actions.
    ExprPtr m_actionExpr;        // An expression that resolves to an expression enumeration called Burst. This is implemented as an 
                                 // expression in support of test program configuration. These expressions will fault if changed during 
                                 // run-time but can be incrementally edited.
    UTL::BURST_ACTION m_action;  // Resolved action in context of all the rows. This value is stuffed by the EV_PatternBurst as part
                                 // its resolve.
    unsigned int m_statusFlags;  // Flags passed to the run time objects that indicate the usage of this object 
    unsigned int m_toolStatusFlags;// Status flags for tools
    sm_chrptr m_toolStatusMessage; // Status message for display in the GUI
    //
    // These functions are internal only
    void CreateNamedExprs();
    const EV_PatternBurst * GetParent () const; // throws exception if NULL
    const EVO_PatSetup * GetPatSetup () const;  // throws exception if NULL

    void Save (FILE* file, int indent) const; // called by ObjectProcessor
public:
    const Expr *GetActionExpr() const;
    Expr *GetActionExpr();
    const Expr *GetEndLabelExpr() const;
    Expr *GetEndLabelExpr();
    const Expr *GetStartLabelExpr() const;
    Expr *GetStartLabelExpr();
    bool CheckSingleValueAndSet(Expr *ee, const char *value, const char *ee_name);
    unsigned int GetStatusFlags() const;
    unsigned int GetToolStatusFlags() const;            // return flags showing tool status
    const char * GetToolStatusMessage () const;         // return status row message
private:
    friend class EV_PatternBurst;
    friend class EV_PatternBurstRows;
    friend class UTL_PBExec;
    friend class utl_PatBurst;
};

//-------------------------------------------------------------------------------------------------------------------
// EV_PatternBurstRows array class
//-------------------------------------------------------------------------------------------------------------------
class EV_PatternBurstRows : public EV_PatternBurstRowArray
{
public:
    EV_PatternBurstRows (const ev_ShmDebugInfo &debugInfo);
    ~EV_PatternBurstRows();
    void Zap ();

private:
    void Zap (int);
};

class EV_PatternBurst : public BaseSharedObject
{
public:

private:
    EV_PatternBurst (const char *name, EVO_PatSetup *parent);               // Constructor
    EV_PatternBurst (const char *name, EVO_PatSetup *parent, 
                     const char *PatternRow, const char *StopCount, const char *IgnoreCount);
    EV_PatternBurst (const EV_PatternBurst &other, EVO_PatSetup *parent);  // Copy constuctor
    ~EV_PatternBurst ();                                                         // Destructor
public:
    void SetName (const char *name);
    const char *GetName() const;
    bool SetBurst(const char *parent_burst, bool check_dependency = true); // setup burst as an inherited burst
    bool IsInherited() const;
    const char* GetInheritedParent() const;
    const EV_PatternBurst* GetAncestorBurst() const;
    void ConfigureInherited(); // add patterns for inherited burst
    bool GetDependantPatSetups(vector<string>& patSetups); // get list of pattern setups which inherit this burst
    //
    // Row Operations
    bool InsertRow (int row_index); // insert a row at the given index
    bool RemoveRow (int row_index, bool doSqueeze); // remove a row at the given index
    int  GetNumRows() const;        // return the size of m_rows
    int  GetNumExecutableRows() const;
    int  GetNumLoaderRows() const;
    int  GetLoaderRow(int loader_row_idx);
    bool UsesPattern (const BaseSymbol& obj) const; // return true if this burst uses the pattern passed in
    bool UsesPattern(std::string patternName) const;
    void UpdateObject (const BaseSymbol *new_sym); // used when pattern changes
    void ClearRow(const BaseSymbol *new_sym);
    //
    // Wrappers for Row APIs
    const BaseSymbol *GetRowPattern(int row_idx) const;  
    const char *GetRowPatternName(int row_idx) const;  
    void SetRowPattern (int row_idx, const BaseSymbol &pattern);
    void SetRowPattern (int row_idx, const char *pattern_name);
    const char *GetRowStartLabel(int row_idx, ev_ExprDisplayMode mode) const;
    bool SetRowStartLabel (int row_idx, const char *value);
    const char *GetRowEndLabel(int row_idx, ev_ExprDisplayMode mode) const;
    bool SetRowEndLabel (int row_idx, const char *value);
    const char *GetRowName(int row_idx) const;           
    void SetRowName (int row_idx, const char *rowName);    
    const char *GetRowAction(int row_idx, ev_ExprDisplayMode mode) const;
    const Expr* GetRowActionExpr(int row_idx) const;
    bool SetRowAction(int row_idx, const char *value);
    const char *GetRowTag(int row_idx) const;
    const char *GetRowExecutableTag(int row_idx) const;
    //These functions are added for using in Titanium project
    const Expr* GetRowStartLabelExpr(int row_idx) const;
    const Expr* GetRowEndLabelExpr(int row_idx) const;

    UTL::BURST_ACTION GetRowAction(int row_idx) const;	// returns interpretted Action value
    unsigned int GetRowStatusFlags(int row_idx) const;	// return flags showing row usage
    unsigned int GetStatusFlags() const;                // return flags for showing Burst usage
    unsigned int GetRowToolStatusFlags(int row_idx) const; // return status flags for tools
    const char *GetRowToolStatusMessage(int row_index) const; // return status message for display in the tools
    //
    // Burst APIs
    const char *GetNumberOfRows(ev_ExprDisplayMode mode) const;
    const char *GetSingleRowExecution(ev_ExprDisplayMode mode) const;
    void SetSingleRowExecution (const char *);
    const char *GetStopCount(ev_ExprDisplayMode mode) const;
    void SetStopCount (const char *);
    const char *GetIgnoreCount(ev_ExprDisplayMode mode) const;
    void SetIgnoreCount (const char *);
    bool GetHardwareMultisiteFlag () const;
    void EvaluateHardwareMultisiteFlag ();

    void DebugDump(FILE *fout = stderr, int indent=0)	const;
    //
    // This function is called by ObjectProcessor Load
    void SetRow (int index, const char *name, const char *action, const BaseSymbol &pattern, 
                  const char *start_label, const char *end_label);

    const Expr* GetNumberOfRowsExpr() const;       // throws exception if NULL
    Expr* GetNumberOfRowsExpr();                   // throws exception if NULL
    const Expr* GetSingleRowExecutionExpr() const; // throws exception if NULL
    Expr* GetSingleRowExecutionExpr();             // throws exception if NULL
    const Expr *GetStopCountExpr() const;          // throws exception if NULL
    Expr *GetStopCountExpr();                      // throws exception if NULL
    const Expr *GetIgnoreCountExpr() const;        // throws exception if NULL
    Expr *GetIgnoreCountExpr();                    // throws exception if NULL
    void Save (FILE* file, int indent) const;      // Called by ObjectProcessor
    void ClearPatterns();
    void EvaluatePatterns ();
    void AllocatePatterns ();
    void ResolveThreadSyncRefs (const EVO_SyncReference *syncTablePtr);
    unsigned int GetTransactionCount() const; // updates when patterns change
    void IncrementTransactionCount();
    const LTXC::TransactionCounterShm* GetPatternsTC() const { return &m_patternsTC; }
    const LTXC::TransactionCounterShm* GetSyncRefsTC() const { return &m_syncRefsTC; }
private:
    sm_chrptr m_name;             // name of the pattern burst object
    sm_chrptr m_parentPatSetup;   // if inherited, this is the name of the patsetup
public:
    sm_chrptr m_parentBurst;      // if inherited, this is the name of the burst
private:
    EVO_PatSetupPtr m_parent;     // parent PatSetup object
    EV_PatternBurstRows m_rows;   // Ordered array of Pattern execution definitions
    ExprPtr m_numberOfRows;       // Read only number of Rows expression used for external sequencing. 
    ExprPtr m_singleRowExecution; // An expression indicating the row number to execute.
    ExprPtr m_stopCount;	  // Optional stop cycle count. 
    ExprPtr m_ignoreCount;        // Optional ignore fails up to cycle count. 
    unsigned int m_statusFlags;   // Status flags for run time
    int m_transactionCount;       // Tells run_time driver that something has changed
    bool m_isDirty;               // Dirty flag
    bool m_noErrors;              // Good to send to drivers
    int m_ExecID;                 // Allocated UTL_GenBurstExec Identifier (index into PatSetup m_ExecArray)
    IntArray m_executableRowMap;  // map the executable row to the row
    IntArray m_loaderRowMap;  // map the loader row to the row
    LTXC::TransactionCounterShm m_patternsTC; // tracks changes to patterns within the burst
    LTXC::TransactionCounterShm m_syncRefsTC; // tracks changes to syncRef requirements within the burst

    UTL_BurstLoader            *m_ldr;
    bool                        m_loaderDirty;
    UTL_BurstLoader* GetLoader ();
    const UTL_BurstLoader* GetLoader () const;
    UNS_loader_status_t GetLoaderStatus();

    //
    // Internal only function. Do not call from outside of EV_PatternBurst
    const EVO_PatSetup * GetParent () const;                // throws exception if NULL
public:
    const EV_PatternBurstRow *GetRow (int index) const;     // throws exception if NULL
private:
    int GetLoaderRowIndex(int index) const; // get the index for the row with bypass rows ignored
    int GetExecutableRowIndex(int index) const; // get the index for the row with bypass/reference rows ignored
public:
    EV_PatternBurstRow *GetRow (int index, bool create = true); // throws exception if NULL and create is false
private:
    void SetDirty() const;
    bool CheckForErrors() const;                            // checks all the actions and updates the visible display
    void CreateNamedExprs();
    void UpdateNumberOfRows ();
    void UpdateRowStatus (EVO_TIPattern* tipat, bool syncRefs = false);

    friend class EVO_PatSetup;
    friend class EVO_PatternMap;
    friend class EV_PatternBurstRow; // needs to get the Burst name and PatSetup name for its expressions
    friend class UTL_BurstLoader;
    friend class UTL_PBExec;
    friend class utl_PatBurst;
    friend class EV_PatternList;
    friend class TestBurstLoaderTest;
};

//-------------------------------------------------------------------------------------------------------------------
// EV_PatternListRow container class for each row within the PatternList object
//-------------------------------------------------------------------------------------------------------------------
class PatternMapSegment; // forward declaration
class EV_PatternListRow : public BaseSharedObject 
{
private:
    EV_PatternListRow (const EV_PatternList *parent, int row_index);
    EV_PatternListRow (const EV_PatternListRow &other, const EV_PatternList *parent);
    ~EV_PatternListRow ();

    EV_PatternList *            GetParent ();
    const EV_PatternList *      GetParent () const;
    EVO_PatSetup *              GetPatSetup ();
    const EVO_PatSetup *        GetPatSetup () const;
    UTL_BurstLoader*		GetLoader ();
    const UTL_BurstLoader*	GetLoader () const;
    // Used by UTL_BurstLoader
public:
    EVO_TIPattern*              GetTIPat () const;
    const char *                GetObjectName () const;
    bool                        GetHardwareMultisiteFlag () const;

    boolean                     Set (const BaseSymbol &object, boolean add_ancestor, const char *filename, 
                                     const char *srcPath, const char *binaryPath);
    bool                        Set (const char *parent_pattern, bool check_dependancy);
public:
    const BaseSymbol *          Get () const;
    void                        ClearRow();
    bool                        IsInherited() const;
    const char*                 GetInheritedParent() const;
    const EV_PatternListRow*    GetAncestorRow() const;
    bool                        SetSubRow (int sub_row_index, const char *filename, const char *srcPath, const char *binaryPath);
    const char *                GetSubRowFileName(int sub_row_index) const;
    const char *                GetSubRowSourcePath(int sub_row_index) const;
    const char *                GetSubRowBinaryPath(int sub_row_index) const;
    bool                        InsertSubRow (int sub_row_index);
    bool                        DeleteSubRow (int sub_row_index);
    int                         GetNumSubRows () const;
    bool                        HasExpressions() const;
    const char *                GetTag () const;

    boolean                     SetReloadFlag();
    boolean                     ResetReloadFlag();
    boolean                     GetReloadFlag() const;

    void                        SetHardwareMultisiteFlag (bool hwms_flag);

    void                        Zap ();
    void                        DebugDump (FILE* file, int indent) const;

    evLicenseState              ValidateLicense ();
    void                        ClearPatterns ();
    void                        ResyncPatterns ();
    void                        LoadPatterns ();
    boolean                     LoadDspReferences();
    void                        EvaluatePatterns ();
    void                        AllocatePatterns ();
    void                        UpdateRowStatus (EVO_TIPattern* tipat, bool syncRefs = false);
    UNS_loader_status_t         GetLoaderStatus();
    int                         GetPatternMapRow() const;                       //  get the row of the pattern map that corresponds to this row
    const char *                GetPatternFileName(int sub_row_index = -1, ev_ExprDisplayMode mode = ev_ShowValue) const; 
    const Expr *                GetPatternFileNameExpr(const char*& string) const;                 
    void                        SetPatternFileName(int sub_row_index, const char * fileName);
    const char *                GetPatternSourcePath(int sub_row_index = -1, bool substituteDefault = true, ev_ExprDisplayMode mode = ev_ShowValue) const;          
    const Expr *                GetPatternSourcePathExpr(const char*& string) const;
    void                        SetPatternSourcePath(int sub_row_index, const char * sourcePath); 
    const char *                GetPatternBinaryPath(int sub_row_index = -1, bool substituteDefault = true, ev_ExprDisplayMode mode = ev_ShowValue) const;
    const Expr *                GetPatternBinaryPathExpr(const char*& string) const;
    void                        SetPatternBinaryPath(int sub_row_index, const char * binaryPath);
    const LTXC::TransactionCounterShm* GetPatternsTC() const { return &m_patternsTC; }
    const LTXC::TransactionCounterShm* GetSyncRefsTC() const { return &m_syncRefsTC; }

    void                        IncrementTransactionCount();

private:
    EV_PatternListPtr           Parent;
    int                         RowIndex;   // the row index within the EV_PatternList object
    sm_chrptr                   m_parentPatSetup;
public:
    sm_chrptr                   m_parentPattern;
private:
    BaseSymbolPtr               Objects;
    EV_PatListFlags             ObjStatus;
    bool                        m_loaderDirty;
    unsigned int                m_transactionCount; // bump when the loader requires an update
    UTL_BurstLoader             *m_ldr;
    IntArray                    m_ExecIDs;  // Allocated UTL_GenBurstExec Identifier (index into PatSetup m_ExecArray)
    LTXC::TransactionCounterShm m_patternsTC;
    LTXC::TransactionCounterShm m_syncRefsTC;

    EV_PatListFlags             GetStatus () const;
    std::string                 GetStatusMessage () const;
    void                        SetStatus (EV_PatListFlags bits);
    void                        ResetStatus (EV_PatListFlags bits);
    void                        SetRowIndex (int index);
    int                         GetRowIndex () const;
    void                        Remove (boolean doSqueeze);
    EVO_PatternMap *            GetPatternMap();
    const EVO_PatternMap *            GetPatternMap() const;
friend class EVO_PatSetup;
friend class EV_PatternList;
friend class EV_PatternListRows;
friend class EV_TimingResolver;
friend class UTL_BurstLoader;
friend class EV_PatternBurst;
friend class UTL_PRExec;
friend class UTLDigitalSetupSupport;
};

inline EV_PatListFlags  EV_PatternListRow::GetStatus () const                 { return ObjStatus; }
inline void             EV_PatternListRow::SetStatus   (EV_PatListFlags bits) { ObjStatus = (EV_PatListFlags) (ObjStatus | bits); }
inline void             EV_PatternListRow::ResetStatus (EV_PatListFlags bits) { ObjStatus = (EV_PatListFlags) (ObjStatus & ~bits); }
inline void             EV_PatternListRow::SetRowIndex (int num)              { RowIndex = num; }
inline int              EV_PatternListRow::GetRowIndex () const               { return RowIndex; }

//-------------------------------------------------------------------------------------------------------------------
// EV_PatternListRows array class
//-------------------------------------------------------------------------------------------------------------------
class EV_PatternListRows : public EV_PatternListRowArray
{
public:
    EV_PatternListRows (const ev_ShmDebugInfo &debugInfo);
    ~EV_PatternListRows();
    void Zap ();

private:
    void Zap (int);
};


//-------------------------------------------------------------------------------------------------------------------
// EV_PatternList is responsible for handling of pattern objects within a PatternSetup object.
//-------------------------------------------------------------------------------------------------------------------
class EV_PatternList : public BaseSharedObject 
{
public:
    EV_PatternList (const EVO_PatSetup *parent);                                // Constructor
    EV_PatternList (const EV_PatternList &other, const EVO_PatSetup *parent);   // Copy constuctor
    ~EV_PatternList ();                                                         // Destructor

//private:
    const EV_PatternListRow *   GetPatternListRow (int index) const;            // Returns a const array element, returns NULL if the element does not exist
    EV_PatternListRow *         GetPatternListRow (int index, boolean create);  // Returns an array element. Use 'create' to create new elements

    const char *                GetDefaultSourcePath() const;
    void                        SetDefaultSourcePath(const char *defaultSourcePath);
    const char *                GetDefaultBinaryPath() const;
    void                        SetDefaultBinaryPath(const char *defaultBinaryPath);

    int                         GetNumRows () const;
    // GetRowTag returns the row tag as #m_#s for a given row and subrow of 
    // the Pattern List, where #m is the main row number(starting at 0) and 
    // #s is the sub row number(starting at 0)
    const char *                GetRowTag (int main_row, int sub_row = -1) const;
    unsigned int                GetRowStatus (int main_row) const;
    std::string                 GetRowStatusMessage (int main_row) const;
    boolean                     InsertRow (int row_index);
    boolean                     RemoveRow (int row_index);
    boolean                     SetRow (const BaseSymbol &obj, int row_index, boolean add_ancestor = TRUE, 
                                        const char *filename = NULL, const char *srcPath = NULL, const char *binaryPath = NULL);
    bool                        SetRow (int row_index, const char *parent_pattern, bool check_dependency = true);
    bool                        InheritsPattern (const EV_PatternListRow*) const; // true if this patsetup inherits the given row
    void                        RemoveInheritedPattern (const EV_PatternListRow* ancestorRow);
    void                        ConfigureInheritedPatterns(); // add patsetup to the ancestor list of inherited patterns
    const BaseSymbol *          GetRowObject (int row_index) const;
    const char *                GetRowObjectName (int row_index) const;
    int                         FindRowObject (const BaseSymbol *obj) const;
    int                         GetRowIndex (const char* pattern_row_name) const;
    boolean                     SetPatternListRowReloadFlag (int row_index);
    boolean                     ResetPatternListRowReloadFlag (int row_index);
    EVP_OverrideMode            GetPatternListRowReloadFlag (int row_index) const;
    int                         GetRowResolveList (int row_index, VirtVPtrArray& tipats);
    void                        SetHardwareMultisiteFlag (int row_index, bool hwms_flag);
    bool                        GetHardwareMultisiteFlag (int row_index) const;
    int                         GetPatternBurstUsageCount (int row_index) const;

    EVO_PatSetup *              GetParent();
    const EVO_PatSetup *        GetParent() const;
    void                        UpdateObject (const BaseSymbol *new_sym);
    void                        ClearRow(int row_index);
    void                        ClearRow(const BaseSymbol *new_sym);
    bool                        GetDependantPatSetups(int row_index, std::vector<std::string>& patSetups);
    bool                        IsLocallyDefined (const BaseSymbol* target_sym);
    bool                        RemoveRow (const BaseSymbol* target_sym);

    void                        Save (FILE* file, int indent);                  // used by the object processor to save this object to ascii
    void                        DebugDump (FILE* file, int indent) const;

    evLicenseState              ValidateLicense ();
    void                        ClearPatterns ();
    void                        ResyncPatterns ();
    void                        LoadPatterns ();
    boolean                     LoadDspReferences();
    void                        EvaluatePatterns ();
    void                        AllocatePatterns ();
    void                        UpdateRowStatus (EVO_TIPattern* tipat, bool syncRefs = false);

    //-------------------------------------------------------------------------------------------------------------------
    // Returns the combined TrigReferenceSet for all the rows in the pattern list. This is used
    // to get the list of syncref names so the Clocking panel can have a list synced to the patterns.
    //-------------------------------------------------------------------------------------------------------------------
    void                        GetTriggerRefSet(std::vector<int32_t>& combined_trigrefs);

    //-------------------------------------------------------------------------------------------------------------------
    // Resolves the SyncRef requirements for each DmsdThreads in the pattern list.
    //-------------------------------------------------------------------------------------------------------------------
    void                        ResolveThreadSyncRefs (const EVO_SyncReference *syncTablePtr);
    //-------------------------------------------------------------------------------------------------------------------
    boolean                     CheckObjectDuplication (const char *new_name, int row_index = -1) const;   // TRUE if duplicated
    boolean                     ValidateObject (const BaseSymbol *new_sym, int row_index = -1) const;   // TRUE if good
    boolean                     ValidateObjectType (const BaseSymbol *sym_obj) const;   // TRUE if good
private:
    EVO_PatSetupPtr             Parent;
    EV_PatternListRows          Rows;              // array of PatternListRows
    ShmptrNamePool              RowNames;
    IntArray                    RowNamesIndex;
    sm_chrptr                   m_defaultSourcePath; // default source path for pattern files
    sm_chrptr                   m_defaultBinaryPath; // default binary path for pattern files

friend class EVO_PatSetup;
friend class EV_PatternListRow;
friend class UTLDigitalSetupSupport;
};

// ---------------------------------------------------------------------------

class UTLPatternUsageCache {
public:
    static UTLPatternUsageCache &instance();

    void Clear();
    bool CreateSliceDisplayLookup(int cpgid);

    void AddPatternInfo(const UTLBurstLoaderSupport::UTLPatternInfoStruct&);
    void AddSerdesBurstInfo(const UTLBurstLoaderSupport::UTLSerdesBurstStruct&);
    void AddSerdesBurstSummary(const UTLBurstLoaderSupport::UTLSerdesBurstStruct&);
    void AddPatternTypeSummary(const UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct&);
    void AddPatternResourceSummary(const UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct&);
    void AddPatternBurstTypeSummary(const UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct&);
    void AddPatternBurstResourceSummary(const UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct&);
    void AddPatternFreeInfo(const UTLBurstLoaderSupport::UTLPatternFreeInfoStruct&);

    void PrintPatternInfoHeader(const std::string &patSetupName);
    void PrintPatternInfo(unsigned int loaderId);
    void PrintPatternTypeSummary();
    void PrintPatternResourceSummary();

    void PrintPatternBurstTypeSummaryHeader(const std::string &burstName);
    void PrintPatternBurstPatternInfo(unsigned int loaderId);
    void PrintPatternBurstTypeSummary();
    void PrintPatternBurstResourceSummary();

    void PrintSerdesBurstHeader(const std::string &burstName);
    void PrintSerdesBurstInfo(unsigned int loaderId);
    void PrintSerdesBurstSummary(unsigned int loaderId);


    void PrintPatternFreeInfoHeader(const std::string &patSetupName);
    void PrintPatternFreeInfo();

private:
    UTLPatternUsageCache() {};
    ~UTLPatternUsageCache() {};

    UTLPatternUsageCache(const UTLPatternUsageCache &);
    UTLPatternUsageCache &operator=(const UTLPatternUsageCache &);
};

//-------------------------------------------------------------------------------------------------------------------
// EVO_PatSetup class 
//-------------------------------------------------------------------------------------------------------------------
// PAR UDIG - TBD Merge this class with EV_DigitalBase, PSeq is going away (phase 2)
// 
class UTL_TimingResolver; // forward decl
class EVO_PatSetup : public EV_DigitalBase
{
public:
    enum PinDirection {
        Drive,
        Compare,
        BiDirect
    };
    enum PWTTask {
	InvalidTask,
	DumpPatternAllocator
    };

    // BuildProgress sends msg3=current, msg4=total
    // e.g. for progress of (2 out of 10) : msg3=2, msg4=10
    enum UIEvent { BuildProgress = 1000 };

    EVO_PatSetup ();                               // Default Constructor
    EVO_PatSetup (const char *name, const char *namespace_arg = NULL);      // Constructor to create a named PatSetup object
    EVO_PatSetup (const EVO_PatSetup & patsetup);  // Copy Constructor

    // Access to internal objects, internal use onlyEV_PatternList  
    EV_PatternList *       GetPatternList();       // returns a pointer to the pattern list container object     
    const EV_PatternList * GetPatternList() const; // returns a const pointer to the pattern list container object
    EVO_PatternMap *GetPatternMap();
    const EVO_PatternMap *GetPatternMap() const;

public:
    bool  DestroyPatSetup(); // Check to see whether the patterns are used elsewhere and query the user if so
    // these are currently public, but ultimately should be private. Do not use for new code. There should be wrappers that do the same thing
    EVM_PinModes *       GetPinModesControl (); // returns a pointer to the PinModes container object.
    const EVM_PinModes * GetPinModesControl () const; // returns a pointer to the PinModes container object.
    EV_Clocking *        GetClockingControl (); // returns a pointer to the Clocking container object.
    const EV_Clocking *  GetClockingControl () const; // returns a pointer to the Clocking container object.
    UTL_TimingResolver * GetTimingResolver (); // returns a pointer to the TimingResolver container object.
    const UTL_TimingResolver *GetTimingResolver () const; // returns a pointer to the TimingResolver container object.
    LTXC::TransactionTracker *GetPWTResolverTransactionTracker();
    bool TimingResolverHasErrors(); // returns true if the timing resolver had errors.
    void InitializePWTResolve();    // entry point for the start of PWTResolve

public:
    //-------------------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------------------
    // GUI APIs - APIs for PatternSetupTool
    //-------------------------------------------------------------------------------------------------------------------
    // convert an absolute path to relative using the location of the una/uno containing this patsetup as root.
    std::string ConvertAbsolutePathToRelativePath(std::string absolutePath) const;

    //-------------------------------------------------------------------------------------------------------------------
    // PinMode Workspace
    int GetNumPinModesRows () const; // returns the number of rows in the PinModes object
    int GetNumPinModesSubRows (int row_index) const; // returns the number of sub-rows in the PinModeRow object identified by 'row_index'.
    bool FindPinModesRow (int pgid, int &row_index) const; // find row containing at least one pin of Pgid passed in. Start search from row_index and update row_index with results. Returns true if found.
    bool FindPinModesRow (int pgid, int& row_index, int& sub_row_index) const; // similare to FindPinModesSubRow, but returns the parent row if the sub row contains no local values
    bool FindPinModesSubRow (int pgid, int &row_index, int &sub_row_index, boolean SearchForward) const; // find row containing at least one pin of Pgid passed in. Start search from row_index, sub_row_index and update row_index, sub_row_index with results. Returns true if found.
    void InsertPinModesRow (int row_index); // insert a row in the PinModes object at 'row_index'.
    void AppendPinModesRow (int row_index); // append a row in the PinModes object after 'row_index'.
    void DeletePinModesRow (int row_index); // delete a row from the PinModes object at 'row_index'.
    boolean PinModesContainsPinGroup (int row_index) const; // returns TRUE incase the addressed row contains a pin group
    boolean SetPinModesRowCell (int row_index, int sub_row_index, evPM_pin_modes_col column, const char *user_string); // set the various attribute of PinModesRow identified by 'row_index' and 'sub_row_index'.
    const char *GetPinModesRowCell (int row_index, int sub_row_index, evPM_pin_modes_col column, ev_ExprDisplayMode mode) const; // returns the const Expr     
    const char *GetPinModesRowCellChar (int row_index, int sub_row_index, evPM_pin_modes_col column, evPS_CellStatus *statusPtr = NULL) const;  // returns the various attribute of PinModesRow identified by 'row_index' and 'sub_row_index' 
    const char *GetPinModesRowCellCharWithoutPrefix (int row_index, int sub_row_index, evPM_pin_modes_col column, evPS_CellStatus *statusPtr = NULL) const; // returns the various attribute (without prefix) of PinModesRow identified by 'row_index' and 'sub_row_index'.
    
    //// InstrumentMode diaglog box support

    // return <instrument>:<field>:<value> list for the mode selection
    bool GetPinModesInstrModes(int rowIdx, int subrowIdx, PMStrArray &modes) const;

    // return field tooltips of each mode
    bool GetPinModesInstrModeFieldTooltips(PMStrArray &tooltips) const;

    // return value options and tooltips of a mode
    bool GetPinModesInstrModeValOptions(int modeIdx, PMStrArray &options) const;
    bool GetPinModesInstrModeValTooltips(int modeIdx, PMStrArray &tooltips) const;

    //-------------------------------------------------------------------------------------------------------------------
    // Patterns Workspace
    const char * GetDefaultSourcePath() const;
    void         SetDefaultSourcePath(const char *defaultSourcePath);
    const char * GetDefaultBinaryPath() const;
    void         SetDefaultBinaryPath(const char *defaultBinaryPath);
    const char * GetNamespace() const;
    void         SetNamespace(const char * namespace_arg);
    bool         IsNamespaceEditable() const;
    // row operations
    int  GetNumPatternListRows () const; // returns the number of rows in the PatternList object
    boolean InsertPatternListRow (int row_index); // insert a row in the PatternList object at 'row_index'.
    boolean DeletePatternListRow (int row_index); // delete a row in the PatternList object at 'row_index'.
                                                  // To clear the data use the Set methods with an empty string.
    const char *GetPatternListRowTag (int main_row) const; //returns the row tag as #m for a given row
    unsigned int GetPatternListRowStatus (int main_row) const;
    std::string GetPatternListRowStatusMessage (int main_row) const;
    // row fields
    // add/change a TIPattern in the PatternList. The 'row_index' dictates which row of the PatternList is being addressed.    
    bool SetPatternListRow (int row_index, const char *parent_pattern, bool check_depedency = true); // setup the row as inherited
    bool PatternListRowIsInherited(int row_index) const; // true if the row is inherited
    const char *PatternListRowGetInheritedParent(int row_index) const; // get the parent patsetup for the inherited row
    void RemoveInheritedPattern (const EV_PatternListRow* ancestorRow);
    bool SetPatternListSubRow (int row_index, int sub_row_index, const char *filename = NULL, 
				  const char *srcPath = NULL, const char *binaryPath = NULL);
    bool InsertPatternListSubRow (int row_index, int sub_row_index); 
    bool DeletePatternListSubRow (int row_index, int sub_row_index); 
    int  GetNumPatternListSubRows(int row_index) const;
    bool PatternListRowHasExpressions(int row_index) const; // true if the pattern name or file paths contain expressions
    const char *GetPatternListRowObjectName (int row_index) const; // returns the name of the BaseSymbol from the PatternList at the provided 'row_index'
    bool SetPatternListRowSourceFile(int row_index, int sub_row_index, const char *filename);
    const char *GetPatternListRowSourceFile(int row_index, int sub_row_index = -1, ev_ExprDisplayMode mode = ev_ShowValue) const;
    bool SetPatternListRowSourcePath(int row_index, int sub_row_index, const char *srcPath);
    const char *GetPatternListRowSourcePath(int row_index, int sub_row_index = -1, bool substituteDefault = true, ev_ExprDisplayMode mode = ev_ShowValue) const;
    bool SetPatternListRowBinaryPath(int row_index, int sub_row_index, const char *binaryPath);
    const char *GetPatternListRowBinaryPath(int row_index, int sub_row_index = -1, bool substituteDefault = true, ev_ExprDisplayMode mode = ev_ShowValue) const;
    bool GetHardwareMultisiteFlag (int row_index) const;
    void SetHardwareMultisiteFlag (int row_index, bool hwms_flag);
    int GetPatternListRowBurstUsage (int row_index); // Get the number of bursts using this pattern
    EVP_OverrideMode GetPatternListRowReloadFlag (int row_index = -1) const; // gets the enum EVP_OverrideMode of a PatternListRow
    boolean SetPatternListRowReloadFlag (int row_index = -1); // sets the flag bit EV_PL_ForceReload of a PatternListRow container.
    boolean ResetPatternListRowReloadFlag (int row_index = -1); // resets the flag bit EV_PL_ForceReload of a PatternListRow container.

    bool InheritsPattern (const EV_PatternListRow*) const; // true if this patsetup inherits the given row

    bool        ResyncAllPatterns(bool force, std::string &msg);
    bool        ResyncPattern(int rowIndex, std::string &msg);
    bool        ResyncPattern(int rowIndex);
    bool        AddPattern(int rowIndex, const char *path, const char *srcfile);
    std::string GetPatBuilder(bool force);
    void        NotifyBuildProgress(int cur, int total)
                    { Notify(EV_INTERTOOL, BuildProgress, cur, total); }

    bool        CreatePattern(int rowIndex, const char *name, const char *patType,
                              const char *pins, const char *aliasMap,
                              const char *digitalType);
    bool        CreatePattern(int rowIndex, const char *name, const char *patType,
                              const char *templatePat);
    bool        GetNewPatternDefaults(std::string &patType, std::string &pins,
                                      std::string &aliasMap, std::string &digitalType) const;

    static const char *GetFirstAliasMap();

    //-------------------------------------------------------------------------------------------------------------------
    // PatternBurst Workspace
    int GetNumPatternBursts () const; // returns the number of pattern burst rows in this object
    bool InsertPatternBurst (int burst_idx); // inserts a placeholder object at burst_idx
    bool RemovePatternBurst (int burst_idx, bool doSqueeze = true); // removes the object at burst_idx, compresses remaining rows if doSqueeze
    // burst fields
    bool SetPatternBurstName (int burst_idx, const char *burst_name); // set the name field of the pattern burst row
    bool SetPatternBurst (int burst_idx, const char *parent_burst, bool check_dependency = true); // setup the burst as inherited
    bool PatternBurstIsInherited(int row_index) const; // true if the row is inherited
    const char *PatternBurstGetInheritedParent(int row_index) const; // get parent patsetup for the inherited burst
    const char *GetPatternBurstName(int burst_idx) const;
    bool GetPatternBurstHardwareMultisiteFlag (int burst_idx) const;
    bool GetPatternBurstReloadFlag(int burst_idx) const; // true if the burst is dirty
    const char *GetPatternBurstStopCount(int burst_idx, ev_ExprDisplayMode mode) const;
    void SetPatternBurstStopCount (int burst_idx, const char *value);
    const char *GetPatternBurstIgnoreCount(int burst_idx, ev_ExprDisplayMode mode) const;
    void SetPatternBurstIgnoreCount (int burst_idx, const char *value);
    bool InheritsBurst (std::string burst_name) const; // true if this patsetup inherits the given row
    void RemoveInheritedBurst (std::string burst_name);
    // row operations
    int GetPatternBurstNumRows(int burst_idx) const; // Get the number of rows in the pattern burst
    int GetPatternBurstNumExecutableRows(int burst_idx) const; // Get the number of executable rows in the pattern burst
    bool InsertPatternBurstRow (int burst_idx, int burst_row_idx); // insert a placeholder object at burst_row_idx
    bool RemovePatternBurstRow (int burst_idx, int burst_row_idx, bool doSqueeze = true); // removes the object at burst_row_idx, compresses remaining rows if doSqueeze
    int GetBurstIdxByName(std::string burstName) const;
    // row fields
    const char *GetPatternBurstRowName(int burst_idx, int burst_row_idx) const;
    void SetPatternBurstRowName (int burst_idx, int burst_row_idx, const char *row_name);
    const char *GetPatternBurstRowPatternName(int burst_idx, int burst_row_idx) const;
    void SetPatternBurstRowPatternName(int burst_idx, int burst_row_idx, const char *pattern_name);
    const char *GetPatternBurstRowStartLabel(int burst_idx, int row_idx, ev_ExprDisplayMode mode) const;
    void SetPatternBurstRowStartLabel (int burst_idx, int row_idx, const char *value);
    const char *GetPatternBurstRowEndLabel(int burst_idx, int row_idx, ev_ExprDisplayMode mode) const;
    void SetPatternBurstRowEndLabel (int burst_idx, int row_idx, const char *value);
    const char *GetPatternBurstRowAction(int burst_idx, int row_idx, ev_ExprDisplayMode mode) const;
    //
    void SetPatternBurstRowAction(int burst_idx, int row_idx, const char *value);
    UTL::BURST_ACTION GetPatternBurstRowAction(int burst_idx, int row_idx) const;
    const char *GetPatternBurstRowTag(int burst_idx, int row_idx) const;
    const char *GetPatternBurstRowExecutableTag(int burst_idx, int row_idx) const;
    const char *GetPatternBurstSingleRowExecution(int burst_idx, ev_ExprDisplayMode mode) const;
    void SetPatternBurstSingleRowExecution (int burst_idx, const char *value);
    // row status
    unsigned int GetPatternBurstRowStatusFlags(int burst_idx, int burst_row_idx) const;    // return flags showing tool status
    const char * GetPatternBurstRowStatusMessage (int burst_idx, int burst_row_idx) const; // return status row message

    //-------------------------------------------------------------------------------------------------------------------
    // Clocking Workspace
    bool HasAnyPrimaryPeriodDefined() const;
    void SetAutoComputeBasePeriod (bool val); // set/reset the BasePeriod computation to auto-compute.
    bool GetAutoComputeBasePeriod () const; // returns the current setting of AutoComputeBasePeriod.
    void SetClockingDisplayMode (bool val); // et/reset the Period/Freqeuncy display selection (Frequency = false, Period = true)
    bool GetClockingDisplayMode () const; // returns the current display setting of Frequency (false) or Period (true).
    // Timesets
    int GetNumWaveformRefs () const; // returns the number of WaveformRefs in the Clocking object
    void SetWaveformRef (int wf_index, const char *wf_name); // set WaveformRef object with name 'wf_name' at 'wf_index' location.
    const char *GetWaveformRef (int wf_index); // get WaveformRef name 'wf_index' location.
    bool InsertWaveformRef (int wf_index); // insert a place holder for adding WaveformRef object at 'wf_index'.
    bool RemoveWaveformRef (int wf_index, bool doSqueeze = TRUE); // delete the WaveformRef row at the 'wf_index'.
    bool SetDisableCompression (int wf_index, bool mode);
    bool GetDisableCompression (int wf_index) const;
    const char *GetWaveformRefCellString (int wf_index, Clocking::Clock clock, EV_TS_DisplayFields field, ev_ExprDisplayMode mode) const; // return the period expr
    bool SetWaveformRefClockUserString (int wf_index, Clocking::Clock clock, const char *user_value); // set the User Value with 'user_value' for WaveformRef object at 'wf_index'.
    void SetClockPrimaryPeriod (Clocking::Clock clock, int wf_index, bool PP); // Methods to Set/Get the T0 PrimaryPeriod selection for given TimeSet object
    bool GetClockPrimaryPeriod (Clocking::Clock clock, int wf_index) const;    //   Note: When any PrimaryPeriod is set, it resets the AutoBasePeriod selection.
    int GetNumWaveformTables (int wf_index) const; // return the number of waveform tables on row wf_index
    bool SetWaveformTable (int wf_index, int table_index, const char *wf_table_name); // set the waveform table at index table_index, on row wf_index
    void InsertWaveformTable (int wf_index, int table_index); // insert a place holder for a waveform table at table_index on row wf_index
    bool RemoveWaveformTable (int wf_index, int table_index, bool doSqueeze = TRUE); // remove the waveform table at table_index on row wf_index
    const char *GetWaveformTable (int wf_index, int table_index) const;
    const char *GetWaveformTableByPin (int wf_index, EV_Pgid pin) const;
    const char *GetWaveformTableByClock (int wf_index, Clocking::Clock clock) const;
    std::vector<std::string> GetUniqueWaveformTables(); // get all unique waveform table names (in alphabetical order)
    std::vector<Clocking::Clock> GetWaveformRefClocks(int wf_index) const;
    // Sync Timesets
    int GetNumSyncTimeSets () const; // returns the number of SyncTimeSets
    bool SetSyncTimeSet (int sync_ts_index, const char *sync_ts_name); // set SyncTimeSet object with name 'sync_ts_name'
    const char *GetSyncTimeSetName(int sync_ts_index) const;
    bool InsertSyncTimeSet (int sync_ts_index); // insert a place holder for adding SyncTimeSet object
    bool RemoveSyncTimeSet (int sync_ts_index, bool doSqueeze = TRUE); // delete the SyncTimeSet row
    const char *GetSyncTimeSetCellString (int sync_ts_index, EV_TS_DisplayFields field, ev_ExprDisplayMode mode) const; 
    bool SetSyncTimeSetA0UserString (int sync_ts_index, const char *user_value); // set the A0 User Value
    void SetA0PrimaryPeriod (int sync_ts_index, bool PP); // Set/Get the A0 PrimaryPeriod selection
    bool GetA0PrimaryPeriod (int sync_ts_index) const;
    // Instrument Rows
    int GetNumInstrumentRows () const; // returns the number of Instrument Rows
    bool InsertInstrumentRow (int row_index); // inserts a new row
    bool RemoveInstrumentRow (int row_index, bool doSqueeze = TRUE); // emoves an Instrument row from the container object
    bool SetInstrumentRowCell (int row_index, EV_IR_DataFields cell, const char *string); // set the various fields using a string interface
    bool SetInstrumentRowCell (int row_index, EV_IR_DataFields cell, bool value); // set field which support a boolean interface
    const char *GetInstrumentRowCell (int row_index, EV_IR_DataFields cell) const; // obtain the cell value using s string interface.
    bool GetInstrumentRowCellBool (int row_index, EV_IR_DataFields cell) const; // obtain the cell value which support a boolean interface
    const char *GetInstrumentRowCellString(int row_index, EV_IR_DataFields cell, ev_ExprDisplayMode mode) const;

    //-------------------------------------------------------------------------------------------------------------------
    // Namespace APIs
    std::vector<std::string> GetNamespacePatternList(bool exclude_local = false) const;
    std::vector<std::string> GetNamespacePatternBursts(bool exclude_local = false) const;
    std::vector<const EVO_PatSetup*> GetNamespacePatSetups (bool exclude_local = false) const;
    std::vector<const EV_PatternBurst*> GetNamespacePatternBurstPtrs(bool exclude_local = false) const;

    static std::vector<std::string> GetNamespaceList();
    static std::vector<std::string> GetNamespacePatternList(const std::string &namespaceName);
    static std::vector<std::string> GetNamespacePatternBursts(const std::string &namespaceName);
    static std::string              GetActiveBurstNamespace();
    static std::vector<std::string> GetActiveBurstPatternList();

    // inherit pattern list & pattern bursts and copy others
    EVO_PatSetup *ClonePatSetup(const char *name) const;

    //-------------------------------------------------------------------------------------------------------------------
    // End of GUI APIs - APIs for PatternSetupTool
    //-------------------------------------------------------------------------------------------------------------------

    // Timing Exceptions API
    //
    // Modify the value of a WaveformSet period
    void AdjustPeriod (const UTL::StringS &periodExprName, const UTL::FloatM &value); 
    void AdjustFrequency (const UTL::StringS &periodExprName, const UTL::FloatM &value); 
    //
    // Get the value of a WaveformSet period. If the value has
    // been modified, it will return the modified value, otherwise
    // it will return the original programmed value.
    UTL::FloatM GetPeriod (const UTL::StringS &periodExprName) const;
    UTL::FloatM GetFrequency (const UTL::StringS &periodExprName) const;
    //
    // Modify the timing value of an edge within a WaveformSet
    void AdjustTiming (const UTL::PinML &pins, const UTL::StringS &markerExprName, const UTL::FloatM &value);
    void AdjustTiming (const UTL::PinML &pins, const UTL::StringS &markerExprName, const UTL::FloatM1D &value);
    //
    // Get the timing value of an edge within a WaveformSet
    UTL::FloatM1D GetTiming (const UTL::PinML &pins, const UTL::StringS &markerExprName) const;


    // APIs for CTest
    //  displayFreq: true = frequency, false = period
    const Expr *GetWaveformRefExpr(int wfIndex, Clocking::Clock clock,
                                   EV_TS_DisplayFields field, bool displayFreq = false) const;
    const Expr *GetInstrumentRowExpr(int rowIndex, EV_IR_DataFields field,
                                   bool displayFreq = false) const;
    const Expr *GetSyncTimeSetExpr(int syncIndex, EV_TS_DisplayFields field, 
                                   bool displayFreq = false) const;
    const Expr *GetA0PeriodExpr(int syncIndex) const;
    bool  HasWaveformRefData(int wfIndex) const;
    bool  HasInstrumentRowData(int rowIndex) const;
    bool  HasSyncTimeSetData(int syncIndex) const;
    int   GetBasePeriodParamIndex() const;

    /////////////////////////////////////////////////////////////////
    // DEPRECATED API - Do not use
    int GetNumTimeSets () const; // returns the number of TimeSets in the Clocking object
    const Expr *GetInstrumentRowCellExpr (int row_index, EV_IR_DataFields cell) const;  // obtain the expression pointer of one of the cells
    void GetSyncTimeSetUserExpr (int sync_ts_index, const Expr *&UserA0Expr) const; // returns the UserA0Expr.
    // END OF DEPRECATED APIs
    /////////////////////////////////////////////////////////////////

    //-------------------------------------------------------------------------------------------------------------------
    // ASCII I/O APIs - used by ObjectProcessor
    bool                        SetPatternListRow (const BaseSymbol &obj, int row_index, const char *filename = NULL, 
                                                   const char *srcPath = NULL, const char *binaryPath = NULL);
    void                        AddPatternBurst (const char *burst_name,      // This API is used by ObjectProcessor
                                                 const char *PatternRow, 
                                                 const char * StopCount, 
                                                 const char *IgnoreCount);
    void                        AddPatternBurst (const char *burst_name);  // This API is used by ObjectProcessor
    void                        SetPatternBurstRow (const char *burst_name,   // This API is used by ObjectProcessor
                                                    int row_idx,
                                                    const char *row_name,
                                                    const BaseSymbol &pattern,
                                                    const char *action,
                                                    const char *start_label,
                                                    const char *end_label);


    // Timing Resolver APIs.
    bool MaskUntestedPins (int32 pins_under_test);

    //-------------------------------------------------------------------------------------------------------------------
    // GetPatternListRowObject returns a BaseSymbol pointer from the PatternList at the provided 'row_index'. The 
    // 'composite_row_index' should only be used for Composite rows. This method will return NULL incase invalid 
    // arguments were supplied or incorrect usage of 'composite_row_index' (such as using 'composite_row_index' on a 
    // non-composite row and vice versa).
    //-------------------------------------------------------------------------------------------------------------------
    const BaseSymbol *          GetPatternListRowObject (int row_index) const;
    int                         FindPatternListRowObject (const BaseSymbol*) const;

    //-------------------------------------------------------------------------------------------------------------------
    // GetPatternListRowIndex returns the row index of the pattern list row with the name passed in the argument.
    // This method will return -1 if the pattern list row name is not found.  include_sub_row also checks subrow in
    // finding the pattern row name.
    //-------------------------------------------------------------------------------------------------------------------
    int                         GetPatternListRowIndex (const char* pattern_row_name) const;

    //-------------------------------------------------------------------------------------------------------------------
    // GetPatternListRowReqs generates a list of patterns used by the pattern list row. The method returns 0 if successful
    // and non zero if a fail condition existed. It returns the list of pattern names in the argument list.
    //-------------------------------------------------------------------------------------------------------------------
    int                         GetPatternListRowReqs (int row_index, ConstCharPtrArray &tipat_names);

    //-------------------------------------------------------------------------------------------------------------------
    // Removes the PatternList row which contains the specified pattern object or a NullSymbol
    // with the same object name. This is used when the Pattern object has a different AliasMap 
    // than the PatSetup object. Return true if the pattern was removed.
    //-------------------------------------------------------------------------------------------------------------------
    bool                        RemovePatternRow(BaseSymbol* targetobj);


    //-------------------------------------------------------------------------------------------------------------------
    // return true if the targetObj is used in this PatSetup object and is locally defined in this PatSetup.
    //-------------------------------------------------------------------------------------------------------------------
    bool                        IsLocallyDefined(BaseSymbol* targetobj);

    //-------------------------------------------------------------------------------------------------------------------
    // GetSyncRefTriggerNames gets all Sync reference trigger names of the current test program.
    //-------------------------------------------------------------------------------------------------------------------
    void                        GetSyncRefTriggerNames(ConstCharPtrArray& syncRefTriggerNames) const;

    //-------------------------------------------------------------------------------------------------------------------
    //                             End of Pattern List Container Methods
    //-------------------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------------------
    //                             Begin of PinModes related Methods
    //-------------------------------------------------------------------------------------------------------------------

    //-------------------------------------------------------------------------------------------------------------------
    // GetPinModesRow returns a const PinModesRow object at 'sub_row_index' of the 'row_index'.
    // Note: Use 'sub_row_index' to get PinModesRow of individual pins for rows created with PinGroup pins.
    //       Passing sub_row_index == -1 (default parameter) would return the PinModesRow at 'row_index'.
    // This method returns pointer to the PinModesRow object for a successfull operation, otherwise NULL.
    //-------------------------------------------------------------------------------------------------------------------
    const EVM_PinModesRow *     GetPinModesRow (int row_index, int sub_row_index = -1) const;

    //-------------------------------------------------------------------------------------------------------------------
    // GetPinModesRow returns a non-const PinModesRow object at 'sub_row_index' of the 'row_index'.
    // Note: Use 'sub_row_index' to get PinModesRow of individual pins for rows created with PinGroup pins.
    //       Passing sub_row_index == -1 (default parameter) would return the PinModesRow at 'row_index'.
    // This method returns pointer to the PinModesRow object for a successfull operation, otherwise NULL.
    //-------------------------------------------------------------------------------------------------------------------
    EVM_PinModesRow *           GetPinModesRow (int row_index, int sub_row_index = -1);

    //-------------------------------------------------------------------------------------------------------------------
    // ObtainPinModesRow returns a non-const PinModesRow object at 'sub_row_index' of the 'row_index'.
    // Note: Use 'sub_row_index' to get PinModesRow of individual pins for rows created with PinGroup pins.
    //       Passing sub_row_index == -1 (default parameter) would return the PinModesRow at 'row_index'.
    //       If PinModesRow is not available at 'row_index', new one is created.
    //       But if PinModesRow is not avaialble at 'sub_row_index', it would return NULL.
    // This method returns pointer to the PinModesRow object for a successfull operation, otherwise NULL.
    //-------------------------------------------------------------------------------------------------------------------
    EVM_PinModesRow *           ObtainPinModesRow (int row_index, int sub_row_index = -1);

    //-------------------------------------------------------------------------------------------------------------------
    //                             End of PinModes related Methods
    //-------------------------------------------------------------------------------------------------------------------
    //                             Begin of Clocking Panel Container Methods for TimeSetsRows
    //-------------------------------------------------------------------------------------------------------------------

    int                         GetSyncTimeSetIndex (const char *syncName) const;

    //-------------------------------------------------------------------------------------------------------------------
    //                             End of Clocking Panel Container Methods for SyncRef Rows
    //-------------------------------------------------------------------------------------------------------------------
    //                             Begin of General Purpose PatSetup Container Methods
    //-------------------------------------------------------------------------------------------------------------------

    //-------------------------------------------------------------------------------------------------------------------
    // FillBaseSymbols will fill SymbolArray with EV_BaseSymbol of Pattern List and TimeSet 
    //-------------------------------------------------------------------------------------------------------------------
    int                         FillBaseSymbols (EV_BaseSymbolList &SymbolArray, boolean pattern_only= FALSE);
    void                        Test();
    virtual void                DebugDump__vtl (FILE* fout = stderr, unsigned int indent = 0, const char * = NULL ) const;

    //-------------------------------------------------------------------------------------------------------------------
    // Returns Cpgid of the PatternGroup that is associated with this PatSetup object.
    // PAR UDIG - Before this belonged to the PatSetup object, now it belongs to the namespace
    //-------------------------------------------------------------------------------------------------------------------
    EV_Cpgid GetCpgid () const { return Cpgid; }


    //-------------------------------------------------------------------------------------------------------------------
    // Iterate over Pattern Setup objects and configure the inherited pattern links between them. This has to happen
    // before CheckAndBindPatterns so that when the patterns are bound, the object dependencies are already in place
    // and the inherited pattern objects are properly updated.
    //-------------------------------------------------------------------------------------------------------------------
    static void PatSetupPostLoadConfigureInherited();
    //-------------------------------------------------------------------------------------------------------------------
    // Check the all PatternSetup objects to see if any patterns are dirty and need to be rebound. If dirty calls 
    // BindPatterns to bind all the dirty pattern rows. The final_bind parameter will set a flag that causes error 
    // conditions to be rechecked the next execution of BindPatterns. Returns the number of patterns that had errors.
    //-------------------------------------------------------------------------------------------------------------------
    static int CheckAndBindPatterns(int final_bind);

    // This hook is to handle cleanup that could not be completed during object load due to ordering dependencies.
    // Currently it is used to hook up inherited patterns and bursts.
    //-------------------------------------------------------------------------------------------------------------------
    static int PostLoadConfiguration(); // This static version loops over all PatSetups and calls PostLoadPatSetupConfig on each
    void PostLoadConfigureInherited();
    int PostLoadPatSetupConfig();       // this is the per-patSetup object function

    void SetDefaultAliasMap (UNO_AliasMap* newAliasMap); // set the default alias map for the namespace
    const UNO_AliasMap *GetAliasMap (EV_Pgid pin) const; // get the alias map for the given pin
    const UNO_AliasMap *GetDefaultAliasMap() const; // get the default from the first pattern

    //-------------------------------------------------------------------------------------------------------------------
    // Returns the contents of the ObjStatus flags
    //-------------------------------------------------------------------------------------------------------------------
    EV_PatSetupFlags GetStatus () const;

    //-------------------------------------------------------------------------------------------------------------------
    // Returns true, if any of the specified bits is set in the ObjStatus flags
    //-------------------------------------------------------------------------------------------------------------------
    bool HasStatus (EV_PatSetupFlags bits) const;

    //-------------------------------------------------------------------------------------------------------------------
    // Modify the contents of the ObjStatus flags,  ORs the bits into the ObjStatus data member.
    //-------------------------------------------------------------------------------------------------------------------
    void SetStatus (EV_PatSetupFlags bits);

    //-------------------------------------------------------------------------------------------------------------------
    // Reset the contents of the ObjStatus flags,  removess the bits into the ObjStatus data member.
    //-------------------------------------------------------------------------------------------------------------------
    void ResetStatus (EV_PatSetupFlags bits);

    //-------------------------------------------------------------------------------------------------------------------
    // Returns Pgid of the PatSetup object.
    // It includes all the pins used by PatSetup object : High Speed (from EV_PatternList) + LowSpeed (from EVM_PinModes)
    //-------------------------------------------------------------------------------------------------------------------
    EV_Pgid GetPatSetupPgid () const;

    //-------------------------------------------------------------------------------------------------------------------
    // Returns Pgid of the PatSetup object.
    // It includes only the pins used by PatSetup patterns, not static pins from the PinMode panel
    //-------------------------------------------------------------------------------------------------------------------
    EV_Pgid GetPatSetupPatternPgid () const;

    //-------------------------------------------------------------------------------------------------------------------
    // Update the Wftids data member with the requirements for all the patterns in this
    // PatSetup object.
    //-------------------------------------------------------------------------------------------------------------------
    void UpdateWFTids ();


    //-------------------------------------------------------------------------------------------------------------------
    // Update the Timing panel with the syncref requirements from the patterns
    // in this PatSetup object.
    //-------------------------------------------------------------------------------------------------------------------
    void UpdateSyncrefs ();

    //-------------------------------------------------------------------------------------------------------------------
    // Resolve the SyncRef requirements for its Threads (pattern list)
    //-------------------------------------------------------------------------------------------------------------------
    void ResolveThreadSyncRefs ();

    //-------------------------------------------------------------------------------------------------------------------
    // Returns the default alias for the specified pin. 
    //-------------------------------------------------------------------------------------------------------------------

    // Begin of Timing Resolver related Methods

    //-------------------------------------------------------------------------------------------------------------------
    // Return the MasterCellList (MCL) for the Pattern Setup object
    //-------------------------------------------------------------------------------------------------------------------
    EV_Mcl &GetMcl () const;

    //-------------------------------------------------------------------------------------------------------------------
    // Return the MultiSite MasterCellList (MCL) for the Pattern Setup object
    //-------------------------------------------------------------------------------------------------------------------
    EV_MultiSSMcl &GetSSMcl () const;


    //-------------------------------------------------------------------------------------------------------------------
    // Get a pin filter from the pins argument. Also remembers and caches the expressions
    //-------------------------------------------------------------------------------------------------------------------
    EVO_PinGroupExpr *GetPinFilterExpr (UTL::PinML pins);

    //-------------------------------------------------------------------------------------------------------------------
    // This function gets the SSMcl and reduces it to cells affected by the given expression. It also remembers
    // and caches the reduced MCLs for performance.
    //-------------------------------------------------------------------------------------------------------------------
    EV_Mcl &GetReducedMcl (Expr* ee, UTL::PinML pins);

    //-------------------------------------------------------------------------------------------------------------------
    // API to mark the timing stored state dirty (called upon active Mask change)
    //-------------------------------------------------------------------------------------------------------------------
    void MarkStoredStateDirty ();

    //-------------------------------------------------------------------------------------------------------------------
    // Service to load the Timing MasterCellList (MCL) for the given context.
    //-------------------------------------------------------------------------------------------------------------------
    void LoadTiming ();

    //-------------------------------------------------------------------------------------------------------------------
    // Service to check if timing needs to be loaded from the Timing MasterCellList (MCL).
    //-------------------------------------------------------------------------------------------------------------------
    boolean NeedLoadTiming ();

    //-------------------------------------------------------------------------------------------------------------------
    // Service to check if Timing MasterCellList (MCL) is dirty
    //-------------------------------------------------------------------------------------------------------------------
    boolean IsTimingSetupDirty ();

    //-------------------------------------------------------------------------------------------------------------------
    // Update the hardware multisite flag
    //-------------------------------------------------------------------------------------------------------------------
    void SetHWMSFlag ();

    //-------------------------------------------------------------------------------------------------------------------
    // configs the board and vsegids, and conveys it to the TPA
    //-------------------------------------------------------------------------------------------------------------------
    void SetupSegmentConfig ();

    //-------------------------------------------------------------------------------------------------------------------
    // Check to see whether the waveform compile is valid and up to date
    //-------------------------------------------------------------------------------------------------------------------
    bool ValidWaveformCompile() const;

    //-------------------------------------------------------------------------------------------------------------------
    // Returns the boards usage for the given site (= 1 to ev_MaxSite)
    // If site == 0 or ev_AllSites, it would return the boards usage across all loaded sites.
    //-------------------------------------------------------------------------------------------------------------------
    const ev_SegmentConfig &GetSegmentConfig (ev_SiteNumber site) const;

    //-------------------------------------------------------------------------------------------------------------------
    // configs the board per site, and conveys it to the TPA
    //-------------------------------------------------------------------------------------------------------------------
    void SetupPatSetupBoardConfig ();

    void SetActiveBurstExec (const char *exec_str);
    const char *GetActiveBurstExec () const;
    int GetActivePatRow ();
    int GetPatSetupId () const;
    void SetForcePatternReload (boolean flag);
    EVP_OverrideMode GetForcePatternReload ();
    void ForceReload (bool force_timing_resolve = false);	/* causes all patterns referenced to be reloaded */
    void ForcePatternReload(); // Force MSDI pattern reload
    void ResolveWFTiming_Stage1 ();
    void ResolveWFTiming_Stage1b ();
    void ResolveWFTiming_Stage2 ();
    boolean LoadDspReferences();

#if defined(PHASE_EXEC_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS)
    //To Remove warning EVO_PatSetup::Execute hides the function BaseStatusObj::Execute().
    void Execute () { EV_ASSERT0(FALSE ,"Method not defined"); }
#endif
    void RegisterPatSetup ();
    void EnableSegmentConfig ();
    //
    // Entry point into timing validate / tester resource report
    boolean TimingValidate (EVW_TValOutputMode mode = EVW_TValToAsciiFile, EVC_HeaderType header_type = EVC_HEADER_ON, unsigned int indent = 0);
    boolean GetCompileInfo (const EV_Pgid &pgid);
    boolean GetPatternCompileInfo();

    //
    // Timing Resolver APIs
    void       GetPeriodsForWFTNameIds (int vseg_id, VIntArray &WFTNameIds, VDoubleArray &WFTNameIdPeriods);
    bool       GetPeriodsForWFTNameId (int vseg_id, const EV_WFTNameId &WFTNameId, VDoubleArray &WFTNameIdPeriods);
    bool       GetTimingInfoPerGCell (EV_Pgid pin, const VIntArray &pin_gcells, EVw_TimesetArray &pin_timesets);
    //
    // PatternList APIs
    virtual evLicenseState ValidateLicense__vtl ();
    void ResyncPatterns ();
    boolean    GetSegmentInfo (const UTLDigitalSlice &digSlice, double RefTimeOffset, EV_VSegData &VSegData) const;
    boolean    GetSegmentInfo (const UTLDigitalSlice &digSlice, int64 RefTimeOffset, EV_VSegData &VSegData) const;
    boolean    GetSegmentInfo (const UTLDigitalSlice &digSlice, int CycleOffset, EV_VSegData &VSegData) const;
    boolean    GetSegmentInfo (const UTLDigitalSlice &digSlice, EV_Plid plid, EV_VSegData &VSegData) const;
    boolean    GetLastCycleInfo (const UTLDigitalSlice &digSlice, EV_VSegData &VSegData) const;
    double     FindStringInField(int domainId, const char* search_string, ev_FindInField field, double RefTimeOffset, int search_forward, int case_sensitive) const;
    int64      FindStringInField(int domainId, const char* search_string, ev_FindInField field, int64 RefTimeOffset, int search_forward, int case_sensitive) const;
    boolean    GetSegmentVectorMap (const UTLDigitalSlice &digSlice, int64 start_tic, int64 end_tic, EV_VSegVectorMap &VectorMap) const;
    boolean    GetSegmentErrorData (const UTLDigitalSlice &digSlice, EV_SegErrorData &ErrData) const;
    int        GetSegmentPeriodInfo (const UTLDigitalSlice &digSlice, int64 &MinPer, int64 &MaxPer) const;
    //
    // API for Multi-Time Domain
    int GetNumDigitalSlices() const;
    int GetNumDomains() const;
    int GetDomainId(int domain_index) const;
    const char* GetDomainName(int domain_index) const;
    const char* GetDomainGroupName(int domain_index) const;
    int GetPeriodRatio(int domain_index) const;
    int GetDomainRatio(int domain_index) const;
    int GetNumDataRatio(int domain_index) const;
    int GetDataRatio(int domain_index, int domain_data_ratio_index) const;
    int GetPinDataRatio (int pgid);
    int GetSliceIndex(int domain_id, int data_ratio) const;
    const vector<UTLDigitalSlice>& GetDigitalSliceArray() const;
    EV_Pgid GetPinsForSlice (const UTLDigitalSlice &slice, EV_Pgid pgid = EV_Pgid::NIL) const;

    //---------------------------------------------------------------------------------------------------
    // API for SyncRef support
    //---------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------------------
    // The following API's are used to restore the PatSetup pin mode and timing section
    // for cadence "reset digital pin modes and timing" statements
    //-------------------------------------------------------------------------------------------------------------------
    bool Restore ();                 // restore pin modes and timing
    bool RestorePatSetupPinMode ();
    bool ExecutePatSetupMCL (bool restore_exceptions, bool exec_ss, int contextId = -1);

    //-------------------------------------------------------------------------------------------------------------------
    // Returns TRUE is this object is being used in an ART program This will disable some checks for
    // art programs because the sub objects are not complete objects (TIPattern) in the ART program.
    //-------------------------------------------------------------------------------------------------------------------
    boolean IsArtProgram() const { return ArtProgram; }

    //-------------------------------------------------------------------------------------------------------------------
    // Called by the ART program to disable some error checks in the object.
    //-------------------------------------------------------------------------------------------------------------------
    void SetArtFlag() { ArtProgram = TRUE; }

    //-------------------------------------------------------------------------------------------------------------------
    // Returns the WFTid for the specified WFTNameID. Note for MSDI pattern there 
    // can only be one wftid per wftnameid.
    //-------------------------------------------------------------------------------------------------------------------
    EV_WFTid GetWFTid(EV_WFTNameId nameid, int domain_id = 0, int data_ratio = 1) const;
    std::vector<EV_WFTid> GetWFTIds(int domain_id = 0, int data_ratio = 1) const; // get the full list of wftids from the patsetup object

    //-------------------------------------------------------------------------------------------------------------------
    // Helper function to notify registered tools that something has changed.
    //-------------------------------------------------------------------------------------------------------------------
    void    DoNotify (EVP_PatSetupEvent field, EVP_PatSetupEvent subfield = EVP_PSSynced);

    //-------------------------------------------------------------------------------------------------------------------
    // Use for notifying various PWT tasks. Calls physical driver to perform specific task (e.g., DebugDump on global PWT objects).
    //-------------------------------------------------------------------------------------------------------------------
    void NotifyPWTTask(int task) const;

    //-------------------------------------------------------------------------------------------------------------------
    static void InitializeEnums();

    bool InsertNewPattern(int rowIndex, const char *name, bool useDefault);

    static EVO_PatternMap *FindPatternMap(const std::string &namespaceName);

    //-------------------------------------------------------------------------------------------------------------------
    // DEPRECATED APIs - do not use
    //-------------------------------------------------------------------------------------------------------------------

    const LTXC::TransactionCounterShm*         GetAliasMapTC() const { return (&m_AliasMapTC); }
    const LTXC::TransactionCounterShm*         GetClockingTC() const { return (&m_ClockingTC); }
    const LTXC::TransactionCounterShm*         GetPinModesTC() const { return (&m_PinModesTC); }
    const LTXC::TransactionCounterShm*         GetPatternListTC() const { return (&m_PatternListTC); }
    const LTXC::TransactionCounterShm*         GetWFTRefsTC() const { return (&m_WFTRefsTC); }
    const LTXC::TransactionCounterShm*         GetPinListTC() const { return (&m_PinListTC); }
    const LTXC::TransactionCounterShm*         GetExecPrep_Stage1TC() const { return (&m_ExecPrep_Stage1TC); }
    const LTXC::TransactionCounterShm*         GetExecPrep_Stage1bTC() const { return (&m_ExecPrep_Stage1bTC); }    
    const LTXC::TransactionCounterShm*         GetExecPrep_Stage2TC() const { return (&m_ExecPrep_Stage2TC); }
    const LTXC::TransactionCounterShm*         GetPatternLoadTC() const { return (&m_PatternLoadTC); }


    //-------------------------------------------------------------------------------------------------------------------
    // Returns true if PatSetup is used for Serdes
    //-------------------------------------------------------------------------------------------------------------------
    bool isSerdesPatSetup();

    //-------------------------------------------------------------------------------------------------------------------
    // Adda Serdes Seqeuence name, this is used for Tester Resource Reports on Serdes PatSetup objects.
    //-------------------------------------------------------------------------------------------------------------------
    void SubmitSerdesSequence(UTL::StringS sequenceName);

protected:
    ~EVO_PatSetup ();                              // Destructor

    virtual void                NoFunction ();            // So EV_DigitalBase remains abstract
    virtual boolean             ParseAndLoad__vtl ();
    virtual void                SetAncChange__vtl (BaseStatusObj* descendent, const EVO_Status& des_status, EVO_StatusData* des_data);
    virtual void                CustomAction__vtl(ev_ObjectDataTransport &obdt);
    virtual EVO_PatSetup       *GetPatSetup__vtl ();	// returns this, if a PatSetup object.
    virtual void                ClearPatterns__vtl ();
    virtual void                EvaluatePatterns__vtl ();
    virtual void                AllocatePatterns__vtl ();
    virtual void                EvaluatePatternExecs__vtl ();
    virtual void                LoadPatterns__vtl ();
    virtual boolean             SetDigitalContext__vtl ();
    virtual void                CheckAndLoadPatterns__vtl (int label_plid);
    virtual void                GetMuxPins__vtl(const EV_Pgid& ref_pins, UTL_MuxModeType& mux_mode, EV_Pgid& userFlatPgid);
    //-------------------------------------------------------------------------------------------------------------------
    // Call back from the expression when it changes. Used to update
    // the PinModes Pins pins if a expression change occurs in
    // the PinGroups used in the PinModes's Pins expression.
    //-------------------------------------------------------------------------------------------------------------------
    virtual void		SetExprChange__vtl(const EVO_Status &status, const Expr *expr=NULL);

private:
    EV_Mcl                      ExceptionMcl;        // This MCL is used when executing timing exceptionsx
    EV_PatSetupFlags            ObjStatus;
    EV_PatternList              PatternList;         // container for the user's PatternList
public:
    EV_PatternBurstArray        PatternBursts;       // Array of pattern bursts
private:
    EVO_PatternMapPtr           PatternMap;          // pattern map for this pattern setup's namespace
    EVM_PinModes                PinModes;            // container object for the PinModes controls
    EV_Clocking                 Clocking;            // container object for the Clocking controls
private:
    EV_Cpgid                    Cpgid;               // id of the PatternGroup object used for this PatSetup
    EV_Pgid                     PatSetupPgid;        // pins used by the PatSetup object : High Speed (from EV_PatternList) + LowSpeed (from EVM_PinModes)
    EV_WFTidReqArray            Wftids;              // pattern requirements for wftref/alias
    EV_WFTid2dArray             SliceWftids;         // sorted by digital slice
    UTL_TimingResolver*         TimingResolver;      // Timing resolver for the PatSetup object
    EV_Mcl                      MasterCellList;      // MCL to manage stored state
    EV_MultiSSMcl               SSMcl;               // Mcl to use for SS resolve and execution
    static std::map<int,EVO_PinGroupExpr*> *pinFilterMap;   // Map of pgid->pin filter pointers created to jam into MCLs
    std::map<pair<Expr*, int>, EV_Mcl*> *reducedMclMap; // Map of (expr*,pgid)->SSMcl instances reduced to include only the expression
    sm_chrptr                   ActiveBurstExec;
    boolean                     ArtProgram;          // TRUE if this object is being used in an art program
    FlatArray                   ConfigArray;         // array of ev_SegmentConfig indexed by site number, index 0 is for all loaded sitesa
public:
    sm_chrptr                   m_namespace;         // PAR UDIG - namespace to which this pattern setup belongs. If NULL
private:
                                                     // default to the pattern setup name
    BaseSymbolShmP<UNO_FormatSet> m_DefaultFormatSet;						     
    BaseSharedObjectArray       m_ExecArray;         // Array of pointers to Bursts and Patterns that have associated UTL_GenBurstExec instances
    
    void SetupDependencies();
    //
    // Transaction counters are bumped when the related data changes
    LTXC::TransactionCounterShm          m_AliasMapTC;       // changes to the alias map
    LTXC::TransactionCounterShm          m_ClockingTC;       // changes to the clocking panel or to references waveform sets
    LTXC::TransactionCounterShm          m_PinModesTC;       // changes to the pin modes panel
    LTXC::TransactionCounterShm          m_PatternListTC;    // changes to contents of the pattern list
    LTXC::TransactionCounterShm          m_WFTRefsTC;        // changes to wftref list or to default aliases from pin modes
    LTXC::TransactionCounterShm          m_PinListTC;        // changes to pat setup pin list
    LTXC::TransactionCounterShm          m_SyncRefsTC;       // changes to syncrefs in the patterns, or changes to hwms flag
    LTXC::TransactionCounterShm          m_ExecPrep_Stage1TC;// non-specific change that forces execution of execprep stage 1
    LTXC::TransactionCounterShm          m_ExecPrep_Stage1bTC;// non-specific change that forces execution of execprep stage 1b    
    LTXC::TransactionCounterShm          m_ExecPrep_Stage2TC;// non-specific change that forces execution of execprep stage 2
    LTXC::TransactionCounterShm          m_PatternLoadTC;    // patterns need reloading
    LTXC::TransactionCounterShm          m_HWMSFlagTC;       // HWMS flag needs to be calculated

    //
    // Transaction trackers gate execution of specific funtions based on the state of their corresponding counters.
    LTXC::TransactionTrackerShm          m_ExecPrep_Stage1TT;
    LTXC::TransactionTrackerShm          m_ExecPrep_Stage1bTT;    
    LTXC::TransactionTrackerShm          m_ExecPrep_Stage2TT;
    LTXC::TransactionTrackerShm          m_UpdateSyncrefsTT;
    LTXC::TransactionTrackerShm          m_UpdateWFTIDsTT;
    LTXC::TransactionTrackerShm          m_SyncPinModePinsTT;
    LTXC::TransactionTrackerShm          m_LoadPatternsTT;
    LTXC::TransactionTrackerShm          m_HWMSFlagTT;

    LTXC::TransactionTracker             *m_pwtResolverTT;  // tracker for the PWTResolver transaction count
    static bool m_inPatternClearFlag;  // flag indicating that we are in the PatternClear stage of resolve

    std::vector<UTL::StringS> serdesSequenceNames;

private:

    //To remove warning EVO_Thread::SetStatus hides the 
    //function BaseSymbol::SetStatus(const EVO_SymStatus&)
    void SetStatus(const EVO_SymStatus &) { EV_ASSERT0(FALSE ,"Method not defined"); }

    void ResetStatus(const EVO_SymStatus &) { EV_ASSERT0(FALSE ,"Method not defined"); }

    //------------------------------------------------------------------------------------------------------------------
    // Virtual method for doing execution/setup of PatSetup object.
    //------------------------------------------------------------------------------------------------------------------
    virtual boolean ExecPrep__vtl ();
    virtual boolean Execute__vtl ();



    //------------------------------------------------------------------------------------------------------------------
    // BEGIN INTERNAL ONLY METHODS
    //------------------------------------------------------------------------------------------------------------------

    bool CheckNameExclusivity (const char *name, std::string funcName, std::string &errMsg);

    int GetPatternBurstIdx (const char *pattern_burst_name) const;
    int GetPatternBurstIdx (const EV_PatternBurst *burst) const;
    const EV_PatternBurst *GetPatternBurst (int idx) const;
    EV_PatternBurst *GetPatternBurst (int idx);
    //------------------------------------------------------------------------------------------------------------------
    // This method syncs the PinModes pin list to that of the Pins the are used in
    // the Patterns contained in the PinList of this object.  If pins exist in the 
    // patterns that are not in the PinMode list, they will be added to the PinModes
    // list.
    //------------------------------------------------------------------------------------------------------------------
    void SyncPinModePins();

    // This method creates internal expressions for the PatSetup object
    // this is called from TimingResolver, make this public until I figure it out
    void CreateLocalExprs ();

    //-------------------------------------------------------------------------------------------------------------------
    // ObtainInstrumentRowCellExpr is a generic method for obtaining the expression pointer of one of the cells within
    // the instrument clocking panel. This method will generate the expression if the expression does not already exist.
    // This was a private member, but was changed for ObjectProcessor program load.
    //-------------------------------------------------------------------------------------------------------------------
    public:
    Expr *ObtainInstrumentRowCellExpr (int row_index, EV_IR_DataFields cell);
    private:

    // ---------------------------------------------------------------------------
    // Notification from the Clocking object for change in InstrumentRow which
    // requires the TimingResolver to mark dirty for regeneration of its Period MCLs.
    // ---------------------------------------------------------------------------
    void NotifyInstrumentRowChange(int row, int type);

    // to notify ctest
    void NotifyTestOfChange(PSetupWhatChanged change, int row = -1, int type = -1) const;

    //------------------------------------------------------------------------------------------------------------------
    // This method updated the PatSetup TimeSet reference with that of WFTids.
    // It would add new TimeSet reference (if needed), as well as remove the TimeSet reference (if not needed any more)
    //-------------------------------------------------------------------------------------------------------------------
    void SyncPatSetupTimesets ();

    //------------------------------------------------------------------------------------------------------------------
    // This method performs various syncs, mostly related to automatically
    // filling in pattern setup fields with info from the patterns, pin modes
    // etc.
    //------------------------------------------------------------------------------------------------------------------
    void SyncPatSetup ();

    // This method will report an allocated ID representing the UTL_GenBurstExec objects so it can check
    // if the shared memory class got deleted out from under it.
    bool ReportExecID(int &id, const char *name, bool &is_burst);

    // This method will clear the back pointer to the specified ExecID which is done by the destructor of
    // PatternListRow or PatternBurst.
    void ClearExecID(int id) const;

    // This method will return false if the entry into m_ExecArray is NULL indicating that the Pattern or PatternBurst
    // is no longer valid.
    bool ExecIDValid(int id) const;

    // Thsi method will return the Exec object (EV_PatternBurst or EV_PatternListRow object) based on the ExecID.
    const BaseSharedObject *GetExecObject(int id) const;


    bool ValidPatternName(const char *name, const char *func);
    const EVO_TIPattern *FindFirstPattern(bool searchNamespace = true) const;

    void RemoveFromDependents();

    // for CTest
    void NotifyWaveformTableClockChange(EVP_TimeSetEvent event, const BaseSymbol *waveformTbl);


    //------------------------------------------------------------------------------------------------------------------
    // END INTERNAL ONLY METHODS
    //------------------------------------------------------------------------------------------------------------------

    // ---------------------------------------------------------------------------
    // Friend class declaration
    // ---------------------------------------------------------------------------
    friend class UTL_TimingResolver;
    friend class UTL_TRGroup;
    friend class EVA_PatSetup;
    friend class EV_Clocking;
    friend class EV_PatternList;
    friend class EV_PatternListRow;
    friend class EV_PatternBurst;
    friend class EV_PatternBurstRow;
    friend class UTL_PSBurstManager;
    friend class UTL_PatternBurstExec;
    friend class UTL_PRExec;
    friend class UTL_PBExec;
    friend class utl_PatBurst;
    friend class UTLDigitalSetupSupport;
    friend class TestBurstLoaderTest;
};

inline EV_PatternList *        EVO_PatSetup::GetPatternList ()              { return (&PatternList); }
inline const EV_PatternList *  EVO_PatSetup::GetPatternList () const        { return (&PatternList); }
inline EV_PatSetupFlags        EVO_PatSetup::GetStatus () const                { return ObjStatus; }
inline void                    EVO_PatSetup::SetStatus (EV_PatSetupFlags bits) { ObjStatus = (EV_PatSetupFlags) (ObjStatus | bits); }
inline void                    EVO_PatSetup::ResetStatus (EV_PatSetupFlags bits) { ObjStatus = (EV_PatSetupFlags) (ObjStatus & ~bits); }
inline void                    EVO_PatSetup::MarkStoredStateDirty () { MasterCellList.SetNeedsEval (); }

//
// This class tracks exceptions currently in effect
class TimingExceptionsTable
{
private:
    map<Expr*, UTL::FloatS> periodExceptionsTable;
    map<Expr*, vector<pair<UTL::PinML, UTL::FloatM> > > markerExceptionsTable;
    static TimingExceptionsTable* instance;
    TimingExceptionsTable() : m_patSetup(NULL) {}; // private constructor
    EVO_PatSetup *m_patSetup;
public:
    static TimingExceptionsTable* Instance();
    void SetPeriodException (EVO_PatSetup* setup, Expr* ee, const UTL::FloatM &value);
    void JamPeriodExceptions();
    void UnJamPeriodExceptions();
    void SetMarkerException (EVO_PatSetup* setup, Expr* ee, const UTL::PinML &pins, const UTL::FloatM &value);
    void JamMarkerExceptions(UTL::PinM pin);
    void UnJamMarkerExceptions(UTL::PinM pin);
    void ReplayExceptions();
    void ExecuteException (Expr* ee, UTL::FloatM value, UTL::PinML pins = UTL::UTL_VOID);
    void ResetExceptions();
};


