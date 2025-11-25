////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2005 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// static char* CHAR_LIST_DYN_HXX = "@(#) 6/21/2005 char_list_dyn.hxx LTX";

#ifndef _char_list_dyn_hxx_
#define _char_list_dyn_hxx_


#include <Xm/Xm.h>

// char_list_dyn is a generic container for a pointer array of strings ( char* ).
// two differences to char_list 1) Strings are dynamically allocated and 2) the char_list_xt
// XmString and table handling are integrated.

class char_list_dyn
{
   protected :
     int _number_of_entries;
     int _size_of_entries;
     char **_char_entries;

     XmString _compound_string;
     XmStringTable _string_table;
     XmStringCharSet _charset;
     
   public :
     
     // matching char_list functions
     char_list_dyn ( int list_length, int entry_length = 0 );
     char_list_dyn () {(void)char_list_dyn (0, 0);};
     char_list_dyn ( char_list_dyn &inlist);
     char_list_dyn& operator= ( char_list_dyn &inlist );
     virtual ~char_list_dyn();
     void create_list ( int list_length, int entry_length );
     void clear_list();
     char* get_entry ( int index );
     void set_entry ( int index, const char* string_to_copy );
     void delete_entry (int index);
     int list_length();
     int entry_length();
     void sort_list();
     void grow_list( int new_size );  // 1-8-93 VG
     virtual void DebugDump( FILE *file = stderr, int indent = 0); 

     // matching char_list_xt functions
     void set_compound_chatset ( XmStringCharSet char_set ); 
     void destroy_compound_string();
     XmStringTable create_string_table();
     void destroy_string_table();

};


#endif
