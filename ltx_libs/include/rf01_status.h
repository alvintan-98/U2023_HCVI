/* rf01_status.h - include file defining the structure used to communicate
 *              the status of the rf01 Test Module to the Status Display
 *              NOTE: the pad field is appended to explicitly account for
 *              padding inserted by one or the other of the two compilers
 *              on SUN or APOLLO.
 *
 *  Revision history:
 *    95-10-16    jfs    Updated per 95-10-20 Rev5.0 memo from Bob Woolslayer
 *    95-09-26    jfs    Updated per 95-09-23 memo from Bob Woolslayer
 *    95-08-07    jfs    Created, for SPR 6975.
 */
#ifndef RF01_STATUS_H
#define RF01_STATUS_H
typedef struct rf01_status
{
    DOUBLE rf01_src_freq[2];       /* Source  Frequency            Hz  */
    DOUBLE rf01_lo_freq[2];        /* L.O.    Frequency            Hz  */
    DOUBLE rf01_meas_freq[2];      /* Measure Frequency            Hz  */
    DOUBLE rf01_if_freq[2];        /* IF      Frequency            Hz  */
    FLOAT  rf01_src_max[2];        /* Source  Max Value            V   */
    FLOAT  rf01_src_amp[2];        /* Source  Amplitude            V   */
    FLOAT  rf01_src_mod_freq[2];   /* Source  Modulation Frequency Hz  */
    FLOAT  rf01_src_mod_index[2];  /* Source  Modulation Index(AM) %   */
    FLOAT  rf01_src_mod_dev[2];    /* Source  Modulation Devn (FM) Hz  */
    FLOAT  rf01_src_mod_phase[2];  /* Source  Modulation Phase     Rad */
    FLOAT  rf01_src_cal_factor[2]; /* Source  Modulation cal fact  V/V */
    FLOAT  rf01_meas_max[2];       /* Measure Max Value            V   */
    FLOAT  rf01_meas_amp[2];       /* Measure Amplitude            V   */
    FLOAT  rf01_meas_cal_factor[2]; /* Measure cal factor          V/V */
    FLOAT  rf01_wm_filter[2];      /* WM filter setting            Hz  */    
    FLOAT  rf01_wm_range[2];       /* WM range setting             V   */    
    FLOAT  rf01_wm_sample_rate[2]; /* Sample  Frequency            Hz  */
    WORD   rf01_wm_points[2];      /* number of samples in WM data N/A */
    WORD   rf01_wm_pm_line[2];     /* which Pacemaker line is used     */  
    WORD   rf01_io_rlys[2];        /* Input/Output Relay Op/Cl     0/1 */
    WORD   rf01_src_gate[2];       /* Source Gate Off/On           0/1 */
    WORD   rf01_src_atten[2];      /* Source Attenuator Off/On     0/1 */
    WORD   rf01_src_mod_type[2];   /* Enumerated value                 */
    WORD   rf01_meas_type[2];      /* LONG,SHORT,ASYNC,FFT, USER       */
    WORD   rf01_meas_atten[2];     /* Measure Attenuator Off/On    0/1 */
    WORD   rf01_wm_div[2];         /* WM divider setting           N/A */
    WORD   rf01_state_num[2];      /* Stored state number       (<100) */
    WORD   rf01_cbit[2];           /* Cbit state                   0/1 */
    WORD   rf01_pad[2];    
} RF01_STATUS;

#define RF01_STATUS_SIZE sizeof (RF01_STATUS)

#endif /* RF01_STATUS_H */
