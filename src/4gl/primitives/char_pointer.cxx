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
// started 9-18-93 VG
#define LARGE_STRING 8192 // LTXun09096

#include <char_pointer.hxx>
#ifndef DO_SAUILIB
#include <tr_typedefs.h>
#endif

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
	if (temp)
	{
       delete []temp;
	}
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

void char_pointer::DebugDump() const
{
  fprintf ( stderr, "char_pointer::DebugDump(), void_ptr = 0x%tX\n", (uintptr_t)void_ptr ); // 32_to_64_porting
  fprintf ( stderr, "void_ptr_length = %d, last_used = %d\n",
    void_ptr_length, get_last() );
  fprintf ( stderr, "number_valid = %d, grow_by = %d\n",
    get_non_null(), grow_by );
  fprintf ( stderr, "pointer array : \n" );
  for ( int i=0; i<void_ptr_length; i++ )
      fprintf ( stderr, "\tvoid_ptr[%3d] = 0x%tX, str = %s\n",
          i, (uintptr_t)void_ptr[i], EV_NS(get_string(i)) ); // 32_to_64_porting
  fprintf ( stderr, "\n" );
}


char*
char_pointer::print()
{

   int i = 0;
   int j = 0;
   char str[LARGE_STRING] = "";
   char add_sub[LARGE_STRING] = "";
   char pinname[LARGE_STRING] = "";
   static char tmp_str[LARGE_STRING] = "";
   char *str_ptr = NULL;

   sprintf(str,"%s", "\0");
   for (i=0; i<get_non_null(); i++) {
      str_ptr = get_string(i);
      if (i == 0) {
         if (str_ptr[0] == '+') {
            sscanf(str_ptr,"%8191s %8191s", add_sub, pinname);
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
   for (i=0; i<strlen(str); i++) {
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

