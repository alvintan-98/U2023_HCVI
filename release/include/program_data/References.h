#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "ObjectReference.h"
#include "UnisonType.h"

namespace stgcore { namespace ProgramData {

    class PatternSetup_Reference : public ObjectReference
    {
    public:
        PatternSetup_Reference();
    };

    class ExternalReference_Reference : public ObjectReference
    {
    public:
        ExternalReference_Reference();
    };

    class Bin_Reference : public ObjectReference
    {
    public:
        Bin_Reference();
    };

    class Margin_Reference : public ObjectReference
    {
    public:
        Margin_Reference();
    };

    class Mask_Reference : public ObjectReference
    {
    public:
        Mask_Reference();
    };

    class OperatorVariable_Reference : public ObjectReference
    {
    public:
        OperatorVariable_Reference();
    };

    class ExternalInterface_Reference : public ObjectReference
    {
    public:
        ExternalInterface_Reference();
    };

    class MemoryBitMap_Reference : public ObjectReference
    {
    public:
        MemoryBitMap_Reference();
    };

    class ImmediateMode_Reference : public ObjectReference
    {
    public:
        ImmediateMode_Reference();
    };

    class Spec_Reference : public ObjectReference
    {
    public:
        Spec_Reference();
    };

    class AliasMap_Reference : public ObjectReference
    {
    public:
        AliasMap_Reference();
    };

    class WaveformCapture_Reference : public ObjectReference
    {
    public:
        WaveformCapture_Reference();
    };

    class Calibration_Reference : public ObjectReference
    {
    public:
        Calibration_Reference();
    };

    class SubFlow_Reference : public ObjectReference
    {
    public:
        SubFlow_Reference();
    };

    class Breakpoint_Reference : public ObjectReference
    {
    public:
        Breakpoint_Reference();
    };

    class PinType_Reference : public ObjectReference
    {
    public:
        PinType_Reference();
    };

    class Shmoo_Reference : public ObjectReference
    {
    public:
        Shmoo_Reference();
    };

    class AdapterBoard_Reference : public ObjectReference
    {
    public:
        AdapterBoard_Reference();
    };

    class LimitTable_Reference : public ObjectReference
    {
    public:
        LimitTable_Reference();
    };

    class ConcurrentTestGroup_Reference : public ObjectReference
    {
    public:
        ConcurrentTestGroup_Reference();
    };

    class SyncTable_Reference : public ObjectReference
    {
    public:
        SyncTable_Reference();
    };

    class FlowNode_Reference : public ObjectReference
    {
    public:
        FlowNode_Reference();
    };

    class PatternDebug_Reference : public ObjectReference
    {
    public:
        PatternDebug_Reference();
    };

    class MemoryDescriptor_Reference : public ObjectReference
    {
    public:
        MemoryDescriptor_Reference();
    };

    class FunctionCall_Reference : public ObjectReference
    {
    public:
        FunctionCall_Reference();
    };

    class Pattern_Reference : public ObjectReference
    {
    public:
        Pattern_Reference();
    };

    class Flow_Reference : public ObjectReference
    {
    public:
        Flow_Reference();
    };

    class FormatSet_Reference : public ObjectReference
    {
    public:
        FormatSet_Reference();
    };

    class WaferDescriptor_Reference : public ObjectReference
    {
    public:
        WaferDescriptor_Reference();
    };

    class TestProgram_Reference : public ObjectReference
    {
    public:
        TestProgram_Reference();
    };

    class PinGroup_Reference : public ObjectReference
    {
    public:
        PinGroup_Reference();
    };

    class GraphicalDebug_Reference : public ObjectReference
    {
    public:
        GraphicalDebug_Reference();
    };

    class PinState_Reference : public ObjectReference
    {
    public:
        PinState_Reference();
    };

    class Levels_Reference : public ObjectReference
    {
    public:
        Levels_Reference();
    };

    class WaveformTable_Reference : public ObjectReference
    {
    public:
        WaveformTable_Reference();
    };

    class Axis_Reference : public ObjectReference
    {
    public:
        Axis_Reference();
    };

    class ApplicationLibrary_Reference : public ObjectReference
    {
    public:
        ApplicationLibrary_Reference();
    };

    class BinMap_Reference : public ObjectReference
    {
    public:
        BinMap_Reference();
    };

    class SuspendState_Reference : public ObjectReference
    {
    public:
        SuspendState_Reference();
    };

    class TestGroup_Reference : public ObjectReference
    {
    public:
        TestGroup_Reference();
    };

    class DeviceSetup_Reference : public ObjectReference
    {
    public:
        DeviceSetup_Reference();
    };

}} // namespace stgcore::ProgramData
