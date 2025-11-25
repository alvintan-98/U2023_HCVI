////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
// 4-3-93, 6-2-93 VG
// 1-11-94 VG added qualifyDragSelection() for matrix_frame drag and drop

#ifndef _bgo_frame_hxx_
#define _bgo_frame_hxx_

#include <bgo_base.hxx>


#define BGO_LABEL_LENGTH 320 // 99182
#define BGO_FRAME_TYPE  2112

#define NO_RESIZE_ZONE   0
#define LEFT_RESIZE_ZONE 1
#define TOP_RESIZE_ZONE  2
#define RIGHT_RESIZE_ZONE 4
#define BOTTOM_RESIZE_ZONE 8
#define CAPTURE_ZONE_SIZE 10

//#define BGO_TYPE    0
//#define BGO_SELECT  1
//#define BGO_X       2
//#define BGO_Y       3
//#define BGO_EX      4
//#define BGO_EY      5
//#define BGO_FG      6
//#define BGO_BG      7
#define BGO_SAFE      BGO_KEY
//#define BGO_FONT    9
#define BGO_APP_ROW   BGO_I10
#define BGO_APP_COL   BGO_I11
#define BGO_VIEW_MODE BGO_I12 
//#define BGO_I13    13
//#define BGO_RBFLAG 14
//#define BGO_DIRTY  15
#define BGO_ICON_WIDTH  BGO_16
#define BGO_ICON_HEIGHT BGO_17 
//#define BGO_SELECT_DISABLE 18
//#define BGO_19     19
//#define BGO_20     20
//#define BGO_21     21
//#define BGO_22     22
//#define BGO_23     23


class bgo_frame : public Bgo
{        
   protected :

     char buffer[BGO_LABEL_LENGTH];
     Pixmap local_pixmap;

   public : 

     bgo_frame( COORD *system, Gcm *GCm ); //moved to bgo_frame.cxx

     virtual ~bgo_frame() 
     { 
        local_pixmap = None;
     }

 // initializing constructor
     bgo_frame( bgo_frame& src); //moved to bgo_frame.cxx

     bgo_frame& operator=(bgo_frame& src); // deep copy operator

     virtual void display ( int x_entry, int y_entry );   // display actual object 
     virtual void configureBgo ( int xpos = -1, int ypos = -1, int width = 0, int height = 0 ); // for layout
     virtual void resizeBgo ( int width = 0, int height = 0 ); // for layout 
     virtual void moveBgo ( int xpos = -1, int ypos = -1 );    // for layout 
     virtual void labelString ( const char *string = NULL );
     virtual char* getLabelString();
     virtual void setPixmap ( Pixmap pixmap = None, int width = 0, int height = 0 );
     virtual Pixmap getPixmap();
     virtual void setValueExpr ( int mode = 0 ); 
     virtual int getValueExpr ();
     virtual void setAppRow( int row = -1 );
     virtual int getAppRow();
     virtual void setAppCol( int column = -1 );
     virtual int getAppCol();
     virtual void setAppCoord ( int row = -1, int column = -1 );
     virtual void setSafe();
     virtual void resetSafe();
     virtual int getSafe(); 
     virtual int reportResizeZone ( int x_pixel = 0, int y_pixel = 0 );
     virtual int getIconWidth();
     virtual int getIconHeight();
     virtual int qualifyDragSelection( int x_pixel = 0, int y_pixel = 0 ); // 1-11-94 VG 
     virtual bool isInCoord ( int row, int column );//AA.

};
                              
#endif
