/*******************************************************************************
 *
 *  DPS_OPCODES.H
 *
 *  dps_opcodes.h - file to define dps opcodes for the test statement compiler
 *
 *******************************************************************************
 */
#ifndef OBSOLETE
#include "include/dps_fcttab.h"
#else /*OBSOLETE*/
/* Use the function pkt opcode values defined below */
#endif /*OBSOLETE*/

/*******************************************************************************
 *  REVISION HISTORY: (Most Recent First)
 *
 *  98-03-24  fye   SPR #08970. Changed DPS_D_CAL_HS_REMOTE from 0x40 to 0x04.
 *  97-06-24  ras   SPR 10491, Added DPS_IGNORE_ALARMS to allow users to ignore clamp alarms
 *  97-04-17  rice  SPR 9159, Added DPS_FI_A for
 *                    "set dps <chanid> to fi <farray>...".
 *  90-01-16  alex  Added opcodes "DPS_PREP_FAST_S", "DPS_PREP_FAST_M" as 87
 *                    and 88 respectively.
 *******************************************************************************
 */

/**************************************************************/
/************************ ALARM SYSTEM DEFINES ****************/
/**************************************************************/

/*    Permanent Alarm ID's      */

#define DPS_MR_ALARM_ID            0x00
#define DPS_MRC_ALARM_ID           0x01
#define DPS_FR_ALARM_ID            0x02
#define DPS_FV_ALARM_ID            0x03
#define DPS_CLMP_ALARM_ID          0x04
#define DPS_VHI_ALARM_ID           0x05
#define DPS_VLO_ALARM_ID           0x06
#define DPS_LIM_ALARM_ID           0x07

#define DPS_PERM_ALARM_MASK        0xFF
#define DPS_NO_PERM_ALARMS         8
#define DPS_PERM_STS_OFFSET        0x30   

/*    Temporary Alarm Data ID's      */

#define DPS_MV_ALARM_ID            0x00
#define DPS_DUP_C_ALARM_ID         0x01
#define DPS_CMP_ALARM_ID           0x02
#define DPS_CB_ALARM_ID            0x03

#define DPS_NO_TEMP_ALARMS         4
#define DPS_TEMP_ALARM_MASK        0x0F
#define DPS_TEMP_STS_OFFSET        0x20   

/* new flag */
#define DPS_LO_I_MODE    0x1

/* Measure Options */

#define  DPS_M_NULL                   0x001
#define  DPS_M_DIFF                   0x002
#define  DPS_M_INTO                   0x004
#define  DPS_M_LMT                    0x008
#define  DPS_M_LCL_LMT                0x010
#define  DPS_SNGL_CHAN                0x020
#define  DPS_M_LCL                    0x040
#define  DPS_M_AVERAGE                0x080
#define  DPS_M_EVENT                  0x100
#define  DPS_M_RAW                    0x200

#define  DPS_M_OPCODE_MASK            0x1E0


/* Mask/Unmask alarm options */

#define DPS_MV_ALARM_MSK              0x001
#define DPS_FR_ALARM_MSK              0x002
#define DPS_FV_ALARM_MSK              0x004
#define DPS_CLMP_ALARM_MSK            0x008
#define DPS_LIM_ALARM_MSK             0x010
#define DPS_MR_ALARM_MSK              0x020
#define DPS_DUP_C_ALARM_MSK           0x040
#define DPS_CMP_ALARM_MSK             0x080

#define DPS_ALARM_MSK                 0x0FF

#ifndef OBSOLETE
/* The following function pkt opcode values are defined in
 * and included from dps_fcttab.h above.
 */
#else /*OBSOLETE*/

/*   FUNCTION OFFSETS   */
#define  DPS_EOP                      1
#define  DPS_FV                      64
#define  DPS_FV_A                    65
#define  DPS_FV_MX                   66
#define  DPS_MS_I                    67
#define  DPS_MS_I_MX                 68
#define  DPS_MS_I_LM                 69
#define  DPS_MS_I_MX_LM              70
/*
#define                              71
#define                              72
#define                              73
#define                              74
*/
#define  DPS_CLIST                   75
#define  DPS_C_CLIST                 76
#define  DPS_D_CLIST                 77
#define  DPS_CSET                    78
#define  DPS_SSET                    79
#define  DPS_EVENT_WT                80
#define  DPS_FI                      81
#define  DPS_FI_MX                   82
#define  DPS_MS_V                    83
#define  DPS_MS_V_MX                 84
#define  DPS_MS_V_LM                 85
#define  DPS_MS_V_MX_LM              86
#define  DPS_PREP_FAST_S             87
#define  DPS_PREP_FAST_M             88
#define  DPS_CLAMPS                  89
#define  DPS_FI_A                    90
/*
#define                              91
#define                              92
#define                              93
*/
#define  DPS_MK_LST_MS               94
#define  DPS_SET_DEBUG               95
#define  DPS_MK_HP_MS                96
#define  DPS_MS_AVG_RAW              97  /* No function yet */
#define  DPS_XEQ_ON_EVENT            98
#define  DPS_LOOP                    99
#define  DPS_CAP                    100
#define  DPS_RIP                    101
#define  DPS_RIP_WG                 102
#define  DPS_HD_CON                 103
#define  DPS_MT_CON                 104
#define  DPS_CL_CON                 105
#define  DPS_DISCON                 106
/*
#define                             107
*/
#define  DPS_PK_BANK                108
#define  DPS_GATE                   109
#define  DPS_ST_LADR                110
#define  DPS_ST_WADR                111
#define  DPS_ST_FADR                112
#define  DPS_RD_LADR                113
#define  DPS_RD_WADR                114
#define  DPS_RD_FADR                115
#define  DPS_ST_ST                  116
#define  DPS_LD_ST                  117
#define  DPS_CH_STAT                118
#define  DPS_RD_STATUS              119
#define  DPS_BANK_SEL               120
#define  DPS_NOM_CAL                121
#define  DPS_LOAD_CAL               122
#define  DPS_SET_C_LIST             123
#define  DPS_SET_V_LIST             124
#define  DPS_SET_LCL                125
#define  DPS_RD_LCL                 126
                                  
#define  DPS_MM_VBL_SNG             127
#define  DPS_MS_VBL_SNG             128
#define  DPS_MM_LCL_SNG             129
#define  DPS_MS_LCL_SNG             130
#define  DPS_MM_VBL_AVG             131
#define  DPS_MS_VBL_AVG             132
#define  DPS_MM_LCL_AVG             133
#define  DPS_MS_LCL_AVG             134
/*
#define                             135
#define                             136
#define                             137
#define                             138
#define                             139
#define                             140
#define                             141
#define                             142
*/
                                   
#define  DPS_E_MM_VBL_SNG           143
#define  DPS_E_MS_VBL_SNG           144
#define  DPS_E_MM_LCL_SNG           145
#define  DPS_E_MS_LCL_SNG           146
#define  DPS_E_MM_VBL_AVG           147
#define  DPS_E_MS_VBL_AVG           148
#define  DPS_E_MM_LCL_AVG           149
#define  DPS_E_MS_LCL_AVG           150
/*
#define                             151
#define                             152
#define                             153
#define                             154
#define                             155
#define                             156
#define                             157
#define                             158
*/
                                   
#define  DPS_RCV_MEAS               159
/*
#define                             160
*/
                                      
#define  DPS_CLR_EVENTS             161
#define  DPS_ENB_EVENT              162
#define  DPS_DIS_EVENT              163
#define  DPS_SEND_EVENT             164
                                      
#define  DPS_RD_ALARMS              165                    
#define  DPS_MSK_ALARMS             166                    
#define  DPS_UNMSK_ALARMS           167                    
#define  DPS_UPGRD_ALARMS           168                    
#define  DPS_DNGRD_ALARMS           169
#define  DPS_IGNORE_ALARMS          170  

#define  DPS_FCT_LST_SIZE           170

#endif /*OBSOLETE*/

                               
/* Argument Definitions   */

#define     DPS_RISE_TIME       0
#define     DPS_SETTLING_TIME   1
#define     DPS_OVERSHOOT       2
           
/* Connection Definitions  */

#define     DPS_HD_LF_HEAD         0x00  
#define     DPS_HD_LF_CRATE        0x01  
#define     DPS_HD_LS_HEAD         0x00  
#define     DPS_HD_LS_CRATE        0x02  
#define     DPS_HD_HS_REMOTE       0x00  
#define     DPS_HD_HS_LOCAL        0x04  

#define     DPS_MT_LF_HEAD         0x01  
#define     DPS_MT_LF_CRATE        0x00  
#define     DPS_MT_LS_HEAD         0x02  
#define     DPS_MT_LS_CRATE        0x00  
#define     DPS_MT_HS_REMOTE       0x00  
#define     DPS_MT_HS_LOCAL        0x04  

#define     DPS_D_CAL_LF_HEAD      0x01  
#define     DPS_D_CAL_LF_CRATE     0x00  
#define     DPS_D_CAL_LS_HEAD      0x02  
#define     DPS_D_CAL_LS_CRATE     0x00  
#define     DPS_D_CAL_HS_REMOTE    0x04  
#define     DPS_D_CAL_HS_LOCAL     0x00  

#define     DPS_RPL_GND            0x00
#define     DPS_RPL_HEAD           0x02
#define     DPS_RPL_MAT            0x04
#define     DPS_RPL_NEG            0x01

