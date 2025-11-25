//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: SjUi_Charlist.cxx
// Created: Mar 23, 1998
// Description:
//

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
//  started 12-14-92 VG
// static char* CHAR_LIST_SCCS = "@(#) 4/27/94 8.6 char_list.cxx LTX";
//

#ifndef CHAR_LIST_HXX
#include <char_list.hxx>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <X11/Intrinsic.h>
#include <cstdint> 
#endif


char_list::char_list ( int list_length, int entry_length )
   : _number_of_entries( 0 ),
     _size_of_entries( 0 ),
     _char_entries( NULL )
{
    create_list ( list_length, entry_length );
}

char_list::char_list ( char_list& inlist )  // copy constructor
   : _number_of_entries( 0 ),
     _size_of_entries( 0 ),
     _char_entries( NULL )
{
    create_list ( inlist.list_length(), inlist.entry_length() );
    if( _number_of_entries )
      for( int indx = 0; indx<_number_of_entries; indx++)
	set_entry(indx, inlist.get_entry( indx ) );
}

char_list& char_list::operator=( char_list& inlist ) // assignment/copy operator
{
    if( this != &inlist ) {
	clear_list();
	_size_of_entries = inlist.entry_length();
	_number_of_entries = inlist.list_length();
	create_list ( _number_of_entries, _size_of_entries );
	if( _number_of_entries )
	  for( int indx = 0; indx<_number_of_entries; indx++)
	    set_entry(indx, inlist.get_entry( indx ) );
    }
    return *this;
}

char_list::~char_list()
{
  clear_list();
}

void char_list::create_list ( int list_length, int entry_length )
{
   clear_list();
   _size_of_entries = entry_length;
   _number_of_entries = list_length;
   if ( _size_of_entries < 0 ) _size_of_entries = 0;
   if ( _number_of_entries < 0 ) _number_of_entries = 0;
   if ( list_length > 0 ) // only if there is at least one...
   {
     _char_entries = new char *[list_length]; // array of pointers
     for ( int i=0; i<list_length; i++ )
     {
       _char_entries[i] = new char[entry_length]; // make strings
       memset( _char_entries[i], '\x0', entry_length * sizeof( char ));
     }
   }
}

void char_list::clear_list()
{
   if ( _char_entries != NULL )
   {
     for ( int i=0; i<_number_of_entries; i++ )
     {
        if ( _char_entries[i]  != NULL )
        {
          delete[] _char_entries[i];
          _char_entries[i] = NULL;
        }
     }
     delete[] _char_entries;
     _char_entries = NULL;
    _number_of_entries = 0;  // BB 8/96
   }
}

void char_list::grow_list( int new_size )  // 1/8/93 VG
{
   int i;
   if ( new_size > _number_of_entries ) // only grow the list ...
   {
     char **_temp = new char *[new_size]; // create new list
     
     for ( i=0; i < new_size; i++ ) // move in old data
     {
        if( i < _number_of_entries )
        {
           _temp[i] = _char_entries[i];
           _char_entries[i] = NULL;
        }
        else
        {
           _temp[i] = NULL;
           _temp[i] = new char[_size_of_entries];   // make strings
           memset( _temp[i], '\x0', _size_of_entries * sizeof( char ));
        }
     }
     
//      for ( i=_number_of_entries; i<new_size; i++ ) // put in new dummies
//      {
//        _temp[i] = new char[_size_of_entries];   // make strings
//        _temp[i][0] = '\x0';                 // initialize string
//      }

//      for ( i=0; i<_number_of_entries; i++ ) // dump old list
//        _char_entries[i] = NULL;
     if( _char_entries ) delete[] _char_entries;
     _char_entries = NULL;

     _char_entries = _temp;            // transfer new list     

     _number_of_entries = new_size;  // update length
   }
}

char **char_list::get_list()
{
   return _char_entries;
}

char *char_list::get_entry ( int index )
{
   if(( 0 <= index ) && ( index < _number_of_entries ))
      return _char_entries[index];
   return NULL;
}

void char_list::set_entry ( int index, char* string_to_copy )
{
    if ( index >= _number_of_entries ) // make list expandable 6-23-93 VG
        grow_list( index+1 ); // be aware thatnumber_of_entries has changed  

    if ( string_to_copy  != NULL )
       strncpy ( _char_entries[index], string_to_copy, ( _size_of_entries - 1));
    else { // input is NULL clear string
        // BB 8/96 ... to be really safe...
        if(_char_entries[index] == NULL) 
            _char_entries[index] = new char [_size_of_entries];
        memset( _char_entries[index], '\x0', _size_of_entries * sizeof( char ));
/*************
BB 8/96 - setting an entry to NULL followed by re-setting the
same entry later with a value will cause a SEG because we deleted 
it here and didnt' re-alloc it (index < _number_of_entries)
	 if( _char_entries[index] != NULL)
	   delete _char_entries[index];
         _char_entries[index] = NULL;
**************/
     }
}

void char_list::delete_entry ( int index)
{
    if ( index >= _number_of_entries ) return;
    if( _char_entries[index] != NULL)
    {
	delete[] _char_entries[index];
	_char_entries[index] = NULL;
    }
    _number_of_entries--;
    for ( int i=index; i<_number_of_entries; i++ ) // squeeze the list
        _char_entries[i] = _char_entries[i+1];
}

int char_list::list_length()
{
  return _number_of_entries;
}

int char_list::entry_length()
{
  return _size_of_entries;
}
extern "C"{  
  int char_list::sort_compare ( const void *n1, const void *n2 )
  {
    char *m1 = *( char** ) n1;
    char *m2 = *( char** ) n2;
    char *s1 = ( m1 != NULL ? m1 : (char*)"" );
    char *s2 = ( m2 != NULL ? m2 : (char*)"" );
    return ( strcmp ( s1, s2 ) );
  }
} //end extern "C"
void char_list::sort_list()
{
  qsort ( (void*)_char_entries, _number_of_entries, sizeof (char*),
     char_list::sort_compare );
}

void char_list::DebugDump(FILE *file, int )
{
   fprintf ( file, "\n\nchar_list::DebugDump() report\n");
   // 32_to_64_porting
   fprintf ( file, "list %p has %d entries\n", _char_entries, _number_of_entries );
   if ( _char_entries )
   {
      for ( int i = 0; i < _number_of_entries; i++ )
        if ( _char_entries[i] )
          fprintf ( file, "list index %2d = %s\n", i,  _char_entries[i] );
        else
          fprintf ( file, "list index %2d =  NULL\n", i );
   }
   else
     fprintf ( file, "list is NULL\n" );
}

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
// static char* CHAR_LIST_XT_SCCS = "@(#) 8/25/93 8.2 char_list_xt.cxx LTX";
// - Made changes from XtMalloc and XtFree since these calls eventually seem to crash 
// when used in dynamic applications ( such as PatternSequenceTool ). This feature
// is also noted in "Motif Programming, The Essentials...and more", Marshall Brain,
// on page 268 6-25-93 VG
// 

char_list_xt::char_list_xt ( int list_length, int entry_length )
   : char_list ( list_length, entry_length ),
     _compound_string( NULL ),
     _string_table( NULL ),
     _charset( XmSTRING_DEFAULT_CHARSET )
{
}

char_list_xt::~char_list_xt()
{
   destroy_compound_string();
   destroy_string_table();
}
void char_list_xt::destroy_compound_string()
{
   if ( _compound_string ) 
   {
      XmStringFree( _compound_string );
      _compound_string = NULL;
   }
}

XmStringTable char_list_xt::create_string_table()
{
  destroy_string_table();
  // new motif 2.x acceptable code. 6-21-99 VG
  _string_table = new XmString [_number_of_entries ]; // create container
  for ( int i=0; i<_number_of_entries; i++ )
  {
    XmStringCharSet size = _charset != NULL ? _charset : XmSTRING_DEFAULT_CHARSET;
    _string_table[i] = XmStringCreateLtoR ( _char_entries[i], size );
  }
  return _string_table;
}
void char_list_xt::destroy_string_table()
{
   if ( _string_table ) 
   {
      for( int ii = 0; ii < _number_of_entries; ii++ )
         if( _string_table[ii] ) XmStringFree( _string_table[ii] );
     delete [] _string_table;
     _string_table = NULL;
   }
}

