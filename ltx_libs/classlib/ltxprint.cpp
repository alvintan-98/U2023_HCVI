//  ltxprint.cxx - standard routines to spool files to a printer
//
//      Copyright 1994, LTX Corporation
//


//  Revision History:
//
//  99-09-10    yux     In ltxprint_default_printer(), make reply static to
//                      prevent BSR error when return
//  99-09-08    alam    REWROTE all functions to be Solaris 7 compliant.
//  97-05-19    sherryl Added comments to ltxprint_text and ltxprint_graphics
//                      regarding the fact that sts is ignored.
//  96-12-18    sherryl SPR 9658 - change ltxprint_execute_cmd to block
//                      SIGCHLD before calling system() and unblock after.
//                      Also, put back in function header comments that had
//                      been removed, and commented routines that had been
//                      added without comments.
//  96-11-18    sgorin  Added ltxprint_default_printer() and
//                      ltxprint_printer_list().
//                      ltxprint_read_printer_file() always returns the config
//                      defaults.
//                      ltxprint_execute_cmd() now takes a printer argument,
//                      which it copies to CurrentPrinter.  Removed popen
//                      comments.
//                      ltxprint_text() and ltxprint_graphics() now ignore
//                      errors from ltxprint_read_printer_file() and print
//                      using the default config.
//  96-03-25    shm     Fixed 95q4 compiler on solaris 2.4 warning.
//                      search for "95q4 warning".
//  22-feb-96   alam    Removed all X routines to xclasslib
//  01-dec-95   alam    Added ltxprint_pixmap() and supporting routines. This
//                      function replaces ltxprint_graphics () to print from a
//                      constant size pixmap rather than a simple window dump.
//  29-nov-94   sherryl changed first choice path of xwd/xpr on Sun to
//                      /usr/bin/X11
//  09-nov-94   sherryl changed tkn_push to TKN_CURRENT_VALS
//  09-nov-94   sherryl changed from popen to system, left popen commented in
//                      code
//                      changed debug method to use DEBUG class
//  01-nov-94   sherryl changed xpr: to xpr
//  28-oct-94   sherryl changed && to | in popen commands.
//  24-sep-94   sherryl changed debug to ltxprint_debug
//  21-sep-94   sherryl ifdef'd include of sysent.h.
//  20-sep-94   sherryl Created.


#include <sys/types.h>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>

#include <sys/param.h>


#include "include/filename.hxx"
#include "include/ltx_names.h"
#include "include/string.hxx"
#include "include/strlib.h"
#include "include/tkn.h"
#include "include/debug.hxx"
#include "include/ltxprint.hxx"

char *AppPrinterEnvVarName;
char *ConnectedTesterName;

//This is used for casting static methods that are being pass in
//function get_printer_names(char ***list, int (*compare) (const void *, const void *))


extern "C" {
typedef int(*CompareType)(const void*, const void*);
}


// Globa to aid debugging
BOOL usealtprinterdir = 0;
TEXT ltxprintersdir[MAX_FILE_NAME]; // used to find files in an alternate
                                    // directory

static char CurrentPrinter[MAXPATHLEN];  // Last printer used;

static TKN_TAB cmd_tab[] =
    {
    {"\03res",          LTXPRINT_TKN_RES},
    {"\03xpr",          LTXPRINT_TKN_XPROPT},
    {"\04name",         LTXPRINT_TKN_NAME},
    {"\04node",         LTXPRINT_TKN_NODE},
    {"\06ostype",       LTXPRINT_TKN_OSTYPE},
    };

#define CMD_TAB_SIZE (sizeof (cmd_tab) / sizeof (TKN_TAB))

//extern "C" int get_printer_names(char ***list, int (*compare) (const void *, const void *));

//-h- static BOOL potentially_valid_print_config(char *filename)
//
//       *filename - file to check
//
/*  Returns whether or not the filename given is could actually represent
 *  a valid printer configuration file. The file may not be a link, and
 *  must be a regular file.
 */
static BOOL potentially_valid_print_config(char *filename)
    {
    FILENAME file (filename);
    return (!file.is_link() && file.is_reg() );
    }


/*-h-  VOID ltxprint_set_ltxprinterdir ( TEXT *dir)
 *
 *      TEXT *dir - alternate directory to locate printer config files
 *
 *  Allows user to specify that printer config files are to be found in
 *  an alternate directory.  The intention of this is to be used ONLY in the
 *  testing of ltxprint.  In production ALL printer config files must come
 *  from /ltx/printers.
 */
VOID ltxprint_set_ltxprinterdir(const char *dir)
{
    usealtprinterdir = 1;
    strcpy (ltxprintersdir, dir);
}


/*-h-  VOID ltxprint_read_printer_file ( LTXPRINT_CONFIG *config, TEXT *printer, STS &sts)
 *
 *      LTXPRINT_CONFIG *config - structure to hold configuration parameters
 *      TEXT *printer           - leafname of printer config file in /ltx/printers
 *
 *  This function will open the printer configuration file /ltx/printers/printer
 *  and parse the configuration parameters.  Any error in accessing the file
 *  causes the routine to set sts.error with a bad status code and error message.
 *  Unknown parameters are not considered errors.  This includes misspelled parameters.
 *
 *  If there are no errors and no unknown parameters sts.ok() will return true
 *  and sts.msg() will return a 0 length string.
 *
 *  If unknown parameters are found in the file sts.ok() will return true
 *  but the sts.msg() contains a non-zero length message with info regarding the
 *  unknown parameters.  This is intended to be used mainly by a printer config file
 *  checker program.
 *
 *  If there are no errors "config" will hold the printer configuration.  This
 *  is the default configuration modified by the options found in the file.
 */
VOID ltxprint_read_printer_file ( LTXPRINT_CONFIG *config,
                                  TEXT *printer, STS &sts)
{
    COUNT   cmd;
    SETJMP_SAFE_TYPE(FILE*) config_file;
    TEXT    filename[MAX_FILE_NAME];
    BOOL    firstwarning = YES;
    TEXT    line[MAX_LINE_LEN];
    COUNT   line_no=0;
    LCOUNT  osval;
    TEXT   *retval;
    jmp_buf tkn_jmp;
    TEXT    unknownopt[MAX_LINE_LEN];
    TEXT    unknownopterr[MAX_LINE_LEN];

    unknownopt[0] = '\0';
    unknownopterr[0] = '\0';
    memset(&tkn_jmp, 0, sizeof(jmp_buf));

    // use an alternate directory to find the printer config file is indicated
    if ( usealtprinterdir )
        sprintf (filename, "%s/%s",ltxprintersdir, printer);
    else
        sprintf (filename, "%s/%s",LTX_PRINTERS, printer);

    // set up defaults                             defaults
    strcpy ( config->printer_name, printer);   // same as file name
    config->node_name[0] = '\0';               // none
    config->ostype       = DOMAINOS;           // DOMAINOS
    config->resolution   = 72;                 // 72
    config->xpropts[0]   = '\0';               // none

    // Check that the file actually exists
    if (!potentially_valid_print_config(filename))
        {
        //sts.error (STS_BAD_STS,  "Invalid printer config file '%s'", filename);
        return;
        }

    // Open the file for reading
    config_file = fopen ( filename, "r" );
    if ( !config_file )
        {
        sts.error (UNIX_STS, "Cannot open printer config file '%s', print task is done without config options.", filename);
        return;
        }

    tkn_push (TKN_CURRENT_VALS);
    tkn_set_key_tab (cmd_tab, CMD_TAB_SIZE);
    line_no = 0;

    // any tokenizing errors return here
    if (!setjmp (tkn_jmp))
        tkn_set_longjmp (tkn_jmp);
    else
        {
        fclose (config_file);
        tkn_pop ();
        sts.error ( STS_BAD_STS,
                    "Error reading printer config file '%s' line %d:\n    %s, print task is done without config options.",
                    filename, line_no, tkn_error_text ());
        return;
        }

    firstwarning = NO;

    // read in all lines in the file and parse each one
    // 95q4 warning: added a pair of parentheses to enclose the assignment
    // statement
    while ( ( retval = fgets ( line, MAX_LINE_LEN, config_file) ) )
        {
		line_no++;
        // fgets puts the newline at the end, get rid of it
        line[strlen(line)-1] = '\0';
        tkn_set_line (line);

        cmd = tkn_get ();

        switch (cmd)
            {
            case LTXPRINT_TKN_NAME:
                tkn_need (TKN_STRING);
                str_trunc_copy (config->printer_name, tkn_token_text (),
                                MAX_FNAME);
                tkn_need (TKN_EOL);
                break;

            case LTXPRINT_TKN_NODE:
                tkn_need (TKN_STRING);
                str_trunc_copy (config->node_name, tkn_token_text (),
                                MAX_FNAME);
                tkn_need (TKN_EOL);
                break;

            case LTXPRINT_TKN_OSTYPE:
                osval = tkn_need_1of ("domainos", DOMAINOS,
                                      "solaris2", SOLARIS2,
                                      NULL);
                config->ostype = (OSTYPE) osval;
                tkn_need (TKN_EOL);
                break;

            case LTXPRINT_TKN_RES:
                tkn_need (TKN_INT);
                config->resolution = (WORD)tkn_int_val ();
                tkn_need (TKN_EOL);
                break;

            case LTXPRINT_TKN_XPROPT:
                strcat( config->xpropts, tkn_rest_line());
                break;

            case TKN_EOL:
                // ignore blank lines
                break;

             /* unknown options go into the error message, but the error code is not
              * set, the caller can check the length of the error message to see if there
              * were unknown options.  By not calling this an error we can add options
              * to the configuration file without messing up older versions of the OS.
              */
             default:
                if ( firstwarning )
                    {
                    sprintf (unknownopterr,
                             "\nWarning:\nUnknown option(s) in printer config file '%s'\n",
                             filename);
                    firstwarning = NO;
                    }
                snprintf (unknownopt, MAX_LINE_LEN, "  line %d:  %s\n", line_no, line);
                if ( (strlen (unknownopterr) + strlen(unknownopt)+1) < MAX_ERRMSG_LEN )
                    strcat ( unknownopterr, unknownopt);
                else
                    strncat ( unknownopterr, unknownopt, (MAX_ERRMSG_LEN - strlen (unknownopterr) - 1) );
            }
        }

    fclose (config_file);
    tkn_pop ();

    if (strlen(unknownopterr))
        sts.error( (STS_CODE) STS_OK, unknownopterr);       	//this cast is needed for WorkShop6
}


//-h-  static VOID ltxprint_execute_cmd ( TEXT *command,
//                                         TEXT *errtext,
//                                         TEXT *printer,
//                                         STS &sts)
//
//      TEXT *command   - command to be executed
//      TEXT *errtext   - text to be included in any error message generated
//      TEXT *printer   - printer name saved when the command appears to work
//
//  This function uses system to run the given command.  stderr is redirected
//  to a file so that all errors from pipes of commands will be caught.
//  sts is set if there are errors.
//
static VOID ltxprint_execute_cmd ( TEXT *command,
                                    TEXT *errtext, TEXT *printer,STS &sts)
{

   ltx_debug ("ltxprint", "Command: '%s'\n",command);

    // It's an error if the command is too long, we will be putting the entire
    // line in parenthesis and redirecting errout to stdout plus running in the
    // background.
    if ( strlen(command) + strlen ("()2>&1 &") > MAX_ERRMSG_LEN  )
        {
        sts.error(STS_BAD_STS, "Command too long");
        return;
        }

    TEXT holdcmd[MAX_ERRMSG_LEN];
    sprintf (holdcmd, "(%s)2>&1 &",command);

    int result = system(holdcmd);

    if ( result )
    {
        char szError[1024];
        sts.error (STS_BAD_STS, "%s: %s\n", errtext, strerror_r(errno, szError, 1024));
    }
    else
        strcpy(CurrentPrinter, printer);

}

/*-h-  VOID ltxprint_text ( TEXT *printer, TEXT *file, STS &sts )
 *
 *      TEXT *printer   - name of printer to print to
 *      TEXT *file      - name of text file on disk to print
 *
 *  The file named is printed to the printer named.  This is done
 *  using the following command on Apollos:
 *     lpr -P<printer> file
 *  On Sun the command is:
 *     lp -d <printer> file
 *
 *  Any command that fails prevents the succeeding commands from executing.  sts should
 *  be checked on return, sts.msg() will return the error message.  If the printer
 *  configuration file contains an unknown option sts.ok() will return true but
 *  sts.msg() will be longer than length 0, and will hold a message detailing the
 *  non-fatal problem in the config file, which may be ignored by the caller.
 *
 */
VOID ltxprint_text ( TEXT *printer, TEXT *file, STS &sts )
{
//    LTXPRINT_CONFIG config;
    TEXT            errtext[MAX_FILE_NAME];
    TEXT            printcmd[MAX_FILE_NAME];

    sts.clear();

    // Set the config parameters by reading the printer config file.  We need to
    //call it before building the print command so we know the printer name.
    //ltxprint_read_printer_file ( &config, printer, sts );

    /* The following lines were removed by sgorin in 5.4. Due to this there is
     * now a situation in which some printing functions can print to Unix printers
     * that are not in /ltx/printers, and some cannot. This is not documented in
     * any customer docuement, and this note is added here only as a way to
     * remember what went on. Also see ltxprint_graphics below.
    if (!sts.ok())
        return;
     */

    TEXT local_printer[MAX_FILE_NAME];
    if( printer && printer[0] &&  strcmp( printer, "DefaultPrinter" ) == 0 )
       sprintf( local_printer, "%s", ltxprint_default_printer() );
    else sprintf( local_printer, "%s", printer );

#if defined(LINUX_TARGET)
    // The file is copied when being printed by including the -c switch, default
    // for lp is to link when possible.
    TEXT *opts = getenv(LTXPRINT_TEXT_ENV);
    if (opts && *opts)
       sprintf (printcmd, "/usr/bin/lp -d %s -o \"%s\" -c %s",
                local_printer, opts, file);
    else
       sprintf (printcmd, "/usr/bin/lp -d %s -c %s",
                local_printer, file);
#else
    // BSD always copies the file by default.
    sprintf (printcmd, "/bsd4.3/usr/ucb/lpr -P%s %s",
             local_printer,
             file);
#endif

    sprintf( errtext, "Error printing file %s to printer %s:\n", file, local_printer);
    ltxprint_execute_cmd ( printcmd, errtext, local_printer, sts);
}


/*-h-  char *ltxprint_default_printer(void)
 *
 *  Returns the name of the default printer.
 */
char *ltxprint_default_printer(void)
    {
    FILE *fp = NULL;
    static char reply[BUFSIZ] = "";
    char *temp1 = NULL;
    char cmd_ev_lpstat[] = "/ltx/customer/bin/ev_lpstat -d";
    char cmd_lpstat[] = "/usr/bin/lpstat -d";

    fp = popen (cmd_ev_lpstat, "r");
    if (fp == NULL) // Each os may be set differently. If ev_lpstat fails to open, open lpstat
      fp = popen (cmd_lpstat, "r");

    if (fp != NULL)
        {
        while (fgets (reply, sizeof (reply), fp) != NULL)
	    {
	    if ((temp1 = strstr(reply,"default destination")))
		{
		pclose (fp);
		temp1 += 21;
		temp1[strlen(temp1)-1]='\0';
		return( temp1);
		}
	    }
        pclose (fp);
        }
    return NULL;
    }


/*-h- int get_printer_names(char ***list,int (*compare) (const void *, const void *))
 *
 *  Fills up list with the  names of the valid printers, sorted by the compare
 *  function.
 *
 *  Note: it's the caller function's responsibility to free memories used by the array
 *  of pointers in *list and the memory used by *list itself - yux
 *
 */
//Note : it may be a bug in the WS6 compiler, but if a function has another function
//as argument, if the function is declared as extern "C", so does the definition.
extern "C"
{
int get_printer_names(char ***list, int (*compare) (const void *, const void *))
    {
    int count = 0;
    char cmd_ev_lpstat[] = "/ltx/customer/bin/ev_lpstat -v";
    char cmd_lpstat[] = "/usr/bin/lpstat -v";
    FILE *fp = NULL;
    char reply[BUFSIZ] = "";
    char *temp1 = NULL;
    char *temp2 = NULL;

    int init_guess = 20; //this is a random number
    char** local_list = (char **)malloc(init_guess * sizeof(char *));
    int alloced = init_guess; //record memory allocated

//     SPR 121630 - Ken - This command introduces a 40 second delay in starting
//     led and loading programs.  (10 sec * 4 calls).
//     fp = popen (cmd_ev_lpstat, "r"); // Each os could be set differently.  If ev_lpstat fails, open lp_stat
//     if (fp == NULL)
      fp = popen (cmd_lpstat, "r");

    //first get the size
    if (fp != NULL)
        {
        while (fgets (reply, sizeof (reply), fp) != NULL)
	    {
	    if ((temp1 = strstr(reply,"system for"))
                || (temp1 = strstr(reply,"device for")))
		{
                //note this hard coded number(11) depends on the operating system, if the
                //message for 'lpstat -v' changes in future OS, the number needs to be correct
		temp1 += 11;
		temp2 = strtok(temp1,":");
		if (temp2 && *temp2)
		    {
                    if (count == alloced)
                        {
                        local_list = (char **)realloc(local_list, (alloced + init_guess) * sizeof(char *));
                        alloced += init_guess;
                        }
                    local_list[count] = strdup(temp2);
		    ++count;
		    }
		}
	    }
        pclose (fp);
        }

    if (count == 0)
        {
        free(local_list);
        *list = NULL;
        return 0;
        }

    //claim unused memory
    if (count < alloced)
        local_list = (char **)realloc(local_list, count * sizeof(char *));

    //sort items
    if (compare)
        qsort(local_list, count, sizeof(char *), (CompareType)compare);

    *list = local_list;
    return count;

    }
} //end extern "C"


/*-h-  int ltxprint_printer_list(void (*new_entry)(char *printer), int *default_printer_pos)
 *
 *  Reads the /ltx/printers directory (macro LTX_PRINTERS) and builds a
 *  list of all potentially valid config files.
 */
int ltxprint_printer_list(void (*new_entry)(char *printer),
                          int *default_printer_pos)
    {
    char** list = NULL;

    int count = get_printer_names(&list,ascii_qsort);

    if (count <= 0)
        return 0;

    char *default_p = ltxprint_default_printer();

    *default_printer_pos = 1;
    for (int i = 0; i < count; ++i)
        {
        new_entry(list[i]);
        if (default_p && !strcmp(default_p, list[i]))
            *default_printer_pos = i + 1;
        }

    for (int j = 0; j < count; j++)
        free (list[j]);
    free(list);

    return count;
    }



/*-h-  int ltxprint_printers(char*** printer, int *default_printer_pos)
 *
 *  Builds an alphabetically sorted list of printers
 *  and returns the list position of the default printer. The first list
 *  position is 1.
 */
int ltxprint_printers(char*** printers, int* default_printer_pos)
    {
    char** list = NULL;
    char *default_p = NULL;
    *printers = NULL;
    if (default_printer_pos)
        *default_printer_pos = 1;

    int count = get_printer_names(&list, ascii_qsort);

    if (count <= 0)
        return 0;

    *printers = list;

    if (default_printer_pos)
        {
        default_p = ltxprint_default_printer();
        if (default_p)
            {
            for (int i = 0; i < count; ++i)
                if (!strcmp(default_p, list[i]))
                    {
                    *default_printer_pos = ++i;
                    break;
                    }
            }
        }

    return count;
    }
