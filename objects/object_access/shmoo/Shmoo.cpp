////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "Axis.hxx"
#include "UNO_Shmoo.h"
#include "UTL_ShmooAlgorithm.h"
#include "UTL_ShmooFormatter.h"
#include "Unison.h"
#include "UTLErrorHandler.hxx"
#include "utl_ObjectAccessor.h"
#include "UTL_TracerExtensions.h"

using namespace std;

// Local functions
namespace {
  //--------------------------------------------------------------------------
  inline UNO_Shmoo *getShmooObj(const hdr_handle &HD)
  {
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(utl_ObjHdr::GetHdr(HD));
    if (!ptr)
      UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", 0, __FILE__, __LINE__);
    return static_cast<UNO_Shmoo *>(ptr);
  }

  UTL::ShmooData emptyData;
}


// UTL namespace
namespace UTL
{
  //--------------------------------------------------------------------------
  Shmoo::Shmoo() : Object(OBJ_SHMOO, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_SHMOO);
  }

  //--------------------------------------------------------------------------
  Shmoo::Shmoo(const Object &ot) : Object(OBJ_SHMOO, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_SHMOO);

          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr((*((Shmoo *) &ot)).HD);

    if (ohd.EO.IsLocal) {
      UTL_ErrorTrace trace("Shmoo::Shmoo(const Object &)");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Invalid Parameter: The pass in object is local.",
                      0, __FILE__, __LINE__);
      return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type locked to OBJ_SHMOO
    // CheckHandle will make sure the type matches when the lookup is 
    // finally completed
    hd.EO.Type   = OBJ_SHMOO;

    utl_ObjectAccessor::instance().CheckHandle_Constructor(*this, OBJ_SHMOO, ot);
  }

  //--------------------------------------------------------------------------
  Shmoo::Shmoo(const Shmoo &ot) : Object(OBJ_SHMOO, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_SHMOO);

          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(ot.HD);

    if (ohd.EO.IsLocal) {
      UTL_ErrorTrace trace("Shmoo::Shmoo(const Shmoo &)");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Invalid Parameter: The pass in object is local.",
                      0, __FILE__, __LINE__);
      return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type locked to OBJ_SHMOO
    // CheckHandle will make sure the type matches when the lookup is 
    // finally completed
    hd.EO.Type   = OBJ_SHMOO;

    utl_ObjectAccessor::instance().CheckHandle_Constructor(*this, OBJ_SHMOO, ot);
  }

  //--------------------------------------------------------------------------
  Shmoo::Shmoo(const MagicVar &ot) : Object(OBJ_SHMOO, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Shmoo *)&ot)->HD);
    HD = utl_ObjHdr::DerivedGetEO(OBJ_SHMOO);
    hd.EO.MType  = ohd.EO.MType;
    hd.EO.TypeUL = false;
  }

  //--------------------------------------------------------------------------
  Shmoo::Shmoo(const StringS &name) : Object(OBJ_SHMOO, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_SHMOO);
    utl_ObjectAccessor::instance().SetupGetHandle(HD, name);
  }

  //--------------------------------------------------------------------------
  Shmoo::Shmoo(const char *name) : Object(OBJ_SHMOO, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_SHMOO);
    utl_ObjectAccessor::instance().SetupGetHandle(HD, name);
  }

  //--------------------------------------------------------------------------
  Shmoo::~Shmoo()
  { UTL_TRACE_OBJECTS_NONCONST();
  }

  //--------------------------------------------------------------------------
  Shmoo &Shmoo::operator=(const Object &ot)
  { UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr((*((Shmoo *) &ot)).HD);

    if (hd.EO.IsLocal || ohd.EO.IsLocal) {
      UTL_ErrorTrace trace("Shmoo::operator=(const Object &)");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Invalid Parameter: The object is local.",
                      0, __FILE__, __LINE__);
      return *this;
    }

    const bool isBasic = hd.EO.IsBasic;
    const bool typeUL  = hd.EO.TypeUL;

    // Clear the BaseSymbol pointer
    // If the assignment fails, the object should be UTL_VOID
    hd.EO.PtrIndex = 0;

    utl_ObjectAccessor::instance().CheckHandle_Assignment(*this, OBJ_SHMOO, ot);

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = isBasic;
    hd.EO.TypeUL  = typeUL;
    hd.EO.Type    = OBJ_SHMOO;
    return *this;
  }

  //--------------------------------------------------------------------------
  Shmoo &Shmoo::operator=(const Shmoo &ot)
  { UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(ot.HD);

    if (hd.EO.IsLocal || ohd.EO.IsLocal) {
      UTL_ErrorTrace trace("Shmoo::operator=(const Shmoo &)");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Invalid Parameter: The object is local.",
                      0, __FILE__, __LINE__);
      return *this;
    }

    const bool isBasic = hd.EO.IsBasic;
    const bool typeUL  = hd.EO.TypeUL;

    // Clear the BaseSymbol pointer
    // If the assignment fails, the object should be UTL_VOID
    hd.EO.PtrIndex = 0;

    utl_ObjectAccessor::instance().CheckHandle_Assignment(*this, OBJ_SHMOO, ot);

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = isBasic;
    hd.EO.TypeUL  = typeUL;
    hd.EO.Type    = OBJ_SHMOO;

    return *this;
  }

  //--------------------------------------------------------------------------
  Shmoo Shmoo::Create(const StringS &name)
  { UTL_TRACE_OBJECTS_NONCONST();
    return Object::Create((const char *)name, OBJ_SHMOO);
  }

  //--------------------------------------------------------------------------
  Shmoo Shmoo::Create(const char *name)
  { UTL_TRACE_OBJECTS_NONCONST();
    return Object::Create(name, OBJ_SHMOO);
  }

  //--------------------------------------------------------------------------
  Shmoo Shmoo::Find(const StringS &name)
  { UTL_TRACE_OBJECTS_NONCONST();
    return ((Shmoo)Object::Find((const char *)name, OBJ_SHMOO));
  }

  //--------------------------------------------------------------------------
  Shmoo Shmoo::Find(const char *name)
  { UTL_TRACE_OBJECTS_NONCONST();
    return ((Shmoo)Object::Find(name, OBJ_SHMOO));
  }

  //--------------------------------------------------------------------------
  void Shmoo::SetTitle(const StringS &Title)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::SetTitle(const StringS &)");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (obj)
      obj->SetTitle(Title.Valid() ? Title : 0);
  }

  //--------------------------------------------------------------------------
  StringS Shmoo::GetTitle() const
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetTitle()");
    const UNO_Shmoo *obj = getShmooObj(HD);
    if (obj) {
      const char *title = obj->GetTitle();
      return (title ? title : "");
    }

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void Shmoo::SetComment(const StringS &Comment)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::SetComment(const StringS &)");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (obj)
      obj->PutComment(Comment.Valid() ? Comment : 0);
  }

  //--------------------------------------------------------------------------
  StringS Shmoo::GetComment() const
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetComment()");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (obj) {
      const char *comment = obj->GetComment();
      return (comment ? comment : "");
    }

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void Shmoo::SetAxis(unsigned Index, const Axis &AxisObj)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::SetAxis(unsigned, const StringS &)");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (!obj)
      return;

    utl_ObjHdr &axisHd = utl_ObjHdr::GetHdr(((Shmoo &)AxisObj).HD);
    BaseSymbol *axis   = utl_ObjectAccessor::instance().GetSymbol(axisHd);
    if (axis)
      obj->SetAxis(Index, static_cast<EVO_Axis *>(axis));
    else
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter AxisObj",
                      0, __FILE__, __LINE__ );
  }

  //--------------------------------------------------------------------------
  Axis Shmoo::GetAxis(unsigned Index) const
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetAxis(unsigned)");
    const UNO_Shmoo *obj = getShmooObj(HD);
    if (!obj)
      return UTL_VOID;

    if (Index >= obj->GetNumAxes()) {
      char buf[512];
      snprintf(buf, 512, "Invalid paramter Index: %d is out of range", Index);
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
      return UTL_VOID;
    }

    const EVO_Axis *axis = obj->GetAxis(Index);
    if (axis)
      return Axis(axis->GetFullName());

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  unsigned Shmoo::GetNumberOfAxes() const
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetNumberOfAxes()");
    const UNO_Shmoo *obj = getShmooObj(HD);
    return (obj ? obj->GetNumAxes() : 0);
  }

  //--------------------------------------------------------------------------
  void Shmoo::SetExecType(const ShmooExecTypeS &Mode)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::SetExecType(const ShmooExecTypeS &)");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (!obj)
      return;

    if (Mode.Valid())
      obj->SetTestGroupEnable(Mode == SHMOO_TESTGROUP);
    else
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Mode",
                      0, __FILE__, __LINE__);
  }

  //--------------------------------------------------------------------------
  ShmooExecTypeS Shmoo::GetExecType() const
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetExecType()");
    const UNO_Shmoo *obj = getShmooObj(HD);
    if (obj)
      return (obj->GetTestGroupEnable() ? SHMOO_TESTGROUP : SHMOO_CALLBACK);

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void Shmoo::SetTestGroup(const StringS &GroupName)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::SetTestGroup(const StringS &)");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (obj)
      obj->SetTestGroupName(GroupName.Valid() ? GroupName : 0);
  }

  //--------------------------------------------------------------------------
  StringS Shmoo::GetTestGroup() const
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetTestGroup()");
    const UNO_Shmoo *obj = getShmooObj(HD);
    if (obj)
      return obj->GetTestGroupName().c_str();

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void Shmoo::SetShmooByPin(bool PinMode)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::SetShmooByPin(bool)");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (obj)
      obj->SetByPin(PinMode);
  }

  //--------------------------------------------------------------------------
  bool Shmoo::GetShmooByPin() const
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetShmooByPin()");
    const UNO_Shmoo *obj = getShmooObj(HD);
    return (obj ? obj->GetByPin() : false);
  }

  //--------------------------------------------------------------------------
  void Shmoo::SetAlgorithm(const StringS &Algorithm)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::SetAlgorithm(const StringS &)");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (obj)
      obj->SetAlgorithm(Algorithm.Valid() ? Algorithm : 0);
  }

  //--------------------------------------------------------------------------
  StringS Shmoo::GetAlgorithm() const
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetAlgorithm()");
    const UNO_Shmoo *obj = getShmooObj(HD);
    if (obj) {
      const char *algorithm = obj->GetAlgorithm(true);
      return (algorithm ? algorithm : "");
    }

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void Shmoo::SetFormatter(const StringS &Formatter)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::SetFormatter(const StringS &)");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (obj)
      obj->SetFormatter(Formatter.Valid() ? Formatter : 0);
  }

  //--------------------------------------------------------------------------
  StringS Shmoo::GetFormatter() const
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetFormatter()");
    const UNO_Shmoo *obj = getShmooObj(HD);
    if (obj) {
      const char *formatter = obj->GetFormatter(true);
      return (formatter ? formatter : "");
    }

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  bool Shmoo::Execute()
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::Execute()");
    UNO_Shmoo *obj = getShmooObj(HD);
    return (obj ? obj->Execute() : false);
  }

  //--------------------------------------------------------------------------
  void Shmoo::Execute(unsigned Xcoordinate, unsigned Ycoordinate, unsigned Zcoordinate)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::Execute(unsigned, unsigned, unsigned)");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (obj)
      obj->ExecuteCoord(Xcoordinate, Ycoordinate, Zcoordinate);
  }

  //--------------------------------------------------------------------------
  void Shmoo::Restore()
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::Restore()");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (obj)
      obj->Restore();
  }

  //--------------------------------------------------------------------------
  const ShmooData &Shmoo::GetData() const
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetData()");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (obj)
      return obj->GetData();

    return emptyData;
  }

  //--------------------------------------------------------------------------
  FloatM Shmoo::GetTransitionValue(unsigned Transition,
                                   unsigned VarIndex,
                                   unsigned Ycoordinate,
                                   unsigned Zcoordinate) const
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetTransitionValue(unsigned, unsigned, unsigned, unsigned)");
    const UNO_Shmoo *obj   = getShmooObj(HD);
    EVO_Axis        *axisX = (obj ? obj->GetAxis(0) : 0);
    if (!axisX)
      return UTL_VOID;

    axisX->SaveState();    // save state because GetValue changes it
    Axis axis(axisX->GetFullName());
    FloatM val = axis.GetValue(VarIndex,
                               GetTransitionCoordinate(Transition, Ycoordinate, Zcoordinate));
    axisX->RestoreState(); // restore axis
    return val;
  }

  //--------------------------------------------------------------------------
  UnsignedM Shmoo::GetTransitionCoordinate(unsigned Transition,
                                           unsigned Ycoordinate,
                                           unsigned Zcoordinate) const
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetTransitionCoordinate(unsigned, unsigned, unsigned)");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (!obj)
      return UTL_VOID;

    const ShmooData &data = obj->GetData();
    UnsignedM        xcoord(0);
    for (UTL::SiteIter itr = UTL::ActiveSites.Begin(); !itr.End(); ++itr) {
      UTL::SITE site = *itr;
      if (Transition < data.GetNumberOfTransitions(site, Ycoordinate, Zcoordinate))
        xcoord[site] = data.GetTransitionCoordinate(Transition, site, Ycoordinate, Zcoordinate);
    }
    return xcoord;
  }

  //--------------------------------------------------------------------------
  UnsignedM Shmoo::GetNumberOfTransitions(unsigned Ycoordinate, unsigned Zcoordinate) const
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetNumberOfTransitions(unsigned, unsigned)");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (!obj)
      return UTL_VOID;

    const ShmooData &data = obj->GetData();
    UnsignedM        num;
    for (UTL::SiteIter itr = UTL::ActiveSites.Begin(); !itr.End(); ++itr) {
      UTL::SITE site = *itr;
      num[site] = data.GetNumberOfTransitions(site, Ycoordinate, Zcoordinate);
    }
    return num;
  }

  //--------------------------------------------------------------------------
  void Shmoo::Cleanup()
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::Cleanup()");
    UNO_Shmoo *obj = getShmooObj(HD);
    if (obj)
      obj->Cleanup();
  }

  //--------------------------------------------------------------------------
  StringS1D Shmoo::GetAvailableAlgorithms()
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetAvailableAlgorithms()");
    const std::vector<UTL::ShmooAlgorithm *> &arr = ShmooAlgorithmManager::GetAlgorithms();
    int num = arr.size();
    StringS1D algorithms(num);
    for (int idx = 0; idx < num; ++idx) {
      UTL::ShmooAlgorithm *algorithm = arr[idx];
      if (algorithm)
        algorithms[idx] = algorithm->GetName();
    }
    return algorithms;
  }

  //--------------------------------------------------------------------------
  StringS1D Shmoo::GetAvailableFormatters()
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Shmoo::GetAvailableFormatters()");
    const std::vector<UTL::ShmooFormatter *> &arr = ShmooFormatterManager::GetFormatters();
    int num = arr.size();
    StringS1D formatters(num);
    for (int idx = 0; idx < num; ++idx) {
      UTL::ShmooFormatter *formatter = arr[idx];
      if (formatter)
        formatters[idx] = formatter->GetName();
    }
    return formatters;
  }

} // namespace UTL
//==============================================================================
