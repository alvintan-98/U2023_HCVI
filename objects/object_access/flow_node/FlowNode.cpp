////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  FlowNode.cpp
// Created: Friday February 01, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/02/01       Initial implementation, rajanee_UTL_118654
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

// Local function
namespace {
   inline bool getFlowNodeName(std::string &flowNodeName, const char *name, bool err = true)
   {
      BaseSymbol *obj = TR_FindSymbol(name);
      if (obj && EVO_SharedFlowNode::IsSharedFlowNodeType(obj->GetType())) {
         EVO_FlowNode *flownode = static_cast<EVO_SharedFlowNode *>(obj)->GetFirstFlowNode();
         if (flownode) {
            flowNodeName = flownode->GetFullName();
            return true;
         }
      }
      if (err)
         utl_SVReportError(UTL_ERR_OBJECT_NOT_FOUND, "Object not found");
      return false;
   }
};

// UTL namespace
namespace UTL
{
   // CONSTANT DECLARATION ****************************************************


   // GLOBAL VARIABLE DECLARATION *********************************************

   // CLASS IMPLEMENTATION ****************************************************

   FlowNode::FlowNode()
      : Object( OBJ_FLOW_NODE, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FLOW_NODE );
   }

   //--------------------------------------------------------------------------
   FlowNode::FlowNode( const Object& the_ot )
      : Object( OBJ_FLOW_NODE, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FLOW_NODE );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( FlowNode * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "FlowNode::FlowNode( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_FLOW_NODE
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_FLOW_NODE;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_FLOW_NODE,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   FlowNode::FlowNode( const FlowNode& the_ot )
      : Object( OBJ_FLOW_NODE, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FLOW_NODE );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "FlowNode::FlowNode( const FlowNode& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_FLOW_NODE
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_FLOW_NODE;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_FLOW_NODE,
                                                              the_ot );
   }

    //--------------------------------------------------------------------------
    FlowNode::FlowNode(const MagicVar & ot)
        : Object(OBJ_FLOW_NODE,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_FLOW_NODE );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const FlowNode *)&ot) -> HD);
        hd.EO.MType = ohd.EO.MType;
        hd.EO.PtrIndex = ohd.EO.PtrIndex;
        hd.EO.TypeUL = false;
    }

   //--------------------------------------------------------------------------
   // expect EVO_SharedFlowNode name
   FlowNode::FlowNode( const StringS& the_name )
      : Object( OBJ_FLOW_NODE, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FLOW_NODE );
      std::string flowNodeName;
      if (getFlowNodeName(flowNodeName, (const char *)the_name))
         utl_ObjectAccessor::instance().SetupGetHandle( HD, flowNodeName.c_str() );
   }

   //--------------------------------------------------------------------------
   // expect EVO_SharedFlowNode name
   FlowNode::FlowNode( const char* the_name )
      : Object( OBJ_FLOW_NODE, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FLOW_NODE );
      std::string flowNodeName;
      if (getFlowNodeName(flowNodeName, the_name))
         utl_ObjectAccessor::instance().SetupGetHandle( HD, flowNodeName.c_str() );
   }

   //--------------------------------------------------------------------------
   FlowNode::~FlowNode()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   FlowNode& FlowNode::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( FlowNode * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "FlowNode::operator=( const Object& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_FLOW_NODE,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_FLOW_NODE;
      return( *this );
   }

   //--------------------------------------------------------------------------
   FlowNode& FlowNode::operator=( const FlowNode& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "FlowNode::operator=( const FlowNode& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_FLOW_NODE,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_FLOW_NODE;
      return( *this );
   }

   //--------------------------------------------------------------------------
   // expect EVO_SharedFlowNode name
   FlowNode FlowNode::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      std::string flowNodeName;
      if (!getFlowNodeName(flowNodeName, (const char *)the_name, false))
         return UTL_VOID;

      return(( FlowNode )Object::Find(flowNodeName.c_str(), OBJ_FLOW_NODE ));
   }

   //--------------------------------------------------------------------------
   // expect EVO_SharedFlowNode name
   FlowNode FlowNode::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      std::string flowNodeName;
      if (!getFlowNodeName(flowNodeName, the_name, false))
         return UTL_VOID;

      return(( FlowNode )Object::Find(flowNodeName.c_str(), OBJ_FLOW_NODE ));
   }

   //--------------------------------------------------------------------------
   StringS FlowNode::GetMajorIdString( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FlowNode::GetMajorIdString()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_FlowNode* obj = ( EVO_FlowNode* )ptr;
      const Expr* expr = obj->GetTestIDExpr();
      if( expr )
         return expr->GetValue( NATURAL_FORMAT );
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   int FlowNode::GetMajorId( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FlowNode::GetMajorId()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return -1;
      }

      EVO_FlowNode* obj = ( EVO_FlowNode* )ptr;
      const Expr* expr = obj->GetTestIDExpr();
      if( expr && expr->IsIntegerScalar() )
         return expr->GetIntValue();

      return -1;
   }

   //--------------------------------------------------------------------------
   void FlowNode::SetMajorId( int the_id )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "FlowNode::SetMajorId( int )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // ERR0002, Invalid parameter -- id
      if( the_id < 0 )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: id "
                          "should be a positive number.",
                          NULL, __FILE__, __LINE__ );
         return;
      }
      
      EVO_FlowNode* obj = ( EVO_FlowNode* )ptr;
      char temp_id[100];
      sprintf( temp_id, "%d", the_id );
      obj->SetTestID( temp_id );
   }

   //--------------------------------------------------------------------------
   TestGroup FlowNode::GetTest( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FlowNode::GetTestGroup()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_FlowNode* obj = ( EVO_FlowNode* )ptr;
      if( obj->IsTestGroupType())
         return TestGroup( obj->GetDisplayName() );
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   SubFlow FlowNode::GetSubFlow( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FlowNode::GetSubFlow()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_FlowNode* obj = ( EVO_FlowNode* )ptr;
      BaseSymbol* exec_obj = obj->GetExecuteObj();
      if( exec_obj && ( exec_obj->GetType() == EV_SUBFLOW ))
         return SubFlow( exec_obj->GetName() );
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   Bin FlowNode::GetBin( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FlowNode::GetBin()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_FlowNode* obj = ( EVO_FlowNode* )ptr;
      BaseSymbol* exec_obj = obj->GetExecuteObj();
      if( exec_obj && ( exec_obj->GetType() == EV_BIN ))
         return Bin( exec_obj->GetName() );
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   IntM FlowNode::GetPortSelection( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FlowNode::GetPortSelection()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      const EVO_FlowNode* obj = ( const EVO_FlowNode* )ptr;
      IntM rtnval( -1 );
      for( SiteIter it = LoadedSites.Begin(); !it.End(); ++it )
         rtnval[*it] = obj->GetPortSelect( *it );
      return rtnval;
   }

   //--------------------------------------------------------------------------
   int FlowNode::GetNumberOfPorts( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FlowNode::GetNumberOfPorts()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return 0;
      }

      const EVO_FlowNode* obj = ( const EVO_FlowNode* )ptr;
      return obj->NumOfChildren();
   }

   //--------------------------------------------------------------------------
   FlowNode FlowNode::GetPortConnection( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FlowNode::GetPortConnection( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      // ERR0002, Invalid parameter -- index: btw 0 and FlowNode::GetNumberOfPorts()
      EVO_FlowNode* obj = ( EVO_FlowNode* )ptr;
      int num = obj->NumOfChildren();
      if(( the_index < 0 ) || ( num <= the_index ))
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter: the_index should be between 0 "
                  "and %d, but it's %d.", num, the_index );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return UTL_VOID;
      }

      EVO_FlowNode* node = obj->GetChild( the_index );
      if( node )
         return FlowNode( node->GetDisplayName() );
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   FloatS FlowNode::GetExecuteTime( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FlowNode::GetExecuteTime()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_FlowNode* obj = ( EVO_FlowNode* )ptr;
      Expr* expr = obj->GetLastExecTimeExpr();
      if( expr )
         return expr->GetValue();
      return UTL_VOID;
   }

} // namespace UTL
//==============================================================================
