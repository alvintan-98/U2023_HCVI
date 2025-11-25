#!/usr/bin/python3
import os, sys, time
latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

rsrcName = "PHX_HSI1x[0]"

import time
import InstrGeneric
from InstrGeneric import TesterBus
TesterBus.tbus.socketReadTimeout(-1) # For SW debug disable timeout.

phex = TesterBus.CAP.phex

class Sv3Main:
	"""Sv3D Main interface object"""

	def __init__(self):
		"""Initialize access to SV3D module on 1st Helios instrument"""

		self.instr = 0
		self.seg1 = TesterBus.Register()
		self.sv3a = TesterBus.Register()
		self.sv3b = TesterBus.Register()

		heliosRsrc = TesterBus.Resource(rsrcName)
		slotItr = heliosRsrc.getSlotRsrcIter()
		if slotItr.atEnd():
			return

		self.instr = slotItr.getInstrument()

		sbus1  = self.instr.getRegisterBus("Seg1")
		svbusA = self.instr.getRegisterBus("SV3BusA")
		svbusB = self.instr.getRegisterBus("SV3BusB")

		self.seg1.setRegisterBus(sbus1)
		self.sv3a.setRegisterBus(svbusA)
		self.sv3b.setRegisterBus(svbusB)
		self.busyBoth = sbus1.getHwStatusItem("SV3D_BUSY")
		self.busyA    = sbus1.getHwStatusItem("BUSA_BUSY")
		self.busyB    = sbus1.getHwStatusItem("BUSB_BUSY")
		self.rsrcA = svbusA.getBusResourceGroup()
		self.rsrcB = svbusB.getBusResourceGroup()

	def isAlive(self):
		return self.instr != 0

	def doReflash(self):
		jport = self.instr.getJTagPort("JTag2_0")
		print(" **** performing SV3D reflash")
		jport._cap.setS("LoadSvf","/csc/proj/Phoenix/Helios/sv3dReconfig.svf")
		time.sleep(10) # allow 10 seconds to reflash 
		
	def usWait(self, dly):
		self.seg1.tagDelay(dly)
		self.seg1._cap.invoke("HWContext.Delay.Wait")

	def getTimeMark(self):
		return self.seg1._cap.getD("CapArea.PerfTime")

	def _waitBusy(self, etime):
		ttime = etime
		ttime += 0.5
		dtime = 0
		while (1):
			wtime = ttime
			if (wtime > 2): wtime = 2
			self.seg1.appendWaitEvent("SV3D_Busy",0,wtime)
			self.seg1.tagDelay(0)
			self.seg1._cap.invoke("HWContext.Delay.Wait")
			if not self.busyBoth.getState():
				return 1

			dtime += wtime
			msg = ""
			if self.busyA.getState(): msg += " BusA"
			if self.busyB.getState(): msg += " BusB"
			tmsg = ""
			if (etime > wtime): tmsg = " timeout= "+str(etime)
			print(self.instr.getIndexName(), self.busyBoth.getName(), msg, "still busy, WaitTime=", dtime, tmsg)
			if dtime > ttime: 
				if self.busyA.getState(): 
					self.sv3a.write(0x63a,0xffff)
				if self.busyB.getState(): 
					self.sv3b.write(0x63a,0xffff)
				return 0

	def busyWait(self, name, etime, log):
		if log:
			idxa = self.seg1._cap.requestD("CapArea.PerfTime")
			svala = self.seg1.read(0x200)
			svaxa = self.seg1.read(0x8)
			sttim = self.seg1._cap.retrieveD(idxa)
			self._waitBusy(etime)
			idxb = self.seg1._cap.requestD("CapArea.PerfTime")
			svalb = self.seg1.read(0x200)
			svaxb = self.seg1.read(0x08)
			sptim = self.seg1._cap.retrieveD(idxb)
			print(name, "BusyWait: dT(", sptim-sttim, ") Stat:", phex([svala, svalb, svaxa, svaxb]), "ETime: ", etime)
		else:
			self._waitBusy(etime)
