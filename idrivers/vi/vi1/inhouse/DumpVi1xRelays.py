#!/usr/bin/python3
import os, sys, time, re
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from PHX_VI1 import *
from InstrGeneric import TesterBus

reg = TesterBus.Register()
phex = TesterBus.CAP.phex

#------------------------------------------------------------------------------
slot = 5
start_ch = 1
stop_ch = 3
debug = 0

usage = """DumpVi1xRelays:
    
Usage: DumpVi1xRelays.py [-slot=n] [-st_ch=n] [-sp_ch=n] [-debug]

This script dumps the Vi1x Relays

Optional Parameters:
  -slot=n   : Slot to display (0..63), default = 5
  -st_ch=n : CH start (1..16), default = 1
  -sp_ch=n : CH stop  (1..16), default = 3
  -debug    : To print additional debug information
"""

rsrcName = "AllSystemResources"

#------------------------------------------------------------------------------
# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global start_ch
    global stop_ch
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
        elif (cmd == "-slot"):
            slot = int(asplit[1])         # slot is always decimal (Base10)
            rsrcName = "Slot"+asplit[1]
            if ((slot < 0) or (slot >= 64)) :
                err = 1
        elif (cmd == "-st_ch"):
            start_ch = int(asplit[1])    # st_ch is always decimal (Base10)
            if ((start_ch < 1) or (start_ch > 16)) :
                err = 1
        elif (cmd == "-sp_ch"):
            stop_ch = int(asplit[1])     # sp_ch is always decimal (Base10)
            if ((stop_ch < 1) or (stop_ch > 16)) :
                err = 1
            if (stop_ch < start_ch) :
                print(" Start channel (-st_ch) must be less than stop channel (-sp_ch)")
                err = 1
        elif cmd == "-debug":
            debug = int(asplit[1])        # debug is always decimal (Base10)
            if debug < 0 or debug > 1:
                err = 1
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1
    if (stop_ch < start_ch):
        print(" Set start channel (-st_ch) less than stop channel (-sp_ch)")
        err = 1
    return err != 0
    
# channel         0           1           2           3           4           5 ...= mask
addrOffset = 0x00180000, 0x00188000, 0x00190000, 0x00198000, 0x001A0000, 0x001A8000, 0x001B0000, 0x001B8000, 0x001C0000, 0x001C8000, 0x001D0000, 0x001D8000, 0x001E0000, 0x001E8000, 0x001F0000, 0x001F8000
#------------------------------------------------------------------------------
def decodeAddr(channel, address):
    #addrOffset[channel] takes precedence over existing selection in address
    return (address & ~addrOffset[15]) | addrOffset[channel-1]

#------------------------------------------------------------------------------
def decodeAddrRelay(channel, address):
    #addrOffset[channel] takes precedence over existing selection in address
    print("channeladdress %x" % (0x0208 + (address & ~addrOffset[15] | addrOffset[channel-1])))
    return (0x0208 + (address & ~addrOffset[15] | addrOffset[channel-1]))

#------------------------------------------------------------------------------
def dumpRelay(slot, start_ch, stop_ch) :

    rsrcSlot = TesterBus.Resource("Slot"+str(slot))
    vi1Pins = "A", "B", "C", "D", "Alt"

    print("  ------------------------------------------------------------------")
    print("  Channel Cal Relays ")
#    Lo_Guard = (str(reg.read(DMD.VIS16_BI.BI_CALS_DMM_RLYS) << DMD.VIS16_BI.BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_LO_OFFSET))
#    Lo_Sense = (str(reg.read(DMD.VIS16_BI.BI_CALS_DMM_RLYS) << DMD.VIS16_BI.BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_LO_OFFSET))
#    Lo_Force = (str(reg.read(DMD.VIS16_BI.BI_CALS_DMM_RLYS) << DMD.VIS16_BI.BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_LO_OFFSET))
#    Hi_Force = (str(reg.read(DMD.VIS16_BI.BI_CALS_DMM_RLYS) << DMD.VIS16_BI.BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_HI_OFFSET))
#    Hi_Sense = (str(reg.read(DMD.VIS16_BI.BI_CALS_DMM_RLYS) << DMD.VIS16_BI.BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_HI_OFFSET))
#    Hi_Guard = (str(reg.read(DMD.VIS16_BI.BI_CALS_DMM_RLYS) << DMD.VIS16_BI.BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_HI_OFFSET))
    
#    print ' %11s%11s%11s%11s%11s%11s ' % ("Hi_Force", "Hi_Sense", "Hi_Guard", "Lo_Force", "Lo_Sense", "Lo_Guard")
#    print '  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}{5:^11}'.format(Hi_Force,Hi_Sense,Hi_Guard,Lo_Force,Lo_Sense,Lo_Guard)

    print(' %11s%11s%11s%11s ' % (" Channel", "Hi_Force", "Hi_Sense", "Lo_Sense"))
    if start_ch <= 1:
      if stop_ch >= 1:
          ### Channel 1 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[0]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 1",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH1) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH1_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH1) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH1_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH1) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH1_OFFSET)))
    if start_ch <= 2:
      if stop_ch >= 2:
          ### Channel 2 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[1]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 2",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH2) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH2_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH2) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH2_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH2) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH2_OFFSET)))
    if start_ch <= 3:
      if stop_ch >= 3:
          ### Channel 3 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[2]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 3",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH3) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH3_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH3) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH3_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH3) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH3_OFFSET)))
    if start_ch <= 4:
      if stop_ch >= 4:
          ### Channel 4 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[3]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 4",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH4) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH4_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH4) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH4_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH4) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH4_OFFSET)))
    if start_ch <= 5:
      if stop_ch >= 5:
          ### Channel 5 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[4]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 5",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH5) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH5_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH5) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH5_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH5) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH5_OFFSET)))
    if start_ch <= 6:
      if stop_ch >= 6:
          ### Channel 6 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[5]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 6",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH6) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH6_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS2) & DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH6) >> DMD.VIS16_LS.LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH6_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH6) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH6_OFFSET)))
    if start_ch <= 7:
      if stop_ch >= 7:
          ### Channel 7 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[6]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 7",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH7) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH7_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH7) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH7_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH7) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH7_OFFSET)))
    if start_ch <= 8:
      if stop_ch >= 8:
          ### Channel 8 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[7]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 8",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH8) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH8_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH8) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH8_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH8) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH8_OFFSET)))
    if start_ch <= 9:
      if stop_ch >= 9:
          ### Channel 9 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[8]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 9",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH9) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH9_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH9) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH9_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH9) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH9_OFFSET)))
    if start_ch <= 10:
      if stop_ch >= 10:
          ### Channel 10 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[9]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 10",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH10) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH10_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH10) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH10_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH10) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH10_OFFSET)))
    if start_ch <= 11:
      if stop_ch >= 11:
          ### Channel 11 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[10]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 11",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH11) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH11_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH11) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH11_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS1) & DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH11) >> DMD.VIS16_LS.LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH11_OFFSET)))
    if start_ch <= 12:
      if stop_ch >= 12:
          ### Channel 12 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[11]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 12",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH12) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH12_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH12) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH12_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH12) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH12_OFFSET)))
    if start_ch <= 13:
      if stop_ch >= 13:
          ### Channel 13 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[12]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 13",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH13) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH13_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH13) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH13_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH13) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH13_OFFSET)))
    if start_ch <= 14:
      if stop_ch >= 14:
          ### Channel 14 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[13]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 14",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH14) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH14_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH14) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH14_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH14) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH14_OFFSET)))
    if start_ch <= 15:
      if stop_ch >= 15:
          ### Channel 15 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[14]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 15",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH15) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH15_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH15) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH15_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH15) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH15_OFFSET)))
    if start_ch <= 16:
      if stop_ch >= 16:
          ### Channel 16 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[15]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}  '.format(" 16",str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH16) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH16_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH16) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH16_OFFSET),str((reg.read(DMD.VIS16_LS.LS_CAL_RLYS3) & DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH16) >> DMD.VIS16_LS.LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH16_OFFSET)))

    
    print("  ------------------------------------------------------------------")
    print("  VI1x Instrument Connect Relays")
    print(' %11s%11s%11s%11s%11s ' % (" Channel", "Hi_Force", "Hi_Sense", "Hi_Guard", "Lo_Sense"))
    if start_ch <= 1:
      if stop_ch >= 1:
          ### Channel 1 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[0]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 1",str((reg.read(decodeAddr(1,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(1,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(1,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(1,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 2:
      if stop_ch >= 2:
          ### Channel 2 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[1]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 2",str((reg.read(decodeAddr(2,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(2,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(2,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(2,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 3:
      if stop_ch >= 3:
          ### Channel 3 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[2]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 3",str((reg.read(decodeAddr(3,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(3,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(3,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(3,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 4:
      if stop_ch >= 4:
          ### Channel 4 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[3]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 4",str((reg.read(decodeAddr(4,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(4,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(4,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(4,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 5:
      if stop_ch >= 5:
          ### Channel 5 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[4]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 5",str((reg.read(decodeAddr(5,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(5,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(5,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(5,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 6:
      if stop_ch >= 6:
          ### Channel 6 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[5]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 6",str((reg.read(decodeAddr(6,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(6,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(6,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(6,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 7:
      if stop_ch >= 7:
          ### Channel 7 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[6]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 7",str((reg.read(decodeAddr(7,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(7,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(7,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(7,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 8:
      if stop_ch >= 8:
          ### Channel 8 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[7]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 8",str((reg.read(decodeAddr(8,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(8,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(8,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(8,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 9:
      if stop_ch >= 9:
          ### Channel 9 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[8]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 9",str((reg.read(decodeAddr(9,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(9,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(9,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(9,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 10:
      if stop_ch >= 10:
          ### Channel 10 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[9]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 10",str((reg.read(decodeAddr(10,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(10,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(10,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(10,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 11:
      if stop_ch >= 11:
          ### Channel 11 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[10]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 11",str((reg.read(decodeAddr(11,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(11,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(11,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(11,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 12:
      if stop_ch >= 12:
          ### Channel 12 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[11]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 12",str((reg.read(decodeAddr(12,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(12,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(12,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(12,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 13:
      if stop_ch >= 13:
          ### Channel 13 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[12]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 13",str((reg.read(decodeAddr(13,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(13,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(13,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(13,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 14:
      if stop_ch >= 14:
          ### Channel 14 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[13]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 14",str((reg.read(decodeAddr(14,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(14,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(14,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(14,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 15:
      if stop_ch >= 15:
          ### Channel 15 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[14]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 15",str((reg.read(decodeAddr(15,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(15,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(15,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(15,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))
    if start_ch <= 16:
      if stop_ch >= 16:
          ### Channel 16 ###
          reg.setResource(TesterBus.Resource("Slot"+str(slot)+"[15]"))
          print('  {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}  '.format(" 16",str((reg.read(decodeAddr(16,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET),str((reg.read(decodeAddr(16,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET),str((reg.read(decodeAddr(16,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD)>> DMD.VIS16_IC.IC_OGT_SELFTEST_GUARD_OFFSET),str((reg.read(decodeAddr(16,DMD.VIS16_IC.IC_OGT_SELFTEST)) & DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE)>> DMD.VIS16_IC.IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET)))

validMtx = re.compile(r"Slot\d+\.MtxHw_C*")

def dumpMatrixSetup(mBus, st_ch, sp_ch):
    print("  ------------------------------------------------------------------")
    print("  VI1x Smart Matrix Relays")
    reg.setRegisterBus(mBus)
    mGrp = mBus.getBusResourceGroup()
    rlist = mGrp.listIntersectingRsrcs()
    mlist = []
    tlist = []
    mlen = 0
    regexHF = re.compile('.+_HF')
    regexHS = re.compile('.+_HS')
    reorder = re.compile('Slot\d+\.MtxHw_C(10|11|12|13|14|15|16)')
    for name in rlist:
        if validMtx.match(name):
            if reorder.match(name):
                tlist.append(name)
            else:
                mlist.append(name)
                slen = len(name)
                if slen > mlen: mlen = slen

    for name in tlist:
        mlist.append(name)
        slen = len(name)
        if slen > mlen: mlen = slen

    idx = (st_ch * 2) - 2
    for name in mlist[idx:]:
        if(idx < (sp_ch * 2)):
            reg.setResource(name)
            alen = mlen - len(name)
            split1 = name.split("C")[1]
            split2 = re.split(r'_C.?.?_', name)
            if(idx%2 == 0):
                print(' {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}{5:^11} '.format("  "+split1.split("_")[0],split2[1]+"_A = "+str(int(phex(reg.read("RLY")),16) & 0x1),split2[1]+"_B = "+str((int(phex(reg.read("RLY")),16) & 0x2) >> 1),split2[1]+"_C = "+str((int(phex(reg.read("RLY")),16) & 0x4) >> 2),split2[1]+"_D = "+str((int(phex(reg.read("RLY")),16) & 0x8) >> 3),"HG_Alt = "+str((int(phex(reg.read("RLY")),16) & 0x10) >> 4)))
            else:
                print(' {0:^11}{1:^11}{2:^11}{3:^11}{4:^11}{5:^11} '.format("           ",split2[1]+"_A = "+str(int(phex(reg.read("RLY")),16) & 0x1),split2[1]+"_B = "+str((int(phex(reg.read("RLY")),16) & 0x2) >> 1),split2[1]+"_C = "+str((int(phex(reg.read("RLY")),16) & 0x4) >> 2),split2[1]+"_D = "+str((int(phex(reg.read("RLY")),16) & 0x8) >> 3),"Guard  = "+str((int(phex(reg.read("RLY")),16) & 0x10) >> 4)))

            idx = idx + 1

    print()

#------------------------------------------------------------------------------
################################################
# MAIN:
def main():
    #*****Process input arg before importing long setup items, such as runtime.
    if (processMyArgs()): # help information
        print(usage)
        sys.exit()
    
    import CAP
    import time
    import InstrGeneric
    from InstrGeneric import TesterBus
    #phex = TesterBus.CAP.phex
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

    print("Command: DumpVi1xRelays -slot=%d -st_ch=%d -sp_ch=%d" % (slot, start_ch, stop_ch))
    print("  0 = open     1 = closed ") 

    dumpRelay(slot, start_ch, stop_ch)

    found = 0
    notFound = []

    rgrp = TesterBus.Resource(rsrcName)
    sitr = rgrp.getSlotRsrcIter()

    while not sitr.atEnd():
        instr = sitr.getInstrument()
        if "MatrixBus" in instr.listRegisterBuss():
            dumpMatrixSetup(instr.getRegisterBus("MatrixBus"), start_ch, stop_ch)
            found = 1
        else: notFound.append(sitr.getSlotId())
        next(sitr)

    if not found:
        print("No Matrix found. Scaned slots:", notFound)
    print()
    
    sys.exit()

#------------------------------------------------------------------------------
if __name__ == '__main__':
    main()

