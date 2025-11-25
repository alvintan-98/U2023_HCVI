/*  ltxio.hxx      -     Common header file for ltxio
 *                      header for cex/ltxio.cxx and cex/ltxio_cmds.cxx
 *
 *              Copyright 1996, LTX Corporation, Westwood, MA (unpublished).
 *                          All rights reserved.
 *	
 */
/*  Revision History
 *
 *  98-01-26    jrm     Streams Reconciliation Subtask.
 *  96-10-23    alam    Changed name to ltxio.hxx to be consistant
 *  96-01-02    jfs     Added ignore_other_input member to Env for spr7960.
 *  18-may-95   alam    Temporarily removing exec since it doesn't work with Qterm
 *  02-mar-95   alam    Added EXEC class, removed unnecessary function declarations
 *                      Added handle_args(), usage(), init_env()
 * 
 *  22-feb-95   alam    Merged in changes made by jfs in sr4.8 (all_io)
 *                      Added declaration for caps_conv()
 *  17-may-94   sherryl Took out main() prototype.
 *  05-jun-92   sherryl Added init_child().
 *                      Took out envp from routines it is no longer used in.
 *                      Alphabetized the prototypes.
 *  11-11-91    Wendy   ANSI task force 
 *  03-18-91    REC     Modified Env
 *  02-12-91    REC     Created
 *
 */

#ifndef LTXIO_HXX 
#define LTXIO_HXX 

#include "include/dsp_msg.h"

typedef WORD    LTXIO_TOKEN;


#define STDOUT 0
#define STDIN  1
#define BOOT   2
#define STDERR 3
/*  MAXHDR must be one greater than the largest stream number */
#define MAXHDR 4

/* Define the number of seconds the parent is willing to wait for the child
 * to come up.  */
#define  WAIT_SECS 10

/* Define the string the child sends the parent when it comes up. */
#define INIT_STRING "OK"

typedef struct env
    {
    TEXT            Tester[1025];
    TEXT            shell[1025];
    TEXT           *hdrs[MAXHDR];   /* Identifying strings for each stream */
    TEXT           *hstr[MAXHDR];   /* definition strings for ^^^ */
    TEXT           *trlrs[MAXHDR];  /* trailing stuff for each stream */
    TEXT           *tstr[MAXHDR];   /* definition strings for ^^^ */
    INT             port;           /* Either socket or mailbox file id */
    HEAD_SET_TYPE   head;
    INT             kpid;           /* the process id of the child shell */
    INT             mypid;          /* the process id of ltxio           */

    TBOOL       debug;
    TBOOL       all_io;             /* display both heads' streams */
    TBOOL       ignore_other_input; /* Do not show input requests from other head! */
    TBOOL       verbose;
    TBOOL       usehdr;

    TBOOL       do_stdout;
    TBOOL       do_stdin;

    TBOOL       do_btup;
    TBOOL       do_stderr;

    TEXT        firstcom[32];
    TEXT        os_ver[32];
    }ENV;

extern ENV  Env;

extern  const char       *hdrnames[MAXHDR];

typedef struct ltxiotoken   LTXIOTOKEN;
struct ltxiotoken
    {
    LTXIO_TOKEN     type;
    union /* no endian issue; only l and t are used */
        {
        WORD        b;
        DOUBLE      d;
        LWORD       l;
        LCOUNT      irange[2];
        WORD        *wp;
        TEXT        *t;
        WORD        sh[2];
        } val;
    };
 
typedef struct def_tab
    {
    const char            *name;
    LTXIO_TOKEN     type;
    } DEF_TAB;

extern  DEF_TAB     ltxiokeys[];
extern  INT         ltxiokeycnt;
extern  LTXIOTOKEN  tok;


/* Functions in ltxio.cxx */
extern VOID connectit   ();
extern VOID dump_bytes  (BYTE *src, INT len);
extern VOID exec_shell  (int fd, char **argv, char **envp);
extern INT  get_mbox    (TEXT *mbox);
extern INT  get_socket  (TEXT *mb);
extern VOID init_child  ( INT fd);
extern VOID print_hdr   (DSP_HDR *hdr);
extern VOID pass_all    (INT fd, INT childpid, INT sfd);
extern INT  pty_master  (VOID);
extern INT  pty_slave   (int master_fd);
extern VOID quit        (VOID);
extern VOID setenv      ();
extern VOID setthead    (int master_fd);
extern BOOL set_headers (TEXT *p);
extern VOID caps_conv   (TEXT *buf);

extern VOID handle_args (INT argc , char **argv);
extern VOID usage();
extern VOID init_env();

/* Functions in ltxio_cmds.cxx */
extern BOOL    ltxio_cmds       (TEXT buf[]);
extern LTXIO_TOKEN ltxio_token  (TEXT *s);
extern VOID    parse_connect    ();
extern VOID    parse_head       ();
extern VOID    parse_headers    (VOID);
extern VOID    parse_ocsout     (VOID);
extern INT     parse_on_off     (VOID);
extern VOID    parse_stdout     (VOID);
extern VOID    parse_streams    (VOID);
extern VOID    parse_syshdr     (VOID);
extern VOID    print_env_info   (VOID);
extern VOID    parse_stderr     (VOID);
extern VOID    parse_bootup     (VOID);
extern VOID    parse_dlist      (VOID);
 
#endif /* ltxio_hxx */


