////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/waveform_table/UNO_WaveformTable.cpp
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <utility>
#include <vector>
#include <set>
#include <string>
#include "symtab.hxx"
#include "EV_DigitalBase.hxx"
#include "StatusData.hxx"
#include "UNO_FormatSet.h"
#include "UTL_InheritanceMgr.h"
#include "Clocking.hxx" // for enum Clock

const int WF_MAX_EDGE_LIMIT = 16; // Arbitrary edge limit for simple usage checking.

////////////////////////////////////////////////////////////////////////////////
class WaveformData
{
 public:
    WaveformData();
    ~WaveformData();

    WaveformData(const WaveformData &) = delete;
    WaveformData &operator=(const WaveformData &) = delete;

    int GetNumDrive() const   { return _numDrv; }
    int GetNumCompare() const { return _numCmp; }

    UTL_StateType GetDriveEvent(int index) const;
    UTL_StateType GetCompareEvent(int index) const;
    const char   *GetDriveTiming(int index, ev_ExprDisplayMode mode = ev_ShowValue) const;
    const char   *GetCompareTiming(int index, ev_ExprDisplayMode mode = ev_ShowValue) const;
    const char   *GetT0(ev_ExprDisplayMode mode = ev_ShowValue) const;
    const char   *GetCn(ev_ExprDisplayMode mode = ev_ShowValue) const;

    // return TR_NO_FLOAT if no expr is defined
    double        GetDriveValue(int index, ev_SiteNumber sn = 1) const;
    double        GetCompareValue(int index, ev_SiteNumber sn = 1) const;
    double        GetT0Value(ev_SiteNumber sn = 1) const;
    double        GetCnValue(ev_SiteNumber sn = 1) const;

    void SetDrive(int index, UTL_StateType state, const Expr *ee);
    void SetCompare(int index, UTL_StateType state, const Expr *ee);
    void SetT0(const Expr *expr);
    void SetCn(const Expr *expr);
    void Zap();
    void DebugDump(FILE *file) const;
   
 private: 
    ExprShallowArray _drvExpr;
    ExprShallowArray _cmpExpr;
    UTL_StateType    _drvEvent[WF_MAX_EDGE_LIMIT];
    UTL_StateType    _cmpEvent[WF_MAX_EDGE_LIMIT];
    int              _numDrv;
    int              _numCmp;
    const Expr      *_T0;
    const Expr      *_Cn; // C0 or C1 or ... from PatSetup
};

class WaveformPinSettings;

////////////////////////////////////////////////////////////////////////////////
class UNO_WaveformRow : public BaseSharedObject 
{
 public:
    //***********************************************************************************
    //  All objects are sub-elements to maintain a clean environment without using namespace.
    enum { 
        WS_RESERVED_INDEX = 0,
        INVALID_WSRID = -1
    };

    enum WS_Component {    // used to identify the section type of the WaveformRow container object
        WSC_FIRST_FMT,
        WSC_DRV = WSC_FIRST_FMT,
        WSC_CMP,
        WSC_LAST_FMT
    };

    // Note: WS_TIMING_NAME/WS_TIMING_EVENT are added to replace WS_TIMING_LABEL but
    // the tool change has been postponed. Remove WS_TIMING_LABEL if tool gets updated.
    enum WS_DataFields {   // used to identify the different data fields of the WaveformTable container object
        WS_PINS,           // addresses the Pins expression 
        WS_IOFORMAT,       // addresses the IOFormat definition
        WS_ALIAS,          // addresses the Alias expression 
        WS_FORMAT,         // addresses the Format selection
        WS_TIMING_EDGE,    // addresses the user timing expression from the UI's view point
        WS_TIMING_LABEL,   // addresses the user timing event name from the UI's view point
        WS_TIMING_NAME,    // addresses the user timing edge name
        WS_TIMING_EVENT,   // addresses the user timing event type
        WS_ROW_NAME,       // addresses the row name
        WS_AVAILABLE_TYPE, // addresses the available digital types
        WS_LAST_FIELD
    };

    enum Direction { DirNone, DirInput, DirOutput, DirBoth };

    typedef std::vector< std::pair<UTL_StateType, const Expr *> > EventExprArr;
    typedef std::vector<const char *> EventNameArr;

    //-------------------------------------------------------------------------------------------------------------------
    // WaveformRow Section contains the alias = format/event timing information.
    class WSSection : public BaseSharedObject {
        UNO_WaveformRowPtr _parent;    // back ptr to parent WaveformRow
        WS_Component    _sectionType;  // sectionType (Drive or Compare)

        sm_chrptr       _formatRef;    // Format definition string name.
        evPS_CellStatus _formatStat;   //  &status

        int              _numEdges;    // number of edges in array.
        ExprShallowArray _timingEdges; // array of timing edge expressions.
        evPS_CellStatus  _timingStat[WF_MAX_EDGE_LIMIT]; // cell status for the timing edges definitions.

        // TimingEdge labels & events are optional and used only for event based waveforms
        Chrptr1dArray    _edgeLabels;
        evPS_CellStatus  _labelStat[WF_MAX_EDGE_LIMIT]; // cell status for the timing label.
        UTL_StateType    _edgeEvents[WF_MAX_EDGE_LIMIT];
        evPS_CellStatus  _eventStat[WF_MAX_EDGE_LIMIT]; // cell status for the event type

        bool             _used; // not to delete unused section

    public:    
        WSSection(const UNO_WaveformRow&, WS_Component);     // Constructor
        WSSection(const UNO_WaveformRow&, const WSSection&); // Deep copy Constructor
        ~WSSection(); 

        UNO_WaveformRow   &GetParent() const        { return *_parent.dref(); }
        UNO_WaveformTable &GetWaveformTable() const { return GetParent().GetWaveformTable(); }
        WS_Component       GetSectionType() const   { return _sectionType; }

        const char *GetTimingLabel(int edgeIdx, bool dfltToMain=true, evPS_CellStatus *s=0, bool getFormatIdx = true) const;
        const char *GetTimingEvent(int edgeIdx, bool dfltToMain=true, evPS_CellStatus *s=0) const;
        const Expr *GetEdgeExpr(int edgeIdx, evPS_CellStatus *s=0) const;
        void GetEventExprs(EventExprArr &eventExprs, EventNameArr *eventNames = 0) const;
        const char *GetAvailableTypes(evPS_CellStatus *s=0) const;

        int GetNumFormatData(std::string &name) const;
        const UNO_WaveformFormat *GetFormat() const;

        const char *GetFormatName(bool dfltToMain=true, evPS_CellStatus *s=0) const;

        evPS_CellStatus  GetTimingEdgeStatus(int edgeIdx) const { return _timingStat[edgeIdx]; }
        evPS_CellStatus GetTimingLabelStatus(int edgeIdx) const { return _labelStat[edgeIdx]; }
        evPS_CellStatus GetTimingEventStatus(int edgeIdx) const { return _eventStat[edgeIdx]; }
        evPS_CellStatus      GetFormatStatus() const { return _formatStat; }

        void DebugDump(FILE* file, int indent) const;

        // Private / area internal methods.
        void   SetCellStatus(WS_DataFields, evPS_CellStatus, int edgeIdx = -1);
        void ResetCellStatus(WS_DataFields, evPS_CellStatus, int edgeIdx = -1);
        bool Compare(const WSSection &ot) const;

        bool SetFormatName(const char*, bool checkChange=true);
        bool SetTimingEdge(int edgeIdx, const char *value);
        bool SetTimingLabel(int edgeIdx, const char *value);
        bool SetTimingEvent(int edgeIdx, const char *value);
        bool SetTimingEvent(int edgeIdx, UTL_StateType state);

        Expr *ObtainTimingExpr(int internalIdx);
        bool ContainsLocalData(bool timOnly) const;

        bool RenameTimingExpressions();
        void Merge(const WSSection&);

        bool ValidFormat(const char *name, const UNO_FormatSet &formatSet) const;
        int  GetNumMarkerEvents() const; // excludes the entry event if format based
        int  GetFormatEdgeIndex(int index) const;
        bool ValidNumData() const;

        bool Used() const       { return _used; }
        void SetUsed(bool used) { _used = used; }

        bool FormatBased() const;
        bool EventBased() const;
        void InitEventsEntry();
        UTL_StateType GetEdgeEvent(int edgeIdx) const;

        // for ObjectProcessor
        void Save(FILE *file, int indent) const;
        int         GetNumTimingEvents() const { return _numEdges; }
        const Expr *GetTimingExpr(int edgeIdx, evPS_CellStatus *s=0) const;
        bool        ContainsLocalLabel() const;
        void        SetNewTimingLabel(int edgeIdx);

    private: // Disallow copies of any kind.
        WSSection(const WSSection&);
        WSSection &operator=(const WSSection&);

        int         GetNumEdgeExprs() const    { return _timingEdges.LargestDefined() + 1; }
        int         GetNumLabels() const       { return _edgeLabels.LargestDefined() + 1; }

        const char *GetTimingEdge(int edgeIdx, evPS_CellStatus *s=0) const;
        void        ClearLabelsAndEvents(bool clearStatus = true);
        void        ClearEdgeExprs(bool clearStatus = true);
        void        UpdateNumEdges(int edgeIdx);
        void        UpdateNumEdges();
        bool        ValidEvent(int edgeIdx) const;
        bool        HasLabel(int edgeIdx) const;
        int         FindLabel(const char *label) const;
        std::string GetLabelName(int edgeIdx);
        void        RenameTimingExpr(int edgeIdx, const char *label);
        void        UpdateTimingEdges(const UNO_WaveformFormat *format);

        bool ValidNumData(UTL_StateType state) const;
        bool ValidNumData(const UNO_WaveformFormat *format) const;
    };

 private:
    typedef BaseSharedShmP<WSSection> WSSectionPtr;

    //*******************************************************************************************
    // UNO_WaveformRow:
    //*****************
    UNO_WaveformTablePtr  _parent; // back pointer to WaveformTable object

    int      _uid;  // Unique ID across the entire program for this WaveformRow
    int      _rowIndex;  // index of where this object lives within the parent array
    int      _mainIndex; // Our parent mainRow index, == 0 if we are mainRow

    sm_chrptr         _rowName;    // Name of this row.
    evPS_CellStatus   _nameStat;   // &staus

    ExprPtr           _pins;       // pin expression for this WaveformTable row
    evPS_CellStatus   _pinsStat;   // &status

    sm_chrptr         _aliasChars; // Null terminated array of Alias chars for this section.
    evPS_CellStatus   _aliasStat;  //  &status

    UNWF_IO_VARIATION _iofmtRef;   // IOFormat of this row.
    evPS_CellStatus   _iofmtStat;  //  &status

    WSSectionPtr      _drvSection;
    WSSectionPtr      _cmpSection;

    // for GUI error message when multiple AliasMap/FormatSet defined in a row
    bool              _multiAliasMap;
    bool              _multiFormatSet;

    UTL_InheritanceMgr<UNO_WaveformRow, UNO_WaveformRowPtr, UNO_WaveformRowArray> _inheritMgr;

 public:
    UNO_WaveformRow(const UNO_WaveformTable&, int row_index, int main_row_index); // Constructor
    UNO_WaveformRow(const UNO_WaveformTable&, const UNO_WaveformRow&); // Deep Copy Constructor
    ~UNO_WaveformRow(); 

    bool                    IsMainRow() const { return _mainIndex == 0; }
    bool                     IsSubRow() const { return _mainIndex != 0; }
    const UNO_WaveformRow *GetMainRow() const; // incase this row is a sub row, then return a ptr to it's main row, otherwise it will return NULL

    int GetRowNum() const; // For main row, returns main row#, for subRow return subRow#.

    UNO_WaveformTable &GetWaveformTable() const { return *_parent.dref(); }
    int                          GetUid() const { return _uid; }

    const WSSection *GetSection(WS_Component) const;
          WSSection *GetSection(WS_Component);

    EV_Pgid     GetPgid() const;
    const Expr *GetPinsExpr(evPS_CellStatus *s=0) const;
    const char *GetPinsName(evPS_CellStatus *s=0) const;
    const char *GetRowName(evPS_CellStatus *s=0) const;
    const char *GetAliasChars(evPS_CellStatus *s=0) const; // compacted list of alias characters.
    const char *GetIOFormat(evPS_CellStatus *s=0, bool toDisplay = false) const;
    UNWF_IO_VARIATION GetIOVariation(bool update = true) const;

    evPS_CellStatus      GetPinsStatus() const { return _pinsStat; }
    evPS_CellStatus      GetNameStatus() const { return _nameStat; }
    evPS_CellStatus     GetAliasStatus() const { return _aliasStat; }
    evPS_CellStatus  GetIOFormatStatus() const { return _iofmtStat; }

    void Zap();
    void DebugDump(FILE* file, int indent) const;

    // Private / area internal methods.
    void   SetCellStatus(WS_DataFields, evPS_CellStatus);
    void ResetCellStatus(WS_DataFields, evPS_CellStatus);

    bool SetRowName(const char*, bool checkDups=false);
    bool SetPins(const char*);
    bool SetAliasChars(const char*, bool checkError = true);
    bool SetIOFormat(const char*);

    WSSection *ObtainSection(WS_Component);
    Expr      *ObtainPinExpr();
    bool ContainsLocalData(bool timOnly) const;

    void MergeSections(const UNO_WaveformRow&); // merge section data
    void UpdateSections();
    void UpdateAllSections();
    void Cut();

    UNO_AliasMap  *GetAliasMap(bool *multiple = 0) const;
    UNO_FormatSet *GetFormatSet(bool *multiple = 0) const;
    bool           ValidAliasChars(const UNO_AliasMap &aliasMap) const;
    bool           ValidFormat(const UNO_FormatSet &formatSet) const;
    bool           ValidNumData() const;
    int            GetAliasNumData() const;
    int            GetAliasNumData(std::string &grpAlias) const;

    bool        HasSection(WS_Component section) const;
    int         GetNumMarkerEvents(WS_Component section) const;
    const char *GetAliasChars(WS_Component section, evPS_CellStatus *s=0) const;
    void        GetWaveform(WS_Component section, const EVO_PatSetup *patSetup,
                            WaveformData &waveform) const;
    const Expr *GetMaxPeriod(const EVO_PatSetup *patSetup) const;
    const char *GetCell(WS_DataFields    field,
                        WS_Component     section = WSC_LAST_FMT,
                        int              edgeIndex = -1,
                        evPS_CellStatus *status = 0) const;
    const Expr *GetTimingExpr(WS_Component     section,
                              int              edgeIndex,
                              evPS_CellStatus *status = 0) const;
    bool        SetCell(WS_DataFields  field,
                        const char    *value,
                        WS_Component   section = WSC_LAST_FMT,
                        int            edgeIndex = -1);
    bool DeleteSection(WS_Component section);

    // TimingResolver support
    void GetEventExprs(WS_Component section, EventExprArr &eventExprs) const;
    bool Compare(const UNO_WaveformRow &ot) const;
    int  GetNumFormatData(WS_Component section, std::string &name) const;

    // inheritance support
    bool             IsLocal() const           { return !_inheritMgr.IsInherited(); }
    UNO_WaveformRow *GetInheritsFrom() const   { return _inheritMgr.GetInheritsFrom(); }
    int              NumInheritsFromMe() const { return _inheritMgr.NumInheritsFromMe(); }
    UNO_WaveformRow *GetInheritsFromMe(int index) const
                                 { return _inheritMgr.GetInheritsFromMe(index); }
    bool             Inherit(UNO_WaveformRow *row, bool clear = false);
    void             Disinherit();
    bool             MakeLocal();
    void             AddInheritsFromMe(const UNO_WaveformRow *row);
    void             RemoveInheritsFromMe(const UNO_WaveformRow *row);
    const char      *GetFullRowName() const; // waveform_table.row

    // for ObjectProcessor
    void Save(FILE *file, int indent, int rowIndex) const;
    bool ValidIOFormat() const { return _iofmtRef != UNWF_IO_INVALID; }

    void SetMultiAliasMapErr(bool set)  { _multiAliasMap  = set; }
    void SetMultiFormatSetErr(bool set) { _multiFormatSet = set; }

    void ChkHomogeneousStatus();
    bool UsingFormat() const;

    typedef std::set<UNO_WaveformTable *> WTableArr;
    void GetTablesInheritingFromMe(WTableArr &tables) const;

    static const char *EventBasedFormat(); // name used to represent event based format
    static const char *EntryEvent();       // entry event name

 private: // Disallow direct copies of any kind.
    UNO_WaveformRow(const UNO_WaveformRow&); 
    UNO_WaveformRow &operator=(const UNO_WaveformRow&); 

    WSSection *Section(bool drv) const
               { return (drv ? _drvSection.dref() : _cmpSection.dref()); }

    bool ValidAliasChars(const char *achars, const UNO_AliasMap &aliasMap) const;
    void GetWaveformPinSettings(WaveformPinSettings &PinSettings, const EVO_PatSetup *patSetup) const;
    Direction GetDirection() const;
    void SetIOType(UNWF_IO_VARIATION ioVar);
    void UpdateSections(Direction direction);
    void DestructSection(WS_Component section);

    void Copy(const UNO_WaveformRow &rhs);
    void ChangeNotify(EVP_TimeSetEvent tsEvent);

    bool        GetClockInfo(const EVO_PatSetup *psetup, Clocking::Clock &clock,
                             int &domainId, int &dataRaio) const;
    const Expr *GetClockPeriodExpr(const EVO_PatSetup *psetup, Clocking::Clock clock,
                             int domainId, int dataRaio) const;
    int         GetWaveformTableIndex(const EVO_PatSetup *psetup, Clocking::Clock clock) const;


    // for ObjectProcessor
    friend class UNA_WaveformSection;
    friend class UNA_WaveformEdge;
};

////////////////////////////////////////////////////////////////////////////////
class WaveformObjAndPins : public BaseSharedObject
{
public:    
    WaveformObjAndPins(const UNO_WaveformTable &parent, const BaseSymbol *obj = 0,
                       bool createPins = false);
    WaveformObjAndPins(const UNO_WaveformTable &parent, const WaveformObjAndPins &);
    ~WaveformObjAndPins(); 

    WaveformObjAndPins(const WaveformObjAndPins&) = delete;
    WaveformObjAndPins &operator=(const WaveformObjAndPins&) = delete;

    BaseSymbol *GetObject() const { return _obj.dref(); }
    Expr       *GetPins() const   { return _pins.dref(); }

    void SetObject(const BaseSymbol *obj) { _obj = *obj; }
    void SetPins(const char *pins); 

private:
    Expr *CreatePinsExpr(Expr *other = 0);

    UNO_WaveformTablePtr _parent;
    BaseSymbolPtr        _obj;  // AliasMap or FormatSet
    ExprPtr              _pins;
};

////////////////////////////////////////////////////////////////////////////////
class UNO_WaveformTable : public BaseSymbol
{
 public:
    //***********************************************************************************
    //  All objects are sub-elements to maintain a clean environment without using namespace.

    enum WS_Flags {
        NoFlag             = 0x00000000,  // no bits
        PinError           = 0x00000001,  // pin resolve error
        RowNameError       = 0x00000002,  // row name resolve error
        AliasMapError      = 0x00000004,  // aliasmap resolve error
        FormatSetError     = 0x00000008,  // formatset resolve error
        DfltAliasMapError  = 0x00000010,  // missing default aliasmap
        DfltFormatSetError = 0x00000020,  // missing default formatset
        ResolveErrors      = (PinError | RowNameError | AliasMapError | FormatSetError |
                              DfltAliasMapError | DfltFormatSetError)
    };

    //-------------------------------------------------------------------------------------------------------------------
    // PeriodInfo contains the period / clock information.
    class PeriodInfo : public BaseSharedObject {
        UNO_WaveformTablePtr _parent;  // back ptr to parent WaveformTable
        Clocking::Clock _type;
        evPS_CellStatus _exprStatus;
        ExprPtr         _expr;
        ExprPtr         _perExpr;
        ExprPtr         _freqExpr;

        void _genLocalExprs();

        //--------------------------------------------------------
        // Intended for internal management only.
        void    ResetCellStatus(evPS_CellStatus);
        void      SetCellStatus(evPS_CellStatus, bool force = false);

    public:    
        PeriodInfo(const UNO_WaveformTable&, Clocking::Clock type); // Constructor
        PeriodInfo(const UNO_WaveformTable&, PeriodInfo&); // Deep Copy Constructor
        ~PeriodInfo(); 

        PeriodInfo(const PeriodInfo&) = delete;
        PeriodInfo &operator=(const PeriodInfo&) = delete;

        void Zap();
        void DebugDump(FILE*, int indent ) const;

        UNO_WaveformTable &GetWaveformTable() const { return *_parent.dref(); }

        Clocking::Clock GetClkType() const    { return _type; }
        bool            isT0Period() const    { return _type == Clocking::T0; }
        evPS_CellStatus GetCellStatus() const { return _exprStatus; }

        const char *GetName() const; // Returns T0 or C0..n

        enum DataField { Base, Period, Freq };
        bool        SetCell    (DataField, const char *);
        bool        SetCellExpr(DataField, const ExprPtr&);

        const Expr *GetCellExpr(DataField, evPS_CellStatus*) const;
    };

    //*******************************************************************************************
    // UNO_WaveformTable:
    //*****************

    //-------------------------------
 protected:
    virtual boolean ParseAndLoad__vtl();
    virtual void    SetAncChange__vtl(BaseStatusObj* descendent, const EVO_Status& des_status, EVO_StatusData* des_data);
    virtual void    SetChange__vtl (const EVO_Status &status);

    ~UNO_WaveformTable(); // Protected Destructor

    //-------------------------------
 public:
    UNO_WaveformTable();                  // Default Constructor
    UNO_WaveformTable(const char *name);  // Constructor of a named object
    UNO_WaveformTable(const UNO_WaveformTable&); // Copy Constructor (Deep Copy).

    // copy FormaSet/AliasMap from PatSetup when created from tool
    UNO_WaveformTable(const char *name, const EVO_PatSetup *patSetup);

    UNO_WaveformTable &operator=(const UNO_WaveformTable&) = delete;

    WS_Flags GetStatus() const { return _stat; }
    int      GetUid()    const { return _uid; }

    virtual void DebugDump__vtl(FILE* file, unsigned int indent, const char* select) const;

    //-------------------------------------------------------------------------------------------------------------------
    // Begin of WaveformTable Container Methods
    // WaveformRow related methods.
    int GetNumRows() const; // total num of waveformRows.
    int GetNumMainRows() const;    // the num of mainRows (collapsed).
    int GetNumSubRows(int mainRow) const; // the num of subRows behind a mainRow. can be 0 if no sub rows.
    int GetNumInternalSubRows(int mainRow) const; // 0 if inherted row
    int GetMaxMarkerEvents(bool local_only = false) const; // Max marker events for object.
    //-------------------------------------------------------------------------------------------------------------------
    bool ContainsPgid(const EV_Pgid) const; // Returns true if contains a definition for the Pgid.
    const UNO_WaveformRow *GetRow(int mainRow, int subRow=-1) const;
    const UNO_WaveformRow *FindRow(const EV_Pgid, char alias=-1) const; // Return matching MainRow / SubRow, null if no match.
    bool ValidateAgainstAliasMap(const EV_Pgid, const UNO_AliasMap*) const; // true if validation passed.
    //-------------------------------------------------------------------------------------------------------------------
    const UNO_WaveformRow *GetRawRow(int rawIdx) const;  // index by raw row #, 0..n.
    const UNO_WaveformRow *GetWaveformRow(int mainRow, int subRow=-1) const; // Index by main/sub row.
    UNO_WaveformRow *ObtainWaveformRow(int mainRow, int subRow=-1, bool create=false); 

    // if mainRow is inherited, return its inheritsFrom row and set inherit to true
    const UNO_WaveformRow *GetWaveformRow(bool &inherit, int mainRow, int subRow = -1) const;

    UNO_WaveformRow *AppendMainRow(); // Add a mainRow to end of table.
    UNO_WaveformRow *AppendSubRow(UNO_WaveformRow &main, const char *pins); // Add a subRow to a mainRow.
    bool CutRow(int mainRow, int subRow = -1);
    bool DeleteRow(int mainRow);
    bool InsertRow(int mainRow);

    bool HasErrors() const;

    //-------------------------------------------------------------------------------------------------------------------
    // PeriodInfo related methods.
    const PeriodInfo &GetT0Period() const { return *_t0Period.dref(); }
    PeriodInfo &ObtainT0Period()          { return *_t0Period.dref(); }

    int GetNumClocks() const { return _clockArray.LargestDefined() + 1; } // # of Cn
    const PeriodInfo *GetPeriod(int clkNum) const; // Index <0 == TO.
    PeriodInfo &ObtainPeriod(Clocking::Clock type, int clkIdx = -1);

    bool        HasPeriodValue(Clocking::Clock type) const; // has valid expr value
    const Expr *GetPeriodExpr(Clocking::Clock type, PeriodInfo::DataField field) const;
    const char *GetPeriodExprString(Clocking::Clock type, PeriodInfo::DataField field) const;
    bool        SetPeriodValue(Clocking::Clock type, const char *value);

    //-------------------------------------------------------------------------------------------------------------------
    void updateMaxNumEvents(int numEvents); // Used by WaveformRow to update the maxNumEvents.
    void changeNotify(EVP_TimeSetEvent ts_event, int generic_data1 = 0, int generic_data2 = 0);
    int  findRowByTableIndex(int rowIndex, bool findMain=true);

    std::string getDefaultRowName(int mainRow, bool isMainRow) const;
    std::string generateRowName(const char *rowName) const;
    bool alterDefaultRowTagId(const std::string&);

    bool checkRowNameDuplication();
    void setDfltFormatSetFlag(bool validate) { _validateDfltFormatSet = validate; }

    // GUI WaveformRow support
    enum RowFormatSetStatus { Valid,             // a FormatSet defined
                              NotDefined,        // FormatSet not defined
                              MultipleDefined }; // mulitple FormatSets defined
    const char *GetRowCell(UNO_WaveformRow::WS_DataFields field,
                           int                            mainRow,
                           int                            subRow = -1,
                           evPS_CellStatus               *status = 0) const;
    const char *GetRowCell(UNO_WaveformRow::WS_DataFields field,
                           int                            mainRow,
                           int                            subRow,
                           UNO_WaveformRow::WS_Component  section,
                           int                            edgeIndex = -1,
                           evPS_CellStatus               *status = 0) const;
    const Expr *GetPinsExpr(int mainRow, int subRow = -1, evPS_CellStatus *status = 0) const;
    const Expr *GetTimingExpr(int                           mainRow,
                              int                           subRow,
                              UNO_WaveformRow::WS_Component section,
                              int                           edgeIndex,
                              evPS_CellStatus              *status = 0) const;
    bool        SetRowCell(UNO_WaveformRow::WS_DataFields field,
                           const char                    *value,
                           int                            mainRow,
                           int                            subRow = -1,
                           UNO_WaveformRow::WS_Component  section = UNO_WaveformRow::WSC_LAST_FMT,
                           int                            edgeIndex = -1);
    bool        ContainsPinGroup(int mainRow) const;
    bool        HasSection(int mainRow, int subRow,
                           UNO_WaveformRow::WS_Component section) const;
    int         GetNumMarkerEvents(int mainRow, int subRow,
                                   UNO_WaveformRow::WS_Component section) const;
    RowFormatSetStatus GetFormatSelections(int                  mainRow,
                                           evWaveformFormatType type,
                                           EV_FormatFilter      filter,
                                           ConstCharPtrArray   &formatNames) const;
    void        GetWaveform(int mainRow, int subRow, UNO_WaveformRow::WS_Component section,
                            const EVO_PatSetup *patSetup, WaveformData &waveform) const;
    double      GetMaxPeriod(const EVO_PatSetup *patSetup, ev_SiteNumber site) const;
    evWaveformFormatType GetSectionFormatType(UNO_WaveformRow::WS_Component section) const;
    bool        DeleteSection(int mainRow, int subRow, UNO_WaveformRow::WS_Component section);
    UNO_AliasMap *GetRowAliasMap(int mainRow, bool &multiple) const;

    // GUI Inheritance support
    typedef std::vector<int> MainRows;
    typedef std::vector<std::string> MainRowNames;
    bool InsertInherit(int mainRow, const char *parentWFTable, const MainRows &parentRowList);
    bool InsertInherit(int mainRow, const char *parentWFTable, const MainRowNames &parentRows);
    bool SetInherit(int mainRow, const char *parentWFTable, int parentMainRow);
    bool SetInherit(int mainRow, const char *parentWFTable, const std::string &parentMainRow);
    bool Disinherit(int mainRow);
    bool MakeLocal(int mainRow);
    bool IsLocal(int mainRow) const;
    bool GetInheritedRowInfo(int mainRow, std::string &parentWFTable, int &parentMainRow) const;
    bool GetInheritedRowInfo(int mainRow, std::string &parentWFTable, std::string &parentMainRow) const;
    bool GetInheritableRows(const char *parentWFTable, MainRows &parentRowList) const;
    bool GetInheritableRows(const char *parentWFTable, MainRowNames &parentRows) const;

    // AliasMap
    UNO_AliasMap  *GetDefaultAliasMap() const  { return _defaultAliasMap.dref(); }
    int            GetNumAliasMaps() const     { return _aliasMaps.LargestDefined() + 1; }
    UNO_AliasMap  *GetAliasMap(int index) const;
    const char    *GetDefaultAliasMapName() const;
    const char    *GetAliasMapName(int index) const;
    const Expr    *GetAliasMapPins(int index) const;
    bool           SetDefaultAliasMap(const char *name);
    bool           SetAliasMap(int index, const char *name);
    bool           SetAliasMapPins(int index, const char *pins);
    int            AddAliasMap(const char *name);
    bool           DeleteAliasMap(int index, bool validate = true);
    void           InsertAliasMap(int index);

    // FormatSet
    UNO_FormatSet *GetDefaultFormatSet() const { return _defaultFormatSet.dref(); }
    int            GetNumFormatSets() const    { return _formatSets.LargestDefined() + 1; }
    UNO_FormatSet *GetFormatSet(int index) const;
    const char    *GetDefaultFormatSetName() const;
    const char    *GetFormatSetName(int index) const;
    const Expr    *GetFormatSetPins(int index) const;
    bool           SetDefaultFormatSet(const char *name);
    bool           SetFormatSet(int index, const char *name);
    bool           SetFormatSetPins(int index, const char *pins);
    int            AddFormatSet(const char *name);
    bool           DeleteFormatSet(int index, bool validate = true);
    void           InsertFormatSet(int index);

    UNO_AliasMap  *FindAliasMap(const EV_Pgid pgid) const;
    UNO_FormatSet *FindFormatSet(const EV_Pgid pgid) const;

    // for ObjectProcessor
    bool           SetDefaultAliasMap(UNO_AliasMap *aliasMap, bool validate = true);
    bool           SetDefaultFormatSet(UNO_FormatSet *formatSet, bool validate = true);
    Expr          *AppendAliasMap(UNO_AliasMap *aliasMap);
    Expr          *AppendFormatSet(UNO_FormatSet *formatSet);
    Expr          *GetAliasMapPinsExpr(int index) const;
    Expr          *GetFormatSetPinsExpr(int index) const;
    bool           InAliasMapPins(const char *pins, int skipIdx = -1) const;
    bool           InFormatSetPins(const char *pins, int skipIdx = -1) const;
    void           ResolveLoad();
    void           CreateSubRow(UNO_WaveformRow &row, const char *pins);
    bool           InsertInherit(int mainRow, const char *waveformTable, const char *mainRowName);

    std::set<BaseSymbol*> GetInheritsFrom() const;

 private:
    int  getArrayIndex(int mainRow, int subRow=-1) const;
    void setArrayIndex(int mainRow, int subRow, int arrIdx);
    bool createWaveRow(int mainRow, int subRow=-1);

    bool processPinGrpChange(int mainRow, const char*, bool forced);
    void chkHomogeneousStatus(int mainRow);  // check main's homogenity and set/reset EV_PS_CELL_NONHOMOGENEOUS bit of cell status
    void zapRow(int rowIndex);

    void doNotify(EVP_TimeSetEvent events);
    void checkPinDefinitionDuplication();
    bool duplicatePins(EV_Pgid &pgid, const char *alias, int skipRow = -1) const;

    UNO_WaveformRow   *getRawRow(int rawIdx);
    UNO_WaveformRow   *getWaveformRow(int mainRow, int subRow = -1);
    UNO_WaveformRow   *getWaveformRow(bool &inherit, int mainRow);
    void               createSubRows();
    UNO_WaveformRow   *findRow(const char *rowName, int startIdx = 0, int numRows = -1);
    bool               insertInherit(int mainRow, const char *waveformTable,
                                     const MainRows &rowList, bool clear);
    bool               insertInherit(int mainRow, const char *waveformTable,
                                     const MainRowNames &rowNames, bool clear);
    bool               insertInherit(int mainRow, UNO_WaveformRow *row, bool clear = false);
    UNO_WaveformTable *findWaveformTable(const char *name, bool forInheritable) const;

    WaveformObjAndPins *getAliasMapObjAndPins(int idx) const;
    WaveformObjAndPins *getFormatSetObjAndPins(int idx) const;
    void                validateAliasMap(bool update = false);
    void                validateFormatSet();
    void                validateDfltAliasMap();
    void                validateDfltFormatSet();
    void                validateInheritedPins(UNO_WaveformRow *row);
    void                validateInheritedRowNames(UNO_WaveformRow *row);

    void setStatus(WS_Flags flag);
    void clearStatus(WS_Flags flag);

    void updateAliasMapObj(const BaseSymbol *oldObj, const BaseSymbol *newObj);
    void updateFormatSetObj(const BaseSymbol *oldObj, const BaseSymbol *newObj);

    bool uniqueName(const char *rowName) const;
    bool usingFormat() const;

    PeriodInfo *getPeriod(Clocking::Clock type, int *index = 0) const;

    int                  _uid;          // unique id per WaveformTable
    WS_Flags             _stat; 
    int                  _maxNumEvents; // max number of timing edges across all rows
    int                  _rowNameTagId; // max row tagId used for row naming.
    UNO_WaveformRowArray _rowArray;     // array of WaveformTable rows
    Int2dArray           _rowLookup;    // 2dTable of mainRow/subRow index's

    BaseSharedShmP<PeriodInfo> _t0Period;
    typedef BaseSharedShm1D<PeriodInfo> ClockArray;
    ClockArray                 _clockArray;

    typedef BaseSharedShm1D<WaveformObjAndPins> WaveformObjAndPinsArray;
    UNO_AliasMapPtr         _defaultAliasMap;
    UNO_FormatSetPtr        _defaultFormatSet;
    WaveformObjAndPinsArray _aliasMaps;
    WaveformObjAndPinsArray _formatSets;
    bool                    _validateDfltFormatSet;
};
