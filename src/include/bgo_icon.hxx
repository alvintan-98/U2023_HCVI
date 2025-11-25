////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1989 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
//    7/8/91  VG    gcm enhancement project                                       //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
// example of a derived graphical object -- a DT pin prototype  12/4/89  VG    
// example of a derived graphical object -- directory item 1/3/90  VG    

#ifndef _bgo_icon_hxx_
#define _bgo_icon_hxx_

#ifndef _bgo_matrix_hxx_
#include  <bgo_matrix.hxx>           
#endif

#ifndef SYMTAB_HXX
#endif

#ifndef EVO_ICON_HXX
#include <EVO_Icon.hxx>
#endif

#define SPECIAL_COLOR	19

class bgo_icon : public Bgo_matrix  // 8 color icon & text or a line of boxed text
{ 
   private:
	EVO_Icon *ph;	// Color Icon
	int fill_color;
	int select_color;
	int text_color;
	int border_color;
   public:            

	/////////////////////////////////////////////////////

    bgo_icon( COORD *system, Gcm *GCm ) : Bgo_matrix ( system, GCm  ) 
    { 
        setType ( BGO_ICON ); 
	SetMaxExtents(70,70);
	ph = NULL;
	fill_color = GCM_BLACK;
	select_color = GCM_WHITE;
	text_color = GCM_WHITE;
        border_color = GCM_WHITE;
    }

    /////////////////////////////////////////////////////
    ~bgo_icon ()
    {
       ph = NULL;
    }

    /////////////////////////////////////////////////////

	void SetTextColor (int color_index)
	{
		if (color_index < GCM_MAX_COLORS)
			text_color = color_index;
	}

	/////////////////////////////////////////////////////

	void SetFillColor (int color_index)
	{
		if (color_index <GCM_MAX_COLORS)
			fill_color = color_index;
	}

	/////////////////////////////////////////////////////

	void SetSelectColor (int color_index)
	{
		if (color_index <GCM_MAX_COLORS)
			select_color = color_index;
	}

    /////////////////////////////////////////////////////

    	void SetBorderColor (int color_index)
    	{
        	if (color_index <GCM_MAX_COLORS)
            		border_color = color_index;
    	}




	/////////////////////////////////////////////////////

    void display (int x_entry, int y_entry );   // display actual object

};
       
#endif

