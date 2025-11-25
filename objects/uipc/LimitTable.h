/**
 * LimitTable.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/LimitTableInterface.h"
#include "client_lib/Common.h"

namespace UTL { class LimitTable; }
class UTL_LimitTable;
class UTL_LimitStruct;
class LimitTableFileHeader;
class EVO_Bin;

namespace LTXC
{
    namespace ObjectAccess
    {
        class LimitTableServantImpl : virtual public LTXC::ObjectAccess::LimitTableServant, virtual public ObjectServantImpl
        {
        public:
            LimitTableServantImpl(BaseSymbol * ptr);
            virtual ~LimitTableServantImpl() {}
            virtual LTXC::ObjectAccess::ObjectData Clone(std::string const &);

            virtual AllLimitTableData GetData(GetDataContext const &);

            virtual void SetComment(const std::string &comment);

            // CSV File
            virtual void SetCSVFile(const std::string &file);
            virtual void LoadCSVFile();
            virtual void SaveCSVFile(const std::string &file);

            // Group
            virtual void SetGroupName(int32_t group, const std::string &name);
            virtual void InsertGroup(int32_t group, const std::string &name);
            virtual void DeleteGroup(int32_t group);
            virtual void StartNewGroup(int32_t group, int32_t row, const std::string &name);

            // LimitStruct
            virtual void SetTestNumber(int32_t group, int32_t row, int32_t testNum);
            virtual void SetName(int32_t group, int32_t row, const std::string &name);
            virtual void SetUnits(int32_t group, int32_t row, const std::string &units);
            virtual void SetDlogText(int32_t group, int32_t row, const std::string &text);
            virtual void SetIncrementBy(int32_t group, int32_t row, LTXC::ObjectAccess::LimitIncrementType incBy);
            virtual void SetArrayEnd(int32_t group, int32_t row, bool arrayEnd);
            virtual void SetSimValue(int32_t group, int32_t row, const std::string &value);
            virtual void SetSkippingEnable(int32_t group, int32_t row, bool enable);
            virtual void SetSamplingEnable(int32_t group, int32_t row, bool enable);
            virtual void SetSamplingStartAfter(int32_t group, int32_t row, int32_t num);
            virtual void SetSamplingInterval(int32_t group, int32_t row, int32_t num);
            virtual void SetQALowLimit(int32_t group, int32_t row, const std::string &value);
            virtual void SetQAHighLimit(int32_t group, int32_t row, const std::string &value);
            virtual void SetQABin(int32_t group, int32_t row, const LTXC::Uipc::Object &bin);
            virtual void ClearQABin(int32_t group, int32_t row);

            virtual void SetLowLimit(int32_t group, int32_t row, int32_t limitSet, const std::string &value);
            virtual void SetHighLimit(int32_t group, int32_t row, int32_t limitSet, const std::string &value);
            virtual void SetBin(int32_t group, int32_t row, int32_t limitSet, const LTXC::Uipc::Object &bin);
            virtual void ClearBin(int32_t group, int32_t row, int32_t limitSet);

            virtual void InsertRow(int32_t group, int32_t row);
            virtual void DeleteRow(int32_t group, int32_t row);

            // Column operations
            virtual void AddLimitSet();
            virtual void AddQALimitSet();
            virtual void AddSkippingCol();
            virtual void AddSamplingCols();

            // FileHeader
            virtual void SetFileHeaderName(const std::string &name);
            virtual void SetFileHeaderFileType(const std::string &type);
            virtual void SetFileHeaderRevision(const std::string &revision);
            virtual void SetFileHeaderDate(const std::string &date);
            virtual void SetFileHeaderComment(const std::string &comment);
            virtual void SetFileHeaderQAEnable(bool enable);
            virtual void SetFileHeaderQAStartAfter(int32_t num);
            virtual void SetFileHeaderQAInterval(int32_t num);
            virtual void SetFileHeaderQAStopAfter(int32_t num);
            virtual void SetFileHeaderQARetestCount(int32_t num);
            virtual void SetFileHeaderQAKeepProductionPassBin(bool keep);
            virtual void SetFileHeaderDowngradingEnable(bool enable);
            virtual void SetFileHeaderSkippingEnable(bool enable);
            virtual void SetFileHeaderSamplingEnable(bool enable);
            virtual void SetFileHeaderBinPriority(LTXC::ObjectAccess::LimitBinPriority priority);

            virtual void SetFileHeaderQASubFlow(const LTXC::Uipc::Object &subflow);
            virtual void ClearFileHeaderQASubFlow();
            virtual void SetFileHeaderQABin(const LTXC::Uipc::Object &bin);
            virtual void ClearFileHeaderQABin();
            virtual void SetFileHeaderQASampleBin(const LTXC::Uipc::Object &bin);
            virtual void ClearFileHeaderQASampleBin();

            UTL::LimitTable & Get();
            UTL_LimitTable  * GetUTL_LimitTable();

        private:
            UTL_LimitTable       *GetLimitTable();
            UTL_LimitStruct      *GetLimitStruct(int32_t group, int32_t row);
            LimitTableFileHeader *GetLimitTableFileHeader();
            EVO_Bin              *GetBin(const LTXC::Uipc::Object &bin);
        };
    }
}
