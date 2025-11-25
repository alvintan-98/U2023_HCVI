/* dspif.h  - header file for dspif.c, dsp_main.c
 */
/*
 *             Copyright 1986, LTX Corporation, Westwood, MA
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~ 
 *
 *  98-08-06    amit    Increases MAX_DESCRIPTORS to 1024.
 *  98-03-xx    jrm     Modified to support new evxio process(replaces devif)
 *                      and removed reference to DEV_SYSHDR.
 *  98-02-05    alam    Added ENVIF related constants
 *  98-01-27    jrm     Removed unused OBJ_'s, added support for new EVX streams,
 *                      re-ordered objects list to make sense.
 *  97-04-29    ero     SPR 9763: Added SKILL_EVENT
 *  96-04-26    bnk     Added DST_PIF, DST_PIFGPIB, OBJ_PIF, OBJ_PIFGPIB, PIF_EVENT, PIF_GPIB_EVENT.  
 *                      Increased MAX_SOURCES and MAX_RESERVED_OBJ.
 *                      Added pif and pif_gpib to variables 'events' and 'sources'.
 *  03/15/94    dano    Added 'fd' field to struct object.
 *                      Added FDDATA typedef.
 *  02/25/94    dano    Removed mbox and channel portions of struct object.  Replaced
 *                      with a sock_ipc class.
 *  09/18/90    JHP     Added user mailbox type definition for objects 
 */
/*
 *      'object'  - is the unique identifier to all sources and destinations
 *
 *                  In general, the object number is randomly assigned
 *                  when something is "opened".
 * 
 *                  Four objects are pre-defined:
 *
 *                      NET     0
 *                      DSP80   1   (DEV_DSP80)
 *                      EVTC    2   (DEV_EVTC)
 *                      OCS     3   (DEV_OCS)
 *                      IO      4   (DEV_IO)
 *
 *                  Note that for physical devices, by definition, the object
 *                  number is the device number.  
 *                  
 *                  For any assigned objects, the object number consists
 *                  of two bytes:
 *                           --------------------
 *                          |   tag    |   id    | 
 *                           --------------------
 *                  The tag is used to insure that all object numbers assigned
 *                  are unique.  The id is the index into the object table.
 */
#ifndef DSPIF_H
#define DSPIF_H

#include "include/sock_ipc.hxx"
#include "include/nic_defs.h"
#include "mtplib/mtp_endian.hxx"
#include <byteswap.h>

/* cmd queue */

typedef struct c_list C_LIST; 
struct c_list
    {
    C_LIST  *next;
    WORD    source; 
    WORD    dest; 
    WORD    cmd;
    COUNT   head;
    };

/* dsp object definition */

typedef union 
    { 
    WORD    num;            /* 16 bit number for source, dest       */ 
    struct
        {
        /* upper unique part of id              */
        /* index into object table              */
        BITFIELD2
            (
            BYTE    tag,        
            BYTE    id        
            );
        } obj;
    } OBJ_NUM;

typedef struct object   OBJECT;
typedef struct obj_list OBJ_LIST;

struct obj_list
    {
    OBJ_LIST    *next;
    OBJECT      *obj;
    };

DEFINE_LIST(SOCK_IPC*, SOCK_LIST, NULL); /* Define list */

struct object
    {
    COUNT       dst;            // how to dispatch to object                
    WORD        flags;          // flags describing type                  
    OBJ_NUM     obj_num;        // obj_num.obj.id is index to this rec     
    BOOL        attached;       // whether the object is attached         
    FILE        *fp;            // File pointer.
    char        *fileName;      // Points to string containing filename.
    SOCK_IPC    *socket;        // Socket associated w/object             
    INT         fd;             // Socket file descriptor associated w/object
    COUNT       event;          // NET_EVENT, EVTC_EVENT etc                
    OBJ_LIST    *list;          // List if other associated objects       
    C_LIST      *c_list;        // list of cmds waiting for replies       
    VOID        (*cleanup)();   // routine to call when object closed     
    };

typedef enum { openRequest, dataTx, closeRequest } readType;  // Data type.

typedef struct fdData
    {
    COUNT source;
    readType type;
    int object;
    } FDDATA;
                
/* destination types */

#define DST_UNUSED  0       /* unused descriptor                    */ 
#define DST_DSPIF   1       /* command to dspif (DEV_DSPIF)         */  
#define DST_SOCKET  2       /* dspif,                               */
#define DST_IO      3       /* send to io system                    */
#define DST_DLOG    4       /* send to dlog system                  */
#define DST_PIF     5       /* send to pif system                   */
#define DST_PIFGPIB 6       /* send to pif gpib system              */


/* flag descriptions */
                                                                        
#define TYPE_UNDEF  0x0000  /* undefined type                       */
#define TYPE_DSPIF  0x0001  /* command to dspif                     */
#define TYPE_SOCKET 0x0002  /* a socket (net or tc)                 */
#define TYPE_IO     0x0004  /* io routines                          */
#define TYPE_FILE   0x0008  /* file                                 */ 
#define TYPE_PAD    0x0010  /* pad handled by dnif                  */ 
#define TYPE_OCS    0x0020  /* ocs emulator                         */
#define TYPE_SIO    0x0040  /* sio line                             */ 
#define TYPE_DLOG   0x0080  /* Dlog object                          */
#define TYPE_USOCKET  0x0100  /* user socket (treated like file)    */

/* Pre-defined object numbers (device numbers defined in dsp_msg.h) */
 
#define MAX_OBJECTS 128  
          
#define OBJ_NET         0
#define OBJ_DSPIF       DEV_DSPIF
/* this is for the evtc execution thread eTc service */
#define OBJ_EVTC        DEV_TC    /* for EvTC, retain name DEV_TC because a lot of code use it*/
/* this is for the evtc main thread eTcif service, it's not for the old TCIF process, we reuse
   the name TCIF here for simplicity
*/
#define OBJ_TCIF        DEV_TCIF  
#define OBJ_DEVIF       DEV_EVXIO/*jrm*/
#define OBJ_DLOG        DEV_DLOG
#define OBJ_PIF         DEV_PIF
#define OBJ_PIFGPIB     DEV_PIFGPIB
#define OBJ_EV_EXEC     DEV_EV_EXEC
#define OBJ_IO          DEV_IO
#define OBJ_THSIO1_OUT  DEV_THSIO1_OUT
#define OBJ_THSIO1_IN   DEV_THSIO1_IN
#define OBJ_BOOTUP_MSG  DEV_BOOTUP_MSG
#define OBJ_DLIST       DEV_DLIST
#define OBJ_STDOUT      DEV_STDOUT
#define OBJ_STDIN       DEV_STDIN
#define OBJ_OCSIN       DEV_OCSIN
#define OBJ_OCSOUT      DEV_OCSOUT
#define OBJ_STDHDR      DEV_STDHDR
#define OBJ_STDERR      DEV_STDERR
// #define OBJ_SYSHDR      DEV_SYSHDR  //I will hopefully remove this
// #define OBJ_ERRIN       DEV_ERRIN   //I will hopefully remove this
// #define OBJ_ERROUT      DEV_ERROUT  //I will hopefully remove this
#define OBJ_SKILL       DEV_SKILL
#define OBJ_ENVIF_1     DEV_ENVIF_1
#define OBJ_ENVIF_2     DEV_ENVIF_2
#define OBJ_SUM         DEV_SUM     /*jrm*/
#define OBJ_FILE_1      DEV_FILE_1/*jrm*/
#define OBJ_FILE_2      DEV_FILE_2/*jrm*/
#define OBJ_ERROR_TOOL  DEV_ERROR_TOOL
#define OBJ_EVTC_PWRUP  DEV_EVTC_PWRUP
#define OBJ_TCIF_PWRUP  DEV_TCIF_PWRUP

#define MAX_RESERVED_OBJ    (OBJ_TCIF_PWRUP)
#define FIRST_UNDEFINED_OBJ (MAX_RESERVED_OBJ + 1)
   
/* Event numbers (for mailbox event ids) */
                    
#define NET_EVENT       0
/* EVTC_EVENT is the evtc execution thread eTc connection to nicif */
#define EVTC_EVENT      1
#define DEVIF_EVENT     2
#define EVXIO_EVENT     2/*jrm*/
#define DLOG_EVENT      3 
#define PIF_EVENT       4
#define PIF_GPIB_EVENT  5
#define SKILL_EVENT     6
#define ENV_EVENT       7
#define ENVIF_1_EVENT   8
#define ENVIF_2_EVENT   9
/* TCIF_EVENT is the evtc main thread eTcif connection to nicif */
#define TCIF_EVENT      10
#define ANY_EVENT       11
#define MAX_SOURCES     12

#define MAX_DESCRIPTORS 1024  // Arbirtary maximum number of active file descriptors.

/* dspif file names */

//#define DSP_MAIN_FNAME      "dsp_main"
//#define DSP_MAIN_PNAME      "/ltx/com/dsp_main"

//#define DSP_LOG_FILE        "dspif_log"
//#define LOG_FILE_LEN        30000

// Strings containing names of events and sources.  The 'static' modifier
// is there so there are no 'multiple declaration' errors.
static const char *events[]={ "NET_EVENT", "EVTC_EVENT", "EVXIO_EVENT", 
                              "DLOG_EVENT", "PIF_EVENT", "PIF_GPIB_EVENT",
                              "SKILL_EVENT", "ENVISION_EVENT", "ENVIF_1_EVENT",
                              "ENVIF_2_EVENT", "EVTC_MAIN_EVENT", "UNKNOWN_EVENT"  };

static const char *sources[] = { "NET", "EVTC", "EVXIO", "DLOG", "PIF",
                                 "PIF_GPIB", "SKILL", "ENVISION", "ENVIF_1", "ENVIF_2", "EVTC_MAIN", "UNKNOWN"  };

#endif // DSPIF_H







