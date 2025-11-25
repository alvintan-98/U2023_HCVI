////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  OpVar.cpp
// Created: Monday January 28, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/28       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <EVO_Option.hxx>
#include <UTLErrorHandler.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <TestProg.hxx>

// UTL namespace
namespace UTL
{
   // CONSTANT DECLARATION ****************************************************


   // GLOBAL VARIABLE DECLARATION *********************************************

   // CLASS IMPLEMENTATION ****************************************************

   OpVar::OpVar()
      : Object( OBJ_OPVAR, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_OPVAR );
   }

   //--------------------------------------------------------------------------
   OpVar::OpVar( const Object& the_ot )
      : Object( OBJ_OPVAR, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_OPVAR );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( OpVar * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "OpVar::OpVar( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_OPVAR
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_OPVAR;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_OPVAR,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   OpVar::OpVar( const OpVar& the_ot )
      : Object( OBJ_OPVAR, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_OPVAR );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "OpVar::OpVar( const OpVar& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_OPVAR
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_OPVAR;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_OPVAR,
                                                              the_ot );
   }

    //--------------------------------------------------------------------------
    OpVar::OpVar(const MagicVar & ot)
        : Object(OBJ_OPVAR,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_OPVAR );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const OpVar *)&ot) -> HD);
        HD = utl_ObjHdr::DerivedGetEO( OBJ_OPVAR );
        hd.EO.MType  = ohd.EO.MType;
        hd.EO.TypeUL = false;
    }

   //--------------------------------------------------------------------------
   OpVar::OpVar( const StringS& the_name )
      : Object( OBJ_OPVAR, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_OPVAR );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   OpVar::OpVar( const char* the_name )
      : Object( OBJ_OPVAR, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_OPVAR );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   OpVar::~OpVar()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   OpVar& OpVar::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( OpVar * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "OpVar::operator=( const Object& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_OPVAR,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_OPVAR;
      return( *this );
   }

   //--------------------------------------------------------------------------
   OpVar& OpVar::operator=( const OpVar& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "OpVar::operator=( const OpVar& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_OPVAR,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_OPVAR;
      return( *this );
   }

   //--------------------------------------------------------------------------
   OpVar OpVar::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( OpVar )Object::Find(( const char* )the_name, OBJ_OPVAR ));
   }

   //--------------------------------------------------------------------------
   OpVar OpVar::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( OpVar )Object::Find( the_name, OBJ_OPVAR ));
   }

   //--------------------------------------------------------------------------
   OpVar OpVar::Create( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      return Object::Create( NULL, OBJ_OPVAR );
   }

   //--------------------------------------------------------------------------
   OpVar OpVar::Create( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return OpVar::Create(( const char* )the_name);
   }

   //--------------------------------------------------------------------------
   OpVar OpVar::Create( const char* the_name )
   { 
      UTL_TRACE_OBJECTS_NONCONST();
      OpVar opvar = Object::Create( the_name, OBJ_OPVAR );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( opvar.HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if(( ptr != NULL ) && ( the_name != NULL) && ( the_name[0] != '\0'))
      {
         EVO_Option* obj = ( EVO_Option* )ptr;
         if( obj != NULL )			// Install in the test program
         {
            EVO_OptionArray *array = EV_CURTP -> GetOptionArray();
            if ( array != NULL )
            {
               int len = array -> LargestDefined() + 1;
               int loc = len;
               for ( int ii = 0; ii < len; ii++)
               {
                  EVO_Option *op = (*array)[ii].dref();
                  if ((op != NULL) && (strcmp(the_name, op -> GetName()) == 0))
                  {
                     loc = ii;
                     break;
                  }
               }
               if ( loc == len)
                  (*array)[loc] = obj;
            }
         }
      }
      return opvar;
   }

   //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   OpVar CreateOpVar( void )
   {
      return Object::Create( NULL, OBJ_OPVAR );
   }

   //--------------------------------------------------------------------------
   OpVar CreateOpVar( const StringS& the_name )
   {
      return Object::Create(( const char* )the_name, OBJ_OPVAR );
   }

   //--------------------------------------------------------------------------
   OpVar CreateOpVar( const char* the_name )
   {
      return Object::Create( the_name, OBJ_OPVAR );
   }

   //--------------------------------------------------------------------------
   OpDirectionS OpVar::GetDirection( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "OpVar::GetDirection()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return OPVAR_INPUT;
      }

      EVO_Option* obj = ( EVO_Option* )ptr;
      if( obj )
      {
         int dir = obj->GetDirection();
         if( dir == 1 )
            return OPVAR_OUTPUT;
         else
            return OPVAR_INPUT;
      }
      return OPVAR_INPUT;
   }

   //--------------------------------------------------------------------------
   void OpVar::SetDirection( const OpDirectionS& the_dir )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "OpVar::SetDirection()" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      EVO_Option* obj = ( EVO_Option* )ptr;
      if( obj )
         obj->SetDirection( the_dir == OPVAR_OUTPUT ? 1 : 0 );
   }

   //--------------------------------------------------------------------------
   OpModeS OpVar::GetMode( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "OpVar::GetMode()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return OPVAR_ENG;
      }

      EVO_Option* obj = ( EVO_Option* )ptr;
      if( obj )
      {
         int mode = obj->GetMode();
         if( mode == 0 )
            return OPVAR_PROD;
         else
            return OPVAR_ENG;
      }
      return OPVAR_ENG;
   }

   //--------------------------------------------------------------------------
   void OpVar::SetMode( const OpModeS& the_mode )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "OpVar::SetMode( const OpModeS& )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      EVO_Option* obj = ( EVO_Option* )ptr;
      if( obj )
         obj->SetMode( the_mode == OPVAR_ENG ? 1 : 0 );
   }

   //--------------------------------------------------------------------------
   Expression OpVar::GetContent( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "OpVar::GetContent()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Option* obj = ( EVO_Option* )ptr;
      Expr* ee = ( obj ? obj->GetContent() : NULL );
      if( ee )
      {
         Expression expr = Expression::Find( ee->GetName() );
         return expr;
      }
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   void OpVar::SetContent( const Expression& the_value )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "OpVar::SetContent( const Expression& )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      if( !the_value.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      EVO_Option* obj = ( EVO_Option* )ptr;
      if( obj )
      {
         StringS tmp = the_value.GetInputString();
         obj->SetContent( tmp.operator const char *() );
      }
   }

   //--------------------------------------------------------------------------
   void OpVar::SetContent( const StringS& the_str )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "OpVar::SetContent( const StringS& )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      EVO_Option* obj = ( EVO_Option* )ptr;
      if( obj )
         obj->SetContent( (char*)(const char*)the_str );
   }

} // namespace UTL
//==============================================================================


