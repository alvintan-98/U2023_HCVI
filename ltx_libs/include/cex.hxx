/* cex.hxx    --  include file containing definitions for the LTX 
 *                      Command EXecutor 'CEX'
 *
 *          Copyright @ 1990-1991 LTX Corporation.
 *                   All rights reserved.
 */
/*  Revision History
 *
 *  01-06-05    vodov   Modified CexStateNotification to accomodate new looping 
 *                      mechanism, SPR12196
 *  97-01-29    sherryl Added exit_status.
 *  96-10-16    sherryl Added debug_msg.
 *  95-03-30    jfs     Added timeout field to CEX_ENV.
 *  14-mar-95   sherryl Changed to use default_sim_name() to get simulator name.
 *  15-feb-95   sherryl Added Env.do_connect so can run "ltxenv" without connecting.
 *  10-Feb-94	wendy	removed <backslash><quote> from fprintf causing 
 *                      problems with SUN g++ compiler.
 *  12-jun-93   sherryl Added print() method, syntax_check, help, internal_help members.
 *                      Deleted verbose, force, msgs and pad
 *  07-25-91    jfs     Added msgs flag.
 *  12-18-90    jfs     Original coding.
 */

#ifndef     CEX_H
#define     CEX_H

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <sys/param.h>
#include "include/util.h"
#include "include/head_util.h"

#include <sys/types.h>
#include <stdlib.h>
#include <string>
//#include "evxa/ProgramControl.hxx"
//#include "evxa/StateNotification.hxx"

//class CexStateNotification;

const int TESTER_MAX_NAME_LEN = 200; /* 200 is arbitrary but should be sufficient */

//extern TestheadConnection *testHeadConnection;
//extern ProgramControl *programControl;
//extern CexStateNotification *stateNotify;
//extern int sock_id;
//extern BOOL program_running;
//extern void ltx_init_global_paths();
//BOOL in_resetting = False;


// //Inherited class to redefine the virtual methods; used to put a wait on do_start()
// class CexStateNotification : public StateNotification
//     {

// public:

//       //Constructor
//       CexStateNotification (const TestheadConnection &thc):StateNotification(thc){};
      
//       void programChange(const EVX_PROGRAM_STATE state, const char* text_msg);  
      
//       void programRunDone(const int array_size, int site[], int dnum[], int sw_bin[],
// 			  int hw_bin[], int pass[], unsigned int dsp_status);
      
//       //Following are the redefined virtual methods. Processes will be
//       //automatically registered for the notifications corresponding to the
//       //redefined virtual methods.
//       //Notifications corresponding to the virtual methods not redefined in
//       //sub-class will be automatically turned off.
//       //In this test program they just print the received data
  
//       void restartTester();
// };


class CEX_ENV
    {
    public:
        INT   port;                     	/* socket port number for tester*/
        INT   sock;                     	/* local socket id              */
        INT   timeout;                  	/* seconds to use for IPC timeout */
        const char *hostname;                 	/* TCP hostname for tester's NIC*/
        TEXT  ltx_tester[TESTER_MAX_NAME_LEN];	/* LTX tester name            */
        HEAD_SET_TYPE head;             	/* which head(s) of tester      */
        TBOOL syntax_check;             	/* if YES syntax checked, command not executed */
        TBOOL debug;                    	/* master debug output switch   */
        TBOOL debug_msg;                	/* dsp message debug output switch   */
        TBOOL help;                     	/* if YES help printed, command not executed */
        TBOOL full_help;                	/* if YES full help printed, command not executed */
        TBOOL internal_help;            	/* if YES internal help printed, command not executed */
        TBOOL wait;                     	/* wait for command completion  */
        TBOOL do_connect;               	/* if YES must connect to tester before proceeding */
        TBOOL exit_status;              	/* if YES CEX will exit with actual tester errno */
        std::string tpraFile; // tpra file

        CEX_ENV (void)
            {
            debug           = NO;
            debug_msg       = NO;
            head            = Head_Set_Of(1);
            hostname        = "";
            port            = 0;
            sock            = 0;
            timeout         = 20;
            syntax_check    = NO;
            help            = NO;
            full_help       = NO;
            internal_help   = NO;
            wait            = YES;
            do_connect      = YES;
            exit_status     = NO;
            strncpy ( ltx_tester, default_sim_name(),TESTER_MAX_NAME_LEN);
            }

        ~CEX_ENV (void) 
            {
            if (debug) printf ("CEX_ENV Destructor.\n");
            }

        VOID print ( FILE *stream )
            {
            TEXT toutbuf[64];
            fprintf ( stream, "Debug is %s.\n", debug? "Yes":"No");
            fprintf ( stream, "Debug dsp messages is %s.\n", debug_msg ? "Yes":"No");
            fprintf ( stream, "Head is %d.\n", head);
            fprintf ( stream, "Hostname is '%s'\n", hostname);
            fprintf ( stream, "Port is %d.\n", port);
            fprintf ( stream, "Sock is %d.\n", sock);
            if (timeout > 0)
                sprintf (toutbuf, "%d Sec.", timeout);
            else
                sprintf (toutbuf, "disabled.");
            fprintf ( stream, "IPC timeout is %s\n", toutbuf);
            fprintf ( stream, "Tester is '%s'\n", ltx_tester);
            fprintf ( stream, "Test syntax only is %s.\n", syntax_check? "Yes":"No");
            fprintf ( stream, "Print help is %s.\n", help? "Yes":"No");
            fprintf ( stream, "Print full_help is %s.\n", full_help? "Yes":"No");
            fprintf ( stream, "Print internal help is %s.\n", internal_help? "Yes":"No");
            fprintf ( stream, "Wait is %s.\n", wait? "Yes":"No");
            fprintf ( stream, "Will Connect to Tester: %s.\n", do_connect ? "Yes":"No");
            fprintf ( stream, "Will exit with actual tester errno: %s.\n", exit_status ? "Yes":"No");
            fprintf ( stream, "TPRA is '%s'\n", tpraFile.c_str());
            return;
            }
    };
                                       
#endif   /* CEX_H */
