#pragma once

#include "program_data/LimitTable.h"
#include "include/UTL_LimitTable.h"

namespace stgcore { namespace ProgramData {
    inline UTL_LimitTable::GuardBandOption convert(ProgramData::LimitTable_GuardBandOption input)
    {
        switch (input)
        {
        case ProgramData::LimitTable_GuardBandOption::Off: return UTL_LimitTable::Off;
        case ProgramData::LimitTable_GuardBandOption::NotApplied: return UTL_LimitTable::NotApplied;
        case ProgramData::LimitTable_GuardBandOption::Applied: return UTL_LimitTable::Applied;
        default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + to_string(input));
        }
    }
    inline ProgramData::LimitTable_GuardBandOption convert(UTL_LimitTable::GuardBandOption input)
    {
        switch (input)
        {
        case UTL_LimitTable::GuardBandOption::Off: return ProgramData::LimitTable_GuardBandOption::Off;
        case UTL_LimitTable::GuardBandOption::NotApplied: return ProgramData::LimitTable_GuardBandOption::NotApplied;
        case UTL_LimitTable::GuardBandOption::Applied: return ProgramData::LimitTable_GuardBandOption::Applied;
        default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + std::to_string(input));
        }
    }

    inline LimitTableFileHeader::BinPriority convert(ProgramData::LimitTable_BinPriority input)
    {
        switch (input)
        {
        case ProgramData::LimitTable_BinPriority::SoftBin: return LimitTableFileHeader::SoftBin;
        case ProgramData::LimitTable_BinPriority::ExecutionOrder: return LimitTableFileHeader::ExecutionOrder;
        default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + to_string(input));
        }
    }
    inline ProgramData::LimitTable_BinPriority convert(LimitTableFileHeader::BinPriority input)
    {
        switch (input)
        {
        case LimitTableFileHeader::SoftBin: return ProgramData::LimitTable_BinPriority::SoftBin;
        case LimitTableFileHeader::ExecutionOrder: return ProgramData::LimitTable_BinPriority::ExecutionOrder;
        default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + std::to_string(input));
        }
    }
    inline ProgramData::LimitTable_Increment convert(UTL_LimitStruct::IncrementType input)
    {
        switch (input)
        {
        case UTL_LimitStruct::NoInc: return ProgramData::LimitTable_Increment::None;
        case UTL_LimitStruct::IncByTestNum: return ProgramData::LimitTable_Increment::TestNumber;
        case UTL_LimitStruct::IncByLimitStruct: return ProgramData::LimitTable_Increment::LimitStruct;
        default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + std::to_string(input));
        }
    }
    inline UTL_LimitStruct::IncrementType convert(ProgramData::LimitTable_Increment input)
    {
        switch (input)
        {
        case ProgramData::LimitTable_Increment::None: return UTL_LimitStruct::NoInc;
        case ProgramData::LimitTable_Increment::TestNumber: return UTL_LimitStruct::IncByTestNum;
        case ProgramData::LimitTable_Increment::LimitStruct: return UTL_LimitStruct::IncByLimitStruct;
        default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + to_string(input));
        }
    }
}}
