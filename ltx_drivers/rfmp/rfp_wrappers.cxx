/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * rfp_wrappers.cxx  -- Contains wrappers for unwrapping rfp action packets and
 *                      sending data back to the TC.
 *******************************************************************************
 *
 *  Revision:
 *
 *      03-02-28       jvf       SPR LTXun25509 - Added Low Jitter Clock PA syntax
 *      01-03-11       pssm      SPR LTXun14139 - fixed use of 'RFP_TM_OBJECT::ltx_only_set_mod_type' in routine 'rfp_ltx_mod_type'
 *                                              - included VxWorks files 'vxWorks.h' and 'sysLib.h'
 *      00-11-06       dlr       Added rfp_add_cals_embedded
 *      00-06-15       dlr       Added local_var to rfp measure
 *      00-01-05       dlr       Added modulation ltx_only support 
 *      98-12-01       rjn       Added stubs for all wrappers
 *      00-01-05       dlr       Added modulation ltx_only support
 */
#ifdef VXWORKS
#include "vxWorks.h"
#include "sysLib.h"
#endif /* VXWORKS */

#include "rfmp_std_lib_includes.h"

#include "include/ltx_std.h"
#include "include/tm_util.h"
#include "include/rfp.h"
#include "include/rfmp.h"
#include "rfp_wrappers.h"
#include "include/tm_macros.h"

#include "include/tm_util.h"
#include "include/status.h" 
#include "include/tm_status_page.h"
#include "include/tm_alarm.h"
#include "include/tm_data_xfer.h"
#include "include/tm_data_types.h"
#include "include/directed_calibration.h"
#include "include/rfp_enum_strings.h"

#include "include/rfp_sts.blt.h"

#include "rfmp_util.hxx"
#include "include/rfp_init.ph"
#include "rfmp_local.hxx"

#include "include/tc_pinmap.h"
#include "../evx_include/tester_resource.h"

/* external (to the driver) prototype headers */
#include "include/tm_alarm_lib.ph"
#include "include/tm_malloc_lib.ph"
#include "include/tm_tbox_lib.ph"
#include "include/tm_gpib.h"

#ifdef DEBUG
#include "include/tm_dbx_lib.ph"
#endif

#include "rfmp_tm_object.hxx"
#include "include/rfp_main.ph"
#include "include/rfp_fcttab.h"
#include "include/tm_baselines.h"
#include "rfmp_resbw_mode_tab.hxx"

PRIVATE LWORD rfp_fct_baseline_chan_sts ( WORD reqd_baseline, WORD chan );
PRIVATE LWORD rfp_fct_baseline_sts ( WORD reqd_baseline );
PRIVATE APK_RET_TYPE rfp_set_meas_wbif_all(RFP_MEASURE_MODE wbif_mode);

extern FLOAT glbl_carrier_lvl_dbm;
extern FLOAT glbl_bigass_buf[RFP_MAX_IO_FLOATS];
extern BOOL  gbl_second_measure;
extern WORD generators_to_inventory;
extern bool need_init_driver;


PRIVATE LWORD local_var_num;
PRIVATE LWORD local_var_num_1;

PRIVATE RFP_LOCAL_MEASURE_VAR  rfp_local_measure[MAX_HEAD_NUM][RFP_MAX_LOCAL_MEASURE_VARS]; 

RFP_STATUS        rfp_glbl_sts;
RFP_PORT_LIST     port_list;        // The global port list
RFP_PORT_LIST     port_list2;       // The other global port list

RFMP_PORT_LIST    rfmp_plist;
RFMP_PORT_LIST    rfmp_plist2;

RFMP_PORT_LIST *port_list_rfp_to_rfmp( RFP_PORT_LIST *rfplist, RFMP_PORT_LIST *rfmplist )
    {
    if (NULL == rfplist ) return NULL;
    if (NULL == rfmplist) return NULL;
    rfmplist->length = rfplist->length;
    for (WORD i = 0; i < RFP_MAX_PORTS; i++)
        {
        rfmplist->ports[i] = rfplist->ports[i];
        }
    return rfmplist;
    }

RFMP_AM_EXT_MODULATION_TYPE rfp_to_rfmp_am_ext_modulation_type(AM_EXT_MODULATION_TYPE x)
    {
    RFMP_AM_EXT_MODULATION_TYPE y;
    switch( x )
        {
        case RFP_AM_EXT_AC       : y = RFMP_AM_EXT_AC       ; break;
        case RFP_AM_EXT_DC       : y = RFMP_AM_EXT_DC       ; break;
        default: y = (RFMP_AM_EXT_MODULATION_TYPE)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_ATTEN_PATH_MODE rfp_to_rfmp_atten_path_mode(RFP_ATTEN_PATH_MODE x)
    {
    RFMP_ATTEN_PATH_MODE y;
    switch( x )
        {
        case MODE_CW            : y = RFMP_MODE_CW            ; break;
        case MODE_LOW_INTERMOD  : y = RFMP_MODE_LOW_INTERMOD  ; break;
        default: y = (RFMP_ATTEN_PATH_MODE)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_CALFACTOR_SOURCE rfp_to_rfmp_calfactor_source(RFP_CALFACTOR_SOURCE x)
    {
    RFMP_CALFACTOR_SOURCE y;
    switch( x )
        {
        case RFP_NOMINAL   : y = RFMP_NOMINAL   ; break;
        case RFP_FLASH     : y = RFMP_FLASH     ; break;
        case RFP_NULL_CAL  : y = RFMP_NULL_CAL  ; break;
        default: y = (RFMP_CALFACTOR_SOURCE)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_CALFACTOR_TAB rfp_to_rfmp_calfactor_tab(RFP_CALFACTOR_TAB x)
    {
    RFMP_CALFACTOR_TAB y;
    switch( x )
        {
        case RFP_SRC_ONETONE           : y = RFMP_SRC_ONETONE           ; break;
        case RFP_SRC_TWOTONE           : y = RFMP_SRC_TWOTONE           ; break;
        case RFP_NOISE_FIGURE_CAL      : y = RFMP_NOISE_FIGURE_CAL      ; break;
        case RFP_GAIN_BANDWIDTH        : y = RFMP_GAIN_BANDWIDTH        ; break;
        case RFP_MEAS_SUB              : y = RFMP_MEAS_SUB              ; break;
        case RFP_IF_SUB                : y = RFMP_IF_SUB                ; break;
        case RFP_SRC_TO_DUT            : y = RFMP_SRC_TO_DUT            ; break;
        case RFP_DUT_TO_MEAS           : y = RFMP_DUT_TO_MEAS           ; break;
        case RFP_GEN_LEVEL_CAL         : y = RFMP_GEN_LEVEL_CAL         ; break;
        case RFP_ONEPORT_CAL           : y = RFMP_ONEPORT_CAL           ; break;
        case RFP_TWOPORT_08_CAL        : y = RFMP_TWOPORT_08_CAL        ; break;
        case RFP_TWOPORT_12_CAL        : y = RFMP_TWOPORT_12_CAL        ; break;
        case RFP_TWOPORT_16_CAL        : y = RFMP_TWOPORT_16_CAL        ; break;
        case RFP_USER_ONEPORT          : y = RFMP_USER_ONEPORT          ; break;
        case RFP_USER_TWOPORT_TO_DUT   : y = RFMP_USER_TWOPORT_TO_DUT   ; break;
        case RFP_USER_TWOPORT_FR_DUT   : y = RFMP_USER_TWOPORT_FR_DUT   ; break;
        case RFP_USER_TWOPORT_THRU     : y = RFMP_USER_TWOPORT_THRU     ; break;
        case RFP_ALL_CALFACTORS        : y = RFMP_ALL_CALFACTORS        ; break;
        case RFP_NO_CALFACTORS         : y = RFMP_NO_CALFACTORS         ; break;
        default: y = (RFMP_CALFACTOR_TAB)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_CAL_PATH_TYPE rfp_to_rfmp_cal_path_type(RFP_CAL_PATH_TYPE x)
    {
    RFMP_CAL_PATH_TYPE y;
    switch( x )
        {
        case RFP_SRC_RF_CALPATH     : y = RFMP_SRC_RF_CALPATH     ; break;
        case RFP_SRC_AUX_CALPATH    : y = RFMP_SRC_AUX_CALPATH    ; break;
        case RFP_MEAS_RF_CALPATH    : y = RFMP_MEAS_RF_CALPATH    ; break;
        case RFP_MEAS_IF_CALPATH    : y = RFMP_MEAS_IF_CALPATH    ; break;
        case RFP_MEAS_FULL_CALPATH  : y = RFMP_MEAS_FULL_CALPATH  ; break;
        default: y = (RFMP_CAL_PATH_TYPE)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_CHAN_FLAG rfp_to_rfmp_chan_flag(RFP_CHAN_FLAG x)
    {
    RFMP_CHAN_FLAG y;
    switch( x )
        {
        case RFP_ALL_CHANS    : y = RFMP_ALL_CHANS    ; break;
        case RFP_CHANS_SENT   : y = RFMP_CHANS_SENT   ; break;
        default: y = (RFMP_CHAN_FLAG)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_CONNECT_TYPE rfp_to_rfmp_connect_type(RFP_CONNECT_TYPE x)
    {
    RFMP_CONNECT_TYPE y;
    switch( x )
        {
        case RFP_SOURCE         : y = RFMP_SOURCE         ; break;
        case RFP_MEASURE        : y = RFMP_MEASURE        ; break;
        case RFP_SRC_AND_MEAS   : y = RFMP_SRC_AND_MEAS   ; break;
        default: y = (RFMP_CONNECT_TYPE)NO_ENTRY; break;
        }
           
    return y;
    }

/*-h- RFMP_CONN_SRC_OPTIONS rfp_to_rfmp_conn_src_options(WORD port, RFP_CONN_SRC_OPTIONS x) 
 * 
 *       port - Port involved
 *       x    - Connect type
 *
 *   Figures the connect type from input options.  Note that
 *   since the rfp-to-rfmp gen mappings are port-dependent, we
 *   switch them as needed.
 */
RFMP_CONN_SRC_OPTIONS rfp_to_rfmp_conn_src_options(WORD port, RFP_CONN_SRC_OPTIONS x)
    {
    RFMP_CONN_SRC_OPTIONS y;
    switch( x )
        {
        case SRC_RF        :
            if (port < 9) y = RFMP_SRC_RF   ;
            else          y = RFMP_SRC_AUX  ;
            break;
        case SRC_AUX       :
            if (port >= 9) y = RFMP_SRC_RF   ;
            else           y = RFMP_SRC_AUX  ;
            break;
        case SRC_TWOTONE   : y = RFMP_CONN_SRC_TWOTONE   ; break;
        default: y = (RFMP_CONN_SRC_OPTIONS)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_FILTER_WINDOW rfp_to_rfmp_filter_window(RFP_FILTER_WINDOW x)
    {
    RFMP_FILTER_WINDOW y;
    switch( x )
        {
        case RFP_HANNING            : y = RFMP_HANNING            ; break;
        case RFP_HAMMING            : y = RFMP_HAMMING            ; break;
        case RFP_BLACKMAN           : y = RFMP_BLACKMAN           ; break;
        case RFP_BLACKMAN_3_TERM    : y = RFMP_BLACKMAN_3_TERM    ; break;
        case RFP_BLACKMAN_4_TERM    : y = RFMP_BLACKMAN_4_TERM    ; break;
        case RFP_ROSENFELD          : y = RFMP_ROSENFELD          ; break;
        case RFP_USER_1             : y = RFMP_USER_1             ; break;
        case RFP_USER_2             : y = RFMP_USER_2             ; break;
        case RFP_USER_3             : y = RFMP_USER_3             ; break;
        case RFP_USER_4             : y = RFMP_USER_4             ; break;
        case RFP_NO_WINDOWING       : y = RFMP_NO_WINDOWING       ; break;
        default: y = (RFMP_FILTER_WINDOW)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_GATE_MODES rfp_to_rfmp_gate_modes(RFP_GATE_MODES x)
    {
    RFMP_GATE_MODES y;
    switch( x )
        {
        case RFP_GATE_OFF    : y = RFMP_GATE_OFF    ; break;
        case RFP_GATE_ON     : y = RFMP_GATE_ON     ; break;
        case RFP_GATE_LIST   : y = RFMP_GATE_LIST   ; break;
        default: y = (RFMP_GATE_MODES)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_GPIB_CHAN rfp_to_rfmp_gpib_chan(RFP_GPIB_CHAN x)
    {
    RFMP_GPIB_CHAN y;
    switch( x )
        {
        case RFP_GPIB_CHAN_0  : y = RFMP_GPIB_CHAN_0  ; break;
        case RFP_GPIB_CHAN_1  : y = RFMP_GPIB_CHAN_1  ; break;
        default: y = (RFMP_GPIB_CHAN)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_LEVEL_CALCS rfp_to_rfmp_level_calcs(RFP_LEVEL_CALCS x)
    {
    RFMP_LEVEL_CALCS y;
    switch( x )
        {
        case RFP_LEVEL                        : y = RFMP_LEVEL                        ; break;
        case RFP_DBMLEVEL                     : y = RFMP_DBMLEVEL                     ; break;
        case RFP_WATTLEVEL                    : y = RFMP_WATTLEVEL                    ; break;
        case RFP_TOTAL_RMS                    : y = RFMP_TOTAL_RMS                    ; break;
        case RFP_TOTAL_RMS_DBM                : y = RFMP_TOTAL_RMS_DBM                ; break;
        case RFP_TOTAL_RMS_WATTS              : y = RFMP_TOTAL_RMS_WATTS              ; break;
        case RFP_SPECTRUM                     : y = RFMP_SPECTRUM                     ; break;
        case RFP_MAG_SPECTRUM                 : y = RFMP_MAG_SPECTRUM                 ; break;
        case RFP_DBM_MAG_SPECTRUM             : y = RFMP_DBM_MAG_SPECTRUM             ; break;
        case RFP_WATTS_MAG_SPECTRUM           : y = RFMP_WATTS_MAG_SPECTRUM           ; break;
        case RFP_REFLECTION_COEFF             : y = RFMP_REFLECTION_COEFF             ; break;
        case RFP_REFLECTION_COEFF_POLAR       : y = RFMP_REFLECTION_COEFF_POLAR       ; break;
        case RFP_REFLECTION_COEFF_LOGPOLAR    : y = RFMP_REFLECTION_COEFF_LOGPOLAR    ; break;
        case RFP_RETURN_LOSS_CALC             : y = RFMP_RETURN_LOSS_CALC             ; break;
        case RFP_VSWR                         : y = RFMP_VSWR                         ; break;
        case RFP_SCATTER_PARAM                : y = RFMP_SCATTER_PARAM                ; break;
        case RFP_TRANSMISSION_PARAM           : y = RFMP_TRANSMISSION_PARAM           ; break;
        case RFP_FREQ_CALC                    : y = RFMP_FREQ_CALC                    ; break;
        default: y = (RFMP_LEVEL_CALCS)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_NOISE_CALCS rfp_to_rfmp_noise_calcs(RFP_NOISE_CALCS x)
    {
    RFMP_NOISE_CALCS y;
    switch( x )
        {
        case RFP_NOISE_FIGURE    : y = RFMP_NOISE_FIGURE    ; break;
        case RFP_NOISE_FACTOR    : y = RFMP_NOISE_FACTOR    ; break;
        default: y = (RFMP_NOISE_CALCS)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_ONEPORT_VECT_MEAS rfp_to_rfmp_oneport_vect_meas(RFP_ONEPORT_VECT_MEAS x)
    {
    RFMP_ONEPORT_VECT_MEAS y;
    switch( x )
        {
        case RFP_REFL_COEFF            : y = RFMP_REFL_COEFF            ; break;
        case RFP_RETURN_LOSS           : y = RFMP_RETURN_LOSS           ; break;
        case RFP_STANDING_WAVE_RATIO   : y = RFMP_STANDING_WAVE_RATIO   ; break;
        default: y = (RFMP_ONEPORT_VECT_MEAS)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_RANGE_MODE rfp_to_rfmp_range_mode(RFP_RANGE_MODE x)
    {
    RFMP_RANGE_MODE y;
    switch( x )
        {
        case RFP_STANDARD_MODE     : y = RFMP_STANDARD_MODE     ; break;
        case RFP_FAST_CW_ALC_ON    : y = RFMP_FAST_CW_ALC_ON    ; break;
        case RFP_FAST_CW_ALC_OFF   : y = RFMP_FAST_CW_ALC_OFF   ; break;
        case RFP_FAST_CW_IQ_ATT    : y = RFMP_FAST_CW_IQ_ATT    ; break;
        case RFP_FAST_IQ_MOD       : y = RFMP_FAST_IQ_MOD       ; break;
        case RFP_FAST_WB_AM        : y = RFMP_FAST_WB_AM        ; break;
        default: y = (RFMP_RANGE_MODE)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_RATIO_UNITS rfp_to_rfmp_ratio_units(RFP_RATIO_UNITS x)
    {
    RFMP_RATIO_UNITS y;
    switch( x )
        {
        case RFP_RATIO_LINEAR   : y = RFMP_RATIO_LINEAR   ; break;
        case RFP_RATIO_PCT      : y = RFMP_RATIO_PCT      ; break;
        case RFP_RATIO_DB       : y = RFMP_RATIO_DB       ; break;
        default: y = (RFMP_RATIO_UNITS)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_RESBW_MODE rfp_to_rfmp_resbw_mode(RESBW_MODE x)
    {
    RFMP_RESBW_MODE y;
    switch( x )
        {
        case RFP_RESBW_28           : y = RFMP_RESBW_28           ; break;
        case RFP_RESBW_112          : y = RFMP_RESBW_112          ; break;
        case RFP_RESBW_200          : y = RFMP_RESBW_200          ; break;
        case RFP_RESBW_450          : y = RFMP_RESBW_450          ; break;
        case RFP_RESBW_1000         : y = RFMP_RESBW_1000         ; break;
        case RFP_RESBW_3125         : y = RFMP_RESBW_3125         ; break;
        case RFP_RMS_4000           : y = RFMP_RMS_4000           ; break;
        case RFP_RMS_1000           : y = RFMP_RMS_1000           ; break;
        case RFP_RMS_4000_64K       : y = RFMP_RMS_4000_64K       ; break;
        case RFP_RMS_1000_64K       : y = RFMP_RMS_1000_64K       ; break;
        case RFP_RMS_NOISE          : y = RFMP_RMS_NOISE          ; break;
        case RFP_RESBW_QUAD_30      : y = RFMP_RESBW_QUAD_30      ; break;
        case RFP_RESBW_QUAD_122     : y = RFMP_RESBW_QUAD_122     ; break;
        case RFP_RESBW_QUAD_488     : y = RFMP_RESBW_QUAD_488     ; break;
        case RFP_RESBW_QUAD_3906    : y = RFMP_RESBW_QUAD_3906    ; break;
        case RFP_RESBW_USER         : y = RFMP_RESBW_USER         ; break;
        case RFP_RESBW_INTERNAL_1   : y = RFMP_RESBW_INTERNAL_1   ; break;
        default: y = (RFMP_RESBW_MODE)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_RESET_TYPE rfp_to_rfmp_reset_type(RFP_RESET_TYPE x)
    {
    RFMP_RESET_TYPE y;
    switch( x )
        {
        case RFP_ONLY  : y = RFMP_ONLY  ; break;
        case RFP_GEN   : y = RFMP_GEN   ; break;
        case RFP_ALL   : y = RFMP_ALL   ; break;
        default: y = (RFMP_RESET_TYPE)NO_ENTRY; break;
        }
           
    return y;
    }


RFMP_CLK_GEN_TYPE rfp_to_rfmp_clk_gen(CLK_GEN_TYPE clk_gen)
    {
    return (RFMP_CLK_GEN_TYPE)clk_gen; 
    }

RFMP_SET_REGISTER_TYPE rfp_to_rfmp_set_register_type(RFP_SET_REGISTER_TYPE x)
    {
    RFMP_SET_REGISTER_TYPE y;
    switch( x )
        {
        case RFP_RF_MOD0_REGS    : y = RFMP_RF_MOD0_REGS    ; break;
        case RFP_RF_MOD1_REGS    : y = RFMP_RF_MOD1_REGS    ; break;
        case RFP_RF_MOD2_REGS    : y = RFMP_RF_MOD2_REGS    ; break;
        case RFP_RF_MOD3_REGS    : y = RFMP_RF_MOD3_REGS    ; break;
        case RFP_MUX_REGS        : y = RFMP_MUX_REGS        ; break;
        case RFP_FIFO_REGS       : y = RFMP_FIFO_REGS       ; break;
        case RFP_MEAS_IN_REGS    : y = RFMP_MEAS_IN_REGS    ; break;
        case RFP_PM_CLK_REGS     : y = RFMP_PM_CLK_REGS     ; break;
        default: y = (RFMP_SET_REGISTER_TYPE)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_TONE_TYPE rfp_to_rfmp_tone_type(RFP_TONE_TYPE x)
    {
    RFMP_TONE_TYPE y;
    switch( x )
        {
        case RFP_ONETONE  : y = RFMP_ONETONE  ; break;
        case RFP_TWOTONE  : y = RFMP_TWOTONE  ; break;
        default: y = (RFMP_TONE_TYPE)NO_ENTRY; break;
        }
           
    return y;
    }

RFMP_VOLTS_DBM rfp_to_rfmp_volts_dbm(RFP_VOLTS_DBM x)
    {
    RFMP_VOLTS_DBM y;
    switch( x )
        {
        case RFP_VOLTS   : y = RFMP_VOLTS   ; break;
        case RFP_DBM     : y = RFMP_DBM     ; break;
        case RFP_WATTS   : y = RFMP_WATTS   ; break;
        default: y = (RFMP_VOLTS_DBM)NO_ENTRY; break;
        }
           
    return y;
    }


/*-h- WORD rfp_gen_to_rfmp_gen( BOOL lo_is_sourcing, WORD gen ) 
 * 
 *       lo_is_sourcing -
 *       gen            -
 *
 *  This maps specific gens.  In reality, this only supports
 *  direct-control ltx_only rf gen syntax, so the port-map
 *  dependency does not occur.
 */
RFMP_GEN_TYPE rfp_gen_to_rfmp_gen( RF_GEN_TYPE gen )
    {
    WORD hd = get_current_head();
    BOOL lo_is_sourcing = get_global_lo_is_src( hd );
    
    switch( gen )
        {
        case RF_GEN_1  :          return RFMP_GEN_1;
        case RF_GEN_2  :          return RFMP_GEN_2;
        case AUX_GEN   :          return RFMP_GEN_3;
        case LOCAL_OSC :
            if (FALSE == lo_is_sourcing)  return RFMP_LOCAL_OSC;
            else                          return RFMP_GEN_4;
        default : break;
        }
                 
    return (RFMP_GEN_TYPE)NO_ENTRY;
    }


/*-h- RFMP_CALFACTOR_TAB rfp_to_rfmp_caltab( WORD rfp_ctype ) 
 * 
 *       rfp_ctype -
 * 
 */
RFMP_CALFACTOR_TAB rfp_to_rfmp_caltab( WORD rfp_ctype )
    {
    switch ( rfp_ctype )
        {
        case RFP_SRC_ONETONE         : return  RFMP_SRC_ONETONE      ; 
        case RFP_SRC_TWOTONE         : return  RFMP_SRC_TWOTONE      ; 
        case RFP_NOISE_FIGURE_CAL    : return  RFMP_NOISE_FIGURE_CAL ; 
        case RFP_GAIN_BANDWIDTH      : return  RFMP_GAIN_BANDWIDTH   ; 
        case RFP_MEAS_SUB            : return  RFMP_MEAS_SUB         ; 
        case RFP_IF_SUB              : return  RFMP_IF_SUB           ; 
        case RFP_SRC_TO_DUT          : return  RFMP_SRC_TO_DUT       ; 
        case RFP_DUT_TO_MEAS         : return  RFMP_DUT_TO_MEAS      ; 
        case RFP_GEN_LEVEL_CAL       : return  RFMP_GEN_LEVEL_CAL    ; 
        case RFP_ONEPORT_CAL         : return  RFMP_ONEPORT_CAL      ; 
        case RFP_TWOPORT_08_CAL      : return  RFMP_TWOPORT_08_CAL   ; 
        case RFP_TWOPORT_12_CAL      : return  RFMP_TWOPORT_12_CAL   ; 
        case RFP_TWOPORT_16_CAL      : return  RFMP_TWOPORT_16_CAL   ; 
        case RFP_USER_ONEPORT        : return  RFMP_USER_ONEPORT         ; 
        case RFP_USER_TWOPORT_TO_DUT : return  RFMP_USER_TWOPORT_TO_DUT  ; 
        case RFP_USER_TWOPORT_FR_DUT : return  RFMP_USER_TWOPORT_FR_DUT  ; 
        case RFP_USER_TWOPORT_THRU   : return  RFMP_USER_TWOPORT_THRU    ;
        default : break;
        }
        
    return (RFMP_CALFACTOR_TAB)NO_ENTRY;
    }

VOID convert_rfmp_to_rfp_sts( RFMP_STATUS *rfmp_sts, RFP_STATUS *rfp_sts )
    {
    WORD i,j,k;
    WORD hd = get_current_head();
    WORD meas_port = 0;

    // Clear the status 
    memset( rfp_sts, 0, sizeof(RFP_STATUS) );
        
    rfp_sts->tm_free_mem  = rfmp_sts->var_status.tm_free_mem  ;
    for (i = 0; i < RFP_MAX_PORTS; i++)
        {
        memcpy( &(rfp_sts->port_status[i]), &(rfmp_sts->port_status[i]), sizeof(RFP_CONN_STATUS) );
        if ( PORT_IS_MEAS(rfp_sts->port_status[i].state) )  meas_port = i + 1;

        rfp_sts->src_output_status[i]  = rfmp_sts->src_output_status[i]  ;
        rfp_sts->rfp_baselines[i]      = get_current_tm_baseline ( hd, "rfp", i+1 ); 
        }

    for (i = 0; i < NUM_RF_GEN; i++)
        {
        // Account for whether the LO is a src or a measure
        j = rfp_gen_to_rfmp_gen( (RF_GEN_TYPE)i );
        if ( IS_RFMP_MEAS_GEN(j) )
            {
            k = local_osc_path( meas_port );
            }
        else   k = RFMP_SRC_GEN_TYPE_TO_PATH( j );
        
        rfp_sts->gen_status[i].gen_type   = (RF_GEN_TYPE) i  ;
        rfp_sts->gen_status[i].gen_model  = rfmp_sts->gen_status[j].gen_model  ;
        rfp_sts->gen_status[i].gpib       = (RFP_GPIB_CHAN)rfmp_sts->gen_status[j].gpib  ;
        rfp_sts->gen_status[i].mod_type   = (RFP_MODULATION_TYPES)rfmp_sts->gen_status[j].mod_type  ;
        rfp_sts->gen_status[i].mod_input  = (RFP_MODULATION_INPUTS)rfmp_sts->gen_status[j].mod_input  ;
        rfp_sts->gen_status[i].mod_power  = (RFP_MODULATION_POWER_INPUTS)rfmp_sts->gen_status[j].mod_power  ;
        rfp_sts->gen_status[i].am_coup    = (AM_EXT_MODULATION_TYPE)rfmp_sts->gen_status[j].am_coup  ;
        rfp_sts->gen_status[i].gpib_addr  = rfmp_sts->gen_status[j].gpib_addr  ;
        rfp_sts->gen_status[i].serial_no  = rfmp_sts->gen_status[j].serial_no  ;
        rfp_sts->gen_status[i].af_freq    = rfmp_sts->gen_status[j].af_freq  ;
        rfp_sts->gen_status[i].depth      = rfmp_sts->gen_status[j].depth  ;
        rfp_sts->gen_status[i].freq       = rfmp_sts->gen_status[j].freq  ;
        rfp_sts->gen_status[i].port_freq  = rfmp_sts->gen_status[j].freq  ;
        rfp_sts->gen_status[i].out_level     = rfmp_sts->gen_status[j].out_level  ;
        rfp_sts->gen_status[i].calgain       = rfmp_sts->ext_att_status[k].calgain  ;
        rfp_sts->gen_status[i].port_io_level = rfmp_sts->ext_att_status[k].port_io_level  ;
        rfp_sts->gen_status[i].max_level     = rfmp_sts->gen_status[j].max_level  ;
        rfp_sts->gen_status[i].min_level     = rfmp_sts->gen_status[j].min_level  ;
        rfp_sts->gen_status[i].atten_path    = rfmp_sts->ext_att_status[k].atten_path  ;
        rfp_sts->gen_status[i].att_path_locked  = rfmp_sts->ext_att_status[k].att_path_locked ;
        rfp_sts->gen_status[i].is_valid      = rfmp_sts->gen_status[j].is_valid  ;
        rfp_sts->gen_status[i].is_gated_on   = rfmp_sts->ext_att_status[k].is_gated_on  ;
        rfp_sts->gen_status[i].range_mode    = (RFP_RANGE_MODE)rfmp_sts->gen_status[j].range_mode  ;
        }

    for (i = 0; i < NUM_RFP_CALFACTOR_TABS; i++)
        {
        j = rfp_to_rfmp_calfactor_tab( (RFP_CALFACTOR_TAB)i );
        
        rfp_sts->cal_status.cal_type[i]      = (RFP_CALFACTOR_SOURCE)rfmp_sts->cal_status.cal_type[j]  ;
        rfp_sts->cal_status.flash_bytes[i]   = rfmp_sts->cal_status.flash_bytes[j]  ;
        rfp_sts->cal_status.ram_bytes[i]     = rfmp_sts->cal_status.ram_bytes[j]  ;
        rfp_sts->cal_status.ram_bytes_nom[i] = rfmp_sts->cal_status.ram_bytes_nom[j]  ;
        }
    rfp_sts->cal_status.ram_bytes_used_nominal   = rfmp_sts->cal_status.ram_bytes_used_nominal  ;
    rfp_sts->cal_status.ram_bytes_used     = rfmp_sts->cal_status.ram_bytes_used  ;
    rfp_sts->cal_status.flash_bytes_used   = rfmp_sts->cal_status.flash_bytes_used  ;
    rfp_sts->cal_status.max_flash_bytes    = rfmp_sts->cal_status.max_flash_bytes  ;
    rfp_sts->cal_status.flash_bytes_left   = rfmp_sts->cal_status.flash_bytes_left  ;
    rfp_sts->cal_status.twoport_mode       = RFP_TWOPORT_12_CAL;
    
    if ( 0 != meas_port )
        {
        rfp_sts->meas_status.meas_path  = rfmp_sts->meas_status.meas_path  ;
        rfp_sts->meas_status.meas_mode  = rfmp_sts->meas_status.meas_mode  ;
        rfp_sts->meas_status.resbw      = (RESBW_MODE)rfmp_sts->meas_status.resbw      ;
        rfp_sts->meas_status.samples    = rfmp_sts->meas_status.samples    ;

        rfp_sts->meas_status.calfactor  = rfmp_sts->meas_status.calfactor[rfmp_dig_map(hd,meas_port)]  ;
        rfp_sts->meas_status.noise_fig  = rfmp_sts->meas_status.noise_fig[rfmp_dig_map(hd,meas_port)]  ;
        rfp_sts->meas_status.gain_bw    = rfmp_sts->meas_status.gain_bw[rfmp_dig_map(hd,meas_port)]    ;
        rfp_sts->meas_status.dut_gain   = rfmp_sts->meas_status.dut_gain   ;
        rfp_sts->meas_status.overflow   = rfmp_sts->meas_status.overflow   ;
        }

    memcpy( rfp_sts->registers.th_card_typ, rfmp_sts->registers.th_card_typ, sizeof(LWORD) *  4 ) ;
    memcpy( rfp_sts->registers.ports   , rfmp_sts->registers.ports   , sizeof(LWORD) * 16 * 2 ) ;
    memcpy( rfp_sts->registers.src     , rfmp_sts->registers.src     , sizeof(LWORD) *  4 * 4 ) ;
    memcpy( rfp_sts->registers.meas    , rfmp_sts->registers.meas    , sizeof(LWORD) *  4 * 2 ) ;
    memcpy( rfp_sts->registers.temp    , rfmp_sts->registers.temp    , sizeof(LWORD) *  4     ) ;
    memcpy( rfp_sts->registers.mux     , rfmp_sts->registers.mux     , sizeof(LWORD) * RFP_MAX_MUX_REGISTERS) ;
    memcpy( rfp_sts->registers.fifo    , rfmp_sts->registers.fifo    , sizeof(RFP_REG_STATUS) * RFP_MAX_FIFO_REGISTERS) ;
    memcpy( rfp_sts->registers.meas_in , rfmp_sts->registers.meas_in , sizeof(RFP_REG_STATUS) * RFP_MAX_MEAS_IN_REGISTERS) ;
    memcpy( rfp_sts->registers.clk     , rfmp_sts->registers.clk     , sizeof(RFP_REG_STATUS) * RFP_MAX_CLK_REGISTERS) ;
    }

PRIVATE LWORD rfp_fct_baseline_sts ( WORD reqd_baseline )
    {
    LWORD sts = STS_OK; 
    WORD  i;
    WORD  port = 0;
    
    for ( i = 0; i < port_list.length; i++ )
        {
        port = port_list.ports[i];
        if ( STS_OK == sts ) sts = rfp_fct_baseline_chan_sts ( reqd_baseline, port );
        }
    return sts;
    }

/*-h- PRIVATE LWORD rfp_fct_baseline_sts ( WORD reqd_baseline, WORD chan ) 
 * 
 *       reqd_baseline - The required baseline
 *       chan          - The channel input
 *   This routine caches the rfp baselines and returns status
 *   depending upon whether the baselines requirements are fulfilled.
 */
PRIVATE LWORD rfp_fct_baseline_chan_sts ( WORD reqd_baseline, WORD chan )
    {
    WORD  hd;
    WORD  chan_baseline;
    LWORD sts = STS_OK;

    // Turn off baseline checking if 0x8000 flag is set.
    DEBUG_LB_( return sts; );
    
    // First get the current baseline on this channel.
    hd = get_current_head();
    chan_baseline = get_current_tm_baseline ( hd, "rfp", chan );

    // Now make sure the reqd baseline is less than or equal to the actual baseline.
    if ( (NO_BASELINE_ENTRY == chan_baseline) ||
         (reqd_baseline > chan_baseline) )
        {
        switch (reqd_baseline)
            {
            case 0: sts = RFP_BASELINE_0_HW_REQD; break;
            case 1: sts = RFP_BASELINE_1_HW_REQD; break;
            case 2: sts = RFP_BASELINE_2_HW_REQD; break;
            case 3: sts = RFP_BASELINE_3_HW_REQD; break;
            case 4: sts = RFP_BASELINE_4_HW_REQD; break;
            case 5: sts = RFP_BASELINE_5_HW_REQD; break;
            default: return RFP_SW_FAULT;
            }
        }
    else sts = STS_OK;

    return sts;
    }


PRIVATE BOOL local_fault_ck ( LWORD sts, WORD *ap_sts, INT line_no, TEXT *filenm = (TEXT *)__FILE__)
    {
    // Keep compiler happy
    INT junk; TEXT *junk2; junk = line_no; junk2 = filenm;
    BOOL faulted;

    if ( STS_OK != sts )
        {
        *ap_sts  = ABORT_AP;
        rfmp_set_fault(sts);
        DEBUG_(printf ( "Faulting line %d file %s\n", line_no, filenm ) );
        faulted = TRUE;
        }
    else
        {
        *ap_sts = CONT_AP;
        faulted = FALSE;
        }
    return faulted;
    }

PRIVATE WORD rfp_pin_to_ipin(WORD pin_num, WORD * ipin)
    {
    PINMAP_STRUCT *pinmap_ptr;
  
    DBX_BEGIN("pin_to_ipin");

    if(cur_active_head == NO_HEAD) 
        {
        rfmp_set_fault(RFP_INVALID_PIN_DATA);
        DBX_END();     
        return ABORT_AP;
        }
    pinmap_ptr = &pinmap[cur_active_head-1];
    
    if ((!pinmap_ptr->data) ||
        (pin_num >= pinmap_ptr->n_pins) ||
        (evRFP >= pinmap_ptr->n_instrs))
        {
        rfmp_set_fault(RFP_INVALID_PIN_DATA);
        DBX_END();     
        return ABORT_AP;
        }

    *ipin=(pinmap_ptr->pin_instr_to_ipin_array + pinmap_ptr->n_instrs * pin_num)[evRFP];
    if(*ipin >=pinmap_ptr->n_pins)
        {
        rfmp_set_fault(RFP_INVALID_PIN_DATA);
        DBX_END();     
        return ABORT_AP;
        }
    DBX_END();
    return CONT_AP;

}

PRIVATE WORD ipin_to_port_rfp(WORD ipin, LWORD site, WORD * port)
    {
    PINMAP_STRUCT *pinmap_ptr;
    
    DBX_BEGIN("pin_to_ipin");
    
    pinmap_ptr = &pinmap[cur_active_head-1];
    *port=(pinmap_ptr->ipin_site_to_chan_array + pinmap_ptr->n_sites * ipin)[site];

    DBX_END();
    return CONT_AP;
}

PRIVATE WORD pin_to_port_list(WORD pin_num, WORD index)
    {
    WORD ipin, port, site;
    APK_RET_TYPE retval=CONT_AP;

    DBX_BEGIN("pin_to_port_list");

    retval=rfp_pin_to_ipin(pin_num, &ipin);
    if( (ABORT_AP == retval) || (is_pinmap_null_or_err(ipin)) )
        {
        DEBUG_(printf ("Error line %d file %s\n",__LINE__, __FILE__) );
        rfmp_set_fault(RFP_INVALID_PIN_DATA);
        DBX_END();
        return ABORT_AP;
        }
    for(site = 0; site <pinmap[cur_active_head-1].n_sites; site++)
        {
        if(active_sites[(cur_active_head - 1)] & (1<<site))//Site active
            {
            retval=ipin_to_port_rfp(ipin, site, &port);
            if((retval==ABORT_AP) ||
               is_pinmap_null_or_err(port) ||
               (port == 0)|| (port > RFP_MAX_PORTS))
                {
                DEBUG_(printf ("Error line %d file %s\n",__LINE__, __FILE__) );
                rfmp_set_fault(RFP_INVALID_PIN_DATA);
                DBX_END();
                return ABORT_AP;
                }
            else
                port_list.ports[index++]=port;
            }
        }

    port_list.length = index;
    
    DBX_END();
    return CONT_AP;
    }



/*-h-   EXPORT APK_RET_TYPE rfp_set_ptrs()
 ******************************************************************************
 *
 *   Replaces ptrs_routine in tm_tbox (see rfp_main)
 *
 *   Called from reinitialize in tm_tbox when REINITIALIZE cookies
 *     sent. This is caused by prog unload.
 *
 *   Called from clear_all_alarm_fault in TM_TBOX
 *
     RJN-Not sure what we should do with it, if anything??
 *.............................................................................
 */                                                                                       
EXPORT VOID rfp_set_ptrs(void)
    {
    DBX_BEGIN("rfp_set_ptrs");
    DBX_END();
    }


/*-h- EXPORT APK_RET_TYPE rfp_gate(VOID) 
 * 
 *   AP_PTR ->[ WORD ] gate on or off
 */
EXPORT APK_RET_TYPE rfp_gate(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    RFP_GATE_MODES  gate_sts;

    DBX_BEGIN("rfp_gate");

    gate_sts = (RFP_GATE_MODES)AP_WORD();
    if(gate_sts & RFP_GATE_LIST)
        {
        gate_sts = (RFP_GATE_MODES)(gate_sts & ~RFP_GATE_LIST); //turn off list bit
        for(WORD x=0; x<port_list.length; x++)
            {
            sts = rfmp_tm->gate_src_port ( port_list.ports[x], rfp_to_rfmp_gate_modes( gate_sts  ) );
            if(local_fault_ck ( sts, &retval, __LINE__ ))
                break;
            }
        }
    else //Gate them all off
        {
        for(WORD x=1; x<= RFP_MAX_PORTS; x++)
            {
            sts = rfmp_tm->gate_src_port (x, rfp_to_rfmp_gate_modes( gate_sts  ) );
            if(local_fault_ck ( sts, &retval, __LINE__ ))
                break;
            }
        }
        
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_get_inventory(VOID) 
 * 
 * FUNCTION PKT FORMAT:
 *   OP  [ RFP_GET_INVENTORY ]
 *
 * ANSWER PKT FORMAT
 *   [ LWORD ] size_in_bytes
 *   [ WORD ]  number of generators
 *   for i = 0 to num generators
 *       [ WORD ]  model of generator
 *       [ LWORD ] serial number of gen
 *   end_for
 *
 *  Uses the status page call to get the inventory of the
 *  generators in the TM and pass to the TC.
 */
EXPORT APK_RET_TYPE rfp_get_inventory(VOID)
    {
    LWORD sts              = STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    RFP_STATUS     *local_sts = &rfp_glbl_sts;
    RFMP_STATUS    *rfmp_sts  = &global_status_buf;
    RFP_GEN_STATUS *gen_sts = NULL;
    WORD       i;
    DBX_BEGIN("rfp_get_inventory");

    sts = rfmp_tm->get_status ( rfmp_sts );

    convert_rfmp_to_rfp_sts ( rfmp_sts, local_sts );
    
    if ( STS_OK == sts )
        {
        /* Send back number of gen */
        ANS_LEN(0);                // reset ans_loc
        ANS_WORD((RFP_TOTAL_GEN));    // return the number of gens
        *ans_loc += sizeof(WORD);
        
        /* Now send info for each gen */
        for ( i = 0; i < NUM_RF_GEN; i++ )
            {
            gen_sts = &(local_sts->gen_status[i]);
            ANS_WORD((gen_sts->gen_model));  // return the gen model
            *ans_loc += sizeof(WORD);  
            ANS_LWORD((gen_sts->serial_no)); // return the serial number
            *ans_loc += sizeof(LWORD);
            }

        /* Now send info for each clock gen */
        for ( i = 0; i < NUM_CLK_GEN; i++ )
            {
            gen_sts = &(local_sts->clk_status[i]);
            ANS_WORD((gen_sts->gen_model));  // return the gen model
            *ans_loc += sizeof(WORD);  
            ANS_LWORD((gen_sts->serial_no)); // return the serial number
            *ans_loc += sizeof(LWORD); 
            }

        ++ans_req;        // signal the tc we are ready with reply
        }
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_ltx_only_set_resbw(VOID) 
 * 
 *   AP_PTR ->[ WORD ] resbw val to set
 * 
 */
EXPORT APK_RET_TYPE rfp_ltx_only_set_resbw(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    RESBW_MODE resbw;
    DBX_BEGIN("rfp_ltx_only_set_resbw");

    resbw = (RESBW_MODE)AP_WORD();
    sts = rfmp_tm->ltx_only_set_resbw ( rfp_to_rfmp_resbw_mode( resbw ) );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfp_save_chan_list(VOID) 
 * 
 *   OPCODE = RFP_SAVE_CHAN_LIST
 *
 *  Saves the current channel list to the backup list.
 */
EXPORT APK_RET_TYPE rfp_save_chan_list(VOID)
    {
    LWORD          sts      =STS_OK; 
    APK_RET_TYPE  retval    = CONT_AP;
    DBX_BEGIN("rfp_save_chan_list");

    port_list2 = port_list;
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfp_set_oneport_vector(VOID) 
 *
 *   OPCODE = RFP_SET_ONEPORT_VECT
 *   AP_PTR ->[ WORD    ]  Resbw value
 *            [ FLOAT   ]  level
 *            [ DOUBLE  ]  frequency
 *            [ WORD    ]  flags
 */
EXPORT APK_RET_TYPE rfp_set_oneport_vector(VOID)
    {
    LWORD          sts      =STS_OK; 
    APK_RET_TYPE  retval    = CONT_AP;
    DBX_BEGIN("rfp_set_oneport_vector");
    WORD  reqd_baseline = 3;
    WORD  i, port;

    RESBW_MODE    resbw      = (RESBW_MODE) AP_WORD();
    FLOAT         level      = AP_FLOAT();
    DOUBLE        freq       = AP_DOUBLE();
    RFP_VOLTS_DBM level_flag = (RFP_VOLTS_DBM) AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    // Make the call
    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts ) break;
        port = port_list.ports[i];

        sts = rfmp_tm->set_oneport_vector( port, port, 
                                           rfp_to_rfmp_resbw_mode( resbw ),
                                           level, freq,
                                           rfp_to_rfmp_volts_dbm( level_flag ) );
        }
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_set_twoport_vector(VOID) 
 * 
 *   OPCODE = RFP_SET_TWOPORT_VECT
 *   AP_PTR ->[ WORD    ]  Resbw value
 *            [ FLOAT   ]  level    
 *            [ WORD    ]  dut gain units
 *            [ FLOAT   ]  dut gain level
 *            [ DOUBLE  ]  frequency
 *            [ WORD    ]  flags  
 */
EXPORT APK_RET_TYPE rfp_set_twoport_vector(VOID)
    {
    LWORD          sts      =STS_OK; 
    APK_RET_TYPE  retval    = CONT_AP;
    WORD          reqd_baseline = 3;
    WORD  i, srcport, measport;
    DBX_BEGIN("rfp_set_twoport_vector");

    RESBW_MODE    resbw          = (RESBW_MODE) AP_WORD();
    FLOAT         level          = AP_FLOAT();
    RFP_VOLTS_DBM dut_gain_units = (RFP_VOLTS_DBM) AP_WORD();
    FLOAT         dut_gain       = AP_FLOAT();
    DOUBLE        freq           = AP_DOUBLE();
    RFP_VOLTS_DBM level_flag     = (RFP_VOLTS_DBM) AP_WORD();

    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    // Make the call
    if ( port_list.length != port_list2.length )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MISMATCHED_NUMBER_OF_PORTS);
        }
    else
        {
        for ( i = 0; i < port_list.length; i++ )
            {
            if ( STS_OK != sts ) break;
            measport = port_list.ports[i];
            srcport  = port_list2.ports[i];
            
            sts = rfmp_tm->set_twoport_vector( measport, srcport, measport, srcport,
                                               rfp_to_rfmp_resbw_mode( resbw ), level,
                                               rfp_to_rfmp_volts_dbm( dut_gain_units ), dut_gain,
                                               freq, rfp_to_rfmp_volts_dbm( level_flag ) );
            }
        }
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }



/*-h- EXPORT APK_RET_TYPE rfp_meas_oneport_vector(VOID) 
 * 
 *   OPCODE = RFP_MEAS_ONEPORT_VECT
 *   AP_PTR ->[ WORD   ]  RFP_ONEPORT_VECT_MEAS type
 *            [ WORD   ]  flags        
 *            [ LWORD  ]  option ( avg )
 */
EXPORT APK_RET_TYPE rfp_meas_oneport_vector(VOID)
    {
    LWORD sts              = STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    LWORD        num_meas  = 1;
    FLOAT        result[RFP_MAX_PORTS][2];
    WORD         data_pts;
    WORD hd = get_current_head()-1;

    DBX_BEGIN("rfp_meas_oneport_vector");
#ifdef SIM
    // If we are in the sim, get a global status for the simulated fifo
    rfmp_tm->get_status(&global_status_buf);
#endif

    RFP_ONEPORT_VECT_MEAS meas_type = (RFP_ONEPORT_VECT_MEAS) AP_WORD();
    RFP_MEASURE_FLAGS flags = (RFP_MEASURE_FLAGS)AP_WORD();

    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD()-1;
 
    // Gotta get the number of measurements or number of points
    if ( flags & FL_AVERAGE )   num_meas = AP_LWORD();
         
    if( (port_list.length == 0) || (port_list.length > 1) ) sts=RFMP_INVALID_PORT_DATA;
    else
        {
        sts = rfmp_tm->meas_oneport_vector ( port_list_rfp_to_rfmp( &port_list, &rfmp_plist),
                                             (RFMP_MEASURE_FLAGS)flags,
                                             rfp_to_rfmp_oneport_vect_meas( meas_type ),
                                             num_meas, result );
        }

    if ( RFP_STANDING_WAVE_RATIO == meas_type ) data_pts = 1;
    else                                        data_pts = 2;
        
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            if (RFP_STANDING_WAVE_RATIO == meas_type)
                {
                rfp_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_FLOAT_TYPE;
                rfp_local_measure[hd][local_var_num].data.float_local = result[0][0]; 
                }
            else
                {
                rfp_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_ARRAY_2;
                for ( LWORD i = 0; i < data_pts; i++ )
                    {
                    rfp_local_measure[hd][local_var_num].data.array_2_local[i] = result[0][i];
                    }
                }               
            }
        }

    else /*not local, requires answer */
        {
        if ( STS_OK != sts )   // If we have a bad status, send back nothing
            {
            ANS_LEN(0);                // reset ans_loc
            ++ans_req;                 // signal the tc we are ready with reply
            }
        else  // send back the data
            {        
            ANS_LEN( (data_pts * sizeof(FLOAT)) ); // set the data length
            for ( LWORD i = 0; i < data_pts; i++ )
                {
                ANS_FLOAT( result[0][i] );        // return the data
                }
            ++ans_req;        // signal the tc we are ready with reply
            }
        }  
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_meas_twoport_vector(VOID) 
 * 
 *   OPCODE = RFP_MEAS_TWOPORT_VECT
 *   AP_PTR ->[ LWORD  ]  calc_type;
 *            [ WORD   ]  flags        
 *            [ LWORD  ]  option ( avg )
 */
EXPORT APK_RET_TYPE rfp_meas_twoport_vector(VOID)
    {
    LWORD             sts      =STS_OK; 
    APK_RET_TYPE      retval    = CONT_AP;
    LWORD             num_meas  = 1;
    RFP_LEVEL_CALCS   calc_type;
    RFP_MEASURE_FLAGS flags;
    FLOAT             result[RFMP_MAX_PORTS][2][2][2];
    WORD              data_pts = sizeof(result)/sizeof(result[0][0][0]);
    WORD hd = get_current_head()-1;

    DBX_BEGIN("rfp_meas_twoport_vector");

#ifdef SIM
    // If we are in the sim, get a global status for the simulated fifo
    rfmp_tm->get_status(&global_status_buf);
#endif

    // Gotta get the calc, flags and the number of measurements
    calc_type = (RFP_LEVEL_CALCS)AP_LWORD();
    flags = (RFP_MEASURE_FLAGS)AP_WORD();

    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD()-1;
 
    if ( flags & FL_AVERAGE )   num_meas = AP_LWORD();  

    if((port_list.length == 0) || (port_list.length >1))
        {
        sts=RFP_INVALID_PORT_DATA;
        }
    else if ((port_list2.length == 0) || (port_list2.length >1))
        {
        sts=RFP_INVALID_PORT_DATA;
        }
    else 
        {
        sts = rfmp_tm->meas_twoport_vector ( port_list_rfp_to_rfmp( &port_list, &rfmp_plist),
                                             port_list_rfp_to_rfmp( &port_list2, &rfmp_plist2),
                                             (RFMP_MEASURE_FLAGS)flags,
                                             rfp_to_rfmp_level_calcs( calc_type ),
                                             num_meas, result );
        }

    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            rfp_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_ARRAY_2x2x2;
            for ( LWORD i = 0; i < 2; i++ )
                {   
                for ( LWORD j = 0; j < 2; j++ )
                    {
                    for ( LWORD k = 0; k < 2; k++ )
                        {
                        rfp_local_measure[hd][local_var_num].data.array_2_2_2_local[i][j][k] = result[0][i][j][k];
                        }
                    }   
                }   
            }               
        }
    else /*not local, requires answer */
        {
        if ( STS_OK != sts )   // If we have a bad status, send back nothing
            {
            ANS_LEN(0);                // reset ans_loc
            ++ans_req;                 // signal the tc we are ready with reply
            }
        else  // send back the data
            {        
            ANS_LEN( (data_pts * sizeof(FLOAT)) ); // set the data length
            for ( LWORD i = 0; i < 2; i++ )
                {   
                for ( LWORD j = 0; j < 2; j++ )
                    {
                    for ( LWORD k = 0; k < 2; k++ )
                        {
                        ANS_FLOAT( result[0][i][j][k] );        // return the data
                        }
                    }
                }
            ++ans_req;        // signal the tc we are ready with reply
            }
        }

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfp_ltx_only_gate(VOID) 
 * 
 *   AP_PTR ->[ WORD ] gate on or off
 */
EXPORT APK_RET_TYPE rfp_ltx_only_gate(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    RFP_GATE_MODES  gate_sts;

    DBX_BEGIN("rfp_gate");

    gate_sts = (RFP_GATE_MODES)AP_WORD();
    if(gate_sts & RFP_GATE_LIST)
        {
        gate_sts = (RFP_GATE_MODES)(gate_sts & ~RFP_GATE_LIST); //turn off list bit
        for(WORD x=0; x<port_list.length; x++)
            {
            sts = rfmp_tm->gate_ltx_only_src_port ( port_list.ports[x],
                                                    rfp_to_rfmp_gate_modes( gate_sts  ) );
            if(local_fault_ck ( sts, &retval, __LINE__ ))
                break;
            }
        }
    else //Gate them all off
        {
        for(WORD x=1; x<= RFP_MAX_PORTS; x++)
            {
            sts = rfmp_tm->gate_ltx_only_src_port (x, rfp_to_rfmp_gate_modes( gate_sts  ) );
            if(local_fault_ck ( sts, &retval, __LINE__ ))
                break;
            }
        }
        
    DBX_END();
    return(retval);
    }



/*-h- EXPORT APK_RET_TYPE rfp_clear_cals(VOID) 
 * 
 *   AP_PTR ->[ WORD ] cal table to clear
 */
EXPORT APK_RET_TYPE rfp_clear_cals(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    RFP_CALFACTOR_TAB caltab;
    
    DBX_BEGIN("rfp_clear_cals");
    caltab = (RFP_CALFACTOR_TAB)AP_WORD();
    sts = rfmp_tm->clear_calfactors( rfp_to_rfmp_calfactor_tab(caltab) );
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_add_gen_calfactor(VOID) 
 * 
 *    AP_PTR ->[ WORD   ]  Which generator
 *             [ WORD   ]  Which generator mode
 *             [ DOUBLE ]  Which gen output level
 *             [ FLOAT  ]  calfactor
 * 
 */
EXPORT APK_RET_TYPE rfp_add_gen_calfactor(VOID)
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    WORD gen;
    WORD mode;
    DOUBLE level;
    FLOAT  calfactor;
    
    DBX_BEGIN("rfp_add_gen_calfactor");
    gen       = AP_WORD();
    mode      = AP_WORD();
    level     = AP_DOUBLE();
    calfactor = AP_FLOAT();

    sts = rfmp_tm->add_calfactor ( RFMP_GEN_LEVEL_CAL, gen, mode, level, calfactor );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return (retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_read_gen_calfactor(VOID) 
 * 
 *    AP_PTR ->[ WORD   ]  Which generator
 *             [ WORD   ]  Which generator mode
 *             [ DOUBLE ]  Which gen output level
 * 
 */
EXPORT APK_RET_TYPE rfp_read_gen_calfactor(VOID)
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    WORD gen;
    WORD mode;
    DOUBLE level;
    FLOAT  calfactor;
    RFP_CALFACTOR_SOURCE calsrc;
    
    DBX_BEGIN("rfp_read_gen_calfactor");
    gen    = AP_WORD();
    calsrc = (RFP_CALFACTOR_SOURCE)AP_WORD();
    mode   = AP_WORD();
    level  = AP_DOUBLE();

    sts = rfmp_tm->get_calfactor ( RFMP_GEN_LEVEL_CAL, gen, mode, level,
                                   rfp_to_rfmp_calfactor_source( calsrc ), &calfactor );
             
    local_fault_ck ( sts, &retval, __LINE__ );
    ANS_LEN(sizeof(FLOAT));
    ANS_FLOAT(calfactor);
    ++ans_req;
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return (retval);
    }


/*-h- EXPORT APK_RET_TYPE rfp_add_cals(VOID) 
 *
 *    OPCODE   [RFP_ADD_CAL] 
 *    AP_PTR ->[ WORD  ] what kind of caltable
 *             [ DOUBLE ]  frequency
 *             if ( IS_SCALAR_PATH(caltab) )
 *                 [ WORD   ]  src/meas path
 *                 [ FLOAT  ]  calfactor
 *             else // VECTOR PATH
 *                 [ WORD  ] measure rfpath
 *                 [ LWORD ] onetone or twotone src path
 *                 [ WORD  ] source path
 *                 [ WORD  ] error term
 *                 [ LWORD ]  NULL        
 *        VD_PTR-> [ FLOAT  ]  calfactor[0]
 *                 [ FLOAT  ]  calfactor[1]
 * Adds a calfactor
 */
EXPORT APK_RET_TYPE rfp_add_cals(VOID)
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;

    FLOAT             calfactor[NUM_RFP_COMPLEX_NUM] = {0.0,0.0}; /* dB */
    RFP_CALFACTOR_TAB caltab;     /* All Calfactors */
    DOUBLE            freq;       /* All Calfactors */
    WORD              path;       /* Scalar Only */
    WORD              port;       /* Scalar & 1-port vector */
    WORD              srcpath;    /* Vector Only */
    WORD              measpath;   /* Vector Only */
    RFP_TONE_TYPE     tone_type;  /* Vector Only */
    WORD              err_term;   /* Vector Only */
    LWORD             junk;       /* Vector Only */
    WORD              srcport;    /* 2-Port Vector Only */
    WORD              measport;   /* 2-Port Vector Only */

    DBX_BEGIN("rfp_add_cals");

    caltab = (RFP_CALFACTOR_TAB)AP_WORD();
    freq   = AP_DOUBLE();

    /* Only one port is allowed at a time */
    if((port_list.length == 0) || (port_list.length >1)) sts = RFP_INVALID_PORT_DATA ;
    else if ( IS_SCALAR_PATH(caltab) )
        {
        port       = port_list.ports[0];
        path       = AP_WORD();
        calfactor[RFP_REAL_NUM] = AP_FLOAT();
        sts = rfmp_tm->add_calfactor ( rfp_to_rfmp_calfactor_tab( caltab ),
                                       port, path, freq, calfactor[RFP_REAL_NUM] );
        }
    else if ( IS_VECTOR_PATH(caltab) ) /* VECTOR CALFACTOR */
        {
        measpath   = AP_WORD();
        tone_type  = (RFP_TONE_TYPE)AP_LWORD();
        srcpath    = AP_WORD();
        err_term   = AP_WORD();
        junk       = AP_LWORD();
        calfactor[RFP_REAL_NUM] = VD_FLOAT();
        calfactor[RFP_IMAG_NUM] = VD_FLOAT();

        if ( IS_TWOPORT_PATH(caltab) )
            {
            measport  = port_list.ports[0];
            srcport   = port_list2.ports[0]; 
            sts = rfmp_tm->add_twoport_calfactor ( rfp_to_rfmp_calfactor_tab( caltab ),
                                                   measport, srcport, measpath,
                                                   rfp_to_rfmp_tone_type( tone_type ),
                                                   srcpath, err_term,
                                                   freq, calfactor );
            }
        else /* Oneport */
            {
            port  = port_list.ports[0];
            sts = rfmp_tm->add_oneport_calfactor ( rfp_to_rfmp_calfactor_tab( caltab ),
                                                   port, measpath,
                                                   rfp_to_rfmp_tone_type( tone_type ),
                                                   srcpath, err_term,
                                                   freq, calfactor );
            }
       }
    else  sts = RFP_BAD_CALFACTOR_TYPE;
            
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_add_cals_embedded(VOID) 
 *
 *    OPCODE   [RFP_ADD_CAL_EMBEDDED] 
 *    AP_PTR ->[ WORD  ] what kind of caltable
 *             [ WORD  ] ltx_only or embedded all rfpaths?
 *             [ DOUBLE ]  frequency
 *              If embedded LTX_INTERNAL_USE_ONLY Specified meas rfpath
 *                 [ WORD  ] measure rfpath
 *              Else Embedded all meas rfpath's
 *                 [ LWORD ]  NULL        
 *        VD_PTR-> [ FLOAT  ]  calfactor[0]
 *                 [ FLOAT  ]  calfactor[1]
 *                 [ FLOAT  ]  calfactor[2]
 *                 [ FLOAT  ]  calfactor[3]
 *                 [ FLOAT  ]  calfactor[4]
 *                 [ FLOAT  ]  calfactor[5]
 *                 [ FLOAT  ]  calfactor[6]
 *                 [ FLOAT  ]  calfactor[7]
 *
 * Adds an embedded VECTOR calfactor
 */
EXPORT APK_RET_TYPE rfp_add_cals_embedded(VOID)
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;

    FLOAT             calfactor[NUM_RFP_COMPLEX_NUM] = {0.0,0.0}; /* dB */
    FLOAT             calfactor_emb[NUM_RFP_E_TERMS_04][NUM_RFP_COMPLEX_NUM] = {{0.0,0.0},{0.0,0.0},{0.0,0.0},{0.0,0.0}}; /* dB */
    RFP_CALFACTOR_TAB caltab;     /* All Calfactors */
    DOUBLE            freq;       /* All Calfactors */
    WORD              srcpath=RFMP_VECTOR_SRCPATH;    /* Vector Only */
    WORD              measpath;   /* Vector Only */
    RFP_TONE_TYPE     tone_type=RFP_ONETONE;  /* Vector Only */
    WORD              err_term;   /* Vector Only */
    LWORD             junk;       /* Vector Only */
    WORD              port=0;     /* 1-Port Vector Only */
    WORD              srcport=0;  /* 2-Port Vector Only */
    WORD              measport=0; /* 2-Port Vector Only */
    WORD              emb_flag;   /* flag measpath */
    WORD              twotone_flag = 0;   /* flag 1= twotone */
    WORD              path,start,finish = 0;
    
    DBX_BEGIN("rfp_add_cals_embedded");

    caltab   = (RFP_CALFACTOR_TAB)AP_WORD();
    if (RFP_SRC_TO_DUT  == caltab) twotone_flag = AP_WORD();

    emb_flag = AP_WORD();
    freq   = AP_DOUBLE();

    /* Only one port is allowed at a time */
    if((port_list.length == 0) || (port_list.length >1)) sts = RFP_INVALID_PORT_DATA ;
    else if ( IS_USER_VECTOR_CALTAB(caltab) ) /* VECTOR CALFACTOR */
        {
        if (IS_USER_TWOPORT_CALTAB(caltab))
            {
            srcport  = port_list2.ports[0];
            measport = port_list.ports[0];
            }
        else  port = port_list.ports[0];

        if ( emb_flag ) /* All meas rfpaths's */
            {
            start  = 0;
            finish = (NUM_MEAS_GAIN_SUBPATHS - 1);
            }
        else  // If the path is specified, use it for the start and finish
            {
            start    = AP_WORD();
            finish   = start;
            }
        junk       = AP_LWORD();              
        for (err_term = RFP_04_S11; err_term <= RFP_04_S22; err_term++)
            {
            calfactor_emb[err_term][RFP_REAL_NUM] = VD_FLOAT();
            calfactor_emb[err_term][RFP_IMAG_NUM] = VD_FLOAT();
            }  

        /* Do all measure rfpaths */
        for (measpath = start; measpath <= finish; measpath++)
            {                        
            for (err_term = RFP_04_S11; err_term <= RFP_04_S22; err_term++)
                {       
                calfactor[RFP_REAL_NUM]= calfactor_emb[err_term][RFP_REAL_NUM];
                calfactor[RFP_IMAG_NUM]= calfactor_emb[err_term][RFP_IMAG_NUM];
                if (IS_USER_TWOPORT_CALTAB(caltab))
                    {
                    sts = rfmp_tm->add_twoport_calfactor ( rfp_to_rfmp_calfactor_tab( caltab ),
                                                           measport, srcport, measpath,
                                                           rfp_to_rfmp_tone_type( tone_type ),
                                                           srcpath, err_term+1,
                                                           freq, calfactor );
                    }
                else
                    {
                    sts = rfmp_tm->add_oneport_calfactor ( rfp_to_rfmp_calfactor_tab( caltab ),
                                                           port, measpath,
                                                           rfp_to_rfmp_tone_type( tone_type ),
                                                           srcpath, err_term+1,
                                                           freq, calfactor );
                    }
                }      
            }
            
        }                    
    else if (IS_USER_SCALAR_CALTAB(caltab))
        // Source or Measure user caltabs
        {
        port = port_list.ports[0];
        if ( emb_flag ) /* All paths */
            {
            start  = 0;
            if (RFP_SRC_TO_DUT  == caltab)
                {
                if (1 == twotone_flag)
                    {
                    finish  = (NUM_RFP_SRC_TWOTONE_PATHS - 1);
                    finish += RFP_SRC_TO_DUT_TWOTONE_INCR;
                    start   = RFP_SRC_TO_DUT_TWOTONE_INCR;
                    }
                else  finish = (NUM_RFP_SRC_PATHS - 1);
                }
            else if (RFP_DUT_TO_MEAS == caltab)  finish = (NUM_MEAS_GAIN_SUBPATHS - 1);
            }
        else  // If the path is specified, use it for the start and finish
            {
            if ((RFP_SRC_TO_DUT == caltab) && (1 == twotone_flag) )
                {
                start    = AP_WORD() + RFMP_SRC_TO_DUT_TWOTONE_INCR;
                finish   = start;
                }
            else
                {
                start    = AP_WORD();
                finish   = start;
                }
            }
        
        calfactor[RFP_REAL_NUM] = AP_FLOAT();
        for (path = start; path <= finish; path++)
            {
            sts = rfmp_tm->add_calfactor ( rfp_to_rfmp_calfactor_tab(caltab),
                                           port, path, freq, calfactor[RFP_REAL_NUM] );
            }
        }
    else  sts = RFP_BAD_CALFACTOR_TYPE;
            
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfp_prepare_cals(VOID) 
 * 
 *   Nothin' but opcode, baby!
 */
EXPORT APK_RET_TYPE rfp_prepare_cals(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;

    DBX_BEGIN("rfp_prepare_cals");
    sts = rfmp_tm->prepare_calfactors();
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_enable_cal_mode(VOID) 
 * 
 * 
 */
EXPORT APK_RET_TYPE rfp_enable_cal_mode(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;

    DBX_BEGIN("rfp_enable_cal_mode");
    sts = rfmp_tm->enable_cal_mode(get_current_head());
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfp_nop(VOID) 
 * 
 *   This routine is used to block on the previous statement from Cadence
 */
EXPORT APK_RET_TYPE rfp_nop(VOID)
    {
    APK_RET_TYPE retval = CONT_AP;
    DBX_BEGIN("rfp_nop");
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_read_err_buf(VOID) 
 * 
 *       Returns the contents of the global error buffer
 * 
 */
EXPORT APK_RET_TYPE rfp_read_err_buf(VOID)
    {
    DBX_BEGIN("read_err_buf");
    BYTE len;
    TEXT local_err_buf[RFP_ERR_BUF_SZ];

    /* First, copy the error buffer to the local buf */
    strncpy(local_err_buf, global_err_buf, RFP_ERR_BUF_SZ);
    local_err_buf[RFP_ERR_BUF_SZ - 1] = '\0';  /* Ensure null termination for strlen */
    len = (BYTE)strlen(local_err_buf);
    
    /* Push the total data size */
    ANS_LEN( sizeof (BYTE) +  sizeof (BYTE) + len );

    /* Push the len and maxlen */
    ANS_BYTE(RFP_ERR_BUF_SZ - 1);
    ANS_BYTE(len);

    /* Now push the data */
    strcpy((TEXT *)ans_ptr.b, local_err_buf);
    ans_req++;      /* Note that an answer was requested */

    DBX_END();
    return (CONT_AP);
    }

/*-h- EXPORT APK_RET_TYPE rfp_read_status(VOID) 
 * 
 *   read_status fills in and returns the status display info for the RFP.     :
 *   OPCODE = RFP_RD_STATUS  
 * 
 */
EXPORT APK_RET_TYPE rfp_read_status(VOID)
    {
    LWORD sts              =STS_OK; 
    WORD i;
    WORD hd;
    RFP_STATUS   *s;

    DBX_BEGIN("read_status");

    hd = get_current_head();

    for (i = 0; i<NUM_RF_GEN; i++)  global_status_buf.gen_status[i].is_valid  = FALSE;
    
    ANS_LEN(sizeof(RFP_STATUS));
    s = (RFP_STATUS *) ans_ptr.b;

    /* First clear the status struct and get the TM status */
    sts = rfmp_tm->get_status(&global_status_buf);
    convert_rfmp_to_rfp_sts ( &global_status_buf, &rfp_glbl_sts );
    
    memcpy((BYTE *)s, (BYTE *)&rfp_glbl_sts, sizeof(RFP_STATUS));
    
    /* Now get the baseline status */
    for ( i = 0; i < RFP_MAX_PORTS; i++ )
        {
        s->rfp_baselines[i] = get_current_tm_baseline ( hd, "rfp", i+1 );
        }
    
    ans_req++;      /* Note that an answer was requested */

    DBX_END();
    return (CONT_AP);
    }
/*-h-   EXPORT APK_RET_TYPE rfp_reset()
 *
 *  Disconnect all the RFP connections.
 *
 ..............................................................................
 :                                                                            :
 :             [ RFP_RESET ]                                                 :
 :  AP_PTR  -> [<WORD>] = Type reset; rfp, generator, or all                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_reset()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    RFP_RESET_TYPE type;
    WORD hd = get_current_head();

    DBX_BEGIN("rfp_reset");

    type = (RFP_RESET_TYPE)AP_WORD();

    sts = rfmp_tm->reset_rfmp(rfp_to_rfmp_reset_type(type));
    set_global_lo_src( hd, FALSE);
    local_fault_ck ( sts, &retval, __LINE__ );
    
    DBX_END();

    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_lo_src()
 *
 *  Wrapper for "enable rfp lo to source" statement 
 *
 ..............................................................................
 :                                                                            :
 :             [ RFP_ENABLE_LO_SRC ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_lo_src()
    {
    LWORD sts           =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    WORD hd = get_current_head();


    DBX_BEGIN("rfp_lo_src");

    set_global_lo_src( hd, TRUE );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();

    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_lo_meas()
 *
 *  Wrapper for "enable rfp lo to measure" statement 
 *
 ..............................................................................
 :                                                                            :
 :             [ RFP_ENABLE_LO_MEAS ]                                         :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_lo_meas()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    WORD hd = get_current_head();

    DBX_BEGIN("rfp_lo_meas");

    sts=rfmp_tm->enable_lo(USE_AS_MEASURE);
    set_global_lo_src( hd, FALSE );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();

    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_port_wd()
 *
 *  Wrapper to process a port number passed as a word. Updates port_list
 *
 ..............................................................................
 :                                                                            :
 :             [ RFP_PORT_WD ]                                                 :
 :  AP_PTR->   [ port num   ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_port_wd ()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    
    DBX_BEGIN("rfp_port_wd");
    
    port_list.length   = 1;
    port_list.ports[0] = AP_WORD();
    if(port_list.ports[0] <=0 || port_list.ports[0] > RFP_MAX_PORTS)
        {
        DEBUG_(printf("### Bad Port Number (%d) specified\n",port_list.ports[0]));
        sts = RFP_INVALID_PORT_DATA;
        local_fault_ck ( sts, &retval, __LINE__ );
        port_list.length   = 0;
        port_list.ports[0] = 0;
        } 
    DEBUG_(printf("length=%d port=%d retval=%d\n",port_list.length,
                  port_list.ports[0],retval));
    DBX_END();

    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_port_set()
 *
 *  Wrapper to process a set of port numbers. Updates port_list
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_PORT_SET                                        :
 :  AP_PTR  -> [set length  ]                                                 :
 :  ANS_PTR -> [set word    ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_port_set ()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    
    WORD set_data, set_length, x, mask, index;

    DBX_BEGIN("rfp_port_set");
    
    set_length = AP_WORD();
    set_data   = AP_WORD();

    if((set_length == 0) || (set_length > RFP_MAX_PORTS) ||
       (set_data == 0))
        {
        DEBUG_(printf("### NULL Port set or Port set to large specified\n"));
        sts = RFP_INVALID_PORT_DATA;
        local_fault_ck ( sts, &retval, __LINE__ );
        port_list.length   = 0;
        port_list.ports[0] = 0;
        }
    else
        {           
        for(x=0, mask=1, index = 0; x < RFP_MAX_PORTS; x++, mask <<=1)
            {
            if(set_data & mask)
                port_list.ports[index++] = x+1;
            }
        port_list.length =index; 
        }

    DEBUG_(printf("setLength=%d setData=%x port length=%d ports:\n",set_length, set_data, port_list.length));
    for(x=0; x < port_list.length; x++)
        DEBUG_(printf("%d\n",port_list.ports[x]));
        
    DBX_END();
    return(retval);}

/*-h-   EXPORT APK_RET_TYPE rfp_port_list_c()
 *
 *  Wrapper to process a list of port numbers passed as constants. Updates port_list
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_PORT_LIST_C]                                    :
 :  AP_PTR  -> [<word>] no_lements                                              
 :             [<word>] elem #1                                             :
 :             [<word>]   .   
 :             [<word>] elem #n     
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_port_list_c ()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    
    WORD list_length, x;

    DBX_BEGIN("rfp_port_list_c");
    
    list_length = AP_WORD();

    if((list_length == 0) || (list_length > RFP_MAX_PORTS))
        {
        DEBUG_(printf("### NULL Port list or Port list to large specified\n"));
        sts = RFP_INVALID_PORT_DATA;
        local_fault_ck ( sts, &retval, __LINE__ );
        port_list.length   = 0;
        port_list.ports[0] = 0;
        }
    else
        {           
        port_list.length =list_length; 
        for(x=0; x < list_length; x++)
            {        
            port_list.ports[x] = AP_WORD();
            if((port_list.ports[x] <=0) || (port_list.ports[x] >
                                            RFP_MAX_PORTS))
                {
                DEBUG_(printf("### Bad Port Number (%d) specified\n",port_list.ports[x]));
                sts = RFP_INVALID_PORT_DATA;
                local_fault_ck ( sts, &retval, __LINE__ );
                port_list.length   = 0;
                port_list.ports[0] = 0;
                }
            }
        }

    DEBUG_(printf("list_length=%d ports:\n",list_length))
        ;
    for(x=0; x < port_list.length; x++)
        DEBUG_(printf("%d\n",port_list.ports[x]));
        
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_port_list_v()
 *
 *  Wrapper to process a list of port numbers passed as VD data. Updates port_list.
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_PORT_LIST_V  ]                                                 :
 :  AP_PTR  -> [Dummy Word       ]                                                 :
 :  ANS_PTR -> [Dummy Word       ]                                                 :
 :
 :   VD_DATA   [num of elements  ] 
 :             [element #1       ]
 :             [       .         ]
 :             [element #n       ]
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_port_list_v ()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    
    WORD list_length, x;
    
    DBX_BEGIN("rfp_port_list_v");
    x           = AP_WORD();/* pop off dummies */
    x           = AP_WORD();
    list_length = VD_WORD();

    if((list_length == 0) || (list_length > RFP_MAX_PORTS))
        {
        DEBUG_(printf("### NULL Port list or Port list to large specified\n"));
        sts = RFP_INVALID_PORT_DATA;
        local_fault_ck ( sts, &retval, __LINE__ );
        port_list.length   = 0;
        port_list.ports[0] = 0;
        }
    else
        {           
        port_list.length =list_length; 
        for(x=0; x < list_length; x++)
            {
            port_list.ports[x] = VD_WORD();
            if((port_list.ports[x] <=0) || (port_list.ports[x] >
                                            RFP_MAX_PORTS))
                {
                DEBUG_(printf("### Bad Port Number (%d) specified\n",port_list.ports[x]));
                sts = RFP_INVALID_PORT_DATA;
                local_fault_ck ( sts, &retval, __LINE__ );
                port_list.length   = 0;
                port_list.ports[0] = 0;
                }
            }
            
        }

    DEBUG_(printf("list_length=%d ports:\n",list_length));
    for(x=0; x < port_list.length; x++)
        DEBUG_(printf("%d\n",port_list.ports[x]));
        
    DBX_END();
    return(retval);

    return(0);}

/*-h-   EXPORT APK_RET_TYPE rfp_pin()
 *
 *  Calls pin_to_port to convert pin number into list of RFP ports.
 *  List of ports is stored in port_list.ports[]
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_PIN]                                                 :
 :  AP_PTR  -> [<word>]Pin Number                                             :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_pin ()
    {
    WORD retval = CONT_AP;
    WORD pin_num;
    LWORD        sts = STS_OK;

    DBX_BEGIN("rfp_pin");
    
    pin_num = AP_WORD();
    retval = pin_to_port_list(pin_num, 0);
    if(!port_list.length)
        {
        sts = RFP_INVALID_PIN_DATA;
        local_fault_ck ( sts, &retval, __LINE__ );
        }
    
    if(retval==CONT_AP)
        {
        DEBUG_NF(WORD x);
        DEBUG_(printf("Pin is: %d : ",pin_num));
        DEBUG_(printf("Ports are: "));
        DEBUG_(for(x=0; x < port_list.length; x++) printf("%d, ",port_list.ports[x]));
        DEBUG_(printf("\n"));
        }

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_pin_list_c()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_PIN_LIST_C]                                                 :
 :  AP_PTR  -> [<word>] no_elements                                                 :
 :             [<word>] Pin #1
 :             [<word>]   .
 :             [<word>] Pin #n                                                               :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_pin_list_c ()
    {
    LWORD        sts = STS_OK;
    APK_RET_TYPE retval = CONT_AP;
    WORD list_length;
    WORD x;

    DBX_BEGIN("rfp_pin_list_c");

    list_length = AP_WORD();

    if(list_length == 0)
        {
        DEBUG_(printf("### NULL Pin list specified\n"));
        local_fault_ck (RFP_INVALID_PIN_DATA, &retval, __LINE__ );
        }
    else
        {
        port_list.length=0;//Used as starting index into port_list.ports[]
                           // in pin_to_port_list()
        while(list_length--)
            {        
            if((retval=pin_to_port_list(AP_WORD(), port_list.length)) == ABORT_AP)
                break;
            }
        }

    if(retval==CONT_AP)//Check for valid RFP ports
        {
         if((port_list.length <=0) || (port_list.length > RFP_MAX_PORTS))
             {
             DEBUG_(printf("### No Ports or too many ports specified\n"));
             sts = RFP_INVALID_PIN_DATA;
             }
         else
             {
             for(x = 0; x<port_list.length; x++)
                 {
                 if((port_list.ports[x] == 0) || port_list.ports[x] > RFP_MAX_PORTS)
                     {
                     DEBUG_(printf("### Illegal port numberspecified %d\n",port_list.ports[x]));
                     sts = RFP_INVALID_PIN_DATA;
                     break;
                     }
                 }
            }
        if ( STS_OK != sts ) local_fault_ck ( sts, &retval, __LINE__ );
        }

    if(retval==CONT_AP)
        {
        DEBUG_(printf("Pin list len: %d : ",list_length));
        DEBUG_(printf("Ports are: "));
        DEBUG_(for(x=0; x < port_list.length; x++) printf("%d, ",port_list.ports[x]));
        DEBUG_(printf("\n"));
        }
        

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_pin_list_v ()
 *
 *  
 :                                                                            :
 :             [RFP_PORT_LIST_V  ]                                                 :
 :  AP_PTR  -> [<word>] dummy                                                
 :             [<word>] dummy                                                 :
 :
 :   VD_DATA   [<word>] num of pins   
 :             [<word>] pin #1       
 :             [<word>]   .         
 :             [<word>] pin  #n       
 :............................................................................:
 *
 *
 */
EXPORT APK_RET_TYPE rfp_pin_list_v ()
    {
    APK_RET_TYPE retval = CONT_AP;
    WORD list_length;
    WORD x;

    DBX_BEGIN("rfp_pin_list_v");

    x           = AP_WORD();/* pop off dummies */
    x           = AP_WORD();
    list_length = VD_WORD();

    if(list_length == 0)
        {
        DEBUG_(printf("### NULL Pin list specified\n"));
        local_fault_ck (RFP_INVALID_PIN_DATA, &retval, __LINE__ );
        }
    else
        {
        port_list.length=0;//Used as starting index into port_list.ports[]
                           // in pin_to_port_list()
        while(list_length--)
            {        
            if((retval=pin_to_port_list(VD_WORD(), port_list.length)) == ABORT_AP)
                break;
            }
        }

    if(retval==CONT_AP)//Check for valid RFP ports
        {
         if((port_list.length <=0) || (port_list.length > RFP_MAX_PORTS))
             {
             DEBUG_(printf("### No Ports or too many ports specified\n"));
             local_fault_ck (RFP_INVALID_PIN_DATA, &retval, __LINE__ );
             }
         else
             { 
             for(x = 0; x<port_list.length; x++)
                 {
                 if((port_list.ports[x] == 0) || port_list.ports[x] > RFP_MAX_PORTS)
                     {
                     DEBUG_(printf("### Illegal port numberspecified %d\n",port_list.ports[x]));
                     local_fault_ck (RFP_INVALID_PIN_DATA, &retval, __LINE__ );
                     break;
                     }
                 }
            }
        }

    if(retval==CONT_AP)
        {
        DEBUG_(printf("Pin list len: %d : ",list_length));
        DEBUG_(printf("Ports are: "));
        DEBUG_(for(x=0; x < port_list.length; x++) printf("%d, ",port_list.ports[x]));
        DEBUG_(printf("\n"));
        }
        
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process
 *    'wait for rfp to settle [timeout of <fexpr> [status into <bool>] ]'
 *
 */
EXPORT APK_RET_TYPE rfp_wait ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    BOOL is_settled = FALSE;
    FLOAT timeout = 300.0;  /* limit of 300 sec */
    RFP_MISC_FLAGS flags;

    DBX_BEGIN("rfp_wait");

    flags = (RFP_MISC_FLAGS)AP_WORD();
    if ( flags & FL_TIMEOUT_SPECIFIED ) timeout = AP_FLOAT();
    
    sts = rfmp_tm->wait_to_settle ( timeout, &is_settled );
    local_fault_ck ( sts, &retval, __LINE__ );

    if ( flags & FL_RETURN_STATUS )
        {
        /* Return the settle status */
        ANS_LEN(sizeof(WORD));     // Cadence Booleans are Words
        ANS_WORD ( (WORD)is_settled );
        ++ans_req;                 // signal the tc we are ready with reply
        }

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_settled ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    BOOL is_settled = FALSE;
    
    DBX_BEGIN("rfp_settled");
    sts = rfmp_tm->get_settle_status ( &is_settled );

    /* Return the settle status */
    ANS_LEN(sizeof(WORD));     // Cadence Booleans are Words
    ANS_WORD ( (WORD)is_settled );
    ++ans_req;                 // signal the tc we are ready with reply
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_connect_src()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_CONN_SRC ]                                                 :
 :  AP_PTR  -> [ options     ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_connect_src ()
    {
    LWORD sts              =STS_OK; 
    WORD   retval = CONT_AP;
    RFP_CONN_SRC_OPTIONS options;
    RFMP_CONN_SRC_OPTIONS rfmp_opt;
    WORD          reqd_baseline = 0;
    
    DBX_BEGIN("rfp_connect_src");
    options = (RFP_CONN_SRC_OPTIONS)AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    for(WORD x=0; x<port_list.length; x++)
        {
        rfmp_opt = rfp_to_rfmp_conn_src_options(port_list.ports[x], options );
        if ( STS_OK == sts ) sts = rfmp_tm->conn_source(rfmp_opt,
                                                        port_list.ports[x]);
        if(local_fault_ck ( sts, &retval, __LINE__ ))
            break;
        }

    DEBUG_(printf("option=%d\n",options));
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_connect_meas()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_CONN_MEAS ]                                                 :
 :  AP_PTR  -> [ options      ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_connect_meas ()
    {
    LWORD sts              =STS_OK; 
    WORD  retval = CONT_AP;
    RFP_CONN_MEAS_OPTIONS options;
    WORD          reqd_baseline = 0;
    
    DBX_BEGIN("rfp_connect_meas");

    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    options = (RFP_CONN_MEAS_OPTIONS)AP_WORD();
    for(WORD x=0; x<port_list.length; x++)
        {
        if ( STS_OK == sts ) sts = rfmp_tm->conn_meas((RFMP_CONN_MEAS_OPTIONS)options,
                                                      port_list.ports[0]);
        if(local_fault_ck ( sts, &retval, __LINE__ ))
            break;
        }
    
    DEBUG_(printf("option=%d\n",options));
    DBX_END();
    return(retval);
    }



/*-h-   EXPORT APK_RET_TYPE rfp_disconnect_all ()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_DISCONNECT_ALL  ]                                                 :
 :  AP_PTR  -> [ options           ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_disconnect_all()
    {
    LWORD sts              =STS_OK; 
    WORD x, retval =CONT_AP; ;
    RFP_CONNECT_TYPE option;
    
    DBX_BEGIN("rfp_disconnect_all");
    option =(RFP_CONNECT_TYPE) AP_WORD();

    for(x=0; x < RFP_MAX_PORTS; x++)
        {
        sts = rfmp_tm->disconnect(rfp_to_rfmp_connect_type( option ), x+1);
        if(local_fault_ck ( sts, &retval, __LINE__ ))
            break;
        }
        
    
    DEBUG_(printf("option=%d\n",option));
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE  rfp_disconnect_ports ()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_DISCONNECT_PORTS  ]                                                 :
 :  AP_PTR  -> [options            ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_disconnect_ports ()
    {
    LWORD sts              =STS_OK; 
    WORD x,  retval=CONT_AP ;
    RFP_CONNECT_TYPE options;

    DBX_BEGIN("rfp_disconnect_ports");
    options = (RFP_CONNECT_TYPE) AP_WORD();

    for(x=0; x < port_list.length; x++)
        {
        sts = rfmp_tm->disconnect(rfp_to_rfmp_connect_type( options ), port_list.ports[x]);
        if(local_fault_ck ( sts, &retval, __LINE__ ))
            break;
        }
        
    
    DEBUG_(printf("option=%d\n",options));
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_set_src_phase( VOID ) 
 * 
 *  Wrapper to process set rfp N source output phase <unit> to <fexpr> [on aux gen[erator]]
 *
 :                                                                            :
 :             [RFP_SET_SRC_PHASE ]                                                 :
 :  AP_PTR->   [ <float>  ] -- phase
 :             [ <WORD>   ] -- phase units (deg/rad)
 :             [ <WORD>   ] -- gen (any,rf,aux)
 * 
 */
EXPORT APK_RET_TYPE rfp_set_src_phase( VOID )
    {
    LWORD sts =STS_OK; 
    WORD  retval=CONT_AP ;
    RFP_ANGLE_UNITS units;
    SHORT_GEN_TYPE  gen_type;
    FLOAT           phase;
    WORD            i;
    WORD            port;
    
    DBX_BEGIN("rfp_set_src_phase");
    phase    = AP_FLOAT();
    units    = (RFP_ANGLE_UNITS) AP_WORD();
    gen_type = (SHORT_GEN_TYPE)  AP_WORD();

    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts = rfmp_tm->set_src_phase(port, gen_type,
                                     (RFMP_ANGLE_UNITS)units, phase);
        }
    
    local_fault_ck ( sts, &retval, __LINE__ ) ;

    DBX_END();
    return(retval);
    }




/*-h-   EXPORT APK_RET_TYPE rfp_set_src_fast()
 *
 *  Wrapper to process (set rfp <port> source to fast range) syntax
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_FAST ]                                                 :
 :  AP_PTR->   [ <WORD>  ] --mode    
 :             [ <float> ] --max level
 :             [ <WORD>  ] --max level flag(dbm, volts, or NO_ENTRY)
 :             if ( max_level_flag != NO_ENTRY )
 :                 {
 :                 [ <float> ] --min level
 :                 [ <word>  ] --min level flag (dbm or volts)
 :                 }                                                           :
 :                                                                            :
 :............................................................................:
 *
 *  Note that the max_units argument is overloaded.  NO_ENTRY on this argument
 *  implies the use of the default arguments.  Note that this statement can control
 *  either onetone, or twotone with aux at the default.
 */
EXPORT APK_RET_TYPE rfp_set_src_fast ( VOID )
    {
    WORD retval = CONT_AP;
    LWORD sts = STS_OK;
    FLOAT max, min;
    RFP_RANGE_MODE mode;
    RFP_VOLTS_DBM  max_flag, min_flag;
    WORD          reqd_baseline = 2;
    WORD port;
    WORD i ;
    
    DBX_BEGIN("rfp_set_src_fast");

    mode     = (RFP_RANGE_MODE) AP_WORD();
    max      = AP_FLOAT();
    max_flag = (RFP_VOLTS_DBM) AP_WORD();
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( NO_ENTRY == max_flag )
        {
        // Tell the tm fast mode to use l1 and l2 defaults
        for ( i = 0; i < port_list.length; i++ )
            {
            if ( STS_OK != sts )  break;
        
            port = port_list.ports[i];
            sts = rfmp_tm->fast_mode(port, NO, NO, rfp_to_rfmp_range_mode( mode ),
                                                      0.0,0.0,0.0,0.0);
            }
        }
    else 
        {
        // Defaults for l2 params 
        min      = AP_FLOAT();
        min_flag = (RFP_VOLTS_DBM) AP_WORD();
        if      ( RFP_DBM   == max_flag ) max = max; // Do nothing
        else if ( RFP_VOLTS == max_flag ) max = voltsToDbm ( max );
        else
            {
            if ( STS_OK == sts ) sts = RFP_SW_FAULT;
            local_fault_ck ( sts, &retval, __LINE__ );
            return retval;
            }
        
        if      ( RFP_DBM   == min_flag ) min = min; // Do nothing
        else if ( RFP_VOLTS == min_flag ) min = voltsToDbm ( min );
        else
            {
            if ( STS_OK == sts ) sts = RFP_SW_FAULT;
            local_fault_ck ( sts, &retval, __LINE__ );
            return retval;
            }
        // Tell the tm fast mode to use specified l1, but use l2 default
        for ( i = 0; i < port_list.length; i++ )
            {
            if ( STS_OK != sts )  break;
        
            port = port_list.ports[i];
            sts = rfmp_tm->fast_mode(port, YES, NO, rfp_to_rfmp_range_mode( mode ),
                                     max,0.0,min,0.0);
            }
        }
    local_fault_ck ( sts, &retval, __LINE__ );
    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_src_fast_tt()
 *
 *  Wrapper to process (set rfp <port> source to fast range) syntax
 *       with two tone specified.
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_FAST_TT ]                                                 :
 :  AP_PTR->   [ <word>  ] --Gen flag
 :             [ <float> ] --max level l1
 :             [ <WORD>  ] --max level flag flag(dbm, volts, or NO_ENTRY)
 :             [ <float> ] --max level l2
 :             [ <float> ] --min level l1
 :             [ <word>  ] --min flags (dbm or volts)
 :             [ <float> ] --min level l2                                                :
 :                                                                            :
 :............................................................................:
 *  If we are here, it means that both max/min l1 and l2 were specified.
 */

EXPORT APK_RET_TYPE rfp_set_src_fast_tt ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    RFP_RANGE_MODE gen_flag;
    RFP_VOLTS_DBM max_flag, min_flag;
    FLOAT max, min, max_l2, min_l2;
    WORD  reqd_baseline = 2;
    
    DBX_BEGIN("rfp_set_src_fast_tt");

    gen_flag = (RFP_RANGE_MODE) AP_WORD(); 
    max      = AP_FLOAT();
    max_flag = (RFP_VOLTS_DBM) AP_WORD();
    max_l2   = AP_FLOAT(); 
    min      = AP_FLOAT();
    min_flag = (RFP_VOLTS_DBM) AP_WORD();
    min_l2   = AP_FLOAT();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if      ( RFP_DBM   == max_flag ) max = max; // Do nothing
    else if ( RFP_VOLTS == max_flag )
        {
        max    = voltsToDbm ( max    );
        max_l2 = voltsToDbm ( max_l2 );
        }
    else
        {
        if ( STS_OK == sts ) sts = RFP_SW_FAULT;
        local_fault_ck ( sts, &retval, __LINE__ );
        return retval;
        }
        
    if      ( RFP_DBM   == min_flag ) min = min; // Do nothing
    else if ( RFP_VOLTS == min_flag )
        {
        min    = voltsToDbm ( min    );
        min_l2 = voltsToDbm ( min_l2 );
        }
    else
        {
        if ( STS_OK == sts ) sts = RFP_SW_FAULT;
        local_fault_ck ( sts, &retval, __LINE__ );
        return retval;
        }

    // Tell tm fast mode to use specified l2 and l1
    WORD port;
    WORD i ;
    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts = rfmp_tm->fast_mode(port, YES,YES, rfp_to_rfmp_range_mode( gen_flag ),
                                                  max,max_l2,min,min_l2);
        }
    local_fault_ck ( sts, &retval, __LINE__ );
     
    
    DEBUG_(printf("Gen Flag =%x max_flags=%x Max_level=%.7f Max_l2=%.7f",
                  gen_flag, max_flag, max, max_l2));
    DEBUG_(printf(" Min_flags=%x Min level=%.7f Min l2=%.7f\n",
                  min_flag, min, min_l2));
      
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_src_std ()
 *
 *  Wrapper to process set rfp <word_set_list> source to standard range
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_STD  ]                                                 :
 :   No arguments                                                                         :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_set_src_std ()
    {
    LWORD sts = STS_OK;
    WORD retval     = CONT_AP;
    RFP_VOLTS_DBM x =RFP_VOLTS; /* To keep compiler happy*/ 
    WORD          reqd_baseline = 0;
    WORD port;
    WORD i ;
    
    DBX_BEGIN("rfp_set_src_std");

    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts = rfmp_tm->standard_mode(port, NO, NO, rfp_to_rfmp_volts_dbm( x ), 0, 0);
        }
    local_fault_ck ( sts, &retval, __LINE__ );
       

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_src_std_max()
 *
 *  Wrapper to process set rfp <word_set_list> source to standard range
 *       with max parameter
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_STD_MAX ]                                                 :
 :  AP_PTR->   [ <float> ] --Max level                                                              :
 :             [ <word>  ] --Flags(dbm or volts)
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_set_src_std_max ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    FLOAT max;
    RFP_VOLTS_DBM flags;
    WORD          reqd_baseline = 0;
    WORD port;
    WORD i ;
        
    DBX_BEGIN("rfp_set_src_std_max");

    max   = AP_FLOAT();
    flags = (RFP_VOLTS_DBM) AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts=rfmp_tm->standard_mode(port, YES, NO, rfp_to_rfmp_volts_dbm( flags ), max, 0);
        }
    local_fault_ck ( sts, &retval, __LINE__ );
        

    DEBUG_(printf("Flags=%x Max=%.7f\n",flags,max));
      
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_src_std_tt()
 *
 *  Wrapper to process set rfp <word_set_list> source to standard range
 *       with max parameter and F2 parameter
 *
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_STD_TT ]                                                 :
 :   AP_PTR->  [ <float> ] --Max level
 :             [ <word>  ] --Flags(dbm or volts)
 :             [ <float> ] --l2 level                                                                  :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_set_src_std_tt ()
    {
    LWORD sts = STS_OK; 
    WORD retval = CONT_AP;
    FLOAT max, l2;
    RFP_VOLTS_DBM flags;
    WORD          reqd_baseline = 0;
    WORD port;
    WORD i ;
    
    
    DBX_BEGIN("rfp_set_src_std_tt");
    max   = AP_FLOAT();
    flags = (RFP_VOLTS_DBM) AP_WORD();
    l2    =AP_FLOAT(); 
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts = rfmp_tm->standard_mode(port,YES, YES, rfp_to_rfmp_volts_dbm( flags ), max, l2);
        }
    local_fault_ck ( sts, &retval, __LINE__ );
        
    DEBUG_(printf("Flags=%x Max=%.7f L2=%.7f\n",flags,max,l2));
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_src_gen()
 *
 *  Wrapper to process "set rfp <port> source to level <fexpr> freq.........
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_GEN]                                                 :
 :  AP_PTR->   [ <float>  ] --max level                                              :
 :             [ <word>   ] --max level flag (dbm or volts)
 :             [ <double> ] --freq
 :           
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_set_src_gen ()
    {
    WORD retval = CONT_AP;
    LWORD sts = STS_OK;
    FLOAT max;
    DOUBLE freq;
    RFP_VOLTS_DBM flags;
    WORD          reqd_baseline = 0;
    WORD port;
    WORD i ;
    
    DBX_BEGIN("rfp_set_src_gen");

    max   = AP_FLOAT();
    flags = (RFP_VOLTS_DBM) AP_WORD();
    freq  = AP_DOUBLE(); 
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts = rfmp_tm->src_lev_freq(port, port, rfp_to_rfmp_volts_dbm( flags ),
                                    NO,NO, max, 0, freq,0);
        }
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_src_gen_tt()
 *
 *  Wrapper to process "set rfp <port> source to level <fexpr> freq...
 *         if two tone specified (f2)
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_GEN_TT]                                                 :
 :  AP_PTR->   [ <float>  ] --max level
 :             [ <word>   ] --max level flag (dbm or volts)                                                :
 :             [ <float>  ] --l2 level
 :             [ <double> ] --freq
 :             [ <WORD>   ] --f2 flag (freq or offset)
 :             [ <double> ] --f2_freq                                                :
 :                                :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_set_src_gen_tt ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    WORD f2_flag;
    FLOAT max, max_l2;
    DOUBLE freq, freq_f2;
    RFP_VOLTS_DBM level_flag;
    WORD          reqd_baseline = 0;
    WORD port;
    WORD i ;
     
    DBX_BEGIN("rfp_set_src_gen_tt");
    max        = AP_FLOAT();
    level_flag = (RFP_VOLTS_DBM) AP_WORD();
    max_l2     = AP_FLOAT(); 
    freq       = AP_DOUBLE();
    f2_flag    = AP_WORD(); 
    freq_f2    = AP_DOUBLE();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts = rfmp_tm->src_lev_freq(port, port, rfp_to_rfmp_volts_dbm( level_flag ),
                                    (f2_flag == RFP_F2_IS_FREQ),
                                    (f2_flag==RFP_F2_IS_OFFSET),
                                    max, max_l2, freq,
                                    freq_f2);
        }
    local_fault_ck ( sts, &retval, __LINE__ );
        
   
    DEBUG_(printf("Level_flag=%x Max=%.7f max_l2=%.7f",
                  level_flag,max,max_l2));
    DEBUG_(printf(" freq=%.7f f2_flag%x f2_freq=%.7f\n",freq, f2_flag, freq_f2));

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_shift_src ()
    {
     
    WORD retval = ABORT_AP;//Not implemented

    DBX_BEGIN("rfp_shift_src");

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_shift_src_tt ()
    {
    
    WORD retval = ABORT_AP;//Not implemented

    DBX_BEGIN("rfp_shift_src_tt");

    DBX_END();
    return(retval);
    }

    
/*-h-   PRIVATE APK_RET_TYPE generic_meas_mode_set (RFP_MEASURE_MODE  meas_mode)
 *
 *  Wrapper to process "set rfp <port> measure to ......
 *
 ..............................................................................
 :                                                                            :
 :  AP_PTR->   [ <word>   ] --resbw                                                :
 :             [ <float>  ] --max level                                                              :
 :             [ <word>   ] --level flag (dbm or volts)                                                              :
 :             [ <double> ] --freq                                                              :
 :             [ <word>   ] --mode flag                                                              :
 :                                                                            :
 :............................................................................:
 *
 */
PRIVATE APK_RET_TYPE generic_meas_mode_set (RFP_MEASURE_MODE  meas_mode)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    FLOAT max_level;
    DOUBLE freq;
    RESBW_MODE resbw;
    RFP_VOLTS_DBM level_flag;
    RFP_ATTEN_PATH_MODE mode_flag;
    WORD          reqd_baseline = 0;
    WORD port;
    WORD i ;

    DBX_BEGIN("generic_meas_mode_set");

    resbw      = (RESBW_MODE) AP_WORD();
    max_level  = AP_FLOAT();
    level_flag = (RFP_VOLTS_DBM) AP_WORD();
    freq       = AP_DOUBLE();
    mode_flag  = (RFP_ATTEN_PATH_MODE) AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts = rfmp_tm->set_digitizer_meas(port, port, rfp_to_rfmp_resbw_mode( resbw ),
                                          rfp_to_rfmp_volts_dbm( level_flag ),
                                          max_level, freq,
                                          rfp_to_rfmp_atten_path_mode( mode_flag ),
                                          MEAS_SCALAR,
                                          (RFMP_MEASURE_MODE)meas_mode );
        }
    local_fault_ck ( sts, &retval, __LINE__ );
        
    DEBUG_(printf("resbw=%x Max=%.7f level_flag=%x freq =%.7f mode_flag=%x\n",
                  resbw, max_level, level_flag, freq, mode_flag));

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_meas_scal()
 *
 *  Wrapper to process "set rfp <port> measure to scalar......
 :    opcode->         [RFP_SET_MEAS_SCAL ]                                                 :
 */
EXPORT APK_RET_TYPE rfp_set_meas_scal ()
    {
    return ( generic_meas_mode_set ( MM_SCALAR  ) );
    }


/*-h-   EXPORT APK_RET_TYPE rfp_set_meas_freq()
 *
 *  Wrapper to process "set rfp <port> measure to frequency......
 *
 ..............................................................................
 :                                                                            :
 :     opcode->             [RFP_SET_MEAS_FREQ ]                                                 :
 *
 */

EXPORT APK_RET_TYPE rfp_set_meas_freq ()
    {
    WORD retval = CONT_AP;
    DBX_BEGIN("rfp_set_meas_freq");

    retval = generic_meas_mode_set ( MM_FREQUENCY );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_meas_phase_noise(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_SET_MEAS_PHASE_NOISE ]                                        :
 :  AP_PTR->   [   ] -- 
 :             [   ] -- 
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_set_meas_phase_noise(VOID)
    {
    WORD retval = CONT_AP;
    DBX_BEGIN("rfp_set_meas_phase_noise");

    retval = generic_meas_mode_set ( MM_PHASE_NOISE );
    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_meas_noise()
 *
 *  Wrapper to process "set rfp <port> measure to noise.....
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_MEAS_NOISE ]                                          :
 :  AP_PTR->   [ <WORD>   ] --option (figure or factor)                       :
 :             [ <FLOAT>  ] --dut level         RFP_VOLTS or  RFP_DBM         :
 :             [ <WORD>   ] --dut level flag (dbm or volts)                   :
 :             [ <DOUBLE> ] --frequency                                       :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_set_meas_noise ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    FLOAT dut_level;
    DOUBLE freq;
    RFP_NOISE_CALCS option;
    RFP_VOLTS_DBM level_flag;
    WORD  reqd_baseline = 2;
    WORD port;
    WORD i ;
    
    DBX_BEGIN("rfp_set_meas_noise");
    option     = (RFP_NOISE_CALCS) AP_WORD();
    dut_level  = AP_FLOAT(); 
    level_flag = (RFP_VOLTS_DBM) AP_WORD();
    freq       = AP_DOUBLE();
     
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );
    
    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts = rfmp_tm->set_noise_meas(port, port, rfp_to_rfmp_noise_calcs( option ),
                                      rfp_to_rfmp_volts_dbm( level_flag ),
                                      dut_level, freq);
        }
    local_fault_ck ( sts, &retval, __LINE__ );
     
    DEBUG_(printf("option=%x Max=%.7f level_flag=%x freq =%.7f\n",
                  option, dut_level, level_flag, freq));

    DBX_END();
    return(retval);

    }

/*-h- EXPORT APK_RET_TYPE rfp_set_clk_modulation(VOID) 
 * 
 :             [ RFP_SET_CLK_MODULATION ]            
 :  AP_PTR->   [ <WORD>   ] -- clock gen #
 :             [ <WORD>   ] -- modulation type (iq/off)
 */
EXPORT APK_RET_TYPE rfp_set_clk_modulation(VOID)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    DBX_BEGIN("rfp_set_clk_modulation");

    CLK_GEN_TYPE     clk_gen  = (CLK_GEN_TYPE) AP_WORD();
    RFP_MODULATION_TYPES mod_typ  = (RFP_MODULATION_TYPES) AP_WORD();

    sts = rfmp_tm->set_clk_modulation( rfp_to_rfmp_clk_gen(clk_gen),
                                       (RFMP_MODULATION_TYPES)mod_typ );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_set_clk_lvl_freq(VOID); 
 * 
 :             [ RFP_SET_CLK_LVL_FREQ ]            
 :  AP_PTR->   [ WORD    ] -- clock gen #
 *             [ FLOAT   ] -- level
 *             [ DOUBLE  ] -- frequency
 *             [ WORD    ] -- flags
 * 
 */
EXPORT APK_RET_TYPE rfp_set_clk_lvl_freq(VOID)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    DBX_BEGIN("rfp_set_clk_lvl_freq");

    CLK_GEN_TYPE clk_gen    = (CLK_GEN_TYPE) AP_WORD();
    FLOAT            level      = AP_FLOAT();
    DOUBLE           freq       = AP_DOUBLE();
    RFP_VOLTS_DBM    level_flag = (RFP_VOLTS_DBM) AP_WORD();

    sts = rfmp_tm->set_clk_lvl_freq( rfp_to_rfmp_clk_gen(clk_gen),
                                     level, freq, rfp_to_rfmp_volts_dbm(level_flag) );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }




/*-h- EXPORT APK_RET_TYPE rfp_set_clk_pa(VOID) 
 * 
 :             [ RFP_SET_CLK_PA ]            
 :  AP_PTR->   [ <WORD>   ] -- clock gen #
 :             [ <WORD>   ] -- PA mode (on/standby)
 */
EXPORT APK_RET_TYPE rfp_set_clk_pa(VOID)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    DBX_BEGIN("rfp_set_clk_pa");

    CLK_GEN_TYPE clk_gen = (CLK_GEN_TYPE) AP_WORD();
    RFP_PA_MODES pa_mode = (RFP_PA_MODES) AP_WORD();

    sts = rfmp_tm->set_clk_pa( rfp_to_rfmp_clk_gen(clk_gen),
                               (RFMP_PA_MODES) pa_mode );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }



/*-h-   EXPORT APK_RET_TYPE rfp_set_meas_wbif()
 *
 *  Wrapper to process  "set rfp <port> measure to wbif.
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_MEAS_SCAL ]                                                 :
 :  AP_PTR->   [ <word>   ] --lo/if flag
 :             [ <double> ] --lo/if freq
 :             [ <float>  ] --max level                                                              :
 :             [ <word>   ] --level flag (dbm or volts)                                                              :
 :             [ <double> ] --freq                                                              :
 :             [ <word>   ] --mode flag                                                              :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_set_meas_wbif  ()
    {
    WORD retval = rfp_set_meas_wbif_all ( MM_WBIF );
    return retval;
    }

APK_RET_TYPE rfp_set_meas_wbif_all(RFP_MEASURE_MODE wbif_mode)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    FLOAT max_level;
    DOUBLE freq, lo_freq;
    WBIF_IF_SPEC lo_if_flag;
    RFP_VOLTS_DBM level_flag;
    RFP_ATTEN_PATH_MODE mode_flag;
    WORD          reqd_baseline = 0;
    WORD port;
    WORD i ;
    
    
    DBX_BEGIN("rfp_set_meas_wbif");
    lo_if_flag      = (WBIF_IF_SPEC) AP_WORD();
    lo_freq   = AP_DOUBLE();
    max_level = AP_FLOAT();
    level_flag = (RFP_VOLTS_DBM) AP_WORD();
    freq       = AP_DOUBLE();
    mode_flag  = (RFP_ATTEN_PATH_MODE) AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts = rfmp_tm->set_wbif_meas(port, port, lo_if_flag, lo_freq,
                                     rfp_to_rfmp_volts_dbm( level_flag ),
                                     max_level, freq,
                                     rfp_to_rfmp_atten_path_mode( mode_flag ),
                                     (RFMP_MEASURE_MODE)wbif_mode);
        }
    local_fault_ck ( sts, &retval, __LINE__ );
        
    
    DEBUG_(printf("lo/if_flag=%x lo_Freq=%.7f Max=%.7f level_flag=%x freq =%.7f mode_flag=%x\n",
                  lo_if_flag, lo_freq, max_level, level_flag, freq, mode_flag));


    DBX_END();
    return(retval);
    }
 
/*-h-   EXPORT APK_RET_TYPE rfp_read_wbif_gain()
 *
 *  Wrapper to process "read rfp 
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_READ_WBIF_GAIN ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_read_wbif_gain ()
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK;
    FLOAT path_gain = 0.0;
    WORD  reqd_baseline = 3;
    
    DBX_BEGIN("rfp_read_wbif_gain");

    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    WORD port = port_list.ports[0];
    if ( STS_OK == sts ) sts = rfmp_tm->get_wbif_path_gain ( port, &path_gain ); 
    
    // Send back level regardless of the status to not hang.
    ANS_LEN(0);                // reset ans_loc
    ANS_FLOAT((path_gain));    // return the level
    *ans_loc += sizeof(FLOAT); // return the number of bytes
    ++ans_req;                 // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_read_wbif_gain()
 ..............................................................................
 :                                                                            :
 :             [RFP_GET_WBIF_OUTPUT_LEVEL ]                                                 :
 :  AP_PTR->   [LWORD ]  volts or dbm                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_get_wbif_output_level (VOID)
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK;
    FLOAT max_output_level = -999.0;
    WORD  reqd_baseline = 3;
    RFP_VOLTS_DBM units;
    WORD port;
    WORD i ;
    FLOAT local_level;
     
    DBX_BEGIN("rfp_get_wbif_output_level");

    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    units = (RFP_VOLTS_DBM)AP_LWORD();
    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts = rfmp_tm->get_wbif_output_level ( port, rfp_to_rfmp_volts_dbm( units ),  &local_level );
        if ( (0==i) || (local_level > max_output_level) ) max_output_level = local_level;
        }
    
    // Send back level regardless of the status to not hang.
    ANS_LEN(0);                      // reset ans_loc
    ANS_FLOAT((max_output_level));   // return the level
    *ans_loc += sizeof(FLOAT);       // return the number of bytes
    ++ans_req;                       // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :  AP_PTR->   [ [WORD]                       ] flags                       :
 :             [ <LWORD>                      ] option ( avg )              :
 :             [                              ]                             :
 :                                                                          :
 :............................................................................:
 *
 */
PRIVATE APK_RET_TYPE rfp_meas_mode ( RFP_MEASURE_MODE mode )
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK; 
    RFP_MEASURE_FLAGS flags;
    RFP_LEVEL_CALCS   calc = RFP_NUM_LEVEL_CALCS;
    FLOAT  level_arr[RFMP_MAX_PORTS] ;
    FLOAT  level = 0;
    LWORD  num_meas = 1;
    WORD hd = get_current_head()-1;
    DBX_BEGIN("rfp_meas_mode");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif
  
    flags = (RFP_MEASURE_FLAGS)AP_WORD();
   
    if      (flags & FL_SCALAR_LEVEL    )  calc = RFP_LEVEL;
    else if (flags & FL_SCALAR_DBMLEVEL )  calc = RFP_DBMLEVEL;
    else if (flags & FL_SCALAR_WATTS    )  calc = RFP_WATTLEVEL;
    else if (flags & FL_SCALAR_RMS      )  calc = RFP_TOTAL_RMS;
    else if (flags & FL_SCALAR_RMS_DBM  )  calc = RFP_TOTAL_RMS_DBM;
    else if (flags & FL_SCALAR_RMS_WATTS)  calc = RFP_TOTAL_RMS_WATTS;
    else    sts = RFP_SW_FAULT;
  

    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD()-1;
  
    // Gotta get the number of measurements or number of points
    if      ( flags & FL_AVERAGE      )   num_meas = AP_LWORD();
   
    if((port_list.length == 0) || (port_list.length >1))
        sts=RFP_INVALID_PORT_DATA;
     
    if ( STS_OK == sts )
        {
        sts = rfmp_tm->meas_scalar ( port_list_rfp_to_rfmp( &port_list, &rfmp_plist),
                                     (RFMP_MEASURE_MODE)mode,
                                     rfp_to_rfmp_level_calcs( calc ),
                                     level_arr, num_meas, 1 );
        level = level_arr[port_list.ports[0]-1];
        }
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            rfp_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_FLOAT_TYPE;    
            rfp_local_measure[hd][local_var_num].data.float_local = level;      
            }
        }
    else /*not local, requires answer */
        {
        // Send back level regardless of the status.
        ANS_LEN(0);                // reset ans_loc
        ANS_FLOAT((level));        // return the level
        *ans_loc += sizeof(FLOAT); // return the number of bytes
        ++ans_req;        // signal the tc we are ready with reply    
        }

    local_fault_ck ( sts, &retval, __LINE__ );      
    DBX_END();
    return(retval);
    }
    

/*-h- EXPORT APK_RET_TYPE rfp_meas_scalar() 
 *
 * opcode -> RFP_MEAS_SCALAR
 *
 */
EXPORT APK_RET_TYPE rfp_meas_scalar()
    {
    WORD retval = CONT_AP;
    retval = rfp_meas_mode ( MM_SCALAR );
    return retval;
    }

/*-h- EXPORT APK_RET_TYPE rfp_meas_noise_scalar() 
 * 
 * opcode -> RFP_MEAS_NOISE_SCAL
 * 
 */
EXPORT APK_RET_TYPE rfp_meas_noise_scalar()
    {
    WORD retval = CONT_AP;
    retval = rfp_meas_mode ( MM_NOISE );
    return retval;
    }

/*-h-   EXPORT APK_RET_TYPE rfp_meas_phase_noise_scalar(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_MEAS_PHASE_NOISE_SCAL ]                                        :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_meas_phase_noise_scalar(VOID)
    {
    WORD retval = CONT_AP;
    retval = rfp_meas_mode ( MM_PHASE_NOISE );
    return retval;
    }


/*
 ..............................................................................
 :                                                                            :
 :             [ RFP_GET_SCALAR_PHASE  ]                                      :
 :  AP_PTR->   [ [WORD]                ] flags                                :
 :             [                  ]                                           :
 :                                                                            :
 :............................................................................:
 */
 EXPORT APK_RET_TYPE rfp_get_scalar_phase()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    BOOL  units_degrees = TRUE;
    FLOAT phase;     
    RFP_MEASURE_FLAGS flags;
    WORD hd = get_current_head()-1;
    WORD port;
    WORD i ;
    
    DBX_BEGIN("rfp_get_scalar_phase");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    flags = (RFP_MEASURE_FLAGS)AP_WORD();

    if ( flags & FL_LOCAL_MEASURE_1 )  local_var_num_1 = AP_LWORD()-1; /*Pop second var*/
         
    if      (flags & FL_RADIANS  )     units_degrees = FALSE;
    else if (flags & FL_DEGREES  )     units_degrees = TRUE;
    else    sts = RFP_SW_FAULT;
      
    if ( STS_OK == sts )
        {
        for ( i = 0; i < port_list.length; i++ )
            {
            if ( STS_OK != sts )  break;
            
            port = port_list.ports[i];
            sts = rfmp_tm->get_scalar_phase ( port, &phase, units_degrees );
            }
        }
  
    if  (flags & FL_LOCAL_MEASURE_1)/*if local, store results into local variables */ 
        { 
        if ( STS_OK == sts ) 
            {
            rfp_local_measure[hd][local_var_num_1].local_data_type = RFP_LOCAL_FLOAT_TYPE ;
            rfp_local_measure[hd][local_var_num_1].data.float_local = phase;
            }
        }
    else /*not local, requires answer */
        {
        if ( STS_OK != sts )
            {
            ANS_LEN(0);                // reset ans_loc
            ++ans_req;                 // signal the tc we are ready with reply
            }
        else  // send back the data
            {        
            ANS_LEN(0);                // reset ans_loc
            ANS_FLOAT((phase));        // return the phase
            *ans_loc += sizeof(FLOAT); // return the number of bytes
            ++ans_req;        // signal the tc we are ready with reply
            }
        }/* end skip */

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE ()
 *
 ............................................................
 :                                                                  :
 :  AP_PTR->   [ [WORD]                            ] flags          :
 :             [ <LWORD>                           ] option ( avg ) :
 :             [                                   ]                :
 :                                                                  :
 *   Returns the spectrum of some measurement.
 */
PRIVATE APK_RET_TYPE rfp_meas_scal_spec_mode (RFP_MEASURE_MODE mode)
    {
    WORD retval = CONT_AP;
    LWORD sts              =STS_OK; 
    RFP_MEASURE_FLAGS flags;
    RFP_LEVEL_CALCS   calc = RFP_NUM_LEVEL_CALCS;
    LWORD  data_pts;
    LWORD  num_meas = 1;
    WORD hd = get_current_head()-1;
    FLOAT *lcl_buf[RFMP_MAX_PORTS];

    DBX_BEGIN("rfp_meas_scal_spec_mode");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    // Overlay lcl_buf ptrs over glbl_bigass_buf
    for (LWORD idx = 0; idx < RFMP_MAX_PORTS; idx++)
        {
        lcl_buf[idx] = &glbl_bigass_buf[idx * RFMP_MAX_SAMPLES];
        }

    flags = (RFP_MEASURE_FLAGS)AP_WORD();
    if      (flags & FL_SPECTRUM       )  calc = RFP_SPECTRUM;
    else if (flags & FL_MAG_SPEC       )  calc = RFP_MAG_SPECTRUM;
    else if (flags & FL_DBM_MAG_SPEC   )  calc = RFP_DBM_MAG_SPECTRUM;
    else if (flags & FL_WATTS_MAG_SPEC )  calc = RFP_WATTS_MAG_SPECTRUM;
    else   sts = RFP_SW_FAULT;


    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD()-1;
   
    // Gotta get the number of measurements or number of points
    if   ( flags & FL_AVERAGE )   num_meas = AP_LWORD();
   
    if((port_list.length == 0) || (port_list.length >1))
        sts=RFP_INVALID_PORT_DATA;
    
    if ( STS_OK == sts )
        {
        sts = rfmp_tm->meas_spectrum ( port_list_rfp_to_rfmp( &port_list, &rfmp_plist ),
                                       (RFMP_MEASURE_MODE)mode,
                                       rfp_to_rfmp_level_calcs( calc ),
                                       lcl_buf, &data_pts, num_meas, 1 );
        }
    
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts )
            {   
            rfp_local_measure[hd][local_var_num].data.lword_local = data_pts;
            rfp_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_ARRAY;
            /* las spectrum data is stored in glbl_bigass buf ltx_internal_use_only */
            }                      
        }
    else /*not local, requires answer */
        {
        if ( STS_OK != sts )
            {
            ANS_LEN(0);                // reset ans_loc
            ++ans_req;                 // signal the tc we are ready with reply
            }
        else  // send back the data
            {        
            ANS_LEN( (data_pts * sizeof(FLOAT)) ); // set the data length
            for ( LWORD i = 0; i < data_pts; i++ )
                {
                ANS_FLOAT( lcl_buf[0][i] );        // return the data
                }
            ++ans_req;        // signal the tc we are ready with reply
            }
        }

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_meas_scal_spec () 
 * 
 :      opcode ->         [ RFP_MEAS_SCALAR_SPEC  ]     :
 * 
 */
EXPORT APK_RET_TYPE rfp_meas_scal_spec ()
    {
    WORD retval = CONT_AP;
    retval = rfp_meas_scal_spec_mode ( MM_SCALAR );
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_meas_noise_spec () 
 * 
 :       opcode ->      [ RFP_MEAS_NOISE_SPEC  ]     :
 * 
 */
EXPORT APK_RET_TYPE rfp_meas_noise_spec ()
    {
    WORD retval = CONT_AP;
    retval = rfp_meas_scal_spec_mode ( MM_NOISE );
    return(retval);
    }

/*  EXPORT APK_RET_TYPE rfp_meas_phase_noise_spec(VOID)
 :       opcode ->      [ RFP_MEAS_NOISE_SPEC  ]     :
 * 
 */
EXPORT APK_RET_TYPE rfp_meas_phase_noise_spec(VOID)
    {
    WORD retval = CONT_AP;
    retval = rfp_meas_scal_spec_mode ( MM_PHASE_NOISE );
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_GET_TIME_DOM ]                                                 :
 :  AP_PTR->   [<WORD> ] flags
 :             [<LWORD>] optional #data points                                                               :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_get_time_domain ()
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK; 
    RFP_MEASURE_FLAGS flags;
    LWORD  num_pts = 0;
    RFP_VOLTS_DBM units = (RFP_VOLTS_DBM)NO_ENTRY;
    
    DBX_BEGIN("rfp_get_time_domain");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif
    
    num_pts = AP_LWORD();
    if ( RFP_MAX_IO_FLOATS < num_pts ) sts = RFP_TOO_MANY_DATA_PTS_REQUESTED;
    else if((port_list.length == 0) || (port_list.length >1)) sts=RFP_INVALID_PORT_DATA;
    else      //    if ( STS_OK == sts )
        {
        flags = (RFP_MEASURE_FLAGS)AP_WORD();
    
        // if requested, send back the time_domain data as volts or dbm
        if      ( flags & FL_TD_LEVEL    ) units = RFP_VOLTS;
        else if ( flags & FL_TD_DBMLEVEL ) units = RFP_DBM;
        else if ( flags & FL_TD_WATTLEVEL) units = RFP_WATTS;
        else    sts = RFP_SW_FAULT;
        }

    WORD hd = get_current_head();
    WORD port = port_list.ports[0];
    if ( STS_OK == sts ) sts = rfmp_tm->get_last_time_domain_data (rfp_to_rfmp_volts_dbm( units ),
                                                                   glbl_bigass_buf,
                                                                   num_pts,
                                                                   rfmp_dig_map( hd, port ) );
        
    if ( STS_OK == sts )
        {
        ANS_LEN(0);                // reset ans_loc
        for ( LWORD i = 0; i < num_pts; i++ )
            {
            ANS_FLOAT((glbl_bigass_buf[i]));
            }
        *ans_loc += num_pts * sizeof(FLOAT);
        ++ans_req;        // signal the tc we are ready with reply
        }
    else
        {
        ANS_LEN(0);                // reset ans_loc
        ++ans_req;                 // signal the tc we are ready with reply
        }

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_MEAS_RAW ]                                                 :
 :  AP_PTR->   [<WORD> ] flags
 :             [<LWORD>] optional #data points                                                               :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_meas_raw ()
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK; 
    RFP_MEASURE_FLAGS flags;
    LWORD points=0;
    WORD i;
    LWORD sample_num;
    LWORD *data = NULL;
    
    DBX_BEGIN("rfp_meas_raw");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    flags = (RFP_MEASURE_FLAGS)AP_WORD();
    if(flags & FL_RAW_POINTS)          points = AP_LWORD();

    data = new ( LWORD [RFP_MAX_SAMPLES] );
    if ( NULL == data )
        {
        sts = RFP_MEMORY_ERROR;
        local_fault_ck ( sts, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }
    // Only 1 port is allowed as input
    WORD    port = port_list.ports[0];
    sts   = rfmp_tm->ltx_only_get_measure_raw_data ( port, &sample_num, data );
    if ( STS_OK == sts )
        {
        ANS_LEN(0);
        for(i=0; i < sample_num; i++)
            {
            ANS_LWORD( data[i] );
            *ans_loc += sizeof(LWORD);
            }
        ++ans_req;
        }
    else
        {
        ANS_LEN(0);                // reset ans_loc
        ++ans_req;                 // signal the tc we are ready with reply
        }
    
    if (flags & FL_RAW_POINTS)
        {
        ANS_LWORD((LWORD) sample_num );
        *ans_loc += sizeof(LWORD);
        ++ans_req;
        }
    
    if ( NULL != data ) delete[] data;
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_READ_LOCAL_VAR]                                                 :
 :  AP_PTR->   [<WORD>] RFP_AP_LOCAL_DATA_TYPES
 :             [<LWORD>] local variable #                                                               :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_read_local_var ()
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK; 
    RFP_AP_LOCAL_DATA_TYPES local_type;
    WORD data_pts;
    WORD hd = get_current_head()-1;

    DBX_BEGIN("rfp_read_local_var");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    local_type = (RFP_AP_LOCAL_DATA_TYPES)AP_WORD();
    local_var_num = AP_LWORD()-1;
    if (local_var_num >= RFP_MAX_LOCAL_MEASURE_VARS)         
        {
        sts = RFP_INVALID_LCL_MEAS_VAR;
        local_fault_ck ( sts, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }  
    
    switch (local_type)
        {
        case RFP_LOCAL_FLOAT_TYPE : 

             
            if (RFP_LOCAL_FLOAT_TYPE == rfp_local_measure[hd][local_var_num].local_data_type)
                {
                ANS_LEN(0);                // reset ans_loc
                ANS_FLOAT (( rfp_local_measure[hd][local_var_num].data.float_local));
                *ans_loc += sizeof(FLOAT);
                ++ans_req;                 // signal the tc we are ready with reply
                }
            else
                {
                sts = RFP_LOCAL_DATA_MISMATCH;
                ANS_LEN(0);                // reset ans_loc
                ++ans_req;                 // signal the tc we are ready with reply
                }

            break;
        case RFP_LOCAL_DOUBLE_TYPE: 

            if (RFP_LOCAL_DOUBLE_TYPE == rfp_local_measure[hd][local_var_num].local_data_type)
                {
                ANS_LEN(0);                // reset ans_loc
                ANS_DOUBLE (( rfp_local_measure[hd][local_var_num].data.double_local));
                *ans_loc += sizeof(DOUBLE);
                ++ans_req;                 // signal the tc we are ready with reply
                }
            else
                {
                sts = RFP_LOCAL_DATA_MISMATCH;
                ANS_LEN(0);                // reset ans_loc
                ++ans_req;                 // signal the tc we are ready with reply
                }
            break;
  
        case RFP_LOCAL_ARRAY:

            if (RFP_LOCAL_ARRAY == rfp_local_measure[hd][local_var_num].local_data_type)
                { 
                data_pts =  rfp_local_measure[hd][local_var_num].data.lword_local; 
                ANS_LEN( (data_pts * sizeof(FLOAT)) ); // set the data length
             
                for ( LWORD i = 0; i < data_pts; i++ )
                    {
                    ANS_FLOAT(glbl_bigass_buf[i] ); // return the data
                    }

                ++ans_req;        // signal the tc we are ready with reply
                }  
            else
                {
                sts = RFP_LOCAL_DATA_MISMATCH;
                ANS_LEN(0);                // reset ans_loc
                ++ans_req;                 // signal the tc we are ready with reply
                }
            break;
        case RFP_LOCAL_ARRAY_2:
             
            if (RFP_LOCAL_ARRAY_2 == rfp_local_measure[hd][local_var_num].local_data_type)
                {  
                data_pts = 2;                           
                ANS_LEN( (data_pts * sizeof(FLOAT)) ); // set the data length
                for ( LWORD i = 0; i < data_pts; i++ )
                    {
                    ANS_FLOAT(rfp_local_measure[hd][local_var_num].data.array_2_local[i] ); // return the data
                    }
                ++ans_req;        // signal the tc we are ready with reply
                }  
            else
                { 
                sts = RFP_LOCAL_DATA_MISMATCH;
                ANS_LEN(0);                // reset ans_loc
                ++ans_req;                 // signal the tc we are ready with reply
                }
            break;
        case RFP_LOCAL_ARRAY_2x2x2:
            if (RFP_LOCAL_ARRAY_2x2x2 == rfp_local_measure[hd][local_var_num].local_data_type)
                {
                data_pts = sizeof(rfp_local_measure[hd][local_var_num].data.array_2_2_2_local)/sizeof(rfp_local_measure[hd][local_var_num].data.array_2_2_2_local[0][0][0]);
                ANS_LEN( (data_pts * sizeof(FLOAT)) ); // set the data length
                for ( LWORD i = 0; i < 2; i++ )
                    {
                    for ( LWORD j = 0; j < 2; j++ )
                        {
                        for ( LWORD k = 0; k < 2; k++ )
                            {
                            ANS_FLOAT( rfp_local_measure[hd][local_var_num].data.array_2_2_2_local[i][j][k] );  // return the data
                            }
                        }
                    }
                ++ans_req;        // signal the tc we are ready with reply

                }
            else
                {
                sts = RFP_LOCAL_DATA_MISMATCH;
                ANS_LEN(0);                // reset ans_loc
                ++ans_req;                 // signal the tc we are ready with reply
                }

            break;
        default:
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
            break;
        }
      
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_meas_scal_spec_td ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;

    DBX_BEGIN("rfp_meas_scal_spec_td");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_meas_scal_noise ()
    {
    LWORD sts    = STS_OK;
    RFP_MEASURE_FLAGS flags;
    RFP_NOISE_CALCS   calc = RFP_NOISE_FIGURE;
    LWORD  num_meas = 1;
    FLOAT  level_arr[RFMP_MAX_PORTS];
    FLOAT  level = 0;
    WORD  retval = CONT_AP;
    WORD hd = get_current_head()-1;

    DBX_BEGIN("rfp_meas_scal_noise");
    
#ifdef SIM
    // If we are in the sim, get a global status for the simulated fifo
    rfmp_tm->get_status(&global_status_buf);
#endif
  
    flags    = (RFP_MEASURE_FLAGS)AP_WORD();

    if ( flags & FL_LOCAL_MEASURE) local_var_num = AP_LWORD()-1;
     
    if ( STS_OK == sts )
        {
        if      (flags & FL_NOISE_FIGURE )  calc = RFP_NOISE_FIGURE;
        else if (flags & FL_NOISE_FACTOR )  calc = RFP_NOISE_FACTOR;
        else    sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
        }

    // Gotta get the number of measurements or number of points
    if ( flags & FL_AVERAGE )   num_meas = AP_LWORD();
  
    if((port_list.length == 0) || (port_list.length >1))
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_INVALID_PORT_DATA );
        }
    
    if ( STS_OK == sts )  
        {
        sts = rfmp_tm->meas_noise ( port_list_rfp_to_rfmp( &port_list, &rfmp_plist ), rfp_to_rfmp_noise_calcs( calc ),
                                    level_arr, num_meas, 1 );
        level = level_arr[port_list.ports[0]-1];
        }
  
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            rfp_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_FLOAT_TYPE ;
            rfp_local_measure[hd][local_var_num].data.float_local = level;
            }
        }
    else /*not local, requires answer */
        {
        if ( STS_OK != sts )
            {
            ANS_LEN(0);                // reset ans_loc
            ++ans_req;                 // signal the tc we are ready with reply
            }
        else  // send back the data
            {        
            ANS_LEN(0);                // reset ans_loc
            ANS_FLOAT((level));        // return the level
            *ans_loc += sizeof(FLOAT); // return the number of bytes
            ++ans_req;        // signal the tc we are ready with reply
            }
       
        }

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_meas_scal_noise_td ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;

    DBX_BEGIN("rfp_meas_scal_noise_td");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             
 :  AP_PTR->   [<WORD> ] flags
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_meas_scal_freq ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    RFP_MEASURE_FLAGS flags;
    LWORD  num_meas = 1;
    DOUBLE freq_arr[RFMP_MAX_PORTS];
    DOUBLE freq = 0;
    WORD hd = get_current_head()-1;
    
    DBX_BEGIN("rfp_meas_scal_freq");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    flags    = (RFP_MEASURE_FLAGS)AP_WORD();
    /* If local measurent,get local variable # to store into */
    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD()-1;
    
    if ( flags & FL_LOCAL_MEASURE_1 ) 
        {         
        local_var_num_1 = AP_LWORD()-1;
        gbl_second_measure =  TRUE;
        }
         
    // Gotta get the number of measurements or number of points
    if ( flags & FL_AVERAGE )   num_meas = AP_LWORD();

    if((port_list.length == 0) || (port_list.length >1))
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_INVALID_PORT_DATA );
        }
   
    if ( STS_OK == sts )  
        {
        sts = rfmp_tm->meas_freq ( port_list_rfp_to_rfmp( &port_list, &rfmp_plist ),
                                   freq_arr, num_meas, 1 );
        freq = freq_arr[port_list.ports[0]-1];
        }
 
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            rfp_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_DOUBLE_TYPE ;
            rfp_local_measure[hd][local_var_num].data.double_local = freq;
            }
        }
    else /*not local, requires answer */
        {
     
        if ( STS_OK != sts )
            {
            ANS_LEN(0);                // reset ans_loc
            ++ans_req;                 // signal the tc we are ready with reply
            }
        else  // send back the data
            {        
            ANS_LEN(0);                 // reset ans_loc
            ANS_DOUBLE((freq));         // return the freq
            *ans_loc += sizeof(DOUBLE); // return the number of bytes
            ++ans_req;                  // signal the tc we are ready with reply
            }
        }
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ RFP_MEAS_FREQ_LEVEL ]   opcode                                              :
 :  AP_PTR->   [ LWORD               ]   units         
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_meas_scal_freq_level ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    RFP_VOLTS_DBM units;
    FLOAT level;
    WORD hd = get_current_head()-1; 
    WORD port;
    WORD i ;

    DBX_BEGIN("rfp_meas_scal_freq_level");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    units = (RFP_VOLTS_DBM)AP_LWORD();
    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts = rfmp_tm->get_scalar_level(port, &level, rfp_to_rfmp_volts_dbm( units ));
        }
    if (gbl_second_measure == TRUE) /* Store local measure var #1, Don't answer*/
        {
        rfp_local_measure[hd][local_var_num_1].local_data_type = RFP_LOCAL_FLOAT_TYPE ;
        rfp_local_measure[hd][local_var_num_1].data.float_local = level;     
        gbl_second_measure = FALSE; /* Reset 2'nd measure flag */
        }
    else 
        {
        if ( STS_OK != sts )
            {
            ANS_LEN(0);                // reset ans_loc
            ++ans_req;                 // signal the tc we are ready with reply
            }
        else  // send back the data
            {        
            ANS_LEN(0);                 // reset ans_loc
            ANS_FLOAT((level));         // return the level
            *ans_loc += sizeof(FLOAT);  // return the number of bytes
         ++ans_req;                  // signal the tc we are ready with reply
         }
        }
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }



/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_disconnect_pm ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;

    DBX_BEGIN("rfp_disconnect_pm");
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_add_cal_comment ()
 ..............................................................................
 :                                                                            :
 :             [ ]                                                            :
 :  VD_PTR->   [ LWORD[ RFP_CAL_HDR_COMMENT_BUF_SZ ] ]                        :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_add_cal_comment ()
    {
    LWORD sts    = STS_OK; 
    WORD  retval = CONT_AP;
    LWORD *comment = NULL;

    DBX_BEGIN("rfp_add_cal_comment");

    comment = new ( LWORD[RFP_CAL_HDR_COMMENT_BUF_SZ] );
    if ( NULL == comment )
        {
        sts = RFP_MEMORY_ERROR;
        local_fault_ck ( sts, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }
    
    AP_LWORD();  /* Pop the null off the NON-VD stack */
    for ( LWORD i = 0; i < RFP_CAL_HDR_COMMENT_BUF_SZ; i++ )
        {
        comment[i] = VD_LWORD();
        }
    sts = rfmp_tm->put_cal_comment (comment);

    if ( NULL != comment ) delete[] comment;
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);                     
    }

/*-h-   EXPORT APK_RET_TYPE rfp_get_cal_comment ()
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_get_cal_comment ()
    {
    LWORD sts    = STS_OK; 
    WORD  retval = CONT_AP;
    LWORD *comment = NULL;
    
    DBX_BEGIN("rfp_get_cal_comment");

    comment = new ( LWORD[RFP_CAL_HDR_COMMENT_BUF_SZ] );
    if ( NULL == comment )
        {
        sts = RFP_MEMORY_ERROR;
        local_fault_ck ( sts, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }

    sts = rfmp_tm->get_cal_comment (comment);

    // You get answers whether you want them or not.
    ANS_LEN( (sizeof(LWORD) * RFP_CAL_HDR_COMMENT_BUF_SZ) );
    for ( LWORD i = 0; i < RFP_CAL_HDR_COMMENT_BUF_SZ; i++ )
        {
        ANS_LWORD(comment[i]);
        }
    ++ans_req;
    
    if ( NULL != comment ) delete[] comment;
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }



/*-h- EXPORT APK_RET_TYPE rfp_read_calpath () 
 * 
 *    AP_PTR ->[ WORD  ]      -- RFP_CAL_PATH_TYPE
 *
 *    Returns calpath
 */
EXPORT APK_RET_TYPE rfp_read_calpath ()
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    WORD              calpath = (WORD)NO_ENTRY;
    WORD              port;
    RFP_CAL_PATH_TYPE calpath_type;

    DBX_BEGIN("rfp_read_calpath");
    port         = port_list.ports[0];
    calpath_type = (RFP_CAL_PATH_TYPE)AP_WORD();

    // If the port list is ok, then make the call
    if ( STS_OK == sts )
        {
        if((port_list.length == 0) || (port_list.length >1))
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_INVALID_PORT_DATA);
            }
        else     sts = rfmp_tm->get_calpath ( port,
                                              rfp_to_rfmp_cal_path_type( calpath_type ), &calpath );
        }
             
    local_fault_ck ( sts, &retval, __LINE__ );
    ANS_LEN(sizeof(WORD));
    ANS_WORD( calpath );
    ++ans_req;
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_read_cal_factor()
 *
 *    OPCODE   [ RFP_READ_CAL ]
 *    AP_PTR ->[ WORD  ] what kind of caltable
 *             [ DOUBLE ]  frequency
 *             if ( IS_SCALAR_PATH(caltab) )
 *                 [ WORD   ]  src/meas path
 *                 return ( float )
 *             else // VECTOR PATH
 *                 [ WORD  ] measure rfpath
 *                 [ LWORD ] onetone or twotone src path
 *                 [ WORD  ] source path
 *                 [ WORD  ] error term
 *                 return ( float[2] )
 *
 *   Returns calfactor.
 */
EXPORT APK_RET_TYPE rfp_read_cal_factor ()
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;

    RFP_CALFACTOR_SOURCE calsrc;
    FLOAT                calfactor[NUM_RFP_COMPLEX_NUM] = {0.0,0.0}; /* dB */
    RFP_CALFACTOR_TAB    caltab;     /* All Calfactors */
    DOUBLE               freq;       /* All Calfactors */
    WORD                 path;       /* Scalar Only */
    WORD                 port;       /* Scalar & 1-port vector */
    WORD                 srcpath;    /* Vector Only */
    WORD                 measpath;   /* Vector Only */
    RFP_TONE_TYPE        tone_type;  /* Vector Only */
    WORD                 err_term;   /* Vector Only */
    WORD                 srcport;    /* 2-Port Vector Only */
    WORD                 measport;   /* 2-Port Vector Only */
    
    DBX_BEGIN("rfp_read_cal_factor");

    calsrc = (RFP_CALFACTOR_SOURCE)AP_WORD();
    caltab = (RFP_CALFACTOR_TAB)AP_WORD();
    freq   = AP_DOUBLE();

    /* Only one port is allowed at a time */
    if((port_list.length == 0) || (port_list.length >1)) sts = RFP_INVALID_PORT_DATA ;
    else if ( IS_SCALAR_PATH(caltab) )
        {
        port      = port_list.ports[0];
        path      = AP_WORD();

        sts = rfmp_tm->get_calfactor ( rfp_to_rfmp_calfactor_tab(caltab),
                                       port, path, 
                                       freq,
                                       rfp_to_rfmp_calfactor_source( calsrc ),
                                       &calfactor[RFP_REAL_NUM] );
        }
    else if ( IS_VECTOR_PATH(caltab) ) /* VECTOR CALFACTOR */
        {
        measpath      = AP_WORD();
        tone_type     = (RFP_TONE_TYPE)AP_LWORD();
        srcpath       = AP_WORD();
        err_term      = AP_WORD();

        if ( IS_TWOPORT_PATH(caltab) )
            {
            srcport  = port_list2.ports[0];
            measport = port_list.ports[0];
            sts = rfmp_tm->get_twoport_calfactor ( rfp_to_rfmp_calfactor_tab(caltab),
                                                   measport, srcport, measpath,
                                                   rfp_to_rfmp_tone_type( tone_type ), srcpath, err_term,
                                                   freq,
                                                   rfp_to_rfmp_calfactor_source( calsrc ), calfactor );
            }
        else /* Oneport */
            {
            port  = port_list.ports[0];
            sts = rfmp_tm->get_oneport_calfactor ( rfp_to_rfmp_calfactor_tab(caltab),
                                                   port, measpath,
                                                   rfp_to_rfmp_tone_type( tone_type ), srcpath, err_term,
                                                   freq,
                                                   rfp_to_rfmp_calfactor_source( calsrc ), calfactor );
            }
       }
    else  sts = RFP_BAD_CALFACTOR_TYPE;

    /* Separated this out so that an answer will be returned even if an error occurs */
    if ( IS_SCALAR_PATH(caltab) )
        {
        ANS_LEN(sizeof(FLOAT));
        ANS_FLOAT(calfactor[RFP_REAL_NUM]);
        }
    else 
        {
        ANS_LEN( (2 * sizeof(FLOAT)) );
        ANS_FLOAT(calfactor[RFP_REAL_NUM]);
        ANS_FLOAT(calfactor[RFP_IMAG_NUM]);
        }
    ++ans_req;
 
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_load_cals()
 *
 *  AP_PTR ->[ WORD ] cal table to load
 */
EXPORT APK_RET_TYPE rfp_load_cals ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    RFP_CALFACTOR_TAB  caltab;

    DBX_BEGIN("rfp_load_cals");
    caltab = (RFP_CALFACTOR_TAB)AP_WORD();
    sts = rfmp_tm->load_calfactors(rfp_to_rfmp_calfactor_tab(caltab));
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_write_cals()
 *
 *  AP_PTR ->[ WORD ] cal table to write
 */
EXPORT APK_RET_TYPE rfp_write_cals ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    RFP_CALFACTOR_TAB  caltab;

    DBX_BEGIN("rfp_write_cals");
    caltab = (RFP_CALFACTOR_TAB)AP_WORD();
    sts = rfmp_tm->write_calfactors(rfp_to_rfmp_calfactor_tab(caltab));
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_set_reg()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only register
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_SET_REG]
 :  AP_PTR     [ <WORD> ] --reg_flag: Which registers
 :             [ <WORD> ] --mask_flag (does FP contain mask or not)
 :             [ <LWORD> ] --register number
 :             [ <LWORD> ] --Data
 :  (optional) [ <LWORD> ] --Mask
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_set_reg ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    WORD  mask_flag;
    LWORD reg, data, mask =0xffffffff ;
    RFP_SET_REGISTER_TYPE reg_flag;
    

    DBX_BEGIN("rfp_ltx_set_reg");
    reg_flag  = (RFP_SET_REGISTER_TYPE)AP_WORD();
    mask_flag = AP_WORD();
    reg       = AP_LWORD();
    data      = AP_LWORD();
    if(mask_flag==RFP_MASK_YES)
        mask = AP_LWORD();
    
    sts=rfmp_tm->ltx_only_reg_write(rfp_to_rfmp_set_register_type( reg_flag ), reg, data, mask);
    
    DEBUG_(printf("reg_flag=%x mask_flag=%x reg=%lx data=%lx mask=%lx\n",
                  reg_flag, mask_flag, reg, data,mask));

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_set_gen()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only generator
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_SET_GEN]                                                 :
 :  AP_PTR     [ <WORD>   ] --contains generator number
 :             [ <FLOAT>  ] --level
 :             [ <WORD>   ] --Flag for level (volts or dbm)
 :             [ <DOUBLE> ] --Freq
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_set_gen ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    FLOAT level;
    DOUBLE freq;
    RF_GEN_TYPE gen_no;
    RFP_VOLTS_DBM lev_flg;
    DBX_BEGIN("rfp_ltx_set_gen");

    gen_no  = (RF_GEN_TYPE) AP_WORD();
    level   = AP_FLOAT();
    lev_flg = (RFP_VOLTS_DBM) AP_WORD();
    freq    = AP_DOUBLE();

    sts = rfmp_tm->ltx_only_gen_set((RFMP_GEN_TYPE)gen_no,rfp_to_rfmp_volts_dbm( lev_flg ), level, freq); 
    DEBUG_(printf("gen#=%x level=%.7f lev_flg=%x freq=%.7f\n",
                  gen_no, level, lev_flg, freq));

    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_set_path()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only path
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_SET_PATH]                                                 :
 *  AP_PTR     [<WORD>] Type "0=RF, 1=AUX, 2,3,4=measure"
 *             [<WORD>]  Flag: components or path; 0=components 1=path
 *
 *If components option and rf or aux
 *             [<WORD>] pre path 
 *             [<WORD>] post path 
 *
 *If components option and measure
 *             [<WORD>] port measure path
 *             [<WORD>] measure module path
 *             [<WORD>] IF/WBIF path gains
 *                       0x0040 = IF #1 lo & #2 lo
 *                       0x0041 = IF #1 hi & #2 lo
 *                       0x0042 = IF #1 lo & #2 hi
 *                       0x0043 = IF #1 hi & #2 hi
 *                       0x0080 = WBIF lo
 *                       0x0081 = WBIF hi
 *             [<WORD>] Gain inside Control board (only present if IF)
 *                      1=x1, 2=x2, 4=x4, 8=x8
 *If not component option
 *             [<WORD>] Path number
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_set_path ()
    {
    APK_RET_TYPE ret = CONT_AP;
    LWORD sts = STS_OK;
    WORD x;
    RFP_SRC_GAIN_COMPONENT pre_path, post_path;
    WORD type, flag;
    WORD full_path_number;
    RFP_MEAS_GAIN_COMPONENT port_path, meas_path, pga_gain, A2_gain, A3_gain;
    RFP_MEAS_GAIN_COMPONENT A9_gain;
    WORD if_path; 

    DBX_BEGIN("rfp_ltx_set_path");

    
    
    type     = AP_WORD(); /*rf, aux, or measure*/   
    flag     = AP_WORD(); /*Components or single word*/

    if(flag==1)/* only lword path */
        {
        full_path_number =AP_WORD();
        if(type >1)/*measure*/
            {
            if(port_list.length >1)
                sts=RFP_INVALID_PORT_DATA;
            else
                sts = rfmp_tm->ltx_only_set_measure_path(port_list.ports[0] , full_path_number);
            }
        else/*src*/
            {
            for(x = 0; x < port_list.length; x++)
                {
                sts = rfmp_tm->ltx_only_set_src_path(port_list.ports[x] ,
                                               type, full_path_number);
                }
            }
        }
    else if(type>1)/*Get measure components*/
        {
        port_path = (RFP_MEAS_GAIN_COMPONENT) AP_WORD();
        meas_path =(RFP_MEAS_GAIN_COMPONENT)AP_WORD();
        if_path=AP_WORD();
        if(if_path & 0x0040)
            {
            if(if_path & 1)
                A2_gain = IF_A2_POS_18DB;
            else
                A2_gain = IF_A2_0DB;
            if(if_path & 2)
                A3_gain =IF_A3_POS_24DB;
            else
                A3_gain = IF_A3_0DB;
                
            pga_gain    = (RFP_MEAS_GAIN_COMPONENT)AP_WORD();
            if(port_list.length >1)   sts=RFP_INVALID_PORT_DATA;
            else
                {
                sts = rfmp_tm->ltx_only_set_component_measure_path_if(port_list.ports[0],
                                                                      (RFMP_MEAS_GAIN_COMPONENT)port_path,
                                                                      (RFMP_MEAS_GAIN_COMPONENT)meas_path,
                                                                      (RFMP_MEAS_GAIN_COMPONENT)A2_gain,
                                                                      (RFMP_MEAS_GAIN_COMPONENT)A3_gain,
                                                                      (RFMP_MEAS_GAIN_COMPONENT)pga_gain);
                }
            }
        else
            {
            if(if_path & 1)
                A9_gain = IF_A9_POS_18DB;
            else
                A9_gain = IF_A9_POS_6DB; 
            if(port_list.length >1)
                sts=RFP_INVALID_PORT_DATA;
            else
                sts = rfmp_tm->ltx_only_set_component_measure_path_wbif(port_list.ports[0],
                                                                   (RFMP_MEAS_GAIN_COMPONENT)port_path,
                                                                   (RFMP_MEAS_GAIN_COMPONENT)meas_path,
                                                                   (RFMP_MEAS_GAIN_COMPONENT)A9_gain);
            }
        }
    else/*get src components*/
        {
        pre_path  = (RFP_SRC_GAIN_COMPONENT)AP_WORD();
        post_path = (RFP_SRC_GAIN_COMPONENT)AP_WORD();
        for(x=0; x<port_list.length; x++)
            sts       =rfmp_tm->ltx_only_set_component_src_path(port_list.ports[x],
                                                                (RFMP_SRC_GAIN_COMPONENT)pre_path,
                                                                (RFMP_SRC_GAIN_COMPONENT)post_path); 
        }
           
    //        ret =rfmp_tm->ltx_only_path_set(port_list.ports[0], gen_no,in_path,gain_path); 
    local_fault_ck ( sts, &ret, __LINE__ );
    
    DBX_END();
    return(ret);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_set_fifo()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only fifo
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_SET_FIFO]                                                 :
 *  AP_PTR     [<WORD>] Flag RFP_LTX_FIFO
 *             [<LWORD>] Samples if specified
 *             [<LWORD>] Divider if specified
 *
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_set_fifo(VOID)
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    RFP_LTX_FIFO flag;
    LWORD samples=0, divider=0;
    WORD port;
    WORD i ;

    flag=(RFP_LTX_FIFO)AP_WORD();
    if(flag & SAMPLES_FLAG)
        samples=AP_LWORD();
    if(flag & DIVIDER_FLAG)
        divider = AP_LWORD();

    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts=rfmp_tm->ltx_only_set_fifo(port, (RFMP_LTX_FIFO)flag, samples, divider);
        }
    if(sts != STS_OK)
        {
        rfmp_set_fault(sts);
        return(sts);
        }

    return(retval);
 
    }
/*-h-   EXPORT APK_RET_TYPE rfp_store_cal_factor()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_STORE_CAL ]                                                 :
 :  AP_PTR->   [ <WORD>  ] --Flag (Type: lword, float, double)
 :             [ <?>     ] --Data (Type lword or float or double)
 :             [ <LWORD> ] --Address                                                             :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_store_cal_factor ()
    {
    WORD retval = CONT_AP;
    
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_enable_cals()
 *
 *   AP_PTR -> [ WORD ] source of cals (nominal,null,flash)
 *             [ WORD ] cal table to enable
 */
EXPORT APK_RET_TYPE rfp_enable_cals ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    
    RFP_CALFACTOR_SOURCE src;
    RFP_CALFACTOR_TAB    caltab;
    
    DBX_BEGIN("rfp_enable_cals");
    src    = (RFP_CALFACTOR_SOURCE) AP_WORD();
    caltab = (RFP_CALFACTOR_TAB)    AP_WORD();
    sts = rfmp_tm->enable_calfactors ( rfp_to_rfmp_calfactor_source( src ),
                                       rfp_to_rfmp_calfactor_tab(caltab) );
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_rd_reg()
 *
 *  Wrapper to process "read rfp ltx_internal_use_only register...
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_RD_REG ]
 :  AP_PTR->   [ <WORD> ] flag: register type
 :             [ <LWORD> ] --Register number                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_rd_reg()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    LWORD reg, data;
    RFP_SET_REGISTER_TYPE reg_type;

    DBX_BEGIN("rfp_ltx_rd_reg");
    reg_type = (RFP_SET_REGISTER_TYPE)AP_WORD();
    reg =AP_LWORD(); 

    sts=rfmp_tm->ltx_only_reg_read(rfp_to_rfmp_set_register_type( reg_type) , reg, &data);
    ANS_LEN(sizeof(LWORD));
    ANS_LWORD(data);
    ++ans_req;


    DEBUG_(printf("reg_type=%x reg=%lx data=%lx\n",reg_type,reg, data));

   
    /* RJN Need to create code  in rfp_util.c */

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_gp_talk()
 *
 *  Wrapper to process "talk to rfp gpib <chan> adr <adr> with <string> [end]
 *
 ..............................................................................
 :                                                                            :
 :             [ RFP_GP_TALK ]                                            :
 :  AP_PTR  -> [ <word>   ] --Gpib channel number (1 or 2)                        :
 :             [ <word>   ] --Gpib address(which device)
 :             [ <word>   ] --VD flag(YES=VD data, NO=in AP)
 :  If no VD   [ <word>   ] --Length
 :             [ <string> ] --String data
 :             [   ..     ]
 :             [ <string> ] --Last string word
 :             [ <word>   ] --End flag
 :
 :
 :  If VD Data [ <lword>  ] --NULL string
               { <word>   ] --End flag
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_gp_talk()
    {        

    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    WORD adr, vd_flag, end_flag, len_fields;
    WORD max_len, len, text_word, temp;
    WORD n;
    RFP_GPIB_CHAN gpib_no;
    BOOL end;
    
    TEXT buffer[TM_MAX_GPIB_CMD_LENGTH];


    DBX_BEGIN("rfp_gp_talk");

    gpib_no = (RFP_GPIB_CHAN) AP_WORD();
    adr     = AP_WORD();
    vd_flag = AP_WORD();

    if (vd_flag == YES)
        {
        len_fields = VD_WORD();
        temp       = AP_LWORD(); /* Pop null string off the NON-VD stack */
        }
    else
        len_fields = AP_WORD();

    max_len = len_fields >> 8; /* ignore for now */
    len     = len_fields & 0xff; 
    
    for (n = 0; n < len; n = n+2)
        {
        if (vd_flag == YES)   text_word = VD_WORD();
        else                  text_word = AP_WORD();

        buffer[n]   = text_word >> 8;
        buffer[n+1] = text_word & 0xff;
        }

    buffer[len] = '\0';

    end_flag = AP_WORD(); 
    if (end_flag==YES)
        end = YES;
    else
        end = NO;

    DEBUG_(printf("Talk Wrapper: Gpib#=%d, Adr=%d, vd_flag=%d, string=%s, End_flag=%d\n",
                  gpib_no, adr, vd_flag, buffer, end));

    rfmp_tm->ltx_only_gpib_talk(rfp_to_rfmp_gpib_chan( gpib_no ), adr, buffer,  end);

           
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_gp_listen() 
 *
 *  Syntax: "listen to rfp gpib <word> adr <word> into <string> for <word> bytes"
 ..............................................................................
 :                                                                            :
 :             [RFP_GP_LISTEN ]                                                 :
 :  AP_PTR->   [ <WORD>  ] --Which gpib
 :             [ <WORD>  ] --Which gpib address
 :             [ <WORD>  ] --How many chars to return.
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_gp_listen()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;
    TEXT  buffer[TM_MAX_GPIB_CMD_LENGTH] = "";
    RFP_GPIB_CHAN gpib;
    WORD  bus_adr;
    WORD  max_char;
    WORD  buflen;
    WORD  ret_char;
    BYTE  len;
    
    DBX_BEGIN("rfp_gp_listen");

    /* Pop the arguments */
    gpib     = (RFP_GPIB_CHAN)AP_WORD();
    bus_adr  = AP_WORD();
    max_char = AP_WORD();
    DEBUG_(printf ("listen to rfp gpib %d adr %d into <str> for %d bytes\n", gpib, bus_adr, max_char ) );

    if ( gpib >= RFP_MAX_GPIB_CHANS ) sts = RFP_GPIB_ILLEGAL_CHANNEL;
    else  sts = rfmp_tm->ltx_only_gpib_listen ( rfp_to_rfmp_gpib_chan( gpib ), bus_adr, TRUE, buffer );
    
    if ( STS_OK == sts )
        {
        buflen = strlen( buffer );
        if ( max_char < buflen ) ret_char = max_char;
        else                     ret_char = buflen;

        // We do this because the TC reads in a WORD, and ignores
        // the high byte.  The low byte is the string length
        len    = (BYTE)ret_char;
        
        ANS_LEN(0);                // reset ans_loc
        ANS_BYTE(0);
        ANS_BYTE(len);
        *ans_loc += 2 * sizeof ( BYTE );
        for ( WORD i = 0; i < ret_char; i++ )
            {
            ANS_BYTE( (buffer[i]) );
            }
        *ans_loc += ret_char * sizeof(BYTE);
        ++ans_req;        // signal the tc we are ready with reply
        }
    else
        {
        ANS_LEN(0);                // reset ans_loc
        ++ans_req;                 // signal the tc we are ready with reply
        }

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_gp_dev_clear()
 *
 *  Syntax: "send rfp gpib <wexpr> device clear [to adr <wexpr>]"
 ..............................................................................
 :                                                                            :
 :             [RFP_GP_DEV_CLR ]                                              :
 :  AP_PTR->   [ <WORD>  ] -- Which gpib
 :             [ <WORD>  ] -- Is there an address or is this global dev_clr
 :             [ <WORD>  ] -- If so, which address
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_gp_dev_clear()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    RFP_GPIB_CHAN gpib;
    WORD  adr_on_the_way;
    WORD  bus_adr = 0;

    DBX_BEGIN("rfp_gp_dev_clear");

    /* Pop the arguments */
    gpib           = (RFP_GPIB_CHAN)AP_WORD();
    adr_on_the_way = (BOOL)AP_WORD();
    if ( adr_on_the_way )
        {
        bus_adr = AP_WORD();
        DEBUG_(printf ("send rfp gpib %d device clear to adr %d\n", gpib, bus_adr ) );
        }
    else DEBUG_(printf ("send rfp gpib %d device clear\n", gpib ) );

    if ( gpib >= RFP_MAX_GPIB_CHANS ) sts = RFP_GPIB_ILLEGAL_CHANNEL;
    else if ( adr_on_the_way )        sts = rfmp_tm->ltx_only_gpib_dev_clr ( rfp_to_rfmp_gpib_chan( gpib ), bus_adr );
    else                              sts = rfmp_tm->ltx_only_gpib_glbl_dev_clr ( rfp_to_rfmp_gpib_chan( gpib ) );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_gp_untalk_unl()
 *
 *  Syntax: "send rfp gpib <wexpr> untalk unlisten"
 ..............................................................................
 :                                                                            :
 :             [RFP_GP_UNTALK_UNL ]                                              :
 :  AP_PTR->   [ <WORD>  ] -- Which gpib
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_gp_untalk_unl()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    RFP_GPIB_CHAN gpib;

    DBX_BEGIN("rfp_gp_untalk_unl");

    /* Pop the arguments */
    gpib           = (RFP_GPIB_CHAN)AP_WORD();
    DEBUG_(printf ("send rfp gpib %d untalk unlisten\n", gpib ) );

    if ( gpib >= RFP_MAX_GPIB_CHANS ) sts = RFP_GPIB_ILLEGAL_CHANNEL;
    else                              sts = rfmp_tm->ltx_only_gpib_untalk_unlisten( rfp_to_rfmp_gpib_chan( gpib ) );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_gp_remote_enable()
 *
 *  Syntax: "send rfp gpib <wexpr> remote enable on/off"
 ..............................................................................
 :                                                                            :
 :             [RFP_GP_REMOTE_ENABLE ]                                        :
 :  AP_PTR->   [ <WORD>  ] -- Which gpib
 :             [ <WORD>  ] -- Is remote enable on?
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_gp_remote_enable()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    RFP_GPIB_CHAN gpib;
    WORD  rem_enable_on;

    DBX_BEGIN("rfp_gp_remote_enable");
    
    /* Pop the arguments */
    gpib          = (RFP_GPIB_CHAN)AP_WORD();
    rem_enable_on = (BOOL)AP_WORD();
    DEBUG_(printf ("send rfp gpib %d remote enable %s\n", gpib, rem_enable_on?"ON":"OFF") );
    
    if ( gpib >= RFP_MAX_GPIB_CHANS ) sts = RFP_GPIB_ILLEGAL_CHANNEL;
    else              sts = rfmp_tm->ltx_only_gpib_remote_enable( rfp_to_rfmp_gpib_chan( gpib ), rem_enable_on );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_gp_timeout()
 *
 *  Syntax: "send rfp gpib <wexpr> timeout of <fexpr>"
 ..............................................................................
 :                                                                            :
 :             [RFP_GP_TIMEOUT ]                                              :
 :  AP_PTR->   [ <WORD>  ] -- Which gpib
 :             [ <FLOAT> ] -- timeout value
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_gp_timeout()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    RFP_GPIB_CHAN gpib;
    FLOAT timeout;
    
    DBX_BEGIN("rfp_gp_timeout");

    /* Pop the arguments */
    gpib           = (RFP_GPIB_CHAN)AP_WORD();
    timeout        = AP_FLOAT();
    DEBUG_(printf ("send rfp gpib %d timeout of %f\n", gpib, timeout ) );
    
    if ( gpib >= RFP_MAX_GPIB_CHANS ) sts = RFP_GPIB_ILLEGAL_CHANNEL;
    else              sts = rfmp_tm->ltx_only_gpib_timeout ( rfp_to_rfmp_gpib_chan( gpib ), timeout );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_mod_type()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only modulation type  ...
 *

 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_MOD_TYPE]                                                 :
 *  AP_PTR     [<WORD>] Generator Type
 *             [<WORD>] Modulation Type
 *             [<DOUBLE>] Depth Percentage
 *             [<DOUBLE>] AF Frequency
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_mod_type(VOID)
    {
    LWORD sts   = STS_OK; 
    WORD retval = CONT_AP;
    FLOAT depth;
    DOUBLE af_freq;
    
    RFP_MODULATION_TYPES mod_type;
    RF_GEN_TYPE gen_type;
    
    gen_type = (RF_GEN_TYPE)AP_WORD();
    mod_type =(RFP_MODULATION_TYPES)AP_WORD();
 
    if (mod_type == AM_INTERNAL)
        {
        depth = AP_FLOAT();
        af_freq = AP_DOUBLE();    
        sts=rfmp_tm->ltx_only_set_mod_type( rfp_gen_to_rfmp_gen( gen_type ),
                                           (RFMP_MODULATION_TYPES)mod_type,
                                           depth,af_freq);
        }
    else if (mod_type == AM_EXTERNAL)
        {
        depth = AP_FLOAT();
        sts=rfmp_tm->ltx_only_set_mod_type(rfp_gen_to_rfmp_gen( gen_type ),
                                           (RFMP_MODULATION_TYPES)mod_type,
                                           depth,0.0);
        }
    
    else
        sts=rfmp_tm->ltx_only_set_mod_type(rfp_gen_to_rfmp_gen( gen_type ),
                                           (RFMP_MODULATION_TYPES)mod_type,
                                           0.0,0.0);
   
    if(sts != STS_OK)
        {
        rfmp_set_fault(sts);
        return(sts);
        }
    
    return(retval);
 
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_mod_input()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only modulation type  ...
 *

 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_MOD_INPUT]                                                 :
 *  AP_PTR     [<WORD>] Generator type
 *             [<WORD>] Modulation input mode
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_mod_input(VOID)
    {
    LWORD sts   = STS_OK; 
    WORD retval = CONT_AP;
    
    RFP_MODULATION_INPUTS mod_input;
    RF_GEN_TYPE gen_type;
    
    gen_type = (RF_GEN_TYPE)AP_WORD();
    mod_input =(RFP_MODULATION_INPUTS)AP_WORD();

    sts=rfmp_tm->ltx_only_set_mod_input(rfp_gen_to_rfmp_gen( gen_type ),
                                        (RFMP_MODULATION_INPUTS)mod_input);
 
    if(sts != STS_OK)
        {
        rfmp_set_fault(sts);
        return(sts);
        }

    return(retval);
 
    }


/*-h-   EXPORT APK_RET_TYPE rfp_ltx_mod_power_input()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only modulation type  ...
 *

 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_MOD_POWER_INPUT]                                                 :
 *  AP_PTR     [<WORD>] Generator type
 *             [<WORD>] Modulation power input mode
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_mod_power_input(VOID)
    {
    LWORD sts   = STS_OK; 
    WORD retval = CONT_AP;
    RFP_MODULATION_POWER_INPUTS  power_input;
    RF_GEN_TYPE gen_type;

    gen_type = (RF_GEN_TYPE)AP_WORD();
    power_input =(RFP_MODULATION_POWER_INPUTS)AP_WORD();
     
    sts=rfmp_tm->ltx_only_set_mod_power_input(rfp_gen_to_rfmp_gen( gen_type ),
                                              (RFMP_MODULATION_POWER_INPUTS)power_input);

    if(sts != STS_OK)
        {
        rfmp_set_fault(sts);
        return(sts);
        }

    return(retval);
 
    }


/*-h-   EXPORT APK_RET_TYPE rfp_get_carrier_level(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_GET_CARRIER_LEVEL ]                                        :
 :  AP_PTR->   [LWORD] -- units
 :             [   ] -- 
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_get_carrier_level(VOID)
    {
    APK_RET_TYPE   retval        = CONT_AP;
    LWORD          sts           = STS_OK;        
    RFP_VOLTS_DBM  units;
    FLOAT          carrier_lvl = 0.0;
    WORD hd=get_current_head()-1;

    DBX_BEGIN("rfp_get_carrier_level");

    units = (RFP_VOLTS_DBM) AP_LWORD();
    
    if      (RFP_VOLTS == units) carrier_lvl = dbmToVolts (glbl_carrier_lvl_dbm);
    else if (RFP_DBM   == units) carrier_lvl = glbl_carrier_lvl_dbm;
    else if (RFP_WATTS == units)
        {
        carrier_lvl = dbmToVolts (glbl_carrier_lvl_dbm);
        carrier_lvl = voltsToWatts (carrier_lvl);
        }
    else  sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
      
 
    if (gbl_second_measure) /*Store second local variable */
        {
        rfp_local_measure[hd][local_var_num_1].local_data_type = RFP_LOCAL_FLOAT_TYPE;
        rfp_local_measure[hd][local_var_num_1].data.float_local = carrier_lvl; 
        gbl_second_measure = FALSE; /*reset 2'nd measure flag */
        }
    else /* Not local, send back answer */
        { 
        // Send back level regardless of the status to not hang.
        ANS_LEN(0);                 // reset ans_loc
        ANS_FLOAT(carrier_lvl);     // return the level
        *ans_loc += sizeof(FLOAT);  // return the number of bytes
        ++ans_req;                  // signal the tc we are ready with reply
        }
 
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_load_user_window(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_LOAD_USER_WINDOW ]                                        :
 :  AP_PTR->   [   ] -- 
 :             [   ] -- 
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_load_user_window(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    
    DBX_BEGIN("rfp_load_user_window");

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_get_lo_freq(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_GET_LO_FREQ ]                                        :
 :  AP_PTR->   [   ] 
 :
 :  Returns the lo frequency 
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_get_lo_freq(VOID)
    {
    APK_RET_TYPE retval = CONT_AP;
    LWORD        sts    = STS_OK;        
    DOUBLE       freq   = 0;
    
    DBX_BEGIN("rfp_get_lo_freq");

    sts = rfmp_tm->get_gen_freq ( RFMP_LOCAL_OSC, &freq );
    
    // return an answer regardless of status
    ANS_LEN(0);                 // reset ans_loc
    ANS_DOUBLE((freq));         // return the level
    *ans_loc += sizeof(DOUBLE); // return the number of bytes
    ++ans_req;                  // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_meas_phase_noise(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_MEAS_PHASE_NOISE ]                                        :
 :  AP_PTR->   [DOUBLE   ] -- offset freq
 :             [WORD     ] -- window type
 :             [WORD     ] -- flags
 :                if ( flags & FL_AVERAGE )  [LWORD] -- average
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_meas_phase_noise(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 0;
    RFP_MEASURE_FLAGS flags;
    FLOAT        ph_noise = 0.0;  //dBc/Hz
    FLOAT        carrier_dbm;
    DOUBLE       offset_freq;
    LWORD        num_meas = 1;
    RFP_FILTER_WINDOW window;
    WORD hd = get_current_head()-1; 

    DBX_BEGIN("rfp_meas_phase_noise");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    // Get arguments
    offset_freq = AP_DOUBLE();
    window      = (RFP_FILTER_WINDOW)AP_WORD();
    flags       = (RFP_MEASURE_FLAGS)AP_WORD();
  

    if ( flags & FL_LOCAL_MEASURE) local_var_num = AP_LWORD()-1;
 
    if ( flags & FL_AVERAGE ) num_meas = AP_LWORD();

    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    // Make the call
    if ( STS_OK == sts ) sts = rfmp_tm->meas_phase_noise (
                                  port_list_rfp_to_rfmp( &port_list, &rfmp_plist ), offset_freq,
                                  rfp_to_rfmp_filter_window( window ), num_meas,
                                  &ph_noise, &carrier_dbm );

    // Save the carrier in case the user wants it.
    if ( STS_OK == sts ) glbl_carrier_lvl_dbm = carrier_dbm;
 
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            rfp_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_FLOAT_TYPE ;
            rfp_local_measure[hd][local_var_num].data.float_local = ph_noise;
            }
        }
    else /*not local, requires answer */
        {
        // Send back phase noise regardless of the status to not hang.
        ANS_LEN(0);                // reset ans_loc
        ANS_FLOAT(ph_noise);       // return the phase_noise
        *ans_loc += sizeof(FLOAT); // return the number of bytes
        ++ans_req;                 // signal the tc we are ready with reply
        }

    local_fault_ck ( sts, &retval, __LINE__ );    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_enable_twoport_cal_type(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_ENABLE_TWOPORT_CAL_TYPE ]                                        :
 :  AP_PTR->   [LWORD] -- caltab
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_enable_twoport_cal_type(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    RFP_CALFACTOR_TAB caltab;
    
    DBX_BEGIN("rfp_enable_twoport_cal_type");
    
    caltab = (RFP_CALFACTOR_TAB) AP_LWORD();
    sts = rfmp_tm->ltx_only_twoport_cal_type_set ( rfp_to_rfmp_calfactor_tab(caltab) );
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_read_twoport_cal_type(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_READ_TWOPORT_CAL_TYPE ]                                        :
 :  AP_PTR->   [LWORD] -- caltab
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_read_twoport_cal_type(VOID)
    {
    APK_RET_TYPE      retval        = CONT_AP;
    LWORD             sts           = STS_OK;        
    RFP_CALFACTOR_TAB caltab;
    BOOL              is_match = NO;
    
    DBX_BEGIN("rfp_read_twoport_cal_type");

    caltab = (RFP_CALFACTOR_TAB) AP_LWORD();
    sts = rfmp_tm->ltx_only_twoport_cal_type_match ( rfp_to_rfmp_calfactor_tab(caltab), &is_match );
    local_fault_ck ( sts, &retval, __LINE__ );

    ANS_LEN(sizeof(LWORD));
    ANS_LWORD( (LWORD)is_match );
    ++ans_req;

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_read_last_twoport(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_LTX_READ_LAST_TWOPORT ]                                        :
 :  AP_PTR->   [LWORD] -- RFP_VOLTS_DBM type
 :              
 :  Takes in volts/watts/dbm and returns 8x2 float array of measurements
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_ltx_read_last_twoport(VOID)
    {
    APK_RET_TYPE  retval        = CONT_AP;
    LWORD         sts           = STS_OK;
    RFP_VOLTS_DBM units;
    WORD  i, j;
    FLOAT         meas_val[RFP_MAX_TWOPORT_MEASUREMENTS][NUM_RFP_COMPLEX_NUM];
    
    DBX_BEGIN("rfp_ltx_read_last_twoport");

    units = (RFP_VOLTS_DBM) AP_LWORD();
    sts = rfmp_tm->ltx_only_read_last_twoport ( rfp_to_rfmp_volts_dbm( units ), meas_val);
    
    local_fault_ck ( sts, &retval, __LINE__ );

    ANS_LEN( (RFP_MAX_TWOPORT_MEASUREMENTS * NUM_RFP_COMPLEX_NUM * sizeof(FLOAT)) );
    for ( i = 0; i < RFP_MAX_TWOPORT_MEASUREMENTS; i++ )
        {
        for ( j = 0; j < NUM_RFP_COMPLEX_NUM; j++)
            {
            ANS_FLOAT( meas_val[i][j] );
            }
        }
    ++ans_req;
    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_read_last_oneport(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_LTX_READ_LAST_ONEPORT ]                                        :
 :  AP_PTR->   [LWORD] -- RFP_VOLTS_DBM type
 :              
 :  Takes in volts/watts/dbm and returns 8x2 float array of measurements
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_ltx_read_last_oneport(VOID)
    {
    APK_RET_TYPE  retval        = CONT_AP;
    LWORD         sts           = STS_OK;
    RFP_VOLTS_DBM units;
    WORD  i, j;
    FLOAT         meas_val[RFP_MAX_ONEPORT_MEASUREMENTS][NUM_RFP_COMPLEX_NUM];
    
    DBX_BEGIN("rfp_ltx_read_last_oneport");

    units = (RFP_VOLTS_DBM) AP_LWORD();
    sts = rfmp_tm->ltx_only_read_last_oneport ( rfp_to_rfmp_volts_dbm( units ), meas_val);
    
    local_fault_ck ( sts, &retval, __LINE__ );

    ANS_LEN( (RFP_MAX_ONEPORT_MEASUREMENTS * NUM_RFP_COMPLEX_NUM * sizeof(FLOAT)) );
    for ( i = 0; i < RFP_MAX_ONEPORT_MEASUREMENTS; i++ )
        {
        for ( j = 0; j < NUM_RFP_COMPLEX_NUM; j++)
            {
            ANS_FLOAT( meas_val[i][j] );
            }
        }
    ++ans_req;
    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_user_resbw(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_SET_USER_RESBW]                                        :
 :  AP_PTR->   [DOUBLE] -- if freq 
 :             [LWORD ] -- filter
 :             [LWORD ] -- divider
 :             [LWORD ] -- samples
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_set_user_resbw(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    POST_PGA_FILTER filter;
    LWORD  samples;
    LWORD  divider;
    DOUBLE if_freq;
    
    DBX_BEGIN("rfp_set_user_resbw");

    if_freq = AP_DOUBLE();
    filter  = (POST_PGA_FILTER) AP_LWORD();
    divider = AP_LWORD();
    samples = AP_LWORD();
    
    sts = rfmp_tm->set_user_resbw ( if_freq, filter, divider, samples );
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

APK_RET_TYPE rfmp_restore_state(BOOL restore_all_gens);
/*-h- EXPORT APK_RET_TYPE rfp_restore_conn_gen_state(void) 
 *
 *              [ RFP_RESTORE_CONN_GEN_STATE ]
 */
EXPORT APK_RET_TYPE rfp_restore_conn_gen_state(VOID)
    {
    return rfmp_restore_state (NO);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_set_modulaton_mode(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_SET_MODULATON_MODE ]                                        :
 :  AP_PTR->   [WORD] -- Modulation mode to set.
 :             [WORD] -- Whether it is 'all_chans' or specific ones
 :             [WORD] -- tone type
 :             [WORD] -- gen type
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_set_modulaton_mode(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 3;
    RFP_MODULATION_TYPES mod_typ;
    RFP_CHAN_FLAG        chan_sts;
    RFP_TONE_TYPE  tone_type;
    SHORT_GEN_TYPE gen_type;
    
    DBX_BEGIN("rfp_set_modulaton_mode");

    // Get args
    mod_typ  = (RFP_MODULATION_TYPES)AP_WORD();
    chan_sts = (RFP_CHAN_FLAG)AP_WORD();
    tone_type = (RFP_TONE_TYPE)AP_WORD();
    gen_type  = (SHORT_GEN_TYPE)AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );
    if ( STS_OK == sts )
        {
        sts = rfmp_tm->set_modulation_mode( (RFMP_MODULATION_TYPES)mod_typ,
                                            rfp_to_rfmp_tone_type( tone_type ),
                                            gen_type,
                                            rfp_to_rfmp_chan_flag(chan_sts));
        }
    
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_add_modulaton_mode(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_ADD_MODULATON_MODE ]                                        :
 :  AP_PTR->   [WORD] -- modulation mode
 :             [WORD] -- tone type
 :             [WORD] -- gen type
 :             [   ] -- 
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_add_modulaton_mode(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 3;
    RFP_MODULATION_TYPES mod_typ;
    RFP_TONE_TYPE  tone_type;
    SHORT_GEN_TYPE gen_type;
     
    DBX_BEGIN("rfp_add_modulaton_mode");

    // Get args
    mod_typ   = (RFP_MODULATION_TYPES)AP_WORD();
    tone_type = (RFP_TONE_TYPE)AP_WORD();
    gen_type  = (SHORT_GEN_TYPE)AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts ) sts = rfmp_tm->add_modulation_mode ( (RFMP_MODULATION_TYPES)mod_typ,
                                                              rfp_to_rfmp_tone_type( tone_type ),
                                                              gen_type, RFMP_CHANS_SENT );
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_am_modulation(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_SET_AM_MODULATION ]                                        :
 :  AP_PTR->   [WORD ] -- AM modulation type
 :              /  \
 :      Internal   External
 :           /        \
 :    [DOUBLE]--freq   [WORD] --ac or dc
 :           \        /          
 :             [WORD ] -- ratio units
 :             [FLOAT] -- depth ratio
 :             [WORD ] -- tone type
 :             [WORD ] -- gen type
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_set_am_modulation(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 3;
    RFP_MODULATION_TYPES   mod_typ;
    AM_EXT_MODULATION_TYPE am_ext_typ  = (AM_EXT_MODULATION_TYPE)NO_ENTRY;
    DOUBLE                 am_int_freq = 0.0;
    RFP_RATIO_UNITS        rat_unit;
    FLOAT                  ratio;
    RFP_TONE_TYPE          tone_type;
    SHORT_GEN_TYPE         gen_type;
    
    DBX_BEGIN("rfp_set_am_modulation");

    // Get args
    mod_typ = (RFP_MODULATION_TYPES)AP_WORD();

    // Internal freq, or external ac/dc
    if ( AM_INTERNAL == mod_typ ) am_int_freq = AP_DOUBLE();
    else am_ext_typ = (AM_EXT_MODULATION_TYPE)AP_WORD(); 

    // Set the units on the ratio and the ratio itself
    rat_unit  = (RFP_RATIO_UNITS)AP_WORD();
    ratio     = AP_FLOAT();
    tone_type = (RFP_TONE_TYPE)AP_WORD();
    gen_type  = (SHORT_GEN_TYPE)AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts )
        {
        if ( AM_INTERNAL == mod_typ )
            {
            sts = rfmp_tm->set_am_internal_params ( rfp_to_rfmp_tone_type( tone_type ), gen_type,
                                                    am_int_freq,
                                                    rfp_to_rfmp_ratio_units( rat_unit ), ratio );
            }
        else
            {
            sts = rfmp_tm->set_am_external_params ( rfp_to_rfmp_tone_type( tone_type), gen_type,
                                                    rfp_to_rfmp_am_ext_modulation_type( am_ext_typ ),
                                                    rfp_to_rfmp_ratio_units( rat_unit ), ratio );
            }
        }
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_meas_overflow(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_MEAS_OVERFLOW ]                                        :
 :  AP_PTR->   [   ] -- 
 :
 :  This routine returns the measure overflow flag
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_meas_overflow(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 0;
    BOOL         meas_overflow = FALSE;
    WORD port;
    WORD i ;
    
    DBX_BEGIN("rfp_meas_overflow");

    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    for ( i = 0; i < port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = port_list.ports[i];
        sts = rfmp_tm->measure_overflow ( port, &meas_overflow );
        if (TRUE == meas_overflow) break;
        }
    
    /* Return the measure_overflow status */
    ANS_LEN(sizeof(WORD));     // Cadence Booleans are Words
    ANS_WORD ( (WORD)meas_overflow );
    ++ans_req;                 // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_load_user_win(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_LOAD_USER_WIN ]                                        :
 :  AP_PTR->   [ LWORD       ] -- NULL      
 :             [ LWORD       ] -- Which user window to load
 *     VD_PTR->[ FLOAT[4096] ] -- User window data 
 :
 :  This routine gets a user window and loads it.
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_load_user_win(VOID)
    {
    APK_RET_TYPE      retval        = CONT_AP;
    LWORD             sts           = STS_OK;        
    WORD              reqd_baseline = 0;
    RFP_FILTER_WINDOW user_win;
    LWORD             i;
    LWORD             junk;       /* VD placeholder */
    
    DBX_BEGIN("rfp_load_user_win");

    junk = AP_LWORD();
    user_win = (RFP_FILTER_WINDOW) AP_LWORD();
    for ( i = 0; i < RFP_MAX_SAMPLES; i++ )  glbl_bigass_buf[i] = VD_FLOAT();
        
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts ) sts = rfmp_tm->load_data_win ( glbl_bigass_buf,
                                                        rfp_to_rfmp_filter_window(user_win) );
    
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_embedded_twoport(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_EMBEDDED_TWOPORT ]                                        :
 :
 : This function returns the last twoport
 : composite calfactors used in a measurement.
 :.............................................................................
 */
EXPORT APK_RET_TYPE rfp_embedded_twoport(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;
    FLOAT        twoport_cal[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM];
    LWORD        i,j;
    
    DBX_BEGIN("rfp_embedded_twoport");

    sts = rfmp_tm->ltx_get_last_twoport_cals(port_list.ports[0],
                                            port_list2.ports[0], twoport_cal);

    /* Return the calfactor array.  Assume 12-term correction for simplicity */
    ANS_LEN(NUM_RFP_E_TERMS_12 * NUM_RFP_COMPLEX_NUM * sizeof(FLOAT)); 
    for (i = 0; i < NUM_RFP_E_TERMS_12; i++)
        {
        for (j=0; j < NUM_RFP_COMPLEX_NUM; j++)
            {
            ANS_FLOAT ( twoport_cal[i][j] );
            }
        }
    ++ans_req;                 // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_embedded_oneport(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_EMBEDDED_ONEPORT ]                                        :
 :
 : This function returns the last oneport
 : composite calfactors used in a measurement.
 :.............................................................................
 */
EXPORT APK_RET_TYPE rfp_embedded_oneport(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;
    FLOAT        oneport_cal[RFP_MAX_ONEPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM];
    LWORD        i,j;
    
    DBX_BEGIN("rfp_embedded_oneport");

    sts = rfmp_tm->ltx_get_last_oneport_cals(port_list.ports[0], oneport_cal);
    
    /* Return the calfactor array, assume 3 element array */
    ANS_LEN(NUM_RFP_E_TERMS_03 * NUM_RFP_COMPLEX_NUM * sizeof(FLOAT)); 
    for (i = 0; i < NUM_RFP_E_TERMS_03; i++)
        {
        for (j=0; j < NUM_RFP_COMPLEX_NUM; j++)
            {
            ANS_FLOAT ( oneport_cal[i][j] );
            }
        }
    ++ans_req;                 // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT rfp_init_driver(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_INIT_DRIVER]                                             :
 :                                                                            :
 : This function receives the list of generators to be inventoried            :
 :.............................................................................
 */
EXPORT APK_RET_TYPE rfp_init_driver(VOID)
{
  generators_to_inventory = AP_WORD();
  if (need_init_driver)
  {
    rfmp_tm->init("rfmp_tm" ,RFMP_MAX_STATES_PER_HD);
    need_init_driver = false;
    printf ( "RFMP done powering up\n" );
  }
  return CONT_AP;
}

#ifdef TEMPLATE_FOR_WRAPPER_FUNCTIONS
/*-h-   EXPORT APK_RET_TYPE (VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [ ]                                        :
 :  AP_PTR->   [   ] -- 
 :             [   ] -- 
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE (VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 0;
    
    DBX_BEGIN("");

    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }
#endif /* TEMPLATE... */

