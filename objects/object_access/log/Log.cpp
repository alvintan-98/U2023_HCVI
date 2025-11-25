////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  Log.cpp
// Created: Tuesday January 22, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/22       Initial implementation, rajanee_UTL_117790
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <Log.hxx>
#include <UTLErrorHandler.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <dev/PinSupport.h>

//------------------------------------------------------------------------------
struct EVS_BASIC_SV_TYPE {
      evs_basic_type my_evs;
      SV_TYPE        my_sv;
} evsBasicToSVType[] = { { EVS_TYPE_FIRST,       SV_TYPE_NONE },
                         { EVS_TYPE_NONE,        SV_TYPE_NONE },
                         { EVS_TYPE_COLOR_INDEX, SV_TYPE_NONE },
                         { EVS_TYPE_COMPOSITE,   SV_TYPE_NONE },

                         { EVS_TYPE_EXPR,        SV_FLOAT },

                         { EVS_TYPE_STRING,      SV_STRING },

                         { EVS_TYPE_PIN,         SV_PIN },
                         { EVS_TYPE_INT,         SV_INT },
                         { EVS_TYPE_UINT,        SV_UINT },
                         { EVS_TYPE_RESULT,      SV_BOOL },

                         { EVS_TYPE_NONE,        SV_OBJECT },
                         { EVS_TYPE_NONE,        SV_ENUM },

                         { EVS_TYPE_LAST,        SV_TYPE_NONE } };

// UTL namespace
namespace UTL
{
   // CONSTANT DECLARATION ********************************************************


   // GLOBAL VARIABLE DECLARATION *************************************************
   static LogColumnInfo EMPTY = {0};

   //------------------------------------------------------------------------------
   Log::Log()
      : Object( OBJ_LOG, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_LOG );
   }

   //------------------------------------------------------------------------------
   Log::Log( const Object& the_ot )
      : Object( OBJ_LOG, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_LOG );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Log * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Log::Log( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL,
                          __FILE__, __LINE__ );
         return;
      }


      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_LOG
      // CheckHandle will make sure the type matches when the lookup is finally completed
      hd.EO.Type   = OBJ_LOG;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_LOG, the_ot );
   }

   //------------------------------------------------------------------------------
   Log::Log( const Log& the_ot )
      : Object( OBJ_LOG, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_LOG );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Log::Log( const Log& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL,
                          __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_LOG
      // CheckHandle will make sure the type matches when the lookup is finally completed
      hd.EO.Type   = OBJ_LOG;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_LOG, the_ot );
   }

    //--------------------------------------------------------------------------
    Log::Log(const MagicVar & ot)
        : Object(OBJ_LOG,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_LOG );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Log *)&ot) -> HD);
        HD = utl_ObjHdr::DerivedGetEO( OBJ_LOG );
        hd.EO.MType  = ohd.EO.MType;
        hd.EO.TypeUL = false;
    }

   //------------------------------------------------------------------------------
   Log::Log( const StringS& the_name )
      : Object( OBJ_LOG, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_LOG );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //------------------------------------------------------------------------------
   Log::Log( const char* the_name )
      : Object( OBJ_LOG, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_LOG );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //------------------------------------------------------------------------------
   Log::~Log()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //------------------------------------------------------------------------------
   Log& Log::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Log * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Log::operator=( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: One of the object is local.",
                          NULL,
                          __FILE__, __LINE__ );
         return( *this );
      }

      const bool isBasic = hd.EO.IsBasic;
      const bool typeUL  = hd.EO.TypeUL;

      // Clear the BaseSymbol pointer
      // If the assignment fails, the object should be UTL_VOID
      hd.EO.PtrIndex = 0;

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_LOG, the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_LOG;

      return( *this );
   }

   //------------------------------------------------------------------------------
   Log& Log::operator=( const Log& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "Log::operator=( const Log& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: One of the object is local.",
                          NULL,
                          __FILE__, __LINE__ );
         return( *this );
      }

      const bool isBasic = hd.EO.IsBasic;
      const bool typeUL  = hd.EO.TypeUL;

      // Clear the BaseSymbol pointer
      // If the assignment fails, the object should be UTL_VOID
      hd.EO.PtrIndex = 0;

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_LOG, the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_LOG;

      return( *this );
   }

   //------------------------------------------------------------------------------
   Log Log::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Log )Object::Find(( const char* )the_name, OBJ_LOG ));
   }

   //------------------------------------------------------------------------------
   Log Log::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( Log )Object::Find( the_name, OBJ_LOG ));
   }

   //------------------------------------------------------------------------------
   Log Log::Create( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      return Object::Create( NULL, OBJ_LOG );
   }

   //------------------------------------------------------------------------------
   Log Log::Create( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return Object::Create(( const char* )the_name, OBJ_LOG );
   }

   //------------------------------------------------------------------------------
   Log Log::Create( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return Object::Create( the_name, OBJ_LOG );
   }

   //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   Log CreateLog( void )
   {
      return Object::Create( NULL, OBJ_LOG );
   }

   //------------------------------------------------------------------------------
   Log CreateLog( const StringS& the_name )
   {
      return Object::Create(( const char* )the_name, OBJ_LOG );
   }

   //------------------------------------------------------------------------------
   Log CreateLog( const char* the_name )
   {
      return Object::Create( the_name, OBJ_LOG );
   }

   //---------------------------------------------------------------------------
   StringS Log::GetTitle( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr )
      {
         EVO_Log* obj = ( EVO_Log* )ptr;
         return obj->GetTitle();
      }

      UTL_ErrorTrace trace( "Log::GetTitle()" );
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL,
                       __FILE__, __LINE__ );
      return "";
   }

   //---------------------------------------------------------------------------
   void Log::SetTitle( const char* the_title )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Log::SetTitle( const StringS& )" );
      if( the_title == NULL ) // ERR0002 -- Invalid parameter
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Parameter.", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr )
      {
         EVO_Log* obj = ( EVO_Log* )ptr;
         obj->SetTitle(( char* )( the_title && the_title[0] ? the_title : "" ));
         return;
      }

      // ERR0010 Invalid object
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL,
                       __FILE__, __LINE__ );
   }

   //---------------------------------------------------------------------------
   void Log::SetTitle( const StringS& the_title )
   { UTL_TRACE_OBJECTS_NONCONST();
      SetTitle(( const char* )the_title );
   }

   //---------------------------------------------------------------------------
   int Log::GetNumberOfColumns( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr )
      {
         EVO_Log* obj = ( EVO_Log* )ptr;
         return obj->GetMaxColumnIndex() + 1;
      }

      // Needs to return exception ERR0010 Invalid object
      UTL_ErrorTrace trace( "Log::GetNumberOfColumns()" );
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL,
                       __FILE__, __LINE__ );
      return 0;
   }

   //---------------------------------------------------------------------------
   LogColumnInfo Log::GetColumnInfo( int the_col ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetColumnInfo( int )" );
      if( ptr == NULL ) // ERR0010, Invalid object
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL,
                          __FILE__, __LINE__ );
         return EMPTY;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      obj->SetMultisite();
      int max = obj->GetMaxColumnIndex();

      // ERR0002, Invalid parameter, 0 <= the_col < Log::GetNumberOfColumns()
      if( !(( 0 <= the_col ) && ( the_col <= max )))
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, __LINE__ );
         return EMPTY;
      }

      LogColumnInfo info = {0};
      info.Name  = obj->ColumnTitle( the_col );
      info.Units = obj->ColumnTitle2( the_col );
      info.Siteless = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? true : false;
      info.Type  = SV_TYPE_NONE;

      evs_basic_type type = obj->GetBasicType( the_col );
      bool           found = false;
      for( int ii = 0; ( !found && 
                         ( evsBasicToSVType[ii].my_evs != EVS_TYPE_LAST ));
           ++ii )
         if( type == evsBasicToSVType[ii].my_evs )
         {
            found = true;
            info.Type = evsBasicToSVType[ii].my_sv;
         }

      return info;
   }

   //---------------------------------------------------------------------------
   void Log::SetColumnInfo( int                   the_col,
                            const LogColumnInfo& the_info )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Log::SetColumnInfo( int, const LogColumnInfo& )" );
      if( the_col < 0 ) // ERR0002, Invalid paramater
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL ) // ERR0010, Invalid object
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      obj->SetMultisite();
      int max = obj->GetMaxColumnIndex();
      
      if( the_col > ( max + 1 )) // ERR0002, Invalid parameter
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      if( the_col <= max ) obj->Zap( the_col ); // need to descard all data

      evs_basic_type type = EVS_TYPE_NONE;
      bool           found = false;
      for( int ii = 0; ( !found && 
                         ( evsBasicToSVType[ii].my_evs != EVS_TYPE_LAST ));
           ++ii )
         if( evsBasicToSVType[ii].my_sv == the_info.Type )
         {
            found = true;
            type  = evsBasicToSVType[ii].my_evs;
         }

      obj->DefineColumn( the_col, ( char* )(( const char* )the_info.Name ),
                         ( char* )(( const char* )the_info.Units ), type );
      obj->SetDataHint(EVS_HINT_MULTISITE + the_col, (the_info.Siteless == true) ? 1 : 0);		// default to multisite
   }

   //---------------------------------------------------------------------------
   int Log::GetNumberOfRows( int the_col ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetNumberOfRows( int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return 0;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      int max = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= max ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return 0;
      }

      return obj->GetMaxRowIndex( the_col ) + 1;
   }

   int Log::GetNumberOfRows( SITE the_site, int the_col ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetNumberOfRows( SITE, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return 0;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      if (!((the_site == NO_SITES) || ((the_site >= SITE_1) && (the_site < MAX_SUPPORTED_SITES)))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site Parameter.", NULL, __FILE__, __LINE__ );
         return 0;
      }
      int max = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= max ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return 0;
      }
      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if ((the_site != NO_SITES) && (multisite == false)) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site for Value Parameter.", NULL, __FILE__, __LINE__ );
         return 0;
      }

      ev_SiteNumber site = (the_site == NO_SITES) ? ev_NoSite : ev_SiteNumber(the_site);
      return obj->GetMaxRowIndex( the_col, site ) + 1;
   }

   //---------------------------------------------------------------------------
   BasicVar Log::GetValue( int the_col, int the_row ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      BasicVar value;
      UTL_ErrorTrace trace( "Log::GetValue( int, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return value;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int row = obj->GetMaxRowIndex( the_col );
      if( !(( 0 <= the_row ) && ( the_row <= row ))) {
         return UTL_VOID;
      }

      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      switch( obj->GetBasicType( the_col )) {
         case EVS_TYPE_EXPR:
         {
            if (multisite) {
               FloatM temp;
               bool found = false;
               for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it ) {
                  double val = obj->GetFloatValue( the_col, the_row, *it );
                  if (val != TR_NO_FLOAT) {
                     temp[*it] = val;
                     found = true;
                  }
                  else
                     temp[*it] = UTL_VOID;
               }
               if (found)
                  value = temp;
               else
                  value = UTL_VOID;
            }
            else {
               FloatS temp = UTL_VOID;
               double val = obj->GetFloatValue( the_col, the_row);
               if (val != TR_NO_FLOAT)
                  temp = val;
               value = temp;
            }
            break;
         }

         case EVS_TYPE_STRING:
         {
            if (multisite) {
               StringM temp;
               bool found = false;
               for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it ) {
                  const char *val = obj->GetString( the_col, the_row, *it );
                  if (val != NULL) {
                     temp[*it] = val;
                     found = true;
                  }
                  else
                     temp[*it] = UTL_VOID;
               }
               if (found)
                  value = temp;
               else
                  value = UTL_VOID;
            }
            else {
               StringS temp = UTL_VOID;
               const char *val = obj->GetString( the_col, the_row );
               if (val != NULL)
                  temp = val;
               value = temp;
            }
            break;
         }

         case EVS_TYPE_PIN:
         {
            value = UTL_GetPinMLFromPgid( obj->GetIntValue( the_col, the_row ));
            break;
         }

         case EVS_TYPE_INT:
         {
            if (multisite) {
               IntM temp;
               bool found = false;
               for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it ) {
                  int val = obj->GetIntValue( the_col, the_row, *it );
                  if (val != -1) {		// HELP - this should be TR_NO_INT
                     temp[*it] = val;
                     found = true;
                  }
                  else
                     temp[*it] = UTL_VOID;
               }
               if (found)
                  value = temp;
               else
                  value = UTL_VOID;
            }
            else {
               IntS temp = UTL_VOID;
               int val = obj->GetIntValue( the_col, the_row );
               if (val != -1)			// HELP - this should be TR_NO_INT
                  temp = val;
               value = temp;
            }
            break;
         }

         case EVS_TYPE_UINT:
         {
            if (multisite) {
               UnsignedM temp;
               bool found = false;
               for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it ) {
                  unsigned val = obj->GetUIntValue( the_col, the_row, *it );
                  if (val != 0xFFFFFFFF) {	// HELP - what should this be?
                     temp[*it] = val;
                     found = true;
                  }
                  else
                     temp[*it] = UTL_VOID;
               }
               if (found)
                  value = temp;
               else
                  value = UTL_VOID;
            }
            else {
               UnsignedS temp = UTL_VOID;
               unsigned val = obj->GetUIntValue( the_col, the_row );
               if (val != 0xFFFFFFFF)		// HELP - what should this be?
                  temp = val;
               value = temp;
            }
            break;
         }

         case EVS_TYPE_RESULT:
         {
            if (multisite) {
               BoolM temp;
               bool found = false;
               for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it ) {
                  int val = obj->GetIntValue( the_col, the_row, *it );
                  if ((val >= false) && (val <= true)) {
                     temp[*it] = bool(val);
                     found = true;
                  }
                  else
                     temp[*it] = UTL_VOID;
               }
               if (found)
                  value = temp;
               else
                  value = UTL_VOID;
            }
            else {
               BoolS temp = UTL_VOID;
               double val = obj->GetIntValue( the_col, the_row );
               if ((val >= false) && (val <= true))
                  temp = bool(val);
               value = temp;
            }
            break;
         }
         default: break;
      };

      return value;
   }

   //---------------------------------------------------------------------------
   FloatM Log::GetFloatValue( int the_col, int the_row ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetFloatValue( int, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int row = obj->GetMaxRowIndex( the_col );
      if( !(( 0 <= the_row ) && ( the_row <= row ))) {
         return UTL_VOID;
      }
      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if (multisite) {
         FloatM temp;
         bool found = false;
         for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it ) {
            double val = obj->GetFloatValue( the_col, the_row, *it );
            if (val != TR_NO_FLOAT) {
               temp[*it] = val;
               found = true;
            }
            else
               temp[*it] = UTL_VOID;
         }
         if (found)
             return temp;
         return UTL_VOID;
      }
      else {
         FloatM temp = UTL_VOID;
         double val = obj->GetFloatValue( the_col, the_row );
         if (val != TR_NO_FLOAT)
            temp = val;
         return temp;
      }
   }

   FloatS   Log::GetFloatValue( SITE the_site, int the_col, int the_row ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetFloatValue( SITE, int, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      if (!((the_site == NO_SITES) || ((the_site >= SITE_1) && (the_site < MAX_SUPPORTED_SITES)))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int row = obj->GetMaxRowIndex( the_col );
      if( !(( 0 <= the_row ) && ( the_row <= row ))) {
         return UTL_VOID;
      }
      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if (the_site == NO_SITES) {
         if (multisite) {
             UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site for Value Parameter.", NULL, __FILE__, __LINE__ );
             return UTL_VOID;
         }
      }
      else if (multisite == false) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site for Value Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      FloatS value(UTL_VOID);
      double val = (the_site == NO_SITES) ?  obj->GetFloatValue(the_col, the_row) : obj->GetFloatValue(the_col, the_row, ev_SiteNumber(the_site));
      if (val != TR_NO_FLOAT)
         value = val;
      return value;
   }

   //---------------------------------------------------------------------------
   IntM Log::GetIntValue( int the_col, int the_row ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetIntValue( int, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int row = obj->GetMaxRowIndex( the_col );
      if( !(( 0 <= the_row ) && ( the_row <= row ))) {
         return UTL_VOID;
      }

      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if (multisite) {
         IntM temp;
         bool found = false;
         for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it ) {
            int val = obj->GetIntValue( the_col, the_row, *it );
            if (val != -1) {		// HELP - this should be TR_NO_INT but EVO_Log is confused
               temp[*it] = val;
               found = true;
            }
            else
               temp[*it] = UTL_VOID;
         }
         if (found)
             return temp;
         return UTL_VOID;
      }
      else {
         IntM temp = UTL_VOID;
         int val = obj->GetIntValue( the_col, the_row );
         if (val != -1)			// HELP - this should be TR_NO_INT but EVO_Log is confused
            temp = val;
         return temp;
      }
   }

   IntS     Log::GetIntValue( SITE the_site, int the_col, int the_row ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetIntValue( SITE, int, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      if (!((the_site == NO_SITES) || ((the_site >= SITE_1) && (the_site < MAX_SUPPORTED_SITES)))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int row = obj->GetMaxRowIndex( the_col );
      if( !(( 0 <= the_row ) && ( the_row <= row ))) {
         return UTL_VOID;
      }

      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if (the_site == NO_SITES) {
         if (multisite) {
             UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site for Value Parameter.", NULL, __FILE__, __LINE__ );
             return UTL_VOID;
         }
      }
      else if (multisite == false) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site for Value Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      IntS value(UTL_VOID);
      int val = (the_site == NO_SITES) ?  obj->GetIntValue(the_col, the_row) : obj->GetIntValue(the_col, the_row, ev_SiteNumber(the_site));
      if (val != -1)		// HELP - this should be TR_NO_INT but EVO_Log is confused
         value = val;
      return value;
   }

   //---------------------------------------------------------------------------
   UnsignedM Log::GetUnsignedValue( int the_col, int the_row ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetUnsignedValue( int, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int row = obj->GetMaxRowIndex( the_col );
      if( !(( 0 <= the_row ) && ( the_row <= row ))) {
         return UTL_VOID;
      }

      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if (multisite) {
         UnsignedM temp;
         bool found = false;
         for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it ) {
            unsigned int val = obj->GetUIntValue( the_col, the_row, *it );
            if (val != 0xFFFFFFFF) {			// HELP
               temp[*it] = val;
               found = true;
            }
            else
               temp[*it] = UTL_VOID;
         }
         if (found)
             return temp;
         return UTL_VOID;
      }
      else {
         UnsignedM temp = UTL_VOID;
         unsigned int val = obj->GetUIntValue( the_col, the_row );
         if (val != 0xFFFFFFFF)				// HELP
            temp = val;
         return temp;
      }
   }

   UnsignedS     Log::GetUnsignedValue( SITE the_site, int the_col, int the_row ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetUnsignedValue( SITE, int, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      if (!((the_site == NO_SITES) || ((the_site >= SITE_1) && (the_site < MAX_SUPPORTED_SITES)))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int row = obj->GetMaxRowIndex( the_col );
      if( !(( 0 <= the_row ) && ( the_row <= row ))) {
         return UTL_VOID;
      }
      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if (the_site == NO_SITES) {
         if (multisite) {
             UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site for Value Parameter.", NULL, __FILE__, __LINE__ );
             return UTL_VOID;
         }
      }
      else if (multisite == false) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site for Value Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      UnsignedS value(UTL_VOID);
       unsigned int val = (the_site == NO_SITES) ?  obj->GetUIntValue(the_col, the_row) : obj->GetUIntValue(the_col, the_row, ev_SiteNumber(the_site));
      if (val != 0xFFFFFFFF)			// HELP
         value = val;
      return value;
   }

   //---------------------------------------------------------------------------
   BoolM Log::GetBoolValue( int the_col, int the_row ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetBoolValue( int, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }


      EVO_Log* obj = ( EVO_Log* )ptr;
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int row = obj->GetMaxRowIndex( the_col );
      if( !(( 0 <= the_row ) && ( the_row <= row ))) {
         return UTL_VOID;
      }

      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if (multisite) {
         BoolM temp;
         bool found = false;
         for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it ) {
            int val = obj->GetIntValue( the_col, the_row, *it );
            if ((val >= false) && (val <= true)) {
               temp[*it] = val;
               found = true;
            }
            else
               temp[*it] = UTL_VOID;
         }
         if (found)
             return temp;
         return UTL_VOID;
      }
      else {
         BoolM temp = UTL_VOID;
         int val = obj->GetIntValue( the_col, the_row );
         if ((val >= false) && (val <= true))
            temp = val;
         return temp;
      }
   }

   BoolS    Log::GetBoolValue( SITE the_site, int the_col, int the_row ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetBoolValue( SITE, int, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      if (!((the_site == NO_SITES) || ((the_site >= SITE_1) && (the_site < MAX_SUPPORTED_SITES)))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int row = obj->GetMaxRowIndex( the_col );
      if( !(( 0 <= the_row ) && ( the_row <= row ))) {
         return UTL_VOID;
      }

      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if (the_site == NO_SITES) {
         if (multisite) {
             UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site for Value Parameter.", NULL, __FILE__, __LINE__ );
             return UTL_VOID;
         }
      }
      else if (multisite == false) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site for Value Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      BoolS value(UTL_VOID);
      int val = (the_site == NO_SITES) ?  obj->GetIntValue(the_col, the_row) : obj->GetIntValue(the_col, the_row, ev_SiteNumber(the_site));
      if ((val >= false) && (val <= true))
         value = bool(val);
      return value;
   }

   //---------------------------------------------------------------------------
   PinML Log::GetPinValue( int the_col, int the_row ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetPinValue( int, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int row = obj->GetMaxRowIndex( the_col );
      if( !(( 0 <= the_row ) && ( the_row <= row ))) {
         return UTL_VOID;
      }

      // When it is a pin, there is no site associated with.
      int pin = obj->GetIntValue( the_col, the_row );
      return UTL_GetPinMLFromPgid( pin );
   }

   //---------------------------------------------------------------------------
   StringM Log::GetStringValue( int the_col, int the_row ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetStringValue( int, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int row = obj->GetMaxRowIndex( the_col );
      if( !(( 0 <= the_row ) && ( the_row <= row ))) {
         return UTL_VOID;
      }

      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if (multisite) {
         StringM temp;
         bool found = false;
         for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it ) {
            const char *val = obj->GetString( the_col, the_row, *it );
            if (val != NULL) {
               temp[*it] = val;
               found = true;
            }
            else
               temp[*it] = UTL_VOID;
         }
         if (found)
             return temp;
         return UTL_VOID;
      }
      else {
         StringM temp = UTL_VOID;
         const char *val = obj->GetString( the_col, the_row );
         if (val != NULL)
            temp = val;
         return temp;
      }
   }

   StringS  Log::GetStringValue( SITE the_site, int the_col, int the_row ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::GetStringValue( SITE, int, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      if (!((the_site == NO_SITES) || ((the_site >= SITE_1) && (the_site < MAX_SUPPORTED_SITES)))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      int row = obj->GetMaxRowIndex( the_col );
      if( !(( 0 <= the_row ) && ( the_row <= row ))) {
         return UTL_VOID;
      }

      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if (the_site == NO_SITES) {
         if (multisite) {
             UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site for Value Parameter.", NULL, __FILE__, __LINE__ );
             return UTL_VOID;
         }
      }
      else if (multisite == false) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site for Value Parameter.", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }

      StringS value(UTL_VOID);
      const char *val = (the_site == NO_SITES) ?  obj->GetString(the_col, the_row) : obj->GetString(the_col, the_row, ev_SiteNumber(the_site));
      if (val != NULL)
         value = val;
      return value;
   }

   //---------------------------------------------------------------------------

   void Log::SetValue( int the_col, int the_row, const BasicVar& the_value )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::SetValue( int, int, const BasicVar& )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return;
      }
      if( the_row < 0) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Row Parameter.", NULL, __FILE__, __LINE__ );
         return;
      }
      if( !the_value.Valid() ) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Value Parameter.", NULL, __FILE__, __LINE__ );
         return;
      }
      SV_TYPE the_type = the_value.GetType();
      SV_CONFIG the_config = the_value.GetConfig();
      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if ((multisite) && (the_type != SV_PIN) && (the_config != SV_SCALAR_M)) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Config for Value Parameter.", NULL, __FILE__, __LINE__ );
         return;
      }
      else if ((multisite == false) && (the_config != SV_SCALAR_S)) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Config for Value Parameter.", NULL, __FILE__, __LINE__ );
         return;
      }

      switch( the_type )
      {
         case SV_FLOAT:
         {
            if (the_config == SV_SCALAR_M) {
               const FloatM value = the_value.GetFloatM();
               for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
                  obj->SetValue( the_col, the_row, value[*it], ev_SiteNumber(*it) );
             }
             else {
               const FloatS value = the_value.GetFloatS();
               obj->SetValue (the_col, the_row, (double)value);
             }
            break;
         }

         case SV_STRING:
         {
            if (the_config == SV_SCALAR_M) {
               const StringM value = the_value.GetStringM();
               for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
                  obj->SetValue( the_col, the_row, ( char* )(( const char* )value[*it] ), ev_SiteNumber(*it));
             }
             else {
               const StringS value = the_value.GetStringS();
               obj->SetValue (the_col, the_row, ( char*) ((const char *)value));
             }
            break;
         }

         case SV_PIN:
         {
            const PinML value = the_value.GetPinML();
            int pgid = (value.Valid()) ? UTL_GetPgidFromPinML(value) : -1;
            obj->SetValue(the_col, the_row, pgid);
            break;
         }

         case SV_BOOL:
         {
            if (the_config == SV_SCALAR_M) {
               const BoolM value = the_value.GetBoolM();
               for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
                  obj->SetValue( the_col, the_row, (bool)value[*it], ev_SiteNumber(*it) );
             }
             else {
               const BoolS value = the_value.GetBoolS();
               obj->SetValue (the_col, the_row, (bool)value);
             }
            break;
         }

         case SV_INT:
         {
            if (the_config == SV_SCALAR_M) {
               const IntM value = the_value.GetIntM();
               for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
                  obj->SetValue( the_col, the_row, value[*it], ev_SiteNumber(*it) );
             }
             else {
               const IntS value = the_value.GetIntS();
               obj->SetValue (the_col, the_row, (int)value);
             }
            break;
         }

         case SV_UINT:
         {
            if (the_config == SV_SCALAR_M) {
               const UnsignedM value = the_value.GetUnsignedM();
               for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it ) {
                  unsigned int uval = value[*it];
                  obj->SetValue( the_col, the_row, *((int *)&uval), ev_SiteNumber(*it) );
               }
             }
             else {
               const UnsignedS value = the_value.GetUnsignedS();
               unsigned int uval = value;
               obj->SetValue(the_col, the_row, *((int *)&uval));
             }
            break;
         }
         default:
         {
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Unsupported Type for Value Parameter.", NULL, __FILE__, __LINE__ );
            break;
         }
      }
   }

   void Log::SetValue( SITE the_site, int the_col, int the_row, const BasicVar& the_value )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      UTL_ErrorTrace trace( "Log::SetValue( SITE, int, int, const BasicVar& )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return;
      }
      EVO_Log* obj = ( EVO_Log* )ptr;

      if (!((the_site == NO_SITES) || ((the_site >= SITE_1) && (the_site < MAX_SUPPORTED_SITES)))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site Parameter.", NULL, __FILE__, __LINE__ );
         return;
      }
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Index Parameter.", NULL, __FILE__, __LINE__ );
         return;
      }
      if( the_row < 0) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Row  Index Parameter.", NULL, __FILE__, __LINE__ );
         return;
      }
      if( !the_value.Valid() ) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Value Parameter.", NULL, __FILE__, __LINE__ );
         return;
      }

      SV_TYPE the_type = the_value.GetType();
      SV_CONFIG the_config = the_value.GetConfig();
      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if (the_type != SV_PIN) {
         if (the_site == NO_SITES) {
            if (multisite) {
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site for Value Parameter.", NULL, __FILE__, __LINE__ );
               return;
            }
            else if (the_config != SV_SCALAR_S) {
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Config for Value Parameter.", NULL, __FILE__, __LINE__ );
               return;
            }
         }
         else {
            if (multisite == false) {
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site for Value Parameter.", NULL, __FILE__, __LINE__ );
               return;
            }
            else if ((the_config != SV_SCALAR_M) && (the_config != SV_SCALAR_S)) {
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Config for Value Parameter.", NULL, __FILE__, __LINE__ );
               return;
            }
         }
      }

      switch( the_type )
      {
         case SV_FLOAT:
         {
            if (the_site == NO_SITES) {
		FloatS val = the_value.GetFloatS();
		obj->SetValue(the_col, the_row, (double)val);
            }
            else if (the_config == SV_SCALAR_S) {
		FloatS val = the_value.GetFloatS();
		obj->SetValue(the_col, the_row, (double)val, ev_SiteNumber(the_site));
            }
            else {
		FloatM val = the_value.GetFloatM();
		obj->SetValue(the_col, the_row, (double)val[the_site], ev_SiteNumber(the_site));
            }
            break;
         }

         case SV_STRING:
         {
            if (the_site == NO_SITES) {
		StringS val = the_value.GetStringS();
		obj->SetValue(the_col, the_row, (char *)((const char *)val));
            }
            else if (the_config == SV_SCALAR_S) {
		StringS val = the_value.GetStringS();
		obj->SetValue(the_col, the_row, (char *)((const char *)val), ev_SiteNumber(the_site));
            }
            else {
		StringM val = the_value.GetStringM();
		obj->SetValue(the_col, the_row, (char *)((const char *)val[the_site]), ev_SiteNumber(the_site));
            }
            break;
         }

         case SV_PIN:
         {
            const PinML value = the_value.GetPinML();
            if (the_site == NO_SITES) {
               int pgid = (value.Valid()) ? UTL_GetPgidFromPinML(value) : -1;
               obj->SetValue(the_col, the_row, pgid);
            }
            else {
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Site must be NO_SITES for PinML Parameter.", NULL, __FILE__, __LINE__ );
               return;
            }
            break;
         }

         case SV_BOOL:
         {
            if (the_site == NO_SITES) {
		BoolS val = the_value.GetBoolS();
		obj->SetValue(the_col, the_row, (bool)val);
            }
            else if (the_config == SV_SCALAR_S) {
		BoolS val = the_value.GetBoolS();
		obj->SetValue(the_col, the_row, (bool)val, ev_SiteNumber(the_site));
            }
            else {
		BoolM val = the_value.GetBoolM();
		obj->SetValue(the_col, the_row, (bool)val[the_site], ev_SiteNumber(the_site));
            }
            break;
         }

         case SV_INT:
         {
            if (the_site == NO_SITES) {
		IntS val = the_value.GetIntS();
		obj->SetValue(the_col, the_row, (int)val);
            }
            else if (the_config == SV_SCALAR_S) {
		IntS val = the_value.GetIntS();
		obj->SetValue(the_col, the_row, (int)val, ev_SiteNumber(the_site));
            }
            else {
		IntM val = the_value.GetIntM();
		obj->SetValue(the_col, the_row, (int)val[the_site], ev_SiteNumber(the_site));
            }
            break;
         }

         case SV_UINT:
         {
            if (the_site == NO_SITES) {
		UnsignedS val = the_value.GetUnsignedS();
		unsigned int uval = (unsigned int)val;
		obj->SetValue(the_col, the_row, *((int *)&uval));
            }
            else if (the_config == SV_SCALAR_S) {
		UnsignedS val = the_value.GetUnsignedS();
		unsigned int uval = val;
		obj->SetValue(the_col, the_row, *((int *)&uval), ev_SiteNumber(the_site));
            }
            else {
		UnsignedM val = the_value.GetUnsignedM();
		unsigned int uval = val[the_site];
		obj->SetValue(the_col, the_row, *((int *)&uval), ev_SiteNumber(the_site));
            }
            break;
         }
         default:
         {
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Unsupported Type for Value Parameter.", NULL, __FILE__, __LINE__ );
            break;
         }
      }
   }

   //---------------------------------------------------------------------------
   void Log::Clear( int the_col, int the_row )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      UTL_ErrorTrace trace( "Log::Clear( int, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return;
      }

      EVO_Log* obj = ( EVO_Log* )ptr;
      int col = obj->GetMaxColumnIndex();
      if( !(( -1 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Parameter.", NULL, __FILE__, __LINE__ );
         return;
      }
      int row = obj->GetMaxRowIndex( the_col );
      if( the_row < -1) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Row Parameter.", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      obj->clear( the_col, the_row );
   }

   //---------------------------------------------------------------------------

   int Log::FindRow( int the_col, const BasicVar &the_value, SITE the_site, int the_nth ) const
   { UTL_TRACE_OBJECTS_CONST();
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      UTL_ErrorTrace trace( "Log::FindRow( int, const BasicVar&, SITE, int )" );
      if( ptr == NULL ) {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__, __LINE__ );
         return -1;
      }
      EVO_Log* obj = ( EVO_Log* )ptr;

      if (!((the_site == NO_SITES) || ((the_site >= SITE_1) && (the_site < MAX_SUPPORTED_SITES)))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Site Parameter.", NULL, __FILE__, __LINE__ );
         return -1;
      }
      int col = obj->GetMaxColumnIndex();
      if( !(( 0 <= the_col ) && ( the_col <= col ))) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Index Parameter.", NULL, __FILE__, __LINE__ );
         return -1;
      }
      if( !the_value.Valid() ) {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Value Parameter.", NULL, __FILE__, __LINE__ );
         return -1;
      }

      SV_TYPE the_type = the_value.GetType();
      SV_CONFIG the_config = the_value.GetConfig();
      bool multisite = (obj->GetDataHint(EVS_HINT_MULTISITE + the_col) == 1) ? false : true;
      if (the_type != SV_PIN) {
         if (the_site == NO_SITES) {
	    if (multisite || (the_config != SV_SCALAR_S)) {
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Config for Value Parameter.", NULL, __FILE__, __LINE__ );
               return -1;
            }
         } 
         else if ((multisite == false) || (the_config != SV_SCALAR_M)) {
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Config for Value Parameter.", NULL, __FILE__, __LINE__ );
            return -1;
         }
      }

      switch( the_value.GetType() )
      {
         case SV_FLOAT:
         {
            if (the_site == NO_SITES) {
                FloatS val = the_value.GetFloatS();
		return obj->locateRow(the_col, (double)val, ev_NoSite, the_nth);
            }
            else if (multisite) {
		FloatM val = the_value.GetFloatM();
		return obj->locateRow(the_col, (double)val[the_site], ev_SiteNumber(the_site), the_nth);
            }
            break;
         }

         case SV_STRING:
         {
            if (the_site == NO_SITES) {
		StringS val = the_value.GetStringS();
		return obj->locateRow(the_col, (char *)((const char *)val), ev_NoSite, the_nth);
            }
            else {
		StringM val = the_value.GetStringM();
		return obj->locateRow(the_col, (char *)((const char *)val[the_site]), ev_SiteNumber(the_site), the_nth);
            }
            break;
         }

         case SV_PIN:
         {
            const PinML value = the_value.GetPinML();
            if (the_site == NO_SITES) {
               int pgid = (value.Valid()) ? UTL_GetPgidFromPinML(value) : -1;
               return obj->locateRow(the_col, pgid, ev_NoSite, the_nth);
            }
            else {
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Site must be NO_SITES for PinML Parameter.", NULL, __FILE__, __LINE__ );
               return -1;
            }
            break;
         }

         case SV_BOOL:
         {
            if (the_site == NO_SITES) {
		BoolS val = the_value.GetBoolS();
		return obj->locateRow(the_col, (bool)val, ev_NoSite, the_nth);
            }
            else {
		BoolM val = the_value.GetBoolM();
		return obj->locateRow(the_col, (bool)val[the_site], ev_SiteNumber(the_site), the_nth);
            }
            break;
         }

         case SV_INT:
         {
            if (the_site == NO_SITES) {
		IntS val = the_value.GetIntS();
		return obj->locateRow(the_col, (int)val, ev_NoSite, the_nth);
            }
            else {
		IntM val = the_value.GetIntM();
		return obj->locateRow(the_col, (int)val[the_site], ev_SiteNumber(the_site), the_nth);
            }
            break;
         }

         case SV_UINT:
         {
            if (the_site == NO_SITES) {
		UnsignedS val = the_value.GetUnsignedS();
		unsigned int uval = (unsigned int)val;
		return obj->locateRow(the_col, *((int *)&uval), ev_NoSite, the_nth);
            }
            else {
		UnsignedM val = the_value.GetUnsignedM();
		unsigned int uval = val[the_site];
		return obj->locateRow(the_col, *((int*)&uval), ev_SiteNumber(the_site), the_nth);
            }
            break;
         }
         default:
         {
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Unsupported Type for Value Parameter.", NULL, __FILE__, __LINE__ );
            break;
         }
      }
      return -1;
   }

} // namespace UTL
//==============================================================================
