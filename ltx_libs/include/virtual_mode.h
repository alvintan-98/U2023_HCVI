/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1995, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *   virtual_mode.h - structures associated with virtual mode
 */
 
/*
 *  Revision History:
 *  
 *  95-07-13    jec     Created
 *
 */

#ifndef VIRTUAL_MODE_H
#define VIRTUAL_MODE_H

typedef struct 
        {
        BOOL hd1;
        BOOL hd2;
        } VIRTUAL_INVENTORY_CTRL;

typedef struct
    {
    WORD            board_id;
    WORD            rev_level;
    LWORD           serial_num;
    BYTE            variation;
    BYTE            ck_sum_1;
    WORD            store_count;
    WORD            trans_num_hi;
    WORD            trans_num_lo;
    WORD            manuf_date;
    WORD            ee_spare_1;
    WORD            ee_spare_2;
    WORD            ltx_error_hi;
    WORD            ltx_error_lo;
    WORD            error_date;
    WORD            software_rev;
    BYTE            rework_center;
    BYTE            ck_sum_2;

    LWORD           crate_slot;
    } VIRTUAL_EEPROM_DATA;

typedef struct
    {
    WORD            number_of_slots;
    WORD            head;
    } VIRTUAL_EEPROM_HEADER;

typedef struct
    {
    WORD            number_of_slots;
    WORD            head;
    VIRTUAL_EEPROM_DATA first_eeprom_data;
    } VIRTUAL_EEPROM_MESSAGE;

#endif
