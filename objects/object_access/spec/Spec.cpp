////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  Spec.cpp
// Created: Wednesday January 23, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/23       Initial implementation, rajanee_UTL_117790
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <Spec.hxx>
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
   static SpecCategoryInfo EMPTY = {0};

   // CLASS IMPLEMENTATION ****************************************************

   Spec::Spec()
      : Object( OBJ_SPEC, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_SPEC );
   }

   //--------------------------------------------------------------------------
   Spec::Spec( const Object& the_ot )
      : Object( OBJ_SPEC, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_SPEC );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Spec * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Spec::Spec( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_SPEC
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_SPEC;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_SPEC,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   Spec::Spec( const Spec& the_ot )
      : Object( OBJ_SPEC, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_SPEC );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Spec::Spec( const Spec& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_SPEC
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_SPEC;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_SPEC,
                                                              the_ot );
   }

    //--------------------------------------------------------------------------
    Spec::Spec(const MagicVar & ot)
        : Object(OBJ_SPEC,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_SPEC );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Spec *)&ot) -> HD);
        HD = utl_ObjHdr::DerivedGetEO( OBJ_SPEC );
        hd.EO.MType  = ohd.EO.MType;
        hd.EO.TypeUL = false;
    }

   //--------------------------------------------------------------------------
   Spec::Spec( const StringS& the_name )
      : Object( OBJ_SPEC, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_SPEC );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   Spec::Spec( const char* the_name )
      : Object( OBJ_SPEC, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_SPEC );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   Spec::~Spec()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   Spec& Spec::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Spec * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Spec::Spec( const Object& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_SPEC,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_SPEC;
      return( *this );
   }

   //--------------------------------------------------------------------------
   Spec& Spec::operator=( const Spec& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Spec::Spec( const Spec& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_SPEC,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_SPEC;
      return( *this );
   }

   //--------------------------------------------------------------------------
   Spec Spec::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Spec )Object::Find(( const char* )the_name, OBJ_SPEC ));
   }

   //--------------------------------------------------------------------------
   Spec Spec::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Spec )Object::Find( the_name, OBJ_SPEC ));
   }

   //--------------------------------------------------------------------------
   int Spec::GetIdentifier( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Spec::GetIdentifier()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      const EVO_Spec* spec_ptr = ( const EVO_Spec* )ptr;
      return spec_ptr->GetSpecID();
   }

   //--------------------------------------------------------------------------
   int Spec::GetNumberOfCategories( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Spec::GetNumberOfCategories()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      const EVO_Spec* spec_ptr = ( const EVO_Spec* )ptr;
      return spec_ptr->NumberOfCategories();
   }

   //--------------------------------------------------------------------------
   SpecCategoryInfo Spec::GetCategoryInfo( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Spec::GetCategoryInfo( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return EMPTY;
      }

      const EVO_Spec* spec_ptr = ( const EVO_Spec* )ptr;
      int             num_cat  = spec_ptr->NumberOfCategories();
      if(( the_index < 0 ) || ( num_cat <= the_index ))
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter: index, %d, isn't between 0 and "
                  "%d", the_index, num_cat -1 );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return EMPTY;
      }

      const char*        cat_name      = spec_ptr->GetCategoryName( the_index );
      int                param_offset  = spec_ptr->GetMinIndex( the_index );
      SpecCategoryInfo spec_cat_info = { cat_name, the_index, param_offset };
      return spec_cat_info;
   }

   //--------------------------------------------------------------------------
   SpecCategoryInfo Spec::GetActiveCategory( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Spec::GetActiveCategory()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return EMPTY;
      }

      const EVO_Spec* spec_ptr = ( const EVO_Spec* )ptr;
      int             num_cat  = GetNumberOfCategories();
      int             index    = spec_ptr->GetActiveCategory();
      if(( index < 0 ) || ( num_cat <= index ))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "No active category.",
                          NULL, __FILE__, __LINE__ );
         return EMPTY;
      }

      const char*        cat_name      = spec_ptr->GetCategoryName( index );
      int                param_offset  = spec_ptr->GetMinIndex( index );
      SpecCategoryInfo spec_cat_info = { cat_name, index, param_offset };
      return spec_cat_info;
   }

   //--------------------------------------------------------------------------
   int Spec::GetNumberOfMasks( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Spec::GetNumberOfMasks()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      const EVO_Spec* spec_ptr = ( const EVO_Spec* )ptr;
      return spec_ptr->NumberOfMasks();
   }

   //--------------------------------------------------------------------------
   Mask Spec::GetMask( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Spec::GetMask( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      // ERR0002, Invalid parameter, 0 <= the_idx < Spec::GetNumberOfMasks()
      int num_mask = GetNumberOfMasks();
      if(( the_index < 0 ) || ( num_mask <= the_index ))
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter: index, %d, isn't between 0 and "
                  "%d", the_index, num_mask -1 );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return UTL_VOID;
      }

      const EVO_Spec* spec_ptr = ( const EVO_Spec* )ptr;
      const EVO_Mask* mask_ptr = spec_ptr->GetMask( the_index );
      if( mask_ptr )
      {
         const char* mask_name = mask_ptr->GetName();
         return( Mask( mask_name ));
      }

      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   Mask Spec::GetActiveMask( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Spec::GetActiveMask()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      const EVO_Spec* spec_ptr = ( const EVO_Spec* )ptr;
      const EVO_Mask* mask_ptr = spec_ptr->GetActiveMask();
      if( mask_ptr )
      {
         const char* mask_name = mask_ptr->GetName();
         return( Mask( mask_name ));
      }
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   int Spec::GetNumberOfParameters( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Spec::GetNumberOfParameters()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      const EVO_Spec* spec_ptr = ( const EVO_Spec* )ptr;
      return( spec_ptr->NumberOfParameters() );
   }

   //--------------------------------------------------------------------------
   Parameter Spec::GetParameter( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Spec::GetParameter( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      // ERR0002, Invalid parameter, 0 <= the_idx < Spec::GetNumberOfMasks()
      int num_cat = GetNumberOfParameters();
      if(( the_index < 0 ) || ( num_cat <= the_index ))
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter: index, %d, isn't between 0 and "
                  "%d", the_index, num_cat -1 );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return UTL_VOID;
      }

      const EVO_Spec*      spec_ptr  = ( const EVO_Spec* )ptr;
      const EVO_Parameter* param_ptr = spec_ptr->GetParameter( the_index );
      if( param_ptr )
      {
         const char* param_name = param_ptr->GetName();
         return( Parameter( param_name ));
      }

      return UTL_VOID;
   }

} // namespace UTL
//==============================================================================
