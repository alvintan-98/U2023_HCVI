////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// started 2-9-95 VG

#ifndef _cat_frame_hxx_
#define _cat_frame_hxx_


#ifndef _matrix_frame_hxx_
#include <matrix_frame.hxx>
#endif

#ifndef _bgo_frame_hxx_
#endif
#include <char_list_xt.hxx>
#include "NewFlow.hxx"

#include <map>

class cat_frame : public matrix_frame
{
  private :

	std::map< int, int> prevRow;

  protected :

   EVO_FlowNode *local_flownode;
   Widget vScroll;    // id of vertical scrollbar widget
   Widget hScroll;    // id of horizontal scrollbar widget
   Widget dArea;      // id of drawing area widget
   char_list_xt *Specs; // local spec name cache
   EVO_Spec *cache_spec;
   int cache_spec_col;  // simple cache to improve performance 2-12-95 VG

  public :

   cat_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb ); // constructor
   ~cat_frame();  // destructor

   void simpleConnect();   // the one that connects UIF to bins
   void setWindowExtents ( int width, int height, int update_on_shrink = True );
   void clearWindow();  // convience method
   bgo_frame* userCreateBgo();
   iCOORD *get_coord() { return (local_coord); }
   Gcm *get_local_gcm () { return ( local_gcm ); }  // 2-1-95 VG

   void set_flownode ( EVO_FlowNode *floptr );
   EVO_FlowNode *get_flownode() { return local_flownode; }

   const char *get_string ( int app_row, int app_col ); // 9-22-93 VG

   EVO_Spec* get_column_spec ( int app_col ); // 9-24-93 VG
   char* get_row_categorynumber ( int app_col, int app_row ); // 9-24-93 VG

   static void scroll_horiz ( Widget scrollbar, XtPointer client, XmScrollBarCallbackStruct *call );
   static void scroll_vert ( Widget scrollbar, XtPointer client, XmScrollBarCallbackStruct *call );
   static void x_events_cat ( Widget drawingArea, XtPointer client, XEvent *event );  // bgo-like event handler

   void recache_specs();

   int getRow(int key) //get Category by Spec Name SPR 139008
   {
	   if (prevRow.find(key) != prevRow.end()) {
		   return prevRow[key];
	   }
	   return -1;
   }
   void setRow(int key, int value) // set map SPR 139008
   {
	   prevRow[key] = value;
   }

   void clearPrevRow() // Clear map when click on Clear All SPR 139008
   {
	   prevRow.clear();
   }

   int isSelectedColCat( int row, int col );  // 2-12-95 VG
   void changeColSelect( int row, int col ); // 2-12-95 VG
   Widget getVsb() { return vScroll; }   // returns internal vsb widget reference
   Widget getHsb() { return hScroll; }   // returns internal hsb widget reference
   Widget getDa()  { return dArea; }     // returns internal drawingArea widget reference
};

#endif
