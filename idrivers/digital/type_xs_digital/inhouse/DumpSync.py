#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/Xseries")

import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex # hex Print which properly handles negative values.

global instr, bigBus, ssbiBus

class BigBus(TesterBus.Register):
	"""BigBus Register interface with by1 register index support."""

	#-------------------------------------------------
	# Special interactive methods which display to register value.
	def RS(self, addr):
		"""Read Single 16bit value and display to stdout."""
		try:
			funcName = self.getFuncName(addr)
		except:
			funcName = "<name not found>"
        
		rval = self.read(addr)
		print("%s addr 0x%04x = %6s %s" % (self.getBusName(), addr, phex(rval), funcName))
		return rval

def SELECT(slot):
	global instr, bigBus, ssbiBus

	rsrc = 0
	try:
		rsrc = TesterBus.Resource("Slot"+str(slot))
	except:
		pass

	if ((rsrc == 0) or rsrc.isEmpty()):
		raise NameError("SelectInstrument: Instrument / slot "+slot+" not available")

	# Select our instrument and setup the register objects.
	ritem = rsrc.getFirstRsrcItem()
	instr = ritem.getInstrument()
	slotNum = instr.getSlotId()

	rList = instr.listRegisterBuss()
	busMsg = ""
	if ("BigBus" in rList):
		bigBus = BigBus()
		bigBus.setRegisterBus(instr.getRegisterBus("BigBus"))
		if (len(busMsg) > 0): busMsg += ","
		busMsg += "bigBus" # could be standalone on X
		
	if ("SsbiBus" in rList):
		ssbiBus = BigBus()
		ssbiBus.setRegisterBus(instr.getRegisterBus("SsbiBus"))
		if (len(busMsg) > 0): busMsg += ","
		busMsg += "ssbiBus"
		
	print(instr.display())
	print("Available Busses: ", rList)
	print() 
	print("Instrument "+instr.getName()+", Slot["+str(slotNum)+"] selected for Read/Write.")
	print(""+busMsg+" = Register space")
	print() 

##################################
# Read / Write Single 32bit value.
def RS(seg, reg):
	return seg.RS(reg)

global allRsrcs, tbus

def resync():
	global allRsrcs
	global tbus
	synced = TesterBus.resync(0)

	if synced or not tbus:
		allRsrcs = TesterBus.Resource("AllSystemResources")
		tbus = TesterBus.tbus

		print("System configuration: (use print tbus.help(\"*\") to see available TesterBus commands)")
		print() 
		print(tbus.getS("DisplaySlotTable"))
		print() 
		print("enter: SELECT(SlotNum) for instrument to talk to.")
		print() 

allRsrcs = 0
tbus = 0
resync()

def PrintBreak():
	print()
	print("--------------------------------------------------------------")

#--------------------------------------------------------------------------------------
# 924H0035-00_SSBIspec.doc // SsbiBus
# Address Register           Description
# ------- ------------------ ----------------------------------------------------------
# 0x0012  SSBI_SYN_DIR       SSBI System SyncBus LVDS transceiver drive/ receive enable
# 0x0014  SSBI_SYN_CTRL      SSBI System SyncBus FPGA transceiver drive/ receive enable 
# 0x0016  SSBI_SYN_DRV_SEL   SSBI System SyncBus drive source select register           
# 0x0018  SSBI_SYN_TRG       SSBI System SyncBus trigger register                       
# 0x001A  SSBI_SYN_TRG_DET   SSBI System SyncBus trigger detect register

PrintBreak()
SELECT(0)
RS(ssbiBus, 0x0012)
RS(ssbiBus, 0x0014)
RS(ssbiBus, 0x0016)
RS(ssbiBus, 0x0018)
RS(ssbiBus, 0x001A)

#--------------------------------------------------------------------------------------
# 924-0033-00_SSBAspec.doc // BigBox
# Address Slot Type    Register           Description
# ------- ---- ------- ------------------ --------------------------------------------------------
# 0x000A    0  BigBox  DUT_SYN_CTRL       DUT Site SyncBus Control Register                        
# 0x0040    1  BigBox  SSBA_BP_SYN_DIR    Backplane SyncBus LVDS transceiver drive/ receive enable  
# 0x0041    1  BigBox  SSBA_BP_SYN_CTRL   Backplane SyncBus FPGA transceiver drive/ receive enable  
# 0x0042    1  BigBox  SSBA_SYS_SYN_DIR   System SyncBus LVDS transceiver drive/ receive enable   
# 0x0043    1  BigBox  SSBA_SYS_SYN_CTRL  System SyncBus FPGA transceiver drive/ receive enable   
# 0x0044    1  BigBox  SSBA_SYS_SYN_SEL   System SyncBus drive source select register
# 0x0045    1  BigBox  SSBA_SYS1_BP_SEL   System SyncBus line 1 backplane line select register       
# 0x0046    1  BigBox  SSBA_SYS2_BP_SEL   System SyncBus line 2 backplane line select register       
# 0x0047    1  BigBox  SSBA_SYS3_BP_SEL   System SyncBus line 3 backplane line select register       
# 0x0048    1  BigBox  SSBA_SYS4_BP_SEL   System SyncBus line 4 backplane line select register      
# 0x0049    1  BigBox  SSBA_SYS5_BP_SEL   System SyncBus line 5 backplane line select register       
# 0x004A    1  BigBox  SSBA_SYS6_BP_SEL   System SyncBus line 6 backplane line select register       
# 0x004B    1  BigBox  SSBA_SYS7_BP_SEL   System SyncBus line 7 backplane line select register       
# 0x004C    1  BigBox  SSBA_SYS8_BP_SEL   System SyncBus line 8 backplane line select register       

PrintBreak()
SELECT(0)
RS(bigBus, 0x000A)

PrintBreak()
SELECT(32)
RS(bigBus, 0x000A)

PrintBreak()
SELECT(64)
RS(bigBus, 0x000A)

PrintBreak()
SELECT(96)
RS(bigBus, 0x000A)

PrintBreak()
SELECT(1)
RS(bigBus, 0x0040)
RS(bigBus, 0x0041)
RS(bigBus, 0x0042)
RS(bigBus, 0x0043)
RS(bigBus, 0x0044)
RS(bigBus, 0x0045)
RS(bigBus, 0x0046)
RS(bigBus, 0x0047)
RS(bigBus, 0x0048)
RS(bigBus, 0x0049)
RS(bigBus, 0x004A)
RS(bigBus, 0x004B)
RS(bigBus, 0x004C)

PrintBreak()
SELECT(33)
RS(bigBus, 0x0040)
RS(bigBus, 0x0041)
RS(bigBus, 0x0042)
RS(bigBus, 0x0043)
RS(bigBus, 0x0044)
RS(bigBus, 0x0045)
RS(bigBus, 0x0046)
RS(bigBus, 0x0047)
RS(bigBus, 0x0048)
RS(bigBus, 0x0049)
RS(bigBus, 0x004A)
RS(bigBus, 0x004B)
RS(bigBus, 0x004C)

PrintBreak()
SELECT(64)
RS(bigBus, 0x0040)
RS(bigBus, 0x0041)
RS(bigBus, 0x0042)
RS(bigBus, 0x0043)
RS(bigBus, 0x0044)
RS(bigBus, 0x0045)
RS(bigBus, 0x0046)
RS(bigBus, 0x0047)
RS(bigBus, 0x0048)
RS(bigBus, 0x0049)
RS(bigBus, 0x004A)
RS(bigBus, 0x004B)
RS(bigBus, 0x004C)

PrintBreak()
SELECT(96)
RS(bigBus, 0x0040)
RS(bigBus, 0x0041)
RS(bigBus, 0x0042)
RS(bigBus, 0x0043)
RS(bigBus, 0x0044)
RS(bigBus, 0x0045)
RS(bigBus, 0x0046)
RS(bigBus, 0x0047)
RS(bigBus, 0x0048)
RS(bigBus, 0x0049)
RS(bigBus, 0x004A)
RS(bigBus, 0x004B)
RS(bigBus, 0x004C)

#--------------------------------------------------------------------------------------
# Spec_Time_Measurement_FX.doc (TMBD-FX Direct Addresses)
# Address Type    Register                                    Description
# ------- ------- ------------------------------------------- -------------------------------------------------
# 0x0010  BigBox  Board SyncBus En Register                   Board SyncBus Enable Register
# 0x0011  BigBox  Board SyncBus RD Register                   Board SyncBus Read Register
# 0x0012  BigBox  SyncBus CLK Select Register 1               SyncBus Clock Select Register 1
# 0x0013  BigBox  SyncBus CLK Select Register 2               SyncBus Clock Select  Register 2
# 0x0014  BigBox  SyncBus TRIG Select Register 1              SyncBus Trigger Select Register 1
# 0x0015  BigBox  SyncBus TRIG Select  Register 2             SyncBus Trigger Select Register 2
# 0x0016  BigBox  SyncBus Polarity Register                   SyncBus Clock/ Trigger Polarity Control Register
# 0x0017  BigBox  SyncBus DUT Sync Register                   SyncBus DUT Synchronization Control Register
# 0x0018  BigBox  SyncBus Trigger Pulse Mux Select Register   SyncBus Trigger Mode Select Register

PrintBreak()
SELECT(17)
RS(bigBus, 0x0010)
RS(bigBus, 0x0011)
RS(bigBus, 0x0012)
RS(bigBus, 0x0013)
RS(bigBus, 0x0014)
RS(bigBus, 0x0015)
RS(bigBus, 0x0016)
RS(bigBus, 0x0017)
RS(bigBus, 0x0018)

PrintBreak()
SELECT(49)
RS(bigBus, 0x0010)
RS(bigBus, 0x0011)
RS(bigBus, 0x0012)
RS(bigBus, 0x0013)
RS(bigBus, 0x0014)
RS(bigBus, 0x0015)
RS(bigBus, 0x0016)
RS(bigBus, 0x0017)
RS(bigBus, 0x0018)

PrintBreak()
SELECT(81)
RS(bigBus, 0x0010)
RS(bigBus, 0x0011)
RS(bigBus, 0x0012)
RS(bigBus, 0x0013)
RS(bigBus, 0x0014)
RS(bigBus, 0x0015)
RS(bigBus, 0x0016)
RS(bigBus, 0x0017)
RS(bigBus, 0x0018)

PrintBreak()
SELECT(113)
RS(bigBus, 0x0010)
RS(bigBus, 0x0011)
RS(bigBus, 0x0012)
RS(bigBus, 0x0013)
RS(bigBus, 0x0014)
RS(bigBus, 0x0015)
RS(bigBus, 0x0016)
RS(bigBus, 0x0017)
RS(bigBus, 0x0018)

#--------------------------------------------------------------------------------------
# http://pdeng.ltxc.com/projects/fx_digital/Phase_1__-_Planning_*_Specification/PEC-FX_(Pin_Electronincs_Card)/Spec_PEC_FX.doc
# Address Type    Register
# ------- ------- ---------------------------------------
# 0x000C, BigBox  Board SyncBus Enable  Register
# 0x000D, BigBox  Board SyncBus Read  Register
#--------------------------------------------------------------------------------------
PrintBreak()
SELECT(13)
RS(bigBus, 0x000C)
RS(bigBus, 0x000D)

PrintBreak()
SELECT(16)
RS(bigBus, 0x000C)
RS(bigBus, 0x000D)

PrintBreak()
SELECT(18)
RS(bigBus, 0x000C)
RS(bigBus, 0x000D)

PrintBreak()
SELECT(21)
RS(bigBus, 0x000C)
RS(bigBus, 0x000D)

PrintBreak()
SELECT(47)
RS(bigBus, 0x000C)
RS(bigBus, 0x000D)

PrintBreak()
SELECT(48)
RS(bigBus, 0x000C)
RS(bigBus, 0x000D)

#--------------------------------------------------------------------------------------
# http://docserver.ltx.com/eng_services/drawings_and_specs/924/924H0008-00/924H0008-00_rAA.doc
# Octal VI Circuit Board Functional Specification
# Address Type    Register
# ------- ------- ---------------------------------------
# 0x0008  BigBox  StepSyncBus control and status register
#--------------------------------------------------------------------------------------
PrintBreak()
SELECT(2)
RS(bigBus, 0x0008)

