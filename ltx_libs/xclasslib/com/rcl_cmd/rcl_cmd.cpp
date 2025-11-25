//
// Revision History
// ~~~~~~~~~~~~~~~~
// 06-mar-95    sherryl Added sts so can print error msg and exit cleanly when no property.
// 14-nov-94    sherryl On error print out offending line (this will help debug tif)
// 01-jun-94    alski   Got rid of the cout crap since it triples the
//                          size and made it accept a "-r" switch to look
//                       for a response.

#include <string.h>
#include <stdlib.h>

#include "include/rcl.hxx"

/*
 *  This file creates an image that can be run from a command line to issue
 *  a single command to a remote command line server.  With the appropriate
 *  search path, the command
 *
 *      rcl [-r] <tool-name> <remaining-arg> ...
 *
 *  will concatenate all the <remaining-arg>s into a single command and send
 *  the command to the remote command line server known by <tool-name>.
 */

int main (INT argc, TEXT * argv[])
{
    STS sts;
    BOOL response = NO;
        
    if (argc < 3)
        {
        printf ("Error in: ");
        for ( INT i = 0; i < argc; i++)
            printf ("%s ", argv[i]);
        printf ("\nUsage: %s [-r] <tool-name> <command>\n", argv[0]);
        return 1;
        };
    
    argc--;
    argv++;
    
    if (strcmp (*argv, "-r") == 0)
        {
        response = YES;
        argv++;
        argc--;
        }
    
    RCL test_rcl (argv[0], sts);
    if (!sts.ok())
        {
        printf("%s\n",sts.msg());
        exit(1);
        }
    TEXT command[10240];
    strcpy (command, argv[1]);
    for (int i = 2; i < argc; i++)
        {
        strcat (command, " ");
        strcat (command, argv[i]);
        };

    test_rcl.send (command, response, sts);

    if (response)
        {
        TEXT *reply = (TEXT *)test_rcl.receive (sts);

        printf (reply);
        XtFree (reply);
        }

    return 0;
}
