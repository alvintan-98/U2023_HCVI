//mtree.hxx -- include file for class MTREE
#ifdef CLASS_DOC
NAME
    MTREE       - representation and manipulation of hierarchical test program
                  menus specified by operator_tp files with or without level
                  numbers

BASE CLASS
    NONE

SYNOPSIS
        MTREE (LCOUNT max_entries = MAX_TP_LIST,
                           LCOUNT max_count = MAX_TP_LEVEL_COUNT,
                           LCOUNT max_level = 9)
    LCOUNT          which_level (VOID)
    BOOL            is_level (VOID)
    VOID            up (VOID)
    VOID            down (LCOUNT index)
    VOID            top (VOID)
    TEXT            *get_name (VOID) const
    VOID            add (LCOUNT at_level, TEXT *name)
    LCOUNT          level_len (VOID)
    NAME_LIST       gen_list (STS & sts)
    LCOUNT          num_names (VOID)
    DOMAIN_STRING   *gen_domain_menu_entries (VOID)
    LCOUNT          num_choices (VOID)
    LCOUNT          num_entries (VOID)
    BOOL            is_top (VOID)
    VOID            print_tree (BOOL whole_tree = YES)

DATA_TYPES
    NAME_LIST       - a list of test program names or level names suitable for
                      use by the menu package for generating a menu of
                      test program names or level names.

    MTREE_LIST      - derived from GEN_LIST.  Used to represent the
                      immediate descendants of a node.  MTREE_LIST
                      is defined with the macro DEFINE_LIST in list.hxx

    MTREE_NODE      - derived from LIST_ELEM.  Represents one node of
                      the tree.

DESCRIPTION

    MTREE is used to represent hierarchical menus;  it was specifically
    designed to handle hierarhical menus of test program names introduced
    in rev. 4.4 where MTREE is employed by TCM and TCP for operator_tp menus.
    It has been generalized for 5.0 with removal of gpr-isms.

    MTREE methods provide the ability to create nodes and add them
    to the tree at the appropriate level, to move about in the tree, to
    query the state of the tree. to support creation of menus from the
    data contained in one level of the tree, and to print the names
    contained in the tree by level.

    MTREE relies on two additional classes.  A node of the tree
    is an instance of class MTREE_NODE, base class LIST_ELEM.  The global data
    such as the current level of the tree is stored in an instance of MTREE which
    contains pointers to the root MTREE_NODE and to the MTREE_NODE instance which
    is the parent of the current level of the tree. MTREE provides those methods
    that operate on or query the current tree level.  For a given node, the
    immediate descendants are stored in an instance of MTREE_LIST, base class
    GEN_LIST, the address of which is a member of MTREE_NODE.  MTREE_LIST is declared
    with the macro DEFINE_LIST.

    The declaration "MTREE mt;" or the statement "MTREE *mt = new MTREE"
    create the root of the tree which at this point contains no data
    (hence the choice of the variable name "mt" -- ha ha).  The actual
    tree representation is intended to be built on the fly while reading
    an description file which contains level numbers.  A summary of the
    release note describing this format is included below.

    The tree must be built from the top down.  It is not possible to add
    a new level above a given level.  It is possible to skip levels below
    a given level, however, thus offering support for empty levels.

    The constructor for MTREE has two optional arguments that specify
    respectively, the maximum number of immediate descendants per node, and
    the maximum allowed number of levels in the tree.  The declaration,
    MTREE mt(80),  sets the maximum number of children to 80.  The
    declaration, MTREE mt (80, 5), also sets the maximum number of
    levels to 5.

    There is no limit to the total number of nodes that can be stored in a
    tree, but the underlying list implementation works best when the number
    of immediate descendants of each node is small.  It follows that MTREE is best
    suited for implementing deep, narrow trees rather than broad, shallow trees.

    With old style operator tp files, one builds a tree with one long list of
    entries with sacrifice of efficiency, no doubt.  Fortunately, it is
    possible to determine if the operator_tp file has level numbers
    after reading the first (non-comment) entry in the file.  (This may not
    be true of operator_tp files with incorrect formats.)

METHODS

        MTREE (LCOUNT max_entries = MAX_TP_LIST,
                           LCOUNT max_count = MAX_TP_LEVEL_COUNT,
                           LCOUNT max_level = 9)

        creates the root of the tree.  Its optional arguments are the maximum
        number of nodes per tree, the maximum number of nodes in one level of
        tree under one parent, and the highest allowed level in the tree.

    LCOUNT which_level (VOID)

        returns the current level of the tree.  Levels go down in value
        as one moves deeper in the tree but are never less than zero.
        Leaf nodes may or may not be at level zero. With properly formatted
        operator_tp files, the root node is at level n+1, where n is the
        largest level number specified in the file.  This number must precede
        the very first entry in the file.

    VOID up (VOID)

        moves the state of the tree up one level to the parent node of
        the current node

    VOID down (LCOUNT index)

        moves the state of the tree down one level so that the the
        indexth child of the current node becomes the parent of the
        current level

    VOID top (VOID)

        sets the state of the tree so that the root becomes the parent
        of the current level.  This method must be used to reset the tree
        after it is built.

    BOOL is_level (LCOUNT at_level)

        returns YES if the current level of the tree is equal to the value
        of the argument

    VOID add (LCOUNT at_level, TEXT *name_string, STS &sts))

        adds a node to the tree at the appropriate level while creating
        intervening levels if necessary.  Intervening levels can be
        created below a leaf but not above a node.  The parent of the new node
        becomes the current level.

    TEXT *get_name (VOID) const

        returns the address of the name stored in the root of the current
        level.  For level 0, returns the address of a test program name.
        Returns NULL if the current level is empty.

    LCOUNT level_len (VOID)

        returns the number of nodes at the current level

    NAME_LIST gen_list (STS &sts))

        generates a list of the test program or level names stored in
        the children of the parent of the current level.  The list is an
        "argv-style" array of pointers to NULL-terminated strings with the
        the final element of the array set to NULL.  (ARGV_TYPE_LIST)
        The list contains the  full pathnames of test program names
        if the routine that builds the tree from the operator_tp file
        stores them that way.

    LCOUNT num_names (VOID)

        returns the length of the name list for the current level

    DOMAIN_STRING *gen_domain_menu_entries (STS &sts))

        generates an array of domain menu entries for the current level.
        The entries consist of domain string representations of the
        names of the entries in the operator_tp file. (DOMAIN_TYPE_LIST)

   LCOUNT num_choices (VOID)

        returns the number of domain menu entries for the current level

    LCOUNT num_entries (VOID)

        returns the number of nodes in the tree

    LCOUNT get_choice (VOID)

        returns the index of the most recently selected child node for
        a given level   (NOT CURRENTLY SUPPORTED)

    BOOL is_top (VOID)

        returns YES if the current level is the root of the tree

    VOID print_tree (BOOL whole_tree = YES)

        prints all names stored in the tree in depth_first fashion.
        With a NO argument, it prints the names below the current level
        extending to the bottom of the tree.

    VOID print_list (COUNT list_type = DOMAIN_TYPE_LIST, STRM &strm = strm_stdout)

        prints the list of names stored at the current level.  When the
        argument is DOMAIN_TYPE_LIST (default), the list of domain string
        representations is printed.  When the argument is ARGV_TYPE_LIST,
        the argv-style list of names is printed.  It is unlikely that
        both types of lists will be available simultaneously.  The first
        argument should be used if the list was created with
        gen_domain_menu_entries();  the second is appropriate when gen_list()
        was used.

    LCOUNT max_len (VOID)

        returns the maximum allowed number of nodes per level

    LCOUNT max_level (VOID)

        returns the highest permitted level number

    TEXT *level_name()

        returns the description file entry corresponding to the parent
        of the current level.  The name of the root level is "".

    BOOL is_bottom ()

        returns YES if the current level is the bottom (0) level

    BOOL is_flat ()

        returns YES if the tree has only one level


/////////////////////////////////////////////////////////////////////////////////

FORMAT OF DESCRIPTION FILES
     The level names are specified in an operator_tp file with the following
revised format.  (The line numbers in parentheses to the right are not part of
the file;  they are used for reference in this release note.)
    3  level_3                     (1)
    2  test1.eva                   (2)
    2  level_2_1                   (3)
    1  test2.eva                   (4)
    1  level_2_1_1                 (5)
       tp1.vti                     (6)
       tp2.vti                     (7)
       test3.eva                   (8)
    1  level_2_1_2                 (9)
       tp3.vti                     (10)
       tp4.vti                     (11)
       tp5.vti                     (12)
    2  level_2_2                   (13)
    1  level_2_2_1                 (14)
       tp6.vti                     (15)
       tp7.vti                     (16)
       tp8.vti                     (17)
    1  level_2_2_2                 (18)
       tp9.vti                     (19)
       tp10.vti                    (20)
       tp11.vti                    (21)

    In the example, the numbers to the left of the names are level numbers.
By default, all leaf node files are loadable files and the 0 is assumed when
no level number is given.
    There are 4 levels (level 0 to 3) in the example.  Line 1 contains level 3 name.
Lines (2), (3), and (13) contain level 2 names of which (3) and (13) are subtrees
and (2) is a leaf node (thus a loadable file). Lines (4), (5), and (9) are level 1
items under the level 2 name in line (3).  (4) is a leaf node and thus
is a loadable file.  (5) and (9) are level 1 subtrees.  Lines (6) through (8)
contain level 0 names under the level 1 name in line (5).  Lines (10) to (12)
contain level 0 names under the level name in line (9).  (6), (7), (8), (10),
(11), and (12) all are loadable files since they are leaf nodes. This figure
illustrates that leaf nodes are loadable files by default and a loadable file
can be placed at any level in the file tree.
    By default: the 0 is assumed when no level number appears, which correspond
to lines in the older style, flat operator_tp file.  Since level number 0 is
assigned by default, the older operator_tp files remain compatible.  The level
names in the example are arbitrary;  any name may appear as long as it does not
contain blanks tabs, or other non-alphanumeric characters.  Lines preceded by
"--" are ignored as before.  Names with embedded blanks must be enclosed in matched
single or double quotes.

EXAMPLES

    The following example is a hold over from R4.x.  For a Motif example,
    see xclasslib/multi-level.cxx and include/multi-level.hxx, both
    introduced in R5.0 to support hierarchical dialogs for X11/Motif
    applications.  See also, xclasslib/test_multi_level.cxx for an example
    of using multi_level dialogs in a simple X application.

    Building a tree using dpm/dpm_ml_menus.c/ml_tp_list().
    See ml_tp_list to see how an MTREE is built from an operator_tp file.

    MTREE *mtree = ml_tp_list (ml_operator_tp, ml_max_items, ml_sts);
    mtree->top(); // reset the tree

    responding to menu selections:
    (choice is the index of the selected menu item - 1)

    mtree->down (choice);

    if (mtree->is_level(0))
        load_test_program (mtree->get_name());

    else
        {
        choices = mtree->gen_domain_menu_entries ();
        if (choices)
            {
            hide_current_menu();
            show_current_menu();
            }
        }

    responding to a "Previous button" that displays the parent level:

    hide_current_menu();
    mtree->up();
    show_current_menu();

SEE ALSO
    dpm/dpm_ml_menus.c
    include/list.hxx
    spr 164, /user/alb/bugs4.4/doc/spr164.doc
    xclasslib/multi_level.cxx
    xclasslib/test_multi_level.cxx
    include/multi_level.hxx

KEYWORDS - mtree_list mtree
    GEN_LIST
    LIST_ELEM

REVISION HISTORY
    01-07-03    phu     - added is_leaf_node() inline function.
                        - modified the description of operator_tp file
    08-Feb-95   alb     - added is_flat(), level_name(), is_bottom(), nth_name()
                          inlines, updated documentation
    24-Oct-94   alb     - modified for 5.0
    9/01/92     alb     - spr 3096: added include for tp_limits.h
    7/20/92     alb     - Created




#endif //CLASS_DOC


#ifndef MTREE_HXX
#define MTREE_HXX

#include <string.h>
#include "include/list.hxx"




#define ROOT_LEVEL 0x7fffffff

#ifndef MAX_ITEM_LEN
#define MAX_ITEM_LEN 256
#endif

#define NAMESIZE MAX_ITEM_LEN
typedef TEXT **NAME_LIST;

//#define BAD_INDEX -1


// MTREE_NODE  a node of the tree

class MTREE_LIST;  // forward
class MTREE;       // forward

class MTREE_NODE :  public LIST_ELEM
    {

    MTREE_NODE *parent;         // the parent of this node
    MTREE_LIST *child;          // the list of children of this node
    LCOUNT level;               // the level number of this node
    TEXT name[NAMESIZE];        // test program name or level name
    NAME_LIST name_list;        // list of names stored in children of this node
    LCOUNT list_len;            // length of name list
    friend class MTREE;

public:
    //  class implementations of virtual functions



    //
    // is_root - returns YES if a node is the root of the tree
    //

    BOOL is_root (VOID)
        {
        return parent == NULL;
        }

    //
    // is_leaf - returns YES if a node is a leaf of the tree, otherwise NO
    //

    BOOL is_leaf (VOID)
        {
        return child == NULL;
        }

    //
    // is_empty - returns YES for nodes representing empty levels, otherwise NO
    //

    BOOL is_empty (VOID)
        {
        return !(name[0]);
        }



    //
    // lname - returns the name of the level
    //

    TEXT *lname ()
        { return  name; }

    // other methods -- defined in mtree.cxx

    /* */   MTREE_NODE (VOID);
    /* */   MTREE_NODE (MTREE_NODE *current_level, TEXT *name_string);
    /*  */   virtual ~MTREE_NODE (VOID);
    VOID                append (MTREE_NODE *current_level, TEXT *name_string,
                                STS &sts);
    VOID                del_list (VOID);
    VOID                gen_name_list (STS &sts);
    VOID                printn (STRM &strm = strm_stdout);
    VOID                print_child (STRM &strm = strm_stdout);
    VOID                delete_child();

    }; // MTREE_NODE

// declaration of the child list class which derives from GEN_LIST

DEFINE_LIST (MTREE_NODE *, MTREE_LIST, NULL);


// MTREE itself provides global data and methods pertaining to the whole tree
// all public methods of interest are provided here

class MTREE
    {
    LCOUNT max_allowed_levels;         // maximum level number
    LCOUNT max_allowed_level_count;    // maximum no. of nodes per level
    LCOUNT max_allowed_entries;        // maximum no. of nodes in tree
    LCOUNT node_count;                 // number of nodes in tree
    MTREE_NODE *current;               // address of parent of current level
    MTREE_NODE *root;                  // address of root node

    VOID check_level (MTREE_NODE *current_level, STS &sts);

    public:


    //
    // is_level - returns YES if the current level equals the value passed
    //            as the argument

    BOOL is_level (LCOUNT at_level)
        {
        return current->level == at_level;
        }

    //
    // which_level - returns the level number of the current level
    //

    LCOUNT which_level (VOID)
        {
        return current->level;
        }

    //
    // is_top - returns YES if the current level is the root
    //

    BOOL is_top (VOID)
        {
        return current == root;
        }

    //
    // is_bottom - returns YES if current level is a bottom level
    //

    BOOL is_bottom (VOID)
        {
        return current->level == 1;
        }


    //LTXun16842 -phu
    //is_leaf_node: test if an indexed child is a leaf node
    //              returns true if the child is a leaf node, otherwise false
    //index:        the indexth of the child node being tested
    BOOL is_leaf_node(INT index)
        {
        MTREE_NODE *temp;                  // address of temp node
        BOOL ret_val = FALSE;

        if (!(temp = current))
	    return ret_val;

        if (index >= 0 && index < temp->child->len())
            {
	    temp = temp->child->operator[](index);
            ret_val = temp->is_leaf();
            }
        return ret_val;
        }




    //
    // level_name -- returns the name of the current level
    //

    TEXT *level_name ()
        {
        return current->lname();
        }

    //
    // is_flat -- returns YES if description file has only one level
    //

    BOOL is_flat ()
        {
        return root->level == 1;
        }

    //
    // parent_name -- returns name of parent level of current level
    //

    TEXT *parent_name ()
        {
        if (current->parent)
            return current->parent->lname();
        else
            return NULL;
        }

    //
    // nth_name  -- returns the name of the nth child or NULL if no such child
    //

    TEXT *nth_name (INT n)
        {
        if (!current->child || n >= current->child->len())
            return NULL;
        else
            return current->child->operator[](n)->lname();
        }


    //
    // gen_list - generates an argv-style, NULL-terminated list of the
    //            leafnames of the names stored at the current level of
    //            the tree.  If the list already exists, just returns its
    //            address.

     NAME_LIST gen_list (STS &sts);

    //
    // up - moves the current level of the tree up by one
    //

    VOID up (VOID)
        {
        if (current->parent)
            current = current->parent;
        }

    //
    // down - sets parent of the desired level to the indexth child of the
    //        current level
    //

    VOID down (LCOUNT index);

    //
    // top - sets the level of the tree to the root
    //

    VOID top (VOID)
        {
        current = root;
        }

    //
    // get_name - returns the name stored in the root of the current level
    //            of the tree.  If the current level is 0, the name is a
    //            loadable test program.  Returns NULL if the current level
    //            is empty.
    //

    TEXT *get_name (VOID) const
        {
        if (current->is_empty())
            return NULL;
        else
            return current->name;
        }

    //
    // level_len -- returns the number of nodes at the current level
    //

    LCOUNT level_len (VOID)
        {
        return current->child->len();
        }

    //
    // max_len - returns the maximum allowed number of nodes per level
    //

    LCOUNT max_len (VOID)
        {
        return max_allowed_level_count;
        }

    //
    // max_level - returns the maximum allowed number of levels
    //

    LCOUNT max_level (VOID)
        {
        return max_allowed_levels;
        }

    //
    // num_names - returns the length of the name list for the current level.
    //             Could be -1:  caller should test return value for > 0
    //             rather than boolean 0

    LCOUNT num_names (VOID)
        {
        return current->list_len;
        }



    //
    // num_choices -- returns the number of entries for the current level
    //                Could be -1: caller should test return value for > 0
    //                rather than boolean 0

    LCOUNT num_choices (VOID)
        {
        return current->list_len;
        }


    //
    // num_entries - returns no. of nodes in tree
    //

    LCOUNT num_entries (VOID)
        {
        return node_count;
        }


// other methods -- defined in mtree.cxx

    /**/ MTREE (LCOUNT max_entries = 0x7ffffff,
                           LCOUNT max_level_count = 0x7ffffff,
                           LCOUNT max_level = 9);

    /**/ ~MTREE ();

    VOID                add (LCOUNT at_level, TEXT *name_string,
                             STS &sts);

    VOID                parse (TEXT *filename, STS &sts);
    VOID               reparse (TEXT *filename, STS &sts);


    };   // MTREE


#endif //MTREE_HXX
