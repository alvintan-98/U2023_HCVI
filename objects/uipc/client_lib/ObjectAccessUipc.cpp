#include "ObjectAccessUipc.h"
namespace LTXC
{
    namespace ObjectAccess
    {
        std::string GetObjectTypeName(ObjectType type)
        {
            std::string ret = "Unknown Type";
            switch(type)
            {
            case INVALID_OBJECT: break;
            case AXIS_OBJECT:                  ret = "Axis"; break;
            case SHMOO_OBJECT:                 ret = "Shmoo"; break;
            case MARGIN_OBJECT:                ret = "Margin"; break;
            case TEST_GROUP_OBJECT:            ret = "TestGroup"; break;
            case LEVELS_OBJECT:                ret = "Levels"; break;
            case SPEC_OBJECT:                  ret = "Spec"; break;
            case PATTERN_OBJECT:               ret = "Pattern"; break;
            case PATTERN_SETUP_OBJECT:         ret = "PatternSetup"; break;
            case PIN_STATE_OBJECT:             ret = "PinState"; break;
            case TIMING_OBJECT:                ret = "Timing"; break;
            case ALIAS_MAP_OBJECT:             ret = "AliasMap"; break;
            case FORMAT_SET_OBJECT:            ret = "FormatSet"; break;
            case SYNC_TABLE_OBJECT:            ret = "SyncTable"; break;
            case WAVEFORM_TABLE_OBJECT:        ret = "WaveformTable"; break;
            case MEMORY_DESCRIPTOR_OBJECT:     ret = "MemoryDescriptor"; break;
            case GDT_OBJECT:                   ret = "GraphicalDebug"; break;
            case PATTERN_DEBUG_OBJECT:         ret = "PatternDebug"; break;
            case WAVEFORM_CAPTURE_OBJECT:      ret = "WaveformCapture"; break;
            case FLOW_OBJECT:                  ret = "Flow"; break;
            case FLOWNODE_OBJECT:              ret = "FlowNode"; break;
            case SUBFLOW_OBJECT:               ret = "SubFlow"; break;
            case CONCURRENT_TEST_GROUP_OBJECT: ret = "ConcurrentTestGroup"; break;
            case FUNCTION_CALL_OBJECT:         ret = "FunctionCall"; break;
            case LIMIT_TABLE_OBJECT:           ret = "LimitTable"; break;
            case BIN_MAP_OBJECT:               ret = "BinMap"; break;
            case BIN_OBJECT:                   ret = "Bin"; break;
            case ADAPTERBOARD_OBJECT:          ret = "AdapterBoard"; break;
            case PIN_TYPE_OBJECT:              ret = "PinType"; break;
            case PIN_GROUP_OBJECT:             ret = "PinGroup"; break;
            case SERIALIZATION_MAP_OBJECT:     ret = "SerializationMap"; break;
            case CALIBRATION_OBJECT:           ret = "Calibration"; break;
            case APPLICATION_LIBRARY_OBJECT:   ret = "ApplicationLibrary"; break;
            case BREAK_POINT_OBJECT:           ret = "Breakpoint"; break;
            case EXTERNAL_REF_OBJECT:          ret = "ExternalReference"; break;
            case IMMEDIATE_MODE_OBJECT:        ret = "ImmediateMode"; break;
            case MASK_OBJECT:                  ret = "Mask"; break;
            case MEMORY_BITMAP_OBJECT:         ret = "MemoryBitmap"; break;
            case MIXED_SIGNAL_DIGITAL_OBJECT:  ret = "MixedSignalDigital"; break;
            case PIN_OBJECT:                   ret = "Pin"; break;
            case WAFER_DESCRIPTOR_OBJECT:      ret = "WaferDescriptor"; break;
            case PARAM_OBJECT:                 ret = "Param"; break;
            case OPERATOR_VARIABLE_OBJECT:     ret = "OperatorVariable"; break;
            case TEST_PROG_OBJECT:             ret = "TestProgram"; break;
            case MAX_OBJECT: break;
            }
            return ret;
        }

        std::string GetEnumString(LimitBinPriority binPriority)
        {
            std::string ret = "Unknown Type";
            switch(binPriority)
            {
            case LT_SOFT_BIN:                  ret = "Soft Bin"; break;
            case LT_EXECUTION_ORDER:           ret = "Execution Order"; break;
            case LT_UNDEFINED:  break;
            }
            return ret;
        }
    }
}