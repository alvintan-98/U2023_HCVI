#!/usr/bin/python3

# When running unit tests inside a nightly build,
# "$LATEST_BUILD" has been set.
# Import the modules from the VOB:
import sys
sys.path.append("/vobs/lc-comp/core/instrument_generic/capconnect")
sys.path.append("/vobs/lc-comp/core/testerbus/capconnect")
sys.path.append("/vobs/lc-comp/cosmos/cap/area")
sys.path.append("/vobs/idrivers/config/python_helpers")

import time
import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

rsrc = TesterBus.Resource("PHX_THCTL")
ritem = rsrc.getFirstRsrcItem()
instr = ritem.getInstrument()

print(instr.display())
print() 
i2cList = instr.listI2cBuss()
print(instr.getName()+" I2C bus's=",i2cList)
for i2cName in i2cList:
	i2c = instr.getI2cBus(i2cName)
	devs = i2c.getDevices()
	cols = i2c.getCollisions()
	print("  I2c:"+i2cName+" Devices= "+str(devs))
	if (cols): print("     Collisions= "+str(cols))

print()
time.sleep(0.2) # Allow time to get new samples, approx 100ms between according to LM75 spec
print("  Temp:", instr.getBoardTemperature(), instr.getBoardTemperature())
time.sleep(0.2)
print("  Temp:", instr.getBoardTemperature(), instr.getBoardTemperature())
time.sleep(0.2)
print("  Temp:", instr.getBoardTemperature(), instr.getBoardTemperature())
time.sleep(0.2)
print("  Temp:", instr.getBoardTemperature(), instr.getBoardTemperature())
time.sleep(0.2)
print("  Temp:", instr.getBoardTemperature(), instr.getBoardTemperature())

