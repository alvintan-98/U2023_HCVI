#pragma once

#include <pointer_typedefs.hxx>

//-----------------------------------------------------------------------------------
//  Forward Class Declarations
//  Most of the forward declarations needed here are in pointer_typedefs.hxx
//  where they were auto-generated for all classes in the BaseSharedObject
//  class hierarchy. Here's the rest of what we need for the typedefs in this file.
//-----------------------------------------------------------------------------------

class BoardAllocator;
class ev_VSegmentInfo;
class EVP_PSLData;
class EVW_AliasMap;
class UNO_AliasMap;
class UNO_WaveformFormat;
class UNO_FormatSet;
class EVW_VidGroup;
class EVw_HFMPinSet;
class EVw_HFMExecSet;
// class EVw_MasterPinException;
class EVW_VidGroupData;
class evs_digital_send_data;
class evs_digital_send_cache;
class OverlapSymbols;
class EV_SyncRefResolveDatabase;
class UTL_UserDefinedUnit;

struct ConfigVariable;
class ConfigVarsSections;

//-----------------------------------------------------------------------------------
//  BaseSharedObject typedefs need to be protected from STAND_ALONE phases
//-----------------------------------------------------------------------------------

class BaseSharedObject;
typedef Shm1D<BaseSharedObject> BaseSharedObjectArray;
typedef ShmP<BaseSharedObjectArray> BaseSharedObjectArrayPtr;
typedef BaseSharedShm1D<ShmStringArray> EV_ShmStringSimple2DArray;

#if !defined(STAND_ALONE)
typedef ShmP<BaseSharedObject> BaseSharedObjectPtr;
typedef Shm2D<BaseSharedObject> BaseSharedObject2DArray;
#endif




//-----------------------------------------------------------------------------------
//  IntArray references need to be defined only for exec and ev phases
//-----------------------------------------------------------------------------------

#if defined(PHASE_EV_LIB) || defined(PHASE_EXEC_LIB) || defined(PHASE_EV_COM) || defined(PHASE_EV_TOOLS) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM) || defined(PHASE_ART) || defined(PHASE_TPA)

typedef BaseSharedShmP<IntArray> IntArrayPtr;
typedef BaseSharedShm1D<IntArray> IntArrayList;
typedef Shm1D<IntArrayPtr> IntArrayPtrArray;

#endif


//-----------------------------------------------------------------------------------
//  Shm1D
//-----------------------------------------------------------------------------------

typedef Shm1D<BoardAllocator> BoardAllocatorArray;
typedef Shm1D<ev_HwCellList> ev_HwCellListArray;
typedef Shm1D<evs_digital_send_cache> evs_digital_send_cacheArray;
typedef Shm1D<evs_digital_send_data> evs_digital_send_dataArray;
typedef Shm1D<ev_ExprEnum> ExprEnumArray;
typedef Shm1D<OverlapSymbols> OverlapSymbolsArray;

//-----------------------------------------------------------------------------------
//  BaseSharedShm1D
//-----------------------------------------------------------------------------------

typedef BaseSharedShm1D<BaseSignalHeaderRec> BaseSignalHeaderRecArray;
typedef BaseSharedShm1D<BSOSharedString> BSOSharedStringArray;
typedef BaseSharedShm1D<Byte2dArray> Byte2dArrayList;
typedef BaseSharedShm1D<Connection> ConnectionArray;
typedef BaseSharedShm1D<ev_DataAttributes> DataAttrList;
typedef BaseSharedShm1D<DNT_MemHashTable> DNT_MemHashTableArray;
typedef BaseSharedShm1D<DNT_MemMapTable> DNT_MemMapTableArray;
typedef BaseSharedShm1D<EVW_WidCellData> EVW_WidCellDataArray;
typedef BaseSharedShm1D<ev_CalcRef> ev_CalcRefSimpleArray;
typedef BaseSharedShm1D<EV_ConfigInfo> EV_ConfigInfoArray;
typedef BaseSharedShm1D<ev_DataArray> ev_DataArrayList;
typedef BaseSharedShm1D<ev_DataBlock> ev_DataBlockArray;
typedef BaseSharedShm1D<ev_DPROConfig> ev_DPROConfigArray;
typedef BaseSharedShm1D<ev_DSPCalcSetup> ev_DSPCalcSetupArray;
typedef BaseSharedShm1D<ev_ExprSaveData> ev_ExprSaveDataArray;
typedef BaseSharedShm1D<ev_ExprTableData> ev_ExprTableDataArray;
typedef BaseSharedShm1D<ev_FileBuffer> ev_FileBufferSimpleArray;
typedef BaseSharedShm1D<EV_IdTransitTbl> EV_IdTransitTblArray;
typedef BaseSharedShm1D<EV_LogComposite> EV_LogCompositeArray;
typedef BaseSharedShm1D<EV_Mcl> EV_MclArray;
typedef BaseSharedShm1D<EV_PatternLabelData> EV_PatternLabelDataArray;
typedef BaseSharedShm1D<EV_PinGroupData> EV_PinGroupDataArray;
typedef BaseSharedShm1D<EV_SegmentObj> EV_SegmentObjArray;
typedef BaseSharedShm1D<ev_SpecPair> ev_SpecPairSimpleArray;
typedef BaseSharedShm1D<EV_TAMidParam> EV_TAMidParamArray; 
typedef BaseSharedShm1D<EV_TAMP_Description> EV_TAMP_DescriptionArray;
typedef BaseSharedShm1D<EV_TestProg> EV_TestProgArray;
typedef BaseSharedShm1D<EV_TranslationEntry> EV_TranslationEntryArray;
typedef BaseSharedShm1D<EV_TriggerAction> EV_TriggerActionArray;
typedef BaseSharedShm1D<EV_TriggerSet> EV_TriggerSetArray;
typedef BaseSharedShm1D<ev_VSegmentInfo> ev_VSegmentInfoArray;
typedef BaseSharedShm1D<EV_WFTData> EV_WFTDataArray;
typedef BaseSharedShm1D<UNO_AliasMap> UNO_AliasMapArray;

#if !defined(STAND_ALONE)
// These classes are so I have something to derive EV_WFTid2dArray from
// instead of ShmptrArray. There is already a EV_WFTidArray class so I
// can't use that for the underlying 1d array. Also note that STAND_ALONE 
// defines EV_WFTidArray to an int. So I am hoping it does not use the
// 2d array at all.
class EV_WFTidArray;
typedef BaseSharedShm1D<EV_WFTidArray> EV_WFTidSimple2dArray;
#endif
typedef BaseSharedShm1D<EV_WFTidReq> EV_WFTidReqList;
typedef BaseSharedShm1D<EV_WFTidReqArray> EV_WFTReq2dList;
typedef BaseSharedShm1D<EV_WFTName> EV_WFTNameArray;
typedef BaseSharedShm1D<EV_WNIDRec> EV_WNIDRecArray;
typedef BaseSharedShm1D<EVD_DproCaptureData> EVD_DproCaptureDataArray;
typedef BaseSharedShm1D<EVD_DproDownloadName> EVD_DproDownloadNameArray;
typedef BaseSharedShm1D<EVD_DspSendPatternData> EVD_DspSendPatternDataList;
typedef BaseSharedShm1D<EVET_Block> EVET_BlockArray;
typedef BaseSharedShm1D<EVf_PerColumnSetup> EVf_PerColumnSetupArray;
typedef BaseSharedShm1D<EVf_ReferencedTestSetup> EVf_ReferencedTestSetupArray;
typedef BaseSharedShm1D<EVH_DisplayRow> EVH_DisplayRowArray;
typedef BaseSharedShm1D<EVH_Setup> EVH_SetupArray;
typedef BaseSharedShm1D<EVH_TriggerRow> EVH_TriggerRowArray;
typedef BaseSharedShm1D<evM_LookupData> evM_LookupDataArray;
typedef BaseSharedShm1D<evM_LookupDataStorage> evM_LookupDataStorageArray;
typedef BaseSharedShm1D<evm_MethodPtrRec> evm_MethodPtrRecArray;
typedef BaseSharedShm1D<EVM_PinModesRow> EVM_PinModesRowBaseArray;
typedef BaseSharedShm1D<EVM_RedundancyDef> EVM_RedundancyDefArray;
typedef BaseSharedShm1D<EVM_ScrambleTerm> EVM_ScrambleTermArray;
typedef BaseSharedShm1D<EVM_SectorDef> EVM_SectorDefArray;
typedef BaseSharedShm1D<EVMD_BusDescriptor> EVMD_BusDescriptorArray;
typedef BaseSharedShm1D<EVMD_StatesArrayPtr> EVMD_StatesArrayPtrArray;
typedef BaseSharedShm1D<EVO_CacheFile> EVO_CacheFileArray;
typedef BaseSharedShm1D<EVO_PTConstraint> EVO_PTConstraintArray;
typedef BaseSharedShm1D<EVO_SendTo> EVO_SendToArray;
typedef BaseSharedShm1D<EVO_SpecCat> EVO_SpecCatArray;
typedef BaseSharedShm1D<EVO_SpecReference> EVO_SpecReferenceArray;
typedef BaseSharedShm1D<EVO_Variance> EVO_VarianceSimpleArray;
typedef BaseSharedShm1D<EVO_ZipperRow> EVO_ZipperRowArray;
typedef BaseSharedShm1D<EVO_ZipperData> EVO_ZipperDataArray;
typedef BaseSharedShm1D<EVP_IDLookupData> EVP_IDLookupDataArray;
typedef BaseSharedShm1D<EVP_PatternExec> EVP_PatternExecArray;
typedef BaseSharedShm1D<EVP_PSLData> EVP_PSLDataArray;
typedef BaseSharedShm1D<UNO_WaveformRow> UNO_WaveformRowArray;
typedef BaseSharedShm1D<EVM_PinModesRow> EV_PinModesRowArray;
typedef BaseSharedShm1D<EV_PatternListRow> EV_PatternListRowArray;
typedef BaseSharedShm1D<EV_PatternBurstRow> EV_PatternBurstRowArray;
typedef BaseSharedShm1D<EV_PatternBurst> EV_PatternBurstArray;
typedef BaseSharedShm1D<EV_TimeSetData> EV_TimeSetDataArray;
typedef BaseSharedShm1D<EV_InstrumentRowData> EV_InstrumentRowDataArray;
typedef BaseSharedShm1D<EV_SyncTimeSetData> EV_SyncTimeSetDataArray;
typedef BaseSharedShm1D<EV_GDTCore> EV_GDTCoreArray; 
typedef BaseSharedShm1D<GDTPinId> GDTPinIdArray;
typedef BaseSharedShm1D<GDTPropertyData> GDTPropertyDataArray;  
typedef BaseSharedShm1D<GDTPropertyRef> GDTPropertyRefArray;
typedef BaseSharedShm1D<GDTOperationRef> GDTOperationRefArray;
typedef BaseSharedShm1D<GDTLinkRef> GDTLinkRefArray;
typedef BaseSharedShm1D<GDTEnumRef> GDTEnumRefArray;
typedef BaseSharedShm1D<GDTGTagRef> GDTGTagRefArray;
typedef BaseSharedShm1D<ExprFinderListEntry> ExprFinderListEntryArray;
typedef BaseSharedShm1D<ExprFinderMetaData> ExprFinderMetaDataArray;

class ExprFinderMetaObject;
typedef BaseSharedShm1D<ExprFinderMetaObject> ExprFinderMetaObjectArray;
typedef BaseSharedShm1D<evs_digital_capture_cache> evs_digital_capture_cacheArray;
typedef BaseSharedShm1D<EVSODescription> EVSODescriptionArray;
typedef BaseSharedShm1D<EVT_CompositePat> EVT_CompositePatArray;
typedef BaseSharedShm1D<EVT_TILookupItem> EVT_TILookupItemArray;
typedef BaseSharedShm1D<EVW_AliasMap> EVW_AliasMapArray;
typedef BaseSharedShm1D<EVW_VidGroup> EVW_VidGroupArray;
typedef BaseSharedShm1D<EVw_HFMPinSet> EVw_HFMPinSetArray;
typedef BaseSharedShm1D<EVw_HFMExecSet> EVw_HFMExecSetArray;
typedef BaseSharedShm1D<EVw_WFCaptureRow> EVw_WFCaptureRowBaseArray;
typedef BaseSharedShm1D<EVw_WFCaptureRowCache> EVw_WFCaptureRowCacheBaseArray;
typedef BaseSharedShm1D<EVD_HW_VectorData> EVD_HW_VectorDataArray;
typedef BaseSharedShm1D<EVW_WFCStream> EVW_WFCStreamArray;
typedef BaseSharedShm1D<Expr> ExprShallowArray;
typedef BaseSharedShm1D<ExprDisplayFormat> ExprDisplayFormatArray;
typedef BaseSharedShm1D<ExprType> ExprTypeArray;
typedef BaseSharedShm1D<FlowNodeCalibrationInfo> FlowNodeCalibrationInfoArray;
typedef BaseSharedShm1D<GenDataBlock> GenDataBlockArray;
typedef BaseSharedShm1D<LevelsColumn> LevelsColumnArray;
typedef BaseSharedShm1D<OptPeriodArray> OptPeriodArrayList;
typedef BaseSharedShm1D<PatternLabelTable> PatternLabelTableArray;
typedef BaseSharedShm1D<PatternMapRow> PatternMapRowArray;
typedef BaseSharedShm1D<PinCalibrationInfo> PinCalibrationInfoArray;
typedef BaseSharedShm1D<PinUsageArray> PinUsage2dArray;
typedef BaseSharedShm1D<SharedStringData> SharedStringSimpleArray;
typedef BaseSharedShm1D<SpreadSheetFormat> SpreadSheetFormatArray;
typedef BaseSharedShm1D<TSCCell> TSCCellRow;
typedef BaseSharedShm1D<TsCh> TsChArray;
typedef BaseSharedShm1D<UnitTypeConverter> UnitTypeConverterArray;
typedef BaseSharedShm1D<UnoptPeriodArray> UnoptPeriodArrayList;
typedef BaseSharedShm1D<VectorDataArray> VectorDataArrayList;
typedef BaseSharedShm1D<VectorOffsetData> VectorOffsetDataArray;
typedef BaseSharedShm1D<Word2dArray> Word2dArrayList;
typedef BaseSharedShm1D<Int2dArray> Int2dArrayList;
typedef BaseSharedShm1D<EVP_BasePinType> EVP_BasePinTypeArray;
typedef BaseSharedShm1D<EVP_PowerPTSetup> EVP_PowerPTSetupArray;
typedef BaseSharedShm1D<EV_Comm> EV_CommArray;  // 88214
typedef BaseSharedShm1D<EVD_SMScopeLevels> EVD_SMScopeLevelsArray;
typedef BaseSharedShm1D<EVD_WFSegmentData> EVD_WFSegmentDataArray;
typedef BaseSharedShm1D<ev_TriggerReferenceSet> ev_TriggerReferenceSetArray;
typedef BaseSharedShm1D<EV_BitFieldArray> EV_BitField2dArray;
typedef BaseSharedShm1D<ev_SegmentTriggerRefResolver> ev_SegmentTriggerRefResolverArray;
typedef BaseSharedShm1D<EVCT_Section> EVCT_SectionArray;
typedef BaseSharedShm1D<UTL_TRGroup> UTL_TRGroupArray;
typedef BaseSharedShm1D<EV_AliasWFRecArray> EV_AliasWFRec2dSimpleArray;
typedef BaseSharedShm1D<UTL_AliasWFRecArray> UTL_AliasWFRec2dSimpleArray;
typedef BaseSharedShm1D<TA_MarkerHashTable> TA_MarkerHashTableArray;
typedef BaseSharedShm1D<EV_SyncRefRow> EV_SyncRefRowArray;
typedef BaseSharedShm1D<EV_SyncResolvePage> EV_SyncResolvePageArray;
typedef BaseSharedShm1D<EV_SyncTableThreadData> EV_SyncTableThreadDataArray;
typedef BaseSharedShm1D<EV_SyncLineUsageDataGroup> EV_SyncLineUsageDataGroupArray;
typedef BaseSharedShm1D<UUT_Block> UUT_BlockArray;
typedef BaseSharedShm1D<UTL_ToolCellInfo> UTL_ToolCellInfoArray;
typedef BaseSharedShm1D<UTL_MidParam> UTL_MidParamArray;
typedef BaseSharedShm1D<UUT_ParamDisplayIf> UUT_ParamDisplayIfArray;
typedef BaseSharedShm1D<UTL_BreakpointSet> UTL_BreakpointSetArray;
typedef BaseSharedShm1D<UTL_PatternLVPtr> UTL_PatternLVPtrArray;
typedef BaseSharedShm1D<UTL_PatternLV> UTL_PatternLVArray;
typedef BaseSharedShm1D<UTL_UserDefinedUnit> UTL_UserDefinedUnitArray;
typedef BaseSharedShm1D<UTL_SerMap> UTL_SerMapArray;
typedef BaseSharedShm1D<UTL_FocusFrequencies> UTL_FocusFrequenciesArray;
typedef BaseSharedShm1D<EVW_VectorIdGroup> EVW_VectorIdGroupArray;
typedef BaseSharedShm1D<EVW_VectorIdGroupDataArray> EVW_VectorIdGroupDataArrayArray;
typedef BaseSharedShm1D<EV_HsioSubMemoryManager> EV_HsioSubMemoryManagerArray;
typedef BaseSharedShm1D<UTL_FocusFrequencies> UTL_FocusFrequenciesArray;
//-----------------------------------------------------------------------------------
//  BaseSymbolShm1D
//-----------------------------------------------------------------------------------
typedef BaseSymbolShm1D<EVO_Axis> EVO_AxisArray;
typedef BaseSymbolShm1D<EVO_Bin> EVO_BinArray;
typedef BaseSymbolShm1D<EVO_Calibration> EVO_CalibrationArray;
typedef BaseSymbolShm1D<EVO_DLMid> EVO_DLMid1d;
typedef BaseSymbolShm1D<UTL_DatalogMethod> UTL_DLMethod1D;
typedef BaseSymbolShm1D<EVO_ETest> EVO_ETestArray;
typedef BaseSymbolShm1D<EVO_FlowNode> EVO_FlowNodeShallowArray;
typedef BaseSymbolShm1D<EVO_Hardware> EVO_HardwareArray;
typedef BaseSymbolShm1D<EVO_Mask> EVO_MaskArray;
typedef BaseSymbolShm1D<EVO_Option> EVO_OptionArray;
typedef BaseSymbolShm1D<EVO_Parameter> EVO_ParameterArray;
typedef BaseSymbolShm1D<EVO_PatternMap> EVO_PatternMapArray;
typedef BaseSymbolShm1D<EVO_SharedFlowNode> EVO_SharedFlowNodeShallowArray;
typedef BaseSymbolShm1D<EVO_SharedMidParam> EVO_SharedMidParamArray;
typedef BaseSymbolShm1D<EVO_Spec> EVO_SpecArray;
typedef BaseSymbolShm1D<EVO_Test> EVO_TestArray;
typedef BaseSymbolShm1D<EVO_TIPattern> EVO_TIPatternArray;
typedef BaseSymbolShm1D<EVO_TMMid> EVO_TMMidArray;
typedef BaseSymbolShm1D<EVO_WFTable> EVO_WFTableArray;
typedef BaseSymbolShm1D<EVO_PatSetup> EVO_PatSetupArray;
typedef BaseSymbolShm1D<BaseSymbol> LevelsArray;
typedef BaseSymbolShm1D<PatHWCell> PatHWCellArray;
typedef BaseSymbolShm1D<EV_DigitalBase> EV_DigitalArray;
typedef BaseSymbolShm1D<EVO_WaveformFormat> EVO_WaveformFormatArray;
typedef BaseSymbolShm1D<UNO_WaveformFormat> UNO_WaveformFormatArray;
typedef BaseSymbolShm1D<UNO_FormatSet> UNO_FormatSetArray;
typedef BaseSymbolShm1D<UNO_WaveformTable> UNO_WaveformTableArray;
typedef BaseSymbolShm1D<EVO_SyncReference> EVO_SyncReferenceArray;
typedef BaseSharedShm1D<EV_SyncRefResolveDatabase> EV_SyncRefResolveDatabaseArray;
typedef BaseSharedShm1D<TranslationObj> TranslationObjArray;
typedef BaseSharedShm1D<WSVectorDataStorage> WSVectorDataStorageArray;

// tasatrya, SPR151526
typedef BaseSharedShm1D<ConfigVariable> ConfigVariableArray;
typedef BaseSharedShm1D<ConfigVarsSections> ConfigVarsSectionsArray;

//-----------------------------------------------------------------------------------
//  BaseStatusShm1D
//-----------------------------------------------------------------------------------
typedef BaseStatusShm1D<BaseStatusObj> BaseStatusObjArray;
typedef BaseStatusShm1D<BaseSymbol> BaseSymbolArray;
typedef BaseStatusShm1D<PatternLV> PatternLVArray;


//-----------------------------------------------------------------------------------
//  BaseTypedShm1D
//-----------------------------------------------------------------------------------
typedef BaseTypedShm1D<BaseStatusObj> BaseStatusObjArray;


//-----------------------------------------------------------------------------------
//  BaseSharedShm1dDeepCopy
//-----------------------------------------------------------------------------------


typedef BaseSharedShm1dDeepCopy<Background> BackgroundArray;
typedef BaseSharedShm1dDeepCopy<EVO_DataSpace> EVO_DataSpaceArray;
typedef BaseSharedShm1dDeepCopy<ev_InstanceExitPort> ev_InstanceExitPortArray;
typedef BaseSharedShm1dDeepCopy<ev_SharedExitPort> ev_SharedExitPortArray;
typedef BaseSharedShm1dDeepCopy<EV_TriggerRow> EV_TriggerRowArray;
typedef BaseSharedShm1dDeepCopy<EVO_ParameterMask> EVO_ParameterMaskArray;
typedef BaseSharedShm1dDeepCopy<EVO_TestSpace> EVO_TestSpaceArray;
typedef BaseSharedShm1dDeepCopy<EVO_TestSpaceExpr> EVO_TestSpaceExprArray;
typedef BaseSharedShm1dDeepCopy<EVO_ThreadData> EVO_ThreadDataArray;
typedef BaseSharedShm1dDeepCopy<Expr> ExprArray;
typedef BaseSharedShm1dDeepCopy<PackagePin> PackagePinArray;
typedef BaseSharedShm1dDeepCopy<EVD_SMSetupDef> EVD_SMSetupDefArray;
typedef BaseSharedShm1dDeepCopy<EVD_SMSetupPinDef> EVD_SMSetupPinDefArray;


//-----------------------------------------------------------------------------------
//  BaseSymbolShm1dDeepCopy and Shm1dDeepCopy2
//-----------------------------------------------------------------------------------
typedef BaseSymbolShm1dDeepCopy<EVO_SubFlow> EVO_SubFlowArray;
typedef BaseSymbolShm1dDeepCopy<EVO_Pin> PinArray;

typedef Shm1dDeepCopy2<EVO_SpecPair, EVO_ExprContext> EVO_SpecPairArray;


//-----------------------------------------------------------------------------------
//  BaseSharedShm2D
//-----------------------------------------------------------------------------------
typedef BaseSharedShm2D<EV_ConfigInfo> EV_ConfigInfo2dArray;
typedef BaseSharedShm2D<EVO_ZipperRow> EVO_ZipperRow2dArray;
typedef BaseSharedShm2D<evs_digital_capture_cache> evs_digital_capture_cache2DArray;
typedef BaseSharedShm2D<Expr> Expr2dArray;
typedef BaseSharedShm2D<TSCCell> TSCCellArray;
typedef BaseSharedShm2D<TSCCell> HWM_TSCCell2dArray;
typedef BaseSharedShm2D<EV_PinAttrSites> EV_PinAttrSitesArray;
typedef BaseSharedShm2D<evm_MethodPtrRec> evm_MethodPtrRec2dArray;
typedef BaseSharedShm2D<LVEntryRec> LVEntryRecArray;
typedef BaseSharedShm2D<TranslationObj> TranslationObj2dArray;
typedef BaseSharedShm2D<EV_SyncTableThreadData> EV_SyncTableThreadData2dArray;
typedef BaseSharedShm2D<ev_TriggerReferenceSet> ev_TriggerReferenceSet2dArray;
typedef BaseSharedShm2D<UTL_BreakpointSet> UTL_BreakpointSet2dArray;
typedef BaseSharedShm2D<EV_SyncLineUsageDataGroup> EV_SyncLineUsageDataGroup2dArray;
typedef BaseSharedShm2D<PatternLV> PatternLV2dArray;
typedef BaseSharedShm2D<ExprFinderListEntry> ExprFinderListEntry2dArray;

typedef BaseSharedShm1D<TranslationObj2dArray> TranslationObj2dArrayList;
typedef BaseSharedShm1D<LVEntryRecArray> LVEntryRecArrayList;

//-----------------------------------------------------------------------------------
//  BaseStatusShm2D
//-----------------------------------------------------------------------------------
typedef BaseStatusShm2D<BaseSymbol> BaseSymbol2dArray;

//-----------------------------------------------------------------------------------
//  BaseSymbolShm2D
//-----------------------------------------------------------------------------------
typedef BaseSharedShm2D<ev_TestIdData> ev_TestIdData2d;
//typedef BaseSymbolShm2D<EVO_Thread> EVO_Thread2dArray;
typedef BaseSymbolShm2D<EVO_TMMid> EVO_TMMid2dArray;
typedef BaseSymbolShm2D<EVO_TIPattern> EVO_TIPattern2dArray;
typedef BaseSharedShm2D<EVW_VidGroupData> EVW_VidGroupData2dArray;

