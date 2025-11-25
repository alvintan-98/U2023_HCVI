//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: SjUi_CharList.hxx
// Created: Nov 22, 1995
// Description:
//

#ifndef CHAR_LIST_HXX
#define CHAR_LIST_HXX 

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

#include <Xm/Xm.h>

// char_list is a generic container for a pointer array of strings ( char* ).

class char_list
{
   protected :
     int _number_of_entries;
     int _size_of_entries;
     char **_char_entries;
     
   public :
     char_list ( int list_length = 1, int entry_length = 0);
     char_list ( char_list &inlist);
     char_list& operator= ( char_list &inlist );
     virtual ~char_list();
     void create_list ( int list_length, int entry_length );
     void clear_list();
     char** get_list();
     char* get_entry ( int index );
     void set_entry ( int index, char* string_to_copy );
     void delete_entry (int index);
     int list_length();
     int entry_length();
     void sort_list();
     static int sort_compare ( const void *n1, const void *n2 );
     void grow_list( int new_size );  // 1-8-93 VG
     virtual void DebugDump( FILE *file = stderr, int indent = 0); // changed 1-8-93 VG
};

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
// started 12-16-92 VG
// static char* CHAR_LIST_XT_HXX = "%Z% %G% %I% %M% LTX"; 
//

// This class is derived from char_list, which is an object that handles an
// array of pointers to strings. This class add conversion methods to put 
// char **data into forms that are consumed by Xt and Motif widgets. It will
// convert char** into a compound_string, which things like labels and message
// dialogs like, and also into an XmStringTable, which listboxes consume. 

class char_list_xt : public char_list
{
   protected :

     XmString _compound_string;
     XmStringTable _string_table;
     XmStringCharSet _charset;

   public :

     char_list_xt ( int list_length, int entry_length );
     ~char_list_xt();
     void destroy_compound_string();
     XmStringTable create_string_table();
     void destroy_string_table();
};

#endif
