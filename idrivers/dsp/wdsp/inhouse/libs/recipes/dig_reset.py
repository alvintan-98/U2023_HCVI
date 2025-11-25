#!/usr/bin/python3
import sys, os
from time import sleep

#from ..cp.regfile import getRegister
#from  ..cp.tbus import TesterBus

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

def getRegister():
    return TesterBus.Register()
    
def setRegisterBus(slot, seg):
    return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg))
    
def getDigAdcChan(slot, chan):
    return TesterBus.Resource("Slot%s.DIGADC_%s" % (slot, chan))
    
# Resources <SLOT>.DIGADC_n start at 1, correct for this
def _getDigAdcChan(slot, chan):
    _regDigAdc = getRegister()
    _regDigAdc.setResource(getDigAdcChan(slot,chan))
    return _regDigAdc
    
def _getSailboat(slot = 13, seg = 1):
    _regSailboat = getRegister()
    _regSailboat.setResource(setRegisterBus(slot, seg).getBusResourceGroup())
    return _regSailboat

try:
    sys.path.append(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    import WDSP_DIG
    from WDSP_DIG import SEG1
    globals()["SAIL"] = SEG1.SAIL
    globals()["CPIN"] = SEG1.CPIN

except Exception as e:
        print ("%s" %e)
        sys.exit()
### DO NOT MODIFY ANYTHING ABOVE THIS LINE ###

_SPI_SOFT_RESET_ = 0x0
_SPI_CONFIG_B_   = 0x0001
_CHIP_CONFIG_ = 0x2
_XFER_FIR_COEFF_ = 0x0F
_SYSREF_CTRL_1_  = 0x0120
_SYSREF_CTRL_2_  = 0x0121
_PLL_CAL_ = 0x1222
_PLL_STARTUP_CTRL_ = 0x1228
_PLL_LOL_ = 0x1262
_IN_FULL_SCALE_LOCAL_ = 0x1910
_DC_OFF_CAL_CTRL_1_LOCAL_ = 0x0701
_DC_OFF_CAL_CTRL_2_LOCAL_ = 0x073b
_SYSREF_STATUS_1_ = 0x0128
_SYSREF_STATUS_3_ = 0x012a
_CHIP_MODE_ = 0x0200
_CHIP_DECIMATION_MODE_ = 0x0201

_JESD_LINK_CTRL_1_ = 0x0571

_DDC_SYNC_CTRL_ = 0x0300
_DDC_0_CTRL_ = 0x0310
_DDC_1_CTRL_ = 0x0330
_PLL_CTRL_ = 0x056e
_PLL_LOCK_ = 0x80
_PLL_STAT_ = 0x056f

_JESD_LANES_ = 0x058b
_JESD_FRAMES_ = 0x058c
_JESD_M_ = 0x058e
_SERD_INV = 0x5BF
_FIR_FILT_CTRL_ = 0x0df8
_FIR_FILT_X_COEFF_0_ = 0x0e00
_FIR_FILT_X_COEFF_1_ =0x0e01
_FIR_FILT_PWR_UPDOWN_ = 0x20d8 # Hidden register

_FPGA_JESD_RESET_ = 0x004
_ILA_SUPPORT_ = 0x08
_FPGA_JESD_SCRAMBLING_ = 0x00c
_SYSREF_HANDLING_ = 0x010
_ILAS_MULTIFRAME_ = 0x014
_NO_TEST_MODE_ = 0x018
_FPGA_JESD_FRAMES_ = 0x020
_FPGA_JESD_MULTIFRAMES_ = 0x024
_FPGA_LANE_MASK_ = 0x028
_FPGA_SUBCLASS_MODE_ = 0x02c
_OUT_OVERRANGE_CLEAR_ = 0x562;

_SLEEP_TIME_ = 0.0001 # 0.1ms
_SLEEP_TIME_10US_ = 0.00001 # 10 us

_SYSREF_SETUP_ = {0x00: -27, 0x01: -26, 0x02: -25, 0x03: -24, 0x04: -23, 0x05: -22,
       0x06: -21, 0x07: -20, 0x08: -12, 0x18: -11, 0x28: -10, 0x38:  -9, 0x48:  -8,
       0x58:  -7, 0x68:  -6, 0x78:  -5, 0x88:  -4, 0x89:  -3, 0x8a:  -2, 0x8b:  -1,
       0x8c:   0, 0x8d:   1, 0x8e:   2, 0x8f:   3, 0x80:  11, 0x90:  20, 0xa0:  21,
       0xb0:  22, 0xc0:  23, 0xd0:  24, 0xe0:  25, 0xf0:  26}

def writeToInternalJesd(reg, addr, value):
    reg.write(SAIL.DIG_JESD_INTREG_P, addr)
    reg.write(SAIL.DIG_JESD_INTREG, value)
    pass

def readFromInternalJesd(reg, addr):
    reg.write(SAIL.DIG_JESD_INTREG_P, addr)
    return reg.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL

# Write to DIG_JESD_PHY_DAT hydrant (using AXI-Lite interface to JESD RX PHY IP)
def writeToPhyJesd(reg, addr, value):
    reg.write(SAIL.DIG_JESD_PHY_DAT_P, addr)
    reg.write(SAIL.DIG_JESD_PHY_DAT, value)
    pass

# Read from DIG_JESD_PHY_DAT hydrant (using AXI-Lite interface to JESD RX PHY IP)
def readFromPhyJesd(reg, addr):
    reg.write(SAIL.DIG_JESD_PHY_DAT_P, addr)
    return reg.read(SAIL.DIG_JESD_PHY_DAT) & SAIL.DIG_JESD_PHY_DAT_VAL

# Write to QPLL registers in GTHE4_COMMON register space (Table C-1 in UG576), using DRP mailbox access
def drpWriteCmn(reg, drpAddr, drpData):
   writeToPhyJesd(reg, 0x108, drpData)
   writeToPhyJesd(reg, 0x104, drpAddr | 0x80000000)

# Read from QPLL registers in GTHE4_COMMON register space (Table C-1 in UG576), using DRP mailbox access
def drpReadCmn(reg, drpAddr):
   writeToPhyJesd(reg, 0x104, drpAddr | 0x40000000)
   drpRead = readFromPhyJesd(reg, 0x10C) & 0xffffffff
   return drpRead

# Write to PLL registers in GTHE4_CHANNEL register space (Table C-2 in UG576), using DRP mailbox access
def drpWriteXcvr(reg, drpAddr, drpData):
   writeToPhyJesd(reg, 0x208, drpData)
   writeToPhyJesd(reg, 0x204, drpAddr | 0x80000000)

# Read from PLL registers in GTHE4_CHANNEL register space (Table C-2 in UG576), using DRP mailbox access
def drpReadXcvr(reg, drpAddr):
   writeToPhyJesd(reg, 0x204, drpAddr | 0x40000000)
   drpRead = readFromPhyJesd(reg, 0x20C) & 0xffffffff
   return drpRead

def pwrupdn(reg):
    print ("pwrupdn" )
    # Power up QPLL0 (in common ckt)
    for common_num in range(2):
        writeToPhyJesd(reg, 0x20,common_num)	# Common0 select
        writeToPhyJesd(reg, 0x304,0)		# pwr up QPLL0

    # Power down TX (in transceiver channels)
    for xcvr_num in range(8):
        writeToPhyJesd(reg, 0x24,  xcvr_num)	# Transceiver select
        writeToPhyJesd(reg, 0x408,1)		# power down CPLL
        writeToPhyJesd(reg, 0x504, 0x3)		# Power down TX transceiver

def setPLL(reg):
    print ("setPLL" )
    writeToPhyJesd(reg, 0x410,2)			# Select QPLL1
    for common_num in range(2):
        writeToPhyJesd(reg, 0x20,  common_num)
        rmw = drpReadCmn(reg, 0x14)			# read QPLL0 N
        drpWriteCmn(reg, 0x14, (rmw & 0xff00) | 78)	# set QPLL0 N=80 (through DRP write data reg) 
        rmw = drpReadCmn(reg, 0x94)			# read QPLL1 N
        drpWriteCmn(reg, 0x94, (rmw & 0xff00) | 38)	# set QPLL1 N=40 (through DRP write data reg) 
        rmw = drpReadCmn(reg, drpAddr=0x18)		# read QPLL0 M
        drpWriteCmn(reg, 0x18, (rmw & 0xf07f) | 16<<7)	# set QPLL0 M=1 (through DRP write data reg)
        rmw = drpReadCmn(reg, drpAddr=0x98)		# read QPLL1 M
        drpWriteCmn(reg, 0x98, (rmw & 0xf07f) | 16<<7)	# set QPLL1 M =1(through DRP write data reg)
    reg63 = []
    for xcvr_num in range(8):
        writeToPhyJesd(reg, 0x24,  xcvr_num)	# Transceiver select
        reg63.append(drpReadXcvr(reg, 0x63))
        drpWriteXcvr(reg, 0x63, (reg63[xcvr_num] & 0xfff8) | 0)
    return reg63

def checkSync(regs, slot):
    regA = regs['fpgaS1']
    regB = regs['fpgaS2']
    adcS1 = regs['adcS1']
    adcS2 = regs['adcS2']
    adcS3 = regs['adcS3']
    adcS4 = regs['adcS4']
    adc = [adcS1, adcS2, adcS3, adcS4]
    reg = [regA, regB]
    reg38Stat = []
    reg1cStat = []
    reg3cStat = []
    for i in range(len(reg)):
        regSail = _getSailboat(slot, i+1)
        reg38Stat.append(readFromInternalJesd(regSail, 0x38))
        readFromInternalJesd(regSail, 0x1C)
        sleep(_SLEEP_TIME_10US_)
        reg1cStat.append(readFromInternalJesd(regSail, 0x1C))
        reg3cStat.append(readFromInternalJesd(regSail, 0x3C))
    return (True, reg38Stat, reg1cStat, reg3cStat)

def sync(regs, slot):
    print ("Starting sync")
    hmc = regs['hmc']
    regA = regs['fpgaS1']
    regB = regs['fpgaS2']
    adcS1 = regs['adcS1']
    adcS2 = regs['adcS2']
    adcS3 = regs['adcS3']
    adcS4 = regs['adcS4']
    adc = [adcS1, adcS2, adcS3, adcS4]
    reg = [regA, regB]
    from . import hmc_reset

    hmc_reset.entimer(regs, slot)
    sysref_events = []
    for i in range(len(adc)):
        adcReg = _getDigAdcChan(slot, i+1)        
        if (i % 2 == 0):
            sysref_events.append(adcReg.read(_SYSREF_STATUS_3_) & 0xFF)
            adcReg.write(_SYSREF_CTRL_1_, 0x04) # set n-shot
            adcReg.write(_DDC_SYNC_CTRL_, 0x03) # enable NCO sync

            retry = True  # poll ADC PLL lock
            count = 150
            attempt = 0
            while retry is True and count != 0:
                val = adcReg.read(_PLL_STAT_)
                if (val & _PLL_LOCK_) is not _PLL_LOCK_:
                    attempt += 1
                    sleep(_SLEEP_TIME_)
                    count -= 1
                else:
                    print ("obtained PLL lock after %s tries for segment %s" % (attempt, (int((i/2)+1))))
                    retry = False
            if retry is True:
                print ("gave up trying to get pll lock after %s tries for segment %s" % (attempt, (int((i/2)+1))))
        adcReg.write(_CHIP_CONFIG_, 0x3) # power down - clear cal register
        adcReg.write(_CHIP_CONFIG_, 0x0) # power up

    for i in range(len(reg)):
        regSail = _getSailboat(slot, i+1)
        regSail.write(SAIL.DIG_JESD_CSR, SAIL.DIG_JESD_CSR_JESD_RST)  # issue JESD Hard Reset

    for i in range(len(reg)):
        retry = True
        count = 10
        attempt = 0
        regSail = _getSailboat(slot, i+1)
        while retry is True and count != 0:
            val = regSail.read(SAIL.DIG_JESD_CSR)
            if (val & SAIL.DIG_JESD_CSR_JESD_RST_BUSY) is SAIL.DIG_JESD_CSR_JESD_RST_BUSY:
                attempt += 1
                sleep(_SLEEP_TIME_)
                count -= 1
            else:
                print ("exited hard reset %s tries for segment %s" % (attempt, i+1))
                retry = False
        if retry is True:
            print ("gave up waiting to complete Jesd Reset %s tries for segment %s" % (attempt, i+1))

    hmc_reset.sysref(regs, slot)

    for i in range(len(adc)):    
        adcReg = _getDigAdcChan(slot, i+1)
        if (i % 2 == 0):        
            keepWaiting = True
            count = 20
            while keepWaiting is True and count != 0:
                val = adcReg.read(_SYSREF_STATUS_3_) & 0xFF
                if val is not sysref_events[int(i/2)]:
                    keepWaiting = False
                    #print ("got sysref events we wanted %s tries" % (20-count))
                else:
                    sleep(_SLEEP_TIME_)
                count -= 1
            if keepWaiting is True:
                print ("gave up waiting for sysref for segment %s" % (int(((i/2)+1))))

    # Block 2 Decimators will occasionally lock up with a freq change
    # To prevent this, the DSP datapath must be reset everytime a Jesd 
    # sync is performed.
    for i in range(len(reg)):
        regSail = _getSailboat(slot, i+1)
        regSail.write(SAIL.DIG_CONTROL, SAIL.DIG_CONTROL_DSP_RST)

    for i in range(len(adc)):    
        adcReg = _getDigAdcChan(slot, i+1)
        if (i % 2 == 0):        
            setup = adcReg.read(_SYSREF_STATUS_1_) & 0xFF
            try:
                score = _SYSREF_SETUP_[setup]		# lookup score
            except:
                score = -50		# if score not found in table, score is -50
            if abs(score) > 15:
                print ("**sysref hold/setup violation on segment %s**" % (int((i/2)+1)))

                
    print ("Checking sync")
    status, reg38Stat, reg1cStat, reg3cStat = checkSync(regs, slot)
    print ("End sync")
    return (status, reg38Stat, reg1cStat, reg3cStat)

def resync(regs, slot):
    print ("Starting resync")
    hmc = regs['hmc']
    regA = regs['fpgaS1']
    regB = regs['fpgaS2']
    adcS1 = regs['adcS1']
    adcS2 = regs['adcS2']
    adcS3 = regs['adcS3']
    adcS4 = regs['adcS4']
    adc = [adcS1, adcS2, adcS3, adcS4]
    reg = [regA, regB]
    from . import hmc_reset

    hmc_reset.entimer(regs, slot)
    sysref_events = []
    for i in range(len(adc)):
        adcReg = _getDigAdcChan(slot, i+1)
        if (i % 2 == 0):
            sysref_events.append(adcReg.read(_SYSREF_STATUS_3_) & 0xFF)
            adcReg.write(_SYSREF_CTRL_1_, 0x04) # set n-shot
            adcReg.write(_DDC_SYNC_CTRL_, 0x03) # enable NCO sync
    
            retry = True  # poll ADC PLL lock
            count = 150
            attempt = 0
            while retry is True and count != 0:
                val = adcReg.read(_PLL_STAT_)
                if (val & _PLL_LOCK_) is not _PLL_LOCK_:
                    attempt += 1
                    sleep(_SLEEP_TIME_)
                    count -= 1
                else:
                    print ("obtained PLL lock after %s tries" % (attempt))
                    retry = False
            if retry is True:
                print ("gave up trying to get pll lock after %s tries, exiting" % (attempt))

    for i in range(len(reg)):
        regSail = _getSailboat(slot, i+1)
        writeToInternalJesd(regSail, 0x4, 0x1) # issue JESD Soft Reset
        retry = True
        count = 10
        attempt = 0
        while retry is True and count != 0:
            val = regSail.read(SAIL.DIG_JESD_CSR)
            if (val & SAIL.DIG_JESD_CSR_JESD_RST_BUSY) is SAIL.DIG_JESD_CSR_JESD_RST_BUSY:
                attempt += 1
                sleep(_SLEEP_TIME_)
                count -= 1
            else:
                print ("exited soft reset %s tries" % (attempt))
                retry = False
        if retry is True:
            print ("gave up waiting to complete Jesd Reset %s tries, exiting" % (attempt))
#            return False

    hmc_reset.sysref(regs, slot)

    for i in range(len(adc)):
        adcReg = _getDigAdcChan(slot, i+1)
        if (i % 2 == 0):        
            keepWaiting = True
            count = 20
            while keepWaiting is True and count != 0:
                val = adcReg.read(_SYSREF_STATUS_3_) & 0xFF
                if val is not sysref_events[i/2]:
                    keepWaiting = False
                    print ("got sysref events we wanted %s tries" % (20-count))
                else:
                    sleep(_SLEEP_TIME_)
                count -= 1
            if keepWaiting is True:
                print ("gave up waiting for sysref, exiting...")
    # NOTE::: Missing checkSync
    # Should move the last block of dig_reset::do() to here and do it per segment and update return values to include persegment values
                
    return

def quicksync(regs, slot):
    print ("Starting quick sync")
    hmc = regs['hmc']
    regA = regs['fpgaS1']
    regB = regs['fpgaS2']
    adcS1 = regs['adcS1']
    adcS2 = regs['adcS2']
    adcS3 = regs['adcS3']
    adcS4 = regs['adcS4']
    adc = [adcS1, adcS2, adcS3, adcS4]
    reg = [regA, regB]
    from . import hmc_reset

    hmc_reset.entimer(regs, slot)
    for i in range(len(adc)):
        adcReg = _getDigAdcChan(slot, i+1)
        sysref_events = adcReg.read(_SYSREF_STATUS_3_) & 0xFF
        adcReg.write(_SYSREF_CTRL_1_, 0x04)	# set n-shot
        adcReg.write(_DDC_SYNC_CTRL_, 0x03)	# enable NCO sync
    hmc_reset.sysref(regs, slot)

    for i in range(len(adc)):
        adcReg = _getDigAdcChan(slot, i+1)
        keepWaiting = True
        count = 20
        while keepWaiting is True and count != 0:
            val = adcReg.read(_SYSREF_STATUS_3_) & 0xFF
            if val is not sysref_events:
                keepWaiting = False
                print ("got sysref events we wanted %s tries" % (20-count))
            else:
                sleep(_SLEEP_TIME_)
                count -= 1
        if keepWaiting is True:
            print ("gave up waiting for sysref, exiting...")
            return False, 0, 0, 17
    return

def do(regs, slot):
    if (1):
#    try:
        print ("Starting reset recipe for dig")
        hmc = regs['hmc']
        regA = regs['fpgaS1']
        regB = regs['fpgaS2']
        adcS1 = regs['adcS1']
        adcS2 = regs['adcS2']
        adcS3 = regs['adcS3']
        adcS4 = regs['adcS4']
        adc = [adcS1, adcS2, adcS3, adcS4]
        reg = [regA, regB]
        from . import hmc_reset
        hmc_reset.dig_reset(slot, regs)		# step 1

        # ADC INITIALIZATION
        for i in range(len(adc)):
            adcReg = _getDigAdcChan(slot, i+1)  
            if i%2==0:                    
                adcReg.write(_SPI_SOFT_RESET_, 0x81) # step 2
                sleep(0.01)    # step 3
                adcReg.write(_CHIP_MODE_, 0x0)  # step 4
                adcReg.write(_CHIP_DECIMATION_MODE_, 0x0) # step 5
                adcReg.write(_JESD_LINK_CTRL_1_, 0x15) # step 6
                # begin step 7
                adcReg.write(_SYSREF_CTRL_1_, 0x0)
                adcReg.write(_SYSREF_CTRL_2_, 0x03)
                adcReg.write(_DDC_SYNC_CTRL_, 0x02)
                adcReg.write(_DDC_0_CTRL_, 0x010)
                adcReg.write(_DDC_1_CTRL_, 0x010)
                adcReg.write(_PLL_CTRL_, 0x0)
                adcReg.write(_JESD_LANES_, 0x087)
                adcReg.write(_JESD_FRAMES_, 0x01)
                adcReg.write(_JESD_M_, 0x01)
                adcReg.write(_SERD_INV, 0xFF)
    
                #for chan in range(2):
                #adcReg = _getDigAdcChan(slot, (i*2)+chan)                      
            adcReg.write(_FIR_FILT_CTRL_, 0x02)
    
            # end step 7
            #sleep(0.000005)   # step 8, not waiting for FIR since programming later
            if i%2==0:                             
                adcReg.write(_SPI_CONFIG_B_, 0x2) # step 9
                adcReg.write(_JESD_LINK_CTRL_1_, 0x14) # step 10
                #sleep(0.01)    # step 11
                adcReg.write(_PLL_STARTUP_CTRL_, 0x4f) # step 12
                adcReg.write(_PLL_STARTUP_CTRL_, 0x0f)
                adcReg.write(_PLL_CAL_, 0x0)  # step 13
                adcReg.write(_PLL_CAL_, 0x04)
                adcReg.write(_PLL_CAL_, 0x0)
                #sleep(0.01)    # step 14, skip, clear LOL later
            # step 15, local registers
            adcReg.write(_IN_FULL_SCALE_LOCAL_, 0x0)
            # The Dc Offset correction takes between 50-100 mS to settle after
            # converter rate change. So, WDSP will no longer support this
            # feature
            #adcReg.write(_DC_OFF_CAL_CTRL_1_LOCAL_, 0x86)
            #adcReg.write(_DC_OFF_CAL_CTRL_2_LOCAL_, 0x37)
            adcReg.write(0x40, 0x0)
            adcReg.write(0x245, 0x01)
            adcReg.write(0x247, 0xFE)    
            adcReg.write(0x248, 0x1F)
            adcReg.write(0x249, 0xFE)    
            adcReg.write(0x24A, 0x1F)
            adcReg.write(0x24B, 0x30)

        # step 16 initialize FPGA JESD        
        # FPGA PLL Init
        for i in range(len(reg)):
            regSail = _getSailboat(slot, i+1)
            regSail.write(SAIL.DIG_JESD_CSR, SAIL.DIG_JESD_CSR_JESD_REG_RST )
            retry = True
            count = 10
            attempt = 0
            while retry is True and count > 0:
                val = regSail.read(SAIL.DIG_JESD_CSR)
                if ((val & SAIL.DIG_JESD_CSR_JESD_REG_RST) != 0):
                    attempt += 1
                    sleep(_SLEEP_TIME_)
                    count -= 1
                else:
                    retry = False
            if retry is True:
                print ("gave up waiting to complete Jesd register Reset %s tries, exiting" % (attempt))
            pwrupdn(regSail)
            pll_reg63 = setPLL(regSail)

            writeToInternalJesd(regSail, _FPGA_JESD_SCRAMBLING_, 0x1)
            writeToInternalJesd(regSail, _SYSREF_HANDLING_, 0x01)
            writeToInternalJesd(regSail, _FPGA_JESD_FRAMES_, 0x01)
            writeToInternalJesd(regSail, _FPGA_JESD_MULTIFRAMES_, 0x1f) # K = 32, this is K - 1
            writeToInternalJesd(regSail, _FPGA_LANE_MASK_, 0xff)
            writeToInternalJesd(regSail, _FPGA_SUBCLASS_MODE_, 0x01)
            regSail.write(SAIL.DIG_REORDER_DAT_P, 0)			# set reorder for decimation=1
            regSail.write(SAIL.DIG_REORDER_DAT, 0x75316420)
            regSail.write(SAIL.DIG_REORDER_DAT, 0xFDB9ECA8)
            regSail.write(SAIL.DIG_REORDER_DAT, 0x0FFFF)

        # step 17 sync JESD
        status, reg38Stat, reg1cStat, reg3cStat = sync(regs, slot)

        # Finish Up ADC Init
        for i in range(len(adc)):
            adcReg = _getDigAdcChan(slot, i+1)                      
            # sysref alignment TODO Sprint 30 # step 18
            if i%2==0:                             
                adcReg.write(_FIR_FILT_PWR_UPDOWN_, 0x10) # step 19
                adcReg.write(_FIR_FILT_PWR_UPDOWN_, 0x90)
                adcReg.write(_FIR_FILT_PWR_UPDOWN_, 0xb0)
                adcReg.write(_FIR_FILT_PWR_UPDOWN_, 0xa0)
            adcReg.write(_FIR_FILT_X_COEFF_0_, 0xff) # step 20
            adcReg.write(_FIR_FILT_X_COEFF_1_, 0x7f)
            adcReg.write(_XFER_FIR_COEFF_, 0x1) # step 21
            adcReg.write(_PLL_LOL_, 0x08)  # step 22
            adcReg.write(_PLL_LOL_, 0x0)
            adcReg.write(_OUT_OVERRANGE_CLEAR_, 0xFF)
            adcReg.write(_OUT_OVERRANGE_CLEAR_, 0x00)

#        # Set up data invert bit on WDSP for the 2nd channel of each segment
#        dataInvert = 0
#        for i in range(len(adc)):
#            rsrc = "Slot" + str(slot) + ".DIG_" + str(i+1) + "_A"
#            if i == 1:
#                dataInvert = 1
#            else:
#                dataInvert = 0
#            reg = getRegister()
#            reg.setResource(rsrc)
#            reg.write(SAIL.DIG_CONTROL, (SAIL.DIG_CONTROL_ADC_DATA_INVERT_WE | (dataInvert << SAIL.DIG_CONTROL_ADC_DATA_INVERT_OFFSET)))

#    except Exception as e:
#        print ("User code generated an error %s" % (str(e)))
#        sys.exit()

    # check sync (NOTE:::::Temporary leave here for Anchovy but should remove as no longer needed
    # When remove, need to update dig reset on dig.py to reflect this
    # Per Peter, this block should be done in sync() command for later when merging WDSP
#    for i in range(len(reg)):
#        adcReg = _getDigAdcChan(slot, (i*2)+1)                      
#        regSail = _getSailboat(slot, i+1)
#        reg38stat = readFromInternalJesd(regA, 0x38)
#        print ("Jesd Seg%s Sync Status (0x38)       = %s" % (i+1, hex(reg38stat)))
#        reg1cstat = readFromInternalJesd(regA, 0x1C)
#        sleep(_SLEEP_TIME_)
#        reg1cstat = readFromInternalJesd(regA, 0x1C)
#        print ("Jesd Seg%s Link Error Status (0x1c) = %s" % (i+1, hex(reg1cstat)))

    return (True, reg38Stat, reg1cStat, reg3cStat, 0)
