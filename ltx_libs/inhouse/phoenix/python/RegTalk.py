#!/usr/bin/python3

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex # hex Print which properly handles negative values.


global instr, cpiCfg, seg0, seg1, seg2, seg3, seg4, dmdBus, dmdCfg, bigBus, bigBus2, hugeBus
global UCST_C0BusA, UCST_C1BusA, UCST_C2BusA, UCST_C3BusA, UCST_C4BusA, UCST_C5BusA, UCST_C6BusA, UCST_C7BusA
global UCST_C0BusB, UCST_C1BusB, UCST_C2BusB, UCST_C3BusB, UCST_C4BusB, UCST_C5BusB, UCST_C6BusB, UCST_C7BusB 

class BigBus(TesterBus.Register):
    """BigBus Regsiter interface with by1 register index support."""

    #-------------------------------------------------
    # Special interactive methods which display to register value.
    def RS(self, reg):
        """Read Single 16bit value and display to stdout."""
        if (type(reg) == type("")):
            try:
                addr = self.getFuncAddr(reg)
            except:
                print("RegisterName: %s, not recongnized by %s" % (reg, self.getBusName()))
                return 0
        else:
            addr = reg

        try:
            funcName = self.getFuncName(addr)
        except:
            funcName = "*-NoName-*"
            
        rval = self.read(addr)
        print(" Read  %s / %s  addr 0x%05x = %10s %10d" % (self.getBusName(), funcName, addr, phex(rval), rval))
        return rval

    def WS(self, reg, data):
        """Write Single 16bit value and display to stdout."""
        if (type(reg) == type("")):
            try:
                addr = self.getFuncAddr(reg)
            except:
                print("RegisterName: %s, not recongnized by %s" % (reg, self.getBusName()))
                return 0
        else:
            addr = reg

        try:
            funcName = self.getFuncName(addr)
        except:
            funcName = "*-NoName-*"
            
        self.write(addr,data)
        print(" Wrote %s / %s  addr 0x%05x = %08s %10d" % (self.getBusName(), funcName, addr, phex(data), data))


def SELECT(nameOrSlot):
    global instr, cpiCfg, seg0, seg1, seg2, seg3, seg4, dmdBus, dmdCfg, bigBus, bigBus2, hugeBus
    global UCST_C0BusA, UCST_C1BusA, UCST_C2BusA, UCST_C3BusA, UCST_C4BusA, UCST_C5BusA, UCST_C6BusA, UCST_C7BusA
    global UCST_C0BusB, UCST_C1BusB, UCST_C2BusB, UCST_C3BusB, UCST_C4BusB, UCST_C5BusB, UCST_C6BusB, UCST_C7BusB

    instr = 0
    if (type(nameOrSlot) == type("")):
        try:
            rsrc = TesterBus.Resource(nameOrSlot)
            ritem = rsrc.getFirstRsrcItem()
            instr = ritem.getInstrument()
        except:
            raise NameError("SelectInstrument: Instrument "+nameOrSlot+" not available")
    else:
        try:
            TesterBus.tbus.setI("Instrument.InstrSelect",nameOrSlot)
            instr = InstrGeneric.Instrument(TesterBus.tbus.getArea("Instrument.InstrSelect"))
        except:
            raise NameError("SelectInstrument: Instrument slot="+str(nameOrSlot)+" not available")

    if (instr == 0):
        raise NameError("SelectInstrument: Instrument not available")

    # Select our instrument and setup the register objects.
    slotNum = instr.getSlotId()

    rList = instr.listRegisterBuss()
    cfgMsg = ""
    busMsg = ""
    if ("CpiCfgBus" in rList):
        cpiCfg = TesterBus.Register()
        cpiCfg.setRegisterBus(instr.getRegisterBus("CpiCfgBus"))
        cfgMsg += "cpiCfg"

    if ("DmdCfgBus" in rList):
        dmdCfg = TesterBus.Register()
        dmdCfg.setRegisterBus(instr.getRegisterBus("DmdCfgBus"))
        if (len(cfgMsg) > 0): cfgMsg += ","
        cfgMsg += "dmdCfg"
        
    if ("Seg0" in rList):
        seg0 = TesterBus.Register()
        seg0.setRegisterBus(instr.getRegisterBus("Seg0"))
        busMsg += "seg0" 

    if ("Seg1" in rList):
        seg1 = TesterBus.Register()
        seg1.setRegisterBus(instr.getRegisterBus("Seg1"))
        busMsg += ",seg1" # always preceded by seg0
        
    if ("Seg2" in rList):
        seg2 = TesterBus.Register()
        seg2.setRegisterBus(instr.getRegisterBus("Seg2"))
        busMsg += ",seg2" # always preceded by seg0,seg1

    if ("Seg3" in rList):
        seg3 = TesterBus.Register()
        seg3.setRegisterBus(instr.getRegisterBus("Seg3"))
        busMsg += ",seg2" # always preceded by seg0,seg1,seg2

    if ("Seg4" in rList):
        seg4 = TesterBus.Register()
        seg4.setRegisterBus(instr.getRegisterBus("Seg4"))
        busMsg += ",seg2" # always preceded by seg0,seg1,seg2,seg3

    if ("DmdBus" in rList):
        dmdBus = TesterBus.Register()
        dmdBus.setRegisterBus(instr.getRegisterBus("DmdBus"))
        if (len(busMsg) > 0): busMsg += ","
        busMsg += "dmdBus" # standalone on DMD
        
    if ("HugeBus" in rList):
        hugeBus = TesterBus.Register()
        hugeBus.setRegisterBus(instr.getRegisterBus("HugeBus"))
        if (len(busMsg) > 0): busMsg += ","
        busMsg += "hugeBus" # could be standalone on X

    if ("BigBus" in rList):
        bigBus = BigBus()
        bigBus.setRegisterBus(instr.getRegisterBus("BigBus"))
        if (len(busMsg) > 0): busMsg += ","
        busMsg += "bigBus" # could be standalone on X
        
    if ("BigBus2" in rList):
        bigBus2 = BigBus()
        bigBus2.setRegisterBus(instr.getRegisterBus("BigBus2"))
        busMsg += ",bigBus2" # always preceded by bigBus
        
    if ("UCST_C0BusA" in rList):
        UCST_C0BusA = TesterBus.Register()
        UCST_C0BusA.setRegisterBus(instr.getRegisterBus("UCST_C0BusA"))
        busMsg += ",UCST_C0BusA" # always preceded by bigBus
        
    if ("UCST_C1BusA" in rList):
        UCST_C1BusA = TesterBus.Register()
        UCST_C1BusA.setRegisterBus(instr.getRegisterBus("UCST_C1BusA"))
        busMsg += ",UCST_C1BusA" # always preceded by bigBus
        
    if ("UCST_C2BusA" in rList):
        UCST_C2BusA = TesterBus.Register()
        UCST_C2BusA.setRegisterBus(instr.getRegisterBus("UCST_C2BusA"))
        busMsg += ",UCST_C2BusA" # always preceded by bigBus
        
    if ("UCST_C3BusA" in rList):
        UCST_C3BusA = TesterBus.Register()
        UCST_C3BusA.setRegisterBus(instr.getRegisterBus("UCST_C3BusA"))
        busMsg += ",UCST_C3BusA" # always preceded by bigBus
        
    if ("UCST_C4BusA" in rList):
        UCST_C4BusA = TesterBus.Register()
        UCST_C4BusA.setRegisterBus(instr.getRegisterBus("UCST_C4BusA"))
        busMsg += ",UCST_C4BusA" # always preceded by bigBus
        
    if ("UCST_C5BusA" in rList):
        UCST_C5BusA = TesterBus.Register()
        UCST_C5BusA.setRegisterBus(instr.getRegisterBus("UCST_C5BusA"))
        busMsg += ",UCST_C5BusA" # always preceded by bigBus
        
    if ("UCST_C6BusA" in rList):
        UCST_C6BusA = TesterBus.Register()
        UCST_C6BusA.setRegisterBus(instr.getRegisterBus("UCST_C6BusA"))
        busMsg += ",UCST_C6BusA" # always preceded by bigBus
        
    if ("UCST_C7BusA" in rList):
        UCST_C7BusA = TesterBus.Register()
        UCST_C7BusA.setRegisterBus(instr.getRegisterBus("UCST_C7BusA"))
        busMsg += ",UCST_C7BusA" # always preceded by bigBus
        
    if ("UCST_C0BusB" in rList):
        UCST_C0BusB = TesterBus.Register()
        UCST_C0BusB.setRegisterBus(instr.getRegisterBus("UCST_C0BusB"))
        busMsg += ",UCST_C0BusB" # always preceded by bigBus
        
    if ("UCST_C1BusB" in rList):
        UCST_C1BusB = TesterBus.Register()
        UCST_C1BusB.setRegisterBus(instr.getRegisterBus("UCST_C1BusB"))
        busMsg += ",UCST_C1BusB" # always preceded by bigBus
        
    if ("UCST_C2BusB" in rList):
        UCST_C2BusB = TesterBus.Register()
        UCST_C2BusB.setRegisterBus(instr.getRegisterBus("UCST_C2BusB"))
        busMsg += ",UCST_C2BusB" # always preceded by bigBus
        
    if ("UCST_C3BusB" in rList):
        UCST_C3BusB = TesterBus.Register()
        UCST_C3BusB.setRegisterBus(instr.getRegisterBus("UCST_C3BusB"))
        busMsg += ",UCST_C3BusB" # always preceded by bigBus
        
    if ("UCST_C4BusB" in rList):
        UCST_C4BusB = TesterBus.Register()
        UCST_C4BusB.setRegisterBus(instr.getRegisterBus("UCST_C4BusB"))
        busMsg += ",UCST_C4BusB" # always preceded by bigBus
        
    if ("UCST_C5BusB" in rList):
        UCST_C5BusB = TesterBus.Register()
        UCST_C5BusB.setRegisterBus(instr.getRegisterBus("UCST_C5BusB"))
        busMsg += ",UCST_C5BusB" # always preceded by bigBus
        
    if ("UCST_C6BusB" in rList):
        UCST_C6BusB = TesterBus.Register()
        UCST_C6BusB.setRegisterBus(instr.getRegisterBus("UCST_C6BusB"))
        busMsg += ",UCST_C6BusB" # always preceded by bigBus
        
    if ("UCST_C7BusB" in rList):
        UCST_C7BusB = TesterBus.Register()
        UCST_C7BusB.setRegisterBus(instr.getRegisterBus("UCST_C7BusB"))
        busMsg += ",UCST_C7BusB" # always preceded by bigBus
        
    print(instr.display())
    print("Available Busses: ", rList)
    print() 
    print("Instrument "+instr.getName()+", Slot["+str(slotNum)+"] selected for Read/Write.")
    print(" "+cfgMsg+" = PCI config space. "+busMsg+" = Register space")
    print(" RS(seg#, addr / regName)   or   WS(seg#, addr/regName, value)")

##################################
# Read / Write Single 32bit value.
def CS(seg):
    seg.write(0x10,0x80000000)
    seg.write(0x14,0x45)

# Read / Write Single 32bit value.
def RS(seg, reg):
    return seg.RS(reg)

def WS(seg, reg, data):
    return seg.WS(reg,data)
##################################

global allRsrcs, tbus

def resync(forceClear=0):
    global allRsrcs
    global tbus
    synced = TesterBus.resync(forceClear)

    if synced or not tbus:
        try:
            allRsrcs = TesterBus.Resource("AllSystemResources")
        except:
            print ("Tester resources not established, must use slot access.")
            pass
        tbus = TesterBus.tbus

        print("System configuration: (use print (tbus.help(\"*\")) to see available TesterBus commands)")
        print(tbus.getS("DisplaySlotTable"))
        print() 
        print("enter: SELECT(\"InstrName\") or SELECT(SlotNum) for instrument to talk to.")

allRsrcs = 0
tbus = 0
resync()
