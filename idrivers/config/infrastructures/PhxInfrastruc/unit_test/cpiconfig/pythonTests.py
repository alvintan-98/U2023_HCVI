#! /usr/bin/python

# When running unit tests inside a nightly build,
# "$LATEST_BUILD" has been set.
# Import the modules from the VOB:
import sys
sys.path.append("/vobs/lc-comp/core/instrument_generic/capconnect")
sys.path.append("/vobs/lc-comp/core/testerbus/capconnect")
sys.path.append("/vobs/lc-comp/cosmos/cap/area")
sys.path.append("/vobs/idrivers/config/python_helpers")
sys.path.append("/vobs/idrivers/XDB/Phoenix/derived/python")

import InstrGeneric
import THCTL  # import the THCTL registers,

from InstrGeneric import TesterBus # Make testerBus local for access.
from TesterBus import CAP # Make Cap local for access.

print
print "Simple Python Instrument / Register access test"
print

# thctl points to a TesterBus::Resource containing all system configured instruments.
allpins = TesterBus.Resource("AllSystemResources")

# thctl points to a TesterBus::Resource containing all Thctl instruments.
thctl = TesterBus.Resource("PHX_THCTL")
print "Basic Resource info:"
print allpins.display()
print "Num instruments= ", allpins.getNumInstrumentItems()
print
print thctl.display()
print "Num Thctl instruments= ", thctl.getNumInstrumentItems()
print

# Guaranteed way to get first instrument of a given resource.
thctl_Instr0 = thctl.getFirstRsrcItem().getInstrument()
thctl_slot0 = thctl_Instr0.getSlotId()

##### for register testing get to second instrument
thcSlotItr = thctl.getSlotRsrcIter()
# Iter points to first slot (0r nothing) on creation.
print "Pre  inc: ", thcSlotItr.atEnd(), ", Rsrc= ", thcSlotItr.getResource().display()
thcSlotItr.next() # move to 2nd slot
print "Post inc: ", thcSlotItr.atEnd(), ", Rsrc= ", thcSlotItr.getResource().display()
thctl_Instr1=0
thctl_slot1 = -1
if (~thcSlotItr.atEnd()):
	thctl_Instr1 = thcSlotItr.getInstrument()
	thctl_slot1  = thcSlotItr.getSlotId()

thcSlotItr.next() # move to 3nd slot (end)
print "Post inc: ", thcSlotItr.atEnd(), ", Rsrc= ", thcSlotItr.getResource().display()
print "instr1= ", thctl_Instr1, ", Slot1= ", thctl_slot1

# thctl_Instr0 points to the first Thctl instrument
print "Thctl instrument0 info: slot", thctl_slot0
print thctl_Instr0.display()

# thctl_Instr1 points to the second Thctl instrument
if (thctl_Instr1):
	print "Thctl instrument1 info: slot", thctl_slot1
	print thctl_Instr1.display()


# display the methods of an instrument object type.
print "instrument methods:"
print dir(thctl_Instr0)
print

print "Thctl registerBuss:", thctl_Instr0.listRegisterBuss()
print

# talk to a THCtl non-resource based register, EG. any seg0 register.
reg = TesterBus.Register()
print reg.listFuncNames()
print reg.listFuncAddr()
print
thc0_bus0 = thctl_Instr0.getRegisterBus("Seg0")
print thc0_bus0.getName()

thc1_bus0 = 0
if (thctl_Instr1):
	thc1_bus0 = thctl_Instr1.getRegisterBus("Seg0")
	print thc1_bus0.getName()

reg.setRegisterBus(thc0_bus0)
print reg.listFuncNames()
print reg.listFuncAddr()
print
reg.write(THCTL.Segment0.CPIN.SEG_DIAG, 0x91010)
reg.write(THCTL.Segment0.CPIN.SEG0_STATL, 0xabcde) # should not update due to writeable bit control.
print "seg0. SEG_DIAG    =", CAP.phex(reg.read(THCTL.Segment0.CPIN.SEG_DIAG))
print "seg0. SEG0_STATL  =", CAP.phex(reg.read(THCTL.Segment0.CPIN.SEG0_STATL))
print "seg0. SEG0_STATU  =", CAP.phex(reg.read(THCTL.Segment0.CPIN.SEG0_STATU))
print "seg0.'x.SEG_DIAG'   =", CAP.phex(reg.read('CPIN.SEG_DIAG'))
print "seg0.'x.SEG0_STATL' =", CAP.phex(reg.read('CPIN.SEG0_STATL'))
print "seg0.'x.x.x.SEG_DIAG'   =", CAP.phex(reg.read('THCTL.Segment0.CPIN.SEG_DIAG'))
print "seg0.'x.x.x.SEG0_STATL' =", CAP.phex(reg.read('THCTL.Segment0.CPIN.SEG0_STATL'))
print "seg0.'SEG_DIAG'   =", CAP.phex(reg.read('SEG_DIAG'))
print "seg0.'SEG0_STATL' =", CAP.phex(reg.read('SEG0_STATL'))
print "seg0.'x.x.SEG_DIAG'   =", CAP.phex(reg.read('x.x.CPIN.x.SEG_DIAG'))
print "seg0.'x.x.SEG0_STATL' =", CAP.phex(reg.read('x.x.CPIN.x.SEG0_STATL'))
reg.write(THCTL.Segment0.CPIN.SEG_DIAG, 0xabcde123)
print "seg0.SEG_DIAG   =", CAP.phex(reg.read(THCTL.Segment0.CPIN.SEG_DIAG))
reg.write(THCTL.Segment0.CPIN.FPGA_REV, 0x120813)
reg.write(THCTL.Segment0.CPIN.SEG_DIAG, 0x8324973)
print "seg0.FPGA_REV   =", CAP.phex(reg.read(THCTL.Segment0.CPIN.FPGA_REV))
print "seg0.SEG_DIAG   =", CAP.phex(reg.read(THCTL.Segment0.CPIN.SEG_DIAG))

# Test usage of access buffer, using "SAFE" registers that would not mess-up on real HW.
s0 = THCTL.Segment0.CPIN # make a shortcut to the registers.
# Use Segment0 registers from include file (not names) for speed.
accBuf = reg.getAccessBuffer()
accBuf.write(s0.IPP_LOG_CMP0,0x12ade083)
accBuf.write(s0.FPGA_REV,    0xc0de1230)
accBuf.write(s0.IPP_LOG_CMP1,0xabd183ef)
accBuf.write(s0.IPP_LOG_CMP2,0x85791012)
accBuf.write(s0.IPP_LOG_CMP3,0x92112083)
accBuf.write(s0.SEG_DIAG,    0xdeadbeef)
accBuf.write(s0.IPP_LOG_MSK0,0xd15ac120)
accBuf.write(s0.IPP_LOG_MSK1,0x5193efae)
accBuf.write(s0.IPP_LOG_MSK2,0x71837261)
accBuf.write(s0.IPP_LOG_MSK3,0xab457143)

id0 = accBuf.postRead(s0.SEG0_STATL)
id1 = accBuf.postRead(s0.SEG_DIAG)
id2 = accBuf.postRead(s0.FPGA_REV)
id3 = accBuf.postRead(s0.IPP_LOG_CMP0)
id4 = accBuf.postRead(s0.IPP_LOG_CMP1)
accBuf.processRequests() # test intermediate processing command has no effect.
id5 = accBuf.postRead(s0.IPP_LOG_CMP2)
id6 = accBuf.postRead(s0.IPP_LOG_CMP3)
id7 = accBuf.postRead(s0.IPP_LOG_MSK0)
id8 = accBuf.postRead(s0.IPP_LOG_MSK1)
id9 = accBuf.postRead(s0.IPP_LOG_MSK2)
ida = accBuf.postRead(s0.IPP_LOG_MSK3)

# first get request triggers buffered transaction handshake.
#  retrieves can be made in any order but only once
print
print "Buffered transaction result display:"
print "SEG0_STAT(0)=", CAP.phex(accBuf.retrieveRead(id0)), ", FPGA_REV(2)=", CAP.phex(accBuf.retrieveRead(id2))
print "LOG_MSK3(a)=", CAP.phex(accBuf.retrieveRead(ida)), ", LOG_MSK0(7)=", CAP.phex(accBuf.retrieveRead(id7))
print "LOG_CMP2(5)=", CAP.phex(accBuf.retrieveRead(id5)), ", LOG_MSK2(9)=", CAP.phex(accBuf.retrieveRead(id9))
print "LOG_MSK1(8)=", CAP.phex(accBuf.retrieveRead(id8)), ", LOG_CMP3(6)=", CAP.phex(accBuf.retrieveRead(id6))
print "LOG_CMP0(3)=", CAP.phex(accBuf.retrieveRead(id3)), ", LOG_CMP1(4)=", CAP.phex(accBuf.retrieveRead(id4))
print "SEG_DIAG(1)=", CAP.phex(accBuf.retrieveRead(id1))

print
print "Direct Reg read display:"
print "SEG0_STAT(0)=", CAP.phex(reg.read(s0.SEG0_STATL)), ", FPGA_REV(2)=", CAP.phex(reg.read(s0.FPGA_REV))
print "LOG_MSK3(a)=", CAP.phex(reg.read(s0.IPP_LOG_MSK3)), ", LOG_MSK0(7)=", CAP.phex(reg.read(s0.IPP_LOG_MSK0))
print "LOG_CMP2(5)=", CAP.phex(reg.read(s0.IPP_LOG_CMP2)), ", LOG_MSK2(9)=", CAP.phex(reg.read(s0.IPP_LOG_MSK2))
print "LOG_MSK1(8)=", CAP.phex(reg.read(s0.IPP_LOG_MSK1)), ", LOG_CMP3(6)=", CAP.phex(reg.read(s0.IPP_LOG_CMP3))
print "LOG_CMP0(3)=", CAP.phex(reg.read(s0.IPP_LOG_CMP0)), ", LOG_CMP1(4)=", CAP.phex(reg.read(s0.IPP_LOG_CMP1))
print "SEG_DIAG(1)=", CAP.phex(reg.read(s0.SEG_DIAG))
print
print

#############################
# Short circuit to do both a hex conversion and CAP buffer retrieve read.
def pBHex(buf,id):
	return CAP.phex(buf.retrieveRead(id))
#############################
# Dumper example code section:
#  Dumper is always given a slot# for the instrument to display.
#  thctl_slot is used here for this.
def SampleThcSeg0Dumper(slotName):
	instrRsrc = TesterBus.Resource(slotName)
	instrObj = instrRsrc.getInstrument()

	# for debug purposes display the rsrc/instrument info:
	#print instrRsrc.display()
	#print instrObj.display()

	reg = TesterBus.Register()
	aBuf = reg.getAccessBuffer()

	aBuf.setRegisterBus(instrObj.getRegisterBus("Seg0"))
	i0 = aBuf.postRead(s0.SEG_DIAG)
	i1 = aBuf.postRead(s0.FPGA_REV)
	i2 = aBuf.postRead(s0.SEG0_STATL)
	i3 = aBuf.postRead(s0.SEG0_STATU)
	c0 = aBuf.postRead(s0.IPP_LOG_CMP0)
	c1 = aBuf.postRead(s0.IPP_LOG_CMP1)
	c2 = aBuf.postRead(s0.IPP_LOG_CMP2)
	c3 = aBuf.postRead(s0.IPP_LOG_CMP3)
	m0 = aBuf.postRead(s0.IPP_LOG_MSK0)
	m1 = aBuf.postRead(s0.IPP_LOG_MSK1)
	m2 = aBuf.postRead(s0.IPP_LOG_MSK2)
	m3 = aBuf.postRead(s0.IPP_LOG_MSK3)

	print
	print "PHX_THCTL", slotName, "Seg0 display:"
	print "SEG_DIAG =%10s, FPGA_REV =%10s, SG0_STATL=%10s, SG0_STATU=%10s" % (pBHex(aBuf,i0), pBHex(aBuf,i1), pBHex(aBuf,i2), pBHex(aBuf,i3))
	print "LOG_CMP0 =%10s, LOG_CMP1 =%10s, LOG_CMP2 =%10s, LOG_CMP3 =%10s" % (pBHex(aBuf,c0), pBHex(aBuf,c1), pBHex(aBuf,c2), pBHex(aBuf,c3))
	print "LOG_MSK0 =%10s, LOG_MSK1 =%10s, LOG_MSK2 =%10s, LOG_MSK3 =%10s" % (pBHex(aBuf,m0), pBHex(aBuf,m1), pBHex(aBuf,m2), pBHex(aBuf,m3))


SampleThcSeg0Dumper("Slot30")
SampleThcSeg0Dumper("Slot62")
#SampleThcSeg0Dumper("Slot94") # crash because Ima block/bucket3 not there.
