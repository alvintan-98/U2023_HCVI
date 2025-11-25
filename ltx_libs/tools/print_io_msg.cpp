/* 
 *  print_io_msg.cxx  --  Uses the ltxprint calls in classlib to queue files.
 *                    Errors are sent to the io window (TIF)and standard out.
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  97-04-16    sherryl SPR 9859 - changed timeout and error message
 *  95-11-02    nonny   SPR 7729 -Changed main returned type to INT
 *  20-Oct-94   sherryl Created.
 */
#include <util/ltx_trans_path.h>
#include <sys/param.h>
#include <stdarg.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>

#include "include/ltxprint.hxx"
#include "include/sock_ipc.hxx"
#include "include/cmds.h"
#include "include/io_cmds.h"

const char *usage  = "[-help] -printer <printer name> <file name> [-tester <tester> ] [-hd/-head <head>] \
[-delete] [-showdebug] [-argsdump] [-minutes <N>]";

TEXT            printer[MAXPATHLEN];
TEXT            file_name[MAXPATHLEN];
TEXT            tester[MAXPATHLEN];
TEXT            prog_name[MAXPATHLEN];
COUNT           head      = 1;
BOOL            delete_when_done = NO;
BOOL            showdebug = NO;
BOOL            argsdump  = NO;
INT             minutes = 15;

// Global size for the maximum text buffer
const COUNT  MAX_TEXT_BUF = ( 4 * 1024 );

/*-h-  VOID print_help()
 *
 *      Prints out the help text for this program.
 *
 */
VOID print_help ( )

{
const char *help_text     = "         give this message:  -help";
const char *pr_text       = "        printer (required):  -printer <printer_name>";
const char *file_text     = "  file to print (required):  <file name>";
const char *tester_text   = "   tester to notify errors:  -tester  <tester name>";
const char *head_text     = "          head (default 1):  -hd/-head <head number>";
const char *delete_text   = "  delete file when printed:  -delete";
const char *debug_text    = "             turn debug on:  -showdebug";
const char *dump_text     = "            dump arguments:  -argsdump";
const char *minutes_text  = "    try only for N minutes:  -minutes <N>";

    printf ("\nUsage: %s %s\n",prog_name,usage);
    printf ( "%s\n", help_text  );
    printf ( "%s\n", pr_text    );
    printf ( "%s\n", file_text  );
    printf ( "%s\n", tester_text);
    printf ( "%s\n", head_text  );
    printf ( "%s\n", delete_text);
    printf ( "%s\n", debug_text );
    printf ( "%s\n", dump_text  );
    printf ( "%s\n", minutes_text  );

printf ( "\n");
printf ( "     This  command  queues a  file to a printer. You must specify both\n");
printf ( "     the printer and the file name. Errors are  written  to  both  the\n");
printf ( "     standard  output  and the io window (TIF), if a tester was specified.\n");
printf ( "     No message is  given  on  successful  completion  unless  the  -showdebug\n");
printf ( "     option  is specified. In that case the success message is written\n");
printf ( "     only to the standard output.\n");
printf ( "\n");
printf ( "     If the -delete switch is specified the file will be deleted after it is printed\n");
printf ( "     The program watches the file for %d minutes by default. Use the\
-minutes\n", minutes);
printf ( "     switch followed by an integer to change the period.\n");
printf ( "\n");
}

/*-h-  VOID handle_error ( BOOL print_not, const TEXT *fmt, ... )
 *
 *      BOOL print_not - controls whether string "File will not be printed" shown
 *      TEXT *fmt - Unix printf style formatting information
 *      ...       - arguments to be formatted, if any
 *
 *  Format the arguments in ... according to fmt and sends them to the io
 *  (here it is called DEV_STDOUT, as defined in include/dsp_msg.h).
 *  The user will see the message printed on the screen in the io window.
 *  The info is also printed to stdout.
 *
 *  This routine does not return.
 */

VOID handle_error ( BOOL print_not, const TEXT *fmt, ... )

{
  // Use the variable number of arguments to build the string to be written to the io.
    TEXT error_string[MAX_TEXT_BUF];
    va_list args; 
    va_start (args, fmt); 
    vsprintf (error_string, fmt, args); 
    va_end (args); 

    TEXT out_string[MAX_TEXT_BUF];
    if (print_not)
        sprintf ( out_string, "?(%s) %s\nFile will not be printed.\n",prog_name,error_string);
    else
        sprintf ( out_string, "?(%s) %s\n",prog_name,error_string);

  // If a tester has been specified send message to io (DEV_STDOUT)
    if ( strcmp ( tester, "" )) 
        {
      // open the mailbox to the dspif
        STS sts;

        SOCK_IPC dspif_sock ( tester, eDspif, sts);
        if ( !sts.ok() )
            {
            printf ("Cannot connect to tester, no message will be printed to the I/O.\n");
            goto after_io;
            }

        IPC_MSG msg;

      // Start the write to the io.
        msg.write_msg ( &dspif_sock, DEV_STDOUT, IO_WRITE, head, STS_OK, sts);
        if ( !sts.ok() )
            {
            printf ("Error starting write message to io:%s\n",sts.msg());
            goto after_io;
            }

      // tell the recepient not to seek
        IO_WRITE_HDR io_hdr;
        io_hdr.seek = 0;   
        msg.write (io_hdr.seek, sts );
        if ( !sts.ok() )
            {
            printf ("Error writing message to io:%s\n",sts.msg());
            goto after_io;
            }

      // Write the actual string.
        msg.write_data ( out_string, strlen(out_string), sts );
        if ( !sts.ok() )
            {
            printf ("Error writing message to io:%s\n",sts.msg());
            goto after_io;
            }

      // Close the message.
        msg.close_write ( sts );
        if ( !sts.ok() )
            {
            printf ("Error closing write message in io_pr:%s\n",sts.msg());
            goto after_io;
            }

        }

after_io:
  // print to stdout
    printf ("%s",out_string);

  // exit
    exit ( -1 );
}

/*-h-  VOID get_args( INT num_args, TEXT *arguments[])
 *
 *      INT num_args  - total number of arguments (argc)
 *      TEXT *args[]  - the arguments (argv)
 *      
 *  Go through the entire argument vector handling switches.  If there are any errors,
 *  invoke the error handling routine, which never returns.
 */
VOID get_args ( INT num_args, TEXT **args )

{
  // tester, printer and file name are the null string to start
    printer[0] = EOS;
    file_name[0] = EOS;
    tester[0] = EOS;

  // Get the program name in a convenient variable
    strcpy ( prog_name, args[0]);

  // loop on all the arguments and set values, if an error exit
    for ( INT this_arg = 1; this_arg < num_args; this_arg++ )

        {
      // if the argument is the empty string go to the next, this makes it easier
      // to invoke from the dlog server, see routine DL_INPUT_SERVER::print_text_file
        if ( !strcmp ( args[this_arg], ""))
            continue;

      // if the first character is not '-' it must be a file name, currently we allow
      // only 1 file per invocation
        if ( args[this_arg][0] != '-' )
            {
            if ( strcmp (file_name,"") )
                {
                handle_error ( YES, "Only one file may be specified.\n    Got '%s' and '%s'."
                                ,file_name,args[this_arg]);
                }
            else
                {
                strcpy ( file_name, args[this_arg]);
                }
            continue;
            }

      // handle the help switches
        if (!strncmp((char *)args[this_arg],"-help", strlen((char *)args[this_arg])) 
                || !strcmp((char *)args[this_arg],"-?"))
            {
            print_help( );
            exit(0);
            }

      // handle the printer switch
        if (!strncmp((char *)args[this_arg],"-printer", strlen((char *)args[this_arg])) )
            {
            if ( num_args == ++this_arg )
                {
                handle_error (YES, "A printer name must be specified after '-printer'.");
                }

            else
                {
              // set the printer name
                strcpy ( printer, args[this_arg] );
                }
            continue;
            }

      // handle the tester switch
        if (!strncmp((char *)args[this_arg],"-tester", strlen((char *)args[this_arg])) )
            {
            if ( num_args == ++this_arg )
                {
                handle_error (YES, "A tester name must be specified after '-tester'.");
                }

            else
                {
              // set the tester name
                strcpy ( tester, args[this_arg] );
                }
            continue;
            }

      // handle the head switch
        if (!strcmp((char *)args[this_arg],"-hd")
                || !strcmp((char *)args[this_arg],"-head") )
            {
            if ( num_args == ++this_arg )
                {
                handle_error (YES, "A head number must be specified after %s.\n",args[--this_arg]);
                }

            else
                {
              // set the head number
                head = atoi ( args[this_arg] );
                }
            continue;
            }

        if (!strncmp((char *)args[this_arg],"-delete", strlen((char *)args[this_arg])))
            {
            delete_when_done = YES;
            continue;
            }
    
        if (!strncmp((char *)args[this_arg],"-showdebug", strlen((char *)args[this_arg])))
            {
            showdebug = YES;
            continue;
            }
    
        if (!strncmp((char *)args[this_arg],"-argsdump", strlen((char *)args[this_arg])))
            {
            argsdump = YES;
            continue;
            }

      // handle the minutes switch
        if (!strncmp((char *)args[this_arg],"-minutes", strlen((char *)args[this_arg])))
            {
            if ( num_args == ++this_arg )
                {
                handle_error (YES, "An integer number must be specified after %s.\n",args[--this_arg]);
                }

            else
                {
              // set the minutes number
                minutes = atoi ( args[this_arg] );
                if (minutes <= 0)
                    {
                    handle_error (YES,"A negative or zero number of minutes cannot \
be specified.\n");
                    }
                }
            continue;
            }

      // if we got here it is an unrecognized option
        handle_error(YES, "Unknown switch:   '%s'\nUsage: %s %s",args[this_arg],prog_name,usage);

        } //end of for

  // If -argsdump was specified, dump the debug switch settings
    if ( argsdump )
        {
        printf ("    show debug     : %s\n",showdebug ? "YES" : "NO");
        printf ("    dump arg       : %s\n",argsdump ? "YES" : "NO");
        printf ("    delete         : %s\n",delete_when_done ? "YES" : "NO");
        printf ("    file name      : %s\n",file_name );
        printf ("    printer        : %s\n",printer );
        printf ("    tester         : %s\n",tester );
        printf ("    head           : %d\n",head );
        printf ("    minutes        : %d\n",minutes );
        }

    return;

} //end of get_args()


/*-h-  INT main ( INT argc, TEXT **argv )
 *
 *  This is the main program.  It does all the work after the arguments
 *  are parsed.
 *
 */
INT main ( INT argc, TEXT **argv )

{
    STS sts;

  // parse the arguments, if there are any error the routine does not return
    get_args ( argc, argv );

  // the printer must not still be the null string
    if ( !strcmp ( printer,""))
        {
        handle_error (YES, "no printer specified.");
        }

  // the file name must not still be the null string
    if ( !strcmp ( file_name,""))
        {
        handle_error (YES, "no file name specified.");
        }

  // Get the access time before calling print command (stat does not change access time)
    struct stat buf; 
    char tch_cmd[1024];
    
    // Make the access time of the file to be as of Jan 1 1970 so that when lp accesses the 
    // file_name it puts the current time stamp & we can see the difference, otherwise 
    // sometimes lp accesses the file in some fraction of seconds & the access time doesn't change
    // as it is maintained only in seconds.
    sprintf (tch_cmd, "touch -at 197001010000.00 %s", file_name);
    
    system (tch_cmd);

    if (ltx_stat(file_name, &buf))
        {
        handle_error (YES, "Cannot get access time of file '%s' before printing\n",file_name);
        }

    if (buf.st_size != 0)
       {
        ltxprint_text ( printer, file_name, sts);
        if ( !sts.ok() )
          handle_error (YES, sts.msg());
       }
     else
       {
       sprintf(tch_cmd, "touch %s", file_name);
       system (tch_cmd);
       }
     if ( !sts.ok() )
      handle_error (YES, sts.msg());

  // Do not delete until after it has been accessed by the print command.  Wait only
  // up to 2 minutes, if it hasn't done it by then there is a serious problem, possibly
 
    if (delete_when_done)
        {
      // Save last access time before print for later comparison
        time_t acctime =buf.st_atime;

      // First time through for sure acctime and buf.st_atime are identical since we
      // haven't yet called stat
        INT seconds = 5;
        INT tries = minutes*(60/seconds);
        while ( acctime == buf.st_atime )
            {
          // try for only some minutes, if that is not long enough there is a real problem
            if (!--tries) 
                {
                handle_error (NO, "Problem printing file '%s' to printer '%s'\n\
The Unix printing command does not seem to be responding.\n\
The file has been in the print queue without printing for %d minutes.\n\
This may indicate one of the following:\n\
    - The print queue is very full and the file will eventually be printed\n\
    - There is a problem with the printer and the file will never be printed\n\
In the second case, copy the file named above and print it when your\n\
system administrator has corrected the problem.\n\
",
                    file_name, printer,minutes);
                }
            sleep (seconds); // sleep to give the background print command time to
                       // print the file, therefore changing buf.st_atime
            if (ltx_stat(file_name, &buf))
                {
                handle_error (YES, "Cannot get access time of file '%s'before printing\n",file_name);
                }
            }
      // If we got here the access time changed meaning the file has been printed, 
      // now we can safely delete it.
        ltx_unlink(file_name);
        }
    
  // if debuging is requested print success
    if ( showdebug )
        {
        printf ("From %s: '%s' queued to printer '%s'.\n",
                prog_name, file_name, printer);
        if ( delete_when_done )
            printf ("       The file will be deleted after printing.\n");
        }

  // exit with a good status
    exit ( 0 );

}
