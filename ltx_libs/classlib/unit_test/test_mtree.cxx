// test_mtree.cxx -- test for MTREE class
// argument to test_mtree executable is the name of an operator_tp file



/* Revision History
 *
 *  25-Oct-94   alb     Created.
 */

#include <util/ltx_trans_path.h>
#include <stdlib.h>
#include "include/mtree.hxx"


int main (int argc, char **argv)
    {  

    STS sts;

    if (argc < 2)
        {
        fprintf (stderr, "Usage: test_mtree <operator_tp file>\n");
        exit (1);
        }

     MTREE *mt = new MTREE;

     mt->parse (argv[1], sts); 

    if (!sts.ok()) 
        {
        fprintf (stderr, "Couldn't build tree: %s\n", sts.msg()); 
        exit (1);
        }

    mt->print_tree();

    }
