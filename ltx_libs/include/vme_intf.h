/* vme_intf.h - contains structure used to communicate between the tc
 *              and the sparc_nic
 *
 *             Copyright 1986, LTX Corporation, Westwood, MA
 *
 *  Revision History:
 *  
 *  95-03-27    rjn     created
 */

#ifndef VME_INTF_H
#define VME_INTF_H    
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/dsp_msg.h"
#include "include/addr.h"

#define VME_CMD_SIZE    2   /* number of bytes in vme tc-tcif-tc command */
#define TC_BUFF_SIZE (sizeof(DSP_MSG)+ sizeof(LWORD))/sizeof(LWORD) /*num full lwords*/

#define TC_BUFF_ADDRESS_PTR ENET_RINGS /* location of VME_CONTROL structure in tc mem */

/* interrupt vectors for TCIF-TO-TC interrupts */
#define TCIF_TX_REQ     0xd0    
#define TCIF_RX_DONE    0xd1
#define TCIF_TX_CMD     0xd2
                                                        
/* */
#define MAX_TC_FDS  8   /* maximum number of file descriptors associated with the */
                        /* TC and the vme bus stuff */
#define VME_ACCEPT  0   /* array index into tc_fds array (see tcif/vme_drvr.c) */
#define VME_REJECT  1
#define VME_DONE    2
#define VME_REQ     3
#define VME_CMD     4
#define VME_SCV64   5
#define VME_24D32   6
#define TC_SERIAL_RESET   7

extern INT tc_fds[MAX_TC_FDS];

/* define interrupt flags in tc_stat (see tcif/vme_drvr.c) */

#define VME_ACCEPT_INT  0x1
#define VME_REJECT_INT  0x2
#define VME_DONE_INT    0x4
#define VME_REQ_INT     0x8
#define VME_CMD_INT     0x10


/* ioctl commands */
#define VME_RESET_TX_BUSY   1 /* called by vme_send_msg before transfer */
#define VME_SET_TX_BUSY     2 /* called by TC_RX_ACCEPT, TC_RX_REJECT & TC_RX_DONE
                                 interrupt functions */
#define VME_GET_TX_FLAG     3 /* called by vme_send_msg to determine when tc
                                 has accepted data */

/* vme TC to TCIF interrupt types set in ioctl VME_GET_FLAG command */
#define VME_MSG_ACCPT_INT   1
#define VME_MSG_REJ_INT     2
#define VME_MSG_DONE_INT    3

typedef struct
    {
    char * tc_rx_data_buff;
    char * tc_tx_data_buff;

/*    char   tc_rx_cmd_buff[VME_CMD_SIZE];
 *    char   tc_tx_cmd_buff[VME_CMD_SIZE];
 */
    LWORD    tc_rx_cmd;
    LWORD    tc_tx_cmd;

    }VME_CONTROL;

struct  tc_int_status
    {
    INT     count;              /* number of tc interrupts to process */
    BOOL    accept_int;         /* TC_RX_ACCEPT interrupt pending */
    BOOL    done_int;           /* TC_RX_DONE interrupt pending */
    BOOL    reject_int;         /* TC_RX_REJECT interrupt pending */
    BOOL    req_int;            /* TC_TX_REQ interrupt pending */
    BOOL    cmd_int;            /* TC_TX_CMD interrupt pending */
    };
#endif









