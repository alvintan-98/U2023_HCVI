// Structured Variables:

#define SV_TYPES_IMPL_NOSL(display,pre,type) \
    SV_TYPE_IMPL(display, pre, S,   type, UTL::SV_SCALAR_S)  \
    SV_TYPE_IMPL(display, pre, M,   type, UTL::SV_SCALAR_M)  \
    SV_TYPE_IMPL(display, pre, S1D, type, UTL::SV_ARRAY_S1D) \
    SV_TYPE_IMPL(display, pre, S2D, type, UTL::SV_ARRAY_S2D) \
    SV_TYPE_IMPL(display, pre, S3D, type, UTL::SV_ARRAY_S3D) \
    SV_TYPE_IMPL(display, pre, M1D, type, UTL::SV_ARRAY_M1D) \
    SV_TYPE_IMPL(display, pre, M2D, type, UTL::SV_ARRAY_M2D) \
    SV_TYPE_IMPL(display, pre, M3D, type, UTL::SV_ARRAY_M3D) \

#define SV_TYPES_IMPL_SL(display,pre,type) \
    SV_TYPE_IMPL(display, pre, SL,  type, UTL::SV_LIST_S) \
    SV_TYPE_IMPL(display, pre, ML,  type, UTL::SV_LIST_M)

#define SV_TYPES_IMPL(display,pre,type) \
    SV_TYPES_IMPL_NOSL(display,pre,type) \
    SV_TYPES_IMPL_SL(display,pre,type)

#define SV_TYPES_MACRO() \
    SV_TYPES_IMPL(      Int,Int,UTL::SV_INT)            \
    SV_TYPES_IMPL(      Unsigned,Unsigned,UTL::SV_UINT) \
    SV_TYPES_IMPL(      Float,Float,UTL::SV_FLOAT)      \
    SV_TYPES_IMPL(      String,String,UTL::SV_STRING)   \
    SV_TYPES_IMPL(      Object,Object,UTL::SV_OBJECT)   \
    SV_TYPES_IMPL(      Enum,BasicEnum,UTL::SV_ENUM)    \
    SV_TYPES_IMPL_NOSL( Bool,Bool,UTL::SV_BOOL)

#define SV_TYPES_MACRO_NOENUM() \
    SV_TYPES_IMPL(      Int,Int,UTL::SV_INT)            \
    SV_TYPES_IMPL(      Unsigned,Unsigned,UTL::SV_UINT) \
    SV_TYPES_IMPL(      Float,Float,UTL::SV_FLOAT)      \
    SV_TYPES_IMPL(      String,String,UTL::SV_STRING)   \
    SV_TYPES_IMPL(      Object,Object,UTL::SV_OBJECT)   \
    SV_TYPES_IMPL_NOSL( Bool,Bool,UTL::SV_BOOL)

#define SV_TYPES_MACRO_WITH_PIN() \
    SV_TYPES_MACRO() \
    SV_TYPE_IMPL(PinM, Pin, M, SV_PIN, SV_SCALAR_M) \
    SV_TYPE_IMPL(PinML, Pin, ML, SV_PIN, SV_LIST_M)

// Object Access:
#define OA_TYPES_MACRO() \
    OA_TYPE_IMPL(Adapterboard,      OBJ_ADAPTERBOARD) \
    OA_TYPE_IMPL(PinType,           OBJ_PINTYPE) \
    OA_TYPE_IMPL(Bin,               OBJ_BIN) \
    OA_TYPE_IMPL(BinMap,            OBJ_BINMAP) \
    OA_TYPE_IMPL(Mask,              OBJ_MASK) \
    OA_TYPE_IMPL(Parameter,         OBJ_PARAM) \
    OA_TYPE_IMPL(Sites,             OBJ_SITES) \
    OA_TYPE_IMPL(Spec,              OBJ_SPEC) \
    OA_TYPE_IMPL(WaferMap,          OBJ_WAFER) \
    OA_TYPE_IMPL(Expression,        OBJ_EXPR) \
    OA_TYPE_IMPL(Log,               OBJ_LOG) \
    OA_TYPE_IMPL(OpVar,             OBJ_OPVAR) \
    OA_TYPE_IMPL(Flow,              OBJ_FLOW) \
    OA_TYPE_IMPL(FlowNode,          OBJ_FLOW_NODE) \
    OA_TYPE_IMPL(SubFlow,           OBJ_SUBFLOW) \
    OA_TYPE_IMPL(TestGroup,         OBJ_TEST) \
    OA_TYPE_IMPL(Levels,            OBJ_LEVELS) \
    OA_TYPE_IMPL(Axis,              OBJ_AXIS) \
    OA_TYPE_IMPL(Margin,            OBJ_MARGIN) \
    OA_TYPE_IMPL(Search,            OBJ_SEARCH) \
    OA_TYPE_IMPL(BitMap,            OBJ_BITMAP) \
    OA_TYPE_IMPL(MemoryDescriptor,  OBJ_MEMORY) \
    OA_TYPE_IMPL(Pattern,           OBJ_PATTERN) \
    OA_TYPE_IMPL(PatternBurst,      OBJ_PATTERN_BURST) \
    OA_TYPE_IMPL(PatternSetup,      OBJ_PATTERN_SETUP) \
    OA_TYPE_IMPL(WaveformTable,     OBJ_WAVEFORMTABLE) \
    OA_TYPE_IMPL(FunctionCall,      OBJ_FUNCTION_CALL) \
    OA_TYPE_IMPL(RunTimeCache,      OBJ_RUNTIME) \
    OA_TYPE_IMPL(TestProgram,       OBJ_TESTPROG) \
    OA_TYPE_IMPL(SyncTable,         OBJ_SYNCTABLE) \
    OA_TYPE_IMPL(SerMap,            OBJ_SERMAP) \
    OA_TYPE_IMPL(LimitTable,        OBJ_LIMIT_TABLE) \
    OA_TYPE_IMPL(LimitStruct,       OBJ_LIMIT_STRUCT) \
    OA_TYPE_IMPL(DataPlot,          OBJ_DATAPLOT) \
    OA_TYPE_IMPL(PlotWS,            OBJ_PLOTWS) \
    OA_TYPE_IMPL(Shmoo,             OBJ_SHMOO) \
    OA_TYPE_IMPL(DeviceSetup,          OBJ_DEVICE_SETUP)

