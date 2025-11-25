////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  SubFlow.cpp
// Created: Thursday January 31, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/31       Initial implementation, rajanee_UTL_118654
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <NewFlow.hxx>
#include <UTLErrorHandler.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>

namespace {
  inline EVO_SubFlow *getSubFlow(const BaseSymbol *obj)
         { return static_cast<const EVO_SharedSubFlow *>(obj)->GetFirstSubFlow(); }
}

// UTL namespace
namespace UTL
{
   // CONSTANT DECLARATION ****************************************************


   // GLOBAL VARIABLE DECLARATION *********************************************

   // CLASS IMPLEMENTATION ****************************************************

   SubFlow::SubFlow()
      : Object( OBJ_SUBFLOW, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_SUBFLOW );
   }

   //--------------------------------------------------------------------------
   SubFlow::SubFlow( const Object& the_ot )
      : Object( OBJ_SUBFLOW, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_SUBFLOW );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( SubFlow * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "SubFlow::SubFlow( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_SUBFLOW
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_SUBFLOW;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_SUBFLOW,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   SubFlow::SubFlow( const SubFlow& the_ot )
      : Object( OBJ_SUBFLOW, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_SUBFLOW );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "SubFlow::SubFlow( const SubFlow& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_SUBFLOW
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_SUBFLOW;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_SUBFLOW,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   SubFlow::SubFlow(const MagicVar & ot)
       : Object(OBJ_SUBFLOW,0)
   { UTL_TRACE_OBJECTS_NONCONST();
       HD = utl_ObjHdr::DerivedGetEO( OBJ_SUBFLOW );

       utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
       const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const SubFlow *)&ot) -> HD);
       HD = utl_ObjHdr::DerivedGetEO( OBJ_SUBFLOW );
       hd.EO.MType  = ohd.EO.MType;
       hd.EO.TypeUL = false;
   }

   //--------------------------------------------------------------------------
   SubFlow::SubFlow( const StringS& the_name )
      : Object( OBJ_SUBFLOW, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_SUBFLOW );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   SubFlow::SubFlow( const char* the_name )
      : Object( OBJ_SUBFLOW, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_SUBFLOW );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   SubFlow::~SubFlow()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   SubFlow& SubFlow::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( SubFlow * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "SubFlow::operator=( const Object& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_SUBFLOW,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_SUBFLOW;
      return( *this );
   }

   //--------------------------------------------------------------------------
   SubFlow& SubFlow::operator=( const SubFlow& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "SubFlow::operator=( const SubFlow& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_SUBFLOW,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_SUBFLOW;
      return( *this );
   }

   //--------------------------------------------------------------------------
   SubFlow SubFlow::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( SubFlow )Object::Find(( const char* )the_name, OBJ_SUBFLOW ));
   }

   //--------------------------------------------------------------------------
   SubFlow SubFlow::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( SubFlow )Object::Find( the_name, OBJ_SUBFLOW ));
   }

   //--------------------------------------------------------------------------
   int SubFlow::GetNumberOfFlowNodes( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "SubFlow::GetNumberOfFlowNodes()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      return getSubFlow(ptr)->GetNumberOfNodes();
   }

   //--------------------------------------------------------------------------
   FlowNode SubFlow::GetFlowNode( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "SubFlow::GetFlowNode( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      // ERR0002, Invalid parameter -- index: btw 0 and SubFlow::GetNumberOfFlowNodes()
      EVO_SubFlow* obj = getSubFlow(ptr);
      int num = obj->GetNumberOfNodes();
      if(( the_index < 0 ) || ( num <= the_index ))
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter: the_index should be between 0 "
                  "and %d, but it's %d.", num, the_index );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return UTL_VOID;
      }
      EVO_FlowNode* fn = obj->GetFlowNode( the_index );
      if( fn )
         return FlowNode( fn->GetDisplayName() );
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   FlowNode SubFlow::GetStartFlowNode( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "SubFlow::GetStartFlowNode()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_SubFlow* obj = getSubFlow(ptr);
      int start = obj->GetStartState();
      int num   = obj->GetNumberOfNodes();
      if(( 0 <= start ) && ( start < num ))
      {
         EVO_FlowNode* fn = obj->GetFlowNode( start );
         if( fn )
            return FlowNode( fn->GetDisplayName() );
      }
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   FloatS SubFlow::GetExecuteTime( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "SubFlow::GetExecuteTime()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      ev_FlowTimers* timer = getSubFlow(ptr)->GetSubFlowTimer();
      if( timer )
      {
         Expr* expr = timer->GetLastExecTimeExpr();
         if( expr )
            return expr->GetValue();
      }
      return UTL_VOID;
   }

} // namespace UTL
//==============================================================================
