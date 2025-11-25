/*
 *
 *  cspi_opcodes.h
 *
 *  This source file is the property of LTX Corporation.
 *
 *          Copyright 1993 LTX Corporation
 *
 *  Revision History:
 *
 *  06/13/94    rjn     Created
 */

#ifndef CSPI_OPCODES_PH
#define CSPI_OPCODES_PH

#define V1_SHIFT    4
#define V2_SHIFT    8
#define V3_SHIFT    12

#define TWO_BYTE    0
#define FOUR_BYTE   0x4
#define EIGHT_BYTE  0x8

#define OFFBOARD	0x2
#define V1_OFFBOARD	(OFFBOARD << V1_SHIFT)
#define V2_OFFBOARD	(OFFBOARD << V2_SHIFT)
#define V3_OFFBOARD	(OFFBOARD << V3_SHIFT)

#define V1_MASK 0x000000f0L
#define V2_MASK 0x00000f00L
#define V3_MASK 0x0000f000L

#define STRIDE_MASK	0x8                       

#define V1_INHIBIT_FLAG 0x10000
#define V2_INHIBIT_FLAG 0x20000
#define V3_INHIBIT_FLAG 0x40000

#define CSPI_F_ABS  8
#define CSPI_F_ADD  10
#define CSPI_D_ADD  11
#define CSPI_F_DIV  12
#define CSPI_F_DOT  14
#define CSPI_D_DOT  15
#define CSPI_F_EXPE 16
#define CSPI_F_LOGD 18
#define CSPI_F_LOGE 20
#define CSPI_F_MUL  22
#define CSPI_D_MUL  23
#define CSPI_F_NEG  24
#define CSPI_D_NEG  25
#define CSPI_F_SADD 26
#define CSPI_D_SADD 27
#define CSPI_F_SMUL 28
#define CSPI_D_SMUL 29
#define CSPI_F_SQR  30
#define CSPI_D_SQR  31
#define CSPI_F_SQRT 32
#define CSPI_F_SUB  34
#define CSPI_D_SUB  35
#define CSPI_F_SUM  36
#define CSPI_D_SUM  37
#define CSPI_F_XPWY 38
#define CSPI_F_ATN  40
#define CSPI_F_TAN  41
#define CSPI_F_COS  42
#define CSPI_F_SIN  43
#define CSPI_F_MOV  44
#define CSPI_D_MOV  45
#define CSPI_F_PICK 46
#define CSPI_D_PICK 47
#define CSPI_F_SET  48
#define CSPI_D_SET  49
#define CSPI_F_MGSQ 50
#define CSPI_F_BND  52
#define CSPI_F_IBND 53
#define CSPI_F_CLIP 54
#define CSPI_F_MAX  56
#define CSPI_F_MIN  57
#define CSPI_F_SMAX 58
#define CSPI_F_SMIN 59
#define CSPI_F_MAXI 60
#define CSPI_F_MAXV 61
#define CSPI_F_MINI 62
#define CSPI_F_MINV 63
#define CSPI_F_MNMI 64
#define CSPI_F_MNMV 65
#define CSPI_F_MXMI 66
#define CSPI_F_MXMV 67

#define CSPI_SFFT   68
#define CSPI_SIFT   69

#define CSPI_F_CONV 70
#define CSPI_D_CONV 71
#define CSPI_F_CORR 72
#define CSPI_D_CORR 73

#define CSPI_S_I2SP 74
#define CSPI_L_I2SP 75
#define CSPI_S_FR_F 76
#define CSPI_L_F_FR 77
                      
#define CSPI_F_SHT  79
#define CSPI_F_LONG 81
#define CSPI_DBL_F  82
#define CSPI_F_DBL  83

#define CSPI_C_FFT  92
#define CSPI_C_IFFT 93

#define CSPI_F_ACODE    108
#define CSPI_F_ADEC     109
#define CSPI_F_MUCODE   110
#define CSPI_F_MUDEC    111


#define CSPI_F_VGEN     122
#define CSPI_F_GCOSF    123
#define CSPI_F_VRAMP    124
#define CSPI_F_VSWAP    125
#define CSPI_F_VRVRS    126
#define CSPI_F_VRECIP   127
#define CSPI_F_SVDIV    128
#define CSPI_F_VAINT    129
#define CSPI_F_VANINT   130
#define CSPI_F_VASIN    131
#define CSPI_F_VATAN2   132
#define CSPI_F_LVGT     133
#define CSPI_F_LVGE     134
#define CSPI_F_LVEQ     135
#define CSPI_F_CVMUL    136
#define CSPI_F_CVDIV    137
#define CSPI_F_RECT     138
#define CSPI_I_VINEG    139
#define CSPI_I_VIADD    140
#define CSPI_I_VISUB    141
#define CSPI_I_VIMUL    142
#define CSPI_I_VILS     143
#define CSPI_I_VIRS     144
#define CSPI_I_VIARS    145
#define CSPI_I_VIOR     146
#define CSPI_I_VIAND    147
#define CSPI_I_VIXOR    148
#define CSPI_F_MXMUL    149
#define CSPI_F_VSIMPS   150
#define CSPI_F_VTRAPZ   151
#define CSPI_F_RFFT3F   152
#define CSPI_F_RFFT3I   153
#define CSPI_F_GCT3T    154
#define CSPI_F_VPOLY    155
#define CSPI_F_VRAND    156
#define CSPI_F_HIST     157
#define CSPI_F_VINDEX   158
#define CSPI_F_VGATHR   159
#define CSPI_F_VSCATR   160
#define CSPI_F_VTABI    161
#define CSPI_F_SHPHU    162
#define CSPI_F_SHPHUF   163
#define CSPI_F_ENVEL    164
#define CSPI_F_VCMPRS   165
#define CSPI_F_VPMERG   166
#define CSPI_F_VSCATRA  167

#endif /* CSPI_OPCODES_PH */

