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
    import PHX_HSI2x
    from PHX_HSI2x import SEG1

except:
    sys.path.remove(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    syspath = os.path.dirname(os.path.realpath(__file__))
    sys.path.append(syspath + "/stubs")
    try:
        import PHX_HSI2x
        from PHX_HSI2x import SEG1

    except ImportError:
        print("Can't import HSI2x. Program exits.", end=' ')
        sys.exit()

CPIN=SEG1.CPIN
HSI2x=SEG1.HS2
from ..generic.registry import registry
from .pins import Pin, Pins, PinGroup

################################################################################
#
def isSim():
    return TesterBus.isSimMode()

################################################################################

pinDefs=[
    
#  group name(s) name    resource   seg ch 
   (['t', 'p',], "t1p" , "TX_1_P",  1,  0), 
   (['t', 'p',], "t2p" , "TX_2_P",  1,  1),
   (['t', 'p',], "t3p" , "TX_3_P",  1,  2),
   (['t', 'p',], "t4p" , "TX_4_P",  1,  3),
   (['t', 'p',], "t5p" , "TX_5_P",  1,  4),
   (['t', 'p',], "t6p" , "TX_6_P",  1,  5),
   (['t', 'p',], "t7p" , "TX_7_P",  1,  6),
   (['t', 'p',], "t8p" , "TX_8_P",  1,  7),
   (['t', 'p',], "t9p" , "TX_9_P",  1,  8),
   (['t', 'p',], "t10p", "TX_10_P", 1,  9),
   (['t', 'p',], "t11p", "TX_11_P", 1,  10),
   (['t', 'p',], "t12p", "TX_12_P", 1,  11),
   (['t', 'p',], "t13p", "TX_13_P", 1,  12),
   (['t', 'p',], "t14p", "TX_14_P", 1,  13),
   (['t', 'p',], "t15p", "TX_15_P", 1,  14),
   (['t', 'p',], "t16p", "TX_16_P", 1,  15),
   (['t', 'p',], "t17p", "TX_17_P", 1,  16),
   (['t', 'p',], "t18p", "TX_18_P", 1,  17),
   (['t', 'p',], "t19p", "TX_19_P", 1,  18),
   (['t', 'p',], "t20p", "TX_20_P", 1,  19),
   (['t', 'p',], "t21p", "TX_21_P", 1,  20),
   (['t', 'p',], "t22p", "TX_22_P", 1,  21),
   (['t', 'p',], "t23p", "TX_23_P", 1,  22),
   (['t', 'p',], "t24p", "TX_24_P", 1,  23),
   (['t', 'p',], "t25p", "TX_25_P", 1,  24),
   (['t', 'p',], "t26p", "TX_26_P", 1,  25),
   (['t', 'p',], "t27p", "TX_27_P", 1,  26),
   (['t', 'p',], "t28p", "TX_28_P", 1,  27),
   (['t', 'p',], "t29p", "TX_29_P", 1,  28),
   (['t', 'p',], "t30p", "TX_30_P", 1,  29),   
   (['t', 'p',], "t31p", "TX_31_P", 1,  30),
   (['t', 'p',], "t32p", "TX_32_P", 1,  31),
   (['r', 'p',], "r1p" , "RX_1_P",  1,  32),
   (['r', 'p',], "r2p" , "RX_2_P",  1,  33),
   (['r', 'p',], "r3p" , "RX_3_P",  1,  34),
   (['r', 'p',], "r4p" , "RX_4_P",  1,  35),
   (['r', 'p',], "r5p" , "RX_5_P",  1,  36),
   (['r', 'p',], "r6p" , "RX_6_P",  1,  37),
   (['r', 'p',], "r7p" , "RX_7_P",  1,  38),
   (['r', 'p',], "r8p" , "RX_8_P",  1,  39),
   (['r', 'p',], "r9p" , "RX_9_P",  1,  40),
   (['r', 'p',], "r10p", "RX_10_P", 1,  41),
   (['r', 'p',], "r11p", "RX_11_P", 1,  42),
   (['r', 'p',], "r12p", "RX_12_P", 1,  43),
   (['r', 'p',], "r13p", "RX_13_P", 1,  44),
   (['r', 'p',], "r14p", "RX_14_P", 1,  45),
   (['r', 'p',], "r15p", "RX_15_P", 1,  46),
   (['r', 'p',], "r16p", "RX_16_P", 1,  47),
   (['r', 'p',], "r17p", "RX_17_P", 1,  48),
   (['r', 'p',], "r18p", "RX_18_P", 1,  49),
   (['r', 'p',], "r19p", "RX_19_P", 1,  50),
   (['r', 'p',], "r20p", "RX_20_P", 1,  51),
   (['r', 'p',], "r21p", "RX_21_P", 1,  52),
   (['r', 'p',], "r22p", "RX_22_P", 1,  53),
   (['r', 'p',], "r23p", "RX_23_P", 1,  54),
   (['r', 'p',], "r24p", "RX_24_P", 1,  55),
   (['r', 'p',], "r25p", "RX_25_P", 1,  56),
   (['r', 'p',], "r26p", "RX_26_P", 1,  57),   
   (['r', 'p',], "r27p", "RX_27_P", 1,  58),
   (['r', 'p',], "r28p", "RX_28_P", 1,  59),
   (['r', 'p',], "r29p", "RX_29_P", 1,  60),
   (['r', 'p',], "r30p", "RX_30_P", 1,  61),
   (['r', 'p',], "r31p", "RX_31_P", 1,  62),
   (['r', 'p',], "r32p", "RX_32_P", 1,  63),
   (['t', 'p',], "t1n" , "TX_1_N",  1,  64),
   (['t', 'p',], "t2n" , "TX_2_N",  1,  65),
   (['t', 'p',], "t3n" , "TX_3_N",  1,  66),
   (['t', 'p',], "t4n" , "TX_4_N",  1,  67),
   (['t', 'p',], "t5n" , "TX_5_N",  1,  68),
   (['t', 'p',], "t6n" , "TX_6_N",  1,  69),
   (['t', 'p',], "t7n" , "TX_7_N",  1,  70),
   (['t', 'p',], "t8n" , "TX_8_N",  1,  71),
   (['t', 'p',], "t9n" , "TX_9_N",  1,  72),
   (['t', 'p',], "t10n", "TX_10_N", 1,  73),
   (['t', 'p',], "t11n", "TX_11_N", 1,  74),
   (['t', 'p',], "t12n", "TX_12_N", 1,  75),
   (['t', 'p',], "t13n", "TX_13_N", 1,  76),
   (['t', 'p',], "t14n", "TX_14_N", 1,  77),
   (['t', 'p',], "t15n", "TX_15_N", 1,  78),
   (['t', 'p',], "t16n", "TX_16_N", 1,  79),
   (['t', 'p',], "t17n", "TX_17_N", 1,  80),
   (['t', 'p',], "t18n", "TX_18_N", 1,  81),
   (['t', 'p',], "t19n", "TX_19_N", 1,  82),
   (['t', 'p',], "t20n", "TX_20_N", 1,  83),
   (['t', 'p',], "t21n", "TX_21_N", 1,  84),
   (['t', 'p',], "t22n", "TX_22_N", 1,  85),
   (['t', 'p',], "t23n", "TX_23_N", 1,  86),
   (['t', 'p',], "t24n", "TX_24_N", 1,  87),
   (['t', 'p',], "t25n", "TX_25_N", 1,  88),
   (['t', 'p',], "t26n", "TX_26_N", 1,  89),
   (['t', 'p',], "t27n", "TX_27_N", 1,  90),
   (['t', 'p',], "t28n", "TX_28_N", 1,  91),
   (['t', 'p',], "t29n", "TX_29_N", 1,  92),
   (['t', 'p',], "t30n", "TX_30_N", 1,  93),   
   (['t', 'p',], "t31n", "TX_31_N", 1,  94),
   (['t', 'p',], "t32n", "TX_32_N", 1,  95),
   (['r', 'p',], "r1n" , "RX_1_N",  1,  96),
   (['r', 'p',], "r2n" , "RX_2_N",  1,  97),
   (['r', 'p',], "r3n" , "RX_3_N",  1,  98),
   (['r', 'p',], "r4n" , "RX_4_N",  1,  99),
   (['r', 'p',], "r5n" , "RX_5_N",  1,  100),
   (['r', 'p',], "r6n" , "RX_6_N",  1,  101),
   (['r', 'p',], "r7n" , "RX_7_N",  1,  102),
   (['r', 'p',], "r8n" , "RX_8_N",  1,  103),
   (['r', 'p',], "r9n" , "RX_9_N",  1,  104),
   (['r', 'p',], "r10n", "RX_10_N", 1,  105),
   (['r', 'p',], "r11n", "RX_11_N", 1,  106),
   (['r', 'p',], "r12n", "RX_12_N", 1,  107),
   (['r', 'p',], "r13n", "RX_13_N", 1,  108),
   (['r', 'p',], "r14n", "RX_14_N", 1,  109),
   (['r', 'p',], "r15n", "RX_15_N", 1,  110),
   (['r', 'p',], "r16n", "RX_16_N", 1,  111),
   (['r', 'p',], "r17n", "RX_17_N", 1,  112),
   (['r', 'p',], "r18n", "RX_18_N", 1,  113),
   (['r', 'p',], "r19n", "RX_19_N", 1,  114),
   (['r', 'p',], "r20n", "RX_20_N", 1,  115),
   (['r', 'p',], "r21n", "RX_21_N", 1,  116),
   (['r', 'p',], "r22n", "RX_22_N", 1,  117),
   (['r', 'p',], "r23n", "RX_23_N", 1,  118),
   (['r', 'p',], "r24n", "RX_24_N", 1,  119),
   (['r', 'p',], "r25n", "RX_25_N", 1,  120),
   (['r', 'p',], "r26n", "RX_26_N", 1,  121),   
   (['r', 'p',], "r27n", "RX_27_N", 1,  122),
   (['r', 'p',], "r28n", "RX_28_N", 1,  123),
   (['r', 'p',], "r29n", "RX_29_N", 1,  124),
   (['r', 'p',], "r30n", "RX_30_N", 1,  125),
   (['r', 'p',], "r31n", "RX_31_N", 1,  126),
   (['r', 'p',], "r32n", "RX_32_N", 1,  127),

   (['txp',], "tx1p" , "TX_1_P",  1,  0),   (['txp',], "tx1n" , "TX_1_N",  1,  64),
   (['txp',], "tx2p" , "TX_2_P",  1,  1),   (['txp',], "tx2n" , "TX_2_N",  1,  65),
   (['txp',], "tx3p" , "TX_3_P",  1,  2),   (['txp',], "tx3n" , "TX_3_N",  1,  66),
   (['txp',], "tx4p" , "TX_4_P",  1,  3),   (['txp',], "tx4n" , "TX_4_N",  1,  67),
   (['txp',], "tx5p" , "TX_5_P",  1,  4),   (['txp',], "tx5n" , "TX_5_N",  1,  68),
   (['txp',], "tx6p" , "TX_6_P",  1,  5),   (['txp',], "tx6n" , "TX_6_N",  1,  69),
   (['txp',], "tx7p" , "TX_7_P",  1,  6),   (['txp',], "tx7n" , "TX_7_N",  1,  70),
   (['txp',], "tx8p" , "TX_8_P",  1,  7),   (['txp',], "tx8n" , "TX_8_N",  1,  71),
   (['txp',], "tx9p" , "TX_9_P",  1,  8),   (['txp',], "tx9n" , "TX_9_N",  1,  72),
   (['txp',], "tx10p", "TX_10_P", 1,  9),   (['txp',], "tx10n", "TX_10_N", 1,  73),
   (['txp',], "tx11p", "TX_11_P", 1,  10),  (['txp',], "tx11n", "TX_11_N", 1,  74),
   (['txp',], "tx12p", "TX_12_P", 1,  11),  (['txp',], "tx12n", "TX_12_N", 1,  75),
   (['txp',], "tx13p", "TX_13_P", 1,  12),  (['txp',], "tx13n", "TX_13_N", 1,  76),
   (['txp',], "tx14p", "TX_14_P", 1,  13),  (['txp',], "tx14n", "TX_14_N", 1,  77),
   (['txp',], "tx15p", "TX_15_P", 1,  14),  (['txp',], "tx15n", "TX_15_N", 1,  78),
   (['txp',], "tx16p", "TX_16_P", 1,  15),  (['txp',], "tx16n", "TX_16_N", 1,  79),
   (['txp',], "tx17p", "TX_17_P", 1,  16),  (['txp',], "tx17n", "TX_17_N", 1,  80),
   (['txp',], "tx18p", "TX_18_P", 1,  17),  (['txp',], "tx18n", "TX_18_N", 1,  81),
   (['txp',], "tx19p", "TX_19_P", 1,  18),  (['txp',], "tx19n", "TX_19_N", 1,  82),
   (['txp',], "tx20p", "TX_20_P", 1,  19),  (['txp',], "tx20n", "TX_20_N", 1,  83),
   (['txp',], "tx21p", "TX_21_P", 1,  20),  (['txp',], "tx21n", "TX_21_N", 1,  84),
   (['txp',], "tx22p", "TX_22_P", 1,  21),  (['txp',], "tx22n", "TX_22_N", 1,  85),
   (['txp',], "tx23p", "TX_23_P", 1,  22),  (['txp',], "tx23n", "TX_23_N", 1,  86),
   (['txp',], "tx24p", "TX_24_P", 1,  23),  (['txp',], "tx24n", "TX_24_N", 1,  87),
   (['txp',], "tx25p", "TX_25_P", 1,  24),  (['txp',], "tx25n", "TX_25_N", 1,  88),
   (['txp',], "tx26p", "TX_26_P", 1,  25),  (['txp',], "tx26n", "TX_26_N", 1,  89),
   (['txp',], "tx27p", "TX_27_P", 1,  26),  (['txp',], "tx27n", "TX_27_N", 1,  90),
   (['txp',], "tx28p", "TX_28_P", 1,  27),  (['txp',], "tx28n", "TX_28_N", 1,  91),
   (['txp',], "tx29p", "TX_29_P", 1,  28),  (['txp',], "tx29n", "TX_29_N", 1,  92),
   (['txp',], "tx30p", "TX_30_P", 1,  29),  (['txp',], "tx30n", "TX_30_N", 1,  93),   
   (['txp',], "tx31p", "TX_31_P", 1,  30),  (['txp',], "tx31n", "TX_31_N", 1,  94),
   (['txp',], "tx32p", "TX_32_P", 1,  31),  (['txp',], "tx32n", "TX_32_N", 1,  95),
   
   (['rxp',], "rx1p" , "RX_1_P",  1,  32),  (['rxp',], "rx1n" , "RX_1_N",  1,  96),
   (['rxp',], "rx2p" , "RX_2_P",  1,  33),  (['rxp',], "rx2n" , "RX_2_N",  1,  97),
   (['rxp',], "rx3p" , "RX_3_P",  1,  34),  (['rxp',], "rx3n" , "RX_3_N",  1,  98),
   (['rxp',], "rx4p" , "RX_4_P",  1,  35),  (['rxp',], "rx4n" , "RX_4_N",  1,  99),
   (['rxp',], "rx5p" , "RX_5_P",  1,  36),  (['rxp',], "rx5n" , "RX_5_N",  1,  100),
   (['rxp',], "rx6p" , "RX_6_P",  1,  37),  (['rxp',], "rx6n" , "RX_6_N",  1,  101),
   (['rxp',], "rx7p" , "RX_7_P",  1,  38),  (['rxp',], "rx7n" , "RX_7_N",  1,  102),
   (['rxp',], "rx8p" , "RX_8_P",  1,  39),  (['rxp',], "rx8n" , "RX_8_N",  1,  103),
   (['rxp',], "rx9p" , "RX_9_P",  1,  40),  (['rxp',], "rx9n" , "RX_9_N",  1,  104),
   (['rxp',], "rx10p", "RX_10_P", 1,  41),  (['rxp',], "rx10n", "RX_10_N", 1,  105),
   (['rxp',], "rx11p", "RX_11_P", 1,  42),  (['rxp',], "rx11n", "RX_11_N", 1,  106),
   (['rxp',], "rx12p", "RX_12_P", 1,  43),  (['rxp',], "rx12n", "RX_12_N", 1,  107),
   (['rxp',], "rx13p", "RX_13_P", 1,  44),  (['rxp',], "rx13n", "RX_13_N", 1,  108),
   (['rxp',], "rx14p", "RX_14_P", 1,  45),  (['rxp',], "rx14n", "RX_14_N", 1,  109),
   (['rxp',], "rx15p", "RX_15_P", 1,  46),  (['rxp',], "rx15n", "RX_15_N", 1,  110),
   (['rxp',], "rx16p", "RX_16_P", 1,  47),  (['rxp',], "rx16n", "RX_16_N", 1,  111),
   (['rxp',], "rx17p", "RX_17_P", 1,  48),  (['rxp',], "rx17n", "RX_17_N", 1,  112),
   (['rxp',], "rx18p", "RX_18_P", 1,  49),  (['rxp',], "rx18n", "RX_18_N", 1,  113),
   (['rxp',], "rx19p", "RX_19_P", 1,  50),  (['rxp',], "rx19n", "RX_19_N", 1,  114),
   (['rxp',], "rx20p", "RX_20_P", 1,  51),  (['rxp',], "rx20n", "RX_20_N", 1,  115),
   (['rxp',], "rx21p", "RX_21_P", 1,  52),  (['rxp',], "rx21n", "RX_21_N", 1,  116),
   (['rxp',], "rx22p", "RX_22_P", 1,  53),  (['rxp',], "rx22n", "RX_22_N", 1,  117),
   (['rxp',], "rx23p", "RX_23_P", 1,  54),  (['rxp',], "rx23n", "RX_23_N", 1,  118),
   (['rxp',], "rx24p", "RX_24_P", 1,  55),  (['rxp',], "rx24n", "RX_24_N", 1,  119),
   (['rxp',], "rx25p", "RX_25_P", 1,  56),  (['rxp',], "rx25n", "RX_25_N", 1,  120),
   (['rxp',], "rx26p", "RX_26_P", 1,  57),  (['rxp',], "rx26n", "RX_26_N", 1,  121),   
   (['rxp',], "rx27p", "RX_27_P", 1,  58),  (['rxp',], "rx27n", "RX_27_N", 1,  122),
   (['rxp',], "rx28p", "RX_28_P", 1,  59),  (['rxp',], "rx28n", "RX_28_N", 1,  123),
   (['rxp',], "rx29p", "RX_29_P", 1,  60),  (['rxp',], "rx29n", "RX_29_N", 1,  124),
   (['rxp',], "rx30p", "RX_30_P", 1,  61),  (['rxp',], "rx30n", "RX_30_N", 1,  125),
   (['rxp',], "rx31p", "RX_31_P", 1,  62),  (['rxp',], "rx31n", "RX_31_N", 1,  126),
   (['rxp',], "rx32p", "RX_32_P", 1,  63),  (['rxp',], "rx32n", "RX_32_N", 1,  127),   

#special pin $ for CPIN and pins for segment global access
   ([''],       "$", "Seg0", 0,  None),  # qqq not sure it works correctly - check peek fpga_rev -pins=$ on tester
   (['seg'], "seg1", "Seg1", 1,  None),  


    ]


def importPins(pinGroups, instruments):
    slots = []
    allPins = Pins()
    
    physicalPins ={}
    for groupNames, pinName, resourceName, segNo, chanNo in pinDefs:   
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
   
                for groupNames, pinName, resourceName, segNo, chanNo in pinDefs:
                    pin = Pin((pinName.lower(), "Slot%s.%s" % (slotNo, resourceName)), siteNo, slotNo, segNo, chanNo)
                    for groupName in groupNames:
                      physicalPins[groupName].append(pin)
                    allPins.append(pin)
                siteNo = siteNo + 1
        except:
            pass
    
    #---------------------------------------------------------------------------
    userPins = Pins()
  
    if len(slots):
    
        resourceSetup = TesterBus.tbus.getS("DisplayResourceSetup")
        # print resourceSetup
        resourceSetup = resourceSetup.split("\n")

        for line in resourceSetup:

            match = re.search("Slot(\d+)\.(TX_|RX_)(\d+)(_N|_P) .* (\w+)\.site(\d+)", line)
            
            if match:
                # print line
                slot = int(match.group(1))
                if slot in slots:
                    resourceName = "Slot%s." % match.group(1) + match.group(2) + match.group(3) + match.group(4) 
                    pinName = match.group(5) 
                    site = int(match.group(6))
                   
                    if match.group(2) == "TX_": 
                        chan = (int(match.group(3)) - 1) + {'_P':0,  '_N':64}[match.group(4)]
                        seg =  1;
                    if match.group(2) == "RX_": 
                        chan = (int(match.group(3)) - 1) + {'_P':32, '_N':96}[match.group(4)]
                        seg =  1;
                    
                    pin = Pin((pinName, resourceName), site, slot, seg, chan)
                    userPins.append(pin)
                    allPins.append(pin)
                
    userPins.sort()


    pinGroups.pins = allPins
    pinGroups.add(allPins)
  
    for groupName in physicalPins:
        physicalPins[groupName].sort()
        pinGroups.add(groupName, physicalPins[groupName]);
 
    if len(userPins): pinGroups.add(".", userPins);
    else: pinGroups.add(".", pinGroups['p']);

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
