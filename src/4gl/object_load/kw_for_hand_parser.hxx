//
//   FILE :  kw_for_hand_parser.hxx
//   DATE :  Wed Jun 11 03:53:47 +08 2025
//   INPUT:  ev_type.info 
//   NOTES:  This file is generated from ./GenerateSourceFiles script in
//           /vobs/src/4gl/object_load.  Changes needed here should be
//           made to the corresponding info file.
//
#include "HandParser.hxx"

#include "mtplib/ev_type.h"

ev_type_info kw_info_table[] = {
   { "foo",                     EV_NOTHING,                -1, -1, false },
   { "__AdapterBoard",          EV_LOADBOARD,               1,  1,  true },
   { "__PinGroup",              EV_PIN_GROUP,               1,  1,  true },
   { "__Levels",                EV_LEVELS,                  1,  1,  true },
   { "__OldPatternGroup",       EV_PATTERN_GROUP,           1,  1,  true },
   { "__Spec",                  EV_SPEC,                    1,  1,  true },
   { "__OldFlow",               EV_FLOW,                    1,  1,  true },
   { "__Param",                 EV_PARAM,                   1,  1,  true },
   { "__PinType",               EV_PIN_TYPE,                1,  1,  true },
   { "__OperatorVariable",      EV_TEST_OPTIONS,            1,  1,  true },
   { "__Option",                EV_TEST_OPTIONS,            1,  1,  true },
   { "__Plot",                  EV_PLOT,                    1,  1,  true },
   { "__Mask",                  EV_MASK,                    1,  1,  true },
   { "__Trigger",               EV_TRIGGER,                 1,  1,  true },
   { "__TestProg",              EV_TEST_PROG,               1,  1,  true },
   { "__Axis",                  EV_AXIS,                    1,  1,  true },
   { "__WaveformCapture",       EV_WFCAPTURE,               1,  1,  true },
   { "__Zipper",                EV_ZIPPER,                  1,  1,  true },
   { "__Hardware",              EV_HARDWARE,                1,  1,  true },
   { "__Pattern",               EV_TI_PATTERN,              1,  1,  true },
   { "__OldWaveformTable",      EV_WAVEFORM_TABLE,          1,  2,  true },
   { "__MicroFlow",             EV_MICRO_FLOW,              1,  1,  true },
   { "__OldSignalHeader",       EV_SIGNAL_HEADER,           1,  1,  true },
   { "__ExtInterface",          EV_EXTINTF,                 1,  1,  true },
   { "__WaferDescriptor",       EV_WAFER_DESCRIPTOR,        1,  1,  true },
   { "__Flow",                  EV_NEW_FLOW,                1,  1,  true },
   { "__SubFlow",               EV_SHARED_SUBFLOW,          1,  1,  true },
   { "__Bin",                   EV_BIN,                     1,  1,  true },
   { "__PinState",              EV_PIN_STATE,               1,  1,  true },
   { "__BinMap",                EV_BIN_MAP,                 1,  1,  true },
   { "__SuspendState",          EV_SUSPEND,                 1,  1,  true },
   { "__Margin",                EV_MARGIN,                  1,  1,  true },
   { "__ExpressionContext",     EV_EXPR_CONTEXT,            1,  1,  true },
   { "__Calibration",           EV_CALIBRATION,             1,  1,  true },
   { "__MemoryDescriptor",      EV_MEMORY_DESCRIPTOR,       1,  1,  true },
   { "__MemoryBitMap",          EV_MEMORY_BITMAP,           1,  1,  true },
   { "__SetupConnection",       EV_CONNECTION_SETUP,        1,  1,  true },
   { "__ExternalRef",           EV_EXTERNAL_REF,            0,  0,  true },
   { "__OldPatternMap",         EV_PATTERN_MAP,             1,  1,  true },
   { "__ETest",                 EV_ETEST,                   1,  1,  true },
   { "__PatternDebug",          EV_PATTERN_DEBUG,           1,  1,  true },
   { "__MixedSignalDigital",    EV_MSD_OBJ,                 1,  1,  true },
   { "__GraphicalDebug",        EV_GDT,                     1,  1,  true },
   { "__ConcurrentTest",        EV_CTEST,                   1,  1,  true },
   { "__PatternSetup",          EV_PAT_SETUP,               1,  1,  true },
   { "__OldTimeSet",            EV_TIMESET,                 1,  1,  true },
   { "__UserFormat",            EV_WAVEFORM_FORMAT,         1,  1,  true },
   { "__AliasMap",              EV_ALIAS_MAP,               1,  1,  true },
   { "__SyncTable",             EV_SYNC_REFERENCE,          1,  1,  true },
   { "__Test",                  EV_UTEST,                   1,  1,  true },
   { "__FunctionCall",          EV_FUNCTION_CALL,           1,  1,  true },
   { "__ApplicationLibrary",    EV_APPL_LIB,                1,  1,  true },
   { "__Breakpoint",            EV_BREAKPOINT,              1,  1,  true },
   { "__LimitTable",            EV_LIMIT_TABLE,             1,  1,  true },
   { "__TestGroup",             EV_TESTGROUP,               1,  1,  true },
   { "__ConcurrentTestGroup",   EV_CTESTGROUP,              1,  1,  true },
   { "__WaveformTable",         EV_UWAVEFORM_TABLE,         1,  1,  true },
   { "__FormatSet",             EV_FORMAT_SET,              1,  1,  true },
   { "__ImmediateMode",         EV_IMM_MODE,                1,  1,  true },
   { "__Shmoo",                 EV_SHMOO,                   1,  1,  true },
   { "__DeviceSetup",           EV_DEVICE_SETUP,            1,  1,  true },
   { NULL,                      EV_NOTHING,                -1, -1, false }
}; // kw_info_table */
