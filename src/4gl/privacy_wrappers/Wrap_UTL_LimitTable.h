#pragma once
#include "BaseObject.h"
#include "UTL_LimitTable.h"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::UTL_LimitTable> : public BaseObjectCaster<::UTL_LimitTable>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        Access<UTL_LimitStruct>         AddLimit(int grpIdx = -1, int index = -1, bool byObjAccess = false);
        bool                            AddLimitSet();
        void                            AddQALimitSet();
        void                            AddSamplingCols();
        void                            AddSkippingCol();
        int                             AppendCellRow(int groupIdx);
        int                             AppendGroup(const char* name);
        void                            Close(int groupIdx);
        bool                            DeleteCellRow(int groupIdx, int row);
        bool                            DeleteGroup(int groupIdx);
        UTL_LimitTable::BinPriorities   GetBinPriorities() const;
        UTL_LimitTable::Bins            GetBins(bool passBin) const;
        std::string                     GetCSVFileName(bool fullpath = false) const;
        UTL_LimitStruct::ColumnType     GetCellColType(int col, int& setIdx) const;
        UTL_ToolCellData                GetCellData(int groupIdx, int row, int col);
        bool                            GetCellRow(const char* name, int& groupIdx, int& row) const;
        bool                            GetCellRow(int testNumber, int& groupIdx, int& row) const;
        void                            GetFileHeader(UTL_LimitTable::FileHeaderValues& values) const;
        const char*                     GetGroupName(int grpIdx) const;
        UTL_LimitTable::GuardBandOption GetGuardBandOption() const;
        void                            GetGuardBandOptions(ConstCharPtrArray& options) const;
        void                            GetIncByTypes(UTL_LimitTable::IncByTypes& types) const;
        Access<UTL_LimitStruct>         GetLimit(int grpIdx, int index) const;
        Access<UTL_LimitStruct>         GetLimit(int testNumber) const;
        int                             GetMaxNumCellCols() const;
        int                             GetNumCellRows(int groupIdx) const;
        int                             GetNumGroups() const;
        int                             GetNumLimits() const;
        int                             GetNumLimits(int grpIdx) const;
        unsigned int                    GetQARetestCount() const;
        void                            GetUniqueLimitNames(UTL_LimitTable::LimitNames& names) const;
        void                            GetUniqueTestNumbers(UTL_LimitTable::TestNumbers& numbers) const;
        bool                            HasQALimitSet() const;
        bool                            HasSamplingCols() const;
        bool                            HasSkippingCol() const;
        int                             InsertCellRow(int groupIdx, int row);
        int                             InsertGroup(int groupIdx, const char* name);
        bool                            IsOpen(int groupIdx) const;
        bool                            LoadCSVFile();
        void                            Open(int groupIdx);
        bool                            SaveCSVFile(const char* filename = 0);
        void                            SetCSVFile(const char* str, bool relative = true);
        bool                            SetCellValue(int groupIdx, int row, int col, const char* newValue);
        void                            SetFileHeader(UTL_LimitTable::FileHeaderValues& values);
        void                            SetGuardBandOption(int option);
        void                            SetQARetestCount(unsigned int count);
        int                             StartNewGroup(int groupIdx, int startRow, const char* name);
    };

    extern template class Access<::UTL_LimitTable>;
    extern template class BaseObjectCaster<::UTL_LimitTable>;
}}
