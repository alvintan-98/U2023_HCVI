//
// Copyright (C) LTX 1998
//        ALL RIGHTS RESERVED
//
// Author: Val Greene
// Description: Xdefaults dialog support objects
//

#ifndef XDEFAULTS_HXX
#define XDEFAULTS_HXX 

#ifndef BGO_HXX
#include  <bgo_base.hxx> 
#endif

#ifndef GCM_HXX
#include  <X11/Xutil.h>
#include <string.h>
#include  <math.h>
#include <stdio.h>
#include  <malloc.h>
#endif

//  #               #     # ####### ######  #######
//  #               ##    # #     # #     # #
//  #               # #   # #     # #     # #
//  #               #  #  # #     # #     # #####
//  #               #   # # #     # #     # #
//  #               #    ## #     # #     # #
//  ####### ####### #     # ####### ######  #######
//
// This class is a building block of all the ui linked list objects
// static char *SCCS_L_LIST_HXX = "%Z% %G% %I% %M% LTX";

class l_node 
{
  private:
    l_node* prev;
    l_node* next;
    void  make_singular(void); 
    void  insert_at(l_node* place);
    void  set_prev(l_node* new_ptr);
    void  set_next(l_node* new_ptr);

  public:
    l_node(void);
    ~l_node(void);
    int singular(void);
    void insert_before(l_node* place);
    void insert_after(l_node* place);
    void remove(void);
    void swap_with(l_node* other_l_node);
    l_node* get_prev(void);
    l_node* get_next(void);
};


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
// static char *bgo_matrix_hxx_SCCS = "@(#) 8/25/93 8.2 bgo_matrix.hxx LTX";
// NEW SUBCLASS -- BGO_MATRIX 4/23/90 VG
//  designed to live in a matrix, for spreadsheet like applications
//  or where the data magnitude is large.

#define BGO_ROW 10
#define BGO_COL 11
#define BGO_MAX_WIDTH 12
#define BGO_MAX_HEIGHT 13

class Bgo_matrix : public Bgo 
{        
    public: 
    Bgo_matrix( COORD *system, Gcm *GCm ) : Bgo( system, GCm  ) 
    { 
        identity[BGO_ROW] = -1; // row
        identity[BGO_COL] = -1; // col
        identity[BGO_KEY] = -1; // key
        identity[BGO_MAX_HEIGHT] = 20; // default max height
        identity[BGO_MAX_WIDTH] = 60;  // default max width
    }

    ~Bgo_matrix() { ResetRc(); }
 
    void SetMaxExtents ( int width, int height ); // sets the optimum size for geoMgrs
    int GetMaxWidth();  // returns the row index - rows are across from 0 to n.
    int GetMaxHeight();  // returns the col index - cols are down from 0 to n.
    void SetRc ( int row, int col );  // sets the row and column indicies.
    int GetRow();  // returns the row index - rows are across from 0 to n.
    int GetCol();  // returns the col index - cols are down from 0 to n.
    void ResetRc (); // Resets the row and column indicies to -1.

    virtual int show  // viewport clipper/displayer
    ( 
        int ox=0,       // VPrel X origin of area to display
        int oy=0,       // VPrel Y origin of area to display
        int fx=BGO_MAX_DIM,    // VPrel X extent of area to display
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

    virtual int setSelect    // sets/returns selected value
    (
        int sel //  = -1  // set new selected value, -1 = ignore
        );               // returns selected value

    virtual void setName  // assign a string to the BGO text
    (
        char *name 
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
};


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
// static char *xdef_bgo_SCCS = "%Z% %G% %I% %M% LTX";  

class xdef_bgo : public Bgo_matrix
{
    protected:
    base_program_resource_object *holder; // mother of all objects...
       
    public:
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

////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//                                                                                //
//          Confidential and Proprietary.  Copyright 1989 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX reserves all rights, title and interest with respect to copying,          //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//      ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******            //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//  Created:  Val Greene    jun.6, 1992                                           //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// *xdef_list_hxx_SCCS ="%Z% %G% %I% %M% LTX";

class pr_node : public l_node  // the derived class for a linked list
{
   private :
      base_program_resource_object* pres;
      xdef_bgo *vxdef;
   public :
      pr_node(){ pres = NULL; vxdef = NULL; };
      ~pr_node() { if (pres) delete pres; if ( vxdef ) delete vxdef; };
      pr_node* get_next() {  return ( (pr_node*)l_node::get_next()); }
      pr_node* get_prev() {  return ( (pr_node*)l_node::get_prev()); }
      void set_res ( base_program_resource_object *pitem ) { pres = pitem; }
      base_program_resource_object* get_res () { return (pres); }
      void set_bgo ( xdef_bgo *xitem ) { vxdef = xitem; }
      xdef_bgo* get_bgo () { return ( vxdef); }
};
                              


class xdef_list 
{
  protected :
    pr_node* header_node;
    COORD *cc;
    Gcm *gg;

  public : 

   xdef_list(void) 
   {
      header_node = new pr_node; 
      cc = NULL;
      gg = NULL;
   }
   ~xdef_list(void) 
   { 
      empty_out(); 
      delete header_node; 
   }

   // link list operations

   void empty_out(void);
   int empty(void);

   // graphical manifestations 

   void  draw_list ( int vpw = 32000, int vph = 32000 );     // draw entire viewport
   void  redraw_list( int rect, int recl, int recb, int recr ); // redraw after an expose event
   xdef_bgo* find_object( int findx, int findy );  // finds first object in list at findx,findy
   void geoManager(); 

   // List maintenence

   void view_initialize( COORD *the_coord, Gcm *the_gcm );  // 1st exposure of graphics, link resources to xdef_bgos
   int element_count();             // number of nodes in list
   xdef_bgo* get_xdef_bgo( int count );    // get xdef_bgo # count from list
   base_program_resource_object* get_resource( int count );    // get res # count from list
   void insert_resource ( base_program_resource_object *resource );  // stuff a resource in 6-1-92 VG 

   // data access methods

   void* find_resource ( char* resource_xdefault_name ); // returns a resource pointer

};


#endif









