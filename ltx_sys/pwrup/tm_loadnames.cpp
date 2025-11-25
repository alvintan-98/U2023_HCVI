/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1984, LTX Corporation, Westwood, MA.
 */

/*
 * tcif_loadnames.c - routines for storage and retrieval of TM load names
 * 
 *  This module provides the ability to associate TM's with their various load
 *  file names.  Full path file names are expected to be used.  The names are
 *  stored based upon TMID and possibly a Tag_String.  The Tag_String is meant to
 *  allow multiple files to be stored for some TMs such as the DPC which has
 *  two sequencer files in addition to the driver code.  Ordinary driver code
 *  will be tagged with a NULL string.
 * 
 *  Revision History: 
 *  
 *  91-11-14    jfs     ANSI Conversion.
 *  10-12-90    FLB     Modified routine get_tm_tnode to handle tag_str pointing to an
 *                          empty string.
 *                      Deleted routine cmp_tnode since it is obsolete.
 *                      Modified routine add_tm_loadname to not install an empty
 *                          tag_str since it is equivalent to a NULL pointer.
 *  10-04-90    FLB     Created module as part of High_Voltage_Digital_Pin project
 *                          to provide Cadence with the ability to find the load files
 *                          in order for Cal's and Checkers to extract data from them.    
 */

#include <stdlib.h>
#include <string.h>
#include "tm_loadnames.h"                             

/*********************************************************************************
 *  Global data needed to maintain state information
 *********************************************************************************/

typedef struct tm_loadfile_tnode TM_LOADFILE_TNODE ;
struct tm_loadfile_tnode
    {
    WORD                tmid ;
    TEXT               *tag_str ;
    TEXT               *fname ;
    TM_LOADFILE_TNODE  *bef ;
    TM_LOADFILE_TNODE  *aft ;
    } ;
        /***********************************^^^^^********************************
         * Note that the 'tag_str' and 'fname' fields in the above struct are of
         * type LWORD rather than (TEXT *) which is what is desired, because the
         * compiler treats (TEXT *f) the same as (TEXT f[]) and ends up generating
         * addresses, etc. according to this assumption.  This causes obscure 
         * problems at runtime because the heap gets corrupted, probably by strcpy.
         * Until this problem is adequately corrected, the fields will have to be
         * explicitly cast as needed.
         ************************************************************************/

typedef enum cmpval {EQ, BEF, AFT} CMPVAL ;

static TM_LOADFILE_TNODE  *tm_loadfile_tree = NULL ;

/*********************************************************************************
 *  Private internal support functions
 *********************************************************************************/
/*-h- VOID free_tnode (TM_LOADFILE_TNODE *tnode)
 *
 *  This function is used to free a node on the tree.  It uses recursion to
 *  keep track
 */
static VOID free_tnode (TM_LOADFILE_TNODE *tnode)
    {
    if (tnode != NULL)
        {
        free_tnode (tnode->bef) ;
        free_tnode (tnode->aft) ;

        if (tnode->tag_str != NULL)
            {
            free (tnode->tag_str) ;
            }
        if (tnode->fname != NULL)
            {
            free (tnode->fname) ;
            }
        free (tnode) ;
        }
    }

/*-h- CMPVAL get_tm_tnode (WORD tmid, TEXT *tag_str, 
 *             TM_LOADFILE_TNODE **tnode_ptr_ptr)
 *            
 *  This function is used to get the node which matches the indicated info.
 *  Returns EQ if the nod eis found, BEF if the info belongs in a node ordered BEFore 
 *  the node returned, and AFT if the info belongs in a node ordered AFTer node 
 *  returned.
 *  Note that when not found, the pointer to the node it should be attached to is 
 *  returned.
 */
static CMPVAL get_tm_tnode (WORD tmid, TEXT *tag_str, 
    TM_LOADFILE_TNODE **tnode_ptr_ptr)
    {
    FAST TM_LOADFILE_TNODE *tnode  = tm_loadfile_tree ;
    FAST TM_LOADFILE_TNODE *pnode  = NULL ;
    FAST CMPVAL             result = BEF ;
    FAST WORD               c ;
    FAST TEXT              *ntag ;
    
    while ((tnode != NULL) && (result != EQ))
        {
        pnode = tnode ;
        if (tmid > tnode->tmid)
            {
            tnode = tnode->aft ;
            result = AFT ;
            }
        else if (tmid < tnode->tmid)
            {
            tnode = tnode->bef ;
            result = BEF ;
            }
        else /* (tmid == tnode->tmid) check strings */
            {
            if (tnode->tag_str == NULL)
                {
                if (tag_str == NULL)
                    {
                    result = EQ ;
                    }
                else if (tag_str[0] == EOS)
                    {
                    result = EQ ;
                    }
                else
                    {
                    tnode = tnode->aft ;
                    result = AFT ;
                    }
                }
            else if (tag_str == NULL)
                {
                tnode = tnode->bef ;
                result = BEF ;
                }
            else
                {
                c = 0 ;
                ntag = (TEXT *)tnode->tag_str ;
                while ( (tag_str[c] != EOS) 
                        && (ntag[c] != EOS) 
                        && (tag_str[c] == ntag[c]) 
                      )
                    {
                    c++ ;
                    }
                if (tag_str[c] == ntag[c]) 
                    {
                    result = EQ ;
                    }
                else if (tag_str[c] < ntag[c]) 
                    {
                    tnode = tnode->bef ;
                    result = BEF ;
                    }
                else /* (tag_str[c] > ntag[c]) */
                    {
                    tnode = tnode->aft ;
                    result = AFT ;
                    }
                }
            }
        } /* end while */

    *tnode_ptr_ptr = pnode ;
    return (result) ;
    }

/*********************************************************************************
 *  Exported module interface routines
 *********************************************************************************/

/*-h- VOID add_tm_loadname (WORD tmid, TEXT *tag_str, TEXT *fname)
 *
 *    This routine adds a new tm load name into a tree for
 *    later retrieval.
 */
VOID add_tm_loadname (WORD tmid, TEXT *tag_str, TEXT *fname)
    {
#define New_TNode   ((TM_LOADFILE_TNODE *) malloc (sizeof(TM_LOADFILE_TNODE)))

    TM_LOADFILE_TNODE   *tnode ;
    CMPVAL               cmp ;
    BOOL                 tnode_is_new = NO ;

    if (tm_loadfile_tree == NULL)
        {
        tm_loadfile_tree = New_TNode ;
        tnode            = tm_loadfile_tree ;
        tnode_is_new     = YES ;
        }
    else
        {
        cmp = get_tm_tnode (tmid, tag_str, &tnode) ;
        if (cmp == EQ)
            {           /* free old fname so that it can be replaced below */
            free (tnode->fname) ;
            }
        else 
            {
            if (cmp == AFT)
                {
                tnode->aft = New_TNode ;
                tnode      = tnode->aft ;
                }
            else /* (cmp == BEF) */
                {
                tnode->bef = New_TNode ;
                tnode      = tnode->bef ;
                }
            tnode_is_new     = YES ;
            }
        }
    if (tnode_is_new)
        {               /* initialize all fields properly */
        tnode->tmid     = tmid ;
        tnode->bef      = NULL ;
        tnode->aft      = NULL ;
        tnode->tag_str  = NULL ;

        if (tag_str != NULL)
            {                   /* do not bother to install an empty tag_str */
            if (tag_str[0] != EOS)
                {       /* new node needs tag_str installed */
                tnode->tag_str = (TEXT *) malloc (1 + strlen(tag_str)) ;
                strcpy (tnode->tag_str, tag_str) ;
                }
            }
        }
        /* install fname */
    tnode->fname = (TEXT *) malloc (1 + strlen(fname)) ;
    strcpy (tnode->fname, fname) ;
    }


#define MAKETESTno

#ifdef MAKETEST

VOID main ( INT, TEXT ** )
    {
    clear_tm_loadnames ();

    add_tm_loadname (5, NULL, "five");
    add_tm_loadname (7, NULL, "seven");
    add_tm_loadname (4, NULL, "four");
    add_tm_loadname (2, NULL, "two");
    add_tm_loadname (1, NULL, "one");
    add_tm_loadname (6, NULL, "six");
    add_tm_loadname (3, NULL, "three");
    add_tm_loadname (8, NULL, "eight");
    add_tm_loadname (5, "tag", "tagged five");

    printf ("'%s'\n", tm_loadname(5, "tag"));
    printf ("'%s'\n", tm_loadname(2, ""));
    printf ("'%s'\n", tm_loadname(2, NULL));
    }
#endif

