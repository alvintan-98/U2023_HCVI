/*******************************************************************************
 *             Copyright 2001, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * directed_cal_util.h  --  Directed calibration common data structures
 *                          for use in the tc, tcif, and drivers
 * 
 *******************************************************************************
 */

#ifndef DIRECTED_CAL_UTIL_H
#define DIRECTED_CAL_UTIL_H

#include "include/directed_calibration.h"
#include "include/tm_data_types.h"

#define DC_NOPORT 0xffff

/**************************************************************************/
/*        Interface   (NIC Processes only)                                */
/**************************************************************************/
WORD get_dir_cal_max_chans(WORD tmid);
LWORD  get_dir_cal_max_age ( WORD tmid, LWORD user_caltype, LWORD *max_age );
LWORD  get_caltype_depends_on_scm ( WORD tmid, LWORD user_caltype,
                                      BOOL *depends_on_scm );
LWORD  get_caltype_id_str ( WORD tmid, LWORD user_caltype,
                            const char **caltype_id_str );
LWORD  get_caltype_num_params ( WORD tmid, LWORD user_caltype,
                                WORD *num_params );
LWORD  get_caltype_param_arr ( WORD tmid, LWORD user_caltype,
                               DIR_CAL_DATA_TYPES **param_arr );
LWORD get_caltype_is_interpolable( WORD tmid, LWORD user_caltype,
                                   BOOL *is_interp);
LWORD get_caltype_from_id_str ( WORD tmid, TEXT *str, LWORD *user_typ );
BOOL  is_in_dir_cal_tmid_list ( WORD tmid );

LWORD dir_cal_num_caltypes_in_tm ( WORD tmid );
VOID get_dir_cal_caltype_list( WORD tmid, LWORD max_elem, LWORD *list );

LWORD dir_cal_num_tmids( VOID );
VOID get_dir_cal_tmid_list( WORD max_elem, WORD *list );
LWORD get_dir_cal_num_ltx_caltypes( WORD tmid, LWORD user_caltype,
                                    LWORD *num_elem );

LWORD  get_ltx_caltype_port_idx ( WORD tmid, LWORD user_caltype, TEXT *str,
                                  WORD *port_idx_min, WORD *port_idx_max);
WORD get_dir_cal_ltx_data_typ( WORD tmid, LWORD user_caltype,
                                TEXT *str, LCOUNT **data_arr );
LWORD get_dir_cal_ltx_caltype( WORD tmid, LWORD user_caltype,
                               LWORD str_idx, TEXT **str );

#endif

