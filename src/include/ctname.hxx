////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1990 by Trillium,            //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// example of a derived graphical object -- a DT pin prototype  12/4/89  VG
// names - X11R4 compiant 4/5/90 VG
// 7/8/91  VG    gcm enhancement project

#ifndef _ctname_hxx_
#define _ctname_hxx_

#ifndef _bgo_matrix_hxx_
#include  <bgo_matrix.hxx>
#endif

#define SPECIAL_COLOR   19

class ctname : public Bgo_matrix
{
   private :
      int disp_mode;        // expr/value
      int fill_color;
      int text_color;
      int border_color;
      int select_color;
      int  top_shadow_color; // index into gcm lut for top shadow color
      int  bottom_shadow_color; // index into gcm lut for bottom shadow color

   public:
	/////////////////////////////////////////////////////
   	ctname( COORD *system, Gcm *GCm ) : Bgo_matrix ( system, GCm  )
   	{
	        setType ( BGO_CTNAME );
        	disp_mode = 0;
		SetMaxExtents(135,20);
        	fill_color = GCM_BLACK;
        	text_color = GCM_WHITE;
		border_color = GCM_BLACK;
		select_color = GCM_WHITE;
         	top_shadow_color = GCM_WHITE;
         	bottom_shadow_color = GCM_BLACK;

		identity[SPECIAL_COLOR] = 0;
       }

	/////////////////////////////////////////////////////
   	~ctname ()
   	 {
	 }

      virtual void set_top_shadow_color ( int index); // set the gcm_lut index for top shadow
      virtual void set_bottom_shadow_color ( int index); // set the gcm_lut index for bottom shadow

	/////////////////////////////////////////////////////
    void display ( int x_entry, int y_entry );   // display actual object


	/////////////////////////////////////////////////////
	void SetTextColor (int color_index)
    {
    //    if (color_index < GCM_MAX_COLORS)
            text_color = color_index;
   //     else
   //         fprintf (stderr,"IN ctname.hxx: invalid color index %d sent to SetTextColor\n",color_index);
    }

	/////////////////////////////////////////////////////
    void SetFillColor (int color_index)
    {
    //    if (color_index <GCM_MAX_COLORS)
            fill_color = color_index;
    //    else
    //        fprintf (stderr,"IN ctname.hxx: invalid color index %d sent to SetFillColor\n",color_index);
    }

	/////////////////////////////////////////////////////
    void SetBorderColor (int color_index)
    {
     //   if (color_index <GCM_MAX_COLORS)
            border_color = color_index;
     //   else
     //       fprintf (stderr,"IN ctname.hxx: invalid color index %d sent to SetBorderColor\n",color_index);
    }

	/////////////////////////////////////////////////////
    void SetSelectColor (int color_index)
    {
     //   if (color_index <GCM_MAX_COLORS)
            select_color = color_index;
     //   else
     //        fprintf (stderr,"IN ctname.hxx: invalid color index %d sent to SetSelectColor\n",color_index);
    }

};

#endif


