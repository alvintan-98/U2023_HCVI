/**
 * LimitTable.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <string>
#include "LimitTable.h"
#include "Bin.h"
#include "SubFlow.h"
#include "ObjectManager.h"
#include "UTL_OA_Bin.h"
#include "UTL_OA_SubFlow.h"
#include "UTL_OA_LimitTable.h"
#include "UTL_LimitTable.h"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<LIMIT_TABLE_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<LimitTableServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<LIMIT_TABLE_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) UTL_LimitTable(name.c_str());
        }

        LimitTableServantImpl::LimitTableServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {
        }

        ObjectData LimitTableServantImpl::Clone(std::string const & name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            if (!IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);

            auto * ptr   = GetUTL_LimitTable();
            auto * clone = new(BASE_SHMINFO) UTL_LimitTable(*ptr);
            clone->Rename(name.c_str());

            auto data = GetObjectData(*uipcGetServer(), clone);
            if (!data)
                throw std::runtime_error("Failed to clone object");

            return data->first;
        }
        
        UTL::LimitTable & LimitTableServantImpl::Get()
        {
            return cast<UTL::LimitTable>();
        }

        UTL_LimitTable * LimitTableServantImpl::GetUTL_LimitTable()
        {
            UTL_LimitTable * limitTable = static_cast<UTL_LimitTable*>(getBaseSymbol());
            if (!limitTable)
                throw std::runtime_error("Invalid object");
            return limitTable;
        }

        namespace
        {
            ObjectData GetObjData(BaseSymbol *obj)
            {
                return (obj ? ObjectManagerServantImpl::instance()->serve(obj) : ObjectData());
            }

            LimitStruct GetLimit(UTL_LimitStruct const * limit, GetDataContext const & context)
            {
                LimitStruct ret = LimitStruct();
                if (!limit)
                    return ret;

                ret.TestNumber         = limit->GetTestNumber();
                ret.Name               = (limit->GetName() ? : "");
                ret.Units              = (limit->GetUnits() ? : ""); 
                ret.DlogText           = (limit->GetDlogText() ? : ""); 
                ret.ArrayEnd           = limit->GetArrayEnd();
                ret.SimValue           = GetExpressionValues(limit->GetSimValue(), context);
                ret.SkippingEnable     = limit->GetSkippingEnable();
                ret.SamplingEnable     = limit->GetSamplingEnable();
                ret.SamplingStartAfter = limit->GetSamplingStartAfter();
                ret.SamplingInterval   = limit->GetSamplingInterval();

                switch (limit->GetIncrement()) {
                    case UTL_LimitStruct::IncByTestNum:
                        ret.IncrementBy = LT_INC_BY_TESTNUM;
                        break;

                    case UTL_LimitStruct::IncByLimitStruct:
                        ret.IncrementBy = LT_INC_BY_LIMITSTRUCT;
                        break;

                    default:
                        ret.IncrementBy = LT_NO_INC;
                        break;
                }

                int numSets = limit->GetNumberOfLimitSets();
                ret.LimitSets.reserve(numSets);
                for (int idx = 0; idx < numSets; ++idx)
                {
                    auto low  = GetExpressionValues(limit->GetLowLimit(idx), context);
                    auto high = GetExpressionValues(limit->GetHighLimit(idx), context);
                    auto bin  = GetObjData(limit->GetFailBin(idx));
                    ret.LimitSets.push_back(LimitSet{low, high, bin});
                }

                ret.QALimitSet.LowLimit  = GetExpressionValues(limit->GetQALowLimit(), context);
                ret.QALimitSet.HighLimit = GetExpressionValues(limit->GetQAHighLimit(), context);
                ret.QALimitSet.Bin       = GetObjData(limit->GetQABin());

                return ret;
            }

            std::vector<LimitGroup> GetGroups(UTL_LimitTable const * ptr, GetDataContext const & context)
            {
                int numGroups = ptr->GetNumGroups();
                std::vector<LimitGroup> ret;
                ret.reserve(numGroups);

                for (int idx = 0; idx < numGroups; ++idx)
                {
                    LimitTableGroup *grp = ptr->GetGroup(idx);
                    if (!grp)
                        continue;

                    int numLimits = grp->GetNumLimits();
                    std::vector<LimitStruct> limits;
                    limits.reserve(numLimits);

                    for (int lidx = 0; lidx < numLimits; ++lidx)
                    {
                        UTL_LimitStruct *limit = grp->GetLimit(lidx);
                        if (limit)
                            limits.push_back(GetLimit(limit, context));
                    }

                    const char *grpName = grp->GetName();
                    ret.push_back(LimitGroup{(grpName ? grpName : ""), limits});
                }

                return ret;
            }

            std::vector<LimitColumn> GetColumns(UTL_LimitTable const * ptr, GetDataContext const & context)
            {
                std::vector<LimitColumn> ret;

                std::vector<std::pair<UTL_LimitStruct::ColumnType, int>> colInfo = ptr->GetColInfo();
                ret.reserve(colInfo.size());

                for (auto itr = colInfo.begin(); itr != colInfo.end(); ++itr)
                {
                    LimitColumnType type = LT_TESTNUM;
                    switch (itr->first)
                    {
                        case UTL_LimitStruct::TestNum:          type = LT_TESTNUM; break;
                        case UTL_LimitStruct::Name:             type = LT_NAME; break;
                        case UTL_LimitStruct::LowLimit:         type = LT_LOWLIMIT; break;
                        case UTL_LimitStruct::HighLimit:        type = LT_HIGHLIMIT; break;
                        case UTL_LimitStruct::FailBin:          type = LT_BIN; break;
                        case UTL_LimitStruct::Units:            type = LT_UNITS; break;
                        case UTL_LimitStruct::DlogText:         type = LT_DLOGTEXT; break;
                        case UTL_LimitStruct::SimValue:         type = LT_SIMVALUE; break;
                        case UTL_LimitStruct::IncrementBy:      type = LT_INCREMENTBY; break;
                        case UTL_LimitStruct::ArrayEnd:         type = LT_ARRAYEND; break;
                        case UTL_LimitStruct::QALowLimit:       type = LT_QA_LOWLIMIT; break;
                        case UTL_LimitStruct::QAHighLimit:      type = LT_QA_HIGHLIMIT; break;
                        case UTL_LimitStruct::QABin:            type = LT_QA_BIN; break;
                        case UTL_LimitStruct::SkipEnable:       type = LT_SKIP_ENABLE; break;
                        case UTL_LimitStruct::SampleEnable:     type = LT_SAMPLE_ENABLE; break;
                        case UTL_LimitStruct::SampleStartAfter: type = LT_SAMPLE_STARTAFTER; break;
                        case UTL_LimitStruct::SampleInterval:   type = LT_SAMPLE_INTERVAL; break;
                        default: continue;
                    }

                    ret.push_back(LimitColumn{type, itr->second});
                }
                return ret;
            }

            LimitFileHeader GetFileHeader(LimitTableFileHeader const * hdr, GetDataContext const & context)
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

                ret.Name                    = (hdr->GetName() ? : "");
                ret.FileType                = (hdr->GetLimitType() ? : "");
                ret.Revision                = (hdr->GetRevision() ? : "");
                ret.Date                    = (hdr->GetDate() ? : "");
                ret.Comment                 = (hdr->GetComment() ? : "");
                ret.QAEnable                = hdr->GetQAEnable();
                ret.QABin                   = GetObjData(hdr->GetQABin());
                ret.QASampleBin             = GetObjData(hdr->GetQASampleBin());
                ret.QAStartAfter            = hdr->GetQAStartAfter();
                ret.QAInterval              = hdr->GetQAInterval();
                ret.QAStopAfter             = hdr->GetQAStopAfter();
                ret.QARetestCount           = hdr->GetQARetestCount();
                ret.QAKeepProductionPassBin = hdr->GetQAKeepProductionPassBin();
                ret.DowngradingEnable       = hdr->GetDowngradingEnable();
                ret.SkippingEnable          = hdr->GetSkippingEnable();
                ret.SamplingEnable          = hdr->GetSamplingEnable();

                auto subflow = hdr->GetQASubFlow();
                ret.QASubFlow = GetObjData(subflow ? subflow->GetSharedSubFlow() : 0);
                
                switch (hdr->GetBinPriority())
                {
                    case LimitTableFileHeader::SoftBin:
                        ret.BinPriority = LT_SOFT_BIN;
                        break;

                    case LimitTableFileHeader::ExecutionOrder:
                        ret.BinPriority = LT_EXECUTION_ORDER;
                        break;

                    default:
                        ret.BinPriority = LT_UNDEFINED;
                        break;
                }

                return ret;
            }
        }
        
        AllLimitTableData LimitTableServantImpl::GetData(GetDataContext const & context)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetUTL_LimitTable();
            auto & obj = Get();

            AllLimitTableData ret = AllLimitTableData();
            ret.Name          = obj.GetName().operator const char *();
            ret.Comment       = ptr->GetComment() ? : "";
            ret.CSVFile       = ptr->GetCSVFileName();
            ret.Groups        = GetGroups(ptr, context);
            ret.Columns       = GetColumns(ptr, context);
            ret.FileHeader    = GetFileHeader(ptr->GetFileHeader(), context);
            ret.LimitDefault  = GetLimit(ptr->GetLimitDefault(), context);
            ret.TransactionId = ptr->GetTransactionId();

            return ret;
        }

        void LimitTableServantImpl::SetComment(const std::string &comment)
        {
            ShmSemaphore sem;
            auto * limitTbl = GetLimitTable();
            SetProcessTypeAsUI ui;
            limitTbl->PutComment(comment.c_str());
        }

        void LimitTableServantImpl::SetCSVFile(const std::string &file)
        {
            ShmSemaphore sem;
            auto * limitTbl = GetLimitTable();
            SetProcessTypeAsUI ui;
            limitTbl->SetCSVFile(file.c_str());
        }

        void LimitTableServantImpl::LoadCSVFile()
        {
            ShmSemaphore sem;
            auto * limitTbl = GetLimitTable();
            SetProcessTypeAsUI ui;
            limitTbl->LoadCSVFile();
        }

        void LimitTableServantImpl::SaveCSVFile(const std::string &file)
        {
            ShmSemaphore sem;
            auto * limitTbl = GetLimitTable();
            SetProcessTypeAsUI ui;
            limitTbl->SaveCSVFile(file.c_str());
        }

        void LimitTableServantImpl::SetGroupName(int32_t group, const std::string &name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            if (name.empty())
                throw std::runtime_error("Invalid name");

            auto * limitTbl = GetUTL_LimitTable();
            auto * grp      = limitTbl->GetGroup(group);
            if (!grp)
                throw std::runtime_error("Invalid group");

            SetProcessTypeAsUI ui;
            grp->SetName(name.c_str());
        }

        void LimitTableServantImpl::InsertGroup(int32_t group, const std::string &name)
        {
            ShmSemaphore sem;
            auto * limitTbl = GetLimitTable();
            int    numGrps  = limitTbl->GetNumGroups();

            SetProcessTypeAsUI ui;
            int grp = 0;
            if (group == numGrps)
                grp = limitTbl->AppendGroup(name.c_str());
            else
                grp = limitTbl->InsertGroup(group, name.c_str());

            if (grp < 0)
                throw std::runtime_error("Failed to insert group");
        }

        void LimitTableServantImpl::DeleteGroup(int32_t group)
        {
            ShmSemaphore sem;
            auto * limitTbl = GetLimitTable();
            SetProcessTypeAsUI ui;
            if (!limitTbl->DeleteGroup(group))
                throw std::runtime_error("Failed to delete group");
        }

        void LimitTableServantImpl::StartNewGroup(int32_t group, int32_t row, const std::string &name)
        {
            ShmSemaphore sem;
            auto * limitTbl = GetLimitTable();
            SetProcessTypeAsUI ui;
            if (!limitTbl->StartNewGroup(group, row, name))
                throw std::runtime_error("Failed to start new group");
        }

        void LimitTableServantImpl::SetTestNumber(int32_t group, int32_t row, int32_t testNum)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetTestNumber(testNum);
        }

        void LimitTableServantImpl::SetName(int32_t group, int32_t row, const std::string &name)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetName(name.c_str());
        }

        void LimitTableServantImpl::SetUnits(int32_t group, int32_t row, const std::string &units)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetUnits(units.c_str());
        }

        void LimitTableServantImpl::SetDlogText(int32_t group, int32_t row, const std::string &text)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetDlogText(text.c_str());
        }

        void LimitTableServantImpl::SetIncrementBy(int32_t group, int32_t row, LTXC::ObjectAccess::LimitIncrementType incBy)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);

            UTL_LimitStruct::IncrementType inc;
            switch (incBy)
            {
                case LT_INC_BY_TESTNUM:     inc = UTL_LimitStruct::IncByTestNum;     break;
                case LT_INC_BY_LIMITSTRUCT: inc = UTL_LimitStruct::IncByLimitStruct; break;
                default:                    inc = UTL_LimitStruct::NoInc;            break;
            }

            SetProcessTypeAsUI ui;
            limit->SetIncrement(inc);
        }

        void LimitTableServantImpl::SetArrayEnd(int32_t group, int32_t row, bool arrayEnd)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetArrayEnd(arrayEnd);
        }

        void LimitTableServantImpl::SetSimValue(int32_t group, int32_t row, const std::string &value)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetSimValue(value.c_str());
        }

        void LimitTableServantImpl::SetSkippingEnable(int32_t group, int32_t row, bool enable)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetSkippingEnable(enable);
        }

        void LimitTableServantImpl::SetSamplingEnable(int32_t group, int32_t row, bool enable)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetSamplingEnable(enable);
        }

        void LimitTableServantImpl::SetSamplingStartAfter(int32_t group, int32_t row, int32_t num)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetSamplingStartAfter(num);
        }

        void LimitTableServantImpl::SetSamplingInterval(int32_t group, int32_t row, int32_t num)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetSamplingInterval(num);
        }

        void LimitTableServantImpl::SetQALowLimit(int32_t group, int32_t row, const std::string &value)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetQALowLimit(value.c_str());
        }

        void LimitTableServantImpl::SetQAHighLimit(int32_t group, int32_t row, const std::string &value)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetQAHighLimit(value.c_str());
        }

        void LimitTableServantImpl::SetQABin(int32_t group, int32_t row, const LTXC::Uipc::Object &bin)
        {
            ShmSemaphore sem;
            auto *limit  = GetLimitStruct(group, row);
            auto *binObj = GetBin(bin);
            SetProcessTypeAsUI ui;
            limit->SetQABin(binObj);
        }

        void LimitTableServantImpl::ClearQABin(int32_t group, int32_t row)
        {
            ShmSemaphore sem;
            auto *limit  = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetQABin(static_cast<EVO_Bin *>(0));
        }

        void LimitTableServantImpl::SetLowLimit(int32_t group, int32_t row, int32_t limitSet, const std::string &value)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetLowLimit(value.c_str(), limitSet);
        }

        void LimitTableServantImpl::SetHighLimit(int32_t group, int32_t row, int32_t limitSet, const std::string &value)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetHighLimit(value.c_str(), limitSet);
        }

        void LimitTableServantImpl::SetBin(int32_t group, int32_t row, int32_t limitSet, const LTXC::Uipc::Object &bin)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            auto *binObj = GetBin(bin);
            SetProcessTypeAsUI ui;
            limit->SetFailBin(binObj, limitSet);
        }

        void LimitTableServantImpl::ClearBin(int32_t group, int32_t row, int32_t limitSet)
        {
            ShmSemaphore sem;
            UTL_LimitStruct *limit = GetLimitStruct(group, row);
            SetProcessTypeAsUI ui;
            limit->SetFailBin(static_cast<EVO_Bin *>(0), limitSet);
        }

        void LimitTableServantImpl::InsertRow(int32_t group, int32_t row)
        {
            ShmSemaphore sem;
            auto * limitTbl = GetLimitTable();
            SetProcessTypeAsUI ui;
            if (!limitTbl->AddLimit(group, row))
                throw std::runtime_error("Failed to insert row");
        }

        void LimitTableServantImpl::DeleteRow(int32_t group, int32_t row)
        {
            ShmSemaphore sem;
            auto * limitTbl = GetLimitTable();
            SetProcessTypeAsUI ui;
            if (!limitTbl->DeleteLimit(group, row))
                throw std::runtime_error("Failed to delete row");
        }

        void LimitTableServantImpl::AddLimitSet()
        {
            ShmSemaphore sem;
            auto * limitTbl = GetLimitTable();
            SetProcessTypeAsUI ui;
            limitTbl->AddLimitSet();
        }

        void LimitTableServantImpl::AddQALimitSet()
        {
            ShmSemaphore sem;
            auto * limitTbl = GetLimitTable();
            SetProcessTypeAsUI ui;
            limitTbl->AddQALimitSet();
        }

        void LimitTableServantImpl::AddSkippingCol()
        {
            ShmSemaphore sem;
            auto * limitTbl = GetLimitTable();
            SetProcessTypeAsUI ui;
            limitTbl->AddSkippingCol();
        }

        void LimitTableServantImpl::AddSamplingCols()
        {
            ShmSemaphore sem;
            auto * limitTbl = GetLimitTable();
            SetProcessTypeAsUI ui;
            limitTbl->AddSamplingCols();
        }

        void LimitTableServantImpl::SetFileHeaderName(const std::string &name)
        {
            ShmSemaphore sem;
            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetName(name.c_str());
        }

        void LimitTableServantImpl::SetFileHeaderFileType(const std::string &type)
        {
            ShmSemaphore sem;
            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetLimitType(type.c_str());
        }

        void LimitTableServantImpl::SetFileHeaderRevision(const std::string &type)
        {
            ShmSemaphore sem;
            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetRevision(type.c_str());
        }

        void LimitTableServantImpl::SetFileHeaderDate(const std::string &type)
        {
            ShmSemaphore sem;
            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetDate(type.c_str());
        }

        void LimitTableServantImpl::SetFileHeaderComment(const std::string &type)
        {
            ShmSemaphore sem;
            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetComment(type.c_str());
        }

        void LimitTableServantImpl::SetFileHeaderQAEnable(bool enable)
        {
            ShmSemaphore sem;
            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetQAEnable(enable);
        }

        void LimitTableServantImpl::SetFileHeaderQAStartAfter(int32_t num)
        {
            ShmSemaphore sem;
            if (num < -1)
                throw std::runtime_error("Invalid QAStartAfter");

            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetQAStartAfter(num);
        }

        void LimitTableServantImpl::SetFileHeaderQAInterval(int32_t num)
        {
            ShmSemaphore sem;
            if (num < -1)
                throw std::runtime_error("Invalid QAInterval");

            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetQAInterval(num);
        }

        void LimitTableServantImpl::SetFileHeaderQAStopAfter(int32_t num)
        {
            ShmSemaphore sem;
            if (num < -1)
                throw std::runtime_error("Invalid QAStopAfter");

            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetQAStopAfter(num);
        }

        void LimitTableServantImpl::SetFileHeaderQARetestCount(int32_t num)
        {
            ShmSemaphore sem;
            if (num < -1)
                throw std::runtime_error("Invalid QARetestCount");

            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetQARetestCount(num);
        }

        void LimitTableServantImpl::SetFileHeaderQAKeepProductionPassBin(bool keep)
        {
            ShmSemaphore sem;
            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetQAKeepProductionPassBin(keep);
        }

        void LimitTableServantImpl::SetFileHeaderDowngradingEnable(bool enable)
        {
            ShmSemaphore sem;
            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetDowngradingEnable(enable);
        }

        void LimitTableServantImpl::SetFileHeaderSkippingEnable(bool enable)
        {
            ShmSemaphore sem;
            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetSkippingEnable(enable);
        }

        void LimitTableServantImpl::SetFileHeaderSamplingEnable(bool enable)
        {
            ShmSemaphore sem;
            auto * filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetSamplingEnable(enable);
        }

        void LimitTableServantImpl::SetFileHeaderBinPriority(LTXC::ObjectAccess::LimitBinPriority priority)
        {
            ShmSemaphore sem;
            auto * filehdr = GetLimitTableFileHeader();

            LimitTableFileHeader::BinPriority binPr;
            switch (priority)
            {
                case LT_SOFT_BIN:        binPr = LimitTableFileHeader::SoftBin; break;
                case LT_EXECUTION_ORDER: binPr = LimitTableFileHeader::ExecutionOrder; break;
                default:                 binPr = LimitTableFileHeader::Undefined; break;
            }

            SetProcessTypeAsUI ui;
            filehdr->SetBinPriority(binPr);
        }

        void LimitTableServantImpl::SetFileHeaderQASubFlow(const LTXC::Uipc::Object &subflow)
        {
            ShmSemaphore sem;

            std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(subflow.uipcGetObjectId());
            if (!servant)
                throw std::runtime_error("Invalid SubFlow");

            auto subflowObj = dynamic_cast<SubFlowServantImpl*>(servant.get());
            if (!subflowObj)
                throw std::runtime_error("Invalid SubFlow");

            auto *filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetQASubFlow(subflowObj->getEVO_SubFlow());
        }

        void LimitTableServantImpl::ClearFileHeaderQASubFlow()
        {
            ShmSemaphore sem;
            auto *filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetQASubFlow(static_cast<EVO_SubFlow *>(0));
        }

        void LimitTableServantImpl::SetFileHeaderQABin(const LTXC::Uipc::Object &bin)
        {
            ShmSemaphore sem;
            auto *binObj  = GetBin(bin);
            auto *filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetQABin(binObj);
        }

        void LimitTableServantImpl::ClearFileHeaderQABin()
        {
            ShmSemaphore sem;
            auto *filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetQABin(static_cast<EVO_Bin *>(0));
        }

        void LimitTableServantImpl::SetFileHeaderQASampleBin(const LTXC::Uipc::Object &bin)
        {
            ShmSemaphore sem;
            auto *binObj  = GetBin(bin);
            auto *filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetQASampleBin(binObj);
        }

        void LimitTableServantImpl::ClearFileHeaderQASampleBin()
        {
            ShmSemaphore sem;
            auto *filehdr = GetLimitTableFileHeader();
            SetProcessTypeAsUI ui;
            filehdr->SetQASampleBin(0);
        }


        UTL_LimitTable *LimitTableServantImpl::GetLimitTable()
        {
            if (!valid())
                throw std::runtime_error("Invalid object");

            return GetUTL_LimitTable();
        }

        UTL_LimitStruct *LimitTableServantImpl::GetLimitStruct(int32_t group, int32_t row)
        {
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * limitTbl = GetUTL_LimitTable();

            UTL_LimitStruct *limit = 0;
            if (group < 0) // LimitDefault
                limit = limitTbl->AddLimitDefault(); // add default if not defined
            else
                limit = limitTbl->GetLimit(group, row);

            if (!limit)
                throw std::runtime_error("Invalid group or row");

            return limit;
        }

        LimitTableFileHeader *LimitTableServantImpl::GetLimitTableFileHeader()
        {
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * limitTbl = GetUTL_LimitTable();
            return limitTbl->AddFileHeader(); // add if not defined
        }

        EVO_Bin *LimitTableServantImpl::GetBin(const LTXC::Uipc::Object &bin)
        {
            std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(bin.uipcGetObjectId());
            if (!servant)
                throw std::runtime_error("Invalid Bin");

            auto binObj = dynamic_cast<BinServantImpl*>(servant.get());
            if (!binObj)
                throw std::runtime_error("Invalid Bin");

            return binObj->GetEVO_Bin();
        }
    }
}
