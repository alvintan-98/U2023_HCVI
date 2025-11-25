/* ltxio.cxx  - source for Shell/Serial Port based Tester Interface(no X interface) 
 *
 *              Copyright 1996, LTX Corporation, Westwood, MA (unpublished).
 *                          All rights reserved.
 */
/* Revision History
 *  
 *  99-08-24    bji     - Removed dependency on tester access libraries, moved to EVXA
 *  98-05-06    pal     - Fixed Qterm dlist hang, SPR 11361.
 *  98-01-26    jrm     - Streams Reconciliation Subtask.
 *  96-11-21    alam    - updated "Powerup sequence .." printing mechanism to reflect
 *                        changes in the stdout output
 *  96-10-10    alam    - added support for tester access library
 *                        changed source file name to ltxio.cxx from ltxio.c
 *  96-08-28    alam    - fixed purify errors
 *  96-01-02    jfs     - added the member ignore_other_input to Env and use it to
 *                          allow ltxio to not handle input on the "other" head, per
 *                          SPR 7960.
 *  16-nov-95   alam    - added support for qterm commands
 *  18-may-95   alam    - removing EXEC temporarily since it does not work with Qterm
 *  95-05-03    jfs     - fixed pass_all so output to "all heads" is displayed 
 *  25-apr-95   alam    - fixed setenv() to parse streams environ vars properly
 *                      - allow OCSOUT to read header/trailers on every consecutive line
 *  14-mar-95   sherryl Changed to use default_sim_name() to get simulator name.
 *  01-mar-95   alam    - Incorporated EXEC class, removed all unnecessary functions
 *                      - Fixed setenv() to not overwrite default values if the
 *                        environment variables are not set
 *                      - Added init_env() to dynamically initialize Env structure,
 *                        causes crashes in SUN if initialized at declaration and
 *                        attempting to dynamically allocate/free later on.
 *                     
 *  22-feb-95   alam    Added support for command line switches (tester and head)
 *                      Removed extern C declaration of fdopen/fileno to compile under SUN 
 *                      Merged in enhacements made by alam/jfs from sr4.8
 *                      94-10-04    jfs    Added saving the last 64 characters of output on the
 *                                          inactive head for prompting when an IO_READ arrives
 *       .                                  for that head.
 *       .              94-09-30    jfs    Changed ltxio to connect to all heads of the tester
 *       .                                  and discard output streams from unattached head.
 *     MERGE                                Both heads' INPUT streams are now routed to the
 *       .                                  user to prevent locking up a tester when no one is
 *       .                                  watching the second head when an IO_READ is issued.
 *       .                                  (spr 5853)
 *                      94-09-28    jfs    Updated use of LTXCAPSESC to have this environment
 *                                          variable specify the escape character.
 *                      94-08-17    alam   Added caps_conv() to parse capital letters from QSI pendant
 *  
 *  19-sep-94   sherryl Converted to buildInfo.
 *  16-Jun-94   dano    Ported socket connect (get_socket()) to use new method
 *                          of port publishing.
 *                      Removed get_mbox().
 *  17-may-94   sherryl Began conversions for Solaris 2.3.
 *  12-may-94   sherryl Made default shell /bin/ksh instead of /com/sh.
 *  06-may-94   sherryl Converted for 5.0:
 *                      Took out OS_VER environment variable.
 *                      Took out reference to stream 3 (errout when using /com/sh in 10.3).
 *  22-oct-92   sherryl SPR 3369,3370 Moved call to init_child from pass_all to main
 *                          to prevent the parent getting the environment variable
 *                          string as an input if the child takes a while to come up.
 *  31-aug-92   sherryl Integrated mrl's changes.
 *  05-jun-92   sherryl Added init_child() to make sure that child alive before
 *                          sending first command. spr 2127
 *                      Took out ltxgetenv and used Unix getenv call instead.
 *                          This ensures that environment variable names will match
 *                          exactly, not just the first N characters.
 *  92-03-06    jfs     Added header "filters" from file - spr 1772
 *  92-03-12    jfs     Fixed "extra CR" bug - spr 1599
 *  11-11-91  Wendy     ANSI task force
 *  07-31-91    jfs     Fixed bug with output of IO_WRITES that span multiple
 *                           buffers. Previously, second buffer caused dumps.
 *  06-18-91    jfs     Added flushing of stdout to make post-filtering of
 *                           output work as output is sent.
 *  04-04-91    jfs     Added input multiplexing a`la new dnif style.
 *  03-18-91    rec     Implemented bsd-style pseudo-terminal support
 *  02-19-91    jfs     Implemented quit command.
 *  02-15-91    jfs/rec Added call to command parser and executor.
 *  02-01-91    jfs     Created.
 *
 */


#include <util/ltx_trans_path.h>
#include    <stdio.h>
#include    <unistd.h> 
#include    <fcntl.h> 
#include    <signal.h> 
#include    <ctype.h> 
#include    <sys/types.h> 
#include    <sys/stat.h>
#include    <sys/socket.h>
#include    <netinet/in.h>        //BSD4.3 
#include    <netdb.h>             //BSD4.3 
#include    <sys/errno.h>         //BSD4.3
#include    <sys/wait.h>
#include    <string.h>
#include    <stdlib.h>
#include    <errno.h>
#ifdef LINUX_TARGET
#include    <termios.h>
#endif
#include "include/cmds.h"
#include "include/io_cmds.h"
#include "include/build_version.h"
#include "include/files.h"
#include "include/evxio.hxx"

#include "ltxio.hxx"

#define	BUFSIZE		1025
#define	NO_ESC_CHAR 	'\377'

#ifdef LINUX_TARGET
#include <sgtty.h>
#include <sys/ioctl.h>
#endif

TEXT 	esc_char = { NO_ESC_CHAR };
struct 	timeval timeout = {0, 500000}; 	//one-half second 
static  char    pty_name[12];
static  	SOCK_IPC *sock; 
static  	IPC_MSG ipc_msg; 
INT    	       	master_fd;
INT 		write_fd = 1;       		//for non-qterm this is just stdout
TEXT 		write_buf[BUFSIZ]="";
ENV 		Env;

const char 	*hdrnames[MAXHDR] = {"stdout", "stdin", "bootup", "stderr"};



/*****************  CircleBuf (jfs)*****************/
/**********************************************/
typedef struct _cbuf
    {
    INT   bufsize;
    TEXT *buf;
    TEXT *p;
    TEXT *g;
    TEXT *e;
    } CircleBuf;

VOID initCbuf (CircleBuf *cb, INT size)
    {
    cb->buf = (TEXT *)malloc (size + 1);
    cb->p = cb->g = cb->buf;
    cb->e = cb->buf + size;
    cb->bufsize = size;
    }

VOID appendToCbuf (CircleBuf *cb, TEXT *str)
    {
    INT l = strlen (str);
    
    if (!l) return;

    if (l < cb->bufsize)
        {
        while (*str)
            {
            *(cb->p)++ = *str++;
            if (cb->p == cb->e) cb->p = cb->buf;
            if (cb->p == cb->g) cb->g++;
            if (cb->g == cb->e) cb->g = cb->buf;
            }
        return;
        }
    }

INT getCbufLength (CircleBuf *cb)
    {
    if ((cb->p - cb->g) >= 0) 
        return ((INT) (cb->p - cb->g)) ;
    else
        return (cb->p-cb->g + cb->bufsize) ;
    }

TEXT *getCbufValue (CircleBuf *cb, TEXT *buf)
    {
    TEXT *v, *d;
    INT  l = getCbufLength(cb);

    if (buf) 
        v = buf;
    else
        v = (TEXT *) malloc (l + 1);
    d = v;

    for ( ; l; l--)
        {
        *d++ = *cb->g++;
        if (cb->g == cb->e) cb->g = cb->buf;
        }
    *d = '\0';
    return (v);    
    }
/*****************  CircleBuf *****************/
/**********************************************/

/*-h- VOID setthead ()
 *
 *    setthead sends current values of tester, head, etc. to child process.
 */
VOID setthead (INT master_fd)
    {

    FILE        *mfp;

    /* convert file descriptor to file pointer */
    mfp = fdopen(master_fd, "w");
    if (!strcmp (Env.shell, "/bin/csh"))            /* C-shell */
        {
        fprintf (mfp, "setenv PARID %d; ",  Env.mypid);
        fprintf (mfp, "setenv LTX_TESTER %s; ", Env.Tester);
        fprintf (mfp, "setenv HEAD %d; \n",   Env.head);
        }
    else if ((!strcmp (Env.shell, "/bin/sh" )) ||   /* Bourne shell */
             (!strcmp (Env.shell, "/bin/ksh")))     /* Korn shell */
        {
        fprintf (mfp, "PARID=%d; export PARID; ", Env.mypid);
        fprintf (mfp, "LTX_TESTER=%s; export LTX_TESTER; ", Env.Tester);
        fprintf (mfp, "HEAD=%d; export HEAD\n", Env.head);
        }
    else if (!strcmp (Env.shell, "/com/sh"))        /* Aegis shell */
        {
        fprintf (mfp, "parid  := %d; export parid; ", Env.mypid);
        fprintf (mfp, "ltx_tester := %s; export ltx_tester; ", Env.Tester);
        fprintf (mfp, "head   := %d; export head; \n", Env.head);
        }

    fflush(mfp);
    }


/*-h-   INT pty_master()
 *
 *      opens and sets the master pty file descriptor
 *
 */
INT pty_master (VOID)

    {
static TEXT       ptychar[8]   = {'p','q','r','s'};   
static TEXT       hexdigit[17] = {'0','1','2','3','4','5','6','7','8','9',
                                   'a','b','c','d','e','f'};

    INT        mfd;
    TEXT       *ptr, *p2, *p3;
                                
    strcpy(pty_name, "/dev/ptyXY");
    for (ptr = ptychar; *ptr; ptr++)
      {
        pty_name[8] = *ptr;
        pty_name[9] = '0';

        if (access (pty_name, F_OK))
          break;
        p2 = &pty_name[9];

        for (p3 = hexdigit; *p3; p3++)
          {
            *p2 = *p3;
            if ((mfd = open(pty_name, O_RDWR, (S_IRWXU | S_IRWXG | S_IRWXO) )) >= 0)
              return(mfd);
          }
      }
    
    return (-1);
    }


/*-h-   int pty_slave(master_fd)
 *                             
 *      int     master_fd           - master pty file descriptor
 *
 *      opens and sets the slave pty file descriptor
 *
 */
INT pty_slave (INT master_fd)
    {
    int         slave_fd=0;
    
    pty_name[5] = 't';
    if ((slave_fd = open(pty_name, O_RDWR, (S_IRWXU | S_IRWXG | S_IRWXO) )) < 0)
      { 
        printf("open failed\n");
        close(master_fd);
        return (-1);
      }
    return (slave_fd);
    }  


/*-h-   int     exec_shell(fd, argv, envp)
 *
 *      int     fd;
 *      char    **argv, **envp;
 *
 *      starts up a process consisting of a shell tool.
 *
 */
VOID exec_shell(INT fd, char ** /*argv */, char ** /*envp*/)
    {

    close(fileno (stdin)); 
    if (dup(fd) != 0)
        perror("dup error on stdin"); 
    close(fileno (stdout)); 
    if (dup(fd) != 1)
        perror("dup error on stdout\n");
    close(fileno (stderr)); 
    if (dup(fd) != 2)
        perror("dup error on stderr\n");

  // NOTE: in the 10.3 version the file descriptor 3 (it was errout while 2 was errin)
  // was closed at this point, this is obsolete and incorrect as of 10.4

    close(fd);

  /* Let the parent know that I'm up */
    write ( fileno(stdout), INIT_STRING, sizeof(INIT_STRING) );

    if (Env.debug) printf ("starting \"%s\".\n", Env.shell);

/*  start the various shells
 */
        if (!strcmp (Env.shell, "/com/sh"))
            execlp (Env.shell, Env.shell, "-b", "-i", "-xoff", (char *)NULL);

        else if (!strcmp (Env.shell, "/bin/sh") || !strcmp (Env.shell, "/bin/ksh"))
            execlp (Env.shell, Env.shell, "-is", (char *)NULL);

        else if (!strcmp (Env.shell, "/bin/csh"))
            execlp (Env.shell, Env.shell, (char *)NULL);

        else
            execlp (Env.shell, Env.shell, (char *)NULL);
     
    perror("error attempting to execute child shell");
    exit (1);

    }

VOID print_hdr (DSP_HDR *hdr)
    {
    printf ("src(%4X)\t",   hdr->source); 
    printf ("dst(%4X)\t",   hdr->dest); 
    printf ("cmd(%4X)\t",   hdr->cmd); 
    printf ("hd (%4X)\t\n", hdr->head); 
    printf ("sts(%8ld)\t",   hdr->status);
    printf ("len(%8d)\t",   hdr->len); 
    printf ("eoc(%s)\n",    hdr->eoc ? "Y" : "N"); 
    }

VOID dump_bytes (BYTE *src, INT len)
    {
    INT bc;

    if (len == 0) return;
    printf ("\nDATA (%d bytes):", len);
    for (bc = 0; bc < len; bc++)
        {
        if ((bc % 16) == 0) printf ("\n\t");
        printf ("%2X ", *src++);
        }
    printf ("\n");
    }


/*-h-   VOID    caps_conv(char *caps)
 *
 *      char *caps - string to parse for capital letters
 *
 *      This function converts the string in place by sliding
 *      source and destination pointers along the buffer. As
 *      escapes are encountered, the dest pointer falls behind
 *      the source pointer. The escape char is found in the global
 *      'esc_char', whose value is set from the environment variable
 *      'LTXCAPSESC'
 *      NOTE: ESC [a-z]      -> [A-Z]
 *            ESC ESC        -> ESC
 *            ESC [other]    -> other
 *            ""             -> ""
 *            ESC NULL       -> ESC NULL
 */
VOID caps_conv (TEXT *buf)
{
   
   FAST TEXT  c;
   FAST TEXT *s;
   FAST TEXT *d;
   
   for (s = d = buf; (c = *s++); )
   *d++ = (c == esc_char) ? (*s ? (islower (*s) ? toupper(*s++): *s++) : c) : c;
   *d = c;  /* terminate the string */

}
   
     
static const char *headMsgFmt = {"%s(head %d)"};

/*-h-   VOID    pass_all(INT fd)
 *
 *      int     fd - master_fd
 *
 *      
 */
VOID pass_all(INT fd, INT /*childpid*/, INT /*sfd*/)
    {
    INT     maxfdp1, nfound, nread;
    TEXT    buf[BUFSIZE], *p, headmsg[64];
    TEXT    shmsg[BUFSIZE];
    CircleBuf   othermsg;
    INT     shlen = 0;
    fd_set  readmask;             
    BOOL    output_changed, eoc, contin;
    INT     read_head;
    WORD    last_out_dest;
    static DSP_HDR Hdr;
    static DSP_HDR rpl;
    static WORD    cmd = DSP_DATA;
    STS sts;

    shmsg[0] = '\0';
    read_head = 0;
    output_changed = YES;
    last_out_dest = 500;    /* Non-sensical value */ 
    initCbuf (&othermsg, 64);
     
    FD_ZERO(&readmask);

    for (;;)  /* this life */
        {                       

        
        FD_SET(fd, &readmask);
        FD_SET (Env.port, &readmask);
        FD_SET(fileno(stdin), &readmask);

        if (Env.port > fd)
           maxfdp1 = Env.port + 1;
        else
            maxfdp1 = fd + 1;
        
        
        nfound = select(maxfdp1, &readmask, (fd_set *) 0, (fd_set *) 0,
                                            (struct timeval *) 0);

        if ((nfound < 0) && (Env.debug))
            perror("select call error");

        if ((nfound == 0) && (Env.debug))
           printf ("No input, timed out\n");
                        
        /* service tester socket */
        if (FD_ISSET (Env.port, &readmask))
            {
            FD_CLR (Env.port, &readmask);
            eoc = NO;
            while (!eoc)
                { // while (!eoc)
                //                nfound =(INT) read (Env.port, &Hdr, sizeof(DSP_HDR));
                sts.clear();
                ipc_msg.read_msg (sock, Hdr, sts);

                //                if (nfound == 0)
                //                    {
                //                    if (Env.debug) printf ("Socket closing (EOF)\n");
                //                    close (Env.port);
                //                    break;
                //                    }
                //                else if (nfound < 0) 
                    
                if (!sts.ok())
                    {
                    if (Env.debug) perror ("Socket error");
                    printf ("Disconnected, attempting to reconnect ...\n");
                    connectit ();                    
                    FD_ZERO(&readmask);  //needed to see the boot up messages after restart_tester
                    
                    continue;
                    }
                
                if (Hdr.cmd == DSP_DATA)
                    {
                    Hdr.cmd = cmd;
                    contin  = YES;
                    }
                else 
                    contin = NO;

                if (Hdr.len)
                    ipc_msg.read_data (buf, Hdr.len);
                    //                    if ((nfound = (INT)read (Env.port, buf, Hdr.len)) != Hdr.len)
                    //                        {
                    //                        perror ("Data size error from socket");
                    //                        connectit ();
                    //                        continue;
                    //                        }
                eoc = Hdr.eoc;

                rpl.dest   = Hdr.source;
                rpl.source = Hdr.dest;
                rpl.head   = Hdr.head;
                rpl.status = DSP_OK;
                //                rpl.eoc    = YES;
                //                rpl.len    = 0;
                cmd = Hdr.cmd; /* saved to loop through DSP_DATA buffers */
                switch (cmd)
                    {
                    case IO_WRITE: 
                    case IO_FFLUSH:

                        p = buf + (contin ? 0: sizeof(IO_WRITE_HDR));
                        buf[Hdr.len] = '\0';

/*  Sep-28-94 jfs If Hdr.head does not match active head, save this output
 *                for possible printing if the other head is not active in READ mode.
 */
                        if (!Env.all_io && !(Hdr.head & Env.head))
                            {
                            if (Env.ignore_other_input) break;
                            if (!(Hdr.head & read_head))
                                {
                                if (Hdr.dest == DEV_STDOUT)
                                    appendToCbuf(&othermsg, (p));
                                break;
                                }
                            }
                        
/*   Be careful to clear input requests only on output from the head
 *   being read.  Sep-28-94 jfs - unless output is for all heads 95-05-03 jfs
 */ 
                        if (Hdr.head & read_head)
                          read_head = 0;

                        output_changed = (last_out_dest != Hdr.dest);
                        last_out_dest = Hdr.dest;

                        if (Hdr.dest == DEV_BOOTUP_MSG) 
                            {
                            if (!Env.do_btup) break;
                            if (output_changed && Env.usehdr)                          
                                    {
                                    sprintf (write_buf,"%s%s%s", Env.hdrs[BOOT],
                                        p, Env.trlrs[BOOT]);
                                    write (write_fd,write_buf,strlen(write_buf));
                                    }
                            else 
                                    {
                                    sprintf (write_buf,"%s", p);
                                    write (write_fd,write_buf,strlen(write_buf));
                                    }

                            }
                        else if (Hdr.dest == DEV_STDERR) 
                            {
                            if (!Env.do_stderr) break;
                            if (output_changed && Env.usehdr)                          
                                    {
                                    sprintf (write_buf,"%s%s%s", Env.hdrs[STDERR],
                                        p, Env.trlrs[STDERR]);
                                    write (write_fd,write_buf,strlen(write_buf));
                                    }
                            else 
                                    {
                                    sprintf (write_buf,"%s", p);
                                    write (write_fd,write_buf,strlen(write_buf));
                                    }

                            }
			/* obsolete!?
                        else if (Hdr.dest == DEV_DLIST) 
                            {
                            if (!Env.do_dlist) break;

                            if (output_changed && Env.usehdr)
                                {
                                sprintf (write_buf,"%s%s%s", Env.hdrs[DLIST], 
                                        p, Env.trlrs[DLIST]);
                                write (write_fd,write_buf,strlen(write_buf));
                                }
                            else
                                {
                                sprintf (write_buf,"%s", p);
                                write (write_fd,write_buf,strlen(write_buf));
                                }
                            }
                        */
                        else
                            {
                            //turn stdout/scrolling/ocs off after reboot/restart complete

                            if (!Env.do_stdout) break;

                            if (output_changed && Env.usehdr)
                                {
                                sprintf (write_buf,"%s%s%s", Env.hdrs[STDOUT], 
                                        p, Env.trlrs[STDOUT]);
                                write (write_fd,write_buf,strlen(write_buf));
                                }
                            else
                                {
                                sprintf (write_buf,"%s", p);
                                write (write_fd,write_buf,strlen(write_buf));
                                }

                            
                                                                                      
                            }
                        if (Hdr.cmd == IO_FFLUSH)
                            {
                            rpl.cmd = IO_R_FFLUSH;
                            //                            write (Env.port, &rpl, sizeof (rpl));
                            sts.clear();
                            ipc_msg.write_msg (sock, rpl, sts);
                            ipc_msg.close_write (sts);
                            }
                        fflush (stdout);
                        break;

                    case IO_READ:
                        read_head   = Hdr.head;
/* Ignore read requests from ignored head, unless overridden by all_io
 */
                        if ((read_head != Env.head) && 
                             Env.ignore_other_input && 
                             !Env.all_io)
                           {
                           read_head = 0;
                           break;
                           }
                        if (!Env.all_io && (!(Hdr.head & Env.head)))
                            {
                              /* get last 64 characters from STDOUT on the other
                               * head and scan backwards for the last newline.
                               * Use the result as a prompt. */
                              TEXT *p1 = getCbufValue (&othermsg, NULL);
                              INT   l  = getCbufLength(&othermsg);
                              TEXT *p2 = (l > 1)? (p1 + l - 1): p1;
                              for ( ; p2 > p1; p2--)
                                {
                                  if (*p2 == NL)
                                    {
                                      p2++;
                                      break;
                                    }
                                }
                              sprintf (headmsg, headMsgFmt, p2, Hdr.head);
                              free (p1);
                            }
                        else
                            headmsg[0] = '\0';

                        if (Hdr.dest == DEV_STDIN)
                            {
                            if ((Hdr.dest == DEV_STDIN) && Env.do_stdin)
                                {
                                    printf ("%s\n%s%s", Env.hdrs[STDIN],headmsg,Env.trlrs[STDIN]);
                                }
                            }
                        else    
                            {
                            printf ("Unknown Device: %X\n", Hdr.dest);
                            print_hdr (&Hdr);
                            dump_bytes ((BYTE *)buf, (INT)Hdr.len);
                            }
                        break;
                    default:
                        read_head = 0;
                        printf ("Unknown Command: %X\n", Hdr.cmd);
                        print_hdr (&Hdr);
                        dump_bytes ((BYTE *)buf, (INT)Hdr.len);
                    } //switch (cmd)
                
                } //while (!eoc)
            
            } //if FD_ISSET()
        
         
        /* service stdin */
        if (FD_ISSET(fileno(stdin), &readmask))
            { 
                FD_CLR (fileno(stdin), &readmask);
                nread = (INT) read(fileno(stdin), buf, BUFSIZE);

            if (nread == 0) break;
            if (nread < 0)
               {
               perror("read error from stdin");
               quit ();
               }

            buf[nread]   = '\0';

            /*parse escape sequence from QSI pendant to identify Capital letters*/	    
            if (esc_char != NO_ESC_CHAR) 
                caps_conv(buf);
	   
            /* pre-screen stdin for ltxio specific commands */
            //qcmd is needed to disable the FUNCTION keys except HALT.
            //if any keys other than the HALT is pressed, no action
            //is taken, but we also don't want to send the syntax generated
            //to the Tester. So, qcmd will be set to YES for this case.
            BOOL qcmd = 0;
            if (!(ltxio_cmds(buf)))
                {
                /* If tester wants input, it gets first crack  */
                if (read_head)
                    {
                    //                    strncpy ((TEXT *)rpl.data, buf, nread);
                    rpl.cmd = IO_R_READ;
                    //                    rpl.len = MAX_MBUF < nread ? MAX_MBUF: nread;
                    //                    write (Env.port, &rpl, sizeof (DSP_HDR) + nread);
                    sts.clear();
                    ipc_msg.write_msg (sock, rpl, sts);
                    ipc_msg.write_data (buf, MAX_MBUF < nread ? MAX_MBUF: nread);
                    ipc_msg.close_write (sts);
                    
                    read_head = 0;
                    }
                else
                    {
                    write(fd, buf, nread);
                    fflush (stdout); /*  only works since fd <=> stdout */
                    }
                } 
            else
              {
              write(fd, "", 1);
              fflush (stdout);    /*  only works since fd <=> stdout */
              }
            }

        /* service child output */
        if (FD_ISSET(fd, &readmask))
            {
            FD_CLR (fd, &readmask);
            nread = (INT)read(fd, buf, BUFSIZE);
            if (nread <= 0) break;
            buf[nread] = '\0';

            if (!(ltxio_cmds(buf)))           
                if (write(fileno (stdout),buf, nread) != nread)
                    perror("write error to std out");
            
              fflush (stdout);  
            } 
 
        }  
    }


/*-h- INT get_socket (void)
 *
 *    Connect to devif using the eDev service.
 */

INT get_socket (void)
    {
    STS sts;
//     OPEN_MSG msg;
    CONN_MSG msg;
    
    // First close any socket which might have been open before.

    if (Env.port) 
        {
        if (Env.debug) printf ("Closing previous socket.");
        sock->close(sts);
        if (!sts.ok() && Env.debug) printf("Error closing  socket.\n");
        delete sock;
        }

    sock=new SOCK_IPC;

    for (;;)
        {
        sts.clear();

        sock->setup(Env.Tester, eDev, sts);
        
        if (!sts.ok())
            {
                printf("Ltxio>> Error with setup: %s\n",sts.msg());
                printf("Trying to reconnect ...\n");
            sleep(5);
            }
        else
            {
                        

                printf("Connected to Tester \"%s\" Head %d.\n",Env.Tester,Env.head); 
                //write(master_fd, "\n", 1);
                fflush(stdout);                
            
            break;
            }
        
        }
    
    if (Env.debug)
        printf("Ltxio>> Opened socket. sid=%d.\nConnected...\n",sock->sid());
    
    // Now send the opening message to devif.
    
//     msg.type = DEVTYPE_PAD;
    msg.head = NO_HEAD;
    msg.id = 
    snprintf(msg.name, MAX_CLIENT_NAME + 1, 
            "ltxio_%s.%s.%s.%d",
            Env.Tester, getenv ("USER"),getenv ("SESSION_SVR"), Env.mypid);
    write (sock->sid(), &msg, sizeof (msg));
    
    return (sock->sid());
    }




/*-h- VOID connectit ( )
 *    
 *    connect to the tester via tester access library
 */
VOID connectit ()
    {

    // establish the tester connection via tester access library

    Env.port = get_socket();
    setthead(master_fd);

    
    }

/*-h- VOID setenv()
 *
 * Retrieves the environment variables if any are set
 */
VOID setenv ()
    {
    TEXT *p;
    BOOL  b;
    INT   i;

    Env.mypid = getpid ();
    if (getenv("LTXD"))
        {
        Env.debug = YES;
        printf ("Debug is %s.\n", Env.debug? "Yes":"No");
        }
    else
        Env.debug = NO;

    p = getenv("LTXSHELL");
    if (p)    
        strncpy (Env.shell, p, 1025);
    if (Env.debug)
        printf ("Default shell is \"%s\"\n", Env.shell);

    p = getenv("LTX_TESTER");
    if (p)
        strncpy (Env.Tester, p, 1025);
    if (Env.debug)
        printf ("Tester is \"%s\"\n", Env.Tester);
        
    p = getenv("HEAD");
    if (p) 
        Env.head = atoi(p);
    if (Env.head == 0)
        Env.head = NO_HEAD;

    if (Env.debug)
        printf ("Head is %d.\n", Env.head);

    if (getenv("LTXV"))
        Env.verbose = YES;
    
    if (Env.debug)    
        printf ("verbose is %s.\n", Env.verbose? "Yes":"No");

    p = getenv("LTXSTDOUT");
    if (p)
        Env.do_stdout = atoi(p);  
    if (Env.debug)    
        printf ("do_stdout is %s.\n", Env.do_stdout? "Yes":"No");

    p = getenv("LTXSTDERR");
    if (p)
        Env.do_stderr = atoi(p);  
    if (Env.debug)    
        printf ("do_stderr is %s.\n", Env.do_stderr? "Yes":"No");

    p = getenv("LTXBOOT");
    if (p)
        Env.do_btup = atoi(p);
    if (Env.debug)    
        printf ("do_btup is %s.\n", Env.do_btup? "Yes":"No");

    //p = getenv("LTXDLIST");
    //if (p)
    //    Env.do_dlist = atoi(p);
    //if (Env.debug)    
    //    printf ("do_dlist is %s.\n", Env.do_dlist? "Yes":"No");
    
    p = getenv("LTXSTDIN");
    if (p)
        Env.do_stdin = atoi(p);
    if (Env.debug)    
        printf ("do_stdin is %s.\n", Env.do_stdin? "Yes":"No");

    p = getenv("LTXHDR");
    if (p)
        Env.usehdr = atoi(p);    
    if (Env.debug)    
        printf ("usehdr is %s.\n", Env.usehdr? "Yes":"No");

    p = getenv("LTXIGNOREOTHERINPUT");
    if (p)
        Env.ignore_other_input = YES;
    if (Env.debug)    
        printf ("ignore_other_input is %s.\n", Env.ignore_other_input? "Yes":"No");

    p = getenv("PCIFIRSTCOM");
    if (p) 
        {
        strncpy(Env.firstcom,p,30);
        strncat(Env.firstcom,"\n",2);
        }
/*  This argument is used to specify alternative headers for each of the
 *  output streams.  The file path specified is read and parsed to set up
 *  the new headers. See set_headers (path) for details.
 */
    p = getenv("LTXHDRDEFS");
    if (p) 
        {
        b = set_headers (p);
        if (Env.debug && b)    
            {
            printf ("OUTPUT STREAM HEADERS:\n");
                for (i = STDOUT; i < MAXHDR; i++)
                    printf ("\t%s: hdr (%s) trlr (%s)\n", hdrnames[i], 
                        Env.hstr[i], Env.tstr[i]);
            }
        }
    p = getenv("LTXCAPSESC");
    if (p)
        {
        unsigned int ci;
        if (!*p)            /* set but no value */
            esc_char = '\\';  /* This is the LTX default caps escape character */
        else if (!isdigit (*p))
            esc_char = *p & 0x7F;
        else
            {
            if (sscanf (p, "%u", &ci) != 1)   //SPR 161389
               {
                 printf ("The Capitals Escape Character in the environment variable\n");
                 printf ("     'LTXCAPSESC' is incorrectly specified:\n");
                 printf ("  The escape feature is **disabled**.\n");
                 printf ("  'LTXCAPSESC' must either be a single character if\n");
                 printf ("  it is printable, or its decimal value otherwise.\n");
                 printf ("  For example, the ASCII ESCAPE character\n");
                 printf ("  is specified via the string '27'. If 'LTXCAPSESC' has\n");
                 printf ("  a string value, the first character is used. That is, \n");
                 printf ("  'foo' will cause the lower case letter 'f' to be used.\n");
               }
            else
              esc_char = ci & 0x7F;
            }
        }
    }

/*-h- BOOL set_headers (TEXT *hfile)
 *
 *    set_headers establishes new header strings for the four output streams.
 *    It reads in the file specified by hfile (using current wd for relative
 *    pathnames, looking for entries of the form
 *    
 *        <streamname> "<header text>" "<trailer text>"
 *
 *    where streamname is one of "stdout", "syshdr", "ocsout", 
 *    "stdin" or "ocsin".
 *    Only a single line per stream is allowed. The quotes surrounding
 *    the strings are mandatory.
 *    
 *    Escaped characters and raw values can be included in the strings by
 *    use of the '\' character as follows:
 *    
 *         \a       Alert (bell)
 *         \b       backspace
 *         \e       escape character (1B hex, 27 decimal)
 *         \f       Formfeed
 *         \n       Newline
 *         \r       Carriage Return
 *         \t       Horizontal Tab
 *         \v       Vertical Tab
 *         \\       '\'
 *         \?       '?'
 *         \'       '\''
 *         \"       '\"'      This quote is only for emacs coloring  -> "
 *         \xnn     the hexadecimal valus nn
 *         \nnn     the octal value 'nnn'.
 *         
 *    If the stream id is not recognized, the line is discarded and the     
 *    original header is retained.
 */
BOOL set_headers (TEXT *hfile)
    {
    TEXT  buf[1026], *p, tmp[1026], def[1026], c;
    FILE *fp;
    INT   i, len, deflen;
    LWORD uval;
    BOOL  changed;
    enum  states {INIT, INHDR, BETWEEN, INTRLR, DONE} State;

/* first check pathname for relative/absolute, then see if it can be opened.
 */
    if ((*hfile != '/') && (*hfile != '~') && (*hfile != '.'))
        {
        sprintf (buf, "./%s", hfile);
        p = &buf[0];
        }
    else    
        p = hfile;
        
    if (!(fp = fopen (p, "r"))) /* file is not readable */   
        {
        printf ("Error: unable to open header definition file \"%s\"\n", p);
        printf ("    Output stream headers unchanged.\n");
        return (NO);
        }

/* Now, read file line-by-line.
 */
    char* l;
    changed = NO;
    while (fgets (buf, sizeof(buf)-1, fp)) 
        {
        if (*buf == '\n') continue;      /* ignore blank lines */ 

/*  get stream name and check it out */
        p = strtok_r (buf, " \t\n", &l);     /* ignore leading blanks */
        if (!p)
            {
            printf ("(set_headers) error: missing stream name: %s\n", p);
            continue;
            }
        for (i = STDOUT; i < MAXHDR; i++)
            if (!strcmp (p, hdrnames[i]))
                {
                if (Env.debug) printf ("Header for %s being processed\n", p);
                changed = YES;
                break;
                }
        if (i >= MAXHDR) 
            {
            printf ("(set_headers) error: unknown stream name: %s\n", p);
            continue;
            }
/* stream name is ok, so convert the header and trailer strings, saving the
 * definitions first.
 */
        State = INIT;
        for (len = 0, deflen = 0, p = strtok_r (NULL, "\n", &l); *p; )
            {
            switch (c = *p++)
                {
                case '\"':
                    switch (State)
                        {
                        case INIT:    
                            State = INHDR;
                            break;
                        case INHDR:
                            State = BETWEEN;
                            tmp[len]    = EOS;
                            def[deflen] = EOS;
                            if (Env.hdrs[i]) free (Env.hdrs[i]);
                            if (Env.hstr[i]) free (Env.hstr[i]);
                            Env.hdrs[i] = (TEXT *)malloc (len+1);
                            Env.hstr[i] = (TEXT *)malloc (deflen+1);
                            strcpy (Env.hdrs[i], tmp);
                            strcpy (Env.hstr[i], def);
                            tmp[len=0]    = '\0';
                            def[deflen=0] = '\0';
                            if (Env.debug) 
                                printf ("New header for %s: \"%s\"\n", 
                                    hdrnames[i], Env.hstr[i]);
                            break;
                        case BETWEEN:
                            State = INTRLR;
                            break;
                        case INTRLR:
                            State = DONE;
                            tmp[len]    = EOS;
                            def[deflen] = EOS;
                            if (Env.trlrs[i]) free (Env.trlrs[i]);
                            if (Env.tstr[i])  free (Env.tstr[i]);
                            Env.trlrs[i] = (TEXT *)malloc (len+1);
                            Env.tstr[i]  = (TEXT *)malloc (deflen+1);
                            strcpy (Env.trlrs[i], tmp);
                            strcpy (Env.tstr[i],  def);
                            tmp[len=0]    = '\0';
                            def[deflen=0] = '\0';
                            if (Env.debug) 
                                printf ("New trailer for %s: \"%s\"\n", 
                                    hdrnames[i], Env.tstr[i]);
                            break;
                        case DONE:
                            if (Env.debug)
                                {
                                printf ("Incorrectly formatted line in header def file\n");
                                return (NO);
                                }
                        }
                    break;
                case '\\':
                    def[deflen++] = c;
                    def[deflen++] = *p;
                    switch (c = *p++)
                        {
                        case '\n': /* no line concatenation */
                            continue;
                        case 'a':  tmp[len++] = '\007';   break;
                        case 'b':  tmp[len++] = '\b';   break;
                        case 'e':  tmp[len++] = '\x1b'; break;
                        case 'f':  tmp[len++] = '\f';   break;
                        case 'n':  tmp[len++] = '\n';   break;
                        case 'r':  tmp[len++] = '\r';   break;
                        case 't':  tmp[len++] = '\t';   break;
                        case 'v':  tmp[len++] = '\v';   break;
                        case '\\': tmp[len++] = '\\';   break;
                        case '?':  tmp[len++] = '?';    break;
                        case '\'': tmp[len++] = '\'';   break;
                        case '\"': tmp[len++] = '\"';   break;
                        case 'x':
                         /* ASSUMES 2 characters after x!! */
                            sscanf (p, "%2lu", &uval);
                            tmp[len++] = (TEXT)uval;
                            def[deflen++] = *p++;
                            def[deflen++] = *p++;
                            break;
                        case '0':
                        case '1':
                        case '2':
                        case '3':
                        case '4':
                        case '5':
                        case '6':
                        case '7':
                        case '8':
                        case '9':
                         /* ASSUMES 3 characters: one already passed!! */
                            sscanf (p-1, "%3lu", &uval);
                            tmp[len++] = (TEXT)uval;
                            def[deflen++] = *p++;
                            def[deflen++] = *p++;
                            break;
                        case ' ':     /* check for extra trailing blank    
                                       * before newline- intended line concat */
                        default:      /* emit both characters */
                            tmp[len++] = '\\';
                            tmp[len++] = c;
                        }
                case '\n':  /* don't copy newlines */
                    break;
                default:
                    if ((State == INHDR) || (State == INTRLR))
                        {
                        tmp[len++] = c;
                        def[deflen++] = c;
                        }
                    else   
                        if (Env.debug) printf ("Gobbling \"%c\"\n", c);
                }
            }
        }
    if (fp) fclose (fp);
    return (changed);
    }
 
/*-h- VOID quit ()
 *
 *    quit closes everything and kills any child process(es).
 */
VOID quit (VOID)
    {  
      int status;
     
    close(master_fd);
    if (Env.kpid)
        kill (Env.kpid, SIGKILL);
              
    while ((wait(&status) != (int)Env.kpid));

    if (Env.port) 
        close (Env.port);

    exit (0);
    }


/*-h-  VOID usage ()
 *
 *  Prints out the usage of ltxio command
 */
VOID usage ()
    {

    printf ("USAGE: ltxio [-t | tester <testername>] [-hd | -head <head_num>]\n");
    printf ("             [-port <port_num>]\n");
    printf ("\n");
    
    }



/*-h-  VOID handle_args (INT argc , char **argv)
 *
 *  Parses the command line for tester name and head number.
 *  These are passed on to the child by setthead() inside connectit()
 *
 */
VOID handle_args (INT argc , char **argv)
    {

    char **argv_local; 
    
    argv_local = argv;
    for (int i = 1; i < argc; i++)
        {

        if (!strcmp (argv_local[i], "-tester") || !strcmp (argv_local[i], "-te") || !strcmp (argv_local[i], "-t") )
            {
            if ( ++i >= argc )
                {
                printf("Missing argument for -tester option.\n");
                usage();
                printf("Exiting ...\n");
                exit(1);
                }
            strcpy(Env.Tester,argv_local[i]);
            }
        else if (!strcmp (argv_local[i], "-hd") || !strcmp (argv_local[i], "-head") )    
            {
            if ( ++i >= argc )
                {
                printf("Missing argument for -hd/-head option.\n");
                printf("Using default head number.\n");
                }
            else
                Env.head = atoi (argv_local[i]);
            }
        else if (!strcmp (argv_local[i], "-port"))
            {
            if ( ++i >= argc )
                {
                printf("Missing argument for -port option.\n");
                usage();
                printf("Exiting ...\n");
                exit(1);
                }
            
            }

        else if (!strcmp (argv_local[i], "-help"))
            {
            usage();
            printf("Exiting ...\n");
            exit(1);
            }
                
        else
           {
           printf("Bad argument to %s \"%s\"\n", argv_local[0], argv_local[i]);
           usage();
           printf("Exiting ...\n");
           exit(1);
           }

        }


    }


/*-h-  VOID init_env ()
 *
 *  Initializes the Env structure. Can not be initialized at declaration
 *  since it causes problems with dynamic allocation/freeing later on,
 *  especially in SUN.
 *
 */
VOID init_env ()
    {

    int i;
    TEXT buf[256]="";
    
    strcpy(Env.Tester,default_sim_name());
    strcpy(Env.shell,"/bin/ksh");

    //initialize the headers streams and definition streams
    for (i = 0; i < MAXHDR; i++) 
        {
        Env.hdrs[i]  = (TEXT *)malloc (64);
        Env.hstr[i]  = (TEXT *)malloc (64);
        Env.trlrs[i] = (TEXT *)malloc (64);
        Env.tstr[i]  = (TEXT *)malloc (64);

        //default values
        strcpy(Env.trlrs[i],"");
        strcpy(Env.tstr[i],"");

        switch(i) 
            {
            case 0 : strcpy(Env.hdrs[i],"STDOUT: ");
                     strcpy(Env.hstr[i],"STDOUT: ");
                     break;

            case 1 : strcpy(Env.hdrs[i],"SYSHDR: ");
                     strcpy(Env.hstr[i],"SYSHDR: ");
                     break;
             
            case 2 : strcpy(Env.hdrs[i],"OCSOUT: ");
                     strcpy(Env.hstr[i],"OCSOUT: ");
                     break;
                      
            case 3 : strcpy(Env.hdrs[i],"STDIN: ");
                     strcpy(Env.hstr[i],"STDIN: ");
                     break;
                                  
            case 4 : strcpy(Env.hdrs[i],"OCSIN: ");
                     strcpy(Env.hstr[i],"OCSIN: ");
                     break;
                           
            case 5 : strcpy(Env.hdrs[i],"DLIST: ");
                     strcpy(Env.hstr[i],"DLIST: ");
                     break;
                     
            case 6 : strcpy(Env.hdrs[i],"BOOTUP: ");
                     strcpy(Env.hstr[i],"BOOTUP: ");
                     break;

            case 7 : strcpy(Env.hdrs[i],"STDERR: ");
                     strcpy(Env.hstr[i],"STDERR: ");
                     break;         
            default: printf("Stream = %d not implemented\n",i);
                           
            }
        }        

  
    Env.port               = 0;
    Env.head               = 1;
    Env.kpid               = 0;     
    Env.mypid              = 0;    
    Env.debug              = 0;
    Env.all_io             = 0;         
    Env.verbose            = 0;
    Env.usehdr    = 0;
    Env.ignore_other_input = 0;
    Env.do_stdout = 1;
    Env.do_btup   = 1;
    Env.do_stderr = 1;
    Env.do_stdin  = 1;
    
    strcpy(Env.firstcom,"");
    strcpy(Env.os_ver,"");

    }

/*-h- VOID handle_signal (int signal)
 *
 *    signal handler for ltxio
 *
 */
VOID handle_signal (int signal)
    { 

    sprintf (write_buf,"Caught Signal %d.   Exiting.",signal);
    write (write_fd,write_buf,strlen(write_buf));
    quit ();

    }

/*-h-  INT main (INT  argc , char **argv)
 *
 *
 */
int main (INT argc , char **argv, char **envp)

    {
    
    INT         slave_fd=0, temp_fd=0, childpid=0;
#ifndef LINUX_TARGET
    struct      sgttyb      sgn;
#endif
     
    //install signal handlers
    signal (SIGTERM,handle_signal);
    signal (SIGINT,handle_signal);
    signal (SIGQUIT,handle_signal);
    

    //initialize the Env structure with default values
    init_env();
   
    //read in the environment variables if set and copy into Env structure
    setenv();

    //parse command line arguments
    handle_args(argc,argv);


    //Exit if LTX_TESTER variable not set or -tester switch not specified.
    //If Env.Tester is null, it causes ltxio to hang.
    if (!strcmp(Env.Tester,"")) 
       {
       sprintf(write_buf,"No tester specified. Exiting.\n");
       write (write_fd,write_buf,strlen(write_buf));
       usage();  //will not be printed out in the qterm
       exit(1);
       }

    //Exit early if illegal tester name is specified
    const char *temp = ltx_transform_path("/ltx/testers/%s");
    const TEXT *fmt = (is_pathname (Env.Tester) ? "%s" : temp);
    TEXT testerpath[1024];
    sprintf (testerpath, fmt, Env.Tester);
    delete [] temp;
    if (ltx_access(testerpath,F_OK))
        {
        sprintf(write_buf,"Illegal tester: %s. Exiting.\n",Env.Tester);
        write (write_fd,write_buf,strlen(write_buf));
        exit(1);
        }

    
    if ((master_fd = pty_master()) < 0)
        {
            printf ("Error: unable to open communication to child shell\n");
            printf ("       check the PCI installation on this node\n");
            printf ("Exiting.\n");
            
        exit (1);
        }

    //print out build info
    TEXT *bldInfo;
    bldInfo = buildInfo();
    printf("%s\n", bldInfo);


    /* the following if-else block spawns a child process by executing a fork system call
       and then having the child process start the desired unix/aegis shell  */

    if ((childpid = fork()) < 0)
        perror("can't fork child\n");
    else
        {                      
        Env.kpid = childpid;   

        /* the following if-block is executed only by the child process,
           calling exec_shell to start up the shell */

        if (childpid == 0)
            { 
// See the book, UNIX Network Programming, by Stevens, p 78
            slave_fd = pty_slave(master_fd);
            if (slave_fd < 0)
                { 
                perror("can't open pty slave"); 
                exit(1); 
                }

            /*  shut off echo on this tty (really the pseudo-terminal, but we
             *  use /dev/tty as a synonym for all terminal devices, including
             *  pseudo-terminals) 
             *  JFS - added switching off \r->\r\n to eliminate extra \r appearing
             *  on terminal output.  Ltxio`s printfs didn't have them, but any
             *  output from the child shell did. spr-1599
             */
            
            temp_fd = open("/dev/tty", O_RDWR, (S_IRWXU | S_IRWXG | S_IRWXO) );

#ifdef LINUX_TARGET
			{
				int retval;
				termios tt;
				retval=tcgetattr(temp_fd, &tt);
				if(retval)
				{
                	perror("can't get tty attributes"); 
                	exit(1); 
				}
				tt.c_lflag^=ECHO;
				retval=tcsetattr(temp_fd, TCSANOW, &tt);
				if(retval)
				{
                	perror("can't shut off echo on tty"); 
                	exit(1); 
				}
			}
#else
            ioctl(temp_fd, TIOCGETP, &sgn); 
            sgn.sg_flags &= ~(ECHO | CRMOD);
            ioctl(temp_fd, TIOCSETP, &sgn);
#endif
            /* call exec_shell to start up shell */
            close(master_fd); 
            exec_shell(slave_fd, argv, envp);
            } /* end if child */
       
        /* this block is executed only by the parent process,
           setting up the tester environment and calling pass_all
           to pre-screen all stdin input for ltx: specific commands */

        Env.kpid = childpid;   

        /* Wait for notification from child that it has come up before sending first command */
        init_child ( master_fd );

        /* connect to tester and transmit environment to child shell */

        connectit();

        /* call pass_all to perform appropriate screening of stdin,
           sending all non-ltxio input to the child shell */

        pass_all(master_fd, Env.kpid, slave_fd);

        /* call quit to terminate this session */
       quit(); 
     
     }
    }

/*-h-  VOID init_child ( INT fd )
 *
 *      INT fd - file descriptor to receive initialize OK message from
 *
 *  This function initializes the child once it has come up.  In order
 *  to ensure that the child has actually come up before the first command
 *  (if any) is sent we wait for the OK message from the child.  Any
 *  other message, or a time out of WAIT_SECS (see ltxio.h) seconds cause
 *  the parent to output and error and exit.
 */
VOID init_child ( INT fd )

{
    INT     maxfdp1, temp_fd, nfound, nread;
    TEXT    buf[BUFSIZE];
    fd_set  readmask;             
    timeval timeout;

  /* Set up the time out value for waiting for the child's response */
    timeout.tv_sec = WAIT_SECS;
    timeout.tv_usec = 0;

  /* The maximum file descriptor is one more than the value of fd */
    maxfdp1 = fd + 1;
  /* Enable reading only from the one file descriptor from the child */
    FD_ZERO(&readmask);
    FD_SET(fd, &readmask);

  /* Wait for the child to write to us */
    nfound = select(maxfdp1, &readmask, (fd_set *) 0, (fd_set *) 0, &timeout );

    if ( !nfound )
        {
        fprintf ( stderr, "Time-out while waiting %d seconds for child process\n",WAIT_SECS);
        fprintf ( stderr, "Exiting...\n");
        quit();
        }

  // Since only "fd" is enabled in the readmask it should always be the cause of
  // select returning with nfound non-zero.  If "fd" is not in the readmask this
  // is a fatal error.
    if ( ! FD_ISSET (fd, &readmask) )
        {
        fprintf ( stderr, "Error in return from select.");
        fprintf ( stderr, "Exiting...\n");
        quit();
        }
    
  /* Read the message from the child */
    nread = (INT)read(fd, buf, BUFSIZE);
  /* a negative nread indicates and error, errno has the error number, print and quit */
    if ( nread < 0 )
        {
        perror ("Error reading child's init message");
        quit();
        }

  /* nread of 0 indicates end of file, this is an error, print and quit */
    if ( nread == 0 )
        {
        fprintf ( stderr, "End of file while reading child's init message.\n");
        fprintf ( stderr, "Exiting...\n");
        quit();
        }

  /* make sure the string we got is the string we expected! */
    if ( strcmp (buf,INIT_STRING) )
        {
        fprintf ( stderr, "Error in initialization of child\n");
        fprintf ( stderr, "Expected: '%s'\nActual  : '%s'\n",INIT_STRING, buf );
        fprintf ( stderr, "Exiting...\n");
            quit();
        }

    /* check and see if environment indicates to start up a 
       command script inside the child shell, if so, then write
       command name on child shell's stdin to automagically start 
       up command script in child shell */

    if (strcmp(Env.firstcom, "") != 0)
        {                                  
        if (Env.debug) printf("starting child's first command\n");
        temp_fd = open("/dev/tty", O_RDWR, (S_IRWXU | S_IRWXG | S_IRWXO) );
        write(fd, Env.firstcom, strlen(Env.firstcom));
        }
}
