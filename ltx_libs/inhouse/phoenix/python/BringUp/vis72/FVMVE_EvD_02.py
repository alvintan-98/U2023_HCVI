def cmdFVMV(argLst):
    global spiPortSetup

    # note: DMM will measure over cal busforce lines (output of DPS)
    #       PVM will measure over sense lines (no sense connection to cal bus)

    retVal = True
    
    pvmRng = 1  # 6V range
    
    vstep = 0.0
#    Vpoints is made global
#    Vpoints = 50    # Number of test points - 1

    # open the GPIB port to the 3458A
    gpib_A3458.open(0, 22, 0, gpib_A3458.T10s, 1, gpib_A3458.REOS | gpib_A3458.XEOS)

    # throw a reset and give it time to reset
    gpib_A3458.write('RESET')
    time.sleep(0.6)

    # some known working setup values
    gpib_A3458.write('PRESET NORM')    # normal preset
    gpib_A3458.write('OFORMAT ASCII')    # results in ascii format
    gpib_A3458.write('END ALWAYS')    # always end on result readback
    gpib_A3458.write('FIXEDZ ON')  # always use 10M input resistance
    #gpib_A3458.write('TRIG HOLD')        # hold trigger until a trigger is issued

    print ("DPS Force Voltage / Measure Voltage check")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1") # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10) # Select 10MHz speed.
    spiCap.setI("Mode",  0)  # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp) # write (addr,data) bytes.
    
    # connect DMM to cal force lines (directly on output)
    ThctlConnectDmmForce_O()
    
    # connect DMM through THCTL
    #ThctlConnectDmmForceToSense()    
    
    # connect cal bus to local cal bus
    ConnectSystemCalbus()
    
    doSpiWrite(spiCap, [0x24, 0x01]) # Connect force line to cal bus
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    doSpiWrite(spiCap, [0x2D, 0x00]) # DO NOT Connect force to sense line, we want to keep PVM separated from force lines
    time.sleep(0.5) # relay takes a while

#    loop is made global
#    loop = 1    # so far only 1 loop, done for compatibility
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                   # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0140)                    # Disable DPS, Select 5uA range, Enable Meas_out, Meas_out to VSENSE

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8180)                    # Enable 10k force/sense resistor, SYS_xxx closed, Guard to Hi-Z
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        #dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0000)                 # Set ADC to no averaging, no oversampling
        time.sleep(0.05)

        dispWriteReg(strChan, "PVM_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        # connect the sense lines
        if (int(argNum) > 23) and (int(argNum) < 32) : # first group of 8
            doSpiWrite(spiCap, [0x2E, 0x01])                         # Group 1 sense on
        if (int(argNum) > 31) and (int(argNum) < 40)  : # second group of 8
            doSpiWrite(spiCap, [0x2F, 0x01])                         # Group 2 sense on
        if (int(argNum) > 39) and (int(argNum) < 48)  : # third group of 8
            doSpiWrite(spiCap, [0x30, 0x01])                         # Group 3 sense on
                
        for rng in xrange(0, 3):
        
            if rng == 0 :   # -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
            
                gpib_A3458.write('FUNC DCV, 10')                                # Set correct voltage range
        
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)            # Power up Force Amplifier, MEASOUT gain = 1.0
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB140)            # Enable DPS, Select 1A range
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)         # Set ADC to +/-10V range
                time.sleep(0.05)
                
                pvmRng = 1  # 6V range
                dispWriteReg(strChan, "PVM_SETTLING_DELAY", 0x01FF00FF)         # Set PVM to +/-6V range, 1ms settling delay
                time.sleep(0.05)
                
                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints
                
            if rng == 1 :   # -2.5V to +6.0V range + 5% over range;
        
                gpib_A3458.write('FUNC DCV, 10')                                # Set correct voltage range
        
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)            # Power up Force Amplifier, MEASOUT gain = 1.0
                time.sleep(0.05)

                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA940)            # Enable DPS, Select 0.5A range
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)         # Set ADC to +/-10V range
                time.sleep(0.05)
                
                pvmRng = 1  # 6V range
                dispWriteReg(strChan, "PVM_SETTLING_DELAY", 0x01FF00FF)         # Set PVM to +/-6V range, 1ms settling delay
                time.sleep(0.05)
                
                vmin  = -2.625
                vstep = (6.300 - vmin) / Vpoints
                
            if rng == 2 :   # -2.5V to +20.0V range + 5% over range; -2.625V -> 0x0E59, +21.0V -> 0xFA67
        
                gpib_A3458.write('FUNC DCV, 100')                                # Set correct voltage range
        
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)            # Power up Force Amplifier, MEASOUT gain = 0.2
                time.sleep(0.05)

                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8140)            # Enable DPS, Select 5uA range
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)         # Set ADC to +/-10V range
                time.sleep(0.05)
                
                pvmRng = 0  # 25V range
                dispWriteReg(strChan, "PVM_SETTLING_DELAY", 0x01FF01FF)         # Set PVM to +/-25V range, 1ms settling delay
                time.sleep(0.05)
                
                vmin  = -2.625
                vstep = (21.0 - vmin) / Vpoints

            strFile = "FVMV_R%d_%s.csv" % (rng, strTod)
            f = open(strFile, 'a')
            
            # MV(DPS) is the Measure Voltage of the AD5560
            # MV(PVMA) is the PVM measurement through the AD5560
            # MV(PVMS) is the PVM measurement using the AD5560 bypass switch

            print ("Loop Ch Point    FV      DMM        MV(DPS)    PVM(0)     MV(PVMA)   MV(PVMS)")
            
            if headerDone == 0:
                f.write ("Loop, Chan, Point, FV, DMM, MV(DPS), PVM(0), MV(PVMA), MV(PVMS)\n")
                
            hVal = DpsFVtoHex(0.0)                                              # Force ~0V

            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                    # Write force value
            time.sleep(1.5)                                                     # long settling time, because 500k / 10k feedback loop
            
            dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0009)                 # Close Force photomos, connect DGS to GND
            time.sleep(0.05)

            for hloop in xrange(0, (Vpoints + 1)):
            
                hVal = DpsFVtoHex(vmin + (hloop * vstep))

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time
                
                dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                if rng == 2 :
                    MVDPS = DpsHextoMV(rval, 1)
                else :
                    MVDPS = DpsHextoMV(rval, 0)
                    
                dispWriteReg(strChan, "PVM_MEASURE_CONFIG", 0xFFFF2700)         # Set ADC to 128 averaging, close NULL switch
                MVDMM = float(gpib_A3458.query('TRIG SGL'))                     # measure with DMM

                dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0004)          # Start PVM measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "PVM_LOOP_DATA")                    # read PVM raw data
    
                MVPVMN = PvmHextoMV(rval, pvmRng)
                
                dispWriteReg(strChan, "PVM_MEASURE_CONFIG", 0xFFFF0700)         # Set ADC to 128 averaging, open NULL switch
                
                dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0004)          # Start PVM measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "PVM_LOOP_DATA")                    # read PVM raw data
    
                MVPVMA = PvmHextoMV(rval, pvmRng)
                
                dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0180)            # Enable 10k force/sense resistor, disconnect SYS_xxx Guard to Hi-Z
                time.sleep(0.05)
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0x00020002)             # Close PVM bypass switch
                time.sleep(0.5)
                
                dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0004)          # Start PVM measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "PVM_LOOP_DATA")                    # read PVM raw data

                MVPVMS = PvmHextoMV(rval, pvmRng)
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0x00020000)             # Open PVM bypass switch
                time.sleep(0.5)
                
                dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8180)            # Enable 10k force/sense resistor, connect SYS_xxx Guard to Hi-Z
                time.sleep(0.05)

                print ("%4d %2d %5d %8.3f %10.6f %10.6f %10.6f %10.6f %10.6f" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM, MVDPS, MVPVMN, MVPVMA, MVPVMS))
                f.write( "%d, %d, %d, %g, %g, %g, %g, %g, %g\n" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM, MVDPS, MVPVMN, MVPVMA, MVPVMS))
                
            hVal = DpsFVtoHex(0.0)                                              # Force ~0V

            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                    # Write force value
            time.sleep(1.5)                                                     # long settling time, because 500k / 10k feedback loop
                
            f.close()
            
        hVal = DpsFVtoHex(0.0)                                              # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                    # Write force value
        time.sleep(0.1)                                                     # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0000)                 # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        headerDone = 1  # header must have been done now
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)    # Power down Force Amplifier
        time.sleep(0.05)
        
    doSpiWrite(spiCap, [0x24, 0x00]) # disconnect force line
    doSpiWrite(spiCap, [0x31, 0x00]) # disconnect sense line
    time.sleep(0.5) # relay takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM from cal force lines
    ThctlDisconnectDmmForce()
    time.sleep(0.2)

    # disconnect DMM through THCTL
    #ThctlDisconnectDmmForceFromSense()

    return retVal
