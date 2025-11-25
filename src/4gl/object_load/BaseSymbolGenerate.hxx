//
//   FILE :  BaseSymbolGenerate.hxx
//   DATE :  Wed Jun 11 03:53:47 +08 2025
//   INPUT:  ev_type.info 
//   NOTES:  This file is generated from ./GenerateSourceFiles script in
//           /vobs/src/4gl/object_load.  Changes needed here should be
//           made to the corresponding info file.
//
// PURPOSE: Append this if and only if it it top levels.
boolean part_of_eva_list( ev_type the_type )
{
   switch( the_type )
   {
      case EV_RESERVED_WORD:
      case EV_MID_TEST_METHOD:
      case EV_PIN:
      case EV_ICON:
      case EV_LOG:
      case EV_PAT_SEQ:
      case EV_THREAD:
      case EV_SEARCH:
      case EV_MID_USER_FUNC:
      case EV_MID_DLOG_FORMAT:
      case EV_MID_EXT_INTF:
      case EV_NULL_SYMBOL:
      case EV_PATTERN_LV:
      case EV_WFC_TABLE:
      case EV_SUBFLOW:
      case EV_FLOWNODE:
      case EV_SHARED_FLOWNODE:
      case EV_EXPR_OBJECT:
      case EV_MID_TM_FAMILY:
      case EV_MID_FUNC_DESCRIPTOR:
      case EV_MID_DATALOG_METHOD:
      case EV_UTEST_BLOCK:
      case EV_UTEST_RESULTS_PROCESSING:
      case EV_TEST_PROG:
         return FALSE;
   } // switch

   return TRUE;
} // part_of_eva_list */

//--------------------------------------------------------------------
// PURPOSE: constructs and returns an enVision object type base on the
//          given type
// NOTE:    needs updates for the STAGE BUILD and PWT project
//          currently under development 11/30/93
BaseSymbol* BaseSymbol::New( ev_type the_type,
                             const ev_ShmDebugInfo& the_info )
{
   EV_ASSERT1((( EV_BEGIN_TYPES < the_type ) &&
               ( the_type < EV_END_TYPES )),
              "Requested type(%s) is not within EV_BEGIN_TYPES "
              "and EV_END_TYPES.", EV_NS( ev_GetTypeStr( the_type )));

   switch( the_type )
   {
      case EV_LOADBOARD:
         return( new( the_info ) Loadboard );


      case EV_PIN_GROUP:
         return( new( the_info ) EVO_PinGroup );


      case EV_LEVELS:
         return( new( the_info ) Levels );


      case EV_SPEC:
         return( new( the_info ) EVO_Spec );


      case EV_PARAM:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_PIN_TYPE:
         return( new( the_info ) EVO_PinType );


      case EV_TEST_OPTIONS:
         return( new( the_info ) EVO_Option );


      case EV_PLOT:
         return( new( the_info ) EVO_Plot );


      case EV_RESERVED_WORD:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_MID_TEST_METHOD:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_MASK:
         return( new( the_info ) EVO_Mask );


      case EV_TRIGGER:
         return( new( the_info ) EVO_Trigger );


      case EV_PIN:
         return( new( the_info ) EVO_Pin );


      case EV_ICON:
         return special_handling( the_type, the_info );


      case EV_LOG:
         return( new( the_info ) EVO_Log );


      case EV_PAT_SEQ:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_TEST_PROG:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_AXIS:
         return( new( the_info ) EVO_Axis );


      case EV_THREAD:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_ZIPPER:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_HARDWARE:
         return( new( the_info ) EVO_Hardware );


      case EV_SEARCH:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_MID_USER_FUNC:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_MID_DLOG_FORMAT:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_MID_EXT_INTF:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_NULL_SYMBOL:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_TI_PATTERN:
         return( new( the_info ) EVO_TIPattern );


      case EV_PATTERN_LV:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_WAVEFORM_TABLE:
         return( new( the_info ) EVO_WFTable );


      case EV_MICRO_FLOW:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_SIGNAL_HEADER:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_EXTINTF:
         return( new( the_info ) EVO_ExtIntf );


      case EV_WAFER_DESCRIPTOR:
         return( new( the_info ) EVO_WaferDescriptor );


      case EV_NEW_FLOW:
         return( new( the_info ) EVO_Flow );


      case EV_SUBFLOW:
         return( new( the_info ) EVO_SubFlow );


      case EV_SHARED_SUBFLOW:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_FLOWNODE:
         return( new( the_info ) EVO_FlowNode );


      case EV_SHARED_FLOWNODE:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_BIN:
         return( new( the_info ) EVO_Bin );


      case EV_PIN_STATE:
         return( new( the_info ) EVO_PinState );


      case EV_CALIBRATION:
         return( new( the_info ) EVO_Calibration );


      case EV_MEMORY_DESCRIPTOR:
         return( new( the_info ) EV_MemoryDescriptor );


      case EV_MEMORY_BITMAP:
         return( new( the_info ) EV_BitMapContainer );


      case EV_CONNECTION_SETUP:
         return( new( the_info ) EVO_SetupConnection );


      case EV_EXPR_OBJECT:
         return( new( the_info ) EVO_ExprObject );


      case EV_EXTERNAL_REF:
         return( new( the_info ) EVO_ExternalRef );


      case EV_PATTERN_MAP:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_ETEST:
         return( new( the_info ) EVO_ETest );


      case EV_PATTERN_DEBUG:
         return( new( the_info ) EVO_PatternDebug );


      case EV_MSD_OBJ:
         return( new( the_info ) EVO_MSD );


      case EV_GDT:
         return( new( the_info ) EVO_GDT );


      case EV_CTEST:
         return( new( the_info ) EVO_CTest );


      case EV_PAT_SETUP:
         return( new( the_info ) EVO_PatSetup );


      case EV_TIMESET:
         return( new( the_info ) EVO_TimeSet );


      case EV_WAVEFORM_FORMAT:
         return( new( the_info ) EVO_WaveformFormat );


      case EV_ALIAS_MAP:
         return( new( the_info ) UNO_AliasMap );


      case EV_SYNC_REFERENCE:
         return( new( the_info ) EVO_SyncReference );


      case EV_UTEST:
         return( new( the_info ) UTL_UTest );


      case EV_MID_TM_FAMILY:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_MID_FUNC_DESCRIPTOR:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_MID_DATALOG_METHOD:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_FUNCTION_CALL:
         return( new( the_info ) UTL_FunctionCall );


      case EV_APPL_LIB:
         return( new( the_info ) UTL_ApplicationLibrary );


      case EV_BREAKPOINT:
         return( new( the_info ) UTL_Breakpoint );


      case EV_LIMIT_TABLE:
         return( new( the_info ) UTL_LimitTable );


      case EV_LIMIT_STRUCT:
         return( new( the_info ) UTL_LimitStructBaseSymbol );


      case EV_SERMAP:
         return( new( the_info ) UTL_SerMapBaseSymbol );


      case EV_TESTGROUP:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_CTESTGROUP:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_UWAVEFORM_TABLE:
         return( new( the_info ) UNO_WaveformTable );


      case EV_FORMAT_SET:
         return( new( the_info ) UNO_FormatSet );


      case EV_IMM_MODE:
         return( new( the_info ) UTL_ImmediateMode );


      case EV_SHMOO:
         return( new( the_info ) UNO_Shmoo );


      case EV_DEVICE_SETUP:
         return( new( the_info ) UNO_DeviceSetup );


      case EV_UTEST_BLOCK:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      case EV_UTEST_RESULTS_PROCESSING:
         tr_error_handler( EVERROR, SYMBOL_TABLE, ERR_TR,
                           "INVALID_NEWOBJ_TYPE", 0, __FILE__,
                           __LINE__, EV_NS( ev_GetTypeStr( the_type )));
         break;


      default:
         EV_ASSERT1( FALSE, "BaseSymbol::New table was not updated"
                     "for %s", EV_NS( ev_GetTypeStr( the_type )));
         break;
   } // switch

   return NULL;
} // BaseSymbol::New */

//--------------------------------------------------------------------

extern char _ZTV13BaseStatusObj;
extern char _ZTV10BaseSymbol;
extern char _ZTV9Loadboard;
extern char _ZTV12EVO_PinGroup;
extern char _ZTV6Levels;
extern char _ZTV16EVP_PatternGroup;
extern char _ZTV8EVO_Spec;
extern char _ZTV13EVO_Parameter;
extern char _ZTV11EVO_PinType;
extern char _ZTV10EVO_Option;
extern char _ZTV8EVO_Plot;
extern char _ZTV12ReservedWord;
extern char _ZTV9EVO_TMMid;
extern char _ZTV8EVO_Mask;
extern char _ZTV11EVO_Trigger;
extern char _ZTV7EVO_Pin;
extern char _ZTV7EVO_Log;
extern char _ZTV16EVO_TestProgData;
extern char _ZTV8EVO_Axis;
extern char _ZTV13EVW_WFCapture;
extern char _ZTV12EVO_Hardware;
extern char _ZTV10EVO_Search;
extern char _ZTV9EVO_UFMid;
extern char _ZTV9EVO_DLMid;
extern char _ZTV14EVO_ExtIntfMid;
extern char _ZTV14EVO_NullSymbol;
extern char _ZTV13EVO_TIPattern;
extern char _ZTV9PatternLV;
extern char _ZTV11EVO_WFTable;
extern char _ZTV16EVO_SignalHeader;
extern char _ZTV13EVW_WFDataLog;
extern char _ZTV11EVO_ExtIntf;
extern char _ZTV19EVO_WaferDescriptor;
extern char _ZTV8EVO_Flow;
extern char _ZTV11EVO_SubFlow;
extern char _ZTV17EVO_SharedSubFlow;
extern char _ZTV12EVO_FlowNode;
extern char _ZTV18EVO_SharedFlowNode;
extern char _ZTV7EVO_Bin;
extern char _ZTV12EVO_PinState;
extern char _ZTV10EVO_BinMap;
extern char _ZTV16EVO_SuspendState;
extern char _ZTV10UNO_Margin;
extern char _ZTV15EVO_ExprContext;
extern char _ZTV15EVO_Calibration;
extern char _ZTV19EV_MemoryDescriptor;
extern char _ZTV18EV_BitMapContainer;
extern char _ZTV19EVO_SetupConnection;
extern char _ZTV14EVO_ExprObject;
extern char _ZTV15EVO_ExternalRef;
extern char _ZTV14EVO_PatternMap;
extern char _ZTV9EVO_ETest;
extern char _ZTV16EVO_PatternDebug;
extern char _ZTV7EVO_MSD;
extern char _ZTV7EVO_GDT;
extern char _ZTV9EVO_CTest;
extern char _ZTV12EVO_PatSetup;
extern char _ZTV11EVO_TimeSet;
extern char _ZTV18EVO_WaveformFormat;
extern char _ZTV12UNO_AliasMap;
extern char _ZTV17EVO_SyncReference;
extern char _ZTV9UTL_UTest;
extern char _ZTV12UTL_TMFamily;
extern char _ZTV18UTL_FuncDescriptor;
extern char _ZTV17UTL_DatalogMethod;
extern char _ZTV16UTL_FunctionCall;
extern char _ZTV22UTL_ApplicationLibrary;
extern char _ZTV14UTL_Breakpoint;
extern char _ZTV14UTL_LimitTable;
extern char _ZTV25UTL_LimitStructBaseSymbol;
extern char _ZTV20UTL_SerMapBaseSymbol;
extern char _ZTV13UNO_TestGroup;
extern char _ZTV14UNO_CTestGroup;
extern char _ZTV17UNO_WaveformTable;
extern char _ZTV13UNO_FormatSet;
extern char _ZTV17UTL_ImmediateMode;
extern char _ZTV9UNO_Shmoo;
extern char _ZTV15UNO_DeviceSetup;
extern char _ZTV9UUT_Block;
extern char _ZTV21UUT_ResultsProcessing;


//--------------------------------------------------------------------
//	  For that BaseStatusObj_DerivedVtbls table
//

#ifdef __x86_64__
enum { VTABLE_OFFSET_VALUE = 16 };
#else
enum { VTABLE_OFFSET_VALUE = 8 };
#endif

static void *( BaseStatusObj_DerivedVtbls[] ) = {
   (((char*)&_ZTV9Loadboard) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_LOADBOARD
   (((char*)&_ZTV12EVO_PinGroup) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_PIN_GROUP
   (((char*)&_ZTV6Levels) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_LEVELS
   (((char*)&_ZTV16EVP_PatternGroup) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_PATTERN_GROUP
   (((char*)&_ZTV8EVO_Spec) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_SPEC
   NULL,                                     // EV_FLOW
   (((char*)&_ZTV13EVO_Parameter) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_PARAM
   (((char*)&_ZTV11EVO_PinType) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_PIN_TYPE
   (((char*)&_ZTV10EVO_Option) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_TEST_OPTIONS
   (((char*)&_ZTV8EVO_Plot) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_PLOT
   (((char*)&_ZTV12ReservedWord) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_RESERVED_WORD
   (((char*)&_ZTV9EVO_TMMid) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_MID_TEST_METHOD
   (((char*)&_ZTV8EVO_Mask) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_MASK
   (((char*)&_ZTV11EVO_Trigger) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_TRIGGER
   (((char*)&_ZTV7EVO_Pin) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_PIN
   (((char*)&_ZTV10BaseSymbol) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_ICON
   (((char*)&_ZTV7EVO_Log) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_LOG
   NULL,                                     // EV_PAT_SEQ
   (((char*)&_ZTV16EVO_TestProgData) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_TEST_PROG
   (((char*)&_ZTV8EVO_Axis) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_AXIS
   (((char*)&_ZTV13EVW_WFCapture) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_WFCAPTURE
   NULL,                                     // EV_THREAD
   NULL,                                     // EV_ZIPPER
   (((char*)&_ZTV12EVO_Hardware) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_HARDWARE
   (((char*)&_ZTV10EVO_Search) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_SEARCH
   (((char*)&_ZTV9EVO_UFMid) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_MID_USER_FUNC
   (((char*)&_ZTV9EVO_DLMid) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_MID_DLOG_FORMAT
   (((char*)&_ZTV14EVO_ExtIntfMid) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_MID_EXT_INTF
   (((char*)&_ZTV14EVO_NullSymbol) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_NULL_SYMBOL
   (((char*)&_ZTV13EVO_TIPattern) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_TI_PATTERN
   (((char*)&_ZTV9PatternLV) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_PATTERN_LV
   (((char*)&_ZTV11EVO_WFTable) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_WAVEFORM_TABLE
   NULL,                                     // EV_MICRO_FLOW
   (((char*)&_ZTV16EVO_SignalHeader) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_SIGNAL_HEADER
   (((char*)&_ZTV13EVW_WFDataLog) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_WFC_TABLE
   (((char*)&_ZTV11EVO_ExtIntf) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_EXTINTF
   (((char*)&_ZTV19EVO_WaferDescriptor) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_WAFER_DESCRIPTOR
   (((char*)&_ZTV8EVO_Flow) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_NEW_FLOW
   (((char*)&_ZTV11EVO_SubFlow) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_SUBFLOW
   (((char*)&_ZTV17EVO_SharedSubFlow) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_SHARED_SUBFLOW
   (((char*)&_ZTV12EVO_FlowNode) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_FLOWNODE
   (((char*)&_ZTV18EVO_SharedFlowNode) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_SHARED_FLOWNODE
   (((char*)&_ZTV7EVO_Bin) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_BIN
   (((char*)&_ZTV12EVO_PinState) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_PIN_STATE
   (((char*)&_ZTV10EVO_BinMap) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_BIN_MAP
   (((char*)&_ZTV16EVO_SuspendState) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_SUSPEND
   (((char*)&_ZTV10UNO_Margin) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_MARGIN
   (((char*)&_ZTV15EVO_ExprContext) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_EXPR_CONTEXT
   (((char*)&_ZTV15EVO_Calibration) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_CALIBRATION
   (((char*)&_ZTV19EV_MemoryDescriptor) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_MEMORY_DESCRIPTOR
   (((char*)&_ZTV18EV_BitMapContainer) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_MEMORY_BITMAP
   (((char*)&_ZTV19EVO_SetupConnection) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_CONNECTION_SETUP
   (((char*)&_ZTV14EVO_ExprObject) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_EXPR_OBJECT
   (((char*)&_ZTV15EVO_ExternalRef) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_EXTERNAL_REF
   (((char*)&_ZTV14EVO_PatternMap) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_PATTERN_MAP
   (((char*)&_ZTV9EVO_ETest) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_ETEST
   (((char*)&_ZTV16EVO_PatternDebug) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_PATTERN_DEBUG
   (((char*)&_ZTV7EVO_MSD) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_MSD_OBJ
   (((char*)&_ZTV7EVO_GDT) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_GDT
   (((char*)&_ZTV9EVO_CTest) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_CTEST
   (((char*)&_ZTV12EVO_PatSetup) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_PAT_SETUP
   (((char*)&_ZTV11EVO_TimeSet) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_TIMESET
   (((char*)&_ZTV18EVO_WaveformFormat) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_WAVEFORM_FORMAT
   (((char*)&_ZTV12UNO_AliasMap) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_ALIAS_MAP
   (((char*)&_ZTV17EVO_SyncReference) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_SYNC_REFERENCE
   (((char*)&_ZTV9UTL_UTest) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_UTEST
   (((char*)&_ZTV12UTL_TMFamily) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_MID_TM_FAMILY
   (((char*)&_ZTV18UTL_FuncDescriptor) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_MID_FUNC_DESCRIPTOR
   (((char*)&_ZTV17UTL_DatalogMethod) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_MID_DATALOG_METHOD
   (((char*)&_ZTV16UTL_FunctionCall) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_FUNCTION_CALL
   (((char*)&_ZTV22UTL_ApplicationLibrary) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_APPL_LIB
   (((char*)&_ZTV14UTL_Breakpoint) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_BREAKPOINT
   (((char*)&_ZTV14UTL_LimitTable) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_LIMIT_TABLE
   (((char*)&_ZTV25UTL_LimitStructBaseSymbol) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_LIMIT_STRUCT
   (((char*)&_ZTV20UTL_SerMapBaseSymbol) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_SERMAP
   (((char*)&_ZTV13UNO_TestGroup) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_TESTGROUP
   (((char*)&_ZTV14UNO_CTestGroup) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_CTESTGROUP
   (((char*)&_ZTV17UNO_WaveformTable) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_UWAVEFORM_TABLE
   (((char*)&_ZTV13UNO_FormatSet) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_FORMAT_SET
   (((char*)&_ZTV17UTL_ImmediateMode) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_IMM_MODE
   (((char*)&_ZTV9UNO_Shmoo) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_SHMOO
   (((char*)&_ZTV15UNO_DeviceSetup) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_DEVICE_SETUP
   (((char*)&_ZTV9UUT_Block) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_UTEST_BLOCK
   (((char*)&_ZTV21UUT_ResultsProcessing) + static_cast<int>(VTABLE_OFFSET_VALUE) ), // EV_UTEST_RESULTS_PROCESSING
   NULL,                                     // EV_END_TYPES
}; // BaseStatusObj_DerivedVtbls[] */

