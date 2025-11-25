#!/usr/bin/python3
# Tue Oct 28 17:15:07 2025
from ..generic.registry import registry
from  ..generic.utils import nohup

#################################################################################
registry['help']['reg']['ACT_SETTLE']='''

    0x0830:    ACT_SETTLE - Active Settle Timer Control

        Specify the number 8 average per sample measurements have to stay within a noise window to be considered settled. A value of 1 would mean that the averaged measurements taken during the first window of active settling falls within the window. A value of ten means that this happens a total of ten times, which means that even if the channel is settled before the active settle starts, at least 10 windows would need to fall within the noise limit for a total of 40us active delay. This value is dynamically computed based on the behavior of the output as observed by the MV for FV settle or MI for FI settle.

        ------+---------+-----------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                   
        ------+---------+-----------------------------------------------------------------------------------------------
           31 | TIMEOUT | Active settle timed out looking for stable output. Write 1 to clear TIMEOUT and VIC_CHAN_BSY. 
        ------+---------+-----------------------------------------------------------------------------------------------
        13:00 | VAL     | 4us LSB settle time max count currently active                                                
        ------+---------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_AMPL']='''

    0x0424:    AWG_AMPL - Waveform Amplitude


        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                         
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL   | The expected amplitude value of the waveform.                                                                                       
              |       | Arbitrary and Sine: the register scales the wave, mostly use for Sine only. Since scaled value could be directly stored in AWG_RAM. 
              |       | Should not use for ramp (set to 0)  -  need to set to 0, since scaling is always in the output path                                 
              |       | 0x0000-> full scale                                                                                                                 
              |       | 0x0001-> LSB                                                                                                                        
              |       | 0xFFFF-> full scale  -  LSB                                                                                                         
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_CSR']='''

    0x0400:    AWG_CSR - Generation Configuration


        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                                                                                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        18:17 | TR_ERR          | `Overflow' errors (errors are cleared by writing 3)                                                                                                                                                                                                                      
              |                 | 0: No trigger error                                                                                                                                                                                                                                                      
              |                 | 1: Start trigger received while AWG_CSR.RUN = 1 :                                                                                                                                                                                                                        
              |                 | Start trigger received while the waveform generator is running is ignored. This error is only valid in CPU start or external start mode.                                                                                                                                 
              |                 | 2: Trigger received less than 4 us after previous trigger :                                                                                                                                                                                                              
              |                 | If a trigger is received within 4 us of the previous trigger, the trigger is ignored. This situation is an error because the minimum DAC update interval is 4 us. This error is only valid in external step trigger mode.                                                
              |                 | 3: Trigger received when AWG is idle :                                                                                                                                                                                                                                   
              |                 | Triggers received when the AWG is idle are ignored. This error is only valid in external start or step modes. In CPU start mode, if a start trigger is received while the waveform generator is not armed, it will be ignored, but a trigger error will not be recorded. 
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | BUSY            | 0: AWG not busy  -  the AWG is idle                                                                                                                                                                                                                                      
              |                 | 1: AWG busy  -  the AWG is armed or running (see ARM and RUN bits below)                                                                                                                                                                                                 
              |                 | The busy bit goes low when the requested number of points and loops has been generated or the AWG_CSR.RUN bit is written to 0.                                                                                                                                           
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | NUM_LOOPS_EN_WE |                                                                                                                                                                                                                                                                          
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | NUM_LOOPS_EN    | This field indicates whether the AWG generates a specified number of loops, or runs continuously until manually stopped                                                                                                                                                  
              |                 | 0: Continuously generate DAC samples until the AWG_CSR.RUN bit is written to 0                                                                                                                                                                                           
              |                 | 1: The total number of waveforms generated is specified in  AWG_NUM_LOOPS. After this number of loops is reached, the waveform output value is no longer updated.                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | TR_WE           |                                                                                                                                                                                                                                                                          
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        12:10 | TR              | Event bus sync line number for user event bus trigger                                                                                                                                                                                                                    
              |                 | 0: Select trigger line 0                                                                                                                                                                                                                                                 
              |                 | 1: Select trigger line 1                                                                                                                                                                                                                                                 
              |                 | ...                                                                                                                                                                                                                                                                      
              |                 | 7: Select trigger line 7                                                                                                                                                                                                                                                 
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | TYPE_WE         |                                                                                                                                                                                                                                                                          
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        08:07 | TYPE            | Type of waveform to be generated                                                                                                                                                                                                                                         
              |                 | 00: Ramp                                                                                                                                                                                                                                                                 
              |                 | 01: Sine                                                                                                                                                                                                                                                                 
              |                 | 10: Arbitrary                                                                                                                                                                                                                                                            
              |                 | 11: Triangle                                                                                                                                                                                                                                                             
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | TR_SRC_WE       |                                                                                                                                                                                                                                                                          
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        05:04 | TR_SRC          | Trigger Source                                                                                                                                                                                                                                                           
              |                 | 0: CPU start trigger  -  Successive DAC samples are generated at frequency of AWG_TRG_TIMER. Internal timer starts running when AWG_CSR.RUN is written to 1 and AWG_CSR.ARM is 1.                                                                                        
              |                 | 1: External start trigger  -  Successive DAC samples are generated at frequency of AWG_TRG_TIMER. Internal timer starts running when external trigger is received and AWG_CSR.ARM is 1.                                                                                  
              |                 | 2: External step trigger  -  One DAC sample is generated per trigger (step mode). Trigger number selected in AWG_CSR.TR                                                                                                                                                  
              |                 | 3: Reserved                                                                                                                                                                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | ARM_WE          |                                                                                                                                                                                                                                                                          
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | ARM             | 0: The waveform generator ignores the internal timer, external triggers and the AWG_CSR.RUN bit                                                                                                                                                                          
              |                 | 1: The waveform generator is ready to be started (see AWG_CSR.RUN)                                                                                                                                                                                                       
              |                 | The ARM bit is cleared when number of samples has been generated, or when AWG_CSR.RUN is written to 0.                                                                                                                                                                   
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | RUN_WE          |                                                                                                                                                                                                                                                                          
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | RUN             | 0: The AWG has not been started                                                                                                                                                                                                                                          
              |                 | 1: The AWG has been started. The AWG must be armed before it can be started.                                                                                                                                                                                             
              |                 | Writing AWG_CSR.RUN to 1. ARM and RUN bits can be written simultaneously (only when TR_SRC=0)                                                                                                                                                                            
              |                 | Reads back 1 when started by external trigger                                                                                                                                                                                                                            
              |                 | This bit can be written to 0 to immediately stop the AWG.                                                                                                                                                                                                                
              |                 | If AWG_CSR.NUM_LOOPS_EN == 1, this bit will be automatically cleared when the AWG has generated all of its requested samples.                                                                                                                                            
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_END']='''

    0x040C:    AWG_END - Waveform Stop Value

        LSB value refer to the section 3.3.5

        ------+-------+-------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                       
        ------+-------+-------------------------------------------------------------------------------------------------------------------
        15:00 | VAL   | For ramp wave, this is the waveform end value.                                                                    
              |       | For triangle wave, this is the waveform peak value.                                                               
              |       | For sine or arbitrary wave, this is the end index or address of the sine table or memory (regardless of the LSB). 
        ------+-------+------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_NUM_LOOPS']='''

    0x0418:    AWG_NUM_LOOPS - Number of Loops


        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                                                                            
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | LOOPS_WE |                                                                                                                                                                                                                                        
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        18:00 | LOOPS    | When AWG_CSR.NUM_LOOPS_EN==1, this register specifies the total number of loops to be generated. Maximum number of loops is 256k. A value of zero means no loops (no waveform generated), a value of one means one loop executed, etc. 
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_NUM_POINTS']='''

    0x0414:    AWG_NUM_POINTS - Number of Points


        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                                         
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | POINTS_WE |                                                                                                                                                                                                     
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        16:00 | POINTS    | Number of samples in the ramp or half cycle of a triangle wave. Maximum number of samples is 64k. A value of zero means zero samples (no waveform generated), a value of one means one sample, etc. 
              |           | Note: The meaning of this field needs to be clarified when support for sine and arbitrary waveforms is added.                                                                                       
        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_RAMDAT']='''

    0x0420:    AWG_RAMDAT - Arbitrary Waveform Ram Data


        ------+-------+-----------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                             
        ------+-------+-----------------------------------------------------------------------------------------
        15:00 | VAL   | Write or read the data stored in RAM at the address specified in register AWG_RAMDAT_P. 
        ------+-------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_RAMDAT_P']='''

    0x041C:    AWG_RAMDAT_P - Arbitrary Waveform Ram Address


        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                        
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | ADR   | The starting address of the RAM which stored the arbitrary waveform values. It increases 1 automatically after write/read the register AWG_RAMDAT. 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_START']='''

    0x0408:    AWG_START - Waveform Start Value

        LSB value refer to the section 3.3.5

        ------+-------+---------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                         
        ------+-------+---------------------------------------------------------------------------------------------------------------------
        15:00 | VAL   | For ramp or triangle wave, this is the waveform start value.                                                        
              |       | For sine or arbitrary wave, this is the start index or address of the sine table or memory (regardless of the LSB). 
        ------+-------+--------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_STEP_SZ']='''

    0x0410:    AWG_STEP_SZ - Waveform Step Size

        For a ramp waveform:
        Step size = (End waveform value  -  Start waveform value) / (number of points  -  1)
        For a triangle waveform:
        Step size = (Peak waveform value  -  Start waveform value) / (number of points in half the triangle waveform)
        LSB is Force (same as AWG_START and AWG_END) LSB divided by 2^16

        ------+-------+--------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                          
        ------+-------+--------------------------------------------------------------------------------------
        31:00 | VAL   | For ramp or triangle wave, this is the voltage step size for successive DAC samples. 
              |       | For sine or arbitrary wave, Bit[31]: 0 = index increment, 1 = index decreasing.      
              |       | Bit[11:0]: step size for index.                                                      
        ------+-------+-------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_TRG_TIMER']='''

    0x0404:    AWG_TRG_TIMER - Internal Trigger Timer

        This register resides in the VIC FPGA. Range of timer is 4 us  -  167.776 ms.
        Due to the AWG data and DAC load signal are sent to the FC FPGA, the min. transition time is around 1.72us x 2.
        For safety, set a minimum interval be 4 us.

        ------+--------+---------------------------------------------
          Bit | Name   | Description                                 
        ------+--------+---------------------------------------------
           24 | VAL_WE |                                             
        ------+--------+---------------------------------------------
        23:00 | VAL    | Value in 10 ns increments                   
              |        | 0: Timer period = 4 us  (250 kHz)           
              |        | 0x1-0xFFFFFF: Timer period = 4 us + VAL*LSB 
              |        | Note: 0xFFFFFF =  167.776 ms (5.96 Hz)      
        ------+--------+--------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BAR5_MRR']='''

    0x0034:    BAR5_MRR - Reserved for handling BAR5 reads

        THIS REGISTER IS NOT IMPLEMENTED AS OF CPIn FW VERSION 1.6.3

        ------+-------+------------------------------------------------------------------------------
          Bit | Name  | Description                                                                  
        ------+-------+------------------------------------------------------------------------------
        31:00 | DAT   | All reads to BAR5 are sent to this segment 0 register address, which returns 
              |       | 0xdeadbad0                                                                   
        ------+-------+------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['BRDCST_EN']='''

    0x0028:    BRDCST_EN - Broadcast enable bits per segment

        THIS REGISTER IS NOT IMPLEMENTED AS OF CPIn FW VERSION 1.6.3

        ------+--------+-------------------------------------
          Bit | Name   | Description                         
        ------+--------+-------------------------------------
           04 | SEG_WE |                                     
        ------+--------+-------------------------------------
        03:00 | SEG    | 3: Seg4 enable for broadcast writes 
              |        | 2: Seg3 enable for broadcast writes 
              |        | 1: Seg2 enable for broadcast writes 
              |        | 0: Seg1 enable for broadcast writes 
        ------+--------+------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BRDCST_MRR']='''

    0x0030:    BRDCST_MRR - Counter for broadcast read

        THIS REGISTER IS NOT IMPLEMENTED AS OF CPIn FW VERSION 1.6.3

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
        15:00 | CNT   | Counts the number of BAR5 space cpu reads since last cleared. 
              |       | Cleared on write any value.                                   
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BRDCST_MRW']='''

    0x002C:    BRDCST_MRW - Counter for broadcast writes

        THIS REGISTER IS NOT IMPLEMENTED AS OF CPIn FW VERSION 1.6.3

        ------+-------+----------------------------------------------------------------
          Bit | Name  | Description                                                    
        ------+-------+----------------------------------------------------------------
        15:00 | CNT   | Counts the number of BAR5 space cpu writes since last cleared. 
              |       | Cleared on write any value.                                    
        ------+-------+---------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BRD_CSR']='''

    0x0208:    BRD_CSR - Board Control Register

        This register resides in the VIC FPGA.

        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                                                                               
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | IE_WE          |                                                                                                                                                                                           
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | IE             | Ignore Errors                                                                                                                                                                             
              |                | 0 - load board present error, cable error and PS IRQ error reset all relays controlled by the FPGA.                                                                                       
              |                | 1 - load board present error, cable error and PS IRQ error don't affect relays controlled by the FPGA.                                                                                    
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        17:16 | FCBUS_IF_BUSY  | Read - FCBus Interface busy bit                                                                                                                                                           
              |                | Bit 17 - channel 2.                                                                                                                                                                       
              |                | Bit 16 - channel 1                                                                                                                                                                        
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        11:10 | CH_TO          | Write 1 to clear corresponding channel TimeOut bit.                                                                                                                                       
              |                | Read - 1 indicate the FPGA did NOT get read data back after sending the channel register read command.                                                                                    
              |                | Bit 9 - channel 2.                                                                                                                                                                        
              |                | Bit 8 - channel 1.                                                                                                                                                                        
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | LB_PRESENT_ERR | This error will reset all relays controlled by the FPGA, gate off LoZ, and prevent gating on.                                                                                             
              |                | Write 1 to clear error                                                                                                                                                                    
              |                | Read  -  load board present error                                                                                                                                                         
              |                | 1  -  lost load board present signal while gated on                                                                                                                                       
              |                | 0  -  no error                                                                                                                                                                            
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | LB_PRESENT     | 1  -  on, 0  -  off                                                                                                                                                                       
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | CABLE_ERR2     | Chan2 (same define as chan1)                                                                                                                                                              
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | CABLE_ERR1     | This chan1 error will reset all relays controlled by the FPGA.                                                                                                                            
              |                | Write 1 to clear cable_err                                                                                                                                                                
              |                | Read - cable_err.                                                                                                                                                                         
              |                | 1  -  cable was absent when attempting to enable power supply                                                                                                                             
              |                | 0  -  no cable error                                                                                                                                                                      
              |                | Note: Any time CABLE_ERR is written to 1 will initiate a cable check, regardless of whether the error bit was set.                                                                        
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | CABLE_CHECK2   | Cable check bit for chan 2 (same definition as chan1)                                                                                                                                     
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | CABLE_CHECK1   | Cable check chan1 bit.  1  -  cable present, 0  -  cable not present                                                                                                                      
              |                | FW will perform a cable check (checking the power supply SPI bus integrity) when exiting reset condition or when CABLE_ERR is written to `1' (regardless of whether CABLE_ERR was active) 
              |                | If both CABLE_ERR and CABLE_CHECK are 0, then the SPI bus check is in progress.                                                                                                           
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | PS_IRQ_ERR     | This error will reset all relays controlled by the FPGA.                                                                                                                                  
              |                | Write 1 to clear ps_irq_err                                                                                                                                                               
              |                | Read - ps_irq_err                                                                                                                                                                         
              |                | 1  -  lost fan power or over temp for more than specify time (ex. 5ms)                                                                                                                    
              |                | 0  -  no error                                                                                                                                                                            
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | PS_IRQ_CHECK   | Fan/Temp power supply check bit                                                                                                                                                           
              |                | 1  -  power supply error                                                                                                                                                                  
              |                | 0  -  no power supply error conditions                                                                                                                                                    
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | PER_SAMPLE_WE  |                                                                                                                                                                                           
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | PER_SAMPLE     | Use bit30 of dig_mv/mi_data and DDR capture data as per-sample UNF_OVF data                                                                                                               
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CALBUS']='''

    0x0020:    CALBUS - CSR for CALBUS control and timer


        ------+-----------+----------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                            
        ------+-----------+----------------------------------------------------------------------------------------
           31 | CVAL_WE   |                                                                                        
        ------+-----------+----------------------------------------------------------------------------------------
        30:16 | CVAL      | Timer count down value, in 1us increments. This is loaded into the cal settling timer  
              |           | anytime the relay outputs change via the XCAL_CSR register, or a cal_bus_rst.  Default 
              |           | 5000=5000*1uS=5mS                                                                      
        ------+-----------+----------------------------------------------------------------------------------------
           12 | STORE_ALL | 1: Writing '1' to this bit forces an update of CPI and segment relay count values in   
              |           | non-volatile RAM. The worst case completion time for this operation is 41 ms.          
              |           | 0: No operation                                                                        
        ------+-----------+----------------------------------------------------------------------------------------
           11 | CBRST     | Read back of the state of the CALBUSRST signal                                         
        ------+-----------+----------------------------------------------------------------------------------------
           10 | CBUSY     | Indicates that the Cal relay settling timer is non-zero                                
        ------+-----------+----------------------------------------------------------------------------------------
           09 | G_WE      |                                                                                        
        ------+-----------+----------------------------------------------------------------------------------------
           08 | G         | Backplane to instrument guard DC cal relay control                                     
              |           | 1=closed, 0=open  Reset to the default value if CALBUSRST is received                  
        ------+-----------+----------------------------------------------------------------------------------------
           07 | LS_WE     |                                                                                        
        ------+-----------+----------------------------------------------------------------------------------------
           06 | LS        | Backplane to instrument low sense DC cal relay control                                 
              |           | 1=closed, 0=open  Reset to the default value if CALBUSRST is received                  
        ------+-----------+----------------------------------------------------------------------------------------
           05 | HS_WE     |                                                                                        
        ------+-----------+----------------------------------------------------------------------------------------
           04 | HS        | Backplane to instrument high sense DC cal relay control                                
              |           | 1=closed, 0=open  Reset to the default value if CALBUSRST is received                  
        ------+-----------+----------------------------------------------------------------------------------------
           03 | LF_WE     |                                                                                        
        ------+-----------+----------------------------------------------------------------------------------------
           02 | LF        | Backplane to instrument low force DC cal relay control                                 
              |           | 1=closed, 0=open  Reset to the default value if CALBUSRST is received                  
        ------+-----------+----------------------------------------------------------------------------------------
           01 | HF_WE     |                                                                                        
        ------+-----------+----------------------------------------------------------------------------------------
           00 | HF        | Backplane to instrument high force DC cal relay control                                
              |           | 1=closed, 0=open  Reset to the default value if CALBUSRST is received                  
        ------+-----------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CHAN_RW_STAT']='''

    0x0628:    CHAN_RW_STAT - Measurement count register (per-channel).

        This register resides in the VIC FPGA. **FIXME: Obsolete w/ MAX11198 / For FPVI Measure Error Checks

        ------+---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                                                                                  
        ------+---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:08 | WRREQ_IN_MEAS | Increment when writing to a channel register when measuring is going on, i.e., from when the user programs the sample register to when the FPGA has received enough samples. 
              |               | Write 0 to clear it.                                                                                                                                                         
        ------+---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | RDREQ_IN_MEAS | Increment when reading a channel register when measuring is going on, i.e., from when the user programs the sample register to when the FPGA has received enough samples.    
              |               | Write 0 to clear it.                                                                                                                                                         
        ------+---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH_CDAC']='''

    0x031C:    CH_CDAC - Clamp DAC Channel

        This register resides in the FC FPGA.
        NOTE: Pos and Neg clamp can be written in any order. One or the other or both may be written before CH_FMODE.LD=1, which updates the CDAC output (so the output update can be coordinated with a range change).

        ------+--------+----------------------------------------------------
          Bit | Name   | Description                                        
        ------+--------+----------------------------------------------------
           15 | R1     | 0 = DAC B (Neg Clamp)                              
              |        | 1 = DAC A (Pos Clamp)                              
        ------+--------+----------------------------------------------------
        13:00 | C_DATA | Clamp DAC Data.                                    
              |        | The read data source depends on the CH_CSR2.R1_R0. 
        ------+--------+---------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_CSR']='''

    0x0600:    CH_CSR - Channel Reset Register

        This register resides in the VIC FPGA.

        ------+----------+---------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                     
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------
           03 | LOAD_DAC | 1 - write to channel load_dac bit to execute the DAC value setting, and auto-clear to 0.                                        
              |          | If readback data is 1, it means all channels' DAC are busy and waits for the busy de-asserted. This read is the global process. 
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------
           01 | FIFO_RST | Reset signal for FIFO of each channel.                                                                                          
              |          | 1 - reset FIFO and FIFO_SMPL_CNT.FIFO_CNT.                                                                                      
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------
           00 | RST      | Reset signal for FC of each channel.                                                                                            
              |          | 1 - generate a pulse to reset FC FPGA                                                                                           
        ------+----------+--------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_CSR1']='''

    0x0304:    CH_CSR1 - First Control and status register

        This register resides in the FC FPGA.

        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                          
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | SM_BUSY   | 1  -  measure state machine busy                                                                                                                     
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | SAMPLE_ST | Sample counter status                                                                                                                                
              |           | Write                                                                                                                                                
              |           | 1  -  Pulse clear                                                                                                                                    
              |           | a. acquired sample number counter                                                                                                                    
              |           | b. sample number to be acquired                                                                                                                      
              |           | c. acquired sample counter in VIC_FPGA, FIFO_SMPL_CNT.SMPL_CNT.                                                                                      
              |           | Read                                                                                                                                                 
              |           | 1  -  acquired sample count less than required sample                                                                                                
              |           | 0  -  acquired sample count greater or equal to require sample                                                                                       
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
        13:12 | MEAS_ERR  | **FIXME: obsolete w/ MAX11198                                                                                                                        
              |           | Write                                                                                                                                                
              |           | 1  -  Pulse clear measure errors                                                                                                                     
              |           | Read                                                                                                                                                 
              |           | Bit 13  -  1  -  didn't detect negative edge of busy                                                                                                 
              |           | Bit 12  -  1  -  sync conversion pulses are too close to each other and there is not enough time for sampling. Some pulses are ignored. Mode 3 only. 
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | CLT_WE    |                                                                                                                                                      
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | CLT       | Current limit test. See Section 3.19 for information related to AMP_OUT.                                                                             
              |           | Controls two outputs from FC:                                                                                                                        
              |           | 0: IMEAS_MUX_EN=1 and MUX_AMP_OUT=0                                                                                                                  
              |           | 1: IMEAS_MUX_EN=0 and MUX_AMP_OUT=1                                                                                                                  
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | GATE_ST   | Gate status determined by FC                                                                                                                         
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
        07:05 | WDOG_SM   | 000  -  Idle                                                                                                                                         
              |           | 001  -  Gate on                                                                                                                                      
              |           | 010  -  Gate off                                                                                                                                     
              |           | 011  -  gate on error                                                                                                                                
              |           | 100  -  gate off error                                                                                                                               
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
        04:03 | WDOG_ERR  | Write bit [3]                                                                                                                                        
              |           | 1  -  Reset watchdog. Pulse clear watch dog errors                                                                                                   
              |           | Read                                                                                                                                                 
              |           | Bit 4  -  1  -  was duty cycle error, not used any more                                                                                              
              |           | Bit 3  -  1  -  gate on error                                                                                                                        
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
        02:01 | CLAMP_ERR | Write bit [1]                                                                                                                                        
              |           | 1  -  Pulse clear clamp errors                                                                                                                       
              |           | Read                                                                                                                                                 
              |           | Bit 2  -  1  -  negative clamp error                                                                                                                 
              |           | Bit 1  -  1  -  positive clamp error                                                                                                                 
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | CH_RST    | Reset FC FPGA                                                                                                                                        
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH_CSR2']='''

    0x0308:    CH_CSR2 - Second Control and status register

        This register resides in the FC FPGA.

        ------+---------------+-------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                             
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------
           15 | DM_WE         |                                                                                                                         
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------
           14 | DM            | User mod  or debug mode                                                                                                 
              |               | 0  -  user mode, FPGA controls duty cycle and on time                                                                   
              |               | 1  -  debugging mode, no control                                                                                        
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------
           13 | PULSE_MODE_WE |                                                                                                                         
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------
           12 | PULSE_MODE    | Duty table Region (3,4) (2,4) and (2,5) mode control                                                                    
              |               | 0  -  continuous mode (Reserved when CH_FMODE.I_RANGE=30A)                                                              
              |               | 1  -  pulse mode                                                                                                        
              |               | If on 30A range, attempting to write 0 will be ignored. If 0 and I_RANGE changed to 30A, this field will be reset to 1  
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------
           11 | DRIVE_L_WE    |                                                                                                                         
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------
           10 | DRIVE_L       | Whether to drive LOW to i0_monitor_ch to i4_monitor_ch and v1_monitor_ch to v4_monitor_ch                               
              |               | 0  -  FC is allowed to drive them strong 0 under certain conditions. The details are ,                                  
              |               | Drive all monitor signals LOW if automatic mode, or software requires gate off, or current range is below 500mA.        
              |               | In addition                                                                                                             
              |               | Drive i0_monitor low when current range is 5A                                                                           
              |               | Drive i1-4 monitor low when current range is 500mA                                                                      
              |               | 1  -  FC is not allowed to drive them, in another word, they are all driven by the outputs of comparators on the board. 
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------
           07 | R1_WE         |                                                                                                                         
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------
           06 | R1            | Clamp DAC read Register select                                                                                          
              |               | R1 == 0, select register N Clamp DAC to read                                                                            
              |               | R1 == 1, select register P Clamp DAC to read                                                                            
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------
           03 | LLS_WE        |                                                                                                                         
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------
           02 | LLS           | // Moved from RLY register                                                                                              
              |               | 0 - open RLY_LOCAL_LS_CH for channel,                                                                                   
              |               | 1 - close RLY_LOCAL_LS_CH for channel                                                                                   
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------
           01 | HS_RLY_WE     |                                                                                                                         
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------
           00 | HS_RLY        | 0  -  open local high sense relay, 1  -  close local high sense relay                                                   
        ------+---------------+------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_FDAC']='''

    0x0310:    CH_FDAC - Force DAC for channel

        This register resides in the FC FPGA.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        15:00 | F_DATA | Force Data   
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['CH_FDAC_IMM']='''

    0x0314:    CH_FDAC_IMM - Force DAC with immediate update

        This register functions identically to the CH_FDAC, followed by a write to CH_FMODE.LD=1 for immediate load. This is used for AWG updates and loss of LB_PRESENT to simplify sending FDAC writes to the FC that don't change anything other than the force DAC output.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        15:00 | F_DATA | Force Data   
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['CH_FMODE']='''

    0x030C:    CH_FMODE - Force mode controls for channel

        This register resides in the FC FPGA.

        ------+------------+--------------------------------------------------------------------------------
          Bit | Name       | Description                                                                    
        ------+------------+--------------------------------------------------------------------------------
           15 | LD         | 1  -  a pulse to load the DAC and range setting simultaneously                 
        ------+------------+--------------------------------------------------------------------------------
           14 | ST         | Status                                                                         
              |            | 1  -  current DAC value or range setting has been changed, but not loaded yet. 
              |            | 0  -  current DAC value and range setting values are loaded.                   
        ------+------------+--------------------------------------------------------------------------------
           13 | AC_WE      |                                                                                
        ------+------------+--------------------------------------------------------------------------------
           12 | AC         | Ammeter compensation enable                                                    
        ------+------------+--------------------------------------------------------------------------------
           11 | I_RANGE_WE |                                                                                
        ------+------------+--------------------------------------------------------------------------------
        10:08 | I_RANGE    | 000  -  5uA                                                                    
              |            | 001  -  50uA                                                                   
              |            | 010  -  500uA                                                                  
              |            | 011  -  5mA                                                                    
              |            | 100  -  50mA                                                                   
              |            | 101  -  500mA                                                                  
              |            | 110  -  5A                                                                     
              |            | 111  -  30A (CH_CSR2.PULSE_MODE will be reset to 1 on 30A range)               
        ------+------------+--------------------------------------------------------------------------------
           07 | BW_MUX_WE  |                                                                                
        ------+------------+--------------------------------------------------------------------------------
        06:04 | BW_MUX     | Bandwidth mux                                                                  
              |            | 000  -  S1                                                                     
              |            | 001  -  S2                                                                     
              |            | 010  -  S3                                                                     
              |            | 011  -  S4                                                                     
              |            | 100  -  S5                                                                     
              |            | 101  -  S6                                                                     
              |            | 110  -  S7                                                                     
              |            | 111  -  S8                                                                     
        ------+------------+--------------------------------------------------------------------------------
           03 | F_RANGE_WE |                                                                                
        ------+------------+--------------------------------------------------------------------------------
        02:00 | F_RANGE    | 000  -  invalid                                                                
              |            | 001  -  force voltage, range 2.5 V                                             
              |            | 010  -  force voltage, range 5 V                                               
              |            | 011  -  force voltage, range 10 V                                              
              |            | 100  -  force voltage, range 25 V                                              
              |            | 101  -  force voltage, range 60 V                                              
              |            | 110  -  force current mode                                                     
              |            | 111  -  invalid                                                                
        ------+------------+-------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_GATE_OFF']='''

    0x0330:    CH_GATE_OFF - Gate off register in channel

        This register resides in the FC FPGA.
        NOTE: MEAS_TYPE_SEL uses both bits for legacy fifo measure selection. Only bit[5] is used for external analog switches (C33_FC2AD_V_MEASURE_CH, C33_FC2AD_MEAS_RAIL_CH) for the voltage measure ADC input. Thus 0/1 will select channel output voltage and 2/3 will select rail voltage for the MV ADC. The MI ADC will always measure channel current.

        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                                                              
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------
           15 | G_OFF_MODE_WE    |                                                                                                                                          
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------
        14:13 | G_OFF_MODE       | M1  -  Gate off Mode                                                                                                                     
              |                  | 0  -  low Z gate off, equivalent to FV 0                                                                                                 
              |                  | 1  -  high Z gate off, equivalent to FI 0                                                                                                
              |                  | M0  -  Reserved                                                                                                                          
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------
           06 | MEAS_TYPE_SEL_WE |                                                                                                                                          
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------
        05:04 | MEAS_TYPE_SEL    | 00: measure voltage                                                                                                                      
              |                  | 01: measure current                                                                                                                      
              |                  | 10: measure rail voltage                                                                                                                 
              |                  | 11: invalid                                                                                                                              
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------
           03 | SP_WE            |                                                                                                                                          
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------
           02 | SP               | Unused bit                                                                                                                               
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------
           01 | IS_WE            |                                                                                                                                          
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------
           00 | IS               | Enable I-Slaving this channel to a master channel.  Not applicable to channel 1. Specific master selected via relays in VIC RLY_I_SHARE. 
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH_GDAC']='''

    0x0318:    CH_GDAC - Gate off DAC for channel

        This register resides in the FC FPGA.

        ------+--------+-------------------
          Bit | Name   | Description       
        ------+--------+-------------------
        15:00 | G_DATA | Gate off DAC Data 
        ------+--------+------------------- 
'''

#################################################################################
registry['help']['reg']['CH_MDLY']='''

    0x0328:    CH_MDLY - Delay between two samplings for channel

        This register resides in the FC FPGA.
        The ADC conversion has the default delay time, 0.5us (50=0.5us/100MHz). The CH_MDLY.INTERVAL stands for the delay between 2 samples.

        ------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                                   
        ------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        14:00 | INTERVAL | Number of clock cycles between two samplings                                                                                                                                                  
              |          | Unsigned delay with LSB of 10nS. Fractional delay is accumulated for the intra reading delays to allow arbitrary frequencies. 0 is the minimum delay of 500nS, 50 is 1uS, 125 is 1.75uS, etc. 
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_MISC']='''

    0x033C:    CH_MISC - gate on off counter register

        This register resides in the FC FPGA.

        ------+-------+----------------------------
          Bit | Name  | Description                
        ------+-------+----------------------------
        15:00 | DATA  | Gate_on_off_cnt, read only 
        ------+-------+---------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_MMODE']='''

    0x0320:    CH_MMODE - Measure mode controls for channel

        This register resides in the FC FPGA.

        ------+--------------+---------------------------------------------
          Bit | Name         | Description                                 
        ------+--------------+---------------------------------------------
           10 | MEAS_MODE_WE |                                             
        ------+--------------+---------------------------------------------
        09:08 | MEAS_MODE    | Measurement mode for channel                
              |              | 0x  -  CPU trigger, measure mode 1.         
              |              | 10  -  Start trigger, measure mode 2.       
              |              | 11  -  Step trigger, measure mode 3.        
        ------+--------------+---------------------------------------------
           07 | MEAS_GAIN_WE |                                             
        ------+--------------+---------------------------------------------
        06:04 | MEAS_GAIN    | Aka MV_RNG                                  
              |              | 000  -  60V range                           
              |              | 001  -  25V range                           
              |              | 010  -  10V range                           
              |              | 011  -  5V range                            
              |              | 100  -  NC                                  
              |              | 101  -  100mV range                         
              |              | 110  -  1V range                            
              |              | 111  -  2.5V range                          
        ------+--------------+---------------------------------------------
           03 | MEAS_RAIL_WE |                                             
        ------+--------------+---------------------------------------------
           02 | MEAS_RAIL    | 0 -measure negative rail,                   
              |              | 1- measure positive rail                    
        ------+--------------+---------------------------------------------
           01 | MV_GND_WE    |                                             
        ------+--------------+---------------------------------------------
           00 | MV_GND       | 0  -  Normal MV, 1  -  Measure Ground Noise 
        ------+--------------+--------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_MONITOR']='''

    0x0338:    CH_MONITOR - Current and voltage monitor for channel

        This register resides in the FC FPGA.

        ------+----------------+-----------------------------------------------------------------
          Bit | Name           | Description                                                     
        ------+----------------+-----------------------------------------------------------------
           10 | I_CLMP_TEST_WE |                                                                 
        ------+----------------+-----------------------------------------------------------------
           09 | I_CLMP_TEST    | Write 1 to set the I_meas_mux controls to 3'b111 (8th input)    
        ------+----------------+-----------------------------------------------------------------
        08:04 | I_MON          | Filtered current monitor inputs                                 
              |                | I4_monitor, I3_monitor, I2_monitor, I1_monitor, I_monitor_500mA 
        ------+----------------+-----------------------------------------------------------------
        03:00 | V_MON          | Filtered voltage monitor inputs                                 
              |                | v4_monitor, v3_monitor, v2_monitor, v1_monitor                  
        ------+----------------+----------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_MSMPL']='''

    0x0324:    CH_MSMPL - Number of samples to be acquired in channel

        This register resides in the FC FPGA.
        Register content = desired sample number. Maximum 8192.

        ------+-------+------------------------------------------------------
          Bit | Name  | Description                                          
        ------+-------+------------------------------------------------------
        14:00 | VAL   | How many samples to be acquired for each measurement 
        ------+-------+------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH_MSMPL_CNT']='''

    0x032C:    CH_MSMPL_CNT - Number of samples acquired in channel

        This register resides in the FC FPGA.
        Register content = desired sample number. Maximum 8192

        ------+--------------+-------------------------------------------------------------
          Bit | Name         | Description                                                 
        ------+--------------+-------------------------------------------------------------
        14:00 | M_SAMPLE_CNT | Number of acquired measurement samples for each measurement 
        ------+--------------+------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_REV']='''

    0x0300:    CH_REV - Rev of floating FPGA on Channel

        This register resides in the FC FPGA.

        ------+-------+-----------------------
          Bit | Name  | Description           
        ------+-------+-----------------------
        15:00 | REV   | Channel FPGA Revision 
              |       | 15:12 - Major         
              |       | 11:8   - Minor        
              |       | 7:0     - Build       
        ------+-------+----------------------- 
'''

#################################################################################
registry['help']['reg']['CH_TDAC_DATA']='''

    0x0340:    CH_TDAC_DATA - Threshold DAC data register CH

        This register resides in the FC FPGA.

        ------+---------+-----------------------------------------------
          Bit | Name    | Description                                   
        ------+---------+-----------------------------------------------
        15:00 | TH_DATA | Threshold DAC data register.                  
              |         | Write this before corresponding THR_CTRL reg. 
        ------+---------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_THR_CTRL']='''

    0x0344:    CH_THR_CTRL - Threshold control register CH

        This register resides in the FC FPGA.

        ------+------------+--------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                
        ------+------------+--------------------------------------------------------------------------------------------
           14 | CLR        | DAC CLR_N input. Write 1 to clear the DAC. See the datasheet for timing.                   
        ------+------------+--------------------------------------------------------------------------------------------
           13 | LDAC       | DAC LDAC_N input. Write 1 to modify the DAC output(s).                                     
        ------+------------+--------------------------------------------------------------------------------------------
           12 | DAC_REG_WE |                                                                                            
        ------+------------+--------------------------------------------------------------------------------------------
        11:10 | DAC_REG    | AD5752 DAC register select (see datasheet reg1 and reg0 bits)                              
              |            | 00  -  DAC register                                                                        
              |            | 01  -  Output Range Select register                                                        
              |            | 10  -  Power Control register                                                              
              |            | 11  -  Control register                                                                    
        ------+------------+--------------------------------------------------------------------------------------------
           09 | DAC_ADR_WE |                                                                                            
        ------+------------+--------------------------------------------------------------------------------------------
        08:06 | DAC_ADR    | AD5752 DAC address (see datasheet).                                                        
              |            | 000  -  DAC A sets the level for high threshold. For Voltage low threshold for Current     
              |            | 010  -  DAC B sets the level for low threshold. For Voltage High threshold for Currenta    
              |            | 100  -  Both DAC A and DAC B                                                               
        ------+------------+--------------------------------------------------------------------------------------------
           05 | LTCH_H     | High latch. Writing 1 clears both hi and low latches                                       
        ------+------------+--------------------------------------------------------------------------------------------
           04 | LTCH_L     | Low latch. Writing 1 clears both hi and lo latches                                         
        ------+------------+--------------------------------------------------------------------------------------------
           03 | MUX_WE     |                                                                                            
        ------+------------+--------------------------------------------------------------------------------------------
        02:00 | MUX        | Transient input mux control. Keep only one active bit.                                     
              |            | 001  -  ground                                                                             
              |            | 010  -  voltage transient detect                                                           
              |            | 100  -  current transient detect  (note high / low signal swap in diagram due to polarity) 
              |            | the rest is illegal                                                                        
        ------+------------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CKR_RST']='''

    0x0018:    CKR_RST - Generate global and downstream reset


        ------+----------+--------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                      
        ------+----------+--------------------------------------------------------------------------------------------------
           03 | PCIE_RST | 1 = reconfiguration and reset to PCIe Core. This pin will be disabled when FPGA pin              
              |          | B6 is floating or tied high. When pin B6 is tied low indicating this is a THCTL CPIn, this bit   
              |          | is enabled and can be used to reconfigure the PCIe core to standard BAR configuration. When pin  
              |          | B6 is tied low, the power up configuration has all six BARs enabled with the following settings: 
              |          | BARs[5:0] = 256MB, 128MB, 64MB, 32MB, BAR1 select, 32KB.                                         
              |          | Standard BAR configuration when pin B6 is floating or high, or this bit is set:                  
              |          | BARs[5:3] = disabled                                                                             
              |          | BARs[2:0] = BAR2 select, BAR1 select, 32KB.                                                      
        ------+----------+--------------------------------------------------------------------------------------------------
           02 | SDR_RST  | 1 =  reset to SDRAM IP interface                                                                 
        ------+----------+--------------------------------------------------------------------------------------------------
           01 | LCL_RST  | 1 =  reset to output pin for downstream FPGA                                                     
        ------+----------+--------------------------------------------------------------------------------------------------
           00 | GLBL_RST | 1 =  reset CPIN excluding PCIe fabric and PLLs                                                   
        ------+----------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['COEFF_CAL']='''

    0x081C:    COEFF_CAL - Data for calibration coefficients

        The third order coefficients are all accessible by this hydrant. Sets of the parameters are repeated for each of the voltage and current ranges. All are 16bits and all but C1 coefficients are signed 2s-Comp. The C1 coefficients are unsigned with gain of 1 (NOTE: the DAC code is inverted for all MV/MI except the 100mV range) represented by 0x8000. For voltage calibration without common mode, Ref  is the MV/MI reference value, Cal is the calibrated value and c0-c3 are the calibration coefficients. MI and MV calibration uses third order calibration without common mode:
        Cal=c0+c1215(Ref)+c2230Ref2+c3245Ref3
        ROUNDING: Rounding is performed by the calibration engine to 16bits. .

        ------+--------+----------------------------------------------------------------------------
          Bit | Name   | Description                                                                
        ------+--------+----------------------------------------------------------------------------
        15:00 | CALDAT | Calibration Coefficient                                                    
              |        | 0-3: apply to M100MV                                                       
              |        | 4-7, 8-11, 12-15, 16-19, 20-23, 24-27: M1V  -  M60V                        
              |        | MV defaults: C1=0x8000 is 1                                                
              |        | 96-99: apply to MI M5UA (c0,c1,c2,c3)                                      
              |        | 100-103, 104-107, 108-111, 112-115, 116-119, 120-123, 124-127: M5UA - M30A 
              |        | MI defaults: C1=0x8000 is 1                                                
        ------+--------+---------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['COEFF_CAL_P']='''

    0x0820:    COEFF_CAL_P - Coefficient Calibration index

        Pointer for the COEFF_CAL hydrant. SW is responsible to set this to a valid value when accessing the COEFF_CAL and only expect normal automatic incrementing. SW should not assume that it will reset itself or wrap at any point.

        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        08:00 | PTR   | Pointer to the coefficient ram for reading contents 
        ------+-------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_ANY_REG']='''

    0x0274:    DBG_ANY_REG - Spare read only register

        This register resides in the VIC FPGA.

        ------+-------+-------------------------------------
          Bit | Name  | Description                         
        ------+-------+-------------------------------------
        31:16 | STAT  | Readback                            
        ------+-------+-------------------------------------
        15:00 | DATA  | Any register data                   
              |       | "DEBUG ONLY - NOT FOR SOFTWARE USE" 
        ------+-------+------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_AWG_OUTPUT']='''

    0x04F8:    DBG_AWG_OUTPUT - Current Output Data

        LSB value refer to the section 3.3.5

        ------+-------+-----------------------------------------------------------------------
          Bit | Name  | Description                                                           
        ------+-------+-----------------------------------------------------------------------
        31:00 | VAL   | This value is the last value sent to the DAC. The format is:          
              |       | {sign bit, 15-bits of integer value, and 16-bits of fractional value} 
        ------+-------+----------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_AWG_STATE']='''

    0x04FC:    DBG_AWG_STATE - Firmware Debug Register

        Used for firmware debug only. This register is not for software use.

        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CAL_HFLF']='''

    0x07F8:    DBG_CAL_HFLF - Segment cal bus relay controls for HF/LF (seg1 only)

        Debug level control of per segment Cal RELAY signals.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG/CAL ONLY  -  NOT FOR SOFTWARE USE.
        --------------------------------------------------------------------------------
        THIS IS ONLY AVAILBLE ON Segment 1

        ------+-----------------+-------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                         
        ------+-----------------+-------------------------------------------------------------------------------------
           20 | GND_CAL_WE      |                                                                                     
        ------+-----------------+-------------------------------------------------------------------------------------
           19 | GND_CAL         | Relay driver (1 enables relay, 0 disables)                                          
              |                 | Note: this relay is directly controlled output (since it needs to reset as enabled) 
        ------+-----------------+-------------------------------------------------------------------------------------
           18 | HF_CAL_30A_WE   |                                                                                     
        ------+-----------------+-------------------------------------------------------------------------------------
        17:14 | HF_CAL_30A      | Relay driver (1 enables relay, 0 disables)                                          
        ------+-----------------+-------------------------------------------------------------------------------------
           13 | HF_CAL_5A_WE    |                                                                                     
        ------+-----------------+-------------------------------------------------------------------------------------
           12 | HF_CAL_5A       | Relay driver (1 enables relay, 0 disables)                                          
        ------+-----------------+-------------------------------------------------------------------------------------
           11 | HF_CAL_500MA_WE |                                                                                     
        ------+-----------------+-------------------------------------------------------------------------------------
           10 | HF_CAL_500MA    | Relay driver (1 enables relay, 0 disables)                                          
        ------+-----------------+-------------------------------------------------------------------------------------
           09 | HF_CAL_50MA_WE  |                                                                                     
        ------+-----------------+-------------------------------------------------------------------------------------
           08 | HF_CAL_50MA     | Relay driver (1 enables relay, 0 disables)                                          
        ------+-----------------+-------------------------------------------------------------------------------------
           07 | HF_CAL_5MA_WE   |                                                                                     
        ------+-----------------+-------------------------------------------------------------------------------------
           06 | HF_CAL_5MA      | Relay driver (1 enables relay, 0 disables)                                          
        ------+-----------------+-------------------------------------------------------------------------------------
           05 | HF_CAL_500UA_WE |                                                                                     
        ------+-----------------+-------------------------------------------------------------------------------------
           04 | HF_CAL_500UA    | Relay driver (1 enables relay, 0 disables)                                          
        ------+-----------------+-------------------------------------------------------------------------------------
           03 | HF_CAL_50UA_WE  |                                                                                     
        ------+-----------------+-------------------------------------------------------------------------------------
           02 | HF_CAL_50UA     | Relay driver (1 enables relay, 0 disables)                                          
        ------+-----------------+-------------------------------------------------------------------------------------
           01 | HF_CAL_5UA_WE   |                                                                                     
        ------+-----------------+-------------------------------------------------------------------------------------
           00 | HF_CAL_5UA      | Relay driver (1 enables relay, 0 disables)                                          
        ------+-----------------+------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CAL_HSLS']='''

    0x07F4:    DBG_CAL_HSLS - Segment cal bus relay controls for HS/LS (seg1 only)

        Debug level control of per segment cal bus HS/LS relay driver control of photoMOS.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG/CAL ONLY  -  NOT FOR SOFTWARE USE.
        --------------------------------------------------------------------------------
        THIS IS ONLY AVAILBLE ON Segment 1

        ------+-----------------+------------------------------------------------
          Bit | Name            | Description                                    
        ------+-----------------+------------------------------------------------
           23 | LS_CAL_30A_WE   |                                                
        ------+-----------------+------------------------------------------------
           22 | LS_CAL_30A      | PhotoMOS switch (1 enables switch, 0 disables) 
        ------+-----------------+------------------------------------------------
           21 | LS_CAL_5A_WE    |                                                
        ------+-----------------+------------------------------------------------
           20 | LS_CAL_5A       | PhotoMOS switch (1 enables switch, 0 disables) 
        ------+-----------------+------------------------------------------------
           19 | LS_CAL_500MA_WE |                                                
        ------+-----------------+------------------------------------------------
           18 | LS_CAL_500MA    | PhotoMOS switch (1 enables switch, 0 disables) 
        ------+-----------------+------------------------------------------------
           17 | LS_CAL_50MA_WE  |                                                
        ------+-----------------+------------------------------------------------
           16 | LS_CAL_50MA     | PhotoMOS switch (1 enables switch, 0 disables) 
        ------+-----------------+------------------------------------------------
           15 | HS_CAL_30A_WE   |                                                
        ------+-----------------+------------------------------------------------
           14 | HS_CAL_30A      | PhotoMOS switch (1 enables switch, 0 disables) 
        ------+-----------------+------------------------------------------------
           13 | HS_CAL_5A_WE    |                                                
        ------+-----------------+------------------------------------------------
           12 | HS_CAL_5A       | PhotoMOS switch (1 enables switch, 0 disables) 
        ------+-----------------+------------------------------------------------
           11 | HS_CAL_500MA_WE |                                                
        ------+-----------------+------------------------------------------------
           10 | HS_CAL_500MA    | PhotoMOS switch (1 enables switch, 0 disables) 
        ------+-----------------+------------------------------------------------
           09 | HS_CAL_50MA_WE  |                                                
        ------+-----------------+------------------------------------------------
           08 | HS_CAL_50MA     | PhotoMOS switch (1 enables switch, 0 disables) 
        ------+-----------------+------------------------------------------------
           07 | HS_CAL_5MA_WE   |                                                
        ------+-----------------+------------------------------------------------
           06 | HS_CAL_5MA      | PhotoMOS switch (1 enables switch, 0 disables) 
        ------+-----------------+------------------------------------------------
           05 | HS_CAL_500UA_WE |                                                
        ------+-----------------+------------------------------------------------
           04 | HS_CAL_500UA    | PhotoMOS switch (1 enables switch, 0 disables) 
        ------+-----------------+------------------------------------------------
           03 | HS_CAL_50UA_WE  |                                                
        ------+-----------------+------------------------------------------------
           02 | HS_CAL_50UA     | PhotoMOS switch (1 enables switch, 0 disables) 
        ------+-----------------+------------------------------------------------
           01 | HS_CAL_5UA_WE   |                                                
        ------+-----------------+------------------------------------------------
           00 | HS_CAL_5UA      | PhotoMOS switch (1 enables switch, 0 disables) 
        ------+-----------------+------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_CH_FIFO']='''

    0x0334:    DBG_CH_FIFO - Channel FIFO for channel

        This register resides in the FC FPGA.

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        15:00 | DATA  | Self test data written by TC          
              |       | "DEBUG ONLY  -  NOT FOR SOFTWARE USE" 
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CH_TEST_REG']='''

    0x0374:    DBG_CH_TEST_REG - Test register

        This register resides in the FC FPGA.

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        15:00 | DATA  | Data in test register                 
              |       | "DEBUG ONLY  -  NOT FOR SOFTWARE USE" 
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_ICL_MAX_SNK']='''

    0x037C:    DBG_ICL_MAX_SNK - Continuous mode max iClamp sinking power

        See Section 3.12.1 on clamp trimming for continuous FV mode 5A range operation.
        This is FW value to ensure SW limits clamps to 0.75A. FW uses 0.778V (which is the reset value after calibration and converting to hex code)

        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                               
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | DATA  | This is when channel is sinking power in Q2 or Q4. For FDAC value between 0x7900 to 0x8100, both POS and NEG will use this smaller limit. 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_ICL_MAX_SRC']='''

    0x0378:    DBG_ICL_MAX_SRC - Continuous mode max iClamp sourcing power

        See Section 3.12.1 on clamp trimming for continuous FV mode 5A range operation.
        This is FW value to ensure SW limits clamps to 2.5A. FW uses 2.72V (which is the reset value after calibration and converting to hex code)

        ------+-------+----------------------------------------------------
          Bit | Name  | Description                                        
        ------+-------+----------------------------------------------------
        15:00 | DATA  | This is when channel is sourcing power in Q1 or Q3 
        ------+-------+---------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_INFO_CHK']='''

    0x02F0:    DBG_INFO_CHK - Reading any information for debugging

        This register resides in the VIC FPGA. It is used to read any information for debugging.
        "DEBUG ONLY - NOT FOR SOFTWARE USE"

        ------+------------+-----------------------------------------------------------------------
          Bit | Name       | Description                                                           
        ------+------------+-----------------------------------------------------------------------
           31 | SRC_SEL_WE |                                                                       
        ------+------------+-----------------------------------------------------------------------
        30:24 | SRC_SEL    | For selecting which information be read.                              
        ------+------------+-----------------------------------------------------------------------
        23:00 | INFO       | SRC_SEL= 0, the current number of the received local reset from CPIn. 
              |            | SRC_SEL= 1, TBD                                                       
        ------+------------+----------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_IO_HFLF']='''

    0x07F0:    DBG_IO_HFLF - Individual RELAY controls of channel HF/LF for A/B/CAL

        Debug level control of per-channel I/O Relays. Although accessed through `A' and `B' resources, the connections for `A', `B' and `CAL' are available for modification through this register for DCV/debug.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG/CAL ONLY  -  NOT FOR SOFTWARE USE.

        ------+-----------+-----------------------------------------------------
          Bit | Name      | Description                                         
        ------+-----------+-----------------------------------------------------
           31 | LF_CAL_WE |                                                     
        ------+-----------+-----------------------------------------------------
        30:25 | LF_CAL    | Relay driver (1 enables relay, 0 disables) 6 relays 
        ------+-----------+-----------------------------------------------------
           24 | HF_CAL_WE |                                                     
        ------+-----------+-----------------------------------------------------
        23:18 | HF_CAL    | Relay driver (1 enables relay, 0 disables) 6 relays 
        ------+-----------+-----------------------------------------------------
           17 | HFLF_B_WE | WE [16:9]                                           
        ------+-----------+-----------------------------------------------------
        16:13 | LF_B      | Relay driver (1 enables relay, 0 disables) 4 relays 
        ------+-----------+-----------------------------------------------------
        12:09 | HF_B      | Relay driver (1 enables relay, 0 disables) 4 relays 
        ------+-----------+-----------------------------------------------------
           08 | HFLF_A_WE | WE [7:0]                                            
        ------+-----------+-----------------------------------------------------
        07:04 | LF_A      | Relay driver (1 enables relay, 0 disables) 4 relays 
        ------+-----------+-----------------------------------------------------
        03:00 | HF_A      | Relay driver (1 enables relay, 0 disables) 4 relays 
        ------+-----------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_IO_HSLS']='''

    0x07EC:    DBG_IO_HSLS - Individual photoMOS controls of channel HS/LS for A/B/HexSense/kelvin

        Debug level control of per-channel I/O photoMOS. Although accessed through `A' and `B' resources, the connections for `A', `B', `CAL', HexSense, and Kelvin test are available for modification through this register for DCV/debug.
        Note: All of these are listed as photoMOS
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG/CAL ONLY  -  NOT FOR SOFTWARE USE.

        ------+-------------+------------------------------------------------------------------------------
          Bit | Name        | Description                                                                  
        ------+-------------+------------------------------------------------------------------------------
           31 | LHS_CAL_WE  | WE [30:29]                                                                   
        ------+-------------+------------------------------------------------------------------------------
           30 | LHS_B_CAL   | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           29 | LHS_A_CAL   | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           28 | HHS_CAL_WE  | WE [27:26]                                                                   
        ------+-------------+------------------------------------------------------------------------------
           27 | HHS_B_CAL   | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           26 | HHS_A_CAL   | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           25 | LS_CAL_WE   |                                                                              
        ------+-------------+------------------------------------------------------------------------------
           24 | LS_CAL      | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           23 | HS_CAL_WE   |                                                                              
        ------+-------------+------------------------------------------------------------------------------
           22 | HS_CAL      | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           19 | GND_COMM_WE |                                                                              
        ------+-------------+------------------------------------------------------------------------------
           18 | GND_COMM    | PhotoMOS switch (1 enables switch, 0 disables)                               
              |             | Note: This is directly driven from FPGA, not relay driver so closed on reset 
        ------+-------------+------------------------------------------------------------------------------
           17 | HS_LS_WE    |                                                                              
        ------+-------------+------------------------------------------------------------------------------
           16 | HS_LS       | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           15 | LHS_B_WE    |                                                                              
        ------+-------------+------------------------------------------------------------------------------
           14 | LHS_B       | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           13 | LS_B_WE     |                                                                              
        ------+-------------+------------------------------------------------------------------------------
           12 | LS_B        | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           11 | HHS_B_WE    |                                                                              
        ------+-------------+------------------------------------------------------------------------------
           10 | HHS_B       | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           09 | HS_B_WE     |                                                                              
        ------+-------------+------------------------------------------------------------------------------
           08 | HS_B        | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           07 | LHS_A_WE    |                                                                              
        ------+-------------+------------------------------------------------------------------------------
           06 | LHS_A       | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           05 | LS_A_WE     |                                                                              
        ------+-------------+------------------------------------------------------------------------------
           04 | LS_A        | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           03 | HHS_A_WE    |                                                                              
        ------+-------------+------------------------------------------------------------------------------
           02 | HHS_A       | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------
           01 | HS_A_WE     |                                                                              
        ------+-------------+------------------------------------------------------------------------------
           00 | HS_A        | PhotoMOS switch (1 enables switch, 0 disables)                               
        ------+-------------+------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_RAMDAT']='''

    0x1DF4:    DBG_RAMDAT - Debug ACCU Ram Data


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        07:00 | VAL   | None         
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['DBG_RAMDAT_P']='''

    0x1DF0:    DBG_RAMDAT_P - Debug ACCU Ram Address

        Accessing the accu ram for simulation or reading back the current ram data when RSC is IDLE.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                        
        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------
        17:08 | ADR       | The starting address of the Accu RAM which stored the relay counter values. It increases 1 automatically after write/read the register DBG_RAMDAT. 
        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           07 | DBG_EN_WE |                                                                                                                                                    
        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           06 | DBG_EN    | Enable the debug mode                                                                                                                              
        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------
        05:00 | INDEX     | The Det_Accu module (max. 32) selection. When MSB is logic high, it means the broadcast ram-writing.                                               
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_RLY_TEST']='''

    0x07FC:    DBG_RLY_TEST - Relay Driver Stuck at 0/1 Test results

        Enable auto-stuck at 0/1 test in FW and results per relay driver.
        Relay driver test initiated by writing RLY_CSR.TEST_SDO.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG/DCV Buscheck ONLY  -  NOT FOR SOFTWARE USE.

        ------+---------------+----------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                          
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        29:28 | RD_CAL_TEST_4 | Stuck Test results, Cal RD 4(Reserved and always 0 for seg2)                                                         
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        27:26 | RD_CAL_TEST_3 | Stuck Test results, Cal RD 3(Reserved and always 0 for seg2)                                                         
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        25:24 | RD_CAL_TEST_2 | Stuck Test results, Cal RD 2(Reserved and always 0 for seg2)                                                         
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        23:22 | RD_CAL_TEST_1 | Stuck Test results, Cal RD 1                                                                                         
              |               | Shift bits 'b10 in front of current relay setting to test both stuck-at conditions. (Reserved and always 0 for seg2) 
              |               | 2: Test pass (bits are 10)                                                                                           
              |               | 0: Fail, stuck at 0 (bits are 00)                                                                                    
              |               | 3: Fail, stuck at 1 (bits are 11)                                                                                    
              |               | 1: Fail, wrong pattern (bits are 01)                                                                                 
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        21:20 | RD_IO_TEST_11 | Stuck Test results, IO RD 11                                                                                         
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        19:18 | RD_IO_TEST_10 | Stuck Test results, IO RD 10                                                                                         
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        17:16 | RD_IO_TEST_9  | Stuck Test results, IO RD 9                                                                                          
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        15:14 | RD_IO_TEST_8  | Stuck Test results, IO RD 8                                                                                          
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        13:12 | RD_IO_TEST_7  | Stuck Test results, IO RD 7                                                                                          
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        11:10 | RD_IO_TEST_6  | Stuck Test results, IO RD 6                                                                                          
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        09:08 | RD_IO_TEST_5  | Stuck Test results, IO RD 5                                                                                          
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        07:06 | RD_IO_TEST_4  | Stuck Test results, IO RD 4                                                                                          
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        05:04 | RD_IO_TEST_3  | Stuck Test results, IO RD 3                                                                                          
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        03:02 | RD_IO_TEST_2  | Stuck Test results, IO RD 2                                                                                          
        ------+---------------+----------------------------------------------------------------------------------------------------------------------
        01:00 | RD_IO_TEST_1  | Stuck Test results, IO RD 1                                                                                          
              |               | Shift bits 'b10 in front of current relay setting to test both stuck-at conditions.                                  
              |               | 2: Test pass (bits are 10)                                                                                           
              |               | 0: Fail, stuck at 0 (bits are 00)                                                                                    
              |               | 3: Fail, stuck at 1 (bits are 11)                                                                                    
              |               | 1: Fail, wrong pattern (bits are 01)                                                                                 
        ------+---------------+---------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_SETTLE']='''

    0x08F0:    DBG_SETTLE - Basic+Active Settle Timer Actual

        Measures the time between the loading of a DAC output or update of a switch (including basic delay) to when active settle is complete. Max value is ST_TIMEOUT (if settle times out). The best case settle time for VAL is ACT_SETTLE.VAL+basic delay and any noise windows where the output is not settled is added onto this number. The maximum value would be ST_TIMEOUT + basic delay. This VAL will never be less than the ACT_SETTLE, and is expected to be significantly more. For a gate off LoZ, the entire time the output is transitioning to 0V depends on seven factors (as noted in HW Concept). During that whole time, both the basic delay and the windows where the measured values lead to more time taken to settle.
        Note that since many of the basic delays are 1us long, this settle value will measure delays internally using a 1us LSB and round the resulting value to the nearest 4us LSB.

        ------+-------+---------------------
          Bit | Name  | Description         
        ------+-------+---------------------
        31:00 | VAL   | 4us LSB settle time 
        ------+-------+--------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_SETTLE_PREV']='''

    0x08F4:    DBG_SETTLE_PREV - Basic+Active Settle Timer Prior

        The DBG_SETTLE from the prior active settle. This is only updated when a new active settle starts after active settle is idle.

        ------+-------+---------------------
          Bit | Name  | Description         
        ------+-------+---------------------
        31:00 | VAL   | 4us LSB settle time 
        ------+-------+--------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_TEST_REG']='''

    0x0270:    DBG_TEST_REG - Test register for non-floating FPGA

        This register resides in the VIC FPGA.

        ------+-------+-------------------------------------
          Bit | Name  | Description                         
        ------+-------+-------------------------------------
        31:16 | STAT  | Readback                            
        ------+-------+-------------------------------------
        15:00 | DATA  | Test register data                  
              |       | "DEBUG ONLY - NOT FOR SOFTWARE USE" 
        ------+-------+------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DCSYNC_CLK']='''

    0x001C:    DCSYNC_CLK - CLK_DCSYNC Frequency Setting


        ------+-------+------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                    
        ------+-------+------------------------------------------------------------------------------------------------
        15:00 | CNT   | Number of CLK100MHz cycles (10nS periods) to count to generate the period of CLK_DCSYNC.  A    
              |       | write of 0 or 1 into this register may proide undesirable frequencies.  Bit0 not used. Default 
              |       | 320 = 312.5KHz                                                                                 
        ------+-------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DCSYNC_CLK2']='''

    0x0024:    DCSYNC_CLK2 - Dual CLK_DCSYNC Phase and Frequency setting

        This register controls the same CLK_DCSYNC, CLK_DCSYNCN pins as DCSYNC_CLK register but provides phase control. Also the output clock is not
        enabled until the EN field this register is written, the output buffer is in a disabled high impedance state. This register is not enabled in
        CPIn unless IO pin DCSYNC_MODE is pulled low on the pcb. This pin is pulled high internally to 1.8v by 57kohm resistor. (10kohm min)

        ------+-----------+--------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                      
        ------+-----------+--------------------------------------------------------------------------------------------------
           31 | MODE      | 0: select this register instead DCSYNC_CLK.                                                      
              |           | 1: select DCSYNC_CLK for backward compatibility. CPI operates in legacy mode and the functions   
              |           | in this register are ignored.                                                                    
              |           | This is a read of the state of the DCSYNC_MODE input pin                                         
        ------+-----------+--------------------------------------------------------------------------------------------------
           30 | SWMODE_WE |                                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
           29 | SWMODE    | Software mode enable.                                                                            
              |           | For CPIq this can be used to enable this function as there is no DCSYNC_MODE pin.                
              |           | 0: enable legacy mode controlled by DCSYNC_CLK register                                          
              |           | 1: enable the functions in this register                                                         
        ------+-----------+--------------------------------------------------------------------------------------------------
           28 | SEL_WE    |                                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
        27:26 | SEL       | Bit wise select for the two counter modules, also selects readback source                        
              |           | 0: none selected                                                                                 
              |           | 1: P module selected                                                                             
              |           | 2: N module selected                                                                             
              |           | 3: P and N modules selected useful for RST when a known phase relationship between the two       
              |           | clocks is required.                                                                              
        ------+-----------+--------------------------------------------------------------------------------------------------
           22 | EN_WE     |                                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
           21 | EN        | Enable the pin output buffer. Comes up disabled, allowing PCB resistor to determine output state 
              |           | until this EN bit is written.                                                                    
        ------+-----------+--------------------------------------------------------------------------------------------------
           20 | RST       | Reset counters to 0, this allows for correct phase alignment between P and N                     
        ------+-----------+--------------------------------------------------------------------------------------------------
           19 | PHASE_WE  |                                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
        18:17 | PHASE     | 0: 0 degrees default for P                                                                       
              |           | 1: 90 degrees                                                                                    
              |           | 2: 180 degrees default for N                                                                     
              |           | 3: 270 degrees                                                                                   
        ------+-----------+--------------------------------------------------------------------------------------------------
           16 | CNT_WE    |                                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
        15:00 | CNT       | Number of CLK100MHz cycles (10nS periods) to count to generate the period of CLK_DCSYNC          
              |           | output pin.  A write of 0 or 1 into this register may provide undesirable frequencies.           
              |           | Minimum value 4.                                                                                 
              |           | Default 80 = 1.25MHz                                                                             
        ------+-----------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDRDAT']='''

    0x0914:    DDRDAT - External Memory data read hydrant (Measurements and future FRW)

        This is the data hydrant for reading and writing external DDR sample memory.  Each read or write operation advances the DDRDAT_P register pointer.  The value of the RDSIZE register VAL field determines how many 32-bit measurements are read back for each channel.  During a hydrant read operation, RDSIZE register VAL items of measurement data for channel 0 are read back followed by RDSIZE register VAL items of measurement data for channel 1, followed by RDSIZE register VAL items of measurement data for channel 2, and so on, across all available channels. All capture data for a channel will only be available from this hydrant after VIC_CAPTURE_TD_STAT.CAPTURE_BUSY = 0 for that channel.
        DDRDAT read or written while VIC_STAT.AWG_BUSY or VIC_STAT.PRIME_BSY while any channel's AWG_CSR.TYPE=2 (Arbitrary) may see reduced transfer rates. The highest priority for DDR access is capture, followed by AWG (2uS max rate, etc vs 4Msps for MV/MI). CPU writes and reads have lowest priority.
        Only a couple channels per segment performing AWG and/or capture will likely have no impact on CPU read performance while all channels running AWG arbitrary waves at max rate and 15 other channels performing MV/MI full rate capture while reading back capture data for the 16th will see a noticeable performance drop. The exact impact is complex, since it relates to the number of channels performing captures and/or arbitrary waveform sourcing as well as the rates for AWG and DIG.

        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                              
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Read measurement and memory write hydrant data.  For capture data read operations, the format of return data is a header if bit 31 is 1 and capture data per DIG_MV_DATA or DIG_MI_DATA if bit31 is 0. If both MV(or MVD) and MI are enabled, MV will always come first. 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDRDAT_P']='''

    0x0918:    DDRDAT_P - External memory DDRDAT hydrant pointer.

        DDRDAT_P is the pointer for the DDRDAT hydrant.  The RDSIZE register VAL field can be used to specify the number of 32-bit measurement items that are to be read back.
        The RDSIZE register VAL field is relevant only for read operations.  It is ignored for write operations.  For a read operation, the RDSIZE register VAL field specifies the number of items read from a channels address space.  For example, if the RDSIZE register VAL field is set to 53 and ADR is written with 0, subsequent read operations would read 53 items from channel 0 (addresses 0  -  52) followed by 53 items for channel 1, etc.
        The RDSIZE register VAL field should not be set to a value greater than the size allocated per channel.  FW will not check for a valid value in the RDSIZE register VAL field and a value greater than that allowed will cause undefined behavior.  Any limit checking of the RDSIZE register VAL field is the responsibility of software.

        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        24:00 | ADR   | Starting address for measurement and sequencer data readback using the DDRDAT hydrant, or for writing from the CPU. Maximum addressing is 32M, which is the last 32bit word of the 128MB memory. 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_BIST_CSR']='''

    0x0900:    DDR_BIST_CSR - BIST engine control and status


        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                                                                                                                                                               
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | EDAT_PTR_WE |                                                                                                                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        08:07 | EDAT_PTR    | Hydrant pointer for EDAT                                                                                                                                                                                                                  
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | ERR         | BIST Error Flag. This is cleared upon the start of any BIST sequence.                                                                                                                                                                     
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | DAT_SEL_WE  |                                                                                                                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        02:01 | DAT_SEL     | 0: Alternating Ones and - Zeros - most stressful case for SSO                                                                                                                                                                             
              |             | 1: LFSR32  -  random shift register for a low stress test of address uniqueness                                                                                                                                                           
              |             | 2: All zeros  -  used to clear the memory                                                                                                                                                                                                 
              |             | 3: All ones  -  used to check for single bit failures in the memory                                                                                                                                                                       
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | START       | Writing a one to this register will start an SDRAM BIST. This bit will auto-clear to zero upon completion, and can be used for polling purposes. While this bit is one, all other access to the SDRAM will be blocked by the BIST engine. 
        ------+-------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_BIST_DPTH']='''

    0x0904:    DDR_BIST_DPTH - Size of BIST operation in bytes


        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                               
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        27:00 | DEPTH | The value of this register determines how much of the memory to run the BIST against, in number of bytes, starting from address zero. To test the entire memory (128Mbytes), the reset value should be used.  (lower 3 bits are ignored, tied to zero, since all SDRAM access is 8 bytes) 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_BIST_EADR']='''

    0x0908:    DDR_BIST_EADR - Error address for the last BIST operation


        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------
        27:00 | ADDR  | The address of the first error detected by the BIST engine, if any. This register is valid only when the error bit in DDR_BIST_CSR is set. 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_BIST_EDAT']='''

    0x090C:    DDR_BIST_EDAT - Erroneous data for the last BIST operation

        Hydrant register for the 64 bits in the ram interface.

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | BITS  | A value of one for any bit indicates a compare failure with the expected value. A value of zero indicates a good bit. This register is valid only when the error bit in DDR_BIST_CSR is set. 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_CH_OFFSET']='''

    0x091C:    DDR_CH_OFFSET - Offset between channels in DDR capture memory

        Offset in 32-bit aligned addresses between per channel capture data. This is used by the capture storage within the FPGA and when reading the DDRDAT hydrant with the RDSIZE register VAL field to limit the number of samples per channel. Changes to this register value will only take effect when DIG_CSR.CLR_SAMPLE_CNT is written to 1.

        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                             
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        24:00 | OFFSET | Address offset for measurement data storage between channels. The two values expected for normal operation is 1.7Msamples for MAX capture memory allocation (0x1B8000) and 1Msamples for MIN (0x100000) 
        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_CH_P']='''

    0x0920:    DDR_CH_P - Current per channel pointer for DDR capture

        DDR_CH_P is the current location in DDRDAT for each channel's capture. This will be based on the DDR_CH_OFFSET (e.g. DDR_CH_OFFSET*rsrc/2) when clearing the channel sample count or will have the pointer value for the current location in DDRDAT for the channel after some capture data has been saved to memory.

        ------+-------+--------------------------------------------------------------------------
          Bit | Name  | Description                                                              
        ------+-------+--------------------------------------------------------------------------
        24:00 | ADR   | Current address in DDRDAT for saving the next word of header, MV, or MI. 
        ------+-------+-------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DEBUG_RD_FRAME']='''

    0x0630:    DEBUG_RD_FRAME - last read frame of channel

        This register resides in the VIC FPGA.

        ------+--------+-------------------------------------------
          Bit | Name   | Description                               
        ------+--------+-------------------------------------------
        27:16 | H_DATA | 0x015, channel register read back data y; 
              |        | 0x01A, measurement data y. (Not used)     
        ------+--------+-------------------------------------------
        15:00 | L_DATA | Read data or measurement data             
        ------+--------+------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DEBUG_WR_FRAME']='''

    0x062C:    DEBUG_WR_FRAME - last write frame of channel

        These registers, DEBUG_WR_FRAME/DEBUG_RD_FRAME, reside in the VIC FPGA.
        The following are frame formats for FCBus transactions. The frame content can be accessed like described in Note 1 and 2. Not all transactions generate write then read transaction on FCBus. Read access to the number of measure samples reads back the shadow register inside of the VIC but not the FC (auto generated read transaction from FC is missing in this case).
        Note 1. frame from VIC FPGA to FC FPGA, x is address, y is data:
        Read request to channel register
        0x14x5_555; register w/ address 0-0xF
        0x15x5_555; register w/ address 0x10-0x1F.
        Write request to channel register
        0x1Axy_yyy;
        0x1Bxy_yyy; register w/ address 0x10-0x1F.
        Note 2. frame from FC FPGA to VIC FPGA, y is data:
        Channel register read data
        0x015y_yyy5;
        Measurement data (Not used)
        0x01Ay_yyyA;
        Note 3.
        DEBUG_WR_FRAME: VIC FPGA to FC FPGA, refer to Error! Reference source not found..
        Read request
        higher data: `h14x5 or `h15x5
        lower data: `h555
        Write request
        higher data: `h1Ax or `h1Bx
        lower data: `hyyyy
        DEBUG_RD_FRAME: FC FPGA to VIC FPGA, refer to Error! Reference source not found..
        Channel register data
        higher data: `h015
        lower data: `hyyyy
        Measurement data (Not used)
        higher data: `h01A
        lower data: `hyyyy

        ------+--------+-------------------------------------------------------
          Bit | Name   | Description                                           
        ------+--------+-------------------------------------------------------
        27:16 | H_DATA | 0x14x or 0x15x - Read channel register x ;            
              |        | 0x1Axy or 0x1Bxy - write data y to channel register x 
        ------+--------+-------------------------------------------------------
        15:00 | L_DATA | 5555  -  read channel register x;                     
              |        | yyyy - write data y to channel register x             
        ------+--------+------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_AVG']='''

    0x080C:    DIG_AVG - Digitize averaging control

        Per resource register controlling digitizing capture averaging.

        ------+-------+----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------
        11:00 | COUNT | Number of readings per sample. This is zero based, so 0=1 reading per sample and 0xFFF=4096. 
        ------+-------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_CSR']='''

    0x0800:    DIG_CSR - Digitize control

        Per resource register controlling digitizing of voltage and current.

        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | CLR_SAMPLE_CNT | Clear sample count for this channel if written with 1. Always reads back 0. Will also reset the channel's capture memory pointer to the beginning of that channel's memory (DDR_CH_OFFSET*rsrc/2). Clearing the sample count must only be done when CAPTURE_BSY is 0, even if clearing after an EN=0 abort of an active capture. Clearing while busy can have indeterminate results. Clearing the sample count will clear the OVF_UNF flags in DIG_MV_DATA and DIG_MI_DATA and the SAMPLE_CNT.DIG_TR_ERR. 
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | CAL_BYPASS_WE  |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | CAL_BYPASS     | Bypass calibration of measure. ADC readings are all inverted for MV/MI, with the exception of 100mV range when bypass=1.                                                                                                                                                                                                                                                                                                                                                                                  
              |                | 0: Use cal factors to perform 3rd order calibration of ADC readings for MV/MI                                                                                                                                                                                                                                                                                                                                                                                                                             
              |                | 1: Capture unaltered ADC readings.                                                                                                                                                                                                                                                                                                                                                                                                                                                                        
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | ARM_WE         |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | ARM            | Enable capture with next trigger TR, resets automatically after COUNT samples.                                                                                                                                                                                                                                                                                                                                                                                                                            
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | EN_WE          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        25:24 | EN             | Enable capture of digitized measurements:                                                                                                                                                                                                                                                                                                                                                                                                                                                                 
              |                | 00: No capture enabled / Abort active capture                                                                                                                                                                                                                                                                                                                                                                                                                                                             
              |                | 11: Capture Voltage and Current                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
              |                | 10: Capture just Voltage                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  
              |                | 01: Capture Current                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
              |                | Note: Allow digitizing pipeline in FW to refill after changing the enable before starting measure (e.g. min 1uS before external trigger).                                                                                                                                                                                                                                                                                                                                                                 
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | TR_WE          | WE [23:20]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | TRE            | Trigger enable                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            
              |                | 1: Use trigger TR to start capture of COUNT samples with DIG_START.DLY determining first sample and DIG_STEP.DLY between readings                                                                                                                                                                                                                                                                                                                                                                         
              |                | 0: Start capture DIG_START.DLY from when TRE is written if ARM already enabled or as soon as ARM is enabled if updated separately)                                                                                                                                                                                                                                                                                                                                                                        
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        21:19 | TR             | Trigger number for user event bus trigger used to advance to next capture specified by EN.                                                                                                                                                                                                                                                                                                                                                                                                                
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | COUNT_WE       |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        17:00 | COUNT          | Number of samples (each sample includes DIG_AVG.COUNT readings). Zero for COUNT means 2^18 samples. The count specifies the number of enabled samples. For example, 10 for EN=1 is 10 MI samples and for EN=3 is 10 MV/MI pairs.                                                                                                                                                                                                                                                                          
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_ID']='''

    0x0824:    DIG_ID - Identifier for capture header of CPU armed captures

        Per resource register specifying the 20bit id used in the capture header (See Error! Reference source not found.).

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------
        19:00 | ID    | Identifier for capture when arming via CPU write (sequencer initiated captures will use the row instruction pointer of the DIG instruction). 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_MI_DATA']='''

    0x0814:    DIG_MI_DATA - Digitized current data, calibrated and accumulated

        Per resource register for measured current after calibration and accumulation.
        The contents of this register is not affected by ganging. Regardless of whether the channel is unganged, a gang master or gang slave, the DATA field will contain just the accumulated, calibrated readings for this channel. Since measure current is twos complement and inverted, output values for positive saturation (OVF) is 0x8000 and negative saturation (UNF) is 0x7FFF. Before cal, if a measured value is at the max/min values, OVF_UNF is set, regardless of what the final corrected value will be. Max ref input value (indicating ADC saturation) MI=0x8000 and min ref input value (indicating ADC saturation) MI=0x7FFF. Post calibration OVF_UNF is only set when the value exceeds these max/min after calibration has been applied.
        OVF_UNF is set whenever an MI capture value has saturated (a range error). This can be because the ADC value was the maximum or minimum value from the ADC (e.g. MI returning 0x7FFF). Only samples that are processed by the capture engine while DIG_CSR.ARM is active will cause OVF_UNF to get set. This reflects all samples processed, including those that are not captured to memory. For example, if averaging is off and DIG_STEP.DLY=450, then 9 MI will be dropped and one will be saved to memory, but all 10 will be evaluated for the setting of OVF_UNF.
        SMP_OVF_UNF will reflect the range error similar to OVF_UNF, except that only those skipped values that were dropped just before the current one will contribute to the error (for the preceding example, only 9 skipped MI will contribute to the SMP_OVF_UNF when saving the 10th to this register or memory).

        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                                                                                                      
        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | OVF_UNF     | Value(s) saturated negative or positive before (even if cal_bypass=1) or during 3rd order cal when DIG_CSR.EN is active. This is also reset to 0 when CLR_SAMPLE_CNT is written. 
              |             | Control bits - 0                                                                                                                                                                 
        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | SMP_OVF_UNF | Same as the OVF_UNF field, except that this is not sticky, only applies to the current sample, and is not reset by CLR_SAMPLE_CNT                                                
        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        29:00 | DATA        | Accumulated, post-calibration (if DIG_CSR.CAL_BYPASS=0) value.                                                                                                                   
        ------+-------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_MV_DATA']='''

    0x0810:    DIG_MV_DATA - Digitized single ended or differential voltage data, calibrated and accumulated

        Per resource register for measured (single-ended and differential) voltage after calibration and accumulation.
        The content of this register is not affected by ganging. Regardless of whether the channel is unganged, a gang master or gang slave, the DATA field will contain just the accumulated, calibrated readings for this channel. Since measure voltage is twos complement and inverted, positive saturation (OVF) is 0x8000. Output values for negative saturation (UNF) is 0x7FFF. The 100mV range is the only non-inverted value, so for it, the values for OVF/UNF are swapped. Before cal, if a measured value is at the max/min values, OVF_UNF is set, regardless of what the final corrected value will be. Max ref input value (indicating ADC saturation) MV=0x7FFF and min ref input value (indicating ADC saturation) MV=0x8000. Post calibration OVF_UNF is only set when the value exceeds these max/min after calibration has been applied.
        OVF_UNF is set whenever an MV capture value has saturated (a range error). This can be because the ADC value was the maximum or minimum value from the ADC (e.g. MV returning 0x7FFF). Only samples that are processed by the capture engine while DIG_CSR.ARM is active will cause OVF_UNF to get set. This reflects all samples processed, including those that are not captured to memory. For example, if averaging is off and DIG_STEP.DLY=450, then 9 MV will be dropped and one will be saved to memory, but all 10 will be evaluated for the setting of OVF_UNF.
        SMP_OVF_UNF will reflect the range error similar to OVF_UNF, except that only those skipped values that were dropped just before the current one will contribute to the error (for the preceding example, only 9 skipped MV will contribute to the SMP_OVF_UNF when saving the 10th to this register or memory).

        ------+-------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                                                                                                                       
        ------+-------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | OVF_UNF     | Value(s) saturated negative or positive before (even if cal_bypass=1) or during 3rd order cal when DIG_CSR.EN or DIG_CSR.EN[1] is active. This is also reset to 0 when CLR_SAMPLE_CNT is written. 
              |             | Control bits - 2                                                                                                                                                                                  
        ------+-------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | SMP_OVF_UNF | Same as the OVF_UNF field, except that this is not sticky, only applies to the current sample, and is not reset by CLR_SAMPLE_CNT                                                                 
        ------+-------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        29:00 | DATA        | Accumulated, post-calibration (if DIG_CSR.CAL_BYPASS=0) value. MV ranges.                                                                                                                         
        ------+-------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_START']='''

    0x0804:    DIG_START - Digitize start delay

        Per resource register controlling digitizing start delay. This is a signed delay ranging from -512us to 0s, with 10ns LSB. This is used for event trigger (e.g. DIG_CSR.TRE==1) based captures.

        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                       
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        17:00 | DLY   | LSB for DLY is 10nS. Signed delay for start allows for negative delay. Any negative delay beyond the max negative delay will saturate. Fractional DLY is accumulated for the intra reading delays (DIG_STEP.DLY). 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_STEP']='''

    0x0808:    DIG_STEP - Digitize step delay

        Per resource register controlling digitize step delay. This is the delay between samples (see Error! Reference source not found.) and not the delay between readings when averaging. This delay is used from the first reading of the first sample to the first reading of the next sample. SW is required to ensure that this delay is long enough to accommodate as many averages as specified by the user, since FW will only enforce the minimum distance between starts. For example, an attempt to average 8 MV readings per sample, but specify DLY of 30uS is an error SW should report to the user since at the max sample rate for MV readings it will take 40uS to accumulate all 8.
        Examples:
        EN=2, AVG=0: DLY minimum is 0 (can capture at 500ns sample rate)
        EN=1, AVG=1: DLY minimum is 50 (1uS required since two readings required per sample)
        EN=4, AVG=0: DLY minimum is 450 (200ksps rate for MVD requires 5uS)
        EN=4, AVG=1: DLY minimum is 950 (200ksps rate for MVD requires 10uS)
        STEP field is used to differentiate between external triggers that are used for start vs step triggering (see Error! Reference source not found.).

        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                        
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | STEP_WE |                                                                                                                                                                                                    
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | STEP    | 1 means external triggers are used for each step and DLY is ignored.                                                                                                                               
              |         | 0 means external triggers start the capture of the first sample and all following samples are captured with DLY between them                                                                       
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | DLY_WE  |                                                                                                                                                                                                    
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        20:00 | DLY     | Unsigned delay with LSB of 10nS. Fractional DLY is accumulated for the intra reading delays to allow arbitrary frequencies. 0 is the minimum delay of one RTC tick, 50 is 1uS, 125 is 1.75uS, etc. 
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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
        21:20 | DONE    | Generate an OPcode event to the event switch.                                                   
              |         | Send value is DONE+2                                                                            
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
registry['help']['reg']['FIFO_RD_DATA']='''

    0x0610:    FIFO_RD_DATA - The Rd-Data of Channel FIFO

        This register resides in the VIC FPGA. Reading measurement samples from channel FIFO. The content of channel FIFO come from the FC FPGA.
        Reading this register will generate a READ signal to the FIFO to refresh the read_data_out.
        There is a debugging method to verify FIFO's functionality by writing data into FIFO and read out.

        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        15:00 | DATA  | Measurement samples. 
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['FIFO_SMPL_CNT']='''

    0x060C:    FIFO_SMPL_CNT - Count of samples written into fifo of channel

        This register resides in the VIC FPGA.

        ------+----------+------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                
        ------+----------+------------------------------------------------------------------------------------------------------------
        31:16 | SMPL_CNT | How many samples have been acquired after arming for each measurement.                                     
              |          | Cleared to 0 when the measure engine is armed and MSMPLS_REQ.ARM transitions from 0 to 1.                  
        ------+----------+------------------------------------------------------------------------------------------------------------
        15:00 | FIFO_CNT | How many samples have been stored in the FIFO.  Cleared to 0 when CH_CSR.FIFO_RST is written with logic 1. 
        ------+----------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['FIFO_STAT']='''

    0x0614:    FIFO_STAT - Status of FIFOs channels

        This register resides in the VIC FPGA.
        **FIXME: Check if obsolete w/ MAX11198

        ------+----------------+---------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                       
        ------+----------------+---------------------------------------------------------------------------------------------------
           03 | FIFO_OVERFLOW  | Write 1 - generate a pulse to clear fifo_overflow                                                 
              |                | Fifo overflow indication for channel.                                                             
              |                | 1 means there is at least one write to a full FIFO, i.e., invalid write, the data was missed.     
        ------+----------------+---------------------------------------------------------------------------------------------------
           02 | FIFO_UNDERFLOW | Write 1 - generate a pulse to clear fifo_underflow                                                
              |                | Fifo underflow indication for channel.                                                            
              |                | 1 means there is at least one read from an empty FIFO, i.e., invalid read, the read data is DEAF. 
        ------+----------------+---------------------------------------------------------------------------------------------------
           01 | FIFO_FULL      | Fifo full indicators for channel.                                                                 
        ------+----------------+---------------------------------------------------------------------------------------------------
           00 | FIFO_EMPTY     | Fifo empty indicators for channel.                                                                
        ------+----------------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FIFO_WR_DATA']='''

    0x0624:    FIFO_WR_DATA - Last write data for channel FIFO

        This register resides in the VIC FPGA.
        The latest written data to the channel FIFO, which comes from the FC FPGA via the serial interface.

        ------+-------+---------------------------------------------
          Bit | Name  | Description                                 
        ------+-------+---------------------------------------------
        15:00 | DATA  | The latest data written to the channel FIFO 
        ------+-------+--------------------------------------------- 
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
registry['help']['reg']['GATE_ON']='''

    0x0604:    GATE_ON - Channel gate on Register

        This register resides in the VIC FPGA.
        When BRD_CSR.IE = 0, the actual GATE signals (send to the FC FPGA) would also be reset when load board present error, cable error and PS fan error asserted.

        ------+------------+-----------------------------------------------------------
          Bit | Name       | Description                                               
        ------+------------+-----------------------------------------------------------
           02 | GATE_ST    | Gate status determined by the FPGA for associated channel 
        ------+------------+-----------------------------------------------------------
           01 | GATE_ON_WE |                                                           
        ------+------------+-----------------------------------------------------------
           00 | GATE_ON    | Gate on for associated channel                            
              |            | 0 - gate off,                                             
              |            | 1 - gate on                                               
        ------+------------+----------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['GATE_TIME']='''

    0x0620:    GATE_TIME - gate on time 23 bits for channel

        This register resides in the VIC FPGA.
        Gate On Time is a 23-bit register that sets the gate on time when "Eventbus Trigger" mode is selected in register MEAS_GATE.GATE_ON_MODE. Gate On time = (register + 1) * clock period (33MHz).

        ------+---------+--------------
          Bit | Name    | Description  
        ------+---------+--------------
           23 | TIME_WE |              
        ------+---------+--------------
        22:00 | TIME    | Gate on time 
        ------+---------+-------------- 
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

    0x0C04:    I2C_CSR - I2C Config, Control, and Status

        Configure I2C operation, selecting bit speed and port.
        Changes to config while the state machine is active will produce undefined results and generate an error status.

        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                                                                                                                                                        
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | BUSY       | Controller is busy                                                                                                                                                                                                                                 
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | ACT_IDLE   | Controller is Idle in a Start without Stop state.                                                                                                                                                                                                  
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        27:24 | SM         | Current state of the state machine                                                                                                                                                                                                                 
              |            | 000: Idle state                                                                                                                                                                                                                                    
              |            | Non-Zero: Not Idle state                                                                                                                                                                                                                           
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        23:22 | RD_PTR     | Current state of the byte read pointer                                                                                                                                                                                                             
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | COL_ERR    | A collision occurred on the I2C bus. Write a 1 to clear                                                                                                                                                                                            
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | NAK_ERR    | A NAK occurred while in transmit mode. The SM will automatically issue a STOP command and will return to the IDLE state. Writes to the Write register will be flushed, but will not be serialized until this error is cleared. Write a 1 to clear. 
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | NSI_ERR    | A start command was not issued with WRITE when SM was in the IDLE state. Write 1 to clear.                                                                                                                                                         
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | RD_ERR     | Write to Read register while SM is busy. Write 1 to clear                                                                                                                                                                                          
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | WR_ERR     | Write to CSR while SM is busy. Write 1 to clear                                                                                                                                                                                                    
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | SDA_DLY_WE |                                                                                                                                                                                                                                                    
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:08 | SDA_DLY    | Select delay for SDA output (from falling edge of SCL)                                                                                                                                                                                             
              |            | 0 = 30ns delay                                                                                                                                                                                                                                     
              |            | 1 = 40ns delay                                                                                                                                                                                                                                     
              |            | 2 = 50ns delay                                                                                                                                                                                                                                     
              |            | 3 = 60ns delay                                                                                                                                                                                                                                     
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | RST        | State Machine reset (fatal recovery only)                                                                                                                                                                                                          
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | PORT_WE    |                                                                                                                                                                                                                                                    
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        05:04 | PORT       | Select I2C port for operation.                                                                                                                                                                                                                     
              |            | 0 = port 0 selected.                                                                                                                                                                                                                               
              |            | 1 = reserved                                                                                                                                                                                                                                       
              |            | 2 = reserved                                                                                                                                                                                                                                       
              |            | 3 = reserved                                                                                                                                                                                                                                       
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | SPEED_WE   |                                                                                                                                                                                                                                                    
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        01:00 | SPEED      | 0 = 400KHz default speed (Required for ADT75 temp sensor)                                                                                                                                                                                          
              |            | 1 = 100KHz low speed all devices support.                                                                                                                                                                                                          
              |            | 2,3 = 1MHz high-speed mode. Only 64k (LoadBoard) eeproms support this speed.                                                                                                                                                                       
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['I2C_RD']='''

    0x0C0C:    I2C_RD - I2C Read

        Reads are flow controlled stopping segment data processing until shift operation is complete. Reading of the register after the write-operation completes returns shifted in data.

        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                 
        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | DAT   | 1 to 4 bytes of shifted data.  Bit Data shifts in through the LSB (least significant bit) of the selected byte. Shifts are initiated through writes to the I2C_WR register. 
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['I2C_WR']='''

    0x0C08:    I2C_WR - I2C Write

        Writes are flow controlled stopping segment data processing until shift operation is complete. In write mode, goes to selected port.  In read mode, data is collected from the selected port.  Reading of the register after the write-operation completes returns shifted in data.

        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                                 
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | RD_RST   | Reset the read data byte pointer to 0                                                                                                                                                       
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | START    | Issue Start command prior to data shift.                                                                                                                                                    
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | STOP     | Issue Stop command after shift operation.                                                                                                                                                   
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | MODE     | 1= Do write shift, 0= Do read shift.                                                                                                                                                        
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        25:24 | SHFT_CNT | 1 to 4 shifts (zero based). 0 = byte0 shifted (), 1 = byte1 and byte0 shifted ([7:0], [15:8]), ... 3 = 4 bytes shifted and should only be used for Mode = 0 or loading costant value bytes. 
              |          | Control bits - 7:0                                                                                                                                                                          
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        23:16 | BYTE2    | Thrid byte of data to shift.  Data shifts out the MSB (bit 23)                                                                                                                              
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:08 | BYTE1    | Second byte to shift out. Data shifts out the MSB first, (bit 15).                                                                                                                          
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | BYTE0    | First byte to shift out. Data shifts out the MSB first, (bit 7)                                                                                                                             
        ------+----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ILA_CSR']='''

    0x1F00:    ILA_CSR - ILA Control and Status

        Control and status register.
        Setting ARM clears the TRGD bit and the DONE bit.  The MATCHNUM field in the ILA_TRG_HO register is also cleared.
        The TRGD bit is set when the first trigger match (see the ILA_TRG_VAL register) is detected while the ARM bit is set.  When the first trigger match is detected, the ARM bit is cleared.
        The DONE bit is set when the capture is complete.  This corresponds to the number of trigger matches, as defined in the ILA_TRG_HO register, are detected, and the number of data capture operations defined in the ILA_CSR register LEN field is complete.
        Once set, the TRGD bit and the DONE bit will remain set until the ARM bit is set by the CPU.

        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                                                               
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        28:24 | MXB    | Max number of available BLOCKs of data, as implemented                                                                                                                                                                                    
              |        | 0: 32 bit wide capture ram                                                                                                                                                                                                                
              |        | 1: 64 bit wide capture ram                                                                                                                                                                                                                
              |        | 15: 1024 wide bit capture                                                                                                                                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        23:20 | MXP    | Max depth of available ram, pointer wrap value, as implemented                                                                                                                                                                            
              |        | 0: 511                                                                                                                                                                                                                                    
              |        | 1: 1023                                                                                                                                                                                                                                   
              |        | 15: 8191                                                                                                                                                                                                                                  
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | LEN_WE |                                                                                                                                                                                                                                           
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        16:04 | LEN    | Length of capture post trigger                                                                                                                                                                                                            
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | DONE   | Indicates that a capture is complete and capture data can be read by the CPU.  This bit is cleared when the ARM bit is set by the CPU.                                                                                                    
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | TRGD   | Trigger occurred, clears arm, cleared by write ARM.  Note that TRGD being set indicates that the first match has occurred.  Actual capture of trace data will not begin until the number of matches specified in ILA_TRG_HO is satisfied. 
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | ARM_WE |                                                                                                                                                                                                                                           
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | ARM    | Begin capture, wait for trigger condition                                                                                                                                                                                                 
              |        | Write to 0 to stop capture immediately regardless to trigger                                                                                                                                                                              
        ------+--------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ILA_DAT']='''

    0x1F08:    ILA_DAT - ILA Capture ram data

        This register is the access point for read the capture data. The data is read back in 32 bit words of the select block of memory.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+-------+------------------
          Bit | Name  | Description      
        ------+-------+------------------
        31:00 | DAT   | Vector Load data 
        ------+-------+------------------ 
'''

#################################################################################
registry['help']['reg']['ILA_DAT_P']='''

    0x1F04:    ILA_DAT_P - ILA Capture ram Pointer

        Pointer for the Capture Ram. The depth of the memory is determined by rtl parameters CAPWIDTH and CAPDEPTH which are read back as MXB and MXP in this register.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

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

        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.
        Trigger Hold Off value, DAT, is the number of cycles matching required to generate the trigger to stop capture.  This register also records the number of trigger matches, MATCHNUM, detected since the module was ARM'd.  MATCHNUM is cleared when the module is ARM'd.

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

        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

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
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+-------+-----------------------------------------
          Bit | Name  | Description                             
        ------+-------+-----------------------------------------
        31:00 | DAT   | Expected capture data value for trigger 
        ------+-------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ITRG_CSR']='''

    0x1FD8:    ITRG_CSR - Input triggers control hydrant

        This sets the delay for the input Trigger. There are up to 8 triggers available, the number is specific to the instrument is indicated in ITRG_CSR_MAX field.

        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                                         
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | ERRB   | Error, excess input triggers received when busy and not armed.                                                                                                                                                      
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | ERRA   | Error, excess input triggers received when delay count in progress and armed                                                                                                                                        
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | DLYIP  | Event delay in progress. The delay counter is non-zero and counting down the programmed delay value. Writing 1 to this bit clears it and the delay counter itself. Useful for simulation, diagnostics, and cleanup. 
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | ARMED  | State of the ARMED register for this trigger.                                                                                                                                                                       
              |        | 0: idle                                                                                                                                                                                                             
              |        | 1: ARMED expecting input trigger.                                                                                                                                                                                   
              |        | ARMED is controlled by the instrument logic. .                                                                                                                                                                      
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | BUSY   | State of the BUSY input for this trigger.                                                                                                                                                                           
              |        | 0: not BUSY                                                                                                                                                                                                         
              |        | 1: BUSY a trigger will cause an error unless ARM is true                                                                                                                                                            
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | CTR_WE | WE [25:21]                                                                                                                                                                                                          
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           25 | CTRM   | CTR mode                                                                                                                                                                                                            
              |        | 0: count all events received                                                                                                                                                                                        
              |        | 1: count events received when ARMED                                                                                                                                                                                 
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        24:21 | CTR    | A diagnostic aid to count the number of triggers received, CTR rolls over on 16th trigger                                                                                                                           
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | DLY_WE |                                                                                                                                                                                                                     
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        19:00 | DLY    | A programmable delay for the Trigger. LSB is 20ns. The delay is implemented as a non-retrigger-able down counter. Another trigger input while counting causes ERR.                                                  
              |        | Writing to this field while DLYIP is true does not affect the current delay value being counted down. The next event received will use the new delay value.                                                         
        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['ITR_CTL']='''

    0x0144:    ITR_CTL - Interrupt Control Register


        ------+---------------+--------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------
           17 | MSI_INC_WE    |                                                                                                  
        ------+---------------+--------------------------------------------------------------------------------------------------
           16 | MSI_INC       | Auto increment MSI data every MSI interrupt. This is a CPId only bit field.                      
        ------+---------------+--------------------------------------------------------------------------------------------------
           15 | INTRPT_MSI_WE |                                                                                                  
        ------+---------------+--------------------------------------------------------------------------------------------------
           14 | INTRPT_MSI    | MSI Interrupt enable                                                                             
              |               | 1:  An MSI MRW will be generated. This is a CPId only bit field to select an MSI write vs. a PCI 
              |               | legacy INTA sideband signal. Not applicable in CPIn                                              
        ------+---------------+--------------------------------------------------------------------------------------------------
           13 | INTRPT_EN_WE  |                                                                                                  
        ------+---------------+--------------------------------------------------------------------------------------------------
           12 | INTRPT_EN     | Global Interrpt enable                                                                           
              |               | 1 = An interrupt will be sent when a Mirrored Cause bit for any segment is set in system memory. 
              |               | Only one interrupt is sent until ITR_CAUSU_S0 is written which moves the interrupt state machine 
              |               | from done to idle.                                                                               
              |               | 0 = No interrupt will be sent.                                                                   
        ------+---------------+--------------------------------------------------------------------------------------------------
           11 | MIR_EN_WE     |                                                                                                  
        ------+---------------+--------------------------------------------------------------------------------------------------
           10 | MIR_EN        | Global Mirror enable                                                                             
              |               | 1 = Changes to mirrored status or mirrored cause registers will initiate an update to the        
              |               | mirrored cause location in system memory as defined by MIR_CPUL and MIR_CPUU.                    
              |               | 0 = No mirror updates will be made to system memory                                              
              |               | MIR_EN must be one for interrupts to be generated.                                               
        ------+---------------+--------------------------------------------------------------------------------------------------
           09 | CLR_ERR_WE    |                                                                                                  
        ------+---------------+--------------------------------------------------------------------------------------------------
           08 | CLR_ERR       | Clear interrupt watchdog (i.e. allow interrupts to resume)                                       
        ------+---------------+--------------------------------------------------------------------------------------------------
           07 | HOLD_OFF_WE   |                                                                                                  
        ------+---------------+--------------------------------------------------------------------------------------------------
        06:04 | HOLD_OFF      | Hold off select . This is a rate control for mirror status updates. The cycle time is            
              |               | 500ns, so the max update rate is 1 per 1us                                                       
              |               | 3'b000 : hold off 2 cycles                                                                       
              |               | 3'b001 : hold off 3 cycles                                                                       
              |               | 3'b010 : hold off 4 cycles                                                                       
              |               | 3'b011 : hold off 5 cycles                                                                       
              |               | 3'b100 : hold off 6 cycles                                                                       
              |               | 3'b101 : hold off 7 cycles                                                                       
              |               | 3'b110 : hold off 8 cycles                                                                       
        ------+---------------+--------------------------------------------------------------------------------------------------
           03 | WD_TIMER_WE   |                                                                                                  
        ------+---------------+--------------------------------------------------------------------------------------------------
        02:00 | WD_TIMER      | Timer value for interrupt watchdog.  If 1023 interrupts are detected in this time                
              |               | period, the watchdog is asserted and interrupts disabled until the watchdog is cleared (see      
              |               | CLR_ERR above)                                                                                   
              |               | 3'b100 : 16 tick times (8us) this is the full rate of updates                                    
              |               | 3'b101 : 32 tick times (16us)                                                                    
              |               | 3'b110 : 64 tick times (32us)                                                                    
              |               | 3'b111 : 256 tick times (128us)                                                                  
              |               | 3'b0xx : Watchdog disable                                                                        
        ------+---------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEAS_ACCU']='''

    0x0634:    MEAS_ACCU - Accumulated samples hydrant (will be obsolete after VI100 Meas)

        This register resides in the VIC FPGA.

        ------+----------+-------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                   
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------
        31:29 | MEAS_ERR | 0: No measure error                                                                                                           
              |          | 1: IDLE error, in Mode 2 or 3, any external trigger received when MSMPL_REQ.ARM=0                                             
              |          | 2: OP error, MSMPL_REQ.CH_SMPL_VAL=0 when set MSMPL_REQ.ARM high.                                                             
              |          | 3: Start trigger error, before measurement done, receive another trigger. Mode 2 only.                                        
              |          | 4: Step trigger error, too close to each other and there is not enough time (according to CH_MDLY) for sampling. Mode 3 only. 
              |          | 5: TBD                                                                                                                        
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------
        28:00 | DAT      | The accumulated sample data. Cleared to 0 when the measure engine is armed and MSMPLS_REQ.ARM transitions from 0 to 1.        
        ------+----------+------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEAS_ACCU_P']='''

    0x0638:    MEAS_ACCU_P - Accumulated samples pointer (will be obsolete after VI100 Meas)

        This register resides in the VIC FPGA.

        ------+--------+---------------------------------------------------------------------
          Bit | Name   | Description                                                         
        ------+--------+---------------------------------------------------------------------
           03 | NUM_WE |                                                                     
        ------+--------+---------------------------------------------------------------------
        02:00 | NUM    | Points to channel 1 to 8 for MEAS_ACCU accessing.                   
              |        | After writing or reading the MEAS_ACCU, the NUM will auto-increase. 
        ------+--------+--------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEAS_GATE']='''

    0x061C:    MEAS_GATE - Meas Gate register for channel

        This register resides in the VIC FPGA.  **FIXME: (partially) Obsolete w/ MAX11198
        The register select the trigger source which includes CPU trigger or EventBus triggers. The bitfield MEAS_MODE is the shadow of the register CH_MMODE.MEAS_MODE (in FC).
        When BRD_CSR.IE = 0, the GATE_ON_MODE signal would also be reset when load board present error, cable error and PS fan error asserted.

        ------+----------------------+-----------------------------------------------------------
          Bit | Name                 | Description                                               
        ------+----------------------+-----------------------------------------------------------
        15:14 | MEAS_MODE            | Measurement mode for channel                              
              |                      | 0x: CPU trigger, measure mode 1                           
              |                      | 10: Start trigger, measure mode 2.                        
              |                      | 11: Step trigger, measure mode 3.                         
        ------+----------------------+-----------------------------------------------------------
           10 | MEAS_SYNC_TRG_SEL_WE |                                                           
        ------+----------------------+-----------------------------------------------------------
        09:07 | MEAS_SYNC_TRG_SEL    | 000  -  Event_trig[1] is selected for channel measurement 
              |                      | 001  -  Event_trig[2] is selected for channel measurement 
              |                      | 010  -  Event_trig[3] is selected for channel measurement 
              |                      | 011  -  Event_trig[4] is selected for channel measurement 
              |                      | 100  -  Event_trig[5] is selected for channel measurement 
              |                      | 101  -  Event_trig[6] is selected for channel measurement 
              |                      | 110  -  Event_trig[7] is selected for channel measurement 
              |                      | 111  -  Event_trig[8] is selected for channel measurement 
        ------+----------------------+-----------------------------------------------------------
           06 | GATE_ON_MODE_WE      |                                                           
        ------+----------------------+-----------------------------------------------------------
        05:04 | GATE_ON_MODE         | Gate on mode                                              
              |                      | 0x - CPU register gate on                                 
              |                      | 10 - Eventbus trigger gate on                             
        ------+----------------------+-----------------------------------------------------------
           03 | SYNC_TRG_SEL_WE      |                                                           
        ------+----------------------+-----------------------------------------------------------
        02:00 | SYNC_TRG_SEL         | 000  -  Event_trig[1] is selected for channel gate on     
              |                      | 001  -  Event_trig[2] is selected for channel gate on     
              |                      | 010  -  Event_trig[3] is selected for channel gate on     
              |                      | 011  -  Event_trig[4] is selected for channel gate on     
              |                      | 100  -  Event_trig[5] is selected for channel gate on     
              |                      | 101  -  Event_trig[6] is selected for channel gate on     
              |                      | 110  -  Event_trig[7] is selected for channel gate on     
              |                      | 111  -  Event_trig[8] is selected for channel gate on     
        ------+----------------------+----------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEAS_STAT']='''

    0x0618:    MEAS_STAT - Status of measurements

        This register resides in the VIC FPGA.

        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                    
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        01:00 | RX_TRG_ST | **FIXME: Obsolete w/ MAX11198 / For FPVI measure                                                                                                                               
              |           | 1  -  has enabled RX measure trigger, writing to channel sample count register clears it. This state is related to the register MSMPL_REQ.TRG and register CH_MMODE.MEAS_MODE. 
        ------+-----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MIR_CPUL']='''

    0x0148:    MIR_CPUL - Memory Request Write Address (lower 32-bits)


        ------+-------+------------------------------------------------
          Bit | Name  | Description                                    
        ------+-------+------------------------------------------------
        31:00 | ADDR  | Lower 32-bits Address for Memory Request Write 
        ------+-------+------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['MIR_CPUU']='''

    0x014C:    MIR_CPUU - Memory Request Write Address (upper 32-bits)


        ------+-------+------------------------------------------------
          Bit | Name  | Description                                    
        ------+-------+------------------------------------------------
        31:00 | ADDR  | Upper 32-bits Address for Memory Request Write 
        ------+-------+------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['MSMPL_REQ']='''

    0x0608:    MSMPL_REQ - Shadow of channel msmpl register

        This register resides in the VIC FPGA.
        If MSMPL_REQ.CH_SMPL_VAL is ZERO, the measurement will capture zero samples.

        ------+--------------+------------------------------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                                                  
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------
        31:30 | CLR_MEAS_ERR | Write 3 to clear the measure error message in MEAS_ACCU.MEAS_ERR.                                                            
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------
           18 | TRG          | 1 - generate CPU trigger to start measurement mode 1.                                                                        
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------
           17 | ARM_WE       |                                                                                                                              
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------
           16 | ARM          | Start measurement with next trigger, resets automatically after FIFO_ SMPL_CNT.SMPL_CNT equals to the MSMPL_REQ.CH_SMPL_VAL. 
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------
        14:00 | CH_SMPL_VAL  | The shadow value of the register CH_MSMPL. The max value is 8192.                                                            
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['RAIL_MISC']='''

    0x0500:    RAIL_MISC - Rail DAC read select and rail switch of channel

        This register resides in the VIC FPGA. This register manages the channel Rail DAC per channel.

        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
          Bit | Name              | Description                                                                                                                  
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           31 | RP                | 1 - Rail DAC ramping in process. (ramp is 4LSB per 10uS)                                                                     
              |                   | 0 - idle                                                                                                                     
              |                   | Note: SPI reads while RP=1 will not perform the read from SPI since the shared SPI bus is busy updating the RDAC.            
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           30 | NRAIL_BAL_TOO_BIG | (SPI read from power box)                                                                                                    
              |                   | 1: ????                                                                                                                      
              |                   | 0: ????                                                                                                                      
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           29 | PRAIL_BAL_TOO_BIG | (SPI read from power box)                                                                                                    
              |                   | 1: ????                                                                                                                      
              |                   | 0: ????                                                                                                                      
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           28 | NRAIL_30A_TOO_BIG | (SPI read from power box)                                                                                                    
              |                   | 1: ????                                                                                                                      
              |                   | 0: ????                                                                                                                      
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           27 | PRAIL_30A_TOO_BIG | (SPI read from power box)                                                                                                    
              |                   | 1: ????                                                                                                                      
              |                   | 0: ????                                                                                                                      
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
        26:25 | ID                | 2-bit identification for channel (SPI read from power box)                                                                   
              |                   | 0: Segment 1, Channel 1                                                                                                      
              |                   | 1: Segment 1, Channel 2                                                                                                      
              |                   | 2: Segment 2, Channel 1                                                                                                      
              |                   | 3: Segment 2, Channel 2                                                                                                      
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           24 | TEMP_GT_75DEG     | Temperature error status via SPI read from power box (should be identical to summary status reported in BRD_CSR.PS_IRQ_CHECK 
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           23 | SW_SPI_BSY        | SW block is busy for pending or active R/W of switches                                                                       
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
        20:17 | DBG_SPI_SM        | Not for SW use. Info for debug                                                                                               
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
        16:14 | DBG_SPI_XFR       | Not for SW use. Info for debug                                                                                               
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
        13:12 | SW_SPI_STATE      | Not for SW use. Info for debug                                                                                               
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           11 | WR_BSY_ERR        | Write to POS/NEG while rail busy                                                                                             
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           10 | CTL_WE            | WE [9:8]                                                                                                                     
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           09 | SPD               | 1 - fast mode, 0 - slow mode. One of the CBITS.                                                                              
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           08 | PWR               | 1 - power down, 0 - normal operation. One of the CBITS.                                                                      
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           07 | VREF_WE           |                                                                                                                              
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
        06:05 | VREF              | DAC Control Register for Voltage Reference                                                                                   
              |                   | 00  -  external reference                                                                                                    
              |                   | 01  -  1.024V                                                                                                                
              |                   | 10  -  2.048V (default)                                                                                                      
              |                   | 11  -  external reference                                                                                                    
              |                   | Note: this will affect the RAIL DAC control register immediately.                                                            
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           04 | 30A_EN_WE         |                                                                                                                              
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           03 | 30A_EN            | DAC Control Register for Voltage Reference (SPI write to power box)                                                          
              |                   | 1: FC_30A_ENABLE_POS/NEG_L=0 (Enabled)                                                                                       
              |                   | 0: FC_30A_ENABLE_POS/NEG_L=1 (Disabled)                                                                                      
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
           02 | RAIL_SW_A_WE      |                                                                                                                              
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------
        01:00 | RAIL_SW_A         | (SPI write to power box)                                                                                                     
              |                   | 00 - split (+/ -  36)                                                                                                        
              |                   | 01 - Pos (+72/ - 10)                                                                                                         
              |                   | 10 - Neg (-72/+10)                                                                                                           
              |                   | 11 - All switches off                                                                                                        
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['RDAC_DATA']='''

    0x0504:    RDAC_DATA - Rail DAC data of channel

        This register resides in the VIC FPGA. Content of this register is sent to the external RDAC chip.

        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                                                                   
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           29 | NEG_RAMP_DISABLE | Disable ramping for positive rail value `NEG' if written at the same time as NEG (to support HW rail switching sequence from balanced to 30A) 
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           28 | NEG_WE           |                                                                                                                                               
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
        27:16 | NEG              | Negative Rail                                                                                                                                 
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           13 | POS_RAMP_DISABLE | Disable ramping for positive rail value `POS' if written at the same time as POS (to support HW rail switching sequence from balanced to 30A) 
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           12 | POS_WE           |                                                                                                                                               
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
        11:00 | POS              | Positive Rail                                                                                                                                 
        ------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RDSIZE']='''

    0x0910:    RDSIZE - Read size per channel for DDRDAT hydrant reads.

        When using the external measurement memory hydrant, DDRDAT and DDRDAT_P, the RDSIZE register VAL field (when enabled) will be determine the number of measurement items to be read back on each channel. When disabled, DDRDAT_P always auto-increments.
        Note: RDSIZE.ENABLE must be 0 when reading Settle Capture data from memory.
        --------------------------------------------------------------------------------
        NOTE: FW does not check for valid VAL. If invalid VAL is programmed, FW operation will NOT be correct.
        --------------------------------------------------------------------------------
        SW use of valid VAL is assumed.

        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                                  
        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | ENABLE_WE |                                                                                                                                                                                              
        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | ENABLE    | 0: DDRDAT_P auto-increments for read/write without using RDSIZE (e.g. FRW sequencer data).                                                                                                   
              |           | 1: Use the RDSIZE register VAL field to specify the number of measurement items to be read back before jumping to next channel start address.                                                
        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | VAL_WE    |                                                                                                                                                                                              
        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        28:00 | VAL       | Specifies the number of measurement items read back from each channel using the DDRDAT/DDRDAT_P registers.  NOTE: 0 IS REQUIRED IF ENABLE=0 AND AN ILLEGAL VALUE FOR THIS FIELD IF ENABLE=1. 
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RLY']='''

    0x0704:    RLY - RELAY controls of channel

        This register resides in the VIC FPGA.
        A:B mux operation:
        Expect that sense is always modified in separate steps of the connect/disconnect flow
        If only A or B is connected, the corresponding sense lines for the A vs B mux will be used as the force
        If both A and B are connected for 30A operation
        SW must modify only one of either A or B sense lines at the sense step of the connection/disconnection sequence
        SW must use group write to connect/disconnect the force lines for both A and B
        When BRD_CSR.IE = 0 (ignore errors is OFF), these RELAY signal (exclude the LFC) would also be reset when load board present error, cable error or PS fan error asserted.

        ------+---------+--------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                          
        ------+---------+--------------------------------------------------------------------------------------
           19 | HHS_WE  |                                                                                      
        ------+---------+--------------------------------------------------------------------------------------
           18 | HHS     | HexSense HS                                                                          
              |         | 0 - open RLY_HHS_CH (remote high sense) for channel,                                 
              |         | 1 - close RLY_HHS_CH (remote high sense) for channel                                 
        ------+---------+--------------------------------------------------------------------------------------
           17 | LHS_WE  |                                                                                      
        ------+---------+--------------------------------------------------------------------------------------
           16 | LHS     | HexSense LS                                                                          
              |         | 0 - open RLY_LHS_CH (remote low sense) for channel,                                  
              |         | 1 - close RLY_LHS_CH (remote low sense) for channel                                  
        ------+---------+--------------------------------------------------------------------------------------
           15 | HFC_WE  |                                                                                      
        ------+---------+--------------------------------------------------------------------------------------
           14 | HFC     | // this field shared for both rsrc of a channel                                      
              |         | 0 - open RLY_HF_*_CAL for channel,                                                   
              |         | 1 - close RLY_HF_*_CAL for channel                                                   
        ------+---------+--------------------------------------------------------------------------------------
           13 | LFC_WE  |                                                                                      
        ------+---------+--------------------------------------------------------------------------------------
           12 | LFC     | // this field shared for both rsrc of a channel                                      
              |         | 0 - open RLY_LF_*_CAL for channel,                                                   
              |         | 1 - close RLY_LF_*_CAL for channel, setting delayed close from register RLY_LFC_DLY. 
        ------+---------+--------------------------------------------------------------------------------------
           11 | GC_WE   |                                                                                      
        ------+---------+--------------------------------------------------------------------------------------
           10 | GC      | // this field shared for both rsrc of a channel                                      
              |         | 0 - open GND_COMM_CH relay for channel,                                              
              |         | 1 - close GND_COMM_CH relay for channel                                              
        ------+---------+--------------------------------------------------------------------------------------
           07 | RHS1_WE |                                                                                      
        ------+---------+--------------------------------------------------------------------------------------
           06 | RHS1    | 0 - open RLY_HS_CH (remote high sense) for channel,                                  
              |         | 1 - close RLY_HS_CH (remote high sense) for channel                                  
        ------+---------+--------------------------------------------------------------------------------------
           05 | RLS1_WE |                                                                                      
        ------+---------+--------------------------------------------------------------------------------------
           04 | RLS1    | 0 - open RLY_LS_CH (remote low sense) for channel,                                   
              |         | 1 - close RLY_LS_CH (remote low sense) for channel                                   
        ------+---------+--------------------------------------------------------------------------------------
           03 | FH1_WE  |                                                                                      
        ------+---------+--------------------------------------------------------------------------------------
           02 | FH1     | 0 - open RLY_HF_*_CH for channel,                                                    
              |         | 1 - close RLY_HF_*_CH for channel                                                    
        ------+---------+--------------------------------------------------------------------------------------
           01 | FL1_WE  |                                                                                      
        ------+---------+--------------------------------------------------------------------------------------
           00 | FL1     | 0 - open RLY_LF_*_CH for channel,                                                    
              |         | 1 - close RLY_LF_*_CH for channel                                                    
        ------+---------+-------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RLY_CSR']='''

    0x0700:    RLY_CSR - Busy and SPI self-test

        Busy status and test bits for the relay driver self test function (results go into DBG_RLY_TEST)

        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                                                     
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | BUSY      | Relay driver update in progress (incl self-test)                                                                                                                                                                
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | TEST_SDO  | Start SPI transaction with two extra bits before normal load data for relay driver. Those bits have 1/0 pattern to ensure there is no stuck at 0 or 1 problem with the relay drivers (or problem with CS/SCLK). 
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | PDCD_L_WE |                                                                                                                                                                                                                 
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | PDCD_L    | Relay Driver Pull Down Current Disable (Seg1 ONLY)                                                                                                                                                              
              |           | 0: Enabled                                                                                                                                                                                                      
              |           | 1: Disabled                                                                                                                                                                                                     
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | SPLD_L_WE |                                                                                                                                                                                                                 
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | SPLD_L    | Relay Driver Short-Protection Latch-Off Disable Input (Seg1 ONLY)                                                                                                                                               
              |           | 0: Enabled                                                                                                                                                                                                      
              |           | 1: Disabled                                                                                                                                                                                                     
        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RLY_I_SHARE']='''

    0x0708:    RLY_I_SHARE - Current share relays Channels

        This register resides in the VIC FPGA and controls channel ganging in FV mode. These are photoMOS switches.
        When BRD_CSR.IE = 0, these signals would also be reset when load board present error, cable error and PS fan error asserted.

        ------+------------+------------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                      
        ------+------------+------------------------------------------------------------------------------------------------------------------
           05 | CH1MSTR_WE |                                                                                                                  
        ------+------------+------------------------------------------------------------------------------------------------------------------
        04:03 | CH1MSTR    | Channel 1 I-Master channel select bits                                                                           
              |            | 2'b00 : No Master                                                                                                
              |            | 2'b01 : Reserved (1st seg), Master channel 1 of 1st seg (2nd seg)  -- Relay control of I_share_ch1_ch3           
              |            | 2'b10 : Reserved                                                                                                 
              |            | 2'b11 : Reserved                                                                                                 
        ------+------------+------------------------------------------------------------------------------------------------------------------
           02 | CH2MSTR_WE |                                                                                                                  
        ------+------------+------------------------------------------------------------------------------------------------------------------
        01:00 | CH2MSTR    | Channel 2 I-Master channel select bits                                                                           
              |            | 2'b00 : No Master                                                                                                
              |            | 2'b01 : Master channel 1 of first seg -- Relay control of I_share_ch1_ch2 (1st seg) or I_share_ch1_ch4 (2nd seg) 
              |            | 2'b10 : Reserved                                                                                                 
              |            | 2'b11 : Reserved (1st seg), Master channel 1 of this seg -- Relay control of I_share_ch3_ch4 (2nd seg)           
        ------+------------+------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['RLY_I_SHARE_ERR']='''

    0x070C:    RLY_I_SHARE_ERR - RLY_I_SHARE error config registers

        This register resides in the VIC FPGA.
        Error is flagged for all reserved settings in the RLY_I_SHARE register.

        ------+-------------+------------------------------------------------------
          Bit | Name        | Description                                          
        ------+-------------+------------------------------------------------------
           01 | CH2MSTR_ERR | Invalid configuration for channel 2 I_SHARE register 
        ------+-------------+------------------------------------------------------
           00 | CH1MSTR_ERR | Invalid configuration for channel 1 I_SHARE register 
        ------+-------------+------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['RLY_LFC_DELAY']='''

    0x0714:    RLY_LFC_DELAY - Value for pulse closing rly_force_cal_l[4..1]

        This register resides in the VIC FPGA (Original Name: RLY_LF_CAL_DELAY).
        LFC delay close time = (register + 10) * 160ns

        ------+-------+----------------------------------------
          Bit | Name  | Description                            
        ------+-------+----------------------------------------
        15:00 | VAL   | Delay = (N+10) * 160ns, default is 5mS 
        ------+-------+---------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RLY_LFC_DLY']='''

    0x0710:    RLY_LFC_DLY - Set delayed closing of rly_force_cal_l

        This register resides in the VIC FPGA (Original Name: RLY_FORCE_CAL_L_DLY).

        ------+----------------+--------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                        
        ------+----------------+--------------------------------------------------------------------------------------------------------------------
        03:02 | RLY_LFC_DLY_ST | Status for delayed closing LFC (RLY_FORCE_CAL_L) relay.                                                            
              |                | 1 - the delay is going on. The LFC relay is going to be closed when the delay is done.                             
              |                | 0 - no delay is going on. When set the register RLY.LFC or the delayed counter done will set this bit 0.           
        ------+----------------+--------------------------------------------------------------------------------------------------------------------
        01:00 | RLY_LFC_DLY_EN | Write 1 to enable close LFC relay of channel after delay. The delay value is determined by register RLY_LFC_DELAY. 
        ------+----------------+-------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSC_CPI_FIFO']='''

    0x1D04:    RSC_CPI_FIFO - FIFO interface for CPI RSC count data

        The FIFO interface for CPI write the RSC count data into store FIFO.

        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                                                                                                                                                         
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:25 | CNT_FIFO_WR   | Number of the receiving fifo wr from CPI. Write a 1 to clear.                                                                                                                                                                                       
              |               | FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                                                             
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        24:21 | CNT_STORE_ALL | Number of the receiving store_all from CPI. Write a 1 to clear.                                                                                                                                                                                     
              |               | FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                                                             
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        20:00 | DATA          | Relay count data item from CPI. Data written to this register is entered into the segment RSC module Store FIFO. If the Store FIFO is full, the page ready signal is deasserted to implement flow control for writes to this register from the CPI. 
              |               | The MSB 11-bit is RSC_ID and the LSB 10-bit is counter_data.                                                                                                                                                                                        
              |               | FOR CPI USE ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                                                           
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSC_CSR']='''

    0x1D00:    RSC_CSR - RSC Config, Control, and Status

        Configure RSC operation, parameters and status.

        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                                                                                                                       
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | FIFO_OVF        | The overflow signal of the store FIFO. Write a 1 to clear                                                                                                                                                         
              |                 | FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                           
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | FIFO_UNF        | The underflow signal of the store FIFO. Write a 1 to clear                                                                                                                                                        
              |                 | FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                           
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | FIFO_FULL       | The full signal of the store FIFO                                                                                                                                                                                 
              |                 | FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                           
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | FIFO_EMPTY      | The empty signal of the store FIFO                                                                                                                                                                                
              |                 | FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                           
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | ACCU_BSY        | OR of (ACCU_FSM != IDLE) of all sub-modules.                                                                                                                                                                      
              |                 | FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                           
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | I2C_CTRL_BSY    | RSC I2C control FSM busy.                                                                                                                                                                                         
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | I2C_BSY         | I2C interface busy.                                                                                                                                                                                               
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | RSC_BSY         | OR of                                                                                                                                                                                                             
              |                 | ACCU_BSY                                                                                                                                                                                                          
              |                 | I2C_CTRL_BSY                                                                                                                                                                                                      
              |                 | I2C_BSY                                                                                                                                                                                                           
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | I2C_CTRL_RST    | For RSC I2C control FSM module only (TBD).                                                                                                                                                                        
              |                 | FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                           
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | RSC_RST         | Global reset, for whole RSC modules                                                                                                                                                                               
              |                 | FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                           
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | FACTORY_MODE_WE |                                                                                                                                                                                                                   
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | FACTORY_MODE    | Switch the I2C control path to the local bus for SW access to the F-RAM using the RSC_FRAMDAT hydrant. Note that if FACTORY_MODE is a 0, and read operation on the RSC_FRAMDAT hydrant will result in a DEADBAD1. 
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | STORE_ALL       | A write of a logic one to this bit will cause the F-RAM count values to be updated for all FPGA relay counters that are non-zero.                                                                                 
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSC_FRAMDAT']='''

    0x1D0C:    RSC_FRAMDAT - F-RAM Data


        ------+-------+----------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                              
        ------+-------+----------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Write or read the data stored in F-RAM at the address specified in register RSC_FRAMDAT_P.               
              |       | When bit31 of read data is logic high, it stands for hitting the storage limit (register STORAGE_LIMIT). 
        ------+-------+---------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSC_FRAMDAT_P']='''

    0x1D08:    RSC_FRAMDAT_P - F-RAM Address

        The capacity of F-RAM which is installed for RSC is 8192x8-bit. The value of the ADR shall be a multiple of 4 and its maximum is 8188 (0x1FFC).

        ------+-------+----------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                            
        ------+-------+----------------------------------------------------------------------------------------
        15:00 | ADR   | The starting address of the F-RAM which stored the relay switch times after installed. 
              |       | The value shall be a multiple of 4. Its value starts from 0 to maximum 8188 (0x1FFC).  
              |       | It increases 4 automatically after write/read the register RSC_FRAMDAT.                
        ------+-------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSC_I2C_CSR']='''

    0x1D70:    RSC_I2C_CSR - Segment RSC Module I2C Config, Control, and Status

        Configure I2C operation, selecting bit speed and port.
        Changes to config while the state machine is active will produce undefined results and generate an error status.

        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                                                                                                                                                        
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | BUSY       | Controller is busy                                                                                                                                                                                                                                 
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | ACT_IDLE   | Controller is Idle in a Start without Stop state.                                                                                                                                                                                                  
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        27:24 | SM         | Current state of the state machine                                                                                                                                                                                                                 
              |            | 000: Idle state                                                                                                                                                                                                                                    
              |            | Non-Zero: Not Idle state                                                                                                                                                                                                                           
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        23:22 | RD_PTR     | Current state of the byte read pointer                                                                                                                                                                                                             
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | COL_ERR    | A collision occurred on the I2C bus. Write a 1 to clear                                                                                                                                                                                            
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | NAK_ERR    | A NAK occurred while in transmit mode. The SM will automatically issue a STOP command and will return to the IDLE state. Writes to the Write register will be flushed, but will not be serialized until this error is cleared. Write a 1 to clear. 
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | NSI_ERR    | A start command was not issued with WRITE when SM was in the IDLE state. Write 1 to clear.                                                                                                                                                         
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | RD_ERR     | Write to Read register while SM is busy. Write 1 to clear                                                                                                                                                                                          
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | WR_ERR     | Write to CSR while SM is busy. Write 1 to clear                                                                                                                                                                                                    
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | SDA_DLY_WE |                                                                                                                                                                                                                                                    
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:08 | SDA_DLY    | Select delay for SDA output                                                                                                                                                                                                                        
              |            | 0 = 24ns delay                                                                                                                                                                                                                                     
              |            | 1 = 32ns delay                                                                                                                                                                                                                                     
              |            | 2 = 40ns delay                                                                                                                                                                                                                                     
              |            | 3 = 48ns delay                                                                                                                                                                                                                                     
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | RST        | State Machine reset (fatal recovery only)                                                                                                                                                                                                          
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSC_I2C_RD']='''

    0x1D78:    RSC_I2C_RD - Segment RSC Module I2C Read

        Reads are flow controlled stopping segment data processing until shift operation is complete. Reading of the register after the write-operation completes returns shifted in data.

        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                 
        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | DAT   | 1 to 4 bytes of shifted data.  Bit Data shifts in through the LSB (least significant bit) of the selected byte. Shifts are initiated through writes to the I2C_WR register. 
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSC_I2C_WR']='''

    0x1D74:    RSC_I2C_WR - Segment RSC Module I2C Write

        Writes are flow controlled stopping segment data processing until shift operation is complete. In write mode, goes to selected port.  In read mode, data is collected from the selected port.  Reading of the register after the write-operation completes returns shifted in data.

        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                                 
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | RD_RST   | Reset the read data byte pointer to 0                                                                                                                                                       
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | START    | Issue Start command prior to data shift.                                                                                                                                                    
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | STOP     | Issue Stop command after shift operation.                                                                                                                                                   
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | MODE     | 1= Do write shift, 0= Do read shift.                                                                                                                                                        
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        25:24 | SHFT_CNT | 1 to 4 shifts (zero based). 0 = byte0 shifted (), 1 = byte1 and byte0 shifted ([7:0], [15:8]), ... 3 = 4 bytes shifted and should only be used for Mode = 0 or loading costant value bytes. 
              |          | Control bits - 7:0                                                                                                                                                                          
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        23:16 | BYTE2    | Thrid byte of data to shift.  Data shifts out the MSB (bit 23)                                                                                                                              
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:08 | BYTE1    | Second byte to shift out. Data shifts out the MSB first, (bit 15).                                                                                                                          
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | BYTE0    | First byte to shift out. Data shifts out the MSB first, (bit 7)                                                                                                                             
        ------+----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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

        RESOURCE MEMORY IS NOT IMPLEMENTED AS OF CPIn FW VERSION 1.6.3
        Supports the Resource Mask (used for non-broadcast writes/reads) and the Resource Memory (used for broadcast writes). See CPI Broadcast
        section for more information on resourcing for broadcast writes.
        Loading and using the Resource Mask:
        . Write(RSRC_MSK_P, CLR | ADR_WE) // clears the RSRC_MSK and sets RSRC_MSK_P to 0
        . Write(RSRC_MSK, resource selection[31:0])
        . Write(RSRC_MSK, resource selection[63:64]) // ... etc, until all resources are updated
        . Write(Function, data)  // This write uses the resource selection from the RSRC_MSK register
        Loading the Resource Memory: (must be done per segment)
        . Write(RSRC_MSK_P, CLR | ADR_WE);  // clears the RSRC_MSK and sets RSRC_MSK_P to 0
        . Write(RSRC_MSK, resource selection[31:0])
        . Write(RSRC_MSK, resource selection[63:64]) // ... etc, until all resources are updated
        . Write(RSRC_MSK_P, RM_WR | ADR_WE | RM_EXT | ADR); // Load Resource Memory location {rm_ext | adr} with contents of RSRC_MSK
        Reading the Resource Memory: (must be done per segment)
        . Write(RSRC_MSK_P, RM_RD | ADR_WE | RM_EXT | ADDR); // Read Resource Memory location {rm_ext | addr } into the Resource Mask register
        . Write(RSRC_MSK_P, ADR_WE);  // Set rsrcMsk pointer to 0
        . Read(RSRC_MSK); // Read Resource Memory location {rm_ext | addr } bits [31:0]
        . Read(RSRC_MSK); // Read Resource Memory location {rm_ext | addr } bits [63:32] , etc
        Using the Resource Memory :  (only during a broadcast write)
        . Write(RSRC_MSK_P, RM_RD | ADR_WE | RM_EXT | ADR); // Loads contents of Resource Memory location {rm_ext | adr } into the Resource Mask
        . Write(Func | MaxRsrc-1, data); // Uses Resource Mask (rsrc = MaxRsrc-1} for write to Func

        ------+------------------+--------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                
        ------+------------------+--------------------------------------------------------------------------------------------
        26:24 | RM_EXT           | Address extension bits for RsrcMem. These bits are latched when RM_RD or                   
              |                  | Control bits - IDX_EXT,ADR                                                                 
              |                  | RM_WR is active. 9bit addr=512 locations                                                   
              |                  | THIS FIELD IS NOT IMPLEMENTED AS OF CPIn FW VERSION 1.6.3                                  
        ------+------------------+--------------------------------------------------------------------------------------------
           23 | RM_WR            | Write/latch RsrcMask content into RsrcMem                                                  
              |                  | Control bits - addr                                                                        
              |                  | THIS FIELD IS NOT IMPLEMENTED AS OF CPIn FW VERSION 1.6.3                                  
        ------+------------------+--------------------------------------------------------------------------------------------
           22 | RM_RD            | Read/latch RsrcMem content into RsrcMask register                                          
              |                  | Control bits - addr                                                                        
              |                  | THIS FIELD IS NOT IMPLEMENTED AS OF CPIn FW VERSION 1.6.3                                  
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
              |                  | If RM_WR or RM_RD are set, then these bits are overloaded as LSB address for the 512 x N   
              |                  | Resource Memory                                                                            
        ------+------------------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SAMPLE_CNT']='''

    0x0818:    SAMPLE_CNT - Sample Count (after averaging)

        This register can be read to determine the number of samples taken on each channel since the last time the channel was ARM'd.  It is reset to 0 the next time the digitizer is ARM'd, or when software writes DIG_CSR.CLR_SAMPLE_CNT.  When a successful measurement capture sequence is complete, the number stored in this register should equal DIG_CSR.COUNT.

        ------+------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                                                                                                                                                                                         
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:30 | DIG_TR_ERR | Trigger errors (clear by writing 3)                                                                                                                                                                                                                                                 
              |            | 0: No trigger error                                                                                                                                                                                                                                                                 
              |            | 1: Trigger ignored during acquisition:                                                                                                                                                                                                                                              
              |            | Start Trigger received and SAMPLE_CNT.VAL != DIG_CSR.COUNT (or if COUNT=0 and VAL!=0x40000)                                                                                                                                                                                         
              |            | Step Trigger received and DIG_AVG.COUNT averages not acquired                                                                                                                                                                                                                       
              |            | 2: Trigger received when DIG_CSR.TRE=1 and DIG_CSR.ARM=0                                                                                                                                                                                                                            
              |            | 3: Capture trigger occurs before available data (negative trigger)                                                                                                                                                                                                                  
              |            | Note: This is also reset to 0 when DIG_CSR.CLR_SAMPLE_CNT is written.                                                                                                                                                                                                               
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        18:00 | VAL        | Number of samples (each including DIG_AVG.COUNT readings) captured since the last ARM. The count specifies the number of captured samples. For example, 10 for DIG_CSR.EN=1 is 10 MI samples and for DIG_CSR.EN=3 is 10 MV/MI pairs. The value is undefined if DIG_TR_ERR is not 0. 
        ------+------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['SEG0_CTL']='''

    0x0010:    SEG0_CTL - Segment 0 control register


        ------+-------------------+-------------------------------------------------------------------------------------------------
          Bit | Name              | Description                                                                                     
        ------+-------------------+-------------------------------------------------------------------------------------------------
           13 | BP_HVAUTHZD_NC_WE |                                                                                                 
        ------+-------------------+-------------------------------------------------------------------------------------------------
           12 | BP_HVAUTHZD_NC    | Write a one to this bit to turn the CPI BP_HVAUTHZD pin into an output. Set this                
              |                   | bit only if the Instrument does not connect the CPI BP_HVAUTHZD pin to the backplane. This is   
              |                   | mainly for existing instruments that do not have this BP connection. All new instruments should 
              |                   | connect the CPI BP_HVAUTHZD pin to the backplane HVAUTHZD pin and zero out this bit.            
        ------+-------------------+-------------------------------------------------------------------------------------------------
           11 | HVAUTHZD_OVR_WE   |                                                                                                 
        ------+-------------------+-------------------------------------------------------------------------------------------------
        10:09 | HVAUTHZD_OVR      | 00: Bypass (input goes to output)                                                               
              |                   | 01: Bypass (input goes to output)                                                               
              |                   | 10: Override drive 0                                                                            
              |                   | 11: Override drive 1                                                                            
        ------+-------------------+-------------------------------------------------------------------------------------------------
           08 | IC_HVAUTHZD       | State of downstream HVAuthzd signal. (output) Could be different than BP_HVAuthzd               
              |                   | due to override high and override low control                                                   
        ------+-------------------+-------------------------------------------------------------------------------------------------
           07 | BP_HVAUTHZD       | State of back-plane HVAuthzd signal regardless of override field (input)                        
        ------+-------------------+-------------------------------------------------------------------------------------------------
           06 | TMO_WE            |                                                                                                 
        ------+-------------------+-------------------------------------------------------------------------------------------------
        05:00 | TMO               | Timeout value for Segment CPU reads in 1ms increments. Max = 63 ms. When the timeout value      
              |                   | is zero, timeout occurs in 1ms. Segment CPU read timeouts assert SBUS_CTL.RD_TO which is ORed   
              |                   | into SEG_STATL.SEG_ERR.                                                                         
        ------+-------------------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SEG0_STATL']='''

    0x0008:    SEG0_STATL - Segment Status (lower 32-bits)


        ------+--------------------+--------------------------------------------------------------------------------------
          Bit | Name               | Description                                                                          
        ------+--------------------+--------------------------------------------------------------------------------------
        31:24 | EVC_STAT           | Event control status, see erx_csr, etx_csr registers for bit descriptions            
              |                    | [7-5] : 0                                                                            
              |                    | [4] : etx_csr_pllck                                                                  
              |                    | [3] : erx_csr_alck                                                                   
              |                    | [2] : erx_csr_adone                                                                  
              |                    | [1] : erx_csr_chkerr                                                                 
              |                    | [0] : erx_csr_lnkerr                                                                 
        ------+--------------------+--------------------------------------------------------------------------------------
        23:16 | OPA_STAUS          | Status from Output Packet Arbitrator.                                                
              |                    | [7]: OPA Log Trigger Status - high indicates triggered                               
              |                    | [6]: OPA Log Enabled Status - high is enabled                                        
              |                    | [5]: Reserved                                                                        
              |                    | [4]: Reserved                                                                        
              |                    | [3]: OPA PCIe Receiver buffer credit error due to an abort                           
              |                    | [2]: OPA Segment Length Error - length mismatch detected                             
              |                    | [1]: OPA Segment Arbitration Error - bad arbitration with segments                   
              |                    | [0]: OPA Segment Command Error  - bad command from segment                           
        ------+--------------------+--------------------------------------------------------------------------------------
        15:08 | IPP_STATUS         | Status from InPacket Processor.                                                      
              |                    | [7]: IPP Log Trigger Status - high indicates triggered                               
              |                    | [6]: IPP Log Enabled Status - high is enabled                                        
              |                    | [5]: IPP PCIe Byte Enable Error - non 32-bit transaction detected                    
              |                    | [4]: IPP PCIe Transaction Type Error - unsupported type detected                     
              |                    | [3]: IPP PCIe Poison Bit Status - a packet had a poison bit set                      
              |                    | [2]: IPP PCIe Length Error - length mismatch from expected                           
              |                    | [1]: IPP PCIe Frame Error - start/end of packet mismatch                             
              |                    | [0]: IPP PCIe Interface Error - error status from PCIe core                          
        ------+--------------------+--------------------------------------------------------------------------------------
           02 | WCHDOG             | Interrupt frequency watchdog counter detected 31 interrupts sent within the WD_TIMER 
              |                    | period.  See ITR_CTL register.                                                       
        ------+--------------------+--------------------------------------------------------------------------------------
           01 | TIMEOUT_STATUS     | Read back Timeout status bit                                                         
        ------+--------------------+--------------------------------------------------------------------------------------
           00 | MSI_TIMEOUT_STATUS | Read back Timeout status bit                                                         
        ------+--------------------+-------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SEG0_STATU']='''

    0x000C:    SEG0_STATU - Segment Status (upper 32-bits)


        ------+----------+-------------------------------------------------------------------
          Bit | Name     | Description                                                       
        ------+----------+-------------------------------------------------------------------
        31:24 | SEG_TAG  | Contains a copy of the TagDelay.Tag value.                        
        ------+----------+-------------------------------------------------------------------
        07:00 | SQR_STAT | Sequencer Ram Controller status - see SQR_ERR register            
              |          | [7] : Sqram controller initialization done signal                 
              |          | [6] : Sqram controller PLL lock signal                            
              |          | [5] : Sqram controller PLL loss of lock error detect              
              |          | [4] : Reserved - 0                                                
              |          | [3] : seg2 (or seg4 if CPIN4) data sequencer start delay detected 
              |          | [2] : seg1 (or seg3 if CPIN4) data sequencer start delay detected 
              |          | [1] : seg2 (or seg4 if CPIN4) data sequencer start timing error   
              |          | [0] : seg1 (or seg3 if CPIN4) data sequencer start timing error   
        ------+----------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SEG_DIAG']='''

    0x0000:    SEG_DIAG - Tag and Delay Accum value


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
registry['help']['reg']['SETTLE_CTL']='''

    0x0834:    SETTLE_CTL - Settle Capture and Windows

        Enable settle capture.
        When settle capture is enabled, MV will have the averaged measurements for FV mode settling and MI will have the averaged measurements for FI settling. The capture is ignores averaging and the delay between captures gets an override to be 4us step. It is also assumed that capture was setup for MV/MI capture so both the values used for active settle and status bits are simultaneously captured. For FV mode, status bits are in MI and for FI mode, the status bits are in MV.
        Note: RDSIZE.ENABLE must be 0 when reading Settle Capture data from memory.
        To capture settle information for debug:
        Write any registers that will require a settle
        Wait for capture busy, VIC_STAT.SETTLE_CAP_BSY, to drop
        Save the MV_RNG/IRNG as first line or in filename, then all MV/MI data to a file as pairs of decimal values (preferably in hex format)
        Post-process the data with a script to pull out noise data and status bits into CSV for analyzing in spreadsheet
        Status bits:
        29:    1 (so status info can always be identified as positive number with 1 here that will never happen for
        noise data)
        28:    0 (so that SW/dumper never see signed value)
        27:    ds_fsm_busy
        26:    update_busy
        25-23:    mgr_xact_cnt[2:0] (rollover counter to indicate how many FCM page writes between samples)
        22:    irng / hrng update pending
        21:    con_busy
        20:    basic_settle_busy
        19:    connect/gate FSM busy
        18:    settle_req
        17:    settle_pend
        16:    connect gate req
        15:    TMR_BSY
        14:    gate on
        13:    Mode Error
        12:    Settle Timeout
        11:    noise magnitude > noise window
        10:    Active settle busy
        9 - 2:     Active settle count (countdown to 0 for settled, nonzero is still settling). Least significant 8bits
        of counter loaded with ACT_SETTLE.VAL
        1:     CAL overrange
        0:     Pre-CAL overrange

        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                                                                                           
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | CAPTURE_EN_WE    |                                                                                                                                                                       
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | CAPTURE_EN       | Override a CPU capture start to use trigger instead of CPU start and override the step size to be 4us.                                                                
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | RANGE_ERR        | Force value is beyond what measure range can support                                                                                                                  
              |                  | FW DEBUG only, not for SW use.                                                                                                                                        
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
        12:01 | NWPS             | New windows post settle (saturates if more than 2^12)                                                                                                                 
              |                  | FW DEBUG only, not for SW use.                                                                                                                                        
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | CAPTURE_COMPLETE | Capture of active settle for this channel has been completed. Cleared by user writing 1, writing CAPTURE_EN 0->1, or user capture that overwrites the settle capture. 
        ------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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

    0x0200:    STATUS - The Status of the whole system

        This register resides in the VIC FPGA.

        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                                                                         
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | OVF_UNF       | Overflow/Underflow of ADC value (from DIG_MV_DATA/DIG_MI_DATA)                                                                                                      
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | DIG_TR_ERR    | OR of all channel DIG_TR_ERR                                                                                                                                        
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
        12:11 | CAPTURE_BSY   | Capture engine is busy for Channels 2 (bit 12) and 1 (bit 11). Read of DDRDAT or clear of sample count for any channel should not be done until this busy bit is 0. 
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | DDR_INIT      | DDR initialization is complete and the DDR memory is available for storage operations.                                                                              
              |               | 0 : DDR initialization NOT complete                                                                                                                                 
              |               | 1: DDR initialization complete                                                                                                                                      
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | BIST_ERR      | Set to 1 to indicate that the DDR3 BIST engine detected an error when running DDR3 BIST tests.  This is a mirror of the ERR bit in the DDR_BIST_CSR register        
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | MEAS_ERR      | OR of all channel MEAS_ACCU.MEAS_ERR                                                                                                                                
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:06 | ADC_BUSY      | Measurement busy for each channel (legacy FPVI measure).                                                                                                            
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | AWG_TR_ERR    | OR of all channel AWG_CSR.TR_ERR                                                                                                                                    
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | AWG_CTL_BUSY  | OR of all channel AWG_CSR.BUSY                                                                                                                                      
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | CH_CTL_BUSY   | OR of all channel BRD_CSR.FCBUS_IF_BUSY                                                                                                                             
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | RAIL_DAC_BUSY | 1  -  One of the Rail DAC ramping in process.                                                                                                                       
              |               | 0 - Idle                                                                                                                                                            
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | CHANMSTR_ERR  | Related to the Register RLY_I_SHARE_ERR.                                                                                                                            
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | SYS_BUSY      | OR of                                                                                                                                                               
              |               | CH_CTL_BUSY                                                                                                                                                         
              |               | AWG_CTL_BUSY                                                                                                                                                        
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['STORAGE_LIMIT']='''

    0x1DF8:    STORAGE_LIMIT - Storage Data Limitation

        The limitation of storage data in F-RAM. When the new calculated data exceeds the limitation, the bit31 of the storage data will be set to logic high, it stands for the saturated condition.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+-------+-----------------------------------------
          Bit | Name  | Description                             
        ------+-------+-----------------------------------------
        30:00 | VAL   | The limitation of storage data in F-RAM 
        ------+-------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TAGDELAY']='''

    0x0004:    TAGDELAY - Diag 32bit debug register


        ------+-------+-----------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                             
        ------+-------+-----------------------------------------------------------------------------------------
        31:24 | TAG   | DelayTag value from the output of the Segment I/O queue. It will be reflected in the    
              |       | SEG_STATU.Tag field after Status Poller completes one polling loop.                     
        ------+-------+-----------------------------------------------------------------------------------------
        23:00 | DLY   | This field is here to provide consistency between segment 0 and segments 1 and 2 but is 
              |       | unused in segment 0. Any data value can be written but reads always return 0.           
        ------+-------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_CMPH']='''

    0x0828:    TM_CMPH - Per-pin voltage high / current src compare for TMU

        This is a resource-based, per-pin register.  The contents of this register specifies the high input voltage / src current compare for the associated pin. This value is used by the TSU to compare against the MV/MI values to determine CHI.
        The VAL field supports voltage and current with the same LSBs as DIG_MV_DATA and DIG_MI_DATA, depending on MVMI field.

        ------+---------+-----------------------------------------
          Bit | Name    | Description                             
        ------+---------+-----------------------------------------
           18 | MVMI_WE |                                         
        ------+---------+-----------------------------------------
           17 | MVMI    | 0: Use MV data for VAL                  
              |         | 1: Use MI data for VAL                  
        ------+---------+-----------------------------------------
           16 | VAL_WE  |                                         
        ------+---------+-----------------------------------------
        15:00 | VAL     | 16-bit compare voltage / current value. 
              |         | Compare High (CHI): MV(or MI) > VAL     
        ------+---------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_CMPL']='''

    0x082C:    TM_CMPL - Per-pin voltage low / current snk compare for TMU

        This is a resource-based, per-pin register.  The contents of this register specifies the low input voltage / snk current compare for the associated pin. This value is used by the TSU to compare against the MV/MI values to determine CLO.
        The VAL field supports voltage and current with the same LSBs as DIG_MV_DATA and DIG_MI_DATA, depending on MVMI field.

        ------+---------+--------------------------------------------
          Bit | Name    | Description                                
        ------+---------+--------------------------------------------
           18 | MVMI_WE |                                            
        ------+---------+--------------------------------------------
           17 | MVMI    | 0: Use MV data for VAL                     
              |         | 1: Use MI data for VAL                     
        ------+---------+--------------------------------------------
           16 | VAL_WE  |                                            
        ------+---------+--------------------------------------------
        15:00 | VAL     | 16-bit compare voltage / current value.    
              |         | Compare Low (CLO): MV(or MI) less than VAL 
        ------+---------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TS_CSR']='''

    0x0C00:    TS_CSR - Temperatue Sensor CSR

        Controls for implementation specific features for Temp Sensors.

        ------+--------------+-----------------------------------
          Bit | Name         | Description                       
        ------+--------------+-----------------------------------
           03 | DUT_ALERT    | 1 if temp sensor alert pin active 
        ------+--------------+-----------------------------------
           02 | PWR_ALERT    | 1 if temp sensor alert pin active 
        ------+--------------+-----------------------------------
           01 | INLET_ALERT  | 1 if temp sensor alert pin active 
        ------+--------------+-----------------------------------
           00 | OUTLET_ALERT | 1 if temp sensor alert pin active 
        ------+--------------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['VI_ADC_DATA']='''

    0x063C:    VI_ADC_DATA - Raw readings from MV/MI ADC

        Latest raw readings from MV/MI ADC (MAX11198).

        ------+-------+-------------------------
          Bit | Name  | Description             
        ------+-------+-------------------------
        31:16 | VDATA | ADC reading for voltage 
        ------+-------+-------------------------
        15:00 | IDATA | ADC reading for current 
        ------+-------+------------------------- 
'''

#################################################################################
registry['help']['reg']['XADC_CSR']='''

    0x0B00:    XADC_CSR - XADC Configuration and Status

        Controls for XADC.

        ------+--------+-------------------------------------------
          Bit | Name   | Description                               
        ------+--------+-------------------------------------------
           02 | AVG_WE |                                           
        ------+--------+-------------------------------------------
        01:00 | AVG    | Number of averages per sample.            
              |        | 0: Disabled  -  return one reading        
              |        | 1: Average 16 samples (~18uS per input)   
              |        | 2: Average 64 samples (~71uS per input)   
              |        | 3: Average 256 samples (~282uS per input) 
        ------+--------+------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['XADC_READ']='''

    0x0B04:    XADC_READ - Hydrant to read latest temperature and voltage from XADC

        Hydrant for ADC readings.

        ------+-------+-----------------------------------------------
          Bit | Name  | Description                                   
        ------+-------+-----------------------------------------------
        11:00 | VAL   | ADC reading memory locations                  
              |       | 0-31: Reserved                                
              |       | 32: VIC Internal Temperature (-273.15 offset) 
              |       | 33-63: Reserved                               
        ------+-------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['XADC_READ_P']='''

    0x0B08:    XADC_READ_P - Pointer for read hydrant

        Pointer for the XADC_READ hydrant. The pointer will wrap at 64 (no attempt made to wrap automatically at 32).

        ------+-------+-------------------------------------------------------
          Bit | Name  | Description                                           
        ------+-------+-------------------------------------------------------
        05:00 | PTR   | Pointer to the XADC read hydrant for reading contents 
        ------+-------+------------------------------------------------------- 
'''
#################################################################################
registry['help']['regs']='''
Name            |  Address | Description                                                                      
----------------+ ---------+----------------------------------------------------------------------------------
ACT_SETTLE      |  0x0830  | Active Settle Timer Control                                                      
AWG_AMPL        |  0x0424  | Waveform Amplitude                                                               
AWG_CSR         |  0x0400  | Generation Configuration                                                         
AWG_END         |  0x040c  | Waveform Stop Value                                                              
AWG_NUM_LOOPS   |  0x0418  | Number of Loops                                                                  
AWG_NUM_POINTS  |  0x0414  | Number of Points                                                                 
AWG_RAMDAT      |  0x0420  | Arbitrary Waveform Ram Data                                                      
AWG_RAMDAT_P    |  0x041c  | Arbitrary Waveform Ram Address                                                   
AWG_START       |  0x0408  | Waveform Start Value                                                             
AWG_STEP_SZ     |  0x0410  | Waveform Step Size                                                               
AWG_TRG_TIMER   |  0x0404  | Internal Trigger Timer                                                           
BAR5_MRR        |  0x0034  | Reserved for handling BAR5 reads                                                 
BRDCST_EN       |  0x0028  | Broadcast enable bits per segment                                                
BRDCST_MRR      |  0x0030  | Counter for broadcast read                                                       
BRDCST_MRW      |  0x002c  | Counter for broadcast writes                                                     
BRD_CSR         |  0x0208  | Board Control Register                                                           
CALBUS          |  0x0020  | CSR for CALBUS control and timer                                                 
CHAN_RW_STAT    |  0x0628  | Measurement count register (per-channel).                                        
CH_CDAC         |  0x031c  | Clamp DAC Channel                                                                
CH_CSR          |  0x0600  | Channel Reset Register                                                           
CH_CSR1         |  0x0304  | First Control and status register                                                
CH_CSR2         |  0x0308  | Second Control and status register                                               
CH_FDAC         |  0x0310  | Force DAC for channel                                                            
CH_FDAC_IMM     |  0x0314  | Force DAC with immediate update                                                  
CH_FMODE        |  0x030c  | Force mode controls for channel                                                  
CH_GATE_OFF     |  0x0330  | Gate off register in channel                                                     
CH_GDAC         |  0x0318  | Gate off DAC for channel                                                         
CH_MDLY         |  0x0328  | Delay between two samplings for channel                                          
CH_MISC         |  0x033c  | gate on off counter register                                                     
CH_MMODE        |  0x0320  | Measure mode controls for channel                                                
CH_MONITOR      |  0x0338  | Current and voltage monitor for channel                                          
CH_MSMPL        |  0x0324  | Number of samples to be acquired in channel                                      
CH_MSMPL_CNT    |  0x032c  | Number of samples acquired in channel                                            
CH_REV          |  0x0300  | Rev of floating FPGA on Channel                                                  
CH_TDAC_DATA    |  0x0340  | Threshold DAC data register CH                                                   
CH_THR_CTRL     |  0x0344  | Threshold control register CH                                                    
CKR_RST         |  0x0018  | Generate global and downstream reset                                             
COEFF_CAL       |  0x081c  | Data for calibration coefficients                                                
COEFF_CAL_P     |  0x0820  | Coefficient Calibration index                                                    
DBG_ANY_REG     |  0x0274  | Spare read only register                                                         
DBG_AWG_OUTPUT  |  0x04f8  | Current Output Data                                                              
DBG_AWG_STATE   |  0x04fc  | Firmware Debug Register                                                          
DBG_CAL_HFLF    |  0x07f8  | Segment cal bus relay controls for HF/LF (seg1 only)                             
DBG_CAL_HSLS    |  0x07f4  | Segment cal bus relay controls for HS/LS (seg1 only)                             
DBG_CH_FIFO     |  0x0334  | Channel FIFO for channel                                                         
DBG_CH_TEST_REG |  0x0374  | Test register                                                                    
DBG_ICL_MAX_SNK |  0x037c  | Continuous mode max iClamp sinking power                                         
DBG_ICL_MAX_SRC |  0x0378  | Continuous mode max iClamp sourcing power                                        
DBG_INFO_CHK    |  0x02f0  | Reading any information for debugging                                            
DBG_IO_HFLF     |  0x07f0  | Individual RELAY controls of channel HF/LF for A/B/CAL                           
DBG_IO_HSLS     |  0x07ec  | Individual photoMOS controls of channel HS/LS for A/B/HexSense/kelvin            
DBG_RAMDAT      |  0x1df4  | Debug ACCU Ram Data                                                              
DBG_RAMDAT_P    |  0x1df0  | Debug ACCU Ram Address                                                           
DBG_RLY_TEST    |  0x07fc  | Relay Driver Stuck at 0/1 Test results                                           
DBG_SETTLE      |  0x08f0  | Basic+Active Settle Timer Actual                                                 
DBG_SETTLE_PREV |  0x08f4  | Basic+Active Settle Timer Prior                                                  
DBG_TEST_REG    |  0x0270  | Test register for non-floating FPGA                                              
DCSYNC_CLK      |  0x001c  | CLK_DCSYNC Frequency Setting                                                     
DCSYNC_CLK2     |  0x0024  | Dual CLK_DCSYNC Phase and Frequency setting                                      
DDRDAT          |  0x0914  | External Memory data read hydrant (Measurements and future FRW)                  
DDRDAT_P        |  0x0918  | External memory DDRDAT hydrant pointer.                                          
DDR_BIST_CSR    |  0x0900  | BIST engine control and status                                                   
DDR_BIST_DPTH   |  0x0904  | Size of BIST operation in bytes                                                  
DDR_BIST_EADR   |  0x0908  | Error address for the last BIST operation                                        
DDR_BIST_EDAT   |  0x090c  | Erroneous data for the last BIST operation                                       
DDR_CH_OFFSET   |  0x091c  | Offset between channels in DDR capture memory                                    
DDR_CH_P        |  0x0920  | Current per channel pointer for DDR capture                                      
DEBUG_RD_FRAME  |  0x0630  | last read frame of channel                                                       
DEBUG_WR_FRAME  |  0x062c  | last write frame of channel                                                      
DIG_AVG         |  0x080c  | Digitize averaging control                                                       
DIG_CSR         |  0x0800  | Digitize control                                                                 
DIG_ID          |  0x0824  | Identifier for capture header of CPU armed captures                              
DIG_MI_DATA     |  0x0814  | Digitized current data, calibrated and accumulated                               
DIG_MV_DATA     |  0x0810  | Digitized single ended or differential voltage data, calibrated and accumulated  
DIG_START       |  0x0804  | Digitize start delay                                                             
DIG_STEP        |  0x0808  | Digitize step delay                                                              
EVRDBG          |  0x00e4  | Remote Event Debug                                                               
EVRGEN          |  0x00e0  | Remote Event Generator                                                           
FIFO_RD_DATA    |  0x0610  | The Rd-Data of Channel FIFO                                                      
FIFO_SMPL_CNT   |  0x060c  | Count of samples written into fifo of channel                                    
FIFO_STAT       |  0x0614  | Status of FIFOs channels                                                         
FIFO_WR_DATA    |  0x0624  | Last write data for channel FIFO                                                 
FPGA_DIAG       |  0x00f8  | FieldNames: B0, B1, B2, B3                                                       
FPGA_REV        |  0x00fc  | FPGA Revision                                                                    
GATE_ON         |  0x0604  | Channel gate on Register                                                         
GATE_TIME       |  0x0620  | gate on time 23 bits for channel                                                 
GPIO            |  0x007c  | General Purpose IOs                                                              
I2C_CSR         |  0x0c04  | I2C Config, Control, and Status                                                  
I2C_RD          |  0x0c0c  | I2C Read                                                                         
I2C_WR          |  0x0c08  | I2C Write                                                                        
ILA_CSR         |  0x1f00  | ILA Control and Status                                                           
ILA_DAT         |  0x1f08  | ILA Capture ram data                                                             
ILA_DAT_P       |  0x1f04  | ILA Capture ram Pointer                                                          
ILA_TRG_HO      |  0x1f18  | ILA Trigger Hold Off                                                             
ILA_TRG_LOC     |  0x1f0c  | ILA Trigger Location                                                             
ILA_TRG_MSK     |  0x1f14  | ILA Trigger data Mask                                                            
ILA_TRG_VAL     |  0x1f10  | ILA Trigger data Value                                                           
ITRG_CSR        |  0x1fd8  | Input triggers control hydrant                                                   
ITRG_CSR_P      |  0x1fdc  | Input trigger pointer                                                            
ITR_CTL         |  0x0144  | Interrupt Control Register                                                       
MEAS_ACCU       |  0x0634  | Accumulated samples hydrant (will be obsolete after VI100 Meas)                  
MEAS_ACCU_P     |  0x0638  | Accumulated samples pointer (will be obsolete after VI100 Meas)                  
MEAS_GATE       |  0x061c  | Meas Gate register for channel                                                   
MEAS_STAT       |  0x0618  | Status of measurements                                                           
MIR_CPUL        |  0x0148  | Memory Request Write Address (lower 32-bits)                                     
MIR_CPUU        |  0x014c  | Memory Request Write Address (upper 32-bits)                                     
MSMPL_REQ       |  0x0608  | Shadow of channel msmpl register                                                 
RAIL_MISC       |  0x0500  | Rail DAC read select and rail switch of channel                                  
RDAC_DATA       |  0x0504  | Rail DAC data of channel                                                         
RDSIZE          |  0x0910  | Read size per channel for DDRDAT hydrant reads.                                  
RLY             |  0x0704  | RELAY controls of channel                                                        
RLY_CSR         |  0x0700  | Busy and SPI self-test                                                           
RLY_I_SHARE     |  0x0708  | Current share relays Channels                                                    
RLY_I_SHARE_ERR |  0x070c  | RLY_I_SHARE error config registers                                               
RLY_LFC_DELAY   |  0x0714  | Value for pulse closing rly_force_cal_l[4..1]                                    
RLY_LFC_DLY     |  0x0710  | Set delayed closing of rly_force_cal_l                                           
RSC_CPI_FIFO    |  0x1d04  | FIFO interface for CPI RSC count data                                            
RSC_CSR         |  0x1d00  | RSC Config, Control, and Status                                                  
RSC_FRAMDAT     |  0x1d0c  | F-RAM Data                                                                       
RSC_FRAMDAT_P   |  0x1d08  | F-RAM Address                                                                    
RSC_I2C_CSR     |  0x1d70  | Segment RSC Module I2C Config, Control, and Status                               
RSC_I2C_RD      |  0x1d78  | Segment RSC Module I2C Read                                                      
RSC_I2C_WR      |  0x1d74  | Segment RSC Module I2C Write                                                     
RSRC_MSK        |  0x00f0  | Resource Mask hydrant                                                            
RSRC_MSK_P      |  0x00f4  | Resource Mask Hydrant pointer                                                    
SAMPLE_CNT      |  0x0818  | Sample Count (after averaging)                                                   
SBSLV_REV       |  0x1ffc  | Seg Bus Slave Revision number                                                    
SBUS_LFSR       |  0x00e8  | Segbus LFSR test register                                                        
SBUS_LFSRU      |  0x00ec  | Segbus LFSR upper test register                                                  
SEG0_CTL        |  0x0010  | Segment 0 control register                                                       
SEG0_STATL      |  0x0008  | Segment Status (lower 32-bits)                                                   
SEG0_STATU      |  0x000c  | Segment Status (upper 32-bits)                                                   
SEG_DIAG        |  0x0000  | Tag and Delay Accum value                                                        
SETTLE_CTL      |  0x0834  | Settle Capture and Windows                                                       
SPI_CSR         |  0x0080  | SPI Control, Config and Status                                                   
SPI_RD          |  0x008c  | SPI Read port. Performs 1, 2 or 3 byte shifts in as a result of the SPI_WR       
SPI_RD_DMA      |  0x0088  | SPI DMA Read port. Performs 32-bit shift and returns data. Can transfer 512 bytes
SPI_WR          |  0x0084  | SPI Wr port. Performs 0 ... 3 byte writes per access. Input data is shifted in   
STATUS          |  0x0200  | The Status of the whole system                                                   
STORAGE_LIMIT   |  0x1df8  | Storage Data Limitation                                                          
TAGDELAY        |  0x0004  | Diag 32bit debug register                                                        
TM_CMPH         |  0x0828  | Per-pin voltage high / current src compare for TMU                               
TM_CMPL         |  0x082c  | Per-pin voltage low / current snk compare for TMU                                
TS_CSR          |  0x0c00  | Temperatue Sensor CSR                                                            
VI_ADC_DATA     |  0x063c  | Raw readings from MV/MI ADC                                                      
XADC_CSR        |  0x0b00  | XADC Configuration and Status                                                    
XADC_READ       |  0x0b04  | Hydrant to read latest temperature and voltage from XADC                         
XADC_READ_P     |  0x0b08  | Pointer for read hydrant                                                         
'''

def reghelp(params):
    nohup ("firefox file:///opt/ltx/releases/$TARGET_NAME/inhouse/XDB/html/PHX/PHX_HCVI/index.htm")

registry['commands']['regs'] = reghelp, 'HTML register help'
