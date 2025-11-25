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

#include <char_list.hxx>
#include <stdlib.h>
#include <string.h>
#ifndef DO_SAUILIB
#include <tr_typedefs.h>
#else
#include <SaUi_Utility.hxx>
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
       memset( _char_entries[i], '\x0', entry_length );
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
   int i = 0;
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
           memset( _temp[i], '\x0', _size_of_entries );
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

void char_list::set_entry ( int index, const char* string_to_copy )
{
    if ( index >= _number_of_entries ) // make list expandable 6-23-93 VG
      grow_list( index+1 ); // be aware thatnumber_of_entries has changed  

    if ( string_to_copy  != NULL )
    {
        // 102076 08-10-2005 MEM - begin
        // in the odd case that _char_entries[index] is NULL
        if (_char_entries[index] == NULL)
        {
            _char_entries[index] = new char [_size_of_entries];
            memset( _char_entries[index], '\x0', _size_of_entries );
        }
        // Purify sees this as a possible overlap if 
        // string_to_copy is with in  _size_of_entries - 1 of _char_entries[index]
        // that is let string_to_copy point to 0x1480 and be of size 15. Let
        // _char_entries[index] point to 0x1500. If  _size_of_entries - 1 == 1023,
        // then purify warns that this might be an overlap. This code gets around 
        // that problem, but doesn't fix true overlaps.
        int copy_len = strlen(string_to_copy);
        copy_len = (copy_len > ( _size_of_entries - 1))?( _size_of_entries - 1): copy_len;
        strncpy ( _char_entries[index], string_to_copy, copy_len);
	_char_entries[index][copy_len] = '\0'; // 102848
        // 102076 08-10-2005 MEM -- end 
    }
    else { // input is NULL clear string
	// BB 8/96 ... to be really safe...
	if(_char_entries[index] == NULL) 
		_char_entries[index] = new char [_size_of_entries];
        memset( _char_entries[index], '\x0', _size_of_entries );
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

void char_list::sort_list()
{
  qsort ( (void*)_char_entries, _number_of_entries, sizeof (char*),
     sort_compare );
}

void char_list::DebugDump(FILE *file, int /*indent*/)
{
   fprintf ( file, "\n\nchar_list::DebugDump() report\n");
   fprintf ( file, "list %p has %d entries\n", _char_entries, _number_of_entries );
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
