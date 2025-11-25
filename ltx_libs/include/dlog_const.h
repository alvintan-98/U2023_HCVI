/*  dlog_const.h -  header file to be used with all dlog software.
 *                  This currently includes files in subsystems dlc
 *                  and ltx2.
 *
 *          Copyright  1991, LTX Corporation
 */
/*  Revision History:            
 *
 *  95-09-14    nonny   Changed DL_PREV_FILE_VERSION to be DL_START_SUPPORT_FILE_VERSION
 *  95-08-31    nonny   Changed DL_FILE_VERSION to 3 and added DL_PREV_FILE_VERSION
 *  10-Mar-94   rjn     Removed include ap.h since it caused multiple definitions of 
 *                          MV_MODE with tc_mode.h. Added include  ap_global_defs.h to 
 *                          pick up the requird defines. 
 *  10-Mar-94   pk      tie definition of DL_MAX_CHANNELS to the higher of DP_MAX_CHAN, or
 *                          AP_MAX_CHAN_NO; this guarantees that it will track the largest
 *                          possible pin list length correctly in the future
 *  01-Aug-91   Sherryl Brought in all defines that were is both dlog_file.h an dlog.hxx
 *  18-Jul-91   Sherryl Created, had only DL_MAX_SITES
 */
#ifndef DLOG_CONST_H
#define DLOG_CONST_H


/* Various maximum values. */
#define DL_MAX_KEY_LEN      32      /* maximum key name length          */
#define DL_MAX_BIN          32      /* maximum number of bins           */
#define DL_MAX_TNAME_LEN   256      /* maximum test name length         */

#define DL_MAX_PIN_LEN      32      /* maximum pin name length          */
#define DL_MAX_SITES        16      /* maximum number of sites that can be defined */

/* maximum pin list length: since DP_MAX and AP_MAX may not be the same, pick the
 *  higher of the 2
 */
#define DL_MAX_CHANNELS    (DP_MAX_CHAN > AP_MAX_CHAN_NO ?  DP_MAX_CHAN : AP_MAX_CHAN_NO )

/* Current values of the header record.  No other values are currently supported. */
#define DL_FILE_VERSION     3
#define DL_START_SUPPORT_FILE_VERSION     2
#define DL_FILE_SIGNATURE   (0x646c6f67)    /* ascii codes for 'dlog'   */
#define DL_DLOG_FORMAT      1               /* Full binary format       */

#endif

