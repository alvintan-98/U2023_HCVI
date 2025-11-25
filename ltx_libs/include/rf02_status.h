/* rf02_status.h - include file defining the structure used to communicate
 *              the status of the rf02 Test Module to the Status Display
 *              NOTE: the pad field is appended to explicitly account for
 *              padding inserted by one or the other of the two compilers
 *              on SUN or APOLLO.
 *  Revision history:
 *      95-05-20    pk  SPR #8837, clean up discrepancies for release, per RER/Lenny
 *      95-09-26    jfs Updated per 95-09-23 memo from Bob Woolslayer
 *      95-08-07    jfs Created, for SPR 6975.
 */
#ifndef RF02_STATUS_H
#define RF02_STATUS_H
typedef struct rf02_status
{
    DOUBLE rf02_src_freq[2];            /* Source  Frequency            Hz  */
    DOUBLE rf02_lo_freq[2];             /* L.O.    Frequency            Hz  */
    DOUBLE rf02_meas_freq[2];           /* Measure Frequency            Hz  */
    DOUBLE rf02_aux_src_freq[2];        /* Aux Source Mod     Frequency Hz  */
    DOUBLE rf02_if_freq[2];             /* IF      Frequency            Hz  */
    FLOAT  rf02_src_mod_freq[2];        /* Source  Modulation Frequency Hz  */
    FLOAT  rf02_src_mod_phase[2];       /* Source  Modulation Phase     ??? */
    FLOAT  rf02_wm_sample_rate[2];      /* WM Sampling Frequency        Hz  */
    FLOAT  rf02_aux_src_amp_volts[2];   /* Aux Source Amplitude         V   */
    FLOAT  rf02_src_amp_volts[2];       /* Source  Amplitude            V   */
    FLOAT  rf02_src_mod_index[2];       /* Source  Modulation Index(AM) %   */
    FLOAT  rf02_src_mod_dev[2];         /* Modulation Deviation (FM)    Hz  */
    FLOAT  rf02_meas_amp_volts[2];      /* Measured Amplitude Value     V   */
    FLOAT  rf02_meas_max_volts[2];      /* Measure Max Value            V   */
    FLOAT  rf02_wm_filter[2];           /* WM Filter Setting            Hz  */
    FLOAT  rf02_wm_range[2];            /* WM Range                     V   */
    FLOAT   rf02_lo_gen_dbm[2];         /* Lcl Osc Amplitude          dBm   */

    FLOAT  rf02_src_gen_dbm[2];         /* Source Gen Amplitude         dBm */
    FLOAT   rf02_src_offset_level[2];   /* Source Gen Offset Level      dB  */
    FLOAT  rf02_src_offset_phase[2];    /* Source Gen Offset Phase      RAD */
    FLOAT   rf02_src_cal_factor[2];     /* Source Cal factor            V/V */
    FLOAT   rf02_aux_src_cal_factor[2]; 
    FLOAT   rf02_meas_cal_factor[2];
                      
    WORD    rf02_cal_factor_loaded[2];  /* 0 = Not Loaded, 1 = Loaded */
    WORD   rf02_wm_points[2];           /* Measurement points      (<=1000) */
    WORD   rf02_wm_divider[2];          /* WM Divider setting           N/A */
    WORD   rf02_wm_pm_line[2];          /* Pacemaker line attachment        */
    WORD   rf02_io_rlys[2];             /* Input/Output Relay Op/Cl     0/1 */
    WORD   rf02_src_gate[2];            /* Source Gate Off/On           0/1 */
    WORD   rf02_src_gen_type[2];        /* Source Gen Type SHMU52/54/56, ANRITSU */
    WORD   rf02_src_atten[2];           /* Source Attenuator Off/On     0/1 */
    WORD   rf02_src_mod_type[2];        /* Enumeration (11 values)          */
    WORD   rf02_lo_type[2];             /* SMHU, ANRITSU                    */
    WORD   rf02_meas_mode[2];           /* Measure Mode    Dis/Enabled  0/1 */
    WORD   rf02_meas_path[2];           /* Measure Path Meas=1/Aux=2        */
    WORD   rf02_meas_type[2];           /* LONG,SHORT,ASYNC,OPTION,USER     */
    WORD   rf02_meas_atten[2];          /* Measure Attenuator Off/On    0/1 */
    WORD   rf02_state_num[2];           /* Stored state number     (1..200) */
    WORD    rf02_lo_clk_ref[2];         /* Lcl Osc. Clock Ref 0=Internal,1=External */
    WORD    rf02_undersample[2];
    WORD    rf02_wbif_con[2];

    WORD   rf02_src_clk_ref[2];         /* 0=Internal, 1=External */
   
    WORD   rf02_pad[2];               /* make size even multiple of DOUBLE*/
    } RF02_STATUS;

#define RF02_STATUS_SIZE sizeof (RF02_STATUS)

#endif /* RF02_STATUS_H */
