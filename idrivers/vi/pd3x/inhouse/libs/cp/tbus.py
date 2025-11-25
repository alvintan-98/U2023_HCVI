#!/usr/bin/python3
################################################################################
#
import os, sys, re
from  ..generic.utils import rdict

try:
    sys.path.append(os.getenv("LATEST_BUILD") + "/python")
 
    import CAP
    from InstrGeneric import TesterBus
except:
    sys.path.remove(os.getenv("LATEST_BUILD") + "/python")
    syspath = os.path.dirname(os.path.realpath(__file__))
    sys.path.append(syspath + "/stubs")
    try:
        from InstrGeneric import TesterBus
    except ImportError:
        print("Can't import InstrGeneric,TesterBus. Program exits.", end=' ')
        sys.exit()

try:
    sys.path.append(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    import PHX_PD3x
   
except:
    sys.path.remove(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    syspath = os.path.dirname(os.path.realpath(__file__))
    sys.path.append(syspath + "/stubs")
    try:
        import  PHX_PD3x

    except ImportError:
        print("Can't import PHX_PD3x. Program exits.", end=' ')
        sys.exit()

CPIN=PHX_PD3x.SEG0.CPIN
SEG =PHX_PD3x.SEG1.PD3

from ..generic.registry import registry
from .pins import Pin, Pins, PinGroup

################################################################################
#
def isSim():
    return TesterBus.isSimMode()

################################################################################

pinDefs320=[
    
# Pin definitions are given only for the proto board (32 chans) at this time.
#  group name(s)       name    resource  seg ch   bus

   (['', 'p', 's1',],  "p1",   "VI_1",   1,  0,   None),
   (['', 'p', 's1',],  "p2",   "VI_2",   1,  1,   None),
   (['', 'p', 's1',],  "p3",   "VI_3",   1,  2,   None),
   (['', 'p', 's1',],  "p4",   "VI_4",   1,  3,   None),
   (['', 'p', 's1',],  "p5",   "VI_5",   1,  4,   None),
   (['', 'p', 's1',],  "p6",   "VI_6",   1,  5,   None),
   (['', 'p', 's1',],  "p7",   "VI_7",   1,  6,   None),
   (['', 'p', 's1',],  "p8",   "VI_8",   1,  7,   None),
   (['', 'p', 's1',],  "p9",   "VI_9",   1,  8,   None),
   (['', 'p', 's1',],  "p10",  "VI_10",  1,  9,   None),
   (['', 'p', 's1',],  "p11",  "VI_11",  1,  10,  None),
   (['', 'p', 's1',],  "p12",  "VI_12",  1,  11,  None),
   (['', 'p', 's1',],  "p13",  "VI_13",  1,  12,  None),
   (['', 'p', 's1',],  "p14",  "VI_14",  1,  13,  None),
   (['', 'p', 's1',],  "p15",  "VI_15",  1,  14,  None),

   (['', 'p', 's1',],  "p16",  "VI_16",  1,  15,  None),
   (['', 'p', 's1',],  "p17",  "VI_17",  1,  16,  None),
   (['', 'p', 's1',],  "p18",  "VI_18",  1,  17,  None),
   (['', 'p', 's1',],  "p19",  "VI_19",  1,  18,  None),
   (['', 'p', 's1',],  "p20",  "VI_20",  1,  19,  None),
   (['', 'p', 's1',],  "p21",  "VI_21",  1,  20,  None),
   (['', 'p', 's1',],  "p22",  "VI_22",  1,  21,  None),
   (['', 'p', 's1',],  "p23",  "VI_23",  1,  22,  None),
   (['', 'p', 's1',],  "p24",  "VI_24",  1,  23,  None),
   (['', 'p', 's1',],  "p25",  "VI_25",  1,  24,  None),
   (['', 'p', 's1',],  "p26",  "VI_26",  1,  25,  None),
   (['', 'p', 's1',],  "p27",  "VI_27",  1,  26,  None),
   (['', 'p', 's1',],  "p28",  "VI_28",  1,  27,  None),
   (['', 'p', 's1',],  "p29",  "VI_29",  1,  28,  None),
   (['', 'p', 's1',],  "p30",  "VI_30",  1,  29,  None),
   (['', 'p', 's1',],  "p31",  "VI_31",  1,  30,  None),
   (['', 'p', 's1',],  "p32",  "VI_32",  1,  31,  None),

   (['', 'p', 's1',],  "p33",  "VI_33",  1,  32,  None),
   (['', 'p', 's1',],  "p34",  "VI_34",  1,  33,  None),
   (['', 'p', 's1',],  "p35",  "VI_35",  1,  34,  None),
   (['', 'p', 's1',],  "p36",  "VI_36",  1,  35,  None),
   (['', 'p', 's1',],  "p37",  "VI_37",  1,  36,  None),
   (['', 'p', 's1',],  "p38",  "VI_38",  1,  37,  None),
   (['', 'p', 's1',],  "p39",  "VI_39",  1,  38,  None),
   (['', 'p', 's1',],  "p40",  "VI_40",  1,  39,  None),
   (['', 'p', 's1',],  "p41",  "VI_41",  1,  40,  None),
   (['', 'p', 's1',],  "p42",  "VI_42",  1,  41,  None),
   (['', 'p', 's1',],  "p43",  "VI_43",  1,  42,  None),
   (['', 'p', 's1',],  "p44",  "VI_44",  1,  43,  None),
   (['', 'p', 's1',],  "p45",  "VI_45",  1,  44,  None),
   (['', 'p', 's1',],  "p46",  "VI_46",  1,  45,  None),
   (['', 'p', 's1',],  "p47",  "VI_47",  1,  46,  None),
   (['', 'p', 's1',],  "p48",  "VI_48",  1,  47,  None),

   (['', 'p', 's1',],  "p49",  "VI_49",  1,  48,  None),
   (['', 'p', 's1',],  "p50",  "VI_50",  1,  49,  None),
   (['', 'p', 's1',],  "p51",  "VI_51",  1,  50,  None),
   (['', 'p', 's1',],  "p52",  "VI_52",  1,  51,  None),
   (['', 'p', 's1',],  "p53",  "VI_53",  1,  52,  None),
   (['', 'p', 's1',],  "p54",  "VI_54",  1,  53,  None),
   (['', 'p', 's1',],  "p55",  "VI_55",  1,  54,  None),
   (['', 'p', 's1',],  "p56",  "VI_56",  1,  55,  None),
   (['', 'p', 's1',],  "p57",  "VI_57",  1,  56,  None),
   (['', 'p', 's1',],  "p58",  "VI_58",  1,  57,  None),
   (['', 'p', 's1',],  "p59",  "VI_59",  1,  58,  None),
   (['', 'p', 's1',],  "p60",  "VI_60",  1,  59,  None),
   (['', 'p', 's1',],  "p61",  "VI_61",  1,  60,  None),
   (['', 'p', 's1',],  "p62",  "VI_62",  1,  61,  None),
   (['', 'p', 's1',],  "p63",  "VI_63",  1,  62,  None),
   (['', 'p', 's1',],  "p64",  "VI_64",  1,  63,  None),

   (['', 'p', 's1',],  "p65",  "VI_65",  1,  64,  None),
   (['', 'p', 's1',],  "p66",  "VI_66",  1,  65,  None),
   (['', 'p', 's1',],  "p67",  "VI_67",  1,  66,  None),
   (['', 'p', 's1',],  "p68",  "VI_68",  1,  67,  None),
   (['', 'p', 's1',],  "p69",  "VI_69",  1,  68,  None),
   (['', 'p', 's1',],  "p70",  "VI_70",  1,  69,  None),
   (['', 'p', 's1',],  "p71",  "VI_71",  1,  70,  None),
   (['', 'p', 's1',],  "p72",  "VI_72",  1,  71,  None),
   (['', 'p', 's1',],  "p73",  "VI_73",  1,  72,  None),
   (['', 'p', 's1',],  "p74",  "VI_74",  1,  73,  None),
   (['', 'p', 's1',],  "p75",  "VI_75",  1,  74,  None),
   (['', 'p', 's1',],  "p76",  "VI_76",  1,  75,  None),
   (['', 'p', 's1',],  "p77",  "VI_77",  1,  76,  None),
   (['', 'p', 's1',],  "p78",  "VI_78",  1,  77,  None),
   (['', 'p', 's1',],  "p79",  "VI_79",  1,  78,  None),
   (['', 'p', 's1',],  "p80",  "VI_80",  1,  79,  None),

   (['', 'p', 's2',],  "p81" , "VI_81",  2,  0,   None), 
   (['', 'p', 's2',],  "p82" , "VI_82",  2,  1,   None),
   (['', 'p', 's2',],  "p83" , "VI_83",  2,  2,   None),
   (['', 'p', 's2',],  "p84" , "VI_84",  2,  3,   None),
   (['', 'p', 's2',],  "p85" , "VI_85",  2,  4,   None), 
   (['', 'p', 's2',],  "p86" , "VI_86",  2,  5,   None),
   (['', 'p', 's2',],  "p87" , "VI_87",  2,  6,   None),
   (['', 'p', 's2',],  "p88" , "VI_88",  2,  7,   None),
   (['', 'p', 's2',],  "p89" , "VI_89",  2,  8,   None), 
   (['', 'p', 's2',],  "p90" , "VI_90",  2,  9,   None),
   (['', 'p', 's2',],  "p91" , "VI_91",  2,  10,  None),
   (['', 'p', 's2',],  "p92" , "VI_92",  2,  11,  None),
   (['', 'p', 's2',],  "p93" , "VI_93",  2,  12,  None), 
   (['', 'p', 's2',],  "p94" , "VI_94",  2,  13,  None),
   (['', 'p', 's2',],  "p95" , "VI_95",  2,  14,  None),
   (['', 'p', 's2',],  "p96" , "VI_96",  2,  15,  None),

   (['', 'p', 's2',],  "p97" , "VI_97",  2,  16,  None), 
   (['', 'p', 's2',],  "p98" , "VI_98",  2,  17,  None),
   (['', 'p', 's2',],  "p99" , "VI_99",  2,  18,  None),
   (['', 'p', 's2',],  "p100", "VI_100", 2,  19,  None),
   (['', 'p', 's2',],  "p101", "VI_101", 2,  20,  None), 
   (['', 'p', 's2',],  "p102", "VI_102", 2,  21,  None),
   (['', 'p', 's2',],  "p103", "VI_103", 2,  22,  None),
   (['', 'p', 's2',],  "p104", "VI_104", 2,  23,  None),
   (['', 'p', 's2',],  "p105", "VI_105", 2,  24,  None), 
   (['', 'p', 's2',],  "p106", "VI_106", 2,  25,  None),
   (['', 'p', 's2',],  "p107", "VI_107", 2,  26,  None),
   (['', 'p', 's2',],  "p108", "VI_108", 2,  27,  None),
   (['', 'p', 's2',],  "p109", "VI_109", 2,  28,  None), 
   (['', 'p', 's2',],  "p110", "VI_110", 2,  29,  None),
   (['', 'p', 's2',],  "p111", "VI_111", 2,  30,  None),
   (['', 'p', 's2',],  "p112", "VI_112", 2,  31,  None),

   (['', 'p', 's2',],  "p113", "VI_113", 2,  32,  None), 
   (['', 'p', 's2',],  "p114", "VI_114", 2,  33,  None),
   (['', 'p', 's2',],  "p115", "VI_115", 2,  34,  None),
   (['', 'p', 's2',],  "p116", "VI_116", 2,  35,  None),
   (['', 'p', 's2',],  "p117", "VI_117", 2,  36,  None), 
   (['', 'p', 's2',],  "p118", "VI_118", 2,  37,  None),
   (['', 'p', 's2',],  "p119", "VI_119", 2,  38,  None),
   (['', 'p', 's2',],  "p120", "VI_120", 2,  39,  None),
   (['', 'p', 's2',],  "p121", "VI_121", 2,  40,  None), 
   (['', 'p', 's2',],  "p122", "VI_122", 2,  41,  None),
   (['', 'p', 's2',],  "p123", "VI_123", 2,  42,  None),
   (['', 'p', 's2',],  "p124", "VI_124", 2,  43,  None),
   (['', 'p', 's2',],  "p125", "VI_125", 2,  44,  None), 
   (['', 'p', 's2',],  "p126", "VI_126", 2,  45,  None),
   (['', 'p', 's2',],  "p127", "VI_127", 2,  46,  None),
   (['', 'p', 's2',],  "p128", "VI_128", 2,  47,  None),

   (['', 'p', 's2',],  "p129", "VI_129", 2,  48,  None), 
   (['', 'p', 's2',],  "p130", "VI_130", 2,  49,  None),
   (['', 'p', 's2',],  "p131", "VI_131", 2,  50,  None),
   (['', 'p', 's2',],  "p132", "VI_132", 2,  51,  None),
   (['', 'p', 's2',],  "p133", "VI_133", 2,  52,  None), 
   (['', 'p', 's2',],  "p134", "VI_134", 2,  53,  None),
   (['', 'p', 's2',],  "p135", "VI_135", 2,  54,  None),
   (['', 'p', 's2',],  "p136", "VI_136", 2,  55,  None),
   (['', 'p', 's2',],  "p137", "VI_137", 2,  56,  None), 
   (['', 'p', 's2',],  "p138", "VI_138", 2,  57,  None),
   (['', 'p', 's2',],  "p139", "VI_139", 2,  58,  None),
   (['', 'p', 's2',],  "p140", "VI_140", 2,  59,  None),
   (['', 'p', 's2',],  "p141", "VI_141", 2,  60,  None), 
   (['', 'p', 's2',],  "p142", "VI_142", 2,  61,  None),
   (['', 'p', 's2',],  "p143", "VI_143", 2,  62,  None),
   (['', 'p', 's2',],  "p144", "VI_144", 2,  63,  None),

   (['', 'p', 's2',],  "p145", "VI_145", 2,  64,  None), 
   (['', 'p', 's2',],  "p146", "VI_146", 2,  65,  None),
   (['', 'p', 's2',],  "p147", "VI_147", 2,  66,  None),
   (['', 'p', 's2',],  "p148", "VI_148", 2,  67,  None),
   (['', 'p', 's2',],  "p149", "VI_149", 2,  68,  None), 
   (['', 'p', 's2',],  "p150", "VI_150", 2,  69,  None),
   (['', 'p', 's2',],  "p151", "VI_151", 2,  70,  None),
   (['', 'p', 's2',],  "p152", "VI_152", 2,  71,  None),
   (['', 'p', 's2',],  "p153", "VI_153", 2,  72,  None), 
   (['', 'p', 's2',],  "p154", "VI_154", 2,  73,  None),
   (['', 'p', 's2',],  "p155", "VI_155", 2,  74,  None),
   (['', 'p', 's2',],  "p156", "VI_156", 2,  75,  None),
   (['', 'p', 's2',],  "p157", "VI_157", 2,  76,  None), 
   (['', 'p', 's2',],  "p158", "VI_158", 2,  77,  None),
   (['', 'p', 's2',],  "p159", "VI_159", 2,  78,  None),
   (['', 'p', 's2',],  "p160", "VI_160", 2,  79,  None),

   (['', 'p', 's3',],  "p161", "VI_161", 3,  0,   None), 
   (['', 'p', 's3',],  "p162", "VI_162", 3,  1,   None),
   (['', 'p', 's3',],  "p163", "VI_163", 3,  2,   None),
   (['', 'p', 's3',],  "p164", "VI_164", 3,  3,   None),
   (['', 'p', 's3',],  "p165", "VI_165", 3,  4,   None), 
   (['', 'p', 's3',],  "p166", "VI_166", 3,  5,   None),
   (['', 'p', 's3',],  "p167", "VI_167", 3,  6,   None),
   (['', 'p', 's3',],  "p168", "VI_168", 3,  7,   None),
   (['', 'p', 's3',],  "p169", "VI_169", 3,  8,   None), 
   (['', 'p', 's3',],  "p170", "VI_170", 3,  9,   None),
   (['', 'p', 's3',],  "p171", "VI_171", 3,  10,  None),
   (['', 'p', 's3',],  "p172", "VI_172", 3,  11,  None),
   (['', 'p', 's3',],  "p173", "VI_173", 3,  12,  None), 
   (['', 'p', 's3',],  "p174", "VI_174", 3,  13,  None),
   (['', 'p', 's3',],  "p175", "VI_175", 3,  14,  None),
   (['', 'p', 's3',],  "p176", "VI_176", 3,  15,  None),

   (['', 'p', 's3',],  "p177", "VI_177", 3,  16,  None), 
   (['', 'p', 's3',],  "p178", "VI_178", 3,  17,  None),
   (['', 'p', 's3',],  "p179", "VI_179", 3,  18,  None),
   (['', 'p', 's3',],  "p180", "VI_180", 3,  19,  None),
   (['', 'p', 's3',],  "p181", "VI_181", 3,  20,  None), 
   (['', 'p', 's3',],  "p182", "VI_182", 3,  21,  None),
   (['', 'p', 's3',],  "p183", "VI_183", 3,  22,  None),
   (['', 'p', 's3',],  "p184", "VI_184", 3,  23,  None),
   (['', 'p', 's3',],  "p185", "VI_185", 3,  24,  None), 
   (['', 'p', 's3',],  "p186", "VI_186", 3,  25,  None),
   (['', 'p', 's3',],  "p187", "VI_187", 3,  26,  None),
   (['', 'p', 's3',],  "p188", "VI_188", 3,  27,  None),
   (['', 'p', 's3',],  "p189", "VI_189", 3,  28,  None), 
   (['', 'p', 's3',],  "p190", "VI_190", 3,  29,  None),
   (['', 'p', 's3',],  "p191", "VI_191", 3,  30,  None),
   (['', 'p', 's3',],  "p192", "VI_192", 3,  31,  None),

   (['', 'p', 's3',],  "p193", "VI_193", 3,  32,  None), 
   (['', 'p', 's3',],  "p194", "VI_194", 3,  33,  None),
   (['', 'p', 's3',],  "p195", "VI_195", 3,  34,  None),
   (['', 'p', 's3',],  "p196", "VI_196", 3,  35,  None),
   (['', 'p', 's3',],  "p197", "VI_197", 3,  36,  None), 
   (['', 'p', 's3',],  "p198", "VI_198", 3,  37,  None),
   (['', 'p', 's3',],  "p199", "VI_199", 3,  38,  None),
   (['', 'p', 's3',],  "p200", "VI_200", 3,  39,  None),
   (['', 'p', 's3',],  "p201", "VI_201", 3,  40,  None), 
   (['', 'p', 's3',],  "p202", "VI_202", 3,  41,  None),
   (['', 'p', 's3',],  "p203", "VI_203", 3,  42,  None),
   (['', 'p', 's3',],  "p204", "VI_204", 3,  43,  None),
   (['', 'p', 's3',],  "p205", "VI_205", 3,  44,  None), 
   (['', 'p', 's3',],  "p206", "VI_206", 3,  45,  None),
   (['', 'p', 's3',],  "p207", "VI_207", 3,  46,  None),
   (['', 'p', 's3',],  "p208", "VI_208", 3,  47,  None),

   (['', 'p', 's3',],  "p209", "VI_209", 3,  48,  None), 
   (['', 'p', 's3',],  "p210", "VI_210", 3,  49,  None),
   (['', 'p', 's3',],  "p211", "VI_211", 3,  50,  None),
   (['', 'p', 's3',],  "p212", "VI_212", 3,  51,  None),
   (['', 'p', 's3',],  "p213", "VI_213", 3,  52,  None), 
   (['', 'p', 's3',],  "p214", "VI_214", 3,  53,  None),
   (['', 'p', 's3',],  "p215", "VI_215", 3,  54,  None),
   (['', 'p', 's3',],  "p216", "VI_216", 3,  55,  None),
   (['', 'p', 's3',],  "p217", "VI_217", 3,  56,  None), 
   (['', 'p', 's3',],  "p218", "VI_218", 3,  57,  None),
   (['', 'p', 's3',],  "p219", "VI_219", 3,  58,  None),
   (['', 'p', 's3',],  "p220", "VI_220", 3,  59,  None),
   (['', 'p', 's3',],  "p221", "VI_221", 3,  60,  None), 
   (['', 'p', 's3',],  "p222", "VI_222", 3,  61,  None),
   (['', 'p', 's3',],  "p223", "VI_223", 3,  62,  None),
   (['', 'p', 's3',],  "p224", "VI_224", 3,  63,  None),

   (['', 'p', 's3',],  "p225", "VI_225", 3,  64,  None), 
   (['', 'p', 's3',],  "p226", "VI_226", 3,  65,  None),
   (['', 'p', 's3',],  "p227", "VI_227", 3,  66,  None),
   (['', 'p', 's3',],  "p228", "VI_228", 3,  67,  None),
   (['', 'p', 's3',],  "p229", "VI_229", 3,  68,  None), 
   (['', 'p', 's3',],  "p230", "VI_230", 3,  69,  None),
   (['', 'p', 's3',],  "p231", "VI_231", 3,  70,  None),
   (['', 'p', 's3',],  "p232", "VI_232", 3,  71,  None),
   (['', 'p', 's3',],  "p233", "VI_233", 3,  72,  None), 
   (['', 'p', 's3',],  "p234", "VI_234", 3,  73,  None),
   (['', 'p', 's3',],  "p235", "VI_235", 3,  74,  None),
   (['', 'p', 's3',],  "p236", "VI_236", 3,  75,  None),
   (['', 'p', 's3',],  "p237", "VI_237", 3,  76,  None), 
   (['', 'p', 's3',],  "p238", "VI_238", 3,  77,  None),
   (['', 'p', 's3',],  "p239", "VI_239", 3,  78,  None),
   (['', 'p', 's3',],  "p240", "VI_240", 3,  79,  None),
   
   (['', 'p', 's4',],  "p241", "VI_241", 4,  0,   None), 
   (['', 'p', 's4',],  "p242", "VI_242", 4,  1,   None),
   (['', 'p', 's4',],  "p243", "VI_243", 4,  2,   None),
   (['', 'p', 's4',],  "p244", "VI_244", 4,  3,   None),
   (['', 'p', 's4',],  "p245", "VI_245", 4,  4,   None), 
   (['', 'p', 's4',],  "p246", "VI_246", 4,  5,   None),
   (['', 'p', 's4',],  "p247", "VI_247", 4,  6,   None),
   (['', 'p', 's4',],  "p248", "VI_248", 4,  7,   None),
   (['', 'p', 's4',],  "p249", "VI_249", 4,  8,   None), 
   (['', 'p', 's4',],  "p250", "VI_250", 4,  9,   None),
   (['', 'p', 's4',],  "p251", "VI_251", 4,  10,  None),
   (['', 'p', 's4',],  "p252", "VI_252", 4,  11,  None),
   (['', 'p', 's4',],  "p253", "VI_253", 4,  12,  None), 
   (['', 'p', 's4',],  "p254", "VI_254", 4,  13,  None),
   (['', 'p', 's4',],  "p255", "VI_255", 4,  14,  None),
   (['', 'p', 's4',],  "p256", "VI_256", 4,  15,  None),

   (['', 'p', 's4',],  "p257", "VI_257", 4,  16,  None), 
   (['', 'p', 's4',],  "p258", "VI_258", 4,  17,  None),
   (['', 'p', 's4',],  "p259", "VI_259", 4,  18,  None),
   (['', 'p', 's4',],  "p260", "VI_260", 4,  19,  None),
   (['', 'p', 's4',],  "p261", "VI_261", 4,  20,  None), 
   (['', 'p', 's4',],  "p262", "VI_262", 4,  21,  None),
   (['', 'p', 's4',],  "p263", "VI_263", 4,  22,  None),
   (['', 'p', 's4',],  "p264", "VI_264", 4,  23,  None),
   (['', 'p', 's4',],  "p265", "VI_265", 4,  24,  None), 
   (['', 'p', 's4',],  "p266", "VI_266", 4,  25,  None),
   (['', 'p', 's4',],  "p267", "VI_267", 4,  26,  None),
   (['', 'p', 's4',],  "p268", "VI_268", 4,  27,  None),
   (['', 'p', 's4',],  "p269", "VI_269", 4,  28,  None), 
   (['', 'p', 's4',],  "p270", "VI_270", 4,  29,  None),
   (['', 'p', 's4',],  "p271", "VI_271", 4,  30,  None),
   (['', 'p', 's4',],  "p272", "VI_272", 4,  31,  None),

   (['', 'p', 's4',],  "p273", "VI_273", 4,  32,  None), 
   (['', 'p', 's4',],  "p274", "VI_274", 4,  33,  None),
   (['', 'p', 's4',],  "p275", "VI_275", 4,  34,  None),
   (['', 'p', 's4',],  "p276", "VI_276", 4,  35,  None),
   (['', 'p', 's4',],  "p277", "VI_277", 4,  36,  None), 
   (['', 'p', 's4',],  "p278", "VI_278", 4,  37,  None),
   (['', 'p', 's4',],  "p279", "VI_279", 4,  38,  None),
   (['', 'p', 's4',],  "p280", "VI_280", 4,  39,  None),
   (['', 'p', 's4',],  "p281", "VI_281", 4,  40,  None), 
   (['', 'p', 's4',],  "p282", "VI_282", 4,  41,  None),
   (['', 'p', 's4',],  "p283", "VI_283", 4,  42,  None),
   (['', 'p', 's4',],  "p284", "VI_284", 4,  43,  None),
   (['', 'p', 's4',],  "p285", "VI_285", 4,  44,  None), 
   (['', 'p', 's4',],  "p286", "VI_286", 4,  45,  None),
   (['', 'p', 's4',],  "p287", "VI_287", 4,  46,  None),
   (['', 'p', 's4',],  "p288", "VI_288", 4,  47,  None),

   (['', 'p', 's4',],  "p289", "VI_289", 4,  48,  None), 
   (['', 'p', 's4',],  "p290", "VI_290", 4,  49,  None),
   (['', 'p', 's4',],  "p291", "VI_291", 4,  50,  None),
   (['', 'p', 's4',],  "p292", "VI_292", 4,  51,  None),
   (['', 'p', 's4',],  "p293", "VI_293", 4,  52,  None), 
   (['', 'p', 's4',],  "p294", "VI_294", 4,  53,  None),
   (['', 'p', 's4',],  "p295", "VI_295", 4,  54,  None),
   (['', 'p', 's4',],  "p296", "VI_296", 4,  55,  None),
   (['', 'p', 's4',],  "p297", "VI_297", 4,  56,  None), 
   (['', 'p', 's4',],  "p298", "VI_298", 4,  57,  None),
   (['', 'p', 's4',],  "p299", "VI_299", 4,  58,  None),
   (['', 'p', 's4',],  "p300", "VI_300", 4,  59,  None),
   (['', 'p', 's4',],  "p301", "VI_301", 4,  60,  None), 
   (['', 'p', 's4',],  "p302", "VI_302", 4,  61,  None),
   (['', 'p', 's4',],  "p303", "VI_303", 4,  62,  None),
   (['', 'p', 's4',],  "p304", "VI_304", 4,  63,  None),

   (['', 'p', 's4',],  "p305", "VI_305", 4,  64,  None), 
   (['', 'p', 's4',],  "p306", "VI_306", 4,  65,  None),
   (['', 'p', 's4',],  "p307", "VI_307", 4,  66,  None),
   (['', 'p', 's4',],  "p308", "VI_308", 4,  67,  None),
   (['', 'p', 's4',],  "p309", "VI_309", 4,  68,  None), 
   (['', 'p', 's4',],  "p310", "VI_310", 4,  69,  None),
   (['', 'p', 's4',],  "p311", "VI_311", 4,  70,  None),
   (['', 'p', 's4',],  "p312", "VI_312", 4,  71,  None),
   (['', 'p', 's4',],  "p313", "VI_313", 4,  72,  None), 
   (['', 'p', 's4',],  "p314", "VI_314", 4,  73,  None),
   (['', 'p', 's4',],  "p315", "VI_315", 4,  74,  None),
   (['', 'p', 's4',],  "p316", "VI_316", 4,  75,  None),
   (['', 'p', 's4',],  "p317", "VI_317", 4,  76,  None), 
   (['', 'p', 's4',],  "p318", "VI_318", 4,  77,  None),
   (['', 'p', 's4',],  "p319", "VI_319", 4,  78,  None),
   (['', 'p', 's4',],  "p320", "VI_320", 4,  79,  None),

   #special pin $ for CPIN and pins for segment global access
#   group name(s)    name      resource   seg    ch    bus
   (['',        ],   "seg0",   "Seg0",    0,     None, "Seg0"),  # qqq not sure it works correctly - check peek fpga_rev -pins=$ on tester
   (['', 'seg', ],   "seg1",   "Seg1",    1,     None, "Seg1"),
   (['s','seg', ],   "seg2",   "Seg2",    2,     None, "Seg2"),
   (['s','seg', ],   "seg3",   "Seg3",    3,     None, "Seg3"),
   (['s','seg', ],   "seg4",   "Seg4",    4,     None, "Seg4"),
    ]


def importPins(pinGroups, instruments):
    slots = []
    allPins = Pins()
    
    physicalPins ={}
    for groupNames, pinName, resourceName, segNo, chanNo, bus in pinDefs320:   
        for groupName in groupNames:
            physicalPins[groupName] = Pins() 
    
    #---------------------------------------------------------------------------
    siteNo = 1
   
    for instrument in instruments:
        #print instrument, TesterBus.Resource(instrument).listSlots()
        try:
            for slotName in TesterBus.Resource(instrument).listSlots():
                slotNo = int(slotName[4:])    
                slots.append(slotNo)
                if instrument == 'PHX_PD3x':
                    for groupNames, pinName, resourceName, segNo, chanNo, bus in pinDefs320:
                        pin = Pin((pinName.lower(), "Slot%s.%s" % (slotNo, resourceName)), siteNo, slotNo, segNo, chanNo, bus)
                        for groupName in groupNames:
                            physicalPins[groupName].append(pin)
                        allPins.append(pin)

                siteNo = siteNo + 1
        except:
            pass
    
    pinGroups.pins = allPins
    pinGroups.add(allPins)
  
    for groupName in physicalPins:
        physicalPins[groupName].sort()
        pinGroups.add(groupName, physicalPins[groupName]);
 
    pinGroups.add(".", pinGroups['p']);

    pinGroups.slots = allPins.slots
    pinGroups.sites = allPins.sites
    pinGroups.segs = allPins.segs

################################################################################
#
def importGroups(pinGroups, name):
    upgid = TesterBus.CAP.CapArea("UTL.Pgid")
    upgid.setS("Name", name)
    if 'pins' in registry['debug']:
        print("PinGroup '%s' : Valid = %s, Type = %s, Pgid = %s, " % (name, upgid.getB("Valid"), upgid.getS("Type"), upgid.getI("Pgid")), end=' ')
        print("Elements = %s" % upgid.getSarray("Elements", 0, 0))

    pins = upgid.getSarray("Elements", 0, 0)
    pinGroups.add(name, pinGroups[pins])

registry['importPins'] = importPins
registry['importGroups'] = importGroups
