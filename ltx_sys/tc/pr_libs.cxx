//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// pr_libs.cxx  --  
//
// This file include functions that print error messages. Those functions
// are found in the old TCIF tcif_libs.c and have format pr_xxx.
//
// Put them here for better modularity. Reimplement those functions to be
// more general(i.e. does not depends on the process that use it)
//
// Revision History:
//
// Note that while all the pr_ functions depends on vsprintf/vfprintf and so
// they are MT safe, the function send_dspif_msg is not MT safe, if two threads
// are calling this function to send msg to nicif, the messages may be mixed and
// hence corrupted, so we need protection.
//////////////////////////////////////////////////////////////////////

//standard inclusion
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <unistd.h>
#include <strings.h>
#include <errno.h>

//LTX library inclusion
#include "include/io_cmds.h"
#include "include/util.h"
#include "mtplib/mtbf_log.hxx"
#include "include/nic_subs.h"
#include "include/nic_defs.h"
#include "mtplib/mtp_client.hxx"

//local inclusion
#include "include/pr_libs.hxx"
#include "include/proc_args.hxx"

#include "include/tester_board_database.hxx"

/* static struct */
typedef struct pr_print_queue
    {
    struct pr_print_queue  *next;   /* The next item in the list    */
    WORD                   flags;   /* Where to send the output     */
    char                   *format; /* The string pointer to output */
    } PR_PRINT_QUEUE;

//variable to set if the connection to nicif is estalished
extern SOCK_IPC *nicif_sock_ptr;
extern TEXT sim_tester_name[MAX_PNAME-13];

extern BOOL debug_msg;


// private functions that handle different types of print, those functions are only used by
// pr() and pr() should be used by outside code
static void pr_std(const char *format, va_list&);
static void pr_boot(const char *format, va_list&);
static void pr_error(const char *format, va_list&);
static void pr_log(const char *format, va_list&);


/*-h- VOID pr_queue_free ( VOID *hd )
 *
 *      VOID     *hd      - the pointer to the head of the list
 *  
 *  This function frees the pr queue whose head is hd.
 */
VOID pr_queue_free ( VOID **hd )
    {
    PR_PRINT_QUEUE *next = 0;
    PR_PRINT_QUEUE *current = 0;

    if ( *hd )
        {
        for ( next = (PR_PRINT_QUEUE *) (*hd); next != NULL; )
            {
            current = next;
            next = next->next;
        
            free ( current->format );
            free ( current );
            }
        }
	*hd = 0;
    }


/*-h- WORD pr_queue_dump ( VOID *hd , WORD flags )
 *
 *      VOID     *hd      - the pointer to the head of the list
 *      WORD     flags    - override print flags
 *
 *  This function dumps out the messages pointed to by hd.  Where they are
 *  printed depends upon the 'flags' argument.  If 'flags' = P_NO_OVERRIDE,
 *  then the output location will default to the flag specified by the 
 *  entry in the list.  If a P_... flag other than P_NO_OVERRIDE is specified,
 *  then all output will default to that flag.  The return value is the number
 *  of strings dumped.
 */
WORD pr_queue_dump ( VOID *hd, WORD flags )
{
    PR_PRINT_QUEUE *queue  = 0;
    PR_PRINT_QUEUE *next   = 0;
    WORD           prflags = P_NO_OVERRIDE;
    WORD           counter = 0;
    if ( hd )    
    {
        queue = (PR_PRINT_QUEUE *) hd;
        for ( next = queue;
            next != NULL;
            next = next->next, counter++ )
        {
            if ( flags == P_NO_OVERRIDE )
            {
                prflags = next->flags;
            }
            else
            {
                prflags = flags;
            }
            pr ( prflags, "* %d. ", (1 + counter) );
            pr ( prflags, next->format );
        }
    }
    
    return counter;
}

//dump the errors in a file
WORD pr_queue_dump ( VOID *hd, const char *file )
{
    PR_PRINT_QUEUE *queue  = 0;
    PR_PRINT_QUEUE *next   = 0;
    WORD           counter = 0;
    if ( hd )    
    {
        FILE *fp = fopen(file, "w");
        if (!fp)
        {
            char szError[1024];
            fprintf(stderr, "Error: can't open file '%s' to write pwrup error messages (%s).\n",
                    file, strerror_r(errno, szError, 1024));
            return 0;
        }

        //change it to be globally writable just in case
        int descriptor = fileno(fp);
        if(descriptor == -1)
        {
            char szError[1024];
            fprintf(stderr, "Warning: can't get file descriptor for '%s' to write pwrup error messages (%s).\n",
                    file, strerror_r(errno, szError, 1024));
        }
        else if (fchmod(descriptor, 0777) == -1)
        {
            char szError[1024];
            fprintf(stderr, "Warning: can't change the permissions for '%s' to write pwrup error messages (%s).\n",
                    file, strerror_r(errno, szError, 1024));
        }
        queue = (PR_PRINT_QUEUE *) hd;
        
        for ( next = queue;
              next != NULL;
              next = next->next, counter++ )
        {
            fprintf ( fp, "Error %d. ", (1 + counter) );
            fprintf ( fp, next->format );
        }
        fclose(fp);
    }
    return counter;
}

/*-h- BOOL pr_queue_add ( VOID **hd, WORD flags, char *format, ...)
 *
 *      VOID            **hd        - the address of the pointer to
 *                                    the head of the list
 *      WORD            flags       - print flags
 *      char            *format     - print format string
 *      ...                         - optional print args
 *
 *  This function adds a message to the end of a linked list of 
 *  messages.  If the operation was successful, TRUE is returned.
 *  Otherwise, FALSE is returned.  Note that if *hd is NULL, 
 *  a new list is created, and the address is returned.
 */
BOOL pr_queue_add ( VOID **hd, WORD flags, const char *format, ... )
    { 
    va_list         fap;
    PR_PRINT_QUEUE  *new_node = 0;
    char            *new_text = 0;
    char            buf[1000] = "";
    PR_PRINT_QUEUE  *next = NULL;
    PR_PRINT_QUEUE  **queue = NULL;
    
    /* Allocate the new linked list record */
    new_node = (PR_PRINT_QUEUE *) calloc ( 1, sizeof (PR_PRINT_QUEUE) );

    if ( ( ! new_node ) || ( ! hd ) || ( flags == P_NO_OVERRIDE ) )
        {
        if (new_node)    free ( new_node );
        return FALSE;
        }

    va_start (fap, format);
    vsprintf (buf, format, fap);
    va_end (fap);

    new_text = (char *) calloc ( ( strlen (buf) + 1 ), sizeof (char) );

    if ( ! new_text ) 
        {
        if (new_node)    free ( new_node );
        return FALSE;
        }

    /* Set up the new node */
    new_node->format = new_text;
    
    new_node->next = NULL;
    new_node->flags = flags;

    /* Use buf instead of format to preserve the string.  The %s
     * is a pointer to elsewhere, which gets freed.
     */
    strcpy ( new_node->format, buf );  

    queue = ( PR_PRINT_QUEUE ** ) hd;

    if ( *queue )
        {
        /* Walk the list to the end to set the next pointer */
        for ( next = *queue; next->next != NULL; next = next->next );
        next->next = new_node;
        }
    else
        {
        /* create the new list */
        *queue = new_node;
        }

    return TRUE;
    }

const char* CRATE_SLOT_FORMAT = "Crate %d (%s), Slot %d - ";

BOOL pr_queue_add ( VOID **hd, WORD flags, WORD crate, WORD slot,
                    const char *format, ... )
    { 
    va_list         fap;
    PR_PRINT_QUEUE  *new_node = 0;
    char            *new_text = 0;
    char            buf[1000] = "";
    PR_PRINT_QUEUE  *next = NULL;
    PR_PRINT_QUEUE  **queue = NULL;

    CRATE_DATA *cdata = get_crate(crate);
    const char *crate_name = get_crate_name(cdata);
    /* Allocate the new linked list record */
    new_node = (PR_PRINT_QUEUE *) calloc ( 1, sizeof (PR_PRINT_QUEUE) );

    if ( ( ! new_node ) || ( ! hd ) || ( flags == P_NO_OVERRIDE ) )
        {
        if (new_node)    free ( new_node );
        return FALSE;
        }

    va_start (fap, format);
    sprintf (buf, CRATE_SLOT_FORMAT, crate, crate_name, slot); //print the crate/slot info first
    vsprintf (&buf[strlen(buf)], format, fap);
    va_end (fap);

    new_text = (char *) calloc ( ( strlen (buf) + 1 ), sizeof (char) );

    if ( ! new_text ) 
        {
        if (new_node)    free ( new_node );
        return FALSE;
        }

    /* Set up the new node */
    new_node->format = new_text;
    
    new_node->next = NULL;
    new_node->flags = flags;

    /* Use buf instead of format to preserve the string.  The %s
     * is a pointer to elsewhere, which gets freed.
     */
    strcpy ( new_node->format, buf );  

    queue = ( PR_PRINT_QUEUE ** ) hd;

    if ( *queue )
        {
        /* Walk the list to the end to set the next pointer */
        for ( next = *queue; next->next != NULL; next = next->next );
        next->next = new_node;
        }
    else
        {
        /* create the new list */
        *queue = new_node;
        }

    return TRUE;
    }

extern int ev_i_am_utlrt;
extern int ev_i_am_evrt;

//this function print a error queue inside a X window. Modified from tcif/tcif_cmds.c
//popup_error_msg_window
//return the xmsg pid use fork/exec because we want to kill it when evtc is killed
int pr_queue_msg_window(VOID *hd, BOOL fatal)
    {
    if (ev_i_am_utlrt || ev_i_am_evrt)			/* The message is generated by evtc, not utlrt */
	return 0;
    PR_PRINT_QUEUE *queue;
    PR_PRINT_QUEUE *next;
    const char *xmsg_args[6] = {0};
    int argcnt = 0;
    //get process display name "pwrup_err_msg.<tester name>"
    TEXT procname[256] = "pwrup_err_msg.";
    strcat(procname, sim_tester_name);
    //get xmsg path
    TEXT xmsg_cmd[MAX_PNAME] = "";
    sprintf(xmsg_cmd, "%s/com/xmsg", ltx_path);
    xmsg_args[argcnt++] = procname;
    xmsg_args[argcnt++] = "-err";
// 148072 vsargsya 2013_12_05
    TEXT xmsg_msg[16010] = "";
    INT msg_len_max = 16000; /*16010 - 10, 10 for the ... sign for continuation*/
    INT msg_len = 0;

    strcat(xmsg_msg, "**************************************************************\n");
    if (fatal)
    {
        strcat(xmsg_msg, "  Note: powerup got the following fatal errors, please\n"
               "        fix the problem and restart tester!\n");
    }
    else
    {
        strcat(xmsg_msg, "  Note: powerup got the following warning messages, please\n"
               "        make sure it's OK before loading program, otherwise\n"
               "        please fix the problem and restart tester!\n");
    }
    strcat(xmsg_msg, "**************************************************************\n\n");
    msg_len_max -= strlen(xmsg_msg); //adjust space left
    
    if ( hd )
        {
		char *psub=NULL;

		queue = (PR_PRINT_QUEUE *) hd;
   
        for ( next = queue; next != NULL; next = next->next )
            {
            if (next->format)
                {
                msg_len += strlen (next->format);
// 148072 vsargsya 2013_12_05
                if (msg_len > msg_len_max)
                    {
                    strcat(xmsg_msg, "\n......\n");
                    break;
                    }
                strcat (xmsg_msg, next->format);
                }
            }
        }

    xmsg_args[argcnt++] = xmsg_msg;
    xmsg_args[argcnt++] = "-title";
    TEXT xmsg_title[256] = "";
    sprintf(xmsg_title, "%s %s", sim_tester_name, fatal ? "fatal powerup errors" : "powerup warning messages");
    xmsg_args[argcnt++] = xmsg_title;
    xmsg_args[argcnt] = NULL;

    char szError[1024];
    int pid = 0;
    switch (pid = fork())
        {
        case -1:
            {
            fprintf(stderr, "Warning: can not fork xmsg process to show pwrup error messages for tester %s - %s\n",
                    sim_tester_name, strerror_r(errno, szError, 1024));
            return -1;
            }
        case 0: //child process
            if (execv(xmsg_cmd, const_cast<char *const *>(xmsg_args)))
                {
                fprintf(stderr, "Error: can not execute xmsg process for tester %s - %s\n",
                        sim_tester_name, strerror_r(errno, szError, 1024));
                return 0;
                }
            break;
        default: //parent process
            //return pid;
            break;
        }
    return pid;
    //system (xmsg_cmd);
    }

/*-h- VOID pr (WORD flags, char *format, ...)
 *
 *      WORD    flags       - print flags
 *      char    *format     - print format string
 *      ...                 - optional print args
 *
 *      Pr prints to various output based on flags.  Choices are:
 *
 *          P_OCS   - sio line
 *          P_PRT   - printf
 *          P_BOOT  - EVX_BOOTUP_MSG stream
 *          P_FILE  - log file
 *          P_STD   - STDOUT
 *          P_ERROR _ STDERR
 *
 * Note: this is the only function that is exported for outside use, this function itself
 *       calls other private functions depends on the parameter passed
 */
extern BOOL divert_to_std; //divert all pr messages to standard output
extern BOOL debug_time;
extern int evtc_saved_stdout;
VOID pr (WORD flags, const char *format, ...)
{ 
    va_list     va;
    char        str[16] = "";

    EVX_SESSION_TYPE evSessionType = MTP_Client::GetSessionType();
    //    fprintf(fp, " -%d ", int(evSessionType));


    va_start (va, format);

    if (divert_to_std == TRUE)
    {
        if (debug_time)
        {
            time_str((TEXT *)str);
            strcat(str, " ");
            printf(str);
        }
        va_list vaCopy;
        va_copy(vaCopy, va);
        vprintf (format, vaCopy);
        va_end(vaCopy);
    }
    else
    {
        if (flags & P_STD)
        {
            va_list vaCopy;
            va_copy(vaCopy, va);
            pr_std (format, vaCopy);
            va_end(vaCopy);
        }
        if (flags & P_BOOT)
        {
            va_list vaCopy;
            va_copy(vaCopy, va);
            pr_boot (format, vaCopy);
            va_end(vaCopy);
        }
        if (flags & P_FILE)
        {
            va_list vaCopy;
            va_copy(vaCopy, va);
            pr_log (format, vaCopy);
            va_end(vaCopy);
        }
        if (flags & P_ERROR)
        {
            va_list vaCopy;
            va_copy(vaCopy, va);
            pr_error (format, vaCopy);
            va_end(vaCopy);
        }
        if (flags & P_PRT)
        {
            if (evtc_saved_stdout > 0)
            {
                //use 'write' to replace fprintf to avoid fdopen
                static char lbuff[1024] = "";
                va_list vaCopy;
                va_copy(vaCopy, va);
                int n = vsnprintf(lbuff, 1023, format, vaCopy);
                va_end(vaCopy);
                if (n > 0)
                {
                    lbuff[n > 1023 ? 1023 : n] = '\0';
                    write(evtc_saved_stdout, (const void *)lbuff, strlen(lbuff));
                }
            }
            else
            {
                va_list vaCopy;
                va_copy(vaCopy, va);
                vprintf (format, vaCopy);
                va_end(vaCopy);
            }
        }
    }

    va_end (va);
}

//this function works just like the above one, but instead of taking var args, it takes
//the actual va_list arg(by reference). To distinguish it from the above function, we
//name it pr_v
VOID pr_v (WORD flags, const char *format, va_list &va)
{ 
    char        str[16] = "";

    if (divert_to_std == TRUE)
    {
        if (debug_time)
        {
            time_str((TEXT *)str);
            strcat(str, " ");
            printf(str);
        }
        va_list vaCopy;
        va_copy(vaCopy, va);
        vprintf (format, vaCopy);
        va_end(vaCopy);
    }
    else
    {
        if (flags & P_STD)
        {
            va_list vaCopy;
            va_copy(vaCopy, va);
            pr_std (format, vaCopy);
            va_end(vaCopy);
        }
        if (flags & P_BOOT)
        {
            va_list vaCopy;
            va_copy(vaCopy, va);
            pr_boot (format, vaCopy);
            va_end(vaCopy);
        }
        if (flags & P_FILE)
        {
            va_list vaCopy;
            va_copy(vaCopy, va);
            pr_log (format, vaCopy);
            va_end(vaCopy);
        }
        if (flags & P_ERROR)
        {
            va_list vaCopy;
            va_copy(vaCopy, va);
            pr_error (format, vaCopy);
            va_end(vaCopy);
        }
        if (flags & P_PRT)
        {
            va_list vaCopy;
            va_copy(vaCopy, va);
            vprintf (format, vaCopy);
            va_end(vaCopy);
        }
    }
}

/*-h- VOID pr_boot (char *format, ...)
 *
 *      char    *format     - print format string
 *      ...                 - variable print args
 *
 *      Pr_boot prints the formatted string to the BOOTUP_MSG stream.
 */
VOID pr_boot (const char *format, va_list &fap)
    {   
    DSP_MSG     cmd;
    IO_WRITE_T  *p;

  /*check to insure that the dspif mailbox is open*/ 
    if (!nicif_sock_ptr) 
        { 
        printf ("nicif msg, no nicif attached: "); 
        vprintf (format, fap);
        return; 
        }

    format_dsp_hdr ((DSP_HDR *)&cmd, DEV_TC, DEV_BOOTUP_MSG, IO_WRITE, 1, STS_OK); 

    p       = (IO_WRITE_T *) cmd.data;
    p->seek = 0;

    vsprintf ((char *)&p->data[0], format, fap);

    cmd.len = sizeof (IO_WRITE_HDR) + strlen ((char *)&p->data[0]);

    send_dspif_msg (&cmd);
    }


/*-h- VOID pr_std (char *format, ...)
 *
 *      char    *format     - print format string
 *      ...                 - variable print args
 *
 *      Pr_std prints the formatted string to STDOUT.
 */
VOID pr_std (const char *format, va_list &fap)
    {   
    DSP_MSG     cmd;
    IO_WRITE_T  *p = 0;

  /*check to insure that the dspif mailbox is open*/ 
    if (!nicif_sock_ptr) 
        { 
        printf ("nicif msg, no nicif attached: "); 
        vprintf (format, fap);
        return; 
        }

    format_dsp_hdr ((DSP_HDR *)&cmd, DEV_TC, DEV_STDOUT, IO_WRITE, 1, STS_OK); 

    p       = (IO_WRITE_T *) cmd.data;
    p->seek = 0;

    vsprintf ((char *)&p->data[0], format, fap);

    cmd.len = sizeof (IO_WRITE_HDR) + strlen ((char *)&p->data[0]);

    send_dspif_msg (&cmd);
    }


/*-h- VOID pr_error (char *format, ...)
 *
 *      char    *format     - print format string
 *      ...                 - variable print args
 *
 *      Pr_error prints the formatted string to the STDERR.
 */
VOID pr_error (const char *format, va_list &fap)
    {   
    DSP_MSG     cmd;
    IO_WRITE_T  *p = 0;

  /*check to insure that the dspif mailbox is open*/ 
    if (!nicif_sock_ptr)
        { 
        printf ("nicif msg, no nicif attached: "); 
        vprintf (format, fap);
        return; 
        }

    format_dsp_hdr ((DSP_HDR *)&cmd, DEV_TC, DEV_STDERR, IO_WRITE, 1, STS_OK); 

    p       = (IO_WRITE_T *) cmd.data;
    p->seek = 0;

    vsprintf ((char *)&p->data[0], format, fap);

    cmd.len = sizeof (IO_WRITE_HDR) + strlen ((char *)&p->data[0]);

    send_dspif_msg (&cmd);
  }


//
// Diana, 4/2013:  The pr_log function is called from pr and pr is called from both
// the exec thread and the main thread. That can cause double frees to occur when the
// log file is closed. Add this mutex class and use it below to fix that.
// 
class PrLibsMutex
{
public:
    PrLibsMutex()
    {
        pthread_mutex_lock(&mutex);
    }
    ~PrLibsMutex()
    {
        pthread_mutex_unlock(&mutex);
    }
private:
    static pthread_mutex_t mutex;
};

pthread_mutex_t PrLibsMutex::mutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;

/*-h- VOID pr_log (char *format, ...)
 *
 *      char    *format     - print format string
 *      ...                 - optional args
 *
 *      Pr_log prints the formatted string to log file if using_log.
 */
extern FILE *log_fp; //the main program module must provide this variable
extern char log_file_name[MAX_PNAME];
VOID pr_log (const char *format, va_list &fap)
    {
    struct stat buf;
    INT len = 0;

	//........Start of SPR165237
	va_list vaCopy;
	va_copy(vaCopy, fap);
	int size = vsnprintf(0, 0, format, vaCopy); 
	va_end(vaCopy);
	size += 30; //.... add space for the date-time substring
	char string[size];
	memset(string, 0, size); 
	//........End of SPR165237
    
    date_time_str((TEXT *)string);
    strcat(string, " ");
    len = strlen(string);
					 
    vsprintf(&string[len], format, fap);

    PrLibsMutex mutexLock;
    if (log_fp != NULL)
        {
        if (ltx_stat(log_file_name, &buf) == 0)
            if (buf.st_size > MAX_LOG_FILE_SIZE*4)   // Arbitrary scaling on MAX_LOG_FILE_SIZE.
                { 
                fclose(log_fp);
                log_fp=openLog((char *)log_file_name); //backup
                }
        fprintf(log_fp, string);
        fflush(log_fp);
        }
    }

/*-h- VOID send_dspif_msg (DSP_MSG *msg)
 *
 *      DSP_MSG *msg    - pointer to 1st buffer of command
 *
 *      Send_dspif_msg sends the curent buffer and any more continuation
 *      buffers until the whole command is sent.
 */
#include <pthread.h>

//create a private lock, using default initialization, we don't need to worry about
//destroying it since it is global, it will be destroyed when process terminates
static pthread_mutex_t dspif_msg_lock = PTHREAD_MUTEX_INITIALIZER;

VOID send_dspif_msg (DSP_MSG *msg)
    {
    IPC_MSG msg_out;
    STS sts;

    if (debug_msg)
        {
        pr (P_PRT, "To nicif:   %s\n", dsp_hdr_text ((DSP_HDR *)msg));
        pr (P_PRT, " msg: %s\n", (char *)&(((IO_WRITE_T *) msg->data)->data[0]));
        }

    //get lock - note: here we need a lock/unlock pair for every message send to nicif using
    //this function, this will be a speed penalty (only at pwrup time), is there any better way?
    //in the current implementation, we know this is only necessary for simulator, because if it
    //is simulator, evtc init_thread spawns another thread to wait for started TM sims to connect
    //while it continues processing user_pwr_up file
    pthread_mutex_lock(&dspif_msg_lock);
    msg_out.put_msg(nicif_sock_ptr, *msg, sts);
    //unlock it
    pthread_mutex_unlock(&dspif_msg_lock);
    if(!sts.ok())
        {
        pr (P_LOG, "Error sending NICIF message: %s\n",sts.msg());
        //cleanup( -1, FALSE); /* return -1, don't do core dump */
        }    
    }
    
//
// Local Variables:
// c-file-style: "ltx"
// End:
//

