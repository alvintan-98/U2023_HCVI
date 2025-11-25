/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1994, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  start_tm_sim.h - structure for automatically starting tm simulators
 */
 
/*
 *  Revision History:
 *  
 *  95-03-04    RTP     added structures to simulate eeproms
 *  94-08-16    RTP     Created
 *
 */

#ifndef START_TM_SIM_H
#define START_TM_SIM_H

#include "include/ltx_std.h"

#define AP_INDEX 0

#define     TM_MAX_AP_SIMS    6
#define     TM_MAX_DPS_SIMS   2
#define     TM_MAX_SMS_SIMS  16
#define     TM_MAX_DPRO_SIMS  8
#define     TM_MAX_SIMS      37      /* 6 ap's/head, 2 dps's, 1 each dp, ms, ppc603, pps, pvi, rf3g, 16 sms, tmu */


typedef struct
    {
    WORD            board_id        ALIGN_WORD;
    WORD            rev_level       ALIGN_WORD;
    LWORD           serial_num      ALIGN_WORD;
    BYTE            variation       ALIGN_BYTE;
    BYTE            ck_sum_1        ALIGN_BYTE;
    WORD            store_count     ALIGN_WORD;
    WORD            trans_num_hi    ALIGN_WORD;
    WORD            trans_num_lo    ALIGN_WORD;
    WORD            manuf_date      ALIGN_WORD;
    WORD            ee_spare_1      ALIGN_WORD;
    WORD            ee_spare_2      ALIGN_WORD;
    WORD            ltx_error_hi    ALIGN_WORD;
    WORD            ltx_error_lo    ALIGN_WORD;
    WORD            error_date      ALIGN_WORD;
    WORD            software_rev    ALIGN_WORD;
    BYTE            rework_center   ALIGN_BYTE;
    BYTE            ck_sum_2        ALIGN_BYTE;

    LWORD           crate_slot      ALIGN_WORD;
    } SIM_EEPROM_DATA;


typedef struct
    {
    WORD            number_of_slots ALIGN_WORD;
    WORD            head            ALIGN_WORD;
    } SIM_EEPROM_HEADER;


typedef struct
    {
    WORD            number_of_slots     ALIGN_WORD;
    WORD            head                ALIGN_WORD;
    SIM_EEPROM_DATA first_eeprom_data   ALIGN_WORD;
    } SIM_EEPROM_MESSAGE;
#endif
