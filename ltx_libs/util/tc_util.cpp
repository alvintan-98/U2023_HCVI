/*
**      This source file is the property of LTX Corporation.
**              Copyright 1987-1994, LTX Corporation.
**
**  tc_util.c   --   Utility routines used by the TC to be used in
**                   the TCOS as well as the Simulator.
**
** Revision History:
**                                                 
**  03-21-95    bkd     Moved back to UTIL because SERVICE subsystem also needs this
**                          file.
**  06-14-94    bkd     Moved from UTIL subsystem to TC subsystem, since this 
**                          is the only place these are used.
**  08-20-92    tga     Added "isupper" check before doing "tolower" in cmpstr().
**  12-05-91    FLB     Moved routine cmpstr to here from ../tc_drivers/fiolib.c 
**                          because it more logically belongs here.
**  11-21-91    FLB     Changed routines clear_lword and clear_word
**                          to accept LCOUNT rather than INT for their len
**                          argument because it is easier and safer to pass.
**                      Changed cpb and cpw to accept (VOID *) for src and dst
**                          to make things easier to pass.
**  11-20-91    FLB     Moved routine wcp to here from ../tc/tc_io_mgmt.c because
**                          the other copy routines are here.
**  11-19-91    FLB     Changed cpb and cpw to accept their len argument as a LCOUNT
**                          rather than a COUNT because callers generally don't know
**                          how much they are copying.
**                          Also changed them to allow overlapping src & dst areas.
**  09-09-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
**  07-26-89    JFS     Removed sts_txt() and tc_copyright_txt to separate files
**                          for better binding, and removed unnecessary includes.
**  06-23-89    FLB     Added include of file head_util.h since it is now required
**                          by dsp_msg.h.
**                      Changed from including <ltx_std.h> to including "include/ltx_std.h"
**                          to ensure that the file under configuration control is used.
*/

#include <stdio.h>
#include <ctype.h>
#include "include/tc_util.h"

/* 
** 'bit' is an array of lword masks which has the bit corresponding to its index set.
** Bits are numbered from 1.  (This is used to avoid bit shifting.)
*/
LWORD bit [33] = 
    {
    0x00000000,
    0x00000001, 0x00000002, 0x00000004, 0x00000008,
    0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800,
    0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000,
    0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000,
    0x10000000, 0x20000000, 0x40000000, 0x80000000
    } ;


/*-h- VOID show_ap (ap, txt)
**
**      WORD *ap ;              - action packet pointer
**      TEXT *txt ;             - textual description
**
**  Prints out action packet.
**  The first word of an action packet is the total length of the
**  action packet which includes the length field, the opcode,
**  the data and the end-of-packet opcode.
**
**  This routine prints out the description, the action packet
**  length and then the whole action packet.
*/
VOID show_ap(WORD *ap, const char *txt)
    {
    WORD len ;
    COUNT n ;

    len = *ap ;

    printf ("%s:  Action packet.\n", txt) ;
    printf ("\tlength in words: %d\n", len) ;
    printf ("\tap (in hex):") ;

    for (n = 0 ; n < len ; n++)
        {
        if (!(n % 10))
            printf ("\n\t\t") ;
        printf ("%04x ", *ap++) ;
        }

    printf ("\n") ;
    }


/*-h- WORD *cpw (len, src, dst)
**
**      LCOUNT len ;             - number of bytes to move
**      VOID  *srce ;            - pointer to source
**      VOID  *dest ;            - pointer to destination
**
**  Copies data from source to destination by words.  
**  The length is word-alligned and the copy is done by words.
**  Returns pointer to next word in the destination area after the data.
*/
WORD *cpw (LCOUNT len, VOID *srce, VOID *dest)
    {
    FAST WORD   *src = (WORD *)srce;
    FAST WORD   *dst = (WORD *)dest;
    FAST WORD   *rdest ;

    len = (len + 1) >> 1 ;

    if (dst < (src + len))
        {
        src += (len - 1);
        dst += (len - 1);
        rdest = dst + 1;

        while (len != 0)
            {
            *dst-- = *src--;
            --len;
            }
        }
    else
        {    
        while (len != 0)
            {
            *dst++ = *src++;
            --len;
            }
        rdest = dst;
        }
    return (rdest) ;
    }


/*-h- WORD *clear_word (ptr, len)
**
**      WORD   *ptr ;     - data to be cleared
**      LCOUNT  len ;     - number of words to clear
**
**  Clears out specified area and returns pointer to it.
*/
WORD *clear_word (WORD *ptr, FAST LCOUNT len)
    {
    FAST WORD *p ;

    p = ptr ;
    while (--len >= 0)
        *p++ = 0 ;
    return (ptr) ;
    }

