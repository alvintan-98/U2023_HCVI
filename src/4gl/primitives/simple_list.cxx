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
//  Module:   simple_list.cxx  -   methods for list processing objects            //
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


#include "simple_list.hxx"

simple_list ::simple_list(void)
{
      header_node = new gnode;
}

void   simple_list :: empty_out(void)
{
  while(!empty())
    delete header_node->get_next();
}

int    simple_list :: empty(void)
{
  return( header_node->singular() );
}

void simple_list :: assign_node( Bgo* the_bgo )
{
   if ( the_bgo )
   {
      gnode *trace = new gnode;  // create new linked list node ...
      if ( trace )
      {
        trace->bgo = the_bgo;                 // assign to LL
        trace->insert_after(header_node);
      }
   }
}

void simple_list :: assign_header( Bgo* the_bgo )
{
   if ( the_bgo )
   {
      gnode *trace = header_node;  // create new linked list node ...
      if ( trace )
        trace->bgo = the_bgo;                 // assign to LL
   }
}

void  simple_list::extent_max( int *xmax, int *ymax )  // collect maximums  12/7/90 VG
{
   gnode* temp = header_node->get_next();

   if ( temp != NULL )
   {
     while (temp!=header_node)
     {
       if ( temp != NULL )
         if ( temp->bgo != NULL )
         {
           if ( (temp->bgo->xPos() + temp->bgo->xExt()) > *xmax )
               *xmax = temp->bgo->xPos() + temp->bgo->xExt();
           if ( (temp->bgo->yPos() + temp->bgo->yExt()) > *ymax )
              *ymax = temp->bgo->yPos() + temp->bgo->yExt();
         }
       temp = temp->get_next();
     }
   }
}


void simple_list::draw_list( int vpw, int vph, int /*hints*/ )                                     // draw entire viewport
{
   gnode* temp = header_node->get_next();

   while (temp!=header_node)
   {
     if ( temp != NULL )
       if ( temp->bgo != NULL )
         temp->bgo->show( 0, 0, vpw, vph );
     temp = temp->get_next();
   }
}


void simple_list::redraw_list( int rect, int recl, int recb, int recr, int /*hints*/ ) // redraw after an expose event
{
   gnode* temp = header_node->get_next();

   while (temp!=header_node)
   {
     if ( temp != NULL )
       if ( temp->bgo != NULL )
         temp->bgo->show( rect, recl, recb, recr );
     temp = temp->get_next();
   }
}


void* simple_list::find_object(int findx, int findy )     // finds first object that contains findx,findy
{                                                       // reverse direction of search 4/4/90 VG
  gnode* temp = header_node->get_prev();                // now has to search ENTIRE list, but is more intelligent.

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->pt_check( findx,findy ) == 1 )
         return ( temp->bgo );

    temp = temp->get_prev();
  }

  return ( NULL );  // no takers
}


void* simple_list::get_selected_object( int select_level )     // finds first selected object in the list
{                                          // reverse this one too...
  gnode* temp = header_node->get_prev();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) == select_level ) return ( temp->bgo );  // return selected object
    temp = temp->get_prev();
  }

  return (NULL);  // no takers
}

void* simple_list::get_selected_node() // finds first selected "node" in the list -- Used in gfx raise and lower!!!
{
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) > 0 ) return ( temp );  // return selected node
    temp = temp->get_next();
  }
  return (NULL);  // no takers
}


void* simple_list::get_selected_type( int bgo_object_type, int select_level )  // finds  selected type object in the list
{
  gnode* temp = header_node->get_prev();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) == select_level )
         if ( temp->bgo->setType(BGO_QUERY) == bgo_object_type )
            return ( temp->bgo );  // return selected object
    temp = temp->get_prev();
  }

  return (NULL);  // no takers
}


void simple_list::delete_selected_objects()  // deletes ALL selected objects in the list
{
  gnode *temp = header_node->get_next();
  gnode *tprev = NULL;
  Bgo *tbgo = NULL;

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) > 0 )
      {
          tbgo = (Bgo*)temp->bgo; // dump gfx object
          temp->bgo = NULL;       // null out LL reference
          tprev = temp->get_prev();   // hold prev pointer
          delete temp;            // remove LL node ??
          temp = tprev;
          tbgo->EraseALL(); // erase offending object
          if ( tbgo ) delete tbgo;  // call BGO destructor
      }
    temp = temp->get_next();
  }
  draw_list();
}

void* simple_list::named_object_actions( char *name , int action ) // find, delete, select, based on name, returns obj ptr
{
  gnode *temp = header_node->get_next();
  gnode *tprev = NULL;
  Bgo *tbgo = NULL;

  if ( !name ) return (NULL);

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
     if ( temp->bgo->getName() )
      if ( strcmp ( name, temp->bgo->getName()) == 0 ) // matched, qualified to delete
      {
         switch ( action )
         {
            case 1 : // select
                temp->bgo->setSelect(1);
                return ((void*) temp->bgo );
            case 2 : // unselect
                temp->bgo->setSelect(0);
                return ((void*) temp->bgo );
            case 3 : // delete
                tbgo = (Bgo*)temp->bgo;   // dump gfx object
                temp->bgo = NULL;         // null out LL reference
                tprev = temp->get_prev(); // hold prev pointer
                delete temp;              // remove LL node ??
                temp = tprev;
                if ( tbgo ) delete tbgo;  // call BGO destructor
                return ( NULL );
            default :  // return objs pointer
                return ((void*) temp->bgo );
          }
      }
    temp = temp->get_next();
  }
  return NULL;
}


void simple_list::clear_select( int select_level )  // unselects ALL levels of  selected objects in the list
{
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) == select_level )
         temp->bgo->setSelect (0);
    temp = temp->get_next();
  }

}

int simple_list::element_count()  // number of nodes in the list
{
  int i = 0;
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL ) i++;
    temp = temp->get_next();
  }
  return (i);
}

void* simple_list::get_element( int count )  // number of nodes in the list
{
  int i = 0;
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
    {
      if ( i == count ) return ( temp->bgo );
      i++;
    }
    temp = temp->get_next();
  }
  return (NULL);
}


void  simple_list::graphics_raise()   // move selected object to place in list above obscurers
{
  gnode *trace = NULL, *selected = NULL;

  trace = header_node->get_prev();  // find last obscurer object
  if ( trace )
  {
    selected = (gnode*)get_selected_node();     // finds first selected object in the list
    if ( selected )
      selected->swap_with ( trace );
  }
}


void  simple_list::graphics_lower()   // move selected object to place in list below obscurers
{
  gnode *trace = NULL, *selected = NULL;

  trace = header_node->get_next();  // find last obscurer object
  if ( trace )
  {
     selected = (gnode*)get_selected_node();     // finds first selected object in the list
     if ( selected )
       selected->swap_with ( trace );
  }
}

void simple_list::set_bgo_int(int /*bgo_object_type*/, int target_int, int value  ) // globally sets a bgo or derived integer
{
  gnode *trace = NULL;

     trace = header_node->get_next();
     while ( trace != header_node )
     {
       if ( trace->bgo != NULL )
       switch ( trace->bgo->setType(BGO_QUERY) )
       {
          default : // do base class methods
             switch ( target_int )
             {
                case 0 : trace->bgo->setSelect( value );     break;  // select
                case 1 : trace->bgo->setColors( value, -1 ); break;  // FG color
                case 2 : trace->bgo->setColors( -1, value ); break;  // BG color
             }
           break;
       }
       trace = trace->get_next();
     }
}

void simple_list::select_bgo( int /*bgo_object_type*/, int /*target_int*/, int /*value*/  ) // globally selects a bgo or derived integer
{
  gnode *trace = header_node->get_next();
  while ( trace != header_node )
  {
    if ( trace->bgo != NULL )
    switch ( trace->bgo->setType(BGO_QUERY) )
    {
       default : break;
    }
    trace = trace->get_next();
  }
}



