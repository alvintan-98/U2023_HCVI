////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "UTL_LimitTable.h"
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include "utl_LimitStruct.h"
#include "Bin.hxx"
#include "NewFlow.hxx"

using namespace std;


// Local functions
namespace {
  //--------------------------------------------------------------------------
  inline UTL_LimitTable *getLimitTableObj(const hdr_handle &HD)
  {
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(utl_ObjHdr::GetHdr(HD));
    if (!ptr)
      UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", 0, __FILE__, __LINE__);
    return static_cast<UTL_LimitTable *>(ptr);
  }

  //--------------------------------------------------------------------------
  inline utl_LimitStruct *getLimitStruct(const LimitStruct &limit)
  {
    return static_cast<utl_LimitStruct *>(utl_ObjectAccessor::instance().GetHdr(limit).LO.Ptr);
  }
}


// UTL namespace
namespace UTL
{
  //--------------------------------------------------------------------------
  LimitTable::LimitTable() : Object(OBJ_LIMIT_TABLE, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_LIMIT_TABLE);
  }

  //--------------------------------------------------------------------------
  LimitTable::LimitTable(const Object &ot) : Object(OBJ_LIMIT_TABLE, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_LIMIT_TABLE);

          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr((*((LimitTable *) &ot)).HD);

    if (ohd.EO.IsLocal) {
      UTL_ErrorTrace trace("LimitTable::LimitTable(const Object &)");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Invalid Parameter: The pass in object is local.",
                      0, __FILE__, __LINE__);
      return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type locked to OBJ_LIMIT_TABLE
    // CheckHandle will make sure the type matches when the lookup is 
    // finally completed
    hd.EO.Type   = OBJ_LIMIT_TABLE;

    utl_ObjectAccessor::instance().CheckHandle_Constructor(*this, OBJ_LIMIT_TABLE, ot);
  }

  //--------------------------------------------------------------------------
  LimitTable::LimitTable(const LimitTable &ot) : Object(OBJ_LIMIT_TABLE, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_LIMIT_TABLE);

          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(ot.HD);

    if (ohd.EO.IsLocal) {
      UTL_ErrorTrace trace("LimitTable::LimitTable(const LimitTable &)");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Invalid Parameter: The pass in object is local.",
                      0, __FILE__, __LINE__);
      return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type locked to OBJ_LIMIT_TABLE
    // CheckHandle will make sure the type matches when the lookup is 
    // finally completed
    hd.EO.Type   = OBJ_LIMIT_TABLE;

    utl_ObjectAccessor::instance().CheckHandle_Constructor(*this, OBJ_LIMIT_TABLE, ot);
  }

  //--------------------------------------------------------------------------
  LimitTable::LimitTable(const MagicVar &ot) : Object(OBJ_LIMIT_TABLE, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const LimitTable *)&ot)->HD);
    HD = utl_ObjHdr::DerivedGetEO(OBJ_LIMIT_TABLE);
    hd.EO.MType  = ohd.EO.MType;
    hd.EO.TypeUL = false;
  }

  //--------------------------------------------------------------------------
  LimitTable::LimitTable(const StringS &name) : Object(OBJ_LIMIT_TABLE, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_LIMIT_TABLE);
    utl_ObjectAccessor::instance().SetupGetHandle(HD, name);
  }

  //--------------------------------------------------------------------------
  LimitTable::LimitTable(const char *name) : Object(OBJ_LIMIT_TABLE, 0)
  { UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_LIMIT_TABLE);
    utl_ObjectAccessor::instance().SetupGetHandle(HD, name);
  }

  //--------------------------------------------------------------------------
  LimitTable::~LimitTable()
  { UTL_TRACE_OBJECTS_NONCONST();
  }

  //--------------------------------------------------------------------------
  LimitTable &LimitTable::operator=(const Object &ot)
  { UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr((*((LimitTable *) &ot)).HD);

    if (hd.EO.IsLocal || ohd.EO.IsLocal) {
      UTL_ErrorTrace trace("LimitTable::operator=(const Object &)");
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

    utl_ObjectAccessor::instance().CheckHandle_Assignment(*this, OBJ_LIMIT_TABLE, ot);

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = isBasic;
    hd.EO.TypeUL  = typeUL;
    hd.EO.Type    = OBJ_LIMIT_TABLE;
    return *this;
  }

  //--------------------------------------------------------------------------
  LimitTable &LimitTable::operator=(const LimitTable &ot)
  { UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(ot.HD);

    if (hd.EO.IsLocal || ohd.EO.IsLocal) {
      UTL_ErrorTrace trace("LimitTable::operator=(const LimitTable &)");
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

    utl_ObjectAccessor::instance().CheckHandle_Assignment(*this, OBJ_LIMIT_TABLE, ot);

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = isBasic;
    hd.EO.TypeUL  = typeUL;
    hd.EO.Type    = OBJ_LIMIT_TABLE;

    return *this;
  }

  //--------------------------------------------------------------------------
  const StringS LimitTable::GetFileName() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitTable::GetFileName()");
    const UTL_LimitTable *obj = getLimitTableObj(HD);
    if (!obj)
      return UTL_VOID;

    string name(obj->GetCSVFileName());
    return name.c_str();
  }

  //--------------------------------------------------------------------------
  bool LimitTable::SetFileName(const StringS &FileName)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitTable::SetFileName(const StringS &)");
    UTL_LimitTable *obj = getLimitTableObj(HD);
    if (!obj)
      return false;

    bool invalidFile = false;
    bool ret = obj->SetCSVFileName(FileName.Valid() ? FileName : 0, invalidFile);
    if (invalidFile) { // has file name but can not access the file
      char msg[1024];
      sprintf(msg, "Cannot access file '%s'", (const char *)FileName);
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg, 0, __FILE__, __LINE__);
    }
    return ret;
  }

  //--------------------------------------------------------------------------
  bool LimitTable::LoadLimitFile()
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitTable::LoadLimitFile()");
    UTL_LimitTable *obj = getLimitTableObj(HD);
    return (obj ? obj->LoadCSVFile() : false);
  }

  //--------------------------------------------------------------------------
  LimitStruct LimitTable::FindLimit(const IntS &TestNum) const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitTable::FindLimit(const IntS &)");
    const UTL_LimitTable *obj = getLimitTableObj(HD);
    if (!obj)
      return UTL_VOID;

    LimitStruct ret;
    utl_LimitStruct *ptr = getLimitStruct(ret);
    if (ptr)
      ptr->Setup(TestNum, HD, *obj);

    return ret;
  }

  //--------------------------------------------------------------------------
  LimitStruct LimitTable::FindLimit(const StringS &Name) const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitTable::FindLimit(const StringS &)");
    const UTL_LimitTable *obj = getLimitTableObj(HD);
    if (!obj)
      return UTL_VOID;

    LimitStruct ret;
    utl_LimitStruct *ptr = getLimitStruct(ret);
    if (ptr)
      ptr->Setup(Name, HD, *obj);

    return ret;
  }

  //--------------------------------------------------------------------------
  int LimitTable::GetNumberOfLimits() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitTable::GetNumberOfLimits()");
    const UTL_LimitTable *obj = getLimitTableObj(HD);
    return (obj ? obj->GetNumValidLimits() : 0);
  }

  //--------------------------------------------------------------------------
  LimitStruct LimitTable::GetLimit(int Index) const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitTable::GetLimit(int)");
    const UTL_LimitTable *obj = getLimitTableObj(HD);
    if (!obj)
      return UTL_VOID;

    LimitStruct ret;
    utl_LimitStruct *ptr = getLimitStruct(ret);
    if (ptr)
      ptr->SetupByIndex(Index, HD, *obj);

    return ret;
  }

  //--------------------------------------------------------------------------
  LimitStruct LimitTable::GetDefaultLimit() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitTable::GetDefaultLimit()");
    const UTL_LimitTable *obj = getLimitTableObj(HD);
    if (!obj)
      return UTL_VOID;

    LimitStruct ret;
    utl_LimitStruct *ptr = getLimitStruct(ret);
    if (ptr)
      ptr->SetupDefault(HD);

    return ret;
  }

  //--------------------------------------------------------------------------
  void LimitTable::SetDefaultLimit(const LimitStruct &Limit)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitTable::SetDefaultLimit(const LimitStruct &)");
    UTL_LimitTable *obj = getLimitTableObj(HD);
    if (!obj)
      return;

    if (!Limit.Valid()) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Limit",
                      0, __FILE__, __LINE__);
      return;
    }

    // add default limit if not defined
    UTL_LimitStruct *limit = obj->AddLimitDefault();
    if (!limit)
      return;

    // load LimitStruct to UTL_LimitStruct
    utl_LimitStruct *ptr = getLimitStruct(Limit);
    if (ptr)
      ptr->LoadLimit(*limit, true); // load as default
  }

  //--------------------------------------------------------------------------
  int LimitTable::AddLimitGroup(const StringS &Group)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitTable::AddLimitGroup(const StringS &)");
    if (Group.Valid()) {
      UTL_LimitTable *obj = getLimitTableObj(HD);
      if (obj && obj->AddGroup(Group)) // group is added successfully
        return (obj->GetNumGroups(Group) - 1);
    }
    else
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Group",
                      0, __FILE__, __LINE__);
    return 0;
  }

  //--------------------------------------------------------------------------
  int LimitTable::AddLimit(const LimitStruct &Limit)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitTable::AddLimit(const LimitStruct &)");
    UTL_LimitTable *obj = getLimitTableObj(HD);
    if (!obj)
      return -1;

    if (!Limit.Valid()) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Limit",
                      0, __FILE__, __LINE__);
      return -1;
    }

    IntS testNum = Limit.GetTestNumber();
    if (!testNum.Valid() || testNum <= 0) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                     "Invalid TestNumber of parameter Limit.", 0, __FILE__, __LINE__);
      return -1;
    }

    SharedMemory::lock shmLock;

    int index; // index of the added limit
    UTL_LimitStruct *limit = obj->AddLimit(index, (const char *)0, -1); // add a new limit
    if (!limit) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                     "Failed to add Limit", 0, __FILE__, __LINE__);
      return -1;
    }

    // load LimitStruct to UTL_LimitStruct
    utl_LimitStruct *ptr = getLimitStruct(Limit);
    if (ptr)
      ptr->LoadLimit(*limit);

    return index;
  }

  //--------------------------------------------------------------------------
  int LimitTable::AddLimit(const LimitStruct &Limit, const StringS &Group, int GroupNum)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitTable::AddLimit(const LimitStruct &)");
    UTL_LimitTable *obj = getLimitTableObj(HD);
    if (!obj)
      return -1;

    if (!Limit.Valid()) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Limit",
                      0, __FILE__, __LINE__);
      return -1;
    }

    if (!Group.Valid() || Group == "" ||
        (GroupNum >= 0 && obj->GetNumGroups(Group) == 0)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Group",
                      0, __FILE__, __LINE__);
      return -1;
    }

    if (GroupNum < -1 || GroupNum >= obj->GetNumGroups(Group)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                     "Invalid parameter GroupNum", 0, __FILE__, __LINE__);
      return -1;
    }

    IntS testNum = Limit.GetTestNumber();
    if (!testNum.Valid() || testNum <= 0) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                     "Invalid TestNumber of parameter Limit.", 0, __FILE__, __LINE__);
      return -1;
    }

    SharedMemory::lock shmLock;

    // add group if GroupNum is -1
    if (GroupNum == -1 && !obj->AddGroup(Group)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                     "Failed to add Group", 0, __FILE__, __LINE__);
      return -1;
    }

    int index; // index of the added limit
    UTL_LimitStruct *limit = obj->AddLimit(index, Group, GroupNum); // add a new limit
    if (!limit) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                     "Failed to add Limit", 0, __FILE__, __LINE__);
      return -1;
    }

    // load LimitStruct to UTL_LimitStruct
    utl_LimitStruct *ptr = getLimitStruct(Limit);
    if (ptr)
      ptr->LoadLimit(*limit);

    return index;
  }

  //--------------------------------------------------------------------------
  LimitHeaderInfo LimitTable::GetHeaderInfo() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitTable::GetHeaderInfo()");
    LimitHeaderInfo hdrInfo = { UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID };

    const UTL_LimitTable *obj = getLimitTableObj(HD);
    if (obj && obj->GetFileHeader()) {
      LimitTableFileHeader *header = obj->GetFileHeader();
      hdrInfo.Name     = header->GetName();
      hdrInfo.FileType = header->GetLimitType();
      hdrInfo.Revision = header->GetRevision();
      hdrInfo.Date     = header->GetDate();
      hdrInfo.Comment  = header->GetComment();
    }

    return hdrInfo;
  }

  //--------------------------------------------------------------------------
  FlowControlInfo LimitTable::GetFlowControlInfo() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitTable::GetFlowControlInfo()");
    FlowControlInfo info = { UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
                             UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID };
    const UTL_LimitTable *obj    = getLimitTableObj(HD);
    LimitTableFileHeader *header = (obj ? obj->GetFileHeader() : 0);

    if (header) {
      EVO_SubFlow *subflow   = header->GetQASubFlow();
      EVO_Bin     *bin       = header->GetQABin();
      EVO_Bin     *sampleBin = header->GetQASampleBin();

      info.QAEnable        = header->GetQAEnable();
      info.QASubFlow       = subflow ? SubFlow(subflow->GetDisplayName()) : SubFlow(UTL_VOID);
      info.QADefaultBin    = bin ? Bin(bin->GetName()) : Bin(UTL_VOID);
      info.QASampleBin     = sampleBin ? Bin(sampleBin->GetName()) : Bin(UTL_VOID);
      info.QAKeepProductionPassBin = header->GetQAKeepProductionPassBin();
      info.SamplingEnable  = header->GetSamplingEnable();
      info.SkippingEnable  = header->GetSkippingEnable();
      info.Priority        = (obj->IsBinPrioritySoftBin() ? SOFT_BIN_PRIORITY
                                                          : EXECUTION_ORDER_PRIORITY);
      int         start    = header->GetQAStartAfter();
      int         interval = header->GetQAInterval();
      int         stop     = header->GetQAStopAfter();
      int         count    = header->GetQARetestCount();
      if (start >= 0)    info.QAStartAfter  = start;
      if (interval >= 0) info.QAInterval    = interval;
      if (stop >= 0)     info.QAStopAfter   = stop;
      if (count >= 0)    info.QARetestCount = count;
    }

    return info;
  }

  //--------------------------------------------------------------------------
  void LimitTable::SetHeaderInfo(const LimitHeaderInfo &Header)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitTable::SetHeaderInfo(const LimitHeaderInfo &)");
    UTL_LimitTable *obj = getLimitTableObj(HD);
    if (!obj)
      return;

    LimitTableFileHeader *header = obj->AddFileHeader();
    if (header) {
      header->SetName     (Header.Name.Valid()     ? Header.Name : 0);
      header->SetLimitType(Header.FileType.Valid() ? Header.FileType : 0);
      header->SetRevision (Header.Revision.Valid() ? Header.Revision : 0);
      header->SetDate     (Header.Date.Valid()     ? Header.Date : 0);
      header->SetComment  (Header.Comment.Valid()  ? Header.Comment : 0);
    }
  }

  //--------------------------------------------------------------------------
  void LimitTable::SetFlowControlInfo(const FlowControlInfo &Header)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitTable::SetFlowControlInfo(const LimitFlowControlInfo &)");
    UTL_LimitTable *obj = getLimitTableObj(HD);
    if (!obj)
      return;

    LimitTableFileHeader *header = obj->AddFileHeader();
    if (!header)
      return;

    if (Header.QASubFlow.Valid()) {
      EVO_SharedSubFlow *obj = static_cast<EVO_SharedSubFlow*>(utl_ObjectAccessor::instance().GetSymbol(Header.QASubFlow));
      header->SetQASubFlow(obj ? obj->GetFirstSubFlow() : 0);
    }
    else
      header->SetQASubFlow(0);

    if (Header.QADefaultBin.Valid()) {
      EVO_Bin * obj = static_cast<EVO_Bin*>(utl_ObjectAccessor::instance().GetSymbol(Header.QADefaultBin));
      header->SetQABin(obj);
    }
    else
      header->SetQABin(0);

    if (Header.QASampleBin.Valid()) {
      EVO_Bin * obj = static_cast<EVO_Bin*>(utl_ObjectAccessor::instance().GetSymbol(Header.QASampleBin));
      header->SetQASampleBin(obj);
    }
    else
      header->SetQASampleBin(0);

    header->SetQAEnable      (Header.QAEnable.Valid()     ? static_cast<bool>(Header.QAEnable) : false);
    header->SetQAStartAfter  (Header.QAStartAfter.Valid() ? static_cast<unsigned>(Header.QAStartAfter) : -1);
    header->SetQAInterval    (Header.QAInterval.Valid()   ? static_cast<unsigned>(Header.QAInterval) : -1);
    header->SetQAStopAfter   (Header.QAStopAfter.Valid()  ? static_cast<unsigned>(Header.QAStopAfter) : -1);
    header->SetQARetestCount (Header.QARetestCount.Valid() ? static_cast<unsigned>(Header.QARetestCount) : 0);
    header->SetQAKeepProductionPassBin(Header.QAKeepProductionPassBin.Valid() ? static_cast<bool>(Header.QAKeepProductionPassBin) : true);
    header->SetSamplingEnable(Header.SamplingEnable.Valid() ? static_cast<bool>(Header.SamplingEnable) : false);
    header->SetSkippingEnable(Header.SkippingEnable.Valid() ? static_cast<bool>(Header.SkippingEnable) : false);

    if (Header.Priority.Valid())
      header->SetBinPriority(Header.Priority == EXECUTION_ORDER_PRIORITY
                             ? LimitTableFileHeader::ExecutionOrder
                             : LimitTableFileHeader::SoftBin);
    else
      header->SetBinPriority(LimitTableFileHeader::Undefined);
  }

  //--------------------------------------------------------------------------
  bool LimitTable::GetQASampleAllSites() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitTable::GetQASampleAllSites()");

    const UTL_LimitTable *obj = getLimitTableObj(HD);
    if (obj && obj->GetFileHeader())
      return obj->GetFileHeader()->GetQASampleAllSites();

    return false;
  }

  //--------------------------------------------------------------------------
  void LimitTable::SetQASampleAllSites(bool Enable)
  { UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("LimitTable::SetQASampleAllSites(bool)");
    UTL_LimitTable *obj = getLimitTableObj(HD);
    if (!obj)
      return;

    LimitTableFileHeader *header = obj->AddFileHeader();
    if (header)
        header->SetQASampleAllSites(Enable);
  }

  //--------------------------------------------------------------------------
  bool LimitTable::GetImprovedUnitScaling() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitTable::GetImprovedUnitScaling()");

    const UTL_LimitTable *obj = getLimitTableObj(HD);
    if (obj)
        return obj->GetLimitScaleLevel() == 0 ? false : true;
    return false;
  }


  unsigned int LimitTable::GetTransactionCount() const
  { UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("LimitTable::GetTransactionCount()");

    const UTL_LimitTable *obj = getLimitTableObj(HD);
    if (obj)
        return obj->GetTransactionCount();
    return 0;
  }

  //--------------------------------------------------------------------------
  //--------------------------------------------------------------------------
  LimitTable LimitTable::Find(const StringS &name)
  { UTL_TRACE_OBJECTS_NONCONST();
    return((LimitTable)Object::Find((const char *)name, OBJ_LIMIT_TABLE));
  }

  //--------------------------------------------------------------------------
  LimitTable LimitTable::Find(const char *name)
  { UTL_TRACE_OBJECTS_NONCONST();
    return((LimitTable)Object::Find(name, OBJ_LIMIT_TABLE));
  }

  //--------------------------------------------------------------------------
  LimitTable LimitTable::Create()
  { UTL_TRACE_OBJECTS_NONCONST();
    return Object::Create(0, OBJ_LIMIT_TABLE);
  }

  //--------------------------------------------------------------------------
  LimitTable LimitTable::Create(const StringS &name)
  { UTL_TRACE_OBJECTS_NONCONST();
    return Object::Create((const char *)name, OBJ_LIMIT_TABLE);
  }

  //--------------------------------------------------------------------------
  LimitTable LimitTable::Create(const char *name)
  { UTL_TRACE_OBJECTS_NONCONST();
    return Object::Create(name, OBJ_LIMIT_TABLE);
  }

} // namespace UTL
//==============================================================================
