////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1990 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
//                                                                                // 
//      ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******            //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
//                                                                                // 
//  Module:   xcolor_cell.hxx   -  xcolor_cell class definition file              //
//                                                                                // 
//  Created:  Bala Kulasekaran    Sept 04, 1990                                   //
//                                                                                // 
//  Purpose:  This class (color_cell) implements color selection for              //
//            Xdefault items.                                                     //
//                                                                                // 
//  History:  Rev   Date   Intls  Comments                                        //
//            ---   ------ -----  ----------------------------------------------  //
//            1.0   9/04/90  BK   Initial Implementation                          //
//            2.0   6/21/91  VG   Complete rewrite for Program Resource Objects   //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
       
#ifndef _xdef_bgo_hxx_
#define _xdef_bgo_hxx_

#ifndef _stdlib_h_
#include <stdlib.h>
#endif

#ifndef __string_h
#include <string.h>
#endif

#ifndef _program_resource_object_hxx_
#endif

#ifndef _bgo_matrix_hxx_
#include <bgo_matrix.hxx>
#endif

class xdef_bgo : public Bgo_matrix
{
    protected :

       base_program_resource_object *holder; // mother of all objects...
       
    public :

       xdef_bgo ( COORD *system, Gcm *GCm ) : Bgo_matrix ( system, GCm  )
       {
         holder = NULL;
         identity[BGO_FONT] = 0;
       }

       ~xdef_bgo()  // destructor
       {
       }

       void display ( int x_entry, int y_entry);   // display the object
       void assign_holder ( base_program_resource_object *value );  // attach a PRO object
       base_program_resource_object *get_holder(); // get the PRO object
       void setResourceType ( int value );         // wrappers for PRO object methods
       int  getResourceType ();                    // to identify the PRO (holder) objects type
       char *GetXdefaultString();                  // in xrdb.
       int  setCurrentString( char *value );
       char *getCurrentString();
       void revert_to_default();                   // restores default value of PRO
};     

#endif
