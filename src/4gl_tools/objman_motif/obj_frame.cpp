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
// 4-3-93 VG

#ifndef _obj_frame_hxx_
#include <obj_frame.hxx>
#include "include/motif_common.hxx"
#include "include/ev_motif_common.hxx"
#include "include/filestuff.h"
#include "4gl_tools/objman_motif/obj_bgo.hxx"
#include "include/EVO_ExternalRef.hxx"
#endif
#include <Xm/Xm.h>
#include <Xm/MessageB.h>
#include <DoubleClick.hxx>

Widget findnodeBox = NULL;
Widget transListBox = NULL;
Widget selListBox = NULL;
Widget depListBox = NULL;

Time delta_click = 200;
extern Widget noopBox;
extern Widget deleteBox;
extern Widget cutBufferBox;
extern obj_frame *lowerArea;
extern Widget main_window;
extern Widget app_command_line;
extern void set_message_text(Widget, char *);
extern Widget autogenerateToggleButton;
extern EV_Comm *parent_comm;

void manage_eref_dialog( int );
int dump_symbol_safe (BaseSymbol *); // in callbacks.cxx
BaseSymbol *lookup_eref_file ( const char *filename ); // in callbacks.cxx
void set_watch_cursor();
void reset_tool_cursor();
int rename_basesymbol( BaseSymbol *bs, const char *new_name );
int comment_basesymbol( BaseSymbol *bs, char *comment );
void UpdateStatus (const char* string ); //86643 5/12/2004 VG
void AlertStatus (const char* string ); //86643 5/12/2004 VG

EV_Comm_tool_ref evtype_to_tool ( ev_type etyp );
void add_ev_comm_slot ( EV_Comm_tool_ref intevtype, EV_Comm *my_evcomm );
EV_Comm *get_comm_slot ( EV_Comm_tool_ref intevtype );

extern EV_Comm_Container *commholder; // 88214 9/22/04 VG

void find_it(Widget, XtPointer, XmSelectionBoxCallbackStruct *acf )
{
  char *string = NULL;
  if ( acf->reason == XmCR_CANCEL )
    {
      XtUnmanageChild( findnodeBox );
      return;
    }
  XmStringGetLtoR ( acf->value, XmSTRING_DEFAULT_CHARSET, &string );
  lowerArea->find_and_view (string);
  XtFree ( string );
}

void spawn_find_box()
{
  if ( findnodeBox == NULL )
    {
      findnodeBox = XmCreatePromptDialog( main_window, (String)"findObject", NULL, 0 );
      XtManageChild( XmSelectionBoxGetChild( findnodeBox, XmDIALOG_APPLY_BUTTON));
      XtUnmanageChild( XmSelectionBoxGetChild( findnodeBox, XmDIALOG_HELP_BUTTON));
      XtAddCallback ( findnodeBox, XmNcancelCallback, (XtCallbackProc)find_it, NULL);
      XtAddCallback ( findnodeBox, XmNokCallback, (XtCallbackProc)find_it, NULL);
      XtAddCallback ( findnodeBox, XmNapplyCallback, (XtCallbackProc)find_it, NULL);
    }
  XtManageChild ( findnodeBox );
}




// ######  #####           #    #   ####   #####   ######
// #       #    #          ##   #  #    #  #    #  #
// #####   #    #          # #  #  #    #  #    #  #####
// #       #####           #  # #  #    #  #    #  #
// #       #   #           #   ##  #    #  #    #  #
// ######  #    # #######  #    #   ####   #####   ######

er_node::er_node( const char *nam, tree_node* nod, BaseSymbol *objec ) :
name(NULL),
node(NULL),
object(NULL)
{
  set_name ( nam );
  set_node ( nod );
  set_object ( objec );
}

er_node::~er_node()
{
  if ( name ) { delete name; name = NULL; }
  node = ( tree_node*)NULL;
  object = NULL;
}

void er_node::set_name ( const char *nn )
{
  if ( name ) { delete name; name = NULL; }
  if ( nn )
    {
      int n = strlen ( nn );
      name = new char [n+1];
      // EV_ASSERT0 ( name, "Name is NULL, out of memory." ); -- save for the memory_check project...
      if ( name )
      strcpy ( name, nn );
    }
}
void er_node::set_node( tree_node* ww ) { node = ww; }

void er_node::set_object ( BaseSymbol *bb ) { object = bb; }


tree_node* er_node::get_node() { return node; }

BaseSymbol * er_node::get_object() { return object; }

int er_node::match_node( tree_node* ww )
{
  if ( ww == node ) return True;
  return False;
}



// ######  #####           #          #     ####    #####
// #       #    #          #          #    #          #
// #####   #    #          #          #     ####      #
// #       #####           #          #         #     #
// #       #   #           #          #    #    #     #
// ######  #    # #######  ######     #     ####      #
// external ref list
er_node *er_list::alloc_node ( const char *nn, tree_node* ww, BaseSymbol *bb )
{
  er_node *temp = new er_node ( nn, ww, bb );
  //EV_ASSERT0 ( temp, "er_node is NULL, out of memory." );
  return ( temp );
}

void er_list::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      er_node* temp = (er_node*)get_index ( at_index );
      delete temp;
      clear_index ( at_index );
    }
}

er_list::er_list() : pointer_base ()
{
  last_add = 0;
  set_grow_size (GROW_BY_SIZE ); // sets grow_by sizing
}

er_list::~er_list()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  last_add = 0;
}

void er_list::Zap()  // removes contents ( bs_nodes ) in the list
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  calculate_internals();
  last_add = 0;
}

tree_node* er_list::get_widget ( int nn )
{
  if  ( nn >= 0 && nn<void_ptr_length )
    {
      er_node *no1 = (er_node *)void_ptr[nn];
      if ( no1 )
	return ( no1->get_node() );
    }
  return ( (tree_node*)NULL );
}


BaseSymbol *er_list::get_bs ( tree_node* ww )
{
  int i;
  for ( i=0; i<void_ptr_length; i++ )
    {
      er_node *no1 = (er_node *)void_ptr[i];
      if ( no1 )
	if ( no1->match_node (ww) )
	  return ( no1->get_object() );
    }
  return ( NULL );
}


void er_list::remove_widget( tree_node *tn )
{
  int i;
  for ( i=0; i<void_ptr_length; i++ )
    {
      er_node *no1 = (er_node *)void_ptr[i];
      if ( no1 )
	if ( no1->get_node() == tn )
	  {
	    remove_index (i);
	    return;
	  }
    }
}

void er_list::add_er ( const char *n1, tree_node* w1, BaseSymbol *b1 )
{
  set_index ( last_add, (void*)alloc_node(n1, w1, b1) );
  last_add++;
}


//  #####  #####   ######  ######          #    #   ####   #####   ######
//    #    #    #  #       #               ##   #  #    #  #    #  #
//    #    #    #  #####   #####           # #  #  #    #  #    #  #####
//    #    #####   #       #               #  # #  #    #  #    #  #
//    #    #   #   #       #               #   ##  #    #  #    #  #
//    #    #    #  ######  ###### #######  #    #   ####   #####   ######

tree_node::tree_node( char ntype, BaseSymbol *ndata ) :
style_set(0),
node_type(ntype),
folder_state(TF_TREE_FOLDER_NONE),
selection(TF_SELECT_NO),
level(0),
data(ndata),
next(NULL),
parent(NULL),
child(NULL)
{
  if ( node_type == TF_TREE_FILE )
    folder_state = TF_TREE_FOLDER_NONE;
  else folder_state = TF_TREE_FOLDER_OPENED;
}

tree_node::~tree_node()
{
  level = 0;
  folder_state = TF_TREE_FOLDER_NONE;
  selection=TF_SELECT_NO;
  style_set = 0;
  data = NULL; // dref data
  child = NULL;
  next = NULL;
  parent = NULL;
}

void tree_node::report()
{
  fprintf ( stderr, " `%tX`, T%c, L%d, S%d ",
	    (uintptr_t)data ,
	    (node_type == TF_TREE_FILE) ? 'f' : 'F',
	    level,
	    folder_state );	// 32_to_64_porting

  if ( parent ) fprintf ( stderr, "P`%tX`, ", (uintptr_t)parent->get_data()  );
  else  fprintf ( stderr, "P`NULL`, " );
  if ( next )   fprintf ( stderr, "N`%tX`, ", (uintptr_t)next->get_data()   );
  else  fprintf ( stderr, "N`NULL`, " );
  if ( child )  fprintf ( stderr, "C`%tX`", (uintptr_t)child->get_data() );
  else  fprintf ( stderr, "C`NULL`" );
  fprintf ( stderr, "\n" );
}

//  #####  #####   ######  ######          #    #   ####   #    #   ####   ######
//    #    #    #  #       #               #    #  #    #  #    #  #       #
//    #    #    #  #####   #####           ######  #    #  #    #   ####   #####
//    #    #####   #       #               #    #  #    #  #    #       #  #
//    #    #   #   #       #               #    #  #    #  #    #  #    #  #
//    #    #    #  ######  ###### #######  #    #   ####    ####    ####   ######

tree_house::tree_house() :
head( NULL),
vis_list(NULL),
vis_length(0),
vis_last(0),
elist(NULL),
root_name(NULL),
builder(NULL),
oldest_bs_lut(0)
{
  TR_DEBUG0( LWF_TOOL, BIT_11, 0, "tree_house::tree_house() " );
  vis_list = new tree_node *[GROW_BY_SIZE]; // make the flattened container structure
  // EV_ASSERT0 ( vis_list, "vis_list is NULL, out of memory." );
  if (vis_list )
    {
      for ( vis_length=0; vis_length < GROW_BY_SIZE; vis_length++ )
	vis_list [ vis_length ] = NULL;
      vis_length = GROW_BY_SIZE;
    }
  elist = new er_list;
  //EV_ASSERT0 ( elist, "elist is NULL, out of memory." );
  root_name = NULL;
  head = NULL;
  clear_bs_cache();
  rebuild_visible(); // flatten the visualization
}

tree_house::~tree_house()
{
  TR_DEBUG0( LWF_TOOL, BIT_11, 0, "tree_house::~tree_house() " );
  clear_bs_cache();
  Zap();
  if (elist) { delete elist; elist = NULL; }
  if (vis_list) { delete [] vis_list; vis_list = NULL; }
  vis_list = NULL;
  vis_length = 0; // duh
  vis_last = 0; // duh
  builder = NULL;
  head = NULL;
  if ( root_name ) { delete root_name; root_name = NULL; }
}

void tree_house::clear_bs_cache()
{
  int nn;
  for ( nn=0; nn<BS_LUT_CACHE_SIZE; nn++ )
    blut[nn] = NULL;
  oldest_bs_lut = 0;
}

void tree_house::Zap()
{
  TR_DEBUG0( LWF_TOOL, BIT_11, 0, "tree_house::Zap() " );
  zap_visible(); // dref nodes
  builder = NULL;
  int nn, nmax = elist->get_array_length();
  tree_node *tn = NULL, *next = NULL;
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn )
	tn = tn->get_child();
      while ( tn != NULL )
	{
	  next = tn->get_next();
	  if ( tn->get_type() == TF_TREE_FILE ) {  delete tn;  tn = NULL; } // folders will be dumped after
	  tn = next;
	}
    }

  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn ) {  delete tn;  tn = NULL; } // folder will be dumped now
    }

  clear_bs_cache();
  elist->Zap();
  head = NULL;
  if ( root_name) { delete [] root_name; root_name = NULL; }//104427 10-26-2005 MEM
}

tree_node *tree_house::create_node ( char ntype, BaseSymbol *ndata )
{
  TR_DEBUG2( LWF_TOOL, BIT_11, 0, "tree_house::create_node(%c, %s)",  ntype + 'A',
	     ndata ? ndata->GetFullName():"NULL OBJECT" );
  tree_node *tn = new tree_node ( ntype, ndata );
  // EV_ASSERT0 ( tn, "tn is NULL, out of memory." );
  if (tn)
    add_folder (tn);
  return tn;
}

tree_node *tree_house::create_root ( const char *name )
{
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::create_root (%s)",EV_NS(name ) );
  if ( root_name)
    {
      delete root_name;
      root_name = NULL;
    }
  if ( name )
    {
      int ilen = strlen ( name );
      root_name = new char [ ilen + 1 ];
      // EV_ASSERT0 ( root_name, "root_name is NULL, out of memory." );
      if (root_name)
	strcpy ( root_name, name );
    }
  builder = NULL;
  if ( head ) delete head;
  head = create_node ( TF_TREE_FOLDER, NULL );
  return head;
}

void tree_house::disconnect_links ( tree_node *booya )
{
  SharedMemory::lock shmLock; // get duh semaphore
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::disconnect_links (%s)",
	       booya->get_data()?booya->get_data()->GetFullName(): "NULL OBJECT" );
  if ( booya ) // *NOTE* the child link stays intact
    {
      tree_node *pnode = get_previous_link (booya); // find it, keep track of path...
      tree_node *nnode = get_next_link (booya);     // direct access

      // repair the hole left by disconnect
      if ( pnode )
	pnode->set_next(nnode); // fill the hole, feel the joy
      else // was the 1st link...
	{
	  tree_node *paren = get_parent_folder (booya);
	  if ( paren )
	    paren->set_child(nnode);
	}
      booya->set_next ( NULL );
      booya->set_parent ( NULL );  // set the pointers to null.
    }
}

void tree_house::set_before ( tree_node *mover, tree_node *target ) // absolute link before
{
  SharedMemory::lock shmLock; // get duh semaphore
  TR_DEBUG2( LWF_TOOL, BIT_11, 0, "tree_house::set_before (%s, %s)",
	      mover->get_data() ? mover->get_data()->GetFullName(): "NULL OBJECT",
	      target->get_data() ? target->get_data()->GetFullName(): "NULL OBJECT" );
  if ( mover )
    {
      if ( target == NULL ) // replace head of list -- should this be allowed ??? no.
	{
#ifdef REP_HEAD_O_LIST
	  disconnect_links (mover);
	  tree_node *old_next = head;
	  head = mover;
	  head->set_next ( old_next );
#endif
	}
      else // place in a thread, may replace head of thread.
	{
	  if ( check_parent (mover, target) )
	    {
	      disconnect_links (mover);
	      tree_node *paren = get_parent_folder(target);
	      tree_node *prev = get_previous_link (target);
	      if ( prev == NULL ) // is only child of folder or 1st link in thread.
		{
		  mover->set_next ( paren->get_child() );
		  paren->set_child ( mover );
		  mover->set_parent ( paren ); // fix parentage
		}
	      else // just do it - unencumbered.
		{
		  prev->set_next ( mover ); // replace target as next node
		  mover->set_next (target); // make target the next node
		  mover->set_parent ( paren ); // fix parentage
		}
	    }
	}
    }
}

void tree_house::into_folder_first ( tree_node *mover, tree_node *folder )
{
  SharedMemory::lock shmLock; // get duh semaphore
  TR_DEBUG2( LWF_TOOL, BIT_11, 0, "tree_house::into_folder_first (%s, %s)",
	     mover->get_data() ? mover->get_data()->GetFullName(): "NULL OBJECT",
	     folder->get_data() ? folder->get_data()->GetFullName(): "NULL OBJECT" );
  if ( mover && folder )
    {
      if ( folder->get_type() == TF_TREE_FOLDER )
	{
	  if ( check_parent (mover, folder ) )
	    {
	      disconnect_links (mover);
	      tree_node *child = folder->get_child(); // get 1st child, if any...
	      folder->set_child( mover );
	      mover->set_next ( child );
	      mover->set_parent ( folder );
	    }
	}
    }
}

void tree_house::into_folder_last ( tree_node *mover, tree_node *folder )
{
  SharedMemory::lock shmLock; // get duh semaphore
  TR_DEBUG2( LWF_TOOL, BIT_11, 0, "tree_house::into_folder_last (%s, %s)",
	     mover->get_data() ? mover->get_data()->GetFullName(): "NULL OBJECT",
	     folder->get_data() ? folder->get_data()->GetFullName(): "NULL OBJECT" );
  if ( mover && folder )
    {
      if ( check_parent (mover, folder) )
	{
	  if ( folder->get_type() == TF_TREE_FOLDER ) // if its a folder
	    {
	      disconnect_links (mover);

	      if ( folder == get_root_node() ) // speeed up ! 2/1/01 VG
		{
		  if (builder) // the last know tail of the main list
		    {
		      builder->set_next ( mover );
		      mover->set_parent ( folder );
		      builder = mover;
		      return;
		    }
		}
	      tree_node *child = folder->get_child(); // get 1st child, if any...
	      if ( child == NULL ) // no children, it becomes the 1st
		{
		  folder->set_child( mover );
		  mover->set_parent ( folder );
		  if ( folder == get_root_node() ) builder = mover;
		  return;
		}
	      else
		{
		  while ( child )
		    {
		      if ( child->get_next() == NULL ) // walk child links until you hit a NULL
			{
			  child->set_next ( mover ); // on last valid child, append thus one.
			  mover->set_parent ( folder );
			  if ( folder == get_root_node() ) builder = mover;
			  return;
			}
		      child = child->get_next();
		    }
		}
	    }
	}
    }
}

// this is a speed optimization, when we are building a sequential
// list like for the object view. We just keep track of the last node
// programmed, and use if when the next node comes in.
void tree_house::into_folder_stack ( tree_node *mover )
{
  SharedMemory::lock shmLock; // get duh semaphore
  tree_node *folder = get_root_node();
  TR_DEBUG2( LWF_TOOL, BIT_11, 0, "tree_house::into_folder_last (%s, %s)",
	     mover->get_data() ? mover->get_data()->GetFullName(): "NULL OBJECT",
	     folder->get_data() ? folder->get_data()->GetFullName(): "NULL OBJECT" );
  if ( mover )
    {
      tree_node *child = folder->get_child(); // get 1st child, if any...
      if ( child == NULL ) // no children, it becomes the 1st
	{
	  folder->set_child( mover );
	  mover->set_parent ( folder );
	  builder = mover;
	}
      else
	{
	   builder->set_next ( mover );
	   mover->set_parent ( folder );
	   builder = mover;
	}
    }
}

// check to if moving node is a parent of the target, if it
// is DONT MOVE IT! DUH. This is "classic" programming.
int tree_house::check_parent ( tree_node *mover, tree_node *target )
{
  SharedMemory::lock shmLock; // get duh semaphore
  TR_DEBUG2( LWF_TOOL, BIT_11, 0, "tree_house::check_parent (%s, %s)",
	     mover->get_data() ? mover->get_data()->GetFullName(): "NULL OBJECT",
	      target->get_data() ? target->get_data()->GetFullName(): "NULL OBJECT" );
  tree_node *parent = target->get_parent();
  while ( parent )
    {
      if ( parent == mover ) return False; // moving to a child position - NOT ALLOWED
      parent = parent->get_parent();
    }
  return True; // everything is fine. continue, please.
}


tree_node *tree_house::get_parent_folder ( tree_node *target )
{
  SharedMemory::lock shmLock; // get duh semaphore
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::get_parent_folder (%s)",
	     target->get_data() ? target->get_data()->GetFullName(): "NULL OBJECT" );
  if ( target )
    return (target->get_parent());
  return NULL;
}

tree_node *tree_house::get_previous_link ( tree_node *target )
{
  SharedMemory::lock shmLock; // get duh semaphore
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::get_previous_link (%s)",
	     target->get_data() ? target->get_data()->GetFullName(): "NULL OBJECT" );
  if ( target )
    {
      tree_node *paren = get_parent_folder( target ); // get parent
      //walk down links until the node is found
      if ( paren )
	{
	  tree_node *tmp_ta = paren->get_child(); // 1st node in parent thread
	  while ( tmp_ta ) // walk it
	    {
	      if ( tmp_ta->get_next() == target ) return (tmp_ta);
	      tmp_ta = tmp_ta->get_next();
	    } // this will either succeed, or find NULL, which may
	}     // mean it is the only child of the parent.
    }
  return NULL;
}

tree_node *tree_house::get_next_link ( tree_node *target )
{
  SharedMemory::lock shmLock; // get duh semaphore
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::get_next_link (%s)",
	     target->get_data() ? target->get_data()->GetFullName(): "NULL OBJECT" );
  if ( target )
    return ( target->get_next() );
  return NULL;
}

void tree_house::open_all_folders()
{
  int nn, nmax = elist->get_array_length();
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::open_all_folders(), %d folders", nmax );
  tree_node *tn = NULL;
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn )
	if ( tn->get_state() == TF_TREE_FOLDER_CLOSED )
	  tn->set_state (TF_TREE_FOLDER_OPENED );
    }
}

void tree_house::close_all_folders()
{
  int nn, nmax = elist->get_array_length();
  tree_node *tn = NULL;
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::close_all_folders(), %d folders", nmax );
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn )
	if ( tn == head ) tn->set_state ( TF_TREE_FOLDER_OPENED );
	else
	  if ( tn->get_state() == TF_TREE_FOLDER_OPENED )
	    tn->set_state (TF_TREE_FOLDER_CLOSED  );
    }
}

int tree_house::clear_all_selects()
{
  tree_node *walk = NULL, *tn = NULL;
  int nn, nmax = elist->get_array_length(), count = 0;
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn )
	{
	  if ( tn->get_sel() == TF_SELECT_YES ) { tn->set_sel(TF_SELECT_NO ); count ++; }
	  walk = tn->get_child();
	  while ( walk )
	    {
	      if ( walk->get_type() == TF_TREE_FILE ) // dont double count folders
		if ( walk->get_sel() == TF_SELECT_YES )
		  {
		    walk->set_sel( TF_SELECT_NO );
		    count ++;
		  }
	      walk = walk->get_next();
	    }
	}
    }
  TR_DEBUG2( LWF_TOOL, BIT_11, 0, "tree_house::clear_all_selects(), %d folders, " , nmax , count );
  return count;
}

void tree_house::all_selects()
{
  tree_node *walk = NULL, *tn = NULL;
  int nn, nmax = elist->get_array_length();
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::all_selects(), %d folders", nmax );
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn )
	{
	  if ( tn == head ) tn->set_sel(TF_SELECT_NO );
	  else tn->set_sel(TF_SELECT_YES );
	  walk = tn->get_child();
	  while ( walk )
	    {
	      walk->set_sel( TF_SELECT_YES );
	      walk = walk->get_next();
	    }
	}
    }
}

int tree_house::num_selected()
{
  tree_node *walk = NULL, *tn = NULL;
  int nn, nmax = elist->get_array_length(), count = 0;
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn )
	{
	  if ( tn->get_sel() == TF_SELECT_YES ) count ++;
	  walk = tn->get_child();
	  while ( walk )
	    {
	      if ( walk->get_type() == TF_TREE_FILE ) // dont double count folders
		if ( walk->get_sel() == TF_SELECT_YES )
		  count ++;
	      walk = walk->get_next();
	    }
	}
    }
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::num_selected(), is %d ", count );
  return count;
}

int tree_house::get_all_selected( tree_node **buffer )
{
  tree_node *walk = NULL, *tn = NULL;
  int nn, nmax = elist->get_array_length(), count = 0;
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn )
	{
	  if ( tn->get_sel() == TF_SELECT_YES ) { buffer[count] = tn; count ++; }
	  walk = tn->get_child();
	  while ( walk )
	    {
	      if ( walk->get_type() == TF_TREE_FILE ) // dont double insert folders
		if ( walk->get_sel() == TF_SELECT_YES )
		  { buffer[count] = walk; count ++; }
	      walk = walk->get_next();
	    }
	}
    }
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::get_all_selected(), is %d", count );
  return count;
}

tree_node *tree_house::find_object ( BaseSymbol *pointer )
{
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::find_object (0x%08X)", pointer );
  //for down the folder array...
  tree_node *walk = NULL, *tn = NULL;

  if ( pointer == NULL ) return get_root_node(); // need for speed

  int nn;
  // install cache of last N (10?) basesymbols found here...
  // will this gain us any speed ?
  for ( nn=0; nn<BS_LUT_CACHE_SIZE; nn++ )
    if ( blut[nn] )
    if ( blut[nn]->get_data() == pointer )
      return ( blut[nn] );

  int nmax = elist->get_array_length(), count = 0;
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn )
	{
	  if ( tn->get_data() == pointer )
	    {
	      blut[oldest_bs_lut] = tn; // cache the latest node-bs things encountered
	      oldest_bs_lut++;          // on the off chance we'll look them up again
	      if (oldest_bs_lut > BS_LUT_CACHE_SIZE) oldest_bs_lut = 0;
	      return (tn);
	    }
	  walk = tn->get_child();
	  while ( walk )
	    {
	      if ( walk->get_data() == pointer )
		{
		  blut[oldest_bs_lut] = walk;
		  oldest_bs_lut++;
		  if (oldest_bs_lut > BS_LUT_CACHE_SIZE) oldest_bs_lut = 0;
		  return (walk);
		}
	      walk = walk->get_next();
	    }
	}
    }
  return NULL;
}


// visualization array actions
int tree_house:: num_visible()
{
//   int nnn;
//   for ( nnn=0; nnn< vis_length; nnn++ )
//     if ( vis_list[nnn] == NULL )
//       return nnn;
//   TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::num_visible() is %d", nnn );
//   return nnn;
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::num_visible() is %d", vis_last );

  return vis_last;
}

void tree_house::append_visible ( tree_node *what )
{
//   int nn;
//   for ( nn=0; nn< vis_length; nn++ )
//     if ( vis_list[nn] == NULL )
//       {
// 	vis_list[nn] = what;
// 	return;
//       }
//   int where = vis_length-1; // got here, rebuild!!!
//   grow_visible(vis_length+5 ); // do it
//   vis_list[where] = what; // and append anyway.

  // speed optimization
  if ( vis_last == vis_length-1 ) // grow it
    grow_visible(vis_length+GROW_BY_SIZE ); // do it
  vis_list[vis_last] = what; // and append anyway.
  vis_last++;
}

tree_node *tree_house::get_visible( int num )
{
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::get_visible (%d) ", num );
  if ( num >= 0 && num < vis_length )
    return ( vis_list[num] );
  else return NULL;
}

void tree_house::zap_visible()
{
  TR_DEBUG0( LWF_TOOL, BIT_11, 0, "tree_house::zap_visible()" );
  int nn;
  for ( nn=0; nn< vis_length; nn++ )
    vis_list[nn] = NULL;
  vis_last = 0;
}

void tree_house::rebuild_visible() // unravel threads.
{
  TR_DEBUG0( LWF_TOOL, BIT_11, 0, "tree_house::rebuild_visible()" );
  zap_visible();
  if ( head )
    {
      head->set_level(0);
      unravel ( head );  // start at head and work on down....
    }
}

void tree_house::unravel ( tree_node *what )
{
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::unravel (0x%08X)", what );
  tree_node *paren = get_parent_folder (what);
  while ( what != NULL )
    {
      if ( paren ) what->set_level ( paren->get_level() + 1 );
      else what->set_level ( 0 );
      append_visible (what);
      if ( what->get_state() == TF_TREE_FOLDER_OPENED ) // walk into children
	{
	  tree_node *ch = what->get_child();
	  if ( ch != NULL ) unravel ( ch );
	}
      what = what->get_next();
    }
}

void tree_house::grow_visible ( int limit )
{
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::grow_visible (%d)", limit );
  if ( limit+GROW_BY_SIZE > vis_length ) // ABW in progress!
    {
      tree_node **tvlist = new tree_node *[limit+GROW_BY_SIZE];
      // EV_ASSERT0 ( tvlist, "tvlist is NULL, out of memory." );
      if ( tvlist )
	{
	  int nn;
	  for ( nn=0; nn< limit+GROW_BY_SIZE; nn++ ) tvlist[nn] = NULL;
	  if ( vis_list )
	    {
	      for ( nn=0; nn< vis_length; nn++ )
		{
		  tvlist[nn] = vis_list[nn]; // copy content
		  vis_list[nn] = NULL;       // and zap
		}
	      delete [] vis_list;
	    }
	  vis_list = tvlist;
	  vis_length = limit+GROW_BY_SIZE;
	}
    }
}


// folder list actions
void tree_house::add_folder( tree_node *target )
{
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::add_folder (0x%08X)", target );
  SharedMemory::lock shmLock;

  if ( target )
    {
      if ( target->get_type() == TF_TREE_FOLDER)
	if ( target->get_data() == NULL ) // root node
	  {
	    elist->add_er (NULL, target, NULL );
	  }
	else // other nodes
	  {
	    if ( elist->get_bs ( target ) == NULL ) // does it already exist in database
	      {
            elist->add_er (target->get_data()->GetName(), target, target->get_data() );
	      }
	  }
    }
}

void tree_house::remove_folder( tree_node *target )
{
  TR_DEBUG1( LWF_TOOL, BIT_11, 0, "tree_house::remove_folder (0x%08X)", target );
  elist->remove_widget ( target );
}


//  ####   #####        #          ######  #####     ##    #    #  ######
// #    #  #    #       #          #       #    #   #  #   ##  ##  #
// #    #  #####        #          #####   #    #  #    #  # ## #  #####
// #    #  #    #       #          #       #####   ######  #    #  #
// #    #  #    #  #    #          #       #   #   #    #  #    #  #
//  ####   #####    ####  #######  #       #    #  #    #  #    #  ######

// constructor
obj_frame::obj_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget ccmd ) :
  col_type(False),
  col_usage(False),
  col_load (False),
  col_dir(False),
  col_file (False),
  col_comment (False),
  local_gcm (lgcm),
  local_menu (NULL),
  tool_disp (0),
  cut_paste (NULL),
  cmd ( ccmd ),
  vScroll (vsb ),
  hScroll ( hsb ),
  dArea ( da ),
  cut_string(NULL),
  scroll_wpid(0),
  DataSource (NULL)
{
  Dimension width = 0, height = 0;   // window extents
  TR_DEBUG0( LWF_TOOL, BIT_12, 0, "obj_frame::obj_frame() " );
  cut_paste = new char_list ( 1, OBJECT_NAME_LENGTH );
  // EV_ASSERT0 ( cut_paste, "cut_paste is NULL, out of memory." );
  cut_paste->clear_list(); // take the list back to nothing
  if ( da )
    {
      XtVaGetValues ( da, XmNheight, &height, XmNwidth, &width, NULL ); // get info out of widget
      local_coord = new iCOORD;
      // EV_ASSERT0 ( local_coord, "local_coord is NULL, out of memory." );
      if (local_coord)
	{
	  local_coord->swid = XtWindow(da);
	  local_coord->setScaling ( 1.0, 1.0 );     // scaling
	  local_coord->setLimits ( 0, 0, width+200, height+200 );  // viewport origin
	  local_coord->setViewportOrigin ( 0, 0 );  // viewport origin
	  local_coord->setViewportExtents ( width, height );  // viewport origin
	  setWindowExtents ( width, height );
	}
    }
  setBgoPointers ( local_coord, lgcm, None );
  setAppRows(512);
  setLocalRows(512);
  setAppCols(OBJX_COLUMNS);
  setLocalCols(OBJX_COLUMNS);

  // make def size the font height + font decent
  int fh = lgcm->get_font_height (GCM_FONT_1);
  int fd = lgcm->get_font_descent (GCM_FONT_1);
  int defsz = fh+fd+4;

  setHeight ( -1, defsz );
  setDefaultHeight( defsz );

  if( user_heights ) delete[] user_heights;  // force rebiuld of heights array
  user_heights = NULL;
  heights_length = 0;

  setAppSelect(-2,-2);
  XtAddCallback ( getVsb(), XmNvalueChangedCallback, (XtCallbackProc) scroll_vert, (XtPointer)this  );
  XtAddCallback ( getVsb(), XmNdragCallback, (XtCallbackProc) scroll_vert, (XtPointer)this  );
  XtAddCallback ( getHsb(), XmNvalueChangedCallback, (XtCallbackProc) scroll_horz, (XtPointer)this  );
  XtAddCallback ( getHsb(), XmNdragCallback, (XtCallbackProc) scroll_horz, (XtPointer)this  );
  XtAddCallback ( getCmd(), XmNactivateCallback, (XtCallbackProc)change_text,(XtPointer)this );
  XtAddEventHandler (  getDa(), // catch events OD style
		       ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
		       | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
		       | EnterWindowMask | LeaveWindowMask | KeyPressMask,
		       False, // handle non-maskable events
		       (XtEventHandler) x_events,
		       (XtPointer)this  );

  setWidth ( -1, 250 );
  setWidth ( 0, 120 );
  setWidth ( 1, 75 );
  setWidth ( 2, 75 );
  setWidth ( 3, 250 );
  setWidth ( 4, 125 );
  setWidth ( 5, 500 );
  DataSource = new tree_house;  // these are application specific variables.
  // EV_ASSERT0 ( DataSource, "DataSource is NULL, out of memory." );

  local_menu = new evm_multimenu ( dArea, 3 );
  // EV_ASSERT0 ( local_menu, "local_menu is NULL, out of memory." );
  local_menu->set_info_pointer ( (XtPointer)this );
  local_menu->add_menu( 0, "Tree", (XtCallbackProc) menu_tree );
  local_menu->add_menu( 1, "Load", (XtCallbackProc) menu_load );
  local_menu->add_menu( 2, "Cell", (XtCallbackProc) menu_dfc );
  local_menu->add_menu_entry( 0, XmTITLE  );        // General Data
  local_menu->add_menu_entry( 0, XmSEPARATOR );     // --------------------
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // 2Examine...
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // 3New External Reference...
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // 4Move to External Reference...
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // 5Move to Top
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // 6Move to Bottom
  local_menu->add_menu_entry( 0, XmSEPARATOR );     // 7--------------
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // 8Find...
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // 9Delete...
  local_menu->add_menu_entry( 0, XmSEPARATOR );     // 10--------------
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // 11Cut Objects
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // 12Paste Objects

  local_menu->add_menu_entry( 1, XmTITLE  );        // Load
  local_menu->add_menu_entry( 1, XmSEPARATOR );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // Ascii
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // Cache

  local_menu->add_menu_entry( 2, XmTITLE  );        // Cell
  local_menu->add_menu_entry( 2, XmSEPARATOR );
  local_menu->add_menu_entry( 2, XmPUSHBUTTON );    // Cut
  local_menu->add_menu_entry( 2, XmPUSHBUTTON );    // Copy
  local_menu->add_menu_entry( 2, XmPUSHBUTTON );    // Paste

  set_tool_mode ( 0 );
  //  resync_size();

}

// destructor
obj_frame::~obj_frame()
{
  TR_DEBUG0( LWF_TOOL, BIT_12, 0, "obj_frame::~obj_frame()" );
  if (local_coord) { delete local_coord; local_coord = NULL; }
  if (local_menu){ delete local_menu; local_menu = NULL; }
  if (DataSource){ delete DataSource; DataSource = NULL; }
  if (cut_paste) { delete cut_paste; cut_paste = NULL; }
  if (cut_string){ delete cut_string; cut_string = NULL; }
}

void obj_frame::set_in_paste ( const char *strx )  // general cut-copy-paste access.
{
  TR_DEBUG1( LWF_TOOL, BIT_12, 0, "obj_frame:::set_in_paste (%s)", EV_NS( strx )  );
  if (cut_string) // dump old
    {
      delete cut_string;
      cut_string = NULL;
    }
  if ( strx ) // get new
    {
      int le = strlen ( strx );
      cut_string = new char [le+1];
      strcpy ( cut_string, strx );
    }
}

const char *obj_frame::get_from_paste ()
{
  TR_DEBUG1( LWF_TOOL, BIT_12, 0, "obj_frame:::get_from_paste() = %s", EV_NS( cut_string ) );
  return cut_string;
}

void obj_frame::set_tool_mode ( int value )
{
  TR_DEBUG1( LWF_TOOL, BIT_12, 0, "obj_frame::set_tool_mode(%d)", value );
  tool_disp = value;
  if ( tool_disp == 0 ) // eva mode
    {
      local_menu->enable_menu_entry ( 0, 2);
      local_menu->enable_menu_entry ( 0, 3);
      local_menu->enable_menu_entry ( 0, 4);
      local_menu->enable_menu_entry ( 0, 5);
      local_menu->enable_menu_entry ( 0, 7);
      local_menu->enable_menu_entry ( 0, 8);
      local_menu->enable_menu_entry ( 0, 10);
      local_menu->enable_menu_entry ( 0, 11);
    }
  else if (  tool_disp == 1 ) // object mode
    {
      local_menu->enable_menu_entry ( 0, 2);
      local_menu->enable_menu_entry ( 0, 3);
      local_menu->disable_menu_entry ( 0, 4);
      local_menu->disable_menu_entry ( 0, 5);
      local_menu->enable_menu_entry ( 0, 7);
      local_menu->enable_menu_entry ( 0, 8);
      local_menu->disable_menu_entry ( 0, 10);
      local_menu->disable_menu_entry ( 0, 11);
   }
  // do something with row sb?
}

int obj_frame::get_tool_mode() { return tool_disp; }

void obj_frame::column_eval()
{
  int count;
  TR_DEBUG0( LWF_TOOL, BIT_12, 0, "obj_frame::column_eval()"  );

  for ( count=0; count<OMT_COL_LAST; count++) scolumns[count] = OMT_COL_NONE;
  count = 0; // reanimate columns
  if ( col_type )
    {
      scolumns[count] = OMT_COL_TYPE;
      count++;
    }
  if ( col_usage )
    {
      scolumns[count] = OMT_COL_USAGE;
      count++;
    }
  if (col_load)
    {
      scolumns[count] = OMT_COL_LFLAG;
      count++;
    }
  if ( col_dir )
    {
      scolumns[count] = OMT_COL_DIR;
      count++;
    }
  if (col_file)
    {
      scolumns[count] = OMT_COL_FILE;
      count++;
    }
  if ( col_comment )
    {
      scolumns[count] = OMT_COL_COMMENT;
      count++;
    }
}

void obj_frame::create_root ( const char *name )
{
  TR_DEBUG1( LWF_TOOL, BIT_12, 0, "obj_frame::create_root (%s)",  EV_NS(name) );
  if (DataSource)
    DataSource->create_root ( name );
}

void obj_frame::create_a_leaf ( BaseSymbol *objx, tree_node* parentx ) // fill the list, feel the joy.
{
  TR_DEBUG2( LWF_TOOL, BIT_12, 0, "obj_frame::create_a_leaf(%X,%X)", objx, parentx );
  if ( objx && parentx && DataSource )
    {
      if ( is_extref ( objx ) ) // is ext ref ???
	{
	  if (is_cadence(objx) )   // exception....
	    DataSource->into_folder_last ( DataSource->create_node(TF_TREE_FILE, objx), parentx );
 	  else
	    DataSource->into_folder_last ( DataSource->create_node(TF_TREE_FOLDER, objx), parentx );
	}
      else // think object
	{
 	  DataSource->into_folder_last ( DataSource->create_node(TF_TREE_FILE, objx), parentx );
	}
    }
}

void obj_frame::append_a_leaf ( BaseSymbol *objx ) // fill the list, feel the joy.
{
  TR_DEBUG1( LWF_TOOL, BIT_12, 0, "obj_frame::append_a_leaf(%x)", objx );
  if ( objx && DataSource )
    {
      DataSource->into_folder_stack ( DataSource->create_node(TF_TREE_FILE, objx)  );
    }
}

tree_node* obj_frame::get_root()
{
  if ( DataSource)
    return ( DataSource->get_root_node() );
  return NULL;
}

void obj_frame::unpack_extref ( BaseSymbol *objx )
{
  TR_DEBUG1( LWF_TOOL, BIT_12, 0, "obj_frame::unpack_extref (%x)", objx );
  tree_node* parentnode = NULL;
  BaseSymbol *eref = NULL, *bsx = NULL;
  EVO_ExternalRef *ref = NULL;
  int num, jj;

  eref = objx->GetExternalRef();  // is it a member of an external ref ?
  if (eref) parentnode = DataSource->find_object( eref ); // objx);
  else parentnode = get_root();  // else its a root level object

  if ( parentnode == NULL ) parentnode = get_root(); //fallback in case of unexpected occurances.
  create_a_leaf ( objx, parentnode ); // make the folder

  ref = (EVO_ExternalRef*) objx;  // cast it to get access?
  num = ref->total_files (); // do all evsos or whatever.
  for ( jj=0; jj<num; jj++)
    {
      bsx = ref->get_object_list(jj); // get the head of the list
      while ( bsx )                   // and walk it.
	{
	  eref = bsx->GetExternalRef();  // is it a member of an external ref ?
	  if (eref) parentnode = DataSource->find_object ( eref ); // faster ??? 110100 VG
	  else parentnode = DataSource->find_object (objx); //get_root();  // else its a root level object
	  if ( parentnode == NULL ) parentnode = get_root(); //fallback in case of unexpected occurances.
	  if ( is_extref ( bsx ) ) unpack_extref (bsx);
	  else
	    create_a_leaf ( bsx, parentnode );
	  bsx = bsx->GetNextEvaObject();
	}
    }
}

void obj_frame::eva_order( ) // fill the list, feel the joy.
{
  TR_DEBUG0( LWF_TOOL, BIT_12, 0, "obj_frame::eva_order()");
  if ( DataSource )
    {
      SharedMemory::lock shmLock; // get duh semaphore
      tree_node* parentnode = NULL;
      BaseSymbol *eref = NULL;
      EVO_ExternalRef *ref = NULL;

      UpdateStatus( "loading data..." );
      set_watch_cursor();
      column_eval();
      DataSource->Zap();

      create_root (  EV_NS( GetAIODefaultFile())); // name the root node folder...

      BaseSymbol *objx = EV_CURTP->GetFirstObjectInEva();
      while ( objx ) // walk the dinosaur...
	{
	  eref = objx->GetExternalRef();  // is it a member of an external ref ?
	  if (eref) parentnode = DataSource->find_object ( eref ); // fatser ??? 110100 VG
	  else parentnode = get_root();  // else its a root level object
	  if ( parentnode == NULL ) parentnode = get_root(); //fallback in case of unexpected occurances.
	  if ( is_extref ( objx ) ) // ext refs need to be unpacked, possibly recursively
	    unpack_extref ( objx ); //  make a folder, et al.
	  else
	    create_a_leaf ( objx, parentnode ); //  make a file/object

	  objx = objx->GetNextEvaObject(); // next!
	}
      resync_size();
      draw_list();
      reset_tool_cursor ();
    }
}

void obj_frame::seed_list ( BaseSymbol **obj, int number ) // fill the list, feel the joy.
{
  TR_DEBUG1( LWF_TOOL, BIT_12, 0, "obj_frame::seed_list (%d)", number );
  if ( DataSource )
    {
      int ii;
      UpdateStatus( "loading data..." );
      set_watch_cursor();
      column_eval();
      DataSource->Zap();
      DataSource->grow_visible ( number + 5 ); // presize array

      SharedMemory::lock shmLock;     // get semaphore

      create_root ( EV_NS(EV_CURTP->GetProgName()) );
      for (ii=0; ii<number; ii++ )
	  append_a_leaf ( obj[ii] ); //  make a file/object

      resync_size();
      draw_list();
      reset_tool_cursor ();
    }
}

void obj_frame::make_eref_from_selected ( const char *namer, const char *pather, int wmode )
{
  TR_DEBUG3( LWF_TOOL, BIT_12, 0, "obj_frame::make_eref_from_selected (%s, %s, %d )",
	     EV_NS(namer), EV_NS(pather), wmode );
  char_list *Items = NULL;
  const char *node_name = NULL;
  tree_node **copyb = NULL;
  int num, nn;
  SharedMemory::lock shmLock;

  EV_String path( pather ? pather : "./" );
  if( path[0] != '/' ) path = expanding_path( path, GetAIODefaultPath() );

  num = DataSource->num_selected();// move the sel objs in here

  if ( wmode == EREF_MODE_NEW ) num = 0; // new eref, ignore selected items
  // LTXun16362 add empty extref folder

  if ( num > 0 )
    {
      copyb = new tree_node *[num];
      // EV_ASSERT0 ( copyb, "copyb is NULL, out of memory." );
      if (copyb)
	{
	  for ( nn=0; nn<num; nn++) copyb[nn] = NULL;
	  DataSource->get_all_selected ( copyb );

	  SharedMemory::lock shmLock;
	  if ( num > 0 )
	    {
	      // lets fill it up, its got contents
	      Items = new char_list ( num, OBJECT_NAME_LENGTH ); // create str container
	      // EV_ASSERT0 ( Items, "Items is NULL, out of memory." );
	      for ( nn=0; nn<num; nn++ )
		{
		  node_name = copyb[nn]->get_data()->GetName();
		  Items->set_entry ( nn, (node_name?node_name:"") );
		}

	      EVO_ExternalRef *eerf = (EVO_ExternalRef *)lookup_eref_file ( namer );
	      if ( eerf ) // is it an existing eref ???
		{
		  BaseSymbol* big_mac = NULL;
		  for ( nn=0; nn<num; nn++ )
		    {
		      big_mac = TR_FindSymbol( Items->get_entry ( nn )  );
		      if ( big_mac )
			{
			  EVO_ExternalRef::removing_object( big_mac ); // slam
			  EVO_ExternalRef::adding_object( big_mac, eerf ); // and jam
			}
		    }
		}
	      else
		{
		  EVO_ExternalRef *eee = EVO_ExternalRef::SetupExternalRef( (const char_list*)Items,
									    namer, path,
									    (EVO_ExternalRef*) NULL );    // init it???
		}

	      lowerArea->selectall_in_tree ( False ); // clear selects

	      if ( lowerArea->get_tool_mode() == 0 )
		{
		  lowerArea->eva_order();
		}
	      else
		{
		  lowerArea->update();
		  lowerArea->draw_list();
		}
	    }
	  delete [] copyb;
	}
      copyb  = NULL;
      delete Items; // destroy transport data structures
    }
  else // LTXun16362 add empty extref folder 4-4-01 VG
    {
      SharedMemory::lock shmLock;
      EVO_ExternalRef *eee = EVO_ExternalRef::SetupExternalRef( (const char_list*)NULL,
								(const char* ) namer,
								(const char* ) path,
								(EVO_ExternalRef*) NULL );    // init it???
      if ( lowerArea->get_tool_mode() == 0 )
	{
	  lowerArea->eva_order();
	}
      else
	{
	  lowerArea->update();
	  lowerArea->draw_list();
	}
    }
}

void obj_frame::delete_selected_nodes()
{
  tree_node **copyb = NULL;
  int num, nn;

  if (DataSource )
    {
      num = DataSource->num_selected(); // move the sel objs in here
      TR_DEBUG1( LWF_TOOL, BIT_13, 0, "obj_frame::delete_selected_nodes() = %d", num );
      if ( num > 0 )
	{
	  copyb = new tree_node *[num];
	  // EV_ASSERT0 ( copyb, "copyb is NULL, out of memory." );
	  if (copyb)
	    {
	      for ( nn=0; nn<num; nn++) copyb[nn] = NULL;
	      DataSource->get_all_selected ( copyb );

	      for ( nn=0; nn<num; nn++)
		{
		  if ( dump_symbol_safe ( copyb[nn]->get_data() ) )
		    {
		      DataSource->disconnect_links( copyb[nn] );
		      // see if its in the eref list and dump it there too.
		      DataSource->remove_folder ( copyb[nn] );
		      delete copyb[nn];
		      copyb[nn] = NULL;
		    }
		}

	      delete copyb;
	    }
	  copyb = NULL;
	  DataSource->clear_all_selects();
	  resync_size();
	  draw_list();
	}
      else // check to see if its a cut from path/file cols
	{ // check the r,c indexes for validity.
	  int row = getSelectRow();
	  int col = getSelectCol();
	  if ( ui_col(col) == OMT_COL_DIR || ui_col(col) == OMT_COL_FILE ) // convert col to col type....
	    {
	      TR_DEBUG2( LWF_TOOL, BIT_13, 0, "obj_frame::delete_selected_nodes() = %d,%d", row,col  );
	      tree_node *tnx = DataSource->get_visible( row );
	      if ( tnx )
		{
		  if ( dump_symbol_safe (tnx->get_data() ) )
		    {
		      DataSource->disconnect_links( tnx );
		      DataSource->remove_folder (tnx );
		      tnx = NULL;
		      DataSource->clear_all_selects();
		      resync_size();
		      draw_list();
		    }
		}
	    }
	}
    }
}

void obj_frame::move_selected_nodes ( int where )
{
  tree_node **copyb = NULL;
  int num, nn;
  TR_DEBUG1( LWF_TOOL, BIT_13, 0, "obj_frame::move_selected_nodes () = %d", where );

  num = DataSource->num_selected();// move the sel objs in here
  if ( num > 0 )
    {
      copyb = new tree_node *[num];
      // EV_ASSERT0 ( copyb, "copyb is NULL, out of memory." );
      for ( nn=0; nn<num; nn++) copyb[nn] = NULL;
      DataSource->get_all_selected ( copyb );

      SharedMemory::lock shmLock; // get semaphore
      BaseSymbol *move = NULL, *objx = NULL;
      tree_node *utn = NULL;
      int nnn, vmax = DataSource->num_visible();
      // the list of selected objects from the outliner widget is not persistant.
      // be warned, and copy the contents.

      switch (where)
	{
	case O_MOVE_UP1 :
	  {
	    TR_DEBUG1 ( LWF_TOOL, BIT_10, 0, "O_MOVE_UP1 from node %s", EV_NS("dude") );
	    // go up one visual from 1st selected node
	    for ( nnn = 1; nnn<vmax; nnn++)
	      if ( copyb[0] == DataSource->get_visible(nnn) )
		{
		  utn = DataSource->get_visible(nnn-1);
		  break;
		}
	    if ( utn == NULL ) utn = DataSource->get_previous_link ( copyb[0] );
	    if ( utn == NULL ) utn = DataSource->get_parent_folder ( copyb[0] );
	    if ( utn == NULL )  { delete [] copyb;  return; } // dont crash! just get out without dying.
	    objx = utn->get_data();
	    for ( nn = 0; nn<num; nn++ ) // go thru the list & covelese.
	      {
		if ( copyb[nn] )
		  {
		    move = copyb[nn]->get_data();
		    if ( move )
		      {
			EVO_ExternalRef::removing_object( move );
			EVO_ExternalRef::adding_object(move, objx);
		      }
		  }
	      }
	  }
	break;
	case O_MOVE_DOWN1 :
	  {
		// go down one visual from 1st selected node
	    for ( nnn = 1; nnn<vmax; nnn++)
	      if ( copyb[0] == DataSource->get_visible(nnn) )
		{
		  utn = DataSource->get_visible(nnn+1);
		}
	    if ( utn == NULL ) utn = DataSource->get_next_link ( copyb[0] );
	    if ( utn == NULL ) utn = DataSource->get_parent_folder ( copyb[0] );
	    if ( utn == NULL )  { delete [] copyb;  return; } // dont crash! just get out without dying.
	    objx = utn->get_data();
	    for ( nn = 0; nn<num; nn++ ) // go thru the list & covelese.
	      {
		if ( copyb[nn] )
		  {
		    move = copyb[nn]->get_data();
		    if ( move )
		      {
			EVO_ExternalRef::removing_object( move );
			EVO_ExternalRef::adding_object(move, objx);
		      }
		  }
	      }
	  }
	break;
	case O_MOVE_2TOP : // need to get the 1st object after the TP
	  // and start jamming them in.
	  for ( nn = 0; nn<num; nn++ ) // go thru the list & covelese.
	    {
	      move = copyb[nn]->get_data();
	      if ( move )
		{
		  EVO_ExternalRef::removing_object( move );
		  objx = EV_CURTP->GetFirstObjectInEva();
		  objx->SetPrevEvaObject ( move ); // fix links
		  move->SetNextEvaObject ( objx );
		  move->SetPrevEvaObject ( NULL );

		  EV_CURTP->SetFirstObjectInEva ( *move ); // new head
		}
	      DataSource->into_folder_first ( copyb[nn], get_root() );
	    }

	  break;
	case O_MOVE_2BOTTOM :
	  for ( nn = 0; nn<num; nn++ ) // go thru the list & covelese.
	    {
	      move = copyb[nn]->get_data();
	      if ( move )
		{
		  EVO_ExternalRef::removing_object( move );
		  EV_CURTP->AppendObjectInEva(  move );
		}
	      DataSource->into_folder_last ( copyb[nn], get_root() );
	    }
	  break;
	default : break;
	}

      delete [] copyb;
      copyb = NULL;
      DataSource->clear_all_selects();
      resync_size();
      draw_list();

      if ( get_tool_mode() == 0 ) eva_order();
      else
	{
	  update();
	  draw_list();
	}
    }
}

//---------------------------------------------------------------------from bs_list

const char* obj_frame::get_load_flag( const BaseSymbol* the_symbol )
{
  if( the_symbol->GetCacheSaveFlag() ) return "Cache";
  const char* dll_method = dynamic_static_method_string( the_symbol );
  if(( dll_method == 0 ) || ( dll_method[0] == 0 )) return ( "Ascii" );
  return (dll_method );
}

const char* obj_frame::get_directory( BaseSymbol* the_symbol, int display_mode )
{
  if ( the_symbol == NULL )
    {
      return ( EV_NS(EV_CURTP->GetProgName() )  );
    }

  if( is_application_method(( const BaseSymbol* )the_symbol ))
    {
      const char* dll_path = dll_method_pathname(( const BaseSymbol* )the_symbol );
      if(( dll_path == 0 ) || ( dll_path[0] == 0 )) return 0;
      return (dll_path );
    }
  static char tmp_string[2048];
  memset( tmp_string, 0, sizeof( tmp_string ));
  if( display_mode == 0 )  // Value
    {
      if( the_symbol->GetCacheSaveFlag() )
	{
	  sprintf( tmp_string, "%s",
		   EV_NS( evm_evaluate(the_symbol->GetAioPathEvc() ) ));
	  if( tmp_string[strlen(tmp_string)-1] == '/' )
            tmp_string[strlen(tmp_string)-1] = '\0';

	  return ( tmp_string );
	}
      if(the_symbol->GetAioPathName() == NULL ) return( NULL );
      if( strcmp(the_symbol->GetAioPathName(), "") == 0 ) return ( NULL );
      if( the_symbol->ResolveAIOFilePath() == NULL )
	{
	  sprintf( tmp_string, "%s", EV_NS(evm_evaluate( the_symbol->GetAioPathName() ) ));
	  if ( tmp_string[strlen(tmp_string)-1] == '/' )
            tmp_string[strlen(tmp_string)-1] = '\0';
	  return( tmp_string );
	}
      return ( dir_part( the_symbol->ResolveAIOFilePath() ) );
    }
  // Expression
  if( the_symbol->GetCacheSaveFlag() ) return ( the_symbol->GetAioPathEvc() );
  if ( the_symbol->GetAioPathName() == NULL ) return ( NULL );
  if ( strcmp(the_symbol->GetAioPathName(), "") == 0 ) return ( NULL );
  return ( the_symbol->GetAioPathName() );
}

const char* obj_frame::get_filename( BaseSymbol* the_symbol, int display_mode )
{
  if (the_symbol == NULL )
    {
      return ( EV_NS(EV_CURTP->GetDir() )  );
    }

  if( is_application_method(( const BaseSymbol* )the_symbol ))
    {
      const char* dll_filename = dll_method_filename(( const BaseSymbol* )the_symbol );
      if(( dll_filename == 0 ) || ( dll_filename[0] == 0 )) return 0;
      return ( dll_filename );
    }
  //  if ( the_symbol->GetCacheSaveFlag() ) return ( NULL );  // removed 11-9-00 VG & RT, hehe
  static char tmp_string[2048];
  memset( tmp_string, 0, sizeof( tmp_string ));
  if (display_mode == 0)       // value
    {
      if ( the_symbol->GetAioFileName() == NULL ) return( NULL );
      if ( strcmp(the_symbol->GetAioFileName(), "") == 0 ) return ( NULL );
      if ( the_symbol->ResolveAIOFilePath() == NULL )
	{
	  sprintf( tmp_string, "%s", EV_NS(evm_evaluate( the_symbol->GetAioFileName() ) ));
	  if ( tmp_string[strlen(tmp_string)-1] == '/' ) {
            tmp_string[strlen(tmp_string)-1] = '\0';
	  }
	  return( tmp_string );
	}
      sprintf( tmp_string, "%s", EV_NS( file_part( the_symbol->ResolveAIOFilePath() ) ));
      if ( tmp_string[strlen(tmp_string)-1] == '/' ) {
	tmp_string[strlen(tmp_string)-1] = '\0';
      }
      return ( tmp_string );
    }
  // Expression
  if ( the_symbol->GetAioFileName() == NULL ) return ( NULL );
  if ( strcmp(the_symbol->GetAioFileName(), "") == 0 ) return ( NULL );
  return ( the_symbol->GetAioFileName() );
}

int obj_frame::is_readonly ( BaseSymbol *xx )  // convience
{
  if ( xx )
    {
      SharedMemory::lock shmLock;     // get semaphore
      if ( xx->GetType() == EV_EXTERNAL_REF )
	{
	  EVO_ExternalRef *refx = (EVO_ExternalRef*)xx;
	  if ( refx->access_permission (0) != EVO_ExternalRef::PERMIT ) return True;
	}
    }
    return False;
}

int obj_frame::is_extref ( BaseSymbol *xx  )
{
  if ( xx )
    {
      SharedMemory::lock shmLock;     // get semaphore
      if ( xx->GetType() == EV_EXTERNAL_REF ) return True;
    }
  return False;
}

int obj_frame::is_cadence ( BaseSymbol *xx )   // convience
{
  if ( xx )
    {
      SharedMemory::lock shmLock;     // get semaphore
      if ( xx->GetType() == EV_EXTERNAL_REF )
	{
	  EVO_ExternalRef *refx = (EVO_ExternalRef*)xx;
	  if ( refx->get_external_type_val() == EVO_ExternalRef::EVSO ) return True;   // call evso the same as cadence ext refs.
	}
    }
  return False;
}

int obj_frame::is_pattern ( BaseSymbol *xx )   // convience
{
  if ( xx )
    {
      SharedMemory::lock shmLock;     // get semaphore
      if ( xx->GetType() == EV_EXTERNAL_REF )
	{
	  EVO_ExternalRef *refx = (EVO_ExternalRef*)xx;
	  if ( refx->get_external_type_val() == EVO_ExternalRef::PATTERN ) return True;
	}
    }
  return False;
}

int obj_frame::classify_symbol( BaseSymbol *xx )   // convience
{
  if ( xx )
    {
      SharedMemory::lock shmLock;     // get semaphore
      if ( xx->GetType() == EV_EXTERNAL_REF )
	{
	  EVO_ExternalRef *refx = (EVO_ExternalRef*)xx;
	  //	  if ( refx->access_permission (0) != EVO_ExternalRef::PERMIT ) return COLOR_RO; // TF_TYPE_READONLY;
	  if ( refx->get_external_type_val() == EVO_ExternalRef::PATTERN ) return  COLOR_PAT;// TF_TYPE_PATTERN;
	  if ( refx->get_external_type_val() == EVO_ExternalRef::EVSO ) return  COLOR_CAD;// TF_TYPE_CADENCE;
	  return COLOR_EXT; // TF_TYPE_EXTREF;
	}
      else return COLOR_TEXT;//  TF_TYPE_OBJECT;
    }
  return COLOR_TEXT;// TF_TYPE_NA;
}

int obj_frame::read_only_comment( BaseSymbol *xx )   // convience
{
  if ( xx )
    {
      SharedMemory::lock shmLock;     // get semaphore
      if ( xx->GetType() == EV_EXTERNAL_REF | xx->GetType() == EV_TRIGGER | xx->GetType() == EV_THREAD |
             xx->GetType() == EV_EXPR_OBJECT | xx->GetType() == EV_BIN_MAP | 
             xx->GetType() == EV_CALIBRATION | xx->GetType() == EV_TEST_PROG | xx->GetType() == EV_TI_PATTERN |
             xx->GetType() == EV_WFCAPTURE | xx->GetType() == EV_SIGNAL_HEADER | xx->GetType() == EV_EXTINTF  |
             xx->GetType() == EV_SUBFLOW) return True;
    }
  return False;
}


const char *obj_frame::get_string( BaseSymbol *xx, int entry, int display_mode ) // return string for column
{
  TR_DEBUG3( LWF_TOOL, BIT_13, 0, "obj_frame::get_string  ( %x, %d, %d)", xx, entry, display_mode  );
  SharedMemory::lock shmLock;     // get semaphore
  static char string[4097];
  memset( string, 0, sizeof( string ));
  const char *duh = NULL;
  if ( xx )
    {
      switch ( entry )
	{
	case -1 :
	case OMT_COL_NAME :
 	  if ( is_extref(xx) )
	    {
	      EVO_ExternalRef *ref = (EVO_ExternalRef*)xx;
	      duh = (char*)ref->get_source_file (0);
	    }
 	  else
	    {
	      duh = xx->GetName();
	      if ( duh == NULL ) duh = xx->GetFullName();
	    }
	  return (  (duh?duh: "") );
	case OMT_COL_TYPE : return ( ev_GetTypeStr( xx->GetType() ) );
	case OMT_COL_USAGE:
	  sprintf(string,"%d", xx->NumAncestors() );
	  return ( string );
	case OMT_COL_LFLAG : duh =  get_load_flag( xx );
	  return ( (duh?duh: "") );
	case OMT_COL_DIR :
 	  if ( is_extref(xx) )
	    {
	      EVO_ExternalRef *ref = (EVO_ExternalRef*)xx;
	      //    duh = (char*)ref->get_saved_path();
	      duh = (char*)ref->get_source_path( !display_mode );
	    }
	  else if ( get_tool_mode() == TOOL_MODE_OBJECT ) duh =  get_directory( xx, display_mode );
	  return ( (duh?duh: "") );
	case OMT_COL_FILE :
	  if ( is_extref(xx) )
	    {
	      EVO_ExternalRef *ref = (EVO_ExternalRef*)xx;
	      duh = ref->get_saved_file (0);
	    }
	  else if ( get_tool_mode() == TOOL_MODE_OBJECT )  duh =  get_filename( xx, display_mode );
	  return ( (duh?duh: "") );
	case OMT_COL_COMMENT : duh =  xx->GetComment();
	  return ( (duh?duh: "") );
	default :  break;
	}
    }
  else // special case for root node
  {
    if ( entry == OMT_COL_NAME || entry == -1 )
      if ( DataSource )
	return ( DataSource->get_root_name() );
  }
  return "";
}

void obj_frame::selectall_in_tree ( int value )
{
  TR_DEBUG1( LWF_TOOL, BIT_13, 0, "obj_frame::selectall_in_tree ( %d)", value);
  if ( DataSource )
    {
      if ( value ) DataSource->all_selects ();
      else DataSource->clear_all_selects ();
    }
  update();
  draw_list();
}

void obj_frame::folderall_in_tree ( int value )
{
  TR_DEBUG1( LWF_TOOL, BIT_13, 0, "obj_frame::folderall_in_tree( %d)", value);
  if ( DataSource )
    {
      if ( value ) DataSource->close_all_folders();
      else DataSource->open_all_folders();
    }
  resync_size();
  draw_list();
}

void obj_frame::menu_load ( Widget widget, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  int row, col; 
	intptr_t number = reinterpret_cast<intptr_t>(client_data);
  obj_frame *state = ( obj_frame*) evm_get_info_pointer ( widget );
  bgo_frame *selectedBgo = NULL;

  selectedBgo = state->getSelectedBgo();
  if ( selectedBgo )
    {
      row = state->getSelectRow();
      col = state->getSelectCol();
    }
  TR_DEBUG1( LWF_TOOL, BIT_13, 0, "obj_frame::menu_load ( %td)", number );

  switch ( number )
    {
    case 2: // Ascii
      state->set_string ( row, col,  "Ascii" ); break;
    case 3: // Cache
      state->set_string ( row, col,  "Cache" ); break;
    default: break;
    }
  state->update();
  state->draw_list();
}

void obj_frame::menu_dfc ( Widget widget, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  int row, col;
	intptr_t number = reinterpret_cast<intptr_t>(client_data);
  obj_frame *state = ( obj_frame*) evm_get_info_pointer ( widget );
  bgo_frame *selectedBgo = NULL;

  selectedBgo = state->getSelectedBgo();
  if ( selectedBgo )
    {
      row = state->getSelectRow();
      col = state->getSelectCol();
    }

  TR_DEBUG1( LWF_TOOL, BIT_13, 0, "obj_frame::menu_dfc ( %td)", number );
  switch ( number )
    {
    case 2: // cut
      state->set_in_paste ( state->get_string ( row, col ) );
      if ( state->ui_col(col) == OMT_COL_DIR || state->ui_col(col) == OMT_COL_FILE ) // convert col to col type....
	{
	  state->pre_delete_objects();  // cut == delete
	  return;
	}
      state->set_string ( row, col, "" );
      state->update();
      state->draw_list();
      break;
    case 3: // copy
      state->set_in_paste ( state->get_string ( row, col ) );
      break;
    case 4: // paste
      state->set_string ( row, col, state->get_from_paste() );
      state->update();
      state->draw_list();
      break;
    default : break;
    }
}

void obj_frame::menu_tree ( Widget widget, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t number = reinterpret_cast<intptr_t>(client_data);
  obj_frame *state = ( obj_frame*) evm_get_info_pointer ( widget );
  TR_DEBUG1( LWF_TOOL, BIT_13, 0, "obj_frame::menu_tree( %td)", number );
  switch ( number )
    {
    case 2:
      state->spawnTool(XtWindow(widget),state->getSelectRow());
      break;
    case 3: //2New External Reference...
      manage_eref_dialog(EREF_MODE_NEW);
      break;
    case 4: //3Move to External Reference...
      manage_eref_dialog(EREF_MODE_MOVE);
      break;
    case 5: // 4Move to Top
      state->move_selected_nodes (O_MOVE_2TOP);
      break;
    case 6:// 5Move to Bottom
      state->move_selected_nodes (O_MOVE_2BOTTOM);
      break;
    case 7: break; // sep --------------
    case 8: spawn_find_box(); break; // 7find...
    case 9: // 8delete whatever
      state->pre_delete_objects();
      break;
    case 10: break; // sep-------------
    case 11: //10cut
      state->pre_cut_objects();
      break;
    case 12: //11paste
      state->paste_cut_objects();
      break;
    default :
      break;
    }
}

void obj_frame::set_col_flag ( int column, int flag )
 {
   switch ( column )
     {
     case 1: col_type = flag; break;
     case 2: col_usage = flag; break;
     case 3: col_load = flag; break;
     case 4: col_dir = flag; break;
     case 5: col_file = flag; break;
     case 6: col_comment = flag; break;
     }
   column_eval();
 }

BaseSymbol *obj_frame::find_object_named ( const char *xname )
{
  BaseSymbol* obj = NULL, *seek = NULL;
  TR_DEBUG1 ( LWF_TOOL, BIT_15, 0, "find_object_named (%s)", EV_NS(xname) );

  if ( xname == NULL ) return NULL;
  if ( strcmp ( xname, "root" ) ==  0 ) return NULL;

  SharedMemory::lock shmLock; // get semaphore
  obj = TR_FindSymbol( xname );
  if (obj) return obj; // it was a normal object

  obj = lookup_eref_file ( xname );
  if (obj) return obj; // it was a normal object

  return NULL;
}

int obj_frame::move_from_valid (BaseSymbol *paren )  // pseudo validate
{
  if ( paren )
    {
      if ( is_readonly( paren ) ) return False;
      if ( is_cadence ( paren ) ) return False;
      if ( is_pattern ( paren ) ) return False;
      // check to see if its inside a pattern extref.
      BaseSymbol *parentbs = paren->GetExternalRef();
      if ( parentbs )
	if ( is_pattern( parentbs ) ) return False;

      // we can use this technique to not allow drags from RO extrefs too!

    }
  return True;
}

int obj_frame::move_to_valid (BaseSymbol *paren  ) // pseudo validate
{
  if ( paren )
    {
      if ( is_readonly( paren ) ) return False;
      if ( is_cadence ( paren ) ) return False;
      if ( is_pattern ( paren ) ) return False;
      // dont drop on patterns either!
      BaseSymbol *parentbs = paren->GetExternalRef();
      if ( parentbs )
	if ( is_pattern( parentbs ) ) return False;
    }
  return True;
}

// an enhancement to this method would be to have it
// continue seeeking after it finds a match...
void obj_frame::find_and_view ( char* seek_string )
{
  TR_DEBUG1 ( LWF_TOOL, BIT_15, 0, " find_and_view (%s)", EV_NS(seek_string ) );
  char *str = NULL;
  SharedMemory::lock shmLock;

  tree_node *found = NULL;
  if ( DataSource )
    {
      // search visibles...
      int nn, num = DataSource->num_visible();
      for ( nn=0; nn<num; nn++)
	{
	   found = DataSource->get_visible(nn);
	   if ( found )
	     {
	       if ( found->get_data() )
		 if ( strcmp ( EV_NS( found->get_data()->GetName()), EV_NS(seek_string) ) == 0 )
		   {  //if its there,
		     DataSource->clear_all_selects(); // clear selects
		     found->set_sel(TF_SELECT_YES); // select target
		     setScrollRow ( nn );// scroll to target
		     update();

             // 80397 01-14-2004 MEM
             EVM_position_scrollbar ( getVsb(), nn, False );

             draw_list();
		     return;
		   }
	     }

	}
    }
}

void obj_frame::pre_delete_objects()
{
  if (! XtIsRealized(deleteBox ))
    {
      XtUnmanageChild(XmMessageBoxGetChild( deleteBox, XmDIALOG_HELP_BUTTON));
    }
  XtManageChild(deleteBox );
}

void obj_frame::pre_cut_objects()
{
  if ( cut_paste->list_length() > 0 )
    {
      if (! XtIsRealized(cutBufferBox ))
	{
	  XtUnmanageChild(XmMessageBoxGetChild( cutBufferBox, XmDIALOG_HELP_BUTTON));
	}
      XtManageChild(cutBufferBox );
    }
  else // just do it
    {
      cut_selected_objects();
    }
}

void obj_frame::cut_selected_objects()
{
  const char *node_name = NULL;
  tree_node **copyb = NULL;
  int count =0, num, nn;
  BaseSymbol *move = NULL, *objx = NULL;
  SharedMemory::lock shmLock;

  num = DataSource->num_selected(); // move the sel objs in here
  TR_DEBUG1 ( LWF_TOOL, BIT_15, 0, "cut_selected_objects() = %d", num );
  if ( num > 0 )
    {
      copyb = new tree_node *[num];  // create memory
      // EV_ASSERT0 ( copyb, "copyb is NULL, out of memory." );  // tell me if were out of power
      for ( nn=0; nn<num; nn++) copyb[nn] = NULL; // init our mem
      DataSource->get_all_selected ( copyb );   // get the goods

      cut_paste->clear_list(); // dump old cut_paste buffer....

      for ( nn=0; nn<num; nn++ )
	{
	  if ( copyb[nn] )
	    {
	      if ( copyb[nn]->get_data() )
		{
		  node_name = copyb[nn]->get_data()->GetName();
		  if ( node_name )
		    {
		      cut_paste->set_entry ( count++, node_name );
		      // now put the node in limbo...
		      EVO_ExternalRef::removing_object(copyb[nn]->get_data() ); // unconnect from eva list
		      DataSource->disconnect_links ( copyb[nn] ); // blind the tree data structs
		    }
		}
	    }
	}
      delete [] copyb;
      resync_size();
      draw_list();
    }
}

void obj_frame::paste_cut_objects()
{
  BaseSymbol *mover = NULL, *anchor = NULL;
  char *node_name = NULL;
  tree_node **copyb = NULL;
  int count = 0, num, nn;

  num = DataSource->num_selected();// move the sel objs in here
  TR_DEBUG1 ( LWF_TOOL, BIT_15, 0, " paste_cut_objects () = %d", num );
  copyb = new tree_node *[num];
  // EV_ASSERT0 ( copyb, "copyb is NULL, out of memory." );
  for ( nn=0; nn<num; nn++) copyb[nn] = NULL;
  DataSource->get_all_selected ( copyb );

  // if there are no selected objects, put at top/bot of list
  // otherwise put them before the 1st selected object.

  SharedMemory::lock shmLock; // get duh semaphore
  count = cut_paste->list_length();
  if ( num == 0 )
    {
      for ( nn = 0; nn<count; nn++ ) // go thru the list & covelese.
	{
	  mover = find_object_named ( cut_paste->get_entry(nn) );
	  if ( mover )
	    {
	      EV_CURTP->AppendObjectInEva( mover );
	    }
	}
    }
  else
    {
      anchor = copyb[0]->get_data();
      for ( nn = 0; nn<count; nn++ ) // go thru the list & covelese.
	{
	  mover = find_object_named ( cut_paste->get_entry(nn) );
	  if ( mover )
	    {
	      EVO_ExternalRef::adding_object( mover, anchor ); // and jam
	    }
	}
      delete [] copyb;
    }

  cut_paste->clear_list(); // dump old cut_paste buffer....
  if ( get_tool_mode() == 0 ) eva_order(); // redisplay list OR face the concequences!
}

void obj_frame::scroll_horz(Widget, XtPointer xframe, XmScrollBarCallbackStruct *acs ) // scroll bar behavior
{
  obj_frame *frame = (obj_frame *)xframe;
  switch ( acs->reason )
    {
    case XmCR_VALUE_CHANGED: case XmCR_DRAG:
      frame->setScrollCol( acs->value );
      break;
    default : break;
    }
  frame->update();
  frame->draw_list();
}

void obj_frame::scroll_vert(Widget, XtPointer xframe, XmScrollBarCallbackStruct *acs ) // scroll bar behavior
{
  obj_frame *frame = (obj_frame *)xframe;
  switch ( acs->reason )
    {
    case XmCR_VALUE_CHANGED: case XmCR_DRAG:
      frame->setScrollRow( acs->value );
      break;
    default : break;
    }
  frame->update();
  frame->draw_list();
}

void obj_frame::range_select_from_row( int current_row )
{
  TR_DEBUG1 ( LWF_TOOL, BIT_15, 0, "obj_frame::range_select_from_row(%d)", current_row );
  // find whats already selected, then play games.
  int first = 32000, last = -1, count = 0;
  tree_node *found = NULL;
  if ( DataSource )
    {
      // search visibles...
      int nn, num = DataSource->num_visible();
      for ( nn=0; nn<num; nn++)
	{
	  found = DataSource->get_visible(nn);
	  if ( found )
	    {
	      if ( found->get_sel() == TF_SELECT_YES )
		{
		  if ( nn < first )first = nn;
		  if ( nn > last ) last = nn;
		  count ++;
		}
	    }
	}
      if ( count > 0 ) // we got work to do.
	{
	  if ( current_row > last ) // select from first to current row
	    {
	      for ( nn=first; nn<current_row; nn++)
		{
		  found = DataSource->get_visible(nn);
		  if ( found )
		    found->set_sel( TF_SELECT_YES );
		}
	    }
	  else if ( current_row < first ) // select from current row to last
	    {
	      for ( nn=current_row; nn<last; nn++)
		{
		  found = DataSource->get_visible(nn);
		  if ( found )
		    found->set_sel( TF_SELECT_YES );
		}
	    }
	}

    }
}

int obj_frame::toggle_folder_state ( int row, int bgox, int xpos, int level )
{
  int what_happened = 0; // we just selected
  TR_DEBUG4 ( LWF_TOOL, BIT_15, 0, "obj_frame::toggle_folder_state (%d,%d,%d,%d)", row, bgox, xpos,level  );
  if ( DataSource )
    {
      tree_node *tn = DataSource->get_visible(row);
      if ( tn )
	{
	  if ( xpos > ( LEVEL_QUANTA * (level) ) + bgox && xpos < ( LEVEL_QUANTA * (level + 1))+bgox ) // in the box ???
	    {
	      if ( is_folder(tn) )
		{
		  if ( tn->get_state() == TF_TREE_FOLDER_CLOSED )
		    tn->set_state (TF_TREE_FOLDER_OPENED );
		  else tn->set_state (TF_TREE_FOLDER_CLOSED );
		  resync_size();
		  what_happened = 1; // we toggled!
		}
	      else // its a 'file', just toggle it
		{
		  if (  tn->get_sel() == TF_SELECT_YES)
		    tn->set_sel(TF_SELECT_NO);
		  else
		    tn->set_sel(TF_SELECT_YES);
		}
	    }
	  else // select toggle
	    {
	      if (  tn->get_sel() == TF_SELECT_YES)
		tn->set_sel(TF_SELECT_NO);
	      else
		tn->set_sel(TF_SELECT_YES);
	    }
	  update();
	  draw_list();
	}
    }
  return ( what_happened );
}

int obj_frame::get_selected_items ( tree_node **buffer )
{
  if ( DataSource )
    return ( DataSource->get_all_selected ( buffer ) );
  return 0;
}

int obj_frame::select_number ()
{
  if ( DataSource )
    return ( DataSource->num_selected());
  return 0;
}


void obj_frame::spawnTool(Window wid, int row )
{
  tree_node *tn = NULL;
  BaseSymbol *bs = NULL;
  BaseSymbol *bsTestProg = NULL; // 117048 07-14-2008 AE

  if ( DataSource )
    tn = DataSource->get_visible(row);
  if ( tn )
    bs = tn->get_data();
  if( bs != NULL )
    {
      SharedMemory::lock shmLock;  // get semaphore

      // 117048 07-14-2008 AE begin -- special case
      if (bs->GetType() == EV_TEST_PROG)
      {
         const char *bsName = EV_NS(bs->GetName());
         const char *bsField = "ObjName";
         int fnlen = strlen(bsName)+strlen(bsField)+2;
         char *bsFullName = new char[fnlen];
         sprintf(bsFullName, "%s.%s", bsName, bsField);
         Expr *expr = BaseSymbol::ExprLookup(bsFullName);
         if (expr)
         {
            bsTestProg = (BaseSymbol*)expr;
         }
         delete [] bsFullName;
      }
      // 117048 07-14-2008 AE end -- special case
      EV_Comm *comm = NULL;
      EV_Comm_tool_ref toolx = evtype_to_tool ( bs->GetType() );

      comm = get_comm_slot ( toolx ); // have we made a tool yet?
      if ( comm == NULL ) // no we havent, make one
	{
	  commholder = EV_CURTP->GetCommContainer();
	  if (commholder)
	    {
	      comm = commholder->alloc_comm (parent_comm, wid,toolx,bs);
	      if( comm != NULL )
		{
          comm->set_tool_name(toolx); // 117829 07-23-2008 AE - fix the tool name - not always correct - why?
		  comm->examine_object (bsTestProg ? bsTestProg : bs); // 117048 07-14-2008 AE
		  add_ev_comm_slot ( toolx, comm );
		}
	    }

	}
      else // yes we have, just examine the object
	{
      comm->examine_object (bsTestProg ? bsTestProg : bs); // 117048 07-14-2008 AE
	}
    }
}

void obj_frame::select_clear()
{
  if ( DataSource )
    DataSource->clear_all_selects();
}

void obj_frame::change_text(Widget text_widget, XtPointer client, XtPointer) // command line
{
  obj_frame *frame = (obj_frame *)client;
  char *new_data = XmTextGetString(text_widget);
  int row = frame->getSelectRow();
  int col = frame->getSelectCol();
  TR_DEBUG3 ( LWF_TOOL, BIT_15, 0, "obj_frame::change_text (%d,%d,%s)", row,col, EV_NS(new_data) );
  frame->set_string ( row, col, new_data );
  frame->update();
  frame->draw_list();
  if ( new_data ) XtFree (new_data);
}


Boolean obj_frame::autoscroll_up ( XtPointer client ) // work procs for autoscrolling
{
  obj_frame *frame = ( obj_frame *)client;
  int now_scroll = frame->getScrollRow();  // find scroll row
  TR_DEBUG1 ( LWF_TOOL, BIT_15, 0, "obj_frame::autoscroll_up() from %d", now_scroll );
  if ( now_scroll <= 0 )// are we at min row ?
    {
      XtRemoveWorkProc( frame->get_wpid());
      return True; // were done
    }
  else
    now_scroll--;
  // update ; display
  frame->setScrollRow ( now_scroll );
  frame->update();
  frame->draw_list();
  EVM_position_scrollbar ( frame->getVsb(), now_scroll, False );
  return False;
}

Boolean obj_frame::autoscroll_down ( XtPointer client ) // work procs for autoscrolling
{
  obj_frame *frame = (obj_frame *)client;
  int now_scroll = frame->getScrollRow();  // find scroll row
  TR_DEBUG1 ( LWF_TOOL, BIT_15, 0, "obj_frame::autoscroll_down () from %d", now_scroll );
  if ( now_scroll >= frame->getLocalRows() )// are we at max row ?
    {
      XtRemoveWorkProc( frame->get_wpid());
      return True; // were done
    }
  else
    now_scroll++;
  // update ; display
  frame->setScrollRow ( now_scroll );
  frame->update();
  frame->draw_list();
  EVM_position_scrollbar ( frame->getVsb(), now_scroll, False );
  return False;
}


void obj_frame::x_events ( Widget dav, XtPointer xframe, XEvent *event )  // x event handler
{
  obj_frame *frame = (obj_frame *)xframe;
  bgo_frame  *selectedBgo = NULL, *lastSelected = NULL;
  static int firstXpose = True;
  static Time oldtime;
  switch ( event->type )
    {
    case Expose :
      if ( firstXpose ) // build/fix the screen on the 1st expose event received.
        {
	  iCOORD *xco = frame->get_coord();
	  xco->swid = XtWindow(dav);
	  frame->resync_size(); // update();
	  firstXpose = False;
        }
      do  // to compress the expose events in the queue
        {
	  ;
        }
      while ( XCheckWindowEvent( XtDisplay(dav), XtWindow(dav), ExposureMask, event) );
      frame->draw_list();
      break;
    case ConfigureNotify : // happend when the window is resized
      frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height, True );
      frame->update();
      break;
    case ButtonPress:
      if ( event->xbutton.button == 1 )
        {
	  int xrow, xcol;
	  selectedBgo = (bgo_frame*)frame->findBgo ( event->xbutton.x, event->xbutton.y ); //lookup the cell
	  if (selectedBgo)
            {
	      xrow = selectedBgo->getAppRow();
	      xcol = selectedBgo->getAppCol();
	      if ( xrow == -1 && xcol == -1 ) return; // do nothing in the corner...
	      if ( xcol == -1 )
		{
		  lastSelected = frame->get_frame_bgo( frame->getSelectRow(),frame->getSelectCol() );
		  if (lastSelected)// anything selected normally ??
		    {
		      lastSelected->setSelect(0); //if so, undo it
		      lastSelected->show();
		    }
		  frame->setAppSelect(-2,-2 ); //defeat normal selection
		  int nselected = frame->select_number();
		  if ( nselected > 0)
		    {
		      // dbl-click -launch the tool on the object -BB 022603
		      if( DoubleClickAction( event->xbutton.time,oldtime,delta_click))
		      {
			      frame->spawnTool(XtWindow(dav), xrow);
		      }
		      if ( event->xbutton.state & ShiftMask )
			{
			  frame->range_select_from_row ( xrow );
 			}
		      else if ( event->xbutton.state & ControlMask )
			{
			}
		      else
			{
			  frame->select_clear();
 			}
		    }
		  int didit = frame->toggle_folder_state ( xrow,
							   selectedBgo->xPos(),
							   event->xbutton.x,
							   selectedBgo->getIdentity(BGO_23) );
		  ev_ProcessTraversal( frame->getCmd(), XmTRAVERSE_CURRENT );
		  nselected = frame->select_number();
		  if ( nselected == 1 && didit == 0 )
		    {
		      frame->setAppSelect(xrow, xcol ); // allow semi-normal selection
		      XmTextSetString( frame->getCmd(), (char *)frame->get_string(xrow, xcol) );
		    }
		  else
		    {
		      XmTextSetString( frame->getCmd(), (char *)"" );
		    }
		}
	      else // normal selection behavior in the other columns
		{
		  frame->select_clear(); // clear tree selections
		  lastSelected = frame->get_frame_bgo( frame->getSelectRow(), frame->getSelectCol() );
		  if (lastSelected)// anything selected normally ??
		    {
		      lastSelected->setSelect(0); //if so, undo it
		      lastSelected->show();
		    }
		  frame->setAppSelect( xrow, xcol ); // sets selected row, col which is relative to the
		  if (selectedBgo ) //do select, so we can FIND it!
		       selectedBgo->setSelect(1);

		  if ( frame->getSelectedBgo() ) // move string of selected cell to command line
		    {
		      ev_ProcessTraversal( frame->getCmd(), XmTRAVERSE_CURRENT );
		      XmTextSetString( frame->getCmd(), (char *)frame->get_string(xrow, xcol) );
		    }
		  else
		    {
		      XmTextSetString( frame->getCmd(), (char *)"" );
		    }
		  frame->simpleConnect();
		  frame->draw_list();
		}
	    }
	  else // didnt click anywhere meaningful, ignore or undo all selects
	    {
	    }
        }

      if ( event->xbutton.button == 2 ) // this is for cell resizing in the matrix
	{
	  Gcm *gcm = frame->get_gcm();
	  XRectangle Rc[1];
	  Rc[0].x = Rc[0].y = 0;
	  Rc[0].width = Rc[0].height = 32000;
	  XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rc, 1, Unsorted );
	  int is_wacked = frame->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	  if ( is_wacked == False )
	    frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	}

      if ( event->xbutton.button == 3 )
	{
	  evm_multimenu *menu = frame->get_menu();  // return menu object
	  if ( menu )
	    {
	      int scol = OMT_COL_NONE;
	      selectedBgo = (bgo_frame*)frame->findBgo ( event->xbutton.x, event->xbutton.y );
	      if (selectedBgo) // handle name column differently because of mulitselect
		{
		  if ( selectedBgo->getAppCol() == -1 ) scol = -1;
		  else scol = frame->getSelectCol();
		}
	      else scol = frame->getSelectCol();
	      switch ( frame->ui_col (scol) )
		{
		case OMT_COL_NAME:
			{	// shade the menu for appropriate actions -BB 3/3/2003
			if(( selectedBgo != NULL ) && selectedBgo->setSelect(BGO_QUERY) &&
				( selectedBgo->getIdentity( BGO_SELECT_DISABLE ) == 0 ) &&
		    		( selectedBgo->getIdentity(BGO_22) == 1)) // selected and is an object
			{ // selected an entry
		  	int nselected = frame->select_number();
			if( nselected == 1 )
				menu->enable_menu_entry ( 0, 2 );
			menu->enable_menu_entry ( 0, 4 );
			menu->enable_menu_entry ( 0, 5 );
			menu->enable_menu_entry ( 0, 6 );
			menu->enable_menu_entry ( 0, 9 );
			menu->enable_menu_entry ( 0, 11 );
			menu->enable_menu_entry ( 0, 12 );
			}
			else
			{ // no entry selected
			menu->disable_menu_entry ( 0, 2 );
			menu->disable_menu_entry ( 0, 4 );
			menu->disable_menu_entry ( 0, 5 );
			menu->disable_menu_entry ( 0, 6 );
			menu->disable_menu_entry ( 0, 9 );
			menu->disable_menu_entry ( 0, 11 );
			menu->disable_menu_entry ( 0, 12 );
			}
			menu->popup_menu ( 0, (XButtonPressedEvent*) event );
			}
			break;
		case OMT_COL_TYPE: menu->popup_menu ( -1, (XButtonPressedEvent*) event );  break;
		case OMT_COL_USAGE: menu->popup_menu ( -1, (XButtonPressedEvent*) event ); break;
		case OMT_COL_LFLAG: menu->popup_menu ( 1, (XButtonPressedEvent*) event );  break;
		case OMT_COL_DIR:
		  {
		    if ( frame->is_extref_row( frame->getSelectRow() ) )
		      {
			menu->enable_menu_entry ( 2, 2 );
			menu->enable_menu_entry ( 2, 3 );
		        menu->enable_menu_entry ( 2, 4 );
		      }
		    else
		      {
			menu->disable_menu_entry ( 2, 2 );
			menu->disable_menu_entry ( 2, 3 );
			menu->disable_menu_entry ( 2, 4 );
		      }
		    menu->popup_menu ( 2, (XButtonPressedEvent*) event );
		  }
		break;
		case OMT_COL_FILE:
		  {
		    if ( frame->is_extref_row( frame->getSelectRow() ) )
		      {
			menu->enable_menu_entry ( 2, 2 );
			menu->enable_menu_entry ( 2, 3 );
			menu->enable_menu_entry ( 2, 4 );
		      }
		    else
		      {
			menu->disable_menu_entry ( 2, 2 );
			menu->disable_menu_entry ( 2, 3 );
			menu->disable_menu_entry ( 2, 4 );
		      }
		    menu->popup_menu ( 2, (XButtonPressedEvent*) event );
		  }
		break;
		case OMT_COL_COMMENT:
		  {
		    menu->enable_menu_entry ( 2, 2 );
		    menu->enable_menu_entry ( 2, 3 );
		    menu->enable_menu_entry ( 2, 4 );
		    menu->popup_menu ( 2, (XButtonPressedEvent*) event );
		  }
		  break;
		case OMT_COL_NONE:
		  {
		  menu->popup_menu ( -1, (XButtonPressedEvent*) event );
		  }
		  break;
		default:
		  {
		  menu->popup_menu ( -1, (XButtonPressedEvent*) event );
		  }
		  break;
		}
	    }
	}
        oldtime = event->xbutton.time;
      break;
    case EnterNotify :
      {
	if ( frame->get_wpid() != 0 )
	    XtRemoveWorkProc( frame->get_wpid());
      }
    break;
    case LeaveNotify : // this is for cell resizing in the matrix
      {
	int lax = event->xcrossing.x;
	int lay = event->xcrossing.y;
	int bu = event->xcrossing.state; // button/shift/control
	int mo = event->xcrossing.mode;
	int de = event->xcrossing.detail;

	if (( bu & 512 ) && frame->getDragMode() == NO_RESIZE_ZONE ) // mouse button 2 and not resizing col
	  { // and 512 IS the mask for button 2!  (Button2Mask)
	    //  fprintf (stderr, "thank you for visiting X%d,Y%d:%d-%d-%d\n", lax, lay, bu, mo, de );
	    if ( lay <= 0 && lax > 0 )
	      frame->set_wpid ( XtAppAddWorkProc( XtWidgetToApplicationContext(dav),
						  frame->autoscroll_up, (XtPointer)frame ));
	    if ( lay > 0 && lax > 0 )
	      frame->set_wpid (  XtAppAddWorkProc( XtWidgetToApplicationContext(dav),
						   frame->autoscroll_down, (XtPointer)frame) );
	  }
	else
	  {
	    frame->DragCancel();
	    frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
	  }
      }
    break;
    case ButtonRelease:
      if ( event->xbutton.button == 2 )
        {
	  frame->DropSiteUpdate ( event->xbutton.x, event->xbutton.y,event->xbutton.state );
	  frame->stopDragArea( event->xbutton.x, event->xbutton.y );
        }
      break;
    case MotionNotify:
      if ( event->xmotion.state & Button2Mask )  // this is for cell resizing in the matrix
	frame->motionDragArea( event->xmotion.x, event->xmotion.y );
      break;
    default :
      break;
    }
}

bgo_frame* obj_frame::userCreateBgo()   // you may need this later...
{
  tBgo* return_bgo = new tBgo(local_coord, local_gcm);
  return_bgo->setFont(1);
  return_bgo->setIdentity(BGO_SELECT_DISABLE, 0 );    // not disabled
  return_bgo->setIdentity(BGO_BG, COLOR_BG );  // cell select
  return_bgo->setIdentity(BGO_FG, COLOR_TEXT );  // cell select
  return_bgo->setIdentity(BGO_21, 0);  // has next
  return_bgo->setIdentity(BGO_22, 0);  // file|folder
  return_bgo->setIdentity(BGO_23, 0);  // level
  return ((bgo_frame*)return_bgo);   // send it back to matrix_frame::getBgo()
}


bgo_frame* obj_frame::get_frame_bgo( int row, int col ) // walks the displayable cells find the requested one
{
  int arow = -1 , acol = -1, count = 0;
  for ( count=0; count<cache_length; count++ ) // walk thru the cache of bgos that are created
    {
      if ( bgo_cache[count] != NULL )
	if ( bgo_cache[count]->getSafe() == True ) // are we actively using it ?
	  {
	    arow = bgo_cache[count]->getAppRow();  // retrieve the normalized cell location that has
	    acol = bgo_cache[count]->getAppCol();  // been encoded in it during update().
	    if ( arow == row && acol == col )
	      return (bgo_cache[count]);
	  }
    }
  return ( NULL );
}


void obj_frame::resync_size()
{
  if ( DataSource )
    {
      DataSource->rebuild_visible();
      // find out the number of steps for each dimension
      int rows = DataSource->num_visible(); // get number of datasource rows
      setAppRows(rows);
      if ( rows <= 0 ) rows = 1;
      setLocalRows(rows);

      int cols = OBJX_COLUMNS; // get number of datasource columns
      setAppCols(cols);
      if ( cols <= 0 ) cols = 1;
      setLocalCols(cols);
    }
  else // no datasource, just fill the screen
    {
      setAppRows(20);
      setLocalRows(20);
      setAppCols(OBJX_COLUMNS);
      setLocalCols(OBJX_COLUMNS);
    }
  update();  // Layout BGOS, see how many will be on screen,
  // then adjust the scroll bars too.

  int max_out = getLocalRows() - getCreatedRows();
  int now_scroll = getScrollRow();
  if ( now_scroll > getLocalRows() ) // relieve Warnings from row scrollbar
    {
      setScrollRow ( max_out );
      EVM_position_scrollbar ( getVsb(), max_out, False );
      update();
    }

  int slider_size = getCreatedRows()-2;
  if ( getCreatedRows() < 2 ) slider_size = 1;
  EVM_configure_scrollbar ( getVsb(), getLocalRows()+1,
                              slider_size, 1, slider_size );
  // scroll all the way!
  slider_size = 1; // getCreatedCols()- 2;
  if ( getCreatedCols() < 2 ) slider_size = 1;
  EVM_configure_scrollbar ( getHsb(), getLocalCols(),
			    slider_size, 1, slider_size );
}


void obj_frame::simpleConnect()  //  walks the displayable cells and assigns text and other attributes.
{
  int arow = -1, acol = -1, count = 0, objclass = 0;
  tree_node *tn = NULL;
  for ( count=0; count<cache_length; count++ ) // walk thru the cache of bgos that are created
    {
      if ( bgo_cache[count] != NULL )
	{
	  if ( bgo_cache[count]->getSafe() == True ) // are we actively using it ?
	    {
	      arow = bgo_cache[count]->getAppRow();  // retrieve the normalized cell location that has
	      acol = bgo_cache[count]->getAppCol();  // been encoded in it during update().

	      if ( getSelectRow() == arow && getSelectCol() == acol ) // normal select mechanism....
		bgo_cache[count]->setSelect(1);

	      if ( DataSource )
		tn = DataSource->get_visible(arow);
	      else tn = NULL;

	      if ( acol == -1 )
		{
		  if ( tn )
		    {
		      objclass = classify_symbol(tn->get_data());
		      bgo_cache[count]->setIdentity( BGO_22, tn->get_state() );  // tag as folder
		      bgo_cache[count]->setIdentity( BGO_23, tn->get_level() );  // set level
		      bgo_cache[count]->setSelect( tn->get_sel() );
		      bgo_cache[count]->setIdentity( BGO_FG, objclass );
		      // classify node...when we see differnt kind of erefs
		      if ( is_readonly (tn->get_data()) )
			bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
		    }
		}

	      if ( arow < 0 )
		bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );

	      if ( acol >= 0 && acol < OMT_COL_LAST )
		{
		  switch ( scolumns[acol] )
		    {
		    case OMT_COL_DIR:
		    case OMT_COL_FILE:
		      if ( get_tool_mode() == TOOL_MODE_OBJECT )
			{
			  if ( tn )
			    if ( is_extref( tn->get_data()) == False )
			      bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
			}
		      break;
		    case OMT_COL_TYPE:
		    case OMT_COL_USAGE:
		      bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
		      break;
		    case OMT_COL_COMMENT:
		      if(tn)
                         if (read_only_comment(tn->get_data())) bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
                      break;
                    default : break;
		    }
		}
	      bgo_cache[count]->setName( get_string(arow, acol) ); // get the string for the cell.
	    }
	}
    }
}

int obj_frame::DragStart ( int xpos, int ypos, int modifier_key )  // user drag and drop 1-6-94 VG
{
  bgo_frame *selectedBgo = NULL;

  setDropStatus( False );
  selectedBgo = findBgo ( xpos, ypos );
  if ( selectedBgo )
    {
      int row = selectedBgo->getAppRow();
      int col = selectedBgo->getAppCol();
      if ( row >= 0 )
	if ( selectedBgo->qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE )
	  {
	    if ( modifier_key & ControlMask )
	      {
		local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor ); // 1-6-94 VG
	      }
	    else
	      {
		local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor ); // 1-6-94 VG
	      }
	    setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );  // for drag and drop 1-6-94 VG
	    setDropStatus( True );
	  }
    }
  return ( getDropStatus() );
}

void obj_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key ) // user drag and drop 1-6-94 VG
{
  bgo_frame *destBgo = NULL;
  tree_node **copyb = NULL;
  int num, nn;
  if ( getDropStatus() == True )
    {
      XUndefineCursor( local_gcm->get_display(), local_coord->swid );
      XFlush( local_gcm->get_display() );
      destBgo = findBgo ( xpos, ypos );
      if ( destBgo )
	{
	  int row = destBgo->getAppRow();
	  int col = destBgo->getAppCol();

	  if ( (row == getDragSource(EV_DRAG_ROW)) && (col == getDragSource(EV_DRAG_COL)) ) // dont drop on self!!!
	    {
    	      setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
	      setDropStatus ( False );
	      return;
	    }

	  if ( (row >= 0) && (col == -1) && (get_tool_mode() == TOOL_MODE_EVA)) // this is what we do...
	    {
	      if ( DataSource )
		{
		  SharedMemory::lock shmLock; // get duh semaphore
		  BaseSymbol *anchor = NULL, *child = NULL, *mover = NULL, *oldprev = NULL;
		  tree_node *tn = DataSource->get_visible(row);
		  if ( tn )
		    {
		      if ( is_folder(tn) ) // drop site is a folder
			{
			  num = DataSource->num_selected(); // move the sel objs in here
			  if ( num > 0 )
			    {
			      copyb = new tree_node *[num];
			      // EV_ASSERT0 ( copyb, "copyb is NULL, out of memory." );
			      for ( nn=0; nn<num; nn++) copyb[nn] = NULL;
			      DataSource->get_all_selected ( copyb );

			      if ( modifier_key & ControlMask ) // move ahead of folder, instead of into it.
				{
				  // this is suppose to be for dropping a group of objects
				  // on top of a folder and have it be inserted before the
				  // folder, instead of going into the folder. We'll have to
				  // do this by hand because there is no stock extref code
				  // that will do this.
				  anchor = tn->get_data(); // we are relative the actual drop folder
				  if ( move_to_valid(anchor) )
				    {
				      for ( nn=0; nn<num; nn++)
					{
					  mover = copyb[nn]->get_data();
					  if ( mover )
					    {
					      if ( move_from_valid(mover) )
						{
						  TR_DEBUG2 ( LWF_TOOL, BIT_15, 0, "EVO_ExternalRef::adding_object (%s, %s) daf ",
							      EV_NS(mover->GetFullName() ), EV_NS( anchor->GetFullName() ) );

						  DataSource->set_before ( copyb[nn], tn );  // update ui
						  EVO_ExternalRef::removing_object( mover ); // fix objectland

						  if ( anchor == EV_CURTP->GetFirstObjectInEva() ) // handling if its the 1st object in eva
						    {
						      TR_DEBUG0 ( LWF_TOOL, BIT_15, 0, "EVO_ExternalRef::adding_object() daf, anchor = 1st" );
						      EV_CURTP->SetFirstObjectInEva ( *mover );
						      anchor->SetPrevEvaObject(mover);
						      mover->SetNextEvaObject(anchor);
						    }
						  else if ( mover != anchor ) // anchor is normal - is not working correctly!!!!!
						    {          // find out what EVO_External_Ref::adding_object() does!
						      TR_DEBUG0(LWF_TOOL,BIT_15,0,"EVO_ExternalRef::adding_object() daf, anchor = normal" );
						      EVO_ExternalRef* aext = (EVO_ExternalRef*)anchor->GetExternalRef();
						      BaseSymbol* aprev = anchor->GetPrevEvaObject();

						      mover->SetNextEvaObject(anchor);
						      mover->SetPrevEvaObject(aprev);
						      mover->SetExternalRef( aext, 0 );
						      anchor->SetPrevEvaObject(mover);
						      if (aprev)
							aprev->SetNextEvaObject( mover );
						    }
						}
					      else // drag object invalid
						{
						 UpdateStatus( "Drag object invalid" );
						}
					    }
					}
				    }
				  else // move to location invalid
				    {
				       UpdateStatus( "Drop site invalid" );
				    }
				}
			      else // drop into a folder
				{
				  anchor = tn->get_data();
				  if ( move_to_valid(anchor) )
				    {
				      for ( nn=0; nn<num; nn++)
					{
					  mover = copyb[nn]->get_data();
					  if ( mover )
					    {
					      if ( move_from_valid(mover ) )
						{
						  TR_DEBUG2 ( LWF_TOOL, BIT_15, 0, "EVO_ExternalRef::adding_object (%s, %s) dof ",
							      EV_NS(mover->GetFullName() ), EV_NS( anchor->GetFullName() )  );
						  if ( mover != anchor )
						    {
						      DataSource->into_folder_last ( copyb[nn], tn );
						      EVO_ExternalRef::removing_object( mover );
						      EVO_ExternalRef::adding_object(mover, anchor);
						    }
						}
					      else // move from location invalid
						{
						  UpdateStatus( "Drag object invalid" );
						}
					    }
					}
				    }
				  else // move to location invalid
				    {
				       UpdateStatus( "Drop site invalid" );
				    }
				}
			      delete [] copyb;
			      copyb = NULL;
			      DataSource->clear_all_selects();
			      resync_size();
			      draw_list();
			    }
			}
		      else // drop onto an object
			{
			  anchor = tn->get_data(); // where are we going today?
			  if ( move_to_valid ( anchor))
			    {
			      num = DataSource->num_selected(); // move the sel objs in here
			      if ( num > 0 )
				{
				  copyb = new tree_node *[num];
				  // EV_ASSERT0 ( copyb, "copyb is NULL, out of memory." );
				  for ( nn=0; nn<num; nn++) copyb[nn] = NULL;
				  DataSource->get_all_selected ( copyb );
				  for ( nn=0; nn<num; nn++)
				    {
				      mover = copyb[nn]->get_data();
				      if ( mover )
					{
					  if ( move_from_valid (mover) )
					    {
					      TR_DEBUG2 ( LWF_TOOL, BIT_15, 0, "EVO_ExternalRef::adding_object ( %s, %s ) doo",
							  EV_NS(mover->GetFullName() ), EV_NS( anchor->GetFullName() ) );
					      if ( anchor == NULL ) // do append
						{
						  TR_DEBUG0 ( LWF_TOOL, BIT_15, 0, "EVO_ExternalRef::adding_object() doo, anchor = NULL" );
						  DataSource->into_folder_last ( copyb[nn], get_root() );
						  EVO_ExternalRef::removing_object( mover );
						  EV_CURTP->AppendObjectInEva(  mover );
						}
					      else if ( anchor == EV_CURTP->GetFirstObjectInEva() ) // drop on head, ouch.
						{
						  TR_DEBUG0 ( LWF_TOOL, BIT_15, 0, "EVO_ExternalRef::adding_object() doo, anchor = 1st" );
						  DataSource->set_before ( copyb[nn], tn );
						  EVO_ExternalRef::removing_object( mover );
						  EV_CURTP->SetFirstObjectInEva ( *mover );
						  anchor->SetPrevEvaObject(mover);
						  mover->SetNextEvaObject(anchor);
						}
					      else if ( mover != anchor ) // normal drop
						{
						  TR_DEBUG0 ( LWF_TOOL, BIT_15, 0, "EVO_ExternalRef::adding_object() doo, anchor = somewhere" );
						  DataSource->set_before ( copyb[nn], tn );
						  EVO_ExternalRef::removing_object( mover );
						  EVO_ExternalRef::adding_object(mover, anchor);
						}
					    }
					  else // move from location invalid
					    {
					      UpdateStatus( "Drag object invalid" );
					    }
					}
				    }
				  delete [] copyb;
				  copyb = NULL;
				  DataSource->clear_all_selects();
				  resync_size();
				  draw_list();
				}
			    }
			  else // move to location invalid
			    {
			      UpdateStatus( "Drop site invalid" );
			    }
			}
		    }
		}
	      setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
	      setDropStatus ( False );
	      return;
	    }
	  else // general purpose drag and drop
	    {
	      int udrag_row = getDragSource(EV_DRAG_ROW);
	      int udrag_col = getDragSource(EV_DRAG_COL);
	      if ( udrag_row == -1 || udrag_col == -1  )
		{
		  set_motif_text( getCmd(), NULL );
		  // "Incorrect destination for drag and drop operation" );
		  setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
		  setDropStatus ( False );
		  return;
		}
	      if ( (row == udrag_row) && (col == udrag_col) )
		{
		  set_motif_text( getCmd(), NULL );
		  // "Mouse Button 2 = Move or Resize Cell, Mouse Button 2 + Control = Copy Operation" );
		  setDragSource ( -2, -2 ); // for drag and drop 1-6-94 VG
		  setDropStatus ( False );
		  return;
		}
	      if ( modifier_key & ControlMask ) // copy
		{
		  TR_DEBUG4( AXIS_TOOL,BIT_16,0,"DropSiteUpdate Copy from %d,%d to %d,%d", udrag_row,udrag_col,row,col);
		  set_string ( row, col,  EV_NS( get_string( udrag_row, udrag_col )) );
		  set_motif_text( getCmd(), get_string( udrag_row, udrag_col ) );
		  resync_size();
		  draw_list();
		  //  "Completed Copy drag and drop operation." );
		}
	      else // move
		{
		  TR_DEBUG4( AXIS_TOOL,BIT_16,0,"DropSiteUpdate Move from %d,%d to %d,%d ", udrag_row,udrag_col,row,col);
		  set_string ( row, col,  EV_NS( get_string( udrag_row, udrag_col )) );
		  set_string ( udrag_row, udrag_col, NULL );
		  set_motif_text( getCmd(), get_string( udrag_row, udrag_col ) );
		  resync_size();
		  draw_list();
		  //   "Completed Move drag and drop operation." );
		}
	      setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
	      setDropStatus ( False );

	    }
	}
    }
}

void obj_frame::DragCancel()
{
  if ( DataSource )
    {
      ///// DataSource->clear_all_selects();
      ///// DataSource->show_map();
      ///// update();
      ///// draw_list();
    }
}

void obj_frame::set_string(int row, int col, const char *string )
{
  SharedMemory::lock shmLock;     // get semaphore
  char tmp_str[2048];
  BaseSymbol *bs = NULL;
  tree_node *tn = NULL;
  TR_DEBUG3( LWF_TOOL, BIT_11, 0, " obj_frame::set_string( %d, %d, %s) ", row, col, EV_NS(string) );

  if ( row >= 0 )
    {
      if ( DataSource )
	tn = DataSource->get_visible(row);
      if (tn )
	bs = tn->get_data();

      if ( bs == NULL ) return;

      if ( col > -1 )
	{
	  switch ( scolumns[col] )
	    {
	    case OMT_COL_NAME:
	      if ( is_extref(bs) == False ) rename_basesymbol(bs, string );
	      else  // what do we do with extrefs??!!
		{
		  EVO_ExternalRef *etr = (EVO_ExternalRef*)bs;
		  etr->rename_source_file ( 0, string );
		}
	      break;
	    case OMT_COL_TYPE:
	      break; // this is not editable
	    case OMT_COL_USAGE:
	      break; // this is not editable
	    case OMT_COL_LFLAG:
	      if (string != NULL)
		{
		  if (strcmp("Cache", string) == 0 || string[0] == 'C' || string[0] == 'c' )
		    {
		      if ( bs->CacheableObject() )
			{
			  bs->SetCacheSaveFlag(ev_True);
			}
		      else
			{
			  bs->SetCacheSaveFlag(ev_False);
			}
		    }
		  else
		    {
		      bs->SetCacheSaveFlag(ev_False);
		    }
		}
	      break;
	    case OMT_COL_DIR:
	      if ( is_extref(bs) )
		{
		  EVO_ExternalRef *etr = (EVO_ExternalRef*)bs;
		  etr->set_source_path ( string );
		}
	      break;
	    case OMT_COL_FILE:
	      if ( is_extref(bs) )
		{
		  int slen = 0;
		  EVO_ExternalRef *etrx = (EVO_ExternalRef*)bs;
		  if ( XmToggleButtonGetState(autogenerateToggleButton) )
		    {
		      if ( string == NULL )
			{
			  etrx->rename_source_file( 0, NULL );
			  return;
			}
		      slen = strlen (string);
		      if ( slen == 0 )
			{
			  etrx->rename_source_file( 0, NULL );
			  return;
			}
		      if ( slen >= 4 ) // check before blast
			{
			  if ( string[slen-1]=='o'&& string[slen-2]=='v'&&
			       string[slen-3]=='e'&& string[slen-4]=='.' )
			    sprintf( tmp_str, "%s", string );
			  else sprintf( tmp_str, "%s.evo", string );
			}
		      else sprintf( tmp_str, "%s.evo", string );
		      etrx->rename_source_file( 0, tmp_str ); // put in aio file
		    }
		  else etrx->rename_source_file( 0,string); // put in aio file
		}
	      break;
	    case OMT_COL_COMMENT:  bs->PutComment( string ); break; // put in comment
	    case OMT_COL_NONE:
	    default :break;
	    }
	}
      else // its the object name column
	{
	  if ( is_extref(bs) == False ) rename_basesymbol( bs, string );
	  else  // what do we do with extrefs??!!
	    {
	      EVO_ExternalRef *etr = (EVO_ExternalRef*)bs;
	      etr->rename_source_file ( 0, string );
	    }
	}
    }
}

int obj_frame::ui_col ( int real_col )  // for popup menu selection
{
  if ( real_col >= 0 && real_col < OMT_COL_LAST )
    return scolumns[real_col];
  else if ( real_col == -1 )
    return OMT_COL_NAME;
  else return -1;
}

const char *obj_frame::get_string( int row, int col ) // the main work, to get application specific data
{                                                // into string form.
  BaseSymbol *bs = NULL;
  tree_node *tn = NULL;
  if ( row < 0 )
    {
      if ( DataSource )
      {
	  tn = DataSource->get_visible(row);
	  if (tn )
	    bs = tn->get_data();
	  else bs = NULL;
	}
      else
	{
	  bs = NULL;
	  tn = NULL;
	}
      if ( col > -1 )
	{
	  switch ( scolumns[col] )
	    {
	    case OMT_COL_NAME: return ("Object Name");
	    case OMT_COL_TYPE: return ("Type");
	    case OMT_COL_USAGE: return ("Usage");
	    case OMT_COL_LFLAG: return ("Load Flag");
	    case OMT_COL_DIR: return ("Directory");
	    case OMT_COL_FILE: return ("File Name");
	    case OMT_COL_COMMENT: return ("Comment");
	    case OMT_COL_NONE: return ("");
	    default : return ("");
	    }
	}
      else
	{
	  return ("Object Name");
	}
    }
  else
    {
      if ( DataSource )
	tn = DataSource->get_visible(row);
      if ( tn )
	bs = tn->get_data();
      if ( col > -1 )
	return( EV_NS( get_string( bs, scolumns[col], getExprDisplay()) ) ); // col2
      else return( EV_NS( get_string( bs, -1, getExprDisplay()) ) ); // col2
    }
  return ( "" );
}


int obj_frame::is_extref_row ( int row )  // for menu graying LTXun16179
{
  BaseSymbol *bs = NULL;
  tree_node *tn = NULL;
  if ( DataSource )
    {
      tn = DataSource->get_visible(row);
      if ( tn )
	bs = tn->get_data();
      SharedMemory::lock shmLock;     // get semaphore
      if ( bs)
	return ( is_extref(bs) );
    }
  return False;
}


int obj_frame::is_folder ( tree_node *target )
{
  if ( target )
    if ( target->get_type() != TF_TREE_FILE ) return True;
  return False;
}



/*   ROW and COLUMN resize functionality 6-17-93 VG
   removing T & B drag options 2/1/01 VG

   Zone layout in a "cell", the capture width of the left and right zones
    is 10 pixels presently, and the division of the top and bottom zones
    is set at 50% of the current height of the cell. There is also a
    minimum size of 6 pixels. Bottom and right zones get higher selection
    priority for minimum size considerations. There is a built in error
    of at the most 12 pixels where the ending line will be dropped
    because the offset from the starting point is not subtracted from
    whatevere edge it was closest to ( sorry ).

       -----------------------------------------------------
      |         |              T                  |         |
      |         |                                 |         |
      |    L    |---------------------------------|    R    |
      |         |                                 |         |
      |         |              B                  |         |
       -----------------------------------------------------

  Operations

      M2 + LeftZone = NOP
      M2 + TopZone = NOP
      M2 + RightZone = adjusts width of the initially selected cell.
      M2 + BottomZone = adjusts height of the initially selected cell.
      M2 + Shift + LeftZone = changes the widths of the target cell and its
                    neighbor cell to the left. The cummulative width of both
                    cells does not change unless the line is pulled past the
                    furthest edge of the heighbor cell.
      M2 + Shift + TopZone =  changes the heights of the target cell and its
                                neighbor cell above it.
      M2 + Shift + RightZone =  changes the widths of the target cell and its
                                neighbor cell to the right.
      M2 + Shift + BottomZone = changes the heights of the target cell and its
                                neighbor cell below it.
*/

void obj_frame::startDragArea( int at_x, int at_y, int modifier_key ) // for resizing r/c 6-16-93 VG
{
   int peter_paul = False;
   drag_mode = NO_RESIZE_ZONE;
   bgo_frame *target = findBgo( at_x, at_y );  // look for the bgo under the cursor
   if ( target )
   {
      drag_mode = target->reportResizeZone( at_x, at_y );  // find orientation

      if ( modifier_key & ShiftMask ) peter_paul = True;

/* I don't get this??? LEFT and TOP MATCHES ALWAYS FAIL ??  -BB 3/98 LTXtr15506
      if (  peter_paul == False && ( drag_mode == LEFT_RESIZE_ZONE || drag_mode == TOP_RESIZE_ZONE ) )
      {
         drag_mode = NO_RESIZE_ZONE;  // reset mode
         return; // only has operations in other mode.
      }
--------*/
      if ( drag_mode == LEFT_RESIZE_ZONE || drag_mode == RIGHT_RESIZE_ZONE )
      {
        local_gcm->change_window_cursor ( local_coord->swid, gcm_hresize_cursor ); // 1-11-94 VG
        old_drag_value = at_x;
        drag_origin_pixel = at_x;
        drag_origin_rc = target->getAppCol();
        XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
              at_x, 0, at_x, window_height );  // draw 1st drag line
      }
      else // where going up and down...
      {
#ifdef DONT_RESIZE_HEIGHT
        local_gcm->change_window_cursor ( local_coord->swid, gcm_vresize_cursor ); // 1-11-94 VG
        old_drag_value = at_y;
        drag_origin_pixel = at_y;
        drag_origin_rc = target->getAppRow();
        XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
               0, at_y, window_width, at_y  );  // draw 1st drag line
#endif
      }
  }
}

void obj_frame::motionDragArea( int current_x, int )
{
    if ( drag_mode == LEFT_RESIZE_ZONE || drag_mode == RIGHT_RESIZE_ZONE )
    {
        XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
             old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
        old_drag_value = current_x;
        XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
             old_drag_value, 0, old_drag_value, window_height );  // draw new drag line
    }
#ifdef DONT_RESIZE_HEIGHT
    else if ( drag_mode == TOP_RESIZE_ZONE || drag_mode == BOTTOM_RESIZE_ZONE )
    {
        XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
               0, old_drag_value, window_width, old_drag_value  );  // draw old drag line
        old_drag_value =  current_y;
        XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
               0, old_drag_value, window_width, old_drag_value  );  // draw new drag line
    }
#endif
}

void obj_frame::stopDragArea( int current_x, int, int modifier_key )
{
    int target_size = 0, neighbor_size = 0;
    int peter_paul = False;

    if (  modifier_key & ShiftMask ) peter_paul = True;

    XUndefineCursor( local_gcm->get_display(), local_coord->swid ); // 1-11-94 VG
    XFlush( local_gcm->get_display() );

    if ( drag_mode == LEFT_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
             old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
         if ( peter_paul == True )
         {
           if ( current_x > drag_origin_pixel ) //  shrink origin column, grow left column
           {
               neighbor_size = getWidth( drag_origin_rc - 1 ) + (current_x - drag_origin_pixel);
               setWidth ( drag_origin_rc-1, neighbor_size );  // change size
               target_size = getWidth( drag_origin_rc ) - (current_x - drag_origin_pixel);  // get current col size
               if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
               setWidth ( drag_origin_rc, target_size );  // change size
           }
           else  //  shrink left column, grow origin column
           {
                neighbor_size = getWidth( drag_origin_rc - 1 ) - (drag_origin_pixel - current_x);
                if ( neighbor_size< 6 ) neighbor_size = 6;
                setWidth ( drag_origin_rc - 1, neighbor_size );  // change size
                target_size = getWidth( drag_origin_rc ) + (drag_origin_pixel - current_x);
                if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
                setWidth ( drag_origin_rc, target_size );  // change size
            }
            update();
            draw_list();   // change screen
         }
    }
    else if ( drag_mode == RIGHT_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
             old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
         if ( current_x > drag_origin_pixel ) //  shrink origin column, grow left column
         {
             if ( peter_paul == True )
             {
                neighbor_size = getWidth( drag_origin_rc + 1 ) - (current_x - drag_origin_pixel);
                if ( neighbor_size< 6 ) neighbor_size = 6;
                setWidth ( drag_origin_rc+ 1, neighbor_size );  // change size
             }
             target_size = getWidth( drag_origin_rc ) + (current_x - drag_origin_pixel);  // get current col size
             if (target_size + drag_origin_pixel - getWidth( drag_origin_rc) >= getWindowWidth())
             target_size = getWidth( drag_origin_rc ) + (getWindowWidth() - drag_origin_pixel - 6);  // get current col size
             else if (current_x >=  getWindowWidth())
                  target_size = getWindowWidth() - 6; //don't allow the column to be bigger
                                                      // than the displayed window
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setWidth ( drag_origin_rc, target_size );  // change size
         }
         else  //  shrink left column, grow origin column
         {
             if ( peter_paul == True )
             {
                neighbor_size = getWidth( drag_origin_rc + 1 ) + (drag_origin_pixel - current_x);
                setWidth ( drag_origin_rc+1, neighbor_size );  // change size
             }
             target_size = getWidth( drag_origin_rc ) - (drag_origin_pixel - current_x);  // get current col size
             if (target_size + drag_origin_pixel - getWidth( drag_origin_rc) >= getWindowWidth())
             target_size = getWidth( drag_origin_rc ) + (getWindowWidth() - drag_origin_pixel - 6);  // get current col size
             else if (current_x >= getWindowWidth())
                  target_size = getWindowWidth() - 6; //don't allow the column to be bigger
                                                      // than the displayed window
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setWidth ( drag_origin_rc, target_size );  // change size
         }
         update();
         draw_list();   // change screen
    }
#ifdef DONT_RESIZE_HEIGHT
    else if ( drag_mode == TOP_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
               0, old_drag_value, window_width, old_drag_value  );  // draw old drag line
         if ( peter_paul == True )
         {
           if ( current_y > drag_origin_pixel ) //  shrink origin column, grow upper column
           {
               neighbor_size = getHeight( drag_origin_rc - 1 ) + ( current_y - drag_origin_pixel );
               setHeight ( drag_origin_rc-1, neighbor_size );  // change size
               target_size = getHeight( drag_origin_rc ) - ( current_y - drag_origin_pixel );  // get current col size
               if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
               setHeight ( drag_origin_rc, target_size );  // change size
           }
           else  //  shrink upper column, grow origin column
           {
                neighbor_size = getHeight( drag_origin_rc - 1 ) - (drag_origin_pixel - current_y );
                if ( neighbor_size< 6 ) neighbor_size = 6;
                setHeight ( drag_origin_rc - 1, neighbor_size );  // change size
                target_size = getHeight( drag_origin_rc ) + (drag_origin_pixel - current_y );
                if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
                setHeight ( drag_origin_rc, target_size );  // change size
            }
            update();
            draw_list();   // change screen
         }
    }
    else if ( drag_mode == BOTTOM_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
               0, old_drag_value, window_width, old_drag_value  );  // draw old drag line

         if ( current_y > drag_origin_pixel ) //  shrink origin column, grow left column
         {
             if ( peter_paul == True )
             {
                neighbor_size = getHeight( drag_origin_rc + 1 ) - (current_y - drag_origin_pixel);
                if ( neighbor_size< 6 ) neighbor_size = 6;
                setHeight ( drag_origin_rc+ 1, neighbor_size );  // change size
             }
             target_size = getHeight( drag_origin_rc ) + (current_y - drag_origin_pixel);  // get current col size
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setHeight ( drag_origin_rc, target_size );  // change size
         }
         else  //  shrink left column, grow origin column
         {
             if ( peter_paul == True )
             {
                neighbor_size = getHeight( drag_origin_rc + 1 ) + (drag_origin_pixel - current_y);
                setHeight ( drag_origin_rc+1, neighbor_size );  // change size
             }
             target_size = getHeight( drag_origin_rc ) - (drag_origin_pixel - current_y);  // get current col size
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setHeight ( drag_origin_rc, target_size );  // change size
         }
         update();
         draw_list();  // change screen
    }
#endif

   drag_mode = NO_RESIZE_ZONE;
   old_drag_value = 0;
   drag_origin_pixel = 0;
   drag_origin_rc = 0;
}
