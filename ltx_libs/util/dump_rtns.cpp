/*
 *      This source is the property of LTX Corporation.
 *              Copyright 1987, LTX Corporation, Westwood, MA.
 *
 *
 *  dump_rtns.c  --  Routines which print out special data types.
 *
 *  Revision History:
 *  
 *  96-04-16    inna    SPR 8654: fixed compiler's warning message.
 *  95-11-01    jfs     Fixed g++ warning in printf.
 *  02-08-94    alski   Cleaned up the ANSI stuff.
 *  09-09-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
 *  01-31-90    ajb     changed <ltx_std.h> to "include/ltx_std.h"
 */
#include <stdio.h>
#include <unistd.h>
#include "include/dump_rtns.h"

/*-h- VOID dump_ap (ap)
 *
 *      WORD *ap ;          - pointer to action packet
 *
 *  Prints out the action packet.  The first word of an action packet
 *  is its length in words.  This length includes the length field
 *  itself, the opcode, any data and the end-of-packet opcode.
 */
VOID dump_ap (WORD *ap)
    {
    COUNT n ;

    printf ("\tap len: %d \n", ap[0]) ;
    printf ("\tap (in hex):") ;

    for (n = 0 ; n < ap[0] ; n++)
        {
        if (!(n % 10))
            printf ("\n\t\t") ;
        printf ("%04x ", ap[n]) ;
        }
    printf ("\n") ;
    }


/*-h- VOID dump_list (list)
 *
 *      WORD *list ;            - pointer to list
 *
 *  Prints out the list.  The first word of the list is the number
 *  of word-sized elements in the list.
 */
VOID dump_list (WORD *list)
    {
    COUNT n ;

    printf ("List:  (len = %d)", list[0]) ;
    for (n = 1 ; n <= list[0] ; )
        {
        if (!(n % 10))
            printf ("\n\t\t") ;
        printf ("%d", *list++) ;
        if (++n <= list[0])
            printf (", ") ;
        }
    printf ("\n") ;
    }


/*-h- VOID dump_set (set, size)
 *
 *      WORD *set ;         - pointer to set
 *      WORD  size ;        - set size
 *
 *  Prints out the set.  The set size is in bits.
 */
VOID dump_set (WORD *set, WORD size)
    {
    COUNT n ;

    printf ("Set:  (size = %d)\n", size) ;
    for (n = ((size & 0x7fff) +15)/16 ; n ; n--)
        printf ("%04x ", *set++) ;
    printf ("\n") ;
    }


/*-h- VOID dump_string (str)
 *
 *      TEXT *str ;         - pointer to string
 *
 *  The first two bytes of a string are its maxlen and len.
 */
VOID dump_string (TEXT *str)
    {
    COUNT n ;

    printf ("String:  (maxlen = %d, len = %d)\n", str[0], str[1]) ;
    for (n = str[1], str += 2 ; n ; n--)
        printf ("%c", *str++) ;
    printf ("\n") ;
    }


/*-h- VOID dump_array (array, len)
 *
 *      WORD *array ;           - pointer to array
 *      LWORD len ;             - array length in bytes
 *
 *  Prints out array in hex by words.
 */
VOID dump_array (WORD *array, LWORD len)
    {
    COUNT n ;

    printf ("Array:  (len = %d bytes)", len) ;
    for(n = 0, len = len/sizeof(WORD) ; (unsigned)n < len ; n++)
        {
        if (!(n % 10))
            printf ("\n\t\t") ;
        printf ("%04x ", array[n]) ;
        }
    printf ("\n") ;
    }


/*-h- VOID dump_bytes (data, len, maxlen)
 *
 *      BYTE  *data ;               - pointer to data
 *      LCOUNT len ;                - data length in bytes
 *      LCOUNT maxlen ;             - maximum number of bytes to print
 *
 *  Prints up to (maxlen) bytes.
 */
VOID dump_bytes (BYTE  *data, LCOUNT len, LCOUNT maxlen)
    {
    LCOUNT n ;
    LCOUNT  ct ;

    for (n = 0, ct = (len < maxlen ? len : maxlen) ; n < ct ; n++)
        {
        if (!(n % 20))
            printf ("\n\t\t") ;
        printf ("%02x", *data++) ;
        }
    if (len > maxlen)
        printf ("...") ;
    printf ("\n") ;
    }


/*-h- VOID dump_stack_trace(TEXT *fname)
 *
 *      TEXT  *fname    -  File to dump into.
 *
 *    Uses pstack command to dump stack trace to the file named 'fname'.
 */
void dump_stack_trace(TEXT *fname)
{
    FILE *cmd_pipe = NULL;
    FILE *traceback_fp = NULL;
    TEXT cmd[MAX_PNAME];
    TEXT traceback[MAX_PNAME] = "";

/* pstack in linux will be reconsidered */    
#ifdef LINUX_TARGET
    sprintf(cmd, "/usr/bin/pstack %d", getpid());
#else
    sprintf(cmd, "/usr/proc/bin/pstack %ld", getpid());
#endif
    
    traceback_fp = fopen(fname, "a");
    if (!traceback_fp)
        {
        fprintf(stderr, "dump_stack_trace: Cannot open file '%s'\n", fname);
        perror("dump_stack_trace");
        }

    cmd_pipe = popen(cmd, "r");
    if (!cmd_pipe)
        fprintf(stderr, "dump_stack_trace: pstack command failed\n");
    else
        {
        while (fgets(traceback, MAX_PNAME, cmd_pipe) != NULL)		
            fprintf(traceback_fp, "        %s", traceback);
        }
    fprintf(traceback_fp, "\n\n");

    pclose(cmd_pipe);
    fclose(traceback_fp);
}
