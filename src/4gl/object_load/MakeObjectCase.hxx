//
//   FILE :  MakeObjectCase.hxx
//   DATE :  Wed Jun 11 03:53:47 +08 2025
//   INPUT:  ev_type.info 
//   NOTES:  This file is generated from ./GenerateSourceFiles script in
//           /vobs/src/4gl/object_load.  Changes needed here should be
//           made to the corresponding info file.
//

BaseSymbol* ObjectProcess::ObjectCreation( const char* the_names,
                                           ev_type     the_type )
{
   switch( the_type )
   {
      case EV_LOADBOARD:
         return( new( BASE_SHMINFO ) Loadboard(( char* )the_names ));


      case EV_PIN_GROUP:
         return( new( BASE_SHMINFO ) EVO_PinGroup(( char* )the_names ));


      case EV_LEVELS:
         return( new( BASE_SHMINFO ) Levels(( char* )the_names ));


      case EV_SPEC:
         return( new( BASE_SHMINFO ) EVO_Spec(( char* )the_names ));


      case EV_FLOW: return NULL; // Requesting a comment


      case EV_PARAM:
         return( new( BASE_SHMINFO ) EVO_Parameter(( char* )the_names ));


      case EV_PIN_TYPE:
         return( new( BASE_SHMINFO ) EVO_PinType(( char* )the_names ));


      case EV_TEST_OPTIONS:
         return( new( BASE_SHMINFO ) EVO_Option(( char* )the_names ));


      case EV_PLOT:
         return( new( BASE_SHMINFO ) EVO_Plot(( char* )the_names ));


      case EV_MASK:
         return( new( BASE_SHMINFO ) EVO_Mask(( char* )the_names ));


      case EV_TRIGGER:
         return( new( BASE_SHMINFO ) EVO_Trigger(( char* )the_names ));


      case EV_AXIS:
         return( new( BASE_SHMINFO ) EVO_Axis(( char* )the_names ));


      case EV_WFCAPTURE:
         return( new( BASE_SHMINFO ) EVW_WFCapture(( char* )the_names ));


      case EV_ZIPPER: return NULL; // Requesting a comment


      case EV_HARDWARE:
         return( new( BASE_SHMINFO ) EVO_Hardware(( char* )the_names ));


      case EV_SIGNAL_HEADER:
         return( new( BASE_SHMINFO ) EVO_SignalHeader(( char* )the_names ));


      case EV_EXTINTF:
         return( new( BASE_SHMINFO ) EVO_ExtIntf(( char* )the_names ));


      case EV_WAFER_DESCRIPTOR:
         return( new( BASE_SHMINFO ) EVO_WaferDescriptor(( char* )the_names ));


      case EV_NEW_FLOW:
         return( new( BASE_SHMINFO ) EVO_Flow(( char* )the_names ));


      case EV_BIN:
         return( new( BASE_SHMINFO ) EVO_Bin(( char* )the_names ));


      case EV_PIN_STATE:
         return( new( BASE_SHMINFO ) EVO_PinState(( char* )the_names ));


      case EV_BIN_MAP:
         return( new( BASE_SHMINFO ) EVO_BinMap(( char* )the_names ));


      case EV_SUSPEND:
         return( new( BASE_SHMINFO ) EVO_SuspendState(( char* )the_names ));


      case EV_MARGIN:
         return( new( BASE_SHMINFO ) UNO_Margin(( char* )the_names ));


      case EV_EXPR_CONTEXT:
         return( new( BASE_SHMINFO ) EVO_ExprContext(( char* )the_names ));


      case EV_CALIBRATION:
         return( new( BASE_SHMINFO ) EVO_Calibration(( char* )the_names ));


      case EV_MEMORY_DESCRIPTOR:
         return( new( BASE_SHMINFO ) EV_MemoryDescriptor(( char* )the_names ));


      case EV_MEMORY_BITMAP:
         return( new( BASE_SHMINFO ) EV_BitMapContainer(( char* )the_names ));


      case EV_CONNECTION_SETUP:
         return( new( BASE_SHMINFO ) EVO_SetupConnection(( char* )the_names ));


      case EV_ETEST:
         return( new( BASE_SHMINFO ) EVO_ETest(( char* )the_names ));


      case EV_PATTERN_DEBUG:
         return( new( BASE_SHMINFO ) EVO_PatternDebug(( char* )the_names ));


      case EV_MSD_OBJ:
         return( new( BASE_SHMINFO ) EVO_MSD(( char* )the_names ));


      case EV_GDT:
         return( new( BASE_SHMINFO ) EVO_GDT(( char* )the_names ));


      case EV_CTEST:
         return( new( BASE_SHMINFO ) EVO_CTest(( char* )the_names ));


      case EV_PAT_SETUP:
         return( new( BASE_SHMINFO ) EVO_PatSetup(( char* )the_names ));


      case EV_TIMESET:
         return( new( BASE_SHMINFO ) EVO_TimeSet(( char* )the_names ));


      case EV_WAVEFORM_FORMAT:
         return( new( BASE_SHMINFO ) EVO_WaveformFormat(( char* )the_names ));


      case EV_ALIAS_MAP:
         return( new( BASE_SHMINFO ) UNO_AliasMap(( char* )the_names ));


      case EV_SYNC_REFERENCE:
         return( new( BASE_SHMINFO ) EVO_SyncReference(( char* )the_names ));


      case EV_UTEST:
         return( new( BASE_SHMINFO ) UTL_UTest(( char* )the_names ));


      case EV_FUNCTION_CALL:
         return( new( BASE_SHMINFO ) UTL_FunctionCall(( char* )the_names ));


      case EV_BREAKPOINT:
         return( new( BASE_SHMINFO ) UTL_Breakpoint(( char* )the_names ));


      case EV_LIMIT_TABLE:
         return( new( BASE_SHMINFO ) UTL_LimitTable(( char* )the_names ));


      case EV_UWAVEFORM_TABLE:
         return( new( BASE_SHMINFO ) UNO_WaveformTable(( char* )the_names ));


      case EV_FORMAT_SET:
         return( new( BASE_SHMINFO ) UNO_FormatSet(( char* )the_names ));


      case EV_IMM_MODE:
         return( new( BASE_SHMINFO ) UTL_ImmediateMode(( char* )the_names ));


      case EV_SHMOO:
         return( new( BASE_SHMINFO ) UNO_Shmoo(( char* )the_names ));


      case EV_DEVICE_SETUP:
         return( new( BASE_SHMINFO ) UNO_DeviceSetup(( char* )the_names ));


   } // switch

   return NULL;
} // ObjectProcessor::ObjectCreation */

//------------------------------------------------------------------------------
BaseSymbol* ObjectProcess::MakingObject( const char*    the_names,
                                         int            the_num_names,
                                         ev_type        the_type,
                                         HP_ObjectNode* the_node,
                                         int            the_remake )
{
   TR_DEBUG5( EXTERNAL_REF, BIT_8, 0, "MakingObject( Name<%s>, "
              "Num<%d>, Type<%s>, Node<%x>, Remake<%d> )", 
              EV_NS( the_names ), the_num_names, 
              EV_NS( ev_GetTypeStr( the_type )), the_node, the_remake );

   switch( the_type )
   {
      case EV_PATTERN_GROUP:
         return MakingSpecialObject( the_names, the_num_names,
                                     the_type, the_node, the_remake );


      case EV_TEST_PROG:
         return MakingSpecialObject( the_names, the_num_names,
                                     the_type, the_node, the_remake );


      case EV_TI_PATTERN:
         return MakingSpecialObject( the_names, the_num_names,
                                     the_type, the_node, the_remake );


      case EV_WAVEFORM_TABLE:
         return MakingSpecialObject( the_names, the_num_names,
                                     the_type, the_node, the_remake );


      case EV_SHARED_SUBFLOW:
         return MakingSpecialObject( the_names, the_num_names,
                                     the_type, the_node, the_remake );


      case EV_EXTERNAL_REF:
         return MakingSpecialObject( the_names, the_num_names,
                                     the_type, the_node, the_remake );


      case EV_APPL_LIB:
         return MakingSpecialObject( the_names, the_num_names,
                                     the_type, the_node, the_remake );


      case EV_TESTGROUP:
         return MakingSpecialObject( the_names, the_num_names,
                                     the_type, the_node, the_remake );


      case EV_CTESTGROUP:
         return MakingSpecialObject( the_names, the_num_names,
                                     the_type, the_node, the_remake );


   } // switch

   return ObjectCreation( the_names, the_type );
} // ObjectProcessor::MakingObject */
//--------------------------------------------------------------------
boolean ObjectProcess::NotAllowToOverlay( BaseSymbol* the_object ) const
{
   if( the_object == NULL ) return FALSE;

   ev_type atype = the_object->GetType();
   if( atype == EV_NOTHING )
      atype = (( EVO_NullSymbol* )the_object )->GetOldType();
   const char* stype = ev_GetTypeStr( atype );

   switch( atype )
   {
      case EV_PATTERN_GROUP:
         tr_error_handler( ERR_CONTINUE, EV_OBJLOAD, TR,
                           "OBJECT_OVERLAY_DISALLOW", 0, __FILE__,
                           __LINE__, EV_NS( stype ),
                           EV_NS( the_object->GetName() ),
                           EV_NS( stype ));
         return TRUE;
   } // switch

   return FALSE;
} // ObjectProcess::NotAllowToOverlay */
