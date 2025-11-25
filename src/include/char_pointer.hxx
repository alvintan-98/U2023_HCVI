////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1993 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _CHAR_POINTER_
#define _CHAR_POINTER_

#ifndef _POINTER_BASE_
#include <pointer_base.hxx>
#endif

class char_pointer : public pointer_base
{
   protected :

    char *alloc_string ( char* string );
    void dealloc_string ( int at_index );

   public :

   char_pointer();
   ~char_pointer();

   void insert_string ( int position, char* string );
   void set_string ( int position, char* string );
   char* get_string ( int position ) const;
   void DebugDump() const;

   char* print();   // for PinGroupEditor application
   void compress_pins();

};

#endif
