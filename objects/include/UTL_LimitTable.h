////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/limit_table/UTL_LimitTable.cpp
//
////////////////////////////////////////////////////////////////////////////////
#ifndef UTL_LIMITTABLE_H
#define UTL_LIMITTABLE_H

#include <vector>
#include <set>
#include "TestProg.hxx"
#include "UTL_ToolCellMatrix.h"
#include <bitset>

//-----------------------------------------------------------------------------
class UTL_LimitTable;
typedef BaseSymbolShmP<UTL_LimitTable>       UTL_LimitTablePtr;

class UTL_LimitStruct;
typedef BaseSharedShmP<UTL_LimitStruct>      UTL_LimitStructPtr;
typedef BaseSharedShm1D<UTL_LimitStruct>     UTL_LimitStructArray;

class LimitTableFileHeader;
typedef BaseSharedShmP<LimitTableFileHeader> LimitTableFileHeaderPtr;

class LimitTableGroup;
typedef BaseSharedShm1D<LimitTableGroup>     LimitTableGroupArray;

class LimitSet;
typedef BaseSharedShmP<LimitSet>             LimitSetPtr;
typedef BaseSharedShm1D<LimitSet>            LimitSetArray;

class UTL_LimitStructBaseSymbol;

//-----------------------------------------------------------------------------
class LimitTableFileHeader : public BaseSharedObject
{
public:
  enum BinPriority { SoftBin, ExecutionOrder, Undefined };

  LimitTableFileHeader(const UTL_LimitTable &parent);
  LimitTableFileHeader(const LimitTableFileHeader &fileHeader, const UTL_LimitTable &parent);
  ~LimitTableFileHeader();

  const UTL_LimitTable *GetParent() const             { return _parent.dref(); }
  const char           *GetName() const               { return _name.GetString(); }
  const char           *GetLimitType() const          { return _limitType.GetString(); }
  const char           *GetRevision() const           { return _revision.GetString(); }
  const char           *GetDate() const               { return _date.GetString(); }
  const char           *GetComment() const            { return _comment.GetString(); }

  bool                  GetQAEnable() const           { return _qaEnable; }
  EVO_SubFlow          *GetQASubFlow() const          { return _qaSubFlow.dref(); }
  EVO_Bin              *GetQABin() const              { return _qaBin.dref(); }
  EVO_Bin              *GetQASampleBin() const        { return _qaSampleBin.dref(); }
  int                   GetQAStartAfter() const       { return _qaStartAfter; }
  int                   GetQAInterval() const         { return _qaInterval; }
  int                   GetQAStopAfter() const        { return _qaStopAfter; }
  int                   GetQARetestCount() const      { return _qaRetestCount; }
  bool                  GetQAKeepProductionPassBin() const { return _qaKeepProdPassBin; }
  bool                  GetQALimitsRequired() const   { return _qaLimitsRequired; }
  bool                  GetQASampleAllSites() const   { return _qaSampleAllSites; }
  bool                  GetDowngradingEnable() const  { return _downgradingEnable; }
  bool                  GetSkippingEnable() const     { return _skippingEnable; }
  bool                  GetSamplingEnable() const     { return _samplingEnable; }
  bool                  GetImprovedScaling() const    { return _improvedLimitScaling; }
  BinPriority           GetBinPriority() const        { return _binPriority; }

  void SetName(const char *name);
  void SetLimitType(const char *type);
  void SetRevision(const char *revision);
  void SetDate(const char *date);
  void SetComment(const char *comment);

  void SetQAEnable(bool enable);
  void SetQASubFlow(EVO_SubFlow *flow);
  void SetQABin(EVO_Bin *bin);
  void SetQASampleBin(EVO_Bin *bin);
  void SetQAStartAfter(int num);
  void SetQAInterval(int num);
  void SetQAStopAfter(int num);
  void SetQARetestCount(int num);
  void SetQAKeepProductionPassBin(bool keep);
  void SetQALimitsRequired(bool required);
  void SetQASampleAllSites(bool set);
  void SetDowngradingEnable(bool enable);
  void SetSkippingEnable(bool enable);
  void SetSamplingEnable(bool enable);
  void SetImprovedScaling(bool enable);
  void SetBinPriority(BinPriority priority);

  bool UpdateObject(const BaseSymbol *oldObj, const BaseSymbol *newObj);
  void DebugDump(FILE *file, unsigned int indent) const;
  void Save(FILE *file, int indent, int improve_level = -1) const;

  static const char *GetBinPriorityStr(BinPriority priority);

private:
  // disallow implicit methods
  LimitTableFileHeader();
  LimitTableFileHeader(const LimitTableFileHeader &);
  LimitTableFileHeader &operator=(const LimitTableFileHeader &);

  UTL_LimitTablePtr _parent;
  sm_chrptr         _name;
  sm_chrptr         _limitType;
  sm_chrptr         _revision;
  sm_chrptr         _date;
  sm_chrptr         _comment;

  bool              _qaEnable;
  EVO_SubFlowPtr    _qaSubFlow;
  EVO_BinPtr        _qaBin;
  EVO_BinPtr        _qaSampleBin;
  int               _qaStartAfter;
  int               _qaInterval;
  int               _qaStopAfter;
  int               _qaRetestCount;
  bool              _qaKeepProdPassBin;
  bool              _qaLimitsRequired;
  bool              _qaSampleAllSites;
  bool              _downgradingEnable;
  bool              _skippingEnable;
  bool              _samplingEnable;
  bool              _improvedLimitScaling;
  BinPriority       _binPriority;
};

//-----------------------------------------------------------------------------
class LimitTableGroup : public BaseSharedObject
{
public:
  LimitTableGroup(const UTL_LimitTable &parent, const char *name);
  LimitTableGroup(const LimitTableGroup &group, const UTL_LimitTable &parent);
  ~LimitTableGroup();

  const UTL_LimitTable *GetParent() const    { return _parent.dref(); }
  const char           *GetName() const      { return _name.GetString(); }
  int                   GetNumLimits() const { return _limitIndices.LargestDefined() + 1; }
  bool                  IsOpen() const       { return _open; }

  int GetLimitId(int index) const;
  UTL_LimitStruct *GetLimit(int index) const;

  bool SetName(const char *name, int grp = -1, int row = -1);
  void AddLimit(int limitId);
  void InsertLimit(int limitId, int index);
  void DeleteLimit(int index);
  void DeleteLimit(int index, int cnt);
  bool SetOpen(bool open);

private:
  // disallow implicit methods
  LimitTableGroup();
  LimitTableGroup(const LimitTableGroup &);
  LimitTableGroup &operator=(const LimitTableGroup &);

  UTL_LimitTablePtr _parent;
  sm_chrptr         _name;
  IntArray          _limitIndices; // index to _limits created in LimitTable

  bool              _open; // for GUI
};

//-----------------------------------------------------------------------------
class LimitSet : public BaseSharedObject
{
public:
  LimitSet(const UTL_LimitStruct &parent, int setIdx = -1);
  LimitSet(const LimitSet &set, const UTL_LimitStruct &parent);
  ~LimitSet();

  const UTL_LimitStruct *GetParent() const    { return _parent.dref(); }
  Expr                  *GetLowLimit() const  { return _lowLimit.dref(); }
  Expr                  *GetHighLimit() const { return _highLimit.dref(); }
  EVO_Bin               *GetBin() const       { return _bin.dref(); }

  Expr *AllocLowLimitExpr(Expr *src = 0);
  Expr *AllocHighLimitExpr(Expr *src = 0);
  void SetBin(EVO_Bin *bin);
  void Copy(const LimitSet &set);

  bool UpdateObject(const BaseSymbol *oldObj, const BaseSymbol *newObj);
  void DebugDump(FILE *file, unsigned int indent) const;

private:
  // disallow implicit methods
  LimitSet(const LimitSet &);
  LimitSet &operator=(const LimitSet &);

  bool QALimitSet() const { return _setIndex < 0; }

  UTL_LimitStructPtr _parent;
  int                _setIndex; // -1 if QA limit set
  ExprPtr            _lowLimit;
  ExprPtr            _highLimit;
  EVO_BinPtr         _bin;
};

//-----------------------------------------------------------------------------
class UTL_LimitStruct : public BaseSharedObject
{
public:
  enum IncrementType { NoInc, IncByTestNum, IncByLimitStruct };
  enum ColumnType    { TestNum, Name, LowLimit, HighLimit, FailBin,
                       Units, DlogText, SimValue, IncrementBy, ArrayEnd,
                       MaxDefaultCol, // upto here is default cols for tool
                       QALowLimit = MaxDefaultCol, QAHighLimit, QABin,
                       SkipEnable, SampleEnable, SampleStartAfter, SampleInterval,
                       MaxToolCol,    // upto here is used in CellMatrix for tool
                       LowGuardBand = MaxToolCol, HighGuardBand, Privacy, MaxColType };

  UTL_LimitStruct(const UTL_LimitTable &parent);
  UTL_LimitStruct(const UTL_LimitStruct &limit, const UTL_LimitTable &parent);
  ~UTL_LimitStruct();

  const UTL_LimitTable *GetParent() const         { return _parent.dref(); }
  int                   GetTestNumber() const     { return _testNumber; }
  const char           *GetName() const           { return _name.GetString(); }
  Expr                 *GetTestResult() const     { return _testResult.dref(); }
  
  Expr                 *GetLowLimit(int setIdx, bool qaLimits = false) const;
  Expr                 *GetHighLimit(int setIdx, bool qaLimits = false) const;
  Expr                 *GetSimValue() const;
  const char           *GetDlogText() const;
  EVO_Bin              *GetFailBin(int setIdx, bool qaLimits = false) const;
  const char           *GetUnits() const;
  IncrementType         GetIncrement() const;
  bool                  GetArrayEnd() const;
  const FloatArray     *GetLowGuardBand() const;
  const FloatArray     *GetHighGuardBand() const;

  Expr                 *GetQALowLimit() const  { return GetLowLimit(-1, true); }
  Expr                 *GetQAHighLimit() const { return GetHighLimit(-1, true); }
  EVO_Bin              *GetQABin() const       { return GetFailBin(-1, true); }

  bool                  GetSkippingEnable() const;
  // See comment on _skipping for difference between this and skipping enable
  bool                  GetSkipping() const { return _skipping; }
  bool                  GetSamplingEnable() const;
  int                   GetSamplingStartAfter() const;
  int                   GetSamplingInterval() const;
  stgcore::Privacy      GetUserPrivacy() const;
  stgcore::Privacy      GetDerivedPrivacy() const;
  int                      GetNumDerivedPrivacyTrail() const;
  std::vector<const char*> GetDerivedPrivacyTrail() const;

  void SetTestNumber(int num, bool checkDuplicate = true, int grp = -1, int row = -1);
  void SetName(const char *name, int grp = -1, int row = -1, bool checkDuplicate = true);
  void SetLowLimit(const char *str, int setIdx, int grp = -1, int row = -1);
  void SetHighLimit(const char *str, int setIdx, int grp = -1, int row = -1);
  void SetSimValue(const char *str, int grp = -1, int row = -1);
  void SetUnits(const char *units, int grp = -1, int row = -1);
  void SetDlogText(const char *text, int grp = -1, int row = -1);
  void SetFailBin(EVO_Bin *bin, int setIdx, int grp = -1, int row = -1);
  bool SetFailBin(const char *name, int setIdx, int grp = -1, int row = -1);
  void SetIncrement(IncrementType inc, int grp = -1, int row = -1);
  void SetArrayEnd(bool end, int grp = -1, int row = -1);
  void SetTestResult(const char *str);

  Expr *AllocLowLimitExpr(int setIdx, Expr *src = 0);
  Expr *AllocHighLimitExpr(int setIdx, Expr *src = 0);
  Expr *AllocSimValueExpr(Expr *src = 0);

  void SetQALowLimit(const char *str, int grp = -1, int row = -1);
  void SetQAHighLimit(const char *str, int grp = -1, int row = -1);
  void SetQABin(EVO_Bin *bin, int grp = -1, int row = -1);
  bool SetQABin(const char *name, int grp = -1, int row = -1);
  Expr *AllocQALowLimitExpr(Expr *src = 0);
  Expr *AllocQAHighLimitExpr(Expr *src = 0);

  void SetSkippingEnable(bool enable, int grp = -1, int row = -1);
  void SetSkipping(bool enable) { _skipping = enable; }
  void SetSamplingEnable(bool enable, int grp = -1, int row = -1);
  void SetSamplingStartAfter(int num, int grp = -1, int row = -1);
  void SetSamplingInterval(int num, int grp = -1, int row = -1);
  void SetUserPrivacy(stgcore::Privacy privacy);
  void SetDerivedPrivacy(stgcore::Privacy privacy);
  bool Activated();
  void ResetCounter();
  void DecrementCounter(size_t total);
  void SetTestFail(bool value);

  const char *GetUnitsInternal() const       { return _units.GetString(); }
  bool        ByObjAccess() const            { return _byObjAccess; }
  void        SetByObjAccess(bool set)       { _byObjAccess = set; }

  const char *GetLowLimitStr(ev_ExprDisplayMode dispMode, int setIdx = 0) const;
  const char *GetHighLimitStr(ev_ExprDisplayMode dispMode, int setIdx = 0) const;
  const char *GetSimValueStr(ev_ExprDisplayMode dispMode) const;
  const char *GetQALowLimitStr(ev_ExprDisplayMode dispMode) const;
  const char *GetQAHighLimitStr(ev_ExprDisplayMode dispMode) const;

  bool ValidTypeForCSV() const;
  bool IsDefault() const;

  bool UpdateObject(const BaseSymbol *oldObj, const BaseSymbol *newObj);
  void DebugDump(FILE *file, unsigned int indent) const;
  void Save(FILE *file, int indent, bool isDefault = false) const;
  void SaveLimitSet(FILE *file, int indent,
                    const Expr *low, const Expr *high, const EVO_Bin *bin) const;

  static const char *GetIncStr(IncrementType inc);

  // for object access support
  int  GetNumberOfLimitSets() const;
  void Copy(const UTL_LimitStruct &limit, bool dflt);
  static std::string MakeBaseSymbolName(int testNum);
  static int         ConvToTestNum(const char *name);

  void SetTestFailPerSite(const UTL::SITE &site);
  void ResetPerSiteFails();

  // set only from csv file
  void SetLowGuardBand(const std::vector<double> &val);
  void SetHighGuardBand(const std::vector<double> &val);
  int         GetNumLowGB() const          { return _lowGuardBand.LargestDefined() + 1; }
  int         GetNumHighGB() const         { return _highGuardBand.LargestDefined() + 1; }
  const FloatArray *GetLowGBPtr() const    { return GetNumLowGB()  > 0 ? &_lowGuardBand  : 0; }
  const FloatArray *GetHighGBPtr() const   { return GetNumHighGB() > 0 ? &_highGuardBand : 0; }

private:
  // disallow implicit methods
  UTL_LimitStruct();
  UTL_LimitStruct &operator=(const UTL_LimitStruct &);

  friend class LimitCSVFile;
  friend class LimitSet;

  Expr *AllocTestResultExpr(Expr *src = 0);
  Expr *AllocExpr(Expr *src, const char *str, bool nameTheExpr = false, const char *alias = 0);
  void RenameExprs(bool renameTestNum);
  void UpdateExprName(Expr *expr, const char *typeName, bool renameTestNum, int setIdx = -1);
  void ChangeExpr(Expr *expr, const char *str, int grp = -1, int row = -1);
  bool ValidValue(const char *str, ColumnType type, int setIdx = -1) const;

  const char *GetLimitStr(const Expr *expr, ev_ExprDisplayMode dispMode,
                          const FloatArray *gb = 0, bool subtract = false) const;
  const char *ShowMultiValue(const Expr &expr, const FloatArray *gb, bool subtract) const;
  const char *ShowMultiRange(const Expr &expr, const FloatArray *gb, bool subtract) const;
  const char *GetValueStr(const Expr &expr, const FloatArray *gb, bool subtract,
                          ev_SiteNumber site = 0) const;

  void AddToActiveList(int num) const;
  void AddToActiveList(const char *name) const;
  void RemoveFromActiveList(int num) const;
  void RemoveFromActiveList(const char *name, UTL_LimitStructBaseSymbol *obj = 0) const;
  void UpdateActiveList(int oldNum, int newNum);
  void UpdateActiveList(const char *oldName, const char *newName);

  Expr       *GetLowLimitInternal(int setIdx) const;
  Expr       *GetHighLimitInternal(int setIdx) const;
  Expr       *GetSimValueInternal() const  { return _simValue.dref(); }
  const char *GetDlogTextInternal() const  { return _dlogText.GetString(); }
  EVO_Bin    *GetFailBinInternal(int setIdx) const;
  bool        GetArrayEndInternal() const  { return _arrayEnd; }
  IncrementType GetIncrementInternal() const { return _inc; }

  bool IsEnabled(ColumnType type, int setIdx = -1, bool err = false) const;
  bool IsEnabled(ColumnType type, bool err) const { return IsEnabled(type, -1, err); }

  int       GetNumLimitSets() const { return _limitSets.LargestDefined() + 1; }
  int       GetMaxNumLimitSets() const;
  LimitSet *GetLimitSet(int setIdx) const;
  LimitSet *AddLimitSet(int setIdx);
  bool      ValidTypeForCSV(Expr *expr) const;

  LimitSet *GetQALimitSet() const { return _qaLimitSet.dref(); }
  LimitSet *AddQALimitSet();
  Expr     *GetQALowLimitInternal() const;
  Expr     *GetQAHighLimitInternal() const;
  EVO_Bin  *GetQABinInternal() const;

  bool      GetSkippingEnableInternal() const     { return _skippingEnable; }
  bool      GetSamplingEnableInternal() const     { return _samplingEnable; }
  int       GetSamplingStartAfterInternal() const { return _samplingStartAfter; }
  int       GetSamplingIntervalInternal() const   { return _samplingInterval; }

  bool      IsSamplingEnabled() const { return _samplingEnable &&
                                               _samplingStartAfter >= 0 &&
                                               _samplingInterval > 0; }
  void      CheckPerSiteFail();

  UTL_LimitTablePtr _parent;
  int               _testNumber; // mandatory field
  sm_chrptr         _name;
  ExprPtr           _simValue;
  sm_chrptr         _units;
  sm_chrptr         _dlogText;
  IncrementType     _inc;
  bool              _arrayEnd;
  ExprPtr           _testResult;
  FloatArray        _lowGuardBand;
  FloatArray        _highGuardBand;
  LimitSetArray     _limitSets;
  LimitSetPtr       _qaLimitSet;
  // Skipping Enable means that skipping can happen on this limit struct
  bool              _skippingEnable;
  // Skipping means that skipping IS happening on this limit struct
  bool              _skipping;
  bool              _samplingEnable;
  bool              _testFail;
  int               _samplingStartAfter;
  int               _samplingInterval;
  int               _skipIntervalCounter;
  // _skipSamplingCounter is set equal to the start after on counter reset
  // It is decremented when the counters are decremented
  // Once it hits 0, sampling will begin
  int               _skipSamplingCounter;

  bool              _byObjAccess; // created by object access
  std::bitset<UTL::MAX_SUPPORTED_SITES> _testFailPerSite;  // bit set to 1 if site failed.

  enum ActivatedFlag
  {
    UNINITIALIZED, ACTIVATED, DEACTIVATED
  };
  ActivatedFlag     _activatedFlag;
  stgcore::Privacy _userPrivacy;
  stgcore::Privacy _derivedPrivacy;
};

//-----------------------------------------------------------------------------
class UTL_LimitTable : public BaseSymbol
{
public:
  enum UIEvent         { STRUCTURE_CHANGED, VALUE_CHANGED, TABLE_VALUE_CHANGED,
                         RELOAD_STARTED, RELOAD_COMPLETED, RELOAD_PROGRESS,
                         OPEN_STATE_CHANGED };
  enum GuardBandOption { Off, NotApplied, Applied, NumGBOptions };

  UTL_LimitTable();
  UTL_LimitTable(const char *name);
  UTL_LimitTable(const UTL_LimitTable &limitTable);

  Expr                 *GetCSVFile() const         { return _csvFile.dref(); }
  GuardBandOption       GetGuardBandOption() const { return _GBSetting; }
  UTL_LimitStruct      *GetLimitDefault() const    { return _limitDefault.dref(); }
  int                   GetNumLimits() const       { return _limits.LargestDefined() + 1; }
  int                   GetNumGroups() const       { return _groups.LargestDefined() + 1; }
  LimitTableFileHeader *GetFileHeader() const      { return _fileHeader.dref(); }
  bool                  GetActiveState() const     { return _activeState; }

  std::string      GetCSVFileName(bool fullpath = false) const;
  UTL_LimitStruct *GetLimit(int testNumber) const;
  UTL_LimitStruct *GetLimit(const char *name) const;
  UTL_LimitStruct *GetLimit(int grpIdx, int index) const;
  int              GetNumLimits(int grpIdx) const;
  const char      *GetGroupName(int grpIdx) const;

  void SetCSVFile(const char *str, bool relative = true);
  void SetGuardBandOption(GuardBandOption option);
  
  // grpIdx = -1: add to the last group
  // index  = -1: add to the last entry of the group
  UTL_LimitStruct *AddLimit(int grpIdx = -1, int index = -1, bool byObjAccess = false);

  bool             DeleteLimit(int grpIdx, int index);
  LimitTableGroup *AddGroup(const char *name);

  UTL_LimitStruct      *AddLimitDefault(const UTL_LimitStruct *limit = 0);
  LimitTableFileHeader *AddFileHeader(const LimitTableFileHeader *header = 0);
  void                  DeleteLimitDefault();
  void                  DeleteFileHeader();

  bool LoadCSVFile();
  bool SaveCSVFile(const char *filename = 0);

  Expr *AllocCSVFileExpr(Expr *src = 0);
  void InitTestResult();
  void UpdatePath(const char *path, const char *file);
  void ClearTestNumberCache()
  {
    EV_CURTP->BumpTestNumberCacheTransactionCount();
  }
  void NotifyChange(UIEvent event = VALUE_CHANGED);
  void NotifyChange(int grp, int row);
  void NotifyProgress(int val)
  {
    Notify(EV_INTERTOOL, RELOAD_PROGRESS, val);
  }
  bool GuardBandApplied() const { return _GBSetting == Applied; }

  const ByteArray &GetEnable() const { return _enable; }
  bool IsColumnEnabled(UTL_LimitStruct::ColumnType type, int setIdx = -1) const;
  void EnableColumn(UTL_LimitStruct::ColumnType type, int setIdx = -1);
  void DisableColumn(UTL_LimitStruct::ColumnType type, int setIdx = -1);
  int  GetColTypeOffset(UTL_LimitStruct::ColumnType type, int setIdx) const;
  bool IsPrivacyColumnEnabled() const;

  int  GetMaxNumLimitSets() const { return _maxNumLimitSets; }
  void CheckAndThrowUnsupportedMIUFeatures() const;


  bool         GetQAEnable() const;
  EVO_SubFlow *GetQASubFlow() const;
  EVO_Bin     *GetQADefaultBin() const;
  EVO_Bin     *GetQASampleBin() const;
  int          GetQAStartAfter() const;
  int          GetQAInterval() const;
  int          GetQAStopAfter() const;
  unsigned     GetQARetestCount() const;
  void         SetQARetestCount(unsigned count);
  bool         GetQAKeepProductionPassBin() const;
  bool         GetQALimitsRequired() const;
  bool         GetDowngradingEnable() const;
  bool         IsBinPrioritySoftBin() const;
  int          GetLimitScaleLevel() const;
  void         SetOriginalObject(bool is_orig);

  //// for GUI support:
  //// # of columns is fixed and for each group the 1st row is the group name
  //// in the 1st column and the 2nd row is column titles
  //// groupIdx = -1 represents default limit struct

  bool             IsOpen(int groupIdx) const;
  void             Open(int groupIdx);
  void             Close(int groupIdx);

  int              GetMaxNumCellCols() const;
  int              GetNumCellRows(int groupIdx) const;

  UTL_ToolCellData GetCellData(int groupIdx, int row, int col);
  bool             SetCellValue(int groupIdx, int row, int col, const char *newValue);

  bool             GetCellRow(int testNumber, int &groupIdx, int &row) const;
  bool             GetCellRow(const char *name, int &groupIdx, int &row) const;
  int              GetCellRowIndex(int groupIdx, int row) const;

  int              InsertCellRow(int groupIdx, int row);
  int              AppendCellRow(int groupIdx);
  bool             DeleteCellRow(int groupIdx, int row);

  int              InsertGroup(int groupIdx, const char *name);
  int              AppendGroup(const char *name);
  bool             DeleteGroup(int groupIdx);
  int              StartNewGroup(int groupIdx, int startRow, const char *name);

  void             GetGuardBandOptions(ConstCharPtrArray &options) const;
  int              GetSelectedGuardBandOption() const;
  void             SetGuardBandOption(int option);

  typedef std::vector< std::pair<const char *, std::string> > FileHeaderValues;
  void             GetFileHeader(FileHeaderValues &values) const;
  void             SetFileHeader(FileHeaderValues &values);

  typedef std::set<int> TestNumbers;
  void             GetUniqueTestNumbers(TestNumbers &numbers) const;

  struct strcompare {
    bool operator() (const char *lhs, const char *rhs) const { return strcmp(lhs, rhs) < 0; }
  };
  typedef std::set<const char *, strcompare> LimitNames;
  void             GetUniqueLimitNames(LimitNames &names) const;

  int              GetNumRedundantTestNums() const; // # of rows of redundant test num

  typedef std::vector<const char *> IncByTypes;
  void             GetIncByTypes(IncByTypes &types) const;

  typedef std::vector<const char *> BinPriorities;
  BinPriorities    GetBinPriorities() const;

  typedef std::vector<const char *> Bins;
  Bins             GetBins(bool passBin) const;

  bool             AddLimitSet();     // add low/high/bin cols after max set idx col
  void             AddQALimitSet();   // add QA low/high/bin cols after max set idx col
  void             AddSkippingCol();  // add skipping enable col
  void             AddSamplingCols(); // add sampling enable/startafter/interval cols
  bool             HasQALimitSet() const;
  bool             HasSkippingCol() const;
  bool             HasSamplingCols() const;

  void             ResetCounter();    // Reset IntervalCounter in LimitStructs
  void             DecrementCounts(size_t total); // Decrement the LTE IntervalCounter in children LimitStructs
  bool             IsSamplingEnabled() const; // Checks header for sampling enabled flag
  bool             IsSkippingEnabled() const; // Checks header for skipping enabled flag

  void             ResetPerSiteFails();

  //// for object access support
  //// "index" is when indexed by groups as user specified
  //// "id" is index to the limit array _limits

  bool SetCSVFileName(const char *filename, bool &invalidFile);
  int  GetNumGroups(const char *grpName) const; // return # of groups of grpName
  int  GetNumValidLimits() const;               // return # of limits not deleted
  bool Active() const;
  int  GetLimitIndex(int id) const;
  UTL_LimitStruct *AddLimit(int &index, const char *grpName, int grpNum);
  UTL_LimitStruct *GetLimitAndId(int testNumber, int &id) const;
  UTL_LimitStruct *GetLimitAndId(const char *name, int &id) const;
  UTL_LimitStruct *GetLimitAndIdByIndex(int index, int &id) const;
  UTL_LimitStruct *GetLimitById(int id) const;

  //// for utest tooltip support
  static UTL_LimitStruct *GetLimitStruct(const BaseSymbol *obj);

  //// for unit test
  static const char               **GetCellLabels();
  static const UTL_StaticCellInfo  *GetDataRowCellInfo();
  UTL_LimitStruct::ColumnType       GetCellColType(int col, int &setIdx) const;

  //// for uipc
  LimitTableGroup *GetGroup(int grpIdx) const;
  std::vector<std::pair<UTL_LimitStruct::ColumnType, int>> GetColInfo() const;
  bool StartNewGroup(int groupIdx, int startRow, const std::string &name);
  
  // Get the privacy flag for the TestBlock in which this expression is found
  stgcore::Privacy GetPrivacyForExpression(const Expr* ee);

  bool HasPrivateUserPrivacyBlock() const;
  bool HasUserPrivacyLimits() const;

  static bool MatchCSVFile(const std::string& csvfile, bool& isPrivate);

  unsigned int GetTransactionCount() const;
  
protected:
  ~UTL_LimitTable();

  virtual boolean ParseAndLoad__vtl();
  virtual boolean ImportCSVFile__vtl();
  virtual boolean ExportCSVFile__vtl();
  virtual void    SetAncChange__vtl(BaseStatusObj    *obj,
                                    const EVO_Status &status,
                                    EVO_StatusData   *data);
  virtual void    SetExprChange__vtl(const EVO_Status &, const Expr *expr=NULL);
  virtual void    DebugDump__vtl(FILE         *file,
                                 unsigned int  indent,
                                 const char   *select) const;

private:
  typedef std::vector<int> IntArr;

  // disallow implicit methods
  UTL_LimitTable &operator=(const UTL_LimitTable &);

  friend class LimitCSVFile;

  int              GetGroupIndex(const char *grpName) const;
  LimitTableGroup *GetLastGroup();
  const char      *GetGuardBandStr(GuardBandOption option) const;
  int              GetWidth(int num) const;

  std::string      GetLoadFromPath() const;
  std::string      ExpandPath(const char *name) const;

  void SetGBOption(GuardBandOption option) { _GBSetting = option; }
  void ClearLimits(bool addGroup = false);
  bool HasInvalidLimitsForCSV(IntArr &idArr) const;

  bool GetCellRow(const UTL_LimitStruct *limit, int &groupIdx, int &row) const;

  // defined in ObjectProcessor
  void SaveGroup(FILE *file, int indent, LimitTableGroup *group) const;

  int  GetNumCols() const    { return _columnTypes.LargestDefined() + 1; }
  int  GetNumEnables() const { return _enable.LargestDefined() + 1; }
  bool ValidEnableIndex(int index) const;
  void BuildCellMatrix();

  void AddLimitSet(bool qaLimits);
  void Init();
  int  FindCol(UTL_LimitStruct::ColumnType type, int setIdx = -1) const;
  void InsertCol(int col, UTL_LimitStruct::ColumnType type, int setIdx = -1);
  void SetupLimitSetCols(int setIdx);
  void SetupSamplingCols();
  void SetupCols(const std::vector<UTL_LimitStruct::ColumnType> &colTypes,
                 const std::vector<int> &setIdxArr, int maxNumSetIdx);
  UTL_LimitStruct::ColumnType GetColType(int col, int &setIdx) const;
  const char *GetTypeIdxStr(int typeIdx, char *buf, int size) const;

  // bit0-15: ColumnType, bit16-31: limit set index
  static UTL_LimitStruct::ColumnType GetColumnType(int type)
             { return static_cast<UTL_LimitStruct::ColumnType>(type & 0x0000ffff); }
  static int GetLimitSetIdx(int type)
             { return ((type >> 16) < 0 ? -1 : ((type >> 16) & 0x0000ffff)); }

  static void InitCellCallbackFuncs();

  ExprPtr                 _csvFile;
  GuardBandOption         _GBSetting;
  UTL_LimitStructPtr      _limitDefault;
  UTL_LimitStructArray    _limits;          // limits in the created sequence
  LimitTableGroupArray    _groups;          // grouped limits as user specified
  LimitTableFileHeaderPtr _fileHeader;
  bool                    _activeState;     // true if ever added a limit to the table
  int                     _maxNumLimitSets; // max # of limit sets for all limit structs

  // _columnTypes contains the type of each column as defined in csv
  // bit0-15: ColumnType, bit16-31: limit set index if ColumnType is limit set
  IntArray                _columnTypes;

  // _enable contains the enable/disable flag indexed by ColumnType.
  // if has multiple limit sets, stored in the sequence of low1, high1, bin1,
  // low2, high2, bin2, ... from MaxColType
  ByteArray               _enable;

  bool                    _dirty;         // flag to rebuild cellMatrix
  bool                    _existing_obj;  // flag to tell if this is new object or original from .una or .csv
  UTL_ToolCellMatrix      _cellMatrix;    // for GUI support
  unsigned int            _transactionCounter; // transaction count
};


// Global bitset used to store NonSampling Fails Per Site
namespace LTXC {
	std::bitset<UTL::MAX_SUPPORTED_SITES> & GetNonSamplingFails();
}


#endif // UTL_LIMITTABLE_H
