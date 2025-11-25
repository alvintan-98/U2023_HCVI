#!/usr/bin/python3
# Thu Jan 18 17:47:22 2018
from ..generic.registry import registry

#################################################################################
registry['help']['reg']['BD_CMD_CUR_ADR']='''

    0x0368:    BD_CMD_CUR_ADR - Current command address


        ------+-------+-------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                 
        ------+-------+-------------------------------------------------------------------------------------------------------------
        11:00 | VAL   | The internal address of the last sequencer command that was executed or is being executed. Note that        
              |       | this is the index of the command in internal  command memory and not the CPU address used to stuff command  
              |       | memory. Internally, the sequencer has 4K command locations.  Each command occupies 4 addresses of CPU       
              |       | address space, meaning that the corresponding CPU address is 4 times the BD_CMD_CUR_ADR register VAL field  
              |       | value.  For example, if the value of this register is 0x80, indicating that the 129th command in command    
              |       | memory has been executed or is being executed, the corresponding CPU address in relation to BD_CMEM and     
              |       | BD_CMEM_P is 0x180.                                                                                         
              |       | The BD_CMD_CUR_ADR register is initialized from the BD_CMD_STADR register when the sequencer is armed using 
              |       | the BD_CSR register ARM bit.                                                                                
        ------+-------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_CMD_MEM']='''

    0x0360:    BD_CMD_MEM - Hydrant for Command memory

        This is the data hydrant for reading and writing internal firmware BDMS command sequence memory.
        Each read or write operation to BD_CMD_MEM advances the BD_CMD_MEM_P register pointer.  Three consecutive reads or writes from or to BD_CMD_MEM
        are required to access a single controller command.  Each command is accessed as three, 32-bit words and starts on an address (BD_CMD_MEM_P)

        ------+-------+-----------------------------------------------------------
          Bit | Name  | Description                                               
        ------+-------+-----------------------------------------------------------
        31:00 | VAL   | BDMS sequencer command memory data hydrant.  Each command 
              |       | is stored on an address (BD_CMD_MEM_P) boundary that is   
              |       | divisible by 4 as three 32-bit data items.                
        ------+-------+----------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_CMD_MEM_P']='''

    0x0364:    BD_CMD_MEM_P - Pointer for Command memory

        BD_CMD_MEM_P is the pointer for the BD_CMD_MEM hydrant for internal firmware BDMS sequencer command memory.

        ------+-------+-------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                 
        ------+-------+-------------------------------------------------------------------------------------------------------------
        13:00 | ADR   | Address of the next read or write operation using the associated BD_CMD_MEM hydrant.  Successive reads      
              |       | or writes of this register increment the ADR field skipping addresses where the least significant 2 bits    
              |       | are 0b11.  For example, starting at ADR = 0x0, successive reads or writes will increment.  the ADR field in 
              |       | the following pattern:                                                                                      
              |       | 0 - 1 - 2 - 4 - 5 - 6 - 8 - 9 - 10 - 12 - 13 - 14 - etc.                                                    
        ------+-------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_CMD_STOP_ADR']='''

    0x035C:    BD_CMD_STOP_ADR - Command Sequence stop address

        BDMS command sequence stop address. This is the address of the last command that is executed by the BDMS sequencer during BDMS command sequence
        execution.

        ------+--------+---------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                             
        ------+--------+---------------------------------------------------------------------------------------------------------
           14 | ADR_WE |                                                                                                         
        ------+--------+---------------------------------------------------------------------------------------------------------
        13:00 | ADR    | Last address for BDMS command sequence execution. When the BDMS sequencer begins execution of a         
              |        | command sequence this is the CPU address of the last command that is executed.  The least significant 2 
              |        | bits of this field will always be zero to align on a command boundary (Each command occupies 4, 32-bit  
              |        | words of the command memory CPU address space). For example, if CPU addresses 4, 5, 6, 7 store the last 
              |        | command to be executed, then the BD_CMD_STOP_ADR register ADR field should be written with 0x4.         
        ------+--------+--------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_CMD_STRT_ADR']='''

    0x0358:    BD_CMD_STRT_ADR - Command Sequence start address

        BDMS command sequence start address. This is the CPU address of the first command to be executed by the BDMS sequencer when BDMS command
        sequence execution is initiated.

        ------+--------+----------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                              
        ------+--------+----------------------------------------------------------------------------------------------------------
           14 | ADR_WE |                                                                                                          
        ------+--------+----------------------------------------------------------------------------------------------------------
        13:00 | ADR    | Start address for BDMS command sequence execution. When the BDMS sequencer begins execution of a         
              |        | command sequence this is the CPU address of the first command that is executed.  The least significant 2 
              |        | bits of this field will always be zero to align on a command boundary (Each command occupies 4, 32-bit   
              |        | words of the command memory CPU address space).                                                          
        ------+--------+---------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_CSR']='''

    0x0300:    BD_CSR - Control and status register

        The global STATUS register BD_BUSY bit is asserted high when any of the DBUSY, CBUSY, IBUSY or PBUSY bits in the BD_CSR register is asserted
        high.

        ------+---------------------+-------------------------------------------------------------------------------------------------------------
          Bit | Name                | Description                                                                                                 
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           30 | DBG_ARMED_WHEN_BUSY | Asserteed high when an attempt to ARM the BDMS sequencer is made while it is busy.                          
              |                     | NOT FOR SOFTWARE USE. DEBUG ONLY.                                                                           
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           29 | DBG_TRIG_NOT_ARMED  | Asserted high when a CPU trigger (BD_CSR register SWTRIG bit) is received while the                         
              |                     | BDMS sequencer is unarmed.                                                                                  
              |                     | NOT FOR SOFTWARE USE. DEBUG ONLY.                                                                           
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           28 | DPOL_START_ERR      | Asserted high if the force voltage polarity of the first sequence command does not match                    
              |                     | the BD_CSR register DPOL polarity prior to sequence execution. This is a sticky bit and must be written     
              |                     | with a logic 1 to clear it to 0.                                                                            
              |                     | Note that if  the force voltage polarity of the first sequence command does not match the BD_CSR register   
              |                     | DPOL polarity at the start of sequence execution, sequence execution will continue as normal, even though   
              |                     | the DPOL_START_ERR bit is asserted high.                                                                    
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           27 | ICAL_DIS_WE         |                                                                                                             
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           26 | ICAL_DIS            | Disable current measurement calibration. When ICAL_DIS is a logic 0, BDMS ADC current samples are           
              |                     | calibrated before storing in sequencer current history and sample memory, and the independent current       
              |                     | measurement accumulator.  When ICAL_DIS is a logic 1, then no calibration is applied to BDMS ADC current    
              |                     | samples and the raw sample data read from the ADC devices is stored.                                        
              |                     | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.                                          
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           25 | DCAL_DIS_WE         |                                                                                                             
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           24 | DCAL_DIS            | Disable DAC value calibration. When DCAL_DIS is a logic 0 and value written to the BD_FORCE                 
              |                     | register will be calibrated before transfer to the actual DAC device. When DCAL_DIS is a logic 1, no        
              |                     | calibration is performed and the value written to the actual DAC device is the same as that written to the  
              |                     | BD_FORCE register.                                                                                          
              |                     | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.                                          
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           23 | OVERI               | Indicates that one or more DUT pins experienced an over-current condition while executing a Command         
              |                     | Sequence.  This bit is a logical OR of all BD_OVERI register OVERI bits and can only be cleared by clearing 
              |                     | the OVERI bits in the individual BD_OVERI registers, by setting the ARM bit when the BDMS Controller is     
              |                     | idle and the BD_PINS register ENABLE bits are asserted for affected channels.                               
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           22 | ABORT               | A write to this bit will result in a pulse on the ABORT REQUEST wired-OR bus shared between the             
              |                     | four segments on a ChezPin instrument board.  Subsequently, the ABORT REQUEST bus will abort any BDMS       
              |                     | command sequence execution that may be in progress on any of the four segments. When a pulse occurs on the  
              |                     | ABORT REQUEST bus the command sequence will be put into an idle mode with ARM, IBUSY, and CBUSY all logic 0 
              |                     | for all four segments. The state of sample memory, sample accumulator registers, and the sample count       
              |                     | register at the instant when the ABORT REQUEST bus pulse occurred will be retained.                         
              |                     | A write to the BD_CSR register ABORT bit will also stop any single-shot current measurement that may be in  
              |                     | progress and clear the IBUSY bit.  The state of the sample accumulator at the instant the ABORT occurred    
              |                     | will be retained.                                                                                           
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
        20:19 | RUN_ST              | 0x0 : BDMS Controller (if BDMS_MODE==0) or single-shot current measurement function (if                     
              |                     | BDMS_MODE==1) is idle. 0x1 : BDMS Controller or single-shot current measurement function armed (ARM bit is  
              |                     | set).  0x2 : BDMS Controller or single-shot current measurement function running (ARM bit was set and a     
              |                     | pulse on the START REQUEST wried-OR bus has occurred). A value of 0x3 is reserved for future use.           
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           12 | SWTRIG              | A write to this bit will result in a pulse being issued on the START REQUEST wired-OR bus that is           
              |                     | shared between the four segements on a ChezPin instrument board.  A pulse on the START REQUEST bus will     
              |                     | initiate a command sequence execution for any of the four segments on which the BDMS is ARM'd.  It will     
              |                     | also trigger the BD_DAC_REF_PRIME register transfer to BD_DAC_REF for any of the four segments where the    
              |                     | BD_DAC_REF_PRIME register ARM bit is set to a logic 1.                                                      
              |                     | For single-shot current measurement execution (BDMS_MODE==1) a write to this bit will initiate the          
              |                     | measurement if the BD_CSR register ARM bit is set to a logic 1.                                             
              |                     | A CPU write to the BD_CSR register SWTRIG bit will be ignored if the BDMS Controller is in the process of   
              |                     | executing a command sequence, updating the force voltage DAC via BD_DAC_REF_PRIME, or when performing a     
              |                     | single-shot current measurement operation.                                                                  
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           11 | ARM_WE              |                                                                                                             
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
        10:09 | ARM                 | 00 : ARM is not active for any BDMS operation                                                               
              |                     | 01 : ARM active for command sequence executionandsingle-shot measurement                                    
              |                     | 10 : ARM active for synchronized BDMS DAC force voltage operations                                          
              |                     | 11 : Illegal                                                                                                
              |                     | When Set to 01 :                                                                                            
              |                     | Before the BDMS Controller or single-shot current measurement function will start in response to either a   
              |                     | CPU write of the SWTRIG bit or a backplane event issued on any of the four segments on a ChezPin            
              |                     | instrument, the ARM field must be set to the value 0b01.  If the BDMS is operating in command sequence      
              |                     | execution mode (if BDMS_MODE==0), writing the ARM field with a value of 0b01 will also clear the BD_OVERI,  
              |                     | BD_IPEAK, BD_SAMP_CNT, and BD_SAMP_ACC registers, initialize the BD_CMD_CUR_ADR register from the           
              |                     | BD_CMD_STADR register, and clear the history and sample memory storage pointers.                            
              |                     | If the BDMS is operating in single-shot current measurement mode (if BDMS_MODE==1), writing the ARM field   
              |                     | with the value 0b01 will also clear the per-pin BD_SAMP_ACC registers for participating pins and clear the  
              |                     | BD_SAMP_CNT register.                                                                                       
              |                     | The ARM field is cleared to the value 0b00 when the BD_CSR register ABORT bit is written on any of the four 
              |                     | segments on a ChezPin instrument.                                                                           
              |                     | When Set to 0b10:                                                                                           
              |                     | Before a synchronized update of the BD_DAC_REF registers on all four segments can be performed, the ARM     
              |                     | field must be set to a value of 0b10, on all four segments.  Then, a CPU trigger, by writing the SWTRIG     
              |                     | bit, or a backplane event on any of the four segments will cause the simultaneous transfer of the           
              |                     | BD_DAC_REF_PRIME register on each segment to the BD_DAC_REF register.                                       
              |                     | Note that for both 0b01 and 0b10 ARM settings, the ARM field and SWTRIG bit can be written in the same CPU  
              |                     | cycle to ARM and immediately trigger the BDMS operation. For command sequence execution and synchronized    
              |                     | BD_DAC_REF register updates, the other three segments should previously have had there BD_CSR register ARM  
              |                     | fields set  before issuing the simultaneous ARM set and SWTRIG on the fourth segment.                       
              |                     | When Attempt to Set to 0b11:                                                                                
              |                     | This is an illegal setting.  Any attempt to set the ARM field to 0b11 will have no effect and the value of  
              |                     | the ARM field will remain at whatever value it was prior to the attempt.                                    
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           08 | DPOL_WE             |                                                                                                             
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           07 | DPOL                | Polarity of the DAC output amplifier range for DACs on segments 1, 2, 3, and 4. This bit can be             
              |                     | written directly by the CPU or changed on a command by command basis during BDMS command sequence execution 
              |                     | using the command word DPOL bit.                                                                            
              |                     | If the BD_CSR register DPOL bit is a logic 0, the polarity is positive and the DAC output amplifier will    
              |                     | operate in the range 0 to +100V.  If it is a logic 1, then the polarity is negative and the DAC output      
              |                     | amplifier will operated in the range 0 to -100V.                                                            
              |                     | When the DPOL bit is changed as a result of either a CPU write or command sequence execution, firmware will 
              |                     | switch the polarity of the DAC output amplifier power rail, as appropriate.  While the polarity is being    
              |                     | switched, the PBUSY bit is asserted logic 1.  PBUSY should be polled to determine when the power rail       
              |                     | polarity has changed and settled. The BD_PWR_RAIL_SW_TIME register is used to specify the time it takes for 
              |                     | the power supply rail to switch and settle to the new polarity.                                             
              |                     | The DPOL bit is also used by the firmware to determine whether negative or positive cal table values are to 
              |                     | be applied in calibration.                                                                                  
              |                     | IMPORTANT NOTE: Although the DPOL bit and associated PBUSY bit exist on all four segments within the Chez   
              |                     | Pin instrument, only the Chez FPGA on segment 1 will control the actual amplifier power rails.  Software    
              |                     | should only poll the PBUSY bit for the Chez FPGA on segment 1 to determine when power rail switching is     
              |                     | complete.                                                                                                   
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           06 | BDMS_MODE_WE        |                                                                                                             
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           05 | BDMS_MODE           | If this bit is set to a logic 1, then the trigger-related bits, ARM, SWTRIG, HWTRIG_EN, HWTRIG              
              |                     | and TRIG_ST can be used to initiate an single-shot current measurement operation. If this bit is set to a   
              |                     | logic 0, then the trigger-related bits can be used to initiate a breakdown measurement command sequence.    
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           04 | SBUSY               | Asserted high when any of the BDMS pin switches are opened or closed using the SW_DUT_CONNECT (or           
              |                     | BD_PINS) register.  Deasserted low when all BDMS pins have been opened or closed following a write to the   
              |                     | SW_DUT_CONNECT register and the associated settling time has elapsed.                                       
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           03 | PBUSY               | This bit is asserted high when the DPOL bit is changed and deasserted low when the power rail switch        
              |                     | is complete and settled.  PBUSY is asserted high for an interval equal to the value in the                  
              |                     | BD_RAIL_PWR_SW_TIME register.                                                                               
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           02 | CBUSY               | Asserted high when a stepped breakdown measurement process is initiated by setting the BD_CSR               
              |                     | register ARM bit.  It remains asserted from when a pulse occurs on the START REQUEST bus shared between the 
              |                     | four segments on a ChezPin instrument board through the end of the command execution sequence. Deasserted   
              |                     | when the stepped measurement process is complete, all measurement data is available in breakdown            
              |                     | measurement memory, BDMS switches have been closed (if opened) and the BDMS DAC has settled to 0V (settling 
              |                     | time has elapsed). 0 : No stepped measurement process is in progress 1 : Stepped measurement process is in  
              |                     | progress.                                                                                                   
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           01 | IBUSY               | Asserted high when an single-shot current measurement is in progress as a result of writing a 1 to          
              |                     | the IMEAS bit. Deasserted when the measurement is complete or a pulse occurs on the ABORT REQUEST bus       
              |                     | shared between the four segments on a ChezPin instrument board.  0 : No measurement in progress 1 :         
              |                     | Measurement in progress.                                                                                    
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           00 | DBUSY               | Asserted high when the BDMS DAC force voltage is updated by writing to the BD_DAC_REF register or           
              |                     | whenthe BD_DAC_PRIME register ARM bit is set to a logic 1. Deasserted when the associated DAC force voltage 
              |                     | update is complete and the BD_DACSTIME interval has elapsed, or in the case of the BD_DAC_PRIME register    
              |                     | ARM, when the ARM bit is cleared to zero by a CPU write operation. The DBUSY bit is not asserted during     
              |                     | breakdown voltage command sequence operations where the BDMS DAC is updated.  0 : No DAC update in          
              |                     | progress. 1 : DAC update in progress.                                                                       
        ------+---------------------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_DAC_COR']='''

    0x030C:    BD_DAC_COR - Cal-corrected version of BD_DAC_REF

        This register contains the calibration-corrected version of the value written to the BD_DAC_REF register, regardless of whether or not
        calibration correction is enabled for the DAC.

        ------+---------+---------------------------------------------------------------------------------
          Bit | Name    | Description                                                                     
        ------+---------+---------------------------------------------------------------------------------
           31 | UNF_OVF | This bit is set when calibration correction of the BD_DAC_COR value             
              |         | resulted in an overlflow or underflow of the 16-bit two's complement DAC value. 
              |         | If overflow occurs, the BD_DAC_COR register VAL field will saturate at the      
              |         | maximum positive value. If underflow occurs, the BD_DAC_COR register VAL field  
              |         | will saturate in the negative direction at the maximum negative value.          
        ------+---------+---------------------------------------------------------------------------------
        15:00 | VAL     | 16-bit, two's complement calibration-corrected version of the DAC setting       
              |         | written to the BD_DAC_REF register.  This is the two's complement value that is 
              |         | actually written to the DAC device. The LSB for the VAL field is 3.13mV.        
        ------+---------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_DAC_MIRROR']='''

    0x03AC:    BD_DAC_MIRROR - Last value written to the BD_DAC_REF

        This register contains the last value that was written to the BDMS DAC using the BD_DAC_REF register.  The value stored in BD_DAC_MIRROR may be
        a calibrated or uncalibrated version of the data written to BD_DAC_REF, depending on whether BDMS DAC calibration is enabled or not using the
        BD_CSR register DCAL_DIS bit.

        ------+---------+---------------------------------------------------------------------------------
          Bit | Name    | Description                                                                     
        ------+---------+---------------------------------------------------------------------------------
           31 | UNF_OVF | This bit is set when calibration correction of the BD_DAC_REF value             
              |         | resulted in an overlflow or underflow of the 16-bit two's complement DAC value. 
              |         | If overflow occurs, the BD_DAC_MIRROR register VAL field will saturate at the   
              |         | maximum positive value. If underflow occurs, the BD_DAC_MIRROR register VAL     
              |         | field will saturate in the negative direction at the maximum negative value.    
        ------+---------+---------------------------------------------------------------------------------
        15:00 | VAL     | The last value written to the BDMS DAC using the BD_DAC_REF register. The       
              |         | value in BD_DAC_MIRROR may be the calibrated or uncalibrated version of the     
              |         | value written to BD_DAC_REF depending on whether or not DAC calibration is      
              |         | enabled or disabled using the BD_CSR register DCAL_DIS bit. The LSB for the VAL 
              |         | field is 3.13mV.                                                                
        ------+---------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_DAC_REF']='''

    0x0308:    BD_DAC_REF - DAC force voltage value

        The contents of this register specify the force voltage update for the DAC device.  This register can be written directly by the CPU, or
        indirectly by triggering the BD_DAC_REF_PRIME register when the ARM field is set to 0b10.
        A write to this register will initiate an update of the BDMS force voltage DAC.  The BD_CSR register DBUSY bit is asserted high from when the
        BD_DAC_REF register is written until the DAC force voltage has been updated and the DAC settling time, specified by the contents of the
        BD_DAC_STIME register, has elapsed.
        The value written to the BD_DAC_REF register may or may not be calibrated before transfer to the actual DAC device.  The BD_CSR register
        DCAL_DIS bit is used to control whether or not calibration is performed. A CPU read of the BD_DAC_REF register will always return the
        uncalibrated value.  The calibrated value can be accessed using the BD_DAC_COR register.
        During BDMS Sequencer operation, the BD_DAC_REF register reports the llast voltage level written to the DAC from the sequencer. When the
        sequencer has completed execution, and no CPU writes of the BD_DAC_REF register have been performed, the BD_DAC_REF register should read-back a
        value of 0V.

        ------+--------+-------------------------------------------------------------------
          Bit | Name   | Description                                                       
        ------+--------+-------------------------------------------------------------------
           16 | VAL_WE |                                                                   
        ------+--------+-------------------------------------------------------------------
        15:00 | VAL    | 16-bit DAC force voltage value in two's complement format.        
              |        | Writing to this register initiates an update of the BDMS DAC      
              |        | force voltage.  The BD_CSR register DBUSY bit is asserted when    
              |        | this register is written and is deasserted low when the DAC force 
              |        | voltage update is complete and the settling time has elapsed.     
              |        | Note that any write to this register when the BDMS Controller is  
              |        | executing a Command Sequence will be ignored.                     
              |        | While the SPI transaction with the DAC device is in-progress,     
              |        | back pressure on the segbus interface will stall any attempt to   
              |        | read or write registers on the BDMS page (page3).  When the SPI   
              |        | transaction is complete, any stalled read or write requests will  
              |        | resolve successfully.  This ensures that no attempt to write the  
              |        | DAC will be dropped.                                              
              |        | In addition to providing CPU direct-access to BDMS force voltage  
              |        | updates, during BDMS sequencer operation, the BD_DAC_REF register 
              |        | reports the last value written to the DAC from the sequencer.     
              |        | The least significant bit of the VAL field represents a magnitude 
              |        | of 3.13mV.  When converting from floating point to two's          
              |        | complement binary, if desire value is positive,a round-half up    
              |        | algorithm should be used. If desired value is negative, a round   
              |        | half down algorithm should be used.                               
        ------+--------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_DAC_REF_PRIME']='''

    0x0318:    BD_DAC_REF_PRIME - Synchronized BD_DAC_REF reg update

        This register supports synchronized update of the BD_DAC_REF register on all four segments on the ChezPin instrument. When the BD_CSR register
        ARM field is set to 0b10 and a software trigger or backplane event occurs on any of the four instrument segments, the contents of the
        BD_DAC_REF_PRIME register VAL field (on all four segments) is immediately transferred to the BD_DAC_REF register. In the case of segment 1, the
        contents of the BD_DAC_REF register is then calibrated and updated in the actual DAC device providing the BDMS force voltage for all four
        segments. In the case of all four segments, the calibrated value on each segment is used in BDMS ADC current measurement calibration. Update of
        the BD_DAC_REF register using BD_DAC_REF_PRIME is just like a CPU write of the BD_DAC_REF register. However, unlike a CPU write of the
        BD_DAC_REF register, all four BD_DAC_REF registers across the four segments can be updated simultaneously with a trigger event on any of the
        four segments.
        When a trigger occurs, the BD_CSR register ARM field is cleared to 0b00.

        ------+--------+-------------------------------------------------------------------
          Bit | Name   | Description                                                       
        ------+--------+-------------------------------------------------------------------
           16 | VAL_WE |                                                                   
        ------+--------+-------------------------------------------------------------------
        15:00 | VAL    | 16-bit DAC force voltage value in two's complement format.        
              |        | Writing to this register does not immediately affect the force    
              |        | voltage DAC or BDMS current measurement calibration. Instead, the 
              |        | BD_CSR register ARM field must be set to 0b10 and a trigger event 
              |        | must occur to result in the contents of the BD_DAC_REF_PRIME      
              |        | register being transferred to the BD_DAC_REF register.  When this 
              |        | happens, it is just as if a CPU write of the BD_DAC_REF register  
              |        | had occurred. For segment 1, the single force voltage DAC for the 
              |        | entire instrument will be updated, and for all four segments the  
              |        | new value in the BD_DAC_REF register is used in BDMS measured     
              |        | current calibration.                                              
        ------+--------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_DAC_STIME']='''

    0x0310:    BD_DAC_STIME - DAC settling time

        Specifies the settling time for the DAC for both a force voltage update resulting from a write to the BD_FORCE register. The contents of
        BD_DACSTIME have no meaning when the DAC is updated as part of a breakdown measurement sequence.

        ------+--------+------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                        
        ------+--------+------------------------------------------------------------------------------------
           07 | VAL_WE |                                                                                    
        ------+--------+------------------------------------------------------------------------------------
        06:00 | VAL    | BDMS DAC settling time in units of 1usec. The DAC settling time timer starts       
              |        | when the DAC force voltage has been updated in the actual DAC device following a   
              |        | write to the BD_DAC_REF register and when the SPI transfer to the DAC device is    
              |        | complete.  The BD_CSR register DBUSY bit is asserted high from when the BD_DAC_REF 
              |        | register is written and is cleared when the BDMS DAC settling time, as specified   
              |        | in theis BD_DAC_STIME register has elapsed.                                        
        ------+--------+------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['BD_DCAL']='''

    0x031C:    BD_DCAL - DAC calibration value hydrant

        BDMS DAC calibration table hydrant.  This is an eight deep hydrant that is written with the calibration table values for the BDMS force voltage
        DAC.  If the BD_CSR register DCAL_DIS bit is a logic 0, then any value written to the BD_FORCE register will be calibrated using a third-order
        polynomial before transfer to the actual DAC device.  If the DCAL_DIS bit is a logic one, then no calibration will be performed.
        Address 0: 16-bit offset for positive DAC values.  Data format: signed Q0.15
        Address 1:  1st order factor for positive DAC values. Data format: unsigned Q1.15
        Address 2:  2nd order factor for positive DAC values. Data format: signed Q0.15
        Address 3:  3rd order factor for positive DAC values, Data format: signed Q0.15
        Address 4: 16-bit offset for negative DAC values. Data format: signed Q0.15
        Address 5:  1st order factor for negative DAC values. Data format: unsigned Q1.15
        Address 6:  2nd order factor for negative DAC values. Data format: signed Q0.15
        Address 7:  3rd order factor for negative DAC values. Data format: signed Q0.15
        Signed quantities in the above list are in two's complement format.

        ------+-------+--------------------------------------------------
          Bit | Name  | Description                                      
        ------+-------+--------------------------------------------------
        15:00 | DATA  | BDMS force voltage DAC calibration value hydrant 
              |       | organized as given above.                        
        ------+-------+-------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_DCAL_P']='''

    0x0320:    BD_DCAL_P - Address pointer for DAC cal hydrant

        Address pointer for the BD_DCAL hydrant

        ------+-------+-----------------------------------------
          Bit | Name  | Description                             
        ------+-------+-----------------------------------------
        02:00 | ADR   | Address pointer for the BD_DCAL hydrant 
        ------+-------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_HIST_MEM']='''

    0x036C:    BD_HIST_MEM - Per-pin, current history memory hydrant

        This is the per-pin data hydrant for reading and writing internal firmware BDMS current history memory.
        Each read or write operation to BD_HIST_MEM advances the BD_HIST_MEM_P register pointer for the selected resource.  A read of BD_HIST_MEM
        returns a 32-bit value containing a single 18-bit, two's complement ADC measurement and a flag to indicate whether or not this measurement was
        taken after an over-current condition was detected.
        BDMS current history measurements are taken at 20usec intervals during BDMS command sequence execution.  The first measurement is stored at

        ------+-------+-------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                         
        ------+-------+-------------------------------------------------------------------------------------
           31 | OVERI | When set to a logic one, this bit indicates that the current measurement            
              |       | reported in the IVAL field was taken following detection of an over-current         
              |       | condition.  When logic 0, this bit indicates that the current measurement was taken 
              |       | when no over-current condition had yet been detected.  OVERI is asserted high for   
              |       | the sample that caused the over-current condition and all subsequent samples.       
        ------+-------+-------------------------------------------------------------------------------------
        17:00 | IVAL  | 18-bit two's complement current measurement. The LSB for the VAL field is           
              |       | 98.9nA.                                                                             
        ------+-------+------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_HIST_MEM_CNT']='''

    0x0388:    BD_HIST_MEM_CNT - Per-pin, current history memory samp count

        Per-pin count of the number of measurements stored in current history memory since the last time the BDMS command sequencer was armed.

        ------+-------+--------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                            
        ------+-------+--------------------------------------------------------------------------------------------------------
        13:00 | VAL   | The number of measurement items stored in current history memory for each channel. This register is    
              |       | cleared for participating pins only when the BDMS is armed for either the BDMS command sequencer or an 
              |       | independent current measurement operation .                                                            
        ------+-------+-------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_HIST_MEM_DMA']='''

    0x0374:    BD_HIST_MEM_DMA - Current history memory DMA hydrant

        This is the data hydrant for reading internal firmware BDMS current history memory using DMA.
        Each read or write operation to BD_HIST_MEM advances the BD_HIST_MEM_P register pointer.  A read of BD_HIST_MEM returns a 32-bit value
        containing a single 18-bit, two's complement ADC measurement and a flag to indicate whether or not this measurement was taken after an over-
        current condition was detected.
        BDMS current history measurements are taken at 20usec intervals during BDMS command sequence execution.  The first measurement is stored at

        ------+-------+------------------------------------------------------------------------------
          Bit | Name  | Description                                                                  
        ------+-------+------------------------------------------------------------------------------
           31 | OVERI | When set to a logic one, this bit indicates that the current                 
              |       | measurement reported in the IVAL field was taken following detection of an   
              |       | over-current condition.  When logic 0, this bit indicates that the current   
              |       | measurement was taken when no over-current condition had yet been detected.  
              |       | OVERI is asserted high for the sample that caused the over-current condition 
              |       | and all subsequent samples.                                                  
        ------+-------+------------------------------------------------------------------------------
        17:00 | IVAL  | 18-bit two's complement current measurement. The LSB for the IVAL field      
              |       | is 98.9nA.                                                                   
        ------+-------+------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['BD_HIST_MEM_DMA_CHANS']='''

    0x0380:    BD_HIST_MEM_DMA_CHANS - Current history DMA pin participation

        Per-pin channel participateion mask for CPU read operations using the BD_HIST_MEM_DMA/BD_HIST_MEM_DMA_P hydrant.  See the BD_HIST_MEM_DMA_P
        register description for more details on how this register is used.

        ------+-----------+-----------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           01 | ENABLE_WE |                                                                                                           
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           00 | ENABLE    | Enables read back for the associated channel when using the BD_HIST_MEM_DMA/BD_HIST_MEM_DMA_P             
              |           | hydrant. Using this mask, specific channels can be skipped when reading back data using a single DMA read 
              |           | operation.                                                                                                
        ------+-----------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_HIST_MEM_DMA_P']='''

    0x0378:    BD_HIST_MEM_DMA_P - Pointer for current history memory DMA

        BD_HIST_MEM_DMA_P is the pointer for the BD_HIST_MEM_DMA hydrant for internal firmware BDMS current history memory.  When a CPU read of the
        BD_HIST_MEM_DMA hydrant occurs, this address pointer will advance to the next address to be read from current history memory.
        Associated with the BD_HIST_MEM_DMA/BD_HIST_MEM_DMA_P hydrant are three other registers, BD_HIST_MEM_DMA_CHANS, BD_HIST_MEM_DMA_STADR, and
        BD_HIST_MEM_DMA_RDSIZE.  The BD_HIST_MEM_DMA_CHANS specifies the channels that are to be read back by the CPU.  BD_HIST_MEM_DMA_STADR specifies
        the starting address for reads within each of those channels.  The BD_HIST_MEM_DMA_RDSIZE register specifies the number of measurement items
        that are to be read back for each channel.  When a DMA operation is initiated, CPU readback will start at the first channel specified in
        BD_HIST_MEM_DMA_CHANS.  Readback will start at the address within that channel specified by BD_HIST_MEM_DMA_STADR.  When the number of
        measurement items speficied by BD_HIST_MEM_DMA_RDSIZE have been read back from that channel, the DMA read operation shall advance to the next
        channel specified in BD_HIST_MEM_DMA_CHANS and repeat the process.  This will continues for all channels specified in BD_HIST_MEM_DMA_CHANS.
        When the last channel is read, if the DMA continues, it will loop back to the first channel and start again.
        If a DMA read operation stops, then the next DMA operation will start the above process all over again starting at the first channel specified
        in the BD_HIST_MEM_DMA_CHANS register.

        ------+-------+----------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                        
        ------+-------+----------------------------------------------------------------------------------------------------
        16:00 | ADR   | Address within a channel of the next read or DMA read operation using the BD_HIST_MEM_DMA hydrant. 
        ------+-------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_HIST_MEM_DMA_RDSIZE']='''

    0x037C:    BD_HIST_MEM_DMA_RDSIZE - Current history DMA hydrant read size

        Specifies the number of measurement items to be read back from each participating channel for CPU DMA reads of the BD_HIST_MEM_DMA hydrant.  See
        the BD_HIST_MEM_DMA_P register for more details on how this register is used.

        ------+-------+---------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                       
        ------+-------+---------------------------------------------------------------------------------------------------
        12:00 | VAL   | Number of measurement items to be read for each channel from current history memory. A value of 0 
              |       | means that the maximum number of current measurements will be read back for each channel.         
        ------+-------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_HIST_MEM_DMA_STADR']='''

    0x0384:    BD_HIST_MEM_DMA_STADR - Current history DMA start address

        Start address within each channel for DMA read operations using the BD_HIST_MEM_DMA hydrant.  See the BD_HIST_MEM_DMA_P register description for
        more details on how this register is used.

        ------+--------+----------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                  
        ------+--------+----------------------------------------------------------------------------------------------
           13 | VAL_WE |                                                                                              
        ------+--------+----------------------------------------------------------------------------------------------
        12:00 | VAL    | Start address within each channel for DMA read operations using the BD_HIST_MEM_DMA hydrant. 
        ------+--------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_HIST_MEM_P']='''

    0x0370:    BD_HIST_MEM_P - Pointer for current history memory hydrant

        This is the address pointer for the BD_HIST_MEM per-pin current history memory hydrant.

        ------+-------+------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                
        ------+-------+------------------------------------------------------------------------------------------------------------
        12:00 | ADR   | 13-bit address pointer for the the per-in current history memory hydrant BD_HIST_MEM. Each read of the     
              |       | BD_HIST_MEM hydrant will cause this address pointer to increment by 1.  When it reaches its maximum value, 
              |       | it will roll over to 0.                                                                                    
        ------+-------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['BD_ICAL']='''

    0x0334:    BD_ICAL - Single-shot current measure cal hydrant

        Resource-based BDMS ADC sample calibration table hydrant.  There are four instances of this register; one for each of the four ADC channels used
        in the BDMS.  This register is an ten-deep hydrant that is written with the calibration table values for the current measurement ADC.  If the
        BD_CSR register ICAL_DIS bit is a logic 0, then any value read from the ADC will be calibrated before storing in BDMS sample memory or the BDMS
        current sample accumulator .  If the DCAL_DIS bit is a logic one, then no calibration will be performed.
        Address 0: 18-bit offset for positive ADC values. Data format is signed Q0.17
        Address 1:  1st order factor for positive ADC values. Data format is unsigned Q1.17
        Address 2:  2nd order factor for positive ADC values. Data format is signed Q0.17
        Address 3:  3rd order factor for positive ADC values. Data format is signed Q0.17
        Address 4:  1st order common mode factor for positive ADC values.  Data format is signed Q0.17
        Address 5: 18-bit offset for negative ADC values. Data format is signed Q0.17
        Address 6:  1st order factor for negative ADC values. Data format is unsigned Q1.17
        Address 7:  2nd order factor for negative ADC values. Data format is signed Q.17
        Address 8:  3rd order factor for negative ADC values. Data format is signed Q.17
        Address 9:  1st order common mode factor for negative ADC values. Data format is signed Q.17
        Signed quantities in the above list are in two's complement format.
        Note that in the above list positive ADC values includes values in the range 0 to +12.7mA and negative values includes values in the range <0 to
        -12.7mA.
        The BD_ICAL_P register is the address pointer for this hydrant.
        IMPORTANT: BD_ICAL registers are not mapped to resources as shown in the tag.  Instead, the four BD_DCAL registers map to resources as follows:
        BD_ICAL register 0 : DUT pins 1, 5,  9,  13; resources 0, 4,  8,  12
        BD_ICAL register 1 : DUT pins 2, 6, 10, 14; resources 1, 5,  9,  13
        BD_ICAL register 2 : DUT pins 3, 7, 11, 15; resources 2, 6, 10, 14

        ------+-------+------------------------------------------------------------------
          Bit | Name  | Description                                                      
        ------+-------+------------------------------------------------------------------
        17:00 | DATA  | BDMS current measurement ADC calibration value hydrant organized 
              |       | as given above.                                                  
        ------+-------+------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['BD_ICAL_P']='''

    0x0338:    BD_ICAL_P - Address pointer for BD_ICAL

        Address pointer for the BD_ICAL BDMS current measurement calibration table hydrant.

        ------+-------+----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------
        03:00 | ADR   | The address pointer associated with the BDMS ADC calibration data hydrant register, BD_ICAL. 
        ------+-------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_IPEAK_FV']='''

    0x0350:    BD_IPEAK_FV - Per-pin, peak current force voltage

        Resource-based, per-pin register.  Force voltage setting corresponding to the peak absoluted current measurement reported in the BD_IPEAK_MI
        register for the same DUT pin.

        ------+-------+------------------------------------------------------------------------------
          Bit | Name  | Description                                                                  
        ------+-------+------------------------------------------------------------------------------
        15:00 | VAL   | BDMS force voltage DAC setting corresponding to the peak current             
              |       | measurement reported in the BD_IPEAK_MI register for the same pin. This is a 
              |       | 16-bit, two's complement value.                                              
        ------+-------+------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['BD_IPEAK_MI']='''

    0x034C:    BD_IPEAK_MI - Per-pin, peak current measurement

        Resource-based, per-pin register.  Peak absoluted current measurement across an entire BDMS command sequence execution for those steps
        (commands) where the peak current detect flag is set.

        ------+---------+------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                        
        ------+---------+------------------------------------------------------------------------------------
           31 | VALID   | Set to a logic 1 to indicate that a peak current measurement has been              
              |         | recorded since the last time the BDMS sequencer was armed.                         
        ------+---------+------------------------------------------------------------------------------------
           30 | CAL_EN  | If a logic 1, then calibration was applied to the measurement in the VAL           
              |         | field.  If logic 0, current calibration was diasabled and no calibration was       
              |         | applied                                                                            
        ------+---------+------------------------------------------------------------------------------------
           29 | UNF_OVF | If a logic 1, positive overflow or negative underflow occurred during              
              |         | calibration and the contents of the VAL field saturated at the maximum positive or 
              |         | maximum negative value as appropriate.                                             
        ------+---------+------------------------------------------------------------------------------------
        17:00 | VAL     | Peak current measurement taken across an entire breakdown voltage                  
              |         | measurement sequence for those step commands where peak current detection is       
              |         | enabled. Note, although it is the absolute value that determines peak current, it  
              |         | is the two's complement current measurement that is stored in this register. This  
              |         | is an 18-bit value. The LSB for the VAL field is 98.9nA.                           
        ------+---------+------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['BD_IPEAK_TI']='''

    0x0354:    BD_IPEAK_TI - Per-pin, peak current time increment

        Resource-based, per-pin register.  Time increment corresponding to the peak absoluted current measurement reported in the BD_IPEAK_MI register
        for the same DUT pin.

        ------+-------+----------------------------------------------------------------------------------
          Bit | Name  | Description                                                                      
        ------+-------+----------------------------------------------------------------------------------
        12:00 | VAL   | Time increment, in units of 20usec, corresponding to the peak current            
              |       | measurement reported in the BD_IPEAK_MI register for the same pin. VAL starts at 
              |       | 0; measurements recorded in the first 20usec interval in a sequence are labeled  
              |       | time increment 0.                                                                
        ------+-------+---------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_OVERI_FV']='''

    0x0344:    BD_OVERI_FV - Per-pin, over-current force voltage

        The BDMS force voltage DAC setting that resulted in the over-current condition reported in the BD_OVERI_MI register. This is a resource-based,
        per-pin register.  An over-current condition occurs when the magnitude of the measured current exceeds the sequencer command ILIMIT field, when
        over-current detection is enabled during command sequence execution.

        ------+-------+----------------------------------------------------------------------------
          Bit | Name  | Description                                                                
        ------+-------+----------------------------------------------------------------------------
        15:00 | VAL   | BDMS force voltage DAC setting corresponding to the over-current condition 
              |       | in the BD_OVERI_MI register.  Two's complement 16-bit value.               
        ------+-------+---------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_OVERI_MI']='''

    0x0340:    BD_OVERI_MI - Per-pin, over-current measurement

        The current measurement associated with an over-current condition at the associated DUT pin.

        ------+---------+----------------------------------------------------------------------------
          Bit | Name    | Description                                                                
        ------+---------+----------------------------------------------------------------------------
           31 | OVERI   | Asserted high if an over-current condition was detected for the            
              |         | associated DUT pin. Cleared when the BDMS command sequencer is armed.  An  
              |         | over-current condition occurs when the magnitude of the measured current   
              |         | exceeds the sequencer command ILIMIT field, when over-current detection is 
              |         | enabled during command sequence execution.                                 
        ------+---------+----------------------------------------------------------------------------
           30 | CAL_EN  | If a logic 1, then calibration was applied to the measurement in           
              |         | the VAL field.  If logic 0, current calibration was diasabled and no       
              |         | calibration was applied                                                    
        ------+---------+----------------------------------------------------------------------------
           29 | UNF_OVF | If a logic 1, positive overflow or negative underflow occurred             
              |         | during calibration and the contents of the VAL field saturated at the      
              |         | maximum positive or maximum negative value as appropriate.                 
        ------+---------+----------------------------------------------------------------------------
        17:00 | VAL     | Current measurement  associated with the over-current condition during     
              |         | a BDMS command sequence execution. 18-bit two's complement value. The LSB  
              |         | for the VAL field is 98.9nA.                                               
        ------+---------+---------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_OVERI_TI']='''

    0x0348:    BD_OVERI_TI - Per-pin, over-current time increment

        The BDMS time increment when the over-current condition reported in the BD_OVERI_MI register occurred. This is a resource-based, per-pin
        register.  An over-current condition occurs when the magnitude of the measured current exceeds the sequencer command ILIMIT field, when over-
        current detection is enabled during command sequence execution.

        ------+-------+---------------------------------------------------------------------------------
          Bit | Name  | Description                                                                     
        ------+-------+---------------------------------------------------------------------------------
        12:00 | VAL   | Time increment, in units of 20usec, when the over-current condition reported    
              |       | in the BD_OVERI_MI register occurred. VAL starts at 0; measurements recorded in 
              |       | the first 20usec interval in a sequence are labeled time increment 0.           
        ------+-------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_PINS']='''

    0x0304:    BD_PINS - Pin participation

        Per-pin BDMS pin configuration register.  This register reflects pin participation as specified using the SW_DUT_CONNECT register.
        IMPORTANT NOTE: THE BD_PINS REGISTER ENABLE BIT IS FOR DEBUG ONLY - THE BD_PINS REGISTER ENABLE BIT IS NOT FOR SOFTWARE USE.

        ------+-------------+--------------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                                  
        ------+-------------+--------------------------------------------------------------------------------------------------------------
           02 | CLR_RESULTS | A write of a logic 1 to this bit clears the BD_OVERI, BD_IPEAK, BD_SAMP_CNT, and BD_SAMP_ACC                 
              |             | registers, initialize the BD_CMD_CUR_ADR register from the BD_CMD_STADR register, and clear the history and  
              |             | sample memory storage pointers. This is functionally equivalent to the clear operations performed when the   
              |             | BD_CSR register ARM bit is set to a logic 1 from a logic 0 state.                                            
              |             | This is a self-clearing bit.                                                                                 
        ------+-------------+--------------------------------------------------------------------------------------------------------------
           01 | ENABLE_WE   |                                                                                                              
        ------+-------------+--------------------------------------------------------------------------------------------------------------
           00 | ENABLE      | If set to a logic 1, the associated pin will participate in any BDMS sequencer operation or                  
              |             | independent current measurement operation.  If set to a logic 0, this pin will not participate in any BDMS   
              |             | operation (except DAC force voltage). No memory or register contents associated with non-participating pins  
              |             | will be modified as a result of a BDMS operation.                                                            
              |             | A write to this register may open or close the associated DUT pin switches as appropriate.  There are two    
              |             | switches associated with each DUT pin; an LV switch and an HV switch.  When this ENABLE bit is set to 1 form 
              |             | a 0 state, the LV switch will first close, followed by a delay of 200usec, then the HV switch will close     
              |             | followed by a delay of 1000usec. When this ENABLE bit is cleared from a 0 to a 1, the HV switch is first     
              |             | opened followed by a delay of 1000usec, then the LV switch will close followed by a delay of 200usec.  While 
              |             | switches are being opened or closed the BD_CSR register SBUSY bit is asserted high.  If a write to this      
              |             | ENABLE bit does not change the state of the bit, then SBUSY will not be asserted high.                       
              |             | Note that any or all of the four DUT pins in each group can be enabled by writing the ENABLE bit of the      
              |             | BD_PINS register.  When more than one DUT pin is enabled, the current measured by the associated ADC channel 
              |             | will be the sum of the current at each of those pins.  In addition, the associated ADC measurement will be   
              |             | copied to all channels in memory (history and sample memory) for which DUT pins are enabled.                 
              |             | BDMS PIN PARTICIPATION SHOULD BE SPECIFIED USING THE SW_DUT_CONNECT REGISTER. THE BD_PINS REGISTER ENABLE    
              |             | BIT IS FOR DEBUG ONLY. THE BD_PINS REGISTER ENABLE BIT IS NOT FOR SOFTWARE USE.                              
        ------+-------------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_RAIL_PWR_SW_TIME']='''

    0x0314:    BD_RAIL_PWR_SW_TIME - DAC amplifier power rail switch settle time

        Settling time register for switching the polarity of the BDMS DAC output amplifier power rail polarity (using either the BD_CSR register DPOL
        bit or the DPOL bit in a sequencer command).

        ------+--------+-----------------------------------------------------------------------------------
          Bit | Name   | Description                                                                       
        ------+--------+-----------------------------------------------------------------------------------
           13 | VAL_WE |                                                                                   
        ------+--------+-----------------------------------------------------------------------------------
        12:00 | VAL    | Time required when switching (turning ON) the DAC output amplifier power          
              |        | supply rail polarity before the amplifier output has settled. VAL is specified in 
              |        | units of 1usec.                                                                   
        ------+--------+----------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_SAMP_ACC']='''

    0x0330:    BD_SAMP_ACC - Current measurement accumulator

        Per-pin BDMS current measurement accumulator.  This register will accumulate current measurements stored in single-shot current measurement
        memory, in the case of a single-shot current measurement operation, or in BDMS sample memory, in the case of breakdown measurement sequence
        execution.
        This register is cleared when either the single-shot current measurement function or the BDMS command sequencer is armed.

        ------+-------+---------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                           
        ------+-------+---------------------------------------------------------------------------------------
        28:00 | VAL   | Sum of all samples taken during an single-shot current measurement operation or       
              |       | a breakdown voltage sequence operation as a 39-bit two's complement value. This field 
              |       | is cleared when either of the single-shot current measurement function or the BDMS    
              |       | command sequencer is armed using the BD_CSR register ARM bit.                         
        ------+-------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_SAMP_CNT']='''

    0x0328:    BD_SAMP_CNT - Measure mem sample count

        Per-pin BDMS current measurement sample count.

        ------+-------+-------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                 
        ------+-------+-------------------------------------------------------------------------------------------------------------
        10:00 | VAL   | A count of the number of samples stored in sample memory since the last time the BDMS was armed (for        
              |       | single-shot current measurement or breakdown command sequence operation).  Only registers for participating 
              |       | pins (as defined using the SW_DUT_CONNECT register TMU_BDMS bits) are cleared when the BDMS is armed.  As   
              |       | each sample is stored in sample memory the value of this field increases by 1.  This field is cleared to 0  
              |       | when the BD_CSR register ARM bit is written with a logic 1.                                                 
        ------+-------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_SAMP_INT']='''

    0x032C:    BD_SAMP_INT - Single-shot current measure sample interval

        Sample interval for the single-shot current measurement function.

        ------+--------+----------------------------------------------------------------------------------
          Bit | Name   | Description                                                                      
        ------+--------+----------------------------------------------------------------------------------
           12 | VAL_WE |                                                                                  
        ------+--------+----------------------------------------------------------------------------------
        11:00 | VAL    | This is the interval between successive BDMS single-shot-current measurement     
              |        | samples in units of 20usec. A value of 0 for this field means the maximum sample 
              |        | interval of 4096 x 20usec.                                                       
        ------+--------+---------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_SAMP_MEM']='''

    0x038C:    BD_SAMP_MEM - Per-pin sample memory hydrant

        This is the per-pin data hydrant for reading and writing internal firmware BDMS current sample memory.
        Sample measurement data is read from sample memory in 32-bit word pairs by the CPU.  Each pair of words associated with a measurement is aligned
        to an even CPU address boundary.  The first word includes an18-bit current measurement (bits 17 to 0) in two's complement format. Also included
        is an over-current bit (bit 31) indicating that the measurement was taken on or after an over-current condition, a calibrated bit (bit 30)
        indicating that the current measurement was calibrated, and a saturated bit (bit 29, indicating that calibration caused the reported current
        measurement value to saturate (at a maximum negative or positive value, as appropriate).  The second word includes the 16-bit force voltage
        setting corresponding to the measurement, in two-s complement format (bits 15 to 0), and the corresponding time increment in units of 20usec

        ------+-------+---------------------------------------------------------------------
          Bit | Name  | Description                                                         
        ------+-------+---------------------------------------------------------------------
        31:00 | DATA  | Current sample measurement data.  Each measurement is stored        
              |       | as two, 32-bit words as described above.  The current field LSB is  
              |       | 98.9nA.  The force voltage field LSB is 3.13mV.  The time increment 
              |       | field LSB is 20usec.                                                
        ------+-------+--------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_SAMP_MEM_DMA']='''

    0x0394:    BD_SAMP_MEM_DMA - Sample memory DMA hydrant

        This is the data hydrant for reading internal firmware BDMS current history memory using DMA.
        Each read or write operation to BD_SAMP_MEM_DMA advances the BD_SAMP_MEM_DMA_P register pointer.
        Sample measurement data is read from sample memory in 32-bit word pairs by the CPU.  Each pair of words associated with a measurement is aligned
        to an even CPU address boundary.  The first word includes an18-bit current measurement (bits 17 to 0) in two's complement format. Also included
        is an over-current bit (bit 31) indicating that the measurement was taken on or after an over-current condition, a calibrated bit (bit 30)
        indicating that the current measurement was calibrated, and a saturated bit (bit 29, indicating that calibration caused the reported current
        measurement value to saturate (at a maximum negative or positive value, as appropriate).  The second word includes the 16-bit force voltage
        setting corresponding to the measuremen, in two-s complement format (bits 15 to 0) and the corresponding time increment in units of 20usec (bits
        to 28 to 16).
        Ordinarily, a CPU read of the BD_SAMP_MEM_DMA register will cause the BD_SAMP_MEM_DMA_P pointer to advance by 1. If the CPU is not interested in
        the time increment or force voltage setting, then the IONLY bit in the BD_SAMP_MEM_DMA_RDSIZE register should be set to 1.  Under this
        condition, BD_SAMP_MEM_DMA_P will skip the second 32-bit word of each  measurement during a DMA read, returning only the first 32-bit word with
        the current measurement, and increment the BD_SAMP_MEM_DMA_P pointer by 2.
        BDMS current history measurements are taken at 20usec intervals during BDMS command sequence execution.  The first measurement is stored at

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
        31:00 | DATA  | Each current measurement is stored in sample memory as        
              |       | two, 32-bit words, as described above.  The current field LSB 
              |       | is 98.9nA. The force voltage field LSB is 3.13mV.  The time   
              |       | increment field LSB is 20usec.                                
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_SAMP_MEM_DMA_CHANS']='''

    0x03A0:    BD_SAMP_MEM_DMA_CHANS - Sample memory DMA pin participation

        Per-pin channel participation mask for CPU read operations using the BD_SAMP_MEM_DMA/BD_SAMP_MEM_DMA_P hydrant.  See the BD_SAMP_MEM_DMA_P
        register description for more details on how this register is used.

        ------+-----------+-----------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           01 | ENABLE_WE |                                                                                                           
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           00 | ENABLE    | Enables read back for the associated channel when usingthe BD_SAMP_MEM_DMA/BD_SAMP_MEM_DMA_P              
              |           | hydrant. Using this mask, specific channels can be skipped when reading back data using a single DMA read 
              |           | operation.                                                                                                
        ------+-----------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_SAMP_MEM_DMA_P']='''

    0x0398:    BD_SAMP_MEM_DMA_P - Pointer for sample memory DMA hydrant

        BD_SAMP_MEM_DMA_P is the pointer for the BD_SAMP_MEM_DMA hydrant for internal firmware BDMS current sample memory.  When a CPU read of the
        BD_SAMP_MEM_DMA hydrant occurs, this address pointer will advance to the next address to be read from current sample memory.
        Associated with the BD_SAMP_MEM_DMA/BD_SAMP_MEM_DMA_P hydrant are three other registers, BD_SAMP_MEM_DMA_CHANS, BD_SAMP_MEM_DMA_STADR, and
        BD_SAMP_MEM_DMA_RDSIZE.  The BD_SAMP_MEM_DMA_CHANS specifies the channels that are to be read back by the CPU.  BD_SAMP_MEM_DMA_STADR specifies
        the starting address for reads within each of those channels.  The BD_SAMP_MEM_DMA_RDSIZE register specifies the number of measurement items
        that are to be read back for each channel.  When a DMA operation is initiated, CPU readback will start at the first channel specified in
        BD_SAMP_MEM_DMA_CHANS.  Readback will start at the address within that channel specified by BD_SAMP_MEM_DMA_STADR.  When the number of
        measurement items (32-bit data items) specified by BD_SAMP_MEM_DMA_RDSIZE have been read back from that channel, the DMA read operation shall
        advance to the next channel specified in BD_SAMP_MEM_DMA_CHANS and repeat the process.  This will continues for all channels specified in
        BD_SAMP_MEM_DMA_CHANS. When the last channel is read, if the DMA continues, it will loop back to the first channel and start again.
        If a DMA read operation stops, then the next DMA operation will start the above process all over again starting at the first channel specified
        in the BD_SAMP_MEM_DMA_CHANS register.

        ------+-------+----------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                        
        ------+-------+----------------------------------------------------------------------------------------------------
        14:00 | ADR   | Address within a channel of the next read or DMA read operation using the BD_SAMP_MEM_DMA hydrant. 
        ------+-------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_SAMP_MEM_DMA_RDSIZE']='''

    0x039C:    BD_SAMP_MEM_DMA_RDSIZE - Sample memory DMA read size

        Specifies the number of measurement items to be read back from each participating channel for CPU DMA reads of the BD_SAMP_MEM_DMA hydrant.  A
        measurement item comprises two 32-bits words when IONLY is low and comprises a single 32-bit word when IONLY is high.  For example, If IONLY is
        low and the VAL field is set to 6, then 6 measurement items, each comprising two 32-bit CPU read words, will be read back for each channel.  See
        the BD_SAMP_MEM_DMA_P register for more details on how this register is used.

        ------+----------+------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                
        ------+----------+------------------------------------------------------------------------------------------------------------
           12 | IONLY_WE |                                                                                                            
        ------+----------+------------------------------------------------------------------------------------------------------------
           11 | IONLY    | If set to a logic 1, return only the 32-bit representing the current measurement during DMA read           
              |          | back and skip the second 32-bit word containing the time increment and force voltage setting.  If a logic  
              |          | 0, return both 32-bit words associated with each measurement.                                              
        ------+----------+------------------------------------------------------------------------------------------------------------
           10 | VAL_WE   |                                                                                                            
        ------+----------+------------------------------------------------------------------------------------------------------------
        09:00 | VAL      | Number of measurement data items (pairs of 32-bit words if IONLY is low or a single 32-bit word if         
              |          | IONLY is high) to be read for each channel from current sample memory. A value of 0 means that the maximum 
              |          | number of current measurement data items (1024 measurement items) will be read back for each channel.  For 
              |          | example, if VAL is 6 and IONLY is low then 12 CPU reads are required to read back the specified 6          
              |          | measurement items for each participating channel.                                                          
        ------+----------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['BD_SAMP_MEM_DMA_STADR']='''

    0x03A4:    BD_SAMP_MEM_DMA_STADR - Sample memory DMA start address

        Start address within each channel for DMA read operations using the BD_SAMP_MEM_DMA hydrant.  See the BD_SAMP_MEM_DMA_P register description for
        more details on how this register is used.

        ------+--------+-------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------------------
           11 | VAL_WE |                                                                                                             
        ------+--------+-------------------------------------------------------------------------------------------------------------
        10:00 | VAL    | Start address within each channel for DMA read operations using the BD_SAMP_MEM_DMA hydrant.  Note          
              |        | that this is the 32-bit CPU start address. Bit 0 is read-only so that the start address is always on a      
              |        | modul-2 address which is a measurement start boundary (each measurement comprises two 32-bit addresses with 
              |        | the first item starting on a modulo-2 boundary.                                                             
        ------+--------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BD_SAMP_MEM_P']='''

    0x0390:    BD_SAMP_MEM_P - Pointer for sample memory hydrant

        This is the address pointer for the BD_SAMP_MEM_P per-pin current history memory hydrant.

        ------+-------+------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                
        ------+-------+------------------------------------------------------------------------------------------------------------
        10:00 | ADR   | 11-bit address pointer for the the per-in current sample memory hydrant BD_SAMP_MEM. Each read of the      
              |       | BD_SAMP_MEM hydrant will cause this address pointer to increment by 1.  When it reaches its maximum value, 
              |       | it will roll over to 0.                                                                                    
        ------+-------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['BD_SAMP_SIZE']='''

    0x0324:    BD_SAMP_SIZE - Single-shot current measure sample size

        BDMS sample size for single-shot current measurement.

        ------+--------+------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                          
        ------+--------+------------------------------------------------------------------------------------------------------
           11 | VAL_WE |                                                                                                      
        ------+--------+------------------------------------------------------------------------------------------------------
        09:00 | VAL    | The number of samples to take during the next single-shot current measurement. A value of 0 for this 
              |        | field means the maximum number of samples, 1024, will be accumulated.                                
        ------+--------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_BD_ADC_SAMP']='''

    0x03A8:    DBG_BD_ADC_SAMP - Per-pin ADC sample

        BDMS ADC latest sample register.

        ------+---------+-----------------------------------------------------------------------------------
          Bit | Name    | Description                                                                       
        ------+---------+-----------------------------------------------------------------------------------
           31 | UNF_OVF | Set to a logic 1 if VAL field calibration resulted in saturation due to           
              |         | underflow or overflow. Cleared to a logic zero if calibration did not result in   
              |         | saturation or if calibration was disabled.                                        
        ------+---------+-----------------------------------------------------------------------------------
           30 | CAL_EN  | Set to a logic 1 is VAL was calibrated.  Cleared to a logic 0 if VAL was          
              |         | not calibrated.                                                                   
        ------+---------+-----------------------------------------------------------------------------------
        17:00 | VAL     | Latest calibrated (if enabled through the BD_CSR register ICAL_DIS bit)           
              |         | sample taken by the BDMS ADC in two's complement format.  The ADC takes samples   
              |         | every 20usec so any read of this register is guaranteed to return the ADC current 
              |         | measurement within the prior 20usec.  Value is calibrated if the BD_CSR register  
              |         | ICAL_DIS bit is a logic 0.  Value is not calibrated if the BD_CSR register        
              |         | ICAL_DIS bit is a logic 1. Debug only.  Not for software use.                     
        ------+---------+----------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_BD_IUNCAL']='''

    0x033C:    DBG_BD_IUNCAL - Uncalibrated current sample

        Per-pin BDMS uncalibrated current measurement sample register.

        ------+-------+------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                        
        ------+-------+------------------------------------------------------------------------------------
        17:00 | VAL   | This register always contains the uncalibrated version (the raw ADC sample         
              |       | data read from the ADC) of the last BDMS current measurement stored in BDMS either 
              |       | sample memory or current history memory, whichever is the most recent.  This value 
              |       | is formatted as an 18-bit two's complement value.                                  
        ------+-------+------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_BD_SHARED_BUS']='''

    0x03B0:    DBG_BD_SHARED_BUS - Debug monitor and control for shared bus

        This register supports monitoring and control of the wired-OR START_REQUEST and ABORT_REQUEST busses shared between the FPGAs on the four
        ChezPin instrument segments.

        ------+--------------+--------------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                                  
        ------+--------------+--------------------------------------------------------------------------------------------------------------
           05 | ABORT_IN     | The current state of the ABORT_REQUEST bus on the ChezPin instrument.                                        
        ------+--------------+--------------------------------------------------------------------------------------------------------------
           04 | ABORT_OUT_WE |                                                                                                              
        ------+--------------+--------------------------------------------------------------------------------------------------------------
           03 | ABORT_OUT    | The drive state of the ABORT_REQUEST bus driver. The value of this bit is logically OR'd with any            
              |              | ABORT_REQUEST bus trigger pulse issued as a result of a backplane event or software trigger (BD_CSR register 
              |              | SWTRIG bit) on the FPGA segment.                                                                             
              |              | 0 : Driver is OFF                                                                                            
              |              | 1 : Driver is driving a logic 1                                                                              
        ------+--------------+--------------------------------------------------------------------------------------------------------------
           02 | START_IN     | The current state of the START_REQUEST bus on the ChezPin instrument.                                        
        ------+--------------+--------------------------------------------------------------------------------------------------------------
           01 | START_OUT_WE |                                                                                                              
        ------+--------------+--------------------------------------------------------------------------------------------------------------
           00 | START_OUT    | The drive state of the START_REQUEST bus driver. The value of this bit is logically OR'd with any            
              |              | START_REQUEST bus trigger pulse issued as a result of a backplane event or software trigger (BD_CSR register 
              |              | SWTRIG bit) on the FPGA segment.                                                                             
              |              | 0 : Driver is OFF                                                                                            
              |              | 1 : Driver is driving a logic 1                                                                              
        ------+--------------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CALSW_STATE']='''

    0x0514:    DBG_CALSW_STATE - Calibration/DCV switch direct access register

        Calibration switch state register.  Each bit in this register controls the state of a direct digital output from the firmware that controls a
        calibration/DCV switch on the instrument.  For all registers, a value of 1 closes the switch and a value of 0 opens the switch.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE

        ------+--------------------------+-------------------------------------------------------------------------------------------------------
          Bit | Name                     | Description                                                                                           
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           25 | LOADBOARD_CLK_PWR_ENA_WE |                                                                                                       
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           24 | LOADBOARD_CLK_PWR_ENA    | Loadboard clock and power enable bit.                                                                 
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           23 | TREF_CONNECT_WE          |                                                                                                       
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           22 | TREF_CONNECT             | Connect the WFMS time reference, Tref, signal from the backplane to the Chez FPGA.                    
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           21 | CLAMP_6_8V_WE            |                                                                                                       
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           20 | CLAMP_6_8V               | 6.8V clamp enable. Writing a logic 1 to this bit enables the 6.8V clamp.  This bit is                 
              |                          | exactly the same as the CLAMP_6_8V bit in the SW_CLAMP_CTRL register.  The CLAMP_6_8V bit in          
              |                          | DBG_CALSW_STATE register and the CLAMP_6_8V bit in the SW_CLAMP_CTRL register always contain the same 
              |                          | value.                                                                                                
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           19 | MI_ENA_WE                |                                                                                                       
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           18 | MI_ENA                   | Enable BDMS ADC-related power.                                                                        
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           17 | FV_ENA_WE                |                                                                                                       
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           16 | FV_ENA                   | Enable BDMS DAC-related power.                                                                        
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           15 | SEG_CAL_WE               |                                                                                                       
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           14 | SEG_CAL                  | Direct digital control of the cz2sw_seg_cal switch.                                                   
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           13 | CAL_100UA_LOAD_WE        |                                                                                                       
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           12 | CAL_100UA_LOAD           | Direct digital control of the cz2sw_cal_100ua_load switch.                                            
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           11 | DAC_DIAG_MON_WE          |                                                                                                       
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           10 | DAC_DIAG_MON             | Direct digital control of the cz2sw_dac_diag_mon switch.                                              
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           09 | CAL_HS_WE                |                                                                                                       
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           08 | CAL_HS                   | Direct digital control of the cz2sw_cal_hs switch.                                                    
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           07 | CAL_HF_WE                |                                                                                                       
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           06 | CAL_HF                   | Direct digital control of the cz2sw_cal_hf switch.                                                    
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           05 | CAL_ATTEN_ENA_WE         |                                                                                                       
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           04 | CAL_ATTEN_ENA            | Direct digital control of the cz2sw_cal_atten_ena switch.                                             
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           03 | CAL_ATTEN_HS_WE          |                                                                                                       
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           02 | CAL_ATTEN_HS             | Direct digital control of the cz2sw_cal_atten_hs switch.                                              
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           01 | ATTEN_HF_WE              |                                                                                                       
        ------+--------------------------+-------------------------------------------------------------------------------------------------------
           00 | ATTEN_HF                 | Direct digital control of the cz2sw_atten_hf switch.                                                  
        ------+--------------------------+------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CHSW_STATE']='''

    0x0510:    DBG_CHSW_STATE - Channel switch direct access register

        Per-resource channel switch state register.  Writing a bit in this register immediately results in initiation of a change in state of the target
        switch device on the Chez Pin instrument.  Note that three of the bits in this register, 180R_DIFF, 60R_DIFF, and 100C_DIFF, are shared between
        adjacent channels, as described in the bit descriptions.
        In addition to CPU writes to this register, channel switch states can also be modified by internal firmware operations.  For example writing a
        one or zero to the BD_PINS register ENABLE bit for a resource will close or open, respectively, the associated BDMS DUT pin switch and the BDMS
        sequencer can open a BDMS DUT pin switch for a participating channel whenever an over currect condition for that channel is detected.  The
        DBG_CHSW_STATE register will always accurately reflect the actual switch status regardless if the switch status changes due to a CPU write
        operation or an internal firmware operation.  As an example, a CPU write of  a logic one to the DBG_CHSW_STATE register BDMS bit for resource 0
        will cause the BDMS DUT pin switch associated with that resource to close (assuming it wasn't already closed).  A read of the DBG_CHSW_STATE
        register for resource 0 will return a logic 1 for the BDMS bit.  If then a CPU write of a logic 0 is made to the BD_PINS register ENABLE bit for
        resource 0, then the BDMS BUT pin switch will open.  A CPU read of the DBG_CHSW_STATE register for resource 0 will then return a logic 0 for the
        BDMS bit.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE

        ------+-----------------+--------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                            
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           31 | LDR_WE          |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           30 | LDR             | Direct digital control of the cz2sw_ldr switch.                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           29 | DIG_WE          |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           28 | DIG             | Direct digital control of the cz2sw_dig switch.                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           27 | VI_WE           |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           26 | VI              | Direct digital control of the cz2sw_vi switch.                                                         
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           25 | K_AC_WE         |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           24 | K_AC            | Direct digital control of the cz2sw_k_ac switch.                                                       
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           23 | K_DC_WE         |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           22 | K_DC            | Direct digital control of the cz2sw_k_dc switch.                                                       
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           21 | WFMS_WE         |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           20 | WFMS            | Direct digital control of the cz2sw_wfms switch.                                                       
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           19 | HV_TERM_WE      |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           18 | HV_TERM         | Direct digital control of the cz2sw_hv_term switch.                                                    
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           17 | HV_TERM_500_WE  |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           16 | HV_TERM_500     | Direct digital control of the cz2sw_hv_term_500 switch.                                                
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           15 | HV_TERM_10NF_WE |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           14 | HV_TERM_10NF    | Direct digital control of the cz2sw_hv_term_10nf switch.                                               
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           13 | BDMS_LV_WE      |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           12 | BDMS_LV         | Direct digital control of the cz2sw_bdms_lv  switch.                                                   
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           11 | BDMS_WE         |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           10 | BDMS            | Direct digital control of the cz2sw_bdms (BDMS HV) switch.                                             
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           09 | TRANSIENT_WE    |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           08 | TRANSIENT       | Direct digital control of the cz2sw_transient switch.                                                  
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           07 | CAL_WE          |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           06 | CAL             | Direct digital control of the cz2sw_cal switch.                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           05 | 180R_DIFF_WE    |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           04 | 180R_DIFF       | Direct digital control of the cz2sw_180r_diff switch.  Note that this switch on the                    
              |                 | instrument is shared across two adjacent channels; a write to this bit for an odd numbered channel is  
              |                 | the same as writing to the bit for the adjacent even numbered channel.  For example, a write to this   
              |                 | bit for channel 1 (resource 0) is the same as a write to the bit for channel 2 (resource 1), and vice  
              |                 | versa.                                                                                                 
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           03 | 60R_DIFF_WE     |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           02 | 60R_DIFF        | Direct digital control of the cz2sw_60r_diff switch. Note that this switch on the instrument           
              |                 | is shared across two adjacent channels; a write to this bit for an odd numbered channel is the same as 
              |                 | writing to the bit for the adjacent even numbered channel.  For example, a write to this bit for       
              |                 | channel 1 (resource 0) is the same as a write to the bit for channel 2 (resource 1), and vice versa.   
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           01 | 100C_DIFF_WE    |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           00 | 100C_DIFF       | Direct digital control of the cz2sw_100c_diff switch. Note that this switch on the                     
              |                 | instrument is shared across two adjacent channels; a write to this bit for an odd numbered channel is  
              |                 | the same as writing to the bit for the adjacent even numbered channel.  For example, a write to this   
              |                 | bit for channel 1 (resource 0) is the same as a write to the bit for channel 2 (resource 1), and vice  
              |                 | versa.                                                                                                 
        ------+-----------------+-------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_DACRDAT']='''

    0x0108:    DBG_DACRDAT - Shared quad-DAC device SPI read register. Debug only.

        Texas Instruments DAC8734 quad-DAC device device SPI read data register. Following a read SPI transaction, the next SPI transaction will read
        the previously addressed register and the corresponding read data is returned in this DBG_DACRDAT register.  The data format is the same as for
        the DBG_DACSPI register.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.

        ------+-------+------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                    
        ------+-------+------------------------------------------------------------------------------------------------
        23:00 | VAL   | This is the last 24-bit data read back from the DAC8734 quad-DAC device.  DEBUG ONLY - NOT FOR 
              |       | SOFTWARE USE.                                                                                  
        ------+-------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_DACSPI']='''

    0x0104:    DBG_DACSPI - Shared quad-DAC device SPI write register. Debug only.

        This register mirrors the Input Shift Register format inside the Texas Instruments DAC8734 device.  This is a quad-DAC device with a single,
        shared SPI interface. Refer to the DAC8734 device datasheet for details on the device Input Shift Register.  Also refer to the DAC Control
        section in the main text of this document.  A write to this register will cause bits 23 to 0 to be written to the shift register in the DAC
        device.  The BUSY bit is asserted when this register is written and deasserted when the associated SPI transaction with the DAC device is
        complete.  A read of this register will return the FPGA shadow register contents, NOT the contents of the Input Shift Register in the DAC
        device.  Following a write to this register with the RWN bit set to 1, the following SPI transaction will complete the read operation and the
        DBG_DACRDAT register will contain the results of the read operation.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.

        ------+-------+---------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                       
        ------+-------+---------------------------------------------------------------------------------------------------
           24 | BUSY  | This bit is set when the register is written and cleared when the associated SPI transaction with 
              |       | the DAC device is complete.                                                                       
        ------+-------+---------------------------------------------------------------------------------------------------
           23 | RWN   | Specifies whether this is a read or a write operation to the DAC. 0 - Write.  1: Read.            
        ------+-------+---------------------------------------------------------------------------------------------------
        22:20 | ZEROS | These three bits are always 0.                                                                    
        ------+-------+---------------------------------------------------------------------------------------------------
           19 | A3    | A3, A2, A1, and A0 together form a four bit address for the target device register                
        ------+-------+---------------------------------------------------------------------------------------------------
           18 | A2    | A3, A2, A1, and A0 together form a four bit address for the target device register                
        ------+-------+---------------------------------------------------------------------------------------------------
           17 | A1    | A3, A2, A1, and A0 together form a four bit address for the target device register                
        ------+-------+---------------------------------------------------------------------------------------------------
           16 | A0    | A3, A2, A1, and A0 together form a four bit address for the target device register                
        ------+-------+---------------------------------------------------------------------------------------------------
        15:00 | DATA  | For write operations, this 16-bit data field will be written to the target DAC and register       
              |       | identified by {A3,A2,A1,A0}. For read operations, this 16-bit field is "don't care".              
        ------+-------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_LDR_CURRENT_DRIVE_LVL']='''

    0x0618:    DBG_LDR_CURRENT_DRIVE_LVL - Current state of input from DPIN

        The contents of this register report the current state of the 16 inputs from the digital pin instrument.
        IMPORTANT NOTE: FOR DEBUG ONLY. NOT FOR SOFTWARE USE.

        ------+-------+--------------------------------------------------------------------
          Bit | Name  | Description                                                        
        ------+-------+--------------------------------------------------------------------
           15 | CH16  | Current state of channel 16 input from the digital pin instrument. 
        ------+-------+--------------------------------------------------------------------
           14 | CH15  | Current state of channel 15 input from the digital pin instrument. 
        ------+-------+--------------------------------------------------------------------
           13 | CH14  | Current state of channel 14 input from the digital pin instrument. 
        ------+-------+--------------------------------------------------------------------
           12 | CH13  | Current state of channel 13 input from the digital pin instrument. 
        ------+-------+--------------------------------------------------------------------
           11 | CH12  | Current state of channel 12 input from the digital pin instrument. 
        ------+-------+--------------------------------------------------------------------
           10 | CH11  | Current state of channel 11 input from the digital pin instrument. 
        ------+-------+--------------------------------------------------------------------
           09 | CH10  | Current state of channel 10 input from the digital pin instrument. 
        ------+-------+--------------------------------------------------------------------
           08 | CH9   | Current state of channel 9 input from the digital pin instrument.  
        ------+-------+--------------------------------------------------------------------
           07 | CH8   | Current state of channel 8 input from the digital pin instrument.  
        ------+-------+--------------------------------------------------------------------
           06 | CH7   | Current state of channel 7 input from the digital pin instrument.  
        ------+-------+--------------------------------------------------------------------
           05 | CH6   | Current state of channel 6 input from the digital pin instrument.  
        ------+-------+--------------------------------------------------------------------
           04 | CH5   | Current state of channel 5 input from the digital pin instrument.  
        ------+-------+--------------------------------------------------------------------
           03 | CH4   | Current state of channel 4 input from the digital pin instrument.  
        ------+-------+--------------------------------------------------------------------
           02 | CH3   | Current state of channel 3 input from the digital pin instrument.  
        ------+-------+--------------------------------------------------------------------
           01 | CH2   | Current state of channel 2 input from the digital pin instrument.  
        ------+-------+--------------------------------------------------------------------
           00 | CH1   | Current state of channel 1 input from the digital pin instrument.  
        ------+-------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_LDR_CURRENT_RX_LVL']='''

    0x0634:    DBG_LDR_CURRENT_RX_LVL - Per-pin, current output to DPIN

        The contents of this register report the current state of the 16 outputs to the digital pin instrument.
        IMPORTANT NOTE: FOR DEBUG ONLY. NOT FOR SOFTWARE USE.

        ------+----------+---------------------------------------------------------------------
          Bit | Name     | Description                                                         
        ------+----------+---------------------------------------------------------------------
           31 | CH16_TRI | Current state of channel 16 tristate to the digital pin instrument. 
        ------+----------+---------------------------------------------------------------------
           30 | CH15_TRI | Current state of channel 15 tristate to the digital pin instrument. 
        ------+----------+---------------------------------------------------------------------
           29 | CH14_TRI | Current state of channel 14 tristate to the digital pin instrument. 
        ------+----------+---------------------------------------------------------------------
           28 | CH13_TRI | Current state of channel 13 tristate to the digital pin instrument. 
        ------+----------+---------------------------------------------------------------------
           27 | CH12_TRI | Current state of channel 12 tristate to the digital pin instrument. 
        ------+----------+---------------------------------------------------------------------
           26 | CH11_TRI | Current state of channel 11 tristate to the digital pin instrument. 
        ------+----------+---------------------------------------------------------------------
           25 | CH10_TRI | Current state of channel 10 tristate to the digital pin instrument. 
        ------+----------+---------------------------------------------------------------------
           24 | CH9_TRI  | Current state of channel 9 tristate to the digital pin instrument.  
        ------+----------+---------------------------------------------------------------------
           23 | CH8_TRI  | Current state of channel 8 tristate to the digital pin instrument.  
        ------+----------+---------------------------------------------------------------------
           22 | CH7_TRI  | Current state of channel 7 tristate to the digital pin instrument.  
        ------+----------+---------------------------------------------------------------------
           21 | CH6_TRI  | Current state of channel 6 tristate to the digital pin instrument.  
        ------+----------+---------------------------------------------------------------------
           20 | CH5_TRI  | Current state of channel 5 tristate to the digital pin instrument.  
        ------+----------+---------------------------------------------------------------------
           19 | CH4_TRI  | Current state of channel 4 tristate to the digital pin instrument.  
        ------+----------+---------------------------------------------------------------------
           18 | CH3_TRI  | Current state of channel 3 tristate to the digital pin instrument.  
        ------+----------+---------------------------------------------------------------------
           17 | CH2_TRI  | Current state of channel 2 tristate to the digital pin instrument.  
        ------+----------+---------------------------------------------------------------------
           16 | CH1_TRI  | Current state of channel 1 tristate to the digital pin instrument.  
        ------+----------+---------------------------------------------------------------------
           15 | CH16     | Current state of channel 16 output to the digital pin instrument.   
        ------+----------+---------------------------------------------------------------------
           14 | CH15     | Current state of channel 15 output to the digital pin instrument.   
        ------+----------+---------------------------------------------------------------------
           13 | CH14     | Current state of channel 14 output to the digital pin instrument.   
        ------+----------+---------------------------------------------------------------------
           12 | CH13     | Current state of channel 13 output to the digital pin instrument.   
        ------+----------+---------------------------------------------------------------------
           11 | CH12     | Current state of channel 12 output to the digital pin instrument.   
        ------+----------+---------------------------------------------------------------------
           10 | CH11     | Current state of channel 11 output to the digital pin instrument.   
        ------+----------+---------------------------------------------------------------------
           09 | CH10     | Current state of channel 10 output to the digital pin instrument.   
        ------+----------+---------------------------------------------------------------------
           08 | CH9      | Current state of channel 9 output to the digital pin instrument.    
        ------+----------+---------------------------------------------------------------------
           07 | CH8      | Current state of channel 8 output to the digital pin instrument.    
        ------+----------+---------------------------------------------------------------------
           06 | CH7      | Current state of channel 7 output to the digital pin instrument.    
        ------+----------+---------------------------------------------------------------------
           05 | CH6      | Current state of channel 6 output to the digital pin instrument.    
        ------+----------+---------------------------------------------------------------------
           04 | CH5      | Current state of channel 5 output to the digital pin instrument.    
        ------+----------+---------------------------------------------------------------------
           03 | CH4      | Current state of channel 4 output to the digital pin instrument.    
        ------+----------+---------------------------------------------------------------------
           02 | CH3      | Current state of channel 3 output to the digital pin instrument.    
        ------+----------+---------------------------------------------------------------------
           01 | CH2      | Current state of channel 2 output to the digital pin instrument.    
        ------+----------+---------------------------------------------------------------------
           00 | CH1      | Current state of channel 1 output to the digital pin instrument.    
        ------+----------+--------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_LDR_DAC_HI_COR']='''

    0x0640:    DBG_LDR_DAC_HI_COR - Per-pin, cal'd DAC drive high level

        Resource-based, per-pin register. This register contains the calibration-corrected version of the value written to the LDR_DAC_DRIVE_HI
        register, regardless of whether or not calibration correction is enabled for the DAC.

        ------+---------+--------------------------------------------------------------------------------
          Bit | Name    | Description                                                                    
        ------+---------+--------------------------------------------------------------------------------
           31 | UNF_OVF | This bit is set when calibration correction of the DBG_LDR_DAC_HI_COR          
              |         | value resulted in an overlflow or underflow of the 16-bit two's complement DAC 
              |         | value.  If overflow occurs, the DBG_LDR_DAC_HI_COR register VAL field will     
              |         | saturate at the maximum positive value. If underflow occurs, the               
              |         | DBG_LDR_DAC_HI_COR register VAL field will saturate at 0.                      
        ------+---------+--------------------------------------------------------------------------------
        15:00 | VAL     | 16-bit, straight binary calibration-corrected version of the DAC setting       
              |         | written to the LDR_DAC_DRIVE_LVL_HI register.                                  
        ------+---------+-------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_LDR_DAC_HI_MIRROR']='''

    0x0648:    DBG_LDR_DAC_HI_MIRROR - Per-pin, last value written to DAC HI

        Resource-based, per-pin register. This register contains the last DAC drive-high level written to the corresponding DAC register.

        ------+-------+-------------------------------------------------------------------------------
          Bit | Name  | Description                                                                   
        ------+-------+-------------------------------------------------------------------------------
        15:00 | VAL   | 16-bit, straight binary value written to the DAC device as the result of a    
              |       | write to the corresponding LD_DAC_DRIVE_LVL_HI register.  This value may be   
              |       | calibrated or uncalibrated depending on whether the LDR_CSR register DCAL_DIS 
              |       | bit was asserted or not when the write took place.                            
        ------+-------+------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_LDR_DAC_LO_COR']='''

    0x0644:    DBG_LDR_DAC_LO_COR - Per-pin, cal'd DAC drive low level

        Resource-based, per-pin register. This register contains the calibration-corrected version of the value written to the LDR_DAC_DRIVE_LO
        register, regardless of whether or not calibration correction is enabled for the DAC.

        ------+---------+--------------------------------------------------------------------------------
          Bit | Name    | Description                                                                    
        ------+---------+--------------------------------------------------------------------------------
           31 | UNF_OVF | This bit is set when calibration correction of the DBG_LDR_DAC_LO_COR          
              |         | value resulted in an overlflow or underflow of the 16-bit two's complement DAC 
              |         | value.  If overflow occurs, the DBG_LDR_DAC_LO_COR register VAL field will     
              |         | saturate at the maximum positive value. If underflow occurs, the               
              |         | DBG_LDR_DAC_LO_COR register VAL field will saturate at 0.                      
        ------+---------+--------------------------------------------------------------------------------
        15:00 | VAL     | Straight-binary, calibration-corrected version of the DAC setting written      
              |         | to the LDR_DAC_DRIVE_LVL_LO register.                                          
        ------+---------+-------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_LDR_DAC_LO_MIRROR']='''

    0x064C:    DBG_LDR_DAC_LO_MIRROR - Per-pin, last value written to DAC LO

        Resource-based, per-pin register. This register contains the last DAC drive-high level written to the corresponding DAC register.

        ------+-------+-------------------------------------------------------------------------------
          Bit | Name  | Description                                                                   
        ------+-------+-------------------------------------------------------------------------------
        15:00 | VAL   | 16-bit, straight binary value written to the DAC device as the result of a    
              |       | write to the corresponding LD_DAC_DRIVE_LVL_LO register.  This value may be   
              |       | calibrated or uncalibrated depending on whether the LDR_CSR register DCAL_DIS 
              |       | bit was asserted or not when the write took place.                            
        ------+-------+------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_LDR_DAC_RD']='''

    0x0620:    DBG_LDR_DAC_RD - LIN DAC read

        Single-resource register. A read of this register returns the data read back from the DAC device during the last SPI transaction using the
        DBG_LDR_DAC_WR register (i.e. the data returned from the DAC the last time the DBG_LDR_DAC_WR register was written.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.

        ------+-------+-----------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                         
        ------+-------+-----------------------------------------------------------------------------------------------------
        31:00 | VAL   | 32 bits read from the DAC device during the last SPI transaction using the DBG_LDR_DAC_WR register. 
              |       | See DBG_LDR_DAC_WR register for more details.                                                       
              |       | [31:24] 8 MSBs from last SPI transaction using the DBG_LDR_DAC_WR register.                         
              |       | [23:20] DAC Command field from last SPI transaction using DBG_LDR_DAC_WR, C[3:0]                    
              |       | [19:16] DAC Address field from last SPI transaction using DBG_LDR_DAC_WR, A[3:0]                    
              |       | [15:0] DAC Data field from last SPI transaction using DBG_LDR_DAC_WR                                
        ------+-------+----------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_LDR_DAC_WR']='''

    0x061C:    DBG_LDR_DAC_WR - LIN DAC write

        Single-resource register. This register mirrors the input register in the LIN DAC device (the Linear Technology LTC2668).  The LIN DAC device is
        a 16-channel DAC with a single SPI interface.  A write to this register will initiate programming of the LIN DAC device.  The LDR_CSR register
        DBUSY bit is asserted when this register is written and deasserted when the corresponding SPI transation is complete.
        A write to this register results in a 32-bit SPI transaction with the DAC device.  A 32-bit transaction is used rather than the 24-bit
        transactions when using the LDR_DAC_REF regsiter in order to capture the 32-bit data SDO output from the DAC in the DBG_LDR_DAC_RD register at
        the same time the DAC is written.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.

        ------+-------+-----------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                               
        ------+-------+-----------------------------------------------------------------------------------------------------------
        31:00 | VAL   | 32-bit data to transfer to LIN DAC.  Writing this register will initiate a 32-bit SPI transaction with    
              |       | the LIN DAC.  When this register is written, the LDR_CSR register DBUSY bit is immediately asserted high. 
              |       | When the SPI transaction is complete the DBUSY bit is deasserted low.  While the SPI transaction is in    
              |       | progress, back pressure on LIN Drive/Receive address page accesses will stall any reads or writes to the  
              |       | page until the SPI transaction is complete.                                                               
              |       | Note that the SPI transaction will result in the data from the previous SPI transaction being loaded from 
              |       | the DAC device to the DBG_LDR_DAC_RD register.                                                            
              |       | [31:24] Don't Care Bits                                                                                   
              |       | [23:20] DAC Command Field, C[3:0]                                                                         
              |       | [19:16] DAC Address Field, A[3:0]                                                                         
              |       | [15:0] DAC Data Field                                                                                     
        ------+-------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_LDR_RX_HI_THRESHOLD']='''

    0x062C:    DBG_LDR_RX_HI_THRESHOLD - Per-pin, receive-path logic 1 level

        This is a resource-based, per-pin register.  Reports the logic 1 threshold for receive data when transitioning from a logic 0 to a logic 1.
        IMPORTANT NOTE: FOR DEBUG ONLY. NOT FOR SOFTWARE USE.

        ------+-------+----------------------------------------------------------
          Bit | Name  | Description                                              
        ------+-------+----------------------------------------------------------
        13:00 | VAL   | 14-bit receive voltage level threshold for a logic 1,    
              |       | when transitioning from a logic 0 to a logic 1.          
              |       | The contents of this register is the result of applying  
              |       | the hysteresis register value, LDR_RX_VHYS to the center 
              |       | level register, LDR_RX_VBUS_CENTER:                      
              |       | Logic 0 threshold = VBUS_CENTER + VHYS/2                 
              |       | This value of this register represents voltages in the   
              |       | range 0 - 28V                                            
              |       | The value in this register will saturate at 0x3ff if the 
              |       | result of the calculation is greater than 0x3ff.         
        ------+-------+---------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_LDR_RX_LO_THRESHOLD']='''

    0x0630:    DBG_LDR_RX_LO_THRESHOLD - Per-pin, receive-path logic 0 level

        This is a resource-based, per-pin register.  Reports the logic 0 threshold for receive data when transitioning from a logic 1 to a logic 0.
        IMPORTANT NOTE: FOR DEBUG ONLY. NOT FOR SOFTWARE USE.

        ------+-------+-----------------------------------------------------------
          Bit | Name  | Description                                               
        ------+-------+-----------------------------------------------------------
        13:00 | VAL   | 14-bit receive voltage level threshold for a logic 0,     
              |       | when transitioning from a logic 1 to a logic 0.           
              |       | The contents of this register is the result of applying   
              |       | the hysteresis register value, LDR_RX_VHYS to the center  
              |       | level register, LDR_RX_VBUS_CENTER:                       
              |       | Logic 0 threshold = VBUS_CENTER - VHYS/2                  
              |       | The value in this register represents voltages in the     
              |       | range 0 - 28V.                                            
              |       | Note that the value in this register will saturate at 0x0 
              |       | if the result of the threshold calculation is less than   
              |       | 0x0.                                                      
        ------+-------+----------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_LDR_SET_DRIVE_LVL']='''

    0x0650:    DBG_LDR_SET_DRIVE_LVL - Override input from DPIN

        This register can be used to override the LIN drive levels from the digital pin instrument.
        IMPORTANT NOTE: FOR DEBUG ONLY. NOT FOR SOFTWARE USE.

        ------+----------------+-----------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           17 | OVERRIDE_EN_WE |                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           16 | OVERRIDE_EN    | When set to a 1, the contents of this register, bits , will override the drive level                      
              |                | Control bits - 15:0                                                                                       
              |                | command inputs from the digital pin instrument to control the LIN line level dominant and recessive drive 
              |                | conditions. When cleared to a 0, the digital pin instrument LIN drive inputs will control the LIN         
              |                | line-level drive states at the DUT pins. Note that drive levels set using this register will only affect  
              |                | those resources currently configured in DRIVE PATTERN mode using the LDR_DRIVE_CSR register.              
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           15 | CH16           | Current state of channel 16 input from the digital pin instrument.                                        
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           14 | CH15           | Current state of channel 15 input from the digital pin instrument.                                        
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           13 | CH14           | Current state of channel 14 input from the digital pin instrument.                                        
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           12 | CH13           | Current state of channel 13 input from the digital pin instrument.                                        
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           11 | CH12           | Current state of channel 12 input from the digital pin instrument.                                        
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           10 | CH11           | Current state of channel 11 input from the digital pin instrument.                                        
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           08 | CH9            | Current state of channel 9 input from the digital pin instrument.                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           07 | CH8            | Current state of channel 8 input from the digital pin instrument.                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           06 | CH7            | Current state of channel 7 input from the digital pin instrument.                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           05 | CH6            | Current state of channel 6 input from the digital pin instrument.                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           04 | CH5            | Current state of channel 5 input from the digital pin instrument.                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           03 | CH4            | Current state of channel 4 input from the digital pin instrument.                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           02 | CH3            | Current state of channel 3 input from the digital pin instrument.                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           01 | CH2            | Current state of channel 2 input from the digital pin instrument.                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------
           00 | CH1            | Current state of channel 1 input from the digital pin instrument.                                         
        ------+----------------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_TD_DAC_COR']='''

    0x0420:    DBG_TD_DAC_COR - Per-pin, calibration corrected DAC value

        Per-pin WFMS calibrated DAC value register. Note that calibration uses the gain and offset values in the calibration registers
        (TD_VCAL_GAIN/OFFSET).

        ------+---------+-------------------------------------------------------------------------------
          Bit | Name    | Description                                                                   
        ------+---------+-------------------------------------------------------------------------------
           31 | UNF_OVF | Set to a 1 to indicate that positive or negative saturation occurred          
              |         | during calibration. Cleared to 0 if no saturation occurred.                   
        ------+---------+-------------------------------------------------------------------------------
        15:00 | VAL     | This field always contains the calibrated version of the value written to     
              |         | the TD_DAC_REF register, regardless of whether or not calibration is disabled 
              |         | using the TD_CSR register VCAL_DIS bit.                                       
        ------+---------+------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_TD_DAC_MIRROR']='''

    0x0424:    DBG_TD_DAC_MIRROR - Per-pin, last value written to the DAC

        Per-pin register.  Always contains the last value written to the DAC device.

        ------+-------+-------------------------------------------------------------------------------
          Bit | Name  | Description                                                                   
        ------+-------+-------------------------------------------------------------------------------
        15:00 | VAL   | This field always contains the last value written to the DAC device. Note     
              |       | that this value will be a calibrated version of the last value written to the 
              |       | TD_DAC_REF register if the TD_CSR register VCAL_DIS bit is a logic 0. If the  
              |       | TD_CSR register VCAL_DIS bit is a logic 1, then this field will contain the   
              |       | uncalibrated version of the last value written to the TD_DAC_REF register.    
        ------+-------+------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_TD_DAC_RD']='''

    0x0414:    DBG_TD_DAC_RD - Transient DAC read register

        Single-resource register. A read of this register returns the data read back from the DAC device during the last SPI transaction using the
        DBG_TD_DAC_WR register (i.e. the data returned from the DAC the last time the DBG_TD_DAC_WR register was written.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.

        ------+-------+----------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                        
        ------+-------+----------------------------------------------------------------------------------------------------
        31:00 | VAL   | 32 bits read from the DAC device during the last SPI transaction using the DBG_TD_DAC_WR register. 
              |       | See DBG_TD_DAC_WR register for more details.                                                       
              |       | [31:24] 8 MSBs from last SPI transaction using the DBG_TD_DAC_WR register.                         
              |       | [23:20] DAC Command field from last SPI transaction using DBG_TD_DAC_WR, C[3:0]                    
              |       | [19:16] DAC Address field from last SPI transaction using DBG_TD_DAC_WR, A[3:0]                    
              |       | [15:0] DAC Data field from last SPI transaction using DBG_TD_DAC_WR                                
        ------+-------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_TD_DAC_WR']='''

    0x0410:    DBG_TD_DAC_WR - Transient DAC write register

        Single-resource register. This register mirrors the input register in the target DAC device (the Linear Technology LTC2668).  The target DAC
        device is a 16-channel DAC with a single SPI interface.  A write to this register will initiate an update of the target DAC device.  The TD_CSR
        register DBUSY bit is asserted when this register is written and deasserted when the DAC settling time (TD_DAC_STIME) has elapsed.
        A write to this register results in a 32-bit SPI transaction with the DAC device.  This is in order to capture the 32-bit data SDO output from
        the DAC in the DBG_TD_DAC_RD register at the same time the DAC is written.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.

        ------+-------+-----------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                               
        ------+-------+-----------------------------------------------------------------------------------------------------------
        31:00 | VAL   | 32-bit data to transfer to transient DAC.  Writing this register will initiate a 32-bit SPI               
              |       | transaction with the transient DAC.  When written, the TD_CSR register DBUSY bit is immediately asserted  
              |       | high.  When the SPI transaction is complete, and the settling time specified in the TD_DAC_STIME register 
              |       | has elapsed, the DBUSY bit is deasserted low.  While the SPI transaction is in progress, back pressure on 
              |       | Transient Detect page accesses will stall any reads or writes to the page until the SPI transaction is    
              |       | complete.                                                                                                 
              |       | Note that the SPI transaction will result in the data from the previous SPI transaction being loaded from 
              |       | the DAC device to the DBG_TD_DAC_RD register.                                                             
              |       | [31:24] Don't Care Bits                                                                                   
              |       | [23:20] DAC Command Field, C[3:0]                                                                         
              |       | [19:16] DAC Address Field, A[3:0]                                                                         
              |       | [15:0] DAC Data Field                                                                                     
        ------+-------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_WF_ADC_CLK_PHASE']='''

    0x0268:    DBG_WF_ADC_CLK_PHASE - ADC sample clock phase increment


        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------
          Bit | Name               | Description                                                                                                             
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------
           10 | CLK_PHASE_RST_BUSY | Asserted at the end of an equivalent time sampling capture. Deasserted when the ADC sample clock                        
              |                    | generator phase has been reset to 0.                                                                                    
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------
        09:00 | VAL                | The number of ADC clock generator device increment pulses that have been issued since the last time the phase was reset 
              |                    | to zero.                                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_WF_SAMP_CAL']='''

    0x0260:    DBG_WF_SAMP_CAL - Per-pin, calibrated ADC sample

        Per-pin WFMS calibrated ADC sample register. Note that calibration uses the gain and offset values in the calibration registers
        (WF_ICAL_GAIN/OFFSET) and also applies an additional fixed offset of 14V.

        ------+-----------+----------------------------------------------------------------------------------
          Bit | Name      | Description                                                                      
        ------+-----------+----------------------------------------------------------------------------------
           31 | UNF_OVF   | Set to a 1 to indicate that positive or negative saturation occurred             
              |           | during calibration. Cleared to 0 if no saturation occurred.                      
        ------+-----------+----------------------------------------------------------------------------------
           30 | FREEZE_WE |                                                                                  
        ------+-----------+----------------------------------------------------------------------------------
           29 | FREEZE    | A write of a logic one to this bit will cause continuous update of the           
              |           | latest ADC sample storage in DBG_WF_SAMP_CAL and DBG_WF_SAMP_UNCAL to stop,      
              |           | i.e., the contents of DBG_WF_SAMP_CAL and DBG_WF_SAMP_UNCAL will freeze. A write 
              |           | of a zero will cause continuous update to resume.                                
        ------+-----------+----------------------------------------------------------------------------------
        14:00 | VAL       | If the FREEZE bit is a logic 0, this register is continuously updated with       
              |           | the latest calibrated version of the latestWFMS sample received from the ADC.    
              |           | This value will always be the calibrated version of the data stored in register  
              |           | DBG_WF_SAMP_UNCAL. The calibrated value has an offset of WF_VCAL_OFFSET_VAL+14V  
              |           | (see the WF_VCAL_OFFSET register for details) and a gain of WF_VCAL_GAIN_VAL,    
              |           | When the FREEZE bit is a logic one, continuous update will stop with the         
              |           | contents of DBG_WF_SAMP_CAL and DBG_WF_SAMP_UNCAL synchronized to correspond to  
              |           | the same ADC conversion cycle.                                                   
        ------+-----------+---------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_WF_SAMP_UNCAL']='''

    0x0264:    DBG_WF_SAMP_UNCAL - Per-pin, uncalibrated ADC sample

        Per-pin WFMS uncalibrated ADC sample register.
        Note that calibration applies an offset of 14V to the raw ADC data since a raw ADC value of 0 really means 14V.  This register, however, stores
        the raw ADC value and consequenctly will be -14V offset from the actual value being measured.  A value of 0 in the DBG_WF_SAMP_UNCAL register
        corresponds to an actual value of 14V.

        ------+-------+-----------------------------------------------------------------------------------
          Bit | Name  | Description                                                                       
        ------+-------+-----------------------------------------------------------------------------------
        13:00 | VAL   | If the DBG_WF_SAMP_CAL register FREEZE bit is a logic zero, this register is      
              |       | continually updated with the uncalibrated version of the latest WFMS sample       
              |       | received from the ADC.  At the same time, the calibrated version (including       
              |       | additional 14V offset) of the last WFMS sample is continually udpated in register 
              |       | DBG_WF_SAMP_CAL. If the FREEZE bit is a logic one, then continuous update of      
              |       | DBG_WF_SAMP_CAL and DBG_WF_SAMP_UNCAL will stop.  When this happens the contents  
              |       | of the DBG_WF_SAMP_CAL register will be the calibrated (including additional 14V  
              |       | offset) version of the data in the DBG_WF_SAMP_UNCAL register.                    
        ------+-------+----------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_WF_TREF_BANK_A']='''

    0x02B8:    DBG_WF_TREF_BANK_A - Time ref 14-sample group for ADC Bank A

        Current value of the Tref time reference signal associated with ADC Bank A.

        ------+-------+---------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                       
        ------+-------+---------------------------------------------------------------------------------------------------
        13:00 | VAL   | A group of 14 Tref samples at 1.429nsec resolution. The 14 samples are organized in chronological 
              |       | order with the LSB sample being the earliest.                                                     
        ------+-------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_WF_TREF_BANK_B']='''

    0x02BC:    DBG_WF_TREF_BANK_B - Time ref 14-sample group for ADC Bank B

        Current value of the Tref time reference signal associated with ADC Bank B.

        ------+-------+---------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                       
        ------+-------+---------------------------------------------------------------------------------------------------
        13:00 | VAL   | A group of 14 Tref samples at 1.429nsec resolution. The 14 samples are organized in chronological 
              |       | order with the LSB sample being the earliest.                                                     
        ------+-------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DMA_CPUL']='''

    0x0024:    DMA_CPUL - Current DMA Cpu address (lower).


        ------+-------+-------------------------------------------------------------------------
          Bit | Name  | Description                                                             
        ------+-------+-------------------------------------------------------------------------
        31:02 | ADR   | Current DMA CPU address pointer lower bits.                             
              |       | Control bits - 31:2                                                     
              |       | At start of DMA must be set to point to Descriptor table in CPU memory. 
              |       | During DMA is active position in memory.                                
              |       | At end of DMA points to byte following last byte written.               
        ------+-------+------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DMA_CPUU']='''

    0x0028:    DMA_CPUU - Current DMA Cpu address (upper)


        ------+-------+-------------------------------------------------------------------------
          Bit | Name  | Description                                                             
        ------+-------+-------------------------------------------------------------------------
        31:00 | ADR   | Current DMA CPU address pointer upper bits.                             
              |       | Control bits - 63:32                                                    
              |       | At start of DMA must be set to point to Descriptor table in CPU memory. 
              |       | During DMA is active position in memory.                                
              |       | At end of DMA points to byte following last byte written.               
        ------+-------+------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DMA_CSR']='''

    0x0020:    DMA_CSR - None


        ------+---------+-------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                     
        ------+---------+-------------------------------------------------------------------------------------------------
        30:22 | DT_P    | Current value of the Descriptor Table pointer.                                                  
        ------+---------+-------------------------------------------------------------------------------------------------
           21 | MRX_ERR | DMA operation terminated due to error detected by the mrx module. In CPIn this                  
              |         | indicates a bug in the FPGA code. In CPId this is asserted if a DMA sequence requires 64-bit    
              |         | addressing which is not supported for CPId.                                                     
        ------+---------+-------------------------------------------------------------------------------------------------
           20 | RDR_ERR | DMA operation terminated due to rdr_err asserted on read data or hardware sequence              
              |         | error in the DMA controller (latter is unlikely).                                               
        ------+---------+-------------------------------------------------------------------------------------------------
           19 | SPF_ERR | 1= segment packet formatter state machine detected error. Most likely tag error. DMA            
              |         | operation is terminated.                                                                        
        ------+---------+-------------------------------------------------------------------------------------------------
           18 | CPL_ERR | 1=completion state machine detected an error. Length field=0 or abort command code. DMA         
              |         | operation is terminated.                                                                        
        ------+---------+-------------------------------------------------------------------------------------------------
           17 | SEQ_ERR | 1=DMA detected sequence error. DMA operation is terminated                                      
        ------+---------+-------------------------------------------------------------------------------------------------
           16 | BSY     | 1= DMA Busy, Descriptor Position is valid.                                                      
        ------+---------+-------------------------------------------------------------------------------------------------
           13 | EN_WE   |                                                                                                 
        ------+---------+-------------------------------------------------------------------------------------------------
           12 | EN      | Set to 1 to enable DMA operation, Set to 0 to terminate DMA operation.  When DMA terminates     
              |         | with the TblEnd or due to a detected error, the hardware clears EN. Software clears EN when it  
              |         | wants to terminate DMA without waiting for the sequence to complete which is the expected usage 
              |         | when capturing the last N Mfifo samples.                                                        
        ------+---------+-------------------------------------------------------------------------------------------------
           09 | SZ_WE   |                                                                                                 
        ------+---------+-------------------------------------------------------------------------------------------------
        08:00 | SZ      | Number of 64-bit descriptors to download for DMA.                                               
        ------+---------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSQ_BASE']='''

    0x0038:    DSQ_BASE - None


        ------+---------+------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                    
        ------+---------+------------------------------------------------------------------------------------------------
           26 | BNK_WE  |                                                                                                
        ------+---------+------------------------------------------------------------------------------------------------
        25:23 | BNK     | Set this field to the segment number to insure data sequencers sharing SDRAM operate in        
              |         | different banks which may improve performance.                                                 
        ------+---------+------------------------------------------------------------------------------------------------
           22 | OFST_WE |                                                                                                
        ------+---------+------------------------------------------------------------------------------------------------
        21:01 | OFST    | Specifies the starting offset (in 64-bit instructions) for the first instruction in a          
              |         | relocatable block of Data Sequencer instructions.                                              
              |         | DSQ_CTL.OFST allows related routines to be grouped into a single block of code. The starting   
              |         | address of the routine to be executed is loaded into DSQ_CTL.OFST when enabling the sequencer. 
              |         | DSQ_BASE allows a block of data sequencer routines to be located at a different starting       
              |         | address in the SDRAM without adjusting the Cjump Inst Branch Address offset.                   
              |         | The instruction offset, DSQ_CTL.OFST, for the Data Sequencer is formed by Oring DSQ_BASE with  
              |         | DSQ_CTL.OFST. The result is then left shifted 3 bits to form a byte address for the SDRAM.     
              |         | Since the instruction offset is Ored and not added, DSQ_CTL.OFST must be aligned to a power of 
              |         | 2 larger than the size of the block of instructions being executed.                            
        ------+---------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DSQ_CTL']='''

    0x0030:    DSQ_CTL - Control and Sequencer debug info


        ------+----------+------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                    
        ------+----------+------------------------------------------------------------------------------------------------
           28 | FL_MF    | Write with a 1 in this location to flush Mfifo data, reads 0                                   
        ------+----------+------------------------------------------------------------------------------------------------
           27 | DMAEN_WE |                                                                                                
        ------+----------+------------------------------------------------------------------------------------------------
           26 | DMAEN    | 1= Mfifo Read port is controlled by the DMA interface.                                         
              |          | 0= Mfifo Read port is controlled by the Page 0 register interface                              
        ------+----------+------------------------------------------------------------------------------------------------
           25 | EN_WE    |                                                                                                
        ------+----------+------------------------------------------------------------------------------------------------
           24 | EN       | 1= Sequencer is enabled.  0= Sequencer is disabled                                             
              |          | Writing a 1 to this register when the Sequencer is not busy will reset the status bits and     
              |          | initiate the programming sequence.                                                             
              |          | Writing a 0 to this register when the sequencer is busy causes the sequencer to terminate      
              |          | operation with the CPU Forced Halt condition. The sequencer will de-assert DSQ_STAT.BSY when   
              |          | execution has terminated.                                                                      
              |          | This bit is cleared by the sequencer when the program terminates independent of HaltCondition. 
        ------+----------+------------------------------------------------------------------------------------------------
           21 | OFST_WE  |                                                                                                
        ------+----------+------------------------------------------------------------------------------------------------
        20:00 | OFST     | Instruction offset to start relative to DSQ_BASE. The instruction offset is Ored with          
              |          | the DSQ_BASE value to form the SDRAM address. The OFST field is provided to allow multiple     
              |          | data sequencer routines to be grouped together in a single block of instructions. Individual   
              |          | routines would be executed by setting OFST to the first instruction of the desired routine.    
              |          | This value is updated as the data sequencer executes the program, pointing to the last         
              |          | instruction executed when it terminates.                                                       
              |          | The maximum Data Sequencer routine limited by OFST to ~2 Million instructions.                 
        ------+----------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DSQ_MCTR']='''

    0x003C:    DSQ_MCTR - Count of 64bit words sent to measure Fifo.


        ------+-------+------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                    
        ------+-------+------------------------------------------------------------------------------------------------
        23:00 | CNT   | Count of 64-bit words sent to Mfifo.  DSQ_STAT.MFC_OF is set when Count rolls over at          
              |       | 2**24 (16,777,216).                                                                            
              |       | Count is only provided as an indication of the number of words sent to the Mfifo. Changing the 
              |       | count value has no effect on the number of words currently in the Mfifo. Use the Flush_Mfifo   
              |       | bit to clear the Mfifo data.                                                                   
        ------+-------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DSQ_MEM']='''

    0x0048:    DSQ_MEM - None


        ------+-------+--------------------------------------------------
          Bit | Name  | Description                                      
        ------+-------+--------------------------------------------------
        31:00 | DAT   | Data port for accessing the Data Sequencer SDRAM 
        ------+-------+-------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSQ_MEM_P']='''

    0x004C:    DSQ_MEM_P - None


        ------+-------+----------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                            
        ------+-------+----------------------------------------------------------------------------------------
        24:22 | BNK   | Set this field to the value programmed in DSQ_BASE.BNK register to limit access to the 
              |       | same address space as the data sequencer. BNK is not incremented after a read or write 
              |       | operation.                                                                             
        ------+-------+----------------------------------------------------------------------------------------
        21:00 | ADR   | Dword pointer used to address the SDRAM where Data Sequencer instructions are located. 
              |       | Incremented after each read from or write to DSQ_SQR_MEM.                              
        ------+-------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSQ_MFIFO']='''

    0x0040:    DSQ_MFIFO - None


        ------+-------+----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------
        31:00 | DAT   | Data port for accessing the Data Sequencer Measurement FIFO.                                 
              |       | Cannot be read when DSQ_CTL.DMAEN is asserted. Use seg0 DBG_DSQ and DBG_DSQ_P to examine the 
              |       | Mfifo when DMAEN is asserted.                                                                
              |       | Cannot be written when DSQ_STAT.BSY is asserted.                                             
        ------+-------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSQ_MFIFO_P']='''

    0x0044:    DSQ_MFIFO_P - None


        ------+-------+---------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                           
        ------+-------+---------------------------------------------------------------------------------------
        24:16 | WCNT  | Indicates the number of 32-bit words currently valid in the Mfifo.                    
        ------+-------+---------------------------------------------------------------------------------------
        07:00 | ADR   | Dword pointer used to address the MFIFO. Incremented after each read from or write to 
              |       | DSQ_MFIFO. See DSQ_MFIFO description for restrictions.                                
        ------+-------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSQ_STAT']='''

    0x0034:    DSQ_STAT - Status and Error flags

        Note 1: All conditions / flags are cleared on sequencer start-up.

        ------+---------+----------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                            
        ------+---------+----------------------------------------------------------------------------------------
           26 | MF_UF   | 1 = The CPU read from the Mfifo when it was empty. Underflow does not prevent          
              |         | DSQ_MFIFO_P from being incremented on a read.                                          
        ------+---------+----------------------------------------------------------------------------------------
           25 | P0RD_ER | 1= The CPU read from Mfifo while DMA_EN was 1.                                         
        ------+---------+----------------------------------------------------------------------------------------
           24 | P0WR_ER | 1= The CPU wrote to Mfifo while the data sequencer was executing (DSQ_CTL.EN = 1 or    
              |         | DSQ_STAT.BSY = 1).                                                                     
        ------+---------+----------------------------------------------------------------------------------------
           23 | LEF3    | Latched EventFlag3, 1 = EventFlag3 occurred during execution.                          
        ------+---------+----------------------------------------------------------------------------------------
           22 | LEF2    | Latched EventFlag2, 1 = EventFlag2 occurred during execution.                          
        ------+---------+----------------------------------------------------------------------------------------
           21 | LEF1    | Latched EventFlag1, 1 = EventFlag1 occurred during execution.                          
        ------+---------+----------------------------------------------------------------------------------------
           20 | LEF0    | Latched EventFlag0, 1 = EventFlag0 occurred during execution.                          
        ------+---------+----------------------------------------------------------------------------------------
           19 | EF3     | EventFlag3, 1 = active.                                                                
        ------+---------+----------------------------------------------------------------------------------------
           18 | EF2     | EventFlag2, 1 = active.                                                                
        ------+---------+----------------------------------------------------------------------------------------
           17 | EF1     | EventFlag1, 1 = active.                                                                
        ------+---------+----------------------------------------------------------------------------------------
           16 | EF0     | EventFlag0, 1 = active.                                                                
        ------+---------+----------------------------------------------------------------------------------------
        15:14 | TOST    | Timeout counter status. Reset at the start of data sequencer execution.                
              |         | 0 = not active                                                                         
              |         | 1 = Timeout counter is running                                                         
              |         | 2 = Timeout counter expired                                                            
        ------+---------+----------------------------------------------------------------------------------------
        13:12 | CRST    | RdStatus result status. Reset at the start of data sequencer exution.                  
              |         | 0 = not active.                                                                        
              |         | 1 = Status !=0                                                                         
              |         | 2 = Status == 0                                                                        
              |         | 3 = Status Read in progress                                                            
        ------+---------+----------------------------------------------------------------------------------------
        11:10 | T2ST    | Timer2 status. Reset at the start of data sequencer operation.                         
              |         | 0 = not active.                                                                        
              |         | 1 = Busy                                                                               
              |         | 2 = Done                                                                               
        ------+---------+----------------------------------------------------------------------------------------
        09:08 | T1ST    | Timer1 status. Reset at the start of data sequencer operation.                         
              |         | 0 = not active.                                                                        
              |         | 1 = Busy                                                                               
              |         | 2 = Done                                                                               
        ------+---------+----------------------------------------------------------------------------------------
        07:04 | HCND    | Reset at the start of data sequencer operation. Only valid when data sequencer is idle 
              |         | 0x0 = Normal halt condition                                                            
              |         | 0x1 = CPU Forced halt condition                                                        
              |         | 0x2 = Halt due to time-out                                                             
              |         | 0x3 = Illegal instruction detected                                                     
              |         | 0x4 = Segment read data invalid                                                        
        ------+---------+----------------------------------------------------------------------------------------
           03 | SQ_ERR  | 1= Sequencer terminated on error condition (HaltCondition > 1).                        
        ------+---------+----------------------------------------------------------------------------------------
           02 | MF_OF   | 1=Mfifo overflowed during execution. The data is not written but overflow does not     
              |         | prevent DSQ_MFIFO_P from being incremented when the data is being written by the CPU.  
        ------+---------+----------------------------------------------------------------------------------------
           01 | MFC_OF  | 1= DSQ_MCTR.CNT overflowed.                                                            
        ------+---------+----------------------------------------------------------------------------------------
           00 | BSY     | 1= DataSeq Busy, 0=DataSeq Idle                                                        
              |         | Page 0 writes to MFIFO are not permitted when either DS_START or DSQ_BUSY is asserted. 
        ------+---------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EVDSQ']='''

    0x00D0:    EVDSQ - Data Sequencer Flag map

        The data sequencer has 4 flags to select from for conditional statements. This register maps each flag to an opcode flag or a user event. This
        is applied to incoming events received from the central event switch (EVSW) destined for the data sequencer. EVMAP is not used in this
        incoming path..

        ------+--------+------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                              
        ------+--------+------------------------------------------------------------------------------------------
           15 | PTR_WE |                                                                                          
        ------+--------+------------------------------------------------------------------------------------------
        14:13 | PTR    | Value 0-3 for the flags used by the Data Sequencer. The other fields operate on the flag 
              |        | selected by PTR                                                                          
        ------+--------+------------------------------------------------------------------------------------------
           12 | OPC_WE | WE [11:0]                                                                                
        ------+--------+------------------------------------------------------------------------------------------
        11:08 | OPC    | 0: User Event type, EV 0-7                                                               
              |        | 1-8 : Opcode to match,  set EV 0-255 to match OpID field                                 
              |        | e.g. Flag 1 is triggered by DONE(id :0x28),                                              
              |        | set  PTR=1, OPC=5, EV=0x28                                                               
        ------+--------+------------------------------------------------------------------------------------------
        07:00 | EV     | If OPC == 0 : slot user event number 0-7                                                 
              |        | ELSE : evsw opcode flag identification number for output opcode flag 0-255               
        ------+--------+------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['EVGEN']='''

    0x00D8:    EVGEN - Event Generator

        Writing to this register will send an event out of the cpin to the evsw. This register is intended for use by the data sequencer. The 0.5us
        minimum spacing of data sequencer writes is supported.  The register does not support back to back writes of DONE or FRM events, four dummy
        writes (0) is recommended.

        ------+---------+-------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                     
        ------+---------+-------------------------------------------------------------------------------------------------
           25 | FRM_WE  |                                                                                                 
        ------+---------+-------------------------------------------------------------------------------------------------
           24 | FRM     | Generate a Frame event to the event switch using the Frame ID set in EVMAP PTR=5 Out=1. If      
              |         | the SHRID field is set then the Frame event is not issued until the last segment frame event is 
              |         | generated.                                                                                      
        ------+---------+-------------------------------------------------------------------------------------------------
           23 | DONE_WE |                                                                                                 
        ------+---------+-------------------------------------------------------------------------------------------------
        21:20 | DONE    | Generate a DONE event to the event switch with this field as the OPID selection to              
              |         | EVMAP_OPID for EVMAP_OUT=1 EVMAP_PTR=0-3                                                        
              |         | FRM field must be zero to send the DONE event, otherwise a FRAME event is generated             
        ------+---------+-------------------------------------------------------------------------------------------------
           16 | EV_WE   | WE [15:0]                                                                                       
        ------+---------+-------------------------------------------------------------------------------------------------
        15:08 | LEV     | 1: event signal is a static level, note that events are high true and or'ed across segments in  
              |         | the same CPIn device.                                                                           
              |         | 0: pulse, for one cycle of the transport clock (nominally 30ns)                                 
        ------+---------+-------------------------------------------------------------------------------------------------
        07:00 | EV      | For each bit N in the field 0-7                                                                 
              |         | 1: generates an event to the event switch on segment user event line [N]. This segment event is 
              |         | mapped to slot link event number by EVMAP_EV for EVMAP _OUT=1 EVMAP_PTR=0-7                     
        ------+---------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EVMAP']='''

    0x00D4:    EVMAP - Segment Event to Link Map

        This register maps the 8 user events in the segment to an EVSW slot link event number. It also provides ID mapping for opcode events from the
        EVSW used by the instrument segment bus, and ID mapping for DONE events sent to the EVSW

        ------+---------+--------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                      
        ------+---------+--------------------------------------------------------------------------------------------------
           28 | PTR_WE  | WE [28:27]                                                                                       
        ------+---------+--------------------------------------------------------------------------------------------------
           27 | OUT     | 0: indicates an input event to the segment                                                       
              |         | 1: indicates an output event from segment                                                        
        ------+---------+--------------------------------------------------------------------------------------------------
        26:24 | PTR     | Value 0-7 for the event numbers used by the segment.                                             
              |         | The EV field operates on the segment event selected by PTR.                                      
              |         | For OPID there are 4 output flags and one input ID                                               
        ------+---------+--------------------------------------------------------------------------------------------------
           20 | OPID_WE | WE [19:8]                                                                                        
        ------+---------+--------------------------------------------------------------------------------------------------
        19:12 | OPID    | Evsw slot link operand OpID number                                                               
              |         | For opcode events an individual OPID value is provided for each event type:                      
              |         | Out=0                                                                                            
              |         | PTR=0: OPC 1:SYNCDBS OpID                                                                        
              |         | PTR=1: OPC 2:STARTPAT OpID                                                                       
              |         | PTR=2: OPC 3:RESUME OpID                                                                         
              |         | PTR=3: OPC 4:STOP OpID                                                                           
              |         | PTR=4: OPC 5:DONE OpID                                                                           
              |         | PTR=5: OPC 6:FRAME OpID                                                                          
              |         | PTR=6: OPC 7:reserved OpID                                                                       
              |         | PTR=7: OPC 8:reserved OpID                                                                       
              |         | If the OpID sent from the EVSW to the CPIn does not match this value, the Opcode is zeroed out   
              |         | before passing it to the segment instrument Acting as a filter before transmitting opcode to the 
              |         | segment.                                                                                         
              |         | For outgoing events from the segment to the EVSW;                                                
              |         | Out=1, PTR=0-3:                                                                                  
              |         | provides a map for segment operand values 0-3 to the link 0-255 values.                          
              |         | EVGEN.DONE field uses this map.                                                                  
              |         | Instrument segment event bus uses this map.                                                      
              |         | e.g to send DONE(id 0x37) to EVSW from write EVGEN.DONE=1                                        
              |         | PTR=1, OUT=1, OPID=0x37                                                                          
        ------+---------+--------------------------------------------------------------------------------------------------
        10:08 | SHRID   | Used for Out=1 PTR=0-3, indicates that the DONE event ID in OPID field is shared with            
              |         | another segment.The DONE event must be issued by all segments with matching SHRID before the     
              |         | DONE event is passed through the link to the EVSW.                                               
              |         | SHRID= 0: not shared                                                                             
              |         | SHRID= 1-4: The done flag OPID value is shared with another segment, using the same SHRID        
              |         | number. Note that the EVGEN.DONE field which matches the PTR value does not need to match        
              |         | between segments.                                                                                
              |         | Example                                                                                          
              |         | seg1 EVGEN.DONE = 1 maps to PTR 1, OPID 0x3E, SHRID 2,                                           
              |         | seg2 EVGEN.DONE = 3 maps to PTR 3, OPID 0x3E, SHRID 2,                                           
              |         | The DONE(0x3E) will not be sent to the EVSW until seg1.write( EVGEN.DONE to 1) , and             
              |         | seg2.write(EVGEN.DONE  to 3) have both occurred. ( The instrument segment event bus could also   
              |         | be the source of the done event)                                                                 
              |         | Out=1 PTR=5                                                                                      
              |         | For outgoing FRAME events from the segment slave to the event switch, the FRAME/OPID field is    
              |         | sent to the event switch. If the SHRID field is non-zero the FRAME event is only sent out when   
              |         | all participating segment slave modules have generated a FRAME event.                            
        ------+---------+--------------------------------------------------------------------------------------------------
           03 | EV_WE   |                                                                                                  
        ------+---------+--------------------------------------------------------------------------------------------------
        02:00 | EV      | Evsw slot link event number for segment event identified by PTR                                  
        ------+---------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EVRDBG']='''

    0x00E4:    EVRDBG - Remote Event Debug

        This register is not in CPIn but the instrument.

        ------+---------+----------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                            
        ------+---------+----------------------------------------------------------------------------------------
           31 | ALGN_EN | Alignment enable - write a one to force the slave event rx alignment based on event(1) 
              |         | that should be sent after this enable is set. Reads 1 until event (1 ) is detected.    
        ------+---------+----------------------------------------------------------------------------------------
           30 | FRC_WE  | WE [29:23]                                                                             
        ------+---------+----------------------------------------------------------------------------------------
           29 | FRC     | Force data on to the the 6 ddr data bits to cpin                                       
        ------+---------+----------------------------------------------------------------------------------------
        28:23 | XDAT    | If FRC then read/write 6 bits of ddr data to slave                                     
              |         | If !FRC then read of 6 bits of ddr data from slave                                     
        ------+---------+----------------------------------------------------------------------------------------
        21:20 | FAIL    | Readback of the last Fail events received from the CPIn, fast rate only                
        ------+---------+----------------------------------------------------------------------------------------
        19:16 | OPC     | Readback of the last Opcode event received from the CPIn, fast rate only               
        ------+---------+----------------------------------------------------------------------------------------
        15:08 | OPR     | Readback of the last Opcode event operand received from the CPIn, fast rate only       
        ------+---------+----------------------------------------------------------------------------------------
        07:00 | EV      | Readback of the user events received from CPIn                                         
        ------+---------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EVRGEN']='''

    0x00E0:    EVRGEN - Remote Event Generator

        Writing to this register will send an event out of the instrument to the CPIn. This register is not in CPIn but the instrument.

        ------+---------+-------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                     
        ------+---------+-------------------------------------------------------------------------------------------------
           24 | FLDBG   | Fail path debug, generate a single cycle fail                                                   
        ------+---------+-------------------------------------------------------------------------------------------------
           23 | DONE_WE |                                                                                                 
        ------+---------+-------------------------------------------------------------------------------------------------
        21:20 | DONE    | Generate a DONE event to the event switch with this field as the selection to the EVDSQO        
        ------+---------+-------------------------------------------------------------------------------------------------
           16 | EV_WE   | WE [15:0]                                                                                       
        ------+---------+-------------------------------------------------------------------------------------------------
        15:08 | LEV     | 1: event signal is a static level, note that events are high true and or'ed across segments in  
              |         | the same CPIn device.                                                                           
              |         | 0: pulse, for one cycle of the transport clock (nominally 30ns)                                 
        ------+---------+-------------------------------------------------------------------------------------------------
        07:00 | EV      | For each bit N in the field 0-7                                                                 
              |         | 1: generates an event to the event switch on segment user event line [N]. This segment event is 
              |         | mapped to slot link event number by EVMAPO                                                      
        ------+---------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FPGA_DIAG']='''

    0x00F8:    FPGA_DIAG - FieldNames: B0, B1, B2, B3


        ------+-------+---------------------------------------------
          Bit | Name  | Description                                 
        ------+-------+---------------------------------------------
        31:24 | B3    | Data                                        
        ------+-------+---------------------------------------------
        23:16 | B2    | Data                                        
        ------+-------+---------------------------------------------
        15:08 | B1    | Data                                        
        ------+-------+---------------------------------------------
        07:04 | N1    | Data                                        
        ------+-------+---------------------------------------------
        03:00 | N0    | When read, this field gets incremented by 1 
        ------+-------+--------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FPGA_REV']='''

    0x00FC:    FPGA_REV - FPGA Revision


        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        23:16 | MAJOR | Major version number 
        ------+-------+----------------------
        15:08 | MINOR | Minor version number 
        ------+-------+----------------------
        07:00 | REV   | Revision number      
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['GPIO']='''

    0x007C:    GPIO - General Purpose IOs

        General Purpose IO register that not all CPIs have connected to actual IOs.  IO can be configured as an input or an output.  Voltage levels
        may be different on different CPI devices and is not programmable.

        ------+------------+--------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           31 | GPIO8_RDAT | See Description for GPIO1_RDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           30 | GPIO8_WE   | WE [29:28]                                                                                       
        ------+------------+--------------------------------------------------------------------------------------------------
           29 | GPIO8_RX   | See Description for GPIO1_RX                                                                     
        ------+------------+--------------------------------------------------------------------------------------------------
           28 | GPIO8_WDAT | See Description for GPIO1_WDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           27 | GPIO7_RDAT | See Description for GPIO1_RDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           26 | GPIO7_WE   | WE [25:24]                                                                                       
        ------+------------+--------------------------------------------------------------------------------------------------
           25 | GPIO7_RX   | See Description for GPIO1_RX                                                                     
        ------+------------+--------------------------------------------------------------------------------------------------
           24 | GPIO7_WDAT | See Description for GPIO1_WDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           23 | GPIO6_RDAT | See Description for GPIO1_RDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           22 | GPIO6_WE   | WE [21:20]                                                                                       
        ------+------------+--------------------------------------------------------------------------------------------------
           21 | GPIO6_RX   | See Description for GPIO1_RX                                                                     
        ------+------------+--------------------------------------------------------------------------------------------------
           20 | GPIO6_WDAT | See Description for GPIO1_WDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           19 | GPIO5_RDAT | See Description for GPIO1_RDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           18 | GPIO5_WE   | WE [17:16]                                                                                       
        ------+------------+--------------------------------------------------------------------------------------------------
           17 | GPIO5_RX   | See Description for GPIO1_RX                                                                     
        ------+------------+--------------------------------------------------------------------------------------------------
           16 | GPIO5_WDAT | See Description for GPIO1_WDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           15 | GPIO4_RDAT | See Description for GPIO1_RDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           14 | GPIO4_WE   | WE [13:12]                                                                                       
        ------+------------+--------------------------------------------------------------------------------------------------
           13 | GPIO4_RX   | See Description for GPIO1_RX                                                                     
        ------+------------+--------------------------------------------------------------------------------------------------
           12 | GPIO4_WDAT | See Description for GPIO1_WDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           11 | GPIO3_RDAT | See Description for GPIO1_RDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           10 | GPIO3_WE   | WE [9:8]                                                                                         
        ------+------------+--------------------------------------------------------------------------------------------------
           09 | GPIO3_RX   | See Description for GPIO1_RX                                                                     
        ------+------------+--------------------------------------------------------------------------------------------------
           08 | GPIO3_WDAT | See Description for GPIO1_WDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           07 | GPIO2_RDAT | See Description for GPIO1_RDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           06 | GPIO2_WE   | WE [5:4]                                                                                         
        ------+------------+--------------------------------------------------------------------------------------------------
           05 | GPIO2_RX   | See Description for GPIO1_RX                                                                     
        ------+------------+--------------------------------------------------------------------------------------------------
           04 | GPIO2_WDAT | See Description for GPIO1_WDAT                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           03 | GPIO1_RDAT | Read Data for GPIO1                                                                              
              |            | Pin may not be present on all versions of CPIs.  Voltage level may be different on different     
              |            | CPIs.  Some CPIs use week pull resistors on IO.                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           02 | GPIO1_WE   | WE [1:0]                                                                                         
        ------+------------+--------------------------------------------------------------------------------------------------
           01 | GPIO1_RX   | 0-Receive Mode, 1-Transmit Mode                                                                  
              |            | If GPIO not available, RW reg may not function.                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           00 | GPIO1_WDAT | Write Data.                                                                                      
              |            | Pin may not be present on all versions of CPIs.  Voltage level may be different on different     
              |            | CPIs.  Some CPIs use week pull resistors on IO.  If GPIO not available, RW reg may not function. 
        ------+------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['I2C_CSR']='''

    0x0070:    I2C_CSR - I2C Config, Control, and Status

        Configure I2C operation, selecting bit speed and port.
        Changes to config while the state machine is active will produce undefined results and generate an error status.

        ------+------------+--------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           31 | BUSY       | Controller is busy                                                                               
        ------+------------+--------------------------------------------------------------------------------------------------
           30 | ACT_IDLE   | Controller is Idle in a Start without Stop state.                                                
        ------+------------+--------------------------------------------------------------------------------------------------
        27:24 | SM         | Current state of the state machine                                                               
              |            | 000: Idle state                                                                                  
              |            | Non-Zero: Not Idle state                                                                         
        ------+------------+--------------------------------------------------------------------------------------------------
        23:22 | RD_PTR     | Current state of the byte read pointer                                                           
        ------+------------+--------------------------------------------------------------------------------------------------
           21 | COL_ERR    | A collision occurred on the I2C bus. Write a 1 to clear                                          
        ------+------------+--------------------------------------------------------------------------------------------------
           20 | NAK_ERR    | A NAK occurred while in transmit mode. The SM will automatically issue a STOP command            
              |            | and will return to the IDLE state. Writes to the Write register will be flushed, but will not be 
              |            | serialized until this error is cleared. Write a 1 to clear.                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           19 | NSI_ERR    | A start command was not issued with WRITE when SM was in the IDLE state. Write 1 to              
              |            | clear.                                                                                           
        ------+------------+--------------------------------------------------------------------------------------------------
           18 | RD_ERR     | Write to Read register while SM is busy. Write 1 to clear                                        
        ------+------------+--------------------------------------------------------------------------------------------------
           16 | WR_ERR     | Write to CSR while SM is busy. Write 1 to clear                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           10 | SDA_DLY_WE |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
        09:08 | SDA_DLY    | Select delay for SDA output                                                                      
              |            | 0 = 24ns delay                                                                                   
              |            | 1 = 32ns delay                                                                                   
              |            | 2 = 40ns delay                                                                                   
              |            | 3 = 48ns delay                                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           07 | RST        | State Machine reset (fatal recovery only)                                                        
        ------+------------+--------------------------------------------------------------------------------------------------
           06 | PORT_WE    |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
        05:04 | PORT       | Select I2C port for operation.                                                                   
              |            | 0 = port 0 selected.                                                                             
              |            | 1 = port 1 selected.                                                                             
              |            | 2 = port 2 selected.                                                                             
              |            | 3 = undefined.                                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           02 | SPEED_WE   |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
        01:00 | SPEED      | 0 = 400KHz default speed                                                                         
              |            | 1 = 100KHz low speed all devices support.                                                        
              |            | 2,3 = 1MHz high-speed mode. Only 64k (LoadBoard) eeproms support this speed.                     
        ------+------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['I2C_RD']='''

    0x0078:    I2C_RD - I2C Read

        Reads are flow controlled stopping segment data processing until shift operation is  complete.  Reading  of  the  register  after  the  write-
        operation completes returns shifted in data.

        ------+-------+-------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                               
        ------+-------+-------------------------------------------------------------------------------------------
        31:00 | DAT   | 1 to 4 bytes of shifted data.  Bit Data shifts in through the LSB (least significant bit) 
              |       | of the selected byte. Shifts are initiated through writes to the I2C_WR register.         
        ------+-------+------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['I2C_WR']='''

    0x0074:    I2C_WR - I2C Write

        Writes are flow controlled stopping segment data processing until shift operation is complete. In write mode, goes to selected port.  In  read
        mode, data is collected from the selected port.  Reading of the register after the write-operation completes returns shifted in data.

        ------+----------+--------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                      
        ------+----------+--------------------------------------------------------------------------------------------------
           29 | RD_RST   | Reset the read data byte pointer to 0                                                            
        ------+----------+--------------------------------------------------------------------------------------------------
           28 | START    | Issue Start command prior to data shift.                                                         
        ------+----------+--------------------------------------------------------------------------------------------------
           27 | STOP     | Issue Stop command after shift operation.                                                        
        ------+----------+--------------------------------------------------------------------------------------------------
           26 | MODE     | 1= Do write shift, 0= Do read shift.                                                             
        ------+----------+--------------------------------------------------------------------------------------------------
        25:24 | SHFT_CNT | 1 to 4 shifts (zero based). 0 = byte0 shifted (), 1 = byte1 and byte0 shifted                    
              |          | Control bits - 7:0                                                                               
              |          | ([7:0], [15:8]), ... 3 = 4 bytes shifted and should only be used for Mode = 0 or loading costant 
              |          | value bytes.                                                                                     
        ------+----------+--------------------------------------------------------------------------------------------------
        23:16 | BYTE2    | Thrid byte of data to shift.  Data shifts out the MSB (bit 23)                                   
        ------+----------+--------------------------------------------------------------------------------------------------
        15:08 | BYTE1    | Second byte to shift out. Data shifts out the MSB first, (bit 15).                               
        ------+----------+--------------------------------------------------------------------------------------------------
        07:00 | BYTE0    | First byte to shift out. Data shifts out the MSB first, (bit 7)                                  
        ------+----------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ILA_CSR']='''

    0x1F00:    ILA_CSR - ILA Control and Status

        Control and status register.
        Setting ARM clears the TRGD bit and the DONE bit.  The MATCHNUM field in the ILA_TRG_HO register is also cleared.
        The TRGD bit is set when the first trigger match (see the ILA_TRG_VAL register) is detected while the ARM bit is set.  When the first trigger
        match is detected, the ARM bit is cleared.
        The DONE bit is set when the capture is complete.  This corresponds to the number of trigger matches, as defined in the ILA_TRG_HO register, are
        detected, and the number of data capture operations defined in the ILA_CSR register LEN field is complete.
        Once set, the TRGD bit and the DONE bit will remain set until the ARM bit is set by the CPU.

        ------+--------+--------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                      
        ------+--------+--------------------------------------------------------------------------------------------------
        28:24 | MXB    | Max number of available BLOCKs of data, as implemented                                           
              |        | 0: 32 bit wide capture ram                                                                       
              |        | 1: 64 bit wide capture ram                                                                       
              |        | 15: 1024 wide bit capture                                                                        
        ------+--------+--------------------------------------------------------------------------------------------------
        23:20 | MXP    | Max depth of available ram, pointer wrap value, as implemented                                   
              |        | 0: 511                                                                                           
              |        | 1: 1023                                                                                          
              |        | 15: 8191                                                                                         
        ------+--------+--------------------------------------------------------------------------------------------------
           17 | LEN_WE |                                                                                                  
        ------+--------+--------------------------------------------------------------------------------------------------
        16:04 | LEN    | Length of capture post trigger                                                                   
        ------+--------+--------------------------------------------------------------------------------------------------
           03 | DONE   | Indicates that a capture is complete and capture data can be read by the CPU.  This bit is       
              |        | cleared when the ARM bit is set by the CPU.                                                      
        ------+--------+--------------------------------------------------------------------------------------------------
           02 | TRGD   | Trigger occurred, clears arm, cleared by write ARM.  Note that TRGD being set indicates          
              |        | that the first match has occurred.  Actual capture of trace data will not begin until the number 
              |        | of matches specified in ILA_TRG_HO is satisfied.                                                 
        ------+--------+--------------------------------------------------------------------------------------------------
           01 | ARM_WE |                                                                                                  
        ------+--------+--------------------------------------------------------------------------------------------------
           00 | ARM    | Begin capture, wait for trigger condition                                                        
              |        | Write to 0 to stop capture immediately regardless to trigger                                     
        ------+--------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ILA_DAT']='''

    0x1F08:    ILA_DAT - ILA Capture ram data

        This register is the access point for read the capture data. The data is read back in 32 bit words of the select block of memory.

        ------+-------+------------------
          Bit | Name  | Description      
        ------+-------+------------------
        31:00 | DAT   | Vector Load data 
        ------+-------+------------------ 
'''

#################################################################################
registry['help']['reg']['ILA_DAT_P']='''

    0x1F04:    ILA_DAT_P - ILA Capture ram Pointer

        Pointer for the Capture Ram. The depth of the memory is determined by rtl parameters CAPWIDTH and CAPDEPTH which are read back as MXB and MXP in
        this register.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.

        ------+----------+-----------------------------------------------------------
          Bit | Name     | Description                                               
        ------+----------+-----------------------------------------------------------
           19 | BLOCK_WE |                                                           
        ------+----------+-----------------------------------------------------------
        18:14 | BLOCK    | Select a 32 bit block of the capture word width to access 
        ------+----------+-----------------------------------------------------------
           13 | PTR_WE   |                                                           
        ------+----------+-----------------------------------------------------------
        12:00 | PTR      | Pointer to the capture ram for reading contents           
        ------+----------+----------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ILA_TRG_HO']='''

    0x1F18:    ILA_TRG_HO - ILA Trigger Hold Off

        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.
        Trigger Hold Off value, DAT, is the number of cycles matching required to generate the trigger to stop capture.  This register also records the
        number of trigger matches, MATCHNUM, detected since the module was ARM'd.  MATCHNUM is cleared when the module is ARM'd.

        ------+----------+----------------------------------------------------
          Bit | Name     | Description                                        
        ------+----------+----------------------------------------------------
        31:16 | MATCHNUM | Number of matches since last ARM.  Cleared on ARM. 
        ------+----------+----------------------------------------------------
        15:00 | DAT      | Enable capture bit to participate in trigger.      
              |          | 0: Trigger on first match                          
              |          | 1: Trigger on second match                         
              |          | Etc.                                               
        ------+----------+---------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ILA_TRG_LOC']='''

    0x1F0C:    ILA_TRG_LOC - ILA Trigger Location


        ------+-------+-----------------------------------------------
          Bit | Name  | Description                                   
        ------+-------+-----------------------------------------------
        12:00 | ADR   | Capture memory address containing the trigger 
        ------+-------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ILA_TRG_MSK']='''

    0x1F14:    ILA_TRG_MSK - ILA Trigger data Mask

        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.

        ------+-------+-----------------------------------------------
          Bit | Name  | Description                                   
        ------+-------+-----------------------------------------------
        31:00 | DAT   | Enable capture bit to participate in trigger. 
              |       | [0] = 0 disable bit 0                         
              |       | [0] = 1 enable bit 0                          
        ------+-------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ILA_TRG_VAL']='''

    0x1F10:    ILA_TRG_VAL - ILA Trigger data Value

        The trigger occurs when this data matches the write data to the capture ram, after the mask is applied.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.

        ------+-------+-----------------------------------------
          Bit | Name  | Description                             
        ------+-------+-----------------------------------------
        31:00 | DAT   | Expected capture data value for trigger 
        ------+-------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ITRG_CSR']='''

    0x1FD8:    ITRG_CSR - Input triggers control hydrant

        This sets the delay for the input Trigger. There are up to 8 triggers available, the number is specific to the instrument is indicated in

        ------+--------+-------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                     
        ------+--------+-------------------------------------------------------------------------------------------------
           31 | ERRB   | Error, excess input triggers received when busy and not armed.                                  
        ------+--------+-------------------------------------------------------------------------------------------------
           30 | ERRA   | Error, excess input triggers received when delay count in progress and armed                    
        ------+--------+-------------------------------------------------------------------------------------------------
           29 | DLYIP  | Event delay in progress. The delay counter is non-zero and counting down the programmed         
              |        | delay value. Writing 1 to this bit clears it and the delay counter itself. Useful for           
              |        | simulation, diagnostics, and cleanup.                                                           
        ------+--------+-------------------------------------------------------------------------------------------------
           28 | ARMED  | State of the ARMED register for this trigger.                                                   
              |        | 0: idle                                                                                         
              |        | 1: ARMED expecting input trigger.                                                               
              |        | ARMED is controlled by the instrument logic. .                                                  
        ------+--------+-------------------------------------------------------------------------------------------------
           27 | BUSY   | State of the BUSY input for this trigger.                                                       
              |        | 0: not BUSY                                                                                     
              |        | 1: BUSY a trigger will cause an error unless ARM is true                                        
        ------+--------+-------------------------------------------------------------------------------------------------
           26 | CTR_WE | WE [25:21]                                                                                      
        ------+--------+-------------------------------------------------------------------------------------------------
           25 | CTRM   | CTR mode                                                                                        
              |        | 0: count all events received                                                                    
              |        | 1: count events received when ARMED                                                             
        ------+--------+-------------------------------------------------------------------------------------------------
        24:21 | CTR    | A diagnostic aid to count the number of triggers received, CTR rolls over on 16th trigger       
        ------+--------+-------------------------------------------------------------------------------------------------
           20 | DLY_WE |                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------
        19:00 | DLY    | A programmable delay for the Trigger. LSB is 20ns. The delay is implemented as a                
              |        | non-retrigger-able down counter. Another trigger input while counting causes ERR.               
              |        | Writing to this field while DLYIP is true does not affect the current delay value being counted 
              |        | down. The next event received will use the new delay value.                                     
        ------+--------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ITRG_CSR_P']='''

    0x1FDC:    ITRG_CSR_P - Input trigger pointer

        Seg Bus Slave module is a common IP across all native instruments. The revision used in the build is read back from this register.

        ------+----------+-----------------------------------------------------------------
          Bit | Name     | Description                                                     
        ------+----------+-----------------------------------------------------------------
        11:08 | MAX      | Number of input triggers implemented in this instrument segment 
        ------+----------+-----------------------------------------------------------------
           06 | ENEVA_WE |                                                                 
        ------+----------+-----------------------------------------------------------------
           05 | ENEVA    | Enable Event Aligment Mode.                                     
              |          | 0: legacy mode                                                  
              |          | 1: events pass through user delay logic.                        
        ------+----------+-----------------------------------------------------------------
           04 | NUM_WE   |                                                                 
        ------+----------+-----------------------------------------------------------------
        02:00 | NUM      | Points to 1 of 8 input triggers for ITRG_CSR access             
        ------+----------+----------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['JTAG_CSR']='''

    0x0060:    JTAG_CSR - Jtag Config, Control, and Status

        Configures the JTAG operation, selecting the bit speed and enabling chains.
        Changes to config while JTAG WR operations are active will produce undefined results and an error status.
        Both JTAG ports disabled automatically puts the controller in loopback mode

        ------+----------+-----------------------------------------------------------------------------------
          Bit | Name     | Description                                                                       
        ------+----------+-----------------------------------------------------------------------------------
           31 | BUSY     | Controller is busy                                                                
        ------+----------+-----------------------------------------------------------------------------------
        26:24 | SM       | Current state of the JTAG state machine                                           
              |          | 000: Idle state                                                                   
              |          | Non-Zero: Not Idle state                                                          
        ------+----------+-----------------------------------------------------------------------------------
           18 | RD1_ERR  | A write occurred to RD1 while the state machine was not idle. Write a 1 to clear. 
        ------+----------+-----------------------------------------------------------------------------------
           17 | RD0_ERR  | A write occurred to RD0 while the state machine was not idle. Write a 1 to clear. 
        ------+----------+-----------------------------------------------------------------------------------
           16 | WR_ERR   | A write occurred to CSR while state machine was not idle.  Write a 1 to clear     
        ------+----------+-----------------------------------------------------------------------------------
           09 | GLBL_WE  | WE [8:7]                                                                          
        ------+----------+-----------------------------------------------------------------------------------
           08 | GLBL_OE1 | Global OE for JTAG port1                                                          
        ------+----------+-----------------------------------------------------------------------------------
           07 | GLBL_OE0 | Global OE for JTAG port0                                                          
        ------+----------+-----------------------------------------------------------------------------------
           06 | PORT_WE  | WE [5:4]                                                                          
        ------+----------+-----------------------------------------------------------------------------------
           05 | PORT1_EN | None                                                                              
        ------+----------+-----------------------------------------------------------------------------------
           04 | PORT0_EN | None                                                                              
        ------+----------+-----------------------------------------------------------------------------------
           02 | SPEED_WE |                                                                                   
        ------+----------+-----------------------------------------------------------------------------------
        01:00 | SPEED    | 0 = 1MHz debug speed / delay wait speed.                                          
              |          | 1 = 10MHz, basic high speed any device can handle in bypass mode.                 
              |          | 2 = 20MHz, fast basic speed any High-speed chain should handle.                   
              |          | = 5MHz, low-speed mode.                                                           
        ------+----------+----------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['JTAG_RD0']='''

    0x0068:    JTAG_RD0 - JTAG read shifted in data (port 0)

        Provides Jtag read-back for attached Jtag chains.  Data is shifted in on the enabled chains from the JTAG_CSR register.  Shift occurs as JTAG
        WR operations generate the Jtag clock cycles. Data is shifted in through bit 31. Reads are flow controlled. Reads while the state machine is
        active will stall until the write is complete and all the associated read data has been captured into the JTAG RD register.

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        31:00 | DAT   | Reads Jtag data shifted in from attached Jtag chain.  Shift in occurs on Bit31 and must be 
              |       | normalized by SW.                                                                          
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['JTAG_RD1']='''

    0x006C:    JTAG_RD1 - JTAG read shifted in data (port 1)

        Provides the Jtag read-back for attached Jtag chains.  Data is shifted in on the enabled chains from the JTAG_CSR register.  Shift occurs as
        JTAG WR operations generate the Jtag clock cycles. Data is shifted in through bit 31. Reads are flow controlled. Reads while the state machine
        is active will stall until the write is complete and all the associated read data has been captured into the JTAG RD register.

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        31:00 | DAT   | Reads Jtag data shifted in from attached Jtag chain.  Shift in occurs on Bit31 and must be 
              |       | normalized by SW.                                                                          
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['JTAG_WR']='''

    0x0064:    JTAG_WR - JTAG write

        Writes are flow controlled stopping segment data processing until the shift operation is complete. Data goes to enabled Segments in parallel
        while the JTAG RD register collects the shift in data.

        ------+----------+------------------------------------------------------------------------------
          Bit | Name     | Description                                                                  
        ------+----------+------------------------------------------------------------------------------
        18:16 | SHFT_CNT | Number of bits to shift, 0 to 7 where 0 = 8-bits. (1 to 8 Jtag clock cycles) 
        ------+----------+------------------------------------------------------------------------------
        15:08 | TMS      | TMS data to shift out on bit8.                                               
        ------+----------+------------------------------------------------------------------------------
        07:00 | TDI      | TDI data to shift out on bit0.                                               
        ------+----------+------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['LDR_CSR']='''

    0x0600:    LDR_CSR - LIN drive/receive control/status

        The global STATUS register LIN_BUSY bit is asserted high when the LDR_CSR register DBUSY bit is asserted high.

        ------+----------------------+-------------------------------------------------------------------------------------------------------------
          Bit | Name                 | Description                                                                                                 
        ------+----------------------+-------------------------------------------------------------------------------------------------------------
           05 | DRIVE_BUSY           | Asserted high when a change is made to the LDR_DRIVE_CSR register DRIVE_MODE field and                      
              |                      | deasserted when all associated LIN Drive DAC updates and/or Switch Control subsystem operations are         
              |                      | complete. The STATUS register LIN_BUSY bit is the logical OR of the DRIVE_BUSY bit and the DBUSY bit.       
        ------+----------------------+-------------------------------------------------------------------------------------------------------------
           04 | RX_THRESHOLD_UNF_OVF | This is the aggregate (logical OR) of the UNF_OVF bits in the per-pin LDR_RECEIVE_CSR                       
              |                      | registers.                                                                                                  
        ------+----------------------+-------------------------------------------------------------------------------------------------------------
           03 | PULSE_WIDTH_ERR      | Asserted high when one or more input pins from the digital pin instrument violates the                      
              |                      | drive-path minimum pulse width specification.  This bit is the logical OR of the LDR_PINS register          
              |                      | PULSE_WIDTH_ERR bits.  This bit is cleared by clearing the PULSE_WIDTH_ERR bits in the individual LDR_PINS  
              |                      | registers.                                                                                                  
        ------+----------------------+-------------------------------------------------------------------------------------------------------------
           02 | DCAL_DIS_WE          |                                                                                                             
        ------+----------------------+-------------------------------------------------------------------------------------------------------------
           01 | DCAL_DIS             | When this bit logic 1, no calibration will be applied to values written to the LDR_DAC_DRIVE_HI or          
              |                      | LDR_DAC_DRIVE_LO registers before transferring those values to the DAC device.                              
              |                      | When this bit logic 0, calibration will be applied to values written to the LDR_DAC_DRIVE_HI or             
              |                      | LDR_DAC_DRIVE_LO registers before transferring those values to the DAC device.                              
        ------+----------------------+-------------------------------------------------------------------------------------------------------------
           00 | DBUSY                | Asserted high when the LIN DAC force voltage is updated by either writing LDR_DAC_REF_HI register,          
              |                      | LDR_DAC_REF_LO register, DBG_LDR_DAC_WR register, or while The LIN DAC is being updated as part of a LIN    
              |                      | drive operation.  Deasserted low when the DAC force voltage update is complete. This bit is mirrored in the 
              |                      | STATUS register as the LIN_BUSY bit.                                                                        
              |                      | 0 : No DAC update in progress. 1 : DAC update in progress.                                                  
        ------+----------------------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['LDR_DAC_DRIVE_LVL_HI']='''

    0x0610:    LDR_DAC_DRIVE_LVL_HI - Per-pin, LIN DAC ref drive-high level

        This is a resource-based, per-pin register.  The contents of this register specify the LIN voltage level when driving the associated DUT pin
        high.  Writing to this register initiates programming of the associated LIN DAC.  The LDR_CSR register DBUSY bit is asserted high from when this
        register is written until the DAC force voltage has been updated.  No calibration correction is applied to the contents of this register before
        transferring to the actual DAC device.

        ------+--------+------------------------------------------------------------
          Bit | Name   | Description                                                
        ------+--------+------------------------------------------------------------
           16 | VAL_WE |                                                            
        ------+--------+------------------------------------------------------------
        15:00 | VAL    | 16-bit DAC LIN voltage level for high drive on the         
              |        | DUT pin. A write to this register will initiate            
              |        | programming of the associated LIN DAC.  The LDR_CSR        
              |        | register DBUSY bit is asserted from when this register is  
              |        | written and deasserted when ressulting SPI transaction     
              |        | with the DAC device is complete.                           
              |        | Note that writing this register initiates a SPI            
              |        | transaction with the DAC device.  While the SPI            
              |        | transaction is in progress, back pressure on the segbus    
              |        | interface will stall any read or write accesses to         
              |        | registers on the LIN Drive/Receive page until the SPI      
              |        | transaction is complete.  Any stalled read or write        
              |        | accesses will complete successful following the SPI        
              |        | transaction. Note that if a multi-resource write of all 16 
              |        | LDR_DAC_DRIVE_LVL_HI registers is performed this will      
              |        | result in 32 sequential SPI transactions (for each pin,    
              |        | one transaction to set the toggle select register and a    
              |        | second transaction to write the DAC reg A value). This     
              |        | means the segbus interface will block for approximately 32 
              |        | usec.                                                      
              |        | The DACs for each pin provide a drive range of 0-10V which 
              |        | is amplified to provide a range of 0-28V at the DUT pin.   
        ------+--------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['LDR_DAC_DRIVE_LVL_LO']='''

    0x0614:    LDR_DAC_DRIVE_LVL_LO - Per-pin, LIN DAC ref drive-low level

        This is a resource-based, per-pin register.  The contents of this register specify the LIN voltage level when driving the associated DUT pin
        low.  Writing to this register initiates programming of the associated LIN DAC.  The LDR_CSR register DBUSY bit is asserted high from when this
        register is written until the DAC force voltage has been updated.  The value written to this register is calibrated before writing to the DAC
        device.

        ------+--------+------------------------------------------------------------
          Bit | Name   | Description                                                
        ------+--------+------------------------------------------------------------
           16 | VAL_WE |                                                            
        ------+--------+------------------------------------------------------------
        15:00 | VAL    | 16-bit DAC LIN voltage level for low drive on the DUT      
              |        | pin. A write to this register will initiate programming of 
              |        | the associated LIN DAC.  The LDR_CSR register DBUSY bit is 
              |        | asserted from when this register is written and deasserted 
              |        | when the resulting SPI transaction with the DAC device is  
              |        | complete.                                                  
              |        | Note that writing this register initiates a SPI            
              |        | transaction with the DAC device.  While the SPI            
              |        | transaction is in progress, back pressure on the segbus    
              |        | interface will stall any read or write accesses to         
              |        | registers on the LIN Drive/Receive page until the SPI      
              |        | transaction is complete.  Any stalled read or write        
              |        | accesses will complete successful following the SPI        
              |        | transaction. Note that if a multi-resource write of all 16 
              |        | LDR_DAC_REF registers is performed this will result in 32  
              |        | sequential SPI transactions (for each pin, one transaction 
              |        | to set the toggle select register and a second transaction 
              |        | to write the DAC reg B value). This means the segbus       
              |        | interface will block for approximately 32 usec.            
              |        | The DACs for each pin provide a drive range of 0-10V which 
              |        | is amplified to provide a range of 0-28V at the DUT pin.   
        ------+--------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['LDR_DCAL']='''

    0x0638:    LDR_DCAL - Per-pin, DAC cal hydrant

        LIN Drive/Receive DAC calibration table hydrant.  This is an eight deep hydrant that is written with the calibration table values for the LIN
        DAC.  If the LDR_CSR register DCAL_DIS bit is a logic 0, then any value written to the LDR_DAC_DRIVE_HI and LDR_DAC_DRIVE_LO registers will be
        calibrated using a third-order polynomial before transfer to the actual DAC device.  If the DCAL_DIS bit is a logic one, then no calibration
        will be performed.
        Address 0: 16-bit offset for positive DAC values.  Data format: signed Q0.15
        Address 1:  1st order factor for positive DAC values. Data format: unsigned Q1.15
        Address 2:  2nd order factor for positive DAC values. Data format: signed Q0.15
        Address 3:  3rd order factor for positive DAC values, Data format: signed Q0.15
        Signed quantities in the above list are in two's complement format.

        ------+-------+------------------------------------------------
          Bit | Name  | Description                                    
        ------+-------+------------------------------------------------
        15:00 | DATA  | LIN DAC calibration value hydrant organized as 
              |       | given above.                                   
        ------+-------+------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['LDR_DCAL_P']='''

    0x063C:    LDR_DCAL_P - Pointer for DAC cal hydrant

        Address pointer for the LDR_DCAL hydrant

        ------+-------+------------------------------------------
          Bit | Name  | Description                              
        ------+-------+------------------------------------------
        01:00 | ADR   | Address pointer for the LDR_DCAL hydrant 
        ------+-------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['LDR_DRIVE_CSR']='''

    0x0604:    LDR_DRIVE_CSR - Per-pin, drive control/status

        Per-pin LIN Drive/Receive pin configuration register.

        ------+-----------------+-------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                 
        ------+-----------------+-------------------------------------------------------------------------------------------------------------
           03 | PULSE_WIDTH_ERR | Asserted high when the LIN drive path signal from the digital pin instrument violates the                   
              |                 | minimum pulse width specification.  Deasserted low when written with a logic 1 by the CPU.  Minimum pulse   
              |                 | width is specified using the LDR_MIN_PULSE_WIDTH register.                                                  
              |                 | IMPORTANT NOTE: pulse width errors are recorded only for pins in the where the DRIVE_MODE field of the      
              |                 | associated LDR_DRIVE_CSR register is set to DRIVE PATTERN.                                                  
        ------+-----------------+-------------------------------------------------------------------------------------------------------------
           02 | DRIVE_MODE_WE   |                                                                                                             
        ------+-----------------+-------------------------------------------------------------------------------------------------------------
        01:00 | DRIVE_MODE      | Determines the LIN Drive operating mode. DRIVE_MODE can be configured as follows.                           
              |                 | 0x0 : DRIVE OFF: No pulse width errors (PULSE_WIDTH_ERR field) are recorded for the associated pin and DAC  
              |                 | updates are inhibited. The DAC output remains in whatever state it was in before the pin was put in the     
              |                 | DRIVE OFF state.                                                                                            
              |                 | 0x1 : DRIVE PATTERN: The input pattern from the digital pin instrument is translated to LIN line levels at  
              |                 | the output of the DAC.  Any pulse width error that occurs while in this mode is recorded in the             
              |                 | PULSE_WIDTH_ERR field.                                                                                      
              |                 | 0x2 : FORCE HIGH: LIN Drive DAC follows the value in register LDR_DAC_DRIVE_LVL_HI and does not follow the  
              |                 | pattern from the digital pin instrument. Pulse width errors are not recorded in the PULSE_WIDTH_ERR bit,    
              |                 | however, if the PULSE_WIDTH_ERR bit is already asserted high it will remain high when the pin is put in the 
              |                 | FORCE HIGH mode.                                                                                            
              |                 | 0x3: FORCE LOW: LIN Drive DAC follows the value in register LDR_DAC_DRIVE_LVL_LO and does not follow the    
              |                 | pattern from the digital pin instrument.  Pulse width errors are not recorded in the PULSE_WIDTH_ERR bit,   
              |                 | however, if the PULSE_WIDTH_ERR bit is already asserted high it will remain high when the pin is put in the 
              |                 | FORCE LOW mode.                                                                                             
        ------+-----------------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['LDR_DRIVE_MIN_PULSE_WIDTH']='''

    0x060C:    LDR_DRIVE_MIN_PULSE_WIDTH - Drive-path minimum pulse width

        The contents of this register drive minimum pulse width for inputs from the digital pin instrument.

        ------+--------+-------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                               
        ------+--------+-------------------------------------------------------------------------------------------
           07 | VAL_WE |                                                                                           
        ------+--------+-------------------------------------------------------------------------------------------
        06:00 | VAL    | The minimum pulse width specification for drive-path inputs from the digital pin          
              |        | instrument.  If a pulse on an input pin from the digital pin instrument is shorter than   
              |        | the minimum pulse width specification, then the corresponding MIN_PULSE_WIDTH_ERR bit in  
              |        | the LDR_DRIVE_CSR register is asserted high.                                              
              |        | IMPORTANT NOTE: Pulse width errors are only recorded for pins that are in the             
              |        | DRIVE_PATTERN mode (see LDR_DRIVE_CSR register).                                          
              |        | The minimum pulse width is specified in units of 20nsec.                                  
              |        | Minimum pulse settings of 1 to 128 are supported.  A value of 0 for VAL is interpreted as 
              |        | the max minimum pulse width setting of 128.                                               
        ------+--------+------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['LDR_RECEIVE_CSR']='''

    0x0608:    LDR_RECEIVE_CSR - Per-pin, receive control/status

        Per-pin LIN Drive/Receive pin configuration register.

        ------+----------------------+-------------------------------------------------------------------------------------------------------------
          Bit | Name                 | Description                                                                                                 
        ------+----------------------+-------------------------------------------------------------------------------------------------------------
           04 | HI_THRESHOLD_UNF_OVF | Asserted high when calculation of the logic 0 to logic 1 threshold using the contents                       
              |                      | of the associated LDR_VBUS_CENTER and LDR_VHYS registers results in overflow or underflow. This bit is      
              |                      | aggregated with the LO_THRESHOLD_UNF_OVF bit  and other pins' UNF_OVF bits as the RX_THRESHOLD_UNF_OVF bit  
              |                      | in the LDR_CSR register.  An overflow condition occurs when the result of calculating the absolute logic 0  
              |                      | to logic 1 threshold is greater than 32767 (i.e. greater than 15 bits).                                     
        ------+----------------------+-------------------------------------------------------------------------------------------------------------
           03 | LO_THRESHOLD_UNF_OVF | Asserted high when calculation of the logic 1 to logic 0 threshold using the contents                       
              |                      | of the associated LDR_VBUS_CENTER and LDR_VHYS registers results in overflow or underflow. This bit is      
              |                      | aggregated with the HI_THRESHOLD_UNF_OVF bit  and other pins' UNF_OVF bits as the RX_THRESHOLD_UNF_OVF bit  
              |                      | in the LDR_CSR register. An underflow condition occurs  when the result of calculating the logic 1 to logic 
              |                      | 0 threshold is less than 0.                                                                                 
        ------+----------------------+-------------------------------------------------------------------------------------------------------------
           02 | RECEIVE_MODE_WE      |                                                                                                             
        ------+----------------------+-------------------------------------------------------------------------------------------------------------
        01:00 | RECEIVE_MODE         | Determines the LIN receive operating mode. RECEIVE_MODE can be configured as follows.                       
              |                      | 0x0 : RECEIVE OFF: The receive pin connection back to the digital pin instrument is put in a tristate mode. 
              |                      | Any underflow/overflow errors associated with the receive threshold calculation using registers             
              |                      | LDR_RX_VBUS_CENTER and LDR_RX_VHYS will be reported in the LDR_RECEIVE_CSR register UNV_OVF bits.           
              |                      | 0x1 : RECEIVE PATTERN: LIN line voltage levels are translated to digital logic levels using the             
              |                      | LDR_RX_VBUS_CENTER and LDR_RX_VHYS register settings, and driven back to the digital pin instrument.        
              |                      | 0x2 : FORCE HIGH: The pin connecting back to the digital pin instrument is driven with a logic 1.           
              |                      | 0x3: FORCE LOW: The pin connecting back to the digital pin instrument is driven with a logic 0.             
              |                      | Note that in all cases, underflow/overflow errors associated with the receive threshold calculation using   
              |                      | registers LDR_RX_VBUS_CENTER and LDR_RX_VHYS will be reported in the LDR_RECEIVE_CSR register UNV_OVF bits. 
        ------+----------------------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['LDR_RX_VBUS_CENTER']='''

    0x0624:    LDR_RX_VBUS_CENTER - Per-pin, LIN receive mid-point level

        This is a resource-based, per-pin register.  Sets the LIN receive voltage level that is the mid-point between dominant and recessive voltage
        levels.

        ------+--------+------------------------------------------------------------------
          Bit | Name   | Description                                                      
        ------+--------+------------------------------------------------------------------
           14 | VAL_WE |                                                                  
        ------+--------+------------------------------------------------------------------
        13:00 | VAL    | 14-bit receive voltage level on the DUT pin that is the          
              |        | mid-point between dominant and recessive levels.  This value,    
              |        | adjusted by the value of the LDR_RX_VHYS register determines the 
              |        | logic 1 threshold when the current receiver output is a logic 0, 
              |        | and the logic 0 threshold when the current receiver output is a  
              |        | logic 1, as follows:                                             
              |        | Logic 1 threshold = VBUS_CENTER + VHYS/2                         
              |        | Logic 0 threshold = VBUS_CENTER - VHYS/2                         
        ------+--------+------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['LDR_RX_VHYS']='''

    0x0628:    LDR_RX_VHYS - Per-pin, LIN receive hysteresis

        This is a resource-based, per-pin register.  Sets the DUT LIN receive hysteresis value.

        ------+--------+----------------------------------------------------------------
          Bit | Name   | Description                                                    
        ------+--------+----------------------------------------------------------------
           14 | VAL_WE |                                                                
        ------+--------+----------------------------------------------------------------
        13:00 | VAL    | 14-bit receive voltage level hysteresis.  Together with the    
              |        | LDR_RX_VBUS_CENTER register value, this value determines the   
              |        | receive logic 1 threshold when the current receive level is a  
              |        | logic 0, and the logic 0 threshold when the current level is a 
              |        | logic 1, as follows:                                           
              |        | Logic 1 threshold = VBUS_CENTER + VHYS/2                       
              |        | Logic 0 threshold = VBUS_CENTER - VHYS/2                       
        ------+--------+---------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSRC_MSK']='''

    0x00F0:    RSRC_MSK - Resource Mask hydrant


        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        31:00 | DATA  | ResourceMask value, hydrant interface.  Each adjacent write then accesses the next 32 bit  
              |       | value. One bit enables one resource when this access mode is selected. This register has N 
              |       | locations where N=(MAXR>>5)+1                                                              
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSRC_MSK_P']='''

    0x00F4:    RSRC_MSK_P - Resource Mask Hydrant pointer


        ------+------------------+--------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                
        ------+------------------+--------------------------------------------------------------------------------------------
           21 | SBUS_LFSR_SPD_WE | WE [20:19]                                                                                 
        ------+------------------+--------------------------------------------------------------------------------------------
        20:19 | SBUS_LFSR_SPD    | 0= full speed, 1= half speed, 2= speed/4,  3= speed/8.                                     
        ------+------------------+--------------------------------------------------------------------------------------------
           18 | SBUS_LFSR_ERR    | This error is asserted when the value being written to SBUS_LFSR does not match            
              |                  | the LFSR value produced using the current value of SBUS_LFSR.                              
        ------+------------------+--------------------------------------------------------------------------------------------
        17:08 | MAXR             | Max Resource Number set by slave segbus port                                               
        ------+------------------+--------------------------------------------------------------------------------------------
           07 | CLR              | Resets the RSRC_MSK to 0 in all bits                                                       
        ------+------------------+--------------------------------------------------------------------------------------------
           06 | ADR_WE           |                                                                                            
        ------+------------------+--------------------------------------------------------------------------------------------
        05:00 | ADR              | Pointer to next 32bit section to access from ResourceHydrData register.  Auto-incs on each 
              |                  | access to RSRC_MSK                                                                         
        ------+------------------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SBSLV_REV']='''

    0x1FFC:    SBSLV_REV - Seg Bus Slave Revision number

        Seg Bus Slave module is a common IP across all native instruments. The revision used in the build is read back from this register.

        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        23:16 | MAJOR | Major version number 
        ------+-------+----------------------
        15:08 | MINOR | Minor version number 
        ------+-------+----------------------
        07:00 | REV   | Revision number      
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['SBUS_CTL']='''

    0x0010:    SBUS_CTL - SegBus Interface: ResourceSize, Timeout value, LinkCal.


        ------+-----------+--------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                      
        ------+-----------+--------------------------------------------------------------------------------------------------
           31 | RST       | 1 = Issue link reset to SegBus interface                                                         
              |           | A: generates an asynchronous reset to CPIn transmit and receive path fifos                       
              |           | B: sends a RST_CMD on the segbus output to the segbus slave module in the receiver device. Slave 
              |           | issues bus_reset signal.                                                                         
              |           | C: Clears SBUS_STAT.SB_ERR, SBUS_STAT.SB_TO and on the trailing edge, SBUS_STAT.SB_OFF which     
              |           | re-enables segbus read/write operations.                                                         
              |           | Note this should be followed by a TAGDELAY and 1us delay to ensure the operation occurred before 
              |           | normal register access to the slave device.                                                      
        ------+-----------+--------------------------------------------------------------------------------------------------
           15 | ST_DSQ_WE |                                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
           14 | ST_DSQ    | Stall data sequencer by masking requests to the segment command queue. Does not prevent          
              |           | data sequencer from timing out and unlatched events may be missed if occurring while data        
              |           | sequencer is stalled.                                                                            
        ------+-----------+--------------------------------------------------------------------------------------------------
           13 | ST_STP_WE |                                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
           12 | ST_STP    | Stall status poller by masking requests to the segment command queue. SEG_STATU                  
              |           | Control bits - 31:0                                                                              
              |           | and SEG_STATL[31:16] are not updated while status poller is stalled                              
        ------+-----------+--------------------------------------------------------------------------------------------------
           10 | EEVL_WE   |                                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
        09:08 | EEVL      | Enables EventLink in SegBus interface.    0,3 = Event Link disabled.                             
              |           | 1 = EventLink enabled expecting event plus fail interface.                                       
              |           | 2 = EventLink enabled expecting event interface.                                                 
        ------+-----------+--------------------------------------------------------------------------------------------------
           07 | TMO_WE    |                                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
        06:00 | TMO       | Timeout value for SegBus read-back and/or any transactions, in 1ms increments. Max = 127         
              |           | ms. When the timeout value is zero, timeout occurs in 1ms.                                       
        ------+-----------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SBUS_LFSR']='''

    0x00E8:    SBUS_LFSR - Segbus LFSR test register

        This register is not in CPIn but the instrument.

        ------+-------+------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                    
        ------+-------+------------------------------------------------------------------------------------------------
        31:00 | SEED  | Current value for the 32-bit LFSR represented by the polynomial 2**(32) + 2**(22) + 2**(2)     
              |       | + 2**(1) + 1. Bit 0 is the LSB. :Reading this register causes it to advance to the next number 
              |       | in the sequence. Writing to this register updates the SEED and generates an error if the write 
              |       | value does not equal the next value in the sequence. See RSRC_MSK_P for the latched error bit. 
        ------+-------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SBUS_LFSRU']='''

    0x00EC:    SBUS_LFSRU - Segbus LFSR upper test register

        This register is not in CPIn but the instrument. This address decodes to SBUS_LFSR register to allow for the possibility of a 64-bit split
        transaction.

        ------+-------+------------------------------
          Bit | Name  | Description                  
        ------+-------+------------------------------
        31:00 | SEED  | See SBUS_LFSR for definition 
        ------+-------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['SBUS_STAT']='''

    0x0014:    SBUS_STAT - SegBus Interface Information, Speed readback


        ------+----------+--------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                      
        ------+----------+--------------------------------------------------------------------------------------------------
        19:16 | CMQ_ST   | State of the command queue read state machine when SB_TO was asserted.                           
        ------+----------+--------------------------------------------------------------------------------------------------
           11 | REF      | 1: Clk50ref 0:clk100 reference clock, based on tie off input pin                                 
        ------+----------+--------------------------------------------------------------------------------------------------
           10 | RATE     | 1: 100Mhz 0:50MHz clock, based on tie off input pin                                              
        ------+----------+--------------------------------------------------------------------------------------------------
           06 | RD_TO    | A CPU read exceeded the value programmed into SEG0_CTL.TMO. Invalid data may have been           
              |          | received.                                                                                        
        ------+----------+--------------------------------------------------------------------------------------------------
           05 | SB_ERR   | Segbus error command received. This error also sets SB_OFF, turning off the segbus until         
              |          | a one is written to SBUS_CTL.RST. This error is latched in the segbus interface and cleared by   
              |          | SBUS_CTL.RST                                                                                     
        ------+----------+--------------------------------------------------------------------------------------------------
           04 | SB_HLD   | Segbus hold signal is asserted                                                                   
        ------+----------+--------------------------------------------------------------------------------------------------
           03 | P0_TO    | Timeout during a CPIN internal page 0 read or write occurred. Should this occur, an              
              |          | internal timeout signal is generated that forces logic to ignore module ready signals until the  
              |          | entry stalled in the Segment Command Queue has been released. Writes that would otherwise stall  
              |          | may be dropped and pending reads may return zero data. The internal timeout automatically resets 
              |          | after the stall condition has been flushed, allowing software to regain access page 0 registers. 
        ------+----------+--------------------------------------------------------------------------------------------------
           02 | SB_TO    | The command queue timed out waiting for SB_HLD to be de-asserted or for the segbus to            
              |          | return read data.  SB_OFF is asserted when a segbus timeout condition occurs and reset by        
              |          | SBUS_CTL.RST.                                                                                    
        ------+----------+--------------------------------------------------------------------------------------------------
           01 | LFSR_ERR | This error is asserted when the value being written to SEG_LFSR does not match the               
              |          | LFSR value produced using the current value of SEG_LFSR.                                         
        ------+----------+--------------------------------------------------------------------------------------------------
           00 | SB_OFF   | Segment bus is turned off due to SB_ERR or SB_TO asserted. Register writes to segbus are         
              |          | disabled and reads return 0 when SB_OFF is asserted.  Cleared by the trailing edge of            
              |          | SBUS_CTL.RST.                                                                                    
        ------+----------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SEG_DIAG']='''

    0x0000:    SEG_DIAG - FieldNames: B0, B1, B2, B3


        ------+-------+---------------------------------------------
          Bit | Name  | Description                                 
        ------+-------+---------------------------------------------
        31:24 | B3    | Data                                        
        ------+-------+---------------------------------------------
        23:16 | B2    | Data                                        
        ------+-------+---------------------------------------------
        15:08 | B1    | Data                                        
        ------+-------+---------------------------------------------
        07:04 | N1    | Data                                        
        ------+-------+---------------------------------------------
        03:00 | N0    | When read, this field gets incremented by 1 
        ------+-------+--------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SEG_LFSR']='''

    0x0018:    SEG_LFSR - Segment Linear Feedback Shift Register


        ------+-------+------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                    
        ------+-------+------------------------------------------------------------------------------------------------
        31:00 | SEED  | Current value for the 32-bit LFSR represented by the polynomial 2**(32) + 2**(22) + 2**(2)     
              |       | + 2**(1) + 1. Bit 0 is the LSB. :Reading this register causes it to advance to the next number 
              |       | in the sequence. Writing to this register updates the SEED and generates an error if the write 
              |       | value does not equal the next value in the sequence. See SBUS_STAT for the latched error bit.  
        ------+-------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SEG_LFSRU']='''

    0x001C:    SEG_LFSRU - Segment LFSR Upper (logically mapped to SEG_LFSR)


        ------+-------+-----------------------------------------------------------------------------
          Bit | Name  | Description                                                                 
        ------+-------+-----------------------------------------------------------------------------
        31:00 | SEED  | This address is logically mapped to SEG_LFSR. See SEG_LFSR for description. 
        ------+-------+----------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SEG_STATL']='''

    0x0008:    SEG_STATL - Segment Status (lower 32-bits)

        SegmentStatus bits are mirrored to the Segment 0 interrupt and status logic once per rtc_tick. SegStat bits must be organized so bits that
        come from a single module are contained within a single byte to guarantee they are mirrored to segment 0 on the same transfer. SegmentStatus
        register updates to Segment 0 are disabled from the time the Status Register read data returns until the Tag is updated at the end of
        PollerBits updates for the specified register.
        Reading the SegmentStatus registers through the page 0 interface return the current value and may include partial updates of the PollerBits
        field. For this reason, software should avoid having PollerBits generated from a single status register in both SegmentStatus registers and
        should process the busy bit last to insure other bits are seen before or at the same time.

        ------+----------+-----------------------------------------------------------------------------------
          Bit | Name     | Description                                                                       
        ------+----------+-----------------------------------------------------------------------------------
        31:16 | PBITS    | Least significant status bits from the Status Poller                              
        ------+----------+-----------------------------------------------------------------------------------
           15 | STL_STP  | Status poller accesses are being stalled at the command queue.                    
        ------+----------+-----------------------------------------------------------------------------------
           14 | STL_DSQ  | Data sequencer accesses are being stalled at the command queue.                   
        ------+----------+-----------------------------------------------------------------------------------
           13 | DMA_ERR  | Dma operation error detected                                                      
        ------+----------+-----------------------------------------------------------------------------------
           12 | DMA_BUSY | Dma operation in progress                                                         
        ------+----------+-----------------------------------------------------------------------------------
           11 | STP_ERR  | Status Poller Error condition                                                     
        ------+----------+-----------------------------------------------------------------------------------
           10 | STP_BUSY | Status Poller Busy flag                                                           
        ------+----------+-----------------------------------------------------------------------------------
           09 | SEG_ERR  | Non-segbus segment error detected. SEG_ERR is the OR of SBUS_STAT.P0_TO and RD_TO 
        ------+----------+-----------------------------------------------------------------------------------
           08 | SGB_OFF  | Segbus is turned off due to SBUS_STAT.SB_ERR or SB_TO asserted                    
        ------+----------+-----------------------------------------------------------------------------------
           03 | DSQ_ERR  | Data Sequencer Error condition                                                    
        ------+----------+-----------------------------------------------------------------------------------
           02 | DSQ_BUSY | Data Sequencer Busy flag                                                          
        ------+----------+-----------------------------------------------------------------------------------
           01 | MF_DATA  | Measurement FIFO has data                                                         
        ------+----------+-----------------------------------------------------------------------------------
           00 | DAC_NZ   | The Delay field of the TagDelay register is zero                                  
        ------+----------+----------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SEG_STATU']='''

    0x000C:    SEG_STATU - Segment Status (upper 32-bits)


        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        31:24 | TAG   | Latest tag value status bits are valid for.         
              |       | Updated from TagDelay register value.               
        ------+-------+-----------------------------------------------------
        23:00 | PBITS | Most significant status bits from the Status Poller 
        ------+-------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SPI_CSR']='''

    0x0080:    SPI_CSR - SPI Control, Config and Status

        Configure SPI operation, selecting bit speed and port.
        Changes to the SPI_CSR while SPI_WR operations or SPI_RD_DMA operations are active will produce undefined results.

        ------+------------+------------------------------------------------------------------------------
          Bit | Name       | Description                                                                  
        ------+------------+------------------------------------------------------------------------------
           31 | BUSY       | Controller is busy                                                           
        ------+------------+------------------------------------------------------------------------------
        26:24 | SM         | Current state of SPI State Machine                                           
              |            | 000: Idle state                                                              
              |            | Non-Zero: Not Idle State                                                     
        ------+------------+------------------------------------------------------------------------------
        23:22 | RD_PTR     | Current state of SPI read pointer                                            
        ------+------------+------------------------------------------------------------------------------
           17 | RD_ERR     | A SPI RD register write occurred while the SM was busy. Write a one to clear 
        ------+------------+------------------------------------------------------------------------------
           16 | WR_ERR     | A CSR write occurred while the SM was busy. Write a one to clear             
        ------+------------+------------------------------------------------------------------------------
           15 | SFL_WE     | WE [14]                                                                      
        ------+------------+------------------------------------------------------------------------------
           14 | SFL_SEL    | Serial Flash Load access. Overrides SPI device 2 when enabled                
        ------+------------+------------------------------------------------------------------------------
           11 | MODE_WE    |                                                                              
        ------+------------+------------------------------------------------------------------------------
        10:09 | MODE       | CPOL, CPHA                                                                   
              |            | 00 = Mode 0                                                                  
              |            | 01 = Mode 1 (Same as mode 3 but with inverted clock)                         
              |            | 10 = Mode 2 (Same as mode 0 but with inverted clock)                         
              |            | 11= Mode 3                                                                   
        ------+------------+------------------------------------------------------------------------------
           08 | GLBL_WE    | WE [7]                                                                       
        ------+------------+------------------------------------------------------------------------------
           07 | GLBL_OE    | Global tri-state of SPI bus (weak pull-up)                                   
        ------+------------+------------------------------------------------------------------------------
           06 | PORT_WE    |                                                                              
        ------+------------+------------------------------------------------------------------------------
        05:04 | PORT       | Select SPI port for operation.                                               
              |            | 0 = No Device selected (Puts device in Loopback mode)                        
              |            | 1 = Device 0 (cs0) selected.                                                 
              |            | 2 = Device 1 (cs1) selected.                                                 
              |            | 3 = Device 2 (cs2) selected                                                  
        ------+------------+------------------------------------------------------------------------------
           03 | HALF_SPEED | If this bit is set, run the speed selections at half rate IE SPEED:          
              |            | 0 = 5 MHz (5.2 MHz)                                                          
              |            | 1 = 10 MHz (10.42 MHz)                                                       
              |            | 2 = 15 MHz (15.625 MHz)                                                      
              |            | 3 = 4 MHz ( 3.9 MHz)                                                         
              |            | This bit is controlled by the SPEED_WE                                       
        ------+------------+------------------------------------------------------------------------------
           02 | SPEED_WE   |                                                                              
        ------+------------+------------------------------------------------------------------------------
        01:00 | SPEED      | 0 = 10 MHz operation. (10.42 MHz)                                            
              |            | 1 = 20 MHz operation  (20.83 MHz)                                            
              |            | 2 = 30 MHz operation (31.25MHz)                                              
              |            | 3 = 8   MHz operation (7.8 MHz)                                              
        ------+------------+------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SPI_RD']='''

    0x008C:    SPI_RD - SPI Read port. Performs 1, 2 or 3 byte shifts in as a result of the SPI_WR

        Write operations are flow controlled. Read, reads shifted in bit from prior write operation.

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        31:00 | DAT   | Data shifted in from SPI_WR command.  Data shifts in the LSB of the current byte pointed to 
              |       | by the read pointer.                                                                        
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SPI_RD_DMA']='''

    0x0088:    SPI_RD_DMA - SPI DMA Read port. Performs 32-bit shift and returns data. Can transfer 512 bytes

        Read operation is flow-controlled, performing a 32 bit shift operation on the selected SPI device.  X's are shifted out while the readbits are
        collected for return.

        ------+-------+------------------------
          Bit | Name  | Description            
        ------+-------+------------------------
        31:00 | DAT   | 32-bit read-back data. 
        ------+-------+------------------------ 
'''

#################################################################################
registry['help']['reg']['SPI_WR']='''

    0x0084:    SPI_WR - SPI Wr port. Performs 0 ... 3 byte writes per access. Input data is shifted in

        Write operations are flow controlled. Read, reads shifted in bit from prior write operation.

        ------+----------+--------------------------------------------------------------------
          Bit | Name     | Description                                                        
        ------+----------+--------------------------------------------------------------------
           27 | RD_RST   | Resets the read data byte pointer to 0                             
        ------+----------+--------------------------------------------------------------------
           26 | CS       | Chip select value tied to selected device CS. 1=active, 0=inactive 
        ------+----------+--------------------------------------------------------------------
        25:24 | SHFT_CNT | 0= no shift.  1to3 = shift data as instructed.                     
        ------+----------+--------------------------------------------------------------------
        23:16 | BYTE2    | Last byte to shift out (only if SHIFT_CNT == 3)                    
        ------+----------+--------------------------------------------------------------------
        15:08 | BYTE1    | Second byte to shift out ( if SHIFT_CNT > 1)                       
        ------+----------+--------------------------------------------------------------------
        07:00 | BYTE0    | First byte to shift out (if SHIFT_CNT > 0)                         
        ------+----------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['STATUS']='''

    0x0100:    STATUS - Global status register

        This register provides global indicators of status.

        ------+--------------------+--------------------------------------------------------------------------------------------------------------
          Bit | Name               | Description                                                                                                  
        ------+--------------------+--------------------------------------------------------------------------------------------------------------
           07 | WFMS_ADC_FRAME_ERR | Asserted high when the WFMS FPGA frame clock is not aligned with the WFMS ADC frame                          
              |                    | clock for either ADC bank A or bank B.  Deasserted low when the frame clocks are aligned.                    
              |                    | WFMS_ADC_FRAME_ERR is the logical OR of the FRAME_ERR bits of registers WF_ADC_TRAIN_A and WF_ADC_TRAIN_B.   
        ------+--------------------+--------------------------------------------------------------------------------------------------------------
           06 | I_AM_SEG1          | This bit is asserted high if this Chez FPGA is located on segment 1.  If the Chez FPGA is on                 
              |                    | segment 2, 3, or 4, then this bit is deasserted low.                                                         
        ------+--------------------+--------------------------------------------------------------------------------------------------------------
           05 | SW_BUSY            | Asserted high when an attempt is made to change one or more DUT pin subsystem connections by                 
              |                    | writing the SW_DUT_CONNECT  register. Deasserted when all associated switch connect/disconnect operations    
              |                    | are complete and associated settling times elapsed.  This SW_BUSY bit is the logical OR of the BUSY bits in  
              |                    | the SW_DUT_CONNECT registers.                                                                                
        ------+--------------------+--------------------------------------------------------------------------------------------------------------
           04 | TD_DBUSY           | Asserted high when any transient detect TD_DAC_REF register is written and deasserted low when the           
              |                    | transient detect settling time has elapsed.  Also asserted high when the TD_CSR register RESTORE_DAC bit is  
              |                    | written with a 1 and deasserted low when the DAC restore operation is complete. This bit is the logical OR   
              |                    | of the TD_CSR register DBUSY and RBUSY bits in the TD_CSR register.                                          
        ------+--------------------+--------------------------------------------------------------------------------------------------------------
           03 | TRANSIENT_DETECTED | Asserted high to indicate that a DUT transient has been detected on one or more DUT                          
              |                    | pins.  This is a mirror of the TRANSIENT_DETECT bit in the TD_CSR register. This bit is low if no transients 
              |                    | have been detected and high if transients have been detected on one or more DUT pins.                        
        ------+--------------------+--------------------------------------------------------------------------------------------------------------
           02 | LIN_BUSY           | Asserted high to indicate that the LIN Drive/Receive subsystem is busy either updating the LIN               
              |                    | drive DAC or completing Switch Control subsystem operations in response to a change made to the              
              |                    | LDR_DRIVE_CSR register DRIVE_MODE field.  The LIN_BUSY bit is the logical OR of the LDR_CSR register         
              |                    | DRIVE_BUSY and DBUSY bits.                                                                                   
        ------+--------------------+--------------------------------------------------------------------------------------------------------------
           01 | BDMS_BUSY          | Asserted high to indicate that the BDMS on one or more of the four segments on a ChezPin                     
              |                    | instrument board is currently busy with a DAC update, a single-shot measurement, or a stepped breakdown      
              |                    | measurement sequence.  This is the logical OR of the BD_CSR register SBUSY, PBUSY, DBUSY, CBUSY, and IBUSY   
              |                    | bits on all four instrument segments. 0 : BDMS is not busy 1 : BDMS is busy.                                 
        ------+--------------------+--------------------------------------------------------------------------------------------------------------
           00 | WFMS_BUSY          | Asserted high to indicate that the WFMS is currently busy either performing a fractional PLL                 
              |                    | programming or read operation, waveform capture operation, or post-processing operation.  The WFMS_BUSY bit  
              |                    | is the logical OR of the WF_CSR register WFC_BUSY, POST_PROC_BUSY, ADC_CLK_BUSY, I2C_BUSY, and SPI_BUSY      
              |                    | bits.                                                                                                        
        ------+--------------------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['STP_CSR']='''

    0x0058:    STP_CSR - StatusPoller control/status register


        ------+--------+--------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                
        ------+--------+--------------------------------------------------------------------------------------------
        23:16 | CPOS   | This reflects the current position of the Sequencer in Instruction Table at the time       
              |        | the register data was latched                                                              
        ------+--------+--------------------------------------------------------------------------------------------
           15 | BSY    | Reads one when the status poller is busy. Page0 access to SP Imem is enabled when SP_ENA   
              |        | and SP_BUSY are both zero.                                                                 
        ------+--------+--------------------------------------------------------------------------------------------
           14 | RD_ERR | Set to one if a status poller read request is returned with rdr_err set.  Writing a        
              |        | one to this location resets the error bit.                                                 
        ------+--------+--------------------------------------------------------------------------------------------
           13 | P0_ERR | Set to one if a segment read or write to the Inst Ram occurs while the status poller       
              |        | is enabled. Writing a one to this location resets the error bit.                           
        ------+--------+--------------------------------------------------------------------------------------------
           12 | SQ_ERR | Error is set to one when a sequence error is detected. Writing a 1 to this location        
              |        | resets the error bit                                                                       
        ------+--------+--------------------------------------------------------------------------------------------
           11 | EN_WE  |                                                                                            
        ------+--------+--------------------------------------------------------------------------------------------
           10 | EN     | Read is state.  Write 1 to activate polling on TableSize Elements.  Write 0 to turn off    
              |        | polling. Polling is not disabled until both the EN and the BSY bits are cleared.           
        ------+--------+--------------------------------------------------------------------------------------------
           08 | TSZ_WE |                                                                                            
        ------+--------+--------------------------------------------------------------------------------------------
        07:00 | TSZ    | Number of elements in the instruction table.  Can be dynamically changed to support        
              |        | levels of register polling. Table size will not change until complete loop occurs with the 
              |        | previous table size.                                                                       
        ------+--------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['STP_INSTR']='''

    0x0050:    STP_INSTR - None


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        31:00 | DAT   | Data port for accessing the Status Poller Instruction Memory. Cannot be read or written     
              |       | while the Status Poller is enabled. When ADR is even, bits [31:0] are returned. When ADR is 
              |       | odd, bits [35:32] are returned.                                                             
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['STP_INSTR_P']='''

    0x0054:    STP_INSTR_P - None


        ------+-------+---------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                           
        ------+-------+---------------------------------------------------------------------------------------
        08:00 | ADR   | Dword pointer used to address the Status Poller Instruction Memory. Incremented after 
              |       | each read from or write to STP_INSTR.                                                 
        ------+-------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SW_CAN_RCLOAD']='''

    0x0508:    SW_CAN_RCLOAD - Per-pin, CAN load configuration

        This resource-based, per-pin register specifies the CAN RC load configuration.
        IMPORTANT NOTE: Switches for a given load configuration are closed only when the associated SW_DUT_CONNECT register bits are asserted high and
        opened only when the SW_DUT_CONNECT register bits are deasserted low.
        IMPORTANT NOTE: DUT pins are treated as differential pairs for CAN loads. Writing the SW_CAN_RCLOAD register for one pin in a pair will
        automatically be applied to the other pin in the pair.  For example, writing SW_CAN_RCLOAD for DUT pin 1 will cause the same configuration to be
        used for DUT pin 2.  DUT pin pairs are pins 1 and 2, pins 3 and 4, pins 5 and 6, etc.

        ------+--------------+--------------------------------------------
          Bit | Name         | Description                                
        ------+--------------+--------------------------------------------
           06 | CAN_CLOAD_WE |                                            
        ------+--------------+--------------------------------------------
        05:04 | CAN_CLOAD    | Specifies the capacitive CAN load setting. 
              |              | [5:4] = 0x0 : No capacitive load           
              |              | [5:4] = 0x1 : 100pF load selection         
              |              | [5:4] = 0x2 : reserved                     
              |              | [5:4] = 0x3 : reserved                     
        ------+--------------+--------------------------------------------
           02 | CAN_RLOAD_WE |                                            
        ------+--------------+--------------------------------------------
        01:00 | CAN_RLOAD    | Specifies the resisitive CAN load setting. 
              |              | [1:0] = 0x0 : No resistive load            
              |              | [1:0] = 0x1 : 45 ohm load selection        
              |              | [1:0] = 0x2 : 60 ohm load selection        
              |              | [1:0] = 0x3 : reserved                     
        ------+--------------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SW_CLAMP_CTRL']='''

    0x0520:    SW_CLAMP_CTRL - Clamp switch control

        Clamp switch control register.

        ------+---------------+-------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                           
        ------+---------------+-------------------------------------------------------------------------------------------------------
           01 | CLAMP_6_8V_WE |                                                                                                       
        ------+---------------+-------------------------------------------------------------------------------------------------------
           00 | CLAMP_6_8V    | 6.8V clamp enable. Writing a logic 1 to this bit enables the 6.8V clamp.  This bit is                 
              |               | exactly the same as the CLAMP_6_8V bit in the DBG_CALSW_STATE register.  The CLAMP_6_8V bit in        
              |               | DBG_CALSW_STATE register and the CLAMP_6_8V bit in the SW_CLAMP_CTRL register always contain the same 
              |               | value.                                                                                                
        ------+---------------+------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SW_DUT_CONNECT']='''

    0x0500:    SW_DUT_CONNECT - Per-pin, DUT pin connect/disconnect

        This resource-based, per-pin register is used to connect or disconnect DUT pins from the different subsystems on the Chez Pin instrument.

        ------+-------------------+-------------------------------------------------------------------------------------------------------------
          Bit | Name              | Description                                                                                                 
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           31 | BUSY              | Asserted high if a connect or disconnect operation is in-progress and has not yet complete.                 
              |                   | Deasserted low when no connect or disconnect operation is in-progress.                                      
              |                   | Note that this BUSY bit is also asserted high when CAN or LIN loads are connected and switch transitions    
              |                   | related to a write to register SW_LIN_RCLOAD or register SW_CAN_RCLOAD are in progress.                     
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           30 | INVALID           | Asserted high when the DBG_CHSW_STATE register is written. Deasserted low when bits  of this                
              |                   | Control bits - 17:0                                                                                         
              |                   | register are written and the switch states are updated to reflect the resulting new switch configuration.   
              |                   | Cleared when a single write operation to this register clears ALL subsystem connect bits (bits 17:0), i.e., 
              |                   | a write of 0x2aaaa will clear the INVALID bit and open all associated DUT pin switches.                     
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           17 | DUT_SAFE_WE       |                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           16 | DUT_SAFE          | Write to a 1 to enable the DUT Safe path. Write to 0 to disconnect.  DUT Safe mode is only                  
              |                   | implemented when no other subsystems are connected to the DUT pin.                                          
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           15 | MATRIX_DC_WE      |                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           14 | MATRIX_DC         | Write to a 1 to connect the DC Pass Through path. Write to 0 to disconnect.                                 
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           13 | MATRIX_DIGITAL_WE |                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           12 | MATRIX_DIGITAL    | Write to a 1 to connect the DIGITAL Pass Through path. Write to 0 to disconnect.                            
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           11 | DIGITAL_CAN_WE    |                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           10 | DIGITAL_CAN       | Write to a 1 to connect the CAN Loads subsystem. Write to 0 to disconnect.  For CAN loads DUT               
              |                   | pins are treated in differential pairs. Setting or clearing the DIGITAL_CAN bit for one pin in the pair     
              |                   | will automatically do the same to the associated pin in the pair.  DUT pin pairs are pins 1 and 2, pins 3   
              |                   | and 4, pins 5 and 6, etc.                                                                                   
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           09 | DIGITAL_LIN_WE    |                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           08 | DIGITAL_LIN       | Write to a 1 to connect the DIGITAL LIN Driver and LIN Loads subsystem. Write to 0 to                       
              |                   | disconnect.                                                                                                 
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           07 | TMU_WFMS_WE       |                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           06 | TMU_WFMS          | Write to a 1 to connect the Waveform Measurement system. Write to a 0 to disconnect.                        
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           05 | VI_DISCHARGE_WE   |                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           04 | VI_DISCHARGE      | Write to a 1 to connect the Discharge subsystem. Write to 0 to disconnect.                                  
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           03 | VI_TRANSIENT_WE   |                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           02 | VI_TRANSIENT      | Write to a 1 to connect the Transient Detect subsystem. Write to 0 to disconnect.                           
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           01 | VI_BDMS_WE        |                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------
           00 | VI_BDMS           | Write to a 1 to connect the BDMS subsystem. Write to 0 to disconnect.                                       
        ------+-------------------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SW_LIN_RCLOAD']='''

    0x0504:    SW_LIN_RCLOAD - Per-pin, LIN load configuration

        This resource-based, per-pin register specifies the LIN RC load configuration when the LIN Driver subsystem is connected to the DUT pin.
        IMPORTANT NOTE: Switches for a given load configuration are closed only when the associated SW_DUT_CONNECT register bits are asserted high and
        opened only when the SW_DUT_CONNECT register bits are deasserted low.

        ------+--------------+--------------------------------------------
          Bit | Name         | Description                                
        ------+--------------+--------------------------------------------
           06 | LIN_CLOAD_WE |                                            
        ------+--------------+--------------------------------------------
        05:04 | LIN_CLOAD    | Specifies the capacitive LIN load setting. 
              |              | [5:4] = 0x0 : 1nF load selection           
              |              | [5:4] = 0x1 : 10nF load selection          
              |              | [5:4] = 0x2 : reserved                     
              |              | [5:4] = 0x3 : reserved                     
        ------+--------------+--------------------------------------------
           02 | LIN_RLOAD_WE |                                            
        ------+--------------+--------------------------------------------
        01:00 | LIN_RLOAD    | Specifies the resisitive LIN load setting. 
              |              | [1:0] = 0x0 : 500ohm load selection        
              |              | [1:0] = 0x1 : 1Kohm load selection         
              |              | [1:0] = 0x2 : reserved                     
              |              | [1:0] = 0x3 : reserved                     
        ------+--------------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SW_SETTLE_TIME']='''

    0x051C:    SW_SETTLE_TIME - Switch settling time hydrant

        Switch open/close settling time hydrant.
        IMPORTANT NOTE: THE CONTENTS OF THIS HYDRANT ARE INITIALIZED TO THE DEFAULT SWITCH OPEN CLOSE SETTLING TIMES AS SPECIFIED IN THE MAIN TEXT OF

        ------+-------+---------------------------------------------------------
          Bit | Name  | Description                                             
        ------+-------+---------------------------------------------------------
        31:00 | DATA  | Channel switch settling time values in units of 10usec. 
        ------+-------+--------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SW_SETTLE_TIME_P']='''

    0x0518:    SW_SETTLE_TIME_P - SW_SETTLE_TIME hydrant pointer

        This is the address pointer for the SW_SETTLE_TIME_P hydrant.

        ------+-------+----------------------------------------------------------
          Bit | Name  | Description                                              
        ------+-------+----------------------------------------------------------
        04:00 | ADR   | 5-bit address pointer for the the SW_SETTLE_TIME hydrant 
        ------+-------+---------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TAGDELAY']='''

    0x0004:    TAGDELAY - Tag and Delay Accum value


        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        31:24 | TAG   | DelayTag value from the output of the Segment I/O queue. It will be reflected in the             
              |       | SEG_STATU.Tag field after Status Poller completes one polling loop.                              
        ------+-------+--------------------------------------------------------------------------------------------------
        23:00 | DLY   | Delay to accumulate.  LSB = 500 ns                                                               
              |       | Write - If the Delay value is non-zero and greater than the current Delay accumulator value, the 
              |       | Delay value replaces the current Delay accumulator value. If the Delay value is zero, Delay is   
              |       | set to zero.                                                                                     
              |       | Read - The current Delay accumulator value is returned.                                          
              |       | SEG_STATL.DAC_NZ field  is set to one when the delay value is non-zero                           
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TD_CSR']='''

    0x0400:    TD_CSR - Control and status

        The global STATUS register TD_BUSY bit is asserted high when the TD_CSR register DBUSY bit is asserted high.
        The global STATUS register TRANSIENT_DETECTED bit is asserted high when the TD_CSR register TRANSIENT_DETECTED bit is asserted high.

        ------+--------------------+--------------------------------------------------------------------------------------------------------------
          Bit | Name               | Description                                                                                                  
        ------+--------------------+--------------------------------------------------------------------------------------------------------------
           04 | VCAL_DIS_WE        |                                                                                                              
        ------+--------------------+--------------------------------------------------------------------------------------------------------------
           03 | VCAL_DIS           | Set to 1 to disable Transient Detect DAC calibration. Clear to 0  to enable Transient Detect DAC             
              |                    | calibration.                                                                                                 
        ------+--------------------+--------------------------------------------------------------------------------------------------------------
           02 | RESTORE_DAC        | When this bit is written with a logic 1, the Chez firmware will first pulse the transient DAC                
              |                    | CLR_N pin to reset the device, and then transfer the contents of the per-pin TD_DAC_REF registers to DAC     
              |                    | device.  When this bit is written the DBUSY bit is asserted high.  When all DAC transfers are complete and   
              |                    | the DAC settling time has elapsed, the DBUSY bit is deasserted.  Also, after DAC device is cleared, when DAC 
              |                    | SPI transfers begin the DBUSY bit is asserted high.  When all DAC transfers are complete and the DAC         
              |                    | settling time has elapsed, the DBUSY bit is deasserted low.                                                  
        ------+--------------------+--------------------------------------------------------------------------------------------------------------
           01 | TRANSIENT_DETECTED | Asserted high when any of the TRANSIENT_DETECTED bits in the TD_TRANSIENT registers are                      
              |                    | asserted high.  Cleared only by clearing the corresponding TD_TRANSIENT register bits.  This bit is mirrored 
              |                    | in the STATUS register as the TRANSIENT_DETECTED bit. This bit is deasserted low if no DUT transients are    
              |                    | detected and asserted high if  DUT transients are detected on one or more pins                               
        ------+--------------------+--------------------------------------------------------------------------------------------------------------
           00 | DBUSY              | Asserted high when the transient DAC force voltage is updated by either writing TD_DAC_REF register          
              |                    | or the DBG_TD_DAC_WR register, or writing a 1 to the RESTORE_DAC bit.  Deasserted when the DAC force voltage 
              |                    | update is complete and the TD_ DAC_STIME interval has elapsed. This bit is mirrored in the STATUS register   
              |                    | as the TD_DBUSY bit.  0 : No DAC update in progress. 1 : DAC update in progress.                             
        ------+--------------------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TD_DAC_REF']='''

    0x0408:    TD_DAC_REF - Per-pin transient DAC ref voltage

        This is a resource-based, per-pin register.  The contents of this register specify the force voltage update for the comparator DAC device for
        the associated pin.  Writing to this register initiates programming of the associated transient detect DAC.  The TD_CSR register DBUSY bit is
        asserted high from when this register is written until the DAC force voltage has been updated and the DAC settling time, specified by the
        contents of the DT_DAC_STIME register, has elapsed.  No calibration correction is applied to the contents of this register before transferring
        to the actual DAC device.
        The VAL field supports voltages in the range -100V to +100V.

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | VAL   | 16-bit DAC force voltage value. A write to this            
              |       | register will initiate programming of the associated       
              |       | transient DAC.  The TD_CSR register DBUSY bit is asserted  
              |       | from when this register is written and deasserted when the 
              |       | settling time for the DAC has elapsed.                     
              |       | Note that writing this register initiates a SPI            
              |       | transaction with the DAC device.  While the SPI            
              |       | transaction is in progress, back pressure on the segbus    
              |       | interface will stall any read or write accesses to         
              |       | registers on the Transient Detect page until the SPI       
              |       | transaction is complete.  Any stalled read or write        
              |       | accesses will complete successful following the SPI        
              |       | transaction. Note that if a multi-resource write of all 16 
              |       | TD_DAC_REF registers is performed this will result in 16   
              |       | sequential SPI transactions meaning the segbus interface   
              |       | will block for approximately 32 usec.                      
              |       | IMPORTANT NOTE: The Linear Technology LTC2668 DAC device   
              |       | has a straight binary DAC code format.  The 2s complement  
              |       | number written to this register is translated to straight  
              |       | binary by inverting the MSB before transferring the code   
              |       | to the DAC device.                                         
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TD_DAC_STIME']='''

    0x040C:    TD_DAC_STIME - Transient DAC settling time

        Single-resource register.  Specifies the settling time for the transient DAC for writes to per-pin TD_DAC_REF registers or DBG_TD_DAC_WR
        registers.

        ------+--------+--------------------------------------
          Bit | Name   | Description                          
        ------+--------+--------------------------------------
           10 | VAL_WE |                                      
        ------+--------+--------------------------------------
        09:00 | VAL    | DAC settling time in units of 1usec. 
        ------+--------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TD_TRANSIENT']='''

    0x0404:    TD_TRANSIENT - Per-pin transient detect settings

        DUT transient detect control and status for DUT pins 0 - 15.

        ------+------------------------+-------------------------------------------------------------------------------------------------------------
          Bit | Name                   | Description                                                                                                 
        ------+------------------------+-------------------------------------------------------------------------------------------------------------
           10 | DBG_TRANS_LO_OCCURRED  | Current level of the latch that detects when the DUT pin voltage is less than the                           
              |                        | DAC reference voltage. If the DUT pin voltage is less than the DAC reference voltage, and DETECT_ENABLE is  
              |                        | a logic 1, then the DBG_TRANS_LO_OCCURRED bit is set to a 1.  Cleared back to zero only when the            
              |                        | TRANSIENT_DETECTED bit is written with a logic 1 or when a segbus reset occurs.  For debug only.  Not for   
              |                        | software use.                                                                                               
        ------+------------------------+-------------------------------------------------------------------------------------------------------------
           09 | DBG_TRANS_HI_OCCURRED  | Current level of the latch that detects when the DUT pin voltage is greater than the                        
              |                        | DAC reference voltage. If the DUT pin level is greater than the DAC reference voltage, and DETECT_ENABLE is 
              |                        | a logic 1, then the DBG_TRANS_HI_OCCURRED bit is set to a 1.  Cleared back to zero only when the            
              |                        | TRANSIENT_DETECTED bit is written with a logic 1, or when a segbus reset occurs.  For debug only.  Not for  
              |                        | software use.                                                                                               
        ------+------------------------+-------------------------------------------------------------------------------------------------------------
           08 | DBG_DAC_GT_DUT_CURRENT | Set to a logic 1 when the DUT level is less than the DAC reference level. Cleared                           
              |                        | to a logic 0 when the DUT level is greater than the DAC reference level.  For debug only.  Not for software 
              |                        | use.                                                                                                        
        ------+------------------------+-------------------------------------------------------------------------------------------------------------
           04 | TRANSIENT_DETECTED     | Transient detected. Deasserted low means no transient detected.  Asserted high means                        
              |                        | transient detected.  Cleared only on reset or by a CPU write of 1.  The transient detected is for the level 
              |                        | specified in the DETECT_LEVEL bit.  The DETECT_ENABLE bit in the DT_TRANSIENT register must be asserted     
              |                        | high before transients are detected for the TD_TRANSIENT pin.                                               
        ------+------------------------+-------------------------------------------------------------------------------------------------------------
           03 | DETECT_ENABLE_WE       |                                                                                                             
        ------+------------------------+-------------------------------------------------------------------------------------------------------------
           02 | DETECT_ENABLE          | Transient detect enabled for associated pin.                                                                
        ------+------------------------+-------------------------------------------------------------------------------------------------------------
           01 | DETECT_MODE_WE         |                                                                                                             
        ------+------------------------+-------------------------------------------------------------------------------------------------------------
           00 | DETECT_MODE            | Specifies whether the DUT level being greater than the DAC reference level or the DUT level                 
              |                        | being less than the DAC reference level will cause TRANSIENT_DETECTED to be set to a logic 1 when           
              |                        | DETECT_ENABLE is a logic 1:                                                                                 
              |                        | DETECT_MODE==0 : TRANSIENT_DETECTED set to a logic 1 when the DUT pin voltage level is greater than the DAC 
              |                        | reference level (and DETECT_ENABLE is a logic 1).                                                           
              |                        | DETECT_MODE==1 : TRANSIENT_DETECTED set to a logic 1 when the DUT pin level is less than the DAC reference  
              |                        | level and DETECT_ENABLE is a logic 1.                                                                       
        ------+------------------------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TD_VCAL_GAIN']='''

    0x041C:    TD_VCAL_GAIN - Per-pin, DAC voltage calibration gain

        The Transient Detect calibration arithmetic uses a first order polynomial, (offset + (gain*uncalibrated_value).  This register is used to
        specify the per-pin Transient Detect DAC calibration gain.  The gain is treated as an unsigned Q1.15 number during calibration.

        ------+--------+-------------------------------------
          Bit | Name   | Description                         
        ------+--------+-------------------------------------
           16 | VAL_WE |                                     
        ------+--------+-------------------------------------
        15:00 | VAL    | DAC calibration gain specification. 
        ------+--------+------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TD_VCAL_OFFSET']='''

    0x0418:    TD_VCAL_OFFSET - Per-pin, DAC voltage calibration offset

        The Transient Detect DAC calibration arithmetic uses a first order polynomial, (offset + (gain*uncalibrated_value). This per-pin register
        specifies the Transient Detect sample calibration offset.  The value of the offset is treated as a signed Q0.15 number during calibration.

        ------+--------+---------------------------------------------------------
          Bit | Name   | Description                                             
        ------+--------+---------------------------------------------------------
           16 | VAL_WE |                                                         
        ------+--------+---------------------------------------------------------
        15:00 | VAL    | DAC reference voltage calibration offset specification. 
        ------+--------+--------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_ADC_CLK_ALIGN_A']='''

    0x0284:    WF_ADC_CLK_ALIGN_A - ADC bank A clock edge alignment

        Returns the 7-bit output of the ADC clock alignment deserializer for ADC bank A. The 7-bit data in this register will be one of three patterns.
        A pattern of b0000000 indicates the ADC bit clock is not aligned with the FPGA bit clock and that the rising edge of the FPGA bit clock occurs
        during the stable low region of the ADC clock. A pattern of b1111111 indicates the ADC bit clock is not aligned with the FPGA bit clock and that
        the rising edge of the FPGA bit clock occurs during the stable high region of the ADC clock. A non-stable pattern of 1's and 0's indicates that
        the FPGA bit clock rising edge occurs in the jitter region around an ADC clock rising or falling edge.
        This register is used in conjunction with the WF_ADC_TRAIN_A register to perform ADC clock alignment.

        ------+-------+------------------------------------------------------------------
          Bit | Name  | Description                                                      
        ------+-------+------------------------------------------------------------------
        06:00 | VAL   | 7-bit data from the ADC bank A bit clock alignment deserializer. 
        ------+-------+------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['WF_ADC_CLK_ALIGN_B']='''

    0x0288:    WF_ADC_CLK_ALIGN_B - ADC bank B clock edge alignment

        Returns the 7-bit output of the ADC clock alignment deserializer for ADC bank B. The 7-bit data in this register will be one of three patterns.
        A pattern of b0000000 indicates the ADC bit clock is not aligned with the FPGA bit clock and that the rising edge of the FPGA bit clock occurs
        during the stable low region of the ADC clock. A pattern of b1111111 indicates the ADC bit clock is not aligned with the FPGA bit clock and that
        the rising edge of the FPGA bit clock occurs during the stable high region of the ADC clock. A non-stable pattern of 1's and 0's indicates that
        the FPGA bit clock rising edge occurs in the jitter region around an ADC clock rising or falling edge.
        This register is used in conjunction with the WF_ADC_TRAIN_B register to perform ADC clock alignment.

        ------+-------+------------------------------------------------------------------
          Bit | Name  | Description                                                      
        ------+-------+------------------------------------------------------------------
        06:00 | VAL   | 7-bit data from the ADC bank B bit clock alignment deserializer. 
        ------+-------+------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['WF_ADC_FRAME_ALIGN_A']='''

    0x028C:    WF_ADC_FRAME_ALIGN_A - ADC bank A frame alignment

        Returns the 14-bit output of the ADC frame alignment deserializer for ADC bank A. The 14-bit pattern in this register will be b11111110000000
        when frame clock alignment is complete.  Otherwise, the pattern will be some shifted version of b11111110000000.
        This register is used in conjunction with the WF_ADC_TRAIN_A register to perform ADC frame alignment.

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
        13:00 | VAL   | 14-bit data from the ADC bank A frame alignment deserializer. 
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_ADC_FRAME_ALIGN_B']='''

    0x0290:    WF_ADC_FRAME_ALIGN_B - ADC bank B frame alignment

        Returns the 14-bit output of the ADC frame alignment deserializer for ADC bank B. The 14-bit pattern in this register will be b11111110000000
        when frame clock alignment is complete.  Otherwise, the pattern will be some shifted version of b11111110000000.
        This register is used in conjunction with the WF_ADC_TRAIN_B register to perform ADC frame alignment.

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
        13:00 | VAL   | 14-bit data from the ADC bank B frame alignment deserializer. 
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_ADC_TRAIN_A']='''

    0x0294:    WF_ADC_TRAIN_A - WFMS ADC training register for ADC bank A

        This register is used in conjunction with registers WF_ADC_CLK_ALIGN_A and WF_ADC_FRAME_ALIGN_A to perform bit clock and frame alignment for ADC
        BANK A.

        ------+--------------------+--------------------------------------------------------------------------------------------------
          Bit | Name               | Description                                                                                      
        ------+--------------------+--------------------------------------------------------------------------------------------------
           17 | TRAIN_RST_DONE     | Cleared to a logic 0 when the TRAIN_RST bit is written. Set to a logic 1 when                    
              |                    | the reset operation is complete and the training interface is available for training operations. 
        ------+--------------------+--------------------------------------------------------------------------------------------------
           16 | TRAIN_RST          | Reset the ADC interface training settings for bit clock and align and frame align for            
              |                    | ADC bank A.  This reinitializes the frame delay value (FRAME_DLY_VAL) and clock delay value      
              |                    | (CLK_DLY_VAL) to 0 so that training can reinitialize them. Note that after writing the TRAIN_RST 
              |                    | bit, no training operation writes should be performed until the TRAIN_RST_DONE bit returns to a  
              |                    | logic 1.                                                                                         
        ------+--------------------+--------------------------------------------------------------------------------------------------
           15 | FRAME_ERR          | Asserted high when the FPGA frame clock is not aligned on a 14-bit word boundary,                
              |                    | i.e., when the contents of the WF_ADC_FRAME_ALIGN_A register is a pattern other than             
              |                    | b11111110000000.  Deasserted low when the WF_ADC_FRAME_ALIGN_A register contents are             
              |                    | b11111110000000. This bit is mirrored in the globale STATUS register as WFMS_ADC_FRAME_ERR.      
        ------+--------------------+--------------------------------------------------------------------------------------------------
        14:11 | FRAME_DLY_VAL      | Current number of increments that have been performed on the FPGA frame clock                    
              |                    | delay using the FRAME_DLY_INC bit.                                                               
        ------+--------------------+--------------------------------------------------------------------------------------------------
        10:06 | CLK_DLY_VAL        | Current number of increments that have been performed on the FPGA bit clock delay                
              |                    | using the CLK_DLY_INC and CLK_DLY_DEC bits.                                                      
        ------+--------------------+--------------------------------------------------------------------------------------------------
           05 | FRAME_DLY_INC_DONE | A write of a logic 1 to the FRAME_DLY_INC bit while FRAME_DLY_INC_RDY is a                       
              |                    | logic 1 will initiate an increment of the FPGA frame clock delay relative to the ADC frame       
              |                    | clock. A write of a logic 1 to the FRAME_DLY_INC bit while FRAME_DLY_INC_RDY is a logic 0 will   
              |                    | be ignored.                                                                                      
        ------+--------------------+--------------------------------------------------------------------------------------------------
           04 | FRAME_DLY_INC      | A write of a logic 1 to this bit will initiate an increment of //the FPGA frame                  
              |                    | clock delay relative to the ADC frame clock. When this bit is written, any further writes should 
              |                    | only be performed when the FRAME_DLY_INC_RDY bit returns to a logic 1 level.                     
        ------+--------------------+--------------------------------------------------------------------------------------------------
           03 | CLK_DLY_DEC_DONE   | A write of a logic 1 to the CLK_DLY_DEC bit while CLK_DLY_DEC_DONE is a logic                    
              |                    | 1 will initiate an decrement of the FPGA bit clock delay relative to the ADC bit clock. A write  
              |                    | of a logic 1 to the CLK_DLY_DEC bit while CLK_DLY_DEC_DONE is a logic 0 will be ignored. Also,   
              |                    | the actual clock delay change is guaranteed to take effect only when the CLK_DLY_DEC_DONE bit    
              |                    | returns to a logic 1 following a write to the CLK_DLY_DEC bit.                                   
        ------+--------------------+--------------------------------------------------------------------------------------------------
           02 | CLK_DLY_DEC        | A write of a logic 1 to this bit will initiate an decrement of the FPGA bit clock                
              |                    | delay relative to the ADC bit clock. When this bit is written, any further writes should only be 
              |                    | performed when the CLK_DLY_DEC_DONE bit returns to a logic 1 level.                              
        ------+--------------------+--------------------------------------------------------------------------------------------------
           01 | CLK_DLY_INC_DONE   | A write of a logic 1 to the CLK_DLY_INC bit while CLK_DLY_INC_DONE is a logic                    
              |                    | 1 will initiate an increment of the FPGA bit clock delay relative to the ADC bit clock. A write  
              |                    | of a logic 1 to the CLK_DLY_INC bit while CLK_DLY_INC_DONE is a logic 0 will be ignored. Also,   
              |                    | the actual clock delay change is guaranteed to take effect only when the CLK_DLY_INC_DONE bit    
              |                    | returns to a logic 1 following a write to the CLK_DLY_INC bit.                                   
        ------+--------------------+--------------------------------------------------------------------------------------------------
           00 | CLK_DLY_INC        | A write of a logic 1 to this bit will initiate an increment of the FPGA bit clock                
              |                    | delay relative to the ADC bit clock. When this bit is written, any further writes should only be 
              |                    | performed when the CLK_DLY_INC_DONE bit returns to a logic 1 level.                              
        ------+--------------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_ADC_TRAIN_B']='''

    0x0298:    WF_ADC_TRAIN_B - WFMS ADC training register for ADC bank B

        This register is used in conjunction with registers WF_ADC_CLK_ALIGN_B and WF_ADC_FRAME_ALIGN_B to perform bit clock and frame alignment for ADC
        BANK B.

        ------+--------------------+--------------------------------------------------------------------------------------------------
          Bit | Name               | Description                                                                                      
        ------+--------------------+--------------------------------------------------------------------------------------------------
           17 | TRAIN_RST_DONE     | Cleared to a logic 0 when the TRAIN_RST bit is written. Set to a logic 1 when                    
              |                    | the reset operation is complete and the training interface is available for training operations. 
        ------+--------------------+--------------------------------------------------------------------------------------------------
           16 | TRAIN_RST          | Reset the ADC interface training settings for bit clock and align and frame align for            
              |                    | ADC bank B.  This reinitializes the frame delay value (FRAME_DLY_VAL) and clock delay value      
              |                    | (CLK_DLY_VAL) to 0 so that training can reinitialize them. Note that after writing the TRAIN_RST 
              |                    | bit, no training operation writes should be performed until the TRAIN_RST_DONE bit returns to a  
              |                    | logic 1.                                                                                         
        ------+--------------------+--------------------------------------------------------------------------------------------------
           15 | FRAME_ERR          | Asserted high when the FPGA frame clock is not aligned on a 14-bit word boundary,                
              |                    | i.e., when the contents of the WF_ADC_FRAME_ALIGN_B register is a pattern other than             
              |                    | b11111110000000.  Deasserted low when the WF_ADC_FRAME_ALIGN_B register contents are             
              |                    | b11111110000000. This bit is mirrored in the global STATUS register as WFMS_ADC_FRAME_ERR.       
        ------+--------------------+--------------------------------------------------------------------------------------------------
        14:11 | FRAME_DLY_VAL      | Current number of increments that have been performed on the FPGA frame clock                    
              |                    | delay using the FRAME_DLY_INC bit.                                                               
        ------+--------------------+--------------------------------------------------------------------------------------------------
        10:06 | CLK_DLY_VAL        | Current number of increments that have been performed on the FPGA bit clock delay                
              |                    | using the CLK_DLY_INC and CLK_DLY_DEC bits.                                                      
        ------+--------------------+--------------------------------------------------------------------------------------------------
           05 | FRAME_DLY_INC_DONE | A write of a logic 1 to the FRAME_DLY_INC bit while FRAME_DLY_INC_DONE is a                      
              |                    | logic 1 will initiate an increment of the FPGA frame clock delay relative to the ADC frame       
              |                    | clock. A write of a logic 1 to the FRAME_DLY_INC bit while FRAME_DLY_INC_DONE is a logic 0 will  
              |                    | be ignored.                                                                                      
        ------+--------------------+--------------------------------------------------------------------------------------------------
           04 | FRAME_DLY_INC      | A write of a logic 1 to this bit will initiate an increment of the FPGA frame                    
              |                    | clock delay relative to the ADC frame clock. When this bit is written, any further writes should 
              |                    | only be performed when the FRAME_DLY_INC_DONE bit returns to a logic 1 level.                    
        ------+--------------------+--------------------------------------------------------------------------------------------------
           03 | CLK_DLY_DEC_DONE   | A write of a logic 1 to the CLK_DLY_DEC bit while CLK_DLY_DEC_DONE is a logic                    
              |                    | 1 will initiate an decrement of the FPGA bit clock delay relative to the ADC bit clock. A write  
              |                    | of a logic 1 to the CLK_DLY_DEC bit while CLK_DLY_DEC_DONE is a logic 0 will be ignored. Also,   
              |                    | the actual clock delay is guaranteed to take effect only when the CLK_DLY_DEC_DONE bit returns   
              |                    | to a logic 1 following a write to the CLK_DLY_DEC bit.                                           
        ------+--------------------+--------------------------------------------------------------------------------------------------
           02 | CLK_DLY_DEC        | A write of a logic 1 to this bit will initiate an decrement of the FPGA bit clock                
              |                    | delay relative to the ADC bit clock. When this bit is written, any further writes should only be 
              |                    | performed when the CLK_DLY_DEC_DONE bit returns to a logic 1 level.                              
        ------+--------------------+--------------------------------------------------------------------------------------------------
           01 | CLK_DLY_INC_DONE   | A write of a logic 1 to the CLK_DLY_INC bit while CLK_DLY_INC_DONE is a logic                    
              |                    | 1 will initiate an increment of the FPGA bit clock delay relative to the ADC bit clock. A write  
              |                    | of a logic 1 to the CLK_DLY_INC bit while CLK_DLY_INC_DONE is a logic 0 will be ignored.         
        ------+--------------------+--------------------------------------------------------------------------------------------------
           00 | CLK_DLY_INC        | A write of a logic 1 to this bit will initiate an increment of the FPGA bit clock                
              |                    | delay relative to the ADC bit clock. When this bit is written, any further writes should only be 
              |                    | performed when the CLK_DLY_INC_DONE bit returns to a logic 1 level. . Also, the actual clock     
              |                    | delay change is guaranteed to take effect only when the CLK_DLY_INC_DONE bit returns to a logic  
              |                    | 1 following a write to the CLK_DLY_INC bit.                                                      
        ------+--------------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_CSR']='''

    0x0200:    WF_CSR - Control and status

        The global STATUS register WF_BUSY bit is asserted high when any of the WFC_BUSY, ADC_CLK_BUSY, POST_PROC_BUSY, SPI_BUSY, I2C_BUSY bits in the
        WF_CSR register is asserted high.

        ------+---------------------+-------------------------------------------------------------------------------------------------------------
          Bit | Name                | Description                                                                                                 
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           22 | I2C_ERR             | Asserted high when the ADC Sample Clock Generator I2C interface experiences an error condition.             
              |                     | This bit is the logical OR of all error bits in the WF_SPI_CSR register.                                    
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           21 | I2C_BUSY            | Asserted high when the ADC Sample Clock Generator I2C interface is busy performing an I2C                   
              |                     | transaction. Deasserted low when the I2C interface is idle.                                                 
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           20 | SPI_ERR             | Asserted high if the SPI interface experiences an error condition. This bit is the logical OR of            
              |                     | all error bits in the WF_I2C_CSR register.                                                                  
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           19 | SPI_BUSY            | Asserted high when the ADC SPI interface is performing a SPI read or write transaction.                     
              |                     | Deasserted low when the SPI interface is idle.                                                              
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           18 | CAL_DIS_WE          |                                                                                                             
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           17 | CAL_DIS             | Disable ADC result calibration. When CAL_DIS is a logic 0, WFMS ADC samples are calibrated before           
              |                     | storing in waveform capture memory.  When CAL_DIS is a logic 1, then no calibration is applied to WFMS ADC  
              |                     | samples and the raw sample data read from the ADC devices is stored instead.                                
              |                     | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.                                          
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
        16:15 | RUN_ST              | Reports the state of the waveform capture and post-processing engines as follows:                           
              |                     | 0x0 : waveform capture and post processing engines are idle.                                                
              |                     | 0x1 : Waveform capture engine is armed awaiting trigger (ARM bit is set).                                   
              |                     | 0x2 : waveform capture or post-processing engine is running (ARM bit was set and SWTRIG bit has been        
              |                     | written or enabled backplane event has occurred) or post-processing is in progress.                         
              |                     | 0x3 is reserved for future use.                                                                             
              |                     | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE.                                          
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           14 | EQ_TIME_SAMPLING_WE |                                                                                                             
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           13 | EQ_TIME_SAMPLING    | If this bit is a logic 0, then the waveform capture engine will record ADC data in a single sweep of the    
              |                     | number of samples specified in the WF_SAMP_SZ register.  In this mode, the resolution of recorded samples   
              |                     | is 20nsec.                                                                                                  
              |                     | If this bit is a logic 1, then equivalent time sampling will be used to record ADC data.  In this mode ADC  
              |                     | data is recorded over 20 sweeps, advancing the phase of the ADC sample clock by 1nsec for each sweep.  The  
              |                     | number of samples recorded during each sweep is specified in the WF_SAMP_SZ register. Each sweep is         
              |                     | performed at intervals that are some multiple of the number of samples specified in the WF_SAMP_SZ          
              |                     | register.  ADC samples from each sweep are interleaved in waveform capture memory such that, when all       
              |                     | sweeps are complete, a complete cycle of the capture waveform is stored in memory in correct time order,    
              |                     | i.e., each consecutive waveform capture memory location contains an equivalent time sample that is 1nsec    
              |                     | later (in equivalent time) than the previous memory location.  In this mode, the resolution of recorded     
              |                     | samples is 1nsec.                                                                                           
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           12 | ABORT               | A write to this bit will abort any WFMS waveform capture or post-processing operation that may be           
              |                     | in progress. When this bit is written, the waveform capture engine will be put into an idle state and the   
              |                     | ARM, POST_PROC, WFC_BUSY, and POST_PROC_BUSY bits are cleared. The state of waveform capture memory, sample 
              |                     | count registers, and rising and falling edge search voltage registers at the instant when the ABORT bit was 
              |                     | written will be retained.                                                                                   
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           11 | POST_PROC_WE        |                                                                                                             
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           10 | POST_PROC           | If set to a 1 while the waveform capture engine is armed (or coincidently with it being armed)              
              |                     | or running (i.e., while WFC_BUSY is asserted high), then a waveform post-processing operation will          
              |                     | automatically be performed when the next waveform capture operation is complete.                            
              |                     | If set to a 1 when the ARM bit is cleared to a 0, a post-processing operation will be performed             
              |                     | immediately.                                                                                                
              |                     | When a post-processing operation begins, the POST_PROC bit is cleared and the POST_PROC_BUSY bit is         
              |                     | asserted high.  When the post-processing operation is complete, the POST_PROC_BUSY bit will be cleared to   
              |                     | 0.                                                                                                          
              |                     | When a post-processing operation is initiated by setting the POST_PROC bit to a 1, any current              
              |                     | post-processing results are cleared.                                                                        
              |                     | Any writes to the POST_PROC bit while the post-processing engine is running will be ignored.                
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           05 | SWTRIG              | When the ARM bit is set, a write to this bit will initiate a waveform capture operation.  Note that         
              |                     | the ARM bit and the SWTRIG bit can be written in the same write operation to initiate a waveform capture    
              |                     | operation.                                                                                                  
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           04 | ARM_WE              |                                                                                                             
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           03 | ARM                 | Functions as an enable for the SWTRIG bit and backplane trigger events.  If the ARM bit is written          
              |                     | with a 1, it will remain asserted until either a write to the SWTRIG bit or a backplane event corresponding 
              |                     | to the HWTRIG field specification occurs.  When this happens, the ARM bit is deasserted and the waveform    
              |                     | capture engine will start running.  Note that the WFC_BUSY bit is asserted when the ARM bit is set to a 1   
              |                     | and remains asserted until the associated waveform capture operation is complete and recorded data is       
              |                     | available in waveform capture memory.                                                                       
              |                     | If the waveform capture operation was performed with the  EQ_TIME_SAMPLING bit set to a 1, then when the    
              |                     | WFC_BUSY bit is deasserted, reset of the phase of the ADC sample clock generator will automatically be      
              |                     | initiated.  This may take 10s of microseconds.                                                              
              |                     | While the post processing engine is running or ADC sample clock generator phase reset is in progress, a     
              |                     | write to the ARM bit will not complete immediately, but will put back-pressure on WFMS page (page 2)        
              |                     | registers.  Only when both the ADC sample clock generator phase reset is complete and the post-processing   
              |                     | engine is idle will this back-pressure be removed and the ARM bit write operation will complete.            
              |                     | Any attempt to write the ARM bit while the capture engine is running (WFC_BUSY is asserted) will be         
              |                     | ignored.                                                                                                    
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           02 | WFC_BUSY            | Asserted high when a waveform capture operation is initiated by setting the WF_CSR register ARM             
              |                     | bit. Remains asserted when either a backplane event (if armed and backplane event triggering is enabled) or 
              |                     | a software trigger (SWTRIG) occurs through the end of the waveform capture operation. Deasserted when the   
              |                     | waveform capture operation is complete and all captured data is available in waveform capture memory.       
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           01 | POST_PROC_BUSY      | Asserted high when the post-processing engine is running. Deasserted when the                               
              |                     | post-processing engine is complete and search voltage results data is available in search voltage           
              |                     | registers.                                                                                                  
        ------+---------------------+-------------------------------------------------------------------------------------------------------------
           00 | ADC_CLK_BUSY        | Asserted high when ADC sample clock generator programming operation has been initiated by a                 
              |                     | write to the WF_PROG_ADC_CLK_WR or WF_PROG_ADC_CLK_RD bit.  Deasserted low when the ADC sample clock        
              |                     | generator write or read operation is complete and associated PLL output settling time has elapsed.          
        ------+---------------------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_FALL_LEVEL_HIGH']='''

    0x0230:    WF_FALL_LEVEL_HIGH - Per-pin, high falling edge search level

        Resource-based, per-pin register specifying a falling edge search voltage level for post processing operations.

        ------+--------+--------------------------------------
          Bit | Name   | Description                          
        ------+--------+--------------------------------------
           15 | VAL_WE |                                      
        ------+--------+--------------------------------------
        14:00 | VAL    | Falling-edge search-voltage setting. 
        ------+--------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_FALL_LEVEL_LOW']='''

    0x0228:    WF_FALL_LEVEL_LOW - Per-pin, low falling edge search level

        Resource-based, per-pin register specifying a falling edge search voltage level for post processing operations.

        ------+--------+--------------------------------------
          Bit | Name   | Description                          
        ------+--------+--------------------------------------
           15 | VAL_WE |                                      
        ------+--------+--------------------------------------
        14:00 | VAL    | Falling-edge search-voltage setting. 
        ------+--------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_FALL_LEVEL_MID']='''

    0x022C:    WF_FALL_LEVEL_MID - Per-pin, mid falling edge search level

        Resource-based, per-pin register specifying a falling edge search voltage level for post processing operations.

        ------+--------+--------------------------------------
          Bit | Name   | Description                          
        ------+--------+--------------------------------------
           15 | VAL_WE |                                      
        ------+--------+--------------------------------------
        14:00 | VAL    | Falling-edge search-voltage setting. 
        ------+--------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_I2C_CSR']='''

    0x026C:    WF_I2C_CSR - ADC sample clock I2C CSR

        Configure I2C operation, selecting bit speed and port.
        Changes to config while the state machine is active will produce undefined results and generate an error status.

        ------+------------+--------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           31 | BUSY       | Busy status                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           30 | ACT_IDLE   | Active Idle                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
        27:24 | SM         | Current state of the state machine                                                               
              |            | 000: Idle state                                                                                  
              |            | Non-Zero: Not Idle state                                                                         
        ------+------------+--------------------------------------------------------------------------------------------------
        23:22 | RD_PTR     | Current state of the byte read pointer                                                           
        ------+------------+--------------------------------------------------------------------------------------------------
           21 | COL_ERR    | A collision occurred on the I2C bus. Write a 1 to clear                                          
        ------+------------+--------------------------------------------------------------------------------------------------
           20 | NAK_ERR    | A NAK occurred while in transmit mode. The SM will automatically issue a STOP command            
              |            | and will return to the IDLE state. Writes to the Write register will be flushed, but will not be 
              |            | serialized until this error is cleared. Write a 1 to clear.                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           19 | NSI_ERR    | A start command was not issued with WRITE when SM was in the IDLE state. Write 1 to              
              |            | clear.                                                                                           
        ------+------------+--------------------------------------------------------------------------------------------------
           18 | RD_ERR     | Write to Read register while SM is busy. Write 1 to clear                                        
        ------+------------+--------------------------------------------------------------------------------------------------
           16 | WR_ERR     | Write to CSR while SM is busy. Write 1 to clear                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           10 | SDA_DLY_WE |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
        09:08 | SDA_DLY    | Select delay for SDA output                                                                      
              |            | 0 = 24ns delay                                                                                   
              |            | 1 = 32ns delay                                                                                   
              |            | 2 = 40ns delay                                                                                   
              |            | 3 = 48ns delay                                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           07 | RST        | State Machine reset (fatal recovery only)                                                        
        ------+------------+--------------------------------------------------------------------------------------------------
           06 | PORT_WE    |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
        05:04 | PORT       | Select I2C port for operation.                                                                   
              |            | 0 = ADC Sample Clock Generator Port                                                              
              |            | 1 = reserved for future use                                                                      
              |            | 2 = reserved for future use                                                                      
              |            | 3 = reserved for future use                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           02 | SPEED_WE   |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
        01:00 | SPEED      | 0 = 400KHz default speed                                                                         
              |            | 1 = 100KHz low speed all devices support.                                                        
              |            | 2, 3 = 1MHz high-speed mode. Only 64k (LoadBoard) eeproms support this speed.                    
              |            | NOTE: the actual clock speed may be slower depending on the rise and fall times of the clock     
              |            | edges in order to guarantee no runt pulses. With slow edges, ~20% slower clock periods have been 
              |            | observed.                                                                                        
        ------+------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_I2C_RD']='''

    0x0274:    WF_I2C_RD - ADC sample clock I2C Read

        Reads are flow controlled stopping segment data processing until shift operation is complete. Reading of the register after  the  write-operation
        completes returns shifted in data.

        ------+-------+-------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                               
        ------+-------+-------------------------------------------------------------------------------------------
        31:00 | DAT   | 1 to 4 bytes of shifted data.  Bit Data shifts in through the LSB (least significant bit) 
              |       | of the selected byte. Shifts are initiated through writes to the I2C_WR register.         
        ------+-------+------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_I2C_WR']='''

    0x0270:    WF_I2C_WR - ADC sample clock I2C Write

        Writes are flow controlled stopping segment data processing until shift operation is complete. In write mode, goes to  selected  port.   In  read
        mode, data is collected from the selected port.  Reading of the register after the write-operation completes returns shifted in data.

        ------+----------+--------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                      
        ------+----------+--------------------------------------------------------------------------------------------------
           29 | RD_RST   | Reset the read data byte pointer to 0                                                            
        ------+----------+--------------------------------------------------------------------------------------------------
           28 | START    | Issue Start command prior to data shift.                                                         
        ------+----------+--------------------------------------------------------------------------------------------------
           27 | STOP     | Issue Stop command after shift operation.                                                        
        ------+----------+--------------------------------------------------------------------------------------------------
           26 | MODE     | 1= Do write shift, 0= Do read shift.                                                             
        ------+----------+--------------------------------------------------------------------------------------------------
        25:24 | SHFT_CNT | 1 to 4 shifts (zero based). 0 = byte0 shifted (), 1 = byte1 and byte0 shifted                    
              |          | Control bits - 7:0                                                                               
              |          | ([7:0], [15:8]), ... 3 = 4 bytes shifted and should only be used for Mode = 0 or loading costant 
              |          | value bytes.                                                                                     
        ------+----------+--------------------------------------------------------------------------------------------------
        23:16 | BYTE2    | Thrid byte of data to shift.  Data shifts out the MSB (bit 23)                                   
        ------+----------+--------------------------------------------------------------------------------------------------
        15:08 | BYTE1    | Second byte to shift out. Data shifts out the MSB first, (bit 15).                               
        ------+----------+--------------------------------------------------------------------------------------------------
        07:00 | BYTE0    | First byte to shift out. Data shifts out the MSB first, (bit 7)                                  
        ------+----------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_LEVEL_DETECT_SAMP_SZ']='''

    0x0218:    WF_LEVEL_DETECT_SAMP_SZ - Search-voltage qualification sample size

        Per-pin register.  The number of consecutive samples that must be observed prior to recording data associated with a rising-or falling edge
        search-voltage setting in WFMS post-processing operations.

        ------+--------+-------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------------------
           12 | VAL_WE |                                                                                                             
        ------+--------+-------------------------------------------------------------------------------------------------------------
        11:00 | VAL    | During a post-processing operation, if VAL number of consecutive samples below a rising-edge                
              |        | search-voltage setting (see registers WF_RISE_LEVEL_LOW/MID/HIGH) are observed immediately followed by a    
              |        | sample at or above the search-voltage setting, then the data associated with that sample is recorded In the 
              |        | associated search-voltage result registers.                                                                 
              |        | During a post-processing operation, if VAL number of consecutive samples above a falling-edge               
              |        | search-voltage setting (see registers WF_FALL_LEVEL_LOW/MID/HIGH) are observed immediately followed by a    
              |        | sample at or below the search-voltage setting, then the data associated with that sample is recorded In the 
              |        | associated search-voltage result registers.                                                                 
              |        | A setting of 0 for this field means that 4096 samples must be observed.                                     
              |        | For typical use, this VAL field is programmed to be 10% of the value stored in the WF_SAMP_SZ register.     
        ------+--------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_PINS']='''

    0x0204:    WF_PINS - Per-pin WFMS pin participation

        Per-pin WFMS pin configuration register.

        ------+-----------------+--------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                  
        ------+-----------------+--------------------------------------------------------------------------------------------------------------
           03 | DIFFERENTIAL_WE |                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------
           02 | DIFFERENTIAL    | If this bit is set to a 1, then post-processing operations that include the associated channel               
              |                 | will be performed on the channel data minus the channel data for the associated differential channel.  For   
              |                 | this purpose, differential channel pairs are defined as follows:                                             
              |                 | Resources 0and1 (DUT pins 1and2)                                                                             
              |                 | Resources 2and3 (DUT pins 1and2)                                                                             
              |                 | Resources 4and5 (DUT pins 1and2)                                                                             
              |                 | Resources 6and7 (DUT pins 1and2)                                                                             
              |                 | Resources 8and9 (DUT pins 1and2)                                                                             
              |                 | Resources 10and11 (DUT pins 1and2)                                                                           
              |                 | Resources 12and13 (DUT pins 1and2)                                                                           
              |                 | Resources 14and15 (DUT pins 1and2)                                                                           
              |                 | Regardless of the DIFFERENTIAL bit setting, data for each participating DUT pin is captured as single-ended  
              |                 | data in associated waveform capture memory.                                                                  
              |                 | If the DIFFERENTIAL bit for DUT pin 1 (resource 0) is set to 1, then during post-processing, rather than     
              |                 | using the data from the memory associated with resource 0 in search voltage compare operations, the data     
              |                 | from resource 0 minus that from resource 1 will be used instead.  Similarly, setting the DIFFERENTIAL bit    
              |                 | for resource 1 will cause the data from resource 1 minus that from resource 0 to be used in search voltage   
              |                 | compare operations.  Note that the differential bits for each pin in a pair can be set at the same time.     
              |                 | For example, if both pin 2 and pin 3 have their differential bits set to a 1, then during a post processing  
              |                 | operation (in which both pins are 'participating'), pin 2 search level comparisons will be made against (pin 
              |                 | 2 - pin 3), and pin 3 search level comparisons will be made against (pin 3 - pin 2).                         
        ------+-----------------+--------------------------------------------------------------------------------------------------------------
           01 | ENABLE_WE       |                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------
           00 | ENABLE          | If set to a logic 1, the associated pin will participate in any WFMS waveform capture or                     
              |                 | post-processing operation.  If set to a logic 0, this pin will not participate in any WFMS operation. No     
              |                 | memory or register contents associated with non-participating pins will be modified as a result of a         
              |                 | waveform capture or post-processing operation.                                                               
              |                 | Note that a write to this bit does not affect the state of any switches connecting DUT pins to the WFMS      
              |                 | subsystem.                                                                                                   
              |                 | IMPORTANT NOTE - THE ENABLE BIT IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE. SOFWTARE SHOULD USE THE            
              |                 | SW_DUT_CONNECT REGISTER TO SPECIFY PARTICIPATING PINS.                                                       
        ------+-----------------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_POST_PROC_RES']='''

    0x0234:    WF_POST_PROC_RES - Per-pin, search voltage results hydrant

        Resource-based, per-pin hydrant for accessing WFMS post-processing results.  The hydrant returns two result words for each of the six search-
        voltage levels specified using the search-voltage settings hydrant, WF_POST_PROC_LVLS.  The two words are formatted as follows:
        WORD AT ADR :
        Bit 24 reports the WF_CSR register EQ_TIME_SAMPLING bit setting corresponding to the post processing operation during which this result was
        stored.
        Bits [22:16] report the WF_SAMP_DECIMATION register setting corresponding to the post processing operation during which this result was stored.
        Bit 15 is the VALID bit and is set to 1 if the corresponding search-voltage level (LOW/MID/HIGH) was found during the last post-processing
        operation.
        For rising edge results, bits [12:0] contain the address in waveform capture memory corresponding to the result value that was at or above the
        search-voltage level (i.e., bits [30:16] of  the WORD AT ADR+1, below).
        For falling edge results, bits [12:0] contain the address in waveform capture memory corresponding to the result value that was at or below the
        search-voltage level (i.e., bits [30:16] of theWORD AT ADR+1, below).
        WORD AT ADR+1 :
        For rising edge results, bits [30:16] contain the sample value that was at or above the search-voltage level. Bit 31 indicates whether or not
        that sample experience positive or negative saturation during calibration. Bits [14:0] contain the sample value that was below the search-
        voltage level. Bit 15 indicates whether or not that sample experience positive or negative saturation during calibration.
        For falling edge results, bits [30:16] contain the sample value that was at or below the search-voltage level. Bit 31 indicates whether or not
        that sample experience positive or negative saturation during calibration. Bits [14:0] contain the sample value that was above the search-
        voltage level. Bit 15 indicates whether or not that sample experience positive or negative saturation during calibration.
        There are six sets of two results words, one for each of the six search-voltage levels specified in the WF_RISE_LEVEL_LOW/MID/HIGH and
        WF_FALL_LEVEL_LOW/MID/HIGH registers. The mapping of results to search-voltage level registers is as follows:
        RESULTS WORDS AT ADR 0 & 1 :      WF_RISE_LEVEL_LOW
        RESULTS WORDS AT ADR 2 & 3 :      WF_RISE_LEVEL_MID
        RESULTS WORDS AT ADR 4 & 5 :      WF_RISE_LEVEL_HIGH
        RESULTS WORDS AT ADR 6 & 7 :      WF_FALL_LEVEL_LOW
        RESULTS WORDS AT ADR 8 & 9 :      WF_FALL_LEVEL_MID
        RESULTS WORDS AT ADR 10 & 11 :    WF_FALL_LEVEL_HIGH

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        31:00 | DATA  | WFMS Post-processing search result data for the associated 
              |       | resource.                                                  
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['WF_POST_PROC_RES_CNT']='''

    0x02C8:    WF_POST_PROC_RES_CNT - Per-pin, post proc result count

        Resource-based, per-pin hydrant for accessing the number of results stored in WF_POST_PROC_SRCH_RES for each of the six post-processing search
        levels.The format of the data returned is as follows:
        Bits 31-30: Reserved
        Bits 29-25: Fall Level High Results
        Bits 24-20: Fall Level Mid Results
        Bits 19-15: Fall Level Low Results
        Bits 14-10: Rise Level High Results
        Bits 9-5:   Rise Level Mid Results
        Bits 4-0:   Rise Level Low Results

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        31:00 | DATA  | WFMS Post-processing result counts for the six search level sets of results accessed using 
              |       | WF_POST_PROC_SRCH_RES.                                                                     
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_POST_PROC_RES_P']='''

    0x0238:    WF_POST_PROC_RES_P - Address pointer for search voltage results


        ------+-------+-------------------------------------------
          Bit | Name  | Description                               
        ------+-------+-------------------------------------------
        03:00 | ADR   | Pointer for the WF_POST_PROC_RES hydrant. 
        ------+-------+------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_POST_PROC_SAMP_SZ']='''

    0x0214:    WF_POST_PROC_SAMP_SZ - Per-pin, post-processing sample size

        This is number of waveform capture memory to process during post-processing operations for participating pins.

        ------+--------+-----------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                               
        ------+--------+-----------------------------------------------------------------------------------------------------------
           14 | VAL_WE |                                                                                                           
        ------+--------+-----------------------------------------------------------------------------------------------------------
        13:00 | VAL    | The number of samples to process during post-processing operations.  The post processing engine walks     
              |        | linearly through waveform capture memory attempting to find search voltage settings on rising and falling 
              |        | edges of the captured signal.  This register field specifies the number of samples to walk through before 
              |        | completing the post-processing operation.  If the post-processing operation walks through a number of     
              |        | sample equal to the number specified in the WF_SAMP_SZ register and that number is less than the          
              |        | WF_POST_PROC_SAMP_SZ register VAL value, then the pst-processing engine will continue walking through     
              |        | capture memory starting at address 0, i.e., the walk will wrap back around to the start of the captured   
              |        | data to continue it's search.                                                                             
              |        | A value of VAL of 0 means that the maximum number of samples of 16384 will be walked through during post  
              |        | processing operations.                                                                                    
              |        | For typical operation this VAL field is programmed to be 110% of the WF_SAMP_SZ register value.           
        ------+--------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_POST_PROC_SRCH_RES']='''

    0x02C0:    WF_POST_PROC_SRCH_RES - Per-pin post-proc search voltage results

        Resource-based, per-pin hydrant for accessing WFMS post-processing results.  The hydrant returns two result words for each of the sixteen search
        results stored for each of the six search levels.  The format of the two result words is as follows:
        WORD AT ADR :
        Bit 24 reports the WF_CSR register EQ_TIME_SAMPLING bit setting corresponding to the post processing operation during which this result was
        stored.
        Bits [22:16] report the WF_SAMP_SKIP_SZ register setting corresponding to the post processing operation during which this result was stored.
        Bit 15 is the VALID bit and is set to 1 if the corresponding search-voltage level (LOW/MID/HIGH) was found during the last post-processing
        operation.
        For rising edge results, bits [12:0] contain the address in waveform capture memory corresponding to the result value that was at or above the
        search-voltage level (i.e., bits [30:16] of  the WORD AT ADR+1, below).
        For falling edge results, bits [12:0] contain the address in waveform capture memory corresponding to the result value that was at or below the
        search-voltage level (i.e., bits [30:16] of theWORD AT ADR+1, below).
        WORD AT ADR+1 :
        For rising edge results, bits [30:16] contain the sample value that was at or above the search-voltage level. Bit 31 indicates whether or not
        that sample experience positive or negative saturation during calibration. Bits [14:0] contain the sample value that was below the search-
        voltage level. Bit 15 indicates whether or not that sample experience positive or negative saturation during calibration.
        For falling edge results, bits [30:16] contain the sample value that was at or below the search-voltage level. Bit 31 indicates whether or not
        that sample experience positive or negative saturation during calibration. Bits [14:0] contain the sample value that was above the search-
        voltage level. Bit 15 indicates whether or not that sample experience positive or negative saturation during calibration.
        There are six sets of two results words, one for each of the six search-voltage levels specified in the WF_RISE_LEVEL_LOW/MID/HIGH and
        WF_FALL_LEVEL_LOW/MID/HIGH registers. The mapping of results to search-voltage level registers is as follows:
        Addresses 0x00 - 0x19 :      WF_RISE_LEVEL_LOW
        Addresses 0x20 - 0x39:       WF_RISE_LEVEL_MID
        Addresses 0x40 - 0x59:       WF_RISE_LEVEL_HIGH
        Addresses 0x60 - 0x79:       WF_FALL_LEVEL_LOW
        Addresses 0x80 - 0x99:       WF_FALL_LEVEL_MID
        Addresses 0xA0 - 0xB9:       WF_FALL_LEVEL_HIGH

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        31:00 | DATA  | WFMS Post-processing search result data for the associated 
              |       | resource.                                                  
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['WF_POST_PROC_SRCH_RES_P']='''

    0x02C4:    WF_POST_PROC_SRCH_RES_P - Address pointer for search voltage results


        ------+-------+------------------------------------------------
          Bit | Name  | Description                                    
        ------+-------+------------------------------------------------
        07:00 | ADR   | Pointer for the WF_POST_PROC_SRCH_RES hydrant. 
        ------+-------+------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['WF_RISE_LEVEL_HIGH']='''

    0x0224:    WF_RISE_LEVEL_HIGH - Per-pin, high rising edge search level

        Resource-based, per-pin register specifying a rising edge search voltage level for post processing operations.

        ------+--------+-------------------------------------
          Bit | Name   | Description                         
        ------+--------+-------------------------------------
           15 | VAL_WE |                                     
        ------+--------+-------------------------------------
        14:00 | VAL    | Rising-edge search-voltage setting. 
        ------+--------+------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_RISE_LEVEL_LOW']='''

    0x021C:    WF_RISE_LEVEL_LOW - Per-pin, low rising edge search level

        Resource-based, per-pin register specifying a rising edge search voltage level for post processing operations.

        ------+--------+-------------------------------------
          Bit | Name   | Description                         
        ------+--------+-------------------------------------
           15 | VAL_WE |                                     
        ------+--------+-------------------------------------
        14:00 | VAL    | Rising-edge search-voltage setting. 
        ------+--------+------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_RISE_LEVEL_MID']='''

    0x0220:    WF_RISE_LEVEL_MID - Per-pin, mid rising edge search level

        Resource-based, per-pin register specifying a rising edge search voltage level for post processing operations.

        ------+--------+-------------------------------------
          Bit | Name   | Description                         
        ------+--------+-------------------------------------
           15 | VAL_WE |                                     
        ------+--------+-------------------------------------
        14:00 | VAL    | Rising-edge search-voltage setting. 
        ------+--------+------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_SAMP_CNT']='''

    0x0210:    WF_SAMP_CNT - Per-pin, stored sample count

        The number of ADC samples stored in WFMS waveform capture memory since the last time the waveform capture engine was armed.

        ------+-------+----------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                        
        ------+-------+----------------------------------------------------------------------------------------------------
        13:00 | VAL   | The number of ADC samples that have been recorded to waveform capture sample memory since the last 
              |       | time the waveform capture engine was armed.                                                        
        ------+-------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_SAMP_MEM']='''

    0x023C:    WF_SAMP_MEM - Per-pin, capture memory hydrant

        This is the per-pin data hydrant for reading and writing internal WFMS waveform capture memory.
        Each read or write operation to WF_SAMP_MEM advances the WF_SAMP_MEM_P register pointer for the selected resource.  A read of WF_SAMP_MEM
        returns a 32-bit value containing a single 14-bit, two's complement ADC measurement in bits [13:0], and a saturation indication flag in bit 31.
        Each address in WF_SAMP_MEM memory represents an increment in time, for the captured waveform, of either 20nsec or 1nsec, depending on the

        ------+---------+----------------------------------------------------------------------------
          Bit | Name    | Description                                                                
        ------+---------+----------------------------------------------------------------------------
           31 | UNF_OVF | Set to a 1 if the corresponding VAL field experienced positive or negative 
              |         | saturation during calibration.                                             
        ------+---------+----------------------------------------------------------------------------
        14:00 | VAL     | 15-bit two's complement ADC measurement.                                   
        ------+---------+---------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_SAMP_MEM_DMA']='''

    0x0244:    WF_SAMP_MEM_DMA - Per-pin, capture memory DMA hydrant

        This is the data hydrant for reading internal firmware WFMS waveform capture memory using DMA.
        Each read operation from WF_SAMP_MEM_DMA advances the WF_SAMP_MEM_DMA_P register pointer.  A read of WF_SAMP_MEM_DMA returns a 32-bit value
        containing a single 14-bit, two's complement ADC measurement in bits [13:0] and a flag indicating whether or not saturation occurred in bit 31.
        Each address in WF_SAMP_MEM memory represents an increment in time, for the captured waveform, of either 20nsec or 1nsec, depending on the

        ------+---------+-----------------------------------------------------------------------
          Bit | Name    | Description                                                           
        ------+---------+-----------------------------------------------------------------------
           31 | UNF_OVF | Set to a 1 if the VAL field saturated positively or negatively during 
              |         | calibration. Cleared to 0 if no saturation occurred.                  
        ------+---------+-----------------------------------------------------------------------
        14:00 | VAL     | 15-bit two's complement ADC measurement.                              
        ------+---------+----------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_SAMP_MEM_DMA_CHANS']='''

    0x0250:    WF_SAMP_MEM_DMA_CHANS - Per-pin, capture memory DMA mask

        Per-pin channel participation mask for CPU read operations using the WF_SAMP_MEM_DMA/WF_SAMP_MEM_DMA_P hydrant.  See the WF_SAMP_MEM_DMA_P
        register description for more details on how this register is used.

        ------+-----------+-----------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           01 | ENABLE_WE |                                                                                                           
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           00 | ENABLE    | Enables read back for the associated channel when usingthe WF_SAMP_MEM_DMA/WF_SAMP_MEM_DMA_P              
              |           | hydrant. Using this mask, specific channels can be skipped when reading back data using a single DMA read 
              |           | operation.                                                                                                
        ------+-----------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_SAMP_MEM_DMA_P']='''

    0x0248:    WF_SAMP_MEM_DMA_P - Address pointer for capture memory DMA

        WF_SAMP_MEM_DMA_P is the pointer for the WF_SAMP_MEM_DMA hydrant for internal firmware BDMS current history memory.  When a CPU read of the
        WF_SAMP_MEM_DMA hydrant occurs, this address pointer will advance to the next address to be read from current history memory.
        Associated with the WF_SAMP_MEM_DMA/WF_SAMP_MEM_DMA_P hydrant are three other registers, WF_SAMP_MEM_DMA_CHANS, WF_SAMP_MEM_DMA_STADR, and
        WF_SAMP_MEM_DMA_RDSIZE.  The WF_SAMP_MEM_DMA_CHANS specifies the channels that are to be read back by the CPU.  WF_SAMP_MEM_DMA_STADR specifies
        the starting address for reads within each of those channels.  The WF_SAMP_MEM_DMA_RDSIZE register specifies the number of measurement items
        that are to be read back for each channel.  When a DMA operation is initiated, CPU readback will start at the first channel specified in
        WF_SAMP_MEM_DMA_CHANS.  Readback will start at the address within that channel specified by WF_SAMP_MEM_DMA_STADR.  When the number of
        measurement items specified by WF_SAMP_MEM_DMA_RDSIZE have been read back from that channel, the DMA read operation shall advance to the next
        channel specified in WF_SAMP_MEM_DMA_CHANS and repeat the process.  This will continues for all channels specified in WF_SAMP_MEM_DMA_CHANS.
        When the last channel is read, if the DMA continues, it will loop back to the first channel and start again.
        If a DMA read operation stops, then the next DMA operation will start the above process all over again starting at the first channel specified
        in the WF_SAMP_MEM_DMA_CHANS register.

        ------+-------+----------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                        
        ------+-------+----------------------------------------------------------------------------------------------------
        16:00 | ADR   | Address within a channel of the next read or DMA read operation using the WF_SAMP_MEM_DMA hydrant. 
        ------+-------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_SAMP_MEM_DMA_RDSIZE']='''

    0x024C:    WF_SAMP_MEM_DMA_RDSIZE - Capture memory DMA read size per channel

        Specifies the number of measurement items to be read back from each participating channel for CPU DMA reads of the WF_SAMP_MEM_DMA hydrant.  See
        the WF_SAMP_MEM_DMA_P register for more details on how this register is used.

        ------+--------+---------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                       
        ------+--------+---------------------------------------------------------------------------------------------------
           13 | VAL_WE |                                                                                                   
        ------+--------+---------------------------------------------------------------------------------------------------
        12:00 | VAL    | Number of waveform samples to be read for each channel from waveform capture memory. A value of 0 
              |        | means that the maximum number of waveform samples will be read back for each channel.             
        ------+--------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_SAMP_MEM_DMA_STADR']='''

    0x0254:    WF_SAMP_MEM_DMA_STADR - Capture memory DMA start address

        Start address within each channel for DMA read operations using the WF_SAMP_MEM_DMA hydrant.  See the WF_SAMP_MEM_DMA_P register description for
        more details on how this register is used.

        ------+--------+----------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                  
        ------+--------+----------------------------------------------------------------------------------------------
           13 | VAL_WE |                                                                                              
        ------+--------+----------------------------------------------------------------------------------------------
        12:00 | VAL    | Start address within each channel for DMA read operations using the WF_SAMP_MEM_DMA hydrant. 
        ------+--------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_SAMP_MEM_P']='''

    0x0240:    WF_SAMP_MEM_P - Address pointer for the capture memory

        This is the address pointer for the WF_SAMP_MEM per-pin WFMS waveform capture hydrant.

        ------+-------+------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                
        ------+-------+------------------------------------------------------------------------------------------------------------
        12:00 | ADR   | 13-bit address pointer for the the per-pin WFMS waveform capture memory hydrant WF_SAMP_MEM. Each read     
              |       | of the WF_SAMP_MEM hydrant will cause this address pointer to increment by 1.  When it reaches its maximum 
              |       | value, it will roll over to 0.                                                                             
        ------+-------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['WF_SAMP_SKIP_SZ']='''

    0x020C:    WF_SAMP_SKIP_SZ - Capture sample skip size

        Resource-based, per-pin WFMS waveform capture sample skip size.

        ------+--------+--------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                  
        ------+--------+--------------------------------------------------------------------------------------------------------------
           07 | VAL_WE |                                                                                                              
        ------+--------+--------------------------------------------------------------------------------------------------------------
        06:00 | VAL    | The number of samples to skip between samples that are stored when performing a waveform capture             
              |        | operation.  The value in this register applies only when the BD_CSR register EQ_TIME_SAMPLING bit is cleared 
              |        | to a zero, i.e., when 20nsec sample resolution is used.                                                      
              |        | For example, if VAL is set to 0 then no samples will be skipped and the waveform capture engine will store   
              |        | ADC samples every 20nsec. If VAL is set to 1, then when waveform capture starts, the first available ADC     
              |        | sample is stored. The second available sample is skipped (not stored). The third available sample is store.  
              |        | The fourth available sample is skipped, the fifth stored, etc.                                               
              |        | As an additional example, if VAL is set to 0, then the time resolution of samples stored in wavform capture  
              |        | memory is 20nsec.  If VAL is set to 1, it is 40nsec.  If VAL is set to 2, it is 60nsec, etc.                 
        ------+--------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_SAMP_SZ']='''

    0x0208:    WF_SAMP_SZ - Capture sample size per sweep

        WFMS ADC sample size for waveform capture operations.

        ------+--------+-------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------------------
           13 | VAL_WE |                                                                                                             
        ------+--------+-------------------------------------------------------------------------------------------------------------
        12:00 | VAL    | The number of ADC samples to record during for each samples sweep of the next waveform capture              
              |        | operation.  A value of 0 for this field means that 8192 samples are to be recorded, if in single-sweep mode 
              |        | (if the WF_CSR register EQ_TIME_SAMPLING bit is deasserted low), and 409 samples on each sweep, if in       
              |        | equivalent time sampling mode.  During a waveform capture operation ADC samples are always stored starting  
              |        | at address 0 in waveform capture memory.                                                                    
              |        | For waveform capture operations, if the WF_CSR register EQ_TIME_SAMPLING bit is 0, then a single sweep will 
              |        | be performed capturing VAL number fo samples in capture memory.  In this mode valid settings for VAL are 0  
              |        | to 8191 (corresponding to sample sizes of 1 to 8192).                                                       
              |        | IF the EQ_TIME_SAMPLING bit is a logic 1, then the value of the VAL field is the number of samples that     
              |        | will be stored during each of the 20 sweeps performed during waveform capture.  In this mode, valid         
              |        | settings for the VAL field are 0 to 408 (corresponding to sample size of 1 to 409).                         
        ------+--------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_SPI_CSR']='''

    0x0278:    WF_SPI_CSR - ADC SPI CSR

        Configure SPI operation, selecting bit speed and port.
        Changes to the SPI_CSR while SPI_WR operations or SPI_RD_DMA operations are active will produce undefined results.

        ------+------------+-------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                         
        ------+------------+-------------------------------------------------------------------------------------
           31 | BUSY       | Controller is busy                                                                  
        ------+------------+-------------------------------------------------------------------------------------
        26:24 | SM         | Current state of SPI State Machine                                                  
              |            | 000: Idle state                                                                     
              |            | Non-Zero: Not Idle State                                                            
        ------+------------+-------------------------------------------------------------------------------------
        23:22 | RD_PTR     | Current state of SPI read pointer                                                   
        ------+------------+-------------------------------------------------------------------------------------
           17 | RD_ERR     | A SPI RD register write occurred while the SM was busy. Write a one to clear        
        ------+------------+-------------------------------------------------------------------------------------
           16 | WR_ERR     | A CSR write occurred while the SM was busy. Write a one to clear                    
        ------+------------+-------------------------------------------------------------------------------------
           15 | SFL_WE     |                                                                                     
        ------+------------+-------------------------------------------------------------------------------------
           14 | SFL_SEL    | Serial Flash Load access. Overrides SPI device 2 when enabled                       
        ------+------------+-------------------------------------------------------------------------------------
           11 | MODE_WE    | WE [9]                                                                              
        ------+------------+-------------------------------------------------------------------------------------
        10:09 | MODE       | CPOL, CPHA                                                                          
              |            | 00 = Mode 0                                                                         
              |            | 01 = Mode 1 (Same as Mode 3 with inverted clock)                                    
              |            | 10 = Mode 2 (Same as Mode 0 with inverted clock)                                    
              |            | 11 = Mode 3                                                                         
        ------+------------+-------------------------------------------------------------------------------------
           08 | GLBL_WE    | WE [7]                                                                              
        ------+------------+-------------------------------------------------------------------------------------
           07 | GLBL_OE    | Global tri-state of SPI bus (weak pull-up)                                          
        ------+------------+-------------------------------------------------------------------------------------
           06 | PORT_WE    |                                                                                     
        ------+------------+-------------------------------------------------------------------------------------
        05:04 | PORT       | Select SPI port for operation.                                                      
              |            | 0 = No Port selected                                                                
              |            | 1 = ADC SPI Port                                                                    
              |            | 2, 3 = Not used, reserved for future use.                                           
        ------+------------+-------------------------------------------------------------------------------------
           03 | HALF_SPEED | Cuts the speed specified in the SPEED field in half.  The SPEED_WE bit is the write 
              |            | enable for the HALF_SPEED bit in addition to the SPEED field.                       
        ------+------------+-------------------------------------------------------------------------------------
           02 | SPEED_WE   |                                                                                     
        ------+------------+-------------------------------------------------------------------------------------
        01:00 | SPEED      | 0 = 3.125 MHz operation                                                             
              |            | 1 = 6.25 MHz operation                                                              
              |            | 2 = 12.5 MHz operation                                                              
              |            | 3 = 1.5625 MHz operation                                                            
        ------+------------+------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_SPI_RD']='''

    0x0280:    WF_SPI_RD - ADC SPI read port

        Write operations are flow controlled. Read, reads shifted in bit from prior write operation.

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        31:00 | DAT   | Data shifted in from SPI_WR command.  Data shifts in the LSB of the current byte pointed to 
              |       | by the read pointer.                                                                        
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_SPI_WR']='''

    0x027C:    WF_SPI_WR - ADC SPI write port

        Write operations are flow controlled. Read, reads shifted in bit from prior write operation.

        ------+----------+-------------------------------------------------
          Bit | Name     | Description                                     
        ------+----------+-------------------------------------------------
           27 | RD_RST   | Resets the read data byte pointer to 0          
        ------+----------+-------------------------------------------------
           26 | CS       | Chip select value tied to selected device CS.   
        ------+----------+-------------------------------------------------
        25:24 | SHFT_CNT | 0 = no shift.  1to3 = shift data as instructed. 
        ------+----------+-------------------------------------------------
        23:16 | BYTE2    | Last byte to shift out (only if SHIFT_CNT = 3)  
        ------+----------+-------------------------------------------------
        15:08 | BYTE1    | Second byte to shift out ( if SHIFT_CNT > 1)    
        ------+----------+-------------------------------------------------
        07:00 | BYTE0    | First byte to shift out (if SHIFT_CNT > 0)      
        ------+----------+------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_TREF_H2L_RESULT']='''

    0x02B0:    WF_TREF_H2L_RESULT - Per-pin time ref high-to-low transition results

        Resource-based, per-pin, time reference signal high-to-low transition sample index following a WFMS capture operation. The contents of this
        register are cleared when the WFMS capture engine is armed. WF_TREF_H2L_RESULT data is available at the completion of each capture operation,
        for participating pins.

        ------+---------------------+------------------------------------------------------------------------------------------------------------
          Bit | Name                | Description                                                                                                
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           31 | VALID_WE            |                                                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           30 | VALID               | Set to a 1 during a capture if a high-to-low transition was detected on the associated time                
              |                     | reference signal. Cleared to 0 during a capture if no high-to-low transition was detected.  The VALID bit  
              |                     | is cleared to 0 when the WFMS capture engine is armed.                                                     
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           29 | EQ_TIME_SAMPLING_WE |                                                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           28 | EQ_TIME_SAMPLING    | Set to a 1 if the WF_CSR register EQ_TIME_SAMPLING bit is set to a 1 when a WFMS capture                   
              |                     | operation is performed.  Cleared to a 0 if the WF_CSR register EQ_TIME_SAMPLING bit is cleared to a 0 when 
              |                     | a WFMS capture operation is performed.                                                                     
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           24 | VAL_WE              |                                                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
        23:00 | VAL                 | The sample index of the first sample detected low immediately following a sample that detected high        
              |                     | when processing time reference sample data in chronological order.  If equivalent time is enabled, the     
              |                     | sample index is in units of 143psec. If equivalent time sampling is not enabled, then the sample index is  
              |                     | in units of 1.429nsec.  The VAL field is cleared when the WFMS capture engine is armed.                    
        ------+---------------------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['WF_TREF_L2H_RESULT']='''

    0x02AC:    WF_TREF_L2H_RESULT - Per-pin time ref low-to-high transition results

        Resource-based, per-pin, time reference signal low-to-high transition sample index following a WFMS capture operation. The contents of this
        register are cleared when the WFMS capture engine is armed.  WF_TREF_L2H_RESULT data is available at the completion of each capture operation,
        for participating pins.

        ------+---------------------+------------------------------------------------------------------------------------------------------------
          Bit | Name                | Description                                                                                                
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           31 | VALID_WE            |                                                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           30 | VALID               | Set to a 1 during a capture if a low-to-high transition was detected on the associated time                
              |                     | reference signal. Cleared to 0 during a capture if no low-to-high transition was detected.  The VALID bit  
              |                     | is cleared to 0 when the WFMS capture engine is armed.                                                     
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           29 | EQ_TIME_SAMPLING_WE |                                                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           28 | EQ_TIME_SAMPLING    | Set to a 1 if the WF_CSR register EQ_TIME_SAMPLING bit is set to a 1 when a WFMS capture                   
              |                     | operation is performed.  Cleared to a 0 if the WF_CSR register EQ_TIME_SAMPLING bit is cleared to a 0 when 
              |                     | a WFMS capture operation is performed.                                                                     
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           24 | VAL_WE              |                                                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
        23:00 | VAL                 | The sample index of the first sample detected high immediately following a sample that detected low        
              |                     | when processing time reference sample data in chronological order.  If equivalent time is enabled, the     
              |                     | sample index is in units of 143psec. If equivalent time sampling is not enabled, then the sample index is  
              |                     | in units of 1.429nsec.  The VAL field is cleared when the WFMS capture engine is armed.                    
        ------+---------------------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['WF_TREF_SAMP_CNT_BANK_A']='''

    0x02A4:    WF_TREF_SAMP_CNT_BANK_A - Bank A time ref memory sample count

        The number of time reference signal 14-bit sample groups stored in WFMS time reference capture memory (WF_TREF_SAMP_MEM) for the Bank A time
        reference signal since the last time the waveform capture engine was armed.

        ------+------------------+------------------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                                
        ------+------------------+------------------------------------------------------------------------------------------------------------
           31 | EQ_TIME_SAMPLING | Indicates whether or not the WF_CSR register EQ_TIME_SAMPLING bit was asserted high when                   
              |                  | the capture corresponding to the VAL field of this register was updated.                                   
              |                  | 1 .... EQ_TIME_SAMPLING was asserted high when the WF_TREF_SAMP_CNT_BANK_A register VAL field was updated. 
              |                  | 0 ... EQ_TIME_SAMPLING was deasserted low when the WF_TREF_SAMP_CNT_BANK_A register VAL field was updated. 
              |                  | The EQ_TIME_SAMPLING bit is cleared when the WFMS capture engine is armed by writing a 1 to the WF_CSR     
              |                  | register ARM bit for participating resources in the range 0 to 7.                                          
        ------+------------------+------------------------------------------------------------------------------------------------------------
        22:16 | SKIP_SZ          | Provides the value of the WF_SKIP_SZ register when the capture corresponding to VAL was performed.         
              |                  | The SKIP_SZ field is cleared when the WFMS capture engine is armed by writing a 1 to the WF_CSR register   
              |                  | ARM bit for participating resources in the range 0 to 7.                                                   
        ------+------------------+------------------------------------------------------------------------------------------------------------
        13:00 | VAL              | The number of 14-bit groups of time reference samples that have been recorded to time reference sample     
              |                  | memory since the last time the waveform capture engine was armed.                                          
        ------+------------------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['WF_TREF_SAMP_CNT_BANK_B']='''

    0x02A8:    WF_TREF_SAMP_CNT_BANK_B - Bank B time ref memory sample count

        The number of time reference signal 14-bit sample groups stored in WFMS time reference capture memory (WF_TREF_SAMP_MEM) for the Bank B time
        reference signal since the last time the waveform capture engine was armed.

        ------+------------------+--------------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                            
        ------+------------------+--------------------------------------------------------------------------------------------------------
           31 | EQ_TIME_SAMPLING | Indicates whether or not the WF_CSR register EQ_TIME_SAMPLING bit was asserted high                    
              |                  | when the capture corresponding to the VAL field of this register was updated.                          
              |                  | 1 .... EQ_TIME_SAMPLING was asserted high when the WF_TREF_SAMP_CNT_BANK_B register VAL field was      
              |                  | updated.                                                                                               
              |                  | 0 ... EQ_TIME_SAMPLING was deasserted low when the WF_TREF_SAMP_CNT_BANK_B register VAL field was      
              |                  | updated.                                                                                               
              |                  | The EQ_TIME_SAMPLING bit is cleared when the WFMS capture engine is armed by writing a 1 to the WF_CSR 
              |                  | register ARM bit for participating resources in the range 8 to 15.                                     
        ------+------------------+--------------------------------------------------------------------------------------------------------
        22:16 | SKIP_SZ          | Provides the value of the WF_SKIP_SZ register when the capture corresponding to VAL was                
              |                  | performed.                                                                                             
              |                  | The SKIP_SZ field is cleared when the WFMS capture engine is armed by writing a 1 to the WF_CSR        
              |                  | register ARM bit for participating resources in the range 8 to 15.                                     
        ------+------------------+--------------------------------------------------------------------------------------------------------
        13:00 | VAL              | The number of 14-bit groups of time reference samples that have been recorded to time reference        
              |                  | sample memory since the last time the waveform capture engine was armed.                               
        ------+------------------+-------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_TREF_SAMP_MEM']='''

    0x029C:    WF_TREF_SAMP_MEM - Time ref capture memory hydrant

        Each read or write operation to WF_TREF_SAMP_MEM advances the WF_TREF_SAMP_MEM_P register pointer for the selected resource.  A read of
        WF_TREF_SAMP_MEM returns a 32-bit value containing a 14-bit time reference sample word (representing 14 consecutive single-bit time reference
        samples at a 1.429nsec resolution).
        Note that time reference sample data organization in memory is different depending on whether the data was captured with equivalent time
        sampling enabled or disabled.
        This hydrant is used to access time reference sample memory for the time reference signals associated with ADC Bank A and Bank B.  The Bank that

        ------+-------+--------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                            
        ------+-------+--------------------------------------------------------------------------------------------------------
        13:00 | VAL   | 14-bit time reference sample group.  Each bit is a single bit sample of the time reference signal with 
              |       | a resolution of 1.429nsec.                                                                             
        ------+-------+-------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_TREF_SAMP_MEM_P']='''

    0x02A0:    WF_TREF_SAMP_MEM_P - Address pointer for time ref capture memory

        This is the address pointer for the WF_TREF_SAMP_MEM per-pin WFMS time reference capture hydrant.

        ------+----------------+---------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                             
        ------+----------------+---------------------------------------------------------------------------------------------------------
           15 | BANK_SELECT_WE |                                                                                                         
        ------+----------------+---------------------------------------------------------------------------------------------------------
           14 | BANK_SELECT    | Access time reference signal memory for ADC Bank A or Bank B.                                           
              |                | 0 : Access Bank A time reference memory                                                                 
              |                | 1 : Access Bank B time reference memory                                                                 
        ------+----------------+---------------------------------------------------------------------------------------------------------
           13 | ADR_WE         |                                                                                                         
        ------+----------------+---------------------------------------------------------------------------------------------------------
        12:00 | ADR            | 13-bit address pointer for the the per-pin WFMS time reference capture memory hydrant                   
              |                | WF_TREF_SAMP_MEM. Each read or write of the WF_TREF_SAMP_MEM hydrant will cause this address pointer to 
              |                | increment by 1.  When it reaches its maximum value, it will roll over to 0.                             
        ------+----------------+--------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_TRIG_DELAY']='''

    0x02B4:    WF_TRIG_DELAY - WFMS trigger delay register

        Specifies the delay that will be applied to WFMS trigger signals (see WF_CSR register SWTRIG and HWTRIG fields).

        ------+--------+-------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                           
        ------+--------+-------------------------------------------------------------------------------------------------------
           31 | BUSY   | Asserted high when a trigger is in the process of being delayed. Deasserted low when no trigger       
              |        | delay is in-process.                                                                                  
        ------+--------+-------------------------------------------------------------------------------------------------------
           16 | VAL_WE |                                                                                                       
        ------+--------+-------------------------------------------------------------------------------------------------------
        15:00 | VAL    | The delay that will be applied to any WFMS trigger signal (WF_CSR register SWTRIG or HWTRIG) received 
              |        | by the FPGA. Units of 20nsec. Maximum delay is 1.3107msec.                                            
        ------+--------+------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_VCAL_GAIN']='''

    0x025C:    WF_VCAL_GAIN - WFMS ADC calibration gain

        The ADC calibration arithmetic uses a piecewise linear algorithm.  The raw ADC voltage range is divided into eight ranges of equal size.  A
        different first order polynomial, (offset + (gain*uncalibrated_value) is applied depending on which of the eight ranges the raw ADC voltage
        falls.
        This per-pin register specifies the WFMS ADC sample calibration gain.  The value of the offset is treated as a postiive Q1.13 number during
        calibration (with uncalibrated samples represented as signed Q0.13 quantity). Only positive gain values can be specified using this register.
        The most significant three bits of the raw ADC sample are used to select the gain value.  The hydrant addresses corresponding to the raw sample
        bits [13:11] (the most significant three bits) is as follows:
        WF_VCAL_GAIN_P  Address 0 :  raw_sample[13:11] == 0x4  (-8192 to -6145)
        WF_VCAL_GAIN_P  Address 1 :  raw_sample[13:11] == 0x5  (-6144 to -4097)
        WF_VCAL_GAIN_P  Address 2 :  raw_sample[13:11] == 0x6  (-4096 to -2049)
        WF_VCAL_GAIN_P  Address 3 :  raw_sample[13:11] == 0x7  (-2048 to -1)
        WF_VCAL_GAIN_P  Address 4 :  raw_sample[13:11] == 0x0  (0 to 2047)
        WF_VCAL_GAIN_P  Address 5 :  raw_sample[13:11] == 0x1  (2048 to 4095)
        WF_VCAL_GAIN_P  Address 6 :  raw_sample[13:11] == 0x2  (4096 to 6143)

        ------+--------+-------------------------------------
          Bit | Name   | Description                         
        ------+--------+-------------------------------------
           14 | VAL_WE |                                     
        ------+--------+-------------------------------------
        13:00 | VAL    | ADC calibration gain specification. 
        ------+--------+------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_VCAL_GAIN_P']='''

    0x02D0:    WF_VCAL_GAIN_P - Pointer for ADC calibration gain hydrant

        This is the address pointer for the WF_VCAL_GAIN per-pin calibration offset data hydrant.

        ------+--------+-----------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                               
        ------+--------+-----------------------------------------------------------------------------------------------------------
           03 | ADR_WE |                                                                                                           
        ------+--------+-----------------------------------------------------------------------------------------------------------
        02:00 | ADR    | 3-bit address pointer for the the per-pin ADC calibration offset hydrant WF_VCAL_GAIN. Each read or       
              |        | write of the WF_VCAL_GAIN hydrant will cause this address pointer to increment by 1.  When it reaches its 
              |        | maximum value, it will roll over to 0.                                                                    
        ------+--------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_VCAL_OFFSET']='''

    0x0258:    WF_VCAL_OFFSET - WFMS ADC calibration offset

        The ADC calibration arithmetic uses a piecewise linear algorithm.  The raw ADC voltage range is divided into eight ranges of equal size.  A
        different first order polynomial, (offset + (gain*uncalibrated_value) is applied depending on which of the eight ranges the raw ADC voltage
        falls.
        This per-pin register specifies the WFMS ADC sample calibration offset.  The value of the offset is treated as a signed Q0.13 number during
        calibration (with uncalibrated samples represented as signed Q0.13 quantity). The most significant three bits of the raw ADC sample are used to
        select the offset value.  The hydrant addresses corresponding to the raw sample bits [13:11] (the most significant three bits) is as follows:
        WF_VCAL_OFFSET_P  Address 0 :  raw_sample[13:11] == 0x4  (-8192 to -6145)
        WF_VCAL_OFFSET_P  Address 1 :  raw_sample[13:11] == 0x5  (-6144 to -4097)
        WF_VCAL_OFFSET_P  Address 2 :  raw_sample[13:11] == 0x6  (-4096 to -2049)
        WF_VCAL_OFFSET_P  Address 3 :  raw_sample[13:11] == 0x7  (-2048 to -1)
        WF_VCAL_OFFSET_P  Address 4 :  raw_sample[13:11] == 0x0  (0 to 2047)
        WF_VCAL_OFFSET_P  Address 5 :  raw_sample[13:11] == 0x1  (2048 to 4095)
        WF_VCAL_OFFSET_P  Address 6 :  raw_sample[13:11] == 0x2  (4096 to 6143)
        WF_VCAL_OFFSET_P  Address 7 :  raw_sample[13:11] == 0x3  (6144 to 8191)
        Note that the reset value of the offset register is 0.  However, there is a fixed 14V offset that is always applied in the FPGA:
        (14V/LSB) = (14V/1.77mV) = 0d7910 = 0x1ee6 .. as a fixed point offset with 1.77mV LSB
        So, the total offset applied to samples during calibration is always the contents of this register, WF_VCAL_OFFSET, plus the fixed 14V offset

        ------+--------+----------------------------------------------
          Bit | Name   | Description                                  
        ------+--------+----------------------------------------------
           14 | VAL_WE |                                              
        ------+--------+----------------------------------------------
        13:00 | VAL    | ADC sample calibration offset specification. 
        ------+--------+---------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WF_VCAL_OFFSET_P']='''

    0x02D4:    WF_VCAL_OFFSET_P - Pointer for ADC calibration offset hydrant

        This is the address pointer for the WF_VCAL_OFFSET per-pin calibration offset data hydrant.

        ------+--------+-------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------------------
           03 | ADR_WE |                                                                                                             
        ------+--------+-------------------------------------------------------------------------------------------------------------
        02:00 | ADR    | 3-bit address pointer for the the per-pin ADC calibration offset hydrant WF_VCAL_OFFSET. Each read or       
              |        | write of the WF_VCAL_OFFSET hydrant will cause this address pointer to increment by 1.  When it reaches its 
              |        | maximum value, it will roll over to 0.                                                                      
        ------+--------+------------------------------------------------------------------------------------------------------------- 
'''
#################################################################################
registry['help']['regs']='''
Name                      |  Address | Description                                                                      
--------------------------+ ---------+----------------------------------------------------------------------------------
BD_CMD_CUR_ADR            |  0x0368  | Current command address                                                          
BD_CMD_MEM                |  0x0360  | Hydrant for Command memory                                                       
BD_CMD_MEM_P              |  0x0364  | Pointer for Command memory                                                       
BD_CMD_STOP_ADR           |  0x035c  | Command Sequence stop address                                                    
BD_CMD_STRT_ADR           |  0x0358  | Command Sequence start address                                                   
BD_CSR                    |  0x0300  | Control and status register                                                      
BD_DAC_COR                |  0x030c  | Cal-corrected version of BD_DAC_REF                                              
BD_DAC_MIRROR             |  0x03ac  | Last value written to the BD_DAC_REF                                             
BD_DAC_REF                |  0x0308  | DAC force voltage value                                                          
BD_DAC_REF_PRIME          |  0x0318  | Synchronized BD_DAC_REF reg update                                               
BD_DAC_STIME              |  0x0310  | DAC settling time                                                                
BD_DCAL                   |  0x031c  | DAC calibration value hydrant                                                    
BD_DCAL_P                 |  0x0320  | Address pointer for DAC cal hydrant                                              
BD_HIST_MEM               |  0x036c  | Per-pin, current history memory hydrant                                          
BD_HIST_MEM_CNT           |  0x0388  | Per-pin, current history memory samp count                                       
BD_HIST_MEM_DMA           |  0x0374  | Current history memory DMA hydrant                                               
BD_HIST_MEM_DMA_CHANS     |  0x0380  | Current history DMA pin participation                                            
BD_HIST_MEM_DMA_P         |  0x0378  | Pointer for current history memory DMA                                           
BD_HIST_MEM_DMA_RDSIZE    |  0x037c  | Current history DMA hydrant read size                                            
BD_HIST_MEM_DMA_STADR     |  0x0384  | Current history DMA start address                                                
BD_HIST_MEM_P             |  0x0370  | Pointer for current history memory hydrant                                       
BD_ICAL                   |  0x0334  | Single-shot current measure cal hydrant                                          
BD_ICAL_P                 |  0x0338  | Address pointer for BD_ICAL                                                      
BD_IPEAK_FV               |  0x0350  | Per-pin, peak current force voltage                                              
BD_IPEAK_MI               |  0x034c  | Per-pin, peak current measurement                                                
BD_IPEAK_TI               |  0x0354  | Per-pin, peak current time increment                                             
BD_OVERI_FV               |  0x0344  | Per-pin, over-current force voltage                                              
BD_OVERI_MI               |  0x0340  | Per-pin, over-current measurement                                                
BD_OVERI_TI               |  0x0348  | Per-pin, over-current time increment                                             
BD_PINS                   |  0x0304  | Pin participation                                                                
BD_RAIL_PWR_SW_TIME       |  0x0314  | DAC amplifier power rail switch settle time                                      
BD_SAMP_ACC               |  0x0330  | Current measurement accumulator                                                  
BD_SAMP_CNT               |  0x0328  | Measure mem sample count                                                         
BD_SAMP_INT               |  0x032c  | Single-shot current measure sample interval                                      
BD_SAMP_MEM               |  0x038c  | Per-pin sample memory hydrant                                                    
BD_SAMP_MEM_DMA           |  0x0394  | Sample memory DMA hydrant                                                        
BD_SAMP_MEM_DMA_CHANS     |  0x03a0  | Sample memory DMA pin participation                                              
BD_SAMP_MEM_DMA_P         |  0x0398  | Pointer for sample memory DMA hydrant                                            
BD_SAMP_MEM_DMA_RDSIZE    |  0x039c  | Sample memory DMA read size                                                      
BD_SAMP_MEM_DMA_STADR     |  0x03a4  | Sample memory DMA start address                                                  
BD_SAMP_MEM_P             |  0x0390  | Pointer for sample memory hydrant                                                
BD_SAMP_SIZE              |  0x0324  | Single-shot current measure sample size                                          
DBG_BD_ADC_SAMP           |  0x03a8  | Per-pin ADC sample                                                               
DBG_BD_IUNCAL             |  0x033c  | Uncalibrated current sample                                                      
DBG_BD_SHARED_BUS         |  0x03b0  | Debug monitor and control for shared bus                                         
DBG_CALSW_STATE           |  0x0514  | Calibration/DCV switch direct access register                                    
DBG_CHSW_STATE            |  0x0510  | Channel switch direct access register                                            
DBG_DACRDAT               |  0x0108  | Shared quad-DAC device SPI read register. Debug only.                            
DBG_DACSPI                |  0x0104  | Shared quad-DAC device SPI write register. Debug only.                           
DBG_LDR_CURRENT_DRIVE_LVL |  0x0618  | Current state of input from DPIN                                                 
DBG_LDR_CURRENT_RX_LVL    |  0x0634  | Per-pin, current output to DPIN                                                  
DBG_LDR_DAC_HI_COR        |  0x0640  | Per-pin, cal'd DAC drive high level                                              
DBG_LDR_DAC_HI_MIRROR     |  0x0648  | Per-pin, last value written to DAC HI                                            
DBG_LDR_DAC_LO_COR        |  0x0644  | Per-pin, cal'd DAC drive low level                                               
DBG_LDR_DAC_LO_MIRROR     |  0x064c  | Per-pin, last value written to DAC LO                                            
DBG_LDR_DAC_RD            |  0x0620  | LIN DAC read                                                                     
DBG_LDR_DAC_WR            |  0x061c  | LIN DAC write                                                                    
DBG_LDR_RX_HI_THRESHOLD   |  0x062c  | Per-pin, receive-path logic 1 level                                              
DBG_LDR_RX_LO_THRESHOLD   |  0x0630  | Per-pin, receive-path logic 0 level                                              
DBG_LDR_SET_DRIVE_LVL     |  0x0650  | Override input from DPIN                                                         
DBG_TD_DAC_COR            |  0x0420  | Per-pin, calibration corrected DAC value                                         
DBG_TD_DAC_MIRROR         |  0x0424  | Per-pin, last value written to the DAC                                           
DBG_TD_DAC_RD             |  0x0414  | Transient DAC read register                                                      
DBG_TD_DAC_WR             |  0x0410  | Transient DAC write register                                                     
DBG_WF_ADC_CLK_PHASE      |  0x0268  | ADC sample clock phase increment                                                 
DBG_WF_SAMP_CAL           |  0x0260  | Per-pin, calibrated ADC sample                                                   
DBG_WF_SAMP_UNCAL         |  0x0264  | Per-pin, uncalibrated ADC sample                                                 
DBG_WF_TREF_BANK_A        |  0x02b8  | Time ref 14-sample group for ADC Bank A                                          
DBG_WF_TREF_BANK_B        |  0x02bc  | Time ref 14-sample group for ADC Bank B                                          
DMA_CPUL                  |  0x0024  | Current DMA Cpu address (lower).                                                 
DMA_CPUU                  |  0x0028  | Current DMA Cpu address (upper)                                                  
DMA_CSR                   |  0x0020  | None                                                                             
DSQ_BASE                  |  0x0038  | None                                                                             
DSQ_CTL                   |  0x0030  | Control and Sequencer debug info                                                 
DSQ_MCTR                  |  0x003c  | Count of 64bit words sent to measure Fifo.                                       
DSQ_MEM                   |  0x0048  | None                                                                             
DSQ_MEM_P                 |  0x004c  | None                                                                             
DSQ_MFIFO                 |  0x0040  | None                                                                             
DSQ_MFIFO_P               |  0x0044  | None                                                                             
DSQ_STAT                  |  0x0034  | Status and Error flags                                                           
EVDSQ                     |  0x00d0  | Data Sequencer Flag map                                                          
EVGEN                     |  0x00d8  | Event Generator                                                                  
EVMAP                     |  0x00d4  | Segment Event to Link Map                                                        
EVRDBG                    |  0x00e4  | Remote Event Debug                                                               
EVRGEN                    |  0x00e0  | Remote Event Generator                                                           
FPGA_DIAG                 |  0x00f8  | FieldNames: B0, B1, B2, B3                                                       
FPGA_REV                  |  0x00fc  | FPGA Revision                                                                    
GPIO                      |  0x007c  | General Purpose IOs                                                              
I2C_CSR                   |  0x0070  | I2C Config, Control, and Status                                                  
I2C_RD                    |  0x0078  | I2C Read                                                                         
I2C_WR                    |  0x0074  | I2C Write                                                                        
ILA_CSR                   |  0x1f00  | ILA Control and Status                                                           
ILA_DAT                   |  0x1f08  | ILA Capture ram data                                                             
ILA_DAT_P                 |  0x1f04  | ILA Capture ram Pointer                                                          
ILA_TRG_HO                |  0x1f18  | ILA Trigger Hold Off                                                             
ILA_TRG_LOC               |  0x1f0c  | ILA Trigger Location                                                             
ILA_TRG_MSK               |  0x1f14  | ILA Trigger data Mask                                                            
ILA_TRG_VAL               |  0x1f10  | ILA Trigger data Value                                                           
ITRG_CSR                  |  0x1fd8  | Input triggers control hydrant                                                   
ITRG_CSR_P                |  0x1fdc  | Input trigger pointer                                                            
JTAG_CSR                  |  0x0060  | Jtag Config, Control, and Status                                                 
JTAG_RD0                  |  0x0068  | JTAG read shifted in data (port 0)                                               
JTAG_RD1                  |  0x006c  | JTAG read shifted in data (port 1)                                               
JTAG_WR                   |  0x0064  | JTAG write                                                                       
LDR_CSR                   |  0x0600  | LIN drive/receive control/status                                                 
LDR_DAC_DRIVE_LVL_HI      |  0x0610  | Per-pin, LIN DAC ref drive-high level                                            
LDR_DAC_DRIVE_LVL_LO      |  0x0614  | Per-pin, LIN DAC ref drive-low level                                             
LDR_DCAL                  |  0x0638  | Per-pin, DAC cal hydrant                                                         
LDR_DCAL_P                |  0x063c  | Pointer for DAC cal hydrant                                                      
LDR_DRIVE_CSR             |  0x0604  | Per-pin, drive control/status                                                    
LDR_DRIVE_MIN_PULSE_WIDTH |  0x060c  | Drive-path minimum pulse width                                                   
LDR_RECEIVE_CSR           |  0x0608  | Per-pin, receive control/status                                                  
LDR_RX_VBUS_CENTER        |  0x0624  | Per-pin, LIN receive mid-point level                                             
LDR_RX_VHYS               |  0x0628  | Per-pin, LIN receive hysteresis                                                  
RSRC_MSK                  |  0x00f0  | Resource Mask hydrant                                                            
RSRC_MSK_P                |  0x00f4  | Resource Mask Hydrant pointer                                                    
SBSLV_REV                 |  0x1ffc  | Seg Bus Slave Revision number                                                    
SBUS_CTL                  |  0x0010  | SegBus Interface: ResourceSize, Timeout value, LinkCal.                          
SBUS_LFSR                 |  0x00e8  | Segbus LFSR test register                                                        
SBUS_LFSRU                |  0x00ec  | Segbus LFSR upper test register                                                  
SBUS_STAT                 |  0x0014  | SegBus Interface Information, Speed readback                                     
SEG_DIAG                  |  0x0000  | FieldNames: B0, B1, B2, B3                                                       
SEG_LFSR                  |  0x0018  | Segment Linear Feedback Shift Register                                           
SEG_LFSRU                 |  0x001c  | Segment LFSR Upper (logically mapped to SEG_LFSR)                                
SEG_STATL                 |  0x0008  | Segment Status (lower 32-bits)                                                   
SEG_STATU                 |  0x000c  | Segment Status (upper 32-bits)                                                   
SPI_CSR                   |  0x0080  | SPI Control, Config and Status                                                   
SPI_RD                    |  0x008c  | SPI Read port. Performs 1, 2 or 3 byte shifts in as a result of the SPI_WR       
SPI_RD_DMA                |  0x0088  | SPI DMA Read port. Performs 32-bit shift and returns data. Can transfer 512 bytes
SPI_WR                    |  0x0084  | SPI Wr port. Performs 0 ... 3 byte writes per access. Input data is shifted in   
STATUS                    |  0x0100  | Global status register                                                           
STP_CSR                   |  0x0058  | StatusPoller control/status register                                             
STP_INSTR                 |  0x0050  | None                                                                             
STP_INSTR_P               |  0x0054  | None                                                                             
SW_CAN_RCLOAD             |  0x0508  | Per-pin, CAN load configuration                                                  
SW_CLAMP_CTRL             |  0x0520  | Clamp switch control                                                             
SW_DUT_CONNECT            |  0x0500  | Per-pin, DUT pin connect/disconnect                                              
SW_LIN_RCLOAD             |  0x0504  | Per-pin, LIN load configuration                                                  
SW_SETTLE_TIME            |  0x051c  | Switch settling time hydrant                                                     
SW_SETTLE_TIME_P          |  0x0518  | SW_SETTLE_TIME hydrant pointer                                                   
TAGDELAY                  |  0x0004  | Tag and Delay Accum value                                                        
TD_CSR                    |  0x0400  | Control and status                                                               
TD_DAC_REF                |  0x0408  | Per-pin transient DAC ref voltage                                                
TD_DAC_STIME              |  0x040c  | Transient DAC settling time                                                      
TD_TRANSIENT              |  0x0404  | Per-pin transient detect settings                                                
TD_VCAL_GAIN              |  0x041c  | Per-pin, DAC voltage calibration gain                                            
TD_VCAL_OFFSET            |  0x0418  | Per-pin, DAC voltage calibration offset                                          
WF_ADC_CLK_ALIGN_A        |  0x0284  | ADC bank A clock edge alignment                                                  
WF_ADC_CLK_ALIGN_B        |  0x0288  | ADC bank B clock edge alignment                                                  
WF_ADC_FRAME_ALIGN_A      |  0x028c  | ADC bank A frame alignment                                                       
WF_ADC_FRAME_ALIGN_B      |  0x0290  | ADC bank B frame alignment                                                       
WF_ADC_TRAIN_A            |  0x0294  | WFMS ADC training register for ADC bank A                                        
WF_ADC_TRAIN_B            |  0x0298  | WFMS ADC training register for ADC bank B                                        
WF_CSR                    |  0x0200  | Control and status                                                               
WF_FALL_LEVEL_HIGH        |  0x0230  | Per-pin, high falling edge search level                                          
WF_FALL_LEVEL_LOW         |  0x0228  | Per-pin, low falling edge search level                                           
WF_FALL_LEVEL_MID         |  0x022c  | Per-pin, mid falling edge search level                                           
WF_I2C_CSR                |  0x026c  | ADC sample clock I2C CSR                                                         
WF_I2C_RD                 |  0x0274  | ADC sample clock I2C Read                                                        
WF_I2C_WR                 |  0x0270  | ADC sample clock I2C Write                                                       
WF_LEVEL_DETECT_SAMP_SZ   |  0x0218  | Search-voltage qualification sample size                                         
WF_PINS                   |  0x0204  | Per-pin WFMS pin participation                                                   
WF_POST_PROC_RES          |  0x0234  | Per-pin, search voltage results hydrant                                          
WF_POST_PROC_RES_CNT      |  0x02c8  | Per-pin, post proc result count                                                  
WF_POST_PROC_RES_P        |  0x0238  | Address pointer for search voltage results                                       
WF_POST_PROC_SAMP_SZ      |  0x0214  | Per-pin, post-processing sample size                                             
WF_POST_PROC_SRCH_RES     |  0x02c0  | Per-pin post-proc search voltage results                                         
WF_POST_PROC_SRCH_RES_P   |  0x02c4  | Address pointer for search voltage results                                       
WF_RISE_LEVEL_HIGH        |  0x0224  | Per-pin, high rising edge search level                                           
WF_RISE_LEVEL_LOW         |  0x021c  | Per-pin, low rising edge search level                                            
WF_RISE_LEVEL_MID         |  0x0220  | Per-pin, mid rising edge search level                                            
WF_SAMP_CNT               |  0x0210  | Per-pin, stored sample count                                                     
WF_SAMP_MEM               |  0x023c  | Per-pin, capture memory hydrant                                                  
WF_SAMP_MEM_DMA           |  0x0244  | Per-pin, capture memory DMA hydrant                                              
WF_SAMP_MEM_DMA_CHANS     |  0x0250  | Per-pin, capture memory DMA mask                                                 
WF_SAMP_MEM_DMA_P         |  0x0248  | Address pointer for capture memory DMA                                           
WF_SAMP_MEM_DMA_RDSIZE    |  0x024c  | Capture memory DMA read size per channel                                         
WF_SAMP_MEM_DMA_STADR     |  0x0254  | Capture memory DMA start address                                                 
WF_SAMP_MEM_P             |  0x0240  | Address pointer for the capture memory                                           
WF_SAMP_SKIP_SZ           |  0x020c  | Capture sample skip size                                                         
WF_SAMP_SZ                |  0x0208  | Capture sample size per sweep                                                    
WF_SPI_CSR                |  0x0278  | ADC SPI CSR                                                                      
WF_SPI_RD                 |  0x0280  | ADC SPI read port                                                                
WF_SPI_WR                 |  0x027c  | ADC SPI write port                                                               
WF_TREF_H2L_RESULT        |  0x02b0  | Per-pin time ref high-to-low transition results                                  
WF_TREF_L2H_RESULT        |  0x02ac  | Per-pin time ref low-to-high transition results                                  
WF_TREF_SAMP_CNT_BANK_A   |  0x02a4  | Bank A time ref memory sample count                                              
WF_TREF_SAMP_CNT_BANK_B   |  0x02a8  | Bank B time ref memory sample count                                              
WF_TREF_SAMP_MEM          |  0x029c  | Time ref capture memory hydrant                                                  
WF_TREF_SAMP_MEM_P        |  0x02a0  | Address pointer for time ref capture memory                                      
WF_TRIG_DELAY             |  0x02b4  | WFMS trigger delay register                                                      
WF_VCAL_GAIN              |  0x025c  | WFMS ADC calibration gain                                                        
WF_VCAL_GAIN_P            |  0x02d0  | Pointer for ADC calibration gain hydrant                                         
WF_VCAL_OFFSET            |  0x0258  | WFMS ADC calibration offset                                                      
WF_VCAL_OFFSET_P          |  0x02d4  | Pointer for ADC calibration offset hydrant                                       
'''
