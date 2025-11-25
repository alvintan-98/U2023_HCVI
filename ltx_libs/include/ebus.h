/* ebus.h    -   header file for the TC simulator product
**
** Revision History:
**
**  04-05-02    phud    Removed ALIGN_WORD macros from CHAN_INFO struct def.
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.  Removed
**                          DBUS_MBOX_NAME and EBUS_MBOX_NAME, since they are no 
**                          longer needed.
#include <util/ltx_trans_path.h>
**  05-09-94    bkd     Removed Apolloisms.  Added #include of include/rrt.h,
**                          so there are no more "assumptions" of include files
**                          being present.
**  08-01-91    FLB     Changed tmid field of EBUS_HDR to cctm so that TMs can
**                          better mimic the hardware and the TC can handle TM
**                          interrupts in a manner similar to the real system.
**  01-31-90    NDG     Added tm_register structure, and pid to CHAN_INFO              
**  08-16-89    JFS     Added individual constants for TM SIM event counts.
**  06-29-89    JFS     Added DEV_ENT *devp and HEAD_SET_TYPE heads fields to 
**                          chan_info structure.
**  04-26-89    JFS     Original Coding
*/     

#ifndef EBUS_H
#define EBUS_H
  
#include "include/rrt.h"

/* 
** Message structures
*/
typedef struct ebus_hdr
    {
    WORD    cctm;           /*  Who sent message (to TC)            */
    WORD    eoc;            /*  Is this end of chained commands?    */
    WORD    cmd;            /*  What to do; -> structure of data    */
    WORD    aux;            /*  auxiliary command (cookies, tmids)  */
    LCOUNT  len;            /*  size of data following (bytes)      */
    LWORD   sts;            /*  0 => OK, other is error code        */
    } EBUS_HDR;

#define EBUS_HDR_SIZE       (sizeof (EBUS_HDR))
#define EBUS_MSG_DATA_SIZE  1024    /* (formerly mbx_$msg_max) */
#define EBUS_MSG_DATA_MAX   (EBUS_MSG_DATA_SIZE - EBUS_HDR_SIZE)
#define EBUS_CHANNELS       32

typedef struct ebus_msg
    {
    EBUS_HDR    hdr;                        /*  header      */
    BYTE        data[EBUS_MSG_DATA_MAX];    /*  data[len]   */
    } EBUS_MSG;

/* This struct is for maintaining the correspondence between the
 * channels opened for the various simulator processes and the
 * correct TMIDs in the non-simulator world.  It also contains
 * information used to control long data transfers, which may
 * not be continguous strings of records.
 */
typedef struct chan_info
    {
    COUNT           chan;       /*  channel number for this tm         */
    WORD            sts;        /*  current status bits                */
    WORD            hs;         /*  current handshake bits             */
    BYTE           *dst;        /*  pointer to current data sink       */
    LCOUNT          len;        /*  remaining bytes to be transferred  */
    DEV_ENT        *devp;       /*  pointer to resource table record   */
    INT             pid;        /*  process id of this tm              */
    } CHAN_INFO;              

typedef struct tm_register
    {
    INT     pid;     /*  process id of tm         */
    WORD    tm_type; /*  Who sent message (to TC) */
    } TM_REGISTER;

#endif /* EBUS_H */
