/*
 *               ap_ap_const.h
 *
 *       defines analog pin opcodes 
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987, LTX Corporation
 *
 *
 *  AP_AP_CONST.H -- file to define ap opcodes for the test statement compiler
 *  
 *  Revision:
 *             11/09/88  pbr   Created from the file ap_opcodes.h.
 */


/* Measure Options */

#define  AP_M_NULL                   0x001
#define  AP_M_DIFF                   0x002
#define  AP_M_INTO                   0x004
#define  AP_M_LMT                    0x008
#define  AP_M_LCL_LMT                0x010
#define  AP_SNGL_CHAN                0x020
#define  AP_M_LCL                    0x040
#define  AP_M_AVERAGE                0x080
#define  AP_M_LOW_I                  0x100
#define  AP_M_EVENT                  0x200
#define  AP_M_RAW                    0x400
#define  AP_M_FAIL                   0x800

#define  AP_M_OPCODE_MASK            0x3E0

/* Set options */

#define AP_S_FV_MX                   0x01
#define AP_S_FI_MX                   0x02

#define AP_FM_MATCH                  0x10
#define AP_SM_I                      0x08
#define AP_SM_LOW_I                  0x04  
#define AP_SM_MX                     0x02
#define AP_SM_LIM                    0x01

#define AP_SET_OP_MASK               0x1F

/* Output modes */

/*                                            Soon to be Deleted. */
#define AP_LOCAL_SENSE              BIT0
#define AP_REMOTE_SENSE             BIT1
#define AP_NO_GUARD                 BIT2


#define AP_LOCAL                    BIT0
#define AP_REMOTE                   BIT1
#define AP_GUARD                    BIT2
#define AP_NUM_OUT_MODES             3

#define AP_ALTERNATE                BIT3

/* Matrix options */

#define AP_L1S                      BIT0
#define AP_L1F                      BIT1
#define AP_L2S                      BIT2
#define AP_L2F                      BIT3 

#define AP_L1_MASK                  (BIT0 | BIT1)
#define AP_L2_MASK                  (BIT2 | BIT3)

#define AP_NUM_MAT_OPTS              4 

/*  Calibration Relays  */

#define AP_CAL                      BIT0
#define AP_CAL_10M                  BIT1
#define AP_CAL_MASK                 (BIT0 | BIT1)
                                                  
/* Explicit relays  */

#define AP_EXPLICIT_OUTPUT          BIT0
#define AP_EXPLICIT_SENSE           BIT1
#define AP_EXPLICIT_GUARD           BIT2
#define AP_EXPLICIT_LOCAL           BIT3 

/*    Permanent Alarm ID's      */

#define AP_MR_ALARM_ID             0
#define AP_MRC_ALARM_ID            1
#define AP_FR_ALARM_ID             2
#define AP_FV_ALARM_ID             3
#define AP_CLMP_ALARM_ID           4
#define AP_VHI_ALARM_ID            5
#define AP_VLO_ALARM_ID            6
#define AP_LIM_ALARM_ID            7
#define AP_MTX_ALARM_ID            8
#define AP_SNS_ALARM_ID            9
#define AP_GRD_ALARM_ID           10

#define AP_PERM_ALARM_MASK        0xFF
#define AP_NO_PERM_ALARMS           11
#define AP_PERM_STS_OFFSET        0x30

/*    Temporary Alarm Data ID's      */

#define AP_MV_ALARM_ID            0x00
#define AP_DUP_C_ALARM_ID         0x01
#define AP_CMP_ALARM_ID           0x02
#define AP_CB_ALARM_ID            0x03

#define AP_NO_TEMP_ALARMS         4
#define AP_TEMP_ALARM_MASK        0x0F
#define AP_TEMP_STS_OFFSET        0x20

/* Values to control amp's gain */

#define AP_G_AUTO              0x0
#define AP_G_1                 0x1
#define AP_G_256               0x9
                            
