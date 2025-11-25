/*
 *  showpath.c  --  shows the system's view of the given path
 *
 *      Copyright 1995, LTX Corporation
 * 
 *  This program takes a path name as input and outputs the exact full path by
 *  which it would access that object.  Given the -c switch the canonical name
 *  is output instead.
 *  It is intended for internal LTX use only and is not supported in any way.
 *  Use of the program is simple.  Type "showpath -h" for help.
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  96-09-17    sherryl SPR 7249/9235 changed to have -n and offer node_relative.
 *  95-07-27    dano    Exit status now 0 if it can resolve the path completely.
 *                          1 otherwise.
 *  95-07-17    sherryl Fix help text..
 *  95-04-17    sherryl Created.
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/paths.h"

/*-h-  void print_help(char *name)
 *
 *  char *name - name of invoked program
 *
 *  Prints help info and exits
 */
void print_help(char *name)
    {
    printf(" \n\
Usage: %s <path> | -h[elp] [-c] [-d]\n\
\n\
    -c      : print canonical name\n\
    -n      : print name in node relative format (node:/path)\n\
    -d      : print debugging information\n\
    -h[elp] : print help and exit\n\
\n\
This program translates the given path into various forms. By default,\n\
the exact name by which the local node would find the path is printed.\n\
The '-c' switch causes the canonical name to be printed instead.  The\n\
canonical name is the form in which path names are passed between LTX\n\
applications (for instance the CEX load <path> command and the TCIF, or\n\
the CEX summary -to <path> command and the dlog server).\n\
If the path goes through an automount point the output name will be\n\
identical to the input name.\n\
The node relative form gotten with the '-n' switch is <node>:<path>\n\
Only one of '-c' and '-n' may be specified per program invocation.\n\
This program accepts names in all three forms.\n\
The '-help' option prints this message and exits.\n\
\n\
Exits with a status of zero if it can resolve the path completely.\n\
Otherwise, it exits with a status of 1.\n\
",name);
    exit(1);
    }

/*-h-  int main(int argc, char **argv)
 *
 *
 */
int main(int argc, char **argv)
{
	if (argc < 2) 
        {
        print_help(argv[0]);
	    }

    int have_path = 0;
    int canonical = 0;
    int node_relative = 0;
    int exitStatus = 0;
    
    extern int track_paths; // this is defined in util/paths.c needs to be fixed
                            // when 5.0 reopens, use set_debug routine - sherryl 95-05-12
    char path[FULL_PATH_LEN];
    for (int i = 1; i < argc; i++)
        {
        if (*argv[i] == '-')
            {
            if (!strcmp(argv[i],"-c"))
                canonical = 1;
            else if (!strcmp(argv[i],"-n"))
                node_relative = 1;
            else if (!strcmp(argv[i],"-d"))
                track_paths = 1;
            else if (!strcmp(argv[i],"-h") || !strcmp(argv[i],"-help") || 
                    !strcmp(argv[i],"-?"))
                {
                print_help(argv[0]);
                }
            else
                {
                printf("Error: Unknown option '%s'.\n",argv[i]);
                printf("Use -h[elp] to get help.\n");
                printf("Exiting...\n");
                exit(1);
                }
            }
        else
            {
            if (have_path)
                {
                printf("Error: only one path name may be specified!\n");
                printf("Found '%s' and '%s'.\n",path, argv[i]);
                printf("Use -h[elp] to get help.\n");
                printf("Exiting...\n");
                exit(1);
                }
            strcpy(path, argv[i]);
            have_path = 1;
            }
        } 

    if (!have_path)
        {
        printf("Error: No path name specified.\n");
        printf("Use -h[elp] to get help.\n");
        printf("Exiting...\n");
        exit(1);
        }

    if (canonical && node_relative)
        {
        printf("Error: May choose only one of -c and -n.\n");
        printf("Use -h[elp] to get help.\n");
        printf("Exiting...\n");
        exit(1);
        }

    char returnPath[MAXPATHLEN + 1];

    exitStatus = !(copy_full_path_mount(path, returnPath));

    if (canonical)
        printf("%s\n",canonical_path(returnPath));
    else if (node_relative)
        printf("%s\n",node_relative_path(returnPath));
    /* if neither chosen do the default */
    if (!canonical && !node_relative)
        printf("%s\n", returnPath);

    exit(exitStatus);
}
