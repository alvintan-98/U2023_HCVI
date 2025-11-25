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
// - Made changes from XtMalloc and XtFree since these calls eventually seem to crash 
// when used in dynamic applications ( such as PatternSequenceTool ). This feature
// is also noted in "Motif Programming, The Essentials...and more", Marshall Brain,
// on page 268 6-25-93 VG
// 

#include <char_list_xt.hxx>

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

