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

#ifndef _char_list_xt_hxx_
#define _char_list_xt_hxx_

#include <char_list.hxx>
#include <stdlib.h>
#include <string.h>

#include <X11/Intrinsic.h>
#include <Xm/Xm.h>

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
     void set_compound_chatset ( XmStringCharSet char_set );
     void destroy_compound_string();
     XmStringTable create_string_table();
     void destroy_string_table();
};

#endif
