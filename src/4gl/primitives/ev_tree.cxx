//
// Copyright (C) Trillium A Division of LTX 2002
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: ev_tree.cxx
// Created: Jan 22, 2002
// Description:
//

#ifndef EV_TREE_HXX
#include <ev_tree.hxx>
#endif
//   #####   ##  #####  ##  ###  #    ##  ### 
//   #    # #  #   #   #  # #  # #   #  # #  #
//   #    # #  #   #   #  # #  # #   #  # #  #
//   #    # ####   #   #### ###  #   #  # ###
//   #    # #  #   #   #  # #  # #   #  # #  #
//   #####  #  #   #   #  # ###  ###  ##  ### 
datablob::datablob ( const char *str, int num, void *base )
 : namm(NULL), basesym(NULL), n(-1)
{
  if ( str )
    {
      int le = strlen (str);
      namm = new char[le+1];
      strcpy ( namm, str );
    }
  n = num;
  basesym = base;
}


datablob::~datablob() 
{ 
  if ( namm ) delete [] namm;
  namm = NULL;
  basesym = NULL;
  n = -1;
}


void datablob::change_namm ( const char *string )
{
  if ( namm ) delete [] namm;
  namm = NULL;
  if ( string )
    {
      int le = strlen (string);
      namm = new char[le+1];
      strcpy ( namm, string );
    }
}
//   #####  #####   ######  ######           ####   #    #     #     #####
//     #    #    #  #       #               #       #    #     #       #
//     #    #    #  #####   #####            ####   ######     #       #
//     #    #####   #       #                    #  #    #     #       #
//     #    #   #   #       #               #    #  #    #     #       #
//     #    #    #  ######  ###### #######   ####   #    #     #       #

dr_node::dr_node( tree_node* nod, void *objec ) :
node(NULL),
object(NULL)
{
  set_node ( nod );
  set_object ( objec );
}

dr_node::~dr_node()
{
  node = ( tree_node*)NULL;
  object = NULL;
}

void dr_node::set_node( tree_node* ww ) { node = ww; }

void dr_node::set_object ( void *bb ) { object = bb; }

tree_node* dr_node::get_node() { return node; }

void * dr_node::get_object() { return object; }

int dr_node::match_node( tree_node* ww )
{
  if ( ww == node ) return 1;
  return 0;
}

int dr_node::match_object ( void *bb )
{
  if ( bb == object ) return 1;
  return 0;
}

dr_node *dr_list::alloc_node ( tree_node* ww, void *bb ) 
{
  dr_node *temp = new dr_node ( ww, bb );
  return ( temp );
}

void dr_list::dealloc_node ( int at_index ) 
{
  if ( get_index ( at_index ) != NULL )
    {
      dr_node* temp = (dr_node*)get_index ( at_index );
      delete temp;
      clear_index ( at_index );
    }
}

dr_list::dr_list() : pointer_base ()
{
  last_add = 0; 
  set_grow_size (GROW_BY_SIZE ); // sets grow_by sizing
} 

dr_list::~dr_list() 
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  last_add = 0;
}

void dr_list::Zap()  // removes contents ( bs_nodes ) in the list
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  calculate_internals();
  last_add = 0;
}

void dr_list::housekeep_list() // cleanup, recalc list stats
{
    calculate_internals(); // update last_used and num_valid 95700 05-07-2005 MEM
    last_add = get_non_null();
}

tree_node* dr_list::get_widget ( int nn ) 
{ 
  if  ( nn >= 0 && nn<void_ptr_length )
    {
      dr_node *no1 = (dr_node *)void_ptr[nn]; 
      if ( no1 )
	return ( no1->get_node() );
    }
  return ( (tree_node*)NULL );
}

// given a tree_node, go find it and return the index
// 95700 05-07-2005 MEM
int dr_list::get_widget_index( tree_node* ww ) 
{
  int i;
  for ( i=0; i<void_ptr_length; i++ )
  {
      dr_node *no1 = (dr_node *)void_ptr[i]; 
      if ( no1 && no1->match_node (ww) )
	  {
          return ( i );
      }
  }
  return ( -1 );
}

tree_node* dr_list::get_widget ( void *bb ) 
{
  int i;
  for (  i=0; i<void_ptr_length; i++ )
    {
      dr_node *no1 = (dr_node *)void_ptr[i]; 
      if ( no1 )
	if ( no1->match_object (bb) )
	  return ( no1->get_node() );
    }
  return ( (tree_node*)NULL );
}

void *dr_list::get_bs ( tree_node* ww ) 
{
  int i;
  for ( i=0; i<void_ptr_length; i++ )
    {
      dr_node *no1 = (dr_node *)void_ptr[i]; 
      if ( no1 )
	if ( no1->match_node (ww) )
	  return ( no1->get_object() );
    }
  return ( NULL );
}


void dr_list::remove_widget( tree_node *tn )
{
  int i;
  for ( i=0; i<void_ptr_length; i++ )
    {
      dr_node *no1 = (dr_node *)void_ptr[i]; 
      if ( no1 )
	if ( no1->get_node() == tn )
	  {
	    remove_index (i);
        // 100400 06-07-2005 MEM stop leaking your tree_node holder for the folder
        // cache. Note this is not deleting the tree_node itself, but rather the 
        // dr_node which holds the tree_node in the cache.
        delete no1;
	    return;
	  }
    }
}

// 95700 05-07-2005 MEM
void dr_list::set_er( int index, tree_node* w1, void *b1 )
{
    insert_index ( index, (void*)alloc_node( w1, b1) );
    last_add++;
}

void dr_list::add_er ( tree_node* w1, void *b1 ) 
{ 
  set_index ( last_add, (void*)alloc_node( w1, b1) );
  last_add++;
}

tree_node::tree_node( char ntype, void *ndata ) :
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
  // The following if and delete statments were there originally for the completeness purpose. This base class never gets used!
  // if ( data ) delete data; 
  data = NULL; 
  child = NULL;
  next = NULL;
  parent = NULL;
}

void tree_node::report()
{  
  fprintf ( stderr, "Node data = 0x%tX , TYp%c, LeV%d, STa%d SEL%d ", 
	     (uintptr_t)data, // 32_to_64_porting
	    (node_type == TF_TREE_FILE) ? 'n' : 'F',
	    level, 
	    folder_state, selection );

  if ( parent ) fprintf ( stderr, "Pa=0x%tX, ", (uintptr_t)parent->get_data() ); // 32_to_64_porting
  else  fprintf ( stderr, "Pa=NULL, " );
  if ( next )   fprintf ( stderr, "Nx=0x%tX, ", (uintptr_t)next->get_data() ); // 32_to_64_porting
  else  fprintf ( stderr, "Nx=NULL, " );
  if ( child )  fprintf ( stderr, "Ch=0x%tX", (uintptr_t)child->get_data() ); // 32_to_64_porting
  else  fprintf ( stderr, "Ch=NULL" );

  if ( data )
    {
      datablob *db = (datablob *)data;
            fprintf ( stderr, "\tdatablob 0x%tX, ", (uintptr_t)db ); // 32_to_64_porting
      fprintf ( stderr, "basesym 0x%lX, ", (uintptr_t)db->get_base() ); // 32_to_64_porting
      fprintf ( stderr, " num %d, ", db->get_num() );
      fprintf ( stderr, "\tstr %s", db->get_namm() ?db->get_namm() : "" );

    }

  fprintf ( stderr, "\n" );
}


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
  vis_list = new tree_node *[GROW_BY_SIZE]; // make the flattened container structure 
  for ( vis_length=0; vis_length < GROW_BY_SIZE; vis_length++ )
      vis_list [ vis_length ] = NULL;
  vis_length = GROW_BY_SIZE;
  elist = new dr_list;
  root_name = NULL;
  head = NULL;
  clear_bs_cache();
  rebuild_visible(); // flatten the visualization
  // fprintf ( stderr, "Size of a tree_node = %d bytes\n", sizeof (tree_node) ); // 32 bytes.
}

tree_house::~tree_house()
{  
  Zap();
  zap_visible(); // dref nodes
  tree_node *exnode = NULL, *dump = head;
  while ( dump ) // remove the actual nodes
    {
      exnode = dump;
      dump = dump->get_next();
      delete exnode;
      exnode = NULL;      
    }
  delete elist;
  elist = NULL; 
  delete [] vis_list;
  vis_list = NULL;
  if ( head ) delete head;
  head = NULL; 
  if ( root_name ) delete [] root_name; // 99182 06-24-2005 MEM
  root_name = NULL;
}

void tree_house::report()
{
  fprintf ( stderr, " - Tree Node report -\n" );
  if ( head )
      unreport ( head );  // start at head and work on down....
  fprintf ( stderr, " \n" );
}

void tree_house::unreport ( tree_node *what ) 
{
  tree_node *paren = get_parent_folder (what);
  while ( what != NULL )
    {
      what->report();
      if ( what->get_type() == TF_TREE_FOLDER ) // walk into children 
	{
	  tree_node *ch = what->get_child();
	  if ( ch != NULL ) unreport ( ch );
	}
      what = what->get_next();
    }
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
  zap_visible(); //just dref nodes, they are copies of what's in the tree
  builder = NULL;
  int nn, nmax = elist->get_array_length();
  tree_node *tn = NULL, *next = NULL;

//      fprintf ( stderr, "\ntree_house::Zap() elen = %d\n", nmax );
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn )
	tn = tn->get_child();
      while ( tn != NULL )
	{
	  next = tn->get_next();
	  if ( tn->get_type() == TF_TREE_FILE ) 
	    {
//           tn->report();
	      delete tn; 
	      tn = NULL; 
	    } // folders will be dumped after
	  tn = next;
	}
    }
  
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn ) 
	{  
//	  tn->report();
	  delete tn;
	  tn = NULL; 
	} // folder will be dumped now
    }
  
  clear_bs_cache();
  elist->Zap();
  //  if ( head ) delete head;
  head = NULL; 
  if ( root_name) delete [] root_name;
  root_name = NULL;
//         fprintf ( stderr, "tree_house::Zap() done.\n\n" );
}

tree_node *tree_house::create_node ( char ntype, void* ndata ) // hide the contained data
{
  tree_node *tn = new tree_node ( ntype, ndata );  
  add_folder ( tn ); // add it to the pile.
  return tn;
}

tree_node *tree_house::create_root ( const char *name )
{
  if ( root_name ) 
    {
      delete root_name;
      root_name = NULL;
    }
  if ( name )
    {
      int ilen = strlen ( name );
      root_name = new char [ ilen + 1 ];
      strcpy ( root_name, name );
    }
  builder = NULL;
  if ( head ) delete head;
  head = create_node ( TF_TREE_FOLDER, NULL ); 
  return head;
}

void tree_house::disconnect_links ( tree_node *booya ) // remove prev, next links, dont lose it!
{                                                      // **** this isnt working for child linked objects!!!!!
  if ( booya ) // *NOTE* the child link stays intact
    {                                                  // **** this isnt working for child linked objects!!!!!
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
#ifdef VALIDATE_MOVES
  fprintf ( stderr, "set_before () entry mover =" );
  if ( mover) mover->report();
  else fprintf ( stderr, "NULL \n" );
  fprintf ( stderr, "set_before () entry target  =" );
  if ( target )  target->report();
  else fprintf ( stderr, "NULL \n" );
#endif
  
  if ( mover )
    {
      if ( target == NULL ) // replace head of list -- should this be allowed ???
	{
	  fprintf ( stderr, "HEY, BOZON. \n" );
	  fprintf ( stderr, "WHY DONT YOU TAKE A MINUET AND FINISH THIS DESIGN!\n" );
	  fprintf ( stderr, "IN tree_house::set_before() TARGET == NULL \n" );
	  fprintf ( stderr, "GENIUS. \n" );
#ifdef REP_HEAD_O_LIST
	  disconnect_links (mover);
	  tree_node *old_next = head;
	  head = mover;
	  head->set_next ( old_next );
#endif
	}
      else if ( target == get_root_node() ) // replace head of list ? I dont think so...
	{
	  fprintf ( stderr, "Can not put items before top folder.\n" );
	}
      else // place in a thread, may replace head of thread.
	{
	  if ( check_parent (mover, target) )
	    {
	      tree_node *paren = get_parent_folder(target);
	      tree_node *prev = get_previous_link (target);
	      if ( prev == NULL ) // is only child of folder or 1st link in thread.
		{
		  disconnect_links (mover);
		  mover->set_next ( paren->get_child() );
		  paren->set_child ( mover );
		  mover->set_parent ( paren ); // fix parentage
		}
	      else // just do it - unencumbered.
		{
		  if ( check_notself (mover, prev) )
		    {
		      disconnect_links (mover);
		      prev->set_next ( mover ); // replace target as next node
		      mover->set_next (target); // make target the next node
		      mover->set_parent ( paren ); // fix parentage
		    }
		  else
		    fprintf ( stderr, "Can not replace self. (set_before)\n" );
		}
	    }
	  else
	    fprintf ( stderr, "Can not make item a child of self.\n" );
	}
    }
  else fprintf ( stderr, "Can not operate on empty items, Im a program, not a doctor.\n" );
  
#ifdef VALIDATE_MOVES
  fprintf ( stderr, "set_before () exit mover =" );
  if ( mover ) mover->report();
  else fprintf ( stderr, "NULL\n" );
  fprintf ( stderr, "set_before () exit target  =" );
  if ( target )  target->report();
  else fprintf ( stderr, "NULL\n" );
#endif
}

void tree_house::set_after ( tree_node *mover, tree_node *target )
{
  tree_node *old_next = NULL;
#ifdef VALIDATE_MOVES
  fprintf ( stderr, "set_after () entry mover =" );
  if ( mover) mover->report();
  else fprintf ( stderr, "NULL \n" );
  fprintf ( stderr, "set_after () entry target  =" );
  if ( target )  target->report();
  else fprintf ( stderr, "NULL \n" );
#endif
  if ( mover )
    {
      if ( target == NULL ) // replace head of list -- should we allow this operation? no.
	{
	  fprintf ( stderr, "HEY, BOZON. \n" );
	  fprintf ( stderr, "WHY DONT YOU TAKE A MINUET AND FINISH THIS DESIGN!\n" );
	  fprintf ( stderr, "IN tree_house::set_after() TARGET == NULL \n" );
	  fprintf ( stderr, "GENIUS. \n" );
#ifdef REP_HEAD_O_LIST
	  disconnect_links (mover);
	  if ( head == NULL ) { head = mover; return; }
	  old_next = head->get_next();
	  head->set_next (mover);
	  mover->set_next ( old_next );
	  if (old_next )
	    mover->set_parent( old_next->get_parent() );
#endif
	}
      else  // this will ALWAYS be a defined place in a thread.
	{
	  if ( check_parent (mover, target) )
	    {
	      disconnect_links (mover);
	      old_next = target->get_next();
	      target->set_next ( mover );
	      mover->set_next ( old_next );
	      mover->set_parent( target->get_parent() ); // fix parentage
	    }
	  else
	    fprintf ( stderr, "Can not make items a child of self.\n" );
	}
    } 
  else fprintf ( stderr, "Can not operate on empty items, Im a program, not a doctor.\n" );
#ifdef VALIDATE_MOVES
  fprintf ( stderr, "set_after () exit mover =" );
  if ( mover ) mover->report();
  else fprintf ( stderr, "NULL\n" );
  fprintf ( stderr, "set_after () exit target  =" );
  if ( target )  target->report();
  else fprintf ( stderr, "NULL\n" );
#endif
}

void tree_house::into_folder_first ( tree_node *mover, tree_node *folder )
{
#ifdef VALIDATE_MOVES
  fprintf ( stderr, "into_folder_first () entry mover =" );
  if ( mover) mover->report();
  else fprintf ( stderr, "NULL \n" );
  fprintf ( stderr, "into_folder_first () entry target  =" );
  if ( folder )  folder->report();
  else fprintf ( stderr, "NULL \n" );
#endif
  if ( mover && folder )
    {
      if ( folder->get_type() == TF_TREE_FOLDER )
	{
	  if ( check_parent ( mover, folder ) )
	    {
	      disconnect_links (mover);
	      tree_node *child = folder->get_child(); // get 1st child, if any...
	      if ( check_notself (mover, child ) )
		{
		  folder->set_child( mover );
		  mover->set_next ( child );
		  mover->set_parent ( folder );
		}
	      else
		fprintf ( stderr, "Can not replace self. (into_folder_first)\n" );
	    }
	  else
	    fprintf ( stderr, "Can not make items a child of self.\n" );
	}
      else fprintf ( stderr, "Can not drop items into a file\n" );
    } 
  else fprintf ( stderr, "Can not operate on empty items, Im a program, not a doctor.\n" );
#ifdef VALIDATE_MOVES
  fprintf ( stderr, "into_folder_first () exit mover =" );
  if ( mover ) mover->report();
  else fprintf ( stderr, "NULL\n" );
  fprintf ( stderr, "into_folder_first () exit target  =" );
  if ( folder )  folder->report();
  else fprintf ( stderr, "NULL\n" );
#endif
}

void tree_house::into_folder_last ( tree_node *mover, tree_node *folder )
{
#ifdef VALIDATE_MOVES
  fprintf ( stderr, "into_folder_last () entry mover =" );
  if ( mover) mover->report();
  else fprintf ( stderr, "NULL \n" );
  fprintf ( stderr, "into_folder_last () entry target  =" );
  if ( folder )  folder->report();
  else fprintf ( stderr, "NULL \n" );
#endif
  if ( mover && folder )
    {
      if ( check_parent (mover, folder) )
	{
	  if ( folder->get_type() == TF_TREE_FOLDER ) // if its a folder
	    {
#ifdef BUILDER_GENERAL
	      if ( folder == get_root_node() ) // speEed up ! 2/1/01 VG
		{
		  if (builder) // the last know tail of the main list
		    {
		      if ( mover == builder ) 
			{
			  fprintf ( stderr, "Can not replace self (into_folder_last)\n" );
			  return;
			}
		      disconnect_links (mover);
		      builder->set_next ( mover ); 
		      mover->set_parent ( folder );
		      builder = mover;
#ifdef VALIDATE_MOVES
		      fprintf ( stderr, "into_folder_last () exit mover =" );
		      if ( mover ) mover->report();
		      else fprintf ( stderr, "NULL\n" );
		      fprintf ( stderr, "into_folder_last () exit target  =" );
		      if ( folder )  folder->report();
		      else fprintf ( stderr, "NULL\n" );
#endif
		      return;
		    }
		}
#endif
	      tree_node *child = folder->get_child(); // get 1st child, if any...
	      if ( child == NULL ) // no children, it becomes the 1st
		{
		  disconnect_links (mover);
		  folder->set_child( mover );
		  mover->set_parent ( folder );
		  if ( folder == get_root_node() )
		    builder = mover;
#ifdef VALIDATE_MOVES
		  fprintf ( stderr, "into_folder_last () exit mover =" );
		  if ( mover ) mover->report();
		  else fprintf ( stderr, "NULL\n" );
		  fprintf ( stderr, "into_folder_last () exit target  =" );
		  if ( folder )  folder->report();
		  else fprintf ( stderr, "NULL\n" );
#endif
		  return;
		}
	      else // has children, go walk them to find the last one
		{
		  while ( child ) // walkies.
		    {
		      if ( child->get_next() == NULL ) // walk child links until you hit a NULL
			{
			  if ( mover == child ) 
			    {
			      fprintf ( stderr, "Can not replace self. (into_folder_last)\n" );
			      return;
			    } 
			  disconnect_links (mover);
			  child->set_next ( mover ); // on last valid child, append thus one.
			  mover->set_parent ( folder );
#ifdef BUILDER_GENERAL
			  if ( folder == get_root_node() ) 
			    builder = mover;
#endif
#ifdef VALIDATE_MOVES
			  fprintf ( stderr, "into_folder_last () exit mover =" );
			  if ( mover ) mover->report();
			  else fprintf ( stderr, "NULL\n" );
			  fprintf ( stderr, "into_folder_last () exit target  =" );
			  if ( folder )  folder->report();
			  else fprintf ( stderr, "NULL\n" );
#endif
			  return;
			}
		      child = child->get_next();
		    }
		}
	    }
	  else fprintf ( stderr, "Can not drop items into a file\n" );
	}
      else fprintf ( stderr, "Can not make items a child of self.\n" );
    }
  else fprintf ( stderr, "Can not operate on empty items, Im a program, not a doctor.\n" );  
#ifdef VALIDATE_MOVES
  fprintf ( stderr, "into_folder_last () exit mover =" );
  if ( mover ) mover->report();
  else fprintf ( stderr, "NULL\n" );
  fprintf ( stderr, "into_folder_last () exit target  =" );
  if ( folder )  folder->report();
  else fprintf ( stderr, "NULL\n" );
#endif
}

// this is a speed optimization, when we are building a sequential
// list like for the object view. We just keep track of the last node
// programmed, and use if when the next node comes in. 
void tree_house::into_folder_stack ( tree_node *mover )
{
  tree_node *folder = get_root_node();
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
  tree_node *parent = target->get_parent();
  while ( parent )
    {
      if ( parent == mover ) return 0; // moving to a child position - NOT ALLOWED
      parent = parent->get_parent();
    }
  return 1; // everything is fine. continue, please.
}

int tree_house::check_notself ( tree_node *mover, tree_node *other )
{
  if ( other == mover ) return 0; // move to self - NOT ALLOWED
  return 1; // everything is fine. continue, please.
}

int tree_house::is_member ( tree_node *tn,  tree_node **buffer, int num ) // is dest in selected???
{               // because this is an error condition.
  int nn;
  for ( nn=0; nn<num; nn++ )
    if ( tn == buffer[nn] ) return 1;
  return 0;
}

tree_node *tree_house::get_parent_folder ( tree_node *target )
{
  if ( target )
    return (target->get_parent());
  return NULL; 
}

tree_node *tree_house::get_previous_link ( tree_node *target )
{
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
  if ( target )
    return ( target->get_next() );
  return NULL; 
}
 
int tree_house::num_folder_children ( tree_node *folder ) // how many children
{
  if ( folder->get_type() == TF_TREE_FILE ) return 0;

  int nn, num = 0, nmax = elist->get_array_length();
  tree_node  *walk = NULL, *tn = NULL;
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn == folder )
	{
	  walk = tn->get_child();
	  while ( walk )
	    {
	      num++;
	      walk = walk->get_next();
	    }
	  return ( num );
	}
    }
  return 0;
}

sort_node *tree_house::get_folder_children( tree_node *folder ) // get children for sort 
{
  if ( folder->get_type() == TF_TREE_FILE ) return NULL;
  int nn, num = 0, nmax = elist->get_array_length();
  tree_node  *walk = NULL, *tn = NULL;

  walk = folder->get_child();
  while ( walk )
    {
      num++;
      walk = walk->get_next();
    }
  
  sort_node *biglist = new sort_node[num]; // make the list
  if ( biglist )
    {
      nn=0;
      walk = folder->get_child();
      while ( walk ) // clone it so it can be sorted
	{
	  biglist[nn].set_d ( (void*) walk->get_data() );
	  biglist[nn].set_t( (void*)walk ); // well be fixing these later 
	  nn++;
	  walk = walk->get_next();
	}
      return biglist;
    }
  return NULL;
}

void tree_house::post_sort ( tree_node *folder, int number, sort_node *children ) // fix 
{
  // take the list of sorted treenodes and move the real nodes around. 
  tree_node *walk = NULL;
  int nn = 0;

  if ( number > 0 )
    {
      folder->set_child ( (tree_node *)children[nn].get_t() );
      walk = folder->get_child(); // re-order "next" list
      while ( walk ) 
	{
	  nn++;
	  if ( nn == number ) walk->set_next(NULL);
	  else walk->set_next ( (tree_node *)children[nn].get_t() );
	  walk = walk->get_next();
	}
    }
  if ( children )
    delete [] children; // and remove our alloced mem.
  children = NULL;
}

int tree_house::num_folders()
{
  return elist->get_array_length();
}

tree_node *tree_house::get_folder_node( int number ) 
{
  if ( number>= 0 && number < elist->get_array_length() )
    return ( elist->get_widget (number) );
  else return NULL;  
}

void tree_house::open_all_folders()
{
  int nn, nmax = elist->get_array_length();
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
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn )
	if ( tn == head ) tn->set_state ( TF_TREE_FOLDER_OPENED );
	else
	  if ( tn->get_state() == TF_TREE_FOLDER_OPENED )
	    tn->set_state (TF_TREE_FOLDER_CLOSED );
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
  return count;
}

void tree_house::all_selects() 
{ 
  tree_node *walk = NULL, *tn = NULL;
  int nn, nmax = elist->get_array_length();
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
  
int tree_house::num_selected() // should walk ALL nodes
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
  return count;
}

void tree_house::folder_open ( tree_node *target )
{
  if ( target )
     if ( target->get_type() == TF_TREE_FOLDER )
      target->set_state ( TF_TREE_FOLDER_OPENED );
}

void tree_house::folder_close ( tree_node *target )
{
  if ( target )
    if (  target->get_type() == TF_TREE_FOLDER )
      target->set_state ( TF_TREE_FOLDER_CLOSED );
}

tree_node *tree_house::find_object ( void *pointer )
{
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

tree_node *tree_house::find_datablob_object ( const char *data_name )
{
  tree_node *walk = NULL, *tn = NULL;
  datablob *booya = NULL;
  const char *db_str = NULL;
  
  if ( data_name == NULL ) return get_root_node(); // need for speed
  if ( get_root_name() == NULL ) return get_root_node(); // basic failures...

  if ( strcmp ( get_root_name(), data_name ) == 0 )
    {
      return get_root_node();
    }
  
  int nn; 
  // install cache of last N (10?) basesymbols found here... 
  // will this gain us any speed ?
  
  for ( nn=0; nn<BS_LUT_CACHE_SIZE; nn++ )
    if ( blut[nn] )
      {
	booya = (datablob *) blut[nn]->get_data();
	if ( booya )
	  if ( db_str = booya->get_namm() )
	    if ( strcmp (db_str,data_name)== 0 )
	      return ( blut[nn] );
      }
  
  int nmax = elist->get_array_length(), count = 0;
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = elist->get_widget (nn);
      if ( tn )
	{
	  booya = (datablob *)tn->get_data();
	  if ( booya )
	    if ( db_str = booya->get_namm() )
	      if ( strcmp (db_str,data_name)== 0 )
		{
		  blut[oldest_bs_lut] = tn; // cache the latest node-bs things encountered
		  oldest_bs_lut++;          // on the off chance we'll look them up again
		  if (oldest_bs_lut > BS_LUT_CACHE_SIZE) oldest_bs_lut = 0;
		  return (tn);  
		}
	  
	  walk = tn->get_child();
	  while ( walk )
	    {
	      booya = (datablob *)walk->get_data();
	      if ( booya )
		if ( db_str = booya->get_namm() )
		  if ( strcmp (db_str,data_name) == 0 )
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

// find a parent relative child - assume parent is a folder ???
// the parent can contain folders also... what do we do assign 
// each item in the tree a unique tag, which assures we get what 
// we want ????

// A vuid! either a Very Unique ID or a Val Unique ID, the generation of
// it must be based on object context information, because tree information
// is not persistant. It must be fast gen-ing also.

tree_node *tree_house::find_child ( tree_node *parent, const char *child_name )
{
  tree_node *walk = NULL, *park = NULL;
  datablob *booya = NULL;
  const char *db_str = NULL;
  
  if ( parent == NULL || child_name == NULL ) return NULL; 
  
  walk = parent->get_child();
  while ( walk )
    {
      booya = (datablob *)walk->get_data();
      if ( booya )
	if ( db_str = booya->get_namm() )
	  if ( strcmp (db_str, child_name) == 0 )
	    {
	      return (walk);
	    }
      park = walk->get_child(); // does the child have children??
      while (park)
	{
	  booya = (datablob *)park->get_data();
	  if ( booya )
	    if ( db_str = booya->get_namm() )
	      if ( strcmp (db_str, child_name) == 0 )
		{
		  return (park);
		}
	  park = park->get_next();
	}
      walk = walk->get_next();
    }
  return NULL;
}

// visualization array actions
int tree_house:: num_visible()
{
  return vis_last;
}

void tree_house::append_visible ( tree_node *what )
{
  if ( vis_last == vis_length-1 ) // grow it
    grow_visible(vis_length+GROW_BY_SIZE ); // do it
  vis_list[vis_last] = what; // and append anyway.
  vis_last++; 
}

tree_node *tree_house::get_visible( int num )
{ 
  if ( num >= 0 && num < vis_length && vis_list )
      return ( vis_list[num] );
  return NULL;
}

void tree_house::zap_visible()
{
  int nn;
  for ( nn=0; nn< vis_length; nn++ )
    vis_list[nn] = NULL;
  vis_last = 0;
}

void tree_house::rebuild_visible() // unravel threads.
{
  zap_visible();
  if (head)
    {
      head->set_level(0);
      unravel ( head );  // start at head and work on down....
    }
}

void tree_house::unravel ( tree_node *what ) 
{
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
  if ( limit+GROW_BY_SIZE > vis_length ) // ABW in progress!
    {
      tree_node **tvlist = new tree_node *[limit+GROW_BY_SIZE];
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

// folder list actions

// place the target into the folder cache in the position BEFORE prev_folder
// if prev_folder is NULL, then just add the target to the folder cache.
// 95700 05-07-2005 MEM
void tree_house::set_folder_before(tree_node *target, tree_node *prev_folder)
{
    if ( target )
    {
        if (prev_folder 
            && target->get_data() 
            && prev_folder->get_type() == TF_TREE_FOLDER)
        {
            if ( target->get_type() == TF_TREE_FOLDER 
                 && elist->get_bs ( target ) == NULL ) // does it already exist in database
            {
                int index = elist->get_widget_index(prev_folder);
                if (index >= 0)
                {
                    // putting it after the previous folder
                    elist->set_er( index, target, target->get_data() );
                }
                else
                {
                    add_folder(target);
                    recalculate_folder_cache();
                }
            }
        }
        else
        {
            add_folder(target);
            recalculate_folder_cache();
        }
    }
}

// place the target into the folder cache in the position AFTER prev_folder
// if prev_folder is NULL, then just add the target to the folder cache.
// 95700 05-07-2005 MEM
void tree_house::set_folder_after(tree_node *target, tree_node *prev_folder)
{
    if ( target )
    {
        if (prev_folder 
            && target->get_data() 
            && prev_folder->get_type() == TF_TREE_FOLDER)
        {
            if ( target->get_type() == TF_TREE_FOLDER 
                 && elist->get_bs ( target ) == NULL ) // does it already exist in database
            {
                int index = elist->get_widget_index(prev_folder);
                if (index >= 0)
                {
                    // putting it after the previous folder
                    elist->set_er( index+1, target, target->get_data() );
                }
                else
                {
                    add_folder(target);
                    recalculate_folder_cache();
                }
            }
        }
        else
        {
            add_folder(target);
            recalculate_folder_cache();
        }
    }
}
// 95700 05-07-2005 MEM
void tree_house::recalculate_folder_cache()
{
    elist->housekeep_list();
}
void tree_house::add_folder( tree_node *target )
{
  if ( target )
    {
      if ( target->get_type() == TF_TREE_FOLDER)
	if ( target->get_data() == NULL ) // root node
	  {
	    elist->add_er ( target, NULL );
	  }
	else // other nodes
	  {
	    if ( elist->get_bs ( target ) == NULL ) // does it already exist in database
	      {
		elist->add_er ( target, target->get_data() );
	      }
	  }
    }
}

void tree_house::remove_folder( tree_node *target )
{
  elist->remove_widget ( target );
}






// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
