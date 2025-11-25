////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  BitMap.cpp
// Created: Wednesday August 01, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/08/01       Initial implementation, rajanee_UTL_115375
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <TestProg.hxx>
#include <MemoryBitMap.hxx>
#include <UTLErrorHandler.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <BaseObjSupport.h>
#include <Unison.h>
#include <UTL_TracerExtensions.h>

#include <list>

// UTL NAMESPACE ***************************************************************
namespace UTL
{
// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************
static BitMapConfiguration  EMPTY = BitMapConfiguration();
static BitMapSparseFailS    EMPTY_SPARSE_S = BitMapSparseFailS();
static BitMapSparseFailM    EMPTY_SPARSE_M = BitMapSparseFailM();
static BitMapStuckFailS     EMPTY_STUCK_S = BitMapStuckFailS();
static BitMapStuckFailM     EMPTY_STUCK_M = BitMapStuckFailM();

// CLASS IMPLEMENTATION ********************************************************
BitMap::BitMap()
   : Object( OBJ_BITMAP, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_BITMAP );
}

//------------------------------------------------------------------------------
BitMap::BitMap( const Object& the_ot )
   : Object( OBJ_BITMAP, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_BITMAP );

          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( BitMap * ) &the_ot ) ).HD );

    if( ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "BitMap::BitMap( const Object& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: The pass in object is local.",
                        NULL, __FILE__, __LINE__ );
       return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type locked to OBJ_BITMAP
    // CheckHandle will make sure the type matches when the lookup is finally completed
    hd.EO.Type   = OBJ_BITMAP;

    utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_BITMAP, the_ot );
}

//------------------------------------------------------------------------------
BitMap::BitMap( const BitMap& the_ot )
   : Object( OBJ_BITMAP, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_BITMAP );

          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

    if( ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "BitMap::BitMap( const BitMap& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: The pass in object is local.",
                        NULL, __FILE__, __LINE__ );
       return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type locked to OBJ_BITMAP
    // CheckHandle will make sure the type matches when the lookup is finally completed
    hd.EO.Type   = OBJ_BITMAP;

    utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_BITMAP, the_ot );
}

//--------------------------------------------------------------------------
BitMap::BitMap(const MagicVar & ot)
    : Object(OBJ_BITMAP,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_BITMAP );

    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const BitMap *)&ot) -> HD);
    hd.EO.MType = ohd.EO.MType;
    hd.EO.PtrIndex = ohd.EO.PtrIndex;
    hd.EO.TypeUL = false;
}

//------------------------------------------------------------------------------
BitMap::BitMap( const StringS& the_name )
   : Object( OBJ_BITMAP, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_BITMAP );
    utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
}

//------------------------------------------------------------------------------
BitMap::BitMap( const char* the_name )
   : Object( OBJ_BITMAP, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_BITMAP );
    utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
}

//------------------------------------------------------------------------------
BitMap::~BitMap()
{ UTL_TRACE_OBJECTS_NONCONST();}

//------------------------------------------------------------------------------
BitMap& BitMap::operator=( const Object& the_ot )
{ UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( BitMap * ) &the_ot ) ).HD );

    if( hd.EO.IsLocal || ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "BitMap::operator=( const Object& )" );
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

    utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_BITMAP, the_ot );

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = isBasic;
    hd.EO.TypeUL  = typeUL;
    hd.EO.Type    = OBJ_BITMAP;

    return( *this );
}

//------------------------------------------------------------------------------
BitMap& BitMap::operator=( const BitMap& the_ot )
{ UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

    if( hd.EO.IsLocal || ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "BitMap::operator=( const BitMap& )" );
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

    utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_BITMAP, the_ot );

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = isBasic;
    hd.EO.TypeUL  = typeUL;
    hd.EO.Type    = OBJ_BITMAP;

    return( *this );
}


//------------------------------------------------------------------------------
BitMap BitMap::Create( void )
{ UTL_TRACE_OBJECTS_NONCONST();
   return Object::Create( NULL, OBJ_BITMAP );
}

//------------------------------------------------------------------------------
BitMap BitMap::Create( const StringS& the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
   return Object::Create(( const char* )the_name, OBJ_BITMAP );
}

//------------------------------------------------------------------------------
BitMap BitMap::Create( const char* the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
   return Object::Create( the_name, OBJ_BITMAP );
}

//------------------------------------------------------------------------------
int BitMap::GetIdentifier() const
{ UTL_TRACE_OBJECTS_CONST();
   const utl_ObjHdr& hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*      ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   if( ptr ) return (( const EV_BitMapContainer* )ptr )->MemoryId();

   // invalid object
   UTL_ErrorTrace trace( "BitMap::GetIdentifier()" );
   UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                    __LINE__ ); 
   return -1;
}

//------------------------------------------------------------------------------
MemoryDescriptor BitMap::GetMemoryDescriptor() const
{ UTL_TRACE_OBJECTS_CONST();
   const utl_ObjHdr& hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*      ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   if( ptr )
   {
      const EV_BitMapContainer*  bm = ( const EV_BitMapContainer* )ptr;
      const EV_MemoryDescriptor* md = bm->GetDescriptor();

      if( md == NULL ) return UTL_VOID;
      const char* name = md->GetName();
      return ( MemoryDescriptor( name ));
   }

   // invalid object
   UTL_ErrorTrace trace( "BitMap::GetMemoryDescriptor()" );
   UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                    __LINE__ ); 
   return UTL_VOID;
}

//------------------------------------------------------------------------------
void BitMap::SetMemoryDescriptor( const MemoryDescriptor& the_md )
{ UTL_TRACE_OBJECTS_NONCONST();
   utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   UTL_ErrorTrace trace( "BitMap::SetMemoryDescriptor( const MemoryDescriptor& )" );
   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL ) 
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                       __LINE__ ); 
      return;
   }

   // No memory descriptor, what to do here???????, ERROR0002 Invalid parameter
   if( !the_md.Valid() )
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                       __FILE__, __LINE__ ); 
      return;
   }

   const utl_ObjHdr& md = utl_ObjectAccessor::instance().GetHdr(( const Object& )the_md );
   BaseSymbol*      mpt = utl_ObjectAccessor::instance().GetSymbol( md );

   // No memory descriptor, what to do here???????, ERROR0002 Invalid parameter
   if( mpt == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "No memory descriptor.", NULL,
                       __FILE__, __LINE__ ); 
      return;
   }

   EV_BitMapContainer* bm = ( EV_BitMapContainer* )ptr;
   bm->SetDescriptor(( const EV_MemoryDescriptor* )mpt );
   int id = bm->MemoryId();

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( id < 0 )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid memory id", NULL,
                       __FILE__, __LINE__ ); 
      return;
   }

   ev_VMBitMap& map = ev_MemDescBitMaps[ id ];
   map.SetDescriptor(( const EV_MemoryDescriptor* )mpt );
}

//------------------------------------------------------------------------------
BitMapConfiguration BitMap::GetConfiguration() const
{ UTL_TRACE_OBJECTS_CONST();
   const utl_ObjHdr& hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*      ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   if( ptr )
   {
      const EV_BitMapContainer*  bm = ( const EV_BitMapContainer* )ptr;
      EV_MemoryDescriptor* md = ( EV_MemoryDescriptor* )bm->GetDescriptor();

      if( md == NULL ) return EMPTY;
      BitMapConfiguration bmConfig = {0};
      MemoryDescriptor     mem( md->GetFullName() );

      bmConfig.Mem          = mem;

      MemoryBusInfo info = mem.GetBusInfo( 'X' );
      bmConfig.NumXValues = info.NumberOfValues;

      info = mem.GetBusInfo( 'Y' );
      bmConfig.NumYValues = info.NumberOfValues;

      info = mem.GetBusInfo( 'Z' );
      bmConfig.NumZValues = info.NumberOfValues;

      info = mem.GetBusInfo( 'Q' );
      bmConfig.NumQValues = info.NumberOfValues;

      bmConfig.NumRowValues = 1 << mem.GetRowSize();
      bmConfig.NumColValues = 1 << mem.GetColumnSize();

      return bmConfig;
   }

   return EMPTY;
}

//------------------------------------------------------------------------------
void BitMap::SetConfiguration( int the_numXBits,
                               int the_numYBits,
                               int the_numZBits,
                               int the_numQPins )
{ UTL_TRACE_OBJECTS_NONCONST();
   UTL_ErrorTrace trace( "BitMap::SetConfiguration( int, int, int, int )" );
   // not within range, what to do here???????, ERR0002 Invalid parameter
   if( !(( 0 <= the_numZBits ) && ( the_numZBits < 8 )))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "ZBits is not within range.",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }

   // not within range, what to do here???????, ERR0002 Invalid parameter
   if( !(( 0 <= the_numQPins ) && ( the_numQPins < 256 )))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "QPins is not within range.",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }

   int maxXYBits = 16;
   if(( the_numZBits == 0 ) && ( the_numQPins == 1 )) maxXYBits = 32;

   // not within range, what to do here???????, ERR0002 Invalid parameter
   if( !(( 0 <= the_numXBits ) && ( the_numXBits < maxXYBits )))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "XBits is not within range.",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }

   // not within range, what to do here???????, ERR0002 Invalid parameter
   if( !(( 0 <= the_numYBits ) && ( the_numYBits < maxXYBits )))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "YBits is not within range.",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }

   const utl_ObjHdr& hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*      ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }

   const EV_BitMapContainer*  bm = ( const EV_BitMapContainer* )ptr;
   int id = bm->MemoryId();

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( id < 0 )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Object id is invalid.",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }

   // because the Config wants an "decoded" value, but the args is "encoded"
   ev_VMBitMap& map = ev_MemDescBitMaps[ id ];
   map.Config( LoadedSites.GetLargestSite(),
               1 << the_numXBits,
               1 << the_numYBits,
               the_numQPins,
               1 << the_numZBits );
}

//------------------------------------------------------------------------------
void BitMap::Reset()
{ UTL_TRACE_OBJECTS_NONCONST();
   utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   UTL_ErrorTrace trace( "BitMap::Reset()" );
   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }

   EV_BitMapContainer* bm = ( EV_BitMapContainer* )ptr;
   int id = bm->MemoryId();

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( id < 0 )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Object id is invalid.",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }

   // All active sites will be reset
   for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
      bm->ResetBitMapFails( *it );

   ev_VMBitMap& map = ev_MemDescBitMaps[ id ];
   map.Reset();
}

//------------------------------------------------------------------------------
struct numValPair {
      int&     my_input;
      unsigned my_max;
};

int BitMap::AddFail( SITE the_site, int the_xVal, int the_yVal, int the_zVal,
                     int  the_qVal )
{ UTL_TRACE_OBJECTS_NONCONST();
   UTL_ErrorTrace( "BitMap::AddFail( SITE, int, int, int, int )" );
   // not within range, what to do here???????, ERR0002 Invalid parameter
   if( !(( NO_SITES <= the_site ) && ( the_site <= LoadedSites.GetLargestSite() )))
   {
      char temp[100] = "";
      sprintf( temp, "Site(%d) isn't within LoadedSites( %d ).", the_site,
               LoadedSites.GetLargestSite() );
      UTL_ReportError( UTL_ERR_INVALID_SITE, temp, NULL, __FILE__, __LINE__ ); 
      return -1;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                       NULL, __FILE__, __LINE__ ); 
      return -1;
   }

   EV_BitMapContainer* bm = ( EV_BitMapContainer* )ptr;

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   int id = bm->MemoryId();
   if( id < 0 ) // Can I consider that I cannot access the VM version of BitMap?
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Object id is invalid.",
                       NULL, __FILE__, __LINE__ ); 
      return -1;
   }

   EV_MemoryDescriptor* md = ( EV_MemoryDescriptor* )bm->GetDescriptor();

   // invalid object, what to do here???????.  Do we need memory descriptor to
   // do "AddFail"?
   if( md == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                       NULL, __FILE__, __LINE__ ); 
      return -1;
   }

   MemoryDescriptor memDscp( md->GetFullName() );
   MemoryBusInfo info[] = { memDscp.GetBusInfo( 'X' ),
                             memDscp.GetBusInfo( 'Y' ),
                             memDscp.GetBusInfo( 'Z' ),
                             memDscp.GetBusInfo( 'Q' ) };


   numValPair value[]
      = { { the_xVal, info[0].NumberOfValues },
          { the_yVal, info[1].NumberOfValues },
          { the_zVal, info[2].NumberOfValues },
          { the_qVal, info[3].NumberOfValues } };

   // not within range, what to do here???????, ERR0002 Invalid parameter
   for( int ii = 0; ii < 4; ++ii )
      if( value[ii].my_input )
         if( !(( 0 <= value[ii].my_input ) && ( value[ii].my_input < value[ii].my_max )))
         {
            char temp[100] = "";
            sprintf( temp, "Parameter value(%d) isn't in range(0 - %d).",
                     value[ii].my_input, value[ii].my_max );
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL, __FILE__,
                             __LINE__ ); 
            return -1;
         }

   ev_VMBitMap& map = ev_MemDescBitMaps[id];
   int val = map.AddFail( the_site - 1, the_qVal, the_xVal, the_yVal, the_zVal );
   return val;
}

//------------------------------------------------------------------------------
IntM BitMap::GetNumberOfRawFails( const BitMapViewS& the_view ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "BitMap::GetNumberOfRawFails( const BitMapViewS& the_view )" );
   // not of the correct enum, what to do here???????, ERR0002 Invalid parameter
   if(( the_view != BITMAP_LOGICAL ) && ( the_view != BITMAP_PHYSICAL ))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Wrong Enum type.",
                       NULL, __FILE__, __LINE__ ); 
      return UTL_VOID;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                       NULL, __FILE__, __LINE__ ); 
      return UTL_VOID;
   }

   const EV_BitMapContainer* bm = ( const EV_BitMapContainer* )ptr;

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   int id = bm->MemoryId();
   if( id < 0 ) // Can I consider that I cannot access the VM version of BitMap?
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return UTL_VOID;
   }

   EV_BitMapViewType view = EVM_Logical;
   if( the_view == BITMAP_PHYSICAL ) view = EVM_Physical;

   ev_VMBitMap& map = ev_MemDescBitMaps[id];
   IntM fails;
   // All active sites will be reset
   for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
      fails[ *it ] = map.NumberOfFails( view, ( *it ) - 1 );

   return fails;
}

//------------------------------------------------------------------------------
int BitMap::GetNumberOfRawFails( SITE               the_site,
                                 const BitMapViewS& the_view ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "BitMap::GetNumberOfRawFails( SITE, const BitMapViewS& )" );
   // not within range, what to do here???????, ERR0002 Invalid parameter
   if( !(( NO_SITES <= the_site ) && ( the_site <= LoadedSites.GetLargestSite() )))
   {
      char temp[100] = "";
      sprintf( temp, "Site(%d) isn't within LoadedSites( %d ).", the_site,
               LoadedSites.GetLargestSite() );
      UTL_ReportError( UTL_ERR_INVALID_SITE, temp, NULL, __FILE__, __LINE__ ); 
      return 0;
   }

   // not of the correct enum, what to do here???????, ERR0002 Invalid parameter
   if(( the_view != BITMAP_LOGICAL ) && ( the_view != BITMAP_PHYSICAL ))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Wrong Enum type.",
                       NULL, __FILE__, __LINE__ ); 
      return 0;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object.",
                       NULL, __FILE__, __LINE__ ); 
      return 0;
   }

   const EV_BitMapContainer* bm = ( const EV_BitMapContainer* )ptr;

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   int id = bm->MemoryId();
   if( id < 0 ) // Can I consider that I cannot access the VM version of BitMap?
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return 0;
   }

   EV_BitMapViewType view = EVM_Logical;
   if( the_view == BITMAP_PHYSICAL ) view = EVM_Physical;

   ev_VMBitMap& map = ev_MemDescBitMaps[id];
   return map.NumberOfFails( view, the_site - 1 );
}

//------------------------------------------------------------------------------
IntM BitMap::GetNumberOfSparseFails( const BitMapViewS& the_view ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "BitMap::GetNumberOfSparseFails( const BitMapViewS& )" );
   // not of the correct enum, what to do here???????, ERR0002 Invalid parameter
   if(( the_view != BITMAP_LOGICAL ) && ( the_view != BITMAP_PHYSICAL ))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Wrong Enum type.",
                       NULL, __FILE__, __LINE__ ); 
      return UTL_VOID;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                       NULL, __FILE__, __LINE__ ); 
      return UTL_VOID;
   }

   const EV_BitMapContainer* bm = ( const EV_BitMapContainer* )ptr;

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   int id = bm->MemoryId();
   if( id < 0 ) // Can I consider that I cannot access the VM version of BitMap?
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return UTL_VOID;
   }

   EV_BitMapViewType view = EVM_Logical;
   if( the_view == BITMAP_PHYSICAL ) view = EVM_Physical;
   IntM fails;
   ev_VMBitMap& map = ev_MemDescBitMaps[id];
   for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
      fails[ *it ] = map.NumberOfSparseFails( view, ( *it ) - 1 );

   return fails;
}

//------------------------------------------------------------------------------
int BitMap::GetNumberOfSparseFails( SITE               the_site,
                                    const BitMapViewS& the_view ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "BitMap::GetNumberOfSparseFails( SITE, const BitMapViewS& )" );
   // not within range, what to do here???????, ERR0002 Invalid parameter
   if( !(( NO_SITES <= the_site ) && ( the_site <= LoadedSites.GetLargestSite() )))
   {
      char temp[100] = "";
      sprintf( temp, "Site(%d) isn't within LoadedSites( %d ).", the_site,
               LoadedSites.GetLargestSite() );
      UTL_ReportError( UTL_ERR_INVALID_SITE, temp, NULL, __FILE__, __LINE__ ); 
      return 0;
   }

   // not of the correct enum, what to do here???????, ERR0002 Invalid parameter
   if(( the_view != BITMAP_LOGICAL ) && ( the_view != BITMAP_PHYSICAL ))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Wrong Enum type.",
                       NULL, __FILE__, __LINE__ ); 
      return 0;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                       NULL, __FILE__, __LINE__ ); 
      return 0;
   }

   const EV_BitMapContainer* bm = ( const EV_BitMapContainer* )ptr;

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   int id = bm->MemoryId();
   if( id < 0 ) // Can I consider that I cannot access the VM version of BitMap?
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return 0;
   }

   EV_BitMapViewType view = EVM_Logical;
   if( the_view == BITMAP_PHYSICAL ) view = EVM_Physical;

   ev_VMBitMap& map = ev_MemDescBitMaps[id];
   return map.NumberOfSparseFails( view, the_site - 1 );
}

//------------------------------------------------------------------------------
IntM BitMap::GetNumberOfStuckFails( const BitMapViewS& the_view ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "BitMap::GetNumberOfStuckFails( const BitMapViewS& )" );
   // not of the correct enum, what to do here???????, ERR0002 Invalid parameter
   if(( the_view != BITMAP_LOGICAL ) && ( the_view != BITMAP_PHYSICAL ))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Wrong Enum type.",
                       NULL, __FILE__, __LINE__ ); 
      return UTL_VOID;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                       NULL, __FILE__, __LINE__ ); 
      return UTL_VOID;
   }

   const EV_BitMapContainer* bm = ( const EV_BitMapContainer* )ptr;

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   int id = bm->MemoryId();
   if( id < 0 ) // Can I consider that I cannot access the VM version of BitMap?
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return UTL_VOID;
   }

   EV_BitMapViewType view = EVM_Logical;
   if( the_view == BITMAP_PHYSICAL ) view = EVM_Physical;

   ev_VMBitMap& map = ev_MemDescBitMaps[id];
   IntM fails;
   for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
      fails[ *it ] = map.NumberOfStuckFails( view, ( *it ) - 1 );

   return fails;
}

//------------------------------------------------------------------------------
int BitMap::GetNumberOfStuckFails( SITE               the_site,
                                   const BitMapViewS& the_view ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "BitMap::GetNumberOfStuckFails( SITE, const BitMapViewS& )" );
   // not within range, what to do here???????, ERR0002 Invalid parameter
   if( !(( NO_SITES <= the_site ) && ( the_site <= LoadedSites.GetLargestSite() )))
   {
      char temp[100] = "";
      sprintf( temp, "Site(%d) isn't within LoadedSites( %d ).", the_site,
               LoadedSites.GetLargestSite() );
      UTL_ReportError( UTL_ERR_INVALID_SITE, temp, NULL, __FILE__, __LINE__ ); 
      return 0;
   }

   // not of the correct enum, what to do here???????, ERR0002 Invalid parameter
   if(( the_view != BITMAP_LOGICAL ) && ( the_view != BITMAP_PHYSICAL ))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Wrong Enum type.",
                       NULL, __FILE__, __LINE__ ); 
      return 0;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                       NULL, __FILE__, __LINE__ ); 
      return 0;
   }

   const EV_BitMapContainer* bm = ( const EV_BitMapContainer* )ptr;

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   int id = bm->MemoryId();
   if( id < 0 ) // Can I consider that I cannot access the VM version of BitMap?
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return 0;
   }

   EV_BitMapViewType view = EVM_Logical;
   if( the_view == BITMAP_PHYSICAL ) view = EVM_Physical;

   ev_VMBitMap& map = ev_MemDescBitMaps[id];
   return map.NumberOfStuckFails( view, the_site - 1 );
}

//------------------------------------------------------------------------------
static BitMapSparseFailS getRawFails( const ev_VMBitMap& the_map,
                                      const BitMapViewS& the_view,
                                      SITE               the_site,
                                      int                the_maxFails )
{
   BitMapSparseFailS fails = BitMapSparseFailS();
   if( the_maxFails < 0 ) the_maxFails = the_map.NumberOfFails( the_site - 1 );

   VIntArray xary;
   VIntArray yary;
   VIntArray zary;
   VIntArray dary;

   switch( the_view )
   {
      case BITMAP_LOGICAL:
      {
         fails.NumRecords = the_map.FetchFails( the_site - 1,
                                                 the_maxFails,
                                                 xary,
                                                 yary,
                                                 zary,
                                                 dary );
      }
      break;

      case BITMAP_PHYSICAL:
      {
         fails.NumRecords = the_map.FetchFails( the_site - 1,
                                                 the_maxFails,
                                                 xary,
                                                 yary );
      }
      break;
   };

   if( fails.NumRecords <= 0 ) return fails;
   int max = 0;
   if( the_view == BITMAP_LOGICAL ) max = fails.NumRecords;

   fails.XVals = IntS1D( fails.NumRecords, 0 );
   fails.YVals = IntS1D( fails.NumRecords, 0 );
   fails.ZVals = IntS1D( max, 0 );
   fails.QVals = IntS1D( max, 0 );

   for( int ii = 0; ii < fails.NumRecords; ++ii )
   {
      fails.XVals[ii] = xary[ii];
      fails.YVals[ii] = yary[ii];
      if( the_view == BITMAP_LOGICAL )
      {
         fails.ZVals[ii] = zary[ii];
         fails.QVals[ii] = dary[ii];
      }
   }

   return fails;
}

//------------------------------------------------------------------------------
BitMapSparseFailM BitMap::GetRawFails( const BitMapViewS& the_view,
                                       int                the_maxFails ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "BitMap::GetRawFails( const BitMapViewS&, int ) const" );
   // not of the correct enum, what to do here???????, ERR0002 Invalid parameter
   if(( the_view != BITMAP_LOGICAL ) && ( the_view != BITMAP_PHYSICAL ))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Wrong Enum type.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_M;
   }

   // not within the range, what to do here???????, ERR0002 Invalid parameter
   if( the_maxFails < -1 )
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "maxFails is less than -1",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_M;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_M;
   }

   const EV_BitMapContainer* bm = ( const EV_BitMapContainer* )ptr;

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   int id = bm->MemoryId();
   if( id < 0 ) // Can I consider that I cannot access the VM version of BitMap?
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_M;
   }

   BitMapSparseFailM retFails = EMPTY_SPARSE_M;

   int maxSize = 0;
   std::list<BitMapSparseFailS> failsList;
   for( SiteIter si = ActiveSites.Begin(); !si.End(); ++si )
   {
      BitMapSparseFailS dataS = getRawFails( ev_MemDescBitMaps[id], the_view, *si,
                                the_maxFails );
      failsList.push_back( dataS );
      if (dataS.NumRecords > maxSize)
        maxSize = dataS.NumRecords;
   }

   retFails.QVals.Resize(maxSize,0,SV_CONTENT_LOSE);
   retFails.XVals.Resize(maxSize,0,SV_CONTENT_LOSE);
   retFails.YVals.Resize(maxSize,0,SV_CONTENT_LOSE);
   retFails.ZVals.Resize(maxSize,0,SV_CONTENT_LOSE);

   std::list<BitMapSparseFailS>::iterator it = failsList.begin(), end = failsList.end();

   for( SiteIter si = ActiveSites.Begin(); !si.End() && it != end; ++si, ++it )
   {
      BitMapSparseFailS & dataS = (*it);

      retFails.NumRecords[*si] = dataS.NumRecords;

      {
        int *start = NULL,*end = NULL;
        const int *ostart = NULL, *oend = NULL;
        retFails.QVals[*si].GetPointers(start,end);
        dataS.QVals.GetPointers(ostart,oend);
        if (start && end && ostart && oend && (oend - ostart) <= (end - start))
          std::copy(ostart,oend,start);
      }
      {
        int *start = NULL,*end = NULL;
        const int *ostart = NULL, *oend = NULL;
        retFails.XVals[*si].GetPointers(start,end);
        dataS.XVals.GetPointers(ostart,oend);
        if (start && end && ostart && oend && (oend - ostart) <= (end - start))
          std::copy(ostart,oend,start);
      }
      {
        int *start = NULL,*end = NULL;
        const int *ostart = NULL, *oend = NULL;
        retFails.YVals[*si].GetPointers(start,end);
        dataS.YVals.GetPointers(ostart,oend);
        if (start && end && ostart && oend && (oend - ostart) <= (end - start))
          std::copy(ostart,oend,start);
      }
      {
        int *start = NULL,*end = NULL;
        const int *ostart = NULL, *oend = NULL;
        retFails.ZVals[*si].GetPointers(start,end);
        dataS.ZVals.GetPointers(ostart,oend);
        if (start && end && ostart && oend && (oend - ostart) <= (end - start))
          std::copy(ostart,oend,start);
      }
   }

   return retFails;
}

//------------------------------------------------------------------------------
BitMapSparseFailS BitMap::GetRawFails( SITE               the_site,
                                       const BitMapViewS& the_view,
                                       int                the_maxFails ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "BitMap::GetRawFails( SITE, const BitMapViewS&, int ) const" );
   // not within range, what to do here???????, ERR0002 Invalid parameter
   if( !(( NO_SITES <= the_site ) && ( the_site <= LoadedSites.GetLargestSite() )))
   {
      char temp[100] = "";
      sprintf( temp, "Site(%d) isn't within LoadedSites( %d ).", the_site,
               LoadedSites.GetLargestSite() );
      UTL_ReportError( UTL_ERR_INVALID_SITE, temp, NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_S;
   }

   // not of the correct enum, what to do here???????, ERR0002 Invalid parameter
   if(( the_view != BITMAP_LOGICAL ) && ( the_view != BITMAP_PHYSICAL ))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Wrong Enum type.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_S;
   }

   // not within the range, what to do here???????, ERR0002 Invalid parameter
   if( the_maxFails < -1 )
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "maxFails is less than -1",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_S;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_S;
   }

   const EV_BitMapContainer* bm = ( const EV_BitMapContainer* )ptr;

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   int id = bm->MemoryId();
   if( id < 0 ) // Can I consider that I cannot access the VM version of BitMap?
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_S;
   }

   return getRawFails( ev_MemDescBitMaps[id], the_view, the_site, the_maxFails );
}

//------------------------------------------------------------------------------
static BitMapSparseFailS getSparseFails( const EV_VMFlmyInfoArray& the_flmy,
                                         const BitMapViewS&        the_view )
{
   BitMapSparseFailS fails = BitMapSparseFailS();

   int num = the_flmy.LargestDefined() + 1;
   int max = 0;
   if( the_view == BITMAP_LOGICAL ) max = num;

   fails.XVals = IntS1D( num, 0 );
   fails.YVals = IntS1D( num, 0 );
   fails.ZVals = IntS1D( max, 0 );
   fails.QVals = IntS1D( max, 0 );

   int jj  = 0;
   for( int ii = 0; ii < num; ++ii )
      if( the_flmy[ii].Valid() &&
          ( the_flmy[ii].SparseFail.GetHeader() == EV_Sparse ))
      {
         const EV_SparseFail& sparse = the_flmy[ii].SparseFail;

         switch( the_view )
         {
            case BITMAP_PHYSICAL:
               if( sparse.IsPhysical() )
               {
                  fails.XVals[jj] = sparse.GetXAddr();
                  fails.YVals[jj] = sparse.GetYAddr();
                  ++jj;
               }
               break;

            case BITMAP_LOGICAL:
               if( !sparse.IsPhysical() )
               {
                  fails.XVals[jj] = sparse.GetXAddr();
                  fails.YVals[jj] = sparse.GetYAddr();
                  if( sparse.ZValid() ) fails.ZVals[jj] = sparse.GetZAddr();
                  fails.QVals[jj] = sparse.GetData();
                  ++jj;
               }
               break;
         }
      } // if valid and is sparse

   fails.NumRecords = jj;
   return fails;
}

//------------------------------------------------------------------------------
BitMapSparseFailM BitMap::GetSparseFails( const BitMapViewS& the_view ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "BitMap::GetSparseFails( const BitMapViewS& ) const" );
   // not of the correct enum, what to do here???????, ERR0002 Invalid parameter
   if(( the_view != BITMAP_LOGICAL ) && ( the_view != BITMAP_PHYSICAL ))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Wrong Enum type.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_M;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_M;
   }

   const EV_BitMapContainer* bm = ( const EV_BitMapContainer* )ptr;

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   int id = bm->MemoryId();
   if( id < 0 ) // Can I consider that I cannot access the VM version of BitMap?
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_M;
   }

   EV_BitMapViewType view = EVM_Logical;
   if( the_view == BITMAP_PHYSICAL ) view = EVM_Physical;

   ev_VMBitMap& map = ( ev_VMBitMap& )ev_MemDescBitMaps[id];
   BitMapSparseFailM retFails = EMPTY_SPARSE_M;


   int maxSize = 0;
   typedef std::list<std::pair<BitMapSparseFailS,bool> > ListType;
   ListType failsList;

   for( SiteIter si = ActiveSites.Begin(); !si.End(); ++si )
   {
      ev_MemCacheSite* data = map.GetSiteData( view, *si - 1 );
      if( data )
      {
          BitMapSparseFailS dataS = getSparseFails( data->GetSparseFails(), the_view );
          failsList.push_back(std::make_pair(dataS,true));

          if (dataS.NumRecords > maxSize)
            maxSize = dataS.NumRecords;
      }
      else
          failsList.push_back(std::make_pair(EMPTY_SPARSE_S,false));
   }

   retFails.QVals.Resize(maxSize,0,SV_CONTENT_LOSE);
   retFails.XVals.Resize(maxSize,0,SV_CONTENT_LOSE);
   retFails.YVals.Resize(maxSize,0,SV_CONTENT_LOSE);
   retFails.ZVals.Resize(maxSize,0,SV_CONTENT_LOSE);

   ListType::iterator it = failsList.begin(), end = failsList.end();

   for( SiteIter si = ActiveSites.Begin(); !si.End() && it != end; ++si, ++it )
   {
      if ((*it).second)
      {
          BitMapSparseFailS & dataS = (*it).first;
    
          retFails.NumRecords[*si] = dataS.NumRecords;
    
          {
            int *start = NULL,*end = NULL;
            const int *ostart = NULL, *oend = NULL;
            retFails.QVals[*si].GetPointers(start,end);
            dataS.QVals.GetPointers(ostart,oend);
            if (start && end && ostart && oend && (oend - ostart) <= (end - start))
              std::copy(ostart,oend,start);
          }
          {
            int *start = NULL,*end = NULL;
            const int *ostart = NULL, *oend = NULL;
            retFails.XVals[*si].GetPointers(start,end);
            dataS.XVals.GetPointers(ostart,oend);
            if (start && end && ostart && oend && (oend - ostart) <= (end - start))
              std::copy(ostart,oend,start);
          }
          {
            int *start = NULL,*end = NULL;
            const int *ostart = NULL, *oend = NULL;
            retFails.YVals[*si].GetPointers(start,end);
            dataS.YVals.GetPointers(ostart,oend);
            if (start && end && ostart && oend && (oend - ostart) <= (end - start))
              std::copy(ostart,oend,start);
          }
          {
            int *start = NULL,*end = NULL;
            const int *ostart = NULL, *oend = NULL;
            retFails.ZVals[*si].GetPointers(start,end);
            dataS.ZVals.GetPointers(ostart,oend);
            if (start && end && ostart && oend && (oend - ostart) <= (end - start))
              std::copy(ostart,oend,start);
          }
      }
   }

   return retFails;
}

//------------------------------------------------------------------------------
BitMapSparseFailS BitMap::GetSparseFails( SITE               the_site,
                                          const BitMapViewS& the_view ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "BitMap::GetSparseFails( SITE, const BitMapViewS& ) const" );
   // not within range, what to do here???????, ERR0002 Invalid parameter
   if( !(( NO_SITES <= the_site ) && ( the_site <= LoadedSites.GetLargestSite() )))
   {
      char temp[100] = "";
      sprintf( temp, "Site(%d) isn't within LoadedSites( %d ).", the_site,
               LoadedSites.GetLargestSite() );
      UTL_ReportError( UTL_ERR_INVALID_SITE, temp, NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_S;
   }

   // not of the correct enum, what to do here???????, ERR0002 Invalid parameter
   if(( the_view != BITMAP_LOGICAL ) && ( the_view != BITMAP_PHYSICAL ))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Wrong Enum type.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_S;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_S;
   }

   const EV_BitMapContainer* bm = ( const EV_BitMapContainer* )ptr;

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   int id = bm->MemoryId();
   if( id < 0 ) // Can I consider that I cannot access the VM version of BitMap?
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_SPARSE_S;
   }

   EV_BitMapViewType view = EVM_Logical;
   if( the_view == BITMAP_PHYSICAL ) view = EVM_Physical;

   ev_VMBitMap& map = ( ev_VMBitMap& )ev_MemDescBitMaps[id];
   ev_MemCacheSite* data = map.GetSiteData( view, the_site - 1 );

   if( data == NULL ) return EMPTY_SPARSE_S;
   return getSparseFails( data->GetSparseFails(), the_view );
}

//------------------------------------------------------------------------------
static BitMapStuckFailS getStuckFails( const EV_VMFlmyInfoArray& the_flmy,
                                       const BitMapViewS&        the_view )
{
   BitMapStuckFailS fails = BitMapStuckFailS();
   int num = the_flmy.LargestDefined() + 1;
   fails.YOriented = BoolS1D( num, false );
   fails.Ref       = IntS1D( num, 0 );
   fails.From      = IntS1D( num, 0 );
   fails.To        = IntS1D( num, 0 );
   fails.ZVals     = IntS1D(( the_view == BITMAP_LOGICAL ) ? num : 0, 0 );
   fails.QVals     = IntS1D(( the_view == BITMAP_LOGICAL ) ? num : 0, 0 );

   int jj = 0;
   for( int ii = 0; ii < num; ++ii )
      if( the_flmy[ii].Valid() &&
          ( the_flmy[ii].SparseFail.GetHeader() != EV_Sparse ))
      {
         const EV_RowColFail& stuck = the_flmy[ii].RowColFail;

         switch( the_view )
         {
            case BITMAP_PHYSICAL:
               if( stuck.IsPhysical() )
               {
                  fails.YOriented[jj] = bool( stuck.GetStatusA() == EV_YAddress );
                  fails.Ref[jj]  = stuck.GetAAddr();
                  fails.From[jj] = stuck.GetBAddrFrom();
                  fails.To[jj]   = stuck.GetBAddrTo();
                  ++jj;
               }
               break;

            case BITMAP_LOGICAL:
               if( !stuck.IsPhysical() )
               {
                  fails.YOriented[jj] = bool( stuck.GetStatusA() == EV_YAddress );
                  fails.Ref[jj]   = stuck.GetAAddr();
                  fails.From[jj]  = stuck.GetBAddrFrom();
                  fails.To[jj]    = stuck.GetBAddrTo();
                  fails.QVals[jj] = stuck.GetData();
                  if( stuck.ZValid() ) fails.ZVals[jj] = stuck.GetZAddr();
                  ++jj;
               }
               break;
         }
      }


   fails.NumRecords = jj;
   return fails;
}

//------------------------------------------------------------------------------
BitMapStuckFailM BitMap::GetStuckFails( const BitMapViewS& the_view ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "BitMap::GetStuckFails( const BitMapViewS& ) const" );
   // not of the correct enum, what to do here???????, ERR0002 Invalid parameter
   if(( the_view != BITMAP_LOGICAL ) && ( the_view != BITMAP_PHYSICAL ))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Wrong Enum type.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_STUCK_M;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_STUCK_M;
   }

   const EV_BitMapContainer* bm = ( const EV_BitMapContainer* )ptr;

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   int id = bm->MemoryId();
   if( id < 0 ) // Can I consider that I cannot access the VM version of BitMap?
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_STUCK_M;
   }

   EV_BitMapViewType view = EVM_Logical;
   if( the_view == BITMAP_PHYSICAL ) view = EVM_Physical;

   ev_VMBitMap& map = ( ev_VMBitMap& )ev_MemDescBitMaps[id];
   BitMapStuckFailM retFails = EMPTY_STUCK_M;


   int maxSize = 0;
   typedef std::list<std::pair<BitMapStuckFailS,bool> > ListType;
   ListType failsList;

   for( SiteIter si = ActiveSites.Begin(); !si.End(); ++si )
   {
      ev_MemCacheSite* data = map.GetSiteData( view, *si - 1 );
      if( data )
      {
          BitMapStuckFailS dataS = getStuckFails( data->GetRowColFails(), the_view );
          failsList.push_back(std::make_pair(dataS,true));

          if (dataS.NumRecords > maxSize)
            maxSize = dataS.NumRecords;
      }
      else
          failsList.push_back(std::make_pair(EMPTY_STUCK_S,false));
   }
    
   retFails.From.Resize(maxSize,0,SV_CONTENT_LOSE);
   retFails.QVals.Resize(maxSize,0,SV_CONTENT_LOSE);
   retFails.Ref.Resize(maxSize,0,SV_CONTENT_LOSE);
   retFails.To.Resize(maxSize,0,SV_CONTENT_LOSE);
   retFails.YOriented.Resize(maxSize,0,SV_CONTENT_LOSE);
   retFails.ZVals.Resize(maxSize,0,SV_CONTENT_LOSE);

   ListType::iterator it = failsList.begin(), end = failsList.end();

   for( SiteIter si = ActiveSites.Begin(); !si.End() && it != end; ++si, ++it )
   {
      if ((*it).second)
      {
          BitMapStuckFailS & dataS = (*it).first;
    
          retFails.NumRecords[*si] = dataS.NumRecords;

          {
            int *start = NULL,*end = NULL;
            const int *ostart = NULL, *oend = NULL;
            retFails.From[*si].GetPointers(start,end);
            dataS.From.GetPointers(ostart,oend);
            if (start && end && ostart && oend && (oend - ostart) <= (end - start))
              std::copy(ostart,oend,start);
          }
          {
            int *start = NULL,*end = NULL;
            const int *ostart = NULL, *oend = NULL;
            retFails.QVals[*si].GetPointers(start,end);
            dataS.QVals.GetPointers(ostart,oend);
            if (start && end && ostart && oend && (oend - ostart) <= (end - start))
              std::copy(ostart,oend,start);
          }
          {
            int *start = NULL,*end = NULL;
            const int *ostart = NULL, *oend = NULL;
            retFails.Ref[*si].GetPointers(start,end);
            dataS.Ref.GetPointers(ostart,oend);
            if (start && end && ostart && oend && (oend - ostart) <= (end - start))
              std::copy(ostart,oend,start);
          }
          {
            int *start = NULL,*end = NULL;
            const int *ostart = NULL, *oend = NULL;
            retFails.To[*si].GetPointers(start,end);
            dataS.To.GetPointers(ostart,oend);
            if (start && end && ostart && oend && (oend - ostart) <= (end - start))
              std::copy(ostart,oend,start);
          }
          {
            bool *start = NULL,*end = NULL;
            const bool *ostart = NULL, *oend = NULL;
            retFails.YOriented[*si].GetPointers(start,end);
            dataS.YOriented.GetPointers(ostart,oend);
            if (start && end && ostart && oend && (oend - ostart) <= (end - start))
              std::copy(ostart,oend,start);
          }
          {
            int *start = NULL,*end = NULL;
            const int *ostart = NULL, *oend = NULL;
            retFails.ZVals[*si].GetPointers(start,end);
            dataS.ZVals.GetPointers(ostart,oend);
            if (start && end && ostart && oend && (oend - ostart) <= (end - start))
              std::copy(ostart,oend,start);
          }
      }
   }

   return retFails;
}

//------------------------------------------------------------------------------
BitMapStuckFailS BitMap::GetStuckFails( SITE               the_site,
                                        const BitMapViewS& the_view ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "BitMap::GetStuckFails( SITE, const BitMapViewS& ) const" );
   // not within range, what to do here???????, ERR0002 Invalid parameter
   if( !(( NO_SITES <= the_site ) && ( the_site <= LoadedSites.GetLargestSite() )))
   {
      char temp[100] = "";
      sprintf( temp, "Site(%d) isn't within LoadedSites( %d ).", the_site,
               LoadedSites.GetLargestSite() );
      UTL_ReportError( UTL_ERR_INVALID_SITE, temp, NULL, __FILE__, __LINE__ ); 
      return EMPTY_STUCK_S;
   }

   // not of the correct enum, what to do here???????, ERR0002 Invalid parameter
   if(( the_view != BITMAP_LOGICAL ) && ( the_view != BITMAP_PHYSICAL ))
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Wrong Enum type.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_STUCK_S;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_STUCK_S;
   }

   const EV_BitMapContainer* bm = ( const EV_BitMapContainer* )ptr;

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   int id = bm->MemoryId();
   if( id < 0 ) // Can I consider that I cannot access the VM version of BitMap?
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return EMPTY_STUCK_S;
   }

   EV_BitMapViewType view = EVM_Logical;
   if( the_view == BITMAP_PHYSICAL ) view = EVM_Physical;

   ev_VMBitMap& map = ( ev_VMBitMap& )ev_MemDescBitMaps[id];
   ev_MemCacheSite* data = map.GetSiteData( view, the_site - 1 );

   if( data == NULL ) return EMPTY_STUCK_S;
   return getStuckFails( data->GetRowColFails(), the_view );
}

//------------------------------------------------------------------------------
void BitMap::AccumulateFails( const BitMap& the_from )
{ UTL_TRACE_OBJECTS_NONCONST();
   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   UTL_ErrorTrace trace( "AccumulateFails( const BitMap& )" );
   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }

   const EV_BitMapContainer*  bm = ( const EV_BitMapContainer* )ptr;
   int idTo = bm->MemoryId();

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( idTo < 0 )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }

   // because the Config wants an "decoded" value, but the args is "encoded"
   ev_VMBitMap& map = ev_MemDescBitMaps[ idTo ];

   // No bitmap, what to do here???????, ERROR0002 Invalid parameter
   if( !the_from.Valid() )
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid bitmap.",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }

   const utl_ObjHdr& fr = utl_ObjectAccessor::instance().GetHdr(( const Object& )the_from );
   BaseSymbol*      fpt = utl_ObjectAccessor::instance().GetSymbol( fr );

   // No bitmap, what to do here???????, ERROR0002 Invalid parameter
   if( fpt == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No bitmap.",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }

   bm = ( const EV_BitMapContainer* )fpt;
   int idFr = bm->MemoryId();

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( idFr < 0 )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Memory id.",
                       NULL, __FILE__, __LINE__ ); 
      return;
   }

   if( idTo == idFr ) return; // hey, same bitmap, nothing to do here.
   ev_VMBitMap& mfr = ev_MemDescBitMaps[ idFr ];

   //bool success = true;
   for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
      /*if( !*/map.AccumulateFails( ( *it ) - 1, mfr )/*) success = false*/;
}

//------------------------------------------------------------------------------
bool BitMap::SaveToCache( const StringS& the_fileName ) const
{ UTL_TRACE_OBJECTS_CONST();
   StringS path;
   {
      SharedMemory::lock shmLock;
      path = GetAIODefaultPath();
   }

   return SaveToCache( the_fileName, path );
}

//------------------------------------------------------------------------------
bool BitMap::SaveToCache( const StringS& the_fileName,
                          const StringS& the_path ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "BitMap::SaveToCache( const StringS&, const StringS& ) const" );
   // No filename, what to do here???????, ERROR0002 Invalid parameter
   if( the_fileName.Length() <= 0 )
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Filename is empty.",
                       NULL, __FILE__, __LINE__ ); 
      return false;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                       NULL, __FILE__, __LINE__ ); 
      return false;
   }

   EV_BitMapContainer* bm = ( EV_BitMapContainer* )ptr;
   return bm->SaveToCache( the_fileName, the_path );
}

//------------------------------------------------------------------------------
bool BitMap::LoadFromCache( const StringS& the_fileName )
{ UTL_TRACE_OBJECTS_NONCONST();
   StringS path;
   {
      SharedMemory::lock shmLock;
      path = GetAIODefaultPath();
   }

   return LoadFromCache( the_fileName, path );
}

//------------------------------------------------------------------------------
bool BitMap::LoadFromCache( const StringS& the_fileName,
                            const StringS& the_path )
{ UTL_TRACE_OBJECTS_NONCONST();
   UTL_ErrorTrace trace( "BitMap::LoadFromCache( const StringS&, const StringS& ) const" );
   // No filename, what to do here???????, ERROR0002 Invalid parameter
   if( the_fileName.Length() <= 0 )
   {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Filename is empty.",
                       NULL, __FILE__, __LINE__ ); 
      return false;
   }

   const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
   BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

   // invalid object, what to do here???????, ERROR0010 Invalid Object
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                       NULL, __FILE__, __LINE__ ); 
      return false;
   }

   EV_BitMapContainer* bm = ( EV_BitMapContainer* )ptr;
   return bm->LoadFromCache( the_fileName, the_path );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
BitMap CreateBitMap( void )
{
   return Object::Create( NULL, OBJ_BITMAP );
}

//------------------------------------------------------------------------------
BitMap CreateBitMap( const StringS& the_name )
{
   return Object::Create(( const char* )the_name, OBJ_BITMAP );
}

//------------------------------------------------------------------------------
BitMap CreateBitMap( const char* the_name )
{
   return Object::Create( the_name, OBJ_BITMAP );
}

} // End of UTL namespace
//==============================================================================

