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

#ifndef _xdef_list_hxx_
#define _xdef_list_hxx_

#ifndef _GNODE_HXX_
#include "stdio.h"
#include "l_list.hxx"
#endif

#ifndef L_LIST_HXX
#endif

#ifndef _program_resource_object_hxx_
#endif

#ifndef _xdef_bgo_hxx_
#include <xdef_bgo.hxx>
#endif

class pr_node : public l_node  // the derived class for a linked list
{
   private :
      base_program_resource_object* pres;
      xdef_bgo *vxdef;
   public :
      pr_node(){ pres = NULL; vxdef = NULL; };
      ~pr_node(); // moved to xdef_list.cxx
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
   void insert_top(pr_node* a_node_ptr);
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
   void* find_resource ( char* resource_xdefault_name ); // returns a resource pointer

};

#endif









