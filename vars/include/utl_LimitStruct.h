////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#ifndef UTL_LIMITSTRUCT_H
#define UTL_LIMITSTRUCT_H

#include <string>
#include "PrimitiveArrays.hxx"
#include "BaseObjSupport.h"

class UTL_LimitTable;
class UTL_LimitStruct;
class Expr;
class BaseSymbol;
class LocalLimitStruct;

//------------------------------------------------------------------------------
class utl_LimitStruct : public utl_BasicObj
{
public:
  utl_LimitStruct();
  utl_LimitStruct(int testNum);
  utl_LimitStruct(const char *name);
  ~utl_LimitStruct();

  utl_LimitStruct &operator=(int testNum);
  utl_LimitStruct &operator=(const char *name);
  utl_LimitStruct &operator=(const utl_LimitStruct &limitStruct);

  bool operator==(const utl_LimitStruct &limitStruct) const;

  const UTL::StringS GetText() const { return utl_BasicObj::GetText(); }
  void               Print() const   { return utl_BasicObj::Print(); }
  void               Reclaim()       { delete this; }
  void               CopyContent(const utl_BasicObj &ot);
  bool               Valid() const   { return (_local || GetLimitStruct(false)); }
  const char *       GetVMName() const;
  bool               VMEqual(const utl_BasicObj &) const;
  bool               BaseSymbolDefined() const { return true; }
  BaseSymbol        *GetBaseSymbol(bool activeOnly) const;

  UTL::IntS      GetTestNumber() const;
  void           SetTestNumber(const UTL::IntS &testNum);

  UTL::BasicVar  GetLowLimit(int index = 0) const;
  void           SetLowLimit(const UTL::BasicVar &var, int index = 0);

  UTL::BasicVar  GetHighLimit(int index = 0) const;
  void           SetHighLimit(const UTL::BasicVar &var, int index = 0);

  UTL::StringS   GetUnits() const;
  void           SetUnits(const UTL::StringS &units);

  UTL::StringS   GetDlogText() const;
  void           SetDlogText(const UTL::StringS &text);

  UTL::Object    GetFailBin(int index = 0) const;
  void           SetFailBin(const UTL::Bin &bin, int index = 0);

  // ILQA:


  UTL::BasicVar  GetQALowLimit() const;
  void           SetQALowLimit(const UTL::BasicVar &var);

  UTL::BasicVar  GetQAHighLimit() const;
  void           SetQAHighLimit(const UTL::BasicVar &var);

  UTL::Object    GetQABin() const;
  void           SetQABin(const UTL::Bin &bin);



  UTL::StringS   GetName() const;
  void           SetName(const UTL::StringS &name);

  UTL::BasicVar  GetSimulateValue() const;
  void           SetSimulateValue(const UTL::BasicVar &var);

  UTL::LimitStructIncS GetIncrement() const;
  void           SetIncrement(const UTL::LimitStructIncS &inc);

  bool           GetArrayEnd() const;
  void           SetArrayEnd(bool end);

  UTL::TMResultM GetResult() const;
  void           SetResult(const UTL::TMResultM &); // for UTL_DLOG
  void           UpdateResult(const UTL::TMResultM &); // for UTL_DLOG

  int            GetNumberOfLimitSets() const;

  bool           GetSkippingEnable() const;
  void           SetSkippingEnable(bool enable);

  bool           GetSamplingEnable() const;
  void           SetSamplingEnable(bool enable);

  UTL::UnsignedS GetSamplingStartAfter() const;
  void           SetSamplingStartAfter(const UTL::UnsignedS &val);

  UTL::UnsignedS GetSamplingInterval() const;
  void           SetSamplingInterval(const UTL::UnsignedS &val);

  bool           Activated() const;
  void           ResetCounter();
  void           SetTestFail(bool value);

  static utl_LimitStruct *ObtainObj()                 { return new utl_LimitStruct(); }
  static utl_LimitStruct *ObtainObj(int testNum)      { return new utl_LimitStruct(testNum); }
  static utl_LimitStruct *ObtainObj(const char *name) { return new utl_LimitStruct(name); }

  using utl_BasicObj::GetHandle; // to overload not hide
  static UTL::hdr_handle GetHandle(const char *name)
                         { return ObtainObj(name)->GetHandle(UTL::OBJ_LIMIT_STRUCT); }

  const LocalLimitStruct *GetLocal() const { return _local; }
  UTL_LimitStruct *GetLimitStruct(bool reportErr = true) const;

  // to setup limit structs from inactive limit table
  // assumes always called by a new utl_LimitStruct
  void Setup(int testNum,
             const UTL::hdr_handle &limitTblHD, const UTL_LimitTable &limitTable);
  void Setup(const char *name,
             const UTL::hdr_handle &limitTblHD, const UTL_LimitTable &limitTable);
  void SetupByIndex(int index,
             const UTL::hdr_handle &limitTblHD, const UTL_LimitTable &limitTable);
  void SetupDefault(const UTL::hdr_handle &limitTblHD);

  // set to LocalLimitStruct
  void SetupLocal(int testNum, const UTL::BasicVar &low, const UTL::BasicVar &high,
                  const UTL::StringS &units, const UTL::Bin &failBin);
  void SetupLocal(const utl_LimitStruct &limitStruct);

  // load to UTL_LimitStruct
  void LoadLimit(UTL_LimitStruct &limit, bool dflt = false) const;

  // for UTL_DLOG support
  int  GetLimitStructIndex() const;
  bool Active() const;

private:
  // disallow implicit methods
  utl_LimitStruct(const utl_LimitStruct &limit);

  void Clear(bool local = false);
  UTL_LimitStruct *UpdateActiveIndices(bool reportErr = true);
  UTL_LimitStruct *UpdateLimitIdx(const UTL_LimitTable &limitTable,
                                  bool reportErr = true, int index = -1);

  // to reference UTL_LimitStruct: mutually exclusive with _local
  hdr_index_type _limitTableIdx; // index to BaseSymbol global lookup
  int            _limitIdx;      // index to the UTL_LimitStruct array in UTL_LimitTable
  int            _testNum;       // test number used to create, if 0 created by name
  std::string    _name;          // limit struct name used to create
  bool           _active;        // true if created from an active limit table
  bool           _default;       // true if referencing default limit struct
                                 // only _limitTableIdx is used if default

  // to create a LimitStruct local to object access
  LocalLimitStruct *_local;
};

//------------------------------------------------------------------------------
class LocalLimitStruct
{
public:
  LocalLimitStruct(int testNum, const UTL::BasicVar &low, const UTL::BasicVar &high,
                   const UTL::StringS &units, const UTL::Bin &failBin);
  LocalLimitStruct(const LocalLimitStruct &local);
  LocalLimitStruct(const utl_LimitStruct &limitStruct);
  LocalLimitStruct &operator=(const LocalLimitStruct &local);
  LocalLimitStruct &operator=(const utl_LimitStruct &limitStruct);
  ~LocalLimitStruct() {}

  void Copy(int testNum, const UTL::BasicVar &low, const UTL::BasicVar &high,
            const UTL::StringS &units, const UTL::Bin &failBin);
  void Load(UTL_LimitStruct &limit, bool dflt) const;

  size_t GetNumberOfLimitSets() const                          { return _limits.size(); }

  UTL::IntS      GetTestNumber() const                         { return _testNum; }
  void           SetTestNumber(const UTL::IntS &testNum)       { _testNum = testNum; }

  UTL::BasicVar  GetLowLimit(size_t it) const                       { return _limits[it].Low; }
  void           SetLowLimit(size_t it, const UTL::BasicVar &var)   { Resize(it+1); _limits[it].Low = var; }

  UTL::BasicVar  GetHighLimit(size_t it) const                      { return _limits[it].High; }
  void           SetHighLimit(size_t it, const UTL::BasicVar &var)  { Resize(it+1); _limits[it].High = var; }

  UTL::StringS   GetUnits() const                              { return _units; }
  void           SetUnits(const UTL::StringS &units)           { _units = units; }

  UTL::StringS   GetDlogText() const                           { return _dlogText; }
  void           SetDlogText(const UTL::StringS &text)         { _dlogText = text; }

  UTL::Object    GetBin(size_t it) const                       { return _limits[it].Bin; }
  void           SetBin(size_t it, const UTL::Object &bin)     { Resize(it+1); _limits[it].Bin = bin; }

  // ILQA
  UTL::BasicVar  GetQALowLimit() const                         { return _ILQA.Low; }
  void           SetQALowLimit(const UTL::BasicVar &var)       { _ILQA.Low = var; }

  UTL::BasicVar  GetQAHighLimit() const                        { return _ILQA.High; }
  void           SetQAHighLimit(const UTL::BasicVar &var)      { _ILQA.High = var; }

  UTL::Object    GetQABin() const                              { return _ILQA.Bin; }
  void           SetQABin(const UTL::Object &bin)              { _ILQA.Bin = bin; }


  UTL::StringS   GetName() const                               { return _name; }
  void           SetName(const UTL::StringS &name)             { _name = name; }

  UTL::BasicVar  GetSimulateValue() const                      { return _simValue; }
  void           SetSimulateValue(const UTL::BasicVar &var)    { _simValue = var; }

  UTL::LimitStructIncS GetIncrement() const                    { return _inc; }
  void           SetIncrement(const UTL::LimitStructIncS &inc) { _inc = inc; }

  bool           GetArrayEnd() const                           { return _arrEnd; }
  void           SetArrayEnd(bool end)                         { _arrEnd = end; }

  UTL::TMResultM GetResult() const                             { return _testResult; }
  void           SetResult(const UTL::TMResultM &res)          { _testResult = res; }
  void           UpdateResult(const UTL::TMResultM &res)       { _testResult = res; }

  bool           GetSkippingEnable() const                     { return false; }
  void           SetSkippingEnable(bool enable)                { SetEnableFlag(enable, true); }

  bool           GetSamplingEnable() const                     { return false; }
  void           SetSamplingEnable(bool enable)                { SetEnableFlag(enable, false); }

  UTL::UnsignedS GetSamplingStartAfter() const                    { return _sampleStartAfter; }
  void           SetSamplingStartAfter(const UTL::UnsignedS &val) { _sampleStartAfter = val; }

  UTL::UnsignedS GetSamplingInterval() const                      { return _sampleInterval; }
  void           SetSamplingInterval(const UTL::UnsignedS &val)   { _sampleInterval = val; }

private:
  void SetDefault();
  void SetEnableFlag(bool enable, bool skipping) const;

  void Resize(size_t size)
  {
    _limits.resize(size);
  }

  struct LimitSet
  {
    LimitSet();
    LimitSet(UTL::BasicVar const & low,
             UTL::BasicVar const & high,
             UTL::Object const & bin)
      : Low(low),
        High(high),
        Bin(bin)
    {
    }
    UTL::BasicVar Low, High;
    // This should be a UTL::Bin. To do this, this code would move to libobjects
    // but this is being done in a U4 based branch, and clearcase does not support
    // moving files between vobs
    UTL::Object Bin;
  };
  std::vector<LimitSet> _limits;

  int                  _testNum;
  UTL::StringS         _name;
  UTL::BasicVar        _simValue;
  UTL::StringS         _units;
  UTL::StringS         _dlogText;
  UTL::LimitStructIncS _inc;
  bool                 _arrEnd;
  UTL::TMResultM       _testResult;

  LimitSet             _ILQA;
  UTL::UnsignedS       _sampleStartAfter;
  UTL::UnsignedS       _sampleInterval;
};

//------------------------------------------------------------------------------
namespace LimitUtil
{
  // return true if var is valid type
  bool validType(const UTL::BasicVar &var, const char *paramName);

  // scale var value if units is scalable and var's type is Float
  void scaleValue(UTL::BasicVar &var, const UTL::StringS &units);

  // convert Expr to BasicVar and apply guardband if necessary
  UTL::BasicVar convExprToBasicVar(Expr                 *expr,
                                   const char           *msg,
                                   const char           *units,
                                   const UTL_LimitTable *limitTable = 0,
                                   const FloatArray     *gb = 0,
                                   bool                  subtractGB = false);

  // convert BasicVar to a string for Expr change
  std::string convBasicVarToExprStr(const UTL::BasicVar   &var,
                                    const char            *paramName,
                                    const UTL_LimitStruct &limit);

  // convert BoolM to a string for Expr change
  std::string convBoolMToExprStr(const UTL::BoolM &var);
}

#endif
