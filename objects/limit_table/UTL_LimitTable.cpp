////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "LimitCSVFile.h"
#include "DLLFileStatus.hxx" // for expandingPath()/resolvingPath()
#include "object_load.hxx"
#include "EventsAPI.h"
#include <fcntl.h>
#include <unistd.h>
#include "PrivacyEnum.h"
#include "TestProg.hxx"
#include <boost/filesystem.hpp>

using namespace std;
namespace bfs = boost::filesystem;

extern int  ev_i_am_utlrt;
extern bool LtxSoftwareUnitTest;

namespace {
  enum CellRowType { GroupNameRow, ColumnTitleRow, DataRow };

  inline int  getIndex(int row)                 { return row - DataRow; }
  inline int  numCellRows(LimitTableGroup *grp) { return grp->GetNumLimits() + DataRow; }
  inline bool emptyStr(const char *str)         { return !str || str[0] == '\0'; }
  inline bool isLimitSetType(UTL_LimitStruct::ColumnType type) {
                             return type == UTL_LimitStruct::LowLimit ||
                                    type == UTL_LimitStruct::HighLimit ||
                                    type == UTL_LimitStruct::FailBin; }
  inline bool isQALimitSetType(UTL_LimitStruct::ColumnType type) {
                             return type == UTL_LimitStruct::QALowLimit ||
                                    type == UTL_LimitStruct::QAHighLimit ||
                                    type == UTL_LimitStruct::QABin; }
  inline bool isSamplingType(UTL_LimitStruct::ColumnType type) {
                             return type == UTL_LimitStruct::SampleEnable ||
                                    type == UTL_LimitStruct::SampleStartAfter ||
                                    type == UTL_LimitStruct::SampleInterval; }

  // bit0-15: ColumnType, bit16-31: limit set index
  inline int buildTypeIdx(int type, int setIdx = -1) { return ((setIdx << 16) | type); }

  int convStrToVal(std::string &str, bool noZero = false) {
    if (str.empty()) // clear
      return -1;

    int  val = atoi(str.c_str());
    char buf[128];
    sprintf(buf, "%d", val);
    if (val < 0 || (noZero && val == 0) || str != buf)
      return -2;
    return val;
  }

  string getUnitTestStr(const string& msg, const string& filename)
  {
      stringstream strm(msg);
      ostringstream ostrm;
      string       line;
  
      while(std::getline(strm, line,'\n'))
      {
          if (line.find("CSV File") == line.npos)
              ostrm << line << endl;
          else
          {
              size_t pos = line.find(':');
              ostrm << line.substr(0, pos + 2) << filename << endl;
          }
      }
      return ostrm.str();
  }
};

//------------------------------------------------------------------------------
UTL_LimitTable::UTL_LimitTable()
        : BaseSymbol(EV_LIMIT_TABLE),
          _GBSetting(Off),
          _limits(BASE_SYMBOL_SHMINFO),
          _groups(BASE_SYMBOL_SHMINFO),
          _activeState(false),
          _maxNumLimitSets(1),
          _columnTypes(BASE_SHARED_SHMINFO, -1, UTL_LimitStruct::MaxToolCol), // default -1
          _enable(BASE_SHARED_SHMINFO, -1),
          _existing_obj(false),
          _dirty(true),
          _transactionCounter(0)
{
  Init();
}

//------------------------------------------------------------------------------
UTL_LimitTable::UTL_LimitTable(const char* name)
        : BaseSymbol(name, EV_LIMIT_TABLE),
          _GBSetting(Off),
          _limits(BASE_SYMBOL_SHMINFO),
          _groups(BASE_SYMBOL_SHMINFO),
          _activeState(false),
          _maxNumLimitSets(1),
          _columnTypes(BASE_SHARED_SHMINFO, -1, UTL_LimitStruct::MaxToolCol), // default -1
          _enable(BASE_SHARED_SHMINFO, -1),
          _dirty(true),
          _transactionCounter(0)

{
  Init();
}

//------------------------------------------------------------------------------
UTL_LimitTable::UTL_LimitTable(const UTL_LimitTable &limitTable)
        : BaseSymbol(limitTable),
          _GBSetting(limitTable._GBSetting),
          _limits(BASE_SYMBOL_SHMINFO, 1, limitTable.GetNumLimits()),
          _groups(BASE_SYMBOL_SHMINFO, 1, limitTable.GetNumGroups()),
          _activeState(limitTable._activeState),
          _maxNumLimitSets(limitTable._maxNumLimitSets),
          _columnTypes(limitTable._columnTypes, BASE_SHARED_SHMINFO),
          _enable(limitTable._enable, BASE_SHARED_SHMINFO),
          _dirty(true),
          _transactionCounter(0)

{
  Expr *expr = limitTable.GetCSVFile();
  if (expr)
    AllocCSVFileExpr(expr);

  UTL_LimitStruct *dflt = limitTable.GetLimitDefault();
  if (dflt)
    AddLimitDefault(dflt);

  LimitTableFileHeader *header = limitTable.GetFileHeader();
  if (header)
    AddFileHeader(header);

  int numLimits = limitTable.GetNumLimits();
  for (int idx = 0; idx < numLimits; ++idx)
    _limits[idx] = new(BASE_SYMBOL_SHMINFO) UTL_LimitStruct(*limitTable.GetLimitById(idx), *this);

  int numGroups = limitTable.GetNumGroups();
  for (int idx = 0; idx < numGroups; ++idx)
    _groups[idx] = new(BASE_SYMBOL_SHMINFO) LimitTableGroup(*limitTable.GetGroup(idx), *this);
}

//------------------------------------------------------------------------------
UTL_LimitTable::~UTL_LimitTable()
{
  if (EV_CURTP->GetActiveLimitTable() == this)
    EV_CURTP->ClearActiveLimitTable();
  if (EV_CURTP->GetDefaultLimitTable() == this)
    EV_CURTP->ClearDefaultLimitTable();

  delete GetCSVFile();
  delete GetLimitDefault();
  ClearLimits();
}

//------------------------------------------------------------------------------
std::string UTL_LimitTable::GetCSVFileName(bool fullpath) const
{
  std::string empty;
  Expr *expr = GetCSVFile();
  if (!expr)
    return empty;

  const char *name = expr->GetStringValue();
  if (emptyStr(name))
    return empty;

  // no need to resolve or absolute path
  if (!fullpath || name[0] == '/')
    return name;

  return ExpandPath(name);
}

//------------------------------------------------------------------------------
UTL_LimitStruct *UTL_LimitTable::GetLimitAndId(int testNumber, int &id) const
{
  // search from the last one to find the newest for redundant test numbers
  for (int idx = GetNumLimits() - 1; idx >= 0; --idx) {
    UTL_LimitStruct *limit = _limits[idx].dref();
    if (limit && limit->GetTestNumber() == testNumber) {
      id = idx;
      return limit;
    }
  }

  id = -1;
  return 0;
}

//------------------------------------------------------------------------------
UTL_LimitStruct *UTL_LimitTable::GetLimitAndId(const char *name, int &id) const
{
  id = -1;

  if (emptyStr(name))
    return 0;

  // search from the last one to find the newest for redundant names
  for (int idx = GetNumLimits() - 1; idx >= 0; --idx) {
    UTL_LimitStruct *limit = _limits[idx].dref();
    if (limit) {
      const char *limitName = limit->GetName();
      if (limitName && strcmp(limitName, name) == 0) {
        id = idx;
        return limit;
      }
    }
  }

  return 0;
}

//------------------------------------------------------------------------------
UTL_LimitStruct *UTL_LimitTable::GetLimit(int testNumber) const
{
  int index;
  return GetLimitAndId(testNumber, index);
}

//------------------------------------------------------------------------------
UTL_LimitStruct *UTL_LimitTable::GetLimit(const char *name) const
{
  int index;
  return GetLimitAndId(name, index);
}

//------------------------------------------------------------------------------
UTL_LimitStruct *UTL_LimitTable::GetLimit(int grpIdx, int index) const
{
  LimitTableGroup *group = GetGroup(grpIdx);
  return (group ? GetLimitById(group->GetLimitId(index)) : 0);
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetNumLimits(int grpIdx) const
{
  LimitTableGroup *group = GetGroup(grpIdx);
  return (group ? group->GetNumLimits() : 0);
}

//------------------------------------------------------------------------------
const char *UTL_LimitTable::GetGroupName(int grpIdx) const
{
  LimitTableGroup *group = GetGroup(grpIdx);
  return (group ? group->GetName() : 0);
}

//------------------------------------------------------------------------------
void UTL_LimitTable::SetCSVFile(const char *str, bool relative)
{
  Expr *expr = AllocCSVFileExpr();
  if (!expr)
    return;

  if (emptyStr(str)) {
    expr->Change("''");
    expr->SetStatusFlag(SYSTEM_DEFAULTED_VALUE);
  }
  else {
    IntArr idArr;
    // if has invalid expr type for csv file
    if (HasInvalidLimitsForCSV(idArr)) {
      std::ostringstream strm;
      strm << "Setting a CSV file will result in removing following limits when "
              "saved to CSV due to unsupported value types. Do you want to conitune?";
      for (IntArr::iterator itr = idArr.begin(); itr != idArr.end(); ++itr) {
        UTL_LimitStruct *limit = GetLimitById(*itr);
        strm << std::endl << " TestNum = " << setw(8) << left << limit->GetTestNumber();
        const char *val = limit->GetLowLimitStr(ev_ShowValue); // TODO: all limits?
        if (val)
           strm << "   LowLimit = " << val;
        val = limit->GetHighLimitStr(ev_ShowValue);
        if (val)
           strm << "   HighLimit = " << val;
      }

      if (tr_error_handler(ERR_YES_NO, LIMIT_TABLE, TR, "ERROR_1_STR", 0,
                           __FILE__, __LINE__, strm.str().c_str()) == 2) // No
        return;
    }

    const char *filename = str;
    char path[1024];
    if (str[0] == '\'' && str[strlen(str) - 1] == '\'') {
      strncpy(path, str + 1, strlen(str) - 2);
      filename = path;
    }

    // in expression string should be single quoted
    // change to a relative path if necessary
    char buf[1024];
    snprintf(buf, sizeof(buf), "'%s'", (relative && filename[0] == '/')
            ? resolvingPath(GetLoadFromPath().c_str(), filename, false, true).getSafeString()
            : filename);
    expr->Change(buf);
  }

  NotifyChange();
}

//------------------------------------------------------------------------------
void UTL_LimitTable::SetGuardBandOption(GuardBandOption option)
{
  if (option != _GBSetting) {
    _GBSetting = option;
    NotifyChange();
  }
}

//------------------------------------------------------------------------------
UTL_LimitStruct *UTL_LimitTable::AddLimit(int grpIdx, int index, bool byObjAccess)
{
  if (grpIdx >= GetNumGroups())
    return 0;

  UTL_LimitStruct *limit;
  UTL_LimitStruct *limitDefault = GetLimitDefault();
  if (limitDefault) // copy default
    limit = new(BASE_SYMBOL_SHMINFO) UTL_LimitStruct(*limitDefault, *this);
  else
    limit = new(BASE_SYMBOL_SHMINFO) UTL_LimitStruct(*this);

  if (!limit)
    return 0;

  // this is to save a csv file only if a limit is ever added
  _activeState = true;

  // set the flag not to save to ascii if created by object access
  limit->SetByObjAccess(byObjAccess);

  // add to the array as it's created
  int limitId = GetNumLimits();
  _limits[limitId] = *limit;

  // if grpIdx is negative add to the last group, otherwise add to the given group
  LimitTableGroup *group = (grpIdx < 0 ? GetLastGroup() : GetGroup(grpIdx));
  if (group) {
    if (index < 0) // add to the last
      group->AddLimit(limitId);
    else
      group->InsertLimit(limitId, index);
  }

  NotifyChange(STRUCTURE_CHANGED);
  EV_CURTP->UpdateDerivedPrivacy();
  return limit;
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::DeleteLimit(int grpIdx, int index)
{
  LimitTableGroup *group = GetGroup(grpIdx);
  if (!group)
    return false;

  int              limitId = group->GetLimitId(index);
  UTL_LimitStruct *limit   = GetLimitById(limitId);
  if (limit) {
    // delete from group
    group->DeleteLimit(index);

    // set null from _limits
    _limits.Zap(limitId);
    delete limit;
  }
  else
    return false;

  NotifyChange(STRUCTURE_CHANGED);
  return true;
}

//------------------------------------------------------------------------------
LimitTableGroup *UTL_LimitTable::AddGroup(const char *name)
{
  // no-name group can be added only as the first group
  if (emptyStr(name) && GetNumGroups() > 0)
    return 0;

  LimitTableGroup *group = new(BASE_SYMBOL_SHMINFO) LimitTableGroup(*this, name);
  _groups[GetNumGroups()] = *group;
  return group;
}

//------------------------------------------------------------------------------
UTL_LimitStruct *UTL_LimitTable::AddLimitDefault(const UTL_LimitStruct *limit)
{
  UTL_LimitStruct *dflt = GetLimitDefault();
  if (!dflt) {
    if (limit) // copy
      dflt = new(BASE_SYMBOL_SHMINFO) UTL_LimitStruct(*limit, *this);
    else
      dflt = new(BASE_SYMBOL_SHMINFO) UTL_LimitStruct(*this);
    _limitDefault = *dflt;
  }

  return dflt;
}

//------------------------------------------------------------------------------
void UTL_LimitTable::DeleteLimitDefault()
{
  delete GetLimitDefault();
  _limitDefault.SetNull();
}

//------------------------------------------------------------------------------
LimitTableFileHeader *UTL_LimitTable::AddFileHeader(const LimitTableFileHeader *header)
{
  LimitTableFileHeader *fileHdr = GetFileHeader();
  if (!fileHdr) {
    if (header) //copy
      fileHdr = new(BASE_SYMBOL_SHMINFO) LimitTableFileHeader(*header, *this);
    else
      fileHdr = new(BASE_SYMBOL_SHMINFO) LimitTableFileHeader(*this);
    _fileHeader = *fileHdr;
  }
  
  return fileHdr;
}

//------------------------------------------------------------------------------
void UTL_LimitTable::DeleteFileHeader()
{
  delete GetFileHeader();
  _fileHeader.SetNull();
}

extern bool LtxUnitTestProgram;

//------------------------------------------------------------------------------
bool UTL_LimitTable::LoadCSVFile()
{

  string filename(GetCSVFileName(true));
  if (filename.empty())
    return false;

  EV_CURTP->DisableDerivedPrivacyUpdate();
  _dirty = true; // to build CellMatrix again

  NotifyChange(RELOAD_STARTED); // notify tool for start
  SetBlockNotify(true);         // disable notify

  // read the file and load to the object
  stgcore::AsciiIO::LimitCSVResult res = LimitCSVFile::ReadFile(filename, *this);
  if (!res.message.empty())
    tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
                     (LtxUnitTestProgram ? getUnitTestStr(res.message, GetCSVFileName()).c_str()
                                         : res.message.c_str()));

  SetBlockNotify(false);          // enable notify
  NotifyChange(RELOAD_COMPLETED); // notify tool for end

  EV_CURTP->EnableDerivedPrivacyUpdate();
  EV_CURTP->UpdateDerivedPrivacy();
  return res.successful;
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::SaveCSVFile(const char *csvfile)
{
  // get file name to save
  string filename;
  if (csvfile) {
    if (csvfile[0] == '\0')
      return false;
    filename = (csvfile[0] == '/' ? csvfile : ExpandPath(csvfile));
  }
  else
    filename = GetCSVFileName(true);

  if (filename.empty())
    return false;

  // save the object to the file
  stgcore::AsciiIO::LimitCSVResult res = LimitCSVFile::WriteFile(filename, *this);

  // has error/warning to write
  if (!res.message.empty())
    tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
                     (LtxUnitTestProgram ? getUnitTestStr(res.message, csvfile? csvfile : GetCSVFileName()).c_str()
                                         : res.message.c_str()));

  return res.successful;
}

//------------------------------------------------------------------------------
Expr *UTL_LimitTable::AllocCSVFileExpr(Expr *src)
{
  Expr *expr = GetCSVFile();
  if (!expr) {
    const SharedString *str = EV_CURTP->GetSharedStringTable().Submit(GetType(), "File");
    if (src) // copy the source
      expr = new(BASE_SYMBOL_SHMINFO) Expr(*src, *this, str);
    else
      expr = new(BASE_SYMBOL_SHMINFO) Expr(*this, str);

    expr->FixType(EXPR_STRING);
    _csvFile = *expr;
  }
  return expr;
}

//------------------------------------------------------------------------------
void UTL_LimitTable::InitTestResult()
{
  int numLimits = GetNumLimits();
  for (int idx = 0; idx < numLimits; ++idx) {
    UTL_LimitStruct *limit = GetLimitById(idx);
    if (limit)
      limit->SetTestResult("TM_RESULT:TM_NOTEST");
  }
}

//------------------------------------------------------------------------------
void UTL_LimitTable::UpdatePath(const char *path, const char *file)
{
  if (!path || !file)
    return;

  // save the previous load from path
  string prevPath(GetLoadFromPath());
  
  // update load from file
  char fullfile[1024];
  sprintf(fullfile, "%s/%s", path, file);
  PutAioLoadFromFile(fullfile);

  // if no need to update
  string csvFile(GetCSVFileName());
  if (csvFile.empty() || csvFile[0] == '/' || strcmp(path, prevPath.c_str()) == 0)
    return;

  // update csv file relative path
  EV_RefString newFile(resolvingPath(path, csvFile.c_str(), false, true));
  SetCSVFile(newFile.getString());

  // notify tool
  NotifyChange();
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::IsOpen(int groupIdx) const
{
  LimitTableGroup *group = GetGroup(groupIdx);
  if (group)
    return group->IsOpen();
  return false;
}

//------------------------------------------------------------------------------
void UTL_LimitTable::Open(int groupIdx)
{
  LimitTableGroup *group = GetGroup(groupIdx);
  if (group && group->SetOpen(true))
    Notify(EV_INTERTOOL, OPEN_STATE_CHANGED, 1, groupIdx);
}

//------------------------------------------------------------------------------
void UTL_LimitTable::Close(int groupIdx)
{
  LimitTableGroup *group = GetGroup(groupIdx);
  if (group && group->SetOpen(false))
    Notify(EV_INTERTOOL, OPEN_STATE_CHANGED, 0, groupIdx);
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetMaxNumCellCols() const
{
  // build cell matrix if necessary
  const_cast<UTL_LimitTable *>(this)->BuildCellMatrix();

  return _cellMatrix.GetMaxNumCols();
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetNumCellRows(int groupIdx) const
{
  // build cell matrix if necessary
  const_cast<UTL_LimitTable *>(this)->BuildCellMatrix();

  // default limit struct
  if (groupIdx == -1)
    return 2;

  LimitTableGroup *group = GetGroup(groupIdx);
  return (group ? numCellRows(group) : 0);
}

//------------------------------------------------------------------------------
UTL_ToolCellData UTL_LimitTable::GetCellData(int groupIdx, int row, int col)
{
  // build cell matrix if necessary
  BuildCellMatrix();

  // default limit struct
  UTL_LimitStruct *limit = 0;
  if (groupIdx == -1 && (row == 0 || row == 1) && col >= 0 && col < GetMaxNumCellCols()) {
    if (row == 0) // column title row
      return UTL_ToolCellData(0, _cellMatrix.GetCellInfo(ColumnTitleRow, col));

    // get default limit
    limit = GetLimitDefault();
  }
  else {
    LimitTableGroup *group = GetGroup(groupIdx);
    if (!group || row < 0 || row >= numCellRows(group)
               || col < 0 || col >= GetMaxNumCellCols())
      return UTL_ToolCellData(this, 0);

    // initialize callback functions if not done yet
    InitCellCallbackFuncs();

    if (row == GroupNameRow)   // group name row
      return UTL_ToolCellData(group, _cellMatrix.GetCellInfo(row, col));

    if (row == ColumnTitleRow) // column title row
      return UTL_ToolCellData(0, _cellMatrix.GetCellInfo(row, col));

    // get the limit struct of the row
    limit = GetLimitById(group->GetLimitId(getIndex(row)));
  }

  if (!limit)
    return UTL_ToolCellData(this, 0);

  // data row
  UTL_ToolCellInfo *cellInfo =
          const_cast<UTL_ToolCellInfo *>(_cellMatrix.GetCellInfo(DataRow, col));
  if (cellInfo) { // set cell attributes
    UTL_LimitStruct::ColumnType type =
                static_cast<UTL_LimitStruct::ColumnType>(cellInfo->GetCellId1());
    int attr = (type != UTL_LimitStruct::TestNum && limit->GetTestNumber() == 0)
               ? UTL_ToolCellInfo::NOT_EDITABLE : UTL_ToolCellInfo::INPUT_VALUE;
    if (attr == UTL_ToolCellInfo::INPUT_VALUE) {
      if (!IsColumnEnabled(type))
        attr |= UTL_ToolCellInfo::NOT_EDITABLE;

      switch (type) {
        case UTL_LimitStruct::LowLimit:
        case UTL_LimitStruct::HighLimit:
        case UTL_LimitStruct::SimValue:
        case UTL_LimitStruct::QALowLimit:
        case UTL_LimitStruct::QAHighLimit:
          attr |= UTL_ToolCellInfo::NO_UNITS;
          break;
      }
    }

    cellInfo->SetCellAttr(static_cast<UTL_ToolCellInfo::CellAttributes>(attr));
  }
  return UTL_ToolCellData(limit, cellInfo);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::SetCellValue(int groupIdx, int row, int col, const char *newValue)
{
  // default limit struct
  bool isDefault = (groupIdx == -1 && row == 1 && col >= 0 && col < GetMaxNumCellCols());

  LimitTableGroup *group = GetGroup(groupIdx);
  if (!isDefault &&
      (!group || row < 0 || row >= numCellRows(group) || row == ColumnTitleRow
              || col < 0 || col >= GetMaxNumCellCols()))
    return false;

  // build cell matrix if necessary
  BuildCellMatrix();
  
  // initialize callback functions if not done yet
  InitCellCallbackFuncs();

  // get object and row for the callback funcion
  BaseSharedObject *obj;
  int               cellRow;
  if (isDefault) {
    cellRow = DataRow;
    obj     = AddLimitDefault(); // add default if not defined
  }
  else if (row == GroupNameRow) {
    cellRow = GroupNameRow;
    obj     = group;
  }
  else {
    cellRow = DataRow;
    obj     = GetLimitById(group->GetLimitId(getIndex(row)));
    if (!obj)
      return false;
  }

  // get row cell info
  const UTL_ToolCellInfo *cellInfo = _cellMatrix.GetCellInfo(cellRow, col);
  if (!cellInfo || !cellInfo->GetSetValueCB())
    return false;

  // call the set value function of the cell
  UTC_CallbackFuncs::SetValueFn fn = cellInfo->GetSetValueCB();
  UTC_CallbackArgs args(obj, groupIdx, row, cellInfo->GetCellId2(), newValue);
  return (*fn)(args);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::GetCellRow(int testNumber, int &groupIdx, int &row) const
{
  return GetCellRow(GetLimit(testNumber), groupIdx, row);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::GetCellRow(const char *name, int &groupIdx, int &row) const
{
  return GetCellRow(GetLimit(name), groupIdx, row);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::GetCellRow(const UTL_LimitStruct *limit, int &groupIdx, int &row) const
{
  if (!limit)
    return false;

  // return the group index and cell row number of testNumber
  int numGroups = GetNumGroups();
  for (int grp = 0; grp < numGroups; ++grp) {
    LimitTableGroup *group = GetGroup(grp);
    if (!group)
      continue;

    int numGrpLimits = group->GetNumLimits();
    for (int idx = 0; idx < numGrpLimits; ++idx) {
      if (GetLimitById(group->GetLimitId(idx)) == limit) {
        groupIdx = grp;
        row      = idx + DataRow; // add data row to get the cell row number
        return true;
      }
    }
  }

  return false;
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetCellRowIndex(int groupIdx, int row) const
{
  if (groupIdx < 0 || groupIdx >= GetNumGroups() || row < 0 || row >= GetNumCellRows(groupIdx))
    return -1;

  int rowNum = 0;
  for (int grp = 0; grp < groupIdx; ++grp)
    rowNum += GetNumCellRows(grp);

  return (rowNum + row);
}

//------------------------------------------------------------------------------
int UTL_LimitTable::InsertCellRow(int groupIdx, int row)
{
  LimitTableGroup *group = GetGroup(groupIdx);
  if (!group || row < DataRow || row >= numCellRows(group))
    return -1;

  return (AddLimit(groupIdx, getIndex(row)) == 0 ? -1 : row);
}

//------------------------------------------------------------------------------
int UTL_LimitTable::AppendCellRow(int groupIdx)
{
  if (groupIdx < 0 || groupIdx > GetNumGroups())
    return -1;

  // return the last row number if appended
  return (AddLimit(groupIdx, -1) == 0 ? -1 : numCellRows(GetGroup(groupIdx)) - 1);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::DeleteCellRow(int groupIdx, int row)
{
  return DeleteLimit(groupIdx, getIndex(row));
}

//------------------------------------------------------------------------------
int UTL_LimitTable::InsertGroup(int groupIdx, const char *name)
{
  if (groupIdx < 0 || groupIdx > GetNumGroups())
    return -1;

  // check if there is no-name group which should always be the first group
  bool hasNoNameGroup = false;
  if (GetNumGroups() > 0) {
    const char *grpName = GetGroup(0)->GetName();
    if (emptyStr(grpName))
      hasNoNameGroup = true;
  }

  // can not have more than one no-name group and
  // can not add the named one before the no-name
  if (hasNoNameGroup && (emptyStr(name) || groupIdx == 0))
    return -1;

  // make a space and insert the group
  _groups.Skootch(groupIdx);
  _groups[groupIdx] = new(BASE_SYMBOL_SHMINFO) LimitTableGroup(*this, name);

  NotifyChange(STRUCTURE_CHANGED);
  return groupIdx;
}

//------------------------------------------------------------------------------
int UTL_LimitTable::AppendGroup(const char *name)
{
  if (!AddGroup(name))
    return -1;

  NotifyChange(STRUCTURE_CHANGED);
  return GetNumGroups() - 1; // return the last index
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::DeleteGroup(int groupIdx)
{
  LimitTableGroup *group = GetGroup(groupIdx);
  if (!group)
    return false;

  // nothing to do if no-name group
  if (groupIdx == 0 && emptyStr(group->GetName()))
    return true;

  // insert no-name group if not exist
  if (InsertGroup(0, 0) == 0) // inserted
    ++groupIdx;

  // get no-name group
  LimitTableGroup *nonameGroup = GetGroup(0);
  if (!nonameGroup)
    return false;

  int numGrpLimits = group->GetNumLimits();
  if (numGrpLimits > 0) {
    // move the limits of the given group to the no-name group
    for (int idx = 0; idx < numGrpLimits; ++idx)
      nonameGroup->AddLimit(group->GetLimitId(idx));
  }

  // delete the group
  _groups.Squeeze(groupIdx);
  delete group;

  NotifyChange(STRUCTURE_CHANGED);
  return true;
}

//------------------------------------------------------------------------------
int UTL_LimitTable::StartNewGroup(int groupIdx, int startRow, const char *name)
{
  LimitTableGroup *group = GetGroup(groupIdx);
  if (!group || startRow < DataRow || startRow >= numCellRows(group))
    return -1;

  // add a new group after groupIdx
  int newGrpIdx = (groupIdx == GetNumGroups() - 1) ? 
                  AppendGroup(name) : InsertGroup(groupIdx + 1, name);
  LimitTableGroup *newGrp = GetGroup(newGrpIdx);
  if (!newGrp)
    return -1;

  // move all limits from startRow of the current group to the new group

  // add to the new group
  int numGrpLimits = group->GetNumLimits();
  for (int idx = getIndex(startRow); idx < numGrpLimits; ++idx)
    newGrp->AddLimit(group->GetLimitId(idx));

  // delete limits from the current group
  group->DeleteLimit(getIndex(startRow), -1);

  NotifyChange(STRUCTURE_CHANGED);
  return newGrpIdx;
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::StartNewGroup(int groupIdx, int startRow, const std::string &name)
{
  return StartNewGroup(groupIdx, startRow + DataRow, name.c_str());
}

//------------------------------------------------------------------------------
void UTL_LimitTable::GetGuardBandOptions(ConstCharPtrArray &options) const
{
  options.Zap();
  options.PreSize(NumGBOptions);

  for (int idx = 0; idx < NumGBOptions; ++idx)
    options[idx] = GetGuardBandStr(static_cast<GuardBandOption>(idx));
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetSelectedGuardBandOption() const
{
  return static_cast<int>(_GBSetting);
}

//------------------------------------------------------------------------------
void UTL_LimitTable::SetGuardBandOption(int option)
{
  SetGuardBandOption(static_cast<GuardBandOption>(option));
}

//------------------------------------------------------------------------------
void UTL_LimitTable::GetFileHeader(FileHeaderValues &values) const
{
  values.clear();
  values.reserve(11);

  std::string empty;

  LimitTableFileHeader *fileHdr = GetFileHeader();
  const char *name    = fileHdr ? fileHdr->GetName()      : 0;
  const char *type    = fileHdr ? fileHdr->GetLimitType() : 0;
  const char *rev     = fileHdr ? fileHdr->GetRevision()  : 0;
  const char *date    = fileHdr ? fileHdr->GetDate()      : 0;
  const char *comment = fileHdr ? fileHdr->GetComment()   : 0;
  values.push_back(make_pair("Name",     name    ? name    : empty));
  values.push_back(make_pair("FileType", type    ? type    : empty));
  values.push_back(make_pair("Revision", rev     ? rev     : empty));
  values.push_back(make_pair("Date",     date    ? date    : empty));
  values.push_back(make_pair("Comment",  comment ? comment : empty));

  const EVO_SubFlow *flow      = (fileHdr ? fileHdr->GetQASubFlow() : 0);
  const EVO_Bin     *bin       = (fileHdr ? fileHdr->GetQABin() : 0);
  const EVO_Bin     *sampleBin = (fileHdr ? fileHdr->GetQASampleBin() : 0);

  // convert number to string
  std::string startAfter, interval, stopAfter, retestCnt;
  if (fileHdr) {
    char buf[128];
    int start = fileHdr->GetQAStartAfter();
    if (start >= 0) {
      snprintf(buf, 128, "%d", start);
      startAfter = buf;
    }

    int intv = fileHdr->GetQAInterval();
    if (intv >= 0) {
      snprintf(buf, 128, "%d", intv);
      interval = buf;
    }

    int stop = fileHdr->GetQAStopAfter();
    if (stop >= 0) {
      snprintf(buf, 128, "%d", stop);
      stopAfter = buf;
    }

    int count = fileHdr->GetQARetestCount();
    if (count >= 0) {
      snprintf(buf, 128, "%d", count);
      retestCnt = buf;
    }
  }

  values.push_back(make_pair("QASubFlow",     flow ? flow->GetDisplayName() : empty));
  values.push_back(make_pair("QADefaultBin",  bin ? bin->GetFullName() : empty));
  values.push_back(make_pair("QASampleBin",   sampleBin ? sampleBin->GetFullName() : empty));
  values.push_back(make_pair("QAStartAfter",  startAfter));
  values.push_back(make_pair("QAInterval",    interval));
  values.push_back(make_pair("QAStopAfter",   stopAfter));
  values.push_back(make_pair("QARetestCount", retestCnt));
  values.push_back(make_pair("QAKeepProductionPassBin",
                   fileHdr && fileHdr->GetQAKeepProductionPassBin() ? "true" : "false"));
  values.push_back(make_pair("QALimitsRequired",
                   fileHdr && fileHdr->GetQALimitsRequired() ? "true" : "false"));
  values.push_back(make_pair("QASampleAllSites",
                   fileHdr && fileHdr->GetQASampleAllSites() ? "true" : "false"));
  values.push_back(make_pair("InlineQAEnable",
                   fileHdr && fileHdr->GetQAEnable() ? "true" : "false"));
  values.push_back(make_pair("DowngradingEnable",
                   fileHdr && fileHdr->GetDowngradingEnable() ? "true" : "false"));
  values.push_back(make_pair("SkippingEnable",
                   fileHdr && fileHdr->GetSkippingEnable() ? "true" : "false"));
  values.push_back(make_pair("SamplingEnable",
                   fileHdr && fileHdr->GetSamplingEnable() ? "true" : "false"));
  values.push_back(make_pair("BinPriority",
                   LimitTableFileHeader::GetBinPriorityStr(IsBinPrioritySoftBin() ?
                   LimitTableFileHeader::SoftBin : LimitTableFileHeader::ExecutionOrder)));
  values.push_back(make_pair("ImprovedScaling",
                   fileHdr && fileHdr->GetImprovedScaling() == false ? "false" : "true"));
}

//------------------------------------------------------------------------------
void UTL_LimitTable::SetFileHeader(FileHeaderValues &values)
{
  LimitTableFileHeader *fileHdr = AddFileHeader();
  if (!fileHdr)
    return;

  std::ostringstream strm;

  for (FileHeaderValues::iterator itr = values.begin(); itr != values.end(); ++itr) {
    if (strcmp((*itr).first, "Name") == 0)
      fileHdr->SetName((*itr).second.c_str());
    else if (strcmp((*itr).first, "FileType") == 0)
      fileHdr->SetLimitType((*itr).second.c_str());
    else if (strcmp((*itr).first, "Revision") == 0)
      fileHdr->SetRevision((*itr).second.c_str());
    else if (strcmp((*itr).first, "Date") == 0)
      fileHdr->SetDate((*itr).second.c_str());
    else if (strcmp((*itr).first, "Comment") == 0)
      fileHdr->SetComment((*itr).second.c_str());
    else if (strcmp((*itr).first, "QASubFlow") == 0) {
      std::string str = (*itr).second.c_str();
      if (str.empty()) // clear
        fileHdr->SetQASubFlow(0);
      else {
        BaseSymbol *obj = TR_FindDisplaySymbol(str.c_str(), EV_SUBFLOW);
        if (obj) fileHdr->SetQASubFlow(static_cast<EVO_SubFlow *>(obj));
        else     strm << "  Invalid Flow " << str << "." << std::endl;
      }
    }
    else if (strcmp((*itr).first, "QADefaultBin") == 0) {
      std::string str = (*itr).second.c_str();
      if (str.empty()) // clear
        fileHdr->SetQABin(0);
      else {
        BaseSymbol *obj = TR_FindSymbol(str.c_str(), EV_BIN);
        if (obj) fileHdr->SetQABin(static_cast<EVO_Bin *>(obj));
        else     strm << "  Invalid Bin " << str << "." << std::endl;
      }
    }
    else if (strcmp((*itr).first, "QASampleBin") == 0) {
      std::string str = (*itr).second.c_str();
      if (str.empty()) // clear
        fileHdr->SetQASampleBin(0);
      else {
        BaseSymbol *obj = TR_FindSymbol(str.c_str(), EV_BIN);
        if (obj) fileHdr->SetQASampleBin(static_cast<EVO_Bin *>(obj));
        else     strm << "  Invalid Bin " << str << "." << std::endl;
      }
    }
    else if (strcmp((*itr).first, "QAStartAfter") == 0) {
      int val = convStrToVal((*itr).second);
      if (val >= -1) fileHdr->SetQAStartAfter(val);
      else           strm << "  Invalid StartAfter value " << (*itr).second << "." << std::endl;
    }
    else if (strcmp((*itr).first, "QAInterval") == 0) {
      int val = convStrToVal((*itr).second, true);
      if (val >= -1) fileHdr->SetQAInterval(val);
      else           strm << "  Invalid Interval value " << (*itr).second << "." << std::endl;
    }
    else if (strcmp((*itr).first, "QAStopAfter") == 0) {
      int val = convStrToVal((*itr).second);
      if (val >= -1) fileHdr->SetQAStopAfter(val);
      else           strm << "  Invalid StopAfter value " << (*itr).second << "." << std::endl;
    }
    else if (strcmp((*itr).first, "QARetestCount") == 0) {
      int val = convStrToVal((*itr).second);
      if (val >= -1) fileHdr->SetQARetestCount(val);
      else           strm << "  Invalid RetestCount value " << (*itr).second << "." << std::endl;
    }
    else if (strcmp((*itr).first, "QAKeepProductionPassBin") == 0) {
      const char *str = (*itr).second.c_str();
      fileHdr->SetQAKeepProductionPassBin(strcmp(str, "true") == 0);
    }
    else if (strcmp((*itr).first, "QALimitsRequired") == 0) {
      const char *str = (*itr).second.c_str();
      fileHdr->SetQALimitsRequired(strcmp(str, "true") == 0);
    }
    else if (strcmp(itr->first, "QASampleAllSites") == 0)
      fileHdr->SetQASampleAllSites(itr->second == "true");
    else if (strcmp((*itr).first, "InlineQAEnable") == 0) {
      const char *str = (*itr).second.c_str();
      fileHdr->SetQAEnable(strcmp(str, "true") == 0);
    }
    else if (strcmp((*itr).first, "DowngradingEnable") == 0) {
      const char *str = (*itr).second.c_str();
      fileHdr->SetDowngradingEnable(strcmp(str, "true") == 0);
    }
    else if (strcmp((*itr).first, "SkippingEnable") == 0) {
      const char *str = (*itr).second.c_str();
      fileHdr->SetSkippingEnable(strcmp(str, "true") == 0);
    }
    else if (strcmp((*itr).first, "SamplingEnable") == 0) {
      const char *str = (*itr).second.c_str();
      fileHdr->SetSamplingEnable(strcmp(str, "true") == 0);
    }
    else if (strcmp((*itr).first, "BinPriority") == 0) {
      const char *str = (*itr).second.c_str();
      fileHdr->SetBinPriority(strcmp(str, "Soft Bin") == 0 ?
                LimitTableFileHeader::SoftBin : LimitTableFileHeader::ExecutionOrder);
    }
    else if (strcmp((*itr).first, "ImprovedScaling") == 0) {
      const char *str = (*itr).second.c_str();
      fileHdr->SetImprovedScaling(strcmp(str, "true") == 0);
    }
  }

  if (!strm.str().empty()) {
    char buf[1024];
    snprintf(buf, 1024, "Cannot update some file header fields due to errors:\n%s",
             strm.str().c_str());
    tr_error_handler(ERR_EVERROR, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
  }
}

//------------------------------------------------------------------------------
void UTL_LimitTable::GetUniqueTestNumbers(TestNumbers &numbers) const
{
  numbers.clear();

  int numLimits = GetNumLimits();
  for (int idx = 0; idx < numLimits; ++idx) {
    UTL_LimitStruct *limit = _limits[idx].dref();
    if (limit && limit->GetTestNumber() > 0)
      numbers.insert(limit->GetTestNumber());
  }
}

//------------------------------------------------------------------------------
void UTL_LimitTable::GetUniqueLimitNames(LimitNames &names) const
{
  names.clear();

  int numLimits = GetNumLimits();
  for (int idx = 0; idx < numLimits; ++idx) {
    UTL_LimitStruct *limit = _limits[idx].dref();
    if (limit && !emptyStr(limit->GetName()))
      names.insert(limit->GetName());
  }
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetNumRedundantTestNums() const
{
  return 0; // duplicates are not allowed any more
}

//------------------------------------------------------------------------------
void UTL_LimitTable::GetIncByTypes(IncByTypes &types) const
{
  types.clear();
  types.reserve(3);

  types.push_back(UTL_LimitStruct::GetIncStr(UTL_LimitStruct::NoInc));
  types.push_back(UTL_LimitStruct::GetIncStr(UTL_LimitStruct::IncByTestNum));
  types.push_back(UTL_LimitStruct::GetIncStr(UTL_LimitStruct::IncByLimitStruct));
}

//------------------------------------------------------------------------------
UTL_LimitTable::BinPriorities UTL_LimitTable::GetBinPriorities() const
{
  BinPriorities list;
  list.push_back(LimitTableFileHeader::GetBinPriorityStr(LimitTableFileHeader::SoftBin));
  list.push_back(LimitTableFileHeader::GetBinPriorityStr(LimitTableFileHeader::ExecutionOrder));
  return list;
}

//------------------------------------------------------------------------------
UTL_LimitTable::Bins UTL_LimitTable::GetBins(bool passBin) const
{
  evb_bin_type type = (passBin ? EVB_PASS : EVB_FAIL);

  BaseSymbol *objects[1024];
  int         numBins = EV_GetObjectPtrList(objects, 1024, EV_BIN);
  Bins        list;
  for (int idx = 0; idx < numBins; ++idx) {
    BaseSymbol *bin = objects[idx];
    if (bin && static_cast<EVO_Bin *>(bin)->GetBinType() == type)
      list.push_back(bin->GetName());
  }

  return list;
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::AddLimitSet()
{
  if (GetMaxNumLimitSets() > 0 && (_fileHeader.IsNull() ||
                                   !_fileHeader->GetDowngradingEnable())) {
    tr_error_handler(ERR_EVERROR, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, 
                     "In order to add multiple limits and bins, downgrading must be "
                     "explicitly enabled in the Limit Table header. Note that in "
                     "downgrade mode the result processing changes for all LimitStructs, "
                     "such that a pass bin is executed only for a passing test and "
                     "a fail bin is executed only for a failing test. When downgrading "
                     "is off, the specified bin is executed upon a failing test "
                     "regardless of the type of the bin.");
    return false;
  }

  int max = 'Z' - 'A' + 1;
  if (GetMaxNumLimitSets() >= max) {
    char buf[512];
    snprintf(buf, 512, "The maximum number of supported limits and bins is %d.", max);
    tr_error_handler(ERR_EVERROR, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    return false;
  }

  AddLimitSet(false);
  return true;
}

//------------------------------------------------------------------------------
void UTL_LimitTable::AddQALimitSet()
{
  // add if QA cols not added yet
  if (!HasQALimitSet())
    AddLimitSet(true);
}

//------------------------------------------------------------------------------
void UTL_LimitTable::AddLimitSet(bool qaLimits)
{
  // find the last column of the max index to insert after it
  int numCols    = GetNumCols();
  int col        = numCols - 1;
  int lastSetIdx = _maxNumLimitSets - 1;
  for ( ; col >= 0; --col) {
    if (GetLimitSetIdx(_columnTypes[col]) == lastSetIdx) {
      ++col;
      break;
    }
  }

  if (col >= 0 && col < numCols - 1) { // make space to insert if found
    _columnTypes.Skootch(col);
    _columnTypes.Skootch(col);
    _columnTypes.Skootch(col);
  }
  else // append if not found
    col = numCols;

  int setIdx = -1;
  if (!qaLimits)
    setIdx = _maxNumLimitSets++;

  // add new columns
  _columnTypes[col + 2] = buildTypeIdx(qaLimits ? UTL_LimitStruct::QABin
                                                : UTL_LimitStruct::FailBin,   setIdx);
  _columnTypes[col + 1] = buildTypeIdx(qaLimits ? UTL_LimitStruct::QAHighLimit
                                                : UTL_LimitStruct::HighLimit, setIdx);
  _columnTypes[col]     = buildTypeIdx(qaLimits ? UTL_LimitStruct::QALowLimit
                                                : UTL_LimitStruct::LowLimit,  setIdx);

  _dirty = true; // to build CellMatrix again
  NotifyChange(STRUCTURE_CHANGED);
}

//------------------------------------------------------------------------------
void UTL_LimitTable::AddSkippingCol()
{
  // return if already exists
  if (HasSkippingCol())
    return;

  // find column to insert
  int col = FindCol(UTL_LimitStruct::SampleEnable); // insert before sample enable
  if (col < 0) {
    col = FindCol(UTL_LimitStruct::Name);
    if (col < 0) // no name col
      col = FindCol(UTL_LimitStruct::TestNum);
    ++col; // to insert after name or testnum
  }

  if (col >= 0 && col < GetNumCols() - 1) // make space to insert if found
    _columnTypes.Skootch(col);

  _columnTypes[col] = buildTypeIdx(UTL_LimitStruct::SkipEnable);

  _dirty = true; // to build CellMatrix again
  NotifyChange(STRUCTURE_CHANGED);
}

//------------------------------------------------------------------------------
void UTL_LimitTable::AddSamplingCols()
{
  // return if already exists
  if (HasSamplingCols())
    return;

  // find column to insert
  int col = FindCol(UTL_LimitStruct::SkipEnable);
  if (col < 0) {
    col = FindCol(UTL_LimitStruct::Name);
    if (col < 0) // no name col
      col = FindCol(UTL_LimitStruct::TestNum);
  }
  ++col; // to insert after found col

  if (col >= 0 && col < GetNumCols() - 1) { // make space to insert if found
    _columnTypes.Skootch(col);
    _columnTypes.Skootch(col);
    _columnTypes.Skootch(col);
  }

  _columnTypes[col + 2] = buildTypeIdx(UTL_LimitStruct::SampleInterval);
  _columnTypes[col + 1] = buildTypeIdx(UTL_LimitStruct::SampleStartAfter);
  _columnTypes[col]     = buildTypeIdx(UTL_LimitStruct::SampleEnable);

  _dirty = true; // to build CellMatrix again
  NotifyChange(STRUCTURE_CHANGED);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::HasQALimitSet() const
{
  return (FindCol(UTL_LimitStruct::QALowLimit) >= 0);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::HasSkippingCol() const
{
  return (FindCol(UTL_LimitStruct::SkipEnable) >= 0);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::HasSamplingCols() const
{
  return (FindCol(UTL_LimitStruct::SampleEnable) >= 0);
}

//------------------------------------------------------------------------------
void UTL_LimitTable::ResetCounter()
{
  for (int idx = GetNumLimits() - 1; idx >= 0; --idx) {
    UTL_LimitStruct *limit = _limits[idx].dref();
    if (limit) limit->ResetCounter();
  }
}

//------------------------------------------------------------------------------
void UTL_LimitTable::DecrementCounts(size_t total)
{
  for (int idx = GetNumLimits() - 1; idx >= 0; --idx) {
    UTL_LimitStruct *limit = _limits[idx].dref();
    if (limit) limit->DecrementCounter(total);
  }
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::IsSamplingEnabled() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  if (!fileHdr)
    return false;
  return fileHdr->GetSamplingEnable();
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::IsSkippingEnabled() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  if (!fileHdr)
    return false;
  return fileHdr->GetSkippingEnable();
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::SetCSVFileName(const char *filename, bool &invalidFile)
{
  bool ret = true;
  invalidFile = false;
  if (!emptyStr(filename)) {
    string fullname(ExpandPath(filename));
    if (access(fullname.c_str(), F_OK) == -1) {
      invalidFile = true; // has file name but can not access the file
      return false;
    }
  }
  else
    ret = false;

  SetCSVFile(filename);
  return ret;
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetNumGroups(const char *grpName) const
{
  if (emptyStr(grpName))
    return 0;

  int num = 0;
  int numGroups = GetNumGroups();
  for (int grp = 0; grp < numGroups; ++grp) {
    LimitTableGroup *group = GetGroup(grp);
    if (group && group->GetName() && strcmp(group->GetName(), grpName) == 0)
      ++num;
  }

  return num;
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetNumValidLimits() const
{
  // count limits which are not null
  int num = 0;
  int numLimits = GetNumLimits();
  for (int idx = 0; idx < numLimits; ++idx) {
    if (_limits[idx].dref())
      ++num;
  }

  return num;
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetLimitIndex(int id) const
{
  if (id < 0 || id >= GetNumLimits())
    return -1;

  // find index as defined in groups
  int index     = 0;
  int numGroups = GetNumGroups();
  for (int grp = 0; grp < numGroups; ++grp) {
    LimitTableGroup *group = GetGroup(grp);
    if (!group)
      continue;

    int numLimits = group->GetNumLimits();
    for (int idx = 0; idx < numLimits; ++idx) {
      if (group->GetLimitId(idx) == id) // found the id
        return index + idx;
    }

    index += numLimits;
  }

  return -1;
}

//------------------------------------------------------------------------------
UTL_LimitStruct *UTL_LimitTable::GetLimitAndIdByIndex(int index, int &id) const
{
  if (index < 0 || index >= GetNumLimits())
    return 0;

  // find index as defined in groups which could be different from GetLimitById()
  int numGroups = GetNumGroups();
  for (int grp = 0; grp < numGroups; ++grp) {
    LimitTableGroup *group = GetGroup(grp);
    if (!group)
      continue;

    int numLimits = group->GetNumLimits();
    if (index < numLimits) { // found the index
      id = group->GetLimitId(index);
      return GetLimitById(id);
    }

    index -= numLimits;
  }

  return 0;
}

//------------------------------------------------------------------------------
UTL_LimitStruct *UTL_LimitTable::AddLimit(int &index, const char *grpName, int grpNum)
{
  // this is called by object access

  index = -1;

  if (grpNum < 0) { // add to the last group
    UTL_LimitStruct *limit = AddLimit(-1, -1, true);
    index = GetNumLimits() - 1;
    return limit;
  }

  if (!grpName)
    return 0;

  // find the group index to add
  int numGroups = GetNumGroups();
  int num       = 0;
  int grpIdx    = 0;
  int limitIdx  = 0;
  for ( ; grpIdx < numGroups; ++grpIdx) {
    LimitTableGroup *group = GetGroup(grpIdx);
    if (!group)
      continue;

    limitIdx += group->GetNumLimits();
    if (group->GetName() && strcmp(group->GetName(), grpName) == 0) {
      if (num == grpNum)
        break;
      ++num;
    }
  }

  // not found matching group
  if (grpIdx == numGroups)
    return 0;

  // add limit to the group
  UTL_LimitStruct *limit = AddLimit(grpIdx, -1, true);
  if (limit)
    index = limitIdx;

  return limit;
}

//------------------------------------------------------------------------------
UTL_LimitStruct *UTL_LimitTable::GetLimitById(int id) const
{
  return (id >= 0 && id < _limits.GetSize() ? _limits[id].dref() : 0);
}

//------------------------------------------------------------------------------
LimitTableGroup *UTL_LimitTable::GetGroup(int grpIdx) const
{
  return (grpIdx >= 0 && grpIdx < GetNumGroups() ? _groups[grpIdx].dref() : 0);
}

//------------------------------------------------------------------------------
UTL_LimitStruct *UTL_LimitTable::GetLimitStruct(const BaseSymbol *obj)
{
  if (!obj || obj->GetType() != EV_LIMIT_STRUCT || emptyStr(obj->GetName()))
    return 0;

  UTL_LimitTable *limitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
  if (!limitTable)
    return 0;

  const char *name    = obj->GetName();
  int         testNum = UTL_LimitStruct::ConvToTestNum(name);
  return (testNum > 0 ? limitTable->GetLimit(testNum) : limitTable->GetLimit(name));
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetGroupIndex(const char *grpName) const
{
  if (emptyStr(grpName))
    return 0;

  // search from the last one to return last one for redundant groups
  int numGroups = GetNumGroups();
  for (int grp = numGroups - 1; grp >= 0; --grp) {
    LimitTableGroup *group = GetGroup(grp);
    if (group && group->GetName() && strcmp(group->GetName(), grpName) == 0)
      return grp;
  }

  return -1; // not found
}

//------------------------------------------------------------------------------
LimitTableGroup *UTL_LimitTable::GetLastGroup()
{
  // create no-name group if there's no group
  if (GetNumGroups() == 0)
    return AddGroup(0);

  return GetGroup(GetNumGroups() - 1);
}

//------------------------------------------------------------------------------
const char *UTL_LimitTable::GetGuardBandStr(GuardBandOption option) const
{
  switch (option) {
    case NotApplied: return "NotApplied";
    case Applied:    return "Applied";
    case Off:        return "Off";
    default:         return "Undefined";
  }
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetWidth(int num) const
{
  // find width to align the print out
  if (num < 10)     return 1;
  if (num < 100)    return 2;
  if (num < 1000)   return 3;
  if (num < 10000)  return 4;
  if (num < 100000) return 5;

  return 1;
}

//------------------------------------------------------------------------------
string UTL_LimitTable::GetLoadFromPath() const
{
  // get load from file
  const char *from = GetAioLoadFromFile();
  if (!from || !from[0])
    from = GetAIODefaultFullFilename();

  // remove file name
  std::string path(from);
  size_t pos = path.find_last_of("/");
  if (pos != std::string::npos)
    path.erase(pos);
  else
    path = ".";

  return path;
}

//------------------------------------------------------------------------------
string UTL_LimitTable::ExpandPath(const char *name) const
{
  if (name[0] == '/') // absolute path
    return name;

  // expand the relative path to be absolute
  return expandingPath(name, GetLoadFromPath().c_str()).getSafeString();
}

//------------------------------------------------------------------------------
void UTL_LimitTable::ClearLimits(bool addGroup)
{
  DeleteFileHeader();

  int numLimits = GetNumLimits();
  for (int idx = 0; idx < numLimits; ++idx)
    delete _limits[idx].dref();
  _limits.Zap();

  int numGroups = GetNumGroups();
  for (int idx = 0; idx < numGroups; ++idx)
    delete _groups[idx].dref();
  _groups.Zap();

  _columnTypes.Zap();
  _enable.Zap();
  _maxNumLimitSets = 1;

  // add no-name group
  if (addGroup)
    AddGroup(0);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::HasInvalidLimitsForCSV(IntArr &idArr) const
{
  idArr.clear();

  int numLimits = GetNumLimits();
  for (int idx = 0; idx < numLimits; ++idx) {
    UTL_LimitStruct *limit = GetLimitById(idx);
    if (limit && !limit->ValidTypeForCSV())
      idArr.push_back(idx);
  }

  return (!idArr.empty());
}

//------------------------------------------------------------------------------
void UTL_LimitTable::CheckAndThrowUnsupportedMIUFeatures() const
{
    // If we are in Inline QA mode and execution came from the miuserver level, validate unsupported features in the active LimitTable
    // 1. QA Sample Bin being set is not supported
    // 2. QA Retest Count being set is not supported
    // 3. QA Sample All Sites should always be enabled
    // If any of the above are true, throw a critical error and stop execution
    if (!tr_sp || !tr_sp->isInstanced() || EV_CURTP->GetActiveLimitTable() != ((BaseSymbol *)this) || 
        GetFileHeader() == nullptr || !GetFileHeader()->GetQAEnable())
        return;

    if (GetFileHeader()->GetQASampleBin() != nullptr)
    {
        std::string fullError = "In LimitTable: " + std::string(GetNameSafe()) + " QASampleBin is not supported if instancing is enabled.";
        tr_error_handler(ERR_XSEVERE, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, fullError.c_str());
    }
    if (GetFileHeader()->GetQASampleAllSites() == false)
    {
        std::string fullError = "In LimitTable: " + std::string(GetNameSafe()) + " QASampleAllSites must be set to true if instancing is enabled.";
        tr_error_handler(ERR_XSEVERE, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, fullError.c_str());
    }
    if (GetFileHeader()->GetQARetestCount() > 0)
    {
        std::string fullError = "In LimitTable: " + std::string(GetNameSafe()) + " QARetestCount must be set to 0 if instancing is enabled.";
        tr_error_handler(ERR_XSEVERE, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, fullError.c_str());
    }
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::GetQAEnable() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  if (!fileHdr || !fileHdr->GetQAEnable())
    return false;

  if (fileHdr->GetQAStartAfter() < 0 ||
      fileHdr->GetQAInterval() < 0 ||
      fileHdr->GetQAStopAfter() <= 0) {
    char buf[256];
    snprintf(buf, 256, "QAEnable is considered false in %s because not all "
            "QAStartAfter/QAInterval/QAStopAfter values are defined", GetFullName());
    tr_error_handler(ERR_ADVISORY, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    return false;
  }

  if (fileHdr->GetQAInterval() == 0) {
    char buf[256];
    snprintf(buf, 256, "QAEnable is considered false in %s because "
            "QAInterval is zero", GetFullName());
    tr_error_handler(ERR_ADVISORY, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    return false;
  }

  return true;
}

//------------------------------------------------------------------------------
EVO_SubFlow *UTL_LimitTable::GetQASubFlow() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  EVO_SubFlow                *subflow = (fileHdr ? fileHdr->GetQASubFlow() : 0);
  if (subflow)
    return subflow;

  // return OnStart flow if not defined
  EVO_Flow *flow = static_cast<EVO_Flow *>(EV_CURTP->GetActiveNewFlow());
  return (flow ? flow->GetEntryPoint(EVOF_ON_START) : 0);
}

//------------------------------------------------------------------------------
EVO_Bin *UTL_LimitTable::GetQADefaultBin() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  return (fileHdr ? fileHdr->GetQABin() : 0);
}

//------------------------------------------------------------------------------
EVO_Bin *UTL_LimitTable::GetQASampleBin() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  return (fileHdr ? fileHdr->GetQASampleBin() : 0);
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetQAStartAfter() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  return (fileHdr ? fileHdr->GetQAStartAfter() : 0);
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetQAInterval() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  return (fileHdr ? fileHdr->GetQAInterval() : 0);
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetQAStopAfter() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  return (fileHdr ? fileHdr->GetQAStopAfter() : 0);
}

//------------------------------------------------------------------------------
unsigned UTL_LimitTable::GetQARetestCount() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  return (fileHdr ? fileHdr->GetQARetestCount() : 0);
}

//------------------------------------------------------------------------------
void UTL_LimitTable::SetQARetestCount(unsigned count)
{
  LimitTableFileHeader *fileHdr = AddFileHeader();
  if (fileHdr)
    fileHdr->SetQARetestCount(count);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::GetQAKeepProductionPassBin() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  return (fileHdr ? fileHdr->GetQAKeepProductionPassBin() : false);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::GetQALimitsRequired() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  return (fileHdr ? fileHdr->GetQALimitsRequired() : false);
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetLimitScaleLevel() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  return (fileHdr ? (int)fileHdr->GetImprovedScaling() : _existing_obj ? 0 : 1);
}

//------------------------------------------------------------------------------
void UTL_LimitTable::SetOriginalObject(bool is_orig)
{
  _existing_obj = is_orig;
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::GetDowngradingEnable() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  return (fileHdr ? fileHdr->GetDowngradingEnable() : false);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::IsBinPrioritySoftBin() const
{
  const LimitTableFileHeader *fileHdr = GetFileHeader();
  return (fileHdr ? fileHdr->GetBinPriority() != LimitTableFileHeader::ExecutionOrder : true);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::Active() const
{
  return (this == EV_CURTP->GetActiveLimitTable());
}

//------------------------------------------------------------------------------
int UTL_LimitTable::FindCol(UTL_LimitStruct::ColumnType type, int setIdx) const
{
  return _columnTypes.FindValue(buildTypeIdx(type, setIdx));
}

//------------------------------------------------------------------------------
void UTL_LimitTable::InsertCol(int col, UTL_LimitStruct::ColumnType type, int setIdx)
{
  if (col >= 0) {
    _columnTypes.Skootch(col);
    _columnTypes[col] = buildTypeIdx(type, setIdx);
    DisableColumn(type, setIdx);
  }
}

//------------------------------------------------------------------------------
void UTL_LimitTable::SetupLimitSetCols(int setIdx)
{
  UTL_LimitStruct::ColumnType lowType, highType, binType;
  if (setIdx < 0) { // QA limits
    lowType  = UTL_LimitStruct::QALowLimit;
    highType = UTL_LimitStruct::QAHighLimit;
    binType  = UTL_LimitStruct::QABin;
  }
  else {
    lowType  = UTL_LimitStruct::LowLimit;
    highType = UTL_LimitStruct::HighLimit;
    binType  = UTL_LimitStruct::FailBin;
  }

  // insert low before high/bin
  int lowCol = FindCol(lowType,  setIdx);
  if (lowCol < 0) { // not found
    lowCol = FindCol(highType, setIdx);
    if (lowCol < 0) lowCol = FindCol(UTL_LimitStruct::FailBin, setIdx);
    InsertCol(lowCol, lowType, setIdx);
  }

  // insert high after low
  int highCol = FindCol(highType, setIdx);
  if (highCol < 0) { // not found
    highCol = lowCol + 1;
    InsertCol(highCol, highType, setIdx);
  }

  // insert bin after high
  if (FindCol(binType, setIdx) < 0) // not found
    InsertCol(highCol + 1, binType, setIdx);
}

//------------------------------------------------------------------------------
void UTL_LimitTable::SetupSamplingCols()
{
  // insert enable before startAfter/interval
  int enableCol = FindCol(UTL_LimitStruct::SampleEnable);
  if (enableCol < 0) { // not found
    enableCol = FindCol(UTL_LimitStruct::SampleStartAfter);
    if (enableCol < 0)
      enableCol = FindCol(UTL_LimitStruct::SampleInterval);
    InsertCol(enableCol, UTL_LimitStruct::SampleEnable);
  }

  // insert startAfter after enable
  int startAfterCol = FindCol(UTL_LimitStruct::SampleStartAfter);
  if (startAfterCol < 0) { // not found
    startAfterCol = enableCol + 1;
    InsertCol(startAfterCol, UTL_LimitStruct::SampleStartAfter);
  }

  // insert interval after startAfter
  if (FindCol(UTL_LimitStruct::SampleInterval) < 0) // not found
    InsertCol(startAfterCol + 1, UTL_LimitStruct::SampleInterval);
}

//------------------------------------------------------------------------------
void UTL_LimitTable::SetupCols(const std::vector<UTL_LimitStruct::ColumnType> &colTypes,
                               const std::vector<int>                         &setIdxArr,
                               int                                             maxNumSetIdx)
{
  _maxNumLimitSets = maxNumSetIdx;

  // clear
  _columnTypes.Zap();
  _enable.Zap();

  // add & enable defined columns
  bool hasQA       = false;
  bool hasSampling = false;
  int  size        = colTypes.size();
  for (int col = 0; col < size; ++col) {
    UTL_LimitStruct::ColumnType type = colTypes[col];
    _columnTypes[col] = buildTypeIdx(type, setIdxArr[col]);
    EnableColumn(type, setIdxArr[col]);

    if (isQALimitSetType(type))
      hasQA = true;
    else if (isSamplingType(type))
      hasSampling = true;
  }

  // insert & disable any missing limit set columns first
  for (int setIdx = 0; setIdx < maxNumSetIdx; ++setIdx)
    SetupLimitSetCols(setIdx);

  // insert & disable any missing QA limit set columns if defined
  if (hasQA)
    SetupLimitSetCols(-1);

  // insert & disable any missing sampling columns if defined
  if (hasSampling)
    SetupSamplingCols();

  // append & disable rest of missing columns
  int col = GetNumCols();
  for (int idx = 0; idx < UTL_LimitStruct::MaxColType; ++idx) {
    UTL_LimitStruct::ColumnType type = static_cast<UTL_LimitStruct::ColumnType>(idx);
    if (isLimitSetType(type) || isQALimitSetType(type) ||
        isSamplingType(type) || type == UTL_LimitStruct::SkipEnable)
      continue;

    int typeIdx = buildTypeIdx(type);
    if (_columnTypes.FindValue(typeIdx) < 0) { // not found
      _columnTypes[col++] = typeIdx;
      DisableColumn(type);
    }
  }
}

//------------------------------------------------------------------------------
int UTL_LimitTable::GetColTypeOffset(UTL_LimitStruct::ColumnType type, int setIdx) const
{
  if (setIdx > 0) {
    int offset = -1;
    switch (type) {
      case UTL_LimitStruct::LowLimit : offset = 0; break;
      case UTL_LimitStruct::HighLimit: offset = 1; break;
      case UTL_LimitStruct::FailBin  : offset = 2; break;
      default: return type;
    }

    // flags for multiple limit sets are stored from the MaxColType offset
    const int numLimitSetTypes = 3;
    if (setIdx < GetMaxNumLimitSets())
      return (UTL_LimitStruct::MaxColType + (setIdx - 1) * numLimitSetTypes + offset);
  }

  return type;
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::IsColumnEnabled(UTL_LimitStruct::ColumnType type, int setIdx) const
{
  int offset = GetColTypeOffset(type, setIdx);
  return (ValidEnableIndex(offset) ? _enable[offset] : true);
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::IsPrivacyColumnEnabled() const
{
  int offset = UTL_LimitStruct::ColumnType::Privacy;
  return (ValidEnableIndex(offset) ? _enable[offset] : false);
}

//------------------------------------------------------------------------------
void UTL_LimitTable::EnableColumn(UTL_LimitStruct::ColumnType type, int setIdx)
{
  int offset = GetColTypeOffset(type, setIdx);
  _enable[offset] = true;
}

//------------------------------------------------------------------------------
void UTL_LimitTable::DisableColumn(UTL_LimitStruct::ColumnType type, int setIdx)
{
  int offset = GetColTypeOffset(type, setIdx);
  _enable[offset] = false;
}

//------------------------------------------------------------------------------
UTL_LimitStruct::ColumnType UTL_LimitTable::GetColType(int col, int &setIdx) const
{
  if (col >= 0 && col < GetNumCols()) {
    int type = _columnTypes[col];
    setIdx = GetLimitSetIdx(type);
    return GetColumnType(type);
  }

  setIdx = -1;
  return UTL_LimitStruct::MaxColType;
}

//------------------------------------------------------------------------------
UTL_LimitStruct::ColumnType UTL_LimitTable::GetCellColType(int col, int &setIdx) const
{
  int num = GetNumCols();
  for (int idx = 0, cnt = 0; idx < num; ++idx) {
    UTL_LimitStruct::ColumnType type = GetColumnType(_columnTypes[idx]);

    // skip guardband cols
    if (type != UTL_LimitStruct::LowGuardBand && type != UTL_LimitStruct::HighGuardBand
        && cnt++ == col) {
        setIdx = GetLimitSetIdx(_columnTypes[idx]);
        return type;
    }
  }

  setIdx = -1;
  return UTL_LimitStruct::MaxColType;
}

//------------------------------------------------------------------------------
std::vector<std::pair<UTL_LimitStruct::ColumnType, int>> UTL_LimitTable::GetColInfo() const
{
  int num = GetNumCols();
  std::vector<std::pair<UTL_LimitStruct::ColumnType, int>> colInfo;
  colInfo.reserve(num);

  for (int idx = 0, cnt = 0; idx < num; ++idx) {
    UTL_LimitStruct::ColumnType type = GetColumnType(_columnTypes[idx]);

    // skip guardband cols
    if (type != UTL_LimitStruct::LowGuardBand && type != UTL_LimitStruct::HighGuardBand)
      colInfo.push_back(std::make_pair(type, GetLimitSetIdx(_columnTypes[idx])));
  }

  return colInfo;
}

//------------------------------------------------------------------------------
void UTL_LimitTable::NotifyChange(UIEvent event)
{
  Notify(EV_INTERTOOL, event);
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data); // uipc
  ClearTestNumberCache();
  _transactionCounter++;
}

//------------------------------------------------------------------------------
void UTL_LimitTable::NotifyChange(int grp, int row)
{
  Notify(EV_INTERTOOL, TABLE_VALUE_CHANGED, grp, row);
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data); // uipc
  ClearTestNumberCache();
  _transactionCounter++;
}

//------------------------------------------------------------------------------
void UTL_LimitTable::Init()
{
  // setup default columns
  for (int col = 0; col < UTL_LimitStruct::MaxDefaultCol; ++col) {
    UTL_LimitStruct::ColumnType type = static_cast<UTL_LimitStruct::ColumnType>(col);
    _columnTypes[col] = buildTypeIdx(type, (isLimitSetType(type) ?  0 : -1));
  }

  // add an unnamed group for tool to have something in an empty table
  AddGroup(0);

  // add an empty limit if created from tool
  if (!ev_i_am_utlrt && !ObjectProcess::instance() && !LtxSoftwareUnitTest)
    AddLimit();
}

//------------------------------------------------------------------------------
bool UTL_LimitTable::ValidEnableIndex(int index) const
{
  return (index >= 0 && index < GetNumEnables());
}

//------------------------------------------------------------------------------
boolean UTL_LimitTable::ImportCSVFile__vtl()
{
  return LoadCSVFile();
}

//------------------------------------------------------------------------------
boolean UTL_LimitTable::ExportCSVFile__vtl()
{
  return SaveCSVFile();
}

//------------------------------------------------------------------------------
// PURPOSE: If obj is being removed/overlay, need to modify the member data
void UTL_LimitTable::SetAncChange__vtl(BaseStatusObj    *obj,
                                       const EVO_Status &status,
                                       EVO_StatusData   *data)
{
   // If a sub object was renamed, send a change event
  if (status.IsChangeBitSet(EVO_Status::RenameSubObj)) {
    LTXC::UBI::Events::SendChangedEvent(this);
    return;
  }

  // if deleted or overlaid
  if (status.IsChangeBitSet(EVO_Status::DeletedSubObj) ||
      status.IsChangeBitSet(EVO_Status::ChangedSubObj)) {
    // When doing a destruct (not overlay), obj is the object being deleted.
    // However, for overlay, obj is a_NullSymbol replacing old object.
    const BaseSymbol* oldobj = (const BaseSymbol *)obj;
    const BaseSymbol* newobj = NULL;
    if (data && data->GetType() == EVO_StatusData::SubObjChange) {
      EVO_SubObjChangeData* sData = (EVO_SubObjChangeData*)data;
      oldobj = sData->GetOldSymbol();
      newobj = sData->GetNewSymbol();
    }

    if (oldobj) {
      bool updated   = false;
      int  numLimits = GetNumLimits();
      for (int idx = 0; idx < numLimits; ++idx) {
        UTL_LimitStruct *limit = _limits[idx].dref();
        if (limit)
          updated = (limit->UpdateObject(oldobj, newobj) || updated);
      }

      UTL_LimitStruct *limit = GetLimitDefault();
      if (limit)
        updated = (limit->UpdateObject(oldobj, newobj) || updated);

      LimitTableFileHeader *header = GetFileHeader();
      if (header)
        updated = header->UpdateObject(oldobj, newobj) || updated;

      if (updated) {
        NotifyChange(-1, -1);
        LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);
      }
    }
  }
}

//------------------------------------------------------------------------------
void UTL_LimitTable::SetExprChange__vtl(const EVO_Status &, const Expr *expr)
{
  // Flag dependents of the ObjectRefExpr as needing evaluation. This
  // should trigger a ParamCheck on test methods which have a limit struct as
  // a parameter because the parameter expression depends on the ObjectReExpr.
    int testNumber = expr->GetParentLookupId();
    std::string refString = UTL_LimitStruct::MakeBaseSymbolName(testNumber);
    BaseSymbol *numberRef = TR_FindSymbol(refString.c_str());
    if (numberRef)
    {
        ExprPtr objectRefExpr = numberRef->GetObjectRefExpr();
        if (objectRefExpr.dref())
            objectRefExpr->SetNeedsEval(TRUE);
    }
    UTL_LimitStruct *limitStruct = GetLimit(testNumber);
    const char* limitStructName = limitStruct ? limitStruct->GetName() : nullptr;
    if (limitStructName)
    {
        BaseSymbol *numberRef = TR_FindSymbol(limitStructName);
        if (numberRef)
        {
            ExprPtr objectRefExpr = numberRef->GetObjectRefExpr();
            if (objectRefExpr.dref())
                objectRefExpr->SetNeedsEval(TRUE);
        }
    }
}

//------------------------------------------------------------------------------
void UTL_LimitTable::DebugDump__vtl(FILE        *file,
                                    unsigned int indent,
                                    const char *) const
{
  static const char *TrueStr  = "True";
  static const char *FalseStr = "False";

  fprintf(file, "%sDebugDump of %s, %s:\n",
          EV_NS(Indent(indent)), EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetName()));

  BaseSymbol::DebugDump__vtl(file, indent);

  fprintf(file, "%sCSV File          = %s\n", EV_NS(Indent(indent + 1)),
          EV_NS(GetCSVFile() ? GetCSVFile()->GetValue(NATURAL_FORMAT) : 0));
  fprintf(file, "%sGuardBand Setting = %s\n", EV_NS(Indent(indent + 1)),
          EV_NS(GetGuardBandStr(_GBSetting)));

  if (GetFileHeader()) {
    fprintf(file, "%sFile Header:\n", EV_NS(Indent(indent + 1)));
    GetFileHeader()->DebugDump(file, indent + 2);
  }
  else
    fprintf(file, "%sFile Header       = \n", EV_NS(Indent(indent + 1)));

  if (GetLimitDefault()) {
    fprintf(file, "%sLimit Default:\n", EV_NS(Indent(indent + 1)));
    GetLimitDefault()->DebugDump(file, indent + 2);
  }
  else
    fprintf(file, "%sLimit Default     = \n", EV_NS(Indent(indent + 1)));

  fprintf(file, "%sMaxNumLimitSets   = %d\n", EV_NS(Indent(indent + 1)), _maxNumLimitSets);

  int numCols = GetNumCols();
  fprintf(file, "%sNumber of Columns = %d\n", EV_NS(Indent(indent + 1)), numCols);
  for (int idx = 0; idx < numCols; ++idx) {
    char buf[100];
    fprintf(file, "%sColumnType[%2d] = 0x%08x  : %s\n", EV_NS(Indent(indent + 2)),
            idx, _columnTypes[idx], GetTypeIdxStr(_columnTypes[idx], buf, 100));
  }

  int numEnables = GetNumEnables();
  fprintf(file, "%sEnable by ColType[%d] = ", EV_NS(Indent(indent + 1)), numEnables);
  for (int idx = 0; idx < numEnables; ++idx)
    fprintf(file, "%s%d", (idx == UTL_LimitStruct::MaxColType ? " " : ""), _enable[idx]);
  fprintf(file, "\n");

  int numLimits = GetNumLimits();
  int width     = GetWidth(numLimits);
  fprintf(file, "%sNumber of Limits = %d\n", EV_NS(Indent(indent + 1)), numLimits);
  for (int idx = 0; idx < numLimits; ++idx) {
    UTL_LimitStruct *limit = GetLimitById(idx);
    if (limit) {
      fprintf(file, "%sLimitArr[%*d]:\n", EV_NS(Indent(indent + 1)), width, idx);
      limit->DebugDump(file, indent + 2);
    }
  }

  int numGroups = GetNumGroups();
  int gwidth    = GetWidth(numGroups);
  fprintf(file, "%sNumber of Groups = %d\n", EV_NS(Indent(indent + 1)), numGroups);
  for (int grp = 0; grp < numGroups; ++grp) {
    LimitTableGroup *group = GetGroup(grp);
    if (group) {
      int numGrpLimits = group->GetNumLimits();
      fprintf(file, "%sGroup[%*d]: Name = %s, Number of Limits = %d\n",
              EV_NS(Indent(indent + 1)), gwidth, grp, EV_NS(group->GetName()), numGrpLimits);

      int width = GetWidth(numGrpLimits);
      for (int idx = 0; idx < numGrpLimits; ++idx) {
        int limitId = group->GetLimitId(idx);
        if (limitId >= 0 && limitId < numLimits)
          fprintf(file, "%s%*d: TestNumber %d [%d]\n", EV_NS(Indent(indent + 2)),
                  width, idx, GetLimitById(limitId)->GetTestNumber(), limitId);
      }
    }
  }

  fprintf(file, "%sEnd of DebugDump of %s, %s\n",
          EV_NS(Indent(indent)), EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetName()));
}

//------------------------------------------------------------------------------
const char *UTL_LimitTable::GetTypeIdxStr(int typeIdx, char *buf, int size) const
{
  const char *type;
  switch (UTL_LimitTable::GetColumnType(typeIdx)) {
    case UTL_LimitStruct::TestNum         : type = "TestNum";          break;
    case UTL_LimitStruct::Name            : type = "Name";             break;
    case UTL_LimitStruct::FailBin         : type = "Bin      ";        break;
    case UTL_LimitStruct::LowLimit        : type = "LowLimit ";        break;
    case UTL_LimitStruct::HighLimit       : type = "HighLimit";        break;
    case UTL_LimitStruct::Units           : type = "Units";            break;
    case UTL_LimitStruct::DlogText        : type = "DlogText";         break;
    case UTL_LimitStruct::SimValue        : type = "SimValue";         break;
    case UTL_LimitStruct::IncrementBy     : type = "IncrementBy";      break;
    case UTL_LimitStruct::ArrayEnd        : type = "ArrayEnd";         break;
    case UTL_LimitStruct::QALowLimit      : type = "QALowLimit";       break;
    case UTL_LimitStruct::QAHighLimit     : type = "QAHighLimit";      break;
    case UTL_LimitStruct::QABin           : type = "QABin";            break;
    case UTL_LimitStruct::SkipEnable      : type = "SkipEnable";       break;
    case UTL_LimitStruct::SampleEnable    : type = "SampleEnable";     break;
    case UTL_LimitStruct::SampleStartAfter: type = "SampleStartAfter"; break;
    case UTL_LimitStruct::SampleInterval  : type = "SampleInterval";   break;
    case UTL_LimitStruct::LowGuardBand    : type = "LowGuardBand";     break;
    case UTL_LimitStruct::HighGuardBand   : type = "HighGuardBand";    break;
    case UTL_LimitStruct::Privacy         : type = "Privacy";          break;
    default                               : type = "Undefined";        break;
  }

  int setIdx = UTL_LimitTable::GetLimitSetIdx(typeIdx);
  if (setIdx < 0)
    snprintf(buf, size, "%s", type);
  else
    snprintf(buf, size, "%s %d", type, setIdx);

  return buf;
}

//------------------------------------------------------------------------------
void UTL_LimitTable::ResetPerSiteFails()
{
    LTXC::GetNonSamplingFails().reset();
    
    // reset all the limit structs in this table.
    for (int idx = GetNumLimits() - 1; idx >= 0; --idx) {
	UTL_LimitStruct *limit = _limits[idx].dref();
	if (limit) {
	    limit->ResetPerSiteFails();
	}
    }
}


  // Get the privacy flag for the LimitStruct in which this expression is found
stgcore::Privacy UTL_LimitTable::GetPrivacyForExpression(const Expr* ee)
{
    if (ee)
    {
        UTL_LimitStruct *limitStruct = nullptr;
        try
        {
            // Expression name is limitTableName.limitStructName.limitName
            // parse out the limitStructName
            std::string exprName = ee->GetName() ?: "";
            string testNumberStr = exprName.substr(exprName.find_first_of('.') + 1);
            testNumberStr = testNumberStr.substr(0, testNumberStr.find_first_of('.'));
            int testNumber = -1;
            if (sscanf(testNumberStr.c_str(), "__T%d", &testNumber) == 1 && testNumber > 0)
                limitStruct = GetLimit(testNumber);
        }
        catch(std::exception&)
        {
        }
        // Use the default limitStruct if we can't match a limitStruct by test number
       if (!limitStruct)
            limitStruct = GetLimitDefault();

        if (limitStruct)
            return limitStruct->GetDerivedPrivacy();
    }
    return GetDerivedPrivacy();
}

bool UTL_LimitTable::HasPrivateUserPrivacyBlock() const
{
    int numGrps = GetNumGroups();
    for (int gIdx = 0; gIdx < numGrps; ++gIdx)
    {
        LimitTableGroup *grp = GetGroup(gIdx);
        if (grp)
        {
            int num = grp->GetNumLimits();
            for (int idx = 0; idx < num; ++idx)
            {
                UTL_LimitStruct *limit = grp->GetLimit(idx);
                if (limit && limit->GetUserPrivacy() == stgcore::Privacy::Private)
                    return true;
            }
        }
    }
    return false;
}

bool UTL_LimitTable::HasUserPrivacyLimits() const
{
    // this is to determine whether to save the privacy column to csv file or not
    int numGrps = GetNumGroups();
    for (int gIdx = 0; gIdx < numGrps; ++gIdx)
    {
        LimitTableGroup *grp = GetGroup(gIdx);
        if (grp)
        {
            int num = grp->GetNumLimits();
            for (int idx = 0; idx < num; ++idx)
            {
                UTL_LimitStruct *limit = grp->GetLimit(idx);
                if (limit && (limit->GetUserPrivacy() != stgcore::Privacy::Inherit ||
                              limit->GetDerivedPrivacy() == stgcore::Privacy::Private))
                    return true;
            }
        }
    }
    return false;
}

bool UTL_LimitTable::MatchCSVFile(const std::string& csvfile, bool& isPrivate)
{
    isPrivate = false;
    bool                     found   = false;
    std::vector<BaseSymbol*> objects = EV_GetObjectPtrVector(EV_LIMIT_TABLE);
    for (auto obj: objects)
    {
        std::string fullname = static_cast<UTL_LimitTable*>(obj)->GetCSVFileName(true);
        if (fullname.empty() || bfs::weakly_canonical(fullname) != bfs::weakly_canonical(csvfile))
            continue;

        found = true;
        if (obj->GetDerivedPrivacy() == stgcore::Privacy::Private)
        {
            isPrivate = true;
            break;
        }
    }

    return found;
}

//------------------------------------------------------------------------------
boolean UTL_LimitTable::ParseAndLoad__vtl()
{
   // Is here just in case, wrapper is not used.
   return FALSE;
}

//------------------------------------------------------------------------------
unsigned int UTL_LimitTable::GetTransactionCount() const
{
    return _transactionCounter;
}

//------------------------------------------------------------------------------
void initializeTestLimitResults()
{
  UTL_LimitTable *limitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
  if (limitTable)
    limitTable->InitTestResult();
}


//------------------------------------------------------------------------------
// Global bitset used to store NonSampling Fails Per Site
namespace LTXC {
    std::bitset<UTL::MAX_SUPPORTED_SITES> & GetNonSamplingFails()
    {
	static std::bitset<UTL::MAX_SUPPORTED_SITES> * instance = new std::bitset<UTL::MAX_SUPPORTED_SITES>;  // UTL::MAX_SUPPORTED_SITES defined in UnisonGlobals.h
	return *instance;	
    } 
}
