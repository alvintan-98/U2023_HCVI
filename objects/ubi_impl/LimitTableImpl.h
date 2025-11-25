#pragma once
/**
 * LimitTable.h
 *
 * (C) Copyright 2018 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */
#include <string>
#include "ubi/LimitTableInterface.h"
#include "BaseSymbolImpl.h"

class UTL_LimitTable;
class UTL_LimitStruct;
class LimitTableFileHeader;
class EVO_Bin;

namespace LTXC
{
    namespace UBI
    {
        class UBILimitTableImpl : virtual public UBILimitTableServant, virtual public UBIBaseSymbolImpl
        {
        public:
            UBILimitTableImpl(BaseSymbol * ptr);
            virtual ~UBILimitTableImpl() {}

            virtual AllLimitTableData GetData(GetDataContext &&) override;

            // CSV File
            virtual void SetCSVFile(std::string &&file) override;
            virtual void LoadCSVFile() override;
            virtual void SaveCSVFile(std::string &&file) override;

            // Group
            virtual void SetGroupName(int32_t group, std::string &&name) override;
            virtual void InsertGroup(int32_t group, std::string &&name) override;
            virtual void DeleteGroup(int32_t group) override;
            virtual void StartNewGroup(int32_t group, int32_t row, std::string &&name) override;

            // LimitStruct
            virtual void SetTestNumber(int32_t group, int32_t row, int32_t testNum) override;
            virtual void SetName(int32_t group, int32_t row, std::string &&name) override;
            virtual void SetUnits(int32_t group, int32_t row, std::string &&units) override;
            virtual void SetDlogText(int32_t group, int32_t row, std::string &&text) override;
            virtual void SetIncrementBy(int32_t group, int32_t row, LTXC::UBI::LimitIncrementType incBy) override;
            virtual void SetArrayEnd(int32_t group, int32_t row, bool arrayEnd) override;
            virtual void SetSimValue(int32_t group, int32_t row, std::string &&value) override;
            virtual void SetSkippingEnable(int32_t group, int32_t row, bool enable) override;
            virtual void SetSamplingEnable(int32_t group, int32_t row, bool enable) override;
            virtual void SetSamplingStartAfter(int32_t group, int32_t row, int32_t num) override;
            virtual void SetSamplingInterval(int32_t group, int32_t row, int32_t num) override;
            virtual void SetQALowLimit(int32_t group, int32_t row, std::string &&value) override;
            virtual void SetQAHighLimit(int32_t group, int32_t row, std::string &&value) override;
            virtual void SetQABin(int32_t group, int32_t row, const UBIBin &bin) override;
            virtual void ClearQABin(int32_t group, int32_t row) override;

            virtual void SetLowLimit(int32_t group, int32_t row, int32_t limitSet, std::string &&value) override;
            virtual void SetHighLimit(int32_t group, int32_t row, int32_t limitSet, std::string &&value) override;
            virtual void SetBin(int32_t group, int32_t row, int32_t limitSet, const UBIBin &bin) override;
            virtual void ClearBin(int32_t group, int32_t row, int32_t limitSet) override;

            virtual void InsertRow(int32_t group, int32_t row) override;
            virtual void DeleteRow(int32_t group, int32_t row) override;

            // Column operations
            virtual void AddLimitSet() override;
            virtual void AddQALimitSet() override;
            virtual void AddSkippingCol() override;
            virtual void AddSamplingCols() override;

            // FileHeader
            virtual void SetFileHeaderName(std::string &&name) override;
            virtual void SetFileHeaderFileType(std::string &&type) override;
            virtual void SetFileHeaderRevision(std::string &&revision) override;
            virtual void SetFileHeaderDate(std::string &&date) override;
            virtual void SetFileHeaderComment(std::string &&comment) override;
            virtual void SetFileHeaderQAEnable(bool enable) override;
            virtual void SetFileHeaderQAStartAfter(int32_t num) override;
            virtual void SetFileHeaderQAInterval(int32_t num) override;
            virtual void SetFileHeaderQAStopAfter(int32_t num) override;
            virtual void SetFileHeaderQARetestCount(int32_t num) override;
            virtual void SetFileHeaderQAKeepProductionPassBin(bool keep) override;
            virtual void SetFileHeaderQALimitsRequired(bool required) override;
            virtual void SetFileHeaderDowngradingEnable(bool enable) override;
            virtual void SetFileHeaderSkippingEnable(bool enable) override;
            virtual void SetFileHeaderSamplingEnable(bool enable) override;
            virtual void SetFileHeaderBinPriority(LTXC::UBI::LimitBinPriority priority) override;

            virtual void SetFileHeaderQASubFlow(const UBISubFlow &subflow) override;
            virtual void ClearFileHeaderQASubFlow() override;
            virtual void SetFileHeaderQABin(const UBIBin &bin) override;
            virtual void ClearFileHeaderQABin() override;
            virtual void SetFileHeaderQASampleBin(const UBIBin &bin) override;
            virtual void ClearFileHeaderQASampleBin() override;

            UTL_LimitTable  *GetLimitTable();

            static Uipc::Servant *CreateLimitTableImpl(BaseSymbol *symbol);
            static Uipc::Servant *CreateLimitTable(const std::string &objectName, const std::string &existingName);

        private:
            UTL_LimitStruct      *GetLimitStruct(int32_t group, int32_t row);
            LimitTableFileHeader *GetLimitTableFileHeader();
            EVO_Bin              *GetBin(const UBIBin &bin);
        };
    }
}
