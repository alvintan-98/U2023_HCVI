////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      enVaccessLib_IOStream.cxx
// Created:     Nov 03, 1998
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              11/03/98  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <strings.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <TestProg.hxx>
#include <dll_method.hxx>

#include <EAL/enVaccessLib_IOStream.hxx>
#include <evxa/ProgramControl.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

IOStreamList* IOStreamList::my_unique_list = 0;

// CLASS IMPLEMENTATION ********************************************************

IOStreamEntry::IOStreamEntry( const char*       the_name,
                              const EV_IO_TYPE  the_type,
                              IOStreamEntry*    the_prev_ptr,
                              IOStreamEntry*    the_next_ptr )
   : my_name( 0 ),
     my_type( the_type ),
     my_prev_ptr( the_prev_ptr ),
     my_next_ptr( the_next_ptr )
{
   if( the_name && the_name[0] )
   {
      my_name = new char[ strlen( the_name ) + 1 ];
      strcpy( my_name, the_name );
   }
} // IOStreamEntry::IOStreamEntry */

//------------------------------------------------------------------------------
int IOStreamEntry::operator==( const IOStreamEntry& the_info ) const
{
   int same = 1;

   if( my_name && ( my_name != the_info.my_name ))
      same = ( strcmp( my_name, the_info.my_name ) == 0 );
   if( !same ) return 0;

   return( my_type == the_info.my_type );
} // IOStreamEntry::operator== */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
IOStreamList* IOStreamList::instance( void )
{
   if( my_unique_list == 0 ) my_unique_list = new IOStreamList();
   return my_unique_list;
} // IOStreamList::instance */

//------------------------------------------------------------------------------
IOStreamList::~IOStreamList( void )
{
   while( my_head )
   {
      IOStreamEntry* killed = my_head;
      my_head               = my_head->next_ptr();
      if( killed ) delete killed;
   }
   my_head  = my_tail = 0;
   my_nodes = 0;
} // IOStreamList::~IOStreamList */

//------------------------------------------------------------------------------
int IOStreamList::add_client( const char* the_name, const EV_IO_TYPE the_type )
{
   if(( the_name == 0 ) || ( the_name[0] == 0 )) return 0;

   IOStreamEntry* data = new IOStreamEntry( the_name, the_type );
   if( data == 0 ) return 0;

   if( my_head )
   {
      data->set_prev_ptr( my_tail );
      my_tail->set_next_ptr( data );
   }
   else
      my_head = data;

   my_tail = data;
   my_nodes++;
   return 1;
} // IOStreamList::add_client */

//------------------------------------------------------------------------------
void IOStreamList::del_client( const char* the_name, const EV_IO_TYPE the_type )
{
   IOStreamEntry* killed = ( IOStreamEntry* )find_client( the_name, the_type );
   if( killed == 0 ) return;

   IOStreamEntry* prev = killed->prev_ptr();
   IOStreamEntry* next = killed->next_ptr();

   if( prev ) prev->set_next_ptr( next ); else my_head = next;
   if( next ) next->set_prev_ptr( prev ); else my_tail = prev;
   my_nodes--;
   delete killed;
} // IOStreamList::del_client */

//------------------------------------------------------------------------------
const IOStreamEntry* IOStreamList::find_client( const char*      the_name,
                                                const EV_IO_TYPE the_type ) const
{
   IOStreamEntry tmp( the_name, the_type, 0, 0 );
   for( IOStreamEntry* ii = my_head; ii; ii = ii->next_ptr() )
      if( tmp == *ii ) return ii;
   return 0;
} // IOStreamList::find_client */

//------------------------------------------------------------------------------
void IOStreamList::display( ostream& os ) const
{
   for( IOStreamEntry* ii = my_head; ii; ii = ii->next_ptr() )
   {
      os.setf( ios::left );
      os << setw( 60 ) << ii->get_name() << ii->get_type() << endl;
      os.unsetf( ios::left );
   }
} // IOStreamList::display */

//------------------------------------------------------------------------------
void IOStreamList::unloading_iostream( void )
{
   ProgramControl* pc = EV_CURTP->GetProgramControlPtr();
   if( pc == 0 ) return;

   while( my_head )
   {
      IOStreamEntry* killed = my_head;
      pc->delClient(( char* )killed->get_name(), killed->get_type() );
      my_head               = my_head->next_ptr();
      if( killed ) delete killed;
   }
   my_head  = my_tail = 0;
   my_nodes = 0;
} // IOStreamList::unloading_iostream */

//==============================================================================
ostream& operator<<( ostream& os, const IOStreamList& the_list )
{
   if( the_list.is_empty() ) return os;

   the_list.display( os );
   return os;
} // overload operator<< for IOStreamList */

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const IOStreamList* the_info )
// PURPOSE: prints out the IOStream list
// RECEIVE: os       - output stream where the list is to be shown.
//          the_info - a list of IOStream information.
{
   if( the_info == 0 ) return os;
   return operator<<( os, *the_info );
} // overload operator<< for IOStreamList */

//==============================================================================
void EAL_addClient( char* the_client, int the_iotype )
{
   if(( the_client == 0 ) || ( the_client[0] == 0 )) return;

   IOStreamList* iostream_list = IOStreamList::instance();
   if( iostream_list == 0 ) return;

   iostream_list->add_client(( const char* )the_client, ( const EV_IO_TYPE )the_iotype );
} // EAL_addClient */

//------------------------------------------------------------------------------
void EAL_delClient( char* the_client, int the_iotype )
{
   if(( the_client == 0 ) || ( the_client[0] == 0 )) return;

   IOStreamList* iostream_list = IOStreamList::instance();
   if( iostream_list == 0 ) return;

   iostream_list->del_client(( const char* )the_client, ( const EV_IO_TYPE )the_iotype );
} // EAL_delClient */

//------------------------------------------------------------------------------
void EAL_prepend_LTXPATH( char* the_path )
{
   prepend_anypath_env_variable( the_path, "LTXPATH" );
} // EAL_prepend_LTXPATH */

//==============================================================================
