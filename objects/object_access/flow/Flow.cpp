////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  Flow.cpp
// Created: Monday January 28, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/28       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <NewFlow.hxx>
#include <RunTimeData.hxx>
#include <UTLErrorHandler.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>

// UTL namespace
namespace UTL
{
   // CONSTANT DECLARATION ****************************************************


   // GLOBAL VARIABLE DECLARATION *********************************************

   // CLASS IMPLEMENTATION ****************************************************

   Flow::Flow()
      : Object( OBJ_FLOW, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FLOW );
   }

   //--------------------------------------------------------------------------
   Flow::Flow( const Object& the_ot )
      : Object( OBJ_FLOW, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FLOW );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Flow * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Flow::Flow( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_FLOW
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_FLOW;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_FLOW,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   Flow::Flow( const Flow& the_ot )
      : Object( OBJ_FLOW, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FLOW );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Flow::Flow( const Flow& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_FLOW
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_FLOW;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_FLOW,
                                                              the_ot );
   }

    //--------------------------------------------------------------------------
    Flow::Flow(const MagicVar & ot)
        : Object(OBJ_FLOW,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_FLOW );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Flow *)&ot) -> HD);
        hd.EO.MType = ohd.EO.MType;
        hd.EO.PtrIndex = ohd.EO.PtrIndex;
        hd.EO.TypeUL = false;
    }

   //--------------------------------------------------------------------------
   Flow::Flow( const StringS& the_name )
      : Object( OBJ_FLOW, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FLOW );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   Flow::Flow( const char* the_name )
      : Object( OBJ_FLOW, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FLOW );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   Flow::~Flow()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   Flow& Flow::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Flow * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Flow::operator=( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: One of the object is local.",
                          NULL, __FILE__, __LINE__ );
         return( *this );
      }

      const bool isBasic = hd.EO.IsBasic;
      const bool typeUL  = hd.EO.TypeUL;

      // Clear the BaseSymbol pointer
      // If the assignment fails, the object should be UTL_VOID
      hd.EO.PtrIndex = 0;

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_FLOW,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_FLOW;
      return( *this );
   }

   //--------------------------------------------------------------------------
   Flow& Flow::operator=( const Flow& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Flow::operator=( const Flow& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: One of the object is local.",
                          NULL, __FILE__, __LINE__ );
         return( *this );
      }

      const bool isBasic = hd.EO.IsBasic;
      const bool typeUL  = hd.EO.TypeUL;

      // Clear the BaseSymbol pointer
      // If the assignment fails, the object should be UTL_VOID
      hd.EO.PtrIndex = 0;

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_FLOW,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_FLOW;
      return( *this );
   }

   //--------------------------------------------------------------------------
   Flow Flow::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Flow )Object::Find(( const char* )the_name, OBJ_FLOW ));
   }

   //--------------------------------------------------------------------------
   Flow Flow::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Flow )Object::Find( the_name, OBJ_FLOW ));
   }

   //--------------------------------------------------------------------------
   evo_flow_entry_point GetEntryPoint( const FlowEntryPointS& the_entry )
   {
      evo_flow_entry_point evo_entry = EVOF_NOT_ENTRY_POINT;
      switch( FLOW_ENTRY_POINT( the_entry ))
      {
         case FLOW_ON_START:         evo_entry = EVOF_ON_START; break;
         case FLOW_ON_RESTART:       evo_entry = EVOF_ON_RESTART; break;
         case FLOW_ON_INIT:          evo_entry = EVOF_ON_INIT_FLOW; break;
         case FLOW_ON_POWERDOWN:     evo_entry = EVOF_ON_POWERDOWN; break;
         case FLOW_ON_LOAD:          evo_entry = EVOF_ON_LOAD; break;
         case FLOW_ON_UNLOAD:        evo_entry = EVOF_ON_UNLOAD; break;
         case FLOW_ON_RESET:         evo_entry = EVOF_ON_RESET; break;
         case FLOW_ON_RUNTIME_ERROR: evo_entry = EVOF_ON_RUNTIME_ERROR; break;
         case FLOW_ON_BEGIN_LOT:     evo_entry = EVOF_ON_BEGIN_LOT; break;
         case FLOW_ON_END_LOT:       evo_entry = EVOF_ON_END_LOT; break;
         case FLOW_ON_AFTER_BIN:     evo_entry = EVOF_ON_AFTER_BIN; break;
         case FLOW_ON_START_WAFER:   evo_entry = EVOF_START_OF_WAFER; break;
         case FLOW_ON_END_WAFER:     evo_entry = EVOF_END_OF_WAFER; break;
         case FLOW_ON_BIN_OVERFLOW:  evo_entry = EVOF_BIN_OVERFLOW; break;
         case FLOW_ON_SUSPEND:       evo_entry = EVOF_SUSPEND; break;
         case FLOW_ON_RESUME:        evo_entry = EVOF_RESUME; break;
         case FLOW_ON_USER_CAL:      evo_entry = EVOF_USR_CAL; break;
         case FLOW_USER_1:           evo_entry = EVOF_USR_DEF_1; break;
         case FLOW_USER_2:           evo_entry = EVOF_USR_DEF_2; break;
         case FLOW_USER_3:           evo_entry = EVOF_USR_DEF_3; break;
         case FLOW_USER_4:           evo_entry = EVOF_USR_DEF_4; break;
         case FLOW_USER_5:           evo_entry = EVOF_USR_DEF_5; break;
         case FLOW_USER_6:           evo_entry = EVOF_USR_DEF_6; break;
         case FLOW_USER_7:           evo_entry = EVOF_USR_DEF_7; break;
         case FLOW_USER_8:           evo_entry = EVOF_USR_DEF_8; break;
         case FLOW_USER_9:           evo_entry = EVOF_USR_DEF_9; break;
         default:                    break;
      }
      return evo_entry;
   }
   
   //--------------------------------------------------------------------------
   SubFlow Flow::GetSubFlow( const FlowEntryPointS& the_entry ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Flow::GetSubFlow( const FlowEntryPointS& )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Flow* obj = ( EVO_Flow* )ptr;
      evo_flow_entry_point evo_entry = GetEntryPoint( the_entry );
      if( evo_entry > EVOF_NOT_ENTRY_POINT )
      {
         EVO_SubFlow* sf = obj->GetEntryPoint( evo_entry );
         if( sf )
            return SubFlow( sf->GetDisplayName() );
      }
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   void Flow::SetSubFlow( const FlowEntryPointS& the_entry,
                          const SubFlow&         the_subflow )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Flow::SetSubFlow( const FlowEntryPointS&, const SubFlow& )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      const evo_flow_entry_point evo_entry = GetEntryPoint( the_entry );
      if( evo_entry < EVOF_NOT_ENTRY_POINT )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Entry Point is not valid.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      EVO_Flow* obj = ( EVO_Flow* )ptr;

      if( !the_subflow.Valid() )
      {
         obj->PutEntryPoint( NULL, evo_entry );			// NULL object is supported as a clear
         return;
      }
      const utl_ObjHdr&  sf_hd  = utl_ObjectAccessor::instance().GetHdr(( const Object& )the_subflow );
      EVO_SubFlow* sf_ptr = (EVO_SubFlow*)utl_ObjectAccessor::instance().GetSymbol( sf_hd );
      if( sf_ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Subflow", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      obj->PutEntryPoint( sf_ptr, evo_entry );
   }

   //--------------------------------------------------------------------------
   void (*flow_walk_user_callback)() = NULL; // the user flow 

   //--------------------------------------------------------------------------
   void ObjectAccessWalkFlowFunction()
   {
      if( flow_walk_user_callback )
         (*flow_walk_user_callback)();
   }

   //--------------------------------------------------------------------------
   void SetupGenericFunctionWalkCallback( Callback the_callback )
   {
      if( the_callback )
      {
         flow_walk_user_callback = the_callback;
         ev_RunTime.RegisterGenericFunction( ObjectAccessWalkFlowFunction );
      }
      else
      {
         flow_walk_user_callback = NULL;
         ev_RunTime.RegisterGenericFunction( NULL );
      }
   }

   //--------------------------------------------------------------------------
   int Flow::WalkFlow( Callback the_callback )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Flow::WalkFlow( Callback )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                          NULL, __FILE__, __LINE__ );
         return 0;
      }

      if( the_callback == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "No callback parameter.",
                          NULL, __FILE__, __LINE__ );
         return 0;
      }
      SetupGenericFunctionWalkCallback( the_callback );
      
      EVO_Flow* obj = ( EVO_Flow* )ptr;
      obj->Walk( EVg_GENERIC_FUNCTION );

      SetupGenericFunctionWalkCallback( NULL );
      return 0;
   }

   //--------------------------------------------------------------------------
   FloatS Flow::GetExecuteTime( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Flow::GetExecuteTime()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Flow* obj = ( EVO_Flow* )ptr;
      Expr* expr = obj->GetLastExecTimeExpr();
      if( expr )
         return expr->GetValue();
      return UTL_VOID;
   }

} // namespace UTL
//==============================================================================
