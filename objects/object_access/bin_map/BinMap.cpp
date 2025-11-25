////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  BinMap.cpp
// Created: Monday January 28, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/28       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <Bin.hxx>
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

   BinMap::BinMap()
      : Object( OBJ_BINMAP, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_BINMAP );
   }

   //--------------------------------------------------------------------------
   BinMap::BinMap( const Object& the_ot )
      : Object( OBJ_BINMAP, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_BINMAP );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( BinMap * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "BinMap::BinMap( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_BINMAP
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_BINMAP;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_BINMAP,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   BinMap::BinMap( const BinMap& the_ot )
      : Object( OBJ_BINMAP, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_BINMAP );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "BinMap::BinMap( const BinMap& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_BINMAP
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_BINMAP;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_BINMAP,
                                                              the_ot );
   }

    //--------------------------------------------------------------------------
    BinMap::BinMap(const MagicVar & ot)
        : Object(OBJ_BINMAP,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_BINMAP );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const BinMap *)&ot) -> HD);
        hd.EO.MType = ohd.EO.MType;
        hd.EO.PtrIndex = ohd.EO.PtrIndex;
        hd.EO.TypeUL = false;
    }

   //--------------------------------------------------------------------------
   BinMap::BinMap( const StringS& the_name )
      : Object( OBJ_BINMAP, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_BINMAP );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   BinMap::BinMap( const char* the_name )
      : Object( OBJ_BINMAP, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_BINMAP );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   BinMap::~BinMap()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   BinMap& BinMap::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( BinMap * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "BinMap::operator=( const Object& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_BINMAP,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_BINMAP;
      return( *this );
   }

   //--------------------------------------------------------------------------
   BinMap& BinMap::operator=( const BinMap& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "BinMap::operator=( const BinMap& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_BINMAP,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_BINMAP;
      return( *this );
   }

   //--------------------------------------------------------------------------
   BinMap BinMap::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( BinMap )Object::Find(( const char* )the_name, OBJ_BINMAP ));
   }

   //--------------------------------------------------------------------------
   BinMap BinMap::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( BinMap )Object::Find( the_name, OBJ_BINMAP ));
   }

   //--------------------------------------------------------------------------
   int BinMap::GetBinNumber( const Bin& the_bin ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "BinMap::GetBinNumber( const Bin& )" );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return -1;
      }

      if( !the_bin.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Bin", NULL,
                          __FILE__, __LINE__ );
         return -1;
      }

      const utl_ObjHdr& bin_hd  = utl_ObjectAccessor::instance().GetHdr(( const Object& )the_bin );
      BaseSymbol*       bin_ptr = utl_ObjectAccessor::instance().GetSymbol( bin_hd );
      if( bin_ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Bin", NULL,
                          __FILE__, __LINE__ );
         return -1;
      }
      const EVO_Bin*    bin_obj = ( const EVO_Bin*    )bin_ptr;
      const EVO_BinMap* obj     = ( const EVO_BinMap* )ptr;
      return obj->GetHWBin( *bin_obj );
   }

   //--------------------------------------------------------------------------
   void BinMap::SetBinNumber( const Bin& the_bin, int the_number )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "BinMap::SetBinNumber( const Bin&, int )" );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }
      if( !the_bin.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Bin", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      const utl_ObjHdr& bin_hd  = utl_ObjectAccessor::instance().GetHdr(( const Object& )the_bin );
      BaseSymbol*       bin_ptr = utl_ObjectAccessor::instance().GetSymbol( bin_hd );
      if( bin_ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Bin", NULL,
                          __FILE__, __LINE__ );
         return;
      }
      const EVO_Bin* bin_obj = ( const EVO_Bin* )bin_ptr;
      EVO_BinMap*    obj     = ( EVO_BinMap*    )ptr;
      obj->AddHWBin( *bin_obj, the_number );
   }

   //--------------------------------------------------------------------------
   void BinMap::RemoveBinNumber( const Bin& the_bin )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "BinMap::RemoveBinNumber( const Bin& )" );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }
      if( !the_bin.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Bin", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      const utl_ObjHdr& bin_hd  = utl_ObjectAccessor::instance().GetHdr(( const Object& )the_bin );
      BaseSymbol*       bin_ptr = utl_ObjectAccessor::instance().GetSymbol( bin_hd );
      if( bin_ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Bin", NULL,
                          __FILE__, __LINE__ );
         return;
      }
      const EVO_Bin* bin_obj = ( const EVO_Bin* )bin_ptr;
      EVO_BinMap*    obj     = ( EVO_BinMap*    )ptr;
      obj->RemoveHWBin( *bin_obj );
   }

   //--------------------------------------------------------------------------
   int BinMap::GetNumberOfBins( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ErrorTrace trace( "BinMap::GetNumberOfBins()" );
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      int total_hw_bin = 0;
      const EVO_BinMap* obj = ( const EVO_BinMap* )ptr;
      int num = obj->GetNumBins();
      for( int ii = 0; ii < num; ii++ )
      {
         EVO_Bin* bin = obj->GetBin( ii );
         if( bin )
         {
            int hw_bin = obj->GetHWBin( *bin );
            if( hw_bin > -1 )
               ++total_hw_bin;
         }
      }
      return total_hw_bin;
   }

   //--------------------------------------------------------------------------
   Bin BinMap::GetBin( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      UTL_ErrorTrace trace( "BinMap::GetBin( int )" );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      const EVO_BinMap* obj = ( const EVO_BinMap* )ptr;
      int num = GetNumberOfBins();
      if(( the_index < 0 ) || ( num <= the_index ))
      {  // ERR0002, Invalid parameter, index: 0 - BinMap::GetNumberOfBins()
         char temp[256];
         sprintf( temp, "Invalid Parameter: index, %d, is out of range "
                  "(0 - %d)", the_index, num );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Bin* bin = obj->GetBin( the_index );
      if( bin == NULL )
         return UTL_VOID;

      const char* name = bin->GetName();
      return( Bin( name ));
   }

} // namespace UTL
//==============================================================================
