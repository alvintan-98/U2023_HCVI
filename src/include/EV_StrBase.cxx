////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EV_StrBase.cxx
// Created:     Feb 29, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/02/29       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <stdarg.h>
#include <string.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <EV_StrBase.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
template<class T, bool REF>
inline
EV_StrBase<T,REF>::EV_StrBase( unsigned the_repeat, const char the_chr )
   : my_string()
{
   if( presize( the_repeat ))
   {
      char* str = my_string.internalStr();
      my_string.setLength( the_repeat, REF );
      while( the_repeat-- ) { *str++ = the_chr; }
      *str = 0;
   }
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>::EV_StrBase( unsigned the_repeat, const char* the_str )
   : my_string()
{
   repeat( the_repeat, the_str, safe_strlen( the_str ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>::EV_StrBase( unsigned                 the_repeat,
                               const EV_StrBase<T,REF>& the_str )
   : my_string()
{
   if( the_repeat == 1 ) // doing a copy of the_str
      copy( the_str );   // if REF, the increment reference counting
   else
      repeat( the_repeat, the_str.getString(), the_str.length() );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>::EV_StrBase( unsigned                  the_repeat,
                               const EV_StrBase<T,!REF>& the_str )
   : my_string()
{
   repeat( the_repeat, the_str.getString(), the_str.length() );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
EV_StrBase<T,REF>::EV_StrBase( StrFormatEnum the_enum, unsigned the_length,
                               const char*   the_str )
   : my_string()
{
   format( the_enum, the_length, the_str, safe_strlen( the_str ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>::EV_StrBase( StrFormatEnum            the_enum,
                               unsigned                 the_length,
                               const EV_StrBase<T,REF>& the_str )
   : my_string()
{
   if( the_str.length() >= the_length ) // doing a copy of the_str
      copy( the_str );   // if REF, the increment reference counting
   else
      format( the_enum, the_length, the_str.getString(), the_str.length() );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>::EV_StrBase( StrFormatEnum             the_enum,
                               unsigned                  the_length,
                               const EV_StrBase<T,!REF>& the_str )
   : my_string()
{
   format( the_enum, the_length, the_str.getString(), the_str.length() );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::isNull( void ) const
{
   return my_string.isNull();
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::isEmpty( void ) const
{
   return my_string.isEmpty();
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
bool EV_StrBase<T,REF>::hasString( void ) const
{
   return !isEmpty();
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>::operator const char*( void ) const
{
   return my_string.getString();
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
const char* EV_StrBase<T,REF>::getString( void ) const
{
   return my_string.getString();
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
const char* EV_StrBase<T,REF>::getSafeString( void ) const
{
   const char* str = my_string.getString();
   return( str ? str : "" );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
const char* EV_StrBase<T,REF>::getStringSafe( void ) const
{
   const char* str = my_string.getString();
   return( str ? str : "" );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
unsigned EV_StrBase<T,REF>::length( void ) const
{
   return my_string.length();
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
char EV_StrBase<T,REF>::operator[]( int the_index ) const
{
   return( (( 0 <= the_index ) && ( the_index < (int)length() ))
           ? my_string.getString()[ the_index ]
           : '\0');
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
EV_StrBase<T,REF>::EV_StrBase( const char* the_str, int the_num, unsigned the_start )
   : my_string()
{
   copy( the_str, the_num, the_start );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>& EV_StrBase<T,REF>::operator=( const char* the_str )
{
   copy( the_str );
   return( *this );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::copy( const char* the_str, int the_num, unsigned the_start )
{
   return( copy( the_str,
                 safe_strlen( the_str,
                              ( ( the_num >= 0 )
                                ? the_num + int( the_start )
                                : -1 )),
                 the_num, the_start ));
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
EV_StrBase<T,REF>::EV_StrBase( const EV_StrBase<T,REF>& the_str,
                               int                      the_num,
                               unsigned                 the_start )
   : my_string()
{
   copy( the_str, the_num, the_start );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>::EV_StrBase( const EV_StrBase<T,!REF>& the_str,
                               int                      the_num,
                               unsigned                 the_start )
   : my_string()
{
   copy( the_str.getString(), the_str.length(), the_num, the_start );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>& EV_StrBase<T,REF>::operator=( const EV_StrBase<T,REF>& the_str )
{
   if( this != &the_str ) copy( the_str );
   return( *this );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>& EV_StrBase<T,REF>::operator=( const EV_StrBase<T,!REF>& the_str )
{
   copy( the_str.getString(), the_str.length(), -1, 0 );
   return( *this );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::copy( const EV_StrBase<T,REF>& the_str, int the_num,
                             unsigned                 the_start )
{
   if(( this == &the_str ) && ( the_start == 0 )) return truncate( the_num );

   // Reference counting class, and ask to copy the whole string, so just update
   // the reference.
   if( REF && ( ( the_num < 0 ) || ( the_num >= (int)the_str.length() )) &&
       ( the_start <= 0 ))
      return my_string.updateData( the_str.my_string );

   return copy( the_str.getString(), the_str.length(), the_num, the_start );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::copy( const EV_StrBase<T,!REF>& the_str, int the_num,
                             unsigned                  the_start )
{
   return( copy( the_str.getString(), the_str.length(), the_num, the_start ));
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
EV_StrBase<T,REF>::EV_StrBase( unsigned the_size )
   : my_string()
{
   presize( the_size );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
bool EV_StrBase<T,REF>::presize( unsigned the_size )
{
   if( the_size <= 0 ) return false;
   if( getNumReferences() > 1 ) my_string.disassociate();
   my_string.resize( the_size, false );
   return true;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator==( const char* the_str ) const
{
   return( compare( the_str, safe_strlen( the_str ), true ) == 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator==( const EV_StrBase<T,REF>& the_str ) const
{
   return( compare( the_str ) == 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator==( const EV_StrBase<T,!REF>& the_str ) const
{
   return( compare( the_str ) == 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator!=( const char* the_str ) const
{
   return( compare( the_str, safe_strlen( the_str ), true ) != 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator!=( const EV_StrBase<T,REF>& the_str ) const
{
   return( compare( the_str ) != 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator!=( const EV_StrBase<T,!REF>& the_str ) const
{
   return( compare( the_str ) != 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator>( const char* the_str ) const
{
   return( compare( the_str, safe_strlen( the_str ), true ) > 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator>( const EV_StrBase<T,REF>& the_str ) const
{
   return( compare( the_str ) > 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator>( const EV_StrBase<T,!REF>& the_str ) const
{
   return( compare( the_str ) > 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator>=( const char* the_str ) const
{
   return( compare( the_str, safe_strlen( the_str ), true ) >= 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator>=( const EV_StrBase<T,REF>& the_str ) const
{
   return( compare( the_str ) >= 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator>=( const EV_StrBase<T,!REF>& the_str ) const
{
   return( compare( the_str ) >= 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator<( const char* the_str ) const
{
   return( compare( the_str, safe_strlen( the_str ), true ) < 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator<( const EV_StrBase<T,REF>& the_str ) const
{
   return( compare( the_str ) < 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator<( const EV_StrBase<T,!REF>& the_str ) const
{
   return( compare( the_str ) < 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator<=( const char* the_str ) const
{
   return( compare( the_str, safe_strlen( the_str ), true ) <= 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator<=( const EV_StrBase<T,REF>& the_str ) const
{
   return( compare( the_str ) <= 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::operator<=( const EV_StrBase<T,!REF>& the_str ) const
{
   return( compare( the_str ) <= 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::compare( const char* the_str,
                                bool        the_case_sensitive ) const
{
   return( compare( the_str, safe_strlen( the_str ), the_case_sensitive ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::compare( const EV_StrBase<T,REF>& the_str,
                                bool                     the_case_sensitive ) const
{
   return(( this == &the_str )
          ? 0
          : compare( the_str.getString(), the_str.length(),
                     the_case_sensitive ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::compare( const EV_StrBase<T,!REF>& the_str,
                                bool                      the_case_sensitive ) const
{
   return( compare( the_str.getString(), the_str.length(), the_case_sensitive ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::compareNChar( const char* the_str, int the_num,
                                     bool        the_case_sensitive ) const
{
   return( compare( the_str, safe_strlen( the_str ), the_case_sensitive,
                    the_num ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::compareNChar( const EV_StrBase<T,REF>& the_str,
                                     int                      the_num,
                                     bool                     the_case_sensitive ) const
{
   return(( this == &the_str )
          ? 0
          : compare( the_str.getString(), the_str.length(),
                     the_case_sensitive, the_num ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::compareNChar( const EV_StrBase<T,!REF>& the_str,
                                     int                      the_num,
                                     bool                     the_case_sensitive ) const
{
   return( compare( the_str.getString(), the_str.length(), the_case_sensitive,
                    the_num ));
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
EV_StrBase<T,REF>& EV_StrBase<T,REF>::operator+=( const char* the_str )
{
   return concat( the_str, safe_strlen( the_str ), -1, 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>& EV_StrBase<T,REF>::operator+=( const EV_StrBase<T,REF>& the_str )
{
   return concat( the_str );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>& EV_StrBase<T,REF>::operator+=( const EV_StrBase<T,!REF>& the_str )
{
   return concat( the_str );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>& EV_StrBase<T,REF>::concat( const char* the_str, int the_num,
                                              unsigned    the_start )
{
   if( isNull() )
   {
      copy( the_str, the_num, the_start );
      return( *this );
   }

   return( concat( the_str,
                   safe_strlen( the_str, ( ( the_num >= 0 )
                                           ? the_num + (int)the_start
                                           : -1 )),
                   the_num, the_start ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>& EV_StrBase<T,REF>::concat( const EV_StrBase<T,REF>& the_str,
                                              int                      the_num,
                                              unsigned                 the_start )
{
   return( concat( the_str.getString(), the_str.length(), the_num, the_start ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>& EV_StrBase<T,REF>::concat( const EV_StrBase<T,!REF>& the_str,
                                              int                       the_num,
                                              unsigned                  the_start )
{
   return( concat( the_str.getString(), the_str.length(), the_num, the_start ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::sprintf( const char* the_fmt, ... )
{
   va_list ap;
   va_start( ap, the_fmt );
   int len = vsprintf( the_fmt, ap );
   va_end( ap );
   return len;
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::vsprintf( const char* the_fmt, va_list& the_list )
{
#if defined(PHASE_TMS)
   // If the format is beyond the MAXBUF, this will have a problem of with
   // PURIFY (SBW) and might crash the code
   const int MAXBUF = 4098;
   char buf[MAXBUF] = "";
   int real_len = ::vsprintf( buf, the_fmt, the_list );
   copy( buf, ( real_len <= MAXBUF ) ? real_len : MAXBUF, -1, 0 );
#else
   char buf[1]  = "";
   //32_to_64 porting
   va_list tmp_list;
   va_copy(tmp_list, the_list);
   int real_len = vsnprintf( buf, 1, the_fmt, tmp_list );
   va_end(tmp_list);

   // Keep the my_string just in case that the my_string is part of va_list.
   char* str = my_string.resizeNsaveOld( real_len, false );
   int len = vsnprintf( str, my_string.allocated(), the_fmt, the_list );
   my_string.setLength( len, REF && bool( getNumReferences() <= 0 ));
   my_string.delSaveStr();
#endif

   return length();
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::concatSprintf( const char* the_fmt, ... )
{
   va_list ap;
   va_start( ap, the_fmt );
   int len = concatVsprintf( the_fmt, ap );
   va_end( ap );
   return len;
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::concatVsprintf( const char* the_fmt, va_list& the_list )
{
   if( getNumReferences() > 1 ) disassociateNmakeCopy();

#if defined(PHASE_TMS)
   // If the format is beyond the MAXBUF, this will have a problem of with
   // PURIFY (SBW) and might crash the code
   const int MAXBUF = 4098;
   char buf[MAXBUF] = "";
   int real_len = ::vsprintf( buf, the_fmt, the_list );
   concat( buf, ( real_len <= MAXBUF ) ? real_len : MAXBUF );
#else
   char buf[1]  = "";
   va_list tmp_list;
   va_copy(tmp_list, the_list);
   int real_len = vsnprintf( buf, 1, the_fmt, tmp_list );
   va_end(tmp_list);

   unsigned len = length();

   // Keep the my_string just in case that the my_string is part of va_list.
   char* str = my_string.resizeNsaveOld( real_len + length(), true );
   real_len = vsnprintf( &str[len], my_string.allocated(), the_fmt, the_list );
   my_string.setLength( real_len + len, REF && bool( getNumReferences() <= 0 ));
   my_string.delSaveStr();
#endif

   return length();
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::insert( unsigned the_start, const char* the_str )
{
   return( insert( the_start, the_str, safe_strlen( the_str ), -1 ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::insert( unsigned the_start, const EV_StrBase<T,REF>& the_str )
{
   if( the_str.isNull() ) return length();
   if( the_start >= length() )  // the_start can be zero
   {
      concat( the_str ); // will ensure reference counting
      return length();
   }

   return( insert( the_start, the_str.getString(), the_str.length(), -1 ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::insert( unsigned the_start, const EV_StrBase<T,!REF>& the_str )
{
   return( insert( the_start, the_str.getString(), the_str.length(), -1 ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::replace( unsigned the_index, const char* the_str, int the_num )
{
   return replace( the_index, the_str, safe_strlen( the_str ), the_num );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::replace( unsigned                 the_index,
                                const EV_StrBase<T,REF>& the_str,
                                int                      the_num )
{
   // replace the whole string starting from the beginning
   if(( the_index == 0 ) && (( the_num >= (int)the_str.length() ) ||
                             ( the_num < 0 )))

   {
      if( this == &the_str ) return length();   // replacing same string
      copy( the_str, the_num );
      return length();
   }

   // concat EMPTY string, so no change in myself
   if(( the_index == length() ) && (( the_num == 0 ) || the_str.isEmpty() ))
      return length();

//    // either my data is NULL or my_string is NULL, so the index must be zero,
//    // i.e. doing a copy of a string
//    if( isNull() && ( the_index == 0 ))
//    {
//       copy( the_str, the_num );
//       return length();
//    }

   return( replace( the_index, the_str.getString(), the_str.length(), the_num ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::replace( unsigned                  the_index,
                                const EV_StrBase<T,!REF>& the_str,
                                int                       the_num )
{
   return( replace( the_index, the_str.getString(), the_str.length(), the_num ));
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::replace( unsigned the_index, const char the_chr )
{
   if( the_index < length() )
   {
      char* str = disassociateNmakeCopy() + the_index;
      *str               = the_chr;
      if( the_chr == 0 ) my_string.setLength( the_index, false );
      return the_index;
   }
   return -1;
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::stripAll( const char the_chr, unsigned the_start )
{
   if( the_start < length() )
   {
      char* nxt = disassociateNmakeCopy() + the_start;
      int   num = 0;

      // Look until able to find char to be removed
      while( *nxt && ( *nxt != the_chr )) ++nxt;
      char* str = nxt;

      // Look until able to find the char not to be removed
      while( *nxt && ( *nxt == the_chr )) { ++nxt; ++num; }

      while( *nxt )
      {
         *str++ = *nxt++; // replace and move to next char
         while( *nxt && ( *nxt == the_chr )) { ++nxt; ++num; }
      }
      *str = '\x0';
      my_string.setLength( length() - num, false );
      return num;
   }
   return -1;
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::removeTail( unsigned the_num )
{
   if( isNull() ) return 1;
   //	if( the_num >= 0 )		impossible for unsigned to not pass this test - ask the compiler
   {
      unsigned len = (( the_num >= length() ) ? 0 : length() - the_num );
      return( truncate( len ));
   }
   return 0;
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::removeHead( unsigned the_num )
{
   return removeSection( 0, the_num );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::removeSection( unsigned the_start, unsigned the_num )
{
   if( isNull() || ( the_num == 0 )) return 1;

   // Remove all the string starting from the_start.
   if(( the_start + the_num ) >= length() ) return truncate( the_start );

   if( ( the_start < length() ) && ( the_num < length() ) )
   {
      char* str = disassociateNmakeCopy() + the_start;
      char* frm = str + the_num;
      unsigned       len = length() - the_num;
      my_string.setLength( len, false );

      len -= the_start;
      while( len-- ) { *str++ = *frm++; }
      *str = '\0';
      return 1;
   }

   // request the_start not within the string, so what to remove, where to start
   return 0;
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::truncate( unsigned the_num )
{
   if( isNull() ) return 1;
   if(( 0 <= (int)the_num ) && ( the_num < length() ))
   {
      char* str = disassociateNmakeCopy() + the_num;
      *str               = '\0';
      my_string.setLength( the_num, false );
      return 1;
   }
   return 0;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
bool EV_StrBase<T,REF>::found( const char the_chr, unsigned the_start,
                               bool       the_reverse ) const
{
   return bool( locate( the_chr, the_start, the_reverse ) >= 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::locate( const char the_chr, unsigned the_start,
                               bool       the_reverse ) const
{
   if( isNull() ) return -1;  // cant locate chr in a NULL string version
   if( isEmpty() && ( the_chr == 0 ) && ( the_start <= length() )) return 0;
   if( the_start >= length() ) return -1;

   // The behaviour of strchr for a NULL character is checking till the end
   if( the_chr == 0 ) return int( length() );

   if( the_reverse )
   {
      unsigned ii = length() - 1 - the_start;
      const char* str = my_string.getString() + ii;
      for( ; ii > 0; ii-- ) if( *str-- == the_chr ) return ii;

      // I still have the ii == 0 here, and I do not want to do anymore subtraction
      if( str && *str && ( *str == the_chr )) return 0;
   }
   else
   {
      const char* str = my_string.getString() + the_start;
      for( unsigned ii = the_start; ii < length(); ii++ )
         if( *str++ == the_chr ) return ii;
   }

   return -1;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
bool EV_StrBase<T,REF>::found( const char* the_str, unsigned the_start,
                               bool        the_case_sensitive ) const
{
   return bool( locate( the_str, the_start, the_case_sensitive ) >= 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
bool EV_StrBase<T,REF>::found( const EV_StrBase<T,REF>& the_str,
                               unsigned                 the_start,
                               bool                     the_case_sensitive ) const
{
   return bool( locate( the_str, the_start, the_case_sensitive ) >= 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
bool EV_StrBase<T,REF>::found( const EV_StrBase<T,!REF>& the_str,
                               unsigned                  the_start,
                               bool                      the_case_sensitive ) const
{
   return bool( locate( the_str, the_start, the_case_sensitive ) >= 0 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::locate( const char* the_str, unsigned the_start,
                               bool        the_case_sensitive ) const
{
   return locate( the_str, safe_strlen( the_str ), the_start,
                  the_case_sensitive, -1 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::locate( const EV_StrBase<T,REF>& the_str,
                               unsigned                 the_start,
                               bool                     the_case_sensitive ) const
{
   return locateNChar( the_str, -1, the_start, the_case_sensitive );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::locate( const EV_StrBase<T,!REF>& the_str,
                               unsigned                  the_start,
                               bool                      the_case_sensitive ) const
{
   return locateNChar( the_str, -1, the_start, the_case_sensitive );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::locateNChar( const char* the_str, int the_num,
                                    unsigned    the_start,
                                    bool        the_case_sensitive ) const
{
   return locate( the_str, safe_strlen( the_str, the_num ), the_start,
                  the_case_sensitive, the_num );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::locateNChar( const EV_StrBase<T,REF>& the_str,
                                    int                      the_num,
                                    unsigned                 the_start,
                                    bool                     the_case_sensitive ) const
{
   if( this == &the_str ) return 0;
   if( isNull() || ( the_start >= length() )) return -1;
   if( the_str.isNull() ) return the_start;

   return locate( the_str.getString(), the_str.length(), the_start,
                  the_case_sensitive, the_num );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::locateNChar( const EV_StrBase<T,!REF>& the_str,
                                    int                       the_num,
                                    unsigned                  the_start,
                                    bool                      the_case_sensitive ) const
{
   if( isNull() || ( the_start >= length() )) return -1;
   if( the_str.isNull() ) return the_start;

   return locate( the_str.getString(), the_str.length(), the_start,
                  the_case_sensitive, the_num );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::toUpper( unsigned the_index, int the_num )
{
   return to_upper( the_index, the_num, true );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::toLower( unsigned the_index, int the_num )
{
   return to_upper( the_index, the_num, false );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
unsigned EV_StrBase<T,REF>::getNumReferences( void ) const
{
   return( REF ? my_string.references() : 0 );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
EV_StrBase<T,REF>::~EV_StrBase( void )
{
   destroy();
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::destroy( void )
{
   return my_string.destruct();
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
void EV_StrBase<T,REF>::DebugDump( int the_indent ) const
{
   int   len = ( the_indent * 3 ) + 1;
   char* buf = new char[len];
   memset( buf, 0, sizeof( char ) * len );
   for( int ii = 0; ii < the_indent; ++ii )
   {
      int jj = ii * 3;
      buf[jj]   = ' ';
      buf[jj+1] = ' ';
      buf[jj+2] = ' ';
   }

   std::cout << buf << "EV_StrBase<T,REF><" << std::setw( 2 + (sizeof(this) << 1) ) << std::hex << this << ">; "
        << "Data<" << std::setw( 2 + (sizeof(T*) << 1) ) << std::hex << &my_string << ">" << std::endl;
   my_string.DebugDump( the_indent );

   if( buf ) delete[] buf;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T, bool REF>
inline
EV_StrBase<T,REF>::operator char*( void ) const
{
   return NULL;
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
bool EV_StrBase<T,REF>::requireResize( unsigned the_size ) const
{
   return( my_string.isNull() || ( the_size >= my_string.allocated() ));
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
std::ptrdiff_t EV_StrBase<T,REF>::isWithinMyself( const char* strA) const
{
   const char * strM = my_string.getString();
   return( (( strM <= strA ) && ( strA < ( strM + my_string.allocated() )))
           ? ( strA - strM )
           : -1 );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
unsigned EV_StrBase<T,REF>::safe_strlen( const char* the_str, int the_size,
                                         int         the_max ) const
{
   // Null pointer is length of 0 automatically
   if( !the_str ) return 0;

   // If we don't have a max then go ahead and return a normal strlen
   if(( the_size < 0 ) && ( the_max < 0 )) return strlen( the_str );

   // Get the smallest max to use (This is our hard limit, since going over either could
   // walk off into memory we don't own.
   const char *max_ptr = the_str + ( ( the_max < 0 )
                                     ? the_size
                                     : ( ( the_max < the_size )
                                         ? the_max
                                         : the_size ) );

   // Get a temporary to use
   const char *str_ptr = the_str;

   // Search till we hit a null or we max out (don't reverse the order of these
   // tests, the 'and' shortcircuiting protects us)
   while(( str_ptr < max_ptr ) && ( *str_ptr != '\0' )) str_ptr++;

   // Use pointer math to get our length
   return str_ptr - the_str;
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
char* EV_StrBase<T,REF>::tempDupStr( const char* the_str, int the_size ) const
{
   int new_len = the_size + 1;
   char* temp = new char[new_len];
   memcpy( temp, the_str, the_size );
   return temp;
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
char* EV_StrBase<T,REF>::disassociateNmakeCopy( void )
{
   if( getNumReferences() > 1 )
   {
      const char* str = my_string.getString();
      unsigned    len = my_string.length();
      my_string.disassociate();
      copy( str, len, -1, 0 );
   }

   return my_string.internalStr();
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::insert( unsigned the_start, const char* the_str,
                               unsigned the_size,  int the_num )
{
   if(( the_str == NULL ) || ( the_str[0] == 0 )) return length();
   if( the_start >= length() ) // so concat the string
   {
      concat( the_str, the_size, the_num, 0 );
      return length();
   }

   char* strGiven = const_cast<char*>( the_str );
   unsigned len   = ((( the_num < 0 ) || ( (unsigned)the_num >= the_size ))
                     ? the_size : (unsigned)the_num );

   unsigned size = len + length();
   unsigned prev = length();

   // What happen when the string is part of my_string, resizing will also
   // destory the_str, i.e obj.insert( 0, obj.getString() )
   auto withinMyself = isWithinMyself( strGiven );
   if( getNumReferences() > 1 ) withinMyself = -1;
   if( withinMyself >= 0 ) strGiven = tempDupStr( the_str, the_size );
   
   disassociateNmakeCopy();

   unsigned prv = prev - the_start;
   char* str = my_string.resize( size, true ) + the_start + len + prv;
   char* frm = my_string.internalStr() + the_start + prv;
   *str = '\0'; // make sure last is NULL char
   while( prv-- ) { *--str = *--frm; }

   str = my_string.internalStr() + the_start;
   frm = strGiven;
   my_string.setLength( length() + len, false );
   while( len-- ) { *str++ = *frm++; }

   if(( withinMyself >= 0 ) && strGiven ) delete[] strGiven;

   return length();
}

//------------------------------------------------------------------------------
// RECEIVE: the_str  - the string to be copied from
//          the_size - the size of the whole string
//          the_num  - the number of characters to be copied
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::copy( const char* the_str,
                             unsigned    the_size,
                             int         the_max,
                             unsigned    the_start )
{
   // So copying a null string, T will be NULL
   if(( the_str == NULL ) || ( the_start > the_size )) return my_string.destruct();

   char* strGiven = const_cast<char*>( the_str ) + the_start;

   // calculate the lenght of a string to be copied
   unsigned len = ((( the_max < 0 ) || ( (unsigned)the_max >= the_size ))
                   ? the_size : (unsigned)the_max );
   if( len > ( the_size - the_start )) len = the_size - the_start;

   // What happen when the string is part of my_string, resizing will also
   // destory the_str, i.e obj.concat( obj.getString() )
   // Need to calculate from the_start, cause that is the request
   auto withinMyself = isWithinMyself( strGiven );

   // the_str is my_string and copying the whole string, so dont do it again
   if(( withinMyself == 0 ) && ( len >= my_string.length() )) return 1;

   // the_str is within my_string, check if the resizing is required
   if(( withinMyself >= 0 ) && !requireResize( len )) withinMyself = -1;
   if( REF ) // cause of reference counting, must dis-associate from other
   {
      my_string.disassociate();
      withinMyself = -1;
   }

   if( withinMyself >= 0 ) strGiven = tempDupStr( the_str+the_start, the_size );

   char* str = my_string.resize( len, false );
   char* frm = strGiven;
   my_string.setLength( len, REF );

   while( len-- ) { *str++ = *frm++; }
   *str = '\0';

   if(( withinMyself >= 0 ) && strGiven ) delete[] strGiven;
   return 1;
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF>& EV_StrBase<T,REF>::concat( const char* the_str,
                                              unsigned    the_size,
                                              int         the_max,
                                              unsigned    the_start )
{
   if(( the_str == NULL ) || ( the_str[0] == 0 ) || ( the_start > the_size ))
      return( *this );

   if( isNull() )
   {
      copy( the_str, the_size, the_max, the_start );
      return( *this );
   }

   const char* strGiven = the_str + the_start;

   unsigned len = ((( the_max < 0 ) || ( (unsigned)the_max >= the_size ))
                   ? the_size : (unsigned)the_max );
   if( len > ( the_size - the_start )) len = the_size - the_start;
   unsigned size = len + length();

   // Because of concat, need to disassociate from the rest and make a copy.
   disassociateNmakeCopy();

   // What happen when the string is part of my_string, resizing will also
   // destory the_str, i.e obj.concat( obj.getString() )
   auto withinMyself = isWithinMyself( strGiven );
   if(( withinMyself >= 0 ) && !requireResize( size )) withinMyself = -1;

   // So buffer is large enough, just do the strcat into the my_string
   char* str = my_string.resize( size, true ) + length();

   if( withinMyself >= 0 ) strGiven = my_string.getString() + withinMyself;
   const char* frm = strGiven;

   my_string.setLength( length() + len, REF && bool( getNumReferences() <= 0 ));
   while( len-- ) { *str++ = *frm++; }
   *str = '\0';

   return( *this );
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::replace( unsigned the_index, const char* the_str,
                                unsigned the_size,
                                int      the_max )
{
   if( the_index > length() ) return -1;

   // concat EMPTY string, so no change in myself
   if(( the_index == length() ) && (( the_max == 0 ) || ( the_str == NULL ) ||
                                    ( the_str[0] == 0 )))
      return length();

   if(( the_index == 0 ) && (( the_max >= (int)the_size ) ||
                             ( the_max < 0 )))
   {
      copy( the_str, the_size, the_max, the_index );
      return length();
   }

   unsigned min = the_size;
   if(( the_max >= 0 ) && ( min > (unsigned)the_max )) min = (unsigned)the_max;

   char* strGiven = ( char* )the_str;
   unsigned len = the_index + min;

   // What happen when the string is part of my_string, resizing will also
   // destory the_str, i.e obj.replace( obj.getString() )
   auto withinMyself = isWithinMyself( the_str );
   if( getNumReferences() > 1 ) withinMyself = -1;

   if( withinMyself >= 0 )
   {
      if(( the_index == 0 ) && ( min >= the_size )) return length();
      if(( min <= 0 ) && truncate( the_index )) return length();
      strGiven = tempDupStr( the_str, the_size );
   }

   disassociateNmakeCopy();

   char* str = my_string.resize( len, true ) + the_index;
   char* frm = strGiven;
   while( min-- ) { *str++ = *frm++; }
   *str = '\0';
   my_string.setLength( len, false );

   if(( withinMyself >= 0 ) && strGiven ) delete[] strGiven;
   return len;
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::locate( const char* the_str,
                               unsigned    the_size,
                               unsigned    the_start,
                               bool        the_case_sensitive,
                               int         the_max ) const
{
   if( isNull() ) return -1;  // cant locate string in a NULL string version

   // Locate 0 chars of the string or NULL or EMPTY in an EMPTY string
   if( isEmpty() && ( the_start == 0 ))
   {
      if( the_str && the_str[0] && ( the_max == 0 )) return 0;
      if(( the_str == NULL ) || ( the_str[0] == 0 )) return 0;
   }

   if( the_start >= length() ) return -1;

   if(( the_str == NULL ) || ( the_str[0] == 0 )) return the_start;

   const char* strM = my_string.getString();
   if( strM == the_str ) return 0;

   unsigned min = the_size;
   if(( the_max >= 0 ) && ( min > (unsigned)the_max )) min = the_max;

   const char* strA = strM + the_start;
   if( the_case_sensitive )
      while( *strA )
      {
         unsigned    len  = min;
         const char* strB = the_str;
         int done = 0;
         while( !done && *strA && len )
         {
            len--;
            if( *strA++ != *strB++ ) done = 1;
         }
         if( !done && !len )
            return(( strA - strM ) - min ); // found string
      }
   else
      while( *strA )
      {
         unsigned    len  = min;
         const char* strB = the_str;
         int done = 0;
         while( !done && *strA && len )
         {
            len--;
            int ch_a = *strA++;
            int ch_b = *strB++;
            ch_a = (( 'a' <= ch_a ) && ( ch_a <= 'z' )) ? ch_a - 'a' + 'A' : ch_a;
            ch_b = (( 'a' <= ch_b ) && ( ch_b <= 'z' )) ? ch_b - 'a' + 'A' : ch_b;
            if( ch_a != ch_b ) done = 1;
         }
         if( !done && !len )
            return (( strA - strM ) - min ); // found string
      }

   return -1;
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::compare( const char* the_str,
                                unsigned    the_size,
                                bool        the_case_sensitive,
                                int         the_max ) const
{
   const char* str = my_string.getString();
   if( str == the_str ) return 0;  // same string, what to compare

   unsigned min = (( the_size <= length() ) ? the_size : length() );
   if(( the_max >= 0 ) && ( int(min) > the_max )) min = the_max;

   unsigned len = min;

   if( the_case_sensitive )
      while( len-- )
      {
         int result = ( *str++ ) - ( *the_str++ );
         if( result ) return result;
      }
   else
      while( len-- )
      {
         int ch_a = *str++;
         int ch_b = *the_str++;
         ch_a = (( 'A' <= ch_a ) && ( ch_a <= 'Z' )) ? ch_a - 'A' + 'a' : ch_a;
         ch_b = (( 'A' <= ch_b ) && ( ch_b <= 'Z' )) ? ch_b - 'A' + 'a' : ch_b;
         int result = ch_a - ch_b;
         if( result ) return result;
      }

   if(( the_max >= 0 ) && ( int(min) >= the_max )) return 0;  // N char checked
   if( the_size == length() ) return 0;  // same string

   if( the_size > length() )  // the compare string is longer
   {
      int ch_a = *the_str;
      if( !the_case_sensitive )
         ch_a = (( 'A' <= ch_a ) && ( ch_a <= 'Z' )) ? ch_a - 'A' + 'a' : ch_a;
      return -ch_a;
   }
   
   int ch_a = *str;
   if( !the_case_sensitive )
      ch_a = (( 'A' <= ch_a ) && ( ch_a <= 'Z' )) ? ch_a - 'A' + 'a' : ch_a;
   return ch_a;
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::repeat( unsigned the_repeat, const char* the_str,
                               unsigned the_size )
{
   if( the_repeat <= 0 ) return 0;

   unsigned len = the_repeat * the_size;
   if( getNumReferences() > 1 ) my_string.disassociate();

   char* str = my_string.resize( len, false );
   while( the_repeat-- )
   {
      unsigned size = the_size;
      const char* fr = the_str;
      while( size-- ) { *str++ = *fr++; }
   }
   *str = 0;
   my_string.setLength( len, REF );
   return length();
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::format( StrFormatEnum the_enum, unsigned the_length,
                               const char*   the_str,  unsigned the_size )
{
   if( the_length <= 0 ) return 0;

   if( the_size >= the_length )
      return( copy( the_str, the_size, the_length, 0 ));

   if( getNumReferences() > 1 ) my_string.disassociate();
   char* str = my_string.resize( the_length, false );

   // patting the blank space
   unsigned len = 0;
   if( the_enum == CENTER )     len = ( the_length - the_size ) / 2;
   else if( the_enum == RIGHT ) len = the_length - the_size;
   unsigned upto = len;
   while( len-- ) { *str++ = ' '; }

   // copying the string
   len = the_size;
   upto += len;
   const char* gvn = the_str;
   while( len-- ) { *str++ = *gvn++; }

   // patting the rest of the string with space
   len = the_length - upto;
   while( len-- ) { *str++ = ' '; }
   *str = 0;

   my_string.setLength( the_length, REF );
   return length();
}

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
int EV_StrBase<T,REF>::to_upper( unsigned the_index, int the_num, bool the_upper )
{
   if( !( the_index < length() ) ) return -1;

   // request the last index, or zero chars, so no change in myself
   if(( the_index == length() ) || ( the_num == 0 ))
      return length();

   unsigned min = ( the_num > 0 ? unsigned( the_num ) : length() );
   char* str = disassociateNmakeCopy() + the_index;
   while( min-- ) 
   {
      if( the_upper )
      {
         if(( 'a' <= *str ) && ( *str <= 'z' )) *str = ( *str - 'a' ) + 'A';
      }
      else
      {
         if(( 'A' <= *str ) && ( *str <= 'Z' )) *str = ( *str - 'A' ) + 'a';
      }
      ++str;
   }

   return length();
}

//==============================================================================
template<class T, bool REF>
inline
std::ostream& operator<<( std::ostream& os, const EV_StrBase<T,REF>& the_str )
{ return( os << the_str.getSafeString() ); }

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF> operator+( const char*              the_left,
                             const EV_StrBase<T,REF>& the_right )
{ EV_StrBase<T,REF> str( the_left );   str.concat( the_right );   return str; }

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF> operator+( const EV_StrBase<T,REF>& the_left,
                             const char*              the_right )
{ EV_StrBase<T,REF> str( the_left );   str.concat( the_right );   return str; }

//------------------------------------------------------------------------------
template<class T, bool REF>
inline
EV_StrBase<T,REF> operator+( const EV_StrBase<T,REF>& the_left,
                             const EV_StrBase<T,REF>& the_right )
{ EV_StrBase<T,REF> str( the_left );   str.concat( the_right );   return str; }

//==============================================================================
