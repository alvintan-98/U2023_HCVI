////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  MemoryDescriptor.cpp
// Created: Friday June 29, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/06/29       Initial implementation, rajanee_UTL_114804
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <iostream>
using namespace std;

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <MemoryDescriptor.hxx>
#include <UTLErrorHandler.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <VarSupport.h>
#include <dev/PinSupport.h>

// UTL NAMESPACE
namespace UTL
{
// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************
static MemoryBusInfo EMPTY = {0};

// CLASS IMPLEMENTATION ********************************************************
MemoryDescriptor::MemoryDescriptor()
   : Object( OBJ_MEMORY, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
   HD = utl_ObjHdr::DerivedGetEO( OBJ_MEMORY );
}

//------------------------------------------------------------------------------
MemoryDescriptor::MemoryDescriptor( const Object& the_ot )
   : Object( OBJ_MEMORY, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
   HD = utl_ObjHdr::DerivedGetEO( OBJ_MEMORY );

   utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( MemoryDescriptor * ) &the_ot ) ).HD );

   if( ohd.EO.IsLocal )
   {
      UTL_ErrorTrace trace( "MemoryDescriptor::MemoryDescriptor( const Object& )" );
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
   hd.EO.Type   = OBJ_MEMORY;

   utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_MEMORY, the_ot );
}

//------------------------------------------------------------------------------
MemoryDescriptor::MemoryDescriptor( const MemoryDescriptor& the_ot )
   : Object( OBJ_MEMORY, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
   HD = utl_ObjHdr::DerivedGetEO( OBJ_MEMORY );

   utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

   if( ohd.EO.IsLocal )
   {
      UTL_ErrorTrace trace( "MemoryDescriptor::MemoryDescriptor( const MemoryDescriptor& )" );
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
   hd.EO.Type   = OBJ_MEMORY;

   utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_MEMORY, the_ot );
}

//--------------------------------------------------------------------------
MemoryDescriptor::MemoryDescriptor(const MagicVar & ot)
    : Object(OBJ_MEMORY,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_MEMORY );

    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const MemoryDescriptor *)&ot) -> HD);
    HD = utl_ObjHdr::DerivedGetEO( OBJ_MEMORY );
    hd.EO.MType  = ohd.EO.MType;
    hd.EO.TypeUL = false;
}

//------------------------------------------------------------------------------
MemoryDescriptor::MemoryDescriptor( const StringS& the_name )
   : Object( OBJ_MEMORY, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
   HD = utl_ObjHdr::DerivedGetEO( OBJ_MEMORY );
   utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
}

//------------------------------------------------------------------------------
MemoryDescriptor::MemoryDescriptor( const char* the_name )
   : Object( OBJ_MEMORY, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
   HD = utl_ObjHdr::DerivedGetEO( OBJ_MEMORY );
   utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
}

//------------------------------------------------------------------------------
MemoryDescriptor::~MemoryDescriptor()
{ UTL_TRACE_OBJECTS_NONCONST();
}

//------------------------------------------------------------------------------
MemoryDescriptor& MemoryDescriptor::operator=( const Object& the_ot )
{ UTL_TRACE_OBJECTS_NONCONST();
   utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( MemoryDescriptor * ) &the_ot ) ).HD );

   if( hd.EO.IsLocal || ohd.EO.IsLocal )
   {
      UTL_ErrorTrace trace( "MemoryDescriptor::operator=( const Object& )" );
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

   utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_MEMORY, the_ot );

   // Safe to to a direct assignment here because if the object was
   // invalid and not a lazy lookup, the above CheckHandle would have thrown
   hd = ohd;

   hd.EO.IsBasic = isBasic;
   hd.EO.TypeUL  = typeUL;
   hd.EO.Type    = OBJ_MEMORY;
   return( *this );
}

//------------------------------------------------------------------------------
MemoryDescriptor& MemoryDescriptor::operator=( const MemoryDescriptor& the_ot )
{ UTL_TRACE_OBJECTS_NONCONST();
   utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

   if( hd.EO.IsLocal || ohd.EO.IsLocal )
   {
      UTL_ErrorTrace trace( "MemoryDescriptor::operator=( const MemoryDescriptor& )" );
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

   utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_MEMORY, the_ot );

   // Safe to to a direct assignment here because if the object was
   // invalid and not a lazy lookup, the above CheckHandle would have thrown
   hd = ohd;

   hd.EO.IsBasic = isBasic;
   hd.EO.TypeUL  = typeUL;
   hd.EO.Type    = OBJ_MEMORY;
   return( *this );
}

//------------------------------------------------------------------------------
MemoryDescriptor MemoryDescriptor::Find( const StringS& the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
   return(( MemoryDescriptor )Object::Find(( const char* )the_name, OBJ_MEMORY ));
}

//------------------------------------------------------------------------------
MemoryDescriptor MemoryDescriptor::Find( const char* the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
   return(( MemoryDescriptor )Object::Find( the_name, OBJ_MEMORY ));
}

//------------------------------------------------------------------------------
int MemoryDescriptor::GetIdentifier() const
{ UTL_TRACE_OBJECTS_CONST();
   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
   if( ptr ) return (( const EV_MemoryDescriptor* )ptr )->GetMemId();

   // invalid object, what to do here???????, ERR0010 Invalid object
   UTL_ErrorTrace trace( "MemoryDescriptor::GetIdentifier()" );
   UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                    __LINE__ ); 
   return -1;
}

//------------------------------------------------------------------------------
int MemoryDescriptor::GetNumberOfBusses() const
{ UTL_TRACE_OBJECTS_CONST();
   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   if( ptr )
   {
      const EV_MemoryDescriptor* md = ( const EV_MemoryDescriptor* )ptr;
      return md->NumBusDescriptors();
   }

   // invalid object, what to do here???????, ERR0010 Invalid object
   UTL_ErrorTrace trace( "MemoryDescriptor::GetNumberOfBusses()" );
   UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                    __LINE__ ); 
   return 0;
}

//------------------------------------------------------------------------------
MemoryBusInfo MemoryDescriptor::GetBusInfo( int the_index ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "MemoryDescriptor::GetBusInfo( int )" );
   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   if( ptr )
   {
      const EV_MemoryDescriptor* md = ( const EV_MemoryDescriptor* )ptr;
      int busses = md->NumBusDescriptors();

      // if not within range, error regarding invalid paramether, and return EMPTY
      if(( the_index < 0 ) || ( the_index >= busses ))
      {
         // what to do here???????, ERR0002 Invalid parameter
         char temp[100] = "";
         sprintf( temp, "Index, %d, is not in between 0 and %d.", the_index,
                  busses );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL, __FILE__,
                          __LINE__ );  
         return EMPTY;
      }

      // within range, but it is actually empty
      const EVMD_BusDescriptor* dscp = md->BusDescriptor( the_index );
      if( dscp == NULL ) return EMPTY;

      MemoryBusInfo info = {0};
      info.NumberOfPins = dscp->GetPinListSize() + 1;
      info.BusName      = dscp->FieldAttribute();
      info.Pins         = UTL_GetPinMLFromPgid( dscp->GetPgid() );

      if(( 'X' <= info.BusName ) && ( info.BusName <= 'Z' ))
         info.NumberOfValues = 1 << dscp->BusSize();
      else
         info.NumberOfValues = dscp->BusSize();

      return info;
   }

   // invalid object, what to do here???????, ERR0010 Invalid object
   UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                    __LINE__ ); 
   return EMPTY;
}

//------------------------------------------------------------------------------
MemoryBusInfo MemoryDescriptor::GetBusInfo( char the_char ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "MemoryDescriptor::GetBusInfo( char )" );
   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   switch( the_char )
   {
      case 'X':  // X address bus
      case 'Y':  // Y address bus
      case 'Z':  // Z address bus
      case 'D':  // APG data bus
      case 'Q':  // Output data bus
         break;      // correct character bust name

      default:
         // what to do here???????, ERR0002 Invalid parameter
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter", NULL,
                          __FILE__, __LINE__ ); 
         break;
   }

   if( ptr )
   {
      const EV_MemoryDescriptor* md = ( const EV_MemoryDescriptor* )ptr;
      const EVMD_BusDescriptor* dscp = md->BusDescriptor( the_char );

      // bus name is valid, but the bus is empty, so return EMPTY
      if( dscp == NULL ) return EMPTY;

      MemoryBusInfo info = {0};
      info.NumberOfPins = dscp->GetPinListSize() + 1;
      info.BusName      = dscp->FieldAttribute();
      info.Pins         = UTL_GetPinMLFromPgid( dscp->GetPgid() );

      if(( 'X' <= info.BusName ) && ( info.BusName <= 'Z' ))
         info.NumberOfValues = 1 << dscp->BusSize();
      else
         info.NumberOfValues = dscp->BusSize();

      return info;
   }

   // invalid object, what to do here???????, ERR0010 Invalid object
   UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                    __LINE__ ); 
   return EMPTY;
}

//------------------------------------------------------------------------------
int MemoryDescriptor::GetRowSize() const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "MemoryDescriptor::GetRowSize()" );
   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   if( ptr )
   {
      const EV_MemoryDescriptor* md = ( const EV_MemoryDescriptor* )ptr;
      const EVMD_AddressTransform& addr = md->GetAddressTransform();
      return addr.GetNumAddress( EVMD_ROW );
   }

   // invalid object, what to do here???????, ERR0010 Invalid object
   UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                    __LINE__ ); 
   return 0;
}

//------------------------------------------------------------------------------
int MemoryDescriptor::GetColumnSize() const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "MemoryDescriptor::GetColumnSize()" );
   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   if( ptr )
   {
      const EV_MemoryDescriptor* md = ( const EV_MemoryDescriptor* )ptr;
      const EVMD_AddressTransform& addr = md->GetAddressTransform();
      return addr.GetNumAddress( EVMD_COL );
   }

   // invalid object, what to do here???????, ERR0010 Invalid object
   UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                    __LINE__ ); 
   return 0;
}

//------------------------------------------------------------------------------
int MemoryDescriptor::GetMaxFailSetting() const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "MemoryDescriptor::GetMaxFailSetting()" );
   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   if( ptr )
   {
      const EV_MemoryDescriptor* md = ( const EV_MemoryDescriptor* )ptr;
      return md->GetTotalFails();
   }

   // invalid object, what to do here???????, ERR0010 Invalid object
   UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                    __LINE__ ); 
   return 0;
}

//------------------------------------------------------------------------------
void MemoryDescriptor::SetMaxFailSetting( int the_numFails )
{ UTL_TRACE_OBJECTS_NONCONST();
   UTL_ErrorTrace trace( "MemoryDescriptor::SetMaxFailSetting()" );
   if( the_numFails < -1 )
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter", NULL,
                       __FILE__, __LINE__ ); 
      return;
   }

   utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERR0010 Invalid object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                       __LINE__ ); 
      return;
   }

   EV_MemoryDescriptor* md = ( EV_MemoryDescriptor* )ptr;

   if( the_numFails >= 0 )
      md->SetTotalFails( the_numFails );
   else
      md->ClearTotalFails();
}

//------------------------------------------------------------------------------
int MemoryDescriptor::GetLatency() const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "MemoryDescriptor::GetLatency()" );
   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   if( ptr )
   {
      const EV_MemoryDescriptor* md = ( const EV_MemoryDescriptor* )ptr;
      return md->GetDUTLatency();
   }

   // invalid object, what to do here???????, ERR0010 Invalid object
   UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                    __LINE__ ); 
   return -1;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
struct busValueNMax
{
      int      my_bus; // the address bus value
      unsigned my_max; // the number of possible value of buses (encoded)
};

static void getMemDscpPhysicalValue( EV_MemoryDescriptor* the_md,
                                     int the_x, int the_y, int the_z, int the_q,
                                     int& the_row, int& the_col )
{
   UTL_ErrorTrace trace( "getMemDscpPhysicalValue()" );
   the_row = 0;
   the_col = 0;

   busValueNMax value[] = { { the_x, static_cast<unsigned>(the_md->BusSizeOfFieldChar( 'X' )) },
                            { the_y, static_cast<unsigned>(the_md->BusSizeOfFieldChar( 'Y' )) },
                            { the_z, static_cast<unsigned>(the_md->BusSizeOfFieldChar( 'Z' )) },
                            { the_q, static_cast<unsigned>(the_md->BusSizeOfFieldChar( 'Q' )) } };

   // not within range, what to do here???????, ERR0002 Invalid parameter
   for( int ii = 0; ii < 4; ++ii )
   {
      unsigned max = value[ii].my_max;
      if( ii < 3 ) max = 1 << value[ii].my_max;
      if( !(( 0 <= value[ii].my_bus ) && ( value[ii].my_bus < max )))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Parameter is not within range", NULL, __FILE__,
                          __LINE__ ); 
         return;
      }
   }

   // So within the range, but it can get error during GetPhysical as well
   if( !the_md->GetPhysical( the_x, the_y, the_z, the_q, the_row, the_col ))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                       "Parameter is within range, but can't get physical value",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }
}

//------------------------------------------------------------------------------
int MemoryDescriptor::GetRowValue( int the_x, int the_y, int the_z, int the_q ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "MemoryDescriptor::GetRowValue()" );
   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   int row = 0;
   int col = 0;
   if( ptr )
   {
      getMemDscpPhysicalValue( ( EV_MemoryDescriptor* )ptr,
                               the_x, the_y, the_z, the_q, row, col );
      return row;
   }

   // invalid object, what to do here???????, ERR0010 Invalid object
   UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                    __LINE__ ); 
   return 0;
}

//------------------------------------------------------------------------------
int MemoryDescriptor::GetColumnValue( int the_x, int the_y, int the_z, int the_q ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "MemoryDescriptor::GetColumnValue()" );
   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   int row = 0;
   int col = 0;
   if( ptr )
   {
      getMemDscpPhysicalValue( ( EV_MemoryDescriptor* )ptr,
                               the_x, the_y, the_z, the_q, row, col );
      return col;
   }

   // invalid object, what to do here???????, ERR0010 Invalid object
   UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                    __LINE__ ); 
   return 0;
}

//------------------------------------------------------------------------------
void MemoryDescriptor::SetScrambleTable( int    the_numRows,
                                         int    the_numCols,
                                         IntS1D the_x,
                                         IntS1D the_y,
                                         IntS1D the_z,
                                         IntS1D the_q,
                                         IntS1D the_row,
                                         IntS1D the_col )
{ UTL_TRACE_OBJECTS_NONCONST();
   UTL_ErrorTrace trace( "MemoryDescriptor::SetScrambleTable()" );
   utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERR0010 Invalid object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                       __LINE__ ); 
      return;
   }

   // get the internal int array from IntS1D
   const int size = 6;

   // last element is used as the required 2nd argument to GetPointers but otherwise ignored
   int* ary[] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL };
   if (!(the_x.Valid() &&
         the_y.Valid() &&
         the_z.Valid() &&
         the_q.Valid() &&
         the_row.Valid() &&
         the_col.Valid()))
   {
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                      __LINE__ ); 
        return;
   }
   the_x.GetPointers(ary[0],ary[size]);
   the_y.GetPointers(ary[1],ary[size]);
   the_z.GetPointers(ary[2],ary[size]);
   the_q.GetPointers(ary[3],ary[size]);
   the_row.GetPointers(ary[4],ary[size]);
   the_col.GetPointers(ary[5],ary[size]);

   EVM_AddrLookupData data( the_numRows, the_numCols,
                            the_x.GetSize(), ary[0],
                            the_y.GetSize(), ary[1],
                            the_z.GetSize(), ary[2],
                            the_q.GetSize(), ary[3],
                            the_row.GetSize(), ary[4],
                            the_col.GetSize(), ary[5] );

   EV_MemoryDescriptor* md = ( EV_MemoryDescriptor* )ptr;

   // not within range, what to do here???????, ERR0002 Invalid parameter
   if( !( data.isNumRowsWithinRange() &&
          data.isNumColsWithinRange() &&
          data.isAnyValueWithinRange( md )))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Not within range", NULL,
                       __FILE__, __LINE__ ); 
      return;
   }

   // unable to set, so what to do here???????
   if( !md->SetAddressLookup( data ))
   {
      UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "Unable to set", NULL,
                       __FILE__, __LINE__ ); 
      return;
   }
}

//==============================================================================
}
