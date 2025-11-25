#include "Wrap_UTL_LimitTable.h"
#include "Wrap_UTL_LimitStruct.h"

namespace stgcore { namespace PrivacyWrappers {

    Access<UTL_LimitStruct> Access<UTL_LimitTable>::AddLimit(int grpIdx, int index, bool byObjAccess)
    {
        return ptr()->::UTL_LimitTable::AddLimit(grpIdx, index, byObjAccess);
    }

    bool Access<UTL_LimitTable>::AddLimitSet()
    {
        return ptr()->::UTL_LimitTable::AddLimitSet();
    }

    void Access<UTL_LimitTable>::AddQALimitSet()
    {
        return ptr()->::UTL_LimitTable::AddQALimitSet();
    }

    void Access<UTL_LimitTable>::AddSamplingCols()
    {
        return ptr()->::UTL_LimitTable::AddSamplingCols();
    }

    void Access<UTL_LimitTable>::AddSkippingCol()
    {
        return ptr()->::UTL_LimitTable::AddSkippingCol();
    }

    int Access<UTL_LimitTable>::AppendCellRow(int groupIdx)
    {
        return ptr()->::UTL_LimitTable::AppendCellRow(groupIdx);
    }

    int Access<UTL_LimitTable>::AppendGroup(const char* name)
    {
        return ptr()->::UTL_LimitTable::AppendGroup(name);
    }

    void Access<UTL_LimitTable>::Close(int groupIdx)
    {
        return ptr()->::UTL_LimitTable::Close(groupIdx);
    }

    bool Access<UTL_LimitTable>::DeleteCellRow(int groupIdx, int row)
    {
        return ptr()->::UTL_LimitTable::DeleteCellRow(groupIdx, row);
    }

    bool Access<UTL_LimitTable>::DeleteGroup(int groupIdx)
    {
        return ptr()->::UTL_LimitTable::DeleteGroup(groupIdx);
    }

    UTL_LimitTable::BinPriorities Access<UTL_LimitTable>::GetBinPriorities() const
    {
        return ptr()->::UTL_LimitTable::GetBinPriorities();
    }

    UTL_LimitTable::Bins Access<UTL_LimitTable>::GetBins(bool passBin) const
    {
        return ptr()->::UTL_LimitTable::GetBins(passBin);
    }

    std::string Access<UTL_LimitTable>::GetCSVFileName(bool fullpath) const
    {
        return ptr()->::UTL_LimitTable::GetCSVFileName(fullpath);
    }

    UTL_LimitStruct::ColumnType Access<UTL_LimitTable>::GetCellColType(int col, int& setIdx) const
    {
        return ptr()->::UTL_LimitTable::GetCellColType(col, setIdx);
    }

    UTL_ToolCellData Access<UTL_LimitTable>::GetCellData(int groupIdx, int row, int col)
    {
        int spareInt;
        UTL_LimitStruct::ColumnType ctype = GetCellColType(col, spareInt);
        // If a LimitTable object is private, the Headers, with the exception of Test Num and Name will be set to private
        if (row == 1 && !IsDisplayAccessAllowed())
            return (
                ctype == UTL_LimitStruct::ColumnType::TestNum || ctype == UTL_LimitStruct::ColumnType::Name
                ? ptr()->::UTL_LimitTable::GetCellData(groupIdx, row, col)
                : UTL_ToolCellData(nullptr, nullptr)
            );
        // first row of cells is empty bar
        // second row of cells contains header name
        if (row >= 2)
        {
            PrivacyWrapper<UTL_LimitStruct> ls = GetLimit(groupIdx, row - 2);
            // UTL_LimitStruct::ColumnType ctype = GetCellColType(col, spareInt);
            // we still want to display values if column type is "Test Num" or "Name"
            if (ctype != UTL_LimitStruct::ColumnType::TestNum && ctype != UTL_LimitStruct::ColumnType::Name)
            {
                if (ls && !ls->IsDisplayAccessAllowed())
                    return UTL_ToolCellData(nullptr, nullptr);
            }
        }
        return ptr()->::UTL_LimitTable::GetCellData(groupIdx, row, col);
    }

    bool Access<UTL_LimitTable>::GetCellRow(const char* name, int& groupIdx, int& row) const
    {
            return ptr()->::UTL_LimitTable::GetCellRow(name, groupIdx, row);
    }

    bool Access<UTL_LimitTable>::GetCellRow(int testNumber, int& groupIdx, int& row) const
    {
        return ptr()->::UTL_LimitTable::GetCellRow(testNumber, groupIdx, row);
    }

    void Access<UTL_LimitTable>::GetFileHeader(UTL_LimitTable::FileHeaderValues& values) const
    {
        return ptr()->::UTL_LimitTable::GetFileHeader(values);
    }

    const char* Access<UTL_LimitTable>::GetGroupName(int grpIdx) const
    {
        return ptr()->::UTL_LimitTable::GetGroupName(grpIdx);
    }

    UTL_LimitTable::GuardBandOption Access<UTL_LimitTable>::GetGuardBandOption() const
    {
        return ptr()->::UTL_LimitTable::GetGuardBandOption();
    }

    void Access<UTL_LimitTable>::GetGuardBandOptions(ConstCharPtrArray& options) const
    {
        return ptr()->::UTL_LimitTable::GetGuardBandOptions(options);
    }

    void Access<UTL_LimitTable>::GetIncByTypes(UTL_LimitTable::IncByTypes& types) const
    {
        return ptr()->::UTL_LimitTable::GetIncByTypes(types);
    }

    Access<UTL_LimitStruct> Access<UTL_LimitTable>::GetLimit(int grpIdx, int index) const
    {
        return ptr()->::UTL_LimitTable::GetLimit(grpIdx, index);
    }

    Access<UTL_LimitStruct> Access<UTL_LimitTable>::GetLimit(int testNumber) const
    {
        return ptr()->::UTL_LimitTable::GetLimit(testNumber);
    }

    int Access<UTL_LimitTable>::GetMaxNumCellCols() const
    {
        return ptr()->::UTL_LimitTable::GetMaxNumCellCols();
    }

    int Access<UTL_LimitTable>::GetNumCellRows(int groupIdx) const
    {
        return ptr()->::UTL_LimitTable::GetNumCellRows(groupIdx);
    }

    int Access<UTL_LimitTable>::GetNumGroups() const
    {
        return ptr()->::UTL_LimitTable::GetNumGroups();
    }

    int Access<UTL_LimitTable>::GetNumLimits() const
    {
            return ptr()->::UTL_LimitTable::GetNumLimits();
    }

    int Access<UTL_LimitTable>::GetNumLimits(int grpIdx) const
    {
        return ptr()->::UTL_LimitTable::GetNumLimits(grpIdx);
    }

    unsigned int Access<UTL_LimitTable>::GetQARetestCount() const
    {
        return ptr()->::UTL_LimitTable::GetQARetestCount();
    }

    void Access<UTL_LimitTable>::GetUniqueLimitNames(UTL_LimitTable::LimitNames& names) const
    {
        return ptr()->::UTL_LimitTable::GetUniqueLimitNames(names);
    }

    void Access<UTL_LimitTable>::GetUniqueTestNumbers(UTL_LimitTable::TestNumbers& numbers) const
    {
        return ptr()->::UTL_LimitTable::GetUniqueTestNumbers(numbers);
    }

    bool Access<UTL_LimitTable>::HasQALimitSet() const
    {
        return ptr()->::UTL_LimitTable::HasQALimitSet();
    }

    bool Access<UTL_LimitTable>::HasSamplingCols() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_LimitTable::HasSamplingCols();
        return false;
    }

    bool Access<UTL_LimitTable>::HasSkippingCol() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_LimitTable::HasSkippingCol();
        return false;
    }

    int Access<UTL_LimitTable>::InsertCellRow(int groupIdx, int row)
    {
        return ptr()->::UTL_LimitTable::InsertCellRow(groupIdx, row);
    }

    int Access<UTL_LimitTable>::InsertGroup(int groupIdx, const char* name)
    {
        return ptr()->::UTL_LimitTable::InsertGroup(groupIdx, name);
    }

    bool Access<UTL_LimitTable>::IsOpen(int groupIdx) const
    {
        return ptr()->::UTL_LimitTable::IsOpen(groupIdx);
    }

    bool Access<UTL_LimitTable>::LoadCSVFile()
    {
        return ptr()->::UTL_LimitTable::LoadCSVFile();
    }

    void Access<UTL_LimitTable>::Open(int groupIdx)
    {
        return ptr()->::UTL_LimitTable::Open(groupIdx);
    }

    bool Access<UTL_LimitTable>::SaveCSVFile(const char* filename)
    {
        return ptr()->::UTL_LimitTable::SaveCSVFile(filename);
    }

    void Access<UTL_LimitTable>::SetCSVFile(const char* str, bool relative)
    {
        return ptr()->::UTL_LimitTable::SetCSVFile(str, relative);
    }

    bool Access<UTL_LimitTable>::SetCellValue(int groupIdx, int row, int col, const char* newValue)
    {
        if (row >= 2)
        {
            int spareInt;
            PrivacyWrapper<UTL_LimitStruct> ls = GetLimit(groupIdx, row - 2);
            UTL_LimitStruct::ColumnType ctype = GetCellColType(col, spareInt);
            // we still want to be able to modify values if column type is "Test Num" or "Name"
            if (ctype != UTL_LimitStruct::ColumnType::TestNum && ctype != UTL_LimitStruct::ColumnType::Name)
            {
                if (ls && !ls->IsDisplayAccessAllowed())
                 return false;
            }
        }
        return ptr()->::UTL_LimitTable::SetCellValue(groupIdx, row, col, newValue);
    }

    void Access<UTL_LimitTable>::SetFileHeader(UTL_LimitTable::FileHeaderValues& values)
    {
        return ptr()->::UTL_LimitTable::SetFileHeader(values);
    }

    void Access<UTL_LimitTable>::SetGuardBandOption(int option)
    {
        return ptr()->::UTL_LimitTable::SetGuardBandOption(option);
    }

    void Access<UTL_LimitTable>::SetQARetestCount(unsigned int count)
    {
        return ptr()->::UTL_LimitTable::SetQARetestCount(count);
    }

    int Access<UTL_LimitTable>::StartNewGroup(int groupIdx, int startRow, const char* name)
    {
        return ptr()->::UTL_LimitTable::StartNewGroup(groupIdx, startRow, name);
    }

    template class Access<::UTL_LimitTable>;
    template class BaseObjectCaster<::UTL_LimitTable>;
}}
