/*  ltxio_cmds.cxx      -     source for ltxio command processor
 *
 *              Copyright 1996, LTX Corporation, Westwood, MA (unpublished).
 *                          All rights reserved.
 *	
 */
/*  Revision History
 *
 *  98-01-26    jrm     Streams Reconciliation Subtask.
 *  96-10-19    alam    Changed file name from .c to .cxx to work properly with tester access library
 *  96-01-02    jfs     Added command to set/clear ignore_other_input flag of Env for
 *                          spr 7960.
 *  95-03-01    alam    Removed Env.kpid from print_env_info (), since now using EXEC class
 *                      Added break at the end of LTXIO_ALL block
 *  95-02-22    alam    Merged in enhancement made by jfs in sr4.8 (LTXIO_ALL)
 *  92-10-14    jfs     Removed "head" command without "ltx:" prefix, per spr3317
 *  92-06-05    sherryl Modified not to pass envp around now that Unix getenv is 
 *                          used in ltxio.c.
 *  92-03-06    jfs     Added printing of header strings.
 *  11-11-91  Wendy     ANSI task force
 *  04-16-91    REC     Removed "shell" command from parser.
 *  04-12-91    REC     fixed parser to recognize newline and carriage return
 *                      characters as separators
 *  02-22-91    jfs     Allow the "head" command without the "ltx:" prefix
 *  02-19-91    jfs     Implemented shell, connect and head commands.
 *  02-12-91    REC     Created
 *
 */

#include <stdio.h>
#include <string.h> 
#include <fcntl.h>
#include <stdlib.h>

#include "ltxio.hxx"

#define LTXIO_QUIT              1
#define LTXIO_HEAD              2
#define LTXIO_SHELL             3
#define LTXIO_SYSHDR            4
#define LTXIO_STDOUT            5    
#define LTXIO_OCSOUT            6
#define LTXIO_CONNECT           7
#define LTXIO_HEADERS           8 
#define LTXIO_NO                9
#define LTXIO_STRING           10
#define LTXIO_SWITCH           11 
#define LTXIO_EOL              12
#define LTXIO_EOC              13
#define LTXIO_DEBUG            14
#define LTXIO_ON               15
#define LTXIO_OFF              16
#define LTXIO_ENV              17     
#define LTXIO_PREFIX           18
#define LTXIO_FILE             19
#define LTXIO_IO               20
#define LTXIO_ALL              21
#define LTXIO_STREAMS          22
#define LTXIO_IGNORE           23
#define LTXIO_BOOTUP           24//new
#define LTXIO_DLIST            25//new
#define LTXIO_STDERR           26//new
							   
 DEF_TAB ltxiokeys[] =
    {                             
    {"\001q",           LTXIO_QUIT},
    {"\002-f",          LTXIO_FILE},
    {"\002io",          LTXIO_IO},
    {"\002on",          LTXIO_ON},
    {"\003all",         LTXIO_ALL},
    {"\003env",         LTXIO_ENV},
    {"\003off",         LTXIO_OFF},
    {"\004exit",        LTXIO_QUIT}, 
    {"\004head",        LTXIO_HEAD},
    {"\004ltx:",        LTXIO_PREFIX},
    {"\004quit",        LTXIO_QUIT}, 
    {"\005debug",       LTXIO_DEBUG},
    {"\005shell",       LTXIO_SHELL},
    {"\005dlist",       LTXIO_DLIST},//new
    {"\006bootup",      LTXIO_BOOTUP},//new
    {"\006ignore",      LTXIO_IGNORE},
    {"\006ocsout",      LTXIO_OCSOUT},
    {"\006stderr",      LTXIO_STDERR},//new
    {"\006stdout",      LTXIO_STDOUT},
    {"\006syshdr",      LTXIO_SYSHDR},
    {"\007connect",     LTXIO_CONNECT},
    {"\007headers",     LTXIO_HEADERS},
    {"\007streams",     LTXIO_STREAMS},
    }; 


 INT ltxiokeycnt = {sizeof (ltxiokeys) / sizeof (DEF_TAB)};
 
LTXIOTOKEN     tok = {0, 0};


/********************************************************************************
 *        LTXIO COMMAND PROCESSOR                                               *
 *******************************************************************************/

/*-h-   BOOL    ltxio_cmds(buf)
 *         TEXT            buf[];
 *
 *      This routine gets and dispatches ltxio commands.  If the string passed
 *      in is not for it, it returns NO, else YES.
 *
 *    NOTE:
 *        96-01-02  jfs  SPR 7960. Added "Ignore on/off" commmands.
 */
                                                       
BOOL    ltxio_cmds(TEXT buf[])
    {                          
    TEXT                    cbuf[1025];
    LTXIO_TOKEN             ltok;
    BOOL                    cmdErr;
    strcpy(cbuf,buf);
     
/*  Get first token on command line and see if it is the command prefix 
 *  OR the command "head".
 *  Removed "naked" head command again, per spr3317 (jfs 10/14/92)
 */   
    cmdErr = NO;
    ltok =  ltxio_token(cbuf);
    if (tok.type == LTXIO_PREFIX)
        {
       /* examine command token and if legal, dispatch it, if illegal, print error message */
        while (!cmdErr && (ltxio_token(NULL) != LTXIO_EOL))
            {
            switch(tok.type)
                {
                case LTXIO_ENV:
                    print_env_info ();
                    break;
    
                case LTXIO_QUIT:
                    quit();
                    break;
    
                case LTXIO_CONNECT:
                    parse_connect();
                    break;
    
                case LTXIO_HEAD:  
                    parse_head();
                    break;

                case LTXIO_BOOTUP:
                    parse_bootup();//new
                    break;
                    
                case LTXIO_STDERR:
                    parse_stderr();//new
                    break;
    
                case LTXIO_STDOUT:
                    parse_stdout();
                    break;
    
               case LTXIO_STREAMS:
                    parse_streams();
                    break;
    
                case LTXIO_HEADERS:
                    parse_headers();
                    return (YES);  /* commands after 'headers' on line ignored */
                    
                case LTXIO_ALL:
                    if ((ltok = ltxio_token (NULL)) != LTXIO_IO)
                      {
                        printf ("Unexpected ");
                        if (ltok == LTXIO_NO)
                          printf ("number \"%d\"\n", (int)tok.val.l);
                        else
                          printf ("token  \"%s\"\n", tok.val.t);
                        cmdErr = YES;
                        break;
                      }
                    switch (ltok = ltxio_token (NULL))
                      {
                      case LTXIO_EOL:
                      case LTXIO_ON:
                        Env.all_io = YES;
                        break;
                      case LTXIO_OFF:
                        Env.all_io = NO;
                        break;
                      default:
                        printf ("Unexpected ");
                        if (ltok == LTXIO_NO)
                          printf ("number \"%d\"\n", (int)tok.val.l);
                        else
                          printf ("token  \"%s\"\n", tok.val.t);
                        cmdErr = YES;
                        break;
                      }
                    break;
                    
                case LTXIO_DEBUG:
                    switch (ltok = ltxio_token(NULL))
                      {
                      case LTXIO_EOL:
                      case LTXIO_ON:
                        Env.debug = YES;
                        break;
                      case LTXIO_OFF:
                        Env.debug = NO;
                        break;
                      default:
                        if (ltok == LTXIO_NO)
                          printf ("Unexpected number \"%d\"\n", (int)tok.val.l);
                        else
                          printf ("Unknown token \"%s\"\n", tok.val.t);
                        printf ("  Use ltx: debug [on | off]\n");
                        cmdErr = YES;
                        }
                      break;
                case LTXIO_IGNORE:
                    switch (ltok = ltxio_token(NULL))
                      {
                      case LTXIO_EOL:
                      case LTXIO_ON:
                        Env.ignore_other_input = YES;
                        break;
                      case LTXIO_OFF:
                        Env.ignore_other_input = NO;
                        break;
                      default:
                        if (ltok == LTXIO_NO)
                          printf ("Unexpected number \"%d\"\n", (int)tok.val.l);
                        else
                          printf ("Unknown token \"%s\"\n", tok.val.t);
                        printf ("  Use ltx: ignore [on | off]\n");
                        cmdErr = YES;
                        }
                      break;
                case LTXIO_NO:
                    printf("error, illegal command \"%d\"\n", (int)tok.val.l);
                    cmdErr = YES;
                    break;
                default:
                    printf("error, illegal command %s\n",tok.val.t);
                    cmdErr = YES;
                }
            }
        return (YES);
        }
    else
        return (NO);
    } /*   //end ltxio_cmds  */

/*-h-   LTXIO_TOKEN     ltxio_token(s)
 *
 *      TEXT        *s;       -       COMMAND LINE or NULL
 *
 *      This routine scans the input line and returns the next available
 *      token in the string s.  It relies on the underlying properties of
 *      the "strtok" library routine.
 *
 */

LTXIO_TOKEN ltxio_token(TEXT *s)
    {
    FAST INT    j,diff, mid, lo;
    FAST TEXT   *q, *r;
    int         size, hi = ltxiokeycnt;
    TEXT        *t;
    DEF_TAB      *tab = ltxiokeys;
    char* l;
                 
    t = strtok_r(s," \t\n\r", &l);
    
    if (t == NULL)
      tok.type = LTXIO_EOL;
    else 
    {
      size = strlen(t);

      /* search keyword table for token */
      for (lo = 0; lo < hi; )
      {
        mid = (hi + lo) >> 1;
        r = const_cast<char*>(tab[mid].name);
        if (!(diff = *r++ - size))
          for (j = 0, q = t; j < size; ++j)
            if ((diff = (*r++ - *q++)))
              break;
        if (diff < 0)
          lo = mid + 1;
        else
          if (!diff)
            {
             tok.type = tab[mid].type;
             tok.val.t = t;
             return(tab[mid].type);
            }
          else
            hi = mid;
       }                                

      /* token not a key word, so let's see if it is a number,
       string or command switch  */

      if (size == strspn(t,"0123456789"))
       { /* a number, so set token to indicate so and convert string to ascii */
         tok.type = LTXIO_NO;
         tok.val.l = (LWORD) atoi(t);
       }
      else  /* a command switch */
        if (t[0] == '-')
         {
           tok.type = LTXIO_SWITCH;
           tok.val.t = t;
         }  
        else  /* a string */
         {
           tok.type = LTXIO_STRING;
           tok.val.t = t;
         }
    }

    return (tok.type);
    }


/*-h-   VOID    parse_connect()
 *
 *
 */

VOID    parse_connect()
    {

    BOOL                            ok = NO;

    while (ltxio_token(NULL) != LTXIO_EOL)
       if (tok.type == LTXIO_SWITCH)
         {

          /* tester switch */
          if (!strcmp(tok.val.t,"-t"))
            {
              ok = (ltxio_token(NULL) == LTXIO_STRING);
              if (Env.debug) printf("testername = %s \t",tok.val.t);
              strcpy (Env.Tester, tok.val.t);
            }

          /* head switch */
          if (!strcmp(tok.val.t,"-hd"))   
            {
              ok = ((ltxio_token(NULL) == LTXIO_NO) &&
                   ((tok.val.l == 1) || (tok.val.l == 2)));
              if (Env.debug) printf("head number = %d",(int)tok.val.l);
              /* now set head number */
            Env.head = Head_Set_Of (tok.val.l);
            }
         }
   
    if (Env.debug) printf("\n");
    if (ok)
        connectit ();
    else
        printf("error, illegal tester and/or head specified\n");

    } /* //end parse_connect */


/*-h-   VOID    parse_head(TEXT **envp)
 *
 *      jfs Sep-30-94 - allowing specification of head 0 to allow the IO
 *                      from both heads to be displayed. NOTE: setting
 *                      head = NO_HEADS has the effect of making all cex
 *                      commands go to head 1 by default in cex.
 */

VOID    parse_head()
    {
    
    BOOL    ok = NO;
     
      if (ltxio_token(NULL) == LTXIO_NO)
        switch (tok.val.l)
          {
          case 1:
          case 2:
            if (Env.debug) printf("head no = %d\n",(int)tok.val.l);
            Env.head = Head_Set_Of (tok.val.l);
            ok = YES;
            break;
          default:
            printf("error, illegal head number \n");
            break;
          }
    if (ok)
        connectit ();
    } /* //end parse_head  */


 

/*-h-   VOID    parse_stderr()
 *
 *      This routine turns on or off stderr
 */

VOID    parse_stderr(VOID)

    {
    INT     i;

    i = parse_on_off();

    if (i < 0)
        return;
    Env.do_stderr = (i == 1);

    if (Env.debug) printf("stderr %s\n", Env.do_stderr? "on" : "off");
    } /* //end parse_stderr */

/*-h-   VOID    parse_bootup()
 *
 *      This routine turns on or off bootup
 */

VOID    parse_bootup(VOID)

    {
    INT     i;

    i = parse_on_off();

    if (i < 0)
        return;
    Env.do_btup = (i == 1);

    if (Env.debug) printf("bootup %s\n", Env.do_btup? "on" : "off");
    } /* //end parse_bootup */

/*-h-   VOID    parse_dlist()
 *
 *      This routine turns on or off dlist
 */
/* obsolete ?
VOID    parse_dlist(VOID)

    {
    INT     i;

    i = parse_on_off();

    if (i < 0)
        return;
    Env.do_dlist = (i == 1);

    if (Env.debug) printf("dlist %s\n", Env.do_dlist? "on" : "off");
    } */ /* //end parse_dlist */

/*-h-   VOID    parse_streams()
 *
 *      This routine turns on or off all 8 streams
 */

VOID    parse_streams (VOID)
    {
    INT    i;

    i = parse_on_off();
    if (i < 0)
        return;
              
    Env.do_stdout = (TBOOL)i;
    Env.do_stdin  = (TBOOL)i;
    Env.do_stderr = (TBOOL)i;
    Env.do_btup   = (TBOOL)i;
    //Env.do_dlist  = (TBOOL)i;

    if (Env.debug) printf("All streams %s\n", Env.do_stdout? "on" : "off");
    } /* //end parse_streams */
       

/*-h-   VOID    parse_stdout()
 *
 *      This routine turns on or off stdout
 */

VOID    parse_stdout(VOID)

    {
    INT     i;

    i = parse_on_off();

    if (i < 0)
        return;
    Env.do_stdout = (i == 1);

    if (Env.debug) printf("stdout %s\n", Env.do_stdout? "on" : "off");

    } /* //end parse_stdout */
 

/*-h-   VOID    parse_headers()
 *
 *      This routine turns on or off headers
 */

VOID    parse_headers(VOID)

    {

    switch (ltxio_token (NULL))
        {
        case LTXIO_ON:
            Env.usehdr = 1;
            break;
        case LTXIO_OFF:
            Env.usehdr = 0;
            break;
        case LTXIO_FILE:
            ltxio_token (NULL);
            switch (tok.type)
                {
                case LTXIO_EOL:
                    printf ("error: Missing filename\n");
                    return;
                default:    
                    set_headers (tok.val.t);
                }
            break;
        case LTXIO_EOL:    
            printf ("error: missing option [on | off | -f filename]\n");
            return;
        default:
            printf ("error: bad option \"%s\" for 'headers' command \n",
                tok.val.t);
            return;    
        }        
    if (Env.debug) printf("headers %s\n", Env.usehdr? "on" : "off");
    return;
    } /* //end parse_headers */
 

/*-h-   INT     parse_on_off()
 *
 *
 */   
    
INT     parse_on_off(VOID)

    {
    INT         return_val = -1;
                      
    switch(ltxio_token(NULL))
        {
        case LTXIO_ON:
            return (1);
        case LTXIO_OFF:
            return (0);
        default:
            break;
      }
       
    if (return_val == -1)
      printf("error, must specify either 'on' or 'off'\n");

    return(return_val);

    }


/*-h-   VOID    print_env_info ()
 *
 *      This routine outputs the current environment
 *
 */

VOID    print_env_info (VOID)

    {
    INT i;
    printf ("ltxio environment:\n");
    printf ("\tTester:            %s\n", Env.Tester);
    printf ("\tshell:             %s\n", Env.shell);
    printf ("\tport               %d\n", Env.port);
    printf ("\thead               %d\n", Env.head);
    printf ("\tmypid              %d\n", Env.mypid);
    printf ("\tdebug              %c\n", Env.debug                 ? 'Y': 'N');
    printf ("\tall_io             %c\n", Env.all_io                ? 'Y': 'N');
    printf ("\tignore_other_input %c\n", Env.ignore_other_input    ? 'Y': 'N');
    printf ("\tverbose            %c\n", Env.verbose               ? 'Y': 'N');
    printf ("\tusehdr             %c\n", Env.usehdr                ? 'Y': 'N');
    printf ("\tdo_stdin           %c\n", Env.do_stdin              ? 'Y': 'N');
    printf ("\tdo_stdout          %c\n", Env.do_stdout             ? 'Y': 'N');
    printf ("\tdo_btup            %c\n", Env.do_btup               ? 'Y': 'N');
    printf ("\tdo_stderr          %c\n", Env.do_stderr             ? 'Y': 'N');
    for (i = 0; i < MAXHDR; i++)
        printf ("\theaders for %s: \"%s\" \"%s\"\n", 
            hdrnames[i], Env.hstr[i], Env.tstr[i]);
    printf ("\n");

    }
