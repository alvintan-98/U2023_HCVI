////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  FunctionCall.cpp
// Created: Friday February 01, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/02/01       Initial implementation, rajanee_UTL_118654
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <UTL_FunctionCall.h>
#include <UTLErrorHandler.hxx>
#include <TestProg.hxx>
#include <UTL_MidData.h>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <VarSupport.h>
#include <ExternalVarSupport.h>
#include <BasicVarInterface.h>

using namespace std;

// UTL namespace
namespace UTL
{
   // CONSTANT DECLARATION ****************************************************


   // GLOBAL VARIABLE DECLARATION *********************************************

   // FILE STATIC HELPER FUNCTIONS ********************************************
   const UTL_FunctionCall* GetUTLFunctionCall(const hdr_handle &HD)
   {
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return NULL;
      }
      return ( const UTL_FunctionCall* )ptr;
   }

   UTL_FunctionCall* GetUTLFunctionCall(hdr_handle &HD)
   {
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return NULL;
      }
      return ( UTL_FunctionCall* )ptr;
   }

   // CLASS IMPLEMENTATION ****************************************************

   FunctionCall::FunctionCall()
      : Object( OBJ_FUNCTION_CALL, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FUNCTION_CALL );
   }

   //--------------------------------------------------------------------------
   FunctionCall::FunctionCall( const Object& the_ot )
      : Object( OBJ_FUNCTION_CALL, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FUNCTION_CALL );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( FunctionCall * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "FunctionCall::FunctionCall( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_FUNCTION_CALL
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_FUNCTION_CALL;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_FUNCTION_CALL,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   FunctionCall::FunctionCall( const FunctionCall& the_ot )
      : Object( OBJ_FUNCTION_CALL, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FUNCTION_CALL );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "FunctionCall::FunctionCall( const FunctionCall& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_FUNCTION_CALL
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_FUNCTION_CALL;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_FUNCTION_CALL,
                                                              the_ot );
   }

    //--------------------------------------------------------------------------
    FunctionCall::FunctionCall(const MagicVar & ot)
        : Object(OBJ_FUNCTION_CALL,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_FUNCTION_CALL );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const FunctionCall *)&ot) -> HD);
        hd.EO.MType = ohd.EO.MType;
        hd.EO.PtrIndex = ohd.EO.PtrIndex;
        hd.EO.TypeUL = false;
    }

   //--------------------------------------------------------------------------
   FunctionCall::FunctionCall( const StringS& the_name )
      : Object( OBJ_FUNCTION_CALL, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FUNCTION_CALL );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   FunctionCall::FunctionCall( const char* the_name )
      : Object( OBJ_FUNCTION_CALL, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_FUNCTION_CALL );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   FunctionCall::~FunctionCall()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   FunctionCall& FunctionCall::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( FunctionCall * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "FunctionCall::operator=( const Object& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_FUNCTION_CALL,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_FUNCTION_CALL;
      return( *this );
   }

   //--------------------------------------------------------------------------
   FunctionCall& FunctionCall::operator=( const FunctionCall& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "FunctionCall::operator=( const FunctionCall& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_FUNCTION_CALL,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_FUNCTION_CALL;
      return( *this );
   }

   //--------------------------------------------------------------------------
   FunctionCall FunctionCall::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( FunctionCall )Object::Find(( const char* )the_name, OBJ_FUNCTION_CALL ));
   }

   //--------------------------------------------------------------------------
   FunctionCall FunctionCall::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( FunctionCall )Object::Find( the_name, OBJ_FUNCTION_CALL ));
   }

   //--------------------------------------------------------------------------
   StringS FunctionCall::GetExecName() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FunctionCall::GetNumberOfParameters" );

      StringS execName("");
      const UTL_FunctionCall* obj = GetUTLFunctionCall(HD);
      if (obj != NULL) {
        const char *funcName = obj->GetFunctionName();
        if (funcName != NULL)
          execName = funcName;
      }
      return execName;
   }

   //--------------------------------------------------------------------------
   int FunctionCall::GetNumberOfParameters( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FunctionCall::GetNumberOfParameters" );

      int numParams = 0;
      const UTL_FunctionCall* obj = GetUTLFunctionCall(HD);
      if (obj != NULL)
        numParams = obj->GetNumParams();

      return numParams;
   }

   //--------------------------------------------------------------------------
   BasicVar FunctionCall::GetParameter( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
     BasicVar param;

     const UTL_FunctionCall* obj = GetUTLFunctionCall(HD);
     if (obj != NULL) {
       Expr *expr = obj->GetParam(the_index);
       if (expr != NULL) {
         // set up the basic var type and config -- this is necessary in order for the 
         // translator to work properly
         UTL_SV_Helpers::SetupBasicVarHdr(param, obj->GetParamSVType(the_index), 
                             obj->GetParamSVConfig(the_index));
         ExprToBasicVar( *expr, param, EV_CURTP->GetEnabledSites(),
                         obj->GetParamTypeInfo(the_index) );
       }
     }

     return param;
   }

   //--------------------------------------------------------------------------
   VarTypeS FunctionCall::GetParameterType( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FunctionCall::GetParameterType( int )" );
      SV_TYPE pType = SV_TYPE_NONE;
      const UTL_FunctionCall* obj = GetUTLFunctionCall(HD);
      if (obj != NULL)
        pType = obj->GetParamSVType(the_index);
      return pType;
   }

   //--------------------------------------------------------------------------
   // Helper for GetParameterTypeName and GetReturnTypeName
   // The typeStrForEnum being passed in is what the UTL_FunctionCall object returned.
   // We only use that for the enum case.
   static StringS GetTypeName(SV_TYPE svType, const char *typeStrForEnum)
   {
     string typeString;
     bool typeGood = true;
     switch (svType) {
       case SV_INT:       typeString = "int"; break;
       case SV_UINT:      typeString = "unsigned"; break;
       case SV_FLOAT:     typeString = "double"; break;
       case SV_BOOL:      typeString = "bool"; break;
       case SV_STRING:    typeString = "string"; break;
       case SV_PIN:       typeString = "pin"; break;
       case SV_TYPE_NONE: typeString = "none"; break;
       case SV_ENUM: 
       {
         // The Mid utility below strips off the enum template syntax and any
         // namespace references, e.g. EnumS<UTL::TM_RESULT> becomes TM_RESULT.
         typeGood = UTL_MidUtil::GetExprEnumName(typeStrForEnum, typeString, false);
         break;
       }
       default: break;
     }
     
     StringS stringS;
     if (typeGood) stringS = typeString.c_str();

     return stringS;
   }

   //--------------------------------------------------------------------------
   StringS FunctionCall::GetParameterTypeName( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
     UTL_ErrorTrace trace( "FunctionCall::GetParameterTypeName()" );
     StringS typeName;
     const UTL_FunctionCall* obj = GetUTLFunctionCall(HD);
     if (obj != NULL)
       typeName = 
         GetTypeName(obj->GetParamSVType(the_index),obj->GetParamTypeStr(the_index));

     return typeName;
   }

   //--------------------------------------------------------------------------
   VarConfigS FunctionCall::GetParameterConfig( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FunctionCall::GetParameterConfig( int )" );
      SV_CONFIG pConfig = SV_CONFIG_NONE;
      const UTL_FunctionCall* obj = GetUTLFunctionCall(HD);
      if (obj != NULL)
        pConfig = obj->GetParamSVConfig(the_index);

      return pConfig;
   }

   //--------------------------------------------------------------------------
   void FunctionCall::SetParameter( int ParamIndex, const StringS &Value )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "FunctionCall::SetParameter( int, const StringS& )" );
      if( !Value.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Value is not a valid StringS",
                          NO_SITES,  Value, __FILE__, __LINE__ );
         return;
      }
      UTL_FunctionCall* obj = GetUTLFunctionCall(HD);
      if (obj != NULL) {
        int numParams = obj->GetNumParams();
        if (ParamIndex < 0 || ParamIndex >= numParams) {
          UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "ParamIndex is out of range",
                           NO_SITES, IntS(ParamIndex), __FILE__, __LINE__ );
          return;
        }
        if (obj->ParamIsArray(ParamIndex)) {
          UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "ParamIndex is an ArrayOf",
                           NO_SITES, IntS(ParamIndex), __FILE__, __LINE__ );
          return;
        }
        bool status = obj->ChangeParamExpr(Value, ParamIndex);
        if (!status)
          // for now just assume that if the Change failed, then the Value doesn't
          // have the right type or some other expr mismatch
          UTL_ReportError( UTL_ERR_INVALID_PARAMETER, 
                           "SetParameter failed - not a valid Value",
                           NO_SITES,  Value, __FILE__, __LINE__ );
      }
   }

   //--------------------------------------------------------------------------
   void FunctionCall::SetParameter( int ParamIndex, int ArrayOfElem, 
                                    const StringS &Value )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "FunctionCall::SetParameter( int, int, const StringS& )" );
      if( !Value.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Value is not a valid StringS",
                          NO_SITES,  Value, __FILE__, __LINE__ );
         return;
      }
      UTL_FunctionCall* obj = GetUTLFunctionCall(HD);
      if (obj != NULL) {
        int numParams = obj->GetNumParams();
        if (ParamIndex < 0 || ParamIndex >= numParams) {
          UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "ParamIndex is out of range",
                           NO_SITES, IntS(ParamIndex), __FILE__, __LINE__ );
          return;
        }
        if (!obj->ParamIsArray(ParamIndex)) {
          UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "ParamIndex is not an ArrayOf",
                           NO_SITES, IntS(ParamIndex), __FILE__, __LINE__ );
          return;
        }
        int arrayLen = obj->GetParamArrayLen(ParamIndex);
        if (ArrayOfElem < 0 || ArrayOfElem>= arrayLen) {
          UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "ArrayOfElem is out of range",
                           NO_SITES, IntS(ArrayOfElem), __FILE__, __LINE__ );
          return;
        }

        bool status = obj->ChangeParamExpr(Value, ParamIndex, ArrayOfElem);
        if (!status)
          // for now just assume that if the Change failed, then the Value doesn't
          // have the right type or some other expr mismatch
          UTL_ReportError( UTL_ERR_INVALID_PARAMETER, 
                           "SetParameter failed - not a valid Value",
                           NO_SITES,  Value, __FILE__, __LINE__ );
      }
   }

   //--------------------------------------------------------------------------
   VarTypeS FunctionCall::GetReturnType( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FunctionCall::GetReturnType()" );
      SV_TYPE rType = SV_TYPE_NONE;
      const UTL_FunctionCall* obj = GetUTLFunctionCall(HD);
      if (obj != NULL)
        rType = obj->GetReturnSVType();

      return rType;
   }

   //--------------------------------------------------------------------------
   StringS FunctionCall::GetReturnTypeName( void ) const
   { UTL_TRACE_OBJECTS_CONST();
     UTL_ErrorTrace trace( "FunctionCall::GetReturnTypeName()" );
     StringS typeName;
     const UTL_FunctionCall* obj = GetUTLFunctionCall(HD);
     if (obj != NULL)
       typeName = GetTypeName(obj->GetReturnSVType(),obj->GetReturnTypeStr());

     return typeName;
   }

   //--------------------------------------------------------------------------
   VarConfigS FunctionCall::GetReturnConfig( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FunctionCall::GetReturnConfig()" );
      SV_CONFIG rConfig = SV_CONFIG_NONE;
      const UTL_FunctionCall* obj = GetUTLFunctionCall(HD);
      if (obj != NULL)
        rConfig = obj->GetReturnSVConfig();

      return rConfig;
   }

   //--------------------------------------------------------------------------
   bool FunctionCall::Valid() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "FunctionCall::Valid()" );

      bool valid = Object::Valid();
      if (valid)
      {
          const UTL_FunctionCall* obj = GetUTLFunctionCall(HD);
          if (obj != NULL)
            valid = obj->Valid();
      }

      return valid;
   }

   //--------------------------------------------------------------------------
   BasicVar FunctionCall::Execute( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "FunctionCall::Valid()" );

      BasicVar retValue;
      UTL_FunctionCall* obj = GetUTLFunctionCall(HD);
      if (obj != NULL  &&  obj->Valid()) {
        // execute the function call and get its return value
        obj->Execute();
        const Expr *retExpr = obj->GetReturnValueExpr();

        if (retExpr != NULL) {
          // set up the basic var type and config -- this is necessary in order for the 
          // translator to work properly
          UTL_SV_Helpers::SetupBasicVarHdr(retValue, obj->GetReturnSVType(), obj->GetReturnSVConfig());
          ExprToBasicVar( *retExpr, retValue, EV_CURTP->GetEnabledSites(),
                          obj->GetReturnTypeInfo() );
        }
      }

      return retValue;
   }

} // namespace UTL
//==============================================================================
