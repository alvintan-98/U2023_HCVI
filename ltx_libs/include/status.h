/* status.h  - system header defining subsystem status codes used by all
**             other status codes.
**
**             Copyright 1986 - 1998, LTX Corporation, Westwood, MA
**
** Revision History:
**
**  00-07-18    dlr     Added RFMP_STS
**  98-05-06    cheil   Added MCLK_STS for mclk driver
**  97-09-11    pk      Add PPC603_STS
**  97-07-30    pk      Add RF3G_STS
**  98-03-24    jrm     Added EVXIO_STS.
**  96-10-15    gjr     Added INVENTORY_STS for inventory routines
**  96-08-14    ctucker Added AWS_STS for aws driver.
**  96-04-26    bnk     Added PIF_STS.
**  95-08-02    bkd     Added TMUX_STS for new TMUX tc driver.
**  12-19-91    sherryl added comment that value of STS_BAD_STS must be identical to the
**                          value of DL_INTERNAL_ERROR in the file dlog_access.h
**  11-14-91    SKIP    ANSI TASK FORCE
**  05-29-91    pk      Added subsystem PVI 
**  04-03-91    JHP     Added subsystem DLC for new dlog system errors
**  02-12-91    JHP     Added subsystem CPPLIB for classlib errors
**  01-16-91    jfs     Added subsystem CEX for LTX Command EXec.
**  10-23-90    JHP     Added subsystem UNIX_STS for unix error codes
**  12-19-89    FLB     Moved the definitions for QUEUE_WHILE_RUNNING, FORCE_COMMAND
**                          and LONG_TIMEOUT to file cmd_sts.h where they more logically
**                          belong.  This is so that users can be forced to use them
**                          so as to allow the result of their use to be dumped
**                          properly when debugging the system.
**                      Added STE_STS so that System Test Engineering would be able to
**                          become co-resident with the remainder of the system software
**                          in the future.
**  08-28-89    blk     - Added LASER_STS
**  04-27-89    JTM     - Added PMGR_STS
**  10-14-88    Dick    - added a module code for DLIST_STS
*/

#ifndef STATUS_H 
#define STATUS_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif

    
/* Subsystem codes for status.  These should be part of status numbers
 * to guarantee their uniqueness.  The status in dsp_msg looks like the
 * Apollo status codes with a fixed subsystem
 *
 *                   ----------------------
 *                  |f|subs|modc|error code|
 *                   ----------------------
 *
 *      f       - fail      - always 0
 *      subs    - subsystem - always 7f                     (defined here)
 *      modc    - module    - module code (TC, DSP, ... )   (defined here)
 *      error   - error     - error code
 */
                    
#define LTX_SUBSYS      0x7f000000 
#define SUBSYS_MASK     0x7f000000
#define S_MODULE_MASK   0x7fff0000

/* For all Open Platform status codes, 0x7E000000 is used for LTX_EXTM_STS */

#define LTX_EXTM_STS	0x7e000000
#define EXTM_S_MODULE_MASK 0x00fff000
#define EXTM_ERROR_MASK	0x00000fff
#define EXTM_MAX_RESERVED	100
#define EXTM_MAX_ERROR_CODE	2048

  /* for CX instruments, 0x7d000000 is used to report status msg*/
#define LTX_EXTM_CX_STS 0x7d000000

#define ANY_STS             (LTX_SUBSYS + 0x00000000) 
#define CMD_STS             (LTX_SUBSYS + 0x00010000)   /* Non-zero status with cmd */
#define DSP_STS             (LTX_SUBSYS + 0x00020000)
#define TCIF_STS            (LTX_SUBSYS + 0x00030000)
#define TC_STS              (LTX_SUBSYS + 0x00040000)
#define DBG_STS             (LTX_SUBSYS + 0x00050000)
#define IO_STS              (LTX_SUBSYS + 0x00060000)
#define TRP_STS             (LTX_SUBSYS + 0x00070000)   /* Trap Status Codes        */
#define MATH_STS            (LTX_SUBSYS + 0x00080000)  
#define EXC_STS             (LTX_SUBSYS + 0x00090000)   /* Exception Status Codes   */
#define INTP_STS            (LTX_SUBSYS + 0x000a0000)   /* Interpretor Status Codes */
#define PM_STS              (LTX_SUBSYS + 0x000b0000)   /* Pacemaker                */
#define TM_STS              (LTX_SUBSYS + 0x000c0000)   /* General TM Status Codes  */
#define AP_STS              (LTX_SUBSYS + 0x000d0000)   /* Analog Pin               */
#define MS_STS              (LTX_SUBSYS + 0x000e0000)  
#define VP_STS              (LTX_SUBSYS + 0x000f0000)   /* Vector Processor Codes   */
#define UTM_STS             (LTX_SUBSYS + 0x00100000)   /* User TM driver Codes     */ 
/* gap */
#define GLB_STS             (LTX_SUBSYS + 0x00120000)   /* Global driver codes      */
#define DLOG_STS            (LTX_SUBSYS + 0x00130000)   /* Data Logging             */
#define PH_STS              (LTX_SUBSYS + 0x00140000)   /* Ph control               */
#define DPS_STS             (LTX_SUBSYS + 0x00150000)   /* Device Power Supply      */
#define TMU_STS             (LTX_SUBSYS + 0x00160000)   /* Time measurement         */
#define THM_STS             (LTX_SUBSYS + 0x00170000)   /* TH Matrix                */
#define EE_STS              (LTX_SUBSYS + 0x00180000)   /* Eeprom routines          */
#define ADMIN_STS           (LTX_SUBSYS + 0x00190000)   /* Network administration   */
#define MONIT_STS           (LTX_SUBSYS + 0x001a0000)   /* Monit and monit_svr      */
#define SYNC_STS            (LTX_SUBSYS + 0x001b0000)   /* Sync Panel               */
#define DUT_STS             (LTX_SUBSYS + 0x001c0000)   /* Mux-to-dut               */
#define NCMD_STS            (LTX_SUBSYS + 0x001d0000)   /* Network Commands proc    */
#define GPIB_STS            (LTX_SUBSYS + 0x001e0000)   /* GPIB (all)               */
#define CBITS_STS           (LTX_SUBSYS + 0x001f0000)   /* Cbits-64                 */
#define DP_STS              (LTX_SUBSYS + 0x00200000)   /* Digital Pin              */
#define DLIST_STS           (LTX_SUBSYS + 0x00210000)   /* Dlist                    */
#define PMGR_STS            (LTX_SUBSYS + 0x00220000)   /* Pattern Manager          */
#define SIM_STS             (LTX_SUBSYS + 0x00230000)   /* TM/EBUS Simulator        */
#define LASER_STS           (LTX_SUBSYS + 0x00240000)   /* Laser                    */
#define STE_STS             (LTX_SUBSYS + 0x00250000)   /* System Test Engineering  */
#define UNIX_STS            (LTX_SUBSYS + 0x00260000)   /* unix errors, error code from errno */
#define CEX_STS             (LTX_SUBSYS + 0x00270000)   /* LTX Command EXecutor     */
#define CPPLIB_STS          (LTX_SUBSYS + 0x00280000)   /* Class lib errors         */
#define DLC_STS             (LTX_SUBSYS + 0x00290000)   /* New dlog/dlist errors    */
#define PVI_STS             (LTX_SUBSYS + 0x002a0000)   /* New PVI driver           */
#define TMUX_STS            (LTX_SUBSYS + 0x002b0000)   /* TMUX                     */
#define PIF_STS             (LTX_SUBSYS + 0x002c0000)   /* PIF                      */
#define AWS_STS             (LTX_SUBSYS + 0x002d0000)   /* AWS                      */
#define INVENTORY_STS       (LTX_SUBSYS + 0x002e0000)   /* Inventory                */
#define EVX_STS             (LTX_SUBSYS + 0x002f0000)   /* Cadence - enVision RPC   */
#define EVXIO_STS           (LTX_SUBSYS + 0x00300000)   /* evxio sts codes          */
#define RF3G_STS            (LTX_SUBSYS + 0x00310000)   /* RF3G system driver       */
#define PPC603_STS          (LTX_SUBSYS + 0x00320000)   /* PPC603 base board driver */
#define SMS_STS             (LTX_SUBSYS + 0x00330000)   /* SMS                      */
#define SMS_DIST_STS        (LTX_SUBSYS + 0x00340000)   /* SMS_DIST                 */
#define PPS_STS             (LTX_SUBSYS + 0x00350000)   /* PPS/CPS driver           */
#define MCLK_STS            (LTX_SUBSYS + 0x00360000)   /* Master Clock             */
#define ARCHIVE_STS         (LTX_SUBSYS + 0x00370000)   /* Tester Archive           */
#define RFP_STS             (LTX_SUBSYS + 0x00380000)   /* RFP base board driver    */
#define DC100_STS           (LTX_SUBSYS + 0x00390000)   /* DC100                    */
#define RFMP_STS            (LTX_SUBSYS + 0x003a0000)   /* RFMP system driver       */ 
#define RFMP_QUAD_PORT_STS  (LTX_SUBSYS + 0x003b0000)   /* RFMP quad port driver    */ 
#define EXTM_STS            (LTX_SUBSYS + 0x003c0000)   /* EXTM                     */ 
#define DIR_CAL_STS         (LTX_SUBSYS + 0x003d0000)   /* Directed Calibration     */ 
#define DPRO_STS            (LTX_SUBSYS + 0x003e0000)   /* DPRO                     */
#define AWAV_STS            (LTX_SUBSYS + 0x003f0000)   /* AWT AWAV                 */ 

  
/* General status codes from any source */

#define STS_OK              0
#define STS_OK_M            "command ok"

/* Macro which keeps only the first non-STS_OK status */
#define KEEP_FIRST_BAD_STS(sts,sts_code)  if ( STS_OK == (sts) )  (sts) = (sts_code);
    
/* STS_BAD_STS used by dsp_status_val() */
/* STS_BAD_STS is now used by the dlog access routines.  If you change the value of
   STS_BAD_STS in this file, you must change the value of DL_INTERNAL_ERROR in the
   file dlog_access.h to be identical.  Neglecting this will break the access routines. */

#define STS_BAD_STS             (ANY_STS + 0x0001)
#define STS_BAD_STS_M           "unknown status (ltx)"
                
/* Generic status codes used by any module */

#define STS_BAD_HEAD            (ANY_STS + 0x0002)
#define STS_BAD_HEAD_M          "bad head number (ltx)"
#define STS_UNKNOWN_CMD         (ANY_STS + 0x0003)
#define STS_UNKNOWN_CMD_M       "unknown command (ltx)" 
#define STS_EXCESS_DATA         (ANY_STS + 0x0004) 
#define STS_EXCESS_DATA_M       "excess data in command (intnl/ltx)" 
#define STS_INSUFFICIENT_DATA   (ANY_STS + 0x0005) 
#define STS_INSUFFICIENT_DATA_M "insufficient data in command (intnl/ltx)"
#define STS_BAD_REPLY           (ANY_STS + 0x0006) 
#define STS_BAD_REPLY_M         "unexpected reply to command (intnl/ltx)"
#define STS_NON_DATA_CONT       (ANY_STS + 0x0007)
#define STS_NON_DATA_CONT_M     "CMD_DATA not found in continuation (intnl/dspif)"
#define STS_BAD_DATA_FOUND      (ANY_STS + 0x0008)
#define STS_BAD_DATA_FOUND_M    "CMD_BAD_DATA command detected (intnl/dspif)"
#define STS_SOCK_EOF            (ANY_STS + 0x0009)
#define STS_SOCK_EOF_M          "Socket at EOF. (ltx_ui/classlib)"
    

#ifdef _LTX_CXX
    }
#endif

#endif /* STATUS_H  */

