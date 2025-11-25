////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Sean Hunter (shunter)
// Module:  PinType.cpp
// Created: Friday July 13, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/07/13       Initial implementation, shunter_UTL_115048
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <Device.hxx>
#include <UTLErrorHandler.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <utl_PinML.h>
#include "cosmos/cosmlib/bitmask/BitMask.h"
#include "cosmos/cosmlib/thread_support/AtomicCounter.h"

const PinML UTL_GetPinMLFromPgid(int pgid);

// UTL NAMESPACE
namespace UTL
{
// CONSTANT DECLARATION ********************************************************


// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

PinType::PinType()
   : Object( OBJ_PINTYPE, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PINTYPE );
}

//------------------------------------------------------------------------------
PinType::PinType( const Object& the_ot )
   : Object( OBJ_PINTYPE, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PINTYPE );

          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( PinType * ) &the_ot ) ).HD );

    if( ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "PinType::PinType( const Object& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: The pass in object is local.",
                        NULL, __FILE__, __LINE__ );
       return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type and set it type locked
    // CheckHandle will make sure the type matches when the lookup is finally completed
    hd.EO.Type   = OBJ_PINTYPE;

    utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_PINTYPE, the_ot );
}

//------------------------------------------------------------------------------
PinType::PinType( const PinType& the_ot )
   : Object( OBJ_PINTYPE, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PINTYPE );

          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

    if( ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "PinType::PinType( const PinType& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: The pass in object is local.",
                        NULL, __FILE__, __LINE__ );
       return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type and set it type locked
    // CheckHandle will make sure the type matches when the lookup is finally completed
    hd.EO.Type   = OBJ_PINTYPE;

    utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_PINTYPE, the_ot );
}

//--------------------------------------------------------------------------
PinType::PinType(const MagicVar & ot)
    : Object(OBJ_PINTYPE,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PINTYPE );

    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const PinType *)&ot) -> HD);
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PINTYPE );
    hd.EO.MType  = ohd.EO.MType;
    hd.EO.TypeUL = false;
}

//------------------------------------------------------------------------------
PinType::PinType( const StringS& the_name )
   : Object( OBJ_PINTYPE, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PINTYPE );
    utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
}

//------------------------------------------------------------------------------
PinType::PinType( const char* the_name )
   : Object( OBJ_PINTYPE, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PINTYPE );
    utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
}

//------------------------------------------------------------------------------
PinType::~PinType()
{ UTL_TRACE_OBJECTS_NONCONST();
}

//------------------------------------------------------------------------------
PinType& PinType::operator=( const Object& the_ot )
{ UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( PinType * ) &the_ot ) ).HD );

    if( hd.EO.IsLocal || ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "PinType::operator=( const Object& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: One of the object is local.",
                        NULL, __FILE__, __LINE__ );
       return( *this );
    }

    const bool isBasic = hd.EO.IsBasic;
    const bool typeUL = hd.EO.TypeUL;

    // Clear the BaseSymbol pointer
    // If the assignment fails, the object should be UTL_VOID
    hd.EO.PtrIndex = 0;

    utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_PINTYPE, the_ot );

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = isBasic;
    hd.EO.TypeUL  = typeUL;
    hd.EO.Type    = OBJ_PINTYPE;
    return( *this );
}

//------------------------------------------------------------------------------
PinType& PinType::operator=( const PinType& the_ot )
{ UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

    if( hd.EO.IsLocal || ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "PinType::operator=( const PinType& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: One of the object is local.",
                        NULL, __FILE__, __LINE__ );
       return( *this );
    }

    const bool isBasic = hd.EO.IsBasic;
    const bool typeUL = hd.EO.TypeUL;

    // Clear the BaseSymbol pointer
    // If the assignment fails, the object should be UTL_VOID
    hd.EO.PtrIndex = 0;

    utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_PINTYPE, the_ot );

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = isBasic;
    hd.EO.TypeUL  = typeUL;
    hd.EO.Type    = OBJ_PINTYPE;
    return( *this );
}

//------------------------------------------------------------------------------
PinType PinType::Find( const StringS& the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
    return(( PinType )Object::Find(( const char* )the_name, OBJ_PINTYPE ));
}

//------------------------------------------------------------------------------
PinType PinType::Find( const char* the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
    return(( PinType )Object::Find( the_name, OBJ_PINTYPE ));
}

//------------------------------------------------------------------------------
int PinType::GetIdentifier() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PinType::GetIdentifier()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return -1;
      }

      const EVO_PinType* obj = ( const EVO_PinType* )ptr;
      return obj -> GetPinTypeID();
   }
//------------------------------------------------------------------------------
PintypeTypeS PinType::GetBasicType( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PinType::GetBasicType()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return PINTYPE_NULL_PIN;
      }

      const EVO_PinType* obj = ( const EVO_PinType* )ptr;
      return UTL_GetPintypeType(obj->GetType());
   }

//------------------------------------------------------------------------------
PintypeDirectionS PinType::GetDirection( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PinType::GetDirection()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return PINTYPE_NODIRECTION;
      }

      const EVO_PinType* obj = ( const EVO_PinType* )ptr;
      ev_RTLS_pin_direction dir = obj->GetDirection();
      switch( dir )
      {
         case INPUT_PIN:
            return PINTYPE_INPUT;
         case OUTPUT_PIN:
            return PINTYPE_OUTPUT;
         case BIDIRECT_PIN:
            return PINTYPE_BIDIRECT;
         default:
            break;
      }
      return PINTYPE_NODIRECTION;
   }

//------------------------------------------------------------------------------
DigitalLoadModeS PinType::GetMode( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PinType::GetMode()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return DIGITAL_LD_MODE_OFF;
      }

      if( GetBasicType() != PINTYPE_DIGITAL_PIN )
         return DIGITAL_LD_MODE_OFF;

      //const EVO_PinType* obj = ( const EVO_PinType* )ptr;
      //ev_RTLS_pin_mode mode = obj->GetMode();
      //switch( mode )
      //{
      //   case TERMINATION_NONE:
      //      return DIGITAL_LD_MODE_OFF;
      //   case ACTIVE_LOAD:
      //      return DIGITAL_LD_MODE_ACTIVE_LOAD;
      //   default:
      //      break;
      //}
      return DIGITAL_LD_MODE_OFF;
   }
//------------------------------------------------------------------------------
bool PinType::GetManagedPower( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PinType::GetManagedPower()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return false;
      }

      const EVO_PinType* obj = ( const EVO_PinType* )ptr;
      return obj->GetManagedPower();
   }

//------------------------------------------------------------------------------
PinML PinType::GetPins( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PinType::GetPins()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      const EVO_PinType* obj = ( const EVO_PinType* )ptr;
      int pgid = obj->GetPGID();
      return UTL_GetPinMLFromPgid( pgid );
   }

//------------------------------------------------------------------------------
int PinType::GetNumberOfConstraints( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PinType::GetNumberOfConstraints()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      const EVO_PinType* obj = ( const EVO_PinType* )ptr;
      return obj->GetNumRows();
   }

//------------------------------------------------------------------------------
StringS PinType::GetConstraintName( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PinType::GetConstraintName( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return "";
      }

      // ERR0002, Invalid parameter, index: 0 - PinType::GetNumberOfConstraints()
      int num = GetNumberOfConstraints();
      if(( the_index < 0 ) || ( num <= the_index ))
      {
         char temp[256] = "";
         sprintf( temp, "Parameter out of range: %d isn't between 0 and %d.",
                  the_index, num );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL, __FILE__,
                          __LINE__ );
         return "";
      }
      const EVO_PinType* obj = ( const EVO_PinType* )ptr;
      return obj->GetRowName( the_index );
   }

//------------------------------------------------------------------------------
FloatM PinType::GetUserConstraint( int                    the_index, 
                                   const PintypeColTypeS& the_column ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PinType::GetUserConstraint( int, const PintypeColTypeS& )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      // ERR0002, Invalid parameter, index: 0 - PinType::GetNumberOfConstraints()
      int num = GetNumberOfConstraints();
      if(( the_index < 0 ) || ( num <= the_index ))
      {
         char temp[256] = "";
         sprintf( temp, "Parameter out of range: %d isn't between 0 and %d.",
                  the_index, num );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL, __FILE__,
                          __LINE__ );
         return UTL_VOID;
      }
      // ERR0002, Invalid parameter, column: Must be one of the enum
      if(( the_column != PINTYPE_COL_MIN ) &&
         ( the_column != PINTYPE_COL_MAX ))
      {
         char temp[256] = "";
         sprintf( temp, "Invalid parameter: %s is not PINTYPE_COL_MIN "
                  "nor PINTYPE_COL_MAX.", 
                  (const char*)the_column.GetEnumName() );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL, __FILE__,
                          __LINE__ );
         return UTL_VOID;
      }

      const EVO_PinType* obj = ( const EVO_PinType* )ptr;
      const Expr* expr = obj->GetUserExpr( the_index, the_column );
      if( expr )
      {
         const ExprType &type = expr->GetExprType();
         FloatM fm;
         for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
            // SPR133101: with units of dBm, the result returned from GetValue() is
            // a normalized value that needs to be converted to the external value
            fm[ *it ] = type.ConvertValueToExternal(expr->GetValue( *it ));
         return fm;
      }
      return UTL_VOID;
   }

//==============================================================================
}
