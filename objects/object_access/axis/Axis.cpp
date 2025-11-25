////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  Axis.cpp
// Created: Wednesday January 23, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/23       Initial implementation, rajanee_UTL_117790
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <EVO_ParameterVariance.hxx>
#include <EVO_ExprVariance.hxx>
#include <Axis.hxx>
#include <ErrorMgmt.hxx>
#include <UTLErrorHandler.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <utl_PinML.h>
#include "cosmos/cosmlib/bitmask/BitMask.h"
#include "cosmos/cosmlib/thread_support/AtomicCounter.h"
#include <BasicVarInterface.h>
#include "utl_Expression.h"

namespace {
   //--------------------------------------------------------------------------
  inline EVO_Axis *getAxisObj(const hdr_handle &HD)
  {
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(utl_ObjHdr::GetHdr(HD));
    if (!ptr)
      UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", 0, __FILE__, __LINE__);
    return static_cast<EVO_Axis *>(ptr);
  }

   //--------------------------------------------------------------------------
   bool validVarIndex(int varIdx, const EVO_Axis *axis, const char *&err, bool set = false)
   {
      const char *setMsg = "Invalid VarIndex. Use SetExpression or SetParameter first "
                           "to create the variance.";
      const char *getMsg = "Invalid VarIndex";
      if (varIdx < 0 || varIdx >= axis->GetNumVariances()) {
         err = (set ? setMsg : getMsg);
         return false;
      }
      return true;
   }

   //--------------------------------------------------------------------------
   bool changeFilter(const PinML &pin, EVO_Axis *axis, int varIdx, const char *&err)
   {
      if (!pin.Valid()) {
         axis->ChangeFilter(varIdx, ""); // clear
         err = "InvalidPin";
         return false;
      }

      const utl_StdHdr &hdr   = reinterpret_cast<const utl_StdHdr &>(pin);
      const utl_PinML  *pgPtr = static_cast<const utl_PinML *>(hdr.IsValid() ? hdr.RD.GetPtr() : 0);

      if (pgPtr) {
          ErrorMgmt errorMgmt( "Change Pin Filter expression" );
          errorMgmt.off();
          if (!axis->ChangeFilter(varIdx, pgPtr->GetExprText().c_str())) {
             axis->ChangeFilter(varIdx, "" ); // clear
             err = "Fail to change Pin Filter";
             return false;
          }
      }
      return true;
   }
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// UTL namespace
namespace UTL
{
   // FORWARD DECLARATION

   std::string utl_FloatMToExprStr(const FloatM & ot, const std::string & units);
   std::string utl_StringMToExprStr(const StringM & ot);

   // CONSTANT DECLARATION ****************************************************


   // GLOBAL VARIABLE DECLARATION *********************************************

   // CLASS IMPLEMENTATION ****************************************************

   Axis::Axis()
      : Object( OBJ_AXIS, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_AXIS );
   }

   //--------------------------------------------------------------------------
   Axis::Axis( const Object& the_ot )
      : Object( OBJ_AXIS, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_AXIS );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Axis * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Axis::Axis( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_AXIS
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_AXIS;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_AXIS,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   Axis::Axis( const Axis& the_ot )
      : Object( OBJ_AXIS, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_AXIS );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Axis::Axis( const Axis& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_AXIS
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_AXIS;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_AXIS,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   Axis::Axis(const MagicVar & ot)
      : Object(OBJ_AXIS,0)
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_AXIS );

      utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
      const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Axis *)&ot) -> HD);
      hd.EO.MType = ohd.EO.MType;
      hd.EO.PtrIndex = ohd.EO.PtrIndex;
      hd.EO.TypeUL = false;
   }

   //--------------------------------------------------------------------------
   Axis::Axis( const StringS& the_name )
      : Object( OBJ_AXIS, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_AXIS );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   Axis::Axis( const char* the_name )
      : Object( OBJ_AXIS, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_AXIS );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   Axis::~Axis()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   Axis& Axis::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Axis * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Axis::Axis( const Object& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_AXIS,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_AXIS;
      return( *this );
   }

   //--------------------------------------------------------------------------
   Axis& Axis::operator=( const Axis& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Axis::Axis( const Axis& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_AXIS,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_AXIS;
      return( *this );
   }

   //--------------------------------------------------------------------------
   Axis Axis::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Axis )Object::Find(( const char* )the_name, OBJ_AXIS ));
   }

   //--------------------------------------------------------------------------
   Axis Axis::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Axis )Object::Find( the_name, OBJ_AXIS ));
   }

   //--------------------------------------------------------------------------
   Axis Axis::Create( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      return Object::Create( NULL, OBJ_AXIS );
   }

   //--------------------------------------------------------------------------
   Axis Axis::Create( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return Object::Create(( const char* )the_name, OBJ_AXIS );
   }

   //--------------------------------------------------------------------------
   Axis Axis::Create( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return Object::Create( the_name, OBJ_AXIS );
   }

   //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   Axis CreateAxis( void )
   {
      return Object::Create( NULL, OBJ_AXIS );
   }

   //--------------------------------------------------------------------------
   Axis CreateAxis( const StringS& the_name )
   {
      return Object::Create(( const char* )the_name, OBJ_AXIS );
   }

   //--------------------------------------------------------------------------
   Axis CreateAxis( const char* the_name )
   {
      return Object::Create( the_name, OBJ_AXIS );
   }

   //--------------------------------------------------------------------------
   int Axis::GetNumberOfVariances( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetNumberOfVariances()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr )
      {
         const EVO_Axis* obj = ( const EVO_Axis* )ptr;
         return obj->GetNumVariances();
      }

      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                       __FILE__, __LINE__ );
      return 0;
   }

   //--------------------------------------------------------------------------
   int Axis::GetNumberOfSteps( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetNumberOfSteps()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr )
      {
         const EVO_Axis* obj = ( const EVO_Axis* )ptr;
         return obj->GetNumberOfSteps();
      }

      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                       __FILE__, __LINE__ );
      return 0;
   }
   
   //--------------------------------------------------------------------------
   void Axis::SetNumberOfSteps( int the_steps )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetNumberOfSteps()" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr )
      {
         // ERR0002, Invalid parameter, must be >= 0
         EVO_Axis* obj = ( EVO_Axis* )ptr;
         obj->ChangeNumberOfSteps( the_steps );
         return;
      }

      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                       __FILE__, __LINE__ );
   }

   //--------------------------------------------------------------------------
   int Axis::GetNumberOfParameters( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetNumberOfParameters()" );
      // converted to expression variance
      return GetNumberOfExpressions(0);
   }

   //--------------------------------------------------------------------------
   int Axis::GetNumberOfParameters( int the_VarIndex ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetNumberOfParameters( int )" );
      // converted to expression variance
      return GetNumberOfExpressions(0);
   }

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   Parameter get_Axis4ParameterRequest( const EVO_Axis* the_axis,
                                        int             the_vindex,
                                        int             the_pindex,
                                        const int       the_where )
   {
      if( the_axis == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, the_where );
         return UTL_VOID;
      }

      if( !(( 0 <= the_vindex ) && ( the_vindex < the_axis->GetNumVariances() )))
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Parameter.", NULL,
                          __FILE__, the_where );
         return UTL_VOID;
      }

      EVO_Variance* var = the_axis->GetVariance( the_vindex );
      if( var == NULL ) return UTL_VOID;

      EVO_ExprVariance *exprVar = var->CastToExprVariance();
      if( exprVar == NULL ) return UTL_VOID;

      if( !(( 0 <= the_pindex ) && ( the_pindex < exprVar->GetNumSendTos() )))
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Parameter.", NULL,
                          __FILE__, the_where );
         return UTL_VOID;
      }

      // convert expression string to parameter and will get an error if can not be converted
      const char *sendto = exprVar->GetSendTo( the_pindex );
      if( sendto == NULL ) return UTL_VOID;
      return Parameter(sendto);
   }

   //--------------------------------------------------------------------------
   Parameter Axis::GetParameter( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetParameter()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      return get_Axis4ParameterRequest(( const EVO_Axis* )ptr, 0, 0, __LINE__ );
   }

   //--------------------------------------------------------------------------
   Parameter Axis::GetParameter( int the_ParamIndex ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetParameter( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      return get_Axis4ParameterRequest(( const EVO_Axis* )ptr, 0, the_ParamIndex, __LINE__ );
   }

   //--------------------------------------------------------------------------
   Parameter Axis::GetParameter( int the_VarIndex, int the_ParamIndex ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetParameter( int, int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      return get_Axis4ParameterRequest(( const EVO_Axis* )ptr, the_VarIndex, the_ParamIndex, __LINE__ );
   }

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   void set_AxisOnParameterRequest( EVO_Axis*        the_axis,
                                    int              the_vindex,
                                    int              the_pindex,
                                    const Parameter& the_param,
                                    const int        the_where )
   {
      // parameter variance is converted to expression variance

      if( the_axis == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, the_where );
         return;
      }

      EVO_Parameter* param = NULL;
      if( the_param.Valid() )
         param = (EVO_Parameter*)utl_ObjectAccessor::instance().GetSymbol(the_param);

      if( param == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, the_where );
         return;
      }

      EVO_Variance* var = NULL;
      if(( 0 <= the_vindex ) && ( the_vindex < the_axis->GetNumVariances() ))
         var = the_axis->GetVariance( the_vindex );
      else if( the_vindex == the_axis->GetNumVariances() )
         var = the_axis->AllocVariance( EVO_Variance::EXPRESSION, the_vindex );

      if( var == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid VarIndex.", NULL,
                          __FILE__, the_where );
         return;
      }

      EVO_ExprVariance *exprVar = var->CastToExprVariance();
      if( exprVar == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid VarIndex.", NULL,
                          __FILE__, the_where );
         return;
      }

      if( !(( 0 <= the_pindex ) && ( the_pindex <= exprVar->GetNumSendTos() )))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid ParamIndex.", NULL,
                          __FILE__, the_where );
         return;
      }

      exprVar->ChangeSendTo(the_pindex, param->GetFullName());
   }

   //--------------------------------------------------------------------------
   void Axis::SetParameter( const Parameter& the_param )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetParameter( const Parameter& )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      if (!hd.EO.IsCreate)
      {
         UTL_ReportError( UTL_ERR_CHANGE_NOT_ALLOWED, "Can not SetParameter on an enVision created Axis.", NULL,
                          __FILE__, __LINE__ );
          return;
      }
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      set_AxisOnParameterRequest(( EVO_Axis* )ptr, 0, 0, the_param, __LINE__ );
   }

   //--------------------------------------------------------------------------
   void Axis::SetParameter( int the_ParamIndex, const Parameter& the_param )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetParameter( int, const Parameter& )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      if (!hd.EO.IsCreate)
      {
         UTL_ReportError( UTL_ERR_CHANGE_NOT_ALLOWED, "Can not SetParameter on an enVision created Axis.", NULL,
                          __FILE__, __LINE__ );
          return;
      }
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      set_AxisOnParameterRequest(( EVO_Axis* )ptr, 0, the_ParamIndex, the_param, __LINE__ );
   }

   //--------------------------------------------------------------------------
   void Axis::SetParameter( int              the_VarIndex, int the_ParamIndex,
                            const Parameter& the_param )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetParameter( int, int, const Parameter& )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      if (!hd.EO.IsCreate)
      {
         UTL_ReportError( UTL_ERR_CHANGE_NOT_ALLOWED, "Can not SetParameter on an enVision created Axis.", NULL,
                          __FILE__, __LINE__ );
          return;
      }
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      set_AxisOnParameterRequest(( EVO_Axis* )ptr, the_VarIndex, the_ParamIndex, the_param, __LINE__ );
   }

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   PinML get_AxisPinFilter( const EVO_Axis* the_axis,
                            int             the_vindex,
                            const int       the_where )
   {
      if( the_axis == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, the_where );
         return UTL_VOID;
      }

      if( !(( 0 <= the_vindex ) && ( the_vindex < the_axis->GetNumVariances() )))
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Parameter.", NULL,
                          __FILE__, the_where );
         return UTL_VOID;
      }

      EVO_Variance* var = the_axis->GetVariance( the_vindex );
      if( var == NULL ) return UTL_VOID;;

      EV_Pgid pgid = var->GetPinFilterPgid();
      return UTL_GetPinMLFromPgid( pgid );
   }
   

   //--------------------------------------------------------------------------
   PinML Axis::GetPinFilter() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetPinFilter()" );
      return get_AxisPinFilter(getAxisObj(HD), 0, __LINE__ );
   }

   //--------------------------------------------------------------------------
   PinML Axis::GetPinFilter( int the_VarIndex ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetPinFilter( int )" );
      return get_AxisPinFilter(getAxisObj(HD), the_VarIndex, __LINE__ );
   }

   //--------------------------------------------------------------------------
   void Axis::SavePinFilter( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::SavePinFilter()" );
      EVO_Axis *axis = getAxisObj(HD);
      if (axis)
         axis->SaveFilter(0);
   }

   //--------------------------------------------------------------------------
   void Axis::SavePinFilter( int the_VarIndex ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::SavePinFilter( int )" );
      EVO_Axis *axis = getAxisObj(HD);
      if (!axis)
         return;

      const char *err;
      if (validVarIndex(the_VarIndex, axis, err))
         axis->SaveFilter(the_VarIndex);
      else
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err, NULL, __FILE__, __LINE__ );
   }

   //--------------------------------------------------------------------------
   BoolS Axis::RestorePinFilter( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::RestorePinFilter()" );
      EVO_Axis *axis = getAxisObj(HD);
      if (axis)
         return axis->RestoreFilter(0);
      return false;
   }

   //--------------------------------------------------------------------------
   BoolS Axis::RestorePinFilter( int the_VarIndex )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::RestorePinFilter( int )" );
      EVO_Axis *axis = getAxisObj(HD);
      if (axis) {
         const char *err;
         if (validVarIndex(the_VarIndex, axis, err))
            return axis->RestoreFilter(the_VarIndex);

         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err, NULL, __FILE__, __LINE__);
      }

      return false;
   }

   //--------------------------------------------------------------------------
   void Axis::ChangePinFilter( const PinML& the_pin )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::ChangePinFilter( const PinML& )" );
      EVO_Axis *axis = getAxisObj(HD);
      if (!axis)
         return;

      const char *err;
      if (!validVarIndex(0, axis, err, true)) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err, NULL, __FILE__, __LINE__);
         return;
      }

      if (!changeFilter(the_pin, axis, 0, err))
         UTL_ReportError(UTL_ERR_INVALID_PIN, err, the_pin, NO_SITES, the_pin,
                         __FILE__, __LINE__ );
   }

   //--------------------------------------------------------------------------
   void Axis::ChangePinFilter( int the_VarIndex, const PinML& the_pin )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::ChangePinFilter( int, const PinML& )" );
      EVO_Axis *axis = getAxisObj(HD);
      if (!axis)
         return;

      const char *err;
      if (!validVarIndex(the_VarIndex, axis, err, true)) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err, NULL, __FILE__, __LINE__);
         return;
      }

      if (!changeFilter(the_pin, axis, the_VarIndex, err))
          UTL_ReportError(UTL_ERR_INVALID_PIN, err, the_pin, NO_SITES, the_pin,
                          __FILE__, __LINE__ );
   }

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   void change_AxisOnPinFilter( EVO_Axis*      the_axis,
                                int            the_vindex,
                                const StringS &the_str,
                                const int      the_where)
   {
      if( !the_str.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, the_where );
         return;
      }

      const char *err;
      if (!validVarIndex(the_vindex, the_axis, err, true)) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err, NULL, __FILE__, the_where);
         return;
      }

      ErrorMgmt errorMgmt( "Change Pin Filter expression" );
      errorMgmt.off();
      if (!the_axis->ChangeFilter(the_vindex, the_str)) {
         the_axis->ChangeFilter(the_vindex, ""); // clear
         UTL_ReportError(UTL_ERR_INVALID_PIN, "Fail to change Pin Filter",
                         the_str, NO_SITES, the_str, __FILE__, the_where);
      }
   }

   //--------------------------------------------------------------------------
   void Axis::ChangePinFilter( const StringS& the_str )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::ChangePinFilter( const StringS& )" );
      EVO_Axis *axis = getAxisObj(HD);
      if (axis)
         change_AxisOnPinFilter(axis, 0, the_str, __LINE__);
   }

   //--------------------------------------------------------------------------
   void Axis::ChangePinFilter( int the_VarIndex, const StringS& the_str )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::ChangePinFilter( int, const StringS& )" );
      EVO_Axis *axis = getAxisObj(HD);
      if (axis)
         change_AxisOnPinFilter(axis, the_VarIndex, the_str, __LINE__);
   }

   //--------------------------------------------------------------------------
   void Axis::ChangePinFilter( const char * the_str )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::ChangePinFilter( const StringS& )" );
      EVO_Axis *axis = getAxisObj(HD);
      if (axis)
         change_AxisOnPinFilter(axis, 0, the_str, __LINE__);
   }

   //--------------------------------------------------------------------------
   void Axis::ChangePinFilter( int the_VarIndex, const char * the_str )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::ChangePinFilter( int, const StringS& )" );
      EVO_Axis *axis = getAxisObj(HD);
      if (axis)
         change_AxisOnPinFilter(axis, the_VarIndex, the_str, __LINE__);
   }

   //--------------------------------------------------------------------------
   StringS Axis::GetTitle( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetTitle()" );
      const EVO_Axis *axis = getAxisObj(HD);
      if (axis)
         return axis->GetTitle();
      return NULL;
   }

   //--------------------------------------------------------------------------
   void Axis::SetTitle( const char* the_title )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetTitle( const char* )" );
      EVO_Axis *axis = getAxisObj(HD);
      if (axis)
         axis->SetTitle( the_title );
   }

   //--------------------------------------------------------------------------
   void Axis::SetTitle( const StringS& the_title )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetTitle( const StringS& )" );
      EVO_Axis *axis = getAxisObj(HD);
      if (axis)
         axis->SetTitle( the_title );
   }

   //--------------------------------------------------------------------------
   StringS Axis::GetUnits( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetUnits( void )" );
      EVO_Axis *axis = getAxisObj(HD);
      if (axis)
         return axis->GetVarianceUnit(0);
      return NULL;
   }

   //--------------------------------------------------------------------------
   StringS Axis::GetUnits( int the_VarIndex ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetUnits( int )" );
      EVO_Axis *axis = getAxisObj(HD);
      if (axis) {
         const char *err;
         if (validVarIndex(the_VarIndex, axis, err))
            return axis->GetVarianceUnit(the_VarIndex);

         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err, NULL, __FILE__, __LINE__);
      }

      return UTL_VOID;
   }

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   FloatM get_Axis4StartValue( EVO_Axis* the_axis,
                               int       the_vindex,
                               int       the_where )
   {
      const char *err;
      if (!the_axis || !validVarIndex(the_vindex, the_axis, err)) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err, NULL, __FILE__, the_where);
         return UTL_VOID;
      }

      FloatM val;
      bool   checkErr = true;
      for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it) {
         if (checkErr) {
            double start = the_axis->GetStartValue(the_vindex, *it);
            if (start == BAD_FLOAT_NUMBER)
               checkErr = false;
            val[*it] = start;
         }
         else { // disable expr errors after the first site fail to reduce error output
            ErrorMgmt dummy("Disable");
            Expr::SuspendErrorReports();
            val[*it] = the_axis->GetStartValue(the_vindex, *it);
            Expr::ResumeErrorReports();
         }
      }

      return val;
   }

   //--------------------------------------------------------------------------
   FloatM Axis::GetStartValue( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetStartValue()" );
      return get_Axis4StartValue(getAxisObj(HD), 0, __LINE__);
   }

   //--------------------------------------------------------------------------
   FloatM Axis::GetStartValue( int the_VarIndex ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetStartValue( int )" );
      return get_Axis4StartValue(getAxisObj(HD), the_VarIndex, __LINE__);
   }

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   void set_AxisOnStartValue( EVO_Axis*      the_axis,
                              bool           isCreate,
                              int            the_vindex,
                              const FloatM&  the_value,
                              const StringS& the_units,
                              const int      the_where )
   {
      if( the_axis == NULL )
         return;

      if( !the_value.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, the_where );
         return;
      }

      const char *err;
      if (!validVarIndex(the_vindex, the_axis, err, true)) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err, NULL, __FILE__, the_where);
         return;
      }

      Expr* expr = the_axis->GetStartPtr( the_vindex );
      if( expr == NULL ) return;
      EVO_Variance *var = the_axis->GetVariance(the_vindex);
      if (var) 
          var->ChangeStart(utl_FloatMToExprStr(the_value, expr->GetUnit() ? : "").c_str());
   }

   //--------------------------------------------------------------------------
   void Axis::SetStartValue( const FloatM& the_value )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetStartValue( const FloatM& )" );
      set_AxisOnStartValue(getAxisObj(HD), false, 0, the_value, UTL_VOID, __LINE__);
   }
   /*void Axis::SetStartValue( const FloatS& the_value )
   { UTL_TRACE_OBJECTS_NONCONST();
       return SetStartValue(FloatM(the_value));
   }*/

   /* 
   // HELP!! Mark Deome needs to look over Axis to determine if the below methods are necessary
   // Currently, once a Parameter is set, the units can not change.
   //--------------------------------------------------------------------------
   void Axis::SetStartValue( const FloatM& the_value, const StringS& the_units )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetStartValue( const FloatM&, const StringS& )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      set_AxisOnStartValue(( EVO_Axis* )ptr, hd.EO.IsCreate, 0, the_value, the_units, __LINE__ );
   }

   //--------------------------------------------------------------------------
   void Axis::SetStartValue( int            the_VarIndex, const FloatM& the_value,
                             const StringS& the_units )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetStartValue( int, const FloatM&, const StringS& )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      set_AxisOnStartValue(( EVO_Axis* )ptr, hd.EO.IsCreate, the_VarIndex, the_value, the_units, __LINE__ );
   }
*/

   //--------------------------------------------------------------------------
   void Axis::SetStartValue( int the_VarIndex, const FloatM& the_value )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetStartValue( int, const FloatM& )" );
      set_AxisOnStartValue(getAxisObj(HD), false, the_VarIndex, the_value, UTL_VOID, __LINE__);
   }
   /*void Axis::SetStartValue( int the_VarIndex, const FloatS& the_value )
   { UTL_TRACE_OBJECTS_NONCONST();
       SetStartValue(the_VarIndex,FloatM(the_value));
   }*/

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   void set_AxisOnStartValue( EVO_Axis*      the_axis,
                              bool           isCreate,
                              int            the_vindex,
                              const StringM& the_value,
                              const int      the_where )
   {
      if( the_axis == NULL )
         return;

      if( !the_value.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, the_where );
         return;
      }

      const char *err;
      if (!validVarIndex(the_vindex, the_axis, err, true)) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err, NULL, __FILE__, the_where);
         return;
      }

      EVO_Variance *var = the_axis->GetVariance(the_vindex);
      if (var) {
          var->ChangeStart(utl_StringMToExprStr(the_value).c_str());
      }
   }

   //--------------------------------------------------------------------------
   void Axis::SetStartValue( const StringM& the_str )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetStartValue( const StringM& )" );
      set_AxisOnStartValue(getAxisObj(HD), false, 0, the_str, __LINE__);
   }
   /*void Axis::SetStartValue( const StringS& the_str )
   { UTL_TRACE_OBJECTS_NONCONST();
       SetStartValue(StringM(the_str));
   }*/

   //--------------------------------------------------------------------------
   void Axis::SetStartValue( int the_VarIndex, const StringM& the_str )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetStartValue( int, const StringM& )" );
      set_AxisOnStartValue(getAxisObj(HD), false, the_VarIndex, the_str, __LINE__);
   }
   /*void Axis::SetStartValue( int the_VarIndex, const StringS& the_str )
   { UTL_TRACE_OBJECTS_NONCONST();
       SetStartValue(the_VarIndex,StringM(the_str));
   }*/

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   FloatM get_Axis4StopValue( EVO_Axis* the_axis,
                              int       the_vindex,
                              int       the_where )
   {
      const char *err;
      if (!the_axis || !validVarIndex(the_vindex, the_axis, err)) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err, NULL, __FILE__, the_where);
         return UTL_VOID;
      }

      FloatM val;
      bool   checkErr = true;
      for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it) {
         if (checkErr) {
            double stop = the_axis->GetStopValue(the_vindex, *it);
            if (stop == BAD_FLOAT_NUMBER)
               checkErr = false;
            val[*it] = stop;
         }
         else { // disable expr errors after the first site fail to reduce error output
            ErrorMgmt dummy("Disable");
            Expr::SuspendErrorReports();
            val[*it] = the_axis->GetStopValue(the_vindex, *it);
            Expr::ResumeErrorReports();
         }
      }

      return val;
   }

   //--------------------------------------------------------------------------
   FloatM Axis::GetStopValue( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetStopValue()" );
      return get_Axis4StopValue(getAxisObj(HD), 0, __LINE__);
   }

   //--------------------------------------------------------------------------
   FloatM Axis::GetStopValue( int the_VarIndex ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetStopValue( int )" );
      return get_Axis4StopValue(getAxisObj(HD), the_VarIndex, __LINE__);
   }

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   void set_AxisOnStopValue( EVO_Axis*      the_axis,
                             bool           isCreate,
                             int            the_vindex,
                             const FloatM&  the_value,
                             StringS        the_units,
                             const int      the_where )
   {
      if( the_axis == NULL )
         return;

      if( !the_value.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, the_where );
         return;
      }

      const char *err;
      if (!validVarIndex(the_vindex, the_axis, err, true)) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err, NULL, __FILE__, the_where);
         return;
      }

      Expr* expr = the_axis->GetStopPtr( the_vindex );
      if( expr == NULL ) return;
      EVO_Variance *var = the_axis->GetVariance(the_vindex);
      if (var) 
          var->ChangeStop(utl_FloatMToExprStr(the_value, expr->GetUnit() ? : "").c_str());
   }

   //--------------------------------------------------------------------------
   void Axis::SetStopValue( const FloatM& the_value )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetStopValue( const FloatM& )" );
      set_AxisOnStopValue(getAxisObj(HD), false, 0, the_value, UTL_VOID, __LINE__);
   }
   /*void Axis::SetStopValue( const FloatS& the_value )
   { UTL_TRACE_OBJECTS_NONCONST();
       SetStopValue(FloatM(the_value));
   }*/

   /*
   // HELP!! Mark Deome needs to look over Axis to determine if the below methods are necessary
   // Currently, once a Parameter is set, the units can not change.
   //--------------------------------------------------------------------------
   void Axis::SetStopValue( const FloatM& the_value, const StringS& the_units )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetStopValue( const FloatM&, const StringS& )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      set_AxisOnStopValue(( EVO_Axis* )ptr, hd.EO.IsCreate, 0, the_value, the_units, __LINE__ );
   }

   //--------------------------------------------------------------------------
   void Axis::SetStopValue( int            the_VarIndex, const FloatM& the_value,
                            const StringS& the_units )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetStopValue( int, const FloatM&, const StringS& )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      set_AxisOnStopValue(( EVO_Axis* )ptr, hd.EO.IsCreate, the_VarIndex, the_value, the_units, __LINE__ );
   }
*/

   //--------------------------------------------------------------------------
   void Axis::SetStopValue( int the_VarIndex, const FloatM& the_value )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetStopValue( int, const FloatM& )" );
      set_AxisOnStopValue(getAxisObj(HD), false, the_VarIndex, the_value, UTL_VOID, __LINE__);
   }
   /*void Axis::SetStopValue( int the_VarIndex, const FloatS& the_value )
   { UTL_TRACE_OBJECTS_NONCONST();
       SetStopValue(the_VarIndex,FloatM(the_value));
   }*/

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   void set_AxisOnStopValue( EVO_Axis*      the_axis,
                             bool           isCreate,
                             int            the_vindex,
                             const StringS& the_value,
                             const int      the_where )
   {
      if( the_axis == NULL )
         return;

      if( !the_value.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, the_where );
         return;
      }

      const char *err;
      if (!validVarIndex(the_vindex, the_axis, err, true)) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err, NULL, __FILE__, the_where);
         return;
      }

      EVO_Variance *var = the_axis->GetVariance(the_vindex);
      if (var) {
          var->ChangeStop((const char*)the_value);
      }
   }

   //--------------------------------------------------------------------------
   void Axis::SetStopValue( const StringS& the_str )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetStopValue( const StringS& )" );
      set_AxisOnStopValue(getAxisObj(HD), false, 0, the_str, __LINE__);
   }

   //--------------------------------------------------------------------------
   void Axis::SetStopValue( int the_VarIndex, const StringS& the_str )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Axis::SetStopValue( int, const StringS& )" );
      set_AxisOnStopValue(getAxisObj(HD), false, the_VarIndex, the_str, __LINE__);
   }

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   FloatM get_AxisOnValue( const EVO_Axis* the_axis,
                           int             the_vindex,
                           const IntM&     the_step,
                           const int       the_where )
   {
      if( the_axis == NULL )
         return UTL_VOID;

      if ( !the_axis->HasSavedState() )
      {
         // We're not currently executing a variance execution.  This is
         // invalid.
         UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
            "Axis not currently being used in variance execution", NULL,
            __FILE__, __LINE__ );
         return UTL_VOID;
      }

      if( !the_step.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, the_where );
         return UTL_VOID;
      }

      const char *err;
      if (!validVarIndex(the_vindex, the_axis, err)) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err, NULL, __FILE__, the_where);
         return UTL_VOID;
      }

      EVO_Variance* var = the_axis->GetVariance( the_vindex );
      if( var == NULL ) return UTL_VOID;

      FloatM val;
      for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
         if(( 0 <= the_step[*it] ) &&
            ( the_step[*it] <= the_axis->GetNumberOfSteps() ))
         {
            var->Execute( the_step[*it] );
            val[*it] = var->GetValue();
         }
      return val;
   }

   //--------------------------------------------------------------------------
   FloatM Axis::GetValue( const IntM& the_StepIndex ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetValue( const IntM& )" );
      return get_AxisOnValue(getAxisObj(HD), 0, the_StepIndex, __LINE__);
   }
   /*FloatM Axis::GetValue( const IntS& the_StepIndex ) const
   { UTL_TRACE_OBJECTS_CONST();
       return GetValue(IntM(the_StepIndex));
   }*/

   //--------------------------------------------------------------------------
   FloatM Axis::GetValue( int the_VarIndex, const IntM& the_StepIndex ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetValue( int, const IntM& )" );
      return get_AxisOnValue(getAxisObj(HD), the_VarIndex, the_StepIndex, __LINE__);
   }
   /*FloatM Axis::GetValue( int the_VarIndex, const IntS& the_StepIndex ) const
   { UTL_TRACE_OBJECTS_CONST();
       return GetValue(the_VarIndex,IntM(the_StepIndex));
   }*/

   //--------------------------------------------------------------------------
   int Axis::GetPresentStep( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Axis::GetPresentStep()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr )
      {
         const EVO_Axis* obj = ( const EVO_Axis* )ptr;
         return obj->GetCurrentStep();
      }

      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                       __FILE__, __LINE__ );
      return -1;
   }

   std::string utl_FloatMToExprStr(const FloatM & ot, const std::string & units)
   {
       std::stringstream strm;
       if (ot.GetDataConfig() == SV_SCALAR_S)
           strm << ot.GetScalarValue() << units;
       else
       {
           strm << "Site(";
           for( SiteIter it = ActiveSites.Begin(); !it.End(); )
           {
               strm << (double)(ot[*it]) << units;
               ++it;
               if (!it.End())
                   strm << ",";
           }
           strm << ")";
       }
       return strm.str();
   }

   std::string utl_StringMToExprStr(const StringM & ot)
   {
       // return the first value if all sites have the same string
       bool same = true;
       std::vector<StringS> values;
       values.reserve(ActiveSites.GetNumSites());
       for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
       {
           StringS val = ot[*it];
           if (!values.empty() && values.front() != val)
               same = false;
           values.push_back(val);
       }
       if (same)
           return static_cast<const char *>(values.front());

       std::stringstream strm;
       strm << "Site(";
       int num = values.size() - 1;
       for (int idx = 0; idx < num; ++idx)
           strm << values[idx] << ",";
       strm << values.back() << ")";
       return strm.str();
   }


    /// Expression Variance Methods

    /// Get the variance type for variance index 0 or as specified.
    /// The type is established by the SetParameter or SetExpression call.
    AxisVarianceTypeS Axis::GetVarianceType () const
    { 
        UTL_TRACE_OBJECTS_CONST();
        return GetVarianceType(0);
    }
    AxisVarianceTypeS Axis::GetVarianceType (int VarIndex) const
    {
        UTL_TRACE_OBJECTS_CONST();
        AxisVarianceTypeS retVal(UTL_VOID);
        const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
        if( ptr )
        {
            const EVO_Axis * axis = static_cast<const EVO_Axis*>(ptr);
            const EVO_Variance * variance = axis->GetVariance(VarIndex);
            if( variance )
            {
                switch( variance->GetType() )
                {
                    case EVO_Variance::PARAMETER: return AXIS_PARAMETER_VARIANCE;
                    case EVO_Variance::EXPRESSION: return AXIS_EXPRESSION_VARIANCE;
                    default: return UTL_VOID;
                }
            }
            else
            {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid VarIndex.", NULL,
                    __FILE__, __LINE__ );
            }

        }
        else
        {
            UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                __FILE__, __LINE__ );
        }
        return retVal;
    }

    /// Get the number of expressions for variance index 0 or as 
    /// specified.
    int Axis::GetNumberOfExpressions () const
    {
        UTL_TRACE_OBJECTS_CONST();
        return GetNumberOfExpressions(0);
    }
    int Axis::GetNumberOfExpressions (int VarIndex) const
    {
        UTL_TRACE_OBJECTS_CONST();
        const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
        if( ptr )
        {
            const EVO_Axis * axis = static_cast<const EVO_Axis*>(ptr);
            const EVO_Variance * variance = axis->GetVariance(VarIndex);
            if( variance )
            {
                const EVO_ExprVariance* exprVariance = const_cast<EVO_Variance*>(variance) -> CastToExprVariance();
                if (exprVariance)
                {
                    return exprVariance->GetNumSendTos();
                }
                else
                {
                    UTL_ReportError( UTL_ERR_TYPE_MISMATCH , "Variance is not an Expression variance.", NULL,
                        __FILE__, __LINE__ );
                }
            }
            else
            {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid VarIndex.", NULL,
                    __FILE__, __LINE__ );
            }  
        }
        else
        {
            UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                __FILE__, __LINE__ );
        }
        return 0;
    }

    /// Set variance expression for index 0 or as specified:
    void Axis::SetExpression (const Expression& Expr)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        SetExpression(0, 0, Expr);
    }
    void Axis::SetExpression (int ExpressionIndex, const Expression& Expr)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        SetExpression(0, ExpressionIndex, Expr);
    }
    void Axis::SetExpression (int VarIndex, int ExpressionIndex, const Expression& Expr)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
        if( ptr )
        {
            if (Expr.Valid() && Expr.GetName().Length())
            {
                EVO_Axis * axis = static_cast<EVO_Axis*>(ptr);
                EVO_Variance * variance = axis->GetVariance(VarIndex);
                if( !variance && VarIndex == axis->GetNumVariances() )
                {
                    variance = axis->AllocVariance( EVO_Variance::EXPRESSION, VarIndex );
                }

                if( variance )
                {
                    EVO_ExprVariance * exprVariance = variance -> CastToExprVariance();
                    if (exprVariance)
                    {
                        int num = exprVariance -> GetNumSendTos();
                        // <= because if ExpressionIndex == num, insert a new sendto:
                        if (ExpressionIndex <= num)
                        {
                            exprVariance -> ChangeSendTo(ExpressionIndex, Expr.GetName());
                        }
                        else
                        {
                            UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE , "ExpressionIndex out of range.", NULL,
                                __FILE__, __LINE__ );
                        }
                    }
                    else
                    {
                        UTL_ReportError( UTL_ERR_TYPE_MISMATCH , "Variance is not an Expression variance.", NULL,
                            __FILE__, __LINE__ );
                    }
                }
                else
                {
                    UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid VarIndex.", NULL,
                        __FILE__, __LINE__ );
                }
            }
            else
            {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Input Expr is not valid", NULL,
                    __FILE__, __LINE__ );
            }
        }
        else
        {
            UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                __FILE__, __LINE__ );
        }
    }

    /// Get variance expression for index 0 or as specified:
    Expression Axis::GetExpression () const
    {
        UTL_TRACE_OBJECTS_CONST();
        return GetExpression(0, 0);
    }

    Expression Axis::GetExpression (int ExpressionIndex) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return GetExpression(0, ExpressionIndex);
    }

    Expression Axis::GetExpression (int VarIndex, int ExpressionIndex) const
    {
        UTL_TRACE_OBJECTS_CONST();
        Expression retVal(UTL_VOID);
        const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
        if( ptr )
        {
            const EVO_Axis * axis = static_cast<const EVO_Axis*>(ptr);
            // GetVariance already tests VarIndex against NumVariances
            const EVO_Variance * variance = axis->GetVariance(VarIndex);
            if (variance)
            {
                const EVO_ExprVariance * exprVariance = const_cast<EVO_Variance*>(variance) -> CastToExprVariance();
                if (exprVariance)
                {
                    int num = exprVariance -> GetNumSendTos();
                    if (ExpressionIndex < num)
                    {
                        retVal = Expression(exprVariance -> GetSendTo(ExpressionIndex));
                        return retVal;
                    }
                    else
                    {
                        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE , "ExpressionIndex out of range.", NULL,
                            __FILE__, __LINE__ );
                    }
                }
                else
                {
                    UTL_ReportError( UTL_ERR_TYPE_MISMATCH , "Variance is not an Expression variance.", NULL,
                        __FILE__, __LINE__ );
                }
            }
            else
            {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid VarIndex.", NULL,
                    __FILE__, __LINE__ );
            }
        }
        else
        {
            UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                __FILE__, __LINE__ );
        }
        return retVal;
    }

    /// Set a variance function for index 0 or as specified.
    /// This is valid only for expression variances.
    /// The function is given as an expression in lieu of start,
    /// stop, or increment expressions. For example:
    /// ?selectx(#, 1.0, 1.2, 1.25, 1.2, 1.0)?
    /// This function will make the Axis use the specified values in
    /// that order.
    void Axis::SetFunction (const StringS& Function)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        SetFunction(0, Function);
    }
    void Axis::SetFunction (int VarIndex, const StringS& Function)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
        if( ptr )
        {
            if (Function.Valid())
            {
                EVO_Axis * axis = static_cast<EVO_Axis*>(ptr);
                EVO_Variance * variance = axis->GetVariance(VarIndex);
                if( !variance && VarIndex == axis->GetNumVariances() )
                {
                    variance = axis->AllocVariance( EVO_Variance::EXPRESSION, VarIndex );
                }

                // GetVariance already tests VarIndex against NumVariances
                if( variance )
                {
                    EVO_ExprVariance * exprVariance = variance -> CastToExprVariance();
                    if (exprVariance)
                    {
                        exprVariance->ChangeAlgorithm( Function.operator const char *() );
                    }
                    else
                    {
                        UTL_ReportError( UTL_ERR_TYPE_MISMATCH , "Variance is not an Expression variance.", NULL,
                            __FILE__, __LINE__ );
                    }
                }
                else
                {
                    UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid VarIndex.", NULL,
                        __FILE__, __LINE__ );
                }
            }
            else
            {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Input is not valid", NULL,
                    __FILE__, __LINE__ );
            }
        }
        else
        {
            UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                __FILE__, __LINE__ );
        }
    }

    /// Get the expression variance function for index 0 or as specified:
    Expression Axis::GetFunction () const
    {
        UTL_TRACE_OBJECTS_CONST();
        return GetFunction(0);
    }
    Expression Axis::GetFunction (int VarIndex) const
    {
        UTL_TRACE_OBJECTS_CONST();
        Expression retVal(UTL_VOID);
        const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
        if( ptr )
        {
            const EVO_Axis * axis = static_cast<const EVO_Axis*>(ptr);

            // GetVariance already tests VarIndex against NumVariances
            const EVO_Variance * variance = axis->GetVariance(VarIndex);

            if( variance )
            {
                const EVO_ExprVariance * exprVariance = const_cast<EVO_Variance*>(variance) -> CastToExprVariance();
                if (exprVariance)
                {
                    auto * expr = exprVariance->GetAlgorithmExpr();
                    if (expr)
                    {
                        retVal = CopyUTLExpression(expr);
                    }
                    return retVal;
                }
                else
                {
                    UTL_ReportError( UTL_ERR_TYPE_MISMATCH , "Variance is not an Expression variance.", NULL,
                        __FILE__, __LINE__ );
                }
            }
            else
            {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid VarIndex.", NULL,
                    __FILE__, __LINE__ );
            }
        }
        else
        {
            UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                __FILE__, __LINE__ );
        }
        return retVal;
    }

    /// Get the value before and after a sweep for variance 0 or the 
    /// specified parameter or expression index. This API is in support of 
    /// the Shmoo Formatter.
    FloatM Axis::GetPresentValue () const
    {
        UTL_TRACE_OBJECTS_CONST();
        return GetPresentValue(0,0);
    }

    FloatM Axis::GetPresentValue (int ExpressionIndex) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return GetPresentValue(0, ExpressionIndex);
    }

    FloatM Axis::GetPresentValue (int VarIndex, int Index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        FloatM retVal(UTL_VOID);
        const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
        if( ptr )
        {
            const EVO_Axis * axis = static_cast<const EVO_Axis*>(ptr);

            // GetSendTo will return NULL if the indices are out of range
            const char * sendToName = axis->GetSendTo(VarIndex, Index);

            if( sendToName )
            {
                Expr expr(sendToName);
                if (ExprToBasicVar(expr, retVal))
                {
                    return retVal;
                }
                else
                {
                    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Could not get FloatM from variance.", NULL,
                        __FILE__, __LINE__ );
                }
            }
            else
            {
                // Postpone additional test of indices for when errors happen, so we
                // get a more verbose error:
                if (VarIndex < axis->GetNumVariances())
                {
                    UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "VarIndex out of range.", NULL,
                        __FILE__, __LINE__ );
                }
                else
                {
                    UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index out of range.", NULL,
                        __FILE__, __LINE__ );
                }
            }  
        }
        else
        {
            UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                __FILE__, __LINE__ );
        }
        return retVal;
    }

    /// Comment. 
    void Axis::SetComment (const StringS& Comment)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
        if( ptr )
        {
            ptr->PutComment(static_cast<const char *>(Comment));
        }
        else
        {
            UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                __FILE__, __LINE__ );
        }
    }
    StringS Axis::GetComment() const
    {
        UTL_TRACE_OBJECTS_CONST();
        StringS retVal(UTL_VOID);
        const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
        if( ptr )
        {
            return ptr->GetComment();
        }
        else
        {
            UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                __FILE__, __LINE__ );
        }
        return retVal;
    }

    FloatS1D Axis::GetAllValues() const
    {
        UTL_TRACE_OBJECTS_CONST();
        FloatS1D returnValue = UTL_VOID;
        EVO_Axis *axis = getAxisObj(HD);
        if (!axis)
        {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                __FILE__, __LINE__ );
            return returnValue; // UTL_VOID
        }

        if (axis->HasSavedState())
        {
            // We're currently executing a variance execution.  This is
            // invalid.
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
                "Axis currently being used in variance execution", NULL,
                __FILE__, __LINE__ );
            return returnValue; // UTL_VOID
        }

        EVO_Variance* variance = axis->GetVariance(0);
        if (variance == NULL)
        {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Variance", NULL,
                __FILE__, __LINE__ );
            return returnValue; // UTL_VOID
        }

        int axisSize = axis->GetNumberOfSteps() + 1;
        returnValue = FloatS1D(axisSize);

        axis->SaveState();
        axis->Setup();

        // Go through all the steps and populate the return value.
        double *start = NULL, *end = NULL;
        returnValue.GetPointers(start, end);
        double *cur = start;
        for (int step = 0; step < axisSize; ++step)
        {
            variance->Execute(step);
            *cur = variance->GetValue();
            ++cur;
        }

        axis->RestoreState();

        return returnValue;
    }

} // namespace UTL
//==============================================================================
