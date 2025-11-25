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
//  Module:   levels_bgo.hxx  -  header file for levels bgo class                 //
//                                                                                //
//  Created:  Bala Kulasekaran    Sept 24, 1990                                   //
//                                                                                //
//  Purpose:  This class implements the levels bgo cells used for displaying      //
//            levels sub-components.                                              //
//                                                                                //
//  History:  Rev   Date   Intls  Comments                                        //
//            ---   ------ -----  ----------------------------------------------  //
//            1.0   09/24/90 BK   Initial Implementation                          //
//            1.1   7/8/91  VG    gcm enhancement project                         //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////


#ifndef  _levels_bgo_hxx_
#define  _levels_bgo_hxx_

#define   GRIPPER_WIDTH    16
#define   LEFT_JUSTIFY     1
#define   CENTER_JUSTIFY   2


#ifndef _coord_hxx_
#endif

#ifndef _gcm_enh_hxx_
#endif

#ifndef _bgo_types_hxx_
#endif

#ifndef _base_graphics_object_hxx_
#endif

#ifndef _bgo_matrix_hxx_
#endif

#include <X11/cursorfont.h>

#ifndef _bgo_cell_hxx_
#include <bgo_cell.hxx>
#endif

extern void change_cursor ( Display *dp, Window subwindow, int shape );

class levels_bgo : public bgo_cell
{

   protected :
	   int  top_shadow_color;            // index into gcm lut for top shadow color
	   int  bottom_shadow_color;         // index into gcm lut for bottom shadow color
      int  text_color;                  // index into gcm lut for text color
      int  border_color;                // index into gcm lut for border color
      int  text_justify;                // text justify
      int  special_display;             // special display flag
   public :
      levels_bgo ( COORD *system, Gcm *GCm  ) : bgo_cell( system, GCm )  // constructor
      {
         top_shadow_color = GCM_WHITE;
         bottom_shadow_color = GCM_BLACK;
         text_color     = GCM_BLACK;
         border_color   = GCM_BLACK;
         text_justify   = LEFT_JUSTIFY;
         identity[BGO_FONT] = 0;
         special_display = 0;
      }

      ~levels_bgo ()   // destructor
      {
      }

      virtual void display ( int x_entry, int y_entry);  // display the bgo
      virtual void set_text_justify ( int justify);  // set justify for text
      virtual void set_special_display ( int sd );   // set the special display flag

      virtual int  within_grip_range ( int x_entry );
      virtual int  rubber_set ();
};


#endif
