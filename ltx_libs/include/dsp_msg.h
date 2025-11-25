/* dsp_msg.h - include file defining basic data transmission structures for
 *                 LTX interprocess communication.
 *
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986-1991, LTX Corporation, Westwood, MA.
 *                      All rights reserved.
 */
/* dsp_msg.h  - details the formats used to communicate to ltx processes
 *              using dsp_msg packets
 *
 *
 *  Revision History:
 *
 *  02-03-18    phud    Modified DSP_MSG/DSP_HDR to be a class.
 *  98-03-24    jrm     Added more EVX streams and restored previous order.
 *  98-02-05    alam    Added ENVIF_1 and ENVIF_2
 *  98-01-19    jrm     Removed unused DEV_'s, added support for new EVX streams,
 *                      re-ordered src/dst list to make sense.
 *  97-04-29    ero     SPR 9763: Added DEV_SKILL.
 *  96-04-26    bnk     Added DEV_PIF, DEV_PIFGPIB. Changed DEV_MAX to be DEV_PIFGPIB
 *                      and added pif and pifgpib to variable 'devNames'.
 *  27-Feb-95   dano    Added DEV_NICIF alias.
 *  07-Jul-94   dano    Changed ALIGN_WORD to ALIGN_BYTE for 8-bit types.
 *  08-Jun-94   dano    Added devNames[] and DEV_MAX.
 *  10-Feb-94   judd    Adding struct_* to typedef structs so that gdb
 *                          finds the type definition better.
 *  09-Feb-94   judd    Packing structures for SUN target.
 *  31-Jan-94   judd    Hard-coding HDR_SIZE (i.e., sizeof(DSP_HDR)) to 18 to get
 *                          around HP compiler problems for now.
 *  24-Jan-94   bkd     Changed C++ comments back to C-style comments, because
 *                          this header is sometimes compiled by a C compiler.
 *  27-Aug-93   judd    Added _HP_ALIGN around pragma HP_ALIGN.
 *  11-Jun-93   wendy   Removed hard-coded sizeof(DSP_HDR) in favor of +x switch
 *                         to HP compiler.
 *  10-Jun-93   sherryl Added pragma align push and pop
 *                      Hard coded sizeof(DSP_HDR) until bugs fixed.
 *  10-22-91    sherryl added DLOG_SERVER_MBOX_NAME
 *  12-20-90    jfs     Added #ifndef protection for double inclusion
 *                          and directly included ltx_std.h and head_util.h
 *  06-23-89    FLB     Deleted definitions of head values:
 *
 *                              #define NO_HEAD         0
 *                              #define ALL_HEADS       0
 *                              #define HEAD1           1
 *                              #define HEAD2           2
 *                              #define PICK_HEAD       -1
 *                              #define MAX_HEADS       2
 *                          Needed replacement definitions now exist in head_util.h
 *
 *                              NO_HEAD same
 *                              MAX_HEADS is MAX_HEAD_NUM
 *                              ALL_HEADS is either ALL_LEGAL_HEADS or ALL_VALID_HEADS
 *                                  note that ALL_VALID_HEADS is variable based upon
 *                                  the head_count.
 *                              HEAD1 and HEAD2 are now macro calls ie Head_Set_Of(1)
 *                              PICK_HEAD no longer has any meaning.
 *                      Altered structs DSP_HDR and DSP_MSG such that the head field
 *                          is now of type HEAD_SET_TYPE rather than COUNT since it is
 *                          now used this way by both the TCIF ans the TC to specify
 *                          multiple heads.  Also altered the comments below appropriatly.
 */
/* Command format -- Commands are sent as a header and then
 * data.  If there is too much data to fit in one data block, then subsequent
 * data commands are sent with the extra data.   Each message contains the
 * complete header whether it be command or data.
 *
 *      source      - source of the command -- filled in by the dsp80 on
 *                    each command.  This allows the recipient of any command
 *                    to reply to the source of the command.
 *      dest        - destination of the command.  Must be filled in by the
 *                    sender.  Dest and source are indices into an array of
 *                    of descriptors.  They can refer to files, mcbs, the
 *                    debugger or the tc.
 *      cmd         - command to execute, see list below
 *      head        - most commands have a set of heads associated with them.
 *                    The sender should set the heads to whatever is appropriate
 *      status      - reply status returned with all replies
 *      len         - amount of data in this message
 *      eoc         - eoc is YES if this is the last buffer of a command
 */

#ifndef DSP_MSG_H
#define DSP_MSG_H
#include <stdio.h>
#include <string.h>

#include "include/ltx_std.h"
#include "include/head_util.h"


#ifdef _HP_ALIGN
#pragma HP_ALIGN DOMAIN_WORD PUSH
#endif /* _HP_ALIGN */


/*
 * For code compiled by a C++ compiler, define DSP_HDR as
 * a class.  Otherwise, define it as a C struct.
 *
 * Note: this will be the only version used in the new process model.
 *
 */
#ifdef __cplusplus

class DSP_HDR {
  public:
    LWORD           status;   /* reply status                        */
    OLD_BOOL        eoc;      /* end of command indicator            */
    WORD            head;     /* set of heads for command            */
    WORD            source;   /* source of command (to help replies) */
    WORD            dest;     /* destination of the command          */
    WORD            cmd;      /* command to execute                  */
    WORD            len;      /* length of this block                */
    WORD            padding;  /* add a padding to make it natually aligned to avoid UMR error */
    
    /* Default constructor */
    DSP_HDR (LWORD status_i = 0, OLD_BOOL eoc_i = 0, WORD head_i = 0,
             WORD source_i = 0, WORD dest_i = 0, WORD cmd_i = 0,
             WORD len_i    = 0) :
        status(status_i),
        eoc(eoc_i),
        head(head_i),
        source(source_i),
        dest(dest_i),
        cmd(cmd_i),
        len(len_i),
        padding(0) //avoid UMR
        {
        }
    
    /* Overloaded assignment operator */
    DSP_HDR& operator=(const DSP_HDR &right)
        {
            if (this != &right)
            {
                status = right.status;
                eoc    = right.eoc;
                head   = right.head;
                source = right.source;
                dest   = right.dest;
                cmd    = right.cmd;
                len    = right.len;
            }
            return *this;
        }

    ~DSP_HDR() {} //destructor does not do anything
};

#else /* not C++ */

#if defined TCOS || defined TCROM

/* The TCOS uses this older version of the dsphdr struct.  The ROMS in
 * the TC assume this structure.  The conversion is done at the vme_drvr
 * level in the tcif, in both directions.
 */
typedef struct struct_DSP_HDR {
    WORD            source ;         /* source of command (to help replies)  */
    WORD            dest   ;         /* destination of the command           */
    WORD            cmd    ;         /* command to execute                   */
    WORD            head   ;         /* set of heads for command             */
    LWORD           status ;         /* reply status                         */
    WORD            len    ;         /* length of this block                 */
    BOOL            eoc    ;         /* end of command indicator             */
    } DSP_HDR;

#else  /* Not tc.blf build */

typedef struct struct_DSP_HDR {
    LWORD         status ;         /* reply status                         */
    BOOL          eoc    ;         /* end of command indicator             */
    WORD          head   ;         /* set of heads for command             */
    WORD          source ;         /* source of command (to help replies)  */
    WORD          dest   ;         /* destination of the command           */
    WORD          cmd    ;         /* command to execute                   */
    WORD          len    ;         /* length of this block                 */
} DSP_HDR;

#endif /* #if defined TCOS || defined TCROM */
#endif /* #ifdef __cplusplus */

typedef struct struct_DBG_DSP_MSG {
    DSP_HDR         *hdr;
    LWORD           cmd_len;
    WORD            cmd_count;
}DBG_DSP_MSG;

#define MBX_MSG_MAX 1024
/*
** Hard code HDR_SIZE because the C++ front end is unable to
** determine the correct value of sizeof(DSP_HDR).
** HP support call number: A3185018(Original) and A3266455.
** We are now using the +x... option with the HP compiler so this
** should work now.
*/
/* Note that because both DSP_HDR and DSP_MSG are not natually aligned, don't
   use sizeof () on them
*/
/*#define HDR_SIZE 18*/
#define HDR_SIZE sizeof (DSP_HDR) /* use natural alignment */
#define MSG_SIZE 1024  /* this needs to be sizeof(DSP_MSG) */
#define MAX_MBUF    (MBX_MSG_MAX - HDR_SIZE)
#define MAX_MBUF_32BIT_ALIGN    ( MAX_MBUF - (MAX_MBUF % sizeof(LWORD)))
#define MAX_MSG_Q  10


/*
 * For files compiled by a C++ compiler, define DSP_MSG as
 * a class.  Otherwise, define it as a C struct.
 */
#ifdef __cplusplus

class DSP_MSG : public DSP_HDR {
public: 
    BYTE data[MAX_MBUF];      /* actual data */     

    /* Default constructor */
    DSP_MSG (LWORD status_i = 0, OLD_BOOL eoc_i = 0, WORD head_i = 0,
             WORD source_i = 0, WORD dest_i = 0, WORD cmd_i = 0,
             WORD len_i    = 0, BYTE *buff = 0);

    /* Overloaded assignment operator */
    DSP_MSG& operator=(const DSP_MSG &right);
    
    /* Overloaded assignment operator */
    DSP_MSG& operator=(const DSP_HDR &right);

    ~DSP_MSG() {}
    
};

#else  /* Not C++ */

#if defined TCOS || defined TCROM
/* The TCOS uses this older version of the dsphdr struct.  The ROMS in
 * the TC assume this structure.  The conversion is done at the vme_drvr
 * level in the tcif, in both directions.
 */
typedef struct struct_DSP_MSG {
    WORD            source         ; /* source of command (to help replies)  */
    WORD            dest           ; /* destination of the command           */
    WORD            cmd            ; /* command to execute                   */
    WORD            head           ; /* set of heads for command             */
    LWORD           status         ; /* reply status                         */
    WORD            len            ; /* length of this block                 */
    BOOL            eoc            ; /* end of command indicator             */
    BYTE            data[MAX_MBUF] ; /* actual data                          */
    } DSP_MSG;

#else

typedef struct struct_DSP_MSG
{
    LWORD         status         ; /* reply status                         */
    BOOL          eoc            ; /* end of command indicator             */
    WORD          head           ; /* set of heads for command             */
    WORD          source         ; /* source of command (to help replies)  */
    WORD          dest           ; /* destination of the command           */
    WORD          cmd            ; /* command to execute                   */
    WORD          len            ; /* length of this block                 */
    BYTE          data[MAX_MBUF] ; /* actual data                          */
} DSP_MSG;

#endif /* #if defined TCOS || defined TCROM */
#endif /* #ifdef __cplusplus */

/* use MSG_SIZE instead of sizeof(DSP_MSG) for size - although they are the same here*/
#define MESSAGE_SIZE MSG_SIZE	/* used for debugging in sock_ipc.cxx, or use sizeof(DSP_MSG)*/

#ifdef _HP_ALIGN
#pragma HP_ALIGN POP
#endif /* _HP_ALIGN */

/* Possible sources and destinations -- Destinations larger than
 * these are indices into an array of stream or mailbox identifiers.
 */

/* IMPORTANT NOTE - If you add to the above list, also add an appropriate
   entry in the getDSP_MSGDeviceName() function below. */

/* IMPORTANT NOTE - DO NOT RE-ORDER THIS LIST, ONLY APPEND TO IT.*/

#define DEV_DSPIF       1
#define DEV_NICIF       1
#define DEV_TC          2 /* for EvTC, 3 is available now */
#define DEV_TCIF        3 /* should be removed, temporarily remain here for compile */
#define DEV_DEVIF       4 
#define DEV_EVXIO       4
#define DEV_FILE_1      5 /* Used to be DEV_NETVAR */
#define DEV_IO          6 
#define DEV_STDIN       7 /* Merged with OCSIN */
#define DEV_STDOUT      8 
#define DEV_STDHDR      9 
#define DEV_SYSHDR      10
/* #define DEV_ERRIN       11  UNUSED */
#define DEV_STDERR      12 /* Used to be DEV_ERROUT */
/* #define DEV_OCS         13  UNUSED */
#define DEV_OCSOUT      14
#define DEV_OCSIN       7  /* Merged with STDIN */ 
#define DEV_DLOG        16
#define DEV_THSIO1_OUT  17 /* Used in tc/io_mgr.c */
#define DEV_THSIO1_IN   18
#define DEV_FILE_2      19 /* Used to be DEV_NETCMD */
#define DEV_PIF         20
#define DEV_PIFGPIB     21
#define DEV_SKILL       22
#define DEV_EV_EXEC_H1  23 /* this should be removed later */
#define DEV_CADENCE_H1  24
#define DEV_BOOTUP_MSG  25
#define DEV_DLIST       26
#define DEV_ENVIF_1     27
#define DEV_ENVIF_2     28
#define DEV_SUM         29 /*ENVISION I/O STREAM*/
#define DEV_WMAP        30 /*ENVISION I/O STREAM*/
#define DEV_CHRTZ       31 /*ENVISION I/O STREAM*/
#define DEV_EXTVALIDATION    32 /*ENVISION I/O STREAM*/
#define DEV_HWT         33 /*ENVISION I/O STREAM*/
#define DEV_EV_DLOG     34 /*ENVISION I/O STREAM*/
#define DEV_DLUSER      35 /*ENVISION I/O STREAM*/
#define DEV_ERROR_TOOL  36
#define DEV_INTERRUPT_DAEMON 37
#define DEV_EIM_PROC    38
#define DEV_EV_EXEC_H2  39
#define DEV_CADENCE_H2  40
#define DEV_EVTC_PWRUP  41
#define DEV_FAPROC	42
#define DEV_TCIF_PWRUP  43
#define DEV_CGEM	44
#define DEV_MAX         46

#if defined(_LTX_CXX)

inline const TEXT *getDSP_MSGDeviceName(int device)
    {
    static const char *deviceNames[DEV_MAX] = {
        "BAD DEV", "Nicif", "EvTc", "BAD DEV", "Evxio", "File 1", "IO", "STD/OCSIN",
        "STDOUT", "STDHDR", "SYSHDR", "UNUSED", "STDERR", "UNUSED",
        "OCSOUT", "UNUSED", "Dlog", "THSIO1_OUT", "THSIO1_IN", "File 2",
        "Pif", "Pifgpib", "SkillNicif", "Ev_Exec_H1", "Cadence_h1", "BOOTUP",
        "DLIST", "ENVIF_1", "ENVIF_2", "EV_Summary", "EV_Wmap",
        "EV_Chrtzn", "EXTVALIDATON", "EV_HWTool", "EV_Dlog", "EV_UDlog",
        "ErrorTool", "Interrupt Daemon", "EIM_PROC", "EV_Exec_H2", "Cadence_h2", "FAPROC",
    	"TCIFPwrup", "CGem" };

    static char buff[16];
    if (device >= DEV_MAX || deviceNames[device] == NULL)
        {
        sprintf(buff, "%d", device);
        return ((TEXT*)buff);
        }
    else
        return ((TEXT*)deviceNames[device]);
    }

// Will translate a head number into the appropriate Ev_Exec device.
// The head should be specified in Westwood style (i.e. 1 or 2).
inline COUNT getEvExecDev(INT/* ihead*/)
    {
    return (DEV_EV_EXEC_H1);
    }

// Will translate a head number into the appropriate Cadence ("Led Server") device.
// The head should be specified in Westwood style (i.e. 1 or 2).
inline COUNT getCadenceDev(INT /*ihead*/)
    {
    return (DEV_CADENCE_H1);
    }

#endif /* _LTX_CXX */

/* DSP_DATA is for back compatibility for CMD_DATA in cmds.h */

#define DSP_DATA    1

/* DSP_OK is for back compatibility for STS_OK in status.h */

#define DSP_OK      0

#endif /* DSP_MSG_H */
