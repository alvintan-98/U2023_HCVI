////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      SMemString.cxx
// Created:     Mar 12, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/03/12       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <mtplib/ev_iostream.hxx>
#include <SMemString.hxx>

using namespace std;


// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void SMemString::DebugDump( int the_indent ) const
{
   int   len = ( the_indent * 3 ) + 1;
   char* buf = new char[len];
   memset( buf, 0, len );
   for( int ii = 0; ii < the_indent; ++ii )
   {
      int jj = ii * 3;
      buf[jj]   = ' ';
      buf[jj+1] = ' ';
      buf[jj+2] = ' ';
   }

   cout << buf << "  SMemString<" << setw( 8 ) << hex << this << ">; "
        << "Data<" << setw( 8 ) << hex << my_data.dref() << ">; "
        << "Str<0x" << setw( 8 ) << hex << (uintptr_t)getString()
        << dec << ">: ";

   if( !my_data.IsNull() )
      cout << "Len(" << length() << "), Alloc(" << allocated() << "), "
           << "Ref(" << references() << "), String(" << getSafeString() << ")";

   cout << endl;

   if( buf ) delete[] buf;
}

//------------------------------------------------------------------------------
bool SMemString::destruct( void )
{
   if( !my_data.IsNull() )
   {
      if( getData()->my_reference <= 1 ) // the last in the counting
         my_data.free();
      else disassociate();
   }
   if( !my_save.IsNull() ) my_save.free();

   my_data.SetNull();
   my_save.SetNull();
   return true;
}

//------------------------------------------------------------------------------
char* SMemString::resizeNsaveOld( unsigned the_size, bool the_copy )
{
   // 2 or more reference to this, and did not request a copy of the original,
   // so need to disassociate
   if( !my_data.IsNull() && !the_copy && ( getData()->my_reference > 1 ))
      disassociate();

   DataStr* data = getData();
   if( my_data.IsNull() )
   {
      my_data.malloc( sizeof( DataStr ), BASE_SHMINFO );
      data = getData();
      data->my_string.SetNull();
      data->my_length = 0;
      data->my_alloc  = 0;
      data->my_reference = 0;
   }

   if( the_size >= data->my_alloc )
   {
      int new_len = the_size + 1;
      shmptr temp( new_len, BASE_SHMINFO );
      memset( temp.dref(), 0, new_len );

      if( the_copy && !data->my_string.IsNull() )
         memcpy( temp.dref(), data->my_string.dref(), length() );

      if( !isNull() ) my_save = data->my_string;

      data->my_alloc  = new_len;
      data->my_string = temp;
      if( !the_copy ) data->my_length = 0;
   }

   return data->getStr();
}

//==============================================================================
