////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "symtab.hxx"
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include "utl_LimitStruct.h"

// Local functions
namespace {
  //--------------------------------------------------------------------------
  inline utl_LimitStruct *getLimitStructObj(const hdr_handle &HD)
  {
    utl_LimitStruct *ptr = static_cast<utl_LimitStruct *>(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (!ptr)
      UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", 0, __FILE__, __LINE__);
    return ptr;
  }

  //--------------------------------------------------------------------------
  inline utl_LimitStruct *getLimitStruct(const hdr_handle &HD)
  {
    return static_cast<utl_LimitStruct *>(utl_ObjHdr::GetHdr(HD).LO.Ptr);
  }

  //--------------------------------------------------------------------------
  inline utl_LimitStruct *getLimitStruct(hdr_handle &HD)
  {
    utl_LimitStruct *ptr = static_cast<utl_LimitStruct *>(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (!ptr) {
      ptr = utl_LimitStruct::ObtainObj();
      HD  = ptr->GetHandle(OBJ_LIMIT_STRUCT);
    }
    return ptr;
  }

  //--------------------------------------------------------------------------
  inline void createLocalLimitStruct(hdr_handle     &HD,
                                     const IntS     &TestNum,
                                     const BasicVar &LowLimit,
                                     const BasicVar &HighLimit,
                                     const StringS  &Units,
                                     const Bin      &FailBin)
  {
    if (!TestNum.Valid() || TestNum < 0)
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter TestNum",
                      0, __FILE__, __LINE__);
    else { // make a local copy not an object reference
      utl_LimitStruct *ptr = utl_LimitStruct::ObtainObj();
      HD = ptr->GetHandle(OBJ_LIMIT_STRUCT);
      ptr->SetupLocal(TestNum, LowLimit, HighLimit, Units, FailBin);
    }
  }
}

// UTL namespace
namespace UTL
{
  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct() : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    utl_LimitStruct *ptr = utl_LimitStruct::ObtainObj();
    HD = ptr->GetHandle(OBJ_LIMIT_STRUCT);
  }

  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(const LimitStruct &ot) : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetLO(OBJ_LIMIT_STRUCT);
    UTL_ErrorTrace trace("LimitStruct::LimitStruct(const LimitStruct &)");
    utl_LimitStruct *optr = getLimitStruct(ot.HD);
    if (optr) {
      utl_LimitStruct *ptr = utl_LimitStruct::ObtainObj();
      HD = ptr->GetHandle(OBJ_LIMIT_STRUCT);
      *ptr = *optr;
    }
  }

  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(const Object &ot) : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::LimitStruct(const Object &)");
    if (!ot.Valid() || ot.GetType() != OBJ_LIMIT_STRUCT) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Object",
                      0, __FILE__, __LINE__);
      return;
    }

    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const LimitStruct *)&ot)->HD);
    if (ohd.LO.IsLocal) {
      utl_LimitStruct *optr = static_cast<utl_LimitStruct *>(ohd.LO.Ptr);
      utl_LimitStruct *ptr  = utl_LimitStruct::ObtainObj();
      HD = ptr->GetHandle(OBJ_LIMIT_STRUCT);
      *ptr = *optr;
    }
    else {
      HD = UTL_HDVOID;
      utl_LimitStruct *ptr = utl_LimitStruct::ObtainObj(ot.GetName());
      HD = ptr->GetHandle(OBJ_LIMIT_STRUCT);
    }
  }
  
  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(const MagicVar &ot) : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const LimitStruct *)&ot)->HD);
    HD = utl_ObjHdr::DerivedGetLO(OBJ_LIMIT_STRUCT);
    hd.LO.MType = ohd.EO.MType;
  }

  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(const StringS &name) : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::LimitStruct(const StringS &)");
    HD = UTL_HDVOID;
    utl_LimitStruct *ptr = utl_LimitStruct::ObtainObj(name);
    HD = ptr->GetHandle(OBJ_LIMIT_STRUCT);
  }

  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(const char *name) : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::LimitStruct(const char *)");
    HD = UTL_HDVOID;
    utl_LimitStruct *ptr = utl_LimitStruct::ObtainObj(name);
    HD = ptr->GetHandle(OBJ_LIMIT_STRUCT);
  }

  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(int TestNum) : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::LimitStruct(int)");
    HD = UTL_HDVOID;
    utl_LimitStruct *ptr = utl_LimitStruct::ObtainObj(TestNum);
    HD = ptr->GetHandle(OBJ_LIMIT_STRUCT);
  }

  //--------------------------------------------------------------------------
  LimitStruct::~LimitStruct()
  { UTL_TRACE_OBJECTS_NONCONST();
  }

  //--------------------------------------------------------------------------
  LimitStruct &LimitStruct::operator=(const LimitStruct &ot)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::operator=(const LimitStruct &)");
    if (ot.Valid())
    {
        utl_LimitStruct       *ptr  = getLimitStruct(HD);
        const utl_LimitStruct *optr = getLimitStruct(ot.HD);
        if (ptr && optr)
          *ptr = *optr;
    }
    else
    {
        Clear();
        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr((&ot)->HD);
        HD = utl_ObjHdr::DerivedGetLO(OBJ_LIMIT_STRUCT);
        hd.LO.MType = ohd.LO.MType;
    }

    return *this;
  }

  //--------------------------------------------------------------------------
  LimitStruct &LimitStruct::operator=(const Object &ot)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::operator=(const Object &)");
    if (!ot.Valid() || ot.GetType() != OBJ_LIMIT_STRUCT) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Object",
                      0, __FILE__, __LINE__);
      return *this;
    }

    utl_LimitStruct *ptr = getLimitStruct(HD);
    if (ptr) {
      const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const LimitStruct *)&ot)->HD);
      if (ohd.LO.IsLocal) {
        const utl_LimitStruct *optr = static_cast<utl_LimitStruct *>(ohd.LO.Ptr);
        if (optr)
          *ptr = *optr;
      }
      else
        *ptr = ot.GetName();
    }
    return *this;
  }

  //--------------------------------------------------------------------------
  LimitStruct &LimitStruct::operator=(const StringS &name)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::operator=(const StringS &)");
    utl_LimitStruct *ptr = getLimitStruct(HD);
    if (ptr)
      *ptr = name;
    return *this;
  }

  //--------------------------------------------------------------------------
  LimitStruct &LimitStruct::operator=(const char *name)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::operator=(const char *)");
    utl_LimitStruct *ptr = getLimitStruct(HD);
    if (ptr)
      *ptr = name;
    return *this;
  }

  //--------------------------------------------------------------------------
  LimitStruct &LimitStruct::operator=(int TestNum)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::operator=(int)");
    utl_LimitStruct *ptr = getLimitStruct(HD);
    if (ptr)
      *ptr = TestNum;
    return *this;
  }

  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(const IntS TestNum,
                           const FloatM &LowLimit,
                           const FloatM &HighLimit,
                           const StringS &Units, const Bin &FailBin)
                           : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::LimitStruct(const IntS &, const FloatM &, const FloatM &, const StringS &, const Bin &)");
    createLocalLimitStruct(HD, TestNum, LowLimit, HighLimit, Units, FailBin);
  }

  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(const IntS TestNum,
                           const IntM &LowLimit,
                           const IntM &HighLimit,
                           const StringS &Units, const Bin &FailBin)
                           : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::LimitStruct(const IntS &, const IntM &, const IntM &, const StringS &, const Bin &)");
    createLocalLimitStruct(HD, TestNum, LowLimit, HighLimit, Units, FailBin);
  }

  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(const IntS TestNum,
                           const UnsignedM &LowLimit,
                           const UnsignedM &HighLimit,
                           const StringS &Units, const Bin &FailBin)
                           : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::LimitStruct(const IntS &, const UnsignedM &, const UnsignedM &, const StringS &, const Bin &)");
    createLocalLimitStruct(HD, TestNum, LowLimit, HighLimit, Units, FailBin);
  }

  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(const IntS TestNum,
                           const FloatM1D &LowLimit,
                           const FloatM1D &HighLimit,
                           const StringS &Units, const Bin &FailBin)
                           : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::LimitStruct(const IntS &, const FloatM1D &, const FloatM1D &, const StringS &, const Bin &)");
    createLocalLimitStruct(HD, TestNum, LowLimit, HighLimit, Units, FailBin);
  }

  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(const IntS TestNum,
                           const IntM1D &LowLimit,
                           const IntM1D &HighLimit,
                           const StringS &Units, const Bin &FailBin)
                           : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::LimitStruct(const IntS &, const IntM1D &, const IntM1D &, const StringS &, const Bin &)");
    createLocalLimitStruct(HD, TestNum, LowLimit, HighLimit, Units, FailBin);
  }

  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(const IntS TestNum,
                           const UnsignedM1D &LowLimit,
                           const UnsignedM1D &HighLimit,
                           const StringS &Units, const Bin &FailBin)
                           : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::LimitStruct(const IntS &, const UnsignedM1D &, const UnsignedM1D &, const StringS &, const Bin &)");
    createLocalLimitStruct(HD, TestNum, LowLimit, HighLimit, Units, FailBin);
  }

  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(const IntS TestNum,
                           const BoolM &LowLimit,
                           const BoolM &HighLimit,
                           const StringS &Units, const Bin &FailBin)
                           : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::LimitStruct(const IntS &, const BoolM &, const BoolM &, const StringS &, const Bin &)");
    createLocalLimitStruct(HD, TestNum, LowLimit, HighLimit, Units, FailBin);
  }

  //--------------------------------------------------------------------------
  LimitStruct::LimitStruct(const IntS TestNum,
                           const TMResultM &LowLimit,
                           const TMResultM &HighLimit,
                           const StringS &Units, const Bin &FailBin)
                           : Object(OBJ_LIMIT_STRUCT, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::LimitStruct(const IntS &, const TMResultM &, const TMResultM &, const StringS &, const Bin &)");
    createLocalLimitStruct(HD, TestNum, LowLimit, HighLimit, Units, FailBin);
  }

  //--------------------------------------------------------------------------
  IntS LimitStruct::GetTestNumber() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetTestNumber()");
    const utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      return limit->GetTestNumber();

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetTestNumber(const IntS &TestNum)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::SetTestNumber(const IntS &)");
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return;

    if (!TestNum.Valid() || TestNum <= 0)
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter TestNum",
                      0, __FILE__, __LINE__);
    else
      limit->SetTestNumber(TestNum);
  }

  //--------------------------------------------------------------------------
  int LimitStruct::GetNumberOfLimitSets() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetNumberOfLimitSets()");

    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return 0;

    return limit->GetNumberOfLimitSets();
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetBin(int Index, Bin const & BinObject)
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::SetBin()");
    
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return;

    // Check Index > here as we allow max+1 for inserting at the end
    if (Index < 0 || Index > GetNumberOfLimitSets())
    {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Index out of range",
                      0, __FILE__, __LINE__);
      return;
    }

    limit->SetFailBin(BinObject, Index);
  }

  //--------------------------------------------------------------------------
  Bin LimitStruct::GetBin(int Index) const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetBin()");
    
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return UTL_VOID;

    if (Index < 0 || Index >= GetNumberOfLimitSets())
    {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Index out of range",
                      0, __FILE__, __LINE__);
      return UTL_VOID;
    }

    return limit->GetFailBin(Index);
  }

  //--------------------------------------------------------------------------
  BasicVar LimitStruct::GetLowLimit() const
  { 
    return GetLowLimit(0);
  }

  //--------------------------------------------------------------------------
  BasicVar LimitStruct::GetLowLimit(int Index) const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetLowLimit(int)");
    const utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return UTL_VOID;

    if (Index < 0 || Index >= GetNumberOfLimitSets())
    {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Index out of range",
                      0, __FILE__, __LINE__);
      return UTL_VOID;
    }

    return limit->GetLowLimit(Index);
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetLowLimit(const BasicVar &LowLimit)
  {
    SetLowLimit(0, LowLimit);
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetLowLimit(int Index, const BasicVar &LowLimit)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::SetLowLimit(const BasicVar &)");

    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return;

    // Check Index > here as we allow max+1 for inserting at the end
    if (Index < 0 || Index > GetNumberOfLimitSets())
    {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Index out of range",
                      0, __FILE__, __LINE__);
      return;
    }

    limit->SetLowLimit(LowLimit, Index);
  }

  //--------------------------------------------------------------------------
  BasicVar LimitStruct::GetHighLimit() const
  {
    return GetHighLimit(0);
  }

  //--------------------------------------------------------------------------
  BasicVar LimitStruct::GetHighLimit(int Index) const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetHighLimit(int)");
    const utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return UTL_VOID;

    if (Index < 0 || Index >= GetNumberOfLimitSets())
    {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Index out of range",
                      0, __FILE__, __LINE__);
      return UTL_VOID;
    }
    
    return limit->GetHighLimit(Index);
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetHighLimit(const BasicVar &HighLimit)
  {
    SetHighLimit(0, HighLimit);
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetHighLimit(int Index, const BasicVar &HighLimit)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::SetHighLimit(const BasicVar &)");
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return;

    // Check Index > here as we allow max+1 for inserting at the end
    if (Index < 0 || Index > GetNumberOfLimitSets())
    {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Index out of range",
                      0, __FILE__, __LINE__);
      return;
    }

    limit->SetHighLimit(HighLimit, Index);
  }

  //--------------------------------------------------------------------------
  BasicVar LimitStruct::GetSimulateValue() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetSimulateValue()");
    const utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      return limit->GetSimulateValue();

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetSimulateValue(const BasicVar &SimValue)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::SetSimulateValue(const BasicVar &)");
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      limit->SetSimulateValue(SimValue);
  }

  //--------------------------------------------------------------------------
  StringS LimitStruct::GetUnits() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetUnits()");
    const utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      return limit->GetUnits();

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetUnits(const StringS &Units)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::SetUnits(const StringS &)");
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      limit->SetUnits(Units);
  }

  //--------------------------------------------------------------------------
  StringS LimitStruct::GetDlogText() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetDlogText()");
    const utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      return limit->GetDlogText();

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetDlogText(const StringS &Text)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::SetDlogText(const StringS &)");
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      limit->SetDlogText(Text);
  }

  //--------------------------------------------------------------------------
  Bin LimitStruct::GetFailBin() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetFailBin()");
    const utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit) {
      Object obj(limit->GetFailBin());
      if (obj.Valid())
        return obj;
    }

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetFailBin(const Bin &BinObj)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::SetFailBin(const Bin &)");
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      limit->SetFailBin(BinObj);
  }

  //--------------------------------------------------------------------------
  StringS LimitStruct::GetName() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetName()");
    const utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      return limit->GetName();

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetName(const StringS &Name)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::SetName(const StringS &)");
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      limit->SetName(Name);
  }
  
  //--------------------------------------------------------------------------
  TMResultM LimitStruct::GetResult() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetResult()");
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      return limit->GetResult();

    return UTL_VOID;
  }
  
  //--------------------------------------------------------------------------
  bool LimitStruct::GetFlag(const LimitStructFlagS &Flag) const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetFlag(const LimitStructFlagS &)");
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit) {
      if (Flag.Valid()) {
        switch (Flag) {
          case ARRAY_END:
            return limit->GetArrayEnd();

          case SKIPPING_ENABLE:
            return limit->GetSkippingEnable();

          case SAMPLING_ENABLE:
            return limit->GetSamplingEnable();
        }
      }

      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Flag",
                      0, __FILE__, __LINE__);
    }
    return false;
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetFlag(const LimitStructFlagS &Flag, bool State)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::SetFlag(const LimitStructFlagS &, bool)");
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit) {
      if (Flag.Valid()) {
        switch (Flag) {
          case ARRAY_END:
            return limit->SetArrayEnd(State);

          case SKIPPING_ENABLE:
            return limit->SetSkippingEnable(State);

          case SAMPLING_ENABLE:
            return limit->SetSamplingEnable(State);
        }
      }

      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Flag",
                      0, __FILE__, __LINE__);
    }
  }

  //--------------------------------------------------------------------------
  LimitStructIncS LimitStruct::GetIncrement() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetIncrement()");
    const utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      return limit->GetIncrement();

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetIncrement(const LimitStructIncS &Inc)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::SetIncrement(const LimitStructIncS &)");
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit) {
      if (Inc.Valid())
        limit->SetIncrement(Inc);
      else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Inc",
                        0, __FILE__, __LINE__);
    }
  }

  //--------------------------------------------------------------------------
  UnsignedS LimitStruct::GetSamplingStartAfter() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetSamplingStartAfter()");
    const utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      return limit->GetSamplingStartAfter();

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetSamplingStartAfter(const UnsignedS &Val)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::SetSamplingStartAfter(const UnsignedS &)");
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      limit->SetSamplingStartAfter(Val);
  }

  //--------------------------------------------------------------------------
  UnsignedS LimitStruct::GetSamplingInterval() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetSamplingInterval()");
    const utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit)
      return limit->GetSamplingInterval();

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void LimitStruct::SetSamplingInterval(const UnsignedS &Interval)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitStruct::SetSamplingInterval(const UnsignedS &)");
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (limit) {
      if (Interval.Valid() && Interval == 0)
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Interval 0",
                        0, __FILE__, __LINE__);
      else
        limit->SetSamplingInterval(Interval);
    }
  }

  //--------------------------------------------------------------------------
  bool LimitStruct::Activated() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::Activated()");
    const utl_LimitStruct *limit = getLimitStructObj(HD);
    return (limit ? limit->Activated() : false);
  }

  // ILQA

  void LimitStruct::SetQABin(const Bin & BinObject)
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::SetQABin()");
    
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return;

    limit->SetQABin(BinObject);
  }

  Bin LimitStruct::GetQABin() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetQABin()");
    
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return UTL_VOID;

    return limit->GetQABin();
  }

  void LimitStruct::SetQALowLimit(const BasicVar & Val)
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::SetQALowLimit()");
    
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return;

    limit->SetQALowLimit(Val);
  }

  BasicVar LimitStruct::GetQALowLimit() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetQALowLimit()");
    
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return UTL_VOID;

    return limit->GetQALowLimit();
  }

  void LimitStruct::SetQAHighLimit(const BasicVar & Val)
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::SetQAHighLimit()");
    
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return;

    limit->SetQAHighLimit(Val);
  }

  BasicVar LimitStruct::GetQAHighLimit() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitStruct::GetQAHighLimit()");
    
    utl_LimitStruct *limit = getLimitStructObj(HD);
    if (!limit)
      return UTL_VOID;

    return limit->GetQAHighLimit();
  }


} // namespace UTL
//==============================================================================
