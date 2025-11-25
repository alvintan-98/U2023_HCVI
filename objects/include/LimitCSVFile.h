#pragma once
#include <string>
#include <vector>
#include <sstream>
#include "ascii_io/AsciiIO.h"
#include "program_data/LimitTable.h"
#include "UTL_LimitTable.h"

class LimitCSVFile
{
public:
    static stgcore::AsciiIO::LimitCSVResult ReadFile(const std::string &filename, UTL_LimitTable &limitTable);
    static stgcore::AsciiIO::LimitCSVResult WriteFile(const std::string &filename, UTL_LimitTable &limitTable);

private:
    static void setupLimitTableCols(UTL_LimitTable &limitTable, const stgcore::ProgramData::LimitTable& ltable);
    static void buildCsvColumns(stgcore::ProgramData::LimitTable& pdLimitTable, const UTL_LimitTable &limitTable);
    static void evaluateLimits(std::vector<stgcore::ProgramData::Field<stgcore::ProgramData::LimitTable_LimitStruct>>& pdLimits,
                               UTL_LimitTable&        limitTable,
                               const LimitTableGroup* group,
                               std::ostringstream&    msgStrm);
};
