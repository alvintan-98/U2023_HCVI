#!/usr/bin/python3
# Fri Jun 27 19:28:47 2025
from ..generic.registry import registry
from  ..generic.utils import nohup

#################################################################################
registry['help']['reg']['ACT_SETTLE']='''

    0x024C:    ACT_SETTLE - Active Settle Timer Control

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
registry['help']['reg']['AWG_CSR']='''

    0x0B00:    AWG_CSR - Generation Configuration

        --------------------------------------------------------------------------------
        NOTE: SW MUST NOT WRITE FV_REF, FI_REF, ICL_REF, VCL_REF, or FCM_CSR WHILE BUSY IS ACTIVE.

        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                                                                                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:20 | DBG             | Debug info... not for SW use                                                                                                                                                                                                                                             
              |                 | [25:24] -> ARB PRIME condition (only when DBG_AWG defined during FW synthesis)                                                                                                                                                                                           
              |                 | 0: PRIME_IDLE                                                                                                                                                                                                                                                            
              |                 | 1: PRIME_DONE                                                                                                                                                                                                                                                            
              |                 | 2: PRIME_ACTIVE                                                                                                                                                                                                                                                          
              |                 | 3: PRIME_ERROR                                                                                                                                                                                                                                                           
              |                 | [23:20] -> AWG abort condition.                                                                                                                                                                                                                                          
              |                 | 0: AWG initiation state                                                                                                                                                                                                                                                  
              |                 | 1: abort cause writing 0 to AWG_CSR.RUN                                                                                                                                                                                                                                  
              |                 | 2: abort cause TRIANGLE done                                                                                                                                                                                                                                             
              |                 | 3: abort cause ARB done                                                                                                                                                                                                                                                  
              |                 | 4: abort cause RAMP done                                                                                                                                                                                                                                                 
              |                 | 5: abort cause 2-point RAMP done                                                                                                                                                                                                                                         
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | PRIME           | Write 1 to start loading Arbitrary waveform data from DDR. Automatically and immediately clears if TYPE!=2 (arbitrary). Clears automatically after ready to start Arbitrary waveform.                                                                                    
              |                 | For TYPE=2 (Arbitrary), if AWG_START > AWG_END. No prime will occur, and PRIME will not clear.                                                                                                                                                                           
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        18:17 | TR_ERR          | `Overflow' errors (errors are cleared by writing 3)                                                                                                                                                                                                                      
              |                 | 0: No trigger error                                                                                                                                                                                                                                                      
              |                 | 1: Start trigger received while AWG_CSR.RUN = 1 :                                                                                                                                                                                                                        
              |                 | Start trigger received while the waveform generator is running is ignored. This error is only valid in CPU start or external start mode.                                                                                                                                 
              |                 | 2: Trigger received less than 2 us after previous trigger :                                                                                                                                                                                                              
              |                 | If a trigger is received within 2 us of the previous trigger, the trigger is ignored. This situation is an error because the minimum DAC update interval is 2 us. This error is only valid in external step trigger mode.                                                
              |                 | 3: Trigger received when AWG is idle :                                                                                                                                                                                                                                   
              |                 | Triggers received when the AWG is idle are ignored. This error is only valid in external start or step modes. In CPU start mode, if a start trigger is received while the waveform generator is not armed, it will be ignored, but a trigger error will not be recorded. 
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | BUSY            | 0: AWG not busy  -  the AWG is idle                                                                                                                                                                                                                                      
              |                 | 1: AWG busy  -  the AWG is armed or running (see ARM and RUN bits below)                                                                                                                                                                                                 
              |                 | The busy bit goes low when the requested number of points and loops has been generated or the AWG_CSR.RUN bit is written to 0.                                                                                                                                           
              |                 | Note: AWG BUSY will go active when requested via PRIME/ARM/RUN, but will not start operation if FCM is busy. FCM may be busy due to pending write, ganging change, or rail change.                                                                                       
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
              |                 | 01: Reserved                                                                                                                                                                                                                                                             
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
              |                 | This bit can be written to 0 to immediately stop the AWG. SW can expect BUSY to drop within two LDAC updates, or 4uS.                                                                                                                                                    
              |                 | If AWG_CSR.NUM_LOOPS_EN == 1, this bit will be automatically cleared when the AWG has generated all of its requested samples.                                                                                                                                            
              |                 | Writing RUN=1 ignored (write to field is dropped) when TR_SRC!=0                                                                                                                                                                                                         
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_END']='''

    0x0B0C:    AWG_END - Waveform Stop Value

        LSB values copied from FV_REF, FI_REF

        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------
        21:00 | VAL   | This is the waveform end value for the ramp wave or the peak value for the triangle wave (bits 21:16 are reserved). The LSB only applies to this use of VAL 
              |       | This is the end address for arbitrary waveforms (the LSB selects 16-bit words)                                                                              
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_NUM_LOOPS']='''

    0x0B18:    AWG_NUM_LOOPS - Number of Loops


        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                                           
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | LOOPS_WE |                                                                                                                                                                                                       
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        18:00 | LOOPS    | When AWG_CSR.NUM_LOOPS_EN==1, this register specifies the total number of loops to be generated. A value of zero means no loops (no waveform generated), a value of one means one loop executed, etc. 
        ------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_NUM_POINTS']='''

    0x0B14:    AWG_NUM_POINTS - Number of Points


        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                                         
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | POINTS_WE |                                                                                                                                                                                                     
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        16:00 | POINTS    | Number of samples in the ramp or half cycle of a triangle wave. Maximum number of samples is 64k. A value of zero means zero samples (no waveform generated), a value of one means one sample, etc. 
              |           | Note: This field is ignored for arbitrary waveforms.                                                                                                                                                
        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_START']='''

    0x0B08:    AWG_START - Waveform Start Value

        LSB values copied from FV_REF, FI_REF

        ------+-------+------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                              
        ------+-------+------------------------------------------------------------------------------------------
        21:00 | VAL   | This is the waveform start value for the ramp or triangle wave (bits 21:16 are reserved) 
              |       | This is the start address for arbitrary waveforms (the LSB selects 16-bit words)         
        ------+-------+------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['AWG_STEP_SZ']='''

    0x0B10:    AWG_STEP_SZ - Waveform Step Size

        LSB values copied from FV_REF, FI_REF
        For a ramp waveform:
        Step size = (End waveform value - Start waveform value) / (number of points - 1)
        For a triangle waveform:
        Step size = (Peak waveform value - Start waveform value) / (number of points in half the triangle waveform)

        ------+-------+---------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                         
        ------+-------+---------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | This is the voltage step size for successive DAC samples.                                                           
              |       | This register is ignored for Arbitrary waveforms. They always step one 16-bit word at a time through DDRDAT memory. 
        ------+-------+--------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AWG_TRG_TIMER']='''

    0x0B04:    AWG_TRG_TIMER - Internal Trigger Timer

        Internal trigger timer period. Range of timer is 2 us  -  167 ms.

        ------+--------+---------------------------------------------
          Bit | Name   | Description                                 
        ------+--------+---------------------------------------------
           24 | VAL_WE |                                             
        ------+--------+---------------------------------------------
        23:00 | VAL    | Value in 10 ns increments                   
              |        | 0: Timer period = 2 us  (500 kHz)           
              |        | 0x1-0xFFFFFF: Timer period = 2 us + VAL*LSB 
              |        | Note: 0xFFFFFF =  167,774 us (5.96 Hz)      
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
registry['help']['reg']['CH_MAX']='''

    0x0318:    CH_MAX - Max Channel Power / 100V compliance Amps

        Specify the maximum allowed power for the channel power in Watts. The rail span is multiplied by FI_REF in FI mode or the max magnitude of ICL _REF.SRC or ICL _REF.SNK when these values are updated, to ensure the new value will not result in more than the power specified by this register. If it does, the force mode, range, value, clamp, or rail REF write will be dropped and alarm raised.
        Also specify the max current for 100V range operation.
        --------------------------------------------------------------------------------
        NOTE: FW/HW WILL SET PROPER DEFAULT FOR THIS REGISTER. SW SHOULD NOT MODIFY.

        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                                                                                     
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | FIXED_RAIL_WE |                                                                                                                                                                                 
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | FIXED_RAIL    | Fix the EN100 as on, and leave both the POS and NEG as read only. Any attempt to update RAIL_REF will be ignored.                                                               
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        27:16 | EN100_AMP     | Current limit for 100V compliance operation with same LSB as 500mA range. Reset value is 22.4mA. Not writable, since this is only so reset value can be used in FW as constant. 
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | POWER_WE      |                                                                                                                                                                                 
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        11:00 | POWER         | 3.5W as 12-bit power limit in watts (LSB is 500mA LSB * Rail Voltage 4.071605mV LSB >>15). Max value is ~8.7W with this LSB                                                     
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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

    0x0214:    COEFF_CAL - Data for calibration coefficients

        The third order with common mode coefficients and clamp gain/offset plus common mode corrections are all accessible by this hydrant. Sets of the parameters are repeated for each of the voltage and current ranges. All are 18bits and all but C1 coefficients are signed 2s-Comp. The C1 coefficients are unsigned with gain of 1 (NOTE: this is -1 for FV/FI since the DAC code needs to be inverted) represented by 0x20000. All values will be zero extended by the VIC to 18-bits in the LSBs if not already 18-bit signed values. For voltage calibration without common mode, Vref  is the reference value, Vcal is the calibrated value and c0-c3 are the calibration coefficients (FW implementation provides C0 LSB with 2 bits of additional precision, or 4x smaller LSB than corresponding FV/MV ref value). FV and MV calibration uses third order calibration without common mode and inverts the first order Vref:
        Vcal=c0+c1217(-Vref)+c2234Vref2+c3251Vref3
        Calibration for current force/measure (FI/MI) and differential voltage measure is done using a 3rd order polynomial calculation with a common mode correction factor.  The formula is shown below, where Iref  (MVDref for differential measurements) is the reference value, Ical (or MVDcal) is the calibrated value, c0-c3 are the calibration coefficients, CMC is the common mode calibration coefficient, and MVref is the single ended voltage measurement value for the current channel or lower numbered channel for MVD (FW implementation for just FI/MI provides C0 LSB with 2 bits of additional precision, or 4x smaller LSB than corresponding FI/MI ref or cor value). FI calibration includes common mode and inverts the first order Iref:
        Ical=c0+c1217(-Iref)+c2234Iref2+c3251Iref3+ CMC217MVref
        MI and MVD calibration includes common mode without first order inversion:
        Ical=c0+c1217Iref+c2234Iref2+c3251Iref3+ CMC217MVref
        The third order correction CMC is calculated from the LSB of the reference under calibration (e.g. MI on 500mA range LSB is `M500MA' or MVD on 3V range LSB is `M3V') and the M25V measure range's LSB as specified in this register when FCM_CSR.MV_RNG selects  25V, 50V, or 100V ranges:
        CMH=Cal LSBM25V LSB*219,  for MVD: CMH=Cal LSBM25V LSB*217
        When FCM_CSR.MV_RNG selects 1.25V, 2.5V, 5V, or 10V ranges, the calculation is identical except that the M2P5V measure range's LSB as specified in this register:
        CML=Cal LSBM2P5V LSB*219,  for MVD:CML=Cal LSBM2P5V LSB*217
        Calibration for ICL uses the top 16 bits of cm_ref with 14-bit CMC to determine common mode corrected value:
        ICLcal=c0+c1213ICLref+ CMC215MVref[17:2]
        The first order correction CMC is calculated from the LSB of the reference under calibration (e.g. ICL on 500mA range LSB is `C500MA') and the 25V measure range when FCM_CSR.MV_RNG selects  25V, 50V, or 100V ranges:
        CMH=Cal LSBM25V LSB*217
        When FCM_CSR.MV_RNG selects 1.25V, 2.5V, 5V, or 10V ranges, the calculation is identical except that the M2P5V LSB is used:
        CML=Cal LSBM2P5V LSB*217
        Set values that will have correction:
        FV_REF  -  6 ranges, C0-C3
        *FI_REF  -  7 ranges, C0-C3 + CM
        VCL_REF  -  1 range, C0-C1, HI and LO (14-bit for clamps)
        ICL_REF  -  7 ranges, C0-C1, SRC and SNK (14-bit for clamps)
        Measure values that will have correction:
        MV  -  7 ranges, C0-C3
        *MI  -  7 ranges , C0-C3 + CM
        *MVD  -  3 ranges, C0-C3 + CM
        NOTE: FV and FI will add 0x8000 after calibration, whether bypassed or not. Both FV and FI invert the unsigned C1 gain and convert from 2's complement reference value to unipolar DAC code where 0V/0A are at midscale. Also, MV is inverted (still 2's complement) by inverting the C1 gain to account for the HW inversion before the ADC, regardless of whether calibration is bypassed or not.
        ROUNDING: Rounding is performed by the calibration engine to 18bits. In order to round the 16bit terms, DCV should add 2 (1/2 LSB) to the C0 term in order to enable rounding to the 16bit level, since 16bit CAL values will be truncated with a right shift of 2 (e.g. corrected_value >> 2). This applies to the C0 coefficient for MV/MI/FI/FV. DCV should convert from floating point to an integer using the appropriate C0 LSB and then add 2 to the resulting integer.
        Common mode correction is always done using corrected MV readings, which has 7 ranges. Common mode coefficient correction will use either the CMH or CML coefficients to handle all 7 MV ranges. The CM coefficient for FI and MI is unique per current range and there are three unique CM coefficients for the MVD correction. The LSB for FI vs MI is different. For the MV ranges (M100V, M50V, M25V), the CMH coefficient is used with a multiplier for the calibrated MV measurement of 4, 2, and 1 for the respective ranges. For the MV ranges (M10V, M5V, M2P5V, M1P25V), the CML coefficient is used with a multiplier for the calibrated MV measurement of 4, 2, 1 and 0.5 for the respective ranges. Thus the CMH values have the same LSB as M25V and CML values have the same LSB as M2P5V. From DCV standpoint, the LSB of the MV value used for CMRR is the M2P5V for CML and M25V for CMH.
        ICL SRC/SNK have 14-bit common mode coefficients, similar to the FI common mode correction. These are applied to both the SRC and SNK values, updating channels  every 16us (every 4th CM update used for FI, which averages 8 MV to get the MV for CM) so there is margin in the clamp DAC pipeline.

        ------+--------+------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                              
        ------+--------+------------------------------------------------------------------------------------------
        17:00 | CALDAT | Calibration Coefficient                                                                  
              |        | 0-3: apply to F2p5V (c0,c1,c2,c3)                                                        
              |        | 4-7, 8-11, 12-15, 16-19, 20-23: F5V  -  F100V    FV defaults: C0 = 0x0, C1=0x20000 is -1 
              |        | 24-27: apply to M1P25V                                                                   
              |        | 28-31, 32-35, 36-39, 40-43, 44-47, 48-51: M2P5V  -  M100V                                
              |        | MV defaults: C1=0x20000 is -1                                                            
              |        | 52-55: apply to FI I500NA (c0,c1,c2,c3)                                                  
              |        | 56-59, 60-63, 64-67, 68-71, 72-75. 76-79: FI I5UA  -  I500MA                             
              |        | FI defaults: C0 = 0x0, C1=0x20000 is -1                                                  
              |        | 80-86: apply to FI CML (M1P25V  -  M10V) I500NA  -  I500MA                               
              |        | 88-94: apply to FI CMH (M25V  -  M100V) I500NA  -  I500MA                                
              |        | MI defaults: C1=0x20000 is 1                                                             
              |        | 96-99: apply to MI M500NA (c0,c1,c2,c3)                                                  
              |        | 100-103, 104-107, 108-111, 112-115, 116-119, 120-123:                                    
              |        | MI M5UA  -  M500MA                                                                       
              |        | 128-134: apply to MI CML (M1P25V  -  M10V) M500NA  -  M500MA                             
              |        | 136-142: apply to MI CMH (M25V  -  M100V) M500NA  -  M500MA                              
              |        | 144-147: apply to MVD MU3V                                                               
              |        | 148-151, 152-155: apply to M3V, M6V                                                      
              |        | 160-162: apply to MVD CML (M1P25V  -  M10V) MU3V-M6V                                     
              |        | 168-170: apply to MVD CMH (M25V  -  M100V) MU3V-M6V                                      
              |        | VCL/ICL defaults: C0 = 0x0, C1=0x200 is 1                                                
              |        | 172-173: apply to VCL_REF.HI (c0, c1)                                                    
              |        | 174-175: apply to VCL_REF.LO (c0, c1)                                                    
              |        | 176-177: apply to ICL_REF.SRC C500NA (c0, c1)                                            
              |        | 178-179, 180-181, 182-183, 184-185, 186-187, 188-189:                                    
              |        | ICL_REF.SRC C5UA  -  C500MA                                                              
              |        | 192-193: apply to ICL_REF.SNK C500NA (c0, c1)                                            
              |        | 194-195, 196-197, 198-199, 200-201, 202-203, 204-205:                                    
              |        | ICL_REF.SNK C5UA  -  C500MA                                                              
              |        | 208-215: apply to ICL CML (M1P25V  -  M10V) C500NA  -  C500MA                            
              |        | 216-223: apply to ICL CMH (M25V  -  M100V) C500NA  -  C500MA                             
        ------+--------+------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['COEFF_CAL_P']='''

    0x0218:    COEFF_CAL_P - Coefficient Calibration index

        Pointer for the COEFF_CAL hydrant. SW is responsible to set this to a valid value when accessing the COEFF_CAL and only expect normal automatic incrementing. SW should not assume that it will reset itself or wrap at any point.

        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        08:00 | PTR   | Pointer to the coefficient ram for reading contents 
        ------+-------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CONNECT_CSR']='''

    0x0400:    CONNECT_CSR - Connect Configuration and Status

        Status and control summary for all connect activity.

        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                                                                                                                                          
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | CON_BSY       | Connect SPI, FSM, or switch/relay settle timer busy. Asserted high if a gate, connect or disconnect operation is in-progress and has not yet completed. Deasserted low when no gate, connect or disconnect operation is in-progress. 
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        30:26 | CON_FSM       | State status of connection FSM for FW debug (encoding per RTL)                                                                                                                                                                       
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | PS_DLY_WE     |                                                                                                                                                                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:04 | PS_DLY        | Power save delay with 100us LSB from 1.4ms to 5.4ms                                                                                                                                                                                  
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | POWER_SAVE_WE |                                                                                                                                                                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        02:00 | POWER_SAVE    | Power save mode for relay driver after PS_DLY                                                                                                                                                                                        
              |               | 0:   Disabled                                                                                                                                                                                                                        
              |               | 1:   Vout 70%                                                                                                                                                                                                                        
              |               | 2:   Vout 60%                                                                                                                                                                                                                        
              |               | 3:   Vout 50%                                                                                                                                                                                                                        
              |               | 4:   Vout 40%                                                                                                                                                                                                                        
              |               | 5:   Vout 30%                                                                                                                                                                                                                        
              |               | 6:   Vout 20%                                                                                                                                                                                                                        
              |               | 7:   Vout 10%                                                                                                                                                                                                                        
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CONVERTER_STAT']='''

    0x0500:    CONVERTER_STAT - Status for converter interface blocks

        Status summary for all converter interfaces. The busy bits here are Ored to create a single converter busy bit in global status.

        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                                                                                                                                                      
        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        08:05 | CDAC_BSY    | Clamp DAC busy with SPI write (other than normal clamp value update)                                                                                                                                                             
        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        04:01 | FDAC_BSY    | Force DAC busy with SPI write (other than normal force value update), such as soft-span update                                                                                                                                   
        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | MVD_ADC_BSY | Differential Voltmeter busy with register update (e.g. soft span or output configuration). ADC SPI to get readings will not raise busy bit, but as soon as span request is received, even if during read, busy will be asserted. 
        ------+-------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DAC_CSR']='''

    0x051C:    DAC_CSR - DAC control and status

        Control DAC preset value loading and force DAC load delays.

        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                                                      
        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------
           10 | SLOW_SPI_WE |                                                                                                                                  
        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------
           09 | SLOW_SPI    | ONLY FOR DCV connection checker. Slow spi clock by 2x to enable daisy-chain / read operation so DCV can verify SPI connectivity. 
        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------
           08 | LDAC_DLY_WE |                                                                                                                                  
        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------
        07:00 | LDAC_DLY    | Force DAC delay from first RTC Tick when expired, with 10ns LSB                                                                  
        ------+-------------+---------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_ADC_IDLY']='''

    0x05F0:    DBG_ADC_IDLY - Debug MV/MI in delay

        Set the input delay for each MV/MI MAX11198 adc data input between 10ns and 25ns after falling SCK edge.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+-------+--------------------------------
          Bit | Name  | Description                    
        ------+-------+--------------------------------
        31:30 | DLY16 | ADC Input delay for channel 16 
        ------+-------+--------------------------------
        29:28 | DLY15 | ADC Input delay for channel 15 
        ------+-------+--------------------------------
        27:26 | DLY14 | ADC Input delay for channel 14 
        ------+-------+--------------------------------
        25:24 | DLY13 | ADC Input delay for channel 13 
        ------+-------+--------------------------------
        23:22 | DLY12 | ADC Input delay for channel 12 
        ------+-------+--------------------------------
        21:20 | DLY11 | ADC Input delay for channel 11 
        ------+-------+--------------------------------
        19:18 | DLY10 | ADC Input delay for channel 10 
        ------+-------+--------------------------------
        17:16 | DLY9  | ADC Input delay for channel 9  
        ------+-------+--------------------------------
        15:14 | DLY8  | ADC Input delay for channel 8  
        ------+-------+--------------------------------
        13:12 | DLY7  | ADC Input delay for channel 7  
        ------+-------+--------------------------------
        11:10 | DLY6  | ADC Input delay for channel 6  
        ------+-------+--------------------------------
        09:08 | DLY5  | ADC Input delay for channel 5  
        ------+-------+--------------------------------
        07:06 | DLY4  | ADC Input delay for channel 4  
        ------+-------+--------------------------------
        05:04 | DLY3  | ADC Input delay for channel 3  
        ------+-------+--------------------------------
        03:02 | DLY2  | ADC Input delay for channel 2  
        ------+-------+--------------------------------
        01:00 | DLY1  | ADC Input delay for channel 1  
              |       | 0: 10ns                        
              |       | 1: 15ns                        
              |       | 2: 20ns                        
              |       | 3: 25ns                        
        ------+-------+-------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_AWG_ARB']='''

    0x0BF4:    DBG_AWG_ARB - Debug info for Arbitrary waveforms

        Used for firmware debug only. This register is not for software use.
        Note: Always returns 0 unless DBG_AWG defined when synthesizing.

        ------+---------------+------------------------------------------------------
          Bit | Name          | Description                                          
        ------+---------------+------------------------------------------------------
        31:24 | END_OFF       | The end offset value when AWG_END.                   
        ------+---------------+------------------------------------------------------
        23:16 | LAST_CURR_OFF | The last current offset value upon ARB done          
        ------+---------------+------------------------------------------------------
        15:08 | LAST_END_OFF  | The last end offset value upon ARB done              
        ------+---------------+------------------------------------------------------
        07:04 | LAST_LOOP_CNT | The last loop active count upon ARB done             
        ------+---------------+------------------------------------------------------
           02 | ARB_DONE      | Latch the awg_arb_done signal when it happens        
        ------+---------------+------------------------------------------------------
           01 | LAST_LOOP     | Latch the last_loop signal upon ARB done             
        ------+---------------+------------------------------------------------------
           00 | LOOP_EN       | Latch the awg_csr_num_loops_en signal upon ARB done. 
        ------+---------------+------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_AWG_OUTPUT']='''

    0x0BF8:    DBG_AWG_OUTPUT - Current Output

        LSB values copied from FV_REF, FI_REF

        ------+-------+-----------------------------------------------------------------------
          Bit | Name  | Description                                                           
        ------+-------+-----------------------------------------------------------------------
        31:00 | VAL   | This value is the last value sent to the DAC. The format is:          
              |       | {sign bit, 15-bits of integer value, and 16-bits of fractional value} 
        ------+-------+----------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_AWG_STATE']='''

    0x0BFC:    DBG_AWG_STATE - Firmware Debug Register

        Used for firmware debug only. This register is not for software use.
        Note: Always returns 0 for all fields except STATE unless DBG_AWG defined when synthesizing.

        ------+-----------+----------------------------------
          Bit | Name      | Description                      
        ------+-----------+----------------------------------
        31:24 | CURR_OFF  | 16-bit aligned 1st quarter dpram 
        ------+-----------+----------------------------------
        23:21 | DP_STATE  | None                             
        ------+-----------+----------------------------------
        20:12 | FILL      | 32-bit aligned fill address      
        ------+-----------+----------------------------------
           11 | WSZ_GT128 | None                             
        ------+-----------+----------------------------------
        10:04 | WSZ       | None                             
        ------+-----------+----------------------------------
        03:00 | STATE     | FSM State                        
        ------+-----------+---------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CDAC']='''

    0x05FC:    DBG_CDAC - Debug access: Clamp DAC

        Debug level control of Clamp DAC (DAC70805). This is an octal DAC with two clamp values per channel, so four channels (e.g. a bank) are controlled by the same SPI interface. A SPI write is initiated for every write to this register.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+------------+----------------------------------------------------
          Bit | Name       | Description                                        
        ------+------------+----------------------------------------------------
           23 | READ_WRITE | 1-bit read/write mode 0=write, 1=read              
        ------+------------+----------------------------------------------------
        19:16 | ADDRESS    | 4-bit address (see Table 8 of datasheet)           
        ------+------------+----------------------------------------------------
        15:00 | DATA       | DAC code (14bit codes should be shifted left by 2) 
        ------+------------+---------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CDAC_PREV']='''

    0x05E8:    DBG_CDAC_PREV - Debug access: Clamp DAC previous command

        Debug access to the previous SPI transaction using the scan data output of clamp DAC intended for register readback and daisy chain operation. Resource mapping matches the DBG_CDAC register.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG/CAL ONLY  -  NOT FOR SOFTWARE USE.

        ------+------------+---------------------------------------
          Bit | Name       | Description                           
        ------+------------+---------------------------------------
           23 | READ_WRITE | 1-bit read/write mode 0=write, 1=read 
        ------+------------+---------------------------------------
        19:16 | ADDRESS    | 4-bit address from previous cycle     
        ------+------------+---------------------------------------
        15:00 | DATA       | Register data                         
        ------+------------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CHAN_SE']='''

    0x02F0:    DBG_CHAN_SE - Debug access for SE channel controls

        Debug level control of bank analog controls for SE1-4 per channel signals. SE updates of SE1-4 are performed in parallel on every write to this register. Only fields controlled by KELVIN_WE contribute to setting DUT_CONNECT.UPD_INV or will be updated by writing DUT_CONNECT.UPD_INV=1.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG/CAL ONLY  -  NOT FOR SOFTWARE USE.

        ------+-----------------+-------------------------------------------
          Bit | Name            | Description                               
        ------+-----------------+-------------------------------------------
           31 | BUSY            | Relay driver or SE1-4 update in progress  
        ------+-----------------+-------------------------------------------
           28 | CLP_WE          | WE [27:24]                                
        ------+-----------------+-------------------------------------------
           27 | CLP_PI          | None                                      
        ------+-----------------+-------------------------------------------
           26 | CLP_PV          | None                                      
        ------+-----------------+-------------------------------------------
           25 | CLP_NI          | Used only on 8 channel                    
        ------+-----------------+-------------------------------------------
           24 | CLP_NV          | Used only on 8 channel                    
        ------+-----------------+-------------------------------------------
           23 | BW_SEL_WE       |                                           
        ------+-----------------+-------------------------------------------
        22:20 | BW_SEL          | None                                      
        ------+-----------------+-------------------------------------------
           19 | FORCE_WE        | WE [18:16]                                
        ------+-----------------+-------------------------------------------
           18 | FI              | None                                      
        ------+-----------------+-------------------------------------------
        17:16 | FMODE           | Ganging control (see section2.9.12 of IS) 
        ------+-----------------+-------------------------------------------
           15 | MV_DIV_WE       |                                           
        ------+-----------------+-------------------------------------------
           14 | MV_DIV          | X10 range                                 
        ------+-----------------+-------------------------------------------
           13 | FV_WE           |                                           
        ------+-----------------+-------------------------------------------
           12 | FV              | None                                      
        ------+-----------------+-------------------------------------------
           11 | KELVIN_WE       | WE [10:8]                                 
        ------+-----------------+-------------------------------------------
           10 | LS_GND_L        | None                                      
        ------+-----------------+-------------------------------------------
           09 | HS_LCL          | None                                      
        ------+-----------------+-------------------------------------------
           08 | HS_LS_L         | None                                      
        ------+-----------------+-------------------------------------------
           07 | PDWN_WE         |                                           
        ------+-----------------+-------------------------------------------
           06 | PDWN            | None                                      
        ------+-----------------+-------------------------------------------
           05 | AMMETER_COMP_WE |                                           
        ------+-----------------+-------------------------------------------
           04 | AMMETER_COMP    | None                                      
        ------+-----------------+-------------------------------------------
           03 | VRNG_WE         |                                           
        ------+-----------------+-------------------------------------------
        02:00 | VRNG            | None                                      
        ------+-----------------+------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CHAN_SE_PREV']='''

    0x02F4:    DBG_CHAN_SE_PREV - Debug: Previous values scanned in SPI update of SE1-4 + Clamp SDO

        Contains the values retrieved from the scan chain after the last update of SE1-4. The values represent what was sent to SE1-4 in the previous write operation plus the SDO of the clamp DAC at the time the scan operation started.
        The SDO value is the last bit of the previous SPI transfer to the clamp dac, which can be writing to the DBG_CDAC register with `1' or `0' in the most significant address bit. The clamp DAC will need to have configuration register updated to enable the scan data output.

        ------+-------+------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                          
        ------+-------+------------------------------------------------------------------------------------------------------
        09:00 | VAL   | Previous value memory locations                                                                      
              |       | For 8 channel prototype, each chan, signal controls are on two rows:                                 
              |       | even: FI, PDWN, FV, LS_GND_L, HS_LS_L,                                                               
              |       | AMMETER_COMP, VRNG[2:0], HS_LCL                                                                      
              |       | odd: CLP_PI, CLP_PV, CLP_NI, CLP_NV, BW_Sel[2:0], FMODE[1:0],MV_DIV                                  
              |       | For 16 channel main/rider boards, each chan, signal controls are on two rows:                        
              |       | even: PDWN, FV, LS_GND_L, HS_LS_L,                                                                   
              |       | AMMETER_COMP, VRNG[2:0], HS_LCL                                                                      
              |       | odd: CLP_I, CLP_V, BW_Sel[2:0], FMODE[1:0], MV_DIV, FI                                               
              |       | 0-1: chan 1                                                                                          
              |       | 2-3: chan 2                                                                                          
              |       | 4-5: chan 3                                                                                          
              |       | 6-7: chan 4                                                                                          
              |       | 8: 0 for 8 channel, bit0 is CLP_SDO (DAC for chan 1-4) for 16 channel (bits[9:1] are don't care)     
              |       | 9: CLP_SDO (DAC for chan 1-4), b0000, all 0 for 16 channel                                           
              |       | 10-15: 0                                                                                             
              |       | 16-17: chan 5                                                                                        
              |       | 18-19: chan 6                                                                                        
              |       | 20-21: chan 7                                                                                        
              |       | 22-23: chan 8                                                                                        
              |       | 24: 0 for 8 channel, bit0 is CLP_SDO (DAC for chan 9-12) for 16 channel (bits[9:1] are don't care)   
              |       | 25: CLP_SDO (DAC for chan 5-8), b0000, all 0 for 16 channel                                          
              |       | 26-31: 0                                                                                             
              |       | 32-33: chan 9                                                                                        
              |       | 34-35: chan 10                                                                                       
              |       | 36-37: chan 11                                                                                       
              |       | 38-39: chan 12                                                                                       
              |       | 40: 0 for 8 channel, bit 0 is CLP_SDO (DAC for chan 13-16) for 16 channel (bits[9:1] are don't care) 
              |       | 41: CLP_SDO (DAC for chan 9-12), b0000, all 0 for 16 channel                                         
              |       | 42-47: 0                                                                                             
              |       | 48-49: chan 13                                                                                       
              |       | 50-51: chan 14                                                                                       
              |       | 52-53: chan 15                                                                                       
              |       | 54-55: chan 16                                                                                       
              |       | 56: 0 for 8 channel, bit 0 is CLP_SDO (DAC for chan 5-8) for 16 channel (bits[9:1] are don't care)   
              |       | 57: CLP_SDO (DAC for chan 13-16), b0000, all 0 for 16 channel                                        
        ------+-------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_CHAN_SE_PREV_P']='''

    0x02F8:    DBG_CHAN_SE_PREV_P - Hydrant pointer for DBG_CHAN_SE_PREV

        Pointer for the DBG_CHAN_SE_PREV hydrant.

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        05:00 | PTR   | Pointer to the previous I/O value ram for reading contents 
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_CON']='''

    0x04FC:    DBG_CON - Debug count

        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.
        This is a global count of the number of times a write was made to DUT_CONNECT, RLY_CAL, SW_CAL, or IORLY_SE register that caused a relay to open or close while too much current is flowing.
        Each channel monitors the MI and reports to the connect block if the MI value (an average of 8 readings) is greater than 100uA. This is performed for the current ranges: 500mA, 50mA, 5mA, and 500uA. Since the 50uA, 5uA and 500nA ranges are not capable of allowing 100uA, 80% of full range is used as the limit for ranges below 500uA.
        The counter is incremented once per register write, so even if all pins of a segment indicate a hotswitch, CNT is incremented by 1.

        ------+-------+-------------------------------------------------------------------
          Bit | Name  | Description                                                       
        ------+-------+-------------------------------------------------------------------
        31:16 | OC    | Real-time overcurrent status for channels 1 (bit16) to 16 (bit31) 
        ------+-------+-------------------------------------------------------------------
        15:00 | CNT   | Hotswitch counter                                                 
        ------+-------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CON_TIME']='''

    0x04EC:    DBG_CON_TIME - Execution time for last DUT_CONNECT

        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.
        Settle time of gate1 for auto flow gate settle.

        ------+----------+------------------------------
          Bit | Name     | Description                  
        ------+----------+------------------------------
           30 | CON_H_WE |                              
        ------+----------+------------------------------
        29:28 | CON_H    | From last write              
        ------+----------+------------------------------
           27 | CON_L_WE |                              
        ------+----------+------------------------------
           26 | CON_L    | From last write              
        ------+----------+------------------------------
        19:00 | CNT      | Execution count with 1uS LSB 
        ------+----------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_FDAC']='''

    0x05F8:    DBG_FDAC - Debug access: Force DAC

        Debug level control of Force DAC (LTC2664). This is a quad DAC, so four channels (e.g. a bank) are controlled by the same SPI interface. A SPI write is initiated for every write to this register.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+---------+---------------
          Bit | Name    | Description   
        ------+---------+---------------
        23:20 | COMMAND | 4-bit command 
        ------+---------+---------------
        19:16 | ADDRESS | 4-bit address 
        ------+---------+---------------
        15:00 | DATA    | DAC code      
        ------+---------+--------------- 
'''

#################################################################################
registry['help']['reg']['DBG_FDAC_PREV']='''

    0x05F4:    DBG_FDAC_PREV - Debug access: previous SPI transaction for Force DAC

        Debug access to the previous SPI transaction using the scan data output of FDAC intended for daisy chain operation.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+---------+---------------
          Bit | Name    | Description   
        ------+---------+---------------
        23:20 | COMMAND | 4-bit command 
        ------+---------+---------------
        19:16 | ADDRESS | 4-bit address 
        ------+---------+---------------
        15:00 | DATA    | DAC code      
        ------+---------+--------------- 
'''

#################################################################################
registry['help']['reg']['DBG_GATE0']='''

    0x04F0:    DBG_GATE0 - Settle wait time during gate 0

        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.
        Settle time of gate0 for auto flow or any settle required for user's gate off prior (unconditional wait).

        ------+----------+--------------------------------------
          Bit | Name     | Description                          
        ------+----------+--------------------------------------
           31 | ACTIVE   | Was active in last DUT_CONNECT write 
        ------+----------+--------------------------------------
           30 | CON_H_WE |                                      
        ------+----------+--------------------------------------
        29:28 | CON_H    | From last write                      
        ------+----------+--------------------------------------
           27 | CON_L_WE |                                      
        ------+----------+--------------------------------------
           26 | CON_L    | From last write                      
        ------+----------+--------------------------------------
        18:00 | CNT      | Settle count with 1uS LSB            
        ------+----------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_GATE1']='''

    0x04F4:    DBG_GATE1 - Settle wait time during gate 1

        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.
        Settle time of gate1 for auto flow gate settle.

        ------+----------+--------------------------------------
          Bit | Name     | Description                          
        ------+----------+--------------------------------------
           31 | ACTIVE   | Was active in last DUT_CONNECT write 
        ------+----------+--------------------------------------
           30 | CON_H_WE |                                      
        ------+----------+--------------------------------------
        29:28 | CON_H    | From last write                      
        ------+----------+--------------------------------------
           27 | CON_L_WE |                                      
        ------+----------+--------------------------------------
           26 | CON_L    | From last write                      
        ------+----------+--------------------------------------
        18:00 | CNT      | Settle count with 1uS LSB            
        ------+----------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_MEAS_UNF_OVF']='''

    0x02DC:    DBG_MEAS_UNF_OVF - Measure Data OVF UNF status

        This register will provide additional debug information regarding the source of Overflow/Underflow warnings during MV/MI/MVD capture. DIG_CSR.EN[2:0] selects either MV or MI or MVD, MV and MI or MVD and MI capture enable. Pre OVF/UNF indicates a saturation value is detected pre-calibration. OVF/UNF is post calibration saturation. All status bits are sticky until cleared by associated DIG_MV_DATA.OVF_UNF, DIG_MI_DATA.OVF_UNF field or CLR_SAMPLE_CNT.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                                                                               
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:16 | COUNT         | Bottom 16 bits of the sample count when first unf/ovf occurs and will not get updated again until cleared by DIG_MV_DATA.OVF_UNF or DIG_MI_DATA.OVF_UNF or CLR_SAMPLE_CNT 
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | PER_SAMPLE_WE |                                                                                                                                                                           
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | PER_SAMPLE    | Use bit30 of dig_mv/mi_data and DDR capture data as per-sample UNF_OVF data                                                                                               
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        11:06 | MVD_STAT      | Cleared with CLR_SAMPLE_CNT or DIG_MV_DATA.OVF_UNF                                                                                                                        
              |               | (Saturation detected when set)                                                                                                                                            
              |               | [11]  -  MVD Bipolar UNF_OVF  -  (combined unf_ovf from cal engine)                                                                                                       
              |               | [10]  -  MVD Unipolar UNF_OVF  -  (combined unf_ovf from cal engine)                                                                                                      
              |               | [9]  -  MVD Bipolar Pre-OVF                                                                                                                                               
              |               | [8]  -  MVD Unipolar Pre-OVF                                                                                                                                              
              |               | [7]  -  MVD Bipolar Pre-UNF                                                                                                                                               
              |               | [6]  -  MVD Unipolar Pre-UNF                                                                                                                                              
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        05:03 | MI_STAT       | Cleared with CLR_SAMPLE_CNT or DIG_MI_DATA.OVF_UNF                                                                                                                        
              |               | (Saturation detected when set)                                                                                                                                            
              |               | [5]  -  MI UNF_OVF  -  (combined unf_ovf from cal engine)                                                                                                                 
              |               | [4]  -  MI Pre-OVF                                                                                                                                                        
              |               | [3]  -  MI Pre-UNF                                                                                                                                                        
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        02:00 | MV_STAT       | Cleared with CLR_SAMPLE_CNT or DIG_MV_DATA.OVF_UNF                                                                                                                        
              |               | (Saturation detected when set)                                                                                                                                            
              |               | [2]  -  MV UNF_OVF  -  (combined unf_ovf from cal engine)                                                                                                                 
              |               | [1]  -  MV Pre-OVF                                                                                                                                                        
              |               | [0]  -  MV Pre-UNF                                                                                                                                                        
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_MVD_DATA']='''

    0x02E0:    DBG_MVD_DATA - Raw readings from MVD ADC

        Latest raw readings from MVD ADC (LTC2358-18). Chan 16 (resources 28-31) reserved.

        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                     
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | VALID | 1: Data has been updated in last conversion cycle                                                                                                                                                                                               
              |       | 0: Data is stale (this input not enabled in last data read because bit in MVD_ADC_CSR.MVD1/2_ADC_ACT corresponding to this channel is 0) or still at reset value. Since this is raw value, it is not dependent on capture control DIG_CSR.EN[2] 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        17:00 | DATA  | ADC reading for differential voltage                                                                                                                                                                                                            
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_MVD_SSPAN']='''

    0x05EC:    DBG_MVD_SSPAN - MVD ADC SoftSpan settings

        LTC2358-18 ADC range configuration.
        This is used to observe the ADC measure range and channel enable sent to MVD ADC.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY.

        ------+-------+------------------------------------------------------------------
          Bit | Name  | Description                                                      
        ------+-------+------------------------------------------------------------------
        30:28 | SSCH8 | (See SSCH1 description) Reserved for first ADC (resources=0-15). 
        ------+-------+------------------------------------------------------------------
        26:24 | SSCH7 | (See SSCH1 description)                                          
        ------+-------+------------------------------------------------------------------
        22:20 | SSCH6 | (See SSCH1 description)                                          
        ------+-------+------------------------------------------------------------------
        18:16 | SSCH5 | (See SSCH1 description)                                          
        ------+-------+------------------------------------------------------------------
        14:12 | SSCH4 | (See SSCH1 description)                                          
        ------+-------+------------------------------------------------------------------
        10:08 | SSCH3 | (See SSCH1 description)                                          
        ------+-------+------------------------------------------------------------------
        06:04 | SSCH2 | (See SSCH1 description)                                          
        ------+-------+------------------------------------------------------------------
        02:00 | SSCH1 | SoftSpan Configuration                                           
              |       | 000  -  Channel Disabled                                         
              |       | 001  -  0V-3.125V                                                
              |       | 010  -  _+/-3.052V                                               
              |       | 011  -  +/-3.125V                                                
              |       | 100  -  0V to 6.104V                                             
              |       | 101  -  0V to 6.25V                                              
              |       | 110  -  +/-6.104V                                                
              |       | 111 -  Full Range (+/- 6.25v)                                    
        ------+-------+------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_PA_RNG']='''

    0x02FC:    DBG_PA_RNG - Debug level control of current range + PA pdwn/ocflg

        Debug level control of source/measure current range (source follows measure range), FV 10x Range and PA overcurrent bits (all control signals directly output from the VIC or input to VIC for each channel). This should only be used by HW and DCV.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                                                                                                                                                     
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | RNG_BUSY   | Range update not applied, since FCM is busy waiting to apply range change.                                                                                                                                                                      
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | PA_OCFLG_L | Overcurrent Flag. 0=over current flag active                                                                                                                                                                                                    
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | FV_HRNG_WE |                                                                                                                                                                                                                                                 
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | FV_HRNG    | Enable FV 1x vs 10x range.                                                                                                                                                                                                                      
              |            | 1: 10x FV range (if SoftSpan is +/-10V, then this is +/-100V range)                                                                                                                                                                             
              |            | 0: 1x FV range                                                                                                                                                                                                                                  
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | IRANGE_WE  |                                                                                                                                                                                                                                                 
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        02:00 | IRANGE     | Current range. Note this encoding is not the same as the register to support SW API implementations in FCM_CSR. This matches the actual hardware implementation and will reflect the state of the switch selection when selected using FCM_CSR. 
              |            | 0:   500nA                                                                                                                                                                                                                                      
              |            | 1:   5uA                                                                                                                                                                                                                                        
              |            | 2:   50uA                                                                                                                                                                                                                                       
              |            | 3:   500uA                                                                                                                                                                                                                                      
              |            | 7:   5mA                                                                                                                                                                                                                                        
              |            | 6:   50mA                                                                                                                                                                                                                                       
              |            | 5:   500mA                                                                                                                                                                                                                                      
              |            | 4:   Reserved                                                                                                                                                                                                                                   
        ------+------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_PEND_RANGE']='''

    0x02E8:    DBG_PEND_RANGE - Debug visibility into pending range/mode change

        Provide visibility into internal state when range changes are pending either the power calculation or the relevant REF values that need to be updated as a pair.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+-------------+--------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                      
        ------+-------------+--------------------------------------------------------------------------------------------------
           31 | RNG_BUSY    | Range update not applied, since FCM is busy waiting to apply range change.                       
        ------+-------------+--------------------------------------------------------------------------------------------------
           07 | FV_RNG_PEND | FV_RNG write is pending power calculation or FV_REF update                                       
        ------+-------------+--------------------------------------------------------------------------------------------------
        06:04 | FV_RNG      | Last attempted write, even if the power calculation failed to allow update                       
        ------+-------------+--------------------------------------------------------------------------------------------------
           03 | IRNG_PEND   | IRNG write is pending power calculation or FI_REF (when in FI mode) or ICL_REF (when in FV mode) 
        ------+-------------+--------------------------------------------------------------------------------------------------
        02:00 | IRNG        | Last attempted write, even if the power calculation failed to allow update                       
        ------+-------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_POWER_CHK']='''

    0x02EC:    DBG_POWER_CHK - Debug access to calculated power

        This register can be read to get the most recent power calculation result for the channel.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+-------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
        ------+-------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | OVERPOWER   | Overpower error for last power calculation for which a register write was dropped. This could be Overcurrent for exceeding 20mA with RAIL_REF.EN100==1, CHK1_POWER or CHK2_POWER violation.                                                                                                                                                                                                                                                                                                                                                                                                                                                          
        ------+-------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | CHECK2_FAIL | Check2 from Table 7 of IS failed power check, corresponding to CHK1_POWER. Only updated when OVERPOWER is clear.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     
        ------+-------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | CHECK1_FAIL | Check1 from Table 7 of IS failed power check, corresponding to CHK2_POWER. Only updated when OVERPOWER is clear.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     
        ------+-------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | OVERCURRENT | This indicates that the overpower failure was due to too much current or the 500mA range is requested for EN100=1, and is independent of the CHK1 or CHK2 POWER below. Only updated when OVERPOWER is clear.                                                                                                                                                                                                                                                                                                                                                                                                                                         
        ------+-------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        27:14 | CHK2_POWER  | Except that this is the second check, per column `Check 2' of Table 7 of IS, same behavior as CHK1_POWER                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             
        ------+-------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        13:00 | CHK1_POWER  | The calculated active power for the latest register write that updates force mode, value, clamp, rail, or range. This is the first check, per column `Check 1' of Table 7 of IS. This value will not be updated once an overpower calculation has been made. Once OVERPOWER has been cleared, update of CHK1_POWER will resume on next SW register write. On multi-resource write, some channels may drop the write (when violating) and others that do not violate would have no OVERPOWER set. SW can use this active power field and combine with DBG_QUIESCENT to compare the computations made in SW vs FW for each component of channel power. 
        ------+-------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_PULSE']='''

    0x02D0:    DBG_PULSE - Pulse power debug info

        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR FW DEBUG ONLY  -  NOT FOR SOFTWARE USE.
        Allow visibility to pulse status. Simple countdown timer with 2us LSB for phase 1, but depending on characterization done by HW, may have other meaning in phase 2, such as joules. Thus the final unit and LSB are TBD until phase 2.

        ------+-------+-----------------------
          Bit | Name  | Description           
        ------+-------+-----------------------
        31:00 | VAL   | Status of pulse power 
        ------+-------+----------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_QUIESCENT']='''

    0x03F4:    DBG_QUIESCENT - Quiescent power per channel in bank

        Total power (CH_MAX.POWER) - Quiescent power calculation for next rail setting (while determining if new rail values are acceptable for each channel) or current setting (after rail setting passed power checks for each channel). This is the remaining power limit given to each channel in a bank to compare against when calculating channel active power. This will contain the most recent calculation, not necessarily the value in use by the channel. If the last calculated power after setting the rail was acceptable, this represents the limit the channels are using for power checks. If the last attempt to set the rails failed due to an overpower error, the channels will still be given the previously good power limit while this indicates the failed power limit.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR FW/HW DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+--------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               
        ------+--------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        23:12 | CH_ALLOW_PWR | Total allowed after subtracting quiescent power (last value that passed power check for the bank)                                                                                                                                                                                                                                                                                                                                                                                                                         
        ------+--------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        11:00 | POWER_CHK    | Total allowed after subtracting quiescent power for bank. Value used for latest power check by a channel. This is temporary value used for all banks. Once a bank fails due to channel overpower, the remaining banks are not checked. For example, after allpin write of RAIL_REF, if bank 2 fails, the write is aborted and banks 3/4 are skipped. If reading right after a failed power check, this has the limit that was used on the bank that failed the power check, since once a bank fails the rest are skipped. 
        ------+--------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_RAIL_DAC']='''

    0x03F8:    DBG_RAIL_DAC - Debug access: RAIL DAC

        Provide ability to generate write commands with DAC 24bit SPI writes to quad DAC. Every write to this register will initiate a SPI write using the contents of the CMD/ADDR/DATA for the write. Even though both DAC correspond to all resources (one output per bank), resources 0-7 are mapped to the positive DAC and resources 8-15 are mapped to the negative DAC.  Reading will return 0 for all fields and will not initiate a SPI read. Use the DBG_RAIL_DAC_PREV register to get either the daisy-chain (when DAC CMD 0x8 given with DATA[0]=1) or output register read data (when DAC CMD 0x9 given with ADDR for exactly one DAC, followed by noop CMD 0x0).
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG/DCV ONLY  -  NOT FOR SOFTWARE USE.

        ------+-------+-------------------------------------------------------------
          Bit | Name  | Description                                                 
        ------+-------+-------------------------------------------------------------
        23:20 | CMD   | Command Field.                                              
        ------+-------+-------------------------------------------------------------
        19:16 | ADDR  | Address Field.                                              
        ------+-------+-------------------------------------------------------------
        15:00 | DATA  | Data Field. Bits are don't care for output register values. 
              |       | Control bits - 1:0                                          
        ------+-------+------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_RAIL_DAC_PREV']='''

    0x03FC:    DBG_RAIL_DAC_PREV - Debug: Previous SPI write

        Debug access to the previous SPI transaction using the scan data output of rail DAC intended for register readback and daisy chain operation. Even though both DAC correspond to all resources (one output per bank), resources 0-7 are mapped to the positive DAC and resources 8..15 are mapped to the negative DAC.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG/CAL ONLY  -  NOT FOR SOFTWARE USE.

        ------+-------+--------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                          
        ------+-------+--------------------------------------------------------------------------------------
        23:20 | CMD   | Field description.                                                                   
        ------+-------+--------------------------------------------------------------------------------------
        19:16 | ADDR  | Field description.                                                                   
        ------+-------+--------------------------------------------------------------------------------------
        15:00 | DATA  | Field description. Bits are don't care for readback data, but valid for daisy-chain. 
              |       | Control bits - 1:0                                                                   
        ------+-------+-------------------------------------------------------------------------------------- 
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
registry['help']['reg']['DBG_RSRC']='''

    0x04F8:    DBG_RSRC - Resource vector for last DUT_CONNECT write

        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.
        Resource vector for last write to DUT_CONNECT

        ------+-------+--------------------------------------------------------
          Bit | Name  | Description                                            
        ------+-------+--------------------------------------------------------
        31:00 | RSRC  | Resource vector, e.g. chan0 bits 1 is `b' and 0 is `a' 
        ------+-------+-------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_SCRATCH']='''

    0x02E4:    DBG_SCRATCH - Scratch register for SW Sim use

        This register is only defined for SW Simulation purposes and is not implemented in FW.

        ------+-------+----------------------------------
          Bit | Name  | Description                      
        ------+-------+----------------------------------
        31:00 | VAL   | Scratch value for use in SW SIM. 
        ------+-------+---------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_SETTLE']='''

    0x02D8:    DBG_SETTLE - Basic+Active Settle Timer Actual

        Measures the time between the loading of a DAC output or update of a switch (including basic delay) to when active settle is complete. Max value is ST_TIMEOUT (if settle times out). The best case settle time for VAL is ACT_SETTLE.VAL+basic delay and any noise windows where the output is not settled is added onto this number. The maximum value would be ST_TIMEOUT + basic delay. This VAL will never be less than the ACT_SETTLE, and is expected to be significantly more. For a gate off LoZ, the entire time the output is transitioning to 0V depends on seven factors (as noted in HW Concept). During that whole time, both the basic delay and the windows where the measured values lead to more time taken to settle.
        Note that since many of the basic delays are 1us long, this settle value will measure delays internally using a 1us LSB and round the resulting value to the nearest 4us LSB.

        ------+-------+---------------------
          Bit | Name  | Description         
        ------+-------+---------------------
        31:00 | VAL   | 4us LSB settle time 
        ------+-------+--------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_SETTLE_MODE_ERR']='''

    0x02D4:    DBG_SETTLE_MODE_ERR - DBG_SETTLE saved when mode error deasserted

        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR FW DEBUG ONLY  -  NOT FOR SOFTWARE USE.
        Capture DBG_SETTLE value at time that clamps deassert and mode error ends. This will be the same as DBG_SETTLE if mode error active until timeout.

        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        31:00 | VAL   | 4uS Count    
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['DBG_SETTLE_PREV']='''

    0x02CC:    DBG_SETTLE_PREV - Basic+Active Settle Timer Prior

        The DBG_SETTLE from the prior active settle. This is only updated when a new active settle starts after active settle is idle.

        ------+-------+---------------------
          Bit | Name  | Description         
        ------+-------+---------------------
        31:00 | VAL   | 4us LSB settle time 
        ------+-------+--------------------- 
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

    0x0A14:    DDRDAT - External Memory data read hydrant (Measurements and future FRW)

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

    0x0A18:    DDRDAT_P - External memory DDRDAT hydrant pointer.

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

    0x0A00:    DDR_BIST_CSR - BIST engine control and status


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

    0x0A04:    DDR_BIST_DPTH - Size of BIST operation in bytes


        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                               
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        27:00 | DEPTH | The value of this register determines how much of the memory to run the BIST against, in number of bytes, starting from address zero. To test the entire memory (128Mbytes), the reset value should be used.  (lower 3 bits are ignored, tied to zero, since all SDRAM access is 8 bytes) 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_BIST_EADR']='''

    0x0A08:    DDR_BIST_EADR - Error address for the last BIST operation


        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------
        27:00 | ADDR  | The address of the first error detected by the BIST engine, if any. This register is valid only when the error bit in DDR_BIST_CSR is set. 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_BIST_EDAT']='''

    0x0A0C:    DDR_BIST_EDAT - Erroneous data for the last BIST operation

        Hydrant register for the 64 bits in the ram interface.

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | BITS  | A value of one for any bit indicates a compare failure with the expected value. A value of zero indicates a good bit. This register is valid only when the error bit in DDR_BIST_CSR is set. 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_CH_OFFSET']='''

    0x0A1C:    DDR_CH_OFFSET - Offset between channels in DDR capture memory

        Offset in 32-bit aligned addresses between per channel capture data. This is used by the capture storage within the FPGA and when reading the DDRDAT hydrant with the RDSIZE register VAL field to limit the number of samples per channel. Changes to this register value will only take effect when DIG_CSR.CLR_SAMPLE_CNT is written to 1.

        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                             
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        24:00 | OFFSET | Address offset for measurement data storage between channels. The two values expected for normal operation is 1.7Msamples for MAX capture memory allocation (0x1B8000) and 1Msamples for MIN (0x100000) 
        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_CH_P']='''

    0x0A20:    DDR_CH_P - Current per channel pointer for DDR capture

        DDR_CH_P is the current location in DDRDAT for each channel's capture. This will be based on the DDR_CH_OFFSET (e.g. DDR_CH_OFFSET*rsrc/2) when clearing the channel sample count or will have the pointer value for the current location in DDRDAT for the channel after some capture data has been saved to memory.

        ------+-------+--------------------------------------------------------------------------
          Bit | Name  | Description                                                              
        ------+-------+--------------------------------------------------------------------------
        24:00 | ADR   | Current address in DDRDAT for saving the next word of header, MV, or MI. 
        ------+-------+-------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_AVG']='''

    0x0238:    DIG_AVG - Digitize averaging control

        Per resource register controlling digitizing capture averaging.

        ------+-------+----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------
        11:00 | COUNT | Number of readings per sample. This is zero based, so 0=1 reading per sample and 0xFFF=4096. 
        ------+-------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_CSR']='''

    0x022C:    DIG_CSR - Digitize control

        Per resource register controlling digitizing of voltage and current, including differential. Note (TBD) need trigger to arm, and cpu to trigger for capture.

        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | CLR_SAMPLE_CNT | Clear sample count for this channel if written with 1. Always reads back 0. Will also reset the channel's capture memory pointer to the beginning of that channel's memory (DDR_CH_OFFSET*rsrc/2). Clearing the sample count must only be done when CAPTURE_BSY is 0, even if clearing after an EN=0 abort of an active capture. Clearing while busy can have indeterminate results. Clearing the sample count will clear the OVF_UNF flags in DIG_MV_DATA and DIG_MI_DATA and the SAMPLE_CNT.DIG_TR_ERR. 
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | ARM_WE         |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | ARM            | Enable capture with next trigger TR, resets automatically after COUNT samples.                                                                                                                                                                                                                                                                                                                                                                                                                            
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | EN_WE          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        27:25 | EN             | Enable capture of digitized measurements:                                                                                                                                                                                                                                                                                                                                                                                                                                                                 
              |                | 000: No capture enabled / Abort active capture                                                                                                                                                                                                                                                                                                                                                                                                                                                            
              |                | *11: Capture Voltage and Current, differential enable ignored (readback 0)                                                                                                                                                                                                                                                                                                                                                                                                                                
              |                | *10: Capture just Voltage, differential ignored                                                                                                                                                                                                                                                                                                                                                                                                                                                           
              |                | *01: Capture Current, and optionally differential                                                                                                                                                                                                                                                                                                                                                                                                                                                         
              |                | 10*: Capture differential (reserved with readback of 0 on channel 16). Capture of current optional.                                                                                                                                                                                                                                                                                                                                                                                                       
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | TR_WE          | WE [23:20]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | TRE            | Trigger enable                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            
              |                | 1: Use trigger TR to start capture of COUNT samples with DIG_START.DLY determining first sample and DIG_STEP.DLY between readings                                                                                                                                                                                                                                                                                                                                                                         
              |                | 0: Start capture DIG_START.DLY from when TRE is written if ARM already enabled or as soon as ARM is enabled if updated separately)                                                                                                                                                                                                                                                                                                                                                                        
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        22:20 | TR             | Trigger number for user event bus trigger used to advance to next capture specified by EN.                                                                                                                                                                                                                                                                                                                                                                                                                
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | COUNT_WE       |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        17:00 | COUNT          | Number of samples (each sample includes DIG_AVG.COUNT readings). Zero for COUNT means 2^18 samples. The count specifies the number of enabled samples. For example, 10 for EN=1 is 10 MI samples and for EN=3 is 10 MV/MI pairs.                                                                                                                                                                                                                                                                          
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_ID']='''

    0x0248:    DIG_ID - Identifier for capture header of CPU armed captures

        Per resource register specifying the 20bit id used in the capture header (See Figure 14).

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------
        19:00 | ID    | Identifier for capture when arming via CPU write (sequencer initiated captures will use the row instruction pointer of the DIG instruction). 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_MI_DATA']='''

    0x0240:    DIG_MI_DATA - Digitized current data, calibrated and accumulated

        Per resource register for measured current after calibration and accumulation.
        The contents of this register is not affected by ganging. Regardless of whether the channel is unganged, a gang master or gang slave, the DATA field will contain just the accumulated, calibrated readings for this channel. Since measure current is twos complement and not inverted, output values for positive saturation (OVF) is 0x7FFF and negative saturation (UNF) is 0x7FFF8000. Before cal, if a measured value is at the max/min values, OVF_UNF is set, regardless of what the final corrected value will be. Max ref input value (indicating ADC saturation) MI=0x7FFF and min ref input value (indicating ADC saturation) MI=0x7FFF8000. Post calibration OVF_UNF is only set when the value exceeds these max/min after calibration has been applied.
        OVF_UNF is set whenever an MI capture value has saturated (a range error). This can be because the ADC value was the maximum or minimum value from the ADC (e.g. MI returning 0x7FFF). Only samples that are processed by the capture engine while DIG_CSR.ARM is active will cause OVF_UNF to get set. This reflects all samples processed, including those that are not captured to memory. For example, if averaging is off and DIG_STEP.DLY=450, then 9 MI will be dropped and one will be saved to memory, but all 10 will be evaluated for the setting of OVF_UNF.

        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                      
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | OVF_UNF | Value(s) saturated negative or positive before (even if cal_bypass=1) or during 3rd order cal when DIG_CSR.EN is active. This is also reset to 0 when CLR_SAMPLE_CNT is written. 
              |         | Control bits - 0                                                                                                                                                                 
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        30:00 | DATA    | Accumulated, post-calibration (if FCM_CSR.CAL_BYPASS=0) value.                                                                                                                   
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_MV_DATA']='''

    0x023C:    DIG_MV_DATA - Digitized single ended or differential voltage data, calibrated and accumulated

        Per resource register for measured (single-ended and differential) voltage after calibration and accumulation.
        The content of this register is not affected by ganging. Regardless of whether the channel is unganged, a gang master or gang slave, the DATA field will contain just the accumulated, calibrated readings for this channel. Since measure voltage is twos complement and inverted, positive saturation (OVF) is 0x7FFF8000 for MV and 0x7FFE0000 for MVD. Output values for negative saturation (UNF) is 0x7FFF for MV and 0x1FFFF for MVD. Before cal, if a measured value is at the max/min values, OVF_UNF is set, regardless of what the final corrected value will be. Max ref input value (indicating ADC saturation) MV=0x7FFF, MVD +/- 3or6V=0x1FFFF or Unipolar unsigned 3and6V ranges=0x3FFFF and min ref input value (indicating ADC saturation) MV=0x7FFF8000, MVD +/- 3or6V =0x7FFE0000 or Unipolar unsigned 3and6V ranges=0x0. Post calibration OVF_UNF is only set when the value exceeds these max/min after calibration has been applied.
        OVF_UNF is set whenever an MV capture value (MV or MVD, based on DIG_CSR.EN) has saturated (a range error). This can be because the ADC value was the maximum or minimum value from the ADC (e.g. MVD returning 0x1FFFF on bipolar range). Only samples that are processed by the capture engine while DIG_CSR.ARM is active will cause OVF_UNF to get set. This reflects all samples processed, including those that are not captured to memory. For example, if averaging is off and DIG_STEP.DLY=450, then 9 MV will be dropped and one will be saved to memory, but all 10 will be evaluated for the setting of OVF_UNF.

        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                       
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | OVF_UNF | Value(s) saturated negative or positive before (even if cal_bypass=1) or during 3rd order cal when DIG_CSR.EN or DIG_CSR.EN[1] is active. This is also reset to 0 when CLR_SAMPLE_CNT is written. 
              |         | Control bits - 2                                                                                                                                                                                  
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        30:00 | DATA    | Accumulated, post-calibration (if FCM_CSR.CAL_BYPASS=0) value. MU3V (unipolar 3V range), M3V, and M6V are MVD (differential) ranges. The others are for MV (single-ended channel ADC).            
        ------+---------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_START']='''

    0x0230:    DIG_START - Digitize start delay

        Per resource register controlling digitizing start delay. This is a signed delay ranging from -512us to 0s, with 10ns LSB. This is used for event trigger (e.g. DIG_CSR.TRE==1) based captures.

        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                       
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        17:00 | DLY   | LSB for DLY is 10nS. Signed delay for start allows for negative delay. Any negative delay beyond the max negative delay will saturate. Fractional DLY is accumulated for the intra reading delays (DIG_STEP.DLY). 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_STEP']='''

    0x0234:    DIG_STEP - Digitize step delay

        Per resource register controlling digitize step delay. This is the delay between samples (see Figure 15) and not the delay between readings when averaging. This delay is used from the first reading of the first sample to the first reading of the next sample. SW is required to ensure that this delay is long enough to accommodate as many averages as specified by the user, since FW will only enforce the minimum distance between starts. For example, an attempt to average 8 MV readings per sample, but specify DLY of 30uS is an error SW should report to the user since at the max sample rate for MV readings it will take 40uS to accumulate all 8.
        Examples:
        EN=2, AVG=0: DLY minimum is 0 (can capture at 500ns sample rate)
        EN=1, AVG=1: DLY minimum is 50 (1uS required since two readings required per sample)
        EN=4, AVG=0: DLY minimum is 450 (200ksps rate for MVD requires 5uS)
        EN=4, AVG=1: DLY minimum is 950 (200ksps rate for MVD requires 10uS)
        STEP field is used to differentiate between external triggers that are used for start vs step triggering (see Figure 15).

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
registry['help']['reg']['DUT_CONNECT']='''

    0x0404:    DUT_CONNECT - High level connection controls

        API-centric per channel connect register. Writes to this register will be processed in order. Once a write completes processing, the next one will start (writes are not dropped when busy). To have minimal delay between connect calls (e.g. two writes to update CON_H), the channel should either be gated off or switch mode should be AUTO. The user can use VI.Wait(), which will cause SW to wait for the global timer busy to deassert.
        The CAL IORLY_SE and FCM DBG_CHAN_SE registers are used to directly control the relays and switches which provide the connect/disconnect capability, and should only be used for debug or DCV purposes. Only fields controlled by KELVIN_WE in DBG_CHAN_SE contribute to setting the UPD_INV read value or will be updated by writing UPD_INV=1.  When the CAL IORLY_SE register is written, the state of the DUT_CONNECT register may become stale/invalid, and the UPD_INV bit reflects that condition.  Writing the UPD_INV bit causes the relays and photoMOS in CAL IORLY_SE and FCM DBG_CHAN_SE to become consistent with the state of the DUT_CONNECT register. The update sequence for the debug registers and UPD_INV after writing UPD_INV=1 is complete once CON_BSY is deasserted. UPD_INV has precedence over all other fields (gate or con_h/l changes will be ignored when UPD_INV=1). Note that once SW/DCV invalidates the CON_H/CON_L state by directly accessing the debug registers, FW expects a write to UPD_INV=1 before resuming normal CON_H/CON_L updates to prevent HW damage.
        Single resource updates of the CON_H will disconnect any other resource and switch the connection to the new resource. If a resource (per channel) is written to disconnect in CON_H, then that resource (e.g. A, B) will be disconnected. There is no separate instrument HF/HS to connect/disconnect.
        If a new state is requested when the status shows it is invalid, the connect FSM will follow the normal process of transitioning from the previous known state to the requested state, regardless of whether this is a valid or safe state transition. DCV must put relays and switches in safe state for transition before requesting mode change.
        Ganged slave channels are not allowed to gate off LoZ. Attempting to set GATE=0 with GATE_MODE=0 will result in the write command for that channel getting dropped. This allows writing a group that includes master and all slaves to ON/OFF_LoZ/OFF_HiZ in order to get the desired behavior rather than some requiring group writes and others master writes.
        Kelvin test switch enables only affect the state of the local kelvin switches (HS_LCL, LS_GND, HS_LS) when connected remote (CON_H=2 / CON_L=1). Specifically, enabling kelvin test for hs_lcl is only dependent on CON_H=2, enabling kelvin test for ls_gnd is only dependent on CON_L=1, and hs_ls is dependent on either CON_H=2 or CON_L=1. For example, once CON_L=0 (local), the setting of bit 11 for kelvin test enable is irrelevant to the state of either local (ls_gnd) or remote kelvin (LS). Setting the enables before entering remote connection will have no effect on local kelvin switches until connecting remote, at which time the normal state will be modified. If the channel is already connected remote, enabling/disabling the kelvin test will cause changes only to the local kelvin switches so settle times are shorter. HS_LS,  HS_LCL, and LS_GND are individually controlled by the 3bit values for KELVIN_TEST_EN.

        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name              | Description                                                                                                                                                                                                                                                                                    
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | UPD_INV           | Read this bit to determine if the current state of this register may be invalid due to writes to the CAL IORLY_SE register. Although the register is per-resource, the status and update is global, so reading or writing the value will update all, regardless of which resource is selected. 
              |                   | Note: writing UPD_INV while kelvin test is active (CON_H=2, CON_L=1, KELVIN_TEST_EN!=0) is not supported and results are indeterminate.                                                                                                                                                        
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | KELVIN_TEST_EN_WE |                                                                                                                                                                                                                                                                                                
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        13:11 | KELVIN_TEST_EN    | Kelvin Test Enable                                                                                                                                                                                                                                                                             
              |                   | Note: Only affects connections when either CON_H=2 or CON_L=1                                                                                                                                                                                                                                  
              |                   | Bit 13: HS_LS 1=switch closed (only if CON_H=2 or CON_L=1), 0=switch open                                                                                                                                                                                                                      
              |                   | Bit 12: HS_LCL 1=switch closed (only if CON_H=2), 0=switch open                                                                                                                                                                                                                                
              |                   | Bit 11: LS_GND 1=switch closed (only if CON_L=1), 0=switch open                                                                                                                                                                                                                                
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | MODE_WE           |                                                                                                                                                                                                                                                                                                
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | MODE              | Switching Mode                                                                                                                                                                                                                                                                                 
              |                   | 0: AUTO  -  Gate off per GATE when changing connections                                                                                                                                                                                                                                        
              |                   | 1: HOT  -  Change connections without entering gate off mode, expecting user to ensure relays are not damaged                                                                                                                                                                                  
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | GATE_MODE_WE      |                                                                                                                                                                                                                                                                                                
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | GATE_MODE         | Gate control (Write to this field if either CON_H or CON_L is written will be ignored). Will be cleared to 0 immediately on LB_PRESENT deassertion and cannot be written to 1 until LB_PRESENT_ERR has been cleared.                                                                           
              |                   | 0: LoZ Mode when gated off                                                                                                                                                                                                                                                                     
              |                   | 1: HiZ Mode when gated off                                                                                                                                                                                                                                                                     
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | GATE_WE           |                                                                                                                                                                                                                                                                                                
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | GATE              | Gate control (Write to this field if either CON_H or CON_L is written will be ignored). Will be cleared to 0 immediately on LB_PRESENT deassertion and cannot be written to 1 until LB_PRESENT_ERR has been cleared.                                                                           
              |                   | 0: Gate off                                                                                                                                                                                                                                                                                    
              |                   | 1: Gate on                                                                                                                                                                                                                                                                                     
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | CON_H_WE          |                                                                                                                                                                                                                                                                                                
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        03:02 | CON_H             | Connection control for High Sense and High Force (register update ignored if both A and B resources are written for anything but Disconnect)                                                                                                                                                   
              |                   | 0:   Disconnect  -  Open resource's (A/B) HS/HF connections                                                                                                                                                                                                                                    
              |                   | 1:   Local (Drive DUT with local Kelvin)                                                                                                                                                                                                                                                       
              |                   | 2:   Remote (Drive DUT with remote Kelvin)                                                                                                                                                                                                                                                     
              |                   | 3:   VM mode (Disconnected HF, FI=0 with remote Kelvin)                                                                                                                                                                                                                                        
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | CON_L_WE          |                                                                                                                                                                                                                                                                                                
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | CON_L             | Connection control for Low Sense                                                                                                                                                                                                                                                               
              |                   | 0:   Local                                                                                                                                                                                                                                                                                     
              |                   | 1:   Remote                                                                                                                                                                                                                                                                                    
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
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


        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | ALGN_EN | Alignment enable - write a one to force the slave event rx alignment based on event(1) that should be sent after this enable is set. Reads 1 until event (1 ) is detected. 
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | FRC_WE  | WE [29:23]                                                                                                                                                                 
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | FRC     | Force data on to the 6 ddr data bits to CPIn                                                                                                                               
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        28:23 | XDAT    | If FRC then read/write 6 bits of ddr data to slave                                                                                                                         
              |         | If !FRC then read of 6 bits of ddr data from slave                                                                                                                         
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        21:20 | FAIL    | Readback of the last Fail events received from the CPIn, fast rate only                                                                                                    
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        19:16 | OPC     | Read back of the last Opcode event received from the CPIn, fast rate only                                                                                                  
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:08 | OPR     | Read back of the last Opcode event operand received from the CPIn, fast rate only                                                                                          
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | EV      | Read back of the user events received from CPIn                                                                                                                            
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['FCM_CSR']='''

    0x0200:    FCM_CSR - Modes and controls

        Control modes of the channel. These are all normally controlled by the sequence but can be set by the CPU when the sequencer is idle.
        Per resource register controlling range used for FI/FV mode and ranges for force/capture. Current measure range is controlled by the same IRNG used for forcing. FV_RNG is used for force voltage (independent of MV_RNG) and voltage clamps do not use a range (LSB is fixed).
        Note: The override of BW for ganging, mode changes to FV, or gating off LoZ is temporary, leaving the BW field readback unchanged.  The actual switch controls will be restored to the value in BW field once ganging disabled, gated back on into FI mode or put into gate off HiZ.

        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                                                                                                                                                                                          
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | TMR_BSY       | Channel settle timer (busy immediate after relevant reg write until basic and active timers are complete, as defined by entries in Table 7 listed with FCM in the first column)                                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | BW_WE         |                                                                                                                                                                                                                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        26:24 | BW            | Bandwidth selection                                                                                                                                                                                                                                                                  
              |               | 0: 5kHz                                                                                                                                                                                                                                                                              
              |               | 1: 10kHz                                                                                                                                                                                                                                                                             
              |               | 2: 20kHz                                                                                                                                                                                                                                                                             
              |               | 3: 40kHz                                                                                                                                                                                                                                                                             
              |               | 4: 80kHz                                                                                                                                                                                                                                                                             
              |               | 5: 160kHz (This is the maximum allowed value for FV_MODE=1 or Gate OFF_LoZ)                                                                                                                                                                                                          
              |               | 6: 320kHz (If FV_MODE=1 or Gate OFF LoZ, FW will override switch controls to 160kHz, although 6 can be read back by SW)                                                                                                                                                              
              |               | 7: 640kHz (If FV_MODE=1 or Gate OFF LoZ, FW will override switch controls to 160kHz, although 7 can be read back by SW)                                                                                                                                                              
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | CAL_BYPASS_WE |                                                                                                                                                                                                                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | CAL_BYPASS    | Bypass calibration of force, clamp, and measure. Force values in FV_REF/FI_REF are written to the DAC with inversion and offset to convert from 2's complement to straight binary (add 0x8000). ADC readings are saved without modification for MI, but inverted for MV.             
              |               | Note: Cal must be bypassed any time coefficients are loaded into the hydrant. Since read/write of the COEFF_CAL have priority over coefficient usage for correction, automatic updates for ICL (FV mode) or FI (FI mode) have indeterminate results that can affect all corrections. 
              |               | 0: Use cal factors to perform 3rd order calibration of force DAC write values and ADC readings for MV/MI/MVD                                                                                                                                                                         
              |               | 1: (default until cal implemented) Write FV_REF/FI_REF unchanged to FV_CAL/FI_CAL, which is used as DAC code and capture unaltered ADC readings.                                                                                                                                     
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | GANG_WE       |                                                                                                                                                                                                                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        20:19 | GANG          | FV ganging master (only enabled when master channel in FV and current channel in FI mode) to support ganging Options A, B, and C:                                                                                                                                                    
              |               | 0: Ganging disabled or channel is the master                                                                                                                                                                                                                                         
              |               | 1: Slave of ch1 in bank for bank ch2, ch3, and ch4 (ganging Options A and B)                                                                                                                                                                                                         
              |               | 2: Reserved (attempt to write will be ignored)                                                                                                                                                                                                                                       
              |               | 3: Slave of ch3 in bank for bank ch4 (ganging Option C)                                                                                                                                                                                                                              
              |               | The following settings are not for SW (HW/FW debug only):                                                                                                                                                                                                                            
              |               | 1: Slave of ch2 in bank for bank ch1                                                                                                                                                                                                                                                 
              |               | 3: Slave of ch4 in bank for ch1, ch2, and ch3 in bank                                                                                                                                                                                                                                
              |               | Note: Writes to set GANG!=0 will be dropped by any channel where FV_MODE!=0 or gated off LoZ (DUT_CONNECT GATE=0, GATE_MODE=0).                                                                                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | AMC_WE        |                                                                                                                                                                                                                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | AMC           | Ammeter Compensation                                                                                                                                                                                                                                                                 
              |               | 0: Ammeter compensation off                                                                                                                                                                                                                                                          
              |               | 1: Ammeter compensation on                                                                                                                                                                                                                                                           
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | FV_RNG_WE     |                                                                                                                                                                                                                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:13 | FV_RNG        | 0: Reserved (attempt to write ignored)                                                                                                                                                                                                                                               
              |               | 1:   2.5V  (+/-2.5V)                                                                                                                                                                                                                                                                 
              |               | 2:   5V     (+/-5V)                                                                                                                                                                                                                                                                  
              |               | 3:   10V   (+/-10V)                                                                                                                                                                                                                                                                  
              |               | 4:   25V   (+/-25V)                                                                                                                                                                                                                                                                  
              |               | 5:   50V   (-45V to +50V)                                                                                                                                                                                                                                                            
              |               | 6:   100V (-45V to +100V)                                                                                                                                                                                                                                                            
              |               | 7: Reserved (attempt to write ignored)                                                                                                                                                                                                                                               
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | MVD_RNG_WE    |                                                                                                                                                                                                                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        11:10 | MVD_RNG       | Differential measure voltage range (chan 16, rsrc 30,31 reserved)                                                                                                                                                                                                                    
              |               | 0:   U3V (Unipolar 0V to +3V)                                                                                                                                                                                                                                                        
              |               | 1:   3V  (+/-3V)                                                                                                                                                                                                                                                                     
              |               | 2:   6V     (+/-6V)                                                                                                                                                                                                                                                                  
              |               | 3:   U6V (Unipolar 0V to +6V) for HW testing (not SW POR yet)                                                                                                                                                                                                                        
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | MV_RNG_WE     |                                                                                                                                                                                                                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        08:06 | MV_RNG        | 0:   1.25V(+/-1.25V)                                                                                                                                                                                                                                                                 
              |               | 1:   2.5V  (+/-2.5V)                                                                                                                                                                                                                                                                 
              |               | 2:   5V     (+/-5V)                                                                                                                                                                                                                                                                  
              |               | 3:   10V   (+/-10V)                                                                                                                                                                                                                                                                  
              |               | 4:   25V   (+/-25V)                                                                                                                                                                                                                                                                  
              |               | 5:   50V   (-45V to +50V)                                                                                                                                                                                                                                                            
              |               | 6:   100V (-45V to +100V)                                                                                                                                                                                                                                                            
              |               | 7: Reserved (attempt to write ignored)                                                                                                                                                                                                                                               
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | IRNG_WE       |                                                                                                                                                                                                                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        04:02 | IRNG          | Current range for FI, Iclamp, and MI                                                                                                                                                                                                                                                 
              |               | 0:   500nA                                                                                                                                                                                                                                                                           
              |               | 1:   5uA                                                                                                                                                                                                                                                                             
              |               | 2:   50uA                                                                                                                                                                                                                                                                            
              |               | 3:   500uA                                                                                                                                                                                                                                                                           
              |               | 4:   5mA                                                                                                                                                                                                                                                                             
              |               | 5:   50mA                                                                                                                                                                                                                                                                            
              |               | 6:   500mA                                                                                                                                                                                                                                                                           
              |               | 7:   Reserved (attempt to write ignored)                                                                                                                                                                                                                                             
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | FV_MODE_WE    |                                                                                                                                                                                                                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | FV_MODE       | True if Force Voltage mode, false if Force Current mode.                                                                                                                                                                                                                             
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FI_COR']='''

    0x0220:    FI_COR - Corrected FI

        This register represents the most recent corrected value and is the value currently written to the force DAC, if FV_MODE = 0. Since force values are converted to straight binary and inverted from the REF, positive saturation (OVF) is 0x0 and negative saturation (UNF) is 0xFFFF.
        --------------------------------------------------------------------------------
        NOTE 1: Even if calibration is bypassed, the values in this register are inverted and converted from 2's complement to straight encoding without applying any calibration factors (FI_COR = 0x8000  -  FI_REF).
        --------------------------------------------------------------------------------
        This is the value written to the force DAC.
        --------------------------------------------------------------------------------
        NOTE 2: The 16 channel VI100 board uses the I500NA through I500MA LSB as defined in this register.
        --------------------------------------------------------------------------------
        The 8 channel prototype boards' LSB values for these LSB must be divided by 1.01960784313726 before using.

        ------+---------+---------------------------------------------------------------
          Bit | Name    | Description                                                   
        ------+---------+---------------------------------------------------------------
           31 | OVF_UNF | Value(s) saturated negative or positive during 3rd order cal. 
        ------+---------+---------------------------------------------------------------
        15:00 | VAL     | Corrected value used by DAC                                   
        ------+---------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FI_REF']='''

    0x0208:    FI_REF - Force Current Set Value

        This register is usually set by the FRW Sequencer as part of Row Sequencer operation. The value in this register represents the last value written by the sequencer or the CPU and is the value currently in use by the force DAC, if FV_MODE = 0.

        ------+---------+-------------------------------------------------------------------------------
          Bit | Name    | Description                                                                   
        ------+---------+-------------------------------------------------------------------------------
        15:00 | SET_VAL | This is the value used to specify the desired Force Current value at the DUT. 
        ------+---------+------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FORCE_DAC_CSR']='''

    0x0520:    FORCE_DAC_CSR - SoftSpan control

        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR FW/HW ONLY  -  NOT FOR SOFTWARE USE.
        Delay DAC loads, based on RTC Tick (see clocks section2.3 of IS). This provides consistent timing for DUT, regardless of how many channels update the force DAC on any given cycle. The delay should always be between 1.5 to 2us, since the DAC code will be updated for all four DAC in each device, which takes 2us if all need to be updated. Even if only one DAC requires an update, the counter restarts at the first RTC Tick after expiring, maintaining a consistent 2us period between LDAC updates.
        No checking for valid delay values will be done by FW, since the purpose of this register is to allow HW/FW to determine the optimal delay during bring-up of the prototype and give experimental access to SoftSpan.
        Specify the SoftSpan for each of the supported FV ranges. FV uses all three: +/-10V, +/-5V, and +/-2.5V, while FI only uses +/-5V range. This is only useful for diagnostic purposes, since the values will be set as a byproduct of a range selection from FCM_CSR. The SSPAN* fields reflect the soft span of the corresponding DAC once the corresponding UPDATE_PEND bit has cleared, indicating that the DAC code and span have been updated.

        ------+-------------+--------------------------------------------------------------------------
          Bit | Name        | Description                                                              
        ------+-------------+--------------------------------------------------------------------------
        19:16 | UPDATE_PEND | SoftSpan update pending new force value (DAC3  -  DAC0)                  
        ------+-------------+--------------------------------------------------------------------------
        14:12 | SSPAN3      | SoftSpan for DAC3                                                        
        ------+-------------+--------------------------------------------------------------------------
        10:08 | SSPAN2      | SoftSpan for DAC2                                                        
        ------+-------------+--------------------------------------------------------------------------
        06:04 | SSPAN1      | SoftSpan for DAC1 (see DAC0)                                             
        ------+-------------+--------------------------------------------------------------------------
        02:00 | SSPAN0      | SoftSpan for DAC0 (reflects actual DAC value if UPDATE_PEND[0] cleared): 
              |             | 000  -  0V to 5V (not supported in VI100)                                
              |             | 001  -  0V to 10V (not supported in VI100)                               
              |             | 010  -  +/-5V  (fv_rng = 2 or 5)                                         
              |             | 011  -  +/-10V (fv_rng = 3 or 6)                                         
              |             | 100  -  +/-2.5V (fv_rng = 1 or 4)                                        
              |             | 11?,1?1  -   not supported by DAC                                        
        ------+-------------+-------------------------------------------------------------------------- 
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
registry['help']['reg']['FV_COR']='''

    0x021C:    FV_COR - Corrected FV

        This register represents the most recent corrected value and is the value currently written to the force DAC, if FV_MODE = 1. Since force values are converted to straight binary and inverted from the REF, positive saturation (OVF) is 0x0 and negative saturation (UNF) is 0xFFFF.
        --------------------------------------------------------------------------------
        NOTE 1: Even if calibration is bypassed, the values in this register are inverted and converted from 2's complement to straight encoding without applying any calibration factors (FV_COR = 0x8000  -  FV_REF).
        --------------------------------------------------------------------------------
        This is the value written to the force DAC.
        --------------------------------------------------------------------------------
        NOTE 2: The 16 channel VI100 board uses the F2P5V through F100V LSB as defined in this register.
        --------------------------------------------------------------------------------
        The 8 channel prototype boards' LSB values for these LSB must be divided by 1.01960784313726 before using.

        ------+---------+---------------------------------------------------------------
          Bit | Name    | Description                                                   
        ------+---------+---------------------------------------------------------------
           31 | OVF_UNF | Value(s) saturated negative or positive during 3rd order cal. 
        ------+---------+---------------------------------------------------------------
        15:00 | VAL     | Corrected value used by DAC                                   
        ------+---------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FV_REF']='''

    0x0204:    FV_REF - Force Voltage Set Value

        This register is usually set by the FRW Sequencer as part of Row Sequencer operation. The value in this register represents the last value written by the sequencer or the CPU and is the value currently in use by the force DAC, if FV_MODE = 1. FW will not enforce restrictions on FV_REF relative to the rails other than the standard power calculation.

        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                           
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------
        15:00 | SET_VAL | This is the value used to specify the desired Voltage value at the DUT.                                                               
              |         | The F25V range represents the ADC range from -25.5 to +25.5-1LSB, which allows +/-25V with some margin for calibrating force voltage. 
        ------+---------+--------------------------------------------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['HOTSWITCH_CHK']='''

    0x0130:    HOTSWITCH_CHK - Channel level errors for hotswitch of relays

        This register provides a global summary of channel hot switching.
        Each bit is when write was made to DUT_CONNECT, RLY_CAL, SW_CAL, or IORLY_SE register that caused a relay to open or close while too much current is flowing.
        This error is set when the MI value (an average of 8 readings) is greater than 100uA. This is performed for the current ranges: 500mA, 50mA, 5mA, and 500uA. Since the 50uA and 5uA ranges are not capable of allowing 100uA, 80% of full range is used as the limit for ranges below 500uA. No checking is performed for the 500nA range, as HW team has determined that no harm can come to relay on this range (SPR 192769).

        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                                                                                                                                      
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:16 | OPEN_ERR  | Channel 16 (bit 31) to 0 (bit 16) errors indicating that channel was exceeding the current limit when opening a relay. Behaves like 16 RC fields hwhere only bits with 1 are cleared. Not like legacy RC field clearing when `1' written to field LSB clears all and all non-LSB have no effect. 
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | CLOSE_ERR | Channel 16 (bit 15) to 0 (bit 0) errors indicating that channel was exceeding the current limit when closing a relay. Behaves like 16 RC fields where only bits with 1 are cleared. Not like legacy RC field clearing where `1' written to field LSB clears all and all non-LSB have no effect.  
        ------+-----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['ICL_COR']='''

    0x0224:    ICL_COR - Corrected Current Clamp Source/Sink

        This register represents the most recent value(no cal) currently written to the clamp DAC, if FV_MODE = 1. When FV_MODE=0, it is not applicable. Since clamp values are straight binary, positive saturation (OVF) is 0x3FF and negative saturation (UNF) is 0x0.

        ------+---------+-----------------------------------------------------
          Bit | Name    | Description                                         
        ------+---------+-----------------------------------------------------
           31 | OVF_UNF | Value(s) saturated negative or positive during cal. 
        ------+---------+-----------------------------------------------------
        29:16 | SNK     | Corrected value used by DAC                         
        ------+---------+-----------------------------------------------------
        13:00 | SRC     | Corrected value used by DAC                         
        ------+---------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ICL_REF']='''

    0x020C:    ICL_REF - Current Clamp Source/Sink

        This register is usually set by the FRW Sequencer as part of Row Sequencer operation. The value in this register represents the last value written by the sequencer or the CPU and is the value currently in use by the clamp DAC, if FV_MODE = 1.

        ------+--------+----------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                      
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------
           30 | SNK_WE |                                                                                                                                  
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------
        29:16 | SNK    | This is the value used to specify the maximum current limit from the DUT.                                                        
              |        | The C5MA range represents the range from -5.47mA to +5.47mA, which allows -5mA with some margin for clamping current in FV mode. 
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------
           14 | SRC_WE |                                                                                                                                  
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------
        13:00 | SRC    | This is the value used to specify the maximum current limit to the DUT.                                                          
              |        | The C5MA range represents the range from -5.47mA to +5.47mA, which allows 5mA with some margin for clamping current in FV mode.  
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------- 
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
           31 | DRST   | Debug Reset, generates a reset pulse on the th capture clock for use by debug logic in the fpga that is external to the  ILA                                                                                                              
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

        ------+-------+-----------------------------------------
          Bit | Name  | Description                             
        ------+-------+-----------------------------------------
        31:00 | DAT   | Expected capture data value for trigger 
        ------+-------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['INT_DISCON_CTL']='''

    0x0254:    INT_DISCON_CTL - Integrator Disconnect Control

        Control Integrator Disconnect during three of the Table 7 transitions:
        FCM: Force V (FV Mode) Vrange Change (DAC and Range switch synchronization happens and settles prior to enable of integrator)
        FCM: Mode Change (DAC and Range switch and mode switch synchronization happens and settles prior to enable of integrator)
        FCM: Force I (FI effective mode) Irange Change (DAC change to match new ammeter resistor + external switches in ammeter need to settle prior to enable of integrator)
        All LSB are 0.5uS. Timer value of 0 disable the integrator disconnect feature for that transition (e.g. FV_RNG_TMR=0 will disable disconnecting the integrator during an FV range change).
        If multiple transitions are applicable (e.g. fv mode and irng change simultaneously), the values are used in this priority order (FW will not attempt to compare all of them to find the minimum value):
        Highest:        FV_MODE_TMR
        FV_RNG_TMR
        Lowest:        IRNG_TMR
        If two events happen back-to-back (e.g. FV_RNG change followed immediately by FV_MODE change) where the second one comes before the integrator has been closed again, the integrator will stay disconnected while processing the second change and only close after the second change.
        The disconnect switch will open a minimum of ST_ANLG_SW before any of these three transitions take place and no more than 2uS before an event. This is a constant value for the `setup' time from BW_EN=1->0 to any of the Table 7 transitions.
        The timer value includes both the basic delay for switch settle time and the `Ta' time. Ta is the `hold' time for the BW_EN to stay 0 after the Table 7 transition, to allow for analog settling time to so glitches before the integrator will have settled before allowing DAC or switch changes to propagate through the PA. The timer loads with this value and then counts down. The integrator disconnect will be closed when the timer is ST_ANLG_SW so that both the basic delay and the analog settle have completed by the time the counter reaches 0.
        Example:
        FV_MODE_TMR=7 (3.5us): If ST_ANLG_SW=1us, then Ta is 2.5us.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR FW/HW EDVT/DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+----------------+--------------------------------------------------------------
          Bit | Name           | Description                                                  
        ------+----------------+--------------------------------------------------------------
           20 | FV_RNG_TMR_WE  |                                                              
        ------+----------------+--------------------------------------------------------------
        19:14 | FV_RNG_TMR     | Force Voltage range change in FV Mode                        
              |                | 0: disabled (basic settle uses ST_ANLG_SW)                   
              |                | 1 to 3: Reserved                                             
              |                | 4 to 63: Basic settle is Ta + ST_ANLG_SW*2, BW_EN=1 after Ta 
        ------+----------------+--------------------------------------------------------------
           13 | FV_MODE_TMR_WE |                                                              
        ------+----------------+--------------------------------------------------------------
        12:07 | FV_MODE_TMR    | FV Mode (FV->FI or FI->FV) change                            
              |                | 0: disabled (basic settle uses ST_ANLG_SW)                   
              |                | 1 to 3: Reserved                                             
              |                | 4 to 63: Basic settle is Ta + ST_ANLG_SW*2, BW_EN=1 after Ta 
        ------+----------------+--------------------------------------------------------------
           06 | IRNG_TMR_WE    |                                                              
        ------+----------------+--------------------------------------------------------------
        05:00 | IRNG_TMR       | Current range change in FI Mode                              
              |                | 0: disabled (basic settle uses ST_RANGE_IRNG)                
              |                | 1 to 3: Reserved                                             
              |                | 4 to 63: Basic settle is Ta + ST_ANLG_SW*2, BW_EN=1 after Ta 
        ------+----------------+-------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['IORLY_SE']='''

    0x0800:    IORLY_SE - Debug control of per channel SE SE5/6 IO Relay signals and relay drivers 1-10

        Debug level control of segment I/O Relay (and photomos) SE per channel signals. SE updates of both SE5 and the 10 SPI controlled relay drivers are performed in parallel on every write to this register. Although accessed through `A' and `B' resources, the connections for `A', `B' and `ALT' are available for modification through this register for DCV/debug.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG/CAL ONLY  -  NOT FOR SOFTWARE USE.

        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                                                                                                                                                                                                               
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | BUSY        | Relay driver or SE5/6 update in progress                                                                                                                                                                                                                                                  
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | TEST_SDO    | Override normal relay driver data to be all 1's for testing SDO of relay driver. Since that will be an invalid address, the transaction will not change the state of the relay driver, but will leave the SDO as 1 in the IO_PREV register. Enabling resources 0 for RD1, 1 for RD2, etc. 
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | HS_CLS_L_WE |                                                                                                                                                                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | HS_CLS_L    | PhotoMOS active low (0 enables switch, 1 disables) / used only for 16 channel board                                                                                                                                                                                                       
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | HF_CAL_WE   |                                                                                                                                                                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | HF_CAL      | Relay driver (1 enables relay, 0 disables)                                                                                                                                                                                                                                                
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | HS_CAL_L_WE |                                                                                                                                                                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | HS_CAL_L    | PhotoMOS active low (0 enables switch, 1 disables)                                                                                                                                                                                                                                        
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | LS_CAL_L_WE |                                                                                                                                                                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | LS_CAL_L    | PhotoMOS active low (0 enables switch, 1 disables)                                                                                                                                                                                                                                        
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | A_ALT_WE    |                                                                                                                                                                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | A_ALT       | Relay driver (1 enables relay, 0 disables) / used only on 8 channel                                                                                                                                                                                                                       
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | INST_HF_WE  |                                                                                                                                                                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | INST_HF     | Relay driver (1 enables relay, 0 disables) / used only on 8 channel                                                                                                                                                                                                                       
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | B_HF_WE     |                                                                                                                                                                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | B_HF        | Relay driver (1 enables relay, 0 disables)                                                                                                                                                                                                                                                
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | A_HF_WE     |                                                                                                                                                                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | A_HF        | Relay driver (1 enables relay, 0 disables)                                                                                                                                                                                                                                                
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | B_HS_L_WE   |                                                                                                                                                                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | B_HS_L      | PhotoMOS active low (0 enables switch, 1 disables)                                                                                                                                                                                                                                        
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | A_HS_L_WE   |                                                                                                                                                                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | A_HS_L      | PhotoMOS active low (0 enables switch, 1 disables)                                                                                                                                                                                                                                        
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | A_LS_L_WE   |                                                                                                                                                                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | A_LS_L      | PhotoMOS active low (0 enables switch, 1 disables)                                                                                                                                                                                                                                        
        ------+-------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['IO_PREV']='''

    0x080C:    IO_PREV - Previous SE5 values hydrant, with SDO read of relay drivers

        Contains the values retrieved from the scan chain after the last update of SE5. The values represent what was sent to SE5 in the previous write operation plus the SDO of the relay drivers at the time the scan operation started.
        The SDO value is the last bit of the previous SPI transfer to the relay drivers 1 to 12. Since this is the first bit of the address, the previous relay driver value must have `1' in the MSB. This is enabled by triggering an update with IORLY_SE.TEST_SDO before reading the IO_PREV.VAL to check for SDO `1' condition in addition to the `0' which is expected after any valid transaction.

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                          
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------
        17:00 | VAL   | Previous value memory locations                                                                                                                                      
              |       | For 8 channel prototype, [17:15] are reserved and each channel has 5 bits as follows:                                                                                
              |       | HS_CAL_L, LS_CAL_L, B_HS_L, A_HS_L, A_LS_L                                                                                                                           
              |       | 0: chan 3 (rsrc 4/5), chan 2 (rsrc 2/3), chan 1 (rsrc 0/1)                                                                                                           
              |       | 1: chan 6 (rsrc 10/11), chan 5 (rsrc 8/9), chan 4 (rsrc 6/7)                                                                                                         
              |       | 2: chan 9 (rsrc 16/17), chan 8 (rsrc 14/15), chan 7 (rsrc 12/13)                                                                                                     
              |       | 3: chan 12 (rsrc 22/23), chan 11 (rsrc 20/21), chan 10 (rsrc 18/19)                                                                                                  
              |       | 4: chan 15 (rsrc 28/29), chan 14 (rsrc 26/27), chan 13 (rsrc 24/25)                                                                                                  
              |       | 5: SDO[7:1], b000, chan 16 (rsrc 30/31)                                                                                                                              
              |       | 6: SDO[12:8] for relay drivers 12 to 8 (Use IORLY_SE.TEST_SDO to enable reading `1' for checking SPI connectivity)                                                   
              |       | For 16 channel main/rider boards, each channel has 6 bits as follows:                                                                                                
              |       | HS_CLS_L, HS_CAL_L, LS_CAL_L, B_HS_L, A_HS_L, A_LS_L                                                                                                                 
              |       | 0: chan 3 (rsrc 4/5), chan 2 (rsrc 2/3), chan 1 (rsrc 0/1)                                                                                                           
              |       | 1: chan 6 (rsrc 10/11), chan 5 (rsrc 8/9), chan 4 (rsrc 6/7)                                                                                                         
              |       | 2: SDO11,3,2,1 for relay drivers 11, 3, 2, 1 (Use IORLY_SE.TEST_SDO to enable reading `1' for checking SPI connectivity), chan 8 (rsrc 14/15), chan 7 (rsrc 12/13)   
              |       | 3: 0                                                                                                                                                                 
              |       | 4: chan 11 (rsrc 20/21), chan 10 (rsrc 18/19), chan 9 (rsrc 16/17)                                                                                                   
              |       | 5: chan 14 (rsrc 26/27), chan 13 (rsrc 24/25), chan 12 (rsrc 22/23)                                                                                                  
              |       | 6: SDO12,6,5,4 for relay drivers 12, 6, 5, 4 (Use IORLY_SE.TEST_SDO to enable reading `1' for checking SPI connectivity), chan 16 (rsrc 30/31), chan 15 (rsrc 28/29) 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['IO_PREV_P']='''

    0x0810:    IO_PREV_P - Hydrant pointer for IO_PREV

        Pointer for the IO_PREV hydrant.

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        02:00 | PTR   | Pointer to the previous I/O value ram for reading contents 
        ------+-------+------------------------------------------------------------ 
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

        Input trigger pointer.

        ------+----------+-----------------------------------------------------------------
          Bit | Name     | Description                                                     
        ------+----------+-----------------------------------------------------------------
        11:08 | MAX      | Number of input triggers implemented in this instrument segment 
        ------+----------+-----------------------------------------------------------------
           06 | ENEVA_WE |                                                                 
        ------+----------+-----------------------------------------------------------------
           05 | ENEVA    | Enable Event Alignment Mode.                                    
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
registry['help']['reg']['MVD_ADC_CSR']='''

    0x0508:    MVD_ADC_CSR - Differential (MVD) ADC control

        Control differential measure (MVD) ADC.

        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------
           15 | MVD_ADC_ACT_WE | WE [14:0]                                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------
        14:07 | MVD2_ADC_ACT   | Channel 9/10 through 15/16, and 8/9 differential measures. (All 8 ADC inputs, starting with 9/10 on ADC IN0+/IN0- and ending with 8/9 on IN7+/IN7-) 
              |                | 1: Active input, 0: Disable input                                                                                                                   
              |                | All active gives max rate of 200ksps, one active is 800ksps (8th input always disabled)                                                             
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------
        06:00 | MVD1_ADC_ACT   | Channel 1/2 through 7/8 differential measures                                                                                                       
              |                | (Only 7 of the 8 ADC inputs, starting with (1/2) on IN0+/IN0- and ending with 7/8 on IN6+/IN6-)                                                     
              |                | 1: Active input, 0: Disable input                                                                                                                   
              |                | All active gives max rate of 200ksps, one active is 800ksps                                                                                         
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MVD_SAMPLE_INT']='''

    0x0510:    MVD_SAMPLE_INT - MVD Convert Strobe interval

        This register can be written with the number of core clock cycles (100MHz) between each raw ADC sample capture operation.  For example, a VAL setting of 500 means 500 core clock cycles, or a period of 5 usec between conversions
        The MVD_SAMPLE_INT register is only relevant for minimum step size calculations when operating with DIG_CSR.COUNT != 1, since it will affect the minimum DIG_STEP required.
        The sample interval should be changed first when moving to a larger number of active channels and the number of active channels should be reduced before setting the sample interval to a smaller value. SW must wait two conversion cycles (flushing writes and then applying delay between changing each of these registers) to allow the new settings to propagate to the ADC and affect read data before enabling MVD capture.
        The value of the VAL field is determined by MVD_ADC_CSR based on number of enabled inputs:
        0 Inputs: VAL has a value of 500 (200Ksps), since the ADC requires same value as 8 inputs
        1 Input: VAL has a value of 125 (800Ksps)
        2 Inputs: VAL has a value of 182 (~550Ksps)
        3 Inputs: VAL has a value of 235 (425Ksps)
        4 Inputs: VAL has a value of 286 (~350Ksps)
        5 Inputs: VAL has a value of 334 (~300Ksps)
        6 Inputs: VAL has a value of 400 (250Ksps)
        7 Inputs: VAL has a value of 445 (~225Ksps)
        8 Inputs: VAL has a value of 500 (200Ksps)
        --------------------------------------------------------------------------------
        NOTE: SOFTWARE MUST WRITE VALID VAL FOR THE CHANNELS ENABLED. USING A VALUE LOWER THAN SUPPORTED BY THE ADC WILL HAVE UNDETERMINED BEHAVIOR.

        ------+--------+--------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                              
        ------+--------+--------------------------------------------------------------------------------------------------------------------------
           17 | VAL_WE |                                                                                                                          
        ------+--------+--------------------------------------------------------------------------------------------------------------------------
        16:00 | VAL    | Number of core clock cycles to be used as the raw ADC sample interval.  Out of reset, default sample interval is 5 usec. 
        ------+--------+-------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PULSE_STAT']='''

    0x0134:    PULSE_STAT - Channel level pulse busy status

        This register provides a global summary of channel pulse power busy status.
        While this busy is active on a channel, any write to FI_REF that would otherwise be allowed for pulse power will result in an overpower error (and the write dropped).

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                          
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | BUSY  | Channel 16 (bit 15) to 0 (bit 0) busy bits indicating that the channel is either busy due to pulse power active or the cooldown timer before allowing another pulse. 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RAIL_COR']='''

    0x0308:    RAIL_COR - Positive/negative rail voltage value sent to DAC

        This is the programmed DAC value for the positive and negative rails. This is the same as the value written to RAIL_REF POS and NEG if RAIL_CSR.BYPASS==1 or the result of the gain+offset (overhead included in REF value) calculation. Those values are not calibrated but are programmable to enable HW to modify them during EDVT. Any changes will be set using the reset values in the FS and not modified by SW.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS ONLY RESET AT POWER ON.

        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                               
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------
           31 | OVF_UNF | Value(s) saturated at 3V min or 49Vmax during rail correction.                                                                            
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------
        29:16 | POS     | Positive rail unsigned DAC programmed value. This contains the last value transferred to the DAC. Must be in range: 0 to RAIL_OVF_LIM.POS 
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------
        13:00 | NEG     | Negative rail unsigned DAC programmed value. This contains the last value transferred to the DAC. Must be in range: 0 to RAIL_OVF_LIM.NEG 
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RAIL_CSR']='''

    0x0300:    RAIL_CSR - Rail control and status

        Control and status for rail control.

        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                                                                                                    
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | HVAUTHZD_ERR4   | Set when bank4 RAIL_REF.EN100=1 and HVAUTHZD=0                                                                                                                                                 
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | HVAUTHZD_ERR3   | Set when bank3 RAIL_REF.EN100=1 and HVAUTHZD=0                                                                                                                                                 
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | HVAUTHZD_ERR2   | Set when bank2 RAIL_REF.EN100=1 and HVAUTHZD=0                                                                                                                                                 
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | HVAUTHZD_ERR1   | Set when bank1 RAIL_REF.EN100=1 and HVAUTHZD=0                                                                                                                                                 
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | RAIL_CAL_EN_WE  |                                                                                                                                                                                                
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | RAIL_CAL_EN     | ONLY FOR DCV rail calibration. This connects the analog mux used for XADC measurements to the cal bus for calibration of the rails. Use XADC_CSR for control of that mux when this is enabled. 
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | RAIL_SETTLE_BSY | Rail internal busy, including settle, enforcing Order of Operations for FCM as defined in Table 8                                                                                              
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | SLOW_SPI_WE     |                                                                                                                                                                                                
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | SLOW_SPI        | ONLY FOR DCV connection checker. Slow spi clock by 4x to enable daisy-chain operation so DCV can verify SPI connectivity.                                                                      
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | BYPASS_WE       |                                                                                                                                                                                                
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | BYPASS          | Bypass gain and offset calculation to determine DAC code if `1'. This also disables FW managed delays for settle time and ramping calculations.                                                
              |                 | SW should not use, since not required for setting coefficients and bypassing ramping can shut down board if RAIL_REF written, since ramping disabled.                                          
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | RAIL_BSY        | Rail transitioning (DAC or switch update in progress)                                                                                                                                          
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['RAIL_DCSYNC_CMP']='''

    0x0330:    RAIL_DCSYNC_CMP - DAC Code threshold for compare

        Compare values used to determine if DCSYNC for a bank uses RAIL_DCSYNC_POS.HI (less than value) or RAIL_DCSYNC_POS.LO (>= value) or similar for negative rail. The comparison is reversed since the gain is negative. The value may not be exactly the same for the rail since these values are not updated with calibration.
        --------------------------------------------------------------------------------
        NOTE: FW/HW WILL SET PROPER DEFAULT FOR THIS REGISTER. SW SHOULD NOT MODIFY.

        ------+--------+-------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                               
        ------+--------+-------------------------------------------------------------------------------------------
           30 | POS_WE |                                                                                           
        ------+--------+-------------------------------------------------------------------------------------------
        29:16 | POS    | Positive rail threshold to be compared against the COR value for the rail. Default is 5V  
        ------+--------+-------------------------------------------------------------------------------------------
           14 | NEG_WE |                                                                                           
        ------+--------+-------------------------------------------------------------------------------------------
        13:00 | NEG    | Negative rail threshold to be compared against the COR value for the rail. Default is -5V 
        ------+--------+------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RAIL_DCSYNC_NEG']='''

    0x032C:    RAIL_DCSYNC_NEG - Sync Clock Frequencies for neg rails

        Specify the period for use when rail is above or below the compare threshold for negative rail. It is assumed that the LO frequency is actually lower than the HI. FW does not check this assumption, so programming these in reverse will lead to undesirable results.
        DO NOT CHANGE FREQUENCY THAT IS ACTIVELY IN USE:
        Change HI while rail is below the CMP threshold (e.g. -3.5V)
        Change LO while rail is above the CMP threshold (e.g. -10V)
        --------------------------------------------------------------------------------
        NOTE: FW/HW WILL SET PROPER DEFAULT FOR THIS REGISTER. SW SHOULD NOT MODIFY.

        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | HI_WE |                                                                                                                                                                                                            
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        25:16 | HI    | Number of CLK100MHz cycles (10nS periods) to count to generate the period of Rail DCSYNC.  A write of 0 or 1 into this register may provide undesirable frequencies. Bit0 not used. Default 332 = 301.2KHz 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | LO_WE |                                                                                                                                                                                                            
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:00 | LO    | Number of CLK100MHz cycles (10nS periods) to count to generate the period of Rail DCSYNC.  A write of 0 or 1 into this register may provide undesirable frequencies. Bit0 not used. Default 526 = 190.1KHz 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['RAIL_DCSYNC_POS']='''

    0x0328:    RAIL_DCSYNC_POS - Sync Clock Frequencies for pos rails

        Specify the period for use when rail is above or below the compare threshold for positive rail. It is assumed that the LO frequency is actually lower than the HI. FW does not check this assumption, so programming these in reverse will lead to undesirable results.
        DO NOT CHANGE FREQUENCY THAT IS ACTIVELY IN USE:
        Change HI while rail is below the CMP threshold (e.g. 3.5V)
        Change LO while rail is above the CMP threshold (e.g. 10V)
        --------------------------------------------------------------------------------
        NOTE: FW/HW WILL SET PROPER DEFAULT FOR THIS REGISTER. SW SHOULD NOT MODIFY.

        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | HI_WE |                                                                                                                                                                                                             
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        25:16 | HI    | Number of CLK100MHz cycles (10nS periods) to count to generate the period of Rail DCSYNC.  A write of 0 or 1 into this register may provide undesirable frequencies. Bit0 not used. Default 332 = 301.2KHz  
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | LO_WE |                                                                                                                                                                                                             
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:00 | LO    | Number of CLK100MHz cycles (10nS periods) to count to generate the period of Rail DCSYNC.  A write of 0 or 1 into this register may provide undesirable frequencies. Bit0 not used. Default 454 = 220.26KHz 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RAIL_DCSYNC_RAMP']='''

    0x0334:    RAIL_DCSYNC_RAMP - Ramping of sync period

        Allow setting ramp step size and rate to see how ramping the frequency (have PLL track the frequency shift) impacts the settle time and/or prevents converter oscillation.
        --------------------------------------------------------------------------------
        NOTE: FW/HW WILL SET PROPER DEFAULT FOR THIS REGISTER. SW SHOULD NOT MODIFY.

        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                                                                                                                       
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | STEP_WE |                                                                                                                                                                                                                                                                                                   
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:04 | STEP    | Size of step. If the size is zero, then only one step will take place (default). Sign applied to STEP based on rising or falling period so start and end period are correct. Step more than 100ns unlocks PLL, so small range is required. Only EVEN step size is supported due to IP limitation. 
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | SKIP_WE |                                                                                                                                                                                                                                                                                                   
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        02:00 | SKIP    | Updates to skip. 0 changes frequency by no more than STEP, every time period timer updates                                                                                                                                                                                                        
        ------+---------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RAIL_IQ']='''

    0x031C:    RAIL_IQ - Rail Quiescent currents

        Specify the Quiescent currents used in power calculations.
        --------------------------------------------------------------------------------
        NOTE: FW/HW WILL SET PROPER DEFAULT FOR THIS REGISTER. SW SHOULD NOT MODIFY.

        ------+--------+-------------------------------------------------------------
          Bit | Name   | Description                                                 
        ------+--------+-------------------------------------------------------------
           26 | IQ2_WE |                                                             
        ------+--------+-------------------------------------------------------------
        25:16 | IQ2    | 11-bit Iq2 quiescent current for rails with 500mA range LSB 
        ------+--------+-------------------------------------------------------------
           10 | IQ1_WE |                                                             
        ------+--------+-------------------------------------------------------------
        09:00 | IQ1    | 11-bit Iq1 quiescent current for rails with 500mA range LSB 
        ------+--------+------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RAIL_NEG_COEFF']='''

    0x0310:    RAIL_NEG_COEFF - Conversion coefficients to map user voltages for NEG rail to DAC code

        Offset and gain coefficients for converting the user specified max force voltage into DAC code. This is used for negative rail DAC codes. Because this is not supported for SW, updates of this register will NOT cause an update of the RAIL_COR register nor reprogram the DACs. Equation for COR values is to use round(REF*GAIN/2^12 + OFFSET)
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR FW/HW CAL/DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                         
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | GAIN_WE   |                                                                                                                                                                     
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
        30:15 | GAIN      | Signed gain with unity gain at 0x4000. Default to -1. This is Q1.14 (1 sign bit, one integer and 14 fractional bits) number.                                        
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | OFFSET_WE |                                                                                                                                                                     
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
        13:00 | OFFSET    | Unsigned negative offset UQ0.14 to add to user value. Same LSB as MAX HI/LO. This is the offset for DAC code conversion. -50.3147929V per 2.1.4.13.7 of HW concept. 
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RAIL_OVF_LIM']='''

    0x0324:    RAIL_OVF_LIM - Limits used to determine rail overflow

        Specify the upper limits for RAIL_REF values for POS and NEG. The lower limit (maximum rail voltage) is always DAC code 0. The upper limit for the COR value is determined by the RAIL_REF value for +/-3V. This prevents the rail from going below this minimum value (especially negative).

        ------+-------+------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                              
        ------+-------+------------------------------------------------------------------------------------------
        29:16 | POS   | Overflow value for setting OVF_UNF and for use as input saturation value for correction. 
        ------+-------+------------------------------------------------------------------------------------------
        13:00 | NEG   | Overflow value for setting OVF_UNF and for use as input saturation value for correction. 
        ------+-------+------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['RAIL_POS_COEFF']='''

    0x030C:    RAIL_POS_COEFF - Conversion coefficients to map user voltages for POS rail to DAC code

        Offset and gain coefficients for converting the user specified max force voltage into DAC code. This is used for positive rail DAC codes. Because this is not supported for SW, updates of this register will NOT cause an update of the RAIL_COR register nor reprogram the DACs. Equation for COR values is to use round(REF*GAIN/2^12 + OFFSET)
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR FW/HW CAL/DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                         
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | GAIN_WE   |                                                                                                                                                                     
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
        30:15 | GAIN      | Signed gain with unity gain at 0x4000. Default to -1. This is Q1.14 (1 sign bit, one integer and 14 fractional bits) number.                                        
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | OFFSET_WE |                                                                                                                                                                     
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------
        13:00 | OFFSET    | Unsigned positive offset UQ0.14 to add to user value. Same LSB as MAX HI/LO. This is the offset for DAC code conversion. 50.27120649V per 2.1.4.13.7 of HW concept. 
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RAIL_REF']='''

    0x0304:    RAIL_REF - Positive/negative rail voltage request

        This is the maximum programmed voltage used to determine the positive and negative compliance rails and the 100V enable. When the 100V enable is `1', the programmable value POS is ignored until the 100V enable is `0', at which time the old (or potentially new) POS is used to determine the settle time. NEG always determines the negative rail.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS ONLY RESET AT POWER ON.

        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                               
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | EN100_WE |                                                                                                                                                                                           
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | EN100    | Enable fixed 100V maximum voltage when `1', use POS as variable voltage level when `0'                                                                                                    
              |          | This is immediately cleared and writes to enable are ignored when  VIC_STAT.HVAUTHZD_ERR=1                                                                                                
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | POS_WE   |                                                                                                                                                                                           
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        28:15 | POS      | Maximum high rail voltage value. Unsigned value. Max value is ~48V and min ~3V (COR DAC code can't exceed limit in RAIL_OVF_LIM or fall below 0). Examples: 6V is 0x5C2 and 5.2V is 0x4FE 
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | NEG_WE   |                                                                                                                                                                                           
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        13:00 | NEG      | Low rail value. Inverted unsigned value. Max value is ~ -48V and min ~ -3V (COR DAC code can't exceed limit in RAIL_OVF_LIM or fall below 0). Examples: -3V is 0x2E7 and -4.5V is 0x45B   
        ------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RAIL_TIMERS']='''

    0x0314:    RAIL_TIMERS - Ramp/holdoff delay constants

        Constant to multiply against the difference in rail voltages to account for time to slew up or discharge down. Also include the fixed settle delay.
        Ramp times for full scale transitions:
        The positive rail takes 167 steps and the negative rail takes 163 steps. That is determined by the step size of 64 and the difference in the POS rail codes of 11057 (45V)  -  373 (3V) and the NEG rail codes of 11147 (-45V)  -  743 (-3V). With RAIL_TIMERS.RAMP timing from 2us to 7.12us (RAMP=511), that gives a range of ramp timing from 334us to 1.19ms. If all 11 bits are used for the maximum value RAMP=2047 is 22.47us, which allows adjusting the full scale (167 steps) transition for the positive rail between a minimum of 334us and max of 3.75ms.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR FW/HW DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                                                                                                                                                                                                                                                                                        
        ------+------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | RAMP_WE    |                                                                                                                                                                                                                                                                                                                                                                                    
        ------+------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        20:10 | RAMP       | Unsigned delay between ramp steps with 0=2us. LSB is 10ns, max delay is 22.47us. Step is fixed at 64 DAC LSB, so this allows adjusting the max ramp rate.                                                                                                                                                                                                                          
        ------+------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | HOLDOFF_WE |                                                                                                                                                                                                                                                                                                                                                                                    
        ------+------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        08:00 | HOLDOFF    | Holdoff delay for channel that is used whenever there is an active channel ramp in progress (any bank, any rail). If a group write was made when idle, the lowest rail will execute first (e.g. bank 1 POS) and the following rail update (e.g. bank 1 NEG) will not start ramping until the holdoff counter has completed. Unsigned value with max delay is 511 with LSB of 500nS 
        ------+------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['RAIL_VBOOST']='''

    0x0320:    RAIL_VBOOST - Rail boost voltage

        Specify the Quiescent currents used in power calculations.
        --------------------------------------------------------------------------------
        NOTE: FW/HW WILL SET PROPER DEFAULT FOR THIS REGISTER. SW SHOULD NOT MODIFY.

        ------+-------+------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                        
        ------+-------+------------------------------------------------------------------------------------
        13:00 | VAL   | 14-bit Vboost of both rails with 4.07mV LSB (same as rail DAC). Reset value is 24V 
        ------+-------+------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['RDSIZE']='''

    0x0A10:    RDSIZE - Read size per channel for DDRDAT hydrant reads.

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
registry['help']['reg']['RLY_CAL']='''

    0x0808:    RLY_CAL - Debug control of segment CAL relay drivers

        Debug level control of per segment Cal RELAY signals. Those are controlled by relay drivers and writing will trigger an update of all relay drivers (and SE) immediately after writing this register. Those listed as relay drivers will trigger an update of the relay drivers when changed. The state of switches in this register reflect the last programmed value and will only differ by the actual value in the SE or relay driver by the time it takes to update the SE or relay driver.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG/CAL ONLY  -  NOT FOR SOFTWARE USE.

        ------+-------------------+------------------------
          Bit | Name              | Description            
        ------+-------------------+------------------------
           31 | HS_CAL_GANGING_WE |                        
        ------+-------------------+------------------------
           30 | HS_CAL_GANGING    | Relay driver RD12 OUT1 
        ------+-------------------+------------------------
           29 | HS_CAL_500MA_WE   |                        
        ------+-------------------+------------------------
           28 | HS_CAL_500MA      | Relay driver           
        ------+-------------------+------------------------
           27 | HS_CAL_50MA_WE    |                        
        ------+-------------------+------------------------
           26 | HS_CAL_50MA       | Relay driver           
        ------+-------------------+------------------------
           25 | HS_CAL_5MA_WE     |                        
        ------+-------------------+------------------------
           24 | HS_CAL_5MA        | Relay driver           
        ------+-------------------+------------------------
           23 | HS_CAL_500UA_WE   |                        
        ------+-------------------+------------------------
           22 | HS_CAL_500UA      | Relay driver           
        ------+-------------------+------------------------
           21 | HS_CAL_50UA_WE    |                        
        ------+-------------------+------------------------
           20 | HS_CAL_50UA       | Relay driver           
        ------+-------------------+------------------------
           19 | HS_CAL_5UA_WE     |                        
        ------+-------------------+------------------------
           18 | HS_CAL_5UA        | Relay driver           
        ------+-------------------+------------------------
           17 | HS_CAL_500NA_WE   |                        
        ------+-------------------+------------------------
           16 | HS_CAL_500NA      | Relay driver RD12 OUT8 
        ------+-------------------+------------------------
           15 | HF_CAL_GANGING_WE |                        
        ------+-------------------+------------------------
           14 | HF_CAL_GANGING    | Relay driver RD11 OUT1 
        ------+-------------------+------------------------
           13 | HF_CAL_500MA_WE   |                        
        ------+-------------------+------------------------
           12 | HF_CAL_500MA      | Relay driver           
        ------+-------------------+------------------------
           11 | HF_CAL_50MA_WE    |                        
        ------+-------------------+------------------------
           10 | HF_CAL_50MA       | Relay driver           
        ------+-------------------+------------------------
           09 | HF_CAL_5MA_WE     |                        
        ------+-------------------+------------------------
           08 | HF_CAL_5MA        | Relay driver           
        ------+-------------------+------------------------
           07 | HF_CAL_500UA_WE   |                        
        ------+-------------------+------------------------
           06 | HF_CAL_500UA      | Relay driver           
        ------+-------------------+------------------------
           05 | HF_CAL_50UA_WE    |                        
        ------+-------------------+------------------------
           04 | HF_CAL_50UA       | Relay driver           
        ------+-------------------+------------------------
           03 | HF_CAL_5UA_WE     |                        
        ------+-------------------+------------------------
           02 | HF_CAL_5UA        | Relay driver           
        ------+-------------------+------------------------
           01 | HF_CAL_500NA_WE   |                        
        ------+-------------------+------------------------
           00 | HF_CAL_500NA      | Relay driver RD11 OUT8 
        ------+-------------------+------------------------ 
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
        17:08 | MAXR             | Max Resource Number set by slave segbus port                                                                                                  
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           07 | CLR              | Resets the RSRC_MSK to 0 in all bits                                                                                                          
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           06 | ADR_WE           |                                                                                                                                               
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
        05:00 | ADR              | Pointer to next 32bit section to access from ResourceHydrData register.  Auto-incs on each access to RSRC_MSK                                 
        ------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SAMPLE_CNT']='''

    0x0244:    SAMPLE_CNT - Sample Count (after averaging)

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
registry['help']['reg']['SETTLE_CTL']='''

    0x0250:    SETTLE_CTL - Settle Capture and Windows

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
registry['help']['reg']['SW_CAL']='''

    0x0804:    SW_CAL - Debug control of segment CAL analog switches (from VIC)

        Debug level control of per segment Cal signals. Those controlled by the SE trigger update of the SE immediately after writing this register. Those listed as relay drivers will trigger an update of the relay drivers when changed. The state of switches in this register reflect the last programmed value and will only differ by the actual value in the SE or relay driver by the time it takes to update the SE or relay driver.
        --------------------------------------------------------------------------------
        NOTE: THIS REGISTER IS FOR DEBUG/CAL ONLY  -  NOT FOR SOFTWARE USE.

        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                             
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------
           09 | HS_LS_MUX_0_WE |                                                                                                                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------
           08 | HS_LS_MUX_0    | Analog switch                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------
           07 | HS_LS_MUX_1_WE |                                                                                                                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------
           06 | HS_LS_MUX_1    | Analog switch                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------
           05 | HS_LS_MUX_2_WE |                                                                                                                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------
           04 | HS_LS_MUX_2    | Analog switch                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------
           03 | HS_LS_CAL_L_WE |                                                                                                                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------
           02 | HS_LS_CAL_L    | PhotoMOS switch                                                                                                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------
           01 | HF_LF_CAL_WE   |                                                                                                                                         
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------
           00 | HF_LF_CAL      | Two Relay Drivers for relays that connect segment cal to instrument relays (controlled by CPIn) backplane CAL_FORCE_HI and CAL_FORCE_LO 
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['TM_CMPH']='''

    0x0258:    TM_CMPH - Per-pin voltage high / current src compare for TMU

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

    0x025C:    TM_CMPL - Per-pin voltage low / current snk compare for TMU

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
registry['help']['reg']['TM_CMP_STAT']='''

    0x0638:    TM_CMP_STAT - Summary of all channels CHI/CLO

        Summarize all CHI/CLO for all channels. These are set based on TM_CMPH/TM_CMPL

        ------+------------+--------------------------------------------------------
          Bit | Name       | Description                                            
        ------+------------+--------------------------------------------------------
        31:30 | CHI_CLO_16 | Channel 16 Compare High (bit 31), Compare Low (bit 30) 
        ------+------------+--------------------------------------------------------
        29:28 | CHI_CLO_15 | Channel 15 Compare High (bit 29), Compare Low (bit 28) 
        ------+------------+--------------------------------------------------------
        27:26 | CHI_CLO_14 | Channel 14 Compare High (bit 27), Compare Low (bit 26) 
        ------+------------+--------------------------------------------------------
        25:24 | CHI_CLO_13 | Channel 13 Compare High (bit 25), Compare Low (bit 24) 
        ------+------------+--------------------------------------------------------
        23:22 | CHI_CLO_12 | Channel 12 Compare High (bit 23), Compare Low (bit 22) 
        ------+------------+--------------------------------------------------------
        21:20 | CHI_CLO_11 | Channel 11 Compare High (bit 21), Compare Low (bit 20) 
        ------+------------+--------------------------------------------------------
        19:18 | CHI_CLO_10 | Channel 10 Compare High (bit 19), Compare Low (bit 18) 
        ------+------------+--------------------------------------------------------
        17:16 | CHI_CLO_9  | Channel 9 Compare High (bit 17), Compare Low (bit 16)  
        ------+------------+--------------------------------------------------------
        15:14 | CHI_CLO_8  | Channel 8 Compare High (bit 15), Compare Low (bit 14)  
        ------+------------+--------------------------------------------------------
        13:12 | CHI_CLO_7  | Channel 7 Compare High (bit 13), Compare Low (bit 12)  
        ------+------------+--------------------------------------------------------
        11:10 | CHI_CLO_6  | Channel 6 Compare High (bit 11), Compare Low (bit 10)  
        ------+------------+--------------------------------------------------------
        09:08 | CHI_CLO_5  | Channel 5 Compare High (bit 9), Compare Low (bit 8)    
        ------+------------+--------------------------------------------------------
        07:06 | CHI_CLO_4  | Channel 4 Compare High (bit 7), Compare Low (bit 6)    
        ------+------------+--------------------------------------------------------
        05:04 | CHI_CLO_3  | Channel 3 Compare High (bit 5), Compare Low (bit 4)    
        ------+------------+--------------------------------------------------------
        03:02 | CHI_CLO_2  | Channel 2 Compare High (bit 3), Compare Low (bit 2)    
        ------+------------+--------------------------------------------------------
        01:00 | CHI_CLO_1  | Channel 1 Compare High (bit 1), Compare Low (bit 0)    
        ------+------------+-------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_FREQ_CSR']='''

    0x0600:    TM_FREQ_CSR - Frequency measurement control

        Global Time Measurement Frequency counter gate control. When EN=0, none of the channel's are enabled for counting, so the channel's TM_FREQ_CTR.CTR will not change. Writes to TM_FREQ_CTR.EN will also not clear the TM_FREQ_CTR.CTR. Writes of this EN to non-zero value (even if identical to previous value) is the only way a channel's TM_FREQ_CTR.CTR is reset, and only for channels where TM_FREQ_CTR.EN=1.

        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                            
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | EN_WE |                                                                                                                                                                                                        
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        03:02 | EN    | Enable the frequency counter gate                                                                                                                                                                      
              |       | 0: close gate                                                                                                                                                                                          
              |       | 1: Reserved                                                                                                                                                                                            
              |       | 2: open gate immediately for TM_FREQ_GATE time                                                                                                                                                         
              |       | 3: open gate manually, for event counting, no valid gate time, close with EN =0                                                                                                                        
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | ARMD  | Enabled waiting for trigger to open gate. Not applicable without EN=1, since other EN values won't delay the gate open. Register field left in place for compatibility with other TMU implementations. 
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | BSY   | Triggered and Gate is open                                                                                                                                                                             
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_FREQ_CTR']='''

    0x0608:    TM_FREQ_CTR - Frequency counter channel result

        Time Measurement Frequency counter data. The counter only counts when the GATE is open. The clock to the counter is selected from a comparator data. The channel must be in SAMPLE mode in TG_MODE, not user strobes. The counter is reset to 0 at the GATE open event, and the data remains available until the next GATE open event. The BSY bit in TM_FREQ_CSR indicates the gate is still open and this counter may change value.

        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                                                                  
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | EN_WE  |                                                                                                                                                                                                                                              
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | EN     | 0: do not make a measurement, do not reset CTR on GATE                                                                                                                                                                                       
              |        | 1: make a measurement on receiving a gate signal. This allows individual channels to be enabled while preserving data in disabled channels.                                                                                                  
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | CMP_WE |                                                                                                                                                                                                                                              
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | CMP    | Comparator selection for clock input to the counter                                                                                                                                                                                          
              |        | 0: CLF DUT output falling                                                                                                                                                                                                                    
              |        | 1: CHR DUT output rising                                                                                                                                                                                                                     
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | OVF    | Overflow, the GATE count is too long and the counter overflowed due to the number of stimulus events. Cleared if TM_FREQ_CTR.EN is 1, when TM_FREQ_CSR.EN is written with non-zero value, even if the same as previous TM_FREQ_CSR.EN value. 
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | CTR    | Count value. Reset to 0 if TM_FREQ_CTR.EN is 1, when TM_FREQ_CSR.EN is written with non-zero value, even if the same as previous TM_FREQ_CSR.EN value.                                                                                       
              |        | Frequency = CTR/TM_FREQ_GATE/500ns                                                                                                                                                                                                           
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_FREQ_GATE']='''

    0x0604:    TM_FREQ_GATE - Frequency measurement gate

        Time Measurement Frequency counter gate time value. The gate counter always starts at an rtc_tick so the first delay cycle is a full 500nS.

        ------+-------+------------------------------------------------------------------------
          Bit | Name  | Description                                                            
        ------+-------+------------------------------------------------------------------------
        23:00 | GATE  | Gate time, during which the frequency counter is allowed to increment. 
        ------+-------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TM_GATE_DLY']='''

    0x061C:    TM_GATE_DLY - Gate Delay to Channel

        Time Measurement Frequency counter gate delay per channel, moves the gate signal from the central resource gate interval generator. Note that this circuit cannot retrigger in less time than the DLY value. This delay always starts at a rtc_tick so the first delay cycle is a full 500nS.

        ------+-------+------------------------------------
          Bit | Name  | Description                        
        ------+-------+------------------------------------
        07:00 | DLY   | Delay value with 500ns resolution. 
        ------+-------+------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TM_TRIG_CFG']='''

    0x0634:    TM_TRIG_CFG - Configure event trigger on TSU comparator match

        Control generation of triggers based on the TMU/TSU compare state. This allows any of the enabled channels to use the even trigger to capture measurements around the time of a comparator match. With trigger delays, multiple measurements per event and retrigger enabled, users can capture samples before and after a related TSU entry. This can provide valuable insight into transients, when the TMU is used for transient detection.

        ------+------------+-------------------------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                                   
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------
           29 | C_WE       | WE [28:25]                                                                                                                    
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------
           28 | CHR        | Enable trigger when DUT rising through VOH/IOH, DUT above VOH/IOH                                                             
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------
           27 | CHF        | Enable trigger when DUT falling through VOH/IOH, DUT below or equal to VOH/IOH                                                
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------
           26 | CLR        | Enable trigger when DUT rising through VOL/IOL, DUT above or equal VOL/IOL                                                    
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------
           25 | CLF        | Enable trigger when DUT falling through VOL/IOL, DUT below VOL/IOL                                                            
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------
           24 | TR_WE      | WE [22:19]                                                                                                                    
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------
           22 | TRE        | Trigger enable                                                                                                                
              |            | 1: Enable generation of trigger when any of the enabled compare (CHR, CHF, CLR, CLF) match for any channel enabled in CHAN_EN 
              |            | 0: Disable trigger generation                                                                                                 
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------
        21:19 | TR         | Trigger number for generating user event bus trigger.                                                                         
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------
           18 | CHAN_EN_WE |                                                                                                                               
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------
        15:00 | CHAN_EN    | Enable trigger on compare match for channels 16 to 1 if CHAN_EN for that channel is 1 and TRE is 1                            
        ------+------------+------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_TSU_CSR']='''

    0x0620:    TM_TSU_CSR - Time Stamp control

        Time Measurement Timestamp Unit control. The Timestamp counter is a central resource whose value is recorded in channel memories by selected channel comparator events.

        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                             
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | TRG_WE |                                                                                                                                                                         
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        08:06 | TRG    | Select one of the 8 input events from the CPI segment event bus                                                                                                         
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | EN_WE  |                                                                                                                                                                         
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        04:02 | EN     | Enable the TSU Timestamp counter                                                                                                                                        
              |        | 0: disable, stop counter and recording                                                                                                                                  
              |        | 1: Reserved                                                                                                                                                             
              |        | 2: Reserved                                                                                                                                                             
              |        | 3: enable on segment event bus trigger selected by TRG, TM_TSU_STMP counter resets to 0 on trigger, reset memory pointers to 0 immediately, enable recording at trigger 
              |        | 4: enable manually, TSU_STMP counter resets to 0, reset memory pointers to 0 immediately, enable recording                                                              
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | WT     | Enabled waiting for trigger                                                                                                                                             
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | BSY    | Triggered and recording is enabled                                                                                                                                      
              |        | Set immediately for EN=4.                                                                                                                                               
              |        | Set after receiving external trigger if EN=3                                                                                                                            
              |        | This bit is cleared byEN=0.                                                                                                                                             
        ------+--------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_TSU_MEM']='''

    0x0628:    TM_TSU_MEM - Time stamp results memory

        Time Stamp Unit results memory. This memory can be read at any time during pattern execution or idle.

        ------+-------+-------------------------------------------------------------------------------
          Bit | Name  | Description                                                                   
        ------+-------+-------------------------------------------------------------------------------
           27 | CHR   | Comp high rising, DUT rising through VOH/IOH, DUT above VOH/IOH               
        ------+-------+-------------------------------------------------------------------------------
           26 | CHF   | Comp high falling, DUT falling through VOH/IOH, DUT below or equal to VOH/IOH 
        ------+-------+-------------------------------------------------------------------------------
           25 | CLR   | Comp low rising, DUT rising through VOL/IOL, DUT above or equal to VOL/IOL    
        ------+-------+-------------------------------------------------------------------------------
           24 | CLF   | Comp low falling, DUT falling through VOL/IOL, DUT below VOL/IOL              
        ------+-------+-------------------------------------------------------------------------------
        23:00 | DAT   | Timestamp value                                                               
        ------+-------+------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_TSU_MODE']='''

    0x062C:    TM_TSU_MODE - Time stamp channel mode

        Time Stamp Unit memory control per channel. This controls the memory writes and reads. The enabled edges cause the TSU_STMP to be written into the TMU_TSU_MEM.

        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                                                                          
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | C_WE    | WE [30:27]                                                                                                                                                                                                                                           
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | CHR     | Enable CHR recording if REC=0 or 1                                                                                                                                                                                                                   
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | CHF     | Enable CHF recording if REC=0 or 2                                                                                                                                                                                                                   
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | CLR     | Enable CLR recording if REC=0 or 4                                                                                                                                                                                                                   
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | CLF     | Enable CLF recording if REC=0 or 3                                                                                                                                                                                                                   
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | REC_WE  | WE [22:19]                                                                                                                                                                                                                                           
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        22:19 | REC     | Record arm control. This will delay the recording of events until the specified event occurs.                                                                                                                                                        
              |         | 0: all enabled events are recorded after the counter is started                                                                                                                                                                                      
              |         | 1: Start recording on CHR                                                                                                                                                                                                                            
              |         | 2: Start recording on CHF                                                                                                                                                                                                                            
              |         | 3: Start recording on CLF                                                                                                                                                                                                                            
              |         | 4: Start recording on CLR                                                                                                                                                                                                                            
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | BUSY    | The REQS number of samples has not been reached. Only active if REQS > 0. Clears if no longer recording or limit is met.                                                                                                                             
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | REQS_WE |                                                                                                                                                                                                                                                      
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        16:07 | REQS    | Required Samples, this is the number of samples expected to be recorded. BUSY remains at 1 until this count is met. A 0 in this field means the BUSY remains low. This field does not stop samples from being captured, only controls the BUSY flag. 
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | MAX     | Indicates that 512 entries were captured, otherwise ADR entries were captured. This is reset by TM_TSU_CSR.EN                                                                                                                                        
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TM_TSU_PTR']='''

    0x0630:    TM_TSU_PTR - Time stamp memory pointer

        Time Measurement TSU memory pointer.

        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                             
        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        08:00 | ADR   | Pointer to TMU_TSU_MEM is incremented on writes and reads of the ram, including during capture. This is reset by any write to TM_TSU_CSR.EN, including EN=0 and writing the same value. 
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_TSU_STMP']='''

    0x0624:    TM_TSU_STMP - Time Stamp counter

        Time Measurement Time Stamp counter value.

        ------+-------+---------------------------------
          Bit | Name  | Description                     
        ------+-------+---------------------------------
        23:00 | DAT   | Current timestamp counter value 
        ------+-------+--------------------------------- 
'''

#################################################################################
registry['help']['reg']['VCL_COR']='''

    0x0228:    VCL_COR - Corrected Voltage Clamp High/Low

        This register represents the most recent updated(no cal) value and is the value currently written to the clamp DAC, if FV_MODE = 0. If in meter mode, this will reflect the meter mode clamp value. When FV_MODE=1, it is not applicable. Since clamp values are straight binary, positive saturation (OVF) is 0x3FF and negative saturation (UNF) is 0x0.

        ------+---------+-----------------------------------------------------
          Bit | Name    | Description                                         
        ------+---------+-----------------------------------------------------
           31 | OVF_UNF | Value(s) saturated negative or positive during cal. 
        ------+---------+-----------------------------------------------------
        29:16 | LO      | Corrected value used by DAC                         
        ------+---------+-----------------------------------------------------
        13:00 | HI      | Corrected value used by DAC                         
        ------+---------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VCL_REF']='''

    0x0210:    VCL_REF - Voltage Clamp High/Low

        This register is usually set by the FRW Sequencer as part of Row Sequencer operation. The value in this register represents the last value written by the sequencer or the CPU and is the value currently in use by the clamp DAC, if FV_MODE = 0. FW will not enforce restrictions on VCL_REF relative to the rails other than the standard power calculation.

        ------+-------+------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                  
        ------+-------+------------------------------------------------------------------------------------------------------------------------------
           30 | LO_WE |                                                                                                                              
        ------+-------+------------------------------------------------------------------------------------------------------------------------------
        29:16 | LO    | This is the value used to specify the maximum Voltage limit at the DUT.                                                      
              |       | The C100V range represents the range from -50 to +102.5, which allows -45V with some margin for clamping voltage in FI mode. 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------
           14 | HI_WE |                                                                                                                              
        ------+-------+------------------------------------------------------------------------------------------------------------------------------
        13:00 | HI    | This is the value used to specify the maximum Voltage limit at the DUT.                                                      
              |       | The C100V range represents the range from -50 to +102.5, which allows 100V with some margin for clamping voltage in FI mode. 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['VIC_AWG_BSY']='''

    0x0118:    VIC_AWG_BSY - Channel level busy status for AWG

        This register provides global summary of AWG channel busy status in a single register, so when timeout occurs (e.g. VI.Wait() times out) SW can determine which channel(s) are still busy. These bits are a mirror of AWG_CSR.BUSY.

        ------+----------+--------------------------
          Bit | Name     | Description              
        ------+----------+--------------------------
           15 | CH16_BSY | As defined for CH1       
        ------+----------+--------------------------
           14 | CH15_BSY | As defined for CH1       
        ------+----------+--------------------------
           13 | CH14_BSY | As defined for CH1       
        ------+----------+--------------------------
           12 | CH13_BSY | As defined for CH1       
        ------+----------+--------------------------
           11 | CH12_BSY | As defined for CH1       
        ------+----------+--------------------------
           10 | CH11_BSY | As defined for CH1       
        ------+----------+--------------------------
           09 | CH10_BSY | As defined for CH1       
        ------+----------+--------------------------
           08 | CH9_BSY  | As defined for CH1       
        ------+----------+--------------------------
           07 | CH8_BSY  | As defined for CH1       
        ------+----------+--------------------------
           06 | CH7_BSY  | As defined for CH1       
        ------+----------+--------------------------
           05 | CH6_BSY  | As defined for CH1       
        ------+----------+--------------------------
           04 | CH5_BSY  | As defined for CH1       
        ------+----------+--------------------------
           03 | CH4_BSY  | As defined for CH1       
        ------+----------+--------------------------
           02 | CH3_BSY  | As defined for CH1       
        ------+----------+--------------------------
           01 | CH2_BSY  | As defined for CH1       
        ------+----------+--------------------------
           00 | CH1_BSY  | 0 : Channel AWG not busy 
              |          | 1 : Channel AWG busy     
        ------+----------+-------------------------- 
'''

#################################################################################
registry['help']['reg']['VIC_AWG_TR_STAT']='''

    0x011C:    VIC_AWG_TR_STAT - Channel level AWG trigger error status

        This register provides global summary of AWG trigger errors. This is a mirror of the AWG_CSR.TR_ERR field.

        ------+----------+-----------------------------------------------------------
          Bit | Name     | Description                                               
        ------+----------+-----------------------------------------------------------
        31:30 | CH16_ERR | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        29:28 | CH15_ERR | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        27:26 | CH14_ERR | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        25:24 | CH13_ERR | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        23:22 | CH12_ERR | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        21:20 | CH11_ERR | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        19:18 | CH10_ERR | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        17:16 | CH9_ERR  | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        15:14 | CH8_ERR  | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        13:12 | CH7_ERR  | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        11:10 | CH6_ERR  | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        09:08 | CH5_ERR  | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        07:06 | CH4_ERR  | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        05:04 | CH3_ERR  | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        03:02 | CH2_ERR  | As defined for CH1                                        
        ------+----------+-----------------------------------------------------------
        01:00 | CH1_ERR  | Trigger errors                                            
              |          | 0: No trigger error                                       
              |          | 1: Start trigger received while AWG_CSR.RUN = 1           
              |          | 2: Trigger received less than 2 us after previous trigger 
              |          | 3: Trigger received when AWG is idle                      
        ------+----------+----------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VIC_CAPTURE_TD_STAT']='''

    0x0108:    VIC_CAPTURE_TD_STAT - Channel level status of capture busy and transient error

        This register provides global summary of channel capture busy conditions.

        ------+-------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                                                                                        
        ------+-------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | CAPTURE_BSY | Capture engine is busy for Channels 16 (bit 15) to 1 (bit 0). Read of DDRDAT or clear of sample count for any channel should not be done until this busy bit is 0. 
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VIC_CHAN_BSY']='''

    0x0110:    VIC_CHAN_BSY - Channel level busy status for active timer

        This register provides global summary of channel active settle timer status, so when timeout occurs (e.g. VI.Wait() times out) SW can determine if timer is done, invalid because of ADC saturation during active settle, or active settle not complete (probably oscillating). This status will only be valid if the channel is busy (VIC_SETTLE.BUSY) or times out (VIC_SETTLE.TIMEOUT). The status in this register is invalid unless one of those bits are set in VIC_SETTLE for the corresponding channel.

        ------+----------+----------------------------------------------------------------------
          Bit | Name     | Description                                                          
        ------+----------+----------------------------------------------------------------------
        31:30 | CH16_BSY | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        29:28 | CH15_BSY | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        27:26 | CH14_BSY | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        25:24 | CH13_BSY | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        23:22 | CH12_BSY | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        21:20 | CH11_BSY | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        19:18 | CH10_BSY | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        17:16 | CH9_BSY  | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        15:14 | CH8_BSY  | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        13:12 | CH7_BSY  | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        11:10 | CH6_BSY  | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        09:08 | CH5_BSY  | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        07:06 | CH4_BSY  | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        05:04 | CH3_BSY  | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        03:02 | CH2_BSY  | As defined for CH1                                                   
        ------+----------+----------------------------------------------------------------------
        01:00 | CH1_BSY  | 0 : Channel  active settle timer can't complete due to oscillation   
              |          | 1 : Channel active settle timer can't complete due to ADC saturation 
              |          | 2 : Channel active settle timer searching for required noise windows 
              |          | 3 : Channel active settle timer can't complete due to mode error.    
        ------+----------+---------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VIC_DIG_TR_STAT']='''

    0x0114:    VIC_DIG_TR_STAT - Channel level DIG trigger error status

        This register provides global summary of channel capture trigger errors. This is a mirror of the SAMPLE_CNT.DIG_TR_ERR field.

        ------+----------+---------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                 
        ------+----------+---------------------------------------------------------------------------------------------
        31:30 | CH16_ERR | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        29:28 | CH15_ERR | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        27:26 | CH14_ERR | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        25:24 | CH13_ERR | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        23:22 | CH12_ERR | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        21:20 | CH11_ERR | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        19:18 | CH10_ERR | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        17:16 | CH9_ERR  | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        15:14 | CH8_ERR  | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        13:12 | CH7_ERR  | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        11:10 | CH6_ERR  | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        09:08 | CH5_ERR  | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        07:06 | CH4_ERR  | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        05:04 | CH3_ERR  | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        03:02 | CH2_ERR  | As defined for CH1                                                                          
        ------+----------+---------------------------------------------------------------------------------------------
        01:00 | CH1_ERR  | Trigger errors                                                                              
              |          | 0: No trigger error                                                                         
              |          | 1: Trigger ignored during acquisition:                                                      
              |          | Start Trigger received and SAMPLE_CNT.VAL != DIG_CSR.COUNT (or if COUNT=0 and VAL!=0x40000) 
              |          | Step Trigger received and DIG_AVG.COUNT averages not acquired                               
              |          | 2: Trigger received when DIG_CSR.TRE=1 and DIG_CSR.ARM=0                                    
              |          | 3: Capture trigger occurs before available data (negative trigger)                          
        ------+----------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VIC_FASTCLP_FCM_ERR']='''

    0x0120:    VIC_FASTCLP_FCM_ERR - Channel level fast clamp and FCM write while CON_BSY/AWG_BUSY errors

        This register provides sticky bits for each channel's indication of a fast clamp (PA164 OCFLG asserted) or FCM written while CON_BSY/AWG_BUSY was active (and write was dropped)

        ------+--------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                        
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:16 | FASTCLP      | Channels 16 to 1 indicating PA164 overcurrent condition caused PA164 fast clamps to engage. Write 1 to clear any channel with corresponding bit asserted (behaves like 16 RC fields where only bits with 1 are cleared. Not like legacy RC field clearing where `1' written to field LSB clears all and all non-LSB have no effect).                                                                                                                                               
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | FCM_PAGE_ERR | Channels 16 to 1 indicating that an FCM dropped a write request because CON_BSY or AWG_BUSY active. Write 1 to clear any channel with corresponding bit asserted (behaves like 16 RC fields where only bits with 1 are cleared. Not like legacy RC field clearing where `1' written to field LSB clears all and all non-LSB have no effect). This only happens when CON_BSY or AWG_BUSY is active and one of these registers is written: FV_REF, FI_REF, ICL_REF, VCL_REF, FCM_CSR 
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['VIC_GCSR']='''

    0x0104:    VIC_GCSR - Global control register


        ------+-----------------------+----------------------------------------------------------------------------------
          Bit | Name                  | Description                                                                      
        ------+-----------------------+----------------------------------------------------------------------------------
           06 | PULSE_BUSY            | OR of all bits in PULSE_STAT                                                     
        ------+-----------------------+----------------------------------------------------------------------------------
           05 | LB_PRESENT_OVR_WE     |                                                                                  
        ------+-----------------------+----------------------------------------------------------------------------------
           04 | LB_PRESENT_OVR        | 1: Ignore the LB_PRESENT input from backplane and use LB_PRESENT_OVR_VAL instead 
              |                       | 0: Use the LB_PRESENT input from backplane                                       
        ------+-----------------------+----------------------------------------------------------------------------------
           03 | LB_PRESENT_OVR_VAL_WE |                                                                                  
        ------+-----------------------+----------------------------------------------------------------------------------
           02 | LB_PRESENT_OVR_VAL    | Value to override for testing purposes, only when LB_PRESENT_OVR=1               
        ------+-----------------------+----------------------------------------------------------------------------------
           01 | FCM_PAGE_ERR_EN_WE    |                                                                                  
        ------+-----------------------+----------------------------------------------------------------------------------
           00 | FCM_PAGE_ERR_EN       | 1: writing FCM page while CON_BSY or AWG_BUSY will set sticky bit                
              |                       | for FCM_PAGE_ERR and will drop write                                             
              |                       | 0: FCM page writes will wait for CON_BSY or AWG_BUSY to drop,                    
              |                       | even if that holds up bus longer than 10mS and causes DEADBAD                    
        ------+-----------------------+---------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VIC_ICL_ALM']='''

    0x0124:    VIC_ICL_ALM - Channel level FV mode ICL alarm high/low

        This register provides global summary of channel mode alarm conditions. It uses the effective mode of the channel (including gate state), sign of the MI in combination with the single signal from HW indicating that the clamps are active.

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                                                          
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:16 | SRC   | Mode alarm with source clamp active for Channels 16 (bit 31) to 1 (bit 16). Write 1 to clear any channel with corresponding bit asserted (behaves like 16 RC fields where only bits with 1 are cleared. Not like legacy RC field clearing where `1' written to field LSB clears all and all non-LSB have no effect). 
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | SNK   | Mode alarm with sink clamp active for Channels 16 (bit 15) to 1 (bit 0). Write 1 to clear any channel with corresponding bit asserted (behaves like 16 RC fields where only bits with 1 are cleared. Not like legacy RC field clearing when `1' written to field LSB clears all and all non-LSB have no effect).     
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VIC_OVF_STAT']='''

    0x010C:    VIC_OVF_STAT - Channel level status of capture overflow error

        This register provides global summary of channel capture overflow error condition.

        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                                                                                                  
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | OVF_UNF | Capture engine cal overflow or underflow error for Channels 16 (bit 15) to 1 (bit 0). MI vs MV is indicated in each channel in DIG_MI_DATA and DIG_MV_DATA. FV, FI, VCL, ICL overflow or underflow (not ORed into this status field) are in their respective _COR registers. 
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['VIC_SAFETY']='''

    0x012C:    VIC_SAFETY - Channel level errors for LB_PRESENT

        This register provides global summary of channel safety errors related to LB_PRESENT.
        If LB_PRESENT not active and no error has been set (all channels are gate Off LoZ): FW will set the error bit as specified when an attempt is made to gate a channel On or Off HiZ (including when in VM, which requires Off HiZ operation). There will be no changes to the connection state of any channel.
        If LB_PRESENT transitions to 0 (off) while any channels are gated On or Off HiZ, all channels will be gated off LoZ and disconnected.
        In either case, after LB_PRESENT_ERR is indicated, DUT_CONNECT may be read to see the current connected state of all channels. For example, if the instrument was connected on some channels but all channels remain Off LoZ at the time of the error, the con_h/con_l state will still indicate non-zero values for channels that are connected.

        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | LB_PRESENT_ERR | Channel 16 (bit 15) to 0 (bit 0) errors indicating that channel was ganged or gated on when LB_PRESENT turned off or SW attempted to gang or gate on a channel on while LB_PRESENT was off. Once this sticky bit is set, the channel will stay gated off LoZ unganged, even if LB_PRESENT becomes true again, until cleared. Writes to FCM_CSR, FV_REF, FI_REF, ICL_REF, VCL_REF, DUT_CONNECT, and AWG_CSR registers will be ignored/dropped until all these error bits are cleared. 
              |                | Write 1 to clear any channel with corresponding bit asserted (behaves like 16 RC fields where only bits with 1 are cleared. Not like legacy RC field clearing where `1' written to field LSB clears all and all non-LSB have no effect)                                                                                                                                                                                                                                              
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VIC_SETTLE']='''

    0x0138:    VIC_SETTLE - Channel level busy/timeout summary

        This register provides a global summary of channel settle busy and timeout status. VIC_CHAN_BSY is only valid if the channel's TIMEOUT or BUSY fields are `1' and is invalid if neither is `1'.

        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                                                        
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:16 | TIMEOUT | Channel 16 (bit 31) to 0 (bit 16) timeout bits indicating that the channel timed out. This is the same as ACT_SETTLE.TIMEOUT.                                                                                                      
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | BUSY    | Channel 16 (bit 15) to 0 (bit 0) busy bits indicating that the channel is busy settling. VIC_CHAN_BSY has the specific reason why the channel is busy. This is equivalent to FCM_CSR.TMR_BSY for channels 16 (bit 15) to 1 (bit 0) 
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['VIC_STAT']='''

    0x0100:    VIC_STAT - Global status register

        This register provides global indicators of busy and error conditions.

        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                                                                                                                                                                                                  
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | PRIME_BSY      | OR of all AWG_CSR.PRIME bits                                                                                                                                                                                                                                                                                 
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | HOTSWITCH_ERR  | Summary OR of all HOTSWITCH_CHK bits                                                                                                                                                                                                                                                                         
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | SETTLE_CAP_BSY | Auto settle capture is busy                                                                                                                                                                                                                                                                                  
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | HVAUTHZD_ERR   | OR of RAIL_CSR.HVAUTHZD_ERR1/2/3/4                                                                                                                                                                                                                                                                           
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | LB_PRESENT     | Current status of LB_PRESENT signal.                                                                                                                                                                                                                                                                         
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           25 | LB_PRESENT_ERR | OR of all channel VIC_SAFETY.LB_PRESENT_ERR                                                                                                                                                                                                                                                                  
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | ICL_ALM        | OR of all channel VIC_ICL_ALM bits                                                                                                                                                                                                                                                                           
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | VCL_ALM        | OR of all channel VIC_VCL_ALM bits                                                                                                                                                                                                                                                                           
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | FASTCLP        | OR of all channel VIC_FASTCLP_FCM_ERR.FASTCLP indicating PA164 overcurrent condition caused PA164 fast clamps to engage                                                                                                                                                                                      
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | FCM_PAGE_ERR   | OR of all channel VIC_FASTCLP_FCM_ERR.FCM_PAGE_ERR indicating FCM dropped the request for FV_REF, FI_REF, ICL_REF, VCL_REF, or FCM_CSR because CON_BSY or AWG_BUSY active                                                                                                                                    
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | AWG_TR_ERR     | OR of all channel AWG_CSR.TR_ERR                                                                                                                                                                                                                                                                             
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | AWG_BUSY       | OR of all channel AWG_CSR.BUSY                                                                                                                                                                                                                                                                               
              |                | Note: SW must not write FV_REF, FI_REF, ICL_REF, VCL_REF, or FCM_CSR while AWG_BUSY is active.                                                                                                                                                                                                               
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | DIG_TR_ERR     | OR of all channel DIG_TR_ERR                                                                                                                                                                                                                                                                                 
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | UPD_INV        | Mirror of DUT_CONNECT.UPD_INV                                                                                                                                                                                                                                                                                
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | CON_FIFO_AFUL  | Connect block input FIFO at 90% capacity                                                                                                                                                                                                                                                                     
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | TIMEOUT        | OR of all ACT_SETTLE.TIMEOUT                                                                                                                                                                                                                                                                                 
              |                | Note: SW should check this bit whenever polling for TMR_BSY or CON_BSY to drop. Timeout means at least one channel did not properly settle and TMR_BSY or CON_BSY dropping indicates that the channel gave up waiting, not that the channel settle completed                                                 
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | RAIL_OVF_UNF   | Rail correction overflowed/underflowed                                                                                                                                                                                                                                                                       
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | RAIL_BSY       | Rails are ramping                                                                                                                                                                                                                                                                                            
              |                | 0:     SW safe to enable next segment                                                                                                                                                                                                                                                                        
              |                | 1:     Rail changes to EN100 and rail DAC or segment to segment                                                                                                                                                                                                                                              
              |                | settling timer active                                                                                                                                                                                                                                                                                        
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | PLL_LOCK       | Primary PLL locked on fixed 100Mhz input clock                                                                                                                                                                                                                                                               
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | OVERPOWER      | Overpower error OR of all channel overpower fields                                                                                                                                                                                                                                                           
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | OVF_UNF        | Overflow/Underflow of ADC value (from VIC_OVF_STAT)                                                                                                                                                                                                                                                          
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | HVAUTHZD       | This provides the state of the HVAUTHZD signal from backplane/CPIn for use by the status poller                                                                                                                                                                                                              
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | CON_BSY        | Mirror of CONNECT_CSR.CON_BSY                                                                                                                                                                                                                                                                                
              |                | Note: SW should check TIMEOUT whenever polling for CON_BSY. Timeout means at least one channel did not properly settle. The connect block waits for selected channels to settle before completing the connection changes (even if Gate OFF was performed before disconnect rather than as part of AUTO flow) 
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | CAPTURE_BSY    | OR of all channel capture busy                                                                                                                                                                                                                                                                               
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | DDR_INIT       | DDR initialization is complete and the DDR memory is available for storage operations.                                                                                                                                                                                                                       
              |                | 0 : DDR initialization NOT complete                                                                                                                                                                                                                                                                          
              |                | 1: DDR initialization complete                                                                                                                                                                                                                                                                               
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | BIST_ERR       | Set to 1 to indicate that the DDR3 BIST engine detected an error when running DDR3 BIST tests.  This is a mirror of the ERR bit in the DDR_BIST_CSR register                                                                                                                                                 
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | TD_TRANSIENT   | Transient detected on one of channels                                                                                                                                                                                                                                                                        
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | CONVERT_BSY    | OR of all converter interface busy indicators                                                                                                                                                                                                                                                                
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | TMR_BSY        | Channel settle timer (OR of all FCM_CSR.TMR_BSY)                                                                                                                                                                                                                                                             
              |                | Note: SW should check TIMEOUT whenever polling TMR_BSY dropping.                                                                                                                                                                                                                                             
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | FRW_ERR        | OR of all *_ERR fields of FRW_CSR                                                                                                                                                                                                                                                                            
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | BUSY           | Or of                                                                                                                                                                                                                                                                                                        
              |                | - TMR_BSY                                                                                                                                                                                                                                                                                                    
              |                | - CON_BSY                                                                                                                                                                                                                                                                                                    
              |                | - RAIL_CSR.RAIL_SETTLE_BSY                                                                                                                                                                                                                                                                                   
              |                | - FDAC / CDAC Reset Initialization Busy                                                                                                                                                                                                                                                                      
              |                | Note: SW should check TIMEOUT whenever polling BUSY dropping.                                                                                                                                                                                                                                                
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VIC_VCL_ALM']='''

    0x0128:    VIC_VCL_ALM - Channel level FI mode VCL alarm high/low

        This register provides global summary of channel mode alarm conditions. It uses the effective mode of the channel (including gate state), sign of the MV in combination with the single signal from HW indicating that the clamps are active.

        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                                                        
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:16 | HIGH  | Mode alarm with high clamp active for Channels 16 (bit 31) to 1 (bit 16). Write 1 to clear any channel with corresponding bit asserted (behaves like 16 RC fields where only bits with 1 are cleared. Not like legacy RC field clearing where `1' written to field LSB clears all and all non-LSB have no effect). 
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | LOW   | Mode alarm with low clamp active for Channels 16 (bit 15) to 1 (bit 0). Write 1 to clear any channel with corresponding bit asserted (behaves like 16 RC fields where only bits with 1 are cleared. Not like legacy RC field clearing where `1' written to field LSB clears all and all non-LSB have no effect).   
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VI_ADC_CSR']='''

    0x0504:    VI_ADC_CSR - Channel MV/MI ADC control and status

        Control primary MV/MI ADC.

        ------+------------------+---------------------------------------------------------------------------
          Bit | Name             | Description                                                               
        ------+------------------+---------------------------------------------------------------------------
           11 | CNV_DLY_WE       |                                                                           
        ------+------------------+---------------------------------------------------------------------------
        10:03 | CNV_DLY          | MAX11198 convert strobe falling edge delay from RTC Tick, with 2.5ns LSB. 
        ------+------------------+---------------------------------------------------------------------------
           02 | EN_CH_ADC_CVT_WE |                                                                           
        ------+------------------+---------------------------------------------------------------------------
        01:00 | EN_CH_ADC_CVT    | Enable 500ns continuous conversion for odd/even ADCs                      
        ------+------------------+--------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VI_ADC_DATA']='''

    0x050C:    VI_ADC_DATA - Raw readings from MV/MI ADC

        Latest raw readings from VM/IM ADC (MAX11198).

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

    0x0900:    XADC_CSR - XADC Configuration and Status

        Controls for XADC.
        Time to update all entries in the XADC_READ hydrant depends on the STIME and AVG settings:
        Internal temperature: always performed with AVG=16 and does not require STIME, total is ~18uS
        External analog mux: performed using STIME and AVG, as illustrated by examples
        STIME=3, AVG=3: 20us + 282uS = 302uS per input (total is 302*16+18 = 4.85mS)
        STIME=0, AVG=1: 5us + 18uS = 23uS per input (total is 23*16+18 = 386uS)

        ------+-------------+---------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                             
        ------+-------------+---------------------------------------------------------------------------------------------------------
           11 | DBG_AMUX_WE | WE [10:6]                                                                                               
        ------+-------------+---------------------------------------------------------------------------------------------------------
           10 | DBG_AMUX_EN | Override value when debug override enabled (ONLY FOR DCV USE)                                           
        ------+-------------+---------------------------------------------------------------------------------------------------------
        09:06 | DBG_AMUX    | Override value when debug override enabled (ONLY FOR DCV USE)                                           
        ------+-------------+---------------------------------------------------------------------------------------------------------
           05 | STIME_WE    |                                                                                                         
        ------+-------------+---------------------------------------------------------------------------------------------------------
        04:03 | STIME       | Settle time after changing AMUX to when ADC given convert strobe. Total settle time is 5us + STIME*5us. 
        ------+-------------+---------------------------------------------------------------------------------------------------------
           02 | AVG_WE      |                                                                                                         
        ------+-------------+---------------------------------------------------------------------------------------------------------
        01:00 | AVG         | Number of averages per sample.                                                                          
              |             | 0: Disabled  -  return one reading                                                                      
              |             | 1: Average 16 samples (~18uS per input)                                                                 
              |             | 2: Average 64 samples (~71uS per input)                                                                 
              |             | 3: Average 256 samples (~282uS per input)                                                               
        ------+-------------+--------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['XADC_READ']='''

    0x0904:    XADC_READ - Hydrant to read latest temperature and voltage from XADC

        Hydrant for ADC readings.

        ------+-------+------------------------------------------------------
          Bit | Name  | Description                                          
        ------+-------+------------------------------------------------------
        11:00 | VAL   | ADC reading memory locations                         
              |       | 0: PA164 Channel 1 Temperature  (-111.054oC offset)  
              |       | 1: PA164 Channel 2 Temperature                       
              |       | 2: PA164 Channel 3 Temperature                       
              |       | 3: PA164 Channel 4 Temperature                       
              |       | 4: PA164 Channel 5 Temperature                       
              |       | 5: PA164 Channel 6 Temperature                       
              |       | 6: PA164 Channel 7 Temperature                       
              |       | 7: PA164 Channel 8 Temperature                       
              |       | 8: PA164 Channel 9 Temperature                       
              |       | 9: PA164 Channel 10 Temperature                      
              |       | 10: PA164 Channel 11 Temperature                     
              |       | 11: PA164 Channel 12 Temperature                     
              |       | 12: PA164 Channel 13 Temperature                     
              |       | 13: PA164 Channel 14 Temperature                     
              |       | 14: PA164 Channel 15 Temperature                     
              |       | 15: PA164 Channel 16 Temperature                     
              |       | 16: Bank 1 Positive Rail Measure (-0.1103V offset)   
              |       | 17: Bank 2 Positive Rail Measure                     
              |       | 18: Bank 3 Positive Rail Measure                     
              |       | 19: Bank 4 Positive Rail Measure                     
              |       | 20-23: Reserved                                      
              |       | 24: Bank 1 Negative Rail Measure (-0.0681V offset)   
              |       | 25: Bank 2 Negative Rail Measure                     
              |       | 26: Bank 3 Negative Rail Measure                     
              |       | 27: Bank 4 Negative Rail Measure                     
              |       | 28: Bank 1 Force DAC Temperature (403.378 oC offset) 
              |       | 29: Bank 2 Force DAC Temperature                     
              |       | 30: Bank 3 Force DAC Temperature                     
              |       | 31: Bank 4 Force DAC Temperature                     
              |       | 32: VIC Internal Temperature (-273.15 offset)        
              |       | 33-63: Reserved                                      
        ------+-------+------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['XADC_READ_P']='''

    0x0908:    XADC_READ_P - Pointer for read hydrant

        Pointer for the XADC_READ hydrant. The pointer will wrap at 64 (no attempt made to wrap automatically at 32).

        ------+-------+-------------------------------------------------------
          Bit | Name  | Description                                           
        ------+-------+-------------------------------------------------------
        05:00 | PTR   | Pointer to the XADC read hydrant for reading contents 
        ------+-------+------------------------------------------------------- 
'''
#################################################################################
registry['help']['regs']='''
Name                |  Address | Description                                                                      
--------------------+ ---------+----------------------------------------------------------------------------------
ACT_SETTLE          |  0x024c  | Active Settle Timer Control                                                      
AWG_CSR             |  0x0b00  | Generation Configuration                                                         
AWG_END             |  0x0b0c  | Waveform Stop Value                                                              
AWG_NUM_LOOPS       |  0x0b18  | Number of Loops                                                                  
AWG_NUM_POINTS      |  0x0b14  | Number of Points                                                                 
AWG_START           |  0x0b08  | Waveform Start Value                                                             
AWG_STEP_SZ         |  0x0b10  | Waveform Step Size                                                               
AWG_TRG_TIMER       |  0x0b04  | Internal Trigger Timer                                                           
BAR5_MRR            |  0x0034  | Reserved for handling BAR5 reads                                                 
BRDCST_EN           |  0x0028  | Broadcast enable bits per segment                                                
BRDCST_MRR          |  0x0030  | Counter for broadcast read                                                       
BRDCST_MRW          |  0x002c  | Counter for broadcast writes                                                     
CALBUS              |  0x0020  | CSR for CALBUS control and timer                                                 
CH_MAX              |  0x0318  | Max Channel Power / 100V compliance Amps                                         
CKR_RST             |  0x0018  | Generate global and downstream reset                                             
COEFF_CAL           |  0x0214  | Data for calibration coefficients                                                
COEFF_CAL_P         |  0x0218  | Coefficient Calibration index                                                    
CONNECT_CSR         |  0x0400  | Connect Configuration and Status                                                 
CONVERTER_STAT      |  0x0500  | Status for converter interface blocks                                            
DAC_CSR             |  0x051c  | DAC control and status                                                           
DBG_ADC_IDLY        |  0x05f0  | Debug MV/MI in delay                                                             
DBG_AWG_ARB         |  0x0bf4  | Debug info for Arbitrary waveforms                                               
DBG_AWG_OUTPUT      |  0x0bf8  | Current Output                                                                   
DBG_AWG_STATE       |  0x0bfc  | Firmware Debug Register                                                          
DBG_CDAC            |  0x05fc  | Debug access: Clamp DAC                                                          
DBG_CDAC_PREV       |  0x05e8  | Debug access: Clamp DAC previous command                                         
DBG_CHAN_SE         |  0x02f0  | Debug access for SE channel controls                                             
DBG_CHAN_SE_PREV    |  0x02f4  | Debug: Previous values scanned in SPI update of SE1-4 + Clamp SDO                
DBG_CHAN_SE_PREV_P  |  0x02f8  | Hydrant pointer for DBG_CHAN_SE_PREV                                             
DBG_CON             |  0x04fc  | Debug count                                                                      
DBG_CON_TIME        |  0x04ec  | Execution time for last DUT_CONNECT                                              
DBG_FDAC            |  0x05f8  | Debug access: Force DAC                                                          
DBG_FDAC_PREV       |  0x05f4  | Debug access: previous SPI transaction for Force DAC                             
DBG_GATE0           |  0x04f0  | Settle wait time during gate 0                                                   
DBG_GATE1           |  0x04f4  | Settle wait time during gate 1                                                   
DBG_MEAS_UNF_OVF    |  0x02dc  | Measure Data OVF UNF status                                                      
DBG_MVD_DATA        |  0x02e0  | Raw readings from MVD ADC                                                        
DBG_MVD_SSPAN       |  0x05ec  | MVD ADC SoftSpan settings                                                        
DBG_PA_RNG          |  0x02fc  | Debug level control of current range + PA pdwn/ocflg                             
DBG_PEND_RANGE      |  0x02e8  | Debug visibility into pending range/mode change                                  
DBG_POWER_CHK       |  0x02ec  | Debug access to calculated power                                                 
DBG_PULSE           |  0x02d0  | Pulse power debug info                                                           
DBG_QUIESCENT       |  0x03f4  | Quiescent power per channel in bank                                              
DBG_RAIL_DAC        |  0x03f8  | Debug access: RAIL DAC                                                           
DBG_RAIL_DAC_PREV   |  0x03fc  | Debug: Previous SPI write                                                        
DBG_RAMDAT          |  0x1df4  | Debug ACCU Ram Data                                                              
DBG_RAMDAT_P        |  0x1df0  | Debug ACCU Ram Address                                                           
DBG_RSRC            |  0x04f8  | Resource vector for last DUT_CONNECT write                                       
DBG_SCRATCH         |  0x02e4  | Scratch register for SW Sim use                                                  
DBG_SETTLE          |  0x02d8  | Basic+Active Settle Timer Actual                                                 
DBG_SETTLE_MODE_ERR |  0x02d4  | DBG_SETTLE saved when mode error deasserted                                      
DBG_SETTLE_PREV     |  0x02cc  | Basic+Active Settle Timer Prior                                                  
DCSYNC_CLK          |  0x001c  | CLK_DCSYNC Frequency Setting                                                     
DCSYNC_CLK2         |  0x0024  | Dual CLK_DCSYNC Phase and Frequency setting                                      
DDRDAT              |  0x0a14  | External Memory data read hydrant (Measurements and future FRW)                  
DDRDAT_P            |  0x0a18  | External memory DDRDAT hydrant pointer.                                          
DDR_BIST_CSR        |  0x0a00  | BIST engine control and status                                                   
DDR_BIST_DPTH       |  0x0a04  | Size of BIST operation in bytes                                                  
DDR_BIST_EADR       |  0x0a08  | Error address for the last BIST operation                                        
DDR_BIST_EDAT       |  0x0a0c  | Erroneous data for the last BIST operation                                       
DDR_CH_OFFSET       |  0x0a1c  | Offset between channels in DDR capture memory                                    
DDR_CH_P            |  0x0a20  | Current per channel pointer for DDR capture                                      
DIG_AVG             |  0x0238  | Digitize averaging control                                                       
DIG_CSR             |  0x022c  | Digitize control                                                                 
DIG_ID              |  0x0248  | Identifier for capture header of CPU armed captures                              
DIG_MI_DATA         |  0x0240  | Digitized current data, calibrated and accumulated                               
DIG_MV_DATA         |  0x023c  | Digitized single ended or differential voltage data, calibrated and accumulated  
DIG_START           |  0x0230  | Digitize start delay                                                             
DIG_STEP            |  0x0234  | Digitize step delay                                                              
DMA_CPUL            |  0x0024  | Current DMA Cpu address (lower).                                                 
DMA_CPUU            |  0x0028  | Current DMA Cpu address (upper)                                                  
DMA_CSR             |  0x0020  | None                                                                             
DSQ_BASE            |  0x0038  | None                                                                             
DSQ_CTL             |  0x0030  | Control and Sequencer debug info                                                 
DSQ_MCTR            |  0x003c  | Count of 64bit words sent to measure Fifo.                                       
DSQ_MEM             |  0x0048  | Data sequencer instruction memory is 1Meg deep (minimum)                         
DSQ_MEM_P           |  0x004c  | None                                                                             
DSQ_MFIFO           |  0x0040  | None                                                                             
DSQ_MFIFO_P         |  0x0044  | None                                                                             
DSQ_STAT            |  0x0034  | Status and Error flags                                                           
DUT_CONNECT         |  0x0404  | High level connection controls                                                   
EVDSQ               |  0x00d0  | Data Sequencer Flag map                                                          
EVGEN               |  0x00d8  | Event Generator                                                                  
EVMAP               |  0x00d4  | Segment Event to Link Map                                                        
EVRDBG              |  0x00e4  | Remote Event Debug                                                               
EVRGEN              |  0x00e0  | Remote Event Generator                                                           
EVTRG_DLY           |  0x00dc  | Event Alignment Delay                                                            
FCM_CSR             |  0x0200  | Modes and controls                                                               
FI_COR              |  0x0220  | Corrected FI                                                                     
FI_REF              |  0x0208  | Force Current Set Value                                                          
FORCE_DAC_CSR       |  0x0520  | SoftSpan control                                                                 
FPGA_DIAG           |  0x00f8  | FieldNames: B0, B1, B2, B3                                                       
FPGA_REV            |  0x00fc  | FPGA Revision                                                                    
FV_COR              |  0x021c  | Corrected FV                                                                     
FV_REF              |  0x0204  | Force Voltage Set Value                                                          
GPIO                |  0x007c  | General Purpose IOs                                                              
HOTSWITCH_CHK       |  0x0130  | Channel level errors for hotswitch of relays                                     
I2C_CSR             |  0x0070  | I2C Config, Control, and Status                                                  
I2C_RD              |  0x0078  | I2C Read                                                                         
I2C_WR              |  0x0074  | I2C Write                                                                        
ICL_COR             |  0x0224  | Corrected Current Clamp Source/Sink                                              
ICL_REF             |  0x020c  | Current Clamp Source/Sink                                                        
ILA_CSR             |  0x1f00  | ILA Control and Status                                                           
ILA_DAT             |  0x1f08  | ILA Capture ram data                                                             
ILA_DAT_P           |  0x1f04  | ILA Capture ram Pointer                                                          
ILA_TRG_HO          |  0x1f18  | ILA Trigger Hold Off                                                             
ILA_TRG_LOC         |  0x1f0c  | ILA Trigger Location                                                             
ILA_TRG_MSK         |  0x1f14  | ILA Trigger data Mask                                                            
ILA_TRG_VAL         |  0x1f10  | ILA Trigger data Value                                                           
INT_DISCON_CTL      |  0x0254  | Integrator Disconnect Control                                                    
IORLY_SE            |  0x0800  | Debug control of per channel SE SE5/6 IO Relay signals and relay drivers 1-10    
IO_PREV             |  0x080c  | Previous SE5 values hydrant, with SDO read of relay drivers                      
IO_PREV_P           |  0x0810  | Hydrant pointer for IO_PREV                                                      
ITRG_CSR            |  0x1fd8  | Input triggers control hydrant                                                   
ITRG_CSR_P          |  0x1fdc  | Input trigger pointer                                                            
ITR_CTL             |  0x0144  | Interrupt Control Register                                                       
JTAG_CSR            |  0x0060  | Jtag Config, Control, and Status                                                 
JTAG_RD0            |  0x0068  | JTAG read shifted in data (port 0)                                               
JTAG_RD1            |  0x006c  | JTAG read shifted in data (port 1)                                               
JTAG_WR             |  0x0064  | JTAG write                                                                       
MIR_CPUL            |  0x0148  | Memory Request Write Address (lower 32-bits)                                     
MIR_CPUU            |  0x014c  | Memory Request Write Address (upper 32-bits)                                     
MVD_ADC_CSR         |  0x0508  | Differential (MVD) ADC control                                                   
MVD_SAMPLE_INT      |  0x0510  | MVD Convert Strobe interval                                                      
PULSE_STAT          |  0x0134  | Channel level pulse busy status                                                  
RAIL_COR            |  0x0308  | Positive/negative rail voltage value sent to DAC                                 
RAIL_CSR            |  0x0300  | Rail control and status                                                          
RAIL_DCSYNC_CMP     |  0x0330  | DAC Code threshold for compare                                                   
RAIL_DCSYNC_NEG     |  0x032c  | Sync Clock Frequencies for neg rails                                             
RAIL_DCSYNC_POS     |  0x0328  | Sync Clock Frequencies for pos rails                                             
RAIL_DCSYNC_RAMP    |  0x0334  | Ramping of sync period                                                           
RAIL_IQ             |  0x031c  | Rail Quiescent currents                                                          
RAIL_NEG_COEFF      |  0x0310  | Conversion coefficients to map user voltages for NEG rail to DAC code            
RAIL_OVF_LIM        |  0x0324  | Limits used to determine rail overflow                                           
RAIL_POS_COEFF      |  0x030c  | Conversion coefficients to map user voltages for POS rail to DAC code            
RAIL_REF            |  0x0304  | Positive/negative rail voltage request                                           
RAIL_TIMERS         |  0x0314  | Ramp/holdoff delay constants                                                     
RAIL_VBOOST         |  0x0320  | Rail boost voltage                                                               
RDSIZE              |  0x0a10  | Read size per channel for DDRDAT hydrant reads.                                  
RLY_CAL             |  0x0808  | Debug control of segment CAL relay drivers                                       
RSC_CPI_FIFO        |  0x1d04  | FIFO interface for CPI RSC count data                                            
RSC_CSR             |  0x1d00  | RSC Config, Control, and Status                                                  
RSC_FRAMDAT         |  0x1d0c  | F-RAM Data                                                                       
RSC_FRAMDAT_P       |  0x1d08  | F-RAM Address                                                                    
RSC_I2C_CSR         |  0x1d70  | Segment RSC Module I2C Config, Control, and Status                               
RSC_I2C_RD          |  0x1d78  | Segment RSC Module I2C Read                                                      
RSC_I2C_WR          |  0x1d74  | Segment RSC Module I2C Write                                                     
RSRC_MSK            |  0x00f0  | Resource Mask hydrant                                                            
RSRC_MSK_P          |  0x00f4  | Resource Mask Hydrant pointer                                                    
SAMPLE_CNT          |  0x0244  | Sample Count (after averaging)                                                   
SBSLV_REV           |  0x1ffc  | Seg Bus Slave Revision number                                                    
SBUS_CTL            |  0x0010  | SegBus Interface: ResourceSize, Timeout value, LinkCal.                          
SBUS_LFSR           |  0x00e8  | Remote LFSR Debug Register                                                       
SBUS_LFSRU          |  0x00ec  | Remote LFSR Upper Debug Register                                                 
SBUS_STAT           |  0x0014  | SegBus Interface Information, Speed readback                                     
SEG0_CTL            |  0x0010  | Segment 0 control register                                                       
SEG0_STATL          |  0x0008  | Segment Status (lower 32-bits)                                                   
SEG0_STATU          |  0x000c  | Segment Status (upper 32-bits)                                                   
SEG_DIAG            |  0x0000  | FieldNames: B0, B1, B2, B3                                                       
SEG_LFSR            |  0x0018  | Segment Linear Feedback Shift Register                                           
SEG_LFSRU           |  0x001c  | Segment LFSR Upper (logically mapped to SEG_LFSR)                                
SEG_STATL           |  0x0008  | Segment Status (lower 32-bits)                                                   
SEG_STATU           |  0x000c  | Segment Status (upper 32-bits)                                                   
SETTLE_CTL          |  0x0250  | Settle Capture and Windows                                                       
SPI_CSR             |  0x0080  | SPI Control, Config and Status                                                   
SPI_RD              |  0x008c  | SPI Read port. Performs 1, 2 or 3 byte shifts in as a result of the SPI_WR       
SPI_RD_DMA          |  0x0088  | SPI DMA Read port. Performs 32-bit shift and returns data. Can transfer 512 bytes
SPI_WR              |  0x0084  | SPI Wr port. Performs 0 ... 3 byte writes per access. Input data is shifted in   
STORAGE_LIMIT       |  0x1df8  | Storage Data Limitation                                                          
STP_CSR             |  0x0058  | StatusPoller control/status register                                             
STP_INSTR           |  0x0050  | None                                                                             
STP_INSTR_P         |  0x0054  | None                                                                             
SW_CAL              |  0x0804  | Debug control of segment CAL analog switches (from VIC)                          
TAGDELAY            |  0x0004  | Tag and Delay Accum value                                                        
TM_CMPH             |  0x0258  | Per-pin voltage high / current src compare for TMU                               
TM_CMPL             |  0x025c  | Per-pin voltage low / current snk compare for TMU                                
TM_CMP_STAT         |  0x0638  | Summary of all channels CHI/CLO                                                  
TM_FREQ_CSR         |  0x0600  | Frequency measurement control                                                    
TM_FREQ_CTR         |  0x0608  | Frequency counter channel result                                                 
TM_FREQ_GATE        |  0x0604  | Frequency measurement gate                                                       
TM_GATE_DLY         |  0x061c  | Gate Delay to Channel                                                            
TM_TRIG_CFG         |  0x0634  | Configure event trigger on TSU comparator match                                  
TM_TSU_CSR          |  0x0620  | Time Stamp control                                                               
TM_TSU_MEM          |  0x0628  | Time stamp results memory                                                        
TM_TSU_MODE         |  0x062c  | Time stamp channel mode                                                          
TM_TSU_PTR          |  0x0630  | Time stamp memory pointer                                                        
TM_TSU_STMP         |  0x0624  | Time Stamp counter                                                               
VCL_COR             |  0x0228  | Corrected Voltage Clamp High/Low                                                 
VCL_REF             |  0x0210  | Voltage Clamp High/Low                                                           
VIC_AWG_BSY         |  0x0118  | Channel level busy status for AWG                                                
VIC_AWG_TR_STAT     |  0x011c  | Channel level AWG trigger error status                                           
VIC_CAPTURE_TD_STAT |  0x0108  | Channel level status of capture busy and transient error                         
VIC_CHAN_BSY        |  0x0110  | Channel level busy status for active timer                                       
VIC_DIG_TR_STAT     |  0x0114  | Channel level DIG trigger error status                                           
VIC_FASTCLP_FCM_ERR |  0x0120  | Channel level fast clamp and FCM write while CON_BSY/AWG_BUSY errors             
VIC_GCSR            |  0x0104  | Global control register                                                          
VIC_ICL_ALM         |  0x0124  | Channel level FV mode ICL alarm high/low                                         
VIC_OVF_STAT        |  0x010c  | Channel level status of capture overflow error                                   
VIC_SAFETY          |  0x012c  | Channel level errors for LB_PRESENT                                              
VIC_SETTLE          |  0x0138  | Channel level busy/timeout summary                                               
VIC_STAT            |  0x0100  | Global status register                                                           
VIC_VCL_ALM         |  0x0128  | Channel level FI mode VCL alarm high/low                                         
VI_ADC_CSR          |  0x0504  | Channel MV/MI ADC control and status                                             
VI_ADC_DATA         |  0x050c  | Raw readings from MV/MI ADC                                                      
XADC_CSR            |  0x0900  | XADC Configuration and Status                                                    
XADC_READ           |  0x0904  | Hydrant to read latest temperature and voltage from XADC                         
XADC_READ_P         |  0x0908  | Pointer for read hydrant                                                         
'''

def reghelp(params):
    nohup ("firefox file:///opt/ltx/releases/$TARGET_NAME/inhouse/XDB/html/PHX/PHX_VI100/index.htm")

registry['commands']['regs'] = reghelp, 'HTML register help'
