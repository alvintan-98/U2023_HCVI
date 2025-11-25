//
// Copyright (C) LTX A Division of LTX 2002
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: ev_tree.hxx
// Created: Jan 22, 2002
// Description: A tree class which can be used with the meSpreadsheet
//

#ifndef EV_TREE_HXX
#define EV_TREE_HXX

#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <pointer_base.hxx> 

#define BS_LUT_CACHE_SIZE      55
#define GROW_BY_SIZE           25
#define TF_TREE_NA             0x00
#define TF_TREE_FILE           0x01
#define TF_TREE_FOLDER         0x02
#define TF_SELECT_NO           0x00
#define TF_SELECT_YES          0x01
#define TF_TREE_FOLDER_NADA    0x00
#define TF_TREE_FOLDER_NONE    0x01
#define TF_TREE_FOLDER_CLOSED  0x02
#define TF_TREE_FOLDER_OPENED  0x04


class datablob    // our dummy class, used as lookup keys, and data delivery for tree nodes.
{
protected:
  char *namm;     // a string
  void *basesym;  // a pointer to ...something
  int n;          // an integer
public:
  datablob ( const char *str = NULL, int num = -1, void *base = NULL );  
  ~datablob();
  const char *get_namm()
    { 
      return (char*)namm; 
    }
  int get_num() 
    { 
      return n; 
    }
  void *get_base() { return basesym; }
  void change_num ( int value ) { n = value; } 
  void change_base ( void *base ) { basesym = base; } 
  void change_namm ( const char *string );
  void DebugDump()
    {
      fprintf ( stderr, "datablob 0x%tX\n", (uintptr_t)this ); // 32_to_64_porting
      fprintf ( stderr, "\tbasesym 0x%tX\n", (uintptr_t)basesym ); // 32_to_64_porting
      fprintf ( stderr, "\tnum %d\n", n );
      fprintf ( stderr, "\tstr %s\n\n", namm ?namm: "" );
    }
};


// this is used by the evtree for sorting folder contents.
class sort_node  
{
private:
  void *dataptr;
  void *treenodeptr;
  
public :
  sort_node() 
    {
      dataptr=NULL;
      treenodeptr=NULL;
    }
  ~sort_node() 
    {
      dataptr = NULL;
      treenodeptr = NULL;
    }
  void set_d ( void *ptr ) { dataptr=ptr; }
  void set_t ( void *ptr ) {  treenodeptr=ptr; }
  void *get_d () { return dataptr; }
  void *get_t () { return treenodeptr; }
};

//  #####  #####   ######  ######          #    #   ####   #####   ######
//    #    #    #  #       #               ##   #  #    #  #    #  #
//    #    #    #  #####   #####           # #  #  #    #  #    #  #####
//    #    #####   #       #               #  # #  #    #  #    #  #
//    #    #   #   #       #               #   ##  #    #  #    #  #
//    #    #    #  ######  ###### #######  #    #   ####   #####   ######

class tree_node  // an element of the tree, either a 
{                // folder or a file construct.
protected:
  char style_set;       // what kind it is (0-255) ( not used yet...)
  char node_type;       // is it a folder or leaf
  char folder_state;    // if a folder - open or closed?
  char selection;       // is it known to be selected?
  int level;            // level depth of a folder
  tree_node *next;      // pointer to next link
  tree_node *parent;    // pointer to parent
  tree_node *child;     // pointer to 1st child if a folder?
  void *data;           // pointer to real data ( hidden from tree )

public:
  tree_node( char ntype, void* ndata ); 
  virtual ~tree_node();
  virtual void set_type( char value ) { node_type = value; }
  virtual void set_style( char value ) { style_set = value; }
  virtual void set_state( char value ) { folder_state = value; }
  virtual void set_sel( char value ) {  selection = value; }
  virtual void set_level ( int value ) { level = value; }
  virtual void set_next( tree_node* value ) { next = value; }
  virtual void set_parent( tree_node* value ) { parent = value; }
  virtual void set_child( tree_node* value ) { child= value; }
  virtual char get_type() { return node_type; }
  virtual char get_state() { return folder_state; }
  virtual char get_style() { return style_set; }
  virtual char get_sel() { return selection; }
  virtual int get_level() { return level; }
  virtual tree_node* get_next() { return next; }
  virtual tree_node* get_child() { return child; }
  virtual tree_node* get_parent() { return parent; }
  virtual void report();

  virtual void* get_data() { return data; }
  virtual void set_data( void* value ) 
    {
      data = value;
    }
};

///// tag the folders, for improved performance
class dr_node // only used internally to the evtree.
{
protected :
  tree_node* node;  // tree node where it's located
  void *object;     // the actual data, hidden from class.
public:
  dr_node( tree_node* nod, void *objec );
  virtual ~dr_node();
  virtual void set_node ( tree_node* );
  virtual tree_node* get_node();
  virtual int match_node( tree_node* );
  virtual int match_object ( void* );
  virtual void set_object ( void* );
  virtual void *get_object();
};

// container for storing folders, to speed up some operations.
class dr_list : public pointer_base  
{
protected :
  int last_add;
  dr_node *alloc_node ( tree_node* ww, void *bb );
  void dealloc_node ( int at_index );

public :
  dr_list();
  virtual ~dr_list();
  virtual void Zap();                      // removes contents ( bs_nodes ) in the list
  virtual void housekeep_list();           // cleanup, recalc list stats
  virtual tree_node* get_widget ( void* ); // find treenode based on hidden object pointer
  virtual tree_node* get_widget ( int );   // find treenode base on list entry index
  virtual void *get_bs ( tree_node* );     // find object pointer based on treenode
  virtual void add_er ( tree_node* w1, void *b1 ); // adds another folder to the container
  virtual void remove_widget( tree_node* ); // remove an entry from the list   
  virtual void set_er( int index, tree_node* w1, void *b1 ); // inserts folder into position
  virtual int get_widget_index ( tree_node* ww ) ; // return index of the ww in the cache
  virtual int get_last_added() {return last_add;} // return the index of the next available

};

//   #####  #####   ######  ######
//     #    #    #  #       #
//     #    #    #  #####   #####
//     #    #####   #       #
//     #    #   #   #       #
//     #    #    #  ######  ###### #######

class tree_house // this class contains the classic tree structure
{
protected:
  tree_node *head;       // the head node of the tree
  char *root_name;       // string on the root node, it doesnt have one otherwise
  tree_node **vis_list;  // flat array of viewable nodes - used for the display.
  int vis_length;        // length of the array structure.
  int vis_last;          // last used entry in the array.
  dr_list *elist;        // array of folders
  tree_node *builder;    // for object mode quick building of the list (instead of a tree)
  tree_node *blut[BS_LUT_CACHE_SIZE]; // speed up find_object() change to array of pointers 
  int oldest_bs_lut;     // to manage the lut insertion point

public:
  tree_house();
  virtual ~tree_house();

  // special root node handling
  virtual tree_node *create_root ( const char *name ); // creates the top level folder.
  virtual tree_node *get_root_node() { return head; } // returns the topmost folder
  virtual char *get_root_name() { return root_name; } // returns the name of the topmost folder

  virtual tree_node *create_node ( char ntype, void* ndata ); // creates  a folder|file and tags it with data.

  // composition methods
  virtual void disconnect_links ( tree_node *); // remove prev, next links, don't lose it!
  virtual void set_before ( tree_node *mover, tree_node *target ); // inserts before the target node
  virtual void set_after ( tree_node *mover, tree_node *target );  // inserts after the target node 
  virtual void into_folder_first ( tree_node *mover, tree_node *folder );  // inserts as 1st entry in target folder
  virtual void into_folder_last ( tree_node *mover, tree_node *folder ); // inserts as last entry in target folder
  virtual void into_folder_stack ( tree_node *mover ); // shorthand to make a single dimension list.

  virtual tree_node *get_parent_folder ( tree_node *target );  // returns parent for a given object
  virtual tree_node *get_previous_link ( tree_node *target ); // returns node that is before it in the heirarchy
  virtual tree_node *get_next_link ( tree_node *target ); // returns node that is after it in the heirarchy
  virtual int check_parent ( tree_node *mover, tree_node *target ); // check to if moving node is a parent of the target, if so abort
  virtual int check_notself ( tree_node *mover, tree_node *other ); // check to make sure not operation on self
  virtual tree_node *find_object ( void *pointer ); // find a object pointer (data) somewhere in the tree.

  // actions 
  virtual void open_all_folders();  // finds, opens all folders, no questions asked.
  virtual void close_all_folders(); // finds, closes all folders, except the root folder.
  virtual void folder_open ( tree_node *target ); // open the offending folder
  virtual void folder_close ( tree_node *target ); // close the offending folder 
  virtual int clear_all_selects(); // walks the tree, unselects all file and folders.
  virtual void all_selects(); // selects everything
  virtual int num_selected(); // find the numner of items selected at this time
  virtual int get_all_selected ( tree_node **buffer ); // returns the number if items selected, and the items.
  virtual int is_member ( tree_node *tn, tree_node **buffer, int num ); // is dest in selected???

  // visualization array actions
  virtual int num_visible(); // how many folders+files are viewable. closed folders files will not be viewable.
  virtual void append_visible ( tree_node *what ); // appends a file|folder to list of viewables
  virtual tree_node *get_visible( int num ); // returns a visible node at index
  virtual void rebuild_visible(); // changes have been made, folders opened/closed, rebuild what is visible.
  virtual void grow_visible ( int limit ); // internal method to grow visible array length
  virtual void zap_visible(); // clears the visible list.
  virtual void unravel ( tree_node *what ); // walks the tree data structure and determines what is visible depending on folder states

  // folder list actions
  virtual void add_folder( tree_node *target );  // adds a folder to the internal folder cache.
  virtual void set_folder_after(tree_node *target, tree_node *prev_folder); // add folder after prev_folder 03/29/05 MEM
  virtual void set_folder_before(tree_node *target, tree_node *prev_folder); // add folder before prev_folder 03/29/05 MEM
  virtual void remove_folder( tree_node *target );  // removes a folder from the internal folder cache.
  virtual void recalculate_folder_cache(); // calls calculate_internals on folder cahe

  // new folder funcs - get access to dr_list data cache. 9/26/01 VG
  virtual int num_folders(); // how many folders are in internal cache
  virtual tree_node *get_folder_node( int number ); // returns a folder from internal cache

  virtual void clear_bs_cache(); 
  virtual void Zap();
  virtual void report();
  virtual void unreport ( tree_node *what );

  virtual int num_folder_children ( tree_node *folder );  // returns the number of children in a folder
  virtual sort_node *get_folder_children( tree_node *folder ); // get children for sort 
  virtual void post_sort ( tree_node *folder, int number, sort_node *children ); // re-insert sorted folder contents
 
  virtual tree_node *find_datablob_object ( const char *data_name ); // this function ASSUMES that
                   // the void* data source is penatrated and a string can be found in it...
  virtual tree_node *find_child ( tree_node *parent, const char *child_name );  // seek a node based on name and parentage.
};



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

