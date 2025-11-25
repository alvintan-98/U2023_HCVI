#!/usr/bin/python3
import os, sys, re
from array import *
from ..generic.registry import registry, Registry
from ..generic.dataload import *
from ..generic.utils import ltoa
from ..generic import common
from ..generic import regaddr
from  .tbus import *
from .peek import peek
from .poke import poke
from .regfile import *
from . import constants
from .plotters import *
from time import sleep
from bigfloat import *
import math
from .common import WdspCommon
from ..recipes.dig_reset import do, sync 
from ..recipes.hmc_reset import *

#TODO: clock module from .clk import ClkControl

from .dumperutil import findpath, uniqueslots

from decimal import Decimal, ROUND_HALF_UP

import timeit
import time
import numpy as np
from matplotlib.ticker import EngFormatter

from . import dumpers

from . import customdigregs

def is_dmdx():
    archType = TesterBus.tbus.getS("CAP.InstrGeneric.Configurator.Name")
    phxSys = 0
    if (archType == "PHX"):
        phxSys = 1
    return phxSys

def ftw_to_freq(ftw, converterRate):
    maxval = (1 << 48)
    freq = float((ftw * converterRate)/maxval)
    #print("calculated freq = %s ftw = %s"%(freq, hex(ftw))))
    return freq

def freq_to_ftw(freq, converterRate):
    if converterRate > 0:
        ftwMultiplier = int(1 << 48)
        ftw = int(round(((float(freq) / float(converterRate))) * ftwMultiplier))
        ftw = ftw % int(ftwMultiplier) # convert to 48 bits
        #print ("freq / adcclk = ", float(freq) / float(converterRate), " ftw = ", ftw, "hex ftw = ", hex(ftw))       
        return ftw
    print ("****ERROR******: Converter rate %s is invalid!" % (converterRate))
    return int(0)

def convert_to_mhz(freqInHz):
    return freqInHz * (10**-6)

def convert_to_hz(freqInMHz):
    return freqInMHz * (10**6)

def getMemType(memVal):
    if (memVal == 0):
        return "MRrd"
    if (memVal == 1):
        return "MRwr"
    return "Unkn"

_TAB_ = " "*4

class WdspDIG:
    _SLEEP_TIME_ = 0.0001 # 0.1ms
    _CHANNELS_ = ("1", "2")
    _SINE_ = 'sine'
    _COMPLEX_ = 'complex'
    _regSailboat = None
    _BUSY_SLEEP_ = 0.01 # 10ms
    _MAX_SAMPLES_ = 0x80000000 # 2 Gig (2,147,483,648)
    _MAX_PATGEN_ = 0x2000  # 8K
    _MIN_AVERAGE_COUNT_ = 1
    _MAX_AVERAGE_COUNT_ = 65535
    _MIN_LOOP_COUNT_ = 1
    _MAX_LOOP_COUNT_ = 65535

    _DDCs_ = (0, 1, 2, 3)
    _DDC_ADRS_ = { 0 : (0x310, 0x311, 0x0327)
                  ,1 : (0x330, 0x331, 0x0347)
                  ,2 : (0x350, 0x351, 0x0367)
                  ,3 : (0x370, 0x371, 0x0387)
                 }
    _DDC_GAIN_SELECT_OFFSET_ = 0x06
    _DDC_CTRL_WIDTH_ =  0x7 # 3 bits wide for bits [4:6]
    _DDC_CTRL_MODE_OFFSET_ = 0x4

    _DDC_TEST_MODE_SELECTION_WIDTH_ = 0xf

    _DDC_DECIMATION_WIDTH_ = 0x7
    _DDC_DECIMATION_CHECK_SECOND_REGISTER_ = _DDC_DECIMATION_WIDTH_
    _DDC_DECIMATION_WIDTH_SECOND_REGISTER_ = 0xf
    _DDC_DECIMATION_OFFSET_SECOND_REGISTER_ = 4
    _DDC_DECIMATION_COMPLEX_REAL_ENABLE_ = 0x8 #bit 4

    #        complex to real :                  enabled, disabled
    _DDC_DECIMATION_FIRST_REG_VALUES_ = { 0x0 : ( 2,  4)
                                         ,0x1 : ( 4,  8)
                                         ,0x2 : ( 8, 16)
                                         ,0x3 : ( 1,  2)
                                         ,0x4 : ( 3,  6)
                                         ,0x5 : ( 6, 12)
                                         ,0x6 : (12, 24)
                                        }
    #Only cover complex to real disabled. If enabled just multiply by 2
    _DDC_DECIMATION_FIRST_REG_RATIOS_ = {v[1]: k for k, v in list(_DDC_DECIMATION_FIRST_REG_VALUES_.items())}

    _DDC_DECIMATION_SECOND_REG_VALUES_ = { 0x0 : (24, 48)
                                          ,0x2 : ( 5, 10)
                                          ,0x3 : (10, 20)
                                          ,0x4 : (20, 40)
                                          ,0x7 : ( 3,  3)
                                          ,0x8 : (15, 15)
                                          ,0x9 : (30, 30)
                                         }
    #Only cover complex to real disabled. If enabled will require more work than first reg values
    _DDC_DECIMATION_SECOND_REG_RATIOS_ = {v[1]: k for k, v in list(_DDC_DECIMATION_SECOND_REG_VALUES_.items())}

    _DDC_FILTER_MODE_WIDTH_ = 0x7
    _DDC_FILTER_MODE_NAMES_ = { 0x0: 'bypassed'
                               ,0x1: 'single 24-tap'
                               ,0x2: 'single 48-tap'
                               ,0x4: 'two series 24-tap'
                               ,0x5: '24-tap full complex'
                               ,0x6: '48-tap half complex'
                               ,0x7: 'I or Q 96-tap'
                              }

    _DDC_CHAN_SELECT_WIDTH_ = 0x03
    _DDC_CHAN_1_SELECT_ = 0x01
    _DDC_CHAN_2_SELECT_ = 0x02

    _DDC_OVERANGE_WIDTH_ = 0x0f
    _DDC_OVERRANGE_PER_WIDTH_ = 0x03
    _DDC_OVERRANGE_I_ = 0x01
    _DDC_OVERRANGE_I_STR_ = 'I'
    _DDC_OVERRANGE_Q_ = 0x02
    _DDC_OVERRANGE_Q_STR_ = 'Q'
    _DDC_OVERRANGE_NONE_STR_ = 'None'
    _DDC_6DB_GAIN_CONTROL = 0x40
        
    _P_FILT_GAIN_ = { 0x0:    0
                     ,0x1:    6
                     ,0x2:   12
                     ,0x6:  -12
                     ,0x7:   -6
                    }
    _P_FILT_X_GAIN_WIDTH_ = 0x7
    _P_FILT_Y_GAIN_WIDTH_ = 0x70
    _P_FILT_GAINS_ = ('x', 'y')
    _P_FILT_X_OFFSET_ = 0x0
    _P_FILT_Y_OFFSET_ = 0x4

    _FIR_COEFFECIENT_HEADERS_BY_CODE_ = { 0x0: None
                                         ,0x1: ( ('Path A', 'Path B')
                                                ,(      '',       '')
                                                ,(    'XI',     'XQ')
                                               )
                                         ,0x2: ( ('Path A', 'Path B')
                                                ,(      '',       '')
                                                ,(   'XYI',    'XYQ')
                                               )
                                         ,0x4: ( (  'Path A',   'Path B')
                                                ,('filter 1', 'filter 2', 'filter 1', 'filter 2')
                                                ,('XI', 'YI', 'XQ', 'YQ')
                                               )
                                         ,0x5: ( (  'Path A',   'Path B')
                                                ,('filter 1', 'filter 2', 'filter 1', 'filter 2')
                                                ,('XI', 'YI', 'XQ', 'YQ')
                                               )
                                         ,0x6: ( ('Path A', 'Path B')
                                                ,(      '',       '')
                                                ,(   'XYI',    'XYQ')
                                               )
                                         ,0x7: ( ( 'Path A', 'Path B')
                                                ,(       '',       '')
                                                ,('XYI, XYQ'         )
                                               )
                                        }
    _FIR_CODE_BYPASS_ = 0x0
    _FIR_CODE_1_ =      0x1
    _FIR_CODE_2_ =      0x2
    _FIR_CODE_4_ =      0x4
    _FIR_CODE_5_ =      0x5
    _FIR_CODE_6_ =      0x6
    _FIR_CODE_7_ =      0x7
    _FIR_NUM_OF_COEFFS_ = { 0x0 : ( 0, None)
                           ,0x1 : (24, None) #lower 8 on % 0, upper 8 on % 1 through 0x0e2f
                           ,0x2 : (48, None) #lower 8 on % 0, upper 8 on % 1 through 0x0f2f
                           ,0x4 : (24, None) #lower 8 on % 0, upper 8 on % 1 (x through 0x0e2f, y from 0x0f00 to 0x0f2f)
                           ,0x5 : (24, None)
                           ,0x6 : (48,   48)
                           ,0x7 : (96, None)
                          }
    _FIR_ADRS_ = list(range(0x0e00, 0x0e30)) + list(range(0x0f00, 0x0f30))
    _FIR_ADDRS_ = (list(range(0x0e00, 0x0e30)), list(range(0x0f00, 0x0f30)))
    _COEFF_WIDTH_ = 0xff
    _COEFF_C2_WIDTH_ = 0xff
    _COEFF_2_OFFSET_ = 8
    _FIR_FILT_X_COEFF_FIRST_ = 0xe00
    _FIR_FILT_X_COEFF_LAST_  = 0xe2f
    _FIR_FILT_Y_COEFF_FIRST_ = 0xf00
    _FIR_FILT_Y_COEFF_LAST_  = 0xf2f
    _FIR_COEF_ADDRS_   = {  0 : ( 0x0e00,   0xe01 )
                        ,   1 : ( 0x0e02,   0xe03 )
                        ,   2 : ( 0x0e04,   0xe05 )
                        ,   3 : ( 0x0e06,   0xe07 )
                        ,   4 : ( 0x0e08,   0xe09 )
                        ,   5 : ( 0x0e0a,   0xe0b )
                        ,   6 : ( 0x0e0c,   0xe0d )
                        ,   7 : ( 0x0e0e,   0xe0f )
                        ,   8 : ( 0x0e10,   0xe11 )
                        ,   9 : ( 0x0e12,   0xe13 )
                        ,  10 : ( 0x0e14,   0xe15 )
                        ,  11 : ( 0x0e16,   0xe17 )
                        ,  12 : ( 0x0e18,   0xe19 )
                        ,  13 : ( 0x0e1a,   0xe1b )
                        ,  14 : ( 0x0e1c,   0xe1d )
                        ,  15 : ( 0x0e1e,   0xe1f )
                        ,  16 : ( 0x0e20,   0xe21 )
                        ,  17 : ( 0x0e22,   0xe23 )
                        ,  18 : ( 0x0e24,   0xe25 )
                        ,  19 : ( 0x0e26,   0xe27 )
                        ,  20 : ( 0x0e28,   0xe29 )
                        ,  21 : ( 0x0e2a,   0xe2b )
                        ,  22 : ( 0x0e2c,   0xe2d )
                        ,  23 : ( 0x0e2e,   0xe2f )
                        ,  24 : ( 0x0f00,   0xf01 )
                        ,  25 : ( 0x0f02,   0xf03 )
                        ,  26 : ( 0x0f04,   0xf05 )
                        ,  27 : ( 0x0f06,   0xf07 )
                        ,  28 : ( 0x0f08,   0xf09 )
                        ,  29 : ( 0x0f0a,   0xf0b )
                        ,  30 : ( 0x0f0c,   0xf0d )
                        ,  31 : ( 0x0f0e,   0xf0f )
                        ,  32 : ( 0x0f10,   0xf11 )
                        ,  33 : ( 0x0f12,   0xf13 )
                        ,  34 : ( 0x0f14,   0xf15 )
                        ,  35 : ( 0x0f16,   0xf17 )
                        ,  36 : ( 0x0f18,   0xf19 )
                        ,  37 : ( 0x0f1a,   0xf1b )
                        ,  38 : ( 0x0f1c,   0xf1d )
                        ,  39 : ( 0x0f1e,   0xf1f )
                        ,  40 : ( 0x0f20,   0xf21 )
                        ,  41 : ( 0x0f22,   0xf23 )
                        ,  42 : ( 0x0f24,   0xf25 )
                        ,  43 : ( 0x0f26,   0xf27 )
                        ,  44 : ( 0x0f28,   0xf29 )
                        ,  45 : ( 0x0f2a,   0xf2b )
                        ,  46 : ( 0x0f2c,   0xf2d )
                        ,  47 : ( 0x0f2e,   0xf2f )
                        }


    _IF_DDC_MODE_ =     'IF Mode'
    _IF_DDC_MODE_VAL_ = 0x00
    _SHORT_IF_DDC_MODE_ = 'if'
    _BB_DDC_MODE_ =     'baseband'
    _BB_DDC_MODE_VAL_ = 0x01
    _SHORT_BB_DDC_MODE_ = 'bb'
    _FS4_DDC_MODE_ =    'fs4 mode'
    _FS4_DDC_MODE_VAL_ = 0x02
    _SHORT_FS4_DDC_MODE_ = 'fs4'
    _TEST_DDC_MODE_ =   'test mode'
    _TEST_DDC_MODE_VAL_ = 0x03
    _SHORT_TEST_DDC_MODE_ = 'test'
    _UNUSED_DDC_MODE_ = 'unused'

    _DDC_MODES_ = { _IF_DDC_MODE_VAL_   : (  _IF_DDC_MODE_, _SHORT_IF_DDC_MODE_   )
                   ,_BB_DDC_MODE_VAL_   : (  _BB_DDC_MODE_, _SHORT_BB_DDC_MODE_   )
                   ,_FS4_DDC_MODE_VAL_  : ( _FS4_DDC_MODE_, _SHORT_FS4_DDC_MODE_  )
                   ,_TEST_DDC_MODE_VAL_ : ( _TEST_DDC_MODE_, _SHORT_TEST_DDC_MODE_)
                  }
    _DDC_MODE_OFFSET_ = 0x04
    _DDC_MODE_WIDTH_  = 0x30

    _DDC_TEST_MODE_START_ = 0x10
    _DDC_INPUT_ = { 0x00                         :     'adcA'
                   ,0x01                         :     'adcB'
                   ,0x00 + _DDC_TEST_MODE_START_ : 'disabled'
                   ,0x01 + _DDC_TEST_MODE_START_ :        '0'
                   ,0x02 + _DDC_TEST_MODE_START_ :      '+FS'
                   ,0x03 + _DDC_TEST_MODE_START_ :      '-FS'
                   ,0x04 + _DDC_TEST_MODE_START_ :  'chk brd'
                   ,0x05 + _DDC_TEST_MODE_START_ :   'prbs23'
                   ,0x06 + _DDC_TEST_MODE_START_ :    'prbs9'
                   ,0x07 + _DDC_TEST_MODE_START_ :  '1/0word'
                   ,0x08 + _DDC_TEST_MODE_START_ :     'user'
                   ,0x0F + _DDC_TEST_MODE_START_ :     'ramp'
                  }

    _DDC_FTW_ADRS_ = (0x0316, 0x0336, 0x0356, 0x0376)
    _DDC_FTW_NUM_ADRS_ = 6
    _NO_NCO_ = 'off'

    _DDC_CONTROL_REG_TYPE_OFFSET_ = 0x07

    _DDC_CHIP_MODE_WIDTH_ = 0x3f
    _DDC_APPLICATION_MODE_WIDTH_ = 0xf
    _DDC_CHIP_MODE_FULL_BW_  = 0x0
    _DDC_CHIP_MODE_FULL_BW_STR_ = 'full BW'
    _DDC_CHIP_MODE_Q_IGNORE_ = 0x1
    _DDC_MODE_Q_IGNORE_STR_ = 'I only'
    _DDC_MODE_COMPLEX_STR_ = 'complex'
    _DDC_CHIP_MODE_Q_IGNORE_OFFSET_ = 0x5
    _DDC_CHIP_MODE_COMPLEX_ = 0x0
    _DDC_CHIP_ONE_DDC_  = 0x1
    _DDC_CHIP_TWO_DDC_  = 0x2
    _DDC_CHIP_FOUR_DDC_ = 0x3
    _DDC_NUM_CONVERTERS_ = { _DDC_CHIP_MODE_FULL_BW_ : 1
                            ,_DDC_CHIP_ONE_DDC_      : 1
                            ,_DDC_CHIP_TWO_DDC_      : 2
                            ,_DDC_CHIP_FOUR_DDC_     : 4
                           }
    _DDC_NUM_CONVERTERS_TO_VAL_ = {v : k for k, v in list(_DDC_NUM_CONVERTERS_.items())}

    _DECIMATION_GROUPS_QPLL1_ = { 1  : 1
                                 ,2  : 2
                                 ,3  : 3
                                 ,4  : 2
                                 ,6  : 3
                                 ,8  : 2
                                 ,10 : 10
                                 ,12 : 3
                                 ,16 : 2
                                }
    _DECIMATION_GROUPS_QPLL0_ = { 1  : 1
                                 ,2  : 2
                                 ,3  : 3
                                 ,4  : 4
                                 ,6  : 3
                                 ,8  : 4
                                 ,10 : 10
                                 ,12 : 3
                                 ,16 : 4
                                }

    _CHIP_DECIMATION_WIDTH_  = 0xf
    _CHIP_DECIMATION_RATIOS_ = { 0x00 : 1 #pg 103
                                ,0x01 : 2
                                ,0x08 : 3
                                ,0x02 : 4
                                ,0x05 : 5
                                ,0x09 : 6
                                ,0x03 : 8
                                ,0x06 : 10
                                ,0x0a : 12
                                ,0x07 : 15
                                ,0x04 : 16
                                ,0x0d : 20
                                ,0x0b : 24
                                ,0x0e : 30
                                ,0x0f : 40
                                ,0x0c : 48
                               }
    _CHIP_DECIMATION_RATIOS_TO_VALS_ = {v: k for k, v in list(_CHIP_DECIMATION_RATIOS_.items())}
    _DDC_TEST_I_ENABLE_ = 0x03
    _DDS_MIN_ = 1.8e9
    _DDS_1960M_ = 1.96e9
    _DDS_2000M_ = 2.0e9
    _DDS_2046M_ = 2.046875e9
    _DDS_2400M_ = 2.4e9
    _DDS_2456M_ = 2.45625e9
    _DDS_2500M_ = 2.5e9
    _DDS_MAX_ = 2.7e9
    _MAX_FTW_ = 1 << 48
    _CLK1074_ = 1 << 30
    _DIG_DIVISOR_ = 16
    _DIG_FACTOR_ = _MAX_FTW_/float(_CLK1074_ * _DIG_DIVISOR_)

    _UNUSED_DECIMATION_ = 9999
    _QPLL0_ = 0x3
    _QPLL1_ = 0x2
    _CPLL_  = 0x0
    _RDS_D1_QB_R_   = 0
    _RDS_D2_QB_R_   = 1
    _RDS_D2_QB_C    = 2
    _RDS_D3_QB_R_   = 3
    _RDS_D3_QB_C    = 4
    _RDS_D4_Q0_R_   = 5
    _RDS_D4_Q0_C    = 6
    _RDS_D4_Q1_RC_  = 7
    _RDS_D6_QB_RC_  = 8
    _RDS_D8_Q0_RC_  = 9
    _RDS_D8_Q1_RC_  = 10
    _RDS_D10_QB_RC_ = 11
    _RDS_D12_QB_RC_ = 12
    _RDS_D16_Q0_RC_ = 13
    _RDS_D16_Q1_RC_ = 14

    _N_PRIME_ = 16
    _TABLE_blk1Dec_ = 0
    _TABLE_blk2Dec_ = 1
    _TABLE_totalDec_ = 2
    _TABLE_minSampleRate_ = 3
    _TABLE_maxSampleRate_ = 4
    _TABLE_QPLLSelect_ = 5
    _TABLE_PLLM_ = 6
    _TABLE_PLLN_ = 7
    _TABLE_PLLD_ = 8
    _TABLE_L_ = 9
    _TABLE_M_ = 10
    _TABLE_F_ = 11
    _TABLE_S_ = 12
    _TABLE_RDSelect = 13

#      blk1Dec, blk2Dec, totalDec,   minSampleRate,     maxSampleRate,  QPLLSelect,   PLL(M),    PLL(N),   PLL(D),        L,        M,        F,        S,    _RDSelect
    _DEC_TABLE_ = {
       1: [1,        0,        1,     _DDS_MIN_,        _DDS_2500M_,       _QPLL1_,        1,        40,        1,        8,        2,        2,        4,  _RDS_D1_QB_R_   ],
       2: [2,        0,        2,     _DDS_MIN_/2,      _DDS_2500M_/2,     _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D2_QB_R_   ],
       3: [3,        0,        3,     _DDS_2400M_/3,    _DDS_MAX_/3,       _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D3_QB_R_   ],
       4: [3,        0,        3,     _DDS_MIN_/3,      _DDS_2456M_/3,     _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D3_QB_R_   ],
       5: [4,        0,        4,     _DDS_MIN_/4,      _DDS_2500M_/4,     _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D4_Q1_RC_  ],
       6: [4,        0,        4,     _DDS_1960M_/4,    _DDS_MAX_/4,       _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D4_Q0_R_   ],
       7: [6,        0,        6,     _DDS_2400M_/6,    _DDS_MAX_/6,       _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D6_QB_RC_  ],
       8: [6,        0,        6,     _DDS_MIN_/6,      _DDS_2456M_/6,     _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D6_QB_RC_  ],
       9: [8,        0,        8,     _DDS_MIN_/8,      _DDS_2500M_/8,     _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D8_Q1_RC_  ],
      10: [8,        0,        8,     _DDS_1960M_/8,    _DDS_MAX_/8,       _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D8_Q0_RC_  ],
      11: [10,       0,        10,    _DDS_2000M_/10,   _DDS_MAX_/10,      _QPLL1_,        1,        40,        1,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      12: [10,       0,        10,    _DDS_MIN_/10,     _DDS_2046M_/10,    _QPLL0_,        1,        80,        2,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      13: [12,       0,        12,    _DDS_2400M_/12,   _DDS_MAX_/12,      _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      14: [12,       0,        12,    _DDS_MIN_/12,     _DDS_2456M_/12,    _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      15: [16,       0,        16,    _DDS_MIN_/16,     _DDS_2500M_/16,    _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D16_Q1_RC_ ],
      16: [16,       0,        16,    _DDS_1960M_/16,   _DDS_MAX_/16,      _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D16_Q0_RC_ ],
      17: [10,       1,        20,    _DDS_2000M_/20,   _DDS_MAX_/20,      _QPLL1_,        1,        40,        1,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      18: [10,       1,        20,    _DDS_MIN_/20,     _DDS_2046M_/20,    _QPLL0_,        1,        80,        2,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      19: [12,       1,        24,    _DDS_2400M_/24,   _DDS_MAX_/24,      _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      20: [12,       1,        24,    _DDS_MIN_/24,     _DDS_2456M_/24,    _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      21: [16,       1,        32,    _DDS_MIN_/32,     _DDS_2500M_/32,    _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D16_Q1_RC_ ],
      22: [16,       1,        32,    _DDS_1960M_/32,   _DDS_MAX_/32,      _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D16_Q0_RC_ ],
      23: [10,       2,        40,    _DDS_2000M_/40,   _DDS_MAX_/40,      _QPLL1_,        1,        40,        1,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      24: [10,       2,        40,    _DDS_MIN_/40,     _DDS_2046M_/40,    _QPLL0_,        1,        80,        2,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      25: [12,       2,        48,    _DDS_2400M_/48,   _DDS_MAX_/48,      _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      26: [12,       2,        48,    _DDS_MIN_/48,     _DDS_2456M_/48,    _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      27: [16,       2,        64,    _DDS_MIN_/64,     _DDS_2500M_/64,    _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D16_Q1_RC_ ],
      28: [16,       2,        64,    _DDS_1960M_/64,   _DDS_MAX_/64,      _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D16_Q0_RC_ ],
      29: [10,       3,        80,    _DDS_2000M_/80,   _DDS_MAX_/80,      _QPLL1_,        1,        40,        1,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      30: [10,       3,        80,    _DDS_MIN_/80,     _DDS_2046M_/80,    _QPLL0_,        1,        80,        2,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      31: [12,       3,        96,    _DDS_2400M_/96,   _DDS_MAX_/96,      _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      32: [12,       3,        96,    _DDS_MIN_/96,     _DDS_2456M_/96,    _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      33: [16,       3,        128,   _DDS_MIN_/128,    _DDS_2500M_/128,   _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D16_Q1_RC_ ],
      34: [16,       3,        128,   _DDS_1960M_/128,  _DDS_MAX_/128,     _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D16_Q0_RC_ ],
      35: [10,       4,        160,   _DDS_2000M_/160,  _DDS_MAX_/160,     _QPLL1_,        1,        40,        1,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      36: [10,       4,        160,   _DDS_MIN_/160,    _DDS_2046M_/160,   _QPLL0_,        1,        80,        2,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      37: [12,       4,        192,   _DDS_2400M_/192,  _DDS_MAX_/192,     _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      38: [12,       4,        192,   _DDS_MIN_/192,    _DDS_2456M_/192,   _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      39: [16,       4,        256,   _DDS_MIN_/256,    _DDS_2500M_/256,   _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D16_Q1_RC_ ],
      40: [16,       4,        256,   _DDS_1960M_/256,  _DDS_MAX_/256,     _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D16_Q0_RC_ ],
      41: [10,       5,        320,   _DDS_2000M_/320,  _DDS_MAX_/320,     _QPLL1_,        1,        40,        1,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      42: [10,       5,        320,   _DDS_MIN_/320,    _DDS_2046M_/320,   _QPLL0_,        1,        80,        2,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      43: [12,       5,        384,   _DDS_2400M_/384,  _DDS_MAX_/384,     _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      44: [12,       5,        384,   _DDS_MIN_/384,    _DDS_2456M_/384,   _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      45: [16,       5,        512,   _DDS_MIN_/512,    _DDS_2500M_/512,   _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D16_Q1_RC_ ],
      46: [16,       5,        512,   _DDS_1960M_/512,  _DDS_MAX_/512,     _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D16_Q0_RC_ ],
      47: [10,       6,        640,   _DDS_2000M_/640,  _DDS_MAX_/640,     _QPLL1_,        1,        40,        1,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      48: [10,       6,        640,   _DDS_MIN_/640,    _DDS_2046M_/640,   _QPLL0_,        1,        80,        2,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      49: [12,       6,        768,   _DDS_2400M_/768,  _DDS_MAX_/768,     _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      50: [12,       6,        768,   _DDS_MIN_/768,    _DDS_2456M_/768,   _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      51: [16,       6,        1024,  _DDS_MIN_/1024,   _DDS_2500M_/1024,  _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D16_Q1_RC_ ],
      52: [16,       6,        1024,  _DDS_1960M_/1024, _DDS_MAX_/1024,    _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D16_Q0_RC_ ],
      53: [10,       7,        1280,  _DDS_2000M_/1280, _DDS_MAX_/1280,    _QPLL1_,        1,        40,        1,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      54: [10,       7,        1280,  _DDS_MIN_/1280,   _DDS_2046M_/1280,  _QPLL0_,        1,        80,        2,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      55: [12,       7,        1536,  _DDS_2400M_/1536, _DDS_MAX_/1536,    _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      56: [12,       7,        1536,  _DDS_MIN_/1536,   _DDS_2456M_/1536,  _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      57: [16,       7,        2048,  _DDS_MIN_/2048,   _DDS_2500M_/2048,  _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D16_Q1_RC_ ],
      58: [16,       7,        2048,  _DDS_1960M_/2048, _DDS_MAX_/2048,    _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D16_Q0_RC_ ],
      59: [10,       8,        2560,  _DDS_2000M_/2560, _DDS_MAX_/2560,    _QPLL1_,        1,        40,        1,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      60: [10,       8,        2560,  _DDS_MIN_/2560,   _DDS_2046M_/2560,  _QPLL0_,        1,        80,        2,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      61: [12,       8,        3072,  _DDS_2400M_/3072, _DDS_MAX_/3072,    _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      62: [12,       8,        3072,  _DDS_MIN_/3072,   _DDS_2456M_/3072,  _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      63: [16,       8,        4096,  _DDS_MIN_/4096,   _DDS_2500M_/4096,  _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D16_Q1_RC_ ],
      64: [16,       8,        4096,  _DDS_1960M_/4096, _DDS_MAX_/4096,    _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D16_Q0_RC_ ],
      65: [10,       9,        5120,  _DDS_2000M_/5120, _DDS_MAX_/5120,    _QPLL1_,        1,        40,        1,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      66: [10,       9,        5120,  _DDS_MIN_/5120,   _DDS_2046M_/5120,  _QPLL0_,        1,        80,        2,        2,        4,        4,        1,  _RDS_D10_QB_RC_ ],
      67: [12,       9,        6144,  _DDS_2400M_/6144, _DDS_MAX_/6144,    _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      68: [12,       9,        6144,  _DDS_MIN_/6144,   _DDS_2456M_/6144,  _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D12_QB_RC_ ],
      69: [16,       9,        8192,  _DDS_MIN_/8192,   _DDS_2500M_/8192,  _QPLL1_,        1,        40,        1,        8,        4,        2,        2,  _RDS_D16_Q1_RC_ ],
      70: [16,       9,        8192,  _DDS_1960M_/8192, _DDS_MAX_/8192,    _QPLL0_,        1,        80,        2,        8,        4,        2,        2,  _RDS_D16_Q0_RC_ ]
    }

# block1Val   delay when FPGA Decimation = 0 and ADC decimation is not 16
    _TBLOCK1_DELAY_ = {
      1:     0x1F,
      2:     0x21,
      3:     0x14,
      4:     0x2B,
      6:     0x24,
      8:     0x33,
     10:     0x46,
     12:     0x3E,
     16:     0x3C
    }

# block2Val   delay based on FPGA Decimation (number of stages) when ADC Decimation = 10
    _TBLOCK2_10_DELAY_ = {
      0:     0x46,
      1:     0xB8,
      2:    0x130,
      3:    0x20B,
      4:    0x3A8,
      5:    0x6D1,
      6:    0xC90,
      7:   0x18EF,
      8:   0x30EC,
      9:   0x612F
    }

# block2Val   delay based on FPGA Decimation (number of stages) when ADC Decimation = 12 and converter rate is greater than 2.5GHz
    _TBLOCK2_12_DELAY_OVER_2500M_ = {
      0:     0x3E,
      1:     0x99,
      2:    0x122,
      3:    0x1FB,
      4:    0x3A4,
      5:    0x6C1,
      6:    0xC90,
      7:   0x18EF,
      8:   0x30EC,
      9:   0x612F
    }

# block2Val   delay based on FPGA Decimation (number of stages) when ADC Decimation = 12 and converter rate is NOT greater than 2.5GHz
    _TBLOCK2_12_DELAY_ = {
      0:     0x3E,
      1:     0x94,
      2:    0x10C,
      3:    0x1E4,
      4:    0x380,
      5:    0x6A8,
      6:    0xC90,
      7:   0x18EF,
      8:   0x30EC,
      9:   0x612F
    }

# block2Val   delay based on FPGA Decimation (number of stages) when ADC Decimation = 16 and converter rate is greater than 2.5GHz
    _TBLOCK2_16_DELAY_OVER_2500M_ = {
      0:     0x3C,
      1:     0x92,
      2:    0x10B,
      3:    0x1E4,
      4:    0x37F,
      5:    0x6A8,
      6:    0xC90,
      7:   0x18EF,
      8:   0x30EC,
      9:   0x612F
    }

# block2Val   delay based on FPGA Decimation (number of stages) when ADC Decimation = 16 and converter rate is NOT greater than 2.5GHz
    _TBLOCK2_16_DELAY_ = {
      0:     0xB9,
      1:     0xF0,
      2:    0x171,
      3:    0x313,
      4:    0x673,
      5:    0xC3D,
      6:   0x172C,
      7:   0x3085,
      8:   0x5FFD,
      9:   0xC25E
    }

# DIG_DPATH_DEL DELAY1 component based on ADC decimation when FPGA DDC is used
    _FPGA_DDC_DPATH_DELAY1_ = {
      1:     0x21,
      2:     0x1F,
      3:     0x2C,
      4:     0x15,
      6:     0x1C,
      8:     0x0D,
     10:     0x00,
     12:     0x00,
     16:     0x00
    }

# DIG_DPATH_DEL DELAY2 component based on FPGA Decimation (number of stages) when FPGA_DDC is used
# These values are used when ADC Decimation = 16 and converter rate is NOT greater than 2.5GHz
    _FPGA_DDC_DPATH_DELAY2_16_ = {
      0:     0xB9,
      1:    0x104,
      2:    0x185,
      3:    0x317,
      4:    0x687,
      5:    0xC51,
      6:   0x1880,
      7:   0x3117,
      8:   0x61C2,
      9:   0xC6AA
    }

# DIG_DPATH_DEL DELAY2 component based on FPGA Decimation (number of stages) when FPGA_DDC is used
# These values are used when (ADC Decimation = 16 and converter rate is NOT greater than 2.5GHz) is false
    _FPGA_DDC_DPATH_DELAY2_NOM_ = {
      0:     0xB9,
      1:     0xAB,
      2:    0x129,
      3:    0x202,
      4:    0x403,
      5:    0x6C9,
      6:    0xD1A,
      7:   0x197A,
      8:   0x32A2,
      9:   0x64B0
    }
    
    
  #  ReorderEntry   M7-M0      M15-M8     TM_SE  RSVD # ADC_Dec QPLL I,IQ(Real or Complex)
    _ADC_REORDER_TABLE_ = {
      0:     [ 0x75316420, 0xFDB9ECA8, 0x0FFFF, 0 ],  #    1    both real
      1:     [ 0x75643120, 0xFDECB9A8, 0x00F0F, 0 ],  #    2    both real
      2:     [ 0x75643120, 0xFDECB9A8, 0x0FFFF, 0 ],  #    2    both cmplx
      3:     [ 0x75643120, 0xFDECB9A8, 0x00F0F, 0 ],  #    3    both real
      4:     [ 0x75643120, 0xFDECB9A8, 0x0FFFF, 0 ],  #    3    both cmplx
      5:     [ 0x75643120, 0xFDECB9A8, 0x00F0F, 0 ],  #    4    0    real
      6:     [ 0x75643120, 0xFDECB9A8, 0x0FFFF, 0 ],  #    4    0    cmplx
      7:     [ 0x00540010, 0x00DC0098, 0x03333, 0 ],  #    4    1    both
      8:     [ 0x00640020, 0x00EC00a8, 0x03333, 0 ],  #    6    both both
      9:     [ 0x00540010, 0x00DC0098, 0x03333, 0 ],  #    8    0    both
     10:     [ 0x00040000, 0x000C0008, 0x01111, 0 ],  #    8    1    both
     11:     [ 0x00010000, 0x00030002, 0x01111, 0 ],  #   10    both both
     12:     [ 0x00640020, 0x00EC00A8, 0x23333, 0 ],  #   12    both both
     13:     [ 0x00040000, 0x000C0008, 0x01111, 0 ],  #   16    0    both
     14:     [ 0x00040000, 0x000C0008, 0x11111, 0 ]   #   16    1    both
    }

    _JESD_PARAM_M_WIDTH_ = 0x07
    _JESD_PARAM_M_VALS_ = { 0x0 : 1
                           ,0x1 : 2
                           ,0x3 : 4
                           ,0x7 : 8
                          }
    _I_CHAN_INPUT_OFFSET_ = 0
    _Q_CHAN_INPUT_OFFSET_ = 2
    _CHAN_INPUT_WIDTH_ = 0x01

    _DEC_RATE_SEL_1_ = {   2 : 0x03 # Value to write to ADC Address 0x310, 0x330
                      ,    3 : 0x07
                      ,    4 : 0x00
                      ,    6 : 0x04
                      ,    8 : 0x01
                      ,   10 : 0x07
                      ,   12 : 0x05
                      ,   15 : 0x07
                      ,   16 : 0x02
                      ,   20 : 0x07
                      ,   24 : 0x06
                      ,   30 : 0x07
                      ,   40 : 0x07
                      ,   48 : 0x07
                       }
    _DEC_RATE_SEL_2_ = {   2 : 0x00  # Value to write to ADC Address 0x311, 0x331
                      ,    3 : 0x70
                      ,    4 : 0x00
                      ,    6 : 0x00
                      ,    8 : 0x00
                      ,   10 : 0x20
                      ,   12 : 0x00
                      ,   15 : 0x80
                      ,   16 : 0x00
                      ,   20 : 0x30
                      ,   24 : 0x00
                      ,   30 : 0x90
                      ,   40 : 0x40
                      ,   48 : 0x00
                       }
    _DEC_RATE_SEL_3_ = {   2 : 0x02 # Value to write to ADC Address 0x350, 0x370
                      ,    3 : 0x05
                      ,    4 : 0x02
                      ,    6 : 0x05
                      ,    8 : 0x02
                      ,   10 : 0x07
                      ,   12 : 0x05
                      ,   16 : 0x02
                       }
    _DEC_RATE_SEL_4_ = {   2 : 0x00 # Value to write to ADC Address 0x351, 0x371
                      ,    3 : 0x00
                      ,    4 : 0x00
                      ,    6 : 0x00
                      ,    8 : 0x00
                      ,   10 : 0x30
                      ,   12 : 0x00
                      ,   16 : 0x00
                       }

    _DEC_BLOCK_1_VAL_ = (  1,   2,   3,   4,   6,   8,  10,  12,  16)
    _DEC_BLOCK_2_VAL_ = (  1,   2,   4,   8,  16,  32,  64, 128, 256, 512)
    _DEC_TOTAL_VAL_   = {  1 : ( 1,   1)
                       ,   2 : ( 2,   1)
                       ,   3 : ( 3,   1)
                       ,   4 : ( 4,   1)
                       ,   6 : ( 6,   1)
                       ,   8 : ( 8,   1)
                       ,  10 : (10,   1)
                       ,  12 : (12,   1)
                       ,  16 : (16,   1)
                       ,  20 : (10,   2)
                       ,  24 : (12,   2)
                       ,  32 : (16,   2)
                       ,  40 : (10,   4)
                       ,  48 : (12,   4)
                       ,  64 : (16,   4)
                       ,  80 : (10,   8)
                       ,  96 : (12,   8)
                       , 128 : (16,   8)
                       , 160 : (10,  16)
                       , 192 : (12,  16)
                       , 256 : (16,  16)
                       , 320 : (10,  32)
                       , 384 : (12,  32)
                       , 512 : (16,  32)
                       , 640 : (10,  64)
                       , 768 : (12,  64)
                       ,1024 : (16,  64)
                       ,1280 : (10, 128)
                       ,1536 : (12, 128)
                       ,2048 : (16, 128)
                       ,2560 : (10, 256)
                       ,3072 : (12, 256)
                       ,4096 : (16, 256)
                       ,5120 : (10, 512)
                       ,6144 : (12, 512)
                       ,8192 : (16, 512)
                       }

#                     Addr    Exp  Flag          Register
    _DIG_DICT_ = {  0x0000: [0x00, "", "SPI Configuration A"]
                  , 0x000F: [0x00, "", "Transfer"]
                  , 0x0040: [0x00, "", "Chip Pin Control 1"]
                  , 0x011B: [0x01, "", "Clock Status"]
                  , 0x0120: [0x00, "", "SYSREF Control 1"]
                  , 0x0121: [0x03, "", "SYSREF Control 2"]
                  , 0x0128: [0x98, "", "SYSREF Status 1"]
                  , 0x012A: [0x01, "", "SYSREF Status 3"]
                  , 0x0200: [0x00, "", "Chip Mode"]
                  , 0x0201: [0x00, "", "Chip Decimation Ratio"]
                  , 0x0300: [0x02, "", "DDC SYNC Control"]
                  , 0x0310: [0x10, "", "DDC0 Control"]
                  , 0x0311: [0x00, "", "DDC0 Input Select"]
                  , 0x0316: [0x00, "", "DDC0 Phase Increment 0"]
                  , 0x0317: [0x00, "", "DDC0 Phase Increment 1"]
                  , 0x0318: [0x00, "", "DDC0 Phase Increment 2"]
                  , 0x0319: [0x00, "", "DDC0 Phase Increment 3"]
                  , 0x031a: [0x00, "", "DDC0 Phase Increment 4"]
                  , 0x031b: [0x00, "", "DDC0 Phase Increment 5"]
                  , 0x0327: [0x00, "", "DDC0 Test Enable"]
                  , 0x0330: [0x10, "", "DDC1 Control"]
                  , 0x0331: [0x05, "", "DDC1 Input Select"]
                  , 0x0336: [0x00, "", "DDC1 Phase Increment 0"]
                  , 0x0337: [0x00, "", "DDC1 Phase Increment 1"]
                  , 0x0338: [0x00, "", "DDC1 Phase Increment 2"]
                  , 0x0339: [0x00, "", "DDC1 Phase Increment 3"]
                  , 0x033a: [0x00, "", "DDC1 Phase Increment 4"]
                  , 0x033b: [0x00, "", "DDC1 Phase Increment 5"]
                  , 0x0551: [0x00, "", "User Pattern 1 LSB"]
                  , 0x0552: [0x00, "", "User Pattern 1 MSB"]
                  , 0x0553: [0x00, "", "User Pattern 2 LSB"]
                  , 0x0554: [0x00, "", "User Pattern 2 MSB"]
                  , 0x0555: [0x00, "", "User Pattern 3 LSB"]
                  , 0x0556: [0x00, "", "User Pattern 3 MSB"]
                  , 0x0557: [0x00, "", "User Pattern 4 LSB"]
                  , 0x0558: [0x00, "", "User Pattern 4 MSB"]
                  , 0x0563: [0x00, "", "Out Overrange Status"]
                  , 0x056E: [0x00, "", "PLL Control"]
                  , 0x056F: [0x80, "", "PLL Status"]
                  , 0x0571: [0x14, "", "JESD204B Link Control 1"]
                  , 0x0573: [0x00, "", "JESD204B Link Control 3"]
                  , 0x0574: [0x00, "", "JESD204B Link Control 4"]
                  , 0x0578: [0x00, "", "JESD204B LMFC Offset"]
                  , 0x058B: [0x87, "", "JESD204B Scrambling & Number of Lanes (L) Configuration"]
                  , 0x058C: [0x01, "", "JESD204B Link number of octets per frames (F)"]
                  , 0x058D: [0x1F, "", "JESD204B Link number of frames per multiframe (K)"]
                  , 0x058E: [0x01, "", "JESD204B Link number of converters (M)"]
                  , 0x058F: [0x0F, "", "JESD204B Link number of control bits (CS) & ADC reolution (N)"]
                  , 0x0590: [0x2F, "", "JESD204B SCV NP configuration"]
                  , 0x0591: [0x23, "", "JESD204B JV S configuration"]
                  , 0x0592: [0x00, "", "JESD204B HD CF configuration"]
                  , 0x1222: [0x00, "", "JESD204B PLL calibration"]
                  , 0x1228: [0x0F, "", "JESD204B PLL startup control"]
                  , 0x1262: [0x00, "", "JESD204B PLL LOL bit control"]
                 }
    _SORTED_DIG_DICT_ = sorted(list(_DIG_DICT_.items()), key=operator.itemgetter(0))

#                        Addr    Exp  Flag          Register
    _DIG_LOCAL_DICT_ = {  0x0245: [0x01, "", "Fast Detect Control"]
                        , 0x0247: [0xFE, "", "Fast Detect Up LSB"]
                        , 0x0248: [0x1F, "", "Fast Detect Up MSB"]
                        , 0x0249: [0xFE, "", "Fast Detect Low LSB"]
                        , 0x024A: [0x1F, "", "Fast Detect Low MSB"]
                        , 0x024B: [0x30, "", "Fast Detect Dwell LSB"]
                        , 0x024C: [0x00, "", "Fast Detect Dwell MSB"]
                        , 0x0550: [0x00, "", "ADC Test Mode Control"]
                        , 0x0701: [0x86, "", "DC Offset Calibration Control"]
                        , 0x073B: [0x37, "", "DC Offset Calibration Control 2"]
                        , 0x0DF8: [0x02, "", "Programmable Filter Control"]
                        , 0x0DF9: [0x00, "", "PFILT gain"]
                        , 0x1910: [0x00, "", "Input Full-Scale Control"]
                       }
    _SORTED_DIG_LOCAL_DICT_ = sorted(list(_DIG_LOCAL_DICT_.items()), key=operator.itemgetter(0))

#                       Addr    Exp  Flag          Register
    _X_COEFF_DICT_ = {  0x0E00: [0xFF, "", "PF_X_0"]
                      , 0x0E01: [0x7F, "", "PF_X_1"]
                      , 0x0E02: [0x00, "", "PF_X_2"]
                      , 0x0E03: [0x00, "", "PF_X_3"]
                      , 0x0E04: [0x00, "", "PF_X_4"]
                      , 0x0E05: [0x00, "", "PF_X_5"]
                      , 0x0E06: [0x00, "", "PF_X_6"]
                      , 0x0E07: [0x00, "", "PF_X_7"]
                      , 0x0E08: [0x00, "", "PF_X_8"]
                      , 0x0E09: [0x00, "", "PF_X_9"]
                      , 0x0E0A: [0x00, "", "PF_X_10"]
                      , 0x0E0B: [0x00, "", "PF_X_11"]
                      , 0x0E0C: [0x00, "", "PF_X_12"]
                      , 0x0E0D: [0x00, "", "PF_X_13"]
                      , 0x0E0E: [0x00, "", "PF_X_14"]
                      , 0x0E0F: [0x00, "", "PF_X_15"]
                      , 0x0E10: [0x00, "", "PF_X_16"]
                      , 0x0E11: [0x00, "", "PF_X_17"]
                      , 0x0E12: [0x00, "", "PF_X_18"]
                      , 0x0E13: [0x00, "", "PF_X_19"]
                      , 0x0E14: [0x00, "", "PF_X_20"]
                      , 0x0E15: [0x00, "", "PF_X_21"]
                      , 0x0E16: [0x00, "", "PF_X_22"]
                      , 0x0E17: [0x00, "", "PF_X_23"]
                      , 0x0E18: [0x00, "", "PF_X_24"]
                      , 0x0E19: [0x00, "", "PF_X_25"]
                      , 0x0E1A: [0x00, "", "PF_X_26"]
                      , 0x0E1B: [0x00, "", "PF_X_27"]
                      , 0x0E1C: [0x00, "", "PF_X_28"]
                      , 0x0E1D: [0x00, "", "PF_X_29"]
                      , 0x0E1E: [0x00, "", "PF_X_30"]
                      , 0x0E1F: [0x00, "", "PF_X_31"]
                      , 0x0E20: [0x00, "", "PF_X_32"]
                      , 0x0E21: [0x00, "", "PF_X_33"]
                      , 0x0E22: [0x00, "", "PF_X_34"]
                      , 0x0E23: [0x00, "", "PF_X_35"]
                      , 0x0E24: [0x00, "", "PF_X_36"]
                      , 0x0E25: [0x00, "", "PF_X_37"]
                      , 0x0E26: [0x00, "", "PF_X_38"]
                      , 0x0E27: [0x00, "", "PF_X_39"]
                      , 0x0E28: [0x00, "", "PF_X_40"]
                      , 0x0E29: [0x00, "", "PF_X_41"]
                      , 0x0E2A: [0x00, "", "PF_X_42"]
                      , 0x0E2B: [0x00, "", "PF_X_43"]
                      , 0x0E2C: [0x00, "", "PF_X_44"]
                      , 0x0E2D: [0x00, "", "PF_X_45"]
                      , 0x0E2E: [0x00, "", "PF_X_46"]
                      , 0x0E2F: [0x00, "", "PF_X_47"]
                     }
    _SORTED_X_COEFF_DICT_ = sorted(list(_X_COEFF_DICT_.items()), key=operator.itemgetter(0))

#                       Addr    Exp  Flag          Register
    _Y_COEFF_DICT_ = {  0x0F00: [0x00, "", "PF_Y_0"]
                      , 0x0F01: [0x00, "", "PF_Y_1"]
                      , 0x0F02: [0x00, "", "PF_Y_2"]
                      , 0x0F03: [0x00, "", "PF_Y_3"]
                      , 0x0F04: [0x00, "", "PF_Y_4"]
                      , 0x0F05: [0x00, "", "PF_Y_5"]
                      , 0x0F06: [0x00, "", "PF_Y_6"]
                      , 0x0F07: [0x00, "", "PF_Y_7"]
                      , 0x0F08: [0x00, "", "PF_Y_8"]
                      , 0x0F09: [0x00, "", "PF_Y_9"]
                      , 0x0F0A: [0x00, "", "PF_Y_10"]
                      , 0x0F0B: [0x00, "", "PF_Y_11"]
                      , 0x0F0C: [0x00, "", "PF_Y_12"]
                      , 0x0F0D: [0x00, "", "PF_Y_13"]
                      , 0x0F0E: [0x00, "", "PF_Y_14"]
                      , 0x0F0F: [0x00, "", "PF_Y_15"]
                      , 0x0F10: [0x00, "", "PF_Y_16"]
                      , 0x0F11: [0x00, "", "PF_Y_17"]
                      , 0x0F12: [0x00, "", "PF_Y_18"]
                      , 0x0F13: [0x00, "", "PF_Y_19"]
                      , 0x0F14: [0x00, "", "PF_Y_20"]
                      , 0x0F15: [0x00, "", "PF_Y_21"]
                      , 0x0F16: [0x00, "", "PF_Y_22"]
                      , 0x0F17: [0x00, "", "PF_Y_23"]
                      , 0x0F18: [0x00, "", "PF_Y_24"]
                      , 0x0F19: [0x00, "", "PF_Y_25"]
                      , 0x0F1A: [0x00, "", "PF_Y_26"]
                      , 0x0F1B: [0x00, "", "PF_Y_27"]
                      , 0x0F1C: [0x00, "", "PF_Y_28"]
                      , 0x0F1D: [0x00, "", "PF_Y_29"]
                      , 0x0F1E: [0x00, "", "PF_Y_30"]
                      , 0x0F1F: [0x00, "", "PF_Y_31"]
                      , 0x0F20: [0x00, "", "PF_Y_32"]
                      , 0x0F21: [0x00, "", "PF_Y_33"]
                      , 0x0F22: [0x00, "", "PF_Y_34"]
                      , 0x0F23: [0x00, "", "PF_Y_35"]
                      , 0x0F24: [0x00, "", "PF_Y_36"]
                      , 0x0F25: [0x00, "", "PF_Y_37"]
                      , 0x0F26: [0x00, "", "PF_Y_38"]
                      , 0x0F27: [0x00, "", "PF_Y_39"]
                      , 0x0F28: [0x00, "", "PF_Y_40"]
                      , 0x0F29: [0x00, "", "PF_Y_41"]
                      , 0x0F2A: [0x00, "", "PF_Y_42"]
                      , 0x0F2B: [0x00, "", "PF_Y_43"]
                      , 0x0F2C: [0x00, "", "PF_Y_44"]
                      , 0x0F2D: [0x00, "", "PF_Y_45"]
                      , 0x0F2E: [0x00, "", "PF_Y_46"]
                      , 0x0F2F: [0x00, "", "PF_Y_47"]
                     }
    _SORTED_Y_COEFF_DICT_ = sorted(list(_Y_COEFF_DICT_.items()), key=operator.itemgetter(0))

#                          Addr    Exp  Flag          Register
    _TRIG_KAYAK_DICT_ = {  0x0108: [0x00, "", "DCV_SYNC_MON"]
                         , 0x010C: [0x00, "", "DCV_TRIG_FRC_SEG1"]
                         , 0x0110: [0x80, "", "DCV_TRIG_MON_SEG1"]
                         , 0x0114: [0x00, "", "DCV_TRIG_FRC_SEG2"]
                         , 0x0118: [0x80, "", "DCV_TRIG_MON_SEG2"]
                         , 0x0300: [0x00, "", "TRG_INT_RCV"]
                         , 0x0304: [0x00, "", "TRG_EXT_RCV"]
                         , 0x0308: [0x00, "", "TRG_START_SEL"]
                         , 0x030C: [0x00, "", "TRG_ARM_SEL"]
                         , 0x0310: [0x00, "", "TRG_STOP_SEL"]
                        }
    _SORTED_TRIG_KAYAK_DICT_ = sorted(list(_TRIG_KAYAK_DICT_.items()), key=operator.itemgetter(0))

#                             Addr    Exp  Flag          Register
    _TRIG_SAILBOAT_DICT_ = {  0x0118: [0x00, "", "SAIL_CONTROL"]
                            , 0x011C: [0x00, "", "SAIL_TRG_TEST"]
                            , 0x02AC: [0x00, "", "DIG_TRG_LOG_CNT"]
                            , 0x0304: [0x00, "", "DIG_XSEG_CTL"]
                           }
    _SORTED_TRIG_SAILBOAT_DICT_ = sorted(list(_TRIG_SAILBOAT_DICT_.items()), key=operator.itemgetter(0))

    _TRIG_SAILBOAT_LOCAL_DICT_ = {
#       Addr      Exp    Flag  Register
        0x0200: [[0x0000, "", "DIG_STATUS"],       [0x0000, "", "DIG_STATUS"],       [0x0000, "", "DIG_STATUS"],       [0x0000, "", "DIG_STATUS"]]
      , 0x0204: [[0x1000, "", "DIG_CONTROL"],      [0x1008, "", "DIG_CONTROL"],      [0x1000, "", "DIG_CONTROL"],      [0x1008, "", "DIG_CONTROL"]]
      , 0x0260: [[0x0000, "", "DIG_CAPTURE_SZ"],   [0x0000, "", "DIG_CAPTURE_SZ"],   [0x0000, "", "DIG_CAPTURE_SZ"],   [0x0000, "", "DIG_CAPTURE_SZ"]]
      , 0x0268: [[0x0000, "", "DIG_CAPTURE_CNT"],  [0x0000, "", "DIG_CAPTURE_CNT"],  [0x0000, "", "DIG_CAPTURE_CNT"],  [0x0000, "", "DIG_CAPTURE_CNT"]]
      , 0x0280: [[0x0000, "", "DIG_SYNC_BUS"],     [0x0000, "", "DIG_SYNC_BUS"],     [0x0000, "", "DIG_SYNC_BUS"],     [0x0000, "", "DIG_SYNC_BUS"]]
      , 0x0284: [[0x0000, "", "DIG_TRG_POS_DEL"],  [0x0000, "", "DIG_TRG_POS_DEL"],  [0x0000, "", "DIG_TRG_POS_DEL"],  [0x0000, "", "DIG_TRG_POS_DEL"]]
      , 0x0288: [[0x0000, "", "DIG_TRG_NEG_DEL"],  [0x0000, "", "DIG_TRG_NEG_DEL"],  [0x0000, "", "DIG_TRG_NEG_DEL"],  [0x0000, "", "DIG_TRG_NEG_DEL"]]
      , 0x028C: [[0x001F, "", "DIG_DPATH_DEL"],    [0x001F, "", "DIG_DPATH_DEL"],    [0x001F, "", "DIG_DPATH_DEL"],    [0x001F, "", "DIG_DPATH_DEL"]]
      , 0x0290: [[0x0000, "", "DIG_UTP_PERIOD"],   [0x0000, "", "DIG_UTP_PERIOD"],   [0x0000, "", "DIG_UTP_PERIOD"],   [0x0000, "", "DIG_UTP_PERIOD"]]
      , 0x0294: [[0x0000, "", "DIG_NUM_AVG_REQ"],  [0x0000, "", "DIG_NUM_AVG_REQ"],  [0x0000, "", "DIG_NUM_AVG_REQ"],  [0x0000, "", "DIG_NUM_AVG_REQ"]]  # TODO: Confirm the expected (default) value
      , 0x0298: [[0x0000, "", "DIG_NUM_AVG_ACT"],  [0x0000, "", "DIG_NUM_AVG_ACT"],  [0x0000, "", "DIG_NUM_AVG_ACT"],  [0x0000, "", "DIG_NUM_AVG_ACT"]]
      , 0x029C: [[0x0000, "", "DIG_NUM_LOOPS_REQ"],[0x0000, "", "DIG_NUM_LOOPS_REQ"],[0x0000, "", "DIG_NUM_LOOPS_REQ"],[0x0000, "", "DIG_NUM_LOOPS_REQ"]]  # TODO: Confirm the expected (default) value
      , 0x02A0: [[0x0000, "", "DIG_NUM_LOOPS_ACT"],[0x0000, "", "DIG_NUM_LOOPS_ACT"],[0x0000, "", "DIG_NUM_LOOPS_ACT"],[0x0000, "", "DIG_NUM_LOOPS_ACT"]]
      , 0x02A4: [[0x0000, "", "DIG_TRG_SYNC_CNT"], [0x0000, "", "DIG_TRG_SYNC_CNT"], [0x0000, "", "DIG_TRG_SYNC_CNT"], [0x0000, "", "DIG_TRG_SYNC_CNT"]]
      , 0x02A8: [[0x0000, "", "DIG_TRG_CPU_CNT"],  [0x0000, "", "DIG_TRG_CPU_CNT"],  [0x0000, "", "DIG_TRG_CPU_CNT"],  [0x0000, "", "DIG_TRG_CPU_CNT"]]
      , 0x02B8: [[0x0000, "", "DIG_TEST_RAMP_GEN"],[0x0000, "", "DIG_TEST_RAMP_GEN"],[0x0000, "", "DIG_TEST_RAMP_GEN"],[0x0000, "", "DIG_TEST_RAMP_GEN"]]
      , 0x02CC: [[0x0000, "", "DIG_PWR_TRG_CTL"],  [0x0000, "", "DIG_PWR_TRG_CTL"],  [0x0000, "", "DIG_PWR_TRG_CTL"],  [0x0000, "", "DIG_PWR_TRG_CTL"]]
      , 0x02D0: [[0x0000, "", "DIG_PWR_TRG_LVL1"], [0x0000, "", "DIG_PWR_TRG_LVL1"], [0x0000, "", "DIG_PWR_TRG_LVL1"], [0x0000, "", "DIG_PWR_TRG_LVL1"]]
      , 0x02D4: [[0x0000, "", "DIG_PWR_TRG_LVL2"], [0x0000, "", "DIG_PWR_TRG_LVL2"], [0x0000, "", "DIG_PWR_TRG_LVL2"], [0x0000, "", "DIG_PWR_TRG_LVL2"]]
      , 0x02D8: [[0x0000, "", "DIG_TRG_PWR_CNT"],  [0x0000, "", "DIG_TRG_PWR_CNT"],  [0x0000, "", "DIG_TRG_PWR_CNT"],  [0x0000, "", "DIG_TRG_PWR_CNT"]]
      , 0x1FD8: [[0x0000, "", "ITRG_CSR"],         [0x0000, "", "ITRG_CSR"],         [0x0000, "", "ITRG_CSR"],         [0x0000, "", "ITRG_CSR"]]
    }
    _SORTED_TRIG_SAILBOAT_LOCAL_DICT_ = sorted(list(_TRIG_SAILBOAT_LOCAL_DICT_.items()), key=operator.itemgetter(0))

    @staticmethod
    def _getSlotFromRsrcName(rsrcName):
        return re.search('Slot(.*).DIG', rsrcName).group(1) # get slot number

    @staticmethod
    def _getChannelFromRsrcName(rsrcName):
        return re.search('.DIG_(.)_', rsrcName).group(1) # get channel number

    @staticmethod
    def _getSegFromRsrcName(rsrcName):
        channel = re.search('.DIG_(.)_', rsrcName).group(1) # get channel number
        return WdspDIG._getSegFromChannel(channel)

    @staticmethod
    def _getSegFromChannel(channel):
        retStr = -1
        if (int(channel)-1)/2 == 0:
            retStr = 1
        else:
            retStr = 2
        return retStr

    @staticmethod
    def _getResourcesForSlot(slot, rsrcList):
        resourcesForSlots = TesterBus.Resource()
        resourcesForSlots = getRegisterBus(slot, 1).getBusResourceGroup()
        resourcesForSlots.logicOr(getRegisterBus(slot, 2).getBusResourceGroup())
        rlist = resourcesForSlots.listIntersectingRsrcs()
        searchStr = 'Slot'+str(slot)+'.DIG_'
        for name in rlist:
            if name.find(searchStr) == 0:
                rsrcList.append(name)
        return rsrcList

    @staticmethod
    def _checkWait(reg):
        val = reg.read("KAYAK.KAYAK_STATUS_Kayak")
        if (val & (KAYAK.KAYAK_STATUS_Kayak_CLK_DDS_BUSY << KAYAK.KAYAK_STATUS_Kayak_CLK_DDS_BUSY_OFFSET)) | (val & (KAYAK.KAYAK_STATUS_Kayak_DIG_CLK_BUSY << KAYAK.KAYAK_STATUS_Kayak_DIG_CLK_BUSY_OFFSET)) == 1:
            sleep(0.01) # sleep approximately 10ms

    @staticmethod
    def _doubleToInt(val, numBits):
        myval = 0
        if (val < 0):
            maxval = int(1 << numBits)
            myval = int(maxval + (val+0.5))
            if (myval >= maxval):
                 myval = 0;
        else:
            myval = int(val+0.5)
        #print ("_doubleToInt() val = %s myval = %s hex(myval) = %s" %(val, myval, hex(long(myval))))
        return myval

    @staticmethod
    def _intToDouble(hexval, numBits):
        myval = 0.0
        # check if last bit is 1 then negative value
        if ( (hexval >> (numBits - 1)) & 0x1 ):
            maskval = int(1 << numBits) - 1
            myval = float(((hexval ^ maskval) + 1) * (-1.0))
        else:
            myval = float(hexval)
        #print ("_intToDouble() val = %s myval = %s" %(hexval, myval))
        return myval


    @staticmethod
    def _readFromInternalJesd(reg, addr):
        reg.write(SAIL.DIG_JESD_INTREG_P, addr)
        return (reg.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL)

    @staticmethod
    def _writeToInternalJesd(reg, addr, value):
        reg.write(SAIL.DIG_JESD_INTREG_P, addr)
        reg.write(SAIL.DIG_JESD_INTREG, value)
        pass

    # Write to DIG_JESD_PHY_DAT hydrant (using AXI-Lite interface to JESD RX PHY IP)
    @staticmethod
    def _writeToPhyJesd(reg, addr, value):
        reg.write(SAIL.DIG_JESD_PHY_DAT_P, addr)   # write to DIG_JESD_PHY_DAT_P
        reg.write(SAIL.DIG_JESD_PHY_DAT, value)  # write to DIG_JESD_PHY_DAT
        return True

    # Read from DIG_JESD_PHY_DAT hydrant (using AXI-Lite interface to JESD RX PHY IP)
    @staticmethod
    def _readFromPhyJesd(reg, addr):
        reg.write(SAIL.DIG_JESD_PHY_DAT_P, addr)
        return reg.read(SAIL.DIG_JESD_PHY_DAT) & SAIL.DIG_JESD_PHY_DAT_VAL

    # Write to PLL registers in GTHE4_CHANNEL register space (Table C-2 in UG576), using DRP mailbox access
    @staticmethod
    def _drpWriteXcvr(reg, addr, value):
        WdspDIG._writeToPhyJesd(reg, 0x208, value)
        WdspDIG._writeToPhyJesd(reg, 0x204, (addr | 0x80000000))
        return True

    # Read from PLL registers in GTHE4_CHANNEL register space (Table C-2 in UG576), using DRP mailbox access
    @staticmethod
    def _drpReadXcvr(reg, addr):
        WdspDIG._writeToPhyJesd(reg, 0x204, (addr | 0x40000000))
        return WdspDIG._readFromPhyJesd(reg, 0x20C) & 0xffffffff

    # Write to QPLL registers in GTHE4_COMMON register space (Table C-1 in UG576), using DRP mailbox access
    @staticmethod
    def _drpWriteCmn(reg, drpAddr, drpData):
       WdspJESD._writeToPhyJesd(reg, 0x108, drpData)
       WdspJESD._writeToPhyJesd(reg, 0x104, drpAddr | 0x80000000)

    # Read from QPLL registers in GTHE4_COMMON register space (Table C-1 in UG576), using DRP mailbox access
    @staticmethod
    def _drpReadCmn(reg, drpAddr):
       WdspJESD._writeToPhyJesd(reg, 0x104, drpAddr | 0x40000000)
       drpRead = WdspJESD._readFromPhyJesd(reg, 0x10C) & 0xffffffff
       return drpRead

    @staticmethod
    def _ddcInvalid(whichddcs):
        issue = None
        if whichddcs is None:
            issue = 'No DDCs specified'
        else:
            try:
                ddcs = [int(ddc) for ddc in whichddcs.split(',')]
                for ddc in ddcs:
                    if WdspDIG._validDDC(ddc) is False:
                        issue = ddc + ' is not a valid DDC\n'
            except:
                issue = whichddcs + ' does not specify one or more valid DDCs'
        if issue is not None:
            print ('****Error****: ' + issue + '\nOne or more DDCs can be specified. For example:\n-ddc=0,1 or -ddc=3\nValid DDCs are:' + str(WdspDIG._DDCs_) + '\n')
            return True
        return

    @staticmethod
    def _validDDC(ddc):
        return ddc in WdspDIG._DDCs_

    @staticmethod
    def _getSingleChanInSeg(params):
    # returns a list with details of whether the chan is a single chan in its seg
    # ie [x, , ] means entry 0 was the only pin in its seg, whereas entry 1 and 2 are part of the same segment
        allResource = []
        allSlot = []
        allSeg = []
        singleChanInSeg = []
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in allResource:
                allSlot.append(slot)
                if allSeg: #if list is not empty
                    if seg == allSeg[-1] and slot == allSlot[-1]:
                        singleChanInSeg[-1] = " "
                        singleChanInSeg.append(" ")
                    else:
                        singleChanInSeg.append("x")
                else:
                    singleChanInSeg.append("x")
                allSeg.append(seg)
                allResource.append(rsrcName)
        return singleChanInSeg

    @staticmethod
    def _getLastChanInSlotSeg(params):
    # returns 2 dim array of [slot][seg] to contain the last chan of the provided pin list
    # of that slot and seg
        allResource = []
        maxSeg, maxSlot = 3, 22
        lastChanInSlotSeg = [['' for x in range(maxSeg)] for y in range(maxSlot)]
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in allResource:
                lastChanInSlotSeg[slot][seg] = chan
        return lastChanInSlotSeg

    @staticmethod
    def _getLastChanInSlot(params):
    # returns 1 dim array of [slot] to contain the last chan of the provided pin list
    # in that slot
        allResource = []
        maxSlot = 22
        lastChanInSlot = ['' for y in range(maxSlot)]
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in allResource:
                lastChanInSlot[slot] = chan
        return lastChanInSlot

    @staticmethod
    def dig(params):
        '''Provides access to registers and controls for the digitizers of the wdsp_dig instrument.\n\nCan peek, poke, load or save the ADC internal registers.\nCan reset the dig subsystem.\nCan prepare the digitizer for a capture.\nCan start a capture.\nCan load the digitzer SODIMM memory with values, or dump the values already in memory to the console, a file, or a plot.\nCan control logging of trigger related events and display logged events.\n\nTo see a list of commands call wdspd dig help -v\nwdspd dig help -vv will give an example of each command\'s usage.\nwdspd dig help -vvv will give more detailed information on each command\n'''

    @staticmethod
    def _getChipMode(val):
        chipMode = int(val) & 0xf
        if chipMode == 3:
            return 4
        else:
            return chipMode

    @staticmethod
    def _getNumConverters(val):
        if val == 0:
            return 1
        elif val == 1:
            return 2
        elif val == 3:
            return 4
        elif val == 7:
            return 8
        else: # never get here
            return 0

    @staticmethod
    def _getRangeVppd(val):
        retVal = 0
        if val == 0:
            retVal = 2.04
        elif val == 8:
            retVal = 1.13
        elif val == 9:
            retVal = 1.25
        elif val == 13:
            retVal = 1.7
        elif val == 14:
            retVal = 1.81
        elif val == 15:
            retVal = 1.93
        else:
            # should never get here
            retVal = 0
        return retVal

    @staticmethod
    def _getPatGenRate(val):
        retVal = 0
        if val == 0:
            return 1
        elif val == 1:
            return 32
        elif val == 2:
            return 64
        elif val == 3:
            return 128
        return retVal  # should never get here
        
    @staticmethod
    def _getPatGenRateAux(val):
        retVal = 0
        if val == 1:
            return 2
        elif val == 2:
            return 4
        elif val == 3:
            return 8
        elif val == 4:
            return 16
        elif val == 5:
            return 256
        elif val == 6:
            return 512
        elif val == 7:
            return 1024
        return retVal  # should never get here
        
    @staticmethod
    def _getFIR(reg, chan):
        old_val = WdspDIG._getCurrentChannelStr(reg)
        WdspDIG._setChan(chan, reg)
        val = reg.read(regaddr._DDC_FILTER_MODE_ADR_) & WdspDIG._DDC_FILTER_MODE_WIDTH_
        WdspDIG._setChan(old_val, reg) # revert channel select
        return val 

    @staticmethod
    def _getFIR_str(reg, chan):
        val = WdspDIG._getFIR(reg, chan)
        return str(val) + '(' + WdspDIG._DDC_FILTER_MODE_NAMES_[val] + ')'

    @staticmethod
    def _getGain(filt, reg):
        val = reg.read(regaddr._P_FILT_GAIN_ADR_)
        if filt == 'x':
            val = val & WdspDIG._P_FILT_X_GAIN_WIDTH_ >> WdspDIG._P_FILT_X_OFFSET_
        else: # filt = 'y'
            val = val & WdspDIG._P_FILT_Y_GAIN_WIDTH_ >> WdspDIG._P_FILT_Y_OFFSET_
        return WdspDIG._P_FILT_GAIN_[val]

    @staticmethod
    def _getGainStr(filt, reg):
        return (str(WdspDIG._getGain(filt, reg)) + " dB")

    @staticmethod
    def _getCurrentChannelStr(reg):
        val = WdspDIG._getCurrentChannel(reg)
        if val & WdspDIG._DDC_CHAN_1_SELECT_:
            return '1'
        else:
            return '2'

    @staticmethod
    def _checkFirstDdcRegister(val, complex_to_real_enable):
        if complex_to_real_enable is True: # should never happen
            index = 0
        else:
            index = 1
        val = val & WdspDIG._DDC_DECIMATION_WIDTH_
        return WdspDIG._DDC_DECIMATION_FIRST_REG_VALUES_[val][index]

    @staticmethod
    def _checkSecondDdcRegister(reg, adr, complex_to_real_enable):
        if complex_to_real_enable is True: # should never happen
            index = 0
        else:
            index = 1
        val = reg.read(adr)
        val = val >> WdspDIG._DDC_DECIMATION_OFFSET_SECOND_REGISTER_
        val = val & WdspDIG._DDC_DECIMATION_WIDTH_SECOND_REGISTER_
        return WdspDIG._DDC_DECIMATION_SECOND_REG_VALUES_[val][index]

    @staticmethod
    def _getDecimation(reg, ddc):
        whichadrs = WdspDIG._DDC_ADRS_[ddc]
        val = reg.read(whichadrs[0])
        complex_to_real_enable = val & WdspDIG._DDC_DECIMATION_COMPLEX_REAL_ENABLE_ != 0
        if val & WdspDIG._DDC_DECIMATION_WIDTH_ is WdspDIG._DDC_DECIMATION_CHECK_SECOND_REGISTER_:
            return WdspDIG._checkSecondDdcRegister(reg, whichadrs[1], complex_to_real_enable)
        else:
            return WdspDIG._checkFirstDdcRegister(val, complex_to_real_enable)

    @staticmethod
    def _getDecimationStr(reg, ddc):
        return str(WdspDIG._getDecimation(reg, ddc))

    @staticmethod
    def _getDecimationAdc(val):
        decimationAdc = val & 0xf80

    @staticmethod
    def _getConverterRate(slot):
        # get converterRate
        regKayak = WdspCommon._getKayak(slot)
        WdspDIG._checkWait(regKayak) # if busy, wait ~10ms
        regKayak.write("KAYAK.CLK_DDS_CSR_Kayak", ((3 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)) # select dig dds
        WdspDIG._checkWait(regKayak) # if busy, wait ~10ms
        regKayak.write("KAYAK.CLK_DDS_INS_Kayak", ((0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW | KAYAK.CLK_DDS_INS_Kayak_RW_WE)) # select freq tuning word
        WdspDIG._checkWait(regKayak) # if busy, wait ~10ms
        data0 = int(regKayak.read("KAYAK.CLK_DDS_DATA0_Kayak") & KAYAK.CLK_DDS_DATA0_Kayak_DAT)
        data1 = int(regKayak.read("KAYAK.CLK_DDS_DATA1_Kayak") & KAYAK.CLK_DDS_DATA1_Kayak_DAT)
        data2 = int(regKayak.read("KAYAK.CLK_DDS_DATA2_Kayak") & KAYAK.CLK_DDS_DATA2_Kayak_DAT)
        data3 = int(regKayak.read("KAYAK.CLK_DDS_DATA3_Kayak") & KAYAK.CLK_DDS_DATA3_Kayak_DAT)
        digFTW = ((data3 << 48) | (data2 << 32) | (data1 << 16) | data0)
        digConverterClock = digFTW/WdspDIG._DIG_FACTOR_
        if digConverterClock == 0:
            print ("***Error***: got %s for the dig converter clock\nCheck if Kayak FW is loaded." % (digConverterClock))
        return digConverterClock

    @staticmethod
    def _setConverterRate(slot, digFTW):
        regKayak = WdspCommon._getKayak(slot)
        regKayak.write("KAYAK.CLK_DDS_CSR_Kayak", ((3 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)) # select dig dds
        data0 = int(digFTW) & KAYAK.CLK_DDS_DATA0_Kayak_DAT
        data1 = (int(digFTW) >> 16) & KAYAK.CLK_DDS_DATA1_Kayak_DAT
        data2 = (int(digFTW) >> 32) & KAYAK.CLK_DDS_DATA2_Kayak_DAT
        data3 = (int(digFTW) >> 48) & KAYAK.CLK_DDS_DATA3_Kayak_DAT
        regKayak.write("KAYAK.CLK_DDS_DATA0_Kayak", data0)
        regKayak.write("KAYAK.CLK_DDS_DATA1_Kayak", data1)
        regKayak.write("KAYAK.CLK_DDS_DATA2_Kayak", data2)
        regKayak.write("KAYAK.CLK_DDS_DATA3_Kayak", data3)
        regKayak.write("KAYAK.CLK_DDS_INS_Kayak", ((0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW_WE))

    @staticmethod
    def _getTotalDecimation(reg, regAdc):
        decimationReadAdcA = regAdc.read(regaddr._CHIP_DECIMATION_ADR_) & WdspDIG._CHIP_DECIMATION_WIDTH_
        decimationAdcA = WdspDIG._CHIP_DECIMATION_RATIOS_[decimationReadAdcA]
        decimationFpgaARead = 1 << (reg.read(SAIL.DIG_DSP) & SAIL.DIG_DSP_FPGA_DSP_DECIM) >> SAIL.DIG_DSP_FPGA_DSP_DECIM_OFFSET
        if decimationAdcA != 1:
            decimationAdcA = WdspDIG._getDecimation(regAdc, 0) # DDC0
        #print ("Enter _getTotalDecimation decimationAdcA = %s decimationFpgaARead = %s"%(decimationAdcA, decimationFpgaARead))
            
        status, decimationTotalA = WdspDIG._validDecimationBlockVal(decimationAdcA, decimationFpgaARead)
        if status is False:
            return -1
        return decimationTotalA

    @staticmethod
    def _displayXYCoeff(regAdc, chan):
        chanStr = ""
        chanNum = '1'
        chan = int(chan)
        if (chan == 1) or (chan == 3):
            chanStr = "I"
            chanNum = '1'
        else:
            chanStr = "Q"
            chanNum = '2'
        addrListXCoeffDict = []
        addrListYCoeffDict = []
        for addr, value in WdspDIG._SORTED_X_COEFF_DICT_:
            addrListXCoeffDict.append(addr)
        for addr, value in WdspDIG._SORTED_Y_COEFF_DICT_:
            addrListYCoeffDict.append(addr)
        print ("%32s%-s %-s %-s%s %s" % ("", "Chan", chan, "Programmable Filter X", chanStr, "Coefficient 0 - 47"))
        for index, addr in enumerate(addrListXCoeffDict):
            if index >= 12:
                break
            val = regAdc.read(addr) & WdspDIG._COEFF_WIDTH_
            addr2 = addrListXCoeffDict[index+12]
            val2 = regAdc.read(addr2) & WdspDIG._COEFF_WIDTH_
            addr3 = addrListXCoeffDict[index+24]
            val3 = regAdc.read(addr3) & WdspDIG._COEFF_WIDTH_
            addr4 = addrListXCoeffDict[index+36]
            val4 = regAdc.read(addr4) & WdspDIG._COEFF_WIDTH_
            if val != WdspDIG._X_COEFF_DICT_[addr][0]:
                WdspDIG._X_COEFF_DICT_[addr][1] = "<-->"
            else:
                WdspDIG._X_COEFF_DICT_[addr][1] = ""
            if val2 != WdspDIG._X_COEFF_DICT_[addr2][0]:
                WdspDIG._X_COEFF_DICT_[addr2][1] = "<-->"
            else:
                WdspDIG._X_COEFF_DICT_[addr2][1] = ""
            if val3 != WdspDIG._X_COEFF_DICT_[addr3][0]:
                WdspDIG._X_COEFF_DICT_[addr3][1] = "<-->"
            else:
                WdspDIG._X_COEFF_DICT_[addr3][1] = ""
            if val4 != WdspDIG._X_COEFF_DICT_[addr4][0]:
                WdspDIG._X_COEFF_DICT_[addr4][1] = "<-->"
            else:
                WdspDIG._X_COEFF_DICT_[addr4][1] = ""
            print ("%-6s %-5s %-4s %-7s %-2s %-6s %-5s %-4s %-7s %-2s %-6s %-5s %-4s %-7s %-2s %-6s %-5s %-4s %-7s" % ("{:#06x}".format(addr), "{:#04x}".format(val), WdspDIG._X_COEFF_DICT_[addr][1], WdspDIG._X_COEFF_DICT_[addr][2], "| ", "{:#06x}".format(addr2), "{:#04x}".format(val2), WdspDIG._X_COEFF_DICT_[addr2][1], WdspDIG._X_COEFF_DICT_[addr2][2], "| ", "{:#06x}".format(addr3), "{:#04x}".format(val3), WdspDIG._X_COEFF_DICT_[addr3][1], WdspDIG._X_COEFF_DICT_[addr3][2], "| ", "{:#06x}".format(addr4), "{:#04x}".format(val4), WdspDIG._X_COEFF_DICT_[addr4][1], WdspDIG._X_COEFF_DICT_[addr4][2]))
        print ()
        print ("%32s%-s %-s %-s%s %s" % ("", "Chan", chan, "Programmable Filter Y", chanStr, "Coefficient 0 - 47"))
        for index, addr in enumerate(addrListYCoeffDict):
            if index >= 12:
                break
            val = regAdc.read(addr) & WdspDIG._COEFF_WIDTH_
            addr2 = addrListYCoeffDict[index+12]
            val2 = regAdc.read(addr2) & WdspDIG._COEFF_WIDTH_
            addr3 = addrListYCoeffDict[index+24]
            val3 = regAdc.read(addr3) & WdspDIG._COEFF_WIDTH_
            addr4 = addrListYCoeffDict[index+36]
            val4 = regAdc.read(addr4) & WdspDIG._COEFF_WIDTH_
            if val != WdspDIG._Y_COEFF_DICT_[addr][0]:
                WdspDIG._Y_COEFF_DICT_[addr][1] = "<-->"
            else:
                WdspDIG._Y_COEFF_DICT_[addr][1] = ""
            if val2 != WdspDIG._Y_COEFF_DICT_[addr2][0]:
                WdspDIG._Y_COEFF_DICT_[addr2][1] = "<-->"
            else:
                WdspDIG._Y_COEFF_DICT_[addr2][1] = ""
            if val3 != WdspDIG._Y_COEFF_DICT_[addr3][0]:
                WdspDIG._Y_COEFF_DICT_[addr3][1] = "<-->"
            else:
                WdspDIG._Y_COEFF_DICT_[addr3][1] = ""
            if val4 != WdspDIG._Y_COEFF_DICT_[addr4][0]:
                WdspDIG._Y_COEFF_DICT_[addr4][1] = "<-->"
            else:
                WdspDIG._Y_COEFF_DICT_[addr4][1] = ""
            print ("%-6s %-5s %-4s %-7s %-2s %-6s %-5s %-4s %-7s %-2s %-6s %-5s %-4s %-7s %-2s %-6s %-5s %-4s %-7s" % ("{:#06x}".format(addr), "{:#04x}".format(val), WdspDIG._Y_COEFF_DICT_[addr][1], WdspDIG._Y_COEFF_DICT_[addr][2], "| ", "{:#06x}".format(addr2), "{:#04x}".format(val2), WdspDIG._Y_COEFF_DICT_[addr2][1], WdspDIG._Y_COEFF_DICT_[addr2][2], "| ", "{:#06x}".format(addr3), "{:#04x}".format(val3), WdspDIG._Y_COEFF_DICT_[addr3][1], WdspDIG._Y_COEFF_DICT_[addr3][2], "| ", "{:#06x}".format(addr4), "{:#04x}".format(val4), WdspDIG._Y_COEFF_DICT_[addr4][1], WdspDIG._Y_COEFF_DICT_[addr4][2]))
        print ()

    @staticmethod
    def _displayRegInfo(regAdc):
        # work in progress
        isGood = True
        addrListDigDict = []
        addrListDigLocalDict = []
        digLocalStringA = []
        digLocalStringB = []
        print ("%-40s %-2s %-41s" % ("ADC", "| ", "ADC"))
        print ("%-6s %-5s %-4s %-22s %-2s %-6s %-5s %-4s %-62s %-2s %-3s %-6s %-5s %-4s %-20s" % ("Addr", "Value", "Flag", "Register", "| ", "Addr", "Value", "Flag", "Register", "| ", "ADC", "Addr", "Value", "Flag", "Register"))
        print ("%-6s %-5s %-4s %-22s %-2s %-6s %-5s %-4s %-62s %-2s %-3s %-6s %-5s %-4s %-20s" % ("-"*6, "-"*5, "-"*4, "-"*22, "| ", "-"*6, "-"*5, "-"*4, "-"*62, "| ", "-"*3, "-"*6, "-"*5, "-"*4, "-"*20))
        for addr, value in WdspDIG._SORTED_DIG_DICT_:
            addrListDigDict.append(addr)
        for addr, value in WdspDIG._SORTED_DIG_LOCAL_DICT_:
            addrListDigLocalDict.append(addr)

        # generate local adc reg for chan A
        for index, addr in enumerate(addrListDigLocalDict):
            val = regAdc.read(addr) & 0xff
            if val != WdspDIG._DIG_LOCAL_DICT_[addr][0]:
                WdspDIG._DIG_LOCAL_DICT_[addr][1] = "<-->"
            digLocalStringA.append("%-3s %-6s %-5s %-4s %-20s" % ("A", "{:#06x}".format(addr), "{:#04x}".format(val), WdspDIG._DIG_LOCAL_DICT_[addr][1], WdspDIG._DIG_LOCAL_DICT_[addr][2]))
        # generate local adc reg for chan B
        for index, addr in enumerate(addrListDigLocalDict):
            val = regAdc.read(addr) & 0xff
            if val != WdspDIG._DIG_LOCAL_DICT_[addr][0]:
                WdspDIG._DIG_LOCAL_DICT_[addr][1] = "<-->"
            digLocalStringB.append("%-3s %-6s %-5s %-4s %-20s" % ("B", "{:#06x}".format(addr), "{:#04x}".format(val), WdspDIG._DIG_LOCAL_DICT_[addr][1], WdspDIG._DIG_LOCAL_DICT_[addr][2]))

        for index, addr in enumerate(addrListDigDict):
            if index >= 28:
                break
            val = regAdc.read(addr) & 0xff
            if addr == 0x128:
                upperBits = (val & 0xf0) >> 4
                lowerBits = (val & 0xf)
                if (upperBits > 8): # expected values are 0-8
                    WdspDIG._DIG_DICT_[addr][1] = "<-->"
                if (lowerBits > 0) & (lowerBits < 8): # expected values are 0 or 8-15
                    WdspDIG._DIG_DICT_[addr][1] = "<-->"
            elif addr == 0x12A:
                if val == 0x0:
                    WdspDIG._DIG_DICT_[addr][1] = "<-->"
            elif val != WdspDIG._DIG_DICT_[addr][0]:
                WdspDIG._DIG_DICT_[addr][1] = "<-->"
                isGood = False
            if index < 26:
                addr2 = addrListDigDict[index+28]
            val2 = regAdc.read(addr2) & 0xff
            if val2 != WdspDIG._DIG_DICT_[addr2][0]:
                WdspDIG._DIG_DICT_[addr2][1] = "<-->"
                isGood = False
            if index < 13:
                print ("%-6s %-5s %-4s %-22s %-2s %-6s %-5s %-4s %-62s %-2s %-40s" % ("{:#06x}".format(addr), "{:#04x}".format(val), WdspDIG._DIG_DICT_[addr][1], WdspDIG._DIG_DICT_[addr][2], "| ", "{:#06x}".format(addr2), "{:#04x}".format(val2), WdspDIG._DIG_DICT_[addr2][1], WdspDIG._DIG_DICT_[addr2][2], "| ", digLocalStringA[index]))
            elif index == 13:
                print ("%-6s %-5s %-4s %-22s %-2s %-6s %-5s %-4s %-62s %-2s" % ("{:#06x}".format(addr), "{:#04x}".format(val), WdspDIG._DIG_DICT_[addr][1], WdspDIG._DIG_DICT_[addr][2], "| ", "{:#06x}".format(addr2), "{:#04x}".format(val2), WdspDIG._DIG_DICT_[addr2][1], WdspDIG._DIG_DICT_[addr2][2], "| "))
            elif index < 26:
                print ("%-6s %-5s %-4s %-22s %-2s %-6s %-5s %-4s %-62s %-2s %-40s" % ("{:#06x}".format(addr), "{:#04x}".format(val), WdspDIG._DIG_DICT_[addr][1], WdspDIG._DIG_DICT_[addr][2], "| ", "{:#06x}".format(addr2), "{:#04x}".format(val2), WdspDIG._DIG_DICT_[addr2][1], WdspDIG._DIG_DICT_[addr2][2], "| ", digLocalStringB[index-14]))
            elif index == 26:
                print ("%-6s %-5s %-4s %-22s %-2s %-6s %-5s %-4s %-62s %-2s %-40s" % ("{:#06x}".format(addr), "{:#04x}".format(val), WdspDIG._DIG_DICT_[addr][1], WdspDIG._DIG_DICT_[addr][2], "| ", "", "", "", "", "| ", digLocalStringB[index-14]))
            else:
                print ("%-6s %-5s %-4s %-22s %-2s %-6s %-5s %-4s %-62s" % ("{:#06x}".format(addr), "{:#04x}".format(val), WdspDIG._DIG_DICT_[addr][1], WdspDIG._DIG_DICT_[addr][2], "| ", "", "", "", ""))
        if isGood:
            print ("%s" % ("All ADC registers are at the correct init state"))
        print ()
        pass

    @staticmethod
    def _chipModeVal(reg):
        val = reg.read(regaddr._DDC_CHIP_MODE_ADR_) & WdspDIG._DDC_CHIP_MODE_WIDTH_
        return val

    @staticmethod
    def _ddcJesdParamM(reg):
        val = reg.read(regaddr._JESD_PARAM_M_) & WdspDIG._JESD_PARAM_M_WIDTH_
        return WdspDIG._JESD_PARAM_M_VALS_[val]

    @staticmethod
    def _getVirtualConverterNumber(reg):
        val = WdspDIG._chipModeVal(reg)
        appModeVal = val & WdspDIG._DDC_APPLICATION_MODE_WIDTH_
        if appModeVal is WdspDIG._DDC_CHIP_MODE_FULL_BW_:
            return WdspDIG._ddcJesdParamM(reg)
        multiplier = 2 # complex so 2x the converters
        if (val >> WdspDIG._DDC_CHIP_MODE_Q_IGNORE_OFFSET_) & WdspDIG._DDC_CHIP_MODE_Q_IGNORE_:
            multiplier = 1 # real only
        val = val & WdspDIG._DDC_APPLICATION_MODE_WIDTH_
        return multiplier * WdspDIG._DDC_NUM_CONVERTERS_[val]

    @staticmethod
    def _getVirtualConverterStr(reg):
        virtualConverterStr = ""
        val = WdspDIG._chipModeVal(reg)
        appModeVal = val & WdspDIG._DDC_APPLICATION_MODE_WIDTH_
        if appModeVal is WdspDIG._DDC_CHIP_MODE_FULL_BW_:
            virtualConverterStr = "full BW"
        elif (val >> WdspDIG._DDC_CHIP_MODE_Q_IGNORE_OFFSET_) & WdspDIG._DDC_CHIP_MODE_Q_IGNORE_:
            virtualConverterStr = "I only"
        else:
            virtualConverterStr = "complex"
        virtualConverterNum = WdspDIG._getVirtualConverterNumber(reg)
        retVal = str(virtualConverterNum) + " (" + virtualConverterStr + ")"
        return retVal

    @staticmethod
    def _getFIR_header(reg, slot, seg):
        outStr = ''
        chan = WdspDIG._getCurrentChannelStr(reg)
        headerSelectIndex = 0
        chan = chan.upper()
        if chan == 'B':
            headerSelectIndex = 1

        firCode = WdspDIG._getFIR(reg, chan)
        if firCode is WdspDIG._FIR_CODE_BYPASS_: # no coeffecients for bypass mode
            return outStr
        elif firCode is WdspDIG._FIR_CODE_7_: # need to pay attention to headerSelectIndex
            outStr += ("%8s%8s%8s\n" % (WdspDIG._FIR_COEFFECIENT_HEADERS_BY_CODE_[firCode][0][headerSelectIndex]))
            outStr += ("filter coeff:%8s\n" % (WdspDIG._FIR_COEFFECIENT_HEADERS_BY_CODE_[firCode][2][0]))
            return outStr
        else:
            headerTable = WdspDIG._FIR_COEFFECIENT_HEADERS_BY_CODE_[firCode]
#            headerTable = '\t\t' + WdspDIG._FIR_COEFFECIENT_HEADERS_BY_CODE_[firCode][0][headerSelectIndex] + '\n'
#            headerTable += 'filter coeff:\t' + WdspDIG._FIR_COEFFECIENT_HEADERS_BY_CODE_[firCode][2][0] + '\n'
#            outStr += '\t'
            length = 1
            for everySet in headerTable:
                if len(everySet) > length:
                    length = len(everySet)
            repeat = False
            if length == 4:
                repeat = True

            outStr += ("%8s" % (""))
            for entry in headerTable[0]:
                eachStr = ('%-8s' % (entry))
                outStr += eachStr
                if repeat is True:
                    outStr += eachStr
            if headerTable[1][0] != '':
                outStr += ('%8s' % (""))
                for entry in headerTable[1]:
                    outStr += ('%-8s' % (entry))
            outStr += '\n'
            outStr += ('%8s' % (""))
            for entry in headerTable[2]:
                outStr += ('%-8s' % (entry))
#            outStr += '\n'
        return outStr

    @staticmethod
    def _getCoeffecients(reg, slot, seg, chan):
        firCodeA = WdspDIG._getFIR(reg, '1')
        firCodeB = WdspDIG._getFIR(reg, '2')
        if firCodeA in (WdspDIG._FIR_CODE_5_, WdspDIG._FIR_CODE_6_, WdspDIG._FIR_CODE_7_):
            if firCodeA is WdspDIG._FIR_CODE_5_:
                if firCodeB is not WdspDIG._FIR_CODE_5_:
                    print ("****Error****: I and Q modes must both be 5 (full complex 24-tap) but I mode is %s while Q mode is %s" %(str(firCodeA), str(firCodeB)))
                    return ''
            elif firCodeA is WdspDIG._FIR_CODE_6_:
                if firCodeA is not WdspDIG._FIR_CODE_2_:
                    print ("****Error****: if I mode is 6 (half complex 48-tap) Q mode must be 2 (single 48-tap) but I mode is %s, and Q mode is %s" %(str(firCodeA), str(firCodeB)))
                    return ''
            else: #mode 7
                if firCodeB is not WdspDIG._FIR_CODE_BYPASS:
                    print ("****Error****: if I mode is 7 (96-tap) Q mode must be 0 (bypass) but I mode is %s, and Q mode is %s" %(str(firCodeA), str(firCodeB)))
                    return ''
        firTable = WdspDIG._FIR_NUM_OF_COEFFS_[firCodeA]
        funcName = '_getCode' + str(firCodeA) + 'Coeffecients'
        if firCodeA == 2:
            return WdspDIG.__dict__[funcName].__func__(reg, firTable, slot, chan)
        return WdspDIG.__dict__[funcName].__func__(reg, firTable, slot)

    @staticmethod
    def _retrieveCValues(reg, adrs):
        vals = []
        for adr in adrs:
            currentVal = reg.read(adr)
            vals.append(currentVal)
        retVals = []
        i = 0
        for val in vals:
            if i % 2 == 0:
                retVals.append(WdspDIG._COEFF_WIDTH_ & val)
            else:
                interVal = (val >> WdspDIG._COEFF_2_OFFSET) & WdspDIG._COEFF_WIDTH_
                retVals[i] |= (interVal << WdspDIG._COEFF_2_OFFSET)
                i = i + 1
        return retVals

    @staticmethod
    def _retrieveC2Values(reg, adrs):
        vals = []
        for adr in adrs[::2]:
            currentVal = int(reg.read(adr) | (reg.read(adr+1) << 8))
            vals.append(currentVal)
#        retVals = []
#        i = 0
#        for val in vals:
#            if i % 2 == 0:
#                retVals.append(WdspDIG._COEFF_C2_WIDTH_ & val)
#            else:
#                interVal = (val >> WdspDIG._COEFF_2_OFFSET) & WdspDIG._COEFF_C2_WIDTH_
#                retVals[i] |= (interVal << WdspDIG._COEFF_2_OFFSET)
#                i = i + 1
#        return retVals
        return vals

    @staticmethod
    def _getCode0Coeffecients(reg, firTable, slot):
        numValues = 1
        xGainRead = WdspDIG._getGainStr('x', reg)
        yGainRead = WdspDIG._getGainStr('y', reg)
        print ("%-25s %-s" % ("Prog FIR filter config:", "0 (bypassed)"))
        print ("%-25s X=%-10s Y=%-10s" % ("FIR gain:", xGainRead, yGainRead))
        print ()
        return None

    @staticmethod
    def _getCode1Coeffecients(reg, firTable, slot):
        # go to 24, device selection 1 and 2
        numValues = firTable[0]
        old_val = WdspDIG._getCurrentChannelStr(reg)
        WdspDIG._setChan('1', slot) # get I components (first column)
        i_values = WdspDIG._retrieveCValues(reg, WdspDIG._FIR_ADRS_[0])
        WdspDIG._setChan('2', slot) # get Q components (second column)
        q_values = WdspDIG._retrieveCValues(reg, WdspDIG._FIR_ADRS_[0])
        WdspDIG._setChan(old_val, slot)
        return WdspDIG._stringify(numValues, i_values, q_values)

    @staticmethod
    def _getCode2Coeffecients(reg, firTable, slot, chan):
        # go to 48, device selection 1 and 2
        numValues = firTable[0]
        adrs = WdspDIG._FIR_ADDRS_[0]
        adrs.extend(WdspDIG._FIR_ADDRS_[1])
        regAdcA = WdspCommon._getDigAdcChan(slot, int(chan))
        i_values = WdspDIG._retrieveC2Values(regAdcA, adrs)
        regAdcB = WdspCommon._getDigAdcChan(slot, int(chan)+1)
        q_values = WdspDIG._retrieveC2Values(regAdcB, adrs)
        return WdspDIG._stringify(numValues, i_values, q_values)

    @staticmethod
    def _getCode4Coeffecients(reg, firTable, slot):
        # go to 24 for x, then again for y, device selection 1 and 2
        numValues = firTable[0]
        old_val = WdspDIG._getCurrentChannelStr(reg)
        WdspDIG._setChan('1', slot) # get I components (first and second column)
        xi_values = WdspDIG._retrieveCValues(reg, WdspDIG._FIR_ADRS_[0])
        yi_values = WdspDIG._retrieveCValues(reg, WdspDIG._FIR_ADRS_[1])
        WdspDIG._setChan('2', slot) # get Q components (third and fourth column)
        xq_values = WdspDIG._retrieveCValues(reg, WdspDIG._FIR_ADRS_[0])
        yq_values = WdspDIG._retrieveCValues(reg, WdspDIG._FIR_ADRS_[1])
        WdspDIG._setChan(old_val, slot)
        return WdspDIG._stringify(numValues, xi_values, yi_values, xq_values, yq_values)

#    @staticmethod
#    def _getCode5Coeffecients(reg, firTable, slot):
#        # same as code 4
#        return WdspDIG._getCode4Coeffecients(reg, firTable, slot)

#    @staticmethod
#    def _getCode6Coeffecients(reg, firTable, slot):
#        standardCode2Out = WdspDIG._getCode2Coeffecients(reg, firTable, slot)
#        standardCode2Out += '\ndelay taps        '
#        reg = WdspDIG._getDig(slot)
#        tapped_delay = reg.read(WdspDIG._FIR_DELAY_ADR_)
#        standardCode2Out += str(tapped_delay)
#        return standardCode2Out

#    @staticmethod
#    def _getCode7Coeffecients(reg, firTable, slot):
#        numValues = firTable[0]
#        old_val = WdspDIG._getCurrentChannelStr(reg)
#        WdspDIG._setChan('1', slot)
#        adrs = WdspDIG._FIR_ADRS_[0]
#        adrs.extend(WdspDIG._FIR_ADRS_[1])
#        values = WdspDIG._retrieveCValues(reg, adrs)
#        WdspDIG._setChan('2', slot)
#        values.extend(WdspDIG._retrieveCValues(reg, adrs))
#        WdspDIG._setChan(old_val, slot)
#        return WdspDIG._stringify(numValues, values)

    @staticmethod
    def _stringify(numValues, vals1, vals2=None, vals3=None, vals4=None):
        outStr = ''
        for index in range(numValues):
            outStr += ("%-8s" % (str(index)))
#            outStr += ("%-8s" % (""))
            outStr += ("%-8s" % (str(vals1[index])))
            setOfLists = (vals2, vals3, vals4)
            for elem in setOfLists:
                if elem is not None:
                    outStr += ("%-8s" % (str(elem[index])))
            outStr += '\n'
        return outStr

    @staticmethod
    def display(params):
        """display\n\nDisplay a report of the digitizer status.\nUsing the -v option will cause the report to also contain info about ADC registers, X and Y coefficient registers\n"""
        if 'reorder' in params['args']:
            params['args'].remove("display")
            WdspDIG._reorderDisplay(params)
            return True
        elif 'triggerlog' in params['args']:
            params['args'].remove("display")
            WdspDIG._triggerlogDisplay(params)
            return True
        elif 'trigger' in params['args']:
            params['args'].remove("display")
            WdspDIG._triggerDisplay(params)
            return True

        ### Declare items to be used to avoid crash due to undefined items ###
        overrangeStatusA = "?"
        overrangeStatusB = "?"
        armEnableWarningA = False
        armEnableWarningB = False
        capCountA = 0
        capCountB = 0
        capSamplesA = 0
        capSamplesB = 0
        capStartAdrA = 0
        capStartAdrB = 0
        chanA = None
        chanB = None
        chipDecimation = 0
        ddc0DecimationStr = "N/A"
        ddc0GainStr = "N/A"
        ddc0InputStr = "N/A"
        ddc0InputTypeStr = "N/A"
        ddc0ModeStr = "N/A"
        ddc0NcoFreqStr = "N/A"
        ddc0OverrangeStr = "N/A"
        ddc1DecimationStr = "N/A"
        ddc1GainStr = "N/A"
        ddc1InputStr = "N/A"
        ddc1InputTypeStr = "N/A"
        ddc1ModeStr = "N/A"
        ddc1NcoFreqStr = "N/A"
        ddc1OverrangeStr = "N/A"
        ddc2DecimationStr = "N/A"
        ddc2GainStr = "N/A"
        ddc2InputStr = "N/A"
        ddc2InputTypeStr = "N/A"
        ddc2ModeStr = "N/A"
        ddc2NcoFreqStr = "N/A"
        ddc2OverrangeStr = "N/A"
        ddc3DecimationStr = "N/A"
        ddc3GainStr = "N/A"
        ddc3InputStr = "N/A"
        ddc3InputTypeStr = "N/A"
        ddc3ModeStr = "N/A"
        ddc3NcoFreqStr = "N/A"
        ddc3OverrangeStr = "N/A"
        decimationAdcA = 0
        decimationAdcB = 0
        decimationFpgaA = 0
        decimationFpgaB = 0
        decimationTotalA = 0
        decimationTotalB = 0
        digStatusA = "N/A"
        digStatusB = "N/A"
        envPwrDecimalA = 0
        envPwrDecimalB = 0
        envPwrDecimalTotalA = 0
        envPwrDecimalTotalB = 0
        envPwrDecimationStrA = "N/A"
        envPwrDecimationStrB = "N/A"
        envPwrHoldoffA = 0
        envPwrHoldoffB = 0
        envPwrRawValueA = array('i', [0,0,0])
        envPwrRawValueAvgA = 0
        envPwrRawValueAvgB = 0
        envPwrRawValueB = array('i', [0,0,0])
        envPwrWindowA = 0
        envPwrWindowB = 0
        envTrigConnectA = "N/A"
        envTrigConnectB = "N/A"
        eqFirConfigA = 0
        eqFirConfigB = 0
        eqFirGainA = 0
        eqFirGainB = 0
        fastDetectEnableAdcA = "N/A"
        fastDetectEnableAdcB = "N/A"
        fdDwellDurationA = 0
        fdDwellDurationB = 0
        fdDwellDurationSecA = 0
        fdDwellDurationSecB = 0
        fdDwellDurationSecStrA = "N/A"
        fdDwellDurationSecStrB = "N/A"
        fdDwellDurationStrA = "N/A"
        fdDwellDurationStrB = "N/A"
        fdLowerThresholdA = 0
        fdLowerThresholdB = 0
        fdUpperThresholdA = 0
        fdUpperThresholdB = 0
        filterWindow1A = 0
        filterWindow1B = 0
        filterWindow2A = 0
        filterWindow2B = 0
        forceFastDetectAdcA = "N/A"
        forceFastDetectAdcB = "N/A"
        forceFDStateAdcA = 0
        forceFDStateAdcB = 0
        fpgaClkDiv = 0
        gpioFastDetectAdcA = "N/A"
        gpioFastDetectAdcB = "N/A"
        loopCountCurrentA = 0
        loopCountCurrentB = 0
        loopCountRequiredA = 0
        loopCountRequiredB = 0
        modeA = "N/A"
        modeB = "N/A"
        ncoA = "N/A"
        ncoARead = None
        ncoB = "N/A"
        ncoBRead = None
        ddcA = "off"
        ddcB = "off"
        numDDC = 0
        pinNameA = None
        pinNameB = None
        pinSiteA = 0
        pinSiteB = 0
        rangeVppdA = 0
        rangeVppdB = 0
        sampleRateA = 0
        sampleRateB = 0
        stopEnableWarningA = False
        stopEnableWarningB = False
        syncBusSourceWarningA = False
        syncBusSourceWarningB = False
        thresLevel1A = 0
        thresLevel1B = 0
        thresLevel2A = 0
        thresLevel2B = 0
        trigDelayA = 0
        trigDelayB = 0
        triggerEdgeA = "N/A"
        triggerEdgeB = "N/A"
        trigSourceA = 0
        trigSourceB = 0
        utpAverageA = 0
        utpAverageB = 0
        utpPeriodA = 0
        utpPeriodB = 0
        utpSyncA = 0
        utpSyncB = 0
        virtualConverterStr = "N/A"        
        testByPassA = "Disable"
        testByPassB = "Disable"
        block2BypassA = "Disable"
        block2BypassB = "Disable"
        patGenEnableA = "False"
        patGenEnableB = "False"
        patGenSyncA = "Disable"
        patGenSyncB = "Disable"
        patGenRateA = 0
        patGenRateB = 0
        testRampGenA = "Disable"
        testRampGenB = "Disable"
        testDDSEnableA = "False"
        testDDSEnableB = "False"
        testDDSFreqA = "N/A"
        testDDSFregB = "N/A"
        downSampleA = 0
        csaA = "off"
        ddcFreqA = 0
        tuneHA = 0
        tuneLA = 0
        ddcTestEnA = "off"
        ddcDbgEnA = "off"
        downSampleB = 0
        csaB = "off"
        ddcFreqB = 0
        tuneHB = 0
        tuneLB = 0        
        ddcTestEnB = "off"
        ddcDbgEnB = "off"
        gain6dBA = "Off"
        adcInputA = "No"
        fpgaInputA = "No"
        fpgaOutputA = "No"        
        gain6dBB = "Off"
        adcInputB = "No"
        fpgaInputB = "No"
        fpgaOutputB = "No"
        mod2cap = 0
        
        completedResource = []
        completedItems = []
        completedXYResource = []
        completedXYItems = []

        isDmdx = is_dmdx()

        for slot, seg in  params.pins.units:
            chanA = None
            chanB = None
            pinNameA = None
            pinNameB = None
            _item = "Slot" + str(slot) + ".AD9689Seg" + str(seg)
            if _item not in completedItems:
                for slotInner, segInner, chan, pin in  params.pins.pinContext:
                    if (slotInner == slot) and (segInner == seg):
                        rsrcName = pin.resourceName[:-2]
                        if rsrcName not in completedResource:
                            chanNum = rsrcName[-1:]
                            reg = getRegister()
                            reg.setResource(getResource(pin))
                            regAdc = WdspCommon._getDigAdcChan(slot, chan)    # Denise change from segInner to chan
                            regHmc = WdspCommon._getDigHmc(slot)
                            regKayak = WdspCommon._getKayak(slot)
                            regCpin = WdspCommon._getCpin(slot)
                            
                            QPLL = WdspDIG._getQpll(reg)                         
                            digStatusRead = reg.read(SAIL.DIG_STATUS)
                            digCapStatusRead = (digStatusRead & SAIL.DIG_STATUS_CAPTURE_STATE) >> SAIL.DIG_STATUS_CAPTURE_STATE_OFFSET
                            adcInput = (digStatusRead & SAIL.DIG_STATUS_ADC_OVERRANGE) >> SAIL.DIG_STATUS_ADC_OVERRANGE_OFFSET
                            sailStatusRead = reg.read(SAIL.SAIL_STATUS)
                            overrangeStatus = (sailStatusRead & SAIL.SAIL_STATUS_OVERRANGE_DETECTED) >> SAIL.SAIL_STATUS_OVERRANGE_DETECTED_OFFSET  
                            mod2cap = (sailStatusRead & SAIL.SAIL_STATUS_MOD2_CAPTURE_EN) >> SAIL.SAIL_STATUS_MOD2_CAPTURE_EN_OFFSET
                            digControlRead = reg.read(SAIL.DIG_CONTROL)
                            digDspRead = reg.read(SAIL.DIG_DSP)
                            fpgaInput = (digDspRead & SAIL.DIG_DSP_ADC_MAX_CODE_DETECTED) >> SAIL.DIG_DSP_ADC_MAX_CODE_DETECTED_OFFSET
                            fpgaOutput = (digDspRead & SAIL.DIG_DSP_GAIN_2X_OVF_UNF) >> SAIL.DIG_DSP_GAIN_2X_OVF_UNF_OFFSET
                            decimationFpgaRead = (digDspRead & SAIL.DIG_DSP_FPGA_DSP_DECIM) >> SAIL.DIG_DSP_FPGA_DSP_DECIM_OFFSET
                            envPwrDecimalRead = (digDspRead & SAIL.DIG_DSP_FPGA_PWR_DECIM) >> SAIL.DIG_DSP_FPGA_PWR_DECIM_OFFSET
                            digConverterClock = WdspDIG._getConverterRate(slot)
                            fpgaClkDiv = WdspDIG._getFpgaClkDiv(regHmc, seg)
                            rangeVppdRead = regAdc.read(regaddr._INPUT_FULL_SCALE_CONTROL_) & 0xF
                            fastDetectEnableRead = regAdc.read(regaddr._FAST_DETECT_CONTROL_) & 0xF

                            digSyncBusRead = reg.read(SAIL.DIG_SYNC_BUS)
                            trgStartSelRead = regKayak.read(KAYAK.TRG_START_SEL_Kayak)
                            trgIntRcvRead = regKayak.read(KAYAK.TRG_INT_RCV_Kayak) & KAYAK.TRG_INT_RCV_Kayak_SEL
                            trgExtRcvRead = regKayak.read(KAYAK.TRG_EXT_RCV_Kayak) & KAYAK.TRG_EXT_RCV_Kayak_SEL
                            digTrgPosDelRead = reg.read(SAIL.DIG_TRG_POS_DEL) & SAIL.DIG_TRG_POS_DEL_VAL
                            digTrgNegDelRead = reg.read(SAIL.DIG_TRG_NEG_DEL) & SAIL.DIG_TRG_NEG_DEL_VAL
                            digPwrTrgCtl = reg.read(SAIL.DIG_PWR_TRG_CTL)
                            thresLevel1Read = (reg.read(SAIL.DIG_PWR_TRG_LVL1) & SAIL.DIG_PWR_TRG_LVL1_VAL) >> SAIL.DIG_PWR_TRG_LVL1_VAL_OFFSET
                            thresLevel2Read = (reg.read(SAIL.DIG_PWR_TRG_LVL2) & SAIL.DIG_PWR_TRG_LVL2_VAL) >> SAIL.DIG_PWR_TRG_LVL2_VAL_OFFSET
                            envPwrHoldoff = (reg.read(SAIL.DIG_PWR_HOLDOFF) & SAIL.DIG_PWR_HOLDOFF_VAL) >> SAIL.DIG_PWR_HOLDOFF_VAL_OFFSET
                            envPwrWindow = (reg.read(SAIL.DIG_PWR_WINDOW) & SAIL.DIG_PWR_WINDOW_VAL) >> SAIL.DIG_PWR_WINDOW_VAL_OFFSET

                            decimationReadAdc = regAdc.read(regaddr._CHIP_DECIMATION_ADR_) & WdspDIG._CHIP_DECIMATION_WIDTH_
                            decimationAdc = WdspDIG._CHIP_DECIMATION_RATIOS_[decimationReadAdc]
                            if decimationAdc != 1:
                                decimationAdc = WdspDIG._getDecimation(regAdc, 0) # DDC0
                            decimationFpga = 2**decimationFpgaRead
                            decimationTotal = decimationAdc * decimationFpga
                            #print ("AdcDecim = %s FpgaDecimState = %s FpgaDecim = %s totalDecim = %s" %(decimationAdc, decimationFpgaRead, decimationFpga, decimationTotal))
                            capStartAdrRead = reg.read(SAIL.DIG_CAPTURE_ADR) & SAIL.DIG_CAPTURE_ADR_VAL
                            capSamplesRead = reg.read(SAIL.DIG_CAPTURE_SZ) & SAIL.DIG_CAPTURE_SZ_VAL
                            digNumAvgReqRead = reg.read(SAIL.DIG_NUM_AVG_REQ) & SAIL.DIG_NUM_AVG_REQ_VAL
                            digNumLoopsReqRead = reg.read(SAIL.DIG_NUM_LOOPS_REQ) & SAIL.DIG_NUM_LOOPS_REQ_VAL
                            digNumLoopsActRead = reg.read(SAIL.DIG_NUM_LOOPS_ACT) & SAIL.DIG_NUM_LOOPS_ACT_VAL
                            capCountRead = reg.read(SAIL.DIG_CAPTURE_CNT) & SAIL.DIG_CAPTURE_CNT_VAL
                            utpPeriodRead = reg.read(SAIL.DIG_UTP_PERIOD) & SAIL.DIG_UTP_PERIOD_VAL

                            digTestAuxRead = reg.read(SAIL.DIG_TEST_AUX)
                            testByPass = (digTestAuxRead & SAIL.DIG_TEST_AUX_PWR_MEASURE_TEST) >> SAIL.DIG_TEST_AUX_PWR_MEASURE_TEST_OFFSET
                            block2Bypass = (digTestAuxRead & SAIL.DIG_TEST_AUX_BLOCK2_BYPASS) >> SAIL.DIG_TEST_AUX_BLOCK2_BYPASS_OFFSET
                            patGenEnable = (digControlRead & SAIL.DIG_CONTROL_PATGEN_EN) >> SAIL.DIG_CONTROL_PATGEN_EN_OFFSET
                            patGenSync = (digControlRead & SAIL.DIG_CONTROL_PATGEN_SYNC) >> SAIL.DIG_CONTROL_PATGEN_SYNC_OFFSET
                            patGenRate = (digTestAuxRead & SAIL.DIG_TEST_AUX_PATGEN_RATE_EXT) >> SAIL.DIG_TEST_AUX_PATGEN_RATE_EXT_OFFSET
                            if patGenRate == 0:  # use SAIL.DIG_CONTROL_PATGEN_RATE 
                                patGenRate = WdspDIG._getPatGenRate((digControlRead & SAIL.DIG_CONTROL_PATGEN_RATE) >> SAIL.DIG_CONTROL_PATGEN_RATE_OFFSET)
                            else:
                                patGenRate = WdspDIG._getPatGenRateAux(patGenRate)
                            testRampGen = (digControlRead & SAIL.DIG_CONTROL_TEST_RAMP_EN) >> SAIL.DIG_CONTROL_TEST_RAMP_EN_OFFSET
                            testDDSEnable = (digControlRead & SAIL.DIG_CONTROL_TEST_DDS_EN) >> SAIL.DIG_CONTROL_TEST_DDS_EN_OFFSET                         
                            testDDSCtlPhaseInc = (reg.read(SAIL.DIG_TEST_DDS_CTL) & SAIL.DIG_TEST_DDS_CTL_PHASE_INC) >> SAIL.DIG_TEST_DDS_CTL_PHASE_INC_OFFSET
                            testDDSFreq = "N/A"
#                            print ("testDDSCtlPhaseInc = %s digConverterClock = %s fpgaClkDiv = %s" %(hex(testDDSCtlPhaseInc), digConverterClock, fpgaClkDiv))
#                            print ("2**30 = %s" %(2**30))
#                            print ("testDDSCtlPhaseInc / 2**30 = %-11s" %(float(float(testDDSCtlPhaseInc) / float(2**30))))
#                            print ("Fjesd = digConverterClock/fpgaClkDiv = %s" %(float(digConverterClock/fpgaClkDiv)))

                            if (digConverterClock != 0.0) and (fpgaClkDiv != 0):
                                testDDSFreq = float(float(float(testDDSCtlPhaseInc) / float(2**30)) * float(digConverterClock / fpgaClkDiv))    
#                                print ("testDDSFreq = %-11s" %("{0:.3f}".format(testDDSFreq)))

                            validState = True
                            isAdc6dBGain = False
                            isFpga2xGain = False
                            
                            csa = (reg.read(SAIL.DIG_XSEG_CTL) & SAIL.DIG_XSEG_CTL_DDC_EN) >> SAIL.DIG_XSEG_CTL_DDC_EN_OFFSET
                            tuneH = (reg.read(SAIL.DIG_TUNE_H) & SAIL.DIG_TUNE_H_DATH) >> SAIL.DIG_TUNE_H_DATH_OFFSET 
                            tuneL = (reg.read(SAIL.DIG_TUNE_L) & SAIL.DIG_TUNE_L_DATL) >> SAIL.DIG_TUNE_L_DATL_OFFSET                            
                            ddcFreq = WdspDIG._calculateDDCFreq(fpgaClkDiv, digConverterClock, tuneH, tuneL)
                            ddcTestEn = (digDspRead & SAIL.DIG_DSP_DDC_TEST_EN) >> SAIL.DIG_DSP_DDC_TEST_EN_OFFSET
                            ddcDbgEn = (digDspRead & SAIL.DIG_DSP_DDC_DBG) >> SAIL.DIG_DSP_DDC_DBG_OFFSET
                            
                            if int(chan) % 2 == 1: # chan = 1 or 3
                                pinNameA = pin.name
                                pinSiteA = pin.site
                                chanA = chan
                                modeA = "I" if (digDspRead & 0x20) == 0 else "I,Q"
                                if digCapStatusRead == 0x0:
                                    digStatusA = "Idle"
                                elif digCapStatusRead == 0x1:
                                    digStatusA = "Armed"
                                elif (digCapStatusRead == 0x2) or (digCapStatusRead == 0x3):
                                    digStatusA = "Busy"
                                else:
                                    digStatusA = "Undef"
                                capStartAdrA = capStartAdrRead
                                capSamplesA = capSamplesRead * digNumAvgReqRead * digNumLoopsReqRead
                                capCountA = capCountRead
                                overrangeStatusA = "Yes" if overrangeStatus == 1 else "No"
                                adcInputA = "Yes" if adcInput == 1 else "No"
                                fpgaInputA = "Yes" if fpgaInput == 1 else "No"
                                fpgaOutput = "Yes" if fpgaOutput == 1 else "No"
                                
                                decimationAdcA = decimationAdc
                                decimationFpgaA = decimationFpga
                                decimationTotalA = decimationTotal
                                
                                status, downSampleA = WdspDIG._getDownSampling(decimationAdcA, QPLL)
                                csaA = "on" if csa == 1 else "off"
                                tuneHA = tuneH 
                                tuneLA= tuneL                            
                                ddcFreqA = ddcFreq                                 
                                ddcTestEnA = "on" if ddcTestEn == 1 else "off"
                                ddcDbgEnA = "on" if ddcDbgEn == 1 else "off"
                                #print ("digConverterClock = %s decimationTotalA = %s downSampleA = %s" %(digConverterClock, decimationTotalA, downSampleA))
 
                                ddcA = "off"
                                if (digControlRead & SAIL.DIG_CONTROL_DDC_EN):
                                    ddcA = "on"
                                    sampleRateA = float(((digConverterClock/downSampleA)/decimationTotalA)/1e6)
                                else:
                                    downSampleA = "Bypass"
                                    if decimationTotalA != 0:
                                        sampleRateA = float((digConverterClock/decimationTotalA)/1e6)
                                    else:
                                        sampleRateA = float(digConverterClock/1e6)
                                if decimationTotalA == 1:
                                    ncoA = "off"
                                else:
                                    ncoARead = WdspDIG._getNcoState(regAdc, slotInner, WdspDIG._chanToDDC(chan))
                                    if ncoARead == 0:
                                        ncoA = "off"
                                    else:
                                        ncoA = "on"
                                gain6dBA = "N/A"
                                validState, isAdc6dBGain, isFpga2xGain = WdspDIG._getGainControl(decimationAdc, decimationFpgaRead, ncoARead)
                                if (validState == True):
                                    gain6dBA = WdspDIG._getGain6dBStatus(isAdc6dBGain, isFpga2xGain)
                                        
                                rangeVppdA = WdspDIG._getRangeVppd(rangeVppdRead)
                                eqFirConfigA = WdspDIG._getFIR_str(regAdc, chan)
                                eqFirGainA = WdspDIG._getGainStr("x", regAdc)
                                fastDetectEnableAdcA = "Yes" if (fastDetectEnableRead & 0x1) == 1 else "No"
                                forceFastDetectAdcA = "Yes" if (fastDetectEnableRead & 0x8) == 0x8 else "No"
                                forceFDStateAdcA = 1 if (fastDetectEnableRead & 0x4) == 0x4 else 0
                                fdUpperThresholdA = ((regAdc.read(regaddr._FAST_DETECT_UPPER_MSB_) & 0x1f) << 8) | (regAdc.read(regaddr._FAST_DETECT_UPPER_LSB_) & 0xff)
                                fdLowerThresholdA = ((regAdc.read(regaddr._FAST_DETECT_LOWER_MSB_) & 0x1f) << 8) | (regAdc.read(regaddr._FAST_DETECT_LOWER_LSB_) & 0xff)
                                fdDwellDurationA = int(((regAdc.read(regaddr._FAST_DETECT_DWELL_MSB_) & 0xff) << 8) | (regAdc.read(regaddr._FAST_DETECT_DWELL_LSB_) & 0xff))
                                if digConverterClock != 0:
                                    fdDwellDurationSecA = (1/digConverterClock) * fdDwellDurationA
                                    fdDwellDurationSecStrA = "{res:.3e}".format(res=np.mean(fdDwellDurationSecA))
                                    fdDwellDurationStrA = str(fdDwellDurationA) + "," + fdDwellDurationSecStrA
                                else:
                                    fdDwellDurationStrA = str(fdDwellDurationA) + ",N/A"
                                digSyncBusArmEnableReadA = (digSyncBusRead & SAIL.DIG_SYNC_BUS_ARM_ENABLE) >> SAIL.DIG_SYNC_BUS_ARM_ENABLE_OFFSET
                                armEnableWarningA = True if digSyncBusArmEnableReadA == 1 else False
                                digSyncBusStopEnableReadA = (digSyncBusRead & SAIL.DIG_SYNC_BUS_STOP_ENABLE) >> SAIL.DIG_SYNC_BUS_STOP_ENABLE_OFFSET
                                stopEnableWarningA = True if digSyncBusStopEnableReadA == 1 else False
                                digSyncBusStartEnableReadA = (digSyncBusRead & SAIL.DIG_SYNC_BUS_START_ENABLE) >> SAIL.DIG_SYNC_BUS_START_ENABLE_OFFSET
                                syncBusSourceWarningA = False
                                envTrigConnectA = "No"
                                if ((digControlRead & SAIL.DIG_CONTROL_START_MODE) >> SAIL.DIG_CONTROL_START_MODE_OFFSET) == 1:
                                    trigSourceA = "EnvelopePower"
                                    envTrigConnectA = "Yes"
                                elif digSyncBusStartEnableReadA == 0:
                                    trigSourceA = "CPU-Immediate"
                                else:
                                    if isDmdx == 1:
                                        evmapPtrVal = 1   # 1st channel of the segment
                                        evmapWrite = (((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |
                                                     ((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR) | EVMAP_PTR_WE)
                                        regCpin.write(EVMAP, evmapWrite)
                                        evmapReadA = regCpin.read(EVMAP)
                                        evmapEvA = (evmapRead & EVMAP_EV) >> EVMAP_EV_OFFSET
                                        trigSourceA = "Sync_Bus_#" + str(evmapEvA+1)
                                    else:
                                        if chan == 1:
                                            trgStartSelReadA = (trgStartSelRead & KAYAK.TRG_START_SEL_Kayak_CH1) >> KAYAK.TRG_START_SEL_Kayak_CH1_OFFSET
                                        else: # Chan 3
                                            trgStartSelReadA = (trgStartSelRead & KAYAK.TRG_START_SEL_Kayak_CH3) >> KAYAK.TRG_START_SEL_Kayak_CH3_OFFSET
                                        trigSourceA = "Sync_Bus_#" + str(trgStartSelReadA+1)
                                        trgIntRcvReadA = trgIntRcvRead >> trgStartSelReadA
                                        trgExtRcvReadA = trgExtRcvRead >> trgStartSelReadA
                                        if trgIntRcvReadA != 1 or trgExtRcvReadA != 1:
                                            syncBusSourceWarningA = True
                                itrgCsrPWrite = 1 ## Start trigger
                                reg.write(SAIL.ITRG_CSR_P, (itrgCsrPWrite << SAIL.ITRG_CSR_P_NUM_OFFSET) | SAIL.ITRG_CSR_P_NUM_WE)
                                itrgCsrDlyA = (reg.read(SAIL.ITRG_CSR) & SAIL.ITRG_CSR_DLY) >> SAIL.ITRG_CSR_DLY_OFFSET
                                if digTrgPosDelRead == 0 and digTrgNegDelRead == 0:
                                    trigDelayA = 0
                                elif digTrgPosDelRead > 0 and digTrgNegDelRead > 0:
                                    trigDelayA = "????"
                                elif digConverterClock == 0:
                                    trigDelayA = "N/A"
                                else:
                                    if digTrgPosDelRead > 0:
                                        trigDelayA = float(fpgaClkDiv/digConverterClock*digTrgPosDelRead) + float(itrgCsrDlyA * 20e-9)
                                    else: # digTrgNegDelRead > 0
                                        trigDelayA = -1*float(fpgaClkDiv/digConverterClock*digTrgNegDelRead) + float(itrgCsrDlyA * 20e-9)
                                loopCountCurrentA = digNumLoopsActRead
                                loopCountRequiredA = digNumLoopsReqRead
                                utpAverageA = digNumAvgReqRead
                                if digConverterClock != 0:
                                    if mod2cap == 1:
                                        utpPeriodA = float((decimationTotalA/digConverterClock)*capSamplesRead)
                                    else:
                                        utpPeriodA = float(fpgaClkDiv/digConverterClock*utpPeriodRead)
                                else:
                                    utpPeriodA = "N/A"
                                utpSyncReadA = (digControlRead & SAIL.DIG_CONTROL_UTP_EN) >> SAIL.DIG_CONTROL_UTP_EN_OFFSET
                                utpSyncA = "On" if utpSyncReadA == 1 else "Off"

                                triggerEdgeA = "Rising" if ((digPwrTrgCtl & SAIL.DIG_PWR_TRG_CTL_RISE_OR_FALL) >> SAIL.DIG_PWR_TRG_CTL_RISE_OR_FALL_OFFSET) == 1 else "Falling"
                                filterWindow1A = (digPwrTrgCtl & SAIL.DIG_PWR_TRG_CTL_WINDOW1) >> SAIL.DIG_PWR_TRG_CTL_WINDOW1_OFFSET
                                if filterWindow1A == 0:
                                    filterWindow1A = 4096
                                filterWindow2A = (digPwrTrgCtl & SAIL.DIG_PWR_TRG_CTL_WINDOW2) >> SAIL.DIG_PWR_TRG_CTL_WINDOW2_OFFSET
                                if filterWindow2A == 0:
                                    filterWindow2A = 4096
                                thresLevel1ARead = thresLevel1Read
                                thresLevel2ARead = thresLevel2Read
                                if (thresLevel1ARead == 0):
                                    thresLevel1ARead = 1e-21
                                if (thresLevel2ARead == 0):
                                    thresLevel2ARead = 1e-21
                                thresLevel1A = float(10 * math.log10((thresLevel1ARead*(SAIL.DIG_MEMDAT_VAL_LSB*SAIL.DIG_MEMDAT_VAL_LSB)) * 1000 * 4096))
                                thresLevel2A = float(10 * math.log10((thresLevel2ARead*(SAIL.DIG_MEMDAT_VAL_LSB*SAIL.DIG_MEMDAT_VAL_LSB)) * 1000 * 4096))

                                envPwrDecimalA = 2**envPwrDecimalRead
                                envPwrDecimalTotalA = decimationAdc*envPwrDecimalA
                                envPwrDecimationStrA = str(envPwrDecimalA) + "(" + str(envPwrDecimalTotalA) + ")"
                                envPwrHoldoffA = envPwrHoldoff
                                envPwrWindowA = envPwrWindow
                                if (envPwrWindowA == 0):
                                    envPwrRawValueAvgA = "N/A"
                                else:
                                    reg.write(SAIL.DIG_PWR_DAT_P, 0)
                                    envPwrRawValueA = array('l', [0,0,0])
                                    addr = 0
                                    while addr < 3:
                                        envPwrRawValueA[addr] = (reg.read(SAIL.DIG_PWR_DAT) & SAIL.DIG_PWR_DAT_VAL) >> SAIL.DIG_PWR_DAT_VAL_OFFSET
                                        addr = addr + 1
                                    envPwrRawValueAvgA = BigFloat((envPwrRawValueA[2] << 64) | (envPwrRawValueA[1] << 32) | envPwrRawValueA[0])
                                    envPwrRawValueAvgA = (envPwrRawValueAvgA / 1073709056.25) / envPwrWindowA
                                testByPassA = "Disable"
                                if (testByPass == 1):
                                    testByPassA = "Enable"
                                block2BypassA = "Disable"
                                if (block2Bypass == 1):
                                    block2BypassA = "Enable"
                                patGenEnableA = "False"
                                if (patGenEnable == 1):
                                    patGenEnableA = "True"
                                patGenSyncA = "Disable" 
                                if (patGenSync == 1):
                                    patGenSyncA = "Enable"
                                patGenRateA = patGenRate
                                testRampGenA = "Disable"
                                if (testRampGen == 1): 
                                    testRampGenA = "Enable" 
                                testDDSEnableA = "False" 
                                if (testDDSEnable == 1):
                                    testDDSEnableA = "True" 
                                testDDSFreqA = testDDSFreq
                                    
                            else: # chan = 2 or 4
                                pinNameB = pin.name
                                pinSiteB = pin.site
                                chanB = chan
                                if chanA is None:
                                    chanA = str(int(chanB) - 1)
                                modeB = "I" if (digDspRead & 0x20) == 0 else "I,Q"
                                if digCapStatusRead == 0x0:
                                    digStatusB = "Idle"
                                elif digCapStatusRead == 0x1:
                                    digStatusB = "Armed"
                                elif (digCapStatusRead == 0x2) or (digCapStatusRead == 0x3):
                                    digStatusB = "Busy"
                                else:
                                    digStatusB = "Undef"
                                capStartAdrB = capStartAdrRead
                                capSamplesB = capSamplesRead * digNumAvgReqRead * digNumLoopsReqRead
                                capCountB = capCountRead
                                overrangeStatusB = "Yes" if overrangeStatus == 1 else "No"
                                adcInputA = "Yes" if adcInput == 1 else "No"
                                fpgaInputA = "Yes" if fpgaInput == 1 else "No"
                                fpgaOutput = "Yes" if fpgaOutput == 1 else "No"

                                decimationAdcB = decimationAdc
                                decimationFpgaB = decimationFpga
                                decimationTotalB = decimationTotal
                                status, downSampleB = WdspDIG._getDownSampling(decimationAdcB, QPLL)
                                csaB = "on" if csa == 1 else "off"
                                tuneHB = tuneH 
                                tuneLB= tuneL                            
                                ddcFreqB = ddcFreq
                                ddcTestEnB = "on" if ddcTestEn == 1 else "off"
                                ddcDbgEnB = "on" if ddcDbgEn == 1 else "off"
                                
                                ddcB = "off"
                                if (digControlRead & SAIL.DIG_CONTROL_DDC_EN):
                                    ddcB = "on"
                                    sampleRateB = float(((digConverterClock/downSampleB)/decimationTotalB)/1e6)
                                else:
                                    downSampleB = "Bypass"
                                    if decimationTotalB != 0:
                                        sampleRateB = float((digConverterClock/decimationTotalB)/1e6)
                                    else:
                                        sampleRateB = float(digConverterClock/1e6)                                
                                if decimationTotalB == 1:
                                    ncoB = "off"
                                else:
                                    ncoBRead = WdspDIG._getNcoState(regAdc, slotInner, WdspDIG._chanToDDC(chan))
                                    if ncoBRead == 0:
                                        ncoB = "off"
                                    else:
                                        ncoB = "on"
                                gain6dBB = "N/A"
                                validState, isAdc6dBGain, isFpga2xGain = WdspDIG._getGainControl(decimationAdc, decimationFpgaRead, ncoBRead)
                                if (validState == True):
                                    gain6dBB = WdspDIG._getGain6dBStatus(isAdc6dBGain, isFpga2xGain)
                                        
                                rangeVppdB = WdspDIG._getRangeVppd(rangeVppdRead)
                                eqFirConfigB = WdspDIG._getFIR_str(regAdc, chan)
                                eqFirGainB = WdspDIG._getGainStr("y", regAdc)
                                fastDetectEnableAdcB = "Yes" if (fastDetectEnableRead & 0x1) == 1 else "No"
                                forceFastDetectAdcB = "Yes" if (fastDetectEnableRead & 0x8) == 0x8 else "No"
                                forceFDStateAdcB = 1 if (fastDetectEnableRead & 0x4) == 0x4 else 0
                                fdUpperThresholdB = (regAdc.read(regaddr._FAST_DETECT_UPPER_MSB_) << 8) | regAdc.read(regaddr._FAST_DETECT_UPPER_LSB_)
                                fdLowerThresholdB = (regAdc.read(regaddr._FAST_DETECT_LOWER_MSB_) << 8) | regAdc.read(regaddr._FAST_DETECT_LOWER_LSB_)
                                fdDwellDurationB = int((regAdc.read(regaddr._FAST_DETECT_DWELL_MSB_) << 8) | regAdc.read(regaddr._FAST_DETECT_DWELL_LSB_))
                                if digConverterClock != 0:
                                    fdDwellDurationSecB = (1/digConverterClock) * fdDwellDurationB
                                    fdDwellDurationSecStrB = "{res:.3e}".format(res=np.mean(fdDwellDurationSecB))
                                    fdDwellDurationStrB = str(fdDwellDurationB) + "," + fdDwellDurationSecStrB
                                else:
                                    fdDwellDurationStrB = str(fdDwellDurationB) + ",N/A"
                                digSyncBusArmEnableReadB = (digSyncBusRead & SAIL.DIG_SYNC_BUS_ARM_ENABLE) >> SAIL.DIG_SYNC_BUS_ARM_ENABLE_OFFSET
                                armEnableWarningB = True if digSyncBusArmEnableReadB == 1 else False
                                digSyncBusStopEnableReadB = (digSyncBusRead & SAIL.DIG_SYNC_BUS_STOP_ENABLE) >> SAIL.DIG_SYNC_BUS_STOP_ENABLE_OFFSET
                                stopEnableWarningB = True if digSyncBusStopEnableReadB == 1 else False
                                digSyncBusStartEnableReadB = (digSyncBusRead & SAIL.DIG_SYNC_BUS_START_ENABLE) >> SAIL.DIG_SYNC_BUS_START_ENABLE_OFFSET
                                syncBusSourceWarningB = False
                                envTrigConnectB = "No"
                                if ((digControlRead & SAIL.DIG_CONTROL_START_MODE) >> SAIL.DIG_CONTROL_START_MODE_OFFSET) == 1:
                                    trigSourceB = "EnvelopePower"
                                    envTrigConnectB = "Yes"
                                elif digSyncBusStartEnableReadB == 0:
                                    trigSourceB = "CPU-Immediate"
                                else:
                                    if isDmdx == 1:
                                        evmapPtrVal = 4   # 2nd channel of the segment
                                        evmapWrite = (((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |
                                                     ((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR) | EVMAP_PTR_WE)
                                        regCpin.write(EVMAP, evmapWrite)
                                        evmapReadB = regCpin.read(EVMAP)
                                        evmapEvB = (evmapRead & EVMAP_EV) >> EVMAP_EV_OFFSET
                                        trigSourceB = "Sync_Bus_#" + str(evmapEvB+1)
                                    else:
                                        if chan == 2:
                                            trgStartSelReadB = (trgStartSelRead & KAYAK.TRG_START_SEL_Kayak_CH2) >> KAYAK.TRG_START_SEL_Kayak_CH2_OFFSET
                                        else: # Chan 4
                                            trgStartSelReadB = (trgStartSelRead & KAYAK.TRG_START_SEL_Kayak_CH4) >> KAYAK.TRG_START_SEL_Kayak_CH4_OFFSET
                                        trigSourceB = "Sync_Bus_#" + str(trgStartSelReadB+1)
                                        trgIntRcvReadB = trgIntRcvRead >> trgStartSelReadB
                                        trgExtRcvReadB = trgExtRcvRead >> trgStartSelReadB
                                        if trgIntRcvReadB != 1 or trgExtRcvReadB != 1:
                                            syncBusSourceWarningB = True
                                itrgCsrPWrite = 4 ## Start trigger
                                reg.write(SAIL.ITRG_CSR_P, (itrgCsrPWrite << SAIL.ITRG_CSR_P_NUM_OFFSET) | SAIL.ITRG_CSR_P_NUM_WE)
                                itrgCsrDlyB = (reg.read(SAIL.ITRG_CSR) & SAIL.ITRG_CSR_DLY) >> SAIL.ITRG_CSR_DLY_OFFSET
                                if digTrgPosDelRead == 0 and digTrgNegDelRead == 0:
                                    trigDelayB = 0
                                elif digTrgPosDelRead > 0 and digTrgNegDelRead > 0:
                                    trigDelayB = "????"
                                elif digConverterClock == 0:
                                    trigDelayB = "N/A"
                                else:
                                    if digTrgPosDelRead > 0:
                                        trigDelayB = float(fpgaClkDiv/digConverterClock*digTrgPosDelRead) + float(itrgCsrDlyB * 20e-9)
                                    else: # digTrgNegDelRead > 0
                                        trigDelayB = -1*float(fpgaClkDiv/digConverterClock*digTrgNegDelRead) + float(itrgCsrDlyB * 20e-9)
                                loopCountCurrentB = digNumLoopsActRead
                                loopCountRequiredB = digNumLoopsReqRead
                                utpAverageB = digNumAvgReqRead
                                if digConverterClock != 0:
                                    if mod2cap == 1:
                                        utpPeriodB = float((decimationTotalB/digConverterClock)*capSamplesRead)
                                    else:
                                        utpPeriodB = float(fpgaClkDiv/digConverterClock*utpPeriodRead)
                                else:
                                    utpPeriodB = "N/A"
                                utpSyncReadB = (digControlRead & SAIL.DIG_CONTROL_UTP_EN) >> SAIL.DIG_CONTROL_UTP_EN_OFFSET
                                utpSyncB = "On" if utpSyncReadB == 1 else "Off"

                                triggerEdgeB = "Rising" if ((digPwrTrgCtl & SAIL.DIG_PWR_TRG_CTL_RISE_OR_FALL) >> SAIL.DIG_PWR_TRG_CTL_RISE_OR_FALL_OFFSET) == 1 else "Falling"
                                filterWindow1B = (digPwrTrgCtl & SAIL.DIG_PWR_TRG_CTL_WINDOW1) >> SAIL.DIG_PWR_TRG_CTL_WINDOW1_OFFSET
                                if filterWindow1B == 0:
                                    filterWindow1B = 4096
                                filterWindow2B = (digPwrTrgCtl & SAIL.DIG_PWR_TRG_CTL_WINDOW2) >> SAIL.DIG_PWR_TRG_CTL_WINDOW2_OFFSET
                                if filterWindow2B == 0:
                                    filterWindow2B = 4096
                                thresLevel1BRead = thresLevel1Read
                                thresLevel2BRead = thresLevel2Read
                                if (thresLevel1BRead == 0):
                                    thresLevel1BRead = 1e-21
                                if (thresLevel2BRead == 0):
                                    thresLevel2BRead = 1e-21
                                thresLevel1B = float(10 * math.log10((thresLevel1BRead *(SAIL.DIG_MEMDAT_VAL_LSB*SAIL.DIG_MEMDAT_VAL_LSB)) * 1000 * 4096))
                                thresLevel2B = float(10 * math.log10((thresLevel2BRead *(SAIL.DIG_MEMDAT_VAL_LSB*SAIL.DIG_MEMDAT_VAL_LSB)) * 1000 * 4096))
                                envPwrDecimalB = 2**envPwrDecimalRead
                                envPwrDecimalTotalB = decimationAdc*envPwrDecimalB
                                envPwrDecimationStrB = str(envPwrDecimalB) + "(" + str(envPwrDecimalTotalB) + ")"
                                envPwrHoldoffB = envPwrHoldoff
                                envPwrWindowB = envPwrWindow
                                if (envPwrWindowB == 0):
                                    envPwrRawValueAvgB = "N/A"
                                else:
                                    reg.write(SAIL.DIG_PWR_DAT_P, 0)
                                    envPwrRawValueB = array('l', [0,0,0])
                                    addr = 0
                                    while addr < 3:
                                        envPwrRawValueB[addr] = (reg.read(SAIL.DIG_PWR_DAT) & SAIL.DIG_PWR_DAT_VAL) >> SAIL.DIG_PWR_DAT_VAL_OFFSET
                                        addr = addr + 1
                                    envPwrRawValueAvgB = BigFloat((envPwrRawValueB[2] << 64) | (envPwrRawValueB[1] << 32) | envPwrRawValueB[0])
                                    envPwrRawValueAvgB = (envPwrRawValueAvgB / 1073709056.25) / envPwrWindowB                                    
                                testByPassB = "Disable"
                                if (testByPass == 1):
                                    testByPassB = "Enable"
                                block2BypassB = "Disable"
                                if (block2Bypass == 1):
                                    block2BypassB = "Enable"
                                patGenEnableB = "False"
                                if (patGenEnable == 1):
                                    patGenEnableB = "True"
                                patGenSyncB = "Disable" 
                                if (patGenSync == 1):
                                    patGenSyncB = "Enable"
                                patGenRateB = patGenRate
                                testRampGenB = "Disable"
                                if (testRampGen == 1): 
                                    testRampGenB = "Enable" 
                                testDDSEnableB = "False" 
                                if (testDDSEnable == 1):
                                    testDDSEnableB = "True" 
                                testDDSFreqB = testDDSFreq
                                    
                            completedResource.append(rsrcName)
                    regAdc = WdspCommon._getDigAdc(slot, seg)
                    gpioFastDetectRead = regAdc.read(regaddr._CHIP_PIN_CONTROL_1_) & 0xFF
                    gpioFastDetectAdcA = "Yes" if (gpioFastDetectRead & 0x7) == 0 else "No"
                    gpioFastDetectAdcB = "Yes" if (gpioFastDetectRead & 0x38) == 0 else "No"
                    chipModeRead = regAdc.read(regaddr._DDC_CHIP_MODE_ADR_) & WdspDIG._DDC_CHIP_MODE_WIDTH_
                    numDDC = WdspDIG._getChipMode(chipModeRead)
                    virtualConverterStr = WdspDIG._getVirtualConverterStr(regAdc)
                    chipDecimationRead = int(regAdc.read(regaddr._CHIP_DECIMATION_ADR_) & WdspDIG._CHIP_DECIMATION_WIDTH_)
                    chipDecimation = WdspDIG._CHIP_DECIMATION_RATIOS_[chipDecimationRead]
                    if numDDC > 0:
                        ddc0ModeStr = WdspDIG._getDDC_modeStr(regAdc, 0)
                        ddc0InputStr = WdspDIG._getDDC_inputStr(regAdc, 0)
                        ddc0InputTypeStr = WdspDIG._getDDC_inputTypeStr(regAdc, 0)
                        ddc0DecimationStr = WdspDIG._getDecimationStr(regAdc, 0)
                        ddc0GainStr = WdspDIG._getDDC_gainStr(regAdc, 0)
                        ddc0NcoFreqStr = WdspDIG._getDDC_ncoFreqStr(regAdc, slot, 0)
                        ddc0OverrangeStr = WdspDIG._getDDC_overrangeStr(regAdc, 0)
                    if numDDC > 1:
                        ddc1ModeStr = WdspDIG._getDDC_modeStr(regAdc, 1)
                        ddc1InputStr = WdspDIG._getDDC_inputStr(regAdc, 1)
                        ddc1InputTypeStr = WdspDIG._getDDC_inputTypeStr(regAdc, 1)
                        ddc1DecimationStr = WdspDIG._getDecimationStr(regAdc, 1)
                        ddc1GainStr = WdspDIG._getDDC_gainStr(regAdc, 1)
                        ddc1NcoFreqStr = WdspDIG._getDDC_ncoFreqStr(regAdc, slot, 1)
                        ddc1OverrangeStr = WdspDIG._getDDC_overrangeStr(regAdc, 1)
                    if numDDC > 2:
                        ddc2ModeStr = WdspDIG._getDDC_modeStr(regAdc, 2)
                        ddc2InputStr = WdspDIG._getDDC_inputStr(regAdc, 2)
                        ddc2InputTypeStr = WdspDIG._getDDC_inputTypeStr(regAdc, 2)
                        ddc2DecimationStr = WdspDIG._getDecimationStr(regAdc, 2)
                        ddc2GainStr = WdspDIG._getDDC_gainStr(regAdc, 2)
                        ddc2NcoFreqStr = WdspDIG._getDDC_ncoFreqStr(regAdc, slot, 2)
                        ddc2OverrangeStr = WdspDIG._getDDC_overrangeStr(regAdc, 2)
                    if numDDC > 3:
                        ddc3ModeStr = WdspDIG._getDDC_modeStr(regAdc, 3)
                        ddc3InputStr = WdspDIG._getDDC_inputStr(regAdc, 3)
                        ddc3InputTypeStr = WdspDIG._getDDC_inputTypeStr(regAdc, 3)
                        ddc3DecimationStr = WdspDIG._getDecimationStr(regAdc, 3)
                        ddc3GainStr = WdspDIG._getDDC_gainStr(regAdc, 3)
                        ddc3NcoFreqStr = WdspDIG._getDDC_ncoFreqStr(regAdc, slot, 3)
                        ddc3OverrangeStr = WdspDIG._getDDC_overrangeStr(regAdc, 3)

                print ()
                print ("WDSP Summary   Slot:%s  Seg:%s" % (slot, int(seg)))
                print ()
                print ("%43s%-43s %2s %30s%-30s" % ("", "FPGA Info", "| ", "", "Digitizer Info"))
                print ("%86s %2s %60s" % ("-"*86, "| ", "-"*79))
                print ("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %2s %-10s %-10s %-23s %-7s %-15s %-3s %-4s" % ("PinName", "Site", "Chan", "Status", "Mode", "StartAddress", "Samples", "CaptureCnt", "OverRange", "| ", "FS Input", "SampleRate", "EQ_FIR", "EQ_FIR", "Decimation", "ADC", "FPGA"))
                print ("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %2s %-10s %-10s %-23s %-7s %-5s %-3s %-5s %-3s %-4s" % ("", "", "", "", "", "", "", "", "", "| ", "Range Vppd", "  (MHz)", "Config", "Gain", "Total", "ADC", "FPGA", "NCO", "DDC"))
                print ("%86s %2s %65s" % ("-"*86, "| ", "-"*79))
                if pinNameA is not None:
                    print ("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %2s %-10s %-10s %-23s %-7s %-5s %-3s %-5s %-3s %-4s" % (pinNameA, pinSiteA, chanA, digStatusA, modeA, "{:#010x}".format(capStartAdrA), "{:#010x}".format(capSamplesA), "{:#010x}".format(capCountA), overrangeStatusA, "| ", rangeVppdA, "{0:.2f}".format(sampleRateA), eqFirConfigA, eqFirGainA, decimationTotalA, decimationAdcA, decimationFpgaA, ncoA, ddcA))
                if pinNameB is not None:
                    print ("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %2s %-10s %-10s %-23s %-7s %-5s %-3s %-5s %-3s %-4s" % (pinNameB, pinSiteB, chanB, digStatusB, modeB, "{:#010x}".format(capStartAdrB), "{:#010x}".format(capSamplesB), "{:#010x}".format(capCountB), overrangeStatusB, "| ", rangeVppdB, "{0:.2f}".format(sampleRateB), eqFirConfigB, eqFirGainB, decimationTotalB, decimationAdcB, decimationFpgaB, ncoB, ddcB))
                print ()
                print ("%-4s  %-1s %-1s %-22s %-1s %-3s %-12s %-1s %-10s %-6s %-5s %-1s %-13s %-1s %-3s %-19s %-1s %-9s %-1s %-5s %-18s %-1s %-12s %-1s" % ("", "", "", "Capture Start Trigger", "", "", "LoopCount", "", "", "UTP", "", "|", "Power Measure", "|", "", "Pattern Generator", "|", "Test Ramp", "|", "", "Test DDS", "|", "", "|"))
                print ("%-4s  %-1s %-24s %-1s %-16s %-1s %-23s %-1s %-13s %-1s %-23s %-1s %-9s %-1s %-20s %-1s %-12s %-1s" % ("", "", "-"*24, "", "-"*16, "", "-"*23, "|", "-"*13, "|", "-"*23, "|", "-"*9, "|", "-"*24, "|", "-"*12, "|"))
                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % ("Chan", "|", "Source", "Delay(s)", "|", "Current", "Required", "|", "Average", "Period(s)", "Sync", "|", "Test Bypass", "|", "Enable", "|", "Sync", "|", "Rate", "|", "Generator", "|", "Enable", "|", "Freq(Hz)", "|", "Block2Bypass", "|"))
                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % ("-"*4, "|", "-"*14, "-"*9, "|", "-"*7, "-"*8, "|", "-"*7, "-"*9, "-"*4, "|","-"*13, "|", "-"*6, "|", "-"*7, "|", "-"*4, "|", "-"*9, "|", "-"*6, "|", "-"*15, "|", "-"*12, "|"))
                if pinNameA is not None:
                    if (trigDelayA == "????") | (trigDelayA == "N/A"):
                        if utpPeriodA == "N/A":
                            if testDDSFreqA == "N'A":
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanA, "|", trigSourceA, trigDelayA, "|", loopCountCurrentA, loopCountRequiredA, "|", utpAverageA, utpPeriodA, utpSyncA, "|", testByPassA, "|", patGenEnableA, "|", patGenSyncA, "|", patGenRateA, "|", testRampGenA, "|", testDDSEnableA, "|", testDDSFreqA, "|", block2BypassA, "|"))
                            else:
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanA, "|", trigSourceA, trigDelayA, "|", loopCountCurrentA, loopCountRequiredA, "|", utpAverageA, utpPeriodA, utpSyncA, "|", testByPassA, "|", patGenEnableA, "|", patGenSyncA, "|", patGenRateA, "|", testRampGenA, "|", testDDSEnableA, "|", "{0:.3f}".format(testDDSFreqA), "|", block2BypassA, "|"))
                        else:
                            if testDDSFreqA == "N'A":   
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanA, "|", trigSourceA, trigDelayA, "|", loopCountCurrentA, loopCountRequiredA, "|", utpAverageA, "{0:.2E}".format(utpPeriodA), utpSyncA, "|", testByPassA, "|", patGenEnableA, "|", patGenSyncA, "|", patGenRateA, "|", testRampGenA, "|", testDDSEnableA, "|", testDDSFreqA, "|", block2BypassA, "|"))
                            else:
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanA, "|", trigSourceA, trigDelayA, "|", loopCountCurrentA, loopCountRequiredA, "|", utpAverageA, "{0:.2E}".format(utpPeriodA), utpSyncA, "|", testByPassA, "|", patGenEnableA, "|", patGenSyncA, "|", patGenRateA, "|", testRampGenA, "|", testDDSEnableA, "|", "{0:.3f}".format(testDDSFreqA), "|", block2BypassA, "|"))
                    else:
                        if utpPeriodA == "N/A":
                            if testDDSFreqA == "N'A":
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanA, "|", trigSourceA, "{0:.2E}".format(trigDelayA), "|", loopCountCurrentA, loopCountRequiredA, "|", utpAverageA, utpPeriodA, utpSyncA, "|", testByPassA, "|", patGenEnableA, "|", patGenSyncA, "|", patGenRateA, "|", testRampGenA, "|", testDDSEnableA, "|", testDDSFreqA, "|", block2BypassA, "|"))
                            else:
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanA, "|", trigSourceA, "{0:.2E}".format(trigDelayA), "|", loopCountCurrentA, loopCountRequiredA, "|", utpAverageA, utpPeriodA, utpSyncA, "|", testByPassA, "|", patGenEnableA, "|", patGenSyncA, "|", patGenRateA, "|", testRampGenA, "|", testDDSEnableA, "|", "{0:.3f}".format(testDDSFreqA), "|", block2BypassA, "|"))
                        else:
                            if testDDSFreqA == "N'A":
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanA, "|", trigSourceA, "{0:.2E}".format(trigDelayA), "|", loopCountCurrentA, loopCountRequiredA, "|", utpAverageA, "{0:.2E}".format(utpPeriodA), utpSyncA, "|", testByPassA, "|", patGenEnableA, "|", patGenSyncA, "|", patGenRateA, "|", testRampGenA, "|", testDDSEnableA, "|", testDDSFreqA, "|", block2BypassA, "|"))
                            else:
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanA, "|", trigSourceA, "{0:.2E}".format(trigDelayA), "|", loopCountCurrentA, loopCountRequiredA, "|", utpAverageA, "{0:.2E}".format(utpPeriodA), utpSyncA, "|", testByPassA, "|", patGenEnableA, "|", patGenSyncA, "|", patGenRateA, "|", testRampGenA, "|", testDDSEnableA, "|", "{0:.3f}".format(testDDSFreqA), "|", block2BypassA, "|"))
                            
                    if armEnableWarningA and stopEnableWarningA:
                        print ("***Warning***: ARM_ENABLE and STOP_ENABLE bits are set on DIG_BUS_SYNC.")
                    elif armEnableWarningA:
                        print ("***Warning***: ARM_ENABLE bits are set on DIG_BUS_SYNC.")
                    elif stopEnableWarningA:
                        print ("***Warning***: STOP_ENABLE bits are set on DIG_BUS_SYNC.")
                    if syncBusSourceWarningA:
                        print ("***Warning***: TRG_INT_RCV and TRG_EXT_RCV does not match SyncBus Source.")
                if pinNameB is not None:
                    if (trigDelayB == "????") or (trigDelayB == "N/A"):
                        if utpPeriodB == "N/A":
                            if testDDSFreqB == "N'A":
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanB, "|", trigSourceB, trigDelayB, "|", loopCountCurrentB, loopCountRequiredB, "|", utpAverageB, utpPeriodB, utpSyncB, "|", testByPassB, "|", patGenEnableB, "|", patGenSyncB, "|", patGenRateB, "|", testRampGenB, "|", testDDSEnableB, "|", testDDSFreqB, "|", block2BypassB, "|"))
                            else:
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanB, "|", trigSourceB, trigDelayB, "|", loopCountCurrentB, loopCountRequiredB, "|", utpAverageB, utpPeriodB, utpSyncB, "|", testByPassB, "|", patGenEnableB, "|", patGenSyncB, "|", patGenRateB, "|", testRampGenB, "|", testDDSEnableB, "|", "{0:.3f}".format(testDDSFreqB), "|", block2BypassB, "|"))
                        else:
                            if testDDSFreqB == "N'A":   
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanB, "|", trigSourceB, trigDelayB, "|", loopCountCurrentB, loopCountRequiredB, "|", utpAverageB, "{0:.2E}".format(utpPeriodB), utpSyncB, "|", testByPassB, "|", patGenEnableB, "|", patGenSyncB, "|", patGenRateB, "|", testRampGenB, "|", testDDSEnableB, "|", testDDSFreqB, "|", block2BypassB, "|"))
                            else:
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanB, "|", trigSourceB, trigDelayB, "|", loopCountCurrentB, loopCountRequiredB, "|", utpAverageB, "{0:.2E}".format(utpPeriodB), utpSyncB, "|", testByPassB, "|", patGenEnableB, "|", patGenSyncB, "|", patGenRateB, "|", testRampGenB, "|", testDDSEnableB, "|", "{0:.3f}".format(testDDSFreqB), "|", block2BypassB, "|"))
                    else:
                        if utpPeriodB == "N/A":
                            if testDDSFreqB == "N'A":
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanB, "|", trigSourceB, "{0:.2E}".format(trigDelayB), "|", loopCountCurrentB, loopCountRequiredB, "|", utpAverageB, utpPeriodB, utpSyncB, "|", testByPassB, "|", patGenEnableB, "|", patGenSyncB, "|", patGenRateB, "|", testRampGenB, "|", testDDSEnableB, "|", testDDSFreqB, "|", block2BypassB, "|"))
                            else:
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanB, "|", trigSourceB, "{0:.2E}".format(trigDelayB), "|", loopCountCurrentB, loopCountRequiredB, "|", utpAverageB, utpPeriodB, utpSyncB, "|", testByPassB, "|", patGenEnableB, "|", patGenSyncB, "|", patGenRateB, "|", testRampGenB, "|", testDDSEnableB, "|", "{0:.3f}".format(testDDSFreqB), "|", block2BypassB, "|"))
                        else:
                            if testDDSFreqB == "N'A":
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanB, "|", trigSourceB, "{0:.2E}".format(trigDelayB), "|", loopCountCurrentB, loopCountRequiredB, "|", utpAverageB, "{0:.2E}".format(utpPeriodB), utpSyncB, "|", testByPassB, "|", patGenEnableB, "|", patGenSyncB, "|", patGenRateB, "|", testRampGenB, "|", testDDSEnableB, "|", testDDSFreqB, "|", block2BypassB, "|"))
                            else:
                                print ("%-4s  %-1s %-14s %-9s %-1s %-7s %-8s %-1s %-7s  %-9s %-4s %-1s %-13s %-1s %-6s %-1s %-7s %-1s %-4s %-1s %-9s %-1s %-6s %-1s %-15s %-1s %-12s %-1s" % (chanB, "|", trigSourceB, "{0:.2E}".format(trigDelayB), "|", loopCountCurrentB, loopCountRequiredB, "|", utpAverageB, "{0:.2E}".format(utpPeriodB), utpSyncB, "|", testByPassB, "|", patGenEnableB, "|", patGenSyncB, "|", patGenRateB, "|", testRampGenB, "|", testDDSEnableB, "|", "{0:.3f}".format(testDDSFreqB), "|", block2BypassB, "|"))

                    if armEnableWarningB and stopEnableWarningB:
                        print ("***Warning***: ARM_ENABLE and STOP_ENABLE bits are set on DIG_BUS_SYNC.")
                    elif armEnableWarningB:
                        print ("***Warning***: ARM_ENABLE bits are set on DIG_BUS_SYNC.")
                    elif stopEnableWarningB:
                        print ("***Warning***: STOP_ENABLE bits are set on DIG_BUS_SYNC.")
                    if syncBusSourceWarningB:
                        print ("***Warning***: TRG_INT_RCV and TRG_EXT_RCV does not match SyncBus Source.")
                print ()
                print ("%-4s  %-1s %-16s  %-17s  %-18s  %-1s %-30s %-60s %-1s" %("", "|", "Envelope Trigger", "Filter (Samples)", "Threshold (dbm)", "|", "", "Envelope Power", "|"))
                print ("%-4s  %-1s %-16s  %-17s  %-18s %-1s %-77s %-1s" %("", "|", "-"*16, "-"*17, "-"*19, "|", "-"*91, "|"))
                print ("%-4s  %-1s %-7s %-8s  %-8s %-9s %-9s %-9s %-1s %-10s %-10s %-10s %-1s %-32s  %-22s %-1s" %("Chan", "|", "Connect", "Edge", "Window_1", "Window_2", "Level_1", "Level_2", "|", "Decimation", "Holdoff", "Window", "|", "RawValue (MSW..LSW)", "Average", "|"))
                print ("%-4s  %-1s %-7s %-8s  %-8s %-9s %-9s %-9s %-1s %-10s %-10s %-10s %-1s %-32s  %-8s %-1s" % ("-"*4, "|", "-"*7, "-"*8,  "-"*8, "-"*8, "-"*9, "-"*9, "|", "-"*10, "-"*10, "-"*10, "|", "-"*32, "-"*22, "|"))
                if pinNameA is not None:
                    print ("%-4s  %-1s %-7s %-8s  %-8s %-9s %-9s %-9s %-1s %-10s %-10s %-10s %-1s %-10s %-10s %-10s  %-22s %-1s" %(chanA, "|", envTrigConnectA, triggerEdgeA, filterWindow1A, filterWindow2A, "{0:.2E}".format(thresLevel1A), "{0:.2E}".format(thresLevel2A), "|", envPwrDecimationStrA, hex(envPwrHoldoffA), hex(envPwrWindowA), "|", hex(envPwrRawValueA[2]), hex(envPwrRawValueA[1]), hex(envPwrRawValueA[0]), envPwrRawValueAvgA, "|"))
                if pinNameB is not None:
                    print ("%-4s  %-1s %-7s %-8s  %-8s %-9s %-9s %-9s %-1s %-10s %-10s %-10s %-1s %-10s %-10s %-10s  %-22s %-1s" %(chanB, "|", envTrigConnectB, triggerEdgeB, filterWindow1B, filterWindow2B, "{0:.2E}".format(thresLevel1B), "{0:.2E}".format(thresLevel2B), "|", envPwrDecimationStrB, hex(envPwrHoldoffB), hex(envPwrWindowB), "|", hex(envPwrRawValueB[2]), hex(envPwrRawValueB[1]), hex(envPwrRawValueB[0]), envPwrRawValueAvgB, "|"))

                print ()
                print ("%-88s %2s %-31s %-12s %-12s" % ("DDC Configuration Values", "| ", "ADC Input OverRange Control", "ADC_A", "ADC_B"))
                print ("%-24s %63s %2s %-18s %2s %-7s %4s %-7s" % ("-"*24, "", "| ", "-"*27, "", "-"*7, "", "-"*7))
                print ("%-19s %-21s %-31s %-13s %2s %-9s %-18s %-2s %-12s %-12s" % ("Virtual Converters :", virtualConverterStr, "JESD Format (Chip Decimation) :", chipDecimation, "| ", "GPIO_x0", "Fast Detect", ": ", gpioFastDetectAdcA, gpioFastDetectAdcB))
                print ("%88s %2s %-28s %-2s %-12s %-12s" % ("", "| ", "Fast Detect Enable", ": ", fastDetectEnableAdcA, fastDetectEnableAdcB))
                print ("%-3s %-9s %-17s %-8s %-13s %-7s %-13s %-11s %2s %-28s %-2s %-12s %-12s" % ("DDC", "Mode", "Inputs", "In. Type", "Decimation", "Gain", "NCO Freq", "OverRange", "| ", "Force Fast Detect", ": ", forceFastDetectAdcA, forceFastDetectAdcB))
                print ("%-3s %-9s %-17s %-8s %-13s %-7s %-13s %-11s %2s %-28s %-2s %-12s %-12s" % ("-"*3, "-"*4, "-"*6, "-"*8, "-"*10, "-"*4, "-"*13, "-"*9, "| ", "Force FD State", ": ", forceFDStateAdcA, forceFDStateAdcB))
                if numDDC > 0:
                    print ("%-3s %-9s %-17s %-8s %-13s %-7s %-13s %-11s %2s %-28s %-2s %-12s %-12s" % ("0", ddc0ModeStr, ddc0InputStr, ddc0InputTypeStr, ddc0DecimationStr, ddc0GainStr, ddc0NcoFreqStr, ddc0OverrangeStr, "| ", "FD Upper Threshold", ": ", hex(fdUpperThresholdA), hex(fdUpperThresholdB)))
                else:
                    print ("%-3s %-84s %2s %-28s %-2s %-12s %-12s" % ("0", "Unused", "| ", "FD Upper Threshold", ": ", hex(fdUpperThresholdA), hex(fdUpperThresholdB)))
                if numDDC > 1:
                    print ("%-3s %-9s %-17s %-8s %-13s %-7s %-13s %-11s %2s %-28s %-2s %-12s %-12s" % ("1", ddc1ModeStr, ddc1InputStr, ddc1InputTypeStr, ddc1DecimationStr, ddc1GainStr, ddc1NcoFreqStr, ddc1OverrangeStr, "| ", "FD Lower Threshold", ": ", hex(fdLowerThresholdA), hex(fdLowerThresholdB)))
                else:
                    print ("%-3s %-84s %2s %-28s %-2s %-12s %-12s" % ("1", "Unused", "| ", "FD Lower Threshold", ": ", hex(fdLowerThresholdA), hex(fdLowerThresholdB)))
                if numDDC > 2:
                    print ("%-3s %-9s %-17s %-8s %-13s %-7s %-13s %-11s %2s %-28s %-2s %-12s %-12s" % ("2", ddc2ModeStr, ddc2InputStr, ddc2InputTypeStr, ddc2DecimationStr, ddc2GainStr, ddc2NcoFreqStr, ddc2OverrangeStr, "| ", "FD Dwell Duration (clks,sec)", ": ", fdDwellDurationStrA, fdDwellDurationStrB))
                else:
                    print ("%-3s %-84s %2s %-28s %-2s %-12s %-12s" % ("2", "Unused", "| ", "FD Dwell Duration (clks,sec)", ": ", fdDwellDurationStrA, fdDwellDurationStrB))
                if numDDC > 3:
                    print ("%-3s %-9s %-17s %-8s %-13s %-7s %-13s %-11s %2s" % ("3", ddc3ModeStr, ddc3InputStr, ddc3InputTypeStr, ddc3DecimationStr, ddc3GainStr, ddc3NcoFreqStr, ddc3OverrangeStr, "| "))
                else:
                    print ("%-3s %-84s %2s" % ("3", "Unused", "| "))
                print ("%-88s %2s" %(" "*88, "| "))
                print ("%-13s %-74s %2s %15s %-30s" % ("FPGA DDC Info", " "*74, "| ", " "*12, "OverRange Detected Status"))
                if params['verbose'] >= 1 :  
                    print ("%-78s %-9s %2s %4s %-6s %1s %32s" % ("-"*78, " "*9, "| ", " "*4, "Gain", "|", "-"*32))
                    print ("%-4s  %-10s %3s  %13s  %10s %10s  %8s %7s %-11s %2s %4s %-6s %1s %9s %10s %11s" % ("Chan", "DownSample", "CSA", "DDC Frequency", "DIG_TUNE_H", "DIG_TUNE_L", "DDC Test", "DDC Dbg", " "*11, "| ", "Chan", "+6dB", "|", "ADC Input", "FPGA Input", "FPGA Output"))
                    print ("%-4s  %-10s %3s  %13s  %10s %10s  %8s %7s %-11s %2s %4s %-6s %1s %9s %10s %11s" % ("-"*4, "-"*10, "-"*3, "-"*13, "-"*10, "-"*10, "-"*8, "-"*7, " "*11, "| ", "-"*4, "-"*6, "|", "-"*9, "-"*10, "-"*11))
                    if pinNameA is not None:
                        print ("%-4s  %-10s %3s  %13s  %10s %10s  %8s %7s %-11s %2s %4s %-6s %1s %9s %10s %11s" % (chanA, downSampleA, csaA, "{0:.4E}".format(ddcFreqA), hex(tuneHA), hex(tuneLA), ddcTestEnA, ddcDbgEnA, ""*9, "| ", chanA, gain6dBA, "|", adcInputA, fpgaInputA, fpgaOutputA))
                    if pinNameB is not None:
                        print ("%-4s  %-10s %3s  %13s  %10s %10s  %8s %7s %-11s %2s %4s %-6s %1s %9s %10s %11s" % (chanB, downSampleB, csaB, "{0:.4E}".format(ddcFreqB), hex(tuneHB), hex(tuneLB), ddcTestEnB, ddcDbgEnB, ""*9, "| ", chanB, gain6dBB, "|", adcInputB, fpgaInputB, fpgaOutputB))
                else:
                    print ("%-55s %-32s %2s %4s %-6s %1s %32s" % ("-"*55, " "*32, "| ", " "*4, "Gain", "|", "-"*32))
                    print ("%-4s  %-10s %3s  %13s  %8s %7s %-34s %2s %4s %-6s %1s %9s %10s %11s" % ("Chan", "DownSample", "CSA", "DDC Frequency", "DDC Test", "DDC Dbg", " "*34, "| ", "Chan", "+6dB", "|", "ADC Input", "FPGA Input", "FPGA Output"))
                    print ("%-4s  %-10s %3s  %13s  %8s %7s %-34s %2s %4s %-6s %1s %9s %10s %11s" % ("-"*4, "-"*10, "-"*3, "-"*13, "-"*8, "-"*7, " "*34, "| ", "-"*4, "-"*6, "|", "-"*9, "-"*10, "-"*11))
                    if pinNameA is not None:
                        print ("%-4s  %-10s %3s  %13s  %8s %7s %-34s %2s %4s %-6s %1s %9s %10s %11s" % (chanA, downSampleA, csaA, "{0:.4E}".format(ddcFreqA), ddcTestEnA, ddcDbgEnA, ""*34, "| ", chanA, gain6dBA, "|", adcInputA, fpgaInputA, fpgaOutputA))
                    if pinNameB is not None:
                        print ("%-4s  %-10s %3s  %13s  %8s %7s %-34s %2s %4s %-6s %1s %9s %10s %11s" % (chanB, downSampleB, csaB, "{0:.4E}".format(ddcFreqB), ddcTestEnB, ddcDbgEnB, ""*34, "| ", chanB, gain6dBB, "|", adcInputB, fpgaInputB, fpgaOutputB))
                print                
                if params['verbose'] >= 1:
                    firHeader = WdspDIG._getFIR_header(regAdc, slotInner, seg)
                    coeffDetail = WdspDIG._getCoeffecients(regAdc, slotInner, seg, chanA)
                    if coeffDetail is not None:
                        print ("%s" % ("EQ FIR Path & Coefficient Detail Info :"))
                        print ("%s" % (firHeader))
                        print ("%s" % (coeffDetail))
                    WdspDIG._displayRegInfo(regAdc)
                completedItems.append(_item)
                if params['verbose'] >= 1:
                    if _item not in completedXYItems:
                        for slotInner, segInner, chan, pin in  params.pins.pinContext:
                            if (slotInner == slot) and (segInner == seg):
                                rsrcName = pin.resourceName[:-2]
                                if rsrcName not in completedXYResource:
                                    reg = getRegister()
                                    reg.setResource(getResource(pin))
                                    regAdc = WdspCommon._getDigAdcChan(slotInner, chan)
                                    WdspDIG._displayXYCoeff(regAdc, chan)
                                    completedXYResource.append(rsrcName)
                    completedXYItems.append(_item)
                completedXYResource = []
                completedXYItems = []
                pinNameA = None
                pinNameB = None

    @staticmethod
    def _getErrStatus(status, lane=0, bit0err=0, bit1err=0, bit2err=0):
        if (status & 0x1):
            bit0err += 1
        if (status & 0x2):
            bit1err += 1
        if (status & 0x4):
            bit2err += 1
#        print ("%s %s %s %s %s" %(lane, bit0err+bit1err+bit2err, bit0err, bit1err, bit2err))

        return bit0err + bit1err + bit2err, bit0err, bit1err, bit2err

    @staticmethod
    def reset(params):
        '''reset [-loop=numLoops] [-filename=name]\n\nResets the digitizer by running the recipe specified in dig_reset\'s do function.\n'''
        print ("%s" % ("resetting dig"))
        defaults = Params()
        defaults.update(params)
        loopcount = params['loop']
        filename = params['filename']
        pins = defaults.pins;
        reg38FailCount = 0
        reg1cFailCount = 0
        stepFailCount = 0
        lane0err = array('i', [0,0,0,0])
        lane1err = array('i', [0,0,0,0])
        lane2err = array('i', [0,0,0,0])
        lane3err = array('i', [0,0,0,0])
        lane4err = array('i', [0,0,0,0])
        lane5err = array('i', [0,0,0,0])
        lane6err = array('i', [0,0,0,0])
        lane7err = array('i', [0,0,0,0])
        doResult = True
        if loopcount is None:
            doResult = False
            loopcount = 1
        outStr = "%5s %10s %10s %10s %6s" % ("Loop", "Reg38", "Reg1C", "Reg3C", "Step")
        outStr += '\n'
        outStr += "%5s %10s %10s %10s %6s" % ("----", "-----", "-----", "-----", "----")
        outStr += '\n'
        mode = 'w'
        prevSlot = -1
        for loop in range(loopcount):
            print ("Loop : %s" % (loop+1))
            for slot, seg in  params.pins.units:
                if prevSlot != slot:
                    print ("%s %s" % ("Resetting dig for slot", slot))
                    regs = {'fpgaS1' : WdspCommon._getSailboat(slot, 1),
                            'fpgaS2' : WdspCommon._getSailboat(slot, 2),
                             'adcS1' : WdspCommon._getDigAdcChan(slot, 1),
                             'adcS2' : WdspCommon._getDigAdcChan(slot, 2),
                             'adcS3' : WdspCommon._getDigAdcChan(slot, 3),
                             'adcS4' : WdspCommon._getDigAdcChan(slot, 4),
                               'hmc' : WdspCommon._getDigHmc(slot)}
                    status, reg38, reg1c, reg3c, step = do(regs, slot)
                    if (status == True):
                        for i in range(len(reg1c)):
                            if reg38[i] != 0x10001:
                                reg38FailCount += 1                        
                            if reg1c[i] != 0:
                                laneStat = reg1c[i]
                                reg1cFailCount += 1
                                stat = laneStat & 0x7  # lane 0
                                if stat:
                                    lane0err[0], lane0err[1], lane0err[2], lane0err[3] = WdspDIG._getErrStatus(stat, 0, lane0err[1], lane0err[2], lane0err[3])
                                laneStat >>= 3
                                stat = laneStat & 0x7  # lane 1
                                if stat:
                                    lane1err[0], lane1err[1], lane1err[2], lane1err[3] = WdspDIG._getErrStatus(stat, 1, lane1err[1], lane1err[2], lane1err[3])
                                laneStat >>= 3
                                stat = laneStat & 0x7  # lane 2
                                if stat:
                                    lane2err[0], lane2err[1], lane2err[2], lane2err[3] = WdspDIG._getErrStatus(stat, 2, lane2err[1], lane2err[2], lane2err[3])
                                laneStat >>= 3
                                stat = laneStat & 0x7  # lane 3
                                if stat:
                                    lane3err[0], lane3err[1], lane3err[2], lane3err[3] = WdspDIG._getErrStatus(stat, 3, lane3err[1], lane3err[2], lane3err[3])
                                laneStat >>= 3
                                stat = laneStat & 0x7  # lane 4
                                if stat:
                                    lane4err[0],lane4err[1], lane4err[2], lane4err[3] = WdspDIG._getErrStatus(stat, 4, lane4err[1], lane4err[2], lane4err[3])
                                laneStat >>= 3
                                stat = laneStat & 0x7  # lane 5
                                if stat:
                                    lane5err[0], lane5err[1], lane5err[2], lane5err[3] = WdspDIG._getErrStatus(stat, 5, lane5err[1], lane5err[2], lane5err[3])
                                laneStat >>= 3
                                stat = laneStat & 0x7  # lane 6
                                if stat:
                                    lane6err[0], lane6err[1], lane6err[2], lane6err[3] = WdspDIG._getErrStatus(stat, 6, lane6err[1], lane6err[2], lane6err[3])
                                laneStat >>= 3
                                stat = laneStat & 0x7  # lane 7
                                if stat:
                                    lane7err[0], lane7err[1], lane7err[2], lane7err[3] = WdspDIG._getErrStatus(stat, 7, lane7err[1], lane7err[2], lane7err[3])
                    elif (status == False):
                        stepFailCount += 1
                    print ("%5s %10s %10s %10s" % ("Seg", "Reg38", "Reg1C", "Reg3C"))
                    print ("%5s %10s %10s %10s" % ("----", "-----", "-----", "-----"))
                    for i in range(len(reg38)):
                        outStr += "%5s %10s %10s %10s %6s" %(loop+1,  hex(reg38[i]), hex(reg1c[i]), hex(reg3c[i]), step)
                        print ("%5s %10s %10s %10s" %((i+1),  hex(reg38[i]), hex(reg1c[i]), hex(reg3c[i])))
                    outStr += '\n'
                    prevSlot = slot
            if filename is not None:
                with open(filename, mode) as txtFile:
                    txtFile.write(outStr)
                    outStr = ''
                    mode = 'a+'

        #if (reg38FailCount or reg1cFailCount or stepFailCount):
        if doResult is True:
            print ("Looping %s found %s times Reg38 fails, %s times Reg1C fails, %s step fails" %(loopcount, reg38FailCount, reg1cFailCount, stepFailCount))
            print ("%4s  %10s  %18s  %15s  %28s" %("Lane", "Total Errs", "Not in Table Error", "Disparity Error", "Unexpected k-chars received"))
            print ("%4s  %10s  %18s  %15s  %28s" %("----", "----------", "------------------", "---------------", "---------------------------"))
            print ("%4s  %10s  %18s  %15s  %28s" %("0", lane0err[0], lane0err[1], lane0err[2], lane0err[3]))
            print ("%4s  %10s  %18s  %15s  %28s" %("1", lane1err[0], lane1err[1], lane1err[2], lane1err[3]))
            print ("%4s  %10s  %18s  %15s  %28s" %("2", lane2err[0], lane2err[1], lane2err[2], lane2err[3]))
            print ("%4s  %10s  %18s  %15s  %28s" %("3", lane3err[0], lane3err[1], lane3err[2], lane3err[3]))
            print ("%4s  %10s  %18s  %15s  %28s" %("4", lane4err[0], lane4err[1], lane4err[2], lane4err[3]))
            print ("%4s  %10s  %18s  %15s  %28s" %("5", lane5err[0], lane5err[1], lane5err[2], lane5err[3]))
            print ("%4s  %10s  %18s  %15s  %28s" %("6", lane6err[0], lane6err[1], lane6err[2], lane6err[3]))
            print ("%4s  %10s  %18s  %15s  %28s" %("7", lane7err[0], lane7err[1], lane7err[2], lane7err[3]))
        return True

    @staticmethod
    def _printValidRegs():
        retStr = 'Valid AD9689 registers for peek/poke/load/save are:'
        sublists = []
        currentList = []
        width = 8
        index = 0
        for addr in sorted(customdigregs.validSet):
            if index < width:
                currentList.append(addr)
            else:
                sublists.append(currentList)
                currentList = []
                index = -1
            index += 1

        for sublist in sublists:
            retStr += '\n'
            for addr in sublist:
                retStr += hex(addr) + '\t'
        return retStr

    @staticmethod
    def _invalidCustomReg(addr):
        if (addr not in customdigregs.validSet):
            print ("%s%d%s" % ("**WARNING**: Register ", addr, " is not a valid register."))
            print ("%s" % (WdspDIG._printValidRegs()))
            return True
        return False

    _MAX_ADC_REG_VAL_ = 0xff
    @staticmethod
    def poke(params):
        '''-poke=addr val\n\nWrites val to ADC internal register addr.\nThis is for writing to internal registers on the digitizer AD9689.'''
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;

        pokeAddr = 0
        pokeVal = 0
        pokeAddr = params['poke']
        val = None
        index = 0
        for arg in params['args']:
            try:
                val = int(arg, 0)
                break
            except:
                val = None
            index = index + 1
        if val is None:
            print ("no value was passed in to poke")
            return False
        del params['args'][index]
        pokeVal = val
        radix = defaults['radix']
        completedResource = []
        try:
            pokeAddr = int(pokeAddr, 0)
            if WdspDIG._invalidCustomReg(pokeAddr):
                return False
            if ((0 > pokeVal) or (pokeVal > WdspDIG._MAX_ADC_REG_VAL_)):
                print ("Value must be in the range 0 to %s", WdspDIG._MAX_ADC_REG_VAL_)
                return False
            if (pokeAddr not in customdigregs.validSet):
                print ("%s%d%s" % ("**WARNING**: Register ", pokeAddr, " is not a valid register."))
                WdspDIG._printValidRegs()
                return False
            rawStr = ltoa(0, radix = radix, abc = "------------------------------------")
            if params['verbose'] >= 1:
                print ("%4s %4s %4s %4s %s" % ("Slot", "Seg", "Chan", "Addr", rawStr))

            for slot, seg, chan, pin in  params.pins.pinContext:
                rsrcName = pin.resourceName[:-2]
                if rsrcName not in completedResource:
                    reg = WdspCommon._getDigAdcChan(slot, chan)
                    reg.write(pokeAddr, pokeVal)
                    if params['verbose'] >= 1:
                        print ("%4s %4s %4s %4s %s" % (slot, seg, chan, str(pokeAddr), ltoa(pokeVal, radix = radix)))
                    completedResource.append(rsrcName)
            return True
        except Exception as e:
            print (sys.exc_info()[0],"occured.")
            print ("%s" %str(e))
            return False

    @staticmethod
    def peek(params):
        '''-peek=addr\n\nReads current value from ADC register addr.\nThis is for viewing contents of internal registers on the digitizer AD9689.\n'''
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        peekAddr = 0
        peekAddr = params['peek']
        val = None
        radix = defaults['radix']
        completedResource = []
        try:
            peekAddr = int(peekAddr, 0)
            if (peekAddr not in customdigregs.validSet):
                print ("%s%s%s" % ("**WARNING**: Register ", hex(peekAddr), " is not a valid AD9689 register."))
                print ("%s" % (WdspDIG._printValidRegs()))
                return
            rawStr = ltoa(0, radix = radix, abc = "------------------------------------")
            print ("%4s %4s %4s %4s %s" % ("Slot", "Seg", "Chan", "Addr",rawStr))
            for slot, seg, chan, pin in  params.pins.pinContext:
                rsrcName = pin.resourceName[:-2]
                if peekAddr not in customdigregs.chanSpecificSet:
                    if seg == 1:
                        rsrcName = rsrcName[:-1] + "1"
                    elif seg == 2:
                        rsrcName = rsrcName[:-1] + "3"
                if rsrcName not in completedResource:
                    reg = WdspCommon._getDigAdcChan(slot, chan)
                    val = reg.read(peekAddr)
                    print ("%4s %4s %4s %4s %s" % (slot, seg, chan, hex(peekAddr), ltoa(val, radix = radix)))
                    completedResource.append(rsrcName)
            return True
        except Exception as e:
            print (sys.exc_info()[0],"occured.")
            print ("%s" %str(e))
            return False
        return True

    @staticmethod
    def load(params):
        '''-load=filename\n\nLoad values from file into digitizer registers.\nThis is for writing to internal registers of the digitizer AD9689.\n'''
        loadFile = params['ifile']
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        completedResource = []

        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in completedResource:
                reg = WdspCommon._getDigAdcChan(slot, chan)
                try:
                    with open(loadFile, 'r') as f:
                        if f.mode == 'r':
                            contents = f.readlines()
                            for line in contents:
                                foundIndex = 0
                                foundIndex = line.find(";")
                                if foundIndex == 0:
                                    continue
                                elif foundIndex != -1:
                                    splitLine = line[:foundIndex].split(" ", 1)
                                else:
                                    splitLine = line.split(" ", 1)
                                addr = int(splitLine[0].replace("address=",""), 0)
                                if WdspDIG._invalidCustomReg(addr):
                                    return
                                dataStr = splitLine[1].replace("value=","").strip("\n")
                                if dataStr.find(";") > -1:
                                    dataStr = dataStr[:dataStr.find(";")]
                                data = int(dataStr, 0)
                                reg.write(addr, data)
                            print ("Loaded file: %s for pin %s on slot %s seg %s chan %s" % (loadFile, pin.pinName, slot, seg, chan))
                            completedResource.append(rsrcName)
                except Exception as e:
                    print ("Could not open file %s because %s" % (loadFile, str(e)))
                    return
        return True

    @staticmethod
    def save(params):
        '''-save=filename\n\nSave values from digitizer internal registers into the specified file.\nThis is for storing internal registers data of the digitizer AD9689 into a file\n(which can be loaded into the digitizer again using -load=filename).\n'''
        defaults = Params()
        defaults.update(params)
        saveFile = params['ofile']
        pins = defaults.pins;
        rsrcName = None
        _slot = -1
        _seg  = -1
        _chan = -1
        doResource = []

        for slot, seg, chan, pin in  params.pins.pinContext:
            if rsrcName is None:
                _slot = slot
                _seg  = seg
                _chan = chan
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in doResource:
                doResource.append(rsrcName)

        if len(doResource) > 1:
            print ("Warning: save to file %s, only one chan will be saved" % (saveFile))

        reg = WdspCommon._getDigAdcChan(_slot, _chan)
        try:
            with open(saveFile, 'w') as f:
                for addr in customdigregs.validSet:
                    f.write ("address=%s value=%s\n" % (hex(addr),hex(reg.read(addr))))
                print ("Saved from slot %s seg %s chan %s to file: %s" % (_slot, _seg, _chan, saveFile))
        except Exception as e:
            print ("Could not save to file %s because %s" % (saveFile, str(e)))
            return
        return True

    @staticmethod
    def start(params):
        '''start\n\nArms/Starts a capture.\nChecks that the JESD link is good and waits for dig to be not busy before issuing the Arm/Start.\nOnly issues the start if Sync Bus trigger is not connected.\n'''
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;

        for slot, seg in  params.pins.units:
            res = TesterBus.Resource()
            for islot, iseg, chan, pin in  params.pins.pinContext:
                if islot==slot and iseg==seg:
                    pin.dump()
                    print ("%s" %(getResource(pin).display()))
                    res.logicOr(getResource(pin))
            print ("%s" %(res.display()))
            reg = getRegister()
            reg.setResource(res)
#            reg = WdspDIG._getSailboat(slot, seg)
            val = WdspDIG._readFromInternalJesd(reg, 0x38)
            val2 = WdspDIG._readFromInternalJesd(reg, 0x1C)
            sleep(WdspDIG._SLEEP_TIME_)
            val2 = WdspDIG._readFromInternalJesd(reg, 0x1C)            
            if ((val != 0x10001) or (val2 != 0)):
                print ("%s\n    val[0x38]=%s, val2[0x1C]=%s" %(res.display(), hex(val), hex(val2)))
                print ("Warning: link state is bad.")
                if (val & 0x1) != 0x1:
                    print ("Link SYNC was not achieved.")
                if (val & 0x10000) != 0x10000:
                    print ("No SYSREF event has been captured.")
                if (val2):
                    print ("Link Error Status.")
            # stop current capture
            reg.write(SAIL.DIG_CONTROL, SAIL.DIG_CONTROL_CAPTURE_STOP)
#            reg.write(SAIL.DBG_DIG_DCV, 111)
            # wait for capture busy to be deasserted
            busy = True
            count = 500
            while (busy is True) & (count > 0):
                time.sleep(WdspDIG._BUSY_SLEEP_)
                busy = (reg.read(SAIL.DIG_STATUS) & SAIL.DIG_STATUS_CAPTURE_BUSY) != 0
                count -= 1
            if count < 1:
                print ("Timeout: ADC remained busy, start aborted.")
                return False
            # clear fpga overrange
            reg.write(SAIL.DIG_DSP, SAIL.DIG_DSP_ADC_MAX_CODE_DETECTED | SAIL.DIG_DSP_GAIN_2X_OVF_UNF)  
            # arm the capture engine and clear ADC overrange flag
            regVal = SAIL.DIG_CONTROL_CAPTURE_ARM_WE | SAIL.DIG_CONTROL_CAPTURE_ARM | SAIL.DIG_CONTROL_ADC_OVERRANGE_CLR
            # start capture immediately if not using the syncbus triggering for this channel
            syncBusStartEnable = (reg.read(SAIL.DIG_SYNC_BUS) & SAIL.DIG_SYNC_BUS_START_ENABLE) != 0
            if syncBusStartEnable is False:
                regVal |= SAIL.DIG_CONTROL_CAPTURE_START
            reg.write(SAIL.DIG_CONTROL, regVal)

        return True

    @staticmethod
    def stop(params):
        '''stop\n\nStops a capture.\nWill return after the capture is stopped or timeout expires.\n'''
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        completedResource = []
        for slot, seg in  params.pins.units:
            res = TesterBus.Resource()
            for islot, iseg, chan, pin in  params.pins.pinContext:
                if islot==slot and iseg==seg:
                    #pin.dump()
                    #print ("%s" %(getResource(pin).display()))
                    res.logicOr(getResource(pin))
                    rsrcName = pin.resourceName[:-2]
                    if rsrcName not in completedResource:
                        print ("Stopping capture for resource %s" % (rsrcName))
                        completedResource.append(rsrcName)
            #print ("%s" %(res.display()))
            reg = getRegister()
            reg.setResource(res)
#            reg = WdspDIG._getSailboat(slot, seg)
            # stop current capture
            reg.write(SAIL.DIG_CONTROL, SAIL.DIG_CONTROL_CAPTURE_STOP)
            # wait for capture busy to be deasserted
            busy = True
            count = 500
            while (busy is True) & (count > 0):
                time.sleep(WdspDIG._BUSY_SLEEP_)
                busy = (reg.read(SAIL.DIG_STATUS) & SAIL.DIG_STATUS_CAPTURE_BUSY) != 0
                count -= 1
            if count < 1:
                print ("Timeout: ADC remained busy, capture did not stop properly.")
                return False
            print ("Successfully stopped capture")
        return True

    @staticmethod
    def _loadSine(samples, cycles, scale):
        period = samples
        x = np.arange(cycles * period)
        y = scale * np.sin((2 * np.pi * x) / period)
        return y.tolist()

    @staticmethod
    def _loadSineCosine(samples, cycles, scale):
        period = samples
       #print ("_loadSineCosine() samples = %s" %period)
        x = np.arange(cycles * period)
        y = scale * np.sin((2 * np.pi * x) / period)
        z = scale * np.cos((2 * np.pi * x) / period)
        result = np.dstack((y,z)).flatten()
        return result.tolist()


    @staticmethod
    def _doWriteSine(reg, start, data):
        mod16Start = start & 0xfffffff0
        startOffset = start & 0xf
        reg.write(SAIL.DIG_MEMDAT_P, mod16Start)
        for n in range(startOffset):
            reg.read(SAIL.DIG_MEMDAT)
        shift = 2**15 - 1
        toWrite = 0
        valsToWrite = []
        for value in data:
            if start % 2 == 0:
                toWrite = int(Decimal(str(value*shift)).quantize(Decimal('1'), rounding=ROUND_HALF_UP))
                toWrite = (toWrite & 0xffff)
            else:
                temp = int(Decimal(str(value*shift)).quantize(Decimal('1'), rounding=ROUND_HALF_UP))
                temp = (temp & 0xffff)
                toWrite = toWrite | (temp << 16)
                valsToWrite.append(toWrite)
                toWrite = 0
            start += 1
        reg.dmaWrite(SAIL.DIG_MEMDAT, valsToWrite)

    @staticmethod
    def _doWrite(reg, start, data):
        oddOffset = False
        if (len(data) % 2) == 1:
            oddOffset = True
            oddOffsetStart = len(data)/2 + start
            mod16OffsetStart = oddOffsetStart & 0xfffffff0
            oddStartOffset = oddOffsetStart & 0xf
        mod16Start = start & 0xfffffff0
        startOffset = start & 0xf
        if (oddOffset):
            reg.write(SAIL.DIG_MEMDAT_P, mod16OffsetStart)
            for n in range(oddStartOffset):
                reg.read(SAIL.DIG_MEMDAT)
            oddOffsetRead = reg.read(SAIL.DIG_MEMDAT)
            val = ((oddOffsetRead >> 16) & 0xffff)
            oddOffsetReadUpper = common.untwos_complement(val, 15)
        reg.write(SAIL.DIG_MEMDAT_P, mod16Start)
        for n in range(startOffset):
            reg.read(SAIL.DIG_MEMDAT)
        toWrite = 0
        valsToWrite = []
        count = 0
        for value in data:
            if count % 2 == 0:
                toWrite = int(Decimal(str(value)))
                toWrite = (toWrite & (2**16 -1))
                if count == len(data)-1:
                    if (oddOffset):
                        oddOffset = False
                        temp = int(Decimal(str(oddOffsetReadUpper)))
                        temp = (temp & (2**16 -1))
                        toWrite |= (temp << 16)
                        valsToWrite.append(toWrite)
            else:
                temp = int(Decimal(str(value)))
                temp = (temp & (2**16 -1))
                toWrite |= (temp << 16)
                valsToWrite.append(toWrite)
                toWrite = 0
            count += 1
        reg.dmaWrite(SAIL.DIG_MEMDAT, valsToWrite)

    @staticmethod
    def _loadFileSine(reg, start, data):
        lsb = SAIL.DIG_MEMDAT_VAL_LSB
        mod16Start = start & 0xfffffff0
        startOffset = start & 0xf
        reg.write(SAIL.DIG_MEMDAT_P, mod16Start)
        for n in range(startOffset):
            reg.read(SAIL.DIG_MEMDAT)
        shift = 2**15 - 1
        toWrite = 0
        valsToWrite = []
        count = 0
        for value in data:
            if count % 2 == 0:
                toWrite = int(Decimal(str((value/lsb))).quantize(Decimal('1'), rounding=ROUND_HALF_UP))
                toWrite = (toWrite & 0xffff)
            else:
                temp = int(Decimal(str((value/lsb))).quantize(Decimal('1'), rounding=ROUND_HALF_UP))
                temp = (temp & 0xffff)
                toWrite = toWrite | (temp << 16)
                valsToWrite.append(toWrite)
                toWrite = 0
            count += 1
        reg.dmaWrite(SAIL.DIG_MEMDAT, valsToWrite)

    @staticmethod
    def _loadFile(filename, start=0, samples=0):
        data = importData(filename)
        if len(data) == 0:
            return data
        if samples != None and samples != 0:
            if samples < len(data):
                data = data[0:samples]
        return data

    @staticmethod
    def _clearMem(params, start, samples):
        completedResource = []
        data = [0] * samples
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in completedResource:
                reg = getRegister()
                reg.setResource(getResource(pin))
                reg.write(SAIL.DIG_MEMDAT_P, start)
                reg.dmaWrite(SAIL.DIG_MEMDAT, data)
                print ("Clear capture memory starting from %s with %s samples for slot %d seg %s chan %s" % (start, samples, slot, seg, chan))
                completedResource.append(rsrcName)
        return True


    @staticmethod
    def load_mem(params):
        '''load_mem [-start=memoryAddress] [-samples=numSamples] -clear | (-filename=(sine|complex) [-cycles=numCycles] [-scale=absMaxValue]) | -filename=(name.csv|name.awav)\n\nLoads the specified digitizer\'s memory with values from the specified source\nstarting at memory address and filling in the specified number of samples.\n\n-clear means to set number of samples of the associated memory contents from start to 0.\n\nIf -filename=sine, a sine wave with period=samples will be loaded into memory.\nIf -filename=complex, a sine wave and cosine wave with period=samples will be loaded into memory as complex(I,Q) pair.\nA sine wave will be loaded in memory as I, and a cosine wave will be loaded into memory as Q.\nIf -filename is neither sine or complex, the values from the specified .csv or .awav file will be loaded into the memory.\n\nIf -filename is sine, or complex, options of -cycles=numcycles and -scale=absMaxValue can be specified\nto generate numcycles of the sine or complex data with a peak amplitude of absMaxValue.\nIf -cycles is not specified, the default of cycles is 1.\nIf -scale is not specified, the default of scale is 1.\nIf -start is not specified, the default start memory address is 0.\nIf -samples is not specified, the default number of samples is 128 for sine and complex;\notherwise it is the number of samples in the .csv or .awav.\n'''
        start = params['start']
        samples = params['samples']
        clear = params['clear']
        filename = params['filename']
        if start is None:
            start = 0
        if (samples is None) and (filename == WdspDIG._SINE_ or filename == WdspDIG._COMPLEX_ or clear is True):
            samples = 128;
        elif samples is not None:
            if samples < 1:
                print ("****Error****: number of samples %s is less than 1" % (samples))
                return False
            elif samples > WdspDIG._MAX_SAMPLES_:
                print ("****Error****: number of samples %s is greater than the maximum memory size %s" % (samples, WdspDIG._MAX_SAMPLES_))
                return False
            elif samples > 200000000:
                readTimeOut = 4 + (samples / 100000000)
                import InstrGeneric
                from InstrGeneric import TesterBus
                from TesterBus    import CAP
                TesterBus.tbus.socketReadTimeout(readTimeOut)
        if start < 0:
            print ("****Error****: starting sample offset %s is less than 0" % (start))
            return False
        elif start >= WdspDIG._MAX_SAMPLES_:
            print ("****Error****: starting sample offset %s must be less than the maximum memory size %s" % (start, WdspDIG._MAX_SAMPLES_))
            return False
        elif (samples is not None and ((start + samples) > WdspDIG._MAX_SAMPLES_)):
            print ("****Error****: starting sample offset %s + number of samples %s is larger than the maximum memory size %s" % (start, samples, WdspDIG._MAX_SAMPLES_))
            return False

        if clear is True:
            return WdspDIG._clearMem(params, start, samples)

        cycles = params['cycles']
        scale = params['scale']
        if (filename == WdspDIG._SINE_ or filename == WdspDIG._COMPLEX_):
            if cycles is None:
                cycles = 1
            if scale is None:
                scale = 1

        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        completedResource = []

        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in completedResource:
                reg = getRegister()
                reg.setResource(getResource(pin))
                if filename == WdspDIG._SINE_:
                    data = WdspDIG._loadSine(samples, cycles, scale)
                    startTime = timeit.default_timer()
                    WdspDIG._doWriteSine(reg, start, data)
                    endTime = timeit.default_timer()
                    print ("Write data (via DMA) total time is: %.3E seconds" % (Decimal(endTime - startTime)))
                    print ("Loaded sine wave with %s cycles of %s samples per cycle to slot %d chan %s" % (cycles, samples, slot, chan))
                elif filename == WdspDIG._COMPLEX_:
                    data = WdspDIG._loadSineCosine(samples, cycles, scale)
                    startTime = timeit.default_timer()
                    WdspDIG._doWriteSine(reg, start, data)
                    endTime = timeit.default_timer()
                    print ("Write data (via DMA) total time is: %.3E seconds" % (Decimal(endTime - startTime)))
                    print ("Loaded complex sine/cosine wave with %s cycles of %s samples per cycle to slot %d chan %s" % (cycles, samples, slot, chan))
                elif filename is not None and os.path.isfile(filename):
                    data = WdspDIG._loadFile(filename, start, samples)
                    dataLen = len(data)
                    if dataLen >  WdspDIG._MAX_SAMPLES_:
                        print ("****Error****: number of samples %s is greater than the maximum memory size %s" % (dataLen, WdspDIG._MAX_SAMPLES_))
                        return False
                    if (start + dataLen) > WdspDIG._MAX_SAMPLES_:
                        print ("****Error****: starting sample offset %s + number of samples %s is larger than the maximum memory size %s" % (start, dataLen, WdspDIG._MAX_SAMPLES_))
                        return False
                    if dataLen == 0:
                        print ("Unable to load data. Check file %s" % (filename))
                        return False
                    myArr = np.asarray(data)
                    mymax = myArr.max()
                    mymin = myArr.min()
                    if ((mymax > ((2**15 - 1) * SAIL.DIG_MEMDAT_VAL_LSB)) or (mymin < (-1 * (2**15) * SAIL.DIG_MEMDAT_VAL_LSB))):
                        startTime = timeit.default_timer()
                        WdspDIG._doWrite(reg, start, data)
                        endTime = timeit.default_timer()
                    else:
                        startTime = timeit.default_timer()
                        WdspDIG._loadFileSine(reg, start, data)
                        endTime = timeit.default_timer()
                    print ("Write data (via DMA) total time is: %.3E seconds" % (Decimal(endTime - startTime)))
                    print ("Loaded from file %s to slot %d chan %s" % (filename, slot, chan))
                else:
                    print("****Error****: name of file to load data from must be specified with -filename=name_of_file")
                    return False
                completedResource.append(rsrcName)
        return True

    @staticmethod
    def dump_mem(params):
        '''dump_mem [-capture=real|complex|ci|cq] [-start=memoryAddress] [-samples=numSamples] [-columns=numColumns] [-format=(hex|dec|general)] [-filename=name|name.csv|name.awav]\n\nWrites the values from the specified digitizer\'s memory to the console or filename specified.\nWill start at memory address and dump the number of samples specified.\n\n-capture indicates how to treat the values in the capture memory.\nThe default is real - which means each memory address holds 2 samples.\nWhen complex, ci or cq is specified each memory address holds 1 complex sample - an I,Q pair;\n-samples is interpreted as the number of I,Q pairs to be processed and -columns is ignored.\nThe number of columns of captured values displayed or placed in the .csv file will be 2 for complex, 1 for ci or cq.\nWhen ci is specified, only the I component will be dumped. When cq is specified, only the Q component will be dumped.\nIf the -capture option is not specified, the default behavior is as if -capture=real was specified\nand -samples is interpreted as the number of real samples to be processed.\n\nIf -start is not specified, the default start memory address is 0.\nIf -samples is not specified, the default number of samples is 1024.\n\nIf -filename is not specified, the output will be to the console.\nIf -filename is specified and the file type is csv (as indicated by the extension on the passed-in filename)\nthe number of columns in the output file will be specified by the columns option.\n\nThis command also supports output to an awav file, but that format does not support the columns option.\n\nThe context of the command execution, based on filtering via the options -pins, -sites, -slots and -segs,\nyields a list of targets sorted first by slot, then within the slot by channel.\n\nIf -filename is specified and the name suffix is .csv or .awav, it will only dump the first entry\nin the list of targets.\n\nIf -filename is not specified or is specified and the name suffix is not .csv or .awav,\nit will dump all entries in the list of targets.\n\n-format=hex dumps the raw contents of the memory (this is the default format)\n-format=general dumps the contents interpreted as a voltage reading (floating point)\n-format=dec dumps the values interpreted as decimal values\n\nIf -columns is not specified, the default is 16.\n'''
        #params.dump()
        capture = params['capture']
        start = params['start']
        samples = params['samples']
        columns = params['columns']
        format = params['format']
        filename = params['filename']
        if not (format == constants.DEFAULT or format == 'hex' or format == 'dec' or format == 'general' ):
            print ("****Error****: invalid -format option.  Valid format options are hex, dec, and general")
            return

        if capture is None:
            capture = 'real'
        elif not (capture == 'ci' or capture == 'cq' or capture == 'real' or capture == 'complex'):
            print ("****Error****: invalid -capture option.  Valid capture options are real, complex, ci and cq")
            return

        if start is None:
            start = 0
        if samples is None:
            samples = 1024
        if samples > 200000000:
            readTimeOut = 4 + (samples / 100000000)
            import InstrGeneric
            from InstrGeneric import TesterBus
            from TesterBus    import CAP
            TesterBus.tbus.socketReadTimeout(readTimeOut)
        if columns is None:
            columns = 16
        if columns < 1:
            print ("****Error****: number of columns %s is less than 1" % (columns))
            return False
        if capture == 'complex':
            columns = 2
#        if (filename is None):
#            if columns % 2 == 1:
#                print ("****error****: number of columns %s must be divisible by 2" % (columns))
#                return False
#        else:
#            if filename.endswith('.txt'):
#                if columns % 2 == 1:
#                    print ("****error****: number of columns %s must be divisible by 2" % (columns))
#                    return False
        if samples < 1:
            print ("****Error****: number of samples %s is less than 1" % (samples))
            return False
        if samples > WdspDIG._MAX_SAMPLES_:
            print ("****Error****: number of samples %s is greater than the maximum memory size %s" % (samples, WdspDIG._MAX_SAMPLES_))
            return False
        if start < 0:
            print ("****Error****: starting sample offset %s is less than 0" % (start))
            return False
        if start >= WdspDIG._MAX_SAMPLES_:
            print ("****Error****: starting sample offset %s must be less than the maximum memory size %s" % (start, WdspDIG._MAX_SAMPLES_))
            return False
        if (start + samples) > WdspDIG._MAX_SAMPLES_:
            print ("****Error****: starting sample offset %s + number of samples %s is larger than the maximum memory size %s" % (start, samples, WdspDIG._MAX_SAMPLES_))
            return False
        if format == constants.DEFAULT:
            format = constants.HEX

        return WdspDIG._dump_mem(params, capture, start, samples, columns, format, filename)

    @staticmethod
    def _get_data(reg, capture, start, samples, format, twos_complement, newData, data2, plot=False):
        mod16Start = start & 0xfffffff0
        startOffset = start & 0xf
        reg.write(SAIL.DIG_MEMDAT_P, mod16Start)
        oddOffset = False
        for n in range(startOffset):
            reg.read(SAIL.DIG_MEMDAT)
        newData = []
        data2 = []
        data = reg.dmaRead(SAIL.DIG_MEMDAT, ((samples/2) + 1))
        count = 0
        for raw_data in data:
            val1 = (raw_data & 0xffff)
            val2 = ((raw_data >> 16) & 0xffff)
            if twos_complement is True:
                val1 = common.untwos_complement(val1, 15)
                val2 = common.untwos_complement(val2, 15)
            if format == constants.GENERAL:
                val1 = Decimal(val1)
                val2 = Decimal(val2)
#            if (start == 0) or (!oddOffset):
#                newData.extend((val1,val2))
#            else:
#                oddOffset = False
#            if (start != 0) and (oddOffset):
#                oddOffset = False
#            else:
            if (count >= samples):
                break
            newData.append(val1)
            count += 1
            if (count >= samples):
                break
            if ((capture == 'ci') or (capture == 'cq') or (capture == 'complex' and plot==True)):
                data2.append(val2)
            else:
                newData.append(val2)
            count += 1
        return True, newData, data2

    @staticmethod
    def _dump_mem(params, capture, start, samples, columns, format, name):
        export = True
        saveFirstChanOnly = False
        if name is None:
            export = False
        else:
            if len(name) >= 5 and (name[-5:] == ".awav" or name[-4:] == ".csv"):
                saveFirstChanOnly = True

        if format in (constants.DEC, constants.GENERAL):
            twos_complement = True
        else:
            twos_complement = False
#        defaults = Params()
#        defaults.update(params)
#        pins = defaults.pins;
        pins = params.pins
        prevSlot = -1
        mode = 'w'
        completedResource = []
        samplesPerAddr = 2
        if capture == 'ci' or capture == 'cq':
            samplesPerAddr = 1
        if capture != 'real':
            samples = samples * 2
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in completedResource:
                if prevSlot != -1 and saveFirstChanOnly is True:
                    print ("Warning: only one chan was saved to file %s" % (name))
                    return
                reg = getRegister()
                reg.setResource(getResource(pin))
                startTime = timeit.default_timer()
                data2 = []
                data = []
                status, data, data2 = WdspDIG._get_data(reg, capture, start, samples, format, twos_complement, data, data2)
                endTime = timeit.default_timer()
                print ("Read data (via DMA) total time is: %.3E seconds" % (Decimal(endTime - startTime)))
                if export is True:
                    units ='Volts'
                    if (capture == "cq"):
                        retVal, reason = dumpers.exportData(data2, name, units, columns, format, lsb=SAIL.DIG_MEMDAT_VAL_LSB)
                    else:
                        retVal, reason = dumpers.exportData(data, name, units, columns, format, lsb=SAIL.DIG_MEMDAT_VAL_LSB)

                if export is False or (retVal is False and reason == dumpers.UNKNOWN_FORMAT):
                    if (capture == "cq"):
                        retVal = dumpers.dumpData(data2, capture, format, columns, start, samples, lsb=SAIL.DIG_MEMDAT_VAL_LSB, filename=name, samplesPerAddr=samplesPerAddr, slot=slot, seg=seg, mode=mode, chan=chan)
                    else:
                        retVal = dumpers.dumpData(data, capture, format, columns, start, samples, lsb=SAIL.DIG_MEMDAT_VAL_LSB, filename=name, samplesPerAddr=samplesPerAddr, slot=slot, seg=seg, mode=mode, chan=chan)
                    if retVal is False:
                        return retVal
                    export = False
                    saveFirstChanOnly = False
                prevSlot = slot
                mode = 'a+'
                if (retVal) and (name is not None):
                    print ("Saved from slot %s seg %s chan %s to file: %s" % (slot, seg, chan, name))
                elif params['verbose'] >= 1:
                    print ("Dumped memory from slot %s seg %s chan %s to console" % (slot, seg, chan))
                completedResource.append(rsrcName)
        return retVal

    @staticmethod
    def plot(params):
        '''plot [-capture=real|complex|ci|cq] [-start=memoryAddress] [-samples=numSamples] [-format=(hex|dec|sci|general)]\n\nPlots the values from the specified digitizer\'s memory.\n\n-capture indicates how to treat the values in the capture memory.\nIf the -capture option is not specified, the default behavior is as if -capture=real was specified, which means each memory address holds 2 samples,\nand -samples is interpreted as the number of real samples to be processed.\nWhen -capture=complex, -capture=ci or -capture=cq is specified, each memory address holds 1 complex sample - an I,Q pair;\nand -samples is interpreted as the number of I,Q pairs to be processed.\nWhen ci is specified, the values in capture memory are treated as I,Q pairs but only the I component will be plotted.\nWhen cq is specified, the values in capture memory are treated as I,Q pairs but only the Q component will be plotted.\nWhen complex is specified, the plot will contain 2 waveforms: 1 for I component and 1 for Q component.\n\nPlots will start at memory address and contain the number of samples specified.\nIf -start is not specified, the default start memory offset is 0.\nIf -samples is not specified, the default number of samples is 1024.\n\n-format=hex plots the raw contents of the memory\n-format=dec plots the values interpreted as decimal values\n-format=sci plots the values interpreted as floating point values in scientific notation\n-format=general plots the contents interpreted as a voltage reading (floating point)\nIf -format is not specified, the default format is general.\n'''
        capture = params['capture']
        start = params['start']
        samples = params['samples']
        format = params['format']
        if capture is None:
            capture = 'real'
        if not (capture == 'ci' or capture == 'cq' or capture == 'real' or capture == 'complex'):
            print ("****Error****: invalid -capture option.  Valid capture options are real, complex, ci or cq")
            return
        if samples is None:
            samples = 1024
        if samples > 80000000:
            readTimeOut = 5 + (samples / 80000000)
            import InstrGeneric
            from InstrGeneric import TesterBus
            from TesterBus    import CAP
            TesterBus.tbus.socketReadTimeout(readTimeOut)
        if start is None:
            start = 0
        if format is constants.DEFAULT:
            format = constants.GENERAL
        if not (format == constants.GENERAL or format == 'hex' or format == 'dec' or format == 'sci' ):
            print ("****Error****: invalid -format option.  Valid format options are hex, dec, sci and general")
            return
        if samples < 2:
            print ("****Error****: number of samples %s is less than 2" % (samples))
            return False
        if samples > WdspDIG._MAX_SAMPLES_:
            print ("****Error****: number of samples %s is greater than the maximum memory size %s" % (samples, WdspDIG._MAX_SAMPLES_))
            return False
        if start < 0:
            print ("****Error****: starting sample offset %s is less than 0" % (start))
            return False
        if start >= WdspDIG._MAX_SAMPLES_:
            print ("****Error****: starting sample offset %s must be less than the maximum memory size %s" % (start, WdspDIG._MAX_SAMPLES_))
            return False
        if (start + samples) > WdspDIG._MAX_SAMPLES_:
            print ("****Error****: starting sample offset %s + number of samples %s is larger than the maximum memory size %s" % (start, samples, WdspDIG._MAX_SAMPLES_))
            return False
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        completedResource = []
        if capture != 'real':
            samples = samples * 2
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            #print ("slot = %s seq = %s rsrcName = %s" %(slot, seg, rsrcName))
            if rsrcName not in completedResource:
                #reg = WdspDIG._getDigAdcChan(slot, chan)
                reg = getRegister()
                reg.setResource(getResource(pin))
                data2 = []
                data = []
                status, data, data2 = WdspDIG._get_data(reg, capture, start, samples, format, True, data, data2, plot=True)
                plt = plotData(data, data2, capture, format, slot, seg, chan)
                completedResource.append(rsrcName)
        plt.show()
        return True

    @staticmethod
    def _chanToDDC(val):
        if int(val) % 2 == 1: # chan = 1 or 3
            retVal = 0
        else: # chan = 2 or 4
            retVal = 1
        return retVal

    @staticmethod
    def _setNco(reg, regAdc, slot, ddc, nco, adcclk):
        ncoEnable = True
        ncoVal = nco
      
        if nco == 'off':
            ncoEnable = False
            ncoVal = 0.0
        
        #print ("nco = %s ncoVal = %s ncoEnable = %s"%(nco, ncoVal, ncoEnable))
        ctrlAdr = WdspDIG._DDC_ADRS_[ddc][0]
        newVal = 0x10
        if ncoEnable is True:
            newVal = 0x40
            if adcclk == 0:
                print ("****Error****: unsupported adcclk")
                return

        # read and modify write DDC0/DDC1 IF mode and gain
        oldVal = regAdc.read(ctrlAdr)
        clearedVal = oldVal & ~(WdspDIG._DDC_CTRL_WIDTH_ << WdspDIG._DDC_CTRL_MODE_OFFSET_)
        writeVal = (newVal & (WdspDIG._DDC_CTRL_WIDTH_ << WdspDIG._DDC_CTRL_MODE_OFFSET_)) | clearedVal
        regAdc.write(ctrlAdr, writeVal)
        #print ("ncoEnable = %s _setNco() ctrAdr = %s oldVal = %s newVal = %s clearVal = %s writeVal = %s readbackVal = %s" %(ncoEnable, hex(ctrlAdr), hex(oldVal), hex(newVal), hex(clearedVal), hex(writeVal), hex(regAdc.read(ctrlAdr))))

        ftwMultiplier = int(1 << 48)
        if (ncoEnable is True):
            ftw = freq_to_ftw(ncoVal, adcclk)
            shift = 0
            splitVal = 0
            ddcFtwAddr = WdspDIG._DDC_FTW_ADRS_[ddc]
            endAdr = ddcFtwAddr + WdspDIG._DDC_FTW_NUM_ADRS_
            while ddcFtwAddr < endAdr:
                splitVal = (ftw >> shift) & 0xff # Split into 1 byte increments
                #print ("ddcFtwAddr = %s val = %s" %(hex(ddcFtwAddr), hex(splitVal)))
                regAdc.write(ddcFtwAddr, splitVal)
                ddcFtwAddr = ddcFtwAddr + 1
                shift = shift + 8

        # get converterRate
#        regKayak = WdspDIG._getKayak(slot)
#        WdspDIG._checkWait(regKayak) # if busy, wait ~10ms
#        regKayak.write("KAYAK.CLK_DDS_CSR_Kayak", ((3 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)) # select dig dds
#        WdspDIG._checkWait(regKayak) # if busy, wait ~10ms
#        regKayak.write("KAYAK.CLK_DDS_INS_Kayak", ((0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW | KAYAK.CLK_DDS_INS_Kayak_RW_WE)) # select freq tuning word
#        WdspDIG._checkWait(regKayak) # if busy, wait ~10ms
#        data0 = int(regKayak.read("KAYAK.CLK_DDS_DATA0_Kayak"))
#        data1 = int(regKayak.read("KAYAK.CLK_DDS_DATA1_Kayak"))
#        data2 = int(regKayak.read("KAYAK.CLK_DDS_DATA2_Kayak"))
#        data3 = int(regKayak.read("KAYAK.CLK_DDS_DATA3_Kayak"))
#        digFTW = ((0xffff & data3) << 48) | ((0xffff & data2) << 32) | ((0xffff & data1) << 16) | (0xffff & data0)
#        digConverterClock = digFTW/WdspDIG._DIG_FACTOR_

#        startAdr = WdspDIG._DDC_FTW_ADRS_[ddc]
#        endAdr = startAdr + WdspDIG._DDC_FTW_NUM_ADRS_
#        adr = startAdr
#        shift = 0
#        valHz = convert_to_hz(nco)
#        ftw = freq_to_ftw(int(valHz), digConverterClock)
#        while adr < endAdr:
#            one_val = 0xff & (ftw >> shift)
#            regAdc.write(adr, one_val)
#            time.sleep(WdspDIG._BUSY_SLEEP_)
#            adr = adr + 1
#            shift = shift + 8
        # Resync JESD
#        regHmc = WdspCommon._getDigHmc(slot)
#        regs = {'fpga' : reg,
#                 'hmc' : regHmc,
#                 'adc' : regAdc}
#        findpath("dig_reset.py")
#        import dig_reset
#        dig_reset.resync(regs)
        return True

    @staticmethod
    def _validTotalDecimation(val):
        if val not in list(WdspDIG._DEC_TOTAL_VAL_.keys()):
            print ("invalid decimation value: %s specified. Valid decimation values are: %s" %(val, sorted(WdspDIG._DEC_TOTAL_VAL_.keys())))
            return False
        return True

    @staticmethod
    def _validDecimationBlockVal(val1, val2):
        if val1 not in WdspDIG._DEC_BLOCK_1_VAL_:
            print ("%s is not a valid block1val. %s are the valid block1vals" % (val1, WdspDIG._DEC_BLOCK_1_VAL_))
            return False, 0
        if val2 not in WdspDIG._DEC_BLOCK_2_VAL_:
            print ("%s is not a valid block2val. %s are the valid block2vals" % (val2, WdspDIG._DEC_BLOCK_2_VAL_))
            return False, 0
        totalDecValue = val1 * val2
        if totalDecValue not in list(WdspDIG._DEC_TOTAL_VAL_.keys()):
            print ("%s is not a valid TotalDecimation value for provided block1val = %s, and block2val = %s" %(totalDecValue, val1, val2))
            return False, 0
        if ((val1 != WdspDIG._DEC_TOTAL_VAL_[totalDecValue][0]) or (val2 != WdspDIG._DEC_TOTAL_VAL_[totalDecValue][1])):
            print ("block1val = %s, and block2val = %s are not a valid combination for decimation value of %s" %(val1, val2, totalDecValue))
            return False, 0
        return True, totalDecValue

    @staticmethod
    def _getSampleRate(totalVal, adcclk):
        sampleRate = "N/A"
        if (totalVal > 0):
            sampleRate = float(adcclk)/float(totalVal)
        return sampleRate

    @staticmethod
    def _getDecTableEntry(sampleRate, totalDecVal):
        for index in WdspDIG._DEC_TABLE_:
            # if sampleRate is within the min, max limit
            if (sampleRate >= WdspDIG._DEC_TABLE_[index][WdspDIG._TABLE_minSampleRate_]) and (sampleRate <= WdspDIG._DEC_TABLE_[index][WdspDIG._TABLE_maxSampleRate_]):
                # if not the right decimation then move to next one
                if (totalDecVal != WdspDIG._UNUSED_DECIMATION_) and (totalDecVal != WdspDIG._DEC_TABLE_[index][WdspDIG._TABLE_totalDec_]):
                    continue
                else: # TODO: Check if needed - searching down the table to find first entry (QPLL1 first)
                    # check if the current item is having QPLL0 and the next item has the same decimation with same sample rate then move to next one
                    if (WdspDIG._DEC_TABLE_[index][WdspDIG._TABLE_QPLLSelect_] == WdspDIG._QPLL0_) and (WdspDIG._DEC_TABLE_[index][WdspDIG._TABLE_totalDec_] == WdspDIG._DEC_TABLE_[index+1][WdspDIG._TABLE_totalDec_]) and (float(sampleRate) == WdspDIG._DEC_TABLE_[index+1][WdspDIG._TABLE_maxSampleRate_]):
                        continue
                    #print ("_getDecTableIndex = %s, sampleRate = %s, decimate = %s " %(index, sampleRate, WdspDIG._DEC_TABLE_[index][WdspDIG._TABLE_totalDec_]))
                    return index
        return 0

    @staticmethod
    def _getLaneRate(slrFreqHz):
        slrFreqGbps = slrFreqHz * 1e-9
        if ((1.6875 <= slrFreqGbps) and (slrFreqGbps <= 3.375)):
            laneRate = 5
        elif ((3.375 <= slrFreqGbps) and (slrFreqGbps <= 6.75)):
            laneRate = 1
        elif ((6.75 <= slrFreqGbps) and (slrFreqGbps <= 12.5)):
            laneRate = 0
        else: # invalid
            print ("****Error****: invalid lane rate = %s (Gbps)" %(slrFreqGbps))
            return
        return laneRate

    @staticmethod
    def _resetAdcJesd(regAdc):
        regAdc.write(regaddr._PLL_STARTUP_CTRL_, 0x4f)	# reset ADC JESD
        regAdc.write(regaddr._PLL_STARTUP_CTRL_, 0x0f)
        regAdc.write(regaddr._PLL_CAL_, 0x0)
        regAdc.write(regaddr._PLL_CAL_, 0x04)
        regAdc.write(regaddr._PLL_CAL_, 0x0)
        return True

    @staticmethod
    def _getSysrefDivRatio(regHmc):
        retVal = regHmc.read(regaddr._CH11_SYSREF_DIV_)
        return (retVal & 0xf)

    @staticmethod
    def _getFpgaClkDiv(regHmc, slice):
        retVal = 0
        if slice == 1:
            retVal =  regHmc.read(regaddr._CH6_DIV_RATIO_0_) & 0xff
        else:
            retVal =  regHmc.read(regaddr._CH4_DIV_RATIO_0_) & 0xff
        return retVal

# Suspected unused code
#    @staticmethod
#    def _getDivRatio(regHmc):
#        #retVal = regHmc.read(WdspDIG._CH11_SYSREF_DIV_)
#        # only need check one location - all 3 have the same value
#        #regHmc.read(WdspDIG._CH3_OUT_CTRL_2_)
#        retVal = regHmc.read(regaddr._SYSREF_TIMER_CTRL_1_)
#        return (retVal & 0xf)

    @staticmethod
    def _changeDivRatios(slot, seg, regHmc, fpgaClkDiv, sysrefClkDiv):
        #print ("fpgaClkDiv = %s sysrefClkDiv = %s" %(fpgaClkDiv, sysrefClkDiv))
        if seg == 1:
            regHmc.write(regaddr._CH6_DIV_RATIO_0_, fpgaClkDiv)
            regHmc.write(regaddr._CH11_SYSREF_DIV_, sysrefClkDiv)
            regHmc.write(regaddr._CH7_SYSREF_DIV_, sysrefClkDiv)
        else:
            regHmc.write(regaddr._CH4_DIV_RATIO_0_, fpgaClkDiv)
            regHmc.write(regaddr._CH13_SYSREF_DIV_, sysrefClkDiv)
            regHmc.write(regaddr._CH5_SYSREF_DIV_, sysrefClkDiv)
        regHmc.write(regaddr._SYSREF_TIMER_CTRL_1_, sysrefClkDiv)
        return True

# Suspected unused code
#    @staticmethod
#    def _changeFpagaClkDiv(slot, seg, regHmc, fpgaClkDiv):
#        if seg == 1:
#            regHmc.write(regaddr._CH6_DIV_RATIO_0_, fpgaClkDiv)
#        else:
#            regHmc.write(regaddr._CH4_DIV_RATIO_0_, fpgaClkDiv)
#        return True

# Suspected unused code
#    @staticmethod
#    def _changeSysrefClkDiv(slot, seg, regHmc, sysrefClkDiv):
#        if seg == 1:
#            regHmc.write(regaddr._CH11_SYSREF_DIV_, sysrefClkDiv)
#            regHmc.write(regaddr._CH7_SYSREF_DIV_, sysrefClkDiv)
#        else:
#            regHmc.write(regaddr._CH13_SYSREF_DIV_, sysrefClkDiv)
#            regHmc.write(regaddr._CH5_SYSREF_DIV_, sysrefClkDiv)
#        regHmc.write(regaddr._SYSREF_TIMER_CTRL_1_, sysrefClkDiv)
#        return True

    @staticmethod
    def _getQpll(reg):
        return (WdspDIG._readFromPhyJesd(reg, 0x410) & 0x3)

    @staticmethod
    def _getQpllStr(val):
        retVal = ""
        if val == WdspDIG._QPLL0_:
            retStr = "QPLL0"
        elif val == WdspDIG._QPLL1_:
            retStr = "QPLL1"
        else: # should never get here
            retStr = "CPLL"
        return retStr

    @staticmethod
    def _changePllParams(reg, qpllSelect, D):
        if qpllSelect == 0: # Should never get here
            print ("CPLL is not supported")
            return
        WdspDIG._writeToPhyJesd(reg, 0x410, qpllSelect) # Select QPLL0 or QPLL1
        for xcvrNum in range(8):
            WdspDIG._writeToPhyJesd(reg, 0x24, xcvrNum) # Transceiver select
            readD = WdspDIG._drpReadXcvr(reg, 0x63) # Read D
            WdspDIG._drpWriteXcvr(reg, 0x63, ((readD & 0xfff8) | (D - 1))) # Set D = 0 or D = 1
        return True

    @staticmethod
    def _updateJesdSettings(reg, F, L, qpllSelect, D):
        WdspDIG._changePllParams(reg, qpllSelect, D)
        WdspDIG._writeToInternalJesd(reg, 0x20, F - 1)
        WdspDIG._writeToInternalJesd(reg, 0x28, L)
        return True

    @staticmethod
    def _clearAdcPllLol(regAdc):
        regAdc.write(regaddr._PLL_LOL_, 0x8)
        regAdc.write(regaddr._PLL_LOL_, 0x0)
        return True

# Suspected unused code
#    @staticmethod
#    def _setFirFilterDefaults(slot, seg):
#        i = 1
#        while i <= 2:
#            chan = (seg - 1)*2 + i
#            i = i + 1
#            regAdc =  WdspDIG._getDigAdcChan(slot, chan)
#            addr = WdspDIG._FIR_FILT_X_COEFF_FIRST_
#            regAdc.write(addr, 0xff)
#            regAdc.write(addr + 1, 0x7f)
#            addr = addr + 2
#            while addr <= WdspDIG._FIR_FILT_X_COEFF_LAST_:
#                regAdc.write(addr, 0)
#                addr = addr + 1
#            addr = WdspDIG._FIR_FILT_Y_COEFF_FIRST_
#            while addr <= WdspDIG._FIR_FILT_Y_COEFF_LAST_:
#                regAdc.write(addr, 0)
#                addr = addr + 1
#            regAdc.write(regaddr._XFER_FIR_COEFF_ADDR_, 0x1)
#        return True

    #-------------------------------------------------------------------------------------------------------------
    # Determine the DDC Downsampling Applied for Different ADC Decimation Settings
    # ADC Decimation QPLL      Downsampling
    #   1            both      8
    #   2            both      4
    #   3            both      4
    #   4            QPLL0     4
    #   4            QPLL1     2
    #   6            Both      2
    #   8            QPLL0     4
    #   8            QPLL1     2
    #  10            both      1
    #  12            both      1
    #  16            both      1
    #-------------------------------------------------------------------------------------------------------------
    @staticmethod
    def _getDownSampling(adcDecimation, QPLL):
        status = True
        downSampling = 1
        if (adcDecimation == 1):
            downSampling = 8
        elif (adcDecimation == 2 or adcDecimation == 3):        
            downSampling = 4
        elif (adcDecimation == 4 or adcDecimation == 8):
            if (QPLL == WdspDIG._QPLL0_):
                downSampling = 4
            else:
                downSampling = 2
        elif (adcDecimation == 6):
            downSampling = 2
        elif (adcDecimation == 10 or adcDecimation == 12 or adcDecimation == 16):
            downSampling = 1
        else:
            status = False
            print ("**** Error **** Unable to determine the downSampling for given adcDecimation = %s and QPLL = %s"%(adcDecimation, QPLL))
        return status, downSampling
        
    
    #-------------------------------------------------------------------------------------------------------------
    # Determine the tunning word based on swepts frequency and adcclk values.
    # 
    #--------------------------------------------------------------------------------------------------------------
    @staticmethod
    def _calculateTuningWord(regHmc, seg, freq, adcclk):
        tuningWord = 0
        ddcFreq = float(freq)
        if (ddcFreq != 0.0):
            #print("calculate tuning word")
            accumulatorSize = 1 << 48
            fpgaClkDiv = WdspDIG._getFpgaClkDiv(regHmc, seg)
            Fjesd = adcclk / fpgaClkDiv
            tuningWord = int(math.floor((ddcFreq * accumulatorSize) / Fjesd + 0.5) % accumulatorSize);
            #print ("*** _calculateTuningWord *** tuningWord = %s" %(hex(tuningWord)))
        return True, tuningWord
 
    #-------------------------------------------------------------------------------------------------------------
    # Determine the tunning word for sweptS test.
    # 
    #--------------------------------------------------------------------------------------------------------------
    @staticmethod
    def _calculateSweptSTuningWord(reg, regHmc, seg, freq, sweptSLoFreqOffset, adcclk, adcBlk1Dec):
        sweptSFreq = float(freq)
        accumulatorSize = 1 << 48
        ifFreq = 204.9e6
        fpgaClkDiv = WdspDIG._getFpgaClkDiv(regHmc, seg)
        Fjesd = adcclk / fpgaClkDiv
        QPLL = WdspDIG._getQpll(reg)
        status, downSample = WdspDIG._getDownSampling(adcBlk1Dec, QPLL) 
        if status == False:
            return False, 0     

        sampleRate = adcclk / (downSample * adcBlk1Dec)
        signalFreq = ifFreq - sweptSFreq
        Nyquist = sampleRate / 2
        NyquistBand = (int)(math.fabs(signalFreq) / Nyquist)
        loFreq = sweptSLoFreqOffset
        
        if (NyquistBand % 2 == 0):
            loFreq = loFreq + (math.fabs(signalFreq) - (NyquistBand * Nyquist))
        else:
            loFreq = loFreq + (((NyquistBand + 1) * Nyquist) - math.fabs(signalFreq))
        R = math.fmod(math.fabs(loFreq), sampleRate)
        #print ("### sampleRate = %s NyquistBand = %s loFreq = %s R = %s" %(sampleRate, NyquistBand, loFreq, R))
        
        tuningWord = int((R/sampleRate) * accumulatorSize)
        if (loFreq < 0.0):
             tuningWord = accumulatorSize - tuningWord
        #print ("### _calculateSweptSTuningWord ### tuningWord = %s" %(hex(tuningWord)))
        return True, tuningWord
 
    #-------------------------------------------------------------------------------------------------------------
    # Determine the ddcFreq based on tuningword, fpgaClkDiv and adcclk values.
    # 
    #--------------------------------------------------------------------------------------------------------------
    @staticmethod
    def _calculateDDCFreq(fpgaClkDiv, adcclk, tuneH, tuneL):
        accumulatorSize = 1 << 48
        Fjesd = adcclk / fpgaClkDiv
        tuningWord = (tuneH << 32) | tuneL
        ddcFreq = float(((tuningWord - 0.5) * Fjesd) / accumulatorSize)

        return ddcFreq
       
    #-------------------------------------------------------------------------------------------------------------
    # Determine if ADC 6dB gain should be On and if FPGA 2x gain should be on.
    # returns true if isAdc6dBGain and isFpga2xGain are valid, false otherwise.
    #--------------------------------------------------------------------------------------------------------------
    # ADC Dec=3  ADC NCO On  FPGA Dec=1  ADC 6dB On  FPGA Gain_2x  comment
    # ---------  ----------  ----------  ----------  ------------  ------------------------------------------------
    #    T          T           T           F           T          decimation=3 w/NCO
    #    T          T           F           N/A         N/A        not valid state
    #    T          F           T           F           F          decimation=3 no NCO
    #    T          F           F           N/A         N/A        not valid state
    #    F          T           T           T           F          decimation<=16 (but not 3) w/NCO
    #    F          T           F           F           T          decimation>16 w/NCO
    #    F          F           T           F           F          decimation<=16 (but not 3) no NCO (default)
    #    F          F           F           F           F          decimation>16 no NCO
    #--------------------------------------------------------------------------------------------------------------
    @staticmethod
    def _getGainControl(adcDecimation, fpgaDecimation, isNcoOn):
        isAdc6dBGain = False;
        isFpga2xGain = False;
        validState = True;  # the state is valid
        if (adcDecimation == 3):
            if (isNcoOn == 1):
                if (fpgaDecimation == 0):
                    isAdc6dBGain = False;
                    isFpga2xGain = True;
                else:
                    validState = False;
            else: # isNcoOn is False
                if (fpgaDecimation != 0):
                    validState = False;
        else: # adcDecimation != 3
            if (isNcoOn == 1):
                if (fpgaDecimation == 0):
                    isAdc6dBGain = True;
                    isFpga2xGain = False;
                else: # fpga decimation > 0
                    isAdc6dBGain = False;
                    isFpga2xGain = True;
        #print("_getGainControl():: val1 = %s val2 = %s isNco = %s isAdc6dBGain = %s isFpga2xGain = %s"%(adcDecimation, fpgaDecimation, isNcoOn, isAdc6dBGain, isFpga2xGain))
        return (validState, isAdc6dBGain, isFpga2xGain)
        
    @staticmethod
    def _getGain6dBStatus(isAdc6dBGain, isFpga2xGain):
        status = "Off"
        if ((isAdc6dBGain is True) and (isFpga2xGain is False)):
            status = "ADC"
        else:
            if ((isAdc6dBGain is False) and (isFpga2xGain is True)):
                status = "FPGA"
            else:
                if ((isAdc6dBGain is True) and (isFpga2xGain is True)):
                    status = "200%"
        return status

    @staticmethod
    def _setDecimationWithinGroup(reg, regAdc, ddc, decTableEntry, ncoVal):
        val1 = WdspDIG._DEC_TABLE_[decTableEntry][WdspDIG._TABLE_blk1Dec_]
        val2 = WdspDIG._DEC_TABLE_[decTableEntry][WdspDIG._TABLE_blk2Dec_]

        validState, isAdc6dBGain, isFpga2xGain = WdspDIG._getGainControl(val1, val2, ncoVal)
        if (validState is False):
            return False
        
        if (val1 > 1):
            # Set DDC0/DDC1 Decimation 0x310 or 0x330
            newVal = WdspDIG._DEC_RATE_SEL_1_[val1]
            oldVal = regAdc.read(WdspDIG._DDC_ADRS_[ddc][0]) # read from 0x310 for DDC0
            clearedVal = oldVal & ~(0x7 | WdspDIG._DDC_6DB_GAIN_CONTROL) # clear bits [0:2] and 6db gain
            if (isAdc6dBGain):
                writeVal = (newVal & 0x7) | WdspDIG._DDC_6DB_GAIN_CONTROL | clearedVal # set bits [0:2] amd 6db gain
            else:
                writeVal = (newVal & 0x7) | clearedVal # set bits [0:2]
            #print("write Adc6dBGain DDC_ADRS_[%s][0] = %s with value %s"%(ddc, hex(WdspDIG._DDC_ADRS_[ddc][0]), hex(writeVal)))
            regAdc.write(WdspDIG._DDC_ADRS_[ddc][0], writeVal)
    
            # Set DDC0/DDC1 Decimation 0x311 or 0x331
            writeVal = WdspDIG._DEC_RATE_SEL_2_[val1]
            if (ddc != 0):
                writeVal = writeVal | 0x5 # Select Channel B ADC
            #print("write decimation DDC_ADRS_[%s][1] = %s with value %s"%(ddc, hex(WdspDIG._DDC_ADRS_[ddc][1]), hex(writeVal)))                
            regAdc.write(WdspDIG._DDC_ADRS_[ddc][1], writeVal)
                              
            dspVal = SAIL.DIG_DSP_REAL_OR_CMPLX_WE | SAIL.DIG_DSP_GAIN_2X_WE
            if (isFpga2xGain):
                dspVal = dspVal | SAIL.DIG_DSP_GAIN_2X
            if (ncoVal == 1):
                dspVal = dspVal | ((1 << SAIL.DIG_DSP_REAL_OR_CMPLX_OFFSET) & SAIL.DIG_DSP_REAL_OR_CMPLX)
            #print("##### _setDecimationWithinGroup() DIG_DSP = %s"%hex(dspVal))
            reg.write(SAIL.DIG_DSP, dspVal)
            
        return True
        
    @staticmethod
    def _setDecimation(params, slot, seg, reg, chan, ddc, regAdc, regHmc, tableEntry, fpgaDecimStage, writeSampleRate, digConverterClockPrev, lastChanInSlotSegList, lastChanInSlotList, sweptsFreq, changeFreq, isCmplx):
        val1DecChanged = False
        changeDecGroup = False
        digTrgPosDelayPrev = 0
        digTrgNegDelayPrev = 0
        digTrgPosDelRead = reg.read(SAIL.DIG_TRG_POS_DEL) & SAIL.DIG_TRG_POS_DEL_VAL
        digTrgNegDelRead = reg.read(SAIL.DIG_TRG_NEG_DEL) & SAIL.DIG_TRG_NEG_DEL_VAL
        if (digConverterClockPrev <= 0) and ((digTrgPosDelRead > 0) or (digTrgNegDelRead > 0)):
            print ("****Error****: invalid digConverterClockPrev %s" % (digConverterClockPrev))
            return
        if digTrgPosDelRead > 0 and digTrgNegDelRead > 0:
            print ("***Warning***: Both DIG_TRG_POS_DEL and DIG_TRG_NEG_DEL are non-zero for slot %s chan %s." % (slot, chan))
        fpgaClkDivPrev = WdspDIG._getFpgaClkDiv(regHmc, seg)
        if digTrgPosDelRead > 0:
            digTrgPosDelayPrev = float((fpgaClkDivPrev/digConverterClockPrev)*digTrgPosDelRead)
        if digTrgNegDelRead > 0:
            digTrgNegDelayPrev = float((fpgaClkDivPrev/digConverterClockPrev)*digTrgNegDelRead)
        # Please keep this comment about traceability of the information up to date.
        # See Peter Ho's spreadsheet WDSP/D AD9689 ADC design info as per date stamp 2020-03-03 11:56:00 
        # of http://pdeng.ltx.com/projects/swordfish/phase3-design/HW-Analog./WDSPD_AD9689_design_info.xlsx
        # and Support Lib: /vobs/idrivers/support_lib/wdsp_dig/WDSPADCSupport.cpp WDSPADCSupport::SetDecimation
        val1 = WdspDIG._DEC_TABLE_[tableEntry][WdspDIG._TABLE_blk1Dec_]
        val2 = WdspDIG._DEC_TABLE_[tableEntry][WdspDIG._TABLE_blk2Dec_]
        #print("val1 = %s val2 = %s sweptsFreq = %s fpgaDecimStage = %s"%(val1, val2, sweptsFreq, fpgaDecimStage)) 
        if (sweptsFreq != None and sweptsFreq != 0.0):
            val2 = fpgaDecimStage
        #print("******   val1 = %s val2 = %s"%(val1, val2)) 
            
        prevVal = (regAdc.read(regaddr._CHIP_DECIMATION_ADR_) & WdspDIG._CHIP_DECIMATION_WIDTH_)
        prevDecGroup = WdspDIG._CHIP_DECIMATION_RATIOS_[prevVal]
        # set val1 to ADC_DECIM, val2 to FPGA_DSP_DECIM, and REAL_OR_CMPLX
        qpllSelect = WdspDIG._DEC_TABLE_[tableEntry][WdspDIG._TABLE_QPLLSelect_]
        if qpllSelect == WdspDIG._QPLL1_:
            decGroup = WdspDIG._DECIMATION_GROUPS_QPLL1_[val1]
        else:
            decGroup = WdspDIG._DECIMATION_GROUPS_QPLL0_[val1]
        try:
            val = WdspDIG._CHIP_DECIMATION_RATIOS_TO_VALS_[decGroup]
        except:
            WdspDIG._printChipDecError(decGroup)
            return
        if prevDecGroup != decGroup:
            changeDecGroup = True
        else:
            changeDecGroup = False
        # setup for changing decimation
        if changeDecGroup:
            regAdc.write(regaddr._JESD_LINK_CONTROL_1_, 0x15) # Power down ADC JESD
            chipMode = 0
            if val1 != 1: # if decimation is 1, chip  mode is 0x0 else chipmode is 0x3
                chipMode = 3
            newVal = chipMode
            oldVal = regAdc.read(regaddr._DDC_CHIP_MODE_ADR_) & WdspDIG._DDC_CHIP_MODE_WIDTH_
            if newVal != oldVal:
                val1DecChanged = True
            clearedVal = oldVal & ~(0xf)
            newVal = (newVal & 0xf) | clearedVal
            regAdc.write(regaddr._DDC_CHIP_MODE_ADR_, newVal)
            regAdc.write(regaddr._CHIP_DECIMATION_ADR_, val & WdspDIG._CHIP_DECIMATION_WIDTH_)

        if (val1 > 1):
            ncoVal = isCmplx            
            isAdc6dBGain = False
            isFpga2xGain = False            
            validState = True
            if (sweptsFreq is None or sweptsFreq==0.0):
                validState, isAdc6dBGain, isFpga2xGain = WdspDIG._getGainControl(val1, val2, ncoVal)
                if (validState is False):
                    print ("****error****: invalid state: Invalid combination ADCDecimation = %s, FpgaDecimation = %s, isComplex = " % (val1, val2, ncoVal))
                    return            
            # Set DDC0/DDC1 Decimation 0x310 or 0x330
            newVal = WdspDIG._DEC_RATE_SEL_1_[val1]
            oldVal = regAdc.read(WdspDIG._DDC_ADRS_[ddc][0]) # read from 0x310 for DDC0
            clearedVal = oldVal & ~(0x7 | WdspDIG._DDC_6DB_GAIN_CONTROL) # clear bits [0:2] and 6db gain
            if (isAdc6dBGain):
                writeVal = (newVal & 0x7) | WdspDIG._DDC_6DB_GAIN_CONTROL | clearedVal # set bits [0:2] amd 6db gain
            else:
                writeVal = (newVal & 0x7) | clearedVal # set bits [0:2]
            #print("isAdc6dBGain = %s isFpga2xGain = %s write Adc6dBGain DDC_ADRS_[%s][0] = %s with value %s"%(isAdc6dBGain, isFpga2xGain, ddc, hex(WdspDIG._DDC_ADRS_[ddc][0]), hex(writeVal)))
            regAdc.write(WdspDIG._DDC_ADRS_[ddc][0], writeVal)

            # Set DDC0/DDC1 Decimation 0x311 or 0x331
            writeVal = WdspDIG._DEC_RATE_SEL_2_[val1]
            if (ddc != 0):
                writeVal = writeVal | 0x5 # Select Channel B ADC
            #print("write decimation DDC_ADRS_[%s][1] = %s with value %s"%(ddc, hex(WdspDIG._DDC_ADRS_[ddc][1]), hex(writeVal)))                
            regAdc.write(WdspDIG._DDC_ADRS_[ddc][1], writeVal)

            dspVal = SAIL.DIG_DSP_REAL_OR_CMPLX_WE | SAIL.DIG_DSP_GAIN_2X_WE
            if (isFpga2xGain is True  or (sweptsFreq != None and sweptsFreq != 0.0)):
                dspVal = dspVal | SAIL.DIG_DSP_GAIN_2X

            if ((ncoVal == 1) or (sweptsFreq is not None and sweptsFreq != 0.0)):
                dspVal = dspVal | ((1 << SAIL.DIG_DSP_REAL_OR_CMPLX_OFFSET) & SAIL.DIG_DSP_REAL_OR_CMPLX)
            #print("DIG_DSP = %s"%hex(dspVal))
            reg.write(SAIL.DIG_DSP, dspVal)

            if changeDecGroup:
                # Set DDC2/DDC3 Decimation 0x350 and 0x370
                newVal = WdspDIG._DEC_RATE_SEL_3_[val1]
                oldVal = regAdc.read(WdspDIG._DDC_ADRS_[2][0]) # read from 0x350 for DDC2
                clearedVal = oldVal & ~(0x7) # clear bits [0:2]
                writeVal = (newVal & 0x7) | clearedVal # set bits [0:2]
                regAdc.write(WdspDIG._DDC_ADRS_[2][0], writeVal) # write to 0x350 for DDC2
                oldVal = regAdc.read(WdspDIG._DDC_ADRS_[3][0]) # read from 0x370 for DDC3
                clearedVal = oldVal & ~(0x7) # clear bits [0:2]
                writeVal = (newVal & 0x7) | clearedVal # set bits [0:2]
                regAdc.write(WdspDIG._DDC_ADRS_[3][0], writeVal) # write to 0x370 for DDC3

                # Set DDC2/DDC3 Decimation 0x351 and 0x371
                writeVal = WdspDIG._DEC_RATE_SEL_4_[val1]
                regAdc.write(WdspDIG._DDC_ADRS_[2][1], writeVal) # write to 0x351 for DDC2
                writeVal = writeVal | 0x5 # Select Channel B ADC
                regAdc.write(WdspDIG._DDC_ADRS_[3][1], writeVal) # write to 0x371 for DDC3
        else:
            dspVal = SAIL.DIG_DSP_REAL_OR_CMPLX_WE | SAIL.DIG_DSP_GAIN_2X_WE
            if (sweptsFreq is not None and sweptsFreq != 0.0):
                #print ("###### setDecimation Enable DIG_DSP_REAL_OR_CMPLX_OFFSET and GAIN_2X")
                dspVal = dspVal | SAIL.DIG_DSP_GAIN_2X
                dspVal = dspVal | ((1 << SAIL.DIG_DSP_REAL_OR_CMPLX_OFFSET) & SAIL.DIG_DSP_REAL_OR_CMPLX)
                
            #print("DIG_DSP = %s"%hex(dspVal))
            reg.write(SAIL.DIG_DSP, dspVal)

        L = WdspDIG._DEC_TABLE_[tableEntry][WdspDIG._TABLE_L_]
        M = WdspDIG._DEC_TABLE_[tableEntry][WdspDIG._TABLE_M_]
        fpgaClkDiv =  float(decGroup) * float(L) / float(M)
        fpgaClkDiv = float(fpgaClkDiv)/float(WdspDIG._N_PRIME_)
        fpgaClkDiv = float(fpgaClkDiv)/10.0
        fpgaClkDiv = fpgaClkDiv * 8 * 40
        dPathDelVal = 0
        adcclk = writeSampleRate * WdspDIG._DEC_TABLE_[tableEntry][WdspDIG._TABLE_totalDec_]
        #print ("adcclk = %s" %(adcclk))
        if (sweptsFreq == 0.0):
            if (val2 == 0) and (val1 != 16):
                dPathDelVal = WdspDIG._TBLOCK1_DELAY_[val1]
            elif val1 == 10:
                dPathDelVal = WdspDIG._TBLOCK2_10_DELAY_[val2]
            elif val1 == 12:
                if adcclk > WdspDIG._DDS_2500M_ :
                    dPathDelVal = WdspDIG._TBLOCK2_12_DELAY_OVER_2500M_[val2]
                else:
                    dPathDelVal = WdspDIG._TBLOCK2_12_DELAY_[val2]
            elif val1 == 16:
                if adcclk > WdspDIG._DDS_2500M_ :
                    dPathDelVal = WdspDIG._TBLOCK2_16_DELAY_OVER_2500M_[val2]
                else:
                    dPathDelVal = WdspDIG._TBLOCK2_16_DELAY_[val2]          
        else:  # FPGA DDC is used
            if (val1 == 16):
                if adcclk > WdspDIG._DDS_2500M_ :
                    dPathDelVal = WdspDIG._FPGA_DDC_DPATH_DELAY2_16_[val2]
                else:
                    dPathDelVal = WdspDIG._FPGA_DDC_DPATH_DELAY2_NOM_[val2]
            else:
                dPathDelVal = WdspDIG._FPGA_DDC_DPATH_DELAY1_[val1]
                
            
        #print("DIG_DPATH_DEL for ADC Dec %s FGPA Dec Stages %s = %s" % (val1, val2, hex(dPathDelVal)))  # debug output
        reg.write(SAIL.DIG_DPATH_DEL, (SAIL.DIG_DPATH_DEL_VAL_WE | (dPathDelVal << SAIL.DIG_DPATH_DEL_VAL_OFFSET)))

        if changeFreq or changeDecGroup: # TODO: Double check with Peter
            D = WdspDIG._DEC_TABLE_[tableEntry][WdspDIG._TABLE_PLLD_]
            F = WdspDIG._DEC_TABLE_[tableEntry][WdspDIG._TABLE_F_]
            lanesUsedMask = 0;
            for i in range(L):
                lanesUsedMask |= (0x1 << i);
            # Set (L) # of Lanes
            newVal = L - 1
            oldVal = regAdc.read(regaddr._JESD_PARAM_L_)
            clearedVal = oldVal & ~(0xf)
            writeVal = (newVal & 0xf) | clearedVal
            regAdc.write(regaddr._JESD_PARAM_L_, writeVal)
            # Set (M) # of converters
            regAdc.write(regaddr._JESD_PARAM_M_, M - 1)
            regAdc.write(regaddr._JESD_PARAM_F_, F - 1)
            slrFreqHz = adcclk * (M * WdspDIG._N_PRIME_ * 10 / 8 / L / decGroup)
            newVal = WdspDIG._getLaneRate(slrFreqHz)
            regAdc.write(regaddr._PLL_CONTROL_, newVal << 4)
            regAdc.write(regaddr._SPI_CONFIG_B_, 0x2) # Datapath soft reset
            regAdc.write(regaddr._JESD_LINK_CONTROL_1_, 0x14) # power up ADC JESD

            # Reset ADC JESD
            WdspDIG._resetAdcJesd(regAdc)

            # Change Div Ratios
            sysrefClkDiv = 0xc
            if decGroup == 10:
                sysrefClkDiv = 0xf
            WdspDIG._changeDivRatios(slot, seg, regHmc, int(fpgaClkDiv), sysrefClkDiv)

            # Update previous DIG_TRG_POS_DEL & DIG_TRG_NEG_DEL to keep same delay in accordance to new decimation
            digConverterClock = WdspDIG._getConverterRate(slot)
            if digTrgPosDelayPrev > 0:
                digTrgPosDelNew = int(digTrgPosDelayPrev*(digConverterClock/fpgaClkDiv)+0.5)
                reg.write(SAIL.DIG_TRG_POS_DEL, (digTrgPosDelNew | SAIL.DIG_TRG_POS_DEL_VAL_WE))
            if digTrgNegDelayPrev > 0:
                digTrgNegDelNew = int(digTrgNegDelayPrev*(digConverterClock/fpgaClkDiv)+0.5)
                reg.write(SAIL.DIG_TRG_NEG_DEL, (digTrgNegDelNew | SAIL.DIG_TRG_NEG_DEL_VAL_WE))
            # Update JESD Settings
            WdspDIG._updateJesdSettings(reg, F, lanesUsedMask, qpllSelect, D)
        if (chan == lastChanInSlotList[slot]):
            # Resync JESD
            regs = {'fpgaS1' : WdspCommon._getSailboat(slot, 1),
                    'fpgaS2' : WdspCommon._getSailboat(slot, 2),
                     'adcS1' : WdspCommon._getDigAdcChan(slot, 1),
                     'adcS2' : WdspCommon._getDigAdcChan(slot, 2),
                     'adcS3' : WdspCommon._getDigAdcChan(slot, 3),
                     'adcS4' : WdspCommon._getDigAdcChan(slot, 4),
                       'hmc' : WdspCommon._getDigHmc(slot)}
            sync(regs, slot)
            completedResource = []
            for slotA, segA, chanA, pinA in  params.pins.pinContext:
                if (int(chanA)-1)%2 == 0:
                    rsrcNameA = pinA.resourceName[:-2]
                    if rsrcNameA not in completedResource:
                        newRegAdc = WdspCommon._getDigAdcChan(slotA, chanA)
                        # Clear Adc PLL LOL
                        WdspDIG._clearAdcPllLol(newRegAdc)
                        completedResource.append(rsrcNameA)
            # Set FIR Filter Defaults
            #WdspDIG._setFirFilterDefaults(slot, seg)
        if (chan == lastChanInSlotSegList[slot][seg]):
            reg38Stat = WdspDIG._readFromInternalJesd(reg, 0x38)
            reg1cStat = WdspDIG._readFromInternalJesd(reg, 0x1C)
            sleep(WdspDIG._SLEEP_TIME_)
            reg1cStat = WdspDIG._readFromInternalJesd(reg, 0x1C)
            reg3cStat = WdspDIG._readFromInternalJesd(reg, 0x3C)
            firCoeffX0 = regAdc.read(regaddr._FIR_FILT_X_COEFF_0_)
            firCoeffX1 = regAdc.read(regaddr._FIR_FILT_X_COEFF_1_)
            expectedL = 0x0
            for lane in range(L):
                expectedL = (expectedL | 0xe << 4*lane)
            if ((reg38Stat == 0x10001) and (reg1cStat == 0) and (reg3cStat == expectedL) and (firCoeffX0 == 0xFF) and (firCoeffX1 == 0x7F)):
                print ("All sync status registers are the expected value for slot %s seg %s." % (slot, seg))
            else:
                print (("Slot %s Seg %s" % (slot, seg)), end=' ') 
                print ("JESD Sync Status (0x38) = %s" %hex(reg38Stat))
                print ("JESD Link Error Status (0x1C) = %s" %hex(reg1cStat))
                print ("JESD Debug Status (0x3C) = %s" %hex(reg3cStat))
                print ("ADC FIR Coeff (0xE00) = %s" %hex(firCoeffX0))
                print ("ADC FIR Coeff (0xE01) = %s" %hex(firCoeffX1))
        #print("prior to set DIG_DSP:: val2 = %s"%(val2))
        reg.write(SAIL.DIG_DSP, (SAIL.DIG_DSP_FPGA_DSP_DECIM_WE | (val2 << SAIL.DIG_DSP_FPGA_DSP_DECIM_OFFSET)))
        pass

    @staticmethod
    def _getREX_str(val):
        if (val < 0) or (val > 31):
            return "Undefined!"
        elif (val == 0):
            return "Full Speed"
        else:
            return "Full Speed divided by " + str(val+1)

    @staticmethod
    def displaydfa(params):
        '''displaydfa [-opts=ipp|opa|dta|dcpl|dmrx|isdc].\n\nWhen -opts is specified, this command dumps the specifed debug log related to the Data Fast Access (DFA) DMA engine.\nWhen -opts is not specified, this command dumps basic DFA control & status information.\n'''
        completedResource = []
        logs = params['opts']
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = getRegisterBus(slot, seg).getBusResourceGroup().getName()
            if rsrcName not in completedResource:
                reg = getRegister()
                reg.setResource(rsrcName)
                completedResource.append(rsrcName)

                if logs is None:
                    dfa_csr_reg_x1e00       = (reg.read(DFA.DFA_CSR) & 0xFFFFFFFF)
                    dfa_dma_csr_reg_x1e04   = (reg.read(DFA.DFA_DMA_CSR) & 0xFFFFFFFF)
                    dfa_dma_cpu_l_reg_x1e08 = (reg.read(DFA.DFA_DMA_CPU_L) & 0xFFFFFFFF)
                    dfa_dma_cpu_u_reg_x1e0c = (reg.read(DFA.DFA_DMA_CPU_U) & 0xFFFFFFFF)
                    # extract the dfa_rate from DFA_CSR.REX
                    dfa_rate = (dfa_csr_reg_x1e00 & DFA.DFA_CSR_REX) >> DFA.DFA_CSR_REX_OFFSET
                    dfa_rate_str = WdspDIG._getREX_str(dfa_rate)
                    print ("DFA info for slot %d segment %d resource %s" % (slot,seg,rsrcName))
                    print ("  DFA Rate Select (%s) : %s" % (hex(dfa_rate), dfa_rate_str))
                    #"0x"+''.join('{:08x}'.format(val)
                    #print ("  DFA_CSR = %s" % hex(dfa_csr_reg_x1e00))
                    #print ("  DFA_DMA_CSR = %s" % hex(dfa_dma_csr_reg_x1e04))
                    #print ("  DFA_DMA_CPU_U = %s" % hex(dfa_dma_cpu_u_reg_x1e0c))
                    #print ("  DFA_DMA_CPU_L = %s" % hex(dfa_dma_cpu_l_reg_x1e08))
                    print ("  DFA_CSR = %s" % "0x"+''.join('{:08x}'.format(dfa_csr_reg_x1e00)))
                    print ("  DFA_DMA_CSR = %s" % "0x"+''.join('{:08x}'.format(dfa_dma_csr_reg_x1e04)))
                    print ("  DFA_DMA_CPU_U = %s" % "0x"+''.join('{:08x}'.format(dfa_dma_cpu_u_reg_x1e0c)))
                    print ("  DFA_DMA_CPU_L = %s" % "0x"+''.join('{:08x}'.format(dfa_dma_cpu_l_reg_x1e08)))
                    continue
                else:
                    if (logs != "ipp") and (logs != "opa") and (logs != "dta") and (logs != "dcpl") and (logs != "dmrx") and (logs != "isdc"):
                        print ("%s is NOT a valid DFA log type!" % logs)
                        return
                    print ("%s log for slot %d segment %d resource %s" % (logs,slot,seg,rsrcName))

                if logs == "ipp":
                    reg.write(DFA.DFA_IPP_LOG_PTR, DFA.DFA_IPP_LOG_PTR_RADR_WE | 0)
                    logDat = reg.dmaRead(DFA.DFA_IPP_LOG_RDAT, 8192)
                    for logEntry in range(1024):
                        if (logEntry%32 == 0):
                            print ("\nAddr RTC     WCnt  BCnt   Tag    CPUL  P   Stat Rq  LR  Err RqID   CplID   RAW")
                            print ("                                                Cpl Cpl\n")
                        logIndex = logEntry*8;
                        DW0 = int(abs(logDat[logIndex]))
                        DW1 = int(abs(logDat[logIndex+1]))
                        DW2 = int(abs(logDat[logIndex+2]))
                        cmpl = logDat[logIndex+4]
                        if (cmpl & 0x1000 == 1):
                            print ("%-4s %-7s Trig: %-1s      Logen: %-1s                      %-4s" % (logEntry,hex((DW0>>8)&0xfffff),(DW0>>6)&1,(DW0>>7)&1,hex(DW0&0x3f)))
                        else:
                            print ("%-4s %-7s %-5s %-6s %-4s   %-5s %-3s %-3s  %-3s %-3s %-3s %-6s %-6s  %-24s" % (logEntry,hex(cmpl&0x7ff),hex(DW1&0x7ff),hex((DW0>>16)&0x1fff),hex(DW2&0xff),hex(DW0&0xfff),hex((DW1>>14)&0x1),hex((DW1>>11)&0x7),hex((DW0>>30)&0x1),hex((DW0>>29)&0x1),hex((DW0>>12)&0xf),hex((DW1>>16)&0xffff),hex((DW2>>8)&0xffff),"0x"+''.join('{:08x}'.format(i) for i in [DW2,DW1,DW0])))

                if logs == "opa":
                    reg.write(DFA.DFA_OPA_LOG_PTR, DFA.DFA_OPA_LOG_PTR_RADR_WE | 0)
                    logDat = reg.dmaRead(DFA.DFA_OPA_LOG_RDAT, 8192)
                    for logEntry in range(1024):
                        if (logEntry%32 == 0):
                            print ("\nAddr RTC     Type   WCnt   Tag    CPUU       CPUL       Err RqID   CplID   RAW\n")
                        logIndex = logEntry*8;
                        DW0 = int(abs(logDat[logIndex]))
                        DW1 = int(abs(logDat[logIndex+1]))
                        DW2 = logDat[logIndex+2]
                        DW3 = logDat[logIndex+3]
                        cmpl = logDat[logIndex+4]
                        if (cmpl & 0x1000 == 1):
                            print ("%-4s %-7s CMPLN: Trig   %-1s      Logen:     %-1s          %-4s" % (logEntry,hex((DW0>>8)&0xfffff),(DW0>>6)&1,(DW0>>7)&1,hex(DW0&0x3f)))
                        else:
                            print ("%-4s %-7s %-5s  %-6s %-4s   %-10s %-10s     %-5s  %-5s   %-32s" % (logEntry,hex(cmpl&0x7ff),getMemType((DW2>>11)&0xf),hex(DW2&0x7ff),hex(DW3&0xff),hex(DW1),hex(DW0),hex((DW2>>16)&0xffff),hex((DW3>>8)&0xffff),"0x"+''.join('{:08x}'.format(i) for i in [DW3,DW2,DW1,DW0])))

                if logs == "dta":
                    reg.write(DFA.DFA_DBG_DTA_P, 0)
                    logDat = reg.dmaRead(DFA.DFA_DBG_DTA, 8192)
                    for logEntry in range(4096):
                        if (logEntry%32 == 0):
                            print ("\nAddr Cmd       WCnt  SegAdr   CPUU       CPUL       RAW\n")
                        logIndex = logEntry*2;
                        DW0 = int(abs(logDat[logIndex]))
                        DW1 = int(abs(logDat[logIndex+1]))&0xf
                        if DW1 == 1:
                            print ("%-4s SegAdr          %-8s                       %-3s,%-10s" % (logEntry,hex(DW0&0xffffff),hex(DW1),hex(DW0)))
                        elif DW1 == 2:
                            print ("%-4s CpuAdrL                             %-10s %-3s,%-10s" % (logEntry,hex(DW0),hex(DW1),hex(DW0)))
                        elif DW1 == 3:
                            print ("%-4s CpuAdrH                  %-10s            %-3s,%-10s" % (logEntry,hex(DW0),hex(DW1),hex(DW0)))
                        elif DW1 == 5:
                            print ("%-4s XfrCpuSeg %-5s                                %-3s,%-10s" % (logEntry,hex(DW0&0x7ff),hex(DW1),hex(DW0)))
                        elif DW1 == 6:
                            print ("%-4s XfrSegCpu %-5s                                %-3s,%-10s" % (logEntry,hex(DW0&0x7ff),hex(DW1),hex(DW0)))
                        elif DW1 == 0xc:
                            print ("%-4s TableEnd                                       %-3s,%-10s" % (logEntry,hex(DW1),hex(DW0)))
                        else:
                            print ("%-4s Unknown                                        %-3s,%-10s" % (logEntry,hex(DW1),hex(DW0)))

                if logs == "dcpl":
                    reg.write(DFA.DFA_DBG_DCPL_P, 0)
                    logDat = reg.dmaRead(DFA.DFA_DBG_DCPL, 16384)
                    for logEntry in range(1024):
                        if (logEntry%32 == 0):
                            print ("\nAddr CTR Data\n")
                        logIndex = logEntry*2;
                        DW0 = int(abs(logDat[logIndex]))
                        DW1 = logDat[logIndex+1]
                        tag = DW1&0xF
                        print ("%-4s %-2s  %-10s" % (logEntry,tag,hex(DW0)))

                if logs == "dmrx":
                    reg.write(DFA.DFA_DBG_DMRX_P, 0)
                    logDat = reg.dmaRead(DFA.DFA_DBG_DMRX, 2048)
                    for logEntry in range(256):
                        if (logEntry%32 == 0) :
                            print ("\nAddr Cmd Tag Length CPUU       CPUL       RAW\n")
                        logIndex = logEntry*8;
                        DW0 = int(abs(logDat[logIndex]))
                        DW1 = int(abs(logDat[logIndex+1]))
                        DW2 = int(abs(logDat[logIndex+2]))
                        DW3 = int(abs(logDat[logIndex+3]))
                        cmd = logDat[logIndex+4]&0xf
                        if cmd == 7:
                            print ("%-4s WR      %-3s    %-10s %-10s %-3s,%-32s" % (logEntry,hex(DW0&0xff),hex(DW2),hex(DW1),hex(cmd),"0x"+''.join('{:08x}'.format(i) for i in [DW3,DW2,DW1,DW0])))
                        elif cmd == 6:
                            print ("%-4s RD  %-3s %-3s    %-10s %-10s %-3s,%-32s" % (logEntry,hex((DW0>>10)&0xf),hex(DW0&0xff),hex(DW2),hex(DW1),hex(cmd),"0x"+''.join('{:08x}'.format(i) for i in [DW3,DW2,DW1,DW0])))
                        elif cmd == 3:
                            print ("%-4s DAT                                  %-3s,%-32s" % (logEntry,hex(cmd),"0x"+''.join('{:08x}'.format(i) for i in [DW3,DW2,DW1,DW0])))
                        else:
                            print ("%-4s Unknown                              %-3s,%-32s" % (logEntry,hex(cmd),"0x"+''.join('{:08x}'.format(i) for i in [DW3,DW2,DW1,DW0])))

                if logs == "isdc":
                    reg.write(DFA.DFA_DBG_ISDC_P, 0)
                    logDat = reg.dmaRead(DFA.DFA_DBG_ISDC, 128)
                    for logEntry in range(16):
                        if (logEntry%32 == 0) :
                            print ("\nAddr Cmd Tag XfrCnt SRC CPUU       CPUL       RAW\n")
                        logIndex = logEntry*4;
                        DW0 = int(abs(logDat[logIndex]))
                        DW1 = int(abs(logDat[logIndex+1]))
                        DW2 = int(abs(logDat[logIndex+2]))
                        cmd = (DW2>>20)&0xf
                        if cmd == 7:
                            print ("%-4s Mwr %-3s %-4s   %-3s %-10s %-10s %-3s,%-26s" % (logEntry,hex((DW2>>10)&0xf),hex(DW2&0x3ff),hex((DW2>>16)&0xf),hex(DW1),hex(DW0),hex(cmd),"0x"+''.join('{:08x}'.format(i) for i in [DW2,DW1,DW0])))
                        elif cmd == 6:
                            print ("%-4s Mrd %-3s %-4s       %-10s %-10s %-3s,%-26s" % (logEntry,hex((DW2>>10)&0xf),hex(DW2&0x3ff),hex(DW1),hex(DW0),hex(cmd),"0x"+''.join('{:08x}'.format(i) for i in [DW2,DW1,DW0])))
                        else:
                            print ("%-4s Unk                                      %-3s,%-32s" % (logEntry,hex(cmd),"0x"+''.join('{:08x}'.format(i) for i in [DW2,DW1,DW0])))

    @staticmethod
    def prepare(params):
        '''prepare ([[-adcclk=freq] [-decimate=totalValue|(block1val,block2val)]] | [-samplerate=ratevalue]) ([-swepts=freq[,loFreqOffset]] | [-fddc=freq] | [-nco=freqVal]) [-samples=capSamples] [-addr=capAddr] [-utpsync=off|on] [-average=numAverage] [-loop=loopCount]\n\n
        Sets up the attributes for the next capture.\n\n-adcclk=freq will setup the converter rate.\n-decimate=totalvalue|(block1val,block2val) will setup the ADC9689 and FPGA decimation ratios.\n
        block1val refers to the ADC9689 decimation ratio. The valid values for it are: 1, 2, 3, 4, 6, 8, 10, 12, 16.\nblock2val refers to the FPGA decimation ratio. The valid values for it are: 1, 2, 4, 8, 16, 32, 64, 128, 256 and 512.\n
        block2val > 1 is only allowed when block1val is 10, 12 or 16.\n\n-fddc=freq is a generic way to setup the FPGA DDC tuning word.  When freq=off the FPGA DDC will be disable.\n\n-swepts=freq[,loFreqOffset] -will setup the DDC swepts information.\n
        When freq=off the FPGA DDC will be disable.\n When freq is not off the FPGA DDC Tuning Word will be programmed based on the provided frequency and loFreqOffset if it is specified otherwise a default of 5MHz of loFreqOffset will be used.\n\n-swepts and -fddc options are mutually exclusive.  If both are specified in the same prepare command, an error will be reported and no change should be made.\n  Also error should be reported and no change should be made if either -swepts=freq or -fddc=freq is used with -nco=freq and freq is any value other than freq=off.\n\n
        -nco=freqval will setup the digital downconversion NCO.\nfreqval=off will disable the NCO and result in a capture type of real (I only values) such that each capture memory address will contain 2 samples.\nA freqval > 0 will result in complex (I & Q) capture values such that each capture memory address will contain 1 complex sample, an (I,Q pair).\nThe valid values for freqval is greater than or equal to -(half of the adcclk) and less than or equal to (half of the adcclk)-lsb.\nFor example, for an adcclk of 2.0Ghz, the valid nco range would be between -1,000,000,000hz and 999,999,999hz\n\nChanging the NCO without changing the adcclk, samplerate or decimate will not cause a JESD sync to be performed.\nChanging the adcclk, samplerate or decimation will cause a JESD sync.\nWhen frequency, decimation or NCO are modified, Reorder data will be updated.\nThe adcclk, samplerate and NCO frequencies may be specified in floating point, scientific or engineering notation.\nWhen complex capture values are to be generated, -samples specifies the number of I,Q pairs to be captured.\n\nThe number of samples will be rounded up to the next mod 32 value for real or mod 16 value for complex samples.\nThe minimum sample count is 128 (a user specified value less than that will result in a capture of 128 samples).\ncapAddr will be the starting address of the first captured sample. Address needs to be modulo 16.\n\nIf UTP captures are enabled, the UTP period will be updated based on the sample count and decimation factor.\n\n-average can be used to specifiy the number of UTP\'s to be averaged. Valid values are 1 - 65535.\n-loop can be used to specify the number of triggers to be received before the capture engine disarms. Valid values are 1 - 65535.\nThe product of loops, averages and samples must not exceed the capture memory size.\n'''        
        minSamples = 128
        modAddr = 16
        b1val = 1
        b2val = 1
        changeFreq = False
        changeSamples = True
        changeAddr = True
        changeNco = False
        changeDecimation = True
        changeAvg = False
        changeLoops = False
        changeUTP = True
        changeUTPsync = False
        changeSwepts = False
        changeFddc = False
        utpsync = params['utpsync']
        if 'utpsync' in params:
            utpsync = params['utpsync']
            if 'off' in params['utpsync']:
                utpsync = SAIL.DIG_CONTROL_UTP_EN_WE
            elif 'on' in params['utpsync']:
                utpsync = SAIL.DIG_CONTROL_UTP_EN_WE | (1 << SAIL.DIG_CONTROL_UTP_EN_OFFSET)
            else:
                print ("utpsync: %s" % (utpsync))
                print ("Invalid utpsync option; valid values are off or on")
                return
            changeUTPsync = True
        average = params['average']
        averageCount = average
        loop = params['loop']
        loopCount = loop
        samples = params['samples']
        addr = params['addr']
        nco = params['nco']
        decimate = params['decimate']
        samplerate = params['samplerate']
        adcclk = params['adcclk']
        swepts = params['swepts']
        fddc = params['fddc']
        decVal = WdspDIG._UNUSED_DECIMATION_
        isCmplx = 0
        needAddr = False
        needDecimation = False
        needConverterRate = False
        needNco = False
        decTableEntry = 0
        writeSamples = 0
        calcSamples = False
        fpgaDecimStage = 0
        adcDecimate = 0
        updateSweptsCtrlNeeded = False
        writeAddr = 0
        mod2cap = 0

        if addr is None:
            addr = 0
            changeAddr = False
            needAddr = True
        else:
            if addr % modAddr != 0:
                print ("****Error****: addr %s must be a multiple of %s" % (addr, modAddr))
                return
            elif addr < 0:
                print ("****Error****: starting addr %s is less than 0" % (addr))
                return
            elif addr >= WdspDIG._MAX_SAMPLES_:
                print ("****Error****: starting addr %s must be less than the maximum memory size %s" % (addr, WdspDIG._MAX_SAMPLES_))
                return
            writeAddr = addr
        sweptsLoFreqOffset = 5.0e6
        sweptsFreq = 'off' 
        if swepts is not None and swepts != 'off':
            if fddc is not None and fddc != 'off':
                print ("****Error**** swepts and fddc can not be used in the same command")
                return
                            
            #if use loFreqOffset
            if ',' in swepts:
                sweptsSplit = swepts.split(',')
                sweptsFreq = float(sweptsSplit[0])
                sweptsLoFreqOffset = float(sweptsSplit[1])
            else:
                if swepts != 'off':
                    sweptsFreq = float(swepts)
            changeSwepts = True
        if fddc is not None:
            changeFddc = True
            
        if (nco is not None):
            if (nco != 'off'):
                isCmplx = 1
                if (swepts is not None and sweptsFreq != 'off'): # both nco and swepts are on, errors
                    print("****Error****: invalid setup. swepts and nco can not coexist at the same time")
                    return
                elif (fddc is not None and fddc != 'off'): #both nco and fddc are on, errors
                    print("****Error****: invalid setup. fddc and nco can not coexist at the same time")
                    return
            changeNco = True
            
        if decimate is not None:
            # use converter rate and decimation
            if ',' in decimate:
                # input is block1val,block2val
                decSplit = decimate.split(',')
                b1val = int(decSplit[0])
                b2val = int(decSplit[1])
                adcDecimate = b1val                
                
                # only validate if swepts is not used, since FPGA DDC works with all decimation
                if (((swepts is None) or (swepts is not None and sweptsFreq == 'off')) and (fddc is None or fddc == 'off')):
                    status, decVal = WdspDIG._validDecimationBlockVal(b1val, b2val)
                    if status is False:
                        return                
                else:
                    if (b2val < 2):  # minimum FPGA stage is 1==> so blk2val min is 2^1= 2
                        print ("**** Error****: invalid setup, minimum block2 decimation is 2 for fddc/swepts option")
                        return                    
                    decVal = b1val  # used to locate the tableEntry
                    fpgaDecimStage = int(math.log(b2val)/math.log(2))
            else:
                decVal = int(decimate)
                adcDecimate = decVal
                if WdspDIG._validTotalDecimation(decVal) is False:
                    return
       
        writeSampleRate = 0
        if adcclk is not None:
            changeFreq = True
            if (samplerate is not None):
                print ("****Error**** adcclk and samplerate can not be used in the same command")
                return
            if (adcclk < WdspDIG._DDS_MIN_ or adcclk > WdspDIG._DDS_MAX_):
                print ("****Error****: invalid converter rate = %s.  Converter rate must be between %s and %s." %(adcclk, WdspDIG._DDS_MIN_, WdspDIG._DDS_MAX_))
                return
            if decimate is not None:
                # calculate samplerate from converter rate and total decimation
                # for swepts case: decVal is b1val, 
                # for normal case: decVal is totalDec of b1val * b2val
                writeSampleRate = float(adcclk) / float(decVal)
            else:
                needDecimation = True
        else:
            if samplerate is not None:   # use samplerate
                if decimate is not None:
                    print ("****Error**** samplerate and decimate can not be used in the same command")
                    return
                if (samplerate < float(WdspDIG._DDS_MIN_/8192)) or (samplerate > float(WdspDIG._DDS_MAX_)):
                    print ("****Error****: invalid samplerate = %s.  Samplerate must be between %s and %s." %(float(samplerate), float(WdspDIG._DDS_MIN_/8192), float(WdspDIG._DDS_MAX_)))
                    return
                writeSampleRate = float(samplerate)
            elif decimate is not None:
                needConverterRate = True
            else: #nothing change, dont need to reset clk and freq info
                changeDecimation = False
        if averageCount is not None:
            if (averageCount < WdspDIG._MIN_AVERAGE_COUNT_) or (averageCount > WdspDIG._MAX_AVERAGE_COUNT_):
                print ("****Error****: invalid numAverage = %s.  numAverage must be between %s and %s." %(averageCount, WdspDIG._MIN_AVERAGE_COUNT_, WdspDIG._MAX_AVERAGE_COUNT_))
                return
        if loopCount is not None:
            if (loopCount < WdspDIG._MIN_LOOP_COUNT_) or (loopCount > WdspDIG._MAX_LOOP_COUNT_):
                print ("****Error****: invalid loopCount = %s.  loopCount must be between %s and %s." %(loopCount, WdspDIG._MIN_LOOP_COUNT_, WdspDIG._MAX_LOOP_COUNT_))
                return
        
        singleChanInSeg = WdspDIG._getSingleChanInSeg(params)
        pinCnt = 0
        completedResource = []
        lastChanInSlotSegList = WdspDIG._getLastChanInSlotSeg(params)
        lastChanInSlotList = WdspDIG._getLastChanInSlot(params)
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            
            if rsrcName not in completedResource:
                reg = getRegister()
                reg.setResource(getResource(pin))
                mod2cap = (reg.read(SAIL.SAIL_STATUS) & SAIL.SAIL_STATUS_MOD2_CAPTURE_EN) >> SAIL.SAIL_STATUS_MOD2_CAPTURE_EN_OFFSET
                regHmc = WdspCommon._getDigHmc(slot)
                cur_AvgReq = reg.read(SAIL.DIG_NUM_AVG_REQ) & SAIL.DIG_NUM_AVG_REQ_VAL
                if (cur_AvgReq == 0) or ((average is not None) and (cur_AvgReq != averageCount)):
                    changeAvg = True
                    if averageCount is None:
                        averageCount = 1
                elif average is None:
                    averageCount = cur_AvgReq
                cur_LoopReq = reg.read(SAIL.DIG_NUM_LOOPS_REQ) & SAIL.DIG_NUM_LOOPS_REQ_VAL
                if (cur_LoopReq == 0) or ((loop is not None) and (cur_LoopReq != loopCount)):
                    changeLoops = True
                    if loopCount is None:
                        loopCount = 1
                elif loop is None:
                    loopCount = cur_LoopReq
                UTP_enable = (reg.read(SAIL.DIG_CONTROL) & SAIL.DIG_CONTROL_UTP_EN) != 0
                #cur_UTP_value = reg.read(SAIL.DIG_UTP_PERIOD)
                newUtpValue = 0
                regAdc = WdspCommon._getDigAdcChan(slot, chan)
                ddc = WdspDIG._chanToDDC(chan)
                digConverterClockPrev = WdspDIG._getConverterRate(slot)
                if (changeDecimation is False or needConverterRate is True):
                    adcclk = digConverterClockPrev

                #print("decVal = %s changeDecimation = %s needConverterRate = %s needDecimation= %s changeSwepts = %s changeFddc = %s" %(decVal, changeDecimation,needConverterRate,needDecimation,changeSwepts,changeFddc))

                if (changeDecimation is False or needDecimation or decVal == WdspDIG._UNUSED_DECIMATION_):
                    # for swepts and fddc cases:
                    if (changeSwepts is True or changeFddc is True):
                        if (swepts is not None and sweptsFreq == 'off') or (fddc is not None and fddc == 'off'): # turn off Swepts or Fddc
                            adcDecimate = 1
                            fpgaDecimStage = 0
                            decVal = 1    
                        else:  
                            adcDecimate = 3 # Force ADC Decimation to 3 to retrieve the tableEntry
                            fpgaDecimStage = 4 # Force Fpga decimation to 16                      
                            decVal = 3 #### use to determine decimate table entry 
                    else: # for complex or real
                        decVal = WdspDIG._getTotalDecimation(reg, regAdc) 
                        if decVal == -1:
                            print("****Error****: invalid hardware state for current decimation setting")
                            return
                if (samplerate is None):
                    writeSampleRate = float(adcclk) / float(decVal)
                    
                # retrieve decimation entry from table using sampleRate and total decimation value
                decTableEntry = WdspDIG._getDecTableEntry(writeSampleRate, decVal)
                #print("decTableEntry = %s adcclk = %s writeSampleRat= %s decVal = %s fpgaDecStage = %s" %(decTableEntry, adcclk, writeSampleRate, decVal, fpgaDecimStage))
                if (decTableEntry == 0):
                    print ("****Error****: invalid samplerate %s and decimation value %s" %(writeSampleRate, decVal))
                    return
                if (isCmplx == 1 and decTableEntry == 1):
                    print ("****Error: invalid sample rate %s for current nco" %(writeSampleRate))
                    return
                if (changeNco is True and nco != 'off' and (swepts is None and fddc is None)):
                    if (decVal == 1):
                        print ("***Error***: decimation must be greater than 1 to change nco")
                        return
                    
                prevWriteAddr = 0
                prevWriteSamples = 0
                if not changeAddr:
                    prevWriteAddr = reg.read(SAIL.DIG_CAPTURE_ADR) & SAIL.DIG_CAPTURE_ADR_VAL
                    writeAddr = prevWriteAddr
                if not changeSamples:
                    prevWriteSamples = reg.read(SAIL.DIG_CAPTURE_SZ) & SAIL.DIG_CAPTURE_SZ_VAL
                    writeSamples = prevWriteSamples
                    if UTP_enable is True:
                        newUtpValue = prevWriteSamples
                if writeSamples < 0:
                    print ("****error****: number of samples %s is less than 0" % (writeSamples))
                    return
                elif writeSamples > WdspDIG._MAX_SAMPLES_:
                    print ("****Error****: number of samples %s is greater than the maximum memory size %s" % (writeSamples, WdspDIG._MAX_SAMPLES_))
                    return
                elif (writeAddr + writeSamples) > WdspDIG._MAX_SAMPLES_:
                    print ("****Error****: starting addr %s + number of samples %s is larger than the maximum memory size %s" % (writeAddr, writeSamples, WdspDIG._MAX_SAMPLES_))
                    return
                ncoState = isCmplx
                if nco is None:
                    # retrieve ncoState
                    ncoState =  WdspDIG._getNcoState(regAdc, slot, WdspDIG._chanToDDC(chan))
                if ncoState == 0: # real
                    if mod2cap == 1:
                        modSamples = 2
                    else:
                        modSamples = 32
                else: # complex
                    if mod2cap == 1:
                        modSamples = 1
                    else:
                        modSamples = 16

                if samples is None:
                    changeSamples = False
                elif samples < 128:
                    if samples < 1:
                        print ("****Error****: number of samples %s is less than 1" % (samples))
                        return
                    writeSamples = 128
                else:
                    ## add check mod 2 (real) mod 1 (complex)
                    if samples % modSamples != 0:
                        print ("****Error****: samples is not modulus %s conforming" % (modSamples))
                        return
                    calcSamples = True
                    writeSamples = samples

                # always calculate writeSamples as nco state might changed
                remainder = writeSamples % modSamples
                if remainder != 0:
                    writeSamples = writeSamples + modSamples - remainder                
                #print ("@@@@ modSamples = %s writeSamples = %s" %(modSamples, writeSamples))

                if isCmplx == 1: # max samples for complex capture is 1G
                    if writeAddr + (writeSamples * averageCount * loopCount) > (WdspDIG._MAX_SAMPLES_/2):
                        print ("****Error****: number of capture samples + addr is greater than the maximum memory size %s" % (WdspDIG._MAX_SAMPLES_/2))
                        return
                else: # max samples for real capture is 2G
                    if writeAddr + (writeSamples * averageCount * loopCount) > WdspDIG._MAX_SAMPLES_:
                        print ("****Error****: number of capture samples + addr is greater than the maximum memory size %s" % (WdspDIG._MAX_SAMPLES_))
                        return

                # retrieve current swepts state                
                sweptState = (reg.read(SAIL.DIG_CONTROL) & SAIL.DIG_CONTROL_DDC_EN) >> SAIL.DIG_CONTROL_DDC_EN_OFFSET
                #print ("ncoState = %s nco = %s sweptState = %s sweptsFreq = %s fddc = %s changeNco = %s changeSwepts = %s changeFddc = %s" %(ncoState, nco, sweptState, sweptsFreq, fddc, changeNco, changeSwepts, changeFddc))
                
                # current DDC Enable, now request NCO---> error
                if (sweptState == 1):
                    if ((fddc is None and swepts is None and (ncoState == 1 and changeNco == True)) or (((fddc is not None and fddc != 'off') or (swepts is not None and sweptsFreq != 'off')) and (ncoState == 1 and changeNco == True))):
                        print ("****Error****: invalid requested: FPGA DDC is currently enable, can not enable ADC NCO.")
                        return
                    if (changeSwepts is False and changeFddc is False and changeDecimation is True):
                        print ("****Error****: invalid requested: It is not valid to update decimation only when FPGA DDC is currently used,\nas we are unable to determine whether -fddc or -swepts is used on the previous command\n.  To change the decimation when FPGA DDC is used, either -fdcc or -swepts argument must be specified.\n")
                        return
                if changeSwepts is True or changeFddc is True: 
                   # Currently is NCO mode, request DDC then error
                    if (ncoState == 1 and ((changeSwepts and sweptsFreq != 'off') or (changeFddc and fddc != 'off' ))):
                        print ("****Error****: invalid requested: ADC NCO is currently enable, can not enable FPGA DDC .")
                        return
                                        
                    # initialize to disable state
                    digCtrl = SAIL.DIG_CONTROL_DDC_EN_WE
                    xsegCtrl = SAIL.DIG_XSEG_CTL_DDC_EN_WE
                    digdspCtrl = SAIL.DIG_DSP_REAL_OR_CMPLX_WE
                    tuneH = 0
                    tuneL = 0
                    updateSweptsCtrlNeeded = False
                    #print("adcclk = %s decVal = %s sweptState = %s sweptsFreq = %s fddc = %s updateSweptsCtrlNeeded = %s" %(adcclk, decVal, sweptState, sweptsFreq, fddc, updateSweptsCtrlNeeded))
                    
                    # Check if sweptsState condition will be changed then need to update major registers, else leave them alone
                    if ((sweptState == 1 and ((changeSwepts and sweptsFreq == 'off') or (changeFddc and fddc == 'off'))) or ((sweptState == 0) and ((changeSwepts and sweptsFreq != 'off') or (changeFddc and fddc != 'off')))):
                        updateSweptsCtrlNeeded = True                        
                        #print("sweptState = %s sweptsFreq = %s fddc = %s updateSweptsCtrlNeeded = %s" %(sweptState, sweptsFreq, fddc, updateSweptsCtrlNeeded))
                    
                    
                    if (changeSwepts is True and sweptsFreq != 'off') or (changeFddc is True and fddc != 'off'): # enable FPGA DDC
                        WdspDIG._setNco(reg, regAdc, slot, ddc, 'off', adcclk)    # Turn off nco                
                        digCtrl |= SAIL.DIG_CONTROL_DDC_EN
                        xsegCtrl |= SAIL.DIG_XSEG_CTL_DDC_EN
                        digdspCtrl |= SAIL.DIG_DSP_REAL_OR_CMPLX                             
                        errStatus = True
                        tuningWord = 0
                        #print("changeFddc = %s fddc = %s"%(changeFddc, fddc))
                        if (changeFddc is True and fddc != 'off' and float(fddc) != 0.0):                                            
                            errStatus, tuningWord =  WdspDIG._calculateTuningWord(regHmc, seg, fddc, adcclk)
                        elif (changeSwepts is True and sweptsFreq != 'off' ):
                            errStatus, tuningWord = WdspDIG._calculateSweptSTuningWord(reg, regHmc, seg, sweptsFreq, sweptsLoFreqOffset, adcclk, adcDecimate)
                        if (errStatus == False):
                            print("**** Error **** Unable to calculate the swepts tunning word")
                            return                            
                                 
                        tuneL = tuningWord & 0xFFFFFFFF
                        tuneH = (tuningWord >> 32) & 0xFFFF                                                                                                              
                                 
                    # only change the control registers if state changes
                    if (updateSweptsCtrlNeeded is True):
                        #print("UPDATE CSWEPT STRL")
                        reg.write(SAIL.DIG_CONTROL, digCtrl)                         
                        reg.write(SAIL.DIG_XSEG_CTL, xsegCtrl)
                        reg.write(SAIL.DIG_DSP, digdspCtrl)
                    # update the tuning words
                    reg.write(SAIL.DIG_TUNE_L, tuneL)                             
                    reg.write(SAIL.DIG_TUNE_H, tuneH)
                    #print("after swepts adcclk = %s writeSampleRate = %s decVal = %s fpgaDecStage = %s" %(adcclk, writeSampleRate, decVal, fpgaDecimStage))
 
                if not changeNco:
                    isCmplx = ncoState # (reg.read(SAIL.DIG_DSP) & SAIL.DIG_DSP_REAL_OR_CMPLX) >> SAIL.DIG_DSP_REAL_OR_CMPLX_OFFSET                            
                else: # if changeNco == True:
                    #print("adcclk = %s nco = %s ddc = %s" %(adcclk, nco, ddc))
                    if (changeFddc is True and fddc != 0.0) or (changeSwepts is True and sweptsFreq != 0.0) or (nco != 0.0):
                        #print ("###### set DIG_DSP_REAL_OR_CMPLX_WE ####")
                        reg.write(SAIL.DIG_DSP, (SAIL.DIG_DSP_REAL_OR_CMPLX_WE | (1 << SAIL.DIG_DSP_REAL_OR_CMPLX_OFFSET)))
#                    lsb = 1/(1 << 48) # 2^48
#                    adcclkNeg50Percent = -1*adcclk/2.0
#                    adcclkPos50Percent = adcclk/2.0 - lsb/2.0
#                  
#                    if (nco != 0.0):
#                        if (nco < adcclkNeg50Percent) or (nco >= (adcclkPos50Percent-lsb)):
#                            # valid range is (adcclkNeg50Percent <= nco < adcclkPos50Percent-lsb/2)
#                            print("***Error***: invalid nco = %s for adcclk = %s" % (nco, adcclk))
#                            print("             valid nco >= %s and nco < %s" % (adcclkNeg50Percent, (adcclkPos50Percent-lsb/2)))
#                            return
                    if (params['verbose'] >= 1):
                        print ("setting slot %s seg %s chan %s ddc %s nco to %s" %(slot, seg, chan, ddc, nco))
                    WdspDIG._setNco(reg, regAdc, slot, ddc, nco, adcclk)
                    print ("Set nco to %s for slot %s chan %s" % (nco, slot, chan))
                    
                if (changeNco is True) or (changeDecimation is True) or (updateSweptsCtrlNeeded is True):
                    tableRDIndex = WdspDIG._DEC_TABLE_[decTableEntry][WdspDIG._TABLE_RDSelect]
                    if ((isCmplx == 1) and (tableRDIndex < 6)): # or (changeFddc is True and fddc == 'off') or (changeSwepts is True and sweptsFreq == 'off')) and (tableRDIndex < 6)):
                        tableRDIndex += 1
                    rate = writeSampleRate * WdspDIG._DEC_TABLE_[decTableEntry][WdspDIG._TABLE_totalDec_]
                    #print ("Load reorder table::: decTableEntry = %s, tableRDIndex = %s, isCmplx = %s" %(decTableEntry, tableRDIndex, isCmplx))
                    
                    digFTW = rate * WdspDIG._DIG_FACTOR_
                    WdspDIG._setConverterRate(slot, digFTW)
                    #print ("read converterRate after write = %s" %WdspDIG._getConverterRate(slot))

                    reg.write(SAIL.DIG_REORDER_DAT_P, 0); # set hydrant
                    for i in range(4):
                        reg.write(SAIL.DIG_REORDER_DAT, WdspDIG._ADC_REORDER_TABLE_[tableRDIndex][i])

                    if (changeDecimation is True) or (changeSwepts is True) or (changeFddc is True):
                        if singleChanInSeg[pinCnt] == "x":
                            prevQpllSelect = WdspDIG._getQpll(reg)
                            qpllSelect = WdspDIG._DEC_TABLE_[decTableEntry][WdspDIG._TABLE_QPLLSelect_]
                            if prevQpllSelect != qpllSelect:
                                print ("***Warning***: QPLL setting was also changed for other chan in seg %s" % (seg))
                            val1 = WdspDIG._DEC_TABLE_[decTableEntry][WdspDIG._TABLE_blk1Dec_]
                            sysrefClkDiv = 0xc
                            if val1 == 10:
                                sysrefClkDiv = 0xf
                            prevSysrefClkDiv = WdspDIG._getSysrefDivRatio(regHmc)
                            if prevSysrefClkDiv != sysrefClkDiv:
                                print ("***Warning***: Sysref Clock Div Ratio was also changed for other chan in seg %s" % (seg))
                        newSweptFreq = None
                        if changeFddc is True:
                            newSweptFreq = fddc                       
                        elif changeSwepts is True:
                            newSweptFreq = sweptsFreq
                        WdspDIG._setDecimation(params, slot, seg, reg, chan, ddc, regAdc, regHmc, decTableEntry, fpgaDecimStage, writeSampleRate, digConverterClockPrev, lastChanInSlotSegList, lastChanInSlotList, newSweptFreq, changeFreq, isCmplx)
                    elif (changeNco is True):
                        WdspDIG._setDecimationWithinGroup(reg, regAdc, ddc, decTableEntry, isCmplx)
                    
                fpgaClkDiv = WdspDIG._getFpgaClkDiv(regHmc, seg)
                UtpEnable = (reg.read(SAIL.DIG_CONTROL) & SAIL.DIG_CONTROL_UTP_EN) >> SAIL.DIG_CONTROL_UTP_EN_OFFSET
                if utpsync == (SAIL.DIG_CONTROL_UTP_EN_WE | (1 << SAIL.DIG_CONTROL_UTP_EN_OFFSET)):
                    UtpEnable = True
                elif utpsync == (SAIL.DIG_CONTROL_UTP_EN_WE):
                    UtpEnable = False
                if (UtpEnable == True):
                    #print("UtpEnable decVal = %s" %decVal)
                    totalDec = decVal ### sub WdspDIG._getTotalDecimation(reg, regAdc)    ### Will it be a problem? as decimation are all mess up            
                    newUtpValue = writeSamples*totalDec/fpgaClkDiv
                else:
                    newUtpValue = 0
                #
                # TODO : Calculate the UTP value based on the Samples, Sample Rate and FPGA JESD Clock Divider
                #
                #if UTP_enable is True:
                #    newUtpValue = writeSamples*totalDec/fpgaClkDiv

                #print("##### writeSamples = %s prevWriteSamples = %s"%(writeSamples, prevWriteSamples))
                if changeAddr:
                    reg.write(SAIL.DIG_CAPTURE_ADR, writeAddr)
                if changeSamples or (prevWriteSamples != writeSamples):
                    #print("!!!! ChangeSamples !!! writeSamples = %s prevWriteSamples = %s"%(writeSamples, prevWriteSamples))
                    reg.write(SAIL.DIG_CAPTURE_SZ, writeSamples)
                if changeAvg:
                    reg.write(SAIL.DIG_NUM_AVG_REQ, (SAIL.DIG_NUM_AVG_REQ_VAL_WE | averageCount))
                if changeLoops:
                    reg.write(SAIL.DIG_NUM_LOOPS_REQ, (SAIL.DIG_NUM_LOOPS_REQ_VAL_WE | loopCount))
                if changeUTP:
                    if (mod2cap == 0):
                        reg.write(SAIL.DIG_UTP_PERIOD, newUtpValue)
                if changeUTPsync:
                    reg.write(SAIL.DIG_CONTROL, utpsync)
                    
                pinCnt = pinCnt + 1
                completedResource.append(rsrcName)

        return True

    @staticmethod
    def _printChipDecError(ratio):
        print ("%s is not a valid decimation ratio." %ratio)
        print ("accepted ratios are:")
        print ("%s" %(sorted(WdspDIG._CHIP_DECIMATION_RATIOS_TO_VALS_.keys())))
        pass

# TODO: Disabled, do not delete
#    @staticmethod
#    def chipdec(params):
#        '''-chipdec=3\nSets the chip level decimation ratio'''
#        slot = params['slots']
#        ratio = params['chipdec']
#        try:
#            val = WdspDIG._CHIP_DECIMATION_RATIOS_TO_VALS_[ratio]
#        except:
#            WdspDIG._printChipDecError(ratio)
#            return
#        for slot, seg in  params.pins.units:
#            reg = WdspCommon._getDigAdc(slot, seg)
#            reg.write(WdspDIG._CHIP_DECIMATION_ADR_, val & WdspDIG._CHIP_DECIMATION_WIDTH_)
#        return True
#
#    @staticmethod
#    def _setDDC_chans(reg, val, ionly):
#        if ionly is not None:
#            if ionly is True:
#                val |=  (1 << WdspDIG._DDC_CHIP_MODE_Q_IGNORE_OFFSET_)
#            else:
#                val &= ~(1 << WdspDIG._DDC_CHIP_MODE_Q_IGNORE_OFFSET_)
#        else:
#            old_val = reg.read(WdspDIG._DDC_CHIP_MODE_ADR_) & ~WdspDIG._DDC_APPLICATION_MODE_WIDTH_
#            val = old_val | (val & WdspDIG._DDC_APPLICATION_MODE_WIDTH_)
#
#        reg.write(WdspDIG._DDC_CHIP_MODE_ADR_, val)
#
#    @staticmethod
#    def setDDC_chans(params):
#        '''-ddcchans=0|1|2|4 [-ionly|-complex]\nset the enabled DDCs and whether they output in real(ionly) or complex mode'''
#        slot = params['slots']
#        numChans = params['ddcchans']
#        i_only = params['ionly']
#        set_ionly = None
#        val_to_set = WdspDIG._DDC_NUM_CONVERTERS_TO_VAL_.get(numChans)
#        if val_to_set is None:
#            if numChans == 0:
#                val_to_set = 0
#            else:
#                print ("error: Number of channels must be specified. Allowed values are 0, 1, 2, and 4")
#                return
#        if i_only is not None:
#            if i_only is True:
#                set_ionly = True
#            else:
#                set_ionly = False
#        for slot, seg in  params.pins.units:
#            reg = WdspCommon._getDigAdc(slot, seg)
#            WdspDIG._setDDC_chans(reg, val_to_set, set_ionly)
#        return True
#
#    _DDC_MODES_REVERSED_ = {v[1]: k for k, v in _DDC_MODES_.items()}
#    @staticmethod
#    def setDDC_mode(params):
#        '''dig -ddc=0,1 -ddcmode=if\nSet the mode for the specified DDC.'''
#        val = params['ddcmode']
#        whichddcs = params['ddc']
#        if WdspDIG._ddcInvalid(whichddcs) is True:
#            return
#        slot = params['slots']
#        valFromStr = WdspDIG._DDC_MODES_REVERSED_.get(val)
#        if valFromStr is None:
#            print ("error: %s is not a valid DDC mode. %s are the valid ddc values" %(val, WdspDIG._DDC_MODES_REVERSED_.items()))
#            print ("%s" %(WdspDIG.setDDC_mode.__doc__))
#            return
#        for ddc in whichddcs.split(','):
#            WdspDIG._setDDC_mode(params, int(ddc), slot, valFromStr)
#        return True
#    setDDC_mode.__func__.__doc__ += '\nValid Modes and their descriptions are:\n'
#    for _mode in _DDC_MODES_.values():
#        setDDC_mode.__func__.__doc__ += _mode[1] + ':' + _mode[0] + '\n'
#
#    @staticmethod
#    def _setDDC_mode(params, ddc, slot, val):
#        for slot, seg in  params.pins.units:
#            reg = WdspCommon._getDigAdc(slot, seg)
#            ddcAdr = WdspDIG._DDC_ADRS_[ddc][0]
#            old_val = reg.read(ddcAdr)
#            cleared_val = old_val & ~(WdspDIG._DDC_MODE_WIDTH_ << WdspDIG._DDC_MODE_OFFSET_)
#            new_val = ((val & WdspDIG._DDC_MODE_WIDTH_) << WdspDIG._DDC_MODE_OFFSET_) | cleared_val
#            reg.write(ddcAdr, new_val)
#        pass

    @staticmethod
    def _getDDC_mode(reg, ddc):
        ddcAdr = WdspDIG._DDC_ADRS_[ddc][0]
        readVal = reg.read(ddcAdr)
        retVal = (readVal & WdspDIG._DDC_MODE_WIDTH_) >> WdspDIG._DDC_MODE_OFFSET_
        return retVal

    @staticmethod
    def _getDDC_modeStr(reg, ddc):
        val = WdspDIG._getDDC_mode(reg, ddc)
        return WdspDIG._DDC_MODES_[val][0]

    @staticmethod
    def _setDDC_input(params,ddc, slot, vals):
        for slot, seg in  params.pins.units:
            reg = WdspCommon._getDigAdc(slot, seg)
            ddcAdr = WdspDIG._DDC_ADRS_[ddc][1]
            old_val = reg.read(ddcAdr)
            new_val = 0
            for val in vals:
                if val != 'a' and val != 'b':
                    print ("%s is not a valid channel. Valid channels are a and b." %(val))
                    return False
            if len(vals) > 1:
                valI = vals[0]
                valQ = vals[1]
                if valI == 'b':
                    new_val = 0x01 << WdspDIG._I_CHAN_INPUT_OFFSET_
                else: # we want a 0 for chan a, do nothing
                    pass
                if valQ == 'b':
                    new_val |= 0x01 << WdspDIG._Q_CHAN_INPUT_OFFSET_
                else: # we want a 0 for chan a, do nothing
                    pass
            else: #set I and Q to the one channel passed in
                if vals[0] == 'b':
                    new_val = 0x01 << WdspDIG._I_CHAN_INPUT_OFFSET_
                    new_val |= 0x01 << WdspDIG._Q_CHAN_INPUT_OFFSET_
                else: # we want 0 for both, do nothing
                    pass
            cleared_val = ~((1 << WdspDIG._I_CHAN_INPUT_OFFSET_) | (1 << WdspDIG._Q_CHAN_INPUT_OFFSET_))
            set_val = (old_val & cleared_val) | new_val
            reg.write(ddcAdr, set_val)
        pass

    @staticmethod
    def _getDDC_input(reg, ddc):
        ddcMode = WdspDIG._getDDC_mode(reg, ddc)
        i_chan = 0
        q_chan = 0
        if ddcMode in (WdspDIG._IF_DDC_MODE_VAL_, WdspDIG._BB_DDC_MODE_VAL_, WdspDIG._FS4_DDC_MODE_VAL_):
            ddcAdr = WdspDIG._DDC_ADRS_[ddc][1]
            val = reg.read(ddcAdr)
            i_chan = val & WdspDIG._CHAN_INPUT_WIDTH_
            q_chan = (val >> WdspDIG._Q_CHAN_INPUT_OFFSET_) & WdspDIG._CHAN_INPUT_WIDTH_
            return i_chan, q_chan
        else:
            return WdspDIG._getDDC_TestModeInput(reg, ddc)

    @staticmethod
    def _getDDC_inputStr(reg, ddc):
        i_chan, q_chan = WdspDIG._getDDC_input(reg, ddc)
        return WdspDIG._DDC_INPUT_[i_chan] + ',' + WdspDIG._DDC_INPUT_[q_chan]

    @staticmethod
    def _getDDC_inputType(reg, ddc):
        ddcAdr = WdspDIG._DDC_ADRS_[ddc][0]
        val = reg.read(ddcAdr)
        val = (val >> WdspDIG._DDC_CONTROL_REG_TYPE_OFFSET_) & 0x01
        return val

    @staticmethod
    def _getDDC_inputTypeStr(reg, ddc):
        val = WdspDIG._getDDC_inputType(reg, ddc)
        if val == 0:
            return "real"
        else:
            return "complex"

    @staticmethod
    def _getDDC_TestModeInput(reg, ddc):
        adr = WdspDIG._DDC_ADRS_[ddc][2]
        val = reg.read(adr)
        i_chan = WdspDIG._DDC_TEST_MODE_START_
        q_chan = WdspDIG._DDC_TEST_MODE_START_
        i_chan_enable = True
        q_chan_enable = val & WdspDIG._DDC_TEST_I_ENABLE_ == 0
        if i_chan_enable:
            # check LOCAL reg 0x0550 (chan a)
            val = reg.read(regaddr._DDC_TEST_MODE_SELECTION_ADR_)
            val = val & WdspDIG._DDC_TEST_MODE_SELECTION_WIDTH_
            i_chan += val
        if q_chan_enable:
            # check LOCAL reg 0x0550 (chan b)
            val = reg.read(regaddr._DDC_TEST_MODE_SELECTION_ADR_)
            val = val & WdspDIG._DDC_TEST_MODE_SELECTION_WIDTH_
            q_chan += val
        return i_chan, q_chan

# TODO: Disabled, do not delete
#    @staticmethod
#    def ddcin(params):
#        '''ddcin=a,b -ddc=3\nSets the input source for the I and Q channels of each DDC specified to either a, b, or both a and b.\nIf two inputs are specified the first will be set for the I channel and the second will be set for the Q channel.\nOtherwise both the I and Q channels will be set to the same input\n'''
#        whichddcs = params['ddc']
#        if WdspDIG._ddcInvalid(whichddcs) is True:
#            return False
#        slot = params['slots']
#        val = params['ddcin']
#        vals = val.split(',')
#        while vals.count('') > 0:
#            vals.remove('')
#        for ddc in whichddcs.split(','):
#            if WdspDIG._setDDC_input(params,int(ddc), slot, vals) is False:
#                return False
#        return True

    @staticmethod
    def _setChan(chan, reg):
#        reg = WdspDIG._getDig(slot, seg)
        if chan == '1':
            reg.write(regaddr._DDC_CHAN_SELECT_ADR_, WdspDIG._DDC_CHAN_1_SELECT_)
        else:
            reg.write(regaddr._DDC_CHAN_SELECT_ADR_, WdspDIG._DDC_CHAN_2_SELECT_)

    @staticmethod
    def _getCurrentChannel(reg):
        return reg.read(regaddr._DDC_CHAN_SELECT_ADR_)

    @staticmethod
    def _setDDC_TestModeInput(params, ddc, slot, val):
        completedResource = []
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in completedResource:
                reg = WdspCommon._getDigAdcChan(slot, chan)
                ddcAdr = WdspDIG._DDC_TEST_MODE_SELECTION_ADR_
                cleared_val = ~(WdspDIG._DDC_TEST_MODE_SELECTION_WIDTH_)
                # set channels a and b
                for chan in WdspDIG._CHANNELS_:
                    old_val = reg.read(ddcAdr)
                    old_val = old_val & cleared_val
                    new_val = old_val | (WdspDIG._DDC_TEST_MODE_SELECTION_WIDTH_ & val)
                    reg.write(ddcAdr, new_val)
                completedResource.append(rsrcName)
        pass

    _DDC_TEST_MODES_ = []
    for _key in list(_DDC_INPUT_.keys()):
        if _key >= _DDC_TEST_MODE_START_:
            _DDC_TEST_MODES_.append(_key - _DDC_TEST_MODE_START_)

# TODO: Disabled, do not delete
#    @staticmethod
#    def setDDC_TestModeInput(params):
#        '''dig -testnumber=15 -ddc=0\nSets the test pattern number for the specified DDC(s).'''
#        WdspDIG.setDDC_TestModeInput.__doc__ += '\nAllowed testnumbers and their descriptions are:'
#        #for k in WdspDIG._DDC_TEST_MODES_:
#        #    WdspDIG.setDDC_TestModeInput.__doc__ += str(k) + ':' + WdspDIG._DDC_INPUT_[k + WdspDIG._DDC_TEST_MODE_START_] + '\n'
#        whichddcs = params['ddc']
#        if WdspDIG._ddcInvalid(whichddcs) is True:
#            return False
#        testmode_number = params['testnumber']
#        slot = params['slots']
#        if testmode_number not in WdspDIG._DDC_TEST_MODES_:
#            print ("error: test number must be one of the following: %s" % (WdspDIG._DDC_TEST_MODES_))
#            print ("The following is a mapping between test number and the type of test it is:")
#            for k, v in WdspDIG._DDC_INPUT_.items():
#                if k >= WdspDIG._DDC_TEST_MODE_START_:
#                    print ("%2s %s %s" % (k - WdspDIG._DDC_TEST_MODE_START_, ':', v))
#            return
#        for ddc in whichddcs.split(','):
#            WdspDIG._setDDC_TestModeInput(params, int(ddc), slot, testmode_number)
#        return True
#
#    setDDC_TestModeInput.__func__.__doc__ += '\nAllowed testnumbers and their descriptions are:\n'
#    for _k in _DDC_TEST_MODES_:
#            setDDC_TestModeInput.__func__.__doc__ += str(_k) + ':' + _DDC_INPUT_[_k + _DDC_TEST_MODE_START_] + '\n'
#
#    @staticmethod
#    def _setDDC_gain(params, ddc, slot, val):
#        for slot, seg in  params.pins.units:
#            reg = WdspCommon._getDigAdc(slot, seg)
#            adr = WdspDIG._DDC_ADRS_[ddc][0]
#            old_val = reg.read(adr)
#            if val == 6:
#                new_val = 1
#            elif val == 0:
#                new_val = 0
#            else:
#                print ("error: %s is not a valid gain setting. Gain must be either 0 or 6" %val)
#                return
#            cleared_val = old_val & (0xff & ~(1 << WdspDIG._DDC_GAIN_SELECT_OFFSET_))
#            new_val = cleared_val | (new_val << WdspDIG._DDC_GAIN_SELECT_OFFSET_)
#            reg.write(adr, new_val)
#
#    @staticmethod
#    def gain(params):
#        '''dig -gaindB=(0|6) -ddc=0,1,2\nFor each of the specified DDCs the gain is set to either 0 or 6dB.'''
#        whichddcs = params['ddc']
#        if WdspDIG._ddcInvalid(whichddcs) is True:
#            return False
#        gain = params['gaindB']
#        try:
#            gain = int(gain, 0)
#        except Exception as e:
#            print ("error: gain must be either 0 or 6")
#            raise e
#        slot = params['slots']
#        for ddc in whichddcs.split(','):
#            WdspDIG._setDDC_gain(params, int(ddc), slot, gain)
#        return True

    @staticmethod
    def _getNcoState(reg, slot, ddc):
        retVal = 0
        ctrlAdr = WdspDIG._DDC_ADRS_[ddc][0]
        ncoRead = reg.read(ctrlAdr)
        nco = (ncoRead & 0x30) >> 4
        if nco == 0x1:
            retVal = 0
        elif nco == 0x0:
            retVal = 1
        elif nco == 0x3:
            retVal = 1
        else:
            print ("***Error*** NCO is set to an unexpected value")
            return
        return retVal

    @staticmethod
    def _getDDC_ncoFreq(reg, slot, ddc):
        startAdr = WdspDIG._DDC_FTW_ADRS_[ddc]
        endAdr = startAdr + WdspDIG._DDC_FTW_NUM_ADRS_
        adr = startAdr
        shift = 0
        ftw = 0
        while adr < endAdr:
            temp = reg.read(adr)
            time.sleep(WdspDIG._BUSY_SLEEP_)
            ftw |= ((temp & 0xff) << shift)
            shift = shift + 8
            adr = adr + 1
        if ftw == 0:
            return 0
        # get converterRate
        digConverterClock = WdspDIG._getConverterRate(slot)
        ftwDouble = WdspDIG._intToDouble(ftw, 48)
        val = ftw_to_freq(ftwDouble, digConverterClock)
        retVal = convert_to_mhz(val)
        return retVal

    @staticmethod
    def _getDDC_ncoFreqStr(reg, slot, ddc):
        ncoState = WdspDIG._getNcoState(reg, slot, ddc)
        if ncoState == 0:
            return WdspDIG._NO_NCO_
        val = WdspDIG._getDDC_ncoFreq(reg, slot, ddc)
        if val == 0 and ncoState == 0:
            return WdspDIG._NO_NCO_
        else:
            return '{:,.3f}'.format(val) + 'MHz'   
            #return  '{:.2E}'.format(val) + 'MHz'

    @staticmethod
    def _getDDC_overrange(reg, ddc):
        val = reg.read(regaddr._DDC_OVERANGE_ADR_) & WdspDIG._DDC_OVERANGE_WIDTH_
        offset = WdspDIG._DDC_OVERRANGE_PER_WIDTH_ << (2 * ddc)
        val = (val >> offset) & WdspDIG._DDC_OVERRANGE_PER_WIDTH_
        return val

    @staticmethod
    def _getDDC_overrangeStr(reg, ddc):
       retstr = ''
       val = WdspDIG._getDDC_overrange(reg, ddc)
       if val & WdspDIG._DDC_OVERRANGE_I_:
           retstr = WdspDIG._DDC_OVERRANGE_I_STR_
       if val & WdspDIG._DDC_OVERRANGE_Q_:
           if len(retstr) == 0:
               retstr = WdspDIG._DDC_OVERRANGE_Q_STR_
           else:
               retstr += ','
               retstr += WdspDIG._DDC_OVERRANGE_Q_STR_
       if len(retstr) == 0:
           retstr = WdspDIG._DDC_OVERRANGE_NONE_STR_
       return retstr

    @staticmethod
    def _getDDC_gain(reg, ddc):
        adr = WdspDIG._DDC_ADRS_[ddc][0]
        val = 0x01 & (reg.read(adr) >> WdspDIG._DDC_GAIN_SELECT_OFFSET_)
        if val == 1:
            return 6
        return 0

    @staticmethod
    def _getDDC_gainStr(reg, ddc):
        val = WdspDIG._getDDC_gain(reg, ddc)
        return str(val) + 'dB'

# TODO: Disabled, do not delete
#    @staticmethod
#    def _setDDC_ncoFreq(params, ddc, slot, val):
#        for slot, seg in  params.pins.units:
#            reg = WdspCommon._getDigAdc(slot, seg)
#            startAdr = WdspDIG._DDC_FTW_ADRS_[ddc]
#            endAdr = startAdr + WdspDIG._DDC_FTW_NUM_ADRS_
#            adr = startAdr
#            shift = 0
#            new_val = convert_to_hz(val)
#            new_val = freq_to_ftw(int(new_val))
#            while adr < endAdr:
#                one_val = 0xff & (new_val >> shift)
#                reg.write(adr, one_val)
#                time.sleep(WdspDIG._BUSY_SLEEP_)
#                adr = adr + 1
#                shift = shift + 8
#        pass
#
#    @staticmethod
#    def setDDC_ncoFreq(params):
#        '''-nco=(NCO clock rate in Hz) -ddc=[one or more ddcs]\nSets the NCO rate to the specified value for each specified DDC'''
#        slot = params['slots']
#        whichddcs = params['ddc']
#        if WdspDIG._ddcInvalid(whichddcs) is True:
#            return
#        val = params['nco']
#        for ddc in whichddcs.split(','):
#            WdspDIG._setDDC_ncoFreq(params, int(ddc), slot, val)
#        return True
#
#    @staticmethod
#    def _validDdcDecimation(val, complex_to_real_enable = False):
#        if val not in WdspDIG._DDC_DECIMATION_FIRST_REG_RATIOS_.keys():
#            if val not in WdspDIG._DDC_DECIMATION_SECOND_REG_RATIOS_.keys():
#                return False
#        return True
#
#    @staticmethod
#    def _setDdcDecimation(params, ddc, val, slot):
#        valReg2 = None
#        for slot, seg in  params.pins.units:
#            reg = WdspCommon._getDigAdc(slot, seg)
#            if val in WdspDIG._DDC_DECIMATION_FIRST_REG_RATIOS_.keys():
#                valReg1 = WdspDIG._DDC_DECIMATION_FIRST_REG_RATIOS_[val]
#            else:
#                valReg1 = WdspDIG._DDC_DECIMATION_CHECK_SECOND_REGISTER_
#                valReg2 = WdspDIG._DDC_DECIMATION_SECOND_REG_RATIOS_[val]
#            adrs = WdspDIG._DDC_ADRS_[ddc]
#            tempVal = reg.read(adrs[0])
#            tempVal |= WdspDIG._DDC_DECIMATION_WIDTH_ & valReg1
#            print ("writing ", tempVal, " to adrs[0]:", hex(adrs[0]))
#            reg.write(adrs[0], tempVal)
#            if valReg2 is not None:
#                tempVal = reg.read(adrs[1])
#                tempVal |= ((WdspDIG._DDC_DECIMATION_WIDTH_SECOND_REGISTER_ & valReg2) << WdspDIG._DDC_DECIMATION_OFFSET_SECOND_REGISTER_)
#                reg.write(adrs[1], tempVal)
#        pass
#
#    @staticmethod
#    def ddcdec(params):
#        '''-decddc=[decimation value] -ddc=2\nSets the decimation value for the specified ddc(s)\n'''
#        whichddcs = params['ddc']
#        if WdspDIG._ddcInvalid(whichddcs) is True:
#            return False
#        val = params['decddc']
#        slot = params['slots']
#        if val is None:
#            print ("error: No decimation value specified. specify decimation value with -decddc=val")
#            return
#        val = int(val)
#        if WdspDIG._validDdcDecimation(val, False) is not True: # hard-code to complex_to_real disabled
#            print ("invalid decimation value: %s specified. Valid decimation values are: %s"%(val, sorted(WdspDIG._DDC_DECIMATION_FIRST_REG_RATIOS_.keys() + WdspDIG._DDC_DECIMATION_SECOND_REG_RATIOS_.keys())))
#            return
#        ddcs = [int(which) for which in whichddcs.split(',')]
#        for ddc in ddcs:
#            if WdspDIG._validDDC(ddc) is not True:
#                print ("invalid ddc #: %s, accepted ddcs are: %s" %(ddc, sorted(WdspDIG._DDCs_)))
#                return
#        for ddc in ddcs:
#            print ("ddc: %s, val: %s"%(ddc, val))
#            WdspDIG._setDdcDecimation(params, ddc, val, slot)
#        return True

    @staticmethod
    def loadfir(params):
        '''-loadfir=filename\n\nLoad EQ_FIR coefficient values from file into AD9689 registers.\n'''
        loadFile = params['ifile']
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        completedResource = []
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in completedResource:
                reg = WdspCommon._getDigAdcChan(slot, chan)
                try:
                    with open(loadFile, 'r') as f:
                        if f.mode == 'r':
                            contents = f.readlines()
                            for line in contents:
                                foundIndex = 0
                                foundIndex = line.find(";")
                                if foundIndex == 0:
                                    continue
                                elif foundIndex != -1:
                                    splitLine = line[:foundIndex].split(" ", 1)
                                else:
                                    splitLine = line.split(" ", 1)
                                addr = int(splitLine[0].replace("address=C",""), 0)
                                if addr < 0 or addr > 47:
                                    return
                                dataStr = splitLine[1].replace("value=","").strip("\n")
                                if dataStr.find(";") > -1:
                                    dataStr = dataStr[:dataStr.find(";")]
                                data = int(dataStr, 16)
                                reg.write(WdspDIG._FIR_COEF_ADDRS_[addr][0], data & 0xff)
                                reg.write(WdspDIG._FIR_COEF_ADDRS_[addr][1], (data >> 8) & 0xff)
                            print ("Loaded fir file: %s for pin %s on slot %s seg %s chan %s" % (loadFile, pin.pinName, slot, seg, chan))
                            completedResource.append(rsrcName)
                except Exception as e:
                    print ("Could not open file %s because %s" % (loadFile, str(e)))
                    return
                # Transfer FIR Filter Coeffs
                reg.write(regaddr._XFER_FIR_COEFF_ADDR_, 0x1)
        return True

    @staticmethod
    def savefir(params):
        '''-savefir=filename\n\nSave EQ_FIR coefficient values from digitizer internal registers into the specified file.\n(which can be loaded into the digitizer again using -loadfir=filename).\n'''
        defaults = Params()
        defaults.update(params)
        saveFile = params['ofile']
        pins = defaults.pins;
        rsrcName = None
        _slot = -1
        _seg  = -1
        _chan = -1
        doResource = []

        for slot, seg, chan, pin in  params.pins.pinContext:
            if rsrcName is None:
                _slot = slot
                _seg  = seg
                _chan = chan
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in doResource:
                doResource.append(rsrcName)

        if len(doResource) > 1:
            print ("Warning: save to file %s, only one chan will be saved" % (saveFile))

        reg = WdspCommon._getDigAdcChan(_slot, _chan)
        try:
            with open(saveFile, 'w') as f:
                index = 0
                f.write("; WDSP EQ_FIR Coefficients for Slot# %s Chan# %s\n" %(_slot, _chan))
                for addr in WdspDIG._FIR_ADRS_[::2]:
                    f.write ("address=C%s value=%s\n" % (index ,hex(reg.read(addr) | (reg.read(addr+1) << 8))))
                    index = index + 1
                print ("Saved fir coefficients values from slot %s seg %s chan %s to file: %s" % (_slot, _seg, _chan, saveFile))
        except Exception as e:
            print ("Could not save to file %s because %s" % (saveFile, str(e)))
            return
        return True

    @staticmethod
    def _reorderDisplay(params):
        completedItems = []
        reorderRead0 = 0
        reorderRead1 = 0
        reorderRead2 = 0
        reorderRead3 = 0
        for slot, seg in  params.pins.units:
            _item = "Slot" + str(slot) + ".AD9689Seg" + str(seg)
            if _item not in completedItems:
                reg = getRegister()
                reg = WdspCommon._getSailboat(slot, seg)
                regAdc = WdspCommon._getDigAdc(slot, seg)    # Denise Question
                reg.write(SAIL.DIG_REORDER_DAT_P, 0x0)
                reorderRead0 = reg.read(SAIL.DIG_REORDER_DAT) & SAIL.DIG_REORDER_DAT_VAL
                reorderRead1 = reg.read(SAIL.DIG_REORDER_DAT) & SAIL.DIG_REORDER_DAT_VAL
                reorderRead2 = reg.read(SAIL.DIG_REORDER_DAT) & SAIL.DIG_REORDER_DAT_VAL
                reorderRead3 = reg.read(SAIL.DIG_REORDER_DAT) & SAIL.DIG_REORDER_DAT_VAL
                decimationRead = regAdc.read(regaddr._CHIP_DECIMATION_ADR_) & WdspDIG._CHIP_DECIMATION_WIDTH_
                decimationNum = WdspDIG._CHIP_DECIMATION_RATIOS_[decimationRead]
                if decimationNum != 1:
                    decimationNum = WdspDIG._getDecimation(regAdc, 0) # DDC0

                m7   = (reorderRead0 & 0xf0000000) >> 28
                m6   = (reorderRead0 & 0x0f000000) >> 24
                m5   = (reorderRead0 & 0x00f00000) >> 20
                m4   = (reorderRead0 & 0x000f0000) >> 16
                m3   = (reorderRead0 & 0x0000f000) >> 12
                m2   = (reorderRead0 & 0x00000f00) >> 8
                m1   = (reorderRead0 & 0x000000f0) >> 4
                m0   = (reorderRead0 & 0x0000000f) >> 0

                m15  = (reorderRead1 & 0xf0000000) >> 28
                m14  = (reorderRead1 & 0x0f000000) >> 24
                m13  = (reorderRead1 & 0x00f00000) >> 20
                m12  = (reorderRead1 & 0x000f0000) >> 16
                m11  = (reorderRead1 & 0x0000f000) >> 12
                m10  = (reorderRead1 & 0x00000f00) >> 8
                m9   = (reorderRead1 & 0x000000f0) >> 4
                m8   = (reorderRead1 & 0x0000000f) >> 0

                res  = (reorderRead2 & 0xfffc0000) >> 17
                tm   = (reorderRead2 & 0x00030000) >> 16
                se   = (reorderRead2 & 0x0000ffff) >> 0

                val3 = (reorderRead3 & 0xffffffff) >> 0

                print ("%s  %s %s %s %s" % ("WDSP Reorder Table", "Slot:", slot, "Seg:", seg))
                print ()
                print ("%s" % ("ADC"))
                print ("%-10s %-1s %-4s %-1s %3s %3s %3s %3s %3s %3s %3s %3s %-1s %-4s %-1s %3s %3s %3s %3s %3s %3s %3s %3s %-1s %-4s %-1s %2s %6s %10s %-1s %-4s %-1s %10s" % ("Decimation", "|", "Addr", "|", "M7", "M6", "M5", "M4", "M3", "M2", "M1", "M0", "|", "Addr", "|", "M15", "M14", "M13", "M12", "M11", "M10", "M9", "M8", "|", "Addr", "|", "TM", "SE", "Reserved", "|", "Addr", "|", "Reserved"))
                print ("%-10s %-1s %-4s %-1s %3s %3s %3s %3s %3s %3s %3s %3s %-1s %-4s %-1s %3s %3s %3s %3s %3s %3s %3s %3s %-1s %-4s %-1s %2s %6s %10s %-1s %-4s %-1s %10s" % ("-"*10, "|", "-"*4, "|", "-"*3, "-"*3, "-"*3, "-"*3, "-"*3, "-"*3, "-"*3, "-"*3, "|", "-"*4, "|", "-"*3, "-"*3, "-"*3, "-"*3, "-"*3, "-"*3, "-"*3, "-"*3, "|", "-"*4, "|", "-"*2, "-"*6, "-"*10, "|", "-"*4, "|", "-"*10))
                print ("%-10s %-1s %-4s %-1s %3s %3s %3s %3s %3s %3s %3s %3s %-1s %-4s %-1s %3s %3s %3s %3s %3s %3s %3s %3s %-1s %-4s %-1s %2s %6s %10s %-1s %-4s %-1s %10s" % (decimationNum, "|", "0x00", "|", hex(m7), hex(m6), hex(m5), hex(m4), hex(m3), hex(m2), hex(m1), hex(m0), "|", "0x01", "|", hex(m15), hex(m14), hex(m13), hex(m12), hex(m11), hex(m10), hex(m9), hex(m8), "|", "0x02", "|", tm, hex(se), hex(res), "|", "0x03", "|", hex(val3)))
                print ()
                completedItems.append(_item)

    @staticmethod
    def _reorderLoad(params, loadFile):
        '''-load=filename\n\nLoad values from the specified file into the Sailboat JESD Data Reorder mechanism.\n'''
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        completedItems = []

        for slot, seg in  params.pins.units:
            _item = "Slot" + str(slot) + ".AD9689Seg" + str(seg)
            if _item not in completedItems:
                reg = WdspCommon._getSailboat(slot, seg)
                try:
                    with open(loadFile, 'r') as f:
                        if f.mode == 'r':
                            contents = f.readlines()
                            for line in contents:
                                foundIndex = 0
                                foundIndex = line.find(";")
                                if foundIndex == 0:
                                    continue
                                elif foundIndex != -1:
                                    splitLine = line[:foundIndex].split(" ", 1)
                                else:
                                    splitLine = line.split(" ", 1)
                                addr = int(splitLine[0].replace("address=",""), 0)
                                if addr not in customdigregs.reorderValidRegs:
                                    print ("got an invalid addr %s from file %s" % (hex(addr), loadFile))
                                    return
                                dataStr = splitLine[1].replace("value=","").strip("\n")
                                if dataStr.find(";") > -1:
                                    dataStr = dataStr[:dataStr.find(";")]
                                data = int(dataStr, 0) & 0xffffffff
                                reg.write(SAIL.DIG_REORDER_DAT_P, addr)
                                reg.write(SAIL.DIG_REORDER_DAT, data)
                            print ("Loaded file: %s for slot %s seg %s" % (loadFile, slot, seg))
                            completedItems.append(_item)
                except Exception as e:
                    print ("Could not open file %s because %s" % (loadFile, str(e)))
                    return
        return True

    @staticmethod
    def _reorderSave(params, saveFile):
        '''-save=filename\n\nSave values from the Sailboat JESD Data Reorder mechanism to the specified file.\nThis file can be used for a subsequent wdspd dig reorder -load=filename command.\n'''
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        rsrcName = None
        _slot = -1
        _seg  = -1
        completedItems = []

        for slot, seg in  params.pins.units:
            _item = "Slot" + str(slot) + ".AD9689Seg" + str(seg)
            if _slot == -1:
                _slot = slot
                _seg = seg
            if _item not in completedItems:
                completedItems.append(_item)

        if len(completedItems) > 1:
            print ("Warning: save to file %s, only one seg will be saved" % (saveFile))

        reg = WdspCommon._getSailboat(slot, seg)
        try:
            with open(saveFile, 'w') as f:
                for addr in customdigregs.reorderValidRegs:
                    reg.write(SAIL.DIG_REORDER_DAT_P, addr)
                    f.write ("address=%s value=%s\n" % (hex(addr),hex(reg.read(SAIL.DIG_REORDER_DAT) & 0xffffffff)))
                print ("Saved from slot %s seg %s to file: %s" % (_slot, _seg, saveFile))
        except Exception as e:
            print ("Could not save to file %s because %s" % (saveFile, str(e)))
            return

    @staticmethod
    def reorder(params):
        '''reorder\n\nProvides access to reorder data in the wdsp_dig instrument.\n\n-display will display the contents of the reorder information.\n\n-save=file will save the reorder information to the specified file.\nThis command will not attempt to protect an existing file over and above the filesystem protections.\nThe file will contain 'address=<addr> value=<value>' per line. Addr and value are in hex.\nThis command will only save data from the first segment of the execution context.\n\n-load=file will load the reorder information from the specified file.\nThis file should contain 'address=<addr> value=<value> [;text]' per line.\nText following ';' will be ignored during loading.\n<addr> is a 2 bit value specified in hex and has valid values of 0x0-0x3.\n<value> is a 32 bit unsigned value specified in hex and has valid values of 0x0-0xFFFFFFFF.\nThis command will load data into all segments of the execution context.\n'''
        if params['display']:
            params['args'].remove("display")
            WdspDIG._reorderDisplay(params)
            return True
        elif params['ifile'] is not None:
            loadFile = params['ifile']
            params['args'].remove("load")
            WdspDIG._reorderLoad(params, loadFile)
            return True
        elif params['ofile'] is not None:
            saveFile = params['ofile']
            params['args'].remove("save")
            WdspDIG._reorderSave(params, saveFile)
            return True
        return True

    @staticmethod
    def _displayCrossSegmentTrigger(slot, rsrcList):
        master = ""
        source = ""
        xsegEnable = ""
        for index, rsrc in enumerate(rsrcList):
            if (index == 0 or index == 2):
                sailreg = WdspCommon._getSailboat(slot, (index/2)+1)
                xsegCtl = sailreg.read(SAIL.DIG_XSEG_CTL)
                masterFlag = ((xsegCtl & SAIL.DIG_XSEG_CTL_START_MASTER) >> SAIL.DIG_XSEG_CTL_START_MASTER_OFFSET)
                if (masterFlag == 1):
                    master += " Enabled   "
                else:
                    master += " Disabled  "
                master += "           |"
                sourceFlag = ((xsegCtl & SAIL.DIG_XSEG_CTL_START_MASTER_SRC) >> SAIL.DIG_XSEG_CTL_START_MASTER_SRC_OFFSET)
                sourceSlice = " "
                if (masterFlag == 0):
                    sourceSlice += "["
                if (sourceFlag == 0):
                    sourceSlice += "Ch1 SyncBus"
                elif (sourceFlag == 1):
                    sourceSlice += "Ch1 CPU"
                elif (sourceFlag == 2):
                    sourceSlice += "Ch1 Envelope Power"
                elif (sourceFlag == 3):
                    sourceSlice += "Ch2 SyncBus"
                elif (sourceFlag == 4):
                    sourceSlice += "Ch2 CPU"
                elif (sourceFlag == 5):
                    sourceSlice += "Ch2 Envelope Power"
                else:
                    sourceSlice += 'Unknown' + "(" + str(sourceFlag) + ")"
                if (masterFlag == 0):
                    sourceSlice += "]"
                source += '{:22}'.format(sourceSlice)
                source += '|'
            rsrc += '_A'
            reg = getRegister()
            reg.setResource(rsrc)
            chEnable = "No  " 
            if (((reg.read(SAIL.DIG_CONTROL) & SAIL.DIG_CONTROL_XSEG_START_EN) >> SAIL.DIG_CONTROL_XSEG_START_EN_OFFSET) == 1):
                chEnable = "Yes "
            xsegEnable += ' Ch' + str(index+1) + ' : ' + chEnable
            if (index % 2 == 1):
                xsegEnable += "|"
        
        print ("Cross Segment Trigger Start |       Slice 1        |       Slice 2        |")
        print ("--------------------------- | -------------------- | -------------------- |")
        print ("                     Master |%s"%master)
        print ("                     Source |%s"%source)
        print ("  Use Cross Segment Trigger |%s"%xsegEnable)
        print ("----------------------------| -------------------- | -------------------- |")
        print ()
        print ()
        return
                         
    @staticmethod
    def _triggerDisplay(params):
        
        rsrcList = []
        for slot in  params.pins.slots:
            rsrcList = WdspDIG._getResourcesForSlot(slot, rsrcList)
        prevSlot = -1
        prevSeg = -1
        kayak_reg_x0108 = {}
        kayak_reg_x010C = {}
        kayak_reg_x0110 = {}
        kayak_reg_x0114 = {}
        kayak_reg_x0118 = {}
        kayak_reg_x0300 = {}
        kayak_reg_x0304 = {}
        kayak_reg_x0308 = {}
        kayak_reg_x030C = {}
        kayak_reg_x0310 = {}
        sail_reg_x0118 = {}
        sail_reg_x011C = {}
        sail_reg_x02AC = {}
        sail_reg_x0200 = {}
        sail_reg_x0204 = {}
        sail_reg_x0260 = {}
        sail_reg_x0268 = {}
        sail_reg_x0280 = {}
        sail_reg_x0284 = {}
        sail_reg_x0288 = {}
        sail_reg_x028C = {}
        sail_reg_x0290 = {}
        sail_reg_x0294 = {}
        sail_reg_x0298 = {}
        sail_reg_x029C = {}
        sail_reg_x02A0 = {}
        sail_reg_x02A4 = {}
        sail_reg_x02A8 = {}
        sail_reg_x02B8 = {}
        sail_reg_x02CC = {}
        sail_reg_x02D0 = {}
        sail_reg_x02D4 = {}
        sail_reg_x02D8 = {}
        sail_reg_x0304 = {}
        sail_reg_x1FD8_arm = {}
        sail_reg_x1FD8_start = {}
        sail_reg_x1FD8_stop = {}
        sail_reg_x0118_flag = {}
        sail_reg_x011C_flag = {}
        sail_reg_x02AC_flag = {}
        sail_reg_x0200_flag = {}
        sail_reg_x0204_flag = {}
        sail_reg_x0260_flag = {}
        sail_reg_x0268_flag = {}
        sail_reg_x0280_flag = {}
        sail_reg_x0284_flag = {}
        sail_reg_x0288_flag = {}
        sail_reg_x028C_flag = {}
        sail_reg_x0290_flag = {}
        sail_reg_x0294_flag = {}
        sail_reg_x0298_flag = {}
        sail_reg_x029C_flag = {}
        sail_reg_x02A0_flag = {}
        sail_reg_x02A4_flag = {}
        sail_reg_x02A8_flag = {}
        sail_reg_x02B8_flag = {}
        sail_reg_x02CC_flag = {}
        sail_reg_x02D0_flag = {}
        sail_reg_x02D4_flag = {}
        sail_reg_x02D8_flag = {}
        sail_reg_x0304_flag = {}
        completedResource = []
        for rsrc in rsrcList:
            rsrcName = rsrc
            slot = WdspDIG._getSlotFromRsrcName(rsrcName)
            channel = WdspDIG._getChannelFromRsrcName(rsrcName)
            seg = WdspDIG._getSegFromRsrcName(rsrcName)
            if prevSlot != slot:
                kayak_reg_x0108[slot] = ""
                kayak_reg_x010C[slot] = ""
                kayak_reg_x0110[slot] = ""
                kayak_reg_x0114[slot] = ""
                kayak_reg_x0118[slot] = ""
                kayak_reg_x0300[slot] = ""
                kayak_reg_x0304[slot] = ""
                kayak_reg_x0308[slot] = ""
                kayak_reg_x030C[slot] = ""
                kayak_reg_x0310[slot] = ""
                sail_reg_x0200["None"] = ""
                sail_reg_x0204["None"] = ""
                sail_reg_x0260["None"] = ""
                sail_reg_x0268["None"] = ""
                sail_reg_x0280["None"] = ""
                sail_reg_x0284["None"] = ""
                sail_reg_x0288["None"] = ""
                sail_reg_x028C["None"] = ""
                sail_reg_x0290["None"] = ""
                sail_reg_x0294["None"] = ""
                sail_reg_x0298["None"] = ""
                sail_reg_x029C["None"] = ""
                sail_reg_x02A0["None"] = ""
                sail_reg_x02A4["None"] = ""
                sail_reg_x02A8["None"] = ""
                sail_reg_x02B8["None"] = ""
                sail_reg_x02CC["None"] = ""
                sail_reg_x02D0["None"] = ""
                sail_reg_x02D4["None"] = ""
                sail_reg_x02D8["None"] = ""
                sail_reg_x0304["None"] = ""
                sail_reg_x1FD8_arm["None"] = ""
                sail_reg_x1FD8_start["None"] = ""
                sail_reg_x1FD8_stop["None"] = ""
                sail_reg_x0200_flag["None"] = ""
                sail_reg_x0204_flag["None"] = ""
                sail_reg_x0260_flag["None"] = ""
                sail_reg_x0268_flag["None"] = ""
                sail_reg_x0280_flag["None"] = ""
                sail_reg_x0284_flag["None"] = ""
                sail_reg_x0288_flag["None"] = ""
                sail_reg_x028C_flag["None"] = ""
                sail_reg_x0290_flag["None"] = ""
                sail_reg_x0294_flag["None"] = ""
                sail_reg_x0298_flag["None"] = ""
                sail_reg_x029C_flag["None"] = ""
                sail_reg_x02A0_flag["None"] = ""
                sail_reg_x02A4_flag["None"] = ""
                sail_reg_x02A8_flag["None"] = ""
                sail_reg_x02B8_flag["None"] = ""
                sail_reg_x02CC_flag["None"] = ""
                sail_reg_x02D0_flag["None"] = ""
                sail_reg_x02D4_flag["None"] = ""
                sail_reg_x02D8_flag["None"] = ""
                sail_reg_x0304_flag["None"] = ""
            rsrcNameShort = rsrcName[:-2]
            segName = rsrcName[:-3] + str(seg)
            if rsrcNameShort not in completedResource:
                if prevSeg != seg:  
                    #print ("segName = %s"%segName)
                    sail_reg_x0118[segName] = ""
                    sail_reg_x011C[segName] = ""
                    sail_reg_x02AC[segName] = ""
                    sail_reg_x0118_flag[segName] = ""
                    sail_reg_x011C_flag[segName] = ""
                    sail_reg_x02AC_flag[segName] = ""
                    sail_reg_x0304_flag[segName] = ""
                    prevSeg = seg
                sail_reg_x0200[rsrcNameShort] = ""
                sail_reg_x0204[rsrcNameShort] = ""
                sail_reg_x0260[rsrcNameShort] = ""
                sail_reg_x0268[rsrcNameShort] = ""
                sail_reg_x0280[rsrcNameShort] = ""
                sail_reg_x0284[rsrcNameShort] = ""
                sail_reg_x0288[rsrcNameShort] = ""
                sail_reg_x028C[rsrcNameShort] = ""
                sail_reg_x0290[rsrcNameShort] = ""
                sail_reg_x0294[rsrcNameShort] = ""
                sail_reg_x0298[rsrcNameShort] = ""
                sail_reg_x029C[rsrcNameShort] = ""
                sail_reg_x02A0[rsrcNameShort] = ""
                sail_reg_x02A4[rsrcNameShort] = ""
                sail_reg_x02A8[rsrcNameShort] = ""
                sail_reg_x02B8[rsrcNameShort] = ""
                sail_reg_x02CC[rsrcNameShort] = ""
                sail_reg_x02D0[rsrcNameShort] = ""
                sail_reg_x02D4[rsrcNameShort] = ""
                sail_reg_x02D8[rsrcNameShort] = ""
                sail_reg_x1FD8_arm[rsrcNameShort] = ""
                sail_reg_x1FD8_start[rsrcNameShort] = ""
                sail_reg_x1FD8_stop[rsrcNameShort] = ""

                sail_reg_x0200_flag[rsrcNameShort] = ""
                sail_reg_x0204_flag[rsrcNameShort] = ""
                sail_reg_x0260_flag[rsrcNameShort] = ""
                sail_reg_x0268_flag[rsrcNameShort] = ""
                sail_reg_x0280_flag[rsrcNameShort] = ""
                sail_reg_x0284_flag[rsrcNameShort] = ""
                sail_reg_x0288_flag[rsrcNameShort] = ""
                sail_reg_x028C_flag[rsrcNameShort] = ""
                sail_reg_x0290_flag[rsrcNameShort] = ""
                sail_reg_x0294_flag[rsrcNameShort] = ""
                sail_reg_x0298_flag[rsrcNameShort] = ""
                sail_reg_x029C_flag[rsrcNameShort] = ""
                sail_reg_x02A0_flag[rsrcNameShort] = ""
                sail_reg_x02A4_flag[rsrcNameShort] = ""
                sail_reg_x02A8_flag[rsrcNameShort] = ""
                sail_reg_x02B8_flag[rsrcNameShort] = ""
                sail_reg_x02CC_flag[rsrcNameShort] = ""
                sail_reg_x02D0_flag[rsrcNameShort] = ""
                sail_reg_x02D4_flag[rsrcNameShort] = ""
                sail_reg_x02D8_flag[rsrcNameShort] = ""
                completedResource.append(rsrcNameShort)

        pinCnt = 0
        completedResource = []
        allSlots = []
        allSegs = []
        allRsrcs = []
        for rsrc in rsrcList:
            rsrcName = rsrc            
            slot = WdspDIG._getSlotFromRsrcName(rsrcName)
            channel = WdspDIG._getChannelFromRsrcName(rsrcName)
            seg = WdspDIG._getSegFromRsrcName(rsrcName)
            if prevSlot != slot:
                regKayak = WdspCommon._getKayak(slot)
                kayak_reg_x0108[slot] = regKayak.read("KAYAK.DCV_SYNC_MON_Kayak")
                kayak_reg_x010C[slot] = regKayak.read("KAYAK.DCV_TRIG_FRC_SEG1_Kayak")
                kayak_reg_x0110[slot] = regKayak.read("KAYAK.DCV_TRIG_MON_SEG1_Kayak")
                kayak_reg_x0114[slot] = regKayak.read("KAYAK.DCV_TRIG_FRC_SEG2_Kayak")
                kayak_reg_x0118[slot] = regKayak.read("KAYAK.DCV_TRIG_MON_SEG2_Kayak")
                kayak_reg_x0300[slot] = regKayak.read("KAYAK.TRG_INT_RCV_Kayak")
                kayak_reg_x0304[slot] = regKayak.read("KAYAK.TRG_EXT_RCV_Kayak")
                kayak_reg_x0308[slot] = regKayak.read("KAYAK.TRG_START_SEL_Kayak")
                kayak_reg_x030C[slot] = regKayak.read("KAYAK.TRG_ARM_SEL_Kayak")
                kayak_reg_x0310[slot] = regKayak.read("KAYAK.TRG_STOP_SEL_Kayak")
                allSlots.append(slot)
                prevSlot = slot
            rsrcNameShort = rsrcName[:-2]
            chanNum = rsrcNameShort[-1:]
            segName = rsrcName[:-3] + str(seg)
            if rsrcNameShort not in completedResource:
                reg = getRegister()
                reg.setResource(rsrc)
                #print ("++++ rsrc = %s rsrcNameShort = %s"%(rsrc,rsrcNameShort))
                if prevSeg != segName:
                    #print ("xxxx segName = %s"%segName)
                    sail_reg_x0118[segName] = reg.read("SAIL.SAIL_CONTROL") & 0x1ff
                    sail_reg_x011C[segName] = reg.read("SAIL.SAIL_TRG_TEST") & 0x1ffff
                    sail_reg_x02AC[segName] = reg.read("SAIL.DIG_TRG_LOG_CNT") & SAIL.DIG_TRG_LOG_CNT_VAL
                    sail_reg_x0304[segName] = reg.read("SAIL.DIG_XSEG_CTL") & 0x7ffff
                    allSegs.append(segName)
                    prevSeg = segName
                sail_reg_x0200[rsrcNameShort] = reg.read("SAIL.DIG_STATUS") & 0x3f
                sail_reg_x0204[rsrcNameShort] = reg.read("SAIL.DIG_CONTROL") & 0x3fffffff
                sail_reg_x0260[rsrcNameShort] = reg.read("SAIL.DIG_CAPTURE_SZ") & SAIL.DIG_CAPTURE_SZ_VAL
                sail_reg_x0268[rsrcNameShort] = reg.read("SAIL.DIG_CAPTURE_CNT") & SAIL.DIG_CAPTURE_CNT_VAL
                sail_reg_x0280[rsrcNameShort] = reg.read("SAIL.DIG_SYNC_BUS") & 0x3f
                sail_reg_x0284[rsrcNameShort] = reg.read("SAIL.DIG_TRG_POS_DEL") & SAIL.DIG_TRG_POS_DEL_VAL
                sail_reg_x0288[rsrcNameShort] = reg.read("SAIL.DIG_TRG_NEG_DEL") & SAIL.DIG_TRG_NEG_DEL_VAL
                sail_reg_x028C[rsrcNameShort] = reg.read("SAIL.DIG_DPATH_DEL") & SAIL.DIG_DPATH_DEL_VAL
                sail_reg_x0290[rsrcNameShort] = reg.read("SAIL.DIG_UTP_PERIOD") & SAIL.DIG_UTP_PERIOD_VAL
                sail_reg_x0294[rsrcNameShort] = reg.read("SAIL.DIG_NUM_AVG_REQ") & SAIL.DIG_NUM_AVG_REQ_VAL
                sail_reg_x0298[rsrcNameShort] = reg.read("SAIL.DIG_NUM_AVG_ACT") & SAIL.DIG_NUM_AVG_ACT_VAL
                sail_reg_x029C[rsrcNameShort] = reg.read("SAIL.DIG_NUM_LOOPS_REQ") & SAIL.DIG_NUM_LOOPS_REQ_VAL
                sail_reg_x02A0[rsrcNameShort] = reg.read("SAIL.DIG_NUM_LOOPS_ACT") & SAIL.DIG_NUM_LOOPS_ACT_VAL
                sail_reg_x02A4[rsrcNameShort] = reg.read("SAIL.DIG_TRG_SYNC_CNT") & SAIL.DIG_TRG_SYNC_CNT_VAL
                sail_reg_x02A8[rsrcNameShort] = reg.read("SAIL.DIG_TRG_CPU_CNT") & SAIL.DIG_TRG_CPU_CNT_VAL
                sail_reg_x02B8[rsrcNameShort] = reg.read("SAIL.DIG_TEST_RAMP_GEN") & 0x1ff
                sail_reg_x02CC[rsrcNameShort] = reg.read("SAIL.DIG_PWR_TRG_CTL") & 0x3fffffff
                sail_reg_x02D0[rsrcNameShort] = reg.read("SAIL.DIG_PWR_TRG_LVL1") & SAIL.DIG_PWR_TRG_LVL1_VAL
                sail_reg_x02D4[rsrcNameShort] = reg.read("SAIL.DIG_PWR_TRG_LVL2") & SAIL.DIG_PWR_TRG_LVL2_VAL
                sail_reg_x02D8[rsrcNameShort] = reg.read("SAIL.DIG_TRG_PWR_CNT") & SAIL.DIG_TRG_PWR_CNT_VAL
                itrgCsrPWrite = 0
                if (int(chanNum) % 2) == 1:
                    itrgCsrPWrite = 0 ## Ch1 Arm, Start, Stop
                else:
                    itrgCsrPWrite = 3 ## Ch2 Arm, Start, Stop
                reg.write(SAIL.ITRG_CSR_P, (itrgCsrPWrite << SAIL.ITRG_CSR_P_NUM_OFFSET) | SAIL.ITRG_CSR_P_NUM_WE)
                sail_reg_x1FD8_arm[rsrcNameShort] = reg.read("SAIL.ITRG_CSR")
                reg.write(SAIL.ITRG_CSR_P, (itrgCsrPWrite+1 << SAIL.ITRG_CSR_P_NUM_OFFSET) | SAIL.ITRG_CSR_P_NUM_WE)
                sail_reg_x1FD8_start[rsrcNameShort] = reg.read("SAIL.ITRG_CSR")
                reg.write(SAIL.ITRG_CSR_P, (itrgCsrPWrite+2 << SAIL.ITRG_CSR_P_NUM_OFFSET) | SAIL.ITRG_CSR_P_NUM_WE)
                sail_reg_x1FD8_stop[rsrcNameShort] = reg.read("SAIL.ITRG_CSR")

                allRsrcs.append(rsrcNameShort)
                pinCnt = pinCnt + 1
                completedResource.append(rsrcNameShort)

        allSlotsSorted = sorted(list(dict.fromkeys(allSlots)))
        allSegsSorted = sorted(list(dict.fromkeys(allSegs)))
        allRsrcsSorted = sorted(list(dict.fromkeys(allRsrcs)))
#        print ("allSlots:", allSlots, "allSlotsSorted:", allSlotsSorted)
#        print ("allSegs:", allSegs, "allSegsSorted:", allSegsSorted)
#        print ("allRsrcs:", allRsrcs, "allRsrcsSorted:", allRsrcsSorted)
        for slotNum in allSlotsSorted:
            if kayak_reg_x0108[slotNum] != WdspDIG._TRIG_KAYAK_DICT_[0x0108][0]:
                WdspDIG._TRIG_KAYAK_DICT_[0x0108][1] = "<-->"
            else:
                WdspDIG._TRIG_KAYAK_DICT_[0x0108][1] = ""
            if kayak_reg_x010C[slotNum] != WdspDIG._TRIG_KAYAK_DICT_[0x010C][0]:
                WdspDIG._TRIG_KAYAK_DICT_[0x010C][1] = "<-->"
            else:
                WdspDIG._TRIG_KAYAK_DICT_[0x010C][1] = ""
            if kayak_reg_x0110[slotNum] != WdspDIG._TRIG_KAYAK_DICT_[0x0110][0]:
                WdspDIG._TRIG_KAYAK_DICT_[0x0110][1] = "<-->"
            else:
                WdspDIG._TRIG_KAYAK_DICT_[0x0110][1] = ""
            if kayak_reg_x0114[slotNum] != WdspDIG._TRIG_KAYAK_DICT_[0x0114][0]:
                WdspDIG._TRIG_KAYAK_DICT_[0x0114][1] = "<-->"
            else:
                WdspDIG._TRIG_KAYAK_DICT_[0x0114][1] = ""
            if kayak_reg_x0118[slotNum] != WdspDIG._TRIG_KAYAK_DICT_[0x0118][0]:
                WdspDIG._TRIG_KAYAK_DICT_[0x0118][1] = "<-->"
            else:
                WdspDIG._TRIG_KAYAK_DICT_[0x0118][1] = ""
            if kayak_reg_x0300[slotNum] != WdspDIG._TRIG_KAYAK_DICT_[0x0300][0]:
                WdspDIG._TRIG_KAYAK_DICT_[0x0300][1] = "<-->"
            else:
                WdspDIG._TRIG_KAYAK_DICT_[0x0300][1] = ""
            if kayak_reg_x0304[slotNum] != WdspDIG._TRIG_KAYAK_DICT_[0x0304][0]:
                WdspDIG._TRIG_KAYAK_DICT_[0x0304][1] = "<-->"
            else:
                WdspDIG._TRIG_KAYAK_DICT_[0x0304][1] = ""
            if kayak_reg_x0308[slotNum] != WdspDIG._TRIG_KAYAK_DICT_[0x0308][0]:
                WdspDIG._TRIG_KAYAK_DICT_[0x0308][1] = "<-->"
            else:
                WdspDIG._TRIG_KAYAK_DICT_[0x0308][1] = ""
            if kayak_reg_x030C[slotNum] != WdspDIG._TRIG_KAYAK_DICT_[0x030C][0]:
                WdspDIG._TRIG_KAYAK_DICT_[0x030C][1] = "<-->"
            else:
                WdspDIG._TRIG_KAYAK_DICT_[0x030C][1] = ""
            if kayak_reg_x0310[slotNum] != WdspDIG._TRIG_KAYAK_DICT_[0x0310][0]:
                WdspDIG._TRIG_KAYAK_DICT_[0x0310][1] = "<-->"
            else:
                WdspDIG._TRIG_KAYAK_DICT_[0x0310][1] = ""

            slotSearchStr = "Slot" + str(slotNum)
            searchStr = "Slot" + str(slotNum) + ".DIG_"
            segsInSlot = [i for i in allSegsSorted if i.startswith(slotSearchStr)] # returns list with all segs in slot
            rsrcsInSlot = [i for i in allRsrcsSorted if i.startswith(slotSearchStr)] # returns list with all segs in slot
#            print ("rsrcsInSlot:", rsrcsInSlot)
            seg1Num = segsInSlot[0][-1:]
            seg1Str = searchStr + seg1Num
            rsrcStr = []
            for i in range(4):
                rsrcStr.append("None")
                rsrcNum = i + 1
                for rsrc in completedResource:
                    comparisonStr = searchStr + str(rsrcNum)
                    if comparisonStr == rsrc:
                        rsrcStr[i] = rsrc
            #print ("rsrcStr:", rsrcStr)
            print ("%s  %s %s" % ("WDSP Trigger Summary", "Slot:", slotNum))
            print ()
            WdspDIG._displayCrossSegmentTrigger(slotNum, rsrcStr)
            seg2Num = segsInSlot[1][-1:]
            seg2Str = searchStr + seg2Num
            for segStr in (seg1Str, seg2Str):
                if sail_reg_x0118[segStr] != WdspDIG._TRIG_SAILBOAT_DICT_[0x0118][0]:
                    sail_reg_x0118_flag[segStr] = "<-->"
                else:
                    sail_reg_x0118_flag[segStr] = ""
                if sail_reg_x011C[segStr] != WdspDIG._TRIG_SAILBOAT_DICT_[0x011C][0]:
                    sail_reg_x011C_flag[segStr] = "<-->"
                else:
                    sail_reg_x011C_flag[segStr] = ""
                if sail_reg_x02AC[segStr] != WdspDIG._TRIG_SAILBOAT_DICT_[0x02AC][0]:
                    sail_reg_x02AC_flag[segStr] = "<-->"
                else:
                    sail_reg_x02AC_flag[segStr] = ""
                if sail_reg_x0304[segStr] != WdspDIG._TRIG_SAILBOAT_DICT_[0x0304][0]:
                    sail_reg_x0304_flag[segStr] = "<-->"
                else:
                    sail_reg_x0304_flag[segStr] = ""
                    
            for index, rsrc in enumerate(rsrcStr):
                #print ("index = %d rsrc = %s"%(index, rsrc))
                if sail_reg_x0200[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0200][index][0]:
                    sail_reg_x0200_flag[rsrc] = "<-->"
                else:
                    sail_reg_x0200_flag[rsrc] = ""
                # WDSP inverts ADC sample polarity; set expected value for chan 2 & chan 4 to 0x1008
                if index%2 == 1: # index is 0 based; index=1 is chan=2, index=3 is chan=4
                    WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0204][index][0] = 0x1008
                if sail_reg_x0204[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0204][index][0]:
                    sail_reg_x0204_flag[rsrc] = "<-->"
                else:
                    sail_reg_x0204_flag[rsrc] = ""
                if sail_reg_x0260[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0260][index][0]:
                    sail_reg_x0260_flag[rsrc] = "<-->"
                else:
                    sail_reg_x0260_flag[rsrc] = ""
                if sail_reg_x0268[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0268][index][0]:
                    sail_reg_x0268_flag[rsrc] = "<-->"
                else:
                    sail_reg_x0268_flag[rsrc] = ""
                if sail_reg_x0280[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0280][index][0]:
                    sail_reg_x0280_flag[rsrc] = "<-->"
                else:
                    sail_reg_x0280_flag[rsrc] = ""
                if sail_reg_x0284[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0284][index][0]:
                    sail_reg_x0284_flag[rsrc] = "<-->"
                else:
                    sail_reg_x0284_flag[rsrc] = ""
                if sail_reg_x0288[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0288][index][0]:
                    sail_reg_x0288_flag[rsrc] = "<-->"
                else:
                    sail_reg_x0288_flag[rsrc] = ""
                if sail_reg_x028C[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x028C][index][0]:
                    sail_reg_x028C_flag[rsrc] = "<-->"
                else:
                    sail_reg_x028C_flag[rsrc] = ""
                if sail_reg_x0290[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0290][index][0]:
                    sail_reg_x0290_flag[rsrc] = "<-->"
                else:
                    sail_reg_x0290_flag[rsrc] = ""
                if sail_reg_x0294[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0294][index][0]:
                    sail_reg_x0294_flag[rsrc] = "<-->"
                else:
                    sail_reg_x0294_flag[rsrc] = ""
                if sail_reg_x0298[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0298][index][0]:
                    sail_reg_x0298_flag[rsrc] = "<-->"
                else:
                    sail_reg_x0298_flag[rsrc] = ""
                if sail_reg_x029C[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x029C][index][0]:
                    sail_reg_x029C_flag[rsrc] = "<-->"
                else:
                    sail_reg_x029C_flag[rsrc] = ""
                if sail_reg_x02A0[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02A0][index][0]:
                    sail_reg_x02A0_flag[rsrc] = "<-->"
                else:
                    sail_reg_x02A0_flag[rsrc] = ""
                if sail_reg_x02A4[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02A4][index][0]:
                    sail_reg_x02A4_flag[rsrc] = "<-->"
                else:
                    sail_reg_x02A4_flag[rsrc] = ""
                if sail_reg_x02A8[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02A8][index][0]:
                    sail_reg_x02A8_flag[rsrc] = "<-->"
                else:
                    sail_reg_x02A8_flag[rsrc] = ""
                if sail_reg_x02B8[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02B8][index][0]:
                    sail_reg_x02B8_flag[rsrc] = "<-->"
                else:
                    sail_reg_x02B8_flag[rsrc] = ""
                if sail_reg_x02CC[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02CC][index][0]:
                    sail_reg_x02CC_flag[rsrc] = "<-->"
                else:
                    sail_reg_x02CC_flag[rsrc] = ""
                if sail_reg_x02D0[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02D0][index][0]:
                    sail_reg_x02D0_flag[rsrc] = "<-->"
                else:
                    sail_reg_x02D0_flag[rsrc] = ""
                if sail_reg_x02D4[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02D4][index][0]:
                    sail_reg_x02D4_flag[rsrc] = "<-->"
                else:
                    sail_reg_x02D4_flag[rsrc] = ""
                if sail_reg_x02D8[rsrc] != WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02D8][index][0]:
                    sail_reg_x02D8_flag[rsrc] = "<-->"
                else:
                    sail_reg_x02D8_flag[rsrc] = ""

            print ("%-37s %-1s %-26s %-33s %-31s" % ("Kayak", "|", "Sailboat", "Slice " + seg1Num, "Slice " + seg2Num))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-26s %-1s %-4s %-26s" % ("Addr", "Value", "Flag", "Register", "|", "Addr", "Register", "|", "Flag", "Value", "|", "Flag", "Value"))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-26s %-1s %-4s %-26s" % ("-"*6, "-"*6, "-"*4, "-"*18, "|", "-"*6, "-"*17, "|", "-"*4, "-"*10, "|", "-"*4, "-"*10))

            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-26s %-1s %-4s %-26s" % ("0x0108", "{:#06x}".format(kayak_reg_x0108[slotNum]), WdspDIG._TRIG_KAYAK_DICT_[0x0108][1], WdspDIG._TRIG_KAYAK_DICT_[0x0108][2] + "*", "|", "0x0118", WdspDIG._TRIG_SAILBOAT_DICT_[0x0118][2], "|", sail_reg_x0118_flag[seg1Str], "{:#010x}".format(sail_reg_x0118[seg1Str]), "|", sail_reg_x0118_flag[seg2Str], "{:#010x}".format(sail_reg_x0118[seg2Str])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-26s %-1s %-4s %-26s" % ("0x010C", "{:#06x}".format(kayak_reg_x010C[slotNum]), WdspDIG._TRIG_KAYAK_DICT_[0x010C][1], WdspDIG._TRIG_KAYAK_DICT_[0x010C][2] + "*", "|", "0x011C", WdspDIG._TRIG_SAILBOAT_DICT_[0x011C][2] + "*", "|", sail_reg_x011C_flag[seg1Str], "{:#010x}".format(sail_reg_x011C[seg1Str]), "|", sail_reg_x011C_flag[seg2Str], "{:#010x}".format(sail_reg_x011C[seg2Str])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-26s %-1s %-4s %-26s" % ("0x0110", "{:#06x}".format(kayak_reg_x0110[slotNum]), WdspDIG._TRIG_KAYAK_DICT_[0x0110][1], WdspDIG._TRIG_KAYAK_DICT_[0x0110][2] + "*", "|", "0x02AC", WdspDIG._TRIG_SAILBOAT_DICT_[0x02AC][2], "|", sail_reg_x02AC_flag[seg1Str], "{:#010x}".format(sail_reg_x02AC[seg1Str]), "|", sail_reg_x02AC_flag[seg2Str], "{:#010x}".format(sail_reg_x02AC[seg2Str])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-26s %-1s %-4s %-26s" % ("0x0114", "{:#06x}".format(kayak_reg_x0114[slotNum]), WdspDIG._TRIG_KAYAK_DICT_[0x0114][1], WdspDIG._TRIG_KAYAK_DICT_[0x0114][2] + "*", "|", "0x0304", WdspDIG._TRIG_SAILBOAT_DICT_[0x0304][2], "|", sail_reg_x0304_flag[seg1Str], "{:#010x}".format(sail_reg_x0304[seg1Str]), "|", sail_reg_x0304_flag[seg2Str], "{:#010x}".format(sail_reg_x0304[seg2Str])))
                            
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("0x0118", "{:#06x}".format(kayak_reg_x0118[slotNum]), WdspDIG._TRIG_KAYAK_DICT_[0x0118][1], WdspDIG._TRIG_KAYAK_DICT_[0x0118][2] + "*", "|", "", "", "|", "Flag", "Ch1 Value", "Flag", "Ch2 Value", "|", "Flag", "Ch3 Value", "Flag", "Ch4 Value"))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("0x0300", "{:#06x}".format(kayak_reg_x0300[slotNum]), WdspDIG._TRIG_KAYAK_DICT_[0x0300][1], WdspDIG._TRIG_KAYAK_DICT_[0x0300][2] + "*", "|", "", "", "|", "-"*4, "-"*10, "-"*4, "-"*10, "|", "-"*4, "-"*10, "-"*4, "-"*10))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("0x0304", "{:#06x}".format(kayak_reg_x0304[slotNum]), WdspDIG._TRIG_KAYAK_DICT_[0x0304][1], WdspDIG._TRIG_KAYAK_DICT_[0x0304][2] + "*", "|", "0x0200", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0200][0][2], "|", sail_reg_x0200_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x0200[rsrcStr[0]]), sail_reg_x0200_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x0200[rsrcStr[1]]), "|", sail_reg_x0200_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x0200[rsrcStr[2]]), sail_reg_x0200_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x0200[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("0x0308", "{:#06x}".format(kayak_reg_x0308[slotNum]), WdspDIG._TRIG_KAYAK_DICT_[0x0308][1], WdspDIG._TRIG_KAYAK_DICT_[0x0308][2] + "*", "|", "0x0204", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0204][0][2], "|", sail_reg_x0204_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x0204[rsrcStr[0]]), sail_reg_x0204_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x0204[rsrcStr[1]]), "|", sail_reg_x0204_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x0204[rsrcStr[2]]), sail_reg_x0204_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x0204[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("0x030C", "{:#06x}".format(kayak_reg_x030C[slotNum]), WdspDIG._TRIG_KAYAK_DICT_[0x030C][1], WdspDIG._TRIG_KAYAK_DICT_[0x030C][2] + "*", "|", "0x0260", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0260][0][2], "|", sail_reg_x0260_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x0260[rsrcStr[0]]), sail_reg_x0260_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x0260[rsrcStr[1]]), "|", sail_reg_x0260_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x0260[rsrcStr[2]]), sail_reg_x0260_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x0260[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("0x0310", "{:#06x}".format(kayak_reg_x0310[slotNum]), WdspDIG._TRIG_KAYAK_DICT_[0x0310][1], WdspDIG._TRIG_KAYAK_DICT_[0x0310][2] + "*", "|", "0x0268", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0268][0][2], "|", sail_reg_x0268_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x0268[rsrcStr[0]]), sail_reg_x0268_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x0268[rsrcStr[1]]), "|", sail_reg_x0268_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x0268[rsrcStr[2]]), sail_reg_x0268_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x0268[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x0280", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0280][0][2], "|", sail_reg_x0280_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x0280[rsrcStr[0]]), sail_reg_x0280_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x0280[rsrcStr[1]]), "|", sail_reg_x0280_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x0280[rsrcStr[2]]), sail_reg_x0280_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x0280[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x0284", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0284][0][2], "|", sail_reg_x0284_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x0284[rsrcStr[0]]), sail_reg_x0284_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x0284[rsrcStr[1]]), "|", sail_reg_x0284_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x0284[rsrcStr[2]]), sail_reg_x0284_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x0284[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x0288", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0288][0][2], "|", sail_reg_x0288_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x0288[rsrcStr[0]]), sail_reg_x0288_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x0288[rsrcStr[1]]), "|", sail_reg_x0288_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x0288[rsrcStr[2]]), sail_reg_x0288_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x0288[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x028C", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x028C][0][2], "|", sail_reg_x028C_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x028C[rsrcStr[0]]), sail_reg_x028C_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x028C[rsrcStr[1]]), "|", sail_reg_x028C_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x028C[rsrcStr[2]]), sail_reg_x028C_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x028C[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x0290", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0290][0][2], "|", sail_reg_x0290_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x0290[rsrcStr[0]]), sail_reg_x0290_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x0290[rsrcStr[1]]), "|", sail_reg_x0290_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x0290[rsrcStr[2]]), sail_reg_x0290_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x0290[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x0294", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0294][0][2], "|", sail_reg_x0294_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x0294[rsrcStr[0]]), sail_reg_x0294_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x0294[rsrcStr[1]]), "|", sail_reg_x0294_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x0294[rsrcStr[2]]), sail_reg_x0294_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x0294[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x0298", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x0298][0][2], "|", sail_reg_x0298_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x0298[rsrcStr[0]]), sail_reg_x0298_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x0298[rsrcStr[1]]), "|", sail_reg_x0298_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x0298[rsrcStr[2]]), sail_reg_x0298_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x0298[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-15s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x029C", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x029C][0][2], "|", sail_reg_x029C_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x029C[rsrcStr[0]]), sail_reg_x029C_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x029C[rsrcStr[1]]), "|", sail_reg_x029C_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x029C[rsrcStr[2]]), sail_reg_x029C_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x029C[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x02A0", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02A0][0][2], "|", sail_reg_x02A0_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x02A0[rsrcStr[0]]), sail_reg_x02A0_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x02A0[rsrcStr[1]]), "|", sail_reg_x02A0_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x02A0[rsrcStr[2]]), sail_reg_x02A0_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x02A0[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x02A4", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02A4][0][2], "|", sail_reg_x02A4_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x02A4[rsrcStr[0]]), sail_reg_x02A4_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x02A4[rsrcStr[1]]), "|", sail_reg_x02A4_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x02A4[rsrcStr[2]]), sail_reg_x02A4_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x02A4[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x02A8", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02A8][0][2], "|", sail_reg_x02A8_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x02A8[rsrcStr[0]]), sail_reg_x02A8_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x02A8[rsrcStr[1]]), "|", sail_reg_x02A8_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x02A8[rsrcStr[2]]), sail_reg_x02A8_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x02A8[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x02B8", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02B8][0][2], "|", sail_reg_x02B8_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x02B8[rsrcStr[0]]), sail_reg_x02B8_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x02B8[rsrcStr[1]]), "|", sail_reg_x02B8_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x02B8[rsrcStr[2]]), sail_reg_x02B8_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x02B8[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x02CC", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02CC][0][2], "|", sail_reg_x02CC_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x02CC[rsrcStr[0]]), sail_reg_x02CC_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x02CC[rsrcStr[1]]), "|", sail_reg_x02CC_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x02CC[rsrcStr[2]]), sail_reg_x02CC_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x02CC[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x02D0", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02D0][0][2], "|", sail_reg_x02D0_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x02D0[rsrcStr[0]]), sail_reg_x02D0_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x02D0[rsrcStr[1]]), "|", sail_reg_x02D0_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x02D0[rsrcStr[2]]), sail_reg_x02D0_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x02D0[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x02D4", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02D4][0][2], "|", sail_reg_x02D4_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x02D4[rsrcStr[0]]), sail_reg_x02D4_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x02D4[rsrcStr[1]]), "|", sail_reg_x02D4_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x02D4[rsrcStr[2]]), sail_reg_x02D4_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x02D4[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x02D8", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x02D8][0][2], "|", sail_reg_x02D8_flag[rsrcStr[0]], "{:#010x}".format(sail_reg_x02D8[rsrcStr[0]]), sail_reg_x02D8_flag[rsrcStr[1]], "{:#010x}".format(sail_reg_x02D8[rsrcStr[1]]), "|", sail_reg_x02D8_flag[rsrcStr[2]], "{:#010x}".format(sail_reg_x02D8[rsrcStr[2]]), sail_reg_x02D8_flag[rsrcStr[3]], "{:#010x}".format(sail_reg_x02D8[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x1FD8", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x1FD8][0][2] + " ARM**", "|", "", "{:#010x}".format(sail_reg_x1FD8_arm[rsrcStr[0]]), "", "{:#010x}".format(sail_reg_x1FD8_arm[rsrcStr[1]]), "|", "", "{:#010x}".format(sail_reg_x1FD8_arm[rsrcStr[2]]), "", "{:#010x}".format(sail_reg_x1FD8_arm[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x1FD8", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x1FD8][0][2] + " START**", "|", "", "{:#010x}".format(sail_reg_x1FD8_start[rsrcStr[0]]), "", "{:#010x}".format(sail_reg_x1FD8_start[rsrcStr[1]]), "|", "", "{:#010x}".format(sail_reg_x1FD8_start[rsrcStr[2]]), "", "{:#010x}".format(sail_reg_x1FD8_start[rsrcStr[3]])))
            print ("%-6s %-6s %-4s %-18s %-1s %-6s %-17s %-1s %-4s %-10s %-4s %-10s %-1s %-4s %-10s %-4s %-10s" % ("", "", "", "", "|", "0x1FD8", WdspDIG._TRIG_SAILBOAT_LOCAL_DICT_[0x1FD8][0][2] + " STOP**", "|", "", "{:#010x}".format(sail_reg_x1FD8_stop[rsrcStr[0]]), "", "{:#010x}".format(sail_reg_x1FD8_stop[rsrcStr[1]]), "|", "", "{:#010x}".format(sail_reg_x1FD8_stop[rsrcStr[2]]), "", "{:#010x}".format(sail_reg_x1FD8_stop[rsrcStr[3]])))
            print ("* Only valid in PAx")
            print ("** Only valid in DMDx")
            print ()

        return True

    @staticmethod
    def _triggerForce(params):
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        completedResource = []
        reg = getRegister()
        for slot, seg in params.pins.units:
            startNeeded = False
            res = TesterBus.Resource()
            for islot, iseg, chan, pin in params.pins.pinContext:
                if islot==slot and iseg==seg:
                    #pin.dump()
                    rsrc = getResource(pin)
                    #print ("%s" %(rsrc.display()))
                    reg.setResource(rsrc)
                    armed = (reg.read(SAIL.DIG_CONTROL) & SAIL.DIG_CONTROL_CAPTURE_ARM) != 0
                    if armed:
                        startNeeded = True
                        res.logicOr(rsrc)
                        rsrcName = pin.resourceName[:-2]
                        if rsrcName not in completedResource:
                            print ("Issuing start trigger event for resource %s" % (rsrcName))
                            completedResource.append(rsrcName)
            if startNeeded:
                #print ("%s" %(res.display()))
                reg.setResource(res)
                # Issue the start trigger event
                reg.write(SAIL.DIG_CONTROL, SAIL.DIG_CONTROL_CAPTURE_START)
        return True

    @staticmethod
    def trigger(params):
        '''trigger -display | -force\n\n-display : For each slot in the execution context, display the trigger associated register information (address, register value, flag indicating register not at default value, register name).\n-force : issue a START TRIGGER event to each armed channel in the execution context.\n'''
        if params['display']:
            params['args'].remove("display")
            WdspDIG._triggerDisplay(params)
            return True
        if params['force']:
            WdspDIG._triggerForce(params)
            return True
        return False

    @staticmethod
    def _triggerlogDisplay(params):
        completedItems = []
        ch1StartBit = 0     # chan1 start from bit 0
        ch2StartBit = 13    # chan2 start from bit 13
        for slot, seg in  params.pins.units:
            _item = "Slot" + str(slot) + ".AD9689Seg" + str(seg)
            if _item not in completedItems:
                digConverterClock = WdspDIG._getConverterRate(slot)
                regHmc = WdspCommon._getDigHmc(slot)
                fpgaClkDiv = WdspDIG._getFpgaClkDiv(regHmc, seg)
                deltaTTickDuration  = float(fpgaClkDiv/digConverterClock)
                reg = getRegister()
                reg = WdspCommon._getSailboat(slot, seg)
                print ("WDSP TriggerLog Summary for Slot: %s Seg: %s" %(slot, seg))
                sailControlRead = reg.read(SAIL.SAIL_CONTROL)
                state = (sailControlRead & SAIL.SAIL_CONTROL_TRG_LOG_EN) >> SAIL.SAIL_CONTROL_TRG_LOG_EN_OFFSET
                stateStr = "Disabled"
                #print ("state = %s" %state)
                if (state == 1):
                    stateStr = "Enabled"
                mode  = (sailControlRead & SAIL.SAIL_CONTROL_TRG_LOG_NO_WRAP) >> SAIL.SAIL_CONTROL_TRG_LOG_NO_WRAP_OFFSET
                #print ("mode = %s" %mode)
                modeStr = "Enabled"
                if (mode == 1):
                    modeStr = "Disabled"
                count = reg.read(SAIL.DIG_TRG_LOG_CNT) & SAIL.DIG_TRG_LOG_CNT_VAL
                oldestEntry = 0
                entryCount = count
                if (count > 0):
                    if (count <= 1024):
                        oldestEntry = 1
                    else:
                        entryCount = 1024
                        oldestEntry = (count & 0x3FF) + 1
                    if params['verbose'] >= 1:
                        print ("Trigger Logging : %-8s    Wrap: %-8s    Entry Count : %-4s    Oldest Entry :  %-6s    DeltaT tick duration(sec) : %.3e" %(stateStr, modeStr, entryCount, oldestEntry, Decimal(deltaTTickDuration)))
                    else:
                        print ("Trigger Logging : %-8s    Wrap: %-8s    Entry Count : %-4s    Oldest Entry :  %-6s" %(stateStr, modeStr, entryCount, oldestEntry))
                else:
                    if params['verbose'] >= 1:
                        print ("Trigger Logging : %-8s    Wrap: %-8s    Entry Count : %-4s    Oldest Entry :     N/A    DeltaT tick duration(sec) : %.3e" %(stateStr, modeStr, entryCount, Decimal(deltaTTickDuration)))
                    else:
                        print ("Trigger Logging : %-8s    Wrap: %-8s    Entry Count : %-4s    Oldest Entry :     N/A" %(stateStr, modeStr, entryCount))
                print ()

                if params['verbose'] >= 1:
                    if count == 0:
                        print ("The trigger Log does not contain any Events")
                    else:
                        print ("                                                                     | JESD  |  Xseg  |   UTP   |             CPU             |           SyncBus           |  XSeg  |       Delayed     |            Power            |   Data  |")
                        print ("Address  Entry#  Event#      TimeStamp   DeltaT      DeltaTprev Flag | Valid | UTPRST |  Start  |   Stop  |   Arm   |  Start  |   Stop  |   Arm   |  Start  | Start  |   Arm   |  Start  |   E.T.  |   Win1  |   Done  |   Done  |")
                        print ("-------  ------  ----------  ----------  ----------  ---------- ---- | ----- | ------ | ------- | ------- | ------- | ------- | ------- | ------- | ------- | ------ | ------- | ------- | ------- | ------- | ------- | ------- |")
                        maxEntry = count
                        if (count > 1024):
                            maxEntry = 1024
                        entry = 1
                        addr = 0
                        oldestEntryTimeStamp = 0
                        deltaTprev = 0
                        deltaT = 0
                        prevTEventTimeStamp = 0
                        # Retrieve oldestEntry timestamp
                        oldestEntryAddrP = ((oldestEntry - 1) & 0x3FF) << 1
                        reg.write(SAIL.DIG_TRG_LOG_DAT_P, oldestEntryAddrP)
                        oldestEntryTimeStamp  = (reg.read(SAIL.DIG_TRG_LOG_DAT) & SAIL.DIG_TRG_LOG_DAT_VAL) >> SAIL.DIG_TRG_LOG_DAT_VAL_OFFSET
                        while entry <= maxEntry:
                            addrP = ((entry - 1) & 0x3FF) << 1
                            event = entry
                            if (count > 1024):
                                if 1 <= entry and entry <= (oldestEntry -1):
                                    event = 1024 * int(count / 1024) + entry
                                elif oldestEntry <= entry and entry <= 1024:
                                    event = 1024 * (int(count / 1024) - 1) + entry
                            reg.write(SAIL.DIG_TRG_LOG_DAT_P, addrP)
                            timeStamp  = (reg.read(SAIL.DIG_TRG_LOG_DAT) & SAIL.DIG_TRG_LOG_DAT_VAL) >> SAIL.DIG_TRG_LOG_DAT_VAL_OFFSET
                            flag = (reg.read(SAIL.DIG_TRG_LOG_DAT) & SAIL.DIG_TRG_LOG_DAT_VAL) >> SAIL.DIG_TRG_LOG_DAT_VAL_OFFSET
                            deltaTprev = 0
                            if (event != oldestEntry):
                                if (timeStamp < prevTEventTimeStamp): # timestamp wrap around
                                    deltaTprev =  (0xFFFFFFFF - prevTEventTimeStamp) + timeStamp
                                else:
                                    deltaTprev = timeStamp - prevTEventTimeStamp
                            prevTEventTimeStamp = timeStamp
                            if (timeStamp < oldestEntryTimeStamp): # timestamp wrap around
                                deltaT = (0xFFFFFFFF - oldestEntryTimeStamp) + timeStamp
                            else:
                                deltaT = timeStamp - oldestEntryTimeStamp
                            utpStart = ""
                            cpuStart = ""
                            cpuArm = ""
                            cpuStop = ""
                            syncBusStart = ""
                            syncBusArm = ""
                            syncBusStop = ""
                            delayedArm = ""
                            delayedStart = ""
                            flagStr = ""
                            pwrEnvTrg = ""
                            pwrEnvWin1 = ""
                            pwrEnvDone = ""
                            capEngDone = ""
                            jesdval = ""
                            xsegtr = ""
                            xsegur = ""
                            #print ("flag = %s" %hex(flag))
                            if ((flag & 0xE0000000) != 0) or ((flag & 0x1FFFFFFF) == 0):
                                flagStr = "<-->"
                            else:
                                if flag & (1 << ch1StartBit):
                                    utpStart = "1_UTP"
                                    if flag & (1 << ch2StartBit):
                                        utpStart += "_2"
                                elif flag & (1 << ch2StartBit):
                                    utpStart = "  UTP_2"
                                if flag & (1 << (ch1StartBit + 1)):
                                    cpuStop = "1_CSP"
                                    if flag & (1 << (ch2StartBit + 1)):
                                        cpuStop += "_2"
                                elif flag & (1 << (ch2StartBit + 1)):
                                    cpuStop = "CSP_2"
                                if flag & (1 << (ch1StartBit + 2)):
                                    cpuArm = "1_CAR"
                                    if flag & (1 << (ch2StartBit + 2)):
                                        cpuArm += "_2"
                                elif flag & (1 << (ch2StartBit + 2)):
                                    cpuArm = "CAR_2"
                                if flag & (1 << (ch1StartBit + 3)):
                                    cpuStart = "1_CST"
                                    if flag & (1 << (ch2StartBit + 3)):
                                        cpuStart += "_2"
                                elif flag & (1 << (ch2StartBit + 3)):
                                    cpuStart = "  CST_2"
                                if flag & (1 << (ch1StartBit + 4)):
                                    syncBusStop = "1_SSP"
                                    if flag & (1 << (ch2StartBit + 4)):
                                        syncBusStop += "_2"
                                elif flag & (1 << (ch2StartBit + 4)):
                                    syncBusStop = "SSP_2"
                                if flag & (1 << (ch1StartBit + 5)):
                                    syncBusArm = "1_SAR"
                                    if flag & (1 << (ch2StartBit + 5)):
                                        syncBusArm += "_2"
                                elif flag & (1 << (ch2StartBit + 5)):
                                    syncBusArm = "SAR_2"
                                if flag & (1 << (ch1StartBit + 6)):
                                    syncBusStart = "1_SST"
                                    if flag & (1 << (ch2StartBit + 6)):
                                        syncBusStart += "_2"
                                elif flag & (1 << (ch2StartBit + 6)):
                                    syncBusStart = "  SST_2"
                                if flag & (1 << (ch1StartBit + 7)):
                                    delayedStart = "1_DST"
                                    if flag & (1 << (ch2StartBit + 7)):
                                        delayedStart += "_2"
                                elif flag & (1 << (ch2StartBit + 7)):
                                    delayedStart = "  DST_2"
                                if flag & (1 << (ch1StartBit + 8)):
                                    delayedArm = "1_DAR"
                                    if flag & (1 << (ch2StartBit + 8)):
                                        delayedArm += "_2"
                                elif flag & (1 << (ch2StartBit + 8)):
                                    delayedArm = "  DAR_2"
                                if flag & (1 << (ch1StartBit + 9)):
                                    pwrEnvTrg = "1_PWR"
                                    if flag & (1 << (ch2StartBit + 9)):
                                        pwrEnvTrg += "_2"
                                elif flag & (1 << (ch2StartBit + 9)):
                                    pwrEnvTrg = "  PWR_2"
                                if flag & (1 << (ch1StartBit + 10)):
                                    pwrEnvWin1 = "1_PWN"
                                    if flag & (1 << (ch2StartBit + 10)):
                                        pwrEnvWin1 += "_2"
                                elif flag & (1 << (ch2StartBit + 10)):
                                    pwrEnvWin1 = "  PWN_2"
                                if flag & (1 << (ch1StartBit + 11)):
                                    capEngDone = "1_CED"
                                    if flag & (1 << (ch2StartBit + 11)):
                                        capEngDone += "_2"
                                elif flag & (1 << (ch2StartBit + 11)):
                                    capEngDone = "  CED_2"
                                if flag & (1 << (ch1StartBit + 12)):
                                    pwrEnvDone = "1_PED"
                                    if flag & (1 << (ch2StartBit + 12)):
                                        pwrEnvDone += "_2"
                                elif flag & (1 << (ch2StartBit + 12)):
                                    pwrEnvDone = "  PED_2"
                                if flag & (1 << 26):
                                    jesdval = "JDVAL"
                                if flag & (1 << 27):
                                    xsegtr = "XSEGTR"
                                if flag & (1 << 28):
                                    xsegur = "XSEGUR"
                            if (deltaTprev == 0):
                                print ("%-7s  %-6s  %-10s  %-10s  %-10s  %-10s %4s | %-5s | %-6s | %-7s | %-7s | %-7s | %-7s | %-7s | %-7s | %-7s | %-6s | %-7s | %-7s | %-7s | %-7s | %-7s | %-7s |" %(addr, entry, event, hex(timeStamp), hex(deltaT), "N/A", flagStr, jesdval, xsegur, utpStart, cpuStop, cpuArm, cpuStart, syncBusStop, syncBusArm, syncBusStart, xsegtr, delayedArm, delayedStart, pwrEnvTrg, pwrEnvWin1, pwrEnvDone, capEngDone))
                            else:
                                print ("%-7s  %-6s  %-10s  %-10s  %-10s  %-10s %4s | %-5s | %-6s | %-7s | %-7s | %-7s | %-7s | %-7s | %-7s | %-7s | %-6s | %-7s | %-7s | %-7s | %-7s | %-7s | %-7s |" %(addr, entry, event, hex(timeStamp), hex(deltaT), hex(deltaTprev), flagStr, jesdval, xsegur, utpStart, cpuStop, cpuArm, cpuStart, syncBusStop, syncBusArm, syncBusStart, xsegtr, delayedArm, delayedStart, pwrEnvTrg, pwrEnvWin1, pwrEnvDone, capEngDone))
                            entry = entry + 1
                            addr = addr + 2
                completedItems.append(_item)
        return True

    @staticmethod
    def _triggerlogClear(params):
        completedItems = []
        for slot, seg in  params.pins.units:
            _item = "Slot" + str(slot) + ".AD9689Seg" + str(seg)
            if _item not in completedItems:
                reg = getRegister()
                reg = WdspCommon._getSailboat(slot, seg)
                reg.write(SAIL.SAIL_CONTROL, SAIL.SAIL_CONTROL_TRG_LOG_RST)
                print ("Clear trigger log for slot %s seg %s" % (slot, int(seg)))

                completedItems.append(_item)
        return True

    @staticmethod
    def _triggerlogDisable(params):
        completedItems = []
        for slot, seg in  params.pins.units:
            _item = "Slot" + str(slot) + ".AD9689Seg" + str(seg)
            if _item not in completedItems:
                reg = getRegister()
                reg = WdspCommon._getSailboat(slot, seg)
                reg.write(SAIL.SAIL_CONTROL, SAIL.SAIL_CONTROL_TRG_LOG_EN_WE)
                print ("Disable trigger log for slot %s seg %s" % (slot, int(seg)))
                completedItems.append(_item)
        return True

    @staticmethod
    def _triggerlogEnable(params):
        mode = params['mode']
        wrapMode = SAIL.SAIL_CONTROL_TRG_LOG_NO_WRAP_WE
        if mode == 'nowrap':
            wrapMode = wrapMode | SAIL.SAIL_CONTROL_TRG_LOG_NO_WRAP

        #print ("wrapMode = %s" %hex(wrapMode))
        writeVal = SAIL.SAIL_CONTROL_TRG_LOG_EN_WE | SAIL.SAIL_CONTROL_TRG_LOG_EN | wrapMode
        #print ("writeVal = %s" %hex(writeVal))
        completedItems = []
        for slot, seg in  params.pins.units:
            _item = "Slot" + str(slot) + ".AD9689Seg" + str(seg)
            if _item not in completedItems:
                reg = getRegister()
                reg = WdspCommon._getSailboat(slot, seg)
                reg.write(SAIL.SAIL_CONTROL, writeVal)
                #print ("readback = %s" %hex(reg.read(SAIL.SAIL_CONTROL)))
                print ("Enable trigger log for slot %s seg %s" % (slot, int(seg)))
                completedItems.append(_item)
        return True

    @staticmethod
    def triggerlog(params):
        '''triggerlog [-clear] | [-disable | (-enable [-mode=wrap|nowrap])] | [-display]\n\nProvides access to clear, disable, enable or display the trigger log information.\n\n-clear will reset the trigger log counters (Sync, CPU, Log).\n\n-disable will disable the logging of trigger events in the trigger log memory.\n\n-enable will enable the logging of trigger events in the trigger log memory.\nIf -enable is specified and -mode is not specified, wrap is the default.\n\n-display will display the status (and when -v is used contents) of the trigger log memory.\n'''
        enable = params['enable']
        if params['display']:
            params['args'].remove("display")
            WdspDIG._triggerlogDisplay(params)
        elif params['clear']:
            WdspDIG._triggerlogClear(params)
        elif enable in (True, False):
            if (enable is True):
                WdspDIG._triggerlogEnable(params)
            else:
                WdspDIG._triggerlogDisable(params)
        return True


    @staticmethod
    def _clearPatGenMem(params, start, samples):
        data = [0] * samples
        reg = getRegister()
        for slot, seg in params.pins.units:
            res = TesterBus.Resource()
            for islot, iseg, chan, pin in  params.pins.pinContext:
                if islot==slot and iseg==seg:
                    res.logicOr(getResource(pin))
            reg.setResource(res)
            reg.write(SAIL.SAIL_PATGEN_P, start & 0x1FFF)
            reg.dmaWrite(SAIL.SAIL_PATGEN, data)
            print ("Clear patgen memory starting from %s with %s samples for slot %d seg %d resources %s" % (start, samples, slot, int(seg), res.display()))
        return True

    @staticmethod
    def _fillPatGenMem(params, start, samples, data):
        valsToWrite = [data & 0xFFFF] * samples
        print ("start = %s samples = %s" %(start, samples))
        reg = getRegister()
        for slot, seg in params.pins.units:
            res = TesterBus.Resource()
            for islot, iseg, chan, pin in  params.pins.pinContext:
                if islot==slot and iseg==seg:
                    res.logicOr(getResource(pin))
            reg.setResource(res)
            reg.write(SAIL.SAIL_PATGEN_P, start & 0x1FFF)
            reg.dmaWrite(SAIL.SAIL_PATGEN, valsToWrite)
            print ("Fill patgen memory starting from %s with %s samples for slot %d seg %d resources %s" % (start, samples, slot, int(seg), res.display()))
        return True


    @staticmethod
    def _writePatGenMem(params, filename, start, data):
        valsToWrite = []
        for value in data:
            valsToWrite.append(int(value) & 0xFFFF)
        reg = getRegister()
        for slot, seg in params.pins.units:
            startTime = timeit.default_timer()

            res = TesterBus.Resource()
            for islot, iseg, chan, pin in  params.pins.pinContext:
                if islot==slot and iseg==seg:
                    res.logicOr(getResource(pin))
            reg.setResource(res)
            reg.write(SAIL.SAIL_PATGEN_P, start & 0x1FFF)
            reg.dmaWrite(SAIL.SAIL_PATGEN, valsToWrite)
            endTime = timeit.default_timer()
            print ("Write data (via DMA) total time is: %.3E seconds" % (Decimal(endTime - startTime)))
            print ("Loaded from file %s to slot %d seg %d resources %s" % (filename, slot, int(seg), res.display()))
        return True


    @staticmethod
    def load_patgenmem(params):
        '''load_patgenmem [-start=memoryAddress] [-samples=numSamples] (-clear | -fill=hexVal | -filename=name.csv)\n\nLoads the specified digitizer\'s FPGA PATGEN memory with values from the specified source\nstarting at memory address and filling in the specified number of samples.\nThe starting memory address and numSamples may be specified in hex or decimal.\nIf -start is not specified, the default start memory address is 0.\nIf -samples is not specified, the default number of samples is the min of 8192 or the number of samples in the .csv file specifed via the -filename option.\n\n-clear means to set the associated memory contents to 0.\n-fill means to set the associated memory contents to the user specified 16 bit hex value.\n'''
        start = params['start']
        samples = params['samples']
        clear = params['clear']
        fill = params['fill']
        filename = params['filename']
        if start is None:
            start = 0
        if (samples is None):
            samples = WdspDIG._MAX_PATGEN_;
        elif samples is not None:
            if samples < 1:
                print ("****Error****: number of samples %s is less than 1" % (samples))
                return False
            elif samples > WdspDIG._MAX_PATGEN_:
                print ("****Error****: number of samples %s is greater than the maximum memory size %s" % (samples, WdspDIG._MAX_PATGEN_))
                return False
        if start < 0:
            print ("****Error****: starting sample offset %s is less than 0" % (start))
            return False
        elif start >= WdspDIG._MAX_PATGEN_:
            print ("****Error****: starting sample offset %s must be less than the maximum memory size %s" % (start, WdspDIG._MAX_PATGEN_))
            return False
        elif (samples is not None and ((start + samples) > WdspDIG._MAX_PATGEN_)):
            print ("****Error****: starting sample offset %s + number of samples %s is larger than the maximum memory size %s" % (start, samples, WdspDIG._MAX_PATGEN_))
            return False

        if clear is True:
            return WdspDIG._clearPatGenMem(params, start, samples)
        elif fill is not None:
            return WdspDIG._fillPatGenMem(params, start, samples, fill)
        elif filename is not None and os.path.isfile(filename):
            data = WdspDIG._loadFile(filename, start, samples)
            dataLen = len(data)
            if dataLen == 0:
                print ("Unable to load data. Check file %s" % (filename))
                return False
            else:
                WdspDIG._writePatGenMem(params, filename, start, data)
            #else:
            #    print("****Error****: name of file to load data from must be specified with -filename=name_of_file")
            #    return False
        return True

    @staticmethod
    def dump_patgenmem(params):
        '''dump_patgenmem [-start=memoryAddress] [-samples=numSamples] [-columns=numColumns] [-format=(hex|dec|general)] [-filename=name|name.csv]\n\nWrites the values from the specified digitizer\'s Sailboat FPGA PATGEN memory to the console or filename specified.\nWill start at memory address and dump the number of samples specified.\nThe memoryAddress and numSamples may be specified in hex or decimal.\nIf -start is not specified, the default start memory address is 0.\nIf -samples is not specified, the default number of samples is 8192.\n\nIf -filename is not specified, the output will be to the console.\nIf -filename is specified and the file type is csv (as indicated by the extension on the passed-in filename)\nthe number of columns in the output file will be specified by the columns option.\n\nThe context of the command execution, based on filtering via the options -pins, -sites, -slots and -segs,\nyields a list of targets sorted first by slot, then within the slot by channel.\n\nIf -filename is specified and the name suffix is .csv, it will only dump the first entry\nin the list of targets.\n\nIf -filename is not specified or is specified and the name suffix is not .csv,\nit will dump all entries in the list of targets.\n\n-format=hex dumps the raw contents of the memory (this is the default format)\n-format=general dumps the contents interpreted as a voltage reading (floating point)\n-format=dec dumps the values interpreted as decimal values\n\nIf -columns is not specified, the default is 8.\n'''
        start = params['start']
        samples = params['samples']
        columns = params['columns']
        format = params['format']
        filename = params['filename']
        if not (format == constants.DEFAULT or format == 'hex' or format == 'dec' or format == 'general' ):
            print ("****Error****: invalid -format option.  Valid format options are hex, dec, and general")
            return
        if columns is None:
            columns = 8
        if columns < 1:
            print ("****Error****: number of columns %s is less than 1" % (columns))
            return False
        if samples is None:
            samples = WdspDIG._MAX_PATGEN_
        elif samples < 1:
            print ("****Error****: number of samples %s is less than 1" % (samples))
            return False
        elif samples > WdspDIG._MAX_PATGEN_:
            print ("****Error****: number of samples %s is greater than the maximum memory size %s" % (samples, WdspDIG._MAX_PATGEN_))
            return False
        if start is None:
            start = 0
        elif start < 0:
            print ("****Error****: starting sample offset %s is less than 0" % (start))
            return False
        elif start >= WdspDIG._MAX_PATGEN_:
            print ("****Error****: starting sample offset %s must be less than the maximum memory size %s" % (start, WdspDIG._MAX_PATGEN_))
            return False
        if (start + samples) > WdspDIG._MAX_PATGEN_:
            print ("****Error****: starting sample offset %s + number of samples %s is larger than the maximum memory size %s" % (start, samples, WdspDIG._MAX_PATGEN_))
            return False
        if format == constants.DEFAULT:
            format = constants.HEX

        return WdspDIG._dumpPatGenMem(params, start, samples, columns, format, filename)

    @staticmethod
    def _getPatGenData(reg, start, samples, format, twos_complement = True):
        reg.write(SAIL.SAIL_PATGEN_P, SAIL.SAIL_PATGEN_P & start)
        newData = []
        data = reg.dmaRead(SAIL.SAIL_PATGEN, samples)
        for x in range(samples):
            raw_data = data[x] & 0xFFFF
            if twos_complement is True:
                raw_data = common.untwos_complement(raw_data, 15)
            if format == constants.GENERAL:
                raw_data = Decimal(raw_data)
            newData.append(raw_data)
        return newData


    @staticmethod
    def _dumpPatGenMem(params, start, samples, columns, format, name):
        export = True
        saveFirstChanOnly = False
        if name is None:
            export = False
        else:
            if len(name) >= 5 and (name[-4:] == ".csv"):
                saveFirstChanOnly = True

        if format in (constants.DEC, constants.GENERAL):
            twos_complement = True
        else:
            twos_complement = False
        pins = params.pins
        prevSlot = -1
        mode = 'w'
        completedResource = []
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in completedResource:
                if prevSlot != -1 and saveFirstChanOnly is True:
                    print ("Warning: only one chan was saved to file %s" % (name))
                    return
                reg = getRegister()
                reg.setResource(getResource(pin))
                startTime = timeit.default_timer()
                data = []
                data = WdspDIG._getPatGenData(reg, start, samples, format, twos_complement)
                endTime = timeit.default_timer()
                print ("Read data (via DMA) total time is: %.3E seconds" % (Decimal(endTime - startTime)))
                if export is True:
                    units ='Volts'
                    retVal, reason = dumpers.exportData(data, name, units, columns, format, lsb=SAIL.DIG_MEMDAT_VAL_LSB)

                if export is False or (retVal is False and reason == dumpers.UNKNOWN_FORMAT):
                    capture = 'real'
                    retVal = dumpers.dumpData(data, capture, format, columns, start, samples, lsb=SAIL.DIG_MEMDAT_VAL_LSB, filename=name, samplesPerAddr=1, slot=slot, seg=seg, mode=mode, chan=chan)
                    if retVal is False:
                        return retVal
                    export = False
                    saveFirstChanOnly = False
                prevSlot = slot
                mode = 'a+'
                if (retVal) and (name is not None):
                    print ("Saved from slot %s seg %s chan %s to file: %s" % (slot, int(seg), chan, name))
                elif params['verbose'] >= 1:
                    print ("Dumped memory from slot %s seg %s chan %s to console" % (slot, int(seg), chan))
                completedResource.append(rsrcName)
        return retVal

    _EXCLUDED_FUNCTIONS_ = ('dig', 'help', 'dispatch')

    _MAPPED_FUNCS_ = { 'setDDC_ncoFreq' : 'nco'
                      ,'setDDC_TestModeInput' : 'testnumber'
                      ,'setDDC_chans': 'ddcchans'
                      ,'setDDC_mode': 'ddcmode'
                      ,'ddcdec': 'decddc'
                      ,'gain': 'gaindB'
                     }

    _REVERSE_MAPPED_FUNCS_ = {v : k for k,v in _MAPPED_FUNCS_.items()}

    @staticmethod
    def _listCommands(verbose = 0):
        for func in WdspDIG.__dict__:
            seperator = ':  '
            if func[0] == '_' or func in WdspDIG._EXCLUDED_FUNCTIONS_:
                continue
            mappedname = WdspDIG._MAPPED_FUNCS_.get(func)
            if mappedname is None:
                mappedname = func
            outstr = mappedname
            if verbose > 0:
                docStr = WdspDIG.__dict__[func].__func__.__doc__
                if docStr is not None:
                    if verbose > 2:
                        docStrs = docStr.split('\n')
                        spacer = ' ' * (len(mappedname) + len(seperator))
                        outstr += seperator + docStrs[0] + '\n'
                        for i in range(1,len(docStrs)):
                            outstr += spacer + docStrs[i] + '\n'
                    elif verbose > 1:
                        outstr += seperator + docStr.split('\n')[0]
                else:
                    outstr += seperator + 'document'
            print ("%s" % (outstr))

    @staticmethod
    def help(params):
        print ("%s" %(WdspDIG.dig.__doc__))
        verbose = params['verbose']
        if verbose is None:
            verbose = 0
        if verbose > 0:
            WdspDIG._listCommands(verbose)
        return True

    @staticmethod
    def dispatch(params):
        params['args'].remove("dig")
        for opt in params['options']:
            params['args'].append(opt)
            if '--display' in opt:
                params['args'].append("display")
        printHelp = True
        for funcName in params['args']:
            if funcName[0] == '_' or funcName[0] == '-':
                continue
            if 'help' in params['args'] and 'help' != funcName:
                if funcName in WdspDIG.__dict__:
                    print ("%s" %(WdspDIG.__dict__[funcName].__func__.__doc__))
                    return False
            try:
                intval = int(funcName, 0)
                continue
            except:
                pass
            if funcName in WdspDIG.__dict__:
                result = WdspDIG.__dict__[funcName].__func__(params)
                if result is False:
                    printHelp = True
                    print ("%s" %(WdspDIG.__dict__[funcName].__func__.__doc__))
                    break
                else:
                    printHelp = False
                if funcName in {"help"}:
                    return
            else:
                print ("skipping unknown dig command: %s" % (funcName))
        if printHelp is True:
            WdspDIG.help(params)

################################################################################
#
registry['commands']['dig'] = WdspDIG.dispatch, "Controls for digitizers"
registry['help']['commands']['dig'] = WdspDIG.dig.__doc__
