/* mbx.h  - header file for mbx mailbox system
 */
/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 */
/*
 *  Revision History: 
 *      91-12-06    jfs     - corrected prototypes for functions taking MBX_RTN
 *                            and returning MBX_RTN.
 *      12-2-91     Blitz   - changed MBX_RTN typedef and prototype for
 *                            mbx_set_client_closed:  removed stars
 *      11/09/91    REC     - Fixed MBX_RTN function pointer type to indicate a parameter
 *      11/08/91    REC     - added else-clause for non-ansi prototypes.
 *      11/07/91    pk      - include /usr/include/apollo/mbx.h instead of
 *                              /sys/ins/mbx.ins.c
 *      04/17/91    judd    - Ansi-ifying the source.
 *      03/29/90    NDG+ALB - Change MBX_STACK ; make fields pointers to functions
 *                               MBX_RTN client_closed;
 *                               MBX_RTN server_closed;
 *      08/23/88    Dick    - added mbx_close_ncb ()
 *      04/27/88    Dick    - added function IMPORTs
 */
 
#ifndef MBX_H 
#define MBX_H 

#include <util/ltx_trans_path.h>
#include "include/apollo_setjmp.h"

#ifndef mbx_$module_code
#include <apollo/mbx.h>
#endif

#define MBX_SMSG            mbx_$server_msg_t 

#define MBX_MSG_LEN         sizeof (MBX_MSG)
#define MBX_SMSG_LEN        sizeof (MBX_SMSG)   
#define MBX_SMSG_HDR_LEN    sizeof (mbx_$msg_hdr_t)
 
/* Msg types */
           
#define MBX_NO_MSG      0 
#define MBX_BAD_MSG     1
#define MBX_DATA_MSG    2
#define MBX_OPEN_MSG    3
#define MBX_CLOSE_MSG   4
       
/* ID defines */                     
#define MBX_FIRST_ID    1
#define MBX_MAX_IDS     128 
#define MBX_TMP_ID      (MBX_MAX_IDS + 1)
#define MBX_NO_CHANNEL  0 
#define MBX_NO_STREAM   -1
                            
/* type flags */
                      
#define MBX_UNUSED      0x00
#define MBX_SERVER      0x01       
#define MBX_CLIENT      0x02
#define MBX_USED        0x04
#define MBX_STREAMS     0x08    /* clients using stream calls ?     */
#define MBX_CHANNEL     0x10    /* Open channel of a server         */

#ifndef MBOX
#define MBOX        char
#endif

#define MBX_ID      COUNT 

/* MBX data for push, pop stack */
                              
#define MBX_STACK_SIZE      10
#define MBX_DEFAULT_VALS    1
#define MBX_CURRENT_VALS    2
                              
/* 
 * Notes on slist
 *
 *      Slist is a list of the entries in mbx_tab for all server mailboxes.
 *      Slist.clist is a list of all the channels for each mailbox.
 *
 *      When a server message is received, the mbx_id for that message
 *      is returned to the user.  Since mbx_id depends on both the mailbox
 *      and the mailbox channel, slist provides a means of looking up
 *      mbx_id given the mailbox and its channel.
 */

#define MBX_BAD_ID          0x0001
#define MBX_BAD_ID_M        "invalid mailbox id (ltx/mbx)" 

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

        
/* user definitions */

typedef VOID (*MBX_RTN)(MBX_ID mbx_id, ...);

typedef struct
    {
    BYTE    data[1024];
    } MBX_MSG;

typedef struct mbx_slist MBX_SLIST;      /* see not below */

typedef struct
    {
    LWORD       flags;      /* MBX_SERVER or MBX_CLIENT                     */
    MBX_ID      mbx_id;     /* Id of this record                            */
    TEXT        *name;      /* Pathname of this mailbox                     */
    MBOX        *mbox;      /* apollo mailbox id                            */
    COUNT       channel;    /* mailbox channel if server                    */
    MBX_ID      svr_id;     /* if server channel, id of initial server rec  */
    IOS_ID      sid;        /* stream id if using streams                   */
    EC2_PTR     ec;         /* associated event count                       */
    MBX_SLIST   *srec;      /* this record in svr_list                      */
    MBX_SLIST   *crec;      /* clist record in slist->clist                 */
    } MBX_DEF;

typedef struct mbx_slist
    {
    MBX_SLIST   *next;
    MBX_DEF     *mbx;       /* record in mbx_tab                    */
    MBX_SLIST   *clist;     /* list of all channels for mbx->mbox   */   
    }; 

typedef struct
    {
    LWORD       flags;
    MBX_ID      mbx_id;
    TEXT        name[256 + 1];
    MBOX        *mbox;    
    COUNT       channel;
    MBX_ID      svr_id;
    IOS_ID      sid;     
    EC2_PTR     ec;  
    } MBX_INFO; 

typedef struct
    { 
    WORD    type;           /* MBX_DEFAULT_VALS, MBX_CURRENT_VALS   */
    INT     *close_jmp;
    MBX_RTN client_closed;
    MBX_RTN server_closed;
    } MBX_STACK;


/* Exported Functions */ 

/* Initialization Routines */

#ifdef _LTX_PROTOTYPES

extern MBX_ID   mbx_create       (TEXT *name, COUNT size, COUNT channels, ASTAT *status ); 
extern MBX_ID   mbx_create_retry (TEXT *name, COUNT size, COUNT channels, ASTAT *status ); 
extern MBX_ID   mbx_open         (TEXT *name, COUNT retries, ASTAT *status );
extern MBX_ID   mbx_open_msg     (TEXT *name, COUNT retries, BYTE *msg, LCOUNT len, ASTAT *status );
extern EC2_PTR  mbx_get_ec       (MBX_ID mbx_id);
                                                               
extern VOID     mbx_set_client_closed   (MBX_RTN rtn );
extern VOID     mbx_set_server_closed   (MBX_RTN rtn );
extern MBX_RTN  mbx_get_client_closed   ( VOID );
extern MBX_RTN  mbx_get_server_closed   ( VOID );

extern VOID     mbx_set_close_jmp       (jmp_buf close_jmp );
extern VOID     mbx_clr_close_jmp       ( VOID );

/* Mailbox usage (Get, Put) */

extern VOID     mbx_accept_open   (MBX_ID mbx_id, BOOL accept, ASTAT  *status );
extern VOID     mbx_close         (MBX_ID mbx_id, ASTAT *status );
extern VOID     mbx_close_ncb     (MBX_ID mbx_id, ASTAT *status );
extern COUNT    mbx_cond_get_rec  (MBX_ID mbx_id, MBX_SMSG *buf, LCOUNT *len, MBX_ID *src_id, ASTAT  *status);
extern COUNT    mbx_cond_get_srec (MBX_ID mbx_id, MBX_SMSG *buf, LCOUNT *len, MBX_ID *src_id, ASTAT  *status); 
extern VOID     mbx_get_rec       (MBX_ID mbx_id, MBX_SMSG *buf, LCOUNT *len, ASTAT *status); 
extern VOID     mbx_get_srec      (MBX_ID mbx_id, MBX_SMSG *buf, LCOUNT *len, ASTAT *status); 
extern VOID     mbx_put_rec       (MBX_ID mbx_id, MBX_SMSG *buf, LCOUNT len, ASTAT *status ); 
extern VOID     mbx_put_srec      (MBX_ID mbx_id, MBX_SMSG *buf, LCOUNT len, ASTAT *status); 

/* Other */

extern MBX_DEF  *mbx_def        (MBX_ID mbx_id);
extern BOOL     mbx_id_id       (MBX_ID mbx_id ); 
extern TEXT     *mbx_mtyp_text  (COUNT typ );
extern VOID     mbx_get_info    ( MBX_ID mbx_id, MBX_INFO *mbx_info ); 
extern VOID     mbx_push        ( VOID );
extern VOID     mbx_pop         ( VOID );


#else

        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */

extern    VOID mbx_accept_open ();
extern    VOID mbx_close ();
extern    VOID mbx_close_ncb ();
extern    MBX_ID mbx_create ();
extern    MBX_ID mbx_create_retry ();
extern    MBX_ID mbx_create_retry_n ();
extern    MBX_ID mbx_open ();
extern    MBX_ID mbx_open_msg ();
extern    EC2_PTR mbx_get_ec ();
extern    COUNT mbx_cond_get_rec ();
extern    COUNT mbx_cond_get_srec ();
extern    VOID mbx_get_rec ();
extern    VOID mbx_get_srec ();
extern    VOID mbx_put_rec ();
extern    VOID mbx_put_srec ();
extern    MBX_DEF *mbx_def ();
extern    BOOL mbx_id_ok ();
extern    TEXT *mbx_mtyp_text ();
extern    VOID mbx_get_info ();
extern    VOID mbx_set_close_jmp ();
extern    VOID mbx_clr_close_jmp ();
extern    VOID mbx_set_client_closed ();
extern    MBX_RTN *mbx_get_client_closed ();
extern    VOID mbx_set_server_closed ();
extern    MBX_RTN *mbx_get_server_closed ();
extern    VOID mbx_push ();
extern    VOID mbx_pop ();


#endif /* _LTX_PROTOTYPES */

#ifdef  _LTX_CXX
    }
#endif /* _LTX_CXX */

#endif /* MBX_H */

