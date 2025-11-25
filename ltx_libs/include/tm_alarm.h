#ifndef TM_ALARM_H
#define TM_ALARM_H
/* 
 *                   tm_alarm.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987, LTX Corporation
 *
 *
 *  TM_ALARM.H -- Alarms type, address, and macro defs for generic TM's
 *                       ****  To be used by the TM Drivers  ****
 *  
 *  Revision History:  
 *      11/12/91    pk/yuri define ZERO_BITS here !!!!!, and not as NULL, but as 0;
 *                              also TM_MASKABLE, and TM_UPGRADABLE changed from NULL to 0
 *      Jul-18-90   SKIP    Shifted TM_*_SEG constants up one nibble to
                               allow 2047 faults, permenent, and transient alarms.
 *      Aug-04-88   dst     Added SET_P_ALARM_ON_CONDITION macro
 *      May-23-88   pbr     Created from parts of tm_alarms.h.
 */

#define ZERO_BITS   0
/********************************
***   ALARM FLAGS CONSTANTS   ***
********************************/

#define TM_MASKABLE            0
#define TM_NON_MASKABLE        BIT1

#define TM_UPGRADABLE          0
#define TM_NON_UPGRADABLE      BIT2

#define TM_PRE_UPGRADE         YES
#define TM_NON_PRE_UPGRADE     NO



/******************************************
*****   GLOBAL SEGment Declarations   *****
******************************************/

#define  TM_FAULT_SEG         0x0800    /*  Starting value of Fault Codes              */
#define  TM_P_ALARM_SEG       0x1000    /*  Starting value of Permanent Alarm Codes    */
#define  TM_T_ALARM_SEG       0x2000    /*  Starting value of Transient Alarm Codes    */
#define  TM_BOTTOM_OF_SEG     0xFFFF    /*  Points to the Bottom of the Fault/Alarm Codes */

#define  TM_FAULT_BASE        TM_MAX_GBL_FAULT + 1
#define  TM_P_ALARM_BASE      TM_MAX_GBL_P_ALARM + 1
#define  TM_T_ALARM_BASE      TM_MAX_GBL_T_ALARM + 1



/*****************************************
*****   GLOBAL Routine Declaration   *****
*****************************************/

/*
extern     VOID    check_clear_alarm_ltch();
extern          WORD    tm_check_on_p_alarm();
extern            VOID    clear_bit();
extern            LWORD   clear_lbit();
extern          VOID    clear_field_alarms();
extern     VOID    clear_software_alarms();
extern            VOID    downgrade_alarms();
extern            VOID    dump_perm_table();
extern            VOID    dump_tran_table();
extern              LWORD   get_bit();
extern      WORD    get_first_alarm();
extern    VOID    global_faults_init();
extern     VOID    global_p_alarms_init();
extern     VOID    global_t_alarms_init();
extern       VOID    init_bit_field();
extern        VOID    init_alarm_hw();
extern           VOID    init_fault();
extern            VOID    init_p_alarm();
extern      VOID    init_p_bit_fields();
extern            VOID    init_t_alarm();
extern      VOID    init_t_bit_fields();
extern     VOID    make_fault_table();
extern      VOID    make_p_alarm_table();
extern      VOID    make_t_alarm_table();
extern                 VOID    mask_alarm();
extern           WORD    next_alarm();
extern         VOID    perm_upgrade();
extern            VOID    read_chan_alarms();
extern          VOID    reduce_p_alarm();
extern          VOID    remove_t_alarm();
extern                  WORD    set_alarm();
extern              VOID    set_bit();
extern            VOID    set_fault();
extern             LWORD   set_lbit();
extern                 VOID    tm_rd_alarms();
extern         VOID    tran_upgrade();
extern               VOID    unmask_alarm();
extern              VOID    upgrade_alarm();
*/
#endif /* TM_ALARM_H */
