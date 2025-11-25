////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright 1989 by LTX/Trillium,           //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
// 10/6/89 VG - created, entered into SAD         
// 2/8/90  VG - added "screen_check" method for better group selecting preformance
// 2/14/90 VG - made more functions virtual.
// 3/14/90 VG - added method to check rubberbanding state
// 3/15/90 VG - added param to checkRB
// 3/16/90 VG - Added pack, unpack methods for use w/ SM storage
// 3/20/90 VG - changed single letter method parameters to non-single letters
//               because I basically have nothing better to do with my time.
// 4/13/90 VG - added BGO_QUERY define for clearer coding
// 4/23/90 VG - redesigned some internals
// 7/ 8/91 VG - gcm_enh project  
// 7/31/93 VG - made ALL methods virtual for container/point bgo classes
// 8/23/93 MT - add the requisite cloning methods: initializing constructor, deep-copy=
//         also added some get* things for Gcm, Gco pointers needed by deep copy. mft.
// 9/20/93 VG - added virtual DebugDump method
//
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******
//
         
#ifndef _base_graphics_object_hxx_
#define _base_graphics_object_hxx_
        
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include "coord.hxx"
#include "gcm_enh.hxx"
#include "bgo_types.hxx"           

#ifndef DO_SAUILIB
#endif
              
#define BGO_STRING_SIZE 320 // 99182
#define BGO_QUERY -1
#define BGO_MAX_DIM 32000
#define SIZE_OF_IDENTITY 24 // expanded to 24 elements 7/20/90 jrw

#define BGO_TYPE    0
#define BGO_SELECT  1
#define BGO_X       2
#define BGO_Y       3
#define BGO_EX      4
#define BGO_EY      5
#define BGO_FG      6 
#define BGO_BG      7
#define BGO_KEY     8
#define BGO_FONT    9
#define BGO_I10    10
#define BGO_I11    11
#define BGO_I12    12
#define BGO_I13    13
#define BGO_RBFLAG 14
#define BGO_DIRTY  15
#define BGO_16	   16		// expanded to 20 elements 6/18/90 jrw
#define BGO_17	   17
#define BGO_SELECT_DISABLE  18	// added select disable 7/2/90 jrw
#define BGO_19	   19
#define BGO_20	   20		// expanded to 24 elements 7/20/90 jrw
#define BGO_21	   21
#define BGO_22	   22
#define BGO_23	   23

class Bgo // base graphics object 11-15-89 VG
{
   protected:
    int RBx, RBy, RBflag;  // used only for rubberbanding
    int box,boy;           // beautify offsets x,y in rubberbanding
    int identity[SIZE_OF_IDENTITY];  // identity array
    XRectangle Rect[1];    // for select operation and clipping text 
    char* BGOName;         // uncommitted, general purpose string
    COORD *Cso;            // pointer to coordinate system object ... see coord.hxx
    Gcm   *Gcmo;           // pointer to graphics context manager object... see gcm.hxx 
    char  *cxc_name;       // char by char typing name
    int   cxc_mode;        // char by char mode

   public:            

    Bgo( COORD *system, Gcm *GCm  );  // constructor moved to bgo_base.cxx

    Bgo( Bgo& src); // initializing constructor, uses src as a source :)

    Bgo& operator=(Bgo& src); // deeply copies the contents of one Bgo to another
              
    virtual ~Bgo()  // destructor - deallocate string
    {                                        
      if ( BGOName ) free ( BGOName );
      if ( cxc_name ) free ( cxc_name );
      BGOName  = NULL;
      cxc_name = NULL;
      Cso      = NULL;
      Gcmo     = NULL;
    }


    // show  
    //     Input coords are screen relative ( 0,0 to subwX,subwY ), and
    //     are converted to  viewport relative (VPrel).  
    //     target data points are world coord relative (WCrel).
    //     input coords add origin offsets internally.
    //     if any part of the object is visible, it will be displayed
    //     by calling display with the viewport relative coords
    virtual int show  // viewport clipper/displayer
    (  int ox=0,       // VPrel X origin of area to display
       int oy=0,       // VPrel Y origin of area to display
       int fx=BGO_MAX_DIM,    // VPrel X extent of area to display
       int fy=BGO_MAX_DIM     // VPrel Y extent of area to display
    );


    // display
    //    Input coords are passed in as screen relative and the
    //    extents are screen relative, converted to viewport
    //    relative internally
    virtual void display // display method of object 
    (  int x_entry,          // VPrel X origin of area to display
       int y_entry           // VPrel Y origin of area to display
    );                       
                 

    // rubberInit
    //    Starts rubberband operation for a given object, 
    //    it first erases the viewport relative object if the
    //    exist flag = 1 then starts an XOR box screen 
    //    relative, extent vp relative.
    virtual void rubberInit  // start rubberbanding (RB) process
    (  int x_entry,          // VPrel X origin of area to erase
       int y_entry,          // VPrel Y origin of area to erase
       int exist,      // previously created flag
       int snap_x = 1,
       int snap_y = 1
     );
      

    // rubberBand
    //    Continue rubberband operation for a given object 
    //    XOR box screen relative, extent vp relative
    virtual void rubberBand  // RBing
    (   int x_entry,         // VPrel X 
        int y_entry,          // VPrel Y 
        int snap_x = 1,
        int snap_y = 1
    );            


    // rubberEnd
    //    End rubberband operation for a given object 
    //    erases XOR box screen relative, extent vp relative
    //    computes current viewport relative screen position
    //    converts that into world coord points & shows obj.
    virtual void rubberEnd    // complete RB process
    (  int x_entry,          // VPrel X 
       int y_entry,           // VPrel Y 
       int snap_x = 1,
       int snap_y = 1
    );           

    // checkRB
    //    this method returns the value of RBflag, which is used to flag some level 
    //  of rubberbanding. When set, it hides the object from shows ...
    virtual int checkRB ( int setflag );

    // checkDirty()
    // this method sets and returns the dirty bit value
    virtual int  checkDirty( int setDirty ); 

    // xorBox
    //    Draws an XOR perimeter box. input coords are screen relative, that define
    //     a rectangles origin and extents. *** Note that GC2 should be in XOR mode
    //     before calling this method.
    virtual void xorBox  // draws a XOR perimeter box 
    (  int fx,         // VPrel X 
       int fy,         // VPrel Y 
       int ax,         // VPrel X extent
       int ay          // VPrel Y extent
    ); 

    //  Box
    //    Draw a perimeter box input coords are screen relative, that
    //    define a rectangles origin and extents.
    virtual void Box  // draws a perimeter box 
    (  int fx,         // VPrel X 
       int fy,         // VPrel Y 
       int ax,         // VPrel X extent
       int ay          // VPrel Y extent
    ); 
 
    // Erase
    //    Erase an objects area
    //    blast area is computed to be current x,y,ex,ey.
    //    GraphicsExpose event is enabled. This will create 
    //    an Expose event, so whatever may have been underneath
    //    this area can get redrawn via normal expose processing.
    //    *** GraphicsExpose event must be EXPLICITLY set in
    //    the GC to occur !
    virtual void EraseALL  // blasts icon objects space - no coordinate info needed
    (
    );  

    virtual int xPos();   // returns world coordinate x position

    virtual int yPos();   // returns world coordinate y position

    virtual int xExt();   // returns x extent

    virtual int yExt();   // returns y extent

    // setWCXY
    //    inputs are world coordinate relative
    virtual void setWCXY  // set world coordinate position
    (  int wcx,   // set new WC x coord, -1 = ignore
       int wcy    // set new WC y coord, -1 = ignore
    );           

                                             
    // setSize
    //    inputs set objects extents ( in pixels )
    void setSize  // sets object clipping extents 
    (  int xs,    // set new x extent, -1 = ignore
       int ys     // set new y extent, -1 = ignore
    );            
                                 

    // setColors
    //    inputs sets values for  foreground and  background
    //    color indexes which can be applied to a GC ( GCM )
    //    as known color references.
    void setColors  // sets fg and bg color indexes
    (  int fgc,   // set new fg color index, -1 = ignore
       int bgc    // set new bg color index, -1 = ignore
    );  
                                    

    // setSelect
    //    0 = not selected, anything >0 is assumed to be a
    //    selected object. this method always returns the
    //    current selected value.
    //  IF identity[BGO_SELECT_DISABLE] is != 0 then any selects are diabled. 7/2/90 jrw
    virtual int setSelect    // sets/returns selected value
    (  int sel //  = -1  // set new selected value, -1 = ignore
    );               // returns selected value

      
    // setType
    //    this method can set a BGO type so that you can 
    //    later identify its type to possibly call methods     
    //    that dont exist in the base class.
    virtual int setType     // set/return what flavor BGO object this is ..  
    (  int typ      // set new BGO type, -1 = ignore
    );              // returns BGO type
      
                             
    // pt_check    
    //     input is a VP relative point, it is converted to a WC 
    //     point and checked against the objects clip rectangle
    //     returns 1=yes, the pt. is in this object, 0=not inside object.
    virtual int pt_check   // is point within BGO boundry, returns 1=yes, 0=no
    (  int px,     // VPrel X 
       int py      // VPrel Y 
    );
                            
    // area_check
    //     input rectangle is checked to see if it intersects
    //     with the objects clipping rectangle     
    //     returns 1 = rectangles intersect, 0 = no intersection.
    //     ( a Jim Ward Special )
    virtual int area_check   // does object intersect with area ? 1=yes, 0=no
    (   int ox,    // VPrel X 
        int oy,    // VPrel Y 
        int fx,    // VPrel X extent
        int fy     // VPrel Y extent
    );

    // screen_check
    //     input rectangle is checked to see if it intersects
    //     with the objects clipping rectangle in world coordinates    
    //     returns 1 = rectangles intersect, 0 = no intersection.
    //     ( an adapted Jim Ward Special )
    virtual int screen_check   // does object intersect with area ? 1=yes, 0=no
    (   int x1,    // wc X 
        int y1,    // wc Y 
        int x2,    // wc X + X extent
        int y2     // wc Y + Y extent
    );
                                          
    // assign_coord
    //    assigns a coordinate system object to this BGO, which
    //    it needs for the conversion routines ( VP->WC, WC->VP 
    //    VP->Subwindow .. ) and for scaling ( possiblely ). 
    //    *** this object is MANDATORY ! ( but can be changed to 
    //    another COORD ... )
    virtual void assign_coord  // assign a pointer to a coord keeper 
    ( COORD *system 
    );            
    virtual COORD *getCoord() {  return Cso; }                                 

    // assign_gcm
    //    assigns a graphics context manager object to this BGO,
    //    which it needs for GC, font and color index information
    //    to use in X call it will be making
    //    *** this object is MANDATORY ! ( but can be changed to 
    //    another GCM ... )
    virtual void assign_gcm  // assign a pointer to a graphics context manager keeper 
    ( Gcm *gfx 
    );
    virtual Gcm *getGcm() { return Gcmo; }
                  
    // setName
    //    assign a string to the BGO text
    //    input string is dynamically allocated
    virtual void setName  // assign a string to the BGO text
    (
       const char *name 
    );                      

    virtual char* getName (); // returns a pointer to the BGO text

    virtual void setIdentity  // blasts in this BGOs identity array
    (
      int index,  // which 24 element identity array index
      int value   // data value
    );

    virtual int getIdentity // spits out this BGOs identity array
    (
      int index  // which 24 element identity array index
    );
    
    virtual void  set_cxc_name  // set the char by char name
    (
       char *cc_name
    );

    virtual void set_cxc_mode  // set char by char mode
    (
        int which
    );

    virtual int setFont ( int font_number );

    virtual void DebugDump();  // 9-20-93 VG

};

#endif                     
      

