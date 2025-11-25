#ifndef RF3G_FCTTAB_H
#define RF3G_FCTTAB_H

/*******************************************************************************
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997, LTX Corporation
 *
 *
 *  RF3G_FCTTAB.H -- Opcodes for the RF3G, to be processed into a
 *                   branch table by "offset_functab"
 *
 *                   In global_opcodes.h, TM_MAX_GLOBAL_OP defined as 63
 *
 *
 *  REVISION HISTORY:   (Most Recent First)
 *
 *  99-12-02    dlr add RF3G_LO_TO_EXT_REF 
 *  99-11-19    dlr add RF3G_GET_INVENTORY
 *	09-02-13	pk	add RF3G_SET_GENERATOR, RF3G_SET_REGISTER, RF3G_READ_REGISTER
 *	98-01-30	pk	add some diagnostic opcodes
 *  	97-09-12   	rice   	Added actual functions for each opcode.
 *  	97-09-02   	pk	1) replace ** number ** with ** function name **
 *                    		2) move 'additional constants' definitions to rf3g_opcodes.h (anything but
 *                              	the 'RF3G_...   TM_MAX_GLOBAL_OP + 'n' ** function name **' causes
 *                              	the tool which builds rf3g_fct.blt.c in the driver to fail
 *  97-07-30   rice   File Created.
 */

#define RF3G_EOAP                   TM_MAX_GLOBAL_OP + 1   /* eoap */
#define RF3G_CONNECT_IF             TM_MAX_GLOBAL_OP + 2   /* rf3g_connect_if */
#define RF3G_CONNECT_PM             TM_MAX_GLOBAL_OP + 3   /* rf3g_connect_pm */
#define RF3G_RESET                  TM_MAX_GLOBAL_OP + 4   /* rf3g_reset */
#define RF3G_WAIT                   TM_MAX_GLOBAL_OP + 5   /* rf3g_wait */
#define RF3G_DISCONNECT             TM_MAX_GLOBAL_OP + 6   /* rf3g_disconnect_all */
#define RF3G_DISCONNECT_SOURCE      TM_MAX_GLOBAL_OP + 7   /* rf3g_disconnect_source */
#define RF3G_DISCONNECT_MEASURE     TM_MAX_GLOBAL_OP + 8   /* rf3g_disconnect_measure */
#define RF3G_DISCONNECT_PM          TM_MAX_GLOBAL_OP + 9   /* rf3g_disconnect_pm */
#define RF3G_SET_SRC                TM_MAX_GLOBAL_OP + 18  /* rf3g_set_source */
#define RF3G_SET_AUX                TM_MAX_GLOBAL_OP + 19  /* rf3g_aux_source */
#define RF3G_SET_RMS                TM_MAX_GLOBAL_OP + 20  /* rf3g_mode_rms */
#define RF3G_SET_CW                 TM_MAX_GLOBAL_OP + 21  /* rf3g_mode_cw */
#define RF3G_SET_RATIO              TM_MAX_GLOBAL_OP + 22  /* rf3g_mode_ratio */
#define RF3G_SET_FREQ               TM_MAX_GLOBAL_OP + 23  /* rf3g_mode_frequency */
#define RF3G_SET_WBIF               TM_MAX_GLOBAL_OP + 24  /* rf3g_mode_wbif */
#define RF3G_SET_NOISE              TM_MAX_GLOBAL_OP + 25  /* rf3g_mode_noise */
#define RF3G_SET_MAX                TM_MAX_GLOBAL_OP + 26  /* rf3g_apk_dummy */
#define RF3G_MEASURE_CW             TM_MAX_GLOBAL_OP + 27  /* rf3g_measure_cw */
#define RF3G_MEASURE_RMS            TM_MAX_GLOBAL_OP + 28  /* rf3g_measure_rms */
#define RF3G_MEASURE_FREQ           TM_MAX_GLOBAL_OP + 29  /* rf3g_measure_frequency */
#define RF3G_MEASURE_MAG            TM_MAX_GLOBAL_OP + 30  /* rf3g_measure_mag */
#define RF3G_MEASURE_COMPLEX        TM_MAX_GLOBAL_OP + 31  /* rf3g_measure_complex */
#define RF3G_MEASURE_DOMAIN         TM_MAX_GLOBAL_OP + 32  /* rf3g_measure_domain */
#define RF3G_MEASURE_RATIO          TM_MAX_GLOBAL_OP + 33  /* rf3g_measure_ratio */
#define RF3G_MEASURE_NOISE          TM_MAX_GLOBAL_OP + 34  /* rf3g_measure_noise */
#define RF3G_MEASURE_RAW            TM_MAX_GLOBAL_OP + 35  /* rf3g_measure_raw */
#define RF3G_MEASURE_RAW_LOCAL      TM_MAX_GLOBAL_OP + 36  /* rf3g_measure_raw_local */
#define RF3G_READ_CW                TM_MAX_GLOBAL_OP + 37  /* rf3g_read_cw */
#define RF3G_READ_RMS               TM_MAX_GLOBAL_OP + 38  /* rf3g_read_rms */
#define RF3G_READ_FREQ              TM_MAX_GLOBAL_OP + 39  /* rf3g_read_frequency */
#define RF3G_READ_MAG               TM_MAX_GLOBAL_OP + 40  /* rf3g_read_mag */
#define RF3G_READ_COMPLEX           TM_MAX_GLOBAL_OP + 41  /* rf3g_read_complex */
#define RF3G_READ_DOMAIN            TM_MAX_GLOBAL_OP + 42  /* rf3g_read_domain */
#define RF3G_READ_RATIO             TM_MAX_GLOBAL_OP + 43  /* rf3g_read_ratio */
#define RF3G_READ_NOISE             TM_MAX_GLOBAL_OP + 44  /* rf3g_read_noise */
#define RF3G_READ_RAW               TM_MAX_GLOBAL_OP + 45  /* rf3g_read_raw */
#define RF3G_READ_CAL               TM_MAX_GLOBAL_OP + 46  /* rf3g_read_cal_factor */
#define RF3G_READ_WBIF              TM_MAX_GLOBAL_OP + 47  /* rf3g_read_wbif */
#define RF3G_WRITE_CAL              TM_MAX_GLOBAL_OP + 48  /* rf3g_write_cals */
#define RF3G_STORE_CAL              TM_MAX_GLOBAL_OP + 49  /* rf3g_store_cal_factor */
#define RF3G_STORE_STATE            TM_MAX_GLOBAL_OP + 50  /* store_state */
#define RF3G_LOAD_STATE             TM_MAX_GLOBAL_OP + 51  /* restore_state */
#define RF3G_LOAD_CAL               TM_MAX_GLOBAL_OP + 52  /* rf3g_load_cals */
#define RF3G_RD_STATUS              TM_MAX_GLOBAL_OP + 53  /* read_status */
#define RF3G_READ_SAVE_RAW          TM_MAX_GLOBAL_OP + 54  /* rf3g_read_diag_buffers */
#define RF3G_READ_SAVE_CONV         TM_MAX_GLOBAL_OP + 55  /* rf3g_read_diag_buffers */
#define RF3G_READ_SAVE_ALL          TM_MAX_GLOBAL_OP + 56  /* rf3g_read_diag_buffers */
#define RF3G_READ_SAVE_POINTS       TM_MAX_GLOBAL_OP + 57  /* rf3g_read_diag_buffers */
#define RF3G_SET_GENERATOR          TM_MAX_GLOBAL_OP + 58  /* rf3g_set_generator     */
#define RF3G_SET_REGISTER           TM_MAX_GLOBAL_OP + 59  /* rf3g_set_register      */
#define RF3G_READ_REGISTER          TM_MAX_GLOBAL_OP + 60  /* rf3g_rd_register       */
#define RF3G_NO_OP                  TM_MAX_GLOBAL_OP + 61  /* rf3g_nop                */
#define RF3G_GP_UNTALK_UNL          TM_MAX_GLOBAL_OP + 62  /* rf3g_gp_untalk_unl      */
#define RF3G_GP_REMOTE_ENABLE       TM_MAX_GLOBAL_OP + 63  /* rf3g_gp_remote_enable   */
#define RF3G_GP_TIMEOUT             TM_MAX_GLOBAL_OP + 64  /* rf3g_gp_timeout         */
#define RF3G_GP_DEV_CLR             TM_MAX_GLOBAL_OP + 65  /* rf3g_gp_dev_clear       */
#define RF3G_GP_TALK                TM_MAX_GLOBAL_OP + 66  /* rf3g_gp_talk            */
#define RF3G_GP_LISTEN              TM_MAX_GLOBAL_OP + 67  /* rf3g_gp_listen          */
#define RF3G_GET_INVENTORY          TM_MAX_GLOBAL_OP + 68  /* rf3g_get_inventory      */
#define RF3G_LO_TO_EXT_REF          TM_MAX_GLOBAL_OP + 69  /* rf3g_lo_to_ext_ref      */
#define RF3G_SET_SRC_RANGE          TM_MAX_GLOBAL_OP + 70  /* rf3g_set_source_range */

#define LAST_RF3G_OPCODE            TM_MAX_GLOBAL_OP + 70
#define DUMMY_RF3G_OPCODE           LAST_RF3G_OPCODE + 1

#endif  /* RF3G_FCTTAB_H */



