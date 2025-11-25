/*
**  This source file is the property of LTX Corporation.
**             Copyright 1984-2000, LTX Corporation
**
** Revision History:
**
**  02-07-01    yux     Changed conditional constants to be dependent on runtime flag "using_sim"
**  00-06-01    cheil   Modified values for TH_ANA_PWR_MIN, TH_DIG_PWR_MIN and TH_SA_PWR_MIN.
**                      All values went from 4.7 to 3.75
**
*/

#ifndef TC_PH_H
#define TC_PH_H

#include "include/pwrup_structs.h"

#define  PH_CONTROL_YES  0
#define  PH_CONTROL_NO   1

/* Define a tester/simulator indenpendent version of those constants to be used by the
 * pwrup/inventory subsystems. Only one version of libraries are compiled for those
 * subsystems so we have to use those constants in a different way
 */

extern BOOL    using_sim; //global flag
extern LCOUNT  pVmeOffset;

#define  	TH1_EEPROM_REG  		( using_sim ? 0xC0DE1008 : 0x00DE1008 )
#define  	TH2_EEPROM_REG  		( using_sim ? 0x00DE2008 : 0xC0DE2008)

#define  	TH1_BUS_RESET_REG   	( using_sim ? 0xC0DE1116 : (pVmeOffset + 0x00DE1116))
#define  	TH2_BUS_RESET_REG   	( using_sim ? 0xC0DE2116 : (pVmeOffset + 0x00DE2116 ))

#define 	TC_PH_HEAD_PWR_CTRL     ( using_sim ? 0xC0DE401E : (pVmeOffset + 0x00DE401E)) /* POWER ON REGISTER */
#define         GLBIF_HEAD_PWR_CTRL     ( using_sim ? 0xC0DE401E : (pVmeOffset + 0x00DE401E))

	/* POWER ON REGISTER BIT DEFINITIONS */

#define ENABLE_HPC                0x0100
#define HD_A_EE_PWR_EN            0x0004
#define HD_B_EE_PWR_EN            0x0040
#define HD_A_PWR_ON_EN            0x0001
#define HD_B_PWR_ON_EN            0x0010
#define HD_A_COOL_EN              0x0008
#define HD_B_COOL_EN              0x0080
#define HD_A_SA_EN                0x0002
#define HD_B_SA_EN                0x0020

#define CL_A_ON                0xEF
#define CL_B_ON                0xDF

/* POWER STATUS REGISTER  and BIT DEFINITIONS */

#define  TC_PH_PWR_STATUS_REG  ( using_sim ? 0xC0DE4028 : (pVmeOffset + 0x00DE4028 ))
#define  GLBIF_HPC_BUS_STS     ( using_sim ? 0xC0DE4028 : ((uintptr_t)pVmeOffset + 0x00DE4028 ))

#define  SYS_COOLING_OK        0x0800

#define  SA_B_OFF_             0x0400
#define  H2_SA_PWR_SW          0x0200
#define  H2_HD_PWR_SW          0x0100
#define  HD_B_COOLING_OK       0x0080
#define  HD_B_PS_FAULT_        0x0040

#define  SA_A_OFF_             0x0010
#define  H1_SA_PWR_SW          0x0008
#define  H1_HD_PWR_SW          0x0004
#define  HD_A_COOLING_OK       0x0002
#define  HD_A_PS_FAULT_        0x0001


#define  HPC_NO_PS_FAULT     0x0001
#define  HPC_COOLING_OK      0x0002
#define  HPC_TH_PWR_SWITCH   0x0004
#define  HPC_SA_PWR_SWITCH   0x0008
#define  HPC_SA_PWR_ENABLE   0x0010

#define  HEAD_PWR_CTRL_HD_SHIFT 4
#define  HPC_BUS_STS_HD_SHIFT   6

#define  TH_DIG_PWR_MAX  5.7
#define  TH_DIG_PWR_MIN  3.75
#define  TH_ANA_PWR_MAX  5.7
#define  TH_ANA_PWR_MIN  3.75
#define  TH_SA_PWR_MAX   5.7
#define  TH_SA_PWR_MIN   3.75

#define  PWR_STS_OK          1
#define  SA_SWITCH_OFF       0
#define  TH_SWITCH_OFF       0
#define  SA_PWR_DOWN        -1
#define  TH_DIG_PWR_DOWN    -2
#define  TH_ANA_PWR_DOWN    -3
#define  HD_PS_FAULT        -4
#define  SA_TH_SWITCH_OFF   -5
#define  TH_COOLING_FAULT   -6
#define  SYS_COOLING_FAULT  -7
#define  SA_PWR_TOGGLED     -8

#define  TH_TYPE_OTHER       0
#define  TH_TYPE_HF          1
#define  TH_TYPE_ANALOG_ONLY 2

#define  TH_POWER_IRQ_REG          ( using_sim ? 0xC0DE4040 : (pVmeOffset + 0x00DE4040 ))
#define  TH_POWER_IRQ_MASK_OLD     ( using_sim ? 0xC0DE401C : (pVmeOffset + 0x00DE401C ))

#define  HD1_PWR_IRQS          0x107
#define  HD2_PWR_IRQS          0x170

#define  HD1_PWR_IRQS_OLD          0xC0
#define  HD2_PWR_IRQS_OLD          0x30

#define COOLER_LTCHD_LEVEL_LOW_FAIL_        0x00800000
#define COOLER_LTCHD_LEVEL_HIGH_FAIL_       0x00400000
#define COOLER_PRESS_MAIN_FAIL_             0x00200000
#define COOLER_PRESS_PUMP_FAIL_             0x00100000
#define COOLER_OVER_PURGE_FAIL_             0x00080000
#define COOLER_LEVEL_LOW_FAIL_              0x00040000
#define COOLER_LEVEL_HIGH_FAIL_             0x00020000
#define COOLER_LEVEL_WARN_FAIL_             0x00010000
#define COOLER_LTCHD_TEMP_TH_FAIL_          0x00008000
#define COOLER_LTCHD_TEMP_DIG_FAIL_         0x00004000
#define COOLER_LTCHD_PRESS_TH_A_FAIL_       0x00002000
#define COOLER_LTCHD_PRESS_TH_B_FAIL_       0x00001000
#define COOLER_LTCHD_FLOW_RATE_FAIL_        0x00000800
#define COOLER_LTCHD_PRESS_MAIN_FAIL_       0x00000400
#define COOLER_LTCHD_PRESS_PUMP_FAIL_       0x00000200
#define COOLER_LTCHD_OVER_PURGE_FAIL_       0x00000100
#define COOLER_LTCHD_PUMP_ON                0x00000080
#define COOLER_AIR_COOL_A_FAIL_             0x00000040 
#define COOLER_AIR_COOL_B_FAIL_             0x00000020
#define COOLER_LIQUID_COOLER_PRESENT_       0x00000010
    
    
#define DIG_LTCHD_P5V_FAULT_                0x00800000
#define DIG_LTCHD_P3_3V_FAULT_              0x00400000
#define DIG_LTCHD_P15V_FAULT_               0x00200000
#define DIG_LTCHD_PS_TEMP_FAULT_            0x00100000
#define DIG_LTCHD_N2V_FAULT_                0x00080000
#define DIG_LTCHD_5_2V_FAULT_               0x00040000
#define DIG_LTCHD_N15V_FAULT_               0x00020000
#define DIG_LTCHD_TEMP_FAULT_               0x00010000
#define DIG_LTCHD_PS1_OVR_I_                0x00008000
#define DIG_LTCHD_PS2_OVR_I_                0x00004000
#define DIG_LTCHD_PS3_OVR_I_                0x00002000
#define DIG_LTCHD_PS4_OVR_I_                0x00001000
#define DIG_LTCHD_PS5_OVR_I_                0x00000800
#define DIG_LTCHD_PS6_OVR_I_                0x00000400
#define DIG_LTCHD_PS1_ISHARE_FAIL_          0x00000200
#define DIG_LTCHD_PS3_ISAHRE_FAIL_          0x00000100
        
#define DIG_LTCHD_PS5_ISHARE_FAIL_          0x00000008
#define DIG_PS_FAULT_                       0x00000004
#define DIG_CRATE_POWER_SWITCH              0x00000002
#define DIG_SYS_COOLING_OK                  0x00000001
 
#define LIQUID_COOLER_PRESENT               0x00000010
#define DIG_CRATE_POWER_SWITCH              0x00000002

#define TURN_PWR_ON                         0x00040000
#define TURN_PWR_OFF                        0x00060000
#define CLR_PS_FAULTS                       0x00020000
#define COOLER_CLR_HD1_FAULTS               0x00080000
#define COOLER_CLR_HD2_FAULTS               0x000A0000


#define  MAX_TH_CARDS    256
           
/* Eeprom bus */
/* bit 0: data bit
 * bit 1: data direction (1=read)
 * bit 2: shift register strobe
 * bit 3: clock line enable
 */
#define  SHIFT_STRB_HI   0x04
#define  SHIFT_STRB_LO   0x00
#define  W_CLOCK_HI      0x08    /* clock hi for writes */
#define  W_CLOCK_LO      0x00    /* clock lo for writes */
#define  R_CLOCK_HI      0x0A    /* clock hi for reads */
#define  R_CLOCK_LO      0x02    /* clock lo for reads */
#define  IN_DATA         0x01    /* mask for data input */
#define  CE_LO           0x80    /* pat in sr to set en low */

#define  EE_SA_SEL       (TH_EN0 + TH_CLK7 + TH_DATA3)
#define  EE_SB_SEL       (TH_EN0 + TH_CLK7 + TH_DATA2)

#define  TH_PSC_MUX_CLK  (TH_EN3 + TH_CLK7 + TH_DATA3)
#define  TH_PSC_PWR_CLK  (TH_EN3 + TH_CLK6 + TH_DATA3)
#define  TH_PSC_ADC_CLK  (TH_EN3 + TH_CLK5 + TH_DATA3)

/*  Shift register map:   */

#define  CLK_CT          8
#define  EN_CT           4
#define  DATA_CT         4

#define  MAX_TC_PH_STRING_LEN       256

typedef struct
    {
    BYTE maxlen ;
    BYTE len ;
    TEXT txt[ MAX_TC_PH_STRING_LEN ] ;
    }   TC_PH_STRING ;

/*
 *  PH CONTROL REGISTERS
 */
 
typedef struct               
    {
    LWORD  eeprom ;           /* eeproms                   */
    LWORD  eeprom_power ;     /* eeprom power              */
    LWORD  th_power ;         /* test head power           */
    LWORD  th_bus_reset ;     /* th bus reset              */
    }   TC_PH_CTRL_REG ;
 
/*
 *  PH CONTROL STATUS
 */

typedef struct
    {
    BOOL  th_pwr_switch ;   /* th power switch on? */
    BOOL  th_power ;        /* test head power (software) on? */ 
    LWORD read_data_ptr ;   /* address of most current data to tc */
    }    TC_PH_STATUS_T ;

/*
 *  GENERAL BUFFERS
 */

typedef struct
    {
    LWORD  size ;
    TC_PH_STRING data ;
    }   STR_BUFFER ;
             
typedef struct
    {
    LWORD size ;
    WORD  data ;
    }   WORD_BUFFER ;

typedef struct
    {
    LWORD size ;
    INT   data ;
    }   INT_BUFFER ;
                   
typedef struct
    {
    LWORD size ;
    WORD  data[16] ;
    }  WORD_ARR_BUFFER ;


/* Initialize eeproms (structure also defined in include/tc_cmds.h)
 */

typedef struct
    {
    LWORD  crate_num     ALIGN_WORD;
    WORD   eeprom_mask   ALIGN_WORD;
    WORD   id            ALIGN_WORD;
    WORD   rev           ALIGN_WORD;
    LWORD  snum          ALIGN_WORD;
    WORD   var           ALIGN_WORD;
    WORD   store_ct      ALIGN_WORD;
    LWORD  tr_num        ALIGN_WORD;
    WORD   man_date      ALIGN_WORD;
    LWORD  err_code      ALIGN_WORD;
    WORD   err_date      ALIGN_WORD;
    WORD   soft_vers     ALIGN_WORD;
    WORD   soft_rev      ALIGN_WORD;
    WORD   rework        ALIGN_WORD;
    }  EE_INIT_DATA ;


   

typedef struct
    {
    LWORD       size ;
    BOARD_DATA  data[MAX_TH_CARDS] ;
    }  EE_DATA_BUFFER ;


                         

#endif /* TC_PH_H */
