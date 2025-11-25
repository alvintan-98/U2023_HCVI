////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      VirtNamePool.hxx
// Created:     Jan 28, 1999
//
// Description: This class is a compressed name pool.  It keeps an array of
//              strings in a contiguous memory with an array of indexes that
//              keep the byte offset from the begining of the name pool to the
//              start of the string of that index. This is done to create arrays
//              of names that can directly be cached to file and back.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/28/99  rst  Initial implementation by rajanee
//              04/03/02  rst  Adding EnVisionSetup for those stand-alone
//                             process but require most of enVision environment.
//______________________________________________________________________________
//
// Definition for member functions for class:
//    constructor       -- creates a VNamePool object.
//
//    destructor        -- destroys a VNamePool object.
//
//    GetName           -- returns the string of the index given.  If the string
//                         is null or the index given is invalid, an empty
//                         string is returned.
//
//    GetOneBigString   -- combines all the string in the pool into one huge
//                         string with NEWLINE separated each string
//
//    AddName           -- returns the position of the string added into the
//                         pool.  This function appends to the end of the pool,
//                         even there is an empty slot within the pool.
//
//    Rename            -- renames the string at the index given with the new
//                         string.  If the index given is out of range (>= 0),
//                         or an empty string at that index, it will add.
//
//    InsertName        -- returns the position where the string is inserted
//                         (the index given).  This function will push all the
//                         strings one index down, even if the index given is an
//                         empty string.
//
//    SqueezeName       -- deletes the string at the index given and squeeze the
//                         array.  Here, the number of strings is reduced.
//
//    DeleteName        -- deletes the string at the index given so it becomes
//                         an empty string (a null string).  Here, the number of
//                         strings is the same as before doing a delete.
//
//    FindEmpty         -- returns the first index of an empty string found.
//                         However, if the start index is given, it will return
//                         the first found index after the starting index.
//
//    FindName          -- returns the index of the found string.  If the
//                         instance is given, it will return the index of the
//                         nth instance found.
//
//    NumNames          -- returns total number of strings in the pool.
//
//    NumIndexAllocated -- returns total number of allocated indexes (current
//                         maximum strings).
//
//    GetIndexArray     -- returns the array of indexes.
//
//    GetNameArray      -- returns the array of strings.
//
//    LastByte          -- returns the last byte in the string array or the next
//                         available string.
//
//    Sort              -- sorts the strings into alphabetically order unless
//                         the reverse is requested.
//
//    ValidIndex        -- returns non-zero if the index given is within the
//                         range.
//
//    operator <<       -- prints out the array of strings.
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/VirtNamePool.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(VIRTNAMEPOOL_HXX)
#define VIRTNAMEPOOL_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <stdlib.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class VNamePool
{
   public:
      VNamePool( void );
      VNamePool( const char* the_strings,       // compressed array of strings
                 const int*  the_indexes,       // array of indexes
                 int         the_array_size );  // num of indexes in the array
      VNamePool( const VNamePool& the_pool );
      ~VNamePool( void );

      int         NumNames( void ) const;   // total strings in the pool
      const int*  GetIndexArray( void ) const;    // array of offset
      const char* GetNameArray( void ) const;     // array of strings
      const char* GetName( int the_index ) const;
      const char* operator[]( int the_index ) const;

      // combine all the string in a name pool into one huge string, with
      // NEWLINE separated each string.
      const char* GetOneBigString( void ) const;

      int  AddName( const char* the_string );

      // will also add string at the_index position if empty
      void Rename( int the_index, const char* the_string );

      // will push all the string and insert the string at that index even at
      // the index, the string is empty.
      int  InsertName( int the_index, const char* the_string );

      void  SqueezeName( int the_index ); // del. & reduce total strings
      void  DeleteName( int the_index );  // del. but don't reduce total string

      int   FindName( const char* the_string, int the_instance = 0 ) const;
	  
      int   ValidIndex( int the_index ) const;
      void  Zap( void );  // will clear all

      // I think these two functions are to be part of the private section.
      // However, the ShmNamePool puts these two as public.
      int  LastByte( void ) const;          // the next available string
      int  NumIndexAllocated( void ) const; // max strings allocated

   private:
      void initialize( const char* the_strings, const int*  the_indexes,
                       int         the_array_size );

      // adding a string to the pool array of strings and return the offset.
      int  adding_strings( const char* the_string );
      int  adding_offset( int the_index, int the_offset );
      int  is_empty_string( int the_index ) const;
      int  NumByteAllocated( void ) const;

      unsigned    my_num_indexes;     // num of valid indexes, number of strings
      unsigned    my_alloc_indexes;   // num of word allocated in indexes array

      int         my_alloc_strings;   // num of bytes allocated in my string
      int         my_next_string;     // byte offset of next available string

      char*       my_strings;         // name pool array of strings
      int*        my_indexes; // ary of indexes into pool pointing at each str
}; // class VNamePool */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
#if defined(PHASE_LTX_COM) || defined(PHASE_SA_TOOLS)
class EnVisionSetup
{
   public:
      static const char* LTXPATH;

      EnVisionSetup( void );
      EnVisionSetup( const char* the_target,  const char* the_customer_dir,
                     const char* the_ltxpath, const char* the_arch_name = NULL,
                     const char* the_tester = NULL );
      ~EnVisionSetup( void );

      const char* get_target( void ) const       { return( my_target ? my_target : "" ); }
      const char* get_tester( void ) const       { return( my_tester ? my_tester : "" ); }
      const char* get_ltxpath( void ) const      { return( my_ltxpath ? my_ltxpath : "" ); }
      const char* get_ld_path( void ) const      { return( my_ld_path ? my_ld_path : "" ); }
      const char* get_ltxhome( void ) const      { return( my_ltxhome ? my_ltxhome : "" ); }
      const char* get_ltx_tester( void ) const   { return( my_ltx_tst ? my_ltx_tst : "" ); }
      const char* get_ltx_sim( void ) const      { return( my_ltx_sim ? my_ltx_sim : "" ); }
      const char* get_arch_name( void ) const    { return( my_arch_name ? my_arch_name : "" ); }
      const char* get_customer_dir( void ) const { return( my_customer_dir ? my_customer_dir : "" ); }

      int is_ltxpath_given( void ) const { return( my_ltxpath && my_ltxpath[0] ); }
      int is_ld_path_given( void ) const { return( my_ld_path && my_ld_path[0] ); }
      int is_ltxhome_given( void ) const { return( my_ltxhome && my_ltxhome[0] ); }
      int is_ltxsim_given( void ) const  { return( my_ltx_sim && my_ltx_sim[0] ); }

      void env_setting( const char the_tester[] );

   private:
      void put_target_name( void ) const;
      void put_envision( void ) const;
      void put_arch( void ) const;
      void put_arch_name( void ) const;
      void put_phase( void ) const;
      void put_customer_dir( void ) const;
      void put_ltxtester( void );

      void put_tester( const char the_tester[] ) const;
      void ltxpath_setup( const char the_tester[] );
      void library_setup( const char the_tester[] ) const;
      EV_RefString adding_customer_path( const EV_RefString the_tester,
                                         const VNamePool&   the_pool,
                                         const EV_RefString the_env_var,
                                         const EV_RefString the_subdir,
                                         int                the_append = 0 ) const;

      char*       my_target;
      char*       my_tester;
      char*       my_customer_dir;
      char*       my_ltx_tst;
      char*       my_ltx_sim;
      char*       my_sim_link;
      char*       my_arch_name;
      const char* my_ltxpath;
      const char* my_ld_path;
      const char* my_ltxhome;

      VNamePool   my_ltxpath_pool;
      VNamePool   my_ld_path_pool;

      static const char* SUN4_ENV;
      static const char* PHASE_TM;
      static const char* LD_PATH;
      static const char* LTXHOME;
}; // EnVisionSetup */
#endif

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const VNamePool& the_pool );
std::ostream& operator<<( std::ostream& os, const VNamePool* the_pool );
#if defined(PHASE_LTX_COM) || defined(PHASE_SA_TOOLS)
std::ostream& operator<<( std::ostream& os, const EnVisionSetup& the_info );
std::ostream& operator<<( std::ostream& os, const EnVisionSetup* the_info );
#endif

// INLINE DEFINITIONS **********************************************************

inline int VNamePool::NumNames( void ) const
{
   return my_num_indexes;
} // VNamePool::NumNames */

//------------------------------------------------------------------------------
inline const int* VNamePool::GetIndexArray( void ) const
{
   return my_indexes;
} // VNamePool::GetIndexArray */

//------------------------------------------------------------------------------
inline const char* VNamePool::GetNameArray( void ) const
{
   return my_strings;
} // VNamePool::GetNameArray */

//------------------------------------------------------------------------------
inline int VNamePool::ValidIndex( int the_index ) const
{
   return(( 0 <= the_index ) && ( the_index < NumNames() ));
} // VNamePool::ValidIndex */

//------------------------------------------------------------------------------
inline int VNamePool::LastByte( void ) const
{
   return my_next_string;
} // VNamePool::LastByte */

//------------------------------------------------------------------------------
inline int VNamePool::NumIndexAllocated( void ) const
{
   return my_alloc_indexes;
} // VNamePool::NumIndexAllocated */

//------------------------------------------------------------------------------
inline int VNamePool::is_empty_string( int the_index ) const
{
   return( ValidIndex( the_index ) ? ( my_indexes[ the_index ] < 0 ) : 1 );
} // VNamePool::is_empty_string */

//------------------------------------------------------------------------------
inline int VNamePool::NumByteAllocated( void ) const
{
   return my_alloc_strings;
} // VNamePool::NumByteAllocated */

//------------------------------------------------------------------------------

#endif // VIRTNAMEPOOL_HXX
