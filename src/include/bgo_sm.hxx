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
// NEW SUBCLASS -- BGO_SM 4/23/90 VG
//   designed basically for flowtool and devicetool, but can
//   be added to most tools that need additional graphics. Mike
//   has a SM data construct that stores these guys data !!
//   7/8/91  VG    gcm enhancement project 
    
#ifndef _bgo_sm_hxx_
#define _bgo_sm_hxx_
                     
#ifndef _base_graphics_object_hxx_
#include <bgo_base.hxx>
#endif

class Bgo_sm : public Bgo 
{        
   protected :

   public : 
     Bgo_sm( COORD *system, Gcm *GCm ) : Bgo ( system, GCm  ) 
     { 
       identity[BGO_KEY] = -1;
     }

     ~Bgo_sm () 
      {
      }
 
     void SetKey ( int value );       // sets the application key index for general purpose use.
     int GetKey();                    // returns the application key

     virtual int show  // viewport clipper/displayer
     ( 
       int ox=0,       // VPrel X origin of area to display
       int oy=0,       // VPrel Y origin of area to display
       int fx=BGO_MAX_DIM,   // VPrel X extent of area to display
       int fy=BGO_MAX_DIM    // VPrel Y extent of area to display
     );

     virtual void display // display method of object 
     (
       int x_entry,          // VPrel X origin of area to display
       int y_entry          // VPrel Y origin of area to display
     );                       
                 
     virtual void rubberInit  // start rubberbanding (RB) process
     (
       int x_entry,          // VPrel X origin of area to erase
       int y_entry,          // VPrel Y origin of area to erase
       int exist,      // previously created flag
       int snap_x = 1,
       int snap_y = 1
     );
      
     virtual void rubberBand  // RBing
     ( 
        int x_entry,         // VPrel X 
        int y_entry,          // VPrel Y 
        int snap_x = 1,
        int snap_y = 1
     );            

     virtual void rubberEnd    // complete RB process
     (
       int x_entry,          // VPrel X 
       int y_entry,           // VPrel Y 
       int snap_x = 1,
       int snap_y = 1
     );           

     virtual void xorBox  // draws a XOR perimeter box 
     ( 
       int fx,         // VPrel X 
       int fy,         // VPrel Y 
       int ax,         // VPrel X extent
       int ay          // VPrel Y extent
     ); 

     virtual void Box  // draws a perimeter box 
     (
       int fx,         // VPrel X 
       int fy,         // VPrel Y 
       int ax,         // VPrel X extent
       int ay          // VPrel Y extent
     ); 
 
     virtual void setWCXY  // set world coordinate position
     ( 
       int wcx,   // set new WC x coord, -1 = ignore
       int wcy    // set new WC y coord, -1 = ignore
     );           
                                             

     virtual void setSize  // sets object clipping extents 
     (  int xs,    // set new x extent, -1 = ignore
        int ys     // set new y extent, -1 = ignore
     );            
                                 

     virtual void setColors  // sets fg and bg color indexes
     (  int fgc,   // set new fg color index, -1 = ignore
        int bgc    // set new bg color index, -1 = ignore
     );  
                                    

     virtual int setSelect    // sets/returns selected value
     (
        int sel //  = -1  // set new selected value, -1 = ignore
     );               // returns selected value

     virtual void setName  // assign a string to the BGO text
     (
        const char *name 
     );                      

     virtual char* getName (); // returns a pointer to the BGO text
 
     virtual void setIdentity  // blasts in this BGOs identity array
     (
       int index,  // which 16 element identity array index
       int value   // data value
     );

     virtual int getIdentity // spits out this BGOs identity array
     (
       int index  // which 16 element identity array index
     );

     virtual void UpdateSm(); // used for applications ....
};

#endif                     
      

