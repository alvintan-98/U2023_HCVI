/* mtree.cxx -- methods for class MTREE and class MTREE_NODE */

/* Revision history
 *
 *  95-11-02        jfs         - fixed comment-in-comment warning for SPR 7725.
 *  08-Feb-95       alb         - parse(): changed fopen to ltx_fopen
 *                                and added sts argument, generalized error
 *                                messages, removed code that adds default
 *                                path to leaf names, checked for wrong file
 *                                type;  added reparse() method
 *  24-Oct-94       alb         - Modified for 5.0 -- use TKN for parsing
 *  11-08-93        judd        - Changed gen_domain_entries to generate
 *                                just the leafnames of the paths instead
 *                                of the entire path.
 *  07-21-92        alb         - Created
 *
 */

#include "include/mtree.hxx"
#include "include/tkn.hxx"
#include "include/ltx_fopen.hxx"
#include "include/filename.hxx"


/*-h     MTREE_NODE::MTREE_NODE (void)
 *
 *      Creates an empty tree node.  Used to construct the root.
 */

MTREE_NODE::MTREE_NODE (VOID)
    {
    parent = NULL;
    child = NULL;
    level = ROOT_LEVEL;
    name_list = NULL;
    list_len = 0;
    name[0] = '\0';
    }

/*-h     MTREE_NODE::MTREE_NODE (current_level, name_string)
 *      MTREE_NODE  *current_level         - address of parent
 *      TEXT *name_string                  - name of entry or level
 *
 *  Used to construct any node except the root.
 */

MTREE_NODE::MTREE_NODE (MTREE_NODE *current_level, TEXT *name_string)
    {
    parent = current_level;
    child = NULL;
    name_list = NULL;
    list_len = 0;
    name[0] = '\0';
    if (name_string)
        strcpy (name, name_string);
    level = current_level->level - 1;
    }

/*-h     MTREE_NODE::~MTREE_NODE (VOID)
 *
 *      Deletes a tree in depth-first fashion.
 */

MTREE_NODE::~MTREE_NODE (VOID)
    {
    if (name_list)
        del_list ();
    name_list = NULL;

    if (child)
        delete_child ();

    delete child;
    child = NULL;
    }


/*-h-   VOID delete_child()
 *
 *  Deletes the children of a node.
 */

VOID MTREE_NODE::delete_child ()
    {
    if (!child)
        return;

    for (INT i = 0; i < child->len(); i++)
        delete (child->operator[](i));
    }


/*-h-    MTREE::MTREE (max_entries, max_level_count, max_level)
 *
 *      LCOUNT max_entries              - max. no. of nodes in tree
 *      LCOUNT max_level_count          - max. no. nodes per level
 *      LCOUNT max_level                - max. no. of levels
 *
 *  Constructs the single instance that stores tree global info.
 */

MTREE::MTREE (LCOUNT max_entries, LCOUNT max_level_count, LCOUNT max_level)
    {
    max_allowed_entries     = max_entries;
    max_allowed_level_count = max_level_count;
    max_allowed_levels      = max_level;
    node_count = 0;
    root = new MTREE_NODE ();
    current = root;
    }

/*-h-   VOID reparse (filename, sts)
 *      TEXT *filename    -- new description file
 *      STS &sts          -- error object
 *
 *  Recreates the mtree possibly with a new description file. Calling this
 *  is approximately the same as "calling" the destructor.
 */

VOID MTREE::reparse (TEXT *filename, STS &sts)
    {
    if (root)
        {
        delete root;  // recursively deletes entire tree
        root = new MTREE_NODE ();
        node_count = 0;
        current = root;
        parse (filename, sts);
        }
    }




/*-h-    ~MTREE ()
 */

MTREE::~MTREE (VOID)
    {
    if (root)
        delete root;
    root = NULL;
    current = NULL;
    node_count = 0;
    }


/*-h    MTREE_NODE::void append (current_level, name_string)
 *
 *      MTREE_NODE *current_level   - parent of new node
 *      TEXT *name_string           - name of test program or level,
 *                                    NULL for empty levels
 *      STS &sts                    - error object
 *
 *  adds a node to a child list.  The new node becomes the
 *  right-most child.  By virtue of how the MTREE constructor is written,
 *  append requires that the node is a child of the current level.
 */

VOID MTREE_NODE::append (MTREE_NODE *current_level, TEXT *name_string, STS &sts)
    {


    MTREE_NODE *node = new MTREE_NODE (current_level, name_string);

    if (!node)
        {
        sts.error (STS_ERROR, "Allocating node in MTREE_NODE::append");
        return;
        }

    if (!child)
        {
        child = new MTREE_LIST (node);
        if (!child)
            {
            sts.error (STS_ERROR, "Allocating list in MTREE_NODE::append");
            return;
            }
        }

    else
        child->append (node);  //MTREE_LIST::append

    }


/*-h    MTREE::void add (at_level, name_string, sts)
 *      LCOUNT at_level             - the level of the parent for which the new node
 *                                    will be rightmost child
 *      TEXT *name_string           - test program or level name to be stored in new noce
 *      STS &sts                    - status object
 *
 *  Prepares to add a new node to the tree as the rightmost child of the current level
 *  by setting the level of the tree appropriately for MTREE_NODE::append.
 *  Add will insert empty levels if necessary when adding below the current level.
 *  After the addition (in all cases), the level of the tree remains at the parent
 *  of the new node.
 */

VOID MTREE::add (LCOUNT at_level, TEXT *name_string, STS &sts)
    {


    if (at_level < 0)
        {
        sts.error (STS_ERROR, "negative level number encountered in operator_tp file");
        return;
        }

    if (at_level > max_allowed_levels)
        {
        sts.error (STS_ERROR,
                   "maximum level value (%0d) exceeded in operator_tp file",
                    max_allowed_levels);
        return;
        }

    // very first entry -- set root level
    // if first entry does not have max level number,
    // root level will be wrong;  this is dealt with below

    if (which_level() == ROOT_LEVEL)
        {
        current->level = at_level + 1;
        current->append (current, name_string, sts);
        node_count ++;
        return;
        }

    // add at current level

    if (at_level == which_level() - 1)
        {
        check_level (current, sts);
        if (sts.ok())
            {
            current->append (current, name_string, sts);
            node_count ++;
            }
        return;
        }

    // add at level above

    while ( at_level > which_level() - 1 )
        {
        up();

        if (is_level (at_level + 1 ) )
            {
            check_level (current, sts);
            if (sts.ok())
                {
                current->append (current, name_string, sts);
                node_count ++;
                }
            return;
            }

        else if (current->is_root())
            {
            sts.error (STS_ERROR,
                "level numbers in operator_tp file are out of order");
            return;
            }
        }

      // add at level below

      while (at_level < (which_level() - 1))
            {
            if (!(current->child))
                {
                current->append (current, NULL, sts);  // add an empty level
                down (0);
                }

            else
                {
                down (current->child->len() - 1);  // most rightward child becomes
                                                   // parent of current level
                }

            if (is_level (at_level + 1) )
                {
                check_level (current, sts);
                if (sts.ok())
                    {
                    current->append (current, name_string, sts);
                    node_count ++;
                    }
                }

            else if (which_level() == 1)      // trying to add below level 0
                                              // this is a coding error
                crash (STS_ERROR,
            (TEXT *) "MTREE_NODE::add internal error: attempt to add a node below level 0");

            }
        }

/*-h-   MTREE::VOID check_level (current_level, sts)
 *      MTREE_NODE *current_level       - parent of current level
 *      STS &sts                        - error object
 *
 *      Checks to see that the current level or the entire tree do not already
 *      have the maximum number of nodes.
 */

VOID MTREE::check_level (MTREE_NODE *current_level, STS &sts)
    {
    if (node_count == max_allowed_entries)
        sts.error (STS_ERROR,
    (TEXT *) "maximum number of entries (%0d) exceeded", max_allowed_entries);

    else

    if (current_level->child && current->child->len() == max_allowed_level_count)
        sts.error (STS_ERROR,
    (TEXT *) "maximum number of entries per level (%0d) exceeded", max_allowed_level_count);

    }

// gen_list - generates an argv-style, NULL-terminated list of the
//            leafnames of the names stored at the current level of
//            the tree.  If the list already exists, just returns its
//            address.

NAME_LIST MTREE::gen_list (STS &sts)
    {
      if (current->name_list)
	return current->name_list;

      else if (current->list_len == -1)
	return NULL;

        else
	  {
            current->gen_name_list (sts);
            if (sts.ok())
	      return current->name_list;
            else
	      return NULL;
	  }
    }


// down - sets parent of the desired level to the indexth child of the
//        current level
//

VOID MTREE::down (LCOUNT index)
    {
      if (current->child && index <= current->child->len() )
	{
	  //   current->choice = index;
	  current = current->child->operator[](index);
	}
    }


/*-h    MTREE_NODE::VOID gen_name_list (STS &sts)
 *      STS &sts                -- error object
 *
 *  Generates a list of names stored in the child list of the node.  The
 *  list is "argv-style" -- an array of addresses of NULL-terminated
 *  strings with the final entry NULL.  .
 */

VOID MTREE_NODE::gen_name_list (STS &sts)
    {

    TEXT *tp;           // points to names
    LCOUNT name_len;     // lengths of names
    NAME_LIST nl;       // points to slots in name_list
    LCOUNT i;

    if (list_len == -1) // previous error encountered
        return;

    if (!child || child->operator[](0)->is_empty())
        {
        list_len = -1;
        return;
        }

    list_len = child->len();

    if (!list_len)
        {
        list_len = -1;
        return;
        }

    name_list = new TEXT * [list_len + 1];

    if (!name_list)
        {
        list_len = -1;
        sts.error (STS_ERROR, "Allocating name list in gen_name_list");
        return;
        }

    for (i = 0, nl = name_list; i < list_len; i++, nl++)
        {
        tp = child->operator[](i)->name;
        name_len = strlen (tp);
        *nl = new char [name_len + 1];
        strcpy (*nl, tp);
        }

    *nl = NULL;
    }


/*-h    MTREE_NODE::VOID del_list (VOID)
 *
 *  Deletes the name list of a node.
 */

VOID MTREE_NODE::del_list (VOID)
    {

        for (NAME_LIST name1 = name_list; *name1; name1++)
            delete [] *name1;

        delete[] name_list;
        name_list = NULL;
        list_len = 0;
    }



/*-h    MTREE_NODE::void printn (strm)
 *      STRM &strm              - i/o object
 *
 *
 *  prints a tree in depth-first fashion starting at selected node.
 */

VOID MTREE_NODE::printn (STRM &strm)
        {

         if ( !is_empty() )
                strm.printf ((TEXT *) "%d\t%s\n", level, name);
          else
                strm.printf ((TEXT *) "%d\t%s\n", level, "EMPTY");

        if (child)
            print_child (strm);
        }


/*-h-   VOID print_child (strm)
 *      STRM &strm          -- io object
 *
 *  Prints a set of children of a node.
 */

VOID MTREE_NODE::print_child (STRM &strm)
    {
    if (!child)
        return;

    for (INT i = 0; i < child->len(); i++)
        child->operator[](i)->printn (strm);
    }


/*-h-   VOID parse ( filename, sts)
 *      TEXT *filename         -- name of operator_tp file
 *      STS &sts               -- error object
 *
 *  Parses the description file creating the MTREE structure.
 */

VOID MTREE::parse (TEXT *filename, STS &sts)
    {
    TKN     tkn;
    TEXT    buf[MAX_LINE_SIZE];
    FILE    *fl;
    TEXT    name[MAX_LINE_SIZE];
    TEXT    *tpname;
    FILENAME fn;

    COUNT token_type;
    LCOUNT level;
    LCOUNT file_line = 1;


    fl = ltx_fopen (filename, (TEXT *) "r", sts);
    if (!fl)
        {
        sts.error (STS_ERROR,
                  (TEXT *) "Could not open description file %s", filename);
        return;
        }

    fn = filename;
    if (!fn.is_reg())
        {
        sts.error (STS_ERROR,
                   (TEXT *) "Description file %s is not a regular file", filename);
        return;
        }

    tkn.set_comment ((TEXT *) "--");

    for (; fgets (buf, MAX_LINE_SIZE, fl); file_line++ )
        {
        buf[strlen(buf)-1] = '\0';
        level = 0;  // default if no level number in entry

        tkn.set_line (buf);

        if ((token_type = tkn.get()) == TKN_EOL)
            continue;

        if (token_type == TKN_INT)
            {
            level = tkn.int_val();
            token_type = tkn.get();
            }


        if (token_type == TKN_ID || token_type == TKN_QSTRING)
            {
            // quotes used when embedded blanks in names
            if (token_type == TKN_QSTRING)
                tpname = tkn.remove_quotes (name);
            else
                tpname = tkn.str();

//            fn = tpname;

//            if (level == 0 && fn.is_leaf())
//                {
//                fn.new_path (name, LTX_TP);
//                tpname = name;
//                }

            add (level, tpname, sts);
            if (!sts.ok())
                {
                fclose (fl);
                return;
                }
            token_type = tkn.get();
            } // TKN_ID

        if (token_type == TKN_EOL)
            continue;  //ignore level number as sole entry

        else
            {
            sts.error (STS_ERROR,
                "Invalid entry in description file, line %0d", file_line);
            fclose (fl);
            return;
            }

        } // for

    fclose (fl);
    top();  // reset tree to top
    }


