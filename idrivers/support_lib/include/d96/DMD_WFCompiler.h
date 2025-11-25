#ifndef DMD_WFCOMPILER_H
#define DMD_WFCOMPILER_H

// *****************************************************************************
// DMD_WFCompiler.h
// *****************************************************************************
#include "dev/UTLPatSetupSupport.h"
#include "DMD_WaveShapes.h"
#include "DMD_WFCSupport.h"
#include "DMD_TimingStoredState.h"
#include <vector>
#include "CSCBasicTypes.h"
#include "CSCWaveScheme.h"
#include <set>

class DMD_LowSpeedAttr {
 private:
    UTL::PINMODE_MUX _pMux;
    UTL::PINMODE_DIFF _pDiff;
    UTL::PINMODE_DRIVE _pDrv;
    UTL::PINMODE_COMPARE _pCmp;
    UTL::PINMODE_LOAD _pLd;
    UTL::PINMODE_CLOCK _pClk;
    DMD_LowSpeedAttr (const DMD_LowSpeedAttr &); // not allowed
public:
    // constructor / destructor
    DMD_LowSpeedAttr ();
    ~DMD_LowSpeedAttr ();

  // setX()
    void SetPinModeMux(UTL::PINMODE_MUX mux) { _pMux = mux; }
    void SetPinModeDiff(UTL::PINMODE_DIFF diff) { _pDiff = diff; }
    void SetPinModeDrive(UTL::PINMODE_DRIVE drv) { _pDrv = drv; }
    void SetPinModeCompare(UTL::PINMODE_COMPARE cmp) { _pCmp = cmp; }
    void SetPinModeLoad(UTL::PINMODE_LOAD ld) { _pLd = ld; }
    void SetPinModeClock(UTL::PINMODE_CLOCK clk) { _pClk = clk; }

    // getX()
    UTL::PINMODE_MUX GetPinModeMux() const { return _pMux; }
    UTL::PINMODE_DIFF GetPinModeDiff() const { return _pDiff; }
    UTL::PINMODE_DRIVE GetPinModeDrive() const { return _pDrv; }
    UTL::PINMODE_COMPARE GetPinModeCompare() const { return _pCmp; }
    UTL::PINMODE_LOAD GetPinModeLoad() const { return _pLd; }
    UTL::PINMODE_CLOCK GetPinModeClock() const { return _pClk; }
};

// pinmodes indexed by parent's pin index
typedef std::vector<DMD_LowSpeedAttr *> DMD_PinModeMap;
// indexed by GWIDid
typedef std::map<unsigned int, short> LookUpTable;
// indexed by PGID, GCellId
typedef std::vector<std::map<unsigned int, unsigned char> > DataLookUpTable;

enum DMD_WFCellType { DMD_OUTPUTCELL, DMD_MASKCELL, DMD_BIDIRECTCELL, DMD_INPUTCELL, DMD_UNDEFINED }; // O X B I
enum DMD_WFCompile_Mode { DMD_COMPILE_NORMAL /* Mode 0 */, DMD_COMPILE_MULTIWAVEFORM /* Mode 1 */ };
enum DMD_WFAliasGroupCellType { DMD_ALIAS_GROUP_INITIAL, DMD_ALIAS_GROUP_INPUT, DMD_ALIAS_GROUP_OUTPUT, DMD_ALIAS_GROUP_BIDIRECT };
enum DMD_WFAliasFloatValidUsage { DMD_ALIAS_GROUP_USES_NONE, DMD_ALIAS_GROUP_USES_FLOAT, DMD_ALIAS_GROUP_USES_VALID };
enum DMD_WFAliasDataUsageEventType { DMD_ALIAS_DATA_MASK_EVENT,
                                     DMD_ALIAS_DATA_CP_D_EVENT,
                                     DMD_ALIAS_DATA_FLOAT_D_EVENT,
//                                     DMD_ALIAS_DATA_FLOAT_D2_EVENT,
                                     DMD_ALIAS_DATA_FLOAT_D_D2_EVENT,
                                     DMD_ALIAS_DATA_FLOAT_D_VALID_D2_EVENT,
                                     DMD_ALIAS_DATA_VALID_D_EVENT,
//                                     DMD_ALIAS_DATA_VALID_D2_EVENT,
                                     DMD_ALIAS_DATA_VALID_D_D2_EVENT,
                                     DMD_ALIAS_DATA_VALID_D_FLOAT_D2_EVENT,
                                     DMD_ALIAS_DATA_UNKNOWN_EVENT };
enum DMD_WFReservedTgType { DMD_RESERVED_TG_NONE, DMD_RESERVED_TG_NORMAL, DMD_RESERVED_TG_VALID, DMD_RESERVED_TG_BOTH };

// lookup tables
class PatternGroupLookup {
private:
  // unique pattern group id/name
    unsigned int _patternGrpId;

    // lookup tables
    LookUpTable _timesetLookup;
    LookUpTable _fmtsetLookup;
    DataLookUpTable _dataLookup;
    std::vector<DataLookUpTable> _aliasGrpCompileMode;
    std::vector<std::vector<std::map<unsigned int, int> > > gScanAliasGroup;

    PatternGroupLookup (); // not allowed
    PatternGroupLookup (const PatternGroupLookup &); // not allowed

public:
    // constructor/destructor
    PatternGroupLookup (unsigned int id);
    ~PatternGroupLookup ();

    unsigned int GetPatternGrpId() const { return _patternGrpId; };

    // setX()
    void SetPatternData(int pin, unsigned int gcellid, unsigned char data);
    void SetFmtSetData(unsigned int gwid, unsigned short data);
    void SetTimeSetData(unsigned int gwid, unsigned short data);
    void SetTriggerData(unsigned int gwid, unsigned short data);
    void SetAliasGroupCompileMode(int pin, int wfcGrpId, int aliasGrpId, DMD_WFCompile_Mode mode);
    void SetScanAliasGroup(int pin, unsigned int wfcID, unsigned int aliasGrpID, bool is_input, bool is_dsp = false);

    // getX()
    const DataLookUpTable & GetDataLookupTable() const { return _dataLookup; }
    const LookUpTable & GetTmSetLookupTable() const { return _timesetLookup; }
    const LookUpTable & GetFmtSetLookupTable() const { return _fmtsetLookup; }
    const DMD_WFCompile_Mode GetAliasGroupCompileMode (int pin, int wfcGrpId, int aliasGrpId);
    bool GetScanOrDSPAliasGroup(int pin, unsigned int wfcID, unsigned int aliasGrpID);
    DMD_WFAliasGroupCellType GetScanDirection(int pin, unsigned int wfcID, unsigned int aliasGrpID);
    DMD_WFAliasGroupCellType GetDSPDirection(int pin, unsigned int wfcID, unsigned int aliasGrpID);
};

// needs to be unique addresses
typedef std::set<unsigned int> DMD_LTSASet;
class DMD_PeriodData {
private:
    int _id;
    UTL::StringS _name;
    int _uniqueId;
    UTL::Expression _perExpr;
    DMD_LTSASet _perAddr;

public:
    DMD_PeriodData (int id);
    ~DMD_PeriodData ();
    int GetId () const;
    void SetName (const UTL::StringS & name);
    const UTL::StringS & GetName () const;
    void SetExpression (const UTL::Expression & expr);
    const UTL::Expression & GetExpression () const;
    void AddLTSA (unsigned int ltsa);
    const DMD_LTSASet & GetLTSASet () const;
    void SetMsUniqueId (int unique);
    int GetMsUniqueId () const;
};

class DMD_CellData {
 private:
    int _id; // GCellID
    int _slot; // SlotID
    int64_t _wfcId; // wfcID
    int _cpgId; // cpgid
    int _wfcGrpIdx; // wfc group idx
    int _aliasGrpId; // alias group ID
    int _msUniqueId; // uniqueID
    int _fsUniqueId; // uniqueID
    char _alias; // cell alias
    UTL::StringS _name; // cell name
    UTL::StringS _pgName; // cell pg name
    bool _resolved; // resolved status;
    bool _isScanCell; // is a scan cell
    unsigned int _fsetData;
    DMD_FmtMuxDataList _muxDataList;
    std::vector <UTL::Expression> _exprList;
    DMD_WFCellType _cell_direction;

public:
    DMD_CellData (int id = 0);
    DMD_CellData (int id, int slot, int64_t wfcId, char alias);
    ~DMD_CellData ();
    void SetPatternGroupId(int cpgid);
    void SetWFCGroupIndex (int idx);
    void SetMsUniqueId (int unique);
    void SetFsUniqueId (int unique);
    void SetName (const UTL::StringS & name);
    void SetPatternGroupName (const UTL::StringS & name);
    void SetAliasGrpId (int grpId);
    void SetScanCellFlag ();
    void SetResolved ();
    void SetFsetData (unsigned int data);
    void AddFmtMuxData (int edge_idx, const DMD_FmtMuxData *data);
    void SetTsetExpr (int eIdx, const UTL::Expression & expr);
    void SetCellDirection (DMD_WFCellType cell_dir);
    // getX()
    int GetId () const;  
    int GetSlotId () const;
    int GetPatternGroupId() const;
    int GetWFCGroupIndex () const;
    int GetAliasGrpId () const;
    int GetMsUniqueId () const;
    int GetFsUniqueId () const;
    char GetAlias () const;
    const UTL::StringS & GetName () const;
    const UTL::StringS & GetPatternGroupName () const;
    bool IsResolved () const;
    bool IsScanCell () const;
    unsigned int GetFsetData () const;
    const DMD_FmtMuxData * GetFmtMuxData (int edge_index) const;
    int GetCaptureEdgeIndex () const;
    const UTL::Expression & GetExpression (int eIdx) const;
};

typedef std::vector<unsigned int> DMD_Gwids;

class DMD_AliasGroupData {
 private:
  DMD_Gwids _gwidIds;
  std::string _aliases;
 public:
  DMD_AliasGroupData();
  DMD_AliasGroupData(unsigned int gwid, const char *str);
  DMD_AliasGroupData(const DMD_AliasGroupData &data);
  DMD_AliasGroupData & operator=(const DMD_AliasGroupData &rhs);
  ~DMD_AliasGroupData();
  void AddGwidId(unsigned int gwid);
  const DMD_Gwids & GetGwidIds() const;
  const std::string & GetAliases() const;
};

typedef std::vector<DMD_CellData *> DMD_CellDataList;
typedef std::map<int, DMD_AliasGroupData *> DMD_AliasGroupDataMap;

class DMD_PerPinWFCGroupData {
 private:
    int _id;
    UTL::StringS _name;
    UTL::StringS _wfcGroupName;
    DMD_CellDataList _cellDataList;
    DMD_AliasGroupDataMap _aliasDataMap;

public:
    DMD_PerPinWFCGroupData (int id);
    ~DMD_PerPinWFCGroupData ();

    // setX()
    void SetName (const UTL::StringS & name);
    void AddCellData (int gcellId, int slot, int64_t wfcId, char alias);
    void SetAliasGroupData (int grpId, unsigned int gwidId, const char *aliases);
    void SetWFCGroupName (const UTL::StringS & name);
    const UTL::StringS & GetName () const; // Return in <WFTRefName>-<pg name> format
    DMD_CellData * GetCellData (int gcellId);
    bool IsGCellUsed(int gcellId) const;
    const DMD_CellDataList & GetCellDataList () const;
    const DMD_Gwids & GetGwidIds (int grpId) const;
    const std::string & GetAliases (int grpId) const;
    const UTL::StringS & GetWFCGroupName () const; // Return in WFCGroup name format
    // Scan Support
    const DMD_CellData * GetResolvedScanCell (int grpId) const;
    // Multi-aliases support
    const DMD_CellData * GetResolvedAliasGrpCell (int grpId) const;
    void clear ();
};

typedef std::vector<DMD_PerPinWFCGroupData *> DMD_PerPinWFCGroupDataList;

// multi-waveform support
typedef std::map<int, std::set<int> > DMD_PerAliasGrpIdCellListMap;
typedef std::map<int, bool> DMD_WFCIntToBoolMap; // false by default
typedef std::map<int, int> DMD_WFCTypeMap; // 0 by default

class DMD_PerPinData {
 private:
    DMD_PerPinData (); // not allowed
    DMD_PerPinWFCGroupDataList _wfcGroupDataList;
    std::vector <DMD_PerAliasGrpIdCellListMap> _aliasGrpCellList;
    std::vector <DMD_WFCIntToBoolMap> _aliasGrpHasSameOnOffTiming;
    std::vector <DMD_WFCIntToBoolMap> _aliasGrpHasMergedDriveOnDriveOffTiming;
    std::vector <DMD_WFCIntToBoolMap> _aliasGrpHasMergedDriveDataDriveOffTiming;
    std::vector <DMD_WFCTypeMap> _aliasGrpIOType;
    std::vector <DMD_WFCTypeMap> _aliasGrpFloatValidUsage;
    DMD_LTSASet _gwids;
public:
    // constructor/destructor
    DMD_PerPinData (int num_wfcGrp);
    ~DMD_PerPinData ();

    // indexed by the parent
    int GetNumGroups () const;
    DMD_PerPinWFCGroupData * AddWFCGroupData (int id);
    DMD_PerPinWFCGroupData * GetWFCGroupData (int id) const;
    void AddGwid (unsigned int gwid) { _gwids.insert (gwid); }
    const DMD_LTSASet & GetGwids () const { return _gwids; }
    void AddCellIdToAliasGroup (int wfcGrpIdx, int aliasGrpId, int cellId);
    const std::set <int> & GetAliasGroupCellIds (int wfcGrpIdx, int aliasGrpId);
    void SetAliasGrpMergedDriveOnDriveOffTiming (int wfcGrpIdx, int aliasGrpId);
    void SetAliasGrpMergedDriveDataDriveOffTiming (int wfcGrpIdx, int aliasGrpId);
    void SetAliasGrpIOType (int wfcGrpIdx, int aliasGrpId, DMD_WFAliasGroupCellType ioType);
    bool AliasGrpHasSameOnOffTiming (int wfcGrpIdx, int aliasGrpId);
    bool AliasGrpHasMergedDriveDataDriveOffTiming (int wfcGrpIdx, int aliasGrpId);
    DMD_WFAliasGroupCellType AliasGrpIOType (int wfcGrpIdx, int aliasGrpId);
    void ClearHSResolves ();
};

typedef std::vector<DMD_PeriodData *> DMD_PeriodList;
typedef std::vector<int> DMD_TGDataList;
typedef std::vector<int> DMD_WFCMasterPinList;
typedef std::vector<int> DMD_WFCLocalExprIdList;
typedef std::vector<UTL::StringS> DMD_WFCStringSVector;
typedef std::map<int, DMD_PerPinData *> DMD_PerPinDataMap;
typedef std::map<int, DMD_TGDataList> DMD_PerPinRamDataMap;
typedef std::pair <UTL_StateType, UTL::Expression> DMD_StateTypeExpressionPair;

// forward definition
class utl_IPinML;
class utl_PinSRec;

typedef std::vector<int> DMD_HwTypes;
typedef std::vector<DMD_HwTypes> DMD_PerPinHwTypes;
typedef std::vector<DMD_StateTypeExpressionPair> DMD_WfInfoList;

enum DMD_OMNI_TG_STATE { TG_NORM = 0x00, TG_SEPARATE_HC_LC = 0x01, TG_VALID = 0x02 };

#define DMD_OMNI_TG_FIELD 2

// One to One relationship with PatternSetup
class DMD_WFCompiler {
private:

    // Format constants
    #define FIELD_WIDTH_WFCELL          5
    #define FIELD_WIDTH_WFTREF          7
    #define FIELD_WIDTH_VIOLATION       9
    #define FIELD_WIDTH_PATTERN_GRP     13
    #define FIELD_WIDTH_PATTERN_LOC     16
    #define FIELD_WIDTH_ALIAS_GRP       6

    // Holds the maximum data field width in current data set
    int PatternLoc_Max_Width;
    int WFCell_Max_Width;
    int WFTRef_Max_Width;
    int Violation_Max_Width;
    int PatternGroup_Max_Width;
    int AliasGroup_Max_Width;


  // unique ID
    int _wfcId;
    UTL::StringS _name; // wfc name
    DMD_HwTypes _hwTypes;
    bool _has16MB;
    bool _hasDSPorScan;
    int _numWFCGroups;
    int _numPins; // largest pgid + 1
    bool _wfcResolved;
    bool _debugPrint;
    bool _hasSharedResources;
    int _PeriodMCLHandle;
    int _PinMCLHandle;
	intptr_t _driverId;
    
    class DMD_PerTGData {
    private:
        bool _sUsed;
        DMD_OMNI_TG_STATE _sState;
    public:
        DMD_PerTGData () {
            _sUsed = false;
            _sState = TG_NORM;
        }
        DMD_PerTGData (const DMD_PerTGData &ot) {
            _sUsed = ot._sUsed;
            _sState = ot._sState;
        }
        DMD_PerTGData & operator= (const DMD_PerTGData &rhs) {
            _sUsed = rhs._sUsed;
            _sState = rhs._sState;
            return *this;
        }
        ~DMD_PerTGData() {}
        void SetUsed(bool bUsage) { _sUsed = bUsage; }
        bool IsUsed() const { return _sUsed; }
        void SetTGState(DMD_OMNI_TG_STATE state) { _sState = state; }
        DMD_OMNI_TG_STATE GetTGState() const { return _sState; }
        void Reset() { _sUsed = false; _sState = TG_NORM; }
    };

    class DMD_PerPinTGData {
    private:
        unsigned int _hwValue;
        std::vector <DMD_PerTGData *> _tgData;
    public:
        DMD_PerPinTGData () {
            _tgData.resize (DMD_NUM_TGS, NULL);
            for (int idx = 0; idx < DMD_NUM_TGS; ++idx) {
                _tgData[idx] = new DMD_PerTGData ();
            }
            _hwValue = 0;
        }
        DMD_PerPinTGData (const DMD_PerPinTGData &ot) {
            for (int idx = 0; idx < DMD_NUM_TGS; ++idx) {
                _tgData[idx] = ot._tgData[idx];
            }
            _hwValue = ot._hwValue;
        }
        DMD_PerPinTGData & operator= (const DMD_PerPinTGData &rhs) {
            for (int idx = 0; idx < DMD_NUM_TGS; ++idx) {
                _tgData[idx] = rhs._tgData[idx];
            }
            _hwValue = rhs._hwValue;
            return *this;
        }
        ~DMD_PerPinTGData () {
            for (std::vector <DMD_PerTGData *>::iterator tgItr = _tgData.begin (); tgItr != _tgData.end (); ++tgItr) {
                if (*tgItr)
                    delete *tgItr;
            }
            _tgData.clear ();
        }
        void SetTGState (int idx, DMD_OMNI_TG_STATE state) {
            if ((idx >= 0) && (idx < DMD_NUM_TGS)) {
                _tgData[idx]->SetTGState (state);
                // pin tg mode
                _hwValue |= (state << (idx * DMD_OMNI_TG_FIELD));
            }
        }
        DMD_OMNI_TG_STATE GetTGState (int idx) const {
            if ((idx >= 0) && (idx < DMD_NUM_TGS)) {
                return _tgData[idx]->GetTGState ();
            }
            // otherwise
            return TG_NORM;
        }
        void SetTGUsed (int idx) {
            if ((idx >= 0) && (idx < DMD_NUM_TGS)) {
                _tgData[idx]->SetUsed (true);
            }
        }
        void ResetTGUsed (int idx) {
            if ((idx >= 0) && (idx < DMD_NUM_TGS)) {
                _tgData[idx]->SetUsed (false);
            }
        }
        bool IsTGUsed (int idx) {
            if ((idx >= 0) && (idx < DMD_NUM_TGS)) {
                return _tgData[idx]->IsUsed ();
            }
            // otherwise
            return false;
        }
        // pin tg setup value (first byte only - 2 bits for each tg: DCBA)
        unsigned int GetHwValue () const { return _hwValue; }
    };

  typedef std::vector <DMD_PerPinTGData *> DMD_PerPinTGSetup;

    DMD_PerPinTGSetup _perpinTGSetup;
    DMD_PerPinHwTypes _perpinHwType;
    DMD_PinModeMap _pinModes;
    DMD_PeriodList _perList;
    DMD_PerPinDataMap _perpinData;
    DMD_PerPinRamDataMap _perpinFsetData;
    UTL::PinML _caredPins;
    UTL::PinML _parentPins;
    DMD_TimingStoredState* _storedState;
    DMD_WFCStringSVector _wfcGroups;
    DMD_WFCMasterPinList _pgidToMasterPgid;
    DMD_WFCLocalExprIdList _localMasterExprIdList;
    DMD_WFCLocalExprIdList _localPMDriveExprIdList;
    DMD_WFCLocalExprIdList _localPMCompareExprIdList;
    DMD_WFCLocalExprIdList _localPMLoadExprIdList;
    int _localCarePinExprId;
    std::map <int, std::set <int> > _captureInfo;
    std::map <int, int> _localBaseExprMap;
    UTLDigitalSlice _digSlice;
    // default/copy constructors not allowed
    DMD_WFCompiler ();
    DMD_WFCompiler (const DMD_WFCompiler &);

    // internal routines
    void ClearPinModes ();
    void ClearResolvedData (UTLWFCompilerSupport &parent);
    void SetResolved ();
    void ValidateAllPins (UTLWFCompilerSupport &parent);
    bool IsWFCResolved () const;
    bool IsValidPin (int pinIdx) const;
    bool IsDrivePin (int pinIdx) const;
    bool IsMasterPin (int pinIdx) const;
    bool MasterPinsResolved () const;
    int GetMasterPin (int pinIdx) const;
    int GetMasterPinLocalExprId (int pinIdx) const;
    void CalculateMasterPin (UTLWFCompilerSupport &parent, DMD_WFCMasterPinList &masterList, std::vector <bool> &hasSlaves);
    DMD_FmtMuxData * StateTypeToMuxData (UTL_StateType type) const;
    DMD_FmtMuxData * StateTypeToMuxData (UTL_StateType type, bool isMultiWaveform) const;
    DMD_FmtMuxData * StateTypeToMuxData (UTL_StateType type, bool isMultiWaveform, bool isMergedDataOnOff) const;
    DMD_FmtMuxData * StateTypeToMuxData (UTL_StateType type, bool isMultiWaveform, UTL_StateType openType, int aliasData) const;
    DMD_FmtMuxData * StateTypeToMuxData (UTL_StateType type, bool isMultiWaveform, UTL_StateType openType, int aliasData, bool isMergedDataOnOff) const;
    DMD_PeriodData * GetPeriodData (int id);
    unsigned char GetPortData (int pData, DMD_WFCellType cDir);
    unsigned char GetPortDataForMode1 (int pData, DMD_WFCellType cDir, int numDataBits);
    int GetWFCGroupId (const UTL::StringS & wfcGrpName) const;
    int GetAvailableCompareGenerator (int pinIdx, bool isValid);
    int GetAvailableDriveGenerator (int pinIdx);
    int GetMode1TGAssignment (int pinIdx, UTL_StateType evt);
    int GetMode1TGAssignment (int pinIdx, UTL_StateType evt, UTL_StateType previousEvt, int aliasData);
    void GetUnusedGeneratorIndexes (int pinIdx, std::vector <int> &unUsed);
    void ResetCompareGeneratorUsage (int pinIdx);
    bool GetPinCompilerInfo (UTLWFCompilerSupport &parent, const utl_PinSRec &pin, const DMD_PerPinData &pinData, std::ostringstream &headerStr, std::ostringstream &detailStr, bool isHeaderNeeded, bool isTimingValidate);
    const DMD_CellData * GetCellData (int pinIdx, int cellId) const;
    int GetLocalExprHandle (UTLWFCompilerSupport &parent, const UTL::Expression &expr, int wfHandle, int edgeIdx, UTL_TableWFType wfType);
    int GetAliasNumDataBits (UTLWFCompilerSupport &parent, int pinIdx, char alias);
    bool isValidEvent (UTL_StateType event, UTL_StateType previousEvent, int aliasData);
    DMD_WFAliasDataUsageEventType getAliasDataEvent (int aliasData);
    DMD_WFReservedTgType GetReservedTgSummary (int pinIdx);
    bool ProcessAllCompareEvents (UTLWFCompilerSupport &parent, const UTLCCellSupport &ccell, int pinIdx, int aliasData, DMD_CellData * cellData, bool mergedOnOffEdge, bool deferDrvEvents);
    bool ProcessAllDriveEvents (UTLWFCompilerSupport &parent, const UTLCCellSupport &ccell, int pinIdx, DMD_CellData * cellData, bool mergedDriveDataDriveOffEdge, DMD_WFAliasGroupCellType ioType);

    // master private functions
    bool ResolveValidation (UTLWFCompilerSupport &parent);
    bool ValidateLowSpeed (UTLWFCompilerSupport &parent);
    bool MasterPinTransfer (UTLWFCompilerSupport &parent);
    bool ResolveLowSpeed (UTLWFCompilerSupport &parent);
    bool ResolvePeriods (UTLWFCompilerSupport &parent);
    bool ReduceHighSpeed (UTLWFCompilerSupport &parent);
    bool GeneratePeriodMCL (UTLWFCompilerSupport &parent);
    bool Execute (UTLWFCompilerSupport &parent);
    bool FastLoad (UTLWFCompilerSupport &parent);
    bool StaticLoad (UTLWFCompilerSupport &parent);
    bool EnableCarePins (UTLWFCompilerSupport &parent);
    bool GetCompilerInfo (UTLWFCompilerSupport &parent, int pgid);
    bool TimingValidate (UTLWFCompilerSupport &parent);
    bool DebugDump (UTLWFCompilerSupport &parent);

public:
    // constructor/destructor
    DMD_WFCompiler (int wfcId, const UTL::StringS &name, DMD_HwTypes hwtype, bool has16MB, bool dFlag);
    virtual ~DMD_WFCompiler ();

    // external interfaces
    int GetId() const { return _wfcId; }
    const UTL::StringS & GetName() const { return _name; }
    int GetFirstHwType() const;
   void ProcessEvent(const UTL_WFC_EXEC_EVENTS &evt, UTLWFCompilerSupport &parent, int pgid = 0);
    PatternGroupLookup & GetPatternGroupLookup(int cpgid);
    bool hasSharedResources() const;

    // Get the set of DPIN Timesets for a specified Alias within a specified WFTRef on a specified Pin group.
    // This will return a timeset (0-255) or set identifier per pin per site.
    const UTL::IntM1D GetTimesets (const utl_IPinML & pins, const UTL::StringS &tsName, char alias) const;

    // Get timing info given an ipinml, a unique id, and a tg index
    void GetTimingInfo (const utl_IPinML & pins, int uniqueId, int tgIdx, UTL::StringS & info);

    // Get period info given a unique id
    void GetPeriodInfo (int uniqueId, UTL::StringS & info);

    // Waveform Capture Support Interfaces
    // Get the period value
    UTL::FloatM GetPeriodValue (unsigned int tsIdx) const;
    // Get the capture edge for passed in  tsetFset  set. The output fsetEdge
    // stores the edge for each fset. tsetEdge stores the edge for each tset.
    bool GetCaptureEdge (csc::UINT32 pinIdx,
                         std::set <std::pair <csc::UINT32, csc::UINT32> > &tsetFset,
                         std::map <csc::UINT32, signed int> & fsetEdges,
                         std::map <csc::UINT32, signed int> &tsetEdges);
    // Set the format to passed in format.(compare Hi/Lo).
    void SetCaptureFormat (unsigned int pinIdx, unsigned int fset, unsigned int edge, csc::keEvent edgeEvent);
    // move Timing edge
    void SetCaptureTiming (unsigned int pinIdx, unsigned int tset, unsigned int edge, double value);
    // restore the timing image for passed tset, fset.
    void RestoreTiming ();

    // Fail Processing Support Interface
    void GetPinEventType (unsigned int fmtIdx, unsigned int pinIdx, std::vector <UTL_StateType> &events);

    // return the  cell direction for the specified pgid (pin) which has the gcellids
    DMD_WFCellType GetPinDirection (int pin, std::vector <int>& gcellids) const;

    // PatternExec Support Interface
    const UTL::PinML GetPins () const;
    bool UsesScanCompression() const;
};

// WFCompiler map indexed by unique IDs
typedef std::vector<DMD_WFCompiler *> DMD_WFCMap;
typedef std::vector<DMD_WaveShapes *> DMD_WFLib;
typedef std::vector<PatternGroupLookup *> DMD_LookupTable;

class DMD_WFCManager {
private:
    static DMD_WFCManager * _instance;
    bool _translationTblCreated;
    DMD_WFLib _wfLib;
    DMD_WFCMap _wfcMap;
    DMD_HwTypes _hwTypes;
    bool _has16MB;
    bool _debugPrint;
    DMD_LookupTable _lookupTable;

    // each section of concurrent test is going to have an object of this class, WFCManagerConcurrentCache
    class WFCManagerConcurrentCache {
    public:
        WFCManagerConcurrentCache ();
        void init ();

        int _activeWFCId;
        UTL::PinML _syncedPins;
        UTL::Sites _syncedSites;
    };

    // data members for DMD_WFCManager class that need to have per section value for concurrent test
    std::vector <WFCManagerConcurrentCache *> _perSectionCache;

    WFCManagerConcurrentCache * perSectionCache (void);

    // create new WFC if there isn't one
    DMD_WFCompiler * getWFCompiler (UTLWFCompilerSupport &parent);

    friend class DMD_PatternExec;
    friend class DMD_ScanSupport;

protected:
    DMD_WFCManager ();

public:
    // destructor
    ~DMD_WFCManager ();

    // returns an instance
    static DMD_WFCManager * Instance ();
    DMD_WFCompiler * getWFCompiler (int wfcId);
    void Config (bool has16MB, int Dpin16MBType, bool has32MB, int Dpin32MBType, bool has64MB, int Dpin64MBType);
    const DMD_HwTypes & GetHwTypes () const;
    bool IsTranslationTableCreated () const { return _translationTblCreated; }
    // external interface
    void ProcessEvent (const UTL_WFC_EXEC_EVENTS & evt, UTLWFCompilerSupport &parent, int pgid = 0);
    // preload event
    void CreateTranslationTable ();
    const DMD_WaveShapes & GetTranslationTable (UTL_TableWFType wftype) const;
    PatternGroupLookup & GetPatternGroupLookup (int cpgid);
    // tool interfaces
    DMD_WFCompiler * GetActiveWFCompiler ();
    // PatternExec Support Interface
    void SyncToActiveSites ();
    void eot ();
    void StartOfCTestGroup ();
    bool UsesScanCompression();
};

#endif // DMD_WFCOMPILER_H
