////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  Bin.cpp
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

   Bin::Bin()
      : Object( OBJ_BIN, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_BIN );
   }

   //--------------------------------------------------------------------------
   Bin::Bin( const Object& the_ot )
      : Object( OBJ_BIN, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_BIN );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Bin * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Bin::Bin( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_BIN
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_BIN;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_BIN,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   Bin::Bin( const Bin& the_ot )
      : Object( OBJ_BIN, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_BIN );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Bin::Bin( const Bin& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_BIN
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_BIN;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_BIN,
                                                              the_ot );
   }

    //--------------------------------------------------------------------------
    Bin::Bin(const MagicVar & ot)
        : Object(OBJ_BIN,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_BIN );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Bin *)&ot) -> HD);
        hd.EO.MType = ohd.EO.MType;
        hd.EO.PtrIndex = ohd.EO.PtrIndex;
        hd.EO.TypeUL = false;
    }

   //--------------------------------------------------------------------------
   Bin::Bin( const StringS& the_name )
      : Object( OBJ_BIN, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_BIN );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   Bin::Bin( const char* the_name )
      : Object( OBJ_BIN, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_BIN );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   Bin::~Bin()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   Bin& Bin::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Bin * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Bin::operator=( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The object is local.",
                          NULL, __FILE__, __LINE__ );
         return( *this );
      }

      const bool isBasic = hd.EO.IsBasic;
      const bool typeUL  = hd.EO.TypeUL;

      // Clear the BaseSymbol pointer
      // If the assignment fails, the object should be UTL_VOID
      hd.EO.PtrIndex = 0;

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_BIN,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_BIN;
      return( *this );
   }

   //--------------------------------------------------------------------------
   Bin& Bin::operator=( const Bin& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Bin::operator=( const Bin& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The object is local.",
                          NULL, __FILE__, __LINE__ );
         return( *this );
      }

      const bool isBasic = hd.EO.IsBasic;
      const bool typeUL  = hd.EO.TypeUL;

      // Clear the BaseSymbol pointer
      // If the assignment fails, the object should be UTL_VOID
      hd.EO.PtrIndex = 0;

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_BIN,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_BIN;
      return( *this );
   }

   //--------------------------------------------------------------------------
   Bin Bin::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Bin )Object::Find(( const char* )the_name, OBJ_BIN ));
   }

   //--------------------------------------------------------------------------
   Bin Bin::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Bin )Object::Find( the_name, OBJ_BIN ));
   }

   //--------------------------------------------------------------------------
   int Bin::GetBinNumber( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ErrorTrace trace( "Bin::GetBinNumber()" );
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return -1;
      }

      const EVO_Bin* obj = ( const EVO_Bin* )ptr;
      int hw = obj->GetHWBin();
      return obj->GetHWBin();
   }

   //--------------------------------------------------------------------------
   void Bin::SetBinNumber( int the_number )
   { UTL_TRACE_OBJECTS_NONCONST();
      char temp_str[100] = "";
      sprintf( temp_str, "Bin::SetBinNumber( %d )", the_number );
      UTL_ErrorTrace trace( temp_str );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      // ERR0002, Invalid parameter, number: >= 0
      if( the_number < -1 )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter", NULL,
                          __FILE__, __LINE__ );
         return;
      }
  
      EVO_Bin* obj = ( EVO_Bin* )ptr;
      obj->PutHWBin( the_number );
   }

   //--------------------------------------------------------------------------
   BinStatusS Bin::GetBinStatus( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ErrorTrace trace( "Bin::GetBinStatus()" );
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return FAIL_BIN;
      }

      const EVO_Bin* obj = ( const EVO_Bin* )ptr;
      evb_bin_type bin_type = obj->GetBinType();
      switch( bin_type )
      {
         case EVB_PASS:
            return PASS_BIN;
         case EVB_FAIL:
            return FAIL_BIN;
         default:
            break;
      }
      return FAIL_BIN;
   }

   //--------------------------------------------------------------------------
   void Bin::SetBinStatus( const BinStatusS& the_stat )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         char temp_str[100] = "";
         sprintf( temp_str, "Bin::SetBinStatus( %s )", 
                  the_stat == FAIL_BIN ? "FAIL_BIN" : "PASS_BIN" );
         UTL_ErrorTrace trace( temp_str );
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      EVO_Bin* obj = ( EVO_Bin* )ptr;
      if( the_stat == PASS_BIN )
         obj->SetBinType( EVB_PASS );
      else obj->SetBinType( EVB_FAIL );
   }

   //--------------------------------------------------------------------------
   int Bin::GetMaxCount( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ErrorTrace trace( "Bin::GetMaxCount()" );
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return -1;
      }

      const EVO_Bin* obj = ( const EVO_Bin* )ptr;
      return obj->GetMaxCount();
   }

   //--------------------------------------------------------------------------
   void Bin::SetMaxCount( int the_count )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ErrorTrace trace( "Bin::SetMaxCount()" );
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      EVO_Bin* obj = ( EVO_Bin* )ptr;
      obj->PutMaxCount( the_count );
   }

   //--------------------------------------------------------------------------
   int Bin::GetSoftBinNumber( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ErrorTrace trace( "Bin::GetSoftBinNumber()" );
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return -1;
      }

      const EVO_Bin* obj = ( const EVO_Bin* )ptr;
      return obj->GetSoftBinNumber();
   }

   //--------------------------------------------------------------------------
   void Bin::SetSoftBinNumber( int the_number )
   { UTL_TRACE_OBJECTS_NONCONST();
      char temp_str[100] = "";
      sprintf( temp_str, "Bin::SetBinNumber( %d )", the_number );
      UTL_ErrorTrace trace( temp_str );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      if( the_number < -1 )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      EVO_Bin* obj = ( EVO_Bin* )ptr;
      obj->PutSoftBinNumber( the_number );
   }

   //--------------------------------------------------------------------------
   int Bin::GetTotalCount( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      const EVO_Bin* obj = ( const EVO_Bin* )ptr;
      int count = 0;
      for( SiteIter it = LoadedSites.Begin(); !it.End(); ++it )
         count += obj->GetPerSiteCount( *it );
      return count;
   }

   //--------------------------------------------------------------------------
   IntM Bin::GetBinCount( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      const EVO_Bin* obj = ( const EVO_Bin* )ptr;
      IntM count;
      for( SiteIter it = LoadedSites.Begin(); !it.End(); ++it )
         count[*it] = obj->GetPerSiteCount( *it );
      return count;
   }

   //--------------------------------------------------------------------------
   void Bin::Execute(const Sites & sites)
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ErrorTrace trace( "Bin::Execute()" );
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      EVO_Bin* obj = ( EVO_Bin* )ptr;

      ev_SiteInfo evSites;
      for (SiteIter s1 = sites.Begin(); !s1.End(); ++s1)
          evSites.AddSite(ev_SiteNumber(*s1));
      obj->ExecuteSites(evSites);
   }

} // namespace UTL
//==============================================================================
