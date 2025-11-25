#!/usr/bin/python3
import os, sys, time
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from math import floor

slotRsrc = "HSI_COMMON[0]" # Select first HSI1x or HSI2x.
inTester = 1
dlgFlags = 0
memCtrl  = 0
testMode = 1
lbrdType = 0  # -1 = internal, 0=OrigLoopBack(inverted TX), >=1 == fingerboard channel to select(2,3,4)
patMode = 0
patName = ""
dbgcap = 0
quietPins = 0
quietOnes = 0
noeyePins = 0xa0249018
prbsPoly = 7
spdList = []
prbsSpd = 500e6
prbsLvl = 800
txPhasePins = -1        # pins for lane-to-lane skew values (to be used with either txDelay, or with txUISteps/txRawDelay)
txDelay = -1.0          # lane-to-lane skew value in user terms
txUISteps = 0xffffffff  # lane-to-lane number of coarse delay steps
txFineSteps = 0xffffffff # lane-to-lane number of fine delay staps
txPreEmph = -1
rxEquGain = -1
dumpFwVer = 0
toggleFwVer = 0
dumpSetup = 0
dumpDelay = 0
togLoops = 0
dataPath = 1
syncType = -1
eyeScan = ""
resetMode = 0
clkToggle = 0
clkCommit = 0
patsLoaded = 0
useFwScan = 0
rxClk = 0
bertClk = 0
tLsb = 0
frcSyncDur = 0
frcSyncThr = 0
sysClk = -1
txTrig = 0
rxTrig = 0   # User control disabled since it does not seem to work on SV3D.
cdrBnd = -1
jitMode = -1 # Default to no change
jitFreq = 0
jitAmp  = 0
jitRand = 0
errSpds = []
errPins = 0
bertSyncCnt = 3000
startPatSlot = 0
endPatSlot = 128
wordsPerSlot = -1
rawPat = 0

LsbMsbSwap = [  0x00, 0x80, 0x40, 0xC0, 0x20, 0xA0, 0x60, 0xE0, 0x10, 0x90, 0x50, 0xD0, 0x30, 0xB0, 0x70, 0xF0,
                0x08, 0x88, 0x48, 0xC8, 0x28, 0xA8, 0x68, 0xE8, 0x18, 0x98, 0x58, 0xD8, 0x38, 0xB8, 0x78, 0xF8,
                0x04, 0x84, 0x44, 0xC4, 0x24, 0xA4, 0x64, 0xE4, 0x14, 0x94, 0x54, 0xD4, 0x34, 0xB4, 0x74, 0xF4,
                0x0C, 0x8C, 0x4C, 0xCC, 0x2C, 0xAC, 0x6C, 0xEC, 0x1C, 0x9C, 0x5C, 0xDC, 0x3C, 0xBC, 0x7C, 0xFC,
                0x02, 0x82, 0x42, 0xC2, 0x22, 0xA2, 0x62, 0xE2, 0x12, 0x92, 0x52, 0xD2, 0x32, 0xB2, 0x72, 0xF2,
                0x0A, 0x8A, 0x4A, 0xCA, 0x2A, 0xAA, 0x6A, 0xEA, 0x1A, 0x9A, 0x5A, 0xDA, 0x3A, 0xBA, 0x7A, 0xFA,
                0x06, 0x86, 0x46, 0xC6, 0x26, 0xA6, 0x66, 0xE6, 0x16, 0x96, 0x56, 0xD6, 0x36, 0xB6, 0x76, 0xF6,
                0x0E, 0x8E, 0x4E, 0xCE, 0x2E, 0xAE, 0x6E, 0xEE, 0x1E, 0x9E, 0x5E, 0xDE, 0x3E, 0xBE, 0x7E, 0xFE,
                0x01, 0x81, 0x41, 0xC1, 0x21, 0xA1, 0x61, 0xE1, 0x11, 0x91, 0x51, 0xD1, 0x31, 0xB1, 0x71, 0xF1,
                0x09, 0x89, 0x49, 0xC9, 0x29, 0xA9, 0x69, 0xE9, 0x19, 0x99, 0x59, 0xD9, 0x39, 0xB9, 0x79, 0xF9,
                0x05, 0x85, 0x45, 0xC5, 0x25, 0xA5, 0x65, 0xE5, 0x15, 0x95, 0x55, 0xD5, 0x35, 0xB5, 0x75, 0xF5,
                0x0D, 0x8D, 0x4D, 0xCD, 0x2D, 0xAD, 0x6D, 0xED, 0x1D, 0x9D, 0x5D, 0xDD, 0x3D, 0xBD, 0x7D, 0xFD,
                0x03, 0x83, 0x43, 0xC3, 0x23, 0xA3, 0x63, 0xE3, 0x13, 0x93, 0x53, 0xD3, 0x33, 0xB3, 0x73, 0xF3,
                0x0B, 0x8B, 0x4B, 0xCB, 0x2B, 0xAB, 0x6B, 0xEB, 0x1B, 0x9B, 0x5B, 0xDB, 0x3B, 0xBB, 0x7B, 0xFB,
                0x07, 0x87, 0x47, 0xC7, 0x27, 0xA7, 0x67, 0xE7, 0x17, 0x97, 0x57, 0xD7, 0x37, 0xB7, 0x77, 0xF7,
                0x0F, 0x8F, 0x4F, 0xCF, 0x2F, 0xAF, 0x6F, 0xEF, 0x1F, 0x9F, 0x5F, 0xDF, 0x3F, 0xBF, 0x7F, 0xFF]


revision = "WAF 2017-06-21 4:30"
print("DbgHeliosScan", revision)

#--------------------------------------------------------------------------------------
usage = """dbgHeliosScan:
  Reads programmed data-rate and performs an eye-scan (phase offset) NO compare-level change

Optional Parameters:
    -slot=x    : Select board in slotX to display. default is first HSI1x/2x detected.
	-dlog=x    : Datalog flags, 255 turns on debug dlogs
	-eyeMeas=V[xV] : Do EyeMeas with +/-mV. [xV step size] or 21 steps: 300x5 = +/-300mv in 5mv steps
    -timeLsb=x : Use x as pico-sec lsb for scan.
	-tloop=#   : Loop on userPattern / Toggle patten scan N times.
	  -dumpversion : Dump Personality ID and HwFwSw IDs
	  -toggleversion : Toggle between personalities, if FW supports it
    -dumpsetup : Dump setup of SV3C registers
    -dumpdelay : Dump the coarse and fine delay setup of SV3C registers
    -dispmem   : Display patternMemory
    -stpatslot=# : Start slot for dumping pat memory
    -endpatslot=# : End slot for dumping pat memory
    -wordsperslot=# : Words per slot
    -rawpat : display raw pattern data, by default displays swapped data (original user load)
    -clearmem  : Clear patternMemory
    -clearerrs : Clear error status registers
    -softReset : Do soft reset (0x02f0 = 1)
    -fullReset : Do full reset (0x02fe = 1)
    -reFlash   : Trigger SV3D to reload from flash memory
	-dosync    : Do Sync then scan, default no sync.
	-dotx      : Do TxRestart, Sync then scan, no setup.
	-dosetup   : Do setup, also include sync & scan.
	-noeye=x   : Do not eyemeas on pins (32bit-bitMask), includes quiet 
	-dbgcap=L[xR] : Do debugcapture on Lane# 1-32 [x bit RepRate].
   Setup Includes:  These are ignored if nosetup
	-prbs=#    : Do prbs test (default= Prbs7)
	-tog       : Do toggle test
	-k28p5     : Do K28p5 pat test
	-div16     : Do Toggle with 16-1s, 16-0s
	-div32     : Do Toggle with 32-1s, 32-0s
	-div64     : Do Toggle with 64-1s, 64-0s
	-div256    : Do Toggle with 256-1s, 256-0s
	-div1k     : Do Toggle with 1024-1s, 1024-0s (May have max data-rate limit of 2Gbs)
	-walk      : Do Walking pat test
	-uniq      : Do Unique pat test
	-txTrig=x  : TxHwTrig: 0= Sw, 1= Use HwTrig1, 2= Use HwTrig2, 9= SDU-Event on HwTrig1
	-clktog    : Maintain toggle on lanes 1 & 17.
	-rxClk=x   : RxClk (0x43c): 0=sysRef, 1=extracted
	-bertClk=x : Bert compute engine clock (0x43f): 0=internal, 1=Chan1/17 RxClk selection
	-path=x    : Data/MeasPath (0x432 invert): 0=Data(Bert), 1=Meas(Scope)(d)
	-sync=x    : Sync type: 0=Scope(d), 1=Bert
	-sysclk=x  : System clock: 0=internal, 1=external
	-quiet=x   : Force pins (32bit-bitMask) to 0's pattern
	-quiet1=x  : Force pins (32bit-bitMask) to 1's pattern
	-clkcmt    : Always to a clock Commit
	-tolbrd    : Do test to loadboard (default)
	-internal  : Do test using internal loopback
    -frcdur=x  : Userdefined bit duration for measurement
    -frcthr=x  : Userdefined bit-err check for sync detection
	-mlist=AxBxC : Speed loop: A=Start, B=End, C=StepSize in MBit
	-mhz=x     : Prbs Speed in MBit
	-mbit=x    : Prbs Speed in MBit
	-vswing=x  : Prbs Swing in mV

	-txphase=x     : Phase delay pins (32bit-bitMask) to address the 32 TX pins delay settings (works with -txdly, -txuisteps, and -txfinesteps )
        -txdly=x       : Floating point value in ps; sets coarse and fine delay values (do not use with -txuisteps or -txfinesteps)
        -txuisteps=x   : TX UI Delay Steps. UI is data rate dependant. Valid range: 0 to 2048 (do not use with -txdly)
        -txfinesteps=x : TX Fine Delay Steps in fs. Valid range: 0 to 600,000 (do not use with -txdly)

	-preemph=x : Tx-PreEmphasis: 0xAABBCC00. AA=PreEmp(+/-15), BB=Post1(+31:0), CC=Post2(+15:-15)
	-equgain=x : Rx-Equalization&Gain: 0xAABB:  AA=Gain(4:0), BB=Equalization(15:0) 
	-fwscan    : Use Firmware Scan mode for UI walk (0x650)
	-cdrband=x : CDR bandwitdh 0-3. 0=High.2=Medium,3=Low (0=Default)
    -nopatload : Skip loading patterns (re-use prior load)
    -nojit     : Turn jitter off
    -jitamp=x  : Jitter amplitude (in ps)
    -jitfreq=x : Jitter amplitude (float in MHz)
    -jitrand=x : Random Jitter amplitude (in ps)
"""
#	-uniq      : Do unique pattern

def processMyArgs():
	global slotRsrc
	global dlgFlags
	global lbrdType
	global testMode
	global patMode
	global togLoops
	global quietPins
	global quietOnes
	global noeyePins
	global prbsPoly
	global spdList
	global prbsSpd
	global prbsLvl
	global memCtrl
	global dumpFwVer
	global toggleFwVer
	global dumpSetup
	global dumpDelay
	global resetMode
	global eyeScan
	global dataPath
	global syncType
	global clkToggle
	global clkCommit
	global useFwScan
	global rxClk
	global bertClk
	global tLsb
	global sysClk
	global txTrig
	global rxTrig
	global txPhasePins
	global txDelay
	global txUISteps
	global txFineSteps
	global txPreEmph
	global rxEquGain
	global cdrBnd
	global frcSyncDur
	global frcSyncThr
	global patsLoaded
	global jitMode
	global jitFreq
	global jitAmp
	global jitRand
	global dbgcap
        global startPatSlot
        global endPatSlot
        global wordsPerSlot
        global rawPat
        
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) == 1):
			if (cmd == "-prbs"): 
				prbsPoly = 7
				patMode = 0
				testMode = 7
			elif (cmd == "-tog"): 
				patMode = 1
				testMode = 7
			elif (cmd == "-k28p5"): 
				patMode = 2
				testMode = 7
			elif (cmd == "-uniq"): 
				patMode = 3
				testMode = 7
			elif (cmd == "-walk"): 
				patMode = 4
				testMode = 7
			elif (cmd == "-div16"): 
				patMode = 5
				testMode = 7
			elif (cmd == "-div32"): 
				patMode = 6
				testMode = 7
			elif (cmd == "-div64"): 
				patMode = 7
				testMode = 7
			elif (cmd == "-div256"): 
				patMode = 8
				testMode = 7
			elif (cmd == "-div1k"): 
				patMode = 9
				testMode = 7
			elif (cmd == "-clearmem"): 
				memCtrl= -1
				testMode = 0
			elif (cmd == "-dispmem"): 
				memCtrl= 1
				testMode = 0
			elif (cmd == "-rawpat"):
                                rawPat = 1

			elif (cmd == "-tolbrd"): lbrdType = 0
			elif (cmd == "-fwscan"): useFwScan = 1
			elif (cmd == "-internal"): lbrdType = -1
			elif (cmd == "-dosync"): testMode = 3
			elif (cmd == "-dotx"):   testMode = 0xb
			elif (cmd == "-dosetup"):  testMode = 7
			elif (cmd == "-clearerrs"): resetMode= 1
			elif (cmd == "-nopatload"): patsLoaded= 1
			elif (cmd == "-nojit"): jitMode = 0 # force jitter off
			elif (cmd == "-softreset"):
				resetMode= 2
				testMode = 0
			elif (cmd == "-fullreset"): 
				resetMode= 3
				testMode =0
			elif (cmd == "-reflash"): 
				resetMode= 4
				testMode =0
			elif (cmd == "-dumpversion"):
				testMode = 0
				dumpFwVer = 1
			elif (cmd == "-toggleversion"):
				testMode = 0
				toggleFwVer = 1
			elif (cmd == "-dumpsetup"):  
				testMode = 0
				dumpSetup = 1
			elif (cmd == "-dumpdelay"):  
				testMode = 0
				dumpDelay = 1
			elif (cmd == "-clktog"): clkToggle = 1
			elif (cmd == "-clkcmt"): clkCommit = 1
			else: err = 1
		elif (len(asplit) != 2): err = 1
		elif (cmd == "-slot"): 
			slotRsrc = "Slot"+asplit[1]
		elif (cmd == "-prbs"): 
			prbsPoly = int(asplit[1])
			patMode = 0
			testMode = 7
		elif (cmd == "-dlog"): dlgFlags = int(asplit[1])
		elif (cmd == "-frcdur"): frcSyncDur = int(asplit[1])
		elif (cmd == "-frcthr"): frcSyncThr = int(asplit[1])
		elif (cmd == "-mhz"):  prbsSpd = float(asplit[1])*1e6
		elif (cmd == "-mbit"):  prbsSpd = float(asplit[1])*1e6
                elif (cmd == "-stpatslot"): startPatSlot = int(asplit[1])
                elif (cmd == "-endpatslot"): endPatSlot = int(asplit[1])
                elif (cmd == "-wordsperslot"): wordsPerSlot = int(asplit[1])

		elif (cmd == "-mlist"):  
			spdParams = asplit[1].split('x')
			if len(spdParams) != 3: err =1
			else:
				spdB = wS = float(spdParams[0])*1e6
				spdE = wE = float(spdParams[1])*1e6
				spdS = wI = float(spdParams[2])*1e6

				if spdE < spdB: 
					spdE = wS
					spdB = wE
					wI = -spdS

				if spdE > 12.8e9: err=1
				elif spdB <  400e6: err=1
				elif spdS <    1e6: err=1
				else:
					while spdB <= spdE:
						spdList.append(wS)
						wS += wI
						spdB += spdS


		elif (cmd == "-vswing"): prbsLvl = int(asplit[1])
		elif (cmd == "-timelsb"): tLsb = int(asplit[1])
		elif (cmd == "-eyemeas"): eyeScan = asplit[1]
		elif (cmd == "-tloop"): togLoops = int(asplit[1])
		elif (cmd == "-tolbrd"): lbrdType = int(asplit[1],0)
		elif (cmd == "-dbgcap"):
			laneId  = 0
			repRate = 0
			dval = asplit[1].split('x')
			if (len(dval) < 1 or len(dval) > 2): err = 1
			else:
				laneId  = int(dval[0])
				if (len(dval) == 2): repRate = int(dval[1])
				testMode = 0
				dbgcap = [laneId, repRate] # RepRate can be 0.
		elif (cmd == "-path"): 
			dataPath = int(asplit[1])
			if (syncType < 0): syncType = dataPath^1
		elif (cmd == "-sync"): syncType = int(asplit[1])
		elif (cmd == "-txtrig"): txTrig = int(asplit[1])
		#elif (cmd == "-rxtrig"): rxTrig = int(asplit[1])
		elif (cmd == "-rxclk"): rxClk = int(asplit[1])
		elif (cmd == "-bertclk"): bertClk = int(asplit[1])
		elif (cmd == "-sysclk"): sysClk = int(asplit[1])
		elif (cmd == "-cdrband"): 
			cdrBnd = int(asplit[1])
			clkCommit = 1
		elif (cmd == "-txphase"):  txPhasePins = int(asplit[1],0)
		elif (cmd == "-txdly"):    txDelay = float(asplit[1])
		elif (cmd == "-txuisteps"):  txUISteps = int(asplit[1])
		elif (cmd == "-txfinesteps"): txFineSteps = int(asplit[1])
		elif (cmd == "-preemph"): txPreEmph = int(asplit[1],0)
		elif (cmd == "-equgain"): rxEquGain = int(asplit[1],0)
		elif (cmd == "-jitamp"): 
			jitMode = 1
			jitAmp = int(asplit[1])
		elif (cmd == "-jitfreq"): 
			jitMode = 1
			jitFreq = int(float(asplit[1])*1e6)
		elif (cmd == "-jitrand"): 
			jitMode = 1
			jitRand = int(asplit[1])
		elif (cmd == "-quiet") or (cmd == "-quiet0"): 
			quietPins |= int(asplit[1],0)
			noeyePins |= quietPins
		elif (cmd == "-quiet1"): 
			quietOnes |= int(asplit[1],0)
			quietPins |= quietOnes
			noeyePins |= quietPins
		elif (cmd == "-noeye"): 
			noeyePins = int(asplit[1],0)
		elif (cmd == "-caphost"): pass # CAP picks this up.
		elif (cmd == "-capport"): pass # CAP picks this up.
		else: err = 1

	return err != 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
	print(usage)
	sys.exit()

eFolder = 0
bckMsg = 0

if inTester > 0:
	import Sv3AccessXCerra
	Sv3AccessXCerra.rsrcName = slotRsrc
	Sv3Access = Sv3AccessXCerra

	eFolder = Sv3AccessXCerra.TesterBus.tbus.getArea("Event.Folder")
	eFolder.cacheS("Create","GenTrig")
	eFolder.cacheS("Select","Trigger0")
	bckMsg = eFolder.getArea("AddMessage")
	activity = Sv3AccessXCerra.TesterBus.tbus.getArea("Event.Intent")
	activity.cacheS("HWContext.Resource", slotRsrc)
	activity.cacheS("Name","User")
	activity.setS("Value","User7")
	bckMsg.setArea("Action",activity)
	eFolder.cacheS("HWContext.Resource", "AllSystemResources")
	eFolder.invoke("Allocate")
	eFolder.invoke("Register")

elif inTester < 0:
	import Sv3AccessIESP
	Sv3Access = Sv3AccessIESP
else:
	import Sv3AccessFTDI
	Sv3Access = Sv3AccessFTDI

phex = Sv3Access.phex

############################################################################
############################################################################
def dumpSetupPin(svreg,i,offs):
	if not i:
		hwstat = svreg.read(0xfe32)
		lpstat = svreg.read(0xfe20)
		gbstat = svreg.read(0x0102)
		fanout = svreg.read(0x0146)
		rxlock = svreg.read(0x0434)
		txcsrc = svreg.read(0x053c)
		txpats = svreg.read(0x0582)
		txdiss = svreg.read(0x0334)
		bssdur = svreg.read(0x0612)
		bsyncb = svreg.read(0x0622)
		bsyncs = svreg.read(0x0642)
		clkref = svreg.read(0x0810)
		clkfrq = svreg.read(0x0812)

		print(" Hw,Lp,Global Stat:", phex([hwstat, lpstat, gbstat]), \
			" Fanout Mode:", phex(fanout), \
			" TxRunning:", phex(txpats), \
			" TxDisStat:", phex(txdiss), \
			" CdrLock:", phex(rxlock), \
			" TxClk:", phex([txcsrc]), \
			" Bert:", phex([bssdur, bsyncb, bsyncs]), \
			" Clk:", [clkref, clkfrq])

	rselct = svreg.read(0x0232)

	txprbs = svreg.read(0x0330)
	txscon = svreg.read(0x0304)
	txdpat = svreg.read(0x0504)
	txinv  = svreg.read(0x0502)
	txvswg = svreg.read(0x0510)
	txpref = svreg.read(0x0536)
	txuidly= svreg.read(0x0552)
	txdcyc = svreg.read(0x0570)

	txJitter = ""
	txPhaseStr  = ""
	if (i<4): # Jitter is by group 1..4 (rsrc 0-3).
		txjamp = svreg.read(0x0560)
		txjfrq = svreg.read(0x0562)
		txramp = svreg.read(0x0564)
		txJitter = "TxJitter: "+phex([ txjamp, txjfrq, txramp ])
		txfinedel = svreg.read(0x0550) # Tx Fine Delay
		txPhaseStr = "TxPhase: " +str(txfinedel * 1e-15) +" (" +phex([ txfinedel ]) +")"

	rxprbs = svreg.read(0x0332)
	rxcmod = svreg.read(0x0432)
	rxcsrc = svreg.read(0x043c)
	rxcsrf = svreg.read(0x043f)
	rxinv  = svreg.read(0x0402)
	rxvofs = svreg.read(0x0410)
	rxpdly = svreg.read(0x0440)
	rxdcgn = svreg.read(0x0456)
	rxeqc  = svreg.read(0x0458)
	rxbdw  = svreg.read(0x0460)

	bdpat  = svreg.read(0x0604)
	bcmpmd = svreg.read(0x0608)
	bcntmd = svreg.read(0x0610)
	bsster = svreg.read(0x0624)

	print(" Chan[", i+offs, "]:", phex([rselct]), \
"Tx setup:", phex([txprbs, txscon, txdpat, txinv, txvswg, txpref, txuidly, txdcyc ],0,16), \
"Rx setup:", phex([rxprbs, rxcmod, rxcsrc, rxcsrf, rxinv, rxvofs, rxpdly, rxdcgn, rxeqc, rxbdw],0,16), \
"Bert setup:", phex([bdpat, bcmpmd, bcntmd, bsster]), txJitter, txPhaseStr)

############################################################################

def dumpDelayPin(svreg,i,offs,decLSB):
        if not i:
                hwstat = svreg.read(0xfe32)
                lpstat = svreg.read(0xfe20)
                gbstat = svreg.read(0x0102)

                print(" Hw,Lp,Global Stat:", phex([hwstat, lpstat, gbstat]))

        txuidly= svreg.read(0x0552)

        txPhaseStr  = ""
        if (i<4): # Jitter is by group 1..4 (rsrc 0-3).
                txfinedel   = svreg.read(0x0550) # Tx Fine Delay
                txfinesteps = txfinedel - (-300000)
                txfineval   = txfinesteps / 1000.0
		if (offs == 1):
			if (i == 0): txPhaseStr  = "fDly: %9.3fpS (%6d steps, regVal %6d) Chan [   1   2   3   4  ]" % (txfineval, txfinesteps, txfinedel)
			if (i == 1): txPhaseStr  = "fDly: %9.3fpS (%6d steps, regVal %6d) Chan [   5   6   7   8  ]" % (txfineval, txfinesteps, txfinedel)
			if (i == 2): txPhaseStr  = "fDly: %9.3fpS (%6d steps, regVal %6d) Chan [   9  10  13  14  ]" % (txfineval, txfinesteps, txfinedel)
			if (i == 3): txPhaseStr  = "fDly: %9.3fpS (%6d steps, regVal %6d) Chan [  11  12  15  16  ]" % (txfineval, txfinesteps, txfinedel)
		if (offs == 17):
			if (i == 0): txPhaseStr  = "fDly: %9.3fpS (%6d steps, regVal %6d) Chan [  17  18  19  21  ]" % (txfineval, txfinesteps, txfinedel)
			if (i == 1): txPhaseStr  = "fDly: %9.3fpS (%6d steps, regVal %6d) Chan [  20  22  23  24  ]" % (txfineval, txfinesteps, txfinedel)
			if (i == 2): txPhaseStr  = "fDly: %9.3fpS (%6d steps, regVal %6d) Chan [  25  26  29  30  ]" % (txfineval, txfinesteps, txfinedel)
			if (i == 3): txPhaseStr  = "fDly: %9.3fpS (%6d steps, regVal %6d) Chan [  27  28  31  32  ]" % (txfineval, txfinesteps, txfinedel)

        chan = i+offs
        txCoarseDel = 768 - txuidly
        txCoarseVal = (txCoarseDel * decLSB)
        print(" Chan[%2d]: cDly: %9.3fpS  (%3d steps, regVal %6d) %s" % (chan, txCoarseVal, txCoarseDel, txuidly, txPhaseStr))


############################################################################

def dumpFwVersion(svreg):

	personalityId = convertToString(svreg.dmaRead(0x208,6))
	hwfwswRev	= convertToString(svreg.dmaRead(0x202,6))
	print " Personality ID: " + personalityId
	print " HwFwSw IDs: " + hwfwswRev

############################################################################

def toggleFwVersion(svreg):

	print " HSI2x switching personality"
	svreg.write(0x02fb,0)
	print " delaying 5 seconds for reconfiguration..."
	time.sleep(5)		# allow 5 seconds to recover

	personalityId = convertToString(svreg.dmaRead(0x208,6))
	hwfwswRev	= convertToString(svreg.dmaRead(0x202,6))
	print " Personality ID: " + personalityId
	print " HwFwSw IDs: " + hwfwswRev

############################################################################

def dumpSetupList(svreg,rsrc,offs):
	i = 0
	rIter = rsrc.getResourceItemIter()
	while not rIter.atEnd() and i<16:
		svreg.setResource(rIter.getResource())
		dumpSetupPin(svreg,i,offs)
		next(rIter)
		i+=1
	svreg.setResource(rsrc) # Always restore to whole group

############################################################################

def dumpDelayList(svreg,rsrc,offs):
        i = 0
        rIter = rsrc.getResourceItemIter()
        decLSB = 0  # in pico seconds
        while not rIter.atEnd() and i<16:
                svreg.setResource(rIter.getResource())
                if not i:
                        dataRate = (svreg.read64(0x831) / 1e7)
                        if dataRate == 0: dataRate = 500
                        uiSize = (1.0 / dataRate) * 1.0e+6
                        dataRatio = svreg.read(0x840)
                        if dataRatio == 0: dataRatio = 16
                        decLSB = uiSize / dataRatio

                dumpDelayPin(svreg,i,offs,decLSB)
                next(rIter)
                i+=1
        svreg.setResource(rsrc) # Always restore to whole group

############################################################################

def getScanChar(val, merr):
	if (val == 0):      return '*'
	if (val > merr/4):  return ' '
	if (val > merr/16): return '.'
	return 'o'

def makeHeader(stepVal, scanStep, npoints, uiSize):
	hstr = "+"
	state = 0
	for y in range(npoints):
		if state == 0:
			if stepVal > -uiSize/2:
				hstr += '|'
				state = 1
			else: hstr+= '-'
		elif state == 1:
			if stepVal < uiSize/2: hstr+= '-'
			else:
				hstr += '|'
				state = 2
		else: hstr+= '-'
		stepVal += scanStep
	hstr += "+"
	return hstr

def prntScanRslt(scanRslt, uiSize, chanOffs, skipChans):
	npoints = len(scanRslt) # width
	if npoints < 2: return 0
	nchans = len(scanRslt[0][1]) # numChannels
	if nchans < 1: return 0

	merr = scanRslt[0][1][0]
	if (scanRslt[-1][1][0] > merr):
		merr = scanRslt[-1][1][0]		
	if (scanRslt[npoints/4][1][0] > merr):
		merr = scanRslt[npoints/4][1][0]		

	scanStart = scanRslt[0][0]
	scanEnd   = scanRslt[-1][0]
	scanStep  = scanRslt[1][0]-scanStart

	errmask = 0
	hstr = "            "+makeHeader(scanStart, scanStep, npoints, uiSize)
	print(hstr, "   Scan:", str(int(scanStart/1e-12))+"pS to", str(int(scanEnd/1e-12))+"pS,", "Max ErrCount=", merr) 
	for x in range(nchans):
		if ((1 << x) & skipChans): 
			continue

		estr = " Chan[ "+str(x+1+chanOffs)
		if len(estr)<9: estr+=' '
		estr += "] = "
		noMeas = " == **NoMeas**"
		minTime = scanEnd
		maxTime = scanStart
		for y in range(npoints):
			val = scanRslt[y][1][x]
			if val == 0 and minTime > scanRslt[y][0]: minTime = scanRslt[y][0]
			if val == 0 and maxTime < scanRslt[y][0]: maxTime = scanRslt[y][0]
			schar = getScanChar(val, merr)
			if (schar != ' '): noMeas = ""
			estr += schar
		print(estr, "        ", (minTime/1e-12), "pS", (maxTime/1e-12), "pS", noMeas)
		if noMeas:
			errmask |= 1<<(x+chanOffs)
	
	print(hstr, "   UI:", (-uiSize/2e-12), "pS to", (uiSize/2e-12), "pS, StepSize=", (scanStep/1e-12), "pS")
	return errmask

def prntEyeRslt(eyeRslt, uiSize):
	# EyeRslt[x]= [vCompLevel, list[x]: [point, [countErrArray] ] ]
	nlevels = len(eyeRslt) # Eye height
	if nlevels < 2: return
	scanRslt = eyeRslt[0][1]
	npoints = len(scanRslt) # Eye width
	if npoints < 2: return
	nchans = len(scanRslt[0][1]) # numChannels
	if nchans < 1: return

	merr = scanRslt[0][1][0]
	if (scanRslt[-1][1][0] > merr):
		merr = scanRslt[-1][1][0]		
	if (scanRslt[npoints/4][1][0] > merr):
		merr = scanRslt[npoints/4][1][0]		

	scanStart = scanRslt[0][0]
	scanEnd   = scanRslt[-1][0]
	scanStep  = scanRslt[1][0]-scanStart

	hstr = makeHeader(scanStart, scanStep, npoints, uiSize)
	print("Scan:", str(int(scanStart/1e-12))+"pS to", str(int(scanEnd/1e-12))+"pS,", "Max ErrCount=", merr) 
	for x in range(nchans):
		if (noeyePins & (1<<x)):
			continue
		phrd = " Chan[ "+str(x+1)
		if len(phrd)<9: phrd+=' '
		phrd += "]"
		print(phrd, hstr)

		for y in range(nlevels):
			vstr = str(int(eyeRslt[y][0] / 1000))+"mV :"
			estr = "  "
			while (len(vstr) + len(estr) < 12): estr += " "
			estr += vstr

			scanRslt = eyeRslt[y][1]
			for z in range(npoints):
				val = scanRslt[z][1][x]
				estr += getScanChar(val, merr)
			print(estr)

	print("          ", hstr, "   Expected UI:", int(-uiSize/2e-12), "pS to", int(uiSize/2e-12), "pS, StepSize=", int(scanStep/1e-12), "pS")

def convertToString(dmaArr):
	mstr = "" 
	for x in dmaArr:
		for i in range(4):
			mstr += chr(x&0xff)
			x >>= 8
	return mstr

############################################################################
############################################################################
class HeliosInstr:
	"""HeliosInstrument class with direct access to rsrc/bus objects"""

	def __init__(self, svMain):
		"""HeliosInstrument created from firstRsrcItem of resource"""
		self.svMain  = svMain
		self.rsrcA   = svMain.rsrcA
		self.rsrcB   = svMain.rsrcB
		self.sv3a    = svMain.sv3a
		self.sv3b    = svMain.sv3b
		self.txDram  = 0 # Tx Dram flag

		## Find SV3 id info.
		self.rev           = self.sv3a.read(0x206)
		self.personalityId = convertToString(self.sv3a.dmaRead(0x208,6))
		self.hwfwswRev	= convertToString(self.sv3a.dmaRead(0x202,6))

		pvar = self.personalityId[10:12]
		prev = self.personalityId[13:16]
		try:    irev = int(prev,0)
		except: irev = 10
		if pvar == "09":
			self.ARxMask = 0x6fe7  # RX 1,2,3,6-12,14,15
			self.BRxMask = 0x5fdb  # RX 17,18,20,21,23-29,31
			if irev >= 10: self.txDram = 1
		else:
			self.ARxMask = 0xffff
			self.BRxMask = 0xffff

	def doReset(self, mode):
		if mode == 2:
			print(" **** performing SV3D soft reset") 
			self.sv3a.write(0x02f0,1)
			self.sv3b.write(0x02f0,1)
			time.sleep(1) # allow 1 seconds to recover
		elif mode == 3:
			print(" **** performing SV3D restore defaults") 
			self.sv3a.write(0x02fe,1)
			self.sv3b.write(0x02fe,1)
			time.sleep(1) # allow 1 seconds to recover
		else:
			# Just clear errors
			self.sv3a.write(0x0106,0xffffffff)
			self.sv3b.write(0x0106,0xffffffff)
			self.sv3a.write(0xfe36,0xffffffff)
			self.sv3b.write(0xfe36,0xffffffff)
			aArb = self.sv3a.read64(0x0926)
			bArb = self.sv3b.read64(0x0926)
			print(" **** Error status cleared: ArbReturn:", phex([aArb, bArb]), aArb/1e7, bArb/1e7)
		

	def loadPattern(self):
		# With old data storage is in each seqment.
		# On image 09A010 (and later) Tx data needs loaded to both sides but only SideA has actual storage.
		for reg in [self.sv3a, self.sv3b]:
			reg.write(0x232,0) #Load patLoc 0 with 0 pattern: Matching HeliiosIDriver.
			reg.dmaWrite(0x310,[0])
			reg.write(0x232,1) #Load patLoc 1 with 0 pattern: Matching HeliiosIDriver.
			reg.dmaWrite(0x310,[0xffffffff,0xffffffff])
			reg.write(0x232,2) #Load patLoc 2 with toggle pattern: Matching HeliiosIDriver.
			reg.dmaWrite(0x310,[0xaaaaaaaa])
			reg.write(0x232,3) #Load patLoc 3 with k28p5:0x3eb05  Matching HeliiosIDriver.
			reg.dmaWrite(0x310,[0xeb53b03e,0x53b03e05,0xb03e05eb,0x3e05eb53,0x05eb53b0])
			reg.write(0x232,4) #Load patLoc 4 with Div16
			reg.dmaWrite(0x310,[0x0000ffff,0x0000ffff,0x0000ffff,0x0000ffff])
			reg.write(0x232,5) #Load patLoc 5 with Div32
			reg.dmaWrite(0x310,[0x0,0xffffffff,0,0xffffffff])
			reg.write(0x232,6) #Load patLoc 6 with Div64
			reg.dmaWrite(0x310,[0,0,0xffffffff,0xffffffff])
			reg.write(0x232,7) #Load patLoc 7 with Div256 == Max fit in 512 bits
			reg.dmaWrite(0x310,[0,0,0,0, 0,0,0,0, 
								0xffffffff,0xffffffff,0xffffffff,0xffffffff, 0xffffffff,0xffffffff,0xffffffff,0xffffffff])
			reg.write(0x232,8) #Load patLoc 8 with Div1k
			reg.dmaWrite(0x310,[0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 
								0xffffffff,0xffffffff,0xffffffff,0xffffffff, 0xffffffff,0xffffffff,0xffffffff,0xffffffff,
								0xffffffff,0xffffffff,0xffffffff,0xffffffff, 0xffffffff,0xffffffff,0xffffffff,0xffffffff,
								0xffffffff,0xffffffff,0xffffffff,0xffffffff, 0xffffffff,0xffffffff,0xffffffff,0xffffffff,
								0xffffffff,0xffffffff,0xffffffff,0xffffffff, 0xffffffff,0xffffffff,0xffffffff,0xffffffff])
		
			for x in range(16):
				reg.write(0x232,x+16) #Load patLoc 16-32 with unique pattern
				dataPat = 0xaa7860fa
				dataPat |= (x/8 * 0x10000)
				dataPat |= ((x%8) * 0x200)
				reg.dmaWrite(0x310,[dataPat])

			for x in range(32):
				reg.write(0x232,x+32)  #Load patLoc 16-31 with walking pattern
				dataPat = 1 << x
				reg.dmaWrite(0x310,[0x0000ff00,dataPat])
			
		self.sv3a.setResource(self.rsrcA) # Restore resource setup
		self.sv3b.setResource(self.rsrcB)

	def loadRxPat(self):
		for reg in [self.sv3a, self.sv3b]:
			reg.write(0x232,0) #Load patLoc 0 with 0 pattern: Matching HeliiosIDriver.
			reg.dmaWrite(0x360,[0])
			reg.write(0x232,1) #Load patLoc 1 with 0 pattern: Matching HeliiosIDriver.
			reg.dmaWrite(0x360,[0xffffffff,0xffffffff])
			reg.write(0x232,2) #Load patLoc 2 with toggle pattern: Matching HeliiosIDriver.
			reg.dmaWrite(0x360,[0xaaaaaaaa])
			reg.write(0x232,3) #Load patLoc 3 with k28p5: Matching HeliiosIDriver.
			reg.dmaWrite(0x360,[0xeb53b03e,0x53b03e05,0xb03e05eb,0x3e05eb53,0x05eb53b0])
			reg.write(0x232,4) #Load patLoc 4 with Div16
			reg.dmaWrite(0x360,[0x0000ffff,0x0000ffff,0x0000ffff,0x0000ffff])
			reg.write(0x232,5) #Load patLoc 5 with Div32
			reg.dmaWrite(0x360,[0x0,0xffffffff,0,0xffffffff])
			reg.write(0x232,6) #Load patLoc 6 with Div64
			reg.dmaWrite(0x360,[0,0,0xffffffff,0xffffffff])
			reg.write(0x232,7) #Load patLoc 7 with Div256 == Max fit in 512 bits
			reg.dmaWrite(0x360,[0,0,0,0, 0,0,0,0, 
								0xffffffff,0xffffffff,0xffffffff,0xffffffff, 0xffffffff,0xffffffff,0xffffffff,0xffffffff])
			reg.write(0x232,8) #Load patLoc 8 with Div1k
			reg.dmaWrite(0x360,[0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 
								0xffffffff,0xffffffff,0xffffffff,0xffffffff, 0xffffffff,0xffffffff,0xffffffff,0xffffffff,
								0xffffffff,0xffffffff,0xffffffff,0xffffffff, 0xffffffff,0xffffffff,0xffffffff,0xffffffff,
								0xffffffff,0xffffffff,0xffffffff,0xffffffff, 0xffffffff,0xffffffff,0xffffffff,0xffffffff,
								0xffffffff,0xffffffff,0xffffffff,0xffffffff, 0xffffffff,0xffffffff,0xffffffff,0xffffffff])

			for x in range(16):
				reg.write(0x232,x+16) #Load patLoc 32-47 with unique pattern
				dataPat = 0xaa7860fa
				dataPat |= ((x/8) * 0x10000)
				dataPat |= ((x%8) * 0x200)
				reg.dmaWrite(0x360,[dataPat])

			for x in range(32):
				reg.write(0x232,x+32)  #Load patLoc 16-31 with walking pattern
				dataPat = 1 << x
				reg.dmaWrite(0x360,[0x0000ff00,dataPat])

		self.sv3a.setResource(self.rsrcA) # Restore resource setup
		self.sv3b.setResource(self.rsrcB)


	def genHwTrig(self,trigId):
		if (trigId == 1):
			self.svMain.seg1.write(0x218,0x080b00)
			self.svMain.seg1.write(0x218,0x00b000)
			self.svMain.seg1.write(0x218,0x010000)
		else:
			self.svMain.seg1.write(0x218,0x200e00)
			self.svMain.seg1.write(0x218,0x00e000)
			self.svMain.seg1.write(0x218,0x020000)
		self.svMain.seg1.RS(0x218)


	def genBackplaneTrig(self):
		if not eFolder: return
		if not bckMsg:  return
		self.svMain.seg1.write(0x218,0x000c330f) # Select EV7 from backplane
		eFolder.setArea("Generate", bckMsg) # Generate Eventa

	def setDataRate(self, mProg):
		tval = int(mProg*10)
		rval = self.sv3b.read64(0x830) # Read current value 
		sttim = self.svMain.getTimeMark()
		if (rval != tval):
			if sysClk > 0:
				self.sv3a.write(0x812,100000)
				self.sv3a.write(0x810,0)
				self.sv3b.write(0x812,100000)
				self.sv3b.write(0x810,0)
				print("Wrote sysClk to 100MHz and enabled it")
			elif sysClk == 0:
				self.sv3a.write(0x810,1)
				self.sv3b.write(0x810,1)
				print("Wrote sysClk to SV3D internal")

			self.sv3a.write64(0x830,tval)	
			self.sv3b.write64(0x830,tval)
		elif not clkCommit:
			print(" Skipping DataRate setup, already at ", rval/1.0e7, "MBps")
			return 0

		if (cdrBnd != -1):
			self.sv3a.write(0x460,cdrBnd)
			self.sv3b.write(0x460,cdrBnd)

		self.sv3a.write(0x880,1)
		self.sv3b.write(0x880,1)
		self.svMain.busyWait("ClockCommit", 60.0, dlgFlags & 0x2) # use 1 minute time-out

		# Target Select maybe wiped out from clkCommit, reset to expected value (all pins)
		self.sv3a.setResource(self.rsrcA) 
		self.sv3b.setResource(self.rsrcB) 
		self.sv3a.write(0x552,1)  # Toggle Coarse/Fine values to assure calData is applied.
		self.sv3a.write(0x550,15000)
		self.sv3b.write(0x552,1)
		self.sv3b.write(0x550,15000)
		self.sv3a.write(0x552,0)
		self.sv3a.write(0x550,0)
		self.sv3b.write(0x552,0)
		self.sv3b.write(0x550,0)

		sptim = self.svMain.getTimeMark()
		print("Speed", tval, mProg, ",   ProgramTime=", sptim-sttim, "sec")
		return 1

	def setVSwing(self, vval):
		if (vval > 1500): vval = 1000    # 1V max
		if (vval <   20): vval =   20 # 20mv Min

		vval *= 1000 # convert to uV value
		rvals = self.sv3b.dmaRead(0x510,16) # Read current value 
		if (rvals[0] == vval):
			print(" Skipping VSwing setup, already at ", rvals[0], "mV")
			return

		sttim = self.svMain.getTimeMark()
		self.sv3a.write(0x510,vval) 
		self.sv3b.write(0x510,vval) 
		dmyrd = self.sv3b.read(0x0102) # Do dummy read to determine time.
		sptim = self.svMain.getTimeMark()
		print("VSwing", vval, "uV,   ProgramTime=", sptim-sttim, "sec")

        def setTxHWPhase(self, phasePins, txUIVal, txDelayVal):
                print("\n Delay Pins:     ", phex(phasePins))
                fineRsrcA = 0
                fineRsrcB = 0
                if (phasePins & 0x0000000F): fineRsrcA |= 0x00000001 # group 1
                if (phasePins & 0x000000F0): fineRsrcA |= 0x00000002 # group 2
                if (phasePins & 0x00003300): fineRsrcA |= 0x00000004 # group 3
                if (phasePins & 0x0000CC00): fineRsrcA |= 0x00000008 # group 4
		
                if (phasePins & 0x00170000): fineRsrcB |= 0x00000001 # group 5
                if (phasePins & 0x00E80000): fineRsrcB |= 0x00000002 # group 6
                if (phasePins & 0x33000000): fineRsrcB |= 0x00000004 # group 7
                if (phasePins & 0xCC000000): fineRsrcB |= 0x00000008 # group 8

                # Coarse Bit Delay
                if ((txUIVal >= -1024) and (txUIVal <= 1023)):
                        if (phasePins & 0x0000ffff):
                                self.sv3a.write(0x232, (phasePins & 0x0000ffff))       # set Global Target Mask to desired lanes (A-pins)
                                self.sv3a.write(0x552, txUIVal)                        # set Tx Coarse Bit Delay (values of -1024 to +1023
                                print(" Tx UI Delay:    ", txUIVal, "(", phex(txUIVal), ") Seg: A")
                                
                        if (phasePins & 0xffff0000):
                                self.sv3b.write(0x232, (phasePins >> 16 ) & 0xffff)    # set Global Target Mask to desired lanes (B-pins)
                                self.sv3b.write(0x552, txUIVal)                        # set Tx Coarse Bit Delay (values of -1024 to +1023
                                print(" Tx UI Delay:    ", txUIVal, "(", phex(txUIVal), ") Seg: B")

                # Fine Delay
                if ((txDelayVal >= -300000) and (txDelayVal <= 300000)):
                        if (fineRsrcA & 0x0f):
                                self.sv3a.write(0x232, fineRsrcA & 0xf)                # set Global Target Mask to desired groups (A-group)
                                self.sv3a.write(0x550, txDelayVal)                     # set Tx Fine Delay (values of -500000 to +500000
                                print(" Tx Fine Delay:  ", txDelayVal, "(", phex(txDelayVal), ") Seg: A")
                        if (fineRsrcB & 0x0f):
                                self.sv3b.write(0x232, fineRsrcB & 0xf)                # set Global Target Mask to desired groups (B-group)
                                self.sv3b.write(0x550, txDelayVal)                     # set Tx Fine Delay (values of -500000 to +500000
                                print(" Tx Fine Delay:  ", txDelayVal, "(", phex(txDelayVal), ") Seg: B")

                self.sv3a.setResource(self.rsrcA) # Restore resource setup
                self.sv3b.setResource(self.rsrcB) # Restore resource setup
                print("\n")

        def setTxPhase(self):
                
                global txPhasePins # target drive-offset group identifier
                global txDelay     # delay value in ps (if -1 implies raw values were used)
                global txUISteps   # raw hw coarse delay (not to be used with txDelay)
                global txFineSteps # raw hw fine delay (not to be used with txDelay)
		validArgs = 1
                
                if txPhasePins != -1:
                        if txDelay != -1.0:
                                # calculate the hardware coarse delay (txUISteps) and fine delay (txFineSteps) values
                                print("")
                                dataRate = self.sv3a.read64(0x831) / 10
                                if dataRate == 0: dataRate = 500
                                print("dataRate:        ", (dataRate / 1e6), "Mbps")

                                uiSize = (1.0 / dataRate) * 1.0e+15
                                print("uiSize:          ", (uiSize / 1e6), "nS")

                                patRatio = self.sv3a.read(0x840)
                                if patRatio == 0: patRatio = 16
                                print("patRatio:        ", patRatio)

                                uiDelayTickSize = uiSize / patRatio
                                print("uiDelayTickSize: ", (uiDelayTickSize / 1e3), "pS")

                                userDelay = txDelay * 1.0e+3                            # convert user value from ps to fs
                                print("userDelay:       ", userDelay)
                                
                                txUISteps = int(floor(userDelay / uiDelayTickSize))       # number of coarse steps (with replicaton ratio)
                                txFineSteps = int(userDelay % uiDelayTickSize)            # number of fine steps (in femto seconds)
                                print("")

			if (txUISteps < 0):
				print(" **** Error The txUISteps must be >= 0")
				validArgs = 0
			if (txFineSteps < 0):
				print(" **** Error The txFineSteps must be >= 0")
				validArgs = 0

			if (validArgs == 1):
				self.setTxHWPhase (txPhasePins, (768 - txUISteps), (-300000 + txFineSteps))

	def setupTx(self, patSel):
		# Set TX pattern source and trigger to immediate
		self.sv3a.write(0x502,0) #Default to no invert.
		self.sv3b.write(0x502,0) 
		if (type(patSel) == type(int(0))):
			self.sv3a.write(0x504,patSel) # point all pins to selected pattern
			self.sv3b.write(0x504,patSel)
			self.sv3a.write(0x604,patSel)
			self.sv3b.write(0x604,patSel)
		elif len(patSel) <= 16:
			self.sv3a.dmaWrite(0x504,patSel) # point all pins to selected pattern
			self.sv3b.dmaWrite(0x504,patSel)
			self.sv3a.dmaWrite(0x604,patSel)
			self.sv3b.dmaWrite(0x604,patSel)
		else:
			self.sv3a.dmaWrite(0x504,patSel[0:16]) # point all pins to selected pattern
			self.sv3b.dmaWrite(0x504,patSel[16:])
			self.sv3a.dmaWrite(0x604,patSel[0:16])
			self.sv3b.dmaWrite(0x604,patSel[16:])

		if clkToggle:
			self.sv3a.write(0x232,1)
			self.sv3b.write(0x232,1)
			self.sv3a.write(0x504,0x40002) #point clock ref pins back to toggle pattern
			self.sv3b.write(0x504,0x40002)
			self.sv3a.write(0x604,0x40002)
			self.sv3b.write(0x604,0x40002)
			self.sv3a.setResource(self.rsrcA) # Restore resource setup
			self.sv3b.setResource(self.rsrcB)

		if quietPins & 0xffff:
			self.sv3a.write(0x232, quietPins & 0xffff)
			self.sv3a.write(0x504,0x40000) #point quiet pins to 0 pattern
			self.sv3a.write(0x604,0x40000)
			if (quietOnes & 0xffff):
				self.sv3a.write(0x232, quietOnes & 0xffff)
				self.sv3a.write(0x504,0x40001) #point quietOnes pins to 1 pattern
				self.sv3a.write(0x604,0x40001)
			self.sv3a.setResource(self.rsrcA) # Restore resource setup
		if quietPins & 0xffff0000:
			self.sv3b.write(0x232, (quietPins>>16) & 0xffff)
			self.sv3b.write(0x504,0x40000) #point quiet pins to 0 pattern
			self.sv3b.write(0x604,0x40000)
			if (quietOnes & 0xffff0000):
				self.sv3b.write(0x232, (quietOnes>>16) & 0xffff)
				self.sv3b.write(0x504,0x40001) #point quietOnes pins to 1 pattern
				self.sv3b.write(0x604,0x40001)
			self.sv3b.setResource(self.rsrcB)

		if (txTrig):
			self.sv3a.write(0x304,txTrig & 0x3) # Set Tx startup to selected Trigger
			self.sv3b.write(0x304,txTrig & 0x3)
		else:
			self.sv3a.write(0x304,0xff) # Set Tx startup to CPU immediate mode
			self.sv3b.write(0x304,0xff) 

	def setRxCompLvl(self, lval):
		self.sv3a.write(0x410, lval)
		self.sv3b.write(0x410, lval)

	def setRxPhsOffs(self, pval):
		self.sv3a.write(0x440, pval)
		self.sv3b.write(0x440, pval)

	def setupBert(self, chkCount):
		# Set Bert clocking mode, measure path, and checkCount
		self.sv3a.write(0x432,dataPath) # meas mode
		self.sv3b.write(0x432,dataPath)
		if (frcSyncDur):
			self.sv3a.write(0x612,frcSyncDur)
			self.sv3b.write(0x612,frcSyncDur)
		else:
			if   chkCount > 5000: chkCount = 5000
			elif chkCount < 2000: chkCount = 2000
			self.sv3a.write(0x612,chkCount)
			self.sv3b.write(0x612,chkCount)

	def doBertSync(self):
		self.sv3a.write(0x43c,rxClk^1) # Select system clock (do a clock mode toggle)
		self.sv3b.write(0x43c,rxClk^1)
		self.setRxPhsOffs(0) # Set phase to 0 before sync
		self.sv3a.write(0x43c,rxClk) # Select extracted clock 
		self.sv3b.write(0x43c,rxClk)
		self.sv3a.write(0x43f,bertClk) # Select bert engine clock 
		self.sv3b.write(0x43f,bertClk)
		self.sv3a.write(0x452,0) # Clear RX Fifo
		self.sv3b.write(0x452,0)

		self.sv3a.write(0x232,self.ARxMask) # select all available Rx lanes.
		self.sv3b.write(0x232,self.BRxMask)

		# Trigger a Sync (either bert or strobe)
		sttim = self.svMain.getTimeMark()
		if syncType == 1:
			if (rxTrig):
				self.sv3a.write(0x620,rxTrig)
				self.sv3b.write(0x620,rxTrig)
				self.genHwTrig(rxTrig)
			else:
				self.sv3a.write(0x620,0xff)
				self.sv3b.write(0x620,0xff)
			self.svMain.busyWait("BertSync", 5.0, dlgFlags & 0x1)

			sync1a = self.sv3a.read(0x622)
			sync1b = self.sv3b.read(0x622)
			tmsg = "performed BertSync:"
		else:
			if (rxTrig):
				self.sv3a.write(0x640,rxTrig)
				self.sv3b.write(0x640,rxTrig)
				self.genHwTrig(rxTrig)
			else:
				self.sv3a.write(0x640,0xff)
				self.sv3b.write(0x640,0xff)
			self.svMain.busyWait("StrobeSync", 30.0, dlgFlags & 0x1)

			sync1a = self.sv3a.read(0x642)
			sync1b = self.sv3b.read(0x642)
			tmsg = "performed StrobeSync:"

		sptim = self.svMain.getTimeMark()
		cdra = self.sv3a.read(0x434)
		cdrb = self.sv3b.read(0x434)
		syncRslt = [sync1a, sync1b]
		cdrRslt = [cdra, cdrb]
		emsg=" "
		if (self.sv3a.read(0x43c) == 0): emsg += "RxSysClk"
		else: emsg += "RxCdrClk"
		emsg += " / "
		if (self.sv3a.read(0x432) == 0): emsg += "DataPath"
		else: emsg += "MeasPath"

		print(tmsg, phex(syncRslt), " CDR:", phex(cdrRslt), " SyncTime=", sptim-sttim, emsg)
		self.sv3a.setResource(self.rsrcA) # Restore resource setup
		self.sv3b.setResource(self.rsrcB)
		if (frcSyncDur):
			self.sv3a.write(0x612,frcSyncDur)
			self.sv3b.write(0x612,frcSyncDur)
		else:
			chkCount = 125000
			self.sv3a.write(0x612,chkCount)
			self.sv3b.write(0x612,chkCount)
		return syncRslt

	def	doBertPhsMeas(self, phsOfs):
		self.setRxPhsOffs(phsOfs)
		self.sv3a.write(0x232,self.ARxMask) # select all available Rx lanes.
		self.sv3b.write(0x232,self.BRxMask)
		if (rxTrig):
			self.sv3a.write(0x630,rxTrig)
			self.sv3b.write(0x630,rxTrig)
			self.genHwTrig(rxTrig)
		else:
			self.sv3a.write(0x630,0xff) # Trigger a Bert measure
			self.sv3b.write(0x630,0xff)
		self.sv3a.setResource(self.rsrcA) # Restore resource setup
		self.sv3b.setResource(self.rsrcB)

		errcntA = self.sv3a.dmaRead(0x632,16)
		errcntB = self.sv3b.dmaRead(0x632,16)
		uval = phsOfs * 1e-15
		if dlgFlags & 0x8: 
			vcmp = self.sv3b.read(0x410)
			print(" Lvl/Phs(",vcmp,uval,"):", errcntA, "\n            ", errcntB, "\n")
		return (uval, errcntA+errcntB)

	def	doBertDetailMeas(self, freq):
	   	### Trigger a Bert measure
		self.sv3a.write(0x232,self.ARxMask) # select all available Rx lanes.
		self.sv3b.write(0x232,self.BRxMask)
		if (rxTrig):
			self.sv3a.write(0x630,rxTrig)
			self.sv3b.write(0x630,rxTrig)
			self.genHwTrig(rxTrig)
		else:
			self.sv3a.write(0x630,0xff)
			self.sv3b.write(0x630,0xff)
		#self.svMain.busyWait("Trigger_BertMeas", 0.05, dlgFlags & 0x2)
		self.sv3a.setResource(self.rsrcA) # Restore resource setup
		self.sv3b.setResource(self.rsrcB)

		if (dlgFlags & 0x4):
			dumpSetupList(self.sv3a, self.rsrcA, 1)
			dumpSetupList(self.sv3a, self.rsrcB, 17)

			errcntA = self.sv3a.dmaRead(0x632,16)
			errcntB = self.sv3b.dmaRead(0x632,16)
			fercntA = self.sv3a.dmaRead(0x634,32)
			fercntB = self.sv3b.dmaRead(0x634,32)
			tstcntA = self.sv3a.dmaRead(0x636,32)
			tstcntB = self.sv3b.dmaRead(0x636,32)
			ovfcntA = self.sv3a.dmaRead(0x638,32)
			ovfcntB = self.sv3b.dmaRead(0x638,32)
			for x in range(16):
				print("Chan[", x+1, "] = ", phex([errcntA[x], tstcntA[x*2],tstcntA[(x*2)+1], fercntA[x*2],fercntA[(x*2)+1], ovfcntA[x*2],ovfcntA[(x*2)+1]]))
			for x in range(16):
				print("Chan[", x+17, "] = ", phex([errcntB[x], tstcntB[x*2],tstcntB[(x*2)+1], fercntB[x*2],fercntB[(x*2)+1], ovfcntB[x*2],ovfcntB[(x*2)+1]]))
					
		uiSize = (1/freq)
		self.doBertPhsMeas(int((-uiSize * 1.5) / 1e-15))
		self.doBertPhsMeas(int(( uiSize * 1.5) / 1e-15))
		self.doBertPhsMeas(-10000)
		self.doBertPhsMeas( 10000)
		self.doBertPhsMeas( 0)


	def	doBertScan(self, scanCtrl):
		sttim = self.svMain.getTimeMark()
		self.sv3a.write(0x232,self.ARxMask) # select all available Rx lanes.
		self.sv3a.dmaWrite(0x650,scanCtrl[0:3])
		self.sv3b.write(0x232,self.BRxMask)
		self.sv3b.dmaWrite(0x650,scanCtrl[0:3])
		numSamples = self.sv3b.read(0x656)/4 # Read numSamples, triggers wait to determine time.
		smtim = self.svMain.getTimeMark()
		if (numSamples == 0):
			print("BertScan no samples: setup=", scanCtrl)
			return smtim-sttim

		merr = 0
		scanRslts =[]
		for seg in ((self.sv3a, self.rsrcA), (self.sv3b, self.rsrcB)):
			svreg = seg[0]
			riter = seg[1].getResourceItemIter()
			x = 0
			while x < 16 and not riter.atEnd():
				svreg.setResource(riter.getResource())
				svreg.write(0x654,0) # point to beginning of results for this channel
				rarr = svreg.dmaRead(0x652, numSamples)
				#print "ReadRslts:", riter.getResource().myGroup, len(rarr), "Data=", phex(rarr[0:10])
				if (rarr[0]  > merr): merr = rarr[0] # Determine max error
				if (rarr[-1] > merr): merr = rarr[-1]
				scanRslts.append(rarr)
				next(riter)
				x += 1
			svreg.setResource(seg[1]) # restore resource
		sptim = self.svMain.getTimeMark()

		scanStart = scanCtrl[0]
		scanEnd   = scanCtrl[1]
		scanStep  = scanCtrl[2]
		uiSize    = scanCtrl[4]
		hstr = "BertScan::  "+makeHeader((scanStart*1e-15), (scanStep*1e-15), numSamples, uiSize)
		print(hstr, " ", str(scanStart*1e-3)+"pS to", str(scanEnd/1e3)+"pS,", \
			" MeasTime=", smtim-sttim, " ReadTime=", sptim-smtim, " NumPoints=", numSamples, " Max ErrCount=", merr) 

		x = 1
		for rarr in scanRslts:
			estr = " Chan[ "+str(x)
			if len(estr)<9: estr+=' '
			estr += "] = "
			ptime = scanStart
			minTime = scanEnd
			maxTime = scanStart
			for val in rarr:
				if val == 0 and minTime > ptime: minTime = ptime
				if val == 0 and maxTime < ptime: maxTime = ptime
				estr += getScanChar(val, merr)
				ptime += scanStep
			print(estr, "        ", int(minTime/1e3), "pS", int(maxTime/1e3), "pS")
			x += 1

		print(hstr, "   UI:", int(-uiSize/2e-12), "pS to", int(uiSize/2e-12), "pS, StepSize=", scanStep/1e3, "pS")
		return sptim - sttim


	def calcScanLimits(self):
		datRate = (self.sv3a.read64(0x831) / 1e7)
		if (datRate == 0): datRate = -1
		minStep = self.sv3a.read(0x454)
		patRatio = self.sv3a.read(0x840)
		if (minStep < 500): minStep = 512
		uiSiz = 1.0/ (datRate * 1e6)
		scanLim = int ((uiSiz * 1.9) / 1e-15)
		dstep = int ((uiSiz / 21) / 1e-15)
		if (tLsb): dstep = tLsb * 1e-12
		xstep = minStep
		while (xstep < dstep): xstep += minStep
		endVal = 0
		while (endVal < scanLim): endVal += xstep
		npoints = ((endVal / xstep) *2) +1
		print(" DataRate=", datRate, "MBps,  PatRatio=", patRatio, ",  MinStep=", minStep*1e-3, "pS,  numPoints=", npoints, ", UiSize=", uiSiz*1e12, "pS, Step=", xstep*1e-3, "pS")
		return (-endVal, endVal, xstep, datRate, uiSiz) # Scan control tuple (start, stop, size, drate, ui)

	def doBertUiWalk(self, scanCtrl):
		if useFwScan:
			mtim = self.doBertScan(scanCtrl)
		else:
			scanRslt = []
			chkVal = scanCtrl[0]
			endVal = scanCtrl[1]
			dstep  = scanCtrl[2]
			stim = self.svMain.getTimeMark()
			while chkVal <= endVal:
				scanRslt.append(self.doBertPhsMeas(chkVal))
				chkVal += dstep
			self.setRxPhsOffs(0) # Done, set phase back to 0
			mtim = self.svMain.getTimeMark() - stim
			perrs = prntScanRslt(scanRslt, scanCtrl[4], 0, ~(self.ARxMask | self.BRxMask<<16))
			if perrs:
				global errPins
				global errSpds
				errPins |= perrs
				errSpds.append(scanCtrl[3])

		drate = scanCtrl[3]
		uiSiz = scanCtrl[4]
		tempC = (self.sv3a.read64(0x110) & 0xff)
		if syncType == 1:
			sync1a = self.sv3a.read(0x622)
			sync1b = self.sv3b.read(0x622)
		else:
			sync1a = self.sv3a.read(0x642)
			sync1b = self.sv3b.read(0x642)
		gerra = self.sv3a.read(0x102)
		gerrb = self.sv3b.read(0x102)
		herra = self.sv3a.read(0xfe32)
		herrb = self.sv3b.read(0xfe32)
		cdra  = self.sv3a.read(0x434)
		cdrb  = self.sv3b.read(0x434)
		print("Module DataRate=", drate, "MBit,  Temp=", tempC, "C,  UI=", (uiSiz*1e12), \
			"pS,  SyncMask=", phex([sync1a,sync1b]), \
			"CDR=", phex([cdra,cdrb]), \
			" Errs(G/H)=", phex([gerra,gerrb,herra,herrb]), \
			" MeasTime=", mtim)

	def doEyeMeas(self, eyeRng):
		lpmod  = self.sv3a.read(0xfe20)
		lpmod |= self.sv3b.read(0xfe20)
		if lpmod != 0:
			print(" *** Module in loopback mode.  EyeMeasure disabled")
			return

		global noeyePins
		noeyePins |= ~(self.ARxMask | self.BRxMask<<16)

		scanCtrl = self.calcScanLimits()
		drate = scanCtrl[3]
		uiSiz = scanCtrl[4]
		dstep  = scanCtrl[2]
		endVal = scanCtrl[1]

		eyeParms = eyeRng.split('x')
		if (len(eyeParms) == 1): eyeParms = eyeRng.split('X')
		vScan = int(eyeParms[0]) * 1000 # convert to uV
		if vScan > 620000: vScan = 620000
		if vScan < 10000:  vScan = 10000
		if (len(eyeParms) == 2): vStep = int(eyeParms[1]) * 1000 # convert to uV
		else: vStep = vScan / 10
		if vStep < 1000:  vStep = 10000

		vComp = vScan # start on +V and walkdown to negV so we print correctly
		vScan += 200

		eyeRslt = []
		while vComp > -vScan:
			self.setRxCompLvl(vComp)

			scanRslt = []
			chkVal = scanCtrl[0] # restart Phase scan for next compLevel
			while chkVal <= endVal:
				scanRslt.append(self.doBertPhsMeas(chkVal))
				chkVal += dstep
			eyeRslt.append((vComp,scanRslt))
			vComp -= vStep

		self.setRxPhsOffs(0) # Done, set phase back to phs0, vcomp0
		self.setRxCompLvl(0) 

		prntEyeRslt(eyeRslt, uiSiz)
		tempC = (self.sv3a.read64(0x110) & 0xff)
		if syncType == 1:
			sync1a = self.sv3a.read(0x622)
			sync1b = self.sv3b.read(0x622)
		else:
			sync1a = self.sv3a.read(0x642)
			sync1b = self.sv3b.read(0x642)
		gerra = self.sv3a.read(0x102)
		gerrb = self.sv3b.read(0x102)
		herra = self.sv3a.read(0xfe32)
		herrb = self.sv3b.read(0xfe32)
		cdra  = self.sv3a.read(0x434)
		cdrb  = self.sv3b.read(0x434)
		print("Module DataRate=", drate, "MBit,  Temp=", tempC, "C,  UI=", int(uiSiz*1e12), \
			"pS,  SyncMask=", phex([sync1a,sync1b]), \
			"CDR=", phex([cdra,cdrb]), \
			" Errs(G/H)=", phex([gerra,gerrb,herra,herrb]))

	##################################################
	def doBaseSetup(self, vsw, freq):
		name = "Prbs"+str(prbsPoly)
		if patMode == 2: name="K28p5"
		if patMode == 1: name="Toggle"
		if patMode == 3: name="Unique"
		if patMode == 4: name="Walk"
		if patMode == 5: name="Div16"
		if patMode == 6: name="Div32"
		if patMode == 7: name="Div64"
		if patMode == 8: name="Div256"
		if patMode == 9: name="Div1K"
		if quietPins: name += "**QuietPins="+phex(quietPins)
		print("**** Performing ", name, " test setup: ")

		if not self.setDataRate(freq):
			pass #self.stopTx()

		global patName
		patName = name

		self.setVSwing(vsw)
		self.setTxPhase()

		global patsLoaded
		if not patsLoaded: # assure patterns are loaded for Base setup.
			self.loadPattern()
			if self.txDram: self.loadRxPat()
			patsLoaded = 1

	def doTxStartup(self, pmode):
		global bertSyncCnt
		patSel = 0x40002
		if not pmode:
			self.sv3a.write(0x330,prbsPoly) # Tx generator
			self.sv3b.write(0x330,prbsPoly) # Tx generator
			self.sv3a.write(0x332,prbsPoly) # Rx generator
			self.sv3b.write(0x332,prbsPoly) # Rx generator
			bertSyncCnt = prbsPoly*3
			patSel = 0x10000
			pmsg="Prbs"+str(prbsPoly)
		elif pmode == 1:
			bertSyncCnt = 20 # Bert sync count, match to 10 toggle cycles.
			patSel = 0x40002 # Location 2 is toggle pattern
			pmsg="Toggle"
		elif pmode == 3:
			bertSyncCnt = 128 # Bert sync count, match to 10 toggle cycles.
			# loc 16-31 is unique pat
			patSel = [0x40010,0x40011,0x40012,0x40013,0x40014,0x40015,0x40016,0x40017,
					  0x40018,0x40019,0x4001a,0x4001b,0x4001c,0x4001d,0x4001e,0x4001f]
			pmsg="Unique"
		elif pmode == 4:
			bertSyncCnt = 128 # Bert sync count, match to 1 complete sequence.
			# loc 32-63 is walk pat
			patSel = [0x40020,0x40021,0x40022,0x40023,0x40024,0x40025,0x40026,0x40027,
					  0x40028,0x40029,0x4002a,0x4002b,0x4002c,0x4002d,0x4002e,0x4002f,
					  0x40030,0x40031,0x40032,0x40033,0x40034,0x40035,0x40036,0x40037,
					  0x40038,0x40039,0x4003a,0x4003b,0x4003c,0x4003d,0x4003e,0x4003f]
			pmsg="Walk"
		elif pmode == 5:
			bertSyncCnt = 512 # Bert sync count, match to 4 Div16 toggle cycles.
			patSel = 0x40004 # Location 4 is Div16 toggle pattern
			pmsg="Div16"
		elif pmode == 6:
			bertSyncCnt = 512 # Bert sync count, match to 4 Div32 toggle cycles.
			patSel = 0x40005 # Location 5 is Div32 toggle pattern
			pmsg="Div32"
		elif pmode == 7:
			bertSyncCnt = 512 # Bert sync count, match to 4 Div64 toggle cycles.
			patSel = 0x40006 # Location 5 is Div64 toggle pattern
			pmsg="Div64"
		elif pmode == 8:
			bertSyncCnt = 2048 # Bert sync count, match to 4 Div256 toggle cycles.
			patSel = 0x40007 # Location 6 is Div256 toggle pattern
			pmsg="Div256"
		elif pmode == 9:
			bertSyncCnt = 4096 # Bert sync count, match to 2 Div1K toggle cycles.
			patSel = 0x40008 # Location 7 is Div1K toggle pattern
			pmsg="Div1K"
		else:
			bertSyncCnt = 60 # Bert sync count, match to 3 symbols(20bits).
			patSel = 0x40003 # Location 3 is K28p5 pattern
			pmsg="K28p5"

		if frcSyncThr: # Overwrite with user define sync Threshold
			self.sv3a.write(0x624,frcSyncThr)
			self.sv3b.write(0x624,frcSyncThr)
		else:
			self.sv3a.write(0x624,1) # Bert sync err threshold
			self.sv3b.write(0x624,1)

		self.setupTx(patSel)

		if (txPreEmph != -1):
			self.sv3a.write(0x536,txPreEmph) # Set TX Pre-emphasis.
			self.sv3b.write(0x536,txPreEmph)
		
		# Trigger Tx generators
		self.svMain.busyWait("Before_TxPatStart", 0.5, dlgFlags & 0x2)
		if not txTrig:
			self.sv3a.write(0x307,0) # Sw Trigger A Reg only
			print("TX A&B", pmsg, "started by CPU trigger")
		elif txTrig > 3:
			self.genBackplaneTrig()
			print("TX A&B", pmsg, "started by backplane EventTrigger")
		else:
			self.genHwTrig(txTrig)
			print("TX A&B", pmsg, "started by Tx HwTrig", txTrig)


	def doJitSetup(self):
		jitGrps=0
		jitPins = 0xffffffff ^ quietPins
		if (jitPins & 0x0000000f): jitGrps |= 1
		if (jitPins & 0x000000f0): jitGrps |= 2
		if (jitPins & 0x00003300): jitGrps |= 4
		if (jitPins & 0x0000cc00): jitGrps |= 8
		if (jitPins & 0x00170000): jitGrps |= 0x10000
		if (jitPins & 0x00e80000): jitGrps |= 0x20000
		if (jitPins & 0x33000000): jitGrps |= 0x40000
		if (jitPins & 0xcc000000): jitGrps |= 0x80000
		if not jitMode:
			self.sv3a.write(0x568,  jitGrps      & 0xf) # Turn jitter off for selected groups
			self.sv3b.write(0x568, (jitGrps>>16) & 0xf)
		else:
			self.sv3a.write(0x232,  jitGrps      & 0xf) # Turn jitter on for selected groups
			self.sv3b.write(0x232, (jitGrps>>16) & 0xf)

			if jitAmp > 0:
				self.sv3a.write(0x560,jitAmp)
				self.sv3b.write(0x560,jitAmp)
			if jitFreq > 0:
				self.sv3a.write(0x562,jitFreq)
				self.sv3b.write(0x562,jitFreq)
			if jitRand > 0:
				self.sv3a.write(0x564,jitRand)
				self.sv3b.write(0x564,jitRand)

			self.sv3a.write(0x566,0xff) # Turn jitter on for selected pins
			self.sv3b.write(0x566,0xff)
			print("Jitter Setup:", phex(jitGrps), jitAmp, jitFreq, jitRand)

			self.sv3a.setResource(self.rsrcA) # Restore resource setup
			self.sv3b.setResource(self.rsrcB)


	def doRxStartup(self):
		if (lbrdType < 0):
			self.sv3a.write(0xfe20,0xffff)  # Put in internal loopback mode
			self.sv3b.write(0xfe20,0xffff)
			if inTester == 1:
				self.sv3a.write(0x0402,0) # Disable inversion
				self.sv3b.write(0x0402,0)
		else:
			self.sv3a.write(0xfe20,0)  # Disable loopback mode
			self.sv3b.write(0xfe20,0)
			if lbrdType == 0: # Invert the data to match the DUT loopback 
				self.sv3a.dmaWrite(0x0402,[0x00010101,0x01010101,0x01010101,0x01010101]) 
				self.sv3b.dmaWrite(0x0402,[0x00010101,0x01010101,0x01010101,0x01010101]) 
			else:
				self.sv3a.write(0x0402,0) # Disable inversion
				self.sv3b.write(0x0402,0)
				
		if (rxEquGain != -1):
			gain = (rxEquGain >> 8) & 0xff
			equ  = rxEquGain & 0xff
			self.sv3a.write(0x456,gain) # Set Rx input gain
			self.sv3b.write(0x456,gain)
			self.sv3a.write(0x458,equ)  # Set Equalization
			self.sv3b.write(0x458,equ)
		
		#### TX ready
		####  setup RX/Bert
		self.setRxCompLvl(0) # RX comp level = 0v
		self.setRxPhsOffs(0) # RX Phase delay= 0
		self.setupBert(bertSyncCnt)  # Bert sync count


def swapBits(orig):
        ## LSB order=index to Msb order value.
        global LsbMsbSwap
        
        swapped = 0;
        for byteIndex in range(4):
             swapped |= (LsbMsbSwap[((orig >> 8*byteIndex) & 0xFF)] << 8*byteIndex)
        return swapped


def printData(val, trimWidth=0, grp=8, offs=""):
	"""Simple method to print hex values (unsigned) without sign character."""

	str = ""
	sep = ""
	i = 0
	j = 0
	for elem in val:
		str += sep
                str += hex(elem)[2:].zfill(8)
		i += 1
		j += 1
		if j >= grp:
			sep = "\n"
			sep += offs
			j = 0
		else: sep = " "
	return str

def dispPatMem(svreg, rsrc):
        print "rawPat =", rawPat
	usize = 0
	maxPat = 0
	numPats = 0
	def my_range(start, end, step):
	    while start < end:
	        yield start
	        start += step
		
	for x in my_range(startPatSlot, endPatSlot, 1):
		svreg.write(0x0232, x)	    # Select patternID:
		msize = svreg.read(0x0311)	# Read size (in bytes)
                if wordsPerSlot <> -1 and wordsPerSlot*4 < msize:
                        msize = wordsPerSlot*4
		remaining = msize
		wsize = (msize +3) / 4
		if (wsize != 0):
			numPats += 1
			usize += wsize
			if wsize > maxPat: maxPat = wsize
			rsize = 16
			if wsize < rsize: rsize = wsize
			for patidx in my_range (0, msize, 64):
			pdat = svreg.dmaRead(0x0310,rsize)
                                ddat = pdat
                                if rawPat == 0:
                                        for dindex in range(rsize):
                                                ddat[dindex] = swapBits(pdat[dindex])
				svreg.write(0x0232, 0x80000000 | x)	    # Select patternID and set bit 32 to move to next block of data
				if (patidx == 0):
					print " Pat["+repr(x).rjust(3)+"]:"+repr(wsize).rjust(5)+":", printData(ddat,8,16)
				else:
					print "                ", printData(ddat,8,16)
			#print "Memory size in bytes ",msize
	svreg.setResource(rsrc)

def dispRxMem(svreg, rsrc):
	usize = 0
	maxPat = 0
	numPats = 0
	for x in range(128):
		svreg.write(0x0232, x)	    # Select patternID:
		msize = svreg.read(0x0362)	# Read size (in bytes)
		wsize = (msize +3) / 4
		if (wsize != 0):
			numPats += 1
			usize += wsize
			if wsize > maxPat: maxPat = wsize
			pdat = svreg.dmaRead(0x0360,16)
			print(" RxPat["+repr(x).rjust(3)+"]:"+repr(wsize).rjust(5)+":", phex(pdat,8,16))
	print(svreg.getBusName(), " Rx usedSize=", usize, ", NumPats:", numPats, ", MaxPat=", maxPat)
	svreg.setResource(rsrc)

def dispSeqMem(svreg, rsrc):
	numPats = 0
	for x in range(16):
		svreg.write(0x0232, x)	    # Select sequenceID:
		msize = svreg.read(0x0321)	# Read size (in bytes)
		wsize = (msize +3) / 4
		if (wsize != 0):
			numPats += 1
			pdat = svreg.dmaRead(0x0320,13) #wsize)
			print(" Seq["+repr(x).rjust(3)+"]:"+repr(wsize).rjust(5)+":", phex(pdat[0:wsize],8,16))
	print(svreg.getBusName(), " NumSeqs:", numPats)
	svreg.setResource(rsrc)

################################################
# MAIN:

svMain = Sv3Access.Sv3Main()

if not svMain.isAlive():
	print("SV3D module not found. Exiting")
	sys.exit()

print("Slot="+str(svMain.instr.getSlotId()), svMain.instr.getName(), svMain.instr.getIndexName())

if (resetMode == 4):
	svMain.doReflash() # Reflash SV3D.
	sys.exit()
	
helios = HeliosInstr(svMain)
if inTester == 1:
	try:
		svMain.instr._cap.getB("CAP.AdapterBoard.Redetect")
		islot = svMain.instr.getSlotId()
		mainstreet = Sv3Access.TesterBus.Resource()
		mainstreet._cap.setS("FindName","PHX_MAINSTREET")
		mitr = mainstreet.getSlotRsrcIter()
		if (mitr.getNumItems() > 1) and (islot > 31): 
			next(mitr) # inc to second Mainstreet.
		if not mitr.atEnd():
			Sv3Access.TesterBus.tbus.setS("HWContext.Resource","PHX_MAINSTREET")
			Sv3Access.TesterBus.tbus.setS("CAP.Config.Reset","FullReset") # Trigger Mainstreet to PowerOn if needed.
			minstr = mitr.getInstrument()
			fbname = "FingerSlot"+str(islot)
			if fbname in minstr.listModules():
				fbMon = minstr.getModule(fbname)
				if (fbMon.getInstrId().getPartNum() == "974-1721"):
					fbrdGpioA = mitr.getInstrument().getI2cBus("Slot"+str(islot))
					fbrdGpioA.selectGpio(48)
					fbrdGpioB = mitr.getInstrument().getI2cBus("Slot"+str(islot))
					fbrdGpioB.selectGpio(54)
					if (lbrdType == 0):
						print("Detected Mainstreet fingerboard, selecting default channel.")
						lbrdType = 1
					fbcode = lbrdType
					if (lbrdType == 1): fbcode = 0x24
					if (lbrdType == 2): fbcode = 0x48
					if (lbrdType == 3): fbcode = 0x90
					fbrdGpioA.writeGpio(fbcode) # Select 
					fbrdGpioB.writeGpio(fbcode)
	except:
		lbrdType = 1


def doTest(tmode=1,vsw=prbsLvl,brate=prbsSpd):
	if tmode & 4: helios.doBaseSetup(vsw, brate)
	scanCtrl = helios.calcScanLimits()
	if tmode & 4: helios.doTxStartup(patMode)
	if jitMode >= 0: helios.doJitSetup()
	if tmode & 4: helios.doRxStartup()
	if tmode & 2: helios.doBertSync()
	if tmode & 4: helios.doBertDetailMeas(brate)
	if tmode & 1: helios.doBertUiWalk(scanCtrl)

def eyeMeas(eyeRng=eyeScan): # scanCtl is a string:  'V[xV]'
	if len(eyeRng) > 0: helios.doEyeMeas(eyeRng)

def doTest2(pMode,nLoops=2,vsw=prbsLvl,brate=prbsSpd):
	helios.doBaseSetup(vsw, brate)
	scanCtrl = helios.calcScanLimits()
	helios.doTxStartup(pMode)
	helios.doRxStartup()
	helios.doBertSync()
	helios.doBertUiWalk(scanCtrl)
	for x in range(nLoops):
		print("*******************\n** Switching back to toggle pattern")
		helios.doTxStartup(1)
		helios.doBertSync()
		helios.doBertUiWalk(scanCtrl)
		print("*******************\n** Switching back to user selection")
		helios.doTxStartup(patMode)
		helios.doBertSync()
		helios.doBertUiWalk(scanCtrl)

def printSplitCapBuff(cBuff, repRate):
	numWords = (repRate + 31)/32
	rmdr = 32 - repRate %32
	if (rmdr == 32): rmdr = 0
	nextGroup = 0
	carry = int(0)
	cbits = 0
	while nextGroup < len(cBuff):
		dEnd = nextGroup + numWords
		if (dEnd >= len(cBuff)): dbuf = cBuff[nextGroup:]
		else:                    dbuf = cBuff[nextGroup:dEnd]
		if (cbits):
			for n in range(len(dbuf)):
				dat = int(dbuf[n])
				dat &= 0xffffffff
				dat |= carry
				carry = dat
				dat >>= cbits
				dat &= 0xffffffff
				dbuf[n] = int(dat) # truncate to lower 32bits
				carry &= 0xffffffff
				carry <<= 32
				
		print("  ", phex(dbuf,8,numWords))
		if (cbits == 0 and rmdr != 0):
			carry = int(dbuf[-1])
			carry &= 0xffffffff
			carry <<= 32			

		cbits += rmdr
		cbits %= 32
		nextGroup = dEnd
		if (rmdr != 0 and cbits == 0): nextGroup -= 1

def debugCapture(laneId, repRate):
	chan = (laneId -1) %16
	cmsk = 1<<chan
	if laneId < 17: reg = helios.sv3a
	else:           reg = helios.sv3b

	reg.write(0xfe22, cmsk) # channel to measure
	reg.write(0xfe24, 1)    # start capture on patStart command
	reg.write(0xfe28, 0)    # StartCapture
	stat0 = reg.read(0xfe27)
	stat1 = reg.read(0xfe27)
	stat2 = reg.read(0xfe27)
	rxlock = reg.read(0x0434)
	bsyncb = reg.read(0x0622)
	bsyncs = reg.read(0x0642)
	cBuff = reg.dmaRead(0xfe26,512) #RawCapture = 512 words, 16384bits
	# REM cBuff has bytes swapped so MSB is bit31.
	print("debug capture lane", laneId, " CDR,BRT,STB stat=", phex([rxlock, bsyncb, bsyncs]), "stat=", phex([stat0,stat1,stat2]))
	if (repRate): printSplitCapBuff(cBuff, repRate)
	else: print(phex(cBuff,8,16))

def doPhaseSetup():
	helios.setTxPhase()

############################################################################
##################################
# Mainline execution.

def mainTest(mbit):
	if togLoops > 1: 
		doTest2(patMode,togLoops,prbsLvl,mbit)
	else:
		doTest(testMode,prbsLvl,mbit)

	eyeMeas()

##################################

if not spdList:
	mainTest(prbsSpd)
else:
	for x in spdList:
		mainTest(x)

if memCtrl:
	if memCtrl > 0:
		dispPatMem(helios.sv3a, helios.rsrcA)
		dispPatMem(helios.sv3b, helios.rsrcB)
		if helios.txDram:
			dispRxMem(helios.sv3a, helios.rsrcA)
			dispRxMem(helios.sv3b, helios.rsrcB)
		dispSeqMem(helios.sv3a, helios.rsrcA)
		dispSeqMem(helios.sv3b, helios.rsrcB)
	elif memCtrl < 0:
		helios.sv3a.write(0x0316,0)
		helios.sv3b.write(0x0316,0)
		if helios.txDram:
			helios.sv3a.write(0x0366,0)
			helios.sv3b.write(0x0366,0)

if dbgcap: 
	debugCapture(dbgcap[0], dbgcap[1])

if dumpFwVer:
	dumpFwVersion(helios.sv3a)

if (toggleFwVer):
	toggleFwVersion(helios.sv3a)

if dumpSetup: 
	dumpSetupList(helios.sv3a, helios.rsrcA, 1)
	dumpSetupList(helios.sv3b, helios.rsrcB, 17)

if dumpDelay: 
	dumpDelayList(helios.sv3a, helios.rsrcA, 1)
	dumpDelayList(helios.sv3b, helios.rsrcB, 17)

if resetMode: helios.doReset(resetMode)

if spdList:
	emsg = ""
	if (rxClk == 0): emsg += "  RxSysClk"
	else: emsg += "  RxCdrClk"
	if (dataPath == 0): emsg += " DataPath"
	else: emsg += " MeasPath"
	if (syncType == 0): emsg += " StrobeSync"
	else: emsg += " BertSync"
	if (bertClk == 0): emsg += " SysBertClk"
	else: emsg += " Chan1x17RxClk"
	print("\nScanSummary:",str(spdList[0]/1e6)+"MBit to",str(spdList[-1]/1e6)+"MBit", "using Pattern:", patName)
	print(" Setup: ", emsg, "   Module:", helios.personalityId, phex(helios.rev), " SN#=", helios.serialNum)
	if not errSpds:
		print(" No errors detected")
	else:
		print(" Errors detected on "+str(len(errSpds))+" speeds: ", errSpds)
		plist = []
		for x in range(32):
			if errPins & (1<<x): plist.append(x+1)
		print(" Errors detected on "+str(len(plist))+" pins: ", plist)
	print("-----------------------------------\n")

if (txPhasePins != -1):
	doPhaseSetup()
	dumpDelayList(helios.sv3a, helios.rsrcA, 1)
	dumpDelayList(helios.sv3b, helios.rsrcB, 17)
