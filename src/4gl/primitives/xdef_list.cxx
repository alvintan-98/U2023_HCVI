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
//  Module:   xdef_list.cxx  -   methods for list processing objects            //
//                                                                                //
//  Created:  Val Greene          Jan  02, 1991                                   //
//                &                                                               //
//            Bala Kulasekaran                                                    //
//                                                                                //
//  Purpose:  methods for simple list mgmt upon objects.                          //
//                                                                                //
//  History:  Rev   Date     Intls   Comments                                     //
//            ---   ------   -----   -------------------------------------------  //
//            1.0   01/02/91 BK, VG  Initial Implementation                       //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////


#include "xdef_list.hxx"

pr_node::
~pr_node()
{
  if (pres) delete pres; 
  if ( vxdef ) delete vxdef;
}

void xdef_list :: empty_out(void)
{
  TR_DEBUG0 ( UI_SUPPORT, BIT_21, 0, "xdef_list :: empty_out(void)" );
  while(!empty()) delete header_node->get_next();
}

int  xdef_list :: empty(void)
{
  TR_DEBUG0 ( UI_SUPPORT, BIT_21, 0, "xdef_list :: empty(void) " );
  return( header_node->singular() );
}


void xdef_list::draw_list( int vpw, int vph ) // draw entire viewport
{
  TR_DEBUG0 ( UI_SUPPORT, BIT_21, 0, "xdef_list::draw_list()" );
   pr_node* temp = header_node->get_next();

   while (temp!=header_node)
   {
     if ( temp != NULL )
       if ( temp->get_bgo() != NULL )
         temp->get_bgo()->show( 0, 0, vpw, vph );
     temp = temp->get_next();
   }
}

void xdef_list::redraw_list( int rect, int recl, int recb, int recr ) // redraw after an expose event
{
  TR_DEBUG0 ( UI_SUPPORT, BIT_21, 0, "xdef_list::redraw_list()" );
   pr_node* temp = header_node->get_next();

   while (temp!=header_node)
   {
     if ( temp != NULL )
       if ( temp->get_bgo() != NULL )
         temp->get_bgo()->show( rect, recl, recb, recr );
     temp = temp->get_next();
   }
}


xdef_bgo* xdef_list::find_object(int findx, int findy )     // finds first object that contains findx,findy
{                                                       // reverse direction of search 4/4/90 VG
  TR_DEBUG2 ( UI_SUPPORT, BIT_21, 0, " xdef_list::find_object(%d,%d)", findx,  findy  );
  pr_node* temp = header_node->get_prev();                // now has to search ENTIRE list, but is more intelligent.

  while (temp!=header_node)
  {
    if ( temp->get_bgo() != NULL )
      if ( temp->get_bgo()->pt_check( findx,findy ) == 1 )
         return ( temp->get_bgo() );
    temp = temp->get_prev();
  }
  return ( NULL );  // no takers
}


void xdef_list::geoManager()
{
  TR_DEBUG0 ( UI_SUPPORT, BIT_21, 0, "xdef_list::geoManager() " );
  pr_node* temp = header_node->get_next();
  int i=0;
  int height = 40;
  int width = 250;
  int max_width = 0;
  if ( cc ) width = cc->vpW(); // make it look good ...
  else
  {
     while (temp!=header_node)  // scan max_widths
     {
       if ( temp->get_bgo() != NULL )
       {
         if (  max_width < temp->get_bgo()->GetMaxWidth() )
           max_width = temp->get_bgo()->GetMaxWidth();
       }
       temp = temp->get_next();
     }
  if (  max_width > 0 ) width = max_width; // fallback
  }

  temp = header_node->get_next();
  while (temp!=header_node)  // do sizing...
  {
    if ( temp->get_bgo() != NULL )
    {
       temp->get_bgo()->setSize( width, height );
       temp->get_bgo()->setWCXY( 0,  (i * height));
       i++;
    }
    temp = temp->get_next();
  }
}

void  xdef_list::view_initialize(COORD *the_coord, Gcm *the_gcm )  // 1st exposure of graphics, link resources to xdef_bgos
{
  TR_DEBUG2 ( UI_SUPPORT, BIT_21, 0, " xdef_list::view_initialize(0x%X, 0x%X)", the_coord, the_gcm );
   pr_node* temp = header_node->get_next();
   cc = the_coord;
   gg = the_gcm;
   if ( gg && cc )
   {
      while (temp!=header_node)
      {
        if ( temp->get_res() != NULL ) // have resource object
        {
           if ( temp->get_bgo() != NULL )  // create xdef bgo for it
           {
              xdef_bgo *xb = temp->get_bgo();
              temp->set_bgo (NULL);
              delete xb;
              xb = NULL;
           }
           xdef_bgo *xb = new xdef_bgo ( cc, gg );
           xb->assign_holder ( temp->get_res() ); // link up resource
           xb->setResourceType ( temp->get_res()->GetType() );  // housekeep
           temp->set_bgo( xb );  // assign to pr_node, ready for display
           TR_DEBUG1 ( UI_SUPPORT, BIT_21, 0, " xdef_list::view_initialize() built res-bgo for %s",
                 temp->get_res()->GetXdefaultString() );
        }
        temp = temp->get_next();
      }
   }
}

int xdef_list::element_count()  // number of nodes in the list
{
  TR_DEBUG0 ( UI_SUPPORT, BIT_21, 0, "xdef_list::element_count()" );
  int i = 0;
  pr_node* temp = header_node->get_next();
  while (temp!=header_node)
  {
    if ( temp != NULL ) i++; // just count the damn things !!!! 6-16-92 VG
    temp = temp->get_next();
  }
  return (i);
}

xdef_bgo* xdef_list::get_xdef_bgo( int count )  // number of nodes in the list
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_21, 0, " xdef_list::get_xdef_bgo(%d)", count );
  int i = 0;
  pr_node* temp = header_node->get_next();
  while (temp!=header_node)
  {
    if ( temp->get_bgo() != NULL )
    {
      if ( i == count ) return ( temp->get_bgo() );
      i++;
    }
    temp = temp->get_next();
  }
  return (NULL);
}

base_program_resource_object* xdef_list::get_resource( int count )  // number of nodes in the list
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_21, 0, "xdef_list::get_resource(%d)", count );
  int i = 0;
  pr_node* temp = header_node->get_next();
  while (temp!=header_node)
  {
    if ( temp->get_res() != NULL )
    {
      if ( i == count ) return ( temp->get_res() );
      i++;
    }
    temp = temp->get_next();
  }
  return (NULL);
}


void xdef_list::insert_resource ( base_program_resource_object *resource )  // stuff a resource in 6-1-92 VG
{
  TR_DEBUG0 ( UI_SUPPORT, BIT_21, 0, "xdef_list::insert_resource ()" );
   if ( resource ) // exists ??
   {
      if ( find_resource ( resource->GetXdefaultString() ) == NULL )
      {
         pr_node *trace = new pr_node;  // create new linked list node ...
         if ( trace )
         {
           trace->set_res ( resource );       // assign data
           if ( gg && cc )  // attempt xdef_bgo linkage if visable ?
           {
              if ( trace->get_bgo() == NULL ) // create xdef bgo for it
              {
                xdef_bgo *xb = new xdef_bgo ( cc, gg );
                xb->assign_holder ( resource ); // link up resource
                xb->setResourceType ( resource->GetType() );  // housekeep
                trace->set_bgo( xb );  // assign to pr_node, ready for display
              }
          }
          trace->insert_after( header_node ); // insert in list
        }
     }
      else
       TR_DEBUG1 ( UI_SUPPORT, BIT_21, 0, "xdef_list::insert_resource() Tried to insert duplicate %s",
        resource->GetXdefaultString() );
   }
}

void* xdef_list:: find_resource ( char* resource_xdefault_name )// returns a resource pointer
{					// the basis for the rest of the resource access methods
  TR_DEBUG1 ( UI_SUPPORT, BIT_21, 0, "xdef_list:: find_resource (%s)", resource_xdefault_name);
  pr_node* temp = header_node->get_next();
  while (temp!=header_node)
  {
    if ( temp->get_res() != NULL )
    {
      if ( strcmp ( resource_xdefault_name, temp->get_res()->GetXdefaultString() ) == 0 )
 	return ( temp->get_res() );
    }
    temp = temp->get_next();
  }
  return (NULL); // no founders
}

