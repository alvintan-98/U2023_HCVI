#!/usr/bin/python3

# Import modules.

import sys, getopt, traceback, os, string, time
from stat import *


#sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

if (latest_build is not None):
    cust_inhouse_phx = os.path.realpath(latest_build + "/../inhouse/python/PHX")
    if (cust_inhouse_phx is not None):
        if (os.path.exists(cust_inhouse_phx)):
            sys.path.append(cust_inhouse_phx)

ltx_inhouse_phx = os.path.realpath("/ltx/../inhouse/python/PHX")
if (ltx_inhouse_phx is not None):
    if (os.path.exists(ltx_inhouse_phx)):
        sys.path.append(ltx_inhouse_phx)

# This trigger is intended for debugging script in offline mode.
# If it is False no connection with CAPserver is needed and
# in this case command input displays on the panel and there is
# no register access.
# If it is True the connection with CAPserver is established and
# instrument register read/write operation works through CAPserver
__processTHCTL = True

#__traceFile = "PythonStackCallLog.txt"
__traceFile = "/dev/null"
__logFile = "BringUpLog.txt"


# To control are we running from GUI
GUImode = False

try :
    import InstrGeneric
except :
    __processTHCTL = False
    traceback.print_exc(file=open(__traceFile,"w"))
    print('CAP server is offline. CPIn Status works in presentation mode.')

if __processTHCTL :
    #import InstrGeneric
    import THCTL  # import the THCTL registers, ** assure path is in PYTHONPATH
    from InstrGeneric import TesterBus # Make testerBus local for access.
    from TesterBus import CAP # Make Cap local for access.

__isError = False
__isWarning = False

# setup THCTL
try:
    __thcRsrc = TesterBus.Resource("PHX_THCTL")
    __thctl0 = __thcRsrc.getFirstRsrcItem().getInstrument()
except:
    print("Can't setup THCTL")
    sys.exit(1)

######################################################
# Interface for GUI

VIdesc = {
    #   Field name
    #PlxIma
    1:  'SW0 To CPU (CPU)', \
    2:  'To other THCTL (IMA)', \
    3:  'To Sw 1 (SW1)', \
    4:  'To Sw 2 (SW2)', \
    #PlxLo
    5:  'Sw 1 To Sw 0 (SW10)', \
    6:  'To Slot 0 (S0)', \
    7:  'To Slot 1 (S1)', \
    8:  'To Slot 2 (S2)', \
    9:  'To Slot 3 (S3)', \
    10:  'To Slot 4 (S4)', \
    11:  'To Slot 5 (S5)', \
    12:  'To Slot 6 (S6)', \
    13:  'To Slot 7 (S7)', \
    14:  'To Slot 8 (S8)', \
    15:  'To Slot 9 (S9)', \
    #PlxUp
    16:  'SW2 To Sw 0 (SW20)', \
    17:  'To Slot 10 (S10)', \
    18:  'To Slot 11 (S11)', \
    19:  'To Slot 12 (S12)', \
    20:  'To Slot 13 (S13)', \
    21:  'To Slot 14 (S14)', \
    22:  'To Slot 15 (S15)', \
    23:  'To Slot 16 (S16)', \
    24:  'To Slot 17 (S17)', \
    25:  'To Slot 18 (S18)', \
    26:  'To Slot 19 (S19)', \
    27:  'To THCTL CPIn (CPI)', \
    28:  'To THCTL SPI Bridge (SPI)' }

VIvalue = {
           #Speed Gbps, Active Lanes, Corr, Non-Fatal, Fatal, Unsp-Rqst

           #PlxIma
           1: ['-', '-', '-', '-', '-', '-'], \
           2: ['-', '-', '-', '-', '-', '-'], \
           3: ['-', '-', '-', '-', '-', '-'], \
           4: ['-', '-', '-', '-', '-', '-'], \
           #PlxLo
           5: ['-', '-', '-', '-', '-', '-'], \
           6: ['-', '-', '-', '-', '-', '-'], \
           7: ['-', '-', '-', '-', '-', '-'], \
           8: ['-', '-', '-', '-', '-', '-'], \
           9: ['-', '-', '-', '-', '-', '-'], \
           10: ['-', '-', '-', '-', '-', '-'], \
           11: ['-', '-', '-', '-', '-', '-'], \
           12: ['-', '-', '-', '-', '-', '-'], \
           13: ['-', '-', '-', '-', '-', '-'], \
           14: ['-', '-', '-', '-', '-', '-'], \
           15: ['-', '-', '-', '-', '-', '-'], \
           #PlxUp
           16: ['-', '-', '-', '-', '-', '-'], \
           17: ['-', '-', '-', '-', '-', '-'], \
           18: ['-', '-', '-', '-', '-', '-'], \
           19: ['-', '-', '-', '-', '-', '-'], \
           20: ['-', '-', '-', '-', '-', '-'], \
           21: ['-', '-', '-', '-', '-', '-'], \
           22: ['-', '-', '-', '-', '-', '-'], \
           23: ['-', '-', '-', '-', '-', '-'], \
           24: ['-', '-', '-', '-', '-', '-'], \
           25: ['-', '-', '-', '-', '-', '-'], \
           26: ['-', '-', '-', '-', '-', '-'], \
           27: ['-', '-', '-', '-', '-', '-'], \
           28: ['-', '-', '-', '-', '-', '-'] }

Switches = {0:"PlxIma", 1:"PlxLo", 2:"PlxUp"}

Ports = [
  # 'ident' : [port, index(index of VIvalue)]
  #PlxIma
  {'cpu': [0, 1], 'ima' : [4, 2], 'sw1' : [16, 3], 'sw2' : [20, 4] },
  #PlxLo
  {'sw10': [20, 5], 's0': [2, 6], 's1': [3, 7], 's2': [4, 8], 's3': [5, 9],
   's4': [6, 10], 's5': [7, 11], 's6': [16, 12], 's7': [17, 13], 's8': [18, 14], 's9': [19, 15] },
  #PlxUp
  {'sw20': [20, 16], 's10': [0, 17], 's11': [1, 18], 's12': [2, 19], 's13': [3, 20], 's14': [4, 21],
   's15': [5, 22], 's16': [6, 23], 's17': [7, 24], 's18': [16, 25], 's19': [17, 26], 'cpi': [18, 27], 'spi': [19, 28]},
  ]

speed_values = {
    0x1  : '2.5',
    0x2  : '5.0'
}

active_lanes = {
    0x1  : '1',
    0x2  : '2',
    0x4  : '4',
    0x8  : '8',
    0x10 : '16'
}

# Register 13-27. 70h Device Status and Control (All Ports)
DEV_STAT_AND_CNTRL_ADDRESS = 0x70

DEV_STAT_AND_CNTRL_MASK = 0x000f0000
DEV_STAT_AND_CNTRL_OFFSET = 16

# Register 13-29. 78h Link Status and Control (All Ports)
LINK_STAT_AND_CNTRL_ADDRESS = 0x78

LINK_STAT_AND_CNTRL_SPEED_MASK = 0x000f0000
LINK_STAT_AND_CNTRL_SPEED_OFFSET = 16

LINK_STAT_AND_CNTRL_ACTIVE_LANES_MASK = 0x03f00000
LINK_STAT_AND_CNTRL_ACTIVE_LANES_OFFSET = 20

# Register 13-88. 248h Port Receiver Error Counter
PORT_RCV_ERROR_CNT_ADDRESS = 0x248

#===========================================================================
def updateAllData():
    fill_PerPortErrFlags()
    fill_SpeedValues()
    fill_ActiveLanes()

#===========================================================================
def writePlxPortReg(value, switch, port, reg, mask, offset = 0):
    # Plx8664 IMA switch (port0=CPU, Port4=ImaLink, Port16=LowerSlots, Port20=UpperSlots)
    plxReg = TesterBus.Register()
    plxReg.setRegisterBus(__thctl0.getRegisterBus(Switches[switch]))

    reg = port*4096 + reg
    read_value = plxReg.read(reg)

    value = (read_value & (~mask)) | (value << offset)

    #plxReg.write(port*4096 + reg, value)
    plxReg.write(reg, value)

    #print ('Write > switch: ', Switches[switch], ' port: ', port, ' reg: ', hex(reg), ' value: ', hex(value))

#===========================================================================
def readPlxPortReg(switch, port, reg, mask, offset = 0):
    # Plx8664 IMA switch (port0=CPU, Port4=ImaLink, Port16=LowerSlots, Port20=UpperSlots)
    plxReg = TesterBus.Register()
    plxReg.setRegisterBus(__thctl0.getRegisterBus(Switches[switch]))

    reg = port*4096 + reg
    value = plxReg.read(reg)

    value = ((value & mask) >> offset)

    #print ('Read > switch: ', Switches[switch], ' port: ', port, ' reg: ', hex(reg), ' value: ', value)
    return value

#===========================================================================
def getErrStatus(flag, mask):
    if( (flag & mask) == 0 ):
        return '-'

    return 'X'
#===========================================================================
def fill_PerPortErrFlags():
    #print ('fill_PerPortErrFlags()')
    for switch in range(3):
        for port in list(Ports[switch].values()):
            flags = readPlxPortReg(switch, port[0],
                                   DEV_STAT_AND_CNTRL_ADDRESS,
                                   DEV_STAT_AND_CNTRL_MASK,
                                   DEV_STAT_AND_CNTRL_OFFSET)

            VIvalue[port[1]][2] = getErrStatus(flags, 0x1) # Corr: b0001
            VIvalue[port[1]][3] = getErrStatus(flags, 0x2) # Non-Fatal: b0010
            VIvalue[port[1]][4] = getErrStatus(flags, 0x4) # Fatal: b0100
            VIvalue[port[1]][5] = getErrStatus(flags, 0x8) # Unsp-Req: b1000

    return True

#===========================================================================
def reset_AllPerPortErrFlags():
    #print ('reset_AllPerPortErrFlags()')

    for switch in range(3):
        for port in list(Ports[switch].values()):
            writePlxPortReg(0xf, switch, port[0],
                            DEV_STAT_AND_CNTRL_ADDRESS,
                            DEV_STAT_AND_CNTRL_MASK,
                            DEV_STAT_AND_CNTRL_OFFSET)

    return fill_PerPortErrFlags()

#===========================================================================
def reset_PerPortErrFlags(switch, dest):
    #print ('reset_PerPortErrFlags(switch, dest): ', switch, dest)

    for sw in range(len(Switches)):
        if(Switches[sw] == switch):
            break

    for i in dest:
        port = Ports[sw][i]
        writePlxPortReg(0xf, sw, port[0],
                        DEV_STAT_AND_CNTRL_ADDRESS,
                        DEV_STAT_AND_CNTRL_MASK,
                        DEV_STAT_AND_CNTRL_OFFSET)

        flags = readPlxPortReg(sw, port[0],
                               DEV_STAT_AND_CNTRL_ADDRESS,
                               DEV_STAT_AND_CNTRL_MASK,
                               DEV_STAT_AND_CNTRL_OFFSET)

        VIvalue[port[1]][2] = getErrStatus(flags, 0x1) # Corr: b0001
        VIvalue[port[1]][3] = getErrStatus(flags, 0x2) # Non-Fatal: b0010
        VIvalue[port[1]][4] = getErrStatus(flags, 0x4) # Fatal: b0100
        VIvalue[port[1]][5] = getErrStatus(flags, 0x8) # Unsp-Req: b1000

    return True

#===========================================================================
def fill_SpeedValues():
    #print ('fill_SpeedValues()')

    for switch in range(3):
        for port in list(Ports[switch].values()):
            ret = readPlxPortReg(switch, port[0],
                                 LINK_STAT_AND_CNTRL_ADDRESS,
                                 LINK_STAT_AND_CNTRL_SPEED_MASK,
                                 LINK_STAT_AND_CNTRL_SPEED_OFFSET)
            if(ret in speed_values):
                VIvalue[port[1]][0] = speed_values[ret]
            else:
                VIvalue[port[1]][0] = '-'

    return True

#===========================================================================
def fill_ActiveLanes():
    #print ('fill_ActiveLanes()')

    for switch in range(3):
        for port in list(Ports[switch].values()):
            ret = readPlxPortReg(switch, port[0],
                                 LINK_STAT_AND_CNTRL_ADDRESS,
                                 LINK_STAT_AND_CNTRL_ACTIVE_LANES_MASK,
                                 LINK_STAT_AND_CNTRL_ACTIVE_LANES_OFFSET)
            if(ret in active_lanes):
                VIvalue[port[1]][1] = active_lanes[ret]
            else:
                VIvalue[port[1]][1] = '-'

    return True

