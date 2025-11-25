////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "UTL_LimitTable.h"

namespace {
  const char *ClassName = "UTL_LimitTable";
  const char *On        = "on";
  const char *Off       = "off";

  // index to the cell callback functions (see UTL_LimitStruct::ColumnType)
  enum CallbackIndex { GroupName = UTL_LimitStruct::MaxToolCol, ColumnLabel };

  // indexed by CallbackIndex (see UTL_LimitStruct::ColumnType)
  const char *CellLabels[] = { "Test Num", "Name", "Low Limit", "High Limit", "Bin",
                               "Units", "Datalog Text", "Sim Value",
                               "Increment By", "Array End",
                               "QA Low Limit", "QA High Limit", "QA Bin",
                               "Skipping Enable", "Sampling Enable",
                               "Sampling StartAfter", "Sampling Interval" };

  UTL_StaticCellInfo noCell = { 
      -1, -1, UTL_ToolCellInfo::NO_CELL, UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, -1 };

  // the first col of first row for group name
  UTL_StaticCellInfo grpCellInfo = { 
     -1, -1, UTL_ToolCellInfo::LABEL, UTL_ToolCellInfo::COLLAPSIBLE, ClassName, GroupName };

  // data cells indexed by CallbackIndex
  UTL_StaticCellInfo dataCellInfo[] = {
    { UTL_LimitStruct::TestNum,          -1, UTL_ToolCellInfo::STRING,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::TestNum },
    { UTL_LimitStruct::Name,             -1, UTL_ToolCellInfo::STRING,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::Name },
    { UTL_LimitStruct::LowLimit,         -1, UTL_ToolCellInfo::EXPR,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::LowLimit },
    { UTL_LimitStruct::HighLimit,        -1, UTL_ToolCellInfo::EXPR,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::HighLimit },
    { UTL_LimitStruct::FailBin,          -1, UTL_ToolCellInfo::OBJECT,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::FailBin },
    { UTL_LimitStruct::Units,            -1, UTL_ToolCellInfo::STRING,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::Units },
    { UTL_LimitStruct::DlogText,         -1, UTL_ToolCellInfo::STRING,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::DlogText },
    { UTL_LimitStruct::SimValue,         -1, UTL_ToolCellInfo::EXPR,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::SimValue },
    { UTL_LimitStruct::IncrementBy,      -1, UTL_ToolCellInfo::ENUM,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::IncrementBy },
    { UTL_LimitStruct::ArrayEnd,         -1, UTL_ToolCellInfo::BOOL,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::ArrayEnd },
    { UTL_LimitStruct::QALowLimit,       -1, UTL_ToolCellInfo::EXPR,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::QALowLimit },
    { UTL_LimitStruct::QAHighLimit,      -1, UTL_ToolCellInfo::EXPR,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::QAHighLimit },
    { UTL_LimitStruct::QABin,            -1, UTL_ToolCellInfo::OBJECT,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::QABin },
    { UTL_LimitStruct::SkipEnable,       -1, UTL_ToolCellInfo::BOOL,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::SkipEnable },
    { UTL_LimitStruct::SampleEnable,     -1, UTL_ToolCellInfo::BOOL,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::SampleEnable },
    { UTL_LimitStruct::SampleStartAfter, -1, UTL_ToolCellInfo::STRING,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::SampleStartAfter },
    { UTL_LimitStruct::SampleInterval,   -1, UTL_ToolCellInfo::STRING,
              UTL_ToolCellInfo::INPUT_VALUE, ClassName, UTL_LimitStruct::SampleInterval }
  };


  //------------------------------------------------------------------------------
  bool convToInt(int &val, const char *str)
  {
    if (str && str[0] != '\0') {
      val = atoi(str);
      char buf[128];
      sprintf(buf, "%d", val);
      if (strcmp(buf, str) != 0) // invalid number
        return false;
    }

    return true;
  }

  //------------------------------------------------------------------------------
  bool convToBool(bool &val, const char *str)
  {
    if (!str)
      return false;

    if (strcmp(str, On) == 0)
      val = true;
    else if (strcmp(str, Off) == 0)
      val = false;
    else
      return false;

    return true;
  }

  //------------------------------------------------------------------------------
  const char *getGroupName(const UTC_CallbackArgs &args)
  {
    LimitTableGroup *group = static_cast<LimitTableGroup *>(args.GetObject());
    return (group ? group->GetName() : 0);
  }

  //------------------------------------------------------------------------------
  bool setGroupName(const UTC_CallbackArgs &args)
  {
    LimitTableGroup *group = static_cast<LimitTableGroup *>(args.GetObject());
    return (group ? group->SetName(args.GetString(), args.GetIndex1(), args.GetIndex2())
                  : false);
  }

  //------------------------------------------------------------------------------
  const char *getCellLabel(const UTC_CallbackArgs &args)
  {
    int index  = args.GetIndex1();
    if (index < 0 && index >= UTL_LimitStruct::MaxToolCol)
      return 0;

    int setIdx = args.GetIndex2();
    if (setIdx < 0)
      return CellLabels[index];

    // build limit set name
    char buf[128];
    sprintf(buf, "%s %c", CellLabels[index], 'A' + setIdx);
    return EV_Buffer::Submit(buf);
  }

  //------------------------------------------------------------------------------
  const char *getTestNum(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (limit && limit->GetTestNumber() > 0) {
      char buf[128];
      sprintf(buf, "%d", limit->GetTestNumber());
      return EV_Buffer::Submit(buf);
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  bool setTestNum(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    int val = 0;
    if (!limit || !convToInt(val, args.GetString()))
      return false;

    limit->SetTestNumber(val, true, args.GetIndex1(), args.GetIndex2());
    return true;
  }

  //------------------------------------------------------------------------------
  const char *getLowLimitStr(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetLowLimitStr(args.GetDisplayMode(), args.GetIndex2()) : 0);
  }

  //------------------------------------------------------------------------------
  Expr *getLowLimit(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetLowLimit(args.GetIndex2()) : 0);
  }

  //------------------------------------------------------------------------------
  bool setLowLimit(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (limit) {
      limit->SetLowLimit(args.GetString(), args.GetIndex3(),
                         args.GetIndex1(), args.GetIndex2());
      return true;
    }
    return false;
  }

  //------------------------------------------------------------------------------
  const char *getHighLimitStr(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetHighLimitStr(args.GetDisplayMode(), args.GetIndex2()) : 0);
  }

  //------------------------------------------------------------------------------
  Expr *getHighLimit(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetHighLimit(args.GetIndex2()) : 0);
  }

  //------------------------------------------------------------------------------
  bool setHighLimit(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (limit) {
      limit->SetHighLimit(args.GetString(), args.GetIndex3(),
                          args.GetIndex1(), args.GetIndex2());
      return true;
    }
    return false;
  }

  //------------------------------------------------------------------------------
  const char *getSimValueStr(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetSimValueStr(args.GetDisplayMode()) : 0);
  }

  //------------------------------------------------------------------------------
  Expr *getSimValue(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetSimValue() : 0);
  }

  //------------------------------------------------------------------------------
  bool setSimValue(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (limit) {
      limit->SetSimValue(args.GetString(), args.GetIndex1(), args.GetIndex2());
      return true;
    }
    return false;
  }

  //------------------------------------------------------------------------------
  const char *getUnits(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetUnits() : 0);
  }

  //------------------------------------------------------------------------------
  bool setUnits(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (limit) {
      limit->SetUnits(args.GetString(), args.GetIndex1(), args.GetIndex2());
      return true;
    }
    return false;
  }

  //------------------------------------------------------------------------------
  const char *getDlogText(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetDlogText() : 0);
  }

  //------------------------------------------------------------------------------
  bool setDlogText(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (limit) {
      limit->SetDlogText(args.GetString(), args.GetIndex1(), args.GetIndex2());
      return true;
    }
    return false;
  }

  //------------------------------------------------------------------------------
  const char *getName(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetName() : 0);
  }

  //------------------------------------------------------------------------------
  bool setName(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (limit) {
      limit->SetName(args.GetString(), args.GetIndex1(), args.GetIndex2());
      return true;
    }
    return false;
  }

  //------------------------------------------------------------------------------
  const char *getFailBinName(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (limit) {
      EVO_Bin *bin = limit->GetFailBin(args.GetIndex2());
      if (bin)
        return bin->GetName();
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  const BaseSymbol *getFailBin(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetFailBin(args.GetIndex2()) : 0);
  }

  //------------------------------------------------------------------------------
  ev_type getBinType(const UTC_CallbackArgs &args)
  {
    return EV_BIN;
  }

  //------------------------------------------------------------------------------
  bool setFailBin(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->SetFailBin(args.GetString(), args.GetIndex3(),
                                      args.GetIndex1(), args.GetIndex2()) : false);
  }

  //------------------------------------------------------------------------------
  const char *getIncrementBy(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (UTL_LimitStruct::GetIncStr(limit ? limit->GetIncrement() : UTL_LimitStruct::NoInc));
  }

  //------------------------------------------------------------------------------
  bool setIncrementBy(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (!limit || !args.GetString())
      return false;

    UTL_LimitStruct::IncrementType inc;
    const char *str = args.GetString();
    if (strcmp(str, UTL_LimitStruct::GetIncStr(UTL_LimitStruct::NoInc)) == 0)
      inc = UTL_LimitStruct::NoInc;
    else if (strcmp(str, UTL_LimitStruct::GetIncStr(UTL_LimitStruct::IncByTestNum)) == 0)
      inc = UTL_LimitStruct::IncByTestNum;
    else if (strcmp(str, UTL_LimitStruct::GetIncStr(UTL_LimitStruct::IncByLimitStruct)) == 0)
      inc = UTL_LimitStruct::IncByLimitStruct;
    else
      return false;

    limit->SetIncrement(inc, args.GetIndex1(), args.GetIndex2());
    return true;
  }

  //------------------------------------------------------------------------------
  const char *getArrayEnd(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit && limit->GetArrayEnd() ? On : Off);
  }

  //------------------------------------------------------------------------------
  bool setArrayEnd(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    bool inc;
    if (!limit || !convToBool(inc, args.GetString()))
      return false;

    limit->SetArrayEnd(inc, args.GetIndex1(), args.GetIndex2());
    return true;
  }

  //------------------------------------------------------------------------------
  const char *getQALowLimitStr(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetQALowLimitStr(args.GetDisplayMode()) : 0);
  }

  //------------------------------------------------------------------------------
  Expr *getQALowLimit(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetQALowLimit() : 0);
  }

  //------------------------------------------------------------------------------
  bool setQALowLimit(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (limit) {
      limit->SetQALowLimit(args.GetString(), args.GetIndex1(), args.GetIndex2());
      return true;
    }
    return false;
  }

  //------------------------------------------------------------------------------
  const char *getQAHighLimitStr(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetQAHighLimitStr(args.GetDisplayMode()) : 0);
  }

  //------------------------------------------------------------------------------
  Expr *getQAHighLimit(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetQAHighLimit() : 0);
  }

  //------------------------------------------------------------------------------
  bool setQAHighLimit(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (limit) {
      limit->SetQAHighLimit(args.GetString(), args.GetIndex1(), args.GetIndex2());
      return true;
    }
    return false;
  }

  //------------------------------------------------------------------------------
  const char *getQABinName(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (limit) {
      EVO_Bin *bin = limit->GetQABin();
      if (bin)
        return bin->GetName();
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  const BaseSymbol *getQABin(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->GetQABin() : 0);
  }

  //------------------------------------------------------------------------------
  bool setQABin(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit ? limit->SetQABin(args.GetString(), args.GetIndex1(), args.GetIndex2()) : false);
  }

  //------------------------------------------------------------------------------
  const char *getSkippingEnable(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit && limit->GetSkippingEnable() ? On : Off);
  }

  //------------------------------------------------------------------------------
  bool setSkippingEnable(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    bool enable;
    if (!limit || !convToBool(enable, args.GetString()))
      return false;

    limit->SetSkippingEnable(enable, args.GetIndex1(), args.GetIndex2());
    return true;
  }

  //------------------------------------------------------------------------------
  const char *getSamplingEnable(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    return (limit && limit->GetSamplingEnable() ? On : Off);
  }

  //------------------------------------------------------------------------------
  bool setSamplingEnable(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    bool enable;
    if (!limit || !convToBool(enable, args.GetString()))
      return false;

    limit->SetSamplingEnable(enable, args.GetIndex1(), args.GetIndex2());
    return true;
  }

  //------------------------------------------------------------------------------
  const char *getSamplingStartAfter(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (limit && limit->GetSamplingStartAfter() >= 0) {
      char buf[128];
      sprintf(buf, "%d", limit->GetSamplingStartAfter());
      return EV_Buffer::Submit(buf);
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  bool setSamplingStartAfter(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    int val = 0;
    if (!limit || !convToInt(val, args.GetString()))
      return false;

    limit->SetSamplingStartAfter(val, args.GetIndex1(), args.GetIndex2());
    return true;
  }

  //------------------------------------------------------------------------------
  const char *getSamplingInterval(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    if (limit && limit->GetSamplingInterval() >= 0) {
      char buf[128];
      sprintf(buf, "%d", limit->GetSamplingInterval());
      return EV_Buffer::Submit(buf);
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  bool setSamplingInterval(const UTC_CallbackArgs &args)
  {
    UTL_LimitStruct *limit = static_cast<UTL_LimitStruct *>(args.GetObject());
    int val = 0;
    if (!limit || !convToInt(val, args.GetString()))
      return false;

    limit->SetSamplingInterval(val, args.GetIndex1(), args.GetIndex2());
    return true;
  }
};


//------------------------------------------------------------------------------
void UTL_LimitTable::BuildCellMatrix()
{
  // return if already built
  if (!_dirty)
    return;

  _dirty = false;

  _cellMatrix.Clear(); // clear all rows

  // count # of columns
  int numCols = 0;
  int num     = GetNumCols();
  for (int idx = 0, col = 0; idx < num; ++idx) {
    if (_columnTypes[idx] < UTL_LimitStruct::MaxToolCol) // to skip guardbands
      ++numCols;
  }

  // add 3 rows
  _cellMatrix.InsertRow(0, numCols);
  _cellMatrix.InsertRow(1, numCols);
  _cellMatrix.InsertRow(2, numCols);

  // add cells
  for (int idx = 0, col = 0; idx < num; ++idx) {
    int typeIdx = _columnTypes[idx];
    int type    = GetColumnType(typeIdx);
    if (type >= UTL_LimitStruct::MaxToolCol) // skip guardbands
      continue;

    int setIdx = GetLimitSetIdx(typeIdx);

    // row 1: group name
    _cellMatrix.AddCellInfo(0, col, (col == 0 ? grpCellInfo : noCell));

    // row 2: column name
    UTL_StaticCellInfo labelInfo = { type, setIdx, UTL_ToolCellInfo::LABEL, 
                                     UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColumnLabel };
    _cellMatrix.AddCellInfo(1, col, labelInfo);

    // row 3: data cell
    switch (type) {
      case UTL_LimitStruct::LowLimit:
      case UTL_LimitStruct::HighLimit: {
        UTL_StaticCellInfo cellInfo = { type, setIdx, UTL_ToolCellInfo::EXPR,
                                        UTL_ToolCellInfo::INPUT_VALUE, ClassName, type };
        _cellMatrix.AddCellInfo(2, col, cellInfo);
        break;
      }

      case UTL_LimitStruct::FailBin: {
        UTL_StaticCellInfo cellInfo = { type, setIdx, UTL_ToolCellInfo::OBJECT,
                                        UTL_ToolCellInfo::INPUT_VALUE, ClassName, type };
        _cellMatrix.AddCellInfo(2, col, cellInfo);
        break;
      }

      default:
        _cellMatrix.AddCellInfo(2, col, dataCellInfo[type]);
        break;
    }

    ++col;
  }
}

//------------------------------------------------------------------------------
void UTL_LimitTable::InitCellCallbackFuncs()
{
  // return if already created
  if (UTC_CallbackFuncs::GetFuncs(ClassName, 0))
    return;

  // creating sequence should match with CallbackIndex
  const char *cn = ClassName;
  new UTC_CallbackFuncs(cn, getTestNum,        0,              0, 0, 0, 0, 0, setTestNum);
  new UTC_CallbackFuncs(cn, getName,           0,              0, 0, 0, 0, 0, setName);
  new UTC_CallbackFuncs(cn, getLowLimitStr,    getLowLimit,    0, 0, 0, 0, 0, setLowLimit);
  new UTC_CallbackFuncs(cn, getHighLimitStr,   getHighLimit,   0, 0, 0, 0, 0, setHighLimit);
  new UTC_CallbackFuncs(cn, getFailBinName,    0,              0, 0, 0,
                            getFailBin, getBinType, setFailBin);
  new UTC_CallbackFuncs(cn, getUnits,          0,              0, 0, 0, 0, 0, setUnits);
  new UTC_CallbackFuncs(cn, getDlogText,       0,              0, 0, 0, 0, 0, setDlogText);
  new UTC_CallbackFuncs(cn, getSimValueStr,    getSimValue,    0, 0, 0, 0, 0, setSimValue);
  new UTC_CallbackFuncs(cn, getIncrementBy,    0,              0, 0, 0, 0, 0, setIncrementBy);
  new UTC_CallbackFuncs(cn, getArrayEnd,       0,              0, 0, 0, 0, 0, setArrayEnd);
  new UTC_CallbackFuncs(cn, getQALowLimitStr,  getQALowLimit,  0, 0, 0, 0, 0, setQALowLimit);
  new UTC_CallbackFuncs(cn, getQAHighLimitStr, getQAHighLimit, 0, 0, 0, 0, 0, setQAHighLimit);
  new UTC_CallbackFuncs(cn, getQABinName,      0,              0, 0, 0,
                            getQABin, getBinType, setQABin);
  new UTC_CallbackFuncs(cn, getSkippingEnable, 0,              0, 0, 0, 0, 0, setSkippingEnable);
  new UTC_CallbackFuncs(cn, getSamplingEnable, 0,              0, 0, 0, 0, 0, setSamplingEnable);
  new UTC_CallbackFuncs(cn, getSamplingStartAfter,
                            0,          0, 0, 0, 0, 0, setSamplingStartAfter);
  new UTC_CallbackFuncs(cn, getSamplingInterval,
                            0,          0, 0, 0, 0, 0, setSamplingInterval);
  new UTC_CallbackFuncs(cn, getGroupName,      0,              0, 0, 0, 0, 0, setGroupName);
  new UTC_CallbackFuncs(cn, getCellLabel);
}

//------------------------------------------------------------------------------
const char **UTL_LimitTable::GetCellLabels()
{
  return CellLabels;
}

//------------------------------------------------------------------------------
const UTL_StaticCellInfo *UTL_LimitTable::GetDataRowCellInfo()
{
  return dataCellInfo;
}
