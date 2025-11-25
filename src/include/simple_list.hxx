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
//  Module:   simple_list.hxx  -  list processing include file for the            //
//                                 3d plot tool.                                  //
//                                                                                //
//  Created:  Val Greene    Jan 16, 1991                                          //
//                                                                                //
//  Purpose:  include file for the simple Bgo container list.                     //
//                                                                                //
//  History:  Rev   Date     Intls  Comments                                      //
//            ---   ------   -----  --------------------------------------------  //
//            1.0   01/16/91  VG    Initial Implementation                        //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////


#ifndef _simple_list_hxx_
#define _simple_list_hxx_

#ifndef _GNODE_HXX_
#include <gnode.hxx>
#endif

class simple_list
{
  protected :
    gnode* header_node;

  public :

   simple_list(void);

   virtual ~simple_list(void)
   {
      empty_out();
      delete header_node;
   }

   void   insert_top(gnode* a_node_ptr);
   gnode* get_top(void);
   void   empty_out(void);
   int    empty(void);

   virtual void  assign_node( Bgo* the_bgo );
   virtual void  assign_header( Bgo* the_bgo );
   virtual void  draw_list ( int vpw = 32000, int vph = 32000, int hints = 0 );     // draw entire viewport
   virtual void  redraw_list( int rect, int recl, int recb, int recr, int hints = 0  ); // redraw after an expose event
   virtual void  graphics_raise();     // move selected object to place in list above obscurers
   virtual void  graphics_lower();     // move selected object to place in list below obscurers
   virtual void* find_object( int findx, int findy );  // finds first object in list at findx,findy
   virtual int   element_count();             // number of nodes in list
   virtual void* get_element( int count );    // get node # count from list
   virtual void* get_selected_object( int level = 1 );   // gets first selected object in the list
   virtual void* get_selected_type( int bgo_object_type, int select_level = 1 ); // finds selected type object in the list
   virtual void* get_selected_node();         // gets first selected node/bgo in the list
   virtual void  select_bgo(int bgo_object_type, int target_int, int value ); //globally selects a bgo or derived integer
   virtual void  clear_select( int select_level = 1 );        // unselects ALL selected objects in the list
   virtual void  delete_selected_objects();   // deletes ALL selected objects in the list
   virtual void  set_bgo_int( int bgo_object_type, int target_int, int value ); // globally sets a bgo or derived integer
   virtual void* named_object_actions( char *name , int action ); // find, delete, select, based on name, returns obj ptr
   virtual void  extent_max( int *xmax, int *ymax );  // collect maximums

};

#endif









