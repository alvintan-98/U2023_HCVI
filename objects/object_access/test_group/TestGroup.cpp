////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  TestGroup.cpp
// Created: Tuesday January 29, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/29       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <TestProg.hxx>
#include <UTL_UTest.h>
#include <UTL_MidData.h>
#include <EVO_CTest.hxx>
#include <UTLErrorHandler.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <VarSupport.h>
#include <ExternalVarSupport.h>
#include <BasicVarInterface.h>

namespace {
  inline EVO_SharedFlowNode *getSharedFlowNode(const BaseSymbol *obj)
  { return (EVO_SharedFlowNode *)(obj); }
  inline EVO_FlowNode *getFlowNode(const BaseSymbol *obj)
                   { return getSharedFlowNode(obj)->GetFirstFlowNode(); }
  inline bool isTestGroup(const BaseSymbol *obj) // return true if utest or ctest
                   { return obj && getSharedFlowNode(obj)->IsTestGroupType() && getSharedFlowNode(obj)->GetExecuteObj() != NULL; }
  inline bool isUTestGroup(const BaseSymbol *obj)
                   { return obj && getSharedFlowNode(obj)->IsTestGroup() && getSharedFlowNode(obj)->GetExecuteObj() != NULL; }
  inline bool isCTestGroup(const BaseSymbol *obj)
                   { return obj && getSharedFlowNode(obj)->IsCTestGroup() && getSharedFlowNode(obj)->GetExecuteObj() != NULL; }

  inline BaseSymbol *getExecObj(const BaseSymbol *obj)
                   { return ((EVO_SharedFlowNode *)obj)->GetExecuteObj(); }
  inline EVO_Test *getTest(const BaseSymbol *obj)
                   { return static_cast<EVO_Test *>(getExecObj(obj)); }
  inline UTL_UTest *getUTest(const BaseSymbol *obj)
                   { return static_cast<UTL_UTest *>(getExecObj(obj)); }
  inline EVO_CTest *getCTest(const BaseSymbol *obj)
                   { return static_cast<EVO_CTest *>(getExecObj(obj)); }
}

// UTL namespace
namespace UTL
{
   // CONSTANT DECLARATION ****************************************************

   // GLOBAL VARIABLE DECLARATION *********************************************

   // CLASS IMPLEMENTATION ****************************************************

   TestGroup::TestGroup()
      : Object( OBJ_TEST, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_TEST );
   }

   //--------------------------------------------------------------------------
   TestGroup::TestGroup( const Object& the_ot )
      : Object( OBJ_TEST, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_TEST );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( TestGroup * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "TestGroup::TestGroup( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_TEST
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_TEST;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_TEST,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   TestGroup::TestGroup( const TestGroup& the_ot )
      : Object( OBJ_TEST, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_TEST );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "TestGroup::TestGroup( const TestGroup& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_TEST
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_TEST;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_TEST,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   TestGroup::TestGroup(const MagicVar & ot)
       : Object(OBJ_TEST,0)
   { UTL_TRACE_OBJECTS_NONCONST();
       HD = utl_ObjHdr::DerivedGetEO( OBJ_TEST );

       utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
       const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const TestGroup *)&ot) -> HD);
       HD = utl_ObjHdr::DerivedGetEO( OBJ_TEST );
       hd.EO.MType  = ohd.EO.MType;
       hd.EO.TypeUL = false;
   }

   //--------------------------------------------------------------------------
   TestGroup::TestGroup( const StringS& the_name )
      : Object( OBJ_TEST, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_TEST );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   TestGroup::TestGroup( const char* the_name )
      : Object( OBJ_TEST, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_TEST );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   TestGroup::~TestGroup()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   TestGroup& TestGroup::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( TestGroup * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "TestGroup::operator=( const Object& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_TEST,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_TEST;
      return( *this );
   }

   //--------------------------------------------------------------------------
   TestGroup& TestGroup::operator=( const TestGroup& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "TestGroup::operator=( const TestGroup& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_TEST,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_TEST;
      return( *this );
   }

   //--------------------------------------------------------------------------
   TestGroup TestGroup::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( TestGroup )Object::Find(( const char* )the_name, OBJ_TEST ));
   }

   //--------------------------------------------------------------------------
   TestGroup TestGroup::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( TestGroup )Object::Find( the_name, OBJ_TEST ));
   }

   //--------------------------------------------------------------------------
   int TestGroup::GetNumberOfMasks( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetNumberOfMasks()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      if (!isTestGroup(ptr))
         return 0;

      return getTest(ptr)->GetNumOfSetupObjects( EVT_MASK );
   }

   //--------------------------------------------------------------------------
   int TestGroup::GetNumberOfEntryObjects( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetNumberOfEntryObjects()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      if (!isTestGroup(ptr))
         return 0;

      return getTest(ptr)->GetNumOfSetupObjects( EVT_ON_ENTRY );
   }

   //--------------------------------------------------------------------------
   int TestGroup::GetNumberOfExitObjects( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetNumberOfExitObjects()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      if (!isTestGroup(ptr))
         return 0;

      return getTest(ptr)->GetNumOfSetupObjects( EVT_ON_EXIT );
   }

   //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   static const BaseSymbol* getSetupObjectFrTestOA( const BaseSymbol* the_obj,
                                                    evt_object_type the_type,
                                                    int             the_index,
                                                    const int       the_line )
   {
      if( the_obj == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, the_line );
         return NULL;
      }
      if (!isTestGroup(the_obj))
         return NULL;

      EVO_Test *test = getTest(the_obj);

      // ERR0002, Invalid parameter -- index: btw 0 and TestGroup::GetNumberOfXXXX()
      if( !(( 0 <= the_index ) &&
            ( the_index < test->GetNumOfSetupObjects( the_type ))))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, the_line );
         return NULL;
      }

      const BaseSymbol* obj = test->GetSetupObject( the_type, the_index );
      if( obj == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, the_line );
         return NULL;
      }

      return obj;
   }

   //--------------------------------------------------------------------------
   Mask TestGroup::GetMask( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetMask( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      const BaseSymbol* obj = getSetupObjectFrTestOA( ptr,
                                                      EVT_MASK, the_index,
                                                      __LINE__ );
      if( obj ) return Mask( obj->GetFullName() );
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   Object TestGroup::GetEntryObject( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetEntryObject( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      const BaseSymbol* obj = getSetupObjectFrTestOA( ptr,
                                                      EVT_ON_ENTRY,
                                                      the_index, __LINE__ );
      if( obj ) return Object( obj->GetFullName() );
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   Object TestGroup::GetExitObject( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetExitObject( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      const BaseSymbol* obj = getSetupObjectFrTestOA( ptr,
                                                      EVT_ON_EXIT,
                                                      the_index, __LINE__ );
      if( obj ) return Object( obj->GetFullName() );
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   int TestGroup::GetNumberOfBlocks( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetNumberOfBlocks()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      if (!isUTestGroup(ptr))
         return 0;

      return getUTest(ptr)->GetNumBlocks();
   }

   //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   static UUT_Block* getBlockObjectFrTestOA( const BaseSymbol* the_obj, int the_index,
                                             const int        the_line )
   {
      if( the_obj == NULL || !isTestGroup(the_obj))
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, the_line );
         return NULL;
      }
      if (!isUTestGroup(the_obj))
         return NULL;

      const UTL_UTest *utest = getUTest(the_obj);

      // ERR0002, Invalid parameter -- index: btw 0 and TestGroup::GetNumberOfBlocks()
      if( !utest->ValidBlockIndex( the_index ))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, the_line );
         return NULL;
      }

      UUT_Block* blk = utest->GetBlock( the_index );
      if( blk == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, the_line );
         return NULL;
      }
      return blk;
   }

   //--------------------------------------------------------------------------
   StringS TestGroup::GetBlockTitle( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetBlockTitle( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      UUT_Block* blk = getBlockObjectFrTestOA( ptr, the_index, __LINE__ );
      if( blk ) return blk->GetTitle();
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   BoolM TestGroup::GetBlockEnable( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetBlockEnable( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      UUT_Block* blk = getBlockObjectFrTestOA( ptr, the_index, __LINE__ );
      if( blk == NULL ) return UTL_VOID;

      BoolM value;
      for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
         value[*it] = blk->IsEnabled( *it );
      return value;
   }

   //--------------------------------------------------------------------------
   StringS TestGroup::GetBlockExecName( int Index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetBlockEnable( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      UUT_Block* blk = getBlockObjectFrTestOA( ptr, Index, __LINE__ );

      StringS execName("");
      if ( blk != NULL ) {
        const char *objName = blk->GetExecObjectName();
        if (objName != NULL)
          execName = objName;
      }
      return execName;
   }

   //--------------------------------------------------------------------------
   TMResultM TestGroup::GetBlockResult( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetBlockResult( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      UUT_Block* blk = getBlockObjectFrTestOA( ptr, the_index, __LINE__ );
      if( blk == NULL ) return UTL_VOID;

      Expr* ee = blk->GetBuiltInArgExpr( UUTB_BuiltInArgInfo::RESULT );
      if( ee == NULL ) return UTL_VOID;

      const UTL_EnumMidData* emd = UTL_MidData::FindEnumMid( "TM_RESULT" );
      const type_info* ti = emd ? emd->GetTypeInfo() : NULL;
      TMResultM ret;
      ExprToBasicVar( *ee, ret, EV_CURTP->GetActiveSites(), ti );
      return ret;
   }

   //--------------------------------------------------------------------------
   int TestGroup::GetNumberOfArguments( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetNumberOfArguments( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      UUT_Block* blk = getBlockObjectFrTestOA( ptr, the_index, __LINE__ );
      return( blk ? blk->GetNumArgs() : 0 );
   }

   //--------------------------------------------------------------------------
   StringS TestGroup::GetArgumentName( int the_index, int the_arg ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetArgumentName( int, int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      UUT_Block* blk = getBlockObjectFrTestOA( ptr, the_index, __LINE__ );
      if( blk == NULL ) return UTL_VOID;

      // ERR0002, Invalid parameter -- arg: btw 0 and TestGroup::GetNumberOfArguments()
      if( !(( 0 <= the_arg ) && ( the_arg < blk->GetNumArgs() )))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      return blk->GetArgName( the_arg );
   }

   //--------------------------------------------------------------------------
   BasicVar TestGroup::GetArgument( int the_index, int the_arg ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetArgument( int, int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      UUT_Block* blk = getBlockObjectFrTestOA( ptr, the_index, __LINE__ );
      if( blk == NULL ) return BasicVar();

      // ERR0002, Invalid parameter -- arg: btw 0 and TestGroup::GetNumberOfArguments()
      if( !(( 0 <= the_arg ) && ( the_arg < blk->GetNumArgs() )))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, __LINE__ );
         return BasicVar();
      }

      BasicVar ret;
      if( blk->ArgIsExpr( the_arg ))
      {
         Expr* ee = blk->GetArg( the_arg );
         if( ee == NULL ) return ret;

         // The arg stores SV_Object as its type for both an Object (or its
         // subclasses) and for an ObjectS. So it can distinguish between them, it
         // stores its config as SV_CONFIG_NONE for an Object. So check for that so we
         // set up the BasicVar properly for an ObjectS.
         SV_TYPE svType = blk->GetArgSVType( the_arg );
         SV_CONFIG svConfig = blk->GetArgSVConfig( the_arg );
         if (svType == SV_OBJECT  &&  svConfig == SV_CONFIG_NONE)
           svConfig = SV_SCALAR_S;

         UTL_SV_Helpers::SetupBasicVarHdr( ret, svType, svConfig );
                              
         ExprToBasicVar( *ee, ret, EV_CURTP->GetActiveSites(),
                         blk->GetArgTypeInfo( the_arg ));
      }
      else // argument is array
      {
         ev_ArrayOfExpr* ae = blk->GetArgArray( the_arg );
         if( ae == NULL ) return ret;

         UTL_SV_Helpers::SetupBasicVarHdr( ret, blk->GetArgSVType( the_arg ),
                              blk->GetArgSVConfig( the_arg ));
         ArrayOfExprToBasicVar( *ae, ret, EV_CURTP->GetActiveSites(),
                                blk->GetArgTypeInfo( the_arg ) );
      }
      return ret;
   }

   //--------------------------------------------------------------------------
   TMResultM TestGroup::GetTestResult( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetTestResult()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      if (!isTestGroup(ptr))
         return UTL_VOID;

      EVO_Test* obj = getTest(ptr);
      Expr* ee = obj->GetResultPtr();
      if( ee == NULL )
         return UTL_VOID;

      const UTL_EnumMidData* emd = UTL_MidData::FindEnumMid( "TM_RESULT" );
      const type_info* ti = emd ? emd->GetTypeInfo() : NULL;
      TMResultM ret;
      ExprToBasicVar( *ee, ret, EV_CURTP->GetActiveSites(), ti );
      return ret;
   }

   //--------------------------------------------------------------------------
   IntM TestGroup::GetExitedPorts( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetExitedPorts()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      if (!isTestGroup(ptr))
         return UTL_VOID;

      const EVO_Test* obj = getTest(ptr);

      IntM value;
      for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
         value[*it] = obj->GetExitedPort( *it );
      return value;
   }

   //--------------------------------------------------------------------------
   int TestGroup::GetNumberOfPorts( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetNumberOfPorts()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      if (!isTestGroup(ptr))
         return 0;

      return getTest(ptr)->GetNumOfPortExprs();
   }

   //--------------------------------------------------------------------------
   Expression TestGroup::GetPortExpression( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetPortExpression( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      if (!isTestGroup(ptr))
         return UTL_VOID;

      // ERR0002, Invalid parameter -- index: btw 0 and TestGroup::GetNumberOfPorts()
      EVO_Test* obj = getTest(ptr);
      if( !(( 0 <= the_index ) && ( the_index < obj->GetNumOfPortExprs() )))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      Expr* expr = obj->GetPortPtr( the_index );
      if( expr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      return Expression::Find( expr->GetName() );
   }

   //--------------------------------------------------------------------------
   int TestGroup::GetNumberOfPortActions( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetNumberOfPortActions()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      if (!isTestGroup(ptr))
         return 0;

      return getTest(ptr)->GetNumOfPortActions();
   }

   //--------------------------------------------------------------------------
   Expression TestGroup::GetPortActionExpression( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetPortActionExpression( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      if (!isTestGroup(ptr))
         return 0;

      // ERR0002, Invalid parameter -- index: btw 0 and TestGroup::GetNumberOfPorts()
      EVO_Test* obj = getTest(ptr);
      if( !(( 0 <= the_index ) && ( the_index < obj->GetNumOfPortActions() )))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      Expr* expr = obj->GetPortActionPtr( the_index );
      if( expr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      return Expression::Find( expr->GetName() );
   }

   //--------------------------------------------------------------------------
   IntM TestGroup::GetPortCounts( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetPortCounts( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      if (!isTestGroup(ptr))
         return 0;

      // ERR0002, Invalid parameter -- index: btw 0 and TestGroup::GetNumberOfPorts()
      EVO_Test* obj = getTest(ptr);
      if( !(( 0 <= the_index ) && ( the_index < obj->GetNumOfPortExprs() )))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      Expr* expr = obj->GetPortPtr( the_index );
      if( expr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      return UTL_VOID;
   }


   //--------------------------------------------------------------------------
   StringS1D TestGroup::GetTagNames(int blockIndex, const StringS &argName) const
   { UTL_TRACE_OBJECTS_CONST();
        StringS1D retVal(UTL_VOID);
        UTL_ErrorTrace trace( "TestGroup::GetTagNames(int, StringS)" );
        const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
        UUT_Block* blk = getBlockObjectFrTestOA( ptr, blockIndex, __LINE__ );

        if ( blk == NULL )
        {
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                             __FILE__, __LINE__ );
            return retVal;
        }

        int index = blk->GetArgIndex((const char *)argName);
        if (index < 0)
        {
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                             __FILE__, __LINE__ );
            return retVal;
        }

        int size = blk->GetArgArrayLen(index);
        if (size >= 0)
        {
            retVal.Resize(size,SV_CONTENT_LOSE);
            for(int it = 0; it < size; ++it)
            {
                retVal[it] = blk->GetArrayOfGroupTagName(index,it);
            }
        }

        return retVal;
   }

   //--------------------------------------------------------------------------
   TestGroupTypeS TestGroup::GetTestGroupType() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetMajorIdString()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      if (!isTestGroup(ptr))
         return UTL_VOID;

      BaseSymbol *exec = getExecObj(ptr);
      switch (exec->GetType()) {
         case EV_UTEST: return TESTGROUP;
         case EV_CTEST: return CONCURRENT_TESTGROUP;
         default: break;
      }
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   StringS TestGroup::GetMajorIdString() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetMajorIdString()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      if (!isTestGroup(ptr))
         return UTL_VOID;

      const Expr* expr = getFlowNode(ptr)->GetTestIDExpr();
      if (expr)
         return expr->GetValue(NATURAL_FORMAT);

      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   int TestGroup::GetMajorId() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetMajorId()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return -1;
      }
      if (!isTestGroup(ptr))
         return -1;

      const Expr* expr = getFlowNode(ptr)->GetTestIDExpr();
      return (expr && expr->IsIntegerScalar() ? expr->GetIntValue() : -1);
   }

   //--------------------------------------------------------------------------
   void TestGroup::SetMajorId(int id)
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "TestGroup::SetMajorId( int )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if (ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return;
      }
      if (!isTestGroup(ptr))
         return;

      if (id < 0)
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: id "
                          "should be a positive number.", NULL, __FILE__, __LINE__ );
         return;
      }
      
      char temp[100];
      sprintf(temp, "%d", id);
      getFlowNode(ptr)->SetTestID(temp);
   }

   //--------------------------------------------------------------------------
   FloatS TestGroup::GetExecuteTime() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "TestGroup::GetExecuteTime()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if (ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      if (!isTestGroup(ptr))
         return UTL_VOID;

      Expr* expr = getFlowNode(ptr)->GetLastExecTimeExpr();
      if (expr)
         return expr->GetValue();

      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   int TestGroup::GetNumberOfSections() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace("TestGroup::GetNumberOfSections()");
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
      if (!ptr) {
         UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No object", NULL, __FILE__, __LINE__);
         return 0;
      }
      if (!isCTestGroup(ptr))
         return 0;

      return getCTest(ptr)->NumSections();
   }

   //--------------------------------------------------------------------------
   StringS TestGroup::GetSectionName(int SectionIndex) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace("TestGroup::GetSectionName(int)");
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
      if (!ptr) {
         UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No object", NULL, __FILE__, __LINE__);
         return UTL_VOID;
      }
      if (!isCTestGroup(ptr))
         return UTL_VOID;

      const EVO_CTest *ctest = getCTest(ptr);
      if (SectionIndex < 0 || SectionIndex >= ctest->NumSections()) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.",
                         NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      return ctest->GetSectionName(SectionIndex);
   }

   //--------------------------------------------------------------------------
   int TestGroup::GetNumberOfTestGroups(int SectionIndex) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace("TestGroup::GetNumberOfTestGroups(int)");
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
      if (!ptr) {
         UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No object", NULL, __FILE__, __LINE__);
         return 0;
      }
      if (!isCTestGroup(ptr))
         return 0;

      const EVO_CTest *ctest = getCTest(ptr);
      if (SectionIndex < 0 || SectionIndex >= ctest->NumSections()) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.",
                         NULL, __FILE__, __LINE__ );
         return 0;
      }

      return ctest->GetNumTestsInSection(SectionIndex);
   }

   //--------------------------------------------------------------------------
   TestGroup TestGroup::GetTestGroup(int SectionIndex, int TestGroupIndex) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace("TestGroup::GetTestGroup(int, int)");
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
      if (!ptr) {
         UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No object", NULL, __FILE__, __LINE__);
         return UTL_VOID;
      }
      if (!isCTestGroup(ptr))
         return UTL_VOID;

      const EVO_CTest *ctest = getCTest(ptr);
      if (SectionIndex < 0 || SectionIndex >= ctest->NumSections())
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter SectionIndex.",
                         NULL, __FILE__, __LINE__ );
      else if (TestGroupIndex < 0 ||
               TestGroupIndex >= ctest->GetNumTestsInSection(SectionIndex))
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter TestGroupIndex.",
                         NULL, __FILE__, __LINE__ );
      else {
         const char *name = ctest->GetTestName(SectionIndex, TestGroupIndex);
         if (name)
            return TestGroup(name);
      }

      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   void TestGroup::RegisterLimitStruct(int BlockIndex, const LimitStruct &Limit)
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace("TestGroup::RegisterLimitStruct(int, const LimitStruct &)");
      BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(utl_ObjHdr::GetHdr(HD));
      if (!ptr) {
         UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
         return;
      }
      if (!isUTestGroup(ptr))
         return;

      if (!Limit.Valid()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Limit",
                        0, __FILE__, __LINE__);
        return;
      }

      getUTest(ptr)->RegisterTestNumber(BlockIndex, Limit.GetTestNumber(), 
                  (utl_LimitStruct *)utl_ObjectAccessor::instance().GetHdr(Limit).LO.Ptr);
   }

   //--------------------------------------------------------------------------
   void TestGroup::RegisterCharacterizationResult(const char* ResultName, bool Enable)
   {
      UTL_ErrorTrace trace( "TestGroup::RegiserCharacterizationResult(const char*, bool)" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if (!isUTestGroup(ptr))
         return;

      UTL_UTest *test = getUTest(ptr);
      test->RegisterCharacterizationResultEnable(ResultName, Enable);
   }

   //--------------------------------------------------------------------------
   void TestGroup::DeleteCharacterizationResult(const char* ResultName)
   {
      UTL_ErrorTrace trace( "TestGroup::DeleteCharacterizationResult(const char*)" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if (!isUTestGroup(ptr))
         return;

      UTL_UTest *test = getUTest(ptr);
      bool exist = test->CharacterizationResultEnableNameExist(ResultName);
      if (exist)
      {
	  test->DeleteCharacterizationResultEnable(ResultName);
      }
      else 
      {
	  std::string msg("Attempt to access invalid Characterization Result Name ");
	  msg.append(ResultName);
	  UTL_ReportError(UTL_ERR_INVALID_OBJECT, msg.c_str(),
                         NULL, __FILE__, __LINE__ );
      }
   }

   //--------------------------------------------------------------------------
   bool TestGroup::GetCharacterizationResultEnable(const char* ResultName) const
   {
       bool result = false;
      UTL_ErrorTrace trace( "TestGroup::GetCharacterizationResultEnable(const char*)" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if (!isUTestGroup(ptr))
         return result;

      UTL_UTest *test = getUTest(ptr);
      result = test->GetCharacterizationResultEnable(ResultName);
      return result;
   }

   //--------------------------------------------------------------------------
   StringS1D TestGroup::GetCharacterizationResultNames() const
   {
      UTL_ErrorTrace trace( "TestGroup:GetCharacterizationResultNames()" );
      StringS1D retVal(UTL_VOID);
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if (!isUTestGroup(ptr))
         return retVal;

      UTL_UTest *test = getUTest(ptr);
      std::vector<std::string> names = test->GetCharacterizationResultEnableNames();

      int nsize = names.size();
        if (nsize >= 0)
        {
            retVal.Resize(nsize,SV_CONTENT_LOSE);
            for(int it = 0; it < nsize; ++it)
            {
                retVal[it] = names[it].c_str();
            }
        }

        return retVal;
   }

} // namespace UTL
//==============================================================================
