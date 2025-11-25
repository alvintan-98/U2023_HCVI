#!/usr/bin/python3
# Wed Apr 10 16:04:09 2024
# This file is generated from ./tools/mkhelp.py - run the following command to update this file:
# "python ./tools/mkhelp.py > reghelp.py"
# ** DO NOT MODIFY THIS FILE **
from ..generic.registry import registry
from  ..generic.utils import nohup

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

        This register resides in the BI FPGA. Range of timer is 4 us  -  335.548 ms.
        Due to the AWG data and DAC load signal are sent to the channel CPLD, the min. transition time is around 1.72us x 2.
        For safety, set a minimum interval be 4 us.

        ------+--------+---------------------------------------------
          Bit | Name   | Description                                 
        ------+--------+---------------------------------------------
           24 | VAL_WE |                                             
        ------+--------+---------------------------------------------
        23:00 | VAL    | Value in 20 ns increments                   
              |        | 0: Timer period = 4 us  (250 kHz)           
              |        | 0x1-0xFFFFFF: Timer period = 4 us + VAL*LSB 
              |        | Note: 0xFFFFFF =  335.548 us (2.98 Hz)      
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

        This register resides in the BI FPGA.

        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                               
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
           31 | LIKE_PWRUP_RST | Write to this bit generates a pulse to reset the whole boards (in reset.v) and set register RLY.LFC and RLY.LLS to 1, close these relays. 
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
           29 | IE_WE          |                                                                                                                                           
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
           28 | IE             | Ignore Errors                                                                                                                             
              |                | 0 - load board present error, cable error and PS fan error reset all relays controlled by the FPGA.                                       
              |                | 1 - load board present error, cable error and PS fan error don't affect relays controlled by the FPGA.                                    
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
        23:16 | CPLD_IF_BUSY   | Read - Channel FPGA-CPLD Interface busy bit                                                                                               
              |                | Bit 23 - channel 8.                                                                                                                       
              |                | Bit 22 - channel 7.                                                                                                                       
              |                | Bit 21 - channel 6.                                                                                                                       
              |                | Bit 20 - channel 5.                                                                                                                       
              |                | Bit 19 - channel 4.                                                                                                                       
              |                | Bit 18 - channel 3.                                                                                                                       
              |                | Bit 17 - channel 2.                                                                                                                       
              |                | Bit 16 - channel 1                                                                                                                        
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
        15:08 | CH_TO          | Write 1 to clear corresponding channel TimeOut bit.                                                                                       
              |                | Read - 1 indicate the FPGA did NOT get read data back after sending the channel register read command.                                    
              |                | Bit 15 - channel 8.                                                                                                                       
              |                | Bit 14 - channel 7.                                                                                                                       
              |                | Bit 13 - channel 6.                                                                                                                       
              |                | Bit 12 - channel 5.                                                                                                                       
              |                | Bit 11 - channel 4.                                                                                                                       
              |                | Bit 10 - channel 3.                                                                                                                       
              |                | Bit 9 - channel 2.                                                                                                                        
              |                | Bit 8 - channel 1.                                                                                                                        
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
           07 | LB_PRESENT_ERR | This error will reset all relays controlled by the FPGA.                                                                                  
              |                | Write 1 to clear error                                                                                                                    
              |                | Read  -  load board present error                                                                                                         
              |                | 1  -  lost load board present signal for more than specify time (ex. 5ms)                                                                 
              |                | 0  -  no error                                                                                                                            
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
           06 | LB_PRESENT     | 1  -  on, 0  -  off                                                                                                                       
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
           05 | CABLE_ERR      | This error will reset all relays controlled by the FPGA.                                                                                  
              |                | Write 1 to clear cable_err                                                                                                                
              |                | Read - cable_err.                                                                                                                         
              |                | 1  -  cable was absent for more than specify time (ex. 5ms)                                                                               
              |                | 0  -  no cable error                                                                                                                      
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
           04 | CABLE_CHECK    | Cable check bit.  1  -  cable present, 0  -  cable not present                                                                            
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
           03 | PS_FAN_ERR     | This error will reset all relays controlled by the FPGA.                                                                                  
              |                | Write 1 to clear ps_fan_err                                                                                                               
              |                | Read - ps_fan_err                                                                                                                         
              |                | 1  -  lost fan power for more than specify time (ex. 5ms)                                                                                 
              |                | 0  -  no error                                                                                                                            
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
           02 | PS_FAN_CHECK   | Fan power supply check bit                                                                                                                
              |                | 1  -  fan power supply present                                                                                                            
              |                | 0  -  fan has no power                                                                                                                    
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
           01 | TO             | (No Used)                                                                                                                                 
              |                | Write 1 to clear SegBus TO (TimeOut)                                                                                                      
              |                | Read - sbb time out. Set to 1 when the sbb_if was terminated by deasserted scb_av.                                                        
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------
           00 | SW_RST         | 1- generate a pulse to reset non-floating primary FPGA and all channel CPLDs. (module reset.v generates the pulse signal)                 
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------- 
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

    0x0268:    CHAN_RW_STAT - Measurement count register (per-channel).

        This register resides in the BI FPGA.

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

    0x0318:    CH_CDAC - Clamp DAC Channel

        This register resides in the channel CPLD.
        When writing, if R1=1 and R0=1, the valid write data is C_DATA[1:0].
        When reading, if CH_CSR2.R1_R0 = 3, the valid read data is C_DATA[5:0]. Its combination is {1'b0, SPD, PWR, 1'b0, C_DATA[1:0]}.

        ------+--------+------------------------------------------------------------------------
          Bit | Name   | Description                                                            
        ------+--------+------------------------------------------------------------------------
           15 | R1     | See R0                                                                 
        ------+--------+------------------------------------------------------------------------
           14 | SPD    | 1- fast mode, 0  -  slow mode                                          
        ------+--------+------------------------------------------------------------------------
           13 | PWR    | 1  -  power down, 0  -  normal operation                               
        ------+--------+------------------------------------------------------------------------
           12 | R0     | DAC A  -  Positive Clamp; DAC B  -  Negative Clamp                     
              |        | R1, R0 == 0x, write data to DAC B and BUFFER                           
              |        | R1, R0 == 01, invalid (Ignored this setting)                           
              |        | R1, R0 == 10, write data to DAC A and update DAC B with BUFFER content 
              |        | R1, R0 == 11, write data to control register                           
        ------+--------+------------------------------------------------------------------------
        11:00 | C_DATA | Clamp DAC Data.                                                        
              |        | The read data source depends on the CH_CSR2.R1_R0.                     
        ------+--------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH_CSR']='''

    0x020C:    CH_CSR - Channel Reset Register

        This register resides in the BI FPGA.

        ------+----------+---------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                     
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------
           03 | LOAD_DAC | 1 - write to channel load_dac bit to execute the DAC value setting, and auto-clear to 0.                                        
              |          | If readback data is 1, it means all channels' DAC are busy and waits for the busy de-asserted. This read is the global process. 
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------
           01 | FIFO_RST | Reset signal for FIFO of each channel.                                                                                          
              |          | 1 - reset FIFO and FIFO_SMPL_CNT.FIFO_CNT.                                                                                      
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------
           00 | RST      | Reset signal for CPLD of each channel.                                                                                          
              |          | 1 - generate a pulse to reset channel CPLD                                                                                      
        ------+----------+--------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_CSR1']='''

    0x0304:    CH_CSR1 - First Control and status register

        This register resides in the channel CPLD.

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
              |           | c. acquired sample counter in BI_FPGA, FIFO_SMPL_CNT.SMPL_CNT.                                                                                       
              |           | Read                                                                                                                                                 
              |           | 1  -  acquired sample count less than required sample                                                                                                
              |           | 0  -  acquired sample count greater or equal to require sample                                                                                       
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
        13:12 | MEAS_ERR  | Write                                                                                                                                                
              |           | 1  -  Pulse clear measure errors                                                                                                                     
              |           | Read                                                                                                                                                 
              |           | Bit 13  -  1  -  didn't detect negative edge of busy                                                                                                 
              |           | Bit 12  -  1  -  sync conversion pulses are too close to each other and there is not enough time for sampling. Some pulses are ignored. Mode 3 only. 
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | CLT_WE    |                                                                                                                                                      
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | CLT       | Current limit test.                                                                                                                                  
              |           | Write 1 to enter debug mode  -  current MUX 8th input select.                                                                                        
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | GATE_ST   | Gate status determined by CPLD                                                                                                                       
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
           00 | CH_RST    | Reset channel CPLD                                                                                                                                   
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH_CSR2']='''

    0x0308:    CH_CSR2 - Second Control and status register

        This register resides in the channel CPLD.
        P.S. The content of bit[31:16] are copied from the CH_CSR2 in QFVI.

        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                               
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
           15 | DM_WE         |                                                                                                                           
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
           14 | DM            | User mod  or debug mode                                                                                                   
              |               | 0  -  user mode, FPGA controls duty cycle and on time                                                                     
              |               | 1  -  debugging mode, no control                                                                                          
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
           13 | PULSE_MODE_WE |                                                                                                                           
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
           12 | PULSE_MODE    | Duty table Region (3,4) (2,4) and (2,5) mode control                                                                      
              |               | 0  -  continuous mode                                                                                                     
              |               | 1  -  pulse mode                                                                                                          
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
           11 | DRIVE_L_WE    |                                                                                                                           
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
           10 | DRIVE_L       | Whether to drive LOW to i0_monitor_ch to i4_monitor_ch and v1_monitor_ch to v4_monitor_ch                                 
              |               | 0  -  CPLD is allowed to drive them strong 0 under certain conditions. The details are ,                                  
              |               | Drive all monitor signals LOW if automatic mode, or software requires gate off, or current range is below 500mA.          
              |               | In addition                                                                                                               
              |               | Drive i0_monitor low when current range is 5A                                                                             
              |               | Drive i1-4 monitor low when current range is 500mA                                                                        
              |               | 1  -  CPLD is not allowed to drive them, in another word, they are all driven by the outputs of comparators on the board. 
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
           09 | OM_WE         |                                                                                                                           
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
           08 | OM            | One special Measure, but not increment sample count or write to FIFO.                                                     
              |               | Write  -  set this bit to 1 when start a special measurement.                                                             
              |               | Cleared by FPGA.                                                                                                          
              |               | Wait for at least 3uS after write 1 before read this bit                                                                  
              |               | Read                                                                                                                      
              |               | 1  -  measure data is not between 7000 and 9000, it means measure data isn't close to 0V.                                 
              |               | 0  -  measure data is between 7000 and 9000, it means measure data is close to 0V.                                        
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
           06 | R1_R0_WE      |                                                                                                                           
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
        05:04 | R1_R0         | Clamp DAC read Register select                                                                                            
              |               | R1, R0 == 00, select register N Clamp DAC to read                                                                         
              |               | R1, R0 == 01, select register BUFFER to read                                                                              
              |               | R1, R0 == 10, select register P Clamp DAC to read                                                                         
              |               | R1, R0 == 11, select control register to read                                                                             
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
           03 | MOD_IN_RLY_WE |                                                                                                                           
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
           02 | MOD_IN_RLY    | 1 and wd_gate_on  -  close mod_in relay                                                                                   
              |               | Otherwise               - open mod_in relay                                                                               
              |               | This bit has a shadow bit in the FPGA register and the shadow bit controls a relay.                                       
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
           01 | HS_RLY_WE     |                                                                                                                           
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------
           00 | HS_RLY        | 0  -  open local high sense relay, 1  -  close local high sense relay                                                     
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_FDAC']='''

    0x0310:    CH_FDAC - Force DAC for channel

        This register resides in the channel CPLD.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        15:00 | F_DATA | Force Data   
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['CH_FMODE']='''

    0x030C:    CH_FMODE - Force mode controls for channel

        This register resides in the channel CPLD.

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
              |            | others  -  invalid                                                             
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

    0x032C:    CH_GATE_OFF - Gate off register in channel

        This register resides in the channel CPLD.

        ------+------------------+---------------------------------------------------------------------------------
          Bit | Name             | Description                                                                     
        ------+------------------+---------------------------------------------------------------------------------
           15 | G_OFF_MODE_WE    |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        14:13 | G_OFF_MODE       | M1  -  Gate off Mode                                                            
              |                  | 0  -  low Z gate off, equivalent to FV 0                                        
              |                  | 1  -  high Z gate off, equivalent to FI 0                                       
              |                  | M0  -  Gate Hi V Rng (not used at all)                                          
        ------+------------------+---------------------------------------------------------------------------------
           11 | G_OFF_IR_WE      |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        10:08 | G_OFF_IR         | Gate off IR (Not used any more)                                                 
              |                  | 000  -  5uA                                                                     
              |                  | 001  -  50uA                                                                    
              |                  | 010  -  500uA                                                                   
              |                  | 011  -  5mA                                                                     
              |                  | 100  -  50mA                                                                    
              |                  | 101  -  500mA                                                                   
              |                  | 110  -  10A                                                                     
              |                  | others  -  invalid                                                              
        ------+------------------+---------------------------------------------------------------------------------
           06 | MEAS_TYPE_SEL_WE |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        05:04 | MEAS_TYPE_SEL    | 00: measure voltage                                                             
              |                  | 01: measure current                                                             
              |                  | 10: measure rail voltage                                                        
              |                  | 11: invalid                                                                     
        ------+------------------+---------------------------------------------------------------------------------
           03 | SP_WE            |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
           02 | SP               | Unused bit                                                                      
        ------+------------------+---------------------------------------------------------------------------------
           01 | IS_WE            |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
           00 | IS               | Enable I-Slaving this channel to a master channel.  Not applicable to channel 1 
        ------+------------------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_GDAC']='''

    0x0314:    CH_GDAC - Gate off DAC for channel

        This register resides in the channel CPLD.

        ------+--------+-------------------
          Bit | Name   | Description       
        ------+--------+-------------------
        15:00 | G_DATA | Gate off DAC Data 
        ------+--------+------------------- 
'''

#################################################################################
registry['help']['reg']['CH_MDLY']='''

    0x0324:    CH_MDLY - Delay between two samplings for channel

        This register resides in the channel CPLD.
        The ADC conversion has the default delay time, 3.3us (110=3.3us/33MHz). The CH_MDLY.INTERVAL stands for the extra delay between 2 samples. Thus, the real conversion time is 3.3us + (INTERVAL*33MHz).
        Register Content = (desired delay time between two samples / (1/33MHz) )  -  110

        ------+----------+----------------------------------------------
          Bit | Name     | Description                                  
        ------+----------+----------------------------------------------
        14:00 | INTERVAL | Number of clock cycles between two samplings 
        ------+----------+---------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_MISC']='''

    0x0338:    CH_MISC - Refer to CH_MONITOR.INDEX, when equals to 0x00, gate on off counter register

        This register resides in the channel CPLD.

        ------+-------+------------------------------------------------------------------------
          Bit | Name  | Description                                                            
        ------+-------+------------------------------------------------------------------------
        15:00 | DATA  | When register CH_MONITOR.INDEX =                                       
              |       | 000  -  gate_on_off_cnt, read only                                     
              |       | 001  -  clamp DAC value 0.75A (Default = 0x267, expected value=0x268)  
              |       | 010  -  current DAC value 1.5A (Default = 0x7FF, expected value=0x4CD) 
        ------+-------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH_MMODE']='''

    0x031C:    CH_MMODE - Measure mode controls for channel

        This register resides in the channel CPLD.

        ------+---------------+---------------------------------------
          Bit | Name          | Description                           
        ------+---------------+---------------------------------------
           10 | MEAS_MODE_WE  |                                       
        ------+---------------+---------------------------------------
        09:08 | MEAS_MODE     | Measurement mode for channel          
              |               | 0x  -  CPU trigger, measure mode 1.   
              |               | 10  -  Start trigger, measure mode 2. 
              |               | 11  -  Step trigger, measure mode 3.  
        ------+---------------+---------------------------------------
           07 | MEAS_GAIN_WE  |                                       
        ------+---------------+---------------------------------------
        06:04 | MEAS_GAIN     | 000  -  60V range                     
              |               | 001  -  25V range                     
              |               | 010  -  10V range                     
              |               | 011  -  5V range                      
              |               | 100  -  NC                            
              |               | 101  -  NC                            
              |               | 110  -  1V range                      
              |               | 111  -  2.5V range                    
        ------+---------------+---------------------------------------
           03 | MEAS_RAIL_WE  |                                       
        ------+---------------+---------------------------------------
           02 | MEAS_RAIL     | 0 -measure negative rail,             
              |               | 1- measure positive rail              
        ------+---------------+---------------------------------------
           01 | FILTER_DIR_WE |                                       
        ------+---------------+---------------------------------------
           00 | FILTER_DIR    | 0  -  filter in, 1  -  filter out     
        ------+---------------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_MONITOR']='''

    0x0334:    CH_MONITOR - Current and voltage monitor for channel and debugging register index

        This register resides in the channel CPLD.

        ------+----------------+-----------------------------------------------------------------
          Bit | Name           | Description                                                     
        ------+----------------+-----------------------------------------------------------------
           15 | INDEX_WE       |                                                                 
        ------+----------------+-----------------------------------------------------------------
        14:12 | INDEX          | Register index for register CH_MISC,                            
              |                | 000  -  gate on-off counter                                     
              |                | 001  -  clamp DAC value 0.75A                                   
              |                | 010  -  current DAC value 1.5A                                  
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

    0x0320:    CH_MSMPL - Number of samples to be acquired in channel

        This register resides in the channel CPLD.
        Register content = desired sample number. Maximum 8192.

        ------+-------+------------------------------------------------------
          Bit | Name  | Description                                          
        ------+-------+------------------------------------------------------
        14:00 | VAL   | How many samples to be acquired for each measurement 
        ------+-------+------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH_MSMPL_CNT']='''

    0x0328:    CH_MSMPL_CNT - Number of samples acquired in channel

        This register resides in the channel CPLD.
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

        This register resides in the channel CPLD.

        ------+-------+-----------------------
          Bit | Name  | Description           
        ------+-------+-----------------------
        15:00 | REV   | Channel CPLD Revision 
        ------+-------+----------------------- 
'''

#################################################################################
registry['help']['reg']['CH_TDAC_DATA']='''

    0x0340:    CH_TDAC_DATA - Threshold DAC data register CH

        This register resides in the channel CPLD.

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

        This register resides in the channel CPLD.

        ------+------------+--------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                
        ------+------------+--------------------------------------------------------------------------------------------
           14 | CLR        | DAC CLR_N input. Write 1 to clear the DAC. See the datasheet for timing.                   
        ------+------------+--------------------------------------------------------------------------------------------
           13 | LDAC       | DAC LDAC_N input. Write 1 to modify the DAC output(s).                                     
        ------+------------+--------------------------------------------------------------------------------------------
           12 | DAC_REG_WE |                                                                                            
        ------+------------+--------------------------------------------------------------------------------------------
        11:10 | DAC_REG    | AD5752 DAC register select (see datasheet reg1andreg0 bits)                                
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
registry['help']['reg']['DBG_ANY_REG']='''

    0x0274:    DBG_ANY_REG - Spare read only register

        This register resides in the BI FPGA.

        ------+-------+-------------------------------------
          Bit | Name  | Description                         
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
registry['help']['reg']['DBG_CH_FIFO']='''

    0x0330:    DBG_CH_FIFO - Channel FIFO for channel

        This register resides in the channel CPLD.

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        15:00 | DATA  | Self test data written by TC          
              |       | "DEBUG ONLY  -  NOT FOR SOFTWARE USE" 
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CH_TEST_REG']='''

    0x033C:    DBG_CH_TEST_REG - Test register

        This register resides in the channel CPLD.

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        15:00 | DATA  | Data in test register                 
              |       | "DEBUG ONLY  -  NOT FOR SOFTWARE USE" 
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_INFO_CHK']='''

    0x02F0:    DBG_INFO_CHK - Reading any information for debugging

        This register resides in the BI FPGA. It is used to read any information for debugging.
        "DEBUG ONLY - NOT FOR SOFTWARE USE"

        ------+------------+------------------------------------------------------------------------
          Bit | Name       | Description                                                            
        ------+------------+------------------------------------------------------------------------
           31 | SRC_SEL_WE |                                                                        
        ------+------------+------------------------------------------------------------------------
        30:24 | SRC_SEL    | For selecting which information be read.                               
        ------+------------+------------------------------------------------------------------------
        23:00 | INFO       | SRC_SEL= 0, the current number of the received local reset from CPInx. 
              |            | SRC_SEL= 1, TBD                                                        
        ------+------------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_TEST_REG']='''

    0x0270:    DBG_TEST_REG - Test register for non-floating FPGA

        This register resides in the BI FPGA.

        ------+-------+-------------------------------------
          Bit | Name  | Description                         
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
registry['help']['reg']['DEBUG_RD_FRAME']='''

    0x027C:    DEBUG_RD_FRAME - last read frame of channel

        This register resides in the BI FPGA.

        ------+--------+--------------------------------------------
          Bit | Name   | Description                                
        ------+--------+--------------------------------------------
        31:16 | H_DATA | 0x015y, channel register read back data y; 
              |        | 0x01Ay, measurement data y. (Not used)     
        ------+--------+--------------------------------------------
        15:00 | L_DATA | Read data or measurement data              
        ------+--------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DEBUG_WR_FRAME']='''

    0x0278:    DEBUG_WR_FRAME - last write frame of channel

        These registers, DEBUG_WR_FRAME/DEBUG_RD_FRAME, reside in the BI FPGA (Original Name: DEBUG_REG_0/1/2/3).
        The following are frame formats for transactions between FPGA-CPLD. The frame content can be accessed like described in Note 1 and 2. Not all transactions generate write then read transaction between FPGA and the CPLD. Read access to the number of measure samples reads back the shadow register inside of the FPGA but not the CPLD (auto generated read transaction from CPLD is missing in this case).
        Note 1. frame from FPGA to channel CPLD, x is address, y is data:
        Read request to channel register
        0x14x5_5555;
        0x15x5_5555; when accessing particular registers (CH_TDAC_DATA/ CH_THR_CTRL).
        Write request to channel register
        0x1Axy_yyyA;
        0x1Bxy_yyyA; when accessing particular registers (CH_TDAC_DATA/ CH_THR_CTRL).
        Note 2. frame from Channel CPLD to FPGA, y is data:
        Channel register read data
        0x015y_yyy5;
        Measurement data (Not used)
        0x01Ay_yyyA;
        Note 3.
        DEBUG_WR_FRAME: BI FPGA to Channel CPLD, refer to Figure 14.
        Read request
        higher data: `h14x5 or `h15x5
        lower data: `h5555
        Write request
        higher data: `h1AxA or `h1BxA
        lower data: `hyyyy
        DEBUG_RD_FRAME: Channel CPLD to BI FPGA, refer to Figure 15.
        Channel register data
        higher data: `h0155
        lower data: `hyyyy
        Measurement data (Not used)
        higher data: `h01AA
        lower data: `hyyyy

        ------+--------+-------------------------------------------------------
          Bit | Name   | Description                                           
        ------+--------+-------------------------------------------------------
        31:16 | H_DATA | 0x14x5 or 0x15x5 - Read channel register x ;          
              |        | 0x1Axy or 0x1Bxy - write data y to channel register x 
        ------+--------+-------------------------------------------------------
        15:00 | L_DATA | 5555  -  read channel register x;                     
              |        | yyy5 - write data y to channel register x             
        ------+--------+------------------------------------------------------- 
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

    0x0048:    DSQ_MEM - Data sequencer instruction memory is 1Meg deep (minimum)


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


        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                  
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | ALGN_EN | Alignment enable - write a o - e to force the slave event rx alignment based on event(1) that should be sent after this enable is set. Reads 1 until event (1 ) is detected. 
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | FRC_WE  | WE [29:23]                                                                                                                                                                   
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | FRC     | Force data on to the 6 ddr data bits to CPIn                                                                                                                                 
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        28:23 | XDAT    | If FRC then read/write 6 bits of ddr data to slave                                                                                                                           
              |         | If !FRC then read of 6 bits of ddr data from slave                                                                                                                           
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        21:20 | FAIL    | Readback of the last Fail events received from the CPIn, fast rate only                                                                                                      
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        19:16 | OPC     | Read back of the last Opcode event received from the CPIn, fast rate only                                                                                                    
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:08 | OPR     | Read back of the last Opcode event operand received from the CPIn, fast rate only                                                                                            
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | EV      | Read back of the user events received from CPIn                                                                                                                              
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['EVRGEN']='''

    0x00E0:    EVRGEN - Remote Event Generator

        Writing to this register will send an event out of the instrument to the CPIn.

        ------+---------+--------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                
        ------+---------+--------------------------------------------------------------------------------------------------------------------------------------------
           24 | FLDBG   | Fail path debug, generate a single cycle fail                                                                                              
        ------+---------+--------------------------------------------------------------------------------------------------------------------------------------------
           23 | DONE_WE |                                                                                                                                            
        ------+---------+--------------------------------------------------------------------------------------------------------------------------------------------
        21:20 | DONE    | Generate a DONE event to the event switch with this field as the selection to the EVDSQO                                                   
        ------+---------+--------------------------------------------------------------------------------------------------------------------------------------------
           16 | EV_WE   | WE [15:0]                                                                                                                                  
        ------+---------+--------------------------------------------------------------------------------------------------------------------------------------------
        15:08 | LEV     | 1: event signal is a static level, note that events are high true and or'ed across segments in the same CPIn device.                       
              |         | 0: pulse, for one cycle of the transport clock (nominally 30ns)                                                                            
        ------+---------+--------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | EV      | For each bit N in the field 0-7                                                                                                            
              |         | 1: generates an event to the event switch on segment user event line [N]. This segment event is mapped to slot link event number by EVMAPO 
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EVTRG_DLY']='''

    0x00DC:    EVTRG_DLY - Event Alignment Delay

        This sets additional delay for the 8 user events. This register is used by instrument setup software to normalize an instrument's event source
        path.

        ------+----------+---------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                 
        ------+----------+---------------------------------------------------------------------------------------------
           07 | ENEVA_WE |                                                                                             
        ------+----------+---------------------------------------------------------------------------------------------
           06 | ENEVA    | Enable the source event delay feature.                                                      
              |          | 0: no delay, backward compatible delay values.                                              
              |          | 1: Enable Event Alignment mode, enables SCDLY in source event path, also blances the 8 user 
              |          | event path by adding delay for rate 0 mode operation                                        
        ------+----------+---------------------------------------------------------------------------------------------
           05 | SCDLY_WE |                                                                                             
        ------+----------+---------------------------------------------------------------------------------------------
        04:00 | SCDLY    | A programmable coarse delay for events generated in the segment. LSB is 30ns.               
        ------+----------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FIFO_RD_DATA']='''

    0x0248:    FIFO_RD_DATA - The Rd-Data of Channel FIFO

        This register resides in the BI FPGA. Reading measurement samples from channel FIFO. The content of channel FIFO come from the channel CPLD.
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

    0x0244:    FIFO_SMPL_CNT - Count of samples written into fifo of channel

        This register resides in the BI FPGA.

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

    0x0250:    FIFO_STAT - Status of FIFOs channels

        This register resides in the BI FPGA.  Check resources ##0-7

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

    0x0264:    FIFO_WR_DATA - Last write data for channel FIFO

        This register resides in the BI FPGA.
        The latest written data to the channel FIFO, which comes from the channel CPLD via the serial interface.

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

    0x0210:    GATE_ON - Channel gate on Register

        This register resides in the BI FPGA.
        When BRD_CSR.IE = 0, the actual GATE signals (send to the channel CPLD) would also be reset when load board present error, cable error and PS fan error asserted.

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

    0x025C:    GATE_TIME - gate on time 23 bits for channel

        This register resides in the BI FPGA.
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
           29 | RSC_BUSY   | Indicates that the I2C interface is currently being operated by the Relay Switch Count           
              |            | module to update any changed relay switch count values in the ID EEPROM. This bit is asserted    
              |            | high when the Relay Switch Count module starts operating the ID EEPROM I2C interface and is      
              |            | deasserted low when all ID EEPROM update operations are complete.                                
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
registry['help']['reg']['MEAS_ACCU']='''

    0x0280:    MEAS_ACCU - Accumulated samples hydrant

        This register resides in the BI FPGA.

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

    0x0284:    MEAS_ACCU_P - Accumulated samples pointer

        This register resides in the BI FPGA.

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

    0x0258:    MEAS_GATE - Meas Gate register for channel

        This register resides in the BI FPGA.
        The register select the trigger source which includes CPU trigger or EventBus triggers. The bitfield MEAS_MODE is the shadow of the register CH_MMODE.MEAS_MODE (in CPLD).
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

    0x0254:    MEAS_STAT - Status of measurements

        This register resides in the BI FPGA. Check##resources=0,4

        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                    
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | RX_TRG_ST | 1  -  has enabled RX measure trigger, writing to channel sample count register clears it. This state is related to the register MSMPL_REQ.TRG and register CH_MMODE.MEAS_MODE. 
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

    0x0240:    MSMPL_REQ - Shadow of channel msmpl register

        This register resides in the BI FPGA.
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

    0x0224:    RAIL_MISC - Rail DAC read select and rail switch of channel

        This register resides in the BI FPGA (original name: RAIL_MISC). This register manages the channel Rail DAC in pairs, that is CH1  and amp; 5 are a pair, CH2  and amp; 6 are a pair, etc.
        We can make 8 instances of it; one for each resource (channel). But a write to resource 4 (channel 5) would also update the register for resource 0 (channel 1); a write to resource 5 (channel 6) would also update the register for resource 1 (channel 2), etc.

        ------+--------------+-------------------------------------------------
          Bit | Name         | Description                                     
        ------+--------------+-------------------------------------------------
           15 | RP           | 1 - Rail DAC ramping in process.                
              |              | 0 - idle                                        
        ------+--------------+-------------------------------------------------
           05 | RAIL_SW_A_WE |                                                 
        ------+--------------+-------------------------------------------------
        04:03 | RAIL_SW_A    | (to external component)                         
              |              | 00 - split (+/ -  36)                           
              |              | 01 - Pos (+72/ - 10)                            
              |              | 10 - Neg (-72/+10)                              
              |              | 11 - All switches off                           
        ------+--------------+-------------------------------------------------
           02 | R1_R0_WE     |                                                 
        ------+--------------+-------------------------------------------------
        01:00 | R1_R0        | Read Rail-DAC source selection                  
              |              | R1, R0 = 00, select register N Rail DAC to read 
              |              | R1, R0 = 01, select register BUFFER to read     
              |              | R1, R0 = 10, select register P Rail DAC to read 
              |              | R1, R0 = 11, select control register to read    
        ------+--------------+------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RDAC_DATA']='''

    0x0228:    RDAC_DATA - Rail DAC data of channel

        This register resides in the BI FPGA. When reading DATA, the source are the N Rail DAC, P Rail DAC or Buffer, is dependent on the content of register RAIL_MISC.R1_R0. The content of this register is sent to the external RDAC chip.
        We can make 8 instances of it; one for each resource (channel). But a write to resource 4 (channel 5) would also update the register for resource 0 (channel 1); a write to resource 5 (channel 6) would also update the register for resource 1 (channel 2), etc.

        ------+-------+---------------------------------------------------------------------------------
          Bit | Name  | Description                                                                     
        ------+-------+---------------------------------------------------------------------------------
           15 | R1    | See R0                                                                          
        ------+-------+---------------------------------------------------------------------------------
           14 | SPD   | 1 - fast mode, 0 - slow mode. One of the CBITS.                                 
        ------+-------+---------------------------------------------------------------------------------
           13 | PWR   | 1 - power down, 0 - normal operation. One of the CBITS.                         
        ------+-------+---------------------------------------------------------------------------------
           12 | R0    | Set Rail-DAC source selection                                                   
              |       | R1, R0 = 00, invalid                                                            
              |       | R1, R0 = 01, write data to BUFFER                                               
              |       | R1, R0 = 10, write data to P Rail DAC and update N Rail DAC with BUFFER content 
              |       | R1, R0 = 11, write data to control register                                     
        ------+-------+---------------------------------------------------------------------------------
        11:00 | DATA  | For DACs or Buffer, bit 11-0 is data                                            
              |       | For Control Register, bit 1-0 is                                                
              |       | 00  -  external reference                                                       
              |       | 01  -  1.024V                                                                   
              |       | 10  -  2.048V (default)                                                         
              |       | 11  -  external reference                                                       
        ------+-------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RLY']='''

    0x0234:    RLY - RELAY controls of channel

        This register resides in the BI FPGA.
        We also make 8 instances of `LFC', `GC' and `FL1'; one for each resource (channel). But a write to resource 4 (channel 5) would also update the register for resource 0 (channel 1); a write to resource 5 (channel 6) would also update the register for resource 1 (channel 2), etc.
        When BRD_CSR.IE = 0, these RELAY signal (exclude the LFC) would also be reset when load board present error, cable error and PS fan error asserted.

        ------+---------+-----------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                             
        ------+---------+-----------------------------------------------------------------------------------------
           15 | HFC_WE  |                                                                                         
        ------+---------+-----------------------------------------------------------------------------------------
           14 | HFC     | 0 - open RLY_FORCE_CAL_H for channel,                                                   
              |         | 1 - close RLY_FORCE_CAL_H for channel                                                   
        ------+---------+-----------------------------------------------------------------------------------------
           13 | LFC_WE  |                                                                                         
        ------+---------+-----------------------------------------------------------------------------------------
           12 | LFC     | (## it has only 4-bit in QFVIx)                                                         
              |         | 0 - open RLY_FORCE_CAL_L for channel,                                                   
              |         | 1 - close RLY_FORCE_CAL_L for channel, setting delayed close from register RLY_LFC_DLY. 
              |         | Note: It needs 2 clock cycle reaction time to change this signal.                       
        ------+---------+-----------------------------------------------------------------------------------------
           11 | GC_WE   |                                                                                         
        ------+---------+-----------------------------------------------------------------------------------------
           10 | GC      | (## it has only 4-bit in QFVIx)                                                         
              |         | 0 - open GND_COMM_CH relay for channel,                                                 
              |         | 1 - close GND_COMM_CH relay for channel                                                 
        ------+---------+-----------------------------------------------------------------------------------------
           09 | LLS_WE  |                                                                                         
        ------+---------+-----------------------------------------------------------------------------------------
           08 | LLS     | 0 - open RLY_LOCAL_LS_CH for channel,                                                   
              |         | 1 - close RLY_LOCAL_LS_CH for channel                                                   
        ------+---------+-----------------------------------------------------------------------------------------
           07 | RHS1_WE |                                                                                         
        ------+---------+-----------------------------------------------------------------------------------------
           06 | RHS1    | 0 - open RLY_HS_CH (remote high sense) for channel,                                     
              |         | 1 - close RLY_HS_CH (remote high sense) for channel                                     
        ------+---------+-----------------------------------------------------------------------------------------
           05 | RLS1_WE |                                                                                         
        ------+---------+-----------------------------------------------------------------------------------------
           04 | RLS1    | 0 - open RLY_LS_CH (remote low sense) for channel,                                      
              |         | 1 - close RLY_LS_CH (remote low sense) for channel                                      
        ------+---------+-----------------------------------------------------------------------------------------
           03 | FH1_WE  |                                                                                         
        ------+---------+-----------------------------------------------------------------------------------------
           02 | FH1     | 0 - open RLY_FORCE_H for channel,                                                       
              |         | 1 - close RLY_FORCE_H for channel                                                       
        ------+---------+-----------------------------------------------------------------------------------------
           01 | FL1_WE  |                                                                                         
        ------+---------+-----------------------------------------------------------------------------------------
           00 | FL1     | (## it has only 4-bit in QFVIx)                                                         
              |         | 0 - open RLY_FORCE_L for channel,                                                       
              |         | 1 - close RLY_FORCE_L for channel                                                       
        ------+---------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RLY_I_SHARE']='''

    0x0238:    RLY_I_SHARE - Current share relays Channels

        This register resides in the BI FPGA.
        When BRD_CSR.IE = 0, these signals would also be reset when load board present error, cable error and PS fan error asserted.

        ------+------------+----------------------------------------------------------------
          Bit | Name       | Description                                                    
        ------+------------+----------------------------------------------------------------
           27 | CH2MSTR_WE | WE [26:24]                                                     
        ------+------------+----------------------------------------------------------------
        26:24 | CH2MSTR    | Channel 2 I-Master channel select bits                         
              |            | 3'b000 :  No Master                                            
              |            | 3'b001 : Master channel 1  -- Relay control of I_share_ch1_ch2 
              |            | 3'b010 : Reserved                                              
              |            | 3'b011 : Reserved                                              
              |            | 3'b100 : Reserved                                              
              |            | 3'b101 : Reserved                                              
              |            | 3'b110 : Reserved                                              
              |            | 3'b111 : Reserved                                              
        ------+------------+----------------------------------------------------------------
           23 | CH3MSTR_WE |                                                                
        ------+------------+----------------------------------------------------------------
        22:20 | CH3MSTR    | Channel 3 I-Master channel select bits                         
              |            | 3'b000 : No Master                                             
              |            | 3'b001 : Master channel 1  -- Relay control of I_share_ch1_ch3 
              |            | 3'b010 : Reserved                                              
              |            | 3'b011 : Reserved                                              
              |            | 3'b100 : Reserved                                              
              |            | 3'b101 : Reserved                                              
              |            | 3'b110 : Reserved                                              
              |            | 3'b111 : Reserved                                              
        ------+------------+----------------------------------------------------------------
           19 | CH4MSTR_WE |                                                                
        ------+------------+----------------------------------------------------------------
        18:16 | CH4MSTR    | Channel 4 I-Master channel select bits                         
              |            | 3'b000 : No Master                                             
              |            | 3'b001 : Master channel 1 -- Relay control of I_share_ch1_ch4  
              |            | 3'b010 : Reserved                                              
              |            | 3'b011 : Master channel 3 -- Relay control of I_share_ch3_ch4  
              |            | 3'b100 : Reserved                                              
              |            | 3'b101 : Reserved                                              
              |            | 3'b110 : Reserved                                              
              |            | 3'b111 : Reserved                                              
        ------+------------+----------------------------------------------------------------
           15 | CH5MSTR_WE | WE [14:12]                                                     
        ------+------------+----------------------------------------------------------------
        14:12 | CH5MSTR    | Channel 5 I-Master channel select bits                         
              |            | 3'b000 : No Master                                             
              |            | 3'b001 : Master channel 1  -- Relay control of I_share_ch1_ch5 
              |            | 3'b010 : Reserved                                              
              |            | 3'b011 : Reserved                                              
              |            | 3'b100 : Reserved                                              
              |            | 3'b101 : Reserved                                              
              |            | 3'b110 : Reserved                                              
              |            | 3'b111 : Reserved                                              
        ------+------------+----------------------------------------------------------------
           11 | CH6MSTR_WE | WE [10:8]                                                      
        ------+------------+----------------------------------------------------------------
        10:08 | CH6MSTR    | Channel 6 I-Master channel select bits                         
              |            | 3'b000 : No Master                                             
              |            | 3'b001 : Master channel 1  -- Relay control of I_share_ch1_ch6 
              |            | 3'b010 : Master channel 2  -- Relay control of I_share_ch2_ch6 
              |            | 3'b011 : Reserved                                              
              |            | 3'b100 : Reserved                                              
              |            | 3'b101 : Master channel 5  -- Relay control of I_share_ch5_ch6 
              |            | 3'b110 : Reserved                                              
              |            | 3'b111 : Reserved                                              
        ------+------------+----------------------------------------------------------------
           07 | CH7MSTR_WE | WE [6:4]                                                       
        ------+------------+----------------------------------------------------------------
        06:04 | CH7MSTR    | Channel 7 I-Master channel select bits                         
              |            | 3'b000 : No Master                                             
              |            | 3'b001 : Master channel 1  -- Relay control of I_share_ch1_ch7 
              |            | 3'b010 : Reserved                                              
              |            | 3'b011 : Master channel 3  -- Relay control of I_share_ch3_ch7 
              |            | 3'b100 : Reserved                                              
              |            | 3'b101 : Master channel 5  -- Relay control of I_share_ch5_ch7 
              |            | 3'b110 :  Reserved                                             
              |            | 3'b111 :  Reserved                                             
        ------+------------+----------------------------------------------------------------
           03 | CH8MSTR_WE |                                                                
        ------+------------+----------------------------------------------------------------
        02:00 | CH8MSTR    | Channel 8 I-Master channel select bits                         
              |            | 3'b000 : No Master                                             
              |            | 3'b001 : Master channel 1 -- Relay control of I_share_ch1_ch8  
              |            | 3'b010 : Reserved                                              
              |            | 3'b011 : Master channel 3 -- Relay control of I_share_ch3_ch8  
              |            | 3'b100 : Master channel 4 -- Relay control of I_share_ch4_ch8  
              |            | 3'b101 : Master channel 5 -- Relay control of I_share_ch5_ch8  
              |            | 3'b110 : Reserved                                              
              |            | 3'b111 : Master channel 7 -- Relay control of I_share_ch7_ch8  
        ------+------------+---------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RLY_I_SHARE_ERR']='''

    0x022C:    RLY_I_SHARE_ERR - RLY_I_SHARE error config registers

        This register resides in the BI FPGA.

        ------+-------------+------------------------------------------------------
          Bit | Name        | Description                                          
        ------+-------------+------------------------------------------------------
           07 | CH8MSTR_ERR | Invalid configuration for channel 8 I_SHARE register 
        ------+-------------+------------------------------------------------------
           06 | CH7MSTR_ERR | Invalid configuration for channel 7 I_SHARE register 
        ------+-------------+------------------------------------------------------
           05 | CH6MSTR_ERR | Invalid configuration for channel 6 I_SHARE register 
        ------+-------------+------------------------------------------------------
           04 | CH5MSTR_ERR | Invalid configuration for channel 5 I_SHARE register 
        ------+-------------+------------------------------------------------------
           03 | CH4MSTR_ERR | Invalid configuration for channel 4 I_SHARE register 
        ------+-------------+------------------------------------------------------
           02 | CH3MSTR_ERR | Invalid configuration for channel 3 I_SHARE register 
        ------+-------------+------------------------------------------------------
           01 | CH2MSTR_ERR | Invalid configuration for channel 2 I_SHARE register 
        ------+-------------+------------------------------------------------------
           00 | CH1MSTR_ERR | Invalid configuration for channel 1 I_SHARE register 
        ------+-------------+------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['RLY_LFC_DELAY']='''

    0x026C:    RLY_LFC_DELAY - Value for pulse closing rly_force_cal_l[8..1]

        This register resides in the BI FPGA (Original Name: RLY_LF_CAL_DELAY).
        LFC delay close time = (register + 1) * 8 * clock period

        ------+-------+---------------------------------------------
          Bit | Name  | Description                                 
        ------+-------+---------------------------------------------
        15:00 | VAL   | Delay = (N+1) * 8 * 20ns, default is 5.33mS 
        ------+-------+--------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RLY_LFC_DLY']='''

    0x023C:    RLY_LFC_DLY - Set delayed closing of rly_force_cal_l

        This register resides in the BI FPGA (Original Name: RLY_FORCE_CAL_L_DLY).

        ------+----------------+--------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                        
        ------+----------------+--------------------------------------------------------------------------------------------------------------------
        15:08 | RLY_LFC_DLY_ST | Status for delayed closing LFC (RLY_FORCE_CAL_L) relay.                                                            
              |                | 1 - the delay is going on. The LFC relay is going to be closed when the delay is done.                             
              |                | 0 - no delay is going on. When set the register RLY.LFC or the delayed counter done will set this bit 0.           
        ------+----------------+--------------------------------------------------------------------------------------------------------------------
        07:00 | RLY_LFC_DLY_EN | (## it has only 4-bit in QFVIx)                                                                                    
              |                | Write 1 to enable close LFC relay of channel after delay. The delay value is determined by register RLY_LFC_DELAY. 
        ------+----------------+-------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSRC_MSK']='''

    0x00F0:    RSRC_MSK - Resource Mask hydrant


        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                        
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | DATA  | ResourceMask value, hydrant interface.  Each adjacent write then accesses the next 32 bit value. One bit enables one resource when this access mode is selected. This register has N locations where N=(MAXR>>5)+1 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSRC_MSK_P']='''

    0x00F4:    RSRC_MSK_P - Resource Mask Hydrant pointer


        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                                                                   
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           21 | SBUS_LFSR_SPD_WE | WE [20:19]                                                                                                                                    
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
        20:19 | SBUS_LFSR_SPD    | 0= full speed, 1= half speed, 2= speed/4,  3= speed/8.                                                                                        
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           18 | SBUS_LFSR_ERR    | This error is asserted when the value being written to SBUS_LFSR does not match the LFSR value produced using the current value of SBUS_LFSR. 
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
        17:08 | MAXR             | Max Resource Number set by slave SegBus port                                                                                                  
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           07 | CLR              | Resets the RSRC_MSK to 0 in all bits                                                                                                          
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           06 | ADR_WE           |                                                                                                                                               
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
        05:00 | ADR              | Pointer to next 32bit section to access from ResourceHydrData register.  Auto-incs on each access to RSRC_MSK                                 
        ------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------- 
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


        ------+------------+--------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           31 | RST        | 1 = Issue link reset to SegBus interface                                                         
              |            | A: generates an asynchronous reset to CPIn transmit and receive path fifos                       
              |            | B: sends a RST_CMD on the segbus output to the segbus slave module in the receiver device. Slave 
              |            | issues bus_reset signal.                                                                         
              |            | C: Clears SBUS_STAT.SB_ERR, SBUS_STAT.SB_TO and on the trailing edge, SBUS_STAT.SB_OFF which     
              |            | re-enables segbus read/write operations.                                                         
              |            | Note this should be followed by a TAGDELAY and 1us delay to ensure the operation occurred before 
              |            | normal register access to the slave device.                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           19 | REFRATE_WE |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
        18:16 | REFRATE    | Override the REF and RATE settings from the input pins.                                          
              |            | 0-3: no override                                                                                 
              |            | 4: REF 0 RATE 0                                                                                  
              |            | 5: REF 0 RATE 1                                                                                  
              |            | 6: REF 1 RATE 0                                                                                  
              |            | 7: REF 1 RATE 1                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           15 | ST_DSQ_WE  |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           14 | ST_DSQ     | Stall data sequencer by masking requests to the segment command queue. Does not prevent          
              |            | data sequencer from timing out and unlatched events may be missed if occurring while data        
              |            | sequencer is stalled.                                                                            
        ------+------------+--------------------------------------------------------------------------------------------------
           13 | ST_STP_WE  |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           12 | ST_STP     | Stall status poller by masking requests to the segment command queue. SEG_STATU                  
              |            | Control bits - 31:0                                                                              
              |            | and SEG_STATL[31:16] are not updated while status poller is stalled                              
        ------+------------+--------------------------------------------------------------------------------------------------
           10 | EEVL_WE    |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
        09:08 | EEVL       | Enables EventLink in SegBus interface.    0,3 = Event Link disabled.                             
              |            | 1 = EventLink enabled expecting event plus fail interface.                                       
              |            | 2 = EventLink enabled expecting event interface.                                                 
        ------+------------+--------------------------------------------------------------------------------------------------
           07 | TMO_WE     |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
        06:00 | TMO        | Timeout value for SegBus read-back and/or any transactions, in 1ms increments. Max = 127         
              |            | ms. When the timeout value is zero, timeout occurs in 1ms.                                       
        ------+------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SBUS_LFSR']='''

    0x00E8:    SBUS_LFSR - Remote LFSR Debug Register


        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                                                                                                                              
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | SEED  | Current value for the 32-bit LFSR represented by the polynomial 2**(32) + 2**(22) + 2**(2) + 2**(1) + 1. Bit 0 is the LSB. : Reading this register causes it to advance to the next number in the sequence. Writing to this register updates the SEED and generates an error if the write value does not equal the next value in the sequence. See RSRC_MSK_P for the latched error bit. 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SBUS_LFSRU']='''

    0x00EC:    SBUS_LFSRU - Remote LFSR Upper Debug Register

        This address decodes to SBUS_LFSR register to allow for the possibility of a 64-bit split transaction.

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
registry['help']['reg']['SHADOW_REG']='''

    0x0230:    SHADOW_REG - Shadow register of channel controls

        This register resides in the BI FPGA.

        ------+------------+-----------------------------------------
          Bit | Name       | Description                             
        ------+------------+-----------------------------------------
        07:00 | RLY_MOD_IN | Shadow of Register CH_CSR2. MOD_IN_RLY. 
        ------+------------+----------------------------------------- 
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

        This register resides in the BI FPGA.

        ------+---------------+-----------------------------------------------
          Bit | Name          | Description                                   
        ------+---------------+-----------------------------------------------
           16 | MEAS_ERR      | OR of all channel MEAS_ACCU.MEAS_ERR          
        ------+---------------+-----------------------------------------------
        15:08 | ADC_BUSY      | Measurement busy for each channel.            
        ------+---------------+-----------------------------------------------
           05 | AWG_TR_ERR    | OR of all channel AWG_CSR.TR_ERR              
        ------+---------------+-----------------------------------------------
           04 | AWG_CTL_BUSY  | OR of all channel AWG_CSR.BUSY                
        ------+---------------+-----------------------------------------------
           03 | CH_CTL_BUSY   | OR of all channel BRD_CSR.CPLD_IF_BUSY        
        ------+---------------+-----------------------------------------------
           02 | RAIL_DAC_BUSY | 1  -  One of the Rail DAC ramping in process. 
              |               | 0 - Idle                                      
        ------+---------------+-----------------------------------------------
           01 | CHANMSTR_ERR  | Related to the Register RLY_I_SHARE_ERR.      
        ------+---------------+-----------------------------------------------
           00 | SYS_BUSY      | OR of                                         
              |               | CH_CTL_BUSY                                   
              |               | AWG_CTL_BUSY                                  
        ------+---------------+----------------------------------------------- 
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
registry['help']['reg']['XMISC']='''

    0x0120:    XMISC - Miscellaneous Register


        ------+--------------------+------------------------------------------------------------------------------------------------
          Bit | Name               | Description                                                                                    
        ------+--------------------+------------------------------------------------------------------------------------------------
           29 | CKR_SB2_50REF_WE   |                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
           28 | CKR_SB2_50REF      | (See CKR_SB1_50REF for bit definition)                                                         
        ------+--------------------+------------------------------------------------------------------------------------------------
           27 | CKR_SB1_50REF_WE   |                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
           26 | CKR_SB1_50REF      | 0-select clk100, 1-select ref50                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
           25 | DUT_SITE_ON        | Current status of DUT_SITE_ON input only. Read bits  to determine if override                  
              |                    | Control bits - 3:2                                                                             
              |                    | is enabled and the forced value                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
           24 | HVAUTHZD           | Current status of HVAUTHZD net (input only). Read bits  to determine if override               
              |                    | Control bits - 6:5                                                                             
              |                    | is enabled and the forced value                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
           23 | PROGB_WE           |                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
           22 | PROGB              | (optional) LVCMOS3.3V IO used to reprogram a remote FPGA post programming via the JTAG         
              |                    | chain.  (or general purpose 3.3V IO)                                                           
              |                    | Inverse logic level is driven to the PROGB_N output net.                                       
        ------+--------------------+------------------------------------------------------------------------------------------------
           21 | JTAGSEL_WE         |                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
        20:18 | JTAGSEL            | Using an (optional) external mux, select which JTAG lanes are connected to the CPIx.           
              |                    | Values written are driven to the output lines.                                                 
        ------+--------------------+------------------------------------------------------------------------------------------------
           17 | JTAGEN_WE          |                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
           16 | JTAGEN             | JTAG Enable.  Output inverted from logic value in register                                     
              |                    | 1: The Jtag connections on both ports should be enabled via an (optional) external transceiver 
              |                    | on all JTAG lines.  This is optional protection for the CPIx IOs from large voltages on the    
              |                    | X-Series device if they exist.                                                                 
              |                    | (Drives a logic 0 on output pin)                                                               
              |                    | 0: The JTAG connections on both chains should be disconnected via an external transceiver.     
              |                    | (Drives a logic 1 on output pin)                                                               
        ------+--------------------+------------------------------------------------------------------------------------------------
           14 | ARST_WE            |                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
           13 | ARST               | 1: SBB_ARST is asserted by software (need to write 0 to clear)                                 
              |                    | This bit will be inverted to an active low pin out of the CPIx.                                
              |                    | If ARST is asserted, no access to x-series instrument will be attempted.                       
        ------+--------------------+------------------------------------------------------------------------------------------------
           12 | RSTSBB             | If write a 1 (self clearing) will reset the SBB State Machine and SBB interface into a         
              |                    | known good condition.  Suggested writing ARST to 1 if ever writing to this bit.                
        ------+--------------------+------------------------------------------------------------------------------------------------
           11 | STRAP_CPIXP        | 1-CPIXP, 0-CPIX (internal to FPGA define, no pin)                                              
        ------+--------------------+------------------------------------------------------------------------------------------------
           10 | STRAP_BUS          | 1-StepBus Bus Mode, 0-StepBus Cable Mode                                                       
        ------+--------------------+------------------------------------------------------------------------------------------------
           09 | STRAP_FX2          | 1-FX2 Huge Mode, 0-HSIO Huge Mode                                                              
        ------+--------------------+------------------------------------------------------------------------------------------------
           07 | HVAUTHZD_OVR_WE    |                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
        06:05 | HVAUTHZD_OVR       | 00: Bypass (input goes to output)                                                              
              |                    | 01: Bypass (input goes to output)                                                              
              |                    | 10: Override drive 0                                                                           
              |                    | 11: Override drive 1                                                                           
        ------+--------------------+------------------------------------------------------------------------------------------------
           04 | DUT_SITE_ON_OVR_WE |                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
        03:02 | DUT_SITE_ON_OVR    | 00: Bypass (input goes to output)                                                              
              |                    | 01: Bypass (input goes to output                                                               
              |                    | 10: Override drive 0                                                                           
              |                    | 11: Override drive 1                                                                           
        ------+--------------------+------------------------------------------------------------------------------------------------
           01 | CLKON_WE           |                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
           00 | CLKON              | 1: SCB_CLK is free running at 33.33MHz; 0: clock is gated                                      
        ------+--------------------+------------------------------------------------------------------------------------------------ 
'''
#################################################################################
registry['help']['regs']='''
Name            |  Address | Description                                                                      
----------------+ ---------+----------------------------------------------------------------------------------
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
CHAN_RW_STAT    |  0x0268  | Measurement count register (per-channel).                                        
CH_CDAC         |  0x0318  | Clamp DAC Channel                                                                
CH_CSR          |  0x020c  | Channel Reset Register                                                           
CH_CSR1         |  0x0304  | First Control and status register                                                
CH_CSR2         |  0x0308  | Second Control and status register                                               
CH_FDAC         |  0x0310  | Force DAC for channel                                                            
CH_FMODE        |  0x030c  | Force mode controls for channel                                                  
CH_GATE_OFF     |  0x032c  | Gate off register in channel                                                     
CH_GDAC         |  0x0314  | Gate off DAC for channel                                                         
CH_MDLY         |  0x0324  | Delay between two samplings for channel                                          
CH_MISC         |  0x0338  | Refer to CH_MONITOR.INDEX, when equals to 0x00, gate on off counter register     
CH_MMODE        |  0x031c  | Measure mode controls for channel                                                
CH_MONITOR      |  0x0334  | Current and voltage monitor for channel and debugging register index             
CH_MSMPL        |  0x0320  | Number of samples to be acquired in channel                                      
CH_MSMPL_CNT    |  0x0328  | Number of samples acquired in channel                                            
CH_REV          |  0x0300  | Rev of floating FPGA on Channel                                                  
CH_TDAC_DATA    |  0x0340  | Threshold DAC data register CH                                                   
CH_THR_CTRL     |  0x0344  | Threshold control register CH                                                    
CKR_RST         |  0x0018  | Generate global and downstream reset                                             
DBG_ANY_REG     |  0x0274  | Spare read only register                                                         
DBG_AWG_OUTPUT  |  0x04f8  | Current Output Data                                                              
DBG_AWG_STATE   |  0x04fc  | Firmware Debug Register                                                          
DBG_CH_FIFO     |  0x0330  | Channel FIFO for channel                                                         
DBG_CH_TEST_REG |  0x033c  | Test register                                                                    
DBG_INFO_CHK    |  0x02f0  | Reading any information for debugging                                            
DBG_TEST_REG    |  0x0270  | Test register for non-floating FPGA                                              
DCSYNC_CLK      |  0x001c  | CLK_DCSYNC Frequency Setting                                                     
DCSYNC_CLK2     |  0x0024  | Dual CLK_DCSYNC Phase and Frequency setting                                      
DEBUG_RD_FRAME  |  0x027c  | last read frame of channel                                                       
DEBUG_WR_FRAME  |  0x0278  | last write frame of channel                                                      
DMA_CPUL        |  0x0024  | Current DMA Cpu address (lower).                                                 
DMA_CPUU        |  0x0028  | Current DMA Cpu address (upper)                                                  
DMA_CSR         |  0x0020  | None                                                                             
DSQ_BASE        |  0x0038  | None                                                                             
DSQ_CTL         |  0x0030  | Control and Sequencer debug info                                                 
DSQ_MCTR        |  0x003c  | Count of 64bit words sent to measure Fifo.                                       
DSQ_MEM         |  0x0048  | Data sequencer instruction memory is 1Meg deep (minimum)                         
DSQ_MEM_P       |  0x004c  | None                                                                             
DSQ_MFIFO       |  0x0040  | None                                                                             
DSQ_MFIFO_P     |  0x0044  | None                                                                             
DSQ_STAT        |  0x0034  | Status and Error flags                                                           
EVDSQ           |  0x00d0  | Data Sequencer Flag map                                                          
EVGEN           |  0x00d8  | Event Generator                                                                  
EVMAP           |  0x00d4  | Segment Event to Link Map                                                        
EVRDBG          |  0x00e4  | Remote Event Debug                                                               
EVRGEN          |  0x00e0  | Remote Event Generator                                                           
EVTRG_DLY       |  0x00dc  | Event Alignment Delay                                                            
FIFO_RD_DATA    |  0x0248  | The Rd-Data of Channel FIFO                                                      
FIFO_SMPL_CNT   |  0x0244  | Count of samples written into fifo of channel                                    
FIFO_STAT       |  0x0250  | Status of FIFOs channels                                                         
FIFO_WR_DATA    |  0x0264  | Last write data for channel FIFO                                                 
FPGA_DIAG       |  0x00f8  | FieldNames: B0, B1, B2, B3                                                       
FPGA_REV        |  0x00fc  | FPGA Revision                                                                    
GATE_ON         |  0x0210  | Channel gate on Register                                                         
GATE_TIME       |  0x025c  | gate on time 23 bits for channel                                                 
GPIO            |  0x007c  | General Purpose IOs                                                              
I2C_CSR         |  0x0070  | I2C Config, Control, and Status                                                  
I2C_RD          |  0x0078  | I2C Read                                                                         
I2C_WR          |  0x0074  | I2C Write                                                                        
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
JTAG_CSR        |  0x0060  | Jtag Config, Control, and Status                                                 
JTAG_RD0        |  0x0068  | JTAG read shifted in data (port 0)                                               
JTAG_RD1        |  0x006c  | JTAG read shifted in data (port 1)                                               
JTAG_WR         |  0x0064  | JTAG write                                                                       
MEAS_ACCU       |  0x0280  | Accumulated samples hydrant                                                      
MEAS_ACCU_P     |  0x0284  | Accumulated samples pointer                                                      
MEAS_GATE       |  0x0258  | Meas Gate register for channel                                                   
MEAS_STAT       |  0x0254  | Status of measurements                                                           
MIR_CPUL        |  0x0148  | Memory Request Write Address (lower 32-bits)                                     
MIR_CPUU        |  0x014c  | Memory Request Write Address (upper 32-bits)                                     
MSMPL_REQ       |  0x0240  | Shadow of channel msmpl register                                                 
RAIL_MISC       |  0x0224  | Rail DAC read select and rail switch of channel                                  
RDAC_DATA       |  0x0228  | Rail DAC data of channel                                                         
RLY             |  0x0234  | RELAY controls of channel                                                        
RLY_I_SHARE     |  0x0238  | Current share relays Channels                                                    
RLY_I_SHARE_ERR |  0x022c  | RLY_I_SHARE error config registers                                               
RLY_LFC_DELAY   |  0x026c  | Value for pulse closing rly_force_cal_l[8..1]                                    
RLY_LFC_DLY     |  0x023c  | Set delayed closing of rly_force_cal_l                                           
RSRC_MSK        |  0x00f0  | Resource Mask hydrant                                                            
RSRC_MSK_P      |  0x00f4  | Resource Mask Hydrant pointer                                                    
SBSLV_REV       |  0x1ffc  | Seg Bus Slave Revision number                                                    
SBUS_CTL        |  0x0010  | SegBus Interface: ResourceSize, Timeout value, LinkCal.                          
SBUS_LFSR       |  0x00e8  | Remote LFSR Debug Register                                                       
SBUS_LFSRU      |  0x00ec  | Remote LFSR Upper Debug Register                                                 
SBUS_STAT       |  0x0014  | SegBus Interface Information, Speed readback                                     
SEG0_CTL        |  0x0010  | Segment 0 control register                                                       
SEG0_STATL      |  0x0008  | Segment Status (lower 32-bits)                                                   
SEG0_STATU      |  0x000c  | Segment Status (upper 32-bits)                                                   
SEG_DIAG        |  0x0000  | FieldNames: B0, B1, B2, B3                                                       
SEG_LFSR        |  0x0018  | Segment Linear Feedback Shift Register                                           
SEG_LFSRU       |  0x001c  | Segment LFSR Upper (logically mapped to SEG_LFSR)                                
SEG_STATL       |  0x0008  | Segment Status (lower 32-bits)                                                   
SEG_STATU       |  0x000c  | Segment Status (upper 32-bits)                                                   
SHADOW_REG      |  0x0230  | Shadow register of channel controls                                              
SPI_CSR         |  0x0080  | SPI Control, Config and Status                                                   
SPI_RD          |  0x008c  | SPI Read port. Performs 1, 2 or 3 byte shifts in as a result of the SPI_WR       
SPI_RD_DMA      |  0x0088  | SPI DMA Read port. Performs 32-bit shift and returns data. Can transfer 512 bytes
SPI_WR          |  0x0084  | SPI Wr port. Performs 0 ... 3 byte writes per access. Input data is shifted in   
STATUS          |  0x0200  | The Status of the whole system                                                   
STP_CSR         |  0x0058  | StatusPoller control/status register                                             
STP_INSTR       |  0x0050  | None                                                                             
STP_INSTR_P     |  0x0054  | None                                                                             
TAGDELAY        |  0x0004  | Tag and Delay Accum value                                                        
XMISC           |  0x0120  | Miscellaneous Register                                                           
'''

def reghelp(params):
    nohup ("firefox file:///opt/ltx/releases/$TARGET_NAME/inhouse/XDB/html/PHX/PHX_FPVI/index.htm")

registry['commands']['regs'] = reghelp, 'HTML register help'
