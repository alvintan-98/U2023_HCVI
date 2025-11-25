#!/usr/bin/python3
import sys, os
from time import sleep
_SLEEP_TIME_ = 0.01
try:
    sys.path.append(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    import WDSP_DIG
    from WDSP_DIG import SEG1
    globals()["SAIL"] = SEG1.SAIL
    globals()["CPIN"] = SEG1.CPIN

except Exception as e:
    print ("in user recipe file WDSP_DIG register definition import failed: %s" % (e))
    sys.exit()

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
        print (("Can't import InstrGeneric,TesterBus. Program exits."), end=' ')
        sys.exit()

### DO NOT MODIFY ANYTHING ABOVE THIS LINE ###

_GLOBAL_SOFT_RESET_CTRL = 0x000;
_GLOBAL_REQUEST_MODE_CTRL_ = 0x0001
_GLOBAL_ENABLE_CTRL_0_ = 0x0003
_GLOBAL_ENABLE_CTRL_1_ = 0x0004
_CLK_IN_0_IN_BUFFER_CTRL_ = 0x000a
_PULSE_GEN_CTRL_ = 0x005a
_SYNC_CTRL_ = 0x005b
_SYSREF_TIMER_CTRL_0_ = 0x005c
_SYSREF_TIMER_CTRL_1_ = 0x005d
_CLK_IN_CTRL_ = 0x0064
_BIAS_SETTINGS_LOW_POWER_ = 0x009f
_BIAS_SETTINGS_HIGH_POWER_ = 0x00a0
_CH_0_OUT_CTRL_0_ = 0x00c8
_CH_0_OUT_CTRL_1_ = 0x00c9
_CH_0_OUT_CTRL_2_ = 0x00ca
_CH_0_OUT_CTRL_7_ = 0x00cf
_CH_0_OUT_CTRL_8_ = 0x00d0
_CH_1_OUT_CTRL_0_ = 0x00d2
_CH_1_OUT_CTRL_1_ = 0x00d3
_CH_1_OUT_CTRL_2_ = 0x00d4
_CH_1_OUT_CTRL_3_ = 0x00d5
_CH_1_OUT_CTRL_7_ = 0x00d9
_CH_1_OUT_CTRL_8_ = 0x00da
_CH_2_OUT_CTRL_0_ = 0x00dc
_CH_2_OUT_CTRL_1_ = 0x00dd
_CH_2_OUT_CTRL_2_ = 0x00de
_CH_2_OUT_CTRL_7_ = 0x00e3
_CH_2_OUT_CTRL_8_ = 0x00e4
_CH_3_OUT_CTRL_0_ = 0x00e6
_CH_3_OUT_CTRL_1_ = 0x00e7
_CH_3_OUT_CTRL_2_ = 0x00e8
_CH_3_OUT_CTRL_7_ = 0x00ed
_CH_3_OUT_CTRL_8_ = 0x00ee
_CH_4_OUT_CTRL_0_ = 0x00f0
_CH_4_OUT_CTRL_1_ = 0x00f1
_CH_4_OUT_CTRL_2_ = 0x00f2
_CH_4_OUT_CTRL_7_ = 0x00f7
_CH_4_OUT_CTRL_8_ = 0x00f8
_CH_5_OUT_CTRL_0_ = 0x00fa
_CH_5_OUT_CTRL_1_ = 0x00fb
_CH_5_OUT_CTRL_2_ = 0x00fc
_CH_5_OUT_CTRL_7_ = 0x0101
_CH_5_OUT_CTRL_8_ = 0x0102
_CH_6_OUT_CTRL_0_ = 0x0104
_CH_6_OUT_CTRL_1_ = 0x0105
_CH_6_OUT_CTRL_2_ = 0x0106
_CH_6_OUT_CTRL_7_ = 0x010B
_CH_6_OUT_CTRL_8_ = 0x010C
_CH_7_OUT_CTRL_0_ = 0x010e
_CH_7_OUT_CTRL_1_ = 0x010f
_CH_7_OUT_CTRL_2_ = 0x0110
_CH_7_OUT_CTRL_7_ = 0x0115
_CH_7_OUT_CTRL_8_ = 0x0116
_CH_8_OUT_CTRL_0_ = 0x0118
_CH_8_OUT_CTRL_1_ = 0x0119
_CH_8_OUT_CTRL_2_ = 0x011a
_CH_8_OUT_CTRL_7_ = 0x011F
_CH_8_OUT_CTRL_8_ = 0x0120
_CH_9_OUT_CTRL_0_ = 0x0122
_CH_9_OUT_CTRL_1_ = 0x0123
_CH_9_OUT_CTRL_2_ = 0x0124
_CH_9_OUT_CTRL_7_ = 0x0129
_CH_9_OUT_CTRL_8_ = 0x012A
_CH_10_OUT_CTRL_0_ = 0x012c
_CH_10_OUT_CTRL_1_ = 0x012d
_CH_10_OUT_CTRL_2_ = 0x012e
_CH_10_OUT_CTRL_7_ = 0x0133
_CH_10_OUT_CTRL_8_ = 0x0134
_CH_11_OUT_CTRL_0_ = 0x0136
_CH_11_OUT_CTRL_1_ = 0x0137
_CH_11_OUT_CTRL_2_ = 0x0138
_CH_11_OUT_CTRL_7_ = 0x013D
_CH_11_OUT_CTRL_8_ = 0x013E
_CH_12_OUT_CTRL_0_ = 0x0140
_CH_12_OUT_CTRL_1_ = 0x0141
_CH_12_OUT_CTRL_2_ = 0x0142
_CH_12_OUT_CTRL_7_ = 0x0147
_CH_12_OUT_CTRL_8_ = 0x0148
_CH_13_OUT_CTRL_0_ = 0x014a
_CH_13_OUT_CTRL_1_ = 0x014b
_CH_13_OUT_CTRL_2_ = 0x014c
_CH_13_OUT_CTRL_7_ = 0x0151
_CH_13_OUT_CTRL_8_ = 0x0152
    
def setRegisterBus(slot, seg):
    return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg))

def getRegister():
    return TesterBus.Register()

def getDigHmc(slot):
    return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("DigClkBus")

def _getDigHmc(slot = 13):
    _regDigHmc = getRegister()
    _regDigHmc.setRegisterBus(getDigHmc(slot))
    return _regDigHmc

@staticmethod
def _doImports():
    findpath("dig_reset.py")
    global dig_reset
    from . import dig_reset
    print()


def reseed(regs, slot):
    hmc = regs['hmc']
    hmc = _getDigHmc(slot)
    print ("HMC reseed")

    hmc.write(_GLOBAL_ENABLE_CTRL_0_, 0x14)	# turn on sysref timer

    hmc.write(_GLOBAL_REQUEST_MODE_CTRL_, 0xC0)  # changed to 0xC0 because also want bit6
    hmc.write(_GLOBAL_REQUEST_MODE_CTRL_, 0x40)

    sleep(0.005) # needs at least 3ms even though data sheet says 16us
    return True


def sysref(regs, slot):
    hmc = regs['hmc']
    hmc = _getDigHmc(slot)
    print ("Enter HMC sysref")
    from . import dig_reset

    hmc.write(_GLOBAL_REQUEST_MODE_CTRL_, 0x44)  # changed to 0x44 because also want bit6
    hmc.write(_GLOBAL_REQUEST_MODE_CTRL_, 0x40)
    hmc.write(_GLOBAL_ENABLE_CTRL_0_, 0x10)	# turn off sysref timer
    print ("Exit HMC sysref")
    return True


def entimer(regs, slot):
    hmc = regs['hmc']
    hmc = _getDigHmc(slot)
    print ("HMC entimer")
    from . import dig_reset

    hmc.write(_GLOBAL_ENABLE_CTRL_0_, 0x14)	# turn on sysref timer
    sleep(0.0001) # 100us
    return True


def chgDivRatios(slot, regs, fpga, adcsys, fpgasys, sysref):
    hmc = regs['hmc']
    print ("HMC change ratios")

    hmc.write(_CH_6_OUT_CTRL_1_, fpga)
    hmc.write(_CH_11_OUT_CTRL_2_, adcsys)
    hmc.write(_CH_7_OUT_CTRL_2_, fpgasys)
    hmc.write(_CH_4_OUT_CTRL_1_, fpga)
    hmc.write(_CH_13_OUT_CTRL_2_, adcsys)
    hmc.write(_CH_5_OUT_CTRL_2_, fpgasys)
    hmc.write(_SYSREF_TIMER_CTRL_1_, sysref)
    return True


# dig_reset(params):
def dig_reset(slot, regs):
    #try:
    if (1):
        print ("Starting HMC dig_reset")
        digHmcReg = regs['hmc']
        digHmcReg = _getDigHmc(slot)

# Please keep this comment about traceability of the information up to date.
# Initialize clock buffer (HMC7043) as per date stamp 2019-09-26 20:28:44 for WDSP.
# of pdeng.ltx.com/projects/swordfish/phase3-design/HW-Analog./HMC7043wdsp.xlsx
        # Step 1 : Issue Soft Reset
        digHmcReg.write(_GLOBAL_SOFT_RESET_CTRL, 0x01) # Global soft reset assert
        digHmcReg.write(_GLOBAL_SOFT_RESET_CTRL, 0x00) # Global soft reset release

        # Step 2 : Turn On Outputs early to prevent clock balance, which wipe out
        digHmcReg.write(_CH_0_OUT_CTRL_0_, 0x90)  # disabled
        digHmcReg.write(_CH_1_OUT_CTRL_0_, 0x90)  # disabled
        digHmcReg.write(_CH_2_OUT_CTRL_0_, 0x90)  # disabled
        digHmcReg.write(_CH_3_OUT_CTRL_0_, 0x90)  # disabled
        digHmcReg.write(_CH_4_OUT_CTRL_0_, 0xD1)  # enable outputs to prevent balance
        digHmcReg.write(_CH_5_OUT_CTRL_0_, 0xDD)  # enable outputs to prevent balance
        digHmcReg.write(_CH_6_OUT_CTRL_0_, 0xD1)  # enable outputs to prevent balance
        digHmcReg.write(_CH_7_OUT_CTRL_0_, 0xDD)  # enable outputs to prevent balance
        digHmcReg.write(_CH_8_OUT_CTRL_0_, 0x90)  # disabled
        digHmcReg.write(_CH_9_OUT_CTRL_0_, 0x90)  # disabled
        digHmcReg.write(_CH_10_OUT_CTRL_0_, 0x91)  # enable outputs to prevent balance
        digHmcReg.write(_CH_11_OUT_CTRL_0_, 0xDD)  # enable outputs to prevent balance
        digHmcReg.write(_CH_12_OUT_CTRL_0_, 0x91)  # enable outputs to prevent balance
        digHmcReg.write(_CH_13_OUT_CTRL_0_, 0xDD)  # enable outputs to prevent balance

        # Step 3 : Initialize registers
        digHmcReg.write(_GLOBAL_REQUEST_MODE_CTRL_, 0x40)
        digHmcReg.write(_GLOBAL_ENABLE_CTRL_0_, 0x14) # Global enable control : no RF reseed since only 1 HMC7043 ; enable sysref timer by default
        digHmcReg.write(_GLOBAL_ENABLE_CTRL_1_, 0x6C)  # enable all pairs
        digHmcReg.write(_CLK_IN_0_IN_BUFFER_CTRL_, 0x03)
        digHmcReg.write(_PULSE_GEN_CTRL_, 0x03)
        digHmcReg.write(_SYNC_CTRL_, 0x0)
        digHmcReg.write(_SYSREF_TIMER_CTRL_0_, 0x0)
        digHmcReg.write(_SYSREF_TIMER_CTRL_1_, 0x0C)
        digHmcReg.write(_CLK_IN_CTRL_, 0x0)
        digHmcReg.write(_BIAS_SETTINGS_LOW_POWER_, 0x4d)
        digHmcReg.write(_BIAS_SETTINGS_HIGH_POWER_, 0xdf)
        digHmcReg.write(_CH_4_OUT_CTRL_1_, 0x08)
        digHmcReg.write(_CH_4_OUT_CTRL_2_, 0x0)
        digHmcReg.write(_CH_4_OUT_CTRL_8_, 0x09)
        digHmcReg.write(_CH_5_OUT_CTRL_1_, 0x0)
        digHmcReg.write(_CH_5_OUT_CTRL_2_, 0x0C)
        digHmcReg.write(_CH_5_OUT_CTRL_8_, 0x89)
        digHmcReg.write(_CH_6_OUT_CTRL_1_, 0x08)
        digHmcReg.write(_CH_6_OUT_CTRL_2_, 0x0)
        digHmcReg.write(_CH_6_OUT_CTRL_8_, 0x09)
        digHmcReg.write(_CH_7_OUT_CTRL_1_, 0x0)
        digHmcReg.write(_CH_7_OUT_CTRL_2_, 0x0C)
        digHmcReg.write(_CH_7_OUT_CTRL_8_, 0x89)
        digHmcReg.write(_CH_10_OUT_CTRL_1_, 0x0)
        digHmcReg.write(_CH_10_OUT_CTRL_7_, 0x03)
        digHmcReg.write(_CH_10_OUT_CTRL_8_, 0x09)
        digHmcReg.write(_CH_11_OUT_CTRL_1_, 0x0)
        digHmcReg.write(_CH_11_OUT_CTRL_2_, 0x0C)
        digHmcReg.write(_CH_11_OUT_CTRL_7_, 0x01)
        digHmcReg.write(_CH_11_OUT_CTRL_8_, 0x89)
        digHmcReg.write(_CH_12_OUT_CTRL_1_, 0x0)
        digHmcReg.write(_CH_12_OUT_CTRL_7_, 0x03)
        digHmcReg.write(_CH_12_OUT_CTRL_8_, 0x09)
        digHmcReg.write(_CH_13_OUT_CTRL_1_, 0x0)
        digHmcReg.write(_CH_13_OUT_CTRL_2_, 0x0C)
        digHmcReg.write(_CH_13_OUT_CTRL_7_, 0x01)
        digHmcReg.write(_CH_13_OUT_CTRL_8_, 0x89)
        set_of_ctrl_regs = (_CH_0_OUT_CTRL_0_,
                            _CH_1_OUT_CTRL_0_,
                            _CH_2_OUT_CTRL_0_,
                            _CH_3_OUT_CTRL_0_,
                            _CH_8_OUT_CTRL_0_,
                            _CH_9_OUT_CTRL_0_)
        for addr in set_of_ctrl_regs:
            digHmcReg.write(addr, 0x90)  # config for undivided clk but disabled

        digHmcReg.write(_CH_0_OUT_CTRL_7_, 0x03)  # config for undivided clk but disabled
        digHmcReg.write(_CH_1_OUT_CTRL_7_, 0x03)
        digHmcReg.write(_CH_2_OUT_CTRL_7_, 0x03)
        digHmcReg.write(_CH_3_OUT_CTRL_7_, 0x03)
        digHmcReg.write(_CH_8_OUT_CTRL_7_, 0x03)
        digHmcReg.write(_CH_9_OUT_CTRL_7_, 0x03)
        
        digHmcReg.write(_CH_0_OUT_CTRL_8_, 0x09)  # config for LVPECL
        digHmcReg.write(_CH_1_OUT_CTRL_8_, 0x09)
        digHmcReg.write(_CH_2_OUT_CTRL_8_, 0x09)
        digHmcReg.write(_CH_3_OUT_CTRL_8_, 0x09)
        digHmcReg.write(_CH_8_OUT_CTRL_8_, 0x09)
        digHmcReg.write(_CH_9_OUT_CTRL_8_, 0x09)

        # Step 4 : Reseed Dividers
        digHmcReg.write(_GLOBAL_REQUEST_MODE_CTRL_, 0xC0)
        digHmcReg.write(_GLOBAL_REQUEST_MODE_CTRL_, 0x40) # Global request & mode control byte 0 : set high performance mode
            

#    except Exception as e:
#        print ("User code generated an exception: %s" % (str(e)))
#        return False
    print ("Finished HMC dig_reset")
    return True

# dig_jesd_reset(params):
def dig_jesd_reset(regs):
    _JESD_STARTUP_CTRL_ = 0x1228
    _JESD_PLL_CAL_ = 0x1222
    _JESD_LOL_CTRL_ = 0x1262
    print ("Starting HMC dig_jesd_reset")
    try:
        #print ("User code goes here for dig_jesd_reset")
        #digHmcReg = regs['hmc']
        #regA = regs['fpga']
        adc = regs['adc']
        adc.write(_JESD_STARTUP_CTRL_, 0x4f)
        adc.write(_JESD_STARTUP_CTRL_, 0x0f)
        adc.write(_JESD_PLL_CAL_, 0x0)
        adc.write(_JESD_PLL_CAL_, 0x04)
        adc.write(_JESD_PLL_CAL_, 0x0)
        adc.write(_JESD_LOL_CTRL_, 0x80)
        adc.write(_JESD_LOL_CTRL_, 0x0)

    except Exception as e:
        print ("User code generated an exception: %s" % (str(e)))
        return False
    print ("Finished HMC dig_jesd_reset")
    return True
