/*  check_printer_config.cxx - parses lines in a printer configuration file
 * 
 *      Copyright 1994, LTX Corporation
 */

/*          
 *  Revision History:
 *
 *  01-nov-94   sherryl changed xpr: to xpr
 *  20-oct-94   sherryl Created.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include <sysent.h>
#include <sys/file.h>
#include "include/ltx_names.h"
#include "include/ltxprint.hxx"

int main (int argc, char **argv)

{
    LTXPRINT_CONFIG config;
    TEXT filename[MAX_FILE_NAME];
    const char *ostype[2] = {"domainos", "solaris2"};
    STS sts;

    if (argc < 2)
        {
        printf("\nUsage: %s <printer config file> | -h[elp]\n", argv[0]);
        exit(0);
        }

    if ( !strncmp (argv[1], "-help", strlen(argv[1]) ))
        {
        printf("\nUsage: %s <printer config file> | -h[elp]\n\n", argv[0]);
        printf("This command reads an LTX printer configuration file, checking for\n");
        printf("unknown options.  Any unknown options will be printed as warnings.\n");
        printf("The resulting printer configuration will be printed as well.\n");
        printf("This program should be run on all files in %s .\n", LTX_PRINTERS);
        printf("\n");
        printf("A printer configuration file name is required.  The file name\n");
        printf("must be a leaf name (contains no /). If the file is not found in\n");
        printf("/ltx/printers the current working directory is used.\n");
        printf("\n");
        printf("Legal options and their default values are:\n");
        printf("\n");
        printf("Option  Legal Value                 Default value\n");
        printf("------  ----------------------      -----------------\n");
        printf("name    <printer name>              same as file name\n");
        printf("node    <node attached to>          none\n");
        printf("ostype  [domainos | solaris2]       domainos\n");
        printf("res     <integer>                   72\n");
        printf("xpr     <xpr options>               none\n\n");
        exit(0);
        }

    if ( strchr( argv[1], '/') )
        {
        printf("The file name must not contain '/'.\n");
        exit(1);
        }

    sprintf (filename, "%s/%s",LTX_PRINTERS, argv[1]);
  /* Check that the file actually exists in LTX_PRINTERS or "./" */
    if (ltx_access (filename, F_OK))  /* choice must exist!! */
        {
        ltxprint_set_ltxprinterdir(".");
        sprintf (filename, "./%s", argv[1]);
        if (ltx_access (filename, F_OK))  /* choice must exist!! */
            {
            printf("Printer configuration file '%s' not found in %s or current working directory.\n",
                argv[1], LTX_PRINTERS);
            exit(1);
            }
        }

    ltxprint_read_printer_file (&config, argv[1], sts);       
    if ( !sts.ok() )
        {
        printf ("error msg:  %s\n", sts.msg());
        exit(1);
        }

    if (strlen (sts.msg() ))
        printf ("%s\n",sts.msg());

    printf ("Printer configuration from %s:\n",filename);
    printf ("    printer name: %s\n",config.printer_name);
    printf ("    node name:    %s\n",config.node_name);
    printf ("    ostype:       %s\n",ostype[config.ostype]);
    printf ("    resolution:   %d\n",config.resolution);
    printf ("    xpr options:  %s\n",config.xpropts);

    exit(0);

}
