/*  test_ltxprint.cxx - test ltxprint routines
 * 
 *      Copyright 1994, LTX Corporation
 */

/*          
 *  Revision History:
 *
 *  09-nov-94   sherryl changed debug method to use DEBUG class
 *  20-sep-94   sherryl Created.
 */
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/ltx_std.h"
#include "include/sts.hxx"
#include "include/debug.hxx"
#include "include/ltxprint.hxx"

int main (int argc, char **argv)

{
    LTXPRINT_CONFIG config;
    INT winid;
    TEXT wintxt[1024];
    TEXT *ostype[2] = {"domainos", "solaris2"};
    STS sts;

    ltx_debug.set_debug_flags ( getenv("DEBUG"));

    if (argc < 3)
        {
        printf("Usage: %s <printer> <file>\n", argv[0]);
        exit(0);
        }

    ltxprint_read_printer_file (&config, argv[1], sts);       
    if ( !sts.ok() )
        printf ("error msg:  %s\n", sts.msg());
    else
        {
        if (strlen (sts.msg() ))
            printf ("Warnings: %s\n",sts.msg());

        printf ("printer name: %s\n",config.printer_name);
        printf ("node name:    %s\n",config.node_name);
        printf ("ostype:       %s\n",ostype[config.ostype]);
        printf ("resolution:   %d\n",config.resolution);
        printf ("xpr options:  %s\n",config.xpropts);
        }

    winid = atoi (argv[2]);
    sprintf (wintxt, "%u", winid);
    if ( strcmp ( wintxt, argv[2]) )
        ltxprint_text ( argv[1], argv[2],sts);
    else
        ltxprint_graphics ( argv[1], winid, "", "", sts);
    if (!sts.ok())
        printf ( "%s\n", sts.msg());

    return 0;
}
