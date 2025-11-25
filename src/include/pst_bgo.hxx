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
//  Module:   pst_bgo.hxx  -  header file for pst bgo class                       //
//                                                                                //
//  Created:  Bala Kulasekaran    Oct 17, 1990                                    //
//                                                                                //
//  Purpose:  This class implements the pst bgo cells used for displaying         //
//            pst sub-components.                                                 //
//                                                                                //
//  History:  Rev   Date     Intls  Comments                                      //
//            ---   ------   -----  --------------------------------------------  //
//            1.0   10/17/90  BK    Initial Implementation                        //
//            1.1   09/12/91  GLT   Added rotating text selection                 //
//            1.2   09/18/91  GLT   Added duplication count for zipper table      //
//            1.2   09/10/92  GLT   Deleted contants SHADOW_TOP, SHADOW_BOTTOM    //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef  _pst_bgo_hxx_
#define  _pst_bgo_hxx_

#define   GRIPPER_WIDTH    16
#define   LEFT_JUSTIFY     1
#define   CENTER_JUSTIFY   2

#include <X11/cursorfont.h>
#include <bgo_icon.hxx>

extern void change_cursor ( Display *dp, Window subwindow, int shape );
extern int imin ( int a, int b ); // integer min function
extern int imax (int a, int b ); // integer max function

class  pst_icon : public bgo_icon
{
protected :
	int *matrix_offset;
public :
 	pst_icon (COORD *system, Gcm *gcm, int *offset_ptr) : bgo_icon(system, gcm)
		{
		matrix_offset = offset_ptr;
		}
	~pst_icon () {}
   void display ( int x_entry, int y_entry); 		 // display the bgo
};

class  pst_bgo : public Bgo_matrix
{
   protected :
      int  text_color;       // index into gcm lut for text color
      int  border_color;     // index into gcm lut for border color
      int  top_shadow_color; // index into gcm lut for top shadow color
      int  bottom_shadow_color; // index into gcm lut for bottom shadow color

      int  text_justify;     // text justify
      int  toggle_color;     // index into gcm lut for toggle color
		char **rotation_text;  // pointer to array of text elements to rotate through
		int  rotation_entrys;  // number of entries in the rotation text array
		int  current_rentry;   // current rotation entry
		int  cnt_index;		  // contains either the cnt ( # stop labels) or the index of the seqrow for this stop label
		int  sub_index; 		  // contains the index of the stop label within the seqrow (i.e., stop 1, in seqrow 1)
		int  *matrix_offset;	  // pointer to the x offset for the true_matrix this bgo is contained in.
   public:

   pst_bgo ( COORD *system, Gcm *gcm  ) ; // constructor

   ~pst_bgo ()   // destructor
   {
	if ( rotation_entrys >0)
		{
		for (int count = 0; count<rotation_entrys; count++)
			if (rotation_text[count]) delete rotation_text[count];
		delete rotation_text;
		}
   }
   void display ( int x_entry, int y_entry);  // display the bgo
	  virtual void set_top_shadow_color ( int index); // set the gcm_lut index for top shadow
      virtual void set_bottom_shadow_color ( int index); // set the gcm_lut index for bottom shadow

   void xorBox ( int fx, int fy, int ax, int ay );
   void rubberInit ( int x_entry, int y_entry, int exist,
                     int snap_x=1, int snap_y=1 );
   void rubberBand (  int x_entry, int y_entry, int snap_x=1, int snap_y=1);
   void rubberEnd ( int x_entry, int y_entry, int snap_x=1, int snap_y=1);
};

#endif
