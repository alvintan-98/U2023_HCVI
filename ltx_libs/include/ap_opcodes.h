/* ap_opcodes.h     - defines analog pin opcodes   
 */

/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987, LTX Corporation
 *
 *
 *  AP_OPCODES.H -- file to define ap opcodes for the test statement compiler
 *  
 *  Revision History:
 *  
 *      03-09-94    bkd     OBSOLETE'd all funtion opcode refs in this file.
 *                          This entire file is probably obsolete.
 *      17-Nov-88   DAW     Added MATRIX opcodes for synchromaster.
 *      23-Nov-87   DAW     change AP_RET_SET back to AP_SNGL_CHAN
 *      20-Nov-87   DAW     change AP_SNGL_CHAN to AP_RET_SET
 */


/* Measure Options */

#define  AP_M_NULL                  0x001
#define  AP_M_DIFF                  0x002
#define  AP_M_INTO                  0x004
#define  AP_M_LMT                   0x008
#define  AP_M_LCL_LMT               0x010
#define  AP_SNGL_CHAN               0x020
#define  AP_M_LCL                   0x040
#define  AP_M_AVERAGE               0x080
#define  AP_M_LOW_I                 0x100
#define  AP_M_EVENT                 0x200
#define  AP_M_RAW                   0x400
#define  AP_M_FAIL                  0x800

#define  AP_M_OPCODE_MASK           0x3E0

/* Set options */

#define AP_S_FV_MX                  0x01
#define AP_S_FI_MX                  0x02

#define AP_FM_MATCH                 0x10
#define AP_SM_I                     0x08
#define AP_SM_LOW_I                 0x04  
#define AP_SM_MX                    0x02
#define AP_SM_LIM                   0x01

#define AP_SET_OP_MASK              0x1F 

/* Output modes */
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


#ifdef OBSOLETE                                             

/*
** The following mess should not be used by anyone.  These
** function opcodes are out of date and use hardcoded values.
** This header isn't even used by the ap subsystem itself.
** Probably any code using any of the following values should
** include ap_fcttab.h instead.
*/

/*-p-   FUNCTION OFFSETS   */
#define  AP_ILL_FUNCTION             0
#define  AP_EOP                      1
#define  AP_FV                      64
#define  AP_FV_A                    65
#define  AP_FV_MX                   66
#define  AP_MS_I                    67
#define  AP_MS_I_MX                 68
#define  AP_MS_I_LM                 69
#define  AP_MS_I_MX_LM              70
#define  AP_MS_LI                   71
#define  AP_MS_LI_LM                72
#define  AP_MS_LI_MX                73
#define  AP_MS_LI_MX_LM             74
#define  AP_CLIST                   75
#define  AP_C_CLIST                 76
#define  AP_D_CLIST                 77
#define  AP_CSET                    78
#define  AP_SSET                    79
#define  AP_EVENT_WT                80
#define  AP_FI                      81
#define  AP_FI_MX                   82
#define  AP_MS_V                    83
#define  AP_MS_V_MX                 84
#define  AP_MS_V_LM                 85
#define  AP_MS_V_MX_LM              86
#define  AP_VHI                     87
#define  AP_VLO                     88
#define  AP_CLAMPS                  89
#define  AP_VPTN_LST                90
#define  AP_VPTN_SET                91
#define  AP_VIPTN_SET               92
#define  AP_MS_AVG_RAW              93
#define  AP_MK_LST_MS               94
#define  AP_SET_DEBUG               95
#define  AP_MK_HP_MS                96
#define  AP_ST_PN_TYPE              97
#define  AP_XEQ_ON_EVENT            98
#define  AP_CB_OP                   99
#define  AP_CB_CL                  100
#define  AP_CPTN_LST               101
#define  AP_CPTN_SET               102
#define  AP_RCB_SET                103
#define  AP_RCB_LST                104
#define  AP_OUT_CON                105
#define  AP_OUT_DIS                106
#define  AP_MAT_CON                107
#define  AP_MAT_DIS                108
#define  AP_GATE                   109
#define  AP_ST_LADR                110
#define  AP_ST_WADR                111
#define  AP_ST_FADR                112
#define  AP_RD_LADR                113
#define  AP_RD_WADR                114
#define  AP_RD_FADR                115
#define  AP_ST_ST                  116
#define  AP_LD_ST                  117
#define  AP_CH_STAT                118
#define  AP_RD_STATUS              119
#define  AP_BANK_SEL               120
#define  AP_NOM_CAL                121
#define  AP_LOAD_CAL               122
#define  AP_SET_C_LIST             123
#define  AP_SET_V_LIST             124
#define  AP_SET_LCL                125
#define  AP_RD_LCL                 126
/*-p-*/                                  
#define  AP_MM_VBL_SNG             127
#define  AP_MS_VBL_SNG             128
#define  AP_MM_LCL_SNG             129
#define  AP_MS_LCL_SNG             130
#define  AP_MM_VBL_AVG             131
#define  AP_MS_VBL_AVG             132
#define  AP_MM_LCL_AVG             133
#define  AP_MS_LCL_AVG             134
#define  AP_MM_VBL_SNG_LI          135
#define  AP_MS_VBL_SNG_LI          136
#define  AP_MM_LCL_SNG_LI          137
#define  AP_MS_LCL_SNG_LI          138
#define  AP_MM_VBL_AVG_LI          139
#define  AP_MS_VBL_AVG_LI          140
#define  AP_MM_LCL_AVG_LI          141
#define  AP_MS_LCL_AVG_LI          142
                                   
#define  AP_E_MM_VBL_SNG           143
#define  AP_E_MS_VBL_SNG           144
#define  AP_E_MM_LCL_SNG           145
#define  AP_E_MS_LCL_SNG           146
#define  AP_E_MM_VBL_AVG           147
#define  AP_E_MS_VBL_AVG           148
#define  AP_E_MM_LCL_AVG           149
#define  AP_E_MS_LCL_AVG           150
#define  AP_E_MM_VBL_SNG_LI        151
#define  AP_E_MS_VBL_SNG_LI        152
#define  AP_E_MM_LCL_SNG_LI        153
#define  AP_E_MS_LCL_SNG_LI        154
#define  AP_E_MM_VBL_AVG_LI        155
#define  AP_E_MS_VBL_AVG_LI        156
#define  AP_E_MM_LCL_AVG_LI        157
#define  AP_E_MS_LCL_AVG_LI        158
                                   
#define  AP_RCV_MEAS               159
#define  AP_RCV_LI_MEAS            160
                                      
#define  AP_CLR_EVENTS             161
#define  AP_ENB_EVENT              162
#define  AP_DIS_EVENT              163
#define  AP_SEND_EVENT             164
                                      
#define  AP_RD_ALARMS              165                    
#define  AP_MSK_ALARMS             166                    
#define  AP_UNMSK_ALARMS           167                    
#define  AP_UPGRD_ALARMS           168                    
#define  AP_DNGRD_ALARMS           169                    
                                   
#define  AP_MC_I                   170
#define  AP_MC_I_MX                171
#define  AP_MC_I_LM                172
#define  AP_MC_I_MX_LM             173
#define  AP_MC_LI                  174
#define  AP_MC_LI_LM               175
#define  AP_MC_LI_MX               176
#define  AP_MC_LI_MX_LM            177
#define  AP_MC_V                   178
#define  AP_MC_V_MX                179
#define  AP_MC_V_LM                180
#define  AP_MC_V_MX_LM             181
                                      
/*
#define                            182                               
 */
                               
#define  AP_DZ_HEAD                183
#define  AP_DZ_CRATE               184
#define  AP_PK_BANK                185
#define  AP_RD_C_ALARMS            186                    

/* Start of Digital AP Functions */

#define  AP_DD_DPAT                187
#define  AP_RC_DPAT                188
#define  AP_DDHZ_DPAT              189
#define  AP_DDRC_DPAT              190
#define  AP_DDDC_DPAT              191

#define  AP_SET_DPAT               192
#define  AP_LOAD_DPAT              193

#define  AP_CAL_CON                194
#define  AP_CAL_DIS                195
#define  AP_RD_PTYPE               196

#define  AP_OUTPUT_CON             197
#define  AP_OUT_MODE               198
#define  AP_SET_MAT                199
#define  AP_OPEN_MAT               200
#define  AP_CLOSE_MAT              201

#define  AP_FCT_LST_SIZE           196

#endif /* OBSOLETE */
