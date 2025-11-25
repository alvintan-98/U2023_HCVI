import gpib
import time

# device open settings:
# device: 0
# pad: 22 (for 3458A)
# sad: 0
# tmo: 10s
# eot: 1
# eos: REOS | XEOS
gpib.open(0, 22, 0, gpib.T10s, 1, gpib.REOS | gpib.XEOS)

# throw a reset and give it time to reset
gpib.write('RESET')
time.sleep(0.6)

# some known working setup values
gpib.write('PRESET NORM')    # normal preset
gpib.write('OFORMAT ASCII')    # results in ascii format
gpib.write('END ALWAYS')    # always end on result readback
gpib.write('TRIG HOLD')        # hold trigger until a trigger is issued
gpib.write('LOCK ON')        # lock the front panel

# get the ID of the meter using read and write
gpib.write('ID?') 
print (gpib.read())


# do some voltage measurements in 10V range
gpib.write('FUNC DCV, 10')
for i in range(0,10):
    # query for a measurement, convert it to a float and print (it)
    print (float(gpib.query('TRIG SGL')))
    time.sleep(0.1)

# give the engineer his front panel back
gpib.write('LOCK OFF')




