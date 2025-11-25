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

#ifndef _tool_frames_hxx_
#define _tool_frames_hxx_

#include <stdio.h>
#include <stdlib.h>
#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#ifndef _matrix_frame_hxx_
#include <matrix_frame.hxx>
#endif

#ifndef SYMTAB_HXX
#endif

#include "MasterCellList.hxx"

class pinstate_frame : public matrix_frame
{
  protected :

   Widget commandLine;      // id of command line widget
   Widget vScroll;          // id of vertical scrollbar widget
   Widget dArea;            // id of drawing area widget
   EVO_PinState *pinstate_holder;
   PackagePin *flat_lpins[2500];
   int known_num_pins;
   int known_valid_pins;

  public :

   pinstate_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget cmd ); // constructor
   ~pinstate_frame();  // destructor
   void simpleConnect(); 
   void setWindowExtents ( int width, int height, int update_on_shrink = True );
   void clearWindow();
   Widget getVsb() { return vScroll; }
   Widget getDa()  { return dArea; }
   Widget getCmd() { return commandLine; }
   iCOORD *get_coord() { return (local_coord); }
   int DragStart ( int xpos, int ypos, int modifier_key );
   void DropSiteUpdate ( int xpos, int ypos, int modifier_key );
   void setPinstate ( EVO_PinState * );
   EVO_PinState *getPinstate();
   const char *get_pinstate_string( int row, int col, int display_mode );
   void set_pinstate_string( int row, int col, const char *str );
   PackagePin *get_flat_loadpin ( int number );
   PackagePin **get_flatpins();
   void regen_flat_loadpins( Loadboard *lbhead );
   int num_loadpins();
   bgo_frame* userCreateBgo();
};

class special_bgo : public bgo_frame
{

   private:
     int toggle_flag;

   public :

     special_bgo( COORD *system, Gcm *GCm ); 

     ~special_bgo()
      {
      };

     void display ( int x_entry, int y_entry );   // display actual object
     void resetSafe();

};

#endif

