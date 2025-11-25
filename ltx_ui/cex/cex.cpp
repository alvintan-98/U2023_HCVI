/* cex.cxx   -   source for LTX Command Executor program
 *
 *              Copyright @ 1990-1997 LTX Corporation
 *              All rights reserved.
 */
/*  Revision History
 *
 * 2002-02-01   daj     LTXun19534 - Added checkenv() to catch TESTER
 *                      mismatches.
 *  01-06-04    vodov   SPR 12196 - redesign looping to use StateNotification
 *  98-03-09    pal     Started to port to Evxa api.  Ported Connect/disconnect,
 * load/unload. 97-01-29    sherryl Added Env.exit_status handling. 96-10-20
 * sherryl SPR 4422 - added -dm switch to turn on ipc message debug output
 *  96-04-09    sherryl SPR 4422 - converted to use tester_access library
 *  96-02-23    sherryl SPR 7624 - modified main() to invoke cmdf -prompt "cex>
 * " if no arguments given and no help requested. 95-03-30    jfs     Added use
 * of new IPC timeouts to prevent cex from locking up if tester fails to
 * respond. 14-mar-95   sherryl Changed to use default_sim_name() to get
 * simulator name. 15-feb-95   sherryl Added Env.do_connect so can run "ltxenv"
 * without connecting. 13-dec-94   sherryl Changed error message when requested
 * tester not available. 31-aug-94   sherryl Changed return type of main from
 * VOID to INT. 24-mar-94   sherryl Changed to new method of socket connection
 *                      Added scanning of entire line to see if help switch
 * present. 02-feb-94   sherryl Removed mbx and made pure 5.0.  Changed
 * gethostname to lookuphostname. 27-sep-93   sherryl Brought to 5.0 from 4.5
 * and modified to use sockets exclusively. 27-sep-93   sherryl Changed name of
 * "rtn" to always be "cex". 27-sep-93   sherryl Changed handling of
 * mailboxes/sockets. 28-may-93   sherryl Massive changes occurred.  cexm.c and
 * cex.c merged into this one file. Environment variables changed. 27-Mar-92
 * sherryl Now use Unix routine getenv instead of homemade routine. 07-25-91 jfs
 * Added normal output of LTX error messages, with error codes only if "-nmsg"
 * argument or Environment Variable CEXMSGS=No is specified. 05-28-91    jfs
 * Added -f (force) argument pursuant to spr 1177. 01-23-91    jfs     Original
 * Coding, copied from cex.c and changed to use mbx_ipc objects.
 */

#include "include/cex.hxx"

#include <errno.h>
#include <pwd.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>

// #include <libc.h>
// #include <osfcn.h>

#include "include/cex_sts.h"
#include "include/tkn.h"

#include "include/cex_routines.hxx"
//#include "mtplib/mtp_client.hxx"
//#include "evxa/StateNotification.hxx"
#include <iostream>

// Global variables
// TestheadConnection*   testHeadConnection = 0;
// ProgramControl*       programControl     = 0;
// CexStateNotification* stateNotify        = 0;
// int                   sock_id;

#include "StateCallback.h"
#include "uxi/UxiManager.h"
LTXC::Uxi::UxiManager *uxiManager = nullptr;
std::shared_ptr<StateCallbackImpl> stateCallback =
    std::make_shared<StateCallbackImpl>();

// Holds the name of the current routine, for use with cexerr()
// defined in include/cex_routines.hxx
extern TEXT rtn[];

/* prototypes */
VOID getargs(INT *argc, TEXT ***argvp);
VOID setenv();

/*  The global environment for CEX, and the interprocess communication message
 *  used by all commands.
 */
CEX_ENV Env;
// TESTER_ID tid;
// LTX_STAT status;

// the purpose of this check is to make sure we are not trying to connect
// to an older release tester that does not talk with this process because of
// communication data format change (e.g. R12 optool can not talk to R11 nicif),
// We do the check by looking for any old process model only tester processes
// associated with this tester, this include: tcif/tc/pifcomm/Ev_exec.

// basically copied over from optool/testhead.cxx

// #define OS_KEY "LTX ENVISION SOFTWARE" //the keyword to detect OS line in log
//
// void check_init_version_mismatch()
// {
//     const char* reggrep = "/bin/grep";
// #ifdef LINUX_TARGET
//     const char* awk     = "/bin/awk";
//     const char* xpggrep = "/bin/grep";
// #else
//     const char* awk     = "/usr/bin/awk";
//     const char* xpggrep = "/usr/xpg4/bin/grep";
// #endif
//     const char* ps       = "/bin/ps";
//     const char* pattern  = "-e tcif -e pifcomm -e Ev_exec";
//     char        cmd[256] = "";
//     sprintf(cmd, "%s -eo \"args\" | %s %s | %s '{ print $1; }' |%s -v grep |
//     %s %s",
//             ps,
//             reggrep, Env.ltx_tester,
//             awk,
//             reggrep,
//             xpggrep, pattern);

//     FILE* fp = popen((const char*)cmd, "r");
//     if (!fp) //shouldn't happen
//         return;

//     char results[256] = ""; //choose random size to read
//     fgets(results, 256, fp);
//     if (*results) //has stuff, we don't even need to read it out
//     {
//         pclose(fp);
//         //now read the tester nicmond log file for tester OS
//         char        tester_os[100]        = "Unknown_OS";
//         char        nicmond_log[PATH_MAX] = "";
//         const char* ltxHome               = getenv("LTXHOME");
//         if (!ltxHome)
//             ltxHome = getenv("LTX");
//         if (!ltxHome)
//             ltxHome = "/ltx";
//         snprintf(nicmond_log, PATH_MAX, "%s/testers/%s/log/nicmond.log",
//         ltxHome, Env.ltx_tester); fp = fopen(nicmond_log, "r"); if (!fp)
//             strcpy(nicmond_log, "Unknown OS");
//         else
//         {
//             char line[256] = "";
//             while (fgets(line, 256, fp))
//             {
//                 line[strlen(line) - 1] = '\0'; //change newline to null
//                 terminate if (strstr(line, OS_KEY))
//                 {
//                     char* l;
//                     strtok_r(line, ":", &l);               //get the keyword
//                     char* os = strtok_r(NULL, " \t:", &l); //get the OS
//                     if (os)
//                         strcpy(tester_os, os);
//                     else
//                         strcpy(tester_os, "Unknown_OS");
//                     break;
//                 }
//             }
//             fclose(fp);
//         }

//         fprintf(stderr, "\nError: you are using '%s', which is not
//         functionally compatible with the OS\n"
//                         "the tester is currently running (%s). Please restart
//                         the tester first.\n\n",
//                 EVXA::getRevision(1), tester_os);
//         exit(1);
//     }
//     else //just close
//         pclose(fp);
// }

/*-h- INT main (INT argc, TEXT **argv, TEXT **envp)
 *  The main entry point uses both argument vector and environment vector
 *  (to know how to establish tester context).
 */
INT main(INT argc, TEXT **argv, TEXT **envp) {
  // Save the program name because getargs shifts the argument vector

  /*  set up the internal CEX global variables, using shell environment
   * variables first, then arguments, letting arguments override shell
   * environment variables.
   */
  setenv();
  getargs(&argc, &argv);

  // If there are no arguments left and help requested, give help and exit.
  if (argc == 0) {
    // If the user requested any kind of help give it before exiting
    if (Env.help || Env.internal_help) {
      // do_help expects the proper program name to be stored in the global var.
      // rtn
      strcpy(rtn, "cex");
      do_help(YES, Env.help, Env.internal_help);
      exit(0);
    }
  }

  // If we got here and Env.help is YES the user wants full help on whatever
  // command was issued.  Set Env.full_help to YES.
  if (Env.help) {
    Env.full_help = YES;
  }

  // Only connect to the tester if help is NOT requested.  When help is
  // requested we never need the tester connection.

  strcpy(rtn, "tcp/ip");

  // If they've requested debug output, tell the tester access library to
  // do debug output too.
  // TA_FLAG debug_flags = TA_DBG_INFO_NONE;
  // if (Env.debug)
  //    debug_flags = TA_DBG_INFO_ALL ^ TA_DBG_INFO_IPC_MSGS;
  // if (Env.debug_msg)
  //    debug_flags |= TA_DBG_INFO_IPC_MSGS;
  // if (debug_flags != TA_DBG_INFO_NONE)
  //    {
  // ta_set_debug_output(debug_flags, &status);
  //  	ta_set_debug_output(debug_flags, testHeadCxn.getStatus());
  //    if ( testHeadCxn.getStatus != TA_OK )
  //        {
  // Only print the warning and continue.
  //        fprintf(stderr, "CEX warning: %s\n", ta_sts_buf);
  //        }
  //    }

  uxiManager = new LTXC::Uxi::UxiManager(Env.ltx_tester);
  uxiManager->setStateCallback(stateCallback);

  // if (Env.do_connect)
  // {
  //     check_init_version_mismatch(); //check if it's OK to connect
  //     testHeadConnection     = new TestheadConnection(Env.ltx_tester,
  //     Env.head, Env.timeout); EVXAStatus evxa_status =
  //     testHeadConnection->getStatus(); if (evxa_status != EVXA::OK)
  //     {
  //         fprintf(stderr, "Can't connect to tester: %s\n",
  //         testHeadConnection->getStatusBuffer()); delete testHeadConnection;
  //         // I put this change to get more status back when calling cex from
  //         // restart_tester when cex can't connect to the tester.
  //         // 2004-07-27 jhj (for spr 89541)
  //         switch (evxa_status)
  //         {
  //         case EVXA::NOT_EXIST: exit(1);
  //         case EVXA::CONNECTION_TIMEDOUT: exit((int)EVXA::NO_NICIF);
  //         default: exit((int)evxa_status);
  //         }
  //     }
  //     else
  //     {
  //         //check if user mismatch, if so, issue warning message but continue
  //         TEXT        service_file[PATH_MAX] = "";
  //         const char* ltxHome                = getenv("LTXHOME");
  //         if (!ltxHome)
  //             ltxHome = getenv("LTX");
  //         if (!ltxHome)
  //             ltxHome = "/ltx";
  //         snprintf(service_file, PATH_MAX, "%s/testers/%s/ports/%s", ltxHome,
  //         Env.ltx_tester, get_service_name(eDspif));
  //         //dummy_sock.get_service_filename(service_file, testerName,
  //         eDspif); //this is a private func struct stat sfstat; stat((const
  //         char*)service_file, &sfstat); if (sfstat.st_uid != getuid()) //not
  //         the same user
  //         {
  //             char           buf_passw[1024];
  //             int            rc;
  //             struct passwd  password;
  //             struct passwd* upass;
  //              rc = getpwuid_r(sfstat.st_uid, &password, buf_passw, 1024,
  //              &upass); if (upass == NULL)
  //              {
  //                 if (rc != 0)
  //                     errno = rc;
  //             }
  //             fprintf(stderr, "Warning: you are now connected to tester '%s'
  //             that is started by a different user '%s'.\n"
  //                             "You will not be able to load test program
  //                             without restart tester.\n",
  //                     Env.ltx_tester, (upass && upass->pw_name) ?
  //                     upass->pw_name : "unknown");
  //         }
  //     }
  //     programControl = new ProgramControl(*testHeadConnection);
  //     if (programControl->getStatus() != EVXA::OK)
  //     {
  //         fprintf(stderr, "Error in ProgramControl constructor: %s\n",
  //         testHeadConnection->getStatusBuffer()); delete programControl;
  //         exit(1);
  //     }

  //     stateNotify = new CexStateNotification(*testHeadConnection);
  //     if (stateNotify->getStatus() != EVXA::OK)
  //     {
  //         fprintf(stderr, "Error in CexStateNotification constructor: %s\n",
  //         stateNotify->getStatusBuffer()); delete stateNotify; exit(1);
  //     }

  //     sock_id = stateNotify->getSocketId();
  // }
  // else
  // {
  static char ltx_tester_env[256];
  sprintf(ltx_tester_env, "LTX_TESTER=%s", Env.ltx_tester);
  putenv(ltx_tester_env);
  // }

  /*  Command is in remainder of arg vector.  Build it into one string to be
   * parsed by process_cmd and the routines that it calls.  Each argument is
   * quoted.
   */
  TEXT command_line[MAXLINELEN];
  command_line[0] = '\0';

  // If no arguments invoke with the default cmdf prompt.
  if (argc == 0)
    strcpy(command_line, "cmdf -prompt \"cex> \"");
  else {

    for (INT i = 0; i < argc; i++) {
      if ((strlen(command_line) + strlen(argv[i])) >= MAXLINELEN - 1) {
        const char *errbuf =
            "Command line arguments exceed MAXLINELEN characters";
        cexerr(CEX_TOO_MANY_ARGS, errbuf);
      }
      // If the argument has white space in it that means that it was quoted
      // on the command line.  The shell does not pass us the quotes so add
      // them back in.
      if (strpbrk(argv[i], " \t")) {
        strcat(command_line, "\"");
        strcat(command_line, argv[i]);
        strcat(command_line, "\"");
      } else
        strcat(command_line, argv[i]);

      if ((i + 1) < argc) {
        strcat(command_line, " ");
      }
    }
  }

  process_cmd(command_line, envp);

  // if (Env.do_connect)
  // {
  //     //need to delete state notification first, since the destructor
  //     //uses the testHeadConnection socket - shah
  //     if (stateNotify)
  //     {
  //         delete stateNotify;
  //         stateNotify = 0;
  //     }
  //     else
  //     {
  //         fprintf(stderr, "Error, stateNotify object not found.\n");
  //         exit(1);
  //     }

  //     if (testHeadConnection)
  //     {
  //         delete testHeadConnection;
  //         testHeadConnection = 0;
  //     }
  //     else
  //     {
  //         fprintf(stderr, "Error, Connection object not found.\n");
  //         exit(1);
  //     }

  //     if (programControl)
  //     {
  //         delete programControl;
  //         programControl = 0;
  //     }
  //     else
  //     {
  //         fprintf(stderr, "Error, Program object not found.\n");
  //         exit(1);
  //     }
  // }

  exit(0);
}

/*-h- VOID setenv ()
 *
 *  Get any CEX specific environment variables.
 */
VOID setenv() {
  extern CEX_ENV Env;

  TEXT *p;
  INT h;

  if (getenv("LTX_CEX_DEBUG"))
    Env.debug = YES;
  else
    Env.debug = NO;

  if (getenv("LTX_CEX_DEBUG_MSG"))
    Env.debug_msg = YES;
  else
    Env.debug_msg = NO;

  if (getenv("LTX_CEX_EXIT_STATUS"))
    Env.exit_status = YES;
  else
    Env.exit_status = NO;

  if (getenv("LTX_CEX_VERSION")) {
    // set the tokenizing line since do_version parses it.
    tkn_set_line("");
    do_version();
  }

  p = getenv("LTX_CEX_HELP_DIR");
#if NEVER
  if (p)
    strcpy(Env.help_directory, p);
#endif
  p = getenv("LTX_TESTER");
  if (p)
    strncpy(Env.ltx_tester, p, TESTER_MAX_NAME_LEN);

  p = getenv("HEAD");
  if (p) {
    h = atoi(p);
    if (h == 0) {
      if (Env.debug)
        printf("Warning: Illegal head (%s) set to 1\n", p);
    } else
      Env.head = Head_Set_Of(h);
  }

  // commands do not actually execute if this is set, see comments for
  // -syntax_check in the getargs routine above
  if (getenv("LTX_CEX_SYNTAX_CHECK")) {
    Env.syntax_check = YES;
    // ta_set_syntax_check(YES);
  }

  // See if the timeout variable is set for the IPC
  if ((p = getenv("LTX_CEX_TIMEOUT"))) {
    INT t = atoi(p);
    if (t > 0)
      Env.timeout = t;
    if (Env.debug)
      printf("IPC timeout is %d\n", Env.timeout);
  }
}

/*-h- VOID getargs (INT *argc, TEXT ***argvp)
 *
 *    getargs parses the argument vector until it finds -c. In so doing, it may
 *    override environment generated flags for tester, head and debug.
 *    It reduces the argument vector and argc by the initial scanned
 *    arguments.
 *
 *    WATCH OUT!
 *    The code is written so that the user may type in any number of
 *    characters so that the option name is unambigous.
 *    For instance -t, -te, -tes ... -tester are all recognized as the -tester
 * option. If options have the same first letter they need to be handled
 * specially. See handling of "-help" and "-head" below for an example.
 */
VOID getargs(INT *argc, TEXT ***argvp) {
  TEXT **argv;
  INT argix;
  INT arglen;

  strcpy(rtn, "CEX arguments");
  argv = *argvp;
  for (argix = 1; argix < *argc; argix++) {
    // ensure that the argument is in a legal form
    check_arg(argv[argix]);

    // The argument length is the key to matching partial argument strings
    arglen = strlen(argv[argix]);

    // check for ambiguity problems. DO NOT USE check_ambiguous on
    // -t arguments, since that would fail on -t, with the addition
    // of the -timeout switch (jfs 95-03-30).
    check_ambiguous(argv[argix], "-he", "-head", "-help", NULL);

    // The test for the tester argument must remain the first test of
    // any -t?* arguments to preserve the "-t" option for historical
    // reasons.

    if ((!strcmp(argv[argix], "-t") ||
         !strncmp(argv[argix], "-tester", arglen))) {
      if (++argix >= *argc) {
        cexerr(CEX_OPTION_ERROR,
               "-tester option found but tester name missing.\n");
      }
      strcpy(Env.ltx_tester, argv[argix]);
    } else if (!strcmp(argv[argix], "-tpra")) {
      cexerr(CEX_OPTION_ERROR, "-tpra option is deprecated.");
      // if (++argix >= *argc)
      //     cexerr(CEX_OPTION_ERROR, "-tpra option found but file name
      //     missing.\n");
      // Env.tpraFile = argv[argix];
    }
    // Process any timeout option
    else if (!strncmp(argv[argix], "-timeout", arglen)) {
      if (++argix >= *argc) {
        cexerr(CEX_OPTION_ERROR, "-timeout option found but value missing.\n");
      }
      Env.timeout = atoi(argv[argix]);
    }

    // Note that for head we accept -hd as well as this is very well know in LTX
    // software
    else if (!strcmp(argv[argix], "-hd") ||
             !strncmp(argv[argix], "-head", arglen)) {
      if (++argix >= *argc) {
        cexerr(CEX_OPTION_ERROR,
               "-head option found but head number missing.\n");
      }
      Env.head = atoi(argv[argix]);
    }
    // Note that for head we accept -? as well as this is very well know in LTX
    // software
    else if (!strncmp(argv[argix], "-help", arglen) ||
             !strcmp(argv[argix], "-?")) {
      // The help option causes active commands to print syntax and then
      // exit before executing.  commands may or may not execute,
      // Remember - when help is YES active commands DO NOT EXECUTE!
      Env.help = YES;
    } else if (!strncmp(argv[argix], "-internal_help", arglen)) {
      Env.internal_help = YES;
    } else if (!strncmp(argv[argix], "-debug", arglen)) {
      Env.debug = YES;
    } else if (!strcmp(argv[argix], "-dm")) {
      Env.debug_msg = YES;
    } else if (!strncmp(argv[argix], "-exit_status", arglen)) {
      Env.exit_status = YES;
    } else if (!strncmp(argv[argix], "-version", arglen)) {
      // set the tokenizing line since do_version parses it.
      tkn_set_line("");
      do_version();
    } else if (!strncmp(argv[argix], "-syntax_check", arglen)) {
      // The syntax_check option causes commands to check syntax and then
      // exit before executing.  Only the "ltxenv" command actually executes,
      // otherwise users would have no way of seeing the LTX environment
      // variables. If the environment variable LTX_CEX_SYNTAX_CHECK exists
      // it is identical to specifying -syntax_check.
      Env.syntax_check = YES;
      // ta_set_syntax_check(YES);
    }
    // The -c preceeds the command. Update the argv pointer and argument
    // counter and return.
    else if (!strncmp(argv[argix], "-command", arglen)) {
      // check the rest of the line for the -help/-? switch so we know whether
      // or not we really need to connect to a tester when we return to main.
      for (COUNT i = argix + 1; i < *argc; i++) {
        arglen = strlen(argv[i]);
        if (!strncmp(argv[i], "-help", arglen) || !strcmp(argv[i], "-?")) {
          // The help option causes active commands to print syntax and then
          // exit before executing.
          // Remember - when help is YES active commands DO NOT EXECUTE!
          Env.help = YES;
          Env.do_connect = NO;
        }
        // Check if the command requires a tester connection.
        // Some do not and should not if it's not required.
        else if (!strcmp(argv[i], "ltxenv") ||
                 !strcmp(argv[i], "program_state") ||
                 !strcmp(argv[i], "process_status") ||
                 !strcmp(argv[i], "processes_hung") ||
                 !strcmp(argv[i], "tester_health_dump") ||
                 !strcmp(argv[i], "tester_state") ||
                 !strcmp(argv[i], "total_crashes")) {
          Env.do_connect = NO;
        }
        // need to support the case where tester name is given after the -c
        // argument - yux 09/03/2003
        else if (strcmp(argv[i], "-t") == 0 ||
                 strncmp(argv[i], "-tester", arglen) == 0) {
          if (++i >= *argc) {
            cexerr(CEX_OPTION_ERROR,
                   "-tester option found but tester name missing.\n");
          }
          strcpy(Env.ltx_tester, argv[i]);
          // adjust the arguments
          *argc -= 2; // pass the "-t <tester" two arguments
          for (int j = i - 1; j < *argc; j++)
            argv[j] = argv[j + 2]; // shift the arguments up
        }
      }
      // If debugging is on print out the environment
      if (Env.debug) {
        Env.print(stderr);
      }
      *argvp = &argv[++argix]; /* update argv */
      *argc -= (argix);        /* update argc */
      return;
    }

    else {
      cexerr(CEX_OPTION_ERROR, "Bad argument to %s \"%s\"\n", argv[0],
             argv[argix]);
    }
  }

  // If we get here it means that we ran out of arguments before we got a
  // -command argument.  This will happen only when the command is invoked to
  // get help as:
  //        cex -help
  // Just update the argvp/argc and parameters to we won't try to reparse the
  // arguments by calling process_cmds.
  *argvp = &argv[argix]; /* update argv */
  *argc -= (argix);      /* update argc */
  return;
}
