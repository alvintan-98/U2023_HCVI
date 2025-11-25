#!/usr/bin/python3
#**************************************************************************
# (c) Copyright 2024-2024, Cohu Inc.                                      *
#   This computer program includes Confidential, Proprietary Information  *
#   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
#   by Cohu, you have no license to use or exploit this program, and all  *
#   use, disclosure, and/or reproduction is prohibited unless authorized  *
#   in writing by an officer of Cohu.  All Rights Reserved.               *
#**************************************************************************
# This Python module clears FPGA's on the Phoenix tester.
# CPI is cleared by erasing the first sector of the flash device.
# The cmiService must have been started with the instrument/FPGA database
# specified in order for execute the CAP APIs.
import os, sys

usage = """Usage: ClearFpga.py -slot=<slot>
Clears FPGA for a given slot (for cpi, clears Code Flash Device).

Parameters:
  -slot=<slot>  : Clear system defined FPGA's on given slot
"""

slot="Slot"

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

import InstrGeneric
from InstrGeneric import TesterBus

def processArgs():
    global slot
    err = 0
    argc = 0
    numargs = len(sys.argv)
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1): continue
        if (argc > numargs): err = 1
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) != 2): err = 1
        if (cmd == "-slot"): slot += asplit[1]
        else: err = 1
    return err != 0

def main():
    global slot
    if (processArgs()): # help information
        print(usage)
        sys.exit()

    instr = TesterBus.Resource(slot).getInstrument()
    for module in instr.listModules():
        if (module.startswith("CPI")):
            bussm = instr.getModule(module)
            eep = bussm.rawEeprom("Code")
            eep.write(0    ,[-1, -1, -1, -1])
            eep.write(16384,[-1, -1, -1, -1])
            print("Slot["+str(bussm.getSlotId())+"]:"+bussm.getFullName()+" "+module+" "+eep.getName()+" eeprom is cleared.\nPlease power cycle the test head and reboot the workstation.")

if __name__ == '__main__':
    main()
