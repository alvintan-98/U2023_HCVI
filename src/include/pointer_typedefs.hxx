#pragma once

// 03-24-04 JT  Remove EVO_CalDataId


#include <shmptr_template.hxx>

#if defined(PHASE_EV_LIB) || defined(PHASE_EXEC_LIB) || defined(PHASE_EV_TOOLS) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM) || defined(PHASE_ART) || defined(PHASE_EV_COM) || defined(PHASE_TPA)

// This is so we can have Ptr of IntArray, ByteArray
#include <PrimitiveArrays.hxx>
#endif

// These are typedefs, not classes. But we have to fakeout STAND_ALONE
// where some of the typedefs below that use them are visible but the typedefs 
// for these classes are not visible (and we cannot make them visible to STAND_ALONE).
#if defined(STAND_ALONE)
class ByteArray;
class Byte2dArray;
class Word2dArray;
#endif


//-----------------------------------------------------------------------------------
// The first two sections are where typedefs were added by hand
//
// ADD NEW TYPEDEFS TO ONE OF THESE TWO SECTIONS
//
//-----------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------
//  ShmP and ShmPrimitive
//-----------------------------------------------------------------------------------

class ev_CascadeSite;
class ev_HwCell;
class ev_HwCellList;
class ev_trigger;
class EVD_StateInfo;
class EVP_CellData;
class EV_WFLocator;
class ev_ExprEnum;
class RpnNode;
class SharedString;
class TransAndValues;
struct WN_list_type;
struct WN_port_list_type;
class WSCommentContainer;
class WSLevelsPinContainer;

typedef ShmPrimitive<char> CharPtr;
typedef ShmP<ev_CascadeSite> ev_CascadeSitePtr;
typedef ShmP<ev_HwCell> ev_HwCellPtr;
typedef ShmP<ev_HwCellList> ev_HwCellListPtr;
typedef ShmP<ev_trigger> ev_triggerPtr;
typedef ShmP<EVD_StateInfo> EVD_StateInfoPtr;
typedef ShmP<EVP_CellData> EVP_CellDataPtr;
typedef ShmP<EV_WFLocator> EV_WFLocatorPtr;
typedef ShmP<ev_ExprEnum> ExprEnumPtr;
typedef ShmPrimitive<float> FloatPtr;
typedef ShmPrimitive<int> IntPtr;
typedef ShmPrimitive<int16> Int16Ptr;
typedef ShmPrimitive<int32> Int32Ptr;
typedef ShmP<IntPtr> IntPtrPtr;
typedef ShmP<RpnNode> RpnNodePtr;
typedef ShmP<SharedString> SharedStringPtr;
typedef ShmPrimitive<short> ShortPtr;
typedef ShmP<TransAndValues> TransAndValuesPtr;
typedef ShmPrimitive<unsigned8> Unsigned8Ptr;
typedef ShmPrimitive<unsigned8> Unsigned8Ptr;
typedef ShmPrimitive<unsigned16> Unsigned16Ptr;
typedef ShmPrimitive<unsigned16> Unsigned16Ptr;
typedef ShmPrimitive<unsigned32> Unsigned32Ptr;
typedef ShmP<WN_list_type> WN_list_type_Ptr;
typedef ShmP<WN_port_list_type> WN_port_list_type_Ptr;
typedef ShmP<WSCommentContainer> WSCommentContainerPtr;
typedef ShmP<WSLevelsPinContainer> WSLevelsPinContainerPtr;


//-----------------------------------------------------------------------------------
//  BaseSharedShmP
//-----------------------------------------------------------------------------------

typedef BaseSharedShmP<ByteArray> ByteArrayPtr;
typedef BaseSharedShmP<Int2dArray> Int2dArrayPtr;

class EV_SegmentLookup;
typedef BaseSharedShmP<EV_SegmentLookup> EV_SegmentLookupPtr;

class EV_SegmentObj;
typedef BaseSharedShmP<EV_SegmentObj> EV_SegmentObjPtr;

class EV_TAMidParam;
typedef BaseSharedShmP<EV_TAMidParam> EV_TAMidParamPtr;

class EV_TAMP_Description;
typedef BaseSharedShmP<EV_TAMP_Description> EV_TAMP_DescriptionPtr;

class EV_WFTidReq;
typedef BaseSharedShmP<EV_WFTidReq> EV_WFTidReqPtr;

class EV_WFTidReqArray;
typedef BaseSharedShmP<EV_WFTidReqArray> EV_WFTidReqArrayPtr;

class EVET_Block;
typedef BaseSharedShmP<EVET_Block> EVET_BlockPtr;

class EVM_PinModes;
typedef BaseSharedShmP<EVM_PinModes> EVM_PinModesPtr;

class EVM_PinModesRow;
typedef BaseSharedShmP<EVM_PinModesRow> EVM_PinModesRowPtr;

class EVw_WFCaptureRow;
typedef BaseSharedShmP<EVw_WFCaptureRow> EVw_WFCaptureRowPtr;

class EVw_WFCaptureRowCache;
typedef BaseSharedShmP<EVw_WFCaptureRowCache> EVw_WFCaptureRowCachePtr;

class ExprDisplayFormat;
typedef BaseSharedShmP<ExprDisplayFormat> ExprDisplayFormatPtr;

class ExprFinderListEntry;
typedef BaseSharedShmP<ExprFinderListEntry> ExprFinderListEntryPtr;

class ExprFinderMetaData;
typedef BaseSharedShmP<ExprFinderMetaData> ExprFinderMetaDataPtr;

class ExprFinderMetaObject;
typedef BaseSharedShmP<ExprFinderMetaObject> ExprFinderMetaObjectPtr;

class ExprTypeConverter;
typedef BaseSharedShmP<ExprTypeConverter> ExprTypeConverterSimplePtr;

class SpreadSheetFormat;
typedef BaseSharedShmP<SpreadSheetFormat> SpreadSheetFormatPtr;

class VectorDataArray;
typedef BaseSharedShmP<VectorDataArray> VectorDataArrayPtr;

class VectorOffsetData;
typedef BaseSharedShmP<VectorOffsetData> VectorOffsetDataPtr;

class WSLabelsContainer;
typedef BaseSharedShmP<WSLabelsContainer> WSLabelsContainerPtr;

class EVO_PatternDebug;
typedef BaseSymbolShmP<EVO_PatternDebug> EVO_PatternDebugPtr;
class EVD_FailData;
typedef BaseSharedShmP<EVD_FailData> EVD_FailDataPtr;
class EVD_ExecStatus;
typedef BaseSharedShmP<EVD_ExecStatus> EVD_ExecStatusPtr;
class EVD_PDDisplay;
typedef BaseSharedShmP<EVD_PDDisplay> EVD_PDDisplayPtr;
class EVD_SMSetupPinDef;
typedef BaseSharedShmP<EVD_SMSetupPinDef> EVD_SMSetupPinDefPtr;
class EVD_SMScopeLevelTable;
typedef BaseSharedShmP<EVD_SMScopeLevelTable> EVD_SMScopeLevelTablePtr;
class EVD_SMScopeLevels;
typedef BaseSharedShmP<EVD_SMScopeLevels> EVD_SMScopeLevelsPtr;
class EVD_SMSetupGlobal;
typedef BaseSharedShmP<EVD_SMSetupGlobal> EVD_SMSetupGlobalPtr;
class EVD_SMSetupDef;
typedef BaseSharedShmP<EVD_SMSetupDef> EVD_SMSetupDefPtr;
class VirtualSegmentAllocator;
typedef BaseSharedShmP<VirtualSegmentAllocator> VirtualSegmentAllocatorPtr;
class EVD_WFSegmentData;
typedef BaseSharedShmP<EVD_WFSegmentData> EVD_WFSegmentDataPtr;
class ev_TriggerReferenceSet;
typedef BaseSharedShmP<ev_TriggerReferenceSet> ev_TriggerReferenceSetPtr;
class EV_BitFieldArray;
typedef BaseSharedShmP<EV_BitFieldArray> EV_BitFieldArrayPtr;
class ev_SegmentTriggerRefResolver;
typedef BaseSharedShmP<ev_SegmentTriggerRefResolver> ev_SegmentTriggerRefResolverPtr;
class EV_HsioSubMemoryManager;
typedef BaseSharedShmP<EV_HsioSubMemoryManager> EV_HsioSubMemoryManagerPtr;
class EV_HsioMemoryManager;
typedef BaseSharedShmP<EV_HsioMemoryManager> EV_HsioMemoryManagerPtr;

class EVP_BasePinType;
typedef BaseSharedShmP<EVP_BasePinType> EVP_BasePinTypePtr;
class EVP_PowerPTSetup;
typedef BaseSharedShmP<EVP_PowerPTSetup> EVP_PowerPTSetupPtr;

class EVD_HW_TimingData;
typedef BaseSharedShmP<EVD_HW_TimingData> EVD_HW_TimingDataPtr;
class EVD_HW_VectorData;
typedef BaseSharedShmP<EVD_HW_VectorData> EVD_HW_VectorDataPtr;
class EVD_HW_PatternData;
typedef BaseSharedShmP<EVD_HW_PatternData> EVD_HW_PatternDataPtr;

class EVP_TimsetLookup;
typedef BaseSharedShmP<EVP_TimsetLookup> EVP_TimsetLookupPtr;

//-----------------------------------------------------------------------------------
//  All of the remaining typedefs were auto-generated so are in somewhat random order
// 
// template definitions for all pointer class wrappers for BaseSharedObject classes
// auto-created on Mon Sep 23 14:16:49 PDT 2002


//------------------------------
class BSOSharedString;
typedef BaseSharedShmP<BSOSharedString> BSOSharedStringPtr;
//------------------------------
class RadianTypeConverter;
typedef BaseSharedShmP<RadianTypeConverter> RadianTypeConverterPtr;
//------------------------------
class DegreeTypeConverter;
typedef BaseSharedShmP<DegreeTypeConverter> DegreeTypeConverterPtr;
//------------------------------
class AngleTypeConverter;
typedef BaseSharedShmP<AngleTypeConverter> AngleTypeConverterPtr;
//------------------------------
class DbCTypeConverter;
typedef BaseSharedShmP<DbCTypeConverter> DbCTypeConverterPtr;
//------------------------------
class DbcTypeConverter;
typedef BaseSharedShmP<DbcTypeConverter> DbcTypeConverterPtr;
//------------------------------
class Dbrnc0TypeConverter;
typedef BaseSharedShmP<Dbrnc0TypeConverter> Dbrnc0TypeConverterPtr;
//------------------------------
class Dbm0pTypeConverter;
typedef BaseSharedShmP<Dbm0pTypeConverter> Dbm0pTypeConverterPtr;
//------------------------------
class Dbm0cTypeConverter;
typedef BaseSharedShmP<Dbm0cTypeConverter> Dbm0cTypeConverterPtr;
//------------------------------
class Dbm0TypeConverter;
typedef BaseSharedShmP<Dbm0TypeConverter> Dbm0TypeConverterPtr;
//------------------------------
class DbUnknownRefTypeConverter;
typedef BaseSharedShmP<DbUnknownRefTypeConverter> DbUnknownRefTypeConverterPtr;
//------------------------------
class DbTypeConverter;
typedef BaseSharedShmP<DbTypeConverter> DbTypeConverterPtr;
//------------------------------
class DbmTypeConverter;
typedef BaseSharedShmP<DbmTypeConverter> DbmTypeConverterPtr;
//------------------------------
class WattsTypeConverter;
typedef BaseSharedShmP<WattsTypeConverter> WattsTypeConverterPtr;
//------------------------------
class DbuvTypeConverter;
typedef BaseSharedShmP<DbuvTypeConverter> DbuvTypeConverterPtr;
//------------------------------
class DbmvTypeConverter;
typedef BaseSharedShmP<DbmvTypeConverter> DbmvTypeConverterPtr;
//------------------------------
class DbvTypeConverter;
typedef BaseSharedShmP<DbvTypeConverter> DbvTypeConverterPtr;
//------------------------------
class VoltsTypeConverter;
typedef BaseSharedShmP<VoltsTypeConverter> VoltsTypeConverterPtr;
//------------------------------
class DbValueTypeConverter;
typedef BaseSharedShmP<DbValueTypeConverter> DbValueTypeConverterPtr;
//------------------------------
class DecadeTypeConverter;
typedef BaseSharedShmP<DecadeTypeConverter> DecadeTypeConverterPtr;
//------------------------------
class OctaveTypeConverter;
typedef BaseSharedShmP<OctaveTypeConverter> OctaveTypeConverterPtr;
//------------------------------
class ExpRatioTypeConverter;
typedef BaseSharedShmP<ExpRatioTypeConverter> ExpRatioTypeConverterPtr;
//------------------------------
class PercentFsTypeConverter;
typedef BaseSharedShmP<PercentFsTypeConverter> PercentFsTypeConverterPtr;
//------------------------------
class PpmTypeConverter;
typedef BaseSharedShmP<PpmTypeConverter> PpmTypeConverterPtr;
//------------------------------
class PercentTypeConverter;
typedef BaseSharedShmP<PercentTypeConverter> PercentTypeConverterPtr;
//------------------------------
class RatioTypeConverter;
typedef BaseSharedShmP<RatioTypeConverter> RatioTypeConverterPtr;
//------------------------------
class UnitTypeConverter;
typedef BaseSharedShmP<UnitTypeConverter> UnitTypeConverterPtr;
//------------------------------
class Background;
typedef BaseSharedShmP<Background> BackgroundPtr;
//------------------------------
class BaseSharedString;
typedef BaseSharedShmP<BaseSharedString> BaseSharedStringPtr;
//------------------------------
class EVO_SignalHeader;
typedef BaseSymbolShmP<EVO_SignalHeader> EVO_SignalHeaderPtr;
//------------------------------
class SignalHeaderScanRec;
typedef BaseSharedShmP<SignalHeaderScanRec> SignalHeaderScanRecPtr;
//------------------------------
class SignalHeaderDuplicateRec;
typedef BaseSharedShmP<SignalHeaderDuplicateRec> SignalHeaderDuplicateRecPtr;
//------------------------------
class SignalHeaderConstantRec;
typedef BaseSharedShmP<SignalHeaderConstantRec> SignalHeaderConstantRecPtr;
//------------------------------
class SignalHeaderBusRec;
typedef BaseSharedShmP<SignalHeaderBusRec> SignalHeaderBusRecPtr;
//------------------------------
class SignalHeaderPinRec;
typedef BaseSharedShmP<SignalHeaderPinRec> SignalHeaderPinRecPtr;
//------------------------------
class BaseSignalHeaderRec;
typedef BaseSharedShmP<BaseSignalHeaderRec> BaseSignalHeaderRecPtr;
//------------------------------
class BaseStatusObj;
typedef BaseTypedShmP<BaseStatusObj> BaseStatusObjPtr;
//------------------------------
class ev_ObjectDataTransport;
typedef BaseSharedShmP<ev_ObjectDataTransport> ev_ObjectDataTransportPtr;
//------------------------------
class EVO_SymbolTable;
typedef BaseSharedShmP<EVO_SymbolTable> EVO_SymbolTablePtr;
//------------------------------
class ReservedWord;
typedef BaseSymbolShmP<ReservedWord> ReservedWordPtr;
//------------------------------
class EVO_NullSymbol;
typedef BaseSymbolShmP<EVO_NullSymbol> EVO_NullSymbolPtr;
//------------------------------
class ev_ArrayOfSymbols;
typedef BaseSharedShmP<ev_ArrayOfSymbols> ev_ArrayOfSymbolsPtr;
//------------------------------
class BaseSymbol;
typedef BaseTypedShmP<BaseSymbol> BaseSymbolPtr;
//------------------------------
class EVO_CacheFile;
typedef BaseSharedShmP<EVO_CacheFile> EVO_CacheFilePtr;
//------------------------------
class BaseTypedObject;
typedef BaseSharedShmP<BaseTypedObject> BaseTypedObjectPtr;
//------------------------------
class EV_TestProg_Stage3;
typedef BaseSharedShmP<EV_TestProg_Stage3> EV_TestProg_Stage3Ptr;
//------------------------------
class PatternManager;
typedef BaseSharedShmP<PatternManager> PatternManagerPtr;
//------------------------------
class Bit2dMemoryMap;
typedef BaseSharedShmP<Bit2dMemoryMap> Bit2dMemoryMapPtr;
//------------------------------
class FlowNodeCalibrationInfo;
typedef BaseSharedShmP<FlowNodeCalibrationInfo> FlowNodeCalibrationInfoPtr;
//------------------------------
class FlowNodeRecordArray;
typedef BaseSharedShmP<FlowNodeRecordArray> FlowNodeRecordArrayPtr;
//------------------------------
class PinCalibrationInfo;
typedef BaseSharedShmP<PinCalibrationInfo> PinCalibrationInfoPtr;
//------------------------------
class PinCalRecArray;
typedef BaseSharedShmP<PinCalRecArray> PinCalRecArrayPtr;
//------------------------------
class EVO_Calibration;
typedef BaseSymbolShmP<EVO_Calibration> EVO_CalibrationPtr;
//------------------------------
class EVO_SetupConnection;
typedef BaseSymbolShmP<EVO_SetupConnection> EVO_SetupConnectionPtr;
//------------------------------
class Loadboard;
typedef BaseSymbolShmP<Loadboard> LoadboardPtr;
//------------------------------
class UTL_SerMap;
typedef BaseSharedShmP <UTL_SerMap> UTL_SerMapPtr;
//------------------------------
class UTL_FocusFrequencies;
typedef BaseSharedShmP <UTL_FocusFrequencies> UTL_FocusFrequenciesPtr;
//------------------------------
class UTL_RFDSPRecordList;
typedef BaseSharedShmP <UTL_RFDSPRecordList> UTL_RFDSPRecordListPtr;

//------------------------------
class EVO_Pin;
typedef BaseSymbolShmP<EVO_Pin> EVO_PinPtr;
//------------------------------
class PackagePin;
typedef BaseSharedShmP<PackagePin> PackagePinPtr;
//------------------------------
class EVO_PinGroup;
typedef BaseSymbolShmP<EVO_PinGroup> EVO_PinGroupPtr;
//------------------------------
class EVO_PinType;
typedef BaseSymbolShmP<EVO_PinType> EVO_PinTypePtr;
//------------------------------
class Connection;
typedef BaseSharedShmP<Connection> ConnectionPtr;
//------------------------------
class TsCh;
typedef BaseSharedShmP<TsCh> TsChPtr;
//------------------------------
class DNT_WidManager;
typedef BaseSharedShmP<DNT_WidManager> DNT_WidManagerPtr;
//------------------------------
class DNT_MemMapTable;
typedef BaseSharedShmP<DNT_MemMapTable> DNT_MemMapTablePtr;
//------------------------------
class DNT_BaseMemMap;
typedef BaseSharedShmP<DNT_BaseMemMap> DNT_BaseMemMapPtr;
//------------------------------
class DNT_GenDataIdMap;
typedef BaseSharedShmP<DNT_GenDataIdMap> DNT_GenDataIdMapPtr;
//------------------------------
class DNT_PeriodHashTable;
typedef BaseSharedShmP<DNT_PeriodHashTable> DNT_PeriodHashTablePtr;
//------------------------------
class DNT_MarkerHashTable;
typedef BaseSharedShmP<DNT_MarkerHashTable> DNT_MarkerHashTablePtr;
//------------------------------
class DNT_MemHashTable;
typedef BaseSharedShmP<DNT_MemHashTable> DNT_MemHashTablePtr;
//------------------------------
class EVW_WidCellData;
typedef BaseSharedShmP<EVW_WidCellData> EVW_WidCellDataPtr;
//------------------------------
class Vx6_WidManager;
typedef BaseSharedShmP<Vx6_WidManager> Vx6_WidManagerPtr;
//------------------------------
class Vx4_WidManager;
typedef BaseSharedShmP<Vx4_WidManager> Vx4_WidManagerPtr;
//------------------------------
class Vx500_WidManager;
typedef BaseSharedShmP<Vx500_WidManager> Vx500_WidManagerPtr;
//------------------------------
class DNT_TranslationTable;
typedef BaseSharedShmP<DNT_TranslationTable> DNT_TranslationTablePtr;
//------------------------------
class VX250_WFCompiler;
typedef BaseSharedShmP<VX250_WFCompiler> VX250_WFCompilerPtr;
//------------------------------
class DNT_WFCompiler;
typedef BaseSharedShmP<DNT_WFCompiler> DNT_WFCompilerPtr;
//------------------------------
class DNT_WFCGroup;
typedef BaseSharedShmP<DNT_WFCGroup> DNT_WFCGroupPtr;
//------------------------------
class DynamicMarkerHandleArray;
typedef BaseSharedShmP<DynamicMarkerHandleArray> DynamicMarkerHandleArrayPtr;
//------------------------------
class TSCCell;
typedef BaseSharedShmP<TSCCell> TSCCellPtr;
// //------------------------------
// class HWM_TSCCell;
// typedef BaseSharedShmP<HWM_TSCCell> HWM_TSCCellPtr;
//------------------------------
class OptPeriodArray;
typedef BaseSharedShmP<OptPeriodArray> OptPeriodArrayPtr;
//------------------------------
class UnoptPeriodArray;
typedef BaseSharedShmP<UnoptPeriodArray> UnoptPeriodArrayPtr;
//------------------------------
class DNT_WFTData;
typedef BaseSharedShmP<DNT_WFTData> DNT_WFTDataPtr;
//------------------------------
class EVP_VectorIDArray;
typedef BaseSharedShmP<EVP_VectorIDArray> EVP_VectorIDArrayPtr;
//------------------------------
class Vx6_WFCompiler;
typedef BaseSharedShmP<Vx6_WFCompiler> Vx6_WFCompilerPtr;
//------------------------------
class Vx6_WFCGroup;
typedef BaseSharedShmP<Vx6_WFCGroup> Vx6_WFCGroupPtr;
//------------------------------
class Vx4_SVM_WFCompiler;
typedef BaseSharedShmP<Vx4_SVM_WFCompiler> Vx4_SVM_WFCompilerPtr;
//------------------------------
class Vx4_WFCGroup;
typedef BaseSharedShmP<Vx4_WFCGroup> Vx4_WFCGroupPtr;
//------------------------------
class Vx500_DVM_WFCompiler;
typedef BaseSharedShmP<Vx500_DVM_WFCompiler> Vx500_DVM_WFCompilerPtr;
//------------------------------
class Vx500_SVM_WFCompiler;
typedef BaseSharedShmP<Vx500_SVM_WFCompiler> Vx500_SVM_WFCompilerPtr;
//------------------------------
class Vx500_WFCGroup;
typedef BaseSharedShmP<Vx500_WFCGroup> Vx500_WFCGroupPtr;
//------------------------------
class EVD_DproCaptureData;
typedef BaseSharedShmP<EVD_DproCaptureData> EVD_DproCaptureDataPtr;
//------------------------------
class EVD_DproCaptureName;
typedef BaseSharedShmP<EVD_DproCaptureName> EVD_DproCaptureNamePtr;
//------------------------------
class EVD_DproDownloadName;
typedef BaseSharedShmP<EVD_DproDownloadName> EVD_DproDownloadNamePtr;
//------------------------------
class EVD_SymbolLookup;
typedef BaseSharedShmP<EVD_SymbolLookup> EVD_SymbolLookupPtr;
//------------------------------
class EVD_StateMachine;
typedef BaseSharedShmP<EVD_StateMachine> EVD_StateMachinePtr;
//------------------------------
class EVO_Hardware;
typedef BaseSymbolShmP<EVO_Hardware> EVO_HardwarePtr;
//------------------------------
class EVH_ObjectUpdate;
typedef BaseSharedShmP<EVH_ObjectUpdate> EVH_ObjectUpdatePtr;
//------------------------------
class EVH_ScopeTrigger;
typedef BaseSharedShmP<EVH_ScopeTrigger> EVH_ScopeTriggerPtr;
//------------------------------
class EVH_TriggerRow;
typedef BaseSharedShmP<EVH_TriggerRow> EVH_TriggerRowPtr;
//------------------------------
class EVH_Execute;
typedef BaseSharedShmP<EVH_Execute> EVH_ExecutePtr;
//------------------------------
class EVH_Display;
typedef BaseSharedShmP<EVH_Display> EVH_DisplayPtr;
//------------------------------
class EVH_DisplayRow;
typedef BaseSharedShmP<EVH_DisplayRow> EVH_DisplayRowPtr;
//------------------------------
class EVH_CommandLine;
typedef BaseSharedShmP<EVH_CommandLine> EVH_CommandLinePtr;
//------------------------------
class EVH_Setup;
typedef BaseSharedShmP<EVH_Setup> EVH_SetupPtr;
//------------------------------
class EV_MemoryDescriptor;
typedef BaseSymbolShmP<EV_MemoryDescriptor> EV_MemoryDescriptorPtr;
//------------------------------
class EVMD_AddressTransform;
typedef BaseSharedShmP<EVMD_AddressTransform> EVMD_AddressTransformPtr;
//------------------------------
class EVMD_DataAddress;
typedef BaseSharedShmP<EVMD_DataAddress> EVMD_DataAddressPtr;
//------------------------------
class EVMD_States2dArray;
typedef BaseSharedShmP<EVMD_States2dArray> EVMD_States2dArrayPtr;
//------------------------------
class EVMD_StatesArray;
typedef BaseSharedShmP<EVMD_StatesArray> EVMD_StatesArrayPtr;
//------------------------------
class EVMD_BusDescriptor;
typedef BaseSharedShmP<EVMD_BusDescriptor> EVMD_BusDescriptorPtr;
//------------------------------
class EVM_RedundancyDef;
typedef BaseSharedShmP<EVM_RedundancyDef> EVM_RedundancyDefPtr;
//------------------------------
class EVM_SectorDef;
typedef BaseSharedShmP<EVM_SectorDef> EVM_SectorDefPtr;
//------------------------------
class EVMD_Topology;
typedef BaseSharedShmP<EVMD_Topology> EVMD_TopologyPtr;
//------------------------------
class EVM_ScrambleTerm;
typedef BaseSharedShmP<EVM_ScrambleTerm> EVM_ScrambleTermPtr;
//------------------------------
class evM_LookupArray;
typedef BaseSharedShmP<evM_LookupArray> evM_LookupArrayPtr;
//------------------------------
class evM_LookupData;
typedef BaseSharedShmP<evM_LookupData> evM_LookupDataPtr;
//------------------------------
class evM_LookupDataStorage;
typedef BaseSharedShmP<evM_LookupDataStorage> evM_LookupDataStoragePtr;
//------------------------------
class EV_BitMapContainer;
typedef BaseSymbolShmP<EV_BitMapContainer> EV_BitMapContainerPtr;
//------------------------------
class EVM_GlobalCoords;
typedef BaseSharedShmP<EVM_GlobalCoords> EVM_GlobalCoordsPtr;
//------------------------------
class EV_MemoryBitMap;
typedef BaseSharedShmP<EV_MemoryBitMap> EV_MemoryBitMapPtr;
//------------------------------
class EV_FlmyInfoArray;
typedef BaseSharedShmP<EV_FlmyInfoArray> EV_FlmyInfoArrayPtr;
//------------------------------
class EVO_AbsoluteVariance;
typedef BaseSharedShmP<EVO_AbsoluteVariance> EVO_AbsoluteVariancePtr;
//------------------------------
class EVO_Axis;
typedef BaseSymbolShmP<EVO_Axis> EVO_AxisPtr;
//------------------------------
class EVO_BaseMid;
typedef BaseSymbolShmP<EVO_BaseMid> EVO_BaseMidPtr;
//------------------------------
class EVO_SharedMidParam;
typedef BaseSharedShmP<EVO_SharedMidParam> EVO_SharedMidParamPtr;
//------------------------------
class EVO_BinMap;
typedef BaseSymbolShmP<EVO_BinMap> EVO_BinMapPtr;
//------------------------------
class EVO_Bin;
typedef BaseSymbolShmP<EVO_Bin> EVO_BinPtr;
//------------------------------
class EVO_Cell;
typedef BaseSharedShmP<EVO_Cell> EVO_CellPtr;
//------------------------------
class EVO_DLMid;
typedef BaseSymbolShmP<EVO_DLMid> EVO_DLMidPtr;
//------------------------------
class EVO_DataHolder;
typedef BaseSharedShmP<EVO_DataHolder> EVO_DataHolderPtr;
//------------------------------
class EVO_DataSpace;
typedef BaseSharedShmP<EVO_DataSpace> EVO_DataSpacePtr;
//------------------------------
class EVO_ExprContext;
typedef BaseSymbolShmP<EVO_ExprContext> EVO_ExprContextPtr;
//------------------------------
class EVO_SpecPair;
typedef BaseSharedShmP<EVO_SpecPair> EVO_SpecPairPtr;
//------------------------------
class EVO_ExprObject;
typedef BaseSymbolShmP<EVO_ExprObject> EVO_ExprObjectPtr;
//------------------------------
class EVO_ExprVariance;
typedef BaseSharedShmP<EVO_ExprVariance> EVO_ExprVariancePtr;
//------------------------------
class EVO_ExtIntf;
typedef BaseSymbolShmP<EVO_ExtIntf> EVO_ExtIntfPtr;
//------------------------------
class EVO_ExtIntfMid;
typedef BaseSymbolShmP<EVO_ExtIntfMid> EVO_ExtIntfMidPtr;
//------------------------------
class EVO_ExternalRef;
typedef BaseSymbolShmP<EVO_ExternalRef> EVO_ExternalRefPtr;
//------------------------------
class EVO_SharedFlowNode;
typedef BaseSymbolShmP<EVO_SharedFlowNode> EVO_SharedFlowNodePtr;
//------------------------------
class EVO_FlowNode;
typedef BaseSymbolShmP<EVO_FlowNode> EVO_FlowNodePtr;
//------------------------------
class EVf_PerColumnSetup;
typedef BaseSharedShmP<EVf_PerColumnSetup> EVf_PerColumnSetupPtr;
typedef EVf_PerColumnSetup EVf_ReferencedTestSetup;
typedef BaseSharedShmP<EVf_ReferencedTestSetup> EVf_ReferencedTestSetupPtr;
//------------------------------
class ev_SharedExitPort;
typedef BaseSharedShmP<ev_SharedExitPort> ev_SharedExitPortPtr;
//------------------------------
class ev_InstanceExitPort;
typedef BaseSharedShmP<ev_InstanceExitPort> ev_InstanceExitPortPtr;
//------------------------------
class EVO_SharedSubFlow;
typedef BaseSymbolShmP<EVO_SharedSubFlow> EVO_SharedSubFlowPtr;
//------------------------------
class EVO_SubFlow;
typedef BaseSymbolShmP<EVO_SubFlow> EVO_SubFlowPtr;
//------------------------------
class EVO_Flow;
typedef BaseSymbolShmP<EVO_Flow> EVO_FlowPtr;
//------------------------------
class ev_SpecPair;
typedef BaseSharedShmP<ev_SpecPair> ev_SpecPairPtr;
//------------------------------
class ev_FlowTimers;
typedef BaseSharedShmP<ev_FlowTimers> ev_FlowTimersPtr;
//------------------------------
class EVO_Icon;
typedef BaseSymbolShmP<EVO_Icon> EVO_IconPtr;
//------------------------------
class EVO_Log;
typedef BaseSymbolShmP<EVO_Log> EVO_LogPtr;
//------------------------------
class EVO_Mask;
typedef BaseSymbolShmP<EVO_Mask> EVO_MaskPtr;
//------------------------------
class EVO_SpecReference;
typedef BaseSharedShmP<EVO_SpecReference> EVO_SpecReferencePtr;
//------------------------------
class EVO_ParameterMask;
typedef BaseSharedShmP<EVO_ParameterMask> EVO_ParameterMaskPtr;
//------------------------------
class EVO_Option;
typedef BaseSymbolShmP<EVO_Option> EVO_OptionPtr;
//------------------------------
class EVO_MSD;
typedef BaseSymbolShmP<EVO_MSD> EVO_MSDPtr;
//------------------------------
class EV_PatternList;
typedef BaseSharedShmP<EV_PatternList> EV_PatternListPtr;
//------------------------------
class EV_PatternListRow;
typedef BaseSharedShmP<EV_PatternListRow> EV_PatternListRowPtr;
//------------------------------
class EV_PatternBurst;
typedef BaseSharedShmP<EV_PatternBurst> EV_PatternBurstPtr;
//------------------------------
class EV_PatternBurstRow;
typedef BaseSharedShmP<EV_PatternBurstRow> EV_PatternBurstRowPtr;
//------------------------------
class EVO_PatSetup;
typedef BaseSymbolShmP<EVO_PatSetup> EVO_PatSetupPtr;
//------------------------------
class EV_TimeSetData;
typedef BaseSharedShmP<EV_TimeSetData> EV_TimeSetDataPtr;
//------------------------------
class UNO_WaveformTable;
typedef BaseSharedShmP<UNO_WaveformTable> UNO_WaveformTablePtr;
//------------------------------
class UNO_WaveformRow;
typedef BaseSharedShmP<UNO_WaveformRow> UNO_WaveformRowPtr;
//------------------------------
class EV_InstrumentRowData;
typedef BaseSharedShmP<EV_InstrumentRowData> EV_InstrumentRowDataPtr;
//------------------------------
class EV_SyncTimeSetData;
typedef BaseSharedShmP<EV_SyncTimeSetData> EV_SyncTimeSetDataPtr;
//------------------------------
class EV_Clocking;
typedef BaseSharedShmP<EV_Clocking> EV_ClockingPtr;
//------------------------------
class EV_DigitalBase;
typedef BaseSymbolShmP<EV_DigitalBase> EV_DigitalPtr;
//------------------------------
class EVO_ZipperRow;
typedef BaseSharedShmP<EVO_ZipperRow> EVO_ZipperRowPtr;
//------------------------------
class EVO_ZipperData;
typedef BaseSharedShmP<EVO_ZipperData> EVO_ZipperDataPtr;
//------------------------------
class EVO_TIPattern;
typedef BaseSymbolShmP<EVO_TIPattern> EVO_TIPatternPtr;
//------------------------------
class EVO_ThreadData;
typedef BaseSharedShmP<EVO_ThreadData> EVO_ThreadDataPtr;
//------------------------------
class EVT_LearnData;
typedef BaseSharedShmP<EVT_LearnData> EVT_LearnDataPtr;
//------------------------------
class EVT_CompositePat;
typedef BaseSharedShmP<EVT_CompositePat> EVT_CompositePatPtr;
//------------------------------
class EVO_PTConstraint;
typedef BaseSharedShmP<EVO_PTConstraint> EVO_PTConstraintPtr;
//------------------------------
class EVO_Parameter;
typedef BaseSymbolShmP<EVO_Parameter> EVO_ParameterPtr;
//------------------------------
class EVO_ParameterVariance;
typedef BaseSharedShmP<EVO_ParameterVariance> EVO_ParameterVariancePtr;
//------------------------------
class EVO_PatternMap;
typedef BaseSymbolShmP<EVO_PatternMap> EVO_PatternMapPtr;
//------------------------------
class PatternMapRow;
typedef BaseSharedShmP<PatternMapRow> PatternMapRowPtr;
//------------------------------
class EVO_PinGroupExpr;
typedef BaseSharedShmP<EVO_PinGroupExpr> EVO_PinGroupExprPtr;
//------------------------------
class EVO_PinState;
typedef BaseSymbolShmP<EVO_PinState> EVO_PinStatePtr;
//------------------------------
class EVO_Plot;
typedef BaseSymbolShmP<EVO_Plot> EVO_PlotPtr;
//------------------------------
class EVO_TestSpace;
typedef BaseSharedShmP<EVO_TestSpace> EVO_TestSpacePtr;
//------------------------------
class EVO_TestSpaceExpr;
typedef BaseSharedShmP<EVO_TestSpaceExpr> EVO_TestSpaceExprPtr;
//------------------------------
class EVO_RegionFifo;
typedef BaseSharedShmP<EVO_RegionFifo> EVO_RegionFifoPtr;
//------------------------------
class EVO_RelativeVariance;
typedef BaseSharedShmP<EVO_RelativeVariance> EVO_RelativeVariancePtr;
//------------------------------
class EVO_Search;
typedef BaseSymbolShmP<EVO_Search> EVO_SearchPtr;
//------------------------------
class EVO_SendTo;
typedef BaseSharedShmP<EVO_SendTo> EVO_SendToPtr;
//------------------------------
class EVO_Spec;
typedef BaseSymbolShmP<EVO_Spec> EVO_SpecPtr;
//------------------------------
class EVO_SpecCat;
typedef BaseSharedShmP<EVO_SpecCat> EVO_SpecCatPtr;
//------------------------------
class EVO_SpecVariance;
typedef BaseSharedShmP<EVO_SpecVariance> EVO_SpecVariancePtr;
//------------------------------
class EVO_SuspendState;
typedef BaseSymbolShmP<EVO_SuspendState> EVO_SuspendStatePtr;
//------------------------------
class EVO_TIPattern;
typedef BaseSymbolShmP<EVO_TIPattern> EVO_TIPatternPtr;
//------------------------------
class LVEntryRec;
typedef BaseSharedShmP<LVEntryRec> LVEntryRecPtr;
//------------------------------
class EVO_TMBaseMid;
typedef BaseSymbolShmP<EVO_TMBaseMid> EVO_TMBaseMidPtr;
//------------------------------
class EVO_TMMid;
typedef BaseSymbolShmP<EVO_TMMid> EVO_TMMidPtr;
//------------------------------
class EVO_ETest;
typedef BaseSymbolShmP<EVO_ETest> EVO_ETestPtr;
//------------------------------
class EVO_Test;
typedef BaseSymbolShmP<EVO_Test> EVO_TestPtr;
//------------------------------
class ProgramValidateTransport;
typedef BaseSharedShmP<ProgramValidateTransport> ProgramValidateTransportPtr;
//------------------------------
class EVO_TestProgData;
typedef BaseSymbolShmP<EVO_TestProgData> EVO_TestProgDataPtr;
//------------------------------
class EVO_Trigger;
typedef BaseSymbolShmP<EVO_Trigger> EVO_TriggerPtr;
//------------------------------
class EV_TriggerRow;
typedef BaseSharedShmP<EV_TriggerRow> EV_TriggerRowPtr;
//------------------------------
class EVO_UFMid;
typedef BaseSymbolShmP<EVO_UFMid> EVO_UFMidPtr;
//------------------------------
class EVO_Variance;
typedef BaseSharedShmP<EVO_Variance> EVO_VariancePtr;
//------------------------------
class EVO_WFTable;
typedef BaseSymbolShmP<EVO_WFTable> EVO_WFTablePtr;
//------------------------------
class EVO_WaferDescriptor;
typedef BaseSymbolShmP<EVO_WaferDescriptor> EVO_WaferDescriptorPtr;
//------------------------------
class EVP_IncludeObj;
typedef BaseSymbolShmP<EVP_IncludeObj> EVP_IncludeObjPtr;
//------------------------------
class PatternAddrXref;
typedef BaseSharedShmP<PatternAddrXref> PatternAddrXrefPtr;
//------------------------------
class PatternEvoXref;
typedef BaseSharedShmP<PatternEvoXref> PatternEvoXrefPtr;
//------------------------------
class EVP_PatRefReqTable;
typedef BaseSharedShmP<EVP_PatRefReqTable> EVP_PatRefReqTablePtr;
//------------------------------
class EVP_CellTable;
typedef BaseSharedShmP<EVP_CellTable> EVP_CellTablePtr;
//------------------------------
class LVUsageArray;
typedef BaseSharedShmP<LVUsageArray> LVUsageArrayPtr;
//------------------------------
class PinUsageArray;
typedef BaseSharedShmP<PinUsageArray> PinUsageArrayPtr;
//------------------------------
class EVP_D100_PatternExec;
typedef BaseSharedShmP<EVP_D100_PatternExec> EVP_D100_PatternExecPtr;
//------------------------------
class EVP_Vx250_PatternExec;
typedef BaseSharedShmP<EVP_Vx250_PatternExec> EVP_Vx250_PatternExecPtr;
//------------------------------
class EVP_DNT_PatternExec;
typedef BaseSharedShmP<EVP_DNT_PatternExec> EVP_DNT_PatternExecPtr;
//------------------------------
class EVP_DNT_PatternGroup;
typedef BaseSymbolShmP<EVP_DNT_PatternGroup> EVP_DNT_PatternGroupPtr;
//------------------------------
class EVP_DNT_PatternLV;
typedef BaseTypedShmP<EVP_DNT_PatternLV> EVP_DNT_PatternLVPtr;
//------------------------------
class EVP_IDLookupTable;
typedef BaseSharedShmP<EVP_IDLookupTable> EVP_IDLookupTablePtr;
//------------------------------
class EVP_IDLookupData;
typedef BaseSharedShmP<EVP_IDLookupData> EVP_IDLookupDataPtr;
//------------------------------
class EVP_PatternExec;
typedef BaseSharedShmP<EVP_PatternExec> EVP_PatternExecPtr;
//------------------------------
class EVP_PatternGroup;
typedef BaseSymbolShmP<EVP_PatternGroup> EVP_PatternGroupPtr;
//------------------------------
class EVP_Vx4_DVM_PatternExec;
typedef BaseSharedShmP<EVP_Vx4_DVM_PatternExec> EVP_Vx4_DVM_PatternExecPtr;
//------------------------------
class EVP_Vx4_SVM_PatternExec;
typedef BaseSharedShmP<EVP_Vx4_SVM_PatternExec> EVP_Vx4_SVM_PatternExecPtr;
//------------------------------
class EVP_VX250_PatternLV;
typedef BaseTypedShmP<EVP_VX250_PatternLV> EVP_VX250_PatternLVPtr;
//------------------------------
class EVP_VX4_PatternLV;
typedef BaseTypedShmP<EVP_VX4_PatternLV> EVP_VX4_PatternLVPtr;
//------------------------------
class EVP_VX4_X2_PatternLV;
typedef BaseTypedShmP<EVP_VX4_X2_PatternLV> EVP_VX4_X2_PatternLVPtr;
//------------------------------
class EVP_VX6_PatternLV;
typedef BaseTypedShmP<EVP_VX6_PatternLV> EVP_VX6_PatternLVPtr;
//------------------------------
class EVP_VX6_X2_PatternLV;
typedef BaseTypedShmP<EVP_VX6_X2_PatternLV> EVP_VX6_X2_PatternLVPtr;
//------------------------------
class EVP_VX500_PatternLV;
typedef BaseTypedShmP<EVP_VX500_PatternLV> EVP_VX500_PatternLVPtr;
//------------------------------
class EVP_VX500_X2_PatternLV;
typedef BaseTypedShmP<EVP_VX500_X2_PatternLV> EVP_VX500_X2_PatternLVPtr;
//------------------------------
class EV_WFTData;
typedef BaseSharedShmP<EV_WFTData> EV_WFTDataPtr;
//------------------------------
class EVP_Vx500_DVM_PatternExec;
typedef BaseSharedShmP<EVP_Vx500_DVM_PatternExec> EVP_Vx500_DVM_PatternExecPtr;
//------------------------------
class EVP_Vx500_SVM_PatternExec;
typedef BaseSharedShmP<EVP_Vx500_SVM_PatternExec> EVP_Vx500_SVM_PatternExecPtr;
//------------------------------
class EVR_RuntimeData;
typedef BaseSharedShmP<EVR_RuntimeData> EVR_RuntimeDataPtr;
//------------------------------
class EVSODscp_List;
typedef BaseSharedShmP<EVSODscp_List> EVSODscp_ListPtr;
//------------------------------
class EVSODescription;
typedef BaseSharedShmP<EVSODescription> EVSODescriptionPtr;
//------------------------------
class EV_WFDescriptor;
typedef BaseSharedShmP<EV_WFDescriptor> EV_WFDescriptorPtr;
//------------------------------
class TranslationTable;
typedef BaseSharedShmP<TranslationTable> TranslationTablePtr;
//------------------------------
class EV_TranslationEntry;
typedef BaseSharedShmP<EV_TranslationEntry> EV_TranslationEntryPtr;
//------------------------------
class EVT_TILookup;
typedef BaseSharedShmP<EVT_TILookup> EVT_TILookupPtr;
//------------------------------
class EVT_TILookupItem;
typedef BaseSharedShmP<EVT_TILookupItem> EVT_TILookupItemPtr;
//------------------------------
class EVW_TinyPinCycleFormat;
typedef BaseTypedShmP<EVW_TinyPinCycleFormat> EVW_TinyPinCycleFormatPtr;
//------------------------------
class EVW_WFCStream;
typedef BaseSharedShmP<EVW_WFCStream> EVW_WFCStreamPtr;
//------------------------------
class EVW_WFCapture;
typedef BaseSymbolShmP<EVW_WFCapture> EVW_WFCapturePtr;
//------------------------------
class EVW_WFDataLog;
typedef BaseSymbolShmP<EVW_WFDataLog> EVW_WFDataLogPtr;
//------------------------------
class EV_Comm;
typedef BaseSharedShmP<EV_Comm> EV_CommPtr;
//------------------------------
class EV_Comm_Container;
typedef BaseSharedShmP<EV_Comm_Container> EV_CommContainerPtr;
//------------------------------
class EV_ResultConfig;
typedef BaseSharedShmP<EV_ResultConfig> EV_ResultConfigPtr;
//------------------------------
class EV_ConfigInfo;
typedef BaseSharedShmP<EV_ConfigInfo> EV_ConfigInfoPtr;
//------------------------------
class EV_File_Comm;
typedef BaseSharedShmP<EV_File_Comm> EV_File_CommPtr;
//------------------------------
class EV_GwidData;
typedef BaseSharedShmP<EV_GwidData> EV_GwidDataPtr;
//------------------------------
class EV_GwidUsageArray;
typedef BaseSharedShmP<EV_GwidUsageArray> EV_GwidUsageArrayPtr;
//------------------------------
class EV_TestProg;
typedef BaseSharedShmP<EV_TestProg> EV_TestProgPtr;
//------------------------------
class EV_IdTransitTbl;
typedef BaseSharedShmP<EV_IdTransitTbl> EV_IdTransitTblPtr;
//------------------------------
class EV_LogComposite;
typedef BaseSharedShmP<EV_LogComposite> EV_LogCompositePtr;
//------------------------------
class EV_Mcl;
typedef BaseSharedShmP<EV_Mcl> EV_MclPtr;
//------------------------------
class EV_PWTBase;
typedef BaseSymbolShmP<EV_PWTBase> EV_PWTBasePtr;
//------------------------------
class EV_PatternLabelData;
typedef BaseSharedShmP<EV_PatternLabelData> EV_PatternLabelDataPtr;
//------------------------------
class EV_PinGroupData;
typedef BaseSharedShmP<EV_PinGroupData> EV_PinGroupDataPtr;
//------------------------------
class EV_TestProg_Stage2;
typedef BaseSharedShmP<EV_TestProg_Stage2> EV_TestProg_Stage2Ptr;
//------------------------------
class EV_TriggerSet;
typedef BaseSharedShmP<EV_TriggerSet> EV_TriggerSetPtr;
//------------------------------
class EV_TriggerBlock;
typedef BaseSharedShmP<EV_TriggerBlock> EV_TriggerBlockPtr;
//------------------------------
class EV_TrigExprAction;
typedef BaseSharedShmP<EV_TrigExprAction> EV_TrigExprActionPtr;
//------------------------------
class EV_TrigDlogAction;
typedef BaseSharedShmP<EV_TrigDlogAction> EV_TrigDlogActionPtr;
//------------------------------
class EV_TriggerAction;
typedef BaseSharedShmP<EV_TriggerAction> EV_TriggerActionPtr;
//------------------------------
class EV_VcfData;
typedef BaseSharedShmP<EV_VcfData> EV_VcfDataPtr;
//------------------------------
class EV_VcfName;
typedef BaseSharedShmP<EV_VcfName> EV_VcfNamePtr;
//------------------------------
class EV_WFTName;
typedef BaseSharedShmP<EV_WFTName> EV_WFTNamePtr;
//------------------------------
class EV_WNIDRec;
typedef BaseSharedShmP<EV_WNIDRec> EV_WNIDRecPtr;
//------------------------------
class ev_ArrayOfExpr;
typedef BaseSharedShmP<ev_ArrayOfExpr> ev_ArrayOfExprPtr;
//------------------------------
class ev_ExprTransport;
typedef BaseSharedShmP<ev_ExprTransport> ev_ExprTransportPtr;
//------------------------------
class Expr;
typedef BaseSharedShmP<Expr> ExprPtr;
//------------------------------
class ExprType;
typedef BaseSharedShmP<ExprType> ExprTypePtr;
//------------------------------
class FlatArray;
typedef BaseSharedShmP<FlatArray> FlatArrayPtr;
//------------------------------
class GenDataBlock;
typedef BaseSharedShmP<GenDataBlock> GenDataBlockPtr;
//------------------------------
class GetCompileInfoTransport;
typedef BaseSharedShmP<GetCompileInfoTransport> GetCompileInfoTransportPtr;
//------------------------------
class TimingValidateTransport;
typedef BaseSharedShmP<TimingValidateTransport> TimingValidateTransportPtr;
//------------------------------
class DupTCInfoTransport;
typedef BaseSharedShmP<DupTCInfoTransport> DupTCInfoTransportPtr;
//------------------------------
//class Levels;
typedef BaseSymbolShmP<BaseSymbol> LevelsPtr;
//------------------------------
class LevelsColumn;
typedef BaseSharedShmP<LevelsColumn> LevelsColumnPtr;
//------------------------------
class MicroInstTable;
typedef BaseSharedShmP<MicroInstTable> MicroInstTablePtr;
//------------------------------
class MicroInstRefTable;
typedef BaseSharedShmP<MicroInstRefTable> MicroInstRefTablePtr;
//------------------------------
class EVP_ScanSupportData;
typedef BaseSharedShmP<EVP_ScanSupportData> EVP_ScanSupportDataPtr;
//------------------------------
class PackWord2dArray;
typedef BaseSharedShmP<PackWord2dArray> PackWord2dArrayPtr;
//------------------------------
class PackInt2dArray;
typedef BaseSharedShmP<PackInt2dArray> PackInt2dArrayPtr;
//------------------------------
class PatHWDriver;
typedef BaseSharedShmP<PatHWDriver> PatHWDriverPtr;
//------------------------------
class PatHWCell;
typedef BaseSharedShmP<PatHWCell> PatHWCellPtr;
//------------------------------
class PatternLabelTable;
typedef BaseSharedShmP<PatternLabelTable> PatternLabelTablePtr;
//------------------------------
class PatLabelVariationTable;
typedef BaseSharedShmP<PatLabelVariationTable> PatLabelVariationTablePtr;
//------------------------------
class PatternLVLookupTable;
typedef BaseSharedShmP<PatternLVLookupTable> PatternLVLookupTablePtr;
//------------------------------
class PatternErrorObject;
typedef BaseSharedShmP<PatternErrorObject> PatternErrorObjectPtr;
//------------------------------
class PatternLV;
typedef BaseTypedShmP<PatternLV> PatternLVPtr;
//------------------------------
class PatternWS;
typedef BaseSharedShmP<PatternWS> PatternWSPtr;
//------------------------------
class UNO_AliasMap;
typedef BaseSharedShmP<UNO_AliasMap> UNO_AliasMapPtr;
//------------------------------
class UNO_FormatSet;
typedef BaseSharedShmP<UNO_FormatSet> UNO_FormatSetPtr;


//------------------------------
class WSSectionData;
typedef BaseSharedShmP<WSSectionData> WSSectionDataPtr;
//------------------------------
class PcbbData;
typedef BaseSharedShmP<PcbbData> PcbbDataPtr;
//------------------------------
//class Primitive2dArray;
//typedef BaseSharedShmP<Primitive2dArray> Primitive2dArrayPtr;
//------------------------------
//class PrimitiveArray;
//typedef BaseSharedShmP<PrimitiveArray> PrimitiveArrayPtr;
//------------------------------
class SharedStringData;
typedef BaseSharedShmP<SharedStringData> SharedStringDataPtr;
//------------------------------
class TranslationObj;
typedef BaseSharedShmP<TranslationObj> TranslationObjPtr;
//------------------------------
class TranslationPath;
typedef BaseSharedShmP<TranslationPath> TranslationPathPtr;
//------------------------------
class Vx4_TranslationTable;
typedef BaseSharedShmP<Vx4_TranslationTable> Vx4_TranslationTablePtr;
//------------------------------
class Vx500_TranslationTable;
typedef BaseSharedShmP<Vx500_TranslationTable> Vx500_TranslationTablePtr;
//------------------------------
class WSVectorDataStorage;
typedef BaseSharedShmP<WSVectorDataStorage> WSVectorDataStoragePtr;
//------------------------------
class evH_StatusCacheRec;
typedef BaseSharedShmP<evH_StatusCacheRec> evH_StatusCacheRecPtr;
//------------------------------
class evs_DCArray;
typedef BaseSharedShmP<evs_DCArray> evs_DCArrayPtr;
//------------------------------
class evs_DSArray;
typedef BaseSharedShmP<evs_DSArray> evs_DSArrayPtr;
//------------------------------
class evs_DPROSupport;
typedef BaseSharedShmP<evs_DPROSupport> evs_DPROSupportPtr;
//------------------------------
class evs_digital_capture_cache;
typedef BaseSharedShmP<evs_digital_capture_cache> evs_digital_capture_cachePtr;
//------------------------------
class ev_DSPThreadSetup;
typedef BaseSharedShmP<ev_DSPThreadSetup> ev_DSPThreadSetupPtr;
//------------------------------
class ev_DSPCalcSetup;
typedef BaseSharedShmP<ev_DSPCalcSetup> ev_DSPCalcSetupPtr;
//------------------------------
class ev_FileBuffer;
typedef BaseSharedShmP<ev_FileBuffer> ev_FileBufferPtr;
//------------------------------
class ev_CalcRef;
typedef BaseSharedShmP<ev_CalcRef> ev_CalcRefPtr;
//------------------------------
class ev_DPROIntf;
typedef BaseSharedShmP<ev_DPROIntf> ev_DPROIntfPtr;
//------------------------------
class ev_DPROConfig;
typedef BaseSharedShmP<ev_DPROConfig> ev_DPROConfigPtr;
//------------------------------
class evd_dpro_lite_manager;
typedef BaseSharedShmP<evd_dpro_lite_manager> evd_dpro_lite_managerPtr;
//------------------------------
class ev_DataArray;
typedef BaseSharedShmP<ev_DataArray> ev_DataArrayPtr;
//------------------------------
class ev_DataBlock;
typedef BaseSharedShmP<ev_DataBlock> ev_DataBlockPtr;
//------------------------------
class ev_DataAttributes;
typedef BaseSharedShmP<ev_DataAttributes> ev_DataAttributesPtr;
//------------------------------
class ev_ExprSaveData;
typedef BaseSharedShmP<ev_ExprSaveData> ev_ExprSaveDataPtr;
//------------------------------
class ev_ExprTable;
typedef BaseSharedShmP<ev_ExprTable> ev_ExprTablePtr;
//------------------------------
class ev_ExprTableData;
typedef BaseSharedShmP<ev_ExprTableData> ev_ExprTableDataPtr;
//------------------------------
class ev_ExprTransport_duh;
typedef BaseSharedShmP<ev_ExprTransport_duh> ev_ExprTransport_duhPtr;
//------------------------------
class ev_ParSearchCache;
typedef BaseSharedShmP<ev_ParSearchCache> ev_ParSearchCachePtr;
//------------------------------
class ev_TestIdTable;
typedef BaseSharedShmP<ev_TestIdTable> ev_TestIdTablePtr;
//------------------------------
class ev_TestIdData;
typedef BaseSharedShmP<ev_TestIdData> ev_TestIdDataPtr;
//------------------------------
class evm_MethodPtrRec;
typedef BaseSharedShmP<evm_MethodPtrRec> evm_MethodPtrRecPtr;
//------------------------------
class EVD_DspSendPatternData;
typedef BaseSharedShmP<EVD_DspSendPatternData> EVD_DspSendPatternDataPtr;
 
class EV_GDTCore;
typedef BaseSharedShmP<EV_GDTCore> EV_GDTCorePtr;
class GDTPinId;
typedef BaseSharedShmP<GDTPinId> GDTPinIdPtr;
class GDTPropertyData;
typedef BaseSharedShmP<GDTPropertyData> GDTPropertyDataPtr;
class GDTPropertyRef;
typedef BaseSharedShmP<GDTPropertyRef> GDTPropertyRefPtr;
class GDTOperationRef;
typedef BaseSharedShmP<GDTOperationRef> GDTOperationRefPtr;
class GDTLinkRef;
typedef BaseSharedShmP<GDTLinkRef> GDTLinkRefPtr;
class GDTEnumRef;
typedef BaseSharedShmP<GDTEnumRef> GDTEnumRefPtr;
class GDTGTagRef;
typedef BaseSharedShmP<GDTGTagRef> GDTGTagRefPtr;

//------------------------------
class EV_PinAttrSites;
typedef BaseSharedShmP<EV_PinAttrSites> EV_PinAttrSitesPtr;
class EVO_CTest;
typedef BaseSharedShmP<EVO_CTest> EVO_CTestPtr;
//------------------------------
class EVCT_Section;
typedef BaseSharedShmP<EVCT_Section> EVCT_SectionPtr;
//------------------------------
class EVO_WaveformFormat;
typedef BaseSymbolShmP<EVO_WaveformFormat> EVO_WaveformFormatPtr;
//------------------------------
class UTL_TRGroup;
typedef BaseSharedShmP<UTL_TRGroup> UTL_TRGroupPtr;
//------------------------------
class EV_AliasWFRecArray;
typedef BaseSharedShmP<EV_AliasWFRecArray> EV_AliasWFRecArrayPtr;
//------------------------------
class UTL_AliasWFRecArray;
typedef BaseSharedShmP<UTL_AliasWFRecArray> UTL_AliasWFRecArrayPtr;
//------------------------------
class TA_PeriodHashTable;
typedef BaseSharedShmP<TA_PeriodHashTable> TA_PeriodHashTablePtr;
//------------------------------
class TA_MarkerHashTable;
typedef BaseSharedShmP<TA_MarkerHashTable> TA_MarkerHashTablePtr;
//------------------------------
class PatSetupCache;
typedef BaseSharedShmP<PatSetupCache> PatSetupCachePtr;
//------------------------------
class EV_SyncRefPatBaseCache;
typedef BaseSharedShmP<EV_SyncRefPatBaseCache> EV_SyncRefPatBaseCachePtr;
//------------------------------
class ShmStringArray;
typedef BaseSharedShmP<ShmStringArray> ShmStringArrayPtr;
//------------------------------
class EV_SyncRefRow;
typedef BaseSharedShmP<EV_SyncRefRow> EV_SyncRefRowPtr;
//------------------------------
class EV_SyncResolvePage;
typedef BaseSharedShmP<EV_SyncResolvePage> EV_SyncResolvePagePtr;
//------------------------------
class EVO_SyncReference;
typedef BaseSymbolShmP<EVO_SyncReference> EVO_SyncReferencePtr;
//------------------------------
class EV_SyncLineUsageDataGroup;
typedef BaseSharedShmP<EV_SyncLineUsageDataGroup> EV_SyncLineUsageDataGroupPtr;
//------------------------------
class EV_SyncTableThreadData;
typedef BaseSharedShmP<EV_SyncTableThreadData> EV_SyncTableThreadDataPtr;
//------------------------------
class EV_GlobalSyncRefResolver;
typedef BaseSharedShmP<EV_GlobalSyncRefResolver> EV_GlobalSyncRefResolverPtr;
//------------------------------
class EVW_VectorIdGroup;
typedef BaseSharedShmP<EVW_VectorIdGroup> EVW_VectorIdGroupPtr;
//------------------------------
class EVW_VectorIdGroupDataArray;
typedef BaseSharedShmP<EVW_VectorIdGroupDataArray> EVW_VectorIdGroupDataArrayPtr;
//------------------------------
class EVP_CommonScanData;
typedef BaseSharedShmP<EVP_CommonScanData> EVP_CommonScanDataPtr;
//------------------------------
class EVP_ScanData;
typedef BaseSharedShmP<EVP_ScanData> EVP_ScanDataPtr;
//------------------------------
class EVP_IncrementalEditSupport;
typedef BaseSharedShmP<EVP_IncrementalEditSupport> EVP_IncrementalEditSupportPtr;
//------------------------------
class EVP_TriggerRefData;
typedef BaseSharedShmP<EVP_TriggerRefData> EVP_TriggerRefDataPtr;
//------------------------------
class EVP_ApgData;
typedef BaseSharedShmP<EVP_ApgData> EVP_ApgDataPtr;
//------------------------------
class EVP_DspSupportData;
typedef BaseSharedShmP<EVP_DspSupportData> EVP_DspSupportDataPtr;
//------------------------------
class EVP_PatternLoadData;
typedef BaseSharedShmP<EVP_PatternLoadData> EVP_PatternLoadDataPtr;
//------------------------------
class EVP_DproSupportData;
typedef BaseSharedShmP<EVP_DproSupportData> EVP_DproSupportDataPtr;
//------------------------------
class EVP_HfmSupportData;
typedef BaseSharedShmP<EVP_HfmSupportData> EVP_HfmSupportDataPtr;
//------------------------------
class EVP_PatSubrDefTable;
typedef BaseSharedShmP<EVP_PatSubrDefTable> EVP_PatSubrDefTablePtr;
//------------------------------
class EVP_PatSubrRefTable;
typedef BaseSharedShmP<EVP_PatSubrRefTable> EVP_PatSubrRefTablePtr;
//------------------------------
class EVP_PinAliasMapSupportData;
typedef BaseSharedShmP<EVP_PinAliasMapSupportData> EVP_PinAliasMapSupportDataPtr;
//------------------------------
class EVP_PinSupportData;
typedef BaseSharedShmP<EVP_PinSupportData> EVP_PinSupportDataPtr;
//-----------------------------------
// New typedefs for UTL_UTest and its related classes
class UTL_UTest;
typedef BaseSymbolShmP<UTL_UTest> UTL_UTestPtr;
class UUT_Block;
typedef BaseSharedShmP<UUT_Block> UUT_BlockPtr;
class UTL_ToolCellInfo;
typedef BaseSharedShmP<UTL_ToolCellInfo> UTL_ToolCellInfoPtr;

// New typedefs for UTL mid classes
class UTL_MidParam;
typedef BaseSharedShmP<UTL_MidParam> UTL_MidParamPtr;
class UTL_BaseMid;
typedef BaseSymbolShmP<UTL_BaseMid> UTL_BaseMidPtr;
class UTL_TMFamily;
typedef BaseSymbolShmP<UTL_TMFamily> UTL_TMFamilyPtr;
class UTL_DatalogMethod;
typedef BaseSymbolShmP<UTL_DatalogMethod> UTL_DatalogMethodPtr;
class UTL_FuncDescriptor;
typedef BaseSymbolShmP<UTL_FuncDescriptor> UTL_FuncDescriptorPtr;
class UTL_TMBaseExec;
typedef BaseSharedShmP<UTL_TMBaseExec> UTL_TMBaseExecPtr;
class UTL_FuncCallExec;
typedef BaseSharedShmP<UTL_FuncCallExec> UTL_FuncCallExecPtr;
class UTL_ResultsProcessingExec;
typedef BaseSharedShmP<UTL_ResultsProcessingExec> UTL_ResultsProcessingExecPtr;
class UUT_ParamDisplayIf;
typedef BaseSharedShmP<UUT_ParamDisplayIf> UUT_ParamDisplayIfPtr;
class UTL_BreakpointSet;
typedef BaseSharedShmP<UTL_BreakpointSet> UTL_BreakpointSetPtr;
class UTL_BreakpointCore;
typedef BaseSharedShmP<UTL_BreakpointCore> UTL_BreakpointCorePtr;


// New typedefs for UTL translator and related classes.
class UTL_BaseTranslator;
typedef BaseSharedShmP<UTL_BaseTranslator> UTL_BaseTranslatorPtr;

class UTL_PatternLV;
typedef BaseSharedShmP<UTL_PatternLV> UTL_PatternLVPtr;

namespace UDS
{
    class UTL_UDSGlobalTaskList;
    typedef BaseSharedShmP<UTL_UDSGlobalTaskList> UTL_UDSGlobalTaskListPtr;

    class UTL_UDSGlobalOptions;
    typedef BaseSharedShmP<UTL_UDSGlobalOptions> UTL_UDSGlobalOptionsPtr;
}

class UTL_UTestBlockClipboard;
typedef BaseSharedShmP<UTL_UTestBlockClipboard> UTL_UTestBlockClipboardPtr;

class UTL_SerMapClipboard;
typedef BaseSharedShmP<UTL_SerMapClipboard> UTL_SerMapClipboardPtr;


class UTL_PlotDefaults;
typedef BaseSharedShmP<UTL_PlotDefaults> UTL_PlotDefaultsPtr;

// tasatrya, SPR151526
struct ConfigVariable;
typedef BaseSharedShmP<ConfigVariable> ConfigVariablePtr;

class ConfigVarsSections;
typedef BaseSharedShmP<ConfigVarsSections> ConfigVarsSectionsPtr;



