/**
 * LimitTable.cpp
 *
 * (C) Copyright 2018 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */
#include "LimitTableImpl.h"
#include "BinImpl.h"
#include "SubFlowImpl.h"
#include "BaseSymbolLookupImpl.h"
#include "UTL_LimitTable.h"
#include "UBIBaseSymbolCommon.h"

using namespace LTXC::UBI;


namespace
{
//
// This class is an abstract interface for UBIBaseSymbolLookupImpl
class UBIBinImplFactory : public UBIBaseSymbolFactory
{
public:
    UBIBinImplFactory()
        : UBIBaseSymbolFactory("LimitTable", EV_LIMIT_TABLE, UBILimitTableImpl::uipcClassId) // registers with UBIBaseSymbolLookupImpl
    {
    }
    ~UBIBinImplFactory() {}

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateImplClass(BaseSymbol* symbol)
    {
        return (std::shared_ptr<LTXC::Uipc::Servant>(new UBILimitTableImpl(symbol)));
    }

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateBaseSymbol(const std::string& name, const std::string& /*existingName*/)
    {
        // TODO: support copy constructor
        BaseSymbol* newBaseSymbol = new (BASE_SHARED_SHMINFO) UTL_LimitTable(name.c_str());
        return (CreateImplClass(newBaseSymbol));
    }

    // static initialization will create and register this class upon library load
} factoryObject;
}


UBILimitTableImpl::UBILimitTableImpl(BaseSymbol* symbol)
    : UBIBaseSymbolImpl(symbol)
{
}

UTL_LimitTable* UBILimitTableImpl::GetLimitTable()
{
    UTL_LimitTable* ptr = static_cast<UTL_LimitTable*>(getPtr());
    if (!ptr)
        throw std::runtime_error("Invalid object");
    if (EV_CURTP->GetProtectedProgram())
        throw runtime_error(std::string("LimitTable object ") + ptr->GetFullName() + " is not allowed to access.");
    return ptr;
}


namespace
{
UBIReference GetObjRef(BaseSymbol* obj)
{
    return UBIBaseSymbolLookupImpl::instance().getBaseSymbolReference(obj);
}

LimitStruct GetLimit(UTL_LimitStruct const* limit, GetDataContext const& context)
{
    LimitStruct ret = LimitStruct();
    if (!limit)
        return ret;

    ret.TestNumber         = limit->GetTestNumber();
    ret.Name               = (limit->GetName() ?: "");
    ret.Units              = (limit->GetUnits() ?: "");
    ret.DlogText           = (limit->GetDlogText() ?: "");
    ret.ArrayEnd           = limit->GetArrayEnd();
    ret.SimValue           = GetExpressionValues(limit->GetSimValue(), context);
    ret.SkippingEnable     = limit->GetSkippingEnable();
    ret.SamplingEnable     = limit->GetSamplingEnable();
    ret.SamplingStartAfter = limit->GetSamplingStartAfter();
    ret.SamplingInterval   = limit->GetSamplingInterval();

    switch (limit->GetIncrement())
    {
    case UTL_LimitStruct::IncByTestNum:
        ret.IncrementBy = LimitIncrementType::INC_BY_TESTNUM;
        break;

    case UTL_LimitStruct::IncByLimitStruct:
        ret.IncrementBy = LimitIncrementType::INC_BY_LIMITSTRUCT;
        break;

    default:
        ret.IncrementBy = LimitIncrementType::NO_INC;
        break;
    }

    int numSets = limit->GetNumberOfLimitSets();
    ret.LimitSets.reserve(numSets);
    for (int idx = 0; idx < numSets; ++idx)
    {
        auto low  = GetExpressionValues(limit->GetLowLimit(idx), context);
        auto high = GetExpressionValues(limit->GetHighLimit(idx), context);
        auto bin  = GetObjRef(limit->GetFailBin(idx));
        ret.LimitSets.push_back(LTXC::UBI::LimitSet {low, high, bin});
    }

    ret.QALimitSet.LowLimit  = GetExpressionValues(limit->GetQALowLimit(), context);
    ret.QALimitSet.HighLimit = GetExpressionValues(limit->GetQAHighLimit(), context);
    ret.QALimitSet.Bin       = GetObjRef(limit->GetQABin());

    return ret;
}

std::vector<LimitGroup> GetGroups(UTL_LimitTable const* ptr, GetDataContext const& context)
{
    int                     numGroups = ptr->GetNumGroups();
    std::vector<LimitGroup> ret;
    ret.reserve(numGroups);

    for (int idx = 0; idx < numGroups; ++idx)
    {
        LimitTableGroup* grp = ptr->GetGroup(idx);
        if (!grp)
            continue;

        int                      numLimits = grp->GetNumLimits();
        std::vector<LimitStruct> limits;
        limits.reserve(numLimits);

        for (int lidx = 0; lidx < numLimits; ++lidx)
        {
            UTL_LimitStruct* limit = grp->GetLimit(lidx);
            if (limit)
                limits.push_back(GetLimit(limit, context));
        }

        const char* grpName = grp->GetName();
        ret.push_back(LimitGroup {(grpName ? grpName : ""), limits});
    }

    return ret;
}

std::vector<LimitColumn> GetColumns(UTL_LimitTable const* ptr, GetDataContext const& context)
{
    std::vector<LimitColumn> ret;

    std::vector<std::pair<UTL_LimitStruct::ColumnType, int>> colInfo = ptr->GetColInfo();
    ret.reserve(colInfo.size());

    for (auto itr = colInfo.begin(); itr != colInfo.end(); ++itr)
    {
        LimitColumnType type = LimitColumnType::TESTNUM;
        switch (itr->first)
        {
        case UTL_LimitStruct::TestNum: type = LimitColumnType::TESTNUM; break;
        case UTL_LimitStruct::Name: type = LimitColumnType::NAME; break;
        case UTL_LimitStruct::LowLimit: type = LimitColumnType::LOWLIMIT; break;
        case UTL_LimitStruct::HighLimit: type = LimitColumnType::HIGHLIMIT; break;
        case UTL_LimitStruct::FailBin: type = LimitColumnType::BIN; break;
        case UTL_LimitStruct::Units: type = LimitColumnType::UNITS; break;
        case UTL_LimitStruct::DlogText: type = LimitColumnType::DLOGTEXT; break;
        case UTL_LimitStruct::SimValue: type = LimitColumnType::SIMVALUE; break;
        case UTL_LimitStruct::IncrementBy: type = LimitColumnType::INCREMENTBY; break;
        case UTL_LimitStruct::ArrayEnd: type = LimitColumnType::ARRAYEND; break;
        case UTL_LimitStruct::QALowLimit: type = LimitColumnType::QA_LOWLIMIT; break;
        case UTL_LimitStruct::QAHighLimit: type = LimitColumnType::QA_HIGHLIMIT; break;
        case UTL_LimitStruct::QABin: type = LimitColumnType::QA_BIN; break;
        case UTL_LimitStruct::SkipEnable: type = LimitColumnType::SKIP_ENABLE; break;
        case UTL_LimitStruct::SampleEnable: type = LimitColumnType::SAMPLE_ENABLE; break;
        case UTL_LimitStruct::SampleStartAfter: type = LimitColumnType::SAMPLE_STARTAFTER; break;
        case UTL_LimitStruct::SampleInterval: type = LimitColumnType::SAMPLE_INTERVAL; break;
        default: continue;
        }

        ret.push_back(LimitColumn {type, itr->second});
    }
    return ret;
}

LimitFileHeader GetFileHeader(LimitTableFileHeader const* hdr, GetDataContext const& context)
{
    LimitFileHeader ret = LimitFileHeader();
    if (!hdr)
    {
        ret.QAStartAfter  = -1;
        ret.QAInterval    = -1;
        ret.QAStopAfter   = -1;
        ret.QARetestCount = -1;
        return ret;
    }

    ret.Name                    = (hdr->GetName() ?: "");
    ret.FileType                = (hdr->GetLimitType() ?: "");
    ret.Revision                = (hdr->GetRevision() ?: "");
    ret.Date                    = (hdr->GetDate() ?: "");
    ret.Comment                 = (hdr->GetComment() ?: "");
    ret.QAEnable                = hdr->GetQAEnable();
    ret.QASubFlow               = GetObjRef(hdr->GetQASubFlow());
    ret.QABin                   = GetObjRef(hdr->GetQABin());
    ret.QASampleBin             = GetObjRef(hdr->GetQASampleBin());
    ret.QAStartAfter            = hdr->GetQAStartAfter();
    ret.QAInterval              = hdr->GetQAInterval();
    ret.QAStopAfter             = hdr->GetQAStopAfter();
    ret.QARetestCount           = hdr->GetQARetestCount();
    ret.QAKeepProductionPassBin = hdr->GetQAKeepProductionPassBin();
    ret.QALimitsRequired        = hdr->GetQALimitsRequired();
    ret.DowngradingEnable       = hdr->GetDowngradingEnable();
    ret.SkippingEnable          = hdr->GetSkippingEnable();
    ret.SamplingEnable          = hdr->GetSamplingEnable();

    switch (hdr->GetBinPriority())
    {
    case LimitTableFileHeader::SoftBin:
        ret.BinPriority = LimitBinPriority::SOFT_BIN;
        break;

    case LimitTableFileHeader::ExecutionOrder:
        ret.BinPriority = LimitBinPriority::EXECUTION_ORDER;
        break;

    default:
        ret.BinPriority = LimitBinPriority::UNDEFINED;
        break;
    }

    return ret;
}
}

AllLimitTableData UBILimitTableImpl::GetData(GetDataContext&& context)
{
    SharedMemory::lock shmLock;
    UTL_LimitTable*    ptr = GetLimitTable();

    AllLimitTableData ret = AllLimitTableData();
    ret.CSVFile           = ptr->GetCSVFileName();
    ret.Groups            = GetGroups(ptr, context);
    ret.Columns           = GetColumns(ptr, context);
    ret.FileHeader        = GetFileHeader(ptr->GetFileHeader(), context);
    ret.LimitDefault      = GetLimit(ptr->GetLimitDefault(), context);
    // Put this last so that transactionId gets populated after all of the other calls
    getBaseData(ret);

    return ret;
}

void UBILimitTableImpl::SetCSVFile(std::string&& file)
{
    SharedMemory::lock shmLock;
    GetLimitTable()->SetCSVFile(file.c_str());
}

void UBILimitTableImpl::LoadCSVFile()
{
    SharedMemory::lock shmLock;
    GetLimitTable()->LoadCSVFile();
}

void UBILimitTableImpl::SaveCSVFile(std::string&& file)
{
    SharedMemory::lock shmLock;
    GetLimitTable()->SaveCSVFile(file.c_str());
}

void UBILimitTableImpl::SetGroupName(int32_t group, std::string&& name)
{
    SharedMemory::lock shmLock;
    UTL_LimitTable*    limitTbl = GetLimitTable();

    if (name.empty())
        throw std::runtime_error("Invalid name");

    LimitTableGroup* grp = limitTbl->GetGroup(group);
    if (!grp)
        throw std::runtime_error("Invalid group");

    grp->SetName(name.c_str());
}

void UBILimitTableImpl::InsertGroup(int32_t group, std::string&& name)
{
    SharedMemory::lock shmLock;
    UTL_LimitTable*    limitTbl = GetLimitTable();
    int                numGrps  = limitTbl->GetNumGroups();

    int grp = 0;
    if (group == numGrps)
        grp = limitTbl->AppendGroup(name.c_str());
    else
        grp = limitTbl->InsertGroup(group, name.c_str());

    if (grp < 0)
        throw std::runtime_error("Failed to insert group");
}

void UBILimitTableImpl::DeleteGroup(int32_t group)
{
    SharedMemory::lock shmLock;
    if (!GetLimitTable()->DeleteGroup(group))
        throw std::runtime_error("Failed to delete group");
}

void UBILimitTableImpl::StartNewGroup(int32_t group, int32_t row, std::string&& name)
{
    SharedMemory::lock shmLock;
    if (!GetLimitTable()->StartNewGroup(group, row, name))
        throw std::runtime_error("Failed to start new group");
}

void UBILimitTableImpl::SetTestNumber(int32_t group, int32_t row, int32_t testNum)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetTestNumber(testNum);
}

void UBILimitTableImpl::SetName(int32_t group, int32_t row, std::string&& name)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetName(name.c_str());
}

void UBILimitTableImpl::SetUnits(int32_t group, int32_t row, std::string&& units)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetUnits(units.c_str());
}

void UBILimitTableImpl::SetDlogText(int32_t group, int32_t row, std::string&& text)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetDlogText(text.c_str());
}

void UBILimitTableImpl::SetIncrementBy(int32_t group, int32_t row, LTXC::UBI::LimitIncrementType incBy)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);

    UTL_LimitStruct::IncrementType inc;
    switch (incBy)
    {
    case LimitIncrementType::INC_BY_TESTNUM: inc = UTL_LimitStruct::IncByTestNum; break;
    case LimitIncrementType::INC_BY_LIMITSTRUCT: inc = UTL_LimitStruct::IncByLimitStruct; break;
    default: inc = UTL_LimitStruct::NoInc; break;
    }

    limit->SetIncrement(inc);
}

void UBILimitTableImpl::SetArrayEnd(int32_t group, int32_t row, bool arrayEnd)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetArrayEnd(arrayEnd);
}

void UBILimitTableImpl::SetSimValue(int32_t group, int32_t row, std::string&& value)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetSimValue(value.c_str());
}

void UBILimitTableImpl::SetSkippingEnable(int32_t group, int32_t row, bool enable)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetSkippingEnable(enable);
}

void UBILimitTableImpl::SetSamplingEnable(int32_t group, int32_t row, bool enable)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetSamplingEnable(enable);
}

void UBILimitTableImpl::SetSamplingStartAfter(int32_t group, int32_t row, int32_t num)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetSamplingStartAfter(num);
}

void UBILimitTableImpl::SetSamplingInterval(int32_t group, int32_t row, int32_t num)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetSamplingInterval(num);
}

void UBILimitTableImpl::SetQALowLimit(int32_t group, int32_t row, std::string&& value)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetQALowLimit(value.c_str());
}

void UBILimitTableImpl::SetQAHighLimit(int32_t group, int32_t row, std::string&& value)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetQAHighLimit(value.c_str());
}

void UBILimitTableImpl::SetQABin(int32_t group, int32_t row, const UBIBin& bin)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit  = GetLimitStruct(group, row);
    EVO_Bin*           binObj = GetBin(bin);
    limit->SetQABin(binObj);
}

void UBILimitTableImpl::ClearQABin(int32_t group, int32_t row)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetQABin(static_cast<EVO_Bin*>(0));
}

void UBILimitTableImpl::SetLowLimit(int32_t group, int32_t row, int32_t limitSet, std::string&& value)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetLowLimit(value.c_str(), limitSet);
}

void UBILimitTableImpl::SetHighLimit(int32_t group, int32_t row, int32_t limitSet, std::string&& value)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetHighLimit(value.c_str(), limitSet);
}

void UBILimitTableImpl::SetBin(int32_t group, int32_t row, int32_t limitSet, const UBIBin& bin)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit  = GetLimitStruct(group, row);
    EVO_Bin*           binObj = GetBin(bin);
    limit->SetFailBin(binObj, limitSet);
}

void UBILimitTableImpl::ClearBin(int32_t group, int32_t row, int32_t limitSet)
{
    SharedMemory::lock shmLock;
    UTL_LimitStruct*   limit = GetLimitStruct(group, row);
    limit->SetFailBin(static_cast<EVO_Bin*>(0), limitSet);
}

void UBILimitTableImpl::InsertRow(int32_t group, int32_t row)
{
    SharedMemory::lock shmLock;
    if (!GetLimitTable()->AddLimit(group, row))
        throw std::runtime_error("Failed to insert row");
}

void UBILimitTableImpl::DeleteRow(int32_t group, int32_t row)
{
    SharedMemory::lock shmLock;
    if (!GetLimitTable()->DeleteLimit(group, row))
        throw std::runtime_error("Failed to delete row");
}

void UBILimitTableImpl::AddLimitSet()
{
    SharedMemory::lock shmLock;
    GetLimitTable()->AddLimitSet();
}

void UBILimitTableImpl::AddQALimitSet()
{
    SharedMemory::lock shmLock;
    GetLimitTable()->AddQALimitSet();
}

void UBILimitTableImpl::AddSkippingCol()
{
    SharedMemory::lock shmLock;
    GetLimitTable()->AddSkippingCol();
}

void UBILimitTableImpl::AddSamplingCols()
{
    SharedMemory::lock shmLock;
    GetLimitTable()->AddSamplingCols();
}

void UBILimitTableImpl::SetFileHeaderName(std::string&& name)
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetName(name.c_str());
}

void UBILimitTableImpl::SetFileHeaderFileType(std::string&& type)
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetLimitType(type.c_str());
}

void UBILimitTableImpl::SetFileHeaderRevision(std::string&& type)
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetRevision(type.c_str());
}

void UBILimitTableImpl::SetFileHeaderDate(std::string&& type)
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetDate(type.c_str());
}

void UBILimitTableImpl::SetFileHeaderComment(std::string&& type)
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetComment(type.c_str());
}

void UBILimitTableImpl::SetFileHeaderQAEnable(bool enable)
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetQAEnable(enable);
}

void UBILimitTableImpl::SetFileHeaderQAStartAfter(int32_t num)
{
    SharedMemory::lock shmLock;
    if (num < -1)
        throw std::runtime_error("Invalid QAStartAfter");

    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetQAStartAfter(num);
}

void UBILimitTableImpl::SetFileHeaderQAInterval(int32_t num)
{
    SharedMemory::lock shmLock;
    if (num < -1)
        throw std::runtime_error("Invalid QAInterval");

    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetQAInterval(num);
}

void UBILimitTableImpl::SetFileHeaderQAStopAfter(int32_t num)
{
    SharedMemory::lock shmLock;
    if (num < -1)
        throw std::runtime_error("Invalid QAStopAfter");

    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetQAStopAfter(num);
}

void UBILimitTableImpl::SetFileHeaderQARetestCount(int32_t num)
{
    SharedMemory::lock shmLock;
    if (num < -1)
        throw std::runtime_error("Invalid QARetestCount");

    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetQARetestCount(num);
}

void UBILimitTableImpl::SetFileHeaderQAKeepProductionPassBin(bool keep)
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetQAKeepProductionPassBin(keep);
}

void UBILimitTableImpl::SetFileHeaderQALimitsRequired(bool required)
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetQALimitsRequired(required);
}

void UBILimitTableImpl::SetFileHeaderDowngradingEnable(bool enable)
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetDowngradingEnable(enable);
}

void UBILimitTableImpl::SetFileHeaderSkippingEnable(bool enable)
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetSkippingEnable(enable);
}

void UBILimitTableImpl::SetFileHeaderSamplingEnable(bool enable)
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetSamplingEnable(enable);
}

void UBILimitTableImpl::SetFileHeaderBinPriority(LTXC::UBI::LimitBinPriority priority)
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();

    LimitTableFileHeader::BinPriority binPr;
    switch (priority)
    {
    case LimitBinPriority::SOFT_BIN: binPr = LimitTableFileHeader::SoftBin; break;
    case LimitBinPriority::EXECUTION_ORDER: binPr = LimitTableFileHeader::ExecutionOrder; break;
    default: binPr = LimitTableFileHeader::Undefined; break;
    }

    filehdr->SetBinPriority(binPr);
}

void UBILimitTableImpl::SetFileHeaderQASubFlow(const UBISubFlow& subflow)
{
    SharedMemory::lock shmLock;

    std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(subflow.uipcGetObjectId());
    if (!servant)
        throw std::runtime_error("Invalid SubFlow");

    auto subflowImpl = dynamic_cast<UBISubFlowImpl*>(servant.get());
    if (!subflowImpl)
        throw std::runtime_error("Invalid SubFlow");

    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetQASubFlow(subflowImpl->GetSubFlow());
}

void UBILimitTableImpl::ClearFileHeaderQASubFlow()
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetQASubFlow(static_cast<EVO_SubFlow*>(0));
}

void UBILimitTableImpl::SetFileHeaderQABin(const UBIBin& bin)
{
    SharedMemory::lock    shmLock;
    EVO_Bin*              binObj  = GetBin(bin);
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetQABin(binObj);
}

void UBILimitTableImpl::ClearFileHeaderQABin()
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetQABin(static_cast<EVO_Bin*>(0));
}

void UBILimitTableImpl::SetFileHeaderQASampleBin(const UBIBin& bin)
{
    SharedMemory::lock    shmLock;
    EVO_Bin*              binObj  = GetBin(bin);
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetQASampleBin(binObj);
}

void UBILimitTableImpl::ClearFileHeaderQASampleBin()
{
    SharedMemory::lock    shmLock;
    LimitTableFileHeader* filehdr = GetLimitTableFileHeader();
    filehdr->SetQASampleBin(0);
}


UTL_LimitStruct* UBILimitTableImpl::GetLimitStruct(int32_t group, int32_t row)
{
    UTL_LimitTable*  limitTbl = GetLimitTable();
    UTL_LimitStruct* limit    = 0;

    if (group < 0)                           // LimitDefault
        limit = limitTbl->AddLimitDefault(); // add default if not defined
    else
        limit = limitTbl->GetLimit(group, row);

    if (!limit)
        throw std::runtime_error("Invalid group or row");

    return limit;
}

LimitTableFileHeader* UBILimitTableImpl::GetLimitTableFileHeader()
{
    return GetLimitTable()->AddFileHeader(); // add if not defined
}

EVO_Bin* UBILimitTableImpl::GetBin(const UBIBin& bin)
{
    std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(bin.uipcGetObjectId());
    if (!servant)
        throw std::runtime_error("Invalid Bin");

    auto binImpl = dynamic_cast<UBIBinImpl*>(servant.get());
    if (!binImpl)
        throw std::runtime_error("Invalid Bin");

    return binImpl->GetBin();
}
