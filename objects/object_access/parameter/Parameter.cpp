////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  Parameter.cpp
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
#include <NewFlow.hxx>
#include <UTLErrorHandler.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <BasicVarInterface.h>

// UTL namespace
namespace UTL
{
   // CONSTANT DECLARATION ****************************************************


   // GLOBAL VARIABLE DECLARATION *********************************************

   // CLASS IMPLEMENTATION ****************************************************

   Parameter::Parameter()
      : Object( OBJ_PARAM, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_PARAM );
   }

   //--------------------------------------------------------------------------
   Parameter::Parameter( const Object& the_ot )
      : Object( OBJ_PARAM, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_PARAM );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Parameter * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Parameter::Parameter( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_PARAM
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_PARAM;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_PARAM,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   Parameter::Parameter( const Parameter& the_ot )
      : Object( OBJ_PARAM, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_PARAM );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Parameter::Parameter( const Parameter& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_PARAM
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_PARAM;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_PARAM,
                                                              the_ot );
   }

    //--------------------------------------------------------------------------
    Parameter::Parameter(const MagicVar & ot)
        : Object(OBJ_PARAM,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_PARAM );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Parameter *)&ot) -> HD);
        HD = utl_ObjHdr::DerivedGetEO( OBJ_PARAM );
        hd.EO.MType  = ohd.EO.MType;
        hd.EO.TypeUL = false;
    }

   //--------------------------------------------------------------------------
   Parameter::Parameter( const StringS& the_name )
      : Object( OBJ_PARAM, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_PARAM );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   Parameter::Parameter( const char* the_name )
      : Object( OBJ_PARAM, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_PARAM );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   Parameter::~Parameter()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   Parameter& Parameter::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Parameter * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Parameter::operator=( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: One of theobject is local.",
                          NULL, __FILE__, __LINE__ );
         return( *this );
      }

      const bool isBasic = hd.EO.IsBasic;
      const bool typeUL  = hd.EO.TypeUL;

      // Clear the BaseSymbol pointer
      // If the assignment fails, the object should be UTL_VOID
      hd.EO.PtrIndex = 0;

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_PARAM,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_PARAM;
      return( *this );
   }

   //--------------------------------------------------------------------------
   Parameter& Parameter::operator=( const Parameter& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Parameter::operator=( const Parameter& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: One of theobject is local.",
                          NULL, __FILE__, __LINE__ );
         return( *this );
      }

      const bool isBasic = hd.EO.IsBasic;
      const bool typeUL  = hd.EO.TypeUL;

      // Clear the BaseSymbol pointer
      // If the assignment fails, the object should be UTL_VOID
      hd.EO.PtrIndex = 0;

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_PARAM,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_PARAM;
      return( *this );
   }

   //--------------------------------------------------------------------------
   Parameter Parameter::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Parameter )Object::Find(( const char* )the_name, OBJ_PARAM ));
   }

   //--------------------------------------------------------------------------
   Parameter Parameter::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Parameter )Object::Find( the_name, OBJ_PARAM ));
   }

   //--------------------------------------------------------------------------
   Spec Parameter::GetSpec( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Parameter::GetSpec()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      const EVO_Parameter* param_ptr = ( const EVO_Parameter* )ptr;
      EVO_Spec*            spec_ptr  = param_ptr->GetParentSpec();
      const char*          name      = NULL;
      if( spec_ptr )
         name = spec_ptr->GetName();
      if( name )
         return( Spec( name ));

      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   int Parameter::GetSpecIndex( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Parameter::GetSpecIndex()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return -1;
      }

      const EVO_Parameter* param_ptr = ( const EVO_Parameter* )ptr;
      EVO_Spec*            spec_ptr  = param_ptr->GetParentSpec();
      if( spec_ptr )
         return spec_ptr->FindParameterIndex( param_ptr );

      return -1;
   }

   //--------------------------------------------------------------------------
   VarTypeS Parameter::GetType( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Parameter::GetType()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return SV_TYPE_NONE;
      }

      const EVO_Parameter* param_ptr = ( const EVO_Parameter* )ptr;
      const ExprType&      type      = param_ptr->GetParameterType();
      ExprFundementalType  ftype     = type.GetType();
      switch( ftype )
      {
///??????  Wait for Diana utility on converting from ExprFundementalType to
///SV_TYPE
         
         case EXPR_INTEGER:
            return SV_INT;
         case EXPR_BOOLEAN:
            return SV_BOOL;
         case EXPR_STRING:
            return SV_STRING;
         case EXPR_PIN:
            return SV_PIN;
         case EXPR_ENUM:
            return SV_ENUM;
         case EXPR_REAL:
         case EXPR_ANY_REAL:
            return SV_FLOAT;
         default:
            break;
      }
      return SV_TYPE_NONE;
   }

   //--------------------------------------------------------------------------
   bool Parameter::SetMeasureValue( const BasicVar &Value)
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Parameter::SetMeasureValue(Value)" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL, __FILE__, __LINE__ );
         return false;
      }

      const EVO_Parameter* param_ptr = ( const EVO_Parameter* )ptr;
      Expr *ee = param_ptr -> GetExpr(EVO_Parameter::MEASURED);
      if (ee != NULL) {
         if (!ee -> IsStatusFlagSet(HAS_POUND)) {		// need to do the initial insert of the #
            const char *str = ee -> GetString();
            if ((str == NULL) || (strlen(str) < 1))
               ee -> Change("#");
         }
         return BasicVarToOutputExpr(Value, *ee);
      }
      return false;
   }

   //--------------------------------------------------------------------------
   bool Parameter::SetParameterValue(const StringS& CatName, const ParamMaskTypeS& Type, const StringS &Value)
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Parameter::SetParameterValue(CatName, Type, Value)" );
      if (EVO_Flow::IsDoingOnLoadFlow() == FALSE) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Method not supported outside of OnLoad Flow", NULL, __FILE__, __LINE__);
         return false;
      }
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL, __FILE__, __LINE__);
         return false;
      }
      if ((Type < PARAM_MIN) || (Type > PARAM_MAX)) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Type Parameter", NULL, __FILE__, __LINE__);
         return false;
      }
      EVO_Parameter* param_ptr = (EVO_Parameter *)ptr;
      EVO_Spec* spec_ptr = param_ptr->GetParentSpec();
      int num_cat = (spec_ptr != NULL) ? spec_ptr->NumberOfCategories() : 0;
      int cat_index = -1;
      for(int ii = 0; ii < num_cat; ii++) {
         const char* cat_name = (param_ptr->GetCategoryName(ii)).GetString();
         if ((cat_name != NULL) && (CatName == cat_name)) {
            cat_index = ii;
            break;
         }
      }
      if (cat_index < 0) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid CatName Parameter", NULL, __FILE__, __LINE__ );
         return false;
      }
      int mask_index = (Type == PARAM_MIN) ? EVO_Parameter::MINIMUM : (Type == PARAM_MAX) ? EVO_Parameter::MAXIMUM : EVO_Parameter::TYPICAL;
      int index = param_ptr->ParamIndex(mask_index, cat_index);
      Expr* expr_ptr = param_ptr -> GetExpr(index);
      if (expr_ptr == NULL)
         expr_ptr = param_ptr -> AllocExpr(index);
      if (expr_ptr != NULL)
         if (expr_ptr -> Change((const char *)Value))
            return true;
      return false;
   }

   bool Parameter::SetParameterValue(int cat_index, const ParamMaskTypeS& Type, const StringS &Value)
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Parameter::SetParameterValue(CatNum, Type, Value)" );
      if (EVO_Flow::IsDoingOnLoadFlow() == FALSE) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Method not supported outside of OnLoad Flow", NULL, __FILE__, __LINE__);
         return false;
      }
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL, __FILE__, __LINE__);
         return false;
      }
      if ((Type < PARAM_MIN) || (Type > PARAM_MAX)) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Type Parameter", NULL, __FILE__, __LINE__);
         return false;
      }
      EVO_Parameter* param_ptr = (EVO_Parameter *)ptr;
      EVO_Spec* spec_ptr = param_ptr->GetParentSpec();
      int num_cat = (spec_ptr != NULL) ? spec_ptr->NumberOfCategories() : 0;
      if ((cat_index < 0) || (cat_index >= num_cat)) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid CatNum Parameter", NULL, __FILE__, __LINE__ );
         return false;
      }
      int mask_index = (Type == PARAM_MIN) ? EVO_Parameter::MINIMUM : (Type == PARAM_MAX) ? EVO_Parameter::MAXIMUM : EVO_Parameter::TYPICAL;
      int index = param_ptr->ParamIndex(mask_index, cat_index);
      Expr* expr_ptr = param_ptr -> GetExpr(index);
      if (expr_ptr == NULL)
         expr_ptr = param_ptr -> AllocExpr(index);
      if (expr_ptr != NULL)
         if (expr_ptr -> Change((const char *)Value))
            return true;
      return false;
   }

   //--------------------------------------------------------------------------
   StringS Parameter::GetUnits( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Parameter::GetUnits()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return NULL;
      }

      const EVO_Parameter* obj = ( const EVO_Parameter* )ptr;
      if( obj )
      {
         const ExprType& type = obj->GetParameterType();
         return StringS( type.PrintAnyUnit() );
      }
      return NULL;
   }

   //--------------------------------------------------------------------------
   Expression Parameter::GetExpression( const ParamMaskTypeS& the_type ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Parameter::GetExpression( const ParamMaskTypeS& )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      if(( the_type < PARAM_MIN ) || ( PARAM_MEAS < the_type ))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      const EVO_Parameter* obj = ( const EVO_Parameter* )ptr;
      if( obj )
      {
         int index = 0;
         switch( the_type )
         {
            case PARAM_MIN:
               index = EVO_Parameter::MINIMUM;
               break;

            case PARAM_TYP:
               index = EVO_Parameter::TYPICAL;
               break;

            case PARAM_MAX:
               index = EVO_Parameter::MAXIMUM;
               break;

            case PARAM_SELECTED:
               index = EVO_Parameter::SELECTED;
               break;

            case PARAM_MEAS:
               index = EVO_Parameter::MEASURED;
               break;

            default:
               index = 0;
               break;
         }
         if( index < 0 ) // index must be negative, i.e. not specific
         {
            Expr* expr_ptr = obj->GetExpr( index );
            if( expr_ptr )
            {
               Expression expr = Expression::Find( expr_ptr->GetName() );
               return expr;
            }
         }
      }
      return UTL_VOID;
   }

   const char * ParamMaskString(PARAM_MASK_TYPE val)
   {
      switch(val)
      {
         case PARAM_MIN: return "PARAM_MIN";
         case PARAM_TYP: return "PARAM_TYP";
         case PARAM_MAX: return "PARAM_MAX";
         case PARAM_SELECTED: return "PARAM_SELECTED";
         case PARAM_MEAS: return "PARAM_MEAS";
         case PARAM_NO_MASK_TYPE: return "PARAM_NO_MASK_TYPE";
      }
      return "UNKNOWN_PARAM_MASK_TYPE";
   }

   //--------------------------------------------------------------------------
   Expression Parameter::GetExpression( const StringS&        the_name,
                                        const ParamMaskTypeS& the_type ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Parameter::GetExpression( const StringS&, const ParamMaskTypeS& )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      if(( the_type < PARAM_MIN ) || ( PARAM_SELECTED < the_type ))
      {
         char err_str[256];
         sprintf( err_str, "Invalid Parameter: Only allowed %s to %s, but %s "
                  "is given.", ParamMaskString(PARAM_MIN), ParamMaskString(PARAM_SELECTED),
                  (const char*)the_type.GetEnumName() );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return UTL_VOID;
      }

      if( !the_name.Valid() || ( the_name.Length() <= 0 ))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                          "name isn't valid or name is null.", NULL, __FILE__,
                          __LINE__ );
         return UTL_VOID;
      }

      const EVO_Parameter* param_ptr = ( const EVO_Parameter* )ptr;
      EVO_Spec* spec_ptr = param_ptr->GetParentSpec();
      int num_cat  = ( spec_ptr ? spec_ptr->NumberOfCategories() : 0 );
      for( int ii = 0; ii < num_cat; ++ii )
      {
         const char* cat_name = ( param_ptr->GetCategoryName( ii )).GetString();
         if( cat_name && ( the_name == cat_name ))
         {
            int mask_index = TR_NO_INT;
            switch( the_type )
            {
               case PARAM_MIN:
                  mask_index = EVO_Parameter::MINIMUM;
                  break;
                  
               case PARAM_TYP:
                  mask_index = EVO_Parameter::TYPICAL;
                  break;

               case PARAM_MAX:
                  mask_index = EVO_Parameter::MAXIMUM;
                  break;

               case PARAM_SELECTED:
                  mask_index = param_ptr->GetExpr( EVO_Parameter::MASK )->GetIntValue();
                  break;

               default:
                  break;
            }
            int index = param_ptr->ParamIndex( mask_index, ii );
            Expr* expr_ptr = param_ptr->GetExpr( index );
            if( expr_ptr )
            {
               Expression expr = Expression::Find( expr_ptr->GetName() );
               return expr;
            }
         } // found the same name
      } // for

//       char err_str[256] = "";
//       sprintf( err_str, "Invalid Parameter: name, %s, was not found.",
//                (const char*)the_name );
//       UTL_ReportError( UTL_ERR_GENERIC_WARNING, err_str, NULL, __FILE__,
//                        __LINE__ );
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   Expression Parameter::GetExpression( int                   the_num,
                                        const ParamMaskTypeS& the_type ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Parameter::GetExpression( int, const ParamMaskTypeS& )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      if(( the_type < PARAM_MIN ) || ( PARAM_SELECTED < the_type ))
      {
         char err_str[256];
         sprintf( err_str, "Invalid Parameter: Only allowed %s to %s, but %s "
                  "is given.", ParamMaskString(PARAM_MIN), ParamMaskString(PARAM_SELECTED),
                  (const char*)the_type.GetEnumName() );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                          __LINE__ );
         return UTL_VOID;
      }

      const EVO_Parameter* param_ptr = ( const EVO_Parameter* )ptr;
      int mask_index = TR_NO_INT;
      switch( the_type )
      {
         case PARAM_MIN:
            mask_index = EVO_Parameter::MINIMUM;
            break;

         case PARAM_TYP:
            mask_index = EVO_Parameter::TYPICAL;
            break;

         case PARAM_MAX:
            mask_index = EVO_Parameter::MAXIMUM;
            break;

         case PARAM_SELECTED:
            mask_index = param_ptr->GetExpr( EVO_Parameter::MASK )->GetIntValue();
            break;

         default:
            break;
      }
      int index = param_ptr->ParamIndex( mask_index, the_num );
      Expr* expr_ptr = param_ptr->GetExpr( index );
      if( expr_ptr )
      {
         Expression expr = Expression::Find( expr_ptr->GetName() );
         return expr;
      }

      char err_str[256] = "";
      if( mask_index == TR_NO_INT )
         sprintf( err_str, "Invalid Parameter: ParamMaskTypeS, %s, is "
                  "resolved to TR_NO_INT.",
                  (const char*)the_type.GetEnumName() );
      else
         sprintf( err_str, "Invalid Parameter: Given parameter, %d, %s, is "
                  "resolved to no expression parameter.", the_num, 
                  (const char*)the_type.GetEnumName() );
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, err_str, NULL, __FILE__,
                       __LINE__ );
      return UTL_VOID;
   }
} // namespace UTL
//=============================================================================
