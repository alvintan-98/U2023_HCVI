#!/usr/bin/python3
from libs.generic.registry import registry

AB_RELAY =           0x004a
ALARM =              0x000a
BOARD_CSR =          0x0009
CA_RELAY =           0x004b
DIFF_RELAY =         0x004c
FO_RELAY =           0x0048
GATEOFF =            0x0053
GATEON =             0x0052
IDENT =              0x0000
IDPROM =             0x0001
ISHARE_EXTERNAL =    0x0051
ISHARE_INTERNAL =    0x0050
MELTDOWN =           0x000f
P20V_POS_RAIL_EN =   0x004d
PAR_ADC_CSR =        0x00b2
PAR_SRATE =          0x00b1
SE_RELAY =           0x0049


CSR =                0x0060
CH1_CSR  =           0x0060
CH2_CSR  =           0x0061
CH3_CSR  =           0x0062
CH4_CSR  =           0x0063
CH5_CSR  =           0x0064
CH6_CSR  =           0x0065
CH7_CSR  =           0x0066
CH8_CSR  =           0x0067

FORCEDAC =           0x0068
CH1_FORCEDAC =       0x0068
CH2_FORCEDAC =       0x0069
CH3_FORCEDAC =       0x006A
CH4_FORCEDAC =       0x006B
CH5_FORCEDAC =       0x006C
CH6_FORCEDAC =       0x006D
CH7_FORCEDAC =       0x006E
CH8_FORCEDAC =       0x006F


COMP =               0x0070
CH1_COMP =           0x0070
CH2_COMP =           0x0071
CH3_COMP =           0x0072
CH4_COMP =           0x0073
CH5_COMP =           0x0074
CH6_COMP =           0x0075
CH7_COMP =           0x0076
CH8_COMP =           0x0077

CLAMPDAC =           0x0080
CLAMPDAC_1_4 =       0x0080
CLAMPDAC_5_8 =       0x0081


PAR_NUM_SAMPLES =    0x0100
PAR_NUM_SAMPLES_1 =  0x0100
PAR_NUM_SAMPLES_2 =  0x0101
PAR_NUM_SAMPLES_3 =  0x0102
PAR_NUM_SAMPLES_4 =  0x0103
PAR_NUM_SAMPLES_5 =  0x0104
PAR_NUM_SAMPLES_6 =  0x0105
PAR_NUM_SAMPLES_7 =  0x0106
PAR_NUM_SAMPLES_8 =  0x0107

PAR_SKIP =           0x0108
PAR_SKIP_1 =         0x0108
PAR_SKIP_2 =         0x0109
PAR_SKIP_3 =         0x010A
PAR_SKIP_4 =         0x010B
PAR_SKIP_5 =         0x010C
PAR_SKIP_6 =         0x010D
PAR_SKIP_7 =         0x010E
PAR_SKIP_8 =         0x010F

PAR_CSR =            0x0110
PAR_CSR_1 =          0x0110
PAR_CSR_2 =          0x0111
PAR_CSR_3 =          0x0112
PAR_CSR_4 =          0x0113
PAR_CSR_5 =          0x0114
PAR_CSR_6 =          0x0115
PAR_CSR_7 =          0x0116
PAR_CSR_8 =          0x0117

PAR_FIFO_SAMPLES =   0x0118
PAR_FIFO_SAMPLES_1 = 0x0118
PAR_FIFO_SAMPLES_2 = 0x0119
PAR_FIFO_SAMPLES_3 = 0x011A
PAR_FIFO_SAMPLES_4 = 0x011B
PAR_FIFO_SAMPLES_5 = 0x011C
PAR_FIFO_SAMPLES_6 = 0x011D
PAR_FIFO_SAMPLES_7 = 0x011E
PAR_FIFO_SAMPLES_8 = 0x011F

PAR_FIFO_MTAG =      0x0120
PAR_FIFO_MTAG_1 =    0x0120
PAR_FIFO_MTAG_2 =    0x0121
PAR_FIFO_MTAG_3 =    0x0122
PAR_FIFO_MTAG_4 =    0x0123
PAR_FIFO_MTAG_5 =    0x0124
PAR_FIFO_MTAG_6 =    0x0125
PAR_FIFO_MTAG_7 =    0x0126
PAR_FIFO_MTAG_8 =    0x0127

PAR_FIFO_RESULT =    0x0128
PAR_FIFO_RESULT_1 =  0x0128
PAR_FIFO_RESULT_2 =  0x0129
PAR_FIFO_RESULT_3 =  0x012A
PAR_FIFO_RESULT_4 =  0x012B
PAR_FIFO_RESULT_5 =  0x012C
PAR_FIFO_RESULT_6 =  0x012D
PAR_FIFO_RESULT_7 =  0x012E
PAR_FIFO_RESULT_8 =  0x012F



#################################################################################
registry['padps1_regs']['AB_RELAY'] =           { 'address': 0x004a, 'size':  8, 'peek':1  }
registry['padps1_regs']['ALARM'] =              { 'address': 0x000a, 'size':  8, 'peek':1  }
registry['padps1_regs']['BOARD_CSR'] =          { 'address': 0x0009, 'size':  8, 'peek':1  }
registry['padps1_regs']['CA_RELAY'] =           { 'address': 0x004b, 'size':  8, 'peek':1  }
registry['padps1_regs']['DIFF_RELAY'] =         { 'address': 0x004c, 'size':  8, 'peek':1  }
registry['padps1_regs']['FO_RELAY'] =           { 'address': 0x0048, 'size':  8, 'peek':1  }
registry['padps1_regs']['GATEOFF'] =            { 'address': 0x0053, 'size':  8, 'peek':1  }
registry['padps1_regs']['GATEON'] =             { 'address': 0x0052, 'size':  8, 'peek':1  }
registry['padps1_regs']['IDENT'] =              { 'address': 0x0000, 'size':  8, 'peek':1  }
registry['padps1_regs']['IDPROM'] =             { 'address': 0x0001, 'size':  8, 'peek':1  }
registry['padps1_regs']['ISHARE_EXTERNAL'] =    { 'address': 0x0051, 'size':  8, 'peek':1  }
registry['padps1_regs']['ISHARE_INTERNAL'] =    { 'address': 0x0050, 'size':  8, 'peek':1  }
registry['padps1_regs']['MELTDOWN'] =           { 'address': 0x000f, 'size':  8, 'peek':1  }
registry['padps1_regs']['P20V_POS_RAIL_EN'] =   { 'address': 0x004d, 'size':  8, 'peek':1  }
registry['padps1_regs']['PAR_ADC_CSR'] =        { 'address': 0x00b2, 'size':  8, 'peek':1  }
registry['padps1_regs']['PAR_SRATE'] =          { 'address': 0x00b1, 'size':  8, 'peek':1  }
registry['padps1_regs']['SE_RELAY'] =           { 'address': 0x0049, 'size':  8, 'peek':1  }


registry['padps1_regs']['CSR'] =                { 'address': 0x0060, 'size':  1, 'peek':1  }
registry['padps1_regs']['CH1_CSR'] =            { 'address': 0x0060, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH2_CSR'] =            { 'address': 0x0061, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH3_CSR'] =            { 'address': 0x0062, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH4_CSR'] =            { 'address': 0x0063, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH5_CSR'] =            { 'address': 0x0064, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH6_CSR'] =            { 'address': 0x0065, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH7_CSR'] =            { 'address': 0x0066, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH8_CSR'] =            { 'address': 0x0067, 'size':  8, 'peek':0  }

registry['padps1_regs']['FORCEDAC'] =           { 'address': 0x0068, 'size':  1, 'peek':1  }
registry['padps1_regs']['CH1_FORCEDAC'] =       { 'address': 0x0068, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH2_FORCEDAC'] =       { 'address': 0x0069, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH3_FORCEDAC'] =       { 'address': 0x006A, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH4_FORCEDAC'] =       { 'address': 0x006B, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH5_FORCEDAC'] =       { 'address': 0x006C, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH6_FORCEDAC'] =       { 'address': 0x006D, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH7_FORCEDAC'] =       { 'address': 0x006E, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH8_FORCEDAC'] =       { 'address': 0x006F, 'size':  8, 'peek':0  }


registry['padps1_regs']['COMP'] =               { 'address': 0x0070, 'size':  1, 'peek':1  }
registry['padps1_regs']['CH1_COMP'] =           { 'address': 0x0070, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH2_COMP'] =           { 'address': 0x0071, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH3_COMP'] =           { 'address': 0x0072, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH4_COMP'] =           { 'address': 0x0073, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH5_COMP'] =           { 'address': 0x0074, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH6_COMP'] =           { 'address': 0x0075, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH7_COMP'] =           { 'address': 0x0076, 'size':  8, 'peek':0  }
registry['padps1_regs']['CH8_COMP'] =           { 'address': 0x0077, 'size':  8, 'peek':0  }

registry['padps1_regs']['CLAMPDAC'] =           { 'address': 0x0080, 'size':  4, 'peek':1  }
registry['padps1_regs']['CLAMPDAC_1_4'] =       { 'address': 0x0080, 'size':  8, 'peek':0  }
registry['padps1_regs']['CLAMPDAC_5_8'] =       { 'address': 0x0081, 'size':  8, 'peek':0  }


registry['padps1_regs']['PAR_NUM_SAMPLES'] =    { 'address': 0x0100, 'size':  1, 'peek':1  }
registry['padps1_regs']['PAR_NUM_SAMPLES_1'] =  { 'address': 0x0100, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_NUM_SAMPLES_2'] =  { 'address': 0x0101, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_NUM_SAMPLES_3'] =  { 'address': 0x0102, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_NUM_SAMPLES_4'] =  { 'address': 0x0103, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_NUM_SAMPLES_5'] =  { 'address': 0x0104, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_NUM_SAMPLES_6'] =  { 'address': 0x0105, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_NUM_SAMPLES_7'] =  { 'address': 0x0106, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_NUM_SAMPLES_8'] =  { 'address': 0x0107, 'size':  8, 'peek':0  }


registry['padps1_regs']['PAR_SKIP'] =           { 'address': 0x0108, 'size':  1, 'peek':1  }
registry['padps1_regs']['PAR_SKIP_1'] =         { 'address': 0x0108, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_SKIP_2'] =         { 'address': 0x0109, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_SKIP_3'] =         { 'address': 0x010A, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_SKIP_4'] =         { 'address': 0x010B, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_SKIP_5'] =         { 'address': 0x010C, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_SKIP_6'] =         { 'address': 0x010D, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_SKIP_7'] =         { 'address': 0x010E, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_SKIP_8'] =         { 'address': 0x010F, 'size':  8, 'peek':0  }



registry['padps1_regs']['PAR_CSR'] =            { 'address': 0x0110, 'size':  1, 'peek':1  }
registry['padps1_regs']['PAR_CSR_1'] =          { 'address': 0x0110, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_CSR_2'] =          { 'address': 0x0111, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_CSR_3'] =          { 'address': 0x0112, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_CSR_4'] =          { 'address': 0x0113, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_CSR_5'] =          { 'address': 0x0114, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_CSR_6'] =          { 'address': 0x0115, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_CSR_7'] =          { 'address': 0x0116, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_CSR_8'] =          { 'address': 0x0117, 'size':  8, 'peek':0  }

registry['padps1_regs']['PAR_FIFO_SAMPLES'] =   { 'address': 0x0118, 'size':  1, 'peek':1  }
registry['padps1_regs']['PAR_FIFO_SAMPLES_1'] = { 'address': 0x0118, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_SAMPLES_2'] = { 'address': 0x0119, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_SAMPLES_3'] = { 'address': 0x011A, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_SAMPLES_4'] = { 'address': 0x011B, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_SAMPLES_5'] = { 'address': 0x011C, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_SAMPLES_6'] = { 'address': 0x011D, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_SAMPLES_7'] = { 'address': 0x011E, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_SAMPLES_8'] = { 'address': 0x011F, 'size':  8, 'peek':0  }

registry['padps1_regs']['PAR_FIFO_MTAG'] =      { 'address': 0x0120, 'size':  1, 'peek':1  }
registry['padps1_regs']['PAR_FIFO_MTAG_1'] =    { 'address': 0x0120, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_MTAG_2'] =    { 'address': 0x0121, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_MTAG_3'] =    { 'address': 0x0122, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_MTAG_4'] =    { 'address': 0x0123, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_MTAG_5'] =    { 'address': 0x0124, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_MTAG_6'] =    { 'address': 0x0125, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_MTAG_7'] =    { 'address': 0x0126, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_MTAG_8'] =    { 'address': 0x0127, 'size':  8, 'peek':0  }

registry['padps1_regs']['PAR_FIFO_RESULT'] =    { 'address': 0x0128, 'size':  1, 'peek':1  }
registry['padps1_regs']['PAR_FIFO_RESULT_1'] =  { 'address': 0x0128, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_RESULT_2'] =  { 'address': 0x0129, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_RESULT_3'] =  { 'address': 0x012A, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_RESULT_4'] =  { 'address': 0x012B, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_RESULT_5'] =  { 'address': 0x012C, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_RESULT_6'] =  { 'address': 0x012D, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_RESULT_7'] =  { 'address': 0x012E, 'size':  8, 'peek':0  }
registry['padps1_regs']['PAR_FIFO_RESULT_8'] =  { 'address': 0x012F, 'size':  8, 'peek':0  }
