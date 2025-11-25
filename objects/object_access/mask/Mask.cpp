////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  Mask.cpp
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

   // CLASS IMPLEMENTATION ****************************************************

   Mask::Mask()
      : Object( OBJ_MASK, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_MASK );
   }

   //--------------------------------------------------------------------------
   Mask::Mask( const Object& the_ot )
      : Object( OBJ_MASK, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_MASK );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Mask * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Mask::Mask( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_MASK
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_MASK;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_MASK,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   Mask::Mask( const Mask& the_ot )
      : Object( OBJ_MASK, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_MASK );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Mask::Mask( const Mask& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_MASK
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_MASK;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_MASK,
                                                              the_ot );
   }

    //--------------------------------------------------------------------------
    Mask::Mask(const MagicVar & ot)
        : Object(OBJ_MASK,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_MASK );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Mask *)&ot) -> HD);
        HD = utl_ObjHdr::DerivedGetEO( OBJ_MASK );
        hd.EO.MType  = ohd.EO.MType;
        hd.EO.TypeUL = false;
    }

   //--------------------------------------------------------------------------
   Mask::Mask( const StringS& the_name )
      : Object( OBJ_MASK, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_MASK );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   Mask::Mask( const char* the_name )
      : Object( OBJ_MASK, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_MASK );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   Mask::~Mask()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   Mask& Mask::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Mask * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Mask::operator=( const Object& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_MASK,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_MASK;
      return( *this );
   }

   //--------------------------------------------------------------------------
   Mask& Mask::operator=( const Mask& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Mask::operator=( const Mask& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_MASK,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_MASK;
      return( *this );
   }

   //--------------------------------------------------------------------------
   Mask Mask::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Mask )Object::Find(( const char* )the_name, OBJ_MASK ));
   }

   //--------------------------------------------------------------------------
   Mask Mask::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Mask )Object::Find( the_name, OBJ_MASK ));
   }

   //--------------------------------------------------------------------------
   int Mask::GetIdentifier( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Mask::GetIdentifier()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                          NULL, __FILE__, __LINE__ );
         return 0;
      }

      const EVO_Mask* mask_ptr = ( const EVO_Mask* )ptr;
      return mask_ptr->GetMaskID();
   }

   //--------------------------------------------------------------------------
   ParamMaskTypeS Mask::GetDefaultMask( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Mask::GetDefaultMask()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                          NULL, __FILE__, __LINE__ );
         return PARAM_NO_MASK_TYPE;
      }

      const EVO_Mask* mask_ptr = ( const EVO_Mask* )ptr;
      int index = mask_ptr->GetDefaultMask();
      switch( index )
      {
         case EVO_Parameter::MINIMUM:
            return PARAM_MIN;

         case EVO_Parameter::TYPICAL:
            return PARAM_TYP;

         case EVO_Parameter::MAXIMUM:
            return PARAM_MAX;

         case EVO_Parameter::SELECTED:
            return PARAM_SELECTED;

         case EVO_Parameter::MEASURED:
            return PARAM_MEAS;

         default:
            break;
      }
      return PARAM_NO_MASK_TYPE;
   }

   //--------------------------------------------------------------------------
   int Mask::GetNumberOfParameters( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Mask::GetNumberOfParameters()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                          NULL, __FILE__, __LINE__ );
         return 0;
      }

      const EVO_Mask* mask_ptr = ( const EVO_Mask* )ptr;
      return mask_ptr->GetNumParameterMasks();
   }

   //--------------------------------------------------------------------------
   int Mask::FindParameter( const Parameter& the_param ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Mask::FindParameter( const Parameter& )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                          NULL, __FILE__, __LINE__ );
         return -1;
      }

      if( !the_param.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.",
                          NULL, __FILE__, __LINE__ );
         return -1;
      }

      const utl_ObjHdr&    param_hd  = utl_ObjectAccessor::instance().GetHdr(( const Object& )the_param );
      const EVO_Parameter* param_ptr = (const EVO_Parameter*)utl_ObjectAccessor::instance().GetSymbol( param_hd );
      if( param_ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter", NULL,
                          __FILE__, __LINE__ );
         return -1;
      }
      
      EVO_Mask* mask_ptr = ( EVO_Mask* )ptr;
      return mask_ptr->FindPMaskIndex( param_ptr );
   }

   //--------------------------------------------------------------------------
   Parameter Mask::GetParameter( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Mask::GetParameter( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      // ERR0002, Invalid parameter, index: 0 - Mask::GetNumberOfParameters()
      int num_param = GetNumberOfParameters();
      if(( the_index < 0 ) || ( num_param <= the_index ))
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter: index, %d, isn't between 0 and "
                  "%d", the_index, num_param -1 );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return UTL_VOID;
      }

      const EVO_Mask*    mask_ptr  = ( const EVO_Mask* )ptr;
      EVO_ParameterMask* pmask_ptr = mask_ptr->GetParameterMask( the_index );
      if( pmask_ptr )
      {
         EVO_Parameter* param_ptr  = pmask_ptr->GetParam();
         const char*    param_name = param_ptr->GetName();
         if( param_name && param_name[0] )
         {
            Parameter param( param_name );
            return param;
         }
      }
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   ParamMaskTypeS Mask::GetMask( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Mask::GetMask( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                          NULL, __FILE__, __LINE__ );
         return PARAM_NO_MASK_TYPE;
      }

      // ERR0002, Invalid parameter, index: 0 - Mask::GetNumberOfParameters()
      int num_param = GetNumberOfParameters();
      if(( the_index < 0 ) || ( num_param <= the_index ))
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter: index, %d, isn't between 0 and "
                  "%d", the_index, num_param -1 );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return PARAM_NO_MASK_TYPE;
      }

      const EVO_Mask*    mask_ptr  = ( const EVO_Mask* )ptr;
      EVO_ParameterMask* pmask_ptr = mask_ptr->GetParameterMask( the_index );
      if( pmask_ptr )
      {
         int index = pmask_ptr->GetMask();
         if( index > 0 )
            index = EVO_Parameter::GetSubcategory( index );
         switch( index )
         {
            case EVO_Parameter::MINIMUM:
               return PARAM_MIN;

            case EVO_Parameter::TYPICAL:
               return PARAM_TYP;

            case EVO_Parameter::MAXIMUM:
               return PARAM_MAX;

            case EVO_Parameter::SELECTED:
               return PARAM_SELECTED;

            case EVO_Parameter::MEASURED:
               return PARAM_MEAS;

            default:
               break;
         }
      }
      return PARAM_NO_MASK_TYPE;
   }

   //--------------------------------------------------------------------------
   int Mask::GetMaskCategory( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Mask::GetMaskCategory( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                          NULL, __FILE__, __LINE__ );
         return -1;
      }

      // ERR0002, Invalid parameter, index: 0 - Mask::GetNumberOfParameters()
      int num_param = GetNumberOfParameters();
      if(( the_index < 0 ) || ( num_param <= the_index ))
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter: index, %d, isn't between 0 and "
                  "%d", the_index, num_param -1 );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return -1;
      }

      const EVO_Mask*    mask_ptr  = ( const EVO_Mask* )ptr;
      EVO_ParameterMask* pmask_ptr = mask_ptr->GetParameterMask( the_index );
      if( pmask_ptr )
      {
         int mask = pmask_ptr->GetMask();
         if( mask < 0 ) // no specific category
            return -1;
         else
            return mask / EVO_Parameter::NumSubcategories();
      }
      return -1;
   }

   //--------------------------------------------------------------------------
   void Mask::ChangeMask( int the_index, const ParamMaskTypeS& the_value )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Mask::ChangeMask( int, const ParamMaskTypeS& )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // ERR0002, Invalid parameter, index: 0 - Mask::GetNumberOfParameters()
      int num_param = GetNumberOfParameters();
      if(( the_index < 0 ) || ( num_param <= the_index ))
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter: index, %d, isn't between 0 and "
                  "%d", the_index, num_param -1 );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return;
      }

      EVO_Mask*          mask_ptr  = ( EVO_Mask* )ptr;
      EVO_ParameterMask* pmask_ptr = mask_ptr->GetParameterMask( the_index );
      if( !pmask_ptr )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No ParameterMask object.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      EVO_Parameter* param_ptr = pmask_ptr->GetParam();
      if( !param_ptr )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Parameter object.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      int mask = EVO_Parameter::NO_PARAM_EXPR;
      switch( the_value )
      {
         case PARAM_MIN:
            mask = EVO_Parameter::MINIMUM;
            break;

         case PARAM_TYP:
            mask = EVO_Parameter::TYPICAL;
            break;

         case PARAM_MAX:
            mask = EVO_Parameter::MAXIMUM;
            break;

         case PARAM_SELECTED:
            mask = EVO_Parameter::SELECTED;
            break;

         case PARAM_MEAS:
            mask = EVO_Parameter::MEASURED;
            break;

         default:
            break;
      }
      mask_ptr->ChangeMask( param_ptr, mask );
   }

   //--------------------------------------------------------------------------
   void Mask::ChangeMask( int the_index, const ParamMaskTypeS& the_value,
                          int the_catNum )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Mask::ChangeMask( int, const ParamMaskTypeS&, int )" );
      if(( the_catNum < 0 ) ||
         ( the_value == PARAM_MEAS ) ||
         ( the_value == PARAM_SELECTED ))
         return ChangeMask( the_index, the_value );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // ERR0002, Invalid parameter, index:   0 - Mask::GetNumberOfParameters()
      int num_param = GetNumberOfParameters();
      if(( the_index < 0 ) || ( num_param <= the_index ))
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter: index, %d, isn't between 0 and "
                  "%d", the_index, num_param -1 );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return;
      }

      EVO_Mask*          mask_ptr  = ( EVO_Mask* )ptr;
      EVO_ParameterMask* pmask_ptr = mask_ptr->GetParameterMask( the_index );
      if( !pmask_ptr )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No ParameterMask object.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      EVO_Parameter* param_ptr = pmask_ptr->GetParam();
      if( !param_ptr )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Parameter object.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      EVO_Spec* spec_ptr = param_ptr->GetParentSpec();
      if( !spec_ptr )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Spec object.",
                          NULL, __FILE__, __LINE__ );
         return;
      }
      
      // ERR0002, Invalid parameter,
      int num_cat = spec_ptr->NumberOfCategories();
      if( num_cat <= the_catNum )
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter: category index, %d, isn't "
                  "between 0 and %d.", the_catNum, num_cat );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return;
      }

      EVO_Parameter::ParamExpression mask = EVO_Parameter::NO_PARAM_EXPR;
      switch( the_value )
      {
         case PARAM_MIN:
            mask = EVO_Parameter::MINIMUM;
            break;

         case PARAM_TYP:
            mask = EVO_Parameter::TYPICAL;
            break;

         case PARAM_MAX:
            mask = EVO_Parameter::MAXIMUM;
            break;

         default:
            break;
      }
      if( mask != EVO_Parameter::NO_PARAM_EXPR )
      {
         int mask_index = EVO_Parameter::ParamIndex( mask, the_catNum );
         mask_ptr->ChangeMask( param_ptr, mask_index );
      }
   }

   //--------------------------------------------------------------------------
   int Mask::GetNumberOfSpecs( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Mask::GetNumberOfSpecs()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                          NULL, __FILE__, __LINE__ );
         return 0;
      }

      const EVO_Mask* mask_ptr = ( const EVO_Mask* )ptr;
      return mask_ptr->NumberOfSpecs();
   }

   //--------------------------------------------------------------------------
   Spec Mask::GetSpec( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Mask::GetSpec( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                          NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      // ERR0002, Invalid parameter, index:   0 - Mask::GetNumberOfSpecs()
      int num_spec = GetNumberOfSpecs();
      if(( the_index < 0 ) || ( num_spec <= the_index ))
      {
         char err_str[256] = "";
         sprintf( err_str, "Invalid Parameter: index, %d, isn't between 0 and "
                  "%d", the_index, num_spec -1 );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return UTL_VOID;
      }

      const EVO_Mask* mask_ptr = ( const EVO_Mask* )ptr;
      const EVO_Spec* spec_ptr = mask_ptr->GetSpec( the_index );
      if( spec_ptr )
      {
         const char* spec_name = spec_ptr->GetName();
         Spec spec( spec_name );
         return spec;
      }
      return UTL_VOID;
   }

} // namespace UTL
//==============================================================================
