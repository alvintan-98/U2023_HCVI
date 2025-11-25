////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EV_StrBase.hxx
// Created:     Feb 29, 2008
//
// Description: EV_StrBase is a template for string class representation.
//              The bool 'REF' is to indicate whether T is a reference
//              counting.
//
//    Class T must have the following methods:
//      bool destruct()         -- to destroy the memory
//      bool disassociate()     -- if REF, to remove the reference counting,
//                                 otherwise do nothing
//      bool isNull()           -- to return if the string is NULL
//      bool isEmpty()          -- to return if the string is NULL or zero length
//      operator const char*    -- to return the string
//      const char* getString() -- to return the string
//      const char* getSafeString() -- to return the string if not NULL, or ""
//      unsigned length()       -- to return strlen()
//      unsigned references()   -- if REF, to return number of reference
//                                 counting, otherwise zero is returned.
//      static char* makeString( unsigned ) -- make a string of that size
//      static bool  removeString( char* )  -- remove a string created by
//                                             makeString().
//      unsigned allocated()    -- to return the allocated memory size
//      char* resize( unsigned, bool ) -- to resize the buffer.  Copy the string
//                                        if needed to.
//      char* internalStr()     -- to return the string
//      void setLength( unsigned, bool ) -- to update the length of the string,
//                                          and update reference counting if
//                                          needed to.
//      void updateData( const T& ) -- if REF, update the data to be the same.
//      char* updateString( char*, unsigned& ) -- change to pointer to the
//                 string given, return the previous string so that there is no
//                 memory leaks.  Update the length before returning the
//                 previous lenght.
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/02/29       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/include/EV_StrBase.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EV_STRBASE_HXX)
#define EV_STRBASE_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <mtplib/ev_iostream.hxx>
#include <cstddef>

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************
enum StrFormatEnum { LEFT, CENTER, RIGHT };

// CLASS DECLARATION ***********************************************************
template<class T,bool REF> class EV_StrBase
{
   public:
      // create string from string given, starting at the_start, upto the_num
      // characters.  If <REF> is true, this is a reference counting string
      EV_StrBase( const char* the_str   = NULL,
                  int         the_num   = -1,
                  unsigned    teh_start = 0 );
      EV_StrBase( const EV_StrBase& the_str,
                  int                      the_num   = -1,
                  unsigned                 the_start = 0 );
      EV_StrBase( const EV_StrBase<T,!REF>& the_str,
                  int                       the_num   = -1,
                  unsigned                  the_start = 0 );

      EV_StrBase( unsigned the_size ); // for presize the string, but still empty

      // To create a string that repeat char given for a number of the_repeat
      EV_StrBase( unsigned the_repeat, const char                the_chr );
      EV_StrBase( unsigned the_repeat, const char*               the_str );
      EV_StrBase( unsigned the_repeat, const EV_StrBase&  the_str );
      EV_StrBase( unsigned the_repeat, const EV_StrBase<T,!REF>& the_str );

      // To create an even space string according to type requested
      EV_StrBase( StrFormatEnum             the_enum, unsigned the_length,
                         const char*               the_str );
      EV_StrBase( StrFormatEnum             the_enum, unsigned the_length,
                         const EV_StrBase&  the_str );
      EV_StrBase( StrFormatEnum             the_enum, unsigned the_length,
                         const EV_StrBase<T,!REF>& the_str );

      ~EV_StrBase( void );
      int destroy( void );

      int isNull( void ) const;  // when string is NULL
      int isEmpty( void ) const; // both NULL and "" is empty
      bool hasString( void ) const; // when string is not NULL and not "" (empty)

      operator const char*( void ) const;
      const char* getString( void ) const;
      const char* getSafeString( void ) const; // if NULL, empty ("") is return
      const char* getStringSafe( void ) const; // if NULL, empty ("") is return
      unsigned length( void ) const;
      char operator[]( int the_index ) const;

      EV_StrBase& operator=( const char* the_str );
      EV_StrBase& operator=( const EV_StrBase& the_str );
      EV_StrBase& operator=( const EV_StrBase<T,!REF>& the_str );

      // Copy the string given, starting from the_start, upto the_num characters
      // When the_start is beyond the length of string, string will be destroyed
      // In copy( EVStrBase ), and copy itself, ie abc.copy( abc, 3 ), and if
      // the number given is between 0 and length, then the string will be
      // reduced to that size. 
      int copy( const char* the_str, int the_num = -1, unsigned the_start = 0 );
      int copy( const EV_StrBase& the_str, int the_num = -1,
                unsigned                 the_start = 0 );
      int copy( const EV_StrBase<T,!REF>& the_str, int the_num = -1,
                unsigned                  the_start = 0 );

      int operator==( const char* the_str ) const;
      int operator==( const EV_StrBase& the_str ) const;
      int operator==( const EV_StrBase<T,!REF>& the_str ) const;

      int operator!=( const char* the_str ) const;
      int operator!=( const EV_StrBase& the_str ) const;
      int operator!=( const EV_StrBase<T,!REF>& the_str ) const;

      int operator>( const char* the_str ) const;
      int operator>( const EV_StrBase& the_str ) const;
      int operator>( const EV_StrBase<T,!REF>& the_str ) const;

      int operator>=( const char* the_str ) const;
      int operator>=( const EV_StrBase& the_str ) const;
      int operator>=( const EV_StrBase<T,!REF>& the_str ) const;

      int operator<( const char* the_str ) const;
      int operator<( const EV_StrBase& the_str ) const;
      int operator<( const EV_StrBase<T,!REF>& the_str ) const;

      int operator<=( const char* the_str ) const;
      int operator<=( const EV_StrBase& the_str ) const;
      int operator<=( const EV_StrBase<T,!REF>& the_str ) const;

      // Compares two strings (either case sensitive or insensitive) according
      // to the ordering of character set.  This returns an integer greater
      // than, equal to, or less then zero.
      int compare( const char*               the_str,
                   bool                      the_case_sensitive = true ) const;
      int compare( const EV_StrBase&  the_str,
                   bool                      the_case_sensitive = true ) const;
      int compare( const EV_StrBase<T,!REF>& the_str,
                   bool                      the_case_sensitive = true ) const;

      // Compares two strings (either case sensitive or insensitive) according
      // to the ordering of character set.  This returns an integer greater
      // than, equal to, or less then zero.  The "the_num" argument compares the
      // number of characters from both strings.
      int compareNChar( const char*               the_str, int the_num,
                        bool                      the_case_sensitive = true ) const;
      int compareNChar( const EV_StrBase&  the_str, int the_num,
                        bool                      the_case_sensitive = true ) const;
      int compareNChar( const EV_StrBase<T,!REF>& the_str, int the_num,
                        bool                      the_case_sensitive = true ) const;

      EV_StrBase& operator+=( const char* the_str );
      EV_StrBase& operator+=( const EV_StrBase& the_str );
      EV_StrBase& operator+=( const EV_StrBase<T,!REF>& the_str );

      // Concatenate the string given, starting from the_start, upto the_num characters
      EV_StrBase& concat( const char* the_str, int the_num = -1,
                                 unsigned    the_start = 0 );
      EV_StrBase& concat( const EV_StrBase& the_str,
                                 int                      the_num = -1,
                                 unsigned                 the_start = 0 );
      EV_StrBase& concat( const EV_StrBase<T,!REF>& the_str,
                                 int                       the_num = -1,
                                 unsigned                  the_start = 0 );

      // Any of the argument to this that is of EV_StrBase type need to cast to
      // const char* or call getSafeString().
      int sprintf( const char* the_fmt, ... );
      int vsprintf( const char* the_fmt, va_list& the_list );

      // Concatenate (append) a v/sprintf generated string 
      int concatSprintf( const char* the_fmt, ... );
      int concatVsprintf( const char* the_fmt, va_list& the_list );

      // Insert the string given at the start location specified.
      // If the_start = 0,          my_string = the_str + my+string
      // If the_start >= my length, my_string = my_string + the_str
      int insert( unsigned the_start, const char* the_str );
      int insert( unsigned the_start, const EV_StrBase& the_str );
      int insert( unsigned the_start, const EV_StrBase<T,!REF>& the_str );

      // Replace the index given with the char given, this will be done if and
      // only if the index is within the range, and return the index is able to
      // do a replace of a character, otherwise -1 is returned for failure
      // When replacing NULL char, the length of the string will be truncated.
      int replace( unsigned the_index, const char the_chr );

      // Replace the index given with the string given, this will be done if and
      // only if the index is within the range.  The "the_num" argument is the
      // maximum number of characters that will be replaced.  Upon success, the
      // length of string is returned, otherwize -1 is return.
      // If the_index = my length, my_string = my_string + the_str
      // If the_index = 0,         my_string = the_str
      int replace( unsigned the_index, const char* the_str, int the_num = -1 );
      int replace( unsigned the_index, const EV_StrBase& the_str,
                   int      the_num = -1 );
      int replace( unsigned the_index, const EV_StrBase<T,!REF>& the_str,
                   int      the_num = -1 );

      // Strip all the occurrence of the char given, starting at the_start.
      // This will be done if and only if the start is within the range.  Upon
      // success, the number of char being removed will be returned, otherwise -1.
      int stripAll( const char the_chr, unsigned the_start = 0 );

      // Number of characters from the end of string to be removed.
      // So zero char means just leave the string alone, dont remove any
      // Ex: 'ABCDEF', removeTail(2), then result will be 'ABCD'
      // If the num >= length, the string becomes empty.  Upon success, 1 is
      // returned, otherwize zero.
      int removeTail( unsigned the_num );

      // Taking away num chars from the head of the string
      // Ex: 'ABCDEF', removeHead(2), then result will be 'CDEF'
      // If the num >= length, the string becomes empty.  Upon success, 1 is
      // returned, otherwize zero.
      int removeHead( unsigned the_num );

      // Taking away num chars from the_start position.
      // Ex: 'ABCDEF', removeSection( 2, 0 ), result: 'ABCDEF'
      // Ex: 'ABCDEF', removeSection( 2, 3  ), result: 'ABF'
      // Ex: 'ABCDEF', removeSection( 0, 7  ), result: NULL
      int removeSection( unsigned the_start, unsigned the_num );

      // Resize the string length to that num chars
      // Ex: 'ABCDEF', truncate(2), then result will be 'AB'
      // Upon success, 1 is returned, otherwize zero.
      int truncate( unsigned the_num );

      // lookup/locate the_chr within the string starting at the_start.
      // If the_reverse, will look from the back of the string, and the_start is
      // the position counting from the end of string.
      bool found( const char the_chr, unsigned the_start = 0,
                  bool       the_reverse = false ) const;
      int locate( const char the_chr, unsigned the_start = 0,
                  bool       the_reverse = false ) const;

      // Lookup/locate the string given and return true/position when found.
      // False/-1 means not found.  The default case sensitive for lookup is
      // false, where as for locate is true.
      bool found( const char* the_str, unsigned the_start = 0,
                  bool        the_case_sensitive = false ) const;
      bool found( const EV_StrBase& the_str, unsigned the_start = 0,
                  bool                     the_case_sensitive = false ) const;
      bool found( const EV_StrBase<T,!REF>& the_str, unsigned the_start = 0,
                  bool                      the_case_sensitive = false ) const;

      int locate( const char* the_str, unsigned the_start = 0,
                  bool        the_case_sensitive = true ) const;
      int locate( const EV_StrBase& the_str, unsigned the_start = 0,
                  bool                     the_case_sensitive = true ) const;
      int locate( const EV_StrBase<T,!REF>& the_str, unsigned the_start = 0,
                  bool                      the_case_sensitive = true ) const;

      // Locate a string (either case insensitive or case sensitive) inside our
      // own string.  The "the_start" parameter changes the offset where we
      // begin looking.  The "the_num" argument changes the number of characters
      // compared from both strings.
      // Return value is the offset of the matched string or -1 for failure.
      int locateNChar( const char* the_str, int the_num, unsigned the_start = 0,
                       bool        the_case_sensitive = true ) const;
      int locateNChar( const EV_StrBase& the_str, int the_num,
                       unsigned                 the_start = 0,
                       bool                     the_case_sensitive = true ) const;
      int locateNChar( const EV_StrBase<T,!REF>& the_str, int the_num,
                       unsigned                  the_start = 0,
                       bool                      the_case_sensitive = true ) const;

      // To replace each char in the string into their appropriate case
      // (upper/lower) starting at the index, if and only if the index is within
      // the range.  The "the_num" argument is the maximum number of characters
      // that will be replaced.  Upon success, the length of string is returned,
      // otherwise -1 is return.
      // NOTES: If the index == 0, no changes will be made to the string.  And
      // when the index < 0, the whole string will be converted.
      int toUpper( unsigned the_index = 0, int the_num = -1 );
      int toLower( unsigned the_index = 0, int the_num = -1 );

      // To presize the string, but the string is still empty
      bool presize( unsigned the_size );

      // Number of reference pointer to the same string
      unsigned getNumReferences( void ) const;

      void DebugDump( int the_indent = 0 ) const;

   private:
      operator char*( void ) const;

      bool requireResize( unsigned the_size ) const;
      std::ptrdiff_t isWithinMyself( const char* the_str ) const;
      unsigned safe_strlen( const char* the_str, int the_size = -1,
                            int         the_max = -1 ) const;

      char* tempDupStr( const char* the_str, int the_size ) const;
      char* disassociateNmakeCopy( void );

      int insert( unsigned the_start, const char* the_str, unsigned the_size,
                  int      the_max );

      int copy( const char* the_str, unsigned the_size, int the_max,
                unsigned    the_start );

      EV_StrBase& concat( const char* the_str, unsigned the_size,
                                 int         the_max,
                                 unsigned    the_start );

      int replace( unsigned the_index, const char* the_str, unsigned the_size,
                   int the_max );

      int locate( const char* the_str,   unsigned the_size,
                  unsigned    the_start, bool     the_case_sensitive,
                  int         the_max ) const;
      int compare( const char* the_str,            unsigned the_size,
                   bool        the_case_sensitive, int      the_max = -1 ) const;

      int repeat( unsigned the_repeat, const char* the_str, unsigned the_size );
      int format( StrFormatEnum the_enum, unsigned the_length,
                  const char*   the_str, unsigned the_size );

      int to_upper( unsigned the_index, int the_max, bool the_upper );

      T           my_string;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************
template<class T, bool REF>
inline
std::ostream& operator<<( std::ostream& os, const EV_StrBase<T,REF>& the_str );

template<class T, bool REF>
inline
EV_StrBase<T,REF> operator+( const char*              the_left,
                             const EV_StrBase<T,REF>& the_right );

template<class T, bool REF>
inline
EV_StrBase<T,REF> operator+( const EV_StrBase<T,REF>& the_left,
                             const char*              the_right );

template<class T, bool REF>
inline
EV_StrBase<T,REF> operator+( const EV_StrBase<T,REF>& the_left,
                             const EV_StrBase<T,REF>& the_right );

#if !defined(PHASE_TMS)
#include <EV_StrBase.cxx>
#endif

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // EV_STRBASE_HXX
