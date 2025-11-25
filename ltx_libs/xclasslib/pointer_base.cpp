////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//  started 9-17-93 VG
//  sccs = "@(#) 11/11/93 7.1 pointer_base.cxx LTX"
// This is the base class for an array of pointers to "things". To make it really
// useful, it has to be derived, so that a specific type "thing" can be created and
// destroyed by the array. This class will contain the "thing" independent services.
//
// Revision history:
// 08-11-99   yux    Changed "delete void_ptr" to "delete [] void_ptr" in
//                   function grow_array() to prevent FMM error
// 08-12-99   yux    Rewrote destructor and grow_array(), contract_array()
//                   to properly free memory to prevent MLK


#ifndef SPREADSHEET_HXX 
#include  <spreadsheet.hxx> 
#endif
 
pointer_base::pointer_base()  // constructor
{
   void_ptr = NULL;
   void_ptr_length = 0;
   last_used = 0;
   number_valid = 0;
   grow_by = 5;
}

pointer_base::~pointer_base()  // destructor
{
   // 2004-01-20 jhj  Removed delete of void* during linux port
   delete [] void_ptr;
   void_ptr = NULL;
}

void pointer_base::calculate_internals() // gen last, and # valid
{
   last_used = 0;
   number_valid = 0;  // reset these
   for ( int i=0; i<void_ptr_length; i++ ) // scan array, collect stats
      if ( void_ptr[i] != NULL )
      {
         number_valid++;
         last_used = i;
      }
}

void pointer_base::swap_index ( int index1, int index2 )  // swap pointers
{
   void *temp = void_ptr[index1];          // get ptr 1
   void_ptr[index1] = void_ptr[index2];    // move ptr 2
   void_ptr[index2] = temp;                // move ptr 1
}

void pointer_base::set_grow_size ( int increment ) // sets the grow_by resizing 
{                                                  // increment
   if (increment > 0 )     // value must be greater than 0
     grow_by = increment;  // in order to be replaced.
}

int pointer_base::get_array_length() // returns pointer array size
{
   return void_ptr_length;
}

int pointer_base::get_last()   // get last non-NULL pointer index
{
   return last_used;
}

int pointer_base::get_grow_size()  // returns grow_by 
{
   return grow_by;
}

int pointer_base::get_non_null() // returns number of non-null indexes
{
   return number_valid;
}

int pointer_base::grow_array ( int needed_size )  // request array resize,
{                                                  // factor in grow_by
   int i;
   int return_status = 0;  // no resize occured
   if ( void_ptr == NULL ) // handle trivial case #1, no array created
   {
      void_ptr_length = needed_size + grow_by;  // calc size
      void_ptr = new void* [ void_ptr_length ]; // create pointer array
      for ( i = 0; i< void_ptr_length; i++ )  // initialize
        void_ptr[i] = NULL; 
      calculate_internals();                    // fix other stats
      return_status = ~0;  // resize did occured
   }
   else if ( needed_size + grow_by > void_ptr_length ) // need to resize ?
   {
      void **temp = new void *[ needed_size + grow_by ]; // create new
      for ( i = 0; i< needed_size + grow_by; i++ ) // transfer & unzip
      {
        if ( i < void_ptr_length ) // only transfer oldies
        {
           temp[i] = void_ptr[i];  // transfer contents
           void_ptr[i] = NULL;     // dreference old pointer
        }
        else temp[i] = NULL; // just initialize newies to NULL
      }
      delete [] void_ptr;  // dump old pointer array
      void_ptr = temp;  // take new array
      void_ptr_length = needed_size + grow_by; // update end count
      calculate_internals(); // fix other stats
      return_status = ~0;    // resize did occured
   }
   // else nothing needs to occur, fall thru
   return ( return_status );
}

int pointer_base::contract_array () // get rid of empties at the end of
{                                           //  the array if possible.
   int return_status = 0;  // no resize occured
   if ( last_used + grow_by < void_ptr_length ) // can we contract ?
   {
      void **temp = new void *[ last_used + grow_by ]; // create new
      for ( int i = 0; i< void_ptr_length; i++ ) // transfer & unzip
      {
         if ( i < last_used + grow_by ) // copy only oldies
         {
            temp[i] = void_ptr[i]; // transfer contents
            void_ptr[i] = NULL;    // dreference old pointer
         }
         //else void_ptr[i] = NULL; // just dreference old pointer
      } 
      delete []  void_ptr;  // dump old pointer array
      void_ptr = temp;  // take new array
      void_ptr_length = last_used + grow_by; // update end count
      calculate_internals(); // fix other stats
      return_status = ~0;    // resize did occured
   }
   return ( return_status );
}

void pointer_base::compress_array()  // readjusts indexes so there are no NULLs.
{
   int search = 0, current = 0;
   while ( current < void_ptr_length )  // scan array
   {
      if ( void_ptr[current] == NULL )  // find next non-null, if exists.
      {
         for ( search=current+1; search<void_ptr_length; search++ )
           if ( void_ptr[search] != NULL ) break;  // scan for non-null
         if ( search < void_ptr_length )    // if we didnt fall off the world
           swap_index ( current, search );  // swap it with the null position
      }
      current++; // do the next index
   }
   calculate_internals(); // fix other stats
} 

void pointer_base::invert_array()  // flips valid index smallest to largest.
{
   int last = get_last();            // get last valid pointer
   int half_last = int ( last / 2 ); // rotation point
   for ( int i= 0; i<half_last; i++) // do active ptrs
     swap_index ( i, last-i );       // just swap'm
}

int pointer_base::remove_duplicates() // searches array for duplicate pointers 
{         // and removes duplicates if any are found, returns ~0 if it found
   int return_status = 0;         // any, then internal stats will be updated.
   int search = 0, current = 0;
   while ( current < void_ptr_length )  // scan array
   {
      if ( void_ptr[current] != NULL )  // find next non-null, if exists.
      {
         for ( search=current+1; search<void_ptr_length; search++ )
         {
            if ( void_ptr[search] != NULL )  // scan for non-null
            {
               if ( void_ptr[current] ==  void_ptr[search] ) // match
               {
                  clear_index ( search ); // swat dupe index
                  return_status = ~0;     // found dupe flag set
               }
            }
         }
      }
      current++;  // onward
   }
   if ( return_status ) calculate_internals(); // fix other stats, if ness.
   return ( return_status );
}

int pointer_base::append_array ( pointer_base *append_array ) // append
{                                 // entire array at the end of the local array.
   int return_status = 0;  // no append occured
   if ( append_array )  // check pointer, if none, bail
   {
      int alast = append_array->get_last()+1; // get last valid
      for ( int i = 0; i < alast; i++ ) // insert them on
        insert_index ( get_last()+1+i, append_array->get_index(i) ); 
      return_status = ~0;  // append did occured
   }
   return ( return_status );
}

int pointer_base::merge_array ( pointer_base *append_array, int start_index, 
       int end_index, int place_at )     // more options to merge two arrays
{                           // start_index, end_index refer to append array.
   int return_status = 0;  // no merge occured
   if ( append_array ) // check pointer, if none, bail
   {
      for ( int i = start_index; i < end_index; i++ )
        insert_index ( place_at+i, append_array->get_index(i) ); 
      return_status = ~0;  // merge did occured
   }
   return ( return_status );
}

pointer_base *pointer_base::sub_array ( int from_index, int to_index ) // returns  
{                        // a subsection of the list, copies pointers values only.
    pointer_base *temp = new pointer_base;
    for ( int i = from_index; i < to_index; i++ )
       temp->insert_index ( i - from_index, get_index(i) ); 
    return temp;
}

void *pointer_base::get_index ( int at_index ) // returns void pointer for at_index
{
    if ( at_index >= 0 && at_index < void_ptr_length )
      return void_ptr[at_index];
    else return NULL;
}

const void *pointer_base::get_index ( int at_index ) const // returns void pointer for at_index
{
    if ( at_index >= 0 && at_index < void_ptr_length )
      return void_ptr[at_index];
    return NULL;
}
void pointer_base::set_index ( int at_index, void* pointer )       // replaces
{   // "at_index" with the passed pointer, old contents is overwritten ( lost )
   if ( at_index >= void_ptr_length-1 ) grow_array ( at_index );
   void_ptr[at_index] = pointer;
}

void pointer_base::insert_index ( int at_index, void* pointer ) // inserts
{ // pointer at index with the passed pointer, moves following entries down 1 
   int last = get_last();
   for ( int i = last; i >= at_index; i-- ) // move thre rest down
   {
      void *tmp = get_index(i);
      set_index ( i+1, tmp );
   }
   set_index ( at_index, pointer );
   calculate_internals(); // fix other stats
}

void pointer_base::clear_index ( int at_index )  // disappears "at_index" and
{  // doesnt make any index adjustments. Old contents is overwritten ( lost )
   if ( at_index >= 0 && at_index < void_ptr_length )
      void_ptr[at_index] = NULL;
}
 
void pointer_base::remove_index ( int at_index )  // disappears "at_index" and
{  // adjusts all following entries up one index. 
   if ( at_index >= 0 && at_index < void_ptr_length )
   {
       for ( int i = at_index; i < void_ptr_length-1; i++ )
         set_index ( i, get_index( i+1 ) );
       clear_index ( void_ptr_length-1 );
    }
    calculate_internals(); // fix other stats
}

void pointer_base::move_index ( int at_index, int to_index )  // takes "at_index"
{   // and it inserts it at "to_index", then the array is adjusted to fill holes.
                                             // and pushes all entries down by 1.
   void *temp = get_index (at_index);
   clear_index ( at_index );
   insert_index ( to_index, temp );
   compress_array();
}

void pointer_base::DebugDump()
{
  // 32_to_64_porting
  fprintf ( stderr, "pointer_base::DebugDump(), void_ptr = 0x%tX\n", (uintptr_t)void_ptr );
  fprintf ( stderr, "void_ptr_length = %d, last_used = %d\n", 
    void_ptr_length, last_used );
  fprintf ( stderr, "number_valid = %d, grow_by = %d\n", 
    number_valid, grow_by );
  fprintf ( stderr, "pointer array : \n" );
  for ( int i=0; i<void_ptr_length; i++ )
      fprintf ( stderr, "\tvoid_ptr[%3d] = 0x%tX\n", i, (uintptr_t)void_ptr[i] );
  fprintf ( stderr, "\n" );
}  

//  ####   #    #    ##    #####           #####    ####      #    #    #   #####
// #    #  #    #   #  #   #    #          #    #  #    #     #    ##   #     #
// #       ######  #    #  #    #          #    #  #    #     #    # #  #     #
// #       #    #  ######  #####           #####   #    #     #    #  # #     #
// #    #  #    #  #    #  #   #           #       #    #     #    #   ##     #
//  ####   #    #  #    #  #    # #######  #        ####      #    #    #     #
// a derived pointer base object...
// static char *SCCS = "@(#) 1/10/94 8.2 char_pointer.cxx LTX";

char *char_pointer::alloc_string ( char* string )
{
   if ( string )
   {
      char *temp = new char[ strlen(string) + 2 ];
      strcpy ( temp, string );
      return ( temp );
   }
   else return NULL;
}

void char_pointer::dealloc_string ( int at_index )
{
    if ( get_index ( at_index ) != NULL )
    {
       char* temp = (char*)get_index ( at_index );
       delete temp;
       clear_index ( at_index );
    }
}

char_pointer::char_pointer() : pointer_base ()
{
}

char_pointer::~char_pointer()
{
   for ( int i=0; i<void_ptr_length; i++ )
      dealloc_string(i);
}

void char_pointer::insert_string ( int position, char* string )
{
    if ( get_index(position) != NULL ) dealloc_string ( position );
    insert_index ( position, (void*)alloc_string(string) );
}

void char_pointer::set_string ( int position, char* string )
{
    if ( get_index(position) != NULL ) dealloc_string ( position );
    set_index ( position, (void*)alloc_string(string) );
}
char* char_pointer::get_string ( int position ) const
{
   return ( (char*)get_index(position) );
}

void char_pointer::DebugDump()
{
  // 32_to_64_porting
  fprintf ( stderr, "char_pointer::DebugDump(), void_ptr = 0x%tX\n", (uintptr_t)void_ptr );
  fprintf ( stderr, "void_ptr_length = %d, last_used = %d\n",
    void_ptr_length, last_used );
  fprintf ( stderr, "number_valid = %d, grow_by = %d\n",
    number_valid, grow_by );
  fprintf ( stderr, "pointer array : \n" );
  for ( int i=0; i<void_ptr_length; i++ )
      fprintf ( stderr, "\tvoid_ptr[%3d] = 0x%tX, str = %s\n", 
          i, (uintptr_t)void_ptr[i], get_string(i) );
  fprintf ( stderr, "\n" );
}

char*
char_pointer::print()
{
   int i,j, len;
   char str[4024], add_sub[1024], pinname[1024];
   static char tmp_str[4024];
   char *str_ptr = NULL;

   str[0] = '\0';
   for (i=0; i<number_valid; i++) {
      str_ptr = get_string(i);
      if (i == 0) {
         if (str_ptr[0] == '+') {
            sscanf(str_ptr,"%1023s %1023s", add_sub, pinname);
            strcat(str, pinname);
         }
         else {
            strcat(str, str_ptr);
         }
      }
      else {
         strcat(str, str_ptr);
      }
   }
   j = 0;
   len = strlen(str);
   for (i=0; i<len; i++) {
      if (str[i] != ' ') {
         tmp_str[j++] = str[i];
      }
   }
   tmp_str[j] = '\0';
   return ( (char*)tmp_str );

}

void
char_pointer::compress_pins()
{
   compress_array();
}


// #####     ##     #####    ##             ####     ##     ####   #    #  ######
// #    #   #  #      #     #  #           #    #   #  #   #    #  #    #  #
// #    #  #    #     #    #    #          #       #    #  #       ######  #####
// #    #  ######     #    ######          #       ######  #       #    #  #
// #    #  #    #     #    #    #          #    #  #    #  #    #  #    #  #
// #####   #    #     #    #    # #######   ####   #    #   ####   #    #  ######
//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: data_storage.cxx
// Created: Mar 13, 1998
// Description:
//

cache_data_node::cache_data_node( char_list* list )
{
  string_container = list;
  string_cache_index = string_container->list_length();
  dirty_flag = CDN_EMPTY;
  data_int = 0;
  data_select = 0;
}

cache_data_node::~cache_data_node()
{
  string_container->set_entry( string_cache_index, NULL ); // clear string
  string_cache_index = -1;
  dirty_flag = CDN_EMPTY;
  data_int = 0;
  data_select = 0;
  string_container = NULL;
}

char *cache_data_node::get_string()
{
  return ( string_container->get_entry( string_cache_index ) );
}
void cache_data_node::DebugDump() 
{
  fprintf ( stderr, "\t\tcache_data_node::DebugDump()\n" );
  fprintf ( stderr, "\t\t cdn string = %s\n", (get_string()) ? get_string() : "NULL"  );
  fprintf ( stderr, "\t\t cdn string index= %d\n", string_cache_index );
  fprintf ( stderr, "\t\t cdn data_int = %d\n", data_int );
  fprintf ( stderr, "\t\t cdn data_select = %d\n", data_select );
  fprintf ( stderr, "\t\t cdn dirty_flag = %d\n", dirty_flag );

}

void ui_data_row::dealloc_cdn( int at_index )
{
    if ( get_index ( at_index ) != NULL )
    {
      cache_data_node *nacho = ( cache_data_node*)get_index ( at_index );
      delete nacho;
      clear_index ( at_index );
    }
}

ui_data_row::ui_data_row( char_list* list ) : pointer_base ()
{
  string_container = list;
}

ui_data_row::~ui_data_row()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_cdn(i);
}

void ui_data_row::DebugDump()
{
  // 32_to_64_porting
  fprintf ( stderr, "\tui_data_row::DebugDump(), void_ptr = 0x%tX\n", (uintptr_t)void_ptr );
  fprintf ( stderr, "\tvoid_ptr_length = %d, last_used = %d, ",
    void_ptr_length, last_used );
  fprintf ( stderr, "number_valid = %d, grow_by = %d\n",
    number_valid, grow_by );
  fprintf ( stderr, "\tpointer array : \n" );
 cache_data_node *hotsauce = NULL;
  for ( int i=0; i<void_ptr_length; i++ )
    {
      fprintf ( stderr, "\tvoid_ptr[%3d] = 0x%tX\n", 
          i, (uintptr_t)void_ptr[i] );
      hotsauce = (cache_data_node *)get_index(i);
      if ( hotsauce ) hotsauce->DebugDump();
    }
  fprintf ( stderr, "\n" );
}


void ui_data_cache::dealloc_udr( int at_index )
{
    if ( get_index ( at_index ) != NULL )
    {
       ui_data_row *temp = (ui_data_row *)get_index ( at_index );
       delete temp;
       clear_index ( at_index );
    }
}

ui_data_cache::ui_data_cache()
{
  string_container = new char_list ( 1, 256 );
}

ui_data_cache::~ui_data_cache()
{
  if ( string_container ) delete string_container;
  // 2004-01-20 jhj  Added delete of elements during linux port
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_udr(i);
}

void ui_data_cache::DebugDump()
{
  // 32_to_64_porting
  fprintf ( stderr, "ui_data_cache::DebugDump(), void_ptr = 0x%tX\n", (uintptr_t)void_ptr );
  fprintf ( stderr, "void_ptr_length = %d, last_used = %d, ",
    void_ptr_length, last_used );
  fprintf ( stderr, "number_valid = %d, grow_by = %d\n",
    number_valid, grow_by );
  fprintf ( stderr, "pointer array : \n" );
 ui_data_row *temp = NULL;
  for ( int i=0; i<void_ptr_length; i++ )
    {
      fprintf ( stderr, "void_ptr[%3d] = 0x%tX\n", i, (uintptr_t)void_ptr[i] );
      temp = (ui_data_row *)get_index ( i );
      if ( temp ) temp->DebugDump();
    }
  fprintf ( stderr, "\n" );
}

void  ui_data_cache::set_data_string ( int , int , char * )
{
  // EAL_setxxx ( ... );
}

void  ui_data_cache::set_data_int ( int , int , int  )
{
  // EAL_setxxx ( ... );
}

void  ui_data_cache::set_data_dirty ( int , int , int  )
{
  // EAL_setxxx ( ... );
}

char * ui_data_cache::get_data_string ( int , int )
{
  // EAL_getxxx ()
  return NULL;
}

int  ui_data_cache::get_data_int ( int , int  )
{
  // EAL_getxxx ()
  return -1;
}

int  ui_data_cache::get_data_dirty ( int , int  )
{
  // EAL_getxxx ()
  return -1;
}




// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:




