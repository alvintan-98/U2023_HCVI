#!/usr/bin/python3
import os, sys

# See SPR 167464 for background info and work instructions.

sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
#from PHX_PIXEL import *
from PHX_PD1 import *
from InstrGeneric import TesterBus

#--------------------------------------------------------------------------------------

slot = 0
slotlist = [-1]
beginCh = 0
endCh = 7
debug = 0
reg = TesterBus.Register()

usage = """DumpPixelRegs:

Optional Parameters:
    -slots=n    : Slot to display, form = 1,3,5
    -bch=n      : begin ch (0..319), default = 0
    -ech=n      : end ch  (0..319), default = 7
    -debug      : To print additional debug information
"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slotlist
    global beginCh
    global endCh
    global debug
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1):
            if   cmd == "-debug": debug = 1
            else: err = 1
        elif (len(asplit) != 2): err = 1
        elif (cmd == "-slots"):
            slotlist = asplit[1]         # slot list is of form 1,3,5
            slotlist = slotlist.split(",")
            print("slotlist = ", slotlist)
        elif (cmd == "-bch"):
            beginCh = int(asplit[1])    # begin channel is always decimal (Base10)
            if ((beginCh < 0) or (beginCh >= 320)) :
                err = 1
        elif (cmd == "-ech"):
            endCh = int(asplit[1])     # end channel is always decimal (Base10)
            if ((endCh < 0) or (endCh >= 320)) :
                err = 1
        elif cmd == "-debug":
            debug = int(asplit[1])        # debug is always decimal (Base10)
            if debug < 0 or debug > 1:
                err = 1
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------

def dumpRegs (slot, beginCh, endCh) :
    global reg
    global slotlist

    print()
    print("-----------------------------------------------------------------------------------------------------------------------------------------------------------------------")
    print("Slot: %d\n" % (slot))

    chCount = endCh - beginCh + 1
    # if adding or removing a per board register, update globalRegNames, globalRegisters, and globalRegCount
    globalRegNames =  ['STATUS         (0x100) =',
                       'DAC_CSR        (0x300) =',
                       'DAC_READ       (0x304) =',
                       'DAC0_LVL       (0x308) =',
                       'DAC0_STIME     (0x30c) =',
		       'DAC1_LVL       (0x310) =',
                       'DAC1_STIME     (0x314) =',
		       'DAC_CSR        (0X300) =',
                       'CPSW_CSR       (0x400) =',
                       'CPSW_ST0       (0x404) =',
                       'CPSW_ST1       (0x408) =',
                       'CPSW_PREV      (0x40c) =',
                       'CPSW_ST2       (0x410) =',
		       'CPIN.CKR_RST   (0x018) =']
					   
    globalRegisters = [SEG1.PDIG.STATUS,       #0
                       SEG1.PDIG.DAC_CSR,      #1
                       SEG1.PDIG.DAC_READ,     #2
                       SEG1.PDIG.DAC0_LVL,     #3
                       SEG1.PDIG.DAC0_STIME,   #4
                       SEG1.PDIG.DAC1_LVL,     #5
                       SEG1.PDIG.DAC1_STIME,   #6
		       SEG1.PDIG.DAC_CSR,      #7
                       SEG1.PDIG.CPSW_CSR,     #8
                       SEG1.PDIG.CPSW_ST0,     #9
                       SEG1.PDIG.CPSW_ST1,     #10
                       SEG1.PDIG.CPSW_PREV,    #11
                       SEG1.PDIG.CPSW_ST2,     #12
		       SEG0.CPIN.CKR_RST]      #13
    globalRegCount = len(globalRegisters)

    # if adding or removing a per ch register, update perChRegNames, perChRegisters, and perChRegCount
    perChRegNames  =  ['MEASURE_CSR    (0x200) =',
                       'TRIG_SIZE      (0x204) =',
                       'TRIG_CNT       (0x208) =',
                       'MEASURE_SIZE   (0x20c) =',
                       'MEASURE_CNT    (0x210) =',
                       'AVG_SIZE       (0x214) =',
                       'AVG_CNT        (0x218) =',
                       'TRIG_DLY       (0x21c) =',
                       'SAMPLE_INT     (0x220) =',
                       'MEMDAT         (0x224) =',
                       'MEMDAT_P       (0x228) =',
                       'CNV_RESYNC_INT (0x22c) =',
                       'ADC_CFG        (0x230) =',
                       'ADC_CFG_RD     (0x234) =',
                       'CH_ACC         (0x238) =',
                       'CHSW_CSR       (0x500) =',
                       'CHSW_STATE     (0x504) =',
                       'CHSW_PREV      (0x508) =']
		       
    perChRegisters =  [SEG1.PDIG.MEASURE_CSR,
                       SEG1.PDIG.TRIG_SIZE,
                       SEG1.PDIG.TRIG_CNT,
                       SEG1.PDIG.MEASURE_SIZE,
                       SEG1.PDIG.MEASURE_CNT,
                       SEG1.PDIG.AVG_SIZE,
                       SEG1.PDIG.AVG_CNT,
                       SEG1.PDIG.TRIG_DLY,
                       SEG1.PDIG.SAMPLE_INT,
                       SEG1.PDIG.MEMDAT,
                       SEG1.PDIG.MEMDAT_P,
                       SEG1.PDIG.CNV_RESYNC_INT,
                       SEG1.PDIG.ADC_CFG,
                       SEG1.PDIG.ADC_CFG_RD,
                       SEG1.PDIG.CH_ACC,
                       SEG1.PDIG.CHSW_CSR,
                       SEG1.PDIG.CHSW_STATE,
                       SEG1.PDIG.CHSW_PREV]
    perChRegCount = len(perChRegisters)

    #chan = 0;
    #reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
    #globalRegIdx = 0;  # STATUS
    #print("read  %s " % (globalRegNames[globalRegIdx])) ,
    #print("0x%4x" % (reg.read(globalRegisters[globalRegIdx]) & 0xFFFF))

    print(("Check PMU0 to DUT using OS voltage:\n\n"), end=' ')

    for s in slotlist:
            slot = int(s)
            print(("Begin slot %d" % slot))
            #:PHX_PD2x:Seg0:GLOBAL.CPIN.CKR_RST      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 13  # CPIN.CKR_RST
            data = 0x1
            reg.write(perChRegisters[regIdx], data)
            print(("write %s " % (globalRegNames[regIdx])), end=' ')
            print(("0x%4x" % (data)))
	        
            #:PHX_PD2x:Seg1:PHX_PD2x.PDIG.DAC1_LVL      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 5  # PDIG.DAC1_LVL
            data = 0x0
            reg.write(globalRegisters[regIdx], data)
            print(("write %s " % (globalRegNames[regIdx])), end=' ')
            print(("0x%4x" % (data)))
	    #raw_input(),
	    
	    #:PHX_PD2x:Seg1:PHX_PD2x.PDIG.DAC0_LVL      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 3  # PDIG.DAC0_LVL
            data = 0x6500
            reg.write(globalRegisters[regIdx], data)
            print(("write %s " % (globalRegNames[regIdx])), end=' ')
            print(("0x%4x" % (data)))
            #raw_input(),
                                
            #:PHX_PD2x:Seg1:PHX_PD2x.PDIG.CPSW_ST2      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 12  # PDIG.CPSW_ST2
            data = 0xc0
            reg.write(globalRegisters[regIdx], data)
            print(("write %s " % (globalRegNames[regIdx])), end=' ')
            print(("0x%4x" % (data)))

            #:PHX_PD2x:Seg1:PHX_PD2x.PDIG.CPSW_ST0      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 9  # PDIG.CPSW_ST0
            data = 0xc00000
            reg.write(globalRegisters[regIdx], data)
            print(("write %s " % (globalRegNames[regIdx])), end=' ')
            print(("0x%4x" % (data)))
	    
	    #:PHX_PD2x:Seg1:PHX_PD2x.CPSW_CSR      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 8  # CPSW_CSR
            data = 0x1
            reg.write(globalRegisters[regIdx], data)
            print(("write %s " % (globalRegNames[regIdx])), end=' ')
            print(("0x%4x" % (data)), end=' ')
	    
                                 
            print(("\n\nCheck VCOM3 > 8V, VCOM2 ~ 6V, VCOM1 ~ 4V, and VCOM0 ~ 2V\n"), end=' ')
            input("If it fails, refer to the instruction for debug. If it passes, press Enter to continue...\n"),
	    print(("--------------------------------------------------------\n\n"), end=' ')

            print(("Check PMU1 to DUT using LEAK voltage:\n\n"), end=' ')
                   
	    #:PHX_PD2x:Seg1:PHX_PD2x.PDIG.CPSW_ST0      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 9  # PDIG.CPSW_ST0
            data = 0x800000
            reg.write(globalRegisters[regIdx], data)
            print(("write %s " % (globalRegNames[regIdx])), end=' ')
            print(("0x%4x" % (data)))
	    #raw_input(),
	    
	    #:PHX_PD2x:Seg1:PHX_PD2x.CPSW_CSR      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 8  # CPSW_CSR
            data = 0x1
            reg.write(globalRegisters[regIdx], data)
            print(("write %s " % (globalRegNames[regIdx])), end=' ')
            print(("0x%4x" % (data)), end=' ')
	    #raw_input(),

            #:PHX_PD2x:Seg1:PHX_PD2x.PDIG.DAC1_LVL      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 5  # PDIG.DAC1_LVL
            data = 0x4d00
            reg.write(globalRegisters[regIdx], data)
            print(("write %s " % (globalRegNames[regIdx])), end=' ')
            print(("0x%4x" % (data)))

            #:PHX_PD2x:Seg1:PHX_PD2x.PDIG.CPSW_ST1      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 10  # PDIG.CPSW_ST1
            data = 0x300f
            reg.write(globalRegisters[regIdx], data)
            print(("write %s " % (globalRegNames[regIdx])), end=' ')
            print(("0x%4x" % (data)))
	    
	    #:PHX_PD2x:Seg1:PHX_PD2x.CPSW_CSR      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 8  # CPSW_CSR
            data = 0x1
            reg.write(globalRegisters[regIdx], data)
            print(("write %s " % (globalRegNames[regIdx])), end=' ')
            print(("0x%4x" % (data)), end=' ')
             
            print(("\n\nCheck VCOM3 > 6V, VCOM2 ~ 4.5V, VCOM1 ~ 3V, and VCOM0 ~ 1.5V\n"), end=' ')
            print("Refer to the instruction for debug. Otherwise, press Enter to go to next slot.\n\n")
	    input(),
	    
	    #:PHX_PD2x:Seg0:GLOBAL.CPIN.CKR_RST      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 13  # CPIN.CKR_RST
            data = 0x1
            reg.write(perChRegisters[regIdx], data)
            #print("write %s " % (globalRegNames[regIdx])) ,
            #print("0x%4x" % (data))
	    
	    #:PHX_PD2x:Seg1:PHX_PD2x.PDIG.DAC1_LVL      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 5  # PDIG.DAC1_LVL
            data = 0x0
            reg.write(globalRegisters[regIdx], data)
            #print("write %s " % (globalRegNames[regIdx])) ,
            #print("0x%4x" % (data))
	    
	    #:PHX_PD2x:Seg1:PHX_PD2x.PDIG.DAC0_LVL      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 3  # PDIG.DAC0_LVL
            data = 0x0
            reg.write(globalRegisters[regIdx], data)
            #print("write %s " % (globalRegNames[regIdx])) ,
            #print("0x%4x" % (data))
            #raw_input(),
	    
	    #:PHX_PD2x:Seg1:PHX_PD2x.PDIG.CPSW_ST1      
            chan = 0;  # channel is AKA resource
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(chan)+"]"))
            regIdx = 10  # PDIG.CPSW_ST1
            data = 0x200a
            reg.write(globalRegisters[regIdx], data)
            #print("write %s " % (globalRegNames[regIdx])) ,
            #print("0x%4x" % (data))


#--------------------------------------------------------------------------------------

################################################
# MAIN:

def main () :
  #*****Process input arg before importing long setup items, such as runtime.
  if (processMyArgs()): # help information
      print(usage)
      sys.exit()

  import CAP
  import time
  import InstrGeneric
  from InstrGeneric import TesterBus
  phex = TesterBus.CAP.phex
  simMode = TesterBus.isSimMode()

  if (debug == 1):
      # See who we are connected to.
      print(TesterBus.tbus.getS("CAP.RootNavigator.Display"))
      print()

  rsrc  = TesterBus.Resource("Slot"+str(slot))
  instr = rsrc.getInstrument()
  if (debug == 1):
      # Display instrument information
      print("=======================================================")
      print(instr.display())
      print("=======================================================")
      # Display available buses on the instrument
      print("RegBus's=",instr.listRegisterBuss())
      print("=======================================================")
      print()
  reg = TesterBus.Register()

# --------------------------------------------------

  print()
  print("Command: pmux_to_dut.py -slotlist=%s" % (slotlist))
  print()

  dumpRegs (slot, beginCh, endCh)

  sys.exit()

#--------------------------------------------------------------------------------------
if __name__ == "__main__":
  main()
