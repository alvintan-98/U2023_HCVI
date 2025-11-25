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

#include <char_list_dyn.hxx>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <X11/Intrinsic.h>
#ifndef DO_SAUILIB
#include <tr_typedefs.h>
#else
#include <SaUi_Utility.hxx>
#endif

static char *safe_str_dup(const char *string)
{
    if (string == NULL)
	string = "";
    char *newStr = new char[strlen(string) + 1];
    strcpy(newStr, string);
    return newStr;
}


char_list_dyn::char_list_dyn ( int list_length, int entry_length )
   : _number_of_entries( 0 ),
     _size_of_entries( 0 ),
     _char_entries( NULL ),
    _compound_string( NULL ),
    _string_table( NULL ),
    _charset( XmSTRING_DEFAULT_CHARSET )
{
    // create the empty list
    create_list ( list_length, entry_length );
}

char_list_dyn::char_list_dyn ( char_list_dyn& inlist )  // copy constructor
   : _number_of_entries( 0 ),
     _size_of_entries( 0 ),
     _char_entries( NULL )
{
    create_list ( inlist.list_length(), inlist.entry_length() );
    if( _number_of_entries )
    {
        for( int indx = 0; indx<_number_of_entries; indx++)
        {
            set_entry(indx, inlist.get_entry( indx ) );
        }
    }
}

char_list_dyn& char_list_dyn::operator=( char_list_dyn& inlist ) // assignment/copy operator
{
    if( this != &inlist ) 
    {
    	clear_list();
    	_size_of_entries = inlist.entry_length();
    	_number_of_entries = inlist.list_length();

    	create_list ( _number_of_entries, _size_of_entries );
    	if( _number_of_entries )
    	{
            for( int indx = 0; indx<_number_of_entries; indx++)
    	    {
                set_entry(indx, inlist.get_entry( indx ) );
            }
        }
    }
    return *this;
}

char_list_dyn::~char_list_dyn()
{

    destroy_compound_string();
    destroy_string_table();

    clear_list();
}

void char_list_dyn::create_list ( int list_length, int  )
{
   clear_list();
   _char_entries = NULL;
   _number_of_entries = 0;
   
   if ( list_length > 0 ) // only if there is at least one...
   {
     _number_of_entries = list_length;
     _char_entries = new char *[list_length]; // array of NULL pointers
     memset(_char_entries, '\x0', list_length*sizeof(char*));
   }
}

void char_list_dyn::clear_list()
{
   if ( _char_entries != NULL )
   {
     // delete each of the dynamic strings
     for ( int i=0; i<_number_of_entries; i++ )
     {
        if ( _char_entries[i]  != NULL )
        {
          delete[] _char_entries[i];
          _char_entries[i] = NULL;
        }
     }

     // delete the empty list
     delete[] _char_entries;
     _char_entries = NULL;
   }
   _number_of_entries = 0;  
}

void char_list_dyn::grow_list( int new_size )  // 1/8/93 VG
{
   int i = 0;
   if ( new_size > _number_of_entries ) // only grow the list ...
   {
     char **_temp = new char *[new_size]; // create new list
     memset(_temp, 0, sizeof(char*)*new_size);

     for ( i=0; i < new_size; i++ ) // move in old data
     {
        if( i >= _number_of_entries )
        {
            break;
        }
        if (_char_entries)
        {
            _temp[i] = _char_entries[i];
            _char_entries[i] = NULL;
        }
     }
     
     if( _char_entries ) delete[] _char_entries;
     _char_entries = NULL;
     _char_entries = _temp;            // transfer new list     
     _number_of_entries = new_size;  // update length
   }
}

char *char_list_dyn::get_entry ( int index )
{
   if(( 0 <= index ) && ( index < _number_of_entries ))
   {
       return _char_entries[index];
   }
   return NULL;
}

void char_list_dyn::set_entry ( int index, const char* string_to_copy )
{
   if ( index >= _number_of_entries ) // make list expandable 6-23-93 VG
   {
       grow_list( index+1 ); // be aware thatnumber_of_entries has changed  
   }
   
   if (_char_entries[index] != NULL)
   {
       delete [] _char_entries[index];
       _char_entries[index] = NULL;
   }

   if ( string_to_copy  != NULL )
   {
       _char_entries[index] = safe_str_dup(string_to_copy);
   }
}

void char_list_dyn::delete_entry ( int index)
{
    if ( index < _number_of_entries && _char_entries) 
    {
        if( _char_entries[index] != NULL)
        {
        	delete[] _char_entries[index];
        	_char_entries[index] = NULL;
        }
        // squeeze it
        _number_of_entries--;// guarantees the for loop won't smash past the end
        for ( int i=index; i<_number_of_entries; i++ ) // squeeze the list
        {
            _char_entries[i] = _char_entries[i+1];
        }
    }
}

int char_list_dyn::list_length()
{
  return _number_of_entries;
}

int char_list_dyn::entry_length()
{
  return _size_of_entries;
}

extern "C" 
{
static int sort_compare ( const void *n1, const void *n2 )
{
    //char *m1 = *( char** ) n1;
    //char *m2 = *( char** ) n2;
    const char *m1 = *(const char**)  n1;
    const char *m2 = *(const char**)  n2;
    const char *s1 = ( m1 != NULL ? m1 : "" );
    const char *s2 = ( m2 != NULL ? m2 : "" );
    return ( strcmp ( s1, s2 ) );
}
}

void char_list_dyn::sort_list()
{
  qsort ( (void*)_char_entries, _number_of_entries, sizeof (char*),
     sort_compare );
}

void char_list_dyn::DebugDump(FILE *file, int /*indent*/)
{
   fprintf ( file, "\n\nchar_list_dyn::DebugDump() report\n");
   fprintf ( file, "list 0x%tX has %d entries\n", (uintptr_t)_char_entries, _number_of_entries );
   if ( _char_entries )
   {
      for ( int i = 0; i < _number_of_entries; i++ )
        if ( _char_entries[i] )
          fprintf ( file, "list index %2d = %s\n", i,  EV_NS(_char_entries[i]) );
        else
          fprintf ( file, "list index %2d =  NULL\n", i );
   }
   else
     fprintf ( file, "list is NULL\n" );
}

void char_list_dyn::destroy_compound_string()
{
   if ( _compound_string ) 
   {
      XmStringFree( _compound_string );
      _compound_string = NULL;
   }
}

XmStringTable char_list_dyn::create_string_table()
{
  destroy_string_table();
  // new motif 2.x acceptable code. 6-21-99 VG
  _string_table = new XmString [_number_of_entries ]; // create container
  for ( int i=0; i<_number_of_entries; i++ )
    {
      if (_char_entries[i])
      {
          XmStringCharSet size = _charset != NULL ? _charset : XmSTRING_DEFAULT_CHARSET;
          _string_table[i] = XmStringCreateLtoR ( _char_entries[i], size );
      }
    }
  return _string_table;
}

void char_list_dyn::destroy_string_table()
{
   if ( _string_table ) 
   {
      for( int ii = 0; ii < _number_of_entries; ii++ )
      {
          if( _string_table[ii] ) 
          {
              XmStringFree( _string_table[ii] );
          }
      }
      delete [] _string_table;
      _string_table = NULL;
   }
}

