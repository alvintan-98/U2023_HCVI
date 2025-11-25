////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      enVaccessLib_IOStream.hxx
// Created:     Nov 03, 1998
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              11/03/98  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/envif/EAL/enVaccessLib_IOStream.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(ENVACCESSLIB_IOSTREAM_HXX)
#define ENVACCESSLIB_IOSTREAM_HXX

#include "evxa/EVX_Streams.hxx"

// IMPORT -- STANDARD LIBRARIES ************************************************


// IMPORT -- LOCAL LIBRARIES ***************************************************


// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class IOStreamEntry
{
   public:
      IOStreamEntry( const char*      the_name     = 0,
                     const EV_IO_TYPE the_type     = EV_IO_TYPE_BEGIN,
                     IOStreamEntry*   the_prev_ptr = 0,
                     IOStreamEntry*   the_next_ptr = 0 );
      ~IOStreamEntry( void );

      IOStreamEntry* prev_ptr( void ) const;
      IOStreamEntry* next_ptr( void ) const;
      void           set_prev_ptr( IOStreamEntry* the_ptr );
      void           set_next_ptr( IOStreamEntry* the_ptr );

      const char*       get_name( void ) const;
      const EV_IO_TYPE  get_type( void ) const;

      int operator==( const IOStreamEntry& the_info ) const;   // equality
      int operator!=( const IOStreamEntry& the_info ) const;   // inequality
      

   private:
      char*          my_name;
      EV_IO_TYPE     my_type;

      IOStreamEntry* my_prev_ptr;
      IOStreamEntry* my_next_ptr;
}; // class IOStreamEntry */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class IOStreamList
{
   public:
      static IOStreamList* instance( void );
      ~IOStreamList( void );

      unsigned int cardinality( void ) const;
      int is_empty( void ) const;                  // check for empty object
      int is_member( const IOStreamEntry& the_info ) const;
      int is_member( const char* the_name, const EV_IO_TYPE the_type ) const;

      int  add_client( const char* the_name, const EV_IO_TYPE the_type );
      void del_client( const char* the_name, const EV_IO_TYPE the_type );

      const IOStreamEntry* find_client( const char*      the_name,
                                        const EV_IO_TYPE the_type ) const;
      const IOStreamEntry* get_client( unsigned int the_index ) const;

      void display( std::ostream& os ) const;
      void unloading_iostream( void );

   protected:
      IOStreamList( void );

   private:
      unsigned int   my_nodes;
      IOStreamEntry* my_head;
      IOStreamEntry* my_tail;

      static IOStreamList* my_unique_list;       // unique instance
}; // class IOStreamList */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const IOStreamList& the_list );
std::ostream& operator<<( std::ostream& os, const IOStreamList* the_list );

// INLINE DEFINITIONS **********************************************************

inline IOStreamEntry::~IOStreamEntry( void )
{
   if( my_name ) delete[] my_name;
   my_name = 0;
   my_type = EV_IO_TYPE_BEGIN;
} // IOStreamEntry::~IOStreamEntry */

//------------------------------------------------------------------------------
inline IOStreamEntry* IOStreamEntry::prev_ptr( void ) const
{
   return my_prev_ptr;
} // IOStreamEntry::prev_ptr */

//------------------------------------------------------------------------------
inline IOStreamEntry* IOStreamEntry::next_ptr( void ) const
{
   return my_next_ptr;
} // IOStreamEntry::next_ptr */

//------------------------------------------------------------------------------
inline void IOStreamEntry::set_prev_ptr( IOStreamEntry* the_ptr )
{
   my_prev_ptr = the_ptr;
} // IOStreamEntry::set_prev_ptr */

//------------------------------------------------------------------------------
inline void IOStreamEntry::set_next_ptr( IOStreamEntry* the_ptr )
{
   my_next_ptr = the_ptr;
} // IOStreamEntry::set_next_ptr */

//------------------------------------------------------------------------------
inline const char* IOStreamEntry::get_name( void ) const
{
   return ( my_name ? my_name : "" );
} // IOStreamEntry::get_name */

//------------------------------------------------------------------------------
inline const EV_IO_TYPE IOStreamEntry::get_type( void ) const
{
   return my_type;
} // IOStreamEntry::get_type */

//------------------------------------------------------------------------------
inline int IOStreamEntry::operator!=( const IOStreamEntry& the_info ) const
{
   return ( operator==( the_info ) ? 0 : 1 );
} // IOStreamEntry::operator!= */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
inline IOStreamList::IOStreamList( void )
   : my_nodes( 0 ),
     my_head( 0 ),
     my_tail( 0 )
{} // IOStreamList::IOStreamList */

//------------------------------------------------------------------------------
inline unsigned int IOStreamList::cardinality( void ) const
{
   return my_nodes;
} // IOStreamList::cardinality */

//------------------------------------------------------------------------------
inline int IOStreamList::is_empty( void ) const
{
   return (( my_head == 0 ) ? 1 : 0 );
} // IOStreamList::is_empty */

//------------------------------------------------------------------------------

#endif // ENVACCESSLIB_IOSTREAM_HXX
