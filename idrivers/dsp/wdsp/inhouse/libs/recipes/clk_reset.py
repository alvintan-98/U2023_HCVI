#!/usr/bin/python3
import sys, os
from time import sleep

try:
    sys.path.append(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    import WDSP_DIG
    from WDSP_DIG import SEG1
    globals()["SAIL"] = SEG1.SAIL
    globals()["CPIN"] = SEG1.CPIN
    from WDSP_DIG import SPIBUS
    globals()["KAYAK"] = SPIBUS.KAYAK

except Exception as e:
        print ("in user recipe file WDSP_DIG register definition import failed: %s" % (e))
        sys.exit()
### DO NOT MODIFY ANYTHING ABOVE THIS LINE ###

def ddsWait(reg):
    sleep(0.1) # 1ms
    if (reg.read(KAYAK.CLK_DDS_CSR_Kayak) & KAYAK.CLK_DDS_CSR_Kayak_BUSY):
      print ("CLK_DDS_CSR_Kayak is Busy, Exiting...")
      return False
    return True

def do(regs):

  print ("in reset recipe for clk:")
  # Values for Clock Mod -01
  digGainTable = [ 7, 7, 7, 7, 7, 7, 7, 7,
                   7, 7, 7, 7, 7, 7, 7, 7,
                   7, 7, 7, 7, 7, 7, 7, 7,
                   7, 7, 7, 7, 7, 7, 7, 7,
                   7, 7, 7, 7, 7, 7, 7, 7,
                   7, 7, 7, 7, 7, 7, 7, 7,
                   7, 7, 7, 7, 7, 7, 7, 7,
                   7, 7, 7, 7, 7, 7, 7, 7 ]
  # User code goes here, eg
  # reg.write(SAIL.CLK_CAL_MUX,SAIL.CLK_CAL_MUX_SEL_OFFSET)
  reg = regs['kayak']
  reg.write(KAYAK.CLK_DIG_CTRL_Kayak, KAYAK.CLK_DIG_CTRL_Kayak_DRIVE_EN | KAYAK.CLK_DIG_CTRL_Kayak_DRIVE_EN_WE) # Make sure clock drive enabled
  reg.write(KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak, 0) # Set hydrant pointer to 0
  for i in range(0, 64): 
    reg.write(KAYAK.CLK_DIG_GAIN_TABLE_Kayak, digGainTable[i])

  # reset DDS and restore
  reg.write(KAYAK.CLK_DDS_SETTLE_Kayak, 100 | KAYAK.CLK_DDS_SETTLE_Kayak_TIME_WE) # Time required for DDS to settle if loop gain changed
  reg.write(KAYAK.CLK_DDS_CSR_Kayak, KAYAK.CLK_DDS_CSR_Kayak_DDS_RST |  KAYAK.CLK_DDS_CSR_Kayak_DDS_RST_WE)
  if not ddsWait(reg): # Wait for Shifter Busy.
    return False
  reg.write(KAYAK.CLK_DDS_CSR_Kayak, KAYAK.CLK_DDS_CSR_Kayak_DDS_RST_WE)
  if not ddsWait(reg): # Wait for Shifter Busy.
    return False
  sleep(0.02)

  # Setup Main DDS (clk1074)
  reg.write(KAYAK.CLK_DDS_CSR_Kayak, 1 | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)
  reg.write(KAYAK.CLK_DDS_DATA0_Kayak,   0x99)  # Setup serial config port.
  reg.write(KAYAK.CLK_DDS_DATA1_Kayak,  0x902)
  reg.write(KAYAK.CLK_DDS_DATA2_Kayak,      0)
  reg.write(KAYAK.CLK_DDS_DATA3_Kayak,      0)
  reg.write(KAYAK.CLK_DDS_INS_Kayak, (KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW_WE | (0x10 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET)))
  if not ddsWait(reg): # Wait for Shifter Busy.
    return False

  reg.write(KAYAK.CLK_DDS_DATA0_Kayak,   0x90) # Power down un-used sections.
  reg.write(KAYAK.CLK_DDS_DATA1_Kayak,      0)
  reg.write(KAYAK.CLK_DDS_DATA2_Kayak,      0)
  reg.write(KAYAK.CLK_DDS_DATA3_Kayak,      0)
  reg.write(KAYAK.CLK_DDS_INS_Kayak, (KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW_WE | (0x11 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET)))
  if not ddsWait(reg): # Wait for Shifter Busy.
    return False

  reg.write(KAYAK.CLK_DDS_DATA0_Kayak,      0) # Write the frequency tuning word.
  reg.write(KAYAK.CLK_DDS_DATA1_Kayak, 0x5a00)
  reg.write(KAYAK.CLK_DDS_DATA2_Kayak,  0x262)
  reg.write(KAYAK.CLK_DDS_DATA3_Kayak,      0)
  reg.write(KAYAK.CLK_DDS_INS_Kayak, (KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW_WE | (0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET)))
  if not ddsWait(reg): # Wait for Shifter Busy.
    return False

  # TODO : Update default DIG DDS Frequency once it has been decided
  # Setup DIG DDS (default 1.9Ghz)
  reg.write(KAYAK.CLK_DDS_CSR_Kayak, 3 | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)

  reg.write(KAYAK.CLK_DDS_DATA0_Kayak,   0x99)  # Setup serial config port.
  reg.write(KAYAK.CLK_DDS_DATA1_Kayak,  0x902)
  reg.write(KAYAK.CLK_DDS_DATA2_Kayak,      0)
  reg.write(KAYAK.CLK_DDS_DATA3_Kayak,      0)
  reg.write(KAYAK.CLK_DDS_INS_Kayak, (KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW_WE | (0x10 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET)))
  if not ddsWait(reg): # Wait for Shifter Busy.
    return False

  reg.write(KAYAK.CLK_DDS_DATA0_Kayak,   0x90) # Power down un-used sections.
  reg.write(KAYAK.CLK_DDS_DATA1_Kayak,      0)
  reg.write(KAYAK.CLK_DDS_DATA2_Kayak,      0)
  reg.write(KAYAK.CLK_DDS_DATA3_Kayak,      0)
  reg.write(KAYAK.CLK_DDS_INS_Kayak, (KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW_WE | (0x11 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET)));
  if not ddsWait(reg): # Wait for Shifter Busy.
    return False

  reg.write(KAYAK.CLK_DDS_DATA0_Kayak,      0) # Write the frequency tuning word.
  reg.write(KAYAK.CLK_DDS_DATA1_Kayak, 0xecc0) # ((2^48)/(2^30 Hz*16))* 1,900,000,000 Hz
  reg.write(KAYAK.CLK_DDS_DATA2_Kayak, 0x1c4f)
  reg.write(KAYAK.CLK_DDS_DATA3_Kayak,      0)
  reg.write(KAYAK.CLK_DDS_INS_Kayak, (KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW_WE | (0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET)))
  if not ddsWait(reg): # Wait for Shifter Busy.
    return False

  reg.write(KAYAK.CLK_DDS_CSR_Kayak, 0 | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)

  print ("=> finished clk reset.")
  return True
