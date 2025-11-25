////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1992 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// started 12-14-92 VG
// static char* CHAR_LIST_HXX = "@(#) 4/27/94 8.3 char_list.hxx LTX";
// updated 1-8-93 VG added grow_list method, changed print_list to DebugDump

#ifndef _char_list_hxx_
#define _char_list_hxx_

#include <stdio.h>

// char_list is a generic container for a pointer array of strings ( char* ).

class char_list
{
   protected :
     int _number_of_entries;
     int _size_of_entries;
     char **_char_entries;
     
   public :
     char_list ( int list_length, int entry_length );
     char_list () {(void)char_list (0, 0);};
    char_list ( char_list &inlist);
    char_list& operator= ( char_list &inlist );
     virtual ~char_list();
     void create_list ( int list_length, int entry_length );
     void clear_list();
     char** get_list();
     char* get_entry ( int index );
     void set_entry ( int index, const char* string_to_copy );
    void delete_entry (int index);
     int list_length();
     int entry_length();
     void sort_list();
     void grow_list( int new_size );  // 1-8-93 VG
     virtual void DebugDump( FILE *file = stderr, int indent = 0); // changed 1-8-93 VG
};


#endif
