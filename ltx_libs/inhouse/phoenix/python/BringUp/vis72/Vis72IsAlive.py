#!/usr/bin/python3
import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

scani2c = 0
disprsrc = 0
dispinst = 0

#--------------------------------------------------------------------------------------
usage = """ExampleIsAlive:
Simple register Write/Read exampe to the example DualSegment Instrument.
 Example runs in real or simulation mode.
 Shows how the resource mechanism work group programming.
 Simulation support requires the Instrument Registers to be properly
 defined in the Instrument ConfigDriver mergeSegRegTbl method.
 
Optional Parameters:
    -disp     : Display InstrInfo
    -scani2c  : enable i2c scan all registered I2c links
    -disprsrc : Display resource setup
"""

def processMyArgs():
    global scani2c
    global disprsrc
    global dispinst
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1):
            if   (cmd == "-disp"): dispinst = 1
            elif (cmd == "-scani2c"):  scani2c  = dispinst = 1
            elif (cmd == "-disprsrc"): disprsrc = 1
            else: err = 1
        elif (len(asplit) != 2): err = 1
        elif (cmd == "-xyz"): valx = asplit[1]
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
    print(usage)
    sys.exit()

import time
import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

#--------------------------------------------------------------
def dispInstr(instr):
    print("=======================================================")
    print(instr.display())
    print("  RegBus's=",instr.listRegisterBuss())
    print("  Eeprom's=",instr.listEeproms())
    i2cList = instr.listI2cBuss()
    print("  I2cBus's=",i2cList)

    if (not scani2c): return
    if (not len(i2cList)): return
    if (i2cList[0] == "0"): return
    for i2cName in i2cList:
        i2c = instr.getI2cBus(i2cName)
        devs = i2c.getDevices()
        cols = i2c.getCollisions()
        print("  I2c:"+i2cName+" Devices= "+str(devs))
        if (cols): print("     Collisions= "+str(cols))

    print()
    time.sleep(0.2) # Allow time to get new samples, approx 100ms between according to LM75 spec
    print("  Temp:", instr.getBoardTemperature(0), instr.getBoardTemperature(1))
    time.sleep(0.2)
    print("  Temp:", instr.getBoardTemperature(0), instr.getBoardTemperature(1))
    time.sleep(0.2)
    print("  Temp:", instr.getBoardTemperature(0), instr.getBoardTemperature(1))
    print()


reg = TesterBus.Register() # Get a vanilla register object

examRsrc = TesterBus.Resource("PHX_VIS72")

inst = examRsrc.getFirstRsrcItem().getInstrument()

print("*******************************************************")
print(examRsrc.display())

if (dispinst):
    dispInstr(inst)

if (disprsrc):  # Display resources.  Any of these can be used for access to HW.
    print("*******************************************************")
    print(TesterBus.tbus.getS("DisplayResourceSetup"))


def dispReadReg(rsrc, register):
    Rsrc = TesterBus.Resource(rsrc)
    reg.setResource(Rsrc)
    rval = reg.read(register)
    print("Read:", Rsrc.display(), " == ", phex(rval))
    
def dispWriteReg(rsrc, register, val):
    Rsrc = TesterBus.Resource(rsrc)
    reg.setResource(Rsrc)
    reg.write(register, val)
    print("Wrote:", Rsrc.display(), " == ", phex(val))
    

def dispRsrcReg(rsrc, register):
    rsrcItr = rsrc.getResourceItemIter()
    while not rsrcItr.atEnd(): ## iteration style similar to C++ implementation
        iRsrc = rsrcItr.getResource()
        reg.setResource(iRsrc)
        rval = reg.read(register)
        print(iRsrc.display(), " == ", phex(rval))
        next(rsrcItr)


#def dispRsrcRegTable(rsrc):
#    arr = []
#    for iRsrc in rsrc.getResourceItemIter().forInIter():  # python native iter style
#        reg.setResource(iRsrc)
#        arr.append(reg.read("AD5560_NOP"))

#    print ("Rsrc:", rsrc.display())
#    print ("Values=", phex(arr, 8, 8, "        "))

def dispRsrcRegTable(rsrc, register):
    arr = []
    for iRsrc in rsrc.getResourceItemIter().forInIter():  # python native iter style
        reg.setResource(iRsrc)
        arr.append(reg.read(register))

    print("Rsrc:", rsrc.display())
    print("Values=", phex(arr, 8, 8, "        "))
    
    

        
################################################
# MAIN:

print("*******************************************************")
#----------------------------------------
# First do a simple hello world register write/read.

# select first rsrc to assure SegBus reference is valid from resource.
reg.setResource("PHX_VIS72[0]")
reg.WS("SEG_DIAG",  0x1234)  # This is inside CPI
reg.WS("FPGA_DIAG", 0xabcd)  # This is inside SEGIP in FPGA
reg.RS("FPGA_REV")           # This is inside SEGIP in FPGA
reg.RS("SEG_DIAG")           # This is inside CPI
reg.RS("FPGA_DIAG")          # This is inside SEGIP in FPGA

# Do the same with raw address.
reg.RS(0xfc)           # This is inside SEGIP in FPGA
reg.RS(0x00)           # This is inside CPI
reg.RS(0xf8)           # This is inside SEGIP in FPGA

rval1 = reg.read(0xfc)           # This is inside SEGIP in FPGA
rval2 = reg.read(0x00)           # This is inside CPI
rval3 = reg.read(0xf8)           # This is inside SEGIP in FPGA
print("Vals: ", phex(rval1), phex(rval2), phex(rval3))

print()
print("#----------------------------------------------")
print("Initialize a resource based register: AD5560_NOP")

#print (dir(examRsrc)    # dir is python command to display all elements of a python object.)

seed = 0x13902;
segItr = examRsrc.getSegmentRsrcIter()
#print (dir(segItr))
while not segItr.atEnd():  # example iteration style similar to C++ implementation
    sRsrc = segItr.getResource()
    reg.setResource(sRsrc)
    reg.write("AD5560_NOP", seed)
    print("Wrote:", sRsrc.display(), " == ", phex(seed))
    seed ^= 0x55555
    next(segItr)

for sRsrc in examRsrc.getSegmentRsrcIter().forInIter(): # python native iteration method
    reg.setResource(sRsrc)
    rval = reg.read("AD5560_NOP")
    print("GroupRead:", sRsrc.display(), " == ", phex(rval))

#dispRsrcReg(examRsrc, "AD5560_NOP")
#dispRsrcRegTable(examRsrc, "AD5560_NOP")

print()
print("#----------------------------------------------")
print("Group access usage.")
# ************ Or several resources together and do a group write.
grpRsrc = TesterBus.Resource("PHX_VIS72[0]")
grpRsrc.logicOr("PHX_VIS72[5]")
grpRsrc.logicOr("PHX_VIS72[10]")
grpRsrc.logicOr("PHX_VIS72[20]")
val = 0x264895
for gRsrc in grpRsrc.getSegmentRsrcIter().forInIter():
    reg.setResource(gRsrc)
    reg.write("AD5560_NOP", val)
    print("Wrote:", gRsrc.display(), " == ", phex(val))

for gRsrc in grpRsrc.getSegmentRsrcIter().forInIter():
    reg.setResource(gRsrc)
    rval = reg.read("AD5560_NOP")
    print("GroupRead:", gRsrc.display(), " == ", phex(rval))

for eRsrc in examRsrc.getSegmentRsrcIter().forInIter():
    reg.setResource(eRsrc)
    rval = reg.read("AD5560_NOP")
    print("GroupRead:", eRsrc.display(), " == ", phex(rval))

#dispRsrcReg(examRsrc)
dispRsrcRegTable(examRsrc, "AD5560_NOP")

print()
print("#----------------------------------------------")
print("Test TMU specific register.")
# ************ Or several resources together and do a group write.
grpRsrc = TesterBus.Resource("PHX_VIS72")
grpTmuRsrc = TesterBus.Resource("VIS72AUX")
grpDpsRsrc = TesterBus.Resource("VIS72")
# set all to '0'
val=0
reg.setResource(grpRsrc)
reg.write("BYPASS_SWITCHES", val)
print("Wrote:", grpRsrc.display(), " == ", phex(val))
print("After write all 0")
dispRsrcRegTable(grpRsrc, "BYPASS_SWITCHES")

# set tmu to 1234
val=0x1234
reg.setResource(grpTmuRsrc)
reg.write("BYPASS_SWITCHES", val)
print("Wrote:", grpTmuRsrc.display(), " == ", phex(val))
print("After write TMU")
dispRsrcRegTable(grpRsrc, "BYPASS_SWITCHES")

# set dps to 4321
val=0x5678
reg.setResource(grpDpsRsrc)
reg.write("BYPASS_SWITCHES", val)
print("Wrote:", grpDpsRsrc.display(), " == ", phex(val))
print("After write DPS")
dispRsrcRegTable(grpRsrc, "BYPASS_SWITCHES")


#check individual TMU resources
print()
print("==============================")
print("Check individual TMU resources")
dispReadReg("VIS72AUX[0]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[1]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[39]", "BYPASS_SWITCHES")
dispReadReg("VIS72[0]", "BYPASS_SWITCHES")
dispReadReg("VIS72[1]", "BYPASS_SWITCHES")
dispReadReg("VIS72[39]", "BYPASS_SWITCHES")

print()
print("Write AUX[0] and read again")
dispWriteReg("VIS72AUX[0]", "BYPASS_SWITCHES", 0x2345)
dispReadReg("VIS72AUX[0]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[1]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[39]", "BYPASS_SWITCHES")
dispReadReg("VIS72[0]", "BYPASS_SWITCHES")
dispReadReg("VIS72[1]", "BYPASS_SWITCHES")
dispReadReg("VIS72[39]", "BYPASS_SWITCHES")

print()
print("Write AUX[1] and read again")
dispWriteReg("VIS72AUX[1]", "BYPASS_SWITCHES", 0x3456)
dispReadReg("VIS72AUX[0]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[1]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[39]", "BYPASS_SWITCHES")
dispReadReg("VIS72[0]", "BYPASS_SWITCHES")
dispReadReg("VIS72[1]", "BYPASS_SWITCHES")
dispReadReg("VIS72[39]", "BYPASS_SWITCHES")

print()
print("Write VIS[0] and read again")
dispWriteReg("VIS72[0]", "BYPASS_SWITCHES", 0x4567)
dispReadReg("VIS72AUX[0]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[1]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[39]", "BYPASS_SWITCHES")
dispReadReg("VIS72[0]", "BYPASS_SWITCHES")
dispReadReg("VIS72[1]", "BYPASS_SWITCHES")
dispReadReg("VIS72[39]", "BYPASS_SWITCHES")

print()
print("Write VIS[1] and read again")
dispWriteReg("VIS72[1]", "BYPASS_SWITCHES", 0x5678)
dispReadReg("VIS72AUX[0]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[1]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[39]", "BYPASS_SWITCHES")
dispReadReg("VIS72[0]", "BYPASS_SWITCHES")
dispReadReg("VIS72[1]", "BYPASS_SWITCHES")
dispReadReg("VIS72[39]", "BYPASS_SWITCHES")

#check individual DPS resources
print()
print("==============================")
print("Check individual DPS resources")
dispReadReg("VIS72AUX[0]", "AD5560_NOP")
dispReadReg("VIS72AUX[1]", "AD5560_NOP")
dispReadReg("VIS72AUX[39]", "AD5560_NOP")
dispReadReg("VIS72[0]", "AD5560_NOP")
dispReadReg("VIS72[1]", "AD5560_NOP")
dispReadReg("VIS72[39]", "AD5560_NOP")

print()
print("Write VIS[0] and read again")
dispWriteReg("VIS72[0]", "AD5560_NOP", 0x7654)
dispReadReg("VIS72AUX[0]", "AD5560_NOP")
dispReadReg("VIS72AUX[1]", "AD5560_NOP")
dispReadReg("VIS72AUX[39]", "AD5560_NOP")
dispReadReg("VIS72[0]", "AD5560_NOP")
dispReadReg("VIS72[1]", "AD5560_NOP")
dispReadReg("VIS72[39]", "AD5560_NOP")

print()
print("Write VIS[1] and read again")
dispWriteReg("VIS72[1]", "AD5560_NOP", 0x8765)
dispReadReg("VIS72AUX[0]", "AD5560_NOP")
dispReadReg("VIS72AUX[1]", "AD5560_NOP")
dispReadReg("VIS72AUX[39]", "AD5560_NOP")
dispReadReg("VIS72[0]", "AD5560_NOP")
dispReadReg("VIS72[1]", "AD5560_NOP")
dispReadReg("VIS72[39]", "AD5560_NOP")

print()
print("Write AUX[0] and read again")
dispWriteReg("VIS72AUX[0]", "AD5560_NOP", 0x5432)
dispReadReg("VIS72AUX[0]", "AD5560_NOP")
dispReadReg("VIS72AUX[1]", "AD5560_NOP")
dispReadReg("VIS72AUX[39]", "AD5560_NOP")
dispReadReg("VIS72[0]", "AD5560_NOP")
dispReadReg("VIS72[1]", "AD5560_NOP")
dispReadReg("VIS72[39]", "AD5560_NOP")

print()
print("Write AUX[1] and read again")
dispWriteReg("VIS72AUX[1]", "AD5560_NOP", 0x6543)
dispReadReg("VIS72AUX[0]", "AD5560_NOP")
dispReadReg("VIS72AUX[1]", "AD5560_NOP")
dispReadReg("VIS72AUX[39]", "AD5560_NOP")
dispReadReg("VIS72[0]", "AD5560_NOP")
dispReadReg("VIS72[1]", "AD5560_NOP")
dispReadReg("VIS72[39]", "AD5560_NOP")

#check individual TMU HI resources
print()
print("==============================")
print("Check individual TMU HI resources")
dispReadReg("VIS72AUX[40]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[41]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[71]", "BYPASS_SWITCHES")
dispReadReg("VIS72[40]", "BYPASS_SWITCHES")
dispReadReg("VIS72[41]", "BYPASS_SWITCHES")
dispReadReg("VIS72[71]", "BYPASS_SWITCHES")

print()
print("Write AUX[40] and read again")
dispWriteReg("VIS72AUX[40]", "BYPASS_SWITCHES", 0x2345)
dispReadReg("VIS72AUX[40]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[41]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[71]", "BYPASS_SWITCHES")
dispReadReg("VIS72[40]", "BYPASS_SWITCHES")
dispReadReg("VIS72[41]", "BYPASS_SWITCHES")
dispReadReg("VIS72[71]", "BYPASS_SWITCHES")

print()
print("Write AUX[41] and read again")
dispWriteReg("VIS72AUX[41]", "BYPASS_SWITCHES", 0x3456)
dispReadReg("VIS72AUX[40]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[41]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[71]", "BYPASS_SWITCHES")
dispReadReg("VIS72[40]", "BYPASS_SWITCHES")
dispReadReg("VIS72[41]", "BYPASS_SWITCHES")
dispReadReg("VIS72[71]", "BYPASS_SWITCHES")

print()
print("Write VIS[40] and read again")
dispWriteReg("VIS72[40]", "BYPASS_SWITCHES", 0x4567)
dispReadReg("VIS72AUX[40]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[41]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[71]", "BYPASS_SWITCHES")
dispReadReg("VIS72[40]", "BYPASS_SWITCHES")
dispReadReg("VIS72[41]", "BYPASS_SWITCHES")
dispReadReg("VIS72[71]", "BYPASS_SWITCHES")

print()
print("Write VIS[41] and read again")
dispWriteReg("VIS72[41]", "BYPASS_SWITCHES", 0x5678)
dispReadReg("VIS72AUX[40]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[41]", "BYPASS_SWITCHES")
dispReadReg("VIS72AUX[71]", "BYPASS_SWITCHES")
dispReadReg("VIS72[40]", "BYPASS_SWITCHES")
dispReadReg("VIS72[41]", "BYPASS_SWITCHES")
dispReadReg("VIS72[71]", "BYPASS_SWITCHES")


print()
print("==============================")
print("Check individual DPS HI resources")
dispReadReg("VIS72AUX[40]", "AD5560_NOP")
dispReadReg("VIS72AUX[41]", "AD5560_NOP")
dispReadReg("VIS72AUX[71]", "AD5560_NOP")
dispReadReg("VIS72[40]", "AD5560_NOP")
dispReadReg("VIS72[41]", "AD5560_NOP")
dispReadReg("VIS72[71]", "AD5560_NOP")

print()
print("Write VIS[40] and read again")
dispWriteReg("VIS72[40]", "AD5560_NOP", 0x7654)
dispReadReg("VIS72AUX[40]", "AD5560_NOP")
dispReadReg("VIS72AUX[41]", "AD5560_NOP")
dispReadReg("VIS72AUX[71]", "AD5560_NOP")
dispReadReg("VIS72[40]", "AD5560_NOP")
dispReadReg("VIS72[41]", "AD5560_NOP")
dispReadReg("VIS72[71]", "AD5560_NOP")

print()
print("Write VIS[41] and read again")
dispWriteReg("VIS72[41]", "AD5560_NOP", 0x8765)
dispReadReg("VIS72AUX[40]", "AD5560_NOP")
dispReadReg("VIS72AUX[41]", "AD5560_NOP")
dispReadReg("VIS72AUX[71]", "AD5560_NOP")
dispReadReg("VIS72[40]", "AD5560_NOP")
dispReadReg("VIS72[41]", "AD5560_NOP")
dispReadReg("VIS72[71]", "AD5560_NOP")

print()
print("Write AUX[40] and read again")
dispWriteReg("VIS72AUX[40]", "AD5560_NOP", 0x5432)
dispReadReg("VIS72AUX[40]", "AD5560_NOP")
dispReadReg("VIS72AUX[41]", "AD5560_NOP")
dispReadReg("VIS72AUX[71]", "AD5560_NOP")
dispReadReg("VIS72[40]", "AD5560_NOP")
dispReadReg("VIS72[41]", "AD5560_NOP")
dispReadReg("VIS72[71]", "AD5560_NOP")

print()
print("Write AUX[41] and read again")
dispWriteReg("VIS72AUX[41]", "AD5560_NOP", 0x6543)
dispReadReg("VIS72AUX[40]", "AD5560_NOP")
dispReadReg("VIS72AUX[41]", "AD5560_NOP")
dispReadReg("VIS72AUX[71]", "AD5560_NOP")
dispReadReg("VIS72[40]", "AD5560_NOP")
dispReadReg("VIS72[41]", "AD5560_NOP")
dispReadReg("VIS72[71]", "AD5560_NOP")

