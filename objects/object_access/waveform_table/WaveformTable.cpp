////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  WaveformTable.cpp
// Created: Wednesday January 23, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/23       Initial implementation, rajanee_UTL_117790
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <TestProg.hxx>
#include <UNO_WaveformTable.h>
#include <UTLErrorHandler.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <dev/PinSupport.h>
#include <BasicVarInterface.h>

// UTL namespace
namespace UTL
{
   // CONSTANT DECLARATION ****************************************************


   // GLOBAL VARIABLE DECLARATION *********************************************
   static WaveformRowInfo EMPTY = WaveformRowInfo();

   // CLASS IMPLEMENTATION ****************************************************

   WaveformTable::WaveformTable()
      : Object( OBJ_WAVEFORMTABLE, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_WAVEFORMTABLE );
   }

   //--------------------------------------------------------------------------
   WaveformTable::WaveformTable( const Object& the_ot )
      : Object( OBJ_WAVEFORMTABLE, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_WAVEFORMTABLE );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( WaveformTable * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "WaveformTable::WaveformTable( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_WAVEFORMTABLE
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_WAVEFORMTABLE;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_WAVEFORMTABLE,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   WaveformTable::WaveformTable( const WaveformTable& the_ot )
      : Object( OBJ_WAVEFORMTABLE, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_WAVEFORMTABLE );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "WaveformTable::WaveformTable( const WaveformTable& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_WAVEFORMTABLE
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_WAVEFORMTABLE;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_WAVEFORMTABLE,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   WaveformTable::WaveformTable(const MagicVar & ot)
      : Object(OBJ_WAVEFORMTABLE,0)
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_WAVEFORMTABLE );

      utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
      const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const WaveformTable *)&ot) -> HD);
      HD = utl_ObjHdr::DerivedGetEO( OBJ_WAVEFORMTABLE );
      hd.EO.MType  = ohd.EO.MType;
      hd.EO.TypeUL = false;
   }

   //--------------------------------------------------------------------------
   WaveformTable::WaveformTable( const StringS& the_name )
      : Object( OBJ_WAVEFORMTABLE, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_WAVEFORMTABLE );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   WaveformTable::WaveformTable( const char* the_name )
      : Object( OBJ_WAVEFORMTABLE, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_WAVEFORMTABLE );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   WaveformTable::~WaveformTable()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   WaveformTable& WaveformTable::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( WaveformTable * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "WaveformTable::operator=( const Object& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_WAVEFORMTABLE,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_WAVEFORMTABLE;
      return( *this );
   }

   //--------------------------------------------------------------------------
   WaveformTable& WaveformTable::operator=( const WaveformTable& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "WaveformTable::operator=( const WaveformTable& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_WAVEFORMTABLE,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_WAVEFORMTABLE;
      return( *this );
   }

   //--------------------------------------------------------------------------
   WaveformTable WaveformTable::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( WaveformTable )Object::Find(( const char* )the_name, OBJ_WAVEFORMTABLE ));
   }

   //--------------------------------------------------------------------------
   WaveformTable WaveformTable::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( WaveformTable )Object::Find( the_name, OBJ_WAVEFORMTABLE ));
   }

   //--------------------------------------------------------------------------
   int WaveformTable::GetIdentifier( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaveformTable::GetIdentifier()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return -1;
      }

      const UNO_WaveformTable* obj = ( const UNO_WaveformTable* )ptr;
      return obj->GetUid();
   }

   //--------------------------------------------------------------------------
   FloatM WaveformTable::GetT0PeriodValue( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaveformTable::GetT0PeriodValue()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      const UNO_WaveformTable* obj = ( const UNO_WaveformTable* )ptr;
      const Expr* ee = obj->GetT0Period().GetCellExpr(UNO_WaveformTable::PeriodInfo::Period, 0);
      FloatM ret;
      bool stt = ExprToBasicVar( *ee, ret, EV_CURTP->GetActiveSites(), NULL );
      return ret;
   }

   //--------------------------------------------------------------------------
   FloatM WaveformTable::GetT0FrequencyValue( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaveformTable::GetT0FrequencyValue()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      const UNO_WaveformTable* obj = ( const UNO_WaveformTable* )ptr;
      const Expr* ee = obj->GetT0Period().GetCellExpr(UNO_WaveformTable::PeriodInfo::Freq, 0);
      FloatM ret;
      bool stt = ExprToBasicVar( *ee, ret, EV_CURTP->GetActiveSites(), NULL );
      return ret;
   }

   //--------------------------------------------------------------------------
   FloatM WaveformTable::GetClockPeriodValue(int clock_number) const
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "WaveformTable::GetClockPeriodValue( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      const UNO_WaveformTable* obj = ( const UNO_WaveformTable* )ptr;
      
      int num = obj->GetNumClocks();
      if(( clock_number < 0 ) || ( clock_number >= num ))
      {
         char temp[256];
         sprintf( temp, "Invalid Parameter: clock_number, %d, is out of range "
                  "(0 - %d)", clock_number, num );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      Clocking::Clock type = static_cast<Clocking::Clock>(Clocking::C0 + clock_number);
      const Expr* ee = obj->GetPeriodExpr(type, UNO_WaveformTable::PeriodInfo::Period);
      FloatM ret;
      if (ee)
         ExprToBasicVar( *ee, ret, EV_CURTP->GetActiveSites(), NULL );
      return ret;
   }

   //--------------------------------------------------------------------------
   FloatM WaveformTable::GetClockFrequencyValue(int clock_number) const
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "WaveformTable::GetClockFrequencyValue( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      const UNO_WaveformTable* obj = ( const UNO_WaveformTable* )ptr;
      
      int num = obj->GetNumClocks();
      if(( clock_number < 0 ) || ( clock_number >= num ))
      {
         char temp[256];
         sprintf( temp, "Invalid Parameter: clock_number, %d, is out of range "
                  "(0 - %d)", clock_number, num );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      Clocking::Clock type = static_cast<Clocking::Clock>(Clocking::C0 + clock_number);
      const Expr* ee = obj->GetPeriodExpr(type, UNO_WaveformTable::PeriodInfo::Freq);
      FloatM ret;
      if (ee)
         ExprToBasicVar( *ee, ret, EV_CURTP->GetActiveSites(), NULL );
      return ret;
   }

   //--------------------------------------------------------------------------
   int WaveformTable::GetNumberOfRows( void ) const
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "WaveformTable::GetNumberOfRows()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      const UNO_WaveformTable* obj = ( const UNO_WaveformTable* )ptr;
      return obj->GetNumMainRows();
   }

   //--------------------------------------------------------------------------
   int WaveformTable::GetNumberOfSubRows(int main_row_index) const
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "WaveformTable::GetNumberOfSubRows( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      const UNO_WaveformTable* obj = ( const UNO_WaveformTable* )ptr;
      return obj->GetNumSubRows(main_row_index);
   }

   //--------------------------------------------------------------------------
   EDGE_EVENT Get_EDGE_EVENT( UTL_StateType the_type )
   {
      switch( the_type )
      {
         case UTL_NO_STATE:    return EDGE_NOACTION; // No transition present #WFC#
         case UTL_DR_D:        return EDGE_DRIVE_DATA;
         case UTL_DR_DNOT:     return EDGE_DRIVE_DATANOT;
         case UTL_DR_L:        return EDGE_DRIVE_LOW;
         case UTL_DR_H:        return EDGE_DRIVE_HIGH;
         case UTL_DR_P:        return EDGE_DRIVE_PREVIOUS;    /* drive data from previous cycle */
         case UTL_CP_D:        return EDGE_STROBE_DATA;
         case UTL_CP_D_HOLD:   return EDGE_STROBE_DATA_H;          /* compare for hold data vs. setup data */
         case UTL_CP_L:	       return EDGE_STROBE_LOW;
         case UTL_CP_L_HOLD:   return EDGE_STROBE_LOW_H;
         case UTL_CP_H:	       return EDGE_STROBE_HIGH;
         case UTL_CP_H_HOLD:   return EDGE_STROBE_HIGH_H;
         case UTL_CP_F:        return EDGE_STROBE_FLOAT;
         case UTL_CP_FNOT:     return EDGE_STROBE_VALID;
         case UTL_CP_OPEN_D:   return EDGE_WIN_DATA;
         case UTL_CP_OPEN_L:   return EDGE_WIN_LOW;
         case UTL_CP_OPEN_H:   return EDGE_WIN_HIGH;
         case UTL_CP_OPEN_F:   return EDGE_WIN_FLOAT;
         case UTL_CP_OPEN_FNOT: return EDGE_WIN_VALID;
         case UTL_CP_CLOSE_D:
         case UTL_CP_CLOSE_L:
         case UTL_CP_CLOSE_H:
         case UTL_CP_CLOSE_F:
         case UTL_CP_CLOSE_FNOT: return EDGE_WIN_CLOSE;

         case UTL_CP_D2:       return EDGE_STROBE_DATA2;
         case UTL_CP_D3:       return EDGE_STROBE_DATA3;
         case UTL_CP_OPEN_D2:  return EDGE_WIN_DATA2;
         case UTL_DR_D2:       return EDGE_DRIVE_DATA2;
         case UTL_DR_D2_NOT:   return EDGE_DRIVE_DATA2NOT;
         case UTL_DR_D3:       return EDGE_DRIVE_DATA3;

         case UTL_DR_OFF:       return EDGE_DRIVE_OFF;

         default:
            break;
      }
      return EDGE_NOACTION;
   }

   //--------------------------------------------------------------------------
   WaveformRowInfo WaveformTable::GetRowInfo( int row_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaveformTable::GetRowInfo( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return EMPTY;
      }

      const UNO_WaveformTable* obj = ( const UNO_WaveformTable* )ptr;

      int num = obj->GetNumMainRows();
      if(( row_index < 0 ) || ( num <= row_index ))
      {
         char temp[256];
         sprintf( temp, "Invalid Parameter: index, %d, is out of range "
                  "(0 - %d)", row_index, num );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL,
                          __FILE__, __LINE__ );
         return EMPTY;
      }

      const UNO_WaveformRow* row = obj->GetRow(row_index);
      if( row )
      {
         WaveformRowInfo ret;
         ret.Identifier = row->GetUid();
         ret.Tag        = row->GetRowName(); // WaveformRow name.
         ret.Pins       = UTL_GetPinMLFromPgid( (int)( row->GetPgid() )); // Pins assigned to WaveformRow.
         ret.Alias      = row->GetAliasChars();    // Alias characters separated by comma.

         // drive
         UNO_WaveformRow::EventExprArr drv;
         row->GetEventExprs(UNO_WaveformRow::WSC_DRV, drv);
         if (drv.size() > 0) {
            int num = drv.size();
            ret.DriveEvents.Resize(num);
            ret.DriveTiming.Resize(num);

            for (int idx = 0; idx < num; ++idx) {
               ret.DriveEvents[idx] = Get_EDGE_EVENT(drv[idx].first);

               const Expr *expr = drv[idx].second;
               if (expr) {
                  FloatM var;
                  ExprToBasicVar(*expr, var, EV_CURTP->GetActiveSites(), 0);
                  ret.DriveTiming.SetValue(idx, var);
               }
               else
                  ret.DriveTiming.SetValue(idx, UTL_VOID_VALUE);
            }
         }

         // compare
         UNO_WaveformRow::EventExprArr cmp;
         row->GetEventExprs(UNO_WaveformRow::WSC_CMP, cmp);
         if (cmp.size() > 0) {
            int num = cmp.size();
            ret.CompareEvents.Resize(num);
            ret.CompareTiming.Resize(num);

            for (int idx = 0; idx < num; ++idx) {
               ret.CompareEvents[idx] = Get_EDGE_EVENT(cmp[idx].first);

               const Expr *expr = cmp[idx].second;
               if (expr) {
                  FloatM var;
                  ExprToBasicVar(*expr, var, EV_CURTP->GetActiveSites(), 0);
                  ret.CompareTiming.SetValue(idx, var);
               }
               else
                  ret.CompareTiming.SetValue(idx, UTL_VOID_VALUE);
            }
         }

         return ret;
      }
      return EMPTY;
   }

   //--------------------------------------------------------------------------
   WaveformRowInfo WaveformTable::GetRowInfo( int row_index, int sub_row_index ) const
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "WaveformTable::GetRowInfo( int, int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return EMPTY;
      }

      const UNO_WaveformTable* obj = ( const UNO_WaveformTable* )ptr;

      int num_main = obj->GetNumMainRows();
      if(( row_index < 0 ) || ( num_main <= row_index ))
      {
         char temp[256];
         sprintf( temp, "Invalid Parameter: main row index, %d, is out of range "
                  "(0 - %d)", row_index, num_main );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL,
                          __FILE__, __LINE__ );
         return EMPTY;
      }

      int num_sub = obj->GetNumSubRows(row_index);
      if(( sub_row_index < 0 ) || ( num_sub <= sub_row_index ))
      {
         char temp[256];
         sprintf( temp, "Invalid Parameter: subrow index, %d, is out of range "
                  "(0 - %d) for main row %d", sub_row_index, num_sub, row_index );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL,
                          __FILE__, __LINE__ );
         return EMPTY;
      }

      const UNO_WaveformRow* row = obj->GetRow(row_index, sub_row_index);
      if( row )
      {
         WaveformRowInfo ret;
         ret.Identifier = row->GetUid();
         ret.Tag        = row->GetRowName(); // WaveformRow name.
         ret.Pins       = UTL_GetPinMLFromPgid( (int)( row->GetPgid() )); // Pins assigned to WaveformRow.
         ret.Alias      = row->GetAliasChars();    // Alias characters separated by comma.

         // drive
         UNO_WaveformRow::EventExprArr drv;
         row->GetEventExprs(UNO_WaveformRow::WSC_DRV, drv);
         if (drv.size() > 0) {
            int num = drv.size();
            ret.DriveEvents.Resize(num);
            ret.DriveTiming.Resize(num);

            for (int idx = 0; idx < num; ++idx) {
               ret.DriveEvents[idx] = Get_EDGE_EVENT(drv[idx].first);

               const Expr *expr = drv[idx].second;
               if (expr) {
                  FloatM var;
                  ExprToBasicVar(*expr, var, EV_CURTP->GetActiveSites(), 0);
                  ret.DriveTiming.SetValue(idx, var);
               }
               else
                  ret.DriveTiming.SetValue(idx, UTL_VOID_VALUE);
            }
         }

         // compare
         UNO_WaveformRow::EventExprArr cmp;
         row->GetEventExprs(UNO_WaveformRow::WSC_CMP, cmp);
         if (cmp.size() > 0) {
            int num = cmp.size();
            ret.CompareEvents.Resize(num);
            ret.CompareTiming.Resize(num);

            for (int idx = 0; idx < num; ++idx) {
               ret.CompareEvents[idx] = Get_EDGE_EVENT(cmp[idx].first);

               const Expr *expr = cmp[idx].second;
               if (expr) {
                  FloatM var;
                  ExprToBasicVar(*expr, var, EV_CURTP->GetActiveSites(), 0);
                  ret.CompareTiming.SetValue(idx, var);
               }
               else
                  ret.CompareTiming.SetValue(idx, UTL_VOID_VALUE);
            }
         }

         return ret;
      }
      return EMPTY;
   }
} // namespace UTL
//==============================================================================
