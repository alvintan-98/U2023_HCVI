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
        print ("Can't import InstrGeneric,TesterBus. Program exits."),
        sys.exit()

try:
    sys.path.append(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    import PHX_VI100 as VI100
except:
    sys.path.remove(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    syspath = os.path.dirname(os.path.realpath(__file__))
    sys.path.append(syspath + "/stubs")
    try:
        import PHX_VI100 as VI100
    except ImportError:
        print ("Can't import PHX_VI100. Program exits."),
        sys.exit()

try:
    from PHX_VI100 import SEG0
except ImportError:
    print ("Can't import PHX_VI100.SEG0. Program exits."),
    sys.exit()

try:
    from PHX_VI100 import SEG1
except ImportError:
    print ("Can't import PHX_VI100.SEG1. Program exits."),
    sys.exit()

try:
    from PHX_VI100 import SEG2
except ImportError:
    print ("Can't import PHX_VI100.SEG2. Program exits."),
    sys.exit()

#CPIN=SEG1.CPIN
VIC=SEG1.VIC
VIC2=SEG2.VIC if ((SEG2 is not None) and hasattr(SEG2, 'VIC')) else None
from ..generic.registry import registry
from .pins import Pin, Pins, PinGroup

################################################################################
#
def isSim():
    return TesterBus.isSimMode()

################################################################################

# These are the default pin/group definitions that are used when no adapterboard is defined
pinDefs={}

pinDefs["VI100_16"] = [
#        groupName(s) pinName    resource    seg  ch(relRsrc)
    (['vi', 'v', 'p'], "v1a",    "VI_1_A",    1,   0),
    (['vi', 'v', 'p'], "v1b",    "VI_1_B",    1,   1),
    (['vi', 'v', 'p'], "v2a",    "VI_2_A",    1,   2),
    (['vi', 'v', 'p'], "v2b",    "VI_2_B",    1,   3),
    (['vi', 'v', 'p'], "v3a",    "VI_3_A",    1,   4),
    (['vi', 'v', 'p'], "v3b",    "VI_3_B",    1,   5),
    (['vi', 'v', 'p'], "v4a",    "VI_4_A",    1,   6),
    (['vi', 'v', 'p'], "v4b",    "VI_4_B",    1,   7),
    (['vi', 'v', 'p'], "v5a",    "VI_5_A",    1,   8),
    (['vi', 'v', 'p'], "v5b",    "VI_5_B",    1,   9),
    (['vi', 'v', 'p'], "v6a",    "VI_6_A",    1,  10),
    (['vi', 'v', 'p'], "v6b",    "VI_6_B",    1,  11),
    (['vi', 'v', 'p'], "v7a",    "VI_7_A",    1,  12),
    (['vi', 'v', 'p'], "v7b",    "VI_7_B",    1,  13),
    (['vi', 'v', 'p'], "v8a",    "VI_8_A",    1,  14),
    (['vi', 'v', 'p'], "v8b",    "VI_8_B",    1,  15),
    (['vi', 'v', 'p'], "v9a",    "VI_9_A",    1,  16),
    (['vi', 'v', 'p'], "v9b",    "VI_9_B",    1,  17),
    (['vi', 'v', 'p'], "v10a",   "VI_10_A",   1,  18),
    (['vi', 'v', 'p'], "v10b",   "VI_10_B",   1,  19),
    (['vi', 'v', 'p'], "v11a",   "VI_11_A",   1,  20),
    (['vi', 'v', 'p'], "v11b",   "VI_11_B",   1,  21),
    (['vi', 'v', 'p'], "v12a",   "VI_12_A",   1,  22),
    (['vi', 'v', 'p'], "v12b",   "VI_12_B",   1,  23),
    (['vi', 'v', 'p'], "v13a",   "VI_13_A",   1,  24),
    (['vi', 'v', 'p'], "v13b",   "VI_13_B",   1,  25),
    (['vi', 'v', 'p'], "v14a",   "VI_14_A",   1,  26),
    (['vi', 'v', 'p'], "v14b",   "VI_14_B",   1,  27),
    (['vi', 'v', 'p'], "v15a",   "VI_15_A",   1,  28),
    (['vi', 'v', 'p'], "v15b",   "VI_15_B",   1,  29),
    (['vi', 'v', 'p'], "v16a",   "VI_16_A",   1,  30),
    (['vi', 'v', 'p'], "v16b",   "VI_16_B",   1,  31),

    (['vis1', 's1'],   "v1a",    "VI_1_A",    1,   0),
    (['vis1', 's1'],   "v1b",    "VI_1_B",    1,   1),
    (['vis1', 's1'],   "v2a",    "VI_2_A",    1,   2),
    (['vis1', 's1'],   "v2b",    "VI_2_B",    1,   3),
    (['vis1', 's1'],   "v3a",    "VI_3_A",    1,   4),
    (['vis1', 's1'],   "v3b",    "VI_3_B",    1,   5),
    (['vis1', 's1'],   "v4a",    "VI_4_A",    1,   6),
    (['vis1', 's1'],   "v4b",    "VI_4_B",    1,   7),
    (['vis1', 's1'],   "v5a",    "VI_5_A",    1,   8),
    (['vis1', 's1'],   "v5b",    "VI_5_B",    1,   9),
    (['vis1', 's1'],   "v6a",    "VI_6_A",    1,  10),
    (['vis1', 's1'],   "v6b",    "VI_6_B",    1,  11),
    (['vis1', 's1'],   "v7a",    "VI_7_A",    1,  12),
    (['vis1', 's1'],   "v7b",    "VI_7_B",    1,  13),
    (['vis1', 's1'],   "v8a",    "VI_8_A",    1,  14),
    (['vis1', 's1'],   "v8b",    "VI_8_B",    1,  15),
    (['vis1', 's1'],   "v9a",    "VI_9_A",    1,  16),
    (['vis1', 's1'],   "v9b",    "VI_9_B",    1,  17),
    (['vis1', 's1'],   "v10a",   "VI_10_A",   1,  18),
    (['vis1', 's1'],   "v10b",   "VI_10_B",   1,  19),
    (['vis1', 's1'],   "v11a",   "VI_11_A",   1,  20),
    (['vis1', 's1'],   "v11b",   "VI_11_B",   1,  21),
    (['vis1', 's1'],   "v12a",   "VI_12_A",   1,  22),
    (['vis1', 's1'],   "v12b",   "VI_12_B",   1,  23),
    (['vis1', 's1'],   "v13a",   "VI_13_A",   1,  24),
    (['vis1', 's1'],   "v13b",   "VI_13_B",   1,  25),
    (['vis1', 's1'],   "v14a",   "VI_14_A",   1,  26),
    (['vis1', 's1'],   "v14b",   "VI_14_B",   1,  27),
    (['vis1', 's1'],   "v15a",   "VI_15_A",   1,  28),
    (['vis1', 's1'],   "v15b",   "VI_15_B",   1,  29),
    (['vis1', 's1'],   "v16a",   "VI_16_A",   1,  30),
    (['vis1', 's1'],   "v16b",   "VI_16_B",   1,  31),

    (['vi1a'],         "v1a",    "VI_1_A",    1,   0),
    (['vi1b'],         "v1b",    "VI_1_B",    1,   1),
    (['vi2a'],         "v2a",    "VI_2_A",    1,   2),
    (['vi2b'],         "v2b",    "VI_2_B",    1,   3),
    (['vi3a'],         "v3a",    "VI_3_A",    1,   4),
    (['vi3b'],         "v3b",    "VI_3_B",    1,   5),
    (['vi4a'],         "v4a",    "VI_4_A",    1,   6),
    (['vi4b'],         "v4b",    "VI_4_B",    1,   7),
    (['vi5a'],         "v5a",    "VI_5_A",    1,   8),
    (['vi5b'],         "v5b",    "VI_5_B",    1,   9),
    (['vi6a'],         "v6a",    "VI_6_A",    1,  10),
    (['vi6b'],         "v6b",    "VI_6_B",    1,  11),
    (['vi7a'],         "v7a",    "VI_7_A",    1,  12),
    (['vi7b'],         "v7b",    "VI_7_B",    1,  13),
    (['vi8a'],         "v8a",    "VI_8_A",    1,  14),
    (['vi8b'],         "v8b",    "VI_8_B",    1,  15),
    (['vi9a'],         "v9a",    "VI_9_A",    1,  16),
    (['vi9b'],         "v9b",    "VI_9_B",    1,  17),
    (['vi10a'],        "v10a",   "VI_10_A",   1,  18),
    (['vi10b'],        "v10b",   "VI_10_B",   1,  19),
    (['vi11a'],        "v11a",   "VI_11_A",   1,  20),
    (['vi11b'],        "v11b",   "VI_11_B",   1,  21),
    (['vi12a'],        "v12a",   "VI_12_A",   1,  22),
    (['vi12b'],        "v12b",   "VI_12_B",   1,  23),
    (['vi13a'],        "v13a",   "VI_13_A",   1,  24),
    (['vi13b'],        "v13b",   "VI_13_B",   1,  25),
    (['vi14a'],        "v14a",   "VI_14_A",   1,  26),
    (['vi14b'],        "v14b",   "VI_14_B",   1,  27),
    (['vi15a'],        "v15a",   "VI_15_A",   1,  28),
    (['vi15b'],        "v15b",   "VI_15_B",   1,  29),
    (['vi16a'],        "v16a",   "VI_16_A",   1,  30),
    (['vi16b'],        "v16b",   "VI_16_B",   1,  31),

    (['vis1a', 's1a'],  "v1a",    "VI_1_A",    1,   0),
    (['vis1a', 's1a'],  "v2a",    "VI_2_A",    1,   2),
    (['vis1a', 's1a'],  "v3a",    "VI_3_A",    1,   4),
    (['vis1a', 's1a'],  "v4a",    "VI_4_A",    1,   6),
    (['vis1a', 's1a'],  "v5a",    "VI_5_A",    1,   8),
    (['vis1a', 's1a'],  "v6a",    "VI_6_A",    1,  10),
    (['vis1a', 's1a'],  "v7a",    "VI_7_A",    1,  12),
    (['vis1a', 's1a'],  "v8a",    "VI_8_A",    1,  14),
    (['vis1a', 's1a'],  "v9a",    "VI_9_A",    1,  16),
    (['vis1a', 's1a'],  "v10a",   "VI_10_A",   1,  18),
    (['vis1a', 's1a'],  "v11a",   "VI_11_A",   1,  20),
    (['vis1a', 's1a'],  "v12a",   "VI_12_A",   1,  22),
    (['vis1a', 's1a'],  "v13a",   "VI_13_A",   1,  24),
    (['vis1a', 's1a'],  "v14a",   "VI_14_A",   1,  26),
    (['vis1a', 's1a'],  "v15a",   "VI_15_A",   1,  28),
    (['vis1a', 's1a'],  "v16a",   "VI_16_A",   1,  30),

    (['via', 'alla', 'perchan'],  "v1a",    "VI_1_A",    1,   0),
    (['via', 'alla', 'perchan'],  "v2a",    "VI_2_A",    1,   2),
    (['via', 'alla', 'perchan'],  "v3a",    "VI_3_A",    1,   4),
    (['via', 'alla', 'perchan'],  "v4a",    "VI_4_A",    1,   6),
    (['via', 'alla', 'perchan'],  "v5a",    "VI_5_A",    1,   8),
    (['via', 'alla', 'perchan'],  "v6a",    "VI_6_A",    1,  10),
    (['via', 'alla', 'perchan'],  "v7a",    "VI_7_A",    1,  12),
    (['via', 'alla', 'perchan'],  "v8a",    "VI_8_A",    1,  14),
    (['via', 'alla', 'perchan'],  "v9a",    "VI_9_A",    1,  16),
    (['via', 'alla', 'perchan'],  "v10a",   "VI_10_A",   1,  18),
    (['via', 'alla', 'perchan'],  "v11a",   "VI_11_A",   1,  20),
    (['via', 'alla', 'perchan'],  "v12a",   "VI_12_A",   1,  22),
    (['via', 'alla', 'perchan'],  "v13a",   "VI_13_A",   1,  24),
    (['via', 'alla', 'perchan'],  "v14a",   "VI_14_A",   1,  26),
    (['via', 'alla', 'perchan'],  "v15a",   "VI_15_A",   1,  28),
    (['via', 'alla', 'perchan'],  "v16a",   "VI_16_A",   1,  30),

    #special pin $ for CPIN and pins for segment global access
   ([''],       "$", "Seg0", 0,  None),  # qqq not sure it works correctly
   (['seg'], "seg1", "Seg1", 1,  None),  # qqq not sure it works correctly
   (['seg'], "seg2", "Seg2", 2,  None),  # qqq not sure it works correctly

]

pinDefs["VI100_32"] = [
#        groupName(s) pinName    resource    seg  ch(relRsrc)
    (['vi', 'v', 'p'], "v1a",    "VI_1_A",    1,   0),
    (['vi', 'v', 'p'], "v1b",    "VI_1_B",    1,   1),
    (['vi', 'v', 'p'], "v2a",    "VI_2_A",    1,   2),
    (['vi', 'v', 'p'], "v2b",    "VI_2_B",    1,   3),
    (['vi', 'v', 'p'], "v3a",    "VI_3_A",    1,   4),
    (['vi', 'v', 'p'], "v3b",    "VI_3_B",    1,   5),
    (['vi', 'v', 'p'], "v4a",    "VI_4_A",    1,   6),
    (['vi', 'v', 'p'], "v4b",    "VI_4_B",    1,   7),
    (['vi', 'v', 'p'], "v5a",    "VI_5_A",    1,   8),
    (['vi', 'v', 'p'], "v5b",    "VI_5_B",    1,   9),
    (['vi', 'v', 'p'], "v6a",    "VI_6_A",    1,  10),
    (['vi', 'v', 'p'], "v6b",    "VI_6_B",    1,  11),
    (['vi', 'v', 'p'], "v7a",    "VI_7_A",    1,  12),
    (['vi', 'v', 'p'], "v7b",    "VI_7_B",    1,  13),
    (['vi', 'v', 'p'], "v8a",    "VI_8_A",    1,  14),
    (['vi', 'v', 'p'], "v8b",    "VI_8_B",    1,  15),
    (['vi', 'v', 'p'], "v9a",    "VI_9_A",    1,  16),
    (['vi', 'v', 'p'], "v9b",    "VI_9_B",    1,  17),
    (['vi', 'v', 'p'], "v10a",   "VI_10_A",   1,  18),
    (['vi', 'v', 'p'], "v10b",   "VI_10_B",   1,  19),
    (['vi', 'v', 'p'], "v11a",   "VI_11_A",   1,  20),
    (['vi', 'v', 'p'], "v11b",   "VI_11_B",   1,  21),
    (['vi', 'v', 'p'], "v12a",   "VI_12_A",   1,  22),
    (['vi', 'v', 'p'], "v12b",   "VI_12_B",   1,  23),
    (['vi', 'v', 'p'], "v13a",   "VI_13_A",   1,  24),
    (['vi', 'v', 'p'], "v13b",   "VI_13_B",   1,  25),
    (['vi', 'v', 'p'], "v14a",   "VI_14_A",   1,  26),
    (['vi', 'v', 'p'], "v14b",   "VI_14_B",   1,  27),
    (['vi', 'v', 'p'], "v15a",   "VI_15_A",   1,  28),
    (['vi', 'v', 'p'], "v15b",   "VI_15_B",   1,  29),
    (['vi', 'v', 'p'], "v16a",   "VI_16_A",   1,  30),
    (['vi', 'v', 'p'], "v16b",   "VI_16_B",   1,  31),
    (['vi', 'v', 'p'], "v17a",   "VI_17_A",   2,   0),
    (['vi', 'v', 'p'], "v17b",   "VI_17_B",   2,   1),
    (['vi', 'v', 'p'], "v18a",   "VI_18_A",   2,   2),
    (['vi', 'v', 'p'], "v18b",   "VI_18_B",   2,   3),
    (['vi', 'v', 'p'], "v19a",   "VI_19_A",   2,   4),
    (['vi', 'v', 'p'], "v19b",   "VI_19_B",   2,   5),
    (['vi', 'v', 'p'], "v20a",   "VI_20_A",   2,   6),
    (['vi', 'v', 'p'], "v20b",   "VI_20_B",   2,   7),
    (['vi', 'v', 'p'], "v21a",   "VI_21_A",   2,   8),
    (['vi', 'v', 'p'], "v21b",   "VI_21_B",   2,   9),
    (['vi', 'v', 'p'], "v22a",   "VI_22_A",   2,  10),
    (['vi', 'v', 'p'], "v22b",   "VI_22_B",   2,  11),
    (['vi', 'v', 'p'], "v23a",   "VI_23_A",   2,  12),
    (['vi', 'v', 'p'], "v23b",   "VI_23_B",   2,  13),
    (['vi', 'v', 'p'], "v24a",   "VI_24_A",   2,  14),
    (['vi', 'v', 'p'], "v24b",   "VI_24_B",   2,  15),
    (['vi', 'v', 'p'], "v25a",   "VI_25_A",   2,  16),
    (['vi', 'v', 'p'], "v25b",   "VI_25_B",   2,  17),
    (['vi', 'v', 'p'], "v26a",   "VI_26_A",   2,  18),
    (['vi', 'v', 'p'], "v26b",   "VI_26_B",   2,  19),
    (['vi', 'v', 'p'], "v27a",   "VI_27_A",   2,  20),
    (['vi', 'v', 'p'], "v27b",   "VI_27_B",   2,  21),
    (['vi', 'v', 'p'], "v28a",   "VI_28_A",   2,  22),
    (['vi', 'v', 'p'], "v28b",   "VI_28_B",   2,  23),
    (['vi', 'v', 'p'], "v29a",   "VI_29_A",   2,  24),
    (['vi', 'v', 'p'], "v29b",   "VI_29_B",   2,  25),
    (['vi', 'v', 'p'], "v30a",   "VI_30_A",   2,  26),
    (['vi', 'v', 'p'], "v30b",   "VI_30_B",   2,  27),
    (['vi', 'v', 'p'], "v31a",   "VI_31_A",   2,  28),
    (['vi', 'v', 'p'], "v31b",   "VI_31_B",   2,  29),
    (['vi', 'v', 'p'], "v32a",   "VI_32_A",   2,  30),
    (['vi', 'v', 'p'], "v32b",   "VI_32_B",   2,  31),

    (['vis1', 's1'],   "v1a",    "VI_1_A",    1,   0),
    (['vis1', 's1'],   "v1b",    "VI_1_B",    1,   1),
    (['vis1', 's1'],   "v2a",    "VI_2_A",    1,   2),
    (['vis1', 's1'],   "v2b",    "VI_2_B",    1,   3),
    (['vis1', 's1'],   "v3a",    "VI_3_A",    1,   4),
    (['vis1', 's1'],   "v3b",    "VI_3_B",    1,   5),
    (['vis1', 's1'],   "v4a",    "VI_4_A",    1,   6),
    (['vis1', 's1'],   "v4b",    "VI_4_B",    1,   7),
    (['vis1', 's1'],   "v5a",    "VI_5_A",    1,   8),
    (['vis1', 's1'],   "v5b",    "VI_5_B",    1,   9),
    (['vis1', 's1'],   "v6a",    "VI_6_A",    1,  10),
    (['vis1', 's1'],   "v6b",    "VI_6_B",    1,  11),
    (['vis1', 's1'],   "v7a",    "VI_7_A",    1,  12),
    (['vis1', 's1'],   "v7b",    "VI_7_B",    1,  13),
    (['vis1', 's1'],   "v8a",    "VI_8_A",    1,  14),
    (['vis1', 's1'],   "v8b",    "VI_8_B",    1,  15),
    (['vis1', 's1'],   "v9a",    "VI_9_A",    1,  16),
    (['vis1', 's1'],   "v9b",    "VI_9_B",    1,  17),
    (['vis1', 's1'],   "v10a",   "VI_10_A",   1,  18),
    (['vis1', 's1'],   "v10b",   "VI_10_B",   1,  19),
    (['vis1', 's1'],   "v11a",   "VI_11_A",   1,  20),
    (['vis1', 's1'],   "v11b",   "VI_11_B",   1,  21),
    (['vis1', 's1'],   "v12a",   "VI_12_A",   1,  22),
    (['vis1', 's1'],   "v12b",   "VI_12_B",   1,  23),
    (['vis1', 's1'],   "v13a",   "VI_13_A",   1,  24),
    (['vis1', 's1'],   "v13b",   "VI_13_B",   1,  25),
    (['vis1', 's1'],   "v14a",   "VI_14_A",   1,  26),
    (['vis1', 's1'],   "v14b",   "VI_14_B",   1,  27),
    (['vis1', 's1'],   "v15a",   "VI_15_A",   1,  28),
    (['vis1', 's1'],   "v15b",   "VI_15_B",   1,  29),
    (['vis1', 's1'],   "v16a",   "VI_16_A",   1,  30),
    (['vis1', 's1'],   "v16b",   "VI_16_B",   1,  31),
    (['vis2', 's2'],   "v17a",   "VI_17_A",   2,   0),
    (['vis2', 's2'],   "v17b",   "VI_17_B",   2,   1),
    (['vis2', 's2'],   "v18a",   "VI_18_A",   2,   2),
    (['vis2', 's2'],   "v18b",   "VI_18_B",   2,   3),
    (['vis2', 's2'],   "v19a",   "VI_19_A",   2,   4),
    (['vis2', 's2'],   "v19b",   "VI_19_B",   2,   5),
    (['vis2', 's2'],   "v20a",   "VI_20_A",   2,   6),
    (['vis2', 's2'],   "v20b",   "VI_20_B",   2,   7),
    (['vis2', 's2'],   "v21a",   "VI_21_A",   2,   8),
    (['vis2', 's2'],   "v21b",   "VI_21_B",   2,   9),
    (['vis2', 's2'],   "v22a",   "VI_22_A",   2,  10),
    (['vis2', 's2'],   "v22b",   "VI_22_B",   2,  11),
    (['vis2', 's2'],   "v23a",   "VI_23_A",   2,  12),
    (['vis2', 's2'],   "v23b",   "VI_23_B",   2,  13),
    (['vis2', 's2'],   "v24a",   "VI_24_A",   2,  14),
    (['vis2', 's2'],   "v24b",   "VI_24_B",   2,  15),
    (['vis2', 's2'],   "v25a",   "VI_25_A",   2,  16),
    (['vis2', 's2'],   "v25b",   "VI_25_B",   2,  17),
    (['vis2', 's2'],   "v26a",   "VI_26_A",   2,  18),
    (['vis2', 's2'],   "v26b",   "VI_26_B",   2,  19),
    (['vis2', 's2'],   "v27a",   "VI_27_A",   2,  20),
    (['vis2', 's2'],   "v27b",   "VI_27_B",   2,  21),
    (['vis2', 's2'],   "v28a",   "VI_28_A",   2,  22),
    (['vis2', 's2'],   "v28b",   "VI_28_B",   2,  23),
    (['vis2', 's2'],   "v29a",   "VI_29_A",   2,  24),
    (['vis2', 's2'],   "v29b",   "VI_29_B",   2,  25),
    (['vis2', 's2'],   "v30a",   "VI_30_A",   2,  26),
    (['vis2', 's2'],   "v30b",   "VI_30_B",   2,  27),
    (['vis2', 's2'],   "v31a",   "VI_31_A",   2,  28),
    (['vis2', 's2'],   "v31b",   "VI_31_B",   2,  29),
    (['vis2', 's2'],   "v32a",   "VI_32_A",   2,  30),
    (['vis2', 's2'],   "v32b",   "VI_32_B",   2,  31),
 
    (['vi1a'],         "v1a",    "VI_1_A",    1,   0),
    (['vi1b'],         "v1b",    "VI_1_B",    1,   1),
    (['vi2a'],         "v2a",    "VI_2_A",    1,   2),
    (['vi2b'],         "v2b",    "VI_2_B",    1,   3),
    (['vi3a'],         "v3a",    "VI_3_A",    1,   4),
    (['vi3b'],         "v3b",    "VI_3_B",    1,   5),
    (['vi4a'],         "v4a",    "VI_4_A",    1,   6),
    (['vi4b'],         "v4b",    "VI_4_B",    1,   7),
    (['vi5a'],         "v5a",    "VI_5_A",    1,   8),
    (['vi5b'],         "v5b",    "VI_5_B",    1,   9),
    (['vi6a'],         "v6a",    "VI_6_A",    1,  10),
    (['vi6b'],         "v6b",    "VI_6_B",    1,  11),
    (['vi7a'],         "v7a",    "VI_7_A",    1,  12),
    (['vi7b'],         "v7b",    "VI_7_B",    1,  13),
    (['vi8a'],         "v8a",    "VI_8_A",    1,  14),
    (['vi8b'],         "v8b",    "VI_8_B",    1,  15),
    (['vi9a'],         "v9a",    "VI_9_A",    1,  16),
    (['vi9b'],         "v9b",    "VI_9_B",    1,  17),
    (['vi10a'],        "v10a",   "VI_10_A",   1,  18),
    (['vi10b'],        "v10b",   "VI_10_B",   1,  19),
    (['vi11a'],        "v11a",   "VI_11_A",   1,  20),
    (['vi11b'],        "v11b",   "VI_11_B",   1,  21),
    (['vi12a'],        "v12a",   "VI_12_A",   1,  22),
    (['vi12b'],        "v12b",   "VI_12_B",   1,  23),
    (['vi13a'],        "v13a",   "VI_13_A",   1,  24),
    (['vi13b'],        "v13b",   "VI_13_B",   1,  25),
    (['vi14a'],        "v14a",   "VI_14_A",   1,  26),
    (['vi14b'],        "v14b",   "VI_14_B",   1,  27),
    (['vi15a'],        "v15a",   "VI_15_A",   1,  28),
    (['vi15b'],        "v15b",   "VI_15_B",   1,  29),
    (['vi16a'],        "v16a",   "VI_16_A",   1,  30),
    (['vi16b'],        "v16b",   "VI_16_B",   1,  31),
    (['vi17a'],        "v17a",   "VI_17_A",   2,   0),
    (['vi17b'],        "v17b",   "VI_17_B",   2,   1),
    (['vi18a'],        "v18a",   "VI_18_A",   2,   2),
    (['vi18b'],        "v18b",   "VI_18_B",   2,   3),
    (['vi19a'],        "v19a",   "VI_19_A",   2,   4),
    (['vi19b'],        "v19b",   "VI_19_B",   2,   5),
    (['vi20a'],        "v20a",   "VI_20_A",   2,   6),
    (['vi20b'],        "v20b",   "VI_20_B",   2,   7),
    (['vi21a'],        "v21a",   "VI_21_A",   2,   8),
    (['vi21b'],        "v21b",   "VI_21_B",   2,   9),
    (['vi22a'],        "v22a",   "VI_22_A",   2,  10),
    (['vi22b'],        "v22b",   "VI_22_B",   2,  11),
    (['vi23a'],        "v23a",   "VI_23_A",   2,  12),
    (['vi23b'],        "v23b",   "VI_23_B",   2,  13),
    (['vi24a'],        "v24a",   "VI_24_A",   2,  14),
    (['vi24b'],        "v24b",   "VI_24_B",   2,  15),
    (['vi25a'],        "v25a",   "VI_25_A",   2,  16),
    (['vi25b'],        "v25b",   "VI_25_B",   2,  17),
    (['vi26a'],        "v26a",   "VI_26_A",   2,  18),
    (['vi26b'],        "v26b",   "VI_26_B",   2,  19),
    (['vi27a'],        "v27a",   "VI_27_A",   2,  20),
    (['vi27b'],        "v27b",   "VI_27_B",   2,  21),
    (['vi28a'],        "v28a",   "VI_28_A",   2,  22),
    (['vi28b'],        "v28b",   "VI_28_B",   2,  23),
    (['vi29a'],        "v29a",   "VI_29_A",   2,  24),
    (['vi29b'],        "v29b",   "VI_29_B",   2,  25),
    (['vi30a'],        "v30a",   "VI_30_A",   2,  26),
    (['vi30b'],        "v30b",   "VI_30_B",   2,  27),
    (['vi31a'],        "v31a",   "VI_31_A",   2,  28),
    (['vi31b'],        "v31b",   "VI_31_B",   2,  29),
    (['vi32a'],        "v32a",   "VI_32_A",   2,  30),
    (['vi32b'],        "v32b",   "VI_32_B",   2,  31),

    (['vis1a', 's1a'],  "v1a",    "VI_1_A",    1,   0),
    (['vis1a', 's1a'],  "v2a",    "VI_2_A",    1,   2),
    (['vis1a', 's1a'],  "v3a",    "VI_3_A",    1,   4),
    (['vis1a', 's1a'],  "v4a",    "VI_4_A",    1,   6),
    (['vis1a', 's1a'],  "v5a",    "VI_5_A",    1,   8),
    (['vis1a', 's1a'],  "v6a",    "VI_6_A",    1,  10),
    (['vis1a', 's1a'],  "v7a",    "VI_7_A",    1,  12),
    (['vis1a', 's1a'],  "v8a",    "VI_8_A",    1,  14),
    (['vis1a', 's1a'],  "v9a",    "VI_9_A",    1,  16),
    (['vis1a', 's1a'],  "v10a",   "VI_10_A",   1,  18),
    (['vis1a', 's1a'],  "v11a",   "VI_11_A",   1,  20),
    (['vis1a', 's1a'],  "v12a",   "VI_12_A",   1,  22),
    (['vis1a', 's1a'],  "v13a",   "VI_13_A",   1,  24),
    (['vis1a', 's1a'],  "v14a",   "VI_14_A",   1,  26),
    (['vis1a', 's1a'],  "v15a",   "VI_15_A",   1,  28),
    (['vis1a', 's1a'],  "v16a",   "VI_16_A",   1,  30),
    (['vis2a', 's2a'],  "v17a",   "VI_17_A",   2,   0),
    (['vis2a', 's2a'],  "v18a",   "VI_18_A",   2,   2),
    (['vis2a', 's2a'],  "v19a",   "VI_19_A",   2,   4),
    (['vis2a', 's2a'],  "v20a",   "VI_20_A",   2,   6),
    (['vis2a', 's2a'],  "v21a",   "VI_21_A",   2,   8),
    (['vis2a', 's2a'],  "v22a",   "VI_22_A",   2,  10),
    (['vis2a', 's2a'],  "v23a",   "VI_23_A",   2,  12),
    (['vis2a', 's2a'],  "v24a",   "VI_24_A",   2,  14),
    (['vis2a', 's2a'],  "v25a",   "VI_25_A",   2,  16),
    (['vis2a', 's2a'],  "v26a",   "VI_26_A",   2,  18),
    (['vis2a', 's2a'],  "v27a",   "VI_27_A",   2,  20),
    (['vis2a', 's2a'],  "v28a",   "VI_28_A",   2,  22),
    (['vis2a', 's2a'],  "v29a",   "VI_29_A",   2,  24),
    (['vis2a', 's2a'],  "v30a",   "VI_30_A",   2,  26),
    (['vis2a', 's2a'],  "v31a",   "VI_31_A",   2,  28),
    (['vis2a', 's2a'],  "v32a",   "VI_32_A",   2,  30),

    (['via', 'alla', 'perchan'],  "v1a",    "VI_1_A",    1,   0),
    (['via', 'alla', 'perchan'],  "v2a",    "VI_2_A",    1,   2),
    (['via', 'alla', 'perchan'],  "v3a",    "VI_3_A",    1,   4),
    (['via', 'alla', 'perchan'],  "v4a",    "VI_4_A",    1,   6),
    (['via', 'alla', 'perchan'],  "v5a",    "VI_5_A",    1,   8),
    (['via', 'alla', 'perchan'],  "v6a",    "VI_6_A",    1,  10),
    (['via', 'alla', 'perchan'],  "v7a",    "VI_7_A",    1,  12),
    (['via', 'alla', 'perchan'],  "v8a",    "VI_8_A",    1,  14),
    (['via', 'alla', 'perchan'],  "v9a",    "VI_9_A",    1,  16),
    (['via', 'alla', 'perchan'],  "v10a",   "VI_10_A",   1,  18),
    (['via', 'alla', 'perchan'],  "v11a",   "VI_11_A",   1,  20),
    (['via', 'alla', 'perchan'],  "v12a",   "VI_12_A",   1,  22),
    (['via', 'alla', 'perchan'],  "v13a",   "VI_13_A",   1,  24),
    (['via', 'alla', 'perchan'],  "v14a",   "VI_14_A",   1,  26),
    (['via', 'alla', 'perchan'],  "v15a",   "VI_15_A",   1,  28),
    (['via', 'alla', 'perchan'],  "v16a",   "VI_16_A",   1,  30),
    (['via', 'alla', 'perchan'],  "v17a",   "VI_17_A",   2,   0),
    (['via', 'alla', 'perchan'],  "v18a",   "VI_18_A",   2,   2),
    (['via', 'alla', 'perchan'],  "v19a",   "VI_19_A",   2,   4),
    (['via', 'alla', 'perchan'],  "v20a",   "VI_20_A",   2,   6),
    (['via', 'alla', 'perchan'],  "v21a",   "VI_21_A",   2,   8),
    (['via', 'alla', 'perchan'],  "v22a",   "VI_22_A",   2,  10),
    (['via', 'alla', 'perchan'],  "v23a",   "VI_23_A",   2,  12),
    (['via', 'alla', 'perchan'],  "v24a",   "VI_24_A",   2,  14),
    (['via', 'alla', 'perchan'],  "v25a",   "VI_25_A",   2,  16),
    (['via', 'alla', 'perchan'],  "v26a",   "VI_26_A",   2,  18),
    (['via', 'alla', 'perchan'],  "v27a",   "VI_27_A",   2,  20),
    (['via', 'alla', 'perchan'],  "v28a",   "VI_28_A",   2,  22),
    (['via', 'alla', 'perchan'],  "v29a",   "VI_29_A",   2,  24),
    (['via', 'alla', 'perchan'],  "v30a",   "VI_30_A",   2,  26),
    (['via', 'alla', 'perchan'],  "v31a",   "VI_31_A",   2,  28),
    (['via', 'alla', 'perchan'],  "v32a",   "VI_32_A",   2,  30),

    #special pin $ for CPIN and pins for segment global access
   ([''],       "$", "Seg0", 0,  None),  # qqq not sure it works correctly
   (['seg'], "seg1", "Seg1", 1,  None),  # qqq not sure it works correctly
   (['seg'], "seg2", "Seg2", 2,  None),  # qqq not sure it works correctly

]

def importPins(pinGroups, instruments):
    slots = []
    allPins = Pins() # pins that are imported in this routine

    supportedInstruments = ["VI100_16", "VI100_32"]
    physicalPins = {}
    for instrument in supportedInstruments:
        for groupNames, pinName, resourceName, segNo, chanNo in pinDefs[instrument]:
            for groupName in groupNames:
                physicalPins[groupName] = Pins()

    #---------------------------------------------------------------------------
    siteNo = 1

    for instrument in instruments:
        # print ("%s, %s" %(instrument, TesterBus.Resource(instrument).listSlots()))
        try:
            for slotName in TesterBus.Resource(instrument).listSlots():
                slotNo = int(slotName[4:])
                slots.append(slotNo)

                for groupNames, pinName, resourceName, segNo, chanNo in pinDefs[instrument]:
                    pin = Pin((pinName.lower(), "Slot%s.%s" % (slotNo, resourceName)), siteNo, slotNo, segNo, chanNo)
                    # print('%s %s %s %s ' %(pin.pinName, pin.resourceName, pin.channelName, pin.site))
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
        resourceSetup = resourceSetup.split("\n")

        # for line in resourceSetup:
        #     # print ("%s" %(line))
        #     matchVI = re.search("Slot(\d+)\.VI_(\d+)(_A|_B) .* (\w+)\.site(\d+)", line)

        #     if matchVI:
        #         # print ("%s" %(line))
        #         slot = int(matchVI.group(1))
        #         if slot in slots:
        #             resourceName = "Slot%s" % (matchVI.group(1)) + ".VI_" + matchVI.group(2) + "_" + matchVI.group(3)
        #             pinName = matchVI.group(4)
        #             site = int(matchVI.group(5))

        #             portType = matchVI.group(3)
        #             seg = (int(matchVI.group(2)) + 15) / 16
        #             chan = (seg - 1) * 32 + {'_A':0, '_B':1}[portType] + (int(matchVI.group(2)) - 1) % 16 * 2

        #             pin = Pin((pinName, resourceName), site, slot, seg, chan)
        #             # print('%s %s %s %s ' %(pin.pinName, pin.resourceName, pin.channelName, pin.site))
        #             userPins.append(pin)
        #             allPins.append(pin)
        for line in resourceSetup:
            # print ("%s" %(line))
            matchVI = re.search('(Slot\d+\.VI_\d+_[A|B])\s+.*', line)

            if matchVI:
                resourceName = matchVI.group(1)
                pinsMatchedInAllPins = [pin for pin in allPins if pin.resourceName == resourceName]
                if (len(pinsMatchedInAllPins)):
                    userPins.append(pinsMatchedInAllPins[0])

    userPins.sort()

    pinGroups.pins.extend(allPins)
    pinGroups.add(allPins)

    for groupName in physicalPins:
        physicalPins[groupName].sort()
        pinGroups.add(groupName, physicalPins[groupName])

    if len(userPins): pinGroups.add(".", userPins)
    else: pinGroups.add(".", pinGroups['p'])

    pinGroups.slots.extend(allPins.slots)
    pinGroups.sites.extend(allPins.sites)
    pinGroups.segs.extend(allPins.segs)
    pinGroups.slots = sorted(set(pinGroups.slots))
    pinGroups.sites = sorted(set(pinGroups.sites))
    pinGroups.segs  = sorted(set(pinGroups.segs))

################################################################################
#
def importGroups(pinGroups, name):
    upgid = TesterBus.CAP.CapArea("UTL.Pgid")
    upgid.setS("Name", name)
    if 'pins' in registry['debug']:
        print ("PinGroup '%s' : Valid = %s, Type = %s, Pgid = %s, " % (name, upgid.getB("Valid"), upgid.getS("Type"), upgid.getI("Pgid"))),
        print ("Elements = %s" % (upgid.getSarray("Elements", 0, 0)))

    pins = upgid.getSarray("Elements", 0, 0)
    pinGroups.add(name, pinGroups[pins])

registry['importPins'] = importPins
registry['importGroups'] = importGroups
