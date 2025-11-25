#pragma once
#include "program_data/MemoryDescriptor.h"
#include "include/MemoryDescriptor.hxx"
#include <stdexcept>
#include <string>

namespace stgcore { namespace ProgramData
{
    inline MemoryDescriptor_DefaultView convert(EV_BitMapViewType input)
    {
        switch (input)
        {
            case EVM_Physical: return MemoryDescriptor_DefaultView::Physical;
            case EVM_Logical: return MemoryDescriptor_DefaultView::Logical;
            default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + std::to_string(input));
        }
    }
    inline EV_BitMapViewType convert(MemoryDescriptor_DefaultView input)
    {
        switch (input)
        {
            case MemoryDescriptor_DefaultView::Physical: return EVM_Physical;
            case MemoryDescriptor_DefaultView::Logical: return EVM_Logical;
            default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + to_string(input));
        }
    }
    inline MemoryDescriptor_Redundancy convert(EVM_RepairSolution input)
    {
        switch(input)
        {
            case EVM_Default: return MemoryDescriptor_Redundancy::EarlyTerminate;
            case EVM_DefaultNoTerm: return MemoryDescriptor_Redundancy::NoTermination;
            case EVM_UserDefined: return MemoryDescriptor_Redundancy::UserDefined;
            default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + std::to_string(input));
        }
    }
    inline EVM_RepairSolution convert(MemoryDescriptor_Redundancy input)
    {
        switch(input)
        {
            case MemoryDescriptor_Redundancy::EarlyTerminate: return EVM_Default;
            case MemoryDescriptor_Redundancy::NoTermination: return EVM_DefaultNoTerm;
            case MemoryDescriptor_Redundancy::UserDefined: return EVM_UserDefined;
            default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + to_string(input));
        }
    }    

    inline MemoryDescriptor_ReferenceType convert(EVM_SolutionRef input)
    {
        switch(input)
        {
            case EVM_LocalCoord: return MemoryDescriptor_ReferenceType::Sector;
            case EVM_GlobalCoord: return MemoryDescriptor_ReferenceType::Array;
            default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + std::to_string(input));
        }
    }

    inline EVM_SolutionRef convert(MemoryDescriptor_ReferenceType input)
    {
        switch(input)
        {
            case MemoryDescriptor_ReferenceType::Sector: return EVM_LocalCoord;
            case MemoryDescriptor_ReferenceType::Array: return EVM_GlobalCoord;
            default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + to_string(input));
        }
    }

    inline MemoryDescriptor_Display convert(EVM_SolutionDisplay input)
    {
        switch(input)
        {
            case EVM_BothPoints: return MemoryDescriptor_Display::BothPoints;
            case EVM_TopRow: return MemoryDescriptor_Display::TopRow;
            case EVM_LeftCol: return MemoryDescriptor_Display::LeftColumn;
            case EVM_BotRow: return MemoryDescriptor_Display::BottomRow;
            case EVM_RightCol: return MemoryDescriptor_Display::RighColumn;
            case EVM_TopLeft: return MemoryDescriptor_Display::TopLeft;
            case EVM_BotRight: return MemoryDescriptor_Display::BottomRight;
            default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + std::to_string(input));
        }
    }
    inline EVM_SolutionDisplay convert(MemoryDescriptor_Display input)
    {
        switch(input)
        {
            case MemoryDescriptor_Display::BothPoints: return EVM_BothPoints;
            case MemoryDescriptor_Display::TopRow: return EVM_TopRow;
            case MemoryDescriptor_Display::LeftColumn: return EVM_LeftCol;
            case MemoryDescriptor_Display::BottomRow: return EVM_BotRow;
            case MemoryDescriptor_Display::RighColumn: return EVM_RightCol;
            case MemoryDescriptor_Display::TopLeft: return EVM_TopLeft;
            case MemoryDescriptor_Display::BottomRight: return EVM_BotRight;
            default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + to_string(input));
        }
    }

    inline EVMD_BusType convert(MemoryDescriptor_BusType input)
    {
        switch(input)
        {
            case MemoryDescriptor_BusType::Address: return EVMD_Address;
            case MemoryDescriptor_BusType::Data: return EVMD_Data;
            case MemoryDescriptor_BusType::Output: return EVMD_Output;
            default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + to_string(input));
        }
    }
    inline MemoryDescriptor_BusType convert(EVMD_BusType input)
    {
        switch(input)
        {
            case EVMD_Address: return MemoryDescriptor_BusType::Address;
            case EVMD_Data: return MemoryDescriptor_BusType::Data;
            case EVMD_Output: return MemoryDescriptor_BusType::Output;
            default: throw std::runtime_error(std::string(__FUNCTION__) + " unknown input value: " + std::to_string(input));
        }
    }
}}
