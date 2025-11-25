#pragma once
#include "mtplib/ev_type.h"
#include "program_data/UnisonType.h"

namespace stgcore { namespace ProgramData {
    inline ev_type convertToEvType(UnisonType input)
    {
        switch (input)
        {
        case UnisonType::AdapterBoard: return EV_LOADBOARD;
        case UnisonType::AliasMap: return EV_ALIAS_MAP;
        case UnisonType::ApplicationLibrary: return EV_APPL_LIB;
        case UnisonType::Axis: return EV_AXIS;
        case UnisonType::Bin: return EV_BIN;
        case UnisonType::BinMap: return EV_BIN_MAP;
        case UnisonType::Breakpoint: return EV_BREAKPOINT;
        case UnisonType::Calibration: return EV_CALIBRATION;
        case UnisonType::ConcurrentTestGroup: return EV_CTESTGROUP;
        case UnisonType::DeviceSetup: return EV_DEVICE_SETUP;
        case UnisonType::ExternalInterface: return EV_EXTINTF;
        case UnisonType::ExternalReference: return EV_EXTERNAL_REF;
        case UnisonType::Flow: return EV_NEW_FLOW;
        case UnisonType::FlowNode: return EV_SHARED_FLOWNODE;
        case UnisonType::FormatSet: return EV_FORMAT_SET;
        case UnisonType::FunctionCall: return EV_FUNCTION_CALL;
        case UnisonType::GraphicalDebug: return EV_GDT;
        case UnisonType::ImmediateMode: return EV_IMM_MODE;
        case UnisonType::Levels: return EV_LEVELS;
        case UnisonType::LimitTable: return EV_LIMIT_TABLE;
        case UnisonType::Margin: return EV_MARGIN;
        case UnisonType::Mask: return EV_MASK;
        case UnisonType::MemoryBitMap: return EV_MEMORY_BITMAP;
        case UnisonType::MemoryDescriptor: return EV_MEMORY_DESCRIPTOR;
        case UnisonType::OperatorVariable: return EV_TEST_OPTIONS;
        case UnisonType::Pattern: return EV_TI_PATTERN;
        case UnisonType::PatternDebug: return EV_PATTERN_DEBUG;
        case UnisonType::PatternSetup: return EV_PAT_SETUP;
        case UnisonType::PinGroup: return EV_PIN_GROUP;
        case UnisonType::PinState: return EV_PIN_STATE;
        case UnisonType::PinType: return EV_PIN_TYPE;
        case UnisonType::Shmoo: return EV_SHMOO;
        case UnisonType::Spec: return EV_SPEC;
        case UnisonType::SubFlow: return EV_SHARED_SUBFLOW;
        case UnisonType::SuspendState: return EV_SUSPEND;
        case UnisonType::SyncTable: return EV_SYNC_REFERENCE;
        case UnisonType::TestGroup: return EV_TESTGROUP;
        case UnisonType::TestProgram: return EV_TEST_PROG;
        case UnisonType::WaferDescriptor: return EV_WAFER_DESCRIPTOR;
        case UnisonType::WaveformCapture: return EV_WFCAPTURE;
        case UnisonType::WaveformTable: return EV_UWAVEFORM_TABLE;
        default: return EV_NOTHING; // should never happen
        }
    }

    inline UnisonType convertToUnisonType(ev_type input)
    {
        switch (input)
        {
        case EV_LOADBOARD: return UnisonType::AdapterBoard;
        case EV_ALIAS_MAP: return UnisonType::AliasMap;
        case EV_APPL_LIB: return UnisonType::ApplicationLibrary;
        case EV_AXIS: return UnisonType::Axis;
        case EV_BIN: return UnisonType::Bin;
        case EV_BIN_MAP: return UnisonType::BinMap;
        case EV_BREAKPOINT: return UnisonType::Breakpoint;
        case EV_CALIBRATION: return UnisonType::Calibration;
        case EV_CTESTGROUP: return UnisonType::ConcurrentTestGroup;
        case EV_DEVICE_SETUP: return UnisonType::DeviceSetup;
        case EV_EXTINTF: return UnisonType::ExternalInterface;
        case EV_EXTERNAL_REF: return UnisonType::ExternalReference;
        case EV_NEW_FLOW: return UnisonType::Flow;
        case EV_FLOWNODE: return UnisonType::FlowNode;
        case EV_SHARED_FLOWNODE: return UnisonType::FlowNode;
        case EV_FORMAT_SET: return UnisonType::FormatSet;
        case EV_FUNCTION_CALL: return UnisonType::FunctionCall;
        case EV_GDT: return UnisonType::GraphicalDebug;
        case EV_IMM_MODE: return UnisonType::ImmediateMode;
        case EV_LEVELS: return UnisonType::Levels;
        case EV_LIMIT_TABLE: return UnisonType::LimitTable;
        case EV_MARGIN: return UnisonType::Margin;
        case EV_MASK: return UnisonType::Mask;
        case EV_MEMORY_BITMAP: return UnisonType::MemoryBitMap;
        case EV_MEMORY_DESCRIPTOR: return UnisonType::MemoryDescriptor;
        case EV_TEST_OPTIONS: return UnisonType::OperatorVariable;
        case EV_TI_PATTERN: return UnisonType::Pattern;
        case EV_PATTERN_DEBUG: return UnisonType::PatternDebug;
        case EV_PAT_SETUP: return UnisonType::PatternSetup;
        case EV_PIN_GROUP: return UnisonType::PinGroup;
        case EV_PIN_STATE: return UnisonType::PinState;
        case EV_PIN_TYPE: return UnisonType::PinType;
        case EV_SHMOO: return UnisonType::Shmoo;
        case EV_SPEC: return UnisonType::Spec;
        case EV_SUBFLOW: return UnisonType::SubFlow;
        case EV_SHARED_SUBFLOW: return UnisonType::SubFlow;
        case EV_SUSPEND: return UnisonType::SuspendState;
        case EV_SYNC_REFERENCE: return UnisonType::SyncTable;
        case EV_TESTGROUP: return UnisonType::TestGroup;
        case EV_TEST_PROG: return UnisonType::TestProgram;
        case EV_WAFER_DESCRIPTOR: return UnisonType::WaferDescriptor;
        case EV_WFCAPTURE: return UnisonType::WaveformCapture;
        case EV_WAVEFORM_TABLE: return UnisonType::WaveformTable;
        default: throw std::runtime_error("Convert ev_type to UnisonType: ev_type not found.");
        }
    }
}}
