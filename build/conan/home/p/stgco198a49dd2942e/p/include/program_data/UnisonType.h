#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>

namespace stgcore { namespace ProgramData {

    enum class UnisonType
    {
        AdapterBoard,
        AliasMap,
        ApplicationLibrary,
        Axis,
        Bin,
        BinMap,
        Breakpoint,
        Calibration,
        ConcurrentTestGroup,
        DeviceSetup,
        ExternalInterface,
        ExternalReference,
        Flow,
        FlowNode,
        FormatSet,
        FunctionCall,
        GraphicalDebug,
        ImmediateMode,
        Levels,
        LimitTable,
        Margin,
        Mask,
        MemoryBitMap,
        MemoryDescriptor,
        OperatorVariable,
        Param,
        Pattern,
        MTDPattern,
        PatternDebug,
        PatternSetup,
        PinGroup,
        PinState,
        PinType,
        Shmoo,
        Spec,
        SubFlow,
        SuspendState,
        SyncTable,
        TestGroup,
        TestProgram,
        WaferDescriptor,
        WaveformCapture,
        WaveformTable,
    };
    template <>
    UnisonType    from_string<UnisonType>(const std::string& label);
    std::string   to_string(UnisonType);
    std::ostream& operator<<(std::ostream&, UnisonType);
    template <>
    std::map<std::string, UnisonType> getMap<UnisonType>();

}} // namespace stgcore::ProgramData
